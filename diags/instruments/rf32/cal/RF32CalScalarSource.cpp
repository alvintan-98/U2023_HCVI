// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarSource.cpp
// Description: RF32 DCV source file
// 

#include <math.h>
#include "RF32CalScalarSource.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]
#include <map>
/*
//Debug syntax examples
//RFDIAG.SetDebug(RF_DEBUG_INFO);
//RFDIAG.SetDebug(RF_DEBUG_OFF);
//RFDIAG.Dump(1); // brick
//RFDIAG.DumpMux(1, 1);
//RFDIAG.DumpMux(1, 2);
//RFDIAG.DumpPort(1, 1);
//RFDIAG.DumpPort(1, 2);
//RFDIAG.DumpPort(1, 3);
//RFDIAG.DumpPort(1, 4);

TestIDIndices:
FrequencyTestIDIndex							range = 10 - 8000	TestID Multiplication = *1
ToneModeTestIDIndex								range = 0 - 1		TestID Multiplication = *10,000
GeneratorOptionTestIDIndex						range = 0 - 1		TestID Multiplication = *20,000
AdjacentPortModuleStateTestIDIndex				range = 0 - 1		TestID Multiplication = *40,000
TestedQuantityTestIDIndex (power, gain)			range = 0 - 1		TestID Multiplication = *100,000

ReferencePathTestIDIndex 0(none),1,4,11,12		range = 0 - 8		TestID Multiplication = *1,000,000
ChildPathTestIDIndex 0(none),2,3,4,6,8,11,12,18	range = 0 - 9		TestID Multiplication = *10,000,000
*/
using namespace DCV;
using namespace std;

static int gPlotArrayWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = 8000;    // 8GHz/1MHz = 8000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 8000=8GHz..8.001GHz
static double gPlotArrayEmptyVal = 0.0;
// static int gNumPlotArrays = 7;
static FloatS2D StageArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static StringS1D PlotGeneratorNumberStringArray(gPlotArrayWidth, "");


const int NumberOfScalarSourceCalSecondaryRefefencePaths = 4;
const int NumberOfScalarSourcePaths = 18;
const IntS PAGainDigipotReferenceCodeIntS=0xFF; // 255   Note: Both IntS and UnsignedM types of PAGainDigipotReferenceCode are needed
const UnsignedM PAGainDigipotReferenceCode=0xFF; // 255  Note: Both IntS and UnsignedM types of PAGainDigipotReferenceCode are needed
const UnsignedM PAGainDigipotMinimumCode=0x80; //128
const float NominalInternalDsa4LSBRelativeGain = 0.0; // dB
const unsigned LowestNonReferenceOutputDSACodeScalarSourceCal = 0x0;
const unsigned HighestNonReferenceOutputDSACodeScalarSourceCal = 0x7F;
const bool PrintResolveErrorMessages = true;

RF32CalScalarSource::RF32CalScalarSource()
{
	SecondaryReferencePathsScalarSourceCal.Resize(NumberOfScalarSourcePaths);
	SecondaryReferencePathsScalarSourceCal[0] = RF_SRC_PATH_1;
	SecondaryReferencePathsScalarSourceCal[1] = RF_SRC_PATH_4;
	SecondaryReferencePathsScalarSourceCal[2] = RF_SRC_PATH_11;
	SecondaryReferencePathsScalarSourceCal[3] = RF_SRC_PATH_12;

	ChildPathNominalGainRelativeToParentPath[RF_SRC_PATH_1] = 0.0; // dB
	ChildPathNominalGainRelativeToParentPath[RF_SRC_PATH_2] = -8.0; // dB
	ChildPathNominalGainRelativeToParentPath[RF_SRC_PATH_3] = -4.0;
	ChildPathNominalGainRelativeToParentPath[RF_SRC_PATH_6] = -4.0;
	ChildPathNominalGainRelativeToParentPath[RF_SRC_PATH_8] = -8.0;
	ChildPathNominalGainRelativeToParentPath[RF_SRC_PATH_18] = -28.0;

	m_PAGainModel[255] =  0.000;
	m_PAGainModel[254] = -0.005;
	m_PAGainModel[253] = -0.006;
	m_PAGainModel[252] = -0.006;
	m_PAGainModel[251] = -0.006;
	m_PAGainModel[250] = -0.008;
	m_PAGainModel[249] = -0.007;
	m_PAGainModel[248] = -0.010;
	m_PAGainModel[247] = -0.011;
	m_PAGainModel[246] = -0.014;
	m_PAGainModel[245] = -0.008;
	m_PAGainModel[244] = -0.014;
	m_PAGainModel[243] = -0.015;
	m_PAGainModel[242] = -0.015;
	m_PAGainModel[241] = -0.014;
	m_PAGainModel[240] = -0.012;
	m_PAGainModel[239] = -0.014;
	m_PAGainModel[238] = -0.016;
	m_PAGainModel[237] = -0.021;
	m_PAGainModel[236] = -0.018;
	m_PAGainModel[235] = -0.018;
	m_PAGainModel[234] = -0.024;
	m_PAGainModel[233] = -0.019;
	m_PAGainModel[232] = -0.021;
	m_PAGainModel[231] = -0.023;
	m_PAGainModel[230] = -0.025;
	m_PAGainModel[229] = -0.024;
	m_PAGainModel[228] = -0.025;
	m_PAGainModel[227] = -0.028;
	m_PAGainModel[226] = -0.032;
	m_PAGainModel[225] = -0.032;
	m_PAGainModel[224] = -0.037;
	m_PAGainModel[223] = -0.034;
	m_PAGainModel[222] = -0.035;
	m_PAGainModel[221] = -0.033;
	m_PAGainModel[220] = -0.037;
	m_PAGainModel[219] = -0.041;
	m_PAGainModel[218] = -0.043;
	m_PAGainModel[217] = -0.046;
	m_PAGainModel[216] = -0.046;
	m_PAGainModel[215] = -0.051;
	m_PAGainModel[214] = -0.055;
	m_PAGainModel[213] = -0.055;
	m_PAGainModel[212] = -0.059;
	m_PAGainModel[211] = -0.064;
	m_PAGainModel[210] = -0.065;
	m_PAGainModel[209] = -0.069;
	m_PAGainModel[208] = -0.069;
	m_PAGainModel[207] = -0.074;
	m_PAGainModel[206] = -0.077;
	m_PAGainModel[205] = -0.080;
	m_PAGainModel[204] = -0.085;
	m_PAGainModel[203] = -0.091;
	m_PAGainModel[202] = -0.097;
	m_PAGainModel[201] = -0.099;
	m_PAGainModel[200] = -0.105;
	m_PAGainModel[199] = -0.104;
	m_PAGainModel[198] = -0.116;
	m_PAGainModel[197] = -0.119;
	m_PAGainModel[196] = -0.127;
	m_PAGainModel[195] = -0.127;
	m_PAGainModel[194] = -0.136;
	m_PAGainModel[193] = -0.140;
	m_PAGainModel[192] = -0.149;
	m_PAGainModel[191] = -0.153;
	m_PAGainModel[190] = -0.159;
	m_PAGainModel[189] = -0.164;
	m_PAGainModel[188] = -0.173;
	m_PAGainModel[187] = -0.180;
	m_PAGainModel[186] = -0.188;
	m_PAGainModel[185] = -0.197;
	m_PAGainModel[184] = -0.206;
	m_PAGainModel[183] = -0.214;
	m_PAGainModel[182] = -0.218;
	m_PAGainModel[181] = -0.229;
	m_PAGainModel[180] = -0.240;
	m_PAGainModel[179] = -0.248;
	m_PAGainModel[178] = -0.261;
	m_PAGainModel[177] = -0.272;
	m_PAGainModel[176] = -0.281;
	m_PAGainModel[175] = -0.288;
	m_PAGainModel[174] = -0.302;
	m_PAGainModel[173] = -0.315;
	m_PAGainModel[172] = -0.329;
	m_PAGainModel[171] = -0.341;
	m_PAGainModel[170] = -0.353;
	m_PAGainModel[169] = -0.368;
	m_PAGainModel[168] = -0.384;
	m_PAGainModel[167] = -0.399;
	m_PAGainModel[166] = -0.417;
	m_PAGainModel[165] = -0.434;
	m_PAGainModel[164] = -0.456;
	m_PAGainModel[163] = -0.475;
	m_PAGainModel[162] = -0.502;
	m_PAGainModel[161] = -0.526;
	m_PAGainModel[160] = -0.549;
	m_PAGainModel[159] = -0.569;
	m_PAGainModel[158] = -0.601;
	m_PAGainModel[157] = -0.632;
	m_PAGainModel[156] = -0.663;
	m_PAGainModel[155] = -0.700;
	m_PAGainModel[154] = -0.738;
	m_PAGainModel[153] = -0.783;
	m_PAGainModel[152] = -0.829;
	m_PAGainModel[151] = -0.870;
	m_PAGainModel[150] = -0.922;
	m_PAGainModel[149] = -0.979;
	m_PAGainModel[148] = -1.040;
	m_PAGainModel[147] = -1.102;
	m_PAGainModel[146] = -1.172;
	m_PAGainModel[145] = -1.244;
	m_PAGainModel[144] = -1.326;
	m_PAGainModel[143] = -1.388;
	m_PAGainModel[142] = -1.480;
	m_PAGainModel[141] = -1.575;
	m_PAGainModel[140] = -1.674;
	m_PAGainModel[139] = -1.773;
	m_PAGainModel[138] = -1.885;
	m_PAGainModel[137] = -2.003;
	m_PAGainModel[136] = -2.122;
	m_PAGainModel[135] = -2.224;
	m_PAGainModel[134] = -2.351;
	m_PAGainModel[133] = -2.495;
	m_PAGainModel[132] = -2.631;
	m_PAGainModel[131] = -2.783;
	m_PAGainModel[130] = -2.939;
	m_PAGainModel[129] = -3.098;
	m_PAGainModel[128] = -3.260;
}
													 
void RF32CalScalarSource::InitParams(){              // Used to initialize Task data
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
	// characterization parameters added here.
	AddCharParameter( "Is2ndGenBrick", "TRUE = Configure Code for Second Gen Brick., FALSE = Configure Code for First Gen Brick.", BoolS(true));
	AddCharParameter( "PrintExecutionTimeData", "TRUE = Enable the printing of execution-time data.", BoolS(true));
	AddCharParameter( "PrintDevelopmentEngineeringData", "TRUE = Enable the printing of engineering data.", BoolS(false));
	AddCharParameter( "EnableSingleStagePlot", "TRUE = Enable Execution and Plotting of a Single Stage.", BoolS(false));
	AddCharParameter( "PlotFileNameSuffix", "May be 0 or any positive integer.", IntS(0));
	AddCharParameter( "StageToRun", "7 = All Stages, Num 0-6 = Single Stage.", IntS(7));
	AddCharParameter( "PlotRFSetup2Tone", "TRUE = Plot only RF_SETUP_2TONE. FALSE = Plot only RF_SETUP_CW.", BoolS(false));
	AddCharParameter( "PlotGeneratorOption2", "TRUE = Plot only Generator Option 2. FALSE = Plot only Generator Option 1.", BoolS(false));
	AddCharParameter( "PlotAdjacentPortModuleEnabled", "TRUE = Plot only Adjacent Port Module Enabled. FALSE = Plot only Adjacent Port Module Disabled.", BoolS(false));
	AddCharParameter( "PlotOutputDSACode", "Num 0-127 = DSA Code.", IntS(16));
	AddCharParameter( "PlotPADigipotCode", "Num 128-255 = Digipot Code.", IntS(128));
	AddCharParameter( "PlotPath", "Num = Path. Paths 4, 11 and 12 are valid for Stage 2. Paths 2, 3, 6, 8 and 18 are valid for Stage 4.", IntS(4));
	AddCharParameter( "NumDebugFreqs", "Num=10MHz + N between 10MHz to 6GHz, -1=5 diag freqs, -2=Jim Morse freqs.", IntS(0));
}

