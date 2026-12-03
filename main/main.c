#include "max22200.h"
#include "max22200_regs.h"
#include "spi_init.h"
#include "esp_log.h"

void app_main(void) {
    //inicjalizacja
    esp_err_t ret = max22200_init_hardware();
    vTaskDelay(pdMS_TO_TICKS(10));
    
    if (ret == ESP_OK) {
        uint32_t status_val;
        max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val);
        ESP_LOGI("INFO", "0x%X", status_val);
        max22200_set_channel_state(MAX22200_ADDR_CH1, 1);
        vTaskDelay(pdMS_TO_TICKS(2000));
        max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val);
        ESP_LOGI("INFO", "status 0x%X", status_val);
        max22200_read_32bit(MAX22200_ADDR_CH1, &status_val);
        ESP_LOGI("INFO", "channel 0x%X", status_val);
        vTaskDelay(pdMS_TO_TICKS(3000));
        max22200_set_channel_state(MAX22200_ADDR_CH1, 0);
    }
}