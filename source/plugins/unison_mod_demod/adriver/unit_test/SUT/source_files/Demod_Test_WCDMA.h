#pragma once

#include <Unison.h>
#include <iostream>
#include 	<UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"

enum  WcdmaWave 
{
WCDMA_TC3_1SLOT_4xOsr              = 0,

}; 
typedef  EnumS <WcdmaWave> WCDMAWAVE;

class WCDMATest: public DemodTest
{
public:
    WCDMATest(){};
    ~WCDMATest(){};
    
    
    void prepareTimeDomainWaveData                (WCDMAWAVE wcdmaWave);
    StringS getWaveformWCDMA                      (WCDMAWAVE wcdmaWave, StringS &waveformName);
    FloatM wcdmaEvm();
    
    
    
    
private:
     
    WcdmaWaveformData  myWaveform;
    WcdmaEvmData       results;

};



