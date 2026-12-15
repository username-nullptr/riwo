从这里了解怎样构造请求、何时读取响应体，并进入各类型和操作的详细参考。

## 概览 {#overview}

客户端提交请求并返回响应对象。需要设置方法、请求头、请求体或单次请求选项时，先构造请求对象。简单的 GET 可以交给客户端构造。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/http/client.h>` 并链接已安装的 HTTP 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 类型与操作 {#declarations}

### 客户端 {#client}

{{api:riwo.http.client}} 介绍构造方式、执行器、完成令牌，以及何时一次读完整个响应、何时分段读取。

### 请求 {#request}

{{api:riwo.http.request}} 介绍如何设置请求头、选择请求体的存储方式，以及怎样为单次请求覆盖客户端默认设置。

### 发送并分段读取 {#client-send}

需要先检查响应头部或分段处理响应体时，使用 {{api:riwo.http.client.send}}。

### 把响应体读入内存 {#client-fetch}

需要在操作完成后一次性访问整个响应体时，使用 {{api:riwo.http.client.fetch}}。客户端会应用配置的缓冲上限。

### 响应 {#reply}

{{api:riwo.http.reply}} 介绍状态和响应头、缓冲区访问、增量读取、写入文件和取消。

### 默认客户端类型 {#client-alias}

{{api:riwo.http.client.alias}} 使用默认执行器特化。

### 默认响应类型 {#reply-alias}

{{api:riwo.http.reply.alias}} 是对应的默认响应类型。

## 使用流程 {#behavior}

跟随第一个 HTTP 客户端教程完成一次 GET。上传时，提交请求前请先选择如何持有或借用请求体。下载较大的响应时，可以分段读取，也可以流式写入文件。

## 错误与 HTTP 状态 {#errors}

先检查操作的完成结果，再检查返回的 HTTP 状态码。成功收到的响应也可能携带 `404`。单独读取响应体时，还要检查读取操作的完成结果。

## 相关页面 {#related}

- {{page:http.first-client}}
- {{page:http.example.client}}
- {{page:http.example.client-sync}}
- {{page:api.http.body}}
- {{page:api.http.transport}}
