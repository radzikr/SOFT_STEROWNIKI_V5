#pragma once

#include "board_definitions.h"


#if defined(BOARD_V_5_2)
int WERSJA = 502;
#elif defined(BOARD_V_5_0)
int WERSJA = 500;
#elif defined (BOARD_V_5_0_1)
int WERSJA = 501;
#elif defined  (BOARD_V_5_0_1_24x16A)
int WERSJA = 502;
#elif defined  (BOARD_V_5_0_1_20x10A)
int WERSJA = 503;



#elif defined(BOARD_V_4_3)
int WERSJA = 430;
#elif defined(BOARD_V_4_3_1)
int WERSJA = 431;
#elif defined(BOARD_V_4_2)
int WERSJA = 420;
#elif defined(BOARD_V_4_1)
int WERSJA = 410;
#elif defined(BOARD_V_3_0)
int WERSJA = 301;
#elif defined(BOARD_V_2_0)
int WERSJA = 200;
#elif defined(BOARD_V_1_0)
int WERSJA = 100;
#elif defined BOARD_V_8RELAY_AC
int WERSJA = 800;
#elif defined(BOARD_IRRIGATION_V_5_1)
int WERSJA = 555;


#elif defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)
int WERSJA = 777;



#else
int WERSJA = 999;
#endif


String ControllerID;


String getControllerID(String macStr) {
  char buf[64];  // bufor na pojedyncze linie logów

  SUPLA_LOG_INFO("");
  SUPLA_LOG_INFO("##################################################");

  snprintf(buf, sizeof(buf), "# MAC (String):\t\t# %s", macStr.c_str());
  SUPLA_LOG_INFO("%s", buf);

  // Parsujemy adres MAC do bajtów
  uint8_t mac[6];
  int idx = 0;

  for (int i = 0; i < macStr.length() && idx < 6; ) {
    int val = strtoul(macStr.substring(i, i + 2).c_str(), NULL, 16);
    mac[idx++] = val;
    i += 3;
  }

  // MAC bajty w hex
  char macBytesStr[32];
  snprintf(macBytesStr, sizeof(macBytesStr), "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  snprintf(buf, sizeof(buf), "# MAC bajty:\t\t# %s", macBytesStr);
  SUPLA_LOG_INFO("%s", buf);

  // Oblicz sumę i XOR
  int32_t summac = 0;
  uint8_t xorVal = 0;

  for (int i = 0; i < 6; i++) {
    summac += mac[i];
    xorVal ^= mac[i];
  }


  snprintf(buf, sizeof(buf), "# Suma bajtów MAC:\t# %d", summac);
  SUPLA_LOG_INFO("%s", buf);

  //  snprintf(buf, sizeof(buf), "# XOR  bajtów MAC:\t# %d", xorVal);
  //  SUPLA_LOG_INFO("%s", buf);
  //
  //  uint16_t controllerID = (xorVal << 10) | (summac & 0x3FF);
  //  snprintf(buf, sizeof(buf), "# ID sterownika:\t# %u", controllerID);
  //  SUPLA_LOG_INFO("%s", buf);


  char IDcontroller[32];
  snprintf(IDcontroller, sizeof(IDcontroller), "%d%d", WERSJA, summac);
  SUPLA_LOG_INFO("# IDcontroller: %s", IDcontroller);


  SUPLA_LOG_INFO("##################################################");
  SUPLA_LOG_INFO("");



  return IDcontroller;
  //  return xorVal;
  //  return controllerID;

}
