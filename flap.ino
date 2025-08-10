#include "flap.h"

#define KL_BYPASS 0
#define KL_KELLER 1


 
Klappe::Klappe()
{
   StatusKlappe = EK_Undef;
   StatusKlappeOld = EK_Undef; 

   MoveTimer=0;
   counterT0=0;
   counterT1=0;
   counterT2=0;
   counterT3=0;
   counterT4=0;
}

E_statusKlappe Klappe::getState()
{
  return StatusKlappe;
};

void Klappe::setKlappe(int zustand)
{
};

void Klappe::Zustand_Klappe(E_lueftenState StateLueften)
{
  // Nach dem Einschalten dafür sorgen, das in die richtige Stellung gefahren wird ( entsprechend Vorgabe aus Programm)
  if (StatusKlappe == EK_Undef)
  {
    // Serial.println("Klappe: undef");
    if ((StateLueften == EL_ANLAUF) || (StateLueften == EL_KELLER) || (StateLueften == EL_NACHTKUEHLEN))
    {
       KLStateLueftenOld = EL_AUS;
       // Serial.println("Klappe: EL_AUS");
    }
    if ((StateLueften == EL_AUS) || (StateLueften == EL_LWP) )
    {
       KLStateLueftenOld = EL_KELLER;
       // Serial.println("Klappe: EL_KELLER");
    }
  }

  if ((StateLueften != KLStateLueftenOld) || (( StatusKlappe != EK_Bypass ) && ( StatusKlappe != EK_Keller )))
  {
    switch (StatusKlappe)
    {
      case EK_Undef:
      {
        if ((StateLueften == EL_AUS) || (StateLueften == EL_LWP) )
        {
          // Richtungssignal einschalten
          StatusKlappe=EK_Bypass_SigT0;
        }
      
        if ((StateLueften == EL_ANLAUF) || (StateLueften == EL_KELLER) || (StateLueften == EL_NACHTKUEHLEN))
        {
          // Richtungssignal einschalten
          StatusKlappe=EK_Keller_SigT0;
        }
        // Serial.println("Klappe State: EK_Undef");  
      }
      break;
      
      case EK_Bypass_SigT0:
      {
        // 12V einschalten
        // T1 warten T1 = 4 Zyklen
        counterT1=0;
        StatusKlappe=EK_Bypass_12V; 
        // Serial.println("Klappe State: EK_Bypass_SigT0 ");
      }
      break;
      
      case EK_Bypass_12V:
      {
        counterT1++;
        if (counterT1 >=3)
        {
          // 12V abschalten
          counterT3 = 0;
          // Nachlaufzeit Richtungssignal 
          StatusKlappe=EK_Bypass_SigNL;
        }
        // Serial.println("Klappe State: EK_Bypass_12V");
      }
      break;  
    
      case EK_Bypass_SigNL:
      {
        counterT3++;
        if (counterT3 >=3)
        {
          // Nachlaufzeit Richtungssignal abschalten
          StatusKlappe=EK_Bypass;
          counterT3=0;
        }
        // Serial.println("Klappe State: EK_Bypass_SigNL");
      }
      break;  
    
      case EK_Bypass:
      {
        if ((StateLueften == EL_ANLAUF) || (StateLueften == EL_KELLER) || (StateLueften == EL_NACHTKUEHLEN))
        {
          StatusKlappe=EK_Keller_SigT0;
        }
        // Serial.println("Klappe State: EK_Bypass");
      } 
      break;  
    
      case EK_Keller_SigT0:
      {
        // 12V einschalten
        // T2 warten T2 = 4 Zyklen
        counterT2=0;
        StatusKlappe=EK_Keller_12V; 
        // Serial.println("Klappe State: EK_Keller_SigT0");
      }
      break;
    
      case EK_Keller_12V:
      {
        counterT2++;
        if (counterT2 >=3)
        {
          // 12V abschalten
          counterT2 = 0;
          // Nachlaufzeit Richtungssignal 
          StatusKlappe=EK_Keller_SigNL;
        }
        // Serial.println("Klappe State: EK_Keller_12V");
      }
      break;  
    
      case EK_Keller_SigNL:
      {
        counterT4++;
        if (counterT4 >=3)
        {
          // Nachlaufzeit Richtungssignal abschalten
          counterT4 = 0;
          StatusKlappe=EK_Keller;
        }
        // Serial.println("Klappe State: EK_Keller_SigNL");
      }
      break;  
    
      case EK_Keller:
      {
        // Serial.println("Klappe State: EK_Keller");
        if ((StateLueften == EL_AUS) || (StateLueften == EL_LWP) )
        {
          // Richtungssignal einschalten
          StatusKlappe=EK_Bypass_SigT0;
        }  
      }
      break;
    }
    KLStateLueftenOld = StateLueften;
  }    
  // Serial.print("Exit Klappe State: ");
  switch (StatusKlappe)
  {
    case EK_Undef:
    {
      // Serial.println("EK_Undef");
      digitalWrite(LkCfg::Kl12vPin, LOW);
    }
    break;
    case EK_Bypass_SigT0:
    {
      // Serial.println("EK_Bypass_SigT0");
      digitalWrite(LkCfg::Kl12vPin, LOW);
      digitalWrite(LkCfg::KlRichtungPIN,KL_BYPASS);
    }
    break;
    case EK_Bypass_12V:
    {
      // Serial.println("EK_Bypass_12V");
      digitalWrite(LkCfg::Kl12vPin, HIGH);
      digitalWrite(LkCfg::KlRichtungPIN,KL_BYPASS);
    }
    break;
    case EK_Bypass_SigNL:
    {
      // Serial.println("EK_Bypass_SigNL");
      digitalWrite(LkCfg::Kl12vPin, LOW);
      digitalWrite(LkCfg::KlRichtungPIN,KL_BYPASS);
    }
    break;
    case EK_Bypass:
    {
      // Serial.println("EK_Bypass");
      digitalWrite(LkCfg::Kl12vPin, LOW);
      digitalWrite(LkCfg::KlRichtungPIN,0);
    }
    break;
    case EK_Keller_SigT0:
    {
      // Serial.println("EK_Keller_SigT0");
      digitalWrite(LkCfg::Kl12vPin, LOW);
      digitalWrite(LkCfg::KlRichtungPIN,KL_KELLER);
    }
    break;
    case EK_Keller_12V:
    {
      // Serial.println("EK_Keller_12V");
      digitalWrite(LkCfg::Kl12vPin, HIGH);
      digitalWrite(LkCfg::KlRichtungPIN,KL_KELLER);
    }
    break;
    case EK_Keller_SigNL:
    {
      // Serial.println("EK_Keller_SigNL");
      digitalWrite(LkCfg::Kl12vPin, LOW);
      digitalWrite(LkCfg::KlRichtungPIN,KL_KELLER);
    }
    break;
    case EK_Keller:
    {
      // Serial.println("EK_Keller");
      digitalWrite(LkCfg::Kl12vPin,LOW);
      digitalWrite(LkCfg::KlRichtungPIN,0);
    }
  }
}
