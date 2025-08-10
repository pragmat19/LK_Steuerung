#ifndef MEAS_H
#define MEAS_H

#include <String.h>
// #include "DHT.h" //DHT Bibliothek laden
#include "TroykaDHT.h" //DHT Bibliothek laden
#include <OneWire.h>
#include <DallasTemperature.h>

#include <DS3231.h>

// DHT22 Sensoren
#define DHTTYPE DHT22    // Es handelt sich um den DHT22 Sensor
#define S_TF_AUSSEN 32 
#define S_TF_KELLER 33  

// DS18B20 Sensoren
#define S_T_LK_W_PIN 34       // Temperatur Ausgang Kollektor West
#define S_T_LK_S_PIN 35       // Temperatur Ausgang Kollektor Süd
#define S_T_LK_SYS_PIN 36     // Temperatur Ausgang LK-System
#define S_T_KELLER_AUS_PIN 37 // Temperatur Ausgang Keller

// -----------------------------------------------------------------------------
//   instantiate Ethernet and MQTT objects
//
// -----------------------------------------------------------------------------
OneWire sens_LK_West;   
OneWire sens_LK_Sued;
OneWire sens_LK_Ausgang;
OneWire sens_Keller_Ausgang;


class BaseMeas 
{
protected:
    // DHT dht_aussen(S_TF_AUSSEN, DHTTYPE); 
    // DHT dht_keller(S_TF_KELLER, DHTTYPE); 
    
    float tempAussen;
    float tempAussenMax;
    float tempAussenMin;
    float tempAussenAlt=0.0;
    
    float humidityAussen;
    float absHumidityAussen;
    float humidityAussenAlt=50.0;
    
    float tempKeller;
    float tempKellerAlt=0.0;
    float humidityKeller;
    float absHumidityKeller;
    float humidityKellerAlt=50.0;

    // Leistung 
    float pLkAkt;
    float pHeizAkt;

    // Energie über den Tag
    float qLkGes;
    float qKellerGes;

    char DHTErr[30];

    // DS3231 rtc;
    unsigned int old_date;
    Time   RealTime;
    char measTime[12];
    char measDate[25];
   
    float tempLKWest;
    float tempLKWestAlt=0.0;
    float tempLKSued;
    float tempLKSuedAlt=0.0;
    float tempLKAusgang;
    float tempLKAusgangAlt=0.0;
    float tempKellerAusgang;
    float tempKellerAusgangAlt=0.0;
    
public:
              BaseMeas();
    void      completeMeas();
    float     calcLMS(int rate);
    
    BaseMeas* tempdata();
    
    char*     getMTime();
    char*     getDate();
    Time      getTimeS();
    int       getSecOfDay();
 
    void      energieBerechnen(unsigned long dtime, int fanspeed);
    void      resetTagesEnergie();
    
    float     absoluteFeuchte(float rh, float temp);
    
    // Get Methoden
    float getTempAussen();
    float getTempAussenMax();
    float getTempAussenMin();
    
    float getHumidityAussen();
    float getAbsHumidityAussen();
    
    float getTempKeller();
    float getHumidityKeller();
    float getAbsHumidityKeller();

    float getTempLKWest();
    float getTempLKSued();
    float getTempLKAusgang();
    float getTempKellerAusgang();

    char* getDhtErr();

    float getPLkAkt();
    float getPHeizAkt();

    float getQLkGes();
    float getQKellerGes();
    
};

class Meas:public BaseMeas
{
  public:
               Meas();
};

#endif
