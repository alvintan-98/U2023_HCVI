// Copyright (C) LTX-Credence Corporation 2010
//  			 All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarSourceUsingDownConverter.cpp
// Description: RF32 DCV source file
// 

#include "RF32CalScalarSourceUsingDownConverter.h"
#include "RF32CalTestIDRegistry.h"  	// for localRegistry[]
#include "DcvDlogControl.h"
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
extern BoolS gRF32LimitFocusedFrequenciesTo6GHz; // used by ScalareSourceCalibration


#define DDC_MEAS_LOOP_MODE 0
#define DDC_MEAS_PROCESS_MODE 1


using namespace DCV;
using namespace std;

static int gPlotArrayWidth = 35;	   // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = 8000;    // 8GHz/1MHz = 8000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 8000=8GHz..8.001GHz
static double gPlotArrayEmptyVal = 0.0;
// static int gNumPlotArrays = 7;
static FloatS2D StageArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static StringS1D PlotGeneratorNumberStringArray(gPlotArrayWidth, "");


const int NumberOfScalarSourceCalSecondaryRefefencePaths = 4;
const int NumberOfScalarSourcePaths = 18;
//IntS PAGainDigipotReferenceCodeIntS = 0xFF; // 255   Note: Both IntS and UnsignedM types of PAGainDigipotReferenceCode are needed
//UnsignedM PAGainDigipotReferenceCode = 0xFF; // 255  Note: Both IntS and UnsignedM types of PAGainDigipotReferenceCode are needed
//UnsignedM PAGainDigipotMinimumCode = 0x80; //128
const float NominalInternalDsa4LSBRelativeGain = 0.0; // dB
const unsigned LowestNonReferenceOutputDSACodeScalarSourceCal = 0x0;
const unsigned HighestNonReferenceOutputDSACodeScalarSourceCal = 0x7F;
const bool PrintResolveErrorMessages = true;
const bool ParallelCalScalarSource = true;
const unsigned MaxNumberOfFrequenciesPerPassInStage2 = 10000; // This will allow 800 frequencies in 1 pass. The actual max number of frequencies has not been calculated
const unsigned MaxNumberOfFrequenciesPerPassInStage3 = 500;
const unsigned MaxNumberOfFrequenciesPerPassInStage4 = 10000; // This will allow 800 frequencies in 1 pass. The actual max number of frequencies has not been calculated
const unsigned MaxNumberOfFrequenciesPerPassInStage5 = 500;
const unsigned MaxNumberOfFrequenciesPerPassInStage6 = 10000; // This will allow 800 frequencies in 1 pass. The actual max number of frequencies has not been calculated


RF32CalScalarSourceUsingDownConverter::RF32CalScalarSourceUsingDownConverter()
{
   if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::RF32CalScalarSourceUsingDownConverter()" << endl;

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
  m_PAGainModel[127] = -3.335;
  m_PAGainModel[126] = -3.373;
  m_PAGainModel[125] = -3.438;
  m_PAGainModel[124] = -3.492;
  m_PAGainModel[123] = -3.545;
  m_PAGainModel[122] = -3.593;
  m_PAGainModel[121] = -3.692;
  m_PAGainModel[120] = -3.749;
  m_PAGainModel[119] = -3.806;
  m_PAGainModel[118] = -3.885;
  m_PAGainModel[117] = -3.971;
  m_PAGainModel[116] = -4.065;
  m_PAGainModel[115] = -4.159;
  m_PAGainModel[114] = -4.246;
  m_PAGainModel[113] = -4.349;
  m_PAGainModel[112] = -4.464;
  m_PAGainModel[111] = -4.566;
  m_PAGainModel[110] = -4.692;
  m_PAGainModel[109] = -4.823;
  m_PAGainModel[108] = -4.947;
  m_PAGainModel[107] = -5.080;
  m_PAGainModel[106] = -5.233;
  m_PAGainModel[105] = -5.388;
  m_PAGainModel[104] = -5.536;
  m_PAGainModel[103] = -5.678;
  m_PAGainModel[102] = -5.841;
  m_PAGainModel[101] = -6.036;
  m_PAGainModel[100] = -6.211;
  m_PAGainModel[99]  = -6.404;
  m_PAGainModel[98]  = -6.588;
  m_PAGainModel[97]  = -6.801;
  m_PAGainModel[96]  = -6.982;
  m_PAGainModel[95]  = -7.156;
  m_PAGainModel[94]  = -7.360;
  m_PAGainModel[93]  = -7.568;
  m_PAGainModel[92]  = -7.794;
  m_PAGainModel[91]  = -8.001;
}

void RF32CalScalarSourceUsingDownConverter::InitParams()
{   
	// Used to initialize Task data
   if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
	// characterization parameters added here.
   AddCharParameter("SelectedSourcePort",     "0 = All Ports, Num = PortNum", IntS(0));
   AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
   AddCharParameter("NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2", IntS(2));
   AddCharParameter("LimitFocusedFrequenciesTo6GHz", "TRUE = Limit Focused Frequencies To 6GHz. FALSE = Allow Focused Frequencies Above 6GHz.", BoolS(true));
   AddCharParameter("EnableSingleStagePlot", "TRUE = Enable Execution and Plotting of a Single Stage.", BoolS(false));

	// changed to taskparameter   AddCharParameter( "StageToRun", "7 = All Stages, Num 0-6 = Single Stage.", IntS(7));

   AddCharParameter("PlotRFSetup2Tone", "TRUE = Plot only RF_SETUP_2TONE. FALSE = Plot only RF_SETUP_CW.", BoolS(false));
   AddCharParameter("PlotGeneratorOption2", "TRUE = Plot only Generator Option 2. FALSE = Plot only Generator Option 1.", BoolS(false));
   AddCharParameter("PlotAdjacentPortModuleEnabled", "TRUE = Plot only Adjacent Port Module Enabled. FALSE = Plot only Adjacent Port Module Disabled.", BoolS(false));
   AddCharParameter("PlotOutputDSACode", "Num 0-127 = DSA Code.", IntS(16));
   AddCharParameter("PlotPADigipotCode", "Num 128-255 = Digipot Code.", IntS(128));
   AddCharParameter("PlotPath", "Num = Path. Paths 4, 11 and 12 are valid for Stage 2. Paths 2, 3, 6, 8 and 18 are valid for Stage 4.", IntS(4));
   AddCharParameter("PlotFileNameSuffix", "May be 0 or any positive integer.", IntS(0));
   AddCharParameter("PrintExecutionTimeData", "TRUE = Enable the printing of execution-time data.", BoolS(false));
   AddCharParameter("PrintDevelopmentEngineeringData", "TRUE = Enable the printing of engineering data.", BoolS(false));
   AddCharParameter("Is2ndGenBrick", "TRUE = Configure Code for Second Gen Brick., FALSE = Configure Code for First Gen Brick.", BoolS(true));
}

void RF32CalScalarSourceUsingDownConverter::TaskSetup() 
{   			 // Hardware setup
	// Hardware setup should be done here.
   if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

	// initialize m_StdfEnable
	StdfEnableRefMeas = false;
	if (getenv("RF32_DCV_SRC_STDF_ENABLE_REF_MEAS"))
		StdfEnableRefMeas = true;

// Populate Task Parameters
   if (!GetTaskParameter("ScalarSourcePath1GainTolerance", ScalarSourcePath1GainTolerance, 12.0)) cout << "Shouldn't get here: Task parameter ScalarSourcePath1GainTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourcePath1GainTolerance = " << ScalarSourcePath1GainTolerance << endl;

   if (!GetTaskParameter("ScalarSourcePath1PowerTolerance", ScalarSourcePath1PowerTolerance, 16.0)) cout << "Shouldn't get here: Task parameter ScalarSourcePath1PowerTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourcePath1PowerTolerance = " << ScalarSourcePath1PowerTolerance << endl;

   if (!GetTaskParameter("ScalarSourceMaximumDigitizerMeasuredPower", ScalarSourceMaximumDigitizerMeasuredPower, 9.5)) cout << "Shouldn't get here: Task parameter ScalarSourceMaximumDigitizerMeasuredPower missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourceMaximumDigitizerMeasuredPower = " << ScalarSourceMaximumDigitizerMeasuredPower << endl;

   if (!GetTaskParameter("ScalarSourceMeasuredPathPowerTolerance", ScalarSourceMeasuredPathPowerTolerance, 16.0)) cout << "Shouldn't get here: Task parameter ScalarSourceMeasuredPathPowerTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourceMeasuredPathPowerTolerance = " << ScalarSourceMeasuredPathPowerTolerance << endl;

   if (!GetTaskParameter("ScalarSourcePathPowerRelativeToPath1Tolerance", ScalarSourcePathPowerRelativeToPath1Tolerance, 12.0)) cout << "Shouldn't get here: Task parameter ScalarSourcePathPowerRelativeToPath1Tolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourcePathPowerRelativeToPath1Tolerance = " << ScalarSourcePathPowerRelativeToPath1Tolerance << endl;

   if (!GetTaskParameter("ScalarSourceOutputDSAGainTolerance", ScalarSourceOutputDSAGainTolerance, 4.0)) cout << "Shouldn't get here: Task parameter ScalarSourceOutputDSAGainTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourceOutputDSAGainTolerance = " << ScalarSourceOutputDSAGainTolerance << endl;

   if (!GetTaskParameter("ScalarSourceIncidentPathGainTolerance", ScalarSourceIncidentPathGainTolerance, 8.0)) cout << "Shouldn't get here: Characterization parameter ScalarSourceIncidentPathGainTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourceIncidentPathGainTolerance = " << ScalarSourceIncidentPathGainTolerance << endl;

   if (!GetTaskParameter("ScalarSourceChildPathPowerRelativeToRefTolerance", ScalarSourceChildPathPowerRelativeToRefTolerance, 12.0)) cout << "Shouldn't get here: Task parameter ScalarSourceChildPathPowerRelativeToRefTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourceChildPathPowerRelativeToRefTolerance = " << ScalarSourceChildPathPowerRelativeToRefTolerance << endl;

   if (!GetTaskParameter("ScalarSourceInternalDsa4LSBRelativeGainTolerance", ScalarSourceInternalDsa4LSBRelativeGainTolerance, 4.0)) cout << "Shouldn't get here: Task parameter ScalarSourceInternalDsa4LSBRelativeGainTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourceInternalDsa4LSBRelativeGainTolerance = " << ScalarSourceInternalDsa4LSBRelativeGainTolerance << endl;

   if (!GetTaskParameter("ScalarSourcePAHighPowerLimit", ScalarSourcePAHighPowerLimit, +9.5)) cout << "Shouldn't get here: Task parameter ScalarSourcePAHighPowerLimit missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourcePAHighPowerLimit = " << ScalarSourcePAHighPowerLimit << endl;

   if (!GetTaskParameter("ScalarSourcePALowPowerLimit", ScalarSourcePALowPowerLimit, -50.0)) cout << "Shouldn't get here: Task parameter ScalarSourcePALowPowerLimit missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourcePALowPowerLimit = " << ScalarSourcePALowPowerLimit << endl;

   if (!GetTaskParameter("ScalarSourcePARelativeGainTolerance", ScalarSourcePARelativeGainTolerance, 8.0)) cout << "Shouldn't get here: Task parameter ScalarSourcePARelativeGainTolerance missing from XML file." << endl;
   if (TaskTrace) cout << "ScalarSourcePARelativeGainTolerance = " << ScalarSourcePARelativeGainTolerance << endl;

   if (!GetTaskParameter("StageToRun", StageToRun, 0)) cout << "Shouldn't get here: Task parameter StageToRun missing from XML file." << endl;
   if (TaskTrace) cout << "StageToRun = " << StageToRun << endl;

// Populate Characterization Parameters from the UI
   if (!GetCharParameter("PrintExecutionTimeData", PrintExecutionTimeData)) cout << "Internal Error: Characaterization Parameter PrintExecutionTimeData not found, defaulting to " << PrintExecutionTimeData << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_PrintExecutionTimeData"; 
	  PrintExecutionTimeData = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (TaskTrace || PrintExecutionTimeData != false) cout << "PrintExecutionTimeData = " << PrintExecutionTimeData <<  endl;

   if (!GetCharParameter("PrintDevelopmentEngineeringData", PrintDevelopmentEngineeringData)) cout << "Internal Error: Characaterization Parameter PrintDevelopmentEngineeringData not found, defaulting to " << PrintDevelopmentEngineeringData << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_PrintDevelopmentEngData"; 
	  PrintDevelopmentEngineeringData = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (TaskTrace || PrintDevelopmentEngineeringData != false) cout << "PrintDevelopmentEngineeringData = " << PrintDevelopmentEngineeringData <<  endl;

   if (!GetCharParameter("EnableSingleStagePlot", EnableSingleStagePlot)) cout << "Internal Error: Characaterization Parameter EnableSingleStagePlot not found, defaulting to " << EnableSingleStagePlot << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_PlotSingleStage"; 
	  EnableSingleStagePlot = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (TaskTrace || EnableSingleStagePlot != false) cout << "EnableSingleStagePlot = " << EnableSingleStagePlot <<  endl;

   if (!GetCharParameter("Is2ndGenBrick", Is2ndGenBrick)) cout << "Internal Error: Characaterization Parameter Is2ndGenBrick not found, defaulting to " << Is2ndGenBrick << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_IsASecondGenBrick"; 
	  Is2ndGenBrick = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (TaskTrace || Is2ndGenBrick != true) cout << "Is2ndGenBrick = " << Is2ndGenBrick <<  endl;

   if (!GetCharParameter("PlotFileNameSuffix", PlotFileNameSuffix)) cout << "Internal Error: Characaterization Parameter PlotFileNameSuffix not found, defaulting to " << PlotFileNameSuffix << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_PlotFileNameSuffix"; 
	  PlotFileNameSuffix = GetInt_OpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (PlotFileNameSuffix < 0) PlotFileNameSuffix = 0;
   if (TaskTrace || PlotFileNameSuffix != false) cout << "PlotFileNameSuffix = " << PlotFileNameSuffix <<  endl;

/* changed to task parameter
	if( !GetCharParameter ("StageToRun", StageToRun) )
		cout<<"Internal Error: Characaterization Parameter StageToRun not found, defaulting to " << StageToRun << endl;
	if( UseOpToolOpVars )
	{
		OpVarName = "ScaSrc_StageToRun"; 
		StageToRun = GetInt_OpVar( OpVarName ); // TODO: remove when characterization parameters are editable in the TestTool.
	}
	if( StageToRun<0 || StageToRun>6 ) StageToRun = 7;
	if( TaskTrace ) cout << "StageToRun = " << StageToRun <<  endl;
*/
   if (!GetCharParameter("PlotRFSetup2Tone", PlotRFSetup2Tone)) cout << "Internal Error: Characaterization Parameter PlotRFSetup2Tone not found, defaulting to " << PlotRFSetup2Tone << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_Plot_RF_SETUP_2TONE"; 
	  PlotRFSetup2Tone = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (TaskTrace || PlotRFSetup2Tone != false) cout << "PlotRFSetup2Tone = " << PlotRFSetup2Tone <<  endl;

   if (!GetCharParameter("PlotGeneratorOption2", PlotGeneratorOption2)) cout << "Internal Error: Characaterization Parameter PlotGeneratorOption2 not found, defaulting to " << PlotGeneratorOption2 << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_Plot_GeneratorOption2"; 
	  PlotGeneratorOption2 = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (TaskTrace || PlotGeneratorOption2 != false) cout << "PlotGeneratorOption2 = " << PlotGeneratorOption2 <<  endl;

   if (!GetCharParameter("PlotAdjacentPortModuleEnabled", PlotAdjacentPortModuleEnabled)) cout << "Internal Error: Characaterization Parameter PlotAdjacentPortModuleEnabled not found, defaulting to " << PlotAdjacentPortModuleEnabled << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_Plot_AdjacentPortModActive"; 
	  PlotAdjacentPortModuleEnabled = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (TaskTrace || PlotAdjacentPortModuleEnabled != false) cout << "PlotAdjacentPortModuleEnabled = " << PlotAdjacentPortModuleEnabled <<  endl;

   if (!GetCharParameter("PlotOutputDSACode", PlotOutputDSACode)) cout << "Internal Error: Characaterization Parameter PlotOutputDSACode not found, defaulting to " << PlotOutputDSACode << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_Plot_OutputDSACode"; 
	  PlotOutputDSACode = GetInt_OpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (PlotOutputDSACode < 0 || PlotOutputDSACode > 127) PlotOutputDSACode = 16;
   if (TaskTrace || PlotOutputDSACode != 16) cout << "PlotOutputDSACode = " << PlotOutputDSACode <<  endl;

   if (!GetCharParameter("PlotPADigipotCode", PlotPADigipotCode)) cout << "Internal Error: Characaterization Parameter PlotPADigipotCode not found, defaulting to " << PlotPADigipotCode << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_Plot_PADigipotCode"; 
	  PlotPADigipotCode = GetInt_OpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (PlotPADigipotCode < 128 || PlotPADigipotCode > 255) PlotPADigipotCode = 128;
   if (TaskTrace || PlotPADigipotCode != 128) cout << "PlotPADigipotCode = " << PlotPADigipotCode <<  endl;

   if (!GetCharParameter("PlotPath", PlotPath)) cout << "Internal Error: Characaterization Parameter PlotPath not found, defaulting to " << PlotPath << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_PathToPlot"; 
	  PlotPath = GetInt_OpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (PlotPath < 2 || PlotPath > 18) PlotPath = 4;
   if (TaskTrace || PlotPath != 4) cout << "PlotPath = " << PlotPath <<  endl;

   if (!GetCharParameter("SelectedSourcePort", SelectedSourcePort)) cout << "Internal Error: Characaterization Parameter SelectedSourcePort not found, defaulting to " << SelectedSourcePort << endl;
   if (UseOpToolOpVars) 
   {
	   OpVarName = "ScaSrc_SelectedSourcePort"; SelectedSourcePort = GetInt_OpVar(OpVarName); 
   }
   if (SelectedSourcePort < 0 || SelectedSourcePort > 32) SelectedSourcePort = 1;
   if (TaskTrace || SelectedSourcePort != 0) cout << "SelectedSourcePort = " << SelectedSourcePort <<  endl;


   if (!GetCharParameter("NumDebugFreqs", NumDebugFreqs)) cout << "Internal Error: Characaterization Parameter NumDebugFreqs not found, defaulting to " << NumDebugFreqs << endl;
   if (UseOpToolOpVars) 
	{
		OpVarName = "ScaSrc_NumDebugFreqs"; 
	  NumDebugFreqs = GetInt_OpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   if (NumDebugFreqs < 2) NumDebugFreqs = 2;
   if (TaskTrace || NumDebugFreqs != 2) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;

   if (!GetCharParameter("DebugFreq", DebugFreq)) cout << "Internal Error: Characaterization Parameter DebugFreq not found, defaulting to " << DebugFreq << endl;
   if (UseOpToolOpVars) {
		OpVarName = "ScaSrc_DebugFreq"; 
	  DebugFreq = GetFloatOpVar(OpVarName);
	} 
   if (TaskTrace || DebugFreq != 0.0) cout << "DebugFreq = " << DebugFreq <<  endl;


   if (!GetCharParameter("LimitFocusedFrequenciesTo6GHz", LimitFocusedFrequenciesTo6GHz)) cout << "Internal Error: Characaterization Parameter LimitFocusedFrequenciesTo6GHz not found, defaulting to " << LimitFocusedFrequenciesTo6GHz << endl;
   if (UseOpToolOpVars) {
		OpVarName = "ScaSrc_LimitFocusedFrequenciesTo6GHz"; 
	  LimitFocusedFrequenciesTo6GHz = GetBoolOpVar(OpVarName); // TODO: remove when characterization parameters are editable in the TestTool.
	}
   LimitFocusedFrequenciesTo6GHz &= ScaSrc_LimitFocusedFrequenciesTo6GHz;
   if ( LimitFocusedFrequenciesTo6GHz != true) cout << "LimitFocusedFrequenciesTo6GHz = " << LimitFocusedFrequenciesTo6GHz <<  endl;

   if (EnableSingleStagePlot && (StageToRun == 3)) 
	{
		PlotRFSetup2Tone = false;
		PlotGeneratorOption2 = false;
		PlotAdjacentPortModuleEnabled = false;
	}
   if (EnableSingleStagePlot && (StageToRun == 6)) 
	{
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot, you must set StageToRun to 0, 1, 2, 3, 4 or 5." <<  endl;
	}
   if (EnableSingleStagePlot && (StageToRun == 2) && (PlotPath != 4) && (PlotPath != 11) && (PlotPath != 12)) 
	{
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot stage 2, you must set PlotPath to 4, 11 or 12." <<  endl;
	}
   if (EnableSingleStagePlot && (StageToRun == 4) && (PlotPath != 2) && (PlotPath != 3) && (PlotPath != 6) && (PlotPath != 8) && (PlotPath != 18)) 
	{
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot stage 4, you must set PlotPath to 2, 3, 6, 8 or 18." <<  endl;
	}
   if (EnableSingleStagePlot && (StageToRun == 6) && (PlotPath != 8) && (PlotPath != 9) && (PlotPath != 10)) 
	{
		EnableSingleStagePlot == false;
		cout <<  endl << "PLOTTING CANCELED.  To plot stage 6, you must set PlotPath to 8, 9, or 10." <<  endl;
	}
   if (PlotRFSetup2Tone) 
	{
		m_PlotTitleSetupModeString = "2Tone";
	}
	else
	{
		m_PlotTitleSetupModeString = "CW";
	}
   if (PlotAdjacentPortModuleEnabled) 
	{
		m_PlotTitleAdjacentPortModuleStateString = "Active  ";
	}
	else
	{
		m_PlotTitleAdjacentPortModuleStateString = "Disabled";
	}

	gRF32LimitFocusedFrequenciesTo6GHz = LimitFocusedFrequenciesTo6GHz;
   if (TaskTrace) cout << "gRF32LimitFocusedFrequenciesTo6GHz = " << gRF32LimitFocusedFrequenciesTo6GHz << endl;

   UseDebugFreq = (DebugFreq >= 10.0e6 && DebugFreq <= 12.0e9);
   if (TaskTrace)	cout << "UseDebugFreq = " << UseDebugFreq << endl;

}
void RF32CalScalarSourceUsingDownConverter::DCVTaskExecute() 
{   	 // Used to execute a Task
	// Basic task attributes
   if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

	// SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
   if (TaskSetupPassed == false) return;
   TaskIncomplete = true;

	double Stage0StartTime = 0.0;
	double Stage0StopTime = 0.0;
	double Stage1StopTime = 0.0;
	double Stage2StopTime = 0.0;
	double Stage3StopTime = 0.0;
	double Stage4StopTime = 0.0;
	double Stage5StopTime = 0.0;
	double Stage6StopTime = 0.0;
	double Stage0ExecutionTime = 0.0;
	double Stage1ExecutionTime = 0.0;
	double Stage2ExecutionTime = 0.0;
	double Stage3ExecutionTime = 0.0;
	double Stage4ExecutionTime = 0.0;
	double Stage5ExecutionTime = 0.0;
	double Stage6ExecutionTime = 0.0;
	double TotalExecutionTime = 0.0;
	double Stage0ExecutionPercentage = 0.0;
	double Stage1ExecutionPercentage = 0.0;
	double Stage2ExecutionPercentage = 0.0;
	double Stage3ExecutionPercentage = 0.0;
	double Stage4ExecutionPercentage = 0.0;
	double Stage5ExecutionPercentage = 0.0;
	double Stage6ExecutionPercentage = 0.0;
	int DateAndTimeStringIndex = 0;

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

	TIME.StartTimer();
	time_t startTime, endTime;
   time(&startTime);
   Stage0StartTime = TIME.GetTimer();

	// Remember Serial/Parallel measurement mode
	PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) after stage6 and in Cleanup


	// Turn off the 6-8 GHz source in the RF32AutoLoadBoard
	RF.SetAutoCalLoadBoardExternalSourceOff();

	// Remember the previous CalMode (Parallel or Serial)
	PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
	// Note: all Stages except Stage 1 will be performed in the specified EngineeringCalMode as defined by the RF32CalSetup Characterization parameter

	// When setting generator level they depend on the type of PA in the port modules 
	SetupGenLevelAddersByBrick();

	// Use no cal factors during Stage 0 characterization
	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
	// Stage 0 calibration - Port Module Relative Gain
   if ((StageToRun == 0) || (StageToRun == 7)) 
	{
		// Set to Serial measurement mode
	  pRF32CalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
		// Note: This task could be performed with parallel measurements, but is being done in Serial for consistency, so as to avoid Stage1 having to compensate for this stage..

		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage0");
	  pDatalogger->DLogTestMessage(1, "Non-DDC");
		Stage0ScalarSourceCalCore();
	}
   Stage0StopTime = TIME.GetTimer();

	// Use only Stage 0 cal factors during the characterization of Stages 1 through 6
	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_BUT_STAGE0);
	// Stage 1 calibration - Primary Regerence Path Gain
   if ((StageToRun == 1) || (StageToRun == 7)) 
	{
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage1");
	  pDatalogger->DLogTestMessage(1, "Non-DDC");
		Stage1ScalarSourceCalCore();
	}
   Stage1StopTime = TIME.GetTimer();

	// Stage 2 calibration - Secondary Reference Path Relative Gain
   if ((StageToRun == 2) || (StageToRun == 7)) 
	{
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage2");
		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_2);
	}
   Stage2StopTime = TIME.GetTimer();

	// Stage 3 calibration - Output DSA Relative Gain
   if ((StageToRun == 3) || (StageToRun == 7)) 
	{
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage3");
		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_3);
	}
   Stage3StopTime = TIME.GetTimer();

	// Stage 4 calibration - PA Input Circuit Relative Gain
   if ((StageToRun == 4) || (StageToRun == 7)) 
	{
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage4");
		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_4);
	}
   Stage4StopTime = TIME.GetTimer();

	// Stage 5 calibration - PA Relative Gain
   if ((StageToRun == 5) || (StageToRun == 7)) 
	{
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage5");
		Stage5ScalarSourceCalCore();
	}
   Stage5StopTime = TIME.GetTimer();

	// Stage 6 calibration - Incident Receive Gain
   if ((StageToRun == 6) || (StageToRun == 7)) 
	{
		pDatalogger->DLogTestTitle("RF32CalScalarSource_Stage6");

		// Set Serial/Parallel measurement mode
		BoolS doSerialScaIncMsrRF = false;	// false=parallel mode  
	  if (!GetTaskParameter("DoSerialScaIncMsrRF", doSerialScaIncMsrRF, doSerialScaIncMsrRF)) cout << "Shouldn't get here: Task parameter DoSerialScaIncMsrRF missing from XML file." << endl;
	  if (TaskTrace)	cout << "doSerialScaIncMsrRF = " << doSerialScaIncMsrRF << endl;
	  if (doSerialScaIncMsrRF == true) 
	  {
		 pRF32CalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
		 pDatalogger->DLogTestMessage(1, "SERIAL");
	  } 
	  else 
	  {
		 pRF32CalObj->LoadEngineeringCalMode(RF_ENG_CAL_PARALLEL);
		 pDatalogger->DLogTestMessage(1, "PARALLEL");
		}

		Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE_6);

		// Return the CalMode back to what it was upon entering this stage. (Serial or Parallel)
	  if (TaskTrace) cout <<  "pRF32CalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
		pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);
	}
   Stage6StopTime = TIME.GetTimer();

   time(&endTime);
	char taskName[256];
   strncpy(taskName, GetExternalName(), 255);
   double diffTime = difftime(endTime, startTime);
   if (PrintExecutionTimeData || TimeTrace) pDatalogger->DLogTestMessage(0, "%s Total time (less last coefficient write) = %f sec.\n", taskName, diffTime);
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
		if( (StageToRun==0) || (StageToRun==7)) cout << "Stage0ExecutionTime = " << Stage0ExecutionTime << " sec., " << Stage0ExecutionPercentage << " %." << endl;
		if( (StageToRun==1) || (StageToRun==7)) cout << "Stage1ExecutionTime = " << Stage1ExecutionTime << " sec., " << Stage1ExecutionPercentage << " %." << endl;
		if( (StageToRun==2) || (StageToRun==7)) cout << "Stage2ExecutionTime = " << Stage2ExecutionTime << " sec., " << Stage2ExecutionPercentage << " %." << endl;
		if( (StageToRun==3) || (StageToRun==7)) cout << "Stage3ExecutionTime = " << Stage3ExecutionTime << " sec., " << Stage3ExecutionPercentage << " %." << endl;
		if( (StageToRun==4) || (StageToRun==7)) cout << "Stage4ExecutionTime = " << Stage4ExecutionTime << " sec., " << Stage4ExecutionPercentage << " %." << endl;
		if( (StageToRun==5) || (StageToRun==7)) cout << "Stage5ExecutionTime = " << Stage5ExecutionTime << " sec., " << Stage5ExecutionPercentage << " %." << endl;
		if( (StageToRun==6) || (StageToRun==7)) cout << "Stage6ExecutionTime = " << Stage6ExecutionTime << " sec., " << Stage6ExecutionPercentage << " %." << endl;
		cout << "TotalExecutionTime  = " << TotalExecutionTime << " sec." << endl;
		if( (StageToRun==0) || (StageToRun==7)) cout << "Stage0SaveExecutionTime = " << m_Stage0SaveExecutionTime << " sec." << endl;
		if( (StageToRun==1) || (StageToRun==7)) cout << "Stage1SaveExecutionTime = " << m_Stage1SaveExecutionTime << " sec." << endl;
		if( (StageToRun==2) || (StageToRun==7)) cout << "Stage2SaveExecutionTime = " << m_Stage2SaveExecutionTime << " sec." << endl;
		if( (StageToRun==3) || (StageToRun==7)) cout << "Stage3SaveExecutionTime = " << m_Stage3SaveExecutionTime << " sec." << endl;
		if( (StageToRun==4) || (StageToRun==7)) cout << "Stage4SaveExecutionTime = " << m_Stage4SaveExecutionTime << " sec." << endl;
		if( (StageToRun==5) || (StageToRun==7)) cout << "Stage5SaveExecutionTime = " << m_Stage5SaveExecutionTime << " sec." << endl;
		if( (StageToRun==6) || (StageToRun==7)) cout << "Stage6SaveExecutionTime = " << m_Stage6SaveExecutionTime << " sec." << endl;

	}

	// restore cal mode
	pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);
   TaskIncomplete = false;

	return;
}


