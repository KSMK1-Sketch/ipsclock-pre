# WiFi 错误代码详细说明

## 概述

当ESP32的WiFi连接失败时，会通过`_eventCallback()`输出错误原因代码。理解这些代码有助于快速诊断WiFi连接问题。

## 常见错误代码

### ✅ 正常断开

| 代码 | 名称 | 含义 | 解决方案 |
|------|------|------|----------|
| **8** | `ASSOC_LEAVE` | 关联离开 | 正常断开流程，通常无需处理 |
| **200** | `BEACON_TIMEOUT` | 信标超时 | AP信号弱或移动了，重新连接即可 |

### ❌ 密码/认证错误

| 代码 | 名称 | 含义 | 解决方案 |
|------|------|------|----------|
| **2** | `AUTH_EXPIRE` | 认证过期 | 检查WiFi密码是否正确 |
| **15** | `4WAY_HANDSHAKE_TIMEOUT` | 四次握手超时 | **最常见！WiFi密码错误** |
| **204** | `AUTH_FAIL` | 认证失败 | WiFi密码错误或AP拒绝连接 |

### 🚫 AP拒绝连接

| 代码 | 名称 | 含义 | 解决方案 |
|------|------|------|----------|
| **1** | `UNSPECIFIED` | 未指定原因 | AP主动断开，可能AP已满或拒绝连接 |
| **5** | `NOT_AUTHED` | 未认证 | ESP32未完成认证就尝试连接 |
| **6** | `NOT_ASSOCED` | 未关联 | ESP32未关联就尝试传输数据 |

### 📡 信号/网络问题

| 代码 | 名称 | 含义 | 解决方案 |
|------|------|------|----------|
| **201** | `NO_AP_FOUND` | 未找到AP | SSID错误或AP离线 |
| **202** | `AUTH_EXPIRE` | 认证超时 | 信号太弱或AP繁忙 |
| **203** | `ASSOC_EXPIRE` | 关联超时 | 信号问题或AP拒绝 |

### ⚙️ 配置错误

| 代码 | 名称 | 含义 | 解决方案 |
|------|------|------|----------|
| **23** | `INVALID_PMKID` | 无效的PMKID | PMK缓存失效，清除WiFi配置重连 |
| **205** | `CONNECTION_FAIL` | 连接失败 | 综合性错误，检查所有配置 |

## 你的错误分析

### 日志内容
```
[ 22087][I][mywifi.cpp:377] internalSaveParamsCallback(): [MyWiFi] Custom parameters saved
[ 24112][W][WiFiGeneric.cpp:1062] _eventCallback(): Reason: 8 - ASSOC_LEAVE
[ 27516][W][WiFiGeneric.cpp:1062] _eventCallback(): Reason: 15 - 4WAY_HANDSHAKE_TIMEOUT
[ 30620][W][WiFiGeneric.cpp:1062] _eventCallback(): Reason: 15 - 4WAY_HANDSHAKE_TIMEOUT
[ 33707][W][WiFiGeneric.cpp:1062] _eventCallback(): Reason: 15 - 4WAY_HANDSHAKE_TIMEOUT
```

### 问题诊断

1. **保存参数成功** (22087ms)
   - 用户在配置页面保存了WiFi信息

2. **断开当前连接** (24112ms - Reason 8)
   - WiFiManager断开旧连接，准备连接新WiFi
   - 这是正常流程

3. **四次握手超时** (27516ms, 30620ms, 33707ms - Reason 15)
   - 连续3次尝试连接都失败
   - 每次失败间隔约3秒
   - **高度怀疑：WiFi密码错误！**

### 解决方案

#### 1. 检查WiFi密码
```cpp
// 最常见的错误：密码输入错误
// 建议在配置页面添加密码确认功能
```

#### 2. 检查WiFi加密方式
- 确认AP使用WPA2或WPA3加密
- ESP32不支持某些企业级加密（如WPA2-Enterprise）

#### 3. 增加连接超时和重试次数
```cpp
void MyWiFi::init() {
    // 增加连接超时时间
    wm.setConnectTimeout(30);  // 30秒
    
    // 增加重试次数
    wm.setConnectRetries(3);   // 重试3次
}
```

#### 4. 添加错误提示
在配置保存回调中添加更友好的错误提示：

```cpp
void MyWiFi::internalSaveWiFiCallback() {
    ESP_LOGI(TAG, "WiFi configuration saved");
    ESP_LOGI(TAG, "Attempting to connect...");
    ESP_LOGI(TAG, "If connection fails with 'Reason: 15', check your password!");
}
```

## 完整的错误代码列表

### ESP32 WiFi Disconnect Reasons

