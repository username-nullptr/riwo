// SPDX-FileCopyrightText: 2025-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#if defined(_WIN32) && !defined(SPDLOG_WCHAR_FILENAMES)
# define SPDLOG_WCHAR_FILENAMES
#endif

#include "logger.h"
#include <spdlog/pattern_formatter.h>
#include <spdlog/spdlog.h>
#include <spdlog/async.h>

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/sinks/sink.h>

#include <riwo/core/async_expected.h>
#include <riwo/core/shared_mutex.h>
#include <riwo/core/executable.h>

#include <spdlog/details/os.h>
#include <unordered_set>
#include <cmath>

namespace riwo::toolkit { namespace
{

using self_level_t = logger::level_t;
using spd_level_t = spdlog::level::level_enum;

constexpr auto
	g_daily_log    = ".daily_log"   ,
	g_warning_log  = ".warning_log" ,
	g_error_log    = ".error_log"   ,
	g_critical_log = ".critical_log";

using flush_ticket_t = uint64_t;

// spdlog before 1.14 posts async flush requests without waiting for their
// completion. Use a private single-worker queue and an in-band marker so
// logger::flush() keeps its synchronous contract on every supported version.
constexpr std::string_view g_flush_barrier_name =
	"\x1friwo.logger.flush-barrier\x1f";

[[nodiscard]] bool equal_string_view(
	spdlog::string_view_t lhs, std::string_view rhs) noexcept
{
	return lhs.size() == rhs.size() and
		std::memcmp(lhs.data(), rhs.data(), rhs.size()) == 0;
}

[[nodiscard]] std::shared_ptr<spdlog::details::thread_pool> file_logger_thread_pool()
{
	// Logger instances intentionally have process lifetime. Keep their shared
	// worker pool under the same policy: destroying a function-static pool while
	// riwo.toolkit is being detached makes MinGW join its worker under the Windows
	// loader lock and deadlocks process shutdown. The indirection also leaves a
	// stable pool for every logger without creating one worker per logger.
	static const auto *pool = new std::shared_ptr (
		std::make_shared<spdlog::details::thread_pool>(8192, 1)
	);
	return *pool;
}

size_t utf8_sequence_size(std::string_view text)
{
	const auto first = static_cast<unsigned char>(text.front());
	size_t count = 0;

	if( first >= 0xc2 and first <= 0xdf )
		count = 2;

	else if( first >= 0xe0 and first <= 0xef )
		count = 3;

	else if( first >= 0xf0 and first <= 0xf4 )
		count = 4;

	if( count == 0 or text.size() < count )
		return 0;

	if( auto second = static_cast<unsigned char>(text[1]);
		(first == 0xe0 and second < 0xa0) or (first == 0xed and second > 0x9f) or
		(first == 0xf0 and second < 0x90) or (first == 0xf4 and second > 0x8f) )
		return 0;

	for(size_t i=1; i<count; ++i)
	{
		if( (static_cast<unsigned char>(text[i]) & 0xc0) != 0x80 )
			return 0;
	}
	return count;
}

void append_json_string(std::string &out, std::string_view text)
{
	constexpr std::string_view hex = "0123456789abcdef";
	out += '"';

	while( not text.empty() )
	{
		if( auto byte = static_cast<unsigned char>(text.front());
			byte == '"' or byte == '\\' )
		{
			out += '\\';
			out += text.front();
		}
		else if( byte < 0x20 )
		{
			out += "\\u00";
			out += hex[static_cast<size_t>(byte >> 4)];
			out += hex[static_cast<size_t>(byte & 0x0f)];
		}
		else if( byte < 0x80 )
			out += text.front();

		else if( const auto count = utf8_sequence_size(text); count != 0 )
		{
			out.append(text.substr(0, count));
			text.remove_prefix(count);
			continue;
		}
		else
			out += "\\ufffd";

		text.remove_prefix(1);
	}
	out += '"';
}

void append_fields(std::string &out, const logger::fields_t *context)
{
	out += '{';
	if( context )
	{
		bool first = true;
		for(const auto &[key, value] : *context)
		{
			if( not std::exchange(first, false) )
				out += ',';

			append_json_string(out, key);
			out += ':';

			std::visit([&]<typename Item>(const Item &item)
			{
				using item_t = std::remove_cvref_t<Item>;
				if constexpr( std::same_as<item_t,std::string> )
					append_json_string(out, item);

				else if constexpr( std::same_as<item_t,double> )
					out += std::isfinite(item) ? std::format("{}", item) : "null";
				else
					out += std::format("{}", item);
			},
			value);
		}
	}
	out += '}';
}

std::string make_json_record(std::string_view name, spd_level_t level,
	const logger::source_loc &loc, std::string_view message, const logger::fields_t *context)
{
	auto timestamp = std::chrono::floor
		<std::chrono::milliseconds>(std::chrono::system_clock::now());

	auto seconds = std::chrono::floor<std::chrono::seconds>(timestamp);
	auto utc = spdlog::details::os::gmtime(std::chrono::system_clock::to_time_t(seconds));

	auto out = std::format(R"({{"timestamp":"{:04}-{:02}-{:02}T{:02}:{:02}:{:02}.{:03}Z","logger":)",
		utc.tm_year + 1900, utc.tm_mon + 1, utc.tm_mday, utc.tm_hour, utc.tm_min, utc.tm_sec,
		(timestamp - seconds).count()
	);
	append_json_string(out, name);
	out += ",\"level\":";

	const auto label = spdlog::level::to_string_view(level);
	append_json_string(out, {label.data(), label.size()});

	out += ",\"message\":";
	append_json_string(out, message);

	if( loc.file )
	{
		out += ",\"file\":";
		append_json_string(out, loc.file);
		out += ",\"line\":" + std::to_string(loc.line);
	}
	if( loc.func )
	{
		out += ",\"function\":";
		append_json_string(out, loc.func);
	}
	out += ",\"fields\":";
	append_fields(out, context);

	out += '}';
	return out;
}

class RIWO_DECL_HIDDEN flush_barrier
{
public:
	virtual ~flush_barrier() = default;
	[[nodiscard]] virtual flush_ticket_t next_ticket() = 0;
	virtual void wait(flush_ticket_t ticket) = 0;
};

template <typename Sink>
class RIWO_DECL_HIDDEN synchronous_flush_sink final :
	public spdlog::sinks::sink, public flush_barrier
{
public:
	template <typename...Args>
	explicit synchronous_flush_sink(Args&&...args) :
		m_sink(std::make_shared<Sink>(std::forward<Args>(args)...)) {}

	void log(const spdlog::details::log_msg &msg) override
	{
		flush_ticket_t ticket = 0;
		if( not is_flush_barrier(msg, ticket) )
		{
			m_sink->log(msg);
			return;
		}
		std::exception_ptr error;
		try {
			m_sink->flush();
		}
		catch(...) {
			error = std::current_exception();
		}
		{
			std::lock_guard locker(m_mutex);
			m_completed.emplace(ticket);
		}
		m_condition.notify_all();

		if( error )
			std::rethrow_exception(error);
	}

	void flush() override {
		m_sink->flush();
	}

	void set_pattern(const std::string &pattern) override {
		m_sink->set_pattern(pattern);
	}

	void set_formatter(std::unique_ptr<spdlog::formatter> formatter) override {
		m_sink->set_formatter(std::move(formatter));
	}

	[[nodiscard]] flush_ticket_t next_ticket() override
	{
		std::lock_guard locker(m_mutex);
		return ++m_next_ticket;
	}

	void wait(flush_ticket_t ticket) override
	{
		std::unique_lock locker(m_mutex);
		m_condition.wait(locker, [this, ticket] {
			return m_completed.contains(ticket);
		});
		m_completed.erase(ticket);
	}

private:
	[[nodiscard]] static bool is_flush_barrier
	(const spdlog::details::log_msg &msg, flush_ticket_t &ticket) noexcept
	{
		if( not equal_string_view(msg.logger_name, g_flush_barrier_name) )
			return false;

		auto begin = msg.payload.data();
		auto end = begin + msg.payload.size();

		auto result = std::from_chars(begin, end, ticket);
		return result.ec == std::errc() and result.ptr == end;
	}

private:
	std::shared_ptr<sink> m_sink;
	std::mutex m_mutex;

	std::condition_variable m_condition;
	std::unordered_set<flush_ticket_t> m_completed;

	flush_ticket_t m_next_ticket = 0;
};

} //namespace

class RIWO_DECL_HIDDEN logger::impl
{
	RIWO_DISABLE_COPY_MOVE(impl)

public:
	using logger_ptr = std::shared_ptr<spdlog::logger>;

