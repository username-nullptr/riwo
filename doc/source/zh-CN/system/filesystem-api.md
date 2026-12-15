监视目录直接子项、通过锁文件协调进程、解析应用目录并管理临时资源。

## 头文件和 CMake {#header-and-cmake}

包含公开头文件并链接 System 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## 声明 {#declarations}

每个条目均展示安装头文件中的声明并说明用途。

### `riwo::system::directory_change_kind` {#riwo-system-filesystem-riwo-system-directory-change-kind}

{{signature:riwo.system.filesystem.riwo.system.directory_change_kind}}

标识直接子项是新建、修改还是移除。

### `riwo::system::directory_change_kind::created` {#riwo-system-filesystem-riwo-system-directory-change-kind-created}

{{signature:riwo.system.filesystem.riwo.system.directory_change_kind.created}}

该目录项在前后两次目录快照之间出现。

### `riwo::system::directory_change_kind::modified` {#riwo-system-filesystem-riwo-system-directory-change-kind-modified}

{{signature:riwo.system.filesystem.riwo.system.directory_change_kind.modified}}

该目录项的元数据在前后两次目录快照之间发生变化。

### `riwo::system::directory_change_kind::removed` {#riwo-system-filesystem-riwo-system-directory-change-kind-removed}

{{signature:riwo.system.filesystem.riwo.system.directory_change_kind.removed}}

该目录项在前后两次目录快照之间消失。

### `riwo::system::directory_change` {#riwo-system-filesystem-riwo-system-directory-change}

{{signature:riwo.system.filesystem.riwo.system.directory_change}}

公开字段：

- `kind` — 表示该目录项是新建、修改还是移除。
- `path` — 发生变化的直接子项路径。

### `riwo::system::directory_watcher` {#riwo-system-filesystem-riwo-system-directory-watcher}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher}}

定期比较目录直接子项，并在 wait() 观察到变化时完成操作。

### `riwo::system::directory_watcher::executor_type` {#riwo-system-filesystem-riwo-system-directory-watcher-executor-type}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.executor_type}}

用于调度目录监视器操作的执行器类型。

### `riwo::system::directory_watcher::executor_t` {#riwo-system-filesystem-riwo-system-directory-watcher-executor-t}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.executor_t}}

executor_type 的简写别名。

### `riwo::system::directory_watcher::path_t` {#riwo-system-filesystem-riwo-system-directory-watcher-path-t}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.path_t}}

监视目录和变化项使用的文件系统路径类型。

### `riwo::system::directory_watcher::changes_t` {#riwo-system-filesystem-riwo-system-directory-watcher-changes-t}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.changes_t}}

wait() 返回的 directory_change 记录向量。

### `riwo::system::directory_watcher::clock_t` {#riwo-system-filesystem-riwo-system-directory-watcher-clock-t}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.clock_t}}

用于监视间隔和定时等待的单调时钟。

### `riwo::system::directory_watcher::interval_t` {#riwo-system-filesystem-riwo-system-directory-watcher-interval-t}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.interval_t}}

配置轮询间隔使用的时长类型。

### `riwo::system::directory_watcher::directory_watcher` {#riwo-system-filesystem-riwo-system-directory-watcher-directory-watcher}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.directory_watcher}}

定期比较目录直接子项，并在 wait() 观察到变化时完成操作。

### `riwo::system::directory_watcher::operator =` {#riwo-system-filesystem-riwo-system-directory-watcher-operator-equals}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.operator-equals}}

将 other 的所有权移动到此对象。

### `riwo::system::directory_watcher::~directory_watcher` {#riwo-system-filesystem-riwo-system-directory-watcher-destructor}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.destructor}}

释放此对象拥有的资源。

### `riwo::system::directory_watcher::open 重载 1` {#riwo-system-filesystem-riwo-system-directory-watcher-open}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.open}}

打开现有目录并开始轮询。此重载使用传入的调度器。轮询间隔决定比较目录快照的频率。

### `riwo::system::directory_watcher::open 重载 2` {#riwo-system-filesystem-riwo-system-directory-watcher-open-overload-2}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.open.overload-2}}

在兼容的默认 I/O 执行器上打开现有目录并开始轮询。轮询间隔决定比较目录快照的频率。

### `riwo::system::directory_watcher::wait` {#riwo-system-filesystem-riwo-system-directory-watcher-wait}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.wait}}

等待下一批新建、修改或移除的直接子项。任一时刻只能有一个活动等待操作。时间点或完成令牌决定同步或异步完成方式。

### `riwo::system::directory_watcher::cancel` {#riwo-system-filesystem-riwo-system-directory-watcher-cancel}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.cancel}}

取消当前等待操作和定时器。之后再次调用 wait() 可继续观察目录变化。

### `riwo::system::directory_watcher::get_executor` {#riwo-system-filesystem-riwo-system-directory-watcher-get-executor}

{{signature:riwo.system.filesystem.riwo.system.directory_watcher.get_executor}}

返回此监视器关联的执行器。其执行上下文必须比监视器对象活得更久。

### `riwo::system::file_lock` {#riwo-system-filesystem-riwo-system-file-lock}

{{signature:riwo.system.filesystem.riwo.system.file_lock}}

持有与持久锁文件路径关联的进程间排他锁。

