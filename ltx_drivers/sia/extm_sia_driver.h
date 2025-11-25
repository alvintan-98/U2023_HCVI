//---------------------------------------------------------------------------------------------------------------------------------------------------
// extm_sia_driver.h
//---------------------------------------------------------------------------------------------------------------------------------------------------
//
// 2004-01-20 jvf   SPR 81783 - created
//---------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef EXTM_SIA_DRIVER_H
#define EXTM_SIA_DRIVER_H


 

//---------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------------------------------------
// open plataform
#include "extm_wrapper_auto.h"

// include
#include "include/extm_tm_types.h"

// tc
#include "/vobs/ltx_sys/tc/tc_pr.h"

// C library
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>




//---------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------------------------------------
// SIA channels
#define SIA_MAX_CHANS                     10

// GPIB info           
#define GPIB_ADDR                         3
#define GPIB_BUFFER                       5000
#define GPIB_TIMEOUT                      8.0
#define GPIB_DDE_BIT                      0x08
#define GPIB_ESB_BIT                      0x20
#define GPIB_MAV_BIT                      0x10
#define GPIB_OPC_BIT                      0x01
#define GPIB_RQC_BIT                      0x02
#define GPIB_TRG_BIT                      0x01

// GPIB commands                               
#define GPIB_ACQUIRE_DATACOM              ":ACQ:DAT"
#define GPIB_ACQUIRE_LEVEL                ":ACQ:LEV(@%d);"
#define GPIB_ACQUIRE_RUN_FREQ             ":ACQ:RUNFREQ(@%s);"
#define GPIB_ACQUIRE_RUN_PER_P            ":ACQ:RUNPER(@%s);"
#define GPIB_ACQUIRE_RUN_PER_M            ":ACQ:RUNPER-(@%s);"
#define GPIB_ACQUIRE_RUN_PW_P             ":ACQ:RUNPW+(@%s);"
#define GPIB_ACQUIRE_RUN_PW_M             ":ACQ:RUNPW-(@%s);"
#define GPIB_ACQUIRE_RUN_TPD_MM           ":ACQ:RUNTPD--(@%d&%s);"
#define GPIB_ACQUIRE_RUN_TPD_MP           ":ACQ:RUNTPD-+(@%d&%s);"
#define GPIB_ACQUIRE_RUN_TPD_PM           ":ACQ:RUNTPD+-(@%d&%s);"
#define GPIB_ACQUIRE_RUN_TPD_PP           ":ACQ:RUNTPD++(@%d&%s);"
#define GPIB_ACQUIRE_JITTER               ":ACQ:JITT"
#define GPIB_ACQUIRE_RANDOMDATA           ":ACQ:RANDOMDATA"
#define GPIB_CALIBRATION_INTERNAL         ":CAL:INT;"
#define GPIB_CALIBRATION_SIGNAL_10        ":CAL:SIG10MSQ;"
#define GPIB_CALIBRATION_SIGNAL_900_IN    ":CAL:SIG900MINP;"
#define GPIB_CALIBRATION_SIGNAL_900_OUT   ":CAL:SIG900MOUTP;"
#define GPIB_CALIBRATION_SIGNAL_OFF       ":CAL:SIGOFF;"
#define GPIB_CLEAR_STATUS                 "*CLS;"
#define GPIB_ESE_255                      "*ESE255;"
#define GPIB_ESR                          "*ESR?"
#define GPIB_GLOBAL_RISEFALL              ":GLOBAL:RISEFALL%d/%d;"
#define GPIB_MARKER_EDGECOUNT             ":MARK1:EDGE%ld;"
#define GPIB_MARKER_RESET                 ":MARK1:RESET;"
#define GPIB_MARKER_STATUS                ":MARK1:STAT?"
#define GPIB_RESET                        "*RST;"
#define GPIB_SCOPE_ACQUIRE                ":SCOP:ACQ1(@%s);"
#define GPIB_SCOPE_AMPLITUDE              ":SCOP:VAMP(@%d)?"
#define GPIB_SCOPE_AVERAGE                ":SCOP:VAV(@%d)?"
#define GPIB_SCOPE_AUTO                   ":SCOP:AUTO(@%s);"
#define GPIB_SCOPE_BASE                   ":SCOP:VBAS(@%d)?"
#define GPIB_SCOPE_CHANNEL_OFFSET         ":SCOP:CHAN%d:OFF%f;"
#define GPIB_SCOPE_CLEAR                  ":SCOP:CLE;"
#define GPIB_SCOPE_DISPLAY_INPUT_DIFF     ":SCOP:DISP:INPDIFF;"
#define GPIB_SCOPE_DISPLAY_INPUT_NEG      ":SCOP:DISP:INPNEG;"
#define GPIB_SCOPE_DISPLAY_INPUT_POS      ":SCOP:DISP:INPPOS;"
#define GPIB_SCOPE_DISPLAY_AVERAGES       ":SCOP:DISP:AVER1;"
#define GPIB_SCOPE_MAX                    ":SCOP:VMAX(@%d)?"
#define GPIB_SCOPE_MID                    ":SCOP:VMID(@%d)?"
#define GPIB_SCOPE_MIN                    ":SCOP:VMIN(@%d)?"
#define GPIB_SCOPE_OVERSHOOT              ":SCOP:OVER(@%d)?"
#define GPIB_SCOPE_PEAK                   ":SCOP:VPP(@%d)?"
#define GPIB_SCOPE_RMS                    ":SCOP:VRMS(@%d)?"
#define GPIB_SCOPE_TIMEBASE_DELAY         ":SCOP:TIM:DEL%ld;"
#define GPIB_SCOPE_TIMEBASE_RANGE         ":SCOP:TIM:RANG%ld;"
#define GPIB_SCOPE_TIME_FALL              ":SCOP:FALL(@%d)?"
#define GPIB_SCOPE_TIME_RISE              ":SCOP:RIS(@%d)?"
#define GPIB_SCOPE_TOP                    ":SCOP:VTOP(@%d)?"
#define GPIB_SCOPE_TRIGGER_CHANNEL        ":SCOP:TRIG:CHAN%ld;"
#define GPIB_SCOPE_TRIGGER_LEVEL          ":SCOP:TRIG:LEV%f;"
#define GPIB_SCOPE_TRIGGER_LEVEL_AUTO     ":SCOP:TRIG:LEVAUTO;"
#define GPIB_SCOPE_TRIGGER_SLOPE_NEGATIVE ":SCOP:TRIG:SLOPNEG;"
#define GPIB_SCOPE_TRIGGER_SLOPE_POSITIVE ":SCOP:TRIG:SLOPPOS;"
#define GPIB_SCOPE_UNDERSHOOT             ":SCOP:UND(@%d)?"
#define GPIB_SRE_255                      "*SRE255;"
#define GPIB_SYSTEM_COMPATIBLE_OFF        ":SYST:COMPOFF;"
#define GPIB_SYSTEM_ENDIAN_BIG            ":SYST:ENDBIG;"
#define GPIB_SYSTEM_HEADER_OFF            ":SYST:HEADOFF;"
#define GPIB_SYSTEM_INPUTS                ":SYST:INPUTS?"
#define GPIB_SYSTEM_RESET                 ":SYST:RESET;"
#define GPIB_TST                          "*TST;"

