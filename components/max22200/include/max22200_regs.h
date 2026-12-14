#ifndef MAX22200_REGS_H
#define MAX22200_REGS_H

#define MAX22200_FRAME_SIZE        4
#define MAX22200_CHANNELS          8
#define MAX22200_CHANNELS_CONFIG   4
#define MAX22200_MAX_CHN_IDX       7


//ADDERSSES


#define MAX22200_ADDR_STATUS   0x00
#define MAX22200_ADDR_CH0      0x01
#define MAX22200_ADDR_CH1      0x02
#define MAX22200_ADDR_CH2      0x03
#define MAX22200_ADDR_CH3      0x04
#define MAX22200_ADDR_CH4      0x05
#define MAX22200_ADDR_CH5      0x06
#define MAX22200_ADDR_CH6      0x07
#define MAX22200_ADDR_CH7      0x08
#define MAX22200_ADDR_FAULT    0x09
#define MAX22200_ADDR_CFG_DPM  0x0A

//COMMAND REGISTRY


#define MAX22200_CMD_RW_POS        7
#define MAX22200_CMD_ADDR_POS      1
#define MAX22200_CMD_8BIT_POS      0

#define MAX22200_CMD_READ          (0x00 << MAX22200_CMD_RW_POS)
#define MAX22200_CMD_WRITE         (0x01 << MAX22200_CMD_RW_POS)

#define MAX22200_CMD_ADDR_MASK     (0x0F << MAX22200_CMD_ADDR_POS)

#define MAX22200_CMD_32BIT_MODE    (0x00 << MAX22200_CMD_8BIT_POS)
#define MAX22200_CMD_8BIT_MODE     (0x01 << MAX22200_CMD_8BIT_POS)

//STATUS


#define MAX22200_STATUS_ONCH_POS   24

#define MAX22200_ONCH_CH0          (0x01 << 0)
#define MAX22200_ONCH_CH1          (0x01 << 1)
#define MAX22200_ONCH_CH2          (0x01 << 2)
#define MAX22200_ONCH_CH3          (0x01 << 3)
#define MAX22200_ONCH_CH4          (0x01 << 4)
#define MAX22200_ONCH_CH5          (0x01 << 5)
#define MAX22200_ONCH_CH6          (0x01 << 6)
#define MAX22200_ONCH_CH7          (0x01 << 7)

#define MAX22200_STATUS_M_POS      16

#define MAX22200_MASK_OVT          (0x01 << 7)
#define MAX22200_MASK_OCP          (0x01 << 6)
#define MAX22200_MASK_OLF          (0x01 << 5)
#define MAX22200_MASK_HHF          (0x01 << 4)
#define MAX22200_MASK_DPM          (0x01 << 3)
#define MAX22200_MASK_COMF         (0x01 << 2)
#define MAX22200_MASK_UVM          (0x01 << 1)
#define MAX22200_FREQM             (0x01 << 0)

// --- MASKI CZYSZCZĄCE (potrzebne do resetowania konfiguracji pary) ---
#define MAX22200_STATUS_CM_10_MASK       (0x03 << 8)
#define MAX22200_STATUS_CM_32_MASK       (0x03 << 10)
#define MAX22200_STATUS_CM_54_MASK       (0x03 << 12)
#define MAX22200_STATUS_CM_76_MASK       (0x03 << 14)

// --- KONFIGURACJA DLA PARY CH1 i CH0 (Bity 9:8) ---
#define MAX22200_STATUS_CM_10_SINGLE     (0x00 << 8)
#define MAX22200_STATUS_CM_10_PARALLEL   (0x01 << 8)
#define MAX22200_STATUS_CM_10_FULL       (0x02 << 8)

// --- KONFIGURACJA DLA PARY CH3 i CH2 (Bity 11:10) ---
#define MAX22200_STATUS_CM_32_SINGLE     (0x00 << 10)
#define MAX22200_STATUS_CM_32_PARALLEL   (0x01 << 10)
#define MAX22200_STATUS_CM_32_FULL       (0x02 << 10)

// --- KONFIGURACJA DLA PARY CH5 i CH4 (Bity 13:12) ---
#define MAX22200_STATUS_CM_54_SINGLE     (0x00 << 12)
#define MAX22200_STATUS_CM_54_PARALLEL   (0x01 << 12)
#define MAX22200_STATUS_CM_54_FULL       (0x02 << 12)

