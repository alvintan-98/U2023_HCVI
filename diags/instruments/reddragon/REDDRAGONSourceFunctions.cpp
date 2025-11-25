#include "RFSourceFunctions.h"
#include "RFCommonFunctions.h"
#include "RFLoadboardFunctions.h"
#include "../../idrivers/support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "REDDRAGONSourceFunctions.h"
#include "RFMacrosFunctions.h"
#include "REDDRAGONBase.h"

#include "DiagCommonSupport.h"
#include "GNUplotSV.h"                        // for SV plotting
#include "REDDRAGONCalTestIDRegistry.h"       // DCV TestIDs
#include "REDDRAGONVerifyTestIDRegistry.h"    // DCV TestIDs
#include "reddragon_cal_object.h"

#include "REDDRAGONCommonFunctions.h"

using namespace std;
using namespace DCV;
using namespace REDDRAGON;
using namespace RFFunctions;

namespace REDDRAGONFunctions
{

// Delta PA Path Gain Plots
static int gplotDeltaPAWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gplotDeltaPALength = 257;     // 256
static double gplotDeltaPAEmptyVal = 0.1;
static FloatS2D gplotDeltaPAS2D(gplotDeltaPAWidth, gplotDeltaPALength, gplotDeltaPAEmptyVal);
static StringS1D gplotDeltaPASuffixS1D(gplotDeltaPAWidth, "");


// Delta DSA Path Gain Plots
static int gplotDeltaDSAWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gplotDeltaDSALength = 513;     // 128/DSA x4
static double gplotDeltaDSAEmptyVal = 0.1;
static FloatS2D gplotDeltaDSAS2D(gplotDeltaDSAWidth, gplotDeltaDSALength, gplotDeltaDSAEmptyVal);
static StringS1D gplotDeltaDSASuffixS1D(gplotDeltaDSAWidth, "");

// Path Gain Plots
static int gplotGainWidth = 35;         // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gplotGainLength = 11001;     // 11GHz = 11,000 MHz
static double gplotGainEmptyVal = 0.1;
static FloatS2D gplotGainS2D(gplotGainWidth, gplotGainLength, gplotGainEmptyVal);
static StringS1D gplotGainSuffixS1D(gplotGainWidth, "");

// Path Gain Plots
static int gplotGenGainWidth = MAX_GEN_LEVEL-MIN_GEN_LEVEL+3; //18--120+4=142  0=Xaxis, 1..NumGenLevels=139, 140=LoLimit, 141=HiLimits
static int gplotGenGainLength = 11001;     // 11GHz = 11,000 MHz
static double gplotGenGainEmptyVal = 0.1;
static FloatS2D gplotGenGainS2D(gplotGenGainWidth, gplotGenGainLength, gplotGenGainEmptyVal);
static StringS1D gplotGenGainSuffixS1D(gplotGenGainWidth, "");

// Delta Gen Level Path Gain Plots
static int gplotDeltaGenWidth = 11001 ; // FreqNum ( frequency number = frequencies index +1) max is determined from calobject for port that is tested (numPlotFreqsS)    
static int gplotDeltaGenLength = 142;   // 0=Xaxis(Gen Level Value), Level(-120..+18) Index 1..139, 140=LoLimit, 141=HiLimits
static double gplotDeltaGenEmptyVal = 0.001; // will be able to see missed cal values
static FloatS2D  gplotDeltaGenPath1S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static FloatS2D  gplotDeltaGenPath2S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static FloatS2D  gplotDeltaGenPath3S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static FloatS2D  gplotDeltaGenPath4S2D(gplotDeltaGenWidth, gplotDeltaGenLength, gplotDeltaGenEmptyVal);
static StringS1D gplotDeltaGenSuffixS1D(gplotDeltaGenWidth, "");
static ArrayOfFloatS2D ArrayOfDeltaGenS2D(4);


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
void SourceCalGain(
   UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
   UnsignedS           selectedPath,       // In CalMode: 0=all 1..4 = RF_SRC_PATH_1..4 , ignored in VrfMode
   FloatS              levelBelowNom,      // move all CalVrf Levels down by this amount
   BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS              lbDelay,            // Delay in seconds after loadboard connection
   BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
   BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
   BoolS               adjActive,          // True=Active False=Disabled
   UnsignedS           selectedToneMode,    // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetPortList
   FloatS              meterDelay,         // Before Measurement
   UnsignedS           selectedMeterType,  // 1 = PowerMeter, 2 = Digitizer, 3 = Detector
   UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
   UnsignedS           selectedFreq,       // 0=All from FFF
   FloatS              nomTolS,            // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
   BoolS               expandDlog,         // Expand the data log
   BoolS               enablePlot,         // True=Plot levels or selected level
   BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False) 
   )
{
    if(Trace) cout  << "\nSourceCalGain( " << selectedGenOpt << ", "  << selectedPath << ", "  << levelBelowNom << ", "  << useALB << ", "
           << lbDelay << ", "  << loop << ", "  << usePushBut << ", "  << adjActive << ", "  << selectedToneMode << ", "  << meterDelay << ", "  << selectedMeterType << ", "  << meterAvgN << ", "
           << ", "  << selectedFreq << ", "  << ", "  << nomTolS << ", "  << expandDlog << ", "  << enablePlot << ") ENTER " << endl;

    RFFunctionsMeterS   meterType;
    switch( selectedMeterType )
    {
    case 1:
        meterType = RF_LB_MTR;
        break;
    case 2:
        meterType = RF_DIG;
        break;
    case 3:
        meterType = RF_DET;
        break;
    default:
        meterType = RF_LB_MTR;
        break;
    }
    RFSetupModeS RFSetup;
    StringS commentString;
    int pinIndex;
    PinML srcPins;
    PinML adjPins;
    PinML srcPlusAdjPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    BoolS parallel_measure = true;

    // Setup and Open a CSV characterization file
    pcsvFile->Open( "/tmp/RD_Cal_PathGN_Characterization_Data.csv"); 
    pcsvFile->Clear();


    // Use DCV datalogger Base TestIDs

    // Turn off the 6-8 GHz source in the RAVENAutoLoadBoard
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    if(RFFunctions::InCalMode)
    {
        pDatalogger->useRegistry(REDDRAGONCalRegistry);
        if(!adjActive)
        {
            DLOG_TITLE("REDDRAGONCalScalarSource_Path_SinglePort");
        }
        else
        {
            DLOG_TITLE("REDDRAGONCalScalarSource_Path_MultiPort");
        }
    }
    else
    {
        pDatalogger->useRegistry(REDDRAGONVerifyRegistry);
        if(!adjActive)
        {
            DLOG_TITLE("REDDRAGONVrfScalarSource_MultiPort");
        }
        else
        {
            DLOG_TITLE("REDDRAGONVrfScalarSource_SinglePort");
        }
    }
    DLOG_MESSAGE(1, "Non-DDC");


    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";

    UnsignedS plotPathS = 0;
    UnsignedS plotToneModeS = 0;
    UnsignedS plotGenOptS = 0;

    //-----------------
    // GET PORT LIST
    //-----------------
 
    pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(REDDRAGONFunctions::MapFFFRemoveAboveMaxSourceFreq));
    UnsignedS numPinSets = pCalList->size();
    UnsignedS numBricks = RFDIAG.GetNumBricks();
    if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;
    FloatS1D srcgain(RF_PORT_NUM - 1, 0);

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
      
        int PortNum = getChanFromPinM(srcPins[0]);
        
        if (srcgain[PortNum - 1] != 0) 
        {
            TRACE_COUT << "WARNING: Skipping tested port. " << PortNum << endl;
            continue;
        }
        
        if (adjActive)
            srcPlusAdjPins = srcPins + adjPins;  //With Adj Port Active, we need to exercise adjPins in same manner as srcPins
        else
            srcPlusAdjPins = srcPins;

        PinM srcPin1 = srcPins[0];
        PinM srcPin2 = srcPins[0];
        if(numPins > 1) srcPin2 = srcPins[1];
        IntS Port1NumI = IntS(getChanFromPinM(srcPin1));
        IntS Port2NumI = IntS(getChanFromPinM(srcPin2));
        
        //TODO: fix for parallel calibration
        if(!REDDRAGONBase::isPortSelected(Port1NumI)){
            cout << "Source port " << Port1NumI << " not selected, skipping." << endl;
            continue;
        }
        if(!REDDRAGONBase::isPortSelected(Port2NumI)){
            cout << "Source port " << Port2NumI << " not selected, skipping." << endl;
            continue;
        }
        
        if(parallel_measure) numPins = srcPlusAdjPins.GetNumPins();

        //------------------------
        // Connect to Source Pins
        //------------------------
        BoolS  isCon = SourceConnect(
           srcPlusAdjPins,  //srcPins
           useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
           lbDelay,   // Delay in seconds after loadboard connection
           loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
           usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
           meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
           );

        //----------
        // LOOP Path
        //----------

        RFSrcPathS maxSrcPath = RF_SRC_PATH_4;
        for( RFSrcPathS srcPath = RF_SRC_PATH_1; srcPath <= maxSrcPath; srcPath = (RFSrcPathS)((int)(srcPath) + 1) ) //RF_SRC_PATH_UNKNOWN=All, RF_SRC_PATH_1..19
        {
            // Skip non-selected Paths
            UnsignedS srcPathS = (UnsignedS)((unsigned)srcPath);
            BoolS isSelectedPath = (srcPathS == selectedPath);
            if((selectedPath != 0) && !isSelectedPath)
            {
                continue;
            }

            //---------------
            // LOOP Tone Mode
            //---------------
            RFSetupModeS toneModesS[2];
            toneModesS[0] = RF_SOURCE_CW;
            toneModesS[1] = RF_SOURCE_2TONE;
            StringS toneModeStrings[2];
            toneModeStrings[0] = "1Tone";
            toneModeStrings[1] = "2Tone";
            for( UnsignedS toneModeIndex = 0; toneModeIndex < 2; ++toneModeIndex )
            {
                int toneModeNum = toneModeIndex + 1;
                RFSetupModeS toneModeS =  toneModesS[toneModeIndex];
                BoolS isSelectedToneMode = (selectedToneMode == (toneModeIndex + 1));
                if((selectedToneMode != 0) && !isSelectedToneMode)
                {
                    cout << "WARNING: Skipping non-selected ToneMode " << toneModeS << endl;
                    continue;
                }

                //----------------
                // LOOP GenOptions
                //----------------

                UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
                for( UnsignedS genOptS = 1; genOptS <= numGenOpt; ++genOptS )
                {
                    unsigned int genOptIndex = genOptS - 1;
                
                    //key Tone=2, GenOpt=1 is currently needed for the driver
                    //skip this if only 1 generator in the system
                    if( (numGenOpt == 1) && (toneModeS==RF_SOURCE_2TONE) && (genOptS==1) )
                    {
                        TRACE_COUT << "Skipping Invalid Cal Condition: (toneModeS==RF_SOURCE_2TONE) && (genOptS==1) " << endl;
                        continue;
                    }

                    BoolS isSelectedGenOpt = (selectedGenOpt == genOptS);
                    if((selectedGenOpt != 0) && !isSelectedGenOpt)
                    {
                        cout << "WARNING: Skipping non-selected genOptS " << genOptS << endl;
                        continue;
                    }

                    //------------------------
                    // Define the Source Setup
                    //------------------------
                    BoolS isDef = SourceDefineSetup(
                       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjActive, // True=Active False=Disabled
                       toneModeS,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetPortList
                       genOptS,    // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                       meterType  // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       );

                        //-----------------
                        // LOOP FREQUENCIES
                        //-----------------

                        

                        int numFreqs = calStruct.FrequencyList.GetSize();
                        
                        //FloatS2D calData(2, numFreqs, 0);

                        FloatS1D actualSrcPathGainS1D(numFreqs);
                        for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                        {
                            UnsignedS freqNum = freqIndex + 1;
                            FloatM freqM = calStruct.FrequencyList[freqIndex];
                            FloatS freqS = freqM[SITE_1];
                            FloatS srcFreq = freqS;
    
                            // Skip Frequencies non-selected frequencies
                            if((selectedFreq != 0) && (selectedFreq != freqNum))
                            {
                                cout << "WARNING: Skipping non-selected Freq Num " << freqNum + 1 << endl;
                                continue;
                            }

                            //----------------------
                            // SrcLevel and GenLevel
                            //----------------------

                            // Get the Level to Calibrate for Path and Frequency
                            FloatS nomPathLevelOutS = getSrcPathNomLevelOut( srcPath, freqS);
                            TRACE_VAR(nomPathLevelOutS)

                            // Adjust level based on levelBelowNom
                            FloatS srcLevelS = nomPathLevelOutS - levelBelowNom;
                            TRACE_VAR(levelBelowNom)
                            TRACE_VAR(srcLevelS)

                            // Adjust the Source Level in CalMode to keep the generator level below +15dBm
                            FloatS expGenLevel = srcLevelS; //vrf mode
                            FloatS expGainS;
                            if(InCalMode)
                            {
                                // Make sure Generator doesn't go over +15dBm to acheive the source level
                                
                                // determine expGainS, expGenLevel, srcLevelS
                                TRACE_COUT << "getCalSrcPathInOutLevels( in args " << srcPath << ", " << freqS << ", " << toneModeS << ", " << genOptS << ", " << levelBelowNom << ", return args expGainS, expGenLevel, srcLevelS);" <<endl;
                                getCalSrcPathInOutLevels( /*in args*/ srcPath, freqS, toneModeS,  genOptS, levelBelowNom, /*return args*/ expGainS, expGenLevel, srcLevelS);

                                //expGenLevel = srcLevelS - getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);
                                //if(expGenLevel > +14.9)
                                //{
                                //    // reduce the source level by the amount the generator would be over +15dBm
                                //    srcLevelS -= (expGenLevel - 14.9);
                                //    TRACE_COUT << "Expected Gen Level is " << expGenLevel << " so changed source output level to " << srcLevelS << " Expected Gain is " << getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS) << endl;
                                //}
                            }
                            else
                            {
                                srcLevelS = nomPathLevelOutS - levelBelowNom;
                            }
                            TRACE_VAR(expGainS)
                            TRACE_VAR(expGenLevel)
                            TRACE_VAR(srcLevelS)

                            IntS freqMHzNumS = static_cast<unsigned int>(static_cast<int>(freqS / 1.0e6));
                            if(freqMHzNumS<1)
                            {
                                freqMHzNumS=1;
                            }
                            unsigned int freqMHzIndex = static_cast<unsigned int>(static_cast<int>(freqS / 1.0e6)) - 1;

                            // Expected Path Gain
                            //FloatS nomSrcPathGainS = getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);
                            //FloatS expGainS = nomSrcPathGainS;
                            //TRACE_VAR(expGainS)
                            FloatS nomSrcPathGainS = expGainS;

                            // determine if nominal calfactors are to be used
                            RFNominalCalFactorS nomCalFac = RFFunctions::InCalMode ? RF_NOMINAL_CAL_FACTOR_ALL : RF_NOMINAL_CAL_FACTOR_NONE;

                            //-------------------------
                            // Measure Source Path Gain
                            //-------------------------

                            // In CW mode tone is 1 always.
                            RFToneS rfTone = RF_TONE_1;
                            // In 2Tone Mode Generator 2 is tone 2
                            if(toneModeS == RF_SOURCE_2TONE  && genOptS == 2) 
                                rfTone = RF_TONE_2;
                            TRACE_VAR(toneModeS)
                            TRACE_VAR(genOptS)
                            TRACE_VAR(rfTone)

                            //Add averaging based on expected sig level to power sensor
                            UnsignedS meterAvgs = meterAvgN;

                            /*
                              if  ( meterAvgs < 64 )		
	                            {		
	                                if ( srcLevelS > 10.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(2) ? meterAvgN : UnsignedS(2) );		
	                                else if ( srcLevelS > 3.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(2) ? meterAvgN : UnsignedS(2) );		
	                                else if ( srcLevelS > -3.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(4) ? meterAvgN : UnsignedS(4) );		
	                                else if ( srcLevelS > -10.0 )		
	                                    meterAvgs = ( meterAvgN > UnsignedS(8) ? meterAvgN : UnsignedS(8) );		
	                                else		
	                                    meterAvgs = ( meterAvgN > UnsignedS(16) ? meterAvgN : UnsignedS(16) );		
	                            } 
                            */

                            FloatS1D srcGainS1D;
                            {
                                srcGainS1D = SourceMeasureGain(
                                   srcPlusAdjPins,     // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                   rfTone,      // RF_TONE_1 or RF_TONE_2
                                   srcPath,     // RF_SRC_PATH_1..19
                                   srcLevelS,   // dBm: Source Output Level
                                   srcFreq,     // Hertz
                                   -1,           //MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
                                   false,       //MGnEn,          // Mux Gain: True=Thru, False=Gain
                                   -1,           //MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
                                   -1,           //PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
                                   false,       //PGnEn,          // Mux Gain: True=Thru, False=Gain
                                   -1,           //PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
                                   -1,           //PDsaOutCode,    // Port DSA Output Code:  0..N
                                   meterDelay,  // Before Measurement
                                   meterType,   // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                   meterAvgs,   // Number of Digitizer or Detector readings averaged
                                   nomCalFac,   // RF_NOMINAL_CAL_FACTOR_NONE ...
                                   expGainS,     // Nominal or measured Gain Frequency at another level
                                   genOptS
                                   );
                                    //set generators to minimum level for next setup
                                    RFDIAG.SetSource(srcPlusAdjPins, srcPath, -119.0, srcFreq, -119.0, srcFreq);
                            }
                            if(IS_SIM)
                            {
                                srcGainS1D.Resize(numPins, getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS));
                                /*for( int pinIndex; pinIndex < numPins; pinIndex++ )
                                {
                                    srcGainS1D[pinIndex] = srcLevelS;
                                }*/
                            }

                            // Remember the PathGain of one Pin at this frequency - save for use at next higher levels by all pins
                            actualSrcPathGainS1D[freqIndex] = srcGainS1D[0]; // TODO - do level 1 twice to get actual gain
                            if((numPins > 1) && (parallel_measure))
                            {
                                int paired_port = getChanFromPinM(srcPlusAdjPins[1]);
                                srcgain[PortNum - 1] = srcGainS1D[0];
                                srcgain[paired_port - 1] = srcGainS1D[1];
                            }

                            //-----------------
                            // GET LIMITS
                            //-----------------

                            FloatS dlogTargetS = 0.0;
                            if(RFFunctions::InCalMode) // Cal
                            {
                                dlogTargetS = getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);
                            }
                            else // Vrf
                            {
                                dlogTargetS = 0.0;
                            }

                            FloatS dlogLoLimS  = dlogTargetS - nomTolS;
                            FloatS dlogHiLimS  = dlogTargetS + nomTolS;
                            FloatS dlogExS = 0.0;

                            // widen lower limit below 600MHz
                            if( freqS < 600e6)
                            {
                                dlogLoLimS  = dlogTargetS - 2.5*nomTolS;
                            }

                            //-----------------
                            // DATALOG
                            //-----------------

                            // comment string
                            if(RFFunctions::InCalMode) // Cal
                            {
                                commentString = "Calfactor: ScalarSrcGain RF Path";
                            }
                            else // Vrf
                            {
                                commentString = "Vrf Accuracy: ScalarSrc RF Path";
                            }
                            commentString += srcPath.GetText()
                               + (adjActive ? StringS(" MultiPortMode ") : StringS(" SinglePortMode "))
                               //+ " LvlOut[" + IntS(levelIndex + 1).GetText() + "]=" + srcLevelS.GetText() + StringS("dBm ")
                               + " LvlOut=" + srcLevelS.GetText() + StringS("dBm ")
                               + toneModeStrings[toneModeIndex].GetText()
                               + " GenOpt" + genOptS.GetText()
                               + " F" + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz");

                            // Test ID
                            testID = freqMHzIndex + genOptIndex*1e4 + toneModeNum*1e5 + srcPathS*1e6; 

                            // datalog and save calfactors
                            for( pinIndex = 0; pinIndex < numPins; pinIndex++ )
                            {
                                // pin values
                                PinM dlogPort = srcPlusAdjPins[pinIndex];
                                int dlogPortNum = getChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
                                double dlogValue = srcGainS1D[pinIndex];
                                if(IS_SIM)
                                {
                                    dlogValue = dlogTargetS;
                                }
                                // datalog
                                // spr194092 - limits wide open for freq > 8.5GHz
                                if (srcFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
                                {
                                        dlogTargetS = TR_NO_FLOAT;
                                        dlogLoLimS = TR_NO_FLOAT;
                                        dlogHiLimS = TR_NO_FLOAT;
                                }                                
                                bool thisPass = false;
                                DLOG_VAL(testID,
                                         srcPlusAdjPins[pinIndex],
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
                                int path = srcPath;
                                int genOpt = genOptS;
                                int adj = adjActive ? 1 : 0;
                                int levelNum = 1;
                                
                                if(RFFunctions::InCalMode)
                                {
                                    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN;
                                    pCalObject->Set(factorTypeS, dlogPortNum, path, toneModeNum, genOpt, levelNum, adj, 0, 0, freqS, &dlogValue);
                                }

                                // show additional info in Factory Mode
                                if(expandDlog == true || thisPass == false)
                                {
                                    StringS dlogMessage =
                                       StringS("                                      Src Out Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                       + StringS("                                      Nom Path Gain      = ") + nomSrcPathGainS.GetText() + StringS(" dB\n")
                                       + StringS("                                      Exp Path Gain      = ") + expGainS.GetText() + StringS(" dB\n")
                                       + StringS("                                      Meas Path Gain     = ") + FloatS(srcGainS1D[pinIndex]).GetText() + StringS(" dBm");
                                    DLOG_MESSAGE(0, dlogMessage);
                                }

                                // collect the plot data 
                                if(    ( (selectedPath==0 && path==1) || isSelectedPath ) 
                                    && ( (selectedToneMode==0 && toneModeNum==1) || isSelectedToneMode ) 
                                    && ( (selectedGenOpt==0 && genOptS==1) || isSelectedGenOpt)
                                  ) 
                                {
                                    plotPathS = path;
                                    plotToneModeS = UnsignedS(toneModeS);
                                    plotGenOptS = genOptS;

                                    int plotMHzNum = freqMHzNumS; if(plotMHzNum < 0) plotMHzNum = 0;

                                    // The array has 10000 possible plotMHzNum's so there will be a place for each possible frequency
                                    gplotGainS2D[0][plotMHzNum] = double(freqS);      // x-axis frequency
                                    gplotGainS2D[dlogPortNum][plotMHzNum] = dlogValue;           // y-axis Path Gain factor
                                    gplotGainS2D[gplotGainWidth - 2][plotMHzNum] = double(dlogLoLimS);  // y-axis Lo Limit
                                    gplotGainS2D[gplotGainWidth - 1][plotMHzNum] = double(dlogHiLimS);  // y-axis hi limit
                                }
                                
                                //----------------------
                                // Characterization Data
                                //----------------------
                                
                                // Set the Characterization Data
                                // Note: There are calls to pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                                pcsvFile->SetNextHeadingData( "dlogPortNum ", dlogPortNum); 
                                pcsvFile->SetNextHeadingData( "path ", path); 
                                pcsvFile->SetNextHeadingData( "toneModeNum ", toneModeNum); 
                                pcsvFile->SetNextHeadingData( "genOpt ", genOpt); 
                                pcsvFile->SetNextHeadingData( "levelNum ", levelNum); 
                                pcsvFile->SetNextHeadingData( "freqNum ", freqNum);                                                                 
                                pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                                pcsvFile->SetNextHeadingData( "nomPathLevelOutS ", nomPathLevelOutS); 
                                pcsvFile->SetNextHeadingData( "levelBelowNom ", levelBelowNom); 
                                pcsvFile->SetNextHeadingData( "expGenLevel ", expGenLevel );                                                                   
                                pcsvFile->SetNextHeadingData( "srcLevelS ", srcLevelS);                                                                                            
                                pcsvFile->SetNextHeadingData( "adj ", adj); 
                                pcsvFile->SetNextHeadingData( "Calfactor", dlogValue);   
                                pcsvFile->SetNextHeadingData( "dlogTargetS", dlogTargetS);                                 
                                pcsvFile->SetNextHeadingData( "dlogLoLimS", dlogLoLimS);                                 
                                pcsvFile->SetNextHeadingData( "dlogHiLimS", dlogHiLimS); 
                                pcsvFile->SetNextHeadingData( "testID", testID); 
    
                                // Write One row of Characterization Data to CSV file, Headings get written once
                                pcsvFile->WriteHeadings();
                                pcsvFile->WriteRowData();
    

                            } // for( pinIndex

                        } // end for (freqIndex
                            
                        pcsvFile->ofs << endl;
                        DLOG_MESSAGE(0, "\n");

                } // GenOpt

            } // toneModeIndex 

        } // srcPath
        RF.Terminate(srcPlusAdjPins);

    } // end for (calListIter


    //-----------------
    // PLOT
    //-----------------

        if(RFFunctions::InCalMode)
        {
            PlotFileName = "RFCalScaSrc_P"
               + plotPathS.GetText()
               + (adjActive ? StringS("_MultiPortMode") : StringS("_SinglePortMode"))
               + "_T" + plotToneModeS.GetText()
               + "_G" + plotGenOptS.GetText();

            PlotTitle = "RF Cal Sca Src Path"
               + plotPathS.GetText()
               + (adjActive ? StringS(" MultiPortMode") : StringS(" SinglePortMode"))
               + " " + plotToneModeS.GetText() + "Tone "
               + " GenOpt" + plotGenOptS.GetText();
            YLabel = "RFGain Cal Factors (dB)";
        }
        else
        {
            PlotFileName = "RFVrfScaSrc_P"
               + plotPathS.GetText()
               + (adjActive ? StringS("_MultiPortMode") : StringS("_SinglePortMode"))
               + "_T" + plotToneModeS.GetText()
               + "_G" + plotGenOptS.GetText();

            PlotTitle = "RF Vrf Sca Src Path"
               + plotPathS.GetText()
               + (adjActive ? StringS(" MultiPortMode") : StringS(" SinglePortMode"))
               + " " + plotToneModeS.GetText() + "Tone "
               + " GenOpt" + plotGenOptS.GetText();
            YLabel = "Gain Errors (dB)";
        }
        
        StringS TesterNameS = getenv("LTX_TESTER");
        plotFloatS2DArray(gplotGainS2D, gplotGainWidth, gplotGainLength, gplotGainEmptyVal,
                          PlotFileName,                             // plotFileName,
                          PlotTitle,                                // plotTitle,
                          StringS("Frequency(Hz)"),                 // XLabel,
                          YLabel,                                   // YLabel,
                          TesterNameS,                              // Series Description
                          StringS("RF_"),                           // SeriesPrefix,
                          true, 0, gplotGainSuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

        // Clear the plot array for the next path
        for( int iw = 0; iw < gplotGainWidth; iw++ )
        {
            for( int il = 0; il < gplotGainLength; il++ )
            {
                gplotGainS2D[iw][il] = gplotGainEmptyVal;
            }
        }


    //-------------
    // Save Calfile
    //-------------
    TRACE_COUT << "pCalObject->Save();" << endl;
    pCalObject->Save(false);
    
    // Close the CSV Characterization file
    pcsvFile->Close();        

    TRACE_COUT << "SourceCalGain(...) END " << endl;
    
    return;
} // SourceCalGain


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize
// 2) LoadboardOpen
// Calibrates Delta DSA from code 0
// NOTE: Calfactor keys must be the same as specified in the reddragon CalObject
void SourceCalDeltaGainDSAs(
   BoolS               enabMDsaIn,         // enable RF_MUXMOD_DSA_IN cal
   BoolS               enabMDsaOut,        // enable RF_MUXMOD_DSA_OUT cal
   BoolS               enabPDsaIn,         // enable RF_PORTMOD_DSA_IN cal
   BoolS               enabPDsaOut,        // enable RF_PORTMOD_DSA_OUT cal
   UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
   UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
   UnsignedS           selectedToneMode,   // 1=CW 1Tone or 2=2TONE
   FloatS              levelBelowNom,      // test level below cal level
   BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS              lbDelay,            // Delay in seconds after loadboard connection
   BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
   BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
   BoolS               adjActive,          // True=Active False=Disabled
   FloatS              meterDelay,         // Before Measurement
   RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
   UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
   UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
   FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
   BoolS               enablePlot,         // True=Plot
   BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False) 
   )
{
    TRACE_COUT << "\nSourceCalDeltaGainDSAs( enabMDsaIn=" << enabMDsaIn << ", enabMDsaOut=" << enabMDsaOut << ", enabPDsaIn=" << enabPDsaIn << ", enabPDsaOut=" << enabPDsaOut << ", selectedGenOpt=" << selectedGenOpt  
       << ", selectedToneMode="<< selectedToneMode << ", levelBelowNom=" << levelBelowNom << ", useALB=" << useALB << ", lbDelay=" << lbDelay << ", loop" << loop << ", usePushBut" << usePushBut 
       << ", adjActive="<< adjActive << ", meterDelay=" << meterDelay << ", meterType=" << meterType << ", meterAvgN=" << meterAvgN << ", selectedFreq=" << selectedFreq << ", nomTol=" << nomTol 
       << ", enablePlot=" << enablePlot << ", DoDDC=" << DoDDC << ") ENTER" << endl;

    RFFunctionsMeterS origMeterType = meterType;
    RFFunctionsMeterS lastMeterType = meterType;

    BoolS  inCalMode = true; // There is no Verify Mode.... True=CalMode False=VerifyMode
    RFSetupModeS toneMode = RF_SOURCE_CW; // RF_SOURCE_2TONE needed for DefineSetup and GetPortList
    RFSetupModeS RFSetup;
    StringS commentString;
    PinML srcPins;
    PinML adjPins;
    PinML pairPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    double SaveStartTime = 0.0, SaveStopTime = 0.0, SaveDeltaTime = 0.0;
    RFSrcPathS srcPath = RF_SRC_PATH_1;  // RF_SRC_PATH_1..19 

    // Setup and Open a CSV characterization file
    pcsvFile->Open( "/tmp/RD_Cal_dDSA_Characterization_Data.csv"); 
    pcsvFile->Clear();

    // Use DCV datalogger Base TestIDs
    pDatalogger->useRegistry(REDDRAGONCalRegistry);

    // Turn off the 6-8 GHz source in the REDDRAGON AutoLoadBoard
    // TODO: call when driver is fixed         RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    DLOG_TITLE("REDDRAGONCalScalarSource_dDSA");
    /*    
    if( DoDDC)
    {
        DLOG_MESSAGE(1, "DDC");
    }
    else
    {
        DLOG_MESSAGE(1, "Non-DDC");
    }
    */
    
    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";


    // Clear Plots data
    for( int iw = 0; iw < gplotDeltaDSAWidth; iw++ )
    {
        for( int il = 0; il < gplotDeltaDSALength; il++ )
        {
            gplotDeltaDSAS2D[iw][il] = gplotDeltaDSAEmptyVal;
        }
    }

    //----------
    // LOOP DSAs
    //----------

    double srcGainCode0 = 0.0;
    for( int dsa = RF_MUXMOD_DSA_IN; dsa <= RF_PORTMOD_DSA_OUT; dsa++ ) // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN or RF_PORTMOD_DSA_OUT
    {
        TRACE_VAR( dsa)
        int dsaNum = dsa+1;

        //-----------------------
        // Skip Non-Selected DSAs
        //-----------------------

        if(dsa==RF_MUXMOD_DSA_OUT)
        {
            continue;
        }
        if( (dsa==RF_MUXMOD_DSA_IN && !enabMDsaIn)  || (dsa==RF_PORTMOD_DSA_IN && !enabPDsaIn)  || (dsa==RF_PORTMOD_DSA_OUT && !enabPDsaOut) )
        {
            cout << "WARNING: Skipping non-selected DSA" << dsa << " Cal" << endl;
                continue;
        }

        // Busy Indicator when in Fails Only mode
        cout << "DSA:" << dsaNum;
        DLOG_MESSAGE(0,"")

        //-----------------
        // GET PORT LIST
        //-----------------

        fffMap (*pFFFMap)(fffMap myFFFMap) = NULL; //&(REDDRAGONFunctions::MapFFFToOnePortPerModule);
        if( dsa==RF_MUXMOD_DSA_IN)
        {
            pFFFMap = &(REDDRAGONFunctions::MapFFFToOnePortPerBrick);
        }
        else if(dsa==RF_PORTMOD_DSA_IN)
        {
            pFFFMap = &(REDDRAGONFunctions::MapFFFToOnePortPerModule);
        }
        else
        {
            pFFFMap = &(REDDRAGONFunctions::MapFFFRemoveAboveMaxSourceFreq);
        }

        pCalList = pCalObject->GetPortList( RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, pFFFMap); //&(REDDRAGONFunctions::MapFFFToOnePortPerModule) );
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
        pairPins = calStruct.PairedPort;

        TRACE_VAR(srcPins)
        TRACE_VAR(numPins)
        TRACE_VAR(adjPins)
        TRACE_VAR(pairPins)

        //---------------------------
        // Serial Test - one pin only
        //---------------------------

        PinM srcPin = srcPins[0];
        if(pairPins.GetNumPins() == 0)
        {
            std::cout<< "WARNING: Unable to retrieve pair pins for measurement "<<std::endl;
            continue;
        }
            
        PinM msrPin = pairPins[0];
        int msrPortNum = getChanFromPinM(msrPin);
        
        // protect against port number out of range
        int portNum = getChanFromPinM(srcPin); if(portNum < 1 || portNum > 32) portNum = 1;

        if(!REDDRAGONBase::isPortSelected(portNum)) continue;

        // Busy Indicator when in Fails Only mode
        cout << " PIN:" << portNum;
        DLOG_MESSAGE(0,"")

        //---------------
        // LOOP Tone Mode
        //---------------
        RFSetupModeS toneModesS[2];
        toneModesS[0] = RF_SOURCE_CW;
        toneModesS[1] = RF_SOURCE_2TONE;
        StringS toneModeStrings[2];
        toneModeStrings[0] = "1Tone";
        toneModeStrings[1] = "2Tone";
        for( UnsignedS toneModeIndex = 0; toneModeIndex < 2; ++toneModeIndex )
        {
            int toneModeNum = toneModeIndex + 1;
            RFSetupModeS toneMode =  toneModesS[toneModeIndex];
            BoolS isSelectedToneMode = (selectedToneMode == (toneModeIndex + 1));
            if((selectedToneMode != 0) && !isSelectedToneMode)
            {
                cout << "WARNING: Skipping non-selected ToneMode " << toneMode << endl;
                continue;
            }

            RFToneS rfTone = (toneModeIndex==0) ? RF_TONE_1 : RF_TONE_2;
            TRACE_VAR(rfTone)

            //----------------
            // LOOP GenOptions
            //----------------

            UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
            for( UnsignedS genOpt = 1; genOpt <= numGenOpt; ++genOpt )
            {
                unsigned int genOptIndex = genOpt - 1;
                BoolS isSelectedGenOpt = (selectedGenOpt == genOpt);
                if((selectedGenOpt != 0) && !isSelectedGenOpt)
                {
                    cout << "WARNING: Skipping non-selected genOpt " << genOpt << endl;
                    continue;
                }
                TRACE_VAR(genOpt)

                //----------------------------
                // Skip Unnecessary Conditions
                //----------------------------
                TRACE_VAR( dsa)
                if( (dsa == RF_MUXMOD_DSA_IN) && (toneMode == RF_SOURCE_2TONE && genOpt == 1) ) 
                    continue;
                if( (dsa == RF_PORTMOD_DSA_IN) && (toneMode == RF_SOURCE_2TONE)  ) 
                    continue;
                if( (dsa == RF_PORTMOD_DSA_OUT) && (genOpt != 1)) // could be done in one line: if( (dsa == RF_PORTMOD_DSA_OUT) && ( (genOpt != 1) || (toneMode != RF_SOURCE_1TONE) ) )
                    continue;
                if( (dsa == RF_PORTMOD_DSA_OUT) && (toneMode == RF_SOURCE_2TONE)) 
                    continue;
                TRACE_VAR( dsa)


                //----------------
                // Loop Frequency
                //----------------

                // Busy Indicator when in Fails Only mode
                cout << " TONE/GEN:" << toneModeNum << "/" << genOpt;
                DLOG_MESSAGE(0,"")

                bool albPathConnected = false;
                int numFreqs = calStruct.FrequencyList.GetSize();
                for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                {
                    int freqNum = freqIndex + 1;
                    TRACE_VAR( freqNum)
                    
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
                                        
                    IntS freqMHzNumS = static_cast<unsigned int>(static_cast<int>(freq / 1.0e6));
                    if(freqMHzNumS<1)
                    {
                        freqMHzNumS=1;
                    }
                    unsigned int freqMHzIndex = static_cast<unsigned int>(static_cast<int>(freq / 1.0e6)) - 1;

                    //RFDIAG.SetDebug(RF_DEBUG_INFO);

                    // default DSA codes
                    IntS      MDsaInCode = -1;
                    IntS      MDsaOutCode = -1;
                    IntS      PDsaInCode = -1;
                    IntS      PDsaOutCode = -1;

                    if(enabMDsaIn) MDsaInCode = 0;
                    if(enabMDsaOut) MDsaOutCode = 0;
                    if(enabPDsaIn) PDsaInCode = 0;
                    if(enabPDsaOut) PDsaOutCode = 0;

//                    if (lastMeterType!=meterType)
//                        albPathConnected = false;  //Forces new connection if changing meter type due to frequency
                    
                    TRACE_VAR(meterType)
                            
                    //------------------------
                    // Connect to Source Pins
                    //------------------------
                    if (!albPathConnected)
                    {
                        lastMeterType = meterType;
                        BoolS  isCon(false);
                        if(meterType!=RF_DIG_PORT_PAIR)
                        {
                            TRACE_COUT << "SourceConnect(..Incident ...)" << endl;
                            isCon = SourceConnect(
                                srcPins,
                                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                                lbDelay,   // Delay in seconds after loadboard connection
                                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                            );
                        }
                        else
                        {
                            TRACE_COUT << "SourceConnectWPortPair(..LoopBack ...)" << endl;
                            isCon = SourceConnectWPortPair(
                                srcPins,
                                pairPins,
                                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                                lbDelay,   // Delay in seconds after loadboard connection
                                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                            );
                        }
                        albPathConnected = isCon;
                        
                        //------------------------
                        // Define the Source Setup
                        //------------------------
                        BoolS isDef(false);
                        if(meterType!=RF_DIG_PORT_PAIR)
                        {
                             TRACE_COUT << "SourceDefineSetup()" << endl;
                             isDef = SourceDefineSetup(
                               srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                               adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                               adjActive, // True=Active False=Disabled
                               toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                               genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                               meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               );
                        }
                        else
                        {
                            TRACE_COUT << "SourceDefineSetupWPortPair()" << endl;
                             isDef = SourceDefineSetupWPortPair(
                               srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                               adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                               adjActive, // True=Active False=Disabled
                               pairPins,
                               toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                               genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                               meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               );
                        }
                    }//albPathConnected

                    //-----------------------
                    // Determine Source Level
                    //-----------------------
                    // Get the source path to use based on the dsa being calibrated
                    srcPath = getDSASrcPath( dsa);
                    TRACE_VAR( srcPath)

                    // Get the Level to Calibrate for Path and Frequency
                    FloatS nomPathLevelOutS = getSrcPathNomLevelOut( srcPath, freqS);
                    FloatS srcLevelS = nomPathLevelOutS - levelBelowNom  ;
                        
                    TRACE_VAR( nomPathLevelOutS)
                    TRACE_VAR( srcLevelS)

                    // Calculate the Generator level to acheive the source level
                    FloatS expGain = getSrcPathNomGain(srcPath, freqS, toneMode, genOpt);
                    // MK use 10GHz nominal path gain for all freqs above 10GHz since 11GHz entry in getSrcPathNomGain table is wrong
                    if (freqS > 10e9)
                        expGain = getSrcPathNomGain(srcPath, 10e9, toneMode, genOpt);
                    FloatS expGenLevel = srcLevelS - expGain;
                    TRACE_VAR( expGain)
                    TRACE_VAR( expGenLevel)

                    // Make sure Generator doesn't go over +15dBm to acheive the source level
                    if(expGenLevel > +14.9)
                    {
                        // reduce the source level by the amount the generator would be over +15dBm
                        srcLevelS -= (expGenLevel - 14.9);
                        TRACE_COUT << "Expected Gen Level is " << expGenLevel << " so changed source output level to " << srcLevelS << " Expected Gain is " << getSrcPathNomGain(srcPath, freqS, toneMode, genOpt) << endl;
                    }
                    TRACE_VAR( srcLevelS)
             
                    // clear calfactors
                    double dsaCalFactors[128];
                    for( int i = 0; i < 128; i++ )
                    {
                        dsaCalFactors[i] = 0.0;
                    }
                    double zeroCalFactor = 0.0;

                    //-------------------------
                    // Determine Calfactor Keys 
                    //-------------------------
                    int input = 0; // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN or RF_PORTMOD_DSA_OUT
                    int portorModule = 0;
                    switch( dsa )
                    {
                    case RF_MUXMOD_DSA_IN:
                        if(toneMode == RF_SOURCE_2TONE && genOpt == 2)
                        {
                            input = 2;
                            if(portNum == 1) 
                                portorModule = 1;
                            else if(portNum == 2) 
                                portorModule = 3;
                            else portorModule = 0;
                        }
                        else
                        {
                            input = 1;
                            if(portNum == 1) 
                                portorModule = genOpt;
                            else if(portNum == 2) 
                                portorModule = 2 + genOpt;
                            else portorModule = 0;
                        }
                        break;
                    case RF_MUXMOD_DSA_OUT:
                        break;
                    case RF_PORTMOD_DSA_IN:
                        if(toneMode == RF_SOURCE_CW && genOpt == 2)
                        {
                            input = 2;
                            portorModule = portNum;
                        }
                        else
                        {
                            input = 1;
                            portorModule = portNum;
                        }
                        break;
                    case RF_PORTMOD_DSA_OUT:
                        portorModule = portNum;
                        break;
                    default:
                        break;
                    }
                    TRACE_VAR( input)
                    TRACE_VAR( portorModule)

                    //-----------
                    // LOOP CODES
                    //-----------

                    FloatS albLossS = 10.0;
                    int prev_code = -1;
                    
                    //Wait Time Fun
                    double code0Delay  = 0.1;
                    double codeNDelay  = meterDelay; //meterDelay = 0.003
                    /*
                    char* strDsaCode0Delay = getenv("RD_DEBUG_DSA_CODE_0_DELAY");
                    if( strDsaCode0Delay)
                    {
                        code0Delay  = strtod( strDsaCode0Delay, NULL);
                    }
                    */

                        for( int code = 0; code < 128; code++ )
                        {
                            TRACE_COUT << "code=" << code << endl;
                                                        
                            // Set code for the DSA
                            if(dsa == RF_MUXMOD_DSA_IN)
                            {
                                // skip all but codes 0,1, 126 and 127
                                if( code != 0 && code != 1 && code != 126 && code != 127)
                                {
                                    TRACE_COUT << "Skipping Mux In DSA code " << code << endl;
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

                            //-----------------------
                            // Get AutoLoadboard Loss
                            //-----------------------
                            if (code==0) //only do this once per freq/port
                            {
                                IF_TESTER
                                {
                                    FloatM1D rfCfAlbAry(8,0.0);
                                    RF.ReadAutoCalLoadBoardFactors(srcPins[0], pairPins[0], RF_AUTOCAL_THRU_10DB, genFreqS, rfCfAlbAry, UTL_VOID);

                                    FloatM rfCfAlb = -20.0 * MATH.Log(MATH.Sqrt(rfCfAlbAry[2]*rfCfAlbAry[2] + rfCfAlbAry[3]*rfCfAlbAry[3])); //C2P
                                    albLossS = rfCfAlb[SITE_1];
                                }
                                TRACE_VAR(albLossS)
                            }

                            //-------------------------
                            // Measure Source Path Output with DSA=0
                            //-------------------------
                            FloatS1D srcGainS1D(1, 0.0);

                            //-----------------------------------------------
                            // Measure Active bits only to decrease test time
                            //-----------------------------------------------
                            bool activeBit = (code % (int)MATH.Pow(2, lsbBit)) == 0;
                            TRACE_COUT << "activeBit=" << activeBit << ", code=" << code << ", lsbBit=" << lsbBit << "MATH.Pow(2,lsbBit)=" << MATH.Pow(2, lsbBit) << "dsa % (int)MATH.Pow(2,lsbBit)=" << dsa % (int)MATH.Pow(2, lsbBit) << endl;
                            if(activeBit)
                            { // Measure active bits
                            
                                FloatS IFDSAAtten = 0.0;  // for Incident path use
                                FloatS VecDSAAtten = 0.0; // for Incident path use
                                FloatS DUTDSAAtten = 0.0; // for Loopback Scalar path use
                                FloatS PathGnS(0.0);
                                     
                                FloatS msrLevel = 15.0;
    
                                //use FCParams to determine which filter combo to pick
                                const FCParams* fcParams;
                                const FCDigSettings * digSettingsArray;

                                if (REDDRAGONFunctions::GetDigSlots("WDSPDIG").any() || REDDRAGONFunctions::GetDigSlots("WDSP").any()) 
                                {
                                    fcParams = ParamsToDetermineFC_WDSP;
                                    digSettingsArray = REDDRAGONBase::GetAllDigParams().SourceCalDeltaGain;
                                }
                                else
                                {
                                    fcParams = ParamsToDetermineFC_DigHB;
                                    digSettingsArray = REDDRAGONBase::GetAllDigParams().SourceCalDeltaGain;
                                }
                                
                                int FilterCombo = REDDRAGON::REDDRAGON_SUPPORT::GetFilterComboFromParams(genFreqS, fcParams, true);
                                IFFilterCombo selectedCombo = filterCombos[FilterCombo - 1];
                                
                                //get dig settings for the chosen FilterCombo
                                const FCDigSettings * digSettings;
                                {
                                for (int i = 0; i < REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS; i++)
                                    if (digSettingsArray[i].FilterComboNumber == FilterCombo)
                                    {
                                        digSettings = &digSettingsArray[i];
                                        break;
                                    }
                                }
                                
                                RF_FILTER_TYPE filterType;
                                double filterFrequencyIF; 
                                double diplexerFreq;
                                
                                //populate IF params based on filter combo used
                                REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(FilterCombo, filterFrequencyIF, filterType, diplexerFreq);
                                
                                
                                FloatS ifFltF = 200e6;
                                if (meterType==RF_DIG_PORT_PAIR)
                                {
                                    ifFltF = filterFrequencyIF;
                                }
                                UnsignedS digNs = digSettings->Samples; // TODO FCSettingsDigHb[FC1, FC8] = 38400
                                FloatS digFltF = selectedCombo.dspFilterFrequency; // TODO FCSettingsDigHb[FC8] = BP_300MHZ
                                UnsignedS deciNs = digSettings->DeciSamples; // TODO FCSettingsDigHb[FC1, FC8] = 150
                                UnsignedS pwrAvg = 8;

                                if (meterType==RF_DIG || meterType == RF_DIG_PORT_PAIR)
                                {
                                         
                                     if (meterType!=RF_DIG_PORT_PAIR)
                                      {
                                         // Incident Path use of VecDSA

                                         PathGnS = getMsrIncidentPathNomGain(  RF_RCV_PATH_7, genFreqS); // Incident Receive Path  Gain[RF_RCV_PATH_7:Incident Baypass] that will be set in DigitizerIncidentSetup
                                         TRACE_VAR( PathGnS)
                                         TRACE_VAR( srcLevelS)

                                         VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15) ) );
                                         if( VecDSAAtten > 31.75 )
                                         {
                                            VecDSAAtten = 31.75;
                                            TRACE_COUT << "VecDSAAtten limited < 31.75 for code" << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         if( VecDSAAtten < 0 )
                                         {
                                            VecDSAAtten = 0;
                                            TRACE_COUT << "VecDSAAtten limited to > 0 for code" << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         TRACE_VAR( VecDSAAtten)

                                        TRACE_COUT << "DigitizerIncidentSetup( " << srcPins << ", " << msrLevel << ", " << genFreqS << ", " <<  VecDSAAtten << ", " << IFDSAAtten << ", " << code << ", " 
                                            << digSettings->LOOffset << ", " << filterType << ", " << ifFltF << ", " << diplexerFreq << ", " << digSettings->ConverterRate << ", " << digNs << ", " << digFltF << ", " << DoDDC << ", " << digSettings->DecimationRatio << ", " << deciNs << ", " << pwrAvg << ");" << endl;     

                                        //RFFunctions::DigitizerIncidentSetup(  srcPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, code );
                                        RFFunctions::DigitizerIncidentSetup(srcPins, msrLevel, genFreqS, VecDSAAtten, IFDSAAtten, code,
                                            digSettings->LOOffset, filterType, ifFltF, diplexerFreq, digSettings->ConverterRate, digNs, digFltF, DoDDC, digSettings->DecimationRatio, deciNs, pwrAvg);
                                     }
                                     else
                                     {
                                         // Loopback Scalar Path use of DUTDSA

                                         PathGnS = getMsrPathNomGain(RF_RCV_PATH_4, genFreqS);
                                         TRACE_VAR( PathGnS)
                                         TRACE_VAR( srcLevelS)

                                         //FloatS albLossS = 10.0;
                                         FloatS digSweetSpotS = 4.0; //-15.0;
//                                         if (genFreqS<600e6)
//                                            digSweetSpotS = -20.0; //There is some kind of compression happening in IF chain
                                         if(FilterCombo == 17)
                                         {
                                             digSweetSpotS -= 16.0; // Underrange 10dB with filter combo 17 to avoid compression
                                         }
                                         else if(FilterCombo == 1)
                                         {
                                             digSweetSpotS = -20.0;
                                         }
                                         DUTDSAAtten = srcLevelS - albLossS + PathGnS - digSweetSpotS; // -( -12 - srcLevelS - (PathGnS - (15) ) ); 
                                         VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15) ) ); // for debug reference to the way it used to work

                                         UnsignedS dbDownCode = 64; // Baseline averages (64 = 4 avgs)
                                         if (dbDownCode < code)
                                            dbDownCode = code;

                                         if( DUTDSAAtten > 31.75 )
                                         {
                                            DUTDSAAtten = 31.75;
                                            TRACE_COUT << "DUTDSAAtten limited < 31.75 for code" << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         if( DUTDSAAtten < 0 )
                                         {
                                            DUTDSAAtten = 0;
                                            TRACE_COUT << "DUTDSAAtten limited to > 0 for code" << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                         }
                                         TRACE_VAR( DUTDSAAtten)

                                         TRACE_COUT << "RFFunctions::DigitizerLoopbackSetup(" << srcPins << ", " << pairPins << ", " << srcLevelS << ", " << genFreqS << ", " << DUTDSAAtten << ", " << IFDSAAtten << ", " << code << ", "
                                            << digSettings->LOOffset << ", " << filterType << ", " << ifFltF << ", " << diplexerFreq << ", " << digSettings->ConverterRate << ", " << digNs << ", " << digFltF << ", " << DoDDC << ", " << digSettings->DecimationRatio << ", " << deciNs << ", " << pwrAvg << ");" << endl;

                                         RFFunctions::DigitizerLoopbackSetup(srcPins,pairPins, srcLevelS, genFreqS, DUTDSAAtten, IFDSAAtten, dbDownCode,
                                            digSettings->LOOffset, filterType, ifFltF, diplexerFreq, digSettings->ConverterRate, digNs, digFltF, DoDDC, digSettings->DecimationRatio, deciNs, pwrAvg);
                                     }
                                    
                                }
                                
                                // Measure the gain for this path and frequency
                                srcGainS1D = RFFunctions::SourceMeasureGain(
                                               srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                               rfTone,        // RF_TONE_1 or RF_TONE_2
                                               srcPath,       // RF_SRC_PATH_1..19
                                               (code==0 ? srcLevelS : FloatS(-999.9)), //Set the source once, afterwards ignore
                                               genFreqS,      // Hertz
                                               MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                                               false,         // Mux Gain: True=Thru, False=Gain
                                               MDsaOutCode,   // Mux DSA Output Code: 0..N, -1 Not Applicable
                                               PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                                               false,         // Mux Gain: True=Thru, False=Gain
                                               -1,            // Port PA Code: 127..255 0=NoChange
                                               PDsaOutCode,   // Port DSA Output Code:  0..N
                                               (code==0 ? FloatS(code0Delay) : FloatS(codeNDelay) ),    // Before Measurement
                                               meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                               meterAvgN,     // Number of Digitizer or Detector readings averaged
                                               RF_NOMINAL_CAL_FACTOR_ALL_SRC,     // RF_NOMINAL_CAL_FACTOR_NONE ...
                                               expGain,        // Nominal or measured Gain Frequency at another level
                                               genOpt, 
                                               pairPins,
                                               DoDDC
                                               );
                                // Above func returns "gain" but the gen level is not correct, so re-calc for non-zero code
                                if (code > 0)
                                    srcGainS1D += (-srcLevelS - 999.9);

                                // set generators to minimum level for next setup
                                if (code == 127)//only for next freq or port
                                    RFDIAG.SetSource(srcPins, srcPath, -119.0, genFreqS, -119.0, genFreqS);

                                double srcGainCode = srcGainS1D[0];

                                // remember the zero code power
                                if(code == 0)
                                {
                                    srcGainCode0 = srcGainCode;
                                }

                                // calculate calfactor
                                dsaCalFactors[code] = srcGainCode - srcGainCode0;
                                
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
                                commentString = "Calfactor: ScalarSrcDeltaDSAGain " + toneModeStrings[toneModeIndex] +  StringS(" GenOpt" ) + genOpt.GetText() 
                                + StringS(" DSA") + (IntS(dsa + 1)).GetText() + " SrcLvl=" + srcLevelS.GetText() 
                                + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ") 
                                + UnsignedS(code).GetText();

                                // Test ID
                                testID =  code + freqMHzIndex*1e3 + genOptIndex*1e7 + toneModeIndex*1e8;

                                // DLog Value
                                double dlogValue = dsaCalFactors[code];
                                if(IS_SIM)
                                {
                                    dlogValue = code * -0.25;
                                    dsaCalFactors[code] = dlogValue;
                                }

                                TRACE_COUT << "Code = " << code << " DeltaDSA = " << dlogValue << " dB" << endl;

                                // DLog
                                bool thisPass = false;
                                if (genFreqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                                {   
                                    dlogTargetS = TR_NO_FLOAT;
                                    dlogLoLimS  = TR_NO_FLOAT;
                                    dlogHiLimS  = TR_NO_FLOAT;
                                }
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

                                //--------------------------------------------
                                // CONDITIONAL DATALOG DIFFERENTIAL DSA CODES
                                //--------------------------------------------
                                FloatS delta = dsaCalFactors[code];
                                if( code>0 && (code-prev_code == 1))
                                {
                                    delta -= dsaCalFactors[code-1]; //DLin code

                                    dlogTargetS = -0.25;
                                    double stepThreshhold = 1.2;
                                    
                                    dlogLoLimS  = dlogTargetS - stepThreshhold;  //Glitch has to be larger than non-monotonic DSA steps, use 1.2dB as threshhold
                                    dlogHiLimS  = dlogTargetS + stepThreshhold;

                                    if ( delta > dlogHiLimS || delta < dlogLoLimS )  // code pop, we want to fail this cal
                                    {
                                        //Debug hooks to dump the info for glitches
                                        FloatM2D timeDPrior_pwrAvgs = getTdAryPrior_pwrAvgs();
                                        FloatM2D timeDLast_pwrAvgs  = getTdAryLast_pwrAvgs();

                                        //Validate that the size of the TD arrays is correct before printing them
                                        BoolS contDbg = true;
                                                                                
                                        if (timeDPrior_pwrAvgs.GetSize(2) == 0)
                                            contDbg = false;
                                        if (timeDLast_pwrAvgs.GetSize(2) == 0)
                                            contDbg = false;                                    
                                        
                                        if (contDbg)
                                        {
                                            //Write TD and Spec arrays for debug analysis
                                            for (int p=0; p<pwrAvg; ++p)
                                            {
                                                IntS    codeInt  = code;
                                                StringS codeStr = codeInt.GetText();
                                                
                                                IntS    pwrInt  = p;
                                                StringS pAvgStr = pwrInt.GetText();
    
                                                StringS myFname = "/tmp/srcDsaGlitch_code_" + codeStr + "_pAvg_" + pAvgStr;
                                                
                                                StringS  fNameTdPrior = myFname + "_tdPrior.txt";
                                                FloatS1D tdPriors1d   = timeDPrior_pwrAvgs[SITE_1][p];
                                                WriteSVArray(tdPriors1d, fNameTdPrior, false, 0, 4); //binary? debug? precision
    
                                                StringS  fNameTdLast = myFname + "_tdLast.txt";
                                                FloatS1D tdLasts1d   = timeDLast_pwrAvgs[SITE_1][p];
                                                WriteSVArray(tdLasts1d, fNameTdLast, false, 0, 4); //binary? debug? precision
    
                                                FloatS1D specPriors1d = MATH.ComplexPowerFFT(tdPriors1d);
                                                FloatS1D specPriordBm = CONV.VoltsTodBm(MATH.Sqrt(specPriors1d/2.0), 50.0);
    
                                                StringS  fNamespecPrior = myFname + "_specPrior.txt";
                                                WriteSVArray(specPriordBm, fNamespecPrior, false, 0, 4); //binary? debug? precision
    
                                                FloatS1D specLasts1d = MATH.ComplexPowerFFT(tdLasts1d);
                                                FloatS1D specLastdBm = CONV.VoltsTodBm(MATH.Sqrt(specLasts1d/2.0), 50.0);
    
                                                StringS  fNameSpecLast = myFname + "_specLast.txt";
                                                WriteSVArray(specLastdBm, fNameSpecLast, false, 0, 4); //binary? debug? precision
                                                
                                            }
                                        }

                                        commentString = "DiffDSA: ScalarSrcDeltaDSAGain " + toneModeStrings[toneModeIndex] +  StringS(" GenOpt" ) + genOpt.GetText()
                                        + StringS(" DSA") + (IntS(dsa + 1)).GetText() + " SrcLvl=" + srcLevelS.GetText()
                                        + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ")
                                        + UnsignedS(code).GetText();
                                        if (genFreqS > REDDRAGON_MAX_FREQUENCY_SPEC) 
                                        {
                                            dlogTargetS = TR_NO_FLOAT;
                                            dlogLoLimS  = TR_NO_FLOAT;
                                            dlogHiLimS  = TR_NO_FLOAT;
                                        }
                                        DLOG_VAL(testID,
                                                 srcPin,
                                                 delta,
                                                 dlogTargetS,
                                                 dlogLoLimS,
                                                 dlogHiLimS,
                                                 DLOG_SCALE_NONE,
                                                 DLOG_UNIT_DB,
                                                 commentString,
                                                 3,
                                                 STDF_RATIO_LINEAR);
                                    }
                                }

                                //-----------------
                                // EXPANDED DATALOG
                                //-----------------

                                if(RFFunctions::ExpandedDatalog == true || thisPass == false)
                                {
                                    StringS dlogMessage =
                                       StringS("                                      Src Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                       + StringS("                                      Meas Ref Gain  = ") + FloatS(srcGainCode0).GetText() + StringS(" dB\n")
                                       + StringS("                                      Meas Out Gain  = ") + FloatS(srcGainCode).GetText() + StringS(" dBm\n")
                                       + StringS("                                      Delta Code     = ") + IntS(code).GetText() + StringS("\n")
                                       + StringS("                                      Meas Delta DSA = ") + FloatS(dlogValue).GetText() + StringS(" dB\n");
                                    DLOG_MESSAGE(0, dlogMessage);
                                }

                                //-------------
                                // PLOT DATALOG
                                //-------------

                                if(selectedFreq != 0 || (selectedFreq == (freqIndex + 1)))
                                {
                                    // The array has 128 possible code x 4
                                    gplotDeltaDSAS2D[0][code + (dsa * 128)] = double(code + (dsa * 128));    // x-axis code
                                    gplotDeltaDSAS2D[portNum][code + (dsa * 128)] = dlogValue;           // y-axis Path Gain factor
                                    gplotDeltaDSAS2D[gplotDeltaDSAWidth - 2][code + (dsa * 128)] = double(dlogLoLimS);  // y-axis Lo Limit
                                    gplotDeltaDSAS2D[gplotDeltaDSAWidth - 1][code + (dsa * 128)] = double(dlogHiLimS);  // y-axis hi limit
                                }
                                
                                //----------------------
                                // Characterization Data
                                //----------------------
                                
                                // Set the Characterization Data
                                // Note: There are calls to pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                                pcsvFile->SetNextHeadingData( "portNum ", portNum); 
                                pcsvFile->SetNextHeadingData( "toneModeNum ", toneModeNum); 
                                pcsvFile->SetNextHeadingData( "genOpt ", genOpt); 
                                pcsvFile->SetNextHeadingData( "portorModule ", portorModule);                                 
                                pcsvFile->SetNextHeadingData( "dsa ", dsa); 
                                pcsvFile->SetNextHeadingData( "dsa+1 ", dsa+1);                                 
                                pcsvFile->SetNextHeadingData( "input ", input);                                 
                                pcsvFile->SetNextHeadingData( "freqNum ", freqNum); 
                                pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                                pcsvFile->SetNextHeadingData( "nomPathLevelOutS ", nomPathLevelOutS);                                                                 
                                pcsvFile->SetNextHeadingData( "levelBelowNom ", levelBelowNom);                                                                 
                                pcsvFile->SetNextHeadingData( "srcPath ", (int)srcPath);                                                                
                                pcsvFile->SetNextHeadingData( "expSrcGain ", expGain);                                 
                                pcsvFile->SetNextHeadingData( "expGenLevel ", expGenLevel);                                                                 
                                pcsvFile->SetNextHeadingData( "srcLevelS ", srcLevelS); 
                                pcsvFile->SetNextHeadingData( "albLossS ", albLossS); 

                                pcsvFile->SetNextHeadingData( "msrPortNum ", msrPortNum);
                                pcsvFile->SetNextHeadingData( "DUTDSAAtten ", DUTDSAAtten); 
                                pcsvFile->SetNextHeadingData( "VecDSAAtten ", VecDSAAtten); 
                                pcsvFile->SetNextHeadingData( "expMsrPathGnS ", PathGnS);
                                pcsvFile->SetNextHeadingData( "IFDSAAtten ", IFDSAAtten);  
                                pcsvFile->SetNextHeadingData( "loOffset ", digSettings->LOOffset);
                                pcsvFile->SetNextHeadingData( "filterType ", (unsigned int)filterType );  
                                pcsvFile->SetNextHeadingData( "ifFltF ", ifFltF);  
                                pcsvFile->SetNextHeadingData( "diplxF ", diplexerFreq);
                                pcsvFile->SetNextHeadingData( "digFs ", digSettings->ConverterRate);
                                pcsvFile->SetNextHeadingData( "digNs ", digNs);  
                                pcsvFile->SetNextHeadingData( "digFltF ", digFltF);  
                                pcsvFile->SetNextHeadingData( "DoDDC ", (bool)DoDDC);  
                                pcsvFile->SetNextHeadingData( "deciRatio ", digSettings->DecimationRatio);
                                pcsvFile->SetNextHeadingData( "deciNs ", deciNs);  
                                pcsvFile->SetNextHeadingData( "pwrAvg ", pwrAvg);  

                                pcsvFile->SetNextHeadingData( "code ", code);    
                                pcsvFile->SetNextHeadingData( "srcGainCode ", srcGainCode);                              
                                pcsvFile->SetNextHeadingData( "srcGainCode0 ", srcGainCode0);                                                                   
                                pcsvFile->SetNextHeadingData( "dsaCalFactor ", dsaCalFactors[code]);                                 
                                pcsvFile->SetNextHeadingData( "TargetS", dlogTargetS);                                 
                                pcsvFile->SetNextHeadingData( "LoLimS", dlogLoLimS);                                 
                                pcsvFile->SetNextHeadingData( "HiLimS", dlogHiLimS); 
                                pcsvFile->SetNextHeadingData( "testID", testID); 
    
                                // Write One row of Characterization Data to CSV file, Headings get written once
                                pcsvFile->WriteHeadings();
                                pcsvFile->WriteRowData();
                                
                            }
                            else
                            {   // inactive bits use the previous calfactor
                                dsaCalFactors[code] = dsaCalFactors[code - 1];
                            }
                            prev_code = code;
                        } //for( int code=0;
                        
                        pcsvFile->ofs << endl;

                     
                        if (REDDRAGONBase::PostProcessCalFactors && dsa != RF_MUXMOD_DSA_IN)
                        {
                            int len = sizeof(dsaCalFactors)/sizeof(dsaCalFactors[0]);
                            FloatS2D calData(2, len, 0);
                            for (int i = 0; i < len; i++)
                            {
                                calData[0][i] = i;
                                calData[1][i] = dsaCalFactors[i];
                            }
                            
                            FloatS2D badCalPoints = RFFunctions::GetOutlierPoints(calData, 4, 0.5, false, StringS("Source Cal DSA"));  
    
                            if (badCalPoints.GetSize() != 0)
                            {
                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "SourceCalDeltaGainDSAs: Outliers in Calfactors", NO_SITES, badCalPoints, __FILE__, __LINE__);
                            }   
                        }
                        // Busy Indicator when in Fails Only mode
                        cout << "."; 
                        DLOG_MESSAGE(0, "");

                        // save calfactor - Note - Keys must be the same as specified in the reddragon CalObject
                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN;
                        pCalObject->Set(factorTypeS, portorModule, dsa + 1, input, 0, 0, 0, 0, 0, freqS, dsaCalFactors);


                } // for( freqIndex = 0; freqIndex<82; freqIndex++)

            } // for( UnsignedS genOpt

        } // for( UnsignedS toneModeIndex

        RF.Terminate(srcPins);

    } // end for (calListIter

    // Busy Indicator when in Fails Only mode
    cout << "\n"; //Start new line of Busy Indicator when in Fails Only mode

    } // for(dsa = RF_MUXMOD_DSA_IN;

        //------
        // PLOT
        //------
        
        PlotFileName = "REDDRAGON RF_CalScaSrc_Delta_Port_DSA_Out_" + selectedToneMode.GetText() + "T_G" + selectedGenOpt.GetText() + "_F" + selectedFreq.GetText() ;
        PlotTitle = "REDDRAGON RF Cal Sca Src Delta DSA at Level1, " + selectedToneMode.GetText() + "T, G" + selectedGenOpt.GetText() + ", F" + selectedFreq.GetText();

        StringS TesterNameS = getenv("LTX_TESTER");
        plotFloatS2DArray(gplotDeltaDSAS2D, gplotDeltaDSAWidth, gplotDeltaDSALength, gplotDeltaDSAEmptyVal,
                          PlotFileName,                            // plotFileName,
                          PlotTitle,                               // plotTitle,
                          StringS("DSA Code"),                     // XLabel,
                          StringS("Delta DSA Cal Factor (dB)"),    // YLabel,
                          TesterNameS,                             // Series Description
                          StringS("RF_"),                          // SeriesPrefix,
                          true, 0, gplotDeltaDSASuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

    // Save Calfactors
    pCalObject->Save(false);

    // Close the CSV Characterization file
    pcsvFile->Close();    

    TRACE_COUT << "SourceCalDeltaGainDSAs(...) END" << endl;
    return;
} // SourceCalDeltaGainDSAs



