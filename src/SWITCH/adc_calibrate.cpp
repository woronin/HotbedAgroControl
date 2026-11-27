/* adc_test.cpp */
#include <time.h>
#include <Arduino.h>
#include "esp_adc_cal.h"

#define DEFAULT_VREF 1100

void adc1_calibrate(int adc_chan, int mode, int att);
void adc1_config(int adc_chan, int _atten); 
int Get_adc1_mv(int reading, int att);
int Get_adc1_mv(int reading);


static adc_atten_t atten = ADC_ATTEN_DB_12;
static const adc_unit_t unit = ADC_UNIT_1; // (ADC_UNIT_1 or ADC_UNIT_2)

void check_efuse() 
{
//Check TP is burned into eFuse
  if (esp_adc_cal_check_efuse(ESP_ADC_CAL_VAL_EFUSE_TP) == ESP_OK) {
    Serial.println("eFuse Two Point: Supported");
  } else {
    Serial.println("eFuse Two Point: NOT supported");
  }
  //Check Vref is burned into eFuse
  if (esp_adc_cal_check_efuse(ESP_ADC_CAL_VAL_EFUSE_VREF) == ESP_OK) {
    Serial.println("eFuse Vref: Supported");
  } else {
    Serial.println("eFuse Vref: NOT supported");
  }
}

void print_char_val_type(esp_adc_cal_value_t val_type) {
  if (val_type == ESP_ADC_CAL_VAL_EFUSE_TP) {
    Serial.println("Characterized using Two Point Value\n");
  } else if (val_type == ESP_ADC_CAL_VAL_EFUSE_VREF) {
    Serial.println("Characterized using eFuse Vref");
  } else {
    Serial.println("Characterized using Default Vref");
  }
}

String NumToAtten(int atten) {
  switch (atten)
  {
    case 0:
      return "ADC_ATTEN_DB_0. No chages for the input voltage";
    case 1:
      return "ADC_ATTEN_DB_2_5. The input voltage will be reduce to about 1/1.34.";
    case 2:
      return "ADC_ATTEN_DB_6. The input voltage will be reduced to about 1/2";
    case 3:
      return "ADC_ATTEN_DB_11. The input voltage will be reduced to about 1/3.6";
  }
  return "Unknown attenuation.";
}

String NumToWidth(int width) {
  switch (width)
  {
    case 0:
      return "ADC_WIDTH_BIT_9. ADC capture width is 9Bit";
    case 1:
      return "ADC_WIDTH_BIT_10. ADC capture width is 10Bit";
    case 2:
      return "ADC_WIDTH_BIT_11. ADC capture width is 11Bit";
    case 3:
      return "ADC_WIDTH_BIT_12. ADC capture width is 12Bit";
  }
  return "Unknown width.";
}

static esp_adc_cal_characteristics_t *adc_chars[4] = { NULL,NULL,NULL,NULL};
static adc1_channel_t ADC_channel = ADC1_CHANNEL_0;

void adc1_config(int adc_chan, adc_atten_t _atten) 
{ adc1_config_width(ADC_WIDTH_BIT_12);
  adc1_config_channel_atten((adc1_channel_t) adc_chan, _atten);
}

void adc1_calibrate(int adc_chan, int mode, int att) 
{ atten = (adc_atten_t)att;
  adc1_config(adc_chan, atten);
  if(mode)
      check_efuse();
//Characterize ADC at particular atten
  if(adc_chars[att] == NULL)
  {
    adc_chars[att] = (esp_adc_cal_characteristics_t *)calloc(1, sizeof(esp_adc_cal_characteristics_t));
    esp_adc_cal_value_t val_type = esp_adc_cal_characterize(unit, atten, ADC_WIDTH_BIT_12, DEFAULT_VREF, adc_chars[att]);
    if(mode)
    {
      Serial.println("ADC number:\t" + String(adc_chars[att]->adc_num));
      Serial.println("ADC attenuation:\t" + NumToAtten(adc_chars[att]->atten));
      Serial.println("ADC bit width:\t" + NumToWidth(adc_chars[att]->bit_width));
      Serial.println("ADC coeff_a:\t" + String(adc_chars[att]->coeff_a));
      Serial.println("ADC coeff_b:\t" + String(adc_chars[att]->coeff_b));
      Serial.println("ADC VRef:\t" + String(adc_chars[att]->vref));
      //Check type of calibration value used to characterize ADC
      print_char_val_type(val_type);  
    }
  }
}