	struct file_logger
	{
		logger_ptr object;
		std::shared_ptr<flush_barrier> barrier;
	};

	using file_loggers = std::array<file_logger,4>;

	explicit impl(std::string name) :
		m_name(std::move(name))
	{
		m_terminal_logger = std::make_shared<spdlog::logger>(m_name,
			std::make_shared<spdlog::sinks::stdout_color_sink_mt>()
		);
		apply_config(m_file_loggers, m_config);
	}

	~impl()
	{
		for(auto &file : m_file_loggers)
		{
			if( file.object )
				spdlog::drop(file.object->name());
		}
	}

public:
	[[nodiscard]] bool enabled(spd_level_t level) const noexcept
	{
		if( m_terminal_logger->should_log(level) or
			(m_file_loggers[0].object and m_file_loggers[0].object->should_log(level)) )
			return true;

		for(size_t index = 1; index < m_file_loggers.size(); ++index)
		{
			const auto &logger = m_file_loggers[index].object;
			if( logger and logger->level() == level )
				return true;
		}
		return false;
	}

	void flush()
	{
		m_terminal_logger->flush();
		for(const auto &file : m_file_loggers)
		{
			if( not file.object )
				continue;

			auto ticket = file.barrier->next_ticket();
			auto payload = std::to_string(ticket);

			spdlog::details::log_msg marker (
				spdlog::string_view_t(g_flush_barrier_name.data(), g_flush_barrier_name.size()),
				spd_level_t::trace,
				spdlog::string_view_t(payload.data(), payload.size())
			);
			auto async_logger = std::static_pointer_cast<spdlog::async_logger>(file.object);

			file_logger_thread_pool()->post_log (
				std::move(async_logger), marker, spdlog::async_overflow_policy::block
			);
			file.barrier->wait(ticket);
		}
	}

