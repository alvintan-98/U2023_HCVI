/*
 * Copyright (c) 2003 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DSPHS_COMMON_H
#define DSPHS_COMMON_H

#include "MathLib.h"
#include "WriteDir.h"
#include "IDriver.h"
#include "../DigHsb/DigHsbBoard.h"
#include "../DigHsb/DigHsbIDriver.h"


#include "./AwgHsb/AwgHsbBoard.h"
#include "../AwgHsb/AwgHsbIDriver.h"

#include "../Sme/SmeIDriver.h"
#include "../Sme/SmeBox.h"
//#include "../Instruments/SPECTRUM_HPE4401B/SpectrumAnalyzer.h"
//#include "../Instruments/HP3458A/hp3458a.h"
// change revision HERE, add comment below
#define REVISION "1.00.03"
#define LAST_COMPILE __DATE__
/*
//=============================================
#define ARRAY_SIZE 10 * 1024 * 1024 + 1
static float fArray[ARRAY_SIZE]; // 
static float fArray2[ARRAY_SIZE]; //

// Global Variables
static  bool  g_testFailed;    // was extern  
static  int   g_dlogTestNum;
static  int   g_dlogSubTestNum;
static  int   g_maxErrors;

extern	UINT  g_initialized;

static  DWORD procId;               // needed to connect to the plotter

static  UINT  g_ccvStatus        = CCV_ABORTED;
static  UINT  g_firstBoardSlot   = 0;
static  UINT  g_slot             = 0;
// Mode Variables for Test Control
#define TEST_DIGHSB                 "TestDIGHSB"
#define FACTORY_TEST_MODE           "FactoryTestMode"
#define VERBOSE_MODE                "VerboseMode"
#define STOP_ON_ERROR               "StopOnError"
#define MAX_ERRORS                  "MaxErrors"
//==================================================
*/
// Test Result Definitions
#define TEST_SKIPPED		3
#define TEST_ABORTED		2
#define TEST_SUCCESS		1
#define TEST_FAILED 		0

#define	DIG_VER_RANGES		13
#define VER_FILTERS			5
#define	VER_RANGES			14
#define VER_POLES			3
#define VER_COAX			3
#define VER_DUT				6
#define EXT_FILT_INDEX      8


#define FACTORY_TEST_MODE	"FactoryTestMode"
#define VERBOSE_MODE		"VerboseMode"
#define STOP_ON_ERROR		"StopOnError"
#define MAX_ERRORS			"MaxErrors"

#define	OVI_SLOT			2
#define	HP34401_ADDR		22
#define SME_CLK				5

#define TEST_MARGIN			    0.200f
#define FACTORY_TEST_MARGIN     0.100f
#define MIN_FS_SEP_1VR_HI_Z     2.010f
#define MIN_FS_SEP_1VR_50OHM    1.010f
#define MIN_FS_DIFF_1VR_HI_Z    4.020f
#define MIN_FS_SEP_250mVR_HI_Z  0.505f
#define MAX_FS_SEN_1VR_HI_Z    -2.010f
#define MIN_FS_OS_HI_Z		    3.010f

#define DSPHS_CHAN_1  1
#define DSPHS_CHAN_2  2

#define DSPHS_CLKSEL_EXT_SYS	DSPHS_CLKSEL_1
#define DSPHS_CLKSEL_EXT_DUT	DSPHS_CLKSEL_2
#define DSPHS_CLKSEL_REF_DUT	DSPHS_CLKSEL_3

#define CONN_DUT_SE_P_A	1
#define CONN_DUT_SE_N_A	2
#define CONN_DUT_DIFF_A	3
#define CONN_DUT_SE_P_B	4
#define CONN_DUT_SE_N_B	5
#define CONN_DUT_DIFF_B	6

#define OFF_REF_DUT_A 1
#define OFF_REF_DUT_B 2

#define DIGHSB 1
#define AWGHSB 2

#define MEM_8M (8*1024*1024)
const float  DSP_PI = (4*atan(1.0));

// Global Variables
//extern UINT		g_dlogSubTestNum;
extern UINT			g_passFlag;
extern CCV_STATE	g_calState;
extern SYS_TYPE		sysType;

extern BOOL InitializeMeter(void);
struct XYM
		 {
		    double x;
			double y;
			double m;
		 };

struct poleStrs
		 {
			char *str;
			char *symbol;
		 };

