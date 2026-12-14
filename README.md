# ESP32 IPS Clock 项目

## 项目简介
这是一个基于ESP32的智能时钟项目，使用IPS屏幕显示，支持多种显示模式、音频播放、按键交互等功能。

## 硬件平台
- **主控芯片**: ESP32
- **开发框架**: Arduino + ESP-IDF
- **CPU频率**: 240MHz
- **Flash频率**: 80MHz

## 主要功能模块

### 1. 显示模块 (MyLVGL)
- 使用LVGL 8.3.9图形库
- TFT_eSPI驱动IPS屏幕
- 支持多页面管理系统
- 动画和光标特效

### 2. 音频模块 (MyAudio)
- WM8978音频芯片驱动
- ESP32-audioI2S音频解码
- 支持WAV等格式播放
- 启动音效提示

### 3. 按键模块 (MyButton)
- 硬件按键检测
- 支持短按、长按等事件
- 按键防抖处理

### 4. 配置管理模块 (MyConfig)
- 基于NVS的持久化存储
- 线程安全的配置缓存
- 支持以下配置项：
  - 时间格式 (12H/24H)
  - 闹钟开关
  - 睡眠模式开关
  - 显示模式 (0-8)
  - AP热点名称和密码

### 5. 文件系统
- 使用LittleFS文件系统
- 存储音频文件、字体、图片等资源

### 6. 页面系统
- **主菜单页面**: 模式选择
- **设置页面**: 系统配置
- **时间设置页面**: 时间调整
- **模式页面**: 不同显示模式
- **光标动画**: 页面间切换动画

## 项目结构
```
src/
├── main.cpp                    # 主程序入口
├── myaudio/                    # 音频模块
│   ├── myaudio.h
│   └── myaudio.cpp
├── mybtn/                      # 按键模块
│   ├── mybtn.h
│   └── mybtn.cpp
├── myconfig/                   # 配置管理模块
│   ├── myconfig.h
│   ├── myconfig.cpp
│   ├── myconfig_core.h
│   └── myconfig_core.cpp
├── mylvgl/                     # LVGL显示模块
│   ├── mylvgl.h
│   ├── mylvgl.cpp
│   ├── mylvgl_fs.h             # 文件系统接口
│   ├── mylvgl_fs.cpp
│   ├── mylvgl_screen.h         # 屏幕驱动
│   └── mylvgl_screen.cpp
└── page/                       # 页面系统
    ├── page.h
    ├── page.cpp
    ├── anima/                  # 动画
    │   ├── anima_cursor.h
    │   └── anima_cursor.cpp
    ├── page_menu/              # 菜单页面
    ├── page_settings/          # 设置页面
    ├── page_mode/              # 模式页面
    ├── page_time_setting/      # 时间设置页面
    └── sources/                # 字体和图片资源
```

## 系统启动流程

1. **初始化配置管理器** - 加载NVS配置
2. **初始化文件系统** - 挂载LittleFS
3. **初始化LVGL** - 配置屏幕显示
4. **初始化音频** - 配置音频芯片
5. **初始化按键** - 配置按键检测
6. **创建UI** - 启动页面管理系统
7. **启动任务** - 启动音频和LVGL的FreeRTOS任务
8. **播放启动音效** - 系统就绪提示

## 内存管理
项目实现了完善的内存监控机制：
- 启动阶段每个模块初始化后检查内存
- 运行时每60秒监控一次内存状态
- 显示空闲堆内存和最小空闲水位线

## 依赖库
```ini
lvgl/lvgl@8.3.9                      # LVGL图形库
bodmer/TFT_eSPI@^2.5.43              # 屏幕驱动
celliesprojects/wm8978-esp32@^1.0.5  # 音频芯片驱动
esphome/ESP32-audioI2S@^2.2.0        # 音频I2S库
bodmer/TJpg_Decoder@^1.1.0           # JPEG解码器
```

## 最近更新

### 2026-11-01: 移除WiFi模块
- ✅ 移除了 `mywifi` 模块的所有引用
- ✅ 使用ESP32原生API (`esp_mac.h`) 直接获取MAC地址
- ✅ 配置管理器改用本地MAC地址生成默认AP名称
- ✅ 设置页面的WiFi状态显示改为 "DISABLED"
- ✅ 移除了WiFiManager库依赖
- ✅ 系统更加轻量化，启动更快

**修改的文件：**
- `src/main.cpp` - 移除WiFi头文件和状态检查代码
- `src/myconfig/myconfig.h` - 移除WiFi头文件引用
- `src/myconfig/myconfig.cpp` - 添加本地MAC地址获取函数
- `src/page/page.h` - 移除WiFi头文件引用
- `src/page/page_settings/page_settings_action.cpp` - WiFi状态显示改为DISABLED

## 编译和上传
```bash
# 编译项目
pio run

# 上传到开发板
pio run --target upload

# 串口监控
pio device monitor
```

## 开发环境
- **PlatformIO**: ESP32开发
- **Arduino框架**: 简化API
- **日志级别**: INFO
- **串口波特率**: 115200
- **上传波特率**: 921600

## 作者
silly - ESP32嵌入式系统开发

## 备注
- 所有代码均包含详细的中文注释
- 遵循ESP-IDF和Arduino最佳实践
- 注重内存优化和线程安全
- 模块化设计，便于维护和扩展


