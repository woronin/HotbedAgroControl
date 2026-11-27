#ifndef PHANDTEMP_H
#define PHANDTEMP_H
#include "Config.h"
#if defined(IF_PHandTEMP)
#include <Arduino.h>
#include <PubSubClient.h>
#include <LFsaAppl.h>
#include "ArithmeticMean.h"

class PhAndTemperature:public LFsaAppl 
{
public:
    void begin();           // Инициализация

    void fsa();
    PhAndTemperature(String strN);
    ~PhAndTemperature() { };
    void run();
    float PH_acc;
    float PH;
    float T_ph;
    float calib_k;          // Коэффициент наклона
    float calib_b;          // Коэффициент смещения
    float calib_ph1{4.00};  // ph(1) 
    float calib_v1{2.008};  // v(1)     2.054
    float calib_ph2{6.86};   // ph(2)
    float calib_v2{1.713};  // v(2)     1.734
    float voltage{0};
protected:    
    int x1();
    void y1();
    const int analogInPin{35};
    unsigned long int avgValue;
    int buf[10], temp;

    int i{0};
    int lastTime30{0};
    int lastTime500{0};
private:
    uint8_t ph_pin;         // Пин АЦП для датчика pH
    uint8_t temp_pin;       // Пин АЦП для температуры (опционально)
    float ph_value;         // Текущее значение pH
    float temperature;      // Текущая температура
    float temp_coeff;       // Температурный коэффициент

    float readPH();         // Основное чтение pH
    float readVoltage();    // Чтение напряжения
    float applyFilter(float voltage); // Фильтрация
    CArrayFilter dArrayAp;
    int nN{50};
    float dDap;
    float dDATap;

    unsigned long current_time{0};
    unsigned long last_display{0};
};
#endif
#endif