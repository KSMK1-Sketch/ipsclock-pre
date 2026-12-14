#include <Arduino.h>
#include <esp_log.h>
#include <esp_heap_caps.h>
#include "mybtn/mybtn.h"
#include "mylvgl/mylvgl.h"
#include "myaudio/myaudio.h"
#include "page/page.h"
#include "myconfig/myconfig.h"
#include "mywifi/mywifi.h"
#include "mywebserver/mywebserver.h"

// 定义日志标签
static const char *TAG = "MAIN";

/******************************************************************
 * 函 数 名 称：check_memory
 * 函 数 说 明：检查并打印内存使用情况
 * 函 数 形 参：label - 检查点标签
 * 函 数 返 回：无
 * 作       者：silly
 * 备       注：简洁显示空闲内存和最小空闲水位线
 ******************************************************************/
void check_memory(const char *label)
{
    esp_get_free_heap_size();
    ESP_LOGI(TAG, "[%s] FreeHeap: %d KB, MinFree: %d KB",
             label,
             xPortGetFreeHeapSize() / 1024,
             xPortGetMinimumEverFreeHeapSize() / 1024);
}
void setup(void)
{
    // Serial.begin(115200);

    ESP_LOGI(TAG, "=== System Initialization Started ===");
    check_memory("Startup");

    // 0. 初始化配置管理器
    if (!MyConfig::init())
    {
        ESP_LOGE(TAG, "MyConfig init failed");
        ESP.restart();
    }
    check_memory("MyConfig");

    // 1. 初始化文件系统
    if (!LittleFS.begin())
    {
        ESP_LOGE(TAG, "LittleFS init failed");
        ESP.restart();
    }
    check_memory("LittleFS");

    // 2. 初始化LVGL
    if (!MyLVGL::init())
    {
        ESP_LOGE(TAG, "LVGL init failed");
        ESP.restart();
    }
    check_memory("LVGL");

    // 3. 初始化音频
    if (!MyAudio::init())
    {
        ESP_LOGE(TAG, "Audio init failed");
        ESP.restart();
    }
    check_memory("Audio");

    // 4. 初始化按键
    if (!MyButton::init())
    {
        ESP_LOGE(TAG, "Button init failed");
        ESP.restart();
    }
    check_memory("Button");

    // 5. 初始化WiFi
    if (!MyWiFi::init())
    {
        ESP_LOGE(TAG, "WiFi init failed");
        ESP.restart();
    }
    check_memory("WiFi");
    // 6. 初始化Web服务器（基于ESPAsyncWebServer）
    if (!MyWebServer::init())
    {
        ESP_LOGE(TAG, "WebServer init failed");
        ESP.restart();
    }
    check_memory("WebServer");
    // 7. 创建UI
    app_start();
    check_memory("UI");

    // 7. 启动任务
    if (!MyAudio::start_task())
    {
        ESP_LOGE(TAG, "Audio task failed");
        ESP.restart();
    }
    if (!MyLVGL::start_task())
    {
        ESP_LOGE(TAG, "LVGL task failed");
        ESP.restart();
    }
    check_memory("Tasks");

    // 8. 播放启动音效
    MyAudio::play_file("/music/start.wav");

    // 9. 启动完成
    ESP_LOGI(TAG, "=== System Ready ===");
    check_memory("Ready");
}

void loop()
{
    // 主循环 - 所有功能在FreeRTOS任务中处理

    // 可选：定期内存监控（每60秒）
    static uint32_t last_check = 0;
    if (millis() - last_check > 10000)
    {
        last_check = millis();
        check_memory("Runtime");
    }

    // delay(1000);
}
