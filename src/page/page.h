/******************************************************************
 * 文 件 名 称：page.h
 * 文 件 说 明：LVGL页面管理系统头文件
 * 作       者：silly
 * 备       注：提供页面系统启动接口
 ******************************************************************/

#ifndef PAGE_H
#define PAGE_H

#include <Arduino.h>
#include <pm.h>
#include "../mylvgl/mylvgl.h"
#include "../myconfig/myconfig.h" 
#include "../mywifi/mywifi.h"
// 页面资源头文件
#include "page/page_menu/page_menu.h"
#include "page/page_settings/page_settings.h"
#include "page/page_mode/page_mode.h"
#include "page/page_time_setting/page_time_setting.h"
#include "anima/anima_cursor.h" 
// 外部声明字体资源
LV_FONT_DECLARE(ui_font_Font26); // 26像素字体
LV_FONT_DECLARE(ui_font_Font30); // 30像素字体
LV_FONT_DECLARE(ui_font_Font42); // 42像素字体

// 外部声明光标图片资源
LV_IMG_DECLARE(ui_img_253977414);
LV_IMG_DECLARE(ui_img_253972041);

// 外部声明模式菜单图标资源
LV_IMG_DECLARE(ui_img_1020250662); // 订阅者计数器图标（SUBSCRIBERS COUNTER）
LV_IMG_DECLARE(ui_img_1020251687); // 番茄钟图标（POMODORO TIMER）
LV_IMG_DECLARE(ui_img_1020252976); // 计时器图标（TIMER）
LV_IMG_DECLARE(ui_img_1020256051); // 相册图标（ALBUM/TIME ALBUM）
LV_IMG_DECLARE(ui_img_1020257324); // 时钟/日期/天气图标（TIME/DATE/WEATHER）
LV_IMG_DECLARE(ui_img_1961354204); // 矩阵雨图标（MATRIX RAIN）
/******************************************************************
 * 函 数 名 称：app_start
 * 函 数 说 明：启动LVGL页面管理系统
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：初始化所有页面并打开主菜单
 ******************************************************************/
void app_start();

#endif // PAGE_H