void RF32CalScalarSourceUsingDownConverter::Stage0ScalarSourceCalCore() 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::Stage0ScalarSourceCalCore()" << endl;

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
	stringstream PortStringstream;
	RFGeneratorM1D GeneratorsUnderCal;
	IntS2D GeneratorsUnderCalAllGeneratorOptions;
	RFCalPortFreqList PortFrequencyStructurelist;
	RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;
	PinML OddPorts = GetGabPin(1) + GetGabPin(3) + GetGabPin(5) + GetGabPin(7);
	PinML EvenPorts = GetGabPin(2) + GetGabPin(4) + GetGabPin(6) + GetGabPin(8);
	PinML TwoBrickPorts0 = GetGabPin(1) + GetGabPin(2);
	PinML TwoBrickPorts1 = GetGabPin(3) + GetGabPin(4);
	PinML TwoBrickPorts2 = GetGabPin(5) + GetGabPin(6);
	PinML TwoBrickPorts3 = GetGabPin(7) + GetGabPin(8);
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
   if (ParallelCalScalarSource) 
   { // Parallel cal conditional 10/24/2011
		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST, &MapFFFForScaSrcStage0);
	}
   else 
   {
		PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFForScaSrcStage0);
	}
   for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator) {

	  if (TaskTrace)	cout << "LOOP Frequency structure List" << endl;

	  // Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
	  if (UseDebugFreq) 
	  {
		 if (NumDebugFreqs < 2) 
		 {
			NumDebugFreqs = 2;
		 }
		 (*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs);
		 for (int fIndex = 0; fIndex < NumDebugFreqs; fIndex++) 
		 {
			(*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = DebugFreq;
			if (TaskTrace) cout << "(*PortFrequencyStructurelistIterator).FrequencyList[" << fIndex << "] = " << (*PortFrequencyStructurelistIterator).FrequencyList[fIndex] << endl;
		 }
	  }
	  if (TaskTrace)	cout << "(*PortFrequencyStructurelistIterator).FrequencyList = " << (*PortFrequencyStructurelistIterator).FrequencyList << endl;
	  
		numPorts = (*PortFrequencyStructurelistIterator).Ports.GetNumPins();
	  if (numPorts == 2) 
		{
			BrickUnderCal = RF_SCA_SRC_CAL_BRICK_BOTH;
			PortGroups.at(0) = TwoBrickPorts0;
			PortGroups.at(1) = TwoBrickPorts1;
			PortGroups.at(2) = TwoBrickPorts2;
			PortGroups.at(3) = TwoBrickPorts3;
		}
	  else 
		  if ((*PortFrequencyStructurelistIterator).Ports == PortOne) 
		{
			BrickUnderCal = RF_SCA_SRC_CAL_BRICK_ODD;
			PortGroups.at(0) = OddPorts[0];
			PortGroups.at(1) = OddPorts[1];
			PortGroups.at(2) = OddPorts[2];
			PortGroups.at(3) = OddPorts[3];
		}
		else
		{
			BrickUnderCal = RF_SCA_SRC_CAL_BRICK_EVEN;
			PortGroups.at(0) = EvenPorts[0];
			PortGroups.at(1) = EvenPorts[1];
			PortGroups.at(2) = EvenPorts[2];
			PortGroups.at(3) = EvenPorts[3];
		}
		UnsignedS numFreqs = (*PortFrequencyStructurelistIterator).FrequencyList.GetSize();
		PortOutputPowers[1].Resize(9, numFreqs);
		PortOutputPowers[2].Resize(9, numFreqs);
		InternalDsa4LSBRelativeGain.Resize(9, numFreqs);
		GeneratorsUnderCalAllGeneratorOptions.Resize(3, 9);
		//Measure the Port Module output powers
	  for (PortIndex = 0; PortIndex < 4; PortIndex++) 
		{
			Ports = PortGroups.at(PortIndex);
		 for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex) 
			{
				// If Plotting, only run the generator option that's being plotted
			if ((EnableSingleStagePlot) &&  ((GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2)) 
				{
					continue;
				}
				m_GeneratorOption = GeneratorIndex;
				m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
				RFDIAG.DefineSetup("Setup", Ports, RF_SOURCE_CW, RF_GEN_PER_PORT, m_GeneratorOption);
				RFDIAG.ResolveSetup("Setup");
			if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) 
				{
					return;
				}
				GeneratorsUnderCal = RFDIAG.GetGeneratorID(Ports);
				iPorts = UTL_GetInternalPinML(Ports);
			for (PortIndex2 = 0, iPortsIterator = iPorts.Begin(); PortIndex2 < numPorts; PortIndex2++, iPortsIterator++) 
				{
					iPortsIteratorValue = (*iPortsIterator).GetBoardChannel();
					GeneratorsUnderCalAllGeneratorOptions[GeneratorIndex][iPortsIteratorValue] = GeneratorsUnderCal[SITE_1][PortIndex2];
				} // End for(PortIndex
				//			RFAutoCalTypeS  ALBType = RFDIAG.GetAutoCalLoadBoardType ();;
				//			cout << "RFAutoCalTypeS value: " << ALBType << endl; //*******************************************************
				RFDIAG.ConnectAutoCalLoadBoard(Ports, RF_AUTOCAL_POWER_SENSOR);

				// Reset the Sources and DSA'a to remove any artifacts from the cal of the last Port set
				RF.Initialize(RF_INITIALIZE_PARTIAL);
			if (!using_sim) TIME.Wait(ALBConnectDelay);

			for (FrequencyIndex = 0; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize(); FrequencyIndex++) 
				{
			   if (FrequencyIndex > 4) 
					{ //****************************************************************for 6/17/2011 bug in cal object.  Remove when bug is fixed.
						//					continue;
					}
					m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
					FrequencyDouble = m_FrequencyFloatM[SITE_1];
			   m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble / 1.0e6));

			   // Stage0 Test for Generator Max Frequency- Measuring SPR152577
			   // Skip Frequencies greater than what the ports generators can handle
			   bool portsHandleFreq = PortsHandleFrequency( Ports, FrequencyDouble);
			   if( !portsHandleFreq ) continue;

					m_GeneratorLevel = GetGenLevelForPowerMeterAndSrcPath1(RF_SOURCE_CW);
					m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RF_SOURCE_CW);
					m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
					FloatM1D genLevelM1D = GetGenLevelByPortModType( Ports, m_GeneratorLevel);
					FloatM1D genFreqM1D( Ports.GetNumPins(), m_FrequencyFloatM);
					RFDIAG.SetSource(Ports, RF_SRC_PATH_1, genLevelM1D, genFreqM1D);
//					ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only

					FloatM1D RefSrcPathNominalOutputPowerM1D = GetGenLevelByPortModType( Ports, m_RefSrcPathNominalOutputPower);

					if (RFDumpTrace)
					{
				  for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
					}


			   TIME.Wait(SourceDelay + ExtMeterDelay);
					RFDIAG.MeasureAutoCalLoadBoardPower(Ports, RefSrcPathNominalOutputPowerM1D, 
														genFreqM1D, MeasuredPowers, 
														RefSrcPathNominalOutputPowerM1D);

			   if (using_sim) 
					{
						MeasuredPowers = RefSrcPathNominalOutputPowerM1D; //FloatM1D(numPorts, m_RefSrcPathNominalOutputPower);
					}
					// DLog and store MeasuredPowers
					m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
					iPorts = UTL_GetInternalPinML(Ports);
			   for (DLogIndex = 0, iPortsIterator = iPorts.Begin(); DLogIndex < numPorts; DLogIndex++, iPortsIterator++) {
						iPortsIteratorValue = (*iPortsIterator).GetBoardChannel();
						PortOutputPowers[GeneratorIndex][SITE_1][(*iPortsIterator).GetBoardChannel()][FrequencyIndex] = MeasuredPowers[SITE_1][DLogIndex];
						m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
						m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
						IO.Print(commentString, "CalStg0 PortModPwr   %4.0fMHz G%i", 
								 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers);
						testID = GetStage0TestID();
				  DLogsPassed &= pDatalogger->DLog(testID, Ports[DLogIndex], MeasuredPowers[SITE_1][DLogIndex],
														  RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex], RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex] - (float)ScalarSourcePath1PowerTolerance, 
														  RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex] + (float)ScalarSourcePath1PowerTolerance, DLOG_SCALE_NONE, DLOG_UNIT_DBM, 
														  commentString, 3, STDF_RATIO_LINEAR);
					} // End for(DLogIndex
					// Check for reset until generic datalogger or system throws an exception
			   if (tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception();
				} // End for (FrequencyIndex
			pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of frequencies
			} // End for (GeneratorIndex
		} // End for (PortIndex
		//Calculate and store the calibration coefficients
	  for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex) 
		{
			// If Plotting, only run the generator option that's being plotted
		 if ((EnableSingleStagePlot) &&  ((GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2)) 
			{
				continue;
			}
			m_GeneratorOption = GeneratorIndex;
			m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
		 for (FrequencyIndex = 0; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize(); FrequencyIndex++) 
			{
				m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
				FrequencyDouble = m_FrequencyFloatM[SITE_1];
			m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble / 1.0e6));

			// Stage0 Test for Generator Max Frequency - Storing Calfactors SPR152577
			// Skip Frequencies greater than what the ports generators can handle
			bool portsHandleFreq = PortsHandleFrequency( Ports, FrequencyDouble);
			if( !portsHandleFreq ) continue;


			for (BrickIndex = RF_BRICK_1; BrickIndex <= RF_BRICK_2; ++BrickIndex) 
				{
			   if ((BrickIndex == RF_BRICK_1) && (BrickUnderCal == RF_SCA_SRC_CAL_BRICK_EVEN)) 
					{
						continue;
					}
			   if ((BrickIndex == RF_BRICK_2) && (BrickUnderCal == RF_SCA_SRC_CAL_BRICK_ODD)) 
					{
						continue;
					}
					BrickPorts = (BrickIndex == RF_BRICK_1) ? OddPorts : EvenPorts;
					LowestPortOutputPower = 1000; // all the output powers are certain to be less than 1000 dBm
					iBrickPorts = UTL_GetInternalPinML(BrickPorts);
			   for (iBrickPortsIterator = iBrickPorts.Begin(); !iBrickPortsIterator.End(); iBrickPortsIterator++) 
					{
						if (PortOutputPowers[GeneratorIndex][SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex] <  LowestPortOutputPower) 
						{
							LowestPortOutputPower = PortOutputPowers[GeneratorIndex][SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex];
							LowestOutputPowerPortIndex = (*iBrickPortsIterator).GetBoardChannel();
						}
					}
			   for (iBrickPortsIterator = iBrickPorts.Begin(); !iBrickPortsIterator.End(); iBrickPortsIterator++) 
					{
						if (((*iBrickPortsIterator).GetBoardChannel()) == LowestOutputPowerPortIndex) 
						{
							InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex] = 0.0;
						}
						else
						{
							InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex] = 
							(PortOutputPowers[GeneratorIndex][SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex]) - (PortOutputPowers[GeneratorIndex][SITE_1][LowestOutputPowerPortIndex][FrequencyIndex]);
						}
					}
					// DLog and store Cal Coefficients
					m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
			   for (iBrickPortsIterator = iBrickPorts.Begin(); !iBrickPortsIterator.End(); iBrickPortsIterator++) 
					{
						iBrickPortsIteratorValue = (*iBrickPortsIterator).GetBoardChannel();
						m_GeneratorUnderCalNumbers = GeneratorsUnderCalAllGeneratorOptions[GeneratorIndex][iBrickPortsIteratorValue];
						m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
						IO.Print(commentString, "CalStg0 RelativeGain %4.0fMHz G%i", 
								 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers/*m_GeneratorUnderCalNumbers*/);
						CurrentPort = GetGabPin((*iBrickPortsIterator).GetBoardChannel());
						testID = GetStage0TestID();
						DLogsPassed &= pDatalogger->DLog(testID, CurrentPort[0], InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex],
														  NominalInternalDsa4LSBRelativeGain, 
														  NominalInternalDsa4LSBRelativeGain - (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance, 
														  NominalInternalDsa4LSBRelativeGain + (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance, 
														  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);

				  pRF32CalObj->Set(RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN, RF32_PORT_MOD_PORT((RF_PORT)(*iBrickPortsIterator).GetBoardChannel()), 
									(RFBrickS)BrickIndex, (RFModuleS)(int)GeneratorIndex, FrequencyDouble, InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex]);
						// collect the plot data
				  if (EnableSingleStagePlot) 
						{
							m_PlotTitleString = "InternalDsa4LSBRelativeGain";
							int dlogPortNum = (RF_PORT)(*iBrickPortsIterator).GetBoardChannel(); if (dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
							PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
							// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
							StageArray[0][m_FrequencyTestIDIndex]   			  = FrequencyDouble;  // x-axis frequency
							StageArray[dlogPortNum][m_FrequencyTestIDIndex] = InternalDsa4LSBRelativeGain[SITE_1][(*iBrickPortsIterator).GetBoardChannel()][FrequencyIndex]; // y-axis gain
							StageArray[gPlotArrayWidth - 2][m_FrequencyTestIDIndex] = NominalInternalDsa4LSBRelativeGain - (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance;  // x-axis frequency
							StageArray[gPlotArrayWidth - 1][m_FrequencyTestIDIndex] = NominalInternalDsa4LSBRelativeGain + (float)ScalarSourceInternalDsa4LSBRelativeGainTolerance;  // x-axis frequency
						}
						// Check for reset until generic datalogger or system throws an exception
				  if (tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception();
					} // End for (iBrickPortsIterator
				} // End for (BrickIndex
			} // End for (FrequencyIndex
		} // End for (GeneratorIndex
	} // End for (PortFrequencyStructurelistIterator
	// Write the plot
   if (EnableSingleStagePlot) 
	{
		PlotFileName = "Stage0Array_GenOpt" + m_GeneratorOption + "_" + PlotFileNameSuffix;
	  PlotFloatS2DArray(StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,   // plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"), 	// YLabel,
						   StringS("Tester,Time&Date"), 		// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
//		if(useDebugFreq==true)
//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
   } // end if( EnablePlot...
   SaveStartTime = TIME.GetTimer();
	pRF32CalObj->Save(); 
   SaveStopTime = TIME.GetTimer();
	m_Stage0SaveExecutionTime = SaveStopTime - SaveStartTime;
}

void RF32CalScalarSourceUsingDownConverter::Stage1ScalarSourceCalCore()
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::Stage1ScalarSourceCalCore()" << endl;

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
	float RefSrcPathNominalOutputPowerAtMinus4dB; // cjb 20120411
	float RefSrcPathNominalOutputPowerAtMinus8dB; // cjb 20120411
	float RefSrcPathNominalOutputPowerAtMinus12dB; // cjb 20120411
	StringS commentStringAtMinus4dB; // cjb 20120411
	StringS commentStringAtMinus8dB; // cjb 20120411
	StringS commentStringAtMinus12dB; // cjb 20120411


	StageArray.Resize(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal, SV_CONTENT_LOSE);
	PlotGeneratorNumberStringArray.Resize(gPlotArrayWidth, "", SV_CONTENT_LOSE);

   if (TaskTrace)	cout << "Test 1" << endl;



   for (RFSetupModeIndex = 0; RFSetupModeIndex <= 1; RFSetupModeIndex++) 
	{
	  if (TaskTrace)	cout << "For Setup Mode" << endl;
	  if (RFSetupModeIndex == 0) 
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
		// If Plotting, only run the RFSetup state that's being plotted
	  if ((EnableSingleStagePlot) &&  ((RFSetup == RF_SOURCE_2TONE) != PlotRFSetup2Tone)) 
		{
			continue;
		}
	  if ((RFDIAG.GetNumGeneratorOptions() != 2) && (RFSetup == RF_SOURCE_2TONE)) 
		{
			continue;
		}
	  if (ParallelCalScalarSource) { // Parallel cal conditional 10/24/2011
			PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST, &MapFFFRemoveAbove6GHz);
		}
	  else 
	  {
			PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
		}
		int portCounter = 0; // Use this to restrict to a subset of pins
	  for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator) 
		{

		 if (TaskTrace)	cout << "LOOP Frequency structure List" << endl;

			// Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
		 if (UseDebugFreq) 
			{
			if (NumDebugFreqs < 2) 
				{
					NumDebugFreqs = 2;
				}
			(*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs);
			for (int fIndex = 0; fIndex < NumDebugFreqs; fIndex++) 
				{
			   (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = DebugFreq;
			   if (TaskTrace) cout << "(*PortFrequencyStructurelistIterator).FrequencyList[" << fIndex << "] = " << (*PortFrequencyStructurelistIterator).FrequencyList[fIndex] << endl;
			}
		 }
		 if (TaskTrace)	cout << "(*PortFrequencyStructurelistIterator).FrequencyList = " << (*PortFrequencyStructurelistIterator).FrequencyList << endl;
/*
			if( ++portCounter > 9 )
			{ // Use this to restrict to a subset of pins
//				continue;   		 // Use this to restrict to a subset of pins
			}
			if( portCounter < 2 )
			{ // Use this to restrict to a subset of pins
//				continue;   		 // Use this to restrict to a subset of pins
			}
*/
			SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
			AdjacentPorts = (*PortFrequencyStructurelistIterator).AdjacentPorts;
			numPorts = SourcePorts.GetNumPins();
			FloatM1D MeasuredPowers(numPorts); // cjb 20120411
			FloatM2D OutputDSAGainArray(numPorts, 128); // cjb 20120411
			FloatM1D MeasuredPowersAtMinus4dB(numPorts); // cjb 20120411
			FloatM1D MeasuredPowersAtMinus8dB(numPorts); // cjb 20120411
			FloatM1D MeasuredPowersAtMinus12dB(numPorts); // cjb 20120411
			FloatM1D OutputDSAGainsAtMinus4dB(numPorts); // cjb 20120411
			FloatM1D OutputDSAGainsAtMinus8dB(numPorts); // cjb 20120411
			FloatM1D OutputDSAGainsAtMinus12dB(numPorts); // cjb 20120411

			// Reset the Sources and DSA'a to remove any artifacts from the cal of the last Port set
			RF.Initialize(RF_INITIALIZE_PARTIAL);
		 if (!using_sim) TIME.Wait(3e-3);

			// Allow for selecting an individual port (skip non-selected port)
			PinM srcPort1 = SourcePorts[0];
			PinM srcPort2 = SourcePorts[0];
			IntS numsrcPorts = SourcePorts.GetNumPins();
		 if (numsrcPorts > 1) srcPort2 = SourcePorts[1];
		 IntS Port1Num = IntS(GetChanFromPinM(srcPort1));
		 IntS Port2Num = IntS(GetChanFromPinM(srcPort2));
		 bool isScaSrcCalSelectedPort = (SelectedSourcePort == IntS(GetChanFromPinM(srcPort1)) || SelectedSourcePort == IntS(GetChanFromPinM(srcPort2)));
		 if (TaskTrace)	cout << "isScaSrcCalSelectedPort = " << isScaSrcCalSelectedPort << endl;
		 if (SelectedSourcePort != 0  && !isScaSrcCalSelectedPort) 
		 {
			cout << "Skipping Ports " << SourcePorts << endl;
			continue;
		 }

		 for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex) 
		 {
			// If Plotting, only run the generator option that's being plotted
			if ((EnableSingleStagePlot) &&  ((GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2)) 
			{
			   continue;
			}
			m_GeneratorOption = (RFSetup == RF_SOURCE_CW) ? GeneratorIndex : (UnsignedS)1; // Only for RF_SOURCE_CW, the generator-under-cal is selected by GeneratorOption
			m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
			for (AdjacentPortModuleState = RF_ADJACENT_PORT_MODULE_DISABLED; AdjacentPortModuleState <= RF_ADJACENT_PORT_MODULE_ACTIVE; AdjacentPortModuleState++) 
			{
			   // If Plotting, only run the AdjacentPortModuleState that's being plotted
			   if ((EnableSingleStagePlot) &&  ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) != PlotAdjacentPortModuleEnabled)) 
					{
						continue;
					}
					m_AdjacentPortModuleStateText = (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) ? "AdjPortModACTIVE  " : "AdjPortModDISABLED";
			   if (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) 
					{
						SourcePlusAnyAdjacentPorts = SourcePorts + AdjacentPorts;
						m_AdjacentPortModuleStateTestIDIndex = 1;
						RFDIAG.DefineSetup("Setup", SourcePlusAnyAdjacentPorts, RFSetup, RF_GEN_SPLIT, m_GeneratorOption); // The driver ignores m_GeneratorOption in the split case
					}
					else
					{ // AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED
						SourcePlusAnyAdjacentPorts = SourcePorts;
						m_AdjacentPortModuleStateTestIDIndex = 0;
						RFDIAG.DefineSetup("Setup", SourcePorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);  // The driver ignores m_GeneratorOption in the split case
					}
					RFDIAG.ResolveSetup("Setup");
			   if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) 
					{
						return;
					}
					RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RF_AUTOCAL_POWER_SENSOR);
			   TIME.Wait(ALBConnectDelay);
			   for (FrequencyIndex = 0; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize(); FrequencyIndex++) 
					{
						m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
						FrequencyDouble = m_FrequencyFloatM[SITE_1];
                        m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble / 1.0e6));
						m_GeneratorLevel = GetGenLevelForPowerMeterAndSrcPath1(RFSetup);
						m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
						m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
						RefSrcPathNominalOutputPowerAtMinus4dB = m_RefSrcPathNominalOutputPower - 4.0; // cjb 20120411
						RefSrcPathNominalOutputPowerAtMinus8dB = m_RefSrcPathNominalOutputPower - 8.0; // cjb 20120411
						RefSrcPathNominalOutputPowerAtMinus12dB = m_RefSrcPathNominalOutputPower - 12.0; // cjb 20120411
						
						FloatM1D RefSrcPathNominalOutputPowerM1D = GetGenLevelByPortModType( SourcePorts, m_RefSrcPathNominalOutputPower);
						FloatM1D RefSrcPathNominalOutputPowerAtMinus4dBM1D = GetGenLevelByPortModType( SourcePorts, RefSrcPathNominalOutputPowerAtMinus4dB);
						FloatM1D RefSrcPathNominalOutputPowerAtMinus8dBM1D = GetGenLevelByPortModType( SourcePorts, RefSrcPathNominalOutputPowerAtMinus8dB);
						FloatM1D RefSrcPathNominalOutputPowerAtMinus12dBM1D = GetGenLevelByPortModType( SourcePorts, RefSrcPathNominalOutputPowerAtMinus12dB);

				  // Stage1 Test for Generator Max Frequency SPR152577
				  // Skip Frequencies greater than what the ports generators can handle
				  bool portsHandleFreq = PortsHandleFrequency( SourcePlusAnyAdjacentPorts, FrequencyDouble);
				  if( !portsHandleFreq ) continue;

//RFDIAG.SetDebug(RF_DEBUG_INFO);
				  FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePlusAnyAdjacentPorts, m_GeneratorLevel);
				  FloatM1D genFreqM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), m_FrequencyFloatM);
				  FloatM1D offLevelM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), -119.0);
				  if (RFSetup == RF_SOURCE_CW) 
						{ // Cal the generator selected by GeneratorOption
							RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, genLevelM1D, genFreqM1D);
//							ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
							GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
						}
				  else 
					  if (GeneratorIndex == 1) 
						{ // Cal the generator that produces RF_TONE_1
							RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, genLevelM1D, genFreqM1D, offLevelM1D, genFreqM1D);
//							ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
							GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
							GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
						}
						else
						{ // Cal the generator that produces RF_TONE_2
							RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, offLevelM1D, genFreqM1D, genLevelM1D, genFreqM1D);
//							ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
							GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
							GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
						}
