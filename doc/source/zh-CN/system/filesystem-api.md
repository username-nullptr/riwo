监视文件和目录、通过锁文件协调进程、解析应用目录并管理临时资源。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含公开头文件并链接 System 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## 声明 <a name="declarations"></a>

每个条目均展示安装头文件中的声明并说明用途。

### `riwo::system::filesystem_change_kind` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind -->

标识新建、修改、移除或重命名。

### `riwo::system::filesystem_change_kind::created` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-created"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.created -->

该目录项在前后两次目录快照之间出现。

### `riwo::system::filesystem_change_kind::modified` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-modified"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.modified -->

该目录项的元数据在前后两次目录快照之间发生变化。

### `riwo::system::filesystem_change_kind::removed` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-removed"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.removed -->

该目录项在前后两次目录快照之间消失。

### `riwo::system::filesystem_change_kind::renamed` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-renamed"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.renamed -->

两个受监视路径之间出现了文件标识匹配的移动。无法确定来源时可能分别报告移除和新建。

### `riwo::system::filesystem_change` <a name="riwo-system-filesystem-riwo-system-filesystem-change"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change -->

公开字段：

- `kind` — 变更类型。
- `path` — 发生变化的绝对路径。
- `old_path` — 重命名前的路径。

### `riwo::system::filesystem_watcher` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_watcher -->

`filesystem_watcher` 是 `basic_filesystem_watcher<>` 的别名，默认执行器类型为 `asio::any_io_executor`。

### `riwo::system::basic_filesystem_watcher` <a name="riwo-system-filesystem-riwo-system-basic-filesystem-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher -->

同一个执行器可监视多个文件和目录。Windows 使用 ReadDirectoryChangesW，Linux 和 Android 使用 inotify，macOS 和 FreeBSD 使用 kqueue。原生通知触发快照比较，定期扫描补查漏掉的变化，也适用于无法注册系统通知的路径。

### `riwo::system::basic_filesystem_watcher::executor_type` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-executor-type"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.executor_type -->

用于调度文件系统监视器操作的执行器类型。

### `riwo::system::basic_filesystem_watcher::executor_t` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-executor-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.executor_t -->

executor_type 的简写别名。

### `riwo::system::basic_filesystem_watcher::path_t` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-path-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.path_t -->

监视目录和变化项使用的文件系统路径类型。

### `riwo::system::basic_filesystem_watcher::changes_t` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-changes-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.changes_t -->

wait() 返回的 filesystem_change 记录向量。

### `riwo::system::basic_filesystem_watcher::basic_filesystem_watcher 默认构造` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.default-constructor -->

创建空监视器。可以将 `open()` 成功返回的监视器移动赋值给它。默认构造或移出后的空对象调用 `cancel()` 不执行任何操作，调用 `wait()` 会报告 `std::errc::invalid_argument`。

### `riwo::system::basic_filesystem_watcher::basic_filesystem_watcher 移动构造` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-filesystem-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.basic_filesystem_watcher -->

从 `other` 接管监视器及其尚未完成的等待操作。

### `riwo::system::basic_filesystem_watcher::operator =` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.operator-equals -->

将 other 的所有权移动到此对象。

### `riwo::system::basic_filesystem_watcher::~basic_filesystem_watcher` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.destructor -->

释放此对象拥有的资源。

### `riwo::system::basic_filesystem_watcher::open 重载 1` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-open"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.open -->

在指定调度器上创建空监视器。兜底扫描间隔默认 2 秒，正的时间长度向上取整到时钟刻度。无效或超出范围的间隔返回 std::errc::invalid_argument。

### `riwo::system::basic_filesystem_watcher::open 重载 2` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-open-overload-2"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.open.overload-2 -->

使用默认 I/O 执行器，间隔规则同上。

### `riwo::system::basic_filesystem_watcher::add_file` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-add-file"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.add_file -->

按绝对路径监视单个文件。允许在文件创建前注册。重复注册同一文件没有副作用。传入目录会返回 is_a_directory。

### `riwo::system::basic_filesystem_watcher::add_directory` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-add-directory"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.add_directory -->

注册现有目录和直接子项。传入 true 可监视所有后代，遍历时跳过目录符号链接和联接点。改变模式前先移除原注册。

### `riwo::system::basic_filesystem_watcher::remove` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-remove"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.remove -->

停止监视指定路径，不改动文件。其他重叠的注册仍然有效。未注册的路径返回 no_such_file_or_directory。

### `riwo::system::basic_filesystem_watcher::wait` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-wait"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.wait -->

返回下一批变更。每次只能有一个活动等待，等待期间可添加或移除路径。快照会合并短暂变化，继续调用 wait 可接收后续批次。

### `riwo::system::basic_filesystem_watcher::cancel` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-cancel"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.cancel -->

取消当前等待操作和定时器。之后再次调用 wait() 可继续观察目录变化。

### `riwo::system::basic_filesystem_watcher::get_executor` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-get-executor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.get_executor -->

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

删除或重命名后，监视器继续监视原路径。监视器存续期间保持调度器有效，并且同一时刻只保留一个 wait。file_lock::try_lock 可以区分操作系统错误和锁已被其他进程持有。临时资源所有者会在析构时删除资源，除非 release() 已移交路径。app_paths() 只解析目录，不会创建目录。

## 错误和生命周期 <a name="errors"></a>

文件系统错误通过 expected 或 sys_expected 返回。获取锁失败表现为成功结果中包含空 optional。unlock() 可重复调用，锁文件会保留。临时资源所有者只支持移动；调用 release() 后由调用方清理资源。

## 相关文档 <a name="related"></a>

- [System 文件系统监视器示例](filesystem-watcher-example.md)
- [System 文件示例](files-example.md)
- [System 模块](../modules/system-index.md)