// Constants
extern const char *ID_STR;
extern const char *OVI_PRES;
extern const char *OVI_CAL;
extern const char *WDS_PRES;
extern const char *SLOT_STR;
extern const char *FILTER_STR;
extern const char *RANGE_STR;
extern const char *OVI_FORCE_STR;
extern const char *DIGHS_MEAS_STR;
extern const char *OFFSET_STR;
extern const char *DC_FLAT_STR;
extern const char *COMPUTED_OFFSET;
extern const char *STATUS_STR[2];
extern const char *CAL_STATE_STR[6];
extern const struct poleStrs POLES[VER_POLES];
extern const char *FILTERS[VER_FILTERS];
extern const char *RANGES[VER_RANGES];
extern const char *DIG_RANGES[VER_RANGES];
extern const char *COAX_CONNECTION[VER_COAX];
extern const char *DUT_CONNECTION[VER_DUT];
extern const char *AWG_FILTERS[VER_FILTERS] ;
extern const DIGHSB_FILTER	FILTER_MAP[VER_FILTERS];
extern const DIGHSB_RANGE	RANGE_MAP[VER_RANGES];
//extern const DIGHSB_CONN_TYPE CONN_MAP[VER_POLES];
extern const DIGHSB_CONN_TYPE DIGHSB_COAX_MAP[VER_POLES];
extern const DIGHSB_CONN_TYPE DIGHSB_DUT_MAP[VER_DUT];
extern const AWGHSB_CONN_TYPE AWGHSB_COAX_MAP[VER_POLES];
extern const AWGHSB_CONN_TYPE AWGHSB_DUT_MAP[VER_DUT];
extern const AWGHSB_FILTER	AWG_FILTER_MAP[VER_FILTERS];

extern const struct XYM POLE_FACTORS[VER_POLES];
extern const STEPREG SBA_BUS_RELAY_MAP[VER_POLES];
extern const UINT OVI_CHAN_MAP[VER_POLES];
extern const float INPUT_RESISTANCE;
extern const ULONG START_ADDR;
extern const UINT DWELL_TIME;
extern const char *EXT_FILTER_CONN[EXT_FILT_INDEX];

extern const double DIG_PASS_BAND_FRQ[4];
extern const double AWG_PASS_BAND_FRQ[4];
extern const double DIGPASSBAND[4];
extern const double AWGPASSBAND[4];
typedef double doubleArray[10];
extern const double inFreqArray[10];
extern const char *COAX_CONNECTION[VER_COAX];
extern const char *DUT_CONNECTION[VER_DUT];
extern const DIGHSB_FILTER	FILTER_MAP[VER_FILTERS];
extern const DIGHSB_RANGE	DIGHSB_RANGE_MAP[VER_RANGES];

extern const DIGHSB_CONN_TYPE DIGHSB_DUT_MAP[VER_DUT];
extern const struct XYM POLE_FACTORS[VER_POLES];
extern const STEPREG SBA_BUS_RELAY_MAP[VER_POLES];
extern const UINT OVI_CHAN_MAP[VER_POLES];
extern const float INPUT_RESISTANCE;
extern const ULONG START_ADDR;
extern const UINT DWELL_TIME;
extern const char *EXT_FILTER_CONN[EXT_FILT_INDEX];

extern const double DIGPASSBAND[4];
extern const double AWGPASSBAND[4];
typedef double doubleArray[10];
extern const double inFreqArray[10];
extern const double normalizedArray[200];  // rer 

extern const double PASS_BAND_FRQ[4];
typedef double doubleArray[10];
extern const double inFreqArray[10];

extern const float AmpLoopBackLoLimit[VER_RANGES];
extern const float AmpLoopBackHiLimit[VER_RANGES]; 

extern const float AWGHSB_RANGE_MAP[VER_RANGES];

static char DIGHSBRANGE[14][80] = {"NONE","75mV","100mV","150mV","200mV","310mV","400mV","625mV","875mV","1_25V","1_75V",
											"2_5V","3_5V","5V"};

