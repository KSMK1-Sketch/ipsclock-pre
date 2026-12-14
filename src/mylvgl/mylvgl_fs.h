#ifndef MYLVGL_FS_H
#define MYLVGL_FS_H

#include <Arduino.h>
#include <LittleFS.h>
#include <lvgl.h> 

#ifdef __cplusplus
extern "C"
{
#endif

    // LVGL文件系统接口类
    namespace MyLVGL_FileSystem
    {
        // === 公共接口函数 === 
        
        // === LVGL文件系统回调函数 ===

        /**
         * @brief 打开文件回调
         * @param drv 驱动器指针
         * @param path 文件路径
         * @param mode 打开模式
         * @return 文件句柄指针，失败返回NULL
         */
        void *fs_open(lv_fs_drv_t *drv, const char *path, lv_fs_mode_t mode);

        /**
         * @brief 关闭文件回调
         * @param drv 驱动器指针
         * @param file_p 文件句柄指针
         * @return LV_FS_RES_OK=成功，其他=失败
         */
        lv_fs_res_t fs_close(lv_fs_drv_t *drv, void *file_p);

        /**
         * @brief 读取文件数据回调
         * @param drv 驱动器指针
         * @param file_p 文件句柄指针
         * @param buf 读取缓冲区
         * @param btr 要读取的字节数
         * @param br 实际读取的字节数（输出参数）
         * @return LV_FS_RES_OK=成功，其他=失败
         */
        lv_fs_res_t fs_read(lv_fs_drv_t *drv, void *file_p, void *buf, uint32_t btr, uint32_t *br);

        /**
         * @brief 文件定位回调
         * @param drv 驱动器指针
         * @param file_p 文件句柄指针
         * @param pos 目标位置
         * @param whence 定位方式
         * @return LV_FS_RES_OK=成功，其他=失败
         */
        lv_fs_res_t fs_seek(lv_fs_drv_t *drv, void *file_p, uint32_t pos, lv_fs_whence_t whence);

        /**
         * @brief 获取文件当前位置回调
         * @param drv 驱动器指针
         * @param file_p 文件句柄指针
         * @param pos_p 当前位置（输出参数）
         * @return LV_FS_RES_OK=成功，其他=失败
         */
        lv_fs_res_t fs_tell(lv_fs_drv_t *drv, void *file_p, uint32_t *pos_p);

    }

#ifdef __cplusplus
}
#endif

#endif // MYLVGL_FS_H