void RF32CalScalarSource::TaskSetup(){                // Hardware setup
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

// Populate Task Parameters
	if( !GetTaskParameter( "ScalarSourcePath1GainTolerance", ScalarSourcePath1GainTolerance, 12.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourcePath1GainTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourcePath1GainTolerance = " << ScalarSourcePath1GainTolerance << endl;

	if( !GetTaskParameter( "ScalarSourcePath1PowerTolerance", ScalarSourcePath1PowerTolerance, 16.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourcePath1PowerTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourcePath1PowerTolerance = " << ScalarSourcePath1PowerTolerance << endl;

	if( !GetTaskParameter( "ScalarSourceMeasuredPathPowerTolerance", ScalarSourceMeasuredPathPowerTolerance, 16.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceMeasuredPathPowerTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceMeasuredPathPowerTolerance = " << ScalarSourceMeasuredPathPowerTolerance << endl;

	if( !GetTaskParameter( "ScalarSourcePathPowerRelativeToPath1Tolerance", ScalarSourcePathPowerRelativeToPath1Tolerance, 12.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourcePathPowerRelativeToPath1Tolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourcePathPowerRelativeToPath1Tolerance = " << ScalarSourcePathPowerRelativeToPath1Tolerance << endl;

	if( !GetTaskParameter( "ScalarSourceOutputDSAGainTolerance", ScalarSourceOutputDSAGainTolerance, 4.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceOutputDSAGainTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceOutputDSAGainTolerance = " << ScalarSourceOutputDSAGainTolerance << endl;

	if( !GetTaskParameter( "ScalarSourceIncidentPathGainTolerance", ScalarSourceIncidentPathGainTolerance, 12.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceIncidentPathGainTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceIncidentPathGainTolerance = " << ScalarSourceIncidentPathGainTolerance << endl;

	if( !GetTaskParameter( "ScalarSourceChildPathPowerRelativeToRefTolerance", ScalarSourceChildPathPowerRelativeToRefTolerance, 12.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceChildPathPowerRelativeToRefTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceChildPathPowerRelativeToRefTolerance = " << ScalarSourceChildPathPowerRelativeToRefTolerance << endl;

	if( !GetTaskParameter( "ScalarSourceInternalDsa4LSBRelativeGainTolerance", ScalarSourceInternalDsa4LSBRelativeGainTolerance, 4.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceInternalDsa4LSBRelativeGainTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceInternalDsa4LSBRelativeGainTolerance = " << ScalarSourceInternalDsa4LSBRelativeGainTolerance << endl;

	if( !GetTaskParameter( "ScalarSourcePARelativeGainTolerance", ScalarSourcePARelativeGainTolerance, 3.0) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourcePARelativeGainTolerance missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourcePARelativeGainTolerance = " << ScalarSourcePARelativeGainTolerance << endl;

	if( !GetTaskParameter( "ScalarSourceAutoLoadBoardDelay", ScalarSourceAutoLoadBoardDelay, 0.1) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceAutoLoadBoardDelay missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceAutoLoadBoardDelay = " << ScalarSourceAutoLoadBoardDelay << endl;

	if( !GetTaskParameter( "ScalarSourceDelayBetweenPrepareAndStartMeasure", ScalarSourceDelayBetweenPrepareAndStartMeasure, 0.005) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceDelayBetweenPrepareAndStartMeasure missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceDelayBetweenPrepareAndStartMeasure = " << ScalarSourceDelayBetweenPrepareAndStartMeasure << endl;

	if( !GetTaskParameter( "ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter", ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter, 0.005) )
		cout << "Shouldn't get here: Characterization parameter ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter missing from XML file." << endl;
	if( TaskTrace ) cout << "ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter = " << ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter << endl;

// Populate Characterization Parameters from the UI
	if( !GetCharParameter ("PrintExecutionTimeData", PrintExecutionTimeData))
		cout<<"Internal Error: Characaterization Parameter PrintExecutionTimeData not found, defaulting to " << PrintExecutionTimeData << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_PrintExecutionTimeData"; 
		PrintExecutionTimeData = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "PrintExecutionTimeData = " << PrintExecutionTimeData <<  endl;

	if( !GetCharParameter ("PrintDevelopmentEngineeringData", PrintDevelopmentEngineeringData))
		cout<<"Internal Error: Characaterization Parameter PrintDevelopmentEngineeringData not found, defaulting to " << PrintDevelopmentEngineeringData << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_PrintDevelopmentEngData"; 
		PrintDevelopmentEngineeringData = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "PrintDevelopmentEngineeringData = " << PrintDevelopmentEngineeringData <<  endl;

	if( !GetCharParameter ("EnableSingleStagePlot", EnableSingleStagePlot))
		cout<<"Internal Error: Characaterization Parameter EnableSingleStagePlot not found, defaulting to " << EnableSingleStagePlot << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_PlotSingleStage"; 
		EnableSingleStagePlot = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "EnableSingleStagePlot = " << EnableSingleStagePlot <<  endl;

	if( !GetCharParameter ("Is2ndGenBrick", Is2ndGenBrick))
		cout<<"Internal Error: Characaterization Parameter Is2ndGenBrick not found, defaulting to " << Is2ndGenBrick << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_IsASecondGenBrick"; 
		Is2ndGenBrick = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "Is2ndGenBrick = " << Is2ndGenBrick <<  endl;

	if( !GetCharParameter ("PlotFileNameSuffix", StageToRun))
		cout<<"Internal Error: Characaterization Parameter PlotFileNameSuffix not found, defaulting to " << PlotFileNameSuffix << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_PlotFileNameSuffix"; 
		PlotFileNameSuffix = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( PlotFileNameSuffix<0) PlotFileNameSuffix = 0;
	if( TaskTrace ) cout << "PlotFileNameSuffix = " << PlotFileNameSuffix <<  endl;

	if( !GetCharParameter ("StageToRun", StageToRun))
		cout<<"Internal Error: Characaterization Parameter StageToRun not found, defaulting to " << StageToRun << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_StageToRun"; 
		StageToRun = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( StageToRun<0 || StageToRun>6 ) StageToRun = 7;
	if( TaskTrace ) cout << "StageToRun = " << StageToRun <<  endl;

	if( !GetCharParameter ("PlotRFSetup2Tone", PlotRFSetup2Tone))
		cout<<"Internal Error: Characaterization Parameter PlotRFSetup2Tone not found, defaulting to " << PlotRFSetup2Tone << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_Plot_RF_SETUP_2TONE"; 
		PlotRFSetup2Tone = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "PlotRFSetup2Tone = " << PlotRFSetup2Tone <<  endl;

	if( !GetCharParameter ("PlotGeneratorOption2", PlotGeneratorOption2))
		cout<<"Internal Error: Characaterization Parameter PlotGeneratorOption2 not found, defaulting to " << PlotGeneratorOption2 << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_Plot_GeneratorOption2"; 
		PlotGeneratorOption2 = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "PlotGeneratorOption2 = " << PlotGeneratorOption2 <<  endl;

	if( !GetCharParameter ("PlotAdjacentPortModuleEnabled", PlotAdjacentPortModuleEnabled))
		cout<<"Internal Error: Characaterization Parameter PlotAdjacentPortModuleEnabled not found, defaulting to " << PlotAdjacentPortModuleEnabled << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_Plot_AdjacentPortModActive"; 
		PlotAdjacentPortModuleEnabled = GetBoolOpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "PlotAdjacentPortModuleEnabled = " << PlotAdjacentPortModuleEnabled <<  endl;

	if( !GetCharParameter ("PlotOutputDSACode", PlotOutputDSACode))
		cout<<"Internal Error: Characaterization Parameter PlotOutputDSACode not found, defaulting to " << PlotOutputDSACode << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_Plot_OutputDSACode"; 
		PlotOutputDSACode = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( PlotOutputDSACode<0 || PlotOutputDSACode>127 ) PlotOutputDSACode = 16;
	if( TaskTrace ) cout << "PlotOutputDSACode = " << PlotOutputDSACode <<  endl;

	if( !GetCharParameter ("PlotPADigipotCode", PlotPADigipotCode))
		cout<<"Internal Error: Characaterization Parameter PlotPADigipotCode not found, defaulting to " << PlotPADigipotCode << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_Plot_PADigipotCode"; 
		PlotPADigipotCode = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( PlotPADigipotCode<128 || PlotPADigipotCode>255 ) PlotPADigipotCode = 128;
	if( TaskTrace ) cout << "PlotPADigipotCode = " << PlotPADigipotCode <<  endl;

	if( !GetCharParameter ("PlotPath", PlotPath))
		cout<<"Internal Error: Characaterization Parameter PlotPath not found, defaulting to " << PlotPath << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_PathToPlot"; 
		PlotPath = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( PlotPath<2 || PlotPath>18 ) PlotPath = 4;
	if( TaskTrace ) cout << "PlotPath = " << PlotPath <<  endl;

	if( !GetCharParameter ("NumDebugFreqs", NumDebugFreqs))
		cout<<"Internal Error: Characaterization Parameter NumDebugFreqs not found, defaulting to " << NumDebugFreqs << endl;
	if(UseOpToolOpVars){
		OpVarName = "ScaSrc_NumDebugFreqs"; 
		NumDebugFreqs = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( TaskTrace ) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;
   
	if(EnableSingleStagePlot && (StageToRun == 3)){
		PlotRFSetup2Tone = false;
		PlotGeneratorOption2 = false;
		PlotAdjacentPortModuleEnabled = false;
	}
	if(EnableSingleStagePlot && (StageToRun == 6)){
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot, you must set StageToRun to 0, 1, 2, 3, 4 or 5." <<  endl;
	}
	if(EnableSingleStagePlot && (StageToRun == 2) && (PlotPath != 4) && (PlotPath != 11) && (PlotPath != 12)){
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot stage 2, you must set PlotPath to 4, 11 or 12." <<  endl;
	}
	if(EnableSingleStagePlot && (StageToRun == 4) && (PlotPath != 2) && (PlotPath != 3) && (PlotPath != 6) && (PlotPath != 8) && (PlotPath != 18)){
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot stage 4, you must set PlotPath to 2, 3, 6, 8 or 18." <<  endl;
	}
	if(EnableSingleStagePlot && (StageToRun == 6) && (PlotPath != 8) && (PlotPath != 9) && (PlotPath != 10)){
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot stage 6, you must set PlotPath to 8, 9, or 10." <<  endl;
	}
	if(PlotRFSetup2Tone) {
		m_PlotTitleSetupModeString = "2Tone";
	}
	else {
		m_PlotTitleSetupModeString = "CW";
	}
	if(PlotAdjacentPortModuleEnabled) {
		m_PlotTitleAdjacentPortModuleStateString = "Active";
	}
	else {
		m_PlotTitleAdjacentPortModuleStateString = "Disabled";
	}
}

void RF32CalScalarSource::DCVTaskExecute()        // Used to execute a Task
{ 
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

	double Stage0StartTime;
	double Stage0StopTime;
	double Stage1StopTime;
	double Stage2StopTime;
	double Stage3StopTime;
	double Stage4StopTime;
	double Stage5StopTime;
	double Stage6StopTime;
	double Stage0ExecutionTime;
	double Stage1ExecutionTime;
	double Stage2ExecutionTime;
	double Stage3ExecutionTime;
	double Stage4ExecutionTime;
	double Stage5ExecutionTime;
	double Stage6ExecutionTime;
	double TotalExecutionTime;
	double Stage0ExecutionPercentage;
	double Stage1ExecutionPercentage;
	double Stage2ExecutionPercentage;
	double Stage3ExecutionPercentage;
	double Stage4ExecutionPercentage;
	double Stage5ExecutionPercentage;
	double Stage6ExecutionPercentage;
	int DateAndTimeStringIndex;

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

    // Use TaskIncomplete to assure that an error doesn't cause the task to bail
    TaskIncomplete = true;  // reset to false at the end of the task, if the task runs all the way through
    BoolS skippedStage = false;  // set to true if a stage is intentionally skipped

    if( DCVTrace ) {
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }
	//Lower delays in simulation
	if (using_sim) {
		ScalarSourceAutoLoadBoardDelay = 0.0001;
		ScalarSourceDelayBetweenPrepareAndStartMeasure = 0.0001;
		ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter = 0.0001;
	}
	TIME.StartTimer();
	time_t startTime, endTime;
	time( &startTime);
	Stage0StartTime=TIME.GetTimer();

	// Turn off the 6-8 GHz source in the RF32AutoLoadBoard
	RF.SetAutoCalLoadBoardExternalSourceOff();

	// Use no cal factors during Stage 0 characterization
	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
	// Stage 0 calibration - Port Module Relative Gain
	if((StageToRun == 0) || (StageToRun == 7)){
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage0");
        pDatalogger->DLogTestMessage(1, "Non-DDC" );
		Stage0ScalarSourceCalCore();
	}
    else
    {
        skippedStage = true;
    }
	Stage0StopTime=TIME.GetTimer();

	// Use only Stage 0 cal factors during the characterization of Stages 1 through 6
	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_BUT_STAGE0);
	// Stage 1 calibration - Primary Regerence Path Gain
	if((StageToRun == 1) || (StageToRun == 7)){
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage1");
        pDatalogger->DLogTestMessage(1, "Non-DDC" );
		Stage1ScalarSourceCalCore();
	}
    else
    {
        skippedStage = true;
    }
	Stage1StopTime=TIME.GetTimer();

	// Stage 2 calibration - Secondary Reference Path Relative Gain
	if((StageToRun == 2) || (StageToRun == 7)){
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage2");
        pDatalogger->DLogTestMessage(1, "Non-DDC" );
		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_2);
	}
    else
    {
        skippedStage = true;
    }
	Stage2StopTime=TIME.GetTimer();

	// Stage 3 calibration - Output DSA Relative Gain
	if((StageToRun == 3) || (StageToRun == 7)){
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage3");
        pDatalogger->DLogTestMessage(1, "Non-DDC" );
		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_3);
	}
    else
    {
        skippedStage = true;
    }
	Stage3StopTime=TIME.GetTimer();

	// Stage 4 calibration - PA Input Circuit Relative Gain
	if((StageToRun == 4) || (StageToRun == 7)){
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage4");
		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_4);
	}
    else
    {
        skippedStage = true;
    }
	Stage4StopTime=TIME.GetTimer();

	// Stage 5 calibration - PA Relative Gain
	if((StageToRun == 5) || (StageToRun == 7)){
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage5");
        pDatalogger->DLogTestMessage(1, "Non-DDC" );
		Stage5ScalarSourceCalCore();
	}
    else
    {
        skippedStage = true;
    }
	Stage5StopTime=TIME.GetTimer();

	// Stage 6 calibration - Incident Receive Gain
	if((StageToRun == 6) || (StageToRun == 7)){
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage6");
        pDatalogger->DLogTestMessage(1, "Non-DDC" );
		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_6);
	}
    else
    {
        skippedStage = true;
    }
	Stage6StopTime=TIME.GetTimer();

	time( &endTime);
	char taskName[256];
	strncpy( taskName, GetExternalName(), 255 );
	double diffTime = difftime( endTime, startTime);
	pDatalogger->DLogTestMessage( 0, "%s Total time (less last coefficient write) = %f sec.\n", taskName, diffTime );
	TIME.StopTimer();
	if (PrintExecutionTimeData || TimeTrace) {
		Stage0ExecutionTime = Stage0StopTime - Stage0StartTime;
		Stage1ExecutionTime = Stage1StopTime - Stage0StopTime;
		Stage2ExecutionTime = Stage2StopTime - Stage1StopTime;
		Stage3ExecutionTime = Stage3StopTime - Stage2StopTime;
		Stage4ExecutionTime = Stage4StopTime - Stage3StopTime;
		Stage5ExecutionTime = Stage5StopTime - Stage4StopTime;
		Stage6ExecutionTime = Stage6StopTime - Stage5StopTime;
		TotalExecutionTime = Stage0ExecutionTime + Stage1ExecutionTime + Stage2ExecutionTime + Stage3ExecutionTime + Stage4ExecutionTime + Stage5ExecutionTime + Stage5ExecutionTime;
		Stage0ExecutionPercentage = (Stage0ExecutionTime / TotalExecutionTime) * 100.0;
		Stage1ExecutionPercentage = (Stage1ExecutionTime / TotalExecutionTime) * 100.0;
		Stage2ExecutionPercentage = (Stage2ExecutionTime / TotalExecutionTime) * 100.0;
		Stage3ExecutionPercentage = (Stage3ExecutionTime / TotalExecutionTime) * 100.0;
		Stage4ExecutionPercentage = (Stage4ExecutionTime / TotalExecutionTime) * 100.0;
		Stage5ExecutionPercentage = (Stage5ExecutionTime / TotalExecutionTime) * 100.0;
		Stage6ExecutionPercentage = (Stage6ExecutionTime / TotalExecutionTime) * 100.0;
		cout << "Stage0ExecutionTime = " << Stage0ExecutionTime << " sec., " << Stage0ExecutionPercentage << " %." << endl;
		cout << "Stage1ExecutionTime = " << Stage1ExecutionTime << " sec., " << Stage1ExecutionPercentage << " %." << endl;
		cout << "Stage2ExecutionTime = " << Stage2ExecutionTime << " sec., " << Stage2ExecutionPercentage << " %." << endl;
		cout << "Stage3ExecutionTime = " << Stage3ExecutionTime << " sec., " << Stage3ExecutionPercentage << " %." << endl;
		cout << "Stage4ExecutionTime = " << Stage4ExecutionTime << " sec., " << Stage4ExecutionPercentage << " %." << endl;
		cout << "Stage5ExecutionTime = " << Stage5ExecutionTime << " sec., " << Stage5ExecutionPercentage << " %." << endl;
		cout << "Stage6ExecutionTime = " << Stage6ExecutionTime << " sec., " << Stage6ExecutionPercentage << " %." << endl;
		cout << "TotalExecutionTime  = " << TotalExecutionTime << " sec." << endl;
		cout << "Stage0SaveExecutionTime = " << m_Stage0SaveExecutionTime << " sec." << endl;
		cout << "Stage1SaveExecutionTime = " << m_Stage1SaveExecutionTime << " sec." << endl;
		cout << "Stage2SaveExecutionTime = " << m_Stage2SaveExecutionTime << " sec." << endl;
		cout << "Stage3SaveExecutionTime = " << m_Stage3SaveExecutionTime << " sec." << endl;
		cout << "Stage4SaveExecutionTime = " << m_Stage4SaveExecutionTime << " sec." << endl;
		cout << "Stage5SaveExecutionTime = " << m_Stage5SaveExecutionTime << " sec." << endl;
		cout << "Stage6SaveExecutionTime = " << m_Stage6SaveExecutionTime << " sec." << endl;

	}
    if( skippedStage==true )
    {
        TaskIncomplete = true;  // task had a stage skipped
    }
    else
    {
        TaskIncomplete = false;  // task hasn't bailed out anywhere
    }
	return;
}


void RF32CalScalarSource::Stage0ScalarSourceCalCore() {
	IntS numPorts;
	StringS commentString;
	int DLogIndex;
	IntS BrickIndex;
	FloatM2D InternalDsa4LSBRelativeGain;
	float LowestPortOutputPower;
	PinML CurrentPort;
	utl_IPinML iPorts;
	utl_IPinMLIter iPortsIterator;
	PinML BrickPorts;
	utl_IPinML iBrickPorts;
	utl_IPinMLIter iBrickPortsIterator;
	int LowestOutputPowerPortIndex;
	int testID;
	RFGeneratorM1D GeneratorsUnderCal;
	IntS2D GeneratorsUnderCalAllGeneratorOptions;
	RFCalPortFreqList PortFrequencyStructurelist;
	RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;
    PinML OddPorts = GetGabPin(1)+GetGabPin(3)+GetGabPin(5)+GetGabPin(7);
    PinML EvenPorts = GetGabPin(2)+GetGabPin(4)+GetGabPin(6)+GetGabPin(8);
    PinML TwoBrickPorts0 = GetGabPin(1)+GetGabPin(2);
    PinML TwoBrickPorts1 = GetGabPin(3)+GetGabPin(4);
    PinML TwoBrickPorts2 = GetGabPin(5)+GetGabPin(6);
    PinML TwoBrickPorts3 = GetGabPin(7)+GetGabPin(8);
    PinML PortOne = GetGabPin(1);
	StringS PlotFileName;
	int PortIndex;
	int PortIndex2;
	int BrickUnderCal;
	vector<PinML> PortGroups(4);
	PinML Ports;
	FloatM1D MeasuredPowers;
	int FrequencyIndex;
	double FrequencyDouble;
	ArrayOfFloatM2D PortOutputPowers(3);
	int iPortsIteratorValue;
	int iBrickPortsIteratorValue;
	double SaveStartTime;
	double SaveStopTime;
	UnsignedS GeneratorIndex;

//	m_GeneratorOption = 1;
	StageArray.Resize(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal, SV_CONTENT_LOSE);
	PlotGeneratorNumberStringArray.Resize(gPlotArrayWidth, "", SV_CONTENT_LOSE);
//	PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST, &MapFFFForScaSrcStage0);
	PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFForScaSrcStage0);
	for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator){
		if (NumDebugFreqs > 0) {
            (*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs+1);
			double freqStep = 6.0e9/(NumDebugFreqs);
            if( TaskTrace )	cout << "freqStep = " << freqStep << endl;
            (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
            if( TaskTrace ) cout << " (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][" << 0 << "] = " <<  (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] << endl;
			for( int fIndex=1; fIndex<NumDebugFreqs+1; fIndex++)
			{
                if( freqStep*(double)fIndex > 10.0e6)
                {
                   (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = round((freqStep*(double)fIndex)/1000000.0)*1000000.0;
                }
                else
                    (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = 10e6;
               if( TaskTrace ) cout << " (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][" << fIndex << "] = " <<  (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] << endl;
			}
        }
        else if (NumDebugFreqs == -1) {
			(*PortFrequencyStructurelistIterator).FrequencyList.Resize(5);
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 1e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 2e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 4e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 6e9;
		}
		else if (NumDebugFreqs == -2) {
			(*PortFrequencyStructurelistIterator).FrequencyList.Resize(19);
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 980e6;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 990e6;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 1e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 1.98e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][5] = 1.99e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][6] = 2e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][7] = 2.98e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][8] = 2.99e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][9] = 3e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][10] = 3.98e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][11] = 3.99e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][12] = 4e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][13] = 4.98e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][14] = 4.99e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][15] = 5e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][16] = 5.98e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][17] = 5.99e9;
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][18] = 6e9;
		}
		numPorts = (*PortFrequencyStructurelistIterator).Ports.GetNumPins();
		if (numPorts == 2) {
			BrickUnderCal = RF_SCA_SRC_CAL_BRICK_BOTH;
			PortGroups.at(0) = TwoBrickPorts0;
			PortGroups.at(1) = TwoBrickPorts1;
			PortGroups.at(2) = TwoBrickPorts2;
			PortGroups.at(3) = TwoBrickPorts3;
		}
		else if ((*PortFrequencyStructurelistIterator).Ports == PortOne) {
			BrickUnderCal = RF_SCA_SRC_CAL_BRICK_ODD;
			PortGroups.at(0) = OddPorts[0];
			PortGroups.at(1) = OddPorts[1];
			PortGroups.at(2) = OddPorts[2];
			PortGroups.at(3) = OddPorts[3];
		}
		else {
			BrickUnderCal = RF_SCA_SRC_CAL_BRICK_EVEN;
			PortGroups.at(0) = EvenPorts[0];
			PortGroups.at(1) = EvenPorts[1];
			PortGroups.at(2) = EvenPorts[2];
			PortGroups.at(3) = EvenPorts[3];
		}
		int numFreqs = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
		PortOutputPowers[1].Resize(9, numFreqs);
		PortOutputPowers[2].Resize(9, numFreqs);
		InternalDsa4LSBRelativeGain.Resize(9, numFreqs);
		GeneratorsUnderCalAllGeneratorOptions.Resize(3, 9);
		//Measure the Port Module output powers
		for (PortIndex = 0; PortIndex < 4; PortIndex++) {
			Ports = PortGroups.at(PortIndex);
			for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex){
				// If Plotting, only run the generator option that's being plotted
				if( (EnableSingleStagePlot) &&  (  (GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2  ) ){
					continue;
				}
				m_GeneratorOption = GeneratorIndex;
				m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
				RFDIAG.DefineSetup("Setup", Ports, RF_SOURCE_CW, RF_GEN_PER_PORT, m_GeneratorOption);
				RFDIAG.ResolveSetup("Setup");
				if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) {
					return;
				}
				GeneratorsUnderCal = RFDIAG.GetGeneratorID(Ports);
				iPorts = UTL_GetInternalPinML(Ports);
				for(PortIndex2 = 0, iPortsIterator = iPorts.Begin(); PortIndex2 < numPorts; PortIndex2++, iPortsIterator++) {
					iPortsIteratorValue = (*iPortsIterator).GetBoardChannel();
					GeneratorsUnderCalAllGeneratorOptions[GeneratorIndex][iPortsIteratorValue] = GeneratorsUnderCal[SITE_1][PortIndex2];
				} // End for(PortIndex
	//			RFAutoCalTypeS  ALBType = RFDIAG.GetAutoCalLoadBoardType ();;
	//			cout << "RFAutoCalTypeS value: " << ALBType << endl; //*******************************************************
				RFDIAG.ConnectAutoCalLoadBoard(Ports, RF_AUTOCAL_POWER_SENSOR);
				TIME.Wait((float)ScalarSourceAutoLoadBoardDelay);
				for (FrequencyIndex = 0 ; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize() ; FrequencyIndex++){
					if (FrequencyIndex > 4) { //****************************************************************for 6/17/2011 bug in cal object.  Remove when bug is fixed.
	//					continue;
					}
					m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
					FrequencyDouble = m_FrequencyFloatM[SITE_1];
					if (FrequencyDouble > 6.0e9) {
						continue;
					}
					m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble/1.0e6 ));
					m_GeneratorLevel = GetGenLevelForPowerMeterAndSrcPath1(RF_SOURCE_CW);
					m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RF_SOURCE_CW);
					m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
					RFDIAG.SetSource(Ports, RF_SRC_PATH_1, m_GeneratorLevel, m_FrequencyFloatM);
	//RFDIAG.Dump(1);
	//RFDIAG.Dump(2);
					TIME.Wait((float)ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter);
					RFDIAG.MeasureAutoCalLoadBoardPower(Ports, FloatM1D(numPorts, m_RefSrcPathNominalOutputPower), 
														FloatM1D(numPorts, m_FrequencyFloatM), MeasuredPowers, 
														FloatM1D(numPorts, m_RefSrcPathNominalOutputPower));
					if (using_sim) {
						MeasuredPowers = FloatM1D(numPorts, m_RefSrcPathNominalOutputPower);
					}
					// DLog and store MeasuredPowers
					m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
					iPorts = UTL_GetInternalPinML(Ports);
					for(DLogIndex = 0, iPortsIterator = iPorts.Begin(); DLogIndex < numPorts; DLogIndex++, iPortsIterator++) {
						iPortsIteratorValue = (*iPortsIterator).GetBoardChannel();
						PortOutputPowers[GeneratorIndex][SITE_1][(*iPortsIterator).GetBoardChannel()][DLogIndex];
						m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
						IO.Print(commentString, "Stg0 PrtModMeasPwr, F=%14.1f Gen%i AlbPwrSen", 
							 m_FrequencyFloatM, m_GeneratorUnderCalNumbers);
						testID = GetStage0TestID();
						DLogsPassed &= pDatalogger->DLog( testID, Ports[DLogIndex], MeasuredPowers[SITE_1][DLogIndex], 
														  m_RefSrcPathNominalOutputPower, m_RefSrcPathNominalOutputPower - (float)ScalarSourcePath1PowerTolerance, 
														  m_RefSrcPathNominalOutputPower + (float)ScalarSourcePath1PowerTolerance, DLOG_SCALE_NONE, DLOG_UNIT_DBM, 
														  commentString, 3, STDF_RATIO_LINEAR);
					} // End for(DLogIndex
					// Check for reset until generic datalogger or system throws an exception
					if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
				} // End for (FrequencyIndex
			} // End for (GeneratorIndex
		} // End for (PortIndex
		//Calculate and store the calibration coefficients
		for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex){
			// If Plotting, only run the generator option that's being plotted
			if( (EnableSingleStagePlot) &&  (  (GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2  ) ){
				continue;
			}
			m_GeneratorOption = GeneratorIndex;
			m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
			for (FrequencyIndex = 0 ; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize() ; FrequencyIndex++){
				m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
				FrequencyDouble = m_FrequencyFloatM[SITE_1];
				if (FrequencyDouble > 6.0e9) {
					continue;
				}
				m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble/1.0e6 ));
				for (BrickIndex = RF_BRICK_1; BrickIndex <= RF_BRICK_2; ++BrickIndex){
					if((BrickIndex == RF_BRICK_1) && (BrickUnderCal == RF_SCA_SRC_CAL_BRICK_EVEN)) {
						continue;
					}
					if((BrickIndex == RF_BRICK_2) && (BrickUnderCal == RF_SCA_SRC_CAL_BRICK_ODD)) {
						continue;
					}
					BrickPorts = (BrickIndex == RF_BRICK_1) ? OddPorts : EvenPorts;
					LowestPortOutputPower = 1000; // all the output powers are certain to be less than 1000 dBm
					iBrickPorts = UTL_GetInternalPinML(BrickPorts);
					for (iBrickPortsIterator = iBrickPorts.Begin(); !iBrickPortsIterator.End(); iBrickPortsIterator++){
                            if(PortOutputPowers[GeneratorIndex][SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex] <  LowestPortOutputPower) {
                                LowestPortOutputPower = PortOutputPowers[GeneratorIndex][SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex];
                                LowestOutputPowerPortIndex = (*iBrickPortsIterator).GetBoardChannel();
						}
					}
					for (iBrickPortsIterator = iBrickPorts.Begin(); !iBrickPortsIterator.End(); iBrickPortsIterator++){
                        if(((*iBrickPortsIterator).GetBoardChannel()) == LowestOutputPowerPortIndex) {
                            InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex] = 0.0;
						}
						else {
                             InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex] = 
                                (PortOutputPowers[GeneratorIndex][SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex]) - (PortOutputPowers[GeneratorIndex][SITE_1][LowestOutputPowerPortIndex][FrequencyIndex]);
						}
					}
					// DLog and store Cal Coefficients
					m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
					for (iBrickPortsIterator = iBrickPorts.Begin(); !iBrickPortsIterator.End(); iBrickPortsIterator++){
						iBrickPortsIteratorValue = (*iBrickPortsIterator).GetBoardChannel();
						m_GeneratorUnderCalNumbers = GeneratorsUnderCalAllGeneratorOptions[GeneratorIndex][iBrickPortsIteratorValue];
						IO.Print(commentString, "Stg0 IntDsaRelGn F=%14.1f Brick%i PrtMod%i Mux%i", 
								m_FrequencyFloatM, BrickIndex, (IntS)RF32_PORT_MOD_PORT((RF_PORT)(*iBrickPortsIterator).GetBoardChannel()), GeneratorIndex/*m_GeneratorUnderCalNumbers*/);
						CurrentPort = GetGabPin((*iBrickPortsIterator).GetBoardChannel());
						testID = GetStage0TestID();
						DLogsPassed &= pDatalogger->DLog( testID, CurrentPort[0], InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex], 
														  NominalInternalDsa4LSBRelativeGain, NominalInternalDsa4LSBRelativeGain - (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance, 
														  NominalInternalDsa4LSBRelativeGain + (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
	
						pRF32CalObj->Set(RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN, RF32_PORT_MOD_PORT((RF_PORT)(*iBrickPortsIterator).GetBoardChannel()), 
                                        (RFBrickS)BrickIndex, (RFModuleS)(int)GeneratorIndex/*(RFGeneratorS)m_GeneratorUnderCalNumbers*/, FrequencyDouble, InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex]);
						// collect the plot data
						if(EnableSingleStagePlot)
						{
							m_PlotTitleString = "InternalDsa4LSBRelativeGain";
							int dlogPortNum = (RF_PORT)(*iBrickPortsIterator).GetBoardChannel(); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
							PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
							// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
							StageArray[0][m_FrequencyTestIDIndex]                 = FrequencyDouble;  // x-axis frequency
							StageArray[dlogPortNum][m_FrequencyTestIDIndex]       = InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex];// y-axis gain
							StageArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = NominalInternalDsa4LSBRelativeGain - (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance;  // x-axis frequency
							StageArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = NominalInternalDsa4LSBRelativeGain + (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance;  // x-axis frequency
						}
						// Check for reset until generic datalogger or system throws an exception
						if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
					} // End for (iBrickPortsIterator
				} // End for (BrickIndex
			} // End for (FrequencyIndex
		} // End for (GeneratorIndex
	} // End for (PortFrequencyStructurelistIterator
	// Write the plot
	if( EnableSingleStagePlot){
		PlotFileName = "Stage0Array_GenOpt" + m_GeneratorOption + "_" + PlotFileNameSuffix;
		PlotFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,	// plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"),		// YLabel,
						   StringS("Tester,Time&Date"),			// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
//		if(useDebugFreq==true)
//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
	}// end if( EnablePlot...
	SaveStartTime=TIME.GetTimer();
	pRF32CalObj->Save(); 
	SaveStopTime=TIME.GetTimer();
	m_Stage0SaveExecutionTime = SaveStopTime - SaveStartTime;
}