//RFDIAG.SetDebug(RF_DEBUG_OFF);

				  TIME.Wait(SourceDelay + ExtMeterDelay);

						if (RFDumpTrace)
						{
					 for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
						}

						RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, RefSrcPathNominalOutputPowerM1D, 
															FloatM1D(numPorts, m_FrequencyFloatM), 
															MeasuredPowers, 
															RefSrcPathNominalOutputPowerM1D);
				  if ((RFSetup == RF_SOURCE_CW) && (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED) && (GeneratorIndex == 1)) 
				  { // cjb 20120411
							RFDIAG.SetPortOutputDSA(SourcePorts, UnsignedM1D(numPorts, 0x10)); // -4dB
							TIME.Wait(DSADelay);
							RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, RefSrcPathNominalOutputPowerM1D, FloatM1D(numPorts, m_FrequencyFloatM), MeasuredPowersAtMinus4dB, 
																RefSrcPathNominalOutputPowerM1D);
							RFDIAG.SetPortOutputDSA(SourcePorts, UnsignedM1D(numPorts, 0x20)); // -8dB
							TIME.Wait(DSADelay);
							RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, RefSrcPathNominalOutputPowerM1D, FloatM1D(numPorts, m_FrequencyFloatM), MeasuredPowersAtMinus8dB, 
																RefSrcPathNominalOutputPowerM1D);
							RFDIAG.SetPortOutputDSA(SourcePorts, UnsignedM1D(numPorts, 0x30)); // -12dB
							TIME.Wait(DSADelay);
							RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, RefSrcPathNominalOutputPowerM1D, FloatM1D(numPorts, m_FrequencyFloatM), MeasuredPowersAtMinus12dB, 
																RefSrcPathNominalOutputPowerM1D);
							RFDIAG.SetPortOutputDSA(SourcePorts, UnsignedM1D(numPorts, 0x0)); // 0dB
							OutputDSAGainsAtMinus4dB = MeasuredPowersAtMinus4dB - MeasuredPowers;
							OutputDSAGainsAtMinus8dB = MeasuredPowersAtMinus8dB - MeasuredPowers;
							OutputDSAGainsAtMinus12dB = MeasuredPowersAtMinus12dB - MeasuredPowers;
						}
				  if (using_sim) 
						{
							MeasuredPowers = FloatM1D(numPorts, m_RefSrcPathNominalOutputPower);
						}
				  if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
				  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
				  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;

						// DLog MeasuredPowers
				  for (DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) 
						{
					 if ((PrintDevelopmentEngineeringData) && (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE)) cout << "\t Adjacent Port:" << AdjacentPorts[DLogIndex].GetText() << endl;

							m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
							m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
							m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
							// Generate a comment string for CW mode
					 if (RFSetup == RF_SOURCE_CW) 
							{
								IO.Print(commentString, "CalStg1 Path1Pwr   	%4.0fMHz G%i %s %s", 
										 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText);
						if ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED) && (GeneratorIndex == 1)) 
						{ // cjb 20120411
									// Generate a comment strings for CW mode at -4, -8 and -12dB
									IO.Print(commentStringAtMinus4dB, "CalStg1 Path1PwrM4dB   %4.0fMHz G%i %s %s", 
											 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText);
									IO.Print(commentStringAtMinus8dB, "CalStg1 Path1PwrM8dB   %4.0fMHz G%i %s %s", 
											 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText);
									IO.Print(commentStringAtMinus12dB, "CalStg1 Path1PwrM12dB  %4.0fMHz G%i %s %s", 
											 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText);
								}
							}
							else
							{
								// Generate a comment string for 2-tone mode
								m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
								IO.Print(commentString, "CalStg1 Path1Pwr   	%4.0fMHz G%i %s %s OffG%i", 
										 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
							}
							Path1NominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
							m_BrickTestIDIndex = (IntS(GetChanFromPinM(SourcePorts[DLogIndex])) % 2);
							testID = GetStage1TestID();
					 DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeasuredPowers[SITE_1][DLogIndex], 
													  RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex], 
													  RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex] - (float)ScalarSourcePath1PowerTolerance,
													  RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex] + (float)ScalarSourcePath1PowerTolerance, 
													  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
					 if ((RFSetup == RF_SOURCE_CW) && (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED) && (GeneratorIndex == 1)) 
					 { // cjb 20120411
								m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER_M4DB;
								testID = GetStage1TestID();
						DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeasuredPowersAtMinus4dB[SITE_1][DLogIndex], 
														 RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex], 
														 RefSrcPathNominalOutputPowerAtMinus4dBM1D[SITE_1][DLogIndex] - (float)ScalarSourcePath1PowerTolerance,
														 RefSrcPathNominalOutputPowerAtMinus4dBM1D[SITE_1][DLogIndex] + (float)ScalarSourcePath1PowerTolerance, 
														 DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentStringAtMinus4dB, 3, STDF_RATIO_LINEAR);
								m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER_M8DB;
								testID = GetStage1TestID();
						DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeasuredPowersAtMinus8dB[SITE_1][DLogIndex], 
														 RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex], 
														 RefSrcPathNominalOutputPowerAtMinus8dBM1D[SITE_1][DLogIndex] - (float)ScalarSourcePath1PowerTolerance,
														 RefSrcPathNominalOutputPowerAtMinus8dBM1D[SITE_1][DLogIndex] + (float)ScalarSourcePath1PowerTolerance, 
														 DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentStringAtMinus8dB, 3, STDF_RATIO_LINEAR);
								m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER_M12DB;
								testID = GetStage1TestID();
						DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeasuredPowersAtMinus12dB[SITE_1][DLogIndex], 
														 RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex], 
														 RefSrcPathNominalOutputPowerAtMinus12dBM1D[SITE_1][DLogIndex] - (float)ScalarSourcePath1PowerTolerance,
														 RefSrcPathNominalOutputPowerAtMinus12dBM1D[SITE_1][DLogIndex] + (float)ScalarSourcePath1PowerTolerance, 
														 DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentStringAtMinus12dB, 3, STDF_RATIO_LINEAR);
								IO.Print(commentStringAtMinus4dB, "CalStg1 ODSARelGnM4dB  %4.0fMHz G%i %s ODSACode 0x10", 
										 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString);
								m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN_M4DB;
								testID = GetStage1TestID();
						DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], OutputDSAGainsAtMinus4dB[SITE_1][DLogIndex], 
														 -4.0,
														 -4.0 - (float)ScalarSourceOutputDSAGainTolerance, 
														 -4.0 + (float)ScalarSourceOutputDSAGainTolerance, 
																  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentStringAtMinus4dB, 3, STDF_RATIO_LINEAR);
								IO.Print(commentStringAtMinus8dB, "CalStg1 ODSARelGnM8dB  %4.0fMHz G%i %s ODSACode 0x20", 
										 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString);
								m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN_M8DB;
								testID = GetStage1TestID();
						DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], OutputDSAGainsAtMinus8dB[SITE_1][DLogIndex], 
														 -8.0,
														 -8.0 - (float)ScalarSourceOutputDSAGainTolerance, 
														 -8.0 + (float)ScalarSourceOutputDSAGainTolerance, 
																  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentStringAtMinus8dB, 3, STDF_RATIO_LINEAR);
								IO.Print(commentStringAtMinus12dB, "CalStg1 ODSARelGnM12dB %4.0fMHz G%i %s ODSACode 0x30", 
										 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString);
								m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN_M12DB;
								testID = GetStage1TestID();
						DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], OutputDSAGainsAtMinus12dB[SITE_1][DLogIndex], 
														 -12.0,
														 -12.0 - (float)ScalarSourceOutputDSAGainTolerance, 
														 -12.0 + (float)ScalarSourceOutputDSAGainTolerance, 
																  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentStringAtMinus12dB, 3, STDF_RATIO_LINEAR);
								// Store the calculated gain
								OutputDSAGainArray[SITE_1][DLogIndex][(RFDSAS)0x10] = OutputDSAGainsAtMinus4dB[SITE_1][DLogIndex];
								OutputDSAGainArray[SITE_1][DLogIndex][(RFDSAS)0x20] = OutputDSAGainsAtMinus8dB[SITE_1][DLogIndex];
								OutputDSAGainArray[SITE_1][DLogIndex][(RFDSAS)0x30] = OutputDSAGainsAtMinus12dB[SITE_1][DLogIndex];
							}
					   }

						FloatM1D srcLevelM1D = GetGenLevelByPortModType( SourcePorts, m_GeneratorLevel);
						FloatM1D PrimaryReferenceSourcePathGains = MeasuredPowers - srcLevelM1D; 
						// DLog PrimaryReferenceSourcePathGains
						BoolM1D CalCoefficientsValid(numPorts);
				  for (DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) 
						{
							m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
							m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
							m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
					 if (RFSetup == RF_SOURCE_CW) 
							{
								// Generate a comment string for CW mode
								IO.Print(commentString, "CalStg1 Path1Gain  	%4.0fMHz G%i %s %s", 
										 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText);
							}
							else
							{
								// Generate a comment string for 2-tone mode
								m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
								IO.Print(commentString, "CalStg1 Path1Gain  	%4.0fMHz G%i %s %s OffG%i", 
										 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
							}
							Path1NominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
							m_BrickTestIDIndex = (IntS(GetChanFromPinM(SourcePorts[DLogIndex])) % 2);
							testID = GetStage1TestID();
					 DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], PrimaryReferenceSourcePathGains[SITE_1][DLogIndex], 
													  Path1NominalGain,
													  Path1NominalGain - (float)ScalarSourcePath1GainTolerance, 
													  Path1NominalGain + (float)ScalarSourcePath1GainTolerance, 
															  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
							// collect the plot data
					 if (
							  (EnableSingleStagePlot) &&
							  ((RFSetup == RF_SOURCE_2TONE) == PlotRFSetup2Tone) &&
							  ((GeneratorIndex == ((UnsignedS)2)) == PlotGeneratorOption2) &&
							  ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) == PlotAdjacentPortModuleEnabled)
							  )
							{
								IO.Print(m_PlotTitleString, "Path1Gain: Setup: %s, AdjPortModState: %s",
										 m_PlotTitleSetupModeString, m_PlotTitleAdjacentPortModuleStateString);
						int dlogPortNum = GetChanFromPinM(SourcePorts[DLogIndex]); if (dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
								PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
								// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
								StageArray[0][m_FrequencyTestIDIndex]   			  = FrequencyDouble;  // x-axis frequency
								StageArray[dlogPortNum][m_FrequencyTestIDIndex] 	  = PrimaryReferenceSourcePathGains[SITE_1][DLogIndex]; 	   // y-axis dig power factor
						StageArray[gPlotArrayWidth - 2][m_FrequencyTestIDIndex] = Path1NominalGain - (float)ScalarSourcePath1GainTolerance;  // x-axis frequency
						StageArray[gPlotArrayWidth - 1][m_FrequencyTestIDIndex] = Path1NominalGain + (float)ScalarSourcePath1GainTolerance;  // x-axis frequency
							}
						}

						pRF32CalObj->Set(RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, SourcePorts,  FloatM1D(numPorts, m_FrequencyFloatM),  
										 RFSourceSetup,  GeneratorsUnderCal,  (RFAdjacentPortModuleS)AdjacentPortModuleState, PrimaryReferenceSourcePathGains);
				  if ((RFSetup == RF_SOURCE_CW) && (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED) && (GeneratorIndex == 1)) 
						{
							pRF32CalObj->Set(RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, SourcePorts, FloatM1D(numPorts, m_FrequencyFloatM), OutputDSAGainArray);
						}
						// Check for reset until generic datalogger or system throws an exception
				  if (tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception();

					} // end for (FrequencyIndex

			   pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of frequencies
					m_AdjacentPortModuleStateTestIDIndex = 0;

				} // end for (AdjacentPortModuleState

				m_GeneratorTestIDIndex = 0; 			 
				m_GeneratorOptionTestIDIndex = 0;   	 

			} // end for (GeneratorIndex
			RF.Terminate(SourcePorts);
		} // end for (PortFrequencyStructurelistIterator

		m_RFSetupModeTestIDIndex = 0;   		 

	} // end for (RFSetup
	// Write the plot
   if (EnableSingleStagePlot) 
	{
		PlotFileName = "Stage1Array_GenOpt" + m_GeneratorOption + "_" + PlotFileNameSuffix;
	  PlotFloatS2DArray(StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,   // plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"), 	// YLabel,
						   StringS("Tester,Time&Date"), 		// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
//		if(useDebugFreq==true)
//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
   } // end if( EnablePlot...
   SaveStartTime = TIME.GetTimer();
	pRF32CalObj->Save(); 
   SaveStopTime = TIME.GetTimer();
	m_Stage1SaveExecutionTime = SaveStopTime - SaveStartTime;
	return;
}

