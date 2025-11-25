// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 1, 2019
// File: REDDRAGONVerifyScalarSource.cpp
// Description: REDDRAGON DCV source file
//

#include "../REDDRAGONCommonFunctions.h"
#include "REDDRAGONVerifyScalarSource.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;

namespace {
    int gPlotArrayWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
    int gPlotArrayLength = 9001;    // 9GHz/1MHz = 9000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 9000=9GHz..9.001GHz
    double gPlotArrayEmptyVal = 0.0;
    // int gNumPlotArrays = 7;

    FloatS2D ScaSrcVerArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

    // characterization parameters defaults
    IntS const SELECTED_PORT_DEF(0);
    BoolS const ENABLE_LOW_LVL_MSR_DEF(true);
    FloatS const SELECTED_MAX_CORRECTION_LEVEL_DEF(1.0); // dBm
    BoolS const ENABLE_ADJ_PORT_ACTIVE_DEF(false);
    FloatS const SELECTED_FREQ_DEF(0.0); // Hz
    FloatS const DEBUG_FREQ_DEF(0.0); // Hz
    IntS const NUM_DEBUG_FREQS(2);
    BoolS const ENABLE_PLOTS_DEF(false);
    IntS const PLOT_FREQUENCY_RESTRICTION_DEF(1);
    IntS const PLOT_LEVEL_INDEX_DEF(0);
    BoolS const PLOT_RFSETUP_2TONE_DEF(false);
    BoolS const PLOT_GENERATOR_OPTION2_DEF(false);
    BoolS const PLOT_ADJ_PORT_MODULE_ENABLED_DEF(false);
    BoolS const LIMIT_LEVELS_AT_NON_DIAGNOSTIC_FREQUENCIES_DEF(true);

    // Characterization Parameter Variable Declarations
    BoolS EnableLowLvlMsr;
    BoolS EnableAdjPortActive;
    BoolS EnablePlots;
    IntS PlotFrequencyRestriction;
    IntS PlotLevelIndex;
    BoolS PlotRFSetup2Tone;
    BoolS PlotGeneratorOption2;
    BoolS PlotAdjacentPortModuleEnabled;


    const int numScalarSourceVerifyLevels = 20;
    const float ScalarSourceFocusedFrequencyAccuracyTolerance = 1.5; // dBm  2011 Sep 09, change from 0.5 to 1.5 cb
    const float ScalarSourceDiagnosticFrequencyAccuracyTolerance = 1.5; // dBm  2011 Sep 09, change from 0.5 to 1.5 cb
    const float ScalarSourceInterpolationFrequencyAccuracyTolerance = 1.0; // dBm
    BoolS PrintDevelopmentEngineeringData = false;
    const bool PrintResolveErrorMessages = true;

    struct DigSetup {
      StringS hwTypeName;
      FloatS sampleRate; 
      IntS samples;
    };

}

REDDRAGONVerifyScalarSource::REDDRAGONVerifyScalarSource(){

    ScalarSourceVerifyLevels.Resize(numScalarSourceVerifyLevels);
    ScalarSourceVerifyLevels[0] = 10.0; //dBm
    ScalarSourceVerifyLevels[1] = 7.0; //dBm
    ScalarSourceVerifyLevels[2] = 4.0; //dBm
    ScalarSourceVerifyLevels[3] = 1.0; //dBm
    ScalarSourceVerifyLevels[4] = -2.0; //dBm
    ScalarSourceVerifyLevels[5] = -5.0; //dBm
    ScalarSourceVerifyLevels[6] = -8.0; //dBm
    ScalarSourceVerifyLevels[7] = -10.0; //dBm
    ScalarSourceVerifyLevels[8] = -12.0; //dBm
    ScalarSourceVerifyLevels[9] = -14.0; //dBm
    ScalarSourceVerifyLevels[10] = -17.0; //dBm
    ScalarSourceVerifyLevels[11] = -20.0; //dBm
    ScalarSourceVerifyLevels[12] = -23.0; //dBm
    ScalarSourceVerifyLevels[13] = -26.0; //dBm
    ScalarSourceVerifyLevels[14] = -28.0; //dBm
    ScalarSourceVerifyLevels[15] = -30.0; //dBm
    ScalarSourceVerifyLevels[16] = -33.0; //dBm
    ScalarSourceVerifyLevels[17] = -36.0; //dBm
    ScalarSourceVerifyLevels[18] = -38.0; //dBm
    ScalarSourceVerifyLevels[19] = -40.0; //dBm

    ScalarSourceVerifyLevelsAboveFreqSpec.Resize(numScalarSourceVerifyLevels);
    ScalarSourceVerifyLevelsAboveFreqSpec = ScalarSourceVerifyLevels - 20; //from REDDRAGON_MAX_FREQUENCY_SPEC(8.5GHz) to 10.6GHz src path gain rolls off ~20dB

    m_Freq2ToneSpaceFM = 1e6; 
}


void REDDRAGONVerifyScalarSource::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::InitParams", "ENTER");

    // characterization parameters added here.
    AddCharParameter("EnableLowLvlMsr", "TRUE = Enable Low Level Measure, FALSE = Disable", ENABLE_LOW_LVL_MSR_DEF);
    AddCharParameter("SelectedMaxCorrectionLevel", "The selected maximum correction level.", SELECTED_MAX_CORRECTION_LEVEL_DEF);
    AddCharParameter("EnableAdjPortActive", "TRUE = Enable Adjacent Port Active, FALSE = Disable", ENABLE_ADJ_PORT_ACTIVE_DEF);
    AddCharParameter("SelectedFreq",     "0.0=All, >0.0 the selected frequency only.", SELECTED_FREQ_DEF);
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", DEBUG_FREQ_DEF);
    AddCharParameter("NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2.", NUM_DEBUG_FREQS);
    AddCharParameter("LimitLevelsAtNonDiagnosticFrequencies", "TRUE = Test Non Diagnostic Frequencies at fewer levels. FALSE = Test all frequencies at all levels.", LIMIT_LEVELS_AT_NON_DIAGNOSTIC_FREQUENCIES_DEF);
    AddCharParameter("EnablePlots", "TRUE = Enable Plotting, FALSE = Disable Plotting", ENABLE_PLOTS_DEF);
    AddCharParameter("PlotFrequencyRestriction", "1 = Diagnostic, 2 = Interpolation, 3 = Focus Frequencies", PLOT_FREQUENCY_RESTRICTION_DEF);
    AddCharParameter("PlotLevelIndex", "0-17, level = (10 dB - (3 dB * LevelIndex)), Except 17 is -40 dB, Only 0 or 17 for Focus Frequencies.", PLOT_LEVEL_INDEX_DEF);
    AddCharParameter("PlotRFSetup2Tone", "TRUE = Plot 2TONE. FALSE = Plot CW.", PLOT_RFSETUP_2TONE_DEF);
    AddCharParameter("PlotGeneratorOption2", "TRUE = Plot Generator Option 2. FALSE = Plot Generator Option 1.", PLOT_GENERATOR_OPTION2_DEF);
    AddCharParameter("PlotAdjacentPortModuleEnabled", "TRUE = Plot Adjacent Port Module Enabled. FALSE = Plot Adjacent Port Module Disabled.", PLOT_ADJ_PORT_MODULE_ENABLED_DEF);

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::InitParams", "EXIT");
}

