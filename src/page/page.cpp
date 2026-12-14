/******************************************************************
 * 文 件 名 称：page.cpp
 * 文 件 说 明：LVGL页面管理系统入口
 * 作       者：silly
 * 备       注：使用 lvgl-pm 页面管理库管理所有页面的生命周期
 ******************************************************************/

#include "page.h"

static const char *TAG = "PAGE";

// 页面打开选项配置
lv_pm_open_options_t options = {
    .animation = LV_PM_ANIMA_NONE,

};

lv_pm_open_options_t options_self = {
    .animation = LV_PM_ANIMA_NONE,
    .target = LV_PM_TARGET_SELF};

uint8_t page_id = 2;
void timer_cb(lv_timer_t *timer)
{
    printf("open page: %d\n", page_id);
    lv_pm_open_page(page_id, &options_self);

    if (page_id == 2)
    {
        page_id = 0;
    }
    else
    {
        page_id = 2;
    }
}

/******************************************************************
 * 函 数 名 称：app_start
 * 函 数 说 明：应用程序启动入口
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：初始化页面管理器并注册所有页面
 ******************************************************************/
void app_start()
{
    // 初始化LVGL页面管理器
    lv_pm_init();

    // 创建并注册主菜单页面（页面ID: 0）
    lv_pm_page_t *page_menu = lv_pm_create_page(0);
    page_menu->onLoad = page_menu_onLoad;
    page_menu->unLoad = page_menu_unLoad;

    // 创建并注册设置页面（页面ID: 1）
    lv_pm_page_t *page_settings = lv_pm_create_page(1);
    page_settings->onLoad = page_settings_onLoad;
    page_settings->unLoad = page_settings_unLoad;

    // 创建并注册模式页面（页面ID: 2）- 开机首页
    lv_pm_page_t *page_mode = lv_pm_create_page(2);
    page_mode->onLoad = page_mode_onLoad;
    page_mode->didAppear = page_mode_didAppear;
    page_mode->unLoad = page_mode_unLoad;

    // 创建并注册时间设置页面（页面ID: 3）
    lv_pm_page_t *page_time_setting = lv_pm_create_page(3);
    page_time_setting->onLoad = page_time_setting_onLoad;
    page_time_setting->unLoad = page_time_setting_unLoad;

    // 打开模式页面作为首页
    ESP_LOGI(TAG, "Opening mode page as home...");
    lv_pm_open_page(2, &options);

    // 可选：创建定时器测试页面切换（每5秒切换一次）
    //  lv_timer_create(timer_cb, 5000, NULL);
}
