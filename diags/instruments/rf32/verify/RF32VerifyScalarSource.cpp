// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarSource.cpp
// Description: RF32 DCV source file
//

#include "RF32VerifyScalarSource.h"
#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;
static int gPlotArrayWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = 8000;    // 8GHz/1MHz = 8000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 8000=8GHz..8.001GHz
static double gPlotArrayEmptyVal = 0.0;
// static int gNumPlotArrays = 7;

static FloatS2D ScaSrcVerArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

// Characterization Parameter Variable Declarations
static BoolS ScaSrcVerEnablePlot = false;
static BoolS ScaSrcVerPlotRFSetup2Tone = false;
static BoolS ScaSrcVerPlotGeneratorOption2 = false;
static BoolS ScaSrcVerPlotAdjacentPortModuleEnabled = false;
static IntS ScaSrcVerPlotFrequencyRestriction = 1;
static IntS ScaSrcVerPlotLevelIndex =0;


static const int numScalarSourceVerifyLevels = 20;
static const float ScalarSourceFocusedFrequencyAccuracyTolerance = 1.5; // dBm  2011 Sep 09, change from 0.5 to 1.5 cb
static const float ScalarSourceDiagnosticFrequencyAccuracyTolerance = 1.5; // dBm  2011 Sep 09, change from 0.5 to 1.5 cb
static const float ScalarSourceInterpolationFrequencyAccuracyTolerance = 1.0; // dBm
static BoolS PrintDevelopmentEngineeringData = false;
static const bool PrintResolveErrorMessages = true;

RF32VerifyScalarSource::RF32VerifyScalarSource(){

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
}