static char DigHsbCon[35][80] ={"NONE",
								"Input A SE +","Input A_SE -","Input A Balanced","Input A AC Coupled",
								"Input B SE +","Input B SE -","Input B Balanced","Input B AC Coupled",
								"ABUS SE +","ABUS SE -","ABUS Balanced","ABUS AC Coupled",
								"ABUS Kelvin SE +","ABUS Kelvin SE -","ABUS Kelvin Balanced","ABUS Kelvin AC Coupled",
								"CALBUS SE +","CALBUS SE -","CALBUS Balanced",
								"System Coax","User Coax","Cal Coax",
								"DUT_SE_P_A_ABUS_1","DUT_SE_N_A_ABUS_3","DUT_DIFF_A_ABUS_1_3",
								"DUT_SE_P_B_ABUS_1","DUT_SE_N_B_ABUS_3","DUT_DIFF_B_ABUS_1_3",
								"DUT_SE_P_A_ABUS_1_KELVIN","DUT_SE_N_A_ABUS_3_KELVIN","DUT_DIFF_A_ABUS_1_3_KELVIN",
								"DUT_SE_P_B_ABUS_1_KELVIN","DUT_SE_N_B_ABUS_3_KELVIN","DUT_DIFF_B_ABUS_1_3_KELVIN"
							   }; 
static char AwgHsbCon[31][80] ={"NONE",
								"DUT_SE_P_A","DUT_SE_N_A","DUT_DIFF_A",
								"DUT_SE_P_B","DUT_SE_N_B","DUT_DIFF_B",
								"ABUS_SE_P","ABUS_SE_N","ABUS_DIFF",
								"ABUS_SE_P_KV","ABUS_SE_N_KV","ABUS_DIFF_KV",
								"CAL_SE_P","CAL_SE_N","CAL_DIFF",
								"COAX_SYS","COAX_USER","COAX_CAL",
								"DUT_SE_P_A_ABUS_1","DUT_SE_N_A_ABUS_3","DUT_DIFF_A_ABUS_1_3",
								"DUT_SE_P_B_ABUS_1","DUT_SE_N_B_ABUS_3","DUT_DIFF_B_ABUS_1_3",
								"DUT_SE_P_A_ABUS_1_KV","DUT_SE_N_A_ABUS_3_KV","DUT_DIFF_A_ABUS_1_3_KV",
								"DUT_SE_P_B_ABUS_1_KV","DUT_SE_N_B_ABUS_3_KV","DUT_DIFF_B_ABUS_1_3_KV"
							   }; 
static char AwgHsbFilter[5][80] = {"NONE","100MHz","70MHz","50MHz","ByPass"};
// Exported functions common to project
unsigned int GetSlotNumber(int boardType);
void    folderGenerate(char *path, char *buffer, int boardType) ;
bool    getSerialAndVersion(int slot, int boardType);
void    printBoardInforToFile(int slot, FILE *fileHandle, int boardType);
void	ShowRevisionDetails(UINT awgHsSlot, UINT digHsSlot);
void	ShowTraceMessage   (const char *message, TRACE_MESSAGE_TYPE TypeID);
void    ShowTraceMessageString ( char *message, TRACE_MESSAGE_TYPE TypeID );
//int folderGenerate(char *buffer, int boardType) ;
//FILE *openSaveFile(char *fileSave);
FILE *openSaveFile(char *fileSave, char *path = NULL);
FILE *openFolderFileSave(int slot, char *infor1, int boardType);
int InitializeMeter (void);
UINT	GetAwgHsSlotNumber (void); 
UINT	GetAwgHsClkSlotNumber(void);
UINT	GetDigHsbSlotNumber (void);  //dighsb
UINT	GetDpcSlotNumber   (void);
UINT	GetDsqSlotNumber   (void);
void	SetInitialized	   (BOOL value);
BOOL	Initialized	(void);
void	SetPassFlag (BOOL value);
BOOL	GetPassFlag (void);
void	SetMaxErrors(void);
UINT	GetMaxErrors(void);
BOOL	ReadCompareReg (int slot, unsigned short address, unsigned short exp_data);
//float	MeasureError   (AWGHS_RANGE range, AWGHS_CONN_TYPE connectType, BOOL factoryTestMode);
void	SetupAwgHsClockSource(UINT awgHsSlot, UINT chan, float clkFreq);
void	DigHsMemInit      (UINT slot, UINT channel, UINT startAddr, UINT numPoints);
void	CreateSineWave    (int nPoints, int nCycles, float *waveChan);
void	CreateSquareWave  (int nPoints, float *waveChan);
void	CreateSawtoothWave(int nPoints, float *waveChan);
float	GetAvgDCVoltage(unsigned short numPoints, float *waveChan);
void	LogdBc (int inPoints, int refBin, float *timeArray, float *dBcArray);
void	LogdBm (int inPoints, float *timeArray ,float *dBmArray);
void	NormalizeData (float *dataArray, float *nDataArray, int numPoints);
float SFDR (int points, int toneBin, float percent, float *powerSpec);
float THD  (int points, int toneBin, int nHarmonics, float *powerSpec, int *outBinArray, float *outHarmArray);
float SINAD (int points, int toneBin, float *powerSpec);
float SNHR (int numPoints, int toneBin, float *magSpec, int startBin);//float *powerSpec)
//float SNHR  (int points, int toneBin,  float *powerSpec);
float ThidrOrderIntercept(int numPoints, int toneBin1, int toneBin2, float sampFreq, float *powerSpec);
float ThidrOrderIntercept_dBm(int numPoints, int toneBin1, int toneBin2, float sampFreq, float *powerSpec_dBm);
float SNHR_AROUND_TONE (int numPoints, int toneBin, float *magSpec, float percent);
void  TwoToneSource(int gpibGen1, int gpibGen2, float level1, double freq1, float level2, double freq2);

