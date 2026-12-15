`url` 负责解析并持有 URL 组成部分，同时继承可变参数接口来访问查询参数。百分号编码函数可独立处理文本；`mime_type` 根据文件路径检测内容类型。

- 头文件: `<riwo/core/url.h>`
- 头文件: `<riwo/core/percent_encoding.h>`
- 头文件: `<riwo/core/mime_type.h>`
- 头文件: `<riwo/core/wildcard.h>`
- 包含对应头文件，并链接 Core 组件。

## 声明 <a name="declarations"></a>

### `url` <a name="url-class"></a>

<!-- signature:riwo.core.url-class -->

解析并持有 URL 组成部分，同时提供查询参数访问。

### `url` <a name="url-string-constructor"></a>

<!-- signature:riwo.core.url-string-constructor -->

解析 URL 文本，不接管输入视图的存储。

### `url::format_string` <a name="url-format-string"></a>

<!-- signature:riwo.core.url-format-string -->

供 URL 的格式化构造函数和 `emplace()` 使用。按参数类型检查格式串。

### `url(fmt, args…)` <a name="url-format-constructor"></a>

<!-- signature:riwo.core.url-format-constructor -->

通过 `std::format` 格式化参数，再解析生成的文本。通过 `is_valid()` 检查 URL 语法。

### `url(const std::string&)` <a name="url-std-string-constructor"></a>

<!-- signature:riwo.core.url-std-string-constructor -->

解析传入的字符串。新对象拥有解析后的组成部分，输入字符串只需在调用期间有效。

### `url(const char*)` <a name="url-c-string-constructor"></a>

<!-- signature:riwo.core.url-c-string-constructor -->

解析以空字符结尾的字符串。传入指向可读存储的非空指针，并使其在调用期间有效。

### `url()` <a name="url-default-constructor"></a>

<!-- signature:riwo.core.url-default-constructor -->

从空 URL 文本构造。之后可通过 `emplace()` 提供 URL。

### `~url()` <a name="url-destructor"></a>

<!-- signature:riwo.core.url-destructor -->

释放自有的组成部分与查询参数。指向对象存储的视图失效。

### `url(const url&)` <a name="url-copy-constructor"></a>

<!-- signature:riwo.core.url-copy-constructor -->

独立复制已解析的状态，包括查询参数。

### `operator=(const url&)` <a name="url-copy-assignment"></a>

<!-- signature:riwo.core.url-copy-assignment -->

复制已解析状态并返回当前对象。赋值后应重新获取组成部分或查询参数的视图。

### `url(url&&)` <a name="url-move-constructor"></a>

<!-- signature:riwo.core.url-move-constructor -->

转移已解析状态。源对象会被重置，可调用 `emplace()` 为其设置新文本。

### `operator=(url&&)` <a name="url-move-assignment"></a>

<!-- signature:riwo.core.url-move-assignment -->

用源对象的状态替换当前状态，并重置源对象。自赋值会保留当前状态。

### `emplace(fmt, args…)` <a name="url-emplace-format"></a>

<!-- signature:riwo.core.url-emplace-format -->

格式化参数，再解析生成的文本以替换 URL。返回当前对象。

### `emplace(std::string_view)` <a name="url-emplace-text"></a>

<!-- signature:riwo.core.url-emplace-text -->

解析传入文本，替换所有组成部分和查询参数。返回当前对象。调用后请检查 `is_valid()`。

### `fragment()` <a name="url-fragment"></a>

<!-- signature:riwo.core.url-fragment -->

返回已解码片段的借用视图。调用 `has_fragment()` 可区分未提供片段和提供了空片段。

### `has_fragment()` <a name="url-has-fragment"></a>

<!-- signature:riwo.core.url-has-fragment -->

报告片段是否存在。即使输入末尾只有空片段标记 `#`，也会报告存在。

### `operator std::string()` <a name="url-string-conversion"></a>

<!-- signature:riwo.core.url-string-conversion -->

通过 `to_string()` 将 URL 显式转换成拥有存储的序列化字符串。

### `set_address` <a name="url-address-setter"></a>

<!-- signature:riwo.core.url-address-setter -->

替换地址组成部分。