void RF32VerifyScalarSource::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter( "ScaSrcVerSelectedPort",     "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter( "SelectedFreq",     "0.0=All, Num>0.0 the selected frequency only.", FloatS(0) );
    AddCharParameter( "DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter( "NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2.", IntS(2));
    AddCharParameter( "LimitLevelsAtNonDiagnosticFrequencies", "TRUE = Test Non Diagnostic Frequencies at fewer levels. FALSE = Test all frequencies at all levels.", BoolS(true));
    AddCharParameter( "ScaSrcVerEnablePlot", "TRUE = Enable Plotting, FALSE = Disable Plotting", BoolS(false));
	AddCharParameter( "ScaSrcVerPlotFrequencyRestriction", "1 = Diagnostic, 2 = Interpolation, 3 = Focus Frequencies", IntS(1));
	AddCharParameter( "ScaSrcVerPlotLevelIndex", "0-17, level = (10 dB - (3 dB * LevelIndex)), Except 17 is -40 dB, Only 0 or 17 for Focus Frequencies.", IntS(0));
	AddCharParameter( "ScaSrcVerPlotRFSetup2Tone", "TRUE = Plot 2TONE. FALSE = Plot CW.", BoolS(false));
	AddCharParameter( "ScaSrcVerPlotGeneratorOption2", "TRUE = Plot Generator Option 2. FALSE = Plot Generator Option 1.", BoolS(false));
	AddCharParameter( "ScaSrcVerPlotAdjacentPortModuleEnabled", "TRUE = Plot Adjacent Port Module Enabled. FALSE = Plot Adjacent Port Module Disabled.", BoolS(false));
}

void RF32VerifyScalarSource::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

// Populate Characterization Parameters from the UI
	if( !GetCharParameter ("ScaSrcVerEnablePlot", ScaSrcVerEnablePlot))
		cout<<"Internal Error: Characaterization Parameter ScaSrcVerEnablePlot not found, defaulting to " << ScaSrcVerEnablePlot << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrcVer_EnablePlot";
		ScaSrcVerEnablePlot = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace || ScaSrcVerEnablePlot!=false) cout << "\tScaSrcVerEnablePlot = " << ScaSrcVerEnablePlot <<  endl;

	if( !GetCharParameter ("ScaSrcVerPlotFrequencyRestriction", ScaSrcVerPlotFrequencyRestriction))
		cout<<"Internal Error: Characaterization Parameter ScaSrcVerPlotFrequencyRestriction not found, defaulting to " << ScaSrcVerPlotFrequencyRestriction << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrcVer_Plot_FrequencyRestriction";
		ScaSrcVerPlotFrequencyRestriction = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace || ScaSrcVerPlotFrequencyRestriction!=1) cout << "\tScaSrcVerPlotFrequencyRestriction = " << ScaSrcVerPlotFrequencyRestriction <<  endl;

	if( !GetCharParameter ("ScaSrcVerPlotLevelIndex", ScaSrcVerPlotLevelIndex))
		cout<<"Internal Error: Characaterization Parameter ScaSrcVerPlotLevelIndex not found, defaulting to " << ScaSrcVerPlotLevelIndex << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrcVer_Plot_LevelIndex";
		ScaSrcVerPlotLevelIndex = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace || ScaSrcVerPlotLevelIndex!=0) cout << "\tScaSrcVerPlotLevelIndex = " << ScaSrcVerPlotLevelIndex <<  endl;

	if( !GetCharParameter ("ScaSrcVerPlotRFSetup2Tone", ScaSrcVerPlotRFSetup2Tone))
		cout<<"Internal Error: Characaterization Parameter ScaSrcVerPlotRFSetup2Tone not found, defaulting to " << ScaSrcVerPlotRFSetup2Tone << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrcVer_Plot_RF_SETUP_2TONE";
		ScaSrcVerPlotRFSetup2Tone = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace || ScaSrcVerPlotRFSetup2Tone!=false) cout << "\tScaSrcVerPlotRFSetup2Tone = " << ScaSrcVerPlotRFSetup2Tone <<  endl;

	if( !GetCharParameter ("ScaSrcVerPlotGeneratorOption2", ScaSrcVerPlotGeneratorOption2))
		cout<<"Internal Error: Characaterization Parameter ScaSrcVerPlotGeneratorOption2 not found, defaulting to " << ScaSrcVerPlotGeneratorOption2 << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrcVer_Plot_GeneratorOption2";
		ScaSrcVerPlotGeneratorOption2 = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace || ScaSrcVerPlotGeneratorOption2!=false) cout << "\tScaSrcVerPlotGeneratorOption2 = " << ScaSrcVerPlotGeneratorOption2 <<  endl;

	if( !GetCharParameter ("ScaSrcVerPlotAdjacentPortModuleEnabled", ScaSrcVerPlotAdjacentPortModuleEnabled))
		cout<<"Internal Error: Characaterization Parameter ScaSrcVerPlotAdjacentPortModuleEnabled not found, defaulting to " << ScaSrcVerPlotAdjacentPortModuleEnabled << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrcVer_Plot_AdjacentPortModActive";
		ScaSrcVerPlotAdjacentPortModuleEnabled = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace || ScaSrcVerPlotAdjacentPortModuleEnabled!=false) cout << "\tScaSrcVerPlotAdjacentPortModuleEnabled = " << ScaSrcVerPlotAdjacentPortModuleEnabled <<  endl;


    if( !GetCharParameter ("ScaSrcVerSelectedPort", ScaSrcVerSelectedPort))
        cout<<"Internal Error: Characaterization Parameter ScaSrcVerSelectedPort not found, defaulting to " << ScaSrcVerSelectedPort << endl;
    if( UseOpToolOpVars ) { OpVarName = "ScaSrcVer_SelectedPort"; ScaSrcVerSelectedPort = GetInt_OpVar( OpVarName ); }
    if( ScaSrcVerSelectedPort<0 || ScaSrcVerSelectedPort>32 ) ScaSrcVerSelectedPort = 1;
    if( TaskTrace || ScaSrcVerSelectedPort!=0) cout << "\tScaSrcVerSelectedPort = " << ScaSrcVerSelectedPort <<  endl;


    if( !GetCharParameter ("SelectedFreq", SelectedFreq) )
        cout<<"Internal Error: Characaterization Parameter SelectedFreq not found, defaulting to " << SelectedFreq << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "ScaSrcVerSelectedFreq"; SelectedFreq = GetFloatOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedFreq<0.0  ) SelectedFreq = 0.0;
    if( TaskTrace || SelectedFreq!=0.0) cout << "\tSelectedFreq = " << SelectedFreq <<  endl;


	if( !GetCharParameter ("NumDebugFreqs", NumDebugFreqs))
		cout<<"Internal Error: Characaterization Parameter NumDebugFreqs not found, defaulting to " << NumDebugFreqs << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrcVer_NumDebugFreqs";
		NumDebugFreqs = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
    if( NumDebugFreqs<2 ) NumDebugFreqs=2;
	if( TaskTrace || NumDebugFreqs!=2) cout << "\tNumDebugFreqs = " << NumDebugFreqs <<  endl;

    if( !GetCharParameter ("DebugFreq", DebugFreq))
        cout<<"Internal Error: Characaterization Parameter DebugFreq not found, defaulting to " << DebugFreq << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "ScaSrcVer_DebugFreq";
        DebugFreq = GetFloatOpVar( OpVarName );
    }
    if( TaskTrace || DebugFreq!=0.0) cout << "\tDebugFreq = " << DebugFreq <<  endl;


	if( !GetCharParameter ("LimitLevelsAtNonDiagnosticFrequencies", LimitLevelsAtNonDiagnosticFrequencies) )
		cout<<"Internal Error: Characaterization Parameter LimitLevelsAtNonDiagnosticFrequencies not found, defaulting to " << LimitLevelsAtNonDiagnosticFrequencies << endl;
	if( UseOpToolOpVars )
	{
		OpVarName = "ScaSrcVer_LimitLevelsAtNonDiagnosticFrequencies";
		LimitLevelsAtNonDiagnosticFrequencies = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace || LimitLevelsAtNonDiagnosticFrequencies!=true) cout << "\tLimitLevelsAtNonDiagnosticFrequencies = " << LimitLevelsAtNonDiagnosticFrequencies <<  endl;

	// Correct incompatible or incorrect values
	if( ScaSrcVerPlotLevelIndex<0 || ScaSrcVerPlotLevelIndex>17 ) ScaSrcVerPlotLevelIndex = 0;
	if( (ScaSrcVerPlotFrequencyRestriction == 3) && (ScaSrcVerPlotLevelIndex != 0) && (ScaSrcVerPlotLevelIndex != 17) ) ScaSrcVerPlotLevelIndex = 0;
	if( ScaSrcVerPlotFrequencyRestriction<1 || ScaSrcVerPlotFrequencyRestriction>3 ) ScaSrcVerPlotFrequencyRestriction = 1;
	if(ScaSrcVerPlotRFSetup2Tone) {
		m_PlotTitleSetupModeString = "2Tone";
	}
	else {
		m_PlotTitleSetupModeString = "CW";
	}
	if(ScaSrcVerPlotAdjacentPortModuleEnabled) {
		m_PlotTitleAdjacentPortModuleStateString = "Active";
	}
	else {
		m_PlotTitleAdjacentPortModuleStateString = "Disabled";
	}