float FindRipple(int startBin, int PBBin, float *inArray, float *outArray);
float Find_dBPoint(int k, float PointdB, float *inArray, float *freqArray, float *dBPointArray,float *peakArray);
void ArrayAbsLocal(int inPoints, float *inArray ,float *outArray);
float Find_dBPointGeneric(int k, float PointdB, float *inArray, float *freqArray, float *peakArray, float *absdBArray);
float freq_dBPoint(int k, float dBPoint, float *indBArray, float *inFreqArray, float *outMinResult, int *outCount) ;


void SignalAnalysis(int numPoints, 
					int numCyclesIn, 
					float *inArray, 
					float clkFreq, 
					double chFreq, 
					float &outTHD_dB, 
					float &outSINAD_dB, 
					float &outSNHR_dB, 
					float &outsfdr_dB,
					float *pwrSpec,
					bool dataSave,
					char *fileSave);
void AC(int numPoints, int numCyclesIn, float *inArray, 
		float clkFreq, double chFreq, 	float &outTHD_dB, 
		float &outSINAD_dB, float &outSNHR_dB, float &outSFDR_dB, float *pwrSpec,
		bool dataSave,	char *fileSave);
void saveSpectrumFile(int numPoints, float *inArray, float clkFreq, double chFreq, 	char *fileN);
void DigHsbSamplingConfig(UINT digHsSlot,
						  UINT chan,
						  DIGHSB_CLKSEL clockSelect, 
						  DIGHSB_TRIGGER trigger,
						  ULONG startAddr,
						  UINT numPoints, 
						  UINT numCyclesIn, 
						  float clkFreq, 
						  double chFreq,
						  float *outDigHsWaveArray);

void DigHsbSamplingConfigBin(	UINT digHsSlot,
								UINT chan,
								DIGHSB_CLKSEL clockSelect, 
								DIGHSB_TRIGGER trigger,
								ULONG startAddr,
								UINT numPoints, 
								UINT numCyclesIn, 
								float clkFreq, 
								double chFreq,
								unsigned short *outDigHsWaveArray);

void AwgHsConfig(UINT awgHsSlot,
				 UINT chan,
				 AWGHS_OFFSET_REF offset,
				 AWGHS_RANGE range,
				 AWGHS_FILTER filter, 
				 float forceVolts,
				 float offSetVoltage, 
				 float factor,
				 AWGHS_CONN_TYPE connection);

void AwgHsWaveformSetup(UINT awgHsSlot,
						UINT chan,
						AWGHS_CLKSEL clockSelect,
						AWGHS_TRIGGER trigger,
						ULONG startAddr, 
						UINT numPoints, 
						UINT numCycles, 
						float clkFreq);

void AwgHsCleanup(UINT awgHsSlot, UINT chan); 
STISTATUS SmeSetOutputNew (UINT box, double frequency, float level);

int CalculateInputM (int N, double Fs,
					 double FtStart, double FtStop, 
					 double FtStep,int mArray[], double ftArray[]);

double CalculateFtone(int    N,  // (in)  number of samples
					  int    M,	 // (in)  bin number
					  double Fs);// (in)  sampling frequency

int CalculateBin(int    N, 	     // (in)    number of samples
				 double  Fs,	 // (in)    sampling frequency (in kHz)
				 double *Ftone); // (inout) desired tone frequency (in kHz)

void CalculateFs(int   N, 		 // (in)    number of samples
				 int  *M,  		 // (out)   bin number
				 double *Fs,	 // (inout) desire sampling frequency (in kHz)
				 double  Ftone); // (in)    input tone frequency (in kHz)


//===BEST FIT AND LINEAR SECTION============================================================ 
void Calculate_best_fit_linearization (float Xval[],	//input array
									   float Yval[],	//input array
									   float *slope,	//output
									   float *intercept,//output 
									   int numPoints);	//input 2^n

