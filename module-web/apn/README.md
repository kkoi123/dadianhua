# APN 设置

在「网络 → APN 设置」读取默认数据配置，选择自动、移动、联通、电信或输入自定义值。留空表示自动。只修改 3GPP 数据配置 1 的 APN，不处理用户名、密码和 IMS 配置。手动值最长 63 个 ASCII 字符，允许字母、数字、点和连字符。设定按归属网络保留，同一运营商换卡也可能沿用。

网络概览与设置面板优先显示与当前 IPv4 出口匹配的 QMI 会话 APN。会话缺少 APN 时显示 LTE 附着值，无法确认时显示“未读取”。附着值只用于显示，不作为手动设置生效的依据。自动模式对归属网络 45412 优先使用 cmhk。

公网保存只提交一次，断线后轮询状态。主数据连接无法恢复时会尝试重新注册分组数据。运行 node apn/test-public.cjs 可检查请求重试和结果判断。

## 构建和安装

1. 在 module-web 按原项目流程运行完整 build.sh 和 build-standalone.sh。前者会额外生成 dist/qdc-apn。使用本仓库的网页、CGI、qdc-comm 和 qdc-entry 配套部署。修改网页后要重新生成压缩文件和入口资源清单。
2. 在电脑上执行下方命令。请先确认仅接有目标 QDC507、已备份原配置、没有通话和进行中的联网操作。脚本只复制扩展文件，保留 manual 和 pending 等设备状态。若为升级，请先确保没有 pending 文件。勿将整个 dist 作为公开网页目录。
3. 需要开机匹配时，由设备管理员在确认原厂只读 UBIFS 布局兼容后执行最后一行。这一步会临时以读写模式挂载根分区并创建启动链接。已存在正确链接时跳过。不要与其他 APN 开机脚本并用。

```sh
adb push dist/qdc-apn/. /tmp/qdc-apn-stage/
adb shell 'set -e; cd /tmp/qdc-apn-stage; sha256sum -c sha256sums; test ! -e /usrdata/qdc-apn/pending; umask 077; mkdir -p /usrdata/qdc-apn; for f in auto profile session attach pslink active start stock-start worker web bootctl; do cp "$f" /usrdata/qdc-apn/"$f".new; chmod 700 /usrdata/qdc-apn/"$f".new; mv /usrdata/qdc-apn/"$f".new /usrdata/qdc-apn/"$f"; done; sync'
adb shell '/usrdata/qdc-apn/bootctl on'
```

## 验证与恢复

打开本地网页并登录，确认可以读取 APN、选择预设和切回自动。请在有 USB 本地访问条件时测试修改，远程入口会随蜂窝重连而暂时中断。保存需要有效会话及 CSRF 凭据，通话期间会拒绝写入。后台将写入结果读回并检查联网，失败会尝试恢复。网络探测可能受运营商限制，不能保证恢复成功。结果不明时先重新读取，检查 /run/apn-state 及 /run/apn-worker.log。

停止自动匹配可执行 `adb shell '/usrdata/qdc-apn/bootctl off'`。这不会恢复原 APN，请在移除扩展前先通过页面恢复。卸载时网页和后台也要一起还原。
