//-----------------------------------------------------------------------------
//
//  Module : dctm_class_SpectralSrcMsr.hxx
//  Purpose:  Header for dctm_class_SpectralSrcMsr class
//
//-----------------------------------------------------------------------------

#ifndef _DCTM_SPECTRALSRCMSR_HXX_
#define _DCTM_SPECTRALSRCMSR_HXX_



#include "dctm_dcv_connections.h"
#include <diagDlogHelper.h>

/* Moved to connection class 
enum DctmConnectDvmEnum
{
    DCTM_CONNECT_DVM_AC_DIFF,
    DCTM_CONNECT_DVM_AC_HIGND,
    DCTM_CONNECT_DVM_AC_LOGND
};
*/

enum DCTM_SPECTRAL_SOURCE
{
    DCTM_SPECTRAL_SOURCE_TEST,
    DCTM_SPECTRAL_SOURCE_DUT,
    DCTM_SPECTRAL_SOURCE_NUM 
};
enum DCTM_SPECTRAL_METER
{
    DCTM_SPECTRAL_METER_TEST,
    DCTM_SPECTRAL_METER_DUT,
    DCTM_SPECTRAL_METER_NUM
};

class SpectralSrcMsr
{

// Private Properties
private:
    DCV::DiagCriteriaFlt     _DlogF;                 // Singleton
    diagDlogHelper*     _pDlog;                 // datalog helper class
//    StiMeterMan*        _pMeterManDriver;       // Set in constructor
    Dctm*               _pDctmDriver;           // Set in constructor
    //StiSba*             _pSbaDriver;            // Set in constructor
    //StiVi*              _pOviDriver;            // Set in constructor
    DctmDcvConnections* _pConnections;          // Set in constructor
    bool                _IsTesterSimulated;     // Set in constructor
    bool                _FactoryTestMode;
    int                 _DebugACSrcBitMask;     
    int                 _DebugACMsrBitMask;
    bool                _Enable_AWeight_THD_ACSource_Spectrum;
    bool                _Enable_AWeight_SNR_ACSource_Spectrum;
    bool                _Enable_AWeight_SINAD_ACSource_Spectrum;
    bool                _Enable_Nyquist_SNR_ACSource_Spectrum;
    bool                _Enable_Nyquist_SINAD_ACSource_Spectrum;
    bool                _Enable_Include_Skirt_ACSource_Spectrum;

    int                 _MaxChannelNum;         // Set in constructor
    double              _MaxSrcRngV[4];         // Set in constructor
    double              _MaxSourceRangeV;       // Set in method
    double              _MaxMeasRngV[4];        // Set in Constructor
    double              _MaxMeasRangeV;         // Set in method

    // Connection Arguments
    int                  _TestConnect_SlotNum; 
    int                  _TestConnect_ChanNum; 
    DctmDcvConnectACEnum _TestConnect_ACEnum;
    int                  _DUTConnect_SlotNum; 
    int                  _DUTConnect_ChanNum; 
    DctmDcvConnectACEnum _DUTConnect_ACEnum;
    DctmConnectDvmEnum   _TestConnect_DvmEnum;

    // TestSource Arguments
    int                 _TestSource_SlotNum; 
    int                 _TestSource_ChanNum; 
    int                 _TestSource_RangeNum;
    double              _TestSource_FundamentalFrequency; 
    double              _TestSource_FundamentalAmplitude; 
    double              _TestSource_FundamentalPhase; 
    int                 _TestSource_NumberOfHarmonics;
    double*             _TestSource_HarmonicAmplitudesArray; 
    double*             _TestSource_HarmonicPhasesArray; 
    double              _TestSource_SineDACOffset; 
    DCTM_ASRC_CONFIG    _TestSource_ConfigMode;
    DCTM_ASRC_CONFIG    _TestSource_ConfigMode_LastProgrammed;
    SYNCBUS_LINE        _TestSource_TriggerLine;
    double              _TestSource_CMOffset; 
    bool                _IsTestSourceStarted;

