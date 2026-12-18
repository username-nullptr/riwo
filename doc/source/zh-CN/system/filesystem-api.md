监视目录直接子项、通过锁文件协调进程、解析应用目录并管理临时资源。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含公开头文件并链接 System 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## 声明 <a name="declarations"></a>

每个条目均展示安装头文件中的声明并说明用途。

### `riwo::system::directory_change_kind` <a name="riwo-system-filesystem-riwo-system-directory-change-kind"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind -->

标识直接子项是新建、修改还是移除。

### `riwo::system::directory_change_kind::created` <a name="riwo-system-filesystem-riwo-system-directory-change-kind-created"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind.created -->

该目录项在前后两次目录快照之间出现。

### `riwo::system::directory_change_kind::modified` <a name="riwo-system-filesystem-riwo-system-directory-change-kind-modified"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind.modified -->

该目录项的元数据在前后两次目录快照之间发生变化。

### `riwo::system::directory_change_kind::removed` <a name="riwo-system-filesystem-riwo-system-directory-change-kind-removed"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind.removed -->

该目录项在前后两次目录快照之间消失。

### `riwo::system::directory_change` <a name="riwo-system-filesystem-riwo-system-directory-change"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change -->

公开字段：

- `kind` — 表示该目录项是新建、修改还是移除。
- `path` — 发生变化的直接子项路径。

### `riwo::system::directory_watcher` <a name="riwo-system-filesystem-riwo-system-directory-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_watcher -->

`directory_watcher` 是 `basic_directory_watcher<>` 的别名，默认执行器类型为 `asio::any_io_executor`。

### `riwo::system::basic_directory_watcher` <a name="riwo-system-filesystem-riwo-system-basic-directory-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher -->

在 `wait()` 期间定期比较目录直接子项的快照。可通过 `basic_directory_watcher<Exec>` 指定执行器类型。

### `riwo::system::basic_directory_watcher::executor_type` <a name="riwo-system-filesystem-riwo-system-directory-watcher-executor-type"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.executor_type -->

用于调度目录监视器操作的执行器类型。

### `riwo::system::basic_directory_watcher::executor_t` <a name="riwo-system-filesystem-riwo-system-directory-watcher-executor-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.executor_t -->

executor_type 的简写别名。

### `riwo::system::basic_directory_watcher::path_t` <a name="riwo-system-filesystem-riwo-system-directory-watcher-path-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.path_t -->

监视目录和变化项使用的文件系统路径类型。

### `riwo::system::basic_directory_watcher::changes_t` <a name="riwo-system-filesystem-riwo-system-directory-watcher-changes-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.changes_t -->

wait() 返回的 directory_change 记录向量。

### `riwo::system::basic_directory_watcher::basic_directory_watcher 默认构造` <a name="riwo-system-filesystem-riwo-system-directory-watcher-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.default-constructor -->

创建空监视器。可以将 `open()` 成功返回的监视器移动赋值给它。默认构造或移出后的空对象调用 `cancel()` 不执行任何操作，调用 `wait()` 会报告 `std::errc::invalid_argument`。

### `riwo::system::basic_directory_watcher::basic_directory_watcher 移动构造` <a name="riwo-system-filesystem-riwo-system-directory-watcher-directory-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.basic_directory_watcher -->

从 `other` 接管监视器及其尚未完成的等待操作。

### `riwo::system::basic_directory_watcher::operator =` <a name="riwo-system-filesystem-riwo-system-directory-watcher-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.operator-equals -->

将 other 的所有权移动到此对象。

### `riwo::system::basic_directory_watcher::~basic_directory_watcher` <a name="riwo-system-filesystem-riwo-system-directory-watcher-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.destructor -->

释放此对象拥有的资源。

### `riwo::system::basic_directory_watcher::open 重载 1` <a name="riwo-system-filesystem-riwo-system-directory-watcher-open"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.open -->

使用传入的调度器打开现有目录。轮询间隔接受正的 `std::chrono::duration`，例如 `2.5ms`，默认值为 `100ms`。间隔会向上取整到时钟刻度。间隔超出有效范围时返回 `std::errc::invalid_argument`。

### `riwo::system::basic_directory_watcher::open 重载 2` <a name="riwo-system-filesystem-riwo-system-directory-watcher-open-overload-2"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.open.overload-2 -->

使用默认 I/O 执行器。轮询间隔规则与上一重载相同，默认值为 `100ms`。

### `riwo::system::basic_directory_watcher::wait` <a name="riwo-system-filesystem-riwo-system-directory-watcher-wait"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.wait -->

等待下一批新建、修改或移除的直接子项。任一时刻只能有一个活动等待操作。时间点或完成令牌决定同步或异步完成方式。

### `riwo::system::basic_directory_watcher::cancel` <a name="riwo-system-filesystem-riwo-system-directory-watcher-cancel"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.cancel -->

取消当前等待操作和定时器。之后再次调用 wait() 可继续观察目录变化。

### `riwo::system::basic_directory_watcher::get_executor` <a name="riwo-system-filesystem-riwo-system-directory-watcher-get-executor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.get_executor -->

返回此监视器关联的执行器。其执行上下文必须比监视器对象活得更久。 空监视器的 `asio::any_io_executor` 为空。其他类型在兼容时使用默认 I/O 执行器，否则抛出 `std::system_error`。

