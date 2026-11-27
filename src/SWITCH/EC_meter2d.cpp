#include "Config.h"
#if defined(IF_EC_2DELAY)
#include "EC_meter2d.h"
#if defined (IF_DS18D20)
#include "SWITCH/SensorDS18D20.h"
extern SensorDS18D20 DS18D20;
#endif


EC_meter::EC_meter(String strN):LFsaAppl(strN) 
{ 
//    pinMode(d1, INPUT); pinMode(d2, INPUT);
  setupTDS();
}
void EC_meter::setupTDS() {
  pinMode(TDS_PIN, INPUT);
  // Дополнительные настройки АЦП ESP32 для стабильности
//  analogReadResolution(12);        // Разрешение АЦП 0-4095
  analogSetAttenuation(ADC_11db);  // Диапазон 0-3.3V
}

void EC_meter::loopTDS() {
  // 1. Собираем данные в буфер каждые 40 мс
  static unsigned long sampleTime = millis();
  if (millis() - sampleTime > 40U) {
    sampleTime = millis();
    analogBuffer[analogBufferIndex] = analogRead(TDS_PIN);
    analogBufferIndex++;
    if (analogBufferIndex == SCOUNT) analogBufferIndex = 0;
  }

  // 2. Раз в 800 мс обрабатываем и выводим результат
//  static unsigned long printTime = millis();
//  if (millis() - printTime > 800U) {
//    printTime = millis();

    // Копируем буфер для обработки
    int analogBufferTemp[SCOUNT];
    for (int i = 0; i < SCOUNT; i++) analogBufferTemp[i] = analogBuffer[i];

    // Медианный фильтр для отсечения шумов
    averageVoltage = getMedianNum(analogBufferTemp, SCOUNT) * (V_REF / 4095.0);

    // Температурная компенсация (формула 2% на градус)
  #if defined (IF_DS18D20)
    float temp = DS18D20.DS18B20;
    float compensationCoefficient = 1.0 + 0.02 * (temperature - temp);
  #else    
    float compensationCoefficient = 1.0 + 0.02 * (temperature - 25.0);
  #endif
    float compensatedVoltage = averageVoltage / compensationCoefficient;

    // Пересчет из напряжения в ppm (эмпирическая формула)
    tdsValue = (133.42 * compensatedVoltage * compensatedVoltage * compensatedVoltage -
                255.86 * compensatedVoltage * compensatedVoltage +
                857.39 * compensatedVoltage) * 0.5;

    // Вывод в монитор порта
    EC_acc = averageVoltage;
  #if defined (IF_DEBUG_EC)
    Serial.print("Voltage: ");
    Serial.print(averageVoltage, 2);
    Serial.print("V, TDS: ");
    Serial.print(tdsValue, 0);
    Serial.print(" ppm");
    Serial.printf(", EC_acc=%.2f\n", EC_acc);
  #endif
//  }
//  delay(1);
}

// Функция медианной фильтрации
int EC_meter::getMedianNum(int bArray[], int iFilterLen) {
  int bTab[iFilterLen];
  for (byte i = 0; i < iFilterLen; i++) bTab[i] = bArray[i];
  // Пузырьковая сортировка
  for (int j = 0; j < iFilterLen - 1; j++) {
    for (int i = 0; i < iFilterLen - j - 1; i++) {
      if (bTab[i] > bTab[i + 1]) {
        int bTemp = bTab[i];
        bTab[i] = bTab[i + 1];
        bTab[i + 1] = bTemp;
      }
    }
  }
  // Возвращаем медиану
  if ((iFilterLen & 1) > 0)
    return bTab[(iFilterLen - 1) / 2];
  else
    return (bTab[iFilterLen / 2] + bTab[iFilterLen / 2 - 1]) / 2;
}

void EC_meter::fsa()
{
  loopTDS();
}

#endif