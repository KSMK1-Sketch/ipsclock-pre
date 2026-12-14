/******************************************************************
 * 文 件 名 称：page_menu.cpp
 * 文 件 说 明：主菜单页面实现（支持按键控制）
 * 作       者：silly
 * 备       注：包含主菜单的所有功能项，支持按键导航和选择
 ******************************************************************/

#include "page_menu.h"
#include "page_menu_action.h"

static const char *TAG = "PAGE_MENU";

// 页面静态对象定义 - 按钮对象（仅本文件使用）
static lv_obj_t *menu_btn_1_1 = nullptr; // TIME/DATE\nWEATHER按钮
static lv_obj_t *menu_btn_2_1 = nullptr; // ALBUM\nTIME ALBUM按钮
static lv_obj_t *menu_btn_3_1 = nullptr; // TIMER按钮
static lv_obj_t *menu_btn_4_1 = nullptr; // POMODORO\nTIMER按钮
static lv_obj_t *menu_btn_5_1 = nullptr; // SUBSCRIBERS\nCOUNTER按钮
static lv_obj_t *menu_btn_6_1 = nullptr; // MATRIX\nRAIN按钮

// 页面静态对象定义 - 标签对象（仅本文件使用）
// 按钮1的3个子标签（TIME、DATE、WEATHER）
static lv_obj_t *menu_label_1_1 = nullptr; // TIME标签
static lv_obj_t *menu_label_1_2 = nullptr; // DATE标签
static lv_obj_t *menu_label_1_3 = nullptr; // WEATHER标签
// 按钮2的2个子标签（ALBUM、TIME ALBUM）
static lv_obj_t *menu_label_2_1 = nullptr; // ALBUM标签
static lv_obj_t *menu_label_2_2 = nullptr; // TIME ALBUM标签
// 其他按钮的标签
static lv_obj_t *menu_label_3_1 = nullptr; // TIMER标签
static lv_obj_t *menu_label_4_1 = nullptr; // POMODORO\nTIMER标签
static lv_obj_t *menu_label_5_1 = nullptr; // SUBSCRIBERS\nCOUNTER标签
static lv_obj_t *menu_label_6_1 = nullptr; // MATRIX\nRAIN标签

// 菜单控制相关对象定义（仅本文件使用）
static lv_group_t *menu_group = nullptr; // 按键控制组

// 模式到标签的映射数组（用于快速查找）
static lv_obj_t *mode_to_label[9] = {nullptr};

// 统一样式对象
static lv_style_t style_btn_default;   // 按钮默认样式（背景和阴影透明）
static lv_style_t style_btn_focus;     // 按钮焦点样式（轮廓透明）
static lv_style_t style_label_default; // 标签默认样式（Font30 + 白色 + 居中）

static lv_pm_open_options_t options_self = {
    .animation = LV_PM_ANIMA_NONE,
    .target = LV_PM_TARGET_SELF, // 替换当前页面

};

/******************************************************************
 * 函 数 名 称：menu_focused_cb
 * 函 数 说 明：焦点事件回调
 * 函 数 形 参：e - LVGL事件对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：更新光标位置到对应按钮
 ******************************************************************/
static void menu_focused_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);

    if (obj == menu_btn_1_1)
    {
        anima_cursor_update_position(0, 20);
    }
    else if (obj == menu_btn_2_1)
    {
        anima_cursor_update_position(0, 260);
    }
    else if (obj == menu_btn_3_1)
    {
        anima_cursor_update_position(0, 500);
    }
    else if (obj == menu_btn_4_1)
    {
        anima_cursor_update_position(0, 740);
    }
    else if (obj == menu_btn_5_1)
    {
        anima_cursor_update_position(0, 980);
    }
    else if (obj == menu_btn_6_1)
    {
        anima_cursor_update_position(0, 1220);
    }
}

/******************************************************************
 * 函 数 名 称：menu_key_cb
 * 函 数 说 明：按键事件回调
 * 函 数 形 参：e - LVGL事件对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：处理方向键导航和ENTER选择
 ******************************************************************/
