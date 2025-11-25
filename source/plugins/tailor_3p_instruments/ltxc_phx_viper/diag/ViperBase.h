// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperBase.h
// Description: Viper DCV source file
//

#pragma once


#include "dev/DcvTaskBase.h"           // for 3pdi interface

#include "ViperUDSDiagSupportBase.h"

#include "../adriver/include/ViperCalObject.h"
#include "ViperHardware.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"
#include "gpib_N1914.h"

#define VIPER_FREQ_MAX_LENGHT 1000
#define VIPER_COMMENT_MAX_LENGHT 1000
#define VIPER_TITLE_MAX_LENGHT 100
//#define VIPER_MAX_SRC_PATHS 2
#define VIPER_MAX_MSR_PATHS 3


namespace ViperDCV
{
    enum
    {
        cFI, // 0 Current I Fundamental
        cFQ, // 1 Current Q Fundamental
        cPS, // 2 Current Power Sensor
        rFI, // 3 Refrence I fundumental
        rFQ, // 4 Refrence Q fundumental
        rPS, // 5 Referenc Power Sensor
        dFI, // 6 Delta from Last I Fundamental
        dFQ, // 7 Delta from Last Q Fundamental
        dPS, // 8 Delta from Last Power Sensor
        drFI,// 9 Delta from Reference I Fundamental
        drFQ,// 10 Delta from Reference Q Fundamental
        drPS,// 11 Delta from Reference Power Sensor
        lDC, // 12 Last DC
        lH2, // 13 Last Harmonic 2
        lH3, // 14 Last Harmonic 2
        lNF, // 15 Last Noise Floor
        Invalid //16 
    };
}


enum VIPER_DIAG_TYPE
{
	VIPER_DIAG_TYPE_CAL,
	VIPER_DIAG_TYPE_CHECK,
	VIPER_DIAG_TYPE_VERIFY
};

    //static RFUserCal* ViperCouplerCalObject;
// Declaration
class ViperBase : public ViperUDSDiagSupportBase // LTXC::DCVAPI::DcvTaskBase //
{

    public:
    //----------------------------------------------------------------------------
    // Constructor and Destructor
    //----------------------------------------------------------------------------
    ViperBase();
    ~ViperBase();

protected:
     
    bool GetViperFreqArray();
    bool TxRxViper( int index, utl_PinSRec& txRxPinSRec, 
                   double txInVp, double txCarHz, double txIGn, double txQGn, int txIfAIdx, int txIfQIdx, int txSIdx, 
                   double rxCarHz, int rxIfAIdx, int rxIfQIdx, int rxBbHIdx, int rxBbLIdx, int rxBbShort, int rxCsAIdx, int rxFnAIdx, int rxSIdx,
                   double rxWaitSec,  double rxOutVp ,int testMode, double& rxVal, char* comment);
    void SwgStartSource( PinM PinI, PinM PinQ, DSPConnectPathS Connect, FloatS Range, FloatS IGain, FloatS QGain, FloatS SampleRate, UnsignedS NSamples, FloatS Freq, FloatS Vpk ); 
    int  CalculateBin(int NumSamples, double SampleFreq, double *ToneFreq); 
    void DigReadWaveform( int index, PinM PinIn, DSPConnectPathS Connect, double* pFundFreq, FloatS Range, FloatS FilterFreq, FloatS SampleRate, UnsignedS NSamples, UnsignedS NumAverages, FloatS& DC_dBm, FloatS &Fund_dBm, FloatS &Harm2_dBm, FloatS &Harm3_dBm,FloatS &Floor_dBm);
    FloatS Last_DC_dBm; 
    FloatS Last_Fund_dBm;
    FloatS Last_Harm2_dBm;
    FloatS Last_Harm3_dBm;
    FloatS Last_Floor_dBm;
    FloatS Ref_Fund_dBm;

    FloatS Current_DC_dBm; 
    FloatS Current_Fund_dBm;
    FloatS Current_Harm2_dBm;
    FloatS Current_Harm3_dBm;
    FloatS Current_Floor_dBm;
    FloatS Last_Peak_V;
    FloatS Current_Peak_V;
    BoolS IsLastValid;

    FloatS Last_Power_Sensor_dBm;
    FloatS Current_Power_Sensor_dBm;
    FloatS Ref_Power_Sensor_dBm;    
    bool PowerSensorFound;

		void ConfigureCalObject(VIPER_DIAG_TYPE diag_type);
		double* GetCalFactor(int mode, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency);
		void SetCalFactor(int mode, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency, double factor[]);