// Data pointers
#define measure(x)                        (sia->DataMeasure(x))
#define jitter(x)                         (measure(x)->DataJitter())
#define known(x)                          (measure(x)->DataKnown())
#define random(x)                         (measure(x)->DataRandom())
#define scope(x)                          (measure(x)->DataScope())
#define times(x)                          (measure(x)->DataTime())
#define pattern(x)                        (measure(x)->DataPattern())

// PM50
#define PM50_ON                           0x10

// SCOPE
#define SCOPE_VOLTAGE_MEASURES            11
#define SCOPE_TIME_MEASURES               2  
#define SCOPE_MEASURES                    (SCOPE_VOLTAGE_MEASURES+SCOPE_TIME_MEASURES)




//---------------------------------------------------------------------------------------------------------------------------------------------------
// ENUMS
//---------------------------------------------------------------------------------------------------------------------------------------------------
// Status modes
enum
{
  IDLE = 0,
  MEASURE_STARTED,
  MEASURE_FINISHED,
  RESULTS_AVAILABLE
};

// Measure modes
enum
{
  UNDEFINED_MEASURE   = 0,
  JITTER_MEASURE,
  KNOWN_PATTERN_MEASURE,
  RANDOM_DATA_MEASURE,
  SCOPE_MEASURE,
  TIME_MEASURE
};

// Time measurements            
enum
{
  FUNC_TPD_PP = 1,                // TPD +/+
  FUNC_TPD_MM,                    // TPD -/-
  FUNC_TPD_PM,                    // TPD +/-
  FUNC_TPD_MP,                    // TPD -/+
  FUNC_TT_P,                      // Rising edge
  FUNC_TT_M,                      // Falling Edge
  FUNC_PW_P,                      // Positive pulse width
  FUNC_PW_M,                      // Negative pulse width
  FUNC_PER,                       // Period positive
  FUNC_FREQ,                      // Frequency
  FUNC_PER_M                      // Period negative
};

// Slope modes
enum
{
  EDGE_FALL = 0,
  EDGE_RISE
};

// Arming modes
enum
{
  ARM_EXTRN = 0,                  // External arm
  ARM_START,                      // Arm on start
  ARM_STOP                        // Arm on stop
};                              

// DCOM Tail-Fits
enum
{
  DCOM_NONE = 0,
  DCOM_AUTO,
  DCOM_FIT3,
  DCOM_FIT5,
  DCOM_FIT9,
  DCOM_FIT17,
  DCOM_ALL
};

// RAND Tail-Fits
enum
{
  RAND_AUTO = 0,
  RAND_FIT3,
  RAND_FIT5,
  RAND_FIT9,
  RAND_FIT17
};

// RAND Auto %
enum
{
  RAND_PCNT5 = 0,
  RAND_PCNT10,
  RAND_PCNT25,
  RAND_PCNT50
};

// PARM Pulse Find Mode
enum
{
  PCNT_5050 = 0,
  PCNT_1090,
  PCNT_9010,
  PCNT_USER,
  PCNT_2080,
  PCNT_8020
};

