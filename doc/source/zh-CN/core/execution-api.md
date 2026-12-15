Core 的事件循环函数用于运行安排到默认上下文的任务，并让应用用指定结果码停止循环。

## 概览 {#overview}

先安排任务，再进入事件循环。应用准备退出时，可以让处理函数或另一个线程发出停止请求。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/core/execution.h>` 并链接已安装的 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 函数 {#declarations}

### 运行事件循环 {#exec}

{{api:riwo.core.exec}} 在调用线程中运行处理函数，并返回事件循环的结果码。

### 停止事件循环 {#exit}

{{api:riwo.core.exit}} 请求停止循环，并指定返回给调用方的结果码。

## 启动与停止 {#behavior}

Execution 示例用 `riwo::dispatch()` 安排任务，在 `main()` 中进入事件循环，并在已安排的任务中请求停止。

## 错误 {#errors}

全局事件循环已在运行时，再次尝试进入会抛出 `riwo::runtime_error`。启动和停止请求的具体行为可在各函数参考页查询。

## 线程与取消 {#threading-and-cancellation}

调用线程会运行事件循环，直到循环停止。其他线程也可以发出停止请求。停止对排队任务的影响见 {{api:riwo.core.exit}}。

## 相关页面 {#related}

- {{page:core.execution-model}}
- {{page:core.schedule-work}}
- {{page:core.execution}}
