# Riwo API 覆盖报告

从仓库根目录按[文档构建指南](README.md#build-and-install-the-html-manual)配置项目后，运行以下命令生成当前版本的覆盖报告。

```sh
cmake --build build/doc-manual --config Release --target riwo.docs.api.coverage
```

打开 `build/doc-manual/output/doc/api/API_COVERAGE.md` 查看各组件的声明归类、待审数量和参考页数。`riwo.docs.check` 也会生成这份报告。需要定位某条声明时，运行 `riwo.docs.api.refresh`，在同一目录的 `api-candidates/<组件>.json` 中按头文件、作用域、名称、签名和条件分支查找。

## 如何读表

每行统计一个组件。第一列数字只计算含候选声明的头文件。每条候选只计入以下一项，五项之和等于 `Candidates`。

| 报告列 | 归类依据 |
| --- | --- |
| Indexed | 候选的 `entity_id` 对应 [API 清单](source/shared/api-manifest.json)中的独立锚点。已编入索引的兼容别名也计入这一列。 |
| Documented under another entry | [审阅记录](source/shared/api-dispositions/)通过 `documented-under`、`parent_entity_id` 和理由指向已有说明。例如 [HTTP 状态码](source/zh-CN/http/status.md)的命名值随枚举列出。 |
| Alias only | [审阅策略](source/shared/api-review.json)登记了兼容别名，索引中没有独立条目。 |
| Excluded | 审阅记录用 `excluded` 标记实现细节等排除项，并说明理由。 |
| Pending | 头文件尚未纳入审阅批次，其中所有候选均计入待审。 |

`API pages` 按生成后的参考页计数。成员归入所属类型，同名重载共用一页，中英文合计一次。表后的每种语言总页数还包括[页面映射](source/shared/page-map.json)中的教程、示例和概念文章。

## 维护与验证

新增或修改 SDK 头文件后，按[API 审阅步骤](README.md#review-api-changes)核对实现、索引和双语说明。对已纳入批次的头文件，缺失、冲突或过期的审阅记录会导致生成失败。`riwo.docs.api.check` 还要求所有含声明的头文件完成审阅，HTML 构建会自动运行这项检查。

按[手册检查步骤](README.md#check-both-manuals)验证签名、链接、搜索索引和译文。扫描器直接读取头文件和配置模板并保留条件分支。宏展开、模板实例化和第三方基类的继承成员需要单独核对。平台或依赖相关的接口还需在对应配置下编译、链接和运行。

## 已知限制

[sha256.h](../riwo/crypto/sha256.h) 声明了单字节、字符、指针加长度三种 `sha256::append` 重载以及四个 `operator+=` 重载。当前 [sha256.cpp](../riwo/crypto/sha256.cpp) 只提供字节范围和字符串视图两种 `append` 定义。调用其余七个接口有链接失败风险。[哈希参考](source/zh-CN/crypto/hash-api.md)保留声明并注明可用的重载。

[INI 键路径](source/zh-CN/toolkit/ini-api.md)也需要留意。[公开声明](../riwo/toolkit/ini.h)中的路径重载带有 `noexcept`，而[内部解析器](../riwo/toolkit/detail/ini.h)在路径拆分失败时会抛出异常。请在调用前校验路径，或直接传入 `group_key`。
