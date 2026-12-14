/******************************************************************
 * 文 件 名 称：page_menu_action.cpp
 * 文 件 说 明：菜单页面 - 动作处理器实现
 * 作       者：silly
 * 备       注：管理显示模式切换和高亮更新（增量更新优化）
 ******************************************************************/

#include "page_menu_action.h"
#include "../../myconfig/myconfig.h"

static const char *TAG = "MENU_ACTION";

// ==================== 显示模式切换 ====================

/******************************************************************
 * 函 数 名 称：action_select_mode
 * 函 数 说 明：选择显示模式
 * 函 数 形 参：old_label - 当前模式对应的标签指针
 *           new_label - 新模式对应的标签指针
 *           new_mode - 新的显示模式
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：保存新模式到NVS，只更新旧/新两个标签颜色
 ******************************************************************/
void action_select_mode(lv_obj_t *old_label, lv_obj_t *new_label, uint8_t new_mode)
{
    if (MyConfig::setDisplayMode(new_mode))
    {
        ESP_LOGI(TAG, "Mode selected: %d", new_mode);

        // 将旧标签设为白色
        if (old_label != nullptr)
        {
            lv_obj_set_style_text_color(old_label, lv_color_hex(0xFFFFFF),
                                        LV_PART_MAIN | LV_STATE_DEFAULT);
        }

        // 将新标签设为橙色
        if (new_label != nullptr)
        {
            lv_obj_set_style_text_color(new_label, lv_color_hex(0xe99411),
                                        LV_PART_MAIN | LV_STATE_DEFAULT);
        }

        ESP_LOGD(TAG, "Label updated: old=%p, new=%p", old_label, new_label);
    }
    else
    {
        ESP_LOGW(TAG, "Failed to save mode %d", new_mode);
    }
}
