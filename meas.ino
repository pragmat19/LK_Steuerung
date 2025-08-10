 #include "meas.h"
// #include "lk_cfg.h"
#include "TroykaDHT.h" //DHT Bibliothek laden
#include <OneWire.h>
#include <DallasTemperature.h>

 

BaseMeas::BaseMeas()
{
  RealTime.hour=0;
};

BaseMeas* BaseMeas::tempdata()
{
   return this;
};

char *BaseMeas::getMTime()
{
  return measTime;
};

Time BaseMeas::getTimeS()
{
  return RealTime;
};

char *BaseMeas::getDate()
{
  return measDate;
};

int BaseMeas::getSecOfDay()
{
  int secsOfDay;
  DS3231 rtc(SDA, SCL);
  rtc.begin(); // Initialize the rtc object
  RealTime = rtc.getTime();
  secsOfDay = RealTime.hour*3600+RealTime.min*60+RealTime.sec;
  return secsOfDay;
};

void BaseMeas::completeMeas()
{
  DS3231 rtc(SDA, SCL);
  rtc.begin(); // Initialize the rtc object
  
  digitalWrite(LkCfg::MeasLedPin,HIGH);
  digitalWrite(LkCfg::MeasureVccLedPin,HIGH);
  DHT dht_aussen(S_TF_AUSSEN,DHTTYPE); 
  DHT dht_keller(S_TF_KELLER,DHTTYPE);
  unsigned long startmillis=millis();
  //delay(1000);
  //Serial.println("DS18B20 definieren: ");
  OneWire sens_LK_West(S_T_LK_W_PIN);   
  DallasTemperature Sensor_LK_West(&sens_LK_West);
  OneWire sens_LK_Sued(S_T_LK_S_PIN);
  DallasTemperature Sensor_LK_Sued(&sens_LK_Sued);
  OneWire sens_LK_Ausgang(S_T_LK_SYS_PIN);
  DallasTemperature Sensor_LK_Ausgang(&sens_LK_Ausgang);
  OneWire sens_Keller_Ausgang(S_T_KELLER_AUS_PIN);
  DallasTemperature Sensor_Keller_Ausgang(&sens_Keller_Ausgang);
  
  delay(500);
  #ifdef DEBUG_TIME
    unsigned long stop2millis = millis();
    Serial.print("MEAS DHT done stop2 duration: ");
    Serial.println(String(stop2millis-startmillis));
  #endif
  
  Sensor_LK_West.begin();
  Sensor_LK_West.setResolution(12);
  Sensor_LK_Sued.begin();
  Sensor_LK_Sued.setResolution(12);
  Sensor_Keller_Ausgang.begin();
  Sensor_Keller_Ausgang.setResolution(12);
  Sensor_LK_Ausgang.begin();
  Sensor_LK_Ausgang.setResolution(12);
 
  strcpy(measTime,rtc.getTimeStr());
  strcpy(measDate,rtc.getDateStr());
  // #ifdef 0
  RealTime = rtc.getTime();
  Serial.print("RTC: ");
  Serial.print(rtc.getDateStr());
  Serial.print("   ");
  Serial.println(rtc.getTimeStr());
  // #endif
  
  #ifdef DEBUG_TIME
    unsigned long stop3millis=millis();
    Serial.print("MEAS init done stop3 duration: ");
    Serial.println(String(stop3millis-startmillis));
  #endif
  
  // DS18B20 Sensoren
  // Temperatur Ausgang Kollektor West 
  Sensor_LK_West.requestTemperatures();
  tempLKWest = Sensor_LK_West.getTempCByIndex(0);  //sensor_LK_West.getTempC();
  int LKW_conn = Sensor_LK_West.getDeviceCount();
  
  #ifdef DEBUG_TIME
  Serial.print("Sensor West :");
  if ( LKW_conn ) 
  {
    Serial.println(" connected ");
  }
  else
  {
    Serial.println(" NOT connected ");
  }
  unsigned long stop5millis=millis();
  Serial.print("MEAS LKW done stop5 duration: ");
  Serial.println(String(stop5millis-startmillis));
  #endif
  
  // Temperatur Ausgang Kollektor Süd
  Sensor_LK_Sued.requestTemperatures();
  Serial.print(" Süd device count ");
  Serial.println(Sensor_LK_Sued.getDeviceCount());
  tempLKSued = Sensor_LK_Sued.getTempCByIndex(0);

  #ifdef DEBUG_TIME
  unsigned long stop6millis=millis();
  Serial.print("MEAS LKS done stop6 duration: ");
  Serial.println(String(stop6millis-startmillis));
  #endif 
  
  // Serial.println("DS18B20 Auslesen LK Sys ein: ");
  // Temperatur Ausgang LK-System
  Sensor_LK_Ausgang.requestTemperatures();
  tempLKAusgang = Sensor_LK_Ausgang.getTempCByIndex(0);
  
#ifdef DEBUG_TIME
  unsigned long stop7millis=millis();
  Serial.print("MEAS LKSE done stop7 duration: ");
  Serial.println(String(stop7millis-startmillis));
#endif 

  // Serial.println("DS18B20 Auslesen Keller: ");
  // Temperatur Ausgang Keller 
  Sensor_Keller_Ausgang.requestTemperatures();
  tempKellerAusgang = Sensor_Keller_Ausgang.getTempCByIndex(0);

#ifdef DEBUG_TIME
  unsigned long stop8millis=millis();
  Serial.print("MEAS LKA done stop8 duration: ");
  Serial.println(String(stop8millis-startmillis));
#endif
  // DHT Außentemperatur / Feuchtigkeit
  
  dht_aussen.read();
  DHTErr[0]=0;
  strcat(DHTErr,"DHTA_");
  switch(dht_aussen.getState()) {
    // read OK
    case DHT_OK:
      tempAussen = dht_aussen.getTemperatureC();
      humidityAussen = dht_aussen.getHumidity();
      absHumidityAussen = absoluteFeuchte(humidityAussen, tempAussen);
      strcat(DHTErr,"OK;");
      break;
    case DHT_ERROR_CHECKSUM:
      strcat(DHTErr,"CS;");
      // Serial.println("dht_aussen Checksum error");
      break;
    case DHT_ERROR_TIMEOUT:
      strcat(DHTErr,"TO;");
      // Serial.println("dht_aussen Time out error");
      break;
    case DHT_ERROR_NO_REPLY: 
      strcat(DHTErr,"NR;");
      // Serial.println("dht_aussen Sensor not connected");
      break;
  }
  if (tempAussen > tempAussenMax)
  {
     tempAussenMax = tempAussen;
  }
  // DHT Kellertemperatur / Feuchtigkeit
  
  // dht_keller.begin();
  dht_keller.read();
  strcat(DHTErr,"DHTK_");
  switch(dht_keller.getState()) {
    // read OK
    case DHT_OK:  
      tempKeller = dht_keller.getTemperatureC();
      humidityKeller = dht_keller.getHumidity();
      absHumidityKeller = absoluteFeuchte(humidityKeller, tempKeller);
      strcat(DHTErr,"OK;");
      break;
    case DHT_ERROR_CHECKSUM:
      strcat(DHTErr,"CS;");
      // Serial.println("dht_keller Checksum error");
      break;
    case DHT_ERROR_TIMEOUT:
      strcat(DHTErr,"TO;");
      // Serial.println("dht_keller Time out error");
      break;
    case DHT_ERROR_NO_REPLY:
      strcat(DHTErr,"NR;");
      // Serial.println("dht_keller Sensor not connected");
      break;
  } 
  Serial.print("DHT-Err: ");
  Serial.println(DHTErr);

  #ifdef DEBUG_TIME
  unsigned long stop4millis=millis();
  Serial.print("MEAS DHT done stop4 duration: ");
  Serial.println(String(stop4millis-startmillis));
  #endif
  
  #ifdef COMMENT
      Serial.print("Aussen      ");
      Serial.print(tempAussen);
      Serial.print(" °C ");
      Serial.print(humidityAussen);
      Serial.println(" % rH ");

      Serial.print("Keller      ");
      Serial.print(tempKeller);
      Serial.print(" °C ");
      Serial.print(humidityKeller);
      Serial.println(" % rH ");

      Serial.print("LK_West     ");
      Serial.print(tempLKWest);
      Serial.println(" °C ");
  
      Serial.print("LK_Sued     ");
      Serial.print(tempLKSued);
      Serial.println(" °C ");
  
      Serial.print("LK_Sys Aus  ");
      Serial.print(tempLKAusgang);
      Serial.println(" °C ");
  
      Serial.print("Keller Ausg ");
      Serial.print(tempKellerAusgang);
      Serial.println(" °C ");
      Serial.println();  
  #endif   
  
  absHumidityKeller=absoluteFeuchte(humidityKeller,tempKeller);
  absHumidityAussen=absoluteFeuchte(humidityAussen,tempAussen);
  digitalWrite(LkCfg::MeasureVccLedPin,LOW);
  digitalWrite(LkCfg::MeasLedPin,LOW);
  unsigned long stopmillis=millis();
  Serial.print("MEAS duration: ");
  Serial.println(String(stopmillis-startmillis));
};

