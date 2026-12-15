当操作可能成功返回值，也可能产生可恢复错误时，使用 `expected<Value, Error>`。如果唯一的替代状态只是“没有值”，使用 `optional<Value>`。`sys_expected` 系列别名使用 `riwo::error_code` 表示错误。

- 头文件: `<riwo/core/expected.h>`
- 头文件: `<riwo/core/optional.h>`
- 头文件: `<riwo/core/sys_expected.h>`
- 包含对应头文件，并链接 Core 组件。

## 声明 <a name="declarations"></a>

### `expected` <a name="expected-class"></a>

<!-- signature:riwo.core.expected-class -->

保存成功值或错误的结果类型。

### `value_type` <a name="expected-value-type"></a>

<!-- signature:riwo.core.expected-value-type -->

表示成功状态中保存的值类型。

### `error_type` <a name="expected-error-type"></a>

<!-- signature:riwo.core.expected-error-type -->

表示结果中保存的错误类型。

### `unexpected_type` <a name="expected-unexpected-type"></a>

<!-- signature:riwo.core.expected-unexpected-type -->

表示构造错误结果时使用的错误包装类型。

### `unexpected` <a name="unexpected-class"></a>

<!-- signature:riwo.core.unexpected-class -->

包装错误，使重载解析明确选择错误状态。

### `error` <a name="unexpected-error-const"></a>

<!-- signature:riwo.core.unexpected-error-const -->

以只读引用返回所保存的错误。

### `error` <a name="unexpected-error-mut"></a>

<!-- signature:riwo.core.unexpected-error-mut -->

返回可修改的错误引用。

### `is_error` <a name="expected-is-error"></a>

<!-- signature:riwo.core.expected-is-error -->

结果保存错误时返回 true。

### `despair` <a name="expected-despair-error"></a>

<!-- signature:riwo.core.expected-despair-error -->

用给定错误替换当前状态。

### `value_or` <a name="expected-value-or-const"></a>

<!-- signature:riwo.core.expected-value-or-const -->

有值时返回该值；处于错误状态时返回默认构造的值。

### `value_or` <a name="expected-value-or-move"></a>

<!-- signature:riwo.core.expected-value-or-move -->

尽可能移动返回所保存的值；错误状态下返回默认构造的值。

### `and_then` <a name="expected-and-then-lvalue"></a>

<!-- signature:riwo.core.expected-and-then-lvalue -->

仅在结果有值时，以可修改左值调用回调。

### `and_then` <a name="expected-and-then-const"></a>

<!-- signature:riwo.core.expected-and-then-const -->

以常量左值调用回调，并传播已有错误。

### `and_then` <a name="expected-and-then-rvalue"></a>

<!-- signature:riwo.core.expected-and-then-rvalue -->

以可移动值调用回调，并传播已有错误。

### `transform` <a name="expected-transform-lvalue"></a>

<!-- signature:riwo.core.expected-transform-lvalue -->

转换成功值，同时保留当前错误类型。

### `transform` <a name="expected-transform-const"></a>

<!-- signature:riwo.core.expected-transform-const -->

转换只读的成功值。

### `transform` <a name="expected-transform-rvalue"></a>

<!-- signature:riwo.core.expected-transform-rvalue -->

转换可移动的成功值，无需复制。

### `or_else` <a name="expected-or-else-lvalue"></a>

<!-- signature:riwo.core.expected-or-else-lvalue -->

仅在错误状态调用回调，并保留成功状态。

### `or_else` <a name="expected-or-else-const"></a>

<!-- signature:riwo.core.expected-or-else-const -->

基于只读结果处理错误。

### `or_else` <a name="expected-or-else-rvalue"></a>

<!-- signature:riwo.core.expected-or-else-rvalue -->

处理错误，并允许移动结果。

### `transform_error` <a name="expected-transform-error-lvalue"></a>

<!-- signature:riwo.core.expected-transform-error-lvalue -->

转换错误值，成功值保持不变。

### `transform_error` <a name="expected-transform-error-const"></a>

<!-- signature:riwo.core.expected-transform-error-const -->

转换只读错误值。

### `optional` <a name="optional-class"></a>

<!-- signature:riwo.core.optional-class -->

可选值类型，支持单子操作并兼容 `std::optional`。

### `value_or` <a name="optional-value-or"></a>

<!-- signature:riwo.core.optional-value-or -->

