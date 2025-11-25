#pragma once

#include<UnisonDiag.h>

#include"RFCommonFunctions.h"
 
namespace RFFunctions
{

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalVrfGain(
                               BoolS               inCalMode,          // True=CalMode False=VerifyMode
                               UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               RFSrcPathS          srcPath,            // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode 
                               RFToneS             rfTone,             // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH  
                               FloatS1D            srcLevelsS1D,       // srcLevels[numLevels] = { 0.0, 4.0, 7.0, 10.0, 13.0} lowest to highest Cal Levels                                                                         
                               FloatS              levelBelowNomCal,   // move all CalVrf Levels down by this amount
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               RFSetupModeS        toneMode,           // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector 
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedPin,        // 0=All from FFF
                               UnsignedS           selectedLevel,      // 0=All from FFF
                               UnsignedS           selectedFreq,       // 0=All from FFF
                               FloatS1D            nomTolS1D,          // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
                               BoolS               expandDlog,         // Expand the data log
                               BoolS               enablePlot          // True=Plot level1 or selected level
                               );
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
                               RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedPin,        // 0=All, from FFF
                               UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               enablePlot          // True=Plot
                            );
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaDigPot(
                            );
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaGain(
                            );


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceMeasureLoopPins(
                            PinML        srcPins,        // Pins to Loop one at time
                            PinML        adjPins,        // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4                            
                            BoolS        adjActive,      // True=Active False=Disabled
                            RFToneS      rfTone,         // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                            RFSetupModeS toneMode,       // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                            //RFSourceSetupMosplitdeS RFSourceSetup, // RF_SOURCE_SETUP_CW, RF_SOURCE_SETUP_2TONE
                            UnsignedS     genOpt,        // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                            //RFGeneratorS genID,        // RF_GENERATOR_1..5 .......Overload this be UnsignedS Generator Option 1[1tone]..2[2Tone]
                            RFSrcPathS   srcPath,        // RF_SRC_PATH_1..19
                            FloatS       srcLevel,       // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                            FloatS       srcFreq,        // Hertz
                            IntS         MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
                            BoolS        MGnEn,          // Mux Gain: True=Thru, False=Gain
                            IntS         MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
                            IntS         PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
                            BoolS        PGnEn,          // Mux Gain: True=Thru, False=Gain
                            IntS         PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
                            IntS         PDsaOutCode,    // Port DSA Output Code:  0..N
                            FloatS       srcDelay,       // Before Measurement
                            BoolS        useALB,         // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                            FloatS       lbDelay,        // Delay in seconds after loadboard connection
                            BoolS        loop,           // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                            BoolS        usePushBut,     // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                            RFFunctionsMeterS meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                            UnsignedS    avgNum,         // Number of Digitizer or Detector readings averaged

                            FloatS1D     StartStopStepFreq, 
                            FloatS1D     StartStopStepLevel,
                            BoolS        debug,
                            FloatS       debugLevel, 
                            BoolS        plot, 
                            BoolS        savePlot, 
                            StringS      PlotFUllFileName,
                            BoolS        doGain,
                            RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
                            FloatS       expGain            // Nominal or measured Gain Frequency at another level
                        );
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    ArrayOfFloatS2D SourceMeasureLoopLevelFreq(
                            PinML        srcPins,            // Parallel Pins
                            PinML        adjPins,            // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4 
                            BoolS        adjActive,          // True=Active False=Disabled
                            RFToneS      rfTone,             // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                            RFSetupModeS toneMode,           // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                            UnsignedS     genOpt,            // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                            RFSrcPathS   srcPath,            // RF_SRC_PATH_1..19
                            FloatS       srcLevel,           // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                            FloatS       srcFreq,            // Hertz
                            IntS         MDsaInCode,         // Mux DSA Input Code: 0..N, -1 Not Applicable
                            BoolS        MGnEn,              // Mux Gain: True=Thru, False=Gain
                            IntS         MDsaOutCode,        // Mux DSA Output Code: 0..N, -1 Not Applicable
                            IntS         PDsaInCode,         // Port DSA Input Code: 0..N, -1 Not Applicable
                            BoolS        PGnEn,              // Mux Gain: True=Thru, False=Gain
                            IntS         PPADigPotCode,      // Port PA Code: 127..255 0=NoChange
                            IntS         PDsaOutCode,        // Port DSA Output Code:  0..N
                            FloatS       meterDelay,         // Before Measurement
                            BoolS        useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                            FloatS       lbDelay,            // Delay in seconds after loadboard connection
                            BoolS        loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                            BoolS        usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                            RFFunctionsMeterS    meterType,  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                            UnsignedS    meterAvgN,          // Number of Digitizer or Detector readings averaged

                            FloatS1D     StartStopStepFreq,  // Array( StartFreq, StopFreq, StepFreq) Hertz
                            FloatS1D     StartStopStepLevel, // Array( StartLevel, StopLevel, StepLevel) dBm
                            BoolS        debug,              // True = stop at specified debugLevel
                            FloatS       debugLevel,         // level to stop at in dBm
                            BoolS        plot,               // 
                            BoolS        savePlot,           // True = save to PlotFUllFileName
                            StringS      PlotFUllFileName,   // Directory path and file name to save the plot
                            BoolS        doGain,             // measure gain(db) instead of output power(dBm)                        
                            RFNominalCalFactorS nomCalFac,   // RF_NOMINAL_CAL_FACTOR_NONE ...
                            FloatS       expGain             // Nominal or measured Gain Frequency at another level
                         );

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    BoolS SourceConnect( 
                            PinML        srcPins, 
                            //RFSourceSetupMosplitdeS RFSourceSetup, // RF_SOURCE_SETUP_CW, RF_SOURCE_SETUP_2TONE
                            BoolS        useALB,        // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                            FloatS       lbDelay,       // Delay in seconds after loadboard connection
                            BoolS        loop,          // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                            BoolS        usePushBut,    // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                            RFFunctionsMeterS meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector 
                        );


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    BoolS SourceConnectWPortPair( 
                            PinML        srcPins, 
                            PinML        msrPins, 
                            //RFSourceSetupMosplitdeS RFSourceSetup, // RF_SOURCE_SETUP_CW, RF_SOURCE_SETUP_2TONE
                            BoolS        useALB,        // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                            FloatS       lbDelay,       // Delay in seconds after loadboard connection
                            BoolS        loop,          // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                            BoolS        usePushBut,    // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                            RFFunctionsMeterS meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector 
                        );

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    BoolS SourceDefineSetup( 
                           PinML        srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                           PinML        adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                           BoolS        adjActive, // True=Active False=Disabled
                           RFSetupModeS toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                           //RFSourceSetupMosplitdeS RFSourceSetup, // RF_SOURCE_SETUP_CW, RF_SOURCE_SETUP_2TONE
                           UnsignedS    genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                           //RFGeneratorS genID,    // RF_GENERATOR_1..5 .......Overload this be UnsignedS Generator Option 1[1tone]..2[2Tone]
                           RFFunctionsMeterS    meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector  
                           );

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    BoolS SourceDefineSetupWPortPair( 
                           PinML        srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                           PinML        adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                           BoolS        adjActive, // True=Active False=Disabled
                           PinML        msrPins,   //Measure pins for measurement with the partner port, used only if meterType == RF_DIG_PORT_PAIR
                           RFSetupModeS toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                           //RFSourceSetupMosplitdeS RFSourceSetup, // RF_SOURCE_SETUP_CW, RF_SOURCE_SETUP_2TONE
                           UnsignedS    genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                           //RFGeneratorS genID,    // RF_GENERATOR_1..5 .......Overload this be UnsignedS Generator Option 1[1tone]..2[2Tone]
                           RFFunctionsMeterS    meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector  
                           );


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    // 4) SourceDefineSetup
    FloatS1D SourceMeasureGain(
                                    PinML        srcPins,  // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                    RFToneS      rfTone,   // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                                    RFSrcPathS   srcPath,  // RF_SRC_PATH_1..19
                                    FloatS       srcLevel, // dBm: Source Output Level
                                    FloatS       srcFreq,  // Hertz
                                    IntS         MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                                    BoolS        MGnEn,    // Mux Gain: True=Thru, False=Gain
                                    IntS         MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
                                    IntS         PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                                    BoolS        PGnEn,    // Mux Gain: True=Thru, False=Gain
                                    IntS         PPADigPotCode,      // Port PA Code: 127..255 0=NoChange
                                    IntS         PDsaOutCode,    // Port DSA Output Code:  0..N
                                    FloatS       srcDelay,  // Before Measurement
                                    RFFunctionsMeterS    meterType,  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                    UnsignedS    avgNum,    // Number of Digitizer or Detector readings averaged
                                    RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
                                    FloatS       expGain,   // Nominal or measured Gain Frequency at another level
                                    IntS        genOpt = UTL_VOID,
                                    PinML       msrPins = UTL_VOID,
                                    BoolS       doDDC = false
                                    );


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    // 4) SourceDefineSetup
    FloatS1D SourceMeasure(
                                        PinML        srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                        RFToneS      rfTone,    // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                                        RFSrcPathS   srcPath,   // RF_SRC_PATH_1..19
                                        FloatS       genLevel,  // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                                        FloatS       genFreq,   // Hertz
                                        IntS         MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                                        BoolS        MGnEn,     // Mux Gain: True=Thru, False=Gain
                                        IntS         MDsaOutCode,   // Mux DSA Output Code: 0..N, -1 Not Applicable
                                        IntS         PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                                        BoolS        PGnEn,     // Mux Gain: True=Thru, False=Gain
                                        IntS         PPADigPotCode, // Port PA Code: 127..255 0=NoChange
                                        IntS         PDsaOutCode,   // Port DSA Output Code:  0..N
                                        FloatS       srcDelay,  // Before Measurement
                                        RFFunctionsMeterS    meterType,   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                                        UnsignedS    avgNum,     // Number of Digitizer or Detector readings averaged
                                        IntS        genOpt = UTL_VOID,
                                        PinML       msrPins = UTL_VOID,
                                        BoolS       doDDC = false
                            );

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    // 4) SourceDefineSetup
    FloatS1D SourceMeasureM1DGain(
                                    PinML        srcPins,  // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                    RFToneS      rfTone,   // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                                    RFSrcPathS   srcPath,  // RF_SRC_PATH_1..19
                                    FloatM1D     srcLevel, // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                                    FloatM1D     srcFreq,  // Hertz
                                    IntS         MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                                    BoolS        MGnEn,    // Mux Gain: True=Thru, False=Gain
                                    IntS         MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
                                    IntS         PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                                    BoolS        PGnEn,    // Mux Gain: True=Thru, False=Gain
                                    IntS         PPADigPotCode,      // Port PA Code: 127..255 0=NoChange
                                    IntS         PDsaOutCode,    // Port DSA Output Code:  0..N
                                    FloatS       srcDelay,  // Before Measurement
                                    RFFunctionsMeterS    meterType,  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                    UnsignedS    avgNum,    // Number of Digitizer or Detector readings averaged
                                    RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
                                    FloatM1D     expGain   // Nominal or measured Gain Frequency at another level
                                    );



    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    // 4) SourceDefineSetup
    FloatS1D SourceM1DMeasure(
                                        PinML        srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                        RFToneS      rfTone,    // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                                        RFSrcPathS   srcPath,   // RF_SRC_PATH_1..19
                                        FloatM1D     genLevel,  // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                                        FloatM1D     genFreq,   // Hertz
                                        IntS         MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                                        BoolS        MGnEn,     // Mux Gain: True=Thru, False=Gain
                                        IntS         MDsaOutCode,   // Mux DSA Output Code: 0..N, -1 Not Applicable
                                        IntS         PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                                        BoolS        PGnEn,     // Mux Gain: True=Thru, False=Gain
                                        IntS         PPADigPotCode, // Port PA Code: 127..255 0=NoChange
                                        IntS         PDsaOutCode,   // Port DSA Output Code:  0..N
                                        FloatS       srcDelay,  // Before Measurement
                                        RFFunctionsMeterS    meterType,   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                                        UnsignedS    avgNum     // Number of Digitizer or Detector readings averaged
                            );

    //-------------------------------------------------------------------------------------------------
    FloatM1D DigitizerIncidentReadPower( PinML srcPins);
    
    //-------------------------------------------------------------------------------------------------
    FloatM1D DigitizerIncidentReadPowerDDC( PinML srcPins); 

    //-------------------------------------------------------------------------------------------------
    FloatM1D DigitizerIncidentRFReadPower( PinML srcPins );   

    //-------------------------------------------------------------------------------------------------
    void DigitizerIncidentSetup(  PinML srcPins, FloatS msrLevel, FloatS srcFreq, FloatS VecDSAAtten, FloatS IFDSAAtten, int code = 0, FloatS loOffset = 288.0e6, RFFilterTypeS filterType = RF_FILTER_LOW_PASS,  FloatS ifFltF = 1000.0e6,  FloatS diplxF = 400.0e6, FloatS digFs = 384.0e6, UnsignedS digNs = 10000, FloatS digFltF = 1000.0e6, BoolS doDDC = false, UnsignedS deciRatio = 256, UnsignedS deciNs = 150, UnsignedS powAvg = 48  );

    //-------------------------------------------------------------------------------------------------
    void DigitizerLoopbackSetup(  PinML srcPins, PinML msrPins, FloatS msrLevel, FloatS srcFreq, FloatS VecDSAAtten, FloatS IFDSAAtten, int code = 0, FloatS loOffset = 388.0e6, RFFilterTypeS filterType = RF_FILTER_LOW_PASS,  FloatS ifFltF = 1000.0e6,  FloatS diplxF = 400.0e6, FloatS digFs = 384.0e6, UnsignedS digNs = 10000, FloatS digFltF = 400.0e6, BoolS doDDC = false, UnsignedS deciRatio = 256, UnsignedS deciNs = 150, UnsignedS powAvg = 48  );
    
    //-------------------------------------------------------------------------------------------------
    void DigitizerSetIncidentIFDSA( PinML srcPins, FloatS IFDSAAtten);

    void plotXY(FloatS2D XYdata );
    StringS1D createHeaderFile(IntS col, IntS row, StringS colZero, StringS otherCol,  FloatS1D StartStopStepLevel);
    FloatS1D ConvertM1DtoS1D( FloatM1D arrayM1D);
    
    //Debug retrieval
    FloatM2D getTdAryPrior_pwrAvgs();
    FloatM2D getTdAryLast_pwrAvgs();
    
    extern FloatM2D tdAryPrior_pwrAvgs;
    extern FloatM2D tdAryLast_pwrAvgs;

    
} // namespace RFFunctions