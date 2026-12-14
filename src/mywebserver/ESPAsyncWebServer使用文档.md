## ESPAsyncWebServer 使用文档（ESP32/Arduino）

> 适用平台：ESP32（Arduino 框架）。本项目已在 `platformio.ini` 中加入依赖：`esp32async/ESPAsyncWebServer` 与 `esp32async/AsyncTCP`。

### 1. 概述

ESPAsyncWebServer 是一款异步 HTTP/WebSocket 服务器库，特点：
- **异步非阻塞**：回调中不应执行耗时操作，提升整体并发能力；
- **丰富能力**：HTTP 路由、静态文件、模板渲染、文件上传、SSE（Server-Sent Events）、WebSocket、认证/中间件等；
- **可扩展**：支持中间件链、URL 重写与静态资源缓存控制。

### 2. 依赖与编译设置（PlatformIO）

已在本项目启用如下依赖（`platformio.ini`）：

```ini
lib_deps =
    esp32async/ESPAsyncWebServer@^3.8.1
    esp32async/AsyncTCP@3.4.8
```

可选（性能建议，仅ESP32）：

```ini
build_flags =
    -D CONFIG_ASYNC_TCP_MAX_ACK_TIME=5000
    -D CONFIG_ASYNC_TCP_PRIORITY=10
    -D CONFIG_ASYNC_TCP_QUEUE_SIZE=64
    -D CONFIG_ASYNC_TCP_RUNNING_CORE=1
    -D CONFIG_ASYNC_TCP_STACK_SIZE=4096
```

说明：以上宏用于优化 AsyncTCP 线程亲和、栈大小与性能；若不熟悉请保持默认。

### 3. 快速上手（最小示例）

```cpp
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

AsyncWebServer server(80); // 创建HTTP服务器

void setup() {
    // 串口与文件系统初始化（略）
    // LittleFS.begin();

    // GET 路由
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/plain", "Hello, ESPAsyncWebServer!");
    });

    // 静态资源（将LittleFS的/data内容映射到/）
    // server.serveStatic("/", LittleFS, "/").setCacheControl("max-age=86400");

    server.begin(); // 启动服务器
}

void loop() { /* 无需轮询，异步库自动处理 */ }
```

注意：回调中应短小快速，耗时操作请投递到任务或队列处理后再回应。

### 4. 路由与请求参数

- `server.on(uri, method, handler)`：注册路由；`method` 可为 `HTTP_GET/POST/PUT/PATCH/DELETE/HEAD/OPTIONS/HTTP_ANY`。
- 读取参数：
  - `request->hasArg("name")` / `request->arg("name")`
  - 路径参数（基于正则/模板路由时）：`request->pathArg(i)`
  - 头部：`request->hasHeader("X-Token")`、`request->header("X-Token")`
- 未匹配处理：`server.onNotFound(handler)`
- 请求体（JSON/表单等）：`server.onRequestBody(handler)`
- 文件上传：`server.onFileUpload(handler)`

示例：

```cpp
server.on("/sum", HTTP_GET, [](AsyncWebServerRequest *request){
    long a = request->hasArg("a") ? request->arg("a").toInt() : 0;
    long b = request->hasArg("b") ? request->arg("b").toInt() : 0;
    request->send(200, "text/plain", String(a + b));
});
```

### 5. 响应与内容输出

常用发送方法：
- 文本/JSON：`request->send(code, contentType, content)`
- 流响应：`request->send(stream, contentType, len)`
- 分块响应：`request->sendChunked(contentType, filler)`
- 文件响应：`request->send(fs, path, contentType, download)` 或 `server.serveStatic()`
- 模板：所有 `beginResponse`/`send` 族方法均可传入模板回调 `AwsTemplateProcessor`
- 重定向：`request->redirect(url, code)`

分块（适合超大内容）：

```cpp
request->sendChunked("text/plain", [](uint8_t *buffer, size_t maxLen, size_t index) -> size_t {
    // 填充最多 maxLen 字节到 buffer，返回本次写入字节数；写完返回0
    // 可根据 index 分段生成内容
    const char *chunk = "large-content-part"; 
    size_t len = strlen(chunk);
    if (index > 0) return 0; // 示例仅发送一次
    memcpy(buffer, chunk, len);
    return len;
});
```

### 6. 静态资源与URL重写

- 静态资源：`server.serveStatic("/", LittleFS, "/").setCacheControl("max-age=86400");`
- URL 重写与过滤：
  - `server.rewrite("/old", "/new");`
  - 过滤（示例：仅 STA 模式生效）：`rewrite.setFilter(ON_STA_FILTER);`

### 7. 中间件（认证、授权、CORS、日志、限流、头部过滤）

所有中间件可添加到 `server` 或单个 `handler`（`server.on(...)` 返回 `AsyncCallbackWebHandler&` 可继续挂载中间件）。

- 认证（Basic/Digest/Bearer）：
  - 快速使用：`handler.setAuthentication("user","pass", AUTH_DIGEST);`
  - 自定义：`AsyncAuthenticationMiddleware`，支持 `setUsername/setPassword/setPasswordHash/setRealm/setAuthType`