    FloatS1D CreateWaveForm(IntS1D bins, FloatS SampleRate, UnsignedS NumPoints);



void SourceWaveForm(PinML swgPins, FloatS1D iArray , FloatS1D qArray, FloatS sampleRate , FloatS AwgRange, FloatS awgFilter, FloatS digitalGain,  FloatS IBalanceOffset,FloatS QBalanceOffset );
void SetCalibratedSource(PinM viperPin , FloatS1D iArray , FloatS1D qArray, FloatS sampleRate , FloatS rfFreq , FloatS awgFilter,FloatS sourceLevel);

    FloatM1D Capture(PinM swgPins ,const FloatS &sampleRate, const UnsignedS &numPoints , const UnsignedS &averages, const FloatS &filter, const FloatS &level);
//void GetViperSrcPaths();
void  GetViperMsrPaths();
    IntS GetSrcPathforLevel(int channel, FloatS rfFreq, FloatS sourceLevel);

    bool WriteTxRxReg( PinM& pin, bool isTx, int chan, int regIdx, int data);
    bool ReadTxRxReg( PinM& pin, bool isTx, int chan, int regIdx, int& rtnData);

    std::vector<std::string> split_string(const std::string &st );


    RFUserCal* ViperCouplerCalObject;
    void OpenCouplerCalFiles(PinML ViperPins);
    void CloseCouplerCalFiles();

    //calculate the Frequency bin will also returned aliased bin.
    IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);


    ViperMath MD_MATH;
    ViperSource m_source;
    ViperMeasure m_measure;


    bool CP_EnableTimeDomainPlots;
    bool CP_EnableFreqDomainPlots;


    static bool SetupTaskPassed;
    static bool TaskPassed;
    static bool CalPassed;
    static bool ViperTrace;
    static bool UsingPrototype;
    static bool ExpandedDatalog;
    static int SelectedSlot;
    static int SelectedChannel;

    // CarrierFreq Array in XML file ... See GetViperFreqArray()
    static double Viper_Freq[VIPER_FREQ_MAX_LENGHT];
    static int    Viper_Freq_N;
    static double Viper_Freq7Hz[VIPER_FREQ_MAX_LENGHT];
    static double Viper_VCO[VIPER_FREQ_MAX_LENGHT];
    static double Viper_LO[VIPER_FREQ_MAX_LENGHT];
    static double Viper_IF[VIPER_FREQ_MAX_LENGHT];
    static double Viper_PLL[VIPER_FREQ_MAX_LENGHT];
    static double Viper_Reference[VIPER_FREQ_MAX_LENGHT];
    static double Viper_DDSFreq[VIPER_FREQ_MAX_LENGHT];
    static double Viper_TuningWord[VIPER_FREQ_MAX_LENGHT];

    char TestTitle[VIPER_TITLE_MAX_LENGHT];
    unsigned int StartTestID;
    unsigned int EndTestID;
    char TestIDTitle[VIPER_TITLE_MAX_LENGHT];
    char TestComment[VIPER_COMMENT_MAX_LENGHT];

//Source Paths
/*
static double awgRangePaths[VIPER_MAX_SRC_PATHS];
static double awgFilterPaths[VIPER_MAX_SRC_PATHS];
static int txVgaAttenPaths[VIPER_MAX_SRC_PATHS];
static int txVgaFilterPaths[VIPER_MAX_SRC_PATHS];
static double awgWaveFormGainPaths[VIPER_MAX_SRC_PATHS];

*/


//Measure Paths
static int rxIFAttenPaths[VIPER_MAX_MSR_PATHS];
static int rxIFFilterPaths[VIPER_MAX_MSR_PATHS];
static int rxBBLPFilterPaths[VIPER_MAX_MSR_PATHS];
static int rxBBHPFilterPaths[VIPER_MAX_MSR_PATHS];
static int rxBBAttenCoarsePaths1[VIPER_MAX_MSR_PATHS];
static int rxBBAttenCoarsePaths2[VIPER_MAX_MSR_PATHS];
static int rxBBAttenFinePaths[VIPER_MAX_MSR_PATHS];
static double digHsbFilterPaths[VIPER_MAX_MSR_PATHS];


static double     CalFF;
static double     CalDigSampleRate;
static int        CalDigNumSamples; 
static double     CalAwgSampleRate;
static int        CalAwgNumSamples;
static double     CalLOOffset;
static int        CalNumberOfAverages;




//Calibration Object
static VIPER_CAL_OBJECT* CalObj;

}; // class DcvTaskUDSSupportBase 

// Macros
#define VIPER_TRACE( name , val ) if( ViperTrace) std::cout << "VIPER_TRACE " << __FILE__ << " " << __LINE__ << ": "<< name << " = " << val << std::endl;

