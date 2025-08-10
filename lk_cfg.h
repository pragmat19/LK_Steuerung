#ifndef LKCFG_H
#define LKGFG_H 

// #define MOTOR_RELAIS_PIN 42
// #define MOTOR_PWM_PIN    44

// #define KL_RICHTG_PIN 53 //52
// #define KL_12V_PIN 52    //53

class LkCfg
{
  public:
    // PIN Assignment ARDUINO Mega 2560
    static const int PowerLedPin = 22;
    static const int StartupLedPin = 23;
    static const int EthErrLedPin = 24;
    static const int MeasLedPin =25;
    static const int KellerLueftLedPin = 26;
    static const int LueftAnlaufLedPin = 27;
    static const int MeasureVccLedPin = 38;

    static const int MotorRelaisPin = 42;
    static const int MotorPWMPin = 13;   // war 44;
    
    static const int KlRichtungPIN = 53;
    static const int Kl12vPin = 48;

};

#endif // _lk_config__
