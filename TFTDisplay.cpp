#include "board_definitions.h"
#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)
#include "TFTDisplay.h"
//extern int sensorsQty;
Supla::Uptime uptime;

// Konstruktor
TFTDisplay::TFTDisplay(int cs, int dc, int rst)
  : tft(cs, dc, rst) {
  // Możesz dodać tutaj dodatkową inicjalizację
}



void TFTDisplay::tftfillScreen() {
  tft.fillScreen(COLOR_BLACK);  yield();
}




void TFTDisplay::tftbegin() {
  //pinMode(rst, OUTPUT);digitalWrite(rst, LOW);  delay(5);digitalWrite(rst, HIGH); delay(5);
#if defined(TFTDISPLAY_ILI9488)
  //pinMode(rst, OUTPUT);
  //digitalWrite(rst, LOW);  delay(5);
  //digitalWrite(rst, HIGH); delay(5);
  tft.setSpiKludge(false); // false to disable rpi_spi16_mode
  tft.init();
  tft.setRotation(3);
#else
  tft.begin();
  tft.setRotation(1);
#endif //TFTDISPLAY

  // tft.setRotation(0);
  tft.fillScreen(COLOR_BLACK);

  tft.setTextSize(6);
  tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);

  tft.setCursor(75, 60);   tft.print("SUPLA");
  //  tft.setCursor(90, 120);  tft.print("ROLETY");
  //#if defined DEVNAME_ID
  tft.setCursor(70, 120);  tft.print(ControllerID);
  //#endif
  delay(222);
  tft.fillScreen(COLOR_BLACK);  yield();
  delay(111);

  static int linia_poczatek = 47;
  static int linia_ilosc    =  3;
  for (int i = 0; i < linia_ilosc; i++) {
    tft.drawFastHLine(0, i + linia_poczatek,  tft.width(), COLOR_RED);
  }

  char buf[150];
  snprintf(buf, sizeof(buf),
           "kolumnaA: %d  |  kolumnaB:%d  |  kolumnaC:%d  |  kolumnaD:%d  |  kolumnaE:%d  |  kolumnaF:%d",
           kolumnaA, kolumnaB, kolumnaC, kolumnaD, kolumnaE, kolumnaF );
  SUPLA_LOG_DEBUG(buf);

  for (int i = 0; i < RELAY_MAX_CHANNELS_QTY; i++) {
    wierszRS_[i] = ( (i * 11) +  55 );
    wierszR_[i]  = ( (i * 11) +  62 );
    wierszS_[i]  = ( (i * 11) + 180 );
    //    wiersz_[i]   = ( (i * 11) +  62 );
    char buf[150];
    snprintf(buf, sizeof(buf), "wiersz[%02d] -> RS:%d  |  R:%d  |  S:%d",
             i, wierszRS_[i], wierszR_[i], wierszS_[i] );
    SUPLA_LOG_DEBUG(buf);
  }

  tft.setTextSize(1);
  //  tft.setCursor(5, wierszD);  tft.print("PAMIEC LittleFsConfig "); tft.print(PAMIEC);

#if defined MY_COVER
  drawShutterNames();
  drawShutterStatus();
#endif
#if defined MY_RELAY
  drawRelayNames();
  drawRelayStatus(1);
#endif

#if defined(TEST)
  drawSensorStatus(1);

#endif


  drawConfig();

}


void TFTDisplay::tftloop() {


  if (millis() >= previousMillis_clock  ) {
    previousMillis_clock = millis() + 1000;
    drawSuplaStatus();
    drawIPStatus();
    drawDateTime();
    drawClockTime();
    drawINA226();

    //        drugiwyswietlacz();





  }

  if (millis() > previousMillis_status) {
    previousMillis_status = millis() + 500;
  }

  if (millis() > previousMillis_blinds) {
    static int czasomierz = 100;

    previousMillis_blinds = millis() + czasomierz;




#if defined MY_COVER
    drawShutterStatus();
#endif
#if defined MY_RELAY
    drawRelayStatus(0);
#endif

    //
    //
    //    switch (TFTwyswietlacz) {
    //      case 0:
    //        czasomierz = 100;
    //
    //
    //        break;
    //
    //
    //
    //      case 1:
    //        tftfillScreen();
    //        TFTwyswietlacz = 11;
    //        break;
    //
    //      case 11:        break;
    //        czasomierz = 1000;
    //        drugiwyswietlacz();
    //
    //
    //
    //
    //    }




    // drawSensorStatus(0);

    // drawButtonStatus();

  }


  if (millis() >= previousMillis_test) {
    previousMillis_test = millis() + 5000;
    //    drawINA226();
  }

}






















