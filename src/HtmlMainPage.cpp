#include "Config.h"
#include <WiFi.h>
#include <WebServer.h>
using WiFiWebServer = WebServer;
#include <ArduinoJson.h>
#if defined(AUTO_CONNECT)
#include <AutoConnectCore.h>
#endif
#if defined (IF_LUX)
#include "SWITCH/LUX_meter.h"
extern LUX_meter Lux_meter;
#endif
#if defined (IF_LUX_K)
#include "SWITCH/LUX_K.h"
extern LUX_K lux_k;
#endif
#if defined (IF_EC_2DELAY)
#include "SWITCH/EC_meter2d.h"
extern EC_meter EC_Meter;
#endif
#if defined (IF_PHandTEMP)
#include "SWITCH/PhAndTemperature.h"
extern PhAndTemperature PHAndTemperature;
#endif
#if defined (IF_AMT1001)
#include "SWITCH/AMT1001.h"
extern AMT1001 Amt1001;
#endif
#if defined (IF_DS18D20)
#include "SWITCH/SensorDS18D20.h"
extern SensorDS18D20 DS18D20;
#endif
#if defined (IF_SENSORLEVEL)
#include "SWITCH/SensorLevel.h"
extern SensorLevel sensorlevel;
#endif

#if defined (IF_DS18D20)
extern SensorDS18D20 DS18D20;
#endif
#if defined(IF_RELAY)
#include "SWITCH/FTimerRelay.h"
extern FTimerRelay TimerRela1;
extern FTimerRelay TimerRela2;
#endif

extern AutoConnect portal;

// Состояние управления
String controlState = "STOP";
#if defined (IF_RELAY)
extern bool led1State, led2State, led3State;
extern bool bIfRelay;
#endif
extern bool bIfLuxMeter, bIfEcMeter, bIfAnySensors;
String getPageTemplate(String title, String content);

#if defined (IF_LUX_K)
#include "SWITCH/LUX_K.h"
extern LUX_K lux_k;
#endif

// Навигационное меню
String getNavigationMenu() {
  String strRet = R"(
    <div class="nav-menu">)";
#if defined (PAGE_MQTT)
    strRet += R"(<a href="/mqtt" class="nav-button">Mqtt</a>)";
#endif        
#if defined (PAGE_OSCILLOSCOPE)
    strRet += R"(<a href="/oscilloscope" class="nav-button">Oscilloscope</a>)";
#endif        
#if defined (PAGE_DEBUG)
    strRet += R"(<a href="/debug" class="nav-button">DebugPage</a>)";
#endif        
    strRet += R"(<a href="/controlPanel" class="nav-button">Control Panel</a>
        <a href="/settings" class="nav-button">Settings</a>)";
#if defined (AUTO_CONNECT)
    strRet += AUTOCONNECT_LINK(BAR_24);
#endif
    strRet += R"(</div>)";
  return strRet;
}
  
// Общий шаблон страницы
String getPageTemplate(String title, String content) {
  String strRet = R"=====(
    <!DOCTYPE html>
    <html>
    <head>
        <title>Agro Control - )=====" + title + R"=====(</title>
        <meta http-equiv="Content-type" content="text/html; charset=utf-8">
        <meta name="viewport" content="width=device-width, initial-scale=1">
        <style>
          * {margin: 0; padding: 0; box-sizing: border-box; }
          body {
            font-family: Arial, sans-serif; background-color: #1e1e1e;
            color: #e0e0e0; height: 100vh; display: flex;
            flex-direction: column;
          }
          header {
            background-color: #e0e0e0; padding: 15px; text-align: center;
            box-shadow: 0 2px 10px rgba(0,0,0,0.5);
          }
          h1 {color: #bb86fc; font-size: 1.5rem; margin-bottom: 10px;}
          .info {color: #9e9e9e; font-size: 0.9rem;}
          .nav-menu {
            display: flex; justify-content: center; gap: 10px;
            padding: 10px; background-color: #e0e0e0;
          }
          .nav-button {
            padding: 8px 15px; background-color: #bb86fc; color: #121212;
            text-decoration: none; border-radius: 4px; font-weight: bold;
            transition: background-color 0.3s;
          }
          .nav-button:hover {background-color: #9a67ea;}
          .content {flex: 1; padding: 20px;}
          .menu > a:link {
            position: absolute; display: inline-block; right: 12px;
            padding: 0 6px; text-decoration: none;
          }
          .menu > a:link {
            position: absolute;
            display: inline-block;
            right: 12px;
            padding: 0 6px;
            text-decoration: none;
          }
        </style>
    </head>
    <body>
        <header>
        <h1>ESP32 Hotbed Agro Control</h1>)=====";
        strRet += R"=====(<div class="info">IP: )=====" + WiFi.localIP().toString() + R"=====( | Update: 1s</div>
        </header>
        )=====" + getNavigationMenu() + R"=====(
        <div class="content">
        )=====" + content + R"=====(
        </div>)=====";
        strRet += R"=====(</body>
    </html>
    )=====";
    return strRet;
}
// 1. Запускается при сбросе сайта. 2. Устанавливает начальну страницу сайта 
void handleRootOsc() {
  WiFiWebServer&  webServer = portal.host();
  webServer.sendHeader("Location", "/settings");
  webServer.send(302, "text/plain", "Redirecting to Oscilloscope");
}

