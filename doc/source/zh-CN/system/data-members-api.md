## 声明 {#declarations}

以下公开聚合成员按其 C++ 名称单独编入索引。调用相关操作前，先配置其所属对象中的选项字段。

### 目录变更 {#directory-changes}

#### `riwo::system::directory_change::kind` {#system-field-directory-change-kind}

{{signature:riwo.system.field.directory-change-kind}}

标识观察到的目录项是新建、修改还是删除。其类型为 `directory_change_kind`。

#### `riwo::system::directory_change::path` {#system-field-directory-change-path}

{{signature:riwo.system.field.directory-change-path}}

保存本次变更对应的文件系统路径。

### 动态库加载 {#library-options}

#### `riwo::system::library_options::search_dirs` {#system-field-library-options-search-dirs}

{{signature:riwo.system.field.library-options-search-dirs}}

设置解析裸库名称时按顺序搜索的目录。列表为空时使用可执行文件所在目录。

#### `riwo::system::library_options::version` {#system-field-library-options-version}

{{signature:riwo.system.field.library-options-version}}

解析平台库名称时请求的库版本。留空时使用平台默认的名称解析规则。

#### `riwo::system::library_options::search` {#system-field-library-options-search}

{{signature:riwo.system.field.library-options-search}}

选择动态库依赖项的搜索策略。`platform_default` 遵循操作系统行为，`library_and_system` 同时搜索库目录和系统目录。

#### `riwo::system::library_options::exact_path` {#system-field-library-options-exact-path}

{{signature:riwo.system.field.library-options-exact-path}}

为 true 时，将传入的库名称作为精确路径处理，不执行裸名称解析。

#### `riwo::system::library_options::bind_now` {#system-field-library-options-bind-now}

{{signature:riwo.system.field.library-options-bind-now}}

在 Unix 系统上请求立即绑定符号。Windows 使用其标准导入行为。

#### `riwo::system::library::error::stage` {#system-field-library-error-stage}

{{signature:riwo.system.field.library-error-stage}}

区分库名称解析失败和已解析库加载失败。

#### `riwo::system::library::error::code` {#system-field-library-error-code}

{{signature:riwo.system.field.library-error-code}}

保存解析或加载操作失败时对应的系统错误。

#### `riwo::system::library::error::attempted_paths` {#system-field-library-error-attempted-paths}

{{signature:riwo.system.field.library-error-attempted-paths}}

列出名称解析时尝试过的候选文件系统路径。加载已解析路径失败时，该列表可能为空。

#### `riwo::system::library::error::message` {#system-field-library-error-message}

{{signature:riwo.system.field.library-error-message}}

保存库错误附带的诊断文本。

### 应用程序路径 {#application-paths}

#### `riwo::system::application_paths::config` {#system-field-application-paths-config}

{{signature:riwo.system.field.application-paths-config}}

保存 `app_paths()` 返回的当前用户配置目录。

#### `riwo::system::application_paths::data` {#system-field-application-paths-data}

{{signature:riwo.system.field.application-paths-data}}

保存 `app_paths()` 返回的当前用户数据目录。

#### `riwo::system::application_paths::cache` {#system-field-application-paths-cache}

{{signature:riwo.system.field.application-paths-cache}}

保存 `app_paths()` 返回的当前用户缓存目录。

#### `riwo::system::application_paths::state` {#system-field-application-paths-state}

{{signature:riwo.system.field.application-paths-state}}

保存 `app_paths()` 返回的当前用户状态目录。

### 子进程标准流 {#process-stdio}

#### `riwo::system::process_stream::mode` {#system-field-process-stream-mode}

{{signature:riwo.system.field-process-stream-mode}}

选择子进程标准流连接到管道、继承父进程流、丢弃输出还是重定向到文件。

#### `riwo::system::process_stream::path` {#system-field-process-stream-path}

{{signature:riwo.system.field-process-stream-path}}