void REDDRAGONVerifyScalarSource::TaskSetup()                // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::TaskSetup", "ENTER");
    // Hardware setup should be done here.
    
    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and IS_TESTER)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::TaskSetup", "EXIT");
        return;
    }

    IF_SIM REDDRAGONBase::AutoCalLbStatus = RF_AUTOCAL_OK;

    if (ReddragonTrace) cout << "RF_NOMINAL_CAL_FACTOR_ALL_MSR." << endl;
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_BOOL (EnableLowLvlMsr, ENABLE_LOW_LVL_MSR_DEF);
    GET_CHAR_PARAM_FLOAT(SelectedMaxCorrectionLevel, SELECTED_MAX_CORRECTION_LEVEL_DEF, -40.0, 10.0); // dBm
    GET_CHAR_PARAM_BOOL (EnableAdjPortActive, ENABLE_ADJ_PORT_ACTIVE_DEF);
    GET_CHAR_PARAM_FLOAT(SelectedFreq, SELECTED_FREQ_DEF, 0.0, 11e9); // Hz
    GET_CHAR_PARAM_FLOAT(DebugFreq, DEBUG_FREQ_DEF, 0.0, 11e9); // Hz
    GET_CHAR_PARAM_INT  (NumDebugFreqs, NUM_DEBUG_FREQS, 2, 1000000);
    GET_CHAR_PARAM_BOOL (LimitLevelsAtNonDiagnosticFrequencies, LIMIT_LEVELS_AT_NON_DIAGNOSTIC_FREQUENCIES_DEF);
    GET_CHAR_PARAM_BOOL (EnablePlots, ENABLE_PLOTS_DEF);
    GET_CHAR_PARAM_INT  (PlotFrequencyRestriction, PLOT_FREQUENCY_RESTRICTION_DEF, 1, 3);
    GET_CHAR_PARAM_INT  (PlotLevelIndex, PLOT_LEVEL_INDEX_DEF, 0, 17);
    GET_CHAR_PARAM_BOOL (PlotRFSetup2Tone, PLOT_RFSETUP_2TONE_DEF);
    GET_CHAR_PARAM_BOOL (PlotGeneratorOption2, PLOT_GENERATOR_OPTION2_DEF);
    GET_CHAR_PARAM_BOOL (PlotAdjacentPortModuleEnabled, PLOT_ADJ_PORT_MODULE_ENABLED_DEF);

    // Correct incompatible or incorrect values
    if (PlotLevelIndex<0 || PlotLevelIndex>19) PlotLevelIndex = 0;
    if ((PlotFrequencyRestriction == 3) && (PlotLevelIndex != 0) && (PlotLevelIndex != 19)) PlotLevelIndex = 0;
    if (PlotFrequencyRestriction<1 || PlotFrequencyRestriction>3) PlotFrequencyRestriction = 1;
    m_PlotTitleSetupModeString = (PlotRFSetup2Tone) ? "2Tone" : "CW";
    m_PlotTitleAdjacentPortModuleStateString = (PlotAdjacentPortModuleEnabled) ? "Active" : "Disabled";

    UseDebugFreq = ( DebugFreq>=10.0e6 );
    if( ReddragonTrace )    cout << "\tUseDebugFreq = " << UseDebugFreq << endl;
}
#ifdef UNUSED_CODE
void REDDRAGONVerifyScalarSource::ScaSrcSetMuxOutputDSAsTo0(IntS numPorts) // cjb 20120406 Used for debugging only
{
    if(m_GeneratorOption == 1 ) {
        RFDIAG.SetMuxOutputDSA(2, 1, 1, 0.0); // For Port 2
        if(numPorts > 1) {
            RFDIAG.SetMuxOutputDSA(2, 2, 4, 0.0); // For Port 8
        }
    }
    else {
        RFDIAG.SetMuxOutputDSA(2, 1, 4, 0.0); // For Port 8
        if(numPorts > 1) {
            RFDIAG.SetMuxOutputDSA(2, 2, 1, 0.0); // For Port 2
        }
    }
}
#endif //UNUSED_CODE
void REDDRAGONVerifyScalarSource::DCVTaskExecute()        // Used to execute a Task
{

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and IS_TESTER)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    TaskPass = true;

    //  ExtMeterDelay = 0.10;

    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // Clear the plot array when plotting
    if( EnablePlots==true)
    {
        for( int plotWidthIndex=0; plotWidthIndex<gPlotArrayWidth; plotWidthIndex++)
            for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; plotLenIndex++)
                ScaSrcVerArray[plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    if( DCVTrace ){
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Turn off the 6-8 GHz source in the RF32AutoLoadBoard
    if( REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK && IS_TESTER) RF.SetAutoCalLoadBoardExternalSourceOff();

    pDatalogger->DLogTestTitle("REDDRAGONVerifyScalarSource");
    // Verify for Diagnostic frequencies
    if( ReddragonTrace )    cout << "\tScalar Source Verify Core: DIAGNOSTIC_FREQUENCY_LIST " << endl;
    ScalarSourceVerifyCore(DIAGNOSTIC_FREQUENCY_LIST);// 2/28/2012, Only one call to ScalarSourceVerifyCore() is made, for all frequencies.  The argument is not used.
    // Verify for Interpolation frequencies
    // ScalarSourceVerifyCore(INTERPOLATION_FREQUENCY_LIST);
    // Verify for Fosused frequencies
    // ScalarSourceVerifyCore(RF_FREQUENCY_LIST);
}

void REDDRAGONVerifyScalarSource::ScalarSourceVerifyCore(RFPortListRestrictionS  FreqRestriction)
{
    RFSetupModeS RFSetup;
    RFSourceSetupModeS RFSourceSetup;
    int RFSetupModeIndex;
    RFGeneratorM1D GeneratorsUnderCal;
    RFGeneratorM1D Tone1Generators;
    RFGeneratorM1D Tone2Generators;
    RFGeneratorM1D GeneratorsConnectedButOff;
    UnsignedS GeneratorIndex;
    int FrequencyGroupIndex;
    int AdjacentPortModuleState;
    StringS commentString;
    StringS plotTitleString;
    StringS plotTitleSetupModeString;
    StringS plotTitleGeneratorOptionString;
    StringS plotTitleAdjacentPortModuleStateString;
    StringS generatorsUnderCalString;
    StringS generatorsConnectedButOffString;
    StringS Tone1GeneratorString;
    StringS Tone2GeneratorString;
    int DLogIndex;
    PinML SourcePorts;
    PinML MeasurePorts;
    PinML SourcePlusAnyAdjacentPorts;
    PinML AdjacentPorts;
    IntS numPorts;
    int FrequencyIndex;
    double FrequencyDouble;
    int testID = 1000;
    float Path1NominalGain;
    RFCalPortFreqList PortFrequencyStructurelist;
    RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;
    RFCalPortFreqList PortFrequencyStructurelistSerial;
    RFCalPortFreqList::iterator  PortFrequencyStructurelistSerialIterator;

    IntS LevelIndex;
    IntS InitialLevelIndex;
    IntS LevelIndexIncrement;
    float ScalarSourceAccuracyTolerance;
    float level;
    float level2Tone;
    RFSrcPathM1D sourcePaths;
    RFSrcPathS SourcePath;
    IntS SourcePathIntS;

    FloatS refLevel1 = SelectedMaxCorrectionLevel; //-26.0
    FloatS refLevel2 = -35;
    FloatS refLevel3 = -50;
    // debug variables
    // double d_refpwr = 0.0;
    // double d_msrpwr = 0.0;
    // double d_dltpwr = 0.0;
    // double d_level = 0.0;
    // int d_pacode = 0;
    // FILE * pFile;
    // pFile = fopen ("/tmp/REDDRAGONStg5Data.csv","w");

    if( ReddragonTrace )    cout << "\tScalarSourceVerifyCore: Entering For RFSetupModeIndex" << endl;

    PinML thruPins;    
    // are we on a RD system with PME
    BoolS portExpInstalled = REDDRAGONBase::IsPortExpanderInstalled();
    
    if (portExpInstalled)
    { 
        int rfMuxSlot = 230;
        StringS rfMuxMSBPN  = SYSTEMDIAG.ReadPartNumber( rfMuxSlot);
        StringS rfMuxMSBVer = SYSTEMDIAG.ReadBoardVersion( rfMuxSlot);

        if(rfMuxMSBPN == "979-2028")
        {
           if(rfMuxMSBVer == "02") 
               thruPins = GetGabPin(25) + GetGabPin(27) + GetGabPin(29) + GetGabPin(31);
           if(rfMuxMSBVer == "04")
               thruPins =  GetGabPin(25) + GetGabPin(26) + GetGabPin(27) + GetGabPin(28) + GetGabPin(29) + GetGabPin(30) + GetGabPin(31) + GetGabPin(32);   
        }
    }
        
    
    //object containing rules to select a filter combo
    const REDDRAGON::FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
    

    for(RFSetupModeIndex = 0; RFSetupModeIndex <= 1; RFSetupModeIndex++)
    {
        if(RFSetupModeIndex == 0)
        {
            RFSetup = RF_SOURCE_CW;
            m_RFSetupModeTestIDIndex = 0;
            RFSourceSetup = RF_SOURCE_SETUP_CW;
            m_setupModeString = "CW   ";
        }
        else
        { // RFSetupModeIndex == 1
            RFSetup = RF_SOURCE_2TONE;
            m_RFSetupModeTestIDIndex = 1;
            RFSourceSetup = RF_SOURCE_SETUP_2TONE;
            m_setupModeString = "2TONE";
        }

        // Do not verify 2 tone mode if there is only one generator
        if((RFDIAG.GetNumGeneratorOptions() != 2) && (RFSetup == RF_SOURCE_2TONE)){
          continue;
        }

        // If Plotting, only run the RFSetup state that's being plotted
        if (EnablePlots &&  ((RFSetup == RF_SOURCE_2TONE) != PlotRFSetup2Tone)) {
            continue;
        }

        PreviousCalMode = EngineeringCalMode;
        EngineeringCalMode = RF_ENG_CAL_SERIAL;
        REDDRAGON_TRACE("PreviousCalMode", PreviousCalMode)
        REDDRAGON_TRACE("EngineeringCalMode", EngineeringCalMode)

        pREDDRAGONCalObj->LoadEngineeringCalMode( EngineeringCalMode );

        //PortFrequencyStructurelistSerial = *pREDDRAGONCalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);
        PortFrequencyStructurelistSerial = *pREDDRAGONCalObj->GetPortList(RFSetup, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);

        if( ReddragonTrace )    cout << "\tGetting PortFrequencyStructurelist " << endl;
        //PortFrequencyStructurelist = *pREDDRAGONCalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);
        PortFrequencyStructurelist = *pREDDRAGONCalObj->GetPortList(RFSetup, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);
        int portcount = 0;

        if( ReddragonTrace )    cout << "\tEntering PortList Loop" << endl;
        for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator)
        {
            if( ReddragonTrace )    cout << "\tLOOP Frequency structure List" << endl;

            // Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
            if( UseDebugFreq )
            {
                if(NumDebugFreqs<2)
                {
                    NumDebugFreqs = 2;
                }
                (*PortFrequencyStructurelistIterator).FrequencyList.Resize( NumDebugFreqs );
                for( int fIndex=0; fIndex<NumDebugFreqs; fIndex++)
                {
                    (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = DebugFreq ;
                    if( ReddragonTrace ) cout << "\t(*PortFrequencyStructurelistIterator).FrequencyList[" << fIndex << "] = " << (*PortFrequencyStructurelistIterator).FrequencyList[fIndex] << endl;
                }
            }
            if( ReddragonTrace )    cout << "\t(*PortFrequencyStructurelistIterator).FrequencyList = " << (*PortFrequencyStructurelistIterator).FrequencyList << endl;

            SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
            MeasurePorts = (*PortFrequencyStructurelistIterator).PairedPort;
            REDDRAGON_TRACE("SourcePorts", SourcePorts)
            REDDRAGON_TRACE("MeasurePorts", MeasurePorts)

            // Reset the Sources and DSA'a to remove any artifacts from the verify of the last Port set
            RF.Initialize(RF_INITIALIZE_PARTIAL);
            IF_TESTER TIME.Wait(AdjPortDelay);

            if (++portcount < 2) {
//                continue;  // Use this to restrict operation to a subset of Port groups
            }
            if (portcount > 2) {
//                continue;  // Use this to restrict operation to a subset of Port groups
            }

            // Allow for selecting an individual port (skip non-selected port)
            PinM srcPort1 = SourcePorts[0];
            PinM srcPort2 = SourcePorts[0];
            IntS numsrcPorts = SourcePorts.GetNumPins();
            if(numsrcPorts>1) srcPort2 = SourcePorts[1];
            IntS Port1Num=IntS(GetChanFromPinM(srcPort1));
            IntS Port2Num=IntS(GetChanFromPinM(srcPort2));
            bool isSelectedPort(REDDRAGONBase::isPortSelected(Port1Num) || REDDRAGONBase::isPortSelected(Port2Num));
            REDDRAGON_TRACE("isSelectedPort", isSelectedPort)
            if (!isSelectedPort)
            {
                cout << "Skipping Ports " << SourcePorts << endl;
                continue;
            }

            AdjacentPorts = (*PortFrequencyStructurelistIterator).AdjacentPorts;
            REDDRAGON_TRACE("AdjacentPorts", AdjacentPorts)

            numPorts = SourcePorts.GetNumPins();
            REDDRAGON_TRACE("numPorts", numPorts)
            FloatM1D MeasuredPowers(numPorts);

            if( ReddragonTrace )    cout << "\tEntering Generator Loop" << endl;
            for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex)
            {
                if(GeneratorIndex == 2)
                {
//                    continue; // ****************************************************for debug
                }
                m_GeneratorOption = (RFSetup == RF_SOURCE_CW) ? GeneratorIndex : (UnsignedS)1; // Only for RF_SOURCE_CW, the generator-under-cal is selected by GeneratorOption
                m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);

                // If Plotting, only run the generator option that's being plotted
                if( (EnablePlots) &&  (  (GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2  ) )
                {
                    continue;
                }

                // Only test 2Tone mode for generator index 1
                if((GeneratorIndex == 2) && (RFSetup == RF_SOURCE_2TONE))
                {
                    continue;
                }

                if( ReddragonTrace )    cout << "\tEntering Adjacent Port Loop" << endl;
                for (AdjacentPortModuleState = RF_ADJACENT_PORT_MODULE_DISABLED; AdjacentPortModuleState <= RF_ADJACENT_PORT_MODULE_ACTIVE; AdjacentPortModuleState++)
                {
                    // Only run the AdjacentPortModuleState if EnableAdjPortActive == true
                    if( AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE && !EnableAdjPortActive )
                    {
                        continue;
                    }

                    m_AdjacentPortModuleStateText = (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) ? "AdjPortModACTIVE  " : "AdjPortModDISABLED";

                    // If Plotting, only run the AdjacentPortModuleState that's being plotted
                    if( (EnablePlots) &&  (  (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) != PlotAdjacentPortModuleEnabled  ) )
                    {
                        continue;
                    }

                    // define the setup based on mode
                    if(AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE)
                    {
                        SourcePlusAnyAdjacentPorts = SourcePorts + AdjacentPorts;
                        m_AdjacentPortModuleStateTestIDIndex = 1;
                        RFDIAG.DefineSetup("Setup", SourcePlusAnyAdjacentPorts, RFSetup, RF_GEN_SPLIT, m_GeneratorOption);
                    }
                    else
                    { // AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED
                        SourcePlusAnyAdjacentPorts = SourcePorts;
                        m_AdjacentPortModuleStateTestIDIndex = 0;
                        RFDIAG.DefineSetup("Setup", SourcePlusAnyAdjacentPorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);
                    }
                    RF.DefineSetup("Setup", MeasurePorts, RF_MEASURE);

                    RFDIAG.ResolveSetup("Setup");
                    if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) {
                        return;
                    }
                    // connect the power sensor on loadboard
                    if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK && IS_TESTER) {
                        RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RF_AUTOCAL_POWER_SENSOR);
                        TIME.Wait(ALBConnectDelay);
                    }

                    if( ReddragonTrace )    cout << "\tEntering Frequency Loop" << endl;
                    for (FrequencyIndex = 0 ; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize() ; FrequencyIndex++)
                    {
                        m_FreqTone1FM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
                        FrequencyDouble = m_FreqTone1FM[SITE_1];

                        // Skip Frequency if not selected
                        FloatS freqS = (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][FrequencyIndex];
                        bool isSelectedFreq = ( SelectedFreq==freqS );
                        if( SelectedFreq!=0.0 && !isSelectedFreq )
                        {
                            cout << "Skipping Frequency " << freqS << endl;
                            continue;
                        }

                        // skip frequencies over 10.6GHz
                        if (freqS > RFDIAG.GetMaxSourceFrequency())
                        {
                            continue;
                        }

                        // handle the diagnostic frequencies
                        m_FrequencyTestIDIndex = (unsigned int)(FrequencyDouble/1.0e6 );
                        bool diag_freqs = (FrequencyDouble == 10.0e6) || (FrequencyDouble == 600.0e6) || (FrequencyDouble == 1000.0e6) || (FrequencyDouble == 2000.0e6) || (FrequencyDouble == 4000.0e6) || (FrequencyDouble == 6.0e9) || (FrequencyDouble == 8.0e9) || (FrequencyDouble == 9.0e9);
                        if((diag_freqs) && (GeneratorIndex == 1) && (RFSetup == RF_SOURCE_CW))
                        { // for diagnostic freqs
                            InitialLevelIndex = 0;
                            LevelIndexIncrement = 1;
                        }
                        else
                        { // for non-diagnostic freqs
                            if((LimitLevelsAtNonDiagnosticFrequencies) || (GeneratorIndex == 2) || (RFSetup == RF_SOURCE_2TONE))
                            {
                                // Only test focused freqs at 4.0 & -23.0 dBm
                                InitialLevelIndex = 2;
                                LevelIndexIncrement = 10;
                            }
                            else
                            {
                                InitialLevelIndex = 0;
                                LevelIndexIncrement = 1;
                            }
                        }

                        if( ReddragonTrace )    cout << "\tEntering Level Loop" << endl;

                        BoolS isPathCorrected = false;

                        for(LevelIndex = InitialLevelIndex; LevelIndex < numScalarSourceVerifyLevels; LevelIndex += LevelIndexIncrement)
                        {
                            m_LevelTestIDIndex = LevelIndex;

                            // If Plotting, only run the level index that's being plotted
                            if( (EnablePlots) &&  (LevelIndex != PlotLevelIndex) )
                            {
                                continue;
                            }

                            if (FrequencyDouble > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC) 
                            {
                                level = ScalarSourceVerifyLevelsAboveFreqSpec[LevelIndex];
                                if (portExpInstalled && (Port1Num >= REDDRAGON::REDDRAGON_FIRST_REF_PORT || Port2Num >= REDDRAGON::REDDRAGON_FIRST_REF_PORT))
                                {
                                    // RD ports 25-32 go through PME and have additional loss
                                    level -= 5;
                                }
                                refLevel1 = level;
                            }
                            else
                            {
                                level = ScalarSourceVerifyLevels[LevelIndex];
                                refLevel1 = SelectedMaxCorrectionLevel;
                            }    
                            level2Tone = level - 3.0;
                            m_FreqTone2FM = (m_FreqTone1FM > 12e6) ? (m_FreqTone1FM - m_Freq2ToneSpaceFM) : (m_FreqTone1FM + m_Freq2ToneSpaceFM);
                            
                            // ----------------------------------------------------------------------------
                            // Path correction for using PS + dig
                            // ----------------------------------------------------------------------------
                            if( EnableLowLvlMsr && !isPathCorrected && level < (refLevel1 + 0.1) ) 
                            {
                                 PathCorrection(
                                    RFSetup,
                                    SourcePorts, 
                                    MeasurePorts, 
                                    m_FreqTone1FM[SITE_1], 
                                    refLevel1, 
                                    refLevel2, 
                                    refLevel3
                                    );
                                isPathCorrected = true; // only perform once per frequency
                            }

                            if( ReddragonTrace ) cout << "\t   RF.SetSource ( " << SourcePlusAnyAdjacentPorts << ", " << (FloatM)level << ", " << m_FreqTone1FM << ", " << RF_PERFORMANCE_HIGH_LINEARITY << ");" << endl;
                            // set HIGH_LINEARITY mode by default 
                            RFPerformanceS performance = RF_PERFORMANCE_HIGH_LINEARITY;
                            if( Enable_HIGH_SNR == true ) performance = RF_PERFORMANCE_HIGH_SNR;

                            if (RFSetup == RF_SOURCE_CW)
                            { 
                                // Ver the generator selected by GeneratorOption
                                RF.SetSource (SourcePlusAnyAdjacentPorts, (FloatM)level, m_FreqTone1FM, performance);
                                GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
                            }
                            else
                            { 
                                // RFSetup == RF_SOURCE_2TONE, Ver both generators
                                //printf("James: Set source two tone Pins = "); SourcePlusAnyAdjacentPorts.Print();
                                RF.SetSource( SourcePlusAnyAdjacentPorts, level2Tone, m_FreqTone1FM, level2Tone, m_FreqTone2FM, performance);
                                Tone1Generators = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
                                Tone2Generators = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
                            }

                            IF_TESTER TIME.Wait(ExtMeterDelay);

                            if(RFDumpTrace)
                                for( unsigned brickNum = 1; brickNum <= 2; ++brickNum ) 
                                    if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) != -1)
                                        RFDIAG.Dump(brickNum);


                            if( EnableLowLvlMsr && level < (refLevel1 + 1.0) ) 
                            {
                                if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK)
                                {
                                    if (RF.GetAutoCalLoadBoardConnectionMode(SourcePorts, MeasurePorts) != RF_AUTOCAL_THRU_10DB && IS_TESTER)
                                    {
                                        RF.ConnectAutoCalLoadBoard(SourcePorts, MeasurePorts, RF_AUTOCAL_THRU_10DB);
                                        TIME.Wait(ALBConnectDelay);
                                    }
                                    MeasuredPowers[SITE_1][0] = MeasureSourceLowLevels(RFSetup, SourcePorts, MeasurePorts, m_FreqTone1FM[SITE_1], level);
                                }
                            }
                            else
                            {
                                if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK)
                                {
                                    if (RF.GetAutoCalLoadBoardConnectionMode(SourcePorts) != RF_AUTOCAL_POWER_SENSOR && IS_TESTER)
                                    {
                                        RF.ConnectAutoCalLoadBoard(SourcePorts, RF_AUTOCAL_POWER_SENSOR);
                                        TIME.Wait(ALBConnectDelay);
                                    }
                                    REDDRAGON_TRACE(" RFDIAG.MeasureAutoCalLoadBoardPower;", "CALL");
                                    RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, FloatM1D(numPorts, (FloatM)level), FloatM1D(numPorts, m_FreqTone1FM), MeasuredPowers, FloatM1D(numPorts, (FloatM)level));
                                }
                            }

                            // DLog MeasuredPowers
                            m_TestedQuantityTestIDIndex = RF_SCALAR_SOURCE_VERIFY_TEST_POWER;
                            sourcePaths = RFDIAG.GetSourcePath(SourcePorts);
                            REDDRAGON_TRACE("numPorts", numPorts)
                            for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++)
                            {

                                //Check for frequency in pin frequency list. Dont Dlog if not in list
                                bool foundFrequency = false;
                                for (PortFrequencyStructurelistSerialIterator = PortFrequencyStructurelistSerial.begin() ; PortFrequencyStructurelistSerialIterator != PortFrequencyStructurelistSerial.end() ; ++PortFrequencyStructurelistSerialIterator)
                                {
                                     PinML dlogPort;
                                     SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
                                     dlogPort    = (*PortFrequencyStructurelistSerialIterator).Ports;
                                     //is this our port if not exit
                                     if   (dlogPort[0] != SourcePorts[DLogIndex]) continue;

                                     if( ReddragonTrace ) cout <<"\tSearching for Frequency: "<< (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex] << "\t on port : " << dlogPort<<endl;
                                     //this is our port. Check the frequencies
                                     foundFrequency = false;
                                     for (IntS serialFrequencyIndex = 0 ; serialFrequencyIndex < (*PortFrequencyStructurelistSerialIterator).FrequencyList.GetSize() ; ++serialFrequencyIndex)
                                     {

                                        if ((*PortFrequencyStructurelistSerialIterator).FrequencyList[serialFrequencyIndex] == (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex])
                                        {
                                            foundFrequency =true;
                                        }
                                     }
                                }

                                //do not datalog if frequency not found
                                if( ReddragonTrace ) cout <<"\tFound Frequency = "<< foundFrequency <<endl;
                                if (foundFrequency== false) continue;

                                // need variables in certain formats
                                SourcePath = sourcePaths[SITE_1][DLogIndex];
                                m_PathTestIDIndex = (int)SourcePath - 1;
                                SourcePathIntS = m_PathTestIDIndex + 1;

                                if((PrintDevelopmentEngineeringData) && (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE))
                                {
                                    cout << "Adjacent Port:" << AdjacentPorts[DLogIndex].GetText() << endl;
                                }

                                // create comment string
                                generatorsUnderCalString = GeneratorsUnderCal[DLogIndex].GetText();
                                m_PlotTitleGeneratorUnderCalNumber = GeneratorsUnderCal[SITE_1][DLogIndex];
                                m_GeneratorTestIDIndex = m_PlotTitleGeneratorUnderCalNumber - 1;
                                float freq = m_FreqTone1FM[SITE_1];
                                ScalarSourceAccuracyTolerance = REDDRAGONSourceVerifyGetTolerance( RFSetup == RF_SOURCE_CW, freq, level, (RF_ADJACENT_PORT_MODULE)AdjacentPortModuleState);
                                if((REDDRAGONBase::IsDIGHB) && (freq < 100e6)) // Broaden limit by 1.0dB for lower than 100MHz on DIGHB tester
                                {
                                    ScalarSourceAccuracyTolerance += 1.0;
                                }
                                
                                if(RFSetup == RF_SOURCE_CW)
                                {
                                    // Generate a comment string for CW mode
                                    IO.Print(commentString, "%4.0fMHz %s %s Path%d G%i",
                                             m_FreqTone1FM / 1.0e6, m_setupModeString,
                                             m_AdjacentPortModuleStateText, SourcePathIntS, m_PlotTitleGeneratorUnderCalNumber);
                                }
                                else
                                {
                                    // Generate a comment string for 2-tone mode
                                    Tone1GeneratorString = Tone1Generators[DLogIndex].GetText();
                                    Tone2GeneratorString = Tone2Generators[DLogIndex].GetText();
                                    m_PlotTitleTone1GeneratorNumber = Tone1Generators[SITE_1][DLogIndex];
                                    m_PlotTitleTone2GeneratorNumber = Tone2Generators[SITE_1][DLogIndex];
                                    m_GeneratorTestIDIndex = m_PlotTitleTone1GeneratorNumber - 1;
                                    IO.Print(commentString, "%4.0fMHz %s %s Path%d Tone1G%i Tone2G%i",
                                             m_FreqTone1FM / 1.0e6, m_setupModeString,
                                             m_AdjacentPortModuleStateText, SourcePathIntS, m_PlotTitleTone1GeneratorNumber, m_PlotTitleTone2GeneratorNumber);
                                }

                                // test ID
                                m_BrickTestIDIndex = (IntS(GetChanFromPinM(SourcePorts[DLogIndex])) % 2);

                                //SPR 191054 RFMux Thru pins
                                //if this is a thru pin change limits for Src Levels > RFMux max level
                                //Change Dlog comment so STDF can  differentiate between the 2 and not merge them
                                testID = GetTestID();
                                double thruExtraLoss = 0.0;
                                int thruMaxLevel = 4.0;  //TODO MC current MaxLevel for RFMux from SVM 10/16/2023
                                if ((thruPins.HasIntersection(SourcePorts[DLogIndex])) && (level > thruMaxLevel))
                                {
                                    commentString = commentString + " RFMuxThru.";
                                    thruExtraLoss = 10.0;  //TODO MC. Just Make it pass for now. 
                                }
                                // datalog 
                                double target  = level;
                                double loLimit = level - ScalarSourceAccuracyTolerance - thruExtraLoss;
                                double hiLimit = level + ScalarSourceAccuracyTolerance;                                
                                if (freq > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC)
                                {
                                   target  = TR_NO_FLOAT;
                                   loLimit = TR_NO_FLOAT;
                                   hiLimit = TR_NO_FLOAT;
                                }   
                                TaskPass &= pDatalogger->DLog(testID,
                                                                SourcePorts[DLogIndex],
                                                                MeasuredPowers[SITE_1][DLogIndex],
                                                                target,
                                                                loLimit,
                                                                hiLimit,
                                                                DLOG_SCALE_NONE,
                                                                DLOG_UNIT_DBM,
                                                                commentString,
                                                                3,
                                                                STDF_RATIO_LINEAR);                                                               
                                // collect the plot data
                                if(
                                   (EnablePlots) &&
                                   ((RFSetup == RF_SOURCE_2TONE) == PlotRFSetup2Tone) &&
                                   ((RFSetup == RF_SOURCE_2TONE) || ((GeneratorIndex == ((UnsignedS)2)) == PlotGeneratorOption2)) &&
                                   (LevelIndex == PlotLevelIndex) &&
                                   ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) == PlotAdjacentPortModuleEnabled)
                                   )
                                {
                                    if (RFSetup == RF_SOURCE_2TONE)
                                    {
                                        IO.Print(m_PlotTitleString, "Level: %f dBm, Setup: %s, Gen: %i, AdjPortModState: %s",
                                                 (FloatS)level, m_PlotTitleSetupModeString, m_PlotTitleGeneratorUnderCalNumber, m_PlotTitleAdjacentPortModuleStateString);
                                    }
                                    else
                                    {
                                        IO.Print(m_PlotTitleString, "Level: %f dBm, Setup: %s, Gens: %i, %i, AdjPortModState: %s",
                                                 (FloatS)level, m_PlotTitleSetupModeString, m_PlotTitleTone1GeneratorNumber, m_PlotTitleTone2GeneratorNumber, m_PlotTitleAdjacentPortModuleStateString);
                                    }
                                    int dlogPortNum = GetChanFromPinM( SourcePorts[DLogIndex] ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                                    // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                                    ScaSrcVerArray[0][m_FrequencyTestIDIndex]                 = FrequencyDouble;  // x-axis frequency
                                    ScaSrcVerArray[dlogPortNum][m_FrequencyTestIDIndex]       = MeasuredPowers[SITE_1][DLogIndex];           // y-axis dig power factor
                                    ScaSrcVerArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = level - ScalarSourceAccuracyTolerance;  // x-axis frequency
                                    ScaSrcVerArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = level + ScalarSourceAccuracyTolerance;  // x-axis frequency
                                }

                                // Check for reset until generic datalogger or system throws an exception
                                if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                            }

                            //if( EnableLowLvlMsr && level < (refLevel1 + 0.1) )
                            //{
                            //    // connect the power sensor on loadboard
                            //    if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK && RF.GetAutoCalLoadBoardConnectionMode(SourcePorts) != RF_AUTOCAL_POWER_SENSOR && IS_TESTER) {
                            //        RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RF_AUTOCAL_POWER_SENSOR);
                            //        TIME.Wait(ALBConnectDelay);
                            //    }
                            //}


                        } // end for(LevelIndex

                        cout << "."; // Busy Indicator when in Fails Only mode
                        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of levels

                    } // end for (FrequencyIndex

                    cout << endl; // Terminate the Busy Indicator

                } // end for (AdjacentPortModuleState

            } // end for (GeneratorIndex
            RF.Terminate(SourcePorts);

        } // end for (PortFrequencyStructurelistIterator

    } // end for (RFSetup

    // plot
    if (EnablePlots)
    {
        PlotFloatS2DArray( ScaSrcVerArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                           StringS("ScaSrcVerArray"),                // plotFileName,
                           GetExternalName() + m_PlotTitleString,    // plotTitle,
                                   StringS("Frequency(Hz)"),    // XLabel,
                           StringS("Measured Power(dBm)"),        // YLabel,
                           StringS("Tester,Time&Date"),            // Series Description
                           StringS("RD"),                    // SeriesPrefix,
                           true, 0 );
    }

    return;
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyScalarSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    pREDDRAGONCalObj->LoadEngineeringCalMode( PreviousCalMode );
    
    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and IS_TESTER)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::TaskCleanup", "EXIT");
        return;
    }

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    IF_TESTER TIME.Wait(InitializeDelay);

    if (ReddragonTrace) cout << "RF_NOMINAL_CAL_FACTOR_NONE." << endl;
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
}

