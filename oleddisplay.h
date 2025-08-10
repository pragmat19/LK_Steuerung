#ifndef OLEDDISPLAY_H
#define OLEDDISPLAY_H 

#define OLED_RESET 4
#define I2C_ADDRESS 0x3C

#include "statemachine.h"
#include "flap.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define SCREEN_H_LEFT 3
#define SCREEN_H_MID  77

Adafruit_SSD1306 OLdisp(SCREEN_WIDTH,SCREEN_HEIGHT, &Wire, -1);

class OledDisp
{
protected:
    char modeStr[20];
    char tempLKS[10];
    char tempLKW[10];
    char tempA[10];
    char tempK[10];
    char flapStr[12];
    char fanstr[12];
    char workA[10];
    char powerA[10];
    
public:
    OledDisp();
    
    void SetMode(E_lueftenState mode);
    void SetTempLKS(float tlks);
    void SetTempLKW(float tlkw);
    void SetTempA(float ta);
    void SetTempK(float tk);
    void SetFlap(E_statusKlappe flapmode);
    void SetFan(int fanmode);
    void SetPower(float lkpow);
    void SetWork(float lkwork);
    void UpdateDisp();
    void InitDisp();
    void ClearDisp();
    void DisplayVersion();

};

#endif // OLEDDISPLAY_H
