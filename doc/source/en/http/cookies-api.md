The HTTP client can store `Set-Cookie` response fields and select matching cookies for later requests. The jar is an in-memory, thread-safe store that can be shared by clients through `std::shared_ptr`.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/client/cookie_jar.h>` for the jar and `<riwo/http/protocol/cookie.h>` for cookie values and serialization. Link the HTTP component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Declarations {#declarations}

The reference below covers cookie value types, parsing and serialization, the in-memory jar, and HTTP client integration.

## Cookie values {#cookie-values}

### `riwo::http::cookie_pair` and `cookie_extension` {#cookie-value-types}

#### `riwo::http::cookie_pair` {#cookie-pair}

{{signature:riwo.http.cookie-pair}}

Holds one name and value from an HTTP Cookie request header.

#### `riwo::http::cookie_extension` {#cookie-extension}

{{signature:riwo.http.cookie-extension}}

Represents an additional Set-Cookie attribute and its optional value.

#### `riwo::http::cookie_pair::name` {#cookie-pair-name}

{{signature:riwo.http.cookie-pair.name}}

Name serialized before the equals sign in the Cookie field.

#### `riwo::http::cookie_pair::value` {#cookie-pair-value}

{{signature:riwo.http.cookie-pair.value}}

Value serialized after the name and equals sign.

#### `riwo::http::cookie_extension::name` {#cookie-extension-name}

{{signature:riwo.http.cookie-extension.name}}

Token written as the name of the extension attribute.

#### `riwo::http::cookie_extension::value` {#cookie-extension-value}

{{signature:riwo.http.cookie-extension.value}}

`cookie_pair` owns one request cookie name and value. `cookie_extension` owns an attribute name and an optional value for attributes not modeled by `response_cookie`.

#### `riwo::http::response_cookie` {#response-cookie}

`<riwo/http/protocol/cookie.h>`

{{signature:riwo.http.response-cookie}}

Models one Set-Cookie response field before domain, path, and expiry are resolved by a jar.

#### `riwo::http::response_cookie::name` {#response-cookie-name}

{{signature:riwo.http.response-cookie.name}}

Cookie identifier sent in the Set-Cookie name-value pair.

#### `riwo::http::response_cookie::value` {#response-cookie-value}

{{signature:riwo.http.response-cookie.value}}

Payload sent in the Set-Cookie name-value pair.

#### `riwo::http::response_cookie::domain` {#response-cookie-domain}

{{signature:riwo.http.response-cookie.domain}}

Optional Domain attribute. Without it, jar storage uses the origin host as the host-only scope.

#### `riwo::http::response_cookie::path` {#response-cookie-path}

{{signature:riwo.http.response-cookie.path}}

Optional Path attribute. If omitted, the jar derives scope from the origin path.

#### `riwo::http::response_cookie::expires` {#response-cookie-expires}

{{signature:riwo.http.response-cookie.expires}}

Optional absolute expiration timestamp. A supplied Max-Age takes precedence during storage.

#### `riwo::http::response_cookie::max_age` {#response-cookie-max-age}

{{signature:riwo.http.response-cookie.max-age}}

Optional relative lifetime in seconds. A nonpositive value removes a matching stored cookie.

#### `riwo::http::response_cookie::same_site` {#response-cookie-same-site}

{{signature:riwo.http.response-cookie.same-site}}

Sets the serialized SameSite attribute. The unspecified value omits it.

#### `riwo::http::response_cookie::secure` {#response-cookie-secure}

{{signature:riwo.http.response-cookie.secure}}

Adds Secure and restricts jar use to secure targets.

#### `riwo::http::response_cookie::http_only` {#response-cookie-http-only}

{{signature:riwo.http.response-cookie.http-only}}

Adds HttpOnly so a jar can withhold the cookie in a non-HTTP context.

#### `riwo::http::response_cookie::extensions` {#response-cookie-extensions}

{{signature:riwo.http.response-cookie.extensions}}

Use this owning value to parse, construct or serialize a `Set-Cookie` response field. `domain` and `path` are optional attributes. `max_age` takes precedence over `expires` when the jar stores a cookie. `same_site` defaults to `unspecified`; `secure` and `http_only` default to `false`. Unknown attributes can be kept in `extensions` and serialized again.

The jar validates cookie names, size, secure attributes, the origin and any explicit domain before storage. It computes a default path from the origin URL when no valid path attribute is supplied. A cookie with a non-positive `max_age`, or an `expires` time in the past, removes a matching stored cookie. `__Secure-`, `__Host-`, `__Http-` and `__Host-Http-` prefixes have additional validation rules.

#### `riwo::http::cookie_same_site` {#cookie-same-site}

`<riwo/http/protocol/cookie.h>`

{{signature:riwo.http.cookie-same-site}}

`strict`, `lax` and `none` represent the corresponding SameSite values. `unspecified` leaves the attribute absent. A `none` cookie must also be secure to pass the jar's validation.

#### `riwo::http::cookie_site_context` {#cookie-site-context}

`<riwo/http/client/cookie_jar.h>`

{{signature:riwo.http.cookie-site-context}}

The default `non_browser` context skips SameSite navigation filtering. `same_site` identifies a same-site request. For `cross_site` requests the jar rejects `Strict` cookies and admits `Lax` and unspecified cookies only on a top-level navigation using a safe HTTP method in an HTTP API context. A cookie marked `None` does not receive that cross-site restriction.

#### `riwo::http::cookie_request_context` {#cookie-request-context}

{{signature:riwo.http.cookie-request-context}}

Pass this context to `cookie_jar::select()`. By default the request uses `non_browser`, the GET method and an HTTP API, with top-level navigation disabled. Set the fields to match the actual request. The `http_api` flag also controls visibility of `HttpOnly` cookies.

#### `riwo::http::cookie_request_context::site` {#cookie-request-context-site}

{{signature:riwo.http.cookie-request-context.site}}

Determines whether SameSite filtering is applied to a cross-site request.

#### `riwo::http::cookie_request_context::request_method` {#cookie-request-context-request-method}

{{signature:riwo.http.cookie-request-context.request-method}}

Method checked for safety during SameSite processing of a qualifying navigation.

#### `riwo::http::cookie_request_context::top_level_navigation` {#cookie-request-context-top-level-navigation}

{{signature:riwo.http.cookie-request-context.top-level-navigation}}

Marks a navigation as top-level for cross-site SameSite checks.

#### `riwo::http::cookie_request_context::http_api` {#cookie-request-context-http-api}

{{signature:riwo.http.cookie-request-context.http-api}}

True for HTTP API access. A false value excludes HttpOnly cookies.

#### `riwo::http::cookie_entry` {#cookie-entry}

{{signature:riwo.http.cookie-entry}}

Resolved cookie record returned in a jar snapshot, with actual scope, expiry, and ordering metadata.

#### `riwo::http::cookie_entry::name` {#cookie-entry-name}

{{signature:riwo.http.cookie-entry.name}}

Stored name used with domain and path to identify a cookie record.

#### `riwo::http::cookie_entry::value` {#cookie-entry-value}

{{signature:riwo.http.cookie-entry.value}}

Value copied into the Cookie request field when the entry matches.

#### `riwo::http::cookie_entry::domain` {#cookie-entry-domain}

{{signature:riwo.http.cookie-entry.domain}}

Canonical host or domain scope used when matching targets.

#### `riwo::http::cookie_entry::path` {#cookie-entry-path}

{{signature:riwo.http.cookie-entry.path}}

Resolved request-path scope stored for matching.

#### `riwo::http::cookie_entry::expires` {#cookie-entry-expires}

{{signature:riwo.http.cookie-entry.expires}}

Resolved absolute expiry. An empty optional has no stored expiration date.

#### `riwo::http::cookie_entry::same_site` {#cookie-entry-same-site}

{{signature:riwo.http.cookie-entry.same-site}}

Stored SameSite policy checked against the request context.

#### `riwo::http::cookie_entry::secure` {#cookie-entry-secure}

{{signature:riwo.http.cookie-entry.secure}}

True when selection requires a secure target scheme.

#### `riwo::http::cookie_entry::http_only` {#cookie-entry-http-only}

{{signature:riwo.http.cookie-entry.http-only}}

True when selection requires an HTTP API context.

#### `riwo::http::cookie_entry::host_only` {#cookie-entry-host-only}

{{signature:riwo.http.cookie-entry.host-only}}

Requires an exact host match when true, rather than allowing matching subdomains.

#### `riwo::http::cookie_entry::persistent` {#cookie-entry-persistent}

{{signature:riwo.http.cookie-entry.persistent}}

Marks a cookie with a supplied lifetime or expiration date.

#### `riwo::http::cookie_entry::creation_index` {#cookie-entry-creation-index}

{{signature:riwo.http.cookie-entry.creation-index}}

Stable creation sequence used to break selection-order ties. Replacing a record preserves this index.

#### `riwo::http::cookie_entry::last_access_index` {#cookie-entry-last-access-index}

{{signature:riwo.http.cookie-entry.last-access-index}}

An entry contains the normalized domain and path used for matching, its expiry and security flags, whether its domain is host-only, and whether it was created with a persistence attribute. `creation_index` and `last_access_index` describe the jar's ordering and eviction state. Read entries through the owning snapshots returned by `entries()`.

### Parsing and serialization {#cookie-utilities}

#### `parse_cookie_fields()` {#parse-cookie-fields}

`<riwo/http/protocol/cookie.h>`

{{signature:riwo.http.parse-cookie-fields}}

Parses request `Cookie` fields into name/value pairs. A malformed field returns an error in `sys_expected`. Use this for protocol-level handling when a cookie jar is unnecessary.

#### `parse_set_cookie()` {#parse-set-cookie}

`<riwo/http/protocol/cookie.h>`

{{signature:riwo.http.parse-set-cookie}}

Parses one `Set-Cookie` field. It returns a `response_cookie` value or a parse error. Pass the result to `cookie_jar::store()` to apply origin and storage-policy checks.

#### `serialize_cookie()` and `serialize_set_cookie()` {#serialize-cookie}

`<riwo/http/protocol/cookie.h>`

{{signature:riwo.http.serialize-cookie}}

`serialize_cookie()` writes request cookie pairs. `serialize_set_cookie()` writes one response cookie and may throw `std::invalid_argument` for invalid input. `set_cookie()` appends a serialized response cookie to the supplied fields.

#### `riwo::http::serialize_set_cookie` {#serialize-set-cookie}

{{signature:riwo.http.serialize-set-cookie}}

Formats one response cookie as a Set-Cookie field value. Invalid names or attributes can throw `riwo::invalid_argument`.

#### `riwo::http::set_cookie` {#set-cookie}

{{signature:riwo.http.set-cookie}}

Appends a serialized Set-Cookie field to the response headers without replacing other cookies.

## Store and select cookies {#cookie-jar}

Call `store()` with the response origin. Before the next request, call `select()` with its target URL and request context.

### `riwo::http::cookie_jar` {#cookie-jar-type}

`<riwo/http/client/cookie_jar.h>`

{{signature:riwo.http.cookie-jar}}

Stores accepted response cookies and selects request pairs by host, path, and context.

#### `riwo::http::cookie_jar::cookie_jar` {#cookie-jar-constructor}

{{signature:riwo.http.cookie-jar.constructor}}

Creates an empty jar using the supplied limits and validation callback.

#### `riwo::http::cookie_jar::~cookie_jar` {#cookie-jar-destructor}

{{signature:riwo.http.cookie-jar.destructor}}

The jar is non-copyable and non-movable. Create it once and share it with `cookie_jar_ptr` when multiple clients should use one cookie state. Its public methods synchronize access internally. `entries()` returns owning snapshots and `select()` returns copied name/value pairs, so these returned values do not borrow storage from the jar.

#### `store(origin, response_cookie)` {#cookie-jar-store-cookie}

{{signature:riwo.http.cookie-jar.store-cookie}}

Stores one cookie after checking its attributes against the response origin. It returns `false` for a rejected cookie and `true` when storage or deletion succeeds. An expired cookie can therefore return `true` while removing an existing value.

#### `store(origin, response_headers)` {#cookie-jar-store-fields}

{{signature:riwo.http.cookie-jar.store-fields}}

Parses every `Set-Cookie` field and returns the number accepted by the jar. Invalid or policy-rejected fields are skipped.

#### `select(target, context)` {#cookie-jar-select}

{{signature:riwo.http.cookie-jar.select}}

Selects cookies matching the target host, path and scheme, removes expired values, and updates their last-access order. Host-only cookies match only the exact host. Domain cookies also match subdomains. Secure cookies are selected only for HTTPS. `HttpOnly` cookies are omitted when `context.http_api` is false. Results sort by longest path first, then by creation order.

`cookie_request_context` controls SameSite filtering. In the default `non_browser` context, all SameSite values are eligible. For a `cross_site` request, `strict` cookies are excluded. `lax` and `unspecified` cookies are included only for a top-level navigation using a safe method through the HTTP API. `none` cookies remain eligible when otherwise valid.

`cookie_request_context` has four inputs: `site`, `request_method`, `top_level_navigation` and `http_api`. Its defaults select the non-browser HTTP API behavior. Choose `same_site` or `cross_site` only when the application has enough context to make that distinction.

#### `clear()`, `entries()` and `size()` {#cookie-jar-inspection}

#### `riwo::http::cookie_jar::clear` {#cookie-jar-clear}

{{signature:riwo.http.cookie-jar.clear}}

Removes all stored records.

#### `riwo::http::cookie_jar::entries` {#cookie-jar-entries}

{{signature:riwo.http.cookie-jar.entries}}

Purges expired records and returns an owning snapshot of the remaining entries.

#### `riwo::http::cookie_jar::size` {#cookie-jar-size}

{{signature:riwo.http.cookie-jar.size}}

`clear()` removes every stored cookie. `entries()` returns a snapshot of current entries and `size()` returns the current count. Both inspection operations remove expired cookies before returning.

#### `cookie_jar_config` and limits {#cookie-jar-config}

{{signature:riwo.http.cookie-jar-config}}

`cookie_jar` owns this configuration for its lifetime. `cookie_jar_ptr` is the shared pointer type used by `cookie_config` and the HTTP client.

#### `riwo::http::cookie_jar_ptr` {#cookie-jar-ptr}

{{signature:riwo.http.cookie-jar-ptr}}

Shared ownership of a jar, allowing multiple clients to use the same cookie store.

#### `riwo::http::cookie_jar_config::max_cookie_size` {#cookie-jar-config-max-cookie-size}

{{signature:riwo.http.cookie-jar-config.max-cookie-size}}

Maximum byte length of the serialized Set-Cookie value accepted for storage.

#### `riwo::http::cookie_jar_config::max_cookies_per_domain` {#cookie-jar-config-max-cookies-per-domain}

{{signature:riwo.http.cookie-jar-config.max-cookies-per-domain}}

Caps retained entries per stored domain. Excess entries are evicted.

#### `riwo::http::cookie_jar_config::max_cookies` {#cookie-jar-config-max-cookies}

{{signature:riwo.http.cookie-jar-config.max-cookies}}

Caps total retained entries across all domains.

#### `riwo::http::cookie_jar_config::public_suffix` {#cookie-jar-config-public-suffix}

{{signature:riwo.http.cookie-jar-config.public-suffix}}

Optional predicate identifying public suffixes when validating a cookie's Domain attribute.

#### `riwo::http::cookie_jar_config::max_persistent_age` {#cookie-jar-config-max-persistent-age}

{{signature:riwo.http.cookie-jar-config.max-persistent-age}}

The default maximum serialized cookie size is 4096 bytes, with up to 50 cookies per domain and 3000 cookies total. When a limit is exceeded, the least recently accessed entries are evicted. Persistent cookies default to a maximum age of 400 days. Set `max_persistent_age` to an empty optional to remove the age cap. The `public_suffix` callback can reject a `Domain` attribute whose value is a public suffix for a different origin host. If the value equals the origin host, the jar treats the cookie as host-only. Riwo does not bundle a public-suffix database, so install a callback when the application requires that check.

The `persistent` member describes a cookie with `Expires` or `Max-Age`. It does not mean the jar writes values to disk. The jar has no file persistence API.

## Enable cookies on an HTTP client {#client-cookie-config}

`cookie_config` contains the enable flag and optional shared jar. `client_config::cookies.enabled` defaults to `true`. When enabled without an explicit jar, the HTTP client creates one. Supply `cookies.jar` to share the same store with other clients. Each client that uses the shared jar must also have cookies enabled. `basic_client::cookie_store()` returns the active shared jar, or an empty pointer when cookie support is disabled.

#### `riwo::http::cookie_config` {#cookie-config}

{{signature:riwo.http.cookie-config}}

Controls automatic cookie handling and the jar a client uses.

#### `riwo::http::cookie_config::enabled` {#cookie-config-enabled}

{{signature:riwo.http.cookie-config.enabled}}

Enables automatic storage and selection of cookies by the client.

#### `riwo::http::cookie_config::jar` {#cookie-config-jar}

{{signature:riwo.http.cookie-config.jar}}

```cpp
auto jar = std::make_shared<riwo::http::cookie_jar>();
riwo::http::client_config config;
config.cookies.jar = jar;
riwo::http::client first {config};
riwo::http::client second {config};
```

The client stores response cookies and selects request cookies during normal operations. For manual control, call `store()` after receiving response headers and `select()` before constructing a request. Do not add a second `Cookie` header when automatic cookie handling is enabled unless the request intentionally supplies an explicit value.

### Cookie timestamp and equality {#cookie-value-operations}

#### `cookie_entry::time_point_t` {#cookie-entry-time-point}

{{signature:riwo.http.cookie.entry-time-point}}

Aliases `std::chrono::system_clock::time_point`, the clock type used by `cookie_entry::expires`.

#### `operator==(cookie_entry, cookie_entry)` {#cookie-entry-equality}

{{signature:riwo.http.cookie.entry-equality}}

Compares all stored fields, including expiry, flags, and the creation and last-access indices.

#### `operator==(cookie_pair, cookie_pair)` {#cookie-pair-equality}

{{signature:riwo.http.cookie.pair-equality}}

Compares the pair's `name` and `value` using the equality of each member.

#### `operator==(cookie_extension, cookie_extension)` {#cookie-extension-equality}

{{signature:riwo.http.cookie.extension-equality}}

Compares the extension name and optional value. An absent value only matches another absent value.

#### `operator==(response_cookie, response_cookie)` {#cookie-response-equality}

{{signature:riwo.http.cookie.response-equality}}

Compares all members, including the optional attributes, flags and extension vector in order.

## Behavior {#behavior}

The client parses each `Set-Cookie` field, asks the jar to validate it against the response origin, and stores accepted values in memory. Before sending a request, it selects unexpired cookies that match the target and request context, then serializes them into the request. A shared `cookie_jar_ptr` lets clients use the same state. The jar synchronizes its methods, while returned entries and selected values are independent copies.

## Errors {#errors}

`parse_cookie_fields()` and `parse_set_cookie()` return parse errors for malformed input. `cookie_jar::store()` returns `false` when validation or policy rejects a cookie, and the response-header overload skips rejected fields. Expired values are removed during storage or selection. Serialization can throw `std::invalid_argument` for invalid values. Capacity limits evict old entries, and the jar does not persist data to disk.

## Related pages {#related}

- {{api:riwo.http.client}}
- {{api:riwo.http.request}}
- {{api:riwo.http.reply}}
- {{page:api.http.client-policies}}
- {{page:http.example.client-cookies}}
