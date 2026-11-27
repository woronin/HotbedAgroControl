#include "Config.h"
#if defined(IF_LUX_K)
/* LUX_K.cpp */

#include <time.h>
#include <Arduino.h>
#include "LUX_K.h"

extern void adc1_calibrate(int adc_chan, int mode, int att); 
extern int get_adc1(int adc_chan);
extern int Get_adc1_mv(int reading);
extern int Get_adc1_mv(int reading, int att);


void LUX_K::Init(void)
{
    pinMode(dPin[0], OUTPUT);
    digitalWrite(dPin[0],0);
    pinMode(dPin[1], OUTPUT);
    digitalWrite(dPin[1],0);
    SetMode(0, 0);
}
void LUX_K::SetCalibr(float C0, float C1)
{
    Calibr[0] = C0;
    Calibr[1] = C1;
}
void LUX_K::SetCalibr3(float C0, float C1, float C2)
{
    Calibr3[0] = C0;
    Calibr3[1] = C1;
    Calibr3[2] = C2;
}

void LUX_K::SetMode(int _pinmode, int _attmode)
{
    if(_pinmode < 0 || _pinmode > 3)
        return;
    if(_attmode < 0 || _attmode > 1)
        return;
    pinmode = _pinmode;
	attmode = _attmode;
    
    switch(pinmode)
    { case 0:
    digitalWrite(dPin[0],0);
    digitalWrite(dPin[1],0);
        break;
        case 1:
    digitalWrite(dPin[0],1);
    digitalWrite(dPin[1],0);
        break;
        case 2:
    digitalWrite(dPin[0],0);
    digitalWrite(dPin[1],1);
        break;
        case 3:
    digitalWrite(dPin[0],1);
    digitalWrite(dPin[1],1);
        break;
    }
    
    if(attmode == 0)
    {   adc1_calibrate(Adc1_Chan, 0, 3); 
    } else {
        adc1_calibrate(Adc1_Chan, 0, 0); 
    }
}

int LUX_K::GetR(float &R)
{   int rc = 1, rc0, mode_new, i, j; 
    float r, RR, Ra,Rb;
    R = -1.f;
    
    SetMode(pinmode, attmode);
    delay(1);
    
    for(j=0; j<4;j++)
    {  rc0 = ReadR(r);
       if(rc0)
            break;
        mode_new = pinmode;
        if(r > R_Divider[0])
        {   mode_new = 0;
        } else if(r > R_Divider[1]) {
            Ra = (R_Divider[0]*0.6 + R_Divider[1]* 0.4) * 0.5;
            Rb = (R_Divider[0]*0.4 + R_Divider[1]* 0.6) * 0.5;
//    Serial.printf("1 r %g Ra %g Rb %g\n",r,Ra, Rb);
            if(r > Ra)
                mode_new = 0;
            else if(r < Rb)
                mode_new = 1;
        } else if(r > R_Divider[2]) {

            Ra = (R_Divider[1]*0.6 + R_Divider[2]* 0.4) * 0.5;
            Rb = (R_Divider[1]*0.4 + R_Divider[2]* 0.6) * 0.5;
//    Serial.printf("2 r %g Ra %g Rb %g\n",r,Ra, Rb);

            if(r > Ra)
                mode_new = 1;
            else if(r < Rb)
                mode_new = 2;
        } else if(r > R_Divider[3]) {
            Ra = (R_Divider[2]*0.6 + R_Divider[3]* 0.4) * 0.5;
            Rb = (R_Divider[2]*0.4 + R_Divider[3]* 0.6) * 0.5;
    //Serial.printf("3 r %g Ra %g Rb %g\n",r,Ra, Rb);
            if(r > Ra)
                mode_new = 2;
            else if(r < Rb)
                mode_new = 3;            
        } else {
            mode_new = 3;
        }

        if(mode_new != pinmode)
        {   SetMode(mode_new, attmode);
            delay(1);
        } else {
            break;
        }
    }

    if(rc0 == 0)
    {
        RR = 0.f;
        for(i=0;i<16;i++)
        {   rc0 = ReadR(r);
            if(rc0) 
                break;
            RR += r;
        }
        if(rc0 == 0)
        {   R = RR/16.f;
            rc = 0;
        }        
    }
    return rc*KxL;
}

int LUX_K::ReadR(float &R)
{   int rc = 1;
    int i, var, mv, attmode_new;

    for(i=0; i < 3; i++)
    {
        var = get_adc1(Adc1_Chan);

        if(attmode == 0)
        {   mv = Get_adc1_mv(var, 3);
        } else {
            mv = Get_adc1_mv(var, 0);
        }

        attmode_new = attmode;
        if( mv < 500)
        {   attmode_new = 1;
        } else if (attmode == 1 && mv > 1000)  {
            attmode_new = 0;
        }
        if(attmode_new == attmode)
        {   rc = 0;
            break;
        } else if(i < 2) {
            attmode = attmode_new;
            if(attmode == 0)
            {   adc1_calibrate(Adc1_Chan, 0, 3); 
            } else {
                adc1_calibrate(Adc1_Chan, 0, 0); 
            }
            delay(1);
        }
    }
    R = -1.f;
    if(rc == 0)
    {   float r0 = -1.f;
        if(mv > 0)
            r0 = float(3300 - mv)/float(mv) * R_Divider[pinmode]; 
        if(r0 > 0)
            R = r0;
    }

    return rc;
}

float LUX_K::GetLux(float R)
{   float x, y, lux;
     if(R <= 0.f)
        return -1.f;
    x = log10f(1.f/R);
    y = Calibr[0] * x + Calibr[1];
    lux = pow10f(y);
    lux *=KxL;
#if defined(DEBUG_LUX_K)
    Serial.printf("lux=%.2f", lux);
#endif
    return lux;
}

float LUX_K::GetLux3(float R)
{   float x, y, lux;
     if(R <= 0.f)
        return -1.f;
    x = log10f(1.f/R);
    y = (Calibr3[0] * x + Calibr[1]) * x + Calibr[2];
    lux = pow10f(y);
    return lux;
}

#endif