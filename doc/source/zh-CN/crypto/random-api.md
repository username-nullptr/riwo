将平台随机源生成的字节写入现有可变缓冲区。应检查返回的 `sys_expected`，区分成功和操作系统错误。

## 头文件与 CMake {#header-and-cmake}

包含 `<riwo/crypto/secure_random.h>` 并链接 Crypto。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS crypto)
target_link_libraries(app PRIVATE Riwo::crypto)
```

## 声明 {#declarations}

### `secure_random_bytes(output)` {#secure-random-bytes}

{{signature:riwo.crypto.secure-random-bytes}}

将随机字节写入调用方拥有的可变缓冲区。此操作同步完成，不会保留缓冲区。

## 行为 {#behavior}

先分配存储并创建 `riwo::mutable_buffer`，然后检查结果再使用生成的字节：

```cpp
std::array<std::byte, 32> bytes {};
auto result = riwo::crypto::secure_random_bytes(riwo::buffer(bytes));
if( result )
{
	// 生成成功后再使用 bytes。
}
```

空输出缓冲区会直接成功，不请求随机字节。非空缓冲区必须指向可写存储。

## 错误与生命周期 {#errors}

函数标记为 `noexcept`，通过 `sys_expected<>` 报告失败。非空缓冲区的数据指针为空时报告 `std::errc::invalid_argument`。平台随机源失败时返回相应系统错误。缓冲区及其存储仍由调用方拥有。

## 相关文档 {#related}

- {{page:api.crypto.uuid}}
- {{page:api.crypto.hash}}
- {{page:module.crypto}}
