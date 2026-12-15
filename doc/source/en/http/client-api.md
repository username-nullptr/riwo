Use the HTTP client reference to choose how to build a request, when to read the response body, and where to find the details for each operation.

## Overview {#overview}

A client submits a request and returns a reply. Construct a request when you need to set a method, headers, a body, or request-specific options. For a simple GET, the client can construct the request for you.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/client.h>` and link the installed HTTP component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Types and operations {#declarations}

### Client {#client}

{{api:riwo.http.client}} covers construction, executors, completion tokens, and the choice between reading a complete response and reading it incrementally.

### Request {#request}

{{api:riwo.http.request}} explains how to set headers, choose the body storage, and override client defaults for one request.

### Send and read incrementally {#client-send}

Choose {{api:riwo.http.client.send}} when you want to inspect the response head first or process the body in chunks.

### Fetch into memory {#client-fetch}

Choose {{api:riwo.http.client.fetch}} when you want the entire response body available in memory after completion. The client enforces its configured buffering limit.

### Reply {#reply}

{{api:riwo.http.reply}} covers status and headers, access to buffered bytes, incremental reads, file output, and cancellation.

### Default client type {#client-alias}

{{api:riwo.http.client.alias}} selects the default executor specialization.

### Default reply type {#reply-alias}

{{api:riwo.http.reply.alias}} is the corresponding default reply specialization.

## Workflow {#behavior}

Start with the first-client tutorial for a complete GET. For uploads, choose how the request owns or borrows its body before passing it to the client. For large downloads, read the reply incrementally or stream it to a file.

## Errors and HTTP status {#errors}

Check the completion result first, then check the returned HTTP status code. A response with status `404` can be received successfully. If you read the response body separately, also check the read operation's completion result.

## Related pages {#related}

- {{page:http.first-client}}
- {{page:http.example.client}}
- {{page:http.example.client-sync}}
- {{page:api.http.body}}
- {{page:api.http.transport}}
