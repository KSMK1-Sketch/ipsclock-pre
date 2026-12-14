#include "myaudio.h"

// 日志标签
static const char *TAG = "Audio";

// === 静态成员变量定义 ===

// 音频硬件对象实例
Audio MyAudio::audio_player;
WM8978 MyAudio::audio_codec;

// 独立的音频消息队列
QueueHandle_t MyAudio::audio_queue = NULL;

// 任务句柄
TaskHandle_t MyAudio::audio_task_handle = NULL;

// 状态变量初始化
audio_state_t MyAudio::current_state = AUDIO_STATE_IDLE;
uint8_t MyAudio::current_volume = 30; // 默认中等音量
uint8_t MyAudio::speaker_volume = 63; // 默认扬声器音量 (0-63)
bool MyAudio::audio_initialized = false;

// === 公共接口实现 ===

bool MyAudio::init(void)
{

    // 2. 创建独立的音频消息队列
    audio_queue = xQueueCreate(10, sizeof(audio_message_t));
    if (audio_queue == NULL)
    {
        ESP_LOGE(TAG, "Failed to create audio message queue");
        return false;
    }
    ESP_LOGD(TAG, "Audio message queue created");

    // 3. 初始化音频硬件
    if (!init_hardware())
    {
        ESP_LOGE(TAG, "Audio hardware initialization failed");
        return false;
    }

    // 5. 标记初始化完成
    audio_initialized = true;
    ESP_LOGI(TAG, "Audio  initialization successfully");
    // 4. 设置初始音量
    set_volume(current_volume);
    set_speaker_volume(speaker_volume);
    ESP_LOGD(TAG, "Initial volume set: main=%d%%, speaker=%d/63", current_volume, speaker_volume);

    return true;
}

bool MyAudio::start_task(void)
{
    if (!audio_initialized)
    {
        ESP_LOGE(TAG, "Cannot start audio task: module not initialized");
        return false;
    }

    // 创建音频处理任务，运行在core0
    BaseType_t result = xTaskCreatePinnedToCore(
        audio_task,         // 任务函数
        "AudioTask",        // 任务名称
        4096,               // 栈大小（音频需要较大栈空间）
        NULL,               // 参数
        5,                  // 优先级（高优先级）
        &audio_task_handle, // 任务句柄
        0                   // 固定到core0
    );

    if (result != pdPASS)
    {
        ESP_LOGE(TAG, "Failed to create audio task");
        return false;
    }

    ESP_LOGD(TAG, "Audio task created successfully on core0 (Priority: 3, Stack: 4096)");
    return true;
}

// === 播放控制接口实现 ===

bool MyAudio::play_file(const char *file_path)
{
    if (!audio_initialized || !file_path)
    {
        ESP_LOGW(TAG, "Cannot play file: invalid parameters");
        return false;
    }

    ESP_LOGD(TAG, "Request to play file: %s", file_path);
    return send_audio_command(AUDIO_CMD_PLAY, file_path);
}

void MyAudio::stop(void)
{
    ESP_LOGD(TAG, "Request to stop playback");
    send_audio_command(AUDIO_CMD_STOP);
}

void MyAudio::pause(void)
{
    ESP_LOGD(TAG, "Request to pause playback");
    send_audio_command(AUDIO_CMD_PAUSE);
}

void MyAudio::resume(void)
{
    ESP_LOGD(TAG, "Request to resume playback");
    send_audio_command(AUDIO_CMD_RESUME);
}

// === 状态查询接口实现 ===

audio_state_t MyAudio::get_state(void)
{
    return current_state;
}

// === 音量控制接口实现 ===

void MyAudio::set_volume(uint8_t volume)
{
    if (volume > 100)
    {
        volume = 100;
    }

    ESP_LOGD(TAG, "Request to set volume: %d%%", volume);
    send_audio_command(AUDIO_CMD_SET_VOLUME, nullptr, volume);
}

void MyAudio::set_speaker_volume(uint8_t volume)
{
    if (volume > 63)
    {
        volume = 63;
    }

    speaker_volume = volume;
    audio_codec.setSPKvol(volume);
    ESP_LOGD(TAG, "Speaker volume set to %d/63", volume);
}

// === 私有方法实现 ===

