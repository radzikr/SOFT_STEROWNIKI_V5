#pragma once
#include "board_definitions.h"
//#include "custom_actions.h"

#if defined(SENSORS)
void setSensor(int element_) {


  if (EkspanderNumberButton[element_] != 255) {
    sensor_IN[element_] = new Supla::Sensor::Binary(
      exp_MCP23017[ EkspanderNumberButton[element_] ],
      buttonPin[element_],
      true, true
    );
  } else {
    sensor_IN[element_] = new Supla::Sensor::Binary(buttonPin[element_], true, true);
  }

  sensor_IN[element_]->getChannel()->setDefault(SUPLA_CHANNELFNC_OPENINGSENSOR_WINDOW );
  sensor_IN[element_]->getChannel()->setChannelNumber(element_ + 1 + ChNr_SENSOR );

  //  String name = "Sensor IN " + String(element_ + 1 ); //+ ChNr_SENSOR
  //  sensor_IN[element_]->setInitialCaption(name.c_str());

  //  sensor_IN[element_]->setInitialCaption("Czujnik cyfrowy S2");


  char nameSensor[32]; // Rozmiar dostosowany do najdłuższego przewidywanego napisu
  snprintf(nameSensor, sizeof(nameSensor), "Binary Sensor (IN%02d)", element_ + 1);
  sensor_IN[element_]->setInitialCaption(nameSensor);

}

#endif //SENSORS


void setButton( int element_) {


  // Sprawdzamy czy to Waveshare - ona NIE wspiera ekspandera dla przycisków
#if defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)
  btn_IN[element_] = new Supla::Control::Button(buttonPin[element_], true, true);
#else
  // Inne płyty mogą mieć przyciski na ekspanderze
  if (EkspanderNumberButton[element_] != 255) {
    btn_IN[element_] = new Supla::Control::Button(exp_MCP23017[EkspanderNumberButton[element_]], buttonPin[element_], true, true);
  } else {
    btn_IN[element_] = new Supla::Control::Button(buttonPin[element_], true, true);
  }
#endif

  if (btn_IN[element_]) {



    btn_IN[element_]->setButtonNumber(element_);
    //    btn_IN[element_]->setButtonNumber( element_ + ChNr_BUTTON_RELAY);
    //  btn_IN[element_]->setButtonType(Supla::Control::Button::ButtonType::BISTABLE);

    if (element_ < shuttersQty * 2) {
      btn_IN[element_]->setButtonType(Supla::Control::Button::ButtonType::MONOSTABLE);
    } else {

      // 2. Konfigurujemy akcję na podstawie załadowanego parametru
      switch (btnTypeParameters_[element_]) {
        case BTN_MONOSTABLE:
          // Przycisk monostabilny - standardowe przełączanie przekaźnika
          btn_IN[element_]->setButtonType(Supla::Control::Button::ButtonType::MONOSTABLE);
          //        SUPLA_LOG_DEBUG("Button %d configured as: Monostable", element_);
          break;

        case BTN_BISTABLE:
          // Przycisk bistabilny (np. włącznik światła ścienny)
          btn_IN[element_]->setButtonType(Supla::Control::Button::ButtonType::BISTABLE);
          //        SUPLA_LOG_DEBUG("Button %d configured as: Bistable", element_);
          break;

        case MOTION_SENSOR_NO:
          // Czujka ruchu - włącz przy wykryciu, wyłącz przy braku (zależnie od logiki)
          btn_IN[element_]->setButtonType(Supla::Control::Button::ButtonType::MOTION_SENSOR);
          //        SUPLA_LOG_DEBUG("Button %d configured as: Motion Sensor", element_);
          break;
        //
        case MOTION_SENSOR_NC:
          // Czujka ruchu - włącz przy wykryciu, wyłącz przy braku (zależnie od logiki)
          btn_IN[element_]->setButtonType(Supla::Control::Button::ButtonType::MOTION_SENSOR);
          //        SUPLA_LOG_DEBUG("Button %d configured as: Motion Sensor Revers", element_);
          break;

        // case BTN_CENTRAL:
        // Sterowanie centralne (np. wyłącz wszystko)
        // btn_IN[element_]->setButtonType(Supla::Control::Button::ButtonType::CENTRAL_CONTROL);
        // SUPLA_LOG_DEBUG("Button %d configured as: Central Control", element_);
        // break;

        default:
          //        // Domyślnie monostabilny, jeśli wartość jest nieznana
          //        // rel_btn[element_]->addAction(Supla::TOGGLE, relay_[element_], Supla::ON_PRESS);
          break;
      }
    }

    at_[element_] = new Supla::Control::ActionTrigger();
    at_[element_]->attach(btn_IN[element_]);

    int targetCh = element_ + ChNr_ACTIONTRIGGER;
    SUPLA_LOG_DEBUG("Inicjuje AT: Element %d -> Target Channel %d", element_, targetCh);
    at_[element_]->getChannel()->setChannelNumber(targetCh);


//    at_[element_]->getChannel()->setChannelNumber(element_ + ChNr_ACTIONTRIGGER);


    char nameAT[32]; // Rozmiar dostosowany do najdłuższego przewidywanego napisu
    snprintf(nameAT, sizeof(nameAT), "Button AT (IN%d)", element_ + 1);
    at_[element_]->setInitialCaption(nameAT);


  }

}



