#pragma once

#include <Unison.h>
#include <iostream>
#include    <UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"
#include "unit_test/LtxSutMacros.h"

typedef  EnumS <DOT11AX_SIGNAL_BANDWIDTH>           Dot11Ax_bandwidth;
typedef  EnumS <DOT11AX_HE_LTF_LENGTH>              Dot11Ax_ltf_length;
typedef  EnumS <DOT11AX_CYCLIC_PREFIX_INTERVAL>     Dot11Ax_guard_interval;

enum  BinaryAxWave 
{
dot11ax_0_HESU20M_LTF_1X_CP_1_16            = 0,
dot11ax_0_HESU20M_LTF_2X_CP_1_8             = 1,
dot11ax_0_HESU20M_LTF_4X_CP_1_4             = 2,
dot11ax_0_HESU20M_LTF_2X_CP_1_16            = 3,
dot11ax_0_HESU20M_LTF_4X_CP_1_16            = 4,

dot11ax_1_HESU40M_LTF_1X_CP_1_16            = 5,
dot11ax_1_HESU40M_LTF_2X_CP_1_8             = 6,
dot11ax_1_HESU40M_LTF_4X_CP_1_4             = 7,
dot11ax_1_HESU40M_LTF_2X_CP_1_16            = 8,
dot11ax_1_HESU40M_LTF_4X_CP_1_16            = 9,

dot11ax_2_HESU80M_LTF_1X_CP_1_16            = 10,
dot11ax_2_HESU80M_LTF_2X_CP_1_8             = 11,
dot11ax_2_HESU80M_LTF_4X_CP_1_4             = 12,
dot11ax_2_HESU80M_LTF_2X_CP_1_16            = 13,
dot11ax_2_HESU80M_LTF_4X_CP_1_16            = 14,

dot11ax_7_HESU160M_LTF_1X_CP_1_16            = 15,
dot11ax_7_HESU160M_LTF_2X_CP_1_8             = 16,
dot11ax_7_HESU160M_LTF_4X_CP_1_4             = 17,
dot11ax_7_HESU160M_LTF_2X_CP_1_16            = 18,
dot11ax_7_HESU160M_LTF_4X_CP_1_16            = 19,

}; 
typedef  EnumS <BinaryAxWave> BINARYAXWAVE;


enum  Dot11AxWave 
{
dot11ax_11_HESU40M_298us_596us              = 0,
dot11ax_11_HESU40M_3998us_7995us            = 1,
dot11ax_11_HESU160M_271us_542us             = 2,
dot11ax_11_HESU160M_4990us_9980us           = 3,
dot11ax_0_HT20M_272us_276us                = 4,
dot11ax_0_VHT20M_276us_552us               = 5,
dot11ax_6_LEG20M_272us_544us               = 6,
dot11ax_7_HT40M_272us_544us                = 7,
dot11ax_9_VHT160M_276us_552us              = 8,
dot11ax_9_VHT40M_276us_552us               = 9,
dot11ax_9_VHT80M_276us_552us               = 10,
dot11ax_7_GHT20M_300us_600us               = 11,
dot11ax_7_GHT40M_300us_600us               = 12,
}; 
typedef  EnumS <Dot11AxWave> DOT11AXWAVE;

enum  Corruption
{
ZEROS                            = 0,
TRIGGER_FAILURE                  = 1,
NO_BURST                         = 2,
EVM_ARRAY_MATCH_ERR              = 3,
SAMPLE_RATE                      = 4,
GAUSS_NOISE_TEST                 = 5,
CARRIER_ROTATION_CHECK           = 6,
};

enum  Dot11AcWave 
{
dot11ac_0_HT20M_272us_276us                = 0,
dot11ac_0_VHT20M_276us_552us               = 1,
dot11ac_6_LEG20M_272us_544us               = 2,
dot11ac_7_HT40M_272us_544us                = 3,
dot11ac_9_VHT160M_276us_552us              = 4,
dot11ac_9_VHT40M_276us_552us               = 5,
dot11ac_9_VHT80M_276us_552us               = 6,
dot11ac_7_GHT20M_300us_600us               = 7,
dot11ac_7_GHT40M_300us_600us               = 8,
}; 
typedef  EnumS <Dot11AcWave> DOT11ACWAVE;


class Dot11EhtBeta2Test
{
    public: 
        Dot11EhtBeta2Test(){};
        ~Dot11EhtBeta2Test(){};

        Dot11AxWaveformData waveform;
        Dot11axDemodConfiguration config;
        Dot11axDemodOptions opts;
        OfdmEvmData results;

        void ehtBeta2SetupWaveform(StringS waveformName);
};



class Dot11AxTest: public DemodTest
{
public:
    Dot11AxTest(){};
    ~Dot11AxTest(){};
    
    
    FloatM corruptWaveform                        (Corruption errType);
    void setOptions                               (bool PilotMagnitudeTraining, bool PilotPhaseTraining, DOT11_EQUALIZER_TRAINING equalizerTraining, DOT11_TRIGGER syncMode);
    void addPhaseError                            (FloatS phaseShift);
    void prepareTimeDomainWaveData                (DOT11AXWAVE axWave);
    
    FloatM AxEvmTest();
    
    FloatM AxBandPowerTest();
    
    
private:
    Dot11AxWaveformData                           myWaveform;
    OfdmEvmData                                   results;
    Dot11axDemodConfiguration                     config;
    Dot11axDemodOptions                           options;

};

class Dot11AcTest: public DemodTest
{
public:
    Dot11AcTest(){};
    ~Dot11AcTest(){};
    
    
    FloatM corruptWaveform                          (Corruption errType);
    
    void addPhaseError                            (FloatS phaseShift);
    void prepareTimeDomainWaveData                (DOT11ACWAVE acWave);
    void setOptions(Dot11PilotTracking PILOTTRACKING, Dot11EqualizerTraining EQUALIZERTRAINING, Dot11Trigger SYNCHMODE );
    
    FloatM AcBandPowerTest();
    FloatM AcEvmTest();
    
private:
    Dot11OfdmWaveformData                           myWaveform;
    OfdmEvmData                                     results;
    Dot11acChannelType                              chanType;
    
    Dot11PilotTracking                               pilotTracking;
    Dot11EqualizerTraining                        equalizerTraining; 
    Dot11Trigger                                   synchronizationMode; 
    

};