void TFTDisplay::drugiwyswietlacz() {


  // Narysuj obramówkę: x, y, szerokość, wysokość, kolor
  tft.drawRect(0, 0, 320, 240, COLOR_WHITE);  // ramka ekranu
  // Przykładowa ramka wewnętrzna
  tft.drawRect(10, 10, 310, 230, COLOR_RED);

  //  tft.setRotation(1);




  tft.setCursor(2, wiersz_[0]);
  tft.print("Uptime "); // tft.print( sdc->uptime.getUptime() );


  //  //  tft.setCursor(2, wiersz_[1]);
  //  ////  tft.print("Uptime ");  tft.print( Supla::Network::GetNetIntfCount() )
  //
  //
  //
  //
  //#if defined TESTY
  //
  //
  //  RANDOMIK = random(0, 4095); // np. czujnik z potencjometrem
  //
  //
  //  tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
  //
  //  tft.setCursor(5, wiersz_[1]);  tft.print("WIATR ");    tft.setCursor(105, wiersz_[1]); tft.print(RANDOMWIATR, 2); tft.print(" m/s ");
  //  tft.setCursor(5, wiersz_[2]);  tft.print("KIERUNEK "); tft.setCursor(105, wiersz_[2]); tft.print(KIERUNEK);       tft.print(" st ");
  //
  //
  //  kieruneczek = getWindDirectionSimple(KIERUNEK);
  //
  //  tft.setCursor(155, wiersz_[2]);  tft.print(kieruneczek);
  //
  //
  //  // Uzyskanie temperatury
  //  //    TEMPARATURA=
  //  tft.setCursor(5, wiersz_[4]);  tft.print("TEMPARATURA ");     tft.setCursor(105, wiersz_[4]);  tft.print(TEMPARATURA);
  //  tft.setCursor(5, wiersz_[5]);  tft.print("SAVE_ENERGY ");     tft.setCursor(105, wiersz_[5]);  tft.print(zapamietanaenergia, 6);
  //  tft.setCursor(5, wiersz_[6]);  tft.print("LOAD_ENERGY ");     tft.setCursor(105, wiersz_[6]);  tft.print(odczytanaenergia,  6);
  //  tft.setCursor(5, wiersz_[7]);  tft.print("bateria_volty ");   tft.setCursor(105, wiersz_[7]);  tft.print(bateria_volty, 2);
  //  tft.setCursor(5, wiersz_[8]);  tft.print("bateria_procent "); tft.setCursor(105, wiersz_[8]);  tft.print(bateria_procent, 2);
  //
  //
  //  //  tft.setCursor(5, wiersz_[8]);  tft.print("getUptime "); tft.setCursor(105, wiersz_[9]);  tft.print( sdc_->uptime.getUptime() );
  //
  //  uptime.iterate(millis());
  //
  //
  //  // przykład odczytu
  //  uint32_t totalUptime = uptime.getUptime();
  //  uint32_t connUptime  = uptime.getConnectionUptime();
  //  uint8_t resetCause   = uptime.getLastResetCause();
  //
  //  Serial.printf("Uptime: %lu s | Conn Uptime: %lu s | Reset cause: %u\n",
  //                totalUptime, connUptime, resetCause);
  //
  //  tft.setCursor(5, wiersz_[9]);
  //  char buffer[64];  // wystarczający bufor na tekst
  //  sprintf(buffer, "Uptime: %lus | Conn: %lus | Reset: %u", totalUptime, connUptime, resetCause);
  //
  //  // Przykład użycia
  //  tft.print(buffer);
  //
  //
  //
  //  tft.setCursor(5, wiersz_[10]);
  //
  //
  //  tft.print(suplaDeviceVersion);
  //
  //
  //
  //
  //#endif//TESTY


}




//const char* TFTDisplay::getWindDirectionSimple(int deg) {
//  const char* directions[8] = {
//    "Polnoc            ",
//    "Polnocny-Wschod   ",
//    "Wschod            ",
//    "Poludniowy-Wschod ",
//    "Poludnie          ",
//    "Poludniowy-Zachod ",
//    "Zachod            ",
//    "Polnocny-Zachod   "
//  };
//
//  deg = (deg + 22) % 360;
//  int index = deg / 45;
//  return directions[index];
//}
//


