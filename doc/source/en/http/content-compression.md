Content-coding helpers negotiate an encoding and transform body bytes with gzip.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/compression.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Use content_coding_quality() with the appropriate header value, then check build support before selecting gzip. Stream codecs accept multiple fragments and return newly produced bytes on each call. Finish once after the final fragment and reset the codec before starting a new message.

## Public API <a name="declarations"></a>

### `riwo::http::default_max_decoded_body_size_v` <a name="default-max-decoded-body-size-v"></a>

<!-- signature:riwo.http.protocol.content-compression.default-max-decoded-body-size-v -->

Default cap on decoded output, 64 MiB.

### `riwo::http::content_coding_quality` <a name="content-coding-quality"></a>

<!-- signature:riwo.http.protocol.content-compression.content-coding-quality -->

Returns a coding's quality in an Accept-Encoding-like value. A matching explicit entry takes precedence over a wildcard; absent or malformed matches resolve to zero.

### `riwo::http::is_precompressed_mime_type` <a name="is-precompressed-mime-type"></a>

<!-- signature:riwo.http.protocol.content-compression.is-precompressed-mime-type -->

Tests whether the media type is considered already compressed by the library.

### `riwo::http::is_compressible_mime_type` <a name="is-compressible-mime-type"></a>

<!-- signature:riwo.http.protocol.content-compression.is-compressible-mime-type -->

Tests whether the library considers the media type suitable for compression.

### `riwo::http::gzip_encoder` <a name="gzip-encoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder -->

Move-only state for encoding one gzip stream.

### `riwo::http::gzip_encoder::gzip_encoder` <a name="gzip-encoder-gzip-encoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-gzip-encoder -->

Configures the zlib compression level; -1 selects the zlib default.

### `riwo::http::gzip_encoder::~gzip_encoder` <a name="gzip-encoder-destroy-gzip-encoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-destroy-gzip-encoder -->

Releases the encoder. Call append with finish to produce the encoded footer before destroying it.

### `riwo::http::gzip_encoder::gzip_encoder` <a name="gzip-encoder-gzip-encoder-2"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-gzip-encoder-2 -->

Transfers the encoder state; the source receives a fresh default state.

### `riwo::http::gzip_encoder::operator =` <a name="gzip-encoder-assign"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-assign -->

Replaces the encoder state by moving from the supplied encoder.

### `riwo::http::gzip_encoder::append` <a name="gzip-encoder-append"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-append -->

Feeds input bytes and returns the compressed bytes produced by this call. With finish=true it completes the encoded stream.

### `riwo::http::gzip_encoder::reset` <a name="gzip-encoder-reset"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-reset -->

Starts a fresh gzip stream with the configured compression level.

### `riwo::http::gzip_encoder::finished` <a name="gzip-encoder-finished"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-encoder-finished -->

Whether the current encoding stream has completed.

### `riwo::http::gzip_decoder` <a name="gzip-decoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder -->

Move-only state for gzip decoding with a cumulative output limit.

### `riwo::http::gzip_decoder::gzip_decoder` <a name="gzip-decoder-gzip-decoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-gzip-decoder -->

Creates a decoder with an explicit cap on decoded bytes.

### `riwo::http::gzip_decoder::~gzip_decoder` <a name="gzip-decoder-destroy-gzip-decoder"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-destroy-gzip-decoder -->

Releases the decoder and any pending codec state.

### `riwo::http::gzip_decoder::gzip_decoder` <a name="gzip-decoder-gzip-decoder-2"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-gzip-decoder-2 -->

Transfers decoder state and sets the source to a fresh default decoder.

### `riwo::http::gzip_decoder::operator =` <a name="gzip-decoder-assign"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-assign -->

Replaces this decoder with the moved state of the supplied decoder.

### `riwo::http::gzip_decoder::append` <a name="gzip-decoder-append"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-append -->

Consumes a compressed fragment and returns new decoded bytes. With finish=true incomplete compressed input is an error.

### `riwo::http::gzip_decoder::reset` <a name="gzip-decoder-reset"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-reset -->

Resets the decoder and its output count for a new compressed stream.

### `riwo::http::gzip_decoder::finished` <a name="gzip-decoder-finished"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-finished -->

Whether the decoder reached the end of the current stream.

### `riwo::http::gzip_decoder::output_size` <a name="gzip-decoder-output-size"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decoder-output-size -->

Number of decoded output bytes accumulated in the current stream.

### `riwo::http::gzip_compress` <a name="gzip-compress"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-compress -->

Encodes a single complete gzip stream from the supplied data and level.

### `riwo::http::gzip_decompress` <a name="gzip-decompress"></a>

<!-- signature:riwo.http.protocol.content-compression.gzip-decompress -->

Decodes complete gzip input within the supplied decoded-size cap.

## Errors <a name="errors"></a>

The gzip API returns sys_expected with an unsupported-operation error if zlib support is disabled. Decode failures include invalid gzip data, incomplete input when finishing and decoded output beyond the configured limit.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