void handleControl() {
  WiFiWebServer&  webServer = portal.host();
  String ptr;
  ptr = R"(
  <style>
    html { font-family: Helvetica; display: inline-block; 
      margin: 0px auto; text-align: center;
    }
    p {font-size: 24px;color: #444444;margin-bottom: 10px;}
    h2 { margin: 0; }
    .button {
      display:inline-block; border-radius:7px; background:#73ad21; 
      margin:0 10px 0 10px; padding:10px 20px 10px 20px; text-decoration:none; 
      color:#000000;
    }
  </style>
  <script>
    function updateNumbers() {
      // Запрос на обновление чисел и состояния кнопки
      fetch("/data")
        .then(response => response.json())
        .then(data => {
          document.getElementById("randomNumber").innerText = data.randomNumber;
          document.getElementById("sensorValue").innerText = data.sensorValue;
          document.getElementById("sensorPH").innerText = data.sensorPH;
          document.getElementById("sensorEC").innerText = data.sensorEC;
          document.getElementById("sensorLUX").innerText = data.sensorLUX;
          document.getElementById("sensorDS18B20").innerText = data.sensorDS18B20;
          document.getElementById("sensorLevel").innerText = data.sensorLevel;
          document.getElementById("toggleState").innerText = data.toggleState ? "ON" : "OFF";
        });
    }
    function loadDoc() {
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        document.getElementById("webpage").innerHTML =this.responseText}
      };
      xhttp.open("GET", "/", true);
      xhttp.send();
    }
    // Обновляем данные каждые 2 секунды
    setInterval(updateNumbers, 2000);
  </script>
  <body>)";
    ptr +=R"(<div id="webpage">)";
    #if defined (IF_AMT1001)
      ptr +=R"(<h2>Темп.воздуха: <span id="randomNumber">)" + String(Amt1001.T_Air) + R"(</span>°C;</h2>)";
      ptr +=R"(<h2>Влажность воздуха: <span id="sensorValue">)" + String(Amt1001.H_Air) + R"(</span>%</h2>)";
    #endif
    #if defined (IF_PHandTEMP)
      ptr +=R"(<h2>PH: <span id="sensorPH">)" + String(PHAndTemperature.PH) + R"(</span>ph</h2>)";
    #endif
    #if defined (IF_EC_2DELAY)
      ptr +=R"(<h2>EC: <span id="sensorEC">)" + String(EC_Meter.EC) + R"(</span></h2>)";
    #endif
    #if defined (IF_LUX)
      ptr +=R"(<h2>LUX: <span id="sensorLUX">)" + String(Lux_meter.LUX) + R"(</span>lx</h2>)";
    #endif
    #if defined (IF_LUX_K)
      ptr +=R"(<h2>LUX: <span id="sensorLUX">)" + String(lux_k.LUX) + R"(</span>lx</h2>)";
    #endif
    #if defined (IF_DS18D20)
      ptr +=R"(<h2>Темп.раствора: <span id="sensorDS18B20">)" + String(DS18D20.DS18B20) + R"(</span>°C;</h2>)";
    #endif
    #if defined (IF_SENSORLEVEL)
      ptr +=R"(<h2>Уровень раствора: <span id="sensorLevel">)" + String(sensorlevel.fLevel) + R"(</span>%;</h2>)";
    #endif
      String page = PSTR("");
      page += String(F("<p>"));
      #if defined (IF_RELAY)
      if (led1State) { page += String(F("<a class=\"button\" href=\"/io?v=10\">R1=ON</a>")); }
      else { page += String(F("<a class=\"button\" href=\"/io?v=11\">R1=OFF</a>")); }
      if (led2State) { page += String(F("<a class=\"button\" href=\"/io?v=12\">R2=ON</a>")); }
      else { page += String(F("<a class=\"button\" href=\"/io?v=13\">R2=OFF</a>")); }
      if (led3State) { page += String(F("<a class=\"button\" href=\"/io?v=14\">V=ON</a>")); }
      else { page += String(F("<a class=\"button\" href=\"/io?v=15\">V=OFF</a>")); }
      #endif
      #if defined (IF_LUX)
      if (Lux_meter.GetStatus1()&&Lux_meter.GetStatus2()) { page += String(F("<a class=\"button\" href=\"/io?v=16\">Ясно</a>")); }
      else if (Lux_meter.GetStatus1()&&!Lux_meter.GetStatus2()) { page += String(F("<a class=\"button\" href=\"/io?v=17\">Пасм</a>")); }
      else  { page += String(F("<a class=\"button\" href=\"/io?v=18\">Пасм/Ясно=ERR</a>")); }
      #endif
      page += String(F("</p>"));
      ptr +=page;

    ptr +="</div>\n";
  ptr +="</body>\n";
  ptr +="</html>\n";
  String content = ptr;
  webServer.send(200, "text/html", getPageTemplate("Control Panel", content));
}

