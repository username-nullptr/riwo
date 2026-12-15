## Header and CMake <a name="header-and-cmake"></a>

Include the SDK header appropriate to the interface.

- `<riwo/http/server/app_session.h>`
- `<riwo/http/server/app_session_manager.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Behavior <a name="behavior"></a>

These sessions store application attributes independently of the transport connection. The manager retains sessions by identifier and creates a new identifier for a new session. Configure the cookie policy through `server_config::sessions`. In a handler, `find_session()` retrieves an existing session and `session()` can create one before response headers are committed.

## Declarations <a name="declarations"></a>

### `app_session` <a name="members-app-session"></a>

#### `riwo::http::app_session` <a name="runtime-server-app-session-app-session"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session -->

Stores application attributes, a generated identifier, and expiration data. Instances can be retained through shared ownership.

#### `riwo::http::app_session::clock_t` <a name="runtime-server-app-session-app-session-clock-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-clock-t -->

Names the monotonic clock used to measure session lifetime.

#### `riwo::http::app_session::time_point_t` <a name="runtime-server-app-session-app-session-time-point-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-time-point-t -->

Names a timestamp on the session's steady clock.

#### `riwo::http::app_session::timeout_handler_t` <a name="runtime-server-app-session-app-session-timeout-handler-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-timeout-handler-t -->

Stores a callback accepting a reference to the expired session.

#### `riwo::http::app_session::ptr_t` <a name="runtime-server-app-session-app-session-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-ptr-t -->

Shared ownership alias for `std::shared_ptr<app_session>`. Retaining it keeps the referenced object alive.

#### `riwo::http::app_session::app_session` <a name="runtime-server-app-session-app-session-2"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-2 -->

Creates an identifier with a secure random source and sets expiry from the supplied lifetime, clamping negative durations to zero.

#### `riwo::http::app_session::~app_session` <a name="runtime-server-app-session-app-session-destroy-app-session"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-destroy-app-session -->

Releases resources held by the app_session object according to its ownership contract.

#### `riwo::http::app_session::set_attribute` <a name="runtime-server-app-session-app-session-set-attribute"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-set-attribute -->

Inserts or replaces the attribute by key, moving the std::any into session storage.

#### `riwo::http::app_session::erase_attribute` <a name="runtime-server-app-session-app-session-erase-attribute"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-erase-attribute -->

Removes an attribute if present and returns this session.

#### `riwo::http::app_session::clear_attributes` <a name="runtime-server-app-session-app-session-clear-attributes"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-clear-attributes -->

Removes all stored attributes.

#### `riwo::http::app_session::set_lifecycle` <a name="runtime-server-app-session-app-session-set-lifecycle"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-set-lifecycle -->

Replaces the lifetime and recalculates expiry from now. Negative durations are clamped to zero.

#### `riwo::http::app_session::expand` <a name="runtime-server-app-session-app-session-expand"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-expand -->

Extends the current expiry by a nonnegative duration if the session has not been explicitly invalidated.

#### `riwo::http::app_session::set_timeout_handler` <a name="runtime-server-app-session-app-session-set-timeout-handler"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-set-timeout-handler -->

Replaces the callback the manager can invoke when it removes the expired session.

#### `riwo::http::app_session::unbind_timeout` <a name="runtime-server-app-session-app-session-unbind-timeout"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-unbind-timeout -->

Clears the stored timeout callback and returns this session.

#### `riwo::http::app_session::refresh` <a name="runtime-server-app-session-app-session-refresh"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-refresh -->

Resets expiration from the current time using the configured lifetime unless explicitly invalidated.

#### `riwo::http::app_session::invalidate` <a name="runtime-server-app-session-app-session-invalidate"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-invalidate -->

Marks the object invalid. A retained shared pointer can still keep the object alive.

#### `riwo::http::app_session::id` <a name="runtime-server-app-session-app-session-id"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-id -->

Returns an immutable view of the generated identifier, valid while the session object remains alive.

#### `riwo::http::app_session::create_time` <a name="runtime-server-app-session-app-session-create-time"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-create-time -->

Returns the creation time on the steady clock.

#### `riwo::http::app_session::expires_at` <a name="runtime-server-app-session-app-session-expires-at"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-expires-at -->

Returns the currently stored expiration timestamp on the steady clock.

#### `riwo::http::app_session::lifecycle` <a name="runtime-server-app-session-app-session-lifecycle"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-lifecycle -->

Returns the configured lifetime, distinct from remaining time before expiry.

#### `riwo::http::app_session::attribute_as` <a name="runtime-server-app-session-app-session-attribute-as"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-attribute-as -->

Copies an attribute as Value when it exists and its stored std::any has that type.

#### `riwo::http::app_session::attribute` <a name="runtime-server-app-session-app-session-attribute"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-attribute -->

Returns a copy of the stored std::any, or an empty `optional` when the key is absent.

#### `riwo::http::app_session::is_valid` <a name="runtime-server-app-session-app-session-is-valid"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-is-valid -->

True only when the session is marked valid and expiry is still in the future.

### Types and free functions <a name="members-types-and-free-functions"></a>

#### `riwo::http::app_session_ptr` <a name="runtime-server-app-session-app-session-ptr"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-ptr -->

Shared ownership alias for `app_session::ptr_t`. Retaining it keeps the referenced object alive.

#### `riwo::http::app_session_manager_ptr` <a name="runtime-server-app-session-manager-app-session-manager-ptr"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-ptr -->

Shared ownership alias for `std::shared_ptr<app_session_manager>`. Retaining it keeps the referenced object alive.

### `app_session_config` <a name="members-app-session-config"></a>

#### `riwo::http::app_session_config` <a name="runtime-server-app-session-manager-app-session-config"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config -->

Defaults for session lifetime and session cookies written by server exchanges.

#### `riwo::http::app_session_config::lifetime` <a name="runtime-server-app-session-manager-app-session-config-lifetime"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-lifetime -->

Initial lifetime for ordinary sessions created by the manager, defaulting to 60 seconds.

#### `riwo::http::app_session_config::cookie_name` <a name="runtime-server-app-session-manager-app-session-config-cookie-name"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-name -->

Name used to read and write the session cookie.

#### `riwo::http::app_session_config::cookie_path` <a name="runtime-server-app-session-manager-app-session-config-cookie-path"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-path -->

Path directive written with the session cookie.

#### `riwo::http::app_session_config::cookie_secure` <a name="runtime-server-app-session-manager-app-session-config-cookie-secure"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-secure -->

Controls the Secure attribute on new session cookies.

#### `riwo::http::app_session_config::cookie_http_only` <a name="runtime-server-app-session-manager-app-session-config-cookie-http-only"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-http-only -->

Controls the HttpOnly attribute on new session cookies.

#### `riwo::http::app_session_config::cookie_same_site_value` <a name="runtime-server-app-session-manager-app-session-config-cookie-same-site-value"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-same-site-value -->

SameSite policy written with new session cookies. Defaults to Lax.

### `app_session_manager` <a name="members-app-session-manager"></a>

#### `riwo::http::app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager -->

