#pragma once






template <typename T>
bool loadParam(const char* key, T* value, const char* logName = nullptr) {

  auto cfg = Supla::Storage::ConfigInstance();
  const char* name = logName ? logName : key;
  bool success = false;

  if constexpr (std::is_same_v<T, int32_t>) {
    success = cfg->getInt32(key, value);
  } else if constexpr (std::is_same_v<T, uint8_t> || std::is_same_v<T, int8_t>) {
    success = cfg->getUInt8(key, (uint8_t*)value);
  }

  if (success) {
    SUPLA_LOG_DEBUG("# Param[%s]: %d", name, *value);
  } else {
    SUPLA_LOG_DEBUG("# Param[%s] is not set", name);
  }
  return success;
}


bool loadParamString(const char* key, char* buffer, size_t size) {
  auto cfg = Supla::Storage::ConfigInstance();
  if (cfg->getString(key, buffer, size)) {
    SUPLA_LOG_DEBUG("# Param[%s]: %s", key, buffer);
    return true;
  }
  SUPLA_LOG_DEBUG("# Param[%s] is not set", key);
  return false;
}



void storage_init() {

  Supla::Storage::Init();

  loadParamString(DEV_NAME, devName, 30);

  /*
    bool isWIFIActive;
    bool isETHActive;


    loadParam("wifi_en",        &isWIFIActive);
    loadParam("eth_en",         &isETHActive);

    SUPLA_LOG_DEBUG("PARAMETRY SIECI   isWIFIActive: %s, isETHActive: %s", isWIFIActive, isETHActive);
  */

  loadParam("tag_rs",          &isSettingsActive);
  loadParam("tag_sens_ds1",    &isDs1Active);
  loadParam("tag_sens_ds2",    &isDs2Active);
  loadParam("tag_sens_binary", &isBinaryActive);

  SUPLA_LOG_DEBUG("");

  loadParam("ROLLERSHUTTER_BOX", &shuttersQty);


#if defined(MY_DS18B20_1)
  loadParam("DS1_BOX",           &ds1Qty);
#endif
#if defined(MY_DS18B20_2)
  loadParam("DS2_BOX",           &ds2Qty);
#endif

#if defined(SENSORS)
  loadParam("SENSORS_BOX",       &sensorsQty);
#endif



  SUPLA_LOG_DEBUG("");
  SUPLA_LOG_DEBUG("");



  for (int i = 0; i < RS_MAX_CHANNELS_QTY; i++) {
    char rsName_buf[32], upParamValue_buf[16], downParamValue_buf[16];
    snprintf(rsName_buf,         sizeof(rsName_buf),         "%02d_rsName",      i);
    snprintf(upParamValue_buf,   sizeof(upParamValue_buf),   "%02d_comfortUp",   i);
    snprintf(downParamValue_buf, sizeof(downParamValue_buf), "%02d_comfortDown", i);

    loadParamString(rsName_buf,   RSnameDynamic[i], 64);
    loadParam(upParamValue_buf,   &comfortUpValue[i]);
    loadParam(downParamValue_buf, &comfortDownValue[i]);

    SUPLA_LOG_DEBUG("");

  }


  for (int i = 0; i < RELAY_MAX_CHANNELS_QTY; i++) {
    char relayName_buf[32], relayStateBuf[32];
    snprintf(relayName_buf, sizeof(relayName_buf), "%02d_relayName",  i);
    snprintf(relayStateBuf, sizeof(relayStateBuf), "%02d_relayState", i);

    loadParamString(relayName_buf, RelayNameDynamic[i], 64);
    loadParam(relayStateBuf, &relayStateValue_[i]);

    char buttonTypeBuf[32];
//    snprintf(buttonTypeBuf, sizeof(buttonTypeBuf), "%02d_buttonType", i + ChNr_BUTTON_RELAY);
    snprintf(buttonTypeBuf, sizeof(buttonTypeBuf), "%02d_buttonType");

    if (loadParam(buttonTypeBuf, &btnTypeParameters_[i])) {
      // SUPLA_LOG_DEBUG("Loaded %s: %d", buttonTypeBuf, btnTypeParameters_[i]);
    } else {
      btnTypeParameters_[i] = BTN_MONOSTABLE;
      // SUPLA_LOG_DEBUG("Failed to load %s, using default 0", buttonTypeBuf);
    }
    SUPLA_LOG_DEBUG("");


  }

  SUPLA_LOG_DEBUG("");

  generateStaticNamesRS();
  generateStaticNamesRelay();
}
