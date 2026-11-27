#include "Config.h"
#if defined(IF_PHandTEMP)
#include <Arduino.h>
#include <PubSubClient.h>
#include "PhAndTemperature.h"
 
#if defined (IF_EC_2DELAY)
#include "EC_meter2d.h"
extern EC_meter EC_Meter;
#endif
const long DISPLAY_INTERVAL = 2000;  // 1 сек между выводами

PhAndTemperature::PhAndTemperature(String strN):LFsaAppl(strN) { 
    ph_pin = analogInPin;
    temp_pin = 39;
    calib_k = -3.5;     // Значения по умолчанию
    calib_b = 14.0;     // Для вашего диапазона 1.8-2.4В
    temp_coeff = 0.03;  // 0.03 pH/°C
    ph_value = 7.0;
    temperature = 25.0;
    current_time = millis();

}

void PhAndTemperature::run() { fsa(); }
// предикаты
int PhAndTemperature::x1() { return i<10; }
// действия
void PhAndTemperature::y1() { i=0; }; 
void PhAndTemperature::fsa() 
{
  readPH();
/*  
  if (nState==0 && x5()) { y1(); nTmpState=1;} 
  if (nState==1 && x1()) { y2(); y3(); y11(); nTmpState=2; } 
  if (nState==1 && !x1()) { y5(); y6(); y7(); y8(); y12(); nTmpState=5; } 
  if (nState==2 && x3()) { nTmpState=1; }
  if (nState==5 && x4()) { nTmpState=6; } 
  if (nState==6) { y10(); nTmpState=0; } 
*/
  if (nTmpState != nState) { nState = nTmpState; }
}
void PhAndTemperature::begin() {
    // Настройка АЦП
    analogReadResolution(12);      // 0-4095
    analogSetAttenuation(ADC_11db); // Диапазон 0-3.9В
    
    pinMode(ph_pin, INPUT);
    
    // Правильный расчет
    calib_k = (calib_ph2 - calib_ph1) / (calib_v2 - calib_v1);  // (6.86 - 4.01) / (1.714 - 2.007)
    // = 2.85 / (-0.293) = -9.73

    calib_b = calib_ph1 - calib_k * calib_v1;  // 4.01 - (-9.73 * 2.007)


//    float k1 = -9.533;  // calib_k
    float k1 = calib_k;
    // Уточненный расчет:
    calib_k = (calib_ph2 - calib_ph1) / (calib_v2 - calib_v1); //
    calib_b = calib_ph1 - (k1 * calib_v1); //

    Serial.println("!!! Используются РУЧНЫЕ коэффициенты калибровки для PH!!!");
    Serial.printf("  k=%.3f, b=%.3f\n", calib_k, calib_b);
}

float PhAndTemperature::readPH() {
  #if defined(IF_PH_FILTER_SENSORS)
    dDap = analogRead(ph_pin);
    double dd;
    dd = dDap;
    dArrayAp.Put(dd, nN, true);
    dDATap = dArrayAp.Get(nN, true);
  //  #else
  //    dDATap = dDap;
    voltage = dDATap * (3.3 / 4095.0);
  //  return applyFilter(voltage);
  #else
    voltage = readVoltage();
  #endif    
    // Чтение температуры если доступно
    if(temp_pin != 255) {
        int temp_raw = analogRead(temp_pin);
        float temp_voltage = temp_raw * (3.3 / 4095.0);
        temperature = temp_voltage * 100.0; // Если используется LM35
    }
    // Преобразование напряжение -> pH
    float ph_raw = calib_k * voltage + calib_b;
    #if defined(IF_PH_CALIBRATION)
      current_time = millis();
      if(current_time - last_display >= DISPLAY_INTERVAL) {
        Serial.printf("voltage=%.3f\n", voltage);
        last_display = current_time;
      }

    #endif
//    Serial.printf("ph_raw=%.3f, calib_k=%.3f, voltage=%.3f, calib_b=%.3f\n", ph_raw, calib_k, voltage, calib_b);
    // Температурная компенсация
//    ph_value = temperatureCompensation(ph_raw, temperature);
//    return ph_value;
    ph_value = ph_raw;
    PH_acc = ph_value;
    return PH_acc;
}

float PhAndTemperature::readVoltage() {

  const int num_readings = 30;  // Количество измерений
  int readings[num_readings];
    
  // Сбор измерений
  for(int i = 0; i < num_readings; i++) {
    readings[i] = analogRead(ph_pin);
    delay(2);
  }
    
  // Медианный фильтр (устойчив к выбросам)
  std::sort(readings, readings + num_readings);
  int median_value = readings[num_readings / 2];
    
  // ПРЕОБРАЗОВАНИЕ: 0-4095 -> 0-3.3В (БЕЗ делителя!)
  voltage = median_value * (3.3 / 4095.0);
    
  // Ограничение на физически возможные значения
  if(voltage < 0.0) voltage = 0.0;
  if(voltage > 3.3) voltage = 3.3;
    
   return applyFilter(voltage);
}

float PhAndTemperature::applyFilter(float voltage) {
    // Экспоненциальное скользящее среднее
    static float filtered_voltage = 2.2; // ИЗМЕНЕНО: 2.2В для pH7
    const float alpha = 0.15;
    
    // Фильтруем только реальные значения
    if(voltage > 1.0 && voltage < 3.3) { // ИЗМЕНЕНО: нижняя граница 1.0В
        filtered_voltage = alpha * voltage + (1 - alpha) * filtered_voltage;
    }
    
    return filtered_voltage;
}
#endif