有值时返回该值；为空时返回默认构造的值。

### `and_then` <a name="optional-and-then"></a>

<!-- signature:riwo.core.optional-and-then -->

仅当 optional 中有值时执行依赖该值的操作。

### `transform` <a name="optional-transform"></a>

<!-- signature:riwo.core.optional-transform -->

将已有值转换为另一可选值。

### `or_else` <a name="optional-or-else"></a>

<!-- signature:riwo.core.optional-or-else -->

仅当当前对象为空时创建回退 optional。

### `sys_expected` <a name="sys-expected-alias"></a>

<!-- signature:riwo.core.sys-expected-alias -->

将 `error_code` 用作系统与库操作的错误类型。

### `make_sys_expected` <a name="make-sys-expected"></a>

<!-- signature:riwo.core.make-sys-expected -->

创建成功的 void 系统结果。

### `sys_expected_loc_throw` <a name="sys-expected-throw"></a>

<!-- signature:riwo.core.sys-expected-throw -->

结果为错误时抛出异常，并记录给定源代码位置。

### `sys_unexpected` <a name="sys-unexpected"></a>

<!-- signature:riwo.core.sys-unexpected -->

保存 `riwo::error_code`，用于构造或返回失败的系统结果。

### `make_sys_expected(value)` <a name="make-sys-expected-value"></a>

<!-- signature:riwo.core.make-sys-expected-value -->

将输入转发到成功系统结果的值中。存储类型为移除 cv 和引用限定符后的输入类型。

### `sys_expected_loc_throw(result, message, location)` <a name="sys-expected-throw-message"></a>

<!-- signature:riwo.core.sys-expected-throw-message -->

结果含错误时抛出 `riwo::system_error`，并附带传入的消息和源码位置。成功结果会正常返回。

### `io_expected` <a name="io-expected"></a>

<!-- signature:riwo.core.io-expected -->

值类型为 `size_t` 的系统结果，通常用于报告字节数或元素数。

### `io_unexpected` <a name="io-unexpected"></a>

<!-- signature:riwo.core.io-unexpected -->

I/O 结果的错误包装类型，与 `sys_unexpected` 相同。

### `make_io_expected(count)` <a name="make-io-expected"></a>

<!-- signature:riwo.core.make-io-expected -->

用传入的计数构造成功的 `io_expected`。零同样表示成功结果。

## 行为 <a name="behavior"></a>

后续操作也返回 expected 时，用 `and_then()` 传播错误；只需转换成功值时，用 `transform()`；只需转换错误时，用 `transform_error()`。`or_else()` 处理错误状态，并保留已有的成功值。带引用限定符的重载会按对象的左值或右值类别调用回调，移动结果可避免复制其中的值。

返回零也可以表示成功。此示例先区分错误与成功状态，再转换成功值。

```cpp
#include <riwo/core/expected.h>

enum class count_error { unavailable };

riwo::expected<int, count_error> read_count(bool available)
{
	if( not available )
		return riwo::unexpected{count_error::unavailable};
	return 0;
}

auto count = read_count(true).transform([](int value) { return value + 1; });
```

## 错误与边界情况 <a name="errors"></a>

通过继承的 expected 接口访问错误状态中的值会抛出 `riwo::bad_expected_access<Error>`。如果错误属于正常控制流，优先检查 `is_error()`，或使用单子操作组合结果。若调用点确实需要把系统错误转换为异常，可使用 `sys_expected_loc_throw()`。

## 标签与异常 <a name="tags-and-exceptions"></a>

`bad_expected_access<Error>` 保存错误，并继承 `bad_expected_access<void>`。可捕获 void 特化处理任意错误类型，或捕获对应的有类型特化并通过 `error()` 检查错误。回退基类提供 `what()` 返回异常消息。

### `riwo::bad_expected_access` <a name="result-bad-expected-access"></a>

<!-- signature:riwo.core.result.bad-expected-access -->

处于错误状态时调用 `expected::value()` 会抛出这一系列异常。选用标准库实现时使用标准类型，其余情况下 Riwo 提供等效的基类和带错误类型的异常。

### `riwo::unexpect_t` <a name="result-unexpect-type"></a>

<!-- signature:riwo.core.result.unexpect-type -->

用于将 `expected` 构造为错误状态的标签类型。调用时使用具名常量 `unexpect`。

