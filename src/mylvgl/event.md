# 📚 LVGL 事件系统 API 总结

基于 `lv_event.h` 的完整文档整理

---

## 🎯 一、事件类型 (`lv_event_code_t`)

### 1. **输入设备事件** (Input Device Events)

| 事件代码 | 值 | 触发时机 | 说明 |
|---------|---|---------|------|
| `LV_EVENT_PRESSED` | 1 | 按下瞬间 | 对象被按下 |
| `LV_EVENT_PRESSING` | 2 | 按下持续期间 | 对象正在被按下（持续触发）|
| `LV_EVENT_PRESS_LOST` | 3 | 按住后移出 | 按住对象但光标/手指滑出 |
| `LV_EVENT_SHORT_CLICKED` | 4 | 短按后松开 | 短时间按下后释放（不滚动时）|
| `LV_EVENT_LONG_PRESSED` | 5 | 长按达到阈值 | 按住达到 `long_press_time`（不滚动时）|
| `LV_EVENT_LONG_PRESSED_REPEAT` | 6 | 长按后周期触发 | 长按后每 `long_press_repeat_time` 触发 |
| `LV_EVENT_CLICKED` ⭐ | 7 | 松开时 | **释放时触发（不管是否长按）** |
| `LV_EVENT_RELEASED` | 8 | 松开时 | 所有情况下释放时都触发 |
| `LV_EVENT_SCROLL_BEGIN` | 9 | 滚动开始 | 滚动开始 |
| `LV_EVENT_SCROLL_END` | 10 | 滚动结束 | 滚动结束 |
| `LV_EVENT_SCROLL` | 11 | 滚动中 | 滚动过程中 |
| `LV_EVENT_GESTURE` | 12 | 检测到手势 | 手势识别 |
| `LV_EVENT_KEY` ⭐ | 13 | 按键按下 | **键盘按键按下** |
| `LV_EVENT_FOCUSED` | 14 | 获得焦点 | 对象获得焦点 |
| `LV_EVENT_DEFOCUSED` | 15 | 失去焦点 | 对象失去焦点 |
| `LV_EVENT_LEAVE` | 16 | 离开但仍选中 | 失去焦点但仍被选中 |
| `LV_EVENT_HIT_TEST` | 17 | 命中测试 | 高级命中测试 |

### 2. **绘制事件** (Drawing Events)

| 事件代码 | 说明 |
|---------|------|
| `LV_EVENT_COVER_CHECK` | 检查对象是否完全覆盖某区域 |
| `LV_EVENT_REFR_EXT_DRAW_SIZE` | 获取额外绘制区域（如阴影）|
| `LV_EVENT_DRAW_MAIN_BEGIN` | 主绘制阶段开始 |
| `LV_EVENT_DRAW_MAIN` | 执行主绘制 |
| `LV_EVENT_DRAW_MAIN_END` | 主绘制阶段结束 |
| `LV_EVENT_DRAW_POST_BEGIN` | 后绘制阶段开始（所有子对象绘制完成后）|
| `LV_EVENT_DRAW_POST` | 执行后绘制 |
| `LV_EVENT_DRAW_POST_END` | 后绘制阶段结束 |
| `LV_EVENT_DRAW_PART_BEGIN` | 部件绘制开始 |
| `LV_EVENT_DRAW_PART_END` | 部件绘制结束 |

### 3. **特殊事件** (Special Events)

| 事件代码 | 说明 |
|---------|------|
| `LV_EVENT_VALUE_CHANGED` | 对象值改变（如滑块移动）|
| `LV_EVENT_INSERT` | 文本插入 |
| `LV_EVENT_REFRESH` | 刷新通知 |
| `LV_EVENT_READY` | 进程完成 |
| `LV_EVENT_CANCEL` | 进程取消 |

### 4. **其他事件** (Other Events)

