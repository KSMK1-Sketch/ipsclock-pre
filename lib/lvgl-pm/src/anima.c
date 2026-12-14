/******************************************************************
 * 文 件 名 称：anima.c
 * 文 件 说 明：LVGL页面管理器动画系统实现
 * 作       者：LVGL-PM Team
 * 备       注：实现滑动、弹出等多种页面切换动画效果
 ******************************************************************/

#include "anima.h"
#include "pm.h"

#include "lvgl.h"
#include <stdlib.h>

// 弹出动画顶部高度定义（像素）
#define POPUP_TOP_HEIGHT 15

// 全局动画对象
lv_anim_t appear_anima;    // 页面出现动画对象
lv_anim_t disAppear_anima; // 页面消失动画对象

// 动画数据结构体（用于动画回调时传递数据）
typedef struct _lv_pm_anima_data
{
  lv_pm_page_t *pm_page;        // 页面管理结构体指针
  lv_pm_anima_complete_cb cb;   // 动画完成回调函数
  lv_pm_open_options_t options; // 页面打开选项
} lv_pm_anima_data;

/******************************************************************
 * 函 数 名 称：translateX_anima_cb
 * 函 数 说 明：X轴平移动画回调函数
 * 函 数 形 参：var - LVGL对象指针, v - X轴位置值
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：用于滑动动画的X轴位置更新
 ******************************************************************/
static void translateX_anima_cb(void *var, int32_t v)
{
  lv_obj_set_x(var, v); // 设置对象的X轴位置
}

/******************************************************************
 * 函 数 名 称：translateY_anima_cb
 * 函 数 说 明：Y轴平移动画回调函数
 * 函 数 形 参：var - LVGL对象指针, v - Y轴位置值
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：用于弹出动画的Y轴位置更新
 ******************************************************************/
static void translateY_anima_cb(void *var, int32_t v)
{
  lv_obj_set_y(var, v); // 设置对象的Y轴位置
}

/******************************************************************
 * 函 数 名 称：anima_ready_cb
 * 函 数 说 明：动画完成回调函数
 * 函 数 形 参：anim - LVGL动画对象指针
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：动画结束时自动调用，负责触发用户回调和清理内存
 ******************************************************************/
static void anima_ready_cb(lv_anim_t *anim)
{
  // 获取动画数据结构体
  lv_pm_anima_data *cb_data = (lv_pm_anima_data *)anim->user_data;

  // 调用用户指定的完成回调函数
  cb_data->cb(cb_data->pm_page, cb_data->options);

  // 释放动画数据结构体内存
  free(anim->user_data);
}

/**
----------------------------------------------------------------------------------------------------------
 * 滑动动画实现区域
 * 说明：实现页面从左右方向的滑动切换效果
 * 支持正向和返回方向的不同动画效果
----------------------------------------------------------------------------------------------------------
*/

/******************************************************************
 * 函 数 名 称：_pm_slide_appear
 * 函 数 说 明：执行页面滑动出现动画
 * 函 数 形 参：anima_data - 动画数据结构体指针
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：根据是否为返回操作选择不同的动画方向
 ******************************************************************/
static void _pm_slide_appear(lv_pm_anima_data *anima_data)
{
  // 获取屏幕宽度
  lv_coord_t width = lv_disp_get_hor_res(NULL);

  // 初始化动画对象
  lv_anim_init(&appear_anima);
  lv_anim_set_user_data(&appear_anima, (void *)anima_data);  // 设置用户数据
  lv_anim_set_var(&appear_anima, anima_data->pm_page->page); // 设置动画目标对象

  // 根据是否为返回操作设置动画起始和结束位置
  if (anima_data->pm_page->_back)
  {
    // 返回操作：从左侧滑入
    lv_anim_set_values(&appear_anima, -width, 0);
  }
  else
  {
    // 正向操作：从右侧滑入
    lv_anim_set_values(&appear_anima, width, 0);
  }

  // 设置动画参数
  lv_anim_set_path_cb(&appear_anima, lv_anim_path_ease_out); // 缓入缓出曲线
  lv_anim_set_time(&appear_anima, 500);                      // 动画时长500ms
  lv_anim_set_repeat_count(&appear_anima, 1);                // 不重复
  lv_anim_set_exec_cb(&appear_anima, translateX_anima_cb);   // X轴平移回调
  lv_anim_set_ready_cb(&appear_anima, anima_ready_cb);       // 完成回调

  // 启动动画
  lv_anim_start(&appear_anima);
}

/******************************************************************
 * 函 数 名 称：_pm_slide_disAppear
 * 函 数 说 明：执行页面滑动消失动画
 * 函 数 形 参：anima_data - 动画数据结构体指针
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：根据是否为返回操作选择不同的动画方向
 ******************************************************************/