### `riwo::unexpect` <a name="result-unexpect"></a>

<!-- signature:riwo.core.result.unexpect -->

用于就地构造 `expected` 的错误，并将构造实参转发给错误类型。

### `riwo::bad_optional_access` <a name="result-bad-optional-access"></a>

<!-- signature:riwo.core.result.bad-optional-access -->

`std::bad_optional_access` 的别名。`optional` 未保存值时调用 `optional::value()` 会抛出此异常。

### `riwo::nullopt_t` <a name="result-nullopt-type"></a>

<!-- signature:riwo.core.result.nullopt-type -->

表示 `optional` 无值状态的标签类型。

### `riwo::nullopt` <a name="result-nullopt"></a>

<!-- signature:riwo.core.result.nullopt -->

用此标签构造或赋值得到空 `optional`，也可从返回 `optional` 的函数中返回它来表示没有值。

### `riwo::bad_expected_access::bad_expected_access` <a name="result-bad-expected-access-construct"></a>

<!-- signature:riwo.core.result.bad-expected-access.construct -->

将传入的错误移动到 Riwo 后备实现的带类型异常中。

### `riwo::bad_expected_access::error` <a name="result-bad-expected-access-error-const"></a>

<!-- signature:riwo.core.result.bad-expected-access.error-const -->

返回已保存错误的只读引用。

### `riwo::bad_expected_access::error` <a name="result-bad-expected-access-error-mutable"></a>

<!-- signature:riwo.core.result.bad-expected-access.error-mutable -->

返回已保存错误的可修改引用。

### `riwo::bad_expected_access::error` <a name="result-bad-expected-access-error-rvalue"></a>

<!-- signature:riwo.core.result.bad-expected-access.error-rvalue -->

返回已保存错误的右值引用，以便从非 `const` 异常对象中移出错误。

### `riwo::bad_expected_access::error` <a name="result-bad-expected-access-error-const-rvalue"></a>

<!-- signature:riwo.core.result.bad-expected-access.error-const-rvalue -->

返回已保存错误的 `const` 右值引用。错误仍由异常对象拥有。

### `RIWO_OPTIONAL_ERROR_IF` <a name="result-optional-require-value"></a>

<!-- signature:riwo.core.result.optional.require-value -->

将传入表达式转换为布尔值进行检查。没有值时抛出 `riwo::runtime_error`，并附上格式化消息和源码位置。传入格式字符串及至少一个格式化实参，并将宏作为独立语句使用。

## 构造与赋值 <a name="construction-and-assignment"></a>

传入值或使用 `std::in_place` 构造成功的 `expected`。如果 `Value` 和 `Error` 接受相同的输入，使用 `unexpected{error}` 或 `unexpect` 明确构造错误状态。`unexpected{error}` 会推导错误类型。两个结果类都继承各自基类的常用构造函数。复制或移动保留当前状态，能否执行由所存值或错误的类型决定。

`optional{value}` 会推导所存类型。传入 `std::optional<T>` 时推导为 `optional<T>`，并复制或移动其当前状态。两个类都用公有别名 `base_t` 表示实现基类。`value_t` 和 `error_t` 与相应的全名别名表示相同类型。`unexpected` 在两种实现中都提供 `error_type` 和 `error_t`，在标准实现中还提供 `base_t`。

底层实现支持交换时，可用非限定的 `swap` 通过实参依赖查找交换两个结果。两个兼容的 `expected` 比较时先比较状态，再比较相应的值或错误。与原始值比较时须处于成功状态，与 `unexpected` 比较时须处于错误状态。兼容的 optional 可相互比较，当值类型支持三路比较时也可排序。

### `riwo::expected::expected` <a name="result-expected-default"></a>

<!-- signature:riwo.core.result.expected.default -->

构造成功结果并默认构造其值。值类型为 `void` 时直接构造成功结果。

### `riwo::expected::expected` <a name="result-expected-copy-base"></a>

<!-- signature:riwo.core.result.expected.copy-base -->

从 `base_t` 的 `const` 引用复制其所存状态。

### `riwo::expected::expected` <a name="result-expected-move-base"></a>

<!-- signature:riwo.core.result.expected.move-base -->

从基类对象中移出其所存状态。

### `riwo::expected::operator =` <a name="result-expected-assign-copy-base"></a>

<!-- signature:riwo.core.result.expected.assign-copy-base -->