void RF32CalScalarSource::Stage1ScalarSourceCalCore(){
	RFSetupModeS RFSetup;
	RFSourceSetupModeS RFSourceSetup;
	int RFSetupModeIndex;
	RFGeneratorM1D GeneratorsUnderCal;
	RFGeneratorM1D GeneratorsConnectedButOff;
	UnsignedS GeneratorIndex;
	int FrequencyGroupIndex;
	int AdjacentPortModuleState;
	StringS commentString;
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
	StringS PlotFileName;
	double SaveStartTime;
	double SaveStopTime;

	StageArray.Resize(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal, SV_CONTENT_LOSE);
	PlotGeneratorNumberStringArray.Resize(gPlotArrayWidth, "", SV_CONTENT_LOSE);
	for(RFSetupModeIndex = 0; RFSetupModeIndex <= 1; RFSetupModeIndex++){
		if(RFSetupModeIndex == 0){
			RFSetup = RF_SOURCE_CW;
			m_RFSetupModeTestIDIndex = 0;
			RFSourceSetup = RF_SOURCE_SETUP_CW;
			m_setupModeString = "CW   ";
		}
		else{ // RFSetupModeIndex == 1
			RFSetup = RF_SOURCE_2TONE;
			m_RFSetupModeTestIDIndex = 1;
			RFSourceSetup = RF_SOURCE_SETUP_2TONE;
			m_setupModeString = "2TONE";
		}
		// If Plotting, only run the RFSetup state that's being plotted
		if( (EnableSingleStagePlot) &&  (  (RFSetup == RF_SOURCE_2TONE) != PlotRFSetup2Tone  ) ){
			continue;
		}
		if((RFDIAG.GetNumGeneratorOptions() != 2) && (RFSetup == RF_SOURCE_2TONE)){
			continue;
		}
//		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP);
		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST);
		int portCounter = 0; // Use this to restrict to a subset of pins
		for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator){
            if (NumDebugFreqs > 0) {
                (*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs+1);
                double freqStep = 6.0e9/(NumDebugFreqs);
                if( TaskTrace )	cout << "freqStep = " << freqStep << endl;
                (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
                for( int fIndex=1; fIndex<NumDebugFreqs+1; fIndex++)
                {
                    if( freqStep + freqStep*(double)fIndex > 10.0e6)
                    {
                       (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = round((freqStep+freqStep*(double)fIndex)/1000000.0)*1000000.0;
                    }
                    else
                        (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = 10e6;
                   if( TaskTrace ) cout << " (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][" << fIndex << "] = " <<  (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] << endl;
                }
            }
			else if (NumDebugFreqs == -1) {
				(*PortFrequencyStructurelistIterator).FrequencyList.Resize(5);
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 1e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 2e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 4e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 6e9;
			}
			else if (NumDebugFreqs == -2) {
				(*PortFrequencyStructurelistIterator).FrequencyList.Resize(19);
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 980e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 990e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 1e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 1.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][5] = 1.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][6] = 2e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][7] = 2.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][8] = 2.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][9] = 3e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][10] = 3.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][11] = 3.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][12] = 4e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][13] = 4.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][14] = 4.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][15] = 5e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][16] = 5.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][17] = 5.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][18] = 6e9;
			}
			if (++portCounter > 9) { // Use this to restrict to a subset of pins
//				continue;            // Use this to restrict to a subset of pins
			}
			if (portCounter < 2) { // Use this to restrict to a subset of pins
//				continue;            // Use this to restrict to a subset of pins
			}
			SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
			AdjacentPorts = (*PortFrequencyStructurelistIterator).AdjacentPorts;
			numPorts = SourcePorts.GetNumPins();
			FloatM1D MeasuredPowers(numPorts);
			for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex){
				// If Plotting, only run the generator option that's being plotted
				if( (EnableSingleStagePlot) &&  (  (GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2  ) ){
					continue;
				}
				m_GeneratorOption = (RFSetup == RF_SOURCE_CW) ? GeneratorIndex : (UnsignedS)1; // Only for RF_SOURCE_CW, the generator-under-cal is selected by GeneratorOption
				m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
				for (AdjacentPortModuleState = RF_ADJACENT_PORT_MODULE_DISABLED; AdjacentPortModuleState <= RF_ADJACENT_PORT_MODULE_ACTIVE; AdjacentPortModuleState++){
					// If Plotting, only run the AdjacentPortModuleState that's being plotted
					if( (EnableSingleStagePlot) &&  (  (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) != PlotAdjacentPortModuleEnabled  ) ){
						continue;
					}
					m_AdjacentPortModuleStateText = (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) ? "RF_ADJACENT_PORT_MODULE_ACTIVE" : "RF_ADJACENT_PORT_MODULE_DISABLED";
					if(AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE){
						SourcePlusAnyAdjacentPorts = SourcePorts + AdjacentPorts;
						m_AdjacentPortModuleStateTestIDIndex = 1;
						RFDIAG.DefineSetup("Setup", SourcePlusAnyAdjacentPorts, RFSetup, RF_GEN_SPLIT, m_GeneratorOption); // The driver ignores m_GeneratorOption in the split case
					}
					else{ // AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED
						SourcePlusAnyAdjacentPorts = SourcePorts;
						m_AdjacentPortModuleStateTestIDIndex = 0;
						RFDIAG.DefineSetup("Setup", SourcePorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);  // The driver ignores m_GeneratorOption in the split case
					}

//RFDIAG.SetDebug(RF_DEBUG_INFO);
					RFDIAG.ResolveSetup("Setup");
//RFDIAG.SetDebug(RF_DEBUG_OFF);

					if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) {
						return;
					}
					RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RF_AUTOCAL_POWER_SENSOR);
					TIME.Wait((float)ScalarSourceAutoLoadBoardDelay);
					for (FrequencyIndex = 0 ; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize() ; FrequencyIndex++){
						if (FrequencyIndex > 4) { //****************************************************************for 6/17/2011 bug in cal object.  Remove when bug is fixed.
//							continue;
						}
						m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
						FrequencyDouble = m_FrequencyFloatM[SITE_1];
						if (FrequencyDouble > 6.0e9) {
							continue;
						}
						m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble/1.0e6 ));
						m_GeneratorLevel = GetGenLevelForPowerMeterAndSrcPath1(RFSetup);
						m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
						m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
//RFDIAG.SetDebug(RF_DEBUG_INFO);
						if (RFSetup == RF_SOURCE_CW) { // Cal the generator selected by GeneratorOption
							RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, m_GeneratorLevel, m_FrequencyFloatM);
							GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
						}
						else if (GeneratorIndex == 1) { // Cal the generator that produces RF_TONE_1
							RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, m_GeneratorLevel, m_FrequencyFloatM, -119.0, m_FrequencyFloatM);
							GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
							GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
						}
						else { // Cal the generator that produces RF_TONE_2
							RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, -119.0, m_FrequencyFloatM, m_GeneratorLevel, m_FrequencyFloatM);
							GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
							GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
						}
