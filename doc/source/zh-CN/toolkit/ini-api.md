`basic_ini` 用具名分组和键存储 INI 数据，通过 `basic_value` 转换值，并使用关联的执行器读写文件。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/toolkit/ini.h>` 或 `<riwo/toolkit.h>`，并链接 Toolkit 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## 类型和值访问 <a name="declarations"></a>

### `basic_ini` 与字符别名 <a name="ref-basic-ini"></a>

<!-- signature:riwo.toolkit.basic-ini -->

`ini`、`u8ini`、`u16ini`、`u32ini` 和 `wini` 分别选择 `char`、`char8_t`、`char16_t`、`char32_t` 和 `wchar_t`。第二个模板参数指定文件操作使用的执行器，默认值为 `asio::any_io_executor`。

### 分组和键 <a name="ref-basic-ini-group-key"></a>

<!-- signature:riwo.toolkit.basic-ini.group-key -->

使用 `group_key{group, key}` 定位一个条目，也可以从二元 `pair` 或二元素 `tuple` 转换得到。`read()` 在键没有值时返回空 optional，`write()` 插入或替换条目。

`operator[](group_key)` 返回存储的值。对非常量对象使用下标时，缺少的条目会插入默认值。如果需要区分“缺少值”和“默认构造的值”，请使用 `read()`。`read()` 和 `write()` 的字符串重载接受仅含一个斜杠的 `group/key` 路径。

双参数 `operator[]` 重载仅在 `RIWO_CPLUSPLUS >= 202100L` 时声明。较早的语言模式请改用 `group_key` 参数。

### 分组键集合 <a name="ref-basic-ini-keys"></a>

<!-- signature:riwo.toolkit.basic-ini-keys -->

`basic_ini_keys` 表示一个分组中的键值表。常量下标和 `read()` 返回 optional，可变下标会插入值。可以遍历分组枚举条目，也可以用 `find()` 和 `size()` 查询。

## 读取和写入文件 <a name="file-operations"></a>

### `load()` 和 `load_or()` <a name="ref-basic-ini-load"></a>

<!-- signature:riwo.toolkit.basic-ini.load -->

传入文件路径可读取指定文件，不传路径时读取对象保存的文件名。`load()` 会通过所选完成令牌报告文件不存在或无法读取的错误。文件不存在时，`load_or()` 会以空数据集成功返回。解析成功后，两者都会将已读取条目合并到当前数据中。文件中的值会覆盖相同分组和键的条目，文件中没有的内存条目会保留。特别是，文件不存在时调用 `load_or()` 不会清除现有数据。

默认情况下，`load()`、`load_or()` 和 `sync()` 同步执行，成功时返回 `void`，遇到文件错误时抛出 `riwo::system_error`。如需显式检查错误，可像下方示例一样传入可写的错误码变量。异步操作可使用 `riwo::use_future` 等受支持的令牌，并保持执行器运行。这些公开重载不接受 `detached`。

### `sync()` <a name="ref-basic-ini-sync"></a>

<!-- signature:riwo.toolkit.basic-ini.sync -->

`sync()` 将当前数据写入对象保存的文件名，也可以写入指定路径。它会创建文件或替换文件内容。默认同步执行，并通过完成令牌报告文件错误。

### 定期保存与取消 <a name="ref-basic-ini-set-sync-period"></a>

<!-- signature:riwo.toolkit.basic-ini.set-sync-period -->

`set_sync_period()` 会先将时间长度转换为毫秒，再安排定期保存。小于一毫秒的正时间长度会转换为零并禁用定时器。`set_sync_on_delete()` 可选择在对象析构时保存。需要检查写入结果时仍应显式调用 `sync()`。`cancel()` 会取消对象已接受但尚未完成的文件操作。

## 创建 INI 文件 <a name="behavior"></a>

此示例加载可选文件，修改若干值，并在显式保存时处理写入错误。

<!-- snippet:toolkit.ini.load-sync -->
[`examples/toolkit/ini.cpp`](../../../../examples/toolkit/ini.cpp)
<!-- /snippet -->

`data()` 会复制整个数据映射。`set_data()` 会将传入条目合并到当前映射中，覆盖相同分组和键的值，并保留未传入的条目。`clear()` 会清空当前映射。`file_name()` 返回关联路径，`get_executor()` 返回文件操作使用的执行器。

## 线程安全与错误 <a name="errors"></a>

不同 `basic_ini` 对象可以独立使用。同一对象的文件任务会在内部串行处理，但程序仍须串行化访问同一对象可变状态的并发调用和完成处理程序。修改底层映射时，相关迭代器和引用可能失效。

请先校验文本路径 `group/key`，再调用 `read()` 或 `write()`，也可以直接传入 `group_key`。两个路径重载都声明为 `noexcept`。若内部解析器因路径无法拆分为两部分而抛出异常，进程会调用 `std::terminate()`。路径有效但键不存在时，`read()` 返回空的可选值。调用 `group()` 查找不存在的分组时会抛出 `riwo::runtime_error`。

文件读写失败时，所选的完成令牌决定错误报告方式。取消操作可以中断尚未完成的异步任务。

## 完整公共声明 <a name="full-declarations"></a>

以下代码块列出完整的公共声明，包括所有重载。上文说明了这些 API 的行为和使用方式。

### INI 类型与操作 <a name="reference-ini"></a>

#### `riwo::toolkit::basic_ini_keys::char_t` <a name="ref-basic-ini-keys-char-t"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.char-t -->

键名和值文本所用的字符类型。

#### `riwo::toolkit::basic_ini_keys::string_t` <a name="ref-basic-ini-keys-string-t"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.string-t -->

用于存储规范化键名的自有字符串类型。

#### `riwo::toolkit::basic_ini_keys::value_t` <a name="ref-basic-ini-keys-value-t"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.value-t -->

存储的值类型，提供 `basic_value` 的转换功能。

#### `riwo::toolkit::basic_ini_keys::map_t` <a name="ref-basic-ini-keys-map-t"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.map-t -->

从规范化键名到值的底层映射，由 `Map` 和 `MapArgs...` 指定。

#### `riwo::toolkit::basic_ini_keys::format_string` <a name="ref-basic-ini-keys-format-string"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.format-string -->

从格式化文本及其实参构造存储值时使用的格式字符串类型。

#### `riwo::toolkit::basic_ini_keys::basic_ini_keys` <a name="ref-basic-ini-keys-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.constructor -->

构造不含条目的键集合。

#### `riwo::toolkit::basic_ini_keys::~basic_ini_keys` <a name="ref-basic-ini-keys-destructor"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.destructor -->

销毁集合并释放其中存储的值。

#### `riwo::toolkit::basic_ini_keys::read` <a name="ref-basic-ini-keys-read-path"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.read.path -->

返回单个键对应值的副本。键不存在时返回空 optional。键名中的空格会替换为下划线。

#### `riwo::toolkit::basic_ini_keys::write` <a name="ref-basic-ini-keys-write-path"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.write.path -->

插入或替换一个值。查找前会将键名中的空格替换为下划线。

#### `riwo::toolkit::basic_ini_keys::operator[]` <a name="ref-basic-ini-keys-key-subscript-const"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.key-subscript.const -->

查找键但不插入，返回与 `read()` 相同的可选值副本。

#### `riwo::toolkit::basic_ini_keys::operator[]` <a name="ref-basic-ini-keys-key-subscript-mutable"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.key-subscript.mutable -->

返回已存值的引用。如果键不存在，则先插入默认构造的值。

#### `riwo::toolkit::basic_ini_keys::iterator` <a name="ref-basic-ini-keys-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.iterator -->

遍历键集合的迭代器，可修改映射值。

#### `riwo::toolkit::basic_ini_keys::const_iterator` <a name="ref-basic-ini-keys-const-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.const-iterator -->

遍历键集合的只读迭代器。

#### `riwo::toolkit::basic_ini_keys::reverse_iterator` <a name="ref-basic-ini-keys-reverse-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.reverse-iterator -->

反向遍历键集合的迭代器，可修改映射值。

#### `riwo::toolkit::basic_ini_keys::const_reverse_iterator` <a name="ref-basic-ini-keys-const-reverse-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.const-reverse-iterator -->

反向遍历键集合的只读迭代器。

#### `riwo::toolkit::basic_ini_keys::begin` <a name="ref-basic-ini-keys-begin-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.begin.overload-1 -->

返回可修改重载所用的迭代器，指向键集合的首个条目。

#### `riwo::toolkit::basic_ini_keys::cbegin` <a name="ref-basic-ini-keys-cbegin"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.cbegin -->

显式取得指向首个条目的只读迭代器，也适用于可修改的键集合。

#### `riwo::toolkit::basic_ini_keys::begin` <a name="ref-basic-ini-keys-begin-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.begin.overload-2 -->

在常量键集合上返回只读迭代器，指向首个条目。

#### `riwo::toolkit::basic_ini_keys::end` <a name="ref-basic-ini-keys-end-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.end.overload-1 -->

返回可修改重载所用的迭代器，指向键集合的正向遍历的尾后位置。

#### `riwo::toolkit::basic_ini_keys::cend` <a name="ref-basic-ini-keys-cend"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.cend -->

显式取得指向正向遍历的尾后位置的只读迭代器，也适用于可修改的键集合。

#### `riwo::toolkit::basic_ini_keys::end` <a name="ref-basic-ini-keys-end-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.end.overload-2 -->

在常量键集合上返回只读迭代器，指向正向遍历的尾后位置。

#### `riwo::toolkit::basic_ini_keys::rbegin` <a name="ref-basic-ini-keys-rbegin-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.rbegin.overload-1 -->

返回可修改重载所用的迭代器，指向键集合的逆序首个条目。

#### `riwo::toolkit::basic_ini_keys::crbegin` <a name="ref-basic-ini-keys-crbegin"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.crbegin -->

显式取得指向逆序首个条目的只读迭代器，也适用于可修改的键集合。

#### `riwo::toolkit::basic_ini_keys::rbegin` <a name="ref-basic-ini-keys-rbegin-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.rbegin.overload-2 -->

在常量键集合上返回只读迭代器，指向逆序首个条目。

#### `riwo::toolkit::basic_ini_keys::rend` <a name="ref-basic-ini-keys-rend-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.rend.overload-1 -->

返回可修改重载所用的迭代器，指向键集合的反向遍历的尾后位置。

#### `riwo::toolkit::basic_ini_keys::crend` <a name="ref-basic-ini-keys-crend"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.crend -->

显式取得指向反向遍历的尾后位置的只读迭代器，也适用于可修改的键集合。

#### `riwo::toolkit::basic_ini_keys::rend` <a name="ref-basic-ini-keys-rend-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.rend.overload-2 -->

在常量键集合上返回只读迭代器，指向反向遍历的尾后位置。

#### `riwo::toolkit::basic_ini_keys::find` <a name="ref-basic-ini-keys-find-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.find.overload-1 -->

按规范化后的键名查找，不插入条目。返回可修改迭代器，未找到时返回 `end()`。

#### `riwo::toolkit::basic_ini_keys::find` <a name="ref-basic-ini-keys-find-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.find.overload-2 -->

在常量集合中按规范化后的键名查找，返回只读迭代器，未找到时返回 `end()`。

#### `riwo::toolkit::basic_ini_keys::clear` <a name="ref-basic-ini-keys-clear"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.clear -->

删除此组中的所有键和值。

#### `riwo::toolkit::basic_ini_keys::size` <a name="ref-basic-ini-keys-size"></a>

<!-- signature:riwo.toolkit.basic-ini-keys.size -->

返回此组目前存储的键数。

#### `riwo::toolkit::basic_ini::char_t` <a name="ref-basic-ini-char-t"></a>

<!-- signature:riwo.toolkit.basic-ini.char-t -->

INI 组名、键名和值使用的字符类型。

#### `riwo::toolkit::basic_ini::executor_type` <a name="ref-basic-ini-executor-type"></a>

<!-- signature:riwo.toolkit.basic-ini.executor-type -->

由模板实参 `Exec` 指定的执行器类型。

#### `riwo::toolkit::basic_ini::executor_t` <a name="ref-basic-ini-executor-t"></a>

<!-- signature:riwo.toolkit.basic-ini.executor-t -->

`executor_type` 的别名，用于构造函数约束和执行器访问器。

#### `riwo::toolkit::basic_ini::map_temp` <a name="ref-basic-ini-map-temp"></a>

<!-- signature:riwo.toolkit.basic-ini.map-temp -->

将已配置的映射模板重新绑定到提供的键、值和策略类型。

#### `riwo::toolkit::basic_ini::ini_keys_t` <a name="ref-basic-ini-ini-keys-t"></a>

<!-- signature:riwo.toolkit.basic-ini.ini-keys-t -->

每个 INI 组所存储的键集合类型。

#### `riwo::toolkit::basic_ini::string_t` <a name="ref-basic-ini-string-t"></a>

<!-- signature:riwo.toolkit.basic-ini.string-t -->

用于名称和其他 INI 文本的自有字符串类型。

#### `riwo::toolkit::basic_ini::group_map_t` <a name="ref-basic-ini-group-map-t"></a>

<!-- signature:riwo.toolkit.basic-ini.group-map-t -->

从规范化组名到对应键集合的底层映射。

#### `riwo::toolkit::basic_ini::string_vector_t` <a name="ref-basic-ini-string-vector-t"></a>

<!-- signature:riwo.toolkit.basic-ini.string-vector-t -->

用于拆分文本组/键路径的同字符类型字符串集合。

#### `riwo::toolkit::basic_ini::path_t` <a name="ref-basic-ini-path-t"></a>

<!-- signature:riwo.toolkit.basic-ini.path-t -->

INI 文件操作使用的文件系统路径类型。

#### `riwo::toolkit::basic_ini::value_t` <a name="ref-basic-ini-value-t"></a>

<!-- signature:riwo.toolkit.basic-ini.value-t -->

每个键下存储的值类型。

#### `riwo::toolkit::basic_ini::unit_data_t` <a name="ref-basic-ini-unit-data-t"></a>

<!-- signature:riwo.toolkit.basic-ini.unit-data-t -->

数据快照中单个组的键名到值映射。

#### `riwo::toolkit::basic_ini::data_t` <a name="ref-basic-ini-data-t"></a>

<!-- signature:riwo.toolkit.basic-ini.data-t -->

组名到各组键值映射的快照表示，供 `data()` 和 `set_data()` 使用。

#### `riwo::toolkit::basic_ini::group_key::group_key` <a name="ref-basic-ini-group-key-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.group-key.constructor -->

依次复制组名和键名，并将两者中的空格替换为下划线。

#### `riwo::toolkit::basic_ini::group_key::group_key` <a name="ref-basic-ini-group-key-constructor-pair"></a>

<!-- signature:riwo.toolkit.basic-ini.group-key.constructor.pair -->

以 `pair.first` 为组名、`pair.second` 为键名，并规范化两者中的空格。

#### `riwo::toolkit::basic_ini::group_key::group_key` <a name="ref-basic-ini-group-key-constructor-tuple"></a>

<!-- signature:riwo.toolkit.basic-ini.group-key.constructor.tuple -->

取元组第 0 项作为组名、第 1 项作为键名，并规范化两者中的空格。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-context-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.context-constructor -->

从传入的执行上下文取得执行器并关联可选路径。通过 `load()` 读取文件。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-executor-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.executor-constructor -->

直接使用兼容执行器，关联可选路径，但不读取文件数据。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-file-name-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.file-name-constructor -->

使用 Riwo 的默认 I/O 上下文，并为后续文件操作关联指定路径。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-context-data-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.context-data-constructor -->

从上下文获取执行器，并用提供的数据初始化内存中的组和键。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-executor-data-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.executor-data-constructor -->

使用给定的兼容执行器初始化内存数据，可选文件名供后续文件操作使用。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-data-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.data-constructor -->

使用默认 I/O 上下文初始化内存数据，并可关联路径。

#### `riwo::toolkit::basic_ini::~basic_ini` <a name="ref-basic-ini-destructor"></a>

<!-- signature:riwo.toolkit.basic-ini.destructor -->

若已启用析构时保存，会尝试同步保存一次，但不报告错误。需要检查结果时应显式保存。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-move-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.move-constructor -->

转移 INI 状态，并为源对象保留使用相同执行器的空状态。

#### `riwo::toolkit::basic_ini::operator =` <a name="ref-basic-ini-move-assignment"></a>

<!-- signature:riwo.toolkit.basic-ini.move-assignment -->

用源对象的状态替换当前状态，再把源对象重置为空状态并保留相同的执行器。

#### `riwo::toolkit::basic_ini::basic_ini` <a name="ref-basic-ini-compatible-executor-constructor"></a>

<!-- signature:riwo.toolkit.basic-ini.compatible-executor-constructor -->

将 INI 状态移动到采用另一种兼容执行器类型的特化。

#### `riwo::toolkit::basic_ini::operator =` <a name="ref-basic-ini-compatible-executor-assignment"></a>

<!-- signature:riwo.toolkit.basic-ini.compatible-executor-assignment -->

从采用兼容执行器类型的特化移动状态，以替换当前 INI 状态。

#### `riwo::toolkit::basic_ini::read` <a name="ref-basic-ini-read-group-key"></a>

<!-- signature:riwo.toolkit.basic-ini.read.group-key -->

查找规范化后的组名和键名。返回可选值副本，组或键不存在时为空。

#### `riwo::toolkit::basic_ini::read` <a name="ref-basic-ini-read-path"></a>

<!-- signature:riwo.toolkit.basic-ini.read.path -->

拆分 `group/key` 路径并返回可选值副本。路径须包含一个斜杠，适用于目标已表示为文本的场景。

#### `riwo::toolkit::basic_ini::write` <a name="ref-basic-ini-write-group-key"></a>

<!-- signature:riwo.toolkit.basic-ini.write.group-key -->

在指定组和键下插入或替换值，组不存在时会创建。

#### `riwo::toolkit::basic_ini::write` <a name="ref-basic-ini-write-path"></a>

<!-- signature:riwo.toolkit.basic-ini.write.path -->

拆分带一个斜杠的 `group/key` 路径，并插入或替换对应条目。

#### `riwo::toolkit::basic_ini::group` <a name="ref-basic-ini-group-const"></a>

<!-- signature:riwo.toolkit.basic-ini.group.const -->

借用已有组的键集合以供只读访问。组不存在时抛出 `riwo::runtime_error`。

#### `riwo::toolkit::basic_ini::group` <a name="ref-basic-ini-group-mutable"></a>

<!-- signature:riwo.toolkit.basic-ini.group.mutable -->

借用已有组中可修改的键集合。组不存在时抛出 `riwo::runtime_error`。需要新建组时可用可修改下标。

#### `riwo::toolkit::basic_ini::operator[]` <a name="ref-basic-ini-group-subscript-const"></a>

<!-- signature:riwo.toolkit.basic-ini.group-subscript.const -->

返回已有组的只读引用。组不存在时的行为与 `group()` 相同。

#### `riwo::toolkit::basic_ini::operator[]` <a name="ref-basic-ini-group-subscript-mutable"></a>

<!-- signature:riwo.toolkit.basic-ini.group-subscript.mutable -->

返回可修改的组引用。组不存在时会创建空组。

#### `riwo::toolkit::basic_ini::operator[]` <a name="ref-basic-ini-group-key-subscript-const"></a>

<!-- signature:riwo.toolkit.basic-ini.group-key-subscript.const -->

通过常量组查询按值读取。若需明确区分缺失值，宜使用 `read()`。

#### `riwo::toolkit::basic_ini::operator[]` <a name="ref-basic-ini-group-key-subscript-mutable"></a>

<!-- signature:riwo.toolkit.basic-ini.group-key-subscript.mutable -->

返回已存值的引用，缺失的组或键会在返回前创建。

#### `riwo::toolkit::basic_ini::operator[]` <a name="ref-basic-ini-two-key-subscript-const"></a>

<!-- signature:riwo.toolkit.basic-ini.two-key-subscript.const -->

分别接收组名和键名，经常量查询后返回值副本。此重载仅在支持多参数下标的语言模式下提供。

#### `riwo::toolkit::basic_ini::operator[]` <a name="ref-basic-ini-two-key-subscript-mutable"></a>

<!-- signature:riwo.toolkit.basic-ini.two-key-subscript.mutable -->

分别接收组名和键名并返回可修改引用，缺失的条目会自动插入。此重载仅在支持多参数下标的语言模式下提供。

#### `riwo::toolkit::basic_ini::iterator` <a name="ref-basic-ini-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini.iterator -->

遍历组映射的迭代器，可修改映射值。

#### `riwo::toolkit::basic_ini::const_iterator` <a name="ref-basic-ini-const-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini.const-iterator -->

遍历组映射的只读迭代器。

#### `riwo::toolkit::basic_ini::reverse_iterator` <a name="ref-basic-ini-reverse-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini.reverse-iterator -->

反向遍历组映射的迭代器，可修改映射值。

#### `riwo::toolkit::basic_ini::const_reverse_iterator` <a name="ref-basic-ini-const-reverse-iterator"></a>

<!-- signature:riwo.toolkit.basic-ini.const-reverse-iterator -->

反向遍历组映射的只读迭代器。

#### `riwo::toolkit::basic_ini::begin` <a name="ref-basic-ini-begin-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini.begin.overload-1 -->

返回可修改重载所用的迭代器，指向组映射的首个条目。

#### `riwo::toolkit::basic_ini::cbegin` <a name="ref-basic-ini-cbegin"></a>

<!-- signature:riwo.toolkit.basic-ini.cbegin -->

显式取得指向首个条目的只读迭代器，也适用于可修改的组映射。

#### `riwo::toolkit::basic_ini::begin` <a name="ref-basic-ini-begin-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini.begin.overload-2 -->

在常量组映射上返回只读迭代器，指向首个条目。

#### `riwo::toolkit::basic_ini::end` <a name="ref-basic-ini-end-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini.end.overload-1 -->

返回可修改重载所用的迭代器，指向组映射的正向遍历的尾后位置。

#### `riwo::toolkit::basic_ini::cend` <a name="ref-basic-ini-cend"></a>

<!-- signature:riwo.toolkit.basic-ini.cend -->

显式取得指向正向遍历的尾后位置的只读迭代器，也适用于可修改的组映射。

#### `riwo::toolkit::basic_ini::end` <a name="ref-basic-ini-end-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini.end.overload-2 -->

在常量组映射上返回只读迭代器，指向正向遍历的尾后位置。

#### `riwo::toolkit::basic_ini::rbegin` <a name="ref-basic-ini-rbegin-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini.rbegin.overload-1 -->

返回可修改重载所用的迭代器，指向组映射的逆序首个条目。

#### `riwo::toolkit::basic_ini::crbegin` <a name="ref-basic-ini-crbegin"></a>

<!-- signature:riwo.toolkit.basic-ini.crbegin -->

显式取得指向逆序首个条目的只读迭代器，也适用于可修改的组映射。

#### `riwo::toolkit::basic_ini::rbegin` <a name="ref-basic-ini-rbegin-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini.rbegin.overload-2 -->

在常量组映射上返回只读迭代器，指向逆序首个条目。

#### `riwo::toolkit::basic_ini::rend` <a name="ref-basic-ini-rend-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini.rend.overload-1 -->

返回可修改重载所用的迭代器，指向组映射的反向遍历的尾后位置。

#### `riwo::toolkit::basic_ini::crend` <a name="ref-basic-ini-crend"></a>

<!-- signature:riwo.toolkit.basic-ini.crend -->

显式取得指向反向遍历的尾后位置的只读迭代器，也适用于可修改的组映射。

#### `riwo::toolkit::basic_ini::rend` <a name="ref-basic-ini-rend-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini.rend.overload-2 -->

在常量组映射上返回只读迭代器，指向反向遍历的尾后位置。

#### `riwo::toolkit::basic_ini::load_or` <a name="ref-basic-ini-load-or"></a>

<!-- signature:riwo.toolkit.basic-ini.load-or -->

将传入的非空路径存为文件名。文件存在时加载并合并条目，文件缺失时保持内存数据不变并返回成功。

#### `riwo::toolkit::basic_ini::load` <a name="ref-basic-ini-load-stored-path"></a>

<!-- signature:riwo.toolkit.basic-ini.load-stored-path -->

加载已关联的文件名并合并解析出的条目。文件缺失会通过完成令牌报告。

#### `riwo::toolkit::basic_ini::load_or` <a name="ref-basic-ini-load-or-stored-path"></a>

<!-- signature:riwo.toolkit.basic-ini.load-or-stored-path -->

已关联文件存在时加载数据，文件缺失时返回成功并保留现有条目。

#### `riwo::toolkit::basic_ini::sync` <a name="ref-basic-ini-sync-stored-path"></a>

<!-- signature:riwo.toolkit.basic-ini.sync-stored-path -->

将当前数据写入已关联路径。可通过完成结果检查文件错误。

#### `riwo::toolkit::basic_ini::set_sync_on_delete` <a name="ref-basic-ini-set-sync-on-delete"></a>

<!-- signature:riwo.toolkit.basic-ini.set-sync-on-delete -->

启用或禁用析构时尝试保存。省略参数时启用。

#### `riwo::toolkit::basic_ini::sync_period` <a name="ref-basic-ini-sync-period"></a>

<!-- signature:riwo.toolkit.basic-ini.sync-period -->

返回以毫秒计的定期保存间隔，零表示未配置定期保存。

#### `riwo::toolkit::basic_ini::sync_on_delete` <a name="ref-basic-ini-sync-on-delete"></a>

<!-- signature:riwo.toolkit.basic-ini.sync-on-delete -->

报告是否启用了析构时保存，初始为禁用。

#### `riwo::toolkit::basic_ini::cancel` <a name="ref-basic-ini-cancel"></a>

<!-- signature:riwo.toolkit.basic-ini.cancel -->

请求取消由当前对象跟踪的待处理文件操作。

#### `riwo::toolkit::basic_ini::find` <a name="ref-basic-ini-find-overload-1"></a>

<!-- signature:riwo.toolkit.basic-ini.find.overload-1 -->

按规范化后的组名查找，不插入条目。返回可修改迭代器，未找到时返回 `end()`。

#### `riwo::toolkit::basic_ini::find` <a name="ref-basic-ini-find-overload-2"></a>

<!-- signature:riwo.toolkit.basic-ini.find.overload-2 -->

在常量集合中按规范化后的组名查找，返回只读迭代器，未找到时返回 `end()`。

#### `riwo::toolkit::basic_ini::clear` <a name="ref-basic-ini-clear"></a>

<!-- signature:riwo.toolkit.basic-ini.clear -->

从内存中移除所有组和键。调用 `sync()` 将结果写入磁盘。

#### `riwo::toolkit::basic_ini::size` <a name="ref-basic-ini-size"></a>

<!-- signature:riwo.toolkit.basic-ini.size -->

返回 INI 组数，不是所有组中的键总数。

#### `riwo::toolkit::basic_ini::set_data` <a name="ref-basic-ini-set-data"></a>

<!-- signature:riwo.toolkit.basic-ini.set-data -->

合并传入的组和键映射，覆盖匹配值并保留未提供的键。

#### `riwo::toolkit::basic_ini::data` <a name="ref-basic-ini-data"></a>

<!-- signature:riwo.toolkit.basic-ini.data -->

返回整个组和键映射的自有副本。

#### `riwo::toolkit::basic_ini::file_name` <a name="ref-basic-ini-file-name"></a>

<!-- signature:riwo.toolkit.basic-ini.file-name -->

返回与后续文件操作关联的路径副本。

#### `riwo::toolkit::basic_ini::get_executor` <a name="ref-basic-ini-get-executor"></a>

<!-- signature:riwo.toolkit.basic-ini.get-executor -->

按值返回关联的执行器。

#### `riwo::toolkit::ini` <a name="ref-ini"></a>

<!-- signature:riwo.toolkit.ini -->

采用默认 INI 执行器及映射类型的 `char` 特化。

#### `riwo::toolkit::u8ini` <a name="ref-u8ini"></a>

<!-- signature:riwo.toolkit.u8ini -->

使用 UTF-8 码元表示 INI 文本的 `char8_t` 特化。

#### `riwo::toolkit::u16ini` <a name="ref-u16ini"></a>

<!-- signature:riwo.toolkit.u16ini -->

使用 16 位文本码元的 `char16_t` 特化。

#### `riwo::toolkit::u32ini` <a name="ref-u32ini"></a>

<!-- signature:riwo.toolkit.u32ini -->

使用 32 位文本码元的 `char32_t` 特化。

#### `riwo::toolkit::wini` <a name="ref-wini"></a>

<!-- signature:riwo.toolkit.wini -->

使用平台宽字符类型的 `wchar_t` 特化。

## 相关页面 <a name="related"></a>

- [Toolkit INI 示例](ini-example.md) 展示读取、修改和保存值。
- [解析带类型的配置](configuration-api.md) 将 INI 值用作应用配置的一种来源。
- [Toolkit 模块](../modules/toolkit-index.md) 列出 Toolkit 模块 API。
