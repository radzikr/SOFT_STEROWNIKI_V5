#include "board_definitions.h"


#if defined(MY_INA226)

#include "EXT_INA226.h"

float  zapamietanaenergia;
float  odczytanaenergia;

namespace Supla {
namespace Sensor {

ExtINA226::ExtINA226(int address, float maxCurrent, float shuntResistor)
  : address(address),
    shuntResistor(shuntResistor),
    maxCurrent(maxCurrent),
    ina226(address)  // dodane inicjalizowanie ina226 z adresem
{
};

void ExtINA226::ina226begin() {
  if (!ina226.init()) {
    SUPLA_LOG_DEBUG("Failed to init INA226. Check your wiring.");
  }
  ina226.setResistorRange(shuntResistor, maxCurrent);
  ina226.setAverage(AVERAGE_16);
  ina226.setMeasureMode(CONTINUOUS);
  SUPLA_LOG_DEBUG("INA226 Current Sensor Example Sketch - Continuous");
  ina226.waitUntilConversionCompleted();
}

void ExtINA226::getValue() {
  unsigned long now = millis();
  shuntVoltage_mV = ina226.getShuntVoltage_mV();
  busVoltage_V    = ina226.getBusVoltage_V();
  current_mA      = ina226.getCurrent_mA();
  power_mW        = ina226.getBusPower();
  loadVoltage_V   = busVoltage_V + (shuntVoltage_mV / 1000);

  float currentA = current_mA / 1000.0f;

  // Spadek napięcia na diodzie SS34
  float voltageDrop = calcSS34VoltageDrop(currentA);

  // Poprawione napięcie przed diodą
  float correctedVoltage_V = loadVoltage_V + voltageDrop;

  // Ustawienie napięcia z korektą spadku napięcia na diodzie
  setVoltage(0, correctedVoltage_V * 100);
  setCurrent(0, current_mA);
  setPowerActive(0, power_mW * 100);

  if (lastMeasurementTime > 500) {
    float dt = (now - lastMeasurementTime) / 1000.0 / 3600.0;
    float energy_mWh = power_mW * dt;
    float energy_Wh = energy_mWh / 1000.0;
    float energy_kWh = energy_Wh / 1000.0;

    energy_send += energy_kWh;

    //    SUPLA_LOG_DEBUG("INA226: U = %.2fV (poprawione), I = %.2fmA, P = %.2fmW", correctedVoltage_V, current_mA, power_mW);
    //    SUPLA_LOG_DEBUG("INA226: P = %.6fmWh, P = %.6fWh, P = %.6fkWh, send = %.6fkWh", energy_mWh, energy_Wh, energy_kWh, energy_send);
  }

  setFwdActEnergy(0, energy_send * 100 * 1000);

  //  if (!ina226.overflow) {
  //    SUPLA_LOG_DEBUG("Values OK - no overflow");
  //  } else {
  //    SUPLA_LOG_DEBUG("Overflow! Choose higher current range");
  //  }

  lastMeasurementTime = now;
}

void ExtINA226::onSaveState() {
  uint64_t datas = (uint64_t)(energy_send * 100 * 1000);
  zapamietanaenergia = energy_send;
  Supla::Storage::WriteState((unsigned char *)&datas, sizeof(datas));
  SUPLA_LOG_DEBUG("# INA226 onSaveState counter %llu", datas);
}

void ExtINA226::onLoadState() {
  uint64_t data = 0;
  if (Supla::Storage::ReadState((unsigned char *)&data, sizeof(data))) {
    SUPLA_LOG_DEBUG("# INA226 onLoadState get counter to %llu", data);
    float temp_energy = (float)data;
    temp_energy = temp_energy / 100 / 1000;
    SUPLA_LOG_DEBUG("# INA226 onLoadState: E = %.6f", temp_energy);
    setINA226Energy(temp_energy, false);
    odczytanaenergia = temp_energy;
  }
}

void ExtINA226::setINA226Energy(float set_energy, bool save) {
  energy_send = set_energy;
  if (save) Supla::Storage::ScheduleSave(5000);
}

int ExtINA226::handleCalcfgFromServer(TSD_DeviceCalCfgRequest *request) {
  if (request) {
    if (request->Command == SUPLA_CALCFG_CMD_RESET_COUNTERS) {
      if (!request->SuperUserAuthorized) {
        return SUPLA_CALCFG_RESULT_UNAUTHORIZED;
      }
      setINA226Energy(0.0f, true);
      return SUPLA_CALCFG_RESULT_DONE;
    }
  }
  return SUPLA_CALCFG_RESULT_NOT_SUPPORTED;
}

// *** Funkcja obliczająca spadek napięcia na diodzie SS34 ***
float ExtINA226::calcSS34VoltageDrop(float currentA) {
  if (currentA <= 0) return 0.0f;

  const int points = 6;
  float currents[points] = { 0.0f,  0.1f,  0.5f,  1.0f,  2.0f,  3.0f };
  float vf[points]       = { 0.0f, 0.24f, 0.33f, 0.40f, 0.48f, 0.55f };

  if (currentA >= currents[points - 1]) {
    return vf[points - 1];
  }

  for (int i = 0; i < points - 1; i++) {
    if (currentA >= currents[i] && currentA < currents[i + 1]) {
      float currRange = currents[i + 1] - currents[i];
      float vfRange = vf[i + 1] - vf[i];
      float ratio = (currentA - currents[i]) / currRange;
      return vf[i] + ratio * vfRange;
    }
  }

  return 0.0f;
}



float ExtINA226::getVoltage() {
  // napięcie po korekcji (takie jak wysyłane do Supli)
  float currentA = current_mA / 1000.0f;
  float voltageDrop = calcSS34VoltageDrop(currentA);
  return loadVoltage_V + voltageDrop;
}

float ExtINA226::getCurrent() {
  return current_mA;   // mA
}

float ExtINA226::getPower() {
  return power_mW;     // mW
}

float ExtINA226::getEnergy() {
  return energy_send;  // kWh
}


};  // namespace Sensor
};  // namespace Supla


#endif //MY_INA226
