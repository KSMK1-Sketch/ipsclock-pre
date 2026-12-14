/******************************************************************
 * 文 件 名 称：myconfig.cpp
 * 文 件 说 明：系统配置管理器
 * 作       者：silly
 * 备       注：基于互斥锁的线程安全实现
 ******************************************************************/

#include "myconfig.h"
#include <esp_mac.h>

static const char *TAG = "CONFIG";

/******************************************************************
 * 函 数 名 称：getMacAddress
 * 函 数 说 明：获取ESP32的MAC地址字符串
 * 函 数 形 参：无
 * 函 数 返 回：MAC地址字符串（格式：AABBCCDDEEFF）
 * 作       者：silly
 * 备       注：用于生成唯一的AP热点名称
 ******************************************************************/
static String getMacAddress()
{
    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_WIFI_STA); // 读取WiFi Station模式的MAC地址

    char mac_str[13];
    snprintf(mac_str, sizeof(mac_str), "%02X%02X%02X%02X%02X%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

    return String(mac_str);
}

// ==================== 静态成员变量定义 ====================
MyConfig::ConfigCache MyConfig::cache = {};
bool MyConfig::cache_loaded = false;
SemaphoreHandle_t MyConfig::mutex = nullptr;

// 默认配置值定义
static constexpr bool DEFAULT_TIME_FORMAT = true;                         // 默认24小时制
static constexpr bool DEFAULT_ALARM_ENABLED = false;                      // 默认闹钟关闭
static constexpr bool DEFAULT_SLEEP_ENABLED = false;                      // 默认睡眠关闭
static constexpr uint8_t DEFAULT_DISPLAY_MODE = 0;                        // 默认显示模式：TIME
static constexpr const char *DEFAULT_AP_NAME_PREFIX = "MarvelTubes_PRO"; // 默认AP热点名称前缀
static constexpr const char *DEFAULT_AP_PASSWORD = "12345678";            // 默认AP热点密码

// ==================== 初始化 ====================

/******************************************************************
 * 函 数 名 称：init
 * 函 数 说 明：初始化配置管理器
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：初始化NVS，创建互斥锁，从NVS加载配置
 ******************************************************************/
bool MyConfig::init()
{
    ESP_LOGD(TAG, "Initializing MyConfig with mutex...");

    // 1. 创建互斥锁
    mutex = xSemaphoreCreateMutex();
    if (mutex == nullptr)
    {
        ESP_LOGE(TAG, "Failed to create mutex");
        return false;
    }

    // 2. 使用MyConfigCore初始化NVS
    if (!MyConfigCore::init())
    {
        ESP_LOGE(TAG, "Failed to initialize NVS through MyConfigCore");
        return false;
    }

    // 3. 从NVS加载所有配置到缓存
    if (!loadFromNVS())
    {
        ESP_LOGW(TAG, "Failed to load config from NVS, using defaults");
        // 即使加载失败，也使用默认值继续运行
    }

    cache_loaded = true;
    ESP_LOGI(TAG, "MyConfig initialized successfully");

    return true;
}

// ==================== 配置项接口 ====================
// ==================== 配置项API实现 ====================

/******************************************************************
 * 函 数 名 称：getTimeFormat
 * 函 数 说 明：获取时间格式
 * 函 数 形 参：无
 * 函 数 返 回：true=24H, false=12H
 * 作       者：silly
 * 备       注：互斥锁保护，直接读缓存
 ******************************************************************/
bool MyConfig::getTimeFormat()
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for getTimeFormat");
        return true; // 返回默认值
    }

    bool value = cache.time_format;
    xSemaphoreGive(mutex);

    return value;
}

/******************************************************************
 * 函 数 名 称：setTimeFormat
 * 函 数 说 明：设置时间格式
 * 函 数 形 参：value - true=24H, false=12H, save - 是否保存到NVS
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，立即更新缓存和NVS
 ******************************************************************/
