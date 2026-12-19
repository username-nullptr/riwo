// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/http/server/app_session_manager.h>
#include <riwo/http/server/exchange.h>

#include <riwo/http/protocol/detail/syntax.h>
#include <riwo/http/protocol/compression.h>
#include <riwo/http/protocol/conditional.h>

#include <riwo/http/session/session_stream.h>

namespace riwo::http::detail { namespace
{

void attach_session_cookie(auto &state, response_head &head)
{
	if( not state.m_set_session_cookie or not state.m_app_session or not state.m_sessions )
		return ;

	const auto config = state.m_sessions->config();
	set_cookie(head.headers, response_cookie {
		.name = config.cookie_name,
		.value = value(std::string(state.m_app_session->id())),
		.path = config.cookie_path,
		.max_age = config.lifetime,
		.same_site = config.cookie_same_site_value,
		.secure = config.cookie_secure,
		.http_only = config.cookie_http_only
	});
}

} //namespace

class RIWO_HTTP_TAPI server_exchange_state::impl
{
public:
	impl(session_stream_ptr value, request_head metadata, parameter_view path_values,
		parameter_view query_values, app_session_manager_ptr manager, std::filesystem::path root,
		bool compression_enabled, uint64_t compression_minimum
	) :
		m_stream(std::move(value)), m_request(std::move(metadata)),
		m_path_parameters(std::move(path_values)), m_query_parameters(std::move(query_values)),
		m_sessions(std::move(manager)), m_resource_root(std::move(root)),
		m_request_body(m_stream ? m_stream->inbound_body() : make_body_reader_state()),
		m_response_body(m_stream ? m_stream->outbound_body() : make_body_writer_state()),
		m_compression_enabled(compression_enabled), m_compression_minimum(compression_minimum)
	{
		if( not m_request_body )
			m_request_body = make_body_reader_state();

		if( not m_response_body )
			m_response_body = make_body_writer_state();
	}

	[[nodiscard]] bool accepts_gzip() const noexcept
	{
#if RIWO_HTTP_ZLIB_SUPPORT
		if( not m_compression_enabled or m_request.has_header("range") )
			return false;

		auto accepts = m_request.header("accept-encoding");
		return accepts and content_coding_quality(*accepts, "gzip") > 0.;

#else //RIWO_HTTP_ZLIB_SUPPORT
		return false;
#endif //RIWO_HTTP_ZLIB_SUPPORT
	}

public:
	session_stream_ptr m_stream {};
	request_head m_request {};

	parameter_view m_path_parameters {};
	parameter_view m_query_parameters {};

	app_session_manager_ptr m_sessions {};
	app_session_ptr m_app_session {};

	std::filesystem::path m_resource_root {};

	std::shared_ptr<body_reader_state> m_request_body {};
	std::shared_ptr<body_writer_state> m_response_body {};

	bool m_response_pending = false;
	bool m_response_started = false;

	bool m_duplex_taken = false;
	bool m_set_session_cookie = false;

