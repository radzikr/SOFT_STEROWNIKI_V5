#pragma once

#include "board_definitions.h"
#include "custom_classes.h"

// ======================================================
// 💾 Pamięć i System
// ======================================================
// Supla::FramSpi fram(STORAGE_OFFSET);

#if defined(MY_FRAM)
Supla::FramI2c fram(0x50, FRAM_OFFSET);
#else
Supla::Eeprom eeprom;
#endif


Supla::LittleFsConfig configSupla(8192);
Supla::EspWebServer suplaServer;

// ======================================================
// 🌐 Sieć (WiFi / Ethernet)
// ======================================================
Supla::ESPWifi *wifi = nullptr;

#if defined(ETHERNET_W5500)
Supla::ESPETHSPI *eth = nullptr;
#elif defined(ETHERNET_LAN8720MAC)
Supla::ESPETHEMAC *eth = nullptr;
#elif defined(ETHERNET_LAN8720)
Supla::ESPETH *eth = nullptr;
#endif

// ======================================================
// 🕒 Zegar i Status
// ======================================================
Supla::Device::StatusLed statusLed(STATUS_LED_GPIO, true); // inverted state

#if defined(MY_DS3231)
Supla::DS3231RTC *suplaClock = nullptr;
#else
Supla::Clock     *suplaClock = nullptr;
#endif


// ======================================================
// 🕹️ Rozszerzenia IO (MCP23017, ADS1115, INA226)
// ======================================================
#if defined(MY_MCP23017)
Supla::Io::MCP23017 *exp_MCP23017[EXPNUMBER] = {};
#endif

#if defined(MY_TCA9554)
Supla::Io::TCA9554AF *exp_TCA9554AF;
#endif


#if defined(MY_INA226)
Supla::Sensor::ExtINA226 *ina226 = nullptr;
#endif

#if defined(MY_ADS1115)
Supla::Io::ExtADS1115 *extads_ = nullptr;
#endif
#if defined(MY_ADS1115) || defined(MY_DS3231)
Supla::ShowBatteryLevel *battery = nullptr;
#endif

// ======================================================
// 🌡️ Sensory (DS18B20, LM75)
// ======================================================

// Czujniki temperatury OneWire
#if defined(MY_DS18B20_1)
Supla::Sensor::DS18B20 *ds1[8] = {};
#endif
#if defined(MY_DS18B20_2)
Supla::Sensor::DS18B20 *ds2[8] = {};
#endif


#if defined(MY_MULTI_DS18B20x)
Supla::Sensor::MultiDsHandler *ds_1 = nullptr;
Supla::Sensor::MultiDsHandler *ds_2 = nullptr;
#endif


#if defined(MY_LM75_INPUT_BOARD)
Supla::Sensor::ExtLM75 *tempLM75_INPUT_BOARD = nullptr;
#endif

#if defined(MY_LM75_RELAY_BOARD)
Supla::Sensor::ExtLM75 *tempLM75_RELAY_BOARD = nullptr;
#endif

// ======================================================
// 🔘 Elementy sterujące (Przyciski, Przekaźniki, Rolety)
// ======================================================
Supla::Control::Button        *cfgButton                      = nullptr;
Supla::Control::Button        *btn_IN[INPUT_MAX_QTY]          = {};
Supla::Control::RollerShutter *rs_[RS_MAX_CHANNELS_QTY]       = {};
Supla::Control::Relay         *relay_[RELAY_MAX_CHANNELS_QTY] = {};
Supla::Control::ActionTrigger *at_[INPUT_MAX_QTY]             = {};

#if defined(SENSORS)
Supla::Sensor::Binary         *sensor_IN[INPUT_MAX_QTY]       = {};
#endif


enum ButtonType {
  BTN_MONOSTABLE    = 0,
  BTN_BISTABLE      = 1,
  MOTION_SENSOR_NO  = 2,
  MOTION_SENSOR_NC  = 3
};







#if defined(TEST_MULTI_MY_DS18B20)



// Funkcja pomocnicza do konwersji adresu na String (format HEX)
String addressToHex(const uint8_t* address) {
  String hexStr = "";
  for (int i = 0; i < 8; i++) {
    if (address[i] < 16) hexStr += "0";
    hexStr += String(address[i], HEX);
  }
  hexStr.toUpperCase();
  return hexStr;
}


