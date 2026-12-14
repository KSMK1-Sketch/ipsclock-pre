# Page 目录 - LVGL页面管理系统

## 📁 目录结构

```
page/
├── page.h                    # 页面系统头文件
├── page.cpp                  # 页面系统入口，注册所有页面
├── page_menu/                # 主菜单页面（原 ui_Screen1）
│   ├── page_menu.h           # 主菜单头文件
│   └── page_menu.cpp         # 主菜单实现
├── page_settings/            # 设置页面（原 ui_Screen2）
│   ├── page_settings.h       # 设置页面头文件
│   └── page_settings.cpp     # 设置页面实现
├── page1/                    # 示例页面1（可删除）
├── page2/                    # 示例页面2（可删除）
└── sources/                  # 共享资源文件
    ├── ui_font_Font30.c      # 字体资源
    └── ui_img_253977414.c    # 光标图片资源
```

## ✅ 已完成的迁移

### 1. 主菜单页面（page_menu）
- ✅ 从 `ui/ui_Screen1.c` 迁移完成
- ✅ 包含所有菜单项：
  - TIME
  - 12/24/DATE
  - ALBUM
  - TIME\nALBUM
  - TIME\nWEATHER
  - TIMER
  - POMODORO\nTIMER
- ✅ 光标旋转动画已集成
- ✅ 使用lvgl-pm生命周期管理

### 2. 设置页面（page_settings）
- ✅ 从 `ui/ui_Screen2.c` 迁移完成
- ✅ 包含所有设置项：
  - TIME
  - SETTING
  - TIME\nFORMAT
  - ALARM
  - SLEEP
  - WIFI\nHOTSPOT
  - WIFI\nSTATUS
- ✅ 光标旋转动画已集成
- ✅ 使用lvgl-pm生命周期管理

### 3. 光标动画功能
- ✅ 从 `ui/ui.c` 的 `select_Animation()` 迁移
- ✅ 分别集成到 `page_menu` 和 `page_settings`
- ✅ 支持自定义延迟参数
- ✅ 自动内存管理（动画结束时释放）

### 4. 资源文件
- ✅ 字体和图片已存在于 `page/sources/` 目录
- ✅ 外部声明方式保持不变

## 🚀 使用方法

### 在 main.cpp 中调用

```cpp
#include "page/page.h"

void setup() {
    // ... 初始化LVGL等
    
    // 启动页面系统
    app_start();
    
    // ... 其他初始化
}
```

### 页面导航

```cpp
// 打开主菜单（页面ID: 0）
lv_pm_open_page(0, &options);

// 打开设置页面（页面ID: 1）
lv_pm_open_page(1, &options);

// 返回上一页
lv_pm_back();
```

## 📋 页面生命周期

每个页面都实现了完整的生命周期：

1. **onLoad** - 页面加载时创建所有UI对象
2. **unLoad** - 页面卸载时清理资源

### 示例：添加新页面

```cpp
// 1. 创建页面目录和文件
page/
└── page_new/
    ├── page_new.h
    └── page_new.cpp

// 2. 实现页面函数
void page_new_onLoad(lv_obj_t *page) {
    // 创建UI对象
}

void page_new_unLoad(lv_obj_t *page) {
    // 清理资源
}

// 3. 在 page.cpp 中注册
lv_pm_page_t *page_new = lv_pm_create_page(2);
page_new->onLoad = page_new_onLoad;
page_new->unLoad = page_new_unLoad;
```

## 🎨 动画效果

### 光标旋转动画

- 每次旋转2圈（720度）
- 使用过冲缓动曲线（overshoot）
- 动画时长：1秒
- 循环间隔：5秒
- 自动无限循环

### 页面切换动画

- 支持滑动动画（LV_PM_ANIMA_SLIDE）
- 支持无动画（LV_PM_ANIMA_NONE）
- 可配置动画方向

## 🔧 代码规范

- 使用C++规范（.cpp/.h文件）
- 遵循项目注释规范
- 作者标记为：silly
- LVGL对象使用智能指针管理

## ⚠️ 注意事项

1. **资源文件路径**：所有资源文件必须放在 `page/sources/` 目录
2. **页面ID唯一性**：每个页面的ID必须唯一（0-9）
3. **内存管理**：挂载在page下的LVGL对象会自动释放
4. **动画清理**：在unLoad中需要手动停止动画

## 📦 依赖库

- **lvgl-pm**：LVGL页面管理库（lib/lvgl-pm）
- **LVGL 8.3.x**：UI框架

## 🗑️ 可删除的文件

迁移完成后，以下文件/目录可以删除：

- `src/ui/` - 整个ui目录（SquareLine Studio生成的代码）
- `src/page/page1/` - 示例页面1
- `src/page/page2/` - 示例页面2

## 📝 TODO

- [ ] 实现其他功能页面（时钟、相册、天气、计时器、番茄钟）
- [ ] 添加页面间数据传递机制
- [ ] 优化动画性能
- [ ] 添加页面缓存机制

---

*迁移完成时间：2025-10*  
*作者：silly*

