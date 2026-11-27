#include "Config.h"
#if defined(IF_TIMER_RELAY)
#include <LFsaAppl.h>
#include <PubSubClient.h>
#include "FTimerRelay.h"
extern bool led1State, led2State, led3State;

FTimerRelay::FTimerRelay(String strN):LFsaAppl(strN) { 
    lastUpdateOn = millis();
}

void FTimerRelay::run() { y1(); }
// Чтение температуры и влажности AMT1001
void FTimerRelay::y1()
{
#if defined(IF_DEBUG_TIMER_RELAY)
    if (bStart != bOldStart) {
        Serial.printf("%s(bStart) = %d\n", StrName.c_str(), bStart);
        bOldStart = bStart;
    }
#endif    
    curTime = millis();
    if (nState == 0 && bStart) { 
        lastUpdateOn = millis(); nTmpState = 1; 
        if (StrName == "TimerRelay1") { led1State = true;  }
        if (StrName == "TimerRelay2") { led2State = true; }
        bIfStopRelay = false;
    }
    if (nState == 1 && bStart) {
        if (curTime - lastUpdateOn > nTimerOn*1000*60) {  // Обновляем каждые 10 мсекунд
            lastUpdateOn = millis();
            #if defined(IF_DEBUG_TIMER_RELAY)
            Serial.println(StrName + "-OFF");
            #endif
            nTmpState = 2;
            if (StrName == "TimerRelay1") { led1State = false; }
            if (StrName == "TimerRelay2") { led2State = false; }
        }
    }
    if (nState == 2 && bStart) {
        if (curTime - lastUpdateOn > nTimerOff*1000*60) {  // Обновляем каждые 10 мсекунд
            lastUpdateOn = millis();
            #if defined(IF_DEBUG_TIMER_RELAY)
            Serial.println(StrName + "-ON");
            #endif
            nTmpState = 1;
            if (StrName == "TimerRelay1") { led1State = true; }
            if (StrName == "TimerRelay2") { led2State = true; }
        }
    }
    if (!bStart) { nTmpState = 0; 
        if (StrName == "TimerRelay1") { 
            if (!bIfStopRelay) { led1State = false; }
        }
        if (StrName == "TimerRelay2") { 
            if (!bIfStopRelay) { led2State = false; }
        }
        bIfStopRelay = true;
    }
    if (nTmpState != nState) { nState = nTmpState; }
}
#endif