| 事件代码 | 说明 |
|---------|------|
| `LV_EVENT_DELETE` | 对象正在被删除 |
| `LV_EVENT_CHILD_CHANGED` | 子对象改变（增删或位置大小变化）|
| `LV_EVENT_CHILD_CREATED` | 子对象创建（冒泡到所有父对象）|
| `LV_EVENT_CHILD_DELETED` | 子对象删除（冒泡到所有父对象）|
| `LV_EVENT_SCREEN_UNLOAD_START` | 屏幕卸载开始 |
| `LV_EVENT_SCREEN_LOAD_START` | 屏幕加载开始 |
| `LV_EVENT_SCREEN_LOADED` | 屏幕已加载 |
| `LV_EVENT_SCREEN_UNLOADED` | 屏幕已卸载 |
| `LV_EVENT_SIZE_CHANGED` | 对象尺寸改变 |
| `LV_EVENT_STYLE_CHANGED` | 对象样式改变 |
| `LV_EVENT_LAYOUT_CHANGED` | 布局改变 |
| `LV_EVENT_GET_SELF_SIZE` | 获取控件内部尺寸 |

### 5. **特殊标志**

| 标志 | 值 | 说明 |
|-----|---|------|
| `LV_EVENT_ALL` | 0 | 监听所有事件 |
| `LV_EVENT_PREPROCESS` | 0x80 | 标志位，事件在类默认处理前执行 |

---

## 📡 二、事件发送 API

### 1. **发送事件**
```cpp
lv_res_t lv_event_send(lv_obj_t *obj, lv_event_code_t event_code, void *param);
```
- **功能**: 向对象发送事件
- **参数**:
  - `obj`: 目标对象指针
  - `event_code`: 事件类型（如 `LV_EVENT_CLICKED`）
  - `param`: 事件参数（通常为 `NULL`）
- **返回**: `LV_RES_OK` 对象未删除 / `LV_RES_INV` 对象已在事件中删除

**示例**:
```cpp
lv_event_send(button, LV_EVENT_CLICKED, NULL);
```

### 2. **调用祖先类事件处理**
```cpp
lv_res_t lv_obj_event_base(const lv_obj_class_t *class_p, lv_event_t *e);
```
- **功能**: 控件内部调用祖先类的事件处理器
- **用途**: 继承和扩展控件事件处理

---

## 🎣 三、事件注册/移除 API

### 1. **注册事件回调**
```cpp
lv_event_dsc_t* lv_obj_add_event_cb(
    lv_obj_t *obj, 
    lv_event_cb_t event_cb, 
    lv_event_code_t filter, 
    void *user_data
);
```
- **功能**: 为对象添加事件处理函数
- **参数**:
  - `obj`: 对象指针
  - `event_cb`: 事件回调函数
  - `filter`: 事件过滤器（如 `LV_EVENT_CLICKED`，用 `LV_EVENT_ALL` 接收所有事件）
  - `user_data`: 用户自定义数据
- **返回**: 事件描述符指针

**示例**:
```cpp
// 单个事件
lv_obj_add_event_cb(btn, my_event_handler, LV_EVENT_CLICKED, NULL);

// 多个事件
lv_obj_add_event_cb(btn, my_event_handler, LV_EVENT_FOCUSED, NULL);
lv_obj_add_event_cb(btn, my_event_handler, LV_EVENT_CLICKED, NULL);

// 所有事件
lv_obj_add_event_cb(btn, my_event_handler, LV_EVENT_ALL, NULL);

// 带用户数据
int my_data = 42;
lv_obj_add_event_cb(btn, my_event_handler, LV_EVENT_CLICKED, &my_data);
```

### 2. **移除事件回调**
```cpp
// 移除指定回调函数
bool lv_obj_remove_event_cb(lv_obj_t *obj, lv_event_cb_t event_cb);

// 移除指定回调函数和用户数据
bool lv_obj_remove_event_cb_with_user_data(
    lv_obj_t *obj, 
    lv_event_cb_t event_cb, 
    const void *user_data
);

// 移除指定事件描述符（已废弃）
bool lv_obj_remove_event_dsc(lv_obj_t *obj, lv_event_dsc_t *event_dsc);
```

