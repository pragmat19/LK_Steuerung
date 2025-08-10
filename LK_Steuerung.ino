#include <SPI.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"

#include <Ethernet.h>
#include <EthernetClient.h>
#include <Dns.h>
#include <Dhcp.h>

#include "oleddisplay.h"

#include "lk_cfg.h"
#include "statemachine.h"
#include "meas.h"
#include "testmeas.h"
#include "flap.h"
#include "mqtt.h"

// Todos:
// Versionsanzeige bei Startup
// empfangen von Fanspeed / Klappe nachrichten soll immer funktionieren aktuell muss ein passender Slot gefunden werden
// erl - empfangen der Zeit über mqtt skript vom Server
// erl - Statemachine Fanspeed manuell und automatisch in Betrieb nehmen
// Statemachine Klappe manuell und automatisch in Betrieb nehmen
// Regelalgo entwerfen, implementieren und parametrieren.

// Display einbinden I2C https://simple-circuit.com/arduino-ssd1306-oled-ds3231-rtc/


// -----------------------------------------------------------------------------
// SWTEST definieren wenn Meswerte durch Testfälle simuliert werden sollen.
// Wenn normal gemessen wird, soll SWTEST nicht definiert sein.
// -----------------------------------------------------------------------------
// #define SWTEST 1
#undef SWTEST

// -----------------------------------------------------------------------------
//  Defines für Adafruit MQTT Client
//
// -----------------------------------------------------------------------------

#define AIO_SERVER      "192.168.14.57"
#define AIO_SERVERPORT  1883
#define AIO_USERNAME    ""
#define AIO_KEY         ""
// #define AIO_USERNAME    "...your AIO username (see https://accounts.adafruit.com)..."
// #define AIO_KEY         "...your AIO key..."

// -----------------------------------------------------------------------------
//   instantiate Ethernet and MQTT objects
//
// -----------------------------------------------------------------------------
//Set up the ethernet client
byte mac[] = {0xDE, 0xED, 0xBA, 0xFE, 0xFE, 0xEE};
EthernetClient client;

Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

#define halt(s) { // Serial.println(F( s )); while(1);  }

// -----------------------------------------------------------------------------
//   MQTT feeds
//
// -----------------------------------------------------------------------------
// Setup a feed called 'photocell' for publishing.
// Notice MQTT paths for AIO follow the form: <username>/feeds/<feedname>
Adafruit_MQTT_Publish MqDatenLoggen = Adafruit_MQTT_Publish(&mqtt,  AIO_USERNAME "lk_ctrl/logstring");
Adafruit_MQTT_Publish MqTempLoggen = Adafruit_MQTT_Publish(&mqtt,  AIO_USERNAME "lk_ctrl/templogstr");
Adafruit_MQTT_Publish MqCalcLoggen = Adafruit_MQTT_Publish(&mqtt,  AIO_USERNAME "lk_ctrl/calclogstr");
Adafruit_MQTT_Publish MqStatusLoggen = Adafruit_MQTT_Publish(&mqtt,  AIO_USERNAME "lk_ctrl/statuslogstr");

// Setup a feed called 'fanspeed' for subscribing to changes.

Adafruit_MQTT_Subscribe MQTT_flapstate = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "lk_ctrl/valvestatecmd");
Adafruit_MQTT_Subscribe MQTT_fanstate = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "lk_ctrl/fanstatecmd");
//Adafruit_MQTT_Subscribe MQTT_flapstate = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "lk_ctrl/valvestatecmd");
Adafruit_MQTT_Subscribe MQTT_setdate = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "lk_serv/datetime");

// -----------------------------------------------------------------------------
//   instantiate objects - start 
//
// -----------------------------------------------------------------------------

int loopcounter;
E_lueftenState StateLueften;
unsigned long curr_Millis;
unsigned long nextSchedule1s;
unsigned long nextSchedule10s;

int waitsub;
int wait10s;

int arrivedcount = 0;
StateMachine State;

#ifdef SWTEST
 TestMeas M;
#else
 Meas M;
#endif
Klappe Flap;
Fan Motor;
MqttLk Mq(&M, &Flap, &Motor, &State);

unsigned long oldTime;

