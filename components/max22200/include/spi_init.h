#ifndef MAX22000_SPI
#define MAX22000_SPI

#include "esp_err.h"
#include "driver/spi_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "max22200_regs.h"

//piny, dopasować przed uruchomieniem
#define PIN_MISO   19
#define PIN_MOSI   22
#define PIN_CLK    18
#define PIN_CS     5
#define PIN_CMD    4
#define PIN_ENABLE 2

//Definicje w pliku max22200.h
//Niewymienione kanały automatycznie dostają typ MAX22200_VALVE_NONE.
static const max22200_ch_cfg_t s_board_valves[MAX22200_CH_MAX] = {
    [MAX22200_CH1] = {
        .type         = MAX22200_VALVE_NC,
        .side_mode = MAX22200_SIDE_LOW,
        .drive_mode = MAX22200_DRIVE_CDR,
        .freq = MAX22200_FREQ_DIV_4,
        .hit_percent  = 100,
        .hold_percent = 45,
        .hit_time_ms  = 80,
    },
    /* Przykład dla zaworu normalnie otwartego (NO) na CH2:
    [MAX22200_CH2] = {
        .type         = MAX22200_VALVE_NO,
        .hit_percent  = 100,
        .hold_percent = 45,
        .hit_time_ms  = 80,
    },
    */
};

extern spi_device_handle_t spi_handle;
extern SemaphoreHandle_t mutex;

typedef enum {
    PAIR_MODE_INDEPENDENT = 0,
    PAIR_MODE_PARALLEL = 1,
    PAIR_MODE_FULL_BRIDGE = 2
} channel_pair_mode_t;

typedef struct {
    channel_pair_mode_t pair_01; // Konfiguracja kanałów 0 i 1
    channel_pair_mode_t pair_23; // Konfiguracja kanałów 2 i 3
    channel_pair_mode_t pair_45; // Konfiguracja kanałów 4 i 5
    channel_pair_mode_t pair_67; // Konfiguracja kanałów 6 i 7
} MAX22200_board_config_t;

esp_err_t max22200_init_hardware(void);
esp_err_t max22200_init_procedure(void);
esp_err_t channel_setup(uint8_t channel, bool hfs, uint8_t hold, bool trig_spi, uint8_t hit, uint8_t hit_time, bool current_or_voltage, bool high_or_low_side, uint8_t frequency, bool src_enable, bool ol_enable, bool dpm_enable, bool hhf_enable);

esp_err_t max22200_test_channel(uint8_t channel, uint8_t number_of_tests);

#endif //MAX22000_SPI