// scope input modes
enum
{
  INPUT_POS = 0,
  INPUT_NEG,
  INPUT_DIFF
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// DATA STRUCTS
//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
// PARM
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  long    lFuncNum;               // Function to measure                    
  long    lChanNum;               // Channel to measure                     
  long    lStrtCnt;               // Channel start count                    
  long    lStopCnt;               // Channel stop count                     
  long    lSampCnt;               // Sample size                            
  long    lPadLoc1;               //
  double  dStrtVlt;               // Start voltage                          
  double  dStopVlt;               // Stop voltage                           
  long    lExtnArm;               // Arm when external is selected          
  long    lPadLoc2;               //
  long    lOscTrig;               // O-scope trigger                        
  long    lOscEdge;               // O-scope rise/fall trig                 
  long    lFiltEnb;               // Filter enable                          
  long    lPadLoc3;               //
  double  dFiltMin;               // Filter minimum                         
  double  dFiltMax;               // Filter maximum                         
  long    lAutoArm;               // Auto arm enable/mode                   
  long    lArmEdge;               // Arm rise/fall edge                     
  long    lGatEdge;               // Gate rise/fall edge                    
  long    lPadLoc4;               //
  double  dArmVolt;               // Arm user voltage                       
  double  dGatVolt;               // Gate voltage                           
  long    lGateEnb;               // Enable gating                          
  long    lCmdFlag;               // Command flag for timestamping, etc..   
  long    lFndMode;               // Pulse find mode                        
  long    lFndPcnt;               // Pulse find percent                     
  long    lPadLoc5;               //
  long    lPadLoc6;               //
  long    lPadLoc7[2][6];         //
  long    lTimeOut;               // Timeout in sec's, if negative it's ms  
  long    lArmMove;               // Arming delay in steps [can be +/-]     
  long    lDsmChan[2];            // DSM channel select                     
} PARM;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SPEC
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  long    lSampCnt;               // Sample size to use                     
  long    lPad1;                  //
  double  dMaxSerr;               // LIM_ERROR if this std. error exceeded  
  long    lPtnReps;               // Patterns to sample across              
  long    lPad2;                  //
} SPEC;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// PATN
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  char    *bHex;                  // Pointer to raw hex data                
  long    *iPos;                  // Pointer to run length encoded data     
  long    *iCnt;                  // Pointer to start/stop counts to use    
  double  *dCal;                  // Pointer to calibration data if present 
  long    lLpat;                  // The length of pattern in UI            
  long    lEpat;                  // The edge count of pattern pos or neg   
  double  dCalUI;                 // Cal data taken at this unit interval   
} PATN;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// DDJT
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  double  dMean;                  // Average value for this span            
  double  dVars;                  // Variance value for this span           
  double  dMini;                  // Minimum value for this span            
  double  dMaxi;                  // Maximum value for this span            
  double  dDdjt;                  // Static displacement for this span (UI) 
  double  dFilt;                  // DDJT after LPF is applied (UI)         
  long    lNumb;                  // Number of measures in this span        
  long    lPad1;                  //
} DDJT;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// PLTD
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  double *dData;                  // Pointer to y-axis data array           
  long    lNumb;                  // Number of valid data points            
  long    lRsvd;                  // Used to track memory allocation        
  long    lPad1;                  //
  double  dXmin;                  // Min X-axis values for ends of data array   
  double  dXmax;                  // Max X-axis values for ends of data array   
  double  dYmin;                  // Min values in y-axis data array    
  double  dYmax;                  // Max values in y-axis data array    
  double  dYavg;                  // Average value for data array  
  double  dYstd;                  // 1-Sigma value for data array  
  long    lXminIndx;              // Used by histograms to indicate         
  long    lXmaxIndx;              // location of first and last valid bins  
  long    lYminIndx;              // Indicates the location where the       
  long    lYmaxIndx;              // min/max values occur in data array     
  double  dAltXmin;               // Alternate Min X-axis value, if applicable 
  double  dAltXmax;               // Alternate Max X-axis value, if applicable 
} PLTD;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// FFTS
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  long    lWinType;               // Window type, use FFT constants above
  long    lPadMult;               // Power of 2 to use for padding (0 - 5)
  double  dCtrFreq;               // Frequency to assess yavg in plot array
  double  dRngWdth;               // Width over which to assess yavg
  double  dAlphFct;               // Alpha factor for Kaiser-Bessel window
} FFTS;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// BECT
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  long    lFrameNo;               // 20-bit frame
  long    lExpBits;               // Good data bits
  long    lErrBits;               // Bit mask of errors
  long    lPadLoc1;               // 
  double  dLoopCnt;               // Pattern loop count
} BECT;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SIDE
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  double  dCoef[3];               // Used by WavGetTfit() to generate idealized tail-fit curves
  double  dDjit;                  // Deterministic jitter, this side only
  double  dRjit;                  // Random jitter, this side only
  double  dChsq;                  // ChiSquare indicator, goodness of fit
  double  dLoValu;                // Low Xval range over which tail was fitted
  double  dHiValu;                // High Xval range over which tail was fitted
  double  dMuValu;                // Projected Xval where mu was determined
  double  dEftvDj;                // Effective jitter DJ if calculated
  double  dEftvRj;                // Effective jitter RJ if calculated
  double  dTjit;                  // Total jitter, calculated from bathtub
} SIDE;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// TFIT
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  long    lGood;                  // Flag to indicate successful tail-fit
  long    lPad1;                  //
  SIDE    tL;                     // Individual left tail-fit data
  SIDE    tR;                     // Individual right tail-fit data
  double  dDjit;                  // Deterministic jitter, from both sides
  double  dRjit;                  // Random jitter, average from both sides
  double  dTjit;                  // Total jitter, calculated from bathtub
} TFIT;

  
//---------------------------------------------------------------------------------------------------------------------------------------------------
// DCOM
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  // Input parameters
  PARM    tParm;                  // Contains acquisition parameters
  char    sPtnName[128];          // Name of pattern file to be used
  long    lAcqMode;               // Mask defining modes for RJ+PJ acquire Bit3:PW- Bit2:PW+ Bit1:Per- Bit0:Per+
  long    lRndMode;               // Enable random mode, auto-arming only
  long    lQckMode;               // Enable quick mode, external arm only
  long    lIntMode;               // Interpolation mode, non-zero is linear
  long    lGetRate;               // If non-zero Bit Rate will be measured. Not valid for random mode
  long    lTailFit;               // Count of tailfits, see constants above. Not valid when auto-arming
  long    lErrProb;               // Error probability for Total Jitter. Valid range is ( -1 to -16 )
  long    lPassCnt;               // Acquisitions so far, set to 0 to reset
  long    lFftAvgs;               // 2^fft_avgs averages used to smooth FFT
  long    lFitPcnt;               // Automode suceed %, see constants above
  SPEC    tRateInf;               // Parameters to acquire Bit Rate
  SPEC    tDdjtInf;               // Parameters to acquire DCD+DDJ
  SPEC    tRjpjInf;               // Parameters to acquire RJ+PJ
  double  dDdjtLpf;               // Low pass DCD+DDJ filter frequency. Negative disables
  double  dDdjtHpf;               // High pass DCD+DDJ filter frequency. Negative disables
  double  dRjpjFmn;               // Minimum integration limit for RJ+PJ. Negative disables
  double  dRjpjFmx;               // Maximum integration limit for RJ+PJ. Negative disables
  double  dBitRate;               // Bit Rate, may be specified or measured
  double  dCornFrq;               // Corner Frequency for RJ+PJ             
  long    lHeadOff;               // Header offset, external arming only    
  long    lFndEftv;               // Flag to attempt effective jitter calc  
  long    lMinEftv;               // Min probability for effective fit (default = -4)
  long    lMaxEftv;               // Max probability for effective fit (default = -12)
  long    lFiltEnb;               // Enable IDLE character insertion filter 
  long    lQckTjit;               // Enable Quick jitter mode
  long    lTfitCnt;               // Tail-fit count (default = 50000)
  
  // Output parameters
  long    lGood;                  // Flag indicates valid data in structure 
  PATN    tPatn;                  // Internal representation of pattern     
  double  dWndFact;               // internal
  long    lMaxStop;               // internal
  long    lCmpMode;               // internal
  long    lPosRoll;               // internal
  long    lNegRoll;               // internal
  long    lAdjustPW[2];           // internal
  DDJT   *tDdjtData;              // Raw DCD+DDJ measurements               
  long    lDdjtRsvd;              // Used to track memory allocation        
  double *dMeasData[2];           // Raw allmeas histogram when auto-arming 
  long    lMeasRsvd[2];           // Used to track memory allocation        
  double *dRjpjData[4];           // Raw variance data                      
  long    lRjpjRsvd[4];           // Used to track memory allocation        
  double *dTfitData[4];           // Raw tail-fit data if used              
  long    lTfitRsvd[4];           // Used to track memory allocation        
  long   *lPeakData[4];           // Tracks detected spikes in RJ+PJ data   
  long    lPeakNumb[4];           // Count of detected spikes               
  long    lPeakRsvd[4];           // Used to track memory allocation        
  double *dFreqData[4];           // Raw FFT output when averaging          
  long    lFreqRsvd[4];           // Used to track memory allocation        
  double *dTailData[4];           // Raw tailfit FFT output when averaging  
  long    lTailRsvd[4];           // Used to track memory allocation        
  long    lHits;                  // Total samples for DDJT+RJ+PJ combined  
  long    lPad2;                  //
  double  dDdjt;                  // DCD+DDJ jitter                         
  double  dRang;                  // Pk-Pk of allmeas histogram for auto-arm
  double  dRjit[4];               // Random jitter, for enabled modes       
  double  dPjit[4];               // Periodic jitter, for enabled modes     
  double  dTjit[4];               // Total jitter, for enabled modes        
  double  dEftvLtDj[4];           // Effective jitter when enabled          
  double  dEftvLtRj[4];           //
  double  dEftvRtDj[4];           //
  double  dEftvRtRj[4];           //
  PLTD    tRiseHist;              // DCD+DDJ histogram of rising edges      
  PLTD    tFallHist;              // DCD+DDJ histogram of falling edges     
  PLTD    tRiseMeas;              // Rising  allmeas histo. auto-arm only   
  PLTD    tFallMeas;              // Falling allmeas histo. auto-arm only   
  PLTD    tNormDdjt;              // DCD+DDJvsUI for external arming only   
  PLTD    tHipfDdjt;              // High Pass Filtered DCD+DDJvsUI         
  PLTD    tLopfDdjt;              // Low  Pass filtered DCD+DDJvsUI         
  PLTD    tBathPlot[4];           // Bathtub plots, for enabled modes       
  PLTD    tEftvPlot[4];           // Effective Bathtub plots, if enabled    
  PLTD    tSigmNorm[4];           // 1-Sigma plots, for enabled modes       
  PLTD    tSigmTail[4];           // 1-Sigma tail-fits, for enabled modes   
  PLTD    tFreqNorm[4];           // Frequency plots, for enabled modes     
  PLTD    tFreqTail[4];           // Tail-fit FFT plots, for enabled modes  
} DCOM;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// RAND
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  // Input parameters
  long    lCoun;                  // Count of tailfits, see constants above
  long    lPcnt;                  // Automode suceed %, see constants above
  DCOM    tDcom;                  // DCOM structure holds most information
                                  
  // Output parameters            
  long    lGood;                  // Flag indicates valid data in structure
  long    lPad1;                  //
  double  dDjit;                  // Deterministic jitter value
  double  dRjit;                  // Random jitter value
  double  dTjit;                  // Total jitter value
  PLTD    tSigmTail;              // 1-Sigma plot using tail-fits
} RAND;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// OSCI
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  // Input parameters
  PARM    tParm;                  // Contains acquisition parameters
  FFTS    tFfts;                  // FFT window and analysis parameters
  long    lStrt;                  // Start time (ps), 20,000 to 100,000,000
  long    lStop;                  // Stop time (ps),  20,000 to 100,000,000
  long    lIncr;                  // Time increment (ps), minimum is 10

  // Output parameters
  long    lGood;                  // Flag indicates valid data in structure
  PLTD    tTime[SIA_MAX_CHANS];   // Time domain plot of voltage data
  PLTD    tFreq[SIA_MAX_CHANS];   // Frequency domain plot of voltage data
  PLTD    tNorm[SIA_MAX_CHANS];   // Normal channel voltage data (3000 only)
  PLTD    tComp[SIA_MAX_CHANS];   // Complimentary  voltage data (3000 only)
} OSCI;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// HIST
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  // Input parameters
  PARM    tParm;                  // Contains acquisition parameters
  double  dUnitInt;               // Unit Interval to assess Total Jitter
  long    lPassCnt;               // Acquisitions so far, set to 0 to reset
  long    lErrProb;               // Error probability for Total Jitter
  long    lTailFit;               // If non-zero a tail-fit will be tried
  long    lForcFit;               // If non-zero use the force-fit method
  long    lMinHits;               // Minimum hits before trying tail-fit
  long    lFndEftv;               // Flag to attempt effective jitter calc
  long    lMinEftv;               // Min probability for effective fit: -4
  long    lMaxEftv;               // Max probability for effective fit: -12
  long    lAutoFix;               // If true perform a pulsefind as req'd
  long    lKeepOut;               // If non-zero use tailfit keep out below
  double  dKpOutLt;               // Keep out value for left side
  double  dKpOutRt;               // Keep out value for right side
  long    lPad0;                  //
  
  // Output parameters
  long    lGood;                  // Flag indicates valid data in structure
  long    lPad1;                  //
  long    lNormCnt;               // Number of hits in normal edge data
  double  dNormMin;               // Minimum value in normal edge data
  double  dNormMax;               // Maximum value in normal edge data
  double  dNormAvg;               // Average value of normal edge data
  double  dNormSig;               // 1-Sigma value of normal edge data
  long    lPad2;                  //
  long    lAcumCnt;               // Number of hits in accumulated edge data
  double  dAcumMin;               // Minimum value in accumulated edge data
  double  dAcumMax;               // Maximum value in accumulated edge data
  double  dAcumAvg;               // Average value of accumulated edge data
  double  dAcumSig;               // 1-Sigma value of accumulated edge data
  long    lBinNumb;               // (internal)
  long    lPad3;                  // (internal)
  double  dLtSigma[5];            // (internal)
  double  dRtSigma[5];            // (internal)
  double  dFreq;                  // (internal)
  PLTD    tNorm;                  // Histogram of previous acquisition
  PLTD    tAcum;                  // Histogram of all acquires combined
  PLTD    tMaxi;                  // Histogram of max across all acquires
  PLTD    tBath;                  // Bathtub curves determined from PDF
  PLTD    tEftv;                  // Effective Bathtub curves if enabled
  PLTD    tShrt;                  // Total Jitter for SHORT Cycles
  PLTD    tLong;                  // Total Jitter for LONG Cycles
  PLTD    tBoth;                  // Total Jitter for LONG & SHORT Cycles
  TFIT    tTfit;                  // Structure containing tail-fit info
} HIST;


