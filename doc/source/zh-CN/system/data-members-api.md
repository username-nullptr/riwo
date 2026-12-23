## 声明 <a name="declarations"></a>

以下公开聚合成员按其 C++ 名称单独编入索引。调用相关操作前，先配置其所属对象中的选项字段。

### 文件系统变更 <a name="filesystem-changes"></a>

#### `riwo::system::filesystem_change::kind` <a name="system-field-filesystem-change-kind"></a>

<!-- signature:riwo.system.field.filesystem-change-kind -->

标识观察到的目录项是新建、修改、删除还是重命名。其类型为 `filesystem_change_kind`。

#### `riwo::system::filesystem_change::path` <a name="system-field-filesystem-change-path"></a>

<!-- signature:riwo.system.field.filesystem-change-path -->

保存本次变更对应的文件系统路径。

#### `riwo::system::filesystem_change::old_path` <a name="system-field-filesystem-change-old-path"></a>

<!-- signature:riwo.system.field.filesystem-change-old-path -->

重命名前的绝对路径。其他变更中此字段为空。

### 动态库加载 <a name="library-options"></a>

#### `riwo::system::library_options::search_dirs` <a name="system-field-library-options-search-dirs"></a>

<!-- signature:riwo.system.field.library-options-search-dirs -->

设置解析裸库名称时按顺序搜索的目录。列表为空时使用可执行文件所在目录。

#### `riwo::system::library_options::version` <a name="system-field-library-options-version"></a>

<!-- signature:riwo.system.field.library-options-version -->

解析平台库名称时请求的库版本。留空时使用平台默认的名称解析规则。

#### `riwo::system::library_options::search` <a name="system-field-library-options-search"></a>

<!-- signature:riwo.system.field.library-options-search -->

选择动态库依赖项的搜索策略。`platform_default` 遵循操作系统行为，`library_and_system` 同时搜索库目录和系统目录。

#### `riwo::system::library_options::exact_path` <a name="system-field-library-options-exact-path"></a>

<!-- signature:riwo.system.field.library-options-exact-path -->

为 true 时，将传入的库名称作为精确路径处理，不执行裸名称解析。

#### `riwo::system::library_options::bind_now` <a name="system-field-library-options-bind-now"></a>

<!-- signature:riwo.system.field.library-options-bind-now -->

在 Unix 系统上请求立即绑定符号。Windows 使用其标准导入行为。

#### `riwo::system::library::error::stage` <a name="system-field-library-error-stage"></a>

<!-- signature:riwo.system.field.library-error-stage -->

区分库名称解析失败和已解析库加载失败。

#### `riwo::system::library::error::code` <a name="system-field-library-error-code"></a>

<!-- signature:riwo.system.field.library-error-code -->

保存解析或加载操作失败时对应的系统错误。

#### `riwo::system::library::error::attempted_paths` <a name="system-field-library-error-attempted-paths"></a>

<!-- signature:riwo.system.field.library-error-attempted-paths -->

列出名称解析时尝试过的候选文件系统路径。加载已解析路径失败时，该列表可能为空。

#### `riwo::system::library::error::message` <a name="system-field-library-error-message"></a>

<!-- signature:riwo.system.field.library-error-message -->

保存库错误附带的诊断文本。

### 应用程序路径 <a name="application-paths"></a>

#### `riwo::system::application_paths::config` <a name="system-field-application-paths-config"></a>

<!-- signature:riwo.system.field.application-paths-config -->

保存 `app_paths()` 返回的当前用户配置目录。

#### `riwo::system::application_paths::data` <a name="system-field-application-paths-data"></a>

<!-- signature:riwo.system.field.application-paths-data -->

保存 `app_paths()` 返回的当前用户数据目录。

#### `riwo::system::application_paths::cache` <a name="system-field-application-paths-cache"></a>

<!-- signature:riwo.system.field.application-paths-cache -->

保存 `app_paths()` 返回的当前用户缓存目录。

#### `riwo::system::application_paths::state` <a name="system-field-application-paths-state"></a>

<!-- signature:riwo.system.field.application-paths-state -->

保存 `app_paths()` 返回的当前用户状态目录。

### 子进程标准流 <a name="process-stdio"></a>

#### `riwo::system::process_stream::mode` <a name="system-field-process-stream-mode"></a>

<!-- signature:riwo.system.field-process-stream-mode -->