// --- KONFIGURACJA DLA PARY CH7 i CH6 (Bity 15:14) ---
#define MAX22200_STATUS_CM_76_SINGLE     (0x00 << 14)
#define MAX22200_STATUS_CM_76_PARALLEL   (0x01 << 14)
#define MAX22200_STATUS_CM_76_FULL       (0x02 << 14)

#define MAX22200_STATUS_F_POS      0

#define MAX22200_STATUS_OVT        (0x01 << 7)
#define MAX22200_STATUS_OCP        (0x01 << 6) 
#define MAX22200_STATUS_OLF        (0x01 << 5)
#define MAX22200_STATUS_HHF        (0x01 << 4)
#define MAX22200_STATUS_DPM        (0x01 << 3)
#define MAX22200_STATUS_COM        (0x01 << 2)
#define MAX22200_STATUS_UVM        (0x01 << 1)
#define MAX22200_STATUS_ACTIVE     (0x01 << 0)

//CHANNELS


#define MAX22200_HFS_POS            31
#define MAX22200_HFS_MASK           0x01   

#define MAX22200_HOLD_POS           24
#define MAX22200_HOLD_MASK          0x7F

#define MAX22200_TRGNSP_IO_POS      23
#define MAX22200_TRGNSP_IO_MASK     0x01
 
#define MAX22200_HIT_POS            16
#define MAX22200_HIT_MASK           0x7F

#define MAX22200_HIT_T_POS          8
#define MAX22200_HIT_T_MASK         0xFF

#define MAX22200_VDRNCDR_POS        7
#define MAX22200_VDRNCDR_MASK       0x01

#define MAX22200_HSNLS_POS          6
#define MAX22200_HSNLS_MASK         0x01

#define MAX22200_FREQ_CFG_POS       4
#define MAX22200_FREQ_CFG_MASK      0x03

#define MAX22200_SRC_POS            3
#define MAX22200_SRC_MASK           0x01

#define MAX22200_OL_EN_POS          2
#define MAX22200_OL_EN_MASK         0x01

#define MAX22200_DPM_EN_POS         1
#define MAX22200_DPM_EN_MASK        0x01

#define MAX22200_HHF_EN_POS         0
#define MAX22200_HHF_EN_MASK        0x01

//FAULT


#define MAX22200_OCP_POS            24
#define MAX22200_OCP_MASK           0xFF

#define MAX22200_HHF_POS            16
#define MAX22200_HHF_MASK           0xFF

#define MAX22200_OLF_POS            8
#define MAX22200_OLF_MASK           0xFF

#define MAX22200_DPM_POS            0
#define MAX22200_DPM_MASK           0xFF

//DPM


//bity 15-31 reserved (ustawione na 0)

#define MAX22200_DPM_ISTART_POS     8
#define MAX22200_DPM_ISTART_MASK    0x7F

#define MAX22200_DPM_TDEB_POS       4
#define MAX22200_DPM_TDEB_MASK      0x0F

#define MAX22200_DPM_IPTH_POS       0
#define MAX22200_DPM_IPTH_MASK      0x0F

typedef enum {
    MAX22200_EMPTY = 0, //Nic nie jest podłączone
    MAX22200_VALVE_NC = 1, //Zawór normalnie zamknięty (prąd otwiera)
    MAX22200_VALVA_NO = 2 //Zawór normalnie otwarty (prąd zamyka)
} max22200_valve_type_t;

/* Tryb regulacji */
typedef enum {
    MAX22200_DRIVE_CDR = 0,  /* Regulacja prądowa (zalecana dla cewek) */
    MAX22200_DRIVE_VDR = 1   /* Regulacja napięciowa (PWM) */
} max22200_drive_mode_t;

/* Konfiguracja wyjścia */
typedef enum {
    MAX22200_SIDE_LOW  = 0,  /* Cewka między VM a OUTx */
    MAX22200_SIDE_HIGH = 1   /* Cewka między OUTx a GND (tylko w trybie VDR) */
} max22200_side_mode_t;

typedef enum { //FreqMain = 100kHz lub 80kHz
    MAX22200_FREQ_DIV_4  = 0, /* FreqMain / 4 */
    MAX22200_FREQ_DIV_3  = 1, /* FreqMain / 3 */
    MAX22200_FREQ_DIV_2  = 2, /* FreqMain / 2 */
    MAX22200_FREQ_DIV_1 = 3  /* FreqMain */
} max22200_freq_t;