//---------------------------------------------------------------------------------------------------------------------------------------------------
// JITT
//---------------------------------------------------------------------------------------------------------------------------------------------------
typedef struct
{
  // Input parameters
  PARM    tParm;                  // Contains acquisition parameters
  FFTS    tFfts;                  // FFT window and analysis parameters
  long    lIncStop;               // Increase stop count by this value
  long    lMaxStop;               // Maximum stop count to collect data
  long    lAutoFix;               // If true calculate the above parameters
  long    lPad1;
  double  dCornFrq;               // Corner Frequency for RJ+PJ
  double  dRjpjFmn;               // Minimum integration limit for RJ+PJ
  double  dRjpjFmx;               // Maximum integration limit for RJ+PJ
  long    lFftAvgs;               // 2^fft_avgs averages used to smooth FFT
  
  // Output parameters
  long    lGood;                  // Flag indicates valid data in structure
  double  dWndFact1Clk;           // (internal)
  double  dWndFactNClk;           // (internal)
  PLTD    tSigm;                  // Contains the 1-Sigma plot array
  PLTD    tPeak;                  // Contains the ( max - min ) plot array
  PLTD    tFft1;                  // Frequency plot data on 1-clock basis
  double  dPjit1Clk;              // Periodic jitter on 1-clk basis
  double  dRjit1Clk;              // Random jitter on 1-clk basis
  long   *lPeakData1Clk;          // Tracks detected spikes in RJ+PJ data
  long    lPeakNumb1Clk;          // Count of detected spikes
  long    lPeakRsvd1Clk;          // Used to track memory allocation
  long    lPad2;                  //
  PLTD    tFftN;                  // Frequency plot data on N-clock basis
  double  dPjitNClk;              // Periodic jitter on N-clk basis
  double  dRjitNClk;              // Random jitter on N-clk basis
  long   *lPeakDataNClk;          // Tracks detected spikes in RJ+PJ data
  long    lPeakNumbNClk;          // Count of detected spikes
  long    lPeakRsvdNClk;          // Used to track memory allocation
  long    lPad3;                  //
  double  dFreq;                  // Carrier frequency
} JITT;




