/******************************************************************
 * 文 件 名 称：myconfig_core.cpp
 * 文 件 说 明：配置核心层 - NVS底层操作实现
 * 作       者：silly
 * 备       注：提供类型安全的NVS读写接口实现
 ******************************************************************/

#include "myconfig_core.h"

// 日志标签定义
static const char *TAG = "CONFIG";

/******************************************************************
 * 函 数 名 称：init
 * 函 数 说 明：初始化NVS系统
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：在系统启动时调用一次
 ******************************************************************/
bool MyConfigCore::init()
{

    esp_err_t err = nvs_flash_init();

    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        // NVS分区已满或版本不匹配，擦除后重新初始化
        ESP_LOGW(TAG, "NVS partition issue, erasing...");
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to initialize NVS: %s", esp_err_to_name(err));
        return false;
    }

    return true;
}

/******************************************************************
 * 函 数 名 称：loadBool
 * 函 数 说 明：从NVS加载bool类型配置
 * 函 数 形 参：ns - 命名空间, key - 键名, default_value - 默认值
 * 函 数 返 回：配置值或默认值
 * 作       者：silly
 * 备       注：自动处理错误，返回默认值
 ******************************************************************/
bool MyConfigCore::loadBool(const char *ns, const char *key, bool default_value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READONLY, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGD(TAG, "Failed to open NVS '%s' for reading '%s': %s", ns, key, esp_err_to_name(err));
        return default_value;
    }

    uint8_t value = default_value ? 1 : 0;
    err = nvs_get_u8(handle, key, &value);
    nvs_close(handle);

    if (err == ESP_ERR_NVS_NOT_FOUND)
    {
        ESP_LOGD(TAG, "Key '%s' not found in '%s', using default: %d", key, ns, default_value);
        return default_value;
    }
    else if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to read '%s' from '%s': %s", key, ns, esp_err_to_name(err));
        return default_value;
    }

    return (value != 0);
}

/******************************************************************
 * 函 数 名 称：loadUInt8
 * 函 数 说 明：从NVS加载uint8_t类型配置
 * 函 数 形 参：ns - 命名空间, key - 键名, default_value - 默认值
 * 函 数 返 回：配置值或默认值
 * 作       者：silly
 * 备       注：自动处理错误，返回默认值
 ******************************************************************/
uint8_t MyConfigCore::loadUInt8(const char *ns, const char *key, uint8_t default_value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READONLY, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGD(TAG, "Failed to open NVS '%s' for reading '%s': %s", ns, key, esp_err_to_name(err));
        return default_value;
    }

    uint8_t value = default_value;
    err = nvs_get_u8(handle, key, &value);
    nvs_close(handle);

    if (err == ESP_ERR_NVS_NOT_FOUND)
    {
        ESP_LOGD(TAG, "Key '%s' not found in '%s', using default: %d", key, ns, default_value);
        return default_value;
    }
    else if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to read '%s' from '%s': %s", key, ns, esp_err_to_name(err));
        return default_value;
    }

    return value;
}

/******************************************************************
 * 函 数 名 称：loadUInt16
 * 函 数 说 明：从NVS加载uint16_t类型配置
 * 函 数 形 参：ns - 命名空间, key - 键名, default_value - 默认值
 * 函 数 返 回：配置值或默认值
 * 作       者：silly
 * 备       注：自动处理错误，返回默认值
 ******************************************************************/
uint16_t MyConfigCore::loadUInt16(const char *ns, const char *key, uint16_t default_value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READONLY, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGD(TAG, "Failed to open NVS '%s' for reading '%s': %s", ns, key, esp_err_to_name(err));
        return default_value;
    }

    uint16_t value = default_value;
    err = nvs_get_u16(handle, key, &value);
    nvs_close(handle);

    if (err == ESP_ERR_NVS_NOT_FOUND)
    {
        ESP_LOGD(TAG, "Key '%s' not found in '%s', using default: %d", key, ns, default_value);
        return default_value;
    }
    else if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to read '%s' from '%s': %s", key, ns, esp_err_to_name(err));
        return default_value;
    }

    return value;
}