//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize - Serial Mode
// 2) LoadboardOpen
void SourceCalDeltaDigPot(
                       UnsignedS           startDigPotCode,       
                       UnsignedS           endDigPotCode,  
                       UnsignedS           refDigPotCode,                                   
                       UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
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
                       FloatS              nomTol,             // Test Tolerance: Hilim = Nom[code]+Tol, LoLim = Nom[code]-Tol
                       BoolS               enablePlot,         // True=Plot
                       BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False)              
                      )
{
    TRACE_COUT << "\nSourceCalDeltaDigPot (  " << "startDigPotCode=" << startDigPotCode << ", endDigPotCode=" << endDigPotCode << ", refDigPotCode=" << refDigPotCode << ", selectedGenOpt=" << selectedGenOpt << ", srcPath=" << srcPath 
       << ", selectedToneMode="<< selectedToneMode << ", selectedLevel" << selectedLevel << ", levelBelowNom=" << levelBelowNom << ", useALB=" << useALB << ", lbDelay=" << lbDelay << ", loop" << loop << ", usePushBut" << usePushBut 
       << ", adjActive="<< adjActive << ", meterDelay=" << meterDelay << ", meterType=" << meterType << ", meterAvgN=" << meterAvgN << ", selectedFreq=" << selectedFreq << ", nomTol=" << nomTol 
       << ", enablePlot=" << enablePlot << ") ENTER" << endl;

    BoolS  inCalMode = true; // There is no Verify Mode.... True=CalMode False=VerifyMode
    RFSetupModeS toneMode = RF_SOURCE_CW; // RF_SOURCE_2TONE needed for DefineSetup and GetPortList
    RFSetupModeS RFSetup;
    StringS commentString;
    PinML srcPins;
    PinML adjPins;
    PinML pairPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    double SaveStartTime = 0.0, SaveStopTime = 0.0, SaveDeltaTime = 0.0;

    bool calAllPorts = true;

    // Setup and Open a CSV characterization file
    pcsvFile->Open( "/tmp/RD_Cal_dPA_Characterization_Data.csv"); 
    pcsvFile->Clear();
   
    // Use DCV datalogger Base TestIDs
    pDatalogger->useRegistry(REDDRAGONCalRegistry);

    // Turn off the 6-8 GHz source in the REDDRAGON AutoLoadBoard
    // TODO: call when driver is fixed         RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    DLOG_TITLE("REDDRAGONCalScalarSource_dPA");
    
    if( DoDDC)
    {
        DLOG_MESSAGE(1, "DDC");
    }
    else
    {
        DLOG_MESSAGE(1, "Non-DDC");
    }


    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";


    // Clear Plots data
    for( int iw = 0; iw < gplotDeltaPAWidth; iw++ )
    {
        for( int il = 0; il < gplotDeltaPALength; il++ )
        {
            gplotDeltaPAS2D[iw][il] = gplotDeltaPAEmptyVal;
        }
    }

    //-----------------
    // GET PORT LIST
    //-----------------

    //pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY );
    if (!calAllPorts)
    pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &(REDDRAGONFunctions::MapFFFToFirst16Ports) );
    else
        pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &(REDDRAGONFunctions::MapFFFRemoveAboveMaxSourceFreq));
    UnsignedS numPinSets = pCalList->size();
    if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;

    // are we on a good old RD system w/o PME
    BoolS portExpInstalled = REDDRAGONBase::IsPortExpanderInstalled();
    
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
        pairPins = calStruct.PairedPort;  //CSV Added

        //---------------------------
        // Serial Test - one pin only
        //---------------------------
        PinM srcPin = srcPins[0];
        int portNum = getChanFromPinM(srcPin);
        
        PinM msrPin = pairPins[0];
        int msrPortNum = getChanFromPinM(msrPin);
        
        // Busy Indicator when in Fails Only mode
        cout << " PIN:" << portNum;
        DLOG_MESSAGE(0,"")

        
        //CSV we need to cal each leg of PA, so 2 per port module and just copy factors over to tie to port    
        // Skip ports that are not the A or B port in each module.  C&D CFs are just copied over at the bottom of the run.
        // As part of DLIN improvement there are certain levels/ freqs that merit all ports be cal'd.  Logic follow in the cal loops to determine.
        /*
        if( portNum>16 && !calAllPorts)
        {
            continue; 
        }
        */
         
        // Skip non-select module
        if(!REDDRAGONBase::isPortSelected(portNum)){
            cout << "Source port " << portNum << " not selected, skipping." << endl;
            continue;
        }
       
        //------------------------
        // Connect to Source Pins
        //------------------------
        BoolS  isCon(false);
                
        if(meterType!=RF_DIG_PORT_PAIR)
        {
            isCon = SourceConnect(
                srcPins,
                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                lbDelay,   // Delay in seconds after loadboard connection
                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
            );
        }
        else
        {
            isCon = SourceConnectWPortPair(
                srcPins,
                pairPins,
                useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                lbDelay,   // Delay in seconds after loadboard connection
                loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
            );
        }
                        
        //---------------
        // LOOP Tone Mode
        //---------------
        RFSetupModeS toneModesS[2];
        toneModesS[0] = RF_SOURCE_CW;
        toneModesS[1] = RF_SOURCE_2TONE;
        StringS toneModeStrings[2];
        toneModeStrings[0] = "1Tone";
        toneModeStrings[1] = "2Tone";
        for( UnsignedS toneModeIndex = 0; toneModeIndex < 2; ++toneModeIndex )
        {
            int toneModeNum = toneModeIndex + 1;
            RFSetupModeS toneMode =  toneModesS[toneModeIndex];
            
            // Skip non-selected Tone Modes
            BoolS isSelectedToneMode = (selectedToneMode == (toneModeIndex + 1));
            if((selectedToneMode != 0) && !isSelectedToneMode)
            {
                TRACE_COUT << "WARNING: Skipping non-selected ToneMode " << toneMode << endl;
                continue;
            }

            RFToneS rfTone = (toneModeIndex==0) ? RF_TONE_1 : RF_TONE_2;

            //----------------
            // LOOP GenOptions
            //----------------

            UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();
            for( UnsignedS genOpt = 1; genOpt <= numGenOpt; ++genOpt )
            {
                unsigned int genOptIndex = genOpt -1;

                // Skip non-selected Generator Option
                BoolS isSelectedGenOpt = (selectedGenOpt == genOpt);
                if((selectedGenOpt != 0) && !isSelectedGenOpt)
                {
                    TRACE_COUT << "WARNING: Skipping non-selected genOpt " << genOpt << endl;
                    continue;
                }

                //------------------------
                // Define the Source Setup
                //------------------------
                BoolS isDef(false);
                if(meterType!=RF_DIG_PORT_PAIR)
                {
                     isDef = SourceDefineSetup(
                       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjActive, // True=Active False=Disabled
                       toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                       genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                       meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       );
                }
                else
                {
                     isDef = SourceDefineSetupWPortPair(
                       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjActive, // True=Active False=Disabled
                       pairPins,
                       toneMode,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetKPortList
                       genOpt,   // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                       meterType   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       );
                }

                // Sync Cal Levels to the Driver 
                int num_levels = SRC_PA_LVL_SZ;
                double Levels[SRC_PA_LVL_SZ];
                for (int lvl=0; lvl < num_levels; ++lvl)
                    Levels[lvl] = SRC_PA_CAL_LVLS[lvl];

                //----------------
                // Loop Levels
                //----------------
                for (int levelIndex = 0; levelIndex < num_levels; levelIndex++) 
                {
                    int levelNum = levelIndex+1;
                    FloatS levelS = Levels[levelIndex];

                    // Adjust levelS based on levelBelowNom
                    FloatS srcLevelS = levelS - levelBelowNom;

                    // Skip all but selected Level
                    bool isSelectedLevel = (selectedLevel==levelNum);
                    if( (selectedLevel!=0) && (selectedLevel!=levelNum) )
                    {
                        cout << "Skipping Non-Selected Level Number = " << levelNum << endl;
                        continue;
                    }
 
                    // Busy Indicator when in Fails Only mode
                    cout << " LEVEL:" << levelNum;
                    DLOG_MESSAGE(0,"")
 
                    //----------------
                    // Loop Frequency
                    //----------------
                    int numFreqs = calStruct.FrequencyList.GetSize();
                    for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                    {
                        int freqNum = freqIndex + 1;

                        // Skip all but selected frequency number
                        bool isSelectedFreq = (selectedFreq==freqNum);
                        if((selectedFreq != 0) && (selectedFreq!=freqNum) )
                        {
                            cout << "Skipping Non-Selected Frequency Number = " << freqIndex + 1 << endl;
                            continue;
                        }
                                              
                        FloatM freqM = calStruct.FrequencyList[freqIndex];
                        FloatS freqS = freqM[SITE_1];
                        
                        //PME ref ports 25-32 need new calfactors when PME is installed
                        if (!portExpInstalled || portNum < REDDRAGON_FIRST_REF_PORT)
                        {
                            //180518 improves DLIN by calibrating all ports for Freqs>=4e9 at higher levels
                            if (freqS<4.0e9)
                            {
                                calAllPorts = false;
                                if(portNum>16)
                                    continue;
                            }
                            else if (levelNum<5)
                            {
                                calAllPorts = false;
                                if(portNum>16)
                                    continue;
                            }
                            else
                                calAllPorts = true;
                        } // end if (!portExpInstalled || portNum < 25)  
                       
                        FloatS genFreqS = freqS;
                        FloatM1D genFreqM1D( numPins, freqM);
                        freq = freqS;
                        IntS freqMHzNumS = static_cast<unsigned int>(static_cast<int>(freq / 1.0e6));
                        if(freqMHzNumS<1)
                        {
                            freqMHzNumS=1;
                        }
                        unsigned int freqMHzIndex = static_cast<unsigned int>(static_cast<int>(freq / 1.0e6)) - 1;

                        //-----------------------
                        // Get AutoLoadboard Loss
                        //-----------------------
                         FloatS albLoss = 10.0;
                         IF_TESTER
                         {
                             FloatM1D rfCfAlbAry(8,0.0);
                             RF.ReadAutoCalLoadBoardFactors( srcPins[0], pairPins[0], RF_AUTOCAL_THRU_10DB, genFreqS, rfCfAlbAry, UTL_VOID);

                             FloatM rfCfAlb = -20.0 * MATH.Log( MATH.Sqrt(rfCfAlbAry[2]*rfCfAlbAry[2] + rfCfAlbAry[3]*rfCfAlbAry[3]) );  //C2P
                             albLoss = rfCfAlb[SITE_1];
                         }
                        TRACE_VAR( albLoss) 
                                 
                        // clear PA Calfactors
                        double paCalFactors[256] {0.0};
                        //for( int i = 0; i < 256; i++ )
                        //{
                        //    paCalFactors[i] = 0.0;
                        //}

                        FloatS srcGainCodeRef = 0;
                        FloatM1D SrcGainRefS1D;
                        
                        //unsigned short startCode = REDDRAGON_DATA::SRC_PA_MIN_CODE;

                        //-----------
                        // LOOP CODES
                        //-----------
                        FloatS IFDSAAtten(0.0);
                        FloatS PathGnS(0.0);
                        FloatS VecDSAAtten(0.0);
                        int dbDownCode = 0;
                        for( int codeIndex = 0; codeIndex <= 255; ++codeIndex )
                        {
                            int code = codeIndex;
                            TRACE_COUT << "Testing DigiPot Code... " << code << endl;
                            
                            // only measure code 0 and from startDigPotCode to endDigPotCode 
                            if( (code!=refDigPotCode) && ((code<startDigPotCode)||(code>endDigPotCode)) )  //CV changed logic... (code!=0) && 
                            {
                                //printf( "Code outside of range to cal ");
                                continue;
                            }

                            //-------------------------
                            // Measure Source Path Output with PA=0
                            //-------------------------
                            FloatS1D srcGainS1D(1, 0.0);

                            //-----------------------------------------------
                            // Get the expected gain for this path at this frequency
                            //-----------------------------------------------

                            FloatS expGain; // = getSrcPathNomGain(srcPath, genFreqS, toenMode, genOptS);
                            FloatM1D expGainM1D =  getSrcPathGainCalfactors(  srcPins, srcPath, toneModeNum, genOpt,levelNum, freqS);
                            
                            expGain = expGainM1D[SITE_1][0];

                            // Make sure Generator doesn't go over +15dBm to acheive the source level
                            FloatS expGenLevel = srcLevelS - expGain;
                            if(expGenLevel > +14.9)
                            {
                                // reduce the source level by the amount the generator would be over +15dBm
                                srcLevelS -= (expGenLevel - 14.9);
                                TRACE_COUT << "Expected Gen Level is " << expGenLevel << " so changed source output level to " << srcLevelS << " Expected Gain is " << getSrcPathNomGain(srcPath, freqS, toneMode, genOpt) << endl;
                            }
                                
                            float execTimeSetup, execTimeMeasure;
                            
                            //CSV additions 9/6/2019; we need to add the proper defines for measure when using RF DIG
                            if (meterType==RF_DIG || meterType == RF_DIG_PORT_PAIR)
                            {
                                 if (meterType!=RF_DIG_PORT_PAIR)
                                    PathGnS = getMsrIncidentPathNomGain(  RF_RCV_PATH_7, genFreqS); // Incident Receive Path  Gain[RF_RCV_PATH_7:Incident Baypass] that will be set in DigitizerIncidentSetup
                                 else
                                    PathGnS = getMsrPathNomGain(RF_RCV_PATH_4, genFreqS);
                                 TRACE_COUT << "Receive PATH Gain = " << PathGnS << endl; 
                                 
                                 //use FCParams to determine which filter combo to pick
                                 const FCParams* fcParams;
                                 const FCDigSettings * digSettingsArray;
                                 if (REDDRAGONFunctions::GetDigSlots("WDSPDIG").any() || REDDRAGONFunctions::GetDigSlots("WDSP").any())
                                 {
                                     fcParams = ParamsToDetermineFC_WDSP;
                                     digSettingsArray = REDDRAGONBase::GetAllDigParams().SourceCalDeltaDigPot;;
                                 }
                                 else
                                 {
                                     fcParams = ParamsToDetermineFC_DigHB;
                                     digSettingsArray = REDDRAGONBase::GetAllDigParams().SourceCalDeltaDigPot;;
                                 }
                                 
                                 int FilterCombo = REDDRAGON::REDDRAGON_SUPPORT::GetFilterComboFromParams(genFreqS, fcParams, true);
                                 IFFilterCombo selectedCombo = filterCombos[FilterCombo - 1];                                   
                                 
                                 //FloatS VecDSAAtten = -( -12 - srcLevelS - (PathGnS - (15)) + 10.0  );  //CV added 10.0 to account for ALB 10dB pad
//                               VecDSAAtten = ( srcLevelS - albLoss ) + PathGnS - 11.0;  //CV -10.0 to account for ALB 10dB pad; +11.0dBm is the DIG full scale target
                                 FloatS digSweetSpotS = 4.0; //-15.0;
//                                 if (genFreqS<600e6)
//                                    digSweetSpotS = -20.0; //There is some kind of compression happening in IF chain
                                 if(FilterCombo == 17)
                                 {
                                     digSweetSpotS -= 16.0; // Underrange 10dB with filter combo 17 to avoid compression
                                 }
                                 else if(FilterCombo == 1)
                                 {
                                     digSweetSpotS = -20.0;
                                 }
                                 VecDSAAtten = ( srcLevelS - albLoss ) + PathGnS - digSweetSpotS;  //CV -10.0 to account for ALB 10dB pad; +11.0dBm is the DIG full scale target
                                 TRACE_COUT << "Desired Vector DSA= " << VecDSAAtten << endl;
                                    
                                    //Add in some more UTP averaging based on how far out the path gain is
                                dbDownCode = 0;  //Baseline averages (64 = 4 avgs)
                                /* TODO not necessary unless if investigation requires
                                    if (VecDSAAtten < -32.0 )
                                    dbDownCode = 121;  
                                    else if (VecDSAAtten < -18.0 )
                                    dbDownCode = 109;  
                                else if (VecDSAAtten < -12.0 )
                                    dbDownCode = 97;  
                                else if (VecDSAAtten < -6.0 )
                                     dbDownCode = 72;  
                                    else
                                         dbDownCode = dbDownCode;                                    
                                */
                                         
                                 // limit VecDSAAtten 
                                 if( VecDSAAtten > 31.75 )
                                 {
                                    VecDSAAtten = 31.75;
                                    TRACE_COUT << "VecDSAAtten limited 31.75 for code " << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                 }
                                 if( VecDSAAtten < 0 )
                                 {
                                    IFDSAAtten = 0.0;
                                    VecDSAAtten = 0;
                                    TRACE_COUT << "VecDSAAtten limited to 0 for code " << code << "at level = " << srcLevelS << " at " << genFreqS << "Hz"  << endl;
                                 }
                                 TRACE_COUT << "IFDSAAtten=" << IFDSAAtten << ", VecDSAAtten=" << VecDSAAtten << ", UtpAvgs=" << dbDownCode << endl;
                                 
                                 execTimeSetup = 0.0;
                                 TIME.StartTimer();
                                 if(meterType!=RF_DIG_PORT_PAIR)    
                                 {
                                    TRACE_COUT << "RFFunctions::DigitizerIncidentSetup(  srcPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode );" << endl;
                                    RFFunctions::DigitizerIncidentSetup(  srcPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode );
                                 }
                                 else
                                 {
                                    UnsignedS powAvg = 8;
                                                              
                                    //get digSettings for the selected FilterCombo
                                    const FCDigSettings * digSettings;
                                    
                                    for (int i = 0; i < REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS; i++)
                                    {
                                        if (digSettingsArray[i].FilterComboNumber == FilterCombo)
                                        {
                                            digSettings = &digSettingsArray[i];
                                            break;
                                        }
                                    } 
                                                                                               
                                    RF_FILTER_TYPE filterType;
                                    double filterFrequencyIF;
                                    double diplexerFreq;
                                    
                                    //populate IF params based on filter combo used
                                    REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(FilterCombo, filterFrequencyIF, filterType, diplexerFreq);
                                    
                                    TRACE_COUT << "RFFunctions::DigitizerLoopbackSetup(  srcPins,pairPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode,loOffset, filterType, ifFltF, diplxF, digFs, digNs, digFltF, doDDC, deciRatio, deciNs, powAvg);" << endl;
                                    RFFunctions::DigitizerLoopbackSetup(srcPins, pairPins, srcLevelS, genFreqS, VecDSAAtten, IFDSAAtten, dbDownCode,
                                                                        digSettings->LOOffset, filterType, filterFrequencyIF, diplexerFreq,
                                                                        digSettings->ConverterRate, digSettings->Samples, selectedCombo.dspFilterFrequency, DoDDC, digSettings->DecimationRatio, digSettings->DeciSamples, powAvg);
                                 }
                                 execTimeSetup = TIME.StopTimer();
                                 TRACE_COUT << "SetupExecTime=" << execTimeSetup << endl;
                            } 
                            
                            double codeMinDelay  = 0.1;
                            if (meterType != RF_LB_MTR )
                                codeMinDelay = meterDelay;

                            /*
                            char* strDsaCodeMinDelay = getenv("RD_DEBUG_DSA_CODE_MIN_DELAY");
                            if( strDsaCodeMinDelay)
                            {
                                codeMinDelay  = strtod( strDsaCodeMinDelay, NULL);
                            }
                            */

                            // Measure the gain for this path and frequency
                            execTimeMeasure = 0.0;
                            TIME.StartTimer();
                            srcGainS1D = RFFunctions::SourceMeasureGain(
                               srcPins,       // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                               rfTone,        // RF_TONE_1 or RF_TONE_2
                               srcPath,       // RF_SRC_PATH_1..19
                               (code==startDigPotCode ? srcLevelS : FloatS(-999.9)), // Set the source once, afterwards ignore
                               genFreqS,      // Hertz
                               -1,            // Mux DSA Input Code: 0..N, -1 Not Applicable
                               false,         // Mux Gain: True=Thru, False=Gain
                               -1,            // Mux DSA Output Code: 0..N, -1 Not Applicable
                               -1,            // Port DSA Input Code: 0..N, -1 Not Applicable
                               false,         // Mux Gain: True=Thru, False=Gain
                               code,          // Port PA Code: 1..255 -1=NoChange
                               -1,            // Port DSA Output Code:  0..N
                               (code==startDigPotCode ? FloatS(codeMinDelay) : FloatS(0.001)), // Before Measurement
                               meterType,     // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                               meterAvgN,     // Number of Digitizer or Detector readings averaged
                               RF_NOMINAL_CAL_FACTOR_ALL_SRC,     // RF_NOMINAL_CAL_FACTOR_NONE ...
                               expGain,       // Nominal or measured Gain Frequency at another level
                               genOpt, 
                               pairPins,
                               DoDDC
                               );
                            execTimeMeasure = TIME.StopTimer(); 
                            TRACE_COUT << "MeasureExecTime=" << execTimeMeasure << endl;

                            if (code>startDigPotCode)
                                srcGainS1D += (-srcLevelS - 999.9);

                            double srcGainCode = srcGainS1D[0];
                            paCalFactors[code] = srcGainCode;

                            //-----------------
                            // GET LIMITS
                            //-----------------
                            FloatS dlogTargetS = (code<190) ? -0.0003*(190-code)*(190-code) : 0.0; //0;   // tolerance for step is step size +/- 0.5dB
                            FloatS dlogLoLimS  = dlogTargetS - nomTol;
                            FloatS dlogHiLimS  = dlogTargetS + nomTol;

                            //----------------------
                            // Characterization Data
                            //----------------------
                            // Set the Characterization Data
                            // Note: There are calls to pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                            pcsvFile->SetNextHeadingData( "portNum ", portNum); 
                            pcsvFile->SetNextHeadingData( "toneModeNum ", toneModeNum); 
                            pcsvFile->SetNextHeadingData( "genOpt ", genOpt); 
                            pcsvFile->SetNextHeadingData( "levelNum ", levelNum); 
                            pcsvFile->SetNextHeadingData( "levelS ", levelS); 
                            pcsvFile->SetNextHeadingData( "levelBelowNom ", levelBelowNom);  
                            pcsvFile->SetNextHeadingData( "expGain ", expGain);                                 
                            pcsvFile->SetNextHeadingData( "expGenLevel ", expGenLevel);                                 
                            pcsvFile->SetNextHeadingData( "srcLevelS ", srcLevelS);                                 
                            pcsvFile->SetNextHeadingData( "albLoss ", albLoss); 

                            pcsvFile->SetNextHeadingData( "msrPortNum ", msrPortNum);
                            pcsvFile->SetNextHeadingData( "expMsrPathGnS ", PathGnS);
                            pcsvFile->SetNextHeadingData( "VecDSAAtten ", VecDSAAtten);
                            pcsvFile->SetNextHeadingData( "IFDSAAtten ", IFDSAAtten);
                            pcsvFile->SetNextHeadingData( "dbDownCode ", dbDownCode);
                                                            
                            pcsvFile->SetNextHeadingData( "srcGainCode ", srcGainCode);                                 
                            pcsvFile->SetNextHeadingData( "srcGainCodeRef ", srcGainCodeRef);                                 
                            pcsvFile->SetNextHeadingData( "freqNum ", freqNum); 
                            pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                            pcsvFile->SetNextHeadingData( "code ", code);                                 
                            pcsvFile->SetNextHeadingData( "paCalFactors[code] ", paCalFactors[code]);                                 
                            pcsvFile->SetNextHeadingData( "dlogTargetS", dlogTargetS);                                 
                            pcsvFile->SetNextHeadingData( "dlogLoLimS", dlogLoLimS);                                 
                            pcsvFile->SetNextHeadingData( "dlogHiLimS", dlogHiLimS); 
                            pcsvFile->SetNextHeadingData( "testID", testID); 
                            pcsvFile->SetNextHeadingData( "execTimeSetup", execTimeSetup); 
                            pcsvFile->SetNextHeadingData( "execTimeMeasure", execTimeMeasure); 

                            // Write One row of Characterization Data to CSV file, Headings get written once
                            pcsvFile->WriteHeadings();
                            pcsvFile->WriteRowData();
                                
                        } //for( int code=0;
                                
                        //---------------------
                        //Post-Process the Data
                        //---------------------
                        
                        // SMOOTH Data out
                        double raw_gainCfs[256];  //For Dlog purposes store the raw power value
                        
                        int SMOOTH_SZ = 2;
                        int shiftBy = SMOOTH_SZ/2;
                        srcGainCodeRef = paCalFactors[refDigPotCode];  //Store the reference power
                        for( int codeIndex = 0; codeIndex <= 255; ++codeIndex )
                        {
                            int code = codeIndex;
                            raw_gainCfs[code] = paCalFactors[code];
                            
                            //Convert to true CF as previously was raw power
                            if( (code!=refDigPotCode) && ((code<startDigPotCode)||(code>endDigPotCode)) )
                                paCalFactors[code] = 0.0;
                            else
                                paCalFactors[code] -= srcGainCodeRef;
                        } //End For... CF calc wrt Ref Code                         

                        /*
                        double smoothed_paCfs[256];  //these are the smoothed calfactors
                        for( int codeIndex = shiftBy; codeIndex <= 255-SMOOTH_SZ; codeIndex++ )
                        {
                            float smooth_sum = 0.0;
                            
                            for (int idx = codeIndex-shiftBy; idx < codeIndex-shiftBy+SMOOTH_SZ; ++idx)
                            {
                                smooth_sum += paCalFactors[idx];
                            }                            
                            
                            smoothed_paCfs[codeIndex-shiftBy] = smooth_sum/SMOOTH_SZ;
                        } //End For... CF calc wrt Ref Code   
                        
                        for( int codeIndex = 255-SMOOTH_SZ-shiftBy; codeIndex <= 255; codeIndex++ )  //Stuff last SMOOTH_SZ elements
                        {
                            smoothed_paCfs[codeIndex] = paCalFactors[codeIndex]; 
                        } 
                        */

                        //-----------------
                        // DATALOG
                        //-----------------

                        // Datalog over codes
                        srcGainCodeRef = raw_gainCfs[refDigPotCode];  //Store the reference power
                        for( int codeIndex = 0; codeIndex <= 255; ++codeIndex )
                        {
                            int code = codeIndex;
                            // only dlog reference code and from startDigPotCode to endDigPotCode 
                            if( (code!=refDigPotCode) && ((code<startDigPotCode)||(code>endDigPotCode)) )
                            {
                                //printf( "Code outside of range to cal ");
                                continue;
                            }
                            double srcGainCode = raw_gainCfs[code];
                            
                            //-----------------
                            // GET LIMITS
                            //-----------------

                            FloatS dlogTargetS = (code<190) ? -0.0003*(190-code)*(190-code) : 0.0; //0;   // tolerance for step is step size +/- 0.5dB
                            FloatS dlogLoLimS  = dlogTargetS - nomTol;
                            FloatS dlogHiLimS  = dlogTargetS + nomTol;
                            
                            //Convert to true CF as previously was raw power
                            //paCalFactors[code] -= srcGainCodeRef;  //Did this above with smoother

                            // comment string
                            commentString = "Calfactor Src Sca PA Delta " + toneModeStrings[toneModeIndex].GetText() +"Tone GenOpt" + genOpt.GetText()  + " SrcLvl=" + srcLevelS.GetText() + StringS("dBm Freq") + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz Code = ") + UnsignedS(code).GetText();

                            // Test ID
                            testID = code + freqMHzIndex*1e3 + levelIndex*1e7 + genOptIndex*1e8 + toneModeIndex*1e9;

                            // DLog Value
                            double dlogValue = paCalFactors[code]; //srcGainCode - srcGainCodeRef
                            if(IS_SIM)
                            {
                                dlogValue = (code/255.0) * -0.1;
                            }

                            TRACE_COUT << "Code = " << code << " DeltaPA = " << dlogValue << " dB" << endl;

                            // DLog
                            // spr194092 - limits wide open for freq > 8.5GHz
                            if (genFreqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                            {
                                dlogTargetS = TR_NO_FLOAT;
                                dlogLoLimS = TR_NO_FLOAT;
                                dlogHiLimS = TR_NO_FLOAT;
                            }                            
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
                            //------------------
                            if(RFFunctions::ExpandedDatalog == true || thisPass == false)
                            {
                                StringS dlogMessage =
                                     StringS("                                      Src Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                   + StringS("                                      Meas Ref Gain  = ") + FloatS(srcGainCodeRef).GetText() + StringS(" dB\n")
                                   + StringS("                                      Meas Out Gain  = ") + FloatS(srcGainCode).GetText() + StringS(" dBm\n")
                                   + StringS("                                      Code           = ") + IntS(code).GetText() + StringS("\n")
                                   + StringS("                                      Meas Delta PA  = ") + FloatS(dlogValue).GetText() + StringS(" dB\n");
                                DLOG_MESSAGE(0, dlogMessage);
                            }

                            //-------------
                            // PLOT DATALOG
                            //-------------
                            
                            // Default: freqNun1,levelNum1 else selectedFreq and/or selectedLevel
                            bool isDefaultFreqAndLevel         = ( (selectedFreq==0) && (selectedLevel==0) && (freqNum==1) && (levelNum==1) );
                            bool isDefaultFreqAndSelectedLevel = ( (selectedFreq==0)       && (selectedLevel==levelNum) );
                            bool isSelectedFreqAndDefaultLevel = ( (selectedFreq==freqNum) && (selectedLevel==0) );
                            bool isSelectedFreqAndLevel        = ( (selectedFreq==freqNum) && (selectedLevel==levelNum) );
                            if( isDefaultFreqAndLevel || isDefaultFreqAndSelectedLevel || isSelectedFreqAndDefaultLevel || isSelectedFreqAndLevel 
                              )
                            {
                                // The array has 256 possible code
                                gplotDeltaPAS2D[0][code] = double(code );    // x-axis code
                                gplotDeltaPAS2D[portNum][code ] = dlogValue;           // y-axis Path Gain factor
                                gplotDeltaPAS2D[gplotDeltaPAWidth - 2][code ] = double(dlogLoLimS);  // y-axis Lo Limit
                                gplotDeltaPAS2D[gplotDeltaPAWidth - 1][code ] = double(dlogHiLimS);  // y-axis hi limit
                            }
                        } // for( int codeIndex = 0 ... Datalog section
 
                        // data separator
                        pcsvFile->ofs << endl;

                        // Busy Indicator when in Fails Only mode
                        cout << "."; 
                        DLOG_MESSAGE(0, "");
                        
                        // save calfactor - Note - Keys must be the same as specified in the reddragon CalObject
                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_DELTA_RF_PA_GAIN;
                        pCalObject->Set(factorTypeS, portNum, levelNum, 0, 0, 0, 0, 0, 0, freqS, paCalFactors);
                        
                        UnsignedS RDversion = RFDIAG.GetRFSystemVersion();
                        
                        if (RDversion != 6 && !calAllPorts)
                        {
                        pCalObject->Set(factorTypeS, portNum+16, levelNum, 0, 0, 0, 0, 0, 0, freqS, paCalFactors);  //Duplicate CFs for other leg of switch
                            if(Trace) cout << "* Calfactors duplicated for ports " << portNum << " " << portNum+16 << " level " << levelNum << "and Freq " << freqS << "\n";
                        }
                        
                    } // for( freqIndex = 0; ...
                  
                } // for( levelIndex ...

            } // for( UnsignedS genOpt ...

        } // for( UnsignedS toneModeIndex ...
        
        // Busy Indicator when in Fails Only mode
        cout << "\n"; //Start new line of Busy Indicator when in Fails Only mode
        RF.Terminate(srcPins);
    } // end for (calListIter
    
    //------
    // PLOT
    //------
    PlotFileName = "REDDRAGON_Port_RF_CalScaSrc_Delta_PA_Out_L" + selectedLevel.GetText() + "_F" + selectedFreq.GetText() ;
    PlotFileName += "_P";

    PlotTitle = "REDDRAGON Port RF Cal Sca Src Delta PA Level" 
        + ( selectedLevel==0 ? IntS(1).GetText() : selectedLevel.GetText() ) 
        + " Freq" 
        + ( selectedFreq==0 ? IntS(1).GetText() : selectedFreq.GetText() ) ;

    StringS TesterNameS = getenv("LTX_TESTER");
    plotFloatS2DArray(gplotDeltaPAS2D, gplotDeltaPAWidth, gplotDeltaPALength, gplotDeltaPAEmptyVal,
                      PlotFileName,                            // plotFileName,
                      PlotTitle,                               // plotTitle,
                      StringS("PA Code"),                     // XLabel,
                      StringS("Delta PA Cal Factor (dB)"),    // YLabel,
                      TesterNameS,                             // Series Description
                      StringS("RF_"),                          // SeriesPrefix,
                      true, 0, gplotDeltaPASuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot

    // Save Calfactors
    pCalObject->Save(false);
    
    // Close the CSV Characterization file
    pcsvFile->Close();

    if(Trace) cout  << "SourceCalDeltaDigPot(...) END" << endl;
    return;
} // SourceCalDeltaDigPot


//-------------------------------------------------------------------------------------------------
FloatS getSrcPathNomGain(RFSrcPathS srcPath, FloatS freqS, RFSetupModeS rfToneSetup,  UnsignedS genOptS)
{
    FloatS nomGainS = 0;
    int pathIndex = (int)srcPath;
    int freqIndex = 0;

    if(Trace) cout  << "getSrcPathNomGain( " << srcPath << ", " << freqS << ");" << endl;

    const int numFreqs = 14;

    // array of gains, row 0 is freqs, row 1 to 4 are path gains
    double pathGains[5][numFreqs] =
    {
        // Lowest frequency extended to 10MHz to support Ops 
  
  { 0.009999e9,0.1e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,   8.0e9,   8.5e9,   9.0e9,  10.0e9, 11.0e9 }, // freq
        // Updated gain tables from new bricks, 9,10,11GHz are unknowns, so hold with known 8.5GHz vals
        { 30.0, 41.7,  39.1,   35.6,   33.2,   29.3,   25.0,   22.6,   19.2,    14.5,     6.2,     4.2,   -7.2,   -24.2  }, // path1
        { 18.0, 25.5,  21.3,   18.1,   16.3,   12.0,    7.9,    5.5,    3.0,    -1.2,    -8.2,    -10.2,  -21.2,  -38.2  }, // path2
        { 18.0, 24.5,  21.3,   18.4,   16.2,   12.7,    7.8,    5.4,    2.0,    -1.0,    -8.6,    -10.6,  -21.6,  -38.6  }, // path3
        { 5.0,  6.8,   3.4,    0.9,    -1.5,   -4.8,   -9.0,  -11.3,  -14.2,   -19.5,   -23.0,   -25.0,  -36.0,   -50.0  }, // path4
                                                                                        
/*
        // Emperical Gains from first articles
        { 30.0, 41.7,  39.1,   35.6,   33.2,   29.3,   25.0,   22.6,   17.6,   11.2,   1.2,    -10.4  }, // path1
        { 18.0, 25.5,  21.3,   18.1,   16.3,   12.0,   7.9,    5.5,    1.5,    -4.0,   -12.0,  -20.3  }, // path2
        { 18.0, 24.5,  21.3,   18.4,   16.2,  12.7,   7.8,    5.4,    1.5,    -5.0,   -13.6,  -21.9  }, // path3
        { 5.0,  6.8,   3.4,    0.9,    -1.5,   -4.8,   -9.51,  -11.3,  -14.6,  -20.4,  -28.1,  -31.7  }, // path4
*/
/* Design Gains from Functional Spec
        {          38.79, 35.00,  30.78,  26.56,  22.35,  18.13,  13.92,  9.70,   5.48,   1.27,   -2.95  }, // path1
        {          23.39, 19.93,  16.09,  12.25,  8.41,   4.56,   0.72,   -3.12,  -6.97,  -10.81, -14.65 }, // path2
        {          22.19, 18.70,  14.81,  10.93,  7.05,   3.16,   -0.72,  -4.60,  -8.48,  -12.37, -16.25 }, // path3
        {          6.79,  3.63,   -0.12,  -3.39,  -6.90,  -10.41, -13.91, -17.42, -20.93, -24.44, -27.95 }, // path4
*/
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < numFreqs; freqIndex++ )
    {
        if(freqS > pathGains[0][freqIndex - 1] && freqS <= pathGains[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING: getSrcPathNomGain frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = pathGains[0][freqIndex - 1];
    double hiFreq = pathGains[0][freqIndex];
    double loGain = pathGains[pathIndex][freqIndex - 1];
    double hiGain = pathGains[pathIndex][freqIndex];
    double nomGain = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    nomGain = floor(nomGain); // DLIA ACC IMPROVE - round down gain to the next integer value
    nomGainS = nomGain;

    // Nominal Gain is 5dB less for 2Tone Mode and GenOption 2 SPR179230
    if( rfToneSetup==RF_SOURCE_2TONE && genOptS > 1)
    {
        nomGainS -= 5.0;
    }

    return nomGainS;
} // getSrcPathNomGain


//-------------------------------------------------------------------------------------------------
FloatS getSrcPathNomLevelOut( RFSrcPathS srcPath, FloatS freqS)
{
    FloatS nomPSatS = 0;
    FloatS nomLevelOutS = 0;
    int pathIndex = (int)srcPath;
    int freqIndex = 0;

    if(Trace) cout  << "getSrcPathNomLevelOut( " << srcPath << ", " << freqS << ");" << endl;

    const int numFreqs = 12;
    // array of gains, row 0 is freqs, row 1 to 4 are path gains
    double nomPSats[5][numFreqs] =
    {
// Lowest frequency extended to 10MHz to support Ops 
        { 0.009999e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9, 11.0e9 }, // freq
        // Design PSat from Functional Spec
        { 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 15.43, 14.57, 13.91, 13.15, 12.15}, // path1
        { 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 15.12, 11.97,  8.81,  8.65, 7.65 }, // path2
        { 20.68, 19.99, 19.23, 18.47, 17.14, 16.95, 16.19, 13.65, 10.45,  7.25,  7.05, 6.05 }, // path3
        { 20.32, 17.78, 14.95, 12.13,  9.30,  6.48,  3.65,  0.83, -2.00, -4.83, -5.65, -6.65}, // path4
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < numFreqs; freqIndex++ )
    {
        if(freqS > nomPSats[0][freqIndex - 1] && freqS <= nomPSats[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING: getSrcPathNomLevelOut frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = nomPSats[0][freqIndex - 1];
    double hiFreq = nomPSats[0][freqIndex];
    double loPSat = nomPSats[pathIndex][freqIndex - 1];
    double hiPSat = nomPSats[pathIndex][freqIndex];
    double nomPSat = ((freqS - loFreq) / (hiFreq - loFreq) * (hiPSat - loPSat)) + loPSat;
    nomPSat = floor( nomPSat); // DLIA ACC IMPROVE - round down to integer
    nomPSatS = nomPSat;

    nomLevelOutS =  nomPSatS - 10.0; // 10dB lower than PSat - Cal Path Gain Absolute at this level

    if (freqS<600e6)
        nomLevelOutS -= 5.0;  //Backoff lower freqs, Psat or gains are wrong

    return nomLevelOutS;
} // getSrcPathNomLevelOut


//-------------------------------------------------------------------------------------------------
void getCalSrcPathInOutLevels( /*in args*/ RFSrcPathS calPathS, FloatS freqS, RFSetupModeS toneModeS,  UnsignedS genOptS, FloatS levelBelowNomS,
                           /*return args*/ FloatS& calPathExpGainS, FloatS& calPathGenLevelInS, FloatS& calPathSrcLevelOutS)
{
    // determine gen level and output used to calibrate Path Gain

    // Psat - 10dBm level
    FloatS nomPathLevelOutS = getSrcPathNomLevelOut(calPathS, freqS); // Psat-10dBm 
    TRACE_VAR(nomPathLevelOutS)

    // Cal Out level based on levelBelowNom
    calPathSrcLevelOutS = nomPathLevelOutS - levelBelowNomS;
    TRACE_VAR(levelBelowNomS)
    TRACE_VAR(calPathSrcLevelOutS)

    calPathExpGainS = getSrcPathNomGain(calPathS, freqS, toneModeS, genOptS); 
    TRACE_VAR(calPathExpGainS)

    // Cal Gen Level
    calPathGenLevelInS = calPathSrcLevelOutS - calPathExpGainS;
    TRACE_VAR(calPathGenLevelInS)

    // Keep Cal Gen Level to +15dBm or less
    if( calPathGenLevelInS > MAX_GEN_LEVEL-3.0) // 18.0 -3.0 = +15.0
    {
        // reduce the source level by the amount the generator would be over +15dBm
        calPathGenLevelInS = +15.0;
        calPathSrcLevelOutS = calPathGenLevelInS + calPathExpGainS;
    }
    TRACE_VAR(calPathSrcLevelOutS)
    TRACE_VAR(calPathGenLevelInS)

    return;

} // getSrcPathGenLevel


//-------------------------------------------------------------------------------------------------
RFSrcPathS getDSASrcPath( int dsa)
{
    RFSrcPathS srcPath = RF_SRC_PATH_1;
    switch( dsa) // RF_MUXMOD_DSA_IN, RF_MUXMOD_DSA_OUT, RF_PORTMOD_DSA_IN or RF_PORTMOD_DSA_OUT
    {
    case RF_MUXMOD_DSA_IN:
        srcPath = RF_SRC_PATH_1;
        break;
    case RF_MUXMOD_DSA_OUT:
        srcPath = RF_SRC_PATH_3;
        break;
    case RF_PORTMOD_DSA_IN:
        srcPath = RF_SRC_PATH_2; //CV: was PATH_4 using DIG_PORT_PAIR; JPK: was PATH_1
        break;
    case RF_PORTMOD_DSA_OUT:
        srcPath = RF_SRC_PATH_1;
        break;
    default:
        srcPath = RF_SRC_PATH_1;
        break;
    }
    return srcPath;
} // getDSASrcPath

//-------------------------------------------------------------------------------------------------
FloatS getMsrIncidentPathNomGain( RFRcvPathS msrPath, FloatS freqS)
{
    FloatS incNomGainS = 0.0;
    int pathIndex = (int)( msrPath - RF_RCV_PATH_6) + 1;
    int freqIndex = 0;

    // array of gains, row 0 is freqs, row 1 and 2 are incident recieve path gains
    // #define _PATH_6_ RF_RCV_PATH_6 /* INCIDENT, Port LNA = TERM, RF LNA =  ON, Reflect Path Gain   */
    // #define _PATH_7_ RF_RCV_PATH_7 /* INCIDENT, Port LNA = TERM, RF LNA = OFF, Reflect Path Bypass */
    const int numFreqs = 12;
    double pathGains[5][numFreqs] =
    {
// Lowest frequency extended to 10MHz to support Ops 
        { 0.009999e9, 1.0e9, 2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9,  8.0e9,  9.0e9,  10.0e9, 11.0e9 }, // freq
        // Functional Spec Gains 
        { 34.0,  32.0,  30.4,   28.7,   27.0,   25.4,   23.7,   22.1,   20.4,   18.8,   17.1, 16.1   }, // ReflectPathGain
        { 17.0,  15.7,  14.4,   13.1,   11.7,   10.4,    9.1,    7.8,    6.5,    5.1,    3.8,  2.8   }, // ReflectPathBypass 
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < numFreqs; freqIndex++ )
    {
        if(freqS > pathGains[0][freqIndex - 1] && freqS <= pathGains[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING: getMsrIncidentPathNomGain frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = pathGains[0][freqIndex - 1];
    double hiFreq = pathGains[0][freqIndex];
    double loGain = pathGains[pathIndex][freqIndex - 1];
    double hiGain = pathGains[pathIndex][freqIndex];
    incNomGainS = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    
    return incNomGainS;
} // getMsrPathIncidentNomGain

FloatS getMsrPathNomGain( RFRcvPathS msrPath, FloatS freqS)
{
    FloatS incNomGainS = 0.0;
    int pathIndex = (int)( msrPath) ;
    int freqIndex = 0;
    const int numPaths = 4;
 
    const int numFreqs = 19;
 
    if(pathIndex > numPaths)
    {
        std::cout<<"getMsrPathNomGain::ERROR->Invalid measure path!"<<std::endl;
        return(0.0);
    }
    
    double pathGains[numPaths+1][numFreqs] =
    {

//OBSERVED DATA                                                                                                 
        { 0.009999e9, 0.025e9, 0.05e9, 0.1e9, 0.2e9, 0.4e9, 0.5999e9, 0.60e9, 1.0e9,  2.0e9,  3.0e9,  4.0e9,  5.0e9,  6.0e9,  7.0e9, 8.0e9, 9.0e9,  10.0e9, 11.0e9  }, // freq 
                                                                                                                                                                                                      
//        {       30.0,   44.0,     43.5,   56.7,  53.8,   50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  39.3,  37.3,    35.5  }, // path1 Scalar1
        {       37.4,   44.9,   47.9,   49.8,  50.3,  49.5,   48.9,   56.7,   53.8,   50.9,   50.5,   48.1,   45.8,   45.4,   41.5,  39.3,  37.3,    35.5, 34.5  }, // path1 Scalar1
        {       25.2,   31.6,   32.6,   33.2,  32.7,  31.3,   31.2,   39.0,   37.0,   34.0,   33.0,   31.0,   29.5,   28.5,   25.5,  23.5,  21.5,    19.5, 18.5  }, // path2 Scalar2
        {       24.8,   30.4,   31.8,   33.1,  33.6,  31.5,   31.0,   40.0,   38.0,   35.0,   34.0,   32.0,   30.5,   29.5,   26.5,  24.5,  22.5,    20.5, 19.5  }, // path3 Scalar3
        {       13.0,   18.2,   17.7,   16.6,  14.7,  13.5,   13.6,   21.5,   18.8,   16.7,   15.8,   14.5,   12.8,   11.5,    9.2,   8.6,   7.4,     6.5, 5.5  }, // path4 Scalar4
//        {       17.5,   28.0,     26.5,   39.0,  37.0,   34.0,   33.0,   31.0,   29.5,   28.5,   25.5,  23.5,  21.5,    19.5  }, // path2 Scalar2
//        {       17.5,   28.8,     26.0,   40.0,  38.0,   35.0,   34.0,   32.0,   30.5,   29.5,   26.5,  24.5,  22.5,    20.5  }, // path3 Scalar3
//      {       27.0,   27.0,     27.0,   27.0,  25.0,   23.0,   22.0,   20.0,   19.0,   18.0,   16.0,  15.0,  13.0,    12.0  } // path4 Scalar4
//        {        6.0,   11.0,      8.5,   21.5,  18.8,   16.7,   15.8,   14.5,   12.8,   11.5,    9.2,   8.6,   7.4,     6.5  }, // path4 Scalar4

        //{ 59.0,  57.0,  55.0,   53.0,   51.0,   49.0,    47.0,   45.0,   43.0,   41.0,   39.0  },
        //{ 43.0,  41.0,  39.0,   37.0,   36.0,   34.0,    32.0,   31.0,   29.0,   27.0,   25.0  },  
        //{ 43.0,  41.0,  39.0,   37.0,   36.0,   34.0,    32.0,   31.0,   29.0,   27.0,   25.0  },  
        //{ 27.0,  25.0,  23.0,   22.0,   20.0,   19.0,    18.0,   16.0,   15.0,   13.0,   12.0  } 
    };

    // find freqIndex that is greater than the freq of interest
    bool found = false;
    for( freqIndex = 1; freqIndex < numFreqs; freqIndex++ )
    {
        if(freqS > pathGains[0][freqIndex - 1] && freqS <= pathGains[0][freqIndex])
        {
            found = true;
            break;
        }
    }

    // Warn if freq is out of range
    if(!found)
    {
        DLOG_MESSAGE(1, "WARNING: getMsrPathNomGain frequency is out of range")
    }

    // calculate the gain between freqIndex and FreqIndex-1 for path
    double loFreq = pathGains[0][freqIndex - 1];
    double hiFreq = pathGains[0][freqIndex];
    double loGain = pathGains[pathIndex][freqIndex - 1];
    double hiGain = pathGains[pathIndex][freqIndex];
    incNomGainS = ((freqS - loFreq) / (hiFreq - loFreq) * (hiGain - loGain)) + loGain;
    
    incNomGainS += 4.0; //+4.0 due to hotter than nominal bricks
    
    return incNomGainS;
} // getMsrPathIncidentNomGain

//-------------------------------------------------------------------------------------------------
FloatM1D getSrcPathGainCalfactors(  PinML srcPorts, RFSrcPathS srcPath, UnsignedS ToneMode, UnsignedS GenOpt, UnsignedS levelS, FloatS freqS)
{
    int numPins = srcPorts.GetNumPins();
    FloatM1D GainCalFactor( numPins,0.0);

    int numSrcPorts = srcPorts.GetNumPins();

      for( int portIndex = 0; portIndex < numSrcPorts; ++portIndex)
   {
	   FloatM calFactorM;
       RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN;
       int portNum = getChanFromPinM(srcPorts[portIndex]);
       double* cf = pCalObject->Get( factorTypeS, portNum,srcPath, ToneMode, GenOpt, 1, 0, 0, 0, freqS);
       if( cf!=NULL) 
       {
            calFactorM = cf[0]; 
       }

	   GainCalFactor.SetValue( portIndex, calFactorM);
   }

    return GainCalFactor;
} // getSrcPathGainCalfactors


//-------------------------------------------------------------------------------------------------
// Note: There are no callers to this function
FloatS1D getSrcPathLevels(RFSrcPathS srcPath)
{
    FloatS1D nomLevelsS;
    int pathIndex = ((int)srcPath) - 1;

    // path levels
    FloatS1D path1Levels(1, 10.0);
    FloatS1D path2Levels(1,  5.0);
    FloatS1D path3Levels(1,  4.0);
    FloatS1D path4Levels(1, -7.0);

    // array of path levels
    FloatS1D  levels[4];
    levels[0] = path1Levels;
    levels[1] = path2Levels;
    levels[2] = path3Levels;
    levels[3] = path4Levels;

    nomLevelsS = levels[pathIndex];

    return nomLevelsS;
} // getSrcPathLevels


//-------------------------------------------------------------------------------------------------
BoolS  ZeroDeltaCalfactors()
{
    cout << "ZeroDeltaCalfactors() --- ENTER" << endl;

    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN;
    double dsaCalFactors[128];

    for( int port = 1; port <= 32; port++ ) 
    {
        for( int dsa = 1; dsa <= 5; dsa++ ) 
        {
            for( int input = 0; input <= 2; input++ ) 
            {
                int maxsize = (dsa==5 ? 256 : 128);
                for( int code = 0; code < maxsize; code++ )
                {
                    if(dsa == 5) // dsa5 is the PA ... default values are 0
                    {
                        dsaCalFactors[code] = 0.0;
                    }
                    else
                    {
                        dsaCalFactors[code] = -0.25 * code;
                    }
                }
                pCalObject->Set(factorTypeS, port, dsa, input, 0, 0, 0, 0, 0, 600e6, dsaCalFactors);
            }
        }
    }
    pCalObject->Save(false);

    if(Trace) cout << "ZeroDeltaCalfactors() --- END" << endl;

    return true;
} // ZeroDeltaCalfactors


//-------------------------------------------------------------------------------------------------
// Prerequisites:
// 1) Initialize set to SERIAL
// 2) LoadboardOpen
void SourceCalDeltaGainGen(
   UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
   FloatS              levelBelowNom,      // move all CalVrf Levels down by this amount
   BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
   FloatS              lbDelay,            // Delay in seconds after loadboard connection
   BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
   BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
   FloatS              meterDelay,         // Before Measurement
   UnsignedS           selectedMeterType,  // 1 = PowerMeter, 2 = Digitizer, 3 = Detector
   UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
   UnsignedS           selectedFreq,       // 0=All from FFF
   FloatS              nomTolS,            // Test Tolerance: Hilim = 0.0+Tol, LoLim = 0.0-Tol
   BoolS               expandDlog,         // Expand the data log
   BoolS               enablePlot,         // True=Plot levels or selected level
   BoolS               DoDDC               // True = for Digitizer measurements use DDC vs NonDDC (False) 
   )
{
    if(Trace) cout  << "\nSourceCalGain( " << selectedGenOpt << ", "  << levelBelowNom << ", "  << useALB << ", "
           << lbDelay << ", "  << loop << ", "  << usePushBut << ", "  << meterDelay << ", "  << selectedMeterType << ", "  << meterAvgN << ", "
           << ", "  << selectedFreq << ", "  << ", "  << nomTolS << ", "  << expandDlog << ", "  << enablePlot << ") ENTER " << endl;

    BoolS adjActive = false;
    RFFunctionsMeterS   meterType;
    switch( selectedMeterType )
    {
    case 1:
        meterType = RF_LB_MTR;
        break;
    case 2:
        meterType = RF_DIG;
        break;
    case 3:
        meterType = RF_DET;
        break;
    default:
        meterType = RF_LB_MTR;
        break;
    }
    RFSetupModeS RFSetup;
    StringS commentString;
    int pinIndex;
    PinML srcPins;
    PinML adjPins;
    PinML srcPlusAdjPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    double pathNomGain;
    RFCalPortFreqList *pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    double gen_disable_freq = 200.0e6;

    // Setup and Open a CSV characterization file
    pcsvFile->Open( "/tmp/RD_Cal_dGenLevel_Characterization_Data.csv"); 
    pcsvFile->Clear();


    // Use DCV datalogger Base TestIDs

    // Turn off the 6-8 GHz source in the RAVENAutoLoadBoard
    IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();

    // Test title
    pDatalogger->useRegistry(REDDRAGONCalRegistry);
    DLOG_TITLE("REDDRAGONCalScalarSource_dGen");
    DLOG_MESSAGE(1, "Non-DDC");

    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";

    //-------------------------------------------
    // Clear the plot array for the next calPath
    //-------------------------------------------
    for( int iw = 0; iw < gplotGenGainWidth; iw++ )
    {
        for( int il = 0; il < gplotGenGainLength; il++ )
        {
            gplotGenGainS2D[iw][il] = gplotGenGainEmptyVal;
        }
    }
    UnsignedS plotPathS = 0;
    UnsignedS plotToneModeS = 0;
    UnsignedS plotGenOptS = 0;

    // plot arrays
    ArrayOfDeltaGenS2D[0] = gplotDeltaGenPath1S2D;
    ArrayOfDeltaGenS2D[1] = gplotDeltaGenPath2S2D;
    ArrayOfDeltaGenS2D[2] = gplotDeltaGenPath3S2D;
    ArrayOfDeltaGenS2D[3] = gplotDeltaGenPath4S2D;

    // Clear the plot array for the next path
    for( int ip = 0; ip<4; ip++)
    {
        for( int iw = 0; iw < gplotDeltaGenWidth; iw++ )
        {
            for( int il = 0; il < gplotDeltaGenLength; il++ )
            {
                ArrayOfDeltaGenS2D[ip][iw][il] = gplotDeltaGenEmptyVal;
            }
        }
    }

    //-----------------
    // GET PORT LIST
    //-----------------
 
    pCalList = pCalObject->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(REDDRAGONFunctions::MapFFFRemoveAboveMaxSourceFreq));
    UnsignedS numPinSets = pCalList->size();
    if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;

    IntS numPlotFreqsS = 0;

    //-----------------
    // LOOP PORTLIST
    //-----------------

    bool isFirstPin[2] = {true,true} ;  //brick
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter )
    {
        TestFreqPortStructure calStruct = (*calListIter);

        // Pins
        srcPins = calStruct.Ports;          // should only contain 1 pin in SERIAL moce
        numPins = srcPins.GetNumPins();     // should be 1
        if(numPins > 1)
        {
            cout << "\nInternal Error: More than 1 pin, must not be in SERIAL mode\n" << endl;
        }
        adjPins = calStruct.AdjacentPorts;
        srcPlusAdjPins = srcPins;
        
        
        // Skip non-1st pin when selectedPortNum<1 or skip non-selected pins if selectedPortNum>=1
        PinM srcPin1 = srcPins[0];
        IntS Port1NumI = IntS(getChanFromPinM(srcPin1));
        bool isEvenBrick = Port1NumI % 2 ==0;

        unsigned brickIdx = isEvenBrick? 2 : 1;
        brickIdx -= 1;  //0 based

        TRACE_VAR(srcPin1)
        TRACE_VAR(Port1NumI)
        TRACE_VAR(brickIdx)        

        if(!isFirstPin[brickIdx])
        {
            TRACE_COUT << "Skipping nonFirstPin " << Port1NumI << endl;
            continue;
        }

        if( !REDDRAGONBase::isPortSelected(Port1NumI) ) {
            cout << "Port " << Port1NumI << " not selected, skipping." << endl;
            continue;
        }

        //------------------------
        // Connect to Source Pins
        //------------------------
        BoolS  isCon = SourceConnect(
           srcPlusAdjPins,  //srcPins
           useALB,    // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
           lbDelay,   // Delay in seconds after loadboard connection
           loop,      // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
           usePushBut, // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
           meterType // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
           );

        //----------
        // LOOP Path
        //----------

        RFSrcPathS maxSrcPath = RF_SRC_PATH_4;
        //for( RFSrcPathS srcPath = RF_SRC_PATH_1; srcPath <= maxSrcPath; srcPath = (RFSrcPathS)((int)(srcPath) + 1) ) //RF_SRC_PATH_UNKNOWN=All, RF_SRC_PATH_1..19
        RFSrcPathS srcPath = RF_SRC_PATH_4;  
        {
            UnsignedS srcPathS = (UnsignedS)((unsigned)srcPath);

            //---------------
            // LOOP Tone Mode
            //---------------
            RFSetupModeS toneModesS[2];
            toneModesS[0] = RF_SOURCE_CW;
            toneModesS[1] = RF_SOURCE_2TONE;
            StringS toneModeStrings[2];
            toneModeStrings[0] = "1Tone";
            toneModeStrings[1] = "2Tone";
            //for( UnsignedS toneModeIndex = 0; toneModeIndex < 2; ++toneModeIndex )
            UnsignedS toneModeIndex = 0; 
            {
                int toneModeNum = toneModeIndex + 1;
                RFSetupModeS toneModeS =  toneModesS[toneModeIndex];

                //----------------
                // LOOP GenOptions
                //----------------

                UnsignedS numGenOpt = RFDIAG.GetNumGeneratorOptions();

                //For a dual brick system we want to calibrate each brick's primary generator to limit extra mux losses
                if (RFDIAG.GetNumBricks() == 2)
                    numGenOpt = 1;

                for( UnsignedS genOptS = 1; genOptS <= numGenOpt; ++genOptS )
                {
                    unsigned int genOptNum = genOptS;
                    unsigned int genOptIndex = genOptS - 1;
                
                    //key Tone=2, GenOpt=1 is currently needed for the driver
                    //skip this if only 1 generator in the system
                    if( (numGenOpt == 1) && (toneModeS==RF_SOURCE_2TONE) && (genOptS==1) )
                    {
                        TRACE_COUT << "Skipping Invalid Cal Condition: (toneModeS==RF_SOURCE_2TONE) && (genOptS==1) " << endl;
                        continue;
                    }

                    BoolS isSelectedGenOpt = (selectedGenOpt == genOptS);
                    if((selectedGenOpt != 0) && !isSelectedGenOpt)
                    {
                        cout << "WARNING: Skipping non-selected genOptS " << genOptS << endl;
                        continue;
                    }

                    plotGenOptS = genOptS;

                    //------------------------
                    // Define the Source Setup
                    //------------------------
                    BoolS isDef = SourceDefineSetup(
                       srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                       adjActive, // True=Active False=Disabled
                       toneModeS,  // RF_SOURCE_CW, RF_SOURCE_2TONE needed for DefineSetup and GetPortList
                       genOptS,    // 1 to RFDIAG.GetNumGeneratorOptions() RFGeneratorS genID=RFDIAG.GetGeneratorID(srcPort, RF_TONE_1/2)
                       meterType  // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                       );

                        //-----------------
                        // LOOP FREQUENCIES
                        //-----------------

                        int numFreqs = calStruct.FrequencyList.GetSize();
                        numPlotFreqsS = numFreqs;
                        FloatS1D actualSrcPathGainS1D(numFreqs);
                        for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
                        {
                            UnsignedS freqNum = freqIndex + 1;
                            FloatM freqM = calStruct.FrequencyList[freqIndex];
                            FloatS freqS = freqM[SITE_1];
                            FloatS srcFreq = freqS;
                            
                            //The source path needs to be adjusted based on freq so Pmeter can make valid reading
                            if (srcFreq>=7.0e9)
                                srcPath = RF_SRC_PATH_3;  
                            else
                                srcPath = RF_SRC_PATH_4;
                            
                            // Skip Frequencies non-selected frequencies
                            if((selectedFreq != 0) && (selectedFreq != freqNum))
                            {
                                cout << "WARNING: Skipping non-selected Freq Num " << freqNum + 1 << endl;
                                continue;
                            }

                            IntS freqMHzNumS = static_cast<unsigned int>(static_cast<int>(freqS / 1.0e6));
                            if(freqMHzNumS < 1)
                            {
                                freqMHzNumS = 1;
                            }
                            unsigned int freqMHzNum = freqMHzNumS;
                            unsigned int freqMHzIndex = static_cast<unsigned int>(static_cast<int>(freqS / 1.0e6)) - 1;

                            // Nominal Output level ( Psat-10)
                            FloatS1D srcGainS1D;
                            FloatS nomPathLevelOutS;
                            FloatS expGainS;
                            FloatS unusedExpGenLevel;

                            TRACE_COUT << "getCalSrcPathInOutLevels( in args " << srcPath << ", " << freqS << ", " << toneModeS << ", " << genOptS << ", " << levelBelowNom << ", return args expGainS, unusedExpGenLevel, nomPathLevelOutS);" <<endl;
                            getCalSrcPathInOutLevels( /*in args*/ srcPath, freqS, toneModeS,  genOptS, levelBelowNom, /*return args*/expGainS, unusedExpGenLevel, nomPathLevelOutS);

                            //FloatS nomPathLevelOutS = getSrcPathNomLevelOut(srcPath, freqS) - levelBelowNom;   // Psat - 10dBm - levelBelowNom(default=0.0)
                            TRACE_VAR(nomPathLevelOutS)
        
                            // Expected Path Gain
                            //FloatS nomSrcPathGainS = getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);
                            //FloatS expGainS = nomSrcPathGainS;
                            TRACE_VAR(expGainS)
                            FloatS nomSrcPathGainS = expGainS;

                            // gen level for output at Psat - 1dBm
                            //FloatS genPsatMinus1S = (nomPathLevelOutS + 9.0) - nomSrcPathGainS;
                            FloatS genPsatMinus1S = (nomPathLevelOutS + 9.0) - nomSrcPathGainS;
                            TRACE_VAR(genPsatMinus1S)

                            FloatS startGenLevel = -20.0;  //Shift to -20dBm as power sensor gets unreliable much lower and more importantly the gens are flat out here
                            TRACE_VAR(startGenLevel)

//Mpved to /vobs/idrivers/support_lib/reddragon_support/idriver/RedDragonSupport.h
//#define MAX_GEN_LEVEL 18.0 
//#define MIN_GEN_LEVEL -120.0
//#define LEVEL_KEY(gLvl) int(gLvl+121.0)

                            FloatS maxGenLevel = MAX_GEN_LEVEL;
                            TRACE_VAR(maxGenLevel)

                            FloatS stopGenLevel = genPsatMinus1S;
                            TRACE_VAR(stopGenLevel)

                            // don't let stop level go above the max level
                            if(stopGenLevel>maxGenLevel)
                            {
                                stopGenLevel = maxGenLevel;
                            }

                            FloatS minGenLevel = MIN_GEN_LEVEL;
                            TRACE_VAR(minGenLevel)
                            
                            
                            
                            //----------------------
                            // GenLevel loop
                            //----------------------

                            // array of gains for all levels
                            unsigned int levelKeySize = maxGenLevel - minGenLevel +1 + 1; // 139
                            #define DUMMY_GAIN 999.0
                            FloatS1D dummyGainS1D( numPins,DUMMY_GAIN);
                            ArrayOfFloatS1D ArrayOfS1DLevelGain( levelKeySize, dummyGainS1D);

                            for( double genLevel = startGenLevel; genLevel <= stopGenLevel; genLevel = genLevel + 1.0 )
                            {
                                FloatS genLevelS = genLevel;

                                // source level based on the gen level
                                FloatS srcLevelS = genLevel + nomSrcPathGainS;
                                TRACE_VAR(srcLevelS)

                                // use nominal calfactors are to be used
                                RFNominalCalFactorS nomCalFac = RF_NOMINAL_CAL_FACTOR_ALL;

                                //-------------------------
                                // Measure Source Path Gain
                                //-------------------------

                                RFToneS rfTone = RF_TONE_1;
                                TRACE_VAR(toneModeS)
                                TRACE_VAR(genOptS)
                                TRACE_VAR(rfTone)

                                //Add averaging based on expected sig level to power sensor
                                UnsignedS meterAvgs = meterAvgN;

                                srcGainS1D = SourceMeasureGain(
                                   srcPlusAdjPins,     // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                   rfTone,      // RF_TONE_1 or RF_TONE_2
                                   srcPath,     // RF_SRC_PATH_1..19
                                   srcLevelS,   // dBm: Source Output Level
                                   srcFreq,     // Hertz
                                   -1,           //MDsaInCode,     // Mux DSA Input Code: 0..N, -1 Not Applicable
                                   false,       //MGnEn,          // Mux Gain: True=Thru, False=Gain
                                   -1,           //MDsaOutCode,    // Mux DSA Output Code: 0..N, -1 Not Applicable
                                   -1,           //PDsaInCode,     // Port DSA Input Code: 0..N, -1 Not Applicable
                                   false,       //PGnEn,          // Mux Gain: True=Thru, False=Gain
                                   -1,           //PPADigPotCode,  // Port PA Code: 127..255 0=NoChange
                                   -1,           //PDsaOutCode,    // Port DSA Output Code:  0..N
                                   meterDelay,  // Before Measurement
                                   meterType,   // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                   meterAvgs,   // Number of Digitizer or Detector readings averaged
                                   nomCalFac,   // RF_NOMINAL_CAL_FACTOR_NONE ...
                                   expGainS,     // Nominal or measured Gain Frequency at another level
                                   genOptS
                                   );
                                TRACE_VAR(srcGainS1D)
                                
                                if(IS_SIM)
                                {
                                    srcGainS1D.Resize(numPins, getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS));
                                }

                                ArrayOfS1DLevelGain[LEVEL_KEY(genLevel)] = srcGainS1D;
                                TRACE_COUT << "ArrayOfS1DLevelGain[LEVEL_KEY(" << genLevel << ")] = " << srcGainS1D << endl;

                                // Assign Gain values for outputs that are greater than Psat-1dBm genlevel (which are greater than the stopGenLevel)
                                if( (genLevel==stopGenLevel) && (stopGenLevel<maxGenLevel) )
                                {  
                                    // fill the remaining ArrayOfS1DLevelGain levels between stopGenLevel and maxGenLevel with the gain at the stopGenLevel
                                    for( double satGenLevel=stopGenLevel+1.0; satGenLevel<=maxGenLevel; satGenLevel = satGenLevel+1.0)
                                    {
                                        ArrayOfS1DLevelGain[LEVEL_KEY(satGenLevel)] = srcGainS1D;
                                        TRACE_COUT << "ArrayOfS1DLevelGain[LEVEL_KEY(" << satGenLevel << ")] = " << srcGainS1D << endl;
                                    }
                                }

                                //-----------------
                                // GET LIMITS
                                //-----------------

                                FloatS dlogTargetS = 0.0;
                                dlogTargetS = getSrcPathNomGain(srcPath, freqS, toneModeS, genOptS);

                                FloatS dlogLoLimS  = dlogTargetS - 15.0;
                                FloatS dlogHiLimS  = dlogTargetS + 15.0;
                                
                                // widen lower limit below 600MHz
                                if(freqS < 600e6)
                                {
                                    dlogLoLimS  = dlogTargetS - 2.5 * nomTolS;
                                }

                                //-----------------
                                // DATALOG Gain
                                //-----------------

                                // comment string
                                commentString = "ScaSrcGn P";
                                commentString += IntS(int(srcPath)).GetText()
                                   + " G" + genOptS.GetText()
                                   + " F" + IntS(freqIndex + 1).GetText() + StringS("=") + freqMHzNumS.GetText() + StringS("MHz")
                                   + " Psat-1=" + FloatS(nomPathLevelOutS + 9).GetText() + StringS("dBm ")
                                   + " OL=" + srcLevelS.GetText() + StringS("dBm ")
                                   + ( (srcLevelS > nomPathLevelOutS + 9) ? "*" : "")
                                   + " L" + IntS(LEVEL_KEY(genLevel)).GetText()
                                   + "=" + genLevelS.GetText() + StringS("dBm ");

                                // Test ID
                                testID = 0*1e8 + genOptIndex*1e7 + LEVEL_KEY(genLevel)*1e4 + freqMHzIndex;

                                // datalog and save calfactors
                                for( pinIndex = 0; pinIndex < numPins; pinIndex++ )
                                {
                                    // pin values
                                    PinM dlogPort = srcPins[pinIndex];
                                    int dlogPortNum = getChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
                                    double dlogValue = srcGainS1D[pinIndex];
                                    if(IS_SIM)
                                    {
                                        dlogValue = dlogTargetS;
                                    }
                                    // datalog
                                    // wide open limits above 8.5GHz
                                    if (freqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                                    {
                                        dlogTargetS = TR_NO_FLOAT;
                                        dlogLoLimS  = TR_NO_FLOAT;
                                        dlogHiLimS  = TR_NO_FLOAT;
                                    }                                                                        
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

                                    // show additional info in Factory Mode
                                    if(expandDlog == true || thisPass == false)
                                    {
                                        StringS dlogMessage =
                                            StringS("                                      Src Out Level      = ") + srcLevelS.GetText() + StringS(" dBm\n")
                                           + StringS("                                      Nom Path Gain      = ") + nomSrcPathGainS.GetText() + StringS(" dB\n")
                                           + StringS("                                      Exp Path Gain      = ") + expGainS.GetText() + StringS(" dB\n")
                                           + StringS("                                      Meas Path Gain     = ") + FloatS(srcGainS1D[pinIndex]).GetText() + StringS(" dBm");
                                        DLOG_MESSAGE(0, dlogMessage);
                                    }

                                    int levelKey = LEVEL_KEY(genLevel);
                                    int maxLevelKey = LEVEL_KEY(maxGenLevel);

                                    // collect the plot data
                                    int plotMHzNum = freqMHzNumS;
                                    if( ((selectedGenOpt==0 && genOptS==1) || isSelectedGenOpt)  )
                                    {
                                            // The array has 10000 possible plotMHzNum's so there will be a place for each possible frequency
                                            gplotGenGainS2D[0][plotMHzNum] = double(freqS);      // x-axis frequency
                                            gplotGenGainS2D[levelKey][plotMHzNum] = dlogValue;           // y-axis Path Gain factor
                                            gplotGenGainS2D[gplotGenGainWidth - 2][plotMHzNum] = double(dlogLoLimS);  // y-axis Lo Limit
                                            gplotGenGainS2D[gplotGenGainWidth - 1][plotMHzNum] = double(dlogHiLimS);  // y-axis hi limit
                                            TRACE_COUT << "GAINPLOTDATA: plotMHzNum=" << plotMHzNum << " freqS=" << " levelKey=" << levelKey << " dlogValue=" << dlogValue << " dlogLoLimS=" << dlogLoLimS << " dlogHiLimS=" << dlogHiLimS << endl;

                                            // if at the stopGenLevel and levelKey is < maxLevelKey fill the rest of the plots array with the same gain dlog value
                                            if( genLevel==stopGenLevel && levelKey<maxLevelKey)
                                            {
                                                for( int lKey=levelKey+1; lKey<=maxLevelKey; lKey++)
                                                {
                                                    gplotGenGainS2D[0][plotMHzNum] = double(freqS);      // x-axis frequency
                                                    gplotGenGainS2D[lKey][plotMHzNum] = dlogValue;           // y-axis Path Gain factor
                                                    gplotGenGainS2D[gplotGenGainWidth - 2][plotMHzNum] = double(dlogLoLimS);  // y-axis Lo Limit
                                                    gplotGenGainS2D[gplotGenGainWidth - 1][plotMHzNum] = double(dlogHiLimS);  // y-axis hi limit
                                                    TRACE_COUT << "GAINPLOTDATA: plotMHzNum=" << plotMHzNum << " freqS=" << " levelKey=" << lKey << " dlogValue=" << dlogValue << " dlogLoLimS=" << dlogLoLimS << " dlogHiLimS=" << dlogHiLimS << endl;
                                                }
                                            }
                                    }

                                    //----------------------
                                    // Characterization Data
                                    //----------------------

                                    // Set the Characterization Data
                                    // Note: There are calls to pcsvFile->SetNextHeadingData in SourceMeasureGain to get the Generator and Raw Power readings
                                    pcsvFile->SetNextHeadingData("dlogPortNum ", dlogPortNum);
                                    pcsvFile->SetNextHeadingData("genOptS ", genOptS);
                                    pcsvFile->SetNextHeadingData("freqNum ", freqNum);
                                    pcsvFile->SetNextHeadingData("freqS ", freqS);
                                    pcsvFile->SetNextHeadingData("nomPathLevelOutS ", nomPathLevelOutS);
                                    pcsvFile->SetNextHeadingData("levelBelowNom ", levelBelowNom);
                                    pcsvFile->SetNextHeadingData("levelKey ", levelKey);
                                    pcsvFile->SetNextHeadingData("genLevel ", genLevel);
                                    pcsvFile->SetNextHeadingData("srcLevelS ", srcLevelS);
                                    pcsvFile->SetNextHeadingData("Gain", dlogValue);
                                    pcsvFile->SetNextHeadingData("dlogTargetS", dlogTargetS);
                                    pcsvFile->SetNextHeadingData("dlogLoLimS", dlogLoLimS);
                                    pcsvFile->SetNextHeadingData("dlogHiLimS", dlogHiLimS);
                                    pcsvFile->SetNextHeadingData("testID", testID);

                                    // Write One row of Characterization Data to CSV file, Headings get written once
                                    pcsvFile->WriteHeadings();
                                    pcsvFile->WriteRowData();

                                } // for( pinIndex

                            } // for genLevel

                            //set generators to minimum level for next setup
                            RFDIAG.SetSource(srcPlusAdjPins, srcPath, -119.0, srcFreq, -119.0, srcFreq);

                            DLOG_MESSAGE(0, "\n");

                            //---------------------
                            // Calculate Calfactors
                            //---------------------
                            
                            // Fill in Calfactors for all levels including Levels > stopGenLevel(Psat-1) and less than startGenLevel

                            //----------
                            // Path Loop
                            //----------
                            for( RFSrcPathS calPath=RF_SRC_PATH_1; calPath<=RF_SRC_PATH_4; calPath = (RFSrcPathS)((int)(calPath)+1))
                            {
                                // determine gen level for output used to calibrate Gain Absolute
                                FloatS unusedNomSrcPathGainS;
                                FloatS genLevelCalGainAbsS;
                                FloatS unusedSrcOutLevelS;
                                TRACE_COUT << "getCalSrcPathInOutLevels( in args " << calPath << ", " << freqS << ", " << toneModeS << ", " << genOptS << ", " << levelBelowNom << ", return args unusedNomSrcPathGainS, unusedExpGenLevel, genLevelCalGainAbsS);" <<endl;
                                getCalSrcPathInOutLevels( /*in args*/ calPath, freqS, toneModeS,  genOptS, levelBelowNom, /*return args*/ unusedNomSrcPathGainS, genLevelCalGainAbsS, unusedSrcOutLevelS);

                                //FloatS nomPathLevelOutS = getSrcPathNomLeveDDClOut(calPath, freqS); // Psat-10dBm 
                                //TRACE_VAR(nomPathLevelOutS)

                                //FloatS nomSrcPathGainS = getSrcPathNomGain(calPath, freqS, toneModeS, genOptS); // at Psat-10dBm
                                //TRACE_VAR(nomSrcPathGainS)

                                //FloatS genLevelCalGainAbsS = nomPathLevelOutS - nomSrcPathGainS;
                                TRACE_VAR(genLevelCalGainAbsS)

                                // determine calfactors for each level for this calPath
                                int pathKey = int(calPath);
                                TRACE_VAR(pathKey)

                                //genOptNum is incorrect for Even Brick, adjust so that calfactors are saved correctly    
                                int genOptKey =isEvenBrick? (genOptNum==2?1:2) : genOptNum;
                                TRACE_VAR(isEvenBrick)
                                TRACE_VAR(genOptNum)    
                                TRACE_VAR(genOptKey)

                                TRACE_VAR(genPsatMinus1S)

                                //---------------
                                // Gen Level Loop
                                //---------------
                                
                                //Force the reference point to be within the Gen Calibration window
                                FloatS referenceGenLevel = genLevelCalGainAbsS;
                                if (genLevelCalGainAbsS < startGenLevel)
                                    referenceGenLevel = startGenLevel;

                                for(double genLevel = minGenLevel; genLevel<=maxGenLevel; genLevel = genLevel+1.0)
                                {
                                    TRACE_VAR(genLevel)

                                    int levelKey = LEVEL_KEY(genLevel);
                                    TRACE_VAR(levelKey)

                                    FloatS1D errorCalfactorS1D(numPins, 0.0);

                                    if( genLevel>=stopGenLevel)
                                    {
                                        // CF at Gain[stopGenLevel] - Gain[genLevelCalGainAbs]
                                        TRACE_COUT << "errorCalfactorS1D = ArrayOfS1DLevelGain[" << LEVEL_KEY(stopGenLevel) << "] - ArrayOfS1DLevelGain[" << LEVEL_KEY(genLevelCalGainAbsS) << "];" << endl;
                                        errorCalfactorS1D = ArrayOfS1DLevelGain[LEVEL_KEY(stopGenLevel)] - ArrayOfS1DLevelGain[LEVEL_KEY(referenceGenLevel)];
                                    }
                                    else if( genLevel>=startGenLevel)
                                    {
                                        // CF = Gain[genLevel] - Gain[genLevelCalGainAbs]
                                        TRACE_COUT << "errorCalfactorS1D = ArrayOfS1DLevelGain[" << LEVEL_KEY(genLevel) << "] - ArrayOfS1DLevelGain[" << LEVEL_KEY(genLevelCalGainAbsS) << "];" << endl;
                                        errorCalfactorS1D = ArrayOfS1DLevelGain[LEVEL_KEY(genLevel)] - ArrayOfS1DLevelGain[LEVEL_KEY(referenceGenLevel)];
                                    }
                                    else
                                    {
                                        // CF at Gain[startGenLevel] - Gain[genLevelCalGainAbs]
                                        TRACE_COUT << "errorCalfactorS1D = ArrayOfS1DLevelGain[" << LEVEL_KEY(startGenLevel) << "] - ArrayOfS1DLevelGain[" << LEVEL_KEY(genLevelCalGainAbsS) << "];" << endl;
                                        errorCalfactorS1D = ArrayOfS1DLevelGain[LEVEL_KEY(startGenLevel)]- ArrayOfS1DLevelGain[LEVEL_KEY(referenceGenLevel)];
                                    }
                                    TRACE_VAR(errorCalfactorS1D)

                                    //----------------------
                                    // Save Calfactor for Pin, levelKey, pathKey, errorCalfactorS1D[[pinIndex]
                                    //----------------------
                                    // LIMITS
                                    FloatS dlogTargetS = 0.0;
                                    FloatS dlogLoLimS  = dlogTargetS - nomTolS;
                                    FloatS dlogHiLimS  = dlogTargetS + nomTolS;

                                    // comment string
                                    commentString = "CF ScaSrc GenLvl dGain:  ";
                                    commentString += " F" + IntS(freqIndex + 1) + StringS("=") + freqMHzNumS.GetText() + StringS("MHz")
                                       + " P" + IntS(pathKey).GetText()
                                       + " G" + IntS(genOptKey).GetText()
                                       + " L" + IntS(levelKey).GetText()
                                       + " =" + FloatS(genLevel).GetText() + "dBm";

                                       if(genLevel==genLevelCalGainAbsS)
                                            commentString += " - AbsRef";
                                    

                                    // Test ID
                                    testID = pathKey*1e8 + genOptKey*1e7 + levelKey*1e4 + freqMHzIndex;

                                    // Datalog and save calfactors
                                    
                                    //---------
                                    // Pin Loop 
                                    //----------
                                    for( pinIndex = 0; pinIndex < numPins; pinIndex++ )
                                    {
                                        // pin values
                                        PinM dlogPort = srcPins[pinIndex];
                                        int dlogPortNum = getChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
                                        double dlogValue = errorCalfactorS1D[pinIndex];
                                        if((IS_SIM) || (freqS < gen_disable_freq)) // Set calfactor to 0 when frequency<200MHz to avoid wrong gen adjustments
                                        {
                                            dlogValue = 0.0;
                                        }
                                        // wide open limits above 8.5GHz
                                        if(freqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                                        {
                                            dlogTargetS = TR_NO_FLOAT;
                                            dlogLoLimS  = TR_NO_FLOAT;
                                            dlogHiLimS  = TR_NO_FLOAT;
                                        }
                                        // datalog
                                        bool thisPass = false;
                                        pDatalogger->DLog(testID,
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

                                        // Save Calfactor
                                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_SOURCE_DELTA_RF_GEN_GAIN;
                                        TRACE_COUT << "pCalObject->Set(" << factorTypeS << ", " << genOptKey << ", " << pathKey << ", " << levelKey << ", 0, 0, 0, 0, 0, " << freqS << ", " << &dlogValue << ");" << endl;
                                        pCalObject->Set(factorTypeS, genOptKey, pathKey, levelKey, 0, 0, 0, 0, 0, freqS, &dlogValue);

                                        //plot data
                                        int plotGenOptKey = 1; 
                                        if( selectedGenOpt == 2 )
                                        {
                                            plotGenOptKey = 2;
                                        }
                                        if( (genOptKey==plotGenOptKey) ) //&& levelKey>=startGenLevel && levelKey<=stopGenLevel ) // plot only the selectedGenOpt between start and stop levels
                                        {
                                            ArrayOfDeltaGenS2D[pathKey-1][0][levelKey] = levelKey-121; // gen level in dBm
                                            ArrayOfDeltaGenS2D[pathKey-1][freqNum][levelKey] = dlogValue;
                                            ArrayOfDeltaGenS2D[pathKey-1][numFreqs+1][levelKey] = double(dlogLoLimS);
                                            ArrayOfDeltaGenS2D[pathKey-1][numFreqs+2][levelKey] = double(dlogHiLimS);
                                            TRACE_COUT << "GEN_ERROR_PLOT_DATA: " << "pathKey-1=" << pathKey-1 << " levelKey=" << levelKey << " levelKey-121=" << levelKey-121 << " freqNum=" << freqNum << " dlogValue=" << dlogValue << " dlogLoLimS=" << dlogLoLimS << " dlogHiLimS=" << dlogHiLimS << endl;
                                             
                                        } // if genOptKey

                                    } // for pinIdex

                                } // end for genLevel

                                DLOG_MESSAGE(0, "\n");

                            } // end for calPath

                            DLOG_MESSAGE(0, "\n");

                        } // end for (freqIndex
                        pcsvFile->ofs << endl;
                        DLOG_MESSAGE(0, "\n");

                } // GenOpt

            } // toneModeIndex 

        } // srcPath

        // terminate pin before the next pin
        TRACE_COUT << "RF.Terminate(srcPins);" << endl;
        RF.Terminate(srcPins);

        // keep track of isFirstPin
        if( isFirstPin[brickIdx] )
        {
            isFirstPin[brickIdx] = false;
        }
    } // end for (calListIter

    // Common String
    StringS TesterNameS = getenv("LTX_TESTER");   
    StringS TaskNameS = "RDCalSrcdGen";

    // Remove old Plot file
    StringS plottmpDirS =  TaskNameS + "Plots/"; // need to be applied to the plot file name since plotFloatS2DArray adds /tmp/
    StringS plotFilePathS = "/tmp/" + plottmpDirS;
    if( enablePlot)
        cout << "Find Plot Files in " << plotFilePathS << endl; 
    if( IO.Exist(plotFilePathS) )
    {
        // Remove all plot file in directory
        TRACE_COUT << "Removing Old Plot Files from " << plotFilePathS << endl;
        SYS.Command("rm -f " + plotFilePathS + TaskNameS + "*" );
    }
    else
    {
        // Create directory and change permissions
        TRACE_COUT << "Creating Plot File Directory " << plotFilePathS << endl;
        SYS.Command("mkdir " + plotFilePathS );
        SYS.Command("chmod 777 " + plotFilePathS );
    }

    //-----------------
    // PLOT GAIN
    //-----------------

    PlotFileName = plottmpDirS + TaskNameS
       + "_GAIN"
       + "_G" + plotGenOptS.GetText();

    PlotTitle = StringS("RDCalSrc dGain GenLevel")
       + " GenOpt" + plotGenOptS.GetText();
    
    TRACE_COUT << "GAIN_PLOT_ARRAY" << endl;
    plotFloatS2DArray(gplotGenGainS2D, gplotGenGainWidth, gplotGenGainLength, gplotGenGainEmptyVal,
                      PlotFileName,                             // plotFileName,
                      PlotTitle,                                // plotTitle,
                      StringS("Frequency(Hz)"),                 // XLabel,
                      StringS("RFGain(dB)"),                    // YLabel,
                      TesterNameS,                              // Series Description
                      StringS("L"),                             // SeriesPrefix,
                      true, 0, gplotGenGainSuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot



    //-----------------
    // PLOT CALFACTORS
    //-----------------

    for(int pathIndex=0; pathIndex<4; pathIndex++)
    {
        IntS pathNumS = pathIndex + 1;
        PlotFileName = plottmpDirS + TaskNameS 
           + "_CF"
           + "_P" + pathNumS.GetText()
           + "_G" + plotGenOptS.GetText();

        PlotTitle = StringS("RDCalSrc CF GenLevel")
           + " Path" + pathNumS.GetText()
           + " GenOpt" + plotGenOptS.GetText();

        TRACE_COUT << "ERROR_PLOT_ARRAY" << endl;
        plotFloatS2DArray(ArrayOfDeltaGenS2D[pathIndex], numPlotFreqsS + 1/*1bases*/ + 2/*limits*/, gplotDeltaGenLength, gplotDeltaGenEmptyVal,
                          PlotFileName,                             // plotFileName,
                          PlotTitle,                                // plotTitle,
                          StringS("Level(dBm)"),                    // XLabel,
                          StringS("GenError(dBm)"),                 // YLabel,
                          TesterNameS,                              // Series Description
                          StringS("F"),                             // SeriesPrefix,
                          true, 0, gplotDeltaGenSuffixS1D, enablePlot); // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot
    }


    //-------------
    // Save Calfile
    //-------------
    TRACE_COUT << "pCalObject->Save();" << endl;
    pCalObject->Save(false);
    
    // Close the CSV Characterization file
    pcsvFile->Close();        

    TRACE_COUT << "SourceCalGain(...) END " << endl;
    
    return;
} // SourceCalDeltaGainGen


} //namespace REDDRAGONFunctions

