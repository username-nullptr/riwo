`riwo::toolkit::observer<Signatures...>` 会将通知路由到观察者类型和数字 ID 均匹配的接收者。每个接收者都可以选择回调使用的执行器。

- [浏览观察者示例](observer-example.md)
- [与信号和槽连接比较](signal-slot-api.md)

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/toolkit/observer.h>` 并链接 Toolkit 组件。本页声明均位于 `riwo::toolkit` 命名空间。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## 行为 <a name="behavior"></a>

先创建共享接收者并注册回调，再按匹配的签名和 ID 触发通知。注册表会先复制回调，再在接收者执行器上调度，因此注销接收者无法撤回已经排队的工作。

## 声明 <a name="declarations"></a>

## 观察者类型 <a name="observer-types"></a>

### `basic_observer_base<Derived, Exec, Funcs...>` <a name="basic-observer-base"></a>

<!-- signature:riwo.toolkit.observer.basic-observer-base -->

用于定义包含一个或多个回调签名的接收者的基类。具体接收者类型、执行器类型 `Exec` 和签名包共同决定注册表匹配条件及回调集合。通过 `make()` 创建接收者，以便注册回调时可以使用 `shared_from_this()`。

### 所有权和回调别名 <a name="observer-type-aliases"></a>

#### `ptr_t` <a name="observer-ptr-type"></a>

<!-- signature:riwo.toolkit.observer.ptr -->

指向具体观察者类型的共享指针，供 `make()` 返回。

#### `callbacks_t` <a name="observer-callbacks-type"></a>

<!-- signature:riwo.toolkit.observer.callbacks -->

每种已声明的函数签名对应一个回调向量，这些向量共同组成一个元组。

#### `callbacks_tuple_t` <a name="observer-callbacks-tuple-type"></a>

<!-- signature:riwo.toolkit.observer.callbacks-tuple -->

`ptr_t` 是 `make()` 和 `on_triggered()` 返回的所有者指针。`callbacks_t` 为每个签名保存一个回调向量。`callbacks_tuple_t` 为每个签名保存其回调函数类型。

### 执行器别名 <a name="observer-executor-aliases"></a>

#### `executor_type` <a name="observer-executor-type"></a>

<!-- signature:riwo.toolkit.observer.executor-type -->

观察者的执行器类型，由模板参数 `Exec` 指定。

#### `executor_t` <a name="observer-executor-alias"></a>

<!-- signature:riwo.toolkit.observer.executor -->

两个别名均指执行器类型 `Exec`。

#### 回调类型和索引特征 <a name="observer-callback-type"></a>

<!-- signature:riwo.toolkit.observer.callback -->

按从零开始的索引 `Idx` 选取 `std::function` 类型，供 `on_triggered<Idx>()` 注册回调。

#### `idx_valid_v` <a name="observer-index-valid"></a>

<!-- signature:riwo.toolkit.observer.index-valid -->

`callback_t<Idx>` 选择从零开始计数的第 `Idx` 个签名对应的 `std::function` 类型。`idx_valid_v<Idx>` 在该索引属于 `Funcs...` 时为 true。

### `basic_observer<Exec, Funcs...>` <a name="basic-observer"></a>

<!-- signature:riwo.toolkit.observer.basic-observer -->

可直接使用的接收者别名，允许显式指定执行器类型。

### `observer_base<Derived, Funcs...>` <a name="observer-base"></a>

<!-- signature:riwo.toolkit.observer.observer-base -->

为自定义接收者提供的基类别名，执行器类型为 `asio::any_io_executor`。

### `observer<Funcs...>` <a name="observer"></a>

<!-- signature:riwo.toolkit.observer.observer -->

使用 `asio::any_io_executor` 的可直接使用的接收者别名。例如，`observer<void(int)>` 在回调索引 `0` 接收一个整数通知。

## 构造并注册接收者 <a name="construction"></a>

### `basic_observer_base(id, exec)` <a name="observer-constructor"></a>

<!-- signature:riwo.toolkit.observer.constructor -->

注册具体观察者类型、数字 `id` 和执行器。执行器类型兼容时，默认实参使用 `riwo::io_context()`。自定义执行器类型通常需要显式传入匹配的执行器。

### `~basic_observer_base()` <a name="observer-destructor"></a>

<!-- signature:riwo.toolkit.observer.destructor -->

对象销毁时注销接收者。已经复制回调的触发操作仍可能在注销后派发这些回调。

### `make(args...)` <a name="observer-make"></a>

<!-- signature:riwo.toolkit.observer.make -->

在 `std::shared_ptr` 中创建接收者，并将 `args...` 转发给构造函数。先用此工厂创建对象，再调用 `on_triggered()`，因为注册回调时会使用 `shared_from_this()`。

## 注册并发送通知 <a name="notification"></a>

### `on_triggered<Idx>(callback)` <a name="observer-on-triggered"></a>

<!-- signature:riwo.toolkit.observer.on-triggered -->

将回调追加到索引 `Idx` 对应的列表，并返回接收者的共享指针以便链式注册。若多个回调都应收到同一匹配通知，可在同一索引上注册多个回调。

### `trigger<Idx>(id, args...)` <a name="observer-trigger"></a>

<!-- signature:riwo.toolkit.observer.trigger -->

通知具体观察者类型和数字 `id` 均匹配的接收者，并使用索引 `Idx` 对应的回调。`args...` 必须能传给该索引的回调签名。没有已注册的匹配对象时，调用会直接返回。

实现会在安排派发前复制匹配回调和参数值。请传入可复制的载荷。调用回调前会释放注册表锁，因此回调代码可以注册或销毁接收者，而不会在持锁期间运行。

普通回调会在接收者的执行器上运行，其返回值会被丢弃。返回 Riwo awaitable 的回调会作为协程在该执行器上派发。如果当前线程已与执行器兼容，执行器可能直接运行派发的回调。

### `get_executor()` <a name="observer-get-executor"></a>

<!-- signature:riwo.toolkit.observer.get-executor -->

返回已注册给接收者的执行器副本。如果显式传入执行上下文，应让它保持存活并运行，直到该上下文上的回调全部处理完毕。

## 接收通知 <a name="example"></a>

[观察者示例](observer-example.md)创建 ID 为 `1001` 的接收者，在索引 `0` 注册回调，再投递一个携带数值 `42` 的触发任务。回调打印该数值并停止默认事件循环。

<!-- snippet:toolkit.observer.trigger -->
[`examples/toolkit/observer.cpp`](../../../../examples/toolkit/observer.cpp)
<!-- /snippet -->

## 错误、线程和生命周期 <a name="errors"></a>

索引超出签名包范围或参数列表不兼容时会在编译期报错。如果 `trigger()` 找不到具体类型和数字 ID 均匹配的接收者，则不执行任何操作。在不由 `std::shared_ptr` 管理的对象上调用 `on_triggered()` 可能抛出 `std::bad_weak_ptr`。

回调会在持有注册表锁时复制，并在释放锁后调用。接收者可能在复制之后销毁，因此已经选中待派发的回调仍可能执行。回调结束前应保持捕获的引用、指针和视图有效。多个执行器线程可能并发运行回调，因此应同步它们访问的应用状态。

## 相关页面 <a name="related"></a>

- [Toolkit 观察者示例](observer-example.md)
- [信号与槽](signal-slot-api.md)
- [解析带类型的配置](configuration-api.md)
- [Toolkit 模块](../modules/toolkit-index.md)
