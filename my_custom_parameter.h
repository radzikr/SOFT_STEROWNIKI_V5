#pragma once

#include <supla/network/html_element.h>
#include <supla/network/web_sender.h>
#include <supla/storage/config.h>
#include <supla/storage/storage.h>
#include <supla/tools.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

namespace Supla {
namespace Html {

class MyCustomParameter : public HtmlElement {
  public:
    // Konstruktor z implementacją inline
    MyCustomParameter(const char* paramTag,
                      const char* paramLabel,
                      int32_t minValue = 0,
                      int32_t maxValue = 255,
                      int32_t defaultValue = 0)
      : HtmlElement(HTML_SECTION_FORM),
        minVal(minValue),
        maxVal(maxValue),
        parameterValue(defaultValue) {

      if (paramTag) {
        tag = new char[strlen(paramTag) + 1];
        strcpy(tag, paramTag);
      }

      if (paramLabel) {
        label = new char[strlen(paramLabel) + 1];
        strcpy(label, paramLabel);
      }
    }

    virtual ~MyCustomParameter() {
      delete[] tag;
      delete[] label;
    }

    void send(Supla::WebSender* sender) override {
      auto cfg = Supla::Storage::ConfigInstance();
      if (cfg && tag) {
        // Pobierz aktualną wartość z pamięci urządzenia przed wyświetleniem
        cfg->getInt32(tag, &parameterValue);

        sender->send("<div class=\"form-field\">");
        sender->sendLabelFor(tag, label);

        char buffer[128];
        snprintf(buffer, sizeof(buffer),
                 "<input type=\"number\" step=\"1\" min=\"%d\" max=\"%d\" ",
                 (int)minVal, (int)maxVal);
        sender->send(buffer);

        sender->sendNameAndId(tag);

        snprintf(buffer, sizeof(buffer), " value=\"%d\">", (int)parameterValue);
        sender->send(buffer);

        sender->send("</div>");
      }
    }

    bool handleResponse(const char* key, const char* value) override {
      if (tag != nullptr && strcmp(key, tag) == 0) {
        int32_t param = stringToInt(value);

        // Walidacja zakresu
        if (param < minVal) param = minVal;
        if (param > maxVal) param = maxVal;

        setParameterValue(param);
        return true;
      }
      return false;
    }

    int32_t getParameterValue() {
      auto cfg = Supla::Storage::ConfigInstance();
      if (cfg && tag) {
        cfg->getInt32(tag, &parameterValue);
      }
      return parameterValue;
    }

    void setParameterValue(int32_t newValue) {
      parameterValue = newValue;
      auto cfg = Supla::Storage::ConfigInstance();
      if (cfg && tag) {
        cfg->setInt32(tag, parameterValue);
        cfg->saveWithDelay(1000); // Zapis po 1 sekundzie
      }
    }

  protected:
    int32_t minVal;
    int32_t maxVal;
    int32_t parameterValue;
    char* tag = nullptr;
    char* label = nullptr;
};

}  // namespace Html
}  // namespace Supla
