#ifndef SENSORDS18D20_H
#define SENSORDS18D20_H
#include "Config.h"
#if defined(IF_DS18D20)
#include <Arduino.h>
#include <PubSubClient.h>
#include <LFsaAppl.h>
class SensorDS18D20:public LFsaAppl 
{
public:
    void ReadTemperatureDS18dD20();
    SensorDS18D20(String strN);
    ~SensorDS18D20() {};
    void run();
    void y1();
    float sensDS18B20;  // данные напрямую с датчика
    float DS18B20;      // собственно температура (данные после фильтра)
};
#endif
#endif