// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckPortModule.h
// Description: REDDRAGON DCV source file
//


#pragma once


#include "REDDRAGONBase.h"
#include "/vobs/idrivers/support_lib/rf/rf_math.h"
#include "/vobs/diags/common/support/DiagCommonSupport.h"

static const StringS portNames[32] =       { "RED_DRAGON_1", "RED_DRAGON_2", "RED_DRAGON_3", "RED_DRAGON_4", "RED_DRAGON_5", "RED_DRAGON_6", "RED_DRAGON_7", "RED_DRAGON_8", "RED_DRAGON_9", "RED_DRAGON_10", "RED_DRAGON_11", "RED_DRAGON_12", "RED_DRAGON_13", "RED_DRAGON_14", "RED_DRAGON_15", "RED_DRAGON_16", "RED_DRAGON_17", "RED_DRAGON_18", "RED_DRAGON_19", "RED_DRAGON_20", "RED_DRAGON_21", "RED_DRAGON_22", "RED_DRAGON_23", "RED_DRAGON_24", "RED_DRAGON_25", "RED_DRAGON_26", "RED_DRAGON_27", "RED_DRAGON_28", "RED_DRAGON_29", "RED_DRAGON_30", "RED_DRAGON_31", "RED_DRAGON_32" };
static const StringS pairportNames[32] =   { "RED_DRAGON_3", "RED_DRAGON_4", "RED_DRAGON_1", "RED_DRAGON_2", "RED_DRAGON_7", "RED_DRAGON_8", "RED_DRAGON_5", "RED_DRAGON_6", "RED_DRAGON_11", "RED_DRAGON_12", "RED_DRAGON_9", "RED_DRAGON_10", "RED_DRAGON_15", "RED_DRAGON_16", "RED_DRAGON_13", "RED_DRAGON_14", "RED_DRAGON_19", "RED_DRAGON_20", "RED_DRAGON_17", "RED_DRAGON_18", "RED_DRAGON_23", "RED_DRAGON_24", "RED_DRAGON_21", "RED_DRAGON_22", "RED_DRAGON_27", "RED_DRAGON_28", "RED_DRAGON_25", "RED_DRAGON_26", "RED_DRAGON_31", "RED_DRAGON_32", "RED_DRAGON_29", "RED_DRAGON_30" };

const double    dsaStepSize = 2.0;             // potential values 0.25,0.5,1,2,4,8,16
const FloatS    testRefFrequency = 10.7e9;
const int       maxFreqs  = 100;

static BoolS       DlogBool;
static StringS PlotBoolS = "PlotPortData";
static RFAutoCalTypeS lbType;

//opvars
static BoolS    bPlotData = false;
static BoolS    bPlotDetector5Data = false;
static BoolS    bExtendedFrequency = false;
static FloatS   TestRefFrequency = 1.0e9;
static BoolS    UsePowerMeter = false;
static BoolS    bPortModuleEnableAllTests = true;
static BoolS    bPortModuleEnableCPLDTests  = false;
static BoolS    bPortModuleEnableMonitorTests  = false;
static BoolS    bPortModuleEnableInputCircuitTests  = false;
static BoolS    bPortModuleEnableReceiveCircuitTests  = false;
static BoolS    bPortModuleEnableIFCircuitTests  = false;
static BoolS    bPortModuleEnableLOTests   = false;
static BoolS    bPortModuleEnableNoiseTests = false;
static BoolS    bPortModuleEnableIsolationTests = false;
static BoolS    bPortModuleEnableInterConnect = false;
static BoolS    bPortModuleEnableCalibratePA = false;


static RFAutoCalConnectModeM1D AutocalConnectionMode;

static double logAmpGain;
static double logAmpOffset;
static double logAmpRefGain;
static double logAmpRefOffset;

static double power_1,power_2,power_3,power_4;
static std::vector<double> testFrequencyVector;


static  const unsigned int MaxParameters = 200;     //= LB thru calfactors * bidirectional * max digitizers
static  const unsigned int MaxPoints = 9000;

//Structure for saving and plotting data
struct Struct_SaveDataPortModule
{
    StringS name;                                   //Pame of test
    StringS X_DataLabel;                            //Label for x-axis
    double  X_Data[MaxPoints];                      //Array for  x data typically used for frequency
    int     X_Data_Size;                            //number od points
    StringS Y_DataLabels[MaxParameters];            //Data Labels
    double  Y_Data[MaxPoints][MaxParameters];       //2d array for pin
    int     Y_Data_Size;                            //Number of Lines to plot
    UnsignedS BaseTestId;
                               //Base test Id of Parameter
};






static RF_FILTER_TYPE noiseFilterType;
static FloatS diplexerValue = 7e6;
static FloatS filterValue = 1e6;
static FloatS freqStartValue = 100e6;
static FloatS freqStopValue = 8.5e9;
static FloatS freqStepValue = 100e6;
static FloatS detectorWait = 25e-3;

static    Struct_SaveDataPortModule Input_Detectors_Gain;
static    Struct_SaveDataPortModule Input_Detectors_Offset;
static    Struct_SaveDataPortModule Input_Detectors;
static    Struct_SaveDataPortModule Detector3_Gain;
static    Struct_SaveDataPortModule Detector3_Offset;
static    Struct_SaveDataPortModule Input_Amplifier;
static    Struct_SaveDataPortModule Input_DSA;