void setShutter(int element_) {
  //  SUPLA_LOG_DEBUG("# setShutter[%d] is not set", element_);


#if defined(MY_TCA9554)
  rs_[element_] = new Supla::Control::RollerShutter( exp_TCA9554AF, rsPinUpRelay[element_], rsPinDownRelay[element_] );
#else
  rs_[element_] = new Supla::Control::RollerShutter( exp_MCP23017[rsEkspanderNumberRelay[element_]], rsPinUpRelay[element_], rsPinDownRelay[element_] );
#endif


  rs_[element_]->addTiltFunctions(); //FASADÓWKI
  rs_[element_]->setRsConfigMotorUpsideDownEnabled(true);
  rs_[element_]->setRsConfigButtonsUpsideDownEnabled(true);

  rs_[element_]->getChannel()->setChannelNumber(element_ + ChNr_ROLLERSHUTTER);


  rs_[element_]->configComfortUpValue(comfortUpValue[element_]);
  rs_[element_]->configComfortDownValue(comfortDownValue[element_]);

  if (strlen(RSnameDynamic[element_]) > 0) {
    rs_[element_]->setInitialCaption(RSnameDynamic[element_]);
  } else {
    rs_[element_]->setInitialCaption(RSnameStatic[element_]);
  }

  // Wyliczamy indeksy w głównej tablicy btn_IN
  // Zakładając Twój poprzedni wzór:
  int upIdx   = (element_ * 2) + 0;
  int downIdx = (element_ * 2) + 1;

  // Sprawdzamy, czy przyciski w ogóle zostały stworzone w setButton()
  if (btn_IN[upIdx] != nullptr && btn_IN[downIdx] != nullptr) {

    // --- PRZYCISK GÓRA (UP) ---

    // Akcja lokalna: Kliknięcie otwiera lub zatrzymuje
    btn_IN[upIdx]->addAction(Supla::OPEN_OR_STOP,        rs_[element_], Supla::ON_CLICK_1);
    btn_IN[upIdx]->addAction(Supla::COMFORT_UP_POSITION, rs_[element_], Supla::ON_CLICK_2);



    // Akcje niestandardowe (ON_HOLD / ON_RELEASE)
    //    btn_IN[upIdx]->addAction(RS_MOVE_UP + element_, myCustomAction, Supla::ON_HOLD);
    //    btn_IN[upIdx]->addAction(RS_STOP + element_, myCustomAction, Supla::ON_RELEASE, true);


    // --- PRZYCISK DÓŁ (DOWN) ---

    // Akcja lokalna: Kliknięcie zamyka lub zatrzymuje
    btn_IN[downIdx]->addAction(Supla::CLOSE_OR_STOP,         rs_[element_], Supla::ON_CLICK_1);
    btn_IN[downIdx]->addAction(Supla::COMFORT_DOWN_POSITION, rs_[element_], Supla::ON_CLICK_2);




#if defined(CENTRAL_RS_BUTTON)
    btn_IN[CENTRAL_OPEN_RS_BUTTON - 1]->addAction(Supla::OPEN_OR_STOP,          rs_[element_], Supla::ON_CLICK_1);
    btn_IN[CENTRAL_OPEN_RS_BUTTON - 1]->addAction(Supla::COMFORT_UP_POSITION,   rs_[element_], Supla::ON_CLICK_2);

    btn_IN[CENTRAL_CLOSE_RS_BUTTON - 1]->addAction(Supla::CLOSE_OR_STOP,         rs_[element_], Supla::ON_CLICK_1);
    btn_IN[CENTRAL_CLOSE_RS_BUTTON - 1]->addAction(Supla::COMFORT_DOWN_POSITION, rs_[element_], Supla::ON_CLICK_2);

    btn_IN[CENTRAL_OPEN_RS_BUTTON  - 1]->addAction(OPEN_ALL, myCustomAction, Supla::ON_HOLD);
    btn_IN[CENTRAL_CLOSE_RS_BUTTON - 1]->addAction(OPEN_ALL, myCustomAction, Supla::ON_HOLD);


#endif

    // Akcje niestandardowe
    //    btn_IN[downIdx]->addAction(RS_MOVE_DOWN + element_, myCustomAction, Supla::ON_HOLD);
    //    btn_IN[downIdx]->addAction(RS_STOP + element_, myCustomAction, Supla::ON_RELEASE, true);

    //    SUPLA_LOG_DEBUG("RollerShutter[%d] attached to btn_IN indices: %d and %d", element_, upIdx, downIdx);
  } else {
    //    SUPLA_LOG_ERROR("RollerShutter[%d] - Buttons not initialized in btn_IN!", element_);
  }

  at_[upIdx]->setRelatedChannel(rs_[element_]);
  at_[downIdx]->setRelatedChannel(rs_[element_]);



  //  rs_open_btn[element_]  = new Supla::Control::Button(exp_MCP23017[rsEkspanderNumberButton[element_]], rsPinUpButton[element_],  true, true);
  //  rs_open_btn[element_]->setButtonNumber( (element_ * 2) + 1 + ChNr_BUTTON_RS );
  //  rs_open_btn[element_]->addAction(Supla::OPEN_OR_STOP, rs_[element_], Supla::ON_CLICK_1);
  //  rs_open_btn[element_]->addAction(RS_MOVE_UP + element_, myCustomAction, Supla::ON_HOLD);
  //  rs_open_btn[element_]->addAction(RS_STOP    + element_, myCustomAction, Supla::ON_RELEASE, true);



  //  rs_close_btn[element_] = new Supla::Control::Button(exp_MCP23017[rsEkspanderNumberButton[element_]], rsPinDownButton[element_],  true, true);
  //  rs_close_btn[element_]->setButtonNumber( (element_ * 2) + 2 + ChNr_BUTTON_RS );
  //  rs_close_btn[element_]->addAction(Supla::CLOSE_OR_STOP, rs_[element_], Supla::ON_CLICK_1);
  //  rs_close_btn[element_]->addAction(RS_MOVE_DOWN + element_, myCustomAction, Supla::ON_HOLD);
  //  rs_close_btn[element_]->addAction(RS_STOP      + element_, myCustomAction, Supla::ON_RELEASE, true);


  //  rs_[element_]->attach(btn_IN[ (element_ * 2) + 1 ], btn_IN[ (element_ * 2) + 2] );



  // Bistabilny (pstryczek - otwiera gdy włączony, stop gdy wyłączony)
  //  rs_open_btn[element_]->addAction(Supla::OPEN_OR_STOP, rs_[element_], Supla::ON_CHANGE);
  //  rs_close_btn[element_]->addAction(Supla::OPEN_OR_STOP, rs_[element_], Supla::ON_CHANGE);


  /*
    // Przycisk GÓRA
    if (rs_open_btn[element_ ]) {
      // Monostabilny (kliknicie otwiera lub zatrzymuje)
      rs_open_btn[element_]->addAction(Supla::OPEN_OR_STOP, rs_[element_], Supla::ON_CLICK_1);

      //      // Bistabilny (pstryczek - otwiera gdy włączony, stop gdy wyłączony)
      //      rs_open_btn[element_]->addAction(Supla::OPEN_OR_STOP, rs_[element_], Supla::ON_CHANGE);
      //
      //      // Motion Sensor (opcjonalnie: otwórz gdy wykryjesz ruch)
      //      rs_open_btn[element_]->addAction(Supla::OPEN, rs_[element_], Supla::ON_PRESS);
      //
      //      rs_open_btn[element_]->addAction(Supla::COMFORT_UP_POSITION,   rs_[element_], Supla::ON_CLICK_2);
    }


    // Przycisk DÓŁ
    if (rs_close_btn[element_]) {
      rs_close_btn[element_]->addAction(Supla::CLOSE_OR_STOP, rs_[element_], Supla::ON_CLICK_1);
      //      rs_close_btn[element_]->addAction(Supla::CLOSE_OR_STOP, rs_[element_], Supla::ON_CHANGE);
      //      rs_close_btn[element_]->addAction(Supla::CLOSE, rs_[element_], Supla::ON_PRESS);
      //
      //      rs_close_btn[element_]->addAction(Supla::COMFORT_DOWN_POSITION, rs_[element_], Supla::ON_CLICK_2);
    }
    rs_[element_]->attach(btn_IN[element_ * 2], btn_IN[element_ * 2 + 1]);
  */

}