### 3. **获取用户数据**
```cpp
void* lv_obj_get_event_user_data(lv_obj_t *obj, lv_event_cb_t event_cb);
```

---

## 🔍 四、事件信息获取 API

### 1. **基础信息获取**
```cpp
// 获取原始目标对象（不受事件冒泡影响）
lv_obj_t* lv_event_get_target(lv_event_t *e);

// 获取当前目标对象（正在处理事件的对象）
lv_obj_t* lv_event_get_current_target(lv_event_t *e);

// 获取事件代码
lv_event_code_t lv_event_get_code(lv_event_t *e);

// 获取事件参数
void* lv_event_get_param(lv_event_t *e);

// 获取用户数据
void* lv_event_get_user_data(lv_event_t *e);
```

**示例**:
```cpp
static void event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target(e);
    void *user_data = lv_event_get_user_data(e);
    
    ESP_LOGI(TAG, "Event: %d on object: %p", code, obj);
}
```

### 2. **输入设备相关**
```cpp
// 获取触发事件的输入设备
lv_indev_t* lv_event_get_indev(lv_event_t *e);

// 获取按键值（仅 LV_EVENT_KEY）
uint32_t lv_event_get_key(lv_event_t *e);
```

**示例**:
```cpp
static void key_event_handler(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_KEY)
    {
        uint32_t key = lv_event_get_key(e);
        
        if (key == LV_KEY_ENTER)
            ESP_LOGI(TAG, "Enter pressed");
        else if (key == LV_KEY_ESC)
            ESP_LOGI(TAG, "Escape pressed");
    }
}
```

### 3. **绘制相关**
```cpp
// 获取绘制部件描述符（LV_EVENT_DRAW_PART_BEGIN/END）
lv_obj_draw_part_dsc_t* lv_event_get_draw_part_dsc(lv_event_t *e);

// 获取绘制上下文（LV_EVENT_DRAW_MAIN/POST）
lv_draw_ctx_t* lv_event_get_draw_ctx(lv_event_t *e);

// 设置额外绘制尺寸（LV_EVENT_REFR_EXT_DRAW_SIZE）
void lv_event_set_ext_draw_size(lv_event_t *e, lv_coord_t size);
```

### 4. **其他信息**
```cpp
// 获取旧尺寸（LV_EVENT_SIZE_CHANGED）
const lv_area_t* lv_event_get_old_size(lv_event_t *e);

// 获取滚动动画（LV_EVENT_SCROLL_BEGIN）
lv_anim_t* lv_event_get_scroll_anim(lv_event_t *e);

// 获取自身尺寸信息（LV_EVENT_GET_SELF_SIZE）
lv_point_t* lv_event_get_self_size_info(lv_event_t *e);

// 获取命中测试信息（LV_EVENT_HIT_TEST）
lv_hit_test_info_t* lv_event_get_hit_test_info(lv_event_t *e);

// 获取覆盖检查区域（LV_EVENT_COVER_CHECK）
const lv_area_t* lv_event_get_cover_area(lv_event_t *e);

// 设置覆盖检查结果（LV_EVENT_COVER_CHECK）
void lv_event_set_cover_res(lv_event_t *e, lv_cover_res_t res);
```

---

## 🛑 五、事件控制 API

### 1. **停止事件冒泡**
```cpp
void lv_event_stop_bubbling(lv_event_t *e);
```
- **功能**: 阻止事件继续向父对象传播
- **用途**: 在事件处理链中间调用

### 2. **停止事件处理**
```cpp
void lv_event_stop_processing(lv_event_t *e);
```
- **功能**: 停止处理当前事件
- **用途**: 在事件处理链中间调用

**示例**:
```cpp
static void event_handler(lv_event_t *e)
{
    if (some_condition)
    {
        // 停止事件继续传播
        lv_event_stop_bubbling(e);
    }
}
```

---

## 🎨 六、自定义事件

### 1. **注册自定义事件 ID**
```cpp
uint32_t lv_event_register_id(void);
```

