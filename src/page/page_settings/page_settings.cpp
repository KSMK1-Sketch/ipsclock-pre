/******************************************************************
 * 文 件 名 称：page_settings.cpp
 * 文 件 说 明：设置菜单页面实现（支持按键控制）
 * 作       者：silly
 * 备       注：包含系统设置的所有功能项，支持按键导航和选择
 ******************************************************************/

#include "page_settings.h"

static const char *TAG = "PAGE_SETTINGS";

// 页面静态对象定义 - 按钮对象（仅本文件使用）
static lv_obj_t *setting_btn_1_1 = nullptr; // TIME\nSETTING按钮
static lv_obj_t *setting_btn_2_1 = nullptr; // TIME\nFORMAT按钮
static lv_obj_t *setting_btn_3_1 = nullptr; // ALARM按钮
static lv_obj_t *setting_btn_4_1 = nullptr; // SLEEP按钮
static lv_obj_t *setting_btn_5_1 = nullptr; // WIFI\nHOTSPOT按钮

// 设置控制相关对象定义（仅本文件使用）
static lv_group_t *setting_group = nullptr; // 按键控制组

// 显示标签（仅本文件使用）
static lv_obj_t *time_format_label = nullptr;
static lv_obj_t *alarm_label = nullptr;
static lv_obj_t *sleep_label = nullptr;
static lv_obj_t *wifi_reset_label = nullptr; // WiFi重置标签
static lv_obj_t *wifi_status_label = nullptr;

// 统一样式对象
static lv_style_t style_btn_default;   // 按钮默认样式（背景和阴影透明）
static lv_style_t style_btn_focus;     // 按钮焦点样式（轮廓透明）
static lv_style_t style_label_default; // 标签默认样式（Font30 + 白色 + 居中）
static lv_style_t style_label_small;   // 小标签样式（Font26 + 白色 + 居中）用于设置项显示

static lv_pm_open_options_t options_self = {
    .animation = LV_PM_ANIMA_NONE,
    .target = LV_PM_TARGET_SELF, // 替换当前页面

};

/******************************************************************
 * 函 数 名 称：settings_focused_cb
 * 函 数 说 明：焦点事件回调
 * 函 数 形 参：e - LVGL事件对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：更新光标位置，可切换项标签变橙色
 ******************************************************************/