void setRelay( int element_) {
  //  SUPLA_LOG_DEBUG("# setRelay[%d] is not set", element_);


#if defined(MY_TCA9554)
  relay_[element_] = new Supla::Control::Relay(exp_TCA9554AF, relayPin[element_], true);
#else
  relay_[element_] = new Supla::Control::Relay(exp_MCP23017[EkspanderNumberRelay[element_]], relayPin[element_], true);
#endif

  relay_[element_]->getChannel()->setChannelNumber(element_ + ChNr_RELAY);

  //  relay_[element_]->getChannel()->setFuncList(239); // Tutaj Twoje stare 239 zadziała poprawnie
  relay_[element_]->getChannel()->setDefault(SUPLA_CHANNELFNC_LIGHTSWITCH);

  switch (relayStateValue_[element_]) {
    case OFF_:       relay_[element_]->setDefaultStateOff();       break;
    case ON_:        relay_[element_]->setDefaultStateOn();        break;
    case RESTORE_:   relay_[element_]->setDefaultStateRestore();   break;
    default:         /* Opcjonalnie: obsługa nieznanego stanu   */ break;
  }

  if (strlen(RelayNameDynamic[element_]) > 0) {
    relay_[element_]->setInitialCaption(RelayNameDynamic[element_]);
  } else {
    relay_[element_]->setInitialCaption(RelayNameStatic[element_]);
  }


  //  rel_btn[element_] = new Supla::Control::Button(exp_MCP23017[EkspanderNumberButton[element_]], buttonPin[element_], true, true);
  //  rel_btn[element_]->setButtonNumber( element_ + 0 + ChNr_BUTTON_RELAY);


  //  if (rel_btn[element_]) {


  // 1. Ustawiasz typ na bistabilny
  //    rel_btn[element_]->setButtonType(Supla::Control::Button::ButtonType::BISTABLE);

  // 2. Ręcznie przypisujesz akcję przełączania (TOGGLE)
  // do zdarzenia zmiany stanu (ON_CHANGE)
  //      rel_btn[element_]->addAction(Supla::TOGGLE, relay_[element_], Supla::ON_CHANGE);


  //    myCentralButton->setButtonType(Supla::Control::Button::ButtonType::MONOSTABLE);
  //        rel_btn[element_]->setButtonType(Supla::Control::Button::ButtonType::BISTABLE);
  //    //    myCentralButton->setButtonType(Supla::Control::Button::ButtonType::MOTION_SENSOR);
  //    //  myCentralButton->setButtonType(Supla::Control::Button::ButtonType::CENTRAL_CONTROL);
  //
  //    relay_[element_]->attach(rel_btn[element_]);


  // 2. Konfigurujemy akcję na podstawie załadowanego parametru




  switch (btnTypeParameters_[element_]) {
    case BTN_MONOSTABLE:
      // Przycisk monostabilny - standardowe przełączanie przekaźnika
      btn_IN[element_]->addAction(Supla::TOGGLE, relay_[element_], Supla::ON_CLICK_1);
      //        SUPLA_LOG_DEBUG("Button %d configured as: Monostable", element_);




      break;

    case BTN_BISTABLE:
      // Przycisk bistabilny (np. włącznik światła ścienny)
      btn_IN[element_]->addAction(Supla::TOGGLE, relay_[element_], Supla::ON_CHANGE);
      //        SUPLA_LOG_DEBUG("Button %d configured as: Bistable", element_);
      break;

    case MOTION_SENSOR_NO:
      // Czujka ruchu - włącz przy wykryciu, wyłącz przy braku (zależnie od logiki)
      btn_IN[element_]->addAction(Supla::TURN_ON, relay_[element_],  Supla::ON_PRESS);
      btn_IN[element_]->addAction(Supla::TURN_OFF, relay_[element_], Supla::ON_RELEASE);
      //        SUPLA_LOG_DEBUG("Button %d configured as: Motion Sensor", element_);
      break;
    //
    case MOTION_SENSOR_NC:
      // Czujka ruchu - włącz przy wykryciu, wyłącz przy braku (zależnie od logiki)
      btn_IN[element_]->addAction(Supla::TURN_OFF, relay_[element_], Supla::ON_PRESS);
      btn_IN[element_]->addAction(Supla::TURN_ON, relay_[element_],  Supla::ON_RELEASE);
      //        SUPLA_LOG_DEBUG("Button %d configured as: Motion Sensor Revers", element_);
      break;

    //      case BTN_CENTRAL:
    //        // Sterowanie centralne (np. wyłącz wszystko)
    //        // rel_btn[element_]->addAction(Supla::TURN_OFF, someOtherObject, Supla::ON_PRESS);
    //        SUPLA_LOG_DEBUG("Button %d configured as: Central Control", element_);
    //        break;

    default:
      // Domyślnie monostabilny, jeśli wartość jest nieznana
      // rel_btn[element_]->addAction(Supla::TOGGLE, relay_[element_], Supla::ON_PRESS);
      break;
  }


  at_[element_]->setRelatedChannel(relay_[element_]);



  // 1. DLA MONOSTABILNYCH (Przycisk dzwonkowy)
  // Reaguje na krótkie kliknięcie
  //    rel_btn[element_]->addAction(Supla::TOGGLE, relay_[element_], Supla::ON_CLICK_1);
  /*
      // 2. DLA BISTABILNYCH (Klasyczny przełącznik światła)
      // Reaguje na każdą zmianę pozycji pstryczka (góra/dół)
      rel_btn[element_]->addAction(Supla::TOGGLE, relay_[element_], Supla::ON_CHANGE);

      // 3. DLA CZUJNIKÓW RUCHU (Motion Sensor)
      // Zazwyczaj chcemy, aby ruch włączał światło (ON), a brak ruchu wyłączał (OFF)
      rel_btn[element_]->addAction(Supla::TURN_ON, relay_[element_],  Supla::ON_PRESS);   // Wykryto ruch
      rel_btn[element_]->addAction(Supla::TURN_OFF, relay_[element_], Supla::ON_RELEASE); // Koniec ruchu

      // 4. DODATKOWE (Opcjonalne dla monostabilnych)
      // Przytrzymanie może np. wyłączyć wszystko (jeśli masz taką akcję)
      rel_btn[element_]->addAction(Supla::TURN_OFF, relay_[element_], Supla::ON_HOLD);
  */

  //      relay_[element_]->attach(rel_btn[element_]);



  //  }
}