//---------------------------------------------------------------------------------------------------------------------------------------------------
// CLASSES
//---------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------
// SiaJitter
//---------------------------------------------------------------------------------------------------------------------------------------------------
class SiaJitter
{
public:
  // init
  void          Init            (long d);

  // input set
  void          CornerFrequency (double d)          { m_data.dCornFrq = d; }
  void          FFTAverages     (long d)            { m_data.lFftAvgs = (d==1 ? 0 : (d==2 ? 1 : (d==4 ? 2 : (d==8 ? 3 : (d==16 ? 4 : 5))))); }
  
  // input read
  double        CornerFrequency ()                  { return m_data.dCornFrq; }
  long          FFTAverages     ()                  { return (1 << m_data.lFftAvgs); }
  
  // output set (SIM)
  void          Good            ()                  { m_data.lGood = 1; }
  void          Frequency       (double d)          { m_data.dFreq = d; }
  void          PJ              (double d)          { m_data.dPjit1Clk = d; }
  void          PJn             (double d)          { m_data.dPjitNClk = d; }
  void          RJ              (double d)          { m_data.dRjit1Clk = d; }
  void          RJn             (double d)          { m_data.dRjitNClk = d; }

  // output read
  bool          IsGood          ()                  { return m_data.lGood == 0 ? false : true; }
  double        Frequency       ()                  { return m_data.dFreq; } 
  double        PJ              ()                  { return m_data.dPjit1Clk; }
  double        PJn             ()                  { return m_data.dPjitNClk; }
  double        RJ              ()                  { return m_data.dRjit1Clk; }
  double        RJn             ()                  { return m_data.dRjitNClk; }

  // data pointer
  JITT*         Data            ()                  { return &m_data; }

private:
  JITT          m_data;
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SiaKnown
//---------------------------------------------------------------------------------------------------------------------------------------------------
class SiaKnown
{
public:
  // init
  void          Init            (long d);

