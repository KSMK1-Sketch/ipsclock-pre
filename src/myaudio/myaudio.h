#ifndef MYAUDIO_H
#define MYAUDIO_H

#include <Arduino.h>
#include <Audio.h>
#include <WM8978.h>
#include <LittleFS.h>
 

// T-Audio 1.6 WM8978 硬件引脚定义
#define AUDIO_I2C_SDA 33  // WM8978 I2C 数据线
#define AUDIO_I2C_SCL 25  // WM8978 I2C 时钟线
#define AUDIO_I2S_BCK 0   // I2S 位时钟
#define AUDIO_I2S_WS 13   // I2S 字选择
#define AUDIO_I2S_DOUT 32 // I2S 数据输出

// 音频命令类型 - 独立的音频消息接口
typedef enum
{
    AUDIO_CMD_PLAY = 0,   // 播放指定文件
    AUDIO_CMD_STOP,       // 停止播放
    AUDIO_CMD_PAUSE,      // 暂停播放
    AUDIO_CMD_RESUME,     // 恢复播放
    AUDIO_CMD_SET_VOLUME, // 设置音量
    AUDIO_CMD_MAX
} audio_cmd_t;

// 音频播放状态
typedef enum
{
    AUDIO_STATE_IDLE = 0, // 空闲状态
    AUDIO_STATE_PLAYING,  // 正在播放
    AUDIO_STATE_PAUSED,   // 已暂停
    AUDIO_STATE_ERROR     // 错误状态
} audio_state_t;

// 音频消息结构 - 独立的消息系统
typedef struct
{
    audio_cmd_t cmd;     // 音频命令
    char file_path[128]; // 文件路径
    uint8_t volume;      // 音量参数 (0-100)
} audio_message_t;

// 音频模块接口类 - 简洁设计
class MyAudio
{
public:
    // === 核心接口 ===

    // 初始化音频系统
    static bool init(void);

    // 启动音频任务（在core0运行）
    static bool start_task(void);

    // === 播放控制接口 ===

    // 播放指定音乐文件（非阻塞）
    static bool play_file(const char *file_path);

    // 停止播放
    static void stop(void);

    // 暂停播放
    static void pause(void);

    // 恢复播放
    static void resume(void);

    // === 状态查询接口 ===

    // 获取当前播放状态
    static audio_state_t get_state(void);

    // 检查是否正在播放
    static bool is_playing(void) { return get_state() == AUDIO_STATE_PLAYING; }

    // 检查是否空闲
    static bool is_idle(void) { return get_state() == AUDIO_STATE_IDLE; }

    // === 音量控制接口 ===

    // 设置主音量 (0-100)
    static void set_volume(uint8_t volume);

    // 获取当前音量
    static uint8_t get_volume(void) { return current_volume; }

    // 设置扬声器音量 (0-63, WM8978特有)
    static void set_speaker_volume(uint8_t volume);

private:
    // === 内部实现 ===

    // 音频任务函数（运行在core0）
    static void audio_task(void *parameter);

    // 硬件初始化
    static bool init_hardware(void);

    // 处理音频命令
    static void process_audio_command(const audio_message_t *msg);

    // 发送音频命令（线程安全）
    static bool send_audio_command(audio_cmd_t cmd, const char *file_path = nullptr, uint8_t volume = 0);

    // === 静态成员变量 ===

    // 音频硬件对象
    static Audio audio_player; // ESP32-audioI2S播放器
    static WM8978 audio_codec; // WM8978音频编解码器

    // 独立的音频消息队列
    static QueueHandle_t audio_queue;

    // 任务句柄
    static TaskHandle_t audio_task_handle;

    // 状态变量
    static audio_state_t current_state;
    static uint8_t current_volume; // 当前音量 (0-100)
    static uint8_t speaker_volume; // 扬声器音量 (0-63)
    static bool audio_initialized; // 初始化状态
};

#endif // MYAUDIO_H