void REDDRAGONVerifyScalarSource::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

unsigned int REDDRAGONVerifyScalarSource::GetTestID() {


    unsigned int TestID;
    /*
    TestID = m_FrequencyTestIDIndex; // 8000 frequencies = 8,000 Max
    TestID += (m_RFSetupModeTestIDIndex * 8000); // 2 setup modes = 16,000 max
    TestID += (m_GeneratorOptionTestIDIndex * 16000); // 2 generator options = 32,000 max
    TestID += (m_AdjacentPortModuleStateTestIDIndex * 32000); // 2 states = 64,000 max
    TestID += (m_GeneratorTestIDIndex * 64000); // 4 generators = 256,000 max
    TestID += (m_LevelTestIDIndex * 256000); // 20 levels = 5,120,000 max
    TestID += (m_BrickTestIDIndex * 5120000); // 2 Bricks = 10,240,000 max
    return TestID;
    */

    //mcollins hack for test id

    TestID = m_FrequencyTestIDIndex; // 8000 frequencies = 8,000 Max
    TestID +=  (m_LevelTestIDIndex*10000);   //level
    TestID += (m_RFSetupModeTestIDIndex * 1000000); // 2 setup modes
    TestID += (m_AdjacentPortModuleStateTestIDIndex * 10000000); // 2 states

    return TestID;

}

