/******************************************************************
 * 文 件 名 称：myconfig.h
 * 文 件 说 明：系统配置管理器头文件（静态类）
 * 作       者：silly
 * 备       注：统一管理所有NVS配置项，提供简洁、安全、高效的API
 ******************************************************************/

#ifndef MYCONFIG_H
#define MYCONFIG_H 

#include "myconfig_core.h"

/******************************************************************
 * 类 名 称：MyConfig
 * 类 说 明：配置管理器静态类（基于互斥锁的线程安全实现）
 * 作    者：silly
 * 备    注：
 *   - 读操作：互斥锁保护，直接读缓存
 *   - 写操作：互斥锁保护，立即更新缓存和NVS
 *   - 线程安全：所有操作都由互斥锁保护
 ******************************************************************/
class MyConfig
{
public:
    // ==================== 初始化 ====================

    /******************************************************************
     * 函 数 名 称：init
     * 函 数 说 明：初始化配置管理器
     * 函 数 形 参：无
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：初始化NVS，创建互斥锁，从NVS加载配置
     ******************************************************************/
    static bool init();

    // ==================== 配置项接口 ====================

    /******************************************************************
     * 函 数 名 称：getTimeFormat
     * 函 数 说 明：获取时间格式
     * 函 数 形 参：无
     * 函 数 返 回：true=24H, false=12H
     * 作       者：silly
     * 备       注：互斥锁保护，直接读缓存
     ******************************************************************/
    static bool getTimeFormat();

    /******************************************************************
     * 函 数 名 称：setTimeFormat
     * 函 数 说 明：设置时间格式
     * 函 数 形 参：value - true=24H, false=12H, save - 是否保存到NVS
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，立即更新缓存和NVS
     ******************************************************************/
    static bool setTimeFormat(bool value, bool save = true);

    static bool getAlarmEnabled();
    static bool setAlarmEnabled(bool value, bool save = true);

    static bool getSleepEnabled();
    static bool setSleepEnabled(bool value, bool save = true);

    /******************************************************************
     * 函 数 名 称：getDisplayMode
     * 函 数 说 明：获取当前显示模式
     * 函 数 形 参：无
     * 函 数 返 回：当前显示模式（0-8），0=TIME
     * 作       者：silly
     * 备       注：互斥锁保护，直接读缓存
     ******************************************************************/
    static uint8_t getDisplayMode();

    /******************************************************************
     * 函 数 名 称：setDisplayMode
     * 函 数 说 明：设置当前显示模式
     * 函 数 形 参：mode - 显示模式（0-8）, save - 是否保存到NVS
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，立即更新缓存和NVS
     ******************************************************************/
    static bool setDisplayMode(uint8_t mode, bool save = true);

    /******************************************************************
     * 函 数 名 称：getApName
     * 函 数 说 明：获取AP热点名称
     * 函 数 形 参：buffer - 输出缓冲区, size - 缓冲区大小
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，从缓存读取
     ******************************************************************/
    static bool getApName(char *buffer, size_t size);

    /******************************************************************
     * 函 数 名 称：setApName
     * 函 数 说 明：设置AP热点名称
     * 函 数 形 参：name - AP名称, save - 是否保存到NVS
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，立即更新缓存和NVS
     ******************************************************************/
    static bool setApName(const char *name, bool save = true);

    /******************************************************************
     * 函 数 名 称：getApPassword
     * 函 数 说 明：获取AP热点密码
     * 函 数 形 参：buffer - 输出缓冲区, size - 缓冲区大小
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，从缓存读取
     ******************************************************************/
    static bool getApPassword(char *buffer, size_t size);

    /******************************************************************
     * 函 数 名 称：setApPassword
     * 函 数 说 明：设置AP热点密码
     * 函 数 形 参：password - AP密码, save - 是否保存到NVS
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，立即更新缓存和NVS
     ******************************************************************/
    static bool setApPassword(const char *password, bool save = true);

    /******************************************************************
     * 函 数 名 称：resetAp
     * 函 数 说 明：重置AP热点配置到默认值
     * 函 数 形 参：无
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，恢复AP名称和密码到出厂默认值并保存
     ******************************************************************/
    static bool resetAp();

    // ==================== 批量操作 ====================

    /******************************************************************
     * 函 数 名 称：saveAll
     * 函 数 说 明：保存所有配置到NVS
     * 函 数 形 参：无
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，批量保存
     ******************************************************************/
    static bool saveAll();

    /******************************************************************
     * 函 数 名 称：resetToDefault
     * 函 数 说 明：恢复所有配置到出厂默认值
     * 函 数 形 参：无
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：互斥锁保护，清除NVS并重置缓存
     ******************************************************************/
    static bool resetToDefault();

private:
    // ==================== 配置相关 ====================
    // NVS命名空间
    static constexpr const char *NVS_NAMESPACE = "Config";

    // NVS键名定义
    static constexpr const char *KEY_TIME_FORMAT = "time_fmt";
    static constexpr const char *KEY_ALARM_ENABLED = "alarm_en";
    static constexpr const char *KEY_SLEEP_ENABLED = "sleep_en";
    static constexpr const char *KEY_DISPLAY_MODE = "disp_mode";
    static constexpr const char *KEY_AP_NAME = "ap_name";    // AP热点名称
    static constexpr const char *KEY_AP_PASSWORD = "ap_pwd"; // AP热点密码

    // 配置缓存结构体
    struct ConfigCache
    {
        bool time_format;     // 时间格式：true=24H, false=12H
        bool alarm_enabled;   // 闹钟开关：true=ON, false=OFF
        bool sleep_enabled;   // 睡眠模式：true=ON, false=OFF
        uint8_t display_mode; // 当前显示模式：0-8，默认0=TIME
        char ap_name[33];     // AP热点名称：最多32字符+'\0'
        char ap_password[65]; // AP热点密码：最多64字符+'\0'
    };

    static ConfigCache cache;       // 静态配置缓存
    static bool cache_loaded;       // 静态缓存加载标志
    static SemaphoreHandle_t mutex; // 互斥锁

    // ==================== 内部函数 ====================

    /******************************************************************
     * 函 数 名 称：loadFromNVS
     * 函 数 说 明：从NVS加载所有配置到缓存
     * 函 数 形 参：无
     * 函 数 返 回：true=成功, false=失败
     * 作       者：silly
     * 备       注：在init()中调用，直接调用MyConfigCore接口
     ******************************************************************/
    static bool loadFromNVS();
};

#endif // MYCONFIG_H