	bool m_compression_enabled = false;
	uint64_t m_compression_minimum = 1024;
};

server_exchange_state::server_exchange_state(session_stream_ptr stream, request_head request,
	parameter_view path_parameters, parameter_view query_parameters, app_session_manager_ptr sessions,
	std::filesystem::path resource_root, bool automatic_compression, uint64_t compression_minimum_size
) :
	m_impl(std::make_shared<impl>(std::move(stream), std::move(request), std::move(path_parameters),
		std::move(query_parameters), std::move(sessions), std::move(resource_root),
		automatic_compression, compression_minimum_size
	))
{

}

server_exchange_state::~server_exchange_state() = default;

bool server_exchange_state::should_compress
(const response_head &head, optional<uint64_t> length) const noexcept
{
	if( not head.status.allows_body() or
		(length and *length < m_impl->m_compression_minimum) or
		head.headers.find_first("content-encoding") or not m_impl->accepts_gzip() )
		return false;

	auto type = head.headers.find_first("content-type");
	return type and is_compressible_mime_type(*type);
}

bool server_exchange_state::prepare_compression(response_head &head, optional<uint64_t> length)
{
	if( not should_compress(head, length) )
		return false;

	head.headers.set("Content-Encoding", "gzip");
	head.headers.erase("Content-Length");

	bool varies_on_encoding = false;
	for(auto &vary : head.headers.find_all("vary"))
	{
		auto value = vary.value.to_string();
		if( comma_list_contains(value, "accept-encoding") or comma_list_contains(value, "*") )
		{
			varies_on_encoding = true;
			break;
		}
	}
	if( not varies_on_encoding )
		head.headers.add("Vary", "Accept-Encoding");

	if( auto etag_value = head.headers.find_first("etag") )
	{
		if( auto etag = parse_entity_tag(*etag_value) )
			head.headers.set("ETag", "W/\"" + etag->opaque + "-gzip\"");
	}
	return true;
}

optional<file_response_source> server_exchange_state::prepare_file
(response_head &head, std::filesystem::path path, file_response_options options)
{
	auto &req = request();

	// Ranges always use the original file. For negotiated responses, evaluate
	// conditions only after selecting the representation and its validator.
	if( m_impl->accepts_gzip() and (req.has_header("if-none-match") or
		req.has_header("if-match") or req.has_header("if-modified-since") or
		req.has_header("if-unmodified-since")) )
	{
		file_response_source source(std::move(path), request_head{}, std::move(options));
		head = source.response();

		(void)prepare_compression(head, source.size());
		auto result = evaluate_preconditions(req.method, req.headers, head.headers);

		if( result == precondition_result::proceed )
		{
			// respond() applies the encoding when it wraps the actual body.
			head = source.response();
			return source;
		}
		head.status = result == precondition_result::not_modified ?
			status::not_modified : status::precondition_failed;

		head.headers.erase("Content-Encoding");
		return nullopt;
	}
	file_response_source source(std::move(path), req, std::move(options));
	head = source.response();

	if( not source.has_body() )
		return nullopt;
	return source;
}

void server_exchange_state::respond
(response_head head, const body_spec &spec, error_code &error) noexcept
{
	auto state = m_impl;
	if( state->m_response_pending )
	{
		error = make_error_code(errc::operation_in_progress);
		return ;
	}
	if( state->m_response_started or not state->m_stream )
	{
		error = make_error_code(errc::operation_not_permitted);
		return ;
	}
	state->m_response_pending = true;
	attach_session_cookie(*state, head);

	state->m_response_body->set_spec(spec);
	state->m_stream->respond_sync(head, spec, error);

	state->m_response_pending = false;
	if( not error )
	{
		state->m_response_started = true;
		state->m_response_body->set_ready();
	}
}

void server_exchange_state::respond
(response_head head, const body_spec &spec, operation_handler_t handler)
{
	auto state = m_impl;
	if( state->m_response_pending )
	{
		std::move(handler)(make_error_code(errc::operation_in_progress));
		return ;
	}
	if( state->m_response_started or not state->m_stream )
	{
		std::move(handler)(make_error_code(errc::operation_not_permitted));
		return ;
	}
	state->m_response_pending = true;
	attach_session_cookie(*state, head);
	state->m_response_body->set_spec(spec);

	state->m_stream->respond(head, spec,
	[state, handler = std::move(handler)](error_code error) mutable
	{
		state->m_response_pending = false;
		if( not error )
		{
			state->m_response_started = true;
			state->m_response_body->set_ready();
		}
		std::move(handler)(error);
	});
}

void server_exchange_state::inform(const response_head &head, error_code &error) noexcept
{
	if( head.status.code() < 100 or head.status.code() >= 200 or
		head.status.code() == status::switching_protocols )
	{
		error = make_error_code(errc::invalid_status);
		return ;
	}
	if( not m_impl->m_stream or m_impl->m_response_started )
	{
		error = make_error_code(errc::operation_not_permitted);
		return ;
	}
	m_impl->m_stream->inform_sync(head, error);
}

void server_exchange_state::inform(const response_head &head, operation_handler_t handler)
{
	if( head.status.code() < 100 or head.status.code() >= 200 or
		head.status.code() == status::switching_protocols )
	{
		std::move(handler)(make_error_code(errc::invalid_status));
		return ;
	}
	if( not m_impl->m_stream or m_impl->m_response_started )
	{
		std::move(handler)(make_error_code(errc::operation_not_permitted));
		return ;
	}
	m_impl->m_stream->inform(head, std::move(handler));
}

duplex_state_ptr server_exchange_state::accept_duplex(response_head head, error_code &error) noexcept
{
	auto state = m_impl;
	if( state->m_response_pending or state->m_response_started or
		state->m_duplex_taken or not state->m_stream )
	{
		error = make_error_code(errc::operation_not_permitted);
		return {};
	}
	state->m_response_pending = true;
	state->m_response_body->set_spec(body_spec::streaming());

	auto result = state->m_stream->open_duplex_sync(optional(std::move(head)), error);
	state->m_response_pending = false;

	if( not error )
	{
		state->m_response_started = true;
		state->m_duplex_taken = true;
		state->m_response_body->set_ready();
	}
	return result;
}

void server_exchange_state::accept_duplex(response_head head, duplex_handler_t handler)
{
	auto state = m_impl;
	if( state->m_response_pending or state->m_response_started or
		state->m_duplex_taken or not state->m_stream )
	{
		std::move(handler) (
			make_error_code(errc::operation_not_permitted),
			duplex_state_ptr {}
		);
		return ;
	}
	state->m_response_pending = true;
	state->m_response_body->set_spec(body_spec::streaming());

	state->m_stream->open_duplex(optional(std::move(head)),
	[state, handler = std::move(handler)](error_code error, duplex_state_ptr channel) mutable
	{
		state->m_response_pending = false;
		if( not error )
		{
			state->m_response_started = true;
			state->m_duplex_taken = true;
			state->m_response_body->set_ready();
		}
		std::move(handler)(error, std::move(channel));
	});
}

bool server_exchange_state::response_started() const noexcept
{
	return m_impl->m_response_started or m_impl->m_response_pending;
}

const request_head &server_exchange_state::request() const noexcept
{
	return m_impl->m_request;
}

body_reader_state_ptr server_exchange_state::request_body() const noexcept
{
	return m_impl->m_request_body;
}

body_writer_state_ptr server_exchange_state::response_body() const noexcept
{
	return m_impl->m_response_body;
}

const parameter_view &server_exchange_state::path_parameters() const noexcept
{
	return m_impl->m_path_parameters;
}

const parameter_view &server_exchange_state::query_parameters() const noexcept
{
	return m_impl->m_query_parameters;
}

app_session_ptr server_exchange_state::find_session()
{
	if( m_impl->m_app_session and m_impl->m_app_session->is_valid() )
		return m_impl->m_app_session;

	if( not m_impl->m_sessions )
		return {};

	const auto config = m_impl->m_sessions->config();
	auto cookies = parse_cookie_fields(m_impl->m_request.headers);

	if( not cookies )
		return {};

	for(auto &[key, value] : *cookies)
	{
		if( key != config.cookie_name )
			continue;

		m_impl->m_app_session = m_impl->m_sessions->get(value.to_string());
		break;
	}
	return m_impl->m_app_session;
}

app_session_ptr server_exchange_state::session()
{
	if( auto current = find_session() )
	{
		current->refresh();
		return current;
	}
	if( not m_impl->m_sessions )
		return {};

	m_impl->m_app_session = m_impl->m_sessions->make();
	m_impl->m_set_session_cookie = true;
	return m_impl->m_app_session;
}

void server_exchange_state::cancel() noexcept
{
	if( m_impl->m_duplex_taken or (m_impl->m_stream and m_impl->m_stream->reusable()) )
		return ;

	m_impl->m_request_body->cancel();
	m_impl->m_response_body->cancel();

	if( m_impl->m_stream )
		m_impl->m_stream->cancel();
}

protocol server_exchange_state::selected_protocol() const noexcept
{
	return m_impl->m_stream ?
		m_impl->m_stream->selected_protocol() : protocol::v1_1;
}

stream_capabilities server_exchange_state::capabilities() const noexcept
{
	return m_impl->m_stream ? m_impl->m_stream->capabilities() : stream_capabilities{};
}

std::string server_exchange_state::remote_address() const
{
	auto endpoint = remote_endpoint();
	if( not endpoint )
		return {};
	return endpoint->address().to_string();
}

uint16_t server_exchange_state::remote_port() const noexcept
{
	auto endpoint = remote_endpoint();
	if( not endpoint )
		return 0;
	return endpoint->port();
}

sys_expected<asio::ip::tcp::endpoint>
server_exchange_state::remote_endpoint() const noexcept
{
	if( not m_impl->m_stream )
		return sys_unexpected(make_error_code(errc::operation_not_permitted));

	error_code error;
	auto endpoint = m_impl->m_stream->remote_endpoint(error);

	if( error )
		return sys_unexpected(error);
	return endpoint;
}

sys_expected<asio::ip::tcp::endpoint>
server_exchange_state::local_endpoint() const noexcept
{
	if( not m_impl->m_stream )
		return sys_unexpected(make_error_code(errc::operation_not_permitted));

	error_code error;
	auto endpoint = m_impl->m_stream->local_endpoint(error);

	if( error )
		return sys_unexpected(error);
	return endpoint;
}

const std::filesystem::path &server_exchange_state::resource_root() const noexcept
{
	return m_impl->m_resource_root;
}

void *server_exchange_state::protocol_extension(const std::type_info &type) noexcept
{
	return m_impl->m_stream ?
		m_impl->m_stream->protocol_extension(type) : nullptr;
}

server_exchange_state_ptr make_server_exchange_state(session_stream_ptr stream, request_head request,
	parameter_view path_parameters, parameter_view query_parameters, app_session_manager_ptr sessions,
	std::filesystem::path resource_root, bool automatic_compression, uint64_t compression_minimum_size)
{
	return std::make_shared<server_exchange_state>(
		std::move(stream), std::move(request), std::move(path_parameters), std::move(query_parameters),
		std::move(sessions), std::move(resource_root), automatic_compression, compression_minimum_size
	);
}

} //namespace riwo::http::detail
