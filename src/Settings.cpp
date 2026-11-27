#include "Settings.h"
extern Settings settings;
extern char* NAMESPACE;

// Объект для работы с Preferences
extern Preferences preferences;
void loadSettings() {
  // Открываем Preferences (только для чтения)
    preferences.begin(NAMESPACE, false);
  
  // Загружаем каждое значение с проверкой существования
    settings.r1_fTimerOff = preferences.getInt("r1_fTimerOff", 1);
    settings.r1_fTimerOn  = preferences.getInt("r1_fTimerOn", 2);
    settings.r2_fTimerOff = preferences.getInt("r2_fTimerOff", 3);
    settings.r2_fTimerOn  = preferences.getInt("r2_fTimerOn", 4);
    settings.kx_lux       = preferences.getFloat("kx_lux", 1.01);
    preferences.end();
    Serial.println("Settings loaded from Preferences");

}

#if defined(IF_RELAY)
#include "SWITCH/FTimerRelay.h"
extern FTimerRelay TimerRela1;
extern FTimerRelay TimerRela2;
#endif
void saveSettings() {
  // Открываем Preferences для записи
    preferences.begin(NAMESPACE, false);
  
  // Сохраняем каждое значение
//    preferences.putInt("r1_fTimerOff", TimerRela1.nTimerOff);
//    preferences.putInt("r1_fTimerOn", TimerRela1.nTimerOn);
//    preferences.putInt("r2_fTimerOff", TimerRela2.nTimerOff);
//    preferences.putInt("r2_fTimerOn", TimerRela2.nTimerOn);
  
    preferences.putInt("r1_fTimerOff", settings.r1_fTimerOff);
    preferences.putInt("r1_fTimerOn", settings.r1_fTimerOn);
    preferences.putInt("r2_fTimerOff", settings.r2_fTimerOff);
    preferences.putInt("r2_fTimerOn", settings.r2_fTimerOn);
    preferences.putFloat("kx_lux", settings.kx_lux);
    preferences.end();
    Serial.println("Settings saved to Preferences");

}

void printSettings() {
    Serial.println("=== Current Settings ===");
    Serial.print("r1_fTimerOff: "); Serial.println(settings.r1_fTimerOff);
    Serial.print("r1_fTimerOn: "); Serial.println(settings.r1_fTimerOn);
    Serial.print("r2_fTimerOff: "); Serial.println(settings.r2_fTimerOff);
    Serial.print("r2_fTimerOn: "); Serial.println(settings.r2_fTimerOn);
    Serial.print("kx_lux: "); Serial.println(settings.kx_lux);
    Serial.println("=========================");

}
