`riwo::websocket::ctrl_payload` 拥有 WebSocket ping 或 pong 控制帧的字节。可用它构造要发送的控制帧，或在流的回调中读取和替换负载。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/websocket/ctrl_payload.h>` 并链接 WebSocket 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS websocket)
target_link_libraries(app PRIVATE Riwo::websocket)
```

## 行为 <a name="behavior"></a>

通过字符串视图、C 字符串、Asio 缓冲区或 span 构造时复制字节。通过 `storage_type` 构造时移动 vector。二进制数据可用 `bytes()`，已知为文本的负载可用 `text()`。两种视图均借用存储。若需跨回调保留字节，或将进行可能使视图失效的操作，应先复制字节。多线程共享同一负载时应同步访问。

手动发送 ping 时，应使用已打开且 `stream_config::ping_interval` 配置为零的流。缓冲区借用至同步调用返回。

```cpp
riwo::websocket::ctrl_payload ping_payload {std::string_view{"probe"}};
stream.ping(ping_payload.as_const_buffer());
```

## 声明 <a name="declarations"></a>

### `riwo::websocket::ctrl_payload` <a name="ctrl-payload"></a>

<!-- signature:riwo.websocket.ctrl-payload -->

持有控制帧的载荷字节。若需长期保留视图中的内容，请在修改或销毁载荷对象前复制数据。

### 公有成员 <a name="members-ctrl-payload-ctrl-payload"></a>

#### `riwo::websocket::ctrl_payload::storage_type` <a name="ctrl-payload-storage-type"></a>

<!-- signature:riwo.websocket.ctrl-payload.storage-type -->

拥有型存储类型 `std::vector<std::byte>`。

#### `riwo::websocket::ctrl_payload::value_type` <a name="ctrl-payload-value-type"></a>

<!-- signature:riwo.websocket.ctrl-payload.value-type -->

单个存储字节的类型。

#### `riwo::websocket::ctrl_payload::clear` <a name="ctrl-payload-clear"></a>

<!-- signature:riwo.websocket.ctrl-payload.clear -->

删除所有字节，原负载的视图随之失效。

#### `riwo::websocket::ctrl_payload::resize` <a name="ctrl-payload-resize"></a>

<!-- signature:riwo.websocket.ctrl-payload.resize -->

设置字节数。缩小时丢弃末尾字节，增大时补零并可能重新分配存储。

#### `riwo::websocket::ctrl_payload::empty` <a name="ctrl-payload-empty"></a>

<!-- signature:riwo.websocket.ctrl-payload.empty -->

没有存储字节时返回 true。

#### `riwo::websocket::ctrl_payload::size` <a name="ctrl-payload-size"></a>

<!-- signature:riwo.websocket.ctrl-payload.size -->

返回字节数，包含值为零的字节。

#### `riwo::websocket::ctrl_payload::text` <a name="ctrl-payload-text"></a>

<!-- signature:riwo.websocket.ctrl-payload.text -->

返回借用现有字节的字符串视图，保留内嵌的零字节。该操作不会校验文本编码。

#### `riwo::websocket::ctrl_payload::as_mutable_buffer` <a name="ctrl-payload-as-mutable-buffer"></a>

<!-- signature:riwo.websocket.ctrl-payload.as-mutable-buffer -->

返回整个负载的可写 Asio 视图。通过视图写入会改动现有字节。

#### `riwo::websocket::ctrl_payload::as_const_buffer` <a name="ctrl-payload-as-const-buffer"></a>

<!-- signature:riwo.websocket.ctrl-payload.as-const-buffer -->

返回整个负载的只读 Asio 视图。使用期间保持存储有效且稳定。

#### `riwo::websocket::ctrl_payload::ctrl_payload` <a name="ctrl-payload-default"></a>

<!-- signature:riwo.websocket.ctrl-payload.default -->

创建空负载。

#### `riwo::websocket::ctrl_payload::ctrl_payload` <a name="ctrl-payload-constructor-storage"></a>

<!-- signature:riwo.websocket.ctrl-payload.constructor-storage -->

将提供的 `vector` 移入负载。

#### `riwo::websocket::ctrl_payload::ctrl_payload` <a name="ctrl-payload-constructor-string-view"></a>

<!-- signature:riwo.websocket.ctrl-payload.constructor-string-view -->

复制指定视图里的字节，包括内嵌的零字节。