复制传入基类对象的状态以替换当前状态，并返回 `*this`。

### `riwo::expected::operator =` <a name="result-expected-assign-move-base"></a>

<!-- signature:riwo.core.result.expected.assign-move-base -->

将传入基类对象的状态移动到当前对象，并返回 `*this`。

### `riwo::expected::operator =` <a name="result-expected-assign-value"></a>

<!-- signature:riwo.core.result.expected.assign-value -->

已有值时对其赋值，否则就地构造新值，然后返回 `*this`。

### `riwo::optional::optional` <a name="result-optional-default"></a>

<!-- signature:riwo.core.result.optional.default -->

构造空 `optional`。

### `riwo::optional::optional` <a name="result-optional-copy-base"></a>

<!-- signature:riwo.core.result.optional.copy-base -->

从 `base_t` 的 `const` 引用复制其所存状态。

### `riwo::optional::optional` <a name="result-optional-move-base"></a>

<!-- signature:riwo.core.result.optional.move-base -->

从基类对象中移出其所存状态。

### `riwo::optional::operator =` <a name="result-optional-assign-copy-base"></a>

<!-- signature:riwo.core.result.optional.assign-copy-base -->

复制传入基类对象的状态以替换当前状态，并返回 `*this`。

### `riwo::optional::operator =` <a name="result-optional-assign-move-base"></a>

<!-- signature:riwo.core.result.optional.assign-move-base -->

将传入基类对象的状态移动到当前对象，并返回 `*this`。

### `riwo::optional::operator =` <a name="result-optional-assign-value"></a>

<!-- signature:riwo.core.result.optional.assign-value -->

已有值时对其赋值，否则就地构造新值，然后返回 `*this`。

### `riwo::optional::operator =` <a name="result-optional-assign-nullopt"></a>

<!-- signature:riwo.core.result.optional.assign-nullopt -->

销毁已有值，将 `optional` 置空，并返回 `*this`。

### `riwo::expected::expected` <a name="result-expected-error-wrapper-copy"></a>

<!-- signature:riwo.core.result.expected.error-wrapper-copy -->

复制包装器中的错误，构造错误结果。

### `riwo::expected::expected` <a name="result-expected-error-wrapper-move"></a>

<!-- signature:riwo.core.result.expected.error-wrapper-move -->

从包装器中移出错误，构造错误结果。

### `riwo::expected::expected` <a name="result-expected-direct-error"></a>

<!-- signature:riwo.core.result.expected.direct-error -->

将 `error_type` 值作为错误保存。值类型为 `void`，或错误类型无法转换为值类型时，可使用此重载。

### `riwo::expected::expected` <a name="result-expected-convertible-error"></a>

<!-- signature:riwo.core.result.expected.convertible-error -->

转发可用于构造 `Error` 的输入。能够转换为非 `void` 值类型的输入不适用此重载。

### `riwo::expected::operator =` <a name="result-expected-assign-error"></a>

<!-- signature:riwo.core.result.expected.assign-error -->

用包装器中携带的错误替换当前状态，并返回 `*this`。

### `riwo::expected::despair` <a name="result-expected-despair-wrap"></a>

<!-- signature:riwo.core.result.expected.despair-wrap -->

将包装器中的错误移动到结果中，并返回 `*this`。

### `riwo::expected::despair` <a name="result-expected-despair-in-place"></a>

<!-- signature:riwo.core.result.expected.despair-in-place -->

转发实参，就地构造并保存 `Error`，然后返回 `*this`。

### `riwo::unexpected::unexpected` <a name="result-unexpected-from-error"></a>

<!-- signature:riwo.core.result.unexpected.from-error -->

转发传入的错误来构造包装器。到 `Error` 的转换需要显式调用时，此构造函数也是显式的。

### `riwo::unexpected::unexpected` <a name="result-unexpected-in-place"></a>

<!-- signature:riwo.core.result.unexpected.in-place -->

转发实参并直接构造 `Error`。

### `riwo::unexpected::unexpected` <a name="result-unexpected-in-place-list"></a>

<!-- signature:riwo.core.result.unexpected.in-place-list -->

使用初始化列表和转发的后续实参构造 `Error`。

### `riwo::unexpected::error` <a name="result-unexpected-error-move"></a>

<!-- signature:riwo.core.result.unexpected.error-move -->

