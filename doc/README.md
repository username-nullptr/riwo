# Riwo documentation / Riwo 文档

| English | 简体中文 |
| --- | --- |
| [Introduction](source/en/getting-started/introduction.md) · [Build and install](source/en/getting-started/build-install.md) | [Riwo 简介](source/zh-CN/getting-started/introduction.md) · [构建与安装](source/zh-CN/getting-started/build-install.md) |
| [Run your first Core application](source/en/getting-started/first-core-application.md) | [运行第一个 Core 应用](source/zh-CN/getting-started/first-core-application.md) |
| [Choose modules](source/en/cmake/options-reference.md) · [Use an installed package](source/en/getting-started/package-discovery.md) | [选择模块](source/zh-CN/cmake/options-reference.md) · [使用已安装的包](source/zh-CN/getting-started/package-discovery.md) |
| [Example catalog](source/en/examples/catalog.md) · [API index](source/en/reference/api-index.md) | [示例目录](source/zh-CN/examples/catalog.md) · [API 索引](source/zh-CN/reference/api-index.md) |

Follow links between Markdown pages, API sections and example files directly in the repository. Build the HTML manual for inline code snippets, declarations and offline search by overload.

在 Gitee 上可直接点击文档链接，查看相关章节、API 说明和示例源码。按下方命令构建后，打开 `build/doc-manual/output/doc/site/zh-CN/index.html`，还可在正文中查看代码片段、函数声明，或离线按签名查找重载。

## Build and install the HTML manual

Run the commands from the repository root with CMake 3.23 or newer and a C++20 toolchain. Use a fresh build directory the first time.

在仓库根目录运行以下命令。需要 CMake 3.23 或更高版本和支持 C++20 的编译器。首次配置时请选择新的构建目录。

```sh
cmake -S . -B build/doc-manual -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_DOCS=ON -DBUILD_TESTING=ON
cmake --build build/doc-manual --config Release --target riwo.docs.generate
```

Open `build/doc-manual/output/doc/site/index.html` in a browser. Use the language menu or open `en/index.html` or `zh-CN/index.html` inside the site. Keep the entire `site/` directory together when copying the manual.

To install just the HTML manual, run the following command. The default entry point is `install/share/doc/Riwo/index.html`. Set `CMAKE_INSTALL_DOCDIR` at configure time to change the destination.

```sh
cmake --install build/doc-manual --config Release --prefix install --component Documentation
```

The native [riwo.docs](tools/native/main.cpp) generator links to `riwo.core` and uses the project's C++20 toolchain. It builds both manuals from the same Markdown, JSON manifests and example sources. The [site assets](source/assets/) ship with the HTML so search and navigation work offline.

With `RIWO_BUILD_DOCS=ON`, the default Riwo build also generates the site and a full install includes it. For a preview of published translations only, configure with `-DRIWO_DOCS_PUBLISHED_ONLY=ON`.

For cross-compilation, first build the `riwo.docs` target in a native build with documentation enabled. Set `RIWO_DOCS_HOST_TOOL` in the cross build to the absolute path of that executable in `output/bin/` or `output/bin/Release/` for a multi-config generator.

## Build the Markdown manual

Use the same build directory. The Markdown manual includes all translations and links back to example files in the checkout.

```sh
cmake --build build/doc-manual --config Release --target riwo.docs.browse.refresh
```

Open `en/README.md` or `zh-CN/README.md` under `build/doc-manual/output/doc/browse/`.

Run the `riwo.docs.browse.check` target to detect missing, stale or extra pages before refreshing.

## Edit a page

