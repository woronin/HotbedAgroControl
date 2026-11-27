#define nDeltaAllFilters 10000
#define nDeltaAllSensors 10000
// Имя пространства имен в Preferences
const char* NAMESPACE = "app_settings";
/* main.cpp */
//
#include "Config.h"
#include <time.h>
#include <Arduino.h>
#include "fsaindcntrl10/FDgtFilter.h"

#include <WiFi.h>
#include <WebServer.h>
typedef WebServer WEBServer;

#include "MqttAndWeb/Smart_Config.h"
#include "MqttAndWeb/SmartDevice.hpp"
#include "MqttAndWeb/SD_OpenTherm.hpp"

#if defined (IF_EC_2DELAY)
bool bIfEcMeter = true;
bool EC1State = false;
bool EC2State = false;
#endif

#if defined(IF_PHandTEMP)
bool bIfPhMeter = true;
#endif

#if defined (IF_LUX_K)
#include "SWITCH/LUX_K.h"
bool bIfLuxMeter = true;
LUX_K lux_k(ADC1_CHANNEL_3, 12, 14, 33.f, 1.f, 0.36f);
#endif

#if defined (IF_DS18D20)
#include <DallasTemperature.h>
#include "SWITCH/SensorDS18D20.h"
extern DallasTemperature sensorDS18B20;
SensorDS18D20 DS18D20("DS18");
FDgtFilter DgtFilter18B20("DgtFilter18B20");
#endif

#if defined(IF_AMT1001)
#include "SWITCH/AMT1001.h"
AMT1001 Amt1001("AMT1001");
#endif

#if defined(IF_RELAY)
#include "SWITCH/FTimerRelay.h"
FTimerRelay TimerRela1("TimerRelay1");
FTimerRelay TimerRela2("TimerRelay2");
#endif

FDgtFilter DgtFilterT_Air("DgtFilterT_Air");
FDgtFilter DgtFilterH_Air("DgtFilterH_Air");
FDgtFilter DgtFilterLux("DgtFilterLux");
FDgtFilter DgtFilterEC("DgtFilterEC");
FDgtFilter DgtFilterPH("DgtFilterPH");
/************************************/
extern void setup_read_config(void);
extern void setup_web_common(void);
extern void loop_web(void);
/************************************/
class SD_Termo SmOT;

char SmartDevice::LocalUrl[24] = "";

int OTloop(void);
void loop2(void);

extern int OTDebugInfo[12];

static int OTstartSts = 0;
int LedSts = 0; //LOW

#if defined (IF_EC_2DELAY)
#include "SWITCH/EC_meter2d.h"
EC_meter EC_Meter("EC_METER2D");
#endif

#if defined(IF_PHandTEMP)
#include "SWITCH/PhAndTemperature.h"
PhAndTemperature PHAndTemperature("PHandTemp");
#endif
#if defined(IF_SENSORLEVEL)
#include "SWITCH/SensorLevel.h"
SensorLevel sensorlevel("SensLevel");
#endif
#if defined(IF_RELAY)
bool bIfRelay = true;
void relayControl();
bool led1State = false;
bool led2State = false;
bool led3State = false;
extern char relayStatus1;
extern char relayStatus2;
extern char relayStatus3;
extern int gpioRelay1;
extern int gpioRelay2;
extern int gpioRelay3;
#endif
bool bIfAnySensors = true;
bool bIf_MQTT = true;

bool bIfLaser = false;

#if defined (HOMEASSIST_USE)
#include <ArduinoHA.h>
extern HADevice device;
#endif
extern WiFiClient espClient;

/**************************************************************************
 * Сервисные функции
 *************************************************************************/
void printChipInfo() {
  Serial.print("Chip: ");
  Serial.println(ESP.getChipModel());
  Serial.print("Cores: ");
  Serial.println(ESP.getChipCores());
  Serial.print("Revision: ");
  Serial.println(ESP.getChipRevision());
}
void diagnostic() {
  Serial.println("\n=== DIAGNOSTIC ===");
  Serial.printf("Chip: %s\n", ESP.getChipModel());
  Serial.printf("MAC: %s\n", WiFi.macAddress().c_str());
  Serial.printf("Free heap: %d\n", ESP.getFreeHeap());
  Serial.printf("WiFi status: %d\n", WiFi.status());
  Serial.printf("RSSI: %d\n", WiFi.RSSI());
  
  // Тест подключения к брокеру
  WiFiClient testClient;
  if (testClient.connect("80.237.133.118", 12883)) {
    Serial.println("Broker TCP connection: OK");
    testClient.stop();
  } else {
    Serial.println("Broker TCP connection: FAILED");
  }
}

