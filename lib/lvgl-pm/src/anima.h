/******************************************************************
 * 文 件 名 称：anima.h
 * 文 件 说 明：LVGL页面管理器动画系统头文件
 * 作       者：LVGL-PM Team
 * 备       注：提供页面切换动画功能，支持滑动、弹出等多种动画效果
 ******************************************************************/

#ifndef PM_ANIMA_H
#define PM_ANIMA_H

#include "pm.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    // 动画完成回调函数指针类型定义
    typedef void (*lv_pm_anima_complete_cb)(lv_pm_page_t *pm_page, lv_pm_open_options_t options);

    /******************************************************************
     * 函 数 名 称：_pm_anima_appear
     * 函 数 说 明：执行页面出现动画
     * 函 数 形 参：pm_page - 页面管理结构体指针, behavior - 动画行为选项, cb - 完成回调
     * 函 数 返 回：无
     * 作       者：LVGL-PM Team
     * 备       注：内部函数，根据behavior选择相应的动画效果
     ******************************************************************/
    void _pm_anima_appear(lv_pm_page_t *pm_page, lv_pm_open_options_t *behavior, lv_pm_anima_complete_cb cb);

    /******************************************************************
     * 函 数 名 称：_pm_anima_disAppear
     * 函 数 说 明：执行页面消失动画
     * 函 数 形 参：pm_page - 页面管理结构体指针, behavior - 动画行为选项, cb - 完成回调
     * 函 数 返 回：无
     * 作       者：LVGL-PM Team
     * 备       注：内部函数，根据behavior选择相应的动画效果
     ******************************************************************/
    void _pm_anima_disAppear(lv_pm_page_t *pm_page, lv_pm_open_options_t *behavior, lv_pm_anima_complete_cb cb);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
