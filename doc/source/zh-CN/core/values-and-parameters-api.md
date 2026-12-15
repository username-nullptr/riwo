`basic_value<CharT>` 持有字符串，并提供常见标量类型的安全转换。`value` 是窄字符别名。参数容器基于该类型保存有序键值对，URL 也使用这一存储模型。

- 头文件: `<riwo/core/value.h>`
- 头文件: `<riwo/core/container.h>`
- 包含对应头文件，并链接 Core 组件。

## 声明 {#declarations}

### `basic_value` {#basic-value-class}

{{signature:riwo.core.basic-value-class}}

持有文本，并按字符类型提供转换操作。

### `basic_value` {#basic-value-constructor}

{{signature:riwo.core.basic-value-constructor}}

从受支持的标量或文本值构造对象。

### `basic_value` {#basic-value-format-constructor}

{{signature:riwo.core.basic-value-format-constructor}}

构造时将参数格式化到所持有的字符串中。

### `to_string` {#basic-value-to-string}

{{signature:riwo.core.basic-value-to-string}}

返回所保存字符串的常量引用。

### `get` {#basic-value-get}

{{signature:riwo.core.basic-value-get}}

使用 value 转换约束读取受支持的指定类型。

### `to_bool` {#basic-value-to-bool}

{{signature:riwo.core.basic-value-to-bool}}

将文本解析为布尔值。

### `to_int` {#basic-value-to-int}

{{signature:riwo.core.basic-value-to-int}}

按指定进制解析 32 位有符号整数。

### `to_uint` {#basic-value-to-uint}

{{signature:riwo.core.basic-value-to-uint}}

按指定进制解析 32 位无符号整数。

### `to_long` {#basic-value-to-long}

{{signature:riwo.core.basic-value-to-long}}

按指定进制解析 64 位有符号整数。

### `to_ulong` {#basic-value-to-ulong}

{{signature:riwo.core.basic-value-to-ulong}}

按指定进制解析 64 位无符号整数。

### `to_double` {#basic-value-to-double}

{{signature:riwo.core.basic-value-to-double}}

将文本解析为 double 浮点数。

### `set` {#basic-value-set}

{{signature:riwo.core.basic-value-set}}

用受支持的值替换所持有的文本。

### `is_alpha` {#basic-value-is-alpha}

{{signature:riwo.core.basic-value-is-alpha}}

检查文本中的字符是否均为字母。

### `is_digit` {#basic-value-is-digit}

{{signature:riwo.core.basic-value-is-digit}}

检查文本是否只包含数字字符。

### `value` {#value-alias}

{{signature:riwo.core.value-alias}}

默认的窄字符 value 类型。

### `wvalue` {#wvalue-alias}

{{signature:riwo.core.wvalue-alias}}

宽字符 value 类型。

### `u8value` {#u8value-alias}

{{signature:riwo.core.u8value-alias}}

UTF-8 代码单元 value 类型。

### 值重载及其他类型 {#value-overloads-and-types}

#### `riwo::basic_value::char_t` {#value-ref-char-t}

{{signature:riwo.core.value-ref.char-t}}

表示值的字符类型。

#### `riwo::basic_value::traits_t` {#value-ref-traits-t}

{{signature:riwo.core.value-ref.traits-t}}

表示字符串和视图类型所用的字符 traits。

#### `riwo::basic_value::allocator_t` {#value-ref-allocator-t}

{{signature:riwo.core.value-ref.allocator-t}}

表示内部字符串使用的分配器。

#### `riwo::basic_value::string_t` {#value-ref-string-t}

{{signature:riwo.core.value-ref.string-t}}

采用指定 traits 和分配器的标准拥有型字符串类型。

#### `riwo::basic_value::str_view_t` {#value-ref-str-view-t}

{{signature:riwo.core.value-ref.str-view-t}}

采用相同字符类型和 traits 的标准字符串视图。

#### `riwo::basic_value::format_string` {#value-ref-format-string}

{{signature:riwo.core.value-ref.format-string}}

表示格式化构造函数和 setter 使用的格式字符串类型。

#### `basic_value (default)` {#value-ref-constructor-default}

{{signature:riwo.core.value-ref.constructor-default}}

构造存储空字符串的值。

#### `basic_value (copy)` {#value-ref-constructor-copy}

{{signature:riwo.core.value-ref.constructor-copy}}

复制存储的字符串。

#### `basic_value (move)` {#value-ref-constructor-move}

{{signature:riwo.core.value-ref.constructor-move}}

