#ifndef MQTT_LK_H
#define MQTT_LK_H 

#include "meas.h"
#include "flap.h"
#include "fan.h"
//#include <Ethernet2.h>
#include <Ethernet.h>
// #include <PubSubClient.h>
#include <MQTTClient.h>

const char* ARDUINO_CLIENT_ID="lk_ctrl";                     // Client ID for Arduino pub/sub
const char* LK_TEST="lk_ctrl/test";
const char* LK_TIMESTAMP="lk_ctrl/time/timestamp";
const char* LK_DATE="lk_ctrl/time/date";
const char* LK_SETDATE="lk_serv/datetime";
const char* LK_FANSTATE_CMD="lk_ctrl/fanstatecmd";
const char* LK_FANSTATE="lk_ctrl/fanstate";
const char* LK_VALVESTATE_CMD="lk_ctrl/valvestatecmd";
const char* LK_VALVESTATE="lk_ctrl/valvestate";
const char* LK_TEMP_AUSSEN="lk_ctrl/sensor/temperature_aussen";
const char* LK_HUMIDITY_AUSSEN="lk_ctrl/sensor/humidity_aussen";
const char* LK_TEMP_KELLER="lk_ctrl/sensor/temperature_keller";
const char* LK_HUMIDITY_KELLER="lk_ctrl/sensor/humidity_keller";
const char* LK_TEMP_WEST="lk_ctrl/sensor/temperature_LK_West";
const char* LK_TEMP_SUED="lk_ctrl/sensor/temperature_LK_Sued";
const char* LK_TEMP_SYSAUSG="lk_ctrl/sensor/temperature_LK_Sysausaussen";
const char* LK_TEMP_KEAUS="lk_ctrl/sensor/temperature_Keller_aus";
const char* LK_Q_LKSYS="lk_ctrl/work/Q_LK_sys";
const char* LK_Q_KELLER="lk_ctrl/work/Q_Keller";
const char* LK_P_LKSYS="lk_ctrl/power/P_LK_sys";
const char* LK_P_HEIZ="lk_ctrl/power/P_Heiz_keller";
const char* LK_LOGSTRING="lk_ctrl/logstring";
const char* LK_TEMPLOGSTR="lk_ctrl/templogstr";
const char* LK_CALCLOGSTR="lk_ctrl/calclogstr";
const char* LK_STATLOGSTR="lk_ctrl/statuslogstr";



class MqttLk
{
protected:
    BaseMeas* mdata;
    Klappe*  fldata;
    Fan*     fandata;
    StateMachine* stmdata;
    unsigned int logcounter;

    char datenLoggenStr[200];
    char LogTempStr[200];
    char LogCalcStr[200];
    char LogDiagStr[200];
    char LogStatusStr[200];
    
    // byte mac[6];

public:
         MqttLk();
         MqttLk(BaseMeas* measdata, Klappe* flapdata, Fan* fndata, StateMachine* stdata);
    void CSSetup();
    void MqLoop();
    void setData(BaseMeas* measdata, Klappe* flapdata, Fan* fndata, StateMachine* stdata);
    void reconnect();
    void callbackHandler(char* topic, byte* message, unsigned int length);

    char* DatenLoggen();
    char* LogTempData();
    char* LogCalcData();
    char* LogDiagData();
    char* LogStatusData();

    // display um Daten anzuzeigen
    OledDisp dsp;   
    void displayData();
    void displayDelete();

    void recMQTTdatetime(char* input, unsigned int length);
    void recMQTTfanstate(char* input, unsigned int length);
    void recMQTTflapstate(char* input, unsigned int length);
    
};

#endif // MQTT_H
