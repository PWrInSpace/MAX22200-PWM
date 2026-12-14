#include "spi_init.h"
#include "max22200.h"
#include "max22200_regs.h"
#include <unistd.h>
#include "esp_log.h"
#include "esp_random.h"

spi_device_handle_t spi_handle = NULL;
SemaphoreHandle_t mutex;


const max22200_ch_cfg_t s_board_valves[MAX22200_CHANNELS + MAX22200_ADDR_CH0] = BOARD_VALVES_INIT;
const MAX22200_board_config_t channel_mode_setup = CHANNEL_MODES;
const max22200_dpm_cfg_t s_board_dpm_cfg = BOARD_DPM_CFG_INIT;

static void status_channel_mode_setup(uint32_t *status_val);

static esp_err_t max22200_configure_dpm() {
    if (s_board_dpm_cfg.start_current_thresh > 15U || s_board_dpm_cfg.debounce_cycles > 15U) {
        ESP_LOGE("MAX22200", "CFG_DPM: start_current_thresh i debounce_cycles musza miescic sie w 0..15");
        return ESP_ERR_INVALID_ARG;
    }

    uint32_t reg_val = 0U;
    reg_val |= ((uint32_t)(s_board_dpm_cfg.start_current_thresh & 0x0FU)) << MAX22200_CFG_DPM_ISTART_POS;
    reg_val |= ((uint32_t)(s_board_dpm_cfg.debounce_cycles      & 0x0FU)) << MAX22200_CFG_DPM_TDEB_POS;
    reg_val |= ((uint32_t)(s_board_dpm_cfg.current_dip_thresh   & 0xFFU)) << MAX22200_CFG_DPM_IPTH_POS;

    return max22200_write_32bit(MAX22200_ADDR_CFG_DPM, reg_val);
}

static uint8_t percent_to_8bit(uint8_t percent_val) {
    if (percent_val >= 100U) {
        return 255U;
    }
    return (uint8_t)(((uint32_t)percent_val * 255U) / 100U);
}

static uint8_t get_hit_time(uint16_t hit_ms, uint8_t freq_value) {
    if (freq_value > 3U) {
        ESP_LOGE("BLAD", "Nieprawidlowe freq_value (%u), dopuszczalne 0..3", freq_value);
        return 0;
    }
    uint32_t status_val;
    if (max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val) != ESP_OK) {
        ESP_LOGE("BLAD", "Blad odczytu STATUS przy obliczaniu HIT_T");
        return 0;
    }
    uint8_t freq_divider = 4 - freq_value;
    uint16_t f_main_khz = (status_val & ((uint32_t)MAX22200_FREQM << MAX22200_STATUS_M_POS)) ? 80 : 100;
    uint16_t value = hit_ms*f_main_khz/(40*freq_divider);
    if(value >= 255) {
        ESP_LOGI("INFO", "Podany czas hit (%u) jest zbyt dlugi, podano najdluzszy mozliwy czas nieciaglego hitu", hit_ms);
        return 254;
    }
    return (uint8_t)value;
}

esp_err_t max22200_init_hardware(void) {
    mutex = xSemaphoreCreateMutex();
    //GPIO
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = (1ULL << PIN_CS) | (1ULL << PIN_CMD) | (1ULL << PIN_ENABLE)
    };
    esp_err_t ret = gpio_config(&io_conf);
    if(ret != ESP_OK) {
        ESP_LOGE("BLAD", "blad gpio");
        return ret;
    }

    gpio_set_level(PIN_CS, 1);     
    gpio_set_level(PIN_CMD, 0);    
    gpio_set_level(PIN_ENABLE, 1);
    //SPI
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = PIN_MOSI, .miso_io_num = PIN_MISO, .sclk_io_num = PIN_CLK,
        .quadwp_io_num = -1, .quadhd_io_num = -1, .max_transfer_sz = 32
    };
    ret = spi_bus_initialize(SPI3_HOST, &bus_cfg, SPI_DMA_DISABLED);
    if(ret != ESP_OK) {
        ESP_LOGE("BLAD", "blad inicjalizacji spi");
        return ret;
    }

    spi_device_interface_config_t dev_cfg = {
        .clock_speed_hz = 2000000,
        .mode = 0, 
        .spics_io_num = -1, // CS sterujemy ręcznie
        .queue_size = 1
    };
    ret = spi_bus_add_device(SPI3_HOST, &dev_cfg, &spi_handle);
    if(ret != ESP_OK) {
        ESP_LOGE("BLAD", "blad spi");
        return ret;
    }

    ret = max22200_init_procedure();
    if(ret != ESP_OK) {
        return ret;
    }

    return ret;
}

