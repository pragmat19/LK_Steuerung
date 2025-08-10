#include <DS3231.h>

StateMachine::StateMachine()
{
   StateLueften = EL_AUS; 
   StateLueftenOld = EL_AUS;
};

E_lueftenState StateMachine::getState()
{
  return StateLueften;
};

void StateMachine::setState(E_lueftenState in)
{
  StateLueften = in;
};

void StateMachine::resetRuntime()
{
  Betriebszeit_AUS=0;
  Betriebszeit_EIN=0;
  Betriebszeit_NACHTK=0;
  Betriebszeit_LWP=0;
  Betriebszeit_MAN=0;
};

void StateMachine::addRuntime(unsigned long difftime)
{
 switch (StateLueften) 
  {
     case EL_AUS: 
     case EL_AUS_T: 
        Betriebszeit_AUS+=difftime;
        break;
     case EL_ANLAUF: 
     case EL_KELLER: 
        Betriebszeit_EIN+=difftime;
        break;
     case EL_NACHTKUEHLEN: 
        Betriebszeit_NACHTK+=difftime;
        break;   
     case EL_MANUAL:
        Betriebszeit_MAN+=difftime;
        break;
  }  

  // Serial.print(" Betriebszeit_AUS    [min] : ");
  // Serial.println(Betriebszeit_AUS/60000);
  // Serial.print(" Betriebszeit_EIN    [min] : ");
  // Serial.println(Betriebszeit_EIN/60000);
  // Serial.print(" Betriebszeit_NACHTK [min] : ");
  // Serial.println(Betriebszeit_NACHTK/60000);
  // Serial.print(" Betriebszeit_LWP    [min] : ");
  // Serial.println(Betriebszeit_LWP/60000);
  // Serial.print(" Betriebszeit_MAN    [min] : ");
  // Serial.println(Betriebszeit_MAN/60000);
};

float StateMachine::getRuntimeAUS()
{
  float f=Betriebszeit_AUS;
  f=f/3600000;
  // Serial.print("BZ AUS: ");
  // Serial.println(f);
  return f;
};

float StateMachine::getRuntimeEIN()
{
  float f= Betriebszeit_EIN;
  f=f/3600000;
  // Serial.print("BZ EIN ");
  // Serial.println(f);
  return f;
};

float StateMachine::getRuntimeNACHTK()
{
  float f= Betriebszeit_NACHTK;
  f=f/3600000;
  return f;
};

float StateMachine::getRuntimeLWP()
{
  float f= Betriebszeit_LWP;
  f=f/3600000;
  return f;
};

float StateMachine::getRuntimeMAN()
{
  float f = Betriebszeit_MAN;
  f=f/3600000;
  return f;
};

