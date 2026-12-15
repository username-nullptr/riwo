## 头文件和 CMake <a name="header-and-cmake"></a>

按所用的接口包含下列头文件。

- `<riwo/http/server/app_session.h>`
- `<riwo/http/server/app_session_manager.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 <a name="behavior"></a>

应用会话独立于传输连接保存应用属性。管理器按标识符保留会话，新会话取得新的标识符。通过 `server_config::sessions` 配置 Cookie 策略。在处理器里，`find_session()` 查找现有会话，`session()` 可以在提交响应头前创建会话。

## 公开声明 <a name="declarations"></a>

### `app_session` <a name="members-app-session"></a>

#### `riwo::http::app_session` <a name="runtime-server-app-session-app-session"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session -->

存储应用属性、生成的标识符及到期数据。可通过共享所有权保留对象。

#### `riwo::http::app_session::clock_t` <a name="runtime-server-app-session-app-session-clock-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-clock-t -->

表示测量会话有效期的单调时钟。

#### `riwo::http::app_session::time_point_t` <a name="runtime-server-app-session-app-session-time-point-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-time-point-t -->

表示会话单调时钟上的时间点。

#### `riwo::http::app_session::timeout_handler_t` <a name="runtime-server-app-session-app-session-timeout-handler-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-timeout-handler-t -->

保存接收过期会话引用的回调。

#### `riwo::http::app_session::ptr_t` <a name="runtime-server-app-session-app-session-ptr-t"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-ptr-t -->

`std::shared_ptr<app_session>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::app_session::app_session` <a name="runtime-server-app-session-app-session-2"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-2 -->

使用安全随机源生成标识符，并按给定有效期计算到期时间，负时长按零处理。

#### `riwo::http::app_session::~app_session` <a name="runtime-server-app-session-app-session-destroy-app-session"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-destroy-app-session -->

按 app_session 的所有权契约释放对象持有的资源。

#### `riwo::http::app_session::set_attribute` <a name="runtime-server-app-session-app-session-set-attribute"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-set-attribute -->

按键插入或替换属性，并将 std::any 移入会话存储。

#### `riwo::http::app_session::erase_attribute` <a name="runtime-server-app-session-app-session-erase-attribute"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-erase-attribute -->

若属性存在则删除，并返回当前会话。

#### `riwo::http::app_session::clear_attributes` <a name="runtime-server-app-session-app-session-clear-attributes"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-clear-attributes -->

清除所有已存属性。

#### `riwo::http::app_session::set_lifecycle` <a name="runtime-server-app-session-app-session-set-lifecycle"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-set-lifecycle -->

替换有效期，并从当前时刻重新计算到期时间。负时长按零处理。

#### `riwo::http::app_session::expand` <a name="runtime-server-app-session-app-session-expand"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-expand -->

若会话未被显式置为失效，将当前到期时间向后延长非负时长。

#### `riwo::http::app_session::set_timeout_handler` <a name="runtime-server-app-session-app-session-set-timeout-handler"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-set-timeout-handler -->

设置管理器清理已过期会话时可调用的回调。

#### `riwo::http::app_session::unbind_timeout` <a name="runtime-server-app-session-app-session-unbind-timeout"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-unbind-timeout -->

清除保存的超时回调，并返回当前会话。

#### `riwo::http::app_session::refresh` <a name="runtime-server-app-session-app-session-refresh"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-refresh -->

除非已显式置为失效，否则按已配置的有效期从当前时间重置到期时间。

#### `riwo::http::app_session::invalidate` <a name="runtime-server-app-session-app-session-invalidate"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-invalidate -->

将对象标记为失效。仍可通过共享指针维持对象的有效期。

#### `riwo::http::app_session::id` <a name="runtime-server-app-session-app-session-id"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-id -->

返回生成标识符的只读视图，有效期随会话对象。

#### `riwo::http::app_session::create_time` <a name="runtime-server-app-session-app-session-create-time"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-create-time -->

返回单调时钟上的创建时间。

#### `riwo::http::app_session::expires_at` <a name="runtime-server-app-session-app-session-expires-at"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-expires-at -->

返回当前记录的单调时钟到期时间。

#### `riwo::http::app_session::lifecycle` <a name="runtime-server-app-session-app-session-lifecycle"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-lifecycle -->

返回配置的有效期。剩余时长需结合当前时刻与到期时间计算。

#### `riwo::http::app_session::attribute_as` <a name="runtime-server-app-session-app-session-attribute-as"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-attribute-as -->

属性存在且 std::any 所存类型匹配时，复制为 Value 返回。

#### `riwo::http::app_session::attribute` <a name="runtime-server-app-session-app-session-attribute"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-attribute -->

返回所存 std::any 的副本。键不存在时返回空 `optional`。

#### `riwo::http::app_session::is_valid` <a name="runtime-server-app-session-app-session-is-valid"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-is-valid -->

仅在会话未被标记失效且尚未到期时为 true。

### 公开类型与自由函数 <a name="members-types-and-free-functions"></a>

#### `riwo::http::app_session_ptr` <a name="runtime-server-app-session-app-session-ptr"></a>

<!-- signature:riwo.http.runtime.server-app-session.app-session-ptr -->

`app_session::ptr_t` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::app_session_manager_ptr` <a name="runtime-server-app-session-manager-app-session-manager-ptr"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-ptr -->