/*	cout << "ScaSrcVerEnablePlot: " << ScaSrcVerEnablePlot << endl;
	cout << "ScaSrcVerPlotFrequencyRestriction: " << ScaSrcVerPlotFrequencyRestriction << endl;
	cout << "ScaSrcVerPlotLevelIndex: " << ScaSrcVerPlotLevelIndex << endl;
	cout << "ScaSrcVerPlotRFSetup2Tone: " << ScaSrcVerPlotRFSetup2Tone << endl;
	cout << "ScaSrcVerPlotGeneratorOption2: " << ScaSrcVerPlotGeneratorOption2 << endl;
	cout << "ScaSrcVerPlotAdjacentPortModuleEnabled: " << ScaSrcVerPlotAdjacentPortModuleEnabled << endl;
 */

    UseDebugFreq = ( DebugFreq>=10.0e6 );
    if( TaskTrace )	cout << "\tUseDebugFreq = " << UseDebugFreq << endl;

}
void RF32VerifyScalarSource::DCVTaskExecute()        // Used to execute a Task
{
	// SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

	TaskPass = true;

		//Lower delays in simulation
	if (using_sim) {
		ALBConnectDelay = 0.0;
		ExtMeterDelay = 0.0001;
	}

  //  ExtMeterDelay = 0.10;

	// Basic task attributes
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // Clear the plot array when plotting
	if( ScaSrcVerEnablePlot==true)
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
	RF.SetAutoCalLoadBoardExternalSourceOff();

	pDatalogger->DLogTestTitle("RF32VerifyScalarSource");
	// Verify for Diagnostic frequencies
    if( TaskTrace )	cout << "\tScalar Source Verify Core: DIAGNOSTIC_FREQUENCY_LIST " << endl;
	ScalarSourceVerifyCore(DIAGNOSTIC_FREQUENCY_LIST);// 2/28/2012, Only one call to ScalarSourceVerifyCore() is made, for all frequencies.  The argument is not used.
	// Verify for Interpolation frequencies
//	ScalarSourceVerifyCore(INTERPOLATION_FREQUENCY_LIST);
	// Verify for Fosused frequencies
//	ScalarSourceVerifyCore(RF_FREQUENCY_LIST);
}

