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

//Definicje w pliku max22200_regs.h
//Niewymienione kanały automatycznie dostają typ MAX22200_VALVE_NONE.
//Kanały pracujące równolegle kontrolowane przez ustawienia MASTERA (kanał 0 w parze 01 itd.)
#define BOARD_VALVES_INIT { \
    [MAX22200_ADDR_CH1] = { \
        .type         = MAX22200_VALVE_NC, \
        .side_mode = MAX22200_SIDE_LOW, \
        .drive_mode = MAX22200_DRIVE_CDR, \
        .freq = MAX22200_FREQ_DIV_4, \
        .hit_percent  = 100, \
        .hold_percent = 45, \
        .hit_time_ms  = 1000, \
    }, \
};

    /* Przykład dla zaworu normalnie otwartego (NO) na CH2:
    [MAX22200_ADDR_CH2] = {
        .type         = MAX22200_VALVE_NO,
        .hit_percent  = 100,
        .hold_percent = 45,
        .hit_time_ms  = 80,
    },
    */

#define CHANNEL_MODES { \
    .pair_01 = PAIR_MODE_INDEPENDENT, \
    .pair_23 = PAIR_MODE_INDEPENDENT, \
    .pair_45 = PAIR_MODE_INDEPENDENT, \
    .pair_67 = PAIR_MODE_INDEPENDENT, \
};

/* Domyślna kalibracja DPM dla cewek zaworów */
#define BOARD_DPM_CFG_INIT { \
    .start_current_thresh = 4U,    /* Próg startowy: 25% prądu HIT */ \
    .debounce_cycles      = 4U,    /* Filtracja: 4 okresy PWM */ \
    .current_dip_thresh   = 0x15U, /* Wymagany spadek prądu (~8% zakresu I_FS) */ \
}

extern const max22200_dpm_cfg_t s_board_dpm_cfg;

extern const max22200_ch_cfg_t s_board_valves[MAX22200_CHANNELS + MAX22200_ADDR_CH0];

extern spi_device_handle_t spi_handle;
extern SemaphoreHandle_t mutex;



esp_err_t max22200_init_hardware(void);
esp_err_t max22200_init_procedure(void);
esp_err_t channel_setup(uint8_t channel);

esp_err_t max22200_test_channel(uint8_t channel, uint8_t number_of_tests);

#endif //MAX22000_SPI