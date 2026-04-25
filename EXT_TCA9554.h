#pragma once

#if defined(BOARD_WAVESHARE_ESP32_S3_ETH_8DI_8RO)

//#include <Adafruit_MCP23X17.h>
#include <Adafruit_XCA9554.h>

#include <supla/io.h>
//#include <supla/mutex.h>
#include <supla/element.h>
#include <supla/log_wrapper.h>

//extern int BUZZER_PIN;
int BUZZER_PIN = 46;
//extern #define RGB_BUILTIN
//extern int RGB_BUILTIN;

namespace Supla {
namespace Io {

class TCA9554AF : public Supla::Io::Base, Supla::Element {
  public:
    TCA9554AF(int address = 0x20, bool pullUp = false)
      : address(address), Supla::Io::Base(false) {
      if (!expander.begin(address)) {
        SUPLA_LOG_DEBUG("Unable to find TCA9554AF");
      } else {
        SUPLA_LOG_DEBUG("TCA9554AF is connected at address: 0x%x", address);
        isConnected = true;
      }
    }

    void customPinMode(int channelNumber, int pin, int mode) override {
      if (isConnected) {
        expander.pinMode(pin, mode);
      }
    }

    void customDigitalWrite(int channelNumber, int pin, int val) override {
      if (isConnected) {
        expander.digitalWrite(pin, val);
        if (val) {
          tone(BUZZER_PIN, 1000 + (pin * 200), 222); // 2 kHz przez 300 ms
        } else {
          //          tone(BUZZER_PIN, 1000 + (pin * 200), 111); // 2 kHz przez 300 ms
        }

      }
    }

    int customDigitalRead(int channelNumber, int pin) override {
      return isConnected ? expander.digitalRead(pin) : 0;
      // return  mcp.digitalRead(pin);
    }

    unsigned int customPulseIn(int channelNumber, int pin, int value, uint64_t timeoutMicro) override {
      return 0;
    }

    void customAnalogWrite(int channelNumber, int pin, int val) override {}

    int customAnalogRead(int channelNumber, int pin) override {
      return 0;
    }

  protected:
    int address;
    ::Adafruit_XCA9554 expander;
    bool isConnected = false;
};

};  // namespace Io
};  // namespace Supla

#endif
