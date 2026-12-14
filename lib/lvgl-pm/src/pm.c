/******************************************************************
 * 文 件 名 称：pm.c
 * 文 件 说 明：LVGL页面管理器核心实现
 * 作       者：LVGL-PM Team
 * 备       注：实现页面的完整生命周期管理和动画切换功能
 ******************************************************************/

#include "pm.h"
#include "anima.h"
#include "pm_utils.h"

#include <stdlib.h>
#include <stdio.h>

// 全局变量定义（在pm.h中声明为extern）
uint8_t lv_pm_history_len;                  // 页面历史栈长度
lv_pm_page_t *lv_pm_router[LV_PM_PAGE_NUM]; // 页面路由表
uint8_t lv_pm_history[LV_PM_PAGE_NUM];      // 页面历史栈

/******************************************************************
 * 函 数 名 称：_appear_complete_cb
 * 函 数 说 明：页面出现动画完成后的回调函数
 * 函 数 形 参：pm_page - 页面管理结构体指针, options - 打开选项
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：内部静态函数，触发didAppear生命周期回调
 ******************************************************************/
static void _appear_complete_cb(lv_pm_page_t *pm_page, lv_pm_open_options_t options)
{
  if (pm_page->didAppear)
  {
    pm_page->didAppear(pm_page->page); // 触发页面已显示回调
  }
}

/******************************************************************
 * 函 数 名 称：_back_appear_complete_cb
 * 函 数 说 明：返回操作时页面出现动画完成后的回调函数
 * 函 数 形 参：pm_page - 页面管理结构体指针, options - 打开选项
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：内部静态函数，用于返回操作的动画完成处理
 ******************************************************************/
static void _back_appear_complete_cb(lv_pm_page_t *pm_page, lv_pm_open_options_t options)
{
  if (pm_page->didAppear)
  {
    pm_page->didAppear(pm_page->page); // 触发页面已显示回调
  }
}

/******************************************************************
 * 函 数 名 称：_disAppear_complete_cb
 * 函 数 说 明：页面消失动画完成后的回调函数
 * 函 数 形 参：pm_page - 页面管理结构体指针, options - 打开选项
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：内部静态函数，处理页面隐藏和资源清理
 ******************************************************************/
static void _disAppear_complete_cb(lv_pm_page_t *pm_page, lv_pm_open_options_t options)
{
  // 非弹出动画时隐藏页面
  if (options.animation != LV_PM_ANIMA_POPUP)
  {
    lv_obj_add_flag(pm_page->page, LV_OBJ_FLAG_HIDDEN);
  }

  // 触发页面已隐藏回调
  if (pm_page->didDisappear)
  {
    pm_page->didDisappear(pm_page->page);
  }

  // 如果是替换当前页面模式，则清理页面资源
  if (options.target == LV_PM_TARGET_SELF)
  {
    pm_page->unLoad(pm_page->page); // 触发卸载回调
    lv_obj_clean(pm_page->page);    // 清理LVGL对象
  }
}

/******************************************************************
 * 函 数 名 称：_back_disAppear_complete_cb
 * 函 数 说 明：返回操作时页面消失动画完成后的回调函数
 * 函 数 形 参：pm_page - 页面管理结构体指针, options - 打开选项
 * 函 数 返 回：无
 * 作       者：LVGL-PM Team
 * 备       注：内部静态函数，用于返回操作的页面清理
 ******************************************************************/
static void _back_disAppear_complete_cb(lv_pm_page_t *pm_page, lv_pm_open_options_t options)
{
  lv_obj_add_flag(pm_page->page, LV_OBJ_FLAG_HIDDEN); // 隐藏页面

  // 触发页面已隐藏回调
  if (pm_page->didDisappear)
  {
    pm_page->didDisappear(pm_page->page);
  }

  // 强制清理页面资源（返回操作总是需要清理）
  pm_page->unLoad(pm_page->page); // 触发卸载回调
  lv_obj_clean(pm_page->page);    // 清理LVGL对象
}