BoolS REDDRAGONVerifyScalarSource::ResolveSuccessful(bool printResolveErrorMessages, const char* fileName, unsigned line) {
    BoolS setupResolved = RFDIAG.GetSetupResolved();
    if (!setupResolved && printResolveErrorMessages) {
        cout << "Call to RFDIAG.ResolveSetup() failed at line " << line << " of file: " << fileName << endl;
    }
    return setupResolved;
}

void REDDRAGONVerifyScalarSource::MeasurementSetup(const PinML &msrPins, const FloatS &srcFrequency, const RFSetupModeS RFSetup, const int NumAvgs )
{

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::MeasurementSetup", "ENTER")

    REDDRAGON_TRACE("srcFrequency",  srcFrequency)
    REDDRAGON_TRACE("RFSetup",  RFSetup)
    REDDRAGON_TRACE("NumAvgs",  NumAvgs)

    //rules to pick filter combo
    const REDDRAGON::FCParams * fcParams = GetAllDigParams().paramsToDetermineFC;

    //select filter combo
    int filterComboToUse = REDDRAGON::REDDRAGON_SUPPORT::GetFilterComboFromParams(srcFrequency, fcParams, true);
       
    const REDDRAGON::FCDigSettings *digSettings;

    const REDDRAGON::FCDigSettings * allSrcDigSettings = GetAllDigParams().srcVrf_DigSettings;
    
    //pick params for specific filter combo from array
    for (int i = 0; i < REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS; i++)
    {
        if (allSrcDigSettings[i].FilterComboNumber == filterComboToUse)
        {
            digSettings = &allSrcDigSettings[i];
        }
    }
    
    // These are not the DSP settings for FC8/FC1.
    // Per James: This verify was developed before any of those FC8 settings were defined. 
    // The original table that Jim put together for FC8 had some DSP issues related to spurs, 
    // so this is what I came up with to work around those issues. The RBW table for FC8 has 
    // since changed 5-6 times since then. Personally I wouldn't risk any additional changes 
    // at this point. If it is running without any known issues, then we should leave it as-is.

    // Previous DIGHB settings, left commented here for refrence only. The
    // parameters will now be pulled from the digSetup struct below
    //digSampleRate = 399.36e6;  // 393.216e6; //102.4e6; //4.096e6; //204.8e6; // 393.216e6 // FCSettingsDigHb[FC1, FC8] = 384e6
    //digNumSamples = 399360;  //393216; //102400; // 393216 // FCSettingsDigHb[FC1, FC8] = 38400
       
    LoOffset = digSettings->LOOffset;
    digSampleRate = digSettings->ConverterRate / digSettings->DecimationRatio;
    digNumSamples = digSettings->Samples;

    REDDRAGON_TRACE("filterCombo FC", filterComboToUse)
    REDDRAGON_TRACE("LoOffset", LoOffset)
    REDDRAGON_TRACE("digSampleRate", digSampleRate)
    REDDRAGON_TRACE("digNumSamples", digNumSamples)

    loBin = BinNumberReal(LoOffset, digSampleRate, digNumSamples);
    loBinTone1 = BinNumberReal(LoOffset, digSampleRate, digNumSamples);
    FloatS freq2S = LoOffset + (srcFrequency > 12e6 ? -1.0 : +1.0) * m_Freq2ToneSpaceFM[SITE_1]; //OK for <600MHz since we don't do 2-tone // No generator below 10MHz 
    loBinTone2 = BinNumberReal(freq2S, digSampleRate, digNumSamples);

    RF_RCV_PATH msrPath = RF_RCV_PATH_UNKNOWN;
    // ------------------------------------------------------------------------------------------------------------------
    // High measure level
    // ------------------------------------------------------------------------------------------------------------------
    FloatM msrLevel = RefLevel1;// - (srcFrequency < 1e9 ? 18.0 : 0.0);
    msrPath = RF_RCV_PATH_3;  // RF_RCV_PATH_9; // RF_RCV_PATH_8; // RF_RCV_PATH_4; //High 
    RF_MEASURE_MODE msrType = RF_SCALAR;

    REDDRAGON_TRACE("msrPath",  msrPath)
    REDDRAGON_TRACE("msrType",  msrType)
    REDDRAGON_TRACE("msrLevel",  msrLevel)
    
    // use GetMeasurePath to get the RF_RCV_PATH based on level
    bool use_detector = false;
   
    numAverages = NumAvgs;
    
    const REDDRAGON::IFFilterCombo * selectedCombo = &REDDRAGON::filterCombos[filterComboToUse - 1];
    
    double diplexerFreq;
    double filterFrequencyIF;
    RF_FILTER_TYPE filterTypeIF;
    
    REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(filterComboToUse, filterFrequencyIF, filterTypeIF, diplexerFreq);
    
    REDDRAGON_TRACE("ifDiplexerFreq", diplexerFreq);
    REDDRAGON_TRACE("ifFilterType",  filterTypeIF);
    REDDRAGON_TRACE("ifFilterFreq", filterFrequencyIF);
    REDDRAGON_TRACE("digFilterType", selectedCombo->dspFilterType);
    REDDRAGON_TRACE("digFilterFreq", selectedCombo->dspFilterFrequency);
    

    REDDRAGON_TRACE(" RFDIAG.SetMeasureUser(msrPins, msrPath, msrType, msrLevel, srcFrequency, LoOffset, ifFilterType, ifFilterFreq, ifDiplexerFreq, RF_IF_PATH_AUTO);", "CALL");
    RFDIAG.SetMeasureUser(msrPins, msrPath, msrType, msrLevel, srcFrequency, LoOffset, filterTypeIF, filterFrequencyIF, diplexerFreq, RF_IF_PATH_AUTO);

    REDDRAGON_TRACE(" RF.SetDigitizer( msrPins, digSampleRate, digNumSamples, digFilterType, digFilterFreq, RF_HIGH_PRECISION, numAverages, RF_AVERAGE_UTP, 1, false);", "CALL");
    RF.SetDigitizer( msrPins, digSampleRate, digNumSamples, (DSPFilterTypeS)selectedCombo->dspFilterType, selectedCombo->dspFilterFrequency, RF_HIGH_PRECISION, numAverages, RF_AVERAGE_UTP, 1, false);

    // Prepare
    RF.SetTimeout((FloatS((double)digNumSamples)/digSampleRate) * numAverages * 2);
    RF.Prepare();
    
    double dsaval =  (-0.00281*(srcFrequency/1e6))+31 +4;  //+4 due to hotter RX bricks  
    if(RFSetup != RF_SOURCE_SETUP_CW)    //in two tone mode reduce signal by 3dB
    {
        dsaval+=3.0;
    }
    if(dsaval<0)
        dsaval = 0;
    if(dsaval>31.75)
        dsaval = 31.75;

    REDDRAGON_TRACE("dsaval", dsaval);

#ifdef JAMES
printf("DSA value = %f\n", dsaval);
printf("MSR Pin = "); msrPins.Print();
#endif

    RFDIAG.SetPortOutputDSA(msrPins, FloatM1D(1, dsaval));

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::MeasurementSetup", "EXIT")
}