esp_err_t max22200_init_procedure(void) {
    /*gpio_set_level(PIN_ENABLE, 1);
    usleep(500);
    uint32_t status_val;
    esp_err_t ret = max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val);
    if(ret != ESP_OK) {
        ESP_LOGE("BLAD", "blad odczytu statusu");
        return ret;
    }

    if(status_val == 0x00000000 || status_val == 0xFFFFFFFF) {
        ESP_LOGE("BLAD", "niepoprawna wartosc statusu: %ld", status_val);
        return ESP_ERR_INVALID_STATE;
    }

    ESP_LOGI("INFO", "wartosc statusu: %ld", status_val);*/
    
    vTaskDelay(pdMS_TO_TICKS(10));
    //test status
    uint32_t status_val;
    esp_err_t ret = max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val);
    if(ret != ESP_OK) {
        ESP_LOGE("BLAD", "blad odczytu statusu");
        return ret;
    }
    ESP_LOGI("ODCZYT","Odczytany STATUS: 0x%08lX\n", status_val);

    if (status_val == 0x00000000 || status_val == 0xFFFFFFFF) {
        ESP_LOGE("BLAD","STATUS niepoprawny. Sprawdź kable i zasilanie!\n");
        return ESP_ERR_INVALID_STATE;
    }
    ESP_LOGI("OK","Rejestr STATUS odpowiedzial.\n");


        // 3. Wybudzenie układu: ustawienie bitu ACTIVE = 1 (zachowując domyślną maskę M_COMF)
    uint32_t active_cfg = (MAX22200_MASK_COMF << MAX22200_STATUS_M_POS) | MAX22200_STATUS_ACTIVE;
    max22200_write_32bit(MAX22200_ADDR_STATUS, active_cfg);

    max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val);
    ESP_LOGI("STATUS", "Po aktywacji: 0x%08lX", status_val);

    // 2. Drugi odczyt — sprawdzamy, czy UVM zniknęło (czy VM >= 4.5V jest podłączone)
    max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val);
    if (status_val & MAX22200_STATUS_UVM) {
        ESP_LOGE("BLAD", "UVM aktywne (STATUS=0x%08lX) - brak zasilania VM (4.5V-36V)!", status_val);
        return ESP_ERR_INVALID_STATE;
    }

    status_channel_mode_setup(&status_val);

    status_val = MAX22200_STATUS_ACTIVE;
    ret = max22200_write_32bit(MAX22200_ADDR_STATUS, status_val);
    if(ret != ESP_OK) {
        ESP_LOGE("BLAD", "blad zapisu do status");
        return ret;
    }

    ret = max22200_configure_dpm();
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH0);
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH1);
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH2);
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH3);
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH4);
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH5);
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH6);
    if(ret != ESP_OK) {
        return ret;
    }
    ret = channel_setup(MAX22200_ADDR_CH7);
    if(ret != ESP_OK) {
        return ret;
    }




    ret = max22200_read_32bit(MAX22200_ADDR_STATUS, &status_val);
    if(ret != ESP_OK) {
        ESP_LOGE("BLAD", "blad odczytu statusu");
        return ret;
    }
    uint8_t last_cmd_status_byte = status_val & 0xFF;
    // Sprawdzenie czy flaga UVM zniknęła oraz czy brak błędu komunikacji COM_ERR (0x04)
    if ((status_val & MAX22200_STATUS_UVM) || (last_cmd_status_byte == 0x04)) {
        ESP_LOGE("BLAD", "Wykryto flaga blędu! UVM=%ld, Status Byte=0x%02X\n",
               (status_val & MAX22200_STATUS_UVM) >> 1, last_cmd_status_byte);
        return ESP_ERR_INVALID_STATE;
    }

    ESP_LOGI("MAX22200 OK", "Inicjalizacja zakończona SUKCESEM! Uklad jest gotowy.\n");
    return ret;

}