const char* TFTDisplay::getStatusName(int status) {
  switch (status) {
    case STATUS_UNKNOWN:                     return "UNKNOWN";
    case STATUS_ALREADY_INITIALIZED:         return "ALREADY_INITIALIZED";
    case STATUS_MISSING_NETWORK_INTERFACE:   return "MISSING_NETWORK_INTERFACE";
    case STATUS_UNKNOWN_SERVER_ADDRESS:      return "UNKNOWN_SERVER_ADDRESS";
    case STATUS_UNKNOWN_LOCATION_ID:         return "UNKNOWN_LOCATION_ID";
    case STATUS_INITIALIZED:                 return "INITIALIZED";
    case STATUS_SERVER_DISCONNECTED:         return "SERVER_DISCONNECTED";
    case STATUS_ITERATE_FAIL:                return "ITERATE_FAIL";
    case STATUS_NETWORK_DISCONNECTED:        return "NETWORK_DISCONNECTED";
    case STATUS_ALL_PROTOCOLS_DISABLED:      return "ALL_PROTOCOLS_DISABLED";
    case STATUS_REGISTER_IN_PROGRESS:        return "REGISTER_IN_PROGRESS";
    case STATUS_REGISTERED_AND_READY:        return "REGISTERED_AND_READY";
    case STATUS_TEMPORARILY_UNAVAILABLE:     return "TEMPORARILY_UNAVAILABLE";
    case STATUS_INVALID_GUID:                return "INVALID_GUID";
    case STATUS_CHANNEL_LIMIT_EXCEEDED:      return "CHANNEL_LIMIT_EXCEEDED";
    case STATUS_PROTOCOL_VERSION_ERROR:      return "PROTOCOL_VERSION_ERROR";
    case STATUS_BAD_CREDENTIALS:             return "BAD_CREDENTIALS";
    case STATUS_LOCATION_CONFLICT:           return "LOCATION_CONFLICT";
    case STATUS_CHANNEL_CONFLICT:            return "CHANNEL_CONFLICT";
    case STATUS_DEVICE_IS_DISABLED:          return "DEVICE_IS_DISABLED";
    case STATUS_LOCATION_IS_DISABLED:        return "LOCATION_IS_DISABLED";
    case STATUS_DEVICE_LIMIT_EXCEEDED:       return "DEVICE_LIMIT_EXCEEDED";
    case STATUS_REGISTRATION_DISABLED:       return "REGISTRATION_DISABLED";
    case STATUS_MISSING_CREDENTIALS:         return "MISSING_CREDENTIALS";
    case STATUS_INVALID_AUTHKEY:             return "INVALID_AUTHKEY";
    case STATUS_NO_LOCATION_AVAILABLE:       return "NO_LOCATION_AVAILABLE";
    case STATUS_UNKNOWN_ERROR:               return "UNKNOWN_ERROR";
    case STATUS_COUNTRY_REJECTED:            return "COUNTRY_REJECTED";
    case STATUS_CONFIG_MODE:                 return "CONFIG_MODE";
    case STATUS_SOFTWARE_RESET:              return "SOFTWARE_RESET";
    case STATUS_SW_DOWNLOAD:                 return "SW_DOWNLOAD";
    case STATUS_SUPLA_PROTOCOL_DISABLED:     return "SUPLA_PROTOCOL_DISABLED";
    case STATUS_TEST_WAIT_FOR_CFG_BUTTON:    return "TEST_WAIT_FOR_CFG_BUTTON";
    case STATUS_OFFLINE_MODE:                return "OFFLINE_MODE";
    default:                                 return "UNKNOWN STATUS";
  }
}


