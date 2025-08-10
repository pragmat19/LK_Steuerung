#include "meas.h"
#include "testmeas.h"

TestMeas::TestMeas()
{
   testcaseID = 0;
   teststep = 0;
};

void TestMeas::setTestcase(int testcase)
{
  testcaseID=testcase;
  teststep = 0;
  // Serial.println("set Testcase:  ");
  // Serial.print("SWTest:  ");
  // Serial.println(testcaseID);
};

// BaseMeas* TestMeas::tempdata()
// {
//   return this;
// };

void TestMeas::completeMeas()
{
  digitalWrite(LkCfg::MeasLedPin,HIGH);
  digitalWrite(LkCfg::MeasureVccLedPin,HIGH);
  
  DS3231 rtc(SDA, SCL);
  rtc.begin(); // Initialize the rtc object
  
  digitalWrite(LkCfg::MeasLedPin,HIGH);
  RealTime = rtc.getTime();
  strcpy(measTime,rtc.getTimeStr()); 
  strcpy(measDate,rtc.getDateStr());
  // bei Test: Jahreszahl durch 2001 ersetzen
  measDate[6]='2';
  measDate[7]='0';
  measDate[8]='0';
  measDate[9]='5';
  // Jahreszahl -20
  // Jahreszahl ersetzen
  
  // Serial.print("RTC Test : ");
  // Serial.print(measDate);
  // Serial.print("   ");
  // Serial.println(rtc.getTimeStr());

  switch(testcaseID)
  {
    case 1:
    {
      TestKlappe();    
    }
    break;

    case 2:
    {
      TestNachtlueften();    
    }
    break;

    case 3:
    {
      TestKellerHeizen();    
    }
    break;
  }

  digitalWrite(LkCfg::MeasureVccLedPin,LOW);
  digitalWrite(LkCfg::MeasLedPin,LOW);
  teststep++;

  // Serial.print("Aussen      ");
  // Serial.print(tempAussen);
  // Serial.print(" °C ");
  // Serial.print(humidityAussen);
  // Serial.println(" % rH ");

  // Serial.print("Keller      ");
  // Serial.print(tempKeller);
  // Serial.print(" °C ");
  // Serial.print(humidityKeller);
  // Serial.println(" % rH ");

  // Serial.print("LK_West     ");
  // Serial.print(tempLKWest);
  // Serial.println(" °C ");
  
  // Serial.print("LK_Sued     ");
  // Serial.print(tempLKSued);
  // Serial.println(" °C ");
  
  // Serial.print("LK_Sys Aus  ");
  // Serial.print(tempLKAusgang);
  // Serial.println(" °C ");
  
  // Serial.print("Keller Ausg ");
  // Serial.print(tempKellerAusgang);
  // Serial.println(" °C ");
  // Serial.println();  

  //energieBerechnen();
  absHumidityKeller=absoluteFeuchte(humidityKeller,tempKeller);
  absHumidityAussen=absoluteFeuchte(humidityAussen,tempAussen);
  
}; 

void TestMeas::TestKlappe()
{
  // Serial.println("Test Klappe: ");
  // Serial.print("SWTest: Step: ");
  // Serial.println(teststep);
   
  if (teststep < 20)
  {
    // Aussen kalt, LK Heiss 
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 60;
    tempLKWest = 18;
    tempLKSued = 53;
    tempLKAusgang = 48;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 20) && (teststep < 40))
  {
    // Aussen kalt, LK Kalt
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 60;
    tempLKWest = 8;
    tempLKSued = 8;
    tempLKAusgang = 8;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 40) && (teststep < 60))
  {
    // Aussen kalt, LK Heiss 
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 60;
    tempLKWest = 18;
    tempLKSued = 53;
    tempLKAusgang = 48;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 60) && (teststep < 80))
  {
    // Aussen kalt, LK Kalt
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 60;
    tempLKWest = 8;
    tempLKSued = 8;
    tempLKAusgang = 8;
    tempKellerAusgang = 17;
  } 
};