	[[nodiscard]] sys_expected<> set_config(config_t conf)
	{
		if( not conf.path.empty() and not valid_rotation(conf) )
			return sys_unexpected(make_system_error_code(std::errc::invalid_argument));

		if( m_config.output_format != conf.output_format )
			flush();

		if( m_config.path == conf.path )
			apply_config(m_file_loggers, conf);
		else
		{
			file_loggers replacement {};
			if( not conf.path.empty() )
			{
				auto path = executable::resolve(conf.path);
				if( not path )
					return sys_unexpected(path.error());

				std::error_code error {};
				std::filesystem::create_directories(*path / "daily", error);

				if( error )
					return sys_unexpected(error_code(error));

				replacement = open_file_loggers(*path, conf);
			}
			replace_file_loggers(std::move(replacement), conf);
		}
		m_config = std::move(conf);
		return {};
	}

	[[nodiscard]] static spd_level_t conf_level(self_level_t lv) noexcept
	{
		switch(lv)
		{
			case self_level_t::off     : return spd_level_t::off     ;
			case self_level_t::critical: return spd_level_t::critical;
			case self_level_t::error   : return spd_level_t::err     ;
			case self_level_t::warning : return spd_level_t::warn    ;
			case self_level_t::info    : return spd_level_t::info    ;
			case self_level_t::debug   : return spd_level_t::debug   ;
			case self_level_t::trace   : return spd_level_t::trace   ;
			default: break;
		}
		return spd_level_t::off;
	}

private:
	[[nodiscard]] static bool valid_rotation(const config_t &conf) noexcept
	{
		// spdlog's rotating sink requires a nonzero size and at most 200000 files.
		constexpr size_t max_files = 200000;
		return conf.max_file_size.warning != 0 and conf.max_file_count.warning <= max_files and
			conf.max_file_size.error != 0 and conf.max_file_count.error <= max_files and
			conf.max_file_size.critical != 0 and conf.max_file_count.critical <= max_files;
	}