void RF32CalScalarSourceUsingDownConverter::Stages2Through4And6ScalarSourceCalCore(RF_CALIBRATION_STAGE Stage)
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::Stages2Through4And6ScalarSourceCalCore()" << endl;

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
   PinML msrPorts;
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
	float upperMeasuredPowerLimit;
	BoolM1D IsSysCoaxM1D;
	utl_IPinML internalDigPins;
	utl_IPinMLIter iDigPinIter;
	PinML digPins;
	BoolS IsSysCoax;
	StringS coaxS;
	int PathInt;
	IntS PathIntS;
   double *OutputDSAGainsMeasuredWithPowerSensor[4];
	FloatM1D copyOfFrequencyList;
	UnsignedS copyOfNumFreqs;
	bool lastCalibrationPassCompleted;
	UnsignedS startSlice;
	UnsignedS endSlice;
	unsigned MaxNumberOfFrequenciesPerPass;

	// START DownConvert IsDDC Stage 2,3,4,6 ************************************ DDC
	bool IsDDC = false;
   switch (Stage) 
	{
		case RF_CALIBRATION_STAGE_2:
	  IsDDC = RF32Base::DownConvertEnabled;
			MaxNumberOfFrequenciesPerPass = MaxNumberOfFrequenciesPerPassInStage2;
			break;
		case RF_CALIBRATION_STAGE_3:
	  IsDDC = RF32Base::DownConvertEnabled;
			MaxNumberOfFrequenciesPerPass = MaxNumberOfFrequenciesPerPassInStage3;
			break;
		case RF_CALIBRATION_STAGE_4:
	  IsDDC = RF32Base::DownConvertEnabled;
			MaxNumberOfFrequenciesPerPass = MaxNumberOfFrequenciesPerPassInStage4;
			break;
		case RF_CALIBRATION_STAGE_6:
	  IsDDC = RF32Base::DownConvertEnabled;
			MaxNumberOfFrequenciesPerPass = MaxNumberOfFrequenciesPerPassInStage6;
			break;
		default:
			IsDDC =  false;
			break;
	}
   if (IsDDC == true) pDatalogger->DLogTestMessage(1, "DDC");
   else pDatalogger->DLogTestMessage(1, "Non-DDC");

   if (TaskTrace) cout << "Stage = " << Stage << endl;
   if (TaskTrace) cout << "IsDDC = " << IsDDC << endl;
	// END DownConvert IsDDC Stage 2,3,4,6 ************************************ DDC

	// Start of stage-independent code
	// ToneMode and FrequencyRestriction are the outer loops. This forces 4 passes through the Ports (adding time and AutoLoadBoard wear). It is necessary due to Port List dependency;
	// The possibility of parallel cal changes with ToneMode and AutoCalLoadBoard mode (which depends upon FrequencyRestriction).
	// For 1-Tone & 2-Tone modes
	StageArray.Resize(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal, SV_CONTENT_LOSE);
	PlotGeneratorNumberStringArray.Resize(gPlotArrayWidth, "", SV_CONTENT_LOSE);
   for (RFSetupModeIndex = 0; RFSetupModeIndex <= 1; RFSetupModeIndex++) 
	{
	  if (TaskTrace) cout << "LOOP RFSetupModeIndex = " << RFSetupModeIndex << endl;

	  if (RFSetupModeIndex == 0) 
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
	  if (TaskTrace) cout << "RFSetup = " << RFSetup << endl;
	  if (TaskTrace) cout << "m_RFSetupModeTestIDIndex = " << m_RFSetupModeTestIDIndex << endl;
	  if (TaskTrace) cout << "RFSourceSetup = " << RFSourceSetup << endl;
	  if (TaskTrace) cout << "m_setupModeString = " << m_setupModeString << endl;

		// If Plotting, only run the RFSetup state that's being plotted
	  if ((EnableSingleStagePlot) &&  ((RFSetup == RF_SOURCE_2TONE) != PlotRFSetup2Tone)) {
			continue;
		}
		// Do not calibrate 2 tone mode for stages 3 or 6
	  if (((Stage == RF_CALIBRATION_STAGE_3) || (Stage == RF_CALIBRATION_STAGE_6)) && (RFSetup == RF_SOURCE_2TONE)) 
		{
			continue;
		}
		// Do not calibrate 2 tone mode if there is only one generator
	  if ((RFDIAG.GetNumGeneratorOptions() != 2) && (RFSetup == RF_SOURCE_2TONE)) {
			continue;
		}

		// For each frequency range (loop-back used below the incident coupler's min frequency)
	  for (FrequencyRestrictionIndex = RF_CAL_FREQUENCY_LESS_THAN_100MHZ; FrequencyRestrictionIndex <= RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ; FrequencyRestrictionIndex++) 
		{
		 if (TaskTrace) cout << "LOOP FrequencyRestrictionIndex = " << FrequencyRestrictionIndex << endl;

			FrequencyRestriction = (RF_CAL_FREQUENCY_RESTRICTION)FrequencyRestrictionIndex;
		 if (TaskTrace) cout << "FrequencyRestriction = " << FrequencyRestriction << endl;

			// Do not calibrate frequencies under 100 MHz for stage 6
		 if ((Stage == RF_CALIBRATION_STAGE_6) && (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ)) 
			{
				continue;
			}
			// Do not use the incident coupler for stage 3 calibrations
		 if ((Stage == RF_CALIBRATION_STAGE_3) && (FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ)) 
			{
				continue;
			}

		 if (FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
		 {
			if (Stage == RF_CALIBRATION_STAGE_6) 
				{
					m_RFMeasureMode = RF_INCIDENT;
					RFAutoCalMode = RF_AUTOCAL_POWER_SENSOR;
					AutoLoadBoardModeText = "PwrSensor";
				}
				else
				{
					m_RFMeasureMode = RF_INCIDENT;
					RFAutoCalMode = RF_AUTOCAL_50OHM;
					AutoLoadBoardModeText = "50OHM    ";
				}
			}
			else
			{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
				m_RFMeasureMode = RF_SCALAR;
				RFAutoCalMode = RF_AUTOCAL_THRU;
				RFAutoCalMode = RF_AUTOCAL_THRU_10DB;
				AutoLoadBoardModeText = "Thru10dB ";
			}
		 if (TaskTrace) cout << "m_RFMeasureMode = " << m_RFMeasureMode << endl;
		 if (TaskTrace) cout << "RFAutoCalMode = " << RFAutoCalMode << endl;
		 if (TaskTrace) cout << "AutoLoadBoardModeText = " << AutoLoadBoardModeText << endl;

			// Use Stage and Frequency Restriction to the filter the Port List
		 if (Stage == RF_CALIBRATION_STAGE_3) 
			{
				// stage 3 does all of the frequencies in one pass during FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
			if (ParallelCalScalarSource) { // Parallel cal conditional 10/24/2011
					PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFRemoveAbove6GHz);
				}
			else 
			{
					PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
				}
			}
		 else if (FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
			{
			if (ParallelCalScalarSource) 
			{ // Parallel cal conditional 10/24/2011
					PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFRemoveBelow100MHzAbove6GHz);  
				}
			else 
			{
					PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow100MHzAbove6GHz);  
				}
			}
			else
			{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
			if (ParallelCalScalarSource) 
			{
					PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFRemoveAbove100MHz);			   
				}
			else 
			{
					PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RFSetup, RFAutoCalMode, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove100MHz); 			  
				}
			}

			RFCalPortFreqList::iterator  PortFrequencyStructurelistIterator;
			// For each Port Group
			int portCounter = 0; // Use this to restrict to a subset of pins
		 for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator) {
			FloatM1D srcFreqs = (*PortFrequencyStructurelistIterator).FrequencyList;
			UnsignedS numFreqs = srcFreqs.GetSize();
			if (TaskTrace) cout << "LOOP PortList\nnumFreqs = " << numFreqs << endl;
			if (TaskTrace) cout << "srcFreqs = " << srcFreqs << endl;

			// Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
			if (UseDebugFreq) {
			   if (NumDebugFreqs < 2) {
				  NumDebugFreqs = 2;
			   }
			   (*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs);
			   for (int fIndex = 0; fIndex < NumDebugFreqs; fIndex++) {
				  (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = DebugFreq;
				  if (TaskTrace) cout << "(*PortFrequencyStructurelistIterator).FrequencyList[" << fIndex << "] = " << (*PortFrequencyStructurelistIterator).FrequencyList[fIndex] << endl;
			   }
			}
			if (TaskTrace)	cout << "(*PortFrequencyStructurelistIterator).FrequencyList = " << (*PortFrequencyStructurelistIterator).FrequencyList << endl;

			srcFreqs = (*PortFrequencyStructurelistIterator).FrequencyList;
			numFreqs = srcFreqs.GetSize();
			if (TaskTrace) cout << "numFreqs = " << numFreqs << endl;
			if (TaskTrace) cout << "srcFreqs = " << srcFreqs << endl;
/* 
				// For Debug use this to restrict to a subset of pins
				if( ++portCounter > 2 )
					continue;   		 // Use this to restrict to a subset of pins
				  if( portCounter < 2 )
					continue;   		 // Use this to restrict to a subset of pins
*/

				SourcePorts = (*PortFrequencyStructurelistIterator).Ports;
				AdjacentPorts = (*PortFrequencyStructurelistIterator).AdjacentPorts;
				PairedPorts = (*PortFrequencyStructurelistIterator).PairedPort;
				numPorts = SourcePorts.GetNumPins();
			if (TaskTrace) cout << "SourcePorts = " << SourcePorts << endl;
			if (TaskTrace) cout << "AdjacentPorts = " << AdjacentPorts << endl;
			if (TaskTrace) cout << "PairedPorts = " << PairedPorts << endl;
			if (TaskTrace) cout << "numPorts = " << numPorts << endl;

				// Reset the Sources and DSA'a to remove any artifacts from the cal of the last Port set
				RF.Initialize(RF_INITIALIZE_PARTIAL);
			if (!using_sim) TIME.Wait(3e-3);

				// Allow for selecting an individual port (skip non-selected port)
				PinM srcPort1 = SourcePorts[0];
				PinM srcPort2 = SourcePorts[0];
				IntS numsrcPorts = SourcePorts.GetNumPins();
			if (numsrcPorts > 1) srcPort2 = SourcePorts[1];
			IntS Port1Num = IntS(GetChanFromPinM(srcPort1));
			IntS Port2Num = IntS(GetChanFromPinM(srcPort2));
			bool isScaSrcCalSelectedPort = (SelectedSourcePort == IntS(GetChanFromPinM(srcPort1)) || SelectedSourcePort == IntS(GetChanFromPinM(srcPort2)));
			if (TaskTrace)	cout << "isScaSrcCalSelectedPort = " << isScaSrcCalSelectedPort << endl;
			if (SelectedSourcePort != 0  && !isScaSrcCalSelectedPort) 
				{
					cout << "Skipping Ports " << SourcePorts << endl;
					continue;
				}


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
				FloatM1D OutputDSAGainPowerSensorBasedCorrection(numPorts);
			if (FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
			{
			   msrPorts = SourcePorts;
				}
				else
				{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
			   msrPorts = PairedPorts;
				}
			if (TaskTrace) cout << "msrPorts = " << msrPorts << endl;

				// For each generator
			for (GeneratorIndex = 1; GeneratorIndex <= RFDIAG.GetNumGeneratorOptions(); ++GeneratorIndex) 
				{
					m_GeneratorOptionTestIDIndex = (unsigned int)(GeneratorIndex - 1);
			   if (TaskTrace) cout << "LOOP GeneratorIndex = " << GeneratorIndex << endl;
			   if (TaskTrace) cout << "m_GeneratorOptionTestIDIndex = " << m_GeneratorOptionTestIDIndex << endl;

					// If Plotting, only run the generator option that's being plotted
			   if ((EnableSingleStagePlot) &&  ((GeneratorIndex == ((UnsignedS)2)) != PlotGeneratorOption2)) 
					{
						continue;
					}
					// Do not calibrate generator option 2 for stages 3 or 6
			   if (((Stage == RF_CALIBRATION_STAGE_3) || (Stage == RF_CALIBRATION_STAGE_6)) && (GeneratorIndex == ((UnsignedS)2))) 
					{
						continue;
					}
					m_GeneratorOption = (RFSetup == RF_SOURCE_CW) ? GeneratorIndex : (UnsignedS)1; // Only for RF_SOURCE_CW, the generator-under-cal is selected by GeneratorOption
			   if (TaskTrace) cout << "m_GeneratorOption = " << m_GeneratorOption << endl;

					// For adjacent Ports disabled & active
			   for (AdjacentPortModuleState = RF_ADJACENT_PORT_MODULE_DISABLED; AdjacentPortModuleState <= RF_ADJACENT_PORT_MODULE_ACTIVE; AdjacentPortModuleState++) 
					{
				  if (TaskTrace) cout << "LOOP AdjacentPortModuleState = " << AdjacentPortModuleState << endl;

						// If Plotting, only run the AdjacentPortModuleState that's being plotted
				  if ((EnableSingleStagePlot) &&  ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) != PlotAdjacentPortModuleEnabled)) 
						{
					 if (TaskTrace) cout << "Skipping non-selected stage to plot." << endl;
							continue;
						}
						// Do not calibrate the RF_ADJACENT_PORT_MODULE_ACTIVE case for stages 3 and 6
				  if ((AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) && ((Stage == RF_CALIBRATION_STAGE_3) || (Stage == RF_CALIBRATION_STAGE_6))) 
						{
							continue;
						}
				  if (AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_ACTIVE) {
							SourcePlusAnyAdjacentPorts = SourcePorts + AdjacentPorts;
							m_AdjacentPortModuleStateText = "ACTIVE  ";
							m_AdjacentPortModuleStateTestIDIndex = 1;
							RFDIAG.DefineSetup("Setup", SourcePlusAnyAdjacentPorts, RFSetup, RF_GEN_SPLIT, m_GeneratorOption);
						}
						else
						{ //AdjacentPortModuleState == RF_ADJACENT_PORT_MODULE_DISABLED
							SourcePlusAnyAdjacentPorts = SourcePorts;
							m_AdjacentPortModuleStateText = "DISABLED";
							m_AdjacentPortModuleStateTestIDIndex = 0;
							RFDIAG.DefineSetup("Setup", SourcePorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);
						}
				  if (TaskTrace) cout << "SourcePlusAnyAdjacentPorts = " << SourcePlusAnyAdjacentPorts << endl;
				  if (TaskTrace) cout << "m_AdjacentPortModuleStateText = " << m_AdjacentPortModuleStateText << endl;
				  if (TaskTrace) cout << "m_AdjacentPortModuleStateTestIDIndex = " << m_AdjacentPortModuleStateTestIDIndex << endl;

				  RF.DefineSetup("Setup", msrPorts, RF_MEASURE);
				  RFDIAG.ResolveSetup("Setup");
				  if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) 
				  {
					 return;
				  }

				  RFDIAG.SetDigitizer(msrPorts, 3.5232e6, UTL_VOID, 16, 40.0e6, RF_HIGH_PRECISION, 1, 16, RF_AVERAGE_UTP, false, 1.101e6, RF_IF_FREQUENCY, 0.0, true, true, DSP_CONVERTER_AUTO);
				  TIME.Wait(AdjPortDelay);

				  m_Digitizers = RFDIAG.GetDIGPins(msrPorts);
				  if (TaskTrace) cout << "m_Digitizers = " << m_Digitizers << endl;

				  if (IsDDC) 
						{
							//START DownConvert_Connect Stage 2,3,4,6 **************************** DDC	
					 DownConvert_Connect(msrPorts);
							//END DownConvert_Connect Stage 2,3,4,6 **************************** DDC
						}

						// Connect the AutoLoadboard
				  if (FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
				  {
					 if (TaskTrace) cout << "RFDIAG.ConnectAutoCalLoadBoard( " << SourcePorts << ", " << RFAutoCalMode << ");" <<  endl;
							RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RFAutoCalMode);
						}
						else
						{ // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
					 if (TaskTrace) cout << "RFDIAG.ConnectAutoCalLoadBoard( " << SourcePorts << ", " << msrPorts << ", " << RFAutoCalMode << ");" <<  endl;
					 RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, msrPorts, RFAutoCalMode);
						}
				  TIME.Wait(ALBConnectDelay);
// Start of the code that calibrates the frequencies in multiple passes as required.
						copyOfFrequencyList = (*PortFrequencyStructurelistIterator).FrequencyList;
						copyOfNumFreqs = numFreqs;
						(*PortFrequencyStructurelistIterator).FrequencyList.Resize(0);
						lastCalibrationPassCompleted = false;
						startSlice = 0;
						int passNumber = 1;
				  while (!lastCalibrationPassCompleted) 
						{
					 if (TaskTrace) cout << "passNumber:" << passNumber++ << endl; // for diagnosis
					 if ((copyOfNumFreqs - startSlice) > MaxNumberOfFrequenciesPerPass) 
							{
								endSlice = startSlice + MaxNumberOfFrequenciesPerPass - 1;
								(*PortFrequencyStructurelistIterator).FrequencyList.Resize(MaxNumberOfFrequenciesPerPass);
							}
							else
							{
						endSlice = copyOfNumFreqs - 1;
								(*PortFrequencyStructurelistIterator).FrequencyList.Resize(copyOfNumFreqs - startSlice);
								lastCalibrationPassCompleted = true;
			
							}
							(*PortFrequencyStructurelistIterator).FrequencyList = copyOfFrequencyList.Slice(startSlice, endSlice);
							numFreqs = endSlice - startSlice + 1;
							startSlice = endSlice + 1;
// End of the code that implements calibration of frequencies in multiple passes  as required.
							// Setup Arrays for Looping
							UnsignedS rdgsPerFreq = 1;  
					 switch (Stage) 
							{
								case RF_CALIBRATION_STAGE_2:
						rdgsPerFreq = 1 + (NumberOfScalarSourceCalSecondaryRefefencePaths - 1);
						if (TaskTrace) cout << "rdgsPerFreq = 1+NumberOfScalarSourceCalSecondaryRefefencePaths = " << rdgsPerFreq << endl;
						if (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) 
									{
										m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; // Receive Path 4
									}
									else
										m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU; // Receive Path 10
									break;
								case RF_CALIBRATION_STAGE_3:
						rdgsPerFreq = HighestNonReferenceOutputDSACodeScalarSourceCal + 1;
						if (TaskTrace) cout << "rdgsPerFreq = HighestNonReferenceOutputDSACodeScalarSourceCal+1 = " << rdgsPerFreq << endl;
						if (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) 
									{
										m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; // Receive Path 4
									}
									else
										m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU; // Receive Path 10
									break;
								case RF_CALIBRATION_STAGE_4:
									rdgsPerFreq = 8; 
						if (TaskTrace) cout << "rdgsPerFreq = " << rdgsPerFreq << endl;
									m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; // Receive Path 4
									break;
								case RF_CALIBRATION_STAGE_6:
									rdgsPerFreq = 9;  // 3 incident paths x 3 discriminators per path
									m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_GAIN; // Receive Path 9
									break;
								default:
									rdgsPerFreq = 1; 
									break;
							}
					 UnsignedS numReading = numFreqs * rdgsPerFreq;
					 ArrayOfFloatM1D MeasuredOutputPowerArray(numReading);
					 ArrayOfFloatM1D MeterMeasuredPowerArray(numReading);
					 if (TaskTrace) cout << "rdgsPerFreq = " << rdgsPerFreq << endl;
					 if (TaskTrace) cout << "numReading = " << numReading << endl;
					 if (TaskTrace) cout << "MeasuredOutputPowerArray.GetSize()=" << MeasuredOutputPowerArray.GetSize() << endl;
					 if (TaskTrace) cout << "MeterMeasuredPowerArray.GetSize()=" << MeterMeasuredPowerArray.GetSize() << endl;

					 if (IsDDC) {
								//START DownConvert Setup Digitizer for frequency loop Stages 2,3,4,6 ******************************** DDC
								FloatS ifFreq = 1.101e6;  // Nominal LO Offset Frequency
								FloatS sampleFreq = 3.5232e6;
								UnsignedS numUtps = 511;
						DownConvert_SetupForLooping(m_ReceivePath, msrPorts, numFreqs, rdgsPerFreq, ifFreq, sampleFreq, numUtps, 16, false, false);
								//END DownConvert Setup Digitizer for frequency loop Stages 2,3,4,6 ******************************** DDC
							}
	
							// Measurement Frequency Loop
							int rdgIndex = 0;
							m_FirstMeasure = true;
					 for (FrequencyIndex = 0; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize(); FrequencyIndex++) 
							{
						if (TaskTrace) cout << endl << "--------------------- Stage " << Stage + 1 << " Measurement Loop - FrequencyIndex=" << FrequencyIndex << "---------------------" << endl << endl;
	
								m_FrequencyFloatM = ((*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex]);
						if (TaskTrace) cout << "\t m_FrequencyFloatM = " << m_FrequencyFloatM << endl;
	
								FrequencyDouble = m_FrequencyFloatM[SITE_1];
						m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble / 1.0e6));
						FloatS FrequencyS(FrequencyDouble);
						m_FrequencyFloatS = FrequencyS;
	
						// Stage 2-4&6 Test for Generator Max Frequency - Measuring SPR152577 
						// Stage 2-4&6 Test for Generator Max Frequency - Measuring SPR152577 
						// Skip Frequencies greater than what the ports generators can handle
						bool portsHandleFreq = PortsHandleFrequency( SourcePlusAnyAdjacentPorts, FrequencyDouble);
						if( !portsHandleFreq ) continue;

						if (PrintDevelopmentEngineeringData) {if (m_FrequencyFloatS.GetDataConfig() == SV_SCALAR_S) cout << "\t Scalar" << endl;
						   else cout << "\t NOT a Scalar" << endl;}

						if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);

						// Start of stage-specific code
						switch (Stage) 
								{
									case RF_CALIBRATION_STAGE_2: // Measure the relative gain of the secondary reference paths (4, 11 and 12) with respect to the primary reference path (1)
										{    
							  if (TaskTrace) cout << "\t RF_CALIBRATION_STAGE_2 " << endl;
	
											// Calculate parameters
							  if (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) 
											{
											   m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
												m_AutoLoadBoardOrCouplerGain = -10.0;  // RF_AUTOCAL_THRU_10DB
												m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_2);
											}
											else
											{
												m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
												m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_2);
											}
											m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
											m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
											m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
											m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
	
							  if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;

							  FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePlusAnyAdjacentPorts, m_GeneratorLevel);
							  FloatM1D genFreqM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), m_FrequencyFloatM);
							  FloatM1D offLevelM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), -119.0);
							  if (RFSetup == RF_SOURCE_CW) 
							  { // Cal the generator selected by GeneratorOption
								 RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, genLevelM1D, genFreqM1D);
								 //											ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
								 GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
							  } 
							  else if (GeneratorIndex == 1) 
							  { // Cal the generator that produces RF_TONE_1
								 RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, genLevelM1D, genFreqM1D, offLevelM1D, genFreqM1D);
								 //											ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
								 GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
								 GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
							  } 
							  else 
							  { // Cal the generator that produces RF_TONE_2
								 RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, RF_SRC_PATH_1, offLevelM1D, genFreqM1D, genLevelM1D, genFreqM1D);
								 //											ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
								 GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
								 GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
							  }
							  if (TaskTrace) cout << "\t GeneratorsUnderCal = " << GeneratorsUnderCal << endl;
							  if (TaskTrace) cout << "\t GeneratorsConnectedButOff = " << GeneratorsConnectedButOff << endl;

							  if (RFDumpTrace) 
							  {
								 for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
							  }
							  if (IsDDC) 
											{
												//START DownConverter Trigger Stage 2 *************************** DDC
												FloatS Stage2SrcLevelSettlingTime =  SourceDelay; // 0.0020;
								 if (FrequencyIndex == 0) Stage2SrcLevelSettlingTime *= 10.0;
												FloatS Stage2SrcLevel = m_RefSrcPathNominalOutputPower;
	
	
	
												DownConvert_ScalarTrigger(Stage2SrcLevel, Stage2SrcLevelSettlingTime, m_FrequencyFloatS);
								 if (TaskTrace) cout << "\t rdgIndex=" << rdgIndex << endl;
												rdgIndex++;
												//END DownConverter Trigger Stage 2 *************************** DDC
											}
							  else 
							  { // Not DDC
												// Measure the "reference" power through PATH_1
								 if (TaskTrace) cout << "\t RFDIAG.SetMeasureUser( " << msrPorts << ", " << m_ReceivePath << ", " << m_RFMeasureMode << ", " << m_RefSrcPathNominalOutputPower << ", " << m_FrequencyFloatS << ", 1.101e6, RF_FILTER_BAND_PASS, 1.0e6,	1.0e6);	"	<<	endl;
								 RFDIAG.SetMeasureUser(msrPorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
								 if (TaskTrace) cout << "\t RF.SetDigitizer( " << msrPorts << ",4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false); " << endl;
								 RF.SetDigitizer(msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
								 RF.Prepare();

								 if (RFDumpTrace) 
								 {
									for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
								 }



								 if (FirstMeasure) 
								 {
									TIME.Wait(10.0 * SourceDelay);
									FirstMeasure = false;
								 }
								 TIME.Wait(SourceDelay);
								 RFDIAG.StartMeasure(msrPorts);
								 RFDIAG.ReadPower(msrPorts, MeasuredPath1Power, FloatM1D(numPorts, m_RefPathNominalMeasuredPower));
												MeasuredOutputPowerArray[rdgIndex] = MeasuredPath1Power;
								 if (TaskTrace) cout << "\t MeasuredPath1Power = " << MeasuredPath1Power << endl;
								 if (TaskTrace) cout << "\t rdgIndex = " << rdgIndex << endl;
								 if (TaskTrace) cout << "\t MeasuredOutputPowerArray[rdgIndex] = " << MeasuredOutputPowerArray[rdgIndex] << endl;
												rdgIndex++;
											}
	
											// DLog Removed
	
											// Characterize each secondary reference path
							  for (int PathIndex = 0; PathIndex < NumberOfScalarSourceCalSecondaryRefefencePaths; PathIndex++) 
											{
								 if (TaskTrace) cout << "\t --------LOOP PathIndex = " << PathIndex << " ---------" << endl;
	
												// If Plotting, only run the Path that's being plotted
								 if ((!IsDDC) && (EnableSingleStagePlot) &&  (
																							((PlotPath == 4) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_4))   ||  
																							((PlotPath == 11) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_11))  ||  
																							((PlotPath == 12) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_12))  
																							) 
												  )
												{
													continue;
												}
												SecondaryReferenceSourcePathString = RFSrcPathS(SecondaryReferencePathsScalarSourceCal[PathIndex]).GetText();
												m_ChildPathTestIDIndex = GetPathTestIDIndex(SecondaryReferencePathsScalarSourceCal[PathIndex]);
								 FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePlusAnyAdjacentPorts, m_GeneratorLevel);
								 FloatM1D genFreqM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), m_FrequencyFloatM);
								 FloatM1D offLevelM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), -119.0);
								 if (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_1) 
												{
									if (RFSetup == RF_SOURCE_CW) { // Cal the generator selected by GeneratorOption
									   RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], genLevelM1D, genFreqM1D);
									   //													ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
									   GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
									} 
									else if (GeneratorIndex == 1) 
													{ // Cal the generator that produces RF_TONE_1
														RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], genLevelM1D, genFreqM1D, offLevelM1D, genFreqM1D);
	//													ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
														GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
														GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
													}
													else
													{ // Cal the generator that produces RF_TONE_2
														RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], offLevelM1D, genFreqM1D, genLevelM1D, genFreqM1D);
	//													ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
														GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
														GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
													}
													m_SecondarySrcPathNominalGain = GetSourcePathNominalGain(SecondaryReferencePathsScalarSourceCal[PathIndex], RFSetup);
													m_SecondarySrcPathNominalOutputPower = m_SecondarySrcPathNominalGain + m_GeneratorLevel;
													m_SecondaryPathNominalMeasuredPower = m_SecondarySrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
	
									if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_SecondarySrcPathNominalGain:" << m_SecondarySrcPathNominalGain << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_SecondarySrcPathNominalOutputPower:" << m_SecondarySrcPathNominalOutputPower << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_SecondaryPathNominalMeasuredPower:" << m_SecondaryPathNominalMeasuredPower << endl;

									if (RFDumpTrace) 
									{
									   for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
									}

									if (IsDDC) 
													{
														//START DownConverter Trigger Stage 2 *************************** DDC
														FloatS Stage2SecRefPathSettlingTime = SourceDelay; // 0.0020; 
									   if (PathIndex == 0) Stage2SecRefPathSettlingTime *= 10.0;
														DownConvert_ScalarTrigger(Stage2SecRefPathSettlingTime);
									   if (TaskTrace) cout << "\t rdgIndex=" << rdgIndex << endl;
														rdgIndex++;
														//END DownConverter Trigger Stage 2 *************************** DDC
													}
									else 
									{ // Not DDC
														// Measure the power through the secondary reference source path
									   if (TaskTrace) cout << "\t RFDIAG.SetMeasureUser( " << msrPorts << ", " << m_ReceivePath << ", " << m_RFMeasureMode << ", " << m_RefSrcPathNominalOutputPower << ", " << m_FrequencyFloatS << ", 1.101e6, RF_FILTER_BAND_PASS,	1.101e6,	1.101e6);	"	<<	endl;
									   RFDIAG.SetMeasureUser(msrPorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.101e6, 1.101e6);
									   if (TaskTrace) cout << "\t RF.SetDigitizer( " << msrPorts << ",4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false); " << endl;
									   RF.SetDigitizer(msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
									   RF.Prepare();
									   TIME.Wait(SourceDelay);
									   RFDIAG.StartMeasure(msrPorts);

									   RFDIAG.ReadPower(msrPorts, MeasuredPathPower, FloatM1D(numPorts, m_SecondaryPathNominalMeasuredPower));
														MeasuredOutputPowerArray[rdgIndex] = MeasuredPathPower;
									   if (TaskTrace) cout << "\t MeasuredPathPower = " << MeasuredPathPower << endl;
									   if (TaskTrace) cout << "\t rdgIndex = " << rdgIndex << endl;
									   if (TaskTrace) cout << "\t MeasuredOutputPowerArray[rdgIndex] = " << MeasuredOutputPowerArray[rdgIndex] << endl;
														rdgIndex++;
													}
												} // if( SecondaryReferencePathsScalarSourceCal
												// DLog Removed
												// Calculate Removed
											} // for( int PathIndex
											break;
										} // case RF_CALIBRATION_STAGE_2						   
									case RF_CALIBRATION_STAGE_3: // Measure the relative gain of the non-reference settings of the output DSA with respect to the reference DSA setting (0 dB)
										{ 
							  if (TaskTrace) cout << "\t RF_CALIBRATION_STAGE_3 " << endl;
	
							  // Calculate parameters
							  if (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) 
							  {
									m_AutoLoadBoardOrCouplerGain = -10.0;  // RF_AUTOCAL_THRU_10DB
									m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; //RF_RCV_PATH_4
							  }
							  else 
							  { //This is unused as of 20120413.  Stage 3 cannot use the incident coupler due to interaction with the changing impedance of the Output DSA
												m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
												// m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU;
											}
											m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_3);
											m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
											m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
											m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
											m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
											GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
	
							  if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;
	
											// Measure and log the Output DSA reference code power
							  if (TaskTrace) cout << "\t RFDIAG.SetSource(" << SourcePorts << ",  RF_SRC_PATH_1, " << m_GeneratorLevel << ", " << m_FrequencyFloatM << ");" << endl;
											FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePlusAnyAdjacentPorts, m_GeneratorLevel);
											FloatM1D genFreqM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), m_FrequencyFloatM);
											RFDIAG.SetSource(SourcePorts, RF_SRC_PATH_1, genLevelM1D, genFreqM1D);
	//										ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
	
							  if (IsDDC) 
											{
												//START DownConvert_ScalarLevelFreq Stage 3 *************************** DDC
												FloatS Stage3SrcLevel = m_RefSrcPathNominalOutputPower;
												FloatS Stage3SrcLevelSettlingTime = SourceDelay;
								 if (FirstMeasure) 
								 {
									 Stage3SrcLevelSettlingTime *= 10.0; FirstMeasure = false; 
								 }
								 DownConvert_ScalarLevelFreq(Stage3SrcLevel, FrequencyS);
												//END DownConvert_ScalarLevelFreq Stage 3 *************************** DDC
											}
							  else 
							  { // Not DDC
								 if (TaskTrace) cout << "\t RFDIAG.SetMeasureUser(msrPorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);" << endl;
								 RFDIAG.SetMeasureUser(msrPorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
								 //RF.SetDigitizer(msrPorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP);
								 if (TaskTrace) cout << "\t RF.SetDigitizer(msrPorts,4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;
								 RF.SetDigitizer(msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
								 RF.Prepare();
								 if (FirstMeasure) 
								 {
									TIME.Wait(10.0 * SourceDelay);
													FirstMeasure = false;
												}
											}
											// Characterize the reletive gain change for each non-reference Output DSA code
							  for (OutputDSACode = LowestNonReferenceOutputDSACodeScalarSourceCal; OutputDSACode <= HighestNonReferenceOutputDSACodeScalarSourceCal; OutputDSACode++) 
											{
								 if (TaskTrace) cout << "\t OutputDSACode = " << OutputDSACode << endl;
	
												// If Plotting, only run OutputDSACode 0 and the OutputDSACode that's being plotted
								 if ((!IsDDC) && (EnableSingleStagePlot) &&  (OutputDSACode != PlotOutputDSACode) && (OutputDSACode != 0x0)) 
												{
													continue;
												}
												OutputDSANominalGain = -((float)OutputDSACode) / 4.0;
												OutputDSANonReferenceCodeNominalOutputPower = m_RefPathNominalMeasuredPower + OutputDSANominalGain;
								 if (TaskTrace) cout << "\t OutputDSANominalGain = " << OutputDSANominalGain << endl;
								 if (TaskTrace) cout << "\t OutputDSANonReferenceCodeNominalOutputPower = " << OutputDSANonReferenceCodeNominalOutputPower << endl;
	
								 if (TaskTrace) cout << "\t RFDIAG.SetPortOutputDSA(SourcePorts, UnsignedM1D(numPorts, OutputDSACode)); " << endl;
												RFDIAG.SetPortOutputDSA(SourcePorts, UnsignedM1D(numPorts, OutputDSACode));

												if (RFDumpTrace)
												{
									for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
												}
	

	
								 if (IsDDC) 
												{
													//START DownConverter Trigger Stage 3 *************************** DDC
													FloatS Stage3DSASettlingTime = DSADelay; //0.00020; 
									if (OutputDSACode == LowestNonReferenceOutputDSACodeScalarSourceCal) Stage3DSASettlingTime *= 10.0;
													DownConvert_ScalarTrigger(Stage3DSASettlingTime);
									if (TaskTrace) cout << "\t rdgIndex=" << rdgIndex << endl;
													rdgIndex++;
													//END DownConverter Trigger Stage 3 *************************** DDC
												}
								 else 
								 { // Not DDC
									TIME.Wait(SourceDelay);
									RFDIAG.StartMeasure(msrPorts);
									if (TaskTrace) cout << "\tRFDIAG.ReadPower(msrPorts, MeasuredPower, FloatM1D(numPorts, OutputDSANonReferenceCodeNominalOutputPower));" << endl;
									RFDIAG.ReadPower(msrPorts, MeasuredPower, FloatM1D(numPorts, OutputDSANonReferenceCodeNominalOutputPower));
													MeasuredOutputPowerArray[rdgIndex] = MeasuredPower;
									if (TaskTrace)  cout << "\t MeasuredPower = " << MeasuredPower << endl;
									if (TaskTrace) cout << "\t rdgIndex = " << rdgIndex << endl;
									if (TaskTrace) cout << "\t MeasuredOutputPowerArray[rdgIndex] = " << MeasuredOutputPowerArray[rdgIndex] << endl;
													rdgIndex++;
												}
											} // end for(OutputDSACode
											break;
										} // case RF_CALIBRATION_STAGE_3
									case RF_CALIBRATION_STAGE_4: // Measure the relative gains of the child paths with respect to their parent paths (their secondary reference paths)
										{
							  if (TaskTrace) cout << "\t RF_CALIBRATION_STAGE_4 " << endl;
	
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 2) || (PlotPath == 3)) 
											{
												// Measure the "reference" power through RF_SRC_PATH_1
								 MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_1,
																														 GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction, IsDDC, rdgIndex, DDC_MEAS_LOOP_MODE, MeasuredOutputPowerArray);
	
												// Characterize RF_SRC_PATH_1
												// This always produces a value of 0.0 dB.  It is used to simplify the driver algorithm.  It represents the gain of each secondary reference path with respect to itself.
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_1, RF_SRC_PATH_1,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_LOOP_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 2)) 
											{
												// Characterize RF_SRC_PATH_2
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_2, RF_SRC_PATH_1,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_LOOP_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 3)) 
											{
												// Characterize RF_SRC_PATH_3
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_3, RF_SRC_PATH_1,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_LOOP_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 6) || (PlotPath == 8)) 
											{
												// Measure the "reference" power through RF_SRC_PATH_4
								 MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_4,
																														 GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction, IsDDC, rdgIndex, 0, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 6)) 
											{
												// Characterize RF_SRC_ATH_6
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_6, RF_SRC_PATH_4,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_LOOP_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 8)) 
											{
												// Characterize RF_SRC_PATH_8
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_8, RF_SRC_PATH_4,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_LOOP_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 18)) 
											{
												// Measure the "reference" power through RF_SRC_PATH_12
								 MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_12,
																														 GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction, IsDDC, rdgIndex, 0, MeasuredOutputPowerArray);
												// Characterize RF_SRC_PATH_18
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_18, RF_SRC_PATH_12,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_LOOP_MODE, MeasuredOutputPowerArray);
											}
											break;
										} // case RF_CALIBRATION_STAGE_4
						case RF_CALIBRATION_STAGE_6: // Measure the gain of the incident receive paths
							{
								if( TaskTrace ) cout << "\t RF_CALIBRATION_STAGE_6 Measure" << endl;

								for( IncidentReceivePathIndex = 8; IncidentReceivePathIndex <= 10; IncidentReceivePathIndex++ )
								{
									// If Plotting, only run the receive path that's being plotted
									if( (EnableSingleStagePlot) &&  (PlotPath != IncidentReceivePathIndex) )
									{
										continue;
									}
									if( TaskTrace ) cout << "\t---------------------------IncidentReceivePathIndex" << IncidentReceivePathIndex << "----------------------- " << endl;

									switch( IncidentReceivePathIndex )
									{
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

									// loop through discriminators
									for( RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;   discriminator >= RF_PORT_DISCRIMINATOR_3_2GHZ;    discriminator = RF_PORT_DISCRIMINATOR(discriminator - 1) )
									{
										if( TaskTrace ) cout << "\t---------------------------discriminator" << discriminator << "----------------------- " << endl;
										RFDIAG.SetPortRcvRFDiscriminator(msrPorts, discriminator);

										// Calculate parameters
										m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
										m_GeneratorLevel = GetGenLevelForDigitizer(m_SourcePath, RF_CALIBRATION_STAGE_6);
										m_RefSrcPathNominalGain = GetSourcePathNominalGain(m_SourcePath, RFSetup);
										m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
										m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
										m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
										GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);

										FloatM1D RefSrcPathNominalOutputPowerM1D = GetGenLevelByPortModType( SourcePorts, m_RefSrcPathNominalOutputPower);

										if( PrintDevelopmentEngineeringData ) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
										if( PrintDevelopmentEngineeringData ) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
										if( PrintDevelopmentEngineeringData ) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
										if( PrintDevelopmentEngineeringData ) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
										if( PrintDevelopmentEngineeringData ) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
										if( PrintDevelopmentEngineeringData ) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
										if( PrintDevelopmentEngineeringData ) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;

										FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePorts, m_GeneratorLevel);
										FloatM1D genFreqM1D( SourcePorts.GetNumPins(), m_FrequencyFloatM);
										RFDIAG.SetSource(SourcePorts, m_SourcePath, genLevelM1D, genFreqM1D);
										// ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only

										if( RFDumpTrace )
										{
											for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum ) RFDIAG.Dump(brickNum);
										}

										TIME.Wait(ExtMeterDelay);
										RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts, FloatM1D(numPorts, m_RefSrcPathNominalOutputPower), FloatM1D(numPorts, m_FrequencyFloatM),
																			MeterMeasuredPowers, FloatM1D(numPorts, m_RefSrcPathNominalOutputPower));
										if( using_sim )
										{
											MeterMeasuredPowers = FloatM1D(numPorts, m_RefSrcPathNominalOutputPower);
										}
										MeterMeasuredPowerArray[rdgIndex] = MeterMeasuredPowers;
										if( TaskTrace )  cout << "\t MeterMeasuredPowers = " << MeterMeasuredPowers << endl;
										if( TaskTrace ) cout << "\t MeterMeasuredPowerArray[ " << rdgIndex << "] = " << MeterMeasuredPowerArray[rdgIndex] << endl;

										if( RFDumpTrace )
										{
											for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum ) RFDIAG.Dump(brickNum);
										}
										if( IsDDC )
										{
											//START DownConverter Trigger Stage 6 *************************** DDC
											FloatS Stage6DigPotSrcLevelSettlingTime = DigiPotDelay; //0.00020;
											if( IncidentReceivePathIndex == 8 ) Stage6DigPotSrcLevelSettlingTime *= 10.0;
											FloatS stage6SrcLevel = m_RefSrcPathNominalOutputPower;
											DownConvert_ScalarTrigger(stage6SrcLevel, Stage6DigPotSrcLevelSettlingTime, m_FrequencyFloatS, m_ReceivePath);
											//END DownConverter Trigger Stage 6 *************************** DDC
										}
										else
										{ // Not DDC
											RFDIAG.SetMeasureUser(msrPorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
											RF.SetDigitizer(msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
											RF.Prepare();
											RFDIAG.StartMeasure(msrPorts);
											RFDIAG.ReadPower(msrPorts, DigitizerMeasuredPowers, FloatM1D(numPorts, m_RefPathNominalMeasuredPower));
											MeasuredOutputPowerArray[rdgIndex] = DigitizerMeasuredPowers;
											if( TaskTrace )  cout << "\t DigitizerMeasuredPowers = " << DigitizerMeasuredPowers << endl;
											if( TaskTrace ) cout << "\t MeasuredOutputPowerArray[" << rdgIndex << "] = " << MeasuredOutputPowerArray[rdgIndex] << endl;
										}
										if( TaskTrace ) cout << "\t rdgIndex = " << rdgIndex << endl;
										rdgIndex++;

									} // for( discriminator

								} // end for (IncidentReceivePathIndex
								break;
							} // case RF_CALIBRATION_STAGE_6
									default:
										{
											break;
										}
								} // End of switch (Stage)
	
						if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
	
								// Check for reset until generic datalogger or system throws an exception
						if (tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception();
							} // End for (FrequencyIndex
	
					 if (IsDDC) {
						if (TaskTrace) cout << " rdgIndex = " << rdgIndex << endl;
								//START Get Digitizer frequency loop readings Stage 2,3,4,6 ****************************************** DDC
								// Get the Array of readings:  MeasuredOutputPowerArray[rdgIndex]
						if (TaskTrace) cout << endl << "--------------------- Stage " << Stage + 1 << " Getting MeasuredOutputPowerArray[" << numReading << "] Last rdgIndex = " << rdgIndex << "---------------------" << endl << endl;
						DownConvert_ScalarGetReadingsArray(MeasuredOutputPowerArray);
								//END Get Digitizer frequency loop readings Stage 2,3,4,6 ****************************************** DDC
							}
	
							// Processing Frequency Loop
							rdgIndex = 0;
							m_FirstMeasure = true;
					 for (FrequencyIndex = 0; FrequencyIndex < (*PortFrequencyStructurelistIterator).FrequencyList.GetSize(); FrequencyIndex++) 
							{
						if (TaskTrace) cout << endl << "--------------------- Stage " << Stage + 1 << " Process Loop - FrequencyIndex=" << FrequencyIndex << "---------------------" << endl << endl;
	
								m_FrequencyFloatM = ((*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex]);
	
								FrequencyDouble = m_FrequencyFloatM[SITE_1];
						m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble / 1.0e6));
						FloatS FrequencyS(FrequencyDouble);
						m_FrequencyFloatS = FrequencyS;
	
						// Stage 2-4&6 Test for Generator Max Frequency - Processing SPR152577
						// Skip Frequencies greater than what the ports generators can handle
						bool portsHandleFreq = PortsHandleFrequency( SourcePlusAnyAdjacentPorts, FrequencyDouble);
						if( !portsHandleFreq ) continue;

						if (PrintDevelopmentEngineeringData) 
						{
							if (m_FrequencyFloatS.GetDataConfig() == SV_SCALAR_S) 
								cout << "\t Scalar" << endl;
							else 
								cout << "\t NOT a Scalar" << endl; 
						}

						// Start of stage-specific code
						switch (Stage) {
									case RF_CALIBRATION_STAGE_2: // Process the relative gain of the secondary reference paths (4, 11 and 12) with respect to the primary reference path (1)
										{
							  if (TaskTrace) cout << "\t RF_CALIBRATION_STAGE_2 " << endl;
	
											// Calculate parameters
							  if (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) 
											{
												m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; // Receive Path 4
												m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
												m_AutoLoadBoardOrCouplerGain = -10.0;  // RF_AUTOCAL_THRU_10DB
												m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_2);
											}
											else
											{
												m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU; // Receive Path 10
												m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
												m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_2);
											}
											m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup);
											m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
											m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
											m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
	
							  if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;

							  //START Use DDC readings Stage 2 ****************************************** DDC
							  MeasuredPath1Power = MeasuredOutputPowerArray[rdgIndex];
											rdgIndex++;
											//END Use DDC readings Stage 2 ****************************************** DDC
	
											// DLog MeasuredPath1Power
											m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
											m_ReferencePathTestIDIndex = GetPathTestIDIndex(RF_SRC_PATH_1);
											m_ChildPathTestIDIndex = 0;
										   // **************************************************** start 4/22/11 debug mods
											Bricks.Resize(numPorts);
											Modules.Resize(numPorts);
							  for (PortIndex = 0, iPortsIterator = iPorts.Begin(); PortIndex < numPorts; PortIndex++, iPortsIterator++) 
											{
												Bricks[PortIndex] = (UnsignedS)RF32_BRICK_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
												Modules[PortIndex] = (UnsignedS)RF32_PORT_MOD_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
											}
											// **************************************************** end 4/22/11 debug mods
							  digPins = RFDIAG.GetDIGPins(msrPorts);
							  IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPorts);
											internalDigPins = UTL_GetInternalPinML(digPins);
							  for (DLogIndex = 0, iDigPinIter = internalDigPins.Begin(); DLogIndex < numPorts; DLogIndex++, iDigPinIter++) 
											{
												UnsignedS slot = (*iDigPinIter).GetBoardSlot();
												UnsignedS channel = (*iDigPinIter).GetBoardChannel();
												IsSysCoax = IsSysCoaxM1D[SITE_1][DLogIndex];
												coaxS = IsSysCoax ? "SysCoax" : "UsrCoax";
								 IO.Print(digitizerString, "Slot%iCh%i%s", slot, channel, coaxS);
	 
												m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
												m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
								 if (RFSetup == RF_SOURCE_CW) 
												{
													IO.Print(commentString, "CalStg2 Path1Pwr     %4.0fMHz G%i ALB%s %s AdjPortMod%s Dig%s", 
															 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString);
												}
												else
												{
													m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
													IO.Print(commentString, "CalStg2 Path1Pwr     %4.0fMHz G%i ALB%s %s AdjPortMod%s Dig%s OffG%i", 
															 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString, m_GeneratorConnectedButOffNumbers);
												}
												// Determine upper limit
								 if ((m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance) > ScalarSourceMaximumDigitizerMeasuredPower) {
									upperMeasuredPowerLimit = ScalarSourceMaximumDigitizerMeasuredPower;
								 } 
								 else 
								 {
									upperMeasuredPowerLimit = (m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance);
								 }
								 m_BrickTestIDIndex = (IntS(GetChanFromPinM(SourcePorts[DLogIndex])) % 2);
								 testID = GetStage2TestID();
								 DcvDlogControl::SetStdfEnable(StdfEnableRefMeas);
								 DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeasuredPath1Power[SITE_1][DLogIndex], 
																  m_RefPathNominalMeasuredPower,
																  m_RefPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
																  upperMeasuredPowerLimit, 
																				  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
												DcvDlogControl::SetStdfEnable(true);
											}
											// Characterize each secondary reference path
											for( int PathIndex = 0 ; PathIndex < NumberOfScalarSourceCalSecondaryRefefencePaths; PathIndex++ )
											{
												// If Plotting, only run the Path that's being plotted
												if( (!IsDDC) && (EnableSingleStagePlot) &&  (
																							((PlotPath == 4) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_4))   ||  
																							((PlotPath == 11) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_11))  ||  
																							((PlotPath == 12) && (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_12))  
																							) 
												  )
												{
													continue;
												}
												// SecondaryReferenceSourcePathString = RFSrcPathS(SecondaryReferencePathsScalarSourceCal[PathIndex]).GetText();
												PathInt = (int)(SecondaryReferencePathsScalarSourceCal[PathIndex]);
												PathIntS = PathInt; 
												m_ChildPathTestIDIndex = GetPathTestIDIndex(SecondaryReferencePathsScalarSourceCal[PathIndex]);
								 if (SecondaryReferencePathsScalarSourceCal[PathIndex] != RF_SRC_PATH_1) 
												{
									FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePlusAnyAdjacentPorts, m_GeneratorLevel);
									FloatM1D genFreqM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), m_FrequencyFloatM);
									FloatM1D offLevelM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), -119.0);
									if (RFSetup == RF_SOURCE_CW) { // Cal the generator selected by GeneratorOption
									   RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], genLevelM1D, genFreqM1D);
									   //													ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
									   GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
									} 
									else if (GeneratorIndex == 1) 
													{ // Cal the generator that produces RF_TONE_1
														RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], genLevelM1D, genFreqM1D, offLevelM1D, genFreqM1D);
	//													ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
														GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
														GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
													}
													else
													{ // Cal the generator that produces RF_TONE_2
														RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, SecondaryReferencePathsScalarSourceCal[PathIndex], offLevelM1D, genFreqM1D, genLevelM1D, genFreqM1D);
	//													ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
														GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_2);
														GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(SourcePorts, RF_TONE_1);
													}
													m_SecondarySrcPathNominalGain = GetSourcePathNominalGain(SecondaryReferencePathsScalarSourceCal[PathIndex], RFSetup);
													m_SecondarySrcPathNominalOutputPower = m_SecondarySrcPathNominalGain + m_GeneratorLevel;
													m_SecondaryPathNominalMeasuredPower = m_SecondarySrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
	
									if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_SecondarySrcPathNominalGain:" << m_SecondarySrcPathNominalGain << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_SecondarySrcPathNominalOutputPower:" << m_SecondarySrcPathNominalOutputPower << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
									if (PrintDevelopmentEngineeringData) cout << "\t m_SecondaryPathNominalMeasuredPower:" << m_SecondaryPathNominalMeasuredPower << endl;

									//START Use DDC readings Stage 2 ****************************************** DDC
									MeasuredPathPower = MeasuredOutputPowerArray[rdgIndex];
													rdgIndex++;
													//END Use DDC readings Stage 2 ****************************************** DDC
	
													// DLog SecondaryReferenceSourcePathPower
													m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
													testID = GetStage2TestID();
									digPins = RFDIAG.GetDIGPins(msrPorts);
									IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPorts);
													internalDigPins = UTL_GetInternalPinML(digPins);
									for (DLogIndex = 0, iDigPinIter = internalDigPins.Begin(); DLogIndex < numPorts; DLogIndex++, iDigPinIter++) 
													{
														UnsignedS slot = (*iDigPinIter).GetBoardSlot();
														UnsignedS channel = (*iDigPinIter).GetBoardChannel();
														IsSysCoax = IsSysCoaxM1D[SITE_1][DLogIndex];
														coaxS = IsSysCoax ? "SysCoax" : "UsrCoax";
									   IO.Print(digitizerString, "Slot%iCh%i%s", slot, channel, coaxS);
	
														m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
														m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
									   if (RFSetup == RF_SOURCE_CW) 
														{
															IO.Print(commentString, "CalStg2 Path%dPwr     %4.0fMHz G%i ALB%s %s AdjPrtMod%s Dig%s", 
																	 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, 
																	 m_setupModeString, m_AdjacentPortModuleStateText, digitizerString);
														}
														else
														{
															m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
															IO.Print(commentString, "CalStg2 Path%dPwr     %4.0fMHz G%i ALB%s %s, AdjPortMod%s Dig%s OffG%i", 
																	 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, 
																	 m_setupModeString, m_AdjacentPortModuleStateText, digitizerString, m_GeneratorConnectedButOffNumbers);
														}
														// Determine upper limit
														if ((m_SecondaryPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance) > ScalarSourceMaximumDigitizerMeasuredPower)
														{
															upperMeasuredPowerLimit = ScalarSourceMaximumDigitizerMeasuredPower;
														}
														else
														{
															upperMeasuredPowerLimit = (m_SecondaryPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance);
														}
														m_BrickTestIDIndex = (IntS(GetChanFromPinM(SourcePorts[DLogIndex])) % 2);
														testID = GetStage2TestID();
														DcvDlogControl::SetStdfEnable(StdfEnableRefMeas);
									   DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeasuredPathPower[SITE_1][DLogIndex], 
																		m_SecondaryPathNominalMeasuredPower,
																		m_SecondaryPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance,
																		upperMeasuredPowerLimit, 
																						  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
														DcvDlogControl::SetStdfEnable(true);
													}
													// Calculate SecondaryReferenceSourcePathRelativeGains
													SecondaryReferenceSourcePathRelativeGains = MeasuredPathPower - MeasuredPath1Power;
													// DLog SecondaryReferenceSourcePathRelativeGains
													m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
									for (DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) 
													{
														m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
														m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
									   if (RFSetup == RF_SOURCE_CW) 
														{
															IO.Print(commentString, "CalStg2 Path%dRelGain %4.0fMHz G%i ALB%s %s AdjPrtMod%s", 
																	 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText);
														}
														else
														{
															m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
															IO.Print(commentString, "CalStg2 Path%dRelGain %4.0fMHz G%i ALB%s %s AdjPrtMod%s OffG%i", 
																	 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
														}
														m_SecondaryPowerNominalRelativeToRefPower = m_SecondaryPathNominalMeasuredPower - m_RefPathNominalMeasuredPower;
														m_BrickTestIDIndex = (IntS(GetChanFromPinM(SourcePorts[DLogIndex])) % 2);
														testID = GetStage2TestID();
									   DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], SecondaryReferenceSourcePathRelativeGains[SITE_1][DLogIndex], 
																		m_SecondaryPowerNominalRelativeToRefPower,
																						  m_SecondaryPowerNominalRelativeToRefPower - (float)ScalarSourcePathPowerRelativeToPath1Tolerance, 
																		m_SecondaryPowerNominalRelativeToRefPower + (float)ScalarSourcePathPowerRelativeToPath1Tolerance,
																		DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
														// collect the plot data
									   if (
														  (EnableSingleStagePlot) &&
										   (((PlotPath == 4) && (SecondaryReferencePathsScalarSourceCal[PathIndex] == RF_SRC_PATH_4)) ||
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
										  int dlogPortNum = GetChanFromPinM(SourcePorts[DLogIndex]); if (dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
															PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
															// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
															StageArray[0][m_FrequencyTestIDIndex]   			  = FrequencyDouble;  // x-axis frequency
															StageArray[dlogPortNum][m_FrequencyTestIDIndex] 	  = SecondaryReferenceSourcePathRelativeGains[SITE_1][DLogIndex];   	   // y-axis dig power factor
										  StageArray[gPlotArrayWidth - 2][m_FrequencyTestIDIndex] = m_SecondaryPowerNominalRelativeToRefPower - (float)ScalarSourcePathPowerRelativeToPath1Tolerance;  // x-axis frequency
										  StageArray[gPlotArrayWidth - 1][m_FrequencyTestIDIndex] = m_SecondaryPowerNominalRelativeToRefPower + (float)ScalarSourcePathPowerRelativeToPath1Tolerance;  // x-axis frequency
														}
													}
												}
												else
												{
													// If the Source Path is RF_SRC_PATH_1, set the cal factor to 0.0 dB.  Having a cal factor for the gain of path 1 relative to the gain of path 1 supports a simpler driver algorithm.
													SecondaryReferenceSourcePathRelativeGains = FloatM1D(numPorts, 0.0);
												}
												pRF32CalObj->Set(RF32_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN, SourcePorts,  SecondaryReferencePathsScalarSourceCal[PathIndex], 
																 FloatM1D(numPorts, m_FrequencyFloatM), RFSourceSetup, GeneratorsUnderCal, (RFAdjacentPortModuleS)AdjacentPortModuleState, 
																 SecondaryReferenceSourcePathRelativeGains);
											} // for PathIndex
											break;
										} // case RF_CALIBRATION_STAGE_2
									case RF_CALIBRATION_STAGE_3: // Process the relative gain of the non-reference settings of the output DSA with respect to the reference DSA setting (0 dB)
										{
							  if (TaskTrace) cout << "\t RF_CALIBRATION_STAGE_3 " << endl;
	
											// Calculate parameters
							  if (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) 
											{
												m_AutoLoadBoardOrCouplerGain = -10.0;  // RF_AUTOCAL_THRU_10DB
												m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; //RF_RCV_PATH_4
											}
							  else 
							  { //This is unused as of 20120413.  Stage 3 cannot use the incident coupler due to interaction with the changing impedance of the Output DSA
												m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
												m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU; //RF_RCV_PATH_10
											}
											m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_3);
											m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RFSetup); 
											m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
											m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
											m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
											GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
	
							  if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
							  if (PrintDevelopmentEngineeringData) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;

							  if (FirstMeasure) 
											{
												FirstMeasure = false;
											}
											utl_IPinML internalRFPins;
											utl_IPinMLIter iRFPinIter;
											internalRFPins = UTL_GetInternalPinML(SourcePorts);
							  for (PortIndex = 0, iRFPinIter = internalRFPins.Begin(); PortIndex < numPorts; PortIndex++, iRFPinIter++) 
											{
												OutputDSAGainsMeasuredWithPowerSensor[PortIndex] = pRF32CalObj->Get(RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, (*iRFPinIter).GetBoardChannel(), 0, 0, 0, 0, 0, 0, 0, FrequencyDouble);
											}
	
											// Process the relative gain change for each non-reference Output DSA code
							  for (OutputDSACode = LowestNonReferenceOutputDSACodeScalarSourceCal; OutputDSACode <= HighestNonReferenceOutputDSACodeScalarSourceCal; OutputDSACode++) 
											{
												// If Plotting, only run OutputDSACode 0 and the OutputDSACode that's being plotted
								 if ((!IsDDC) && (EnableSingleStagePlot) &&  (OutputDSACode != PlotOutputDSACode) && (OutputDSACode != 0x0)) 
												{
													continue;
												}
												OutputDSANominalGain = -((float)OutputDSACode) / 4.0;
												OutputDSANonReferenceCodeNominalOutputPower = m_RefPathNominalMeasuredPower + OutputDSANominalGain;
	
												//START Use DDC readings Stage 3 ****************************************** DDC
								 MeasuredPower = MeasuredOutputPowerArray[rdgIndex];
												rdgIndex++;
												//END Use DDC readings Stage 3 ****************************************** DDC
	
								 if (OutputDSACode == 0x0) 
												{
													MeasuredReferenceCodePower = MeasuredPower;
												}
												MeasuredNonReferenceCodePower = MeasuredPower;
												OutputDSAGain = MeasuredNonReferenceCodePower - MeasuredReferenceCodePower;
												m_OutputDSACodeTestIDIndex = OutputDSACode;
												// Log the output power measurement and the gain
								 digPins = RFDIAG.GetDIGPins(msrPorts);
								 IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPorts);
												internalDigPins = UTL_GetInternalPinML(digPins);
								 if (OutputDSACode == 0x0) 
								 { // cjb 20120413
									for (PortIndex = 0; PortIndex < numPorts; PortIndex++) 
													{
														OutputDSAGainPowerSensorBasedCorrection[SITE_1][PortIndex] = 0.0;
													}
												}
								 if ((OutputDSACode == 0x10) || (OutputDSACode == 0x20) || (OutputDSACode == 0x30)) 
								 { // cjb 20120413
									for (PortIndex = 0; PortIndex < numPorts; PortIndex++) 
													{
														OutputDSAGainPowerSensorBasedCorrection[SITE_1][PortIndex] = OutputDSAGainsMeasuredWithPowerSensor[PortIndex][OutputDSACode] - OutputDSAGain[SITE_1][PortIndex];
													}
												}
												OutputDSAGain += OutputDSAGainPowerSensorBasedCorrection;
								 for (DLogIndex = 0, iDigPinIter = internalDigPins.Begin(); DLogIndex < numPorts; DLogIndex++, iDigPinIter++) {
									UnsignedS slot = (*iDigPinIter).GetBoardSlot();
									UnsignedS channel = (*iDigPinIter).GetBoardChannel();
									IsSysCoax = IsSysCoaxM1D[SITE_1][DLogIndex];
									coaxS = IsSysCoax ? "SysCoax" : "UsrCoax";
									IO.Print(digitizerString, "Slot%iCh%i%s", slot, channel, coaxS);
													m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
													m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
													// Log measured power
													m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
													testID = GetStage3TestID();
													IO.Print(commentString, "CalStg3 OutDSAPwr   %4.0fMHz G%i ALB%s %s Dig%s DSACode%x", 
															 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, digitizerString, (UnsignedS)OutputDSACode);
													// Determine upper limit
													if ((OutputDSANonReferenceCodeNominalOutputPower + (float)ScalarSourceMeasuredPathPowerTolerance) > ScalarSourceMaximumDigitizerMeasuredPower)
													{
														upperMeasuredPowerLimit = ScalarSourceMaximumDigitizerMeasuredPower;
													}
													else
													{
														upperMeasuredPowerLimit = (OutputDSANonReferenceCodeNominalOutputPower + (float)ScalarSourceMeasuredPathPowerTolerance);
													}
													DcvDlogControl::SetStdfEnable(StdfEnableRefMeas);
									DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeasuredNonReferenceCodePower[SITE_1][DLogIndex], 
																	 OutputDSANonReferenceCodeNominalOutputPower,
																	 OutputDSANonReferenceCodeNominalOutputPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
																	 upperMeasuredPowerLimit, 
																					  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
													DcvDlogControl::SetStdfEnable(true);
													// Log calculated gain
													m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
													testID = GetStage3TestID();
													IO.Print(commentString, "CalStg3 OutDSARelGn %4.0fMHz G%i ALB%s %s DSACode%x", 
															 m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, (UnsignedS)OutputDSACode);
									DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], OutputDSAGain[SITE_1][DLogIndex], 
																	 OutputDSANominalGain,
																	 OutputDSANominalGain - (float)ScalarSourceOutputDSAGainTolerance, 
																	 OutputDSANominalGain + (float)ScalarSourceOutputDSAGainTolerance, 
																					  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
													// Store the calculated gain
													OutputDSAGainArray[SITE_1][DLogIndex][(RFDSAS)OutputDSACode] = OutputDSAGain[SITE_1][DLogIndex];
													// collect the plot data
									if ((EnableSingleStagePlot) && (OutputDSACode == PlotOutputDSACode)) 
													{
														IO.Print(m_PlotTitleString, "OutputDSAGain: OutputDSACode 0x%x", (UnsignedS)OutputDSACode);
														m_PlotFileNameString = "Stage3Array_GenOpt";
									   int dlogPortNum = GetChanFromPinM(SourcePorts[DLogIndex]); if (dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
														PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
														// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
														StageArray[0][m_FrequencyTestIDIndex]   			  = FrequencyDouble;  // x-axis frequency
														StageArray[dlogPortNum][m_FrequencyTestIDIndex] 	  = OutputDSAGain[SITE_1][DLogIndex];   	   // y-axis dig power factor
									   StageArray[gPlotArrayWidth - 2][m_FrequencyTestIDIndex] = OutputDSANominalGain - (float)ScalarSourceOutputDSAGainTolerance;  // x-axis frequency
									   StageArray[gPlotArrayWidth - 1][m_FrequencyTestIDIndex] = OutputDSANominalGain + (float)ScalarSourceOutputDSAGainTolerance;  // x-axis frequency
													}
												} // end for( DLogIndex
											} // end for(OutputDSACode
											// Save the coefficients
											pRF32CalObj->Set(RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, SourcePorts, FloatM1D(numPorts, m_FrequencyFloatM), OutputDSAGainArray);
											break;
										} // case RF_CALIBRATION_STAGE_
									case RF_CALIBRATION_STAGE_4: // Process the relative gains of the child paths with respect to their parent paths (their secondary reference paths)
										{
							  if (TaskTrace) cout << "\t RF_CALIBRATION_STAGE_4 " << endl;
	
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 2) || (PlotPath == 3)) 
											{
												// Measure the "reference" power through RF_SRC_PATH_1
								 MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_1,
																														 GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
												// Characterize RF_SRC_PATH_1
												// This always produces a value of 0.0 dB.  It is used to simplify the driver algorithm.  It represents the gain of each secondary reference path with respect to itself.
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_1, RF_SRC_PATH_1,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 2)) 
											{
												// Characterize RF_SRC_PATH_2
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_2, RF_SRC_PATH_1,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 3)) 
											{
												// Characterize RF_SRC_PATH_3
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_3, RF_SRC_PATH_1,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 6) || (PlotPath == 8)) 
											{
												// Measure the "reference" power through RF_SRC_PATH_4
								 MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_4,
																														 GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 6)) 
											{
												// Characterize RF_SRC_ATH_6
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_6, RF_SRC_PATH_4,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 8)) 
											{
												// Characterize RF_SRC_PATH_8
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_8, RF_SRC_PATH_4,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
											}
							  if ((IsDDC) || (!EnableSingleStagePlot) || (PlotPath == 18)) 
											{
												// Measure the "reference" power through RF_SRC_PATH_12
								 MeasuredReferencePathPower = Stage4ScalarSourceMeasureReferencePathPower(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_12,
																														 GeneratorIndex, AdjacentPortModuleState, FrequencyRestriction, IsDDC, rdgIndex, 1, MeasuredOutputPowerArray);
												// Characterize RF_SRC_PATH_18
								 Stage4ScalarSourceCharacterizeChildPath(RFSetup, SourcePorts, SourcePlusAnyAdjacentPorts, msrPorts, RF_SRC_PATH_18, RF_SRC_PATH_12,
																						GeneratorIndex, MeasuredReferencePathPower, AdjacentPortModuleState, IsDDC, rdgIndex, DDC_MEAS_PROCESS_MODE, MeasuredOutputPowerArray);
											}
											break;
										} // case RF_CALIBRATION_STAGE_4
								case RF_CALIBRATION_STAGE_6: // Process the gain of the incident receive paths
									{
										if( TaskTrace ) cout << "\t RF_CALIBRATION_STAGE_6 Process" << endl;

										for( IncidentReceivePathIndex = 8; IncidentReceivePathIndex <= 10; IncidentReceivePathIndex++ )
										{
											// If Plotting, only run the receive path that's being plotted
											if( (EnableSingleStagePlot) &&  (PlotPath != IncidentReceivePathIndex) )
											{
												continue;
											}
											if( TaskTrace ) cout << "\t---------------------------IncidentReceivePathIndex" << IncidentReceivePathIndex << "----------------------- " << endl;

											switch( IncidentReceivePathIndex )
											{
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

											// loop through discriminators
											for( RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;   discriminator >= RF_PORT_DISCRIMINATOR_3_2GHZ;    discriminator = RF_PORT_DISCRIMINATOR(discriminator - 1) )
											{
												if( TaskTrace ) cout << "\t---------------------------discriminator" << discriminator << "----------------------- " << endl;

												// Calculate parameters
												m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
												m_GeneratorLevel = GetGenLevelForDigitizer(m_SourcePath, RF_CALIBRATION_STAGE_6);
												m_RefSrcPathNominalGain = GetSourcePathNominalGain(m_SourcePath, RFSetup);
												m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
												m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
												m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;
												GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);

												FloatM1D RefSrcPathNominalOutputPowerM1D = GetGenLevelByPortModType( SourcePorts, m_RefSrcPathNominalOutputPower);

												if( PrintDevelopmentEngineeringData ) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
												if( PrintDevelopmentEngineeringData ) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
												if( PrintDevelopmentEngineeringData ) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
												if( PrintDevelopmentEngineeringData ) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
												if( PrintDevelopmentEngineeringData ) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
												if( PrintDevelopmentEngineeringData ) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
												if( PrintDevelopmentEngineeringData ) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;

												//START Use DDC readings Stage 6 ****************************************** DDC
												MeterMeasuredPowers = MeterMeasuredPowerArray[rdgIndex];
												DigitizerMeasuredPowers = MeasuredOutputPowerArray[rdgIndex];
												rdgIndex++;
												//END Use DDC readings Stage 6 ****************************************** DDC

												FloatM1D IncidentPathGains = DigitizerMeasuredPowers - MeterMeasuredPowers;
												float NominalIncidentPathGain = m_RefPathNominalMeasuredPower - m_RefSrcPathNominalOutputPower;
												m_IncidentPathTestIDIndex = IncidentReceivePathIndex;
												// Log the output power measurements and the gain
												digPins = RFDIAG.GetDIGPins(msrPorts);
												IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPorts);
												internalDigPins = UTL_GetInternalPinML(digPins);
												for( DLogIndex = 0, iDigPinIter = internalDigPins.Begin(); DLogIndex < numPorts; DLogIndex++, iDigPinIter++ )
												{
													UnsignedS slot = (*iDigPinIter).GetBoardSlot();
													UnsignedS channel = (*iDigPinIter).GetBoardChannel();
													IsSysCoax = IsSysCoaxM1D[SITE_1][DLogIndex];
													coaxS = IsSysCoax ? "SysCoax" : "UsrCoax";
													IO.Print(digitizerString, "Slot%iCh%i%s", slot, channel, coaxS);
													m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
													m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
													// Log meter measured power
													m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
													testID = GetStage6TestID();
													IO.Print(commentString, "CalStg6 MtrMeasPwr  %4.0fMHz RcvPth%i G%i",
															 m_FrequencyFloatM / 1.0e6, (IntS)IncidentReceivePathIndex, m_GeneratorUnderCalNumbers);
													DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], MeterMeasuredPowers[SITE_1][DLogIndex],
																					 RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex],
																					 RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex] - (float)ScalarSourceMeasuredPathPowerTolerance,
																					 RefSrcPathNominalOutputPowerM1D[SITE_1][DLogIndex] + (float)ScalarSourceMeasuredPathPowerTolerance,
																					 DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
													// Log digitizer measured power
													m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER_2;
													testID = GetStage6TestID();
													IO.Print(commentString, "CalStg6 DigMeasPwr  %4.0fMHz RcvPth%i G%i Dig%s",
															 m_FrequencyFloatM / 1.0e6, (IntS)IncidentReceivePathIndex, m_GeneratorUnderCalNumbers, digitizerString);
													// Determine upper limit
													if( ((m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance) > ScalarSourceMaximumDigitizerMeasuredPower) && !using_sim   )
													{
														upperMeasuredPowerLimit = ScalarSourceMaximumDigitizerMeasuredPower;
													}
													else
													{
														upperMeasuredPowerLimit = (m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance);
													}
													DcvDlogControl::SetStdfEnable(StdfEnableRefMeas);
													DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], DigitizerMeasuredPowers[SITE_1][DLogIndex],
																					 m_RefPathNominalMeasuredPower,
																					 m_RefPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance,
																					 upperMeasuredPowerLimit,
																					 DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
													DcvDlogControl::SetStdfEnable(true);
													// Log calculated gain
													m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
													testID = GetStage6TestID();
													IO.Print(commentString, "CalStg6 IncPthRelGn %4.0fMHz RcvPth%i",
															 m_FrequencyFloatM / 1.0e6, (IntS)IncidentReceivePathIndex);
													DLogsPassed &= pDatalogger->DLog(testID, SourcePorts[DLogIndex], IncidentPathGains[SITE_1][DLogIndex],
																					 NominalIncidentPathGain,
																					 NominalIncidentPathGain - (float)ScalarSourceIncidentPathGainTolerance,
																					 NominalIncidentPathGain + (float)ScalarSourceIncidentPathGainTolerance,
																					 DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
													// collect the plot data
													if( EnableSingleStagePlot )
													{
														IO.Print(m_PlotTitleString, "Incident MeasurePathGain: Path %i", (IntS)IncidentReceivePathIndex);
														m_PlotFileNameString = "Stage6Array_GenOpt";
														int dlogPortNum = GetChanFromPinM(SourcePorts[DLogIndex]); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
														PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
														// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
														StageArray[0][m_FrequencyTestIDIndex] = FrequencyDouble;  // x-axis frequency
														StageArray[dlogPortNum][m_FrequencyTestIDIndex] = IncidentPathGains[SITE_1][DLogIndex]; 		 // y-axis dig power factor
														StageArray[gPlotArrayWidth - 2][m_FrequencyTestIDIndex] = NominalIncidentPathGain - (float)ScalarSourceIncidentPathGainTolerance;  // x-axis frequency
														StageArray[gPlotArrayWidth - 1][m_FrequencyTestIDIndex] = NominalIncidentPathGain + (float)ScalarSourceIncidentPathGainTolerance;  // x-axis frequency
													}
												} // End for(DLogIndex
												  // Save the coefficients
												pRF32CalObj->Set(RF32_SCALAR_MEASURE_RF_PATH_GAIN, SourcePorts, m_ReceivePath, discriminator,
																 FloatM1D(numPorts, m_FrequencyFloatM), IncidentPathGains);
											} // for( discriminator
										} // end for (IncidentReceivePathIndex
										break;
									} //  case RF_CALIBRATION_STAGE_6
									default:
										break;
								} // End of switch (Stage)
								// Check for reset until generic datalogger or system throws an exception
						if (tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception();
							} // End for (FrequencyIndex
					 pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of frequencies
						} // End while(!lastCalibrationPassCompleted
				  if (IsDDC) {
							//START DownConvert_Disconnect Stage 2,3,4,6 *********************************************** DDC
							DownConvert_Disconnect();
							//END DownConvert_Disconnect Stage 2,3,4,6 *********************************************** DDC
						}

					} // End for (AdjacentPortModuleState
				} // End for (GeneratorIndex
				RF.Terminate(SourcePorts);
			RF.Terminate(msrPorts);
			} // End for (PortFrequencyStructurelistIterator






		} // End for(FrequencyRestrictionIndex
	} // end for(RFSetupModeIndex