### `riwo::system::file_lock` <a name="riwo-system-filesystem-riwo-system-file-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock -->

持有与持久锁文件路径关联的进程间排他锁。

### `riwo::system::file_lock::file_lock 默认构造` <a name="riwo-system-filesystem-riwo-system-file-lock-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.default-constructor -->

创建不持有锁的对象。此时 `owns_lock()` 返回 `false`，调用 `unlock()` 不执行任何操作。

### `riwo::system::file_lock::file_lock 移动构造` <a name="riwo-system-filesystem-riwo-system-file-lock-file-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.file_lock -->

接管 `other` 持有的锁。移动后，`other` 不再持锁。

### `riwo::system::file_lock::operator =` <a name="riwo-system-filesystem-riwo-system-file-lock-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.operator-equals -->

释放当前持有的锁，再接管 `other` 持有的锁。

### `riwo::system::file_lock::~file_lock` <a name="riwo-system-filesystem-riwo-system-file-lock-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.destructor -->

释放此对象拥有的资源。

### `riwo::system::file_lock::try_lock` <a name="riwo-system-filesystem-riwo-system-file-lock-try-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.try_lock -->

尝试获取锁。optional 为空表示其他进程已经持锁。

### `riwo::system::file_lock::owns_lock` <a name="riwo-system-filesystem-riwo-system-file-lock-owns-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.owns_lock -->

报告当前对象是否持有进程间锁。

### `riwo::system::file_lock::unlock` <a name="riwo-system-filesystem-riwo-system-file-lock-unlock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.unlock -->

释放锁。锁文件仍保留，以便其他进程使用同一路径同步。

### `riwo::system::application_paths` <a name="riwo-system-filesystem-riwo-system-application-paths"></a>

<!-- signature:riwo.system.filesystem.riwo.system.application_paths -->

公开数据成员：

- `config` — 当前用户的配置文件目录。
- `data` — 当前用户的持久应用数据目录。
- `cache` — 可重新生成的缓存数据目录。
- `state` — 当前用户的应用状态目录。

### `riwo::system::app_paths` <a name="riwo-system-filesystem-riwo-system-app-paths"></a>

<!-- signature:riwo.system.filesystem.riwo.system.app_paths -->

根据应用标识解析当前用户的配置、数据、缓存和状态路径。此函数不会创建目录；标识无效或操作系统调用失败时返回错误。

### `riwo::system::basic_temp_path` <a name="riwo-system-filesystem-riwo-system-basic-temp-path"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path -->

拥有自动生成的临时文件或目录，并在对象销毁时删除。

### `riwo::system::basic_temp_path::basic_temp_path 默认构造` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.default-constructor -->

构造空对象，不创建文件或目录。此时 `path()` 和 `release()` 均返回空路径，`remove()` 直接返回成功。

### `riwo::system::basic_temp_path::basic_temp_path 移动构造` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-basic-temp-path"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.basic_temp_path -->

接管 `other` 的路径及清理责任，移动后 `other` 为空。

### `riwo::system::basic_temp_path::operator =` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.operator-equals -->

将 other 的所有权移动到此对象。

### `riwo::system::basic_temp_path::~basic_temp_path` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.destructor -->

释放此对象拥有的资源。

### `riwo::system::basic_temp_path::create` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-create"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.create -->

使用指定工厂和清理函数创建唯一临时文件或目录。返回的所有者对象析构时会移除该资源。

### `riwo::system::basic_temp_path::release` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-release"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.release -->

将路径交给调用方，并关闭自动删除。

### `riwo::system::basic_temp_path::remove` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-remove"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.remove -->

删除所拥有的临时资源，并报告文件系统错误。

### `riwo::system::basic_temp_path::path` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-path"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.path -->

返回对象当前拥有的路径。

### `riwo::system::temp_file` <a name="riwo-system-filesystem-riwo-system-temp-file"></a>

<!-- signature:riwo.system.filesystem.riwo.system.temp_file -->

临时文件所有者。析构时会删除文件，除非 release() 已转移清理责任。

### `riwo::system::temp_directory` <a name="riwo-system-filesystem-riwo-system-temp-directory"></a>

<!-- signature:riwo.system.filesystem.riwo.system.temp_directory -->

临时目录所有者。析构时会删除目录，除非 release() 已转移清理责任。

## 行为 <a name="behavior"></a>

directory_watcher 轮询目录直接子项。监视器存续期间保持调度器有效，并且同一时刻只保留一个 wait。file_lock::try_lock 可以区分操作系统错误和锁已被其他进程持有。临时资源所有者会在析构时删除资源，除非 release() 已移交路径。app_paths() 只解析目录，不会创建目录。

## 错误和生命周期 <a name="errors"></a>

文件系统错误通过 expected 或 sys_expected 返回。获取锁失败表现为成功结果中包含空 optional。unlock() 可重复调用，锁文件会保留。临时资源所有者只支持移动；调用 release() 后由调用方清理资源。

## 相关文档 <a name="related"></a>

- [System 目录监视器示例](directory-watcher-example.md)
- [System 文件示例](files-example.md)
- [System 模块](../modules/system-index.md)
