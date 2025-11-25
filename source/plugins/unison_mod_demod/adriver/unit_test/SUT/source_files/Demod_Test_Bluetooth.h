#pragma once

#include <Unison.h>
#include <iostream>
#include 	<UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"

enum  BTWave 
{
BTLE_PDU0x0F_1slot_32xOSRSrc              = 0,
BTLE_PDU0xAA_1slot_32xOSRSrc              = 1,
BTLE_0F_cmplxBluetoothLeCapture20dB       = 2,
BTLE_AA_cmplxBluetoothLeCapture20dB       = 3,

BTEDR_TestWaveTemp                        = 4, 

}; 
typedef  EnumS <BTWave> BTWAVE;

class BluetoothTest: public DemodTest
{
public:
    BluetoothTest(){};
    ~BluetoothTest(){};
    
    
    void prepareTimeDomainWaveData                (BTWAVE btWave);
    void prepareTimeDomainWaveDataEdr                (BTWAVE btWave);
    void addPhaseError                            (FloatS phaseShift);
    BluetoothLeDemodResults BTLeEvmTest();
    BluetoothEdrDemodResults BTEdrEvmTest();
   
    
    
    
    
private:
    
    BluetoothWaveformData       myBTWave;
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;
    
    BluetoothEdrDemodResults    resultsEdr;
    BluetoothEdrDemodOptions    optsEdr;

};



