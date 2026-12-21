# 许可适用范围

## 自研部分

Copyright (c) 2026 kkoi123，其他原有署名保留。

本版本由 kkoi123 有权授权的自研网页、后台、脚本、测试及文档按根目录 [MIT + NO CLAUDE License（MITNC-1.0）](LICENSE) 提供，适用其中的排除方、保留权利及许可声明传递条款。该许可证属于源码可见许可，不是 OSI 认可的开源许可证。

本次变更仅适用于 kkoi123 持有版权或有权重新授权的部分，不覆盖其他贡献者未授权重新许可的代码。已按先前许可合法取得的版本仍保留原有授权，参见[旧版 MIT 许可](https://github.com/kkoi123/dadianhua/blob/09134739a9fcae285d26465eaf389f38787e015c/LICENSE)。旧版安装包内附的许可文件未随本次源码更新而修改。

## 保留原许可的组件

| 路径或组件 | 适用许可或说明 |
| --- | --- |
| `module-web/vendor/mbedtls/` | Apache-2.0 或 GPL-2.0-or-later 双重许可，见其 `LICENSE` 及文件声明 |
| `module-web/vendor/lpac/euicc/` | LGPL-2.1-only 或上游单独商业授权；个别文件按自身声明使用 CC0-1.0，详见上游 `REUSE.toml` 与文件头 |
| `module-web/vendor/lpac/cjson-ext/`、`module-web/vendor/cjson/` | MIT，保留原版权声明 |
| `module-web/vendor/lpac/` 中其他保留文件与许可文本 | 按各文件声明及上游 `REUSE.toml` 执行；保留上游许可文本不表示仓库包含其全部程序 |
| `module-web/usb-compat/qdc_usb_compat.c`、`ttl.h`、`test_ttl.c` | GPL-2.0-only，原有 SPDX 声明继续有效；根目录 MITNC-1.0 许可不覆盖这些文件 |
| `module-web/packaging/third-party-licenses/` | 第三方许可及例外文本，保持原文及其自身复制条件 |
| 构建时取得的花生壳客户端、musl、libgcc，以及外部原厂驱动和库 | 各权利人的原许可或使用条件；本仓库不授予这些组件新的商业或再分发权利 |

目录中存在上游代码的本地修改时，原许可对该代码的要求继续适用，不能仅因由本项目修改便改为根目录的 MIT 许可。具有其他明确许可声明的内容，以该明确声明为准。

第三方组件的商业使用权、源码提供义务、替换库的权利及再分发条件，均按其原许可执行。自研部分的 MITNC-1.0 许可不涵盖第三方组件；对第三方组件的许可也不自动扩展到本项目自研部分。

更多运行组件来源及已有打包说明见 [THIRD-PARTY.md](module-web/packaging/THIRD-PARTY.md)。分发组合软件时，需要同时满足所用组件的原许可条件。
