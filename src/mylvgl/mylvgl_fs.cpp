#include "mylvgl_fs.h"

// 定义日志标签
static const char *TAG = "LVGL_FS";

/******************************************************************
 * 函 数 名 称：get_file_mode
 * 函 数 说 明：将LVGL文件模式转换为LittleFS模式字符串
 * 函 数 形 参：mode - LVGL文件打开模式
 * 函 数 返 回：LittleFS模式字符串
 * 作       者：silly
 * 备       注：支持读、写、读写三种模式
 ******************************************************************/
static inline const char *get_file_mode(lv_fs_mode_t mode)
{
    ESP_LOGI(TAG, "mode: %d", mode);
    if (mode == LV_FS_MODE_WR)
        return "w";
    if (mode == (LV_FS_MODE_RD | LV_FS_MODE_WR))
        return "r+";
    return "r"; // 默认只读
}

// === LVGL文件系统接口实现 ===

/******************************************************************
 * 函 数 名 称：fs_open
 * 函 数 说 明：打开文件回调函数
 * 函 数 形 参：drv - LVGL驱动器指针
 *             path - 文件路径（如"S:/default/0.jpg"）
 *             mode - 打开模式（读/写/读写）
 * 函 数 返 回：文件句柄指针，失败返回NULL
 * 作       者：silly
 * 备       注：使用new分配File对象，需要在fs_close中delete释放
 ******************************************************************/
void *MyLVGL_FileSystem::fs_open(lv_fs_drv_t *drv, const char *path, lv_fs_mode_t mode)
{
    LV_UNUSED(drv);

    // 分配File对象并打开文件
    File *file = new File(LittleFS.open(path, "r"));

    // 检查文件是否成功打开
    if (!file)
    {
        ESP_LOGW(TAG, "Failed to open: %s", path);
        delete file;
        return NULL;
    }

    return file;
}

/******************************************************************
 * 函 数 名 称：fs_close
 * 函 数 说 明：关闭文件回调函数
 * 函 数 形 参：drv - LVGL驱动器指针
 *             file_p - 文件句柄指针
 * 函 数 返 回：LV_FS_RES_OK=成功
 * 作       者：silly
 * 备       注：自动调用File析构函数并释放内存
 ******************************************************************/
lv_fs_res_t MyLVGL_FileSystem::fs_close(lv_fs_drv_t *drv, void *file_p)
{
    LV_UNUSED(drv);

    if (!file_p)
        return LV_FS_RES_INV_PARAM;

    File *file = (File *)file_p;
    file->close();
    delete file; // 自动调用析构函数

    return LV_FS_RES_OK;
}

/******************************************************************
 * 函 数 名 称：fs_read
 * 函 数 说 明：读取文件数据回调函数
 * 函 数 形 参：drv - LVGL驱动器指针
 *             file_p - 文件句柄指针
 *             buf - 读取缓冲区
 *             btr - 要读取的字节数
 *             br - 实际读取的字节数（输出）
 * 函 数 返 回：LV_FS_RES_OK=成功，其他=失败
 * 作       者：silly
 * 备       注：支持部分读取（到达文件末尾时）
 ******************************************************************/
lv_fs_res_t MyLVGL_FileSystem::fs_read(lv_fs_drv_t *drv, void *file_p, void *buf, uint32_t btr, uint32_t *br)
{
    LV_UNUSED(drv);

    if (!file_p || !buf || !br)
        return LV_FS_RES_INV_PARAM;

    File *file = (File *)file_p;
    *br = file->read((uint8_t *)buf, btr);

    return (*br > 0) ? LV_FS_RES_OK : LV_FS_RES_UNKNOWN;
}

/******************************************************************
 * 函 数 名 称：fs_seek
 * 函 数 说 明：文件定位回调函数
 * 函 数 形 参：drv - LVGL驱动器指针
 *             file_p - 文件句柄指针
 *             pos - 目标位置
 *             whence - 定位方式（SET/CUR/END）
 * 函 数 返 回：LV_FS_RES_OK=成功，其他=失败
 * 作       者：silly
 * 备       注：支持从开始、当前位置、末尾三种定位方式
 ******************************************************************/
lv_fs_res_t MyLVGL_FileSystem::fs_seek(lv_fs_drv_t *drv, void *file_p, uint32_t pos, lv_fs_whence_t whence)
{
    LV_UNUSED(drv);

    if (!file_p)
        return LV_FS_RES_INV_PARAM;

    File *file = (File *)file_p;

    // 转换定位模式
    SeekMode seek_mode = (whence == LV_FS_SEEK_CUR)   ? SeekCur
                         : (whence == LV_FS_SEEK_END) ? SeekEnd
                                                      : SeekSet;

    return file->seek(pos, seek_mode) ? LV_FS_RES_OK : LV_FS_RES_UNKNOWN;
}

/******************************************************************
 * 函 数 名 称：fs_tell
 * 函 数 说 明：获取文件当前位置回调函数
 * 函 数 形 参：drv - LVGL驱动器指针
 *             file_p - 文件句柄指针
 *             pos_p - 当前位置（输出）
 * 函 数 返 回：LV_FS_RES_OK=成功，其他=失败
 * 作       者：silly
 * 备       注：返回当前读写位置（字节偏移）
 ******************************************************************/
lv_fs_res_t MyLVGL_FileSystem::fs_tell(lv_fs_drv_t *drv, void *file_p, uint32_t *pos_p)
{
    LV_UNUSED(drv);

    if (!file_p || !pos_p)
        return LV_FS_RES_INV_PARAM;

    File *file = (File *)file_p;
    *pos_p = file->position();
    return LV_FS_RES_OK;
}
