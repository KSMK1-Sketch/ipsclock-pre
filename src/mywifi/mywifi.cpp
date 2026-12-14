/******************************************************************
 * 文 件 名 称：mywifi.cpp
 * 文 件 说 明：WiFi管理模块实现文件
 * 作       者：silly
 * 备       注：封装ESP32 Wifi Manager，提供简洁的WiFi管理接口
 ******************************************************************/

#include "mywifi.h"
#include "myconfig/myconfig.h"
#include "mywebserver/mywebserver.h"
#include <esp_log.h>
#include <esp_mac.h>

// 日志标签
static const char *TAG = "MYWIFI";

// ==================== 静态成员初始化 ====================

WIFIMANAGER MyWiFi::wifi_manager;
bool MyWiFi::initialized = false;
uint32_t MyWiFi::last_scan_time = 0;

// ==================== 初始化实现 ====================

/******************************************************************
 * 函 数 名 称：init
 * 函 数 说 明：初始化WiFi管理器
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：从配置加载SoftAP参数并创建WiFi管理器实例
 ******************************************************************/
bool MyWiFi::init()
{
    if (initialized)
    {
        ESP_LOGW(TAG, "WiFi already initialized");
        return true;
    }

    ESP_LOGI(TAG, "Initializing WiFi manager...");

    // 从配置加载SoftAP参数
    char ap_name[32] = {0};
    char ap_pass[32] = {0};
    MyConfig::getApName(ap_name, sizeof(ap_name));
    MyConfig::getApPassword(ap_pass, sizeof(ap_pass));

    // 预配置SoftAP参数
    wifi_manager.configueSoftAp(ap_name, ap_pass);

    // 启动后台任务（会自动加载NVS凭证并尝试连接）
    wifi_manager.startBackgroundTask();
    // 启用回退到SoftAP（默认开启）
    wifi_manager.fallbackToSoftAp(true);

    // 注册REST API路由（包含强制门户功能）- 使用MyWebServer模块的服务器实例
    wifi_manager.attachWebServer(&MyWebServer::server());

    // 启用内置UI（可选）
    // wifi_manager.attachUI();

    wifi_manager.startSoftAP();
    initialized = true;

    ESP_LOGI(TAG, "SoftAP: %s / %s", ap_name, ap_pass);

    return true;
}

// ==================== 模式控制实现 ====================

/******************************************************************
 * 函 数 名 称：get_mode
 * 函 数 说 明：获取当前WiFi模式
 * 函 数 形 参：无
 * 函 数 返 回：当前模式（wifi_mode_t）
 * 作       者：silly
 * 备       注：直接返回ESP32原生枚举
 ******************************************************************/
wifi_mode_t MyWiFi::get_mode()
{
    return WiFi.getMode();
}

// ==================== 凭证管理实现 ====================

/******************************************************************
 * 函 数 名 称：add_network
 * 函 数 说 明：添加WiFi网络凭证
 * 函 数 形 参：ssid - 网络名称, password - 密码
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动保存到NVS
 ******************************************************************/
bool MyWiFi::add_network(const char *ssid, const char *password)
{
    if (!initialized)
    {
        ESP_LOGE(TAG, "WiFi not initialized");
        return false;
    }

    if (ssid == nullptr || strlen(ssid) == 0)
    {
        ESP_LOGE(TAG, "Invalid SSID");
        return false;
    }

    ESP_LOGI(TAG, "Adding network: %s", ssid);

    // 调用WiFi管理器添加凭证（会自动写入NVS）
    bool result = wifi_manager.addWifi(String(ssid), String(password ? password : ""), true);

    if (result)
    {
        ESP_LOGI(TAG, "Network added successfully");
    }
    else
    {
        ESP_LOGE(TAG, "Failed to add network");
    }

    return result;
}

/******************************************************************
 * 函 数 名 称：remove_network
 * 函 数 说 明：删除WiFi网络凭证
 * 函 数 形 参：ssid - 网络名称
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动更新NVS
 ******************************************************************/
bool MyWiFi::remove_network(const char *ssid)
{
    if (!initialized)
    {
        ESP_LOGE(TAG, "WiFi not initialized");
        return false;
    }

    if (ssid == nullptr || strlen(ssid) == 0)
    {
        ESP_LOGE(TAG, "Invalid SSID");
        return false;
    }

    ESP_LOGI(TAG, "Removing network: %s", ssid);

    bool result = wifi_manager.delWifi(String(ssid));

    if (result)
    {
        ESP_LOGI(TAG, "Network removed successfully");
    }
    else
    {
        ESP_LOGE(TAG, "Failed to remove network");
    }

    return result;
}

