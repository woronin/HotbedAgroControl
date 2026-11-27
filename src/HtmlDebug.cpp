#include "Config.h"
#include <ArduinoJson.h>
#include <WiFi.h>
#include <WebServer.h>
using WiFiWebServer = WebServer;
#if defined(AUTO_CONNECT)
#include <AutoConnectCore.h>
#endif
extern AutoConnect portal;
#if defined (IF_EC_2DELAY)
#include "SWITCH/EC_meter2d.h"
extern EC_meter EC_Meter;
#endif
#if defined (IF_PHandTEMP)
#include "SWITCH/PhAndTemperature.h"
extern PhAndTemperature PHAndTemperature;
#endif

String getPageTemplate(String title, String content);
/*
#if defined (PAGE_DEBUG)
void handleDebug() {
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

    <div class="settings-panel">
      <div class="sensor-values">
        <div class="value-box">
          <span class="value-title">PH: </span>
          <span class="value" id="phValue">0.0 ph</span>
        </div>
        <div class="value-box">
          <span class="value-title">EC: </span>
          <span class="value" id="ecValue">0.0 %</span>
        </div>
      </div>
    </div>
    
    <script>
    function updateValues() {
        fetch('/debug-values')
          .then(response => response.json())
          .then(data => {
            document.getElementById('phValue').textContent = data.ph.toFixed(2) + ' ph';
            document.getElementById('ecValue').textContent = data.ec.toFixed(2) + ' %';
          });
      }
      
      // Обновляем значения каждые 2 секунды
      setInterval(updateValues, 2000);
      updateValues();
    </script>
  )";
#if defined (IF_EC_2DELAY)
// Форма для ввода первого числа
  content += "<form action='/input1' method='POST'>";
//  content += "Cycles EC: <input type='text' name='cycles' value='" + String(EC_Meter.fBasys) + "'>";
  content += "Основание EC: <input type='text' name='cycles' value='" + String(EC_Meter.fBasys) + "'>";
  content += "<input type='submit' value='OK1'>";
  content += "</form>";
  // Форма для ввода второго числа
  content += "<form action='/input2' method='POST'>";
//  content += "Delay  EC: <input type='text' name='delay' value='" + String(EC_Meter.fDegree) + "'>";
  content += "Степень  EC: <input type='text' name='delay' value='" + String(EC_Meter.fDegree) + "'>";
  content += "<input type='submit' value='OK2'>";
  content += "</form>";
#endif
  #if defined (IF_PHandTEMP)
    content += "<form> Точки калибровки (Ph, v) </form>";
    content += "<form action='/calib_ph1' method='POST'>";
    content += "1) <input type='text' name='calib_ph1' value='" + String(PHAndTemperature.calib_ph1, 2) + "'>";
    content += " <input type='text' name='calib_v1' value='" + String(PHAndTemperature.calib_v1, 3) + "'>";
    content += " <input type='submit' value='OK5'>";
    content += "</form>";
//
    content += "<form action='/calib_ph2' method='POST'>";
    content += "2) <input type='text' name='calib_ph2' value='" + String(PHAndTemperature.calib_ph2, 2) + "'>";
    content += " <input type='text' name='calib_v2' value='" + String(PHAndTemperature.calib_v2, 3) + "'>";
    content += " <input type='submit' value='OK6'>";
    content += "</form>";
// Форма для ввода calib_k
    content += "<form action='/calib_k' method='POST'>";
    content += "наклон-Ph: <input type='text' name='calib_k' value='" + String(PHAndTemperature.calib_k, 3) + "'>";
    content += " <input type='submit' value='OK3'>";
    content += "</form>";
// Форма для ввода calib_b
    content += "<form action='/calib_b' method='POST'>";
    content += "смещение-Ph: <input type='text' name='calib_b' value='" + String(PHAndTemperature.calib_b, 3) + "'>";
    content += " <input type='submit' value='OK4'>";
    content += "</form>";
  #endif
//
  webServer.send(200, "text/html", getPageTemplate("DebugPage", content));
}
#endif
*/
/*
#if defined (PAGE_DEBUG)
void handleDebug() {
    WiFiWebServer&  webServer = portal.host();
  String content = R"(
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
      
      input[type="text"] {
        width: 150px;
        padding: 8px 12px;
        margin: 5px 10px 5px 5px;
        border: 2px solid #e0e0e0;
        border-radius: 6px;
        font-size: 15px;
        transition: all 0.3s ease;
        background: white;
        box-sizing: border-box;
      }
      
      input[type="text"]:hover {
        border-color: #b0b0b0;
      }
      
      input[type="text"]:focus {
        border-color: #73ad21;
        outline: none;
        box-shadow: 0 0 5px rgba(115, 173, 33, 0.3);
      }
      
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
      
      .calib-pair input[type="text"] {
        width: 120px; 
        margin-right: 15px;
      }
      
      .calib-header {
        font-weight: bold;
        color: #333;
        margin-bottom: 10px;
        padding-bottom: 5px;
        border-bottom: 2px solid #73ad21;
      }
      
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
        color: #555;
      }
      
      .value {
        color: #73ad21;
        font-weight: bold;
        font-size: 24px;
      }
    </style>

    <div class="sensor-values">
      <div class="value-box">
        <span class="value-title">PH: </span>
        <span class="value" id="phValue">0.00 ph</span>
      </div>
      <div class="value-box">
        <span class="value-title">EC: </span>
        <span class="value" id="ecValue">0.00 %</span>
      </div>
    </div>
    
    <script>
    function updateValues() {
        fetch('/debug-values')
          .then(response => response.json())
          .then(data => {
            document.getElementById('phValue').textContent = data.ph.toFixed(4) + ' ph';
            document.getElementById('ecValue').textContent = data.ec.toFixed(4) + ' %';
          });
      }
      
      // Обновляем значения каждые 2 секунды
      setInterval(updateValues, 2000);
      updateValues();
    </script>
  )";

#if defined (IF_EC_2DELAY)
  // Форма для ввода основания EC
  content += "<form action='/input1' method='POST'>";
  content += "<label>Основание EC:</label> ";
  content += "<input type='text' name='cycles' value='" + String(EC_Meter.fBasys, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";
  
  // Форма для ввода степени EC
  content += "<form action='/input2' method='POST'>";
  content += "<label>Степень EC:</label> ";
  content += "<input type='text' name='delay' value='" + String(EC_Meter.fDegree, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";
#endif

#if defined (IF_PHandTEMP)
  // Заголовок секции калибровки PH
  content += "<div class='calib-header'>Калибровка PH</div>";
  
  // Форма для первой точки калибровки
  content += "<form action='/calib_ph1' method='POST' class='calib-pair'>";
  content += "Точка 1: ";
  content += "<input type='text' name='calib_ph1' placeholder='PH' value='" + String(PHAndTemperature.calib_ph1, 4) + "'>";
  content += "<input type='text' name='calib_v1' placeholder='Напряжение' value='" + String(PHAndTemperature.calib_v1, 4) + "'>";
  content += "<input type='submit' value='Сохранить'>";
  content += "</form>";

  // Форма для второй точки калибровки
  content += "<form action='/calib_ph2' method='POST' class='calib-pair'>";
  content += "Точка 2: ";
  content += "<input type='text' name='calib_ph2' placeholder='PH' value='" + String(PHAndTemperature.calib_ph2, 4) + "'>";
  content += "<input type='text' name='calib_v2' placeholder='Напряжение' value='" + String(PHAndTemperature.calib_v2, 4) + "'>";
  content += "<input type='submit' value='Сохранить'>";
  content += "</form>";

  // Форма для коэффициента наклона
  content += "<form action='/calib_k' method='POST'>";
  content += "<label>Наклон PH:</label> ";
  content += "<input type='text' name='calib_k' value='" + String(PHAndTemperature.calib_k, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";

  // Форма для смещения
  content += "<form action='/calib_b' method='POST'>";
  content += "<label>Смещение PH:</label> ";
  content += "<input type='text' name='calib_b' value='" + String(PHAndTemperature.calib_b, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";
#endif

  webServer.send(200, "text/html", getPageTemplate("DebugPage", content));
}
#endif
*/
#if defined (PAGE_DEBUG)
void handleDebug() {
    WiFiWebServer&  webServer = portal.host();
  String content = R"(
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
        color: #000000;          /* Черный цвет заголовка */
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

    <div class="sensor-values">
      <div class="value-box">
        <span class="value-title">PH: </span>
        <span class="value" id="phValue">0.00 ph</span>
      </div>
      <div class="value-box">
        <span class="value-title">EC: </span>
        <span class="value" id="ecValue">0.00 %</span>
      </div>
    </div>
    
    <script>
    function updateValues() {
        fetch('/debug-values')
          .then(response => response.json())
          .then(data => {
            document.getElementById('phValue').textContent = data.ph.toFixed(4) + ' ph';
            document.getElementById('ecValue').textContent = data.ec.toFixed(4) + ' %';
          });
      }
      
      // Обновляем значения каждые 2 секунды
      setInterval(updateValues, 2000);
      updateValues();
    </script>
  )";

