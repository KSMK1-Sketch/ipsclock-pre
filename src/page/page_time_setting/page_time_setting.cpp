/******************************************************************
 * 文 件 名 称：page_time_setting.cpp
 * 文 件 说 明：时间设置页面实现
 * 作       者：silly
 * 备       注：设置年月日时分秒
 ******************************************************************/

#include "page_time_setting.h"

static const char *TAG = "PAGE_TIME_SETTING";

// 页面静态对象定义 - 按钮对象（仅本文件使用）
static lv_obj_t *time_btn_1 = nullptr; // YEAR按钮
static lv_obj_t *time_btn_2 = nullptr; // MONTH按钮
static lv_obj_t *time_btn_3 = nullptr; // DAY按钮
static lv_obj_t *time_btn_4 = nullptr; // HOUR按钮
static lv_obj_t *time_btn_5 = nullptr; // MINUTE按钮
static lv_obj_t *time_btn_6 = nullptr; // SECOND按钮

// 数字标签对象（仅本文件使用，作为按钮的子对象）
static lv_obj_t *year_label = nullptr;
static lv_obj_t *month_label = nullptr;
static lv_obj_t *day_label = nullptr;
static lv_obj_t *hour_label = nullptr;
static lv_obj_t *minute_label = nullptr;
static lv_obj_t *second_label = nullptr;

// 时间设置控制相关对象（仅本文件使用）
static lv_group_t *time_setting_group = nullptr; // 按键控制组

// 统一样式对象
static lv_style_t style_btn_default;   // 按钮默认样式（背景和阴影透明）
static lv_style_t style_btn_focus;     // 按钮焦点样式（橙色圆形背景）
static lv_style_t style_label_default; // 标签默认样式（Font30 + 白色 + 居中）
static lv_style_t style_label_large;   // 标签大号样式（Font42 + 白色 + 居中）

static lv_pm_open_options_t options_self = {
    .animation = LV_PM_ANIMA_NONE,
    .target = LV_PM_TARGET_SELF, // 替换当前页面
};

/******************************************************************
 * 函 数 名 称：timesetting_key_cb
 * 函 数 说 明：按键事件回调
 * 函 数 形 参：e - LVGL事件对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：处理方向键导航和ENTER调整（焦点高亮由LVGL状态系统自动处理）
 ******************************************************************/
static void timesetting_key_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);
    uint32_t key = lv_event_get_key(e);

    switch (key)
    {
    case LV_KEY_ESC: // BACK 键 - 返回设置页面
        ESP_LOGD(TAG, "BACK → settings page");
        lv_pm_open_page(1, &options_self);
        break;

    case LV_KEY_LEFT: // LEFT 键 - 上一项
        lv_group_focus_prev(time_setting_group);
        break;

    case LV_KEY_RIGHT: // RIGHT 键 - 下一项
        lv_group_focus_next(time_setting_group);
        break;

    case LV_KEY_ENTER: // ENTER 键 - 调整时间
        if (obj == time_btn_1)
        {
            ESP_LOGD(TAG, "YEAR adjust");
            // TODO: 实现年份调整逻辑
        }
        else if (obj == time_btn_2)
        {
            ESP_LOGD(TAG, "MONTH adjust");
            // TODO: 实现月份调整逻辑
        }
        else if (obj == time_btn_3)
        {
            ESP_LOGD(TAG, "DAY adjust");
            // TODO: 实现日期调整逻辑
        }
        else if (obj == time_btn_4)
        {
            ESP_LOGD(TAG, "HOUR adjust");
            // TODO: 实现小时调整逻辑
        }
        else if (obj == time_btn_5)
        {
            ESP_LOGD(TAG, "MINUTE adjust");
            // TODO: 实现分钟调整逻辑
        }
        else if (obj == time_btn_6)
        {
            ESP_LOGD(TAG, "SECOND adjust");
            // TODO: 实现秒调整逻辑
        }
        break;

    default:
        break;
    }
}

/******************************************************************
 * 函 数 名 称：page_time_setting_onLoad
 * 函 数 说 明：时间设置页面加载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：创建年月日时分秒设置按钮
 ******************************************************************/