static void _pm_slide_disAppear(lv_pm_anima_data *anima_data)
{
  // 获取屏幕宽度
  lv_coord_t width = lv_disp_get_hor_res(NULL);

  // 初始化动画对象
  lv_anim_init(&disAppear_anima);
  lv_anim_set_user_data(&disAppear_anima, (void *)anima_data);  // 设置用户数据
  lv_anim_set_var(&disAppear_anima, anima_data->pm_page->page); // 设置动画目标对象

  // 根据是否为返回操作设置动画起始和结束位置
  if (anima_data->pm_page->_back)
  {
    // 返回操作：向右侧滑出
    lv_anim_set_values(&disAppear_anima, 0, width);
  }
  else
  {
    // 正向操作：向左侧滑出
    lv_anim_set_values(&disAppear_anima, 0, -width);
  }

  // 设置动画参数
  lv_anim_set_time(&disAppear_anima, 500);                      // 动画时长500ms
  lv_anim_set_repeat_count(&disAppear_anima, 1);                // 不重复
  lv_anim_set_exec_cb(&disAppear_anima, translateX_anima_cb);   // X轴平移回调
  lv_anim_set_ready_cb(&disAppear_anima, anima_ready_cb);       // 完成回调
  lv_anim_set_path_cb(&disAppear_anima, lv_anim_path_ease_out); // 缓入缓出曲线

  // 启动动画
  lv_anim_start(&disAppear_anima);
}

/** ------------------------------------滑动动画实现结束-------------------------------------------- */

/**
----------------------------------------------------------------------------------------------------------
  * 弹出动画实现区域
 * 说明：实现页面从上下方向的弹出切换效果
 * 支持圆角样式和位置动画
----------------------------------------------------------------------------------------------------------
*/
/******************************************************************
 * 函 数 名 称：_pm_popup_appear
 * 函 数 说 明：执行页面弹出出现动画
 * 函 数 形 参：anima_data - 动画数据结构体指针
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：根据是否为返回操作选择不同的动画效果
 ******************************************************************/
static void _pm_popup_appear(lv_pm_anima_data *anima_data)
{
  // 获取屏幕高度
  lv_coord_t height = lv_disp_get_ver_res(NULL);

  // 初始化动画对象
  lv_anim_init(&appear_anima);
  lv_anim_set_user_data(&appear_anima, (void *)anima_data);  // 设置用户数据
  lv_anim_set_var(&appear_anima, anima_data->pm_page->page); // 设置动画目标对象

  // 根据是否为返回操作设置动画效果
  if (anima_data->pm_page->_back)
  {
    // 返回操作：轻微位移（从5像素到原位）
    lv_anim_set_values(&appear_anima, 5, 0);
    lv_obj_set_style_radius(anima_data->pm_page->page, 0, LV_STATE_DEFAULT); // 无圆角
  }
  else
  {
    // 正向操作：从屏幕底部弹入到顶部高度
    lv_anim_set_values(&appear_anima, height, POPUP_TOP_HEIGHT);
    lv_obj_set_style_radius(anima_data->pm_page->page, 10, LV_STATE_DEFAULT); // 设置圆角
  }

  // 设置动画参数
  lv_anim_set_path_cb(&appear_anima, lv_anim_path_ease_out); // 缓入缓出曲线
  lv_anim_set_time(&appear_anima, 500);                      // 动画时长500ms
  lv_anim_set_repeat_count(&appear_anima, 1);                // 不重复
  lv_anim_set_exec_cb(&appear_anima, translateY_anima_cb);   // Y轴平移回调
  lv_anim_set_ready_cb(&appear_anima, anima_ready_cb);       // 完成回调

  // 启动动画
  lv_anim_start(&appear_anima);
}

/******************************************************************
 * 函 数 名 称：_pm_popup_disAppear
 * 函 数 说 明：执行页面弹出消失动画
 * 函 数 形 参：anima_data - 动画数据结构体指针
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：根据是否为返回操作选择不同的动画效果
 ******************************************************************/
