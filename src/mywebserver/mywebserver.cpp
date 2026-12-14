/******************************************************************
 * 文 件 名 称：mywebserver.cpp
 * 文 件 说 明：Web服务器模块实现文件
 * 作       者：silly
 * 备       注：注册静态文件与基础路由，启动异步Web服务
 ******************************************************************/

#include "mywebserver.h" // 引入头文件，声明类与接口
#include <esp_log.h>     // 引入ESP-IDF日志头，提供ESP_LOGX宏
#include <LittleFS.h>    // 引入LittleFS文件系统，提供静态资源挂载

// 日志标签
static const char *TAG = "MYWEBSERVER"; // 定义日志标签，便于过滤

// ==================== 静态成员初始化 ====================

AsyncWebServer MyWebServer::web_server(80); // 初始化Web服务器，监听80端口
bool MyWebServer::initialized = false;      // 初始化标志默认false

// ==================== 初始化实现 ====================

/******************************************************************
 * 函 数 名 称：init
 * 函 数 说 明：初始化Web服务器（注册静态资源与基础路由）
 * 函 数 形 参：无
 * 函 数 返 回：true=成功, false=失败
 * 作       者：silly
 * 备       注：可重复调用；需确保文件系统已挂载（LittleFS.begin()）
 ******************************************************************/
bool MyWebServer::init()
{
    // 如果已经初始化则直接返回
    if (initialized) // 判断初始化标志
    {
        ESP_LOGW(TAG, "Web already initialized"); // 打印警告日志
        return true;                              // 返回成功避免重复
    }

    ESP_LOGI(TAG, "Initializing Web server..."); // 打印初始化日志

    // 1) 设置默认响应头（可选：允许跨域访问）
    // DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");                                  // 增加CORS响应头
    // DefaultHeaders::Instance().addHeader("Access-Control-Allow-Headers", "*");                                 // 允许全部自定义头
    // DefaultHeaders::Instance().addHeader("Access-Control-Allow-Methods", "GET,POST,PUT,PATCH,DELETE,OPTIONS"); // 允许的方法

    // 2) 预设静态资源目录
    web_server.serveStatic("/default", LittleFS, "/default", "max-age=86400");
    web_server.serveStatic("/custom1", LittleFS, "/custom1");
    web_server.serveStatic("/custom2", LittleFS, "/custom2");
    web_server.serveStatic("/custom3", LittleFS, "/custom3");
    web_server.serveStatic("/custom4", LittleFS, "/custom4");
    web_server.serveStatic("/custom5", LittleFS, "/custom5");

    // 3) 基础路由
    web_server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) { // 注册GET路由“/”
        // 显式返回index.gz，防止出现 index.gz.gz 的查找问题
        if (LittleFS.exists("/index.gz"))
        {
            AsyncWebServerResponse *res = request->beginResponse(LittleFS, "/index.gz", "text/html"); // 创建文件响应（HTML）
            res->addHeader("Content-Encoding", "gzip");                                               // 设置gzip编码
            res->addHeader("Cache-Control", "no-cache");                                              // 首页通常不缓存或短缓存
            request->send(res);                                                                       // 发送响应
            return;                                                                                   // 结束
        }
        request->send(404, "text/plain", "index.gz not found"); // 未找到文件
    });

    // 4) 未匹配处理：先尝试匹配哈希资源映射，再处理OPTIONS预检，最后统一404
    web_server.onNotFound([](AsyncWebServerRequest *request)
                          {
        // 4.1 处理 /assets 下的哈希资源映射到固定.gz文件
        const String uri = request->url();                                       // 获取请求路径
        if (uri.startsWith("/assets/"))                                          // 判断是否在assets目录
        {
            // app-xxxxx.js -> /assets/app.gz
            if (uri.startsWith("/assets/app-") && uri.endsWith(".js"))          // 匹配app入口脚本
            {
                AsyncWebServerResponse *res = request->beginResponse(LittleFS, "/assets/app.gz", "application/javascript"); // 创建文件响应
                res->addHeader("Content-Encoding", "gzip");                      // 设置gzip编码
                res->addHeader("Cache-Control", "max-age=86400");                // 设置缓存
                request->send(res);                                              // 发送响应
                return;                                                          // 结束
            }
            // chunks-xxxxx.js -> /assets/chunks.gz
            if (uri.startsWith("/assets/chunks-") && uri.endsWith(".js"))       // 匹配分片脚本
            {
                AsyncWebServerResponse *res = request->beginResponse(LittleFS, "/assets/chunks.gz", "application/javascript");
                res->addHeader("Content-Encoding", "gzip");
                res->addHeader("Cache-Control", "max-age=86400");
                request->send(res);
                return;
            }
            // style-xxxxx.css -> /assets/style.gz
            if (uri.startsWith("/assets/style-") && uri.endsWith(".css"))       // 匹配样式文件
            {
                AsyncWebServerResponse *res = request->beginResponse(LittleFS, "/assets/style.gz", "text/css");
                res->addHeader("Content-Encoding", "gzip");
                res->addHeader("Cache-Control", "max-age=86400");
                request->send(res);
                return;
            }
        }

        // 4.2 OPTIONS 预检（CORS）
        if (request->method() == HTTP_OPTIONS)                                   // 判断是否为预检请求
        {
            request->send(204);                                                  // 返回204无内容
            return;                                                              // 结束处理
        }

        // 4.3 其他情况返回404
        request->send(404, "text/plain", "Not Found"); });

    // 5) 启动服务器
    web_server.begin(); // 启动异步Web服务器
    initialized = true; // 设置初始化标志

    ESP_LOGI(TAG, "Web server started on port 80"); // 启动完成日志
    return true;                                    // 返回成功
}

// ==================== 访问器实现 ====================

/******************************************************************
 * 函 数 名 称：server
 * 函 数 说 明：获取Web服务器实例引用
 * 函 数 形 参：无
 * 函 数 返 回：AsyncWebServer& 服务器实例
 * 作       者：silly
 * 备       注：用于其他模块追加路由或中间件
 ******************************************************************/
AsyncWebServer &MyWebServer::server()
{
    return web_server; // 返回服务器实例引用
}
