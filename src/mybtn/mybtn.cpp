#include "mybtn.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_log.h"

// 定义日志标签
static const char *TAG = "BTN";

// 静态成员变量定义
QueueHandle_t MyButton::event_queue = NULL; // 事件队列句柄

// 按键参数配置
// 参数：防抖时间(按下), 防抖时间(松开), 最小按下时间, 最大按下时间(单击), 多击间隔, 长按周期, 最大连击次数
static const ebtn_btn_param_t default_btn_param = EBTN_PARAMS_INIT(
    10,  // 20ms 按下防抖
    0,   // 0ms 松开防抖
    20,  // 20ms 最小按下时间
    300, // 300ms 最大单击时间（超过此时间不算单击）
    200, // 200ms 多击间隔时间
    500, // 500ms 长按周期
    2    // 最大2次连击
);

// 静态按键数组
static ebtn_btn_t buttons[] = {
    {BTN_ENTER, 0, EBTN_EVT_MASK_ALL, 0, 0, 0, 0, 0, 0, &default_btn_param},
    {BTN_RIGHT, 0, EBTN_EVT_MASK_ALL, 0, 0, 0, 0, 0, 0, &default_btn_param},
    {BTN_LEFT, 0, EBTN_EVT_MASK_ALL, 0, 0, 0, 0, 0, 0, &default_btn_param},
    {BTN_BACK, 0, EBTN_EVT_MASK_ALL, 0, 0, 0, 0, 0, 0, &default_btn_param},
};

// 初始化按键系统
bool MyButton::init(void)
{
    ESP_LOGD(TAG, "=== Button module initialization ===");

    // // 创建事件队列（避免事件丢失）
    // event_queue = xQueueCreate(EVENT_QUEUE_SIZE, sizeof(btn_event_t));
    // if (event_queue == NULL)
    // {
    //     ESP_LOGE(TAG, "Failed to create event queue - CRITICAL ERROR!");
    //     return false;
    // }
    // ESP_LOGI(TAG, "Event queue created successfully (size: %d)", EVENT_QUEUE_SIZE);

    // 初始化按键GPIO
    pinMode(BUTTON_ENTER, INPUT_PULLUP);
    pinMode(BUTTON_NEXT, INPUT_PULLUP);
    pinMode(BUTTON_PREV, INPUT_PULLUP);
    pinMode(BUTTON_BACK, INPUT_PULLUP);
    ESP_LOGD(TAG, "Button initialization completed");

    // 初始化按键库
    int result = 1;
    // ebtn_init(
    //     buttons, EBTN_ARRAY_SIZE(buttons), // 静态按键数组
    //     NULL, 0,                           // 不使用组合按键
    //     button_get_state,                  // 状态读取回调
    //     button_event_handler               // 事件处理回调
    // );

    // if (result)
    // {
    //     ESP_LOGI(TAG, "Button initialization successful");
        return true;
    // }
    // else
    // {
    //     ESP_LOGE(TAG, "Button library initialization failed");
    //     return false;
    // }
}

// 启动按键扫描任务
bool MyButton::start_task(void)
{
    BaseType_t result = xTaskCreatePinnedToCore(
        button_scan_task, // 任务函数
        "ButtonScan",     // 任务名称
        2048,             // 堆栈大小
        NULL,             // 任务参数
        5,                // 优先级（较高优先级保证及时响应）
        NULL,             // 任务句柄
        1                 // 固定到core1
    );

    if (result == pdPASS)
    {
        ESP_LOGD(TAG, "Button scan task created successfully on core1");
        return true;
    }
    else
    {
        ESP_LOGE(TAG, "Button scan task creation failed");
        return false;
    }
}

// 获取按键活动状态
bool MyButton::is_active(void)
{
    return ebtn_is_in_process();
}