### `riwo::system::file_lock::file_lock` {#riwo-system-filesystem-riwo-system-file-lock-file-lock}

{{signature:riwo.system.filesystem.riwo.system.file_lock.file_lock}}

持有与持久锁文件路径关联的进程间排他锁。

### `riwo::system::file_lock::operator =` {#riwo-system-filesystem-riwo-system-file-lock-operator-equals}

{{signature:riwo.system.filesystem.riwo.system.file_lock.operator-equals}}

将 other 的所有权移动到此对象。

### `riwo::system::file_lock::~file_lock` {#riwo-system-filesystem-riwo-system-file-lock-destructor}

{{signature:riwo.system.filesystem.riwo.system.file_lock.destructor}}

释放此对象拥有的资源。

### `riwo::system::file_lock::try_lock` {#riwo-system-filesystem-riwo-system-file-lock-try-lock}

{{signature:riwo.system.filesystem.riwo.system.file_lock.try_lock}}

尝试获取锁。optional 为空表示其他进程已经持锁。

### `riwo::system::file_lock::owns_lock` {#riwo-system-filesystem-riwo-system-file-lock-owns-lock}

{{signature:riwo.system.filesystem.riwo.system.file_lock.owns_lock}}

报告当前对象是否持有进程间锁。

### `riwo::system::file_lock::unlock` {#riwo-system-filesystem-riwo-system-file-lock-unlock}

{{signature:riwo.system.filesystem.riwo.system.file_lock.unlock}}

释放锁。锁文件仍保留，以便其他进程使用同一路径同步。

### `riwo::system::application_paths` {#riwo-system-filesystem-riwo-system-application-paths}

{{signature:riwo.system.filesystem.riwo.system.application_paths}}

公开数据成员：

- `config` — 当前用户的配置文件目录。
- `data` — 当前用户的持久应用数据目录。
- `cache` — 可重新生成的缓存数据目录。
- `state` — 当前用户的应用状态目录。

### `riwo::system::app_paths` {#riwo-system-filesystem-riwo-system-app-paths}

{{signature:riwo.system.filesystem.riwo.system.app_paths}}

根据应用标识解析当前用户的配置、数据、缓存和状态路径。此函数不会创建目录；标识无效或操作系统调用失败时返回错误。

### `riwo::system::basic_temp_path` {#riwo-system-filesystem-riwo-system-basic-temp-path}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path}}

拥有自动生成的临时文件或目录，并在对象销毁时删除。

### `riwo::system::basic_temp_path::basic_temp_path` {#riwo-system-filesystem-riwo-system-basic-temp-path-basic-temp-path}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path.basic_temp_path}}

拥有自动生成的临时文件或目录，并在对象销毁时删除。

### `riwo::system::basic_temp_path::operator =` {#riwo-system-filesystem-riwo-system-basic-temp-path-operator-equals}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path.operator-equals}}

将 other 的所有权移动到此对象。

### `riwo::system::basic_temp_path::~basic_temp_path` {#riwo-system-filesystem-riwo-system-basic-temp-path-destructor}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path.destructor}}

释放此对象拥有的资源。

### `riwo::system::basic_temp_path::create` {#riwo-system-filesystem-riwo-system-basic-temp-path-create}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path.create}}

使用指定工厂和清理函数创建唯一临时文件或目录。返回的所有者对象析构时会移除该资源。

### `riwo::system::basic_temp_path::release` {#riwo-system-filesystem-riwo-system-basic-temp-path-release}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path.release}}

将路径交给调用方，并关闭自动删除。

### `riwo::system::basic_temp_path::remove` {#riwo-system-filesystem-riwo-system-basic-temp-path-remove}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path.remove}}

删除所拥有的临时资源，并报告文件系统错误。

### `riwo::system::basic_temp_path::path` {#riwo-system-filesystem-riwo-system-basic-temp-path-path}

{{signature:riwo.system.filesystem.riwo.system.basic_temp_path.path}}

返回对象当前拥有的路径。

### `riwo::system::temp_file` {#riwo-system-filesystem-riwo-system-temp-file}

{{signature:riwo.system.filesystem.riwo.system.temp_file}}

临时文件所有者。析构时会删除文件，除非 release() 已转移清理责任。

### `riwo::system::temp_directory` {#riwo-system-filesystem-riwo-system-temp-directory}

{{signature:riwo.system.filesystem.riwo.system.temp_directory}}

临时目录所有者。析构时会删除目录，除非 release() 已转移清理责任。

## 行为 {#behavior}

directory_watcher 轮询目录直接子项。监视器存续期间保持调度器有效，并且同一时刻只保留一个 wait。file_lock::try_lock 可以区分操作系统错误和锁已被其他进程持有。临时资源所有者会在析构时删除资源，除非 release() 已移交路径。app_paths() 只解析目录，不会创建目录。

## 错误和生命周期 {#errors}

文件系统错误通过 expected 或 sys_expected 返回。获取锁失败表现为成功结果中包含空 optional。unlock() 可重复调用，锁文件会保留。临时资源所有者只支持移动；调用 release() 后由调用方清理资源。

## 相关文档 {#related}

- {{page:system.example.directory-watcher}}
- {{page:system.example.files}}
- {{page:module.system}}
