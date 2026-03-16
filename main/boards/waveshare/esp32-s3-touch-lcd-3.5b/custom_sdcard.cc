#include "config.h"
#include "custom_sdcard.h"
#include "assets/lang_config.h"
#include "settings.h"
#include "board.h"

#include <sys/unistd.h>
#include <sys/stat.h>

#include <vector>
#include <cstring>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#include <esp_log.h>
#include <esp_err.h>
#include <esp_lvgl_port.h>
#include <esp_check.h>

#include <driver/sdmmc_host.h>
#include <sdmmc_cmd.h>
#include <esp_vfs_fat.h>

#define TAG "CustomSdCard"

esp_err_t CustomSdcard::CustomSdcardInitail(void)
{
  esp_err_t ret = ESP_OK;
  
  esp_vfs_fat_sdmmc_mount_config_t SdcardConfig = {
    .format_if_mount_failed = false,
    .max_files = 5,
    .allocation_unit_size = 16 * 1024
  };

  sdmmc_host_t SdcardHost = SDMMC_HOST_DEFAULT();
  sdmmc_slot_config_t SdcardSlot = SDMMC_SLOT_CONFIG_DEFAULT();

  SdcardSlot.cd = SDMMC_SLOT_NO_CD;
  SdcardSlot.wp = SDMMC_SLOT_NO_WP;
  SdcardSlot.width = 1;
  SdcardSlot.flags = 0;
    
  SdcardSlot.clk = SD_PIN_CLK;
  SdcardSlot.cmd = SD_PIN_CMD;
  SdcardSlot.d0  = SD_PIN_D0;

  SdcardSlot.flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;

  ret = esp_vfs_fat_sdmmc_mount(MountPoint, &SdcardHost, &SdcardSlot, &SdcardConfig, &SdcardHandle);
  if(ret != ESP_OK){
    ESP_LOGE(TAG, "Failed to Initial Sdcard");
    return ESP_FAIL;
  }
  ESP_LOGD(TAG, "Sdcard mount success");

  return ESP_OK;
}

uint64_t CustomSdcard::CustomSdcardGetFreeSpace(void)
{
  if (SdcardHandle == NULL) {
    ESP_LOGE(TAG, "No sdcard mount");
    return 0;
  }

  FATFS *fs;
  DWORD free_clusters;
  FRESULT res = f_getfree(MountPoint, &free_clusters, &fs); // "0:"
  if (res != FR_OK) {
    ESP_LOGE(TAG, "f_getfree failed: %d", res);
    return 0;
  }

  uint64_t free_bytes = (uint64_t)free_clusters * fs->csize * fs->ssize;
  return free_bytes;
}

uint64_t CustomSdcard::CustomSdcardGetTotalSpace(void)
{
  if(SdcardHandle == NULL){
    ESP_LOGE(TAG, "No sdcard mount");
    return 0;
  }

  uint64_t SdcardSize = 0;
  SdcardSize = ((uint64_t ) SdcardHandle->csd.capacity) * SdcardHandle->csd.sector_size;
  return SdcardSize;
}

uint64_t CustomSdcard::CustomSdcardGetTotalSpaceMB(void)
{
  return CustomSdcardGetTotalSpace() / (1024 * 1024);
}

uint64_t CustomSdcard::CustomSdcardGetFreeSpaceMB(void)
{
  return CustomSdcardGetFreeSpace() / (1024 * 1024);
}

void CustomSdcard::CustomSdcardPrintfInfo(void)
{
    ESP_LOGI(TAG,"Sdcard Total: %llu MB", CustomSdcardGetTotalSpaceMB());
    ESP_LOGI(TAG, "Sdcard Free: %llu MB", CustomSdcardGetFreeSpaceMB());
}

CustomSdcard::CustomSdcard(void) : MountPoint("/sdcard"), SdcardHandle(NULL)
{
  esp_err_t ret = CustomSdcardInitail();
  if(ret != ESP_OK){
    ESP_LOGE(TAG, "Sdcard Mount Failed");
    return;
  }
  CustomSdcardPrintfInfo();
}

bool CustomSdcard::CustomSdcardIsMounted(void)
{
  return (SdcardHandle != NULL);
}

CustomSdcard::~CustomSdcard(void)
{
  if(SdcardHandle == NULL){
    ESP_LOGE(TAG, "No sdcard mount");
  }

  esp_err_t ret = esp_vfs_fat_sdcard_unmount(MountPoint, SdcardHandle);
  if(ret != ESP_OK){
    ESP_LOGE(TAG, "Failed to unmount SD card: %s", esp_err_to_name(ret));
  }
  SdcardHandle = NULL;
}