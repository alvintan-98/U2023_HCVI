#include "RFSourceFunctions.h"
#include "RFLoadboardFunctions.h"
#include "RFCalTestIDRegistry.h"    // DCV TestIDs
#include "common/support/RFMacrosFunctions.h"

using namespace std;
using namespace DCV;

namespace RFFunctions
{

    FloatM2D tdAryPrior_pwrAvgs;
    FloatM2D tdAryLast_pwrAvgs;

/* TODO: Make these functions Generic by datalogging calfactors but not saving ... consider adding arguments to make fully generic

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
    if(Trace) cout  << "\nSourceCalVrfGain( " << inCalMode << ", "  << genOpt << ", "  << srcPath << ", "  << rfTone << ", "  << srcLevelsS1D << ", "  << levelBelowNom << ", "  << useALB << ", " 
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
                {
                    srcGainS1D = SourceMeasureGain(
                       srcPins,     // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       rfTone,      // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                       srcPath,     // RF_SRC_PATH_1..19
                       srcLevelS,   // dBm: Source Output Level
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
                if(IS_SIM)
                {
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
                    DLOG_VAL(testID,
                                                 srcPins[pinIndex],
                                                 dlogValue,
                                                 dlogTargetS,
                                                 dlogLoLimS,
                                                 dlogHiLimS,
                                                 DLOG_SCALE_NONE,
                                                 DLOG_UNIT_DB,
                                                 commentString,
                                                 3,
                                                 STDF_RATIO_LINEAR);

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

        RF.Terminate(srcPins);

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

    TRACE_COUT << "SourceCalVrfGain(...) END " << endl;
    return;
} // SourceCalVrfGain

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
    TRACE_COUT << "SourceCalDeltaDSAs(" << enabMDsaIn << ", " << enabMDsaOut << ", " << enabPDsaIn << ", " << enabPDsaOut << ", " << genOpt << ", " << srcPath << ", "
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

    // Turn off the 6-8 GHz source in the AutoLoadBoard
    // TODO: call when driver is fixed         RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    DLOG_TITLE("RFCalScalarSource_Delta");
    DLOG_MESSAGE(1, "Non-DDC");


    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";

    // Clear Plots data
    for( int iw=0; iw<gplotDeltaWidth; iw++)
    {
        for( int il=0; il<gplotDeltaLength; il++)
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
            cout << "Skipping Ports " << srcPins << endl;
            continue;
        }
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
        for( freqIndex = 0; freqIndex<numFreqs; freqIndex++)
        {
            // Skip all but selected frequency number
            if( (selectedFreq!=0) && (selectedFreq!=(freqIndex+1)) )
            {
                cout << "Skipping Non-Selected Frequency Number = " << freqIndex+1 << endl;
                continue;
            }
                        //freqIndex = (int)(selectedFreq > UnsignedS(0) ? selectedFreq : UnsignedS(0) );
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
                        TRACE_COUT << "Skipping Mux In DSA Cal" << endl;
                        continue;
                    }
                }
                else if(dsa == RF_MUXMOD_DSA_OUT)
                {
                    if(!enabMDsaOut) 
                    {
                         TRACE_COUT << "Skipping Mux Out DSA Cal" << endl;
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
                
                if( enabMDsaIn) MDsaInCode = 0;
                if( enabMDsaOut) MDsaOutCode = 0;
                if( enabPDsaIn) PDsaInCode = 0;
                if( enabPDsaOut) PDsaOutCode = 0;

                // loop codes
                for( int code = 0; code < 128; code++ )
                {
                    // Set code for the DSA
                    if(dsa == RF_MUXMOD_DSA_IN)
                    {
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
                    }
                    else
                    {
                        // error shouldn't get here
                    }

                    //-------------------------
                    // Measure Source Path Output with DSA=0
                    //-------------------------
                    FloatS1D srcPowerS1D(1, 0.0);

                    // Measure Active bits only to decrease test time
                    bool activeBit = (code % (int)MATH.Pow(2,lsbBit) ) == 0;
                    TRACE_COUT << "activeBit="<< activeBit <<", code="<< code << ", lsbBit="<<lsbBit<<"MATH.Pow(2,lsbBit)="<< MATH.Pow(2,lsbBit)<< "dsa % (int)MATH.Pow(2,lsbBit)="<< dsa % (int)MATH.Pow(2,lsbBit)<<endl;
                    if( activeBit)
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

                    FloatS dlogTargetS = -0.25 * ( (code / MATH.Pow(2,lsbBit)) * MATH.Pow(2,lsbBit) );   // tolerance for step is step size +/- 0.5dB
                    FloatS dlogLoLimS  = dlogTargetS - nomTol;
                    FloatS dlogHiLimS  = dlogTargetS + nomTol;
                    FloatS dlogExS = 0.0;

                    //-----------------
                    // DATALOG
                    //-----------------

                    // comment string
                    commentString = "Calfactor Src Sca DSA" + (IntS(dsa+1)).GetText() + " Delta at GenLvl = " + genLevelS.GetText() + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ") + UnsignedS(code).GetText();

                    // Test ID
                    testID = freqMHzNumS * 1000 + code;

                    // DLog Value
                    double dlogValue = dsaCalFactors[code];
                    if(IS_SIM)
                    {
                        dlogValue = code * -0.25;
                    }
                    
                    TRACE_COUT << "Code = " << code << " DeltaDSA = " << dlogValue << " dB" << endl;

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

                    if( freqIndex==0 || (selectedFreq==(freqIndex+1)) )
                    {
                        // The array has 128 possible code x 4
                        gplotDeltaS2D[0][code+(dsa*128)] = double(code+(dsa*128));      // x-axis code
                        gplotDeltaS2D[portNum][code+(dsa*128)] = dlogValue;           // y-axis Path Gain factor
                        gplotDeltaS2D[gplotDeltaWidth - 2][code+(dsa*128)] = double(dlogLoLimS);  // y-axis Lo Limit
                        gplotDeltaS2D[gplotDeltaWidth - 1][code+(dsa*128)] = double(dlogHiLimS);  // y-axis hi limit
                    }
                    }
                    else
                    {   // inactive bits use the previous calfactor
                        dsaCalFactors[code] = dsaCalFactors[code-1];
                    }


                } //for( int code=0;

                DLOG_MESSAGE(0, "");

                // TODO: make generic - don't save the calfactors
                // save calfactor - Note - Keys must be the same as specified in the Raven CalObject
                RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN; 
                pCalObject->Set(factorTypeS, portNum, dsa, 0, 0, 0, 0, 0, 0, freq, dsaCalFactors);

            } // for(dsa = RF_MUXMOD_DSA_IN;

        } // for( freqIndex = 0; ...

        //------
        // PLOT
        //------
        PlotFileName = "Port" + IntS(portNum).GetText() + "_RF_CalScaSrc_Delta_Port_DSA_Out";
        PlotTitle = "Port" + IntS(portNum).GetText() + " RF Cal Sca Src Delta Port DSA at Level1 Freq1";

        StringS TesterNameS = getenv("LTX_TESTER");
        plotFloatS2DArray(gplotDeltaS2D, gplotDeltaWidth, gplotDeltaLength, gplotDeltaEmptyVal,
                          PlotFileName,                            // plotFileName,
                          PlotTitle,                               // plotTitle,
                          StringS("DSA Code"),                     // XLabel,
                          StringS("Delta DSA Cal Factor (dB)"),    // YLabel,
                          TesterNameS,                             // Series Description
                          StringS("RF_"),                          // SeriesPrefix,
                          true, 0, gplotDeltaSuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot
          
        RF.Terminate(srcPins);

    } // end for (calListIter


    SaveStartTime = TIME.GetTimer();
    pCalObject->Save();
    SaveStopTime = TIME.GetTimer();
    SaveDeltaTime = SaveStopTime - SaveStartTime;


    if(Trace) cout << "SourceCalDeltaDSAs(...) END" << endl;
    return;
} // SourceCalDeltaDSAs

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
*/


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
   UnsignedS     genOpt,        // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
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
   FloatS       meterDelay,     // Before Measurement
   BoolS        useALB,         // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS       lbDelay,        // Delay in seconds after loadboard connection
   BoolS        loop,           // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
   BoolS        usePushBut,     // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
   RFFunctionsMeterS meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
   UnsignedS    meterAvgN,      // Number of Digitizer or Detector readings averaged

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
   )
{
    if(Trace) cout << "\\nSourceMeasureLoopPins(...) ENTER" << endl;

    for( int i = 0; i < srcPins.GetNumPins(); i++ )
    {
        PinM srcPin = srcPins[i];
        SourceMeasureLoopLevelFreq(
           srcPins,            // Parallel Pins
           adjPins,            // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
           adjActive,          // True=Active False=Disabled
           rfTone,             // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
           toneMode,           // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
           genOpt,             // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
           srcPath,            // RF_SRC_PATH_1..19
           srcLevel,           // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
           srcFreq,            // Hertz
           MDsaInCode,         // Mux DSA Input Code: 0..N, -1 Not Applicable
           MGnEn,              // Mux Gain: True=Thru, False=Gain
           MDsaOutCode,        // Mux DSA Output Code: 0..N, -1 Not Applicable
           PDsaInCode,         // Port DSA Input Code: 0..N, -1 Not Applicable
           PGnEn,              // Mux Gain: True=Thru, False=Gain
           PPADigPotCode,      // Port PA Code: 127..255 0=NoChange
           PDsaOutCode,        // Port DSA Output Code:  0..N
           meterDelay,         // Before Measurement
           useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
           lbDelay,            // Delay in seconds after loadboard connection
           loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
           usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
           meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
           meterAvgN,          // Number of Digitizer or Detector readings averaged

           StartStopStepFreq,  // Array( StartFreq, StopFreq, StepFreq) Hertz
           StartStopStepLevel, // Array( StartLevel, StopLevel, StepLevel) dBm
           debug,              // True = stop at specified debugLevel
           debugLevel,         // level to stop at in dBm
           plot,               //
           savePlot,           // True = save to PlotFUllFileName
           PlotFUllFileName,   // Directory path and file name to save the plot
           doGain,             // measure gain(db) instead of output power(dBm)
           nomCalFac,          // RF_NOMINAL_CAL_FACTOR_NONE ...
           expGain             // Nominal or measured Gain Frequency at another level
           );
    } // for( int i = 0; i < srcPins.GetNumPins(); i++ )

    if(Trace) cout << "SourceMeasureLoopPins(...) END" << endl;
} // SourceGainTestLoopPins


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
   UnsignedS    genOpt,             // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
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
   FloatS       debugLevel,         // loop_level to stop at in dBm
   BoolS        plot,               //
   BoolS        savePlot,           // True = save to PlotFUllFileName
   StringS      PlotFUllFileName,   // Directory path and file name to save the plot
   BoolS        doGain,             // measure gain(db) instead of output power(dBm)
   RFNominalCalFactorS nomCalFac,   // RF_NOMINAL_CAL_FACTOR_NONE ...
   FloatS       expGain             // Nominal or measured Gain Frequency at another loop_level
   )
{
    if(Trace) cout << "\nSourceMeasureLoopLevelFreq(...) ENTER" << endl;
    PinM SrcPin = srcPins[0];
    //Variable for Dlog
    BoolM     test_failed;
    StringS   bin_name    = "evDefaultBin"; //"FAIL";
    StringS   comments    = " ";
    BoolM     test_fail;
    UnsignedS Test_Num;

    // Loop numbers
    FloatS level_start = StartStopStepLevel[0];  FloatS level_stop = StartStopStepLevel[1]; FloatS level_step = StartStopStepLevel[2];
    TRACE_VAR( level_start)
    TRACE_VAR( level_stop)
    TRACE_VAR( level_step)
    FloatS freq_start   = StartStopStepFreq[0];  FloatS freq_stop  = StartStopStepFreq[1]; FloatS freq_step  = StartStopStepFreq[2];
    TRACE_VAR( freq_start)
    TRACE_VAR( freq_stop)
    TRACE_VAR( freq_step)

    IntS numLevels = (unsigned)(1.0 + ((float)(level_stop - level_start) / level_step));
    numLevels = numLevels + 1; // Total numLevels of Freq and Level
    TRACE_VAR( numLevels)
    IntS numFreqs = (unsigned)(1.0 + ((float)(freq_stop - freq_start) / freq_step));
    TRACE_VAR( numFreqs)
    UnsignedS numPins = srcPins.GetNumPins();
    if(numPins > 8)
    {
        cout << "Plot Error: Num of Parallel pins > 8, " << endl;
    }
    TRACE_VAR( numPins)
    
    // Arrays for Output vs Programmed Output ( max 8 Pins)
    FloatS2D Results1(numLevels, numFreqs, 0.0);
    FloatS2D Results2(numLevels, numFreqs, 0.0);
    FloatS2D Results3(numLevels, numFreqs, 0.0);
    FloatS2D Results4(numLevels, numFreqs, 0.0);
    FloatS2D Results5(numLevels, numFreqs, 0.0);
    FloatS2D Results6(numLevels, numFreqs, 0.0);
    FloatS2D Results7(numLevels, numFreqs, 0.0);
    FloatS2D Results8(numLevels, numFreqs, 0.0);
    ArrayOfFloatS2D ArrayOfResults(numPins);

    if( numPins>=1) ArrayOfResults[0] = Results1;
    if( numPins>=2) ArrayOfResults[1] = Results2;
    if( numPins>=3) ArrayOfResults[2] = Results3;
    if( numPins>=4) ArrayOfResults[3] = Results4;
    if( numPins>=5) ArrayOfResults[4] = Results5;
    if( numPins>=6) ArrayOfResults[5] = Results6;
    if( numPins>=7) ArrayOfResults[6] = Results7;
    if( numPins==8) ArrayOfResults[7] = Results8;

    FloatS2D currentXYdata(numLevels, numFreqs, 0.0);  // XY plot series

    //-------------------------------
    // Connect Source and DefineSetup
    //-------------------------------

    SourceConnect(
       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
       useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
       lbDelay,   // Delay in seconds after loadboard connection
       loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
       usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
       meterType  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
       );

    //------------
    // DefineSetup
    //------------

    SourceDefineSetup(
       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
       adjActive, // True=Active False=Disabled
       toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
       genOpt,    // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
       meterType  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
       );

    //-----------
    // Loop Level
    //-----------

    UnsignedS levelIndex = 1;
    for( FloatS loop_level = level_start, levelIndex = 1; loop_level <= level_stop; loop_level = loop_level + level_step, levelIndex = levelIndex + 1 )
    { 
        //Level Loop
        TIME.Wait(0.00000001);
        TRACE_COUT << "Loop Level[" << levelIndex << "] = " << loop_level << endl;

        //----------
        // Loop Freq
        //----------

        UnsignedS freqIndex = 0;
        FloatS loop_freq = freq_stop;
        for( loop_freq = freq_start, freqIndex = 0; loop_freq <= freq_stop; loop_freq = loop_freq + freq_step, freqIndex = freqIndex + 1 )
        { 
            // Freq Loop
            TRACE_COUT << "Loop Freq[" << freqIndex << "] = " << loop_freq << endl;
            
            // Index0 is Frequency
            if(loop_level == level_start)
            {
                for( int i = 0; i < numPins; i++ )  
                {
                    ArrayOfResults[i][0][freqIndex] = loop_freq; //store to loop_freq column of file save array
                    currentXYdata[0][freqIndex] = loop_freq;         //store to loop_freq column of plot debug array
                }
            }

            //--------
            // Measure
            //--------

            FloatS1D powerS1D(srcPins.GetNumPins(), -99.0);
            FloatS1D gainS1D(srcPins.GetNumPins(), -99.0);
            if(doGain)
            { // measure source gain
                gainS1D = SourceMeasureGain(
                   srcPins,           // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                   rfTone,            // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                   srcPath,           // RF_SRC_PATH_1..19
                   loop_level,        // dBm: Source Output Level
                   loop_freq,         // Hertz
                   MDsaInCode,        // Mux DSA Input Code: 0..N, -1 Not Applicable
                   MGnEn,             // Mux Gain: True=Thru, False=Gain
                   MDsaOutCode,       // Mux DSA Output Code: 0..N, -1 Not Applicable
                   PDsaInCode,        // Port DSA Input Code: 0..N, -1 Not Applicable
                   PGnEn,             // Mux Gain: True=Thru, False=Gain
                   PPADigPotCode,     // Port PA Code: 127..255 0=NoChange
                   PDsaOutCode,       // Port DSA Output Code:  0..N
                   meterDelay,        // Before Measurement
                   meterType,         // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                   meterAvgN,         // Number of Digitizer or Detector readings averaged
                   nomCalFac,         // RF_NOMINAL_CAL_FACTOR_NONE ...
                   expGain            // Nominal or measured Gain Frequency at another loop_level
                   );
                    //set generators to minimum level for next setup
                  RFDIAG.SetSource(srcPins, srcPath, -119.0, loop_freq, -119.0, loop_freq);
            }
            else
            { // measure output power
                powerS1D = SourceMeasure(
                   srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                   rfTone,        // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                   srcPath,       // RF_SRC_PATH_1..19
                   loop_level,         // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                   loop_freq,     // Hertz
                   MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                   MGnEn,         // Mux Gain: True=Thru, False=Gain
                   MDsaOutCode,   // Mux DSA Output Code: 0..N, -1 Not Applicable
                   PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                   PGnEn,         // Mux Gain: True=Thru, False=Gain
                   PPADigPotCode, // Port PA Code: 127..255 0=NoChange
                   PDsaOutCode,   // Port DSA Output Code:  0..N
                   meterDelay,    // Before Measurement
                   meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                   meterAvgN      // Number of Digitizer or Detector readings averaged
                   );

                  //set generators to minimum level for next setup
                  RFDIAG.SetSource(srcPins, srcPath, -119.0, loop_freq, -119.0, loop_freq);

            }

            //---------------------
            // Debug DLOG and Break
            //---------------------


            TRACE_COUT << "DATALOG" << endl;
            for( int pinIndex = 0; pinIndex < numPins; pinIndex++ )
            {
                comments    = StringS("Pin ") + srcPins.GetText() + StringS(" OutPutPower at Freq ") + loop_freq.GetText();
               Test_Num = UnsignedS(pinIndex * 1000000) + UnsignedS((int)levelIndex * 100000) + freqIndex;
                if(doGain) 
                {
                   TRACE_VAR(gainS1D[pinIndex])
                   DLOG.Value(gainS1D[pinIndex], loop_level - 2, loop_level + 2, "dBm", comments, bin_name, test_fail, Test_Num);
                }
                else 
                {
                    TRACE_VAR(powerS1D[pinIndex])
                    DLOG.Value(powerS1D[pinIndex], loop_level - 2, loop_level + 2, "dBm", comments, bin_name, test_fail, Test_Num); 
                }
            }


            //------------------
            // Collect Plot Data
            //------------------

            if( plot)
            {
                TRACE_COUT << "COLLECT PLOT DATA" << endl;
                for( int i = 0; i < srcPins.GetNumPins(); i++ )
                {
                    if(doGain)
                    { // Gain data
                        ArrayOfResults[i][levelIndex][freqIndex] = gainS1D[i]; //store powermeter data to file save array
                        currentXYdata[i][freqIndex] = gainS1D[i]; //store powermeter data to plot array
                    }
                    else
                    { // power data
                        ArrayOfResults[i][levelIndex][freqIndex] = powerS1D[i]; //store powermeter data to file save array
                        currentXYdata[levelIndex][freqIndex] = powerS1D[i]; //store powermeter data to plot array
                    }
                    TIME.Wait(0.000000001);
                } // for ( int i = 0; i < srcPins.GetNumPins(); i++ )
            } // plot

        } //end freq loop

        //-------------
        // Runtime Plot
        //-------------

        if(plot)
        {
            TRACE_COUT << "PLOT" << endl;
            plotXY(currentXYdata);
        }

    } //end loop_level loop

    //---------------
    // Save Plot File
    //---------------

    StringS1D Header;
    if(plot && savePlot)
    {
        TRACE_COUT << "SAVE PLOT" << endl;
        
        //------------
        // Plot Header
        //------------
        StringS otherCol = "";
        if(nomCalFac == RF_NOMINAL_CAL_FACTOR_NONE)
        { // not using calfactors
            otherCol = doGain ? "Gain=" : "GenLevel=";
        }
        else
        { // using calfactors
            otherCol = doGain ? "Error=" : "DutLevel=";
        }
        Header = createHeaderFile(numLevels, numFreqs, "Freq", "srcLevel=",  StartStopStepLevel);


        //---------------
        // Save Plot File
        //---------------
        for( int i = 0; i < numPins; i++ )
        {
            PlotFUllFileName = PlotFUllFileName + "_" + srcPins[i].GetText() + ".txt";
            WriteSVArray(ArrayOfResults[i], Header, PlotFUllFileName);  //save MeasureData to file for post process or plot or Datalog
        }
    } // if(savePlot

    if(Trace) cout << "SourceMeasureLoopLevelFreq(...) END" << endl;
    return ArrayOfResults; //return result for other function to use

} // SourceMeasureLoopLevelFreq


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
)
{

    if(Trace) cout << "\nSourceConnectWPortPair( " << "srcPins = " << srcPins << ", " << "msrPins = "<< msrPins<<", "<<"useALB = " << useALB << ", " << "lbDelay = " << lbDelay << ", " << "loop = " << loop << "usePushBut = " << usePushBut << ", " << "meterType = " << meterType << " ) ENTER" << endl;

    BoolS IsConnected = false;

    //--------------------
    // Connect Source Pins
    //--------------------

    if(srcPins != UTL_VOID)
    {
        if(useALB)
        {
            //---------------
            // Auto Loadboard
            //---------------

            if(meterType == RF_LB_MTR)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
                IF_TESTER TIME.Wait(lbDelay);
            }
            else if(meterType == RF_DIG || meterType == RF_DET)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
                // IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_50OHM); // Source Port 50Ohm to Gnd
                IF_TESTER TIME.Wait(lbDelay);
            }
            else if(meterType == RF_DIG_PORT_PAIR && msrPins!=UTL_VOID)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);
                IF_TESTER TIME.Wait(lbDelay);
            }
            else
            {
                // Should not get here
              
            }
        }
        else
        {
            //-----------------
            // Manual Loadboard - One pin at a time
            //-----------------

            // When using the Pushbutton Clear LED to start
            PinM i2cPin = "Slot0_I2C_1";
            StringS keyboardStr;
            if(usePushBut)
            {
                manualLBSetLCDNumber(i2cPin, 0);
                manualLBSetPBR(i2cPin, false);
            }
            IntS srcPinNum = IntS(RFFunctions::getChanFromPinM(srcPins[0]));
            if(!loop)
            {
                if(usePushBut)
                {
                    IO.Print(IO.Stdout, "\n\n ******** ATTENTION\n\n ******** Please put the power sensor on port %1d.\n ******** Press Push Button on Loadboard to continue.\n\n ******** \n", srcPinNum);
                    manualLBSetLCDNumber(i2cPin, srcPinNum);

                    manualLBSetPBR(i2cPin, true);

                    manualLBListenButton(i2cPin, -1);

                    manualLBSetPBR(i2cPin, false);
                }
                else
                {
                    IO.Print(IO.Stdout, "\n\n ******** ATTENTION \n\n ******** Please put the power sensor on port %1d.\n ******** Press Enter on Keyboard to continue.\n\n ******** \n", srcPinNum);
                    IO.ReadLine(IO.Stdin, keyboardStr);
                }
            }
        }

        IsConnected = true;
    } // if( srcPins
    else
    {
        IsConnected = false;
    }

    if(Trace) cout << "SourceConnect(...) END" << endl;
    return IsConnected;






}

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
BoolS SourceConnect(
   PinML        srcPins,
   BoolS        useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS       lbDelay,   // Delay in seconds after loadboard connection
   BoolS        loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
   BoolS        usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
   RFFunctionsMeterS meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   )
{
    if(Trace) cout << "\nSourceConnect( " << "srcPins = " << srcPins << ", " << "useALB = " << useALB << ", " << "lbDelay = " << lbDelay << ", " << "loop = " << loop << "usePushBut = " << usePushBut << ", " << "meterType = " << meterType << " ) ENTER" << endl;

    BoolS IsConnected = false;

    //--------------------
    // Connect Source Pins
    //--------------------

    if(srcPins != UTL_VOID)
    {
        if(useALB)
        {
            //---------------
            // Auto Loadboard
            //---------------

            if(meterType == RF_LB_MTR)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
                IF_TESTER TIME.Wait(lbDelay);
            }
            else if(meterType == RF_DIG || meterType == RF_DET)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
                // IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_50OHM); // Source Port 50Ohm to Gnd
                IF_TESTER TIME.Wait(lbDelay);
            }
            else
            {
                // Should not get here
            }
        }
        else
        {
            //-----------------
            // Manual Loadboard - One pin at a time
            //-----------------

            // When using the Pushbutton Clear LED to start
            PinM i2cPin = "Slot0_I2C_1";
            StringS keyboardStr;
            if(usePushBut)
            {
                manualLBSetLCDNumber(i2cPin, 0);
                manualLBSetPBR(i2cPin, false);
            }
            IntS srcPinNum = IntS(RFFunctions::getChanFromPinM(srcPins[0]));
            if(!loop)
            {
                if(usePushBut)
                {
                    IO.Print(IO.Stdout, "\n\n ******** ATTENTION\n\n ******** Please put the power sensor on port %1d.\n ******** Press Push Button on Loadboard to continue.\n\n ******** \n", srcPinNum);
                    manualLBSetLCDNumber(i2cPin, srcPinNum);

                    manualLBSetPBR(i2cPin, true);

                    manualLBListenButton(i2cPin, -1);

                    manualLBSetPBR(i2cPin, false);
                }
                else
                {
                    IO.Print(IO.Stdout, "\n\n ******** ATTENTION \n\n ******** Please put the power sensor on port %1d.\n ******** Press Enter on Keyboard to continue.\n\n ******** \n", srcPinNum);
                    IO.ReadLine(IO.Stdin, keyboardStr);
                }
            }
        }

        IsConnected = true;
    } // if( srcPins
    else
    {
        IsConnected = false;
    }

    if(Trace) cout << "SourceConnect(...) END" << endl;
    return IsConnected;

} // SourceConnect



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
   UnsignedS    genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
   RFFunctionsMeterS  meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   )
{
    if(Trace) cout << "\nSourceDefineSetup( " << "srcPins = " << srcPins << ", " << "adjPins = " << adjPins << ", " << "adjActive = " << adjActive << ", " << "toneMode = " << toneMode << "genOpt = "<< genOpt << ", " << "meterType = " << meterType << " ) ENTER" << endl;

    //--------------------
    // Define Source Setup
    //--------------------

    RFResourceModeS srcMode = adjActive ? RF_GEN_SPLIT : RF_GEN_PER_PORT;
    PinML srcModePins = adjActive ? srcPins + adjPins : srcPins;

    switch( meterType )
    {
    case RF_LB_MTR:
        RFDIAG.DefineSetup("PMSrcSetup", srcModePins, toneMode, srcMode, genOpt); // The driver ignores m_GeneratorOption in the split case
        RF.SelectSetup("PMSrcSetup");
        RFDIAG.ResolveSetup("PMSrcSetup");
        break;
    case RF_DIG:
        RFDIAG.DefineSetup("DigMeasRFSetup", srcModePins, toneMode, srcMode, genOpt); // The driver ignores m_GeneratorOption in the split case
        RFDIAG.DefineSetup("DigMeasRFSetup", srcPins, RF_MEASURE, RF_DEFAULT_MODE, 1);
        RF.SelectSetup("DigMeasRFSetup");
        RF.ResolveSetup("DigMeasRFSetup");
        break;
    case RF_DET:
        RFDIAG.DefineSetup("DetMeasRFSetup", srcModePins, toneMode, srcMode, genOpt); // The driver ignores m_GeneratorOption in the split case   TODO: FIX 5 args wants 4
        RF.DefineSetup("DetMeasRFSetup", srcPins, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
        RF.SelectSetup("DetMeasRFSetup");
        RF.ResolveSetup("DetMeasRFSetup");
        break;
    default:
        RFDIAG.DefineSetup("PMSrcSetup", srcModePins, toneMode, RF_GEN_PER_PORT, genOpt); // The driver ignores m_GeneratorOption in the split case
        break;
    }
    if(RFDIAG.GetSetupResolved() == false) cout << "Setup for Measuring the Source could not be Resolved" << endl;

    if(Trace) cout << "SourceDefineSetup(...) END" << endl;
    return true;
} // SourceDefineSetup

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
    )
{
    if(Trace) cout << "\nSourceDefineSetupWPortPair( " << "srcPins = " << srcPins << ", " << "adjPins = " << adjPins << ", " << "adjActive = " << adjActive << ", " <<"msrPins = " <<msrPins << ", "<< "toneMode = " << toneMode << "genOpt = "<< genOpt << ", " << "meterType = " << meterType << " ) ENTER" << endl;

    //--------------------
    // Define Source Setup
    //--------------------

    RFResourceModeS srcMode = adjActive ? RF_GEN_SPLIT : RF_GEN_PER_PORT;
    PinML srcModePins = adjActive ? srcPins + adjPins : srcPins;

    switch( meterType )
    {
    case RF_LB_MTR:
        RFDIAG.DefineSetup("PMSrcSetup", srcModePins, toneMode, srcMode, genOpt); // The driver ignores m_GeneratorOption in the split case
        RF.SelectSetup("PMSrcSetup");
        RFDIAG.ResolveSetup("PMSrcSetup");
        break;
    case RF_DIG:
        RFDIAG.DefineSetup("DigMeasRFSetup", srcModePins, toneMode, srcMode, genOpt); // The driver ignores m_GeneratorOption in the split case
        RFDIAG.DefineSetup("DigMeasRFSetup", srcPins, RF_MEASURE, RF_DEFAULT_MODE, 1);
        RF.SelectSetup("DigMeasRFSetup");
        RF.ResolveSetup("DigMeasRFSetup");
        break;
    case RF_DET:
        RFDIAG.DefineSetup("DetMeasRFSetup", srcModePins, toneMode, srcMode, genOpt); // The driver ignores m_GeneratorOption in the split case   TODO: FIX 5 args wants 4
        RF.DefineSetup("DetMeasRFSetup", srcPins, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
        RF.SelectSetup("DetMeasRFSetup");
        RF.ResolveSetup("DetMeasRFSetup");
        break;
    case RF_DIG_PORT_PAIR:
        RFDIAG.DefineSetup("DigMeasRFSetupLpbk", srcModePins, toneMode, srcMode, genOpt); // The driver ignores m_GeneratorOption in the split case
        RF.DefineSetup("DigMeasRFSetupLpbk", msrPins, RF_MEASURE);
        RF.SelectSetup("DigMeasRFSetupLpbk");
        RF.ResolveSetup("DigMeasRFSetupLpbk");
    
        break;
    default:
        RFDIAG.DefineSetup("PMSrcSetup", srcModePins, toneMode, RF_GEN_PER_PORT, genOpt); // The driver ignores m_GeneratorOption in the split case
        break;
    }
    if(RFDIAG.GetSetupResolved() == false) cout << "Setup for Measuring the Source could not be Resolved" << endl;

    if(Trace) cout << "SourceDefineSetup(...) END" << endl;
    return true;
} 



//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
// 4) SourceDefineSetup
FloatS1D SourceMeasureGain(
   PinML        srcPins,           // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
   RFToneS      rfTone,            // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
   RFSrcPathS   srcPath,           // RF_SRC_PATH_1..19
   FloatS       srcLevel,          // dBm: Source Output Level
   FloatS       srcFreq,           // Hertz
   IntS         MDsaInCode,        // Mux DSA Input Code: 0..N, -1 Not Applicable
   BoolS        MGnEn,             // Mux Gain: True=Thru, False=Gain
   IntS         MDsaOutCode,       // Mux DSA Output Code: 0..N, -1 Not Applicable
   IntS         PDsaInCode,        // Port DSA Input Code: 0..N, -1 Not Applicable
   BoolS        PGnEn,             // Mux Gain: True=Thru, False=Gain
   IntS         PPADigPotCode,     // Port PA Code: 127..255 0=NoChange
   IntS         PDsaOutCode,       // Port DSA Output Code:  0..N
   FloatS       meterDelay,        // Before Measurement
   RFFunctionsMeterS    meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
   UnsignedS    meterAvgN,         // Number of Digitizer or Detector readings averaged
   RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
   FloatS       expGain,            // Nominal or measured Gain Frequency at another level
   IntS        genOpt,
   PinML        msrPins,             //Only required for meter type 3  RF_DIG_PORT_PAIR (loopback to partner port
   BoolS       doDDC
   )
{
    if(Trace) cout << "\nSourceGainMeasure( " << "srcPins = " << srcPins << ", " << "rfTone = " << rfTone << ", " << "srcPath = " << srcPath << ", " << "srcLevel = " << srcLevel << ", " << "srcFreq = " << srcFreq << ", " << "MDsaInCode = " << MDsaInCode
       << MGnEn << ", " << "MDsaOutCode = " << MDsaOutCode << ", " << "PDsaInCode = " << PDsaInCode << ", " << PGnEn << ", " << "PPADigPotCode = " << PPADigPotCode << ", " << "PDsaOutCode = " << PDsaOutCode
       << "meterDelay = " << meterDelay << ", " << "meterType = " << meterType << ", " << "meterAvgN = " << meterAvgN << ", " << "nomCalFac = " << nomCalFac << ", " << "expGain = " << expGain << " ) ENTER" << endl;

    FloatS1D gainS1D(srcPins.GetNumPins(), 0.0);
    FloatS1D powerS1D(srcPins.GetNumPins(), 0.0);

    FloatS genLevel = srcLevel;
    if((nomCalFac | 0x00FF) & RF_NOMINAL_CAL_FACTOR_ALL_SRC) // use nominals for any of the source calfactors
    {
        genLevel = srcLevel - expGain;
    }
    TRACE_VAR(genLevel)
    FloatS1D genLevelS1D(srcPins.GetNumPins(), genLevel);

    pcsvFile->SetNextHeadingData( "genLevel", genLevel); 

    powerS1D = SourceMeasure(
       srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
       rfTone,        // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
       srcPath,       // RF_SRC_PATH_1..19
       genLevel,      // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
       srcFreq,       // Hertz
       MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
       MGnEn,         // Mux Gain: True=Thru, False=Gain
       MDsaOutCode,   // Mux DSA Output Code: 0..N, -1 Not Applicable
       PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
       PGnEn,         // Mux Gain: True=Thru, False=Gain
       PPADigPotCode, // Port PA Code: 127..255 0=NoChange
       PDsaOutCode,   // Port DSA Output Code:  0..N
       meterDelay,    // Before Measurement
       meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
       meterAvgN,      // Number of Digitizer or Detector readings averaged
       genOpt, 
       msrPins,
       doDDC
       );
       
    pcsvFile->SetNextHeadingData( "powerS1D[0]", powerS1D[0]); 
       
    gainS1D = powerS1D - genLevelS1D;
    TRACE_VAR(gainS1D)

    if(Trace) cout << "SourceGainMeasure(...) END " << endl;
    return gainS1D;
} // SourceGainMeasure

//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
// 4) SourceDefineSetup
// 5) RFDIAGDigitizerSetProperties ... if using Digitizer
// 6) RFDIAGDigitizerSetup ... if using Digitizer
FloatS1D SourceMeasure(
   PinML        srcPins,        // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
   RFToneS      rfTone,         // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
   RFSrcPathS   srcPath,        // RF_SRC_PATH_1..19
   FloatS       genLevel,       // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                                //   A level <=-150.0 will not call RFDIAG.SetSource() and only touch the DSAs/PAs
   FloatS       genFreq,        // Hertz
   IntS         MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
   BoolS        MGnEn,          // Mux Gain: True=Thru, False=Gain
   IntS         MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
   IntS         PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
   BoolS        PGnEn,          // Mux Gain: True=Thru, False=Gain
   IntS         PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
   IntS         PDsaOutCode,    // Port DSA Output Code:  0..N
   FloatS       meterDelay,     // Before Measurement
   RFFunctionsMeterS meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   UnsignedS    meterAvgN,       // Number of Digitizer or Detector readings averaged
   IntS        genOpt,
   PinML        msrPins,    //Only required for meter type 3  RF_DIG_PORT_PAIR (loopback to partner port
   BoolS        doDDC
   )
{ 
    if(Trace) cout << "\nSourceMeasure( " << "srcPins = " << srcPins << ", " << "rfTone = " << rfTone << ", " << "srcPath = " << srcPath << ", " << "genLevel = " << genLevel << ", " << "genFreq = " << genFreq << ", " << "MDsaInCode = " << MDsaInCode
       <<  ", " << MGnEn << ", " << "MDsaOutCode = " << MDsaOutCode << ", " << "PDsaInCode = " << PDsaInCode << ", " << PGnEn << ", " << "PPADigPotCode = " << PPADigPotCode << ", " << "PDsaOutCode = " << PDsaOutCode << ", "
       << "meterDelay = " << meterDelay << ", " << "meterType = " << meterType << ", " << "meterAvgN = " << meterAvgN << "DoDDC = " << doDDC <<  " ) ENTER " << endl;

    FloatS simWait(1e-9);

    //-------------
    // Set Source
    //-------------
    if (genLevel > -150.0)  //Call from outside to not touch the source generator
    {
        if (rfTone == RF_TONE_1)
        {   // Tone 1
            TRACE_COUT << "RFDIAG.SetSource(" << srcPins << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
            RFDIAG.SetSource(srcPins, srcPath, genLevel, genFreq, -119.0, genFreq);  //set source path
        }
        else
        {   // Tone 2
            TRACE_COUT << "RFDIAG.SetSource(" << srcPins << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
            RFDIAG.SetSource(srcPins, srcPath, -119.0, genFreq, genLevel, genFreq);  //set source path
        }
    }
    else
    {
        TRACE_COUT << "\tNot calling SetSource !\n";
    }

    //----------------
    // Set Module DSAs
    //----------------

    IntS numPins = srcPins.GetNumPins();
    for( int pinIndex=0; pinIndex<numPins; pinIndex++)
    {
        UTL::PinM srcPin = srcPins[pinIndex];
        
        RF_BRICK brickNum = RF_BRICK_1;
        brickNum = RFDIAG.GetBrick( srcPin);
        RF_MODULE portModuleNum = RF_MODULE_1;
        portModuleNum = RFDIAG.GetPortModule( srcPin);

        PinML srcPinML = srcPin;
        utl_IPinML pins = UTL_GetInternalPinML( srcPinML );
        utl_IPinMLIter i_pin = pins.Begin();
        // DSL not used     RF_PORT rfPortInstance = (RF_PORT)((*i_pin).GetBoardChannel());
        RF_MODULE muxModuleNum = RF_MODULE_1;
        muxModuleNum = RFDIAG.GetMuxModule( srcPin);
        
        if(genOpt!=UTL_VOID) // UTL_VOID for reven
        {
            // reddragon
            if( genOpt==2 && rfTone == RF_TONE_1)
                muxModuleNum = RF_MODULE_2;
            else
                muxModuleNum = RF_MODULE_1;
            TRACE_VAR(muxModuleNum)
        } 

        RF_PORT rfportNum = RF_PORT_1;
        rfportNum = RFDIAG.GetPortModuleOutPort( srcPin);
        UnsignedS portModulePortNum = (UnsignedS)rfportNum;
        

        // Mux Module Input DSA
        if(MDsaInCode >= 0)
        {
            // Set Mux Input DSA
            if(rfTone == RF_TONE_1)
            {
                TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_A, " << MDsaInCode*0.25 << ");" << endl;
                RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_A, MDsaInCode*0.25);
            }
            else
            {
                TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_B, " << MDsaInCode*0.25 << ");" << endl;
                RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_B, MDsaInCode*0.25);
            }

        }

        // Mux Module Output DSA
        if(MDsaOutCode >= 0)
        {
            // Set Mux Output DSA
            TRACE_COUT << "RFDIAG.SetMuxOutputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_A, " << MDsaOutCode*0.25 << ");" << endl;
            RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_A, MDsaOutCode*0.25);
        }

        // Port Module Input DSA
        if(PDsaInCode >= 0)
        {
            // Port Module Source Input Mode 
            RFPortSrcModeS portSrcMode = RF_PORT_SRC_MODE_A;
            if( muxModuleNum==2)
            {
                portSrcMode = RF_PORT_SRC_MODE_B;
            }

            // Set Port Input DSA
            TRACE_COUT << "RFDIAG.SetPortSrcInputDSA ( " << brickNum << ", " << portModuleNum << ", "  << portSrcMode << ", " << PDsaInCode*0.25 << " ); " << endl;
            RFDIAG.SetPortSrcInputDSA (brickNum, portModuleNum, portSrcMode, PDsaInCode*0.25); //inputPort=RF_PORT_SRC_MODE_A or RF_PORT_SRC_MODE_B
        }

        // Port Module Output DSA
        if(PDsaOutCode >= 0)
        {
            // Set Port Output DSA
            TRACE_COUT << "RFDIAG.SetPortSrcOutputDSA ( " << brickNum << ", " << portModuleNum << ", " << portModulePortNum << ", " << PDsaOutCode*0.25 << "); " << endl;
            RFDIAG.SetPortSrcOutputDSA (brickNum, portModuleNum, portModulePortNum, PDsaOutCode*0.25); 
        }

        // Port Module PA Code
        if(PPADigPotCode >= 0)  //CSV added the = to allow for DigiPot code to be able to set to 0
        {
            // Set Port Module Output PA            
            RFPortDigPotS portDigPotNum = (RF_PORT_DIG_POT)((int)portModulePortNum);
            RFDIAG.SetPortDigPot(brickNum, portModuleNum, portDigPotNum, PPADigPotCode);
        }
    } // for( int pinIndex)
      
    
    //--------------------
    // Dump Brick Switches
    //--------------------
    if( RFFunctions::Trace) RFDIAG.Dump( 1 );

    //-----------
    // Read Power
    //-----------
    FloatM1D srcLevelM1D(srcPins.GetNumPins(), double(genLevel)); // vrf mode
    FloatM1D srcFreqM1D(srcPins.GetNumPins(), double(genFreq));
    FloatM1D powerM1D(srcPins.GetNumPins(), -99.9);
    FloatM1D powerSumM1D(srcPins.GetNumPins(), 0.0);
    FloatM1D simM1D = srcLevelM1D;
    switch( meterType )
    {
    case 0:
        // Read the Power Meter for Absolute measurements
        {
            // Read multiple times and average
            for( int a = 0; a < meterAvgN; a++ )
            {   
                TIME.Wait(IS_TESTER ? FloatS(0.05) : simWait); //Add back delay due to regression when removed.  See SPR 178750
                TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
                TIME.Wait(IS_TESTER ? meterDelay : simWait);
                
                //DEBUG
                /*
                char* strPSDelay = getenv("RD_DEBUG_PS_DELAY");
                if( strPSDelay)
                { 
                    double psDelay = strtod( strPSDelay, NULL);
                    TRACE_COUT << "TIME.Wait( " << psDelay << ");" << endl;
                    TIME.Wait(IS_TESTER ?  FloatS(psDelay) : simWait) );
                }
                */

                TRACE_COUT << "RFDIAG.MeasureAutoCalLoadBoardPower( " << srcPins << ", " << srcLevelM1D << ", " << srcFreqM1D << ", " << powerM1D << ", " << simM1D << ");" << endl;
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, srcLevelM1D, srcFreqM1D, powerM1D, simM1D); //use autocal power meter  
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;   
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    case 1:
        // Read the Digitizers on Incident Path - use for delta measurements - must be in DefineSetup
        {  
            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl; 
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            TRACE_COUT << "RFFunctions::DigitizerIncidentReadPower( " << srcPins << ");" << endl;
            powerM1D = RFFunctions::DigitizerIncidentReadPower( srcPins);
            
            bool plot = false;
            bool enableTD = false;
            bool enableFD = false;
          //  pRFDiagDig->ReadOverRangeTimeDomainFreqDomain( enableTD, enableFD, plot);

        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    case 2:
        // Read the Detectors on Incident Path - use for delta measurements - must be in DefineSetup
        {
            TRACE_COUT << "RF.Prepare();" << endl;
            RF.Prepare();

            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            TRACE_COUT << "RF.StartMeasure( " << srcPins << ");" << endl;
            RF.StartMeasure(srcPins);

            TRACE_COUT << "RF.ReadPower( " << srcPins << ",  powerM1D, " << simM1D << ");" << "meterAvgN = " << meterAvgN << endl;
            for( int a = 0; a < meterAvgN; a++ )
            {
                RF.ReadPower(srcPins, powerM1D, simM1D);
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
        
    case 3:
    
        {  
            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            if( doDDC)
            {
                TRACE_COUT << "RFFunctions::DigitizerIncidentReadPowerDDC( " << msrPins << ");" << endl;
                powerM1D = RFFunctions::DigitizerIncidentReadPowerDDC( msrPins);
            }
            else
            {
                TRACE_COUT << "RFFunctions::DigitizerIncidentReadPower( " << msrPins << ");" << endl;
            powerM1D = RFFunctions::DigitizerIncidentReadPower( msrPins);
            }
            
            if(0) //PPADigPotCode == 255)
            {
                FloatM1D debugTimeDomain;
                RF.ReadTimeDomain( msrPins[0], RF_DATA_RAW, debugTimeDomain, UTL_VOID);   
 
                FloatM1D spec = 10.0*MATH.Log(MATH.PowerFFT(debugTimeDomain)+1e-20);
                TIME.Wait(0.0);
            }

            bool plot = false;
            bool enableTD = false;
            bool enableFD = false;
          //  pRFDiagDig->ReadOverRangeTimeDomainFreqDomain( enableTD, enableFD, plot);

        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
    

        break;
    default:
        // Read the Power Meter for Absolute measurements
        {
            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            // Read multiple times and average
            for( int a = 0; a < meterAvgN; a++ )
            {
                TRACE_COUT << "RFDIAG.MeasureAutoCalLoadBoardPower( " << srcPins << ", " << srcLevelM1D << ", " << srcFreqM1D << ", " << powerM1D << ", " << simM1D << ");" << endl;
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, srcLevelM1D, srcFreqM1D, powerM1D, simM1D); //use autocal power meter  
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;   
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    } // switch( meterType )
    TRACE_VAR( powerM1D);
    
//    //Trap
//    if(genFreq==8.0e9) //PPADigPotCode==192 && 
//    {
//        TIME.Wait(0.0);
//    }

    // convert MultiSite to SingelSite
    FloatS1D powerS1D(srcPins.GetNumPins(), -99.9);
    for( int i = 0; i < srcPins.GetNumPins(); i++ )
    {
        powerS1D[i] = powerM1D[SITE_1][i];
    }
    TRACE_VAR( powerS1D)
    
    //set generators to minimum level for next setup
    // RFDIAG.SetSource(srcPins, srcPath, -119.0, genFreq, -119.0, genFreq);

    if(Trace) cout << "SourceMeasure(...) END " << endl;
    return powerS1D;
} // SourceMeasure


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
// 4) SourceDefineSetup
FloatS1D SourceMeasureM1DGain(
   PinML        srcPins,           // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
   RFToneS      rfTone,            // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
   RFSrcPathS   srcPath,           // RF_SRC_PATH_1..19
   FloatM1D     srcLevel,          // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
   FloatM1D     srcFreq,           // Hertz
   IntS         MDsaInCode,        // Mux DSA Input Code: 0..N, -1 Not Applicable
   BoolS        MGnEn,             // Mux Gain: True=Thru, False=Gain
   IntS         MDsaOutCode,       // Mux DSA Output Code: 0..N, -1 Not Applicable
   IntS         PDsaInCode,        // Port DSA Input Code: 0..N, -1 Not Applicable
   BoolS        PGnEn,             // Mux Gain: True=Thru, False=Gain
   IntS         PPADigPotCode,     // Port PA Code: 127..255 0=NoChange
   IntS         PDsaOutCode,       // Port DSA Output Code:  0..N
   FloatS       meterDelay,        // Before Measurement
   RFFunctionsMeterS    meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
   UnsignedS    meterAvgN,         // Number of Digitizer or Detector readings averaged
   RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
   FloatM1D     expGain            // Nominal or measured Gain Frequency at another level
   )
{
    if(Trace) cout << "\nSourceGainM1DMeasure( " << "srcPins = " << srcPins << ", " << "rfTone = " << rfTone << ", " << "srcPath = " << srcPath << ", " << "srcLevel = " << srcLevel << ", " << "srcFreq = " << srcFreq << ", " << "MDsaInCode = " << MDsaInCode
       << MGnEn << ", " << "MDsaOutCode = " << MDsaOutCode << ", " << "PDsaInCode = " << PDsaInCode << ", " << PGnEn << ", " << "PPADigPotCode = " << PPADigPotCode << ", " << "PDsaOutCode = " << PDsaOutCode
       << "meterDelay = " << meterDelay << ", " << "meterType = " << meterType << ", " << "meterAvgN = " << meterAvgN << ", " << "nomCalFac = " << nomCalFac << ", " << "expGain = " << expGain << " ) ENTER" << endl;

    FloatS1D gainS1D( srcPins.GetNumPins(), 0.0);
    FloatS1D powerS1D( srcPins.GetNumPins(), 0.0);
    FloatS1D genLevelS1D( srcPins.GetNumPins(), 0.0);
    
    // If not using nominal calfactors program the generator to the ouput level
    FloatM1D genLevel = srcLevel;
    
    // If using source nominal calfactors program the generator to value = output level minus the source gain
    if((nomCalFac | 0x00FF) & RF_NOMINAL_CAL_FACTOR_ALL_SRC) // use nominals for any of the source calfactors
    {
        genLevel = srcLevel - expGain;
    }
    TRACE_VAR(genLevel)
    
    // Convert M1D to S1D
    genLevelS1D = ConvertM1DtoS1D( genLevel);

    powerS1D = SourceM1DMeasure(
       srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
       rfTone,        // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
       srcPath,       // RF_SRC_PATH_1..19
       genLevel,      // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
       srcFreq,       // Hertz
       MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
       MGnEn,         // Mux Gain: True=Thru, False=Gain
       MDsaOutCode,   // Mux DSA Output Code: 0..N, -1 Not Applicable
       PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
       PGnEn,         // Mux Gain: True=Thru, False=Gain
       PPADigPotCode, // Port PA Code: 127..255 0=NoChange
       PDsaOutCode,   // Port DSA Output Code:  0..N
       meterDelay,    // Before Measurement
       meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
       meterAvgN      // Number of Digitizer or Detector readings averaged
       );
       
    gainS1D = powerS1D - genLevelS1D;
    TRACE_VAR(gainS1D)

    if(Trace) cout << "SourceGainM1DMeasure(...) END " << endl;
    return gainS1D;
} // SourceGainM1DMeasure


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// 3) SourceConnect
// 4) SourceDefineSetup
// 5) RFDIAGDigitizerSetProperties ... if using Digitizer
// 6) RFDIAGDigitizerSetup ... if using Digitizer
FloatS1D SourceM1DMeasure(
   PinML        srcPins,        // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
   RFToneS      rfTone,         // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
   RFSrcPathS   srcPath,        // RF_SRC_PATH_1..19
   FloatM1D     genLevel,       // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
   FloatM1D     genFreq,        // Hertz
   IntS         MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
   BoolS        MGnEn,          // Mux Gain: True=Thru, False=Gain
   IntS         MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
   IntS         PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
   BoolS        PGnEn,          // Mux Gain: True=Thru, False=Gain
   IntS         PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
   IntS         PDsaOutCode,    // Port DSA Output Code:  0..N
   FloatS       meterDelay,     // Before Measurement
   RFFunctionsMeterS meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   UnsignedS    meterAvgN       // Number of Digitizer or Detector readings averaged
   )
{ 
    if(Trace) cout << "\nSourceM1DMeasure( " << "srcPins = " << srcPins << ", " << "rfTone = " << rfTone << ", " << "srcPath = " << srcPath << ", " << "genLevel = " << genLevel << ", " << "genFreq = " << genFreq << ", " << "MDsaInCode = " << MDsaInCode
       <<  ", " << MGnEn << ", " << "MDsaOutCode = " << MDsaOutCode << ", " << "PDsaInCode = " << PDsaInCode << ", " << PGnEn << ", " << "PPADigPotCode = " << PPADigPotCode << ", " << "PDsaOutCode = " << PDsaOutCode << ", "
       << "meterDelay = " << meterDelay << ", " << "meterType = " << meterType << ", " << "meterAvgN = " << meterAvgN <<  " ) ENTER " << endl;

    FloatS simWait(1e-9);

    //-------------
    // Set Source
    //-------------
    FloatM1D noLevel( srcPins.GetNumPins(), -119.0);
    if(rfTone == RF_TONE_1)
    {   // Tone 1
        TRACE_COUT << "RFDIAG.SetSource(" << srcPins << ", " << srcPath << ", " << genLevel << ", " << genFreq << ", " << -119.0 << ", " << genFreq << "); " << endl;
        RFDIAG.SetSource(srcPins, srcPath, genLevel, genFreq, noLevel, genFreq);  //set source path
    }
    else
    {   // Tone 2
        TRACE_COUT << "RFDIAG.SetSource(" << srcPins << ", " << srcPath << ", " << -119.0 << ", " << genFreq << ", " << genLevel << ", " << genFreq << ");" << endl;
        RFDIAG.SetSource(srcPins, srcPath, noLevel, genFreq, genLevel, genFreq);  //set source path
    }

    //----------------
    // Set Module DSAs
    //----------------

    IntS numPins = srcPins.GetNumPins();
    for( int pinIndex=0; pinIndex<numPins; pinIndex++)
    {
        UTL::PinM srcPin = srcPins[pinIndex];
        
        RF_BRICK brickNum = RF_BRICK_1;
        brickNum = RFDIAG.GetBrick( srcPin);
        RF_MODULE portModuleNum = RF_MODULE_1;
        portModuleNum = RFDIAG.GetPortModule( srcPin);

        PinML srcPinML = srcPin;
        utl_IPinML pins = UTL_GetInternalPinML( srcPinML );
        utl_IPinMLIter i_pin = pins.Begin();
        RF_PORT rfPortInstance = (RF_PORT)((*i_pin).GetBoardChannel());
        RF_MODULE muxModuleNum = RFDIAG.GetMuxModule( srcPin);
        
        RF_PORT rfportNum = RFDIAG.GetPortModuleOutPort( srcPin);
        UnsignedS portModulePortNum = (UnsignedS)rfportNum;
        

        // Mux Module Input DSA
        if(MDsaInCode >= 0)
        {
            // Set Mux Input DSA
            if(rfTone == RF_TONE_1)
            {
                TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_A, " << MDsaInCode*0.25 << ");" << endl;
                RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_A, MDsaInCode*0.25);
            }
            else
            {
                TRACE_COUT << "RFDIAG.SetMuxInputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_B, " << MDsaInCode*0.25 << ");" << endl;
                RFDIAG.SetMuxInputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_B, MDsaInCode*0.25);
            }

        }

        // Mux Module Output DSA
        if(MDsaOutCode >= 0)
        {
            // Set Mux Output DSA
            TRACE_COUT << "RFDIAG.SetMuxOutputDSA( " << brickNum << ", " << muxModuleNum << ", RF_MUX_INPUT_A, " << MDsaOutCode*0.25 << ");" << endl;
            RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, RF_MUX_INPUT_A, MDsaOutCode*0.25);
        }

        // Port Module Input DSA
        if(PDsaInCode >= 0)
        {
            // Port Module Source Input Mode 
            RFPortSrcModeS portSrcMode = RF_PORT_SRC_MODE_A;
            if( muxModuleNum==2)
            {
                portSrcMode = RF_PORT_SRC_MODE_B;
            }

            // Set Port Input DSA
            TRACE_COUT << "RFDIAG.SetPortSrcInputDSA ( " << brickNum << ", " << portModuleNum << ", "  << portSrcMode << ", " << PDsaInCode*0.25 << " ); " << endl;
            RFDIAG.SetPortSrcInputDSA (brickNum, portModuleNum, portSrcMode, PDsaInCode*0.25); //inputPort=RF_PORT_SRC_MODE_A or RF_PORT_SRC_MODE_B
        }

        // Port Module Output DSA
        if(PDsaOutCode >= 0)
        {
            // Set Port Output DSA
            TRACE_COUT << "RFDIAG.SetPortSrcOutputDSA ( " << brickNum << ", " << portModuleNum << ", " << portModulePortNum << ", " << PDsaOutCode*0.25 << "); " << endl;
            RFDIAG.SetPortSrcOutputDSA (brickNum, portModuleNum, portModulePortNum, PDsaOutCode*0.25); 
        }

        // Port Module PA Code
        if(PPADigPotCode > 0)
        {
            // Set Port Module Output PA            
            RFPortDigPotS portDigPotNum = (RF_PORT_DIG_POT)((int)portModulePortNum);
            RFDIAG.SetPortDigPot(brickNum, portModuleNum, portDigPotNum, PPADigPotCode);

        }
    } // for( int pinIndex)
      
    
    //--------------------
    // Dump Brick Switches
    //--------------------
    if( RFFunctions::Trace) RFDIAG.Dump( 1 );

    //-----------
    // Read Power
    //-----------
    FloatM1D srcLevelM1D = genLevel;
    FloatM1D srcFreqM1D = genFreq;
    FloatM1D powerM1D(srcPins.GetNumPins(), -99.9);
    FloatM1D powerSumM1D(srcPins.GetNumPins(), 0.0);
    FloatM1D simM1D = srcLevelM1D;
    
    switch( meterType )
    {
    case 0:
        // Read the Power Meter for Absolute measurements
        {
            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            // Read multiple times and average
            for( int a = 0; a < meterAvgN; a++ )
            {
                TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
                TIME.Wait(IS_TESTER ? meterDelay : simWait);

                TRACE_COUT << "RFDIAG.MeasureAutoCalLoadBoardPower( " << srcPins << ", " << srcLevelM1D << ", " << srcFreqM1D << ", " << powerM1D << ", " << simM1D << ");" << endl;
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, srcLevelM1D, srcFreqM1D, powerM1D, simM1D); //use autocal power meter  
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;   
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    case 1:
        // Read the Digitizers on Incident Path - use for delta measurements - must be in DefineSetup

        { 
            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            powerM1D = RFFunctions::DigitizerIncidentReadPower( srcPins );
              
            bool plot = false;
            bool enableTD = false;
            bool enableFD = false;
          //  pRFDiagDig->ReadOverRangeTimeDomainFreqDomain( enableTD, enableFD, plot);
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    case 2:
        // Read the Detectors on Incident Path - use for delta measurements - must be in DefineSetup
        {
            TRACE_COUT << "RF.Prepare();" << endl;
            RF.Prepare();

            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            TRACE_COUT << "RF.StartMeasure( " << srcPins << ");" << endl;
            RF.StartMeasure(srcPins);

            TRACE_COUT << "RF.ReadPower( " << srcPins << ",  powerM1D, " << simM1D << ");" << "meterAvgN = " << meterAvgN << endl;
            for( int a = 0; a < meterAvgN; a++ )
            {
                RF.ReadPower(srcPins, powerM1D, simM1D);
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    default:
        // Read the Power Meter for Absolute measurements
        {
            TRACE_COUT << "TIME.Wait( " << meterDelay << ");" << endl;
            TIME.Wait(IS_TESTER ? meterDelay : simWait);

            // Read multiple times and average
            for( int a = 0; a < meterAvgN; a++ )
            {
                RFDIAG.MeasureAutoCalLoadBoardPower(srcPins, srcLevelM1D, srcFreqM1D, powerM1D, simM1D); //use autocal power meter  
                powerSumM1D += powerM1D;
            }
            powerM1D = powerSumM1D / (double)meterAvgN;   
        }
        if(IS_SIM)
        {
            powerM1D = simM1D;
        }
        break;
    } // switch( meterType )
    TRACE_VAR( powerM1D);

    // convert MultiSite to SingelSite
    FloatS1D powerS1D(srcPins.GetNumPins(), -99.9);
    powerS1D = ConvertM1DtoS1D( powerM1D);
    TRACE_VAR( powerS1D)

    if(Trace) cout << "SourceM1DMeasure(...) END " << endl;
    return powerS1D;
} // SourceMeasure


//-------------------------------------------------------------------------------------------------

IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    double Nyquist = sample_rate/2.0;
    double Fourier = sample_rate/FloatS((double)num_samples);
    double aliasfreq;
    int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
        aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
    else
        aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());

    return(MATH.Round(FloatS(aliasfreq/Fourier)));
}

//-------------------------------------------------------------------------------------------------
// Set in DigitizerIncidentSetup() or DigitizerLoopbackSetup()used in DigitizerIncidentReadPower in RFFunctions name space
FloatS          gLoOffset; 
RFFilterTypeS   gFilterType;  
FloatS          gIfFltF;  
FloatS          gDiplxF; 
BoolS           gDoDDC; 
UnsignedS       gDeciRatio; 
UnsignedS       gDeciNs;
FloatS          gDigFs;
UnsignedS       gDigNs; 
FloatS          gDigFF;
IntS            gToneBin;
FloatS          gDigFltF;
UnsignedS       gPowAvg;

// Prerequisites
// DigitizerIncidentSetup() or DigitizerLoopbackSetup()
//-------------------------------------------------------------------------------------------------
FloatM1D DigitizerIncidentReadPower( PinML srcPins)
{  

    // Get Settings from DigitizerIncidentSetup() or DigitizerLoopbackSetup()
    FloatS loOffset = RFFunctions::gLoOffset;               TRACE_VAR(loOffset)
    RFFilterTypeS filterType = RFFunctions::gFilterType;    TRACE_VAR(filterType)  
    FloatS ifFltF = RFFunctions::gIfFltF;                   TRACE_VAR(ifFltF)
    FloatS diplxF = RFFunctions::gDiplxF;                   TRACE_VAR(diplxF)
    BoolS doDDC = RFFunctions::gDoDDC;                      TRACE_VAR(doDDC)
    UnsignedS deciRatio = RFFunctions::gDeciRatio;          TRACE_VAR(deciRatio) 
    UnsignedS deciNs = RFFunctions::gDeciNs;                TRACE_VAR(deciNs)
    FloatS digFs = RFFunctions::gDigFs;                     TRACE_VAR(digFs)
    UnsignedS digNs = RFFunctions::gDigNs;                  TRACE_VAR(digNs)
    FloatS DigFF = RFFunctions::gDigFF;                     TRACE_VAR(DigFF)
    IntS toneBin = RFFunctions::gToneBin;                   TRACE_VAR(toneBin)
    FloatS digFltF = RFFunctions::gDigFltF;                 TRACE_VAR(digFltF)
    UnsignedS powAvg = RFFunctions::gPowAvg;                TRACE_VAR(powAvg)

    int numPins = srcPins.GetNumPins();
    FloatM1D powerM1D( numPins, -999.0);

    // NON-DDC Only 
    if( doDDC)
    {
        std::cout << "ERROR DigitizerIncidentReadPower call in DDC mode: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        FloatM1D junk (1, 0.0);
        return(junk);
    }

    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
    {
        // Note: in loopback the measure pins are passed in as srcPins
        PinM msrPin = srcPins[pinIdx]; 
        
        clock_t s_t, r_t, e_t;
        s_t =  clock();
    
        // Measure 
        TRACE_COUT << "RF.StartMeasure( " << msrPin << ");" << endl;    
        RF.StartMeasure( msrPin);
    
        RF.SetTimeout(5.0);
     
        //IntS toneBin = BinNumberReal(MATH.Abs(loOffset), digFs, digNs);   //MATH.Round(MATH.Abs(loOffset)/DigFF);
        //toneBin = BinNumberReal(MATH.Abs(loOffset), digFs, digNs);   //MATH.Round(MATH.Abs(loOffset)/DigFF);
        //TRACE_VAR(toneBin)
        
        r_t =  clock();
        FloatM1D timeDomain;
        TRACE_COUT << "RF.ReadTimeDomain( " << msrPin << ", RF_DATA_RAW, timeDomain, UTL_VOID);" << endl;
        RF.ReadTimeDomain( msrPin, RF_DATA_RAW, timeDomain, UTL_VOID); 
        TRACE_VAR( timeDomain)  
        
        e_t =  clock();
        TRACE_COUT << "DigitizerIncidentReadPowerDDC convert time = " << (double)((r_t-s_t))/CLOCKS_PER_SEC 
                                    << " read time =" << (double)((e_t-r_t))/CLOCKS_PER_SEC 
                                    << " total time =" << (double)((e_t-s_t))/CLOCKS_PER_SEC  << "  ";
    
        if(timeDomain.GetSize()!=digNs*powAvg)
        {
            std::cout<<"ERROR invaid number of samples"<<std::endl;
            FloatM1D junk (1, 0.0);
            return(junk);
        }
        
        FloatM1D pfft(digNs/2+1,0.0);
        for(int i = 0;i<powAvg;++i)
        {
            pfft+=MATH.PowerFFT(timeDomain.Slice((int)(i*digNs), (int)(i*digNs + digNs -1)));
        }
        pfft/=(double)powAvg;
        TRACE_VAR(pfft)
       
        FloatM1D fd = CONV.VoltsTodBm(MATH.Sqrt(pfft/2.0), 50.0);
        TRACE_VAR(fd)
        FloatM tonePower = fd[toneBin];
        TRACE_VAR(tonePower)
        
        FloatM totPower = MATH.Sum(pfft.Slice(1, pfft.GetSize()-1));
        FloatM nPower = totPower-pfft[toneBin];
        FloatM tPowerPerBin = nPower/(pfft.GetSize()-2);
        FloatM snr = pfft[toneBin]/nPower;
        FloatM snrdB = 10.0*MATH.Log(snr + 1e-19);
        
        if(Trace)
        { 
            printf("SigPower = ");CONV.VoltsTodBm(MATH.Sqrt(pfft[toneBin]/2.0), 50.0).Print();
            printf("N Power Per Bin = ");CONV.VoltsTodBm(MATH.Sqrt(tPowerPerBin/2.0), 50.0).Print();
        }  
        powerM1D.SetValue(pinIdx, tonePower);
    } //for (int pinIdx = 0; pinIdx < numPins;
    
    TRACE_VAR( powerM1D )        
     
    return powerM1D;
    
} // DigitizerIncidentReadPower

// Prerequisites
// DigitizerIncidentSetup() or DigitizerLoopbackSetup()
//-------------------------------------------------------------------------------------------------
FloatM1D DigitizerIncidentReadPowerDDC( PinML srcPins)
{ 
    // Get Settings from DigitizerIncidentSetup() or DigitizerLoopbackSetup()
    FloatS loOffset = RFFunctions::gLoOffset;               TRACE_VAR(loOffset) 
    RFFilterTypeS filterType = RFFunctions::gFilterType;    TRACE_VAR(filterType)
    FloatS ifFltF = RFFunctions::gIfFltF;                   TRACE_VAR(ifFltF)  
    FloatS diplxF = RFFunctions::gDiplxF;                   TRACE_VAR(diplxF)  
    BoolS doDDC = RFFunctions::gDoDDC;                      TRACE_VAR(doDDC)  
    UnsignedS deciRatio = RFFunctions::gDeciRatio;          TRACE_VAR(deciRatio)  
    UnsignedS deciNs = RFFunctions::gDeciNs;                TRACE_VAR(deciNs)  
    FloatS digFs = RFFunctions::gDigFs;                     TRACE_VAR(digFs)  
    UnsignedS digNs = RFFunctions::gDigNs;                  TRACE_VAR(digNs)  
    FloatS DigFF = RFFunctions::gDigFF;                     TRACE_VAR(DigFF)  
    IntS toneBin = RFFunctions::gToneBin;                   TRACE_VAR(toneBin)  
    FloatS digFltF = RFFunctions::gDigFltF;                 TRACE_VAR(digFltF)  
    UnsignedS powAvg = RFFunctions::gPowAvg;                TRACE_VAR(powAvg)    

    int numPins = srcPins.GetNumPins();
    FloatM1D powerM1D( numPins, -999.0);

    // DDC Only 
    if( !doDDC  )
    {
        std::cout << "ERROR DigitizerIncidentReadPowerDDC call in NON-DDC mode: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        FloatM1D junk (1, 0.0);
        return(junk);
    }
    if( (toneBin!=0) )
    {
        std::cout << "ERROR DigitizerIncidentReadPowerDDC toneBin is not 0: File " << __FILE__ << " Line " << __LINE__ << std::endl;
        FloatM1D junk (1, 0.0);
        return(junk);
    }
    
    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
    {
        // Note: in loopback the measure pins are passed in as srcPins
        PinM msrPin = srcPins[pinIdx]; 
        
        clock_t s_t, r_t, e_t;
        s_t =  clock();
    
        // Measure 
        TRACE_COUT << "RF.StartMeasure( " << msrPin << ");" << endl;     
        RF.StartMeasure( msrPin);
        RF.SetTimeout(5.0);
        
        r_t =  clock();
        FloatM1D timeDomain, timeDomainSim(UTL_VOID);
        if(IS_SIM)
          timeDomainSim.Resize(deciNs*powAvg*2, 0.1);
        TRACE_COUT << "RF.ReadTimeDomain( " << msrPin << ", RF_DATA_RAW, timeDomain, timeDomainSim);" << endl;
        RF.ReadTimeDomain( msrPin, RF_DATA_RAW, timeDomain, timeDomainSim);
        TRACE_VAR(timeDomain)   
        
        BoolM overRangeFlag;
        RF.ReadDigitizerOverrangeFlag( msrPin, overRangeFlag);
        if (overRangeFlag[SITE_1])
        {
            /* TODO : put back in once RedDragon <600MHz issues resolved
            std::cout << "**OVERRANGE Detected: File " << __FILE__ << " Line " << __LINE__ << std::endl;
            FloatM1D junk (1, 0.0);
            return(junk);
            */
        }
        
        e_t =  clock();
        TRACE_COUT << "DigitizerIncidentReadPowerDDC convert time = " << (double)((r_t-s_t))/CLOCKS_PER_SEC 
                                    << " read time =" << (double)((e_t-r_t))/CLOCKS_PER_SEC 
                                    << " total time =" << (double)((e_t-s_t))/CLOCKS_PER_SEC << "  ";
    
        UnsignedS tdSize = timeDomain.GetSize();
        if( tdSize != deciNs*powAvg*2)
        {
            std::cout << "ERROR invaid number of samples: File " << __FILE__ << " Line " << __LINE__ << std::endl;
            FloatM1D junk (1, 0.0);
            return(junk);
        }
        
        //*******************************************
        //Debug storage of new captures, last capture
        if (tdAryPrior_pwrAvgs.GetSize(1) != powAvg || tdAryPrior_pwrAvgs.GetSize(2) != 2*deciNs)
            tdAryPrior_pwrAvgs.Resize(powAvg, 2*deciNs, 0.0);
        if (tdAryLast_pwrAvgs.GetSize(1) != powAvg || tdAryLast_pwrAvgs.GetSize(2) != 2*deciNs)
            tdAryLast_pwrAvgs.Resize(powAvg, 2*deciNs, 0.0);
    
        //Store the "Last" capture as prior
        tdAryPrior_pwrAvgs    = tdAryLast_pwrAvgs;
        //*********************************************
        
        // Power Average
        FloatM1D pfft(deciNs,IS_SIM ? 1.0 : 0.0);
        TRACE_VAR(pfft) 
    
        for(int i = 0;i<powAvg;++i)
        {
            //TRACE_VAR(i)
            int beginN = (int)(i*deciNs*2);
            //TRACE_VAR(beginN)
            int endN   = (int)(i*deciNs*2 + deciNs*2 - 1);
            //TRACE_VAR(endN)
    
            FloatM1D tdSlice = timeDomain.Slice(beginN, endN);
    
            if (false)
            {
                FloatM maxVoltsDig = MATH.Max(tdSlice);
                printf("\t\t****DigVoltsPeak = "); maxVoltsDig.Print();
                //TRACE_VAR(tdSlice)
            }
    
            FloatM1D powerSlice = MATH.ComplexPowerFFT(tdSlice);
            pfft+=powerSlice;
            
            //Debug vars
            tdAryLast_pwrAvgs.SetValue(i, tdSlice);
    
        }
        pfft/=(double)powAvg;
        TRACE_VAR(pfft) 
       
       
        FloatM1D fd = CONV.VoltsTodBm(MATH.Sqrt(pfft/2.0), 50.0);
        TRACE_VAR(fd)
    
        FloatM tonePwr = fd[toneBin]; // toneBin=0
        TRACE_VAR(tonePwr)
    
        if(Trace)
        {
            FloatM totPower = MATH.Sum(pfft.Slice(0, pfft.GetSize()-1));
            FloatM nPower = totPower-pfft[toneBin];
            FloatM tPowerPerBin = nPower/(pfft.GetSize()-2);
            FloatM snr = pfft[toneBin]/nPower;
            //FloatM snrdB = 10.0*MATH.Log(snr + 1e-19);
    
            printf("totPower = "); totPower.Print();
            printf("nPower = "); nPower.Print();
            printf("totPower PerBin= "); tPowerPerBin.Print();
            printf("SigPower = ");CONV.VoltsTodBm(MATH.Sqrt(pfft[toneBin]/2.0), 50.0).Print();
            printf("N Power Per Bin = ");CONV.VoltsTodBm(MATH.Sqrt(tPowerPerBin/2.0), 50.0).Print();
        }
    
    /*
        // Tone Power
        FloatM tonePwr = CONV.VoltsTodBm(MATH.Sqrt( pfft[0]/2.0), 50.0 ); 
        TRACE_VAR(tonePwr)
        
    */        
        powerM1D.SetValue(pinIdx, tonePwr);
    } //for (int pinIdx = 0; pinIdx < numPins;
    
    TRACE_VAR( powerM1D )
    return powerM1D;
    
} // DigitizerIncidentReadPowerDDC


//-------------------------------------------------------------------------------------------------

FloatM1D DigitizerIncidentRFReadPower( PinML srcPins )
{  

    TRACE_COUT << "RF.StartMeasure(" << srcPins << ");" << endl;
    RFDIAG.StartMeasure(srcPins);

    // Settings
    TRACE_COUT << "RF.SetTimeout(5.0);"<< endl;
    RF.SetTimeout(5.0);

    FloatM1D powerM1D, powerSimM1D(UTL_VOID);
    if(IS_SIM)
      powerSimM1D.Resize(srcPins.GetNumPins(), -99.99);

    TRACE_COUT << "RF.ReadPower( " << srcPins << ",  " << powerM1D << " );" << endl;
    RF.ReadPower(srcPins, powerM1D, powerSimM1D);

    TRACE_VAR( powerM1D )
    return powerM1D;
    
} // DigitizerIncidentRFReadPower



//-------------------------------------------------------------------------------------------------

void DigitizerIncidentSetup(  PinML srcPins, FloatS msrLevel, FloatS srcFreq, FloatS VecDSAAtten, FloatS ifDSAAtten, int code, FloatS loOffset, RFFilterTypeS filterType,  FloatS ifFltF, FloatS diplxF, FloatS digFs, UnsignedS digNs, FloatS digFltF, BoolS doDDC, UnsignedS deciRatio, UnsignedS deciNs, UnsignedS powAvg )
{
    // Save Settings for use in ReadPower
    RFFunctions::gLoOffset = loOffset; 
    RFFunctions::gFilterType = filterType;  
    RFFunctions::gIfFltF = ifFltF;  
    RFFunctions::gDiplxF = diplxF; 
    RFFunctions::gDoDDC = doDDC; 
    RFFunctions::gDeciRatio = deciRatio; 
    RFFunctions::gDeciNs = deciNs;
    RFFunctions::gDigFs = digFs;
    RFFunctions::gDigNs = digNs; 
    RFFunctions::gDigFltF = digFltF;
    RFFunctions::gPowAvg = powAvg;


    PinM srcPin = srcPins[0];
    PinM msrPin = srcPins[0];

    // Measure  
    TRACE_COUT << "RFDIAG.SetMeasureUser( " << srcPin << ", RF_RCV_PATH_7, RF_REFLECTED, " << msrLevel << ", " << srcFreq << ", " << loOffset << ", " << filterType << ", " << ifFltF << ", " << diplxF << ");" << endl;     
    RFDIAG.SetMeasureUser(srcPin, RF_RCV_PATH_7, RF_REFLECTED, msrLevel, srcFreq, loOffset, filterType, ifFltF, diplxF);
 
    // Digitizer   
    FloatS DigFF = 0.0;
    IntS toneBin = 0;
    if( doDDC)
    {
        DigFF = digFs/deciNs;
        toneBin = 0;
    }
    else
    {
        DigFF = digFs/digNs;
        toneBin =   BinNumberReal(MATH.Abs(loOffset), digFs, digNs); //(double) MATH.Round(MATH.Abs(loOffset)/DigFF);
    }        
    RFFunctions::gDigFF = DigFF;    
    RFFunctions::gToneBin = toneBin;

    FloatS digFilt = digFltF;
    int averages = floor(pow(10.0, ((double)code*0.25)/10.0)/2);
    if(averages>512)averages = 512;
    if(averages<1)averages = 1;
    TRACE_VAR( averages)


    if( doDDC)
    {
        // DDC
        FloatM CarrierM = loOffset;
        FloatM FrequencyM = loOffset;
        TRACE_COUT << srcPins << ", " << digFs << ", " << deciRatio << ", " << deciNs*powAvg << ",  DSP_FILTER_BYPASS" << ", DSP_CONVERTER_HIGH_SPEED" << ",  RF_HIGH_PRECISION" << ", " << averages << ", RF_AVERAGE_UTP " << ", " << 1 << ", " << CarrierM << ", RF_LO_FREQUENCY " << ", " << FrequencyM << ", false,  false)" << endl;
        RF.SetDigitizer(
                    srcPins,
                    digFs,
                    deciRatio,
                    deciNs*powAvg,
                    DSP_FILTER_BYPASS, //hbFilterType,
                    DSP_CONVERTER_HIGH_SPEED, //hbFilterFreq, 
                    RF_HIGH_PRECISION,
                    averages,
                    RF_AVERAGE_UTP,
                    1,
                    CarrierM,
                    RF_LO_FREQUENCY,
                    FrequencyM,
                    false,
                    false
                    );
    }
    else
    {
        // NonDDC
        TRACE_COUT << "RF.SetDigitizer( " << srcPin << ", " << digFs << ", " << digNs*powAvg << ", " << digFltF << ", RF_HIGH_PRECISION, " << averages << ", RF_AVERAGE_UTP, 1, false);" << endl;
        RF.SetDigitizer(srcPin, digFs, digNs*powAvg, digFltF, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);
/*
        FloatM CarrierM = 0.0;
        FloatM FrequencyM = loOffset;
        TRACE_COUT << srcPins << ", " << digFs << ", " << 1 << ", " << digNs*powAvg << ",  DSP_FILTER_BYPASS" << ", DSP_CONVERTER_HIGH_SPEED" << ",  RF_HIGH_PRECISION" << ", " << averages << ", RF_AVERAGE_UTP " << ", " << 1 << ", " << 0.0 << ", RF_LO_FREQUENCY " << ", " << FrequencyM << ", false,  false)" << endl;
        RF.SetDigitizer(
                    srcPins,
                    digFs,
                    1, //deciRatio,
                    digNs*powAvg,
                    DSP_FILTER_BYPASS, //hbFilterType,
                    DSP_CONVERTER_HIGH_SPEED, //hbFilterFreq, 
                    RF_HIGH_PRECISION,
                    averages,
                    RF_AVERAGE_UTP,
                    1,
                    CarrierM,
                    RF_LO_FREQUENCY,
                    FrequencyM,
                    false,
                    false
                    );
*/
    }
    
    // Prepare                      
    RF.Prepare();
    
    RF_BRICK brickNum = RF_BRICK_1;
    brickNum = RFDIAG.GetBrick(srcPin);
    RF_MODULE portModuleNum = RF_MODULE_1;
    portModuleNum = RFDIAG.GetPortModule(srcPin);

    PinML srcPinML = srcPin;
    utl_IPinML pins = UTL_GetInternalPinML(srcPinML);
    utl_IPinMLIter i_pin = pins.Begin();
    RF_PORT rfPortInstance = (RF_PORT)((*i_pin).GetBoardChannel());
    RF_MODULE muxModuleNum = RFDIAG.GetMuxModule(srcPin);

    RF_PORT rfportNum = RFDIAG.GetPortModuleOutPort(srcPin);
    UnsignedS portModulePortNum = (UnsignedS)rfportNum;

    RF_PORT_FILTER ifFilter = RF_RD_FILTER_LP_1000MHZ;  // RF_PORT_FILTER_LP_200MHZ;
    double dsaAtten = ifDSAAtten; // 4.0;  //(double)(RF_DSA_31_50_dB) / 4.0;
 
    // IF DSA    
    RFDIAG.SetPortRcvIF(brickNum, portModuleNum, RF_PORT_DIPLEXER_400MHZ, dsaAtten, ifFilter);
    
    // Vec DSA    
    FloatM1D dsaValue(1, (double)VecDSAAtten);
    RFDIAG.SetPortVectorDSA(srcPin, dsaValue);    
    TRACE_VAR( dsaValue)    

} // DigitizerIncidentSetup


//-------------------------------------------------------------------------------------------------

void DigitizerLoopbackSetup(   PinML srcPins, PinML msrPins, FloatS msrLevel, FloatS srcFreq, FloatS DUTDSAAtten, FloatS IFDSAAtten, int code, FloatS loOffset, RFFilterTypeS filterType ,  FloatS ifFltF,  FloatS diplxF, FloatS digFs, UnsignedS digNs, FloatS digFltF, BoolS doDDC, UnsignedS deciRatio, UnsignedS deciNs, UnsignedS powAvg )
{
    // Save Settings for use in ReadPower
    RFFunctions::gLoOffset = loOffset; 
    RFFunctions::gFilterType = filterType;  
    RFFunctions::gIfFltF = ifFltF;  
    RFFunctions::gDiplxF = diplxF; 
    RFFunctions::gDoDDC = doDDC; 
    RFFunctions::gDeciRatio = deciRatio; 
    RFFunctions::gDeciNs = deciNs;
    RFFunctions::gDigFs = digFs;
    RFFunctions::gDigNs = digNs; 
    RFFunctions::gDigFltF = digFltF;
    RFFunctions::gPowAvg = powAvg;
    
    int numPins = msrPins.GetNumPins();
    for (int pinIdx = 0; pinIdx < numPins; pinIdx++)
    {
        PinM msrPin = msrPins[pinIdx];
    
        // Measure
        RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_4, RF_SCALAR, msrLevel, srcFreq, loOffset, filterType, ifFltF, diplxF);
     
        // Digitizer   
        FloatS DigFF = 0.0;
        IntS toneBin = 0;
        if( doDDC)
        {
            DigFF = digFs/deciNs;
            toneBin = 0;
        }
        else
        {
            DigFF = digFs/digNs;
            toneBin = BinNumberReal(MATH.Abs(loOffset), digFs, digNs); 
        }
        RFFunctions::gDigFF = DigFF;    
        RFFunctions::gToneBin = toneBin;
    
        int averages = floor(pow(10.0, ((double)code*0.25)/10.0)/8);
        if(averages>512) averages = 512;
        if(averages<1)averages = 1;
    
        TRACE_COUT << "DigitizerLoopbackSetup UTP averages = " << averages << " at level = " << msrLevel << " at " << srcFreq << "Hz" ;
        
        if( doDDC)
        {
            // DDC
            FloatM CarrierM = loOffset;
            FloatM FrequencyM = loOffset;
            TRACE_COUT << "RF.SetDigitizer( " << msrPin << ", " << digFs << ", " << deciRatio << ", " << deciNs*powAvg << ",  DSP_FILTER_BYPASS" << ", DSP_CONVERTER_HIGH_SPEED" << ",  RF_HIGH_PRECISION" << ", " << averages << ", RF_AVERAGE_UTP " << ", " << 1 << ", " << CarrierM << ", RF_LO_FREQUENCY " << ", " << FrequencyM << ", false,  false)" << endl;       
            RF.SetDigitizer( msrPin, 
                             digFs, 
                             deciRatio, 
                             deciNs*powAvg, 
                             DSP_FILTER_BYPASS, 
                             DSP_CONVERTER_HIGH_SPEED, 
                             RF_HIGH_PRECISION, 
                             averages, 
                             RF_AVERAGE_UTP, 
                             1,
                             CarrierM, 
                             RF_LO_FREQUENCY, 
                             FrequencyM, 
                             false, 
                             false );
        }
        else
        {
            // Non-DDC        
            TRACE_COUT << "RF.SetDigitizer( " << msrPin << ", " << digFs << ", " << digNs*powAvg << ", " << digFltF << ", RF_HIGH_PRECISION, " << averages << ", RF_AVERAGE_UTP, 1, false);" << endl;
            RF.SetDigitizer(msrPin, digFs, digNs*powAvg, digFltF, RF_HIGH_PRECISION, averages, RF_AVERAGE_UTP, 1, false);
    /*
            FloatM CarrierM = 0.0;
            FloatM FrequencyM = loOffset;
            TRACE_COUT << "RF.SetDigitizer( " << msrPin << ", " << digFs << ", " << 1 << ", " << digNs*powAvg << ",  DSP_FILTER_BYPASS" << ", DSP_CONVERTER_HIGH_SPEED" << ",  RF_HIGH_PRECISION" << ", " << averages << ", RF_AVERAGE_UTP " << ", " << 1 << ", " << CarrierM << ", RF_LO_FREQUENCY " << ", " << FrequencyM << ", false,  false)" << endl;       
            RF.SetDigitizer( msrPin, 
                             digFs, 
                             1, //deciRatio, 
                             digNs*powAvg, 
                             DSP_FILTER_BYPASS, 
                             DSP_CONVERTER_HIGH_SPEED, 
                             RF_HIGH_PRECISION, 
                             averages, 
                             RF_AVERAGE_UTP, 
                             1,
                             CarrierM, 
                             RF_LO_FREQUENCY, 
                             FrequencyM, 
                             false, 
                             false );
    */
        }
        
        // Prepare 
        TRACE_COUT << "RF.Prepare();" << endl;
        RF.Prepare();
     
        RF_BRICK brickNum = RF_BRICK_1;
        brickNum = RFDIAG.GetBrick(msrPin);
        RF_MODULE portModuleNum = RF_MODULE_1;
        portModuleNum = RFDIAG.GetPortModule(msrPin);
    
        PinML srcPinML = msrPin;
        utl_IPinML pins = UTL_GetInternalPinML(srcPinML);
        utl_IPinMLIter i_pin = pins.Begin();
        RF_PORT rfPortInstance = (RF_PORT)((*i_pin).GetBoardChannel());
        RF_MODULE muxModuleNum = RFDIAG.GetMuxModule(msrPin);
    
        RF_PORT rfportNum = RFDIAG.GetPortModuleOutPort(msrPin);
        UnsignedS portModulePortNum = (UnsignedS)rfportNum;
    
        RF_PORT_FILTER ifFilter = RF_RD_FILTER_LP_1000MHZ;  
    
        double dsaAtten = IFDSAAtten; // 4.0;  //(double)(RF_DSA_31_50_dB) / 4.0;
     
        // IF DSA    
        TRACE_COUT << "RFDIAG.SetPortRcvIF( " << brickNum << ", " << portModuleNum << ", " << "RF_PORT_DIPLEXER_400MHZ" << ", " << dsaAtten << ", " << ifFilter << ");" << endl;  
        RFDIAG.SetPortRcvIF(brickNum, portModuleNum, RF_PORT_DIPLEXER_400MHZ, dsaAtten, ifFilter);
        
        // Measure RF DSA - DUT DSA  
        FloatM1D dsaValue(1, (double)DUTDSAAtten); 
    
        TRACE_COUT << "RFDIAG.SetPortOutputDSA( " << msrPin << ", " << dsaValue << ");" << endl;
        RFDIAG.SetPortOutputDSA( msrPin, dsaValue);
    
        TRACE_VAR( dsaValue)
    } //for (int pinIdx = 0; pinIdx < numPins; 
    
/*    
    //TODO: REMOVE THIS ONCE NIRAJ FIXES UP THE LO MUX PROGRAMMING
    //      Delay a large amount every time that the frequency changes
    double freqDelay  = 2.0;
    char* strFreqDelay = getenv("RD_DEBUG_FREQ_DELAY");
    if( strFreqDelay)
    {
        freqDelay  = strtod( strFreqDelay, NULL);
    }
    
    static double previousFreq = 0.0;
    if(srcFreq !=previousFreq)
    {
            TRACE_COUT << "TIME.Wait( FloatS(" << freqDelay << "));" << endl;
            TIME.Wait(FloatS(IS_TESTER ? freqDelay : 1e-9));
    }
    previousFreq = srcFreq;
*/

} // DigitizerLoopbackSetup


//-------------------------------------------------------------------------------------------------

void DigitizerSetIncidentIFDSA( PinML srcPins, FloatS IFDSAAtten)
{
    PinM srcPin = srcPins[0];

    RF_BRICK brickNum = RF_BRICK_1;
    brickNum = RFDIAG.GetBrick(srcPin);
    RF_MODULE portModuleNum = RF_MODULE_1;
    portModuleNum = RFDIAG.GetPortModule(srcPin);

    PinML srcPinML = srcPin;
    utl_IPinML pins = UTL_GetInternalPinML(srcPinML);
    utl_IPinMLIter i_pin = pins.Begin();
    RF_PORT rfPortInstance = (RF_PORT)((*i_pin).GetBoardChannel());
    RF_MODULE muxModuleNum = RFDIAG.GetMuxModule(srcPin);

    RF_PORT rfportNum = RFDIAG.GetPortModuleOutPort(srcPin);
    UnsignedS portModulePortNum = (UnsignedS)rfportNum;

    RF_PORT_FILTER ifFilter = RF_PORT_FILTER_LP_200MHZ;
    double dsaAtten = IFDSAAtten; // 4.0;  //(double)(RF_DSA_31_50_dB) / 4.0;
 
// IF DSA    
    RFDIAG.SetPortRcvIF(brickNum, portModuleNum, RF_PORT_DIPLEXER_400MHZ, dsaAtten, ifFilter);
} // DigitizerSetIncidentIFDSA


//-------------------------------------------------------------------------------------------------

void plotXY(FloatS2D XYdata)
{
    BoolS Persist_Mode = true;
    IntS mySeries = 0;
    StringS1D XYheader(2, "");
    GNUPlotSV  my1stPlot("OutputLevel");
    my1stPlot.SetPersist(Persist_Mode);
    my1stPlot.SetXLabel("Freq MHz");
    my1stPlot.SetYLabel("dB");
    XYheader[0] = "";
    XYheader[1] = "Level";
    my1stPlot.PlotXY(XYdata, XYheader, "", "", false);
}

//-------------------------------------------------------------------------------------------------

StringS1D createHeaderFile(IntS col, IntS row, StringS colZero, StringS otherCol,  FloatS1D StartStopStepLevel)
{
    FloatS startLevel = StartStopStepLevel[0];
    FloatS stopLevel  = StartStopStepLevel[1];
    FloatS stepLevel  = StartStopStepLevel[2];
    FloatS genLevel   = startLevel;
    StringS1D ColHeader(col, "");  //Freq and Level col
    ColHeader[0] = colZero;
    IntS colCount     = 1;
    for( colCount = 1, genLevel = startLevel; colCount <= col; colCount = colCount + 1, genLevel = genLevel + stepLevel )
    { //create column header for each level
        ColHeader[colCount] = otherCol + genLevel.GetText() + "dBm"; //create column header for data file
    }
    return ColHeader;
}


//-------------------------------------------------------------------------------------------------

FloatS1D ConvertM1DtoS1D( FloatM1D arrayM1D)
{
    int arraySize = arrayM1D.GetSize();
    FloatS1D arrayS1D( arraySize, -99.9 );
    for( int i = 0; i < arraySize; i++ )
    {
        arrayS1D[i] = arrayM1D[SITE_1][i];
    }
    return arrayS1D;
}



FloatM2D getTdAryPrior_pwrAvgs()
{
    return tdAryPrior_pwrAvgs;
}

FloatM2D getTdAryLast_pwrAvgs()
{
    return tdAryLast_pwrAvgs;
}

} // namespace RFFunctions