  // input set
  void          AcquireMode     (long d)            { m_data.lAcqMode = d; }
  void          BitErrorRate    (long d)            { m_data.lErrProb = d; }
  void          BitRate         (double d)          { m_data.dBitRate = d; }
  void          BitRateSamples  (long d)            { m_data.tRateInf.lSampCnt = d; }
  void          CalcBitRate     (bool d)            { m_data.lGetRate = (d ? 1 : 0); }
  void          CornerFrequency (double d)          { m_data.dCornFrq = d; }
  void          DCDISISamples   (long d)            { m_data.tDdjtInf.lSampCnt = d; }
  void          FFTAverages     (long d)            { m_data.lFftAvgs = (d == 1 ? 0 : (d == 2 ? 1 : (d == 4 ? 2 : (d == 8 ? 3 : (d == 16 ? 4 : 5))))); }
  void          PatternFile     (char* d)           { strcpy(m_data.sPtnName, d); }
  void          QuickJitter     (bool d)            { m_data.lQckTjit = (d ? 1 : 0); }
  void          QuickMode       (bool d)            { m_data.lQckMode = (d ? 1 : 0); }
  void          RJPJSamples     (long d)            { m_data.tRjpjInf.lSampCnt = d; }
  void          TailFits        (long d)            { m_data.lTailFit = d; }
  
  // input read
  long          AcquireMode     ()                  { return m_data.lAcqMode; }
  long          BitErrorRate    ()                  { return m_data.lErrProb; }
  double        BitRate         ()                  { return m_data.dBitRate; }
  bool          CalcBitRate     ()                  { return m_data.lGetRate == 0 ? false : true; }
  long          BitRateSamples  ()                  { return m_data.tRateInf.lSampCnt; }
  double        CornerFrequency ()                  { return m_data.dCornFrq; }
  long          DCDISISamples   ()                  { return m_data.tDdjtInf.lSampCnt; }
  long          FFTAverages     ()                  { return (1 << m_data.lFftAvgs); }
  char*         PatternFile     ()                  { return m_data.sPtnName; }
  bool          QuickJitter     ()                  { return m_data.lQckTjit == 0 ? false : true; }
  bool          QuickMode       ()                  { return m_data.lQckMode == 0 ? false : true; }
  long          RJPJSamples     ()                  { return m_data.tRjpjInf.lSampCnt; }
  long          TailFits        ()                  { return m_data.lTailFit; }
  
  // output set (SIM)
  void          Good            ()                  { m_data.lGood = 1; }
  void          TJ              (long n, double d)  { m_data.dTjit[n] = d; }
  void          RJ              (long n, double d)  { m_data.dRjit[n] = d; }
  void          PJ              (long n, double d)  { m_data.dPjit[n] = d; }
  void          DDJ             (double d)          { m_data.dDdjt = d; }

  // output read
  bool          IsGood          ()                  { return m_data.lGood == 0 ? false : true; }
  double        TJ              (long n)            { return m_data.dTjit[n]; }
  double        RJ              (long n)            { return m_data.dRjit[n]; }
  double        PJ              (long n)            { return m_data.dPjit[n]; }
  double*       TJ              ()                  { return m_data.dTjit; }
  double*       RJ              ()                  { return m_data.dRjit; }
  double*       PJ              ()                  { return m_data.dPjit; }
  double        DDJ             ()                  { return m_data.dDdjt; }

  // data pointer
  DCOM*         Data            ()                  { return &m_data; }

private:
  DCOM          m_data;
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SiaRandom
//---------------------------------------------------------------------------------------------------------------------------------------------------
class SiaRandom
{
public:
  // init
  void          Init            (long d);

  // input set
  void          BitErrorRate    (short d)           { m_data.tDcom.lErrProb = d; }
  void          BitRate         (double d)          { m_data.tDcom.dBitRate = d; }
  void          CornerFrequency (double d)          { m_data.tDcom.dCornFrq = d; }
  void          Samples         (long d)            { m_data.tDcom.tRateInf.lSampCnt = d; }
  void          TailFits        (short d)           { m_data.lCoun = d; }
               
  // input read
  long          BitErrorRate    ()                  { return m_data.tDcom.lErrProb; }
  double        BitRate         ()                  { return m_data.tDcom.dBitRate; }
  double        CornerFrequency ()                  { return m_data.tDcom.dCornFrq; }
  long          Samples         ()                  { return m_data.tDcom.tRateInf.lSampCnt; }
  long          TailFits        ()                  { return m_data.lCoun; }
  
  // output set (SIM)
  void          Good            ()                  { m_data.tDcom.lGood = 1; }
  void          TJ              (double d)          { m_data.dTjit = d; }
  void          RJ              (double d)          { m_data.dRjit = d; }
  void          DJ              (double d)          { m_data.dDjit = d; }

  // output read
  bool          IsGood          ()                  { return m_data.tDcom.lGood == 0 ? false : true; }
  double        TJ              ()                  { return m_data.dTjit; }
  double        RJ              ()                  { return m_data.dRjit; }
  double        DJ              ()                  { return m_data.dDjit; }

  // m_data pointer
  RAND*         Data            ()                  { return &m_data; }

private:
  RAND          m_data;
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SiaScope
//---------------------------------------------------------------------------------------------------------------------------------------------------
class SiaScope
{
public:
  // init
  void          Init            (long d);

  // input set
  void          Auto            (bool d)            { m_auto = d; }
  void          Delay           (double d)          { m_delay = d; }
  void          Input           (short d)           { m_input = d; }
  void          Offset          (double d)          { m_offset = d; }
  void          Range           (double d)          { m_range = d; }
  
  // input read
  double        Delay           ()                  { return m_delay; }
  short         Input           ()                  { return m_input; }
  bool          Auto            ()                  { return m_auto; }
  double        Offset          ()                  { return m_offset; }
  double        Range           ()                  { return m_range; }
  
  // output set
  void          Read            (short n)           { m_read[n] = true; }
  void          Result          (short n, double d) { m_result[n] = d; }

  // output read
  bool*         Read            ()                  { return m_read; }
  bool          IsRead          (short n)           { return m_read[n]; }
  double        Result          (short n)           { return m_result[n]; }

  // data pointer
  OSCI*         Data            ()                  { return &m_data; }

private:
  OSCI          m_data;
  bool          m_auto;
  double        m_delay;
  double        m_offset;
  double        m_range;
  short         m_input;
  bool          m_read[SCOPE_MEASURES];
  double        m_result[SCOPE_MEASURES];
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SiaTime
//---------------------------------------------------------------------------------------------------------------------------------------------------
class SiaTime
{
public:
  // init
  void          Init            (long d, long n);

