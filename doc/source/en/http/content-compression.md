Content-coding helpers negotiate an encoding and transform body bytes with gzip.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/compression.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Use content_coding_quality() with the appropriate header value, then check build support before selecting gzip. Stream codecs accept multiple fragments and return newly produced bytes on each call. Finish once after the final fragment and reset the codec before starting a new message.

## Public API {#declarations}

### `riwo::http::default_max_decoded_body_size_v` {#default-max-decoded-body-size-v}

{{signature:riwo.http.protocol.content-compression.default-max-decoded-body-size-v}}

Default cap on decoded output, 64 MiB.

### `riwo::http::content_coding_quality` {#content-coding-quality}

{{signature:riwo.http.protocol.content-compression.content-coding-quality}}

Returns a coding's quality in an Accept-Encoding-like value. A matching explicit entry takes precedence over a wildcard; absent or malformed matches resolve to zero.

### `riwo::http::is_precompressed_mime_type` {#is-precompressed-mime-type}

{{signature:riwo.http.protocol.content-compression.is-precompressed-mime-type}}

Tests whether the media type is considered already compressed by the library.

### `riwo::http::is_compressible_mime_type` {#is-compressible-mime-type}

{{signature:riwo.http.protocol.content-compression.is-compressible-mime-type}}

Tests whether the library considers the media type suitable for compression.

### `riwo::http::gzip_encoder` {#gzip-encoder}

{{signature:riwo.http.protocol.content-compression.gzip-encoder}}

Move-only state for encoding one gzip stream.

### `riwo::http::gzip_encoder::gzip_encoder` {#gzip-encoder-gzip-encoder}

{{signature:riwo.http.protocol.content-compression.gzip-encoder-gzip-encoder}}

Configures the zlib compression level; -1 selects the zlib default.

### `riwo::http::gzip_encoder::~gzip_encoder` {#gzip-encoder-destroy-gzip-encoder}

{{signature:riwo.http.protocol.content-compression.gzip-encoder-destroy-gzip-encoder}}

Releases the encoder. Call append with finish to produce the encoded footer before destroying it.

### `riwo::http::gzip_encoder::gzip_encoder` {#gzip-encoder-gzip-encoder-2}

{{signature:riwo.http.protocol.content-compression.gzip-encoder-gzip-encoder-2}}

Transfers the encoder state; the source receives a fresh default state.

### `riwo::http::gzip_encoder::operator =` {#gzip-encoder-assign}

{{signature:riwo.http.protocol.content-compression.gzip-encoder-assign}}

Replaces the encoder state by moving from the supplied encoder.

### `riwo::http::gzip_encoder::append` {#gzip-encoder-append}

{{signature:riwo.http.protocol.content-compression.gzip-encoder-append}}

Feeds input bytes and returns the compressed bytes produced by this call. With finish=true it completes the encoded stream.

### `riwo::http::gzip_encoder::reset` {#gzip-encoder-reset}

{{signature:riwo.http.protocol.content-compression.gzip-encoder-reset}}

Starts a fresh gzip stream with the configured compression level.

### `riwo::http::gzip_encoder::finished` {#gzip-encoder-finished}

{{signature:riwo.http.protocol.content-compression.gzip-encoder-finished}}

Whether the current encoding stream has completed.

### `riwo::http::gzip_decoder` {#gzip-decoder}

{{signature:riwo.http.protocol.content-compression.gzip-decoder}}

Move-only state for gzip decoding with a cumulative output limit.

### `riwo::http::gzip_decoder::gzip_decoder` {#gzip-decoder-gzip-decoder}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-gzip-decoder}}

Creates a decoder with an explicit cap on decoded bytes.

### `riwo::http::gzip_decoder::~gzip_decoder` {#gzip-decoder-destroy-gzip-decoder}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-destroy-gzip-decoder}}

Releases the decoder and any pending codec state.

### `riwo::http::gzip_decoder::gzip_decoder` {#gzip-decoder-gzip-decoder-2}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-gzip-decoder-2}}

Transfers decoder state and sets the source to a fresh default decoder.

### `riwo::http::gzip_decoder::operator =` {#gzip-decoder-assign}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-assign}}

Replaces this decoder with the moved state of the supplied decoder.

### `riwo::http::gzip_decoder::append` {#gzip-decoder-append}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-append}}

Consumes a compressed fragment and returns new decoded bytes. With finish=true incomplete compressed input is an error.

### `riwo::http::gzip_decoder::reset` {#gzip-decoder-reset}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-reset}}

Resets the decoder and its output count for a new compressed stream.

### `riwo::http::gzip_decoder::finished` {#gzip-decoder-finished}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-finished}}

Whether the decoder reached the end of the current stream.

### `riwo::http::gzip_decoder::output_size` {#gzip-decoder-output-size}

{{signature:riwo.http.protocol.content-compression.gzip-decoder-output-size}}

Number of decoded output bytes accumulated in the current stream.

### `riwo::http::gzip_compress` {#gzip-compress}

{{signature:riwo.http.protocol.content-compression.gzip-compress}}

Encodes a single complete gzip stream from the supplied data and level.

### `riwo::http::gzip_decompress` {#gzip-decompress}

{{signature:riwo.http.protocol.content-compression.gzip-decompress}}

Decodes complete gzip input within the supplied decoded-size cap.

## Errors {#errors}

The gzip API returns sys_expected with an unsupported-operation error if zlib support is disabled. Decode failures include invalid gzip data, incomplete input when finishing and decoded output beyond the configured limit.

## See also {#related}

{{page:api.http.protocol}}