//	pRF32CalObj->DumpCalfactorMaps(); // enabled by environment variable RF32_DEBUG_CALOBJECT

	// Write the plot
   if (EnableSingleStagePlot) 
	{
		PlotFileName = m_PlotFileNameString + m_GeneratorOption + "_" + PlotFileNameSuffix;
	  PlotFloatS2DArray(StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,   // plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"), 	// YLabel,
						   StringS("Tester,Time&Date"), 		// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
//		if(useDebugFreq==true)
//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
   } // end if( EnablePlot...
   SaveStartTime = TIME.GetTimer();
	pRF32CalObj->Save(); 
   SaveStopTime = TIME.GetTimer();
   switch (Stage) 
	{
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

void RF32CalScalarSourceUsingDownConverter::Stage5ScalarSourceCalCore()
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::Stage5ScalarSourceCalCore()" << endl;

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
   PinML msrPorts;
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
   FloatS RefSrclevelS = 0.0;
	//float upperMeasuredPowerLimit;
	BoolM1D IsSysCoaxM1D;
	utl_IPinML internalDigPins;
	utl_IPinMLIter iDigPinIter;
	PinML digPins;
	BoolS IsSysCoax;
	StringS coaxS;
	StringS digitizerString;
	FloatM1D copyOfFrequencyList;
	UnsignedS copyOfNumFreqs;
	bool lastCalibrationPassCompleted;
	UnsignedS startSlice;
	UnsignedS endSlice;

   RF_BRICK brick = RF_BRICK_NONE;
   RF_MODULE module = RF_MODULE_NONE;
   RF_PORT_DIPLEXER diplexer = RF_PORT_DIPLEXER_7MHZ;
   RF_PORT_FILTER filter = RF_PORT_FILTER_BP_1MHZ;
   RF_DSA dsaCode = RF_DSA_0_00_dB;

   bool IsDDC = RF32Base::DownConvertEnabled;
   if (IsDDC == true) pDatalogger->DLogTestMessage(1, "DDC");
   else pDatalogger->DLogTestMessage(1, "Non-DDC");


	m_GeneratorOption = 1;
	StageArray.Resize(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal, SV_CONTENT_LOSE);
	PlotGeneratorNumberStringArray.Resize(gPlotArrayWidth, "", SV_CONTENT_LOSE);

   if (TaskTrace) cout << "\tBegin Looping through Frequency Restrictions" << endl;
   for (FrequencyRestrictionIndex = RF_CAL_FREQUENCY_LESS_THAN_100MHZ; FrequencyRestrictionIndex <= RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ; FrequencyRestrictionIndex++) 
   {
	   // set conditions based on frequency restriction
	  FrequencyRestriction = (RF_CAL_FREQUENCY_RESTRICTION)FrequencyRestrictionIndex;
	  if (TaskTrace) cout << "\tFrequencyRestriction=" << FrequencyRestriction << endl;
	  if (FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
	  {	// >= 100MHz
		 m_RFMeasureMode = RF_INCIDENT;
		 RFAutoCalMode = RF_AUTOCAL_50OHM;
		 AutoLoadBoardModeText = "50OHM    ";
		 m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
		 m_ReceivePath = RF_RCV_PATH_11; // RF_RCV_PATH_INC_6DB_GAIN_THRU; //Receive Path 10
	  } 
	  else 
	  { // < 100MHZ
		 m_RFMeasureMode = RF_SCALAR;
		 //RFAutoCalMode = RF_AUTOCAL_THRU;
		 RFAutoCalMode = RF_AUTOCAL_THRU_10DB;
		 AutoLoadBoardModeText = "Thru10dB ";
		 //m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
		 m_AutoLoadBoardOrCouplerGain = -10.0;  // RF_AUTOCAL_THRU_10DB
		 m_ReceivePath = RF_RCV_PATH_6; //RF_RCV_PATH_0DB_THRU_THRU_THRU; // Receive Path 4
	  }
	  if (TaskTrace) cout << "\tm_RFMeasureMode=" << m_RFMeasureMode << endl;
	  if (TaskTrace) cout << "\tRFAutoCalMode=" << RFAutoCalMode << endl;
	  if (TaskTrace) cout << "\tAutoLoadBoardModeText=" << AutoLoadBoardModeText << endl;
	  if (TaskTrace) cout << "\tm_AutoLoadBoardOrCouplerGain=" << m_AutoLoadBoardOrCouplerGain << endl;
	  if (TaskTrace) cout << "\tm_ReceivePath=" << m_ReceivePath << endl;

	  // get the portlist based on frequency restriction ( there may be 2 ports in parallel under 100MHz and 4 ports in parallel over 100MHz )
	  if (FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
	  { // >= 100MHZ
		 if (TaskTrace) cout << "\t*pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz);" <<  endl;
		 if (ParallelCalScalarSource) 
		 { // Parallel cal conditional 10/24/2011
				PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz);
			}
		 else 
		 {
				PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz);
			}
		}
		else
	  { // < 100MHZ
		 if (TaskTrace) cout << "\t*pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModuleLessThan100MHz);" <<  endl;
		 if (ParallelCalScalarSource) 
		 { // Parallel cal conditional 10/24/2011
				PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModuleLessThan100MHz);		   
			}
		 else 
		 {
				PortFrequencyStructurelist = *pRF32CalObj->GetPortList(RF_SOURCE_CW, RFAutoCalMode, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModuleLessThan100MHz); 		  
			}
		}

	  // bail out if port list is empty
		UnsignedS numPinSets = PortFrequencyStructurelist.size();
	  if (TaskTrace) cout << "\tnumPinSets = " << numPinSets <<  endl;
	  if (numPinSets < 1) throw TaskIncompleteException("CalScaSrc Stage5 Cal PortFrequencyStructure List Has No Ports");

	  int portCounter = 0; // Use this to restrict to a subset of pins

	  if (TaskTrace) cout << "\tBegin Looping through Frequency Restrictions" << endl;
	  for (PortFrequencyStructurelistIterator = PortFrequencyStructurelist.begin(); PortFrequencyStructurelistIterator != PortFrequencyStructurelist.end(); ++PortFrequencyStructurelistIterator) 
	  {

		  // get the frequencies for this iteration of the portlist
		 FloatM1D srcFreqs = (*PortFrequencyStructurelistIterator).FrequencyList;
		 UnsignedS numFreqs = srcFreqs.GetSize();
		 if (TaskTrace) cout << "\tLOOP PortList\nnumFreqs = " << numFreqs << endl;
		 if (TaskTrace) cout << "\tsrcFreqs = " << srcFreqs << endl;

		 // Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
		 if (UseDebugFreq) 
		 {
			if (NumDebugFreqs < 2) 
			{
			   NumDebugFreqs = 2;
			}
			(*PortFrequencyStructurelistIterator).FrequencyList.Resize(NumDebugFreqs);
			for (int fIndex = 0; fIndex < NumDebugFreqs; fIndex++) 
			{
			   (*PortFrequencyStructurelistIterator).FrequencyList[SITE_1][fIndex] = DebugFreq;
			   if (TaskTrace) cout << "\t(*PortFrequencyStructurelistIterator).FrequencyList[" << fIndex << "] = " << (*PortFrequencyStructurelistIterator).FrequencyList[fIndex] << endl;
			}
		 }
		 if (TaskTrace)	cout << "\t(*PortFrequencyStructurelistIterator).FrequencyList = " << (*PortFrequencyStructurelistIterator).FrequencyList << endl;

		 srcFreqs = (*PortFrequencyStructurelistIterator).FrequencyList;
		 numFreqs = srcFreqs.GetSize();
		 if (TaskTrace) cout << "\tnumFreqs = " << numFreqs << endl;
		 if (TaskTrace) cout << "\tsrcFreqs = " << srcFreqs << endl;

		 // Use this to restrict to a subset of pins 
		 if (++portCounter > 1) 
		 {   
									//continue; 		   // Use this to restrict to a subset of pins
		 }
		 if (portCounter < 2) 
		 {   
								  //continue;   		 // Use this to restrict to a subset of pins
		 }
		 SourcePorts = (*PortFrequencyStructurelistIterator).Ports;

		 // Reset the Sources and DSA'a to remove any artifacts from the cal of the last Port set
		 RF.Initialize(RF_INITIALIZE_PARTIAL);
		 if (!using_sim) TIME.Wait(3e-3);

		 // Allow for selecting an individual port (skip non-selected port)
		 PinM srcPort1 = SourcePorts[0];
		 PinM srcPort2 = SourcePorts[0];
		 IntS numsrcPorts = SourcePorts.GetNumPins();
		 if (numsrcPorts > 1) srcPort2 = SourcePorts[1];
		 IntS Port1Num = IntS(GetChanFromPinM(srcPort1));
		 IntS Port2Num = IntS(GetChanFromPinM(srcPort2));
		 bool isScaSrcCalSelectedPort = (SelectedSourcePort == IntS(GetChanFromPinM(srcPort1)) || SelectedSourcePort == IntS(GetChanFromPinM(srcPort2)));
		 if (TaskTrace)	cout << "\tisScaSrcCalSelectedPort = " << isScaSrcCalSelectedPort << endl;
		 if (SelectedSourcePort != 0  && !isScaSrcCalSelectedPort) 
		 {
			cout << "Skipping Ports " << SourcePorts << endl;
			continue;
		 }

		 // get the list of measure ports for this iteration of the portlist
			iPorts = UTL_GetInternalPinML(SourcePorts);
		 msrPorts = (FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ) ? (*PortFrequencyStructurelistIterator).PairedPort : SourcePorts;
		 if (TaskTrace) cout << "\tSourcePorts:" << SourcePorts << endl;
		 if (TaskTrace) cout << "\tmsrPorts:" << msrPorts << endl;

			numPorts = SourcePorts.GetNumPins();
			PAOutputPowers.Resize((int)numPorts, 256);
			PARelativeGains.Resize((int)numPorts, 256);
			Bricks.Resize(numPorts);
			Modules.Resize(numPorts);

		 // define the source and measure setups
			RFDIAG.DefineSetup("Setup", SourcePorts, RF_SOURCE_CW, RF_GEN_PER_PORT, 1);
		 RF.DefineSetup("Setup", msrPorts, RF_MEASURE);
			RFDIAG.ResolveSetup("Setup");
		 if (!ResolveSuccessful(PrintResolveErrorMessages, __FILE__, __LINE__)) 
			{
				return;
			}

			MeasuredOutputPower.Resize(numPorts);

		 if (IsDDC) 
			{
				//START DownConvert_Connect Stage 5 **************************** DDC	
			DownConvert_Connect(msrPorts);
				//END DownConvert_Connect Stage 5 **************************** DDC
			}

			// Make the AutoCalLoadBoard connections
		 if( FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
		 { // >= 100MHZ
			if (TaskTrace) cout << "\tRFDIAG.ConnectAutoCalLoadBoard(" << SourcePorts << ", " << RFAutoCalMode << ");="  << endl;
				RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, RFAutoCalMode);

			if (TaskTrace) cout << "\tRFDIAG.ConnectAutoCalLoadBoard( " << SourcePorts[0] << ", RF_AUTOCAL_POWER_SENSOR);"  << endl;
			RFDIAG.ConnectAutoCalLoadBoard(SourcePorts[0], RF_AUTOCAL_POWER_SENSOR);
		 } 
		 else 
		 { // < 100MHZ
			if (TaskTrace) cout << "\tRFDIAG.ConnectAutoCalLoadBoard(" << SourcePorts << ", " << msrPorts << ", " << RFAutoCalMode << ");" << endl;
			RFDIAG.ConnectAutoCalLoadBoard(SourcePorts, msrPorts, RFAutoCalMode);
		 }
		 TIME.Wait(ALBConnectDelay);

		 // identify the generator to use for the source ports
		 GeneratorsUnderCal = RFDIAG.GetGeneratorID(SourcePorts);
		 if (TaskTrace) cout << "\tGeneratorsUnderCal=" << GeneratorsUnderCal << endl;

		 // Loop from low level to high level in compliance
		 if (TaskTrace) cout << "\tBegin Looping through Levels" << endl;
		 const int numLevels = 7;
		 double Levels[numLevels] = { -10.0, -5.0, -2.0, +1.0, +4.0, +7.0, +10.0 };
		 for (int levelIndex = 0; levelIndex < numLevels; levelIndex++) 
		 {
			if (TaskTrace) cout << endl << "\tStg5: Levels[" << levelIndex << "]=" << Levels[levelIndex] << endl << endl;

			double expectLevel = Levels[levelIndex];


// -------------------------------------------------------------------------------------------
// Start of the code that calibrates the frequencies in multiple passes as required.
// -------------------------------------------------------------------------------------------
			copyOfFrequencyList = (*PortFrequencyStructurelistIterator).FrequencyList;
			copyOfNumFreqs = numFreqs;
			(*PortFrequencyStructurelistIterator).FrequencyList.Resize(0);
			lastCalibrationPassCompleted = false;
			startSlice = 0;
			int passNumber = 1;
			while (!lastCalibrationPassCompleted) 
			{
			   if (TaskTrace)  cout << "\tpassNumber:" << passNumber++ << endl; // for diagnosis
			   if ((copyOfNumFreqs - startSlice) > MaxNumberOfFrequenciesPerPassInStage5) 
				{
					endSlice = startSlice + MaxNumberOfFrequenciesPerPassInStage5 - 1;
					(*PortFrequencyStructurelistIterator).FrequencyList.Resize(MaxNumberOfFrequenciesPerPassInStage5);
				}
				else
				{
				  endSlice = copyOfNumFreqs - 1;
					(*PortFrequencyStructurelistIterator).FrequencyList.Resize(copyOfNumFreqs - startSlice);
					lastCalibrationPassCompleted = true;

				}
				(*PortFrequencyStructurelistIterator).FrequencyList = copyOfFrequencyList.Slice(startSlice, endSlice);
				numFreqs = endSlice - startSlice + 1;
				startSlice = endSlice + 1;
// -------------------------------------------------------------------------------------------
// End of the code that implements calibration of frequencies in multiple passes  as required.
// -------------------------------------------------------------------------------------------

				GetBrickAndModule(SourcePorts[0], brick, module);
				int moduleVersionNum = atoi(SYSTEMDIAG.ReadBoardVersion(RFDIAG.GetBrickSlot(brick), 0x12).GetText());
				int PAGainDigipotReferenceCodeIntS = (moduleVersionNum >= 30 ? 0xDB : 0xFF);
				int PAGainDigipotReferenceCode = PAGainDigipotReferenceCodeIntS;
				int PAGainDigipotMinimumCode = PAGainDigipotReferenceCode - (moduleVersionNum >= 30 ? 0x80 : 0x80);

				// Setup Arrays for Looping
				int numCodes = PAGainDigipotReferenceCode - PAGainDigipotMinimumCode + 1;
			   int numReading = numFreqs * numCodes;
			   ArrayOfFloatM1D MeasuredOutputPowerArray(numReading);
			   if (TaskTrace) cout << "\tMeasuredOutputPowerArray.GetSize()=" << MeasuredOutputPowerArray.GetSize() << endl;

			   UnsignedS numFreqsLevels = numFreqs * numLevels;
			   ArrayOfFloatM pwrMeterLevelArray(numFreqsLevels);
			   if (TaskTrace) cout << "\tpwrMeterLevelArray.GetSize()=" << pwrMeterLevelArray.GetSize() << endl;

			   if (IsDDC) 
				{
					//START DownConvert_SetupForLooping Stage 5 ******************************** DDC
					FloatS ifFreq = 1.101e6;  // Nominal LO Offset Frequency
					FloatS sampleFreq = 3.5232e6;
					UnsignedS numUtps = 511;
				  DownConvert_SetupForLooping(m_ReceivePath, msrPorts, numFreqs, numCodes, ifFreq, sampleFreq, numUtps, 16, false, false);
					//END DownConvert_SetupForLooping Stage 5 ******************************** DDC
				}
	
				// Loop through and take all the readings at this frequency
			   if (TaskTrace) cout << "\tBegin Looping through Frequencies" << endl;
			   int rdgIndex = 0;
			   int freqLvlIndex = 0;
			   FloatM pwrMeterRdg = 0.0;
			   for (FrequencyIndex = 0; FrequencyIndex < numFreqs; FrequencyIndex++) 
			   {
				  if (TaskTrace) cout << endl << "--------------------- Stage 5 Measurement Loop - FrequencyIndex=" << FrequencyIndex << "---------------------" << endl << endl;

				  if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);

				  m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
				  if (TaskTrace) cout << "\tm_FrequencyFloatM=" << m_FrequencyFloatM << endl;

				  FrequencyDouble = m_FrequencyFloatM[SITE_1];
				  m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble / 1.0e6));
				  FloatS FrequencyS(FrequencyDouble);
				  m_FrequencyFloatS = FrequencyS;

				  // Stage5 Test for Generator Max Frequency - Measuring SPR152577
				  // Skip Frequencies greater than what the ports generators can handle
				  bool portsHandleFreq = PortsHandleFrequency( SourcePorts, FrequencyDouble);
				  if( !portsHandleFreq ) continue;

				  //m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_5);
				  FloatM1D genLevelM1D(numsrcPorts, 0.0);
				  FloatS srcLevelS = Levels[levelIndex]; // { -10.0, -5.0, -2.0, +1.0, +4.0, +7.0, +10.0 }
				  genLevelM1D = GetStg5GenLevel(SourcePorts, srcLevelS, FrequencyS);
				  FloatM1D FreqM1D(numsrcPorts, m_FrequencyFloatM);

				  m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
				  m_RefPathNominalMeasuredPower = srcLevelS/*m_RefSrcPathNominalOutputPower*/ + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;

				  if (PrintDevelopmentEngineeringData) 
				  {
					  if (m_FrequencyFloatS.GetDataConfig() == SV_SCALAR_S) 
						  cout << "\t It's a scalar" << endl;
					 else 
						 cout << "\t It's NOT a scalar" << endl; 
				  }
				  if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
				  if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
				  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
				  if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
				  if (PrintDevelopmentEngineeringData) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;

				  RFDIAG.SetSource( SourcePorts, RF_SRC_PATH_1, genLevelM1D, FreqM1D);

				  if (IsDDC) 
					{
						//START DownConverter Level and Freq Stage 5 *************************** DDC
					 RefSrclevelS = srcLevelS; //m_RefSrcPathNominalOutputPower;
					 DownConvert_ScalarLevelFreq(RefSrclevelS, m_FrequencyFloatS);
						//END DownConverter Level and Freq Stage 5 *************************** DDC
					}
					else
					{
					 RFDIAG.SetMeasureUser(msrPorts, m_ReceivePath, m_RFMeasureMode, srcLevelS/*m_RefSrcPathNominalOutputPower*/, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
					 RF.SetDigitizer(msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
						RF.Prepare();
					}
	
				  // set IF DSA base on source level to keep digitizer reading in sweet spot around 0 dBm
				  GetBrickAndModule(msrPorts[0], brick, module);
				  FloatS dsaAtten = 0.0;
				  if (m_RefPathNominalMeasuredPower > +0.0) dsaAtten = m_RefPathNominalMeasuredPower - 0.0;
				  if (dsaAtten > 31.75) dsaAtten = 31.75;
				  if (PrintDevelopmentEngineeringData) cout << "\t dsaAtten:" << dsaAtten << endl;
				  if (PrintDevelopmentEngineeringData) cout << "\t DigIn:" << m_RefPathNominalMeasuredPower - dsaAtten << endl;
				  RF_PORT_DIPLEXER diplexer = RF_PORT_DIPLEXER_7MHZ;
				  RF_PORT_FILTER filter = RF_PORT_FILTER_BP_1MHZ;
				  RFDIAG.SetPortRcvIF(brick, module, diplexer, dsaAtten, filter);
				  TIME.Wait((dsaCode == RF_DSA_0_00_dB) ? SourceDelay : DSADelay);

				  if (RFDumpTrace) 
				  {
					 for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
				  }

				  // Use Loadboard Power meter to measure the source output level on one port
				  if( FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
				  { 
					 TIME.Wait( SourceDelay );
					 RFDIAG.MeasureAutoCalLoadBoardPower(SourcePorts[0],
														 FloatM(Levels[levelIndex]),
														 m_FrequencyFloatM,
														 pwrMeterRdg,
														 FloatM(Levels[levelIndex])
														 );
					 TIME.Wait( ExtMeterDelay );
					 // Put power meter reading in array
					 pwrMeterLevelArray[freqLvlIndex] = pwrMeterRdg;
					 if (TaskTrace) cout << "\tpwrMeterLevelArray[" << freqLvlIndex << "] = " << pwrMeterLevelArray[freqLvlIndex] << ", expectLevel =" << expectLevel << endl;
					 freqLvlIndex++;
				  }

					// At each PA Gain code: measure the output power; calculate and store the calibration coefficient 
				  for( PAGainDigipotCode = PAGainDigipotReferenceCode, PAGainDigipotCodeIntS = PAGainDigipotReferenceCodeIntS; 
					   PAGainDigipotCode >= PAGainDigipotMinimumCode; 
					   --PAGainDigipotCode, --PAGainDigipotCodeIntS) 
						{
					 if( (!IsDDC) && 
						 (EnableSingleStagePlot) && 
						 (PAGainDigipotCodeIntS != PlotPADigipotCode) && 
						 (PAGainDigipotCodeIntS != PAGainDigipotReferenceCodeIntS)
						 ) 
					 {
						continue;
					 }
					 if (TaskTrace) cout << "\tPAGainDigipotCode=" << PAGainDigipotCode << endl;
					 m_PAGainModelIterator = m_PAGainModel.find((unsigned short)PAGainDigipotCode[SITE_1]);
					 AdjustedRefPathNominalMeasuredPower = m_RefPathNominalMeasuredPower + m_PAGainModelIterator->second;
					 m_PAGainCodeTestIDIndex = PAGainDigipotCode[SITE_1] - 128;
					 if (TaskTrace) cout << "\tm_PAGainCodeTestIDIndex=" << m_PAGainCodeTestIDIndex << endl;
					 for (PortIndex = 0, iPortsIterator = iPorts.Begin(); PortIndex < numPorts; PortIndex++, iPortsIterator++) {
						 Bricks[PortIndex] = (UnsignedS)RF32_BRICK_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
						 Modules[PortIndex] = (UnsignedS)RF32_PORT_MOD_PORT((RF_PORT)(*iPortsIterator).GetBoardChannel());
							// Set PA Gain Digipot to PAGainDigipotCode
							RFDIAG.SetPortDigPot(Bricks[PortIndex], Modules[PortIndex], RF_PORT_DIG_POT_1_CH_2, PAGainDigipotCode[SITE_1]);
						}
	
					 if (RFDumpTrace) {
						for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
					 }

					 if (IsDDC) 
						{
							//START DownConverter Trigger Stage 5 *************************** DDC
							FloatS Stage5DigPotSrcLevelSettlingTime = DigiPotDelay; //0.00020; 
						if (PAGainDigipotCode == PAGainDigipotReferenceCode) Stage5DigPotSrcLevelSettlingTime *= 10.0;
							DownConvert_ScalarTrigger(Stage5DigPotSrcLevelSettlingTime);
						if (TaskTrace) cout << "\trdgIndex=" << rdgIndex << endl;
							rdgIndex++;
							//END DownConverter Trigger Stage 5 *************************** DDC
						}
					 else 
					 { // Not DDC
						TIME.Wait(SourceDelay);
						if (TaskTrace) cout << "\tRFDIAG.StartMeasure(" << msrPorts << " );" << endl;
						RFDIAG.StartMeasure(msrPorts);


						RFDIAG.ReadPower(msrPorts, MeasuredOutputPower, FloatM1D(numPorts, AdjustedRefPathNominalMeasuredPower));
	
							// Put measurement in Array of readings
							MeasuredOutputPowerArray[rdgIndex] = MeasuredOutputPower;
						if (TaskTrace) cout << "\tMeasuredOutputPowerArray[" << rdgIndex << "]=" << MeasuredOutputPowerArray[rdgIndex] << endl;
							rdgIndex++;
						}
	
					} // End for (PAGainDigipotCode 
	
				  if (RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
	
				} // End for (FrequencyIndex
	
			   if (IsDDC) 
				{
					//START DownConvert_ScalarGetReadingsArrays Stage 5 ****************************************** DDC
					// Get the Array of readings:  MeasuredOutputPowerArray[rdgIndex]
				  DownConvert_ScalarGetReadingsArray(MeasuredOutputPowerArray);
					//END DownConvert_ScalarGetReadingsArray Stage 5 ****************************************** DDC
				}
	
				// Loop through the Array of reading in the same order as read, then process and datalog
				rdgIndex = 0;
			   freqLvlIndex = 0;
			   for( FrequencyIndex = 0; FrequencyIndex < numFreqs; FrequencyIndex++ )
			   {
				   if( TaskTrace ) cout << endl << "--------------------- Stage 5 Process Loop - FrequencyIndex=" << FrequencyIndex << "---------------------" << endl << endl; 

				  m_FrequencyFloatM = (*PortFrequencyStructurelistIterator).FrequencyList[FrequencyIndex];
				  if (TaskTrace) cout << "\tm_FrequencyFloatM=" << m_FrequencyFloatM << endl;

				  FrequencyDouble = m_FrequencyFloatM[SITE_1];
				  m_FrequencyTestIDIndex = static_cast<unsigned int>(static_cast<int>(FrequencyDouble / 1.0e6));
				  FloatS FrequencyS(FrequencyDouble);
				  m_FrequencyFloatS = FrequencyS;

				  // Stage5 Test for Generator Max Frequency - Processing SPR152577
				  // Skip Frequencies greater than what the ports generators can handle
				  bool portsHandleFreq = PortsHandleFrequency( SourcePorts, FrequencyDouble);
				  if( !portsHandleFreq ) continue;

				  //m_GeneratorLevel = GetGenLevelForDigitizer(RF_SRC_PATH_1, RF_CALIBRATION_STAGE_5);
				  FloatM1D genLevelM1D(numPorts,0.0);
				  FloatS srcLevelS = Levels[levelIndex]; // { -10.0, -5.0, -2.0, +1.0, +4.0, +7.0, +10.0 }
				  genLevelM1D = GetStg5GenLevel(SourcePorts, srcLevelS, FrequencyS);
				  //m_RefSrcPathNominalGain = GetSourcePathNominalGain(RF_SRC_PATH_1, RF_SOURCE_CW);
				  //m_RefSrcPathNominalOutputPower = srcLevelS; //m_RefSrcPathNominalGain + m_GeneratorLevel;
				  m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
				  m_RefPathNominalMeasuredPower = srcLevelS/*m_RefSrcPathNominalOutputPower*/ + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;

				   // Check Power meter on loadboard source output level
				   if( FrequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ )
				   {
					   // Get power meter reading in array and datalog a comment
					   pwrMeterRdg = pwrMeterLevelArray[freqLvlIndex];
					   char lvlStr[128] = "";
					   if (TaskTrace) sprintf(lvlStr, "Measured Source Level = %f at %f Hz, Expected Level = %f, freqLvlIndex=%d", double(pwrMeterRdg[SITE_1]), FrequencyDouble, expectLevel, freqLvlIndex);
					   pDatalogger->DLogTestMessage(0, lvlStr);
					   freqLvlIndex++;
				   }

				  for (PAGainDigipotCode = PAGainDigipotReferenceCode, PAGainDigipotCodeIntS = PAGainDigipotReferenceCodeIntS; 
						PAGainDigipotCode >= PAGainDigipotMinimumCode; 
						--PAGainDigipotCode, --PAGainDigipotCodeIntS) 
				  {
					 if( (!IsDDC) && 
						 (EnableSingleStagePlot) && 
						 (PAGainDigipotCodeIntS != PlotPADigipotCode) && 
						 (PAGainDigipotCodeIntS != PAGainDigipotReferenceCodeIntS)
						 ) 
					 {
						continue;
					 }
					 if (TaskTrace) cout << "\tPAGainDigipotCode=" << PAGainDigipotCode << endl;

					 m_PAGainModelIterator = m_PAGainModel.find((unsigned short)PAGainDigipotCode[SITE_1]);
					 AdjustedRefPathNominalMeasuredPower = m_RefPathNominalMeasuredPower + m_PAGainModelIterator->second;
					 m_PAGainCodeTestIDIndex = PAGainDigipotCode[SITE_1] - 128;
					 if (TaskTrace) cout << "\tm_PAGainCodeTestIDIndex=" << m_PAGainCodeTestIDIndex << endl;
					 if (TaskTrace) cout << "\tMeasuredOutputPowerArray.GetSize()=" << MeasuredOutputPowerArray.GetSize() << endl;
					 if (TaskTrace) cout << "\tMeasuredOutputPowerArray[" << rdgIndex << "]=" << MeasuredOutputPowerArray[rdgIndex] << endl;
	
						MeasuredOutputPower = MeasuredOutputPowerArray[rdgIndex]; 
						rdgIndex++;
					 if (TaskTrace) cout << "\tMeasuredOutputPower=" << MeasuredOutputPower << endl;
	
					 digPins = RFDIAG.GetDIGPins(msrPorts);
					 IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPorts);
						internalDigPins = UTL_GetInternalPinML(digPins);
					 for (DLogIndex = 0, iDigPinIter = internalDigPins.Begin(); DLogIndex < numPorts; DLogIndex++, iDigPinIter++) 
					 {
						UnsignedS slot = (*iDigPinIter).GetBoardSlot();
						UnsignedS channel = (*iDigPinIter).GetBoardChannel();
						IsSysCoax = IsSysCoaxM1D[SITE_1][DLogIndex];
						coaxS = IsSysCoax ? "SysCoax" : "UsrCoax";
						IO.Print(digitizerString, "Slot%iCh%i%s", slot, channel, coaxS);
							m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
							m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
							PAOutputPowers[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]] = MeasuredOutputPower[SITE_1][DLogIndex];
							// Note that the following line is predicated upon the PAGainDigipotReferenceCode being the first code characterized.
							PARelativeGains[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]] = MeasuredOutputPower[SITE_1][DLogIndex] - PAOutputPowers[SITE_1][DLogIndex][PAGainDigipotReferenceCode];
							m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
						testID = GetStage5TestID(levelIndex);
						IO.Print(commentString, "CalStg5 MeasPwr %4.0fdBm %4.0fMHz G%i ALB%s Dig%s DigiPotCode%u",
								 srcLevelS, m_FrequencyFloatM / 1.0e6,  m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, digitizerString, PAGainDigipotCode[SITE_1]);
							// Determine upper limit
						/*if( (AdjustedRefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance) > ScalarSourceMaximumDigitizerMeasuredPower) 
							{
								upperMeasuredPowerLimit = ScalarSourceMaximumDigitizerMeasuredPower;
							}
							else
							{
								upperMeasuredPowerLimit = (AdjustedRefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance);
							}*/
							DcvDlogControl::SetStdfEnable(StdfEnableRefMeas);
						DLogsPassed &= pDatalogger->DLog(testID,
														 SourcePorts[DLogIndex],
														 MeasuredOutputPower[SITE_1][DLogIndex],
														 0.0,    //AdjustedRefPathNominalMeasuredPower,
														 ScalarSourcePALowPowerLimit,     //AdjustedRefPathNominalMeasuredPower - (float)ScalarSourcePath1PowerTolerance,
														 ScalarSourcePAHighPowerLimit,     //upperMeasuredPowerLimit,
														 DLOG_SCALE_NONE,
														 DLOG_UNIT_DBM,
														 commentString,
														 3,
														 STDF_RATIO_LINEAR);
						DcvDlogControl::SetStdfEnable(true);

						m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
						testID = GetStage5TestID(levelIndex);
						IO.Print(commentString, "CalStg5 PARelGn %4.0fdBm %4.0fMHz G%i ALB%s DigiPotCode%u",
								 srcLevelS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, PAGainDigipotCode[SITE_1]);
						DLogsPassed &= pDatalogger->DLog(testID,
														 SourcePorts[DLogIndex], PARelativeGains[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]],
															  m_PAGainModelIterator->second, 
															  m_PAGainModelIterator->second - (float)ScalarSourcePARelativeGainTolerance, 
															  m_PAGainModelIterator->second + (float)ScalarSourcePARelativeGainTolerance, 
														 DLOG_SCALE_NONE,
														 DLOG_UNIT_DB,
														 commentString,
														 3,
														 STDF_RATIO_LINEAR);
						// collect the plot data
						if (TaskTrace) cout << "\tEnableSingleStagePlot=" << EnableSingleStagePlot;
						if (TaskTrace) cout << "\t,  PAGainDigipotCode[SITE_1]=" << PAGainDigipotCode[SITE_1];
						if (TaskTrace) cout << "\t,  PlotPADigipotCode=" << PlotPADigipotCode << endl;

						if ((EnableSingleStagePlot) && ((unsigned)PAGainDigipotCode[SITE_1] == PlotPADigipotCode)) {
								IO.Print(m_PlotTitleString, "PARelativeGain: DigipotCode 0x%x", PAGainDigipotCode[SITE_1]);
						   int dlogPortNum = GetChanFromPinM(SourcePorts[DLogIndex]); if (dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
						   PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();

						   if (TaskTrace) cout << "\t  m_FrequencyTestIDIndex=" << m_FrequencyTestIDIndex << endl;
						   if (TaskTrace) cout << "\t  dlogPortNum=" << dlogPortNum << endl;
						   if (TaskTrace) cout << "\t  gPlotArrayWidth-2=" << gPlotArrayWidth - 2 << endl;
						   if (TaskTrace) cout << "\t  gPlotArrayWidth-1=" << gPlotArrayWidth - 1 << endl;

						   // The array has 8000 possible mHz indexes so there will be a place for each possible frequency
								StageArray[0][m_FrequencyTestIDIndex]   			  = m_FrequencyFloatM[SITE_1];  // x-axis frequency
								StageArray[dlogPortNum][m_FrequencyTestIDIndex] 	  = PARelativeGains[SITE_1][DLogIndex][PAGainDigipotCode[SITE_1]];  	   // y-axis dig power factor
						   StageArray[gPlotArrayWidth - 2][m_FrequencyTestIDIndex] = m_PAGainModelIterator->second - (float)ScalarSourcePARelativeGainTolerance;  // x-axis frequency
						   StageArray[gPlotArrayWidth - 1][m_FrequencyTestIDIndex] = m_PAGainModelIterator->second + (float)ScalarSourcePARelativeGainTolerance;  // x-axis frequency
							}
						} // End for (DLogIndex
					   
					 // Check for reset until generic datalogger or system throws an exception
					 if (tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception();

				  } // End for (PAGainDigipotCode

					// Store coefficients
				  for (PortIndex = 0, iPortsIterator = iPorts.Begin(); PortIndex < numPorts; PortIndex++, iPortsIterator++) {
					 pRF32CalObj->Set(RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN,
									  (RFModuleS)Modules[PortIndex],
									  (RFBrickS)Bricks[PortIndex],
									  FloatS(Levels[levelIndex]),
									  m_FrequencyFloatM[SITE_1],
									  PARelativeGains[SITE_1][PortIndex]);
				  }
				  pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of PA codes

			   } // End for (FrequencyIndex
			   pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of frequencies

			} // End while(!lastCalibrationPassCompleted

		 } // for( levelIndex

		 if (IsDDC) 
			{
				//START DownConvert_Disconnect Stage 5 *********************************************** DDC
				DownConvert_Disconnect();
				//END DownConvert_Disconnect Stage 5 *********************************************** DDC
			}

			RF.Terminate(SourcePorts);
		 RF.Terminate(msrPorts);

	  } // End for (PortFrequencyStructurelistIterator

   } // End for(FrequencyRestrictionIndex
	 
   // plot
   if (EnableSingleStagePlot) 
	{
		PlotFileName = "Stage5Array_GenOpt" + m_GeneratorOption + "_" + PlotFileNameSuffix;
	  PlotFloatS2DArray(StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
						   PlotFileName,							// plotFileName,
						   GetExternalName() + m_PlotTitleString,   // plotTitle,
						   StringS("Frequency(Hz)"),			// XLabel,
						   StringS("Gain Cal Factors(dB)"), 	// YLabel,
						   StringS("Tester,Time&Date"), 		// Series Description
						   StringS("P"),						// SeriesPrefix,
						   true, 0, PlotGeneratorNumberStringArray);		// ShowGrid, LinesPointsStyle 
		// Statistic
		//		if(useDebugFreq==true)
		//			StatisticsOfFloatS2DArray( StageArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
   } // end if( EnablePlot...
   SaveStartTime = TIME.GetTimer();
	pRF32CalObj->Save(); 
   SaveStopTime = TIME.GetTimer();
	m_Stage5SaveExecutionTime = SaveStopTime - SaveStartTime;
}