static void settings_focused_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);

    if (obj == setting_btn_1_1)
    {
        anima_cursor_update_position(0, 20);
    }
    else if (obj == setting_btn_2_1)
    {
        anima_cursor_update_position(0, 260);
        if (time_format_label)
            lv_obj_set_style_text_color(time_format_label, lv_color_hex(0xe99411), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接设置橙色
    }
    else if (obj == setting_btn_3_1)
    {
        anima_cursor_update_position(0, 500);
        if (alarm_label)
            lv_obj_set_style_text_color(alarm_label, lv_color_hex(0xe99411), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接设置橙色
    }
    else if (obj == setting_btn_4_1)
    {
        anima_cursor_update_position(0, 740);
        if (sleep_label)
            lv_obj_set_style_text_color(sleep_label, lv_color_hex(0xe99411), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接设置橙色
    }
    else if (obj == setting_btn_5_1)
    {
        anima_cursor_update_position(0, 980);
        if (wifi_reset_label)
            lv_obj_set_style_text_color(wifi_reset_label, lv_color_hex(0xe99411), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接设置橙色
    }
}

/******************************************************************
 * 函 数 名 称：settings_defocused_cb
 * 函 数 说 明：失焦事件回调
 * 函 数 形 参：e - LVGL事件对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：可切换项标签恢复白色
 ******************************************************************/
static void settings_defocused_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);

    if (obj == setting_btn_2_1)
    {
        if (time_format_label)
            lv_obj_set_style_text_color(time_format_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接恢复白色
    }
    else if (obj == setting_btn_3_1)
    {
        if (alarm_label)
            lv_obj_set_style_text_color(alarm_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接恢复白色
    }
    else if (obj == setting_btn_4_1)
    {
        if (sleep_label)
            lv_obj_set_style_text_color(sleep_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接恢复白色
    }
    else if (obj == setting_btn_5_1)
    {
        if (wifi_reset_label)
            lv_obj_set_style_text_color(wifi_reset_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT); // 直接恢复白色
    }
}

/******************************************************************
 * 函 数 名 称：settings_key_cb
 * 函 数 说 明：按键事件回调
 * 函 数 形 参：e - LVGL事件对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：处理方向键导航和ENTER切换
 ******************************************************************/
static void settings_key_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);
    uint32_t key = lv_event_get_key(e);

    switch (key)
    {
    case LV_KEY_ESC: // BACK 键 - 返回
        ESP_LOGD(TAG, "BACK → mode page");
        lv_pm_open_page(2, &options_self);
        break;

    case LV_KEY_LEFT: // LEFT 键 - 上一项
        lv_group_focus_prev(setting_group);
        break;

    case LV_KEY_RIGHT: // RIGHT 键 - 下一项
        lv_group_focus_next(setting_group);
        break;

    case LV_KEY_ENTER: // ENTER 键 - 切换设置
        if (obj == setting_btn_1_1)
        {
            ESP_LOGD(TAG, "TIME SETTING → time setting page");
            lv_pm_open_page(3, &options_self);
        }
        else if (obj == setting_btn_2_1)
        {
            ESP_LOGD(TAG, "TIME FORMAT toggle");
            action_toggle_time_format(time_format_label);
        }
        else if (obj == setting_btn_3_1)
        {
            ESP_LOGD(TAG, "ALARM toggle");
            action_toggle_alarm(alarm_label);
        }
        else if (obj == setting_btn_4_1)
        {
            ESP_LOGD(TAG, "SLEEP toggle");
            action_toggle_sleep(sleep_label);
        }
        else if (obj == setting_btn_5_1)
        {
            ESP_LOGD(TAG, "WiFi RESET");
            action_reset_wifi(wifi_reset_label);
        }
        break;

    default:
        break;
    }
}

/******************************************************************
 * 函 数 名 称：page_settings_onLoad
 * 函 数 说 明：设置菜单页面加载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：创建所有设置按钮，设置按键控制
 ******************************************************************/
void page_settings_onLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: settings page onLoad");

    // 设置页面样式：黑色背景
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(page, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(page, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // 初始化按钮默认样式
    lv_style_init(&style_btn_default);
    lv_style_set_bg_opa(&style_btn_default, 0);     // 背景透明
    lv_style_set_shadow_opa(&style_btn_default, 0); // 阴影透明

    // 初始化按钮焦点样式（焦点状态）
    lv_style_init(&style_btn_focus);
    lv_style_set_outline_opa(&style_btn_focus, 0); // 轮廓透明

    // 初始化默认标签样式（Font30）
    lv_style_init(&style_label_default);
    lv_style_set_text_font(&style_label_default, &ui_font_Font30);         // Font30字体
    lv_style_set_text_color(&style_label_default, lv_color_hex(0xFFFFFF)); // 白色文字
    lv_style_set_text_align(&style_label_default, LV_TEXT_ALIGN_CENTER);   // 居中对齐

    // 初始化小标签样式（用于设置项显示）
    lv_style_init(&style_label_small);
    lv_style_set_text_font(&style_label_small, &ui_font_Font26);         // Font26字体（较小）
    lv_style_set_text_color(&style_label_small, lv_color_hex(0xFFFFFF)); // 白色文字
    lv_style_set_text_align(&style_label_small, LV_TEXT_ALIGN_CENTER);   // 居中对齐

    // 创建按键控制组
    setting_group = lv_group_create();
    lv_group_set_default(setting_group);

    // 获取输入设备并绑定到组
    lv_indev_set_group(MyLVGL::get_input_device(), setting_group);

    // 显示光标
    anima_cursor_create(0, 20);

    {
        // 创建设置按钮 - TIME\nSETTING（Y=60）
        setting_btn_1_1 = lv_btn_create(page);
        lv_obj_add_event_cb(setting_btn_1_1, settings_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_1_1, settings_defocused_cb, LV_EVENT_DEFOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_1_1, settings_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(setting_btn_1_1, LV_ALIGN_TOP_MID, 0, 60);
        lv_obj_set_size(setting_btn_1_1, 120, 60);
        lv_obj_add_style(setting_btn_1_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(setting_btn_1_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        lv_obj_t *label1_1 = lv_label_create(setting_btn_1_1);
        lv_label_set_text(label1_1, "TIME\nSETTING");
        lv_obj_add_style(label1_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(label1_1);

        // 创建次级菜单图标（在 TIME SETTING 按钮下方）
        lv_obj_t *submenu_icon = lv_img_create(page);
        lv_img_set_src(submenu_icon, &ui_img_253972041);           // 设置图片源
        lv_obj_align(submenu_icon, LV_ALIGN_BOTTOM_MID, 0, -1215); // Y = 240*5+15 (按钮位置+按钮高度+间距)

        // 创建设置按钮 - TIME\nFORMAT（Y=300）
        setting_btn_2_1 = lv_btn_create(page);
        lv_obj_add_event_cb(setting_btn_2_1, settings_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_2_1, settings_defocused_cb, LV_EVENT_DEFOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_2_1, settings_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(setting_btn_2_1, LV_ALIGN_TOP_MID, 0, 300);
        lv_obj_set_size(setting_btn_2_1, 120, 60);
        lv_obj_add_style(setting_btn_2_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(setting_btn_2_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        lv_obj_t *label2_1 = lv_label_create(setting_btn_2_1);
        lv_label_set_text(label2_1, "TIME\nFORMAT");
        lv_obj_add_style(label2_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(label2_1);

        // 创建时间格式显示标签（在 TIME FORMAT 按钮下方）
        time_format_label = lv_label_create(page);
        lv_obj_align(time_format_label, LV_ALIGN_TOP_MID, 0, 385);                                // Y = 300 + 85
        lv_obj_add_style(time_format_label, &style_label_small, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用26号字体样式
        lv_label_set_text(time_format_label, "");                                                 // 初始化为空
        action_update_time_format(time_format_label);                                             // 从MyConfig读取并更新显示

        // 创建设置按钮 - ALARM（Y=540）
        setting_btn_3_1 = lv_btn_create(page);
        lv_obj_add_event_cb(setting_btn_3_1, settings_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_3_1, settings_defocused_cb, LV_EVENT_DEFOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_3_1, settings_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(setting_btn_3_1, LV_ALIGN_TOP_MID, 0, 540);
        lv_obj_set_size(setting_btn_3_1, 120, 40);
        lv_obj_add_style(setting_btn_3_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(setting_btn_3_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        lv_obj_t *label3_1 = lv_label_create(setting_btn_3_1);
        lv_label_set_text(label3_1, "ALARM");
        lv_obj_add_style(label3_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(label3_1);

        // 创建 ALARM 状态显示标签（在 ALARM 按钮下方）
        alarm_label = lv_label_create(page);
        lv_obj_align(alarm_label, LV_ALIGN_TOP_MID, 0, 625);                                // Y = 540 + 85
        lv_obj_add_style(alarm_label, &style_label_small, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用26号字体样式
        lv_label_set_text(alarm_label, "");                                                 // 初始化为空
        action_update_alarm(alarm_label);                                                   // 从MyConfig读取并更新显示

        // 创建设置按钮 - SLEEP（Y=780）
        setting_btn_4_1 = lv_btn_create(page);
        lv_obj_add_event_cb(setting_btn_4_1, settings_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_4_1, settings_defocused_cb, LV_EVENT_DEFOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_4_1, settings_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(setting_btn_4_1, LV_ALIGN_TOP_MID, 0, 780);
        lv_obj_set_size(setting_btn_4_1, 120, 40);
        lv_obj_add_style(setting_btn_4_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(setting_btn_4_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        lv_obj_t *label4_1 = lv_label_create(setting_btn_4_1);
        lv_label_set_text(label4_1, "SLEEP");
        lv_obj_add_style(label4_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(label4_1);

        // 创建 SLEEP 状态显示标签（在 SLEEP 按钮下方）
        sleep_label = lv_label_create(page);
        lv_obj_align(sleep_label, LV_ALIGN_TOP_MID, 0, 865);                                // Y = 780 + 85
        lv_obj_add_style(sleep_label, &style_label_small, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用26号字体样式
        lv_label_set_text(sleep_label, "");                                                 // 初始化为空
        action_update_sleep(sleep_label);                                                   // 从MyConfig读取并更新显示

        // 创建设置按钮 - WIFI\nHOTSPOT（Y=1020）
        setting_btn_5_1 = lv_btn_create(page);
        lv_obj_add_event_cb(setting_btn_5_1, settings_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_5_1, settings_defocused_cb, LV_EVENT_DEFOCUSED, NULL);
        lv_obj_add_event_cb(setting_btn_5_1, settings_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(setting_btn_5_1, LV_ALIGN_TOP_MID, 0, 1020);
        lv_obj_set_size(setting_btn_5_1, 120, 60);
        lv_obj_add_style(setting_btn_5_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(setting_btn_5_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        lv_obj_t *label5_1 = lv_label_create(setting_btn_5_1);
        lv_label_set_text(label5_1, "WIFI\nHOTSPOT");
        lv_obj_add_style(label5_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(label5_1);

        // 创建 WiFi 重置标签（在 WIFI HOTSPOT 按钮下方）
        wifi_reset_label = lv_label_create(page);
        lv_obj_align(wifi_reset_label, LV_ALIGN_TOP_MID, 0, 1105);                               // Y = 1020 + 85
        lv_obj_add_style(wifi_reset_label, &style_label_small, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用26号字体样式
        lv_label_set_text(wifi_reset_label, "RESET");                                            // 显示RESET

        // 创建 WIFI STATUS 标题标签（Y=1260）- 纯展示，无按钮功能
        lv_obj_t *label6_1 = lv_label_create(page);
        lv_label_set_text(label6_1, "WIFI\nSTATUS");
        lv_obj_add_style(label6_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_align(label6_1, LV_ALIGN_TOP_MID, 0, 1260);

        // 创建 WiFi 状态显示标签（在 WIFI STATUS 标题下方）
        wifi_status_label = lv_label_create(page);
        lv_obj_align(wifi_status_label, LV_ALIGN_TOP_MID, 0, 1345);                               // Y = 1260 + 85
        lv_obj_add_style(wifi_status_label, &style_label_small, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用26号字体样式
        lv_label_set_text(wifi_status_label, "");                                                 // 初始化为空
        action_update_wifi_status(wifi_status_label);                                             // 从MyWiFi读取并更新显示
    }
    // 将所有按钮添加到控制组中
    lv_group_add_obj(setting_group, setting_btn_1_1);
    lv_group_add_obj(setting_group, setting_btn_2_1);
    lv_group_add_obj(setting_group, setting_btn_3_1);
    lv_group_add_obj(setting_group, setting_btn_4_1);
    lv_group_add_obj(setting_group, setting_btn_5_1);

    lv_group_focus_obj(setting_btn_1_1); // 初始焦点设置到第一个按钮
}

/******************************************************************
 * 函 数 名 称：page_settings_unLoad
 * 函 数 说 明：设置菜单页面卸载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：LVGL对象会自动释放，这里只处理额外的资源
 ******************************************************************/
void page_settings_unLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: settings page unLoad");

    anima_cursor_delete();

    // 清理group资源
    lv_group_del(setting_group);

    // 重置样式对象
    lv_style_reset(&style_btn_default);
    lv_style_reset(&style_btn_focus);
    lv_style_reset(&style_label_default);
    lv_style_reset(&style_label_small);

    // 重置全局指针
    setting_group = nullptr;
    setting_btn_1_1 = nullptr;
    setting_btn_2_1 = nullptr;
    setting_btn_3_1 = nullptr;
    setting_btn_4_1 = nullptr;
    setting_btn_5_1 = nullptr;
    time_format_label = nullptr;
    alarm_label = nullptr;
    sleep_label = nullptr;
    wifi_reset_label = nullptr;
    wifi_status_label = nullptr;
}