#include "Settings.h"
Settings settings;
// Объект для работы с Preferences
Preferences preferences;

static unsigned long lastUpdateFilters;
void setup() {
//  diagnostic();
// Настраиваем фильтры температуры и влажности  
  #if defined(IF_AMT1001)
  DgtFilterT_Air.pVarX = &Amt1001.vt_air;    // значение от датчика температуры 
  DgtFilterT_Air.pVarY = &Amt1001.t_air;// значение после фильтра
  DgtFilterH_Air.pVarX = &Amt1001.vh_air;    // от влажности
  DgtFilterH_Air.pVarY = &Amt1001.h_air;// значение после фильтра
  DgtFilterT_Air.nN = 50;               // длина фильтра температуры
  DgtFilterH_Air.nN = 50;               // длина фильтра влажности
  #endif
  
  #if defined(IF_LUX_K)
  DgtFilterLux.pVarX = &lux_k.L;    // значение от датчика люкс 
  DgtFilterLux.pVarY = &lux_k.LUX;  // значение после фильтра
  DgtFilterLux.nN = 10;                 // длина фильтра люкс
  #endif

  #if defined (IF_DS18D20)
  DgtFilter18B20.pVarX = &DS18D20.sensDS18B20;
  DgtFilter18B20.pVarY = &DS18D20.DS18B20;
  DgtFilter18B20.nN = 15;           // длина фильтра Темп.раствора
  #endif
  
  #if defined(IF_EC_2DELAY)
  DgtFilterEC.pVarX = &EC_Meter.EC_acc;
  DgtFilterEC.pVarY = &EC_Meter.EC;
//  DgtFilterEC.nN = 50;
  DgtFilterEC.nN = 1;
  #endif
  
  #if defined(IF_PHandTEMP)
  DgtFilterPH.pVarX = &PHAndTemperature.PH_acc;
  DgtFilterPH.pVarY = &PHAndTemperature.PH;
  DgtFilterPH.nN = 50;
  DgtFilterPH.nN = 1;
  #endif

  pinMode(LED_BUILTIN, OUTPUT);     // Initialize the LED_BUILTIN pin as an output
  digitalWrite(LED_BUILTIN, LedSts);   // Turn the LED on (Note that LOW is the voltage level
  
  delay(2);
  Serial.begin(115200);
  
  Serial.println(IDENTIFY_TEXT);
  Serial.printf("Vers %d.%d.%d build %s\n",SmOT.Vers, SmOT.SubVers,SmOT.SubVers1,  SmOT.BiosDate);

  LedSts=1;
  digitalWrite(LED_BUILTIN, LedSts);   

  setup_read_config();
/*******************************************/
#if defined (IF_RELAY)
// Настройка выводов на выход
  pinMode(gpioRelay1, OUTPUT); pinMode(gpioRelay2, OUTPUT); pinMode(gpioRelay3, OUTPUT);
// Сброс всех реле в исходное состояние "отключено"
  digitalWrite(gpioRelay1, relayStatus1); digitalWrite(gpioRelay2, relayStatus2); digitalWrite(gpioRelay3, relayStatus3);
#endif
  pinMode(2, OUTPUT); 
  pinMode(12, OUTPUT); 
  pinMode(14, OUTPUT);                // разрешает работу LUX
  pinMode(22, INPUT); pinMode(23, INPUT);
// пины датчика уровня
  pinMode(18, INPUT); pinMode(19, INPUT); pinMode(21, INPUT);
  pinMode(39, ANALOG);
#if defined (IF_DS18D20)
// начинаем работу с датчиком температуры раствора
  sensorDS18B20.begin();
// устанавливаем разрешение датчика от 9 до 12 бит
  sensorDS18B20.setResolution(12);
#endif  

// Настройка аналогового входа
  analogReadResolution(12);  // Устанавливаем разрешение АЦП в 12 бит (по умолчанию)

  setup_web_common();
#if defined(IF_EC_2DELAY)
//    EC_Meter.setup_Ec_meter(EC_Meter.Ap_Pin, EC_Meter.An_Pin, EC_Meter.ADC_channel);
#endif    

//  String clientId = "ESP32-" + WiFi.macAddress();
//  client.connect(clientId.c_str(), mqtt_user, mqtt_password);
  printChipInfo();

#if defined (HOMEASSIST_USE)
    byte mac[6];
    WiFi.macAddress(mac);
    device.setUniqueId(mac, sizeof(mac));
    device.setName("HotbedAgroControl");
#endif    
/*
  String deviceId = "hotbed-agro-" + WiFi.macAddress();
  deviceId.replace(":", "");
  
  byte uniqueId[6];
  WiFi.macAddress(uniqueId);
  device.setUniqueId(uniqueId, sizeof(uniqueId));
  
  // ИЛИ используйте явный ID
  // device.setUniqueId("hotbed-agro-001"); 
  
  // Дополнительные настройки
  device.setName("HotbedAgroControl");
  device.setSoftwareVersion("1.0.0");
  
  static HAMqtt mqtt(espClient, device, 27);  
*/  
//  diagnostic();
#if defined(IF_PHandTEMP)
  // Чтение значения PH-4502C
    if (bIfPhMeter)
//      PHAndTemperature.run();
      PHAndTemperature.begin();
#endif
#if defined(IF_EC_2DELAY)
      EC_Meter.initialize();
      EC_Meter.setupTDS();
#endif
#if defined(IF_TDS)
  void setupTDS();
  setupTDS();
#endif
  // Загрузка сохраненных настроек
  void loadSettings();
  loadSettings();
  // Вывод текущих настроек для отладки
  void printSettings();
  printSettings();
#if defined(IF_RELAY)
  TimerRela1.nTimerOn = settings.r1_fTimerOn;
  TimerRela1.nTimerOff = settings.r1_fTimerOff;
  TimerRela2.nTimerOn = settings.r2_fTimerOn;
  TimerRela2.nTimerOff = settings.r2_fTimerOff;
  lux_k.KxL = settings.kx_lux;
//  TimerRela1.nTimerOn = 1;
//  TimerRela1.nTimerOff = 2;
//  TimerRela2.nTimerOn = 3;
//  TimerRela2.nTimerOff = 4;
#endif
#if defined(IF_LUX_K)
  lux_k.Init();
  lux_k.SetCalibr(1.465601f, 3.668503f);
#endif  
    lastUpdateFilters = millis();     // начинаем отсчет времени
}

