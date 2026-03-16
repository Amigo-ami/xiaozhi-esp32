#ifndef __CUSTOM_SDCARD_H__
#define __CUSTOM_SDCARD_H__

#include <stdio.h>
#include <sys/unistd.h>
#include <sys/stat.h>

#include <esp_err.h>
#include <esp_vfs_fat.h>
#include <sdmmc_cmd.h>

#include "wifi_board.h"

class CustomSdcard : public WifiBoard {
  public:
    
    static CustomSdcard& GetInstance() {
      static CustomSdcard instance;   // 静态局部变量，首次调用时构造，后续返回同一对象
      return instance;
    }

    uint64_t CustomSdcardGetTotalSpaceMB(void);
    uint64_t CustomSdcardGetFreeSpaceMB(void);
    bool CustomSdcardIsMounted(void);

  private:
    CustomSdcard(void);
    ~CustomSdcard(void);

    const char *MountPoint;
    sdmmc_card_t *SdcardHandle;
    esp_err_t CustomSdcardInitail(void);
    uint64_t CustomSdcardGetFreeSpace(void);
    uint64_t CustomSdcardGetTotalSpace(void);
    void CustomSdcardPrintfInfo(void);

       // 禁止拷贝和赋值
    CustomSdcard(const CustomSdcard&) = delete;
    CustomSdcard& operator=(const CustomSdcard&) = delete;
};

#endif