#pragma once

#if defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)

//#define ETHERNET_LAN8720MAC
#define ETHERNET_W5500
//#define TFTDISPLAY_ILI9341
//#define SENSORS
//#define MY_FRAM
//#define MY_MCP23017
#define MY_TCA9554
#define MY_COVER
#define MY_RELAY
//#define MY_INA226
//#define MY_DS3231
//#define MY_ADS1115
//#define MY_DS18B20_1
//#define MY_DS18B20_2
//#define MY_MULTI_DS18B20
//#define MY_LM75_INPUT_BOARD
//#define MY_LM75_RELAY_BOARD

// Tryby testowe i debugowanie
#define DEVNAME_ID
//#define TEST_MULTI_MY_DS18B20

// =============================================================================
// SEKCJA 3: KONFIGURACJA MAGISTRALI I PINÓW GPIO
// =============================================================================
// Systemowe / I2C
#define STATUS_LED_GPIO      43
#define CFG_BTN_GPIO          0
#define MY_SDA               42
#define MY_SCL               41
//#define BUZZER_PIN           46

// Czujniki temperatury OneWire
#if defined(MY_DS18B20_1)
#define DS18B20_GPIO1        13
#endif
#if defined(MY_DS18B20_2)
#define DS18B20_GPIO2        20
#endif

// Wyświetlacz TFT (SPI)
#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)
#define MY_SPI
#define MY_SCK           42
#define MY_MISO          40
#define MY_MOSI          41
#define TFT_CS           39
#define TFT_DC           18
#define TFT_RST          17
#define LED_TFT_DIMMER_PIN 45
#endif

// =============================================================================
// SEKCJA 4: ADRESACJA I PARAMETRY UKŁADÓW I2C
// =============================================================================

// --- LM75 (Czujnik temperatury magistrali) ---



#if defined(MY_LM75_INPUT_BOARD)
#define MY_LM75_ADRESS 0x4B
#elif defined(MY_LM75_RELAY_BOARD)
#define MY_LM75_ADRESS 0x4A
#endif


// --- INA226 (Monitor zasilania) ---
#if defined(MY_INA226)
#define INA226_ADRESS    0x45
#define INA226_AMPERS    2.0


#define INA226_RESISTORS 0.05



#endif

// --- ADS1115 (Przetwornik ADC) ---
#if defined(MY_ADS1115)
#define ADS1115_ADRESS   0x48
#endif

// =============================================================================
// SEKCJA 5: LIMITY I USTAWIENIA KANAŁÓW
// =============================================================================
#define INPUT_MAX_QTY                 8
#define RELAY_MAX_CHANNELS_QTY        8
#define RELAY_MIN_CHANNELS_QTY        0

#define RS_MAX_CHANNELS_QTY          4
#define RS_MIN_CHANNELS_QTY         (-1)
#define RS_DEFAULT_CHANNELS_QTY     (-1)

#define SENSORS_MAX_CHANNELS_QTY      0
#define SENSORS_MIN_CHANNELS_QTY      0
#define SENSORS_DEFAULT_CHANNELS_QTY  0

#define DS1_MAX_CHANNELS_QTY          1
#define DS2_MAX_CHANNELS_QTY          1

//#define CENTRAL_RS_BUTTON
//#define CENTRAL_OPEN_RS_BUTTON        7
//#define CENTRAL_CLOSE_RS_BUTTON       8

#define CENTRAL_RELAY_BUTTON
#define CENTRAL_LIGHT_OFF            10
#define CENTRAL_LIGHT_ON             9

// Pamięć i inne
#define FRAM_OFFSET                 512
#define EXPNUMBER                     1

// Stałe stanów
#define OFF_                          0
#define ON_                           1
#define RESTORE_                      2

#endif //BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO
