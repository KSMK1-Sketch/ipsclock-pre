/******************************************************************
 * 文 件 名 称：page_menu.h
 * 文 件 说 明：主菜单页面头文件（支持按键控制）
 * 作       者：silly
 * 备       注：包含主菜单的所有功能项，支持按键导航和选择
 ******************************************************************/

#ifndef PAGE_MENU_H
#define PAGE_MENU_H

#include "../page.h"
#include "page_menu_action.h"

// ==================== 显示模式枚举定义 ====================

/**
 * @brief 显示模式枚举（9个模式）
 * @note 这些模式对应6个菜单按钮，可在其他模块中引用
 */
typedef enum
{
    DISPLAY_MODE_TIME = 0,    // 按钮1：时间模式
    DISPLAY_MODE_DATE,        // 按钮1：日期模式
    DISPLAY_MODE_WEATHER,     // 按钮1：天气模式
    DISPLAY_MODE_ALBUM,       // 按钮2：相册模式
    DISPLAY_MODE_TIME_ALBUM,  // 按钮2：时间相册模式
    DISPLAY_MODE_TIMER,       // 按钮3：计时器模式
    DISPLAY_MODE_POMODORO,    // 按钮4：番茄钟模式
    DISPLAY_MODE_SUBSCRIBERS, // 按钮5：订阅者计数模式
    DISPLAY_MODE_MATRIX_RAIN, // 按钮6：矩阵雨模式
    DISPLAY_MODE_MAX          // 模式总数（用于范围检查）
} display_mode_t;

/******************************************************************
 * 函 数 名 称：page_menu_onLoad
 * 函 数 说 明：主菜单页面加载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：创建所有菜单按钮，设置按键控制
 ******************************************************************/
void page_menu_onLoad(lv_obj_t *page);

/******************************************************************
 * 函 数 名 称：page_menu_unLoad
 * 函 数 说 明：主菜单页面卸载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：释放自定义内存（LVGL对象会自动释放）
 ******************************************************************/
void page_menu_unLoad(lv_obj_t *page);

#endif // PAGE_MENU_H
