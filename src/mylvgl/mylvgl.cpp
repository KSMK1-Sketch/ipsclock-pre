#include "mylvgl.h"

// 定义日志标签
static const char *TAG = "LVGL";

// 静态成员变量定义
TFT_eSPI MyLVGL::tft;
static lv_color_t *buf1 = (lv_color_t *)heap_caps_malloc(SCREEN_BUFFER_SIZE * sizeof(lv_color_t), MALLOC_CAP_DMA | MALLOC_CAP_32BIT);
// LVGL输入设备指针
lv_indev_t *MyLVGL::input_device = nullptr;

// LVGL互斥锁
SemaphoreHandle_t MyLVGL::lvgl_mutex = nullptr;

// 初始化LVGL系统
bool MyLVGL::init(void)
{
    ESP_LOGD(TAG, "LVGL initialization");

    // 创建LVGL互斥锁
    lvgl_mutex = xSemaphoreCreateMutex();
    if (lvgl_mutex == nullptr)
    {
        ESP_LOGE(TAG, "Failed to create LVGL mutex");
        return false;
    }

    // 初始化LVGL
    lv_init();

#if LV_USE_LOG != 0
    lv_log_register_print_cb(my_print); // 注册LVGL调试输出
#endif

    // 初始化LVGL文件系统接口，支持LittleFS
    // static lv_fs_drv_t fs_drv;
    // lv_fs_drv_init(&fs_drv);
    // fs_drv.letter = 'S';
    // fs_drv.open_cb = MyLVGL_FileSystem::fs_open;
    // fs_drv.close_cb = MyLVGL_FileSystem::fs_close;
    // fs_drv.read_cb = MyLVGL_FileSystem::fs_read;
    // fs_drv.seek_cb = MyLVGL_FileSystem::fs_seek;
    // fs_drv.tell_cb = MyLVGL_FileSystem::fs_tell;
    // lv_fs_drv_register(&fs_drv);

    // 初始化CS引脚（虚拟大屏支持）
    MyLVGL_CS::init_cs_pins();

    // 初始化TFT显示
    tft.begin();
    tft.setSwapBytes(true);
    tft.fillScreen(TFT_BLACK);

// 初始化DMA - 启用DMA以提高性能和减少毛刺
#ifdef ESP32_DMA
    if (tft.initDMA(false))
    {
        ESP_LOGD(TAG, "DMA初始化成功");
    }
    else
    {
        ESP_LOGE(TAG, "DMA初始化失败，使用普通模式");
    }
#endif
    MyLVGL_CS::select_screen_cs(0);
    tft.fillScreen(TFT_BLACK);

    // 初始化LVGL显示缓冲区
    static lv_disp_draw_buf_t draw_buf;
    lv_disp_draw_buf_init(&draw_buf, buf1, nullptr, SCREEN_BUFFER_SIZE);

    // 初始化显示驱动
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = SCREEN_WIDTH;
    disp_drv.ver_res = SCREEN_HEIGHT;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    // 初始化键盘输入设备
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_KEYPAD;            // 键盘类型
    indev_drv.read_cb = keyboard_read;                // 键盘读取回调
    input_device = lv_indev_drv_register(&indev_drv); // 保存输入设备指针用于测试

    // 初始化TJpg解码器
    TJpgDec.setCallback(TJpg_output_cb); // 设置回调函数

    ESP_LOGI(TAG, "LVGL initialization completed");
    return true;
}

// 启动LVGL任务
bool MyLVGL::start_task(void)
{
    BaseType_t result = xTaskCreatePinnedToCore(
        lvgl_task,  // 任务函数
        "LvglTask", // 任务名称
        8192,       // 堆栈大小（GUI任务需要更多内存）
        NULL,       // 任务参数
        4,          // 优先级（比按键稍低，确保按键响应优先）
        NULL,       // 任务句柄
        1           // 固定到core1
    );

    if (result == pdPASS)
    {
        ESP_LOGD(TAG, "LVGL task created successfully on core1");
        return true;
    }
    else
    {
        ESP_LOGE(TAG, "LVGL task creation failed");
        return false;
    }
}

// === 按键接口实现 ===

/******************************************************************
 * 函 数 名 称：get_input_device
 * 函 数 说 明：获取LVGL输入设备指针
 * 函 数 形 参：无
 * 函 数 返 回：lv_indev_t* - 输入设备指针，未初始化时返回nullptr
 * 作       者：silly
 * 备       注：用于外部模块绑定输入组或获取输入设备信息
 ******************************************************************/
lv_indev_t *MyLVGL::get_input_device(void)
{
    return input_device;
}

#if LV_USE_LOG != 0
// LVGL调试输出函数
void MyLVGL::my_print(const char *buf)
{
    Serial.println(buf);
    Serial.flush();
}
#endif