static void _pm_popup_disAppear(lv_pm_anima_data *anima_data)
{
  // 获取屏幕高度
  lv_coord_t height = lv_disp_get_ver_res(NULL);

  // 初始化动画对象
  lv_anim_init(&disAppear_anima);
  lv_anim_set_user_data(&disAppear_anima, (void *)anima_data);  // 设置用户数据
  lv_anim_set_var(&disAppear_anima, anima_data->pm_page->page); // 设置动画目标对象

  // 根据是否为返回操作设置动画效果
  if (anima_data->pm_page->_back)
  {
    // 返回操作：从顶部高度滑到屏幕底部
    lv_anim_set_values(&disAppear_anima, POPUP_TOP_HEIGHT, height);
    lv_obj_set_style_radius(anima_data->pm_page->page, 0, LV_STATE_DEFAULT); // 无圆角
  }
  else
  {
    // 正向操作：轻微位移（从原位到5像素）
    lv_anim_set_values(&disAppear_anima, 0, 5);
    lv_obj_set_style_radius(anima_data->pm_page->page, 10, LV_STATE_DEFAULT); // 设置圆角
  }

  // 设置动画参数
  lv_anim_set_time(&disAppear_anima, 500);                      // 动画时长500ms
  lv_anim_set_repeat_count(&disAppear_anima, 1);                // 不重复
  lv_anim_set_exec_cb(&disAppear_anima, translateY_anima_cb);   // Y轴平移回调
  lv_anim_set_ready_cb(&disAppear_anima, anima_ready_cb);       // 完成回调
  lv_anim_set_path_cb(&disAppear_anima, lv_anim_path_ease_out); // 缓入缓出曲线

  // 启动动画
  lv_anim_start(&disAppear_anima);
}

/** ------------------------------------弹出动画实现结束-------------------------------------------- */

/******************************************************************
 * 函 数 名 称：_pm_anima_appear
 * 函 数 说 明：执行页面出现动画（对外接口函数）
 * 函 数 形 参：pm_page - 页面管理结构体指针, behavior - 动画行为选项, cb - 完成回调函数
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：根据behavior选择相应的动画类型，支持无动画、滑动、弹出等
 ******************************************************************/
void _pm_anima_appear(lv_pm_page_t *pm_page, lv_pm_open_options_t *behavior, lv_pm_anima_complete_cb cb)
{
  // 检查是否需要执行动画
  if (behavior == NULL || behavior->animation == LV_PM_ANIMA_NONE)
  {
    // 无动画模式，直接调用完成回调
    cb(pm_page, *behavior);
    return;
  }

  // 分配动画数据结构体内存
  lv_pm_anima_data *anima_data = (lv_pm_anima_data *)malloc(sizeof(lv_pm_anima_data));
  if (anima_data == NULL)
  {
    // 内存分配失败，直接调用完成回调
    cb(pm_page, *behavior);
    return;
  }

  // 初始化动画数据结构体
  anima_data->pm_page = pm_page;   // 页面管理对象
  anima_data->cb = cb;             // 完成回调函数
  anima_data->options = *behavior; // 动画选项

  // 根据动画类型选择相应的动画实现
  switch (behavior->animation)
  {
  case LV_PM_ANIMA_SLIDE:
    // 执行滑动出现动画
    _pm_slide_appear(anima_data);
    break;
  case LV_PM_ANIMA_POPUP:
    // 执行弹出出现动画
    _pm_popup_appear(anima_data);
    break;
  default:
    // 不支持的动画类型，直接调用完成回调
    cb(pm_page, *behavior);
    break;
  }
}

/******************************************************************
 * 函 数 名 称：_pm_anima_disAppear
 * 函 数 说 明：执行页面消失动画（对外接口函数）
 * 函 数 形 参：pm_page - 页面管理结构体指针, behavior - 动画行为选项, cb - 完成回调函数
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：根据behavior选择相应的动画类型，支持无动画、滑动、弹出等
 ******************************************************************/
void _pm_anima_disAppear(lv_pm_page_t *pm_page, lv_pm_open_options_t *behavior, lv_pm_anima_complete_cb cb)
{
  // 检查是否需要执行动画
  if (behavior == NULL || behavior->animation == LV_PM_ANIMA_NONE)
  {
    // 无动画模式，直接调用完成回调
    cb(pm_page, *behavior);
    return;
  }

  // 分配动画数据结构体内存
  lv_pm_anima_data *anima_data = (lv_pm_anima_data *)malloc(sizeof(lv_pm_anima_data));
  if (anima_data == NULL)
  {
    // 内存分配失败，直接调用完成回调
    cb(pm_page, *behavior);
    return;
  }

  // 初始化动画数据结构体
  anima_data->pm_page = pm_page;   // 页面管理对象
  anima_data->cb = cb;             // 完成回调函数
  anima_data->options = *behavior; // 动画选项

  // 根据动画类型选择相应的动画实现
  switch (behavior->animation)
  {
  case LV_PM_ANIMA_SLIDE:
    // 执行滑动消失动画
    _pm_slide_disAppear(anima_data);
    break;
  case LV_PM_ANIMA_POPUP:
    // 执行弹出消失动画
    _pm_popup_disAppear(anima_data);
    break;
  default:
    // 不支持的动画类型，直接调用完成回调
    cb(pm_page, *behavior);
    break;
  }
}