FloatM1D RF32CalScalarSourceUsingDownConverter::Stage4ScalarSourceMeasureReferencePathPower(RFSetupModeS RFSetup, PinML& sourcePorts, PinML& SourcePlusAnyAdjacentPorts, PinML& measurePorts, 
																							RFSrcPathS ReferencePath, UnsignedS& GeneratorIndex, 
																							int AdjacentPortModuleState, RF_CAL_FREQUENCY_RESTRICTION frequencyRestriction, bool IsDDC, int& rdgIndex, int DDCMode, 
																							ArrayOfFloatM1D& PowersArray) 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::Stage4ScalarSourceMeasureReferencePathPower( " << RFSetup << ", " << sourcePorts << ", " << SourcePlusAnyAdjacentPorts << ", " << measurePorts << ", " << ReferencePath << ", " << GeneratorIndex	<<	",	"	<<	AdjacentPortModuleState	<<	",	"	<<	frequencyRestriction	<<	",	"	<<	IsDDC	<<	",	"	<<	rdgIndex	<<	",	"	<<	DDCMode	<<	",	"	<<	PowersArray	<<	")"	<<	endl;

	FloatM1D MeasuredPathPower;
	RFGeneratorM1D GeneratorsUnderCal;
	RFGeneratorM1D GeneratorsConnectedButOff;
	IntS numPorts = sourcePorts.GetNumPins();
	StringS commentString;
	StringS digitizerString;
	StringS ReferencePathString;
	int DLogIndex;
	int testID = 1000;  		   
	float upperMeasuredPowerLimit;
	BoolM1D IsSysCoaxM1D;
	utl_IPinML internalDigPins;
	utl_IPinMLIter iDigPinIter;
	PinML digPins;
	BoolS IsSysCoax;
	StringS coaxS;
	int PathInt;
	IntS PathIntS;

	// Calculate parameters
   if (frequencyRestriction == RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ) 
   {
	  m_AutoLoadBoardOrCouplerGain = GetIncidentCouplerNominalGain();
	  switch (ReferencePath) 
	  {
		case RF_SRC_PATH_1:
			m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU; // Receive Path 10  20120309 cjb Changed to be consistent with other stages and tha Source Level Model
			break;
		case RF_SRC_PATH_4:
		 m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_THRU; // Receive Path 10
			break;
		case RF_SRC_PATH_11:
		 m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_GAIN; // Receive Path 9
			break;
		case RF_SRC_PATH_12:
		 m_ReceivePath = RF_RCV_PATH_INC_6DB_GAIN_GAIN; // Receive Path 9
			break;
		default:
		 m_ReceivePath = RF_RCV_PATH_INC_6DB_THRU_THRU; // Receive Path 11
			break;
		}
	}
   else 
   { // FrequencyRestriction == RF_CAL_FREQUENCY_LESS_THAN_100MHZ
	  m_AutoLoadBoardOrCouplerGain = 0.0;  // RF_AUTOCAL_THRU
	  m_AutoLoadBoardOrCouplerGain = -10.0;  // RF_AUTOCAL_THRU_10DB
	  switch (ReferencePath) {
		case RF_SRC_PATH_1:
			m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; //Receive Path 4
			break;
		case RF_SRC_PATH_4:
			m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; //Receive Path 4
			break;
		case RF_SRC_PATH_11:
			m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; //Receive Path 4
			break;
		case RF_SRC_PATH_12:
			m_ReceivePath = RF_RCV_PATH_0DB_GAIN_THRU_THRU; //Receive Path 3
			break;
		default:
			m_ReceivePath = RF_RCV_PATH_0DB_THRU_THRU_THRU; //Receive Path 4
			break;
		}
	}
	m_GeneratorLevel = GetGenLevelForDigitizer(ReferencePath, RF_CALIBRATION_STAGE_4);
	m_RefSrcPathNominalGain = GetSourcePathNominalGain(ReferencePath, RFSetup);
	m_RefSrcPathNominalOutputPower = m_RefSrcPathNominalGain + m_GeneratorLevel;
	m_ReceivePathNominalGain = GetMeasurePathNominalGain(m_ReceivePath);
	m_RefPathNominalMeasuredPower = m_RefSrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;

   if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalGain:" << m_RefSrcPathNominalGain << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_RefSrcPathNominalOutputPower:" << m_RefSrcPathNominalOutputPower << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_RefPathNominalMeasuredPower:" << m_RefPathNominalMeasuredPower << endl;

	FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePlusAnyAdjacentPorts, m_GeneratorLevel);
	FloatM1D genFreqM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), m_FrequencyFloatM);
	FloatM1D offLevelM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), -119.0);
   if (RFSetup == RF_SOURCE_CW) 
   { // Cal the generator selected by GeneratorOption
	  if (DDCMode == DDC_MEAS_LOOP_MODE) RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ReferencePath, genLevelM1D, genFreqM1D);
	  GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts);
   } 
   else if (GeneratorIndex == 1) 
   { // Cal the generator that produces RF_TONE_1
	  if (DDCMode == DDC_MEAS_LOOP_MODE) RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ReferencePath, genLevelM1D, genFreqM1D,  offLevelM1D, genFreqM1D);
	  GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
	  GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
   } 
   else 
   { // Cal the generator that produces RF_TONE_2
	  if (DDCMode == DDC_MEAS_LOOP_MODE) RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ReferencePath, offLevelM1D, genFreqM1D, genLevelM1D, genFreqM1D);
	  GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
	  GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
   }
