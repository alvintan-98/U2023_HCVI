#include "RFSourceFunctions.h"
#include "common/support/RFMacrosFunctions.h"
#include "RAVENSourceFunctions.h"

#include "RFCalTestIDRegistry.h"    // DCV TestIDs
#include "raven_cal_object.h"
#include "raven_cal_object.h"

using namespace std;
using namespace DCV;
using namespace RAVEN;
using namespace RFFunctions;



namespace RAVENFunctions
{

    // Delta DSA Path Gain Plots
    static int gplotDeltaWidth = 19;       // 0=Xaxis, 1..16=Ports, 17=LoLimit, 18=HiLimits
    static int gplotDeltaLength = 513;     // 128/DSA x4
    static double gplotDeltaEmptyVal = 0.1;
    static FloatS2D gplotDeltaS2D(gplotDeltaWidth, gplotDeltaLength, gplotDeltaEmptyVal);
    static StringS1D gplotDeltaSuffixS1D(gplotDeltaWidth, "");

    // Path Gain Plots
    static int gplotGainWidth = 19;         // 0=Xaxis, 1..16=Ports, 17=LoLimit, 118=HiLimits
    static int gplotGainLength = 4051;     // (14.70-10.75)GHz/1MHz = 4050, 0=0..<1MHz, 1=14.701GHz etc, 4050=14.75GHz
    static double gplotGainEmptyVal = 0.1;
    static FloatS2D gplotGainS2D(gplotGainWidth, gplotGainLength, gplotGainEmptyVal);
    static StringS1D gplotGainSuffixS1D(gplotGainWidth, "");

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalVrfGain(
       BoolS               inCalMode,          // True=CalMode False=VerifyMode
       UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
       RFSrcPathS          srcPath,            // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode
       RFToneS             rfTone,             // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
       FloatS1D            srcLevelsS1D,       // srcLevelsS1D[numLevels] = { 0.0, 4.0, 7.0, 10.0, 13.0} lowest to highest Cal Levels
       FloatS              levelBelowNom,      // move all CalVrf srcLevelsS1D down by this amount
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
       FloatS1D            nomGainS1D,         // In CalMode:Gains at nomFreqS1D, In VrfMode: 0
       FloatS1D            nomFreqS1D,         // Freqs for nomGainS1D, low to high, Cal Frequencies must be between [0] and [1] for now ... later multiple points using PWL
       FloatS1D            nomTolS1D,          // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
       BoolS               expandDlog,         // Expand the data log
       BoolS               enablePlot          // True=Plot level1 or selected level
       )
    {
        TRACE_COUT << "\nSourceCalVrfGain( " << inCalMode << ", "  << genOpt << ", "  << srcPath << ", "  << rfTone << ", "  << srcLevelsS1D << ", "  << levelBelowNom << ", "  << useALB << ", "
           << lbDelay << ", "  << loop << ", "  << usePushBut << ", "  << adjActive << ", "  << toneMode << ", "  << meterDelay << ", "  << meterType << ", "  << meterAvgN << ", "
           << selectedPin << ", "  << selectedLevel << ", "  << selectedFreq << ", "  << nomGainS1D << ", "  << nomFreqS1D << ", "  << nomTolS1D << ", "  << expandDlog << ", "  << enablePlot << ") ENTER " << endl;

        RFSetupModeS RFSetup;
        StringS commentString;
        int pinIndex;
        PinML srcPins;
        PinML adjPins;
        IntS numPins;
        int freqIndex;
        double freq;
        int testID = 1000;
        double pathNomGain;
        RFCalPortFreqList *pCalList;
        StringS PlotFileName;
        StringS PlotTitle;
        StringS YLabel;
        const int numLevels = 5;

        // Adjust srcLevelsS1D based on levelBelowNom
        UnsignedS numLevelsS = srcLevelsS1D.GetSize();
        for( int levelIndex = 0; levelIndex < numLevelsS; levelIndex++ )
        {
            srcLevelsS1D[levelIndex] -= levelBelowNom;
        }

        // Use DCV datalogger Base TestIDs
        pDatalogger->useRegistry(localRegistry);

        // Turn off the 6-8 GHz source in the RAVENAutoLoadBoard
        RF.SetAutoCalLoadBoardExternalSourceOff();

        // Test title
        if(inCalMode)
        {
            DLOG_TITLE("RFCalScalarSource_Absolute");
        }
        else
        {
            DLOG_TITLE("RFVrfScalarSource");
        }
        DLOG_MESSAGE(1, "Non-DDC");


        RFSetup = RF_SOURCE_CW;
        StringS SetupModeString = "CW   ";

        //-----------------
        // GET PORT LIST
        //-----------------

        pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY);
        UnsignedS numPinSets = pCalList->size();
        if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;