//RFDIAG.SetDebug(RF_DEBUG_OFF);
//RFDIAG.Dump(1);
						TIME.Wait((float)ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter);
						RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, FloatM1D(numPorts, m_RefSrcPathNominalOutputPower), FloatM1D(numPorts, m_FrequencyFloatM), MeasuredPowers, 
															FloatM1D(numPorts, m_RefSrcPathNominalOutputPower));
						if (using_sim) {
							MeasuredPowers = FloatM1D(numPorts, m_RefSrcPathNominalOutputPower);
						}
						if(PrintDevelopmentEngineeringData){
							cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
							cout << "m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
							cout << "m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
						}
						// DLog MeasuredPowers
						m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
						for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
							if((PrintDevelopmentEngineeringData) && (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE)){
								cout << "Adjacent Port:" << AdjacentPorts[DLogIndex].GetText() << endl;
							}
							m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
							if(RFSetup == RF_SOURCE_CW){
								// Generate a comment string for CW mode
								IO.Print(commentString, "Stg1 PriRefPthMeasPwr F=%14.1f Gen%i AlbPwrSen %s %s", 
									 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText);
							}
							else {
								// Generate a comment string for 2-tone mode
								m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
								IO.Print(commentString, "Stg1 PriRefPthMeasPwr F=%14.1f Gen%i AlbPwrSen %s %s ButOff%i", 
										 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
							}
							Path1NominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
							testID = GetStage1TestID();
							DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], MeasuredPowers[SITE_1][DLogIndex], m_RefSrcPathNominalOutputPower, m_RefSrcPathNominalOutputPower - (float)ScalarSourcePath1PowerTolerance, 
															  m_RefSrcPathNominalOutputPower + (float)ScalarSourcePath1PowerTolerance, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
						}
						FloatM1D PrimaryReferenceSourcePathGains = MeasuredPowers - m_GeneratorLevel; 
						// DLog PrimaryReferenceSourcePathGains
						m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
						BoolM1D CalCoefficientsValid(numPorts);
						for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
							m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
							if(RFSetup == RF_SOURCE_CW){
								// Generate a comment string for CW mode
								IO.Print(commentString, "Stg1 PriRefPthGn F=%14.1f Gen%i AlbPwrSen %s %s", 
									 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText);
							}
							else {
								// Generate a comment string for 2-tone mode
								m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
								IO.Print(commentString, "Stg1 PriRefPthGn F=%14.1f Gen%i AlbPwrSen %s %s ButOff%i", 
										 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
							}
							Path1NominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
							testID = GetStage1TestID();
							DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], PrimaryReferenceSourcePathGains[SITE_1][DLogIndex], Path1NominalGain, 
															  Path1NominalGain - (float)ScalarSourcePath1GainTolerance, Path1NominalGain + (float)ScalarSourcePath1GainTolerance, 
															  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
							// collect the plot data
							if(
							   (EnableSingleStagePlot) &&
							   ((RFSetup == RF_SOURCE_2TONE) == PlotRFSetup2Tone) &&
							   ((GeneratorIndex == ((UnsignedS)2)) == PlotGeneratorOption2) &&
							   ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) == PlotAdjacentPortModuleEnabled)
							   )
							{
								IO.Print(m_PlotTitleString, "Path1Gain: Setup: %s, AdjPortModState: %s",
										 m_PlotTitleSetupModeString, m_PlotTitleAdjacentPortModuleStateString);
								int dlogPortNum = GetChanFromPinM( SourcePorts[DLogIndex] ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
								PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
								// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
								StageArray[0][m_FrequencyTestIDIndex]                 = FrequencyDouble;  // x-axis frequency
								StageArray[dlogPortNum][m_FrequencyTestIDIndex]       = PrimaryReferenceSourcePathGains[SITE_1][DLogIndex];		   // y-axis dig power factor
								StageArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = Path1NominalGain - (float)ScalarSourcePath1GainTolerance;  // x-axis frequency
								StageArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = Path1NominalGain + (float)ScalarSourcePath1GainTolerance;  // x-axis frequency
							}
						}

						pRF32CalObj->Set(RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, SourcePorts,  FloatM1D(numPorts, m_FrequencyFloatM),  
										 RFSourceSetup,  GeneratorsUnderCal,  (RFAdjacentPortModuleS)AdjacentPortModuleState, PrimaryReferenceSourcePathGains);
                        // Check for reset until generic datalogger or system throws an exception
                        if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
					} // end for (FrequencyIndex
				} // end for (AdjacentPortModuleState
			} // end for (GeneratorIndex
			RF.Terminate(SourcePorts);
		} // end for (PortFrequencyStructurelistIterator
	} // end for (RFSetup
	// Write the plot
	if( EnableSingleStagePlot){
		PlotFileName = "Stage1Array_GenOpt" + m_GeneratorOption + "_" + PlotFileNameSuffix;
		PlotFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,	// plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"),		// YLabel,
						   StringS("Tester,Time&Date"),			// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
//		if(useDebugFreq==true)
//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
	}// end if( EnablePlot...
	SaveStartTime=TIME.GetTimer();
	pRF32CalObj->Save(); 
	SaveStopTime=TIME.GetTimer();
	m_Stage1SaveExecutionTime = SaveStopTime - SaveStartTime;
	return;
}

void RF32CalScalarSource::Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE Stage){
	bool FirstMeasure = true;
	RFSetupModeS RFSetup;
	RFSourceSetupModeS RFSourceSetup;
	RFAutoCalConnectModeS RFAutoCalMode;
	RFCalPortFreqList PortFrequencyStructurelist;
	UnsignedS GeneratorIndex;
	unsigned OutputDSACode;
	RFGeneratorM1D GeneratorsUnderCal;
	RFGeneratorM1D GeneratorsConnectedButOff;
	StringS commentString;
	StringS digitizerString;
	StringS SecondaryReferenceSourcePathString;
	int DLogIndex;
	PinML SourcePorts;
	PinML SourcePlusAnyAdjacentPorts;
	PinML AdjacentPorts;
	PinML MeasurePorts;
	PinML PairedPorts;
	IntS numPorts;
	int testID = 1000;
	int AdjacentPortModuleState;
	float OutputDSANonReferenceCodeNominalOutputPower;
	float OutputDSANominalGain;
	int FrequencyIndex;
	RF_CAL_FREQUENCY_RESTRICTION FrequencyRestriction;
	int FrequencyRestrictionIndex;
	double FrequencyDouble;
	int RFSetupModeIndex;
	int IncidentReceivePathIndex;
	bool FirstTHRU = true;
	bool NoFails = true;
	BoolS ThisDLogPassed;
	int PortIndex;
	utl_IPinML iPorts;
	utl_IPinMLIter iPortsIterator;
	UnsignedS1D Bricks;
	UnsignedS1D Modules;
	StringS PlotFileName;
	double SaveStartTime;
	double SaveStopTime;

	// Start of stage-independent code
	// ToneMode and FrequencyRestriction are the outer loops. This forces 4 passes through the Ports (adding time and AutoLoadBoard wear). It is necessary due to Port List dependency;
	// The possibility of parallel cal changes with ToneMode and AutoCalLoadBoard mode (which depends upon FrequencyRestriction).
	// For 1-Tone & 2-Tone modes
	StageArray.Resize(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal, SV_CONTENT_LOSE);
	PlotGeneratorNumberStringArray.Resize(gPlotArrayWidth, "", SV_CONTENT_LOSE);
	for(RFSetupModeIndex = 0; RFSetupModeIndex <= 1; RFSetupModeIndex++){
		if(RFSetupModeIndex == 0){
			RFSetup = RF_SOURCE_CW;
			m_RFSetupModeTestIDIndex = 0;
			RFSourceSetup = RF_SOURCE_SETUP_CW;
			m_setupModeString = "CW   ";
		}
		else{ // RFSetupModeIndex == 1
			RFSetup = RF_SOURCE_2TONE;
			m_RFSetupModeTestIDIndex = 1;
			RFSourceSetup = RF_SOURCE_SETUP_2TONE;
			m_setupModeString = "2TONE";
		}
		// If Plotting, only run the RFSetup state that's being plotted
		if( (EnableSingleStagePlot) &&  (  (RFSetup == RF_SOURCE_2TONE) != PlotRFSetup2Tone  ) ){
			continue;
		}
		// Do not calibrate 2 tone mode for stages 3 or 6
		if(((Stage == RF_CALIBRATION_STAGE_3) || (Stage == RF_CALIBRATION_STAGE_6)) && (RFSetup == RF_SOURCE_2TONE)){
			continue;
		}
		// Do not calibrate 2 tone mode if there is only one generator
		if((RFDIAG.GetNumGeneratorOptions() != 2) && (RFSetup == RF_SOURCE_2TONE)){
			continue;
		}
		// For each frequency range (loop-back used below the incident coupler's min frequency)
		for(FrequencyRestrictionIndex = RF_CAL_FREQUENCY_LESS_THAN_100MHZ; FrequencyRestrictionIndex <= RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ; FrequencyRestrictionIndex++){
			FrequencyRestriction = (RF_CAL_FREQUENCY_RESTRICTION)FrequencyRestrictionIndex;
			// Do not calibrate frequencies under 100 MHz for stage 6
			if((Stage == RF_CALIBRATION_STAGE_6) && (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ)){
				continue;
			}
			if(FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ){
				if (Stage == RF_CALIBRATION_STAGE_6) {
					m_RFMeasureMode = RF_INCIDENT;
					RFAutoCalMode = RF_AUTOCAL_POWER_SENSOR;
					AutoLoadBoardModeText = "PowerSensor";
				}
				else {
					m_RFMeasureMode = RF_INCIDENT;
					RFAutoCalMode = RF_AUTOCAL_50OHM;
					AutoLoadBoardModeText = "50OHM";
				}
			}
			else{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
				m_RFMeasureMode = RF_SCALAR;
				RFAutoCalMode = RF_AUTOCAL_THRU;
				AutoLoadBoardModeText = "THRU";
			}
			RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;
//			PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST_PER_PORT_GROUP);
			PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST);
			// For each Port Group
			int portCounter = 0; // Use this to restrict to a subset of pins
			for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin() ; PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end() ; ++PortFrequencyStructurelistIterator){
                if (NumDebugFreqs > 0) {
                    (*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs+1);
                    double freqStep = 6.0e9/(NumDebugFreqs);
                    if( TaskTrace )	cout << "freqStep = " << freqStep << endl;
                    (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
                    for( int fIndex=1; fIndex<NumDebugFreqs+1; fIndex++)
                    {
                        if( freqStep*(double)fIndex > 10.0e6)
                        {
                           (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = round((freqStep*(double)fIndex)/1000000.0)*1000000.0;
                        }
                        else
                            (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = 10e6;
                       if( TaskTrace ) cout << " (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][" << fIndex << "] = " <<  (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] << endl;
                    }
                }
				else if (NumDebugFreqs == -1) {
					(*PortFrequencyStructurelistIterator).FrequencyList.Resize(5);
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 1e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 2e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 4e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 6e9;
				}
				else if (NumDebugFreqs == -2) {
					(*PortFrequencyStructurelistIterator).FrequencyList.Resize(19);
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 980e6;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 990e6;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 1e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 1.98e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][5] = 1.99e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][6] = 2e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][7] = 2.98e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][8] = 2.99e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][9] = 3e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][10] = 3.98e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][11] = 3.99e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][12] = 4e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][13] = 4.98e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][14] = 4.99e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][15] = 5e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][16] = 5.98e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][17] = 5.99e9;
					(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][18] = 6e9;
				}
				if (++portCounter > 1) { // Use this to restrict to a subset of pins
//					continue;            // Use this to restrict to a subset of pins
				}
				if (portCounter < 2) { // Use this to restrict to a subset of pins
//					continue;            // Use this to restrict to a subset of pins
				}
				SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
				AdjacentPorts = (*PortFrequencyStructurelistIterator).AdjacentPorts;
				PairedPorts = (*PortFrequencyStructurelistIterator).PairedPort;
				numPorts = SourcePorts.GetNumPins();
				FloatM2D OutputDSAGainArray(numPorts, 128);
				FloatM1D MeasuredPower;
				FloatM1D DigitizerMeasuredPowers;
				FloatM1D MeterMeasuredPowers;
				FloatM1D MeasuredReferenceCodePower;
				FloatM1D MeasuredNonReferenceCodePower;
				FloatM1D MeasuredReferencePathPower(numPorts);
				FloatM1D MeasuredPath1Power(numPorts);
				FloatM1D MeasuredPathPower(numPorts);
				FloatM1D SecondaryReferenceSourcePathRelativeGains(numPorts);
				FloatM1D OutputDSAGain(numPorts);
				if(FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ){
					MeasurePorts = SourcePorts;
				}
				else{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
					MeasurePorts = PairedPorts;
				}
				// For each generator
				for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex){
					m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
					// If Plotting, only run the generator option that's being plotted
					if( (EnableSingleStagePlot) &&  (  (GeneratorIndex == ((UnsignedS) 2)) != PlotGeneratorOption2  ) ){
						continue;
					}
					// Do not calibrate generator option 2 for stages 3 or 6
					if(((Stage == RF_CALIBRATION_STAGE_3) || (Stage == RF_CALIBRATION_STAGE_6)) && (GeneratorIndex == ((UnsignedS) 2))){
						continue;
					}
					m_GeneratorOption = (RFSetup == RF_SOURCE_CW) ? GeneratorIndex : (UnsignedS)1; // Only for RF_SOURCE_CW, the generator-under-cal is selected by GeneratorOption
					// For adjacent Ports disabled & active
					for (AdjacentPortModuleState = RF_ADJACENT_PORT_MODULE_DISABLED; AdjacentPortModuleState <= RF_ADJACENT_PORT_MODULE_ACTIVE; AdjacentPortModuleState++){
						// If Plotting, only run the AdjacentPortModuleState that's being plotted
						if( (EnableSingleStagePlot) &&  (  (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) != PlotAdjacentPortModuleEnabled  ) ){
							continue;
						}
						// Do not calibrate the RF_ADJACENT_PORT_MODULE_ACTIVE case for stages 3 and 6
						if((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) && ((Stage == RF_CALIBRATION_STAGE_3) || (Stage == RF_CALIBRATION_STAGE_6))){
							continue;
						}
						if(AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE){
							SourcePlusAnyAdjacentPorts = SourcePorts + AdjacentPorts;
							m_AdjacentPortModuleStateText = "ACTIVE";
							m_AdjacentPortModuleStateTestIDIndex = 1;
							RFDIAG.DefineSetup("Setup", SourcePlusAnyAdjacentPorts, RFSetup, RF_GEN_SPLIT, m_GeneratorOption);
						}
						else{ //AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED
							SourcePlusAnyAdjacentPorts = SourcePorts;
							m_AdjacentPortModuleStateText = "DISABLED";
							m_AdjacentPortModuleStateTestIDIndex = 0;
							RFDIAG.DefineSetup("Setup", SourcePorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);
						}
						RF.DefineSetup("Setup", MeasurePorts, RF_MEASURE);
//RFDIAG.SetDebug(RF_DEBUG_INFO);
						RFDIAG.ResolveSetup("Setup");
//RFDIAG.SetDebug(RF_DEBUG_OFF);

						if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) {
							return;
						}
						m_Digitizers = RFDIAG.GetDIGPins(MeasurePorts);
						if(FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ){
							RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RFAutoCalMode);
						}
						else{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
							RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, MeasurePorts, RFAutoCalMode);
						}
						TIME.Wait((float)ScalarSourceAutoLoadBoardDelay);
						m_FirstMeasure = true;
						for (FrequencyIndex = 0 ; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize() ; FrequencyIndex++){
							if (FrequencyIndex > 4) { //****************************************************************for 6/17/2011 bug in cal object.  Remove when bug is fixed.
//								continue;
							}
							m_FrequencyFloatM = ((*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex]);
							// Do not perform scalar source cal for frequencies over 6 GHz.
							if(m_FrequencyFloatM > 6.0e9){
								continue;
							}
							// Do not use the incident coupler for stage 3 calibrations
							if((FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) && (Stage == RF_CALIBRATION_STAGE_3)){
								continue;
							}
							// For stages other than 3, use the incident coupler only for frequencies equal to or above 100 MHz.
							if((FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) && (m_FrequencyFloatM < 1.0e8)){
								continue;
							}
							// Use a paired port for all stage 3 calibrations.  For other stages only use a paired port for frequencies below 100 MHz.
							if((FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) && (m_FrequencyFloatM >= 1.0e8) && (Stage != RF_CALIBRATION_STAGE_3)){
								continue;
							}
							FrequencyDouble = m_FrequencyFloatM[SITE_1];
							m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble/1.0e6 ));
							FloatS FrequencyFloatS(FrequencyDouble);
							m_FrequencyFloatS = FrequencyFloatS;
							if(PrintDevelopmentEngineeringData){
								if(m_FrequencyFloatS.GetDataConfig() == SV_SCALAR_S){
									cout << "It's a scalar" << endl;
								}
								else {
									cout << "It's NOT a scalar" << endl;
								}
							}

							// Start of stage-specific code
							switch (Stage) {
							case RF_CALIBRATION_STAGE_2: // Characterize the relative gain of the secondary reference paths (4, 11 and 12) with respect to the primary reference path (1)
								// Calculate parameters
								if(FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ){
									m_ReceivePath = RF_RCV_PATH_5;
									m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
									m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RFSetup);
								}
								else {
									m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU;
									m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
									m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RFSetup);
								}
								m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
								m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
								m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
								m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
								if(PrintDevelopmentEngineeringData){
									cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
									cout << "m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
									cout << "m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
									cout << "m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
									cout << "m_ReceivePath:" + m_ReceivePath << endl;
									cout << "m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
									cout << "m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;
								}
