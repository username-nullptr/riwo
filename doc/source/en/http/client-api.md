Use the HTTP client reference to choose how to build a request, when to read the response body, and where to find the details for each operation.

## Overview <a name="overview"></a>

A client submits a request and returns a reply. Construct a request when you need to set a method, headers, a body, or request-specific options. For a simple GET, the client can construct the request for you.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/client.h>` and link the installed HTTP component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Types and operations <a name="declarations"></a>

### Client <a name="client"></a>

[`riwo::http::basic_client`](basic-client.md#client) covers construction, executors, completion tokens, and the choice between reading a complete response and reading it incrementally.

### Request <a name="request"></a>

[`riwo::http::request`](request.md#request) explains how to set headers, choose the body storage, and override client defaults for one request.

### Send and read incrementally <a name="client-send"></a>

Choose [`riwo::http::basic_client::send`](basic-client.md#client-send) when you want to inspect the response head first or process the body in chunks.

### Fetch into memory <a name="client-fetch"></a>

Choose [`riwo::http::basic_client::fetch`](basic-client.md#client-fetch) when you want the entire response body available in memory after completion. The client enforces its configured buffering limit.

### Reply <a name="reply"></a>

[`riwo::http::basic_reply`](basic-reply.md#reply) covers status and headers, access to buffered bytes, incremental reads, file output, and cancellation.

### Default client type <a name="client-alias"></a>

[`riwo::http::client`](basic-client.md#client-alias) selects the default executor specialization.

### Default reply type <a name="reply-alias"></a>

[`riwo::http::reply`](basic-reply.md#reply-alias) is the corresponding default reply specialization.

## Workflow <a name="behavior"></a>

Start with the first-client tutorial for a complete GET. For uploads, choose how the request owns or borrows its body before passing it to the client. For large downloads, read the reply incrementally or stream it to a file.

## Errors and HTTP status <a name="errors"></a>

Check the completion result first, then check the returned HTTP status code. A response with status `404` can be received successfully. If you read the response body separately, also check the read operation's completion result.

## Related pages <a name="related"></a>

- [Build your first HTTP client](first-client.md)
- [HTTP buffered and streaming client example](client-example.md)
- [Synchronous HTTP client example](client-sync-example.md)
- [HTTP body readers, writers, sources and sinks](body-api.md)
- [HTTP transports, sessions and exchanges](transport-session-api.md)
