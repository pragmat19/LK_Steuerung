#include "mqtt.h"
#include "meas.h"
#include "statemachine.h"
#include <IPStack.h>
#include <MQTTClient.h>

// Ethernet und MQTT

void MqttLk::displayData()
{
  // Serial.println("disp start"); 
  
  dsp.SetMode(stmdata->getState());
  // Serial.println("disp 2"); 
  // Serial.println(stmdata->getState());
  // Serial.println("disp 3");
  dsp.SetTempLKS(mdata->getTempLKSued());
  // Serial.println("disp 4");
  dsp.SetTempLKW(mdata->getTempLKWest());
  // Serial.println("disp 5");
  
  dsp.SetTempA(mdata->getTempAussen());
  // Serial.println("disp 6");
  dsp.SetTempK(mdata->getTempKeller());
  // Serial.println("disp 7");
  dsp.SetFlap(fldata->getState());
  // Serial.println("disp 8");
  dsp.SetFan(fandata->getFanspeed());
  // Serial.println("disp 9");
  dsp.SetPower(mdata->getPLkAkt());
  dsp.SetWork(mdata->getQLkGes());
   
  dsp.UpdateDisp();
  // Serial.println("disp 10");
};

void  MqttLk::displayDelete()
{
  dsp.ClearDisp();
}

MqttLk::MqttLk(BaseMeas* measdata, Klappe* flapdata, Fan* fndata, StateMachine* stdata)
{
  // EthernetClient ethClient;
  // PubSubClient client(ethClient);
  
  mdata = measdata;
  fldata  = flapdata;
  fandata = fndata;
  stmdata = stdata;
  
  
#ifdef comment
  #ifndef SWTEST
    // Networking details
    mac    = {  0xDE, 0xED, 0xBA, 0xFE, 0xFE, 0xED };  // Ethernet shield (W5100) MAC address
    IPAddress ip(192, 168, 14, 241);                          // Ethernet shield (W5100) IP address
    IPAddress server(192, 168, 14, 57);                       // MTTQ server IP address
  #endif

  #ifdef SWTEST
    mac[0]=0xDE; mac[1]=0xED; mac[2]=0xBA; mac[3]=0xFE; mac[4]=0xFE; mac[5]=0xEC;
    
    // memcpy(mac, { 0xDE, 0xED, 0xBA, 0xFE, 0xFE, 0xEC });  // Ethernet shield (W5100) MAC address
    IPAddress ip(192, 168, 14, 242);                           // Ethernet shield (W5100) IP address
    IPAddress server(192, 168, 14, 157);                       // MTTQ server IP address
  #endif
#endif
   
  // EthernetClient ethClient;
 // client = PubSubClient(ethClient);
  // CSSetup();
};

void MqttLk::setData(BaseMeas* measdata, Klappe* flapdata, Fan* fndata, StateMachine* stdata)
{
  mdata   = measdata;
  fldata  = flapdata;
  fandata = fndata;
  stmdata = stdata;
};

void MqttLk::recMQTTdatetime(char* input, unsigned int slength)
{
  // receives the 
  char* command = strtok(input, ":");
  char token[5];
  unsigned int count = 0;
  unsigned int RecDay;
  unsigned int RecMonth;
  unsigned int RecYear;
  unsigned int RecHours;
  unsigned int RecMinutes;
  unsigned int RecSeconds;
  // Serial.print("command : ");
  // Serial.println(command);
  // Serial.print("input : ");
  // Serial.println(input);
  // Serial.print("length : ");
  // Serial.println(slength);
    
  while (command != 0)
  {
    // Split the command in two values
    // Serial.print(" received Token: ");
    // Serial.print(count);
    // Serial.print("  cmd: ");
    // Serial.println(command);
       
    strcpy(token,command);
    switch(count) {
      case 0:
            // Day
            RecDay = atoi(token);
            break;
      case 1:
            // Month 
            RecMonth = atoi(token);
            break;
      case 2:
            // Year
            RecYear = atoi(token);
            break;
      case 3:
            // Hours
            RecHours = atoi(token);
            break;
      case 4:
            // Minutes
            RecMinutes = atoi(token);
            break;
      case 5:
            // Seconds
            RecSeconds = atoi(token);
            break;
   }
   count++;
   command = strtok(NULL, ":");
  }
  // Serial.println("************************************************************************************");
  // Serial.println("************************************************************************************");
  // Serial.println("Set Time: ");
  // Serial.println(RecDay);
  // Serial.println(RecMonth);
  // Serial.println(RecYear);
  // Serial.println(RecHours);
  // Serial.println(RecMinutes);
  // Serial.println(RecSeconds);
  // Serial.println("************************************************************************************");
  DS3231 rtc(SDA, SCL);
  
  rtc.setDate(RecDay,RecMonth,RecYear);
  rtc.setTime(RecHours,RecMinutes,RecSeconds);  
}