esp_err_t channel_setup(uint8_t channel) {
    if(channel > MAX22200_CHANNELS || channel == MAX22200_ADDR_STATUS) {
        return ESP_ERR_INVALID_ARG;
    }
    uint32_t setup_val;
    if(s_board_valves[channel].type == MAX22200_EMPTY) {
        setup_val = 0;
    } else {
        setup_val = (MAX22200_HFS_MASK & s_board_valves[channel].half_full_scale) << MAX22200_HFS_POS | (MAX22200_HOLD_MASK & percent_to_8bit(s_board_valves[channel].hold_percent)) << MAX22200_HOLD_POS | (MAX22200_TRGNSP_IO_MASK & s_board_valves[channel].use_trig_pin) << MAX22200_TRGNSP_IO_POS | (MAX22200_HIT_MASK & percent_to_8bit(s_board_valves[channel].hit_percent)) << MAX22200_HIT_POS | 
        (MAX22200_HIT_T_MASK & get_hit_time(s_board_valves[channel].hit_time_ms, s_board_valves[channel].freq)) << MAX22200_HIT_T_POS | (MAX22200_VDRNCDR_MASK & s_board_valves[channel].drive_mode) << MAX22200_VDRNCDR_POS | (MAX22200_HSNLS_MASK & s_board_valves[channel].side_mode) << MAX22200_HSNLS_POS | 
        (MAX22200_FREQ_CFG_MASK & s_board_valves[channel].freq) << MAX22200_FREQ_CFG_POS | (MAX22200_SRC_MASK & !s_board_valves[channel].disable_src) << MAX22200_SRC_POS | (MAX22200_OL_EN_MASK & !s_board_valves[channel].disable_ol) << MAX22200_OL_EN_POS | 
        (MAX22200_DPM_EN_MASK & !(s_board_valves[channel].disable_dpm)) << MAX22200_DPM_EN_POS | (MAX22200_HHF_EN_MASK & !(s_board_valves[channel].disable_hhf)) << MAX22200_HHF_EN_POS;
    }
    esp_err_t ret = max22200_write_32bit(channel, setup_val);
    ESP_LOGI("TEST", "wpisano wartość: 0x%X", setup_val);
    uint32_t read_value;
    max22200_read_32bit(channel, &read_value);
    ESP_LOGI("TEST", "wartosc odczytana: 0x%X", read_value);
    if(ret != ESP_OK || setup_val != read_value) {
        ESP_LOGE("BLAD", "kanal %u nie zostal ustawiony poprawnie", channel);
        return ESP_ERR_INVALID_STATE;
    }

    return ret;
}

static void status_channel_mode_setup(uint32_t *status_val) {
    *status_val |= ((channel_mode_setup.pair_01 & 0x03) << 8);
    *status_val |= ((channel_mode_setup.pair_23 & 0x03) << 10);
    *status_val |= ((channel_mode_setup.pair_45 & 0x03) << 12);
    *status_val |= ((channel_mode_setup.pair_67 & 0x03) << 14);
}


esp_err_t max22200_test_channel(uint8_t channel, uint8_t number_of_tests) {
    if(s_board_valves[channel].type != MAX22200_EMPTY) {
        ESP_LOGW("UWAGA", "na kanal jest podlaczone urzadzenie, zablokowano testy");
        return ESP_OK;
    }
    uint32_t test_pattern;
    uint32_t read_value;
    uint8_t succesful_tests = 0;

    for(uint8_t test = 0; test < number_of_tests; ++test) {
        test_pattern = esp_random();
        max22200_write_32bit(channel, test_pattern);
        esp_rom_delay_us(10);
        ESP_LOGI("TEST", "wartosc wpisana: 0x%X", test_pattern);
        max22200_read_32bit(channel, &read_value);
        esp_rom_delay_us(10);
        ESP_LOGI("TEST", "wartosc odczytana: 0x%X", read_value);
        if(test_pattern == read_value) {
            succesful_tests++;
        }
    }
    ESP_LOGI("TEST", "kanal %u wykonal %u/%u testow poprawnie", channel-1, succesful_tests, number_of_tests);
    if (succesful_tests != number_of_tests) {
        return ESP_FAIL;
    }
    return ESP_OK;
}