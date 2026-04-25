#pragma once

#include <supla/network/html_element.h>
#include <supla/storage/storage.h>
#include <supla/network/web_sender.h>
#include <string.h>

namespace Supla {
namespace Html {

class CustomCheckbox : public HtmlElement {
  public:
    /**
       @param label - Tekst wyświetlany przy checkboxie (np. "Włącz powiadomienia")
       @param htmlKey - Unikalny klucz w formularzu HTML (np. "btn_1")
       @param configTag - Tag używany do zapisu w pamięci urządzenia (Supla::Storage)
       @param section - Sekcja w GUI (domyślnie NETWORK, możesz zmienić na GENERAL)
    */

    CustomCheckbox(const char* label,
                   const char* htmlKey,
                   const char* configTag,
                   Supla::HtmlSection section = HTML_SECTION_FORM)
      : HtmlElement(section),
        label(label),
        htmlKey(htmlKey),
        configTag(configTag),
        checkboxFound(false) {
    }
    void send(Supla::WebSender* sender) override {
      auto cfg = Supla::Storage::ConfigInstance();
      if (cfg) {
        uint8_t isEnabled = 0;
        // Pobieramy stan z pamięci
        cfg->getUInt8(configTag, &isEnabled);

        sender->send("<div class=\"form-field right-checkbox\">");
        sender->sendLabelFor(htmlKey, label);
        sender->send("<label>");
        sender->send("<span class=\"switch\">");
        sender->send("<input type=\"checkbox\" value=\"on\" ");

        // Jeśli w pamięci zapisane jest 1, zaznaczamy checkbox
        if (isEnabled == 1) {
          sender->send("checked ");
        }

        sender->sendNameAndId(htmlKey);
        sender->send(">");
        sender->send("<span class=\"slider\"></span>");
        sender->send("</span>");
        sender->send("</label>");
        sender->send("</div>");
      }
    }

    bool handleResponse(const char* key, const char* value) override {
      if (strcmp(key, htmlKey) == 0) {
        checkboxFound = true;
        auto cfg = Supla::Storage::ConfigInstance();
        if (cfg) {
          // "on" -> 1 (włączone), cokolwiek innego -> 0 (wyłączone)
          uint8_t val = (strncmp(value, "on", 3) == 0 ? 1 : 0);
          cfg->setUInt8(configTag, val);
        }
        return true;
      }
      return false;
    }

    void onProcessingEnd() override {
      // Ponieważ przeglądarka nie wysyła wartości dla odznaczonego checkboxa,
      // jeśli formularz został przetworzony, a klucza nie było - ustawiamy 0.
      if (!checkboxFound) {
        handleResponse(htmlKey, "off");
      }
      checkboxFound = false;
    }

  protected:
    const char* label;
    const char* htmlKey;
    const char* configTag;
    bool checkboxFound;
};

}  // namespace Html
}  // namespace Supla