void TFTDisplay::drawSuplaStatus() {

  int statusNumber =   SuplaDevice.getCurrentStatus();
  static int last_statusNumber;
  const char* statusName = getStatusName(statusNumber);

  if (statusNumber != last_statusNumber) {
    last_statusNumber = statusNumber;

    // Wyświetlenie na TFT:

    tft.setTextSize(1);
    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);

    //#if defined DEVNAME_ID
    tft.setCursor(1,  wierszA); tft.print(ControllerID);
    //#endif

    tft.setCursor(45, wierszA); tft.print("STATUS");
    tft.setCursor(90, wierszA); tft.print("                           ");

    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
    tft.setCursor(90, wierszA); tft.print(statusName);

  }

  static bool StatusBlink;
  StatusBlink = !StatusBlink;

  switch (statusNumber) {
    case STATUS_CONFIG_MODE:
      if (StatusBlink) tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
      else             tft.setTextColor(COLOR_BLUE, COLOR_BLACK);
      tft.setCursor(90, wierszA); tft.print(statusName);
      break;
    case STATUS_REGISTRATION_DISABLED:
      if (StatusBlink) tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
      else             tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);
      tft.setCursor(90, wierszA); tft.print(statusName);
      break;
    case STATUS_NETWORK_DISCONNECTED:
      if (StatusBlink) tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
      else             tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);
      tft.setCursor(90, wierszA); tft.print(statusName);
      break;
  }

}


void TFTDisplay::drawIPStatus() {

  tft.setCursor(145, wierszB);

  if (SuplaDevice.getDeviceMode() == Supla::DEVICE_MODE_NORMAL) {
    // NORMAL MODE

    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);  tft.print("WiFi ");


    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);  tft.print(WiFi.localIP());  tft.print("      ");
    //    tft.setTextColor(COLOR_WHITE, COLOR_BLACK); tft.print("192.168.001.999");

    tft.setCursor(242, wierszA);
    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);  tft.print("RSSI ");
    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);  tft.print(WiFi.RSSI());
    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);  tft.print("dBm ");

  }

  if (SuplaDevice.getDeviceMode() == Supla::DEVICE_MODE_CONFIG) {
    // CONFIG MODE

    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);  tft.print("AP IP ");
    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);  tft.print(WiFi.softAPIP()); tft.print(" ");

    tft.setCursor(240, wierszA);
    tft.setTextColor(COLOR_BLACK, COLOR_BLACK);  tft.print("          ");

  }


#if defined ETHERNET_W5500 || defined ETHERNET_LAN8720MAC || defined ETHERNET_LAN8720
  tft.setCursor(2, wierszB);
  tft.setTextColor(COLOR_SUPLA, COLOR_BLACK); tft.print("LAN ");
  tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
  tft.print(ETH.localIP()); tft.print("   ");
  //  tft.setTextColor(COLOR_WHITE, COLOR_BLACK); tft.print("192.168.1.92");

#endif

}

void TFTDisplay::drawDateTime() {
  String today;
  switch (suplaClock->getDayOfWeek()) {
    case 1:   today = "Niedziela   ";   break;
    case 2:   today = "Poniedzialek";   break;
    case 3:   today = "Wtorek      ";   break;
    case 4:   today = "Sroda       ";   break;
    case 5:   today = "Czwartek    ";   break;
    case 6:   today = "Piatek      ";   break;
    case 7:   today = "Sobota      ";   break;
    default:  today = "            ";
  }

  tft.setTextSize(1);
  tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
  tft.setCursor(2, wierszC);
  tft.print(today);

  char dataBuff[11];  // DD.MM.RRRR + null
  char czasBuff[9];   // HH:MM:SS + null

  snprintf(dataBuff, sizeof(dataBuff), "%02d.%02d.%04d", suplaClock->getDay(), suplaClock->getMonth(), suplaClock->getYear());
  snprintf(czasBuff, sizeof(czasBuff), "%02d:%02d:%02d", suplaClock->getHour(), suplaClock->getMin(), suplaClock->getSec());

  tft.setCursor(85,  wierszC);  tft.print(dataBuff);
  tft.setCursor(175, wierszC);  tft.print(czasBuff);

}



void TFTDisplay::drawClockTime() {

  static unsigned long czasUruchomienia = 0;

  unsigned long czasOdUruchomienia = millis() - czasUruchomienia;
  unsigned long sekundyTotal = czasOdUruchomienia / 1000;

  unsigned int dni     =  sekundyTotal / 86400;
  unsigned int godziny = (sekundyTotal % 86400) / 3600;
  unsigned int minuty  = (sekundyTotal % 3600)  /   60;
  unsigned int sekundy =  sekundyTotal % 60;

  char uptimeBuff[25];
  snprintf(uptimeBuff, sizeof(uptimeBuff), "%02dd %02d:%02d:%02d", dni, godziny, minuty, sekundy);

  tft.setTextSize(1);
  tft.setCursor(240, wierszC);
  tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
  tft.print(uptimeBuff);

}