//RFDIAG.SetDebug(RF_DEBUG_INFO);
								if (RFSetup == RF_SOURCE_CW) { // Cal the generator selected by GeneratorOption
									RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, m_GeneratorLevel, m_FrequencyFloatM); 
									GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
								}
								else if (GeneratorIndex == 1) { // Cal the generator that produces RF_TONE_1
									RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, m_GeneratorLevel, m_FrequencyFloatM, -119.0, m_FrequencyFloatM);
									GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
									GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
								}
								else { // Cal the generator that produces RF_TONE_2
									RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, -119.0, m_FrequencyFloatM, m_GeneratorLevel, m_FrequencyFloatM);
									GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
									GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
								}
								// Measure the "reference" power through PATH_1
								RFDIAG.SetMeasureUser(MeasurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
								RF.SetDigitizer(MeasurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
//RFDIAG.SetDebug(RF_DEBUG_OFF);
//RFDIAG.Dump(1); // brick
								RF.Prepare();
								if(FirstMeasure){
									TIME.Wait(0.01);
									FirstMeasure = false;
								}
								TIME.Wait((float)ScalarSourceDelayBetweenPrepareAndStartMeasure);
								RFDIAG.StartMeasure(MeasurePorts);
								RFDIAG.ReadPower(MeasurePorts, MeasuredPath1Power, FloatM1D(numPorts, m_RefPathNominalMeasuredPower));
								// DLog MeasuredPath1Power
								m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
								m_ReferencePathTestIDIndex = GetPathTestIDIndex(RF_SRC_PATH_1);
								m_ChildPathTestIDIndex = 0;
								testID = GetStage2TestID();
								// **************************************************** start 4/22/11 debug mods
								Bricks.Resize(numPorts);
								Modules.Resize(numPorts);
								for (PortIndex = 0, iPortsIterator = iPorts.Begin(); PortIndex < numPorts; PortIndex++, iPortsIterator++) {
									Bricks[PortIndex] = (UnsignedS)RF32_BRICK_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
									Modules[PortIndex] = (UnsignedS)RF32_PORT_MOD_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
								}
								// **************************************************** end 4/22/11 debug mods
								for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
//									FloatS DetectorMeasuredPath1Power = RFDIAG.ReadPortMonitor(Bricks[DLogIndex], Modules[DLogIndex], RF_PORT_DETECTOR_5);
//									cout << "DetectorMeasuredPath1Power:" << DetectorMeasuredPath1Power << endl;
									digitizerString = m_Digitizers[DLogIndex].GetText();
									m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
									if (RFSetup == RF_SOURCE_CW) {
										IO.Print(commentString, "Stg2 Pth1Pwr F=%14.1f Gen%i Dig=%s, Alb=%s Mode=%s AdjPrtMod=%s", 
												 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText);
									}
									else {
										m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
										IO.Print(commentString, "Stg2 Pth1Pwr F=%14.1f Gen%i Dig=%s, Alb=%s Mode=%s AdjPrtMod=%s ButOff%i", 
												 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
									}
									DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], MeasuredPath1Power[SITE_1][DLogIndex], m_RefPathNominalMeasuredPower, 
																	  m_RefPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
																	  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
/*									ThisDLogPassed = pDatalogger->DLog( testID, SourcePorts[DLogIndex], MeasuredPath1Power[SITE_1][DLogIndex], m_RefPathNominalMeasuredPower, 
																	  m_RefPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
																	  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
									DLogsPassed &= ThisDLogPassed;
									if (((!ThisDLogPassed) || (FirstTHRU)) && (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) && NoFails) {
										RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RF_AUTOCAL_POWER_SENSOR);
										TIME.Wait((float)ScalarSourceAutoLoadBoardDelay);
										RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, FloatM1D(numPorts, m_RefPathNominalMeasuredPower), FloatM1D(numPorts, m_FrequencyFloatM), MeasuredPath1Power, 
																			FloatM1D(numPorts, m_RefPathNominalMeasuredPower));
										if (using_sim) {
											MeasuredPath1Power = FloatM1D(numPorts, m_RefPathNominalMeasuredPower);
										}
										cout << "MeterMeasuredPath1Power:" << MeasuredPath1Power[SITE_1][DLogIndex] << endl;
										RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, MeasurePorts, RFAutoCalMode);
										TIME.Wait((float)ScalarSourceAutoLoadBoardDelay);
										RFDIAG.StartMeasure(MeasurePorts);
										RFDIAG.ReadPower(MeasurePorts, MeasuredPath1Power, FloatM1D(numPorts, m_RefPathNominalMeasuredPower));
										cout << "DigitizerReMeasuredPath1Power:" << MeasuredPath1Power[SITE_1][DLogIndex] << endl;
										DetectorMeasuredPath1Power = RFDIAG.ReadPortMonitor(Bricks[DLogIndex], Modules[DLogIndex], RF_PORT_DETECTOR_5);
										cout << "DetectorReMeasuredPath1Power:" << DetectorMeasuredPath1Power << endl;
										if (FirstTHRU) {
											FirstTHRU = false;
										}
										else {
											NoFails = false;
										}
									}
 */
								}
								// Characterize each secondary reference path
								for(int PathIndex = 0 ; PathIndex < NumberOfScalarSourceCalSecondaryRefefencePaths; PathIndex++){
									// If Plotting, only run the Path that's being plotted
									if( (EnableSingleStagePlot) &&  (  
																		 ((PlotPath == 4) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_4))   ||  
																		 ((PlotPath == 11) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_11))  ||  
																		 ((PlotPath == 12) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_12))  
																	 ) 
										){
										continue;
									}
									SecondaryReferenceSourcePathString = RFSrcPathS(SecondaryReferencePathsScalarSourceCal[PathIndex]).GetText();
									m_ChildPathTestIDIndex = GetPathTestIDIndex(SecondaryReferencePathsScalarSourceCal[PathIndex]);
									if(SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_1){
										if (RFSetup == RF_SOURCE_CW) { // Cal the generator selected by GeneratorOption
											RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], m_GeneratorLevel, m_FrequencyFloatM); 
											GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
										}
										else if (GeneratorIndex == 1) { // Cal the generator that produces RF_TONE_1
											RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], m_GeneratorLevel, m_FrequencyFloatM, -119, m_FrequencyFloatM);
											GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
											GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
										}
										else { // Cal the generator that produces RF_TONE_2
											RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], -119, m_FrequencyFloatM, m_GeneratorLevel, m_FrequencyFloatM);
											GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
											GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
										}
										m_SecondarySrcPathNominalGain = GetSourcePathNominalGain(SecondaryReferencePathsScalarSourceCal[PathIndex], RFSetup);
										m_SecondarySrcPathNominalOutputPower = m_SecondarySrcPathNominalGain + m_GeneratorLevel;
										m_SecondaryPathNominalMeasuredPower = m_SecondarySrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
										if(PrintDevelopmentEngineeringData){
											cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
											cout << "m_SecondarySrcPathNominalGain:" << m_SecondarySrcPathNominalGain << endl;
											cout << "m_SecondarySrcPathNominalOutputPower:" << m_SecondarySrcPathNominalOutputPower << endl;
											cout << "m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
											cout << "m_ReceivePath:" + m_ReceivePath << endl;
											cout << "m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
											cout << "m_SecondaryPathNominalMeasuredPower:" << m_SecondaryPathNominalMeasuredPower << endl;
										}
										// Measure the power through the secondary reference source path
										RFDIAG.SetMeasureUser(MeasurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.101e6, 1.101e6);
										RF.SetDigitizer(MeasurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
										RF.Prepare();
										TIME.Wait((float)ScalarSourceDelayBetweenPrepareAndStartMeasure);
										RFDIAG.StartMeasure(MeasurePorts);
										RFDIAG.ReadPower(MeasurePorts, MeasuredPathPower, FloatM1D(numPorts, m_SecondaryPathNominalMeasuredPower));
										// DLog SecondaryReferenceSourcePathPower
										m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
										testID = GetStage2TestID();
										for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
											digitizerString = m_Digitizers[DLogIndex].GetText();
											m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
											if (RFSetup == RF_SOURCE_CW) {
												IO.Print(commentString, "Stg2 %s   Pwr F=%14.1f Gen%i Dig=%s Alb=%s Mode=%s, AdjPrtMod=%s", 
														 SecondaryReferenceSourcePathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, AutoLoadBoardModeText, 
														 m_setupModeString, m_AdjacentPortModuleStateText);
											}
											else {
												m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
												IO.Print(commentString, "Stg2 %s   Pwr F=%14.1f, Gen%i, Dig=%s, Alb=%s, "
																		"RFSetupMode: %s, AdjacentPortModuleState: %s, GenConnectedButOff: %i", 
														 SecondaryReferenceSourcePathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, AutoLoadBoardModeText, 
														 m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
											}
											DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], MeasuredPathPower[SITE_1][DLogIndex], m_SecondaryPathNominalMeasuredPower, 
																			  m_SecondaryPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, m_SecondaryPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
																			  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
										}
										// Calculate SecondaryReferenceSourcePathRelativeGains
										SecondaryReferenceSourcePathRelativeGains = MeasuredPathPower - MeasuredPath1Power;
										// DLog SecondaryReferenceSourcePathRelativeGains
										m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
										testID = GetStage2TestID();
										for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
											digitizerString = m_Digitizers[DLogIndex].GetText();
											m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
											if (RFSetup == RF_SOURCE_CW) {
												IO.Print(commentString, "Stg2 %s RelGn F=%14.1f Gen%i, Dig=%s Alb=%s Mode=%s AdjPrtMod=%s", 
														 SecondaryReferenceSourcePathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText);
											}
											else {
												m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
												IO.Print(commentString, "Stg2 %s RelGn F=%14.1f Gen%i, Dig=%s ButOff%i Alb=%s Mode=%s, AdjPrtMod=%s", 
														 SecondaryReferenceSourcePathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, m_GeneratorConnectedButOffNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText);
											}
											m_SecondaryPowerNominalRelativeToRefPower = m_SecondaryPathNominalMeasuredPower - m_RefPathNominalMeasuredPower;
											DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], SecondaryReferenceSourcePathRelativeGains[SITE_1][DLogIndex], m_SecondaryPowerNominalRelativeToRefPower, 
																			  m_SecondaryPowerNominalRelativeToRefPower - (float)ScalarSourcePathPowerRelativeToPath1Tolerance, 
																			  m_SecondaryPowerNominalRelativeToRefPower + (float)ScalarSourcePathPowerRelativeToPath1Tolerance, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, 
																			  STDF_RATIO_LINEAR);
											// collect the plot data
											if(
											   (EnableSingleStagePlot) &&
											   (     ((PlotPath == 4) && (SecondaryReferencePathsScalarSourceCal[PathIndex] == RF_SRC_PATH_4))   ||  
													 ((PlotPath == 11) && (SecondaryReferencePathsScalarSourceCal[PathIndex] == RF_SRC_PATH_11))  ||  
													 ((PlotPath == 12) && (SecondaryReferencePathsScalarSourceCal[PathIndex] == RF_SRC_PATH_12))  
												) &&
											   ((RFSetup == RF_SOURCE_2TONE) == PlotRFSetup2Tone) &&
											   ((GeneratorIndex == ((UnsignedS)2)) == PlotGeneratorOption2) &&
											   ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) == PlotAdjacentPortModuleEnabled)
											   )
											{
												IO.Print(m_PlotTitleString, "GainRelToPath1: Path: %i, Setup: %s, AdjPortModState: %s",
														 PlotPath, m_PlotTitleSetupModeString, m_PlotTitleAdjacentPortModuleStateString);
												m_PlotFileNameString = "Stage2Array_GenOpt";
												int dlogPortNum = GetChanFromPinM( SourcePorts[DLogIndex] ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
												PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
												// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
												StageArray[0][m_FrequencyTestIDIndex]                 = FrequencyDouble;  // x-axis frequency
												StageArray[dlogPortNum][m_FrequencyTestIDIndex]       = SecondaryReferenceSourcePathRelativeGains[SITE_1][DLogIndex];		   // y-axis dig power factor
												StageArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = m_SecondaryPowerNominalRelativeToRefPower - (float)ScalarSourcePathPowerRelativeToPath1Tolerance;  // x-axis frequency
												StageArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = m_SecondaryPowerNominalRelativeToRefPower + (float)ScalarSourcePathPowerRelativeToPath1Tolerance;  // x-axis frequency
											}
										}
									}
									else {
										// If the Source Path is RF_SRC_PATH_1, set the cal factor to 0.0 dB.  Having a cal factor for the gain of path 1 relative to the gain of path 1 supports a simpler driver algorithm.
										SecondaryReferenceSourcePathRelativeGains = FloatM1D(numPorts, 0.0);
									}
								pRF32CalObj->Set(RF32_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN, SourcePorts,  SecondaryReferencePathsScalarSourceCal[PathIndex], 
												 FloatM1D(numPorts, m_FrequencyFloatM), RFSourceSetup, GeneratorsUnderCal, (RFAdjacentPortModuleS)AdjacentPortModuleState, 
												 SecondaryReferenceSourcePathRelativeGains);
