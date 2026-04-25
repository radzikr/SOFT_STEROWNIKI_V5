#pragma once


#include "board_definitions.h"
#include "includes.h"
#include "variables.h"
#include "board_pin_variables.h"
#include "ChannelMap.h"

#include "my_web_server_virtual_channel.h"


#include "custom_classes.h"


#include "html.h"
#include "custom_actions.h"
#include "custom_void.h"
#include "storage_init.h"




#include "ControllerID.h"


#include "i2c_scanner.h"


void setup() {

  Serial.begin(115200);

  Wire.begin(MY_SDA, MY_SCL);  Wire.setClock(400000);

#if defined MY_SPI
  SPI.begin(MY_SCK, MY_MISO, MY_MOSI);
#endif //MY_SPI


  i2c_scanner();



  snprintf(buildDateTime, sizeof(buildDateTime), "Build: %s %s", __DATE__, __TIME__);
  SUPLA_LOG_DEBUG("%s", buildDateTime);

  char BOARD_VERSION[64];
  snprintf(BOARD_VERSION, sizeof(BOARD_VERSION), "# Załadowano board:\t# %s", BOARD);
  SUPLA_LOG_DEBUG(BOARD_VERSION);

  SUPLA_LOG_INFO("# MAC Address:\t\t# %s", Network.macAddress().c_str());

  String MYmacStr = Network.macAddress();
  ControllerID = getControllerID(MYmacStr);

#if defined DEVNAME_ID
  char MYdevName[50];
  snprintf(MYdevName, sizeof(MYdevName), "STEROWNIK_ID_%s", ControllerID);
  SUPLA_LOG_INFO("MYdevName\t");  SUPLA_LOG_INFO(MYdevName);
#endif //DEVNAME_ID







#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)
  pinMode(LED_TFT_DIMMER_PIN, OUTPUT);  digitalWrite(LED_TFT_DIMMER_PIN, HIGH);
#endif //TFTDISPLAY



  SUPLA_LOG_DEBUG("\n\n");


#if defined(MY_DS3231)
  suplaClock = new Supla::DS3231RTC;
#else
  suplaClock =  new Supla::Clock;
#endif //CLOCK



  wifi = new Supla::ESPWifi;

#if defined(ETHERNET_W5500)
  /*
    Supla::ESPETHSPI Eth( type, phy_addr, cs_gpio, irq_gpio, rst_gpio, spi_host_device_t, sck_gpio, miso_gpio, mosi_gpio);
                           \/                                                 \/
                      --  type  --                                     ---  spi_host  ---
                     ETH_PHY_W5500                                  SPI2_HOST // with ESP32
                     ETH_PHY_DM9051                             SPI3_HOST // with ESP32-S2 and newer
                     ETH_PHY_KSZ8851
  */
  //Supla::ESPETHSPI Eth( type         , phy_addr, cs_gpio, irq_gpio, rst_gpio, spi_host_device_t, sck_gpio, miso_gpio, mosi_gpio);

#if defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)
  eth = new Supla::ESPETHSPI( ETH_PHY_W5500, 1, 16, 12, -1, SPI3_HOST, 15, 14, 13);  // example T-ETH-Lite-ESP32S3
#else
  eth = new Supla::ESPETHSPI( ETH_PHY_W5500, 1       , 9      , 13      , 14      , SPI3_HOST        , 10      , 11       , 12       );  // example T-ETH-Lite-ESP32S3
#endif

#endif //ETHERNET_W5500

#if defined(MY_MCP23017)
  for (int i = 0; i < EXPNUMBER; i++) {
    exp_MCP23017[i] = new Supla::Io::MCP23017(0x20 + i);
  }
#endif

#if defined(MY_TCA9554)
  exp_TCA9554AF = new Supla::Io::TCA9554AF(0x20);
#endif


#if defined MY_ADS1115
  extads_ = new Supla::Io::ExtADS1115(0x48);
#endif //MY_ADS1115

#if defined(MY_ADS1115) || defined(MY_DS3231)
  battery = new Supla::ShowBatteryLevel(extads_, 0);
#endif //MY_ADS1115


  myWebServerVirtualChannel = new MyWebServerVirtualChannel();
  myWebServerVirtualChannel->webSrv();


  cfgButton = new Supla::Control::Button( CFG_BTN_GPIO, true, true);
  cfgButton->setButtonNumber(77);
  if (cfgButton) {
    cfgButton->configureAsConfigButton(&SuplaDevice);
    cfgButton->addAction(ESP_RESTART, myCustomAction, Supla::ON_CLICK_5);
    cfgButton->addAction(ESP_RESET,   myCustomAction, Supla::ON_CLICK_7);

//    cfgButton->addAction(TFT0,   myCustomAction, Supla::ON_CLICK_2);
//    cfgButton->addAction(TFT1,   myCustomAction, Supla::ON_CLICK_3);

  
  
  }
#if defined(TEST_MULTI_MY_DS18B20)
  scanOneWire(DS18B20_GPIO1);
#endif

  storage_init();
  html();

#if defined(TEST_MULTI_MY_DS18B20)
  initDsChannels();
#endif

#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)
  dimmer = new Supla::Control::DimmerLeds(LED_TFT_DIMMER_PIN); // DIMMER 1
  dimmer->getChannel()->setChannelNumber(ChNr_DIMMERTFT);
  dimmer->setInitialCaption("Display Dimmer");
  dimmer->turnOn();
  if (cfgButton) {
    cfgButton->addAction(Supla::TOGGLE, dimmer, Supla::ON_CLICK_1);
  }
#endif //TFTDISPLAY



#if defined(MY_INA226)
  ina226 = new Supla::Sensor::ExtINA226(INA226_ADRESS, INA226_AMPERS, INA226_RESISTORS);  // adres, maxAmp, shuntOhm
  ina226->setInitialCaption("power INA226");
  ina226->getChannel()->setChannelNumber(ChNr_INA226);
#endif //MY_INA226





#if defined MY_LM75_INPUT_BOARD
  tempLM75_INPUT_BOARD = new Supla::Sensor::ExtLM75(MY_LM75_ADRESS, &Wire);
  tempLM75_INPUT_BOARD->setInitialCaption("temp controller LM75");
  // tempLM75_INPUT->getChannel()->setChannelNumber(2);
  tempLM75_INPUT_BOARD->getChannel()->setChannelNumber(ChNr_LM75 );
#endif

#if defined MY_LM75_RELAY_BOARD
  tempLM75_RELAY_BOARD = new Supla::Sensor::ExtLM75(MY_LM75_ADRESS, &Wire);
  tempLM75_RELAY_BOARD->setInitialCaption("temp controller LM75");
  // tempLM75_RELAY_BOARD->getChannel()->setChannelNumber(2);
  tempLM75_RELAY_BOARD->getChannel()->setChannelNumber(ChNr_LM75);
#endif


  // Czujniki temperatury OneWire
#if defined(MY_DS18B20_1)
  //  if ( isDs1Active && ds1Qty > 0 ) {
  if ( isDs1Active ) {
    ds1[0] = new Supla::Sensor::DS18B20(DS18B20_GPIO1);
    ds1[0]->setInitialCaption("temp DS18B20-1");
    ds1[0]->getChannel()->setChannelNumber(ChNr_DS18B20_1);
  }
#endif

#if defined(MY_DS18B20_2)
  //  if ( isDs2Active && ds2Qty > 0 ) {
  if ( isDs2Active ) {
    ds2[0] = new Supla::Sensor::DS18B20(DS18B20_GPIO2);
    ds2[0]->setInitialCaption("temp DS18B20-2");
    ds2[0]->getChannel()->setChannelNumber(ChNr_DS18B20_2);
  }
#endif





#if defined(MY_MULTI_DS18B20x)

  //  if ( isDs1Active && ds1Qty > 0 ) {
  if ( isDs1Active ) {

    ds_1 = new Supla::Sensor::MultiDsHandler(&SuplaDevice, DS18B20_GPIO1);
    ds_1->setChannelNumberOffset(ChNr_DS18B20_1);
    ds_1->setMaxDeviceCount(ds1Qty);
    ds_1->disableSensorsChannelState();



    //    ds1[0] = new Supla::Sensor::DS18B20(DS18B20_GPIO1);
    //    ds1[0]->setInitialCaption("temp DS18B20-1");
    //    ds1[0]->getChannel()->setChannelNumber(ChNr_DS18B20_1);
    //  ds1[0]->getChannel()->setChannelNumber(3);
  }
  //  if ( isDs2Active && ds2Qty > 0 ) {
  if ( isDs2Active ) {
    ds_2 = new Supla::Sensor::MultiDsHandler(&SuplaDevice, DS18B20_GPIO2);
    ds_2->setChannelNumberOffset(ChNr_DS18B20_2);
    ds_2->setMaxDeviceCount(ds2Qty);
    ds_2->disableSensorsChannelState();

    // ds2[0] = new Supla::Sensor::DS18B20(DS18B20_GPIO2);
    // ds2[0]->setInitialCaption("temp DS18B20-2");
    // ds2[0]->getChannel()->setChannelNumber(ChNr_DS18B20_2);
    // ds2[0]->getChannel()->setChannelNumber(4);
  }

#endif

  if ( isSettingsActive ) {
    int sensorsQty_;

    if ( isBinaryActive && sensorsQty > 0) {
      sensorsQty_ = sensorsQty;
    } else {
      sensorsQty_ = 0;
    }

    for (int i = 0; i < INPUT_MAX_QTY - sensorsQty_ ; i++) {
      setButton( i );
    }

    for (int i = 0; i < shuttersQty; i++) {
      setShutter( i );
    }

    for (int i = shuttersQty * 2; i < RELAY_MAX_CHANNELS_QTY; i++) {
      setRelay( i );
    }



#if defined(SENSORS)
    for (int i = INPUT_MAX_QTY - sensorsQty_; i < INPUT_MAX_QTY; i++) {
      setSensor( i );
    }
#endif //SENSORS


  setButtonAction();

  }

#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)
  // Inicjalizacja wyświetlacza
  tftdisplay = new TFTDisplay(TFT_CS, TFT_DC, TFT_RST);  // Inicjalizacja wskaźnika
#endif //TFTDISPLAY







#if defined DEVNAME_ID
  SuplaDevice.setName(MYdevName);  // OK
#else
  SuplaDevice.setName(devName);
#endif
  SuplaDevice.setSwVersion(SOFT_VERSION);

  //    SuplaDevice.setName("SUPLA-RELAY32-V5");
  SuplaDevice.setInitialMode(Supla::InitialMode::StartInCfgMode);

  SuplaDevice.begin();



}

void loop() {
  SuplaDevice.iterate();
}
