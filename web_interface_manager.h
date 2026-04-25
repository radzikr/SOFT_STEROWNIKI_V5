




#pragma once

#include <supla/network/html_element.h>
#include <supla/network/web_sender.h>

namespace Supla {
namespace Html {

class WebInterfaceManager : public HtmlElement {
  public:
    WebInterfaceManager() : HtmlElement(HTML_SECTION_FORM) {}

    void send(Supla::WebSender* sender) override {

      std::string html = (std::string)R"html(
<script>
function updateVisibility() {
    const rsSwitch     = document.getElementsByName('en_rs_key_html')[0];
    const sensorSwitch = document.getElementsByName('en_sens_binary_key_html')[0];
    const ds1Switch    = document.getElementsByName('en_sens_ds1_key_html')[0];
    const ds2Switch    = document.getElementsByName('en_sens_ds2_key_html')[0];

    const rsInput      = document.getElementsByName('ROLLERSHUTTER_BOX')[0];
    const sensorsInput = document.getElementsByName('SENSORS_BOX')[0];
    const ds1Input     = document.getElementsByName('DS1_BOX')[0];
    const ds2Input     = document.getElementsByName('DS2_BOX')[0];

    const buttonBox    = document.getElementById('button_settings_box');

    let RS_MAX_CHANNELS_QTY      = )html" + std::to_string(RS_MAX_CHANNELS_QTY) + R"html(;
    let numRolety                = rsInput  ? parseInt(rsInput.value) : 0;

    let SENSORS_MAX_CHANNELS_QTY = )html" + std::to_string(SENSORS_MAX_CHANNELS_QTY) + R"html(;
    let numSensory               = sensorsInput ? parseInt(sensorsInput.value) : 0;

    let DS1_MAX_CHANNELS_QTY     = )html" + std::to_string(DS1_MAX_CHANNELS_QTY) + R"html(;
    let numDS1                   = ds1Input  ? parseInt(ds1Input.value) : 0;
    let DS2_MAX_CHANNELS_QTY     = )html" + std::to_string(DS2_MAX_CHANNELS_QTY) + R"html(;
    let numDS2                   = ds2Input  ? parseInt(ds2Input.value) : 0;

    let RELAY_MAX_CHANNELS_QTY   = )html" + std::to_string(RELAY_MAX_CHANNELS_QTY) + R"html(;


    // --- WALIDACJA ---
    if (numRolety > RS_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba rolet to 16!");
        numRolety = RS_MAX_CHANNELS_QTY;
        rsInput.value = RS_MAX_CHANNELS_QTY;
        rsInput.style.border = "3px solid red";
    } else if (rsInput) {
        rsInput.style.border = "";
    }
    
    if (numSensory > SENSORS_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba sensorow to 6!");
        numSensory = SENSORS_MAX_CHANNELS_QTY;
        sensorsInput.value = SENSORS_MAX_CHANNELS_QTY;
        sensorsInput.style.border = "3px solid red";
    } else if (sensorsInput) {
        sensorsInput.style.border = "";
    }
    
    if (numDS1 > DS1_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba czujników to 1!");
        numDS1 = DS1_MAX_CHANNELS_QTY;
        ds1Input.value = DS1_MAX_CHANNELS_QTY;
        ds1Input.style.border = "3px solid red";
    } else if (ds1Input) { // BŁĄD POPRAWIONY: było rsInput, zmieniono na ds1Input
        ds1Input.style.border = "";
    }
    
    if (numDS2 > DS2_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba czujników to 1!");
        numDS2 = DS2_MAX_CHANNELS_QTY;
        ds2Input.value = DS2_MAX_CHANNELS_QTY;
        ds2Input.style.border = "3px solid red";
    } else if (ds2Input) { // BŁĄD POPRAWIONY: było rsInput, zmieniono na ds2Input
        ds2Input.style.border = "";
    }


    // --- WIDOCZNOŚĆ POL FORMULARZA ---
    const rsSwitchOn  = rsSwitch  && rsSwitch.checked;  
    const sensorOn    = sensorSwitch && sensorSwitch.checked;
    const ds1SwitchOn = ds1Switch && ds1Switch.checked;
    const ds2SwitchOn = ds2Switch && ds2Switch.checked;
    
    if (rsInput)      rsInput.closest('.form-field').style.display      = rsSwitchOn  ? 'flex' : 'none';
    if (sensorsInput) sensorsInput.closest('.form-field').style.display = sensorOn    ? 'flex' : 'none';
    if (ds1Input)     ds1Input.closest('.form-field').style.display     = ds1SwitchOn ? 'flex' : 'none';
    if (ds2Input)     ds2Input.closest('.form-field').style.display     = ds2SwitchOn ? 'flex' : 'none';

    // --- WIDOCZNOŚĆ BOKSÓW (RS i RELAY) ---
    if (buttonBox)   buttonBox.style.display = rsSwitchOn ? 'block' : 'none'; 
    
    // Obsługa Rolet
    for (let i = 0; i < RS_MAX_CHANNELS_QTY; i++) {
        const box = document.getElementById('rs_box_' + i);
        // BŁĄD NAPRAWIONY: upewnienie się, że numRolety > 0 przy sprawdzaniu i < numRolety
        if (box) box.style.display = (rsSwitchOn && numRolety > 0 && i < numRolety) ? 'block' : 'none';
    }

    // Obsługa Przekaźników
    for (let i = 0; i < RELAY_MAX_CHANNELS_QTY; i++) {
        const box = document.getElementById('relay_box_' + i);
        if (box) {
            // BŁĄD NAPRAWIONY: dodano warunek nadrzędny rsSwitchOn. Jeśli Switch jest OFF, ukrywa przekaźniki.
            // Jeśli Switch jest ON, pokazuje tylko te, które nie są zajęte przez rolety (i >= numRolety * 2)
            box.style.display = (rsSwitchOn && numRolety !== -1 && i >= numRolety * 2) ? 'block' : 'none';
        }
    }

    // --- WIDOCZNOŚĆ BOKSÓW DALLAS DS1 ---
    for (let i = 0; i < DS1_MAX_CHANNELS_QTY; i++) {
        const box = document.getElementById('ds1_box_' + i); 
        if (box) box.style.display = (ds1SwitchOn && numDS1 > 0 && i < numDS1) ? 'block' : 'none';
    }

    // --- WIDOCZNOŚĆ BOKSÓW DALLAS DS2 ---
    for (let i = 0; i < DS2_MAX_CHANNELS_QTY; i++) {
        const box = document.getElementById('ds2_box_' + i);
        if (box) box.style.display = (ds2SwitchOn && numDS2 > 0 && i < numDS2) ? 'block' : 'none';
    }

    // --- WALIDACJA BOKSÓW RS (Comfort Up/Down) ---
    for (let i = 0; i < RS_MAX_CHANNELS_QTY; i++) {
        const isVisible = (rsSwitchOn && numRolety > 0 && i < numRolety);
        const prefix = i.toString().padStart(2, '0');
        const upInput = document.getElementsByName(prefix + '_comfortUp')[0];
        const downInput = document.getElementsByName(prefix + '_comfortDown')[0];

        if (isVisible) {
            if (upInput && upInput.value !== "") {
                let valUp = parseInt(upInput.value);
                if (valUp < 1 || valUp > 49) {
                    upInput.style.border = "2px solid red";
                } else {
                    upInput.style.border = "";
                }
            }
            if (downInput && downInput.value !== "") {
                let valDown = parseInt(downInput.value);
                if (valDown < 51 || valDown > 99) {
                    downInput.style.border = "2px solid red";
                } else {
                    downInput.style.border = "";
                }
            }
        }
    }
}

// BŁĄD NAPRAWIONY: Rejestracja zdarzeń dla wszystkich pól, aby zmiana dowolnej wartości odświeżała widok
document.addEventListener('DOMContentLoaded', function() {
    const allInputs = document.querySelectorAll('input');
    allInputs.forEach(el => {
        el.addEventListener(el.type === 'checkbox' ? 'change' : 'input', updateVisibility);
    });
    setTimeout(updateVisibility, 200);
});
</script>
)html";