//								pRF32CalObj->DumpCalfactorMaps();
								}
								break;
							case RF_CALIBRATION_STAGE_3: // Characterize the relative gain of the non-reference settings of the output DSA with respect to the reference DSA setting (0 dB)
								// Calculate parameters
								if(FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ){
									m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
									m_ReceivePath = RF_RCV_PATH_5;
								}
								else {
									m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
									m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU;
								}
								m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RFSetup);
								m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
								m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
								m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
								m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
								GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
								if(PrintDevelopmentEngineeringData){
									cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
									cout << "m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
									cout << "m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
									cout << "m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
									cout << "m_ReceivePath:" + m_ReceivePath << endl;
									cout << "m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
									cout << "m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;
								}
								// Measure and log the Output DSA reference code power through PATH_1
								RFDIAG.SetSource(SourcePorts, RF_SRC_PATH_1, m_GeneratorLevel, m_FrequencyFloatM);
								RFDIAG.SetMeasureUser(MeasurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
								//RF.SetDigitizer(MeasurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP);
								RF.SetDigitizer(MeasurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
								RF.Prepare();
								if(FirstMeasure){
									TIME.Wait(0.01);
									FirstMeasure = false;
								}
								// Characterize the reletive gain change for each non-reference Output DSA code
								for(OutputDSACode = LowestNonReferenceOutputDSACodeScalarSourceCal ; OutputDSACode <= HighestNonReferenceOutputDSACodeScalarSourceCal; OutputDSACode++){
									// If Plotting, only run OutputDSACode 0 and the OutputDSACode that's being plotted
									if( (EnableSingleStagePlot) &&  (OutputDSACode != PlotOutputDSACode)  && (OutputDSACode != 0x0)){
										continue;
									}
									OutputDSANominalGain = -((float)OutputDSACode) / 4.0;
									OutputDSANonReferenceCodeNominalOutputPower = m_RefPathNominalMeasuredPower + OutputDSANominalGain;
									RFDIAG.SetPortOutputDSA(SourcePorts, UnsignedM1D(numPorts, OutputDSACode));
									TIME.Wait((float)ScalarSourceDelayBetweenPrepareAndStartMeasure);
									RFDIAG.StartMeasure(MeasurePorts);
									RFDIAG.ReadPower(MeasurePorts, MeasuredPower, FloatM1D(numPorts, OutputDSANonReferenceCodeNominalOutputPower)); 
									if(OutputDSACode == 0x0) {
										// MeasuredReferenceCodePower = FloatM1D(numPorts, 0.0) + MeasuredPower;  // *****************Below line restored when SPR 134065 was resolved
										MeasuredReferenceCodePower = MeasuredPower;
									}
									MeasuredNonReferenceCodePower = MeasuredPower;
									OutputDSAGain = MeasuredNonReferenceCodePower - MeasuredReferenceCodePower;
									m_OutputDSACodeTestIDIndex = OutputDSACode;
									// Log the output power measurement and the gain
									for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
										digitizerString = m_Digitizers[DLogIndex].GetText();
										m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
										// Log measured power
										m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
										testID = GetStage3TestID();
										IO.Print(commentString, "Stg3 OutDSAPwr   F=%14.1f Gen%i Dig=%s, Alb=%s Mode=%s DSACode=%x", 
												 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, AutoLoadBoardModeText, m_setupModeString, (UnsignedS)OutputDSACode);
										DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], MeasuredNonReferenceCodePower[SITE_1][DLogIndex], OutputDSANonReferenceCodeNominalOutputPower, 
																		  OutputDSANonReferenceCodeNominalOutputPower - (float)ScalarSourceMeasuredPathPowerTolerance, OutputDSANonReferenceCodeNominalOutputPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
																		  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
										// Log calculated gain
										m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
										testID = GetStage3TestID();
										IO.Print(commentString, "Stg3 OutDSARelGn F=%14.1f Gen%i Dig=%s, Alb=%s Mode=%s DSACode=%x", 
												 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, digitizerString, AutoLoadBoardModeText, m_setupModeString, (UnsignedS)OutputDSACode);
										DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], OutputDSAGain[SITE_1][DLogIndex], OutputDSANominalGain, 
																		  OutputDSANominalGain - (float)ScalarSourceOutputDSAGainTolerance, OutputDSANominalGain + (float)ScalarSourceOutputDSAGainTolerance, 
																		  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
										// Store the calculated gain
										OutputDSAGainArray[SITE_1][DLogIndex][(RFDSAS)OutputDSACode] = OutputDSAGain[SITE_1][DLogIndex];
										// collect the plot data
										if(  (EnableSingleStagePlot) && (OutputDSACode == PlotOutputDSACode) ){
											IO.Print(m_PlotTitleString, "OutputDSAGain: OutputDSACode 0x%x", (UnsignedS)OutputDSACode);
											m_PlotFileNameString = "Stage3Array_GenOpt";
											int dlogPortNum = GetChanFromPinM( SourcePorts[DLogIndex] ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
											PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
											// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
											StageArray[0][m_FrequencyTestIDIndex]                 = FrequencyDouble;  // x-axis frequency
											StageArray[dlogPortNum][m_FrequencyTestIDIndex]       = OutputDSAGain[SITE_1][DLogIndex];		   // y-axis dig power factor
											StageArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = OutputDSANominalGain - (float)ScalarSourceOutputDSAGainTolerance;  // x-axis frequency
											StageArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = OutputDSANominalGain + (float)ScalarSourceOutputDSAGainTolerance;  // x-axis frequency
										}
									}
								} // end for(OutputDSACode
								// Save the coefficients
								pRF32CalObj->Set(RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, SourcePorts, FloatM1D(numPorts, m_FrequencyFloatM), OutputDSAGainArray);
								break;
							case RF_CALIBRATION_STAGE_4: // Characterize the relative gains of the child paths with respect to their parent paths (their secondary reference paths)
								if ((!EnableSingleStagePlot) || (PlotPath == 2) || (PlotPath == 3)) {
									// Measure the "reference" power through RF_SRC_PATH_1
									MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_1, 
																												  GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction);
									// Characterize RF_SRC_PATH_1
									// This always produces a value of 0.0 dB.  It is used to simplify the driver algorithm.  It represents the gain of each secondary reference path with respect to itself.
									Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_1, RF_SRC_PATH_1, 
																			GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState);
								}
								if ((!EnableSingleStagePlot) || (PlotPath == 2)) {
									// Characterize RF_SRC_PATH_2
									Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_2, RF_SRC_PATH_1, 
																			GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState);
								}
								if ((!EnableSingleStagePlot) || (PlotPath == 3)) {
									// Characterize RF_SRC_PATH_3
									Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_3, RF_SRC_PATH_1, 
																			GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState);
								}
								if ((!EnableSingleStagePlot) || (PlotPath == 6) || (PlotPath == 8)) {
									// Measure the "reference" power through RF_SRC_PATH_4
									MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_4, 
																											 GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction);
								}
								if ((!EnableSingleStagePlot) || (PlotPath == 6)) {
									// Characterize RF_SRC_ATH_6
									Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_6, RF_SRC_PATH_4, 
																			GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState);
								}
								if ((!EnableSingleStagePlot) || (PlotPath == 8)) {
									// Characterize RF_SRC_PATH_8
									Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_8, RF_SRC_PATH_4, 
																			GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState);
								}
								if ((!EnableSingleStagePlot) || (PlotPath == 18)) {
									// Measure the "reference" power through RF_SRC_PATH_12
									MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_12, 
																												  GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction);
									// Characterize RF_SRC_PATH_18
									Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, MeasurePorts, RF_SRC_PATH_18, RF_SRC_PATH_12, 
																			GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState);
								}
								break;
							case RF_CALIBRATION_STAGE_6: // Characterize the gain of the incident receive paths
								for (IncidentReceivePathIndex = 8; IncidentReceivePathIndex <= 10; IncidentReceivePathIndex++) {
									// If Plotting, only run the receive path that's being plotted
									if((EnableSingleStagePlot) &&  (PlotPath != IncidentReceivePathIndex)){
										continue;
									}
									switch (IncidentReceivePathIndex) {
									case 8:
										m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_GAIN;
										m_SourcePath = RF_SRC_PATH_12;
										break;
									case 9:
										m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU;
										m_SourcePath = RF_SRC_PATH_4;
										break;
									case 10:
										m_ReceivePath = RF_RCV_PATH_INC_6DB_THRU_THRU;
										m_SourcePath = RF_SRC_PATH_1;
										break;
									}
									// Calculate parameters
									m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
									m_GeneratorLevel = GetGenLevelForDigitizer(m_SourcePath, RFSetup);
									m_RefSrcPathNominalGain = GetSourcePathNominalGain(m_SourcePath, RFSetup);
									m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
									m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
									m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
									GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
									if(PrintDevelopmentEngineeringData){
										cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
										cout << "m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
										cout << "m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
										cout << "m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
										cout << "m_ReceivePath:" + m_ReceivePath << endl;
										cout << "m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
										cout << "m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;
									}
									RFDIAG.SetSource(SourcePorts, m_SourcePath, m_GeneratorLevel, m_FrequencyFloatM);
									RFDIAG.SetMeasureUser(MeasurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
									RF.SetDigitizer(MeasurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
									RF.Prepare();
									TIME.Wait((float)ScalarSourceDelayBetweenSetSourceAndMeasurePowerMeter);
									RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, FloatM1D(numPorts, m_RefSrcPathNominalOutputPower), FloatM1D(numPorts, m_FrequencyFloatM), 
																		MeterMeasuredPowers, FloatM1D(numPorts, m_RefSrcPathNominalOutputPower));
									if (using_sim) {
										MeterMeasuredPowers = FloatM1D(numPorts, m_RefSrcPathNominalOutputPower);
									}
									RFDIAG.StartMeasure(MeasurePorts);
									RFDIAG.ReadPower(MeasurePorts, DigitizerMeasuredPowers, FloatM1D(numPorts, m_RefPathNominalMeasuredPower)); 
									FloatM1D IncidentPathGains = DigitizerMeasuredPowers - MeterMeasuredPowers;
									float NominalIncidentPathGain = m_RefPathNominalMeasuredPower - m_RefSrcPathNominalOutputPower;
									m_IncidentPathTestIDIndex = IncidentReceivePathIndex;
									// Log the output power measurements and the gain
									for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
										digitizerString = m_Digitizers[DLogIndex].GetText();
										m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
										// Log meter measured power
										m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
										testID = GetStage6TestID();
										IO.Print(commentString, "Stg6 MtrMeasPwr F=%14.1f RcvPth%i Gen%i", 
												 m_FrequencyFloatM, (IntS)IncidentReceivePathIndex, m_GeneratorUnderCalNumbers);
										DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], MeterMeasuredPowers[SITE_1][DLogIndex], 
																		  m_RefSrcPathNominalOutputPower, 
																		  m_RefSrcPathNominalOutputPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
																		  m_RefSrcPathNominalOutputPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
																		  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
										// Log digitizer measured power
										m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER_2;
										testID = GetStage6TestID();
										IO.Print(commentString, "Stg6 DigMeasPwr F=%14.1f RcvPth%i Gen%, Dig=%s", 
												 m_FrequencyFloatM, (IntS)IncidentReceivePathIndex, m_GeneratorUnderCalNumbers, digitizerString);
										DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], DigitizerMeasuredPowers[SITE_1][DLogIndex], 
																		  m_RefPathNominalMeasuredPower, 
																		  m_RefPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
																		  m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
																		  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
										// Log calculated gain
										m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
										testID = GetStage6TestID();
										IO.Print(commentString, "Stg6 IncPthRelGn F=%14.1f RcvPth%i", 
												 m_FrequencyFloatM, (IntS)IncidentReceivePathIndex);
										DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], IncidentPathGains[SITE_1][DLogIndex], 
																		  NominalIncidentPathGain, 
																		  NominalIncidentPathGain - (float)ScalarSourceIncidentPathGainTolerance, 
																		  NominalIncidentPathGain + (float)ScalarSourceIncidentPathGainTolerance, 
																		  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
										// collect the plot data
										if(EnableSingleStagePlot){
											IO.Print(m_PlotTitleString, "Incident MeasurePathGain: Path %i", (IntS)IncidentReceivePathIndex);
											m_PlotFileNameString = "Stage6Array_GenOpt";
											int dlogPortNum = GetChanFromPinM( SourcePorts[DLogIndex] ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
											PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
											// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
											StageArray[0][m_FrequencyTestIDIndex]                 = FrequencyDouble;  // x-axis frequency
											StageArray[dlogPortNum][m_FrequencyTestIDIndex]       = IncidentPathGains[SITE_1][DLogIndex];		   // y-axis dig power factor
											StageArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = NominalIncidentPathGain - (float)ScalarSourceIncidentPathGainTolerance;  // x-axis frequency
											StageArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = NominalIncidentPathGain + (float)ScalarSourceIncidentPathGainTolerance;  // x-axis frequency
										}
									} // End for(DLogIndex
									// Save the coefficients
									pRF32CalObj->Set(RF32_SCALAR_MEASURE_RF_PATH_GAIN, SourcePorts, m_ReceivePath, RF_PORT_DISCRIMINATOR_BYPASS, 
													 FloatM1D(numPorts, m_FrequencyFloatM), IncidentPathGains);
								} // end for (IncidentReceivePathIndex
								break;
							default:
								break;
							} // End of switch (Stage)
                            // Check for reset until generic datalogger or system throws an exception
                            if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
						} // End for (FrequencyIndex
					} // End for (AdjacentPortModuleState
				} // End for (GeneratorIndex
				RF.Terminate(SourcePorts);
				RF.Terminate(MeasurePorts);
			} // End for (PortFrequencyStructurelistIterator
		} // End for(FrequencyRestrictionIndex
	} // end for(RFSetupModeIndex
	// Write the plot
	if( EnableSingleStagePlot){
		PlotFileName = m_PlotFileNameString + m_GeneratorOption + "_" + PlotFileNameSuffix;
		PlotFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,	// plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"),		// YLabel,
						   StringS("Tester,Time&Date"),			// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
//		if(useDebugFreq==true)
//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
	}// end if( EnablePlot...
	SaveStartTime=TIME.GetTimer();
	pRF32CalObj->Save(); 
	SaveStopTime=TIME.GetTimer();
	switch (Stage) {
	case RF_CALIBRATION_STAGE_2:
		m_Stage2SaveExecutionTime = SaveStopTime - SaveStartTime;
		break;
	case RF_CALIBRATION_STAGE_3:
		m_Stage3SaveExecutionTime = SaveStopTime - SaveStartTime;
		break;
	case RF_CALIBRATION_STAGE_4:
		m_Stage4SaveExecutionTime = SaveStopTime - SaveStartTime;
		break;
	case RF_CALIBRATION_STAGE_6:
		m_Stage6SaveExecutionTime = SaveStopTime - SaveStartTime;
		break;
	}
	return;
}

void RF32CalScalarSource::Stage5ScalarSourceCalCore(){
	FloatM1D MeasuredPath1Power;
	IntS numPorts;
	StringS commentString;
	int DLogIndex;
	int FrequencyIndex;
	int PortIndex;
	UnsignedM PAGainDigipotCode;
	IntS PAGainDigipotCodeIntS;
	FloatM1D MeasuredOutputPower;
	FloatM1D ReferenceOutputPower;
	float NominalOutputPower;
	float CorrectedNominalOutputPower;
	float AdjustedRefPathNominalMeasuredPower;
	float PAGainChangePerLSB;
	PinML SourcePorts;
	PinML MeasurePorts;
	int testID = 1000;
	RFCalPortFreqList PortFrequencyStructurelist;
	RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;
	RF_CAL_FREQUENCY_RESTRICTION FrequencyRestriction;
	int FrequencyRestrictionIndex;
	RFAutoCalConnectModeS RFAutoCalMode;
	FloatM2D PAOutputPowers;
	FloatM2D PARelativeGains;
	UnsignedS1D Bricks;
	UnsignedS1D Modules;
	utl_IPinML iPorts;
	utl_IPinMLIter iPortsIterator;
	double FrequencyDouble;
	RFGeneratorM1D GeneratorsUnderCal;
	StringS PlotFileName;
	double SaveStartTime;
	double SaveStopTime;

	m_GeneratorOption = 1;
	StageArray.Resize(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal, SV_CONTENT_LOSE);
	PlotGeneratorNumberStringArray.Resize(gPlotArrayWidth, "", SV_CONTENT_LOSE);
	for(FrequencyRestrictionIndex = RF_CAL_FREQUENCY_LESS_THAN_100MHZ; FrequencyRestrictionIndex <= RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ; FrequencyRestrictionIndex++){
		FrequencyRestriction = (RF_CAL_FREQUENCY_RESTRICTION) FrequencyRestrictionIndex;
		if(FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ){
			m_RFMeasureMode = RF_INCIDENT;
			RFAutoCalMode = RF_AUTOCAL_50OHM;
			AutoLoadBoardModeText = "50OHM";
			m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
			m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU;
		}
		else{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
			m_RFMeasureMode = RF_SCALAR;
			RFAutoCalMode = RF_AUTOCAL_THRU;
			AutoLoadBoardModeText = "THRU";
			m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
			m_ReceivePath = RF_RCV_PATH_5;
		}
		// Measure and store the calibration coefficients
//		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);
//		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST);
		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);
		int portCounter = 0; // Use this to restrict to a subset of pins
		for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator){
            if (NumDebugFreqs > 0) {
                (*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs+1);
                double freqStep = 6.0e9/(NumDebugFreqs);
                if( TaskTrace )	cout << "freqStep = " << freqStep << endl;
                (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
                for( int fIndex=1; fIndex<NumDebugFreqs+1; fIndex++)
                {
                    if(freqStep*(double)fIndex > 10.0e6)
                    {
                       (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = round((freqStep*(double)fIndex)/1000000.0)*1000000.0;
                    }
                    else
                        (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = 10e6;
                   if( TaskTrace ) cout << " (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][" << fIndex << "] = " <<  (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] << endl;
                }
            }
			else if (NumDebugFreqs == -1) {
				(*PortFrequencyStructurelistIterator).FrequencyList.Resize(5);
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 1e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 2e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 4e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 6e9;
			}
			else if (NumDebugFreqs == -2) {
				(*PortFrequencyStructurelistIterator).FrequencyList.Resize(19);
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][0] = 10e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][1] = 980e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][2] = 990e6;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][3] = 1e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][4] = 1.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][5] = 1.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][6] = 2e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][7] = 2.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][8] = 2.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][9] = 3e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][10] = 3.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][11] = 3.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][12] = 4e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][13] = 4.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][14] = 4.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][15] = 5e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][16] = 5.98e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][17] = 5.99e9;
				(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][18] = 6e9;
			}
			if (++portCounter > 1) { // Use this to restrict to a subset of pins
//				continue;            // Use this to restrict to a subset of pins
			}
			if (portCounter < 2) { // Use this to restrict to a subset of pins
//				continue;            // Use this to restrict to a subset of pins
			}
			SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
			MeasurePorts = (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) ? (*PortFrequencyStructurelistIterator).PairedPort : SourcePorts;
//			cout << "SourcePorts:" << SourcePorts << endl;
//			cout << "MeasurePorts:" << MeasurePorts << endl;
			numPorts = SourcePorts.GetNumPins();
			PAOutputPowers.Resize((int)numPorts, (((int)PAGainDigipotReferenceCode[SITE_1]) + 1), SV_CONTENT_LOSE);
			PARelativeGains.Resize((int)numPorts, (((int)PAGainDigipotReferenceCode[SITE_1]) + 1), SV_CONTENT_LOSE);
			Bricks.Resize(numPorts);
			Modules.Resize(numPorts);
			RFDIAG.DefineSetup("Setup", SourcePorts, RF_SOURCE_CW, RF_GEN_PER_PORT, 1);
			RF.DefineSetup("Setup", MeasurePorts, RF_MEASURE);
//RFDIAG.SetDebug(RF_DEBUG_INFO);
			RFDIAG.ResolveSetup("Setup");
//RFDIAG.SetDebug(RF_DEBUG_OFF);
			if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) {
				return;
			}
			GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
			if(FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ){
				RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RFAutoCalMode);
			}
			else{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
				RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, MeasurePorts, RFAutoCalMode);
			}
			TIME.Wait((float)ScalarSourceAutoLoadBoardDelay);
			for (FrequencyIndex = 0 ; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize() ; FrequencyIndex++){
				if (FrequencyIndex > 4) { //****************************************************************for 6/17/2011 bug in cal object.  Remove when bug is fixed.
//					continue;
				}
				m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
				// Do not perform scalar source cal for frequencies over 6 GHz.
				if(m_FrequencyFloatM > 6.0e9){
					continue;
				}
				// Use the incident coupler only for frequencies equal to or above 100 MHz.
				if((FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) && (m_FrequencyFloatM < 1.0e8)){
					continue;
				}
				// Use a paired port for frequencies below 100 MHz.
				if((FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) && (m_FrequencyFloatM >= 1.0e8)){
					continue;
				}
				FrequencyDouble = m_FrequencyFloatM[SITE_1];
				m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble/1.0e6 ));
				FloatS FrequencyFloatS(FrequencyDouble);
				m_FrequencyFloatS = FrequencyFloatS;
				if(PrintDevelopmentEngineeringData){
					if(m_FrequencyFloatS.GetDataConfig() == SV_SCALAR_S){
						cout << "It's a scalar" << endl;
					}
					else {
						cout << "It's NOT a scalar" << endl;
					}
				}
				m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_SOURCE_CW);
				m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RF_SOURCE_CW);
				m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
				m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
				m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
				if(PrintDevelopmentEngineeringData){
					cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
					cout << "m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
					cout << "m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
					cout << "m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
					cout << "m_ReceivePath:" + m_ReceivePath << endl;
					cout << "m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
					cout << "m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;
				}
//RFDIAG.SetDebug(RF_DEBUG_INFO);
				RFDIAG.SetSource(SourcePorts, RF_SRC_PATH_1, m_GeneratorLevel, m_FrequencyFloatM); 
