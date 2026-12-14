# mywifi 模块：ESP32 Wifi Manager 使用指南

## 模块概览

- **核心功能**：`ESP32 Wifi Manager` 库在 ESP32 上同时管理 STA 客户端与 SoftAP，支持多组 Wi-Fi 凭证存储、自动重连、超时回退到配置热点、RESTful API 远程配置，以及可选的 Web UI。
- **运行方式**：库在 Core0 上创建后台任务，周期性检查连接状态并根据需要切换 STA/SoftAP，避免阻塞主应用任务。
- **存储机制**：凭证保存在 NVS（Preferences）中，默认命名空间为 `wifimanager`；可通过构造参数自定义命名空间，便于与项目原有配置隔离。
- **适用场景**：需要在本地部署用户配置入口、支持多路 Wi-Fi 备选、或在断网时自动开放热点的设备，例如本项目的 IPS 时钟在生产阶段或售后维护时恢复网络。

## 集成前提

- **平台环境**：ESP32 + Arduino 框架（PlatformIO `framework = arduino`）。
- **依赖库**：`ESPAsyncWebServer`、`ArduinoJson`、`Preferences`（ESP32 标准组件）。
- **硬件要求**：设备需具备可用的 Wi-Fi 射频与 Flash NVS 分区；如需 Web UI，请确认端口 80 未被其他模块占用。
- **能耗提示**：SoftAP 常驻会增加功耗；量产环境建议设置超时或在配置完成后调用 `stopSoftAP()`。

## 快速上手流程

1. **在 PlatformIO 中启用库**：`lib_deps` 添加 `ESP32 Wifi Manager` 与其依赖（库已随项目一起放置于 `.pio/libdeps`，无需重复下载）。
2. **创建全局对象**（建议放在 `mywifi` 模块的 CPP 文件内）：

```cpp
#include <Arduino.h>                     // 引入基础 Arduino 定义
#include <ESPAsyncWebServer.h>           // 引入异步 WebServer 库
#include "wifimanager.h"                // 引入 Wifi Manager 头文件

static AsyncWebServer g_webServer(80);   // 创建全局 Web 服务器实例（80 端口）
static WIFIMANAGER g_wifiManager("wifi"); // 创建 Wifi 管理器并指定 NVS 命名空间
```

3. **在 `setup()` 中初始化**：

```cpp
void setup() {
  Serial.begin(115200);                                 // 打开串口便于调试
  WiFi.persistent(false);                               // 关闭默认持久化防止冲突
  g_wifiManager.fallbackToSoftAp(true);                 // 启用断网自动开启 SoftAP
  g_wifiManager.configueSoftAp("IPS-CLOCK", "12345678"); // 预设 SoftAP 名称与密码
  g_wifiManager.attachWebServer(&g_webServer);          // 将 REST API/UI 注册到 WebServer
  g_wifiManager.attachUI();                             // 可选：启用内置配置页面 `/wifi`
  g_webServer.begin();                                  // 启动异步 Web 服务器
  g_wifiManager.startBackgroundTask();                  // 启动后台任务管理 STA/SoftAP
}

void loop() {
  // 留空即可，Wifi Manager 在独立任务中运行
}
```

4. **首次配置**：
   - 未检测到有效配置时，设备会自动开启 SoftAP（名称为自定义或 `ESP_<MAC>`），并启动强制门户；使用手机/电脑连接后访问 `http://192.168.4.1/wifi` 进入界面。
   - 亦可通过 REST API 访问 `http://<softap-ip>/api/wifi/...` 进行脚本化配置。

5. **量产建议**：
   - 完成配置后可调用 `g_wifiManager.stopSoftAP()` 避免热点长期开启。
   - 若不希望设备在掉线时自动回退到 SoftAP，可调用 `g_wifiManager.fallbackToSoftAp(false)`。

## 主要类与方法

- **`WIFIMANAGER(const char *ns = "wifimanager")`**：构造函数，注册 Wi-Fi 事件回调并设置 NVS 命名空间。
- **`void startBackgroundTask(String apName = "", String apPass = "")`**：启动后台任务，自动加载 NVS 凭证并开始连接流程，可同时指定 SoftAP 名称/密码。
- **`void attachWebServer(AsyncWebServer *srv)`**：注册 REST API 路由，并在 SoftAP 已运行时自动挂载强制门户。
- **`void attachUI()` / `void detachUI()`**：启用或移除内置 Web UI（`/wifi`）。UI 未启用时只开放 REST 接口。
- **`void fallbackToSoftAp(bool state)`**：控制在无法连接任何已知网络时是否自动启动 SoftAP。
- **`bool addWifi(String ssid, String pass, bool updateNVS = true)`**：向内存列表与 NVS 中添加一条凭证（最多 `WIFIMANAGER_MAX_APS` 条，默认 4）。
- **`bool delWifi(uint8_t id)` / `bool delWifi(String ssid)`**：按索引或名称删除凭证，自动写回 NVS。
- **`bool tryConnect()` / `bool tryConnectSpecific(uint8_t id)`**：扫描并连接最优 SSID 或强制连接指定 ID；失败时视配置决定是否开启 SoftAP。
- **`bool startSoftAP(String apName = "", String apPass = "")`**：手动开启 SoftAP 并部署 DNS + 强制门户。
- **`void stopSoftAP()` / `void stopClient()` / `void stopWifi(bool killTask = false)`**：停止热点、客户端或全部 Wi-Fi 活动，可在固件升级或省电模式中使用。
- **`bool loadFromNVS()` / `bool writeToNVS()`**：手动加载或写入 NVS，在需要批量更新凭证后统一保存时调用。