/******************************************************************
 * 函 数 名 称：loadString
 * 函 数 说 明：从NVS加载字符串配置
 * 函 数 形 参：ns - 命名空间, key - 键名,
 *            buffer - 输出缓冲区, buffer_size - 缓冲区大小
 *            default_value - 默认值
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：失败时buffer会被设置为default_value
 ******************************************************************/
bool MyConfigCore::loadString(const char *ns, const char *key, char *buffer,
                            size_t buffer_size, const char *default_value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READONLY, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGD(TAG, "Failed to open NVS '%s' for reading '%s': %s", ns, key, esp_err_to_name(err));
        strncpy(buffer, default_value, buffer_size - 1);
        buffer[buffer_size - 1] = '\0';
        return false;
    }

    size_t required_size = buffer_size;
    err = nvs_get_str(handle, key, buffer, &required_size);
    nvs_close(handle);

    if (err == ESP_ERR_NVS_NOT_FOUND)
    {
        ESP_LOGD(TAG, "Key '%s' not found in '%s', using default", key, ns);
        strncpy(buffer, default_value, buffer_size - 1);
        buffer[buffer_size - 1] = '\0';
        return false;
    }
    else if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to read '%s' from '%s': %s", key, ns, esp_err_to_name(err));
        strncpy(buffer, default_value, buffer_size - 1);
        buffer[buffer_size - 1] = '\0';
        return false;
    }

    return true;
}

/******************************************************************
 * 函 数 名 称：saveBool
 * 函 数 说 明：保存bool类型配置到NVS
 * 函 数 形 参：ns - 命名空间, key - 键名, value - 值
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动commit，确保持久化
 ******************************************************************/