  // input set
  void          Reference       (short d)           { m_reference = d; }
  void          MeasureType     (short d)           { m_data.tParm.lFuncNum = d; }

  // input read
  long          MeasureType     ()                  { return m_data.tParm.lFuncNum; }
  long          Reference       ()                  { return m_reference; }

  // output set
  void          Result          (double d)          { m_result = d; }

  // output read
  double        Result          ()                  { return m_result; }

  // data pointer
  HIST*         Data            ()                  { return &m_data; }

private:
  HIST          m_data;
  short         m_reference;
  double        m_result;
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SiaPattern
//---------------------------------------------------------------------------------------------------------------------------------------------------
class SiaPattern
{
public:
  // init
  void          Init            ();

  // input set
  void          Delay           (double d)          { m_delay = d; }
  void          EdgeCount       (long d)            { m_edge_count = d; }
  void          PatternFile     (char *d)           { strcpy(m_pattern, d); }
  
  // input read
  double        Delay           ()                  { return m_delay; }
  long          EdgeCount       ()                  { return m_edge_count; }
  char*         PatternFile     ()                  { return m_pattern; }
  
private:
  char          m_pattern[128];                     // Pattern file name
  double        m_delay;                            // Delay (Fine + Coarse)
  long          m_edge_count;                       // Edge count
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// SiaMeasure
//---------------------------------------------------------------------------------------------------------------------------------------------------
class SiaMeasure
{
public:
  // constructor
                SiaMeasure      ();

  // current measure
  short         Measure         ()                  { return m_measure; }
  void          NoMeasure       ()                  { m_measure = UNDEFINED_MEASURE; NoResults(); }
  void          Jitter          (long d);
  void          KnownPattern    (long d);
  void          RandomData      (long d);
  void          Scope           (long d);
  void          Time            (long d, long n);
  bool          IsNoMeasure     ()                  { return (m_measure == UNDEFINED_MEASURE); }
  bool          IsJitter        ()                  { return (m_measure == JITTER_MEASURE); }
  bool          IsKnownPattern  ()                  { return (m_measure == KNOWN_PATTERN_MEASURE); }
  bool          IsRandomData    ()                  { return (m_measure == RANDOM_DATA_MEASURE); }
  bool          IsScope         ()                  { return (m_measure == SCOPE_MEASURE); }
  bool          IsTime          ()                  { return (m_measure == TIME_MEASURE); }

  // channels
  void          Channels        (char *d)           { strcpy(m_channels, d); }
  char*         Channels        ()                  { return m_channels; }
  
  // input set
  void          ArmChannel      (long d)            { Parm()->lExtnArm = d; }
  void          ArmEdge         (long d)            { Parm()->lArmEdge = d; }
  void          ArmMode         (long d)            { Parm()->lAutoArm = d; }
  void          ArmLevel        (double d)          { Parm()->dArmVolt = d; }
  void          ArmDelay        (double d)          { Parm()->lArmMove = (long)((d - 20e-9) * 40e9); }
  void          Channel         (long d)            { Parm()->lChanNum = d; }
  void          Level           (double d)          { Parm()->dStrtVlt = d; Parm()->dStopVlt = d; }
  void          PM50            (bool d)            { Parm()->lCmdFlag = (d ? Parm()->lCmdFlag | 0x0010 : Parm()->lCmdFlag & (~0x0010)); }
  void          PulseFindAuto   (bool d)            { Parm()->lFndPcnt = (d ? PCNT_5050 : PCNT_USER); }
  void          RiseFall        (short d)           { m_rise_fall = d ;}

  // input read
  long          ArmChannel      ()                  { return Parm()->lExtnArm; }
  long          ArmEdge         ()                  { return Parm()->lArmEdge; }
  long          ArmMode         ()                  { return Parm()->lAutoArm; }
  double        ArmLevel        ()                  { return Parm()->dArmVolt; }
  double        ArmDelay        ()                  { return ((double)(Parm()->lArmMove) / 40.0 + 20.0) * 1e-9; }
  long          Channel         ()                  { return Parm()->lChanNum & 0x0000FFFF; }
  double        Level           ()                  { return Parm()->dStrtVlt; }
  bool          PM50            ()                  { return ((Parm()->lCmdFlag) & 0x0010) == 0 ? false : true; }
  bool          PulseFindAuto   ()                  { return Parm()->lFndPcnt == PCNT_USER ? false : true; }
  short         RiseFall        ()                  { return m_rise_fall; }

  // output
  void          Available       ()                  { m_results = true; }
  void          NoResults       ()                  { m_results = false; }
  bool          IsAvailable     ()                  { return m_results; }

  // pulse find
  void          PulseFind       (bool d)            { m_pulse_find = d; }
  bool          PulseFind       ()                  { return m_pulse_find; }

  // pointer to data
  SiaJitter*    DataJitter      ()                  { return &(m_data.siaJitter); }
  SiaKnown*     DataKnown       ()                  { return &(m_data.siaKnown); }
  SiaRandom*    DataRandom      ()                  { return &(m_data.siaRandom); }
  SiaScope*     DataScope       ()                  { return &(m_data.siaScope); }
  SiaTime*      DataTime        ()                  { return &(m_data.siaTime); }
  SiaPattern*   DataPattern     ()                  { return &siaPattern; }
  void*         Data            ()                  { return IsJitter()       ? (void *)(DataJitter()->Data())    :
                                                             IsKnownPattern() ? (void *)(DataKnown()->Data())     :
                                                             IsRandomData()   ? (void *)(DataRandom()->Data())    :
                                                             IsScope()        ? (void *)(DataScope()->Data())     :
                                                             IsTime()         ? (void *)(DataTime()->Data())      : NULL; }
  short         DataSize        ()                  { return IsJitter()       ? sizeof(JITT) :
                                                             IsKnownPattern() ? sizeof(DCOM) :
                                                             IsRandomData()   ? sizeof(RAND) :
                                                             IsScope()        ? sizeof(OSCI) :
                                                             IsTime()         ? sizeof(double) : 0; }
  short         DataLength      ()                  { return ((short)(log10(DataSize()))+1); }

private:
  // pointer to PARM
  PARM*         Parm            ()                  { return IsRandomData() ? (PARM *)(&(((RAND *)(Data()))->tDcom.tParm)) : (PARM *)Data(); }

