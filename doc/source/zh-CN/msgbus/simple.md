Msgbus 的 `simple` 示例使用两个本地参与者，在默认域和具名域中发布并接收消息。示例演示域注册、主题订阅、异步发布以及参与者的有序关闭。

## 示例功能 <a name="what-it-does"></a>

程序在单个进程中运行并使用本地后端。它为默认域和 `control` 打开参与者，注册两个域，然后订阅默认域中的所有主题以及 `control/device/status`，最后向两个地址各发布一条消息。回调投递到独立的 `asio::io_context` 队列中，示例发布完成后轮询队列并执行回调。下面的流程直接从示例源码抽取：

<!-- snippet:msgbus.publish-subscribe.flow -->
[`examples/msgbus/simple.cpp`](../../../../examples/msgbus/simple.cpp)
<!-- /snippet -->

入口函数通过 `asio::io_context` 运行协程并等待完成。由于示例使用本地后端，因此不需要 D-Bus 服务、组播网络、外部进程或命令行参数。

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录配置一个干净的构建目录，启用 Msgbus 和示例，然后构建对应目标：

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.simple --parallel
```

从仓库根目录运行程序。Windows 多配置生成器的可执行文件路径中要包含 `Release` 目录。若使用共享库，请将 Riwo 输出目录加入 `PATH`。

```powershell
$env:PATH = ".\build-msgbus\output\bin\Release;.\build-msgbus\output\bin;$env:PATH"
.\build-msgbus\output\examples\msgbus\Release\simple.exe
```

Windows 单配置构建的可执行文件路径中省略 `Release`。Linux 和 macOS 使用：

```sh
./build-msgbus/output/examples/msgbus/simple
```

程序不需要参数，成功时退出码为 0。输出包含两条发布消息：

```text
default/device/status = ready
control/device/status = enabled
```

## 控制流程 <a name="control-flow"></a>

`run()` 创建默认参与者和名为 `control` 的参与者，再使用 `riwo::use_awaitable` 打开二者。`set_domain()` 将它们注册到本地路由层。不指定地址的订阅会监听默认域的所有主题，第二个订阅则显式选择 `control/device/status`。程序分别向对应地址发布 `ready` 和 `enabled`。本地投递会在 `publish()` 完成前进入队列，因此 `callbacks.poll()` 会执行两个回调。最后示例通过 `unset_domain()` 注销域，并等待两个参与者关闭。

可运行源码为 [`examples/msgbus/simple.cpp`](../../../../examples/msgbus/simple.cpp)。[Msgbus 模块概览](../modules/msgbus-index.md)介绍后端和域路由，[发布和订阅教程](publish-subscribe.md)则按步骤讲解该流程。