    // DUTSource Arguments
    int                 _DUTSource_SlotNum; 
    int                 _DUTSource_ChanNum; 
    int                 _DUTSource_RangeNum;
    double              _DUTSource_FundamentalFrequency; 
    double              _DUTSource_FundamentalAmplitude; 
    double              _DUTSource_FundamentalPhase; 
    int                 _DUTSource_NumberOfHarmonics;
    double*             _DUTSource_HarmonicAmplitudesArray; 
    double*             _DUTSource_HarmonicPhasesArray; 
    double              _DUTSource_SineDACOffset; 
    DCTM_ASRC_CONFIG    _DUTSource_ConfigMode;
    DCTM_ASRC_CONFIG    _DUTSource_ConfigMode_LastProgrammed;
    SYNCBUS_LINE        _DUTSource_TriggerLine;
    double              _DUTSource_CMOffset; 
    bool                _IsDUTSourceStarted;

    DCTM_SPECTRAL_SOURCE _LastSourceProgrammed;

    // TestMeasure Arguments
    int                 _TestMeasure_SlotNum;              
    int                 _TestMeasure_ChanNum; 
    int                 _TestMeasure_RangeNum;
    DCTM_AMSR_CONFIG  _TestMeasure_Connection;
    DCTM_AMSR_FILTER    _TestMeasure_UseFilter;
    unsigned int       _TestMeasure_TimeDomainLen;
    double*             _TestMeasure_TimeDomainArray;
    bool                _TestMeasure_UseSrcClock;
    double              _TestMeasure_sampleRateMsrClock; // TODO = AM_MAX_SAMPLE_RATE
    double              _TestMeasure_DelaySec;
    SYNCBUS_LINE        _TestMeasure_TriggerLine;
    DctmDcvConnectACEnum   _TestMeasure_ADDConnection;
    double              _TestMeasure_Frequency;
    unsigned short      _TestMeasure_UtpAverage;
    unsigned long long  _TestMeasure_DisconnectRelays;

    // DUTMeasure Arguments
    int                 _DUTMeasure_SlotNum;              
    int                 _DUTMeasure_ChanNum; 
    int                 _DUTMeasure_RangeNum;
    DCTM_AMSR_CONFIG    _DUTMeasure_Connection;
    DCTM_AMSR_FILTER    _DUTMeasure_UseFilter;
    unsigned int       _DUTMeasure_TimeDomainLen;
    double*             _DUTMeasure_TimeDomainArray;
    bool                _DUTMeasure_UseSrcClock;
    double              _DUTMeasure_sampleRateMsrClock; // TODO = AM_MAX_SAMPLE_RATE
    double              _DUTMeasure_DelaySec;
    SYNCBUS_LINE        _DUTMeasure_TriggerLine;
    DctmDcvConnectACEnum    _DUTMeasure_ADDConnection;
    double              _DUTMeasure_Frequency;
    unsigned short      _DUTMeasure_UtpAverage;
    unsigned long long  _DUTMeasure_DisconnectRelays;

    DCTM_SPECTRAL_METER _LastMeterMeasured;
    bool                _WasLastCaptureOverRanged;

    // DSP Arguments
    double*             _DSP_FreqDomainMagArray; 
    double*             _DSP_FreqDomainPhaseArray; 
    unsigned int       _DSP_FreqDomainLen;
    unsigned int       _DSP_TimeDomainLen;
    double*             _DSP_TimeDomainArray;
    double              _DSP_AudioNoiseBWLoFreq;
    double              _DSP_AudioNoiseBWHiFreq;
    double              _DSP_WideNoiseBWLoFreq;
    double              _DSP_WideNoiseBWHiFreq;
    unsigned int                 _DSP_AudioNoiseBWLoBin;
    unsigned int                 _DSP_AudioNoiseBWHiBin;
    unsigned int                 _DSP_WideNoiseBWLoBin;
    unsigned int                 _DSP_WideNoiseBWHiBin;

