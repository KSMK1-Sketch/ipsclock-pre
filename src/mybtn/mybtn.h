#ifndef MYBTN_H
#define MYBTN_H

#include <Arduino.h>
#include <ebtn.h>
#include "../myaudio/myaudio.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 定义按键引脚
#define BUTTON_ENTER 34
#define BUTTON_NEXT 39
#define BUTTON_PREV 35
#define BUTTON_BACK 36

    // LV_KEY_UP        = 17,  /*0x11*/
    // LV_KEY_DOWN      = 18,  /*0x12*/
    // LV_KEY_RIGHT     = 19,  /*0x13*/
    // LV_KEY_LEFT      = 20,  /*0x14*/
    // LV_KEY_ESC       = 27,  /*0x1B*/
    // LV_KEY_DEL       = 127, /*0x7F*/
    // LV_KEY_BACKSPACE = 8,   /*0x08*/
    // LV_KEY_ENTER     = 10,  /*0x0A, '\n'*/
    // LV_KEY_NEXT      = 9,   /*0x09, '\t'*/
    // LV_KEY_PREV      = 11,  /*0x0B, '*/
    // LV_KEY_HOME      = 2,   /*0x02, STX*/
    // LV_KEY_END       = 3,   /*0x03, ETX*/

    // 定义按键ID枚举
    typedef enum
    {
        BTN_NONE = 0,
        BTN_ENTER = 10,
        BTN_RIGHT = 19,
        BTN_LEFT = 20,
        BTN_NEXT = 9,
        BTN_PREV = 11,
        BTN_BACK = 27,

        BTN_MAX = 6,
    } button_id_t;

    // 按键模块接口
    class MyButton
    {
    public:
        // 初始化按键系统
        static bool init(void);

        // 启动按键扫描任务
        static bool start_task(void);

        // 获取按键活动状态
        static bool is_active(void);
        //按键ID读取
        static button_id_t button_id_read(void);

        // === 按键事件队列系统 ===
        // 按键事件类型定义
        typedef enum
        {
            BTN_EVT_ALL = 0,
            BTN_EVT_PRESS,            // 按下事件
            BTN_EVT_RELEASE,          // 释放事件
            BTN_EVT_CLICK,            // 单击事件
            BTN_EVT_DOUBLE_CLICK,     // 双击事件
            BTN_EVT_TRIPLE_CLICK,     // 三击事件
            BTN_EVT_LONG_PRESS_START, // 长按开始
            BTN_EVT_LONG_PRESS_HOLD,  // 长按保持
            BTN_EVT_LONG_PRESS_END    // 长按结束
        } btn_event_type_t;

        // 按键事件结构
        typedef struct
        {
            button_id_t key_id;          // 按键ID (BTN_ENTER/BTN_NEXT/BTN_PREV/BTN_BACK)
            btn_event_type_t event_type; // 事件类型
            uint16_t param;              // 附加参数（点击次数/长按次数）
        } btn_event_t;

        // 队列接口
        static bool get_key_event(btn_event_t *event);  // 获取事件（非阻塞）
        static bool peek_key_event(btn_event_t *event); // 预览事件（不移除）
        static size_t get_event_count(void);            // 获取队列中事件数量
        static void clear_event_queue(void);            // 清空事件队列

    private:
        // 事件队列系统
        static QueueHandle_t event_queue;              // 事件队列句柄
        static constexpr size_t EVENT_QUEUE_SIZE = 10; // 队列大小

        // 内部队列操作
        static bool push_event(const btn_event_t &event); // 推送事件到队列
        // 内部实现函数
        static uint8_t button_get_state(struct ebtn_btn *btn);
        static void button_event_handler(struct ebtn_btn *btn, ebtn_evt_t evt);
        static void handle_button_click(uint16_t key_id, uint16_t click_count);
        static void handle_button_long_press(uint16_t key_id, uint16_t keep_alive_count);
        static void button_scan_task(void *parameter);
    };

#ifdef __cplusplus
}
#endif

#endif // MYBTN_H