float BaseMeas::absoluteFeuchte(float rh, float temp)
{
  // rh : relative feuchtigkeit in %
  // temp temperatur in °C

  float pd = (rh/100)/(461.51*(273+temp))*exp((17.62*temp)/(243,12+temp));
  // Serial.print("Temp: ");
  // Serial.print(temp);
  // Serial.print(" \t%rh: ");
  // Serial.print(rh);
  // Serial.print(" \tAbs Feuchte: ");
  // Serial.println(pd);
  return pd;
};

float BaseMeas::calcLMS(int rate)
{
  int x=0;
  float VoPerH;
  float a;
  float frate = float(rate);
  float interp[12][2] ={
    {0.0, 0.0},
    {10.0,41.7},
    {20.0,81.0},
    {30.0,87.1},
    {40.0,92.0},
    {50.0,106.8},
    {60.0,123.9},
    {70.0,138.7},
    {80.0,153.4},
    {90.0,168.1},
    {100.0,179.2},
    {320000.0,200.0}
  };

  Serial.print("calcLMS fanrate: ");
  
  if (rate > 100)
  {
    rate = 100;
  }
  
  // intervall finden
  for (x=0;x<11;x++) {
    if ( (rate >= interp[x][0]) && (rate < interp[x+1][0]))  break;
  }
  x++;
  Serial.print(" interpol slot: ");
  Serial.println(x);
  Serial.print(" interpol rate: ");
  Serial.println(rate);
  
  // Steigung berechnen
  a= (interp[x][1]-interp[x-1][1])/(interp[x][0]-interp[x-1][0]);
  Serial.print(" interpol steigung: ");
  Serial.println(a);
  
  // interpolieren
  VoPerH = a*(frate-interp[x][0])+interp[(x-1)][1];
  Serial.print(" interpol wert : ");
  Serial.println(VoPerH);
   
  Serial.print("calcLMS fanrate: ");
  //Serial.println(rate); 
  
  // Berechnen des Luftmassenstroms
  // mpunkt = rho * Vpunkt
  float rho = -0.004615*tempAussen+1.307025;
  
  // Massenstrom Luft 54m³/h = 0.0388 kg/s Annahme 15% Lüfterstufe
  // Massenstrom Luft  1m³/h = 0,000704 kg/s 
  // Massenstrom Luft   0m³/h = 0.0    kg/s          0% Lüfterstufe
  
  float Vpunkt = VoPerH/3600;
  float mpunkt = rho*Vpunkt;

  Serial.print("calcLMS Vpunkt: ");
  Serial.println(Vpunkt); 
  Serial.print("calcLMS rho: ");
  Serial.print(rho); 
  Serial.print("calcLMS mpunkt: ");
  Serial.print(mpunkt); 
  
  
  return mpunkt; 
};