void setButtonAction() {

#if defined(CENTRAL_RELAY_BUTTON)

  btn_IN[CENTRAL_LIGHT_OFF - 1]->addAction(RELAY_ALL_OFF, myCustomAction, Supla::ON_HOLD);
  btn_IN[CENTRAL_LIGHT_ON  - 1]->addAction(RELAY_ALL_ON,  myCustomAction, Supla::ON_HOLD);

#endif


}

void generateStaticNamesRS() {
  for (int element_ = 0; element_ < RS_MAX_CHANNELS_QTY; element_++) {
    char autoName[20];
    snprintf(autoName, sizeof(autoName), "Roller Shutter %02d", element_ + 1);
    // KOPIOWANIE zamiast przypisania:
    strncpy(RSnameStatic[element_], autoName, sizeof(RSnameStatic[element_]));
  }
}


void generateStaticNamesRelay() {
  for (int element_ = 0; element_ < RELAY_MAX_CHANNELS_QTY; element_++) {
    char autoName[20];
    snprintf(autoName, sizeof(autoName), "Relay %02d", element_ + 1);
    // KOPIOWANIE zamiast przypisania:
    strncpy(RelayNameStatic[element_], autoName, sizeof(RelayNameStatic[element_]));
  }
}




#if defined(TEST_MULTI_MY_DS18B20)