////////////////////////////////////////////////////////
int OTloop(void)
{   
  static int st = 1;
  int rc = 0;
  switch(st)
  {
    case 0:
    {  
        if(true)
        {  st++;  }
    }
    break;
    case 1: {   st++; } break;
    case 2:
      if(true)
      { 
        st = 0;
        rc = 1;
      }
    break;
  }
  return rc;
}

#define OT_CICLE_TIME 300
bool bIfLoop2 = false;
unsigned long lastUpdateTime = 0;
const long updateInterval = 10000;
unsigned long lastUpdateTimeEC = 0;
//const long updateIntervalEC = 10;
//const long updateIntervalEC = 15000;
const long updateIntervalEC = 1000;

static int st1=-1;
static int st2=-1;
void loop(void)
{
#if defined(IF_RELAY)
// Управление реле
  if (bIfRelay) { 
    relayControl(); 
    TimerRela1.run();
    TimerRela2.run();
  }
#endif
#if defined(IF_DEBUG_TIMER_RELAY)
  // выводим текущее состояние
  if (st1 != TimerRela1.nState) {
    Serial.printf("TimerRela1(%d)\n", TimerRela1.nState);
    st1 = TimerRela1.nState;
  }
  if (st2 != TimerRela2.nState) {
    Serial.printf("TimerRela2(%d)\n", TimerRela2.nState);
    st2 = TimerRela2.nState;
  }
#endif  
// Ниже фильтры запускаются раз в (nDeltaAllFilters) сек
  if (millis() - lastUpdateFilters > nDeltaAllFilters) {  // Обновляем фильтры каждые (nDeltaAllFilters) мсекунд
    lastUpdateFilters = millis();
  #if defined(IF_AMT1001)
  #if defined(IF_FILTER_AMT1001)
    Amt1001.vt_air = analogRead(Amt1001.pinT);
    Amt1001.vh_air = analogRead(Amt1001.pinH);

    DgtFilterT_Air.run();         // работает фильтр температуры
    DgtFilterH_Air.run();         // работает фильтр влажности
  #else
    Amt1001.T_Air = analogRead(Amt1001.pinT);;  // без фильтров
    Amt1001.H_Air = analogRead(Amt1001.pinH);  // без фильтров
  #endif
  #endif
  
  #if defined(IF_LUX_K)
    if (bIfLuxMeter) {
  #if defined(IF_FILTER_LUX_K)
      DgtFilterLux.run();
  #else 
    *DgtFilterLux.pVarY = *DgtFilterLux.pVarX;
  #endif  
    }
  #endif      

  #if defined(IF_DS18D20)
    if (bIfAnySensors) {
      DgtFilter18B20.run();
    }
  #endif
  #if defined(IF_EC_2DELAY)
    if (bIfEcMeter) {
      *DgtFilterEC.pVarY = *DgtFilterEC.pVarX;
    }
    else { *DgtFilterEC.pVarY = 0.0; }
  #endif
  #if defined(IF_PHandTEMP)
    if (bIfPhMeter) {
      DgtFilterPH.run();
    }
  #endif

  }
// Чтение датчика уровня
#if defined(IF_SENSORLEVEL)
  sensorlevel.run();
#endif
// Ниже запускается опрос датчиков раз в (nDeltaAllSensors) сек
  static unsigned long lastUpdateSensors = 0;
  if (millis() - lastUpdateSensors > nDeltaAllSensors) {  // запусаем алгоритмы датчиков каждые (nDeltaAllSensors) секунд
    lastUpdateSensors = millis();
#if defined(IF_AMT1001)
  // Здесь обновляем значение температуры (пример)
    // Чтение значения AMT-1001
    Amt1001.run();                // работает датчик AMT1001
#endif
  if (bIfAnySensors) {
// Чтение и публикация температуры каждые 10 секунд
#if defined(IF_DS18D20)
      DS18D20.run();
#endif
    }
#if defined(IF_LUX_K)
    float Rx=-1.f, lux;
    int rc;
    rc = lux_k.GetR(Rx);
    if(rc == 0 )
    { lux_k.L = lux_k.GetLux(Rx); }
  #if defined(DEBUG_LUX_K)
    Serial.printf("lux_k.L %g \n", lux_k.L);
    Serial.printf("lux_k.LUX %.2f \n", lux_k.LUX);
  #endif
#endif
  }
// Выше запускается раз в 10 сек
  static unsigned long t0=0; // t1=0;
  unsigned long t;
  int dt;
   t = millis();
   dt = t - t0;

  if(dt < OT_CICLE_TIME)
  {  loop2(); } 
  else { 
    if( bIfLoop2) { t0 = millis(); bIfLoop2 = false; }  
    else { loop2(); bIfLoop2 = true; }
  }
#if defined(IF_EC_2DELAY)
    if (bIfEcMeter) {
//        EC_Meter.ECMeterControl(); // чтение EC1 и EC2
        if (millis() - lastUpdateTimeEC >= updateIntervalEC) {
          lastUpdateTimeEC = millis();
          EC_Meter.fsa();
/*          
          static int nSavState=0;
          if (EC_Meter.nDelayEC>1000) {
            if (nSavState != EC_Meter.nState) {
              nSavState = EC_Meter.nState;
              Serial.printf("EC2DELAY:State(%d)", EC_Meter.nState);
            }
          }
*/            
        }
    }
#endif
#if defined(IF_PHandTEMP)
  // Чтение значения PH-4502C
    if (bIfPhMeter)
//      PHAndTemperature.run();
      PHAndTemperature.fsa();
#endif
#if defined(PAGE_OSCILLOSCOPE)
// обновлявляем данные для осциллографа  
  if (millis() - lastUpdateTime >= updateInterval) {
    void updateOscSensorData();
    updateOscSensorData();
    lastUpdateTime = millis();
  }
#endif  

#if defined(IF_TDS)
void loopTDS();
  loopTDS();
#endif  
}

void loop2(void)
{   
    static unsigned long  t0=0; // t1=0;
    unsigned long t, dt;
     t = millis();
     dt = t - t0;
     if(LedSts) //быстро моргаем раз в мсек
     {  if(dt > 2)
        { LedSts = (LedSts+1)&0x01;
          digitalWrite(LED_BUILTIN, LedSts);   
          t0 = t;
        }
     } else {
        int wt = 500;
        if(dt > (unsigned long)wt)
        { LedSts = (LedSts+1)&0x01;
          digitalWrite(LED_BUILTIN, LedSts);   
          t0 = t;   
        }
     }
    SmOT.loop();
    loop_web();
}