bool MyConfig::setTimeFormat(bool value, bool save)
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for setTimeFormat");
        return false;
    }

    // 更新缓存
    cache.time_format = value;
    ESP_LOGD(TAG, "Time format set to: %s", value ? "24H" : "12H");

    bool result = true;

    // 保存到NVS（如果需要）
    if (save)
    {
        result = MyConfigCore::saveBool(NVS_NAMESPACE, KEY_TIME_FORMAT, value);
        if (result)
        {
            ESP_LOGD(TAG, "Time format saved to NVS successfully");
        }
        else
        {
            ESP_LOGW(TAG, "Failed to save time format to NVS");
        }
    }

    xSemaphoreGive(mutex);
    return result;
}

// ==================== 闹钟开关 ====================

bool MyConfig::getAlarmEnabled()
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for getAlarmEnabled");
        return false;
    }

    bool value = cache.alarm_enabled;
    xSemaphoreGive(mutex);
    return value;
}

bool MyConfig::setAlarmEnabled(bool value, bool save)
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for setAlarmEnabled");
        return false;
    }

    cache.alarm_enabled = value;
    ESP_LOGI(TAG, "Alarm enabled set to: %s", value ? "ON" : "OFF");

    bool result = true;
    if (save)
    {
        result = MyConfigCore::saveBool(NVS_NAMESPACE, KEY_ALARM_ENABLED, value);
        if (result)
        {
            ESP_LOGD(TAG, "Alarm enabled saved to NVS successfully");
        }
        else
        {
            ESP_LOGW(TAG, "Failed to save alarm enabled to NVS");
        }
    }

    xSemaphoreGive(mutex);
    return result;
}

// ==================== 睡眠开关 ====================

bool MyConfig::getSleepEnabled()
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for getSleepEnabled");
        return false;
    }

    bool value = cache.sleep_enabled;
    xSemaphoreGive(mutex);
    return value;
}

bool MyConfig::setSleepEnabled(bool value, bool save)
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for setSleepEnabled");
        return false;
    }

    cache.sleep_enabled = value;
    ESP_LOGI(TAG, "Sleep enabled set to: %s", value ? "ON" : "OFF");

    bool result = true;
    if (save)
    {
        result = MyConfigCore::saveBool(NVS_NAMESPACE, KEY_SLEEP_ENABLED, value);
        if (result)
        {
            ESP_LOGD(TAG, "Sleep enabled saved to NVS successfully");
        }
        else
        {
            ESP_LOGW(TAG, "Failed to save sleep enabled to NVS");
        }
    }

    xSemaphoreGive(mutex);
    return result;
}

// ==================== 显示模式 ====================

/******************************************************************
 * 函 数 名 称：getDisplayMode
 * 函 数 说 明：获取当前显示模式
 * 函 数 形 参：无
 * 函 数 返 回：当前显示模式（0-8）
 * 作       者：silly
 * 备       注：互斥锁保护，直接读缓存
 ******************************************************************/
uint8_t MyConfig::getDisplayMode()
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for getDisplayMode");
        return 0; // 返回默认值 TIME
    }

    uint8_t value = cache.display_mode;
    xSemaphoreGive(mutex);

    return value;
}

/******************************************************************
 * 函 数 名 称：setDisplayMode
 * 函 数 说 明：设置当前显示模式
 * 函 数 形 参：mode - 显示模式（0-8）, save - 是否保存到NVS
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，立即更新缓存和NVS，带参数验证
 ******************************************************************/
bool MyConfig::setDisplayMode(uint8_t mode, bool save)
{
    // 参数验证：确保模式值在有效范围内（0-8）
    if (mode > 8)
    {
        ESP_LOGW(TAG, "Invalid display mode value: %d (must be 0-8)", mode);
        return false;
    }

    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for setDisplayMode");
        return false;
    }

    // 更新缓存
    cache.display_mode = mode;
    ESP_LOGI(TAG, "Display mode set to: %d", mode);

    bool result = true;

    // 保存到NVS（如果需要）
    if (save)
    {
        result = MyConfigCore::saveUInt8(NVS_NAMESPACE, KEY_DISPLAY_MODE, mode);
        if (result)
        {
            ESP_LOGD(TAG, "Display mode saved to NVS successfully");
        }
        else
        {
            ESP_LOGW(TAG, "Failed to save display mode to NVS");
        }
    }

    xSemaphoreGive(mutex);
    return result;
}