**示例**:
```cpp
// 全局变量
uint32_t LV_EVENT_CUSTOM_ACTION = 0;

void setup()
{
    // 注册自定义事件
    LV_EVENT_CUSTOM_ACTION = lv_event_register_id();
}

void trigger_custom_event(lv_obj_t *obj)
{
    // 发送自定义事件
    lv_event_send(obj, LV_EVENT_CUSTOM_ACTION, NULL);
}

static void event_handler(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CUSTOM_ACTION)
    {
        ESP_LOGI(TAG, "Custom event triggered!");
    }
}
```

---

## 💡 七、实际使用示例

### 示例 1：基础按钮事件
```cpp
static void btn_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target(e);
    
    if (code == LV_EVENT_CLICKED)
    {
        ESP_LOGI(TAG, "Button clicked!");
    }
}

// 创建按钮并注册事件
lv_obj_t *btn = lv_btn_create(lv_scr_act());
lv_obj_add_event_cb(btn, btn_event_handler, LV_EVENT_CLICKED, NULL);
```

### 示例 2：多事件监听
```cpp
static void multi_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target(e);
    
    switch (code)
    {
        case LV_EVENT_FOCUSED:
            ESP_LOGD(TAG, "Object focused");
            lv_obj_set_style_border_color(obj, lv_color_hex(0xFF0000), 0);
            break;
            
        case LV_EVENT_DEFOCUSED:
            ESP_LOGD(TAG, "Object defocused");
            lv_obj_set_style_border_color(obj, lv_color_hex(0x000000), 0);
            break;
            
        case LV_EVENT_CLICKED:
            ESP_LOGD(TAG, "Object clicked");
            break;
    }
}

// 注册多个事件
lv_obj_add_event_cb(obj, multi_event_handler, LV_EVENT_FOCUSED, NULL);
lv_obj_add_event_cb(obj, multi_event_handler, LV_EVENT_DEFOCUSED, NULL);
lv_obj_add_event_cb(obj, multi_event_handler, LV_EVENT_CLICKED, NULL);
```

### 示例 3：键盘按键处理
```cpp
static void key_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if (code == LV_EVENT_KEY)
    {
        uint32_t key = lv_event_get_key(e);
        
        switch (key)
        {
            case LV_KEY_ENTER:
                ESP_LOGI(TAG, "Enter key pressed");
                break;
            case LV_KEY_ESC:
                ESP_LOGI(TAG, "Escape key pressed");
                break;
            case LV_KEY_LEFT:
                ESP_LOGI(TAG, "Left key pressed");
                break;
            case LV_KEY_RIGHT:
                ESP_LOGI(TAG, "Right key pressed");
                break;
            default:
                ESP_LOGD(TAG, "Other key: %lu", key);
                break;
        }
    }
}

lv_obj_add_event_cb(obj, key_event_handler, LV_EVENT_KEY, NULL);
```

### 示例 4：带用户数据的事件
```cpp
typedef struct {
    int id;
    const char *name;
} button_data_t;

static void btn_event_with_data(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    button_data_t *data = (button_data_t*)lv_event_get_user_data(e);
    
    if (code == LV_EVENT_CLICKED)
    {
        ESP_LOGI(TAG, "Button %d (%s) clicked", data->id, data->name);
    }
}

// 创建按钮并传递用户数据
button_data_t btn1_data = {1, "Button 1"};
lv_obj_t *btn1 = lv_btn_create(lv_scr_act());
lv_obj_add_event_cb(btn1, btn_event_with_data, LV_EVENT_CLICKED, &btn1_data);

button_data_t btn2_data = {2, "Button 2"};
lv_obj_t *btn2 = lv_btn_create(lv_scr_act());
lv_obj_add_event_cb(btn2, btn_event_with_data, LV_EVENT_CLICKED, &btn2_data);
```

### 示例 5：滑块值变化
```cpp
static void slider_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *slider = lv_event_get_target(e);
    
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        int32_t value = lv_slider_get_value(slider);
        ESP_LOGI(TAG, "Slider value: %d", value);
    }
}

lv_obj_t *slider = lv_slider_create(lv_scr_act());
lv_obj_add_event_cb(slider, slider_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
```

