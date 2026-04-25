#pragma once

#if defined(TFTDISPLAY_ILI9341) || defined(TFTDISPLAY_ST7796S) || defined(TFTDISPLAY_ILI9488)

//ILI9341 2,4"

// Color definitions
#define COLOR_SUPLA        0x7C6B
#define COLOR_SUPLA2       0x0C8A
#define COLOR_BLACK        0x0000   ///<   0,   0,   0
#define COLOR_NAVY         0x000F   ///<   0,   0, 123
#define COLOR_DARKGREEN    0x03E0   ///<   0, 125,   0
#define COLOR_DARKCYAN     0x03EF   ///<   0, 125, 123
#define COLOR_MAROON       0x7800   ///< 123,   0,   0
#define COLOR_PURPLE       0x780F   ///< 123,   0, 123
#define COLOR_OLIVE        0x7BE0   ///< 123, 125,   0
#define COLOR_LIGHTGREY    0xC618   ///< 198, 195, 198
#define COLOR_DARKGREY     0x7BEF   ///< 123, 125, 123
#define COLOR_BLUE         0x001F   ///<   0,   0, 255
#define COLOR_GREEN        0x07E0   ///<   0, 255,   0
#define COLOR_CYAN         0x07FF   ///<   0, 255, 255
#define COLOR_RED          0xF800   ///< 255,   0,   0
#define COLOR_MAGENTA      0xF81F   ///< 255,   0, 255
#define COLOR_YELLOW       0xFFE0   ///< 255, 255,   0
#define COLOR_WHITE        0xFFFF   ///< 255, 255, 255
#define COLOR_ORANGE       0xFD20   ///< 255, 165,   0
#define COLOR_GREENYELLOW  0xAFE5   ///< 173, 255,  41
#define COLOR_PINK         0xFC18   ///< 255, 130, 198


#define COLOR_YELLOW_BLACK   tft.setTextColor(COLOR_YELLOW, COLOR_BLACK)
#define COLOR_CYAN_BLACK     tft.setTextColor(COLOR_CYAN,   COLOR_BLACK)
#define COLOR_RED_BLACK      tft.setTextColor(COLOR_RED,    COLOR_BLACK)
#define COLOR_WHITE_BLACK    tft.setTextColor(COLOR_WHITE,  COLOR_BLACK)
#define COLOR_SUPLA_BLACK    tft.setTextColor(COLOR_SUPLA, COLOR_BLACK)
#define COLOR_SUPLA2_BLACK   tft.setTextColor(COLOR_SUPLA2, COLOR_BLACK)

#include <WiFi.h>
#include <ETH.h>

#include <SuplaDevice.h>


#if defined MY_DS3231
#include <supla/clock/DS3231RTC.h>
#else
#include <supla/clock/clock.h>
#endif





#include <supla/control/roller_shutter.h>
#include <supla/control/relay.h>
#include <supla/control/button.h>
#include <supla/sensor/binary.h>

#include <supla/uptime.h>
#include <supla/version.h>

//#include "custom_classes.h"


#include "SPI.h"
#include <Adafruit_GFX.h>

#if defined(TFTDISPLAY_ILI9341)
#include <Adafruit_ILI9341.h>
#elif defined(TFTDISPLAY_ST7796S)
#include "Adafruit_ST7796S_kbv.h"
#elif defined(TFTDISPLAY_ILI9488)
//#include <ILI9488.h>
#include <ILI9486_SPI.h>
#else
#endif



#if defined TESTY
#include "wiatr.h"
#endif




// 🕒 Zegar
#if defined MY_DS3231
extern Supla::DS3231RTC *suplaClock;
#else
extern Supla::Clock *suplaClock;
#endif

//extern Supla::Control::Button        *cfgButton;
//extern Supla::Control::Button        *btn_IN[];
//
extern Supla::Control::RollerShutter *rs_[];
extern Supla::Control::Relay         *relay_[];
//extern Supla::Sensor::Binary         *sensor_IN[];

#include "custom_classes.h"




#if defined(MY_ADS1115) || defined(MY_DS3231)
extern Supla::ShowBatteryLevel       *battery;
#endif