	template <typename Sink, typename...Args>
	[[nodiscard]] static file_logger open_file_logger(std::string name, Args&&...args)
	{
		auto sink = std::make_shared<synchronous_flush_sink<Sink>>(
			std::forward<Args>(args)...
		);
		auto object = std::make_shared<spdlog::async_logger>(
			std::move(name), sink, file_logger_thread_pool(),
			spdlog::async_overflow_policy::block
		);
		return {std::move(object), std::move(sink)};
	}

	[[nodiscard]] file_loggers open_file_loggers(
		const std::filesystem::path &path, const config_t &conf) const
	{
		return {
			open_file_logger<spdlog::sinks::daily_file_sink_mt>(
				m_name + g_daily_log, (path / "daily" / "daily.log").native(), 0, 0),
			open_file_logger<spdlog::sinks::rotating_file_sink_mt>(
				m_name + g_warning_log, (path / "warning.log").native(),
				conf.max_file_size.warning, conf.max_file_count.warning),
			open_file_logger<spdlog::sinks::rotating_file_sink_mt>(
				m_name + g_error_log, (path / "error.log").native(),
				conf.max_file_size.error, conf.max_file_count.error),
			open_file_logger<spdlog::sinks::rotating_file_sink_mt>(
				m_name + g_critical_log, (path / "critical.log").native(),
				conf.max_file_size.critical, conf.max_file_count.critical)
		};
	}

	void replace_file_loggers(file_loggers replacement, const config_t &conf)
	{
		std::array<logger_ptr,4> removed {};
		try {
			for(size_t index = 0; index < replacement.size(); ++index)
			{
				const auto &current = m_file_loggers[index].object;
				if( current and spdlog::get(current->name()) == current )
				{
					spdlog::drop(current->name());
					removed[index] = current;
				}
				if( const auto &next = replacement[index].object )
					spdlog::initialize_logger(next);
			}
			apply_config(replacement, conf);
		}
		catch(...) {
			for(size_t index = 0; index < replacement.size(); ++index)
			{
				const auto &next = replacement[index].object;
				try {
					if( next and spdlog::get(next->name()) == next )
						spdlog::drop(next->name());
					if( const auto &previous = removed[index] )
						spdlog::register_logger(previous);
				}
				catch(...) {
					// Keep the original error and retain the active Riwo sinks.
				}
			}
			throw;
		}
		m_file_loggers = std::move(replacement);
	}

	class RIWO_DECL_HIDDEN dy_tz_flag_formatter : public spdlog::custom_flag_formatter
	{
	public:
		void format(const spdlog::details::log_msg&, const std::tm&, spdlog::memory_buf_t &dest) override
		{
			auto local_time = time(nullptr);
			tm tm_gmt {};
#ifdef _WIN32
			gmtime_s(&tm_gmt, &local_time);
#else
			gmtime_r(&local_time, &tm_gmt);
#endif
			auto gmt_time = mktime(&tm_gmt);
			auto offset_seconds = local_time - gmt_time;
			auto minutes = std::abs(offset_seconds) / 60;

			auto text = std::format("{}{:02d}:{:02d}",
				offset_seconds >= 0 ? "+" : "-",
				minutes / 60, minutes - minutes / 60 * 60
			);
			dest.append(text.begin(), text.end());
		}

		[[nodiscard]] std::unique_ptr<custom_flag_formatter> clone() const override {
			return spdlog::details::make_unique<dy_tz_flag_formatter>();
		}
	};

	class RIWO_DECL_HIDDEN logger_name_flag_formatter : public spdlog::custom_flag_formatter
	{
	public:
		void format(const spdlog::details::log_msg &ctx, const std::tm&, spdlog::memory_buf_t &dest) override {
			dest.append(ctx.logger_name.begin(), ctx.logger_name.end());
		}
		[[nodiscard]] std::unique_ptr<custom_flag_formatter> clone() const override {
			return spdlog::details::make_unique<logger_name_flag_formatter>();
		}
	};

