#include "Config.h"
#if defined(IF_DS18D20)
#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <PubSubClient.h>
#include "SensorDS18D20.h"

SensorDS18D20::SensorDS18D20(String strN):LFsaAppl(strN) {
}

void SensorDS18D20::run() { y1(); }

#define ONE_WIRE_BUS 13
OneWire oneWireDS18B20(ONE_WIRE_BUS);

DallasTemperature sensorDS18B20(&oneWireDS18B20);

void SensorDS18D20::y1()
{
    // отправляем запрос на измерение температуры
    sensorDS18B20.requestTemperatures();
    // считываем данные из регистра датчика
    sensDS18B20 = sensorDS18B20.getTempCByIndex(0);
    // выводим температуру в Serial-порт
    #if defined (DEBUG_DS1820)
    Serial.print("Temp(DS18B20) C: ");
    Serial.println(DS18B20);
    #endif
}
#endif