void handleSettings() {
  WiFiWebServer&  webServer = portal.host();
  String content = R"(
    <style>
      html { font-family: Helvetica; display: inline-block; 
        margin: 0px auto; text-align: center;
      }
      p {font-size: 24px;color: #444444;margin-bottom: 10px;}
      .button {
        display:inline-block; border-radius:7px; background:#73ad21;
        margin:0 10px 0 10px; padding:10px 20px 10px 20px; text-decoration:none;
        color:#000000;
      }

    </style>

    <style>
      html { 
        font-family: Helvetica; 
        display: inline-block; 
        margin: 0px auto; 
        text-align: center;
      }
      p {
        font-size: 24px;
        color: #444444;
        margin-bottom: 10px;
      }
      .button {
        display: inline-block; 
        border-radius: 7px; 
        background: #73ad21;
        margin: 0 10px 0 10px; 
        padding: 10px 20px 10px 20px; 
        text-decoration: none;
        color: #000000;
      }
      
      /* Стили для контейнеров форм */
      form {
        background: #f9f9f9;
        border: 1px solid #ddd;
        border-radius: 8px;
        padding: 15px;
        margin: 15px auto;
        max-width: 500px;
        text-align: left;
        box-shadow: 0 2px 4px rgba(0,0,0,0.1);
      }
      
      /* Стили для подписей полей (label и текст в формах) */
      form label, form .field-label {
        color: #000000;           /* Черный цвет для подписей */
        font-weight: 600;         /* Полужирное начертание */
        font-size: 15px;
        display: inline-block;
        min-width: 120px;         /* Минимальная ширина для выравнивания */
      }
      
      /* Стили для текста "Точка 1:", "Точка 2:" и подобных подписей */
      form .calib-label {
        color: #000000;           /* Черный цвет */
        font-weight: 700;         /* Жирное начертание */
        font-size: 15px;
        display: inline-block;
        width: 80px;              /* Фиксированная ширина для выравнивания */
      }
      
      /* Стили для всех текстовых полей ввода */
      input[type="text"] {
        width: 150px;           /* Фиксированная ширина для всех полей */
        padding: 8px 12px;
        margin: 5px 10px 5px 5px;
        border: 2px solid #e0e0e0;
        border-radius: 6px;
        font-size: 15px;
        transition: all 0.3s ease;
        background: white;
        box-sizing: border-box;  /* Чтобы padding не увеличивал общую ширину */
      }
      
      /* Стили для полей ввода при наведении */
      input[type="text"]:hover {
        border-color: #b0b0b0;
      }
      
      /* Стили для полей ввода в фокусе */
      input[type="text"]:focus {
        border-color: #73ad21;
        outline: none;
        box-shadow: 0 0 5px rgba(115, 173, 33, 0.3);
      }
      
      /* Стили для кнопок отправки */
      input[type="submit"] {
        background: #73ad21;
        color: white;
        border: none;
        padding: 8px 20px;
        border-radius: 6px;
        font-size: 15px;
        cursor: pointer;
        transition: background 0.3s ease;
        font-weight: bold;
        margin-left: 10px;
      }
      
      input[type="submit"]:hover {
        background: #5f8f1c;
      }
      
      /* Специальный класс для калибровочных полей (два в одной строке) */
      .calib-pair input[type="text"] {
        width: 120px;           /* Чуть меньше для парных полей */
        margin-right: 15px;
      }
      
      /* Стили для заголовка секции калибровки */
      .calib-header {
        font-weight: bold;
        color: #fff;          /* Белый цвет заголовка */
        font-size: 18px;
        margin: 20px auto 10px auto;
        padding-bottom: 5px;
        border-bottom: 2px solid #73ad21;
        max-width: 500px;
        text-align: left;
      }
      
      /* Стили для блока с отображаемыми значениями */
      .sensor-values {
        background: #fff;
        border-radius: 10px;
        padding: 20px;
        margin: 20px auto;
        max-width: 400px;
        box-shadow: 0 4px 8px rgba(0,0,0,0.1);
      }
      
      .value-box {
        display: inline-block;
        margin: 0 30px;
        font-size: 20px;
      }
      
      .value-title {
        font-weight: bold;
        color: #333333;          /* Темно-серый для подписей значений */
      }
      
      .value {
        color: #73ad21;
        font-weight: bold;
        font-size: 24px;
      }
    </style>

    <div class="settings-panel">
      <div class="sensor-values">
        <div class="value-box">
          <div class="value-title">Температура</div>
          <div class="value" id="tempValue">0.0 °C</div>
        </div>
        <div class="value-box">
          <div class="value-title">Влажность</div>
          <div class="value" id="humValue">0.0 %</div>
        </div>
      </div>
    </div>
  )";

// Заголовок секции калибровки
  // Форма для управления 1-м реле
  content += R"(
    <form action='/timer_r1' method='POST' class='calib-pair' 
      style="display: flex; align-items: center; flex-wrap: wrap; gap: 10px; 
      background: #f9f9f9; padding: 15px; border-radius: 8px; margin-bottom: 15px;">
    <span class='calib-label' style="font-weight: bold;">Реле 1:</span>
  
    <div style="display: flex; flex-direction: column; align-items: flex-start;">
    <span style="font-size: 12px; color: #000; font-weight: bold;">Время ОТКЛ.</span>
    <input type='text' name='timerOff_r1' placeholder='Время откл.' value=')";
  #if defined(IF_RELAY)
  content +=String(TimerRela1.nTimerOff);
  #endif
  content +=R"(' style="width: 100px;">
    </div>
  
    <div style="display: flex; flex-direction: column; align-items: flex-start;">
    <span style="font-size: 12px; color: #000; font-weight: bold;">Время ВКЛ.</span>
    <input type='text' name='timerOn_r1' placeholder='Время вкл.' value=')";
  #if defined(IF_RELAY)
  content +=String(TimerRela1.nTimerOn);
  #endif
  content +=R"(' style="width: 100px;">)";
  content +=R"(</div>
  
    <span style="font-size: 14px; color: #000;">(мин)</span>
  
    <input type='submit' value='Сохранить'>)";
  #if defined(IF_RELAY)
  if (!TimerRela1.bStart) { content += String(F("<a class=\"button\" href=\"/io?v=200\">ПУСК</a>")); }
  else { content += String(F("<a class=\"button\" href=\"/io?v=201\">СТОП</a>")); }
  #endif
  
  content += "</form>";
  // Форма для управления 2-м реле
  content += R"(
    <form action='/timer_r2' method='POST' class='calib-pair' 
      style="display: flex; align-items: center; flex-wrap: wrap; gap: 10px; 
      background: #f9f9f9; padding: 15px; border-radius: 8px; margin-bottom: 15px;">
    <span class='calib-label' style="font-weight: bold;">Реле 2:</span>
  
    <div style="display: flex; flex-direction: column; align-items: flex-start;">
    <span style="font-size: 12px; color: #000; font-weight: bold;">Время ОТКЛ.</span>
    <input type='text' name='timerOff_r2' placeholder='Время откл.' value=')";
  #if defined(IF_RELAY)
  content +=String(TimerRela2.nTimerOff);
  #endif
  content +=R"(' style="width: 100px;">
    </div>
  
    <div style="display: flex; flex-direction: column; align-items: flex-start;">
    <span style="font-size: 12px; color: #000; font-weight: bold;">Время ВКЛ.</span>
    <input type='text' name='timerOn_r2' placeholder='Время вкл.' value=')";
  #if defined(IF_RELAY)
  content +=String(TimerRela2.nTimerOn);
  #endif
  content +=R"(' style="width: 100px;">)";
  content +=R"(</div>
  
    <span style="font-size: 14px; color: #000;">(мин)</span>
 
    <input type='submit' value='Сохранить'>)";
  #if defined(IF_RELAY)
  if (!TimerRela2.bStart) { content += String(F("<a class=\"button\" href=\"/io?v=202\">ПУСК</a>")); }
  else { content += String(F("<a class=\"button\" href=\"/io?v=203\">СТОП</a>")); }
  #endif
  
  content += "</form>";

  // Форма для корректировки люкс
  content += R"(
    <form action='/lux_kx' method='POST' class='calib-pair' 
      style="display: flex; align-items: center; flex-wrap: wrap; gap: 10px; 
      background: #f9f9f9; padding: 15px; border-radius: 8px; margin-bottom: 15px;">
    <span class='calib-label' style="font-weight: bold;">LUX:</span>
  
    <div style="display: flex; flex-direction: column; align-items: flex-start;">
    <span style="font-size: 12px; color: #000; font-weight: bold;">Kx</span>
    <input type='text' name='lux_kx' placeholder='Кх' value=')";
  #if defined(IF_RELAY)
  content +=String(lux_k.KxL);
  Serial.printf("===lux_k.KxL=%.2f",lux_k.KxL);
  #endif
  content +=R"(' style="width: 100px;">
    </div>
  
  )";
  content +=R"(  
    <input type='submit' value='Сохранить'>)";
  content += "</form>";

  content += R"(
    <script>
    function updateValues() {
        fetch('/settings-values')
          .then(response => response.json())
          .then(data => {
            document.getElementById('tempValue').textContent = data.temperature.toFixed(1) + ' °C';
            document.getElementById('humValue').textContent = data.humidity.toFixed(1) + ' %';
          });
      }
      
      // Обновляем значения каждую секунду
      setInterval(updateValues, 1000);
      updateValues();
    </script>
  )";
  
  content += String(F("<p>"));
  #if defined (IF_RELAY)
  if (bIfRelay) { content += String(F("<a class=\"button\" href=\"/io?v=100\">RELAY=ON</a>")); }
  else { content += String(F("<a class=\"button\" href=\"/io?v=101\">RELAY=OFF</a>")); }
  #endif
  #if defined (IF_LUX)
  if (bIfLuxMeter) { content += String(F("<a class=\"button\" href=\"/io?v=102\">LUX_meter=ON</a>")); }
  else { content += String(F("<a class=\"button\" href=\"/io?v=103\">LUX_meter=OFF</a>")); }
  #endif
  #if defined (IF_LUX_K)
  if (bIfLuxMeter) { content += String(F("<a class=\"button\" href=\"/io?v=102\">LUX_meter=ON</a>")); }
  else { content += String(F("<a class=\"button\" href=\"/io?v=103\">LUX_meter=OFF</a>")); }
  #endif
  #if defined (IF_EC_2DELAY)
  if (bIfEcMeter) { content += String(F("<a class=\"button\" href=\"/io?v=104\">EC_meter=ON</a>")); }
  else { content += String(F("<a class=\"button\" href=\"/io?v=105\">EC_meter=OFF</a>")); }
  #endif
  if (bIfAnySensors) { content += String(F("<a class=\"button\" href=\"/io?v=106\">ANY_sensor=ON</a>")); }
  else { content += String(F("<a class=\"button\" href=\"/io?v=107\">ANY_sensor=OFF</a>")); }
  content += String(F("</p>"));
  webServer.send(200, "text/html", getPageTemplate("Settings", content));
}
// Функция для обработки URL /data
void handleData() {
  WiFiWebServer&  webServer = portal.host();
  // Формируем JSON-ответ
  #if defined (MY_DEBUG)
  pPhAndTemperature->PH = pAmt1001->H_air*2;
  pEC_meter->EC = pAmt1001->H_air*3;
  pLux_meter->LUX = pAmt1001->H_air/2;
  pDS18D20->DS18B20 = pAmt1001->H_air/3;
  #endif
  String jsonResponse = "{\"randomNumber\":" 
  #if defined (IF_AMT1001)
  + String(Amt1001.T_Air) 
  + ",\"sensorValue\":" + String(Amt1001.H_Air) 
  #endif
  #if defined (IF_PHandTEMP)
  + String(",\"sensorPH\":") + String(PHAndTemperature.PH) 
  #endif
  #if defined (IF_EC_2DELAY)
  + String(",\"sensorEC\":") + String(EC_Meter.EC) 
  #endif
  #if defined (IF_LUX)
  + String(",\"sensorLUX\":") + String(Lux_meter.LUX) 
  #endif
  #if defined (IF_LUX_K)
  + String(",\"sensorLUX\":") + String(lux_k.LUX) 
  #endif
  #if defined (IF_DS18D20)
  +
  
  ",\"sensorDS18B20\":" + String(DS18D20.DS18B20) 
  #endif
  #if defined (IF_SENSORLEVEL)
  +
  ",\"sensorLevel\":" + String(sensorlevel.fLevel) 
  #endif

  + String("}");

webServer.send(200, "application/json", jsonResponse);
  #if defined (MY_DEBUG)
  Serial.println("\n+++handleData()+++");
  #endif
}


