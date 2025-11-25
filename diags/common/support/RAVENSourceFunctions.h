#pragma once

#include<UnisonDiag.h>

#include"RFCommonFunctions.h"
 
namespace RAVENFunctions
{
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaDSAs(
                               BoolS               enabMDsaIn,         // enable RF_MUXMOD_DSA_IN cal
                               BoolS               enabMDsaOut,        // enable RF_MUXMOD_DSA_OUT cal
                               BoolS               enabPDsaIn,         // enable RF_PORTMOD_DSA_IN cal
                               BoolS               enabPDsaOut,        // enable RF_PORTMOD_DSA_OUT cal
                               UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                               UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               RFSrcPathS          srcPath,            // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode
                               RFToneS             rfTone,             // RF_TONE_1 or RF_TONE_2, but not RF_TONE_BOTH
                               FloatS              genLevel,           // Source Level to perform DeltaDSA
                               FloatS              levelBelowNom,      // test level below genLevel
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctions::RFFunctionsMeterS   meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedPin,        // 0=All, from FFF
                               UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               enablePlot          // True=Plot
                            );

    // Restored the original U1909 usage signature back for TPRA compatibility with U1909 (U1909-UD20190901)
    void SourceCalDeltaDSAs(
                               BoolS               enabMDsaIn,         // enable RF_MUXMOD_DSA_IN cal
                               BoolS               enabMDsaOut,        // enable RF_MUXMOD_DSA_OUT cal
                               BoolS               enabPDsaIn,         // enable RF_PORTMOD_DSA_IN cal
                               BoolS               enabPDsaOut,        // enable RF_PORTMOD_DSA_OUT cal
                               UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                               UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               RFSrcPathS          srcPath,            // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode
                               RFToneS             rfTone,             // RF_TONE_1 or RF_TONE_2, but not RF_TONE_BOTH
                               FloatS              genLevel,           // Source Level to perform DeltaDSA
                               FloatS              levelBelowNom,      // test level below genLevel
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctions::RFFunctionsMeterS   meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedPin,        // 0=All, from FFF
                               UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               expandDlog,         // Expand the data log
                               BoolS               enablePlot          // True=Plot
                            );

    FloatS getSrcPathNomGain( FloatS freqS, FloatS1D nomGainS1D, FloatS1D nomFreqS1D);

} // namespace RAVENFunctions
