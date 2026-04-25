#pragma once

#include <SuplaDevice.h>
#include <supla/network/network.h>
#include <supla/log_wrapper.h>
#include <supla/element.h>
#include <supla/control/virtual_relay.h>
#include <supla/version.h>

#include <supla/network/esp_web_server.h>
#include <supla/control/button.h>

extern Supla::EspWebServer suplaServer;

#include <supla/network/html/button_refresh.h>
#include <supla/network/html/button_update.h>

Supla::Html::ButtonRefresh htmlButtonRefresh;
Supla::Html::ButtonUpdate  htmlButtonUpdate(&suplaServer);

Supla::Control::VirtualRelay *webSrvVRelay = nullptr;

enum WebServerAction {
  START_WEB_SERVER,
  STOP_WEB_SERVER
};



class MyWebServerVirtualChannel : public Supla::ActionHandler, public Supla::Element {
  public:
    void webSrv()  {
      webSrvVRelay = new Supla::Control::VirtualRelay(32);
      webSrvVRelay->getChannel()->setChannelNumber(0);
      webSrvVRelay->setInitialCaption("webSrv");
      webSrvVRelay->setDefaultStateOff();
      webSrvVRelay->getChannel()->setDefault(SUPLA_CHANNELFNC_POWERSWITCH);
      webSrvVRelay->addAction(START_WEB_SERVER, this, Supla::ON_TURN_ON);
      webSrvVRelay->addAction(STOP_WEB_SERVER,  this, Supla::ON_TURN_OFF);
      SUPLA_LOG_INFO("%s", suplaDeviceVersion);
    };

    void iterateAlways() override {
      if (!LOCAL_WEB_SERVER) {
        if (Supla::Network::IsReady()) {
          LOCAL_WEB_SERVER = true;
          webSrvVRelay->turnOn();
        }
      }
    };

    void handleAction(int event, int action) override {
      char buf[100]; // bufor na tekst
      sprintf(buf, "handleAction called: event=%d, action=%d", event, action);
      Serial.println(buf);

      switch (action) {
        case START_WEB_SERVER:
          SuplaDevice.handleAction(0, Supla::START_LOCAL_WEB_SERVER);
          break;
        case STOP_WEB_SERVER:
          SuplaDevice.handleAction(0, Supla::STOP_LOCAL_WEB_SERVER);
          break;
        default:
          Serial.printf("Nieobsługiwana akcja: %d\n", action);
          break;
      }
    }
  private:

  protected:
    bool LOCAL_WEB_SERVER = false;
    //    Supla::Control::VirtualRelay *webSrvVRelay = nullptr;
};

//MyWebServerVirtualRelay myWebServerVirtualRelay;
MyWebServerVirtualChannel *myWebServerVirtualChannel = nullptr;