//RFDIAG.SetDebug(RF_DEBUG_OFF);
//RFDIAG.Dump(1);
				RFDIAG.SetMeasureUser(MeasurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
				RF.SetDigitizer(MeasurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
				RF.Prepare();
				// At each PA Gain code: measure the output power; calculate and store the calibration coefficient 
				for (PAGainDigipotCode = PAGainDigipotReferenceCode, PAGainDigipotCodeIntS = PAGainDigipotReferenceCodeIntS; PAGainDigipotCode >= PAGainDigipotMinimumCode; --PAGainDigipotCode, --PAGainDigipotCodeIntS) {
					if( (EnableSingleStagePlot) && (PAGainDigipotCodeIntS != PlotPADigipotCode) && (PAGainDigipotCodeIntS != PAGainDigipotReferenceCodeIntS)){
						continue;
					}
					m_PAGainModelIterator = m_PAGainModel.find((unsigned short)PAGainDigipotCode[SITE_1]);
					AdjustedRefPathNominalMeasuredPower = m_RefPathNominalMeasuredPower + m_PAGainModelIterator->second;
					m_PAGainCodeTestIDIndex = PAGainDigipotCode[SITE_1];
					iPorts = UTL_GetInternalPinML(SourcePorts);
					for (PortIndex = 0, iPortsIterator = iPorts.Begin(); PortIndex < numPorts; PortIndex++, iPortsIterator++) {
						Bricks[PortIndex] = (UnsignedS)RF32_BRICK_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
						Modules[PortIndex] = (UnsignedS)RF32_PORT_MOD_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
						// Set PA Gain Digipot to PAGainDigipotCode
						RFDIAG.SetPortDigPot(Bricks[PortIndex], Modules[PortIndex], RF_PORT_DIG_POT_1_CH_2, PAGainDigipotCode[SITE_1]);
					}
					TIME.Wait((float)ScalarSourceDelayBetweenPrepareAndStartMeasure);
					RFDIAG.StartMeasure(MeasurePorts);
//RFDIAG.Dump(1);
 					RFDIAG.ReadPower(MeasurePorts, MeasuredOutputPower, FloatM1D(numPorts, AdjustedRefPathNominalMeasuredPower));
					for (DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
						m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
						PAOutputPowers[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]] = MeasuredOutputPower[SITE_1][DLogIndex];
						// Note that the following line is predicated upon the PAGainDigipotReferenceCode being the first code characterized.
						PARelativeGains[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]] = MeasuredOutputPower[SITE_1][DLogIndex] - PAOutputPowers[SITE_1][DLogIndex][PAGainDigipotReferenceCode[SITE_1]];
						m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
						testID = GetStage5TestID();
						IO.Print(commentString, "Stg5 MeasPwr  F=%14.1f Gen%i Alb=%s Brick%i PrtMod%i DigiPotCode=%u", 
								 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, (IntS)Bricks[DLogIndex], (IntS)Modules[DLogIndex], PAGainDigipotCode[SITE_1]);
						DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], MeasuredOutputPower[SITE_1][DLogIndex], 
														  AdjustedRefPathNominalMeasuredPower, 
														  AdjustedRefPathNominalMeasuredPower - (float)ScalarSourcePath1PowerTolerance, 
														  AdjustedRefPathNominalMeasuredPower + (float)ScalarSourcePath1PowerTolerance, 
														  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
						m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
						testID = GetStage5TestID();
						IO.Print(commentString, "Stg5 PARelGn F= %14.1f Gen%i Alb=%s Brick%i PrtMod%i DigiPotCode=%u", 
								 m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, (IntS)Bricks[DLogIndex], (IntS)Modules[DLogIndex], PAGainDigipotCode[SITE_1]);
						DLogsPassed &= pDatalogger->DLog( testID, SourcePorts[DLogIndex], PARelativeGains[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]], 
														  m_PAGainModelIterator->second, 
														  m_PAGainModelIterator->second - (float)ScalarSourcePARelativeGainTolerance, 
														  m_PAGainModelIterator->second + (float)ScalarSourcePARelativeGainTolerance, 
														  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
						// collect the plot data
						if(  (EnableSingleStagePlot) && ((unsigned)PAGainDigipotCode[SITE_1] == PlotPADigipotCode) ){
							IO.Print(m_PlotTitleString, "PARelativeGain: DigipotCode 0x%x", PAGainDigipotCode[SITE_1]);
							int dlogPortNum = GetChanFromPinM( SourcePorts[DLogIndex] ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
							PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
							// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
							StageArray[0][m_FrequencyTestIDIndex]                 = m_FrequencyFloatM[SITE_1];  // x-axis frequency
							StageArray[dlogPortNum][m_FrequencyTestIDIndex]       = PARelativeGains[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]];		   // y-axis dig power factor
							StageArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = m_PAGainModelIterator->second - (float)ScalarSourcePARelativeGainTolerance;  // x-axis frequency
							StageArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = m_PAGainModelIterator->second + (float)ScalarSourcePARelativeGainTolerance;  // x-axis frequency
						}
					} // End for (DLogIndex
                    // Check for reset until generic datalogger or system throws an exception
                    if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();
				} // End for (PAGainDigipotCode
				// Store coefficients
				for (PortIndex = 0, iPortsIterator = iPorts.Begin(); PortIndex < numPorts; PortIndex++, iPortsIterator++) {
					pRF32CalObj->Set(RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN, 
									(RFModuleS)Modules[PortIndex],  
									 (RFBrickS)Bricks[PortIndex], 
									 m_FrequencyFloatM[SITE_1],
									 FloatS( -10.0), 
									 PARelativeGains[SITE_1][PortIndex]);
				}
			} // End for (FrequencyIndex
			RF.Terminate(SourcePorts);
			RF.Terminate(MeasurePorts);
		} // End for (PortFrequencyStructurelistIterator
	} // End for(FrequencyRestrictionIndex
	// Write the plot
	if( EnableSingleStagePlot){
		PlotFileName = "Stage5Array_GenOpt" + m_GeneratorOption + "_" + PlotFileNameSuffix;
		PlotFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,	// plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"),		// YLabel,
						   StringS("Tester,Time&Date"),			// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
//		if(useDebugFreq==true)
//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
	}// end if( EnablePlot...
	SaveStartTime=TIME.GetTimer();
	pRF32CalObj->Save(); 
	SaveStopTime=TIME.GetTimer();
	m_Stage5SaveExecutionTime = SaveStopTime - SaveStartTime;
}

FloatM1D RF32CalScalarSource::Stage4ScalarSourceMeasureReferencePathPower(RFSetupModeS RFSetup, PinML sourcePorts, PinML SourcePlusAnyAdjacentPorts, PinML measurePorts, 
																		  RFSrcPathS ReferencePath, UnsignedS GeneratorIndex, 
																		  int AdjacentPortModuleState, RF_CAL_FREQUENCY_RESTRICTION frequencyRestriction){
	FloatM1D MeasuredPathPower;
	RFGeneratorM1D GeneratorsUnderCal;
	RFGeneratorM1D GeneratorsConnectedButOff;
	IntS numPorts = sourcePorts.GetNumPins();
	StringS commentString;
	StringS digitizerString;
	StringS ReferencePathString;
	int DLogIndex;
	int testID = 1000;             

	// Calculate parameters
	if(frequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ){
		m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
		switch(ReferencePath) {
		case RF_SRC_PATH_1:
			m_ReceivePath = RF_RCV_PATH_INC_6DB_THRU_THRU;
			break;
		case RF_SRC_PATH_4:
			m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU;
			break;
		case RF_SRC_PATH_11:
			m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_GAIN;
			break;
		case RF_SRC_PATH_12:
			m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_GAIN;
			break;
		default:
			m_ReceivePath = RF_RCV_PATH_INC_6DB_THRU_THRU;
			break;
		}
	}
	else{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
		m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
//		m_AutoLoadBoardOrCouplerGain = -10.0;  // RF_AUTOCAL_THRU_10DB
		switch(ReferencePath) {
		case RF_SRC_PATH_1:
			m_ReceivePath = RF_RCV_PATH_5;
			break;
		case RF_SRC_PATH_4:
			m_ReceivePath = RF_RCV_PATH_5;
			break;
		case RF_SRC_PATH_11:
			m_ReceivePath = RF_RCV_PATH_5;
			break;
		case RF_SRC_PATH_12:
			m_ReceivePath = RF_RCV_PATH_4;
			break;
		default:
			m_ReceivePath = RF_RCV_PATH_5;
			break;
		}
	}
	m_GeneratorLevel = GetGenLevelForDigitizer(ReferencePath, RFSetup);
	m_RefSrcPathNominalGain = GetSourcePathNominalGain(ReferencePath, RFSetup);
	m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
	m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
	m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
	if(PrintDevelopmentEngineeringData){
		cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
		cout << "m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
		cout << "m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
		cout << "m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
		cout << "m_ReceivePath:" + m_ReceivePath << endl;
		cout << "m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
		cout << "m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;
	}
	if (RFSetup == RF_SOURCE_CW) { // Cal the generator selected by GeneratorOption
		RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ReferencePath, m_GeneratorLevel, m_FrequencyFloatM); 
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts);
	}
	else if (GeneratorIndex == 1) { // Cal the generator that produces RF_TONE_1
		RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ReferencePath, m_GeneratorLevel, m_FrequencyFloatM,  -119, m_FrequencyFloatM);
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
		GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
	}
	else { // Cal the generator that produces RF_TONE_2
		RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ReferencePath, -119, m_FrequencyFloatM, m_GeneratorLevel, m_FrequencyFloatM);
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
		GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
	}
	// Measure the "reference" power
	RFDIAG.SetMeasureUser(measurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
	RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x0));
	RF.SetDigitizer(measurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	if(m_FirstMeasure){
		TIME.Wait(0.01);
		m_FirstMeasure = false;
	}
	TIME.Wait((float)ScalarSourceDelayBetweenPrepareAndStartMeasure);
	RFDIAG.StartMeasure(measurePorts);
	RFDIAG.ReadPower(measurePorts, MeasuredPathPower, FloatM1D(numPorts, m_RefPathNominalMeasuredPower)); 
	m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
	m_ReferencePathTestIDIndex = GetPathTestIDIndex(ReferencePath);
	m_ChildPathTestIDIndex = 0;
	testID = GetStage2TestID();
	for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
		digitizerString = m_Digitizers[DLogIndex].GetText();
		m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
		ReferencePathString = ReferencePath.GetText();
		if (RFSetup == RF_SOURCE_CW) {
			IO.Print(commentString, "Stg4 RefPthPwr Ref=%s F=%14.1f Gen%i Alb=%s Mode=%s AdjPrtMod=%s Dig=%s", 
					 ReferencePathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString);
		}
		else {
			m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
			IO.Print(commentString, "Stg4 RefPthPwr Ref=%s F=%14.1f Gen%i Alb=%s Mode=%s AdjPrtMod=%s Dig=%s ButOff%i", 
					 ReferencePathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString, m_GeneratorConnectedButOffNumbers);
		}
		DLogsPassed &= pDatalogger->DLog( testID, sourcePorts[DLogIndex], MeasuredPathPower[SITE_1][DLogIndex], 
										  m_RefPathNominalMeasuredPower, 
										  m_RefPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
										  m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
										  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
	}
	return MeasuredPathPower;
}

void RF32CalScalarSource::Stage4ScalarSourceCharacterizeChildPath(RFSetupModeS RFSetup, PinML sourcePorts, PinML SourcePlusAnyAdjacentPorts, PinML measurePorts, 
												 RFSrcPathS ChildPath, RFSrcPathS ReferencePath, UnsignedS GeneratorIndex, 
												 FloatM1D MeasuredReferencePathPower, int AdjacentPortModuleState){
	RFSourceSetupModeS RFSourceSetup;
	FloatM1D MeasuredChildPathPower;
	UnsignedM1D Generators;
	RFGeneratorM1D GeneratorsUnderCal;
	RFGeneratorM1D GeneratorsConnectedButOff;
	StringS commentString;
	StringS digitizerString;
	StringS ReferencePathString;
	StringS ChildPathString;
	int DLogIndex;
	IntS numPorts = sourcePorts.GetNumPins();
	int testID = 1000;             
	float ChildPathNominalOutputPowerRelativeToReferencePath;
	FloatM1D ChildPathRelativeGains;
	vector <double> calFactor;
	utl_IPinML iSourcePorts;
	utl_IPinMLIter iSourcePortsIterator;

	m_SecondarySrcPathNominalOutputPower = m_RefSrcPathNominalGain + ChildPathNominalGainRelativeToParentPath[ChildPath] + m_GeneratorLevel;
	if (RFSetup == RF_SOURCE_CW) { // Cal the generator selected by GeneratorOption
		RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ChildPath, m_GeneratorLevel, m_FrequencyFloatM); 
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts);
		RFSourceSetup = RF_SOURCE_SETUP_CW;
	}
	else if (GeneratorIndex == 1) { // Cal the generator that produces RF_TONE_1
		RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ChildPath, m_GeneratorLevel, m_FrequencyFloatM, -119, m_FrequencyFloatM);
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
		GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
		RFSourceSetup = RF_SOURCE_SETUP_2TONE;
	}
	else { // Cal the generator that produces RF_TONE_2
		RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ChildPath, -119, m_FrequencyFloatM, m_GeneratorLevel, m_FrequencyFloatM);
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
		GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
		RFSourceSetup = RF_SOURCE_SETUP_2TONE;
	}
	m_SecondaryPathNominalMeasuredPower = m_SecondarySrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
	if(PrintDevelopmentEngineeringData){
		cout << "m_GeneratorLevel:" << m_GeneratorLevel << endl;
		cout << "m_SecondarySrcPathNominalOutputPower:" << m_SecondarySrcPathNominalOutputPower << endl;
		cout << "m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
		cout << "m_ReceivePath:" + m_ReceivePath << endl;
		cout << "m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
		cout << "m_SecondaryPathNominalMeasuredPower:" << m_SecondaryPathNominalMeasuredPower << endl;
	}
	// expect m_RefSrcPathNominalOutputPower to measure the parent and child under identical conditions
	if (ChildPath != RF_SRC_PATH_1) {
		RFDIAG.SetMeasureUser(measurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
		RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x00));
		RF.SetDigitizer(measurePorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();
		TIME.Wait((float)ScalarSourceDelayBetweenPrepareAndStartMeasure);
		RFDIAG.StartMeasure(measurePorts);
		RFDIAG.ReadPower(measurePorts, MeasuredChildPathPower, FloatM1D(numPorts, m_SecondaryPathNominalMeasuredPower));
	}
	else {
		// If the Child Path is RF_SRC_PATH_1, (the reference Path is also RF_SRC_PATH_1) cause the cal factor to be set to 0.0 dB.  This supports a simpler driver algorithm.
		MeasuredChildPathPower = MeasuredReferencePathPower;
	}
	// DLog MeasuredChildPathPower
	m_ChildPathTestIDIndex = GetPathTestIDIndex(ChildPath);
	m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
	testID = GetStage2TestID();
	for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
		digitizerString = m_Digitizers[DLogIndex].GetText();
		m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
		ReferencePathString = ReferencePath.GetText();
		ChildPathString = ChildPath.GetText();
		if (RFSetup == RF_SOURCE_CW) {
			IO.Print(commentString, "Stg4 MeasChildPthPwr Ref=%s Child=%s F=%14.1f Gen%i, Alb=%s Mode=%s AdjPrtMod=%s Dig=%s", 
					 ReferencePathString, ChildPathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString);
		}
		else {
			m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
			IO.Print(commentString, "Stg4 MeasChildPthPwr Ref=%s Child=%s F=%14.1f Gen%i, Alb=%s Mode=%s AdjPrtMod=%s Dig=%s ButOff%i", 
					 ReferencePathString, ChildPathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString, m_GeneratorConnectedButOffNumbers);
		}
		ChildPathNominalOutputPowerRelativeToReferencePath = ChildPathNominalGainRelativeToParentPath[ChildPath];
		DLogsPassed &= pDatalogger->DLog( testID, sourcePorts[DLogIndex], MeasuredChildPathPower[SITE_1][DLogIndex], 
										  m_SecondaryPathNominalMeasuredPower, 
										  m_SecondaryPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
										  m_SecondaryPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance, 
										  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
	}
	ChildPathRelativeGains = MeasuredChildPathPower - MeasuredReferencePathPower;
	// DLog ChildPathRelativeGains
	m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
	testID = GetStage2TestID();
	for(DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) {
		digitizerString = m_Digitizers[DLogIndex].GetText();
		m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
		ReferencePathString = ReferencePath.GetText();
		ChildPathString = ChildPath.GetText();
		if (RFSetup == RF_SOURCE_CW) {
			IO.Print(commentString, "Stg4 ChildPthRelGn Ref=%s Child=%s F=%14.1f Gen=%i Alb=%s %s AdjPrtMod=%s Dig=%s", 
					 ReferencePathString, ChildPathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString);
		}
		else {
			m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
			IO.Print(commentString, "Stg4 ChildPthRelGn Ref=%s Child=%s F=%14.1f Gen%i Alb=%s %s AdjPrtMod=%s Dig=%s ButOff%i", 
					 ReferencePathString, ChildPathString, m_FrequencyFloatM, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString, m_GeneratorConnectedButOffNumbers);
		}
		ChildPathNominalOutputPowerRelativeToReferencePath = ChildPathNominalGainRelativeToParentPath[ChildPath];
		DLogsPassed &= pDatalogger->DLog( testID, sourcePorts[DLogIndex], ChildPathRelativeGains[SITE_1][DLogIndex], 
										  ChildPathNominalOutputPowerRelativeToReferencePath, 
										  ChildPathNominalOutputPowerRelativeToReferencePath - (float)ScalarSourceChildPathPowerRelativeToRefTolerance, 
										  ChildPathNominalOutputPowerRelativeToReferencePath + (float)ScalarSourceChildPathPowerRelativeToRefTolerance, 
										  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
		// collect the plot data
		if(
		   (EnableSingleStagePlot) &&
		   (     ((PlotPath == 2) && (ChildPath == RF_SRC_PATH_2))  ||  
				 ((PlotPath == 3) && (ChildPath == RF_SRC_PATH_3))  ||  
				 ((PlotPath == 6) && (ChildPath == RF_SRC_PATH_6))  ||  
				 ((PlotPath == 8) && (ChildPath == RF_SRC_PATH_8))  ||  
				 ((PlotPath == 18) && (ChildPath == RF_SRC_PATH_18))  
			) &&
		   ((RFSetup == RF_SOURCE_2TONE) == PlotRFSetup2Tone) &&
		   ((m_GeneratorOption == 2) == PlotGeneratorOption2) &&
		   ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) == PlotAdjacentPortModuleEnabled)
		   )
		{
			IO.Print(m_PlotTitleString, "ChildPathRelGain: Path: %i, Setup: %s, AdjPortModState: %s",
					 PlotPath, m_PlotTitleSetupModeString, m_PlotTitleAdjacentPortModuleStateString);
			m_PlotFileNameString = "Stage4Array_GenOpt";
			int dlogPortNum = GetChanFromPinM( sourcePorts[DLogIndex] ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
			PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
			// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
			StageArray[0][m_FrequencyTestIDIndex]                 = m_FrequencyFloatM[SITE_1];  // x-axis frequency
			StageArray[dlogPortNum][m_FrequencyTestIDIndex]       = ChildPathRelativeGains[SITE_1][DLogIndex];		   // y-axis dig power factor
			StageArray[gPlotArrayWidth-2][m_FrequencyTestIDIndex] = ChildPathNominalOutputPowerRelativeToReferencePath - (float)ScalarSourceChildPathPowerRelativeToRefTolerance;  // x-axis frequency
			StageArray[gPlotArrayWidth-1][m_FrequencyTestIDIndex] = ChildPathNominalOutputPowerRelativeToReferencePath + (float)ScalarSourceChildPathPowerRelativeToRefTolerance;  // x-axis frequency
		}
	}
	pRF32CalObj->Set(RF32_SCALAR_SOURCE_PA_INPUT_CIRCUIT_PATH_RELATIVE_GAIN, sourcePorts, ChildPath, FloatM1D(numPorts, m_FrequencyFloatM), RFSourceSetup, GeneratorsUnderCal, 
					 (RF_ADJACENT_PORT_MODULE)AdjacentPortModuleState, ChildPathRelativeGains);
}