#if defined MY_INA226
#include "EXT_INA226.h"
extern Supla::Sensor::ExtINA226  *ina226;
#endif

extern int isSettingsActive;
extern int shuttersQty;
extern char RSnameDynamic[][64];
extern char RelayNameDynamic[][64];
extern char RSnameStatic[][64] ;
extern char RelayNameStatic[][64] ;

//extern size_t PAMIEC;
//extern float  zapamietanaenergia;
//extern float  odczytanaenergia;
//
extern int TFTwyswietlacz;

extern String ControllerID;

//extern double RANDOMWIATR;
//extern int    KIERUNEK;
//extern int    RANDOMIK;
//extern int    WERSJA;
//
//extern bool SensorStatus[];
//extern bool ButtonStatus[];

//#if defined TESTY
//extern Supla::Sensor::MyWindSensor    *wind;
//extern Supla::Sensor::MyWindDirSensor *windDir;
//#endif//TESTY
//
//
//extern float TEMPARATURA;



class TFTDisplay : public Supla::Element {
  public:
    TFTDisplay(int cs, int dc, int rst);
    void onInit() override {
      tftbegin();  // Inicjalizacja wyświetlacza
    }

    void iterateAlways() override {
      tftloop();
    }


  private:
    void tftbegin();
    void tftloop();

    void drawSuplaStatus();

    void tftfillScreen();

    void drawIPStatus();

    void drawDateTime();
    void drawClockTime();

    void drawINA226();
    void drawConfig();

    //    void drawStatus();

#if defined MY_COVER
    void drawShutterNames();
    void drawShutterStatus();

#endif //MY_COVER
#if defined MY_RELAY
    void drawRelayNames();
    void drawRelayStatus(bool RelayStatus);
#endif //MY_RELAY
    const char* getStatusName(int status);

    //
    //    //    void drawButtonStatus();
    //#if defined SENSORS
    //    void drawSensorStatus(bool sensorStatus);
    //#endif //SENSORS
    //    const char* getWindDirectionSimple(int deg);
    //
        void drugiwyswietlacz();

  protected:
    int cs, dc, rst;



#if defined(TFTDISPLAY_ILI9341)
    ::Adafruit_ILI9341 tft;
#elif defined(TFTDISPLAY_ST7796S)
    ::Adafruit_ST7796S_kbv tft;
#elif defined(TFTDISPLAY_ILI9488)
    //    ::ILI9488 tft;
    ::ILI9486_SPI tft;
    //    ::ILI9486_SPI tft(/*CS=10*/ TFT_CS, /*DC=*/ TFT_DC, /*RST=*/ TFT_RST);
#endif

    unsigned long previousMillis_clock  = 0;
    unsigned long previousMillis_status = 0;
    unsigned long previousMillis_blinds = 0;
    unsigned long previousMillis_test = 600;

    uint32_t kolumna1 =  10;
    uint32_t kolumna2 =  40;
    uint32_t kolumna3 = 160;
    uint32_t kolumna4 = 235;

    uint32_t kolumnaA =  10;
    uint32_t kolumnaB =  40;
    uint32_t kolumnaC = 110;

    uint32_t kolumnaD = kolumnaA + 150;
    uint32_t kolumnaE = kolumnaB + 150;
    uint32_t kolumnaF = kolumnaC + 150;

    uint32_t kolumnaX = 280;


    uint32_t wierszA  =   5 + 0;
    uint32_t wierszB  =  15 + 1;
    uint32_t wierszC  =  25 + 2;
    uint32_t wierszD  =  35 + 3;
    uint32_t wierszE  =  45 + 4;
    uint32_t wierszRS_[32];
    uint32_t wierszR_[32];
    uint32_t wiersz_[32];
    uint32_t wierszS_[32];

    uint32_t last_getCurrentPosition[RS_MAX_CHANNELS_QTY];
    uint32_t last_getCurrentDirection[RS_MAX_CHANNELS_QTY];
    uint32_t last_getTargetPosition[RS_MAX_CHANNELS_QTY];



};


#endif //TFTDISPLAY