      sender->send(html.c_str());
    }
};

} // namespace Html
} // namespace Supla











/*


#pragma once


#include <supla/network/html_element.h>
#include <supla/network/web_sender.h>

namespace Supla {
namespace Html {

class WebInterfaceManager : public HtmlElement {
  public:
    WebInterfaceManager() : HtmlElement(HTML_SECTION_FORM) {}

    void send(Supla::WebSender* sender) override {

      std::string html = (std::string)R"html(
<script>
function updateVisibility() {
    const rsSwitch     = document.getElementsByName('en_rs_key_html')[0];
    const sensorSwitch = document.getElementsByName('en_sens_binary_key_html')[0];
    const ds1Switch    = document.getElementsByName('en_sens_ds1_key_html')[0];
    const ds2Switch    = document.getElementsByName('en_sens_ds2_key_html')[0];

    const rsInput      = document.getElementsByName('ROLLERSHUTTER_BOX')[0];
    const sensorsInput = document.getElementsByName('SENSORS_BOX')[0];
    const ds1Input     = document.getElementsByName('DS1_BOX')[0];
    const ds2Input     = document.getElementsByName('DS2_BOX')[0];

    const buttonBox    = document.getElementById('button_settings_box');

    let RS_MAX_CHANNELS_QTY      = )html" + std::to_string(RS_MAX_CHANNELS_QTY) + R"html(;
    let numRolety                = rsInput  ? parseInt(rsInput.value) : 0;

    let SENSORS_MAX_CHANNELS_QTY = )html" + std::to_string(SENSORS_MAX_CHANNELS_QTY) + R"html(;
    let numSensory               = sensorsInput ? parseInt(sensorsInput.value) : 0;

    let DS1_MAX_CHANNELS_QTY     = )html" + std::to_string(DS1_MAX_CHANNELS_QTY) + R"html(;
    let numDS1                   = ds1Input  ? parseInt(ds1Input.value) : 0;
    let DS2_MAX_CHANNELS_QTY     = )html" + std::to_string(DS2_MAX_CHANNELS_QTY) + R"html(;
    let numDS2                   = ds2Input  ? parseInt(ds2Input.value) : 0;


  
    // --- WALIDACJA ---
    if (numRolety > RS_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba rolet to 16!");
        numRolety = RS_MAX_CHANNELS_QTY;
        rsInput.value = RS_MAX_CHANNELS_QTY;
        rsInput.style.border = "3px solid red";
    } else if (rsInput) {
        rsInput.style.border = "";
    }
    
    if (numSensory > SENSORS_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba sensorow to 6!");
        numSensory = SENSORS_MAX_CHANNELS_QTY;
        sensorsInput.value = SENSORS_MAX_CHANNELS_QTY;
        sensorsInput.style.border = "3px solid red";
    } else if (sensorsInput) {
        sensorsInput.style.border = "";
    }
    
    if (numDS1 > DS1_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba czujników to 1!");
        numDS1 = DS1_MAX_CHANNELS_QTY;
        ds1Input.value = DS1_MAX_CHANNELS_QTY;
        ds1Input.style.border = "3px solid red";
    } else if (rsInput) {
        ds1Input.style.border = "";
    }
    
    if (numDS2 > DS2_MAX_CHANNELS_QTY) {
        alert("Maksymalna liczba czujników to 1!");
        numDS2 = DS2_MAX_CHANNELS_QTY;
        ds2Input.value = DS2_MAX_CHANNELS_QTY;
        ds2Input.style.border = "3px solid red";
    } else if (rsInput) {
        ds2Input.style.border = "";
    }


    // --- WIDOCZNOŚĆ POL FORMULARZA ---
    const rsSwitchOn  = rsSwitch  && rsSwitch.checked;  
    const sensorOn    = sensorSwitch && sensorSwitch.checked;
    const ds1SwitchOn = ds1Switch && ds1Switch.checked;
    const ds2SwitchOn = ds2Switch && ds2Switch.checked;
    
    if (rsInput)      rsInput.closest('.form-field').style.display      = rsSwitchOn  ? 'flex' : 'none';
    if (sensorsInput) sensorsInput.closest('.form-field').style.display = sensorOn    ? 'flex' : 'none';
    if (ds1Input)     ds1Input.closest('.form-field').style.display     = ds1SwitchOn ? 'flex' : 'none';
    if (ds2Input)     ds2Input.closest('.form-field').style.display     = ds2SwitchOn ? 'flex' : 'none';

    // --- WIDOCZNOŚĆ BOKSÓW (RS i RELAY) ---

    if (buttonBox)   buttonBox.style.display = rsSwitchOn ? 'block' : 'none'; 
    
  // Używamy RS_MAX_CHANNELS_QTY zamiast 16
  for (let i = 0; i < RS_MAX_CHANNELS_QTY; i++) {
    const box = document.getElementById('rs_box_' + i);
    if (box) box.style.display = (rsSwitchOn && numRolety !== -1 && i < numRolety) ? 'block' : 'none';
  }

// Używamy np. RELAY_MAX zamiast 32
  for (let i = 0; i < RELAY_MAX_CHANNELS_QTY; i++) {
    const box = document.getElementById('relay_box_' + i);
    if (box) box.style.display = (rsSwitchOn && numRolety !== -1 && i >= numRolety * 2) ? 'block' : 'none';
  }


       // --- WIDOCZNOŚĆ BOKSÓW DALLAS DS1 ---
    for (let i = 0; i < DS1_MAX_CHANNELS_QTY; i++) {
        const box = document.getElementById('ds1_box_' + i); 
        // Logika: włączone jeśli switch jest ON, a index i jest mniejszy niż zadeklarowana ilość
        if (box) box.style.display = (ds1SwitchOn && numDS1 > 0 && i < numDS1) ? 'block' : 'none';
    }

    // --- WIDOCZNOŚĆ BOKSÓW DALLAS DS2 ---
    for (let i = 0; i < DS2_MAX_CHANNELS_QTY; i++) {
        const box = document.getElementById('ds2_box_' + i);
        if (box) box.style.display = (ds2SwitchOn && numDS2 > 0 && i < numDS2) ? 'block' : 'none';
    }


// --- WIDOCZNOŚĆ I WALIDACJA BOKSÓW RS ---
for (let i = 0; i < RS_MAX_CHANNELS_QTY; i++) {
    const box = document.getElementById('rs_box_' + i);
    const isVisible = (rsSwitchOn && numRolety !== -1 && i < numRolety);
    
    if (box) {
        box.style.display = isVisible ? 'block' : 'none';

        if (isVisible) {
            // Pobieramy pola Comfort Up i Down dla danej rolety
            // Nazwy muszą się zgadzać z tymi z snprintf w C++: "%02d_comfortUp"
            const prefix = i.toString().padStart(2, '0');
            const upInput = document.getElementsByName(prefix + '_comfortUp')[0];
            const downInput = document.getElementsByName(prefix + '_comfortDown')[0];

            // Walidacja Comfort Up (min 1, max 49)
            if (upInput && upInput.value !== "") {
                let valUp = parseInt(upInput.value);
                if (valUp < 1 || valUp > 49) {
                    alert("Roleta " + (i + 1) + ": Comfort UP musi być między 1 a 49!");
                    upInput.value = (valUp < 1) ? 1 : 49;
                    upInput.style.border = "2px solid red";
                } else {
                    upInput.style.border = "";
                }
            }

            // Walidacja Comfort Down (min 51, max 99)
            if (downInput && downInput.value !== "") {
                let valDown = parseInt(downInput.value);
                if (valDown < 51 || valDown > 99) {
                    alert("Roleta " + (i + 1) + ": Comfort DOWN musi być między 51 a 99!");
                    downInput.value = (valDown < 51) ? 51 : 99;
                    downInput.style.border = "2px solid red";
                } else {
                    downInput.style.border = "";
                }
            }
        }
    }
}

  
}
// Wewnątrz DOMContentLoaded, po dodaniu stałych nazw:
document.querySelectorAll('input').forEach(el => {
    el.addEventListener('input', updateVisibility);
});


document.addEventListener('DOMContentLoaded', function() {
    const names = ['en_rs_key_html',
                   'en_sens_ds1_key_html',
                   'en_sens_ds2_key_html',
                   'en_sens_binary_key_html', 
                   'ROLLERSHUTTER_BOX',
                   'SENSORS_BOX',
                   'DS1_BOX',
                   'DS2_BOX'];
    
    names.forEach(name => {
        const el = document.getElementsByName(name)[0];
        if (el) el.addEventListener(el.type === 'checkbox' ? 'change' : 'input', updateVisibility);
    });
    setTimeout(updateVisibility, 200);
});
</script>
)html";

    // KLUCZOWA ZMIANA: Wysyłamy jako .c_str()
    sender->send(html.c_str());

    
}
};

} // namespace Html
} // namespace Supla

*/
