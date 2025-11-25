#pragma once

#include<UnisonDiag.h>

#include"RFCommonFunctions.h"
 
namespace REDDRAGONFunctions
{
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalGain(
                               UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               UnsignedS           selectedPath,       // In CalMode: 0=all 1..4 = RF_SRC_PATH_1..4 , ignored in VrfMode 
                               FloatS              levelBelowNomCal,   // move all CalVrf Levels down by this amount
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               UnsignedS           selectedToneMode,   // 1=RF_SOURCE_CW, 2=RF_SOURCE_2TONE needed for DefineSetup and GetPortList
                               FloatS              meterDelay,         // Before Measurement
                               UnsignedS           selectedMeterType,  // 1 = PowerMeter, 2 = Digitizer, 3 = Detector 
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedFreq,       // 0=All from FFF
                               FloatS              nomTolS  ,          // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
                               BoolS               expandDlog,         // Expand the data log
                               BoolS               enablePlot,          // True=Plot All levels or selected level
                               BoolS               DoDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False)             
                               );

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaGainDSAs(
                               BoolS               enabMDsaIn,         // enable RF_MUXMOD_DSA_IN cal
                               BoolS               enabMDsaOut,        // enable RF_MUXMOD_DSA_OUT cal
                               BoolS               enabPDsaIn,         // enable RF_PORTMOD_DSA_IN cal
                               BoolS               enabPDsaOut,        // enable RF_PORTMOD_DSA_OUT cal
                               UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                               UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               UnsignedS           selectedToneMode,   // 1=CW 1Tone or 2=2TONE
                               FloatS              levelBelowNom,      // test level below genLevel
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctions::RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               enablePlot,         // True=Plot
                               BoolS               DoDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False) 
                            );

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaDigPot(
                               UnsignedS           startDigPotCode,       
                               UnsignedS           endDigPotCode,       
                               UnsignedS           refDigPotCode,       
                               UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               RFSrcPathS          srcPath,            // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode
                               UnsignedS           selectedToneMode,   // 1=CW 1Tone or 2=2TONE
                               UnsignedS           selectedLevel,      // Source Level Number to perform DeltaPA
                               FloatS              levelBelowNom,      // test level below genLevel
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctions::RFFunctionsMeterS   meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               enablePlot,         // True=Plot
                               BoolS               DoDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False) 

                              );



//    //-------------------------------------------------------------------------------------------------
//    FloatM1D DigitizerIncidentReadPower( PinML srcPins);
//    
//    //-------------------------------------------------------------------------------------------------
//    void DigitizerIncidentSetup(  PinML srcPins, FloatS msrLevel, FloatS srcFreq);
//    
    //-------------------------------------------------------------------------------------------------
    FloatS getSrcPathNomGain( RFSrcPathS srcPath, FloatS freqS, RFSetupModeS rfToneSetup, UnsignedS genOptS);
  
    //-------------------------------------------------------------------------------------------------
    FloatS getSrcPathNomLevelOut( RFSrcPathS srcPath, FloatS freqS);

    //-------------------------------------------------------------------------------------------------
    FloatS getMsrIncidentPathNomGain( RFRcvPathS msrPath, FloatS freqS);

    //-------------------------------------------------------------------------------------------------
    FloatS getMsrPathNomGain( RFRcvPathS msrPath, FloatS freqS);

    //-------------------------------------------------------------------------------------------------
    void getCalSrcPathInOutLevels( /*in args*/ RFSrcPathS calPathS, FloatS freqS, RFSetupModeS toneModeS,  UnsignedS genOptS, FloatS levelBelowNomS,
                               /*return args*/ FloatS& calPathExpGainS, FloatS& calPathGenLevelInS, FloatS& calPathSrcLevelOutS);


 
    //-------------------------------------------------------------------------------------------------
    RFSrcPathS getDSASrcPath( int dsa);

    //-------------------------------------------------------------------------------------------------
    FloatM1D getSrcPathGainCalfactors( PinML srcPorts, RFSrcPathS srcPath, UnsignedS ToneMode, UnsignedS GenOpt, UnsignedS levelS, FloatS freqS);

    //-------------------------------------------------------------------------------------------------
    FloatS1D getSrcPathLevels(RFSrcPathS srcPath);
    
    //-------------------------------------------------------------------------------------------------
    BoolS ZeroDeltaCalfactors();

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaGainGen(
                               UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               FloatS              levelBelowNomCal,   // move all CalVrf Levels down by this amount
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               FloatS              meterDelay,         // Before Measurement
                               UnsignedS           selectedMeterType,  // 1 = PowerMeter, 2 = Digitizer, 3 = Detector 
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedFreq,       // 0=All from FFF
                               FloatS              nomTolS  ,          // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
                               BoolS               expandDlog,         // Expand the data log
                               BoolS               enablePlot,          // True=Plot All levels or selected level
                               BoolS               DoDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False)             
                               );


} // namespace REDDRAGONFunctions
