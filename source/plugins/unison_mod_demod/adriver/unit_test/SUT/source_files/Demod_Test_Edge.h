#pragma once

#include <Unison.h>
#include <iostream>
#include 	<UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"

enum  EdgeWave 
{
EDGE_156Symbols_OSR32_etsiFilter_pwrmask_slot0              = 0,

}; 
typedef  EnumS <EdgeWave> EDGEWAVE;

class EDGETest: public DemodTest
{
public:
    EDGETest(){};
    ~EDGETest(){};
    
    
    void prepareTimeDomainWaveData                (EDGEWAVE edgeWave);
    StringS getWaveformEDGE                      (EDGEWAVE edgeWave, StringS &waveformName);
    FloatM edgeEvm();
    IntS findBurst();
    FloatM1D edgeEvmExtended();
    
    
    
private:
     
    EdgeWaveformData  myWaveform;
    EdgeEvmData       results;

};



