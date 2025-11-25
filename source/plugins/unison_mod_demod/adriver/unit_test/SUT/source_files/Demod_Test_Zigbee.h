#pragma once

#include <Unison.h>
#include <iostream>
#include 	<UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"

enum  ZigbeeWave 
{
ZigBeeOqpsk_16MFS_8192samp              = 0,
ZigBeeOqpsk_16MFS_8192samp_burstDC50    = 1,

}; 
typedef  EnumS <ZigbeeWave> ZIGBEEWAVE;

class ZigbeeTest: public DemodTest
{
public:
    ZigbeeTest(){};
    ~ZigbeeTest(){};
    
    
    void prepareTimeDomainWaveData                (ZIGBEEWAVE zigbeeWave);
    void addPhaseError                            (FloatS phaseShift);
    FloatM zigbeeEvm(ZigBeeFreqCorrectionS correction);
    
    
    
    
private:
     
    ZigbeeWaveformData  myWaveform;
    ZigbeeEvmData       results;

};