// 按键状态读取回调函数
uint8_t MyButton::button_get_state(struct ebtn_btn *btn)
{
    switch (btn->key_id)
    {
    case BTN_ENTER:
        return !digitalRead(BUTTON_ENTER); // 低电平有效
    case BTN_RIGHT:
        return !digitalRead(BUTTON_NEXT);
    case BTN_LEFT:
        return !digitalRead(BUTTON_PREV);
    case BTN_BACK:
        return !digitalRead(BUTTON_BACK);
    default:
        return 0;
    }
}
//按键状态读取
button_id_t MyButton:: button_id_read(void)
{
    if (!digitalRead(BUTTON_ENTER))
    {
        return BTN_ENTER;
    }
    else if (!digitalRead(BUTTON_NEXT))
    {
        return BTN_RIGHT;
    }
    else if (!digitalRead(BUTTON_PREV))
    {
        return BTN_LEFT;
    }
    else if (!digitalRead(BUTTON_BACK))
    {
        return BTN_BACK;
    }
    else
    {
        return BTN_NONE;
    }
}
// 按键事件处理回调函数
void MyButton::button_event_handler(struct ebtn_btn *btn, ebtn_evt_t evt)
{
    const char *btn_names[] = {"ENTER", "NEXT", "PREV", "BACK"};
    const char *btn_name = (btn->key_id < BTN_MAX) ? btn_names[btn->key_id] : "UNKNOWN";

    switch (evt)
    {
    case EBTN_EVT_ONPRESS:

        // 播放按键音效
        MyAudio::play_file("/music/button.wav");

        // 创建按下事件并推送到队列
        {
            btn_event_t event = {
                .key_id = (button_id_t)btn->key_id,
                .event_type = BTN_EVT_PRESS,
                .param = 0};
            push_event(event);
            ESP_LOGD(TAG, "Button %s pressed, event queued", btn_name);
        }
        break;

    case EBTN_EVT_ONRELEASE:
        // 创建释放事件并推送到队列
        {
            btn_event_t event = {
                .key_id = (button_id_t)btn->key_id,
                .event_type = BTN_EVT_RELEASE,
                .param = 0};
            push_event(event);
            ESP_LOGD(TAG, "Button %s released, event queued", btn_name);
        }
        break;

        // case EBTN_EVT_ONCLICK:
        //     ESP_LOGD(TAG, "Button %s clicked %d times", btn_name, btn->click_cnt);
        //      handle_button_click(btn->key_id, btn->click_cnt);
        //     break;

        // case EBTN_EVT_KEEPALIVE:
        //     ESP_LOGD(TAG, "Button %s long pressed %d times", btn_name, btn->keepalive_cnt);
        //      handle_button_long_press(btn->key_id, btn->keepalive_cnt);
        //     break;
    }
}

// 处理按键点击事件
void MyButton::handle_button_click(uint16_t key_id, uint16_t click_count)
{
    // 创建点击事件并推送到队列
    btn_event_type_t event_type = (click_count == 1) ? BTN_EVT_CLICK : (click_count == 2) ? BTN_EVT_DOUBLE_CLICK
                                                                                          : BTN_EVT_TRIPLE_CLICK;

    btn_event_t event = {
        .key_id = (button_id_t)key_id,
        .event_type = event_type,
        .param = click_count};
    push_event(event);
}

// 处理长按事件
void MyButton::handle_button_long_press(uint16_t key_id, uint16_t keep_alive_count)
{
    // 创建长按事件并推送到队列
    btn_event_type_t event_type = (keep_alive_count == 1) ? BTN_EVT_LONG_PRESS_START : BTN_EVT_LONG_PRESS_HOLD;

    btn_event_t event = {
        .key_id = (button_id_t)key_id,
        .event_type = event_type,
        .param = keep_alive_count};
    push_event(event);
}

// 按键扫描任务
void MyButton::button_scan_task(void *parameter)
{
    ESP_LOGD(TAG, "Button scan task started");

    while (1)
    {
        // 获取当前系统时间（毫秒）
        uint32_t current_time = esp_timer_get_time() / 1000; // 微秒转毫秒

        // 处理按键
        ebtn_process(current_time);

        // 等待下次扫描
        vTaskDelay(pdMS_TO_TICKS(5)); // 5ms延时，保证高响应性
    }
}

// === 事件队列接口实现 ===

// 推送事件到队列（内部函数）
bool MyButton::push_event(const btn_event_t &event)
{
    if (event_queue == NULL)
    {
        ESP_LOGE(TAG, "Event queue not initialized!");
        return false;
    }

    BaseType_t result = xQueueSend(event_queue, &event, 0); // 非阻塞发送
    if (result != pdTRUE)
    {
        ESP_LOGW(TAG, "Event queue full, dropping event (type=%d, key=%d)",
                 event.event_type, event.key_id);
        return false;
    }

    return true;
}

// 获取事件（非阻塞）
bool MyButton::get_key_event(btn_event_t *event)
{
    if (event_queue == NULL || event == NULL)
    {
        return false;
    }

    BaseType_t result = xQueueReceive(event_queue, event, 0); // 非阻塞接收
    return (result == pdTRUE);
}

// 预览事件（不移除）
bool MyButton::peek_key_event(btn_event_t *event)
{
    if (event_queue == NULL || event == NULL)
    {
        return false;
    }

    BaseType_t result = xQueuePeek(event_queue, event, 0); // 非阻塞预览
    return (result == pdTRUE);
}

// 获取队列中事件数量
size_t MyButton::get_event_count(void)
{
    if (event_queue == NULL)
    {
        return 0;
    }

    return (size_t)uxQueueMessagesWaiting(event_queue);
}

// 清空事件队列
void MyButton::clear_event_queue(void)
{
    if (event_queue == NULL)
    {
        return;
    }

    xQueueReset(event_queue);
    ESP_LOGD(TAG, "Event queue cleared");
}