包装器为右值时，返回内部错误的右值引用。

### `riwo::unexpected::error` <a name="result-unexpected-error-const-move"></a>

<!-- signature:riwo.core.result.unexpected.error-const-move -->

返回内部错误的 `const` 右值引用。

### `riwo::unexpected::swap` <a name="result-unexpected-swap"></a>

<!-- signature:riwo.core.result.unexpected.swap -->

`Error` 可交换时，交换两个包装器所保存的错误。

### `riwo::operator==` <a name="result-unexpected-equal"></a>

<!-- signature:riwo.core.result.unexpected.equal -->

`Error` 支持相等比较时，比较两个包装器所保存的错误。

### `riwo::swap` <a name="result-unexpected-swap-free"></a>

<!-- signature:riwo.core.result.unexpected.swap-free -->

调用成员函数 `swap()` 交换两个包装器所保存的错误。

## 别名、工厂函数与 traits <a name="aliases-factories-traits"></a>

### `riwo::expected::rebind` <a name="result-expected-rebind"></a>

<!-- signature:riwo.core.result.expected.rebind -->

替换值类型，保留错误类型 `Error`。

### `riwo::concepts::expected_value` <a name="result-expected-value-concept"></a>

<!-- signature:riwo.core.result.expected.value-concept -->

接受 Core `optional` 支持的值类型，也接受 `void`。

### `riwo::concepts::expected` <a name="result-expected-concept"></a>

<!-- signature:riwo.core.result.expected.concept -->

识别 Riwo 的 `expected` 和受支持的标准库实现。输入类型带有 cv 或引用限定时，使用 `expected_p`。

### `riwo::concepts::expected_p` <a name="result-expected-concept-p"></a>

<!-- signature:riwo.core.result.expected.concept-p -->

移除 cv 和引用限定符后检查 `expected` 概念。

### `riwo::is_expected` <a name="result-expected-trait"></a>

<!-- signature:riwo.core.result.expected.trait -->

对 Riwo `expected` 的特化返回 `true`。启用标准库实现时，对 `std::expected` 的特化也返回 `true`。

### `riwo::is_expected_v` <a name="result-expected-trait-value"></a>

<!-- signature:riwo.core.result.expected.trait-value -->

`is_expected<T>` 的编译期布尔值。

### `riwo::concepts::optional` <a name="result-optional-concept"></a>

<!-- signature:riwo.core.result.optional.concept -->

直接识别 Riwo 和标准库 `optional` 的特化，保留输入类型原有的 cv 和引用限定符。

### `riwo::concepts::optional_p` <a name="result-optional-concept-p"></a>

<!-- signature:riwo.core.result.optional.concept-p -->

移除 cv 和引用限定符后，检查类型是否为所支持的两种 `optional` 特化之一。

### `riwo::is_optional` <a name="result-optional-trait"></a>

<!-- signature:riwo.core.result.optional.trait -->

对 `std::optional<Value>` 和 `riwo::optional<Value>` 的特化返回 `true`。

### `riwo::is_optional_v` <a name="result-optional-trait-value"></a>

<!-- signature:riwo.core.result.optional.trait-value -->

`is_optional<T>` 的编译期布尔值。

### `riwo::optional::value_type` <a name="result-optional-value-type"></a>

<!-- signature:riwo.core.result.optional.value-type -->

表示所存值的类型。

### `riwo::make_expected` <a name="result-expected-factory-value"></a>

<!-- signature:riwo.core.result.expected.factory-value -->

转发并包装成功值，所存类型忽略原类型的 cv 和引用限定符。第一个模板实参指定 `Error`。

### `riwo::make_expected` <a name="result-expected-factory-void"></a>

<!-- signature:riwo.core.result.expected.factory-void -->

构造处于成功状态的 `expected<void, Error>`。

### `riwo::make_optional` <a name="result-optional-factory-value"></a>

<!-- signature:riwo.core.result.optional.factory-value -->

转发传入的值，并使用其衰变后的类型构造含值的 `optional`。

### `riwo::make_optional` <a name="result-optional-factory-in-place"></a>

<!-- signature:riwo.core.result.optional.factory-in-place -->

转发实参，就地构造 `Value`。

### `riwo::make_optional` <a name="result-optional-factory-list"></a>

<!-- signature:riwo.core.result.optional.factory-list -->

使用初始化列表和后续实参就地构造 `Value`。

