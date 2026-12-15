`basic_value<CharT>` 持有字符串，并提供常见标量类型的安全转换。`value` 是窄字符别名。参数容器基于该类型保存有序键值对，URL 也使用这一存储模型。

- 头文件: `<riwo/core/value.h>`
- 头文件: `<riwo/core/container.h>`
- 包含对应头文件，并链接 Core 组件。

## 声明 <a name="declarations"></a>

### `basic_value` <a name="basic-value-class"></a>

<!-- signature:riwo.core.basic-value-class -->

持有文本，并按字符类型提供转换操作。

### `basic_value` <a name="basic-value-constructor"></a>

<!-- signature:riwo.core.basic-value-constructor -->

从受支持的标量或文本值构造对象。

### `basic_value` <a name="basic-value-format-constructor"></a>

<!-- signature:riwo.core.basic-value-format-constructor -->

构造时将参数格式化到所持有的字符串中。

### `to_string` <a name="basic-value-to-string"></a>

<!-- signature:riwo.core.basic-value-to-string -->

返回所保存字符串的常量引用。

### `get` <a name="basic-value-get"></a>

<!-- signature:riwo.core.basic-value-get -->

使用 value 转换约束读取受支持的指定类型。

### `to_bool` <a name="basic-value-to-bool"></a>

<!-- signature:riwo.core.basic-value-to-bool -->

将文本解析为布尔值。

### `to_int` <a name="basic-value-to-int"></a>

<!-- signature:riwo.core.basic-value-to-int -->

按指定进制解析 32 位有符号整数。

### `to_uint` <a name="basic-value-to-uint"></a>

<!-- signature:riwo.core.basic-value-to-uint -->

按指定进制解析 32 位无符号整数。

### `to_long` <a name="basic-value-to-long"></a>

<!-- signature:riwo.core.basic-value-to-long -->

按指定进制解析 64 位有符号整数。

### `to_ulong` <a name="basic-value-to-ulong"></a>

<!-- signature:riwo.core.basic-value-to-ulong -->

按指定进制解析 64 位无符号整数。

### `to_double` <a name="basic-value-to-double"></a>

<!-- signature:riwo.core.basic-value-to-double -->

将文本解析为 double 浮点数。

### `set` <a name="basic-value-set"></a>

<!-- signature:riwo.core.basic-value-set -->

用受支持的值替换所持有的文本。

### `is_alpha` <a name="basic-value-is-alpha"></a>

<!-- signature:riwo.core.basic-value-is-alpha -->

检查文本中的字符是否均为字母。

### `is_digit` <a name="basic-value-is-digit"></a>

<!-- signature:riwo.core.basic-value-is-digit -->

检查文本是否只包含数字字符。

### `value` <a name="value-alias"></a>

<!-- signature:riwo.core.value-alias -->

默认的窄字符 value 类型。

### `wvalue` <a name="wvalue-alias"></a>

<!-- signature:riwo.core.wvalue-alias -->

宽字符 value 类型。

### `u8value` <a name="u8value-alias"></a>

<!-- signature:riwo.core.u8value-alias -->

UTF-8 代码单元 value 类型。

### 值重载及其他类型 <a name="value-overloads-and-types"></a>

#### `riwo::basic_value::char_t` <a name="value-ref-char-t"></a>

<!-- signature:riwo.core.value-ref.char-t -->

表示值的字符类型。

#### `riwo::basic_value::traits_t` <a name="value-ref-traits-t"></a>

<!-- signature:riwo.core.value-ref.traits-t -->

表示字符串和视图类型所用的字符 traits。

#### `riwo::basic_value::allocator_t` <a name="value-ref-allocator-t"></a>

<!-- signature:riwo.core.value-ref.allocator-t -->

表示内部字符串使用的分配器。

#### `riwo::basic_value::string_t` <a name="value-ref-string-t"></a>

<!-- signature:riwo.core.value-ref.string-t -->

采用指定 traits 和分配器的标准拥有型字符串类型。

