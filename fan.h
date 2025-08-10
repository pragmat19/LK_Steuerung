#ifndef FAN_H
#define FAN_H

#include "meas.h"
#include "statemachine.h"

class Fan
{
private:
    boolean  fanstate;
    int      fanspeed;   
    u8       fanAnalogV;
    u8       fanstep;  
    u8       manfanspeed;

    // Reglerparameter      
    float    PropP;
    float    VxTP;
    float    UKP; 
    
    
public:
             Fan();         
    void     DrehzahlSetzen(E_lueftenState StateLueften, BaseMeas *measd);
    int      DrehzahlRegeln(BaseMeas *measd);
    void     ManDrehzahlSetzen(int percentage);
    boolean  getFState();
    int      getFanspeed();
    void     setState(E_lueftenState state);
    void     setFanspeed(int fnspd);
};

#endif
