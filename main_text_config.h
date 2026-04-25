#pragma once


#include <SuplaDevice.h>
#include <supla/channel.h>
#include <supla/network/html/device_info.h>
#include <supla/network/network.h>
#include <supla/network/web_sender.h>
#include <supla/tools.h>
#include <supla/log_wrapper.h>
#include <string.h>
#include <supla/device/register_device.h>

extern  String ControllerID;

#if defined MY_DS3231
extern Supla::ShowBatteryLevel *battery;
#endif

namespace Supla {
namespace Html {


class CustomDeviceInfo : public Supla::Html::DeviceInfo {
  public:
    CustomDeviceInfo() : DeviceInfo(&SuplaDevice) {}  // <-- tu przekazujemy SuplaDevice

    void send(Supla::WebSender *sender) override {

      char buffer[256];
      snprintf(buffer, sizeof(buffer),
               "<br>Controller by <b>KEDAR</b><br>"
               "Board: <b>%s</b><br>"
               "ControllerID: <b>%s</b><br>",
               BOARD,
               ControllerID.c_str());
      sender->send(buffer);

#if defined MY_DS3231
      char bufVP[128];
      snprintf(bufVP, sizeof(bufVP), "Battery: %.2f V (%d%%)", battery->getVoltage(), battery->getPercent());
      sender->send(bufVP);
#endif

    }
};



}; // namespace Html
}; // namespace Supla