对存储的字符串执行移动构造。

#### `to_string (lvalue)` {#value-ref-to-string-lvalue}

{{signature:riwo.core.value-ref.to-string-lvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `to_string (rvalue)` {#value-ref-to-string-rvalue}

{{signature:riwo.core.value-ref.to-string-rvalue}}

将内部字符串移动到结果对象。

#### `operator string_t& (lvalue)` {#value-ref-convert-string-lvalue}

{{signature:riwo.core.value-ref.convert-string-lvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator const string_t& (const-lvalue)` {#value-ref-convert-string-const-lvalue}

{{signature:riwo.core.value-ref.convert-string-const-lvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator string_t (rvalue)` {#value-ref-convert-string-rvalue}

{{signature:riwo.core.value-ref.convert-string-rvalue}}

将内部字符串移动到结果对象。

#### `get<T>() (lvalue)` {#value-ref-deserialize-lvalue}

{{signature:riwo.core.value-ref.deserialize-lvalue}}

使用可变左值对象调用 serializer，并转发附加实参。

#### `get<T>() (rvalue)` {#value-ref-deserialize-rvalue}

{{signature:riwo.core.value-ref.deserialize-rvalue}}

使用右值对象调用 serializer，并转发附加实参。

#### `get<T>() (const-rvalue)` {#value-ref-deserialize-const-rvalue}

{{signature:riwo.core.value-ref.deserialize-const-rvalue}}

使用常量右值对象调用 serializer，并转发附加实参。

#### `get (lvalue)` {#value-ref-get-lvalue}

{{signature:riwo.core.value-ref.get-lvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `get (const-lvalue)` {#value-ref-get-const-lvalue}

{{signature:riwo.core.value-ref.get-const-lvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `get (rvalue)` {#value-ref-get-rvalue}

{{signature:riwo.core.value-ref.get-rvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `riwo::basic_value::to_float` {#value-ref-to-float}

{{signature:riwo.core.value-ref.to-float}}

将内部字符串解析为 float，并返回可选结果。

#### `riwo::basic_value::to_ldouble` {#value-ref-to-ldouble}

{{signature:riwo.core.value-ref.to-ldouble}}

将内部字符串解析为 long double，并返回可选结果。

#### `riwo::basic_value::set` {#value-ref-set}

{{signature:riwo.core.value-ref.set}}

将传入实参格式化后替换现有文本，并返回当前值。

#### `riwo::basic_value::is_rlnum` {#value-ref-is-rlnum}

{{signature:riwo.core.value-ref.is-rlnum}}

识别可选符号后跟数字、后续数字以及最多一个小数点的形式。检查不接受指数语法和前导空白。

#### `riwo::basic_value::is_alnum` {#value-ref-is-alnum}

{{signature:riwo.core.value-ref.is-alnum}}

判断每个代码单元是否通过 C 字母数字判定。空字符串满足逐字符检查。

#### `riwo::basic_value::is_ascii` {#value-ref-is-ascii}

{{signature:riwo.core.value-ref.is-ascii}}

判断每个代码单元按无符号表示的值是否不超过 `0x7F`。

#### `operator* (lvalue)` {#value-ref-dereference-lvalue}

{{signature:riwo.core.value-ref.dereference-lvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator* (const-lvalue)` {#value-ref-dereference-const-lvalue}

{{signature:riwo.core.value-ref.dereference-const-lvalue}}

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator* (rvalue)` {#value-ref-dereference-rvalue}

{{signature:riwo.core.value-ref.dereference-rvalue}}

将内部字符串移动到结果对象。

#### `operator-> (mutable-pointer)` {#value-ref-member-access-mutable-pointer}

{{signature:riwo.core.value-ref.member-access-mutable-pointer}}

返回指向内部字符串的指针。

#### `operator-> (const-pointer)` {#value-ref-member-access-const-pointer}

{{signature:riwo.core.value-ref.member-access-const-pointer}}

返回指向内部字符串的指针。

#### `operator== (value)` {#value-ref-equal-value}

{{signature:riwo.core.value-ref.equal-value}}

检查存储文本与操作数文本是否相等。

#### `operator== (view)` {#value-ref-equal-view}

{{signature:riwo.core.value-ref.equal-view}}

检查存储文本与操作数文本是否相等。

#### `operator== (string)` {#value-ref-equal-string}

{{signature:riwo.core.value-ref.equal-string}}

检查存储文本与操作数文本是否相等。

#### `operator== (character-pointer)` {#value-ref-equal-character-pointer}

{{signature:riwo.core.value-ref.equal-character-pointer}}

检查存储文本与操作数文本是否相等。

#### `operator<=> (value)` {#value-ref-compare-value}

{{signature:riwo.core.value-ref.compare-value}}

按字典顺序比较存储文本与操作数的文本。

#### `operator<=> (view)` {#value-ref-compare-view}

{{signature:riwo.core.value-ref.compare-view}}

按字典顺序比较存储文本与操作数的文本。

#### `operator<=> (string)` {#value-ref-compare-string}

{{signature:riwo.core.value-ref.compare-string}}

按字典顺序比较存储文本与操作数的文本。

#### `operator<=> (character-pointer)` {#value-ref-compare-character-pointer}

{{signature:riwo.core.value-ref.compare-character-pointer}}

按字典顺序比较存储文本与操作数的文本。

#### `operator= (serialize)` {#value-ref-assign-serialize}

{{signature:riwo.core.value-ref.assign-serialize}}

将传入实参序列化为新字符串内容，并返回目标对象。

#### `operator= (copy)` {#value-ref-assign-copy}

{{signature:riwo.core.value-ref.assign-copy}}

复制存储的字符串并返回目标对象。

#### `operator= (move)` {#value-ref-assign-move}

{{signature:riwo.core.value-ref.assign-move}}

对存储字符串执行移动赋值，并返回目标对象。

#### `riwo::u16value` {#value-ref-u16value}

{{signature:riwo.core.value-ref.u16value}}

使用 char16_t 代码单元的拥有型值。

#### `riwo::u32value` {#value-ref-u32value}

{{signature:riwo.core.value-ref.u32value}}

使用 char32_t 代码单元的拥有型值。

#### `riwo::basic_value_optl` {#value-ref-optional-template}

{{signature:riwo.core.value-ref.optional-template}}

optional<basic_value<CharT, StrArgs...>> 的别名。

#### `riwo::value_optl` {#value-ref-value-optl}

{{signature:riwo.core.value-ref.value-optl}}

使用 char 代码单元的可选值。

#### `riwo::wvalue_optl` {#value-ref-wvalue-optl}

{{signature:riwo.core.value-ref.wvalue-optl}}

使用 wchar_t 代码单元的可选值。

#### `riwo::u8value_optl` {#value-ref-u8value-optl}

{{signature:riwo.core.value-ref.u8value-optl}}

使用 char8_t 代码单元的可选值。

#### `riwo::u16value_optl` {#value-ref-u16value-optl}

{{signature:riwo.core.value-ref.u16value-optl}}

使用 char16_t 代码单元的可选值。

#### `riwo::u32value_optl` {#value-ref-u32value-optl}

{{signature:riwo.core.value-ref.u32value-optl}}

使用 char32_t 代码单元的可选值。

### `parameter_map` {#parameter-map-class}

{{signature:riwo.core.parameter-map-class}}

基于 vector 的有序字符串键值对集合。

### `find` {#parameter-map-find}

{{signature:riwo.core.parameter-map-find}}

查找键，但不会插入新元素。

### `find` {#parameter-map-find-const}

{{signature:riwo.core.parameter-map-find-const}}

执行只读查找；键不存在时返回 end。

### `operator[]` {#parameter-map-subscript}

{{signature:riwo.core.parameter-map-subscript}}

返回对应值；键不存在时插入空值。

### `operator[]` {#parameter-map-subscript-const}

{{signature:riwo.core.parameter-map-subscript-const}}

返回已有值；键不存在时抛出异常。

### `const_parameters` {#const-parameters-class}

{{signature:riwo.core.const-parameters-class}}

通过 CRTP 接口提供只读参数查询。

### `parameter` {#const-parameters-lookup}

{{signature:riwo.core.const-parameters-lookup}}

返回首个匹配参数；未找到时返回空 optional。

### `contains_parameter` {#const-parameters-contains}

{{signature:riwo.core.const-parameters-contains}}

检查键是否存在。

### `parameter` {#const-parameters-index}

{{signature:riwo.core.const-parameters-index}}

按有序位置查询参数。

### `parameters` {#const-parameters-items}

{{signature:riwo.core.const-parameters-items}}

返回底层有序参数集合。

### `mutable_parameters` {#mutable-parameters-class}

{{signature:riwo.core.mutable-parameters-class}}

在只读参数接口上增加修改操作。

### `set_parameter` {#mutable-parameters-set}

{{signature:riwo.core.mutable-parameters-set}}

设置或替换具名值，并返回派生对象以便链式调用。

### `unset_parameter` {#mutable-parameters-unset}

{{signature:riwo.core.mutable-parameters-unset}}

存在时移除指定参数。

### 参数容器与访问重载 {#parameter-additional-types}

#### `riwo::key_t` {#parameter-ref-key-t}

{{signature:riwo.core.parameter-ref.key-t}}

`std::string` 的别名，表示拥有文本的键。

#### `riwo::kv_vector` {#parameter-ref-kv-vector}

{{signature:riwo.core.parameter-ref.kv-vector}}

`parameter_map` 底层有序字符串和值对向量的别名。

#### `parameter_map::operator[](std::string&&)` {#parameter-ref-subscript-move-key}

{{signature:riwo.core.parameter-ref.subscript-move-key}}

查找匹配的键，或追加空值，追加时移动键字符串。重新分配可能使现有引用和迭代器失效。

#### `riwo::const_parameters::derived_t` {#parameter-ref-derived-t}

{{signature:riwo.core.parameter-ref.derived-t}}

表示可变成员返回值所使用的 CRTP 派生类型。

#### `riwo::const_parameters::parameters_t` {#parameter-ref-parameters-t}

{{signature:riwo.core.parameter-ref.parameters-t}}

`parameter_map` 的别名，表示借用的集合类型。

#### `riwo::const_parameters::value_t` {#parameter-ref-value-t}

{{signature:riwo.core.parameter-ref.value-t}}

`riwo::value` 的别名，表示映射值类型。

#### `riwo::const_parameters::const_parameters` {#parameter-ref-const-parameters}

{{signature:riwo.core.parameter-ref.const-parameters}}

绑定到传入的参数映射而不取得所有权。调用访问函数前须传入仍然有效的映射。

#### `~const_parameters()` {#parameter-ref-const-parameters-destructor}

{{signature:riwo.core.parameter-ref.const-parameters-destructor}}

销毁包装对象。底层参数映射仍由调用方拥有。

#### `riwo::const_parameters::contains_parameter` {#parameter-ref-contains-parameter-match}

{{signature:riwo.core.parameter-ref.contains-parameter-match}}

查找首个匹配键，并将映射值与 `expected_value` 比较。

#### `riwo::const_parameters::contains_parameter` {#parameter-ref-contains-parameter-index}

{{signature:riwo.core.parameter-ref.contains-parameter-index}}

判断下标是否小于键值对数量。

#### `riwo::mutable_parameters::parameters` {#parameter-ref-parameters}

{{signature:riwo.core.parameter-ref.parameters}}

返回底层映射的可变引用。绑定的对象必须原本可变，且其寿命须长于包装对象。

## 行为 {#behavior}

可从受支持的标量或格式化文本构造 value；解析不可信输入时使用 `to_*()` 函数。每种转换都返回 `optional`，因此格式错误或超出范围会表示为空值，而不是抛出异常。`parameter_map` 的可变 `operator[]` 会插入缺失键；`find()` 查找不会插入。

{{snippet:core.value.convert-and-format}}

### 值存储与派生类访问 {#value-storage-and-access}

`basic_value` 拥有存放在受保护成员 `m_str` 中的文本。`get()`、`to_string()`、类型转换和解引用重载按各自声明的值类别公开字符串。字符串需要独立于值对象存活时，复制或移动出该字符串。`get<T>(args...)` 选择 `value_serializer<std::remove_cvref_t<T>, CharT>`，并转发值对象和附加实参。结果类型与转换方式取决于所用 serializer。

### 有序参数存储 {#ordered-parameter-storage}

`parameter_map` 继承向量构造函数和位置下标访问，并增加按键线性查找。查找使用首个匹配的键值对。对缺失键执行可变查找会追加空值。对缺失键执行 const 字符串下标访问会抛出异常。与底层向量一样，结构变更可能使引用和迭代器失效。

`const_parameters` 将借用指针保存在受保护成员 `m_parameters` 中。`mutable_parameters` 继承其构造函数和 const `parameters()` 重载。使用可变接口之前，传入仍有效且可写的底层映射。

## 错误与边界情况 {#errors}

数值转换失败时返回空 optional。`parameter_map` 的常量 `operator[]` 在键不存在时抛出 `std::out_of_range`；需要非抛出查询时使用 `find()` 或 `const_parameters::parameter()`。

## 相关文档 {#related}

- {{page:core.example.value}}
- {{page:module.core}}
