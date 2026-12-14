/******************************************************************
 * 文 件 名 称：page_settings_action.cpp
 * 文 件 说 明：设置页面 - 动作处理器实现
 * 作       者：silly
 * 备       注：管理各个设置项的交互动作和显示更新
 ******************************************************************/

#include "page_settings_action.h"

static const char *TAG = "SETTINGS_CTRL";

// ==================== 时间格式 ====================

void action_update_time_format(lv_obj_t *label)
{
    if (label == nullptr)
        return;

    bool is24h = MyConfig::getTimeFormat();
    lv_label_set_text(label, is24h ? "24H" : "12H");
    ESP_LOGD(TAG, "Time format updated: %s", is24h ? "24H" : "12H");
}

void action_toggle_time_format(lv_obj_t *label)
{
    bool current = MyConfig::getTimeFormat();
    MyConfig::setTimeFormat(!current);
    action_update_time_format(label);
    ESP_LOGD(TAG, "Time format toggled: %s -> %s",
             current ? "24H" : "12H",
             MyConfig::getTimeFormat() ? "24H" : "12H");
}

// ==================== 闹钟开关 ====================

void action_update_alarm(lv_obj_t *label)
{
    if (label == nullptr)
        return;

    bool enabled = MyConfig::getAlarmEnabled();
    lv_label_set_text(label, enabled ? "ON" : "OFF");
    ESP_LOGD(TAG, "Alarm status updated: %s", enabled ? "ON" : "OFF");
}

void action_toggle_alarm(lv_obj_t *label)
{
    bool current = MyConfig::getAlarmEnabled();
    MyConfig::setAlarmEnabled(!current);
    action_update_alarm(label);
    ESP_LOGD(TAG, "Alarm toggled: %s -> %s",
             current ? "ON" : "OFF",
             MyConfig::getAlarmEnabled() ? "ON" : "OFF");
}

// ==================== 睡眠开关 ====================

void action_update_sleep(lv_obj_t *label)
{
    if (label == nullptr)
        return;

    bool enabled = MyConfig::getSleepEnabled();
    lv_label_set_text(label, enabled ? "ON" : "OFF");
    ESP_LOGD(TAG, "Sleep status updated: %s", enabled ? "ON" : "OFF");
}

void action_toggle_sleep(lv_obj_t *label)
{
    bool current = MyConfig::getSleepEnabled();
    MyConfig::setSleepEnabled(!current);
    action_update_sleep(label);
    ESP_LOGD(TAG, "Sleep toggled: %s -> %s",
             current ? "ON" : "OFF",
             MyConfig::getSleepEnabled() ? "ON" : "OFF");
}

// ==================== WiFi状态 ====================

/******************************************************************
 * 函 数 名 称：action_update_wifi_status
 * 函 数 说 明：更新WiFi连接状态显示
 * 函 数 形 参：label - 状态显示标签
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：根据WiFi连接状态显示IP地址或未连接提示
 ******************************************************************/
void action_update_wifi_status(lv_obj_t *label)
{
    if (label == nullptr)
        return;

    // 检查WiFi连接状态
    if (MyWiFi::is_connected())
    {
        // 已连接 - 显示IP地址
        IPAddress ip = MyWiFi::get_ip();
        char ip_str[16];
        snprintf(ip_str, sizeof(ip_str), "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
        lv_label_set_text(label, ip_str);
        ESP_LOGD(TAG, "WiFi status updated: Connected, IP: %s", ip_str);
    }
    else
    {
        // 未连接 - 显示未连接状态
        lv_label_set_text(label, "NOT\nCONNECTED");
        ESP_LOGD(TAG, "WiFi status updated: Not Connected");
    }
}

// ==================== WiFi重置 ====================

/******************************************************************
 * 函 数 名 称：wifi_reset_timer_callback
 * 函 数 说 明：WiFi重置延迟定时器回调函数
 * 函 数 形 参：timer - LVGL定时器指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：定时器触发后更新标签显示为"RESET"并删除定时器
 ******************************************************************/
static void wifi_reset_timer_callback(lv_timer_t *timer)
{
    // 从定时器的user_data中获取label指针
    lv_obj_t *label = (lv_obj_t *)timer->user_data;
    // 停止ap热点
    MyWiFi::stop_ap();
    delay(500);
    // 重置AP配置到默认值
    MyConfig::resetAp();
    delay(1000);
    // 启动ap热点
    MyWiFi::start_ap();
    delay(1000);

    if (label != nullptr)
    {
        // 显示重置完成
        lv_label_set_text(label, "RESET");
        ESP_LOGI(TAG, "WiFi reset completed");
    }
    // 删除单次定时器（释放资源）
    lv_timer_del(timer);
}

/******************************************************************
 * 函 数 名 称：action_reset_wifi
 * 函 数 说 明：重置WiFi配置（清除保存的凭证和重置AP配置）
 * 函 数 形 参：label - 状态显示标签
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：使用LVGL定时器实现非阻塞延迟，不影响界面刷新和事件响应
 ******************************************************************/
void action_reset_wifi(lv_obj_t *label)
{
    if (label == nullptr)
        return;

    ESP_LOGI(TAG, "WiFi reset requested");

    // 显示重置中状态
    lv_label_set_text(label, "RESETTING");

    // 创建LVGL单次定时器，5秒后更新显示为"RESET"
    lv_timer_t *timer = lv_timer_create(wifi_reset_timer_callback, 1000, label);
    // lv_timer_set_repeat_count(timer, 1); // 设置为单次执行
}
