#pragma once

#include <Wire.h>

#include <SuplaDevice.h>

#include <supla/network/esp_wifi.h>

// Ethernet options
#if defined ETHERNET_W5500
#include <supla/network/esp32ethspi.h>
#elif defined ETHERNET_LAN8720
#include <supla/network/esp32eth.h>
#elif defined ETHERNET_LAN8720MAC
#include <supla/network/esp32ethemac.h>
#endif

#include <supla/control/button.h>
#include <supla/control/roller_shutter.h>
#include <supla/control/relay.h>

#include <supla/control/action_trigger.h>

#include <supla/device/status_led.h>
#include <supla/storage/littlefs_config.h>
#include <supla/network/esp_web_server.h>
#include <supla/events.h>

// Includes for HTML elements
#include <supla/network/html/device_info.h>
#include <supla/network/html/protocol_parameters.h>
#include <supla/network/html/status_led_parameters.h>
#include <supla/network/html/wifi_parameters.h>

#if defined(ETHERNET_W5500) || defined(ETHERNET_LAN8720MAC) || defined(ETHERNET_LAN8720)
#include <supla/network/html/ethernet_parameters.h>
#endif

#include <supla/network/html/custom_parameter.h>
#include <supla/network/html/custom_text_parameter.h>
#include <supla/network/html/text_cmd_input_parameter.h>
#include <supla/network/html/select_cmd_input_parameter.h>


#include <supla/network/html/button_hold_time_parameters.h>
#include <supla/network/html/button_multiclick_parameters.h>

//#include <supla/storage/eeprom.h>
// #include <supla/storage/fram_spi.h>

#if defined(MY_FRAM)
#include <supla/storage/EXT_FRAM_I2C.h>
#else
#include <supla/storage/eeprom.h>
#endif

#if defined(MY_MCP23017)
#include <supla/io/MCP23017.h>
#endif

#if defined(MY_TCA9554)
#include "EXT_TCA9554.h"
#endif

#if defined(MY_DS3231)
#include <supla/clock/DS3231RTC.h>
#else
#include <supla/clock/clock.h>
#endif



#if defined(MY_INA226)
#include "EXT_INA226.h"
#endif

#if defined(MY_ADS1115)
#include <supla/io/EXT_ADS1115.h>
#endif



#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)
#include <supla/control/dimmer_leds.h>
#include "TFTDisplay.h"
#endif


#if defined(MY_DS18B20_1) || defined(MY_DS18B20_1)
#include <supla/sensor/DS18B20.h>

#endif

#if defined(MY_MULTI_DS18B20x)
#include <supla/sensor/multi_ds_handler.h>
#endif

#if defined(SENSORS)
#include <supla/sensor/binary.h>
#endif


#if defined(MY_LM75_INPUT_BOARD) || defined(MY_LM75_RELAY_BOARD)
#include <supla/sensor/EXT_LM75.h>
#endif