static void menu_key_cb(lv_event_t *e)
{
    lv_obj_t *obj = lv_event_get_target(e);
    uint32_t key = lv_event_get_key(e);

    switch (key)
    {
    case LV_KEY_ESC: // BACK 键 - 返回
        ESP_LOGD(TAG, "BACK → mode page");
        lv_pm_open_page(2, &options_self);
        break;

    case LV_KEY_LEFT: // LEFT 键 - 上一项
        lv_group_focus_prev(menu_group);
        break;

    case LV_KEY_RIGHT: // RIGHT 键 - 下一项
        lv_group_focus_next(menu_group);
        break;

    case LV_KEY_ENTER: // ENTER 键 - 选择模式
        ESP_LOGD(TAG, "ENTER → select mode");
        {
            uint8_t current_mode = MyConfig::getDisplayMode();
            lv_obj_t *old_label = (current_mode < 9) ? mode_to_label[current_mode] : nullptr;
            uint8_t next_mode;
            lv_obj_t *new_label = nullptr;

            if (obj == menu_btn_1_1) // TIME/DATE/WEATHER 循环切换
            {
                if (current_mode >= DISPLAY_MODE_TIME && current_mode <= DISPLAY_MODE_WEATHER)
                {
                    next_mode = (current_mode + 1) % 3; // 0→1→2→0
                }
                else
                {
                    next_mode = DISPLAY_MODE_TIME;
                }
                new_label = mode_to_label[next_mode];
                action_select_mode(old_label, new_label, next_mode);
            }
            else if (obj == menu_btn_2_1) // ALBUM ↔ TIME_ALBUM 切换
            {
                if (current_mode == DISPLAY_MODE_ALBUM)
                {
                    next_mode = DISPLAY_MODE_TIME_ALBUM;
                }
                else if (current_mode == DISPLAY_MODE_TIME_ALBUM)
                {
                    next_mode = DISPLAY_MODE_ALBUM;
                }
                else
                {
                    next_mode = DISPLAY_MODE_ALBUM;
                }
                new_label = mode_to_label[next_mode];
                action_select_mode(old_label, new_label, next_mode);
            }
            else if (obj == menu_btn_3_1) // TIMER
            {
                action_select_mode(old_label, mode_to_label[DISPLAY_MODE_TIMER], DISPLAY_MODE_TIMER);
            }
            else if (obj == menu_btn_4_1) // POMODORO
            {
                action_select_mode(old_label, mode_to_label[DISPLAY_MODE_POMODORO], DISPLAY_MODE_POMODORO);
            }
            else if (obj == menu_btn_5_1) // SUBSCRIBERS
            {
                action_select_mode(old_label, mode_to_label[DISPLAY_MODE_SUBSCRIBERS], DISPLAY_MODE_SUBSCRIBERS);
            }
            else if (obj == menu_btn_6_1) // MATRIX_RAIN
            {
                action_select_mode(old_label, mode_to_label[DISPLAY_MODE_MATRIX_RAIN], DISPLAY_MODE_MATRIX_RAIN);
            }
        }
        break;

    default:
        break;
    }
}

/******************************************************************
 * 函 数 名 称：page_menu_onLoad
 * 函 数 说 明：主菜单页面加载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：创建所有菜单按钮，设置按键控制
 ******************************************************************/