// Tablica na obiekty kanałów (zadeklarowana globalnie)
Supla::Sensor::DS18B20 *ds_channels[RELAY_MAX_CHANNELS_QTY] = {nullptr};
extern int sensorsFoundCount;

void initDsChannels() {

  Supla::Storage::Init();

  auto cfg = Supla::Storage::ConfigInstance();

  int selectedIndex = -1;

  for (int i = 0; i < 8; i++) {
    char paramName[20];
    snprintf(paramName, sizeof(paramName), "ds_assignment_%d", i);

    // 1. Odczytaj z pamięci zapisany indeks czujnika dla tego kanału
    //    if (Supla::Storage::ConfigInstance()->getInt32(paramName, &selectedIndex)) {
    if (cfg->getInt32(paramName, &selectedIndex)) {

      SUPLA_LOG_DEBUG("### selectedIndex: %d", selectedIndex);


      //    loadParam(paramName,   &selectedIndex);

      // 2. Sprawdź, czy indeks jest poprawny (czy taki czujnik istnieje w zeskanowanych)
      if (selectedIndex >= 0 && selectedIndex <= sensorsFoundCount) {

        //        SUPLA_LOG_DEBUG("### Kanał: %d  -> Przypisuję czujnik: %s", i+1,  foundSensors[selectedIndex].hexStr);
        SUPLA_LOG_DEBUG("### Kanał: %d  -> Przypisuję czujnik: %s", i + 1, addressToHex(dsAddresses[selectedIndex]).c_str());


        //        Serial.print("Kanał ");
        //        Serial.print(i);
        //        Serial.print(" -> Przypisuję czujnik: ");
        //        Serial.println(foundSensors[selectedIndex].hexStr);

        // 3. Utwórz kanał Supla używając adresu fizycznego z naszej struktury
        // pin to Twój GPIO od 1-wire, drugi argument to wskaźnik na 8-bajtowy adres
        ds_channels[i] = new Supla::Sensor::DS18B20(DS18B20_GPIO1, foundSensors[selectedIndex].addr);

        ds_channels[i]->getChannel()->setChannelNumber(i + ChNr_DS18B20_11);



        char nameDS1[32]; // Rozmiar dostosowany do najdłuższego przewidywanego napisu
        snprintf(nameDS1, sizeof(nameDS1), "nameDS1 # %d", selectedIndex);
        ds_channels[i]->setInitialCaption(nameDS1);



        //      } else {
        //        Serial.print("Kanał ");
        //        Serial.print(i);
        //        Serial.println(" -> Brak przypisanego czujnika (lub nie podłączony)");
      }
    }
  }
}



#endif
