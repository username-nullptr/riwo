`modules` 注册应用组件，按依赖顺序启动，并按相反顺序停止。调用 `do_init()` 前，应先注册初始化函数和清理回调。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/toolkit/modules.h>` 或 `<riwo/toolkit.h>`，并链接 Toolkit 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## 注册模块和依赖 <a name="declarations"></a>

### `modules` <a name="ref-modules"></a>

<!-- signature:riwo.toolkit.modules -->

在进程范围内按名称管理启动与清理回调。应在开始初始化前完成模块注册。

#### `dependency` <a name="ref-modules-dependency"></a>

<!-- signature:riwo.toolkit.modules.dependency -->

每个模块都有唯一名称。`dependency::parents` 列出必须先启动的模块，`children` 声明反向关系。注册表会将这些边组合为一个依赖图。使用 `reg_init()` 或 `RIWO_TOOLKIT_MODULE_INIT` 宏注册初始化函数。初始化函数可以不接收参数，也可以接收命令行 `string_vector`，返回类型可以是 `void` 或 `bool`。`void` 函数正常返回即表示成功，`bool` 返回值用于报告成功或失败。

使用 `RIWO_TOOLKIT_MODULE_DEINIT` 宏或 `reg_deinit()` 注册可选清理回调。即使某个名称没有初始化函数，也可以为其注册清理回调，适用于只需刷新或关闭的进程级功能。

### 初始化结果 <a name="ref-modules-unexpected"></a>

<!-- signature:riwo.toolkit.modules.unexpected -->

`do_init()` 接受 `argc` 和 `argv`、`string_vector` 或无参数形式。默认同步初始化。完成令牌可请求 future 或分离执行。回调重载可以在执行器上调度完成通知。可以检查 `failures`、`unregistered` 和 `children`，分别定位失败模块、缺失注册和因依赖失败而跳过的模块。`startup_exceptions` 保存捕获的异常。注册表会尝试停止已经启动的模块，并将清理失败记录在 `rollback_failures` 中。

## 启动和停止依赖图 <a name="behavior"></a>

此程序输出已注册的依赖图，使用进程参数初始化模块，然后停止依赖图并检查两个关闭结果字段。

<!-- snippet:toolkit.modules.lifecycle -->
[`examples/toolkit/modules/main.cpp`](../../../../examples/toolkit/modules/main.cpp)
<!-- /snippet -->

只有父模块成功后，模块才会启动。停止时会按依赖关系的反向顺序执行清理回调。启动失败后，之前成功启动的模块会自动回滚。`do_stop()` 返回 `stop_result`，其中包含清理失败列表 `failures` 和 `busy` 标志。初始化或关闭操作正在进行时，`busy` 为 true。`sprint()` 返回已注册依赖图的文本表示。

## 错误与生命周期 <a name="errors"></a>

模块注册发生在静态初始化期间，因此程序必须链接所有参与注册的翻译单元。名称必须唯一，依赖关系必须无环。无效的图配置可能在初始化期间抛出异常。初始化函数失败或抛出异常时，其依赖模块不会启动。发生清理错误后，注册表仍会尝试执行其余清理回调，并报告错误。

## 完整公共声明 <a name="full-declarations"></a>

以下代码块列出完整的公共声明，包括所有重载。上文说明了这些 API 的行为和使用方式。

### 模块注册表 <a name="reference-modules"></a>

#### `riwo::toolkit::modules::init_func_v` <a name="ref-modules-init-func-v"></a>

<!-- signature:riwo.toolkit.modules.init-func-v -->

检查初始化函数是否可无参调用或接收 `string_vector`，并返回 `void` 或 `bool`。

#### `riwo::toolkit::modules::reg_init` <a name="ref-modules-reg-init-with-dependencies"></a>

<!-- signature:riwo.toolkit.modules.reg-init.with-dependencies -->

按指定依赖关系注册初始化函数。父模块须先启动，子模块须等待本模块初始化完成。

#### `riwo::toolkit::modules::reg_init` <a name="ref-modules-reg-init"></a>

<!-- signature:riwo.toolkit.modules.reg-init -->

注册初始化函数，本次调用不额外声明父模块或子模块。

#### `riwo::toolkit::modules::init_callable_v` <a name="ref-modules-init-callable-v"></a>

<!-- signature:riwo.toolkit.modules.init-callable-v -->

检查完成回调能否接收启动报告，或能否无参调用。

#### `riwo::toolkit::modules::init_token_v` <a name="ref-modules-init-token-v"></a>

<!-- signature:riwo.toolkit.modules.init-token-v -->

检查模块启动能否使用指定的同步、future、分离式或回调式完成令牌。

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-argc-argv-token"></a>

<!-- signature:riwo.toolkit.modules.do-init.argc-argv.token -->

将进程参数复制到向量后启动依赖图。默认令牌会等待并返回启动报告。

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-arguments-token"></a>

<!-- signature:riwo.toolkit.modules.do-init.arguments.token -->

将已有参数向量传给初始化函数。使用 `use_future` 可取得包含启动报告的 future。

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-no-arguments-token"></a>

<!-- signature:riwo.toolkit.modules.do-init.no-arguments.token -->

使用空参数向量启动。分离式令牌会丢弃启动报告。

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-argc-argv-callback"></a>

<!-- signature:riwo.toolkit.modules.do-init.argc-argv.callback -->

使用进程参数启动模块，并在 `exec` 上调度完成回调。

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-arguments-callback"></a>

<!-- signature:riwo.toolkit.modules.do-init.arguments.callback -->

以给定的参数向量启动模块，通过所选执行器调度结果回调。

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-no-arguments-callback"></a>

<!-- signature:riwo.toolkit.modules.do-init.no-arguments.callback -->

使用空的应用参数列表启动，并通过指定执行器通知完成。

#### `riwo::toolkit::modules::stop_result` <a name="ref-modules-stop-result"></a>

<!-- signature:riwo.toolkit.modules.stop-result -->

通过 `busy` 判断是否已有相关操作正在执行，通过 `failures` 查找清理失败的模块。

#### `riwo::toolkit::modules::reg_deinit` <a name="ref-modules-reg-deinit"></a>

<!-- signature:riwo.toolkit.modules.reg-deinit -->

按模块名称注册清理回调。即使模块无需初始化，也可单独注册清理回调。

#### `riwo::toolkit::modules::do_stop` <a name="ref-modules-do-stop"></a>

<!-- signature:riwo.toolkit.modules.do-stop -->

按依赖关系的逆序尝试清理。即使只有一个模块注册了清理回调，也应检查返回结果。

#### `riwo::toolkit::modules::sprint` <a name="ref-modules-sprint"></a>

<!-- signature:riwo.toolkit.modules.sprint -->

返回已注册依赖图的文本表示，便于启动前检查依赖关系。

## 相关页面 <a name="related"></a>

- [Toolkit 模块生命周期示例](modules-example.md) 展示依赖排序、启动失败和回滚。
- [Toolkit 模块](../modules/toolkit-index.md) 介绍 Toolkit 模块。
- [riwo::toolkit::logger](logging-api.md) 展示清理回调使用 Toolkit 日志器。