void page_menu_onLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: menu page onLoad");

    // 设置页面样式：黑色背景
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(page, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(page, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // 初始化按钮默认样式
    lv_style_init(&style_btn_default);
    lv_style_set_bg_opa(&style_btn_default, 0);     // 背景透明
    lv_style_set_shadow_opa(&style_btn_default, 0); // 阴影透明

    // 初始化按钮焦点样式
    lv_style_init(&style_btn_focus);
    lv_style_set_outline_opa(&style_btn_focus, 0); // 轮廓透明

    // 初始化默认标签样式（Font30）
    lv_style_init(&style_label_default);
    lv_style_set_text_font(&style_label_default, &ui_font_Font30);         // Font30字体
    lv_style_set_text_color(&style_label_default, lv_color_hex(0xFFFFFF)); // 白色文字
    lv_style_set_text_align(&style_label_default, LV_TEXT_ALIGN_CENTER);   // 居中对齐

    // 创建按键控制组
    menu_group = lv_group_create();
    lv_group_set_default(menu_group);

    // 获取输入设备并绑定到组
    lv_indev_set_group(MyLVGL::get_input_device(), menu_group);

    // 显示光标
    anima_cursor_create(0, 20);

    {
        // 创建菜单按钮 - TIME/DATE WEATHER（Y=60）
        menu_btn_1_1 = lv_btn_create(page);
        lv_obj_add_event_cb(menu_btn_1_1, menu_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(menu_btn_1_1, menu_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(menu_btn_1_1, LV_ALIGN_TOP_MID, 0, 60);
        lv_obj_set_size(menu_btn_1_1, 120, 60);
        lv_obj_add_style(menu_btn_1_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(menu_btn_1_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 创建第一行标签 "/" - 先在按钮顶部居中
        lv_obj_t *slash_label = lv_label_create(menu_btn_1_1);
        lv_label_set_text(slash_label, "/");
        lv_obj_add_style(slash_label, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_align(slash_label, LV_ALIGN_TOP_MID, 0, -13);

        // 创建第一行标签 "TIME" - 放在"/"左侧
        menu_label_1_1 = lv_label_create(menu_btn_1_1);
        lv_label_set_text(menu_label_1_1, "TIME");
        lv_obj_add_style(menu_label_1_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_align_to(menu_label_1_1, slash_label, LV_ALIGN_OUT_LEFT_MID, 0, 0);

        // 创建第一行标签 "DATE" - 放在"/"右侧
        menu_label_1_2 = lv_label_create(menu_btn_1_1);
        lv_label_set_text(menu_label_1_2, "DATE");
        lv_obj_add_style(menu_label_1_2, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_align_to(menu_label_1_2, slash_label, LV_ALIGN_OUT_RIGHT_MID, 0, 0);

        // 创建第二行标签 "WEATHER"
        menu_label_1_3 = lv_label_create(menu_btn_1_1);
        lv_label_set_text(menu_label_1_3, "WEATHER");
        lv_obj_add_style(menu_label_1_3, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_align(menu_label_1_3, LV_ALIGN_BOTTOM_MID, 0, 13);

        // 创建按钮1的图标（资源 3）
        lv_obj_t *icon_1 = lv_img_create(page);
        lv_img_set_src(icon_1, &ui_img_1020257324);
        lv_obj_align(icon_1, LV_ALIGN_TOP_MID, 0, 140);

        // 创建菜单按钮 - ALBUM TIME ALBUM（Y=300）
        menu_btn_2_1 = lv_btn_create(page);
        lv_obj_add_event_cb(menu_btn_2_1, menu_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(menu_btn_2_1, menu_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(menu_btn_2_1, LV_ALIGN_TOP_MID, 0, 300);
        lv_obj_set_size(menu_btn_2_1, 120, 60);
        lv_obj_add_style(menu_btn_2_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(menu_btn_2_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        // 创建第一行标签 "ALBUM"
        menu_label_2_1 = lv_label_create(menu_btn_2_1);
        lv_label_set_text(menu_label_2_1, "ALBUM");
        lv_obj_add_style(menu_label_2_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_align(menu_label_2_1, LV_ALIGN_TOP_MID, 0, -13);

        // 创建第二行标签 "TIME ALBUM"
        menu_label_2_2 = lv_label_create(menu_btn_2_1);
        lv_label_set_text(menu_label_2_2, "TIME ALBUM");
        lv_obj_add_style(menu_label_2_2, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_align(menu_label_2_2, LV_ALIGN_BOTTOM_MID, 0, 13);

        // 创建按钮2的图标（资源 4）
        lv_obj_t *icon_2 = lv_img_create(page);
        lv_img_set_src(icon_2, &ui_img_1020256051);
        lv_obj_align(icon_2, LV_ALIGN_TOP_MID, 0, 380); // Y = 300 + 60 + 20

        // 创建菜单按钮 - TIMER（Y=540）
        menu_btn_3_1 = lv_btn_create(page);
        lv_obj_add_event_cb(menu_btn_3_1, menu_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(menu_btn_3_1, menu_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(menu_btn_3_1, LV_ALIGN_TOP_MID, 0, 540);
        lv_obj_set_size(menu_btn_3_1, 120, 30);
        lv_obj_add_style(menu_btn_3_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(menu_btn_3_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        menu_label_3_1 = lv_label_create(menu_btn_3_1);
        lv_label_set_text(menu_label_3_1, "TIMER");
        lv_obj_add_style(menu_label_3_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(menu_label_3_1);

        // 创建按钮3的图标（资源 7）
        lv_obj_t *icon_3 = lv_img_create(page);
        lv_img_set_src(icon_3, &ui_img_1020252976);
        lv_obj_align(icon_3, LV_ALIGN_TOP_MID, 0, 620); // Y = 540 + 30 + 50

        // 创建菜单按钮 - POMODORO\nTIMER（Y=780）
        menu_btn_4_1 = lv_btn_create(page);
        lv_obj_add_event_cb(menu_btn_4_1, menu_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(menu_btn_4_1, menu_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(menu_btn_4_1, LV_ALIGN_TOP_MID, 0, 780);
        lv_obj_set_size(menu_btn_4_1, 120, 60);
        lv_obj_add_style(menu_btn_4_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(menu_btn_4_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        menu_label_4_1 = lv_label_create(menu_btn_4_1);
        lv_label_set_text(menu_label_4_1, "POMODORO\nTIMER");
        lv_obj_add_style(menu_label_4_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(menu_label_4_1);

        // 创建按钮4的图标（资源 8）
        lv_obj_t *icon_4 = lv_img_create(page);
        lv_img_set_src(icon_4, &ui_img_1020251687);
        lv_obj_align(icon_4, LV_ALIGN_TOP_MID, 0, 860); // Y = 780 + 60 + 20

        // 创建菜单按钮 - SUBSCRIBERS\nCOUNTER（Y=1020）
        menu_btn_5_1 = lv_btn_create(page);
        lv_obj_add_event_cb(menu_btn_5_1, menu_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(menu_btn_5_1, menu_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(menu_btn_5_1, LV_ALIGN_TOP_MID, 0, 1020);
        lv_obj_set_size(menu_btn_5_1, 120, 60);
        lv_obj_add_style(menu_btn_5_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(menu_btn_5_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        menu_label_5_1 = lv_label_create(menu_btn_5_1);
        lv_label_set_text(menu_label_5_1, "SUBSCRIBERS\nCOUNTER");
        lv_obj_add_style(menu_label_5_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(menu_label_5_1);

        // 创建按钮5的图标（资源 9）
        lv_obj_t *icon_5 = lv_img_create(page);
        lv_img_set_src(icon_5, &ui_img_1020250662);
        lv_obj_align(icon_5, LV_ALIGN_TOP_MID, 0, 1100); // Y = 1020 + 60 + 20

        // 创建菜单按钮 - MATRIX\nRAIN（Y=1260）
        menu_btn_6_1 = lv_btn_create(page);
        lv_obj_add_event_cb(menu_btn_6_1, menu_focused_cb, LV_EVENT_FOCUSED, NULL);
        lv_obj_add_event_cb(menu_btn_6_1, menu_key_cb, LV_EVENT_KEY, NULL);
        lv_obj_align(menu_btn_6_1, LV_ALIGN_TOP_MID, 0, 1260);
        lv_obj_set_size(menu_btn_6_1, 120, 60);
        lv_obj_add_style(menu_btn_6_1, &style_btn_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 默认样式
        lv_obj_add_style(menu_btn_6_1, &style_btn_focus, LV_PART_MAIN | LV_STATE_FOCUS_KEY); // 焦点样式

        menu_label_6_1 = lv_label_create(menu_btn_6_1);
        lv_label_set_text(menu_label_6_1, "MATRIX\nRAIN");
        lv_obj_add_style(menu_label_6_1, &style_label_default, LV_PART_MAIN | LV_STATE_DEFAULT); // 应用默认标签样式
        lv_obj_center(menu_label_6_1);

        // 创建按钮6的图标（资源 10）
        lv_obj_t *icon_6 = lv_img_create(page);
        lv_img_set_src(icon_6, &ui_img_1961354204);
        lv_obj_align(icon_6, LV_ALIGN_TOP_MID, 0, 1340); // Y = 1260 + 60 + 20
    }
    // 将所有按钮添加到控制组中
    lv_group_add_obj(menu_group, menu_btn_1_1);
    lv_group_add_obj(menu_group, menu_btn_2_1);
    lv_group_add_obj(menu_group, menu_btn_3_1);
    lv_group_add_obj(menu_group, menu_btn_4_1);
    lv_group_add_obj(menu_group, menu_btn_5_1);
    lv_group_add_obj(menu_group, menu_btn_6_1);

    lv_group_focus_obj(menu_btn_1_1); // 初始焦点设置到第一个按钮

    // 初始化模式到标签的映射数组
    mode_to_label[DISPLAY_MODE_TIME] = menu_label_1_1;
    mode_to_label[DISPLAY_MODE_DATE] = menu_label_1_2;
    mode_to_label[DISPLAY_MODE_WEATHER] = menu_label_1_3;
    mode_to_label[DISPLAY_MODE_ALBUM] = menu_label_2_1;
    mode_to_label[DISPLAY_MODE_TIME_ALBUM] = menu_label_2_2;
    mode_to_label[DISPLAY_MODE_TIMER] = menu_label_3_1;
    mode_to_label[DISPLAY_MODE_POMODORO] = menu_label_4_1;
    mode_to_label[DISPLAY_MODE_SUBSCRIBERS] = menu_label_5_1;
    mode_to_label[DISPLAY_MODE_MATRIX_RAIN] = menu_label_6_1;

    // 从配置读取当前模式并高亮对应标签
    uint8_t current_mode = MyConfig::getDisplayMode();
    lv_obj_set_style_text_color(mode_to_label[current_mode], lv_color_hex(0xe99411),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
}

/******************************************************************
 * 函 数 名 称：page_menu_unLoad
 * 函 数 说 明：主菜单页面卸载回调函数
 * 函 数 形 参：page - LVGL页面对象指针
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：LVGL对象会自动释放，这里只处理额外的资源
 ******************************************************************/
void page_menu_unLoad(lv_obj_t *page)
{
    ESP_LOGI(TAG, "lifecycle: menu page unLoad");

    anima_cursor_delete();

    // 清理group资源
    lv_group_del(menu_group);

    // 重置样式对象
    lv_style_reset(&style_btn_default);
    lv_style_reset(&style_btn_focus);
    lv_style_reset(&style_label_default);

    // 重置全局指针
    menu_group = nullptr;
    menu_btn_1_1 = nullptr;
    menu_btn_2_1 = nullptr;
    menu_btn_3_1 = nullptr;
    menu_btn_4_1 = nullptr;
    menu_btn_5_1 = nullptr;
    menu_btn_6_1 = nullptr;
    menu_label_1_1 = nullptr;
    menu_label_1_2 = nullptr;
    menu_label_1_3 = nullptr;
    menu_label_2_1 = nullptr;
    menu_label_2_2 = nullptr;
    menu_label_3_1 = nullptr;
    menu_label_4_1 = nullptr;
    menu_label_5_1 = nullptr;
    menu_label_6_1 = nullptr;
}
