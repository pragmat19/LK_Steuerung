#ifndef TESTMEAS_H
#define TESTMEAS_H

#include "meas.h"


class TestMeas:public BaseMeas
{
private:
    int testcaseID;
    int teststep;

    void TestNachtlueften();
    void TestKellerHeizen();
    void TestKlappe();
        
public:
         TestMeas();
    void completeMeas();
    void setTestcase(int testcase);
    // BaseMeas* tempdata();

    // Get Methoden sollten weiter funktionieren 
    /*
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
    */
};

#endif // TESTMEAS_H