E_lueftenState StateMachine::ZustandLueften(BaseMeas *SMea)
{
  float Temp_Aussen = SMea->getTempAussen();
  float Temp_Aussen_max = SMea->getTempAussenMax();
  
  float getTempAussenMin = SMea->getTempAussenMin();;
  float AbsFeuchteAussen = SMea->getAbsHumidityAussen();
  float FeuchteAussen = SMea->getHumidityAussen();
  
  float Temp_Keller = SMea->getTempKeller();
  float FeuchteKeller = SMea->getHumidityKeller();
  float AbsFeuchteKeller = SMea->getAbsHumidityKeller();
  float Temp_LK_Sued = SMea->getTempLKSued();
  float Temp_LK_West = SMea->getTempLKWest();
  float Temp_LK_Ausgang = SMea->getTempLKAusgang();

  Time GTime = SMea->getTimeS();
  /*  
  
  float getAbsHumidityAussen();    
  float  = SMea->getAbsHumidityKeller();
  float  = SMea->getTempKellerAusgang();
  */
  // Todo Einschaltstatus vorsehen
  switch (StateLueften)
  {
     case EL_AUS:
     {
       if (StateLueftenOld != StateLueften) 
       {
         // erstes mal nach umschalten
       }
       // Umschalten nach Anlauf
       
       if ((Temp_Keller < (Temp_LK_Sued-Koll_Hyst)) || (Temp_Keller < (Temp_LK_West-Koll_Hyst)))   {
          StateLueften=EL_ANLAUF;
          anlaufzaehler = 5;
       }

       if (Temp_Aussen > 24) {
          StateLueften=EL_AUS_T;
       }
       // Kühlen bei Nacht:  Temperatur und Feuchtigkeit aussen geringer als im Keller,
       // Tageshöchsttemperatur mindestens 24°C, Kellertemperatur mindestens 19°C, Außentemepratur nicht geringer als 5°C  

       // Serial.print("Temp_Aussen_max: "); 
       // Serial.println(Temp_Aussen_max);

       // Nachtkühlen nur von Mai bis August zulassen, dann nicht mehr.
       
       if ((Temp_Aussen < Temp_Keller) && (AbsFeuchteAussen < AbsFeuchteKeller) && (Temp_Keller > 19) && (Temp_Aussen_max > 24))
       {
          if (((GTime.hour >21) || (GTime.hour <9)) && ((GTime.mon>4)&&(GTime.mon<9)))
          {
            if (Temp_Aussen > tempMinNachtkuehl )
            { 
              StateLueften=EL_NACHTKUEHLEN;
              // Serial.println("EL_NACHTKUEHLEN EIN wegen Temp Aussen < Temp Keller / Feuchtigkeit  ");
            }
          }
       }
     }
     break;

     case EL_ANLAUF:
     {
       if (anlaufzaehler>0)
       {
        // Solange Anlaufverzögerung abläuft.
        anlaufzaehler--;
        
        // Lüfter auf niedrigster Stufe anlaufen lassen
        // Serial.print("EL_ANLAUF Anlaufzaehler : ");
        // Serial.println(anlaufzaehler);
       }
       else
       {
         if (Temp_Keller > Temp_LK_Ausgang) 
         {
              StateLueften=EL_AUS;
              // Serial.println("EL_AUS wegen Temp Keller > LK aus");
         }
         else 
         {
              StateLueften=EL_KELLER;
              // Serial.println("EL_KELLER wegen Temp Keller < LK aus");
         }
       }
     }
     break;

     case EL_KELLER:
     {
       if (Temp_Aussen > 24) 
       {
          StateLueften=EL_AUS_T;
          // Serial.println("EL_AUS wegen Temp Aussen > 24 ");
       }
       if (Temp_Keller > Temp_LK_Ausgang) 
       {
         StateLueften=EL_AUS;
         // Serial.println("EL_AUS wegen Temp Keller > Temp Ausgang ");
       }
     }
     break;

     case EL_NACHTKUEHLEN:
     {
       // Außentemperatur geringer als Kellertemperatur
       // Abs Feuchtigkeit außen geringer Abs Feuchtigkeit Keller
       if ((Temp_Aussen > Temp_Keller) || ((Temp_LK_Sued-2.0) > Temp_Keller) || ((Temp_LK_West-2.0) > Temp_Keller))
       {
          StateLueften=EL_AUS;
          // Serial.println("EL_NACHTKUEHLEN AUS wegen Temp Aussen > Temp Keller / Feuchtigkeit  ");
       }
       if (Temp_Aussen < tempMinNachtkuehl)
       {
        StateLueften=EL_AUS;
       }
       if (AbsFeuchteAussen > AbsFeuchteKeller)
       {
        StateLueften=EL_AUS;
       }
       // Ausschaltzeit vorsehen morgens
       // Ausschalttemperatur allgemein von 5 auf 12 Grad setzen
     }  
     break;

     case EL_MANUAL:
     {
        // Serial.println("EL_Manual ");
     }
     break;

     case EL_AUS_T:
     {
       // Abschaltung erfolgt, da Außentemperatur größer als 24 Grad
       // Rueckschalten zum normalen EL_AUS erst bei T_Aussen < 22 Grad
       
       if (Temp_Aussen < 22)
       {
          StateLueften=EL_AUS;
          // Serial.println("EL_AUS_T --> EL_AUS wegen Temp Aussen < 22Grad ");
       }
     }  
     break;
  } 
  if (StateLueftenOld = StateLueften)
  StateLueftenOld = StateLueften;
  
  // Serial.print("Status:   ");
  switch (StateLueften) 
  {
     case EL_AUS: 
     case EL_AUS_T:
        // Serial.println("EL_AUS");
        digitalWrite(LkCfg::KellerLueftLedPin,LOW);
        digitalWrite(LkCfg::LueftAnlaufLedPin,LOW);
        break;
     case EL_ANLAUF: 
        // Serial.println("EL_ANLAUF");
        digitalWrite(LkCfg::KellerLueftLedPin,LOW);
        digitalWrite(LkCfg::LueftAnlaufLedPin,HIGH);
        break;
     case EL_KELLER: 
        // Serial.println("EL_KELLER");
        digitalWrite(LkCfg::KellerLueftLedPin,HIGH);
        digitalWrite(LkCfg::LueftAnlaufLedPin,LOW);      
        break;
     case EL_NACHTKUEHLEN: 
        // Serial.println("EL_NACHTKUEHLEN");
        digitalWrite(LkCfg::KellerLueftLedPin,HIGH);
        digitalWrite(LkCfg::LueftAnlaufLedPin,HIGH);
        break;   
     case EL_MANUAL:
        // Serial.println("EL_MANUAL");
        // digitalWrite(LkCfg::KellerLueftLedPin,HIGH);
        // digitalWrite(LkCfg::LueftAnlaufLedPin,HIGH);
        break;
  }
  
  // Serial.print("Statusold: ");
  switch (StateLueftenOld) 
  {
     case EL_AUS: 
     case EL_AUS_T:
        // Serial.println("EL_AUS");
        break;
     case EL_ANLAUF: 
        // Serial.println("EL_ANLAUF");
        break;
     case EL_KELLER: 
        // Serial.println("EL_KELLER");
        break;     
  }
  
  return StateLueften;
}