void page_time_setting_onLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: time setting page onLoad");

    // 设置页面样式：黑色背景
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(page, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(page, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // 初始化按钮默认样式
    lv_style_init(&style_btn_default);
    lv_style_set_bg_color(&style_btn_default, lv_color_hex(0x000000)); // 黑色背景
    lv_style_set_bg_opa(&style_btn_default, 0);                        // 背景透明
    lv_style_set_radius(&style_btn_default, LV_RADIUS_CIRCLE);         // 圆形
    lv_style_set_shadow_opa(&style_btn_default, 0);                    // 阴影透明

    // 初始化按钮焦点样式（橙色圆形背景）
    lv_style_init(&style_btn_focus);
    lv_style_set_bg_color(&style_btn_focus, lv_color_hex(0xe99411)); // 橙色背景
    lv_style_set_bg_opa(&style_btn_focus, 255);                      // 不透明
    lv_style_set_radius(&style_btn_focus, LV_RADIUS_CIRCLE);         // 圆形
    lv_style_set_outline_opa(&style_btn_focus, 0);                   // 轮廓透明

    // 初始化默认标签样式（Font30）
    lv_style_init(&style_label_default);
    lv_style_set_text_font(&style_label_default, &ui_font_Font30);         // Font30字体
    lv_style_set_text_color(&style_label_default, lv_color_hex(0xFFFFFF)); // 白色文字
    lv_style_set_text_align(&style_label_default, LV_TEXT_ALIGN_CENTER);   // 居中对齐

    // 初始化大号标签样式（Font42）
    lv_style_init(&style_label_large);
    lv_style_set_text_font(&style_label_large, &ui_font_Font42);         // Font42字体
    lv_style_set_text_color(&style_label_large, lv_color_hex(0xFFFFFF)); // 白色文字
    lv_style_set_text_align(&style_label_large, LV_TEXT_ALIGN_CENTER);   // 居中对齐

    // 创建按键控制组
    time_setting_group = lv_group_create();
    lv_group_set_default(time_setting_group);

    // 获取输入设备并绑定到组
    lv_indev_set_group(MyLVGL::get_input_device(), time_setting_group);

    {
        // 创建提示标签 - YEAR
        lv_obj_t *hint_label_1 = lv_label_create(page);
        lv_label_set_text(hint_label_1, "YEAR");
        lv_obj_add_style(hint_label_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_align(hint_label_1, LV_ALIGN_TOP_MID, 0, 30);

        // 创建按钮 - 包含年份数字（Y=100）
        time_btn_1 = lv_btn_create(page);
        lv_obj_add_event_cb(time_btn_1, timesetting_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(time_btn_1, LV_ALIGN_TOP_MID, 0, 100);
        lv_obj_set_size(time_btn_1, 90, 90);
        lv_obj_add_style(time_btn_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(time_btn_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 年份数字标签
        year_label = lv_label_create(time_btn_1);
        lv_label_set_text(year_label, "2024");
        lv_obj_add_style(year_label, &style_label_large, LV_PART_MAIN | LV_STATE_DEFAULT); // 使用大号字体
        lv_obj_center(year_label);

        // 创建提示标签 - MONTH
        lv_obj_t *hint_label_2 = lv_label_create(page);
        lv_label_set_text(hint_label_2, "MONTH");
        lv_obj_add_style(hint_label_2, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_align(hint_label_2, LV_ALIGN_TOP_MID, 0, 270);

        // 创建按钮 - 包含月份数字（Y=340）
        time_btn_2 = lv_btn_create(page);
        lv_obj_add_event_cb(time_btn_2, timesetting_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(time_btn_2, LV_ALIGN_TOP_MID, 0, 340);
        lv_obj_set_size(time_btn_2, 90, 90);
        lv_obj_add_style(time_btn_2, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(time_btn_2, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 月份数字标签
        month_label = lv_label_create(time_btn_2);
        lv_label_set_text(month_label, "01");
        lv_obj_add_style(month_label, &style_label_large, LV_PART_MAIN | LV_STATE_DEFAULT); // 使用大号字体
        lv_obj_center(month_label);

        // 创建提示标签 - DAY
        lv_obj_t *hint_label_3 = lv_label_create(page);
        lv_label_set_text(hint_label_3, "DAY");
        lv_obj_add_style(hint_label_3, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_align(hint_label_3, LV_ALIGN_TOP_MID, 0, 510);

        // 创建按钮 - 包含日期数字（Y=580）
        time_btn_3 = lv_btn_create(page);
        lv_obj_add_event_cb(time_btn_3, timesetting_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(time_btn_3, LV_ALIGN_TOP_MID, 0, 580);
        lv_obj_set_size(time_btn_3, 90, 90);
        lv_obj_add_style(time_btn_3, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(time_btn_3, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 日期数字标签
        day_label = lv_label_create(time_btn_3);
        lv_label_set_text(day_label, "01");
        lv_obj_add_style(day_label, &style_label_large, LV_PART_MAIN | LV_STATE_DEFAULT); // 使用大号字体
        lv_obj_center(day_label);

        // 创建提示标签 - HOUR
        lv_obj_t *hint_label_4 = lv_label_create(page);
        lv_label_set_text(hint_label_4, "HOUR");
        lv_obj_add_style(hint_label_4, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_align(hint_label_4, LV_ALIGN_TOP_MID, 0, 750);

        // 创建按钮 - 包含小时数字（Y=820）
        time_btn_4 = lv_btn_create(page);
        lv_obj_add_event_cb(time_btn_4, timesetting_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(time_btn_4, LV_ALIGN_TOP_MID, 0, 820);
        lv_obj_set_size(time_btn_4, 90, 90);
        lv_obj_add_style(time_btn_4, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(time_btn_4, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 小时数字标签
        hour_label = lv_label_create(time_btn_4);
        lv_label_set_text(hour_label, "00");
        lv_obj_add_style(hour_label, &style_label_large, LV_PART_MAIN | LV_STATE_DEFAULT); // 使用大号字体
        lv_obj_center(hour_label);

        // 创建提示标签 - MINUTE
        lv_obj_t *hint_label_5 = lv_label_create(page);
        lv_label_set_text(hint_label_5, "MINUTE");
        lv_obj_add_style(hint_label_5, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_align(hint_label_5, LV_ALIGN_TOP_MID, 0, 990);

        // 创建按钮 - 包含分钟数字（Y=1060）
        time_btn_5 = lv_btn_create(page);
        lv_obj_add_event_cb(time_btn_5, timesetting_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(time_btn_5, LV_ALIGN_TOP_MID, 0, 1060);
        lv_obj_set_size(time_btn_5, 90, 90);
        lv_obj_add_style(time_btn_5, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(time_btn_5, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 分钟数字标签
        minute_label = lv_label_create(time_btn_5);
        lv_label_set_text(minute_label, "00");
        lv_obj_add_style(minute_label, &style_label_large, LV_PART_MAIN | LV_STATE_DEFAULT); // 使用大号字体
        lv_obj_center(minute_label);

        // 创建提示标签 - SECOND
        lv_obj_t *hint_label_6 = lv_label_create(page);
        lv_label_set_text(hint_label_6, "SECOND");
        lv_obj_add_style(hint_label_6, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_align(hint_label_6, LV_ALIGN_TOP_MID, 0, 1230);

        // 创建按钮 - 包含秒数字（Y=1300）
        time_btn_6 = lv_btn_create(page);
        lv_obj_add_event_cb(time_btn_6, timesetting_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(time_btn_6, LV_ALIGN_TOP_MID, 0, 1300);
        lv_obj_set_size(time_btn_6, 90, 90);
        lv_obj_add_style(time_btn_6, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(time_btn_6, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 秒数字标签
        second_label = lv_label_create(time_btn_6);
        lv_label_set_text(second_label, "00");
        lv_obj_add_style(second_label, &style_label_large, LV_PART_MAIN | LV_STATE_DEFAULT); // 使用大号字体
        lv_obj_center(second_label);
    }

    // 将所有按钮添加到控制组中
    lv_group_add_obj(time_setting_group, time_btn_1);
    lv_group_add_obj(time_setting_group, time_btn_2);
    lv_group_add_obj(time_setting_group, time_btn_3);
    lv_group_add_obj(time_setting_group, time_btn_4);
    lv_group_add_obj(time_setting_group, time_btn_5);
    lv_group_add_obj(time_setting_group, time_btn_6);

    lv_group_focus_obj(time_btn_1); // 初始焦点设置到第一个按钮
}

/******************************************************************
 * 函 数 名 称：page_time_setting_unLoad
 * 函 数 说 明：时间设置页面卸载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：LVGL对象会自动释放，这里只处理额外的资源
 ******************************************************************/
void page_time_setting_unLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: time setting page unLoad");

    // 清理group资源
    lv_group_del(time_setting_group);

    // 重置样式对象
    lv_style_reset(&style_btn_default);
    lv_style_reset(&style_btn_focus);
    lv_style_reset(&style_label_default);
    lv_style_reset(&style_label_large);

    // 重置全局指针
    time_setting_group = nullptr;
    time_btn_1 = nullptr;
    time_btn_2 = nullptr;
    time_btn_3 = nullptr;
    time_btn_4 = nullptr;
    time_btn_5 = nullptr;
    time_btn_6 = nullptr;
    year_label = nullptr;
    month_label = nullptr;
    day_label = nullptr;
    hour_label = nullptr;
    minute_label = nullptr;
    second_label = nullptr;
}
