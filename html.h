#pragma once

#include "main_text_config.h"

#include "CustomCheckbox.h"
#include "my_custom_parameter.h"
#include "web_interface_manager.h"


#include <supla/network/html/div.h>
#include <supla/network/html/h3_tag.h>
#include <supla/network/html/h2_tag.h>

#include <supla/network/html/custom_text_parameter.h>
#include <supla/network/html/button_type_parameters.h>
#include <supla/network/html/select_input_parameter.h>
#include <supla/network/html/text_cmd_input_parameter.h>


Supla::Html::MyCustomParameter *ds1Qty_ = nullptr;
Supla::Html::MyCustomParameter *ds2Qty_ = nullptr;

//Supla::Html::MyCustomParameter *comfortUp_[RS_MAX_CHANNELS_QTY] = {};
//Supla::Html::MyCustomParameter *comfortDown_[RS_MAX_CHANNELS_QTY] = {};

//Supla::Html::CustomTextParameter *relayName_[RELAY_MAX_CHANNELS_QTY] = {};
//Supla::Html::CustomTextParameter *rsName_[RS_MAX_CHANNELS_QTY] = {};


Supla::Html::ButtonTypeParameters *btnType_[RELAY_MAX_CHANNELS_QTY * 2] = {};
Supla::Html::ButtonTypeParameters *btnTypeUP_[RS_MAX_CHANNELS_QTY * 2] = {};
Supla::Html::ButtonTypeParameters *btnTypeDOWN_[RS_MAX_CHANNELS_QTY * 2] = {};

Supla::Html::SelectInputParameter *relayState_[RELAY_MAX_CHANNELS_QTY] = {};
Supla::Html::SelectInputParameter *buttonType_[RELAY_MAX_CHANNELS_QTY] = {};



#if defined(TEST_MULTI_MY_DS18B20)

// --- Funkcja skanująca (wywołaj ją w setup() przed inicjalizacją serwera) ---
void scanOneWire(int pin) {
  OneWire ow(pin);
  uint8_t address[8];
  sensorsFoundCount = 0;

  ow.reset_search();
  while (ow.search(address) && sensorsFoundCount < 8) {
    if (OneWire::crc8(address, 7) == address[7]) {
      // Kopiuj adres bajtowy
      memcpy(foundSensors[sensorsFoundCount].addr, address, 8);
      // Zamień na HEX dla WebServera
      for (int j = 0; j < 8; j++) {
        sprintf(&foundSensors[sensorsFoundCount].hexStr[j * 2], "%02X", address[j]);
      }
      foundSensors[sensorsFoundCount].hexStr[16] = '\0';
      sensorsFoundCount++;
    }
  }
}

// --- Funkcja budująca parametry (wywołaj w miejscu, gdzie tworzysz relayState_) ---
void createDsSelectors() {
  sensorsFoundCount = 8;


  for (int i = 0; i < 8; i++) {
    char paramLabel[32];
    char paramName[20];
    snprintf(paramLabel, sizeof(paramLabel), "Czujnik dla kanału %d", i + 1);
    snprintf(paramName, sizeof(paramName), "ds_assignment_%d", i);



    auto dsSelect = new Supla::Html::SelectInputParameter(paramName, paramLabel);

    // Opcja domyślna
    dsSelect->registerValue("Brak / Nieużywany", 0);

    // Dodaj wszystkie znalezione podczas skanowania czujniki
    for (int s = 1; s <= sensorsFoundCount; s++) {
      //      dsSelect->registerValue(foundSensors[s].hexStr, s);
      //      dsSelect->registerValue(paramName, s);
      String hexAddr = addressToHex(dsAddresses[s]);

      dsSelect->registerValue(hexAddr.c_str(), s);

    }
    // Dodaj do serwera (zakładając, że masz suplaServer)
    // suplaServer.addParameter(dsSelect);
  }
}

#endif