## 取值与备用结果 <a name="values-and-fallback"></a>

`value_or(fallback)` 返回普通值。`optional` 继承的标准重载会复制有值的左值、移动有值的右值，或在为空时转换备用值。无参 `value_or()` 使用默认构造的备用值。

`or_else(fallback)` 和 `or_else()` 返回有值的结果对象。void `expected` 的无参形式会把失败转换为成功。仅在确实需要填补缺失值或替换错误状态时使用这些重载。

### `riwo::optional::value_or` <a name="result-optional-value-or-move"></a>

<!-- signature:riwo.core.result.optional.value-or-move -->

有值时将其移动到返回对象中，空 `optional` 则返回默认构造的值。

### `riwo::expected::value_or` <a name="result-expected-value-or-fallback"></a>

<!-- signature:riwo.core.result.expected.value-or-fallback -->

成功时返回所存值的副本。失败时将 `fallback` 转换为值类型并返回。

### `riwo::expected::value_or` <a name="result-expected-value-or-fallback-move"></a>

<!-- signature:riwo.core.result.expected.value-or-fallback-move -->

成功时移出所存值并返回。失败时将 `fallback` 转换为值类型并返回。

### `riwo::expected::or_else` <a name="result-expected-fallback-value-copy"></a>

<!-- signature:riwo.core.result.expected.fallback-value-copy -->

返回成功结果。已有值时复制原值，否则保存传入的备用值。

### `riwo::expected::or_else` <a name="result-expected-fallback-default-copy"></a>

<!-- signature:riwo.core.result.expected.fallback-default-copy -->

返回成功结果。已有值时复制原值，否则保存默认构造的值。

### `riwo::expected::or_else` <a name="result-expected-fallback-value-move"></a>

<!-- signature:riwo.core.result.expected.fallback-value-move -->

返回成功结果。已有值时移动原值，否则保存传入的备用值。

### `riwo::expected::or_else` <a name="result-expected-fallback-default-move"></a>

<!-- signature:riwo.core.result.expected.fallback-default-move -->

返回成功结果。已有值时移动原值，否则保存默认构造的值。

### `riwo::optional::or_else` <a name="result-optional-fallback-value-copy"></a>

<!-- signature:riwo.core.result.optional.fallback-value-copy -->

返回含值的 `optional`。已有值时复制原值，否则保存传入的备用值。

### `riwo::optional::or_else` <a name="result-optional-fallback-default-copy"></a>

<!-- signature:riwo.core.result.optional.fallback-default-copy -->

返回含值的 `optional`。已有值时复制原值，否则保存默认构造的值。

### `riwo::optional::or_else` <a name="result-optional-fallback-value-move"></a>

<!-- signature:riwo.core.result.optional.fallback-value-move -->

返回含值的 `optional`。已有值时移动原值，否则保存传入的备用值。

### `riwo::optional::or_else` <a name="result-optional-fallback-default-move"></a>

<!-- signature:riwo.core.result.optional.fallback-default-move -->

返回含值的 `optional`。已有值时移动原值，否则保存默认构造的值。

### `riwo::expected::or_else` <a name="result-expected-fallback-void-copy"></a>

<!-- signature:riwo.core.result.expected.fallback-void-copy -->

始终返回成功的 `expected<void, Error>`。原有错误会被 `void` 成功状态替代。

### `riwo::expected::or_else` <a name="result-expected-fallback-void-move"></a>

<!-- signature:riwo.core.result.expected.fallback-void-move -->

始终返回成功的 `expected<void, Error>`，即使右值结果原先处于错误状态。

## 回调重载 <a name="callback-overloads"></a>

`&`、`const&`、`&&` 和 `const&&` 决定回调所接收的值类别，也影响传播当前状态时发生复制还是移动。跳过的分支不会执行回调。第四种限定符保留右值的 const，可能无法移动只支持移动的负载。

### `riwo::optional::and_then` <a name="result-optional-and-then-const"></a>

<!-- signature:riwo.core.result.optional.and-then-const -->

仅在有值时调用回调，并以`const` 左值传入该值。回调须返回 Riwo 或标准库 `optional` 的特化。输入为空时，返回与回调返回类型相同的空 `optional`。

### `riwo::optional::transform` <a name="result-optional-transform-const"></a>

<!-- signature:riwo.core.result.optional.transform-const -->