void RF32VerifyScalarSource::ScalarSourceVerifyCore(RFPortListRestrictionS  FreqRestriction)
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

    // debug variables
//    double d_refpwr = 0.0;
//   double d_msrpwr = 0.0;
//    double d_dltpwr = 0.0;
//    double d_level = 0.0;
//    int d_pacode = 0;
//    FILE * pFile;
//    pFile = fopen ("/tmp/RF32Stg5Data.csv","w");

    if( TaskTrace )	cout << "\tScalarSourceVerifyCore: Entering For RFSetupModeIndex" << endl;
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
		if( (ScaSrcVerEnablePlot) &&  (  (RFSetup == RF_SOURCE_2TONE) != ScaSrcVerPlotRFSetup2Tone  ) ){
			continue;
		}


        if( TaskTrace )	cout << "\tEngineeringCalMode=" << EngineeringCalMode << endl;
        if( TaskTrace )	cout << "\tEngineeringCalModeString=" << EngineeringCalModeString << endl;

PreviousCalMode = EngineeringCalMode;
pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );
PortFrequencyStructurelistSerial = *pRF32CalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP);

pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
		pDatalogger->DLogTestMessage(1, EngineeringCalModeString );
		if( TaskTrace ) pDatalogger->DLogTestMessage(1, "SERIAL" ); else pDatalogger->DLogTestMessage(1, "PARALLEL" );

        if( TaskTrace )	cout << "\tGetting PortFrequencyStructurelist " << endl;
		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP);
		int portcount = 0;

        if( TaskTrace )	cout << "\tEntering PortList Loop" << endl;
		for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator)
		{
            if( TaskTrace )	cout << "\tLOOP Frequency structure List" << endl;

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
                    if( TaskTrace ) cout << "\t(*PortFrequencyStructurelistIterator).FrequencyList[" << fIndex << "] = " << (*PortFrequencyStructurelistIterator).FrequencyList[fIndex] << endl;
                }
            }
            if( TaskTrace )	cout << "\t(*PortFrequencyStructurelistIterator).FrequencyList = " << (*PortFrequencyStructurelistIterator).FrequencyList << endl;

			SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
            if( TaskTrace ) cout << "\tSourcePorts=" << SourcePorts << endl;

			// Reset the Sources and DSA'a to remove any artifacts from the verify of the last Port set
            RF.Initialize(RF_INITIALIZE_PARTIAL);
            if(!using_sim) TIME.Wait( 3e-3 );

			if (++portcount < 2) {
//				continue;  // Use this to restrict operation to a subset of Port groups
			}
			if (portcount > 2) {
//				continue;  // Use this to restrict operation to a subset of Port groups
			}

            // Allow for selecting an individual port (skip non-selected port)
            PinM srcPort1 = SourcePorts[0];
            PinM srcPort2 = SourcePorts[0];
            IntS numsrcPorts = SourcePorts.GetNumPins();
            if(numsrcPorts>1) srcPort2 = SourcePorts[1];
            IntS Port1Num=IntS(GetChanFromPinM(srcPort1));
            IntS Port2Num=IntS(GetChanFromPinM(srcPort2));
            bool isScaSrcVerSelectedPort = ( ScaSrcVerSelectedPort==IntS(GetChanFromPinM(srcPort1)) || ScaSrcVerSelectedPort==IntS(GetChanFromPinM(srcPort2)) );
            if( TaskTrace )	cout << "\tisScaSrcVerSelectedPort = " << isScaSrcVerSelectedPort << endl;
    		if( ScaSrcVerSelectedPort!=0  && !isScaSrcVerSelectedPort  )
            {
                cout << "Skipping Ports " << SourcePorts << endl;
                continue;
            }

			AdjacentPorts = (*PortFrequencyStructurelistIterator).AdjacentPorts;
			if( TaskTrace ) cout << "\tAdjacentPorts=" << AdjacentPorts << endl;

			numPorts = SourcePorts.GetNumPins();
            if( TaskTrace ) cout << "\tnumPorts=" << numPorts << endl;
			FloatM1D MeasuredPowers(numPorts);

			if( TaskTrace )	cout << "\tEntering Generator Loop" << endl;
			for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex)
			{
				if(GeneratorIndex == 2)
				{
//					continue; // ****************************************************for debug
				}
				m_GeneratorOption = (RFSetup == RF_SOURCE_CW) ? GeneratorIndex : (UnsignedS)1; // Only for RF_SOURCE_CW, the generator-under-cal is selected by GeneratorOption
				m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);

				// If Plotting, only run the generator option that's being plotted
				if( (ScaSrcVerEnablePlot) &&  (  (GeneratorIndex == ((UnsignedS)2)) != ScaSrcVerPlotGeneratorOption2  ) )
				{
					continue;
				}

				// Only test 2Tone mode for generator index 1
				if((GeneratorIndex == 2) && (RFSetup == RF_SOURCE_2TONE))
				{
					continue;
				}

				if( TaskTrace )	cout << "\tEntering Adjacent Port Loop" << endl;
				for (AdjacentPortModuleState = RF_ADJACENT_PORT_MODULE_DISABLED; AdjacentPortModuleState <= RF_ADJACENT_PORT_MODULE_ACTIVE; AdjacentPortModuleState++)
				{
					m_AdjacentPortModuleStateText = (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) ? "AdjPortModACTIVE  " : "AdjPortModDISABLED";

					// If Plotting, only run the AdjacentPortModuleState that's being plotted
					if( (ScaSrcVerEnablePlot) &&  (  (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) != ScaSrcVerPlotAdjacentPortModuleEnabled  ) )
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
						RFDIAG.DefineSetup("Setup", SourcePorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);
					}
					RFDIAG.ResolveSetup("Setup");
					if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) {
						return;
					}
					// connect the power sensor on loadboard
					RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RF_AUTOCAL_POWER_SENSOR);
					TIME.Wait(ALBConnectDelay);

					if( TaskTrace )	cout << "\tEntering Frequency Loop" << endl;
					for (FrequencyIndex = 0 ; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize() ; FrequencyIndex++)
					{
						m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
						FrequencyDouble = m_FrequencyFloatM[SITE_1];

                        // Skip Frequency if not selected
                        FloatS freqS = (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][FrequencyIndex];
                        bool isSelectedFreq = ( SelectedFreq==freqS );
                        if( SelectedFreq!=0.0 && !isSelectedFreq )
                        {
                            cout << "Skipping Frequency " << freqS << endl;
                            continue;
                        }

						// skip frequencies over 6GHz
                        if (FrequencyDouble > 6.0e9)
						{
							continue;
						}

						// handle the diagnostic frequencies
						m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble/1.0e6 ));
						if( (FrequencyDouble == 1.0e7) || (FrequencyDouble == 1000.0e6) || (FrequencyDouble == 2000.0e6) || (FrequencyDouble == 4000.0e6) || (FrequencyDouble == 6.0e9) )
						{ // for diagnostic freqs
							InitialLevelIndex = 0;
							LevelIndexIncrement = 1;
						}
						else
						{ // for non-diagnostic freqs
							if(LimitLevelsAtNonDiagnosticFrequencies)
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

						if( TaskTrace )	cout << "\tEntering Level Loop" << endl;
						for(LevelIndex = InitialLevelIndex; LevelIndex < numScalarSourceVerifyLevels; LevelIndex += LevelIndexIncrement)
						{
							m_LevelTestIDIndex = LevelIndex;

							// If Plotting, only run the level index that's being plotted
							if( (ScaSrcVerEnablePlot) &&  (LevelIndex != ScaSrcVerPlotLevelIndex) )
							{
								continue;
							}

							level = ScalarSourceVerifyLevels[LevelIndex];
							level2Tone = level - 3.0;


                            if( TaskTrace ) cout << "\t   RF.SetSource ( " << SourcePlusAnyAdjacentPorts << ", " << (FloatM)level << ", " << m_FrequencyFloatM << ", " << RF_PERFORMANCE_HIGH_LINEARITY << ");" << endl;
							// set HIGH_LINEARITY mode by default
							RFPerformanceS performance = RF_PERFORMANCE_HIGH_LINEARITY;
							if( Enable_HIGH_SNR == true ) performance = RF_PERFORMANCE_HIGH_SNR;

							if (RFSetup == RF_SOURCE_CW)
							{ // Ver the generator selected by GeneratorOption

								RF.SetSource (SourcePlusAnyAdjacentPorts, (FloatM)level, m_FrequencyFloatM, performance);
								GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);

								// PA CHARACTERIZATION
                                //d_level = level;
							}
							else
							{ // RFSetup == RF_SOURCE_2TONE, Ver both generators
								FloatM freq2M = (m_FrequencyFloatM > 1.2e7) ? (m_FrequencyFloatM - 1.0e6) : (m_FrequencyFloatM + 1.0e6);

								RF.SetSource( SourcePlusAnyAdjacentPorts, level2Tone, m_FrequencyFloatM, level2Tone, freq2M, performance);
								Tone1Generators = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
								Tone2Generators = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);

								// PA CHARACTERIZATION
                                //d_level = level2Tone;
							}