void TFTDisplay::drawConfig() {
  if (!isSettingsActive) {


    tft.setTextSize(3);
    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);

    //#if defined DEVNAME_ID
    tft.setCursor(75,  80); tft.print("ID"); tft.print(ControllerID);
    //#endif

    tft.setCursor(50, 120); tft.print("SKONFIGURUJ");
    tft.setCursor(50, 160); tft.print(" STEROWNIK ");


  }
}





#if defined MY_INA226

void TFTDisplay::drawINA226() {
  //  if (!ina226 || !battery) return; // <<< bardzo ważne

  tft.setTextSize(1);

  if (ina226) {
    char buf[32];

    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
    //  tft.setCursor(200, wierszD);

    tft.setCursor(0, wierszD);
    sprintf(buf, "U:%.2fV", ina226->getVoltage());
    tft.print(buf);

    tft.setCursor(52, wierszD);
    sprintf(buf, "I:%.1fmA", ina226->getCurrent());
    tft.print(buf);

    tft.setCursor(105, wierszD);
    sprintf(buf, "P:%.2fW", ina226->getPower() / 1000.0f);
    tft.print(buf);

    tft.setCursor(156, wierszD);
    sprintf(buf, "E:%.3fkWh", ina226->getEnergy());
    tft.print(buf);
  }  else {
    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
    tft.setCursor(100, wierszD);
    tft.print("ina226 ERROR");
  }



#if defined(MY_ADS1115) || defined(MY_DS3231)
  if (battery) {
    char bufVP[128];
    snprintf(bufVP, sizeof(bufVP), "BAT:%.2fV/%d%%", battery->getVoltage(), battery->getPercent());
    tft.setCursor(225, wierszD);
    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
    tft.print(bufVP); tft.print(" ");
  }  else {
    tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
    tft.setCursor(225, wierszD);
    tft.print("battery ERROR");
  }
#endif

}


#endif


#if defined MY_COVER
void TFTDisplay::drawShutterNames() {
  if (isSettingsActive) {


    tft.setTextSize(1);

    for (int i = 0; i < shuttersQty; i++) {

      tft.setTextColor(COLOR_GREEN, COLOR_BLACK);
      tft.setCursor(kolumna1, wierszRS_[i]);

      char buf[4];
      snprintf(buf, sizeof(buf), "%02d", i + 1);  // wyrównanie do prawej w 2 znakach
      /*
        Co robi %02d?
        %d – liczba dziesiętna,
        2 – szerokość co najmniej 2 znaków,
        0 – wypełnienie zerami z lewej strony.
      */
      tft.print(buf);

      tft.setCursor(kolumna2, wierszRS_[i]);




      if (strlen(RSnameDynamic[i]) > 0) {
        tft.setTextColor(COLOR_GREEN, COLOR_BLACK);
        tft.print(RSnameDynamic[i]);
      } else {
        tft.setTextColor(COLOR_RED, COLOR_BLACK);
        tft.print(RSnameStatic[i]);
      }
    }
  }
}
#endif

#if defined MY_RELAY


void TFTDisplay::drawRelayNames() {
  if (isSettingsActive) {



    tft.setTextSize(1);

    for (int8_t i = shuttersQty * 2; i < RELAY_MAX_CHANNELS_QTY; i++) {
      if (relay_[i]) {

        tft.setTextColor(COLOR_GREEN, COLOR_BLACK);
        tft.setCursor( (i % 2 == 0) ? kolumnaA : (kolumnaD) , (wierszR_[i / 2] )  );

        char buf[4];
        snprintf(buf, sizeof(buf), "%02d", i + 1);  // wyrównanie do prawej w 2 znakach
        /*
          Co robi %02d?
          %d – liczba dziesiętna,
          2 – szerokość co najmniej 2 znaków,
          0 – wypełnienie zerami z lewej strony.
        */
        tft.print(buf);

        tft.setCursor( (i % 2 == 0) ? kolumnaB : (kolumnaE) , (wierszR_[i / 2]  ) );
        if (strlen(RelayNameDynamic[i]) > 0) {
          tft.setTextColor(COLOR_GREEN, COLOR_BLACK);
          tft.print(RelayNameDynamic[i]);
        } else {
          tft.setTextColor(COLOR_RED, COLOR_BLACK);
          tft.print(RelayNameStatic[i]);
        }



        tft.setCursor( (i % 2 == 0) ? kolumnaC : (kolumnaF) , (wierszR_[i / 2] )  );

        switch (relay_[i]->isOn()) {
          case  0:
            tft.setTextColor(COLOR_RED, COLOR_BLACK);
            tft.print("  OFF ");
            break;
          case  1:
            tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
            tft.print("  ON  ");
            break;
        }
      }
    }
  }
}
#endif