void Best_fit_slope_offset_f(float *best_fit_slope_offset,  //output [0]=slope(m), [1]=offset(b)
							 float *samples,				//input
							 int N );						//input 2^n

void Best_fit_slope_offset_d(double *best_fit_slope_offset, 
							 double *samples, 
							 int N );

void Calculate_best_fit_slope_offset (double *array, //input array
									  double *slope, //output slope
									  double *offset,//output offset 
									  int points);	 //input 2^n

void Best_fit_line_f (float *outResult,		//output array 
					  float *inData,		//input array 
					  int points );			//intput 2^n

void Best_fit_line_d (double *outResult,	//output array
					  double *inData,		//input array	
					  int points );			//input 2^n

void ADC_best_fit_analysis_f(unsigned long *isamples, int sampleSize,	//input interger array
							 float vp,					//max positive of the ramp 
							 float vm,					//max negative of the ramp
							 int points,				//size of an array
							 float *outResult );		//output result array

void ADC_best_fit_analysis_d(unsigned long *isamples, int sampleSize,
							 double vp, 
							 double vm, 
							 int points,  
							 double *outResult );

void Find_ADC_worst_inl_error_f(float *inl_results, 
								float *inl, 
								int sample_size ); 

void Find_ADC_worst_inl_error_d(double *inl_results, 
								double *inl,          
								int sample_size );
void ADC_best_fit_characterization_f(unsigned long *isamples, 
									 int sampleSize, float vp, 
									 float vm, int N, float *results, 
									 float *inl, float *dnl);



int searchElementUp(unsigned long *inArray, int count,unsigned long element);
int searchElementUp(long *inArray, int count, long element);
int searchElementUp(unsigned int *inArray, int count, unsigned int element);
int searchElementUp(int *inArray, int count, int element);

int searchElementDown(unsigned long *inArray, int count, unsigned long element);
int searchElementDown(long *inArray, int count, long element);
int searchElementDown(unsigned int *inArray, int count, unsigned int element);
int searchElementDown(int *inArray, int count, int element);
//===END BEST FIT AND LINEAR SECTION===============================================
//=================================================================================
void CosineGenLocal (int inPoints, int numCycles, float ampVpk, float phaseDegs, float *outArray );
BOOL AwgSourceWaveArrayToDig (int awgSlot, int awgChan, AWGHSB_CONN_TYPE awgConnect, double awgRange, AWGHSB_FILTER  awgFilter,
							  unsigned int awgN, double awgFs, double *toneArray, int *mArray, 
							  int digSlot, int digChan, DIGHSB_CONN_TYPE digConnect,DIGHSB_RANGE digRange,DIGHSB_FILTER digFilter,
							  unsigned int digN, double digFs, double *outLevelArray, 
                              float *thddB, float *sinaddB, float *snhrdB, float *sfdrdB, int sizeWaveArray, char *folderFileName);

//===COAXILAL SECTION================================================
#define J1  1	//1.6MHZ
#define J2  2	//6.4MHZ
#define J3  3	//10MHZ
#define J4  4	//16MHZ
#define J5  5	//25MHZ
#define J6  6	//40MHZ
#define J7  7	//64MHZ
#define J8  8	//100MHZ
void CoaxControlInit();
void CoaxControlDefault (unsigned int oviSlot);
void CoaxClear (unsigned int oviSlot);
void CoaxConnect(unsigned int oviSlot, unsigned int oviChan);
//===END COAXIAL SECTION=============================================
//===UTP AVERAGE=====================================================
void UTPAverage(int numUTP, int numPoints, float *inArray, float *outArray);
/*
void ArrayAbs (int inPoints, double *inArray ,double *outArray);
void ArrayAbs (int inPoints, float *inArray ,float *outArray);
void ArrayAbs (int inPoints, float *inArray ,double *outArray);
*/
float singleTonePhase(int N, int M, float *inArray, bool degree, bool unWrap);
void multiTonePhase(int N, int numTones, double sampleFreq,  float *inArray, float *outArray, float *outTone, bool degree, bool unWrap);
void groupDelay(int size, float *inArrayPhase, float *inArrayFreq, float *outGroupDelay, float *outfreqPoint);
void insertionLoss(int size, float *ArrayRef, float *ArrayMeas, float *outArray);
void idealSine(int inPoints, int bin, float*inArray , float *outArray);
float noisePower (int numPoints, int toneBin, float *magSpec, int startBin);

#endif