## 接口声明 <a name="declarations"></a>

进程级注册表与按地址进行的操作声明在 `<riwo/msgbus/simple.h>` 中。

#### `riwo::msgbus::set_domain` <a name="set-domain"></a>

<!-- signature:riwo.msgbus.set-domain -->

按域名注册弱引用，并替换旧的同名注册。使用期间应保持该域有效且处于打开状态。

#### `riwo::msgbus::set_domain`（重载 2） <a name="set-domain.overload-2"></a>

<!-- signature:riwo.msgbus.set-domain.overload-2 -->

注册给定参与者拥有的域。简易 API 使用该域期间，应保持参与者有效且处于打开状态。

#### `riwo::msgbus::unset_domain` <a name="unset-domain"></a>

<!-- signature:riwo.msgbus.unset-domain -->

仅在注册仍指向此域时移除。其后添加的同名注册会保留。

#### `riwo::msgbus::unset_domain`（重载 2） <a name="unset-domain.overload-2"></a>

<!-- signature:riwo.msgbus.unset-domain.overload-2 -->

移除指定名称的注册。名称为空时选择当前 `default_domain()`。

#### `riwo::msgbus::publish` <a name="publish"></a>

<!-- signature:riwo.msgbus.publish -->

查找地址中的域，使用默认选项向地址中的主题发布。发送期间操作拥有负载。

#### `riwo::msgbus::publish`（重载 2） <a name="publish.overload-2"></a>

<!-- signature:riwo.msgbus.publish.overload-2 -->

使用显式 `publish_options` 向已注册的地址发布，例如设置截止时间。完成时交付回执，或报告查找和发送错误。

#### `riwo::msgbus::subscribe` <a name="subscribe"></a>

<!-- signature:riwo.msgbus.subscribe -->

使用默认队列设置订阅已注册默认域的全部主题。默认 detached 令牌会在注册完成前返回句柄。

#### `riwo::msgbus::subscribe`（重载 2） <a name="subscribe.overload-2"></a>

<!-- signature:riwo.msgbus.subscribe.overload-2 -->

用给定的队列限制与可选回调执行器订阅已注册默认域的全部主题。

#### `riwo::msgbus::subscribe`（重载 3） <a name="subscribe.overload-3"></a>

<!-- signature:riwo.msgbus.subscribe.overload-3 -->

使用默认选项订阅地址中的主题。地址中的域名为空时使用当前默认域。

#### `riwo::msgbus::subscribe`（重载 4） <a name="subscribe.overload-4"></a>

<!-- signature:riwo.msgbus.subscribe.overload-4 -->

按地址订阅，并显式设置队列与执行器选项。以 detached 令牌启动后，可在返回的句柄上调用 `wait_registered()` 查看注册结果。

## 使用方式 <a name="behavior"></a>

先打开域或参与者，再通过 `set_domain()` 注册。按地址发送或订阅期间，应保持注册对象有效。注册另一个同名域会替换查找目标。地址中的域名为空时，使用 `default_domain()`。要订阅全部主题，可省略地址，或在后端支持通配订阅时将主题设为 `*` 或 `#`。显式传入的地址若主题为空，该地址无效。

订阅默认使用 detached 令牌，在注册完成前返回。应通过 `wait_registered()` 确认结果，并在接收期间保留句柄。不再接收时，先关闭相关订阅，再移除注册并关闭拥有者。移除注册只影响后续查找，已有端点的生命周期由域关闭控制。

## 错误与取消 <a name="errors"></a>

地址中的域没有有效注册时，操作报告 `operation_aborted`。已注册的域尚未打开时，操作报告 `not_connected`。发送也可能因主题无效、负载超过上限或到达发布截止时间而失败。使用 detached 令牌订阅时，应调用 `wait_registered()` 来确认域查找与后端注册结果。

## 相关页面 <a name="related"></a>
[Msgbus 概览](../modules/msgbus-index.md)、[发布与订阅教程](publish-subscribe.md)、[简易 API 示例](simple.md)和 [topic state 示例](topic-state-example.md)。
