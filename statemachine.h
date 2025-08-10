#ifndef STATEMACHINE_H
#define STATEMACHINE_H

#include "meas.h"
#include <DS3231.h>

typedef enum 
{ 
  EL_AUS, 
  EL_ANLAUF,
  EL_KELLER,
  EL_NACHTKUEHLEN,
  EL_LWP,
  EL_MANUAL,
  EL_AUS_T
} E_lueftenState;

class StateMachine
{
private:
    const int kollHyst = 3.0;
    const float tempMinNachtkuehl = 15.0;
    
    E_lueftenState StateLueften;
    E_lueftenState StateLueftenOld;
    
    const float Koll_Hyst = 3.0;   // Einschalthysterese für Kollektoren
    int anlaufzaehler;

    unsigned long Betriebszeit_AUS;
    unsigned long Betriebszeit_EIN;
    unsigned long Betriebszeit_NACHTK;
    unsigned long Betriebszeit_LWP;
    unsigned long Betriebszeit_MAN;
    
public:
                   StateMachine(); 
    E_lueftenState ZustandLueften(BaseMeas *SMea);
    
    E_lueftenState getState();
    void setState(E_lueftenState in);
    
    void  resetRuntime();
    void  addRuntime(unsigned long difftime);
    float getRuntimeAUS();
    float getRuntimeEIN();
    float getRuntimeNACHTK();
    float getRuntimeLWP();
    float getRuntimeMAN();
    
};


#endif