// PA CHARACTERIZATION LOOPS THROUGH 128 PA CODES AFTER FIRST PASS
//fprintf(pFile, "\n\n");
//fprintf(pFile, "lI,  d_level,  d_pacode,  d_msrpwr,  d_refpwr,  d_dltpwr \n")
//int d_paloop = 0;
//while ( d_paloop < 1) //128 ) //
//{
//   if ( d_paloop > 0 )
//   {
//       d_pacode = 256 - d_paloop; // 255..175
//       cout << "d_pacode=" << d_pacode << endl;
//
//       utl_IPinML iPorts;
//       utl_IPinMLIter iPortsIterator;
//       iPorts = UTL_GetInternalPinML( SourcePlusAnyAdjacentPorts ); //  SourcePorts);
//
//       int PortIndex;
//       for( PortIndex = 0, iPortsIterator = iPorts.Begin(); PortIndex < numPorts; PortIndex++, iPortsIterator++ )
//       {
//           UnsignedS Brick = (UnsignedS)RF32_BRICK_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
//           UnsignedS Module = (UnsignedS)RF32_PORT_MOD_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
//
//           RFDIAG.SetPortDigPot(   Brick, Module, RF_PORT_DIG_POT_1_CH_2, d_pacode);
//       }
//   }
//   else
//   {
//       //cout << "\nd_pacode=CALCODE" << endl;
//   }


							TIME.Wait( ExtMeterDelay );

                            if(RFDumpTrace)
                                for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                                 RFDIAG.Dump(brick);

							RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, FloatM1D(numPorts, (FloatM)level),
																FloatM1D(numPorts, m_FrequencyFloatM),
																MeasuredPowers, FloatM1D(numPorts, (FloatM)level));