  // data
  short         m_measure;                          // Measure type
  char          m_channels[25];                     // List of channels with same set
  bool          m_results;                          // Results available
  bool          m_pulse_find;                       // Pulse Find mode
  short         m_rise_fall;                        // Rise/Fall time percentage
  union
  {
    SiaJitter   siaJitter;
    SiaKnown    siaKnown;
    SiaRandom   siaRandom;
    SiaScope    siaScope;
    SiaTime     siaTime;
  } m_data;                                         // Measure data structure
  SiaPattern    siaPattern;                         // Pattern marker data structure
};


//---------------------------------------------------------------------------------------------------------------------------------------------------
// Sia
//---------------------------------------------------------------------------------------------------------------------------------------------------
class Sia
{
public:
  // constructor
                Sia             ();
  
  // initialization
  int           Init            (short d1, short d2);

  // gpib
  int           Get             ();
  int           Query           (char *d);
  int           Send            (char *d1, short d2 = 0);
  int           SerialPoll      (unsigned char *d1, short d2 = 0, double d3 = GPIB_TIMEOUT);
  int           Wait            (double d = GPIB_TIMEOUT);

  // channels
  short         Channels        ()                  { return m_channels; }
  bool          Channel         (short d)           { return m_channel[d-1]; }

  // PM50
  short         PM50            ()                  { return m_pm50; }

  // command
  char*         Command         ()                  { return m_command; }
  char*         Command         (short d)           { return m_command+d; }
  void          Command         (char *d)           { strcpy(m_command, d); }
  void          CommandClear    ()                  { strcpy(m_command, ""); }
  void          CommandAppend   (const char *d)     { strcat(m_command, d); }
  short         CommandSize     ()                  { return m_command_size; }
  void          CommandSize     (short d)           { m_command_size = d; }

  // measure
  short         Measure         ()                  { return m_measure; }
  void          Measure         (short d)           { m_measure = d; }
  void          NoMeasure       ()                  { m_measure = UNDEFINED_MEASURE; }
  bool          IsNoMeasure     ()                  { return (m_measure == UNDEFINED_MEASURE); }
  bool          IsJitter        ()                  { return (m_measure == JITTER_MEASURE); }
  bool          IsKnownPattern  ()                  { return (m_measure == KNOWN_PATTERN_MEASURE); }
  bool          IsRandomData    ()                  { return (m_measure == RANDOM_DATA_MEASURE); }
  bool          IsScope         ()                  { return (m_measure == SCOPE_MEASURE); }
  bool          IsTime          ()                  { return (m_measure == TIME_MEASURE); }
  short*        MeasureChannel  ()                  { return m_measure_channels; }
  short         MeasureChannel  (short d)           { return m_measure_channels[d-1]; }

  // measure status
  void          Idle            ()                  { m_status = IDLE; }
  void          Started         ()                  { m_status = MEASURE_STARTED; }
  void          Finished        ()                  { m_status = MEASURE_FINISHED; }
  void          Available       ()                  { m_status = RESULTS_AVAILABLE; }
  bool          IsIdle          ()                  { return (m_status == IDLE); }
  bool          IsStarted       ()                  { return (m_status == MEASURE_STARTED); }
  bool          IsFinished      ()                  { return (m_status == MEASURE_FINISHED); }
  bool          IsAvailable     ()                  { return (m_status == RESULTS_AVAILABLE); }

  // result
  char*         Result          ()                  { return m_result; } 
  char*         Result          (short d)           { return m_result+d; } 
  void          Result          (char *d)           { strcpy(m_result, d); }
  short         BufferSize      ()                  { return m_buffer_size; }

  // pointer to measure data (per channel)
  SiaMeasure*   DataMeasure     (short d)           { return &m_sia_measure[d-1]; }

  // debug
  void          Debug           (bool d)            { m_debug = d; }
  bool          Debug           ()                  { return m_debug; }

private:
  // channels
  bool          m_channel[SIA_MAX_CHANS];           // Available channels
  short         m_channels;                         // # of channels available
  short         m_pm50;                             // PM50 channel (0 = unavailable)

  // command
  char          m_command[GPIB_BUFFER];             // Command
  short         m_command_size;                     // Command size

  // measure
  short         m_measure;                          // Current measure type
  SiaMeasure    *m_sia_measure;                     // Measure data (per channel)
  short         *m_measure_channels;                // List of channels in current measure
  short         m_status;                           // Status of current measure

  // gpib
  OP_BUS        *m_gpib;                            // GPIB pointer

  // result
  char          *m_result;                          // Read buffer
  short         m_buffer_size;                      // Buffer size

  // debug
  bool          m_debug;                            // Debug mode
};




//---------------------------------------------------------------------------------------------------------------------------------------------------
// PROTOTYPES 
//---------------------------------------------------------------------------------------------------------------------------------------------------
// common
void  CopyResults           (const unsigned short *channel, const unsigned short channels, short measure = 0);
void  PARMDefaults          (PARM *parm);
int   ParseChannels         (const unsigned short *channel, const unsigned short channels, char *m_measure_channels = NULL, short *m_list = NULL);
int   PushDouble            (double data);
int   PushDouble            (double *data, short n = 1);
void  SIA_DEBUG             (char *format, ...);

// m_status
void  arm_threshold_setup   (void);
void  channel_config        (void);
void  jitter_setup          (void);
void  jitter_results        (void);
void  known_pattern_setup   (void);
void  known_pattern_results (void);
void  random_data_setup     (void);
void  random_data_results   (void);
void  pattern_setup         (void);
void  scope_setup           (void);
void  scope_results         (void);
void  td                    (const char *data);
void  td                    (long data);
void  td                    (double data, char *unit, short digits = 3);
void  time_setup_results    (void);
void  th                    (const char *data, long color, short colspan = 1);

#endif

