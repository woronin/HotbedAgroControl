#define AUTO_CONNECT
#define HOMEASSIST_USE 
#define MQTT_HOMEASSIST
#define IFMQTT
////////////////////////// константы для алгоритма EC
//#define DEBUG_EC                    // вывод отладочной информации
//#define IF_DEBUG_EC                    // вывод отладочной информации
//#define IF_EC_FILTER_SENSORS      // значение датчиков пропускаются через фильтр
//#define IF_EC_together_SENSORS      // два измерения без паузы (одно за другим)
///////////////////////////////////////////////////
////////////////////////// константы для алгоритма TDS

///////////////////////////////////////////////////
//#define  PAGE_MQTT 
//#define PAGE_OSCILLOSCOPE 
//#define PAGE_DEBUG 
//#define MY_DEBUG
//#define  DGTFILTERBAT 

// датчик электропроводности
//#define IF_TDS                // алгоритм с двумя задержками (используем сейчас)
//#define DEBUG_TDS           // вывод отладочной информации

// датчик LUX, вариант 1
//#define IF_FILTER_LUX 
//#define DEBUG_LUX

// датчик LUX, вариант 2
#define IF_LUX_K
#define IF_FILTER_LUX_K
//#define DEBUG_LUX_K

// реле
#define IF_RELAY
#define IF_DEBUG_RELAY
#define IF_TIMER_RELAY          // время циклов переключения реле
//#define IF_DEBUG_TIMER_RELAY

// датчик уровня
#define IF_SENSORLEVEL

// датчик PH
#define IF_PHandTEMP
//#define IF_PH_CALIBRATION
//#define IF_PH_FILTER_SENSORS

// датчик температуры 
#define IF_DS18D20
//#define DEBUG_DS1820

// датчики  влажности и температуры
#define IF_AMT1001
#define IF_FILTER_AMT1001               // нужно подключать пр и подключенном датчике AMT1001

// датчик электропроводности (после 01.05.2026 это датчик TDS Meter)
#define IF_EC_2DELAY                // по алгоритму TDC
//#define IF_DEBUG_EC                 // вывод отладочной информации