/******************************************************************
 * 函 数 名 称：lv_pm_init
 * 函 数 说 明：初始化页面管理器系统
 * 函 数 形 参：无
 * 函 数 返 回：0-成功初始化
 * 作       者：LVGL-PM Team
 * 备       注：必须在使用任何页面管理器功能之前调用此函数
 ******************************************************************/
uint8_t lv_pm_init()
{
  // 初始化历史栈长度
  lv_pm_history_len = 0;

  // 清空路由表，将所有页面指针设为NULL
  for (uint8_t i = 0; i < LV_PM_PAGE_NUM; i++)
  {
    lv_pm_router[i] = 0;
  }

  // 获取当前活动屏幕并关闭滚动条
  lv_obj_t *screen = lv_scr_act();
  lv_obj_set_scrollbar_mode(screen, LV_SCROLLBAR_MODE_OFF);

  return 0; // 初始化成功
}

/******************************************************************
 * 函 数 名 称：lv_pm_create_page
 * 函 数 说 明：创建页面并分配唯一ID，初始化LVGL对象
 * 函 数 形 参：id - 页面唯一标识符（0到LV_PM_PAGE_NUM-1）
 * 函 数 返 回：页面管理结构体指针，NULL表示创建失败
 * 作       者：LVGL-PM Team
 * 备       注：创建后需要设置onLoad和unLoad回调函数
 ******************************************************************/
lv_pm_page_t *lv_pm_create_page(uint8_t id)
{
  // 动态分配页面管理结构体内存
  lv_pm_page_t *pm_page = (lv_pm_page_t *)malloc(sizeof(lv_pm_page_t));
  if (pm_page == NULL)
  {
    return NULL; // 内存分配失败
  }

  // 清零初始化结构体
  memset(pm_page, 0, sizeof(lv_pm_page_t));

  // 将页面注册到路由表
  lv_pm_router[id] = pm_page;

  // 创建LVGL页面对象
  lv_obj_t *page = lv_obj_create(lv_scr_act());

  // 重置默认样式（边框、圆角等）
  pm_reset_style(page);

  // 默认隐藏页面
  lv_obj_add_flag(page, LV_OBJ_FLAG_HIDDEN);

  // 设置页面尺寸为全屏
  lv_coord_t width = lv_disp_get_hor_res(NULL);
  lv_coord_t height = lv_disp_get_ver_res(NULL);
  lv_obj_set_width(page, width);
  lv_obj_set_height(page, height);

  // 关联LVGL对象到页面管理结构体
  pm_page->page = page;
  return pm_page;
}

/******************************************************************
 * 函 数 名 称：lv_pm_open_page
 * 函 数 说 明：打开指定ID的页面并执行完整的生命周期
 * 函 数 形 参：id - 页面唯一标识符, behavior - 打开行为选项（可为NULL）
 * 函 数 返 回：0-成功, 4-页面不存在, 5-历史栈已满
 * 作       者：LVGL-PM Team
 * 备       注：会触发完整的页面生命周期和动画效果
 ******************************************************************/
