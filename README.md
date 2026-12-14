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

### 2026-11-16: 订阅者计数模式添加自动更新功能 ✨
- ✅ **双定时器架构**：显示更新和网络请求分离
  - 显示更新定时器：1秒更新一次，从 MyConfig 读取并刷新显示
  - 网络请求定时器：60秒更新一次，发送 HTTP 请求获取最新数据
- ✅ 根据配置的平台（Bilibili/YouTube）自动选择API
- ✅ 支持千位分隔符格式化显示粉丝数
- ✅ 页面加载时立即发送网络请求获取最新数据
- ✅ 异步HTTP请求，不阻塞UI显示

**修改的文件：**
- `src/page/page_mode/page_mode_counter.cpp` - 添加双定时器架构和显示更新函数

**技术实现：**
- **显示更新定时器**：1秒（1000ms），频繁刷新显示
- **网络请求定时器**：60秒（60000ms），定期获取最新数据
- 使用 `MyHttpRequest::getBilibiliFans()` 和 `MyHttpRequest::getYoutubeSubscribers()`
- 自动从 `MyConfig` 读取平台配置和粉丝数
- 支持百万级粉丝数格式化显示（例：1,234,567）

### 2026-11-13: 添加矩阵雨模式 ✨
- ✅ 创建 `page_mode_matrix_rain` 模块，实现科幻风格矩阵雨动画
- ✅ 在定时器中调用 `MyLVGL::init_matrix_rain()` 更新动画
- ✅ 集成到模式页面系统中，支持完整的生命周期管理
- ✅ 矩阵雨模式ID: 9 (DISPLAY_MODE_MATRIX_RAIN)

**新增文件：**
- `src/page/page_mode/page_mode_matrix_rain.h` - 矩阵雨模式头文件
- `src/page/page_mode/page_mode_matrix_rain.cpp` - 矩阵雨模式实现

**修改的文件：**
- `src/page/page_mode/page_mode.cpp` - 添加矩阵雨模式支持（onLoad、didAppear、unLoad）
- `README.md` - 更新功能说明

**技术实现：**
- 定时器周期：100ms
- 使用现有的MyLVGL::init_matrix_rain()函数
- 遵循项目模块化设计规范

### 2026-11-10: 添加表盘样式选择页面
- ✅ 创建 `page_style` 页面，提供表盘样式选择功能
- ✅ 6个按钮对应默认表盘和自定义表盘1-5
- ✅ 每个按钮铺满一个物理屏幕（240x240）
- ✅ 支持按键导航：LEFT/RIGHT切换选项，ENTER选择，ESC返回
- ✅ 从 `page_mode` 按 RIGHT 键进入表盘样式页面
- ✅ 注册为页面ID: 4
- ✅ 光标动画支持

**页面导航关系：**
- `page_mode` (ID: 2) → LEFT: `page_menu` (ID: 0)
- `page_mode` (ID: 2) → RIGHT: `page_style` (ID: 4) ✨新增
- `page_mode` (ID: 2) → ENTER: `page_settings` (ID: 1)
- `page_style` (ID: 4) → ESC: 返回 `page_mode` (ID: 2)

**新增文件：**
- `src/page/page_style/page_style.h` - 表盘样式页面头文件
- `src/page/page_style/page_style.cpp` - 表盘样式页面实现

**修改的文件：**
- `src/page/page.h` - 添加 page_style.h 引用
- `src/page/page.cpp` - 注册 page_style 页面（ID: 4）
- `src/page/page_mode/page_mode.cpp` - 添加 RIGHT 键跳转到 style 页面

### 2026-11-09: 重写Web服务器模块 - 使用MyWiFi提供的WebServer
- ✅ 从ESPAsyncWebServer迁移到ESP32原生WebServer库
- ✅ 使用MyWiFi提供的WebServer指针，共享WiFiManager服务器实例
- ✅ 保持所有原有功能：静态资源服务、哈希资源映射、CORS支持
- ✅ 实现自定义的gzip文件发送函数
- ✅ 支持静态资源目录（/default, /custom1-5）
- ✅ 支持前端哈希文件映射（app-*.js, chunks-*.js, style-*.css）
- ✅ 与WiFiManager无缝集成，无需独立服务器实例

**修改的文件：**
- `src/mywebserver/mywebserver.h` - 重写头文件，使用WebServer指针
- `src/mywebserver/mywebserver.cpp` - 重写实现，使用WiFiManager的服务器

**技术要点：**
- `MyWebServer::init()`需要传入`MyWiFi::get_webserver()`的返回值
- 所有路由注册到WiFiManager的Web服务器上
- WiFiManager自动处理服务器的`handleClient()`
- 实现了`sendFileGzipped()`辅助函数处理压缩文件
- 启用了CORS支持（`enableCORS(true)`）
- 指针安全检查，所有函数都验证`web_server_ptr`非空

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


