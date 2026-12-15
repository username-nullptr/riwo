需要在订阅回调返回后保留消息数据时，可以复制 `payload`。副本共享底层字节。消息本身的来源地址和 ID 见[消息与发布回执]({{page:api.msgbus.messaging}})。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/msgbus/message.h>`。若只使用载荷，可单独包含 `<riwo/msgbus/payload.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS msgbus)
target_link_libraries(app PRIVATE Riwo::msgbus)
```

## 视图和所有权 {#behavior}

`bytes()` 和 `text()` 借用载荷字节。至少有一个对象持有这块存储时，视图才有效。下面的例子将载荷复制到外层变量。消息销毁后，仍能读取中间的零字节。

```cpp
#include <riwo/msgbus/message.h>
#include <cassert>
#include <string>

int main()
{
	riwo::msgbus::payload retained;
	{
		riwo::msgbus::message item(
			{"factory", "state"}, {}, std::string("A\0B", 3));
		retained = item.payload();
	}

	const auto text = retained.text();
	assert(text.size() == 3);
	assert(text[1] == '\0');
}
```

## 声明 {#declarations}

### 地址与发布确认 {#members-address}

#### `address::operator<=>` {#address.move-assignment}

{{signature:riwo.msgbus.address.move-assignment}}

先比较 `domain`，再比较 `topic`，顺序由字符串的比较规则决定。两个字段都相同时，地址相等。

#### `acknowledgement::backend_accepted` {#acknowledgement.backend-accepted}

{{signature:riwo.msgbus.acknowledgement.backend-accepted}}

后端已接受发布请求。此确认级别无法保证订阅者已将消息入队或处理完毕。

#### `acknowledgement::subscribers_enqueued` {#acknowledgement.subscribers-enqueued}

{{signature:riwo.msgbus.acknowledgement.subscribers-enqueued}}

后端确认消息已为匹配的订阅者入队。本地后端按可靠模式成功发布时返回此级别。此时订阅回调可能尚未执行。

### `riwo::msgbus::message` {#members-message}

#### `message()` {#message.message}

{{signature:riwo.msgbus.message.message}}

构造空消息。来源地址的两个字符串均为空，消息 ID 各字节为零，载荷长度为零。

#### `message(address, message_id, std::string)` {#message.message.overload-2}

{{signature:riwo.msgbus.message.message.overload-2}}

将字符串参数移入载荷存储。字符串中间的空字符也计入消息长度。

#### `message(address, message_id, std::vector<std::byte>)` {#message.message.overload-3}

{{signature:riwo.msgbus.message.message.overload-3}}

将字节向量参数移入载荷。传入右值可以避免先将已有向量复制到形参。

#### `message(address, message_id, std::span<const std::byte>)` {#message.message.overload-4}

{{signature:riwo.msgbus.message.message.overload-4}}

构造时复制指定的字节区间。构造完成后，调用方即可复用原缓冲区。

#### `message(address, message_id, payload)` {#message.message.overload-5}

{{signature:riwo.msgbus.message.message.overload-5}}

将传入的载荷与 `source` 和 `id` 一起保存。传入已有载荷的副本时，两个对象共享只读字节。

#### `message::bytes()` {#message.bytes}

{{signature:riwo.msgbus.message.bytes}}

返回消息载荷的只读字节视图。若消息销毁后还要使用视图，请先保留载荷副本。

#### `message::text()` {#message.text}

{{signature:riwo.msgbus.message.text}}

以字符串视图返回与 `bytes()` 相同的数据。传递可能含空字符的数据时，请同时使用视图长度。

#### `message::payload()` {#message.payload}

{{signature:riwo.msgbus.message.payload}}

返回载荷成员的常量引用。`auto saved = item.payload()` 会创建共享存储的副本，而 `const auto &saved` 仅借用该成员。

### `riwo::msgbus::payload` {#members-payload}

#### `payload()` {#payload.payload}

{{signature:riwo.msgbus.payload.payload}}

构造空载荷。`empty()` 返回 `true`，两种视图的长度都为零。

#### `payload(std::string)` {#payload.payload.overload-2}

{{signature:riwo.msgbus.payload.payload.overload-2}}

按值接收字符串，将非空字符串移入共享的只读存储，不转换编码。

#### `payload(std::vector<std::byte>)` {#payload.payload.overload-3}

{{signature:riwo.msgbus.payload.payload.overload-3}}

接管字节向量参数的内容。复制所构造的载荷时共享底层存储。

#### `payload(std::span<const std::byte>)` {#payload.payload.overload-4}

{{signature:riwo.msgbus.payload.payload.overload-4}}

复制所给区间的字节。适用于临时缓冲区或较大缓冲区中的一段数据。

#### `payload::bytes()` {#payload.bytes}

{{signature:riwo.msgbus.payload.bytes}}

返回只读视图，范围恰好覆盖 `size()` 个字节。空载荷返回空视图。

#### `payload::text()` {#payload.text}

{{signature:riwo.msgbus.payload.text}}

将原始字节视为字符，不复制数据，也不验证编码。视图不要求以空字符结尾。

#### `payload::size()` {#payload.size}

{{signature:riwo.msgbus.payload.size}}

返回字节数。采用多字节编码时，一个字符可能占用多个字节。

#### `payload::empty()` {#payload.empty}

{{signature:riwo.msgbus.payload.empty}}

当 `size()` 为零时返回 `true`。只含一个零字节的载荷仍是非空载荷。

#### `payload::operator==` {#payload.move-assignment}

{{signature:riwo.msgbus.payload.move-assignment}}

比较两个载荷的字节序列。即使底层存储不同，只要内容逐字节相同就相等。

## 错误与生命周期 {#errors}

构造非空载荷时可能因分配内存失败而抛出异常。读取视图和比较载荷均为 `noexcept`。若协议要求 UTF-8，请在解析前自行验证字节。发布失败时应先处理发布操作返回的错误，只有成功后才能根据回执判断确认级别。

## 相关页面 {#related}

- {{page:api.msgbus.messaging}}
- {{page:api.msgbus.backends}}
- {{page:msgbus.publish-subscribe}}