- 授权：`AsyncAuthorizationMiddleware(code, authorizeFn)`，不通过返回指定 `code`（默认403）
- CORS：`AsyncCorsMiddleware`，可设置 `Origin/Methods/Headers/Allow-Credentials/Max-Age`
- 日志：`AsyncLoggingMiddleware`，curl 风格输出；
- 限流：`AsyncRateLimitMiddleware`，设置窗口与最大请求数；
- 头部过滤：`AsyncHeaderFreeMiddleware` 或 `AsyncHeaderFilterMiddleware`

示例（在某个路由上启用Digest认证与CORS）：

```cpp
auto &h = server.on("/secure", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", "ok");
});
h.setAuthentication("admin", "123456", AUTH_DIGEST);
auto cors = new AsyncCorsMiddleware();
cors->setOrigin("*");
h.addMiddleware(cors);
```

### 8. WebSocket

核心类型：`AsyncWebSocket`、`AsyncWebSocketClient`。

```cpp
AsyncWebSocket ws("/ws");

void setup(){
    ws.onEvent([](AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len){
        if(type == WS_EVT_CONNECT){ /* 客户端连接 */ }
        else if(type == WS_EVT_DATA){
            // 文本消息示例
            AwsFrameInfo *info = (AwsFrameInfo*)arg;
            if(info->opcode == WS_TEXT){ data[len] = 0; client->text((const char*)data); }
        }
    });
    server.addHandler(&ws);
    server.begin();
}

// 广播
// ws.textAll("hello");
```

要点：
- 队列满时的策略可通过 `client->setCloseClientOnQueueFull(bool)` 控制（默认true）；
- 发送前可用 `availableForWriteAll()` 或 `availableForWrite(id)` 检查；
- 支持 `text/binary/ping/close/printf` 等。

### 9. Server-Sent Events（SSE）

核心类型：`AsyncEventSource`、`AsyncEventSourceClient`。

```cpp
AsyncEventSource events("/events");

void setup(){
    events.onConnect([](AsyncEventSourceClient *client){
        client->send("connected", "status", millis());
    });
    server.addHandler(&events);
    server.begin();
}

// 推送：events.send("tick", "evt", 1 /*id*/);
```

要点：
- `events.count()` 可获连接数；`avgPacketsWaiting()` 查看平均排队消息数；
- 大流量可通过客户端的 in-flight 窗口限制内存占用。

### 10. 认证/鉴权（辅助API）

`WebAuthentication.h` 提供：
- `checkBasicAuthentication(header, user, pass)`
- `checkDigestAuthentication(header, method, user, pass, realm, passwordIsHash, nonce, opaque, uri)`
- `generateDigestHash(user, pass, realm)` 与 `generateBasicHash(user, pass)`

也可在 `AsyncWebServerRequest` 上使用：
- `request->authenticate(hash)` 或 `request->requestAuthentication(...)`

### 11. 上传与大文件处理

- 文件上传：通过 `server.onFileUpload(cb)` 获取 `filename/index/data/len/final`；
- 大响应：优先使用 `sendChunked` 或 `beginResponse(Stream...)`；
- 请求续体（Request Continuation）：`request->pause()` 可暂停请求，后续校验 `expired()/lock()` 再 `send()`，适用于需要等待后台任务完成再回复的场景。

### 12. 性能与内存建议

- 避免在回调中阻塞：如大计算/IO，请丢到独立任务；
- 使用 `CONFIG_ASYNC_TCP_RUNNING_CORE=1` 将 AsyncTCP 绑定与 Arduino 相同核以减少对 Wi-Fi 的干扰；
- 根据需要降低 `CONFIG_ASYNC_TCP_STACK_SIZE` 以节省RAM（默认16K，常见4~8K足够）；
- 如遇分块发送相关异常，可尝试 `-D ASYNCWEBSERVER_USE_CHUNK_INFLIGHT=0`；
- 静态资源启用缓存头（`Cache-Control/Last-Modified/ETag`）减轻负载。

### 13. 常见问题（FAQ）

1) 启动后访问无响应？
- 确认已 `server.begin()`；串口日志观察是否发生崩溃；
- 检查 Wi-Fi/网络连通性；回调内是否有阻塞。

2) WebSocket 丢消息或频繁断开？
- 检查消息队列长度与 `setCloseClientOnQueueFull` 策略；
- 优化消息发送频率，或先 `availableForWriteAll()` 再发送。

3) 大文件下载/上传失败？
- 使用 `sendChunked`/`Stream`；SD/LittleFS 访问速度慢时，避免在回调中同步读取大量数据。

4) 跨域请求失败？
- 挂载 `AsyncCorsMiddleware` 并设置允许的 Origin/Method/Header。

### 14. 参考示例

库自带 `examples/` 覆盖常见场景（上传、JSON、SSE、WebSocket、CORS、Rewrite、RateLimit 等），可在本地依赖目录 `.pio/libdeps/.../ESPAsyncWebServer/examples/` 查阅并移植。

---

维护者：silly（本项目）  | 上游库：ESP32Async/ESPAsyncWebServer