void BaseMeas::energieBerechnen(unsigned long dtime, int fanspeed)
{ 
  // dtime ist das letzte Zeitintervall in Millisekunden 
  const float cLuft = 1005;  // Wärmekapazität der Luft J/(kg*K)
  float MassenStromLuft;  // Massenstrom kg/s entspr Stufe 0,5/h 54m³/h
  // ToDo: Massenstrom an Luftmenge und Zeitintervall anpassen
   
  if (RealTime.date != old_date) 
  {
    // mit dem Tageswechsel wird die Energiemenge pro tag zurückgesetzt
    qLkGes = 0;
    qKellerGes = 0;
    old_date = RealTime.date;
  }
  // Wenn Keller Lüften aktiv dann aus Luftstrom und Temperatur die eingelüftete Energie berechnen
  if ((StateLueften == EL_KELLER) || (StateLueften == EL_ANLAUF) || (StateLueften == EL_NACHTKUEHLEN))
  {
    // Luftmassenstrom berechnen
    MassenStromLuft = calcLMS(fanspeed);
    // aktuelle Leistung   
    pLkAkt = cLuft*MassenStromLuft*(tempLKAusgang-tempAussen);
    pHeizAkt = cLuft*MassenStromLuft*(tempLKAusgang-tempKeller);
    // Serial.print("P_LK_akt   [W] :  ");
    // Serial.println(pLkAkt);
    // Serial.print("P_Heiz_akt [W] :  ");
    // Serial.println(pHeizAkt);
    
    // Energie über den Tag
    // Berechnung in Ws oder J 
    qLkGes = qLkGes + (pLkAkt*float(dtime)/1000);
    qKellerGes = qKellerGes + (pHeizAkt*float(dtime)/1000);
    // qKellerGes = qKellerGes + (pLkAkt*0.001388); 
    
    Serial.print("dtime       [ms] :  ");
    Serial.println(dtime );
    Serial.print("Q_LK_ges     [J] :  ");
    Serial.println(qLkGes);
    Serial.print("Q_Keller_ges [J] :  ");
    Serial.println(qKellerGes);   
    
    // Serial.print("Tag:   ");
    // Serial.println(RealTime.date);     
  }
  
  if ((StateLueften == EL_AUS)||(StateLueften == EL_AUS_T))
  {
    // aktuelle Leistung   
    pLkAkt = 0;
    pHeizAkt = 0; 
  }

  
};