/******************************************************************
 * 函 数 名 称：clear_networks
 * 函 数 说 明：清除所有WiFi网络凭证
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：恢复出厂设置时调用
 ******************************************************************/
bool MyWiFi::clear_networks()
{
    if (!initialized)
    {
        ESP_LOGE(TAG, "WiFi not initialized");
        return false;
    }

    ESP_LOGI(TAG, "Clearing all networks...");

    // 删除所有凭证（0-3）
    for (uint8_t i = 0; i < WIFIMANAGER_MAX_APS; i++)
    {
        wifi_manager.delWifi(i);
    }

    ESP_LOGI(TAG, "All networks cleared");
    return true;
}

// ==================== 连接控制实现 ====================

/******************************************************************
 * 函 数 名 称：connect
 * 函 数 说 明：连接WiFi网络
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动选择信号最强的已保存网络
 ******************************************************************/
bool MyWiFi::connect()
{
    if (!initialized)
    {
        ESP_LOGE(TAG, "WiFi not initialized");
        return false;
    }

    ESP_LOGI(TAG, "Starting connection attempt...");
    return wifi_manager.tryConnect();
}

/******************************************************************
 * 函 数 名 称：disconnect
 * 函 数 说 明：断开WiFi连接
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：停止STA模式
 ******************************************************************/
void MyWiFi::disconnect()
{
    if (!initialized)
    {
        ESP_LOGW(TAG, "WiFi not initialized");
        return;
    }

    ESP_LOGI(TAG, "Disconnecting WiFi...");
    wifi_manager.stopClient();
}

/******************************************************************
 * 函 数 名 称：is_connected
 * 函 数 说 明：检查是否已连接
 * 函 数 形 参：无
 * 函 数 返 回：true=已连接, false=未连接
 * 作       者：silly
 * 备       注：返回STA连接状态
 ******************************************************************/
bool MyWiFi::is_connected()
{
    return WiFi.status() == WL_CONNECTED;
}

// ==================== SoftAP控制实现 ====================

/******************************************************************
 * 函 数 名 称：start_ap
 * 函 数 说 明：启动SoftAP
 * 函 数 形 参：ssid - 热点名称（可选）, password - 密码（可选）
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动启用强制门户
 ******************************************************************/
bool MyWiFi::start_ap()
{
    if (!initialized)
    {
        ESP_LOGE(TAG, "WiFi not initialized");
        return false;
    }

    ESP_LOGI(TAG, "Starting SoftAP...");

    // 从配置加载SoftAP参数
    char ap_name[32] = {0};
    char ap_pass[32] = {0};
    MyConfig::getApName(ap_name, sizeof(ap_name));
    MyConfig::getApPassword(ap_pass, sizeof(ap_pass));
    // // 预配置SoftAP参数
    wifi_manager.configueSoftAp(ap_name, ap_pass);

    return wifi_manager.startSoftAP();
}

/******************************************************************
 * 函 数 名 称：stop_ap
 * 函 数 说 明：停止SoftAP
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：关闭热点和DNS服务
 ******************************************************************/
void MyWiFi::stop_ap()
{
    if (!initialized)
    {
        ESP_LOGW(TAG, "WiFi not initialized");
        return;
    }

    ESP_LOGI(TAG, "Stopping SoftAP...");
    wifi_manager.stopSoftAP();
}

/******************************************************************
 * 函 数 名 称：is_ap_active
 * 函 数 说 明：检查SoftAP是否活动
 * 函 数 形 参：无
 * 函 数 返 回：true=活动, false=未活动
 * 作       者：silly
 * 备       注：返回AP工作状态
 ******************************************************************/
bool MyWiFi::is_ap_active()
{
    wifi_mode_t mode = WiFi.getMode();
    return (mode == WIFI_MODE_AP || mode == WIFI_MODE_APSTA);
}

// ==================== 扫描功能实现 ====================

/******************************************************************
 * 函 数 名 称：start_scan
 * 函 数 说 明：启动异步WiFi扫描
 * 函 数 形 参：无
 * 函 数 返 回：true=扫描已启动, false=冷却中或失败
 * 作       者：silly
 * 备       注：受冷却时间限制，避免频繁扫描断线
 ******************************************************************/