void MqttLk::recMQTTfanstate(char* input, unsigned int length)
{
  char* command = strtok(input, ":");
  char token[5];
  int  fanstateval=0;
  
  // Split the command in two values
  // Serial.print(" received Token: ");
  // Serial.print("  cmd: ");
  // Serial.println(command);
       
  strcpy(token,command);
  // Serial.print("Fanstate received");
  // Serial.print(token);

  if (fanstateval == 0)
  {
    // set Motor relais off 
    stmdata->setState((E_lueftenState) EL_MANUAL);
    digitalWrite(LkCfg::MotorRelaisPin, LOW);
    analogWrite(LkCfg::MotorPWMPin,fanstateval);
  }
  else
  {
    // stmdata->setState(EL_MANUAL);
    // limit Motor Speed to max 
    if (fanstateval>100)
      fanstateval=100;
    analogWrite(LkCfg::MotorPWMPin,fanstateval);
    // set Motor relais on
    digitalWrite(LkCfg::MotorRelaisPin,HIGH);
  }

  
          
}

void MqttLk::recMQTTflapstate(char* input, unsigned int length)
{
  // receive flapstate from MQTT 
  // 0 - closed
  // 1 - open - Keller
};

void MqttLk::MqLoop()
{
  
};

void MqttLk::callbackHandler(char* topic, byte* message, unsigned int length) 
{ 
  // Serial.println("+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+");
  // Serial.println(" CALLBACK HANDLER function: inside callback : ");
  // Serial.println("+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+");
  // Serial.println();
  // Serial.println("*******************************************************************************");
  // Serial.println();
  // Serial.print("Message arrived on topic: ");
  // Serial.print(topic);
  // Serial.print(". Message: ");
  String messageTemp;
  char input[30];
  length = 19;
  for (int i = 0; i < length; i++) {
    // Serial.print((char)message[i]);
    messageTemp += (char)message[i];
    input[i]=(char)message[i];
  }
  // Serial.println(input);

   // If a message is received on the topic esp32/output, you check if the message is either "on" or "off". 
  // Changes the output state according to the message
  
  if (String(topic) == "lk_serv/datetime") {
    // Serial.print("received TimeDate : ");
    // Serial.println(messageTemp);
    // Serial.println(input);
    recMQTTdatetime(input, length);
  }

  if (String(topic) == "lk_ctrl/valvestatecmd") {
    // Serial.print("received FlapState : ");
    // Serial.println(messageTemp);
    // Serial.println(input);
    recMQTTflapstate(input, length);
  }

  if (String(topic) == "lk_ctrl/fanstatecmd") {
    // Serial.print("##################################################################################################");
    // Serial.print("received FanState : ");
    // Serial.println(messageTemp);
    // Serial.println(input);
    recMQTTfanstate(input, length);
  }
  
  // add more command topics here, call topic routine...  
}