## RESTful API 速查

| 方法   | 路径                     | 请求体                                     | 功能说明                                                                                                    |
| ------ | ------------------------ | ------------------------------------------ | ----------------------------------------------------------------------------------------------------------- |
| GET    | `/api/wifi/configlist`   | 无                                         | 列出已保存的 Wi-Fi 凭证（包含 ID 与是否有密码）。                                                           |
| GET    | `/api/wifi/scan`         | 无                                         | 执行异步扫描；第一次通常返回 `{ "status": "scanning" }`，再次调用可取得网络数组（含信号、加密类型、信道）。 |
| GET    | `/api/wifi/status`       | 无                                         | 查询当前连接状态、IP、网关、芯片信息、堆内存等参数。                                                        |
| POST   | `/api/wifi/add`          | `{ "apName": "SSID", "apPass": "secret" }` | 添加一条凭证，自动写入 NVS。                                                                                |
| DELETE | `/api/wifi/id`           | `{ "id": 0 }`                              | 按 ID 删除凭证。                                                                                            |
| DELETE | `/api/wifi/apName`       | `{ "apName": "SSID" }`                     | 按名称删除凭证。                                                                                            |
| POST   | `/api/wifi/connect`      | `{ "id": 0 }`                              | 指定 ID 立即发起连接尝试，并在串口日志输出结果。                                                            |
| POST   | `/api/wifi/softap/start` | 无                                         | 手动开启 SoftAP。                                                                                           |
| POST   | `/api/wifi/softap/stop`  | 无                                         | 关闭 SoftAP 并恢复 STA 功能。                                                                               |
| POST   | `/api/wifi/client/stop`  | 无                                         | 断开当前 STA 连接并重新触发扫描/连接逻辑。                                                                  |

> **提示**：扫描接口启用了 2 秒的简单限流；频繁请求会返回 429 状态码和剩余等待时间。

## 常见使用场景

- **首次部署**：设备上电后自动创建热点，工程师在现场录入客户 Wi-Fi 凭证；配置完成后后台任务自动切换为 STA 模式，热点在超时无人连接时关闭。
- **远程维护**：通过 `/api/wifi/add` 新增备用网络，然后调用 `/api/wifi/connect` 切换；如连接失败，后台任务会尝试其他 SSID 或回退至 SoftAP。
- **离线模式**：调用 `fallbackToSoftAp(false)` 禁止自动热点，保证设备仅在授权场所连网；需要时可手动调用 `startSoftAP()` 短暂开放维护入口。

## 集成建议

- **日志输出**：库默认使用 `Serial.print` 打印日志，可通过继承 `WIFIMANAGER` 并重写 `logMessage()` 接口接入项目的 `ESP_LOGI` 体系，保持统一的日志级别。
- **任务栈尺寸**：后台任务栈默认为 4096 words（约 16 KB），若需扩展复杂逻辑可调整库源码或在上游仓库提交 PR。
- **NVS 空间规划**：凭证数量多时可将 `WIFIMANAGER_MAX_APS` 编译期宏扩展至 8 或 10，但需留意 NVS 分区大小和写入次数。
- **低功耗模式**：在进入深度睡眠前调用 `stopWifi(true)` 释放任务与 Wi-Fi 电源域，唤醒后重新执行 `startBackgroundTask()` 即可。
- **UI 个性化**：`attachUI()` 提供基础页面，若需自定义，可参考库 `documentation/ui` 资源自行托管前端，或在 `attachWebServer()` 后追加自定义路由。

## 故障排查

- **连接不上目标网络**：检查 `configlist` 返回的 `apPass` 字段是否为 `true`；若密码为空但网络加密，将在 `tryConnectSpecific()` 日志中提示失败原因。
- **扫描导致断线**：ESP32 硬件限制，进行扫描时 STA 可能临时断开；建议在业务层控制扫描频率，并在 UI 上提示用户等待。
- **SoftAP 未自动关闭**：若配置表为空，库会让 SoftAP 持续运行；需在录入第一条凭证后重启或调用 `startBackgroundTask()` 以载入最新配置。

## 参考资料

- 上游仓库：<https://github.com/MartinVerges/esp32-wifi-manager>
- 平台文档：`ESPAsyncWebServer`、`ArduinoJson` 官方示例（可在 Context7 中查阅对应库条目）。

> 本文档用于指导 `mywifi` 模块在本项目中的使用，后续若对库源码进行深度定制，请同步更新此文档与项目根目录 `README.md` 中的网络模块章节。


