#ifndef LUX_K_H
#define LUX_K_H
#include "Config.h"
#if defined(IF_LUX_K)
#include "esp_adc_cal.h"

/* -----------------------------------
Rx - измеряемое сопротивление (GL5516, Фоторезистор)
R0,R1,R2 - подключаемые параллельно сопротивления делителя
     3.3 V   D12     D14
     |-------/-------/-  
    _|_     _|_     _|_
    | |     | |     | |
    | |R0   | |R1   | |R2 
    ¯|¯     ¯|¯     ¯|¯
     |_______|_______|_  
    _|_
    | |
    | | Rx
    ¯|¯
     |________________
                     |
                    ¯¯¯ 
Сопротивление делителя в зависимости от состояния D12 и D14
Rd                  D12     D14
-------------------------------
Rd0=R0               0        0
Rd1=R0*R1/(R0+R1)    1        0
Rd2=R0*R2/(R0+R2)    0        1
Rd3=Rd1*R2/(Rd1+R2)  1        1

---------------------------------*/
class LUX_K
{
public:
	float KxL{1};
    float L, LUX;
	float R_Divider[4]; //делитель 
	float R_source[3]; // { 33.f, 1.f, 0.36f}; //делитель 
	int pinmode;
	int attmode;
	float Calibr[2];
	float Calibr3[3];
	/*********************** */

	int verbose;
	int mVa, mVb;

	adc1_channel_t Adc1_Chan;
	uint8_t dPin[2];
	int NumRead = 64;
	unsigned int loop_period; //loop periond in ms

public:
	LUX_K(adc1_channel_t chan, uint8_t pin1, uint8_t pin2, float R0, float R1, float R2)
	{
		Adc1_Chan = chan;

		R_source[0] = R0;
		R_source[1] = R1;
		R_source[2] = R2;
		R_Divider[0] = R_source[0];
		R_Divider[1] = R_source[0] * R_source[1] / (R_source[0] + R_source[1]);
		R_Divider[2] = R_source[0] * R_source[2] / (R_source[0] + R_source[2]);
		R_Divider[3] = R_Divider[1]* R_source[2] / (R_Divider[1] + R_source[2]);
		dPin[0] = pin1;
		dPin[1] = pin2;
		pinmode = 0;
		attmode = 0;
		Calibr[0] =  1.45f;
		Calibr[1] =  3.64f;
		Calibr3[0] =  0.0935f;
		Calibr3[1] =  1.66f;
		Calibr3[2] =  3.6605;
		NumRead = 16;
		loop_period = 2000;
		verbose = 0;
		mVa = mVb = 0;
	}
	void Init(void);
	void SetCalibr(float C0,float C1);
	void SetMode(int pinmode, int attmode);
	int ReadR(float &R);
	int GetR(float &R);
	float GetLux(float R);
	void SetCalibr3(float C0,float C1,float C2);
	float GetLux3(float R);

};
#endif
#endif