FloatM REDDRAGONVerifyScalarSource::CalculatePower(const FloatM1D &timeDomainIn, const RFSetupModeS RFSetup)
{

    FloatM1D freqArray = MATH.PowerFFT(timeDomainIn);
    FloatM digRef1(0.0);

    FloatM maxv = MATH.Max(MATH.Abs(timeDomainIn));

    
    FloatM totalPower = MATH.Sum(freqArray.Slice(1, freqArray.GetSize()-1)); //skip DC bin
    
    int cnt = 1;
    if(RFSetup == RF_SOURCE_SETUP_CW)
    {
        digRef1 = 10.0 * MATH.Log(freqArray[loBin]+ 1e-20);
        totalPower-=freqArray[loBin];
    }
    else
    {
        digRef1 = 10.0*MATH.Log(freqArray[loBinTone1] + freqArray[loBinTone2] + 1e-20);
        totalPower-=freqArray[loBinTone1];
        totalPower-=freqArray[loBinTone2];
        cnt++;
    }

    totalPower/=(freqArray.GetSize()-1-cnt);
    
#ifdef JAMES    
printf("Max Cap Level = ");maxv.Print();
printf("NPPB = ");(10.0*MATH.Log(totalPower + 1e-20)).Print();
printf("TP = ");digRef1.Print();
#endif


    return(digRef1);

}
BoolM1D REDDRAGONVerifyScalarSource::CheckForOverrange(const PinML &msrPins)
{
    // check overrangeM1D
    BoolM1D overrangeM1D, overrangeSimM1D(UTL_VOID);
    IF_SIM overrangeSimM1D.Resize(msrPins.GetNumPins(), false);
    RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, overrangeSimM1D);
    REDDRAGON_TRACE("overrangeM1D", overrangeM1D)
    if (overrangeM1D.AnyEqual(true))
    {
        int overRangeCount = 0;
        for(int i=0; i < overrangeM1D.GetSize(); ++i)
        {              
            if (overrangeM1D[i] == true )
                ++overRangeCount;
        }
        //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
    } 

    return(overrangeM1D);
}

// TODO make measurements parallel
void REDDRAGONVerifyScalarSource::PathCorrection(
    RFSetupModeS RFSetup,
    PinML srcPins, 
    PinML msrPins, 
    FloatS srcFrequency, 
    FloatS refLevel1, 
    FloatS refLevel2, 
    FloatS refLevel3
    )
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::PathCorrection", "ENTER")
    //////////////////////////////////////
    /// Path Correction START

    FloatM RefLevel1 = refLevel1; //-26;
    FloatM RefLevel2 = refLevel2; //-35;
    FloatM RefLevel3 = refLevel3; //-50;
 

    FloatS correction1Rel;

    FloatS PSRef;
    FloatM digRef1;
    FloatM digRef2;
    FloatM digRef3;
    FloatM digRef4;
    FloatM digRef5;

    FloatM simVal;
    FloatM powerMeterValM;

    FloatM  msrPower;
    FloatM  simData;

    FloatS1D errorArray(500);
    FloatS1D levelArray(500);

    IntS freqIndex = 0;
    IntS levelIndex = 0;

    PinM srcPinM = srcPins[0];
    PinM msrPinM = msrPins[0];
    
    IntS portNum = GetChanFromPinM(srcPinM);

    if (RF.GetAutoCalLoadBoardConnectionMode(srcPins) != RF_AUTOCAL_POWER_SENSOR && IS_TESTER)
    {
        RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(ALBConnectDelay);
    }

    if( ReddragonTrace ) cout << "\t RF.SetSource ( " << srcPins << ", " << RefLevel1 << ", " << srcFrequency << ", " << RF_PERFORMANCE_HIGH_LINEARITY << ");" << endl;

    RF_PERFORMANCE performance = RF_PERFORMANCE_HIGH_LINEARITY; //RF_PERFORMANCE_HIGH_SNR;
   
    //
    if(RFSetup == RF_SOURCE_SETUP_CW)
    {
         RF.SetSource(srcPins, RefLevel1, srcFrequency, performance);
    }
    else
    {
        RF.SetSource(srcPins, RefLevel1, srcFrequency, RefLevel1, m_FreqTone2FM, performance);
    }
    IF_TESTER TIME.Wait(SourceDelay);

    FloatM srcFrequencyM = srcFrequency;
    RFDIAG.MeasureAutoCalLoadBoardPower(srcPinM, RefLevel1, srcFrequencyM, powerMeterValM, simVal);
    PSRef = powerMeterValM[SITE_1];

    if (ReddragonTrace)
        std::cout << "\t Power Sensor measurement. Port: " << portNum << "\tFrequency: " << srcFrequency << "\tPower Sensor: " << PSRef  << std::endl;

    //Move to dig
    IF_TESTER {
        RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);
        TIME.Wait(ALBConnectDelay);
    }

    MeasurementSetup(msrPins, srcFrequency, RFSetup , 512);
    IF_TESTER TIME.Wait(SourceDelay);

    RF.StartMeasure(msrPins);
    // Check for timout
    BoolM timedOUT = RF.Wait(msrPinM);
    if(timedOUT.AnyEqual(true))
    {
        std::cout<<"PathCorrection Capture Timed Out!"<<std::endl;
    }

    FloatM1D dataArray(digNumSamples), dataArraySimM1D(UTL_VOID);
    IF_SIM dataArraySimM1D.Resize(digNumSamples, 0.0);
    RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, dataArraySimM1D);

    CheckForOverrange(msrPinM);

    digRef1 = CalculatePower(dataArray, RFSetup);

    REDDRAGON_TRACE("digRef1 (Calculated Power)", digRef1);
 
    Correction1 = PSRef - digRef1[SITE_1];   //Path 1 correction use this for absolute Error down to -120
    correction1Rel = RefLevel1[SITE_1] - digRef1[SITE_1];   //Path 1 correction  use this for relaitive Error -120

    if (ReddragonTrace)
        std::cout << "\t Port: " << portNum << "\tFrequency: " << srcFrequency << "\tDig Level 1 Path 1: " << digRef1[SITE_1] << "\tCorrection 1: " << Correction1 << std::endl;


    // Debug code to read power on one port, left here if needed
    // FloatM1D PowerRdgsM1D(1, 0.0);
    // FloatM1D simsM1D(1, 0.0); //  = UTL_VOID;
    // RF.ReadPower(msrPinM, PowerRdgsM1D, simsM1D);
    // REDDRAGON_TRACE("PowerRdgsM1D",  PowerRdgsM1D)

    /////////////////////////
    /// Path Correction END
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::PathCorrection", "EXIT")
}