bool MyWiFi::start_scan()
{
    if (!initialized)
    {
        ESP_LOGE(TAG, "WiFi not initialized");
        return false;
    }

    // 检查冷却时间
    uint32_t now = millis();
    if (now - last_scan_time < SCAN_COOLDOWN_MS)
    {
        uint32_t remaining = SCAN_COOLDOWN_MS - (now - last_scan_time);
        ESP_LOGW(TAG, "Scan cooldown active, wait %lu ms", remaining);
        return false;
    }

    ESP_LOGI(TAG, "Starting WiFi scan...");

    // 启动异步扫描
    int16_t result = WiFi.scanNetworks(true, false);

    if (result == WIFI_SCAN_RUNNING)
    {
        last_scan_time = now;
        ESP_LOGI(TAG, "Scan started successfully");
        return true;
    }
    else
    {
        ESP_LOGE(TAG, "Failed to start scan, result: %d", result);
        return false;
    }
}

/******************************************************************
 * 函 数 名 称：get_scan_results
 * 函 数 说 明：获取扫描结果
 * 函 数 形 参：results - 结果数组, max_count - 最大数量
 * 函 数 返 回：实际扫描到的网络数量
 * 作       者：silly
 * 备       注：调用前需确保扫描已完成
 ******************************************************************/
int MyWiFi::get_scan_results(mywifi_scan_result_t *results, int max_count)
{
    if (!initialized || results == nullptr || max_count <= 0)
    {
        ESP_LOGE(TAG, "Invalid parameters for get_scan_results");
        return 0;
    }

    // 检查扫描状态
    int16_t scan_result = WiFi.scanComplete();

    if (scan_result == WIFI_SCAN_RUNNING)
    {
        ESP_LOGW(TAG, "Scan still running");
        return 0;
    }
    else if (scan_result == WIFI_SCAN_FAILED)
    {
        ESP_LOGE(TAG, "Scan failed");
        return 0;
    }
    else if (scan_result <= 0)
    {
        ESP_LOGW(TAG, "No networks found");
        return 0;
    }

    // 获取扫描结果
    int count = scan_result < max_count ? scan_result : max_count;

    for (int i = 0; i < count; i++)
    {
        String ssid = WiFi.SSID(i);
        strncpy(results[i].ssid, ssid.c_str(), sizeof(results[i].ssid) - 1);
        results[i].ssid[sizeof(results[i].ssid) - 1] = '\0';
        results[i].rssi = WiFi.RSSI(i);
        results[i].channel = WiFi.channel(i);
        results[i].encryption = WiFi.encryptionType(i);
    }

    ESP_LOGI(TAG, "Retrieved %d scan results", count);

    // 清理扫描结果
    WiFi.scanDelete();

    return count;
}

// ==================== 状态查询实现 ====================

/******************************************************************
 * 函 数 名 称：get_rssi
 * 函 数 说 明：获取当前信号强度
 * 函 数 形 参：无
 * 函 数 返 回：信号强度（dBm）
 * 作       者：silly
 * 备       注：仅在STA连接时有效
 ******************************************************************/
int8_t MyWiFi::get_rssi()
{
    if (!is_connected())
    {
        return 0;
    }
    return WiFi.RSSI();
}

/******************************************************************
 * 函 数 名 称：get_ip
 * 函 数 说 明：获取当前IP地址
 * 函 数 形 参：无
 * 函 数 返 回：IP地址
 * 作       者：silly
 * 备       注：返回STA模式IP
 ******************************************************************/
IPAddress MyWiFi::get_ip()
{
    return WiFi.localIP();
}

/******************************************************************
 * 函 数 名 称：get_ssid
 * 函 数 说 明：获取当前连接的SSID
 * 函 数 形 参：buffer - 输出缓冲区, size - 缓冲区大小
 * 函 数 返 回：true=成功, false=未连接
 * 作       者：silly
 * 备       注：仅在STA连接时有效
 ******************************************************************/
bool MyWiFi::get_ssid(char *buffer, size_t size)
{
    if (!is_connected() || buffer == nullptr || size == 0)
    {
        return false;
    }

    String ssid = WiFi.SSID();
    strncpy(buffer, ssid.c_str(), size - 1);
    buffer[size - 1] = '\0';

    return true;
}

// ==================== 配置接口实现 ====================

/******************************************************************
 * 函 数 名 称：enable_fallback
 * 函 数 说 明：启用/禁用回退到SoftAP
 * 函 数 形 参：enable - true=启用, false=禁用
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：控制连接失败时是否自动开启热点
 ******************************************************************/
void MyWiFi::enable_fallback(bool enable)
{
    if (!initialized)
    {
        ESP_LOGW(TAG, "WiFi not initialized");
        return;
    }

    wifi_manager.fallbackToSoftAp(enable);
    ESP_LOGI(TAG, "Fallback to SoftAP %s", enable ? "enabled" : "disabled");
}