// Function to connect and reconnect as necessary to the MQTT server.
// Should be called in the loop function and it will take care if connecting.
void MQTT_connect() {
  int8_t ret;

  // Stop if already connected.
  if (mqtt.connected()) {
    return;
  }

  // Serial.print("Connecting to MQTT... ");

  while ((ret = mqtt.connect()) != 0) { // connect will return 0 for connected
       // Serial.println(mqtt.connectErrorString(ret));
       // Serial.println("Retrying MQTT connection in 5 seconds...");
       mqtt.disconnect();
       delay(5000);  // wait 5 seconds
  }
  // Serial.println("MQTT Connected!");
}

void connect()
{
  mac[0]=0xDE; mac[1]=0xED; mac[2]=0xBA; mac[3]=0xFE; mac[4]=0xFE; mac[5]=0xEC;
  // mac = DE ED BA FE FE EC                                 // Ethernet shield (W5100) MAC address
  IPAddress server(192, 168, 14, 57);                       // MTTQ server IP address
    
  //char hostname[] = "iot.eclipse.org";
  char hostname[] = "192.168.14.57";
  int port = 1883;

  Serial.print("Connecting to ");
  Serial.print(hostname);
  Serial.print(":");
  Serial.println(port);
  Serial.println("MQTT connecting");
  
  // durch returncode ersetzen -- LEDS im setup schalten 
  // digitalWrite(LkCfg::StartupLedPin,LOW);
}



void setup() {
  // Setup Serial Terminal for instrumentation
  Serial.begin(9600);
  Serial.println("--------------------------------------------------------------");
  Serial.println("Setup Entry, IO : "); 
  Serial.println("Setup IOs");
  
  // Setup LEDs 
  pinMode(LkCfg::PowerLedPin,OUTPUT);
  pinMode(LkCfg::StartupLedPin,OUTPUT);
  pinMode(LkCfg::EthErrLedPin,OUTPUT);
  pinMode(LkCfg::MeasLedPin,OUTPUT);
  pinMode(LkCfg::KellerLueftLedPin,OUTPUT);
  pinMode(LkCfg::LueftAnlaufLedPin,OUTPUT);
  pinMode(LkCfg::MeasureVccLedPin,OUTPUT);
  // Setup output 
  pinMode(LkCfg::MotorPWMPin,OUTPUT);
  pinMode(LkCfg::MotorRelaisPin,OUTPUT);
  pinMode(LkCfg::Kl12vPin,OUTPUT);
  pinMode(LkCfg::KlRichtungPIN,OUTPUT);
  
  digitalWrite(LkCfg::StartupLedPin,HIGH);
  digitalWrite(LkCfg::PowerLedPin,HIGH);

  Serial.println("Setup Ethernet "); 
  Ethernet.begin(mac);
  delay(1000); //give the ethernet phy a second to initialize

  // Subscribe to MQTT
  mqtt.subscribe(&MQTT_fanstate);
  mqtt.subscribe(&MQTT_flapstate);
  mqtt.subscribe(&MQTT_setdate);

  digitalWrite(LkCfg::PowerLedPin,HIGH);
  digitalWrite(LkCfg::StartupLedPin,HIGH);
  digitalWrite(LkCfg::EthErrLedPin,LOW);
  digitalWrite(LkCfg::MeasLedPin,LOW);
  digitalWrite(LkCfg::KellerLueftLedPin,LOW);
  digitalWrite(LkCfg::LueftAnlaufLedPin,LOW);
  /*
  digitalWrite(LkCfg::MotorRelaisPin,HIGH);
  digitalWrite(LkCfg::Kl12vPin,HIGH);
  digitalWrite(LkCfg::KlRichtungPIN,HIGH);
  */
  // Mq.CSSetup();

  Serial.println("Setup Display");
  Mq.dsp.InitDisp();
  delay(500);
  Mq.dsp.DisplayVersion();
  
  Mq.displayDelete();
  // Scheduling:
  Serial.println("Setup Schedule");
  delay(1500);
  curr_Millis = millis();
  nextSchedule10s =curr_Millis + 3000;
  nextSchedule1s =curr_Millis + 3500;
  digitalWrite(LkCfg::StartupLedPin,LOW);
  
  Serial.println("Setup Exit :  ");
  Serial.println("--------------------------------------------------------------");
  
  #ifdef SWTEST
     M.setTestcase(3);

     // 1 - Test Klappe
     // 2 - Test Nachtlüften
     // 3 - Keller Heizen
  #endif
}

