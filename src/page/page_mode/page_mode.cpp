/******************************************************************
 * 文 件 名 称：page_mode.cpp
 * 文 件 说 明：模式页面实现（功能运行页面）
 * 作       者：silly
 * 备       注：显示当前运行模式的功能界面，支持按键导航
 ******************************************************************/

#include "page_mode.h"

static const char *TAG = "PAGE_MODE";

// 页面静态对象定义（仅本文件使用）
static lv_obj_t *key_receiver = nullptr; // 不可见的按键接收器

// 模式控制相关对象定义（仅本文件使用）
static lv_group_t *page_mode_group = nullptr; // 按键控制组

static lv_pm_open_options_t options_self = {
    .animation = LV_PM_ANIMA_NONE,
    .target = LV_PM_TARGET_SELF, // 替换当前页面

};
/******************************************************************
 * 函 数 名 称：mode_key_cb
 * 函 数 说 明：按键事件回调
 * 函 数 形 参：e - LVGL事件对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：LEFT进入menu，ENTER进入settings
 ******************************************************************/
static void mode_key_cb(lv_event_t *e)
{
    uint32_t key = lv_event_get_key(e);

    switch (key)
    {
    case LV_KEY_LEFT: // LEFT 键 - Menu页面
        ESP_LOGD(TAG, "LEFT → menu page");
        lv_pm_open_page(0, &options_self);
        break;

    case LV_KEY_ENTER: // ENTER 键 - Settings页面
        ESP_LOGD(TAG, "ENTER → settings page");
        lv_pm_open_page(1, &options_self);
        break;

    case LV_KEY_RIGHT: // RIGHT 键
        ESP_LOGD(TAG, "RIGHT key");
        // TODO: 可以添加其他功能
        break;

    case LV_KEY_ESC: // BACK 键
        ESP_LOGD(TAG, "BACK key (top level)");
        break;

    default:
        break;
    }
}

/******************************************************************
 * 函 数 名 称：page_mode_onLoad
 * 函 数 说 明：模式页面加载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：创建当前模式的功能界面，LEFT进入menu，ENTER进入settings
 ******************************************************************/
void page_mode_onLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: mode page onLoad");

    // 设置页面样式：黑色背景
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(page, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(page, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    // 创建按键控制组
    page_mode_group = lv_group_create();
    lv_group_set_default(page_mode_group);

    // 获取输入设备并绑定到组
    lv_indev_set_group(MyLVGL::get_input_device(), page_mode_group);

    // 创建不可见的按键接收器（用于接收按键事件）
    key_receiver = lv_obj_create(page);
    lv_obj_set_size(key_receiver, 0, 0);               // 最小尺寸
    lv_obj_add_flag(key_receiver, LV_OBJ_FLAG_HIDDEN); // 隐藏
    lv_obj_add_event_cb(key_receiver, mode_key_cb, LV_EVENT_KEY, NULL);

    // 将按键接收器添加到 group（用于接收按键）
    lv_group_add_obj(page_mode_group, key_receiver);
    lv_group_focus_obj(key_receiver);

    // ================= 以下是实际功能显示内容 =================

    // TODO: 在这里添加更多功能显示
    // - 实时时钟更新
    // - 天气信息显示
    // - 传感器数据
    // - 运行状态指示器
    // 等等...
}

/******************************************************************
 * 函 数 名 称：page_mode_didAppear
 * 函 数 说 明：模式页面显示完成回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：页面动画完成后调用，加载6张JPEG图片测试
 ******************************************************************/
void page_mode_didAppear(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: mode page didAppear - loading images...");

    lv_refr_now(NULL); // 强制LVGL立即刷新完成

    for (int i = 0; i < 6; i++)
    {
        char path[32];
        snprintf(path, sizeof(path), "/default/%d.jpg", i);
        uint16_t y = i * 240;
        MyLVGL::drawFsJpg(0, y, path);
    }

    ESP_LOGI(TAG, "All 6 images loaded successfully");
}

/******************************************************************
 * 函 数 名 称：page_mode_unLoad
 * 函 数 说 明：模式页面卸载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：LVGL对象会自动释放，这里只处理额外的资源
 ******************************************************************/
void page_mode_unLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: mode page unLoad");

    // 清理group资源
    lv_group_del(page_mode_group);

    // 重置全局指针
    page_mode_group = nullptr;
    key_receiver = nullptr; // LVGL会自动释放对象
}
