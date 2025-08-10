  
OledDisp::OledDisp()
{
  // OLdisp.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS);
  strcpy(modeStr,"-");
  strcpy(tempLKS,"-");
  strcpy(tempLKW,"-");
  strcpy(tempA,"-");
  strcpy(tempK,"-");
  strcpy(flapStr,"-");
  strcpy(fanstr,"-");
  strcpy(workA,"-");
  strcpy(powerA,"-");
};
   
void OledDisp::SetMode(E_lueftenState mode)
{
  switch(mode)
  {
    case EL_AUS:
      strcpy(modeStr,"AUS");
    break;
    case EL_AUS_T:
      strcpy(modeStr,"AUS_T");
    break;
    case EL_ANLAUF:
      strcpy(modeStr,"Anlauf");
    break;
    case EL_KELLER:
      strcpy(modeStr,"Keller");
    break;
    case EL_NACHTKUEHLEN:
      strcpy(modeStr,"Kuehlen");
    break;
    case EL_LWP:
      strcpy(modeStr,"LWP");
    break;
    case EL_MANUAL:
      strcpy(modeStr,"Manual");
    break;
  }
};

void OledDisp::SetTempLKS(float tlks)
{
  dtostrf(tlks,3,1,tempLKS);
};

void OledDisp::SetTempLKW(float tlkw)
{
  dtostrf(tlkw,3,1,tempLKW);
};

void OledDisp::SetTempA(float ta)
{
  dtostrf(ta,3,1,tempA);
};

void OledDisp::SetTempK(float tk)
{
  dtostrf(tk,3,1,tempK);
};

void OledDisp::SetPower(float lkpow)
{
  dtostrf(lkpow,5,1,powerA);
};

void OledDisp::SetWork(float lkwork)
{
  dtostrf(lkwork,5,1,workA);
};

void OledDisp::SetFlap(E_statusKlappe flapmode)
{
 switch(flapmode)
 { 
    case EK_Undef:
       strcpy(flapStr,"Undef");
    break;
    case EK_Bypass_SigT0:
      strcpy(flapStr,"Bypass T0");
    break;
    case EK_Bypass_12V:
      strcpy(flapStr,"Bypass 12V");
    break;
    case EK_Bypass_SigNL:
      strcpy(flapStr,"Bypass NL");
    break;
    case EK_Bypass:
      strcpy(flapStr,"Bypass");
    break;
    case EK_Keller_SigT0: 
      strcpy(flapStr,"Keller T0");
    break;
    case EK_Keller_12V:
      strcpy(flapStr,"Keller 12V");
    break;
    case EK_Keller_SigNL:
      strcpy(flapStr,"Keller NL");
    break;
    case EK_Keller:
      strcpy(flapStr,"Keller");
    break; 
  }
};

void OledDisp::SetFan(int fanmode)
{
  sprintf(fanstr,"%d",fanmode);
};


void OledDisp::InitDisp()
{  
  //  Adafruit_SSD1306 OLdisp(OLED_RESET);
  // Serial.println("Init Display begin");
  if(!OLdisp.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS))
  {
    // Serial.println(F("SSD1306 allocation failed"));
  };

};

void OledDisp::DisplayVersion()
{
  OLdisp.clearDisplay();
  // set text color / Textfarbe setzen
  OLdisp.setTextColor(WHITE);
  OLdisp.setTextSize(0);
  OLdisp.setCursor(SCREEN_H_LEFT,0);
  OLdisp.print(__FILE__); 
  //OLdisp.setCursor(SCREEN_H_LEFT,20);
  //OLdisp.print("SWTEST :");
  //OLdisp.setCursor(SCREEN_H_LEFT+100,20);
  //OLdisp.print(SWTEST);
};


void OledDisp::UpdateDisp()
{
  // Adafruit_SSD1306 OLdisp(OLED_RESET);
  // Serial.println("UPDATE Init Display begin");
    
  // Display Layout 
  // Mode                  |Keller              |  
  // Temp LKS LKW          |LKS: 30.5  LKW: 10.2|
  // Temp Aussen Keller    |A:  -10.1  K:   12.2|
  // Flapstate Fanstate    |Keller     92%      |

  // Serial.println("UD 1");
  OLdisp.clearDisplay();
  // set text color / Textfarbe setzen
  OLdisp.setTextColor(WHITE);
  OLdisp.setTextSize(0);
  OLdisp.setCursor(SCREEN_H_LEFT,0);
  OLdisp.print("Mode: ");
  OLdisp.setTextSize(2);
  OLdisp.println(modeStr);
  // Serial.println("UD 2");

  OLdisp.setTextSize(0);
  OLdisp.setCursor(SCREEN_H_LEFT,19);
  //OLdisp.print("Kl:");
  OLdisp.println(flapStr);
  OLdisp.setCursor(SCREEN_H_MID,19);
  OLdisp.print("Fan: ");
  OLdisp.println(fanstr);
  
  OLdisp.setTextSize(0);
  OLdisp.setCursor(SCREEN_H_LEFT,31);
  OLdisp.print("LK S:");
  OLdisp.println(tempLKS);
  OLdisp.setCursor(SCREEN_H_MID,31);
  OLdisp.print("W: ");
  OLdisp.println(tempLKW);

  OLdisp.setTextSize(0);
  OLdisp.setCursor(SCREEN_H_LEFT,43);
  OLdisp.print("T  A: ");
  OLdisp.println(tempA);
  OLdisp.setCursor(SCREEN_H_MID,43);
  OLdisp.print("K: ");
  OLdisp.println(tempK);

  OLdisp.setTextSize(0);
  OLdisp.setCursor(SCREEN_H_LEFT,55);
  OLdisp.print("P: ");
  OLdisp.print(powerA);
  // OLdisp.print(" W");
  OLdisp.setCursor(SCREEN_H_MID,55);
  OLdisp.print("Q:");
  OLdisp.print(workA);
  //OLdisp.print("Wh");
  
  // OLdisp.print("Freie Zeile 1: ");
  
  // Serial.println("UD 2");
  OLdisp.display();  
  // Serial.println("UD 3");
};

void OledDisp::ClearDisp()
{
  //  Adafruit_SSD1306 OLdisp(OLED_RESET);
  // Serial.println("CLEAR Init Display begin");
  if(!OLdisp.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS))
  {
    // Serial.println(F("SSD1306 allocation failed"));
  };
  OLdisp.clearDisplay(); 
};
