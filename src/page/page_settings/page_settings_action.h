/******************************************************************
 * 文 件 名 称：page_settings_action.h
 * 文 件 说 明：设置页面 - 动作处理器
 * 作       者：silly
 * 备       注：管理各个设置项的交互动作和显示更新
 ******************************************************************/

#ifndef PAGE_SETTINGS_ACTION_H
#define PAGE_SETTINGS_ACTION_H

#include "../page.h"

// ==================== 时间格式 ====================
void action_update_time_format(lv_obj_t *label);
void action_toggle_time_format(lv_obj_t *label);

// ==================== 闹钟开关 ====================
void action_update_alarm(lv_obj_t *label);
void action_toggle_alarm(lv_obj_t *label);

// ==================== 睡眠模式 ====================
void action_update_sleep(lv_obj_t *label);
void action_toggle_sleep(lv_obj_t *label);

// ==================== WiFi状态 ====================
void action_update_wifi_status(lv_obj_t *label);

// ==================== WiFi重置 ====================
void action_reset_wifi(lv_obj_t *label);

#endif // PAGE_SETTINGS_ACTION_H