// PA CHARACTERIZATION
//    if ( d_paloop >0 )
//    {
//        if ( d_paloop == 1 )
//        {
//            d_refpwr = d_msrpwr = (double)(MeasuredPowers[SITE_1][0]);
//        }
//        else
//        {
//            d_msrpwr = (double)(MeasuredPowers[SITE_1][0]);
//        }
//    }
//    else
//    {
//        d_refpwr = d_msrpwr = (double)(MeasuredPowers[SITE_1][0]);
//    }
//    d_dltpwr = d_msrpwr - d_refpwr;
//    fprintf(pFile, "%d,  %f,  %d,  %f,  %f,  %f  \n", (int)(LevelIndex), d_level, d_pacode, d_msrpwr, d_refpwr, d_dltpwr );

							if (using_sim)
							{
								MeasuredPowers = FloatM1D(numPorts, (FloatM)level);
							}

							// DLog MeasuredPowers
							m_TestedQuantityTestIDIndex = RF_SCALAR_SOURCE_VERIFY_TEST_POWER;
							sourcePaths = RFDIAG.GetSourcePath(SourcePorts);
                            if( TaskTrace ) cout << "\tnumPorts=" << numPorts << endl;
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

                                     if( TaskTrace ) cout <<"\tSearching for Frequency: "<< (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex] << "\t on port : " << dlogPort<<endl;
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
                                if( TaskTrace ) cout <<"\tFound Frequency = "<< foundFrequency <<endl;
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
                                float freq = m_FrequencyFloatM[SITE_1];
								ScalarSourceAccuracyTolerance = RF32SourceVerifyGetTolerance( RFSetup == RF_SOURCE_CW, freq, level, (RF_ADJACENT_PORT_MODULE)AdjacentPortModuleState);

								if(RFSetup == RF_SOURCE_CW)
								{
									// Generate a comment string for CW mode
									IO.Print(commentString, "%4.0fMHz %s %s Path%d G%i",
											 m_FrequencyFloatM / 1.0e6, m_setupModeString,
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
											 m_FrequencyFloatM / 1.0e6, m_setupModeString,
											 m_AdjacentPortModuleStateText, SourcePathIntS, m_PlotTitleTone1GeneratorNumber, m_PlotTitleTone2GeneratorNumber);
								}

								// test ID
								m_BrickTestIDIndex = (IntS(GetChanFromPinM(SourcePorts[DLogIndex])) % 2);
								testID = GetTestID();

								// datalog
								TaskPass &= pDatalogger->DLog(testID,
                                                              SourcePorts[DLogIndex],
                                                              MeasuredPowers[SITE_1][DLogIndex],
                                                              level,
																 level - ScalarSourceAccuracyTolerance,
																 level + ScalarSourceAccuracyTolerance,
                                                              DLOG_SCALE_NONE,
                                                              DLOG_UNIT_DBM,
                                                              commentString,
                                                              3,
                                                              STDF_RATIO_LINEAR);
								// collect the plot data
								if(
								   (ScaSrcVerEnablePlot) &&
								   ((RFSetup == RF_SOURCE_2TONE) == ScaSrcVerPlotRFSetup2Tone) &&
								   ((RFSetup == RF_SOURCE_2TONE) || ((GeneratorIndex == ((UnsignedS)2)) == ScaSrcVerPlotGeneratorOption2)) &&
								   (LevelIndex == ScaSrcVerPlotLevelIndex) &&
								   ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) == ScaSrcVerPlotAdjacentPortModuleEnabled)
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
									ScaSrcVerArray[dlogPortNum][m_FrequencyTestIDIndex]       = MeasuredPowers[SITE_1][DLogIndex];		   // y-axis dig power factor
									ScaSrcVerArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = level - ScalarSourceAccuracyTolerance;  // x-axis frequency
									ScaSrcVerArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = level + ScalarSourceAccuracyTolerance;  // x-axis frequency
								}

                                // Check for reset until generic datalogger or system throws an exception
                                if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
							}

