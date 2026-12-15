从这里了解怎样构造请求、何时读取响应体，并进入各类型和操作的详细参考。

## 概览 <a name="overview"></a>

客户端提交请求并返回响应对象。需要设置方法、请求头、请求体或单次请求选项时，先构造请求对象。简单的 GET 可以交给客户端构造。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/client.h>` 并链接已安装的 HTTP 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 类型与操作 <a name="declarations"></a>

### 客户端 <a name="client"></a>

[`riwo::http::basic_client`](basic-client.md#client) 介绍构造方式、执行器、完成令牌，以及何时一次读完整个响应、何时分段读取。

### 请求 <a name="request"></a>

[`riwo::http::request`](request.md#request) 介绍如何设置请求头、选择请求体的存储方式，以及怎样为单次请求覆盖客户端默认设置。

### 发送并分段读取 <a name="client-send"></a>

需要先检查响应头部或分段处理响应体时，使用 [`riwo::http::basic_client::send`](basic-client.md#client-send)。

### 把响应体读入内存 <a name="client-fetch"></a>

需要在操作完成后一次性访问整个响应体时，使用 [`riwo::http::basic_client::fetch`](basic-client.md#client-fetch)。客户端会应用配置的缓冲上限。

### 响应 <a name="reply"></a>

[`riwo::http::basic_reply`](basic-reply.md#reply) 介绍状态和响应头、缓冲区访问、增量读取、写入文件和取消。

### 默认客户端类型 <a name="client-alias"></a>

[`riwo::http::client`](basic-client.md#client-alias) 使用默认执行器特化。

### 默认响应类型 <a name="reply-alias"></a>

[`riwo::http::reply`](basic-reply.md#reply-alias) 是对应的默认响应类型。

## 使用流程 <a name="behavior"></a>

跟随第一个 HTTP 客户端教程完成一次 GET。上传时，提交请求前请先选择如何持有或借用请求体。下载较大的响应时，可以分段读取，也可以流式写入文件。

## 错误与 HTTP 状态 <a name="errors"></a>

先检查操作的完成结果，再检查返回的 HTTP 状态码。成功收到的响应也可能携带 `404`。单独读取响应体时，还要检查读取操作的完成结果。

## 相关页面 <a name="related"></a>

- [构建第一个 HTTP 客户端](first-client.md)
- [HTTP 缓冲与流式客户端示例](client-example.md)
- [同步 HTTP 客户端示例](client-sync-example.md)
- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 传输层、会话与交换对象](transport-session-api.md)