#### `riwo::basic_value::str_view_t` <a name="value-ref-str-view-t"></a>

<!-- signature:riwo.core.value-ref.str-view-t -->

采用相同字符类型和 traits 的标准字符串视图。

#### `riwo::basic_value::format_string` <a name="value-ref-format-string"></a>

<!-- signature:riwo.core.value-ref.format-string -->

表示格式化构造函数和 setter 使用的格式字符串类型。

#### `basic_value (default)` <a name="value-ref-constructor-default"></a>

<!-- signature:riwo.core.value-ref.constructor-default -->

构造存储空字符串的值。

#### `basic_value (copy)` <a name="value-ref-constructor-copy"></a>

<!-- signature:riwo.core.value-ref.constructor-copy -->

复制存储的字符串。

#### `basic_value (move)` <a name="value-ref-constructor-move"></a>

<!-- signature:riwo.core.value-ref.constructor-move -->

对存储的字符串执行移动构造。

#### `to_string (lvalue)` <a name="value-ref-to-string-lvalue"></a>

<!-- signature:riwo.core.value-ref.to-string-lvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `to_string (rvalue)` <a name="value-ref-to-string-rvalue"></a>

<!-- signature:riwo.core.value-ref.to-string-rvalue -->

将内部字符串移动到结果对象。

#### `operator string_t& (lvalue)` <a name="value-ref-convert-string-lvalue"></a>

<!-- signature:riwo.core.value-ref.convert-string-lvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator const string_t& (const-lvalue)` <a name="value-ref-convert-string-const-lvalue"></a>

<!-- signature:riwo.core.value-ref.convert-string-const-lvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator string_t (rvalue)` <a name="value-ref-convert-string-rvalue"></a>

<!-- signature:riwo.core.value-ref.convert-string-rvalue -->

将内部字符串移动到结果对象。

#### `get<T>() (lvalue)` <a name="value-ref-deserialize-lvalue"></a>

<!-- signature:riwo.core.value-ref.deserialize-lvalue -->

使用可变左值对象调用 serializer，并转发附加实参。

#### `get<T>() (rvalue)` <a name="value-ref-deserialize-rvalue"></a>

<!-- signature:riwo.core.value-ref.deserialize-rvalue -->

使用右值对象调用 serializer，并转发附加实参。

#### `get<T>() (const-rvalue)` <a name="value-ref-deserialize-const-rvalue"></a>

<!-- signature:riwo.core.value-ref.deserialize-const-rvalue -->

使用常量右值对象调用 serializer，并转发附加实参。

#### `get (lvalue)` <a name="value-ref-get-lvalue"></a>

<!-- signature:riwo.core.value-ref.get-lvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `get (const-lvalue)` <a name="value-ref-get-const-lvalue"></a>

<!-- signature:riwo.core.value-ref.get-const-lvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `get (rvalue)` <a name="value-ref-get-rvalue"></a>

<!-- signature:riwo.core.value-ref.get-rvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `riwo::basic_value::to_float` <a name="value-ref-to-float"></a>

<!-- signature:riwo.core.value-ref.to-float -->

将内部字符串解析为 float，并返回可选结果。

#### `riwo::basic_value::to_ldouble` <a name="value-ref-to-ldouble"></a>

<!-- signature:riwo.core.value-ref.to-ldouble -->

将内部字符串解析为 long double，并返回可选结果。

#### `riwo::basic_value::set` <a name="value-ref-set"></a>

<!-- signature:riwo.core.value-ref.set -->

将传入实参格式化后替换现有文本，并返回当前值。

#### `riwo::basic_value::is_rlnum` <a name="value-ref-is-rlnum"></a>

<!-- signature:riwo.core.value-ref.is-rlnum -->

识别可选符号后跟数字、后续数字以及最多一个小数点的形式。检查不接受指数语法和前导空白。

#### `riwo::basic_value::is_alnum` <a name="value-ref-is-alnum"></a>