    double              _DSP_SampleRate;
    double              _DSP_Utp;
    double              _DSP_BinFreq;
    int                 _DSP_SourceCycles;
    double              _DSP_FundamentalFrequency;
    unsigned int                 _DSP_FundamentalBin;
    double              _DSP_DC;
    double              _DSP_Amplitude;
    double              _DSP_Phase;
    double              _DSP_Frequency;
    double              _DSP_AudioNoiseDensity;
    double              _DSP_AudioNoise;
    double              _DSP_AudioNoiseAWeighted;
    double              _DSP_WideNoise;
    double              _DSP_FullNoise;     // Full Fourier Spectrum
    double              _DSP_FullNoiseAWeighted;     // Full Fourier Spectrum AWeighted
    double              _DSP_NoiseFloor;    // dBv Audio Bandwith
    int                 _DSP_NumberOfHarmonics;
    double              _DSP_NoiseAndHarms; // Noise+Harmonics used in THD+N and SINAD
    double              _DSP_NoiseAndHarmsF; // Noise+Harmonics used in THD+N and SINAD Full Bandwidth
    double              _DSP_THD;       // Total Harmonic Distortion
    double              _DSP_THDF;       // Total Harmonic Distortion Full Bandwidt
    double              _DSP_THDNoise;  // Total Harmonic Distortion + Noise
    double              _DSP_SNR;       // Signal to Noise Ratio
    double              _DSP_SNRF;       // Signal to Noise Ratio Full Bandwidth
    double              _DSP_SINAD;     // Signal-including-noise-and-distortion to noise-and-distortion
    double              _DSP_SINADF;     // Signal-including-noise-and-distortion to noise-and-distortion Full Bandwidth
    double              _DSP_MaxSpur;   // Max spur in the SFDR audio bandwidth
    int                 _DSP_MaxSpurBin;
    double              _DSP_MaxSpurF;   // Max spur in the SFDR full bandwidth
    int                 _DSP_MaxSpurBinF;
    double              _DSP_MaxSpurX;   // Max spur in the SFDR full bandwidth excluding all harmonics
    int                 _DSP_MaxSpurBinX;
    double              _DSP_MaxSpurH;   // Max spur in the SFDR audio bandwidth up to but not including the first harmonic
    int                 _DSP_MaxSpurBinH;
    double              _DSP_SFDR;      // Sprious Free Dynamic Range ( main signal power to greatest spur )
    double              _DSP_SFDRH;      // Sprious Free Dynamic Range ( main signal power to greatest spur up to but not including the first harmonic )
    double              _DSP_SFDRX;      // Sprious Free Dynamic Range ( greatest spur from the 2nd harmonic to Full Bandwidth excluding all harmonics )
    double              _DSP_SFDRF;      // Sprious Free Dynamic Range ( greatest spur from the 2nd harmonic to Full Bandwidth )
    double              _DSP_SFDRA;      // Sprious Free Dynamic Range ( main signal power to greatest spur from the first harmonic to Full Bandwidth Apply A-weighting)
    double              _DSP_HarmonicAmplitudesArray[100]; 
    int                 _DSP_NumHarmonics;
    double              _DSP_HarmonicPhasesArray[100];
    double              _DSP_SpurAmplitudesArray[100];
    double              _DSP_SpurFrequenciesArray[100];
    int                 _DSP_NumSpurs;
    // Output Args
    EV_String           _DSP_ReportString;

private:

    //------------------------------------------------------------------------------
    // Method: 			SetSource
    // Description:		Sets the specified Source channel to the specific conditions.
    // Preconditions:	Board that source is on must have been initialized.
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Called by public SetTestSource and SetDUTSource.
    //------------------------------------------------------------------------------
    bool SetSource(
                  int slotNum, 
                  int chanNum, 
                  int rangeNum,
                  double fundamentalFrequency, 
                  double fundamentalAmplitude, 
                  double fundamentalPhase, 
                  int NumberOfHarmonics,
                  double* harmonicAmplitudesArray, 
                  double* harmonicPhasesArray, 
                  double sineDACOffset, 
                  DCTM_ASRC_CONFIG configMode,
                  double cmOffset );

    //------------------------------------------------------------------------------
    // Method: 			StopTestSource
    // Description:		Stops the waveform signal of the specified Source channel.
    //                  Disables audio source waveform (Waveform playout
    //                  may take up to approximately 5.2uS to stop)
    // Preconditions:	Board that source is on must have been initialized. 
    //                  Connect().
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Uses Dctm driver StopACSrc()
    //                  Called by public SetTestSource and SetDUTSource.
    //------------------------------------------------------------------------------
    bool StopSource( int slotNum, int chanNum );