仅在有值时调用回调，并以`const` 左值传入该值。回调须返回非数组对象。结果为 Riwo `optional`，输入为空时结果也为空。

### `riwo::optional::or_else` <a name="result-optional-or-else-const"></a>

<!-- signature:riwo.core.result.optional.or-else-const -->

仅在没有值时调用无参回调。回调可返回 `void` 或值类型相同的 `optional`。返回 `void` 时结果保持为空。此重载适用于`const` 左值 `optional`。

### `riwo::optional::and_then` <a name="result-optional-and-then-rvalue"></a>

<!-- signature:riwo.core.result.optional.and-then-rvalue -->

仅在有值时调用回调，并以非 `const` 右值传入该值。回调须返回 Riwo 或标准库 `optional` 的特化。输入为空时，返回与回调返回类型相同的空 `optional`。

### `riwo::optional::transform` <a name="result-optional-transform-rvalue"></a>

<!-- signature:riwo.core.result.optional.transform-rvalue -->

仅在有值时调用回调，并以非 `const` 右值传入该值。回调须返回非数组对象。结果为 Riwo `optional`，输入为空时结果也为空。

### `riwo::optional::or_else` <a name="result-optional-or-else-rvalue"></a>

<!-- signature:riwo.core.result.optional.or-else-rvalue -->

仅在没有值时调用无参回调。回调可返回 `void` 或值类型相同的 `optional`。返回 `void` 时结果保持为空。此重载适用于非 `const` 右值 `optional`。

### `riwo::expected::transform_error` <a name="result-expected-transform-error-rvalue"></a>

<!-- signature:riwo.core.result.expected.transform-error-rvalue -->

失败时将所存错误转换为新的错误类型，成功时保留原值。此重载按相应状态以非 `const` 右值转发值或错误。

### `riwo::optional::and_then` <a name="result-optional-and-then-const-rvalue"></a>

<!-- signature:riwo.core.result.optional.and-then-const-rvalue -->

仅在有值时调用回调，并以`const` 右值传入该值。回调须返回 Riwo 或标准库 `optional` 的特化。输入为空时，返回与回调返回类型相同的空 `optional`。

### `riwo::optional::transform` <a name="result-optional-transform-const-rvalue"></a>

<!-- signature:riwo.core.result.optional.transform-const-rvalue -->

仅在有值时调用回调，并以`const` 右值传入该值。回调须返回非数组对象。结果为 Riwo `optional`，输入为空时结果也为空。

### `riwo::optional::or_else` <a name="result-optional-or-else-const-rvalue"></a>

<!-- signature:riwo.core.result.optional.or-else-const-rvalue -->

仅在没有值时调用无参回调。回调可返回 `void` 或值类型相同的 `optional`。返回 `void` 时结果保持为空。此重载适用于`const` 右值 `optional`。

### `riwo::expected::and_then` <a name="result-expected-and-then-const-rvalue"></a>

<!-- signature:riwo.core.result.expected.and-then-const-rvalue -->

成功时调用回调，回调须返回错误类型相同的 `expected`。成功值类型为 `void` 时，回调不接收实参。失败时传播所存错误。此重载按相应状态以 `const` 右值转发值或错误。

### `riwo::expected::transform` <a name="result-expected-transform-const-rvalue"></a>

<!-- signature:riwo.core.result.expected.transform-const-rvalue -->

成功时将值转换为新的成功结果，包括 `void` 结果。失败时传播原错误。此重载按相应状态以 `const` 右值转发值或错误。

### `riwo::expected::or_else` <a name="result-expected-or-else-const-rvalue"></a>

<!-- signature:riwo.core.result.expected.or-else-const-rvalue -->

失败时调用回调。回调接受错误时向它传入错误，否则无参调用。回调返回 `void` 时保留原错误结果。回调返回 `expected` 时必须保留原值类型。此重载按相应状态以 `const` 右值转发值或错误。

### `riwo::expected::transform_error` <a name="result-expected-transform-error-const-rvalue"></a>

<!-- signature:riwo.core.result.expected.transform-error-const-rvalue -->

失败时将所存错误转换为新的错误类型，成功时保留原值。此重载按相应状态以 `const` 右值转发值或错误。

## 相关文档 <a name="related"></a>

- [Core 算法示例](algorithms-example.md)
- [Core 模块](../modules/core-index.md)