#if defined (IF_EC_2DELAY)
  // Форма для ввода основания EC
  content += "<form action='/input1' method='POST'>";
  content += "<label>Основание EC:</label> ";
  content += "<input type='text' name='cycles' value='" + String(EC_Meter.fBasys, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";
  
  // Форма для ввода степени EC
  content += "<form action='/input2' method='POST'>";
  content += "<label>Степень EC:</label> ";
  content += "<input type='text' name='delay' value='" + String(EC_Meter.fDegree, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";
#endif

#if defined (IF_PHandTEMP)
  // Заголовок секции калибровки PH
  content += "<div class='calib-header'>⚙️ Калибровка PH</div>";
  
  // Форма для первой точки калибровки
  content += "<form action='/calib_ph1' method='POST' class='calib-pair'>";
  content += "<span class='calib-label'>Точка 1:</span> ";
  content += "<input type='text' name='calib_ph1' placeholder='PH' value='" + String(PHAndTemperature.calib_ph1, 2) + "'>";
  content += "<input type='text' name='calib_v1' placeholder='Напряжение, V' value='" + String(PHAndTemperature.calib_v1, 3) + "'>";
  content += "<input type='submit' value='Сохранить'>";
  content += "</form>";

  // Форма для второй точки калибровки
  content += "<form action='/calib_ph2' method='POST' class='calib-pair'>";
  content += "<span class='calib-label'>Точка 2:</span> ";
  content += "<input type='text' name='calib_ph2' placeholder='PH' value='" + String(PHAndTemperature.calib_ph2, 2) + "'>";
  content += "<input type='text' name='calib_v2' placeholder='Напряжение, V' value='" + String(PHAndTemperature.calib_v2, 3) + "'>";
  content += "<input type='submit' value='Сохранить'>";
  content += "</form>";

  // Форма для коэффициента наклона
  content += "<form action='/calib_k' method='POST'>";
  content += "<label>Наклон PH:</label> ";
  content += "<input type='text' name='calib_k' value='" + String(PHAndTemperature.calib_k, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";

  // Форма для смещения
  content += "<form action='/calib_b' method='POST'>";
  content += "<label>Смещение PH:</label> ";
  content += "<input type='text' name='calib_b' value='" + String(PHAndTemperature.calib_b, 4) + "'>";
  content += "<input type='submit' value='Применить'>";
  content += "</form>";
#endif

  webServer.send(200, "text/html", getPageTemplate("DebugPage", content));
}
#endif

void handleDebugValues() {
  WiFiWebServer&  webServer = portal.host();
  StaticJsonDocument<200> doc;
#if defined (IF_PHandTEMP)
  doc["ph"] = PHAndTemperature.PH;
#endif  
#if defined (IF_EC_2DELAY)
  doc["ec"] = EC_Meter.EC;
#endif  
  
  String response;
  serializeJson(doc, response);
  webServer.send(200, "application/json", response);
}

void handleInput1() {
  Serial.print("handleInput1");
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_EC_2DELAY)
  if (webServer.method() == HTTP_POST) {
    EC_Meter.fBasys = webServer.arg("cycles").toFloat();
  }
  webServer.sendHeader("Location", "/debug");
  webServer.send(303);
  Serial.println("Введенное число-1: " + String(EC_Meter.fBasys));
  EC_Meter.nState = 0;
  #endif
}

void handleInput2() {
  Serial.print("handleInput2");
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_EC_2DELAY)
  if (webServer.method() == HTTP_POST) {
    EC_Meter.fDegree = webServer.arg("delay").toFloat();
  }
  webServer.sendHeader("Location", "/debug");
  webServer.send(303);
  Serial.println("Введенное число-2: " + String(EC_Meter.fDegree));
  EC_Meter.nState = 0;
  #endif
}