// ==================== AP热点名称 ====================

/******************************************************************
 * 函 数 名 称：getApName
 * 函 数 说 明：获取AP热点名称
 * 函 数 形 参：buffer - 输出缓冲区, size - 缓冲区大小
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，从缓存读取
 ******************************************************************/
bool MyConfig::getApName(char *buffer, size_t size)
{
    if (buffer == nullptr || size == 0)
    {
        ESP_LOGW(TAG, "Invalid buffer for getApName");
        return false;
    }

    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for getApName");
        return false;
    }

    strncpy(buffer, cache.ap_name, size - 1);
    buffer[size - 1] = '\0';
    xSemaphoreGive(mutex);

    return true;
}

/******************************************************************
 * 函 数 名 称：setApName
 * 函 数 说 明：设置AP热点名称
 * 函 数 形 参：name - AP名称, save - 是否保存到NVS
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，立即更新缓存和NVS
 ******************************************************************/
bool MyConfig::setApName(const char *name, bool save)
{
    if (name == nullptr)
    {
        ESP_LOGW(TAG, "Invalid AP name (null)");
        return false;
    }

    // 参数验证：AP名称长度检查
    size_t len = strlen(name);
    if (len == 0 || len > 32)
    {
        ESP_LOGW(TAG, "Invalid AP name length: %d (must be 1-32)", len);
        return false;
    }

    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for setApName");
        return false;
    }

    // 更新缓存
    strncpy(cache.ap_name, name, sizeof(cache.ap_name) - 1);
    cache.ap_name[sizeof(cache.ap_name) - 1] = '\0';
    ESP_LOGI(TAG, "AP name set to: %s", cache.ap_name);

    bool result = true;

    // 保存到NVS（如果需要）
    if (save)
    {
        result = MyConfigCore::saveString(NVS_NAMESPACE, KEY_AP_NAME, cache.ap_name);
        if (result)
        {
            ESP_LOGD(TAG, "AP name saved to NVS successfully");
        }
        else
        {
            ESP_LOGW(TAG, "Failed to save AP name to NVS");
        }
    }

    xSemaphoreGive(mutex);
    return result;
}

// ==================== AP热点密码 ====================

/******************************************************************
 * 函 数 名 称：getApPassword
 * 函 数 说 明：获取AP热点密码
 * 函 数 形 参：buffer - 输出缓冲区, size - 缓冲区大小
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，从缓存读取
 ******************************************************************/
bool MyConfig::getApPassword(char *buffer, size_t size)
{
    if (buffer == nullptr || size == 0)
    {
        ESP_LOGW(TAG, "Invalid buffer for getApPassword");
        return false;
    }

    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for getApPassword");
        return false;
    }

    strncpy(buffer, cache.ap_password, size - 1);
    buffer[size - 1] = '\0';
    xSemaphoreGive(mutex);

    return true;
}

/******************************************************************
 * 函 数 名 称：setApPassword
 * 函 数 说 明：设置AP热点密码
 * 函 数 形 参：password - AP密码, save - 是否保存到NVS
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，立即更新缓存和NVS
 ******************************************************************/
bool MyConfig::setApPassword(const char *password, bool save)
{
    if (password == nullptr)
    {
        ESP_LOGW(TAG, "Invalid AP password (null)");
        return false;
    }

    // 参数验证：AP密码长度检查（WiFi密码至少8位）
    size_t len = strlen(password);
    if (len < 8 || len > 64)
    {
        ESP_LOGW(TAG, "Invalid AP password length: %d (must be 8-64)", len);
        return false;
    }

    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for setApPassword");
        return false;
    }

    // 更新缓存
    strncpy(cache.ap_password, password, sizeof(cache.ap_password) - 1);
    cache.ap_password[sizeof(cache.ap_password) - 1] = '\0';
    ESP_LOGI(TAG, "AP password set to: ********");

    bool result = true;

    // 保存到NVS（如果需要）
    if (save)
    {
        result = MyConfigCore::saveString(NVS_NAMESPACE, KEY_AP_PASSWORD, cache.ap_password);
        if (result)
        {
            ESP_LOGD(TAG, "AP password saved to NVS successfully");
        }
        else
        {
            ESP_LOGW(TAG, "Failed to save AP password to NVS");
        }
    }

    xSemaphoreGive(mutex);
    return result;
}