    //------------------------------------------------------------------------------
    // Method: 			GetMeasureArray
    // Description:		Sets the specified Measure channel to the specific conditions,
    //                  and captures an array of data.
    // Preconditions:	Board that measure is on must have been initialized.
    // Inputs:                   int slotNum,                               Slot number   
    //                           int chanNum,                               Channel number
    //                           int rangeNum,                              Meter Range number  1= 0.08,2=0.8,3=8
    //                           DCTM_METER_CONNECTION_MODE connection,     Connection type, Full diff ,Pseudo Diff....
    //                           unsigned int dataArrayNumSamples,         Number of samples to take
    //                           double* dataArray,                         The array containing the returned data
    //                           double sampleRate,                         The Sample rate of the ADC
    //                           double delay,                              The Delay before starting the ACQ
    //                           SYNCBUS_LINE trigger,                      Syncbus line to start ACQ,0 is cpu trigger
    //                           DCTM_METER_OFFSET_MODE offsetConnection  Which meter offset connection to use ,Source offset dac,DZ,GND
    // Return:          true=success, false=unsuccessful(Meter Overrange).
    // Postconditins:   dataArray contains the Acquired data.
    // Notes:           Called by public GetTestMeasureArray and GetDUTMeasureArray.
    //------------------------------------------------------------------------------
    bool GetMeasureArray(
                        int slotNum,              
                        int chanNum, 
                        int rangeNum,
                        DCTM_AMSR_CONFIG connection,
                        DCTM_AMSR_FILTER useFilter,
                        unsigned int dataArrayNumSamples,
                        double* dataArray,
                        bool useSrcClock,
                        double sampleRateMsrClock, // TODO = AM_MAX_SAMPLE_RATE
                        double delaySec,
                        SYNCBUS_LINE trigger,
                        DctmDcvConnectACEnum,
                        double Frequency,
                        unsigned short utp_average,
                        unsigned long long DiSconnectRelays);


public:

//------------------------------------------------------------------------------
// Method: 			SpectralSrcMsr
// Description:		Construct a SpectralSrcMsr class object                 
// Preconditions:	input arguments point to objects
// Inputs:          pMeterManDriver is pointer to an StiMeterMan driver
//                  pdctmdriver is pointer to Dctm driver
//                  istestersimulated is true if tester is being simulated
// Return:          na
// Postconditions:  private properties save the input arguments
// Notes:           
//------------------------------------------------------------------------------
    SpectralSrcMsr(
                  diagDlogHelper* pDlog,
                  //StiMeterMan* pMeterManDriver, 
                  Dctm* pdctmdriver, 
                  //StiSba* psbaDriver, 
                  //StiVi* poviDriver, 
                  DctmDcvConnections* pConnections,
                  bool istestersimulated,
                  bool factoryTestMode = false,
                  int  debugACSrcBitMask = 0,     
                  int  debugACMsrBitMask = 0,
                  bool enable_AWeight_THD_ACSource_Spectrum = true, 
                  bool enable_AWeight_SNR_ACSource_Spectrum = true, 
                  bool enable_AWeight_SINAD_ACSource_Spectrum = true, 
                  bool enable_Nyquist_SNR_ACSource_Spectrum = true, 
                  bool enable_Nyquist_SINAD_ACSource_Spectrum = true, 
                  bool enable_Include_Skirt_ACSource_Spectrum = true
                   );

       // Destructor
    ~SpectralSrcMsr();



    //------------------------------------------------------------------------------
    // Method: 			SetSlotChanDefault
    // Description:		Sets the specified AC Source and Measure to default conditions.
    // Preconditions:	Dctm Board in slot must have been initialized.
    // Inputs:          Slot Number to set to default.
    //                  Channel Number to set default.
    // Return:          true=succes, false=unsuccessful
    // Notes:           
    //------------------------------------------------------------------------------
    bool SetSlotChanDefault( int slotNum, int chanNum);

    //------------------------------------------------------------------------------
    // Method: 			SetDefault
    // Description:		Sets all of the AC Source and Measure channels in the
    //                  Test and DUT slots to default conditions, and removes All AC and DC connections.
    // Preconditions:	Dctm Boards in slots specified must have been initialized.
    // Inputs:          Test slot to set to default.
    //                  DUT slot to set to default.
    // Return:          true=succes, false=unsuccessful.
    // Notes:           Uses SetDefault( slot, chan ).
    //------------------------------------------------------------------------------
    bool SetDefault( int testSlotNum, int dutSlotNum );