static    Struct_SaveDataPortModule PowerMeter;
static    Struct_SaveDataPortModule CouplerIncident;
static    Struct_SaveDataPortModule CouplerReflected;
static    Struct_SaveDataPortModule CouplerRatioIncRef;
static    Struct_SaveDataPortModule InputReceive_DSA;
static    Struct_SaveDataPortModule InputRecieve_Amplifier;
static    Struct_SaveDataPortModule CouplerDSA;

static    Struct_SaveDataPortModule IF_Amplifiers_U58;
static    Struct_SaveDataPortModule IF_Amplifiers_U72;
static    Struct_SaveDataPortModule Discrim[3];
static    Struct_SaveDataPortModule Diplexer[4];
static    Struct_SaveDataPortModule IF_FILTER[RF_PORT_FILTER_NUM];
static    Struct_SaveDataPortModule DSA_7;

static    Struct_SaveDataPortModule NFsysdB;
static    Struct_SaveDataPortModule NoisesSourceENR;
static    Struct_SaveDataPortModule NoiseSourceOff;
static    Struct_SaveDataPortModule NoisesSourceOn;
static    Struct_SaveDataPortModule LBNoisesSourceOn;
static    Struct_SaveDataPortModule LBNoiseSourceOff;


static    Struct_SaveDataPortModule noisePlotStruct;




static    Struct_SaveDataPortModule Struct_RecPowerLevel;
static    Struct_SaveDataPortModule Generator;

static    Struct_SaveDataPortModule Struct_MuxInterConnect;
static    Struct_SaveDataPortModule Struct_PortInterConnect;
static    Struct_SaveDataPortModule Struct_PortToLBInterConnect;
static    Struct_SaveDataPortModule Struct_DigitizerInterConnect;




enum Circuit_Type
{
    Wideband,
    Filter,
    BandPass,
    Amplifier,
    Circuit_Type_NUM
};

enum testmode
{
    normal,
    factorymode
};


//helper functions
//  void GetTestFrequencies(double frequency,Circuit_Type circuit_type,BoolS bExtendedFrequency  = false, double startfreq =100.0e6,double stopfreq=6.0e9,double stepsize=100e6);

//void PlotData(Struct_SaveDataPortModule *SaveData_ptr, StringS units ="dB");
//int CalculateBin(int    NumSamples,	double  Fs,double *Ftone);	// numofsamples ,Sampling frequency (in kHz),inout) desired tone frequency);
//FloatS GetMeasure_dbM(PinM pinMsr,FloatS digSampleRate, UnsignedS numOfsamples,UnsignedS sampleBin); //set up digitizer, Start and return bin value in dbM
// void PortModuleSetSource(IntS Brick,IntS SourcePortModule,PinM pinSrc,PinM pinMsr, FloatS Frequency,FloatS Level,RF_PORT_SRC_MODE SourcePortMode,IntS OutPutPort );




/*
struct NoiseMsrStruct
{
   //Digitizer
   PinML msrPin;
   UnsignedS digNumSamples;
   FloatS digSampleRate;
   FloatS digFilter;
   UnsignedS numofAverages;

   //SetMeasureUser
   RFRcvPathS receivePath;
   FloatM receiveLevel;
   FloatM frequency;
   FloatM LoOffset;
   RFFilterTypeS msrFilterType;
   FloatM msrFilter;




   //noise algorithm 
   IntS processHotCold;  //= 1 for just hot or cold. = 2 for both. Use 1 for cal and check 
   IntS startBin;        //start bin for data calc 
   IntS stopBin;         //Stop bin for data calc
   IntS numSpursToRemove;
   UnsignedS LoOffsetIndex;
};
static NoiseMsrStruct msrNoiseParams;
*/



class REDDRAGONCheckPortModule : public REDDRAGONBase
{
    RF_AUTOCAL_TYPE AutoCalLBType;
    BoolS FactoryMode;              // assigned to the FactoryMode OpVar
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void GetCharParameters();

    void GetTestFrequencies(double frequency, Circuit_Type circuit_type, BoolS bExtendedFrequency, double startfreq, double stopfreq, double stepsize);
    void PlotData(Struct_SaveDataPortModule *SaveData_ptr, StringS units);
    int CalculateBin(int    NumSamples,	double  Fs, double *Ftone);  // numofsamples ,Sampling frequency (in kHz),inout) desired tone frequency);
    FloatS GetMeasure_dbM(PinM pinMsr, FloatS digSampleRate, UnsignedS numOfsamples, UnsignedS sampleBin); //set up digitizer, Start and return bin value in dbM
    void PortModuleSetSource(IntS Brick, IntS SourcePortModule, PinM pinSrc, PinM pinMsr, FloatS Frequency, FloatS Level, RF_PORT_SRC_MODE SourcePortMode, IntS OutPutPort);
    void Isolation_DataLog(RF_PORT_SWITCH Switch, FloatS Value, IntS DataLogID, IntS Brick, IntS PortModule);

    //Port module Tasks
    void PortModule_CalibratePA();
    void PortModule_CheckCPLD();     // Check CPLD Test register
    void PortModule_CheckMonitors(); // Check the port module monitors
    void PortModule_InputCircuitTest(); //Check the input circuit
    void PortModule_ReceiveTest(); //check the recieve circuit
    void PortModule_RF_IF();
    void PortModule_LO_Circuit();
    void PortModule_NoiseSource();

    void PortModule_CheckInterConnect();
    void PortModule_MemoryLeak();
    void PortModule_NoiseSource_LO();
    void PortModule_CW_LO();
    void PortModule_Isolation();
    void PortModule_Generator();
    void PortModule_VaunixGenerator();


private:



}; 