#### `riwo::websocket::ctrl_payload::ctrl_payload` <a name="ctrl-payload-constructor-c-string"></a>

<!-- signature:riwo.websocket.ctrl-payload.constructor-c-string -->

复制非空指针指向的 C 字符串，遇到第一个零字节结束。

#### `riwo::websocket::ctrl_payload::ctrl_payload` <a name="ctrl-payload-constructor-buffer"></a>

<!-- signature:riwo.websocket.ctrl-payload.constructor-buffer -->

复制输入 Asio 缓冲区中的字节。

#### `riwo::websocket::ctrl_payload::ctrl_payload` <a name="ctrl-payload-constructor-span"></a>

<!-- signature:riwo.websocket.ctrl-payload.constructor-span -->

将字节 span 复制到自有存储。

#### `riwo::websocket::ctrl_payload::assign` <a name="ctrl-payload-assign-string-view"></a>

<!-- signature:riwo.websocket.ctrl-payload.assign-string-view -->

复制视图里的字节以替换现有负载，并返回 `*this`。

#### `riwo::websocket::ctrl_payload::assign` <a name="ctrl-payload-assign-c-string"></a>

<!-- signature:riwo.websocket.ctrl-payload.assign-c-string -->

复制非空指针指向的 C 字符串以替换负载，并返回 `*this`。

#### `riwo::websocket::ctrl_payload::assign` <a name="ctrl-payload-assign-buffer"></a>

<!-- signature:riwo.websocket.ctrl-payload.assign-buffer -->

复制输入缓冲区的字节以替换现有负载，并返回 `*this`。

#### `riwo::websocket::ctrl_payload::assign` <a name="ctrl-payload-assign-span"></a>

<!-- signature:riwo.websocket.ctrl-payload.assign-span -->

复制 span 里的字节以替换现有负载，并返回 `*this`。

#### `riwo::websocket::ctrl_payload::operator =` <a name="ctrl-payload-assign-operator-string-view"></a>

<!-- signature:riwo.websocket.ctrl-payload.assign-operator-string-view -->

与 assign(view) 一样，用视图中的字节替换当前负载。

#### `riwo::websocket::ctrl_payload::operator =` <a name="ctrl-payload-assign-operator-c-string"></a>

<!-- signature:riwo.websocket.ctrl-payload.assign-operator-c-string -->

与 assign(payload) 一样，用非空指针所指 C 字符串的字节替换当前负载。

#### `riwo::websocket::ctrl_payload::data` <a name="ctrl-payload-data-mutable"></a>

<!-- signature:riwo.websocket.ctrl-payload.data-mutable -->

返回指向 `vector` 存储的可写指针。用 `size()` 取得范围长度。

#### `riwo::websocket::ctrl_payload::data` <a name="ctrl-payload-data-const"></a>

<!-- signature:riwo.websocket.ctrl-payload.data-const -->

返回指向 `vector` 存储的只读指针。用 `size()` 取得范围长度。

#### `riwo::websocket::ctrl_payload::bytes` <a name="ctrl-payload-bytes-mutable"></a>

<!-- signature:riwo.websocket.ctrl-payload.bytes-mutable -->

返回可写负载 span。修改其中的元素会改动现有字节。

#### `riwo::websocket::ctrl_payload::bytes` <a name="ctrl-payload-bytes-const"></a>

<!-- signature:riwo.websocket.ctrl-payload.bytes-const -->

返回负载的只读 span。

#### `riwo::websocket::ctrl_payload::storage` <a name="ctrl-payload-storage-mutable"></a>

<!-- signature:riwo.websocket.ctrl-payload.storage-mutable -->

返回底层 `vector` 的可变引用。重新分配会使已有的借用视图失效。

#### `riwo::websocket::ctrl_payload::storage` <a name="ctrl-payload-storage-const"></a>

<!-- signature:riwo.websocket.ctrl-payload.storage-const -->

返回底层 `vector` 的只读引用。

## 错误 <a name="errors"></a>

容器使用 vector 存储，可包含超过 125 字节。发送超过 WebSocket 控制帧上限的 ping 或 pong 会报告 `protocol_errc::ctrl_payload_too_large`。分配存储的操作可能抛出异常。C 字符串重载要求非空指针指向以零结尾的字符串。

## 相关页面 <a name="related"></a>

- [WebSocket stream 消息、帧与关闭](stream-api.md)
- [WebSocket 协议 API](protocol-api.md)

