#include <stdio.h>
#include <esp_log.h>
#include <esp_chip_info.h>
#include <esp_system.h>
#include <inttypes.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/gpio.h>
#include <esp_app_desc.h>

#define BLINK_GPIO 2

static const char *TAG = "main";
static const char *VERSION = "0.1.0";



static const char *reset_reason_to_string(esp_reset_reason_t reason){
    switch(reason){
        case ESP_RST_UNKNOWN: return "unknown";
        case ESP_RST_POWERON: return "power_on";
        case ESP_RST_EXT: return "external_pin";
        case ESP_RST_SW: return "software";
        case ESP_RST_PANIC: return "exception";
        case ESP_RST_INT_WDT: return "interrupt_wdt";
        case ESP_RST_TASK_WDT: return "task_wdt";
        case ESP_RST_WDT: return "wdt";
        case ESP_RST_DEEPSLEEP: return "deepsleep";
        case ESP_RST_BROWNOUT: return "brownout";
        case ESP_RST_SDIO: return "sdio";
        case ESP_RST_USB: return "usb";
        case ESP_RST_JTAG: return "jtag";
        case ESP_RST_EFUSE: return "efuse_err";
        case ESP_RST_PWR_GLITCH: return "power_glitch";
        case ESP_RST_CPU_LOCKUP: return "cpu_lockup";
        default: return "unknown";
    }

}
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
    ESP_LOGI(TAG, "Reset reason: %s", reset_reason_to_string(esp_reset_reason()));
    //ESP_LOGI(TAG, "Descr version: %d",esp_app_desc().version);
    esp_app_get_description();
   
    gpio_config_t gpio_config_blink = {
    .pin_bit_mask = (1ull << BLINK_GPIO),
    .mode = GPIO_MODE_OUTPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE,
    };

    ESP_ERR_CHECK(gpio_reset_pin(BLINK_GPIO));

    int blink_count = 0;
    gpio_config(&gpio_config_blink);
    
    // main loop
    while (1){
        ESP_LOGI(TAG, "blink #%d", ++blink_count);
        gpio_set_level(BLINK_GPIO, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_set_level(BLINK_GPIO, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
        
    }

}