/******************************************************************
 * 函 数 名 称：resetAp
 * 函 数 说 明：重置AP热点配置到默认值
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，恢复AP名称和密码到出厂默认值并保存
 ******************************************************************/
bool MyConfig::resetAp()
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex for resetAp");
        return false;
    }

    ESP_LOGI(TAG, "Resetting AP configuration to default...");

    // 重置AP名称到带MAC地址后缀的默认值
    String mac = getMacAddress();                                                // 获取MAC地址（格式：AABBCCDDEEFF）
    String default_ap = String(DEFAULT_AP_NAME_PREFIX) + "_" + mac.substring(8); // 取后4位
    strncpy(cache.ap_name, default_ap.c_str(), sizeof(cache.ap_name) - 1);
    cache.ap_name[sizeof(cache.ap_name) - 1] = '\0';

    // 重置AP密码到默认值
    strncpy(cache.ap_password, DEFAULT_AP_PASSWORD, sizeof(cache.ap_password) - 1);
    cache.ap_password[sizeof(cache.ap_password) - 1] = '\0';

    // 保存到NVS
    bool success = true;
    success &= MyConfigCore::saveString(NVS_NAMESPACE, KEY_AP_NAME, cache.ap_name);
    success &= MyConfigCore::saveString(NVS_NAMESPACE, KEY_AP_PASSWORD, cache.ap_password);

    if (success)
    {
        ESP_LOGD(TAG, "AP configuration reset successfully");
        ESP_LOGD(TAG, "  - AP Name: %s", cache.ap_name);
        ESP_LOGD(TAG, "  - AP Password: %s", cache.ap_password);
    }
    else
    {
        ESP_LOGW(TAG, "Failed to save AP configuration to NVS");
    }

    xSemaphoreGive(mutex);
    return success;
}

// ==================== 批量操作 ====================

/******************************************************************
 * 函 数 名 称：saveAll
 * 函 数 说 明：保存所有配置到NVS
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，批量保存
 ******************************************************************/
bool MyConfig::saveAll()
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex");
        return false;
    }

    ESP_LOGD(TAG, "Saving all configurations...");
    bool success = true;

    // 批量保存所有配置
    success &= MyConfigCore::saveBool(NVS_NAMESPACE, KEY_TIME_FORMAT, cache.time_format);
    success &= MyConfigCore::saveBool(NVS_NAMESPACE, KEY_ALARM_ENABLED, cache.alarm_enabled);
    success &= MyConfigCore::saveBool(NVS_NAMESPACE, KEY_SLEEP_ENABLED, cache.sleep_enabled);
    success &= MyConfigCore::saveUInt8(NVS_NAMESPACE, KEY_DISPLAY_MODE, cache.display_mode);
    success &= MyConfigCore::saveString(NVS_NAMESPACE, KEY_AP_NAME, cache.ap_name);
    success &= MyConfigCore::saveString(NVS_NAMESPACE, KEY_AP_PASSWORD, cache.ap_password);

    if (success)
    {
        ESP_LOGD(TAG, "All configurations saved successfully");
    }
    else
    {
        ESP_LOGW(TAG, "Some configurations failed to save");
    }

    xSemaphoreGive(mutex);
    return success;
}

/******************************************************************
 * 函 数 名 称：resetToDefault
 * 函 数 说 明：恢复出厂设置
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：互斥锁保护，清除NVS并重置缓存
 ******************************************************************/
