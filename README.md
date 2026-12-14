# 婴儿房看护小盒子（WS63 + 华为云 IoTDA）

一个放在婴儿房床头的小设备：每 5 秒把房间的温度和湿度送到华为云，家长在手机上就能看到；夜里起来喂奶，按一下设备上的按键，亮一盏暖色小夜灯。

- 课程：物联网操作系统
- 小组：唐志怡、唐静雯、吴楠、郑玉如
- 硬件：WS63 开发板（WiFi）、AHT20 温湿度传感器、SSD1306 OLED 屏、板载按键、三色灯

## 一、能做什么

1. 每秒读一次 AHT20 的温度和湿度，OLED 上分三行显示：温度、湿度、灯的开关状态。
2. 每 5 秒把数据通过 MQTT 上报到华为云 IoTDA，平台属性 `temp`、`hum` 跟着刷新。
3. 按一下按键，亮暖色小夜灯；再按一下熄灭。屏幕状态同步变成 `Lamp ON` / `Lamp OFF`。
4. 上电时屏幕上依次出现 `CLOUD BOOT` → `WIFI ...` → `MQTT ...` → `CLOUD OK`，一眼能看出卡在哪一步。

## 二、文件都是干什么的

| 文件 | 作用 |
| --- | --- |
| `babyroom.c` | 主程序：创建三个任务、读传感器、刷屏幕、按键扫描、三色灯、定时上报 |
| `babyroom_cloud.c` / `.h` | 联网上云：WiFi 连接、MQTT 连接、把数据拼成 JSON 发出去 |
| `wifi_connect.c` / `.h` | WiFi 连接与诊断，失败时打印到哪一步断的 |
| `cjson_demo.c` / `.h` | 用 cJSON 拼上报报文 |
| `babyroom_ap.c` / `.h` | 板载热点（本项目未启用，代码保留） |
| `aht20.c` / `.h` | 温湿度传感器驱动 |
| `ssd1306.c` / `.h`、`ssd1306_fonts.c` | OLED 屏驱动和字库 |
| `CMakeLists.txt` | 编译配置，把上面这些文件加进工程 |

三个任务并行，互不阻塞：采集显示 1 秒一次，按键扫描 10 毫秒一次，上报 5 秒一次。

## 三、怎么跑起来

1. 装好 HiSpark Studio（或带 fbb_ws63 SDK 的 VS Code）。
2. 打开工程 `fbb_ws63\src\wifi_ap_test.hiproj`。
3. 把本目录的文件放进 `src\application\samples\peripheral\babyroom\`，并确认 `CMakeLists.txt` 已被工程引用。
4. 改 `babyroom_cloud.c` 开头的 6 个宏（换成你自己的 WiFi 和云设备参数）。
5. 编译，看到 `packet success!` 表示通过，产物在 `output\ws63\fwpkg\ws63-liteos-app\ws63-liteos-app_all.fwpkg`。
6. 烧录：串口选 `COM4`（USB-SERIAL CH340K），波特率 `115200`，烧完按复位。

## 四、6 个参数是什么

都在 `babyroom_cloud.c` 开头，换环境只改这 6 行：

| 宏 | 含义 | 本项目取值 |
| --- | --- | --- |
| `BABYROOM_WIFI_SSID` | WiFi 名字（必须 2.4G） | `SZ104471` |
| `BABYROOM_WIFI_PASSWORD` | WiFi 密码 | 见代码 |
| `BABYROOM_MQTT_URI` | 云平台接入地址（含端口 1883） | `tcp://574b299e94.st1.iotda-device.cn-north-4.myhuaweicloud.com:1883` |
| `BABYROOM_CLIENT_ID` | 连接时上报的客户端名，不能重名 | 见代码 |
| `BABYROOM_USERNAME` | 用户名，等于设备 ID | 见代码 |
| `BABYROOM_PASSWORD` | 用设备密钥经 HMAC-SHA256 算出的口令 | 见代码 |

> 仓库里的密钥只用于本次课程实验设备，答辩后可到华为云控制台重置。

## 五、云平台这边怎么配

- 服务：华为云 IoTDA（设备接入），区域 华北-北京四
- 设备：`tangzhiyi_babyroom`
- 物模型服务 ID：`Terminal`，属性两个：`temp`（温度）、`hum`（湿度）
- 上报主题：`$oc/devices/{设备ID}/sys/properties/report`
- QoS：1（发了要等平台回执，收不到会重发）

属性名必须和平台上完全一致，差一个字母平台就不解析，所以代码里用的是 `temp` / `hum`，不是 `temperature` / `humidity`。

## 六、现场怎么验证

1. 串口助手（COM4，115200）能看到一行行 `[BABYROOM] report {...} -> OK`，下面还有平台的回执 `PUBACK`。
2. 华为云设备列表里状态显示“在线”，属性 `temp`、`hum` 每 5 秒刷新一次。
3. 打开“消息跟踪”，能看到设备侧完整的上报内容。
4. 用手捂住传感器，温度和湿度会往上走；按一下按键，灯亮，屏幕第三行变成 `Lamp ON`。

## 七、做到了什么，没做到什么

| 验收项 | 情况 |
| --- | --- |
| 温湿度采集与显示 | 完成 |
| 按键控制小夜灯 | 完成 |
| 数据上报华为云 | 完成 |
| 云端查看历史数据 | 完成（平台自带） |
| 断网自动重连 | 未实现（选做）。当前版本连上后不再检测网络，断网需重新上电 |

## 八、说明

本项目为物联网操作系统课程实训作业。开发过程中使用 AI 辅助生成部分代码，我们对每一段都逐行理解并调试跑通，遇到编译错误、连不上网、平台不解析数据等问题均由小组成员自行排查修改。