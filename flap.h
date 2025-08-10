#ifndef FLAP_H
#define FLAP_H

typedef enum{
  EK_Undef,
  EK_Bypass_SigT0,
  EK_Bypass_12V,
  EK_Bypass_SigNL,
  EK_Bypass,
  EK_Keller_SigT0,
  EK_Keller_12V,
  EK_Keller_SigNL,
  EK_Keller
} E_statusKlappe;

class Klappe
{
private:
    E_statusKlappe StatusKlappe;
    E_statusKlappe StatusKlappeOld;
    E_lueftenState KLStateLueftenOld;

    int MoveTimer;
    int counterT0;
    int counterT1;
    int counterT2;
    int counterT3;
    int counterT4;
    
public:
    Klappe();
    void Zustand_Klappe(E_lueftenState StatusLueften);
    E_statusKlappe getState();
    void setKlappe(int zustand);    // 0: Automatik    1: Keller    2: LWZ
};


#endif // flap_h