```cpp
// WiFi断开原因枚举（来自ESP-IDF）
typedef enum {
    WIFI_REASON_UNSPECIFIED              = 1,   // 未指定
    WIFI_REASON_AUTH_EXPIRE              = 2,   // 认证过期
    WIFI_REASON_AUTH_LEAVE               = 3,   // 认证离开
    WIFI_REASON_ASSOC_EXPIRE             = 4,   // 关联过期
    WIFI_REASON_ASSOC_TOOMANY            = 5,   // 关联太多（AP满）
    WIFI_REASON_NOT_AUTHED               = 6,   // 未认证
    WIFI_REASON_NOT_ASSOCED              = 7,   // 未关联
    WIFI_REASON_ASSOC_LEAVE              = 8,   // 关联离开
    WIFI_REASON_ASSOC_NOT_AUTHED         = 9,   // 关联但未认证
    WIFI_REASON_DISASSOC_PWRCAP_BAD      = 10,  // 功率能力不良
    WIFI_REASON_DISASSOC_SUPCHAN_BAD     = 11,  // 支持的信道不良
    WIFI_REASON_IE_INVALID               = 13,  // 无效的IE
    WIFI_REASON_MIC_FAILURE              = 14,  // MIC失败
    WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT   = 15,  // 四次握手超时 ⚠️
    WIFI_REASON_GROUP_KEY_UPDATE_TIMEOUT = 16,  // 组密钥更新超时
    WIFI_REASON_IE_IN_4WAY_DIFFERS       = 17,  // 四次握手中的IE不同
    WIFI_REASON_GROUP_CIPHER_INVALID     = 18,  // 组密码无效
    WIFI_REASON_PAIRWISE_CIPHER_INVALID  = 19,  // 成对密码无效
    WIFI_REASON_AKMP_INVALID             = 20,  // AKMP无效
    WIFI_REASON_UNSUPP_RSN_IE_VERSION    = 21,  // 不支持的RSN IE版本
    WIFI_REASON_INVALID_RSN_IE_CAP       = 22,  // 无效的RSN IE能力
    WIFI_REASON_802_1X_AUTH_FAILED       = 23,  // 802.1X认证失败
    WIFI_REASON_CIPHER_SUITE_REJECTED    = 24,  // 密码套件被拒绝
    
    WIFI_REASON_BEACON_TIMEOUT           = 200, // 信标超时
    WIFI_REASON_NO_AP_FOUND              = 201, // 未找到AP
    WIFI_REASON_AUTH_FAIL                = 202, // 认证失败
    WIFI_REASON_ASSOC_FAIL               = 203, // 关联失败
    WIFI_REASON_HANDSHAKE_TIMEOUT        = 204, // 握手超时
    WIFI_REASON_CONNECTION_FAIL          = 205, // 连接失败
} wifi_err_reason_t;
```

## 调试建议

### 1. 启用WiFiManager详细日志

```cpp
void setup() {
    // 启用详细日志
    wm.setDebugOutput(true);
    wm.setDebugOutput(true, WM_DEBUG_DEV);  // 最详细的日志
}
```

### 2. 添加连接状态监控

```cpp
void loop() {
    MyWiFi::process();
    
    static bool lastStatus = false;
    bool currentStatus = MyWiFi::isConnected();
    
    if (currentStatus != lastStatus) {
        if (currentStatus) {
            ESP_LOGI(TAG, "✓ WiFi connected!");
            ESP_LOGI(TAG, "  SSID: %s", MyWiFi::getSSID().c_str());
            ESP_LOGI(TAG, "  IP: %s", MyWiFi::getLocalIP().toString().c_str());
        } else {
            ESP_LOGW(TAG, "✗ WiFi disconnected!");
        }
        lastStatus = currentStatus;
    }
}
```

### 3. 添加用户友好的错误提示

在配置页面添加提示：
```html
<div class="warning">
    ⚠️ 常见连接失败原因：
    <ul>
        <li>WiFi密码输入错误（最常见）</li>
        <li>WiFi信号太弱</li>
        <li>AP离线或不可用</li>
        <li>AP拒绝连接（已满）</li>
    </ul>
</div>
```

## 快速参考

| 你看到的错误 | 最可能的原因 | 快速解决 |
|------------|------------|---------|
| Reason 15 | **WiFi密码错误** | 重新输入正确密码 |
| Reason 201 | SSID不存在 | 检查WiFi名称拼写 |
| Reason 200 | 信号太弱 | 靠近路由器 |
| Reason 1 | AP拒绝连接 | 检查AP设置/重启路由器 |
| Reason 8 | 正常断开 | 无需处理 |

## 总结

对于你的情况：
- **Reason 15连续出现3次** = **WiFi密码99%是错误的！**
- 建议：
  1. ✅ 让用户重新输入WiFi密码
  2. ✅ 在配置页面添加"显示密码"选项
  3. ✅ 添加密码确认输入框
  4. ✅ 提供更清晰的错误提示