void BaseMeas::resetTagesEnergie()
{
   // qLkGes = 0;
   // qKellerGes = 0;
};

    
// Get Methoden
float BaseMeas::getTempAussen()
{
  return tempAussen;
};

float BaseMeas::getTempAussenMax()
{
  return tempAussenMax;
};

float BaseMeas::getTempAussenMin()
{
  return tempAussenMin;
};
   
float BaseMeas::getHumidityAussen()
{
  return humidityAussen;
};

float BaseMeas::getAbsHumidityAussen()
{
  return absHumidityAussen;
};
  
float BaseMeas::getTempKeller()
{
  return tempKeller;
};

float BaseMeas::getHumidityKeller()
{
  return humidityKeller;
};

float BaseMeas::getAbsHumidityKeller()
{
  return absHumidityKeller ;
};

float BaseMeas::getTempLKWest()
{
  return tempLKWest;
};

float BaseMeas::getTempLKSued()
{
  return tempLKSued;
};

float BaseMeas::getTempLKAusgang()
{
  return tempLKAusgang;
};

float BaseMeas::getTempKellerAusgang()
{
  return tempKellerAusgang;
};

float BaseMeas::getPLkAkt()
{
  return pLkAkt;
};

float BaseMeas::getPHeizAkt()
{
  return pHeizAkt;
};

float BaseMeas::getQLkGes()
{
  return qLkGes/3600.0;
};

float BaseMeas::getQKellerGes()
{
  return qKellerGes/3600.0;
};

char* BaseMeas::getDhtErr()
{
  return &DHTErr[0];
};


Meas::Meas()
{
};
