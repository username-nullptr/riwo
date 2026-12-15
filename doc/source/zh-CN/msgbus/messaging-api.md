发布消息时，用 `address` 指定域和主题。订阅者收到的 `message` 包含来源地址、消息 ID 和载荷。发布者通过 `publish_receipt` 读取此次发布的确认状态。

## 头文件和 CMake {#header-and-cmake}

使用 `payload` 时包含 `<riwo/msgbus/payload.h>`，本页其余类型声明在 `<riwo/msgbus/message.h>` 中。使用已安装的 Riwo 时，通过 CMake 链接 `msgbus` 组件。

```cmake
find_package(Riwo REQUIRED COMPONENTS msgbus)
target_link_libraries(my_app PRIVATE Riwo::msgbus)
```

## 声明 {#declarations}

### `riwo::msgbus::payload` {#payload}

```cpp
payload() = default;
explicit payload(std::string data);
explicit payload(std::vector<std::byte> data);
explicit payload(std::span<const std::byte> data);

[[nodiscard]] std::span<const std::byte> bytes() const noexcept;

[[nodiscard]] std::string_view text() const noexcept;

[[nodiscard]] size_t size() const noexcept;
[[nodiscard]] bool empty() const noexcept;

[[nodiscard]] bool operator==(const payload &other) const noexcept;
```

`payload` 存储一段字节。从 span 构造时会复制输入的字节。复制已经构造好的 payload 时，两个对象共享底层存储。`size()` 返回字节数，`empty()` 判断字节数是否为零。相等比较按字节内容进行。

### `riwo::msgbus::address` {#address}

```cpp
struct address
{
	std::string domain {};
	std::string topic {};

	auto operator<=>(const address &other) const = default;
};
```

`domain` 选择已注册的消息域，`topic` 指定域内的主题。使用简化发布 API 时，只指定 `.topic = "device/status"` 即可选择默认域中的同名主题。

### `riwo::msgbus::message_id` {#message-id}

{{signature:riwo.msgbus.message-id}}

消息和发布回执使用同一种类型保存标识。要把接收的消息与某次成功的发布对应起来，可以比较二者的 `id` 成员。

### `riwo::msgbus::message` {#message}

```cpp
message() = default;
message(address sour, message_id identity, std::string data);
message(address sour, message_id identity, std::vector<std::byte> data);
message(address sour, message_id identity, std::span<const std::byte> data);
message(address sour, message_id identity, payload data);

[[nodiscard]] std::span<const std::byte> bytes() const noexcept;
[[nodiscard]] std::string_view text() const noexcept;

[[nodiscard]] const msgbus::payload &payload() const noexcept;

address source {};
message_id id {};
```

构造函数将传入的地址和 ID 保存在公开成员 `source` 和 `id` 中。`message_id` 是 `std::array<std::byte, 16>` 的别名。`bytes()` 和 `text()` 提供所存载荷的视图，`payload()` 返回载荷成员的引用。

### `riwo::msgbus::acknowledgement` {#acknowledgement}

{{signature:riwo.msgbus.acknowledgement}}

`backend_accepted` 表示后端已接受此次发布。`subscribers_enqueued` 表示投递已进入订阅者队列。此时订阅回调可能仍在等待执行。

### `riwo::msgbus::publish_receipt` {#publish-receipt}

```cpp
struct publish_receipt
{
	message_id id{};
	acknowledgement confirmed = acknowledgement::backend_accepted;
};
```

`id` 标识此次发布。发布成功后，读取 `confirmed` 即可得知后端给出的确认状态。

## 读取和保留消息 {#behavior}

若要在回调返回后继续使用消息，可以复制消息或其载荷。下例返回的 `payload` 会保持字节存储有效，即使回调中的 `message` 已经释放。

```cpp
riwo::msgbus::payload retain_body(const riwo::msgbus::message &received)
{
	return received.payload();
}
```

`text()` 将原始字节作为带长度的字符串视图返回，保留中间的零字节。处理二进制内容时使用 `bytes()`。这两个视图都借用底层存储，使用视图期间应保留至少一个持有该存储的对象。

## 判断发布结果 {#errors}

先处理发布错误，成功后再读取回执。默认构造的回执包含零初始化的 ID，`confirmed` 初值为 `acknowledgement::backend_accepted`。应通过发布操作的结果来判断是否成功。本地后端在可靠发布时可以报告 `subscribers_enqueued`，UDP 后端报告 `backend_accepted`。

## 参见 {#related}

[消息与载荷成员参考]({{page:api.msgbus.message-details}})对比各构造重载，并演示如何在消息销毁后继续使用载荷视图。

[使用 Msgbus 发布和订阅]({{page:msgbus.publish-subscribe}}) 演示如何接收消息。[本地示例]({{page:msgbus.local}})和[后端示例]({{page:msgbus.backends}})演示如何选择投递选项和传输方式。