char* MqttLk::DatenLoggen()
{
  char tmpBuffer[20];
  char timeStr[20];
  char dateStr[20];
  char Logstring[200];
  char Bufstr[50];
  Time ts;
  // DS3231 rtc(SDA, SCL);
  // rtc.begin(); // Initialize the rtc object
    
  
  // Serial.println("-- mqttlk::DatenLoggen Enter ");  
  Logstring[0] =0;
    
  strcpy(timeStr, mdata->getMTime());
  // // Serial.print("output gettime  : ");
  // // Serial.println(mdata->getMTime());
  strcpy(dateStr, mdata->getDate()); 
    
  strcat(Logstring,dateStr);
  strcat(Logstring,";");
  strcat(Logstring,timeStr);
  strcat(Logstring,";");
  
  strcat(Logstring, dtostrf(mdata->getTempAussen(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";HAussen:");
  strcat(Logstring, dtostrf(mdata->getHumidityAussen(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";TKeller:");
  strcat(Logstring, dtostrf(mdata->getTempKeller(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";HKeller:");
  strcat(Logstring, dtostrf(mdata->getHumidityKeller(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";T_LK_W:");
  strcat(Logstring, dtostrf(mdata->getTempLKWest(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";T_LK_S:");
  strcat(Logstring, dtostrf(mdata->getTempLKSued(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";T_LK_A:");
  strcat(Logstring, dtostrf(mdata->getTempLKAusgang(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";T_K_A:");
  strcat(Logstring, dtostrf(mdata->getTempKellerAusgang(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";Q_LK_ges:");
  strcat(Logstring, dtostrf(mdata->getQLkGes(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";Q_K_g:");
  strcat(Logstring, dtostrf(mdata->getQKellerGes(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";P_LK_akt:");
  strcat(Logstring, dtostrf(mdata->getPLkAkt(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  //strcat(Logstring,";P_Heiz_akt:");
  strcat(Logstring, dtostrf(mdata->getPHeizAkt(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring,mdata->getDhtErr());
  //strcat(Logstring,";"); 
    
  // Serial.print("datenLoggenStr :");
  strcpy(datenLoggenStr, Logstring);
  // Serial.println(datenLoggenStr);
  
  int zv=0;
  while (Logstring[zv]!=0) {
    zv++;
  }
  
  // Serial.print("Length : ");
  // Serial.println(zv);
  
  // Serial.println("-- mqttlk::DatenLoggen Exit ");
  return datenLoggenStr;
  
  /*
  client.publish(LK_TEMP_AUSSEN, dtostrf(mdata->getTempAussen(), 6, 2, tmpBuffer));
  client.publish(LK_HUMIDITY_AUSSEN, dtostrf(mdata->getHumidityAussen(), 6, 2, tmpBuffer));
  client.publish(LK_TEMP_KELLER, dtostrf(mdata->getTempKeller(), 6, 2, tmpBuffer));
  client.publish(LK_HUMIDITY_KELLER, dtostrf(mdata->getHumidityKeller(), 6, 2, tmpBuffer));
  client.publish(LK_TEMP_WEST, dtostrf(mdata->getTempLKWest(), 6, 2, tmpBuffer));
  client.publish(LK_TEMP_SUED, dtostrf(mdata->getTempLKSued(), 6, 2, tmpBuffer));
  client.publish(LK_TEMP_SYSAUSG, dtostrf(mdata->getTempLKAusgang(), 6, 2, tmpBuffer));
  client.publish(LK_TEMP_KEAUS, dtostrf(mdata->getTempKellerAusgang(), 6, 2, tmpBuffer));
  client.publish(LK_Q_LKSYS, dtostrf(mdata->getQLkGes(), 6, 2, tmpBuffer));
  client.publish(LK_Q_KELLER, dtostrf(mdata->getQKellerGes(), 6, 2, tmpBuffer));
  client.publish(LK_P_LKSYS,  dtostrf(mdata->getPLkAkt(), 6, 2, tmpBuffer));
  client.publish(LK_P_HEIZ, dtostrf(mdata->getPHeizAkt(), 6, 2, tmpBuffer));
  */
};

char* MqttLk::LogTempData()
{
  char tmpBuffer[20];
  char timeStr[20];
  char dateStr[20];
  char Logstring[200];
  Time ts;
  
  logcounter=0;
  Logstring[0] =0;
  // Serial.println("-- mqttlk::LogTempData Entry ");  
  
  strcpy(timeStr, mdata->getMTime());
  strcpy(dateStr, mdata->getDate()); 
    
  strcat(Logstring,dateStr);
  strcat(Logstring,";");
  strcat(Logstring,timeStr);
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getTempAussen(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getHumidityAussen(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getTempKeller(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getHumidityKeller(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getTempLKWest(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getTempLKSued(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getTempLKAusgang(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getTempKellerAusgang(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
    /*  */
  
  

  int zv=0;
  while (Logstring[zv]!=0) {
    zv++;
  }
  strcpy(LogTempStr, Logstring);
  // Serial.print("LogTempStr : ");
  // Serial.println(LogTempStr);
  // Serial.print("Length : ");
  // Serial.println(zv);
  // Serial.println("-- mqttlk::LogTempData Exit ");  
  return LogTempStr;  
};

char* MqttLk::LogCalcData()
{
  // zu loggende Daten:
  /*
  LK_Q_LKSYS  : Verrichtete Arbeit pro Tag
  LK_Q_KELLER : Verrichtete Arbeit im Keller 
  LK_P_LKSYS  : Aktuelle Leistung des Luftkollektors an Systemausgang
  LK_P_HEIZ   : Aktuelle Heizleistung im Keller
  LK_ABSHUM_AUSSEN: absolute Feuchte Außen
  LK_ABSHUM_KELLER: absolute Feuchte Keller
  RuntimeAUS  : Betriebsstunden AUS des Tages
  RuntimeEIN  : Betriebsstunden Ein des Tages
  RuntimeNACHTK : Betriebsstunden Nachtkühlen des Tages
  RuntimeLWP  : Betriebsstunden LWP vortemperieren des Tages
  RuntimeMAN  : Betriebsstunden Manuell des Tages

  Topic to be published 
  */
  
  char tmpBuffer[20];
  char timeStr[20];
  char dateStr[20];
  char Logstring[200];
  Time ts;
    
  logcounter=0;
  Logstring[0] =0;
  // Serial.println("-- mqttlk::LogCalcData Entry ");
    
  strcpy(timeStr, mdata->getMTime());
  strcpy(dateStr, mdata->getDate()); 
   
  strcat(Logstring,dateStr);
  strcat(Logstring,";");
  strcat(Logstring,timeStr);
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getQLkGes(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getQKellerGes(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getPLkAkt(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getPHeizAkt(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getAbsHumidityAussen(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(mdata->getAbsHumidityKeller(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(stmdata->getRuntimeAUS(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(stmdata->getRuntimeEIN(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(stmdata->getRuntimeNACHTK(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(stmdata->getRuntimeLWP(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring, dtostrf(stmdata->getRuntimeMAN(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
    /*  */


  strcpy(LogCalcStr, Logstring);
  // Serial.print("LogCalcStr : ");
  // Serial.println(LogCalcStr);
  
  int zv=0;
  while (Logstring[zv]!=0) {
    zv++;
  }
  // Serial.print("Length  : ");
  // Serial.println(zv);
  
  strcpy(LogCalcStr, Logstring);
  
  // Serial.println("-- mqttlk::LogCalcData Exit ");
  return LogCalcStr;
};

char * MqttLk::LogDiagData()
{
  char Logstring[200];
  // Serial.println("-- mqttlk::LogDiagData Entry ");
  strcpy(LogDiagStr, Logstring);
  // Serial.print("LogDiagStr : ");
  // Serial.println(LogDiagStr);
  int zv=0;
  while (Logstring[zv]!=0) {
    zv++;
  }
  // Serial.print("Length : ");
  // Serial.println(zv);
  
  // Serial.println("-- mqttlk::LogDiagData Exit ");
  return LogDiagStr; 
};

char* MqttLk::LogStatusData()
{
  // zu loggende Daten:
  /*
  LK_STATE      : Zustand Statemachine
  LK_FANSTATE   : Prozentzahl Lüfter
  LK_FLAPSTATE  : Zustand Klappe
  
  Topic to be published 
  */
  
  char tmpBuffer[20];
  char timeStr[20];
  char dateStr[20];
  char Logstring[200];
  Time ts;
  
  // Serial.println("-- mqttlk::LogStatusData Entry ");
  
  logcounter=0;
  Logstring[0] =0;
    
  strcpy(timeStr, mdata->getMTime());
  strcpy(dateStr, mdata->getDate()); 
  strcat(Logstring,dateStr);
  strcat(Logstring,";");
  strcat(Logstring,timeStr);
  strcat(Logstring,";");

  // LK_STATE
  E_lueftenState stateState = stmdata->getState();

    switch (stateState)
    {
      case (EL_AUS):
      {
        strcat(Logstring,"EL_AUS;");
      };
      break;
      case (EL_ANLAUF): 
      {
        strcat(Logstring,"EL_ANLAUF;");
      };
      break;
      case (EL_KELLER):
      {
        strcat(Logstring,"EL_KELLER;");
      };
      break;
      case(EL_NACHTKUEHLEN):
      {
        strcat(Logstring,"EL_NACHTKUEHLEN;");
      };
      case(EL_LWP):
      {
        strcat(Logstring,"EL_LWP;");
      };
      break;
      case(EL_MANUAL):
      {
        strcat(Logstring,"EL_MANUAL;");        
      };
      break;
      default:
      {
        strcat(Logstring,";");
      };
    };
   
  // LK_FANSTATE
  char fsbuffer[12];
  itoa(fandata->getFanspeed(),&fsbuffer[0],4);
  strcat(Logstring,fsbuffer);
  strcat(Logstring,";");
   
  // LK_FLAPSTATE
  E_statusKlappe flapState = fldata->getState();
  
    switch (flapState)
    {
      case (EK_Undef):
      {
        strcat(Logstring,"EK_Undef;");
      };
      break;
      case (EK_Bypass_SigT0): 
      {
        strcat(Logstring,"EK_Bypass_SigT0;");
      };
      break;
      case (EK_Bypass_12V):
      {
        strcat(Logstring,"EK_Bypass_12V;");
      };
      break;
      case(EK_Bypass):
      {
        strcat(Logstring,"EK_Bypass;");
      };
      break;
      case(EK_Keller_SigT0):
      {
        strcat(Logstring,"EK_Keller_SigT0;");
      };
      break;
      case(EK_Keller_12V):
      {
        strcat(Logstring,"EK_Keller_12V;");        
      };
      break;
      case(EK_Keller_SigNL):
      {
        strcat(Logstring,"EK_Keller_SigNL;");        
      };
      break;
      case(EK_Keller):
      {
        strcat(Logstring,"EK_Keller;");        
      };
      break;
      default:
      {
        strcat(Logstring,";");
      };
    };    
  
  //  char tmpBuffer[20]; 
  strcat(Logstring,dtostrf(stmdata->getRuntimeAUS(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring,dtostrf(stmdata->getRuntimeEIN(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring,dtostrf(stmdata->getRuntimeNACHTK(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring,dtostrf(stmdata->getRuntimeLWP(), 6, 2, tmpBuffer));
  strcat(Logstring,";");
  strcat(Logstring,dtostrf(stmdata->getRuntimeMAN(), 6, 2, tmpBuffer));
  strcat(Logstring,";");

  int zv=0;
  while (Logstring[zv]!=0) {
     zv++;
  }
  
  strcpy(LogStatusStr, Logstring);
  // Serial.print("LogStatusStr :");
  // Serial.println(LogStatusStr);
  // Serial.print("Length : ");
  // Serial.println(zv);
  // Serial.println("-- mqttlk::LogStatusData Entry ");
  return LogStatusStr; 
};