1. Find the page ID in [page-map.json](source/shared/page-map.json). Edit the paired UTF-8 files in [source/en/](source/en/) and [source/zh-CN/](source/zh-CN/). The map supplies each page's title, navigation label, URL slug, version and translation status.
2. Keep published slugs and heading anchors stable. Translate the heading text and keep the same anchors in the same order, as in `## Overview <a name="overview"></a>` and `## 概览 <a name="overview"></a>`. Use the [glossary](source/shared/glossary.json) for terminology and [ui.json](source/assets/ui.json) for interface text.
3. For a new page, register both translations in the map. Follow the required fields and sections for its type in [content-schema.json](source/shared/content-schema.json). A tutorial needs a way to verify the result and recover from common errors. For a runnable example, register its target, source and dependencies in [examples.json](source/shared/examples.json).
4. [Check both manuals](#check-both-manuals) and follow the changed links in each language.

Write ordinary relative Markdown links from the current file. The generator uses the source paths in the page map and the anchors in the API manifest to find the final destinations. For example, from either language's `getting-started/first-core-application.md` you can use these links.

| In the source page | Generated content |
| --- | --- |
| `[Build guide](build-install.md)` | Link to the guide in the reader's language |
| `[Overview](introduction.md#overview)` | Link to a section |
| `[exec(context)](../core/execution-scheduling-api.md#exec-context)` | Link to the selected overload on its reference page |
| `[Source](../../../../examples/core/execution.cpp)` | Link to the source file |

Use the same identifiers in both translations. Put `<!-- signature:riwo.core.exec -->` under the matching API heading to insert the declaration in the built manuals.

The [Core execution example](source/en/core/execution.md) places a link to [execution.cpp](../examples/core/execution.cpp) between `<!-- snippet:core.execution.main -->` and `<!-- /snippet -->`. The generator replaces the link with the code between the matching `docs:begin` and `docs:end` markers. Similarly, keep the topic links in the [Core API index](source/en/reference/api-index-core.md) between `<!-- api-index:Core -->` and `<!-- /api-index -->` so the manuals can replace them with the full symbol list.

## Review API changes

The HTML build runs `riwo.docs.api.check` against the SDK headers and CMake exports. After a header or install rule changes, refresh the declaration snapshots for review.

```sh
cmake --build build/doc-manual --config Release --target riwo.docs.api.refresh
```

1. Compare `api-headers.json` and `api-candidates/` under `build/doc-manual/output/doc/api/` with the previous build. Assign new public headers to a review group in [api-review.json](source/shared/api-review.json).
2. Check the implementation, tests and examples for return values, errors, ownership, threading and cancellation. Update [api-manifest.json](source/shared/api-manifest.json), the page map and both translations. Give each indexed member or overload its own anchor and matching signature marker, as in [riwo::exec()](source/en/core/exec.md).
3. Update the relevant [review batch](source/shared/api-dispositions/) and its `candidate_count` across all `reviewed_headers`. Indexed declarations and recognized compatibility aliases already count. For other candidates, preserve the signature and conditions. Record `documented-under` with a `parent_entity_id` or `excluded`, and explain the decision. Register new batches in `api-review.json`.
4. Run `riwo.docs.api.check` to catch missing, conflicting or stale decisions. The `riwo.docs.api.coverage` target writes a [coverage report](API_COVERAGE.md) to `build/doc-manual/output/doc/api/API_COVERAGE.md`. It counts declarations and reference pages by component.

The generator groups overloads on one reference page and members under their owning type. For a topic covering several symbols, set `primary` in the page map to keep the main entity at the topic URL. Link to each symbol's source page and include its anchor to select the right declaration.

## Check both manuals

```sh
cmake --build build/doc-manual --config Release --target riwo.docs.check
ctest --test-dir build/doc-manual -C Release -L docs --output-on-failure --no-tests=error
```

The build checks links and anchors in the original Markdown, including links inside snippet and API index blocks. It regenerates both manuals and the coverage report, then checks snippets, links, anchors and the search index. The [documentation tests](../test/doc/) cover the content contract, HTML, Markdown, API inventory and versioned publication. If CMake finds Python 3.8 or newer in a native build, the site test also follows local links over HTTP under a nested path prefix.

To compare published URLs, anchors and translation states, configure with `-DRIWO_DOCS_PREVIOUS_SOURCE=<previous-checkout>/doc/source`. Include the previous Markdown files and shared manifests. When English changes, update the published Chinese translation or mark it `outdated` for review.

The [CI runner](tools/ci/check.cmake) also verifies installation. Use `site` for documentation checks, `examples` to build the example catalog and verify the installed SDK with all modules and OpenSSL enabled, or omit `STAGE` to run both. Pass the previous source tree as `-DPREVIOUS_SOURCE=...`.

```sh
cmake -DBUILD_ROOT=build/doc-ci -DSTAGE=site -P doc/tools/ci/check.cmake
```

## Generate a publication

```sh
cmake --build build/doc-manual --config Release --target riwo.docs.package
```

Open `build/doc-manual/output/doc/publication/versions/index.html`. The package contains published translations only. Each `versions/<version>/` snapshot uses the version in [page-map.json](source/shared/page-map.json). The root and `latest/` serve the highest numeric version. `publication.json` records the deployment prefix, translation counts and checksums.

- **Host the site.** Serve the entire `publication/` tree at `/riwo/docs/` and return its `404.html` with HTTP status 404 for missing paths. Configure `RIWO_DOCS_BASE_URL` to match a different prefix, such as `/`.
- **Add a release.** Keep the complete previous tree and configure with `-DRIWO_DOCS_PREVIOUS_PUBLICATION=<absolute-path-to-publication>`. The packager verifies earlier snapshots and rejects changed content for an existing version. Update the version in the map and its pages for revised content.
- **Verify a tag in CI.** Use `-DSTAGE=package` with `-DRELEASE_TAG=docs-<version>` and `-DRELEASE_TAGS_FILE=<file>`. List all `docs-*` tags in the file, one per line, including the current tag. Pass `-DPREVIOUS_PUBLICATION=<directory>` for subsequent releases. The CI output is under `<BUILD_ROOT>/docs/output/doc/publication/`.