////btn_IN
////SensorStatus[i]= sensor_IN[i]->getChannel()->getValueBool();
//
//#if defined SENSORS
//void TFTDisplay::drawSensorStatus(bool sensorStatus) {
//
//  tft.setTextSize(1);
//  tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);
//
//  static bool last_getSensorStatus[32];
//
//  //  for (int i = 0; i < BUTTON_NUMBER + SENSOR_NUMBER; i++) {
//
//  //    for (int i = shuttersQty * 2; i < MAX_CHANNELS_QTY; i++) {
//
//  //       Serial.println( sensor_IN[0]->getValue() );
//
//  for (int i = INPUT_MAX_QTY - sensorsQty; i < INPUT_MAX_QTY; i++) {
//    //
//    ////    ButtonStatus[i] = btn_IN[i]->getChannel()->getValueBool();
//    //    SensorStatus[i] = sensor_IN[i]->getChannel()->getValueBool();
//    //    SensorStatus[i] = sensor_IN[i]->getValue();
//
//    if (last_getSensorStatus[i] != SensorStatus[i] || sensorStatus == 1) {
//      last_getSensorStatus[i] = SensorStatus[i];
//      //      tft.setCursor( kolumna2, wiersz_[i]/2 );
//      tft.setCursor( (i % 2 == 0) ? kolumnaB : (kolumnaE) , (wierszS_[i / 2] ) );
//      switch (SensorStatus[i]) {
//        case  0: {
//            tft.setTextColor(COLOR_RED, COLOR_BLACK);
//            String nazwa = "StatusSensor " + String(i) + " OFF ";
//            tft.print(nazwa);
//            break;
//          }
//        case  1: {
//            tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
//            String nazwa = "StatusSensor " + String(i) + " ON";
//            tft.print(nazwa);
//            break;
//          }
//      }
//    }
//  }
//}
//#endif //SENSORS
//

#if defined MY_RELAY

void TFTDisplay::drawRelayStatus(bool RelayStatus) {
  if (isSettingsActive == 1) {

    tft.setTextSize(1);
    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);

    static bool last_getRelayStatus[32];

    for (int8_t i = shuttersQty * 2; i < RELAY_MAX_CHANNELS_QTY; i++) {
      if (relay_[i]) {

        if (last_getRelayStatus[i] != relay_[i]->isOn() || RelayStatus == 1) {
          last_getRelayStatus[i] = relay_[i]->isOn();
          //      tft.setCursor( kolumna2, wiersz_[i]/2 );
          tft.setCursor( (i % 2 == 0) ? kolumnaC : (kolumnaF) , (wierszR_[i / 2] ) );
          switch (relay_[i]->isOn()) {
            case  0:
              tft.setTextColor(COLOR_RED, COLOR_BLACK);
              tft.print("  OFF ");
              break;
            case  1:
              tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
              tft.print("  ON  ");
              break;
          }
        }
      }
    }
  }
}
#endif




#if defined MY_COVER





