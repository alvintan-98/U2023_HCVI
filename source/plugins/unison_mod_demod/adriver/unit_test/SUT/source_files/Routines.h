#pragma once

#include "Unison.h"
#include <UTL_ModDemod.h>
#include "profileTT.h"

#define AX_TESTS   0
#define AC_TESTS   100
#define LTE_TESTS   2000

bool IsEnvSet(const char* env);
bool IsLongRunEnvBuild();

class TestParameters
{
    public:
     TestParameters(){testNum = 0;};
    ~TestParameters(){};
    
    IntS testNum;
    std::map<StringS, FloatM> TestData;
    std::map<IntS, FloatM> limitTest;
    
    private:
    
    
};    
extern TestParameters EVMPARAMS;


class DemodTest
{
    public:
    DemodTest(){};
    ~DemodTest(){};
    
    void addCarrierRotation(FloatS degRot);
    void addNoise(FloatS sigma);
    void addNoise(FloatS sigma, unsigned Seed);
    
    void addMagnitudeErr();
    void addQuadErr(FloatS phaseShift);
    void resetToIdeal();
    
    private:
    
    
    protected:
    FloatM1D                            MeasuredTimeDomainWaveform;
    FloatM1D                            BBTimeDomainWaveform;
   
    
    
};