void TestMeas::TestNachtlueften()
{
    // Serial.println("Test Nachtlueften: ");
  // Serial.print("SWTest: Step: ");
  // Serial.println(teststep);
  if (teststep < 20)
  {
    // maxtemperatur des Tages setzen
    RealTime.hour = 22; 
    tempAussen = 25;
    humidityAussen = 68;
    tempKeller = 22;
    humidityKeller = 63;
    tempLKWest = 16;
    tempLKSued = 16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  }  
  if ((teststep >= 20) && (teststep < 40))
  {
    // Aussen kalt, LK Kalt, Keller Warm -> Klappe auf + Nachtkühlen
    RealTime.hour = 22; 
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 22;
    humidityKeller = 63;
    tempLKWest = 16;
    tempLKSued = 16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 40) && (teststep < 60))
  {
    // Aussen warm, LK warm -> Klappe zu, kein Nachtkühlen
    RealTime.hour = 23;
    tempAussen = 23;
    humidityAussen = 68;
    tempKeller = 19;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued = 23;
    tempLKAusgang = 23;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 60) && (teststep < 80))
  {
    // Aussen kalt, LK Kalt -> Klappe zu, kein Nachtkühlen
    tempAussenMax=-2;
    RealTime.hour = 22; 
    tempAussen = -10;
    humidityAussen = 99;
    tempKeller = 22;
    humidityKeller = 63;
    tempLKWest = 16;
    tempLKSued = 16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 80) && (teststep < 100))
  {
    // Aussen kühl, LK kalt , Keller warm -> Klappe auf, Nachtkühlen 
    RealTime.hour = 22; 
    tempAussen = 17;
    humidityAussen = 70;
    tempKeller = 22;
    humidityKeller = 60;
    tempLKWest = 18;
    tempLKSued = 18;
    tempLKAusgang = 18;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 100) && (teststep < 120))
  {
    // Aussen Warm, LK Warm , Keller Kalt -> Klappe zu kein Nachtkühlen
    RealTime.hour = 22; 
    tempAussen = 25;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 60;
    tempLKWest = 20;
    tempLKSued = 22;
    tempLKAusgang = 20;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 120) && (teststep < 140))
  {
    // Aussen warm, LK Warm , Keller Kalt -> Klappe auf + Nachtkühlen
    tempAussenMax=29;
    RealTime.hour = 22; 
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 60;
    tempLKWest = 20;
    tempLKSued = 22;
    tempLKAusgang = 20;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 140) && (teststep < 160))
  {
    // Aussen warm, LK Warm , Keller Kalt -> Klappe zu, kein Nachtkühlen
    RealTime.hour = 2; 
    tempAussen = -5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 60;
    tempLKWest = 20;
    tempLKSued = 22;
    tempLKAusgang = 20;
    tempKellerAusgang = 17;
  } 
};

void TestMeas::TestKellerHeizen()
{
  // Serial.println("Test Keller Heizen: ");
  // Serial.print("SWTest: Step: ");
  // Serial.println(teststep);
  if (teststep < 10)
  {
    // ausgangstemperatur morgens 
    RealTime.hour = 8; 
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 63;
    tempLKWest = 16;
    tempLKSued = 16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  }  
  if ((teststep >= 10) && (teststep < 30))
  {
    // Aussen kalt, LK Kalt, Keller Warm -> Klappe zu / nichts tun 
    tempAussen = 5;
    humidityAussen = 68;
    tempKeller = 17;
    humidityKeller = 63;
    tempLKWest = 16;
    tempLKSued = 16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 30) && (teststep < 50))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued = 23;
    tempLKAusgang = 23;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 50) && (teststep < 70))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued = 33;
    tempLKAusgang = 30;
    tempKellerAusgang = 17;
  }
  if ((teststep >= 70) && (teststep < 80))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued = 53;
    tempLKAusgang = 48;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 80) && (teststep < 90))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued = 73;
    tempLKAusgang = 65;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 90) && (teststep < 100))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued =20;
    tempLKAusgang = 20;
    tempKellerAusgang = 17;
  } 
  if ((teststep >=100) && (teststep < 110))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued =16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 110) && (teststep < 120))
  {
    // Aussen kühl, LK kalt , Keller warm -> Klappe auf, 
    humidityAussen = 70;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 18;
    tempLKSued = 29;
    tempLKAusgang = 29;
    tempKellerAusgang = 17;
  } 
  if ((teststep >=120) && (teststep < 130))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued =16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  } 
  if ((teststep >= 130) && (teststep < 140))
  {
    // Aussen kühl, LK kalt , Keller warm -> Klappe auf, 
    humidityAussen = 70;
    tempKeller = 22;
    humidityKeller = 60;
    tempLKWest = 18;
    tempLKSued = 29;
    tempLKAusgang = 29;
    tempKellerAusgang = 17;
  }
  if ((teststep >=140) && (teststep < 150))
  {
    // Aussen kalt, LK wäemer, Keller Warm -> Klappe auf, Heizen 
    tempAussen = 6;
    humidityAussen = 68;
    tempKeller = 16;
    humidityKeller = 60;
    tempLKWest = 23;
    tempLKSued =16;
    tempLKAusgang = 16;
    tempKellerAusgang = 17;
  } 
};
