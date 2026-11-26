#include <stdio.h>
#include <esp_log.h>
#include <esp_chip_info.h>
#include <esp_system.h>
#include <inttypes.h>

static const char *TAG = "main";
static const char *VERSION = "0.1.0";

void app_main(void)
{
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    ESP_LOGI(TAG, "Firmware version: %s", VERSION);
    ESP_LOGI(TAG, "Chip cores: %d", chip_info.cores);
    ESP_LOGI(TAG, "Chip features: %s%s%s%s%s",
             (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? " EMB_FLASH" : "",
             (chip_info.features & CHIP_FEATURE_WIFI_BGN) ? " WIFI_BGN" : "",
             (chip_info.features & CHIP_FEATURE_BLE) ? " BLE" : "",
             (chip_info.features & CHIP_FEATURE_BT) ? " BT" : "",
             (chip_info.features & CHIP_FEATURE_IEEE802154) ? " IEEE802154" : "");
    ESP_LOGI(TAG, "Chip model: %d %s", chip_info.model, CONFIG_IDF_TARGET);
    ESP_LOGI(TAG, "Chip revision: v%d.%d", chip_info.revision / 100, chip_info.revision % 100);    
    ESP_LOGI(TAG, "Heap size: %" PRIu32 " bytes", esp_get_free_heap_size());
}