int get_adc1(int adc_chan)
{  return adc1_get_raw((adc1_channel_t)adc_chan);
}

int Get_adc1_mv(int reading)
{
  return Get_adc1_mv(reading, ADC_ATTEN_DB_12);
}

int Get_adc1_mv(int reading, int att)
{
 // основная функция, преобразующая из измерянных сырых самплов (0..4095) в милливольты 
 // исходя из коэффициентов, измеренных при автокалибровке и сохраненных в струтуре  adc_chars
 uint32_t pin_mVolt = esp_adc_cal_raw_to_voltage(reading, adc_chars[att]);  
 return pin_mVolt;
}

#include "soc/rtc_io_reg.h"
#include "soc/sens_reg.h"
#include "soc/soc.h"

bool IRAM_ATTR __wega1_adcStart(uint8_t channel)
{
//  int8_t channel = digitalPinToAnalogChannel(pin);
    if (channel < 0)
    {
        return false;  // not adc pin
    }

    if (channel > 9)
    {
        channel -= 10;
        CLEAR_PERI_REG_MASK(SENS_SAR_MEAS_START2_REG, SENS_MEAS2_START_SAR_M);
        SET_PERI_REG_BITS(SENS_SAR_MEAS_START2_REG, SENS_SAR2_EN_PAD, (1 << channel), SENS_SAR2_EN_PAD_S);
        SET_PERI_REG_MASK(SENS_SAR_MEAS_START2_REG, SENS_MEAS2_START_SAR_M);
    }
    else
    {
        CLEAR_PERI_REG_MASK(SENS_SAR_MEAS_START1_REG, SENS_MEAS1_START_SAR_M);
        SET_PERI_REG_BITS(SENS_SAR_MEAS_START1_REG, SENS_SAR1_EN_PAD, (1 << channel), SENS_SAR1_EN_PAD_S);
        SET_PERI_REG_MASK(SENS_SAR_MEAS_START1_REG, SENS_MEAS1_START_SAR_M);
    }
    return true;
}

extern uint8_t __wega_analogWidth;        // 12 bits
extern uint8_t __wega_analogReturnedWidth;

uint16_t IRAM_ATTR __wega1_adcEnd(uint8_t channel)
{
    uint16_t value = 0;
//    int8_t channel = digitalPinToAnalogChannel(pin);
    if (channel < 0)
    {
        // Serial.print(0);
        return 0;  // not adc pin
    }
    if (channel > 7)
    {
        while (GET_PERI_REG_MASK(SENS_SAR_MEAS_START2_REG, SENS_MEAS2_DONE_SAR) == 0);  // wait for conversion
        value = GET_PERI_REG_BITS2(SENS_SAR_MEAS_START2_REG, SENS_MEAS2_DATA_SAR, SENS_MEAS2_DATA_SAR_S);
    }
    else
    {
        while (GET_PERI_REG_MASK(SENS_SAR_MEAS_START1_REG, SENS_MEAS1_DONE_SAR) == 0);  // wait for conversion
        value = GET_PERI_REG_BITS2(SENS_SAR_MEAS_START1_REG, SENS_MEAS1_DATA_SAR, SENS_MEAS1_DATA_SAR_S);
    }

    // Serial.print(value);

    // Shift result if necessary
    uint8_t from = __wega_analogWidth + 9;
    if (from == __wega_analogReturnedWidth)
    {
        return value;
    }
    if (from > __wega_analogReturnedWidth)
    {
        return value >> (from - __wega_analogReturnedWidth);
    }
    return value << (__wega_analogReturnedWidth - from);
}

#if 0
const int  analogPin = A4; // Аналоговый порт измерения EC
const int  ADC_chan  = 4; //ADC1_CHANNEL_4;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  
  pinMode(analogPin,ANALOG);

  
  Serial.println(F("Start"));

  adc1_calibrate(1);
  adc1_config(ADC_chan); 
}

void loop()
{   unsigned long t;
    static unsigned long t0 = 0;
    int vraw, vmv;

    t = millis();
    if(t-t0 < 1000)
      return;
    t0 = t;
    vraw = get_adc1(ADC_channel);
    vmv = Get_adc1_mv(vraw);
    Serial.printf("Vraw=%d Vmv=%d\n", vraw, vmv);
}
#endif //0
/****************************************************************************************/