bool MyConfig::resetToDefault()
{
    if (xSemaphoreTake(mutex, portMAX_DELAY) != pdTRUE)
    {
        ESP_LOGW(TAG, "Failed to acquire mutex");
        return false;
    }

    ESP_LOGD(TAG, "Resetting all configurations to default...");

    if (!MyConfigCore::eraseNamespace(NVS_NAMESPACE))
    {
        ESP_LOGE(TAG, "Failed to reset NVS");
        xSemaphoreGive(mutex);
        return false;
    }

    // 重置缓存为默认值
    cache.time_format = DEFAULT_TIME_FORMAT;
    cache.alarm_enabled = DEFAULT_ALARM_ENABLED;
    cache.sleep_enabled = DEFAULT_SLEEP_ENABLED;
    cache.display_mode = DEFAULT_DISPLAY_MODE;

    // 重置AP名称到带MAC地址后缀的默认值
    String mac = getMacAddress();                                                // 获取MAC地址（格式：AABBCCDDEEFF）
    String default_ap = String(DEFAULT_AP_NAME_PREFIX) + "_" + mac.substring(8); // 取后4位
    strncpy(cache.ap_name, default_ap.c_str(), sizeof(cache.ap_name) - 1);
    cache.ap_name[sizeof(cache.ap_name) - 1] = '\0';

    strncpy(cache.ap_password, DEFAULT_AP_PASSWORD, sizeof(cache.ap_password) - 1);
    cache.ap_password[sizeof(cache.ap_password) - 1] = '\0';

    ESP_LOGD(TAG, "All configurations reset to default successfully");

    xSemaphoreGive(mutex);
    return true;
}

// ==================== 内部辅助函数 ====================

/******************************************************************
 * 函 数 名 称：loadFromNVS
 * 函 数 说 明：从NVS加载所有配置到缓存
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：内部函数，在init()中调用，直接使用MyConfigCore接口
 ******************************************************************/
bool MyConfig::loadFromNVS()
{
    ESP_LOGD(TAG, "Loading configuration from NVS...");

    // 加载时间格式
    cache.time_format = MyConfigCore::loadBool(NVS_NAMESPACE, KEY_TIME_FORMAT, DEFAULT_TIME_FORMAT);
    ESP_LOGD(TAG, "  - time_format: %s", cache.time_format ? "24H" : "12H");

    // 加载闹钟开关
    cache.alarm_enabled = MyConfigCore::loadBool(NVS_NAMESPACE, KEY_ALARM_ENABLED, DEFAULT_ALARM_ENABLED);
    ESP_LOGD(TAG, "  - alarm_enabled: %s", cache.alarm_enabled ? "ON" : "OFF");

    // 加载睡眠开关
    cache.sleep_enabled = MyConfigCore::loadBool(NVS_NAMESPACE, KEY_SLEEP_ENABLED, DEFAULT_SLEEP_ENABLED);
    ESP_LOGD(TAG, "  - sleep_enabled: %s", cache.sleep_enabled ? "ON" : "OFF");

    // 加载显示模式
    cache.display_mode = MyConfigCore::loadUInt8(NVS_NAMESPACE, KEY_DISPLAY_MODE, DEFAULT_DISPLAY_MODE);
    ESP_LOGD(TAG, "  - display_mode: %d", cache.display_mode);

    // 加载AP热点名称 - 使用带MAC地址后缀的默认名称
    String mac = getMacAddress();                                                // 获取MAC地址（格式：AABBCCDDEEFF）
    String default_ap = String(DEFAULT_AP_NAME_PREFIX) + "_" + mac.substring(8); // 取后4位 "IPS_Clock_EEFF"
    MyConfigCore::loadString(NVS_NAMESPACE, KEY_AP_NAME, cache.ap_name, sizeof(cache.ap_name), default_ap.c_str());
    ESP_LOGD(TAG, "  - ap_name: %s (default: %s)", cache.ap_name, default_ap.c_str());

    // 加载AP热点密码
    MyConfigCore::loadString(NVS_NAMESPACE, KEY_AP_PASSWORD, cache.ap_password, sizeof(cache.ap_password), DEFAULT_AP_PASSWORD);
    ESP_LOGD(TAG, "  - ap_password: %s", cache.ap_password);

    ESP_LOGD(TAG, "Configuration loaded successfully");

    return true;
}
