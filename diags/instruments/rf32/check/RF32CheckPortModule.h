// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckPortModule.h
// Description: RF32 DCV source file
// 


#ifndef RF32CHECKPORTMODULE_H
#define RF32CHECKPORTMODULE_H


#include "RF32Base.h"
#include "system/diag/SYSTEMDiag.h"
#include "common/support/DiagCommonSupport.h"

static const unsigned int ports[32] =       { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32 }; 
static const unsigned int pairports[32] =   { 3, 4, 1, 2, 7, 8, 5, 6, 11, 12, 9, 10, 15, 16, 13, 14, 19, 20, 17, 18, 23, 24, 21, 22, 27, 28, 25, 26, 31, 32, 29, 30 }; 
static UnsignedS MaxBricks = RFDIAG.GetNumBricks();

const double    dsaStepSize = 2.0;             // potential values 0.25,0.5,1,2,4,8,16
const FloatS    testRefFrequency = 1e9;         
const int       maxFreqs  =100;

static BoolS       DlogBool;
static StringS PlotBoolS = "PlotPortData";
static RFAutoCalTypeS lbType;

//opvars
static BoolS    bPlotData = false;
static BoolS    bPlotDetector5Data = false; 
static BoolS    bExtendedFrequency = false;
static FloatS   TestRefFrequency =1.0e9;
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


static  const unsigned int MaxParameters =200;     //= LB thru calfactors * bidirectional * max digitizers 
static  const unsigned int MaxPoints =9000;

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
    UnsignedS BaseTestId;                           //Base test Id of Parameter
};

static RF_FILTER_TYPE noiseFilterType;
static FloatS diplexerValue = 7e6;
static FloatS filterValue = 1e6;
static FloatS freqStartValue =100e6; 
static FloatS freqStopValue = 8e9; 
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
static    Struct_SaveDataPortModule IF_FILTER[5];
static    Struct_SaveDataPortModule DSA_7;

static    Struct_SaveDataPortModule LODetector;

static    Struct_SaveDataPortModule NFsysdB;
static    Struct_SaveDataPortModule NoisesSourceENR;
static    Struct_SaveDataPortModule NoiseSourceOff;
static    Struct_SaveDataPortModule NoisesSourceOn;
static    Struct_SaveDataPortModule LBNoisesSourceOn;
static    Struct_SaveDataPortModule LBNoiseSourceOff;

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


class RF32CheckPortModule : public RF32Base
{
    RF_AUTOCAL_TYPE AutoCalLBType;
    BoolS FactoryMode;              // assigned to the FactoryMode OpVar
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void GetCharParameters();

    void GetTestFrequencies(double frequency,Circuit_Type circuit_type,BoolS bExtendedFrequency , double startfreq,double stopfreq,double stepsize );   
    void PlotData(Struct_SaveDataPortModule *SaveData_ptr, StringS units);
    int CalculateBin(int    NumSamples,	double  Fs,double *Ftone);	// numofsamples ,Sampling frequency (in kHz),inout) desired tone frequency);
    FloatS GetMeasure_dbM(PinM pinMsr,FloatS digSampleRate, UnsignedS numOfsamples,UnsignedS sampleBin); //set up digitizer, Start and return bin value in dbM
    void PortModuleSetSource(IntS Brick,IntS SourcePortModule,PinM pinSrc,PinM pinMsr, FloatS Frequency,FloatS Level,RF_PORT_SRC_MODE SourcePortMode,IntS OutPutPort );
    void Isolation_DataLog(RF_PORT_SWITCH Switch,FloatS Value ,IntS DataLogID,IntS Brick,IntS PortModule);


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

#endif