### `set_port` <a name="url-port-setter"></a>

<!-- signature:riwo.core.url-port-setter -->

设置数字端口。

### `set_path` <a name="url-path-setter"></a>

<!-- signature:riwo.core.url-path-setter -->

设置并编码路径组成部分。

### `set_fragment` <a name="url-fragment-setter"></a>

<!-- signature:riwo.core.url-fragment-setter -->

设置片段组成部分。

### `clear_fragment` <a name="url-clear-fragment"></a>

<!-- signature:riwo.core.url-clear-fragment -->

移除片段组成部分。

### `protocol` <a name="url-protocol"></a>

<!-- signature:riwo.core.url-protocol -->

返回此 URL 保存的协议视图。

### `host` <a name="url-host"></a>

<!-- signature:riwo.core.url-host -->

返回主机视图。

### `port` <a name="url-port"></a>

<!-- signature:riwo.core.url-port -->

返回解析出的数字端口。

### `path` <a name="url-path"></a>

<!-- signature:riwo.core.url-path -->

返回路径组成部分的视图。

### `encoded_path` <a name="url-encoded-path"></a>

<!-- signature:riwo.core.url-encoded-path -->

返回编码形式的路径。

### `encoded_query` <a name="url-encoded-query"></a>

<!-- signature:riwo.core.url-encoded-query -->

将查询参数序列化为编码后的查询字符串。

### `has_query` <a name="url-has-query"></a>

<!-- signature:riwo.core.url-has-query -->

报告 URL 是否包含查询参数。

### `is_valid` <a name="url-is-valid"></a>

<!-- signature:riwo.core.url-is-valid -->

报告解析结果是否为有效 URL。

### `to_string` <a name="url-to-string"></a>

<!-- signature:riwo.core.url-to-string -->

将有效 URL 序列化为拥有所有权的字符串。

### `resolve` <a name="url-resolve"></a>

<!-- signature:riwo.core.url-resolve -->

将绝对或相对引用解析到基准 URL 上。

### `to_hex_lower<CharT>()` <a name="to-hex-lower"></a>

<!-- signature:riwo.core.to-hex-lower -->

将输入的最低四位转换为一个 `CharT` 类型的十六进制数字，字母使用小写。

### `to_hex_upper<CharT>()` <a name="to-hex-upper"></a>

<!-- signature:riwo.core.to-hex-upper -->

将输入的最低四位转换为一个 `CharT` 类型的十六进制数字，字母使用大写。

### `from_percent_encoding` <a name="from-percent-encoding"></a>

<!-- signature:riwo.core.from-percent-encoding -->

使用指定转义标记解码百分号编码字节。

### `to_percent_encoding` <a name="to-percent-encoding"></a>

<!-- signature:riwo.core.to-percent-encoding -->

根据包含和排除字符集合对文本进行编码。

### `wildcard_match()` <a name="wildcard-match"></a>

<!-- signature:riwo.core.wildcard-match -->

按区分大小写的模式匹配整个输入。`?` 匹配一个码元，`*` 匹配零个或多个码元。两个参数使用相同的字符类型。未匹配返回 `-1`，字面匹配返回 `0`，通配符匹配返回正数优先级。

### `wildcard_match_rank()` <a name="wildcard-match-rank"></a>

<!-- signature:riwo.core.wildcard-match-rank -->

根据星号数、问号数和输入码元数计算匹配优先级。比较同一输入的匹配结果时，数值越小，模式越具体。

### `get` <a name="mime-get-path"></a>

<!-- signature:riwo.core.mime-get-path -->

返回文件路径对应的 MIME 类型，可选择优先检查文件特征。

### `is_text` <a name="mime-is-text"></a>

<!-- signature:riwo.core.mime-is-text -->

判断路径对应内容是否为文本。

### `is_binary` <a name="mime-is-binary"></a>

<!-- signature:riwo.core.mime-is-binary -->

判断路径对应内容是否为二进制。

### `text_encoding` <a name="mime-text-encoding"></a>

<!-- signature:riwo.core.mime-text-encoding -->

返回检测到的内容所关联的文本编码。

### MIME 流重载与映射表类型 <a name="mime-stream-overloads"></a>