    //------------------------------------------------------------------------------
    // Method: 			Connect
    // Description:		Makes the two connections specified for the specified slots and chans.
    // Preconditions:	Dctm Boards in slots specified must have been initialized.
    // Inputs:          
    // Return:          true=succes, false=unsuccessful.
    // Notes:           All arguments are saved in the class for use by DSP() and Plot().
    //------------------------------------------------------------------------------
    bool ConnectAC(
                int testSlotNum, 
                int testChanNum, 
                DctmDcvConnectACEnum testConnectACEnum,
                int dutSlotNum, 
                int dutChanNum, 
                DctmDcvConnectACEnum dutConnectACEnum );
 //------------------------------------------------------------------------------
    // Method: 			ConnectACTestDvm
    // Description:		Makes the dvm connections specified for the spectral class test slot and chan.
    // Preconditions:	Dctm Boards in slots specified must have been initialized and ConnectAC called.
    // Inputs:          
    // Return:          true=succes, false=unsuccessful.
    // Notes:           Uses the test slot and channel specified in ConnectAC
    //------------------------------------------------------------------------------
bool ConnectACTestDvm( DctmConnectDvmEnum dvmConnectEnum);

    //------------------------------------------------------------------------------
    // Method: 			DisConnectACTestDvm
    // Description:		Removes all the dvm connections for the spectral class test slot and chan.
    // Preconditions:	Dctm Boards in slots specified must have been initialized and connectAC called.
    // Inputs:          
    // Return:          true=succes, false=unsuccessful.
    // Notes:           Uses the test slot and channel specified in ConnectAC
    //------------------------------------------------------------------------------
bool DisconnectACTestDvm( );

    //------------------------------------------------------------------------------
    // Method: 			SetTestSource
    // Description:		Sets the specified Source channel to the specific Test conditions.
    // Preconditions:	Board that source is on must have been initialized. 
    //                  Connect().
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Calls SetSource().
    //                  All arguments are saved in the class for use by DSP() and Plot().
    //------------------------------------------------------------------------------
    bool SetTestSource(
                      int slotNum, 
                      int chanNum, 
                      int rangeNum,
                      double fundamentalFrequency, 
                      double fundamentalAmplitude, 
                      double fundamentalPhase, 
                      int NumberOfHarmonics,
                      double* harmonicAmplitudesArray, 
                      double* harmonicPhasesArray, 
                      double sineDACOffset = 0.0, 
                      DCTM_ASRC_CONFIG configMode = DCTM_ASRC_CONFIG_DIFF,
                      SYNCBUS_LINE trigger = SYNCBUS_LINE_1,
                      double cmOffset = 0.0 );

    //------------------------------------------------------------------------------
    // Method: 			StopTestSource
    // Description:		Stops the waveform signal of the specified Source channel.
    //                  Disables audio source waveform (Waveform playout
    //                  may take up to approximately 5.2uS to stop)
    // Preconditions:	Board that source is on must have been initialized. 
    //                  Connect().
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Calls StopSource().
    //------------------------------------------------------------------------------
    bool StopTestSource();

    //------------------------------------------------------------------------------
    // Method: 			SetDUTSource
    // Description:		Sets the specified Source channel to the specific DUT conditions.
    // Preconditions:	Board that source is on must have been initialized. 
    //                  Connect().
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Calls SetSource().
    //                  All arguments are saved in the class for use by DSP() and Plot().
    //------------------------------------------------------------------------------
    bool SetDUTSource(
                     int slotNum, 
                     int chanNum, 
                     int rangeNum,
                     double fundamentalFrequency, 
                     double fundamentalAmplitude, 
                     double fundamentalPhase, 
                     int NumberOfHarmonics, 
                     double* harmonicAmplitudesArray, 
                     double* harmonicPhasesArray, 
                     double sineDACOffset = 0.0, 
                     DCTM_ASRC_CONFIG configMode = DCTM_ASRC_CONFIG_DIFF,
                     SYNCBUS_LINE trigger = SYNCBUS_LINE_1,
                     double cmOffset = 0.0 );

