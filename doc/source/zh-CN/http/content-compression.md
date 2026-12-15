内容编码辅助函数可协商编码方式，并用 gzip 转换消息体字节。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/compression.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

将相应字段值交给 content_coding_quality() 后，在选用 gzip 前确认构建支持。流式编解码器可接收多段输入，每次返回新产生的字节。最后一段之后结束流，新消息之前重置编解码器。

## 公开 API <a name="declarations"></a>

### `riwo::http::default_max_decoded_body_size_v` <a name="default-max-decoded-body-size-v"></a>

<!-- signature:riwo.http.protocol.content-compression.default-max-decoded-body-size-v -->

解压输出的默认上限，64 MiB。

### `riwo::http::content_coding_quality` <a name="content-coding-quality"></a>

<!-- signature:riwo.http.protocol.content-compression.content-coding-quality -->

返回类似 Accept-Encoding 的字段值内所指定编码的权重。显式匹配优先于通配项；未匹配或匹配项无效时为零。

### `riwo::http::is_precompressed_mime_type` <a name="is-precompressed-mime-type"></a>

<!-- signature:riwo.http.protocol.content-compression.is-precompressed-mime-type -->

判断库是否将该媒体类型视为已压缩格式。

### `riwo::http::is_compressible_mime_type` <a name="is-compressible-mime-type"></a>

<!-- signature:riwo.http.protocol.content-compression.is-compressible-mime-type -->

判断库是否认为该媒体类型适合压缩。

### `riwo::http::gzip_encoder` <a name="gzip-encoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder -->

对一条 gzip 流进行编码的仅可移动状态。

### `riwo::http::gzip_encoder::gzip_encoder` <a name="gzip-encoder-gzip-encoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-gzip-encoder -->

设置 zlib 压缩级别，-1 选择 zlib 默认级别。

### `riwo::http::gzip_encoder::~gzip_encoder` <a name="gzip-encoder-destroy-gzip-encoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-destroy-gzip-encoder -->

释放编码器。销毁前用带 finish 的 append 生成压缩流尾部。

### `riwo::http::gzip_encoder::gzip_encoder` <a name="gzip-encoder-gzip-encoder-2"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-gzip-encoder-2 -->

转移编码器状态，源对象获得新的默认状态。

### `riwo::http::gzip_encoder::operator =` <a name="gzip-encoder-assign"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-assign -->

从传入编码器转移状态，以替换当前状态。

### `riwo::http::gzip_encoder::append` <a name="gzip-encoder-append"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-append -->

输入字节并返回本次调用产生的压缩字节。finish 为 true 时完成压缩流。

### `riwo::http::gzip_encoder::reset` <a name="gzip-encoder-reset"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-reset -->

用已配置的压缩级别开始一条新 gzip 流。

### `riwo::http::gzip_encoder::finished` <a name="gzip-encoder-finished"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-finished -->

当前编码流是否已结束。

### `riwo::http::gzip_decoder` <a name="gzip-decoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder -->

带累计输出上限的 gzip 解码状态，仅可移动。

### `riwo::http::gzip_decoder::gzip_decoder` <a name="gzip-decoder-gzip-decoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-gzip-decoder -->

创建具有指定解压字节上限的解码器。

### `riwo::http::gzip_decoder::~gzip_decoder` <a name="gzip-decoder-destroy-gzip-decoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-destroy-gzip-decoder -->

释放解码器和剩余编解码状态。

### `riwo::http::gzip_decoder::gzip_decoder` <a name="gzip-decoder-gzip-decoder-2"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-gzip-decoder-2 -->

转移解码器状态，源对象被设为新的默认解码器。

### `riwo::http::gzip_decoder::operator =` <a name="gzip-decoder-assign"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-assign -->

用传入解码器移动后的状态替换当前解码器。

### `riwo::http::gzip_decoder::append` <a name="gzip-decoder-append"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-append -->

读入一段压缩数据并返回新增解压字节。finish 为 true 时，未完整的压缩输入被视为错误。

### `riwo::http::gzip_decoder::reset` <a name="gzip-decoder-reset"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-reset -->

重置解码器及输出计数，以开始新的压缩流。

### `riwo::http::gzip_decoder::finished` <a name="gzip-decoder-finished"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-finished -->

解码器是否已读到当前流末尾。

### `riwo::http::gzip_decoder::output_size` <a name="gzip-decoder-output-size"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-output-size -->

当前流累计输出的解压字节数。

### `riwo::http::gzip_compress` <a name="gzip-compress"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-compress -->

用所给数据和压缩级别编码一条完整 gzip 流。

### `riwo::http::gzip_decompress` <a name="gzip-decompress"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decompress -->

在所给解压大小上限内解压完整 gzip 输入。

## 错误 <a name="errors"></a>

gzip API 返回 sys_expected。禁用 zlib 时返回不支持操作错误。无效 gzip 数据、结束时输入尚不完整或解压输出超过配置上限，均会导致解压失败。

## 参见 <a name="related"></a>

[HTTP 协议版本、功能开关与错误](protocol-api.md)