bool MyAudio::init_hardware(void)
{
    ESP_LOGD(TAG, "Initializing WM8978 audio codec...");

    // 1. 初始化WM8978编解码器（I2C接口）
    if (!audio_codec.begin(AUDIO_I2C_SDA, AUDIO_I2C_SCL))
    {
        ESP_LOGE(TAG, "WM8978 codec initialization failed");
        return false;
    }
    ESP_LOGD(TAG, "WM8978 codec initialized successfully");

    // 2. 配置I2S引脚
    audio_player.setPinout(AUDIO_I2S_BCK, AUDIO_I2S_WS, AUDIO_I2S_DOUT);
    ESP_LOGD(TAG, "I2S pins configured: BCK=%d, WS=%d, DOUT=%d",
             AUDIO_I2S_BCK, AUDIO_I2S_WS, AUDIO_I2S_DOUT);

    ESP_LOGD(TAG, "Audio hardware initialization completed");
    return true;
}

void MyAudio::process_audio_command(const audio_message_t *msg)
{
    if (!msg)
        return;

    switch (msg->cmd)
    {
    case AUDIO_CMD_PLAY:
        // 检查文件是否存在
        if (!LittleFS.exists(msg->file_path))
        {
            ESP_LOGW(TAG, "Audio file not found: %s", msg->file_path);
            current_state = AUDIO_STATE_ERROR;
            break;
        }

        // 停止当前播放
        if (current_state == AUDIO_STATE_PLAYING)
        {
            audio_player.stopSong();
        }

        // 开始播放新文件
        if (audio_player.connecttoFS(LittleFS, msg->file_path))
        {
            current_state = AUDIO_STATE_PLAYING;
            ESP_LOGD(TAG, "Playing: %s", msg->file_path);
        }
        else
        {
            current_state = AUDIO_STATE_ERROR;
            ESP_LOGE(TAG, "Failed to play: %s", msg->file_path);
        }
        break;

    case AUDIO_CMD_STOP:
        audio_player.stopSong();
        current_state = AUDIO_STATE_IDLE;
        ESP_LOGI(TAG, "Playback stopped");
        break;

    case AUDIO_CMD_PAUSE:
        if (current_state == AUDIO_STATE_PLAYING)
        {
            audio_player.pauseResume();
            current_state = AUDIO_STATE_PAUSED;
            ESP_LOGI(TAG, "Playback paused");
        }
        break;

    case AUDIO_CMD_RESUME:
        if (current_state == AUDIO_STATE_PAUSED)
        {
            audio_player.pauseResume();
            current_state = AUDIO_STATE_PLAYING;
            ESP_LOGI(TAG, "Playback resumed");
        }
        break;

    case AUDIO_CMD_SET_VOLUME:
    {
        current_volume = msg->volume;
        // ESP32-audioI2S库的音量范围是0-21
        uint8_t audio_lib_volume = (msg->volume * 21) / 100;
        audio_player.setVolume(audio_lib_volume);
        ESP_LOGI(TAG, "Volume set to %d%% (audio lib: %d/21)", msg->volume, audio_lib_volume);
        break;
    }

    default:
        ESP_LOGW(TAG, "Unknown audio command: %d", msg->cmd);
        break;
    }
}

bool MyAudio::send_audio_command(audio_cmd_t cmd, const char *file_path, uint8_t volume)
{
    if (!audio_initialized || audio_queue == NULL)
    {
        ESP_LOGW(TAG, "Cannot send audio command: module not ready");
        return false;
    }

    audio_message_t msg;
    msg.cmd = cmd;
    msg.volume = volume;

    // 复制文件路径（如果提供）
    if (file_path)
    {
        strncpy(msg.file_path, file_path, sizeof(msg.file_path) - 1);
        msg.file_path[sizeof(msg.file_path) - 1] = '\0';
    }
    else
    {
        msg.file_path[0] = '\0';
    }

    // 发送到音频队列（非阻塞）
    if (xQueueSend(audio_queue, &msg, 0) != pdTRUE)
    {
        ESP_LOGW(TAG, "Audio command queue full, command dropped");
        return false;
    }

    return true;
}



void MyAudio::audio_task(void *parameter)
{
    ESP_LOGD(TAG, "Audio processing task started on core0");

    audio_message_t msg;

    while (true)
    {
        // 1. 检查音频命令队列
        if (xQueueReceive(audio_queue, &msg, pdMS_TO_TICKS(0)) == pdTRUE)
        {
            process_audio_command(&msg);
        }

        // 2. 处理音频播放循环
        audio_player.loop();

        // 3. 检查播放状态
        if (current_state == AUDIO_STATE_PLAYING && !audio_player.isRunning())
        {
            current_state = AUDIO_STATE_IDLE;
            ESP_LOGD(TAG, "Playback completed, state changed to IDLE");
        }

        // 4. 适当的任务延时
        vTaskDelay(pdMS_TO_TICKS(1)); // 1ms延时，保证高响应性
    }
}