    //------------------------------------------------------------------------------
    // Method: 			StopDUTSource
    // Description:		Stops the waveform signal of the specified Source channel.
    //                  Disables audio source waveform (Waveform playout
    //                  may take up to approximately 5.2uS to stop)
    // Preconditions:	Board that source is on must have been initialized. 
    //                  Connect().
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Calls StopSource().
    //------------------------------------------------------------------------------
    bool StopDUTSource();

    //------------------------------------------------------------------------------
    // Method: 			GetTestMeasureArray
    // Description:		Sets the specified Measure channel to the specific conditions,
    //                  and captures an array of Test data.
    // Preconditions:	Board that measure is on must have been initialized.
    //                  Connect(), SetTestSource(), SetDUTSource() 
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Called by public GetTestMeasureArray and GetDUTMeasureArray.
    //                  All arguments are saved in the class for use by DSP() and Plot().
    //------------------------------------------------------------------------------

    bool GetTestMeasureArray(
                            int slotNum,
                            int chanNum, 
                            int rangeNum,
                            DCTM_AMSR_CONFIG connection,
                            DCTM_AMSR_FILTER useFilter,
                            unsigned int timeDataArrayLen,
                            double* timeDataArray,
                            bool useSrcClock,
                            double sampleRateMsrClock, // TODO = AM_MAX_SAMPLE_RATE
                            double delaySec=0.0,
                            SYNCBUS_LINE trigger = SYNCBUS_LINE_1,
                            DctmDcvConnectACEnum msrConnection =DCTM_CONNECTION_A_NUM,
                            double Frequency=0.0,
                            unsigned short utp_average = 1,
                            unsigned long long DisconnectRelays =0);

    //------------------------------------------------------------------------------
    // Method: 			GetDUTMeasureArray
    // Description:		Sets the specified Measure channel to the specific conditions,
    //                  and captures an array of Test data.
    // Preconditions:	Board that measure is on must have been initialized.
    //                  Connect(), SetTestSource(), SetDUTSource() 
    // Inputs:          TODO:
    // Return:          true=success, false=unsuccessful.
    // Notes:           Called by public GetTestMeasureArray and GetDUTMeasureArray.
    //                  All arguments are saved in the class for use by DSP() and Plot().
    //------------------------------------------------------------------------------
    bool GetDUTMeasureArray(
                            int slotNum,
                            int chanNum, 
                            int rangeNum,
                            DCTM_AMSR_CONFIG connection,
                            DCTM_AMSR_FILTER useFilter,
                            unsigned int timeDataArrayLen,
                            double* timeDataArray,
                            bool useSrcClock,
                            double sampleRateMsrClock, // TODO = AM_MAX_SAMPLE_RATE
                            double delaySec=0.0,
                            SYNCBUS_LINE trigger = SYNCBUS_LINE_1,
                            DctmDcvConnectACEnum msrConnection =DCTM_CONNECTION_A_NUM,
                            double Frequency = 0.0,
                            unsigned short utp_average = 1,
                            unsigned long long DisconnectRelays =0);

    //------------------------------------------------------------------------------
    // Method: 			DSP
    // Description:		DSP processes time data into frequency domain data,
    //                  using the time data array obtained by GetTestMeasureArray().
    // Preconditions:	Connect(), SetTestSource(), SetDUTSource() GetTestMeasureArray()
    // Inputs:          Array and length to place Frequency Data into.
    // Return:          true=success, false=unsuccessful.
    // Notes:           All arguments are saved in the class for use by Plot().
    //------------------------------------------------------------------------------
    bool DSP(
            double* FreqDomainMagArray,
            double* FreqDomainPhaseArray,
            unsigned int freqDomainLen,
            bool updateDSPArgsOnly = false,
            double audioNoiseBWLoFreq=10.0,
            double audioNoiseBWHiFreq=22.0e3,
            double wideNoiseBWLoFreq=10.0,
            double wideNoiseBWHiFreq=200.0e3,
            bool doMagAndPhaseOnly=false ); 
    // TODO: other overloads that determine other factors