uint8_t lv_pm_open_page(uint8_t id, lv_pm_open_options_t *behavior)
{
  // 检查页面是否存在
  if (lv_pm_router[id] == 0)
  {
    return 4; // 页面不存在错误
  }

  // 检查历史栈是否已满
  if (lv_pm_history_len == LV_PM_PAGE_NUM)
  {
    return 5; // 历史栈已满错误
  }
  // 将当前页面ID添加到历史栈
  lv_pm_history[lv_pm_history_len] = id;

  // 获取页面管理对象和LVGL对象
  lv_pm_page_t *pm_page = lv_pm_router[id];
  lv_obj_t *page = pm_page->page;

  // 保存打开选项，用于动画处理
  if (behavior)
  {
    pm_page->_options = *behavior;
  }

  // 标记为非返回操作
  pm_page->_back = false;

  // 如果存在前一个页面，处理其消失动画和生命周期
  if (lv_pm_history_len > 0)
  {
    uint8_t pid = lv_pm_history[lv_pm_history_len - 1];
    lv_pm_page_t *prev_pm_page = lv_pm_router[pid];
    lv_obj_t *prev_page = prev_pm_page->page;

    // 标记前一页面为非返回操作
    prev_pm_page->_back = false;

    // 触发前一页面即将消失回调
    if (prev_pm_page->willDisappear)
    {
      prev_pm_page->willDisappear(prev_page);
    }

    // 执行前一页面消失动画
    _pm_anima_disAppear(prev_pm_page, &pm_page->_options, _disAppear_complete_cb);
  }

  // 触发新页面加载生命周期
  pm_page->onLoad(page);

  // 显示新页面
  lv_obj_clear_flag(page, LV_OBJ_FLAG_HIDDEN);

  // 触发新页面即将显示回调
  if (pm_page->willAppear)
  {
    pm_page->willAppear(page);
  }

  // 执行新页面出现动画
  _pm_anima_appear(pm_page, &pm_page->_options, _appear_complete_cb);

  // 根据打开目标类型更新历史栈
  if (behavior && behavior->target == LV_PM_TARGET_SELF)
  {
    // 替换当前页面模式：不增加历史栈长度
    if (lv_pm_history_len == 0)
    {
      lv_pm_history_len++;
    }
    else
    {
      // 替换当前历史记录
      lv_pm_history[lv_pm_history_len - 1] = lv_pm_history[lv_pm_history_len];
    }
  }
  else
  {
    // 新页面模式：增加历史栈长度
    lv_pm_history_len++;
  }

  return 0; // 成功打开页面
}

/******************************************************************
 * 函 数 名 称：lv_pm_back
 * 函 数 说 明：返回到前一个页面，触发完整的返回动画和生命周期
 * 函 数 形 参：无
 * 函 数 返 回：0-成功或无操作
 * 作       者：LVGL-PM Team
 * 备       注：如果历史栈中少于2个页面则不执行任何操作
 ******************************************************************/
uint8_t lv_pm_back()
{
  // 检查是否有足够的页面历史进行返回操作
  if (lv_pm_history_len < 2)
  {
    return 0; // 无足够历史，不执行返回
  }
  // 获取当前页面信息
  uint8_t pid = lv_pm_history[lv_pm_history_len - 1];
  lv_pm_page_t *pm_page = lv_pm_router[pid];

  // 标记为返回操作（影响动画方向）
  pm_page->_back = true;
  lv_obj_t *page = pm_page->page;

  // 触发当前页面即将消失回调
  if (pm_page->willDisappear)
  {
    pm_page->willDisappear(page);
  }

  // 执行当前页面消失动画（返回操作专用回调）
  _pm_anima_disAppear(pm_page, &pm_page->_options, _back_disAppear_complete_cb);

  // 减少历史栈长度，移除当前页面
  lv_pm_history_len--;

  // 获取前一个页面信息
  uint8_t prev_pid = lv_pm_history[lv_pm_history_len - 1];
  lv_pm_page_t *prev_pm_page = lv_pm_router[prev_pid];
  lv_obj_t *prev_page = prev_pm_page->page;

  // 标记前一页面为返回操作
  prev_pm_page->_back = true;

  // 触发前一页面即将显示回调
  if (prev_pm_page->willAppear)
  {
    prev_pm_page->willAppear(prev_page);
  }

  // 显示前一页面
  lv_obj_clear_flag(prev_pm_page->page, LV_OBJ_FLAG_HIDDEN);

  // 执行前一页面出现动画（返回操作专用回调）
  _pm_anima_appear(prev_pm_page, &pm_page->_options, _back_appear_complete_cb);

  return 0; // 成功执行返回操作
}
