`riwo::toolkit::signal<Signature>` 将带类型的事件发送给已连接的槽。根据回调的运行位置以及发射操作是否需要等待回调，选择合适的槽模式。

- [浏览信号与槽示例](signal-slot-example.md)
- [与观察者通知比较](observer-api.md)

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/toolkit/signal_slot.h>` 并链接 Toolkit 组件。本页声明均位于 `riwo::toolkit` 命名空间。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## 行为 <a name="behavior"></a>

信号发射会在当前线程内联调用同步槽，并在所选执行器上调度异步槽。反压模式会等待已调度工作完成。应根据回调的线程、生命周期和完成要求选择模式及连接重载。

## 声明 <a name="declarations"></a>

## 槽模式 <a name="slot-modes"></a>

### `slot_mode` <a name="slot-mode"></a>

<!-- signature:riwo.toolkit.signal.slot-mode -->

此枚举选择已连接槽的调用方式。`sync` 在当前线程直接调用。`async` 调度槽后继续发射流程。`backpressure` 调度槽并等待执行完成。

#### `slot_mode::sync` <a name="slot-mode-sync"></a>

<!-- signature:riwo.toolkit.signal.slot-mode.sync -->

在发射信号的线程中运行槽。如果多个线程可能同时发射信号，请保护共享状态。

#### `slot_mode::async` <a name="slot-mode-async"></a>

<!-- signature:riwo.toolkit.signal.slot-mode.async -->

在选定执行器上调度槽。发射操作不会等待槽完成。

#### `slot_mode::backpressure` <a name="slot-mode-backpressure"></a>

<!-- signature:riwo.toolkit.signal.slot-mode.backpressure -->

调度槽，并在发射调用返回前等待它执行完毕。此模式要求执行器在调用方等待时仍能运行。如果调用方阻塞了执行器唯一的工作线程，可能发生死锁。

## 参数转换 <a name="argument-conversion"></a>

### `arg_converter<T, Tag>` <a name="arg-converter"></a>

<!-- signature:riwo.toolkit.signal.arg-converter -->

自定义信号参数类型 `T` 到槽形参类型 `Tag` 的转换。默认实现允许 `std::is_convertible_v` 接受的转换。

#### `arg_converter::valid` <a name="arg-converter-valid"></a>

<!-- signature:riwo.toolkit.signal.arg-converter.valid -->

表示默认转换是否可用。特化该模板后，可以提供不同的有效值和转换行为。

### `arg_converter::tag_t` 和 `arg_converter::t_t` <a name="arg-converter-types"></a>

#### `tag_t` <a name="arg-converter-tag-type"></a>

<!-- signature:riwo.toolkit.signal.arg-converter.tag-type -->

槽参数类型去掉引用后的类型，保留其常量限定。

#### `t_t` <a name="arg-converter-value-type"></a>

<!-- signature:riwo.toolkit.signal.arg-converter.value-type -->

这两个别名分别移除目标类型的引用，以及移除源类型的 cv 限定和引用。

### `arg_converter::convert()` 重载 <a name="arg-converter-convert"></a>

#### Const 左值 <a name="arg-converter-convert-const-lvalue"></a>

<!-- signature:riwo.toolkit.signal.arg-converter.convert.const-lvalue -->

底层类型相同时返回输入的常量引用，否则构造转换后的值。

#### 右值 <a name="arg-converter-convert-rvalue"></a>

<!-- signature:riwo.toolkit.signal.arg-converter.convert.rvalue -->

底层类型相同时转发右值引用，否则将移入的参数转换成目标类型。

#### 可修改左值 <a name="arg-converter-convert-lvalue"></a>

<!-- signature:riwo.toolkit.signal.arg-converter.convert.lvalue -->

转换函数分别接受 const 左值、右值和可修改左值。是否可用受 `valid` 约束。

### `arg_convertible_v<T0, T1>` <a name="arg-convertible"></a>

<!-- signature:riwo.toolkit.signal.arg-convertible -->

便于在编译期查询 `arg_converter<T0, T1>` 定义的转换是否有效。

## 信号类型 <a name="signal-type"></a>

### `signal_base<Derived, Func>` <a name="signal-base"></a>

<!-- signature:riwo.toolkit.signal.signal-base -->

用于保存信号连接并实现派发的 CRTP 基类。`Func` 是信号函数签名，包含参数类型和返回类型。

### 类型别名 <a name="signal-base-types"></a>

#### `derived_t` <a name="signal-base-derived-type"></a>

<!-- signature:riwo.toolkit.signal.signal-base.derived-type -->

确定 CRTP 接口使用的具体信号类型。`Derived` 为 `void` 时使用默认基类。

#### `function_t` <a name="signal-base-function-type"></a>

<!-- signature:riwo.toolkit.signal.signal-base.function-type -->

信号的函数签名，用于推导参数类型和返回类型。

#### `func_traits_t` <a name="signal-base-function-traits"></a>

<!-- signature:riwo.toolkit.signal.signal-base.function-traits -->

`derived_t` 表示具体 CRTP 类型，`function_t` 是信号签名，`func_traits_t` 提供该签名的函数特征。

### 构造和析构 <a name="signal-base-lifetime"></a>

#### `signal_base()` <a name="signal-base-constructor"></a>

<!-- signature:riwo.toolkit.signal.signal-base.constructor -->

构造尚未连接槽的信号。首次发送通知前应先连接需要调用的槽。

#### `~signal_base()` <a name="signal-base-destructor"></a>

<!-- signature:riwo.toolkit.signal.signal-base.destructor -->

基类拥有具体信号对象共享的连接状态。销毁信号时会释放其连接。

### 槽兼容性特征 <a name="slot-compatibility"></a>

#### `is_slot_v` <a name="signal-base-is-slot"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-slot -->

检查连接模式、槽参数数量，以及槽所接收的前几个信号参数的类型兼容性。

#### `is_global_slot_v` <a name="signal-base-is-global-slot"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-global-slot -->

检查槽是否兼容且无需成员函数接收对象。

#### `is_observer_v` <a name="signal-base-is-observer"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-observer -->

移除引用和 cv 限定后，检查接收对象类型是否为共享指针。

#### `is_obj_slot_v` <a name="signal-base-is-object-slot"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-object-slot -->

检查槽与共享接收对象是否匹配。成员函数槽必须属于指针所指的类。

#### `is_global_slots_v` <a name="signal-base-is-global-slots"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-global-slots -->

要求非空参数包中的每个槽都能以所选模式作为全局槽使用。

#### `is_global_slots_def_v` <a name="signal-base-is-global-slots-default"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-global-slots-default -->

检查这组槽能否全部使用同步模式，或全部使用异步模式。

#### `is_obj_slots_v` <a name="signal-base-is-object-slots"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-object-slots -->

要求每个槽都与同一个共享接收对象及指定的连接模式兼容。

#### `is_obj_slots_def_v` <a name="signal-base-is-object-slots-default"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-object-slots-default -->

这些编译期特征用于约束连接重载。槽可以接受与信号参数兼容的前缀。对于 `std::variant` 和 `std::any`，槽形参必须是其中包含或可转换出的类型。非 awaitable 信号不能使用返回 awaitable 的同步槽。

### 调用兼容性特征 <a name="call-compatibility"></a>

#### `is_callable_v` <a name="signal-base-is-callable"></a>

<!-- signature:riwo.toolkit.signal.signal-base.is-callable -->

`is_callable_v<Args...>` 检查给定参数类型能否调用此信号。`emit()` 和 `operator()` 使用该约束。

## 连接槽 <a name="connect"></a>

显式重载会将执行模式写在调用中。一次调用可以注册多个满足相同兼容性要求的槽。

### 为自由函数和函数对象指定模式 <a name="signal-connect-mode"></a>

<!-- signature:riwo.toolkit.signal.connect.mode -->

连接全局可调用对象时，可使用此重载显式选择 `sync`、`async` 或 `backpressure`。

### 为共享对象指定模式 <a name="signal-connect-object-mode"></a>

<!-- signature:riwo.toolkit.signal.connect.object-mode -->

传入 `std::shared_ptr`，再传入成员函数或其他兼容可调用对象。信号以弱引用保存对象，不会延长其生命周期。

### 为自由函数和函数对象指定模式及执行器 <a name="signal-connect-executor-mode"></a>

<!-- signature:riwo.toolkit.signal.connect.executor-mode -->

对 `async` 或 `backpressure` 连接使用此重载，以指定运行槽的执行器。`sync` 模式不可使用此重载。

### 为共享对象指定模式及执行器 <a name="signal-connect-object-executor-mode"></a>

<!-- signature:riwo.toolkit.signal.connect.object-executor-mode -->

依次传入共享对象、执行器和槽。对象仍以弱引用保存。

### 为自由函数和函数对象使用默认模式 <a name="signal-connect-default"></a>

<!-- signature:riwo.toolkit.signal.connect.default -->

普通回调默认同步执行。非 awaitable 信号连接 awaitable 回调时，默认选择异步派发。对于 awaitable 信号，awaitable 槽会在发射过程中等待完成。

### 为共享对象使用默认模式 <a name="signal-connect-object-default"></a>

<!-- signature:riwo.toolkit.signal.connect.object-default -->

执行模式的默认选择与全局可调用对象重载相同，传入对象以弱引用保存。

### 使用显式执行器的异步模式 <a name="signal-connect-executor"></a>

<!-- signature:riwo.toolkit.signal.connect.executor -->

在传入的执行器上异步派发。这是显式选择 `slot_mode::async` 的简写。

### 为共享对象指定执行器并异步派发 <a name="signal-connect-object-executor"></a>

<!-- signature:riwo.toolkit.signal.connect.object-executor -->

在指定执行器上调度兼容的对象槽，同时以弱引用保存对象。

## 断开槽 <a name="disconnect"></a>

### 断开自由函数或函数对象 <a name="signal-disconnect-slots"></a>

<!-- signature:riwo.toolkit.signal.disconnect.slots -->

移除通过默认模式选择方式注册的匹配全局槽。

### 断开对象上的指定槽 <a name="signal-disconnect-object-slots"></a>

<!-- signature:riwo.toolkit.signal.disconnect.object-slots -->

移除某个共享对象上匹配的槽。

### 断开所有槽 <a name="signal-disconnect-all"></a>

<!-- signature:riwo.toolkit.signal.disconnect.all -->

移除此信号实例的全部连接。

### 断开对象上的所有槽 <a name="signal-disconnect-object"></a>

<!-- signature:riwo.toolkit.signal.disconnect.object -->

移除与传入共享对象关联的所有连接。

已经开始的信号发射可能持有旧连接快照。因此，断开操作会影响后续创建的快照，但不会取消已经选中并准备调用的槽。

## 发射和屏蔽信号 <a name="emit"></a>

### `emit(args...)` <a name="signal-emit"></a>

<!-- signature:riwo.toolkit.signal.emit -->

向当前连接集合发布事件。对于非 awaitable 信号，同步槽执行完成、异步槽完成调度、反压槽执行完成后，调用才返回。对于 awaitable 信号，返回的 awaitable 会在已连接槽完成后完成。

### `operator()(args...)` <a name="signal-operator-call"></a>

<!-- signature:riwo.toolkit.signal.operator-call -->

以函数调用语法发射信号。行为和返回类型与 `emit()` 相同。

### `block(bool)` <a name="signal-block"></a>

<!-- signature:riwo.toolkit.signal.block -->

传入 `true` 可屏蔽信号发射，传入 `false` 可恢复发射。屏蔽状态只作用于当前信号实例。

### `is_blocked()` <a name="signal-is-blocked"></a>

<!-- signature:riwo.toolkit.signal.is-blocked -->

返回当前信号实例是否处于屏蔽状态。

## 可直接使用的别名 <a name="alias"></a>

### `signal<Func>` <a name="signal-alias"></a>

<!-- signature:riwo.toolkit.signal.signal -->

无需定义自定义 CRTP 派生类型时，使用此别名。例如，`signal<void(int, std::string_view)>` 发射一个整数和一个字符串视图。

## 示例 <a name="example"></a>

[信号与槽示例](signal-slot-example.md)连接自由函数和 lambda，发射两次信号，并在两次发射之间只断开自由函数槽。第一次调用会到达两个槽，第二次只到达 lambda。

## 错误、线程和生命周期 <a name="errors"></a>

连接约束会在编译期拒绝不兼容的槽。对对象执行连接或断开操作时传入空 `std::shared_ptr` 会抛出 `riwo::invalid_argument`。运行时 `std::any` 或 `std::variant` 值无法转换时会跳过该槽。

同步槽在发射信号的线程上运行。异步槽使用配置的执行器；未指定执行器时使用 Riwo 默认 I/O 上下文。应让该上下文运行到队列中的任务完成。反压模式可能因发射方阻塞执行器唯一线程而死锁。通过 `std::shared_ptr` 连接的对象以弱引用保存。只要槽仍可能运行，其捕获的引用、指针和视图就必须有效，并且要同步并发发射期间访问的共享状态。

对于 awaitable 信号，等待 `emit()` 结果时可观察到槽抛出的异常。非 awaitable 信号上的异步槽独立调度，其完成状态和异常不会通过发射调用返回。

## 相关页面 <a name="related"></a>

- [Toolkit 信号与槽示例](signal-slot-example.md)
- [观察者 API](observer-api.md)
- [解析带类型的配置](configuration-api.md)
- [Toolkit 模块](../modules/toolkit-index.md)