//	ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
   if (TaskTrace) cout << "\t GeneratorsUnderCal=" << GeneratorsUnderCal << endl;
   if (TaskTrace) cout << "\t GeneratorsConnectedButOff=" << GeneratorsConnectedButOff << endl;


   if (DDCMode == DDC_MEAS_LOOP_MODE) 
   {
	  if (RFDumpTrace) for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick) RFDIAG.Dump(brick);


	  if (IsDDC) 
	  {
		 if (TaskTrace) cout << "RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x0));" << endl;
		 RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x0));
		 if (m_FirstMeasure) 
		 {
			TIME.Wait(10.0 * SourceDelay);
				m_FirstMeasure = false;
			}
			//START DownConverter Trigger Stage 4 *************************** DDC
			FloatS Stage4DigPotRefSrcLevelSettlingTime = SourceDelay; //0.0020; 
			FloatS Stage4DigPotRefSrcLevel = m_RefSrcPathNominalOutputPower;
		 DownConvert_ScalarTrigger(Stage4DigPotRefSrcLevel, Stage4DigPotRefSrcLevelSettlingTime, m_FrequencyFloatS, m_ReceivePath);
			// MeasuredPathPower return value is not defined and can not be used
		 if (TaskTrace) cout << "\t rdgIndex=" << rdgIndex << endl;
			rdgIndex++;
			//END DownConverter Trigger Stage 4 *************************** DDC
		}
	  else 
	  { // Not DDC

			// Measure the "reference" power
		 if (TaskTrace) cout << "RFDIAG.SetMeasureUser(" << measurePorts << "," << m_ReceivePath << "," << m_RFMeasureMode << "," << m_RefSrcPathNominalOutputPower << "," << m_FrequencyFloatS << ", 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);" << endl;
			RFDIAG.SetMeasureUser(measurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);

		 if (TaskTrace) cout << "RFDIAG.SetPortOutputDSA(" << sourcePorts << "," <<  UnsignedM1D(numPorts, 0x0) << ");" << endl;
						RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x0));

		 if (TaskTrace) cout << "RF.SetDigitizer(" << measurePorts << ",4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;
		 RF.SetDigitizer(measurePorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
			RF.Prepare();
		 if (m_FirstMeasure) {
			TIME.Wait(10.0 * SourceDelay);
			m_FirstMeasure = false;
		 }
		 TIME.Wait(SourceDelay);
		 RFDIAG.StartMeasure(measurePorts);

		 if (TaskTrace) cout << "RFDIAG.ReadPower(measurePorts, MeasuredPathPower, FloatM1D(numPorts, m_RefPathNominalMeasuredPower));" << endl;

		 if (RFDumpTrace) for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick) RFDIAG.Dump(brick);




			RFDIAG.ReadPower(measurePorts, MeasuredPathPower, FloatM1D(numPorts, m_RefPathNominalMeasuredPower)); 
		 PowersArray[rdgIndex] = MeasuredPathPower;
		 if (TaskTrace) cout << "\t MeasuredPathPower=" << MeasuredPathPower << endl;
		 if (TaskTrace) cout << "\t rdgIndex=" << rdgIndex << endl;
			rdgIndex++;
		}
	}
   else 
   { // it is DDC_MEAS_PROCESS_MODE

		//START Use DDC readings Stage 4 ****************************************** DDC
	  MeasuredPathPower = PowersArray[rdgIndex];
		rdgIndex++;
		//END Use DDC readings Stage 4 ****************************************** DDC

		m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
		m_ReferencePathTestIDIndex = GetPathTestIDIndex(ReferencePath);
		m_ChildPathTestIDIndex = 0;
		digPins = RFDIAG.GetDIGPins(measurePorts);
		IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(measurePorts);
		internalDigPins = UTL_GetInternalPinML(digPins);
	  for (DLogIndex = 0, iDigPinIter = internalDigPins.Begin(); DLogIndex < numPorts; DLogIndex++, iDigPinIter++) 
		{
			UnsignedS slot = (*iDigPinIter).GetBoardSlot();
			UnsignedS channel = (*iDigPinIter).GetBoardChannel();
			IsSysCoax = IsSysCoaxM1D[SITE_1][DLogIndex];
			coaxS = IsSysCoax ? "SysCoax" : "UsrCoax";
		 IO.Print(digitizerString, "Slot%iCh%i%s", slot, channel, coaxS);
			m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
			m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
			ReferencePathString = ReferencePath.GetText();
			PathInt = (int)ReferencePath;
			PathIntS = PathInt;
		 if (RFSetup == RF_SOURCE_CW) 
			{
				IO.Print(commentString, "CalStg4 RefPth%dPwr	 %4.0fMHz G%i ALB%s %s AdjPrtMod%s Dig%s", 
						 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString);
			}
			else
			{
				m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
				IO.Print(commentString, "CalStg4 RefPth%dPwr	 %4.0fMHz G%i ALB%s %s AdjPrtMod%s Dig%s OffG%i", 
						 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString, m_GeneratorConnectedButOffNumbers);
			}
			// Determine upper limit
		 if ((m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance) > ScalarSourceMaximumDigitizerMeasuredPower) {
				 upperMeasuredPowerLimit = ScalarSourceMaximumDigitizerMeasuredPower;
			 }
			 else
			 {
				 upperMeasuredPowerLimit = (m_RefPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance);
			 }
			 m_BrickTestIDIndex = (IntS(GetChanFromPinM(sourcePorts[DLogIndex])) % 2);
			 testID = GetStage2TestID();
			 DcvDlogControl::SetStdfEnable(StdfEnableRefMeas);
		 DLogsPassed &= pDatalogger->DLog(testID, sourcePorts[DLogIndex], MeasuredPathPower[SITE_1][DLogIndex],
											  m_RefPathNominalMeasuredPower, 
											  m_RefPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
											  upperMeasuredPowerLimit, 
											  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
			 DcvDlogControl::SetStdfEnable(true);
		}
	} // if( DDCMode==DDC_MEAS_LOOP_MODE ) else // it is DDC_MEAS_PROCESS_MODE
	return MeasuredPathPower;
}

void RF32CalScalarSourceUsingDownConverter::Stage4ScalarSourceCharacterizeChildPath(RFSetupModeS RFSetup, PinML& sourcePorts, PinML& SourcePlusAnyAdjacentPorts, PinML& measurePorts, 
																					RFSrcPathS ChildPath, RFSrcPathS ReferencePath, UnsignedS& GeneratorIndex, 
																					FloatM1D& MeasuredReferencePathPower, int AdjacentPortModuleState, bool IsDDC, int& rdgIndex, int DDCMode,
																					ArrayOfFloatM1D& PowersArray)
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::Stage4ScalarSourceCharacterizeChildPath( " << RFSetup << ", " << sourcePorts << ", " << SourcePlusAnyAdjacentPorts << ", " << measurePorts << ", " << ChildPath << " , " << ReferencePath	<<	",	"	<<	GeneratorIndex	<<	",	"	<<	MeasuredReferencePathPower	<<	",	"	<<	AdjacentPortModuleState	<<	",	"	<<	IsDDC	<<	",	"	<<	rdgIndex	<<	",	"	<<	DDCMode	<<	",	"	<<		PowersArray	<<	")"	<<	endl;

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
//OLD    //vector <double> calFactor;
	utl_IPinML iSourcePorts;
	utl_IPinMLIter iSourcePortsIterator;
	float upperMeasuredPowerLimit;
	BoolM1D IsSysCoaxM1D;
	utl_IPinML internalDigPins;
	utl_IPinMLIter iDigPinIter;
	PinML digPins;
	BoolS IsSysCoax;
	StringS coaxS;
	int PathInt;
	IntS PathIntS;

	FloatM1D genLevelM1D = GetGenLevelByPortModType( SourcePlusAnyAdjacentPorts, m_GeneratorLevel);
	FloatM1D genFreqM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), m_FrequencyFloatM);
	FloatM1D offLevelM1D( SourcePlusAnyAdjacentPorts.GetNumPins(), -119.0);
	m_SecondarySrcPathNominalOutputPower = m_RefSrcPathNominalGain + ChildPathNominalGainRelativeToParentPath[ChildPath] + m_GeneratorLevel;
   if (RFSetup == RF_SOURCE_CW) 
	{ // Cal the generator selected by GeneratorOption
	  if (DDCMode == DDC_MEAS_LOOP_MODE) RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ChildPath, genLevelM1D, genFreqM1D);
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts);
		RFSourceSetup = RF_SOURCE_SETUP_CW;
	}
   else if (GeneratorIndex == 1) 
	{ // Cal the generator that produces RF_TONE_1
	  if (DDCMode == DDC_MEAS_LOOP_MODE) RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ChildPath, genLevelM1D, genFreqM1D, offLevelM1D, genFreqM1D);
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
		GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
		RFSourceSetup = RF_SOURCE_SETUP_2TONE;
	}
	else
	{ // Cal the generator that produces RF_TONE_2
	  if (DDCMode == DDC_MEAS_LOOP_MODE) RFDIAG.SetSource(SourcePlusAnyAdjacentPorts, ChildPath, offLevelM1D, genFreqM1D, genLevelM1D, genFreqM1D);
		GeneratorsUnderCal = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_2);
		GeneratorsConnectedButOff = RFDIAG.GetGeneratorID(sourcePorts, RF_TONE_1);
		RFSourceSetup = RF_SOURCE_SETUP_2TONE;
	}