	[[nodiscard]] static std::unique_ptr<spdlog::formatter> make_formatter(time_mode_t time_mode)
	{
		std::unique_ptr<spdlog::pattern_formatter> formatter {};
		if( time_mode == time_mode_t::utc )
		{
			formatter = std::make_unique<spdlog::pattern_formatter>(spdlog::pattern_time_type::utc);
			formatter->add_flag<logger_name_flag_formatter>('+');
			formatter->set_pattern("[%^%l%$]-[UTC %Y-%m-%d %H:%M:%S.%e]-[%+][%s:%#] %v");
		}
		else if( time_mode == time_mode_t::local )
		{
			formatter = std::make_unique<spdlog::pattern_formatter>(spdlog::pattern_time_type::local);
			formatter->add_flag<logger_name_flag_formatter>('+');
			formatter->set_pattern("[%^%l%$]-[Local %Y-%m-%d %H:%M:%S.%e]-[%+][%s:%#] %v");
		}
		else if( time_mode == time_mode_t::utc_tz )
		{
			formatter = std::make_unique<spdlog::pattern_formatter>(
				spdlog::pattern_time_type::utc
			);
			formatter->add_flag<dy_tz_flag_formatter>('*');
			formatter->add_flag<logger_name_flag_formatter>('+');
			formatter->set_pattern("[%^%l%$]-[UTC %Y-%m-%d %H:%M:%S.%e %*]-[%+][%s:%#] %v");
		}
		else /* if( time_mode == time_mode_t::local_tz ) */
		{
			formatter = std::make_unique<spdlog::pattern_formatter>(spdlog::pattern_time_type::local);
			formatter->add_flag<dy_tz_flag_formatter>('*');
			formatter->add_flag<logger_name_flag_formatter>('+');
			formatter->set_pattern("[%^%l%$]-[Local %Y-%m-%d %H:%M:%S.%e UTC%*]-[%+][%s:%#] %v");
		}
		return formatter;
	}

	void apply_config(const file_loggers &files, const config_t &conf) const
	{
		std::unique_ptr<spdlog::formatter> terminal_formatter;
		if( conf.output_format == output_format_t::json_lines )
			terminal_formatter = std::make_unique<spdlog::pattern_formatter>("%v");
		else
			terminal_formatter = make_formatter(conf.time_mode);

		std::array<std::unique_ptr<spdlog::formatter>,4> formatters {};
		for(size_t index = 0; index < files.size(); ++index)
		{
			if( files[index].object )
				formatters[index] = terminal_formatter->clone();
		}
		m_terminal_logger->set_formatter(std::move(terminal_formatter));
		m_terminal_logger->set_level(conf_level(conf.level.console));
		m_terminal_logger->flush_on(spd_level_t::warn);

		const std::array levels {
			conf_level(conf.level.daily),
			spd_level_t::warn,
			spd_level_t::err,
			spd_level_t::critical
		};
		for(size_t i=0; i<files.size(); ++i)
		{
			if( const auto &logger = files[i].object )
			{
				logger->set_formatter(std::move(formatters[i]));
				logger->set_level(levels[i]);
				logger->flush_on(i == 0 ? spd_level_t::warn : levels[i]);
			}
		}
	}

public:
	mutable std::shared_mutex m_mutex;

	logger_ptr m_terminal_logger {};
	file_loggers m_file_loggers {};

