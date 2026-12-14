/******************************************************************
 * 文 件 名 称：anima_cursor.cpp
 * 文 件 说 明：全局光标动画管理器实现
 * 作       者：silly
 * 备       注：提供全局光标的统一管理
 ******************************************************************/

#include "anima_cursor.h"

static const char *TAG = "PAGE_ANIMA";

// 全局光标对象
static lv_obj_t *g_cursor = nullptr;

static void cursor_anim_prep(lv_anim_t *a);

/******************************************************************
 * 函 数 名 称：anima_cursor_create
 * 函 数 说 明：创建光标并设置位置
 * 函 数 形 参：x - X坐标, y - Y坐标
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：自动清理旧光标，启动两段式动画（0→-15°预备，-15°→720°循环）
 ******************************************************************/
void anima_cursor_create(lv_coord_t x, lv_coord_t y)
{
    // 清理旧光标（如果存在）
    if (g_cursor != nullptr)
    {
        anima_cursor_delete();
    }

    // 创建光标对象
    g_cursor = lv_img_create(lv_scr_act()); // 在当前屏幕创建图片
    lv_img_set_src(g_cursor, &ui_img_253977414);
    lv_obj_align(g_cursor, LV_ALIGN_TOP_MID, x, y);

    // 设置旋转中心点（默认是图片中心，可自定义）
    lv_img_set_pivot(g_cursor, 16, 11); // 图片顶部中心为旋转点（指针效果）

    // 启动循环动画链：0° → -15° → 720° → 延迟2秒 → 重复
    lv_img_set_angle(g_cursor, 0);
    cursor_anim_prep(nullptr); // 启动预备动画，形成循环链

    ESP_LOGD(TAG, "created at (%d, %d)", x, y);
}

/******************************************************************
 * 函 数 名 称：anima_cursor_delete
 * 函 数 说 明：删除光标并清理资源
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：删除光标对象
 ******************************************************************/
void anima_cursor_delete()
{
    if (g_cursor == nullptr)
        return;

    lv_anim_del(g_cursor, nullptr); // 停止所有动画
    lv_obj_del(g_cursor);           // 删除对象
    g_cursor = nullptr;             // 清空指针

    ESP_LOGD(TAG, "fully cleaned");
}

/******************************************************************
 * 函 数 名 称：anima_cursor_update_position
 * 函 数 说 明：更新光标位置（不重新创建）
 * 函 数 形 参：x - X坐标, y - Y坐标
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：如果光标不存在则不执行任何操作，保持动画继续运行
 ******************************************************************/
void anima_cursor_update_position(lv_coord_t x, lv_coord_t y)
{
    if (g_cursor == nullptr)
    {
        ESP_LOGW(TAG, "Cursor not exists, cannot update position");
        return;
    }
    // 1. 停止当前所有动画
    lv_anim_del(g_cursor, nullptr);

    // 2. 更新位置
    lv_obj_align(g_cursor, LV_ALIGN_TOP_MID, x, y);

    // 4. 重新启动动画链
    cursor_anim_prep(nullptr);

    ESP_LOGD(TAG, "Position updated to (%d, %d)", x, y);
}

/******************************************************************
 * 函 数 名 称：cursor_anim_cb
 * 函 数 说 明：动画回调，设置光标旋转角度
 * 函 数 形 参：obj - 光标对象，v - 角度值（单位：0.1度）
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：例如 v=3600 表示旋转 360 度
 ******************************************************************/
static void cursor_anim_cb(void *obj, int32_t v)
{
    lv_img_set_angle((lv_obj_t *)obj, v);
}

/******************************************************************
 * 函 数 名 称：cursor_anim_main
 * 函 数 说 明：预备动画完成后启动主循环动画
 * 函 数 形 参：a - 动画对象（未使用）
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：-15°→720°（2圈），完成后延迟2秒再次启动预备动画
 ******************************************************************/
static void cursor_anim_main(lv_anim_t *a)
{
    if (g_cursor == nullptr)
        return;

    lv_anim_t main;
    lv_anim_init(&main);
    lv_anim_set_var(&main, g_cursor);
    lv_anim_set_exec_cb(&main, cursor_anim_cb);
    lv_anim_set_values(&main, -150, 7000);              // -15°到720°（旋转2圈）
    lv_anim_set_time(&main, 1000);                      // 1秒完成
    lv_anim_set_path_cb(&main, lv_anim_path_overshoot); // 过冲效果
    lv_anim_set_ready_cb(&main, cursor_anim_prep);      // 完成后重新启动预备动画
    lv_anim_start(&main);
}

/******************************************************************
 * 函 数 名 称：cursor_anim_prep
 * 函 数 说 明：启动预备动画（循环链的第一段）
 * 函 数 形 参：a - 动画对象（未使用）
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：0°→-15°（700ms），完成后启动主动画，形成循环
 ******************************************************************/
static void cursor_anim_prep(lv_anim_t *a)
{
    if (g_cursor == nullptr)
        return;

    lv_anim_t prep;
    lv_anim_init(&prep);
    lv_anim_set_var(&prep, g_cursor);
    lv_anim_set_exec_cb(&prep, cursor_anim_cb);
    lv_anim_set_values(&prep, 0, -150); // 0°到-15°
    lv_anim_set_time(&prep, 700);
    lv_anim_set_delay(&prep, 1000);
    lv_anim_set_ready_cb(&prep, cursor_anim_main); // 完成后启动主动画
    lv_anim_start(&prep);
}