void handleCalib_k() {
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_PHandTEMP)
  if (webServer.method() == HTTP_POST) {
    PHAndTemperature.calib_k = webServer.arg("calib_k").toFloat();
  }
  webServer.sendHeader("Location", "/debug");
  webServer.send(303);
  Serial.println("calib_k: " + String(PHAndTemperature.calib_k));
  #endif
}

void handleCalib_b() {
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_PHandTEMP)
  if (webServer.method() == HTTP_POST) {
    PHAndTemperature.calib_b = webServer.arg("calib_b").toFloat();
  }
  webServer.sendHeader("Location", "/debug");
  webServer.send(303);
  Serial.println("calib_b: " + String(PHAndTemperature.calib_b));
  #endif
}

void handleCalib_ph1() {
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_PHandTEMP)
  if (webServer.method() == HTTP_POST) {
    PHAndTemperature.calib_ph1 = webServer.arg("calib_ph1").toFloat();
    PHAndTemperature.calib_v1 = webServer.arg("calib_v1").toFloat();
  }
  webServer.sendHeader("Location", "/debug");
  webServer.send(303);
  Serial.println("calib_ph1: " + String(PHAndTemperature.calib_ph1, 4));
  Serial.println("calib_v1: " + String(PHAndTemperature.calib_v1, 4));
  PHAndTemperature.begin();
  Serial.println("calib_k: " + String(PHAndTemperature.calib_k, 4));
  Serial.println("calib_b: " + String(PHAndTemperature.calib_b, 4));
  #endif
}

void handleCalib_ph2() {
  WiFiWebServer&  webServer = portal.host();
  #if defined (IF_PHandTEMP)
  if (webServer.method() == HTTP_POST) {
    PHAndTemperature.calib_ph2 = webServer.arg("calib_ph2").toFloat();
    PHAndTemperature.calib_v2 = webServer.arg("calib_v2").toFloat();
  }
  webServer.sendHeader("Location", "/debug");
  webServer.send(303);
  Serial.println("calib_ph2: " + String(PHAndTemperature.calib_ph2, 4));
  Serial.println("calib_v2: " + String(PHAndTemperature.calib_v2, 4));
  PHAndTemperature.begin();
  Serial.println("calib_k: " + String(PHAndTemperature.calib_k, 4));
  Serial.println("calib_b: " + String(PHAndTemperature.calib_b, 4));
  #endif
}