void html() {




  // HTML www component
  new Supla::Html::DeviceInfo(&SuplaDevice);
  new Supla::Html::WifiParameters;
#if defined ETHERNET_W5500 || defined ETHERNET_LAN8720MAC || defined ETHERNET_LAN8720
  new Supla::Html::EthernetParameters;
#endif
  new Supla::Html::ProtocolParameters;

  new Supla::Html::CustomTextParameter(DEV_NAME, "Device name", 30);

  new Supla::Html::StatusLedParameters;

  auto textCmd = new Supla::Html::TextCmdInputParameter("textCmd Reset", "Reset to factory");
  textCmd->registerCmd("RESET", Supla::ON_EVENT_1);
  textCmd->addAction(Supla::RESET_TO_FACTORY_SETTINGS, SuplaDevice, Supla::ON_EVENT_1);

  new Supla::Html::DivEnd();


  new Supla::Html::DivBegin("box");
  new Supla::Html::H3Tag("Channel Settings");
  new Supla::Html::CustomCheckbox("Aktywuj Ustawienia", "en_rs_key_html", "tag_rs");
  new Supla::Html::MyCustomParameter("ROLLERSHUTTER_BOX",  "Liczba Rolet", RS_MIN_CHANNELS_QTY, RS_MAX_CHANNELS_QTY, RS_DEFAULT_CHANNELS_QTY);
  new Supla::Html::DivEnd();


  new Supla::Html::DivBegin("box", "button_settings_box");
  new Supla::Html::H3Tag("Time Button Settings");
  new Supla::Html::ButtonHoldTimeParameters();
  new Supla::Html::ButtonMulticlickParameters();
  new Supla::Html::DivEnd();

#if defined(SENSORS)
  new Supla::Html::DivBegin("box");
  new Supla::Html::H3Tag("SENSORY BINARNE");
  new Supla::Html::CustomCheckbox("Aktywuj Sensory Binarne", "en_sens_binary_key_html", "tag_sens_binary");
  new Supla::Html::MyCustomParameter("SENSORS_BOX", "Liczba Sensorów", SENSORS_MIN_CHANNELS_QTY, SENSORS_MAX_CHANNELS_QTY, SENSORS_DEFAULT_CHANNELS_QTY);
  new Supla::Html::DivEnd();
#endif


#if defined(MY_DS18B20_1)
  new Supla::Html::DivBegin("box");
  new Supla::Html::H3Tag("DALLAS 1");
  new Supla::Html::CustomCheckbox("Aktywuj Czujnik 1 DS18B20", "en_sens_ds1_key_html", "tag_sens_ds1");

#if defined(MY_MULTI_DS18B20)
  new Supla::Html::MyCustomParameter("DS1_BOX",  "Liczba DS1", 0, 8, 0);
#endif

  new Supla::Html::DivEnd();
#endif


  //  new Supla::Html::DivEnd();


#if defined(MY_DS18B20_2)
  new Supla::Html::DivBegin("box");
  new Supla::Html::H3Tag("DALLAS 2");
  new Supla::Html::CustomCheckbox("Aktywuj Czujnik 2 DS18B20", "en_sens_ds2_key_html", "tag_sens_ds2");

#if defined(MY_MULTI_DS18B20)
  new Supla::Html::MyCustomParameter("DS2_BOX",  "Liczba DS2", 0, 8, 0);
#endif

  new Supla::Html::DivEnd();
#endif


  //  new Supla::Html::DivEnd();



#if defined(TEST_MULTI_MY_DS18B20)
  new Supla::Html::DivBegin("box");
  new Supla::Html::H3Tag("CZUJNIKI DALLAS");
  createDsSelectors();
  new Supla::Html::DivEnd();
#endif






#if defined(DS1_MAX_CHANNELS_QTYx)

  for (int i = 0; i < DS1_MAX_CHANNELS_QTY; i++) {
    char boxDS1Id[20];     snprintf(boxDS1Id,     sizeof(boxDS1Id),     "ds1_box_%d",                         i);
    char labelH3[48];      snprintf(labelH3,      sizeof(labelH3),      "Dallas Magistrala 1 - Czujnik # %d", i + 1);
    char ds1ParamName[39]; snprintf(ds1ParamName, sizeof(ds1ParamName), "ds1Addr_%d",                         i);
    char ds1Label[40];     snprintf(ds1Label,     sizeof(ds1Label),     "Adres 64-bit (HEX) dla DS1 # %d",    i + 1);

    new Supla::Html::DivBegin("box", boxDS1Id);
    new Supla::Html::H3Tag(labelH3);
    new Supla::Html::CustomTextParameter(ds1ParamName, ds1Label, 20);
    new Supla::Html::DivEnd();
  }

#endif
#if defined(DS2_MAX_CHANNELS_QTYx)

  for (int i = 0; i < DS2_MAX_CHANNELS_QTY; i++) {
    char boxDS2Id[20]; snprintf(boxDS2Id,          sizeof(boxDS2Id),     "ds2_box_%d",                         i);
    char labelH3[48]; snprintf(labelH3,            sizeof(labelH3),      "Dallas Magistrala 2 - Czujnik # %d", i + 1);
    char ds2ParamName[20]; snprintf(ds2ParamName,  sizeof(ds2ParamName), "ds2Addr_%d",                         i);
    char ds2Label[40]; snprintf(ds2Label,          sizeof(ds2Label),     "Adres 64-bit (HEX) dla DS2 # %d",    i + 1);

    new Supla::Html::DivBegin("box", boxDS2Id);
    new Supla::Html::H3Tag(labelH3);
    new Supla::Html::CustomTextParameter(ds2ParamName, ds2Label, 20);
    new Supla::Html::DivEnd();
  }


#endif






  // 2. Generujemy wszystkie możliwe boxy RS (np. max 8)
  for (int i = 0; i < RS_MAX_CHANNELS_QTY; i++) {
    char id[20], label[32];
    snprintf(id,    sizeof(id),    "rs_box_%d",                i);
    snprintf(label, sizeof(label), "Ustawienia Rolety # %02d", i + 1);

    char boxRSName_buf[64], rsName_buf[32], rsLabel_buf[64];
    snprintf(boxRSName_buf, sizeof(boxRSName_buf), "Relay # %02d and %02d / Input # %02d and %02d", i * 2 + 1, i * 2 + 2, i * 2 + 1, i * 2 + 2);
    snprintf(rsName_buf,    sizeof(rsName_buf),    "%02d_rsName",                i);
    snprintf(rsLabel_buf,   sizeof(rsLabel_buf),   "Roller Shutter # %02d Name", i + 1);

    char upParamValue_buf[16], upLabel[32], downParamValue_buf[16], downLabel[32];


    snprintf(upParamValue_buf,   sizeof(upParamValue_buf),   "%02d_comfortUp",             i);
    snprintf(upLabel,            sizeof(upLabel),            "Comfort # %02d Up",          i + 1);
    snprintf(downParamValue_buf, sizeof(downParamValue_buf), "%02d_comfortDown",           i);
    snprintf(downLabel,          sizeof(downLabel),          "Comfort # %02d Down",        i + 1);


    new Supla::Html::DivBegin("box", id); // ID musi pasować do skryptu JS
    new Supla::Html::H3Tag(label);
    new Supla::Html::H2Tag(boxRSName_buf);
    new Supla::Html::CustomTextParameter(rsName_buf, rsLabel_buf, strlen(rsLabel_buf));

    new Supla::Html::MyCustomParameter(
      upParamValue_buf,
      upLabel,
      1,    // min
      49,  // max
      22  // wartość startowa
    );

    new Supla::Html::MyCustomParameter(
      downParamValue_buf,
      downLabel,
      51,   // min
      99,  // max
      77  // wartość startowa
    );


    //    char labelBuf[32];
    //    snprintf(labelBuf, sizeof(labelBuf), "Button %02d UP", i + 1);
    //
    //    btnTypeUP_[i] = new Supla::Html::ButtonTypeParameters( (i * 2) + 1 + ChNr_BUTTON_RS, labelBuf);
    //    //    btnTypeUP_[i]->addMonostableOption();
    //    //    btnTypeUP_[i]->addBistableOption();
    //
    //    snprintf(labelBuf, sizeof(labelBuf), "Button %02d DOWN", i + 1);
    //    btnTypeDOWN_[i] = new Supla::Html::ButtonTypeParameters( (i * 2) + 2 + ChNr_BUTTON_RS, labelBuf);
    //    //    btnTypeDOWN_[i]->addMonostableOption();
    //    //    btnTypeDOWN_[i]->addBistableOption();
    //
    //    btnTypeUP_[i]->addDefaultOptions();
    //    btnTypeDOWN_[i]->addDefaultOptions();



    new Supla::Html::DivEnd();


  }




  // 3. Generujemy wszystkie możliwe boxy Relay (np. max 8)
  for (int i = 0; i < RELAY_MAX_CHANNELS_QTY; i++) {
    char id[20];                  snprintf(id,                  sizeof(id),                  "relay_box_%d",                i     );
    char label[32];               snprintf(label,               sizeof(label),               "Ustawienia Przekaźnika %d",   i + 1 );
    char boxRelayName_buf[64];    snprintf(boxRelayName_buf,    sizeof(boxRelayName_buf),    "Relay # %02d / Input # %02d", i + 1, i + 1 );

    char relayName_buf[32];      snprintf(relayName_buf,        sizeof(relayName_buf),       "%02d_relayName",              i     );
    char relayLabel_buf[64];     snprintf(relayLabel_buf,       sizeof(relayLabel_buf),      "Relay %02d Name",             i + 1 );

    char relayStateBuf[32];       snprintf(relayStateBuf,       sizeof(relayStateBuf),       "%02d_relayState",             i     );
    char relayStateLabelBuf[32];  snprintf(relayStateLabelBuf,  sizeof(relayStateLabelBuf),  "Relay # %02d State",          i + 1 );
    char buttonTypeBuf[32];       snprintf(buttonTypeBuf,       sizeof(buttonTypeBuf),       "%02d_buttonType",             i     );
    char buttonStateLabelBuf[16]; snprintf(buttonStateLabelBuf, sizeof(buttonStateLabelBuf), "Button # %02d",               i + 1 );


    new Supla::Html::DivBegin("box", id);
    new Supla::Html::H3Tag(label);
    new Supla::Html::H2Tag(boxRelayName_buf);
    new Supla::Html::CustomTextParameter(relayName_buf, relayLabel_buf, strlen(relayLabel_buf));

    relayState_[i] = new Supla::Html::SelectInputParameter(relayStateBuf, relayStateLabelBuf);
    relayState_[i]->registerValue("OFF",     OFF_);
    relayState_[i]->registerValue("ON",      ON_);
    relayState_[i]->registerValue("RESTORE", RESTORE_);





    buttonType_[i] = new Supla::Html::SelectInputParameter(buttonTypeBuf, buttonStateLabelBuf);
    buttonType_[i]->registerValue("BTN_MONOSTABLE",       BTN_MONOSTABLE);
    buttonType_[i]->registerValue("BTN_BISTABLE",         BTN_BISTABLE);
    buttonType_[i]->registerValue("MOTION_SENSOR_NO",     MOTION_SENSOR_NO);
    buttonType_[i]->registerValue("MOTION_SENSOR_NC",     MOTION_SENSOR_NC);
    // buttonType_[i]->registerValue("BTN_CENTRAL",      BTN_CENTRAL);




    // btnType_[i] = new Supla::Html::ButtonTypeParameters( i + ChNr_BUTTON_RELAY, buttonStateLabelBuf);
    // btnType_[i]->addDefaultOptions();
    // btnType_[i]->addMonostableOption();
    // btnType_[i]->addBistableOption();
    // btnType_[i]->addMotionSensorOption();
    // btnType_[i]->addCentralControlOption();

    new Supla::Html::DivEnd();


  }

  new Supla::Html::WebInterfaceManager();


  new Supla::Html::DivBegin();


}
