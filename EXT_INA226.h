#pragma once


#if defined(MY_INA226)

#include <SuplaDevice.h>
#include <Wire.h>
#include <INA226_WE.h>
#include <supla/log_wrapper.h>
#include <supla/sensor/one_phase_electricity_meter.h>
#include <supla/storage/storage.h>

//extern float zapamietanaenergia;
//extern float odczytanaenergia;


namespace Supla  {
namespace Sensor {

class ExtINA226 : public OnePhaseElectricityMeter {
  public:
    ExtINA226(int address, float maxCurrent = 2.0, float shuntResistor = 0.1);

    int handleCalcfgFromServer(TSD_DeviceCalCfgRequest *request) override;

    void onInit() override {
      ina226begin();
      readValuesFromDevice();
      updateChannelValues();
    }

    void onLoadState() override;

    void onSaveState() override;

    void setINA226Energy(float set_energy, bool save = true);

    void iterateAlways() {
      Supla::Sensor::ElectricityMeter::iterateAlways();
    }

    virtual void readValuesFromDevice() {
      getValue();
      //  channel->saveState();
    }



    float getVoltage();     // V
    float getCurrent();     // mA
    float getPower();       // mW
    float getEnergy();      // kWh



  private:
    void ina226begin();
    void calcSS34VoltageDrop();
    void getValue();
    // Funkcja zwracająca spadek napięcia na diodzie SS34 [V] dla zadanego prądu [A]
    float calcSS34VoltageDrop(float currentA);




  protected:
    int address;
    float maxCurrent;
    float shuntResistor;
    float shuntVoltage_mV;
    float busVoltage_V;
    float current_mA;
    float power_mW;
    float loadVoltage_V;
    float energy_send = 0.0f;
    unsigned long lastMeasurementTime = 0;

    ::INA226_WE ina226 = INA226_WE(address);

};

};  // namespace Sensor
};  // namespace Supla




#endif //INA226_45