    //------------------------------------------------------------------------------
    // Method: 			PlotFFT
    // Description:		Plots the DSP Frequency domain array as an FFT
    // Preconditions:	Connect(), SetTestSource(), SetDUTSource() GetTestMeasureArray(), DSP()
    // Inputs:          Enable and Title
    // Return:          true=success, false=unsuccessful.
    // Notes:           
    //------------------------------------------------------------------------------
    bool PlotFFT(
                bool plotEnabled,
                const char* title, ... ) ; // plots frequency domain data only
    bool PlotFFT(
                 bool plotEnableTime,
                 bool plotEnableFreq,
                 bool plotEnablePhase,
                 bool plotEnableHarmMags,
                 bool plotEnableHarmPhases,
                 bool plotEnableMulti,
                 const char* title, ... ); // plots frequency domain data only


    //------------------------------------------------------------------------------
    // Method: 			ReportDSP
    // Description:		Makes the DSP Report String and reports to a file
    // Preconditions:	Connect(), SetTestSource(), SetDUTSource() GetTestMeasureArray(), DSP()
    // Inputs:          Enable and report file name
    // Return:          true=success, false=unsuccessful.
    // Notes:           
    //------------------------------------------------------------------------------
    bool ReportDSP(
                  bool reportEnabled,
                  bool verboseEnable,
                  const char* reportFileName ); 



    //------------------------------------------------------------------------------
    // Method: 			SqrtSumSqs
    // Description:		Calculate sum of frequency domain bins.
    // Preconditions:	None
    // Inputs:          
    // Return:          Sum of frequency domain bins
    // Notes:           Use in DSP method
    //------------------------------------------------------------------------------
    double SqrtSumSqs( double* freqDomainArray, int freqDomainLen, int fundBin, int startBin, int stopBin, bool includeDC, bool includeFund, bool includeHarms, bool includeNoise, bool useAWeight, double binFreq  );
    double AWeight( double frequency );
    void GetSpursMagAndFreqArrays( double* freqDomainArray, int freqDomainLen, int fundBin,double binSize ,int startSpurBin,int stopSpurbin,int numberOfSpurs,double* spurMagArray,double* spurFreqArray );
    bool UT_SqrtSumSqs( int testMask );
   
    ///////////
    //Getters
    ///////////
    double  GetDC();
    double  GetAmplitude();
    double  GetPhase();
    double  GetAudioNoiseDensity();   // Vrms/rootHz for DSP Audio Lo to Hi Bandwith
    double  GetAudioNoise();          // Vrms for DSP Audio DC to Hi Bandwidth ( May be AWeighted if DebugACSrcBiMask== )
    double  GetAudioNoiseAweighted(); // Vrms for DSP Audio Lo to Hi Bandwidth
    double  GetWideNoise();           // Vrms for DSP Audio DC to Hi Bandwidth
    double  GetFullNoise();           // Vrms Full Spectrum
    double  GetTHD();                 // Total Harmonic Distortion
    double  GetFullTHD();                 // Total Harmonic Distortion Full Bandwidth
    double  GetTHDNoise();            // Total Harmonic Distortion + Noise
    double  GetSNR();                 // Signal to Noise Ratio
    double  GetFullSNR();         // Signal to Noise Ratio Full Bandwidth
    double  GetFullMaxSpur();   // Max Spur for SFDR in  Full Bandwidth range
    int     GetFullMaxSpurBin();
    double  GetHarmWindowMaxSpur();   // Max Spur for SFDR in audio range up to but not including the first harmonic
    int     GetHarmWindowMaxSpurBin();
    double  GetNonHarmonicMaxSpur();   // Max Spur for SFDR in audio range up to but not including the first harmonic
    int     GetNonHarmonicMaxSpurBin();
    double  GetHarmWindowSFDR();      // Sprious Free Dynamic Range ( main signal power to greatest spur up to but not including the first harmonic )
    double  GetNonHarmonicSFDR();      // Sprious Free Dynamic Range ( 2nd harmonic to greatest spur Full Bandwidth excluding all harmonics )
    double  GetFullSFDR();      // Sprious Free Dynamic Range (2nd harmonic to greatest spur Full Bandwidth )
    void    GetHarmonicMagnitudesArray( double* harmMagArray, int harmLen, double MainHarmScalingFactor=156.0 );    
    void    GetHarmonicPhasesArray( double* harmPhaseArray, int harmLen );
    bool    WasLastCaptureOverRanged();


    unsigned int CalcDataLen( double srcFreq, double sampleFreq, double targetUTP );

};

#endif // _DCTM_SPECTRALSRCMSR_HXX_