	std::string m_name {};
	config_t m_config {};
};

logger::source_loc::source_loc(const char *source_file, const char *source_func, int source_line) :
	file(source_file), func(source_func), line(source_line)
{

}

logger::logger(std::string name) :
	m_impl(new impl(std::move(name)))
{

}

logger::~logger()
{
	delete m_impl;
}

namespace
{

struct RIWO_DECL_HIDDEN no_deleter {
	void operator()(logger*) const {}
};

using logger_ptr = std::unique_ptr<logger, no_deleter>;

std::map<std::string, logger_ptr, std::less<>> g_instances;

// Logger creation clones and configures spdlog sinks; names() also allocates.
shared_mutex g_instances_lock;

} //namespace

std::vector<std::string> logger::names() noexcept
{
	std::vector<std::string> names {};
	std::shared_lock locker(g_instances_lock);

	names.reserve(g_instances.size());
	for(auto &pair : g_instances)
		names.emplace_back(pair.first);
	return names;
}

logger &logger::instance(std::string_view name, bool create)
{
	// Instance objects and map keys remain valid for the process lifetime.
	struct cache_t {
		std::string_view name {};
		logger *object = nullptr;
	};
	thread_local cache_t cache;
	if( cache.object and cache.name == name )
		return *cache.object;
	{
		std::shared_lock locker(g_instances_lock);
		if( auto it = g_instances.find(name); it != g_instances.end() )
		{
			cache = {it->first, it->second.get()};
			return *it->second;
		}
	}
	if( create )
	{
		std::unique_lock locker(g_instances_lock);
		if( auto it = g_instances.find(name); it != g_instances.end() )
		{
			cache = {it->first, it->second.get()};
			return *it->second;
		}
		std::string logger_name(name);
		logger_ptr object(new logger(logger_name), no_deleter());

		auto it = g_instances.emplace(std::move(logger_name), std::move(object)).first;
		cache = {it->first, it->second.get()};
		return *it->second;
	}
	runtime_error::loc_throw(std::format (
		"riwo::toolkit::logger::instance: Instance '{}' is not exist.", name
	));
	// return {};
}

logger &logger::instance()
{
	return instance("default");
}

sys_expected<> logger::set_config(config_t conf)
{
	try {
		std::unique_lock lock(m_impl->m_mutex);
		return m_impl->set_config(std::move(conf));
	}
	catch(...) {
		return sys_unexpected(exception_error(std::current_exception()));
	}
}

logger::config_t logger::config() const noexcept
{
	std::shared_lock lock(m_impl->m_mutex);
	return m_impl->m_config;
}

logger &logger::flush()
{
	std::unique_lock lock(m_impl->m_mutex);
	m_impl->flush();
	return *this;
}

std::string_view logger::name() const noexcept
{
	return m_impl->m_name;
}

bool logger::_enabled(level_t lv) const noexcept
{
	std::shared_lock lock(m_impl->m_mutex);
	return m_impl->enabled(impl::conf_level(lv));
}

logger &logger::write_fields(level_t lv, const source_loc &loc, std::string_view msg, const fields_t &context)
{
	check_level(lv);
	_log(lv, loc, msg, &context);
	return *this;
}

void logger::_log(level_t lv, const source_loc &loc, std::string_view msg, const fields_t *context) const
{
	std::shared_lock lock(m_impl->m_mutex);
	spdlog::source_loc src_loc {loc.file, loc.line, loc.func};

	auto conf_lv = impl::conf_level(lv);
	if( not m_impl->enabled(conf_lv) )
		return;

	std::string text {};
	if( m_impl->m_config.output_format == output_format_t::json_lines )
		text = make_json_record(m_impl->m_name, conf_lv, loc, msg, context);
	else
	{
		while( not msg.empty() and msg.front() >= 1 and msg.front() <= 32 )
			msg.remove_prefix(1);

		while( not msg.empty() and msg.back() >= 1 and msg.back() <= 32 )
			msg.remove_suffix(1);

		text.reserve(msg.size() + 4);
		text = m_impl->m_config.line_break ? ": \n" : ": ";
		text.append(msg);

		if( context and not context->empty() )
		{
			text += ' ';
			append_fields(text, context);
		}
		if( m_impl->m_config.line_break )
			text.push_back('\n');
	}
	if( m_impl->m_terminal_logger->should_log(conf_lv) )
		m_impl->m_terminal_logger->log(src_loc, conf_lv, text);

	if( auto &daily_logger = m_impl->m_file_loggers[0].object )
	{
		if( daily_logger->should_log(conf_lv) )
			daily_logger->log(src_loc, conf_lv, text);
	}
	for(size_t i=1; i<m_impl->m_file_loggers.size(); i++)
	{
		auto &file_logger = m_impl->m_file_loggers[i].object;

		if( not file_logger or file_logger->level() != conf_lv )
			continue;

		file_logger->log(src_loc, conf_lv, text);
	}
}

void logger::check_level(level_t lv)
{
	if( lv != level_t::trace and
		lv != level_t::debug and
		lv != level_t::info and
		lv != level_t::warning and
		lv != level_t::error and
		lv != level_t::critical )
	{
		runtime_error::loc_throw(std::format (
			"logger: Code bug: Invalid level: {}.", lv
		));
	}
}

} //namespace riwo::toolkit