<!-- signature:riwo.core.value-ref.is-alnum -->

判断每个代码单元是否通过 C 字母数字判定。空字符串满足逐字符检查。

#### `riwo::basic_value::is_ascii` <a name="value-ref-is-ascii"></a>

<!-- signature:riwo.core.value-ref.is-ascii -->

判断每个代码单元按无符号表示的值是否不超过 `0x7F`。

#### `operator* (lvalue)` <a name="value-ref-dereference-lvalue"></a>

<!-- signature:riwo.core.value-ref.dereference-lvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator* (const-lvalue)` <a name="value-ref-dereference-const-lvalue"></a>

<!-- signature:riwo.core.value-ref.dereference-const-lvalue -->

返回内部字符串引用，其寿命受当前值对象约束。

#### `operator* (rvalue)` <a name="value-ref-dereference-rvalue"></a>

<!-- signature:riwo.core.value-ref.dereference-rvalue -->

将内部字符串移动到结果对象。

#### `operator-> (mutable-pointer)` <a name="value-ref-member-access-mutable-pointer"></a>

<!-- signature:riwo.core.value-ref.member-access-mutable-pointer -->

返回指向内部字符串的指针。

#### `operator-> (const-pointer)` <a name="value-ref-member-access-const-pointer"></a>

<!-- signature:riwo.core.value-ref.member-access-const-pointer -->

返回指向内部字符串的指针。

#### `operator== (value)` <a name="value-ref-equal-value"></a>

<!-- signature:riwo.core.value-ref.equal-value -->

检查存储文本与操作数文本是否相等。

#### `operator== (view)` <a name="value-ref-equal-view"></a>

<!-- signature:riwo.core.value-ref.equal-view -->

检查存储文本与操作数文本是否相等。

#### `operator== (string)` <a name="value-ref-equal-string"></a>

<!-- signature:riwo.core.value-ref.equal-string -->

检查存储文本与操作数文本是否相等。

#### `operator== (character-pointer)` <a name="value-ref-equal-character-pointer"></a>

<!-- signature:riwo.core.value-ref.equal-character-pointer -->

检查存储文本与操作数文本是否相等。

#### `operator<=> (value)` <a name="value-ref-compare-value"></a>

<!-- signature:riwo.core.value-ref.compare-value -->

按字典顺序比较存储文本与操作数的文本。

#### `operator<=> (view)` <a name="value-ref-compare-view"></a>

<!-- signature:riwo.core.value-ref.compare-view -->

按字典顺序比较存储文本与操作数的文本。

#### `operator<=> (string)` <a name="value-ref-compare-string"></a>

<!-- signature:riwo.core.value-ref.compare-string -->

按字典顺序比较存储文本与操作数的文本。

#### `operator<=> (character-pointer)` <a name="value-ref-compare-character-pointer"></a>

<!-- signature:riwo.core.value-ref.compare-character-pointer -->

按字典顺序比较存储文本与操作数的文本。

#### `operator= (serialize)` <a name="value-ref-assign-serialize"></a>

<!-- signature:riwo.core.value-ref.assign-serialize -->

将传入实参序列化为新字符串内容，并返回目标对象。

#### `operator= (copy)` <a name="value-ref-assign-copy"></a>

<!-- signature:riwo.core.value-ref.assign-copy -->

复制存储的字符串并返回目标对象。

#### `operator= (move)` <a name="value-ref-assign-move"></a>

<!-- signature:riwo.core.value-ref.assign-move -->

对存储字符串执行移动赋值，并返回目标对象。

#### `riwo::u16value` <a name="value-ref-u16value"></a>

<!-- signature:riwo.core.value-ref.u16value -->

使用 char16_t 代码单元的拥有型值。

#### `riwo::u32value` <a name="value-ref-u32value"></a>

<!-- signature:riwo.core.value-ref.u32value -->

使用 char32_t 代码单元的拥有型值。

#### `riwo::basic_value_optl` <a name="value-ref-optional-template"></a>

<!-- signature:riwo.core.value-ref.optional-template -->

optional<basic_value<CharT, StrArgs...>> 的别名。

#### `riwo::value_optl` <a name="value-ref-value-optl"></a>

<!-- signature:riwo.core.value-ref.value-optl -->

使用 char 代码单元的可选值。

#### `riwo::wvalue_optl` <a name="value-ref-wvalue-optl"></a>

<!-- signature:riwo.core.value-ref.wvalue-optl -->

使用 wchar_t 代码单元的可选值。

#### `riwo::u8value_optl` <a name="value-ref-u8value-optl"></a>

<!-- signature:riwo.core.value-ref.u8value-optl -->

使用 char8_t 代码单元的可选值。

#### `riwo::u16value_optl` <a name="value-ref-u16value-optl"></a>

<!-- signature:riwo.core.value-ref.u16value-optl -->

使用 char16_t 代码单元的可选值。

#### `riwo::u32value_optl` <a name="value-ref-u32value-optl"></a>

<!-- signature:riwo.core.value-ref.u32value-optl -->

使用 char32_t 代码单元的可选值。

### `parameter_map` <a name="parameter-map-class"></a>

<!-- signature:riwo.core.parameter-map-class -->

基于 vector 的有序字符串键值对集合。

### `find` <a name="parameter-map-find"></a>

<!-- signature:riwo.core.parameter-map-find -->

查找键，但不会插入新元素。

### `find` <a name="parameter-map-find-const"></a>

<!-- signature:riwo.core.parameter-map-find-const -->

执行只读查找；键不存在时返回 end。

### `operator[]` <a name="parameter-map-subscript"></a>

<!-- signature:riwo.core.parameter-map-subscript -->

返回对应值；键不存在时插入空值。

### `operator[]` <a name="parameter-map-subscript-const"></a>

<!-- signature:riwo.core.parameter-map-subscript-const -->

返回已有值；键不存在时抛出异常。

### `const_parameters` <a name="const-parameters-class"></a>

<!-- signature:riwo.core.const-parameters-class -->

通过 CRTP 接口提供只读参数查询。

### `parameter` <a name="const-parameters-lookup"></a>

<!-- signature:riwo.core.const-parameters-lookup -->

返回首个匹配参数；未找到时返回空 optional。

### `contains_parameter` <a name="const-parameters-contains"></a>

<!-- signature:riwo.core.const-parameters-contains -->

检查键是否存在。

### `parameter` <a name="const-parameters-index"></a>

<!-- signature:riwo.core.const-parameters-index -->

按有序位置查询参数。

### `parameters` <a name="const-parameters-items"></a>

<!-- signature:riwo.core.const-parameters-items -->

返回底层有序参数集合。

### `mutable_parameters` <a name="mutable-parameters-class"></a>

<!-- signature:riwo.core.mutable-parameters-class -->

在只读参数接口上增加修改操作。

### `set_parameter` <a name="mutable-parameters-set"></a>

<!-- signature:riwo.core.mutable-parameters-set -->

设置或替换具名值，并返回派生对象以便链式调用。

### `unset_parameter` <a name="mutable-parameters-unset"></a>

<!-- signature:riwo.core.mutable-parameters-unset -->

存在时移除指定参数。

### 参数容器与访问重载 <a name="parameter-additional-types"></a>

#### `riwo::key_t` <a name="parameter-ref-key-t"></a>

<!-- signature:riwo.core.parameter-ref.key-t -->

`std::string` 的别名，表示拥有文本的键。

#### `riwo::kv_vector` <a name="parameter-ref-kv-vector"></a>

<!-- signature:riwo.core.parameter-ref.kv-vector -->

`parameter_map` 底层有序字符串和值对向量的别名。

#### `parameter_map::operator[](std::string&&)` <a name="parameter-ref-subscript-move-key"></a>

<!-- signature:riwo.core.parameter-ref.subscript-move-key -->

查找匹配的键，或追加空值，追加时移动键字符串。重新分配可能使现有引用和迭代器失效。

#### `riwo::const_parameters::derived_t` <a name="parameter-ref-derived-t"></a>

<!-- signature:riwo.core.parameter-ref.derived-t -->

表示可变成员返回值所使用的 CRTP 派生类型。

#### `riwo::const_parameters::parameters_t` <a name="parameter-ref-parameters-t"></a>

<!-- signature:riwo.core.parameter-ref.parameters-t -->

`parameter_map` 的别名，表示借用的集合类型。

#### `riwo::const_parameters::value_t` <a name="parameter-ref-value-t"></a>

<!-- signature:riwo.core.parameter-ref.value-t -->

`riwo::value` 的别名，表示映射值类型。

#### `riwo::const_parameters::const_parameters` <a name="parameter-ref-const-parameters"></a>

<!-- signature:riwo.core.parameter-ref.const-parameters -->

绑定到传入的参数映射而不取得所有权。调用访问函数前须传入仍然有效的映射。

#### `~const_parameters()` <a name="parameter-ref-const-parameters-destructor"></a>

<!-- signature:riwo.core.parameter-ref.const-parameters-destructor -->

销毁包装对象。底层参数映射仍由调用方拥有。

#### `riwo::const_parameters::contains_parameter` <a name="parameter-ref-contains-parameter-match"></a>

<!-- signature:riwo.core.parameter-ref.contains-parameter-match -->

查找首个匹配键，并将映射值与 `expected_value` 比较。

#### `riwo::const_parameters::contains_parameter` <a name="parameter-ref-contains-parameter-index"></a>

<!-- signature:riwo.core.parameter-ref.contains-parameter-index -->

判断下标是否小于键值对数量。

#### `riwo::mutable_parameters::parameters` <a name="parameter-ref-parameters"></a>

<!-- signature:riwo.core.parameter-ref.parameters -->

返回底层映射的可变引用。绑定的对象必须原本可变，且其寿命须长于包装对象。

## 行为 <a name="behavior"></a>

可从受支持的标量或格式化文本构造 value；解析不可信输入时使用 `to_*()` 函数。每种转换都返回 `optional`，因此格式错误或超出范围会表示为空值，而不是抛出异常。`parameter_map` 的可变 `operator[]` 会插入缺失键；`find()` 查找不会插入。

<!-- snippet:core.value.convert-and-format -->
[`examples/core/value.cpp`](../../../../examples/core/value.cpp)
<!-- /snippet -->

### 值存储与派生类访问 <a name="value-storage-and-access"></a>

`basic_value` 拥有存放在受保护成员 `m_str` 中的文本。`get()`、`to_string()`、类型转换和解引用重载按各自声明的值类别公开字符串。字符串需要独立于值对象存活时，复制或移动出该字符串。`get<T>(args...)` 选择 `value_serializer<std::remove_cvref_t<T>, CharT>`，并转发值对象和附加实参。结果类型与转换方式取决于所用 serializer。

### 有序参数存储 <a name="ordered-parameter-storage"></a>

`parameter_map` 继承向量构造函数和位置下标访问，并增加按键线性查找。查找使用首个匹配的键值对。对缺失键执行可变查找会追加空值。对缺失键执行 const 字符串下标访问会抛出异常。与底层向量一样，结构变更可能使引用和迭代器失效。

`const_parameters` 将借用指针保存在受保护成员 `m_parameters` 中。`mutable_parameters` 继承其构造函数和 const `parameters()` 重载。使用可变接口之前，传入仍有效且可写的底层映射。

## 错误与边界情况 <a name="errors"></a>

数值转换失败时返回空 optional。`parameter_map` 的常量 `operator[]` 在键不存在时抛出 `std::out_of_range`；需要非抛出查询时使用 `find()` 或 `const_parameters::parameter()`。

## 相关文档 <a name="related"></a>

- [Core 值类型示例](value-example.md)
- [Core 模块](../modules/core-index.md)