/* Konfiguracja pojedynczego kanału (pola domyślne 0 dają bezpieczne ustawienia startowe) */
typedef struct {
    max22200_valve_type_t type;
    max22200_drive_mode_t drive_mode;
    max22200_side_mode_t  side_mode;
    max22200_freq_t       freq;

    uint8_t  hit_percent;      /* Prąd/wypełnienie startowe: 0..100% */
    uint8_t  hold_percent;     /* Prąd/wypełnienie podtrzymania: 0..100% */
    uint16_t hit_time_ms;      /* Czas fazy HIT w ms (ignorowane gdy continuous_hit = true) */

    bool use_trig_pin;         /* true = kanał sterowany przez fizyczny pin TRIGx*/
    bool continuous_hit;       /* true = ciągły HIT (HIT_T = 255) */
    bool half_full_scale;      /* true = zakres 0.5 x IFS (HFS = 1) */
    bool disable_src;          /* false = łagodzenie zboczy włączone (zalecane) */
    bool disable_ol;           /* false = detekcja otwartego obwodu włączona dla NC/NO */
    bool disable_dpm;           /* false = detekcja ruchu rdzenia (wymaga kalibracji CFG_DPM) */
    bool disable_hhf;           /* false = kontrola osiągnięcia prądu HIT */
} max22200_ch_cfg_t;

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

/* Pozycje pól bitowych w rejestrze CFG_DPM (0x0A) */
#define MAX22200_CFG_DPM_ISTART_POS  12U
#define MAX22200_CFG_DPM_TDEB_POS    8U
#define MAX22200_CFG_DPM_IPTH_POS    0U

/**
 * @brief Konfiguracja globalnych progów detekcji ruchu rdzenia (DPM) — rejestr CFG_DPM (0x0A).
 *        Parametry są wspólne dla wszystkich 8 kanałów pracujących w trybie prądowym (CDR).
 */
typedef struct {
    /**
     * @brief Próg prądu startowego DPM_ISTART (zakres: 0..15, bity 15:12).
     *
     * Określa poziom prądu (wielokrotność 1/16 prądu HIT, czyli krok co 6,25% I_HIT),
     * po przekroczeniu którego układ zaczyna szukać załamania prądu wywołanego ruchem rdzenia.
     * - Wyższa wartość: ignoruje początkową fazę narastania prądu i zakłócenia na starcie.
     * - Zbyt wysoka wartość: układ może przegapić ruch, jeśli lekki rdzeń rusza bardzo wcześnie.
     * - Punkt startowy: 4 (czyli 4/16 = 25% prądu HIT).
     */
    uint8_t start_current_thresh;

    /**
     * @brief Czas filtracji / debounce DPM_TDEB (zakres: 0..15, bity 11:8).
     *
     * Minimalny czas trwania spadku prądu (wyrażony w liczbie okresów kluczowania PWM),
     * aby układ uznał go za faktyczny ruch rdzenia, a nie chwilowe tętnienie od PWM.
     * - Wyższa wartość: większa odporność na szumy i tętnienia cewki.
     * - Zbyt wysoka wartość: bardzo szybki przeskok małego rdzenia może zostać odfiltrowany.
     * - Punkt startowy: 4 (4 okresy PWM).
     */
    uint8_t debounce_cycles;

    /**
     * @brief Próg głębokości spadku prądu DPM_IPTH (zakres: 0..255, bity 7:0).
     *
     * Minimalna wartość spadku prądu (delta I) wywołanego siłą przeciwelektromotoryczną
     * poruszającego się rdzenia (1 krok = I_FS / 256, lub I_FS / 512 gdy HFS = 1).
     * - Wyższa wartość: wymagany głębszy "dołek" prądu (mniejsza czułość, brak fałszywych OK).
     * - Niższa wartość: większa czułość dla zaworów o małym skoku rdzenia.
     * - Uwaga: wartość 0 całkowicie wyłącza próg (flaga błędu DPM zawsze wynosi 0).
     * - Punkt startowy: 16..32 (0x10..0x20).
     */
    uint8_t current_dip_thresh;
} max22200_dpm_cfg_t;

#endif //MAX22200_REGS_H