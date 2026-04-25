
#pragma once

#include "board_definitions.h"
//#include "my_web_server_virtual_channel.h"
#include <SuplaDevice.h>
#include <supla/io.h>
#include <supla/control/virtual_relay.h>

#if defined(MY_ADS1115) || defined(MY_DS3231)
extern Supla::Control::VirtualRelay *webSrvVRelay;


namespace Supla {

// ---------- ShowBatteryLevel ----------
class ShowBatteryLevel : public Supla::Element {
  public:
    ShowBatteryLevel(Supla::Io::Base* io, int pin)
      : pin(pin), _rawValue(0), io(io) {}

    void onInit() override {
      getBatteryLevel();
    }

    void iterateAlways() override {
      if (millis() > lastReadTime) {
        lastReadTime = millis() + 10000;
        getBatteryLevel();
      }
    }

    double getVoltage() {
      return bat_voltage;
    }
    int getPercent()    {
      return bat_percent;
    }

  protected:
    double getRawValue() {
      if (io) {
        _rawValue = io->customAnalogRead(0, pin);
      } else {
        _rawValue = ::analogRead(pin);
      }
      static double R1 = 330000;
      static double R2 = 330000;
      double dzielnik = R1 / (R1 + R2);
      return _rawValue / dzielnik;
    }

    void getBatteryLevel() {
      double raw = getRawValue();
      double batLevel = (raw * 6.144) / 32767;
      int batPercent  = mapDoubleToInt(batLevel, 2.8, 3.05, 0, 100);
      batPercent      = constrain(batPercent, 0, 100);

      if (webSrvVRelay) {
        webSrvVRelay->getChannel()->setBatteryLevel(batPercent);
      }

      bat_voltage = batLevel;
      bat_percent = batPercent;
    }

    int mapDoubleToInt(double val, double in_min, double in_max, int out_min, int out_max) {
      return static_cast<int>((val - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
    }

    double bat_voltage = 0.0;
    int bat_percent    = 0;

  private:
    int pin;
    uint32_t _rawValue    = 0;
    uint32_t lastReadTime = 0;
    Supla::Io::Base* io   = nullptr;
};

} // namespace Supla




//
//
//class ParameterManagerMemory {
//public:
//    // Uniwersalny ZAPIS
//    template <typename T>
//    static void save(const char* prefix, int index, T value) {
//        char key[20];
//        snprintf(key, sizeof(key), "%s_%d", prefix, index);
//        
//        // Supla wymaga konkretnych typów, więc musimy je rozróżnić
//        if (std::is_same<T, int32_t>::value || std::is_same<T, int>::value) {
//            Supla::Storage::ConfigInstance()->setInt32(key, (int32_t)value);
//        }
//        // Tutaj możesz dodać obsługę innych typów (float, bool itp.)
//        
//        SUPLA_LOG_DEBUG("# Saved %s: %d", key, (int32_t)value);
//    }
//
//    // Uniwersalny ODCZYT
//    template <typename T>
//    static T load(const char* prefix, int index, T defaultValue) {
//        char key[20];
//        snprintf(key, sizeof(key), "%s_%d", prefix, index);
//        
//        T value = defaultValue;
//        if (std::is_same<T, int32_t>::value || std::is_same<T, int>::value) {
//            Supla::Storage::ConfigInstance()->getInt32(key, (int32_t*)&value);
//        }
//        
//        SUPLA_LOG_DEBUG("# Loaded %s: %d", key, (int32_t)value);
//        return value;
//    }
//};
//




#endif