void TFTDisplay::drawShutterStatus() {
  if (isSettingsActive == 1) {
    char buf[32]; // Rozmiar dostosowany do najdłuższego przewidywanego napisu


    static bool initRSVariables;
    if (!initRSVariables) {
      initRSVariables = true;

      for (int8_t i = 0; i < RS_MAX_CHANNELS_QTY; i++) {
        last_getCurrentPosition[i]  = 255;
        last_getCurrentDirection[i] = 255;
        last_getTargetPosition[i]   = 255;
      }
    }


    for (int8_t i = 0; i < shuttersQty; i++) {


      if (rs_[i]) {



        if (last_getCurrentPosition[i] != rs_[i]->getCurrentPosition()) {
          last_getCurrentPosition[i] = rs_[i]->getCurrentPosition();
          tft.setTextSize(1);
          tft.setCursor( kolumna3, wierszRS_[i] );
          switch (rs_[i]->getCurrentPosition()) {
            case  -1:
              tft.setTextColor(COLOR_SUPLA2, COLOR_BLACK);
              tft.print(" skalibruj ");
              break;
            case  0:
              tft.setTextColor(COLOR_WHITE, COLOR_BLACK);
              tft.print("  otwarta  ");
              break;
            case  100:
              tft.setTextColor(COLOR_RED, COLOR_BLACK);
              tft.print("  zamknieta ");
              break;
            default:
              tft.setTextColor(COLOR_SUPLA, COLOR_BLACK);
              tft.setCursor(kolumna3 + 10, wierszRS_[i]); tft.print("   "); tft.print(rs_[i]->getCurrentPosition()); tft.print(" %  ");
              break;
          }
        }

        if (last_getCurrentDirection[i] != rs_[i]->getCurrentDirection()) {
          last_getCurrentDirection[i] = rs_[i]->getCurrentDirection();
          tft.setCursor( kolumna4 - 5, wierszRS_[i] );
          tft.setTextSize(1);

          Serial.printf("rs_[%di]->getCurrentDirection()\t", i);

          switch (rs_[i]->getCurrentDirection()) {

            case  0://STOP
              tft.setTextColor(COLOR_RED, COLOR_BLACK); tft.print("    STOP    ");
              break;

            case  1://DOWN
              switch (rs_[i]->getNEWCurrentPosition()) {
                case  ( 0):   tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition());  break;
                case  (-1):   tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); break;
                case  (-2):   tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); break;
                case  (-3):   tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); break;
                case  (-4):   tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("  MOVE DOWN "); break;
                case  ( 100): tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("    CLOSE   "); break;
                /*
                              case  (-1):
                                tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print(" >> down << ");
                                break;
                              case  (-4):
                                //    tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("CLOSE >> ");
                                break;
                              case  100:
                                break;
                */
                default:
                  tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("DOWN >> ");
                  tft.setTextColor(COLOR_SUPLA, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" %  ");
                  break;
              }
              break;

            case  2://UP
              switch (rs_[i]->getNEWCurrentPosition()) {
                case  ( 0):  tft.setTextColor(COLOR_CYAN,   COLOR_BLACK); tft.print("    OPEN    ");                  break;
                case  (-1):  tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); break;
                case  (-2):  tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); break;
                case  (-3):  tft.setTextColor(COLOR_CYAN,   COLOR_BLACK); tft.print("  MOVE UP   ");                  break;
                case  (-4):  tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); break;
                case  (100): tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); break;
                /*
                              case  (-1):
                                tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print(" >>  up  << ");
                                break;
                              case  0:
                                break;
                              case  (-3):
                                //  tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("OPEN  >> ");
                                break;
                */
                default:
                  tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("  UP >> ");
                  tft.setTextColor(COLOR_YELLOW, COLOR_BLACK); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" %  ");
                  break;
              }
              break;

          }

          /*
                  Serial.print("rs_[");
                  Serial.print(i);
                  Serial.print("i]->getMotorUpsideDown()\t");
          */
          //          Serial.printf("rs_[%di]->getMotorUpsideDown()\t", i);


          /*

                  //    Serial.print("rs_[i]->getTargetPosition()\t"); Serial.println(rs_[i]->getTargetPosition());

                  switch (rs_[i]->getNEWCurrentPosition()) {
                    case  0:
                      tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("OPEN     >> "); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" % ");  // tft.print(" ");  tft.print(rs_[i]->getTargetPosition());
                      break;
                    case  100:
                      tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("CLOS     >> "); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" % "); //  tft.print(" ");  tft.print(rs_[i]->getTargetPosition());
                      break;
                    case  (-1):
                      tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("UNKNOWN  >> "); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" % "); //  tft.print(" ");  tft.print(rs_[i]->getTargetPosition());
                      break;
                    case  (-2):
                      tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("STOP     >> "); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" % "); //  tft.print(" ");  tft.print(rs_[i]->getTargetPosition());
                      break;
                    case  (-3):
                      tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("MOVE_UP  >> "); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" % "); //  tft.print(" ");  tft.print(rs_[i]->getTargetPosition());
                      break;
                    case  (-4):
                      tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("MOVE_DOWN >> "); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" % "); //  tft.print(" ");  tft.print(rs_[i]->getTargetPosition());
                      break;
                    default:
                      tft.setTextColor(COLOR_CYAN, COLOR_BLACK);   tft.print("NEW_POSIT >> "); tft.print(rs_[i]->getNEWCurrentPosition()); tft.print(" % "); //  tft.print(" ");  tft.print(rs_[i]->getTargetPosition());
                      break;
                  }
          */
        }

      }
    }
  }

}
#endif



#endif //TFTDISPLAY