bool MyConfigCore::saveBool(const char *ns, const char *key, bool value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READWRITE, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to open NVS '%s' for writing '%s': %s", ns, key, esp_err_to_name(err));
        return false;
    }

    uint8_t u8_value = value ? 1 : 0;
    err = nvs_set_u8(handle, key, u8_value);

    if (err == ESP_OK)
    {
        err = nvs_commit(handle);
        if (err != ESP_OK)
        {
            ESP_LOGW(TAG, "Failed to commit '%s' in '%s': %s", key, ns, esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGW(TAG, "Failed to write '%s' to '%s': %s", key, ns, esp_err_to_name(err));
    }

    nvs_close(handle);

    if (err == ESP_OK)
    {
        ESP_LOGD(TAG, "Saved '%s' = %d to '%s'", key, value, ns);
    }

    return (err == ESP_OK);
}

/******************************************************************
 * 函 数 名 称：saveUInt8
 * 函 数 说 明：保存uint8_t类型配置到NVS
 * 函 数 形 参：ns - 命名空间, key - 键名, value - 值
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动commit，确保持久化
 ******************************************************************/
bool MyConfigCore::saveUInt8(const char *ns, const char *key, uint8_t value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READWRITE, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to open NVS '%s' for writing '%s': %s", ns, key, esp_err_to_name(err));
        return false;
    }

    err = nvs_set_u8(handle, key, value);

    if (err == ESP_OK)
    {
        err = nvs_commit(handle);
        if (err != ESP_OK)
        {
            ESP_LOGW(TAG, "Failed to commit '%s' in '%s': %s", key, ns, esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGW(TAG, "Failed to write '%s' to '%s': %s", key, ns, esp_err_to_name(err));
    }

    nvs_close(handle);

    if (err == ESP_OK)
    {
        ESP_LOGD(TAG, "Saved '%s' = %d to '%s'", key, value, ns);
    }

    return (err == ESP_OK);
}

/******************************************************************
 * 函 数 名 称：saveUInt16
 * 函 数 说 明：保存uint16_t类型配置到NVS
 * 函 数 形 参：ns - 命名空间, key - 键名, value - 值
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动commit，确保持久化
 ******************************************************************/
bool MyConfigCore::saveUInt16(const char *ns, const char *key, uint16_t value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READWRITE, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to open NVS '%s' for writing '%s': %s", ns, key, esp_err_to_name(err));
        return false;
    }

    err = nvs_set_u16(handle, key, value);

    if (err == ESP_OK)
    {
        err = nvs_commit(handle);
        if (err != ESP_OK)
        {
            ESP_LOGW(TAG, "Failed to commit '%s' in '%s': %s", key, ns, esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGW(TAG, "Failed to write '%s' to '%s': %s", key, ns, esp_err_to_name(err));
    }

    nvs_close(handle);

    if (err == ESP_OK)
    {
        ESP_LOGD(TAG, "Saved '%s' = %d to '%s'", key, value, ns);
    }

    return (err == ESP_OK);
}

/******************************************************************
 * 函 数 名 称：saveString
 * 函 数 说 明：保存字符串配置到NVS
 * 函 数 形 参：ns - 命名空间, key - 键名, value - 字符串值
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：自动commit，确保持久化
 ******************************************************************/
bool MyConfigCore::saveString(const char *ns, const char *key, const char *value)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READWRITE, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to open NVS '%s' for writing '%s': %s", ns, key, esp_err_to_name(err));
        return false;
    }

    err = nvs_set_str(handle, key, value);

    if (err == ESP_OK)
    {
        err = nvs_commit(handle);
        if (err != ESP_OK)
        {
            ESP_LOGW(TAG, "Failed to commit '%s' in '%s': %s", key, ns, esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGW(TAG, "Failed to write '%s' to '%s': %s", key, ns, esp_err_to_name(err));
    }

    nvs_close(handle);

    if (err == ESP_OK)
    {
        ESP_LOGD(TAG, "Saved '%s' = '%s' to '%s'", key, value, ns);
    }

    return (err == ESP_OK);
}

/******************************************************************
 * 函 数 名 称：eraseKey
 * 函 数 说 明：删除指定的配置项
 * 函 数 形 参：ns - 命名空间, key - 键名
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：删除单个键值对
 ******************************************************************/
bool MyConfigCore::eraseKey(const char *ns, const char *key)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READWRITE, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to open NVS '%s' for erasing '%s': %s", ns, key, esp_err_to_name(err));
        return false;
    }

    err = nvs_erase_key(handle, key);

    if (err == ESP_OK)
    {
        err = nvs_commit(handle);
        if (err != ESP_OK)
        {
            ESP_LOGW(TAG, "Failed to commit erase of '%s' in '%s': %s", key, ns, esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGW(TAG, "Failed to erase '%s' from '%s': %s", key, ns, esp_err_to_name(err));
    }

    nvs_close(handle);

    if (err == ESP_OK)
    {
        ESP_LOGI(TAG, "Erased '%s' from '%s'", key, ns);
    }

    return (err == ESP_OK);
}

/******************************************************************
 * 函 数 名 称：eraseNamespace
 * 函 数 说 明：清除整个命名空间的所有配置
 * 函 数 形 参：ns - 命名空间
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：慎用！会删除该命名空间下的所有数据
 ******************************************************************/
bool MyConfigCore::eraseNamespace(const char *ns)
{
    nvs_handle_t handle;
    esp_err_t err = nvs_open(ns, NVS_READWRITE, &handle);

    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "Failed to open NVS '%s' for erasing: %s", ns, esp_err_to_name(err));
        return false;
    }

    err = nvs_erase_all(handle);

    if (err == ESP_OK)
    {
        err = nvs_commit(handle);
        if (err != ESP_OK)
        {
            ESP_LOGW(TAG, "Failed to commit erase of namespace '%s': %s", ns, esp_err_to_name(err));
        }
    }
    else
    {
        ESP_LOGW(TAG, "Failed to erase namespace '%s': %s", ns, esp_err_to_name(err));
    }

    nvs_close(handle);

    if (err == ESP_OK)
    {
        ESP_LOGI(TAG, "Erased all data from namespace '%s'", ns);
    }

    return (err == ESP_OK);
}
