#ifndef TIMERRELAY_H
#define TIMERRELAY_H
#include "Config.h"
#if defined(IF_TIMER_RELAY)
#include <LFsaAppl.h>
class FTimerRelay:public LFsaAppl 
{
public:
    FTimerRelay(String strN);
    ~FTimerRelay() {};
    void run();
    void y1();

    int     nTimerOn{1000};
    int     nTimerOff{1000};
    bool    bStart{false};
protected:    
    unsigned long lastUpdateOn;
    unsigned long curTime;
    bool    bOldStart{false};
    bool    bIfStopRelay{false};
};
#endif
#endif