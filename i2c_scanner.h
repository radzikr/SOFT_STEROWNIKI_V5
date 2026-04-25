#pragma once


void i2c_scanner() {
  SUPLA_LOG_DEBUG("");
  SUPLA_LOG_DEBUG("# I2C Scanning ...");
  byte error, address;
  int nDevices = 0;

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
    if (error == 0) {
      char buf[128];  // bufor na całą linię logu
      const char *name = nullptr;
      const char *desc = nullptr;

      switch (address) {
        case 0x20: name = "MCP-1";   desc = "RELAY BOARD";        break;
        case 0x21: name = "MCP-2";   desc = "RELAY BOARD";        break;
        case 0x22: name = "MCP-3";   desc = "INPUT BOARD";        break;
        case 0x23: name = "MCP-4";   desc = "INPUT BOARD";        break;
        case 0x40: name = "HDC1080"; desc = "RELAY BOARD_V_4_3";  break;
        case 0x42: name = "INA219";  desc = "INPUT BOARD_V_4_3";  break;
        case 0x45: name = "INA226";  desc = "INPUT BOARD_V_5_X";  break;
        case 0x48: name = "ADS115";  desc = "INPUT BOARD_V_5_X";  break;
        // case 0x48: name = "LM75";    desc = "RELAY BOARD";        break; // nieaktywny
        case 0x49: name = "LM75";    desc = "INPUT BOARD_V_5_0";  break;
        case 0x4B: name = "LM75";    desc = "INPUT BOARD_V_5_X";  break;
        case 0x4A: name = "LM75";    desc = "RELAY BOARD_V_5_X";  break;
        case 0x50: name = "FRAM";    desc = "INPUT BOARD";        break;
        case 0x68: name = "DS3231";  desc = "INPUT BOARD";        break;
        default:   name = nullptr;   desc = nullptr;              break;
      }

      if (name && desc) {
        snprintf(buf, sizeof(buf), "# I2C device found at 0x%02X\t%-8s\t%s", address, name, desc);
        SUPLA_LOG_DEBUG(buf);
      } else {
        snprintf(buf, sizeof(buf), "# I2C device found at 0x%02X", address);
        SUPLA_LOG_DEBUG(buf);
      }


      nDevices++;
    }
    else if (error == 4) {
      SUPLA_LOG_DEBUG("# Unknown error at address 0x%x", address);
    }
  }
  if (nDevices == 0) {
    SUPLA_LOG_DEBUG("# No I2C devices found");
  } else {
    SUPLA_LOG_DEBUG("# I2C done");
  }


  SUPLA_LOG_DEBUG("");
}