        //-----------------
        // LOOP PORTLIST
        //-----------------

        for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
             calListIter != pCalList->end();
             ++calListIter )
        {
            TestFreqPortStructure calStruct = (*calListIter);

            srcPins = calStruct.Ports;
            numPins = srcPins.GetNumPins();
            adjPins = calStruct.AdjacentPorts;

            PinM srcPin1 = srcPins[0];
            PinM srcPin2 = srcPins[0];
            if(numPins > 1) srcPin2 = srcPins[1];
            IntS Port1NumI = IntS(getChanFromPinM(srcPin1));
            IntS Port2NumI = IntS(getChanFromPinM(srcPin2));
            bool isSelectedPin = (selectedPin == IntS(getChanFromPinM(srcPin1)) || selectedPin == IntS(getChanFromPinM(srcPin2)));
            if(selectedPin != 0  && !isSelectedPin)
            {
                cout << "Skipping Ports " << srcPins << endl;
                continue;
            }


            //------------------------
            // Connect to Source Pins
            //------------------------
            BoolS  isCon = SourceConnect(
               srcPins,
               useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
               lbDelay,   // Delay in seconds after loadboard connection
               loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
               usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
               meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
               );

            //------------------------
            // Define the Source Setup
            //------------------------
            BoolS isDef = SourceDefineSetup(
               srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
               adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
               adjActive, // True=Active False=Disabled
               toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
               genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
               meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
               );


            //-----------------
            // LOOP Level
            //-----------------

            int numFreqs = calStruct.FrequencyList.GetSize();
            FloatS1D actualSrcPathGainS1D(numFreqs);

            for( int levelIndex = 0; levelIndex < numLevels; levelIndex++ )
            {
                bool isSelectedLevel = (selectedLevel == levelIndex + 1);
                if(selectedLevel != 0  && !isSelectedLevel)
                {
                    cout << "Skipping Level " << levelIndex + 1 << endl;
                    continue;
                }
                //-----------------
                // LOOP FREQUENCIES
                //-----------------

                for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                {
                    FloatM freqM = calStruct.FrequencyList[freqIndex];
                    FloatS freqS = freqM[SITE_1];
                    FloatS srcFreq = freqS;

                    // Skip Frequencies out of range
                    UnsignedS numNomFreqs = nomFreqS1D.GetSize();
                    FloatS nomHiFreqS = nomFreqS1D[numNomFreqs - 1];
                    FloatS nomLoFreqS = nomFreqS1D[0];
                    if(freq < nomLoFreqS || freq > nomHiFreqS)
                    {
                        cout << "Skipping freq " << freq << "Hz Out of range!" << endl;
                        continue;
                    }

                    IntS freqMHzNumS = (unsigned int)(freq / 1.0e6);

                    FloatS srcLevelS = srcLevelsS1D[levelIndex];

                    FloatS nomSrcPathGainS = getSrcPathNomGain(freqS, nomGainS1D, nomFreqS1D);
                    FloatS expGainS = nomSrcPathGainS;
                    if(levelIndex > 0)
                    {
                        // use the actual path gains from the previous level later to determine the generator levels
                        expGainS = nomSrcPathGainS = actualSrcPathGainS1D[freqIndex];
                    }

                    //RFDIAG.SetDebug(RF_DEBUG_INFO);

                    RFNominalCalFactorS nomCalFac = inCalMode ? RF_NOMINAL_CAL_FACTOR_NONE : RF_NOMINAL_CAL_FACTOR_NONE;

                    //-------------------------
                    // Measure Source Path Gain
                    //-------------------------
                    FloatS1D srcGainS1D;
                    if(IS_TESTER)
                    {
                        srcGainS1D = SourceMeasureGain(
                           srcPins,     // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                           rfTone,      // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                           srcPath,     // RF_SRC_PATH_1..19
                           srcLevelS,   // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                           srcFreq,     // Hertz
                           0,           //MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
                           false,       //MGnEn,          // Mux Gain: True=Thru, False=Gain
                           0,           //MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
                           0,           //PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
                           false,       //PGnEn,          // Mux Gain: True=Thru, False=Gain
                           0,           //PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
                           0,           //PDsaOutCode,    // Port DSA Output Code:  0..N
                           meterDelay,  // Before Measurement
                           meterType,   // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                           meterAvgN,   // Number of Digitizer or Detector readings averaged
                           nomCalFac,   // RF_NOMINAL_CAL_FACTOR_NONE ...
                           expGainS     // Nominal or measured Gain Frequency at another level
                           );
                    }
                    else
                    { // Sim
                        for( int pinIndex; pinIndex < numPins; pinIndex++ )
                        {
                            srcGainS1D[pinIndex] = srcLevelS;
                        }
                    }

                    // Remember the PathGain of one Pin at this frequency - save for use at next higher levels by all pins
                    actualSrcPathGainS1D[freqIndex] = srcGainS1D[0]; // TODO - do level 1 twice to get actual gain

                    //-----------------
                    // GET LIMITS
                    //-----------------

                    FloatS dlogTargetS = getSrcPathNomGain(freqS, nomGainS1D, nomFreqS1D);
                    FloatS dlogLoLimS  = dlogTargetS - nomTolS1D[0];
                    FloatS dlogHiLimS  = dlogTargetS + nomTolS1D[0];
                    FloatS dlogExS = 0.0;

                    //-----------------
                    // DATALOG
                    //-----------------

                    // comment string
                    if(inCalMode) // Cal
                    {
                        commentString = "Cal factor SrcGain Scalar LvlOut[" + IntS(levelIndex + 1).GetText() + "]=" + srcLevelS.GetText() + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz");
                    }
                    else // Vrf
                    {
                        commentString = "Vrf Error SrcGain Scalar LvlOut[" + IntS(levelIndex + 1).GetText() + "]=" + srcLevelS.GetText() + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz");
                    }

                    // datalog and save calfactors
                    testID = freqMHzNumS + levelIndex * 100000;
                    for( pinIndex = 0; pinIndex < numPins; pinIndex++ )
                    {
                        // pin values
                        PinM dlogPort = srcPins[pinIndex];
                        int dlogPortNum = getChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 8) dlogPortNum = 0;
                        double dlogValue = srcGainS1D[pinIndex];
                        if(IS_SIM)
                        {
                            dlogValue += dlogPortNum / 2;
                        }
                        // datalog
                        bool thisPass = false;
                        DLOG_VAL(testID, srcPins[pinIndex], dlogValue, dlogTargetS, dlogLoLimS, dlogHiLimS, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR)

                        // save calfactor
                        if(inCalMode)
                        {
                            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN;
                            pCalObject->Set(factorTypeS, dlogPortNum, levelIndex + 1, 0, 0, 0, 0, 0, 0, freq, &dlogValue);
                        }

                        // show additional info in Factory Mode
                        if(expandDlog == true || thisPass == false)
                        {
                            StringS dlogMessage =       StringS("                                      Src Out Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                               + StringS("                                      Nom Path Gain      = ") + nomSrcPathGainS.GetText() + StringS(" dB\n")
                               + StringS("                                      Exp Path Gain      = ") + expGainS.GetText() + StringS(" dB\n")
                               + StringS("                                      Meas Path Gain     = ") + FloatS(srcGainS1D[pinIndex]).GetText() + StringS(" dBm");
                            DLOG_MESSAGE(0, dlogMessage);
                        }

                        // collect the plot data for level1 or the selected level
                        if((selectedLevel != 0 && levelIndex + 1 == selectedLevel) || (selectedLevel == 0 && levelIndex == 0))
                        {

                            int plotMHzNum = freqMHzNumS - 10700; if(plotMHzNum < 0) plotMHzNum = 0;

                            // The array has 4050 possible plotMHzNum's so there will be a place for each possible frequency
                            gplotGainS2D[0][plotMHzNum] = double(freqS);      // x-axis frequency
                            gplotGainS2D[dlogPortNum][plotMHzNum] = dlogValue;           // y-axis Path Gain factor
                            gplotGainS2D[gplotGainWidth - 2][plotMHzNum] = double(dlogLoLimS);  // y-axis Lo Limit
                            gplotGainS2D[gplotGainWidth - 1][plotMHzNum] = double(dlogHiLimS);  // y-axis hi limit

                        }

                    } // for( pinIndex

                } // end for (freqIndex

                DLOG_MESSAGE(0, "");

            } // levelIndex

            IF_TESTER RF.Terminate(srcPins);

        } // end for (calListIter

        //-----------------
        // PLOT
        //-----------------

        // Write the plot
        UnsignedS plotLevel = 1;
        if(selectedLevel > 0)
        {
            plotLevel = selectedLevel;
        }
        if(inCalMode)
        {
            PlotFileName = "RF CalScaSrcLvl" + plotLevel.GetText();
            PlotTitle = "RF Cal Sca Src Lvl" + plotLevel.GetText() + " " + FloatS(srcLevelsS1D[plotLevel - 1]).GetText() + "dBm";
            YLabel = "RFGain Cal Factors (dB)";
        }
        else
        {
            PlotFileName = "RFVrfScaSrcLvl" + plotLevel.GetText();
            PlotTitle = "RF Vrf Sca Src Lvl" + plotLevel.GetText() + " " + FloatS(srcLevelsS1D[plotLevel - 1]).GetText() + "dBm";
            YLabel = "Gain Errors (dB)";
        }

        StringS TesterNameS = getenv("LTX_TESTER");
        plotFloatS2DArray(gplotGainS2D, gplotGainWidth, gplotGainLength, gplotGainEmptyVal,
                          PlotFileName,                            // plotFileName,
                          PlotTitle,                                // plotTitle,
                          StringS("Frequency(Hz)"),                // XLabel,
                          YLabel,                                  // YLabel,
                          TesterNameS,                             // Series Description
                          StringS("RF_"),                          // SeriesPrefix,
                          true, 0, gplotGainSuffixS1D, enablePlot);   // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

        TRACE_COUT << "\nSourceCalVrfGain(...) END " << endl;
        return;
    } // SourceCalVrfGain



    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaDigPot(
       )
    {
    } // SourceCalDeltaDigPot

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaGain(
       )
    {
    } // SourceCalDeltaGain


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // Calibrates Delta DSA from code 0
    // NOTE: Calfactor keys must be the same as specified in the Raven CalObject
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

       )
    {
        if(Trace) cout << "SourceCalDeltaDSAs(" << enabMDsaIn << ", " << enabMDsaOut << ", " << enabPDsaIn << ", " << enabPDsaOut << ", " << genOpt << ", " << srcPath << ", "
               << rfTone << ", " << genLevel << ", " << levelBelowNom << ", " << useALB << ", " << lbDelay << ", " << loop << ", " << usePushBut << ", "
               << adjActive << ", " << meterDelay << ", " << meterType << ", " << meterAvgN << ", " << selectedPin << ", " << selectedFreq << ", " << nomTol << ", "
               << enablePlot << ") ENTER" << endl;

        BoolS  inCalMode = true; // There is no Verify Mode.... True=CalMode False=VerifyMode
        RFSetupModeS toneMode = RF_SOURCE_CW; // RF_SOURCE_2TONE needed for DefineSetup and GetPortList
        RFSetupModeS RFSetup;
        StringS commentString;
        PinML srcPins;
        PinML adjPins;
        IntS numPins;
        int freqIndex;
        double freq;
        int testID = 1000;
        double pathNomGain;
        RFCalPortFreqList *pCalList;
        StringS PlotFileName;
        StringS PlotTitle;
        StringS YLabel;
        double SaveStartTime = 0.0, SaveStopTime = 0.0, SaveDeltaTime = 0.0;
        const int numLevels = 5;
        //FloatS1D srcLevelsS1D[numLevels] = { 0.0, 4.0, 7.0, 10.0, 13.0};

        // Adjust genLevel based on levelBelowNom
        FloatS genLevelS = genLevel - levelBelowNom;

        // Use DCV datalogger Base TestIDs
        pDatalogger->useRegistry(localRegistry);

        // Turn off the 6-8 GHz source in the RAVENAutoLoadBoard
        // TODO: call when driver is fixed         RF.SetAutoCalLoadBoardExternalSourceOff();

        // Test title
        DLOG_TITLE("RFCalScalarSource_Delta");
        DLOG_MESSAGE(1, "Non-DDC");


        RFSetup = RF_SOURCE_CW;
        StringS SetupModeString = "CW   ";

        // Clear Plots data
        for( int iw = 0; iw < gplotDeltaWidth; iw++ )
        {
            for( int il = 0; il < gplotDeltaLength; il++ )
            {
                gplotDeltaS2D[iw][il] = gplotDeltaEmptyVal;
            }
        }

        //-----------------
        // GET PORT LIST
        //-----------------

        pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY);
        UnsignedS numPinSets = pCalList->size();
        if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;

        //-----------------
        // LOOP PORTLIST
        //-----------------

        for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
             calListIter != pCalList->end();
             ++calListIter )
        {
            TestFreqPortStructure calStruct = (*calListIter);

            srcPins = calStruct.Ports;
            numPins = srcPins.GetNumPins();
            adjPins = calStruct.AdjacentPorts;

            // Serial Test - one pin only
            PinM srcPin = srcPins[0];
            bool isSelectedPin = (selectedPin == IntS(getChanFromPinM(srcPin)));
            if(selectedPin != 0  && !isSelectedPin)
            {
                if(Trace) cout << "Skipping Ports " << srcPins << endl;
                continue;
            }
            //debug for wei
            //if(  IntS(getChanFromPinM(srcPin))!=5 && IntS(getChanFromPinM(srcPin))!=13 )
            //{
            //     cout << "Skipping All but Ports 5  & 13 ---Port=" << srcPins << endl;
            //    continue;
            //}
            int portNum = getChanFromPinM(srcPin); if(portNum < 1 || portNum > 16) portNum = 1;


            //------------------------
            // Connect to Source Pins
            //------------------------
            BoolS  isCon = SourceConnect(
               srcPins,
               useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
               lbDelay,   // Delay in seconds after loadboard connection
               loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
               usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
               meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
               );

            //------------------------
            // Define the Source Setup
            //------------------------
            BoolS isDef = SourceDefineSetup(
               srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
               adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
               adjActive, // True=Active False=Disabled
               toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
               genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
               meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
               );



            //----------------
            // Loop Frequency
            //----------------

            int numFreqs = calStruct.FrequencyList.GetSize();
            for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
            {
                // Skip all but selected frequency number
                if((selectedFreq != 0) && (selectedFreq != (freqIndex + 1)))
                {
                    cout << "Skipping Non-Selected Frequency Number = " << freqIndex + 1 << endl;
                    continue;
                }

                FloatM freqM = calStruct.FrequencyList[freqIndex];
                FloatS freqS = freqM[SITE_1];
                FloatS genFreqS = freqS;
                freq = freqS;
                IntS freqMHzNumS = (unsigned int)(freq / 1.0e6);

                //RFDIAG.SetDebug(RF_DEBUG_INFO);

                //----------
                // Loop DSAs
                //----------
                double srcPowerCode0 = 0.0;
                for( int dsa = RF_MUXMOD_DSA_IN; dsa <= RF_PORTMOD_DSA_OUT; dsa++ ) // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN or RF_PORTMOD_DSA_OUT
                {

                    // SKIP DSAs NOT ENABLED
                    if(dsa == RF_MUXMOD_DSA_IN)
                    {
                        if(!enabMDsaIn)
                        {
                            if(Trace) cout << "Skipping Mux In DSA Cal" << endl;
                            continue;
                        }
                    }
                    else if(dsa == RF_MUXMOD_DSA_OUT)
                    {
                        if(!enabMDsaOut)
                        {
                            if(Trace) cout << "Skipping Mux Out DSA Cal" << endl;
                            continue;
                        }
                    }
                    else if(dsa == RF_PORTMOD_DSA_IN)
                    {
                        if(!enabPDsaIn)
                        {
                            cout << "Skipping Port In DSA Cal" << endl;
                            continue;
                        }
                    }
                    else if(dsa == RF_PORTMOD_DSA_OUT)
                    {
                        if(!enabPDsaOut)
                        {
                            cout << "Skipping Port Dut DSA Cal" << endl;
                            continue;
                        }
                    }
                    else
                    {
                        // error shouldn't get here
                    }

                    //-----------
                    // LOOP CODES
                    //-----------

                    // clear calfactors
                    double dsaCalFactors[128];
                    for( int i = 0; i < 128; i++ )
                    {
                        dsaCalFactors[i] = 0.0;
                    }
                    double zeroCalFactor = 0.0;

                    // default DSA codes
                    IntS      MDsaInCode = -1;
                    IntS      MDsaOutCode = -1;
                    IntS      PDsaInCode = -1;
                    IntS      PDsaOutCode = -1;

                    if(enabMDsaIn) MDsaInCode = 0;
                    if(enabMDsaOut) MDsaOutCode = 0;
                    if(enabPDsaIn) PDsaInCode = 0;
                    if(enabPDsaOut) PDsaOutCode = 0;

                    // loop codes
                    for( int code = 0; code < 128; code++ )
                    {
                        // Set code for the DSA
                        if(dsa == RF_MUXMOD_DSA_IN)
                        {
                            // skip all but codes 0, 126 and 127 ( code 1 and 127 get copies of previous value)
                            if(code != 0 && code != 1 && code != 126 && code != 127)
                            {
                                if(Trace) cout << "Skipping Mux In DSA code " << code << endl;
                                continue;
                            }
                            MDsaInCode = code;
                        }
                        else if(dsa == RF_MUXMOD_DSA_OUT)
                        {
                            MDsaOutCode = code;
                        }
                        else if(dsa == RF_PORTMOD_DSA_IN)
                        {
                            PDsaInCode = code;
                        }
                        else if(dsa == RF_PORTMOD_DSA_OUT)
                        {
                            PDsaOutCode = code;
                            //PDsaInCode = 40; // 10dB  debug for wei

                        }
                        else
                        {
                            // error shouldn't get here
                        }

                        //-------------------------
                        // Measure Source Path Output with DSA=0
                        //-------------------------
                        FloatS1D srcPowerS1D(1, 0.0);

                        //-----------------------------------------------
                        // Measure Active bits only to decrease test time
                        //-----------------------------------------------
                        bool activeBit = (code % (int)MATH.Pow(2, lsbBit)) == 0;
                        if(Trace) cout << "activeBit=" << activeBit << ", code=" << code << ", lsbBit=" << lsbBit << "MATH.Pow(2,lsbBit)=" << MATH.Pow(2, lsbBit) << "dsa % (int)MATH.Pow(2,lsbBit)=" << dsa % (int)MATH.Pow(2, lsbBit) << endl;
                        if(activeBit)
                        {
                            // Measure active bits
                            srcPowerS1D = SourceMeasure(
                               srcPins,         // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                               rfTone,          // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                               srcPath,         // RF_SRC_PATH_1..19
                               genLevelS,       // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                               genFreqS,        // Hertz
                               MDsaInCode,      // Mux DSA Input Code: 0..N, -1 Not Applicable
                               false,           //MGnEn,  // Mux Gain: True=Thru, False=Gain
                               MDsaOutCode,     // Mux DSA Output Code: 0..N, -1 Not Applicable
                               PDsaInCode,      // Port DSA Input Code: 0..N, -1 Not Applicable
                               false,           //PGnEn,  // Mux Gain: True=Thru, False=Gain
                               -1,               //PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
                               PDsaOutCode,     // Port DSA Output Code:  0..N
                               meterDelay,      // Before Measurement
                               meterType,       // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                               meterAvgN        // Number of Digitizer or Detector readings averaged
                               );

                            double srcPowerCode = srcPowerS1D[0];

                            // remember the zero code power
                            if(code == 0)
                            {
                                srcPowerCode0 = srcPowerCode;
                            }

                            // calculate calfactor
                            dsaCalFactors[code] = srcPowerCode - srcPowerCode0;


                            //-----------------
                            // GET LIMITS
                            //-----------------

                            FloatS dlogTargetS = -0.25 * ((code / MATH.Pow(2, lsbBit)) * MATH.Pow(2, lsbBit));   // tolerance for step is step size +/- 0.5dB
                            FloatS dlogLoLimS  = dlogTargetS - nomTol;
                            FloatS dlogHiLimS  = dlogTargetS + nomTol;
                            FloatS dlogExS = 0.0;

                            //-----------------
                            // DATALOG
                            //-----------------

                            // comment string
                            commentString = "Calfactor Src Sca DSA" + (IntS(dsa + 1)).GetText() + " Delta at GenLvl = " + genLevelS.GetText() + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ") + UnsignedS(code).GetText();

                            // Test ID
                            testID = freqMHzNumS * 1000 + code;

                            // DLog Value
                            double dlogValue = dsaCalFactors[code];
                            if(IS_SIM)
                            {
                                dlogValue = code * -0.25;
                            }

                            if(Trace) cout << "Code = " << code << " DeltaDSA = " << dlogValue << " dB" << endl;

                            // DLog
                            bool thisPass = false;
                            DLOG_VAL(testID,
                                                         srcPin,
                                                         dlogValue,
                                                         dlogTargetS,
                                                         dlogLoLimS,
                                                         dlogHiLimS,
                                                         DLOG_SCALE_NONE,
                                                         DLOG_UNIT_DB,
                                                         commentString,
                                                         3,
                                                         STDF_RATIO_LINEAR);
                            //-----------------
                            // EXPANDED DATALOG
                            //-----------------

                            if(RFFunctions::ExpandedDatalog == true || thisPass == false)
                            {
                                StringS dlogMessage =
                                   StringS("                                      Gen Level      = ") + genLevelS.GetText() + StringS(" dBm\n")
                                   + StringS("                                      Meas Ref level = ") + FloatS(srcPowerCode0).GetText() + StringS(" dB\n")
                                   + StringS("                                      Meas Out Level = ") + FloatS(srcPowerCode).GetText() + StringS(" dBm\n")
                                   + StringS("                                      Delta Code     = ") + IntS(code).GetText() + StringS("\n")
                                   + StringS("                                      Meas Delta DSA = ") + FloatS(dlogValue).GetText() + StringS(" dB\n");
                                DLOG_MESSAGE(0, dlogMessage);
                            }

                            //-------------
                            // PLOT DATALOG
                            //-------------

                            if(freqIndex == 0 || (selectedFreq == (freqIndex + 1)))
                            {
                                // The array has 128 possible code x 4
                                gplotDeltaS2D[0][code + (dsa * 128)] = double(code + (dsa * 128));    // x-axis code
                                gplotDeltaS2D[portNum][code + (dsa * 128)] = dlogValue;           // y-axis Path Gain factor
                                gplotDeltaS2D[gplotDeltaWidth - 2][code + (dsa * 128)] = double(dlogLoLimS);  // y-axis Lo Limit
                                gplotDeltaS2D[gplotDeltaWidth - 1][code + (dsa * 128)] = double(dlogHiLimS);  // y-axis hi limit
                            }
                        }
                        else
                        {   // inactive bits use the previous calfactor
                            dsaCalFactors[code] = dsaCalFactors[code - 1];
                        }


                    } //for( int code=0;

                    DLOG_MESSAGE(0, "");

                    // save calfactor - Note - Keys must be the same as specified in the Raven CalObject
                    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN;
                    pCalObject->Set(factorTypeS, portNum, dsa, 0, 0, 0, 0, 0, 0, freq, dsaCalFactors);

                } // for(dsa = RF_MUXMOD_DSA_IN;

            } // for( freqIndex = 0; freqIndex<82; freqIndex++)

            //------
            // PLOT
            //------
            PlotFileName = "RAVEN_Port" + IntS(portNum).GetText() + "_RF_CalScaSrc_Delta_Port_DSA_Out";
            PlotTitle = "RAVEN Port" + IntS(portNum).GetText() + " RF Cal Sca Src Delta Port DSA at Level1 10.7GHz";

            StringS TesterNameS = getenv("LTX_TESTER");
            plotFloatS2DArray(gplotDeltaS2D, gplotDeltaWidth, gplotDeltaLength, gplotDeltaEmptyVal,
                              PlotFileName,                            // plotFileName,
                              PlotTitle,                               // plotTitle,
                              StringS("DSA Code"),                     // XLabel,
                              StringS("Delta DSA Cal Factor (dB)"),    // YLabel,
                              TesterNameS,                             // Series Description
                              StringS("RF_"),                          // SeriesPrefix,
                              true, 0, gplotDeltaSuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

            IF_TESTER RF.Terminate(srcPins);

        } // end for (calListIter


        SaveStartTime = TIME.GetTimer();
        pCalObject->Save();
        SaveStopTime = TIME.GetTimer();
        SaveDeltaTime = SaveStopTime - SaveStartTime;


        if(Trace) cout << "SourceCalDeltaDSAs(...) END" << endl;
        return;
    } // SourceCalDeltaDSAs

    //-------------------------------------------------------------------------------------------------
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
       RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
       UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
       UnsignedS           selectedPin,        // 0=All, from FFF
       UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
       FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
       BoolS               expandDlog,         // Expand the data log
       BoolS               enablePlot          // True=Plot
       )
    {
        RFFunctions::ExpandedDatalog = expandDlog;
        RAVENFunctions::SourceCalDeltaDSAs(enabMDsaIn, enabMDsaOut, enabPDsaIn, enabPDsaOut, lsbBit, genOpt, srcPath, rfTone, genLevel, levelBelowNom, useALB, lbDelay, loop, usePushBut, adjActive, meterDelay, meterType, meterAvgN, selectedPin, selectedFreq, nomTol, enablePlot);
        return;
    }

    //-------------------------------------------------------------------------------------------------
    FloatS getSrcPathNomGain(FloatS freqS, FloatS1D nomGainS1D, FloatS1D nomFreqS1D)
    {
        FloatS gainS = 0;
        gainS = (freqS - nomFreqS1D[0]) / (nomFreqS1D[1] - nomFreqS1D[0]) * (nomGainS1D[1] - nomGainS1D[0]) + nomGainS1D[0];
        return gainS;
    }

} //namespace RAVENFunctions
