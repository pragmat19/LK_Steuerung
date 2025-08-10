#include "fan.h"

Fan::Fan()
{
  fanstate=false;
  fanspeed=0;
  fanstep=1;
};

void Fan::ManDrehzahlSetzen(int percentage)
{
  manfanspeed = u8(percentage);
}

void Fan::DrehzahlSetzen(E_lueftenState StateLueften, BaseMeas *measd)
{
  switch (StateLueften)
  {
     case EL_AUS:
     case EL_AUS_T:
     {
      // Serial.println("EL_AUS");
      // Motorrelais ausschalten    
      digitalWrite(LkCfg::MotorRelaisPin,LOW);
      // Motordrehzahl auf 0 setzen
      analogWrite(LkCfg::MotorPWMPin,255);
     }; 
     break;
  
     case EL_ANLAUF:
     case EL_KELLER:
     {
       int percentage;
       // Motordrehzahl regeln
       // Serial.println("EL_ANLAUF / EL_KELLER");
       // Regelalgo aufrufen
       percentage = DrehzahlRegeln(measd);
       // Serial.print("Drehzahlwert: [%] ");
       // Serial.println(percentage);
       // Serial.println(fanspeed);
       setFanspeed(percentage);
     };
     break;
  
     case EL_NACHTKUEHLEN:
     case EL_LWP:
     {
        // Motorrelais einschalten
        // Motordrehzahl auf 60% setzen
        setFanspeed(60);
        
        
     };
     break;
     
     case EL_MANUAL:
     {
        // Serial.println("EL_MANUAL"); 
        // Motorrelais einschalten
        digitalWrite(LkCfg::MotorRelaisPin,HIGH);
        // Motordrehzahl auf empfangenen Wert setzen
        analogWrite(LkCfg::MotorPWMPin,1);
        setFanspeed(manfanspeed);
     };
     break;
  }; 
};

int Fan::DrehzahlRegeln(BaseMeas *measd)
{
  float deltaT;
  int retval;
  // Drehzahlregler 
  // Eingang:  
  //    Temperatur Systemausgang LK 
  //    Temperatur Keller
  // Gewünschte Regeldifferenz: 2K oder höher
  // Ausgang : Drehzahlstellgröße Ausgang Lüfterdrehzahl
  // Serial.println("Drehzahl regeln: ");
  deltaT = measd->getTempLKAusgang()-measd->getTempKeller();
  // Serial.print("  delta T : ");
  // Serial.println(deltaT);
  
  if ((deltaT > 10) && (fanstep==1)) 
  {
    fanstep=2;
    // Serial.println("Switch: Fanstep 1->2");
  }
  if ((deltaT > 10) && (fanstep==2))
  {
    fanstep=3;
    // Serial.println("Switch: Fanstep 2->3");
  }

  if ((deltaT < 5) && (fanstep==3))
  {
    fanstep=2;
    // Serial.println("Switch: Fanstep 3->2");
  }

  if ((deltaT < 5) && (fanstep==2))
  {
    fanstep=1;
    // Serial.println("Switch: Fanstep 2->1");
  }

  switch (fanstep)
  {
    case 1:
     // Serial.println("Switch: Fanstep 1");
     retval= 30; // 30% Lüfterleistung
     break;

    case 2:
     // Serial.println("Switch: Fanstep 2");
     retval= 65; // 65% Lüfterleistung
     break;

    case 3:
     // Serial.println("Switch: Fanstep 3");
     retval= 80; // 80% Lüfterleistung
     break;  
  }
  // setFanspeed(retval);
  return retval;
  // UKP = UKP + (PropP* deltaT + (PropP*VxTP)*deltaT);
};



boolean Fan::getFState()
{
  return fanstate;  
};

int Fan::getFanspeed()
{
  return fanspeed;
};

void Fan::setState(E_lueftenState state)
{
  fanstate=state;
};

void Fan::setFanspeed(int fnspd)
{
  // Serial.print("Set Fanspeed input: ");
  // Serial.println(fnspd);

  if (0==fnspd)
  {
    // 230V ausschalten
    // PWM zurücksetzen
    fanspeed=0;
    fanAnalogV=255;
    digitalWrite(LkCfg::MotorRelaisPin,LOW);
    analogWrite(LkCfg::MotorPWMPin,fanAnalogV);
  }
  
  if ((fnspd < 101)&&(fnspd > 0))
  { 
    fanspeed=fnspd;
    fanAnalogV =((100-fnspd)*255)/100;
    // 230V einschalten
    // PWM setzen
    digitalWrite(LkCfg::MotorRelaisPin,HIGH);
    analogWrite(LkCfg::MotorPWMPin,fanAnalogV);
  }
  else
  { 
    if (fnspd <0) 
      { 
        fanspeed=0; 
        fanAnalogV=255;
        digitalWrite(LkCfg::MotorRelaisPin,LOW);
        analogWrite(LkCfg::MotorPWMPin,255);
      };
    if (fnspd>100)
      {
        fanspeed=100;
        fanAnalogV=0;
        // 230V einschalten
        // PWM auf max setzen 
        digitalWrite(LkCfg::MotorRelaisPin,LOW);
        analogWrite(LkCfg::MotorPWMPin,0);
      };
  }

  // Serial.print("Set Fanspeed set value: ");
  // Serial.println(fanspeed);
  // Serial.print("Analog Value: ");
  // Serial.println(fanAnalogV);
};