// --- Globalne struktury ---
typedef struct {
  uint8_t addr[8];
  char hexStr[17];
} FoundSensor;

FoundSensor foundSensors[8]; // max 10 czujników
int sensorsFoundCount = 0;



// Definicja 8 adresów DS18B20
const uint8_t dsAddresses[8][8] = {
  {0x18, 0xFF, 0x64, 0x1E, 0xD3, 0x14, 0x01, 0x1A},
  {0x28, 0xFF, 0x31, 0x15, 0x12, 0x16, 0x04, 0xD2},
  {0x38, 0xAA, 0x45, 0x4B, 0x05, 0x00, 0x00, 0x8D},
  {0x48, 0xBB, 0x12, 0x34, 0x56, 0x78, 0x90, 0xAB},
  {0x58, 0xCC, 0x09, 0x08, 0x07, 0x06, 0x05, 0x04},
  {0x68, 0xDD, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06},
  {0x78, 0xEE, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60},
  {0x88, 0xAF, 0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6}
};

#endif

// ======================================================
// 📺 Wyświetlacz i Dimmer
// ======================================================
#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)
TFTDisplay *tftdisplay = nullptr;
Supla::Control::DimmerLeds *dimmer = nullptr;
#endif

// ======================================================
// ⚙️ Zmienne konfiguracyjne i Stanu
// ======================================================

char buildDateTime[50]; // bufor na datę i czas

const char DEV_NAME[] = "dev_name";
char devName[30] = {};

int isSettingsActive;
int isDs1Active;
int isDs2Active;
int isBinaryActive;

int shuttersQty = 16;
int sensorsQty = 0;
int ds1Qty;
int ds2Qty;

char RSnameDynamic[RS_MAX_CHANNELS_QTY][64] = {};
char RelayNameDynamic[RELAY_MAX_CHANNELS_QTY][64] = {};
char RSnameStatic[RS_MAX_CHANNELS_QTY][64] = {};
char RelayNameStatic[RELAY_MAX_CHANNELS_QTY][64] = {};

int comfortUpValue[RS_MAX_CHANNELS_QTY] = {};
int comfortDownValue[RS_MAX_CHANNELS_QTY] = {};
int relayStateValue_[RELAY_MAX_CHANNELS_QTY] = {};
int btnTypeParameters_[RELAY_MAX_CHANNELS_QTY] = {};



//int TFTwyswietlacz = 0;


// ======================================================
// 🛠️ Definicja typu płytki
// ======================================================
#if defined(BOARD_V_5_2)
const char BOARD[] = "board_V_5_2";
#elif defined(BOARD_V_5_0)
const char BOARD[] = "(BOARD_V_5_0_1)";
#elif defined(BOARD_V_5_0_1)
const char BOARD[] = "(BOARD_V_5_0_1)";
#elif defined(BOARD_V_5_0_1_24x16A)
const char BOARD[] = "(BOARD_V_5_0_1_24x16A)";
#elif defined(BOARD_V_5_0_1_20x10A)
const char BOARD[] = "(BOARD_V_5_0_1_20x10A)";

#elif defined(BOARD_V_4_3)
const char BOARD[] = "board_V_4_3";
#elif defined(BOARD_V_4_3_1)
const char BOARD[] = "board_V_4_3_1";
#elif defined(BOARD_V_4_2)
const char BOARD[] = "board_V_4_2";
#elif defined(BOARD_V_4_1)
const char BOARD[] = "board_V_4_1";

#elif defined(BOARD_V_3_0)
const char BOARD[] = "board_V_3_0";
#elif defined(BOARD_V_2_0)
const char BOARD[] = "board_V_2_0";
#elif defined(BOARD_V_1_0)
const char BOARD[] = "board_V_1_0";

#elif defined(BOARD_IRRIGATION_V_5_1)
const char BOARD[] = "board_IRRIGATION_V_5_1";

#elif defined(BOARD_V_8RELAY_AC)
const char BOARD[] = "board_V_8RELAY_AC";

#elif defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)
const char BOARD[] = "BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO";




#endif
