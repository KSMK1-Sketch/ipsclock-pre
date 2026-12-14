#include "mylvgl_screen.h"

// 定义日志标签
static const char *TAG = "LVGL_CS";

// CS引脚数组 - 用于虚拟大屏管理
const uint8_t MyLVGL_CS::cs_pins[PHYSICAL_SCREEN_COUNT] = {
    TFT_CS1, TFT_CS2, TFT_CS3, TFT_CS4, TFT_CS5, TFT_CS6};

// 静态变量：当前选中的屏幕ID和掩码
static uint8_t current_selected_screen = 255; // 255表示无效值/未选中
static uint8_t current_screen_mask = 0;       // 多屏幕同步掩码，0表示单屏幕模式

// === CS引脚管理函数实现（虚拟大屏支持） ===

// 初始化所有CS引脚
void MyLVGL_CS::init_cs_pins(void)
{
    ESP_LOGD(TAG, "Initializing CS pins for virtual large screen");
    analogWrite(26, 200);

    // 将所有CS引脚设置为输出模式并拉低（选中状态）
    for (int i = 0; i < PHYSICAL_SCREEN_COUNT; i++)
    {
        pinMode(cs_pins[i], OUTPUT);
        digitalWrite(cs_pins[i], LOW);
        ESP_LOGV(TAG, "CS pin %d (GPIO %d) initialized", i, cs_pins[i]);
    }

    delay(10);                     // 短暂延迟确保所有引脚稳定
    current_selected_screen = 255; // 重置选中状态
    current_screen_mask = 0;       // 重置多屏幕模式

    ESP_LOGD(TAG, "All %d CS pins initialized for virtual screen", PHYSICAL_SCREEN_COUNT);
}

// 选择指定屏幕的CS引脚（原子操作）
void MyLVGL_CS::select_screen_cs(uint8_t screen_id)
{
   

    // 避免重复切换
    if (screen_id == current_selected_screen)
    {
        return;
    }

    // 关闭中断，确保原子操作
    portDISABLE_INTERRUPTS();

    // 所有CS引脚拉高（取消选择所有屏幕）
    for (int i = 0; i < PHYSICAL_SCREEN_COUNT; i++)
    {
        digitalWrite(cs_pins[i], HIGH);
    }

    // 短暂延迟确保信号稳定
    delayMicroseconds(1);

    // 选择目标屏幕（拉低对应CS引脚）
    digitalWrite(cs_pins[screen_id], LOW);

    // 再次延迟确保信号稳定
    delayMicroseconds(2);

    portENABLE_INTERRUPTS();

    current_selected_screen = screen_id;
    current_screen_mask = 0; // 清除多屏幕模式，进入单屏幕模式
    ESP_LOGV(TAG, "Selected screen %d (CS pin GPIO %d)", screen_id, cs_pins[screen_id]);
}

// 取消选择所有屏幕
void MyLVGL_CS::deselect_all_screens(void)
{
    ESP_LOGD(TAG, "Deselecting all screens");

    // 关闭中断，确保原子操作
    portDISABLE_INTERRUPTS();

    // 所有CS引脚拉高（取消选择所有屏幕）
    for (int i = 0; i < PHYSICAL_SCREEN_COUNT; i++)
    {
        digitalWrite(cs_pins[i], HIGH);
    }

    portENABLE_INTERRUPTS();

    current_selected_screen = 255; // 标记为未选中
    current_screen_mask = 0;       // 清除多屏幕模式
    ESP_LOGV(TAG, "All screens deselected");
}

// 选择多个屏幕的CS引脚（多屏幕同步）
void MyLVGL_CS::select_multiple_screens_cs(uint8_t screen_mask)
{
    // 参数检查
    if (screen_mask == 0)
    {
        ESP_LOGW(TAG, "Screen mask is 0, deselecting all screens");
        deselect_all_screens();
        return;
    }

    // 检查掩码是否超出范围
    if (screen_mask >= (1 << PHYSICAL_SCREEN_COUNT))
    {
        ESP_LOGW(TAG, "Screen mask 0x%02X exceeds available screens", screen_mask);
        screen_mask &= ((1 << PHYSICAL_SCREEN_COUNT) - 1); // 截断到有效范围
    }

    ESP_LOGD(TAG, "Selecting multiple screens with mask: 0x%02X", screen_mask);

    // 关闭中断，确保原子操作
    portDISABLE_INTERRUPTS();

    // 根据掩码设置CS引脚
    for (int i = 0; i < PHYSICAL_SCREEN_COUNT; i++)
    {
        if (screen_mask & (1 << i))
        {
            digitalWrite(cs_pins[i], LOW); // 选中的屏幕拉低
        }
        else
        {
            digitalWrite(cs_pins[i], HIGH); // 未选中的屏幕拉高
        }
    }

    // 延迟确保信号稳定
    delayMicroseconds(2);

    portENABLE_INTERRUPTS();

    // 更新状态
    current_selected_screen = 255; // 多屏幕模式下无单一屏幕ID
    current_screen_mask = screen_mask;

    ESP_LOGV(TAG, "Selected multiple screens with mask: 0x%02X", screen_mask);
}

// 获取当前选中的屏幕ID
uint8_t MyLVGL_CS::get_current_screen(void)
{
    return current_selected_screen;
}

// 获取当前多屏幕同步掩码
uint8_t MyLVGL_CS::get_current_screen_mask(void)
{
    return current_screen_mask;
}

// 检查是否处于多屏幕同步模式
bool MyLVGL_CS::is_multi_screen_mode(void)
{
    return current_screen_mask != 0;
}