### 示例 6：长短按区分
```cpp
static void long_short_press_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target(e);
    
    if (code == LV_EVENT_SHORT_CLICKED)
    {
        ESP_LOGI(TAG, "Short click - Quick action");
        // 快速操作
    }
    else if (code == LV_EVENT_LONG_PRESSED)
    {
        ESP_LOGI(TAG, "Long press - Settings");
        // 进入设置
    }
}

lv_obj_add_event_cb(obj, long_short_press_handler, LV_EVENT_SHORT_CLICKED, NULL);
lv_obj_add_event_cb(obj, long_short_press_handler, LV_EVENT_LONG_PRESSED, NULL);
```

---

## 📊 八、事件触发时机对比表

### 用户操作与事件序列

| 用户操作 | 触发的事件序列 |
|---------|--------------|
| **快速点击** | PRESSED → PRESSING → SHORT_CLICKED → CLICKED → RELEASED |
| **长按** | PRESSED → PRESSING → LONG_PRESSED → CLICKED → RELEASED |
| **长按重复** | PRESSED → PRESSING → LONG_PRESSED → LONG_PRESSED_REPEAT → ... → CLICKED → RELEASED |
| **按下后滑出** | PRESSED → PRESSING → PRESS_LOST → RELEASED |
| **按下后滚动** | PRESSED → PRESSING → SCROLL_BEGIN → SCROLL → SCROLL_END → RELEASED |
| **键盘按键** | KEY |
| **获得焦点** | FOCUSED |
| **失去焦点** | DEFOCUSED |

---

## 🎯 九、常用事件选择指南

### 1. **按钮点击**
| 需求 | 推荐事件 | 原因 |
|-----|---------|------|
| 普通点击 | `LV_EVENT_CLICKED` | 松开触发，防误触，不区分长短按 |
| 需要立即响应 | `LV_EVENT_PRESSED` | 按下立即响应 |
| 只响应短按 | `LV_EVENT_SHORT_CLICKED` | 长按不触发 |
| 区分长短按 | `SHORT_CLICKED` + `LONG_PRESSED` | 不同功能 |

### 2. **键盘导航**
| 需求 | 推荐事件 |
|-----|---------|
| 处理按键 | `LV_EVENT_KEY` |
| 焦点高亮 | `LV_EVENT_FOCUSED` + `LV_EVENT_DEFOCUSED` |

### 3. **值变化监听**
| 控件类型 | 推荐事件 |
|---------|---------|
| 滑块、进度条 | `LV_EVENT_VALUE_CHANGED` |
| 开关、复选框 | `LV_EVENT_VALUE_CHANGED` |
| 下拉框、滚轮 | `LV_EVENT_VALUE_CHANGED` |

### 4. **触摸屏操作**
| 需求 | 推荐事件 |
|-----|---------|
| 点击 | `LV_EVENT_CLICKED` |
| 按住 | `LV_EVENT_PRESSING` |
| 长按 | `LV_EVENT_LONG_PRESSED` |
| 滚动 | `LV_EVENT_SCROLL` |
| 手势 | `LV_EVENT_GESTURE` |

---

## ⚠️ 十、常见陷阱与注意事项

### 1. **CLICKED vs KEY**
```cpp
// ❌ 错误：用 LV_EVENT_KEY 判断所有点击
if (code == LV_EVENT_KEY)
{
    uint32_t key = lv_event_get_key(e);
    if (key == LV_KEY_ENTER)
    {
        // 只能处理键盘ENTER，触摸点击无法响应！
    }
}

// ✅ 正确：用 LV_EVENT_CLICKED 处理所有输入
if (code == LV_EVENT_CLICKED)
{
    // 触摸、鼠标、键盘ENTER都能触发
}
```