`std::shared_ptr<app_session_manager>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

### `app_session_config` <a name="members-app-session-config"></a>

#### `riwo::http::app_session_config` <a name="runtime-server-app-session-manager-app-session-config"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config -->

设置服务端交换所用的会话有效期与会话 Cookie 默认值。

#### `riwo::http::app_session_config::lifetime` <a name="runtime-server-app-session-manager-app-session-config-lifetime"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-lifetime -->

管理器创建普通会话时使用的初始有效期，默认 60 秒。

#### `riwo::http::app_session_config::cookie_name` <a name="runtime-server-app-session-manager-app-session-config-cookie-name"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-name -->

读取与写入会话 Cookie 时使用的名称。

#### `riwo::http::app_session_config::cookie_path` <a name="runtime-server-app-session-manager-app-session-config-cookie-path"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-path -->

写入会话 Cookie 时使用的 Path 指令。

#### `riwo::http::app_session_config::cookie_secure` <a name="runtime-server-app-session-manager-app-session-config-cookie-secure"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-secure -->

控制新会话 Cookie 的 Secure 属性。

#### `riwo::http::app_session_config::cookie_http_only` <a name="runtime-server-app-session-manager-app-session-config-cookie-http-only"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-http-only -->

控制新会话 Cookie 的 HttpOnly 属性。

#### `riwo::http::app_session_config::cookie_same_site_value` <a name="runtime-server-app-session-manager-app-session-config-cookie-same-site-value"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-config-cookie-same-site-value -->

新会话 Cookie 的 SameSite 策略，默认为 Lax。

### `app_session_manager` <a name="members-app-session-manager"></a>

#### `riwo::http::app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager -->

按生成的标识符拥有和查找应用会话。

#### `riwo::http::app_session_manager::app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager-2"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-2 -->

用给定配置初始化此对象。

#### `riwo::http::app_session_manager::~app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager-destroy-app-session-manager"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-destroy-app-session-manager -->

按 app_session_manager 的所有权契约释放对象持有的资源。

#### `riwo::http::app_session_manager::app_session_manager` <a name="runtime-server-app-session-manager-app-session-manager-3"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-3 -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::app_session_manager::operator =` <a name="runtime-server-app-session-manager-app-session-manager-operator-assign"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-operator-assign -->

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::app_session_manager::make` <a name="runtime-server-app-session-manager-app-session-manager-make"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-make -->

创建应用会话，按其标识符登记，并返回共享所有权。

#### `riwo::http::app_session_manager::get` <a name="runtime-server-app-session-manager-app-session-manager-get"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-get -->

查找活动标识符。缺失或已过期时返回空共享指针。

#### `riwo::http::app_session_manager::get_or_make` <a name="runtime-server-app-session-manager-app-session-manager-get-or-make"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-get-or-make -->

查找传入标识符并刷新现有普通会话。否则生成新标识符并创建会话。

#### `riwo::http::app_session_manager::erase` <a name="runtime-server-app-session-manager-app-session-manager-erase"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-erase -->

删除标识符，若找到则标记被移除的会话为失效。

#### `riwo::http::app_session_manager::make` <a name="runtime-server-app-session-manager-app-session-manager-make-2"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-make-2 -->

用转发参数构造 Session，按其标识符登记并返回有类型的共享指针。

#### `riwo::http::app_session_manager::get_or_make` <a name="runtime-server-app-session-manager-app-session-manager-get-or-make-2"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-get-or-make-2 -->

已有会话动态类型匹配 Session 时返回现有对象，否则用传入参数创建新 Session。

#### `riwo::http::app_session_manager::set_config` <a name="runtime-server-app-session-manager-app-session-manager-set-config"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-set-config -->

保存供后续操作使用的新策略。已有会话对象继续保留。

#### `riwo::http::app_session_manager::config` <a name="runtime-server-app-session-manager-app-session-manager-config"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-config -->

返回当前会话与 Cookie 策略的副本。

#### `riwo::http::app_session_manager::purge_expired` <a name="runtime-server-app-session-manager-app-session-manager-purge-expired"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-purge-expired -->

清理已过期或失效的会话，并返回移除数量。

#### `riwo::http::app_session_manager::size` <a name="runtime-server-app-session-manager-app-session-manager-size"></a>

<!-- signature:riwo.http.runtime.server-app-session-manager.app-session-manager-size -->

返回当前保留的记录数。清理或查找时可移除过期记录。

## 错误与生命周期 <a name="errors"></a>

属性缺失或类型不匹配时返回空 optional。保留的共享指针可让已过期或失效对象继续存活。作为活动会话使用前应检查 `is_valid()`。管理器在处理已过期的会话时调用超时回调。

## 相关页面 <a name="related"></a>

- [HTTP 请求处理与响应](server-api.md)
- [HTTP 路由、中间件与文件响应](server-routing-api.md)
- [HTTP 服务端会话示例](server-session-example.md)
