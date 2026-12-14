/******************************************************************
 * 文 件 名 称：pm.h
 * 文 件 说 明：LVGL页面管理器头文件
 * 作       者：LVGL-PM Team
 * 备       注：为LVGL精心定制的APP页面管理器，支持页面生命周期管理和多种动画效果
 ******************************************************************/

#ifndef PM_H
#define PM_H

#include "lvgl.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

// LVGL页面管理器版本定义
#define LV_PM_MAJOR 0 // 主版本号
#define LV_PM_MINOR 1 // 次版本号
#define LV_PM_PATCH 1 // 补丁版本号

  // 页面生命周期回调函数指针类型定义
  typedef void (*lv_pm_lifecycle)(lv_obj_t *page);

  // 页面动画类型枚举
  enum LV_PM_PAGE_ANIMA
  {
    LV_PM_ANIMA_NONE = 0,        // 无动画
    LV_PM_ANIMA_SLIDE = 1,       // 滑动动画
    LV_PM_ANIMA_SLIDE_SCALE = 2, // 滑动缩放动画（待实现）
    LV_PM_ANIMA_POPUP = 3        // 弹出动画
  };

  // 动画方向枚举
  enum LV_PM_ANIMA_DIR
  {
    LV_PM_ANIMA_TOP = 0,    // 从顶部方向
    LV_PM_ANIMA_RIGHT = 1,  // 从右侧方向
    LV_PM_ANIMA_BOTTOM = 2, // 从底部方向
    LV_PM_ANIMA_LEFT = 3    // 从左侧方向
  };

  // 页面打开目标类型枚举
  enum LV_PM_OPEN_TARGET
  {
    LV_PM_TARGET_NEW = 0,  // 在新页面中打开
    LV_PM_TARGET_SELF = 1, // 替换当前页面
    LV_PM_TARGET_RESET = 2 // 关闭所有页面后在新页面中打开
  };

  // 页面打开选项结构体
  typedef struct _lv_pm_open_options_t
  {
    enum LV_PM_PAGE_ANIMA animation; // 动画类型
    enum LV_PM_OPEN_TARGET target;   // 打开目标
    enum LV_PM_ANIMA_DIR direction;  // 动画方向
  } lv_pm_open_options_t;

  // 页面管理结构体（完整生命周期支持）
  typedef struct _lv_pm_page_t
  {
    lv_obj_t *page;                // LVGL页面对象指针
    lv_pm_lifecycle onLoad;        // 页面加载时回调（必须实现）
    lv_pm_lifecycle willAppear;    // 页面即将显示回调（可选）
    lv_pm_lifecycle didAppear;     // 页面已显示回调（可选）
    lv_pm_lifecycle willDisappear; // 页面即将隐藏回调（可选）
    lv_pm_lifecycle didDisappear;  // 页面已隐藏回调（可选）
    lv_pm_lifecycle unLoad;        // 页面卸载时回调（必须实现）
    lv_pm_open_options_t _options; // 内部使用：页面打开选项
    bool _back;                    // 内部使用：是否为返回操作
  } lv_pm_page_t;

  // 全局变量声明
  extern uint8_t lv_pm_history_len; // 页面历史栈长度

// 页面数量配置（可通过宏定义覆盖）
#ifndef LV_PM_PAGE_NUM
#define LV_PM_PAGE_NUM 10 // 默认支持10个页面

#endif

  // 全局数组声明
  extern lv_pm_page_t *lv_pm_router[LV_PM_PAGE_NUM]; // 页面路由表
  extern uint8_t lv_pm_history[LV_PM_PAGE_NUM];      // 页面历史栈

  /******************************************************************
   * 函 数 名 称：lv_pm_init
   * 函 数 说 明：初始化页面管理器
   * 函 数 形 参：无
   * 函 数 返 回：0-成功，其他-错误码
   * 作       者：LVGL-PM Team
   * 备       注：必须在使用任何页面管理器API之前调用
   ******************************************************************/
  uint8_t lv_pm_init();

  /******************************************************************
   * 函 数 名 称：lv_pm_create_page
   * 函 数 说 明：创建页面并分配唯一ID
   * 函 数 形 参：id - 页面唯一标识符（0到LV_PM_PAGE_NUM-1）
   * 函 数 返 回：页面管理结构体指针，NULL表示创建失败
   * 作       者：LVGL-PM Team
   * 备       注：创建后需要设置onLoad和unLoad回调函数
   ******************************************************************/
  lv_pm_page_t *lv_pm_create_page(uint8_t id);

  /******************************************************************
   * 函 数 名 称：lv_pm_open_page
   * 函 数 说 明：打开指定ID的页面
   * 函 数 形 参：id - 页面ID, behavior - 打开行为选项（可为NULL使用默认行为）
   * 函 数 返 回：0-成功，4-页面不存在，5-历史栈已满
   * 作       者：LVGL-PM Team
   * 备       注：会触发完整的页面生命周期，包括动画效果
   ******************************************************************/
  uint8_t lv_pm_open_page(uint8_t id, lv_pm_open_options_t *behavior);

  /******************************************************************
   * 函 数 名 称：lv_pm_back
   * 函 数 说 明：返回到上一个页面
   * 函 数 形 参：无
   * 函 数 返 回：0-成功或无操作
   * 作       者：LVGL-PM Team
   * 备       注：如果历史栈中少于2个页面则不执行任何操作
   ******************************************************************/
  uint8_t lv_pm_back();

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif