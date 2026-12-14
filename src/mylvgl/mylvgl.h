#ifndef MYLVGL_H
#define MYLVGL_H

#include <Arduino.h>
#include <lvgl.h>
#include <TFT_eSPI.h>
#include <LittleFS.h>
#include <TJpg_Decoder.h>

#include "mylvgl_screen.h"
#include "mylvgl_fs.h"
#include "../mybtn/mybtn.h"

#ifdef __cplusplus
extern "C"
{
#endif

// 虚拟大屏规格定义 - 6个135x240屏幕竖向排列
#define PHYSICAL_SCREEN_WIDTH 135
#define PHYSICAL_SCREEN_HEIGHT 240
#define PHYSICAL_SCREEN_COUNT 6

// 虚拟屏幕尺寸 - 竖向排列
#define SCREEN_WIDTH PHYSICAL_SCREEN_WIDTH                             // 135
#define SCREEN_HEIGHT (PHYSICAL_SCREEN_HEIGHT * PHYSICAL_SCREEN_COUNT) // 1440

// 屏幕缓冲区大小
#define SCREEN_BUFFER_SIZE (PHYSICAL_SCREEN_WIDTH * PHYSICAL_SCREEN_HEIGHT / 4)
// CS引脚定义
#define TFT_CS1 22
#define TFT_CS2 19
#define TFT_CS3 5
#define TFT_CS4 17
#define TFT_CS5 27
#define TFT_CS6 14

    // LVGL模块接口
    class MyLVGL
    {
    public:
        // === 核心接口 ===

        // 初始化LVGL系统
        static bool init(void);

        // 启动LVGL任务
        static bool start_task(void);

        // === 按键接口 ===

        /**
         * @brief 获取LVGL输入设备指针
         * @return lv_indev_t* 输入设备指针，如果未初始化则返回nullptr
         * @note 用于外部模块绑定输入组或获取输入设备信息
         */
        static lv_indev_t *get_input_device(void);

        // === JPEG显示接口 ===

        static void drawFsJpg(int16_t x, int16_t y, const char *path);

    private:
        // === 内部实现函数 ===

        // LVGL显示和输入回调
        static void my_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);
        static void keyboard_read(lv_indev_drv_t *drv, lv_indev_data_t *data);

        // LVGL任务和消息处理
        static void lvgl_task(void *parameter);

#if LV_USE_LOG != 0
        static void my_print(const char *buf);
#endif

        // TJpg解码器回调函数（私有）
        static bool TJpg_output_cb(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap);

        // === 静态成员变量 ===

        // LVGL硬件相关
        static TFT_eSPI tft;
        // LVGL输入设备
        static lv_indev_t *input_device;

        // LVGL互斥锁（线程安全）
        static SemaphoreHandle_t lvgl_mutex;
    };

#ifdef __cplusplus
}
#endif

#endif // MYLVGL_H