选择子进程标准流连接到管道、继承父进程流、丢弃输出还是重定向到文件。

#### `riwo::system::process_stream::path` <a name="system-field-process-stream-path"></a>

<!-- signature:riwo.system.field-process-stream-path -->

当 `mode` 为 `process_stream_mode::file` 时，指定文件重定向目标。

#### `riwo::system::process_stdio::input` <a name="system-field-process-stdio-input"></a>

<!-- signature:riwo.system.field-process-stdio-input -->

配置子进程标准输入。默认的管道模式允许通过进程对象异步写入输入。

#### `riwo::system::process_stdio::output` <a name="system-field-process-stdio-output"></a>

<!-- signature:riwo.system.field-process-stdio-output -->

配置子进程标准输出。使用管道模式可通过进程对象读取输出。

#### `riwo::system::process_stdio::error` <a name="system-field-process-stdio-error"></a>

<!-- signature:riwo.system.field-process-stdio-error -->

独立于标准输出配置子进程标准错误。

### 有界进程捕获 <a name="process-capture"></a>

#### `riwo::system::process_capture_options::timeout` <a name="system-field-process-capture-options-timeout"></a>

<!-- signature:riwo.system.field-process-capture-options-timeout -->

设置运行超时，超过后捕获操作会终止子进程。默认值为 30 秒。

#### `riwo::system::process_capture_options::max_stdout_bytes` <a name="system-field-process-capture-options-max-stdout-bytes"></a>

<!-- signature:riwo.system.field-process-capture-options-max-stdout-bytes -->

限制捕获结果保留的标准输出字节数。默认上限为 1 MiB。

#### `riwo::system::process_capture_options::max_stderr_bytes` <a name="system-field-process-capture-options-max-stderr-bytes"></a>

<!-- signature:riwo.system.field-process-capture-options-max-stderr-bytes -->

限制捕获结果保留的标准错误字节数。默认上限为 1 MiB。

#### `riwo::system::process_capture_options::work_path` <a name="system-field-process-capture-options-work-path"></a>

<!-- signature:riwo.system.field-process-capture-options-work-path -->

设置子进程的工作目录。路径为空时使用操作系统默认值。

#### `riwo::system::process_capture_result::exit_code` <a name="system-field-process-capture-result-exit-code"></a>

<!-- signature:riwo.system.field-process-capture-result-exit-code -->

保存子进程正常结束时返回的退出码。

#### `riwo::system::process_capture_result::stdout_data` <a name="system-field-process-capture-result-stdout-data"></a>

<!-- signature:riwo.system.field-process-capture-result-stdout-data -->

保存标准输出捕获数据，最多为 `max_stdout_bytes` 字节。

#### `riwo::system::process_capture_result::stderr_data` <a name="system-field-process-capture-result-stderr-data"></a>

<!-- signature:riwo.system.field-process-capture-result-stderr-data -->

保存标准错误捕获数据，最多为 `max_stderr_bytes` 字节。

#### `riwo::system::process_capture_result::stdout_truncated` <a name="system-field-process-capture-result-stdout-truncated"></a>

<!-- signature:riwo.system.field-process-capture-result-stdout-truncated -->

标准输出超过配置的捕获上限时为 true。

#### `riwo::system::process_capture_result::stderr_truncated` <a name="system-field-process-capture-result-stderr-truncated"></a>

<!-- signature:riwo.system.field-process-capture-result-stderr-truncated -->

标准错误超过配置的捕获上限时为 true。

## 行为与用法 <a name="behavior"></a>

这些聚合成员都是普通的公开 C++ 数据成员。调用 `library::resolve()`、`library::open()` 或进程捕获操作前设置选项。捕获操作会填充结果字段。`app_paths()` 只计算用户路径，不会创建目录。

## 错误与限制 <a name="errors"></a>

字段本身不执行操作，也不会抛出异常。字段值会影响所属的库或进程操作。通过所属操作的 `expected` 或 `sys_expected` 结果检查失败，并在输出超过限制时检查 `process_capture_result` 的截断标志。

## 相关文档 <a name="related"></a>

- [动态库 API](library-api.md) 介绍动态库解析和加载错误。
- [进程管理 API](process-api.md) 介绍流模式和有界捕获。
- [用户与应用路径 API](user-paths-api.md) 介绍当前用户的应用程序目录。
- [文件、目录与锁 API](filesystem-api.md) 介绍目录变更通知。