#if defined(IF_RELAY)
#include "Settings.h"
extern Settings settings;
void handleRelay1() {
  Serial.println("handleRelay1()");
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_RELAY)
  if (webServer.method() == HTTP_POST) {
    TimerRela1.nTimerOff = webServer.arg("timerOff_r1").toInt();
    TimerRela1.nTimerOn = webServer.arg("timerOn_r1").toInt();
    settings.r1_fTimerOff = webServer.arg("timerOff_r1").toInt();
    settings.r1_fTimerOn = webServer.arg("timerOn_r1").toInt();
  }
  webServer.sendHeader("Location", "/settings");
  webServer.send(303);
  Serial.println("r1.fTimerOff: " + String(TimerRela1.nTimerOff));
  Serial.println("r1.fTimerOff: " + String(TimerRela1.nTimerOn));
  #endif
  settings.r1_fTimerOff = TimerRela1.nTimerOff;
  settings.r1_fTimerOn = TimerRela1.nTimerOn;
  void saveSettings();
  saveSettings();
}

void handleRelay2() {
  Serial.println("handleRelay2()");
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_RELAY)
  if (webServer.method() == HTTP_POST) {
    TimerRela2.nTimerOff = webServer.arg("timerOff_r2").toInt();
    TimerRela2.nTimerOn = webServer.arg("timerOn_r2").toInt();
    settings.r2_fTimerOff = webServer.arg("timerOff_r2").toInt();
    settings.r2_fTimerOn = webServer.arg("timerOn_r2").toInt();
  }
  webServer.sendHeader("Location", "/settings");
  webServer.send(303);
  Serial.println("r2.fTimerOff: " + String(TimerRela2.nTimerOff));
  Serial.println("r2.fTimerOff: " + String(TimerRela2.nTimerOn));
    settings.r2_fTimerOff = webServer.arg("timerOff_r2").toInt();
    settings.r2_fTimerOn = webServer.arg("timerOn_r2").toInt();
  #endif
  settings.r2_fTimerOff = TimerRela2.nTimerOff;
  settings.r2_fTimerOn = TimerRela2.nTimerOn;
  void saveSettings();
  saveSettings();
}
#endif

// периодическое обновление данных осциллограммы
void handleSettingsValues() {
  float currentTemp = 0;
  float currentHum = 0;
    #if defined (IF_AMT1001)
  // Температура
      currentTemp = Amt1001.T_Air;
  // Влажность    
      currentHum = Amt1001.H_Air;
    #endif 

  WiFiWebServer&  webServer = portal.host();
  StaticJsonDocument<200> doc;
  doc["temperature"] = currentTemp;
  doc["humidity"] = currentHum;

  String response;
  serializeJson(doc, response);
  webServer.send(200, "application/json", response);
}

#if defined (IF_LUX_K)
#include "SWITCH/LUX_K.h"
extern LUX_K lux_k;
#endif
void handleLuxKx() {
  Serial.println("handleLuxKx()");
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_RELAY)
  if (webServer.method() == HTTP_POST) {
    lux_k.KxL = webServer.arg("lux_kx").toFloat();
    settings.kx_lux = webServer.arg("lux_kx").toFloat();
  }
  webServer.sendHeader("Location", "/settings");
  webServer.send(303);
  Serial.println("lux_k.KxL: " + String(lux_k.KxL));
  #endif
  settings.kx_lux = lux_k.KxL;
  void saveSettings();
  saveSettings();
}