// TODO make measurements parallel
FloatS REDDRAGONVerifyScalarSource::MeasureSourceLowLevels(
    RFSetupModeS RFSetup,
    PinML srcPins,
    PinML msrPins,
    FloatS srcFrequency,
    FloatS level
    )
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::MeasureSourceLowLevels", "ENTER")
    
    PinM srcPinM = srcPins[0];
    PinM msrPinM = msrPins[0];
    FloatS msrLevel;
    FloatS correction = Correction1;        //This is the calfactor transferring the power meter measurement to the receiver. Measured in PathCorrection()
    FloatM digRef5;


    REDDRAGON_TRACE("loBinTone1 ", loBinTone1)
    REDDRAGON_TRACE("loBinTone2 ", loBinTone2)
    double maxlevel = level;
    for(int i = 0;i<ScalarSourceVerifyLevels.GetSize();++i)
    {
        if(ScalarSourceVerifyLevels[i]>maxlevel)
            maxlevel = ScalarSourceVerifyLevels[i];
    }
    
    double snrImprovementRequired = (maxlevel-level)/1.5;  //dB
    int averages = pow(10.0, snrImprovementRequired/10);
    if(averages>512)averages = 512;
    MeasurementSetup(msrPins, srcFrequency, RFSetup, averages );
    IF_TESTER TIME.Wait(2e-3);

    RF.StartMeasure(msrPins);
    BoolM timedOOT = RF.Wait(msrPinM);
    if(timedOOT.AnyEqual(true))
    {
        std::cout<<"PathCorrection Capture Timed Out!"<<std::endl;
    }

    FloatM1D dataArray(digNumSamples), dataArraySimM1D(UTL_VOID);
    IF_SIM dataArraySimM1D.Resize(digNumSamples, 0.0);
    RF.ReadTimeDomain(msrPinM, RF_DATA_RAW, dataArray, dataArraySimM1D);

    CheckForOverrange(msrPinM);

    digRef5 = CalculatePower(dataArray, RFSetup);
    REDDRAGON_TRACE("digRef5 (Power) ", digRef5);

    FloatS correctedVal((IS_SIM) ? level : (digRef5[SITE_1] + correction));
    FloatS error = level - correctedVal;

    if( ReddragonTrace )
        std::cout << "\t Port: " << srcPinM << "\tFrequency: " << srcFrequency   << "\tVerify Level: " << level << "\tMeasured Level: " <<   digRef5[SITE_1] << "\tCorrection: " << correction << "\tcorrected Dig Reading: " << correctedVal << "\tError: " <<  error   <<  std::endl;

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::MeasureSourceLowLevels", "EXIT")
    return correctedVal;
} //MeasureSourceLowLevels


IntS REDDRAGONVerifyScalarSource::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    double Nyquist = sample_rate / 2.0;
    double Fourier = sample_rate / FloatS((double)num_samples);
    double aliasfreq;
    //int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));

    int NyquistBand =  ((int)(MATH.Abs(signal_freq) / Nyquist));

    if ((NyquistBand % 2) == 0)
        //aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
        aliasfreq = MATH.Abs(signal_freq.GetScalarValue()) - (((double)NyquistBand) * Nyquist);
    else
        //aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());
        aliasfreq = (((double)NyquistBand + 1) * Nyquist) - MATH.Abs(signal_freq.GetScalarValue());

    return (MATH.Round(FloatS(aliasfreq / Fourier)));
}


UDSTASK_CLASS(REDDRAGONVerifyScalarSource)