float RF32CalScalarSource::GetGenLevelForPowerMeterAndSrcPath1(RFSetupModeS RFSetup)
{
	float GenLevelAt1GHz;
	float GenLevelAt6GHz;
	if(RFSetup == RF_SOURCE_CW) {
		GenLevelAt1GHz = -25.000; //dBm
		GenLevelAt6GHz = -14.00;  //dBm
	}
	else { // RFSetup == RF_SOURCE_2TONE
		GenLevelAt1GHz = -25.000; //dBm
		GenLevelAt6GHz = -14.00;  //dBm
	}
	const float inputOffset = 1.0e9;
	const float inputSpan = 5.0e9;
	float outputOffset = GenLevelAt1GHz;
	float outputSpan = GenLevelAt6GHz - GenLevelAt1GHz;
	// Linear interpolation
	float GenLevel = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	return GenLevel;
}

float RF32CalScalarSource::GetGenLevelForDigitizer(RFSrcPathS Path, RFSetupModeS RFSetup)
{
	float GenLevelAt1GHzPath1; //dBm
	float GenLevelAt6GHzPath1;  //dBm
	float GenLevelAt1GHzPath4; //dBm
	float GenLevelAt6GHzPath4;  //dBm
	float GenLevelAt1GHzPath11; //dBm
	float GenLevelAt6GHzPath11;  //dBm
	float GenLevelAt1GHzPath12; //dBm
	float GenLevelAt6GHzPath12;  //dBm
/*	if(RFSetup == RF_SOURCE_CW) {
		GenLevelAt1GHzPath1 = -36.000; //dBm
		GenLevelAt6GHzPath1 = -7.00;  //dBm 
		GenLevelAt1GHzPath4 = -28.000; //dBm
		GenLevelAt6GHzPath4 = -4.00;  //dBm
		GenLevelAt1GHzPath11 = -28.000; //dBm
		GenLevelAt6GHzPath11 = -4.00;  //dBm
		GenLevelAt1GHzPath12 = -28.000; //dBm
		GenLevelAt6GHzPath12 = -4.00;  //dBm
	}
	else { // RFSetup == RF_SOURCE_2TONE
		GenLevelAt1GHzPath1 = -36.000; //dBm
		GenLevelAt6GHzPath1 = -7.00;  //dBm
		GenLevelAt1GHzPath4 = -28.000; //dBm
		GenLevelAt6GHzPath4 = -4.00;  //dBm
		GenLevelAt1GHzPath11 = -28.000; //dBm
		GenLevelAt6GHzPath11 = -4.00;  //dBm
		GenLevelAt1GHzPath12 = -28.000; //dBm
		GenLevelAt6GHzPath12 = -4.00;  //dBm
	}

	// Changed to the below values 3/19/11
	if(RFSetup == RF_SOURCE_CW) {
		GenLevelAt1GHzPath1 = -36.000; //dBm
		GenLevelAt6GHzPath1 = -14.00;  //dBm 
		GenLevelAt1GHzPath4 = -28.000; //dBm
		GenLevelAt6GHzPath4 = -14.00;  //dBm
		GenLevelAt1GHzPath11 = -41.000; //dBm
		GenLevelAt6GHzPath11 = -14.00;  //dBm
		GenLevelAt1GHzPath12 = -28.000; //dBm
		GenLevelAt6GHzPath12 = -14.00;  //dBm
	}
	else { // RFSetup == RF_SOURCE_2TONE
		GenLevelAt1GHzPath1 = -36.000; //dBm
		GenLevelAt6GHzPath1 = -14.00;  //dBm
		GenLevelAt1GHzPath4 = -28.000; //dBm
		GenLevelAt6GHzPath4 = -14.00;  //dBm
		GenLevelAt1GHzPath11 = -41.000; //dBm
		GenLevelAt6GHzPath11 = -14.00;  //dBm
		GenLevelAt1GHzPath12 = -28.000; //dBm
		GenLevelAt6GHzPath12 = -14.00;  //dBm
	}

	// Changed to the below values 5/17/11
	GenLevelAt100MHzPath1 = -26.800; //dBm
	GenLevelAt1GHzPath1 = -41.500; //dBm
	GenLevelAt6GHzPath1 = -13.00;  //dBm 
	GenLevelAt100MHzPath4 = -28.000; //dBm
	GenLevelAt1GHzPath4 = -28.000; //dBm
	GenLevelAt6GHzPath4 = -14.00;  //dBm
	GenLevelAt100MHzPath11 = -41.000; //dBm
	GenLevelAt1GHzPath11 = -41.000; //dBm
	GenLevelAt6GHzPath11 = -14.00;  //dBm
	GenLevelAt100MHzPath12 = -28.000; //dBm
	GenLevelAt1GHzPath12 = -28.000; //dBm
	GenLevelAt6GHzPath12 = -14.00;  //dBm
 */
	// Changed to the below values 5/18/11
	GenLevelAt1GHzPath1 = -41.500; //dBm
	GenLevelAt6GHzPath1 = -13.00;  //dBm
	GenLevelAt1GHzPath4 = -28.000; //dBm
	GenLevelAt6GHzPath4 = -14.00;  //dBm
	GenLevelAt1GHzPath11 = -41.000; //dBm
	GenLevelAt6GHzPath11 = -14.00;  //dBm
	GenLevelAt1GHzPath12 = -28.000; //dBm
	GenLevelAt6GHzPath12 = -14.00;  //dBm

	if ((m_FrequencyFloatM < 1.0e9) && (m_FrequencyFloatM >= 1.0e8) && (Path == RF_SRC_PATH_1) && (m_ReceivePath == RF_RCV_PATH_INC_6DB_GAIN_THRU)) {
		GenLevelAt6GHzPath1 = -100.0;//-122.445;
	}

	if (m_FrequencyFloatM >= 1.0e8) {
		if ((Path == RF_SRC_PATH_1) && (m_ReceivePath == RF_RCV_PATH_INC_6DB_THRU_THRU)) {
			GenLevelAt1GHzPath1 = -25.172; //dBm
			GenLevelAt6GHzPath1 = 0.979;  //dBm
			if (m_FrequencyFloatM < 1.0e9) {
				GenLevelAt6GHzPath1 = -106.694;  //dBm
			}
		}
		GenLevelAt1GHzPath4 = -24.998; //dBm
		GenLevelAt6GHzPath4 = 1.043;  //dBm
		GenLevelAt1GHzPath12 = -26.124; //dBm
		GenLevelAt6GHzPath12 = -0.931;  //dBm
		if (m_FrequencyFloatM < 1.0e9) {
			GenLevelAt6GHzPath4 = -102.900;  //dBm
			GenLevelAt6GHzPath12 = -102.422;  //dBm
		}
	}

	float inputOffset;
	float inputSpan;
	float outputOffset;
	float outputSpan;

	inputOffset = 1.0e9;
	inputSpan = 5.0e9;
	// Set the constants for the Path under characterization
	switch (Path) {
	case RF_SRC_PATH_1:
		outputOffset = GenLevelAt1GHzPath1;
		outputSpan = GenLevelAt6GHzPath1 - GenLevelAt1GHzPath1;
		break;
	case RF_SRC_PATH_4:
		outputOffset = GenLevelAt1GHzPath4;
		outputSpan = GenLevelAt6GHzPath4 - GenLevelAt1GHzPath4;
		break;
	case RF_SRC_PATH_11:
		outputOffset = GenLevelAt1GHzPath11;
		outputSpan = GenLevelAt6GHzPath11 - GenLevelAt1GHzPath11;
		break;
	case RF_SRC_PATH_12:
		outputOffset = GenLevelAt1GHzPath12;
		outputSpan = GenLevelAt6GHzPath12 - GenLevelAt1GHzPath12;
		break;
	default:
		return -2000.0;
		break;
	}
	// Linear interpolation
	float GenLevel = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	if(!Is2ndGenBrick) {
		GenLevel -= 6.0;
	}
	return GenLevel;
}

float RF32CalScalarSource::GetSourcePathNominalGain(RFSrcPathS Path, RFSetupModeS RFSetup)
{
	// Below constants are calculated from data taken from the chart_raw_data sheet of RF3208_Source_Model.xls
/*	const float path1GainAt1GHz = 27.600;
	const float path1GainAt6GHz = 6.5;
	const float path4GainAt1GHz = 11.1;
	const float path4GainAt6GHz = -8.000;
	const float path11GainAt1GHz = 16.850;
	const float path11GainAt6GHz = -5.400;
	const float path12GainAt1GHz = 1.400;
	const float path12GainAt6GHz = -20.000;
 */
	// Modified empirically
	float path1GainAt1GHz;
	float path1GainAt6GHz;
	float path4GainAt1GHz;
	float path4GainAt6GHz;
	float path11GainAt1GHz;
	float path11GainAt6GHz;
	float path12GainAt1GHz;
	float path12GainAt6GHz;
	if(RFSetup == RF_SOURCE_CW) {
		path1GainAt1GHz = 25.200; //dB
		path1GainAt6GHz = 6.4; //dB
		path4GainAt1GHz = 9.2; //dB
		path4GainAt6GHz = -8.100; //dB
		path11GainAt1GHz = 9.20; //dB
		path11GainAt6GHz = -8.100; //dB
		path12GainAt1GHz = -6.800; //dB
		path12GainAt6GHz = -20.200; //dB
	}
	else { // RFSetup == RF_SOURCE_2TONE
		path1GainAt1GHz = 25.200; //dB
		path1GainAt6GHz = 6.4; //dB
		path4GainAt1GHz = 9.2; //dB
		path4GainAt6GHz = -8.100; //dB
		path11GainAt1GHz = 9.20; //dB
		path11GainAt6GHz = -8.100; //dB
		path12GainAt1GHz = -6.800; //dB
		path12GainAt6GHz = -20.200; //dB
	}
	const float inputOffset = 1.0e9;
	const float inputSpan = 5.0e9;
	float outputOffset;
	float outputSpan;
	// Set the constants for the Path under characterization
	switch (Path) {
	case RF_SRC_PATH_1:
		outputOffset = path1GainAt1GHz;
		outputSpan = path1GainAt6GHz - path1GainAt1GHz;
		break;
	case RF_SRC_PATH_4:
		outputOffset = path4GainAt1GHz;
		outputSpan = path4GainAt6GHz - path4GainAt1GHz;
		break;
	case RF_SRC_PATH_11:
		outputOffset = path11GainAt1GHz;
		outputSpan = path11GainAt6GHz - path11GainAt1GHz;
		break;
	case RF_SRC_PATH_12:
		outputOffset = path12GainAt1GHz;
		outputSpan = path12GainAt6GHz - path12GainAt1GHz;
		break;
	default:
		return -1000.0;
		break;
	}
	// Linear interpolation
	float NominalGain = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	return NominalGain;
}

float RF32CalScalarSource::GetMeasurePathNominalGain(RFRcvPathS Path)
{
	// Below constants are calculated from data taken from the Sheet1 of RF3208_MeasureRanging.xls
/*	const float path3GainAt1GHz = 44.529;
	const float path3GainAt6GHz = 33.580;
	const float path4GainAt1GHz = 27.677;
	const float path4GainAt6GHz = 17.551;
	const float path5GainAt1GHz = 15.677;
	const float path5GainAt6GHz = 5.551;
	const float path6GainAt1GHz = -0.323;
	const float path6GainAt6GHz = -10.449;
	const float path8GainAt1GHz = 55.381;
	const float path8GainAt6GHz = 43.609;
	const float path9GainAt1GHz = 38.529;
	const float path9GainAt6GHz = 27.579;
	const float path10GainAt1GHz = 21.677;
	const float path10GainAt6GHz = 11.551;
 */
	// Modified empirically 5/15/2011
	const float path3GainAt1GHz = 44.529;
	const float path3GainAt6GHz = 33.580;
	const float path4GainAt1GHz = 27.677;
	const float path4GainAt6GHz = 17.551;
	const float path5GainAt1GHz = 15.677;
	const float path5GainAt6GHz = 5.551;
	const float path6GainAt1GHz = -0.323;
	const float path6GainAt6GHz = -10.449;
//	const float path8GainAt1GHz = 61.970;
	const float path8GainAt1GHz = 55.970;
//	float path8GainAt6GHz = 52.315;
	float path8GainAt6GHz = 46.315;
	const float path9GainAt1GHz = 45.411;
	float path9GainAt6GHz = 38.300;
	const float path10GainAt1GHz = 27.177;
	float path10GainAt6GHz = 22.255;

	if ((m_FrequencyFloatM < 1.0e9) && (m_FrequencyFloatM >= 1.0e8)) {
//		path8GainAt6GHz = 169.632;
		path8GainAt6GHz = 163.632;
		path9GainAt6GHz = 163.300;
		path10GainAt6GHz = 129.410;
	}

	const float inputOffset = 1.0e9;
	const float inputSpan = 5.0e9;
	float outputOffset;
	float outputSpan;
	// Set the constants for the Path under characterization
	switch (Path) {
	case RF_RCV_PATH_3:
		outputOffset = path3GainAt1GHz;
		outputSpan = path3GainAt6GHz - path3GainAt1GHz;
		break;
	case RF_RCV_PATH_4:
		outputOffset = path4GainAt1GHz;
		outputSpan = path4GainAt6GHz - path4GainAt1GHz;
		break;
	case RF_RCV_PATH_5:
		outputOffset = path5GainAt1GHz;
		outputSpan = path5GainAt6GHz - path5GainAt1GHz;
		break;
	case RF_RCV_PATH_6:
		outputOffset = path6GainAt1GHz;
		outputSpan = path6GainAt6GHz - path6GainAt1GHz;
		break;
	case RF_RCV_PATH_INC_6DB_GAIN_GAIN:
		outputOffset = path8GainAt1GHz;
		outputSpan = path8GainAt6GHz - path8GainAt1GHz;
		break;
	case RF_RCV_PATH_INC_6DB_GAIN_THRU:
		outputOffset = path9GainAt1GHz;
		outputSpan = path9GainAt6GHz - path9GainAt1GHz;
		break;
	case RF_RCV_PATH_INC_6DB_THRU_THRU:
		outputOffset = path10GainAt1GHz;
		outputSpan = path10GainAt6GHz - path10GainAt1GHz;
		break;
	default:
		return -3000.0;
		break;
	}
	// Linear interpolation
	float NominalGain = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	return NominalGain;
}

float RF32CalScalarSource::GetIncidentCouplerNominalGain()
{
	float incidentCouplerGainAt1GHz;
	float incidentCouplerGainAt6GHz;
	// Below constants have been empirically determined
	if(Is2ndGenBrick) {
		incidentCouplerGainAt1GHz = -27.6;
		incidentCouplerGainAt6GHz = -24.0;
	}
	else {
		incidentCouplerGainAt1GHz = -19.6;
		incidentCouplerGainAt6GHz = -16.0;
	}
	const float inputOffset = 1.0e9;
	const float inputSpan = 5.0e9;
	float outputOffset = incidentCouplerGainAt1GHz;
	float outputSpan = incidentCouplerGainAt6GHz - incidentCouplerGainAt1GHz;
	// Linear interpolation
	float NominalGain = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	return NominalGain;
}

unsigned int RF32CalScalarSource::GetPathTestIDIndex(RFSrcPathS SourcePath) {
	int PathInt = (int)SourcePath;
	switch (PathInt) {
	case 1:
		return 1;
		break;
	case 2:
		return 2;
		break;
	case 3:
		return 3;
		break;
	case 4:
		return 4;
		break;
	case 6:
		return 5;
		break;
	case 8:
		return 6;
		break;
	case 11:
		return 7;
		break;
	case 12:
		return 8;
		break;
	case 18:
		return 9;
		break;
	default:
		return 0;
		break;
	}
}
unsigned int RF32CalScalarSource::GetStage0TestID() {
	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_GeneratorOptionTestIDIndex * 20000);
	TestID += (m_TestedQuantityTestIDIndex * 100000);
	return TestID;
}

unsigned int RF32CalScalarSource::GetStage1TestID() {
	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_RFSetupModeTestIDIndex * 10000);
	TestID += (m_GeneratorOptionTestIDIndex * 20000);
	TestID += (m_AdjacentPortModuleStateTestIDIndex * 40000);
	TestID += (m_TestedQuantityTestIDIndex * 100000);
	return TestID;
}

unsigned int RF32CalScalarSource::GetStage2TestID() {
	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_RFSetupModeTestIDIndex * 10000);
	TestID += (m_GeneratorOptionTestIDIndex * 20000);
	TestID += (m_AdjacentPortModuleStateTestIDIndex * 40000);
	TestID += (m_TestedQuantityTestIDIndex * 100000);
	TestID += (m_ReferencePathTestIDIndex * 1000000);
	TestID += (m_ChildPathTestIDIndex * 10000000);
	return TestID;
}

unsigned int RF32CalScalarSource::GetStage3TestID() {
	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_TestedQuantityTestIDIndex * 10000);
	TestID += (m_OutputDSACodeTestIDIndex * 100000);
	return TestID;
}

unsigned int RF32CalScalarSource::GetStage5TestID() {
	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_TestedQuantityTestIDIndex * 10000);
	TestID += (m_PAGainCodeTestIDIndex * 100000);
	return TestID;
}

unsigned int RF32CalScalarSource::GetStage6TestID() {
	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_TestedQuantityTestIDIndex * 10000);
	TestID += (m_IncidentPathTestIDIndex * 100000);
	return TestID;
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalScalarSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void RF32CalScalarSource::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

BoolS RF32CalScalarSource::ResolveSuccessful(bool printResolveErrorMessages, const char* fileName, unsigned line) {
	BoolS setupResolved = RFDIAG.GetSetupResolved();
	if (!setupResolved && printResolveErrorMessages) {
		cout << "Call to RFDIAG.ResolveSetup() failed at line " << line << " of file: " << fileName << endl;
	}
	return setupResolved;
}

UDSTASK_CLASS(RF32CalScalarSource)