#### `riwo::mime_type::path_t` <a name="mime-path-t"></a>

<!-- signature:riwo.core.mime.path-t -->

`std::filesystem::path` 的别名，供路径重载使用。

#### `riwo::mime_type::mapping::suffix_type_map` <a name="mime-suffix-type-map"></a>

<!-- signature:riwo.core.mime.suffix-type-map -->

将包含前导点的小写扩展名映射到 MIME 类型。

#### `riwo::mime_type::mapping::mime_head_map` <a name="mime-mime-head-map"></a>

<!-- signature:riwo.core.mime.mime-head-map -->

将字节串签名映射到 MIME 类型。判断签名时优先选择最长的匹配前缀。

#### `riwo::mime_type::mapping::suffix` <a name="mime-suffix"></a>

<!-- signature:riwo.core.mime.suffix -->

返回进程内共享扩展名表的可变引用。

#### `riwo::mime_type::mapping::signatures` <a name="mime-signatures"></a>

<!-- signature:riwo.core.mime.signatures -->

返回进程内共享的字节签名表，匹配时从待检查数据的开头取样。

#### `riwo::mime_type::mapping::signatures_offset4` <a name="mime-signatures-offset4"></a>

<!-- signature:riwo.core.mime.signatures-offset4 -->

返回共享签名表，从取样前缀的第 4 字节偏移处开始匹配。

#### `riwo::mime_type::get` <a name="mime-get-stream"></a>

<!-- signature:riwo.core.mime.get-stream -->

从已打开的窄字符文件流读取样本，返回检测出的类型或 `unknown`。对较短文件检查文本时，可能清除流标志并定位到开头。

#### `riwo::mime_type::is_text` <a name="mime-is-text-stream"></a>

<!-- signature:riwo.core.mime.is-text-stream -->

从当前位置读取样本并进行启发式文本判断。未打开的流返回 false。

#### `riwo::mime_type::is_binary` <a name="mime-is-binary-stream"></a>

<!-- signature:riwo.core.mime.is-binary-stream -->

返回流文本判断结果的反值。未打开的流也会返回 true。

#### `riwo::mime_type::text_encoding` <a name="mime-text-encoding-stream"></a>

<!-- signature:riwo.core.mime.text-encoding-stream -->

从当前位置读取最多四字节并检查字节序标记。未匹配时返回 `unknown`。当前实现先检查 UTF-16LE，也会匹配 UTF-32LE 的前缀。

## 行为 <a name="behavior"></a>

构造或替换 URL 后检查 `is_valid()`。使用 `protocol()`、`host()`、`port()` 和 `path()` 读取组成部分；需要编码形式时使用 `encoded_path()`，查询串使用 `encoded_query()`。组成部分访问器返回指向 URL 自有存储的视图；若视图需要跨越 URL 修改继续使用，应先复制。`resolve()` 按 URL 解析规则将引用应用到基准 URL。

<!-- snippet:core.algorithms.percent-and-wildcard -->
[`examples/core/algorithms.cpp`](../../../../examples/core/algorithms.cpp)
<!-- /snippet -->

### MIME 流检测与共享映射表 <a name="mime-stream-detection"></a>

路径重载可以按小写扩展名查表并探测文件内容，由 `magic_first` 决定顺序。流重载从当前位置读取，并可能改变流状态。后续要复用该流时，恢复位置和标志。较短的取样可能触发定位到流开头，以执行文本检测。

扩展名和签名映射表均为共享可变对象。请在启动并发检测前完成映射表修改，或在外部同步所有读写。检测为启发式判断，可能返回 `unknown`。`is_text()` 无法打开文件时，`is_binary()` 也可能返回 true。

## 错误与边界情况 <a name="errors"></a>

输入格式错误时 URL 会保持为无效状态，可通过 `is_valid()` 检查。无效 URL 的 `to_string()` 返回空字符串。格式化、查询编码和解析过程中的内存分配可能抛出异常。MIME 检测依据文件扩展名；指定时也会读取文件内容。流重载作用于可定位的字符文件流。

## 相关文档 <a name="related"></a>

- [Core 算法示例](algorithms-example.md)
- [Core 模块](../modules/core-index.md)