//	ScaSrcSetMuxOutputDSAsTo0(numPorts); // cjb 20120406 For debug only
	m_SecondaryPathNominalMeasuredPower = m_SecondarySrcPathNominalOutputPower + m_AutoLoadBoardOrCouplerGain + m_ReceivePathNominalGain;

   if (PrintDevelopmentEngineeringData) cout << "\t m_GeneratorLevel:" << m_GeneratorLevel << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_SecondarySrcPathNominalOutputPower:" << m_SecondarySrcPathNominalOutputPower << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_AutoLoadBoardOrCouplerGain:" << m_AutoLoadBoardOrCouplerGain << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePath:" + m_ReceivePath << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_ReceivePathNominalGain:" << m_ReceivePathNominalGain << endl;
   if (PrintDevelopmentEngineeringData) cout << "\t m_SecondaryPathNominalMeasuredPower:" << m_SecondaryPathNominalMeasuredPower << endl;

   if (DDCMode == DDC_MEAS_LOOP_MODE) 
   {
	  // expect m_RefSrcPathNominalOutputPower to measure the parent and child under identical conditions
	  if (ChildPath != RF_SRC_PATH_1) 
	  {
		 if (RFDumpTrace) {
			for (UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum) RFDIAG.Dump(brickNum);
		 }

		 if (IsDDC) 
		 {
			if (TaskTrace) cout << "RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x0));" << endl;
				RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x0));

				//START DownConverter Trigger Stage 4 *************************** DDC
				FloatS DigPotChildSrcLevelSettlingTime = SourceDelay; //0.0020; 
				FloatS Stage4DigPotChildSrcLevel = m_RefSrcPathNominalOutputPower;
			DownConvert_ScalarTrigger(Stage4DigPotChildSrcLevel, DigPotChildSrcLevelSettlingTime, m_FrequencyFloatS, m_ReceivePath);
				// MeasuredPathPower return value is not defined and can not be used
			if (TaskTrace) cout << "\t rdgIndex=" << rdgIndex << endl;
				rdgIndex++;
				//END DownConverter Trigger Stage 4 *************************** DDC
			}
		 else 
		 { // Not DDC
				RFDIAG.SetMeasureUser(measurePorts, m_ReceivePath, m_RFMeasureMode, m_RefSrcPathNominalOutputPower, m_FrequencyFloatS, 1.101e6, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);
								RFDIAG.SetPortOutputDSA(sourcePorts, UnsignedM1D(numPorts, 0x00));
			RF.SetDigitizer(measurePorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
				RF.Prepare();
			TIME.Wait(SourceDelay);
				RFDIAG.StartMeasure(measurePorts);
				RFDIAG.ReadPower(measurePorts, MeasuredChildPathPower, FloatM1D(numPorts, m_SecondaryPathNominalMeasuredPower));
			PowersArray[rdgIndex] = MeasuredChildPathPower;
			if (TaskTrace) cout << "\t MeasuredChildPathPower=" << MeasuredChildPathPower << endl;
			if (TaskTrace) cout << "\t rdgIndex=" << rdgIndex << endl;
				rdgIndex++;
			}
		}
		else
		{
			// If the Child Path is RF_SRC_PATH_1, (the reference Path is also RF_SRC_PATH_1) cause the cal factor to be set to 0.0 dB.  This supports a simpler driver algorithm.
			// MeasuredChildPathPower = MeasuredReferencePathPower;
		}

	}
   else 
   { // DDC_MEAS_PROCESS_MODE
	  // expect m_RefSrcPathNominalOutputPower to measure the parent and child under identical conditions
	  if (ChildPath != RF_SRC_PATH_1) 
		{
			//START Use DDC readings Stage 4 ****************************************** DDC
		 MeasuredChildPathPower = PowersArray[rdgIndex];
			rdgIndex++;
			//END Use DDC readings Stage 4 ****************************************** DDC
		}
		else
		{
			// If the Child Path is RF_SRC_PATH_1, (the reference Path is also RF_SRC_PATH_1) cause the cal factor to be set to 0.0 dB.  This supports a simpler driver algorithm.
			MeasuredChildPathPower = MeasuredReferencePathPower;
		}

		// DLog MeasuredChildPathPower
		m_ChildPathTestIDIndex = GetPathTestIDIndex(ChildPath);
		m_TestedQuantityTestIDIndex = RF_CAL_TEST_POWER;
		digPins = RFDIAG.GetDIGPins(measurePorts);
		IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(measurePorts);
		internalDigPins = UTL_GetInternalPinML(digPins);
	  for (DLogIndex = 0, iDigPinIter = internalDigPins.Begin(); DLogIndex < numPorts; DLogIndex++, iDigPinIter++) {
		 UnsignedS slot = (*iDigPinIter).GetBoardSlot();
		 UnsignedS channel = (*iDigPinIter).GetBoardChannel();
		 IsSysCoax = IsSysCoaxM1D[SITE_1][DLogIndex];
		 coaxS = IsSysCoax ? "SysCoax" : "UsrCoax";
		 IO.Print(digitizerString, "Slot%iCh%i%s", slot, channel, coaxS);
		 m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
		 m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
		 ReferencePathString = ReferencePath.GetText();
		 ChildPathString = ChildPath.GetText();
		 PathInt = (int)ChildPath;
		 PathIntS = PathInt;
		 if (RFSetup == RF_SOURCE_CW) 
			{
				IO.Print(commentString, "CalStg4 ChildPth%dPwr   %4.0fMHz G%i ALB%s %s AdjPrtMod%s Dig%s", 
						 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString);
			}
			else
			{
				m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
				IO.Print(commentString, "CalStg4 ChildPth%dPwr   %4.0fMHz G%i ALB%s %s AdjPrtMod%s Dig%s, OffG%i", 
						 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, digitizerString, m_GeneratorConnectedButOffNumbers);
			}
			ChildPathNominalOutputPowerRelativeToReferencePath = ChildPathNominalGainRelativeToParentPath[ChildPath];
			// Determine upper limit
			 if ((m_SecondaryPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance) > ScalarSourceMaximumDigitizerMeasuredPower)
			 {
				 upperMeasuredPowerLimit = ScalarSourceMaximumDigitizerMeasuredPower;
			 }
			 else
			 {
				 upperMeasuredPowerLimit = (m_SecondaryPathNominalMeasuredPower + (float)ScalarSourceMeasuredPathPowerTolerance);
			 }
			 m_BrickTestIDIndex = (IntS(GetChanFromPinM(sourcePorts[DLogIndex])) % 2);
			 testID = GetStage2TestID();
			 DcvDlogControl::SetStdfEnable(StdfEnableRefMeas);
		 DLogsPassed &= pDatalogger->DLog(testID, sourcePorts[DLogIndex], MeasuredChildPathPower[SITE_1][DLogIndex],
											  m_SecondaryPathNominalMeasuredPower, 
											  m_SecondaryPathNominalMeasuredPower - (float)ScalarSourceMeasuredPathPowerTolerance, 
											  upperMeasuredPowerLimit, 
											  DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
			 DcvDlogControl::SetStdfEnable(true);
		}
		ChildPathRelativeGains = MeasuredChildPathPower - MeasuredReferencePathPower;
		// DLog ChildPathRelativeGains
		m_TestedQuantityTestIDIndex = RF_CAL_TEST_GAIN;
	  for (DLogIndex = 0; DLogIndex < numPorts; DLogIndex++) 
		{
			digitizerString = m_Digitizers[DLogIndex].GetText();
			m_GeneratorUnderCalNumbers = GeneratorsUnderCal[SITE_1][DLogIndex];
			m_GeneratorTestIDIndex = m_GeneratorUnderCalNumbers - 1;
			ReferencePathString = ReferencePath.GetText();
			ChildPathString = ChildPath.GetText();
			PathInt = (int)ChildPath;
			PathIntS = PathInt;
		 if (RFSetup == RF_SOURCE_CW) 
			{
				IO.Print(commentString, "CalStg4 ChildPth%dRelGn %4.0fMHz G%i ALB%s %s AdjPrtMod%s", 
						 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText);
			}
			else
			{
				m_GeneratorConnectedButOffNumbers = GeneratorsConnectedButOff[SITE_1][DLogIndex];
				IO.Print(commentString, "CalStg4 ChildPth%dRelGn %4.0fMHz G%i ALB%s %s AdjPrtMod%s OffG%i", 
						 PathIntS, m_FrequencyFloatM / 1.0e6, m_GeneratorUnderCalNumbers, AutoLoadBoardModeText, m_setupModeString, m_AdjacentPortModuleStateText, m_GeneratorConnectedButOffNumbers);
			}
			ChildPathNominalOutputPowerRelativeToReferencePath = ChildPathNominalGainRelativeToParentPath[ChildPath];
			m_BrickTestIDIndex = (IntS(GetChanFromPinM(sourcePorts[DLogIndex])) % 2);
			testID = GetStage2TestID();
		 DLogsPassed &= pDatalogger->DLog(testID, sourcePorts[DLogIndex], ChildPathRelativeGains[SITE_1][DLogIndex],
											  ChildPathNominalOutputPowerRelativeToReferencePath, 
											  ChildPathNominalOutputPowerRelativeToReferencePath - (float)ScalarSourceChildPathPowerRelativeToRefTolerance, 
											  ChildPathNominalOutputPowerRelativeToReferencePath + (float)ScalarSourceChildPathPowerRelativeToRefTolerance, 
											  DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
			// collect the plot data
		 if (
			  (EnableSingleStagePlot) &&
			 (((PlotPath == 2) && (ChildPath == RF_SRC_PATH_2)) ||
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
			int dlogPortNum = GetChanFromPinM(sourcePorts[DLogIndex]); if (dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
				PlotGeneratorNumberStringArray[dlogPortNum] = " Gen" + m_GeneratorUnderCalNumbers.GetText();
				// The array has 8000 possible mHzindexes so there will be a place for each possible frequency
				StageArray[0][m_FrequencyTestIDIndex]   			  = m_FrequencyFloatM[SITE_1];  // x-axis frequency
				StageArray[dlogPortNum][m_FrequencyTestIDIndex] 	  = ChildPathRelativeGains[SITE_1][DLogIndex];  	   // y-axis dig power factor
			StageArray[gPlotArrayWidth - 2][m_FrequencyTestIDIndex] = ChildPathNominalOutputPowerRelativeToReferencePath - (float)ScalarSourceChildPathPowerRelativeToRefTolerance;  // x-axis frequency
			StageArray[gPlotArrayWidth - 1][m_FrequencyTestIDIndex] = ChildPathNominalOutputPowerRelativeToReferencePath + (float)ScalarSourceChildPathPowerRelativeToRefTolerance;  // x-axis frequency
			}
		}
		pRF32CalObj->Set(RF32_SCALAR_SOURCE_PA_INPUT_CIRCUIT_PATH_RELATIVE_GAIN, sourcePorts, ChildPath, FloatM1D(numPorts, m_FrequencyFloatM), RFSourceSetup, GeneratorsUnderCal, 
						 (RF_ADJACENT_PORT_MODULE)AdjacentPortModuleState, ChildPathRelativeGains);
	} // if( DDCMode==DDC_MEAS_LOOP_MODE ) else DDC_MEAS_PROCESS_MODE
}

float RF32CalScalarSourceUsingDownConverter::GetGenLevelForPowerMeterAndSrcPath1(RFSetupModeS RFSetup)
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetGenLevelForPowerMeterAndSrcPath1()" << endl;

	float GenLevelAt1GHz;
	float GenLevelAt6GHz;
   if (RFSetup == RF_SOURCE_CW) 
	{
		GenLevelAt1GHz = -25.000; //dBm
		GenLevelAt6GHz = -14.00;  //dBm
	}
	else
	{ // RFSetup == RF_SOURCE_2TONE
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



FloatM1D RF32CalScalarSourceUsingDownConverter::GetStg5GenLevel(PinML& srcPorts, FloatS& level, FloatS& freq)  
{
   if (TaskTrace) cout << "RF32CalScalarSourceUsingDownConverter::GetStg5GenLevel( " << srcPorts << ", " << level << ", " << freq << " );" << endl;

   int numSrcPorts = srcPorts.GetNumPins();
   if (TaskTrace)  cout << "numSrcPorts=" << numSrcPorts << endl; 

   int numGens = RFDIAG.GetNumGenerators() - ( RFDIAG.IsLoGeneratorPresent() ? 1 : 0 ); // when numGens==1 and config has 2bricks there is 1Gen 1LO
   if (TaskTrace)  cout << "numGens=" << numGens << endl; 

   ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   // determine the generator level needed to acheive the desired level based on the stage 1 calfactor
   // Note: When there are 2bricks and 1Gen ( ie...numGens=1 ) then for even ports get calfactor for gen1 else gen2
   ////////////////////////////////////////////////////////////////////////////////////////////////////////////////

   // loop through ports and assign return values with the calfactor for the brick
   FloatM1D calFactorsM1D( numSrcPorts, 0);
   for( int portIndex = 0; portIndex < numSrcPorts; ++portIndex)
   {
	   FloatM calFactorM;

	   // determine cal factor based on odd and even port
	   int chanNum = IntS( GetChanFromPinM( srcPorts[portIndex]) );
	   if( ((chanNum % 2) == 0) ) // debug
	   {
		   if( DCVTrace) cout << "Even" << endl;
		   double* cfEven = pRF32CalObj->Get( RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, /*port*/2, /*mode*/0, /*generator*/(numGens==1?1:2), /*adjacent*/0, 0, 0, 0, 0, freq);
		   calFactorM = cfEven[0]; 
	   }
	   else
	   {
		   if( DCVTrace) cout << "Odd" << endl;
		   double* cfOdd = pRF32CalObj->Get( RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, /*port*/1, /*mode*/0, /*generator*/1, /*adjacent*/0, 0, 0, 0, 0, freq);
		   calFactorM = cfOdd[0];
	   }

	   calFactorsM1D.SetValue( portIndex, calFactorM);
   }

   // Apply Stage1 Calfactor
   FloatM1D genLevelsM1D(numSrcPorts, FloatM(level));
   genLevelsM1D -= calFactorsM1D;

   if (TaskTrace) cout << "\t SrcLevel=" << level << ", freq=" <<  freq << ", CalFactor=" << calFactorsM1D << ", GenLevel=" << genLevelsM1D << endl;

   return( genLevelsM1D);
}


float RF32CalScalarSourceUsingDownConverter::GetGenLevelForDigitizer(RFSrcPathS Path, RF_CALIBRATION_STAGE Stage)
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetGenLevelForDigitizer()" << endl;

	float GenLevelEndPoint0DirectPath1 = -46.5; 
	float GenLevelEndPoint1DirectPath1 = -40.0; 
	float GenLevelEndPoint2DirectPath1 = -39.5; 
	float GenLevelEndPoint3DirectPath1 = -10.0; //dBm 20120423 cjb
	float GenLevelEndPoint0CouplerPath1 = -24.5; //dBm 20120417 cjb
	float GenLevelEndPoint1CouplerPath1 = -34.0; //dBm 20120423 cjb
	float GenLevelEndPoint2CouplerPath1 = -37.5; //dBm 20120423 cjb
	float GenLevelEndPoint3CouplerPath1 = -10.5;  //dBm 20120423 cjb
	float GenLevelEndPoint0DirectPath4 = -31.0; 
	float GenLevelEndPoint1DirectPath4 = -31.0; 
	float GenLevelEndPoint0CouplerPath4 = -6.0; 
	float GenLevelEndPoint1CouplerPath4 = -16.0;
	float GenLevelEndPoint2CouplerPath4 = -20.0;
	float GenLevelEndPoint3CouplerPath4 = 4.0;  
	float GenLevelEndPoint0DirectPath12 = -27.0; //dBm 20120417 cjb
	float GenLevelEndPoint1DirectPath12 = -26.0; //dBm 20120430 cjb
	float GenLevelEndPoint0CouplerPath12 = -9.5; //dBm 20120417 cjb
	float GenLevelEndPoint1CouplerPath12 = -17.5; //dBm 20120417 cjb
	float GenLevelEndPoint2CouplerPath12 = -21.5; //dBm 20120417 cjb
	float GenLevelEndPoint3CouplerPath12 = 2.5;  //dBm 20120423 cjb
	float FrequencyEndPoint0DirectPath1 = 1.0e7; 
	float FrequencyEndPoint1DirectPath1 = 7.0e8; 
	float FrequencyEndPoint2DirectPath1 = 1.8e9; 
	float FrequencyEndPoint3DirectPath1 = 6.0e9; 
	float FrequencyEndPoint4DirectPath1 = 8.0e9; 
	float FrequencyEndPoint0CouplerPath1 = 1.0e8; 
	float FrequencyEndPoint1CouplerPath1 = 7.0e8; 
	float FrequencyEndPoint2CouplerPath1 = 1.8e9; 
	float FrequencyEndPoint3CouplerPath1 = 6.0e9;  
	float FrequencyEndPoint4CouplerPath1 = 8.0e9;  
	float FrequencyEndPoint0DirectPaths4And12 = 1.0e7; 
	float FrequencyEndPoint1DirectPaths4And12 = 1.0e8; 
	float FrequencyEndPoint0CouplerPaths4And12 = 1.0e8; 
	float FrequencyEndPoint1CouplerPaths4And12 = 7.0e8; 
	float FrequencyEndPoint2CouplerPaths4And12 = 1.8e9; 
	float FrequencyEndPoint3CouplerPaths4And12 = 6.0e9;  
	float FrequencyEndPoint4CouplerPaths4And12 = 8.0e9;  
	float Frequency1;
	float Level1;
	float Frequency2;
	float Level2;
	float inputOffset;
	float inputSpan;
	float outputOffset;
	float outputSpan;

   // Set the constants for the frequency range and Path under characterization
   switch (Path) 
	{
	case RF_SRC_PATH_1:
	  if (Stage == RF_CALIBRATION_STAGE_3) 
	  { // -10 dB pad used for all frequencies
		 if (((float)m_FrequencyFloatM[SITE_1]) < 7.0e8) 
		 {
				Frequency1 = FrequencyEndPoint0DirectPath1;
				Level1 = GenLevelEndPoint0DirectPath1;
				Frequency2 = FrequencyEndPoint1DirectPath1;
				Level2 = GenLevelEndPoint1DirectPath1;
			}
		 else if (((float)m_FrequencyFloatM[SITE_1]) < 1.8e9) 
		 {
				Frequency1 = FrequencyEndPoint1DirectPath1;
				Level1 = GenLevelEndPoint1DirectPath1;
				Frequency2 = FrequencyEndPoint2DirectPath1;
				Level2 = GenLevelEndPoint2DirectPath1;
			}
		 else if (((float)m_FrequencyFloatM[SITE_1]) < 6.0e9) 
		 {
				Frequency1 = FrequencyEndPoint2DirectPath1;
				Level1 = GenLevelEndPoint2DirectPath1;
				Frequency2 = FrequencyEndPoint3DirectPath1;
				Level2 = GenLevelEndPoint3DirectPath1;
			}
		 else 
		 {
				Frequency1 = FrequencyEndPoint3DirectPath1;
				Level1 = GenLevelEndPoint3DirectPath1;
				Frequency2 = FrequencyEndPoint4DirectPath1;
				Level2 = GenLevelEndPoint3DirectPath1;
			}
		}
	  else 
	  { // Coupler used above 100 MHz
		 if (((float)m_FrequencyFloatM[SITE_1]) < 1.0e8)
		 {
				Frequency1 = FrequencyEndPoint0DirectPath1;
				Level1 = GenLevelEndPoint0DirectPath1;
				Frequency2 = FrequencyEndPoint1DirectPath1;
				Level2 = GenLevelEndPoint1DirectPath1;
			}
		 else if (((float)m_FrequencyFloatM[SITE_1]) < 7.0e8) 
		 {
				Frequency1 = FrequencyEndPoint0CouplerPath1;
				Level1 = GenLevelEndPoint0CouplerPath1;
				Frequency2 = FrequencyEndPoint1CouplerPath1;
				Level2 = GenLevelEndPoint1CouplerPath1;
			}
		 else if (((float)m_FrequencyFloatM[SITE_1]) < 1.8e9) 
		 {
				Frequency1 = FrequencyEndPoint1CouplerPath1;
				Level1 = GenLevelEndPoint1CouplerPath1;
				Frequency2 = FrequencyEndPoint2CouplerPath1;
				Level2 = GenLevelEndPoint2CouplerPath1;
			}
		 else if (((float)m_FrequencyFloatM[SITE_1]) < 6.0e9) 
		 {
				Frequency1 = FrequencyEndPoint2CouplerPath1;
				Level1 = GenLevelEndPoint2CouplerPath1;
				Frequency2 = FrequencyEndPoint3CouplerPath1;
				Level2 = GenLevelEndPoint3CouplerPath1;
			}
		 else 
		 {
				Frequency1 = FrequencyEndPoint3CouplerPath1;
				Level1 = GenLevelEndPoint3CouplerPath1;
				Frequency2 = FrequencyEndPoint4CouplerPath1;
				Level2 = GenLevelEndPoint3CouplerPath1;
			}
		}
		break;
	case RF_SRC_PATH_4:
	  if (((float)m_FrequencyFloatM[SITE_1]) < 1.0e8) 
	  {
			Frequency1 = FrequencyEndPoint0DirectPaths4And12;
			Level1 = GenLevelEndPoint0DirectPath4;
			Frequency2 = FrequencyEndPoint1DirectPaths4And12;
			Level2 = GenLevelEndPoint1DirectPath4;
		}
	  else if (((float)m_FrequencyFloatM[SITE_1]) < 7.0e8) 
	  {
			Frequency1 = FrequencyEndPoint0CouplerPaths4And12;
			Level1 = GenLevelEndPoint0CouplerPath4;
			Frequency2 = FrequencyEndPoint1CouplerPaths4And12;
			Level2 = GenLevelEndPoint1CouplerPath4;
		}
	  else if (((float)m_FrequencyFloatM[SITE_1]) < 1.8e9) 
	  {
			Frequency1 = FrequencyEndPoint1CouplerPaths4And12;
			Level1 = GenLevelEndPoint1CouplerPath4;
			Frequency2 = FrequencyEndPoint2CouplerPaths4And12;
			Level2 = GenLevelEndPoint2CouplerPath4;
		}
	  else if (((float)m_FrequencyFloatM[SITE_1]) < 6.0e9) 
	  {
			Frequency1 = FrequencyEndPoint2CouplerPaths4And12;
			Level1 = GenLevelEndPoint2CouplerPath4;
			Frequency2 = FrequencyEndPoint3CouplerPaths4And12;
			Level2 = GenLevelEndPoint3CouplerPath4;
		}
	  else 
	  {
			Frequency1 = FrequencyEndPoint3CouplerPaths4And12;
			Level1 = GenLevelEndPoint3CouplerPath4;
			Frequency2 = FrequencyEndPoint4CouplerPaths4And12;
			Level2 = GenLevelEndPoint3CouplerPath4;
		}
		break;
	case RF_SRC_PATH_12:
	  if (((float)m_FrequencyFloatM[SITE_1]) < 1.0e8) 
	  {
			Frequency1 = FrequencyEndPoint0DirectPaths4And12;
			Level1 = GenLevelEndPoint0DirectPath12;
			Frequency2 = FrequencyEndPoint1DirectPaths4And12;
			Level2 = GenLevelEndPoint1DirectPath12;
		}
	  else if (((float)m_FrequencyFloatM[SITE_1]) < 7.0e8) 
	  {
			Frequency1 = FrequencyEndPoint0CouplerPaths4And12;
			Level1 = GenLevelEndPoint0CouplerPath12;
			Frequency2 = FrequencyEndPoint1CouplerPaths4And12;
			Level2 = GenLevelEndPoint1CouplerPath12;
		}
	  else if (((float)m_FrequencyFloatM[SITE_1]) < 1.8e9) 
	  {
			Frequency1 = FrequencyEndPoint1CouplerPaths4And12;
			Level1 = GenLevelEndPoint1CouplerPath12;
			Frequency2 = FrequencyEndPoint2CouplerPaths4And12;
			Level2 = GenLevelEndPoint2CouplerPath12;
		}
	  else if (((float)m_FrequencyFloatM[SITE_1]) < 6.0e9) 
	  {
			Frequency1 = FrequencyEndPoint2CouplerPaths4And12;
			Level1 = GenLevelEndPoint2CouplerPath12;
			Frequency2 = FrequencyEndPoint3CouplerPaths4And12;
			Level2 = GenLevelEndPoint3CouplerPath12;
		}
	  else 
	  {
			Frequency1 = FrequencyEndPoint3CouplerPaths4And12;
			Level1 = GenLevelEndPoint3CouplerPath12;
			Frequency2 = FrequencyEndPoint4CouplerPaths4And12;
			Level2 = GenLevelEndPoint3CouplerPath12;
		}
		break;
	default:
		cout << "Program error. RF32CalScalarSourceUsingDownConverter::GetGenLevelForDigitizer() called with invalid Path. Returning -2000.0 dBm." << endl;
		return -2000.0;
		break;
	}
	// Linear interpolation
	inputOffset = Frequency1;
	inputSpan = Frequency2 - Frequency1;
	outputOffset = Level1;
	outputSpan = Level2 - Level1;
	float GenLevel = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	return GenLevel;
}

float RF32CalScalarSourceUsingDownConverter::GetSourcePathNominalGain(RFSrcPathS Path, RFSetupModeS RFSetup)
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetSourcePathNominalGain()" << endl;

	// Modified empirically
	float path1GainAt1GHz;
	float path1GainAt6GHz;
	float path1GainAt8GHz;
	float path4GainAt1GHz;
	float path4GainAt6GHz;
	float path4GainAt8GHz;
	float path11GainAt1GHz;
	float path11GainAt6GHz;
	float path11GainAt8GHz;
	float path12GainAt1GHz;
	float path12GainAt6GHz;
	float path12GainAt8GHz;
	float inputOffset;
	float inputSpan;
   if (RFSetup == RF_SOURCE_CW) 
	{
		path1GainAt1GHz = 25.200; //dB
		path1GainAt6GHz = 6.4; //dB
		path1GainAt8GHz = -16.6; //dB 20120503
		path4GainAt1GHz = 9.2; //dB
		path4GainAt6GHz = -8.1; //dB
		path4GainAt8GHz = -30.9; //dB
		path11GainAt1GHz = 9.2; //dB
		path11GainAt6GHz = -8.1; //dB
		path11GainAt8GHz = -27.5; //dB
		path12GainAt1GHz = -6.8; //dB
		path12GainAt6GHz = -20.2; //dB
		path12GainAt8GHz = -40.9; //dB
	}
	else
	{ // RFSetup == RF_SOURCE_2TONE
		path1GainAt1GHz = 25.200; //dB
		path1GainAt6GHz = 6.4; //dB
		path1GainAt8GHz = -16.6; //dB //dB 20120503
		path4GainAt1GHz = 9.2; //dB
		path4GainAt6GHz = -8.1; //dB
		path4GainAt8GHz = -30.9; //dB
		path11GainAt1GHz = 9.2; //dB
		path11GainAt6GHz = -8.1; //dB
		path11GainAt8GHz = -27.5; //dB
		path12GainAt1GHz = -6.8; //dB
		path12GainAt6GHz = -20.2; //dB
		path12GainAt8GHz = -40.9; //dB
	}
	float outputOffset;
	float outputSpan;
	// Set the constants for the Path under characterization
   if (((float)m_FrequencyFloatM[SITE_1]) > 6.0e9) 
   { // >6 GHz
		inputOffset = 6.0e9;
		inputSpan = 2.0e9;
	  switch (Path) 
		{
			case RF_SRC_PATH_1:
				outputOffset = path1GainAt6GHz;
				outputSpan = path1GainAt8GHz - path1GainAt6GHz;
				break;
			case RF_SRC_PATH_4:
				outputOffset = path4GainAt6GHz;
				outputSpan = path4GainAt8GHz - path4GainAt6GHz;
				break;
			case RF_SRC_PATH_11:
				outputOffset = path11GainAt6GHz;
				outputSpan = path11GainAt8GHz - path11GainAt6GHz;
				break;
			case RF_SRC_PATH_12:
				outputOffset = path12GainAt6GHz;
				outputSpan = path12GainAt8GHz - path12GainAt6GHz;
				break;
			default:
				return -1000.0;
				break;
		}
	}
   else 
   { // 10 MHz to 6 GHz
		inputOffset = 1.0e9;
		inputSpan = 5.0e9;
	  switch (Path) 
		{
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
	}
	// Linear interpolation
	float NominalGain = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	return NominalGain;
}

float RF32CalScalarSourceUsingDownConverter::GetMeasurePathNominalGain(RFRcvPathS Path)
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetMeasurePathNominalGain()" << endl;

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

   if ((m_FrequencyFloatM < 1.0e9) && (m_FrequencyFloatM >= 1.0e8)) 
	{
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
   switch (Path) 
   {
	case RF_RCV_PATH_0DB_GAIN_THRU_THRU:
		outputOffset = path3GainAt1GHz;
		outputSpan = path3GainAt6GHz - path3GainAt1GHz;
		break;
	case RF_RCV_PATH_0DB_THRU_THRU_THRU:
		outputOffset = path4GainAt1GHz;
		outputSpan = path4GainAt6GHz - path4GainAt1GHz;
		break;
	case RF_RCV_PATH_12DB_THRU_THRU_THRU:
		outputOffset = path5GainAt1GHz;
		outputSpan = path5GainAt6GHz - path5GainAt1GHz;
		break;
	case RF_RCV_PATH_28DB_THRU_THRU_THRU:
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

float RF32CalScalarSourceUsingDownConverter::GetIncidentCouplerNominalGain()
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetIncidentCouplerNominalGain()" << endl;

	float incidentCouplerGainAt1GHz;
	float incidentCouplerGainAt6GHz;
	// Below constants have been empirically determined
   if (Is2ndGenBrick) 
	{
	   // 2nd generation brick design
		incidentCouplerGainAt1GHz = -27.6;
		incidentCouplerGainAt6GHz = -24.0;
	  if ((float)m_FrequencyFloatM[SITE_1] > 1.0e9) 
	  { // Added 2nd segment 20120315 cjb
			incidentCouplerGainAt6GHz = -31.0;
		}
	}
	else
	{
	   // 1st generation brick design
		incidentCouplerGainAt1GHz = -19.6;
		incidentCouplerGainAt6GHz = -16.0;
	  if ((float)m_FrequencyFloatM[SITE_1] > 1.0e9) 
	  { // Added 2nd segment 20120315 cjb
			incidentCouplerGainAt6GHz = -23.0;
		}
	}
	const float inputOffset = 1.0e9;
	const float inputSpan = 5.0e9;
	float outputOffset = incidentCouplerGainAt1GHz;
	float outputSpan = incidentCouplerGainAt6GHz - incidentCouplerGainAt1GHz;

	// Linear interpolation
	float NominalGain = outputOffset + ((((float)m_FrequencyFloatM[SITE_1]) - inputOffset) * (outputSpan / inputSpan));
	return NominalGain;
}

unsigned int RF32CalScalarSourceUsingDownConverter::GetPathTestIDIndex(RFSrcPathS SourcePath) 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetPathTestIDIndex()" << endl;

	int PathInt = (int)SourcePath;
   switch (PathInt) 
	{
	case 1:
		return 1;
		break;
	case 4:
		return 2;
		break;
	case 12:
		return 3;
		break;
	case 2:
		return 4;
		break;
	case 3:
		return 5;
		break;
	case 6:
		return 6;
		break;
	case 8:
		return 7;
		break;
	case 11:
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
unsigned int RF32CalScalarSourceUsingDownConverter::GetStage0TestID() 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetStage0TestID()" << endl;

	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_GeneratorOptionTestIDIndex * 20000);
	TestID += (m_TestedQuantityTestIDIndex * 100000);
	TestID += (m_GeneratorTestIDIndex * 1000000);
	return TestID;
}

unsigned int RF32CalScalarSourceUsingDownConverter::GetStage1TestID() 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetStage1TestID()" << endl;

	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex; //8,000 max
	TestID += (m_RFSetupModeTestIDIndex * 8000); // 2 modes -> 16,000 Max
	TestID += (m_GeneratorOptionTestIDIndex * 16000); // 2 gen options -> 32,000 Max
	TestID += (m_AdjacentPortModuleStateTestIDIndex * 32000); // 2 states -> 64,000 Max
	TestID += (m_TestedQuantityTestIDIndex * 64000); // 9 tested quantity values -> 576,000 Max
	TestID += (m_GeneratorTestIDIndex * 576000); // 4 generators -> 2,304,000 Max
	TestID += (m_BrickTestIDIndex * 2304000); // 2 indices -> 4,608,000 Max
	return TestID;
}

unsigned int RF32CalScalarSourceUsingDownConverter::GetStage2TestID() 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetStage2TestID()" << endl;

	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex; //8,000 max
	TestID += (m_RFSetupModeTestIDIndex * 8000); // 2 modes -> 16,000 Max
	TestID += (m_GeneratorOptionTestIDIndex * 16000); // 2 gen options -> 32,000 Max
	TestID += (m_AdjacentPortModuleStateTestIDIndex * 32000); // 2 states -> 64,000 Max
	TestID += (m_TestedQuantityTestIDIndex * 64000); // 3 tested quantity values -> 192,000 Max
	TestID += (m_ReferencePathTestIDIndex * 192000); // 4 reference paths -> 768,000 Max
	TestID += (m_ChildPathTestIDIndex * 768000); // highest m_ChildPathTestIDIndex = 9 -> 7,680,000 Max
	TestID += (m_GeneratorTestIDIndex * 7680000); // 4 generators -> 30,720,000 Max
	TestID += (m_BrickTestIDIndex * 30720000); // 2 indices -> 61,440,000 Max
	return TestID;
}

unsigned int RF32CalScalarSourceUsingDownConverter::GetStage3TestID() 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetStage3TestID()" << endl;

	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex; //8000 max
	TestID += (m_TestedQuantityTestIDIndex * 8000); // 2,4000 max
	TestID += (m_OutputDSACodeTestIDIndex * 24000); // 128 codes -> 3,072,000
	TestID += (m_GeneratorTestIDIndex * 3072000); // 4  generators -> 12,288,000
	return TestID;
}

unsigned int RF32CalScalarSourceUsingDownConverter::GetStage5TestID(int levelIdx) 
{ // max 100,000,000
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetStage5TestID()" << endl;

	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex; //8000 max
	TestID += (m_TestedQuantityTestIDIndex * 8000); // 24,000 max
	TestID += (m_PAGainCodeTestIDIndex * 24000); // 128 codes -> 3,072,000
	TestID += (m_GeneratorTestIDIndex * 3072000); // 4  generators -> 12,288,000
   TestID += (levelIdx * 12288000); // 7 levels * 12,288,000 -> 86016000
	return TestID;
}

unsigned int RF32CalScalarSourceUsingDownConverter::GetStage6TestID() 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::GetStage6TestID()" << endl;

	unsigned int TestID;
	TestID = m_FrequencyTestIDIndex;
	TestID += (m_TestedQuantityTestIDIndex * 10000);
	TestID += (m_IncidentPathTestIDIndex * 100000);
	TestID += (m_GeneratorTestIDIndex * 1000000);
	return TestID;
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalScalarSourceUsingDownConverter::TaskCleanup(bool /*is_reset*/) 
{ // Cleanup hardware setup
	// Undo your hardware cleanup here. This function will be called in case of a user reset.
   if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

	LimitFocusedFrequenciesTo6GHz = true; // Undo possible false setting so fff functions behave as expected in other tasks.  LimitFocusedFrequenciesTo6GHz is a global, declared in RF32Base.h
	gRF32LimitFocusedFrequenciesTo6GHz = true;

	bool IsDDC = RF32Base::DownConvertEnabled;
   if (IsDDC) 
	{
		//START DownConvert_Disconnect Cleanup *********************************************** DDC
		DownConvert_Disconnect();
		//END DownConvert_Disconnect Cleanup *********************************************** DDC
	}

	// Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
   if (TaskTrace) cout <<  "pRF32CalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
	pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);


}

void RF32CalScalarSourceUsingDownConverter::UpdateCharParams() 
{   	  // Used to update Char parameters
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
   if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

BoolS RF32CalScalarSourceUsingDownConverter::ResolveSuccessful(bool printResolveErrorMessages, const char *fileName, unsigned line) 
{
   if (TaskTrace) cout << endl << "Executing -> " << GetInternalName() << "::ResolveSuccessful()" << endl;

	BoolS setupResolved = RFDIAG.GetSetupResolved();
   if (!setupResolved && printResolveErrorMessages) {
		cout << "Call to RFDIAG.ResolveSetup() failed at line " << line << " of file: " << fileName << endl;
	}
	return setupResolved;
}

// Test Ports for Generator Max Frequency SPR152577
bool RF32CalScalarSourceUsingDownConverter::PortsHandleFrequency( PinML& ports, double freq)
{
   bool handlesMaxFreq = true;
   RFGeneratorM1D genIdM1D = RFDIAG.GetGeneratorID( ports);
   // Test each of the ports
   for( int gi=0; gi<genIdM1D.GetSize(); gi++)
   {
	   double maxGenFreq = RFDIAG.GetGeneratorMaxFrequency( genIdM1D[SITE_1][gi] );
	   if( freq > maxGenFreq )
	   {
		   handlesMaxFreq = false;
	   }
   }
   return( handlesMaxFreq );
}


FloatM1D RF32CalScalarSourceUsingDownConverter::GetGenLevelByPortModType( PinML &ports, float &genLevel)
 {
	 FloatM1D genLevelsM1D( ports.GetNumPins(), (double)genLevel);

	 // loop through ports and assign return values with the adder for the brick
	 for( int portIndex = 0; portIndex < ports.GetNumPins(); ++portIndex)
	 {
		 // determine brick index, odd ports = 0, even ports = 1
		 int chanNum = IntS( GetChanFromPinM(ports[portIndex]) ) ;
		 int brickNum = ((chanNum % 2) == 0) ? 2 : 1;
		 int brickIndex = brickNum - 1;
		 if( brickIndex<0) 
			 brickIndex = 1;
		 if( brickNum==2) // debug
		 {
			 brickIndex = brickNum - 1;
		 }
		 else
		 {
			 brickIndex = brickNum - 1;
		 }
		 if( TaskTrace) cout << "GetGenLevelByPortModType m_GenLevelAdder[brickIndex=" << brickIndex << "]=" << m_GenLevelAdder[brickIndex] << std::endl;
		 FloatM genLevelM = genLevel + m_GenLevelAdder[brickIndex];
		 genLevelsM1D.SetValue( portIndex, genLevelM);
	 }

	 return( genLevelsM1D );
 } // GetGenLevelByPortModType

void RF32CalScalarSourceUsingDownConverter::SetupGenLevelAddersByBrick()
{
	 // Determine the Adder to genLevel for each brick by determining the port module type of the first port in each brick
	 for(int brickIndex = 0; brickIndex < RFDIAG.GetNumBricks(); ++brickIndex)
	 {
		 IntS brickNum = brickIndex + 1;
		 // Determine the board version
		 IntS brickTesterBusSlot = RFDIAG.GetBrickSlot( (RF_BRICK)((int)brickNum) );
		 UnsignedS PortmoduleIndex = 1; // all portmodules will be the same as the first in a brick
		 UnsignedS moduleIndex = 2;
		 UnsignedS moduleOffset = 0x10 + moduleIndex;
		 StringS moduleVersionString = SYSTEMDIAG.ReadBoardVersion( brickTesterBusSlot, moduleOffset);
		 int moduleVersionNum = atoi( moduleVersionString.GetText());

		 // Board versions greater than 30 need a -3dB adder
		 m_GenLevelAdder[brickIndex] = 0.0;
		 if (moduleVersionNum  >= 30) 
		 {
			   m_GenLevelAdder[brickIndex] = -3.0;   
			   if( TaskTrace) cout << "SetupGenLevelAddersByBrick() moduleVersionNum>=30 m_GenLevelAdder[" << brickIndex << "]=" << m_GenLevelAdder[brickIndex] << std::endl;
		 }
		 else
		 {
			 m_GenLevelAdder[brickIndex] = 0.0;
			 if(TaskTrace) cout << "SetupGenLevelAddersByBrick() !moduleVersionNum>=30 m_GenLevelAdder[" << brickIndex << "]=" << m_GenLevelAdder[brickIndex] << std::endl;
		 }
	 }
} // SetupGenLevelAdders

UDSTASK_CLASS(RF32CalScalarSourceUsingDownConverter)