void loop() {
  curr_Millis = millis();
  if (curr_Millis >= nextSchedule1s)
  {
    int diff;
    Serial.println();
    Serial.println();
    // Serial.println();
    // Serial.println("-----------------------------------------------------------------------------------------------------------------------");
    Serial.println("--- LK_S 1s loop entry ------------------------------------------------------------------------------------------------");
    Serial.print("Timestamp :  ");
    Serial.print(curr_Millis);
        
    diff=curr_Millis-nextSchedule1s;
        
    nextSchedule1s =curr_Millis + 1000;
    // Serial.print(" Next step +1000 ");    
    // Serial.print("   next:Timestamp :  ");
    // Serial.println(nextSchedule1s);
    
    // // Serial.println("--- LK_S 1s loop -- Mq.display - Start --------------------------------------------------------------------------------- ");
    Mq.displayData();
    // // Serial.println("Nach MQ.Display");
    
  }
  if (curr_Millis >= nextSchedule10s)
  { 
    // 10 sec Task
    int diff;
    Serial.println();
    Serial.println();
    Serial.println();
    Serial.println("-----------------------------------------------------------------------------------------------------------------------");
    Serial.println("--- LK_S loop entry ---------------------------------------------------------------------------------------------------");
    Serial.print("Timestamp :  ");
    Serial.print(curr_Millis);
        
    diff=curr_Millis-nextSchedule10s;
        
    #ifdef SWTEST
    nextSchedule10s =curr_Millis + 3000;
    Serial.print(" SWTEST step +3000 ");
    #endif 

    #ifndef SWTEST
    nextSchedule10s =curr_Millis + 10000;
    Serial.print(" PROD step +10000 ");
    #endif
    
    Serial.print("   next:Timestamp :  ");
    Serial.println(nextSchedule10s);
    
    Serial.println("--- LK_S loop -- MEAS - Start ----------------------------------------------------------------------------------------- "); 
    M.completeMeas();
    Serial.println("--- LK_S loop -- StateMach - Start ------------------------------------------------------------------------------------ ");
    StateLueften = State.ZustandLueften(M.tempdata());
    Serial.println("--- LK_S loop -- Klappe - Start --------------------------------------------------------------------------------------- ");
    Flap.Zustand_Klappe(StateLueften);
    Serial.println("--- LK_S loop -- Drehhzahl - Start ------------------------------------------------------------------------------------ ");
    Motor.DrehzahlSetzen(StateLueften,M.tempdata());
    
    Serial.println("--- LK_S loop -- Count operating Hours Start -------------------------------------------------------------------------- ");
    // Count operating hours
    // aktuelle Zeit abrufen
    
    unsigned long nowTime = millis();
    // differenz Aktuell - alte Zeit 
    unsigned long diffTime = nowTime - oldTime;
    // aktuelle Zeit als alte Zeit abspeichern
    // Serial.print("TimeDiff: ");
    // Serial.println(diffTime);
    oldTime = nowTime;
    State.addRuntime(diffTime);
    int fanstate = Motor.getFanspeed();
    M.energieBerechnen(diffTime,fanstate);
    
    // Tageswechsel 
    // Time tod = M.getTimeS();
    int sod = M.getSecOfDay();
    // if ((0 == tod.hour) && (0 == tod.min) && (30 > tod.sec)) {
    if (30 > sod) {
      State.resetRuntime();
      M.resetTagesEnergie();
      Serial.println("Lösche Summenvariablen, nach Tageswechsel");
    }
    
    
    
    Serial.println("--- LK_S loop -- Mq.display - Start --------------------------------------------------------------------------------- ");
    Mq.displayData();
    // Serial.println("Nach MQ.Display");
    
    Serial.println("--- LK_S loop -- MQTT - Start ----------------------------------------------------------------------------------------- ");
    
    // MQTT  connect();
    MQTT_connect();
    
    if (loopcounter >= 6)
    { 
      char *dataLogStr = Mq.DatenLoggen();
      //// Serial.println("--------------------------------------------------------------------------------------------------------------");
      //// Serial.print("\nSending DatenLog val ");
      //// Serial.println(dataLogStr);
      if (! MqDatenLoggen.publish(dataLogStr)) {
        // Serial.println("Failed");
      } else {
        //// Serial.println("OK!");
      }  

      char *tempLogStr = Mq.LogTempData();
      // // Serial.println("--------------------------------------------------------------------------------------------------------------");
      //// Serial.print("\nSending Temp Log val :");
      //// Serial.print(tempLogStr);
      //// Serial.print("...");
      if (! MqTempLoggen.publish(tempLogStr)) {
        // Serial.println("Failed");
      } else {
        //// Serial.println("OK!");
      }  

      char *calcLogStr = Mq.LogCalcData(); 
      //// Serial.println("--------------------------------------------------------------------------------------------------------------");
      //// Serial.print("\nSending Calc Log val :");
      //// Serial.print(calcLogStr);
      //// Serial.print("...");
      if (! MqCalcLoggen.publish(calcLogStr)) {
        // Serial.println("Failed");
      } else {
        //// Serial.println("OK!");
      }  

      char *statusLogStr = Mq.LogStatusData();
      //// Serial.println("--------------------------------------------------------------------------------------------------------------");
      //// Serial.print("\nSending Status Log val :");
      //// Serial.print(statusLogStr);
      //// Serial.print("...");
      if (! MqStatusLoggen.publish(statusLogStr)) {
        // Serial.println("Failed");
      } else {
        //// Serial.println("OK!");
      }  
      
      // Serial.println("Publish done ");       
            
      loopcounter=0;
    }
    // ping the server to keep the mqtt connection alive
    if(! mqtt.ping()) 
    {
      mqtt.disconnect();
    }
    loopcounter++; 

    Serial.println("--- LK_S loop -- Count operating Hours End ---------------------------------------------------------------------------- ");
    Serial.println("--- LK_S loop -- MQTT - End ------------------------------------------------------------------------------------------- ");
    
  }
  
  curr_Millis = millis();
  waitsub=nextSchedule1s-millis();
  wait10s=nextSchedule10s-millis();

  if (waitsub<10 || wait10s<10)
  {
    waitsub = 10;
  }
  else
  {
    if  (wait10s < waitsub)
    {
       waitsub=wait10s;
    }
  }

  
  Serial.print("curr Millis : ");
  Serial.println(curr_Millis);
  Serial.print(" next 10s   : ");
  Serial.println(nextSchedule10s);
  Serial.println(wait10s);
  Serial.print(" next 1s   : ");
  Serial.println(nextSchedule1s);
  Serial.println(waitsub);
  
  Serial.print("MQTT Subscription Timeout : ");
  Serial.println(waitsub);
     
  // this is our 'wait for incoming subscription packets' busy subloop
  Adafruit_MQTT_Subscribe *subscription;
  while ((subscription = mqtt.readSubscription(waitsub))) 
  {
    // Serial.println("# MQTT # Subscription ###############################################################");       
    if (subscription == &MQTT_fanstate) 
      {
        int fanstate = atoi((unsigned char *)MQTT_fanstate.lastread);
        if (fanstate > 100) 
          {
            State.setState((E_lueftenState) EL_AUS);
            Motor.setState(EL_AUS);
            Motor.setFanspeed(0);
            Serial.println("Fanstate Auto  ");
            Serial.println("Fanspeed: 0  EL_Aus");
          }
        else
          {
            State.setState((E_lueftenState) EL_MANUAL);
            Motor.setState(EL_MANUAL);
            //Motor.setFanspeed(fanstate);
            Motor.ManDrehzahlSetzen(fanstate);
            Serial.println("Fanstate Manual  ");
            Serial.print("Fanspeed:  ");
            Serial.println(fanstate);
          }
      }
    if (subscription == &MQTT_flapstate) 
      {
        int flapstate = atoi((unsigned char *)MQTT_flapstate.lastread);
        if (flapstate < 3) 
           {
            Flap.setKlappe(flapstate);
              Serial.print("Setze Klappenstatus ");
              Serial.println(flapstate);
              switch (flapstate){
                case 0:
                {
                  Serial.println("Klappe: Automatik");
                }
                break;
                case 1:
                {
                  Serial.println("Klappe: Keller");
                }
                break;
                case 2:
                {
                  Serial.println("Klappe: LWZ");
                }
                break;
              }
            }
            else
            {
              Serial.println(" Falsche Eingabe / Klappenstatus ");
            }
        }

      if (subscription == &MQTT_setdate)
        {
          char rec[200];
          // char *readstr=MQTT_setdate.lastread;
          char *readstr=(char *)MQTT_setdate.lastread;
          int datalen = MQTT_setdate.datalen;
          strcpy(rec,readstr);
          Mq.recMQTTdatetime(rec, datalen);
        }
      // Serial.println("#####################################################################################");  
    }
    // Serial.println("Wait for subscribe done ");
    
}