Owns and looks up application sessions by their generated identifiers.

#### `riwo::http::app_session_manager::app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager-2"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-2 -->

Initializes this object with the supplied configuration.

#### `riwo::http::app_session_manager::~app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager-destroy-app-session-manager"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-destroy-app-session-manager -->

Releases resources held by the app_session_manager object according to its ownership contract.

#### `riwo::http::app_session_manager::app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager-3"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-3 -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::app_session_manager::operator =` <a name="runtime-server-app-session-manager-app-session-manager-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-operator-assign -->

Transfers the source object's held state and resources to the destination.

#### `riwo::http::app_session_manager::make` <a name="runtime-server-app-session-manager-app-session-manager-make"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-make -->

Creates and registers a new application session under its own identifier, returning shared ownership.

#### `riwo::http::app_session_manager::get` <a name="runtime-server-app-session-manager-app-session-manager-get"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-get -->

Looks up an active identifier. Returns a null shared pointer when absent or expired.

#### `riwo::http::app_session_manager::get_or_make` <a name="runtime-server-app-session-manager-app-session-manager-get-or-make"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-get-or-make -->

Looks up the supplied identifier and refreshes an existing ordinary session. Otherwise creates a session with a fresh identifier.

#### `riwo::http::app_session_manager::erase` <a name="runtime-server-app-session-manager-app-session-manager-erase"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-erase -->

Removes the identifier and invalidates the removed session if found.

#### `riwo::http::app_session_manager::make` <a name="runtime-server-app-session-manager-app-session-manager-make-2"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-make-2 -->

Constructs Session with the forwarded arguments, registers it under its identifier and returns a typed shared pointer.

#### `riwo::http::app_session_manager::get_or_make` <a name="runtime-server-app-session-manager-app-session-manager-get-or-make-2"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-get-or-make-2 -->

Returns an existing session if its dynamic type matches Session, or creates a fresh Session with the supplied arguments.

#### `riwo::http::app_session_manager::set_config` <a name="runtime-server-app-session-manager-app-session-manager-set-config"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-set-config -->

Stores a new policy for subsequent operations. It does not rebuild existing session objects.

#### `riwo::http::app_session_manager::config` <a name="runtime-server-app-session-manager-app-session-manager-config"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-config -->

Returns a copy of the current session and cookie policy.

#### `riwo::http::app_session_manager::purge_expired` <a name="runtime-server-app-session-manager-app-session-manager-purge-expired"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-purge-expired -->

Removes expired or invalid sessions and returns the number removed.

#### `riwo::http::app_session_manager::size` <a name="runtime-server-app-session-manager-app-session-manager-size"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-size -->

Returns the number of currently retained entries. Purge or look up an entry to remove expired records.

## Errors and lifetimes <a name="errors"></a>

An absent attribute or failed type match yields an empty optional. A retained shared pointer can keep an expired or invalidated session object alive. Check `is_valid()` before treating it as active. The manager invokes the timeout callback when it processes expired sessions.

## Related pages <a name="related"></a>

- [HTTP request handlers and responses](server-api.md)
- [HTTP routing, middleware and file responses](server-routing-api.md)
- [HTTP server session example](server-session-example.md)