/******************************************************************
 * 函 数 名 称：draw_jpg
 * 函 数 说 明：直接解码并显示JPEG
 * 函 数 形 参：path - 文件路径
 *             x, y - 显示位置
 * 函 数 返 回：true=成功
 * 作       者：silly
 * 备       注：最省内存的方案，只在解码时占用少量临时缓冲区
 ******************************************************************/
void MyLVGL::drawFsJpg(int16_t x, int16_t y, const char *path)
{

    TJpgDec.drawFsJpg(x, y, path, LittleFS);
}
bool MyLVGL::TJpg_output_cb(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap)
{

    // 按Y坐标映射到对应物理屏幕
    MyLVGL_CS ::select_screen_cs(y / PHYSICAL_SCREEN_HEIGHT);
    // 使用DMA传输以减少毛刺

    tft.dmaWait(); // 等待之前的DMA传输完成
    tft.startWrite();
    tft.pushImageDMA(x, y % PHYSICAL_SCREEN_HEIGHT, w, h, bitmap, (uint16_t *)buf1);
    tft.endWrite();
    return true;
}

// LVGL显示刷新回调函数 - 竖向虚拟大屏实现 + 多屏幕同步支持
void MyLVGL::my_disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    // 检查是否处于多屏幕同步模式
    if (MyLVGL_CS::is_multi_screen_mode())
    {
        // 多屏幕同步模式：向所有选中的屏幕发送相同内容
        uint8_t screen_mask = MyLVGL_CS::get_current_screen_mask();

        ESP_LOGV(TAG, "Multi-screen flush: mask=0x%02X, area=(%d,%d)-(%d,%d)",
                 screen_mask, area->x1, area->y1, area->x2, area->y2);

        // 计算显示尺寸
        uint32_t w = area->x2 - area->x1 + 1;
        uint32_t h = area->y2 - area->y1 + 1;

        // 向每个选中的屏幕发送相同的数据
        for (int screen = 0; screen < PHYSICAL_SCREEN_COUNT; screen++)
        {
            if (screen_mask & (1 << screen))
            {
                // 选择当前屏幕（CS引脚已经在多屏幕模式下选中，这里重新确认）
                MyLVGL_CS::select_multiple_screens_cs(screen_mask);

                // 开始显示传输
                tft.startWrite();
                tft.setAddrWindow(area->x1, area->y1, w, h);

                // 传输完整的像素数据
                if (tft.DMA_Enabled)
                {
                    tft.setSwapBytes(true);
                    tft.pushPixelsDMA((uint16_t *)&color_p->full, w * h);
                }
                else
                {
                    tft.setSwapBytes(false);
                    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
                }

                tft.endWrite();

                ESP_LOGV(TAG, "Multi-screen %d flushed: area=(%d,%d)-(%d,%d)",
                         screen, area->x1, area->y1, area->x2, area->y2);
            }
        }
    }
    else
    {
        // 单屏幕虚拟大屏模式：按Y坐标映射到对应物理屏幕
        uint32_t w = area->x2 - area->x1 + 1;
        uint32_t h = area->y2 - area->y1 + 1;

        MyLVGL_CS::select_screen_cs(area->y1 / PHYSICAL_SCREEN_HEIGHT);

        tft.startWrite();
        tft.setAddrWindow(area->x1, area->y1 % PHYSICAL_SCREEN_HEIGHT, w, h);
        // tft.pushColors((uint16_t *)&color_p->full, w * h, true);

        tft.pushPixelsDMA((uint16_t *)&color_p->full, w * h);
        // tft.pushImageDMA(area->x1, area->y1 % PHYSICAL_SCREEN_HEIGHT, w, h,
        //                  (uint16_t *)&color_p->full, buf1);
        tft.endWrite();
    }

    // 通知LVGL刷新完成
    lv_disp_flush_ready(disp_drv);
}

// LVGL键盘读取回调函数
void MyLVGL::keyboard_read(lv_indev_drv_t *drv, lv_indev_data_t *data)
{
    data->key = MyButton::button_id_read();
    if (data->key)
    {
        data->state = LV_INDEV_STATE_PRESSED; /*Set the pressed state*/
        ESP_LOGD(TAG, "Keyboard read: key=%d", data->key);
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED; /*Set the released state*/
        ESP_LOGD(TAG, "Keyboard read: key=none");
    }
}

// LVGL任务 - 处理GUI更新和渲染（线程安全）
void MyLVGL::lvgl_task(void *parameter)
{
    ESP_LOGD(TAG, "LVGL task started");

    while (1)
    {
        // 加锁保护LVGL API调用
        xSemaphoreTake(lvgl_mutex, portMAX_DELAY);

        // LVGL任务处理 - 处理GUI更新和事件
        lv_timer_handler();

        // 解锁
        xSemaphoreGive(lvgl_mutex);

        vTaskDelay(pdMS_TO_TICKS(5)); // 5ms延时，保证高响应性
    }
}