// PA CHARACTERIZATION
//   d_paloop += 1;
// } //while ( d_paloop

						} // end for(LevelIndex
                        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of levels

					} // end for (FrequencyIndex

				} // end for (AdjacentPortModuleState

			} // end for (GeneratorIndex
			RF.Terminate(SourcePorts);

		} // end for (PortFrequencyStructurelistIterator

	} // end for (RFSetup

	// plot
	if( ScaSrcVerEnablePlot)
	{
		PlotFloatS2DArray( ScaSrcVerArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
						   StringS("ScaSrcVerArray"),				// plotFileName,
						   GetExternalName() + m_PlotTitleString,	// plotTitle,
								   StringS("Frequency(Hz)"),	// XLabel,
						   StringS("Measured Power(dBm)"),		// YLabel,
						   StringS("Tester,Time&Date"),			// Series Description
						   StringS("RF32_"),					// SeriesPrefix,
						   true, 0 );
	}

// PA CHARACTERIZATION
//    fclose( pFile);

	return;
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyScalarSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void RF32VerifyScalarSource::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

unsigned int RF32VerifyScalarSource::GetTestID() {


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

BoolS RF32VerifyScalarSource::ResolveSuccessful(bool printResolveErrorMessages, const char* fileName, unsigned line) {
	BoolS setupResolved = RFDIAG.GetSetupResolved();
	if (!setupResolved && printResolveErrorMessages) {
		cout << "Call to RFDIAG.ResolveSetup() failed at line " << line << " of file: " << fileName << endl;
	}
	return setupResolved;
}



UDSTASK_CLASS(RF32VerifyScalarSource)


