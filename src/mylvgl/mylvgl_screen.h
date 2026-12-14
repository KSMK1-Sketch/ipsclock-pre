#ifndef MYLVGL_SCREEN_H
#define MYLVGL_SCREEN_H

#include <Arduino.h> 

#ifdef __cplusplus
extern "C"
{
#endif

// 物理屏幕规格定义
#define PHYSICAL_SCREEN_WIDTH 135
#define PHYSICAL_SCREEN_HEIGHT 240
#define PHYSICAL_SCREEN_COUNT 6

// CS引脚定义
#define TFT_CS1 22
#define TFT_CS2 19
#define TFT_CS3 5
#define TFT_CS4 17
#define TFT_CS5 27
#define TFT_CS6 14


    // 虚拟屏幕管理类
    namespace MyLVGL_CS
    {
        // === 公共接口函数 ===

        /**
         * @brief 初始化所有CS引脚
         * @note 将所有CS引脚设置为输出模式并拉高（未选中状态）
         */
        void init_cs_pins(void);

        /**
         * @brief 选择指定屏幕的CS引脚（原子操作）
         * @param screen_id 屏幕ID (0-5)
         * @note 拉低目标屏幕的CS引脚，其他屏幕拉高
         */
        void select_screen_cs(uint8_t screen_id);

        /**
         * @brief 选择多个屏幕的CS引脚（多屏幕同步）
         * @param screen_mask 屏幕掩码 (bit0=屏幕0, bit1=屏幕1, ...)
         * @note 拉低选中屏幕的CS引脚，其他屏幕拉高
         */
        void select_multiple_screens_cs(uint8_t screen_mask);

        /**
         * @brief 取消选择所有屏幕
         * @note 将所有CS引脚拉高，用于低功耗模式
         */
        void deselect_all_screens(void);

        /**
         * @brief 获取当前选中的屏幕ID
         * @return 当前选中的屏幕ID，如果没有选中则返回255
         */
        uint8_t get_current_screen(void);

        /**
         * @brief 获取当前多屏幕同步掩码
         * @return 当前选中的屏幕掩码，0表示单屏幕模式
         */
        uint8_t get_current_screen_mask(void);

        /**
         * @brief 检查是否处于多屏幕同步模式
         * @return true=多屏幕模式，false=单屏幕模式
         */
        bool is_multi_screen_mode(void);

        // === 内部变量（供其他模块访问） ===
        extern const uint8_t cs_pins[PHYSICAL_SCREEN_COUNT];
    }

#ifdef __cplusplus
}
#endif

#endif // MYLVGL_SCREEN_H