当 `mode` 为 `process_stream_mode::file` 时，指定文件重定向目标。

#### `riwo::system::process_stdio::input` {#system-field-process-stdio-input}

{{signature:riwo.system.field-process-stdio-input}}

配置子进程标准输入。默认的管道模式允许通过进程对象异步写入输入。

#### `riwo::system::process_stdio::output` {#system-field-process-stdio-output}

{{signature:riwo.system.field-process-stdio-output}}

配置子进程标准输出。使用管道模式可通过进程对象读取输出。

#### `riwo::system::process_stdio::error` {#system-field-process-stdio-error}

{{signature:riwo.system.field-process-stdio-error}}

独立于标准输出配置子进程标准错误。

### 有界进程捕获 {#process-capture}

#### `riwo::system::process_capture_options::timeout` {#system-field-process-capture-options-timeout}

{{signature:riwo.system.field-process-capture-options-timeout}}

设置运行超时，超过后捕获操作会终止子进程。默认值为 30 秒。

#### `riwo::system::process_capture_options::max_stdout_bytes` {#system-field-process-capture-options-max-stdout-bytes}

{{signature:riwo.system.field-process-capture-options-max-stdout-bytes}}

限制捕获结果保留的标准输出字节数。默认上限为 1 MiB。

#### `riwo::system::process_capture_options::max_stderr_bytes` {#system-field-process-capture-options-max-stderr-bytes}

{{signature:riwo.system.field-process-capture-options-max-stderr-bytes}}

限制捕获结果保留的标准错误字节数。默认上限为 1 MiB。

#### `riwo::system::process_capture_options::work_path` {#system-field-process-capture-options-work-path}

{{signature:riwo.system.field-process-capture-options-work-path}}

设置子进程的工作目录。路径为空时使用操作系统默认值。

#### `riwo::system::process_capture_result::exit_code` {#system-field-process-capture-result-exit-code}

{{signature:riwo.system.field-process-capture-result-exit-code}}

保存子进程正常结束时返回的退出码。

#### `riwo::system::process_capture_result::stdout_data` {#system-field-process-capture-result-stdout-data}

{{signature:riwo.system.field-process-capture-result-stdout-data}}

保存标准输出捕获数据，最多为 `max_stdout_bytes` 字节。

#### `riwo::system::process_capture_result::stderr_data` {#system-field-process-capture-result-stderr-data}

{{signature:riwo.system.field-process-capture-result-stderr-data}}

保存标准错误捕获数据，最多为 `max_stderr_bytes` 字节。

#### `riwo::system::process_capture_result::stdout_truncated` {#system-field-process-capture-result-stdout-truncated}

{{signature:riwo.system.field-process-capture-result-stdout-truncated}}

标准输出超过配置的捕获上限时为 true。

#### `riwo::system::process_capture_result::stderr_truncated` {#system-field-process-capture-result-stderr-truncated}

{{signature:riwo.system.field-process-capture-result-stderr-truncated}}

标准错误超过配置的捕获上限时为 true。

## 行为与用法 {#behavior}

这些聚合成员都是普通的公开 C++ 数据成员。调用 `library::resolve()`、`library::open()` 或进程捕获操作前设置选项。捕获操作会填充结果字段。`app_paths()` 只计算用户路径，不会创建目录。

## 错误与限制 {#errors}

字段本身不执行操作，也不会抛出异常。字段值会影响所属的库或进程操作。通过所属操作的 `expected` 或 `sys_expected` 结果检查失败，并在输出超过限制时检查 `process_capture_result` 的截断标志。

## 相关文档 {#related}

- {{page:api.system.library}} 介绍动态库解析和加载错误。
- {{page:api.system.process}} 介绍流模式和有界捕获。
- {{page:api.system.user-paths}} 介绍当前用户的应用程序目录。
- {{page:api.system.filesystem}} 介绍目录变更通知。
