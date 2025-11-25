#pragma once

#include <Unison.h>
#include <iostream>
#include 	<UTL_ModDemod.h>
#include "DlogMod.h"
#include "Routines.h"
#include "UTL_ModDemodNr5gCalc.h"
#include "UTL_ModDemodNr5gResults.h"


enum    WAVEFORMS_NR5G 
{
   NR5GTDD_100_CP256        = 0,    
   NR5G_SRESS_TB            = 1,   // STRESS test for Trigger BURST !  
   NR5G_SRESS_TBV3          = 2,    // STRESS test for Trigger Burst, when delayed enough, we get the ERROR for the burst size being smaller. 
   NR5G_RIGHT               = 3,
   NR5G_LEFT                = 4,
   NR5GTDD_50_CP256         = 5,
   NR5GTDD_80_CP256         = 6,    // WAVEFORM for ACLR testing, high sample rate for the reference. 
   NR5GTDD_35_CP64          = 7,
   NR5GTDD_45_CP16          = 8,
   NR5GTDD_70_QPSK          = 9,
   NR5GTDD_100_CP1024        = 10,
   NR5GTDD_20_CP1024        = 11,
 
};  typedef EnumS       <WAVEFORMS_NR5G>    WaveformsNr5g;

StringS     GetWaveform_NR5G(const WaveformsNr5g    &waveformsEnum, StringS     &waveformName);

NR5GEvmData DemodulateNR5G(WaveformsNr5g waveNameEnum, IntS triggerMode, IntS debugMode, IntS sampleDelay, BoolS dcOffset, BoolS configFromWave, BoolS enablePlot=false);

NR5GEvmData DemodulateNR5GPC(WaveformsNr5g waveNameEnum, IntS triggerMode, IntS debugMode, IntS sampleDelay, BoolS dcOffset);

NR5GEvmData DemodulateNR5G_ErrTest(WaveformsNr5g waveNameEnum, IntS triggerMode, IntS debugMode, IntS sampleDelay, BoolS dcOffset);