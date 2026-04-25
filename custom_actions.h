#pragma once


#include "includes.h"
#include "my_parameter_manager_memory.h"


enum default_actions {
  ESP_RESTART,   //0
  ESP_RESET,     //1
  OPEN_ALL,      //2
  CLOSE_ALL,     //3
  RELAY_ALL_OFF, //4
  RELAY_ALL_ON,  //5
//  TFT0,          //6 
//  TFT1,          //7

  X, Y, Z

};



enum class Command {
  NONE,
  CDP,
  RANDOM,
  OPEN,  CLOSE,  STOP_SHUTTERS,
  RON,   ROFF,
  RONX,  ROFFX
};

Command currentCommand = Command::NONE;
unsigned long lastActionTime = 0;
int commandIndex = 0;
bool toggleState = true;



class addedActionsClass : public Supla::ActionHandler, public Supla::Element {
  public:
    addedActionsClass() {}

    // Pamiętaj: musi być "int", nie "uint8_t"
    void handleAction(int event, int action) override {

      SUPLA_LOG_DEBUG("# event: %d,   action: %d", event, action);

      switch (action) {
        case ESP_RESTART:
          SUPLA_LOG_DEBUG("# RESTART SOFTU");
          delay(999);
          SuplaDevice.scheduleSoftRestart(2500);
          break;

        case ESP_RESET:
          SUPLA_LOG_DEBUG("# RESET USTAWIEŃ TRYB KONFIGURACYJNY");
          delay(2222);
          SuplaDevice.handleAction(0, Supla::RESET_TO_FACTORY_SETTINGS);
          break;


//        case TFT0:   TFTwyswietlacz = 0;      break;
//        case TFT1:   TFTwyswietlacz = 1;       break;


        case X:
          // logika dla X
          break;

        case Y:
          // logika dla Y
          break;

        case Z:
          // logika dla Z
          break;


        case CLOSE_ALL:
          for (byte i = 0; i < shuttersQty; i++) {
            // Podajesz: nazwę, indeks i wartość. Biblioteka robi resztę.
            ParameterManagerMemory::save("rs_state", i, rs_[i]->getCurrentPosition());
            rs_[i]->close();
          }
          break;

        case OPEN_ALL:
          for (byte i = 0; i < shuttersQty; i++) {
            // Podajesz: nazwę, indeks i wartość domyślną (np. 100 jeśli nie ma nic w pamięci)
            int pos = ParameterManagerMemory::load("rs_state", i, 100);
            rs_[i]->setTargetPosition(pos);
          }
          break;






        case RELAY_ALL_OFF:

          currentCommand = Command::ROFF;
          commandIndex = shuttersQty * 2;
          lastActionTime = millis();

          break;


        case RELAY_ALL_ON:

          currentCommand = Command::RON;
          commandIndex = shuttersQty * 2;
          lastActionTime = millis();

          break;


        default:
          // Opcjonalnie: obsługa nieznanych akcji
          break;
      }
    }

    void iterateAlways() override {


      unsigned long now = millis();

      switch (currentCommand) {
        case Command::CDP:
          if (commandIndex < RELAY_MAX_CHANNELS_QTY && now - lastActionTime >= 2222) {
            if (toggleState) {
              relay_[commandIndex]->turnOn();
            } else {
              relay_[commandIndex]->turnOff();
              commandIndex++;
            }
            // SuplaDevice.iterate();
            toggleState = !toggleState;
            lastActionTime = now;
          } else if (commandIndex >= RELAY_MAX_CHANNELS_QTY) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::RANDOM:
          if (commandIndex < shuttersQty && now - lastActionTime >= 555) {
            rs_[commandIndex]->setTargetPosition(random(10, 90));
            // SuplaDevice.iterate();
            commandIndex++;
            lastActionTime = now;
          } else if (commandIndex >= shuttersQty) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::OPEN:
          if (commandIndex < shuttersQty && now - lastActionTime >= 555) {
            rs_[commandIndex]->open();
            // SuplaDevice.iterate();
            commandIndex++;
            lastActionTime = now;
          } else if (commandIndex >= shuttersQty) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::CLOSE:
          if (commandIndex < shuttersQty && now - lastActionTime >= 555) {
            rs_[commandIndex]->close();
            // SuplaDevice.iterate();
            commandIndex++;
            lastActionTime = now;
          } else if (commandIndex >= shuttersQty) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::STOP_SHUTTERS:
          if (commandIndex < shuttersQty && now - lastActionTime >= 555) {
            rs_[commandIndex]->stop();
            // SuplaDevice.iterate();
            commandIndex++;
            lastActionTime = now;
          } else if (commandIndex >= shuttersQty) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::RON:
          if (commandIndex < RELAY_MAX_CHANNELS_QTY && now - lastActionTime > 999) {
            relay_[commandIndex]->turnOn();
            // SuplaDevice.iterate();
            commandIndex++;
            lastActionTime = now;
          } else if (commandIndex >= RELAY_MAX_CHANNELS_QTY) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::ROFF:
          if (commandIndex < RELAY_MAX_CHANNELS_QTY && now - lastActionTime > 999) {
            relay_[commandIndex]->turnOff();
            // SuplaDevice.iterate();
            commandIndex++;
            lastActionTime = now;
          } else if (commandIndex >= RELAY_MAX_CHANNELS_QTY) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::RONX:
          if (commandIndex < RELAY_MAX_CHANNELS_QTY && now - lastActionTime >= 555) {
            relay_[commandIndex]->turnOn();
            // SuplaDevice.iterate();
            commandIndex += 2;
            lastActionTime = now;
          } else if (commandIndex >= RELAY_MAX_CHANNELS_QTY) {
            currentCommand = Command::NONE;
          }
          break;

        case Command::ROFFX:
          if (commandIndex < RELAY_MAX_CHANNELS_QTY && now - lastActionTime >= 555) {
            relay_[commandIndex]->turnOff();
            // SuplaDevice.iterate();
            commandIndex += 2;
            lastActionTime = now;
          } else if (commandIndex >= RELAY_MAX_CHANNELS_QTY) {
            currentCommand = Command::NONE;
          }
          break;

        default:
          break;
      };//switch end


    }


};

addedActionsClass *myCustomAction = new addedActionsClass;