### 2. **SHORT_CLICKED vs CLICKED**
```cpp
// ❌ 问题：用户长按无响应
lv_obj_add_event_cb(btn, handler, LV_EVENT_SHORT_CLICKED, NULL);
// 用户如果按久了，松开后不会触发！

// ✅ 推荐：一般情况用 CLICKED
lv_obj_add_event_cb(btn, handler, LV_EVENT_CLICKED, NULL);
// 不管长短按，松开都触发
```

### 3. **滚动干扰点击**
```cpp
// 如果对象可滚动，滚动后不会触发 CLICKED 和 SHORT_CLICKED
// 解决方案：使用 RELEASED 或禁用滚动
if (code == LV_EVENT_RELEASED)
{
    // 无论是否滚动，松开都会触发
}
```

### 4. **事件冒泡**
```cpp
// 子对象的事件会冒泡到父对象
// 如需阻止冒泡：
static void child_event_handler(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        // 处理点击
        lv_event_stop_bubbling(e); // 阻止父对象接收
    }
}
```

### 5. **用户数据生命周期**
```cpp
// ❌ 危险：局部变量的地址
void create_button()
{
    int data = 42;
    lv_obj_add_event_cb(btn, handler, LV_EVENT_CLICKED, &data);
    // 函数返回后，data 被销毁，指针失效！
}

// ✅ 正确：使用全局变量或动态分配
static int global_data = 42;
lv_obj_add_event_cb(btn, handler, LV_EVENT_CLICKED, &global_data);
```

---

## 🔧 十一、调试技巧

### 1. **打印所有事件**
```cpp
static void debug_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    ESP_LOGW(TAG, "Event code: %d", code);
}

// 监听所有事件
lv_obj_add_event_cb(obj, debug_event_handler, LV_EVENT_ALL, NULL);
```

### 2. **事件名称转换**
```cpp
const char* event_code_to_string(lv_event_code_t code)
{
    switch(code)
    {
        case LV_EVENT_PRESSED: return "PRESSED";
        case LV_EVENT_PRESSING: return "PRESSING";
        case LV_EVENT_CLICKED: return "CLICKED";
        case LV_EVENT_RELEASED: return "RELEASED";
        case LV_EVENT_KEY: return "KEY";
        case LV_EVENT_FOCUSED: return "FOCUSED";
        case LV_EVENT_DEFOCUSED: return "DEFOCUSED";
        default: return "UNKNOWN";
    }
}

static void debug_event_handler(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    ESP_LOGI(TAG, "Event: %s (%d)", event_code_to_string(code), code);
}
```

---

## 📝 十二、最佳实践

### 1. **只监听需要的事件**
```cpp
// ❌ 避免：监听所有事件然后过滤
lv_obj_add_event_cb(obj, handler, LV_EVENT_ALL, NULL);

// ✅ 推荐：只注册需要的事件
lv_obj_add_event_cb(obj, handler, LV_EVENT_FOCUSED, NULL);
lv_obj_add_event_cb(obj, handler, LV_EVENT_CLICKED, NULL);
```

### 2. **合理使用用户数据**
```cpp
// 当多个对象共享处理函数时，用 user_data 区分
typedef struct {
    int id;
    void (*action)(void);
} button_config_t;

static void common_handler(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        button_config_t *config = lv_event_get_user_data(e);
        if (config && config->action)
        {
            config->action();
        }
    }
}
```

### 3. **事件处理要快**
```cpp
// ✅ 好的做法：事件处理快速返回
static void event_handler(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        // 设置标志位，在主循环处理
        button_clicked = true;
    }
}

// ❌ 避免：在事件处理中执行耗时操作
static void bad_event_handler(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_CLICKED)
    {
        // 不要在这里执行长时间操作！
        vTaskDelay(1000);
        some_long_operation();
    }
}
```

---

## 📚 参考资源

- [LVGL 官方文档 - Events](https://docs.lvgl.io/master/overview/event.html)
- [LVGL GitHub](https://github.com/lvgl/lvgl)
- LVGL 源码：`lv_event.h` 和 `lv_event.c`

---

**文档版本**: 基于 LVGL v8.x  
**创建日期**: 2025-10-21  
**作者**: silly  
**项目**: ipsclock-pre

