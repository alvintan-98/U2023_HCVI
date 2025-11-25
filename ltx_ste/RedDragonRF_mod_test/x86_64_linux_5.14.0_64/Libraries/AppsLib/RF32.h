#include "RF32Globals.h"

#define TESTNUM_BASE_INCREMENT          1000

#define TESTNUM_QP_DIAGNOSTICS          10000000
#define TESTNUM_QP_MEAS_CONV_GAIN       11000000
#define TESTNUM_QP_IF_PATHS             12000000
#define TESTNUM_QP_DISCRIM              13000000
#define TESTNUM_QP_VECTOR               14000000

#define TESTNUM_QP_SOURCE               20000000
#define TESTNUM_QP_INPUT_DSA            21000000
#define TESTNUM_QP_OUTPUT_DSA           22000000
#define TESTNUM_QP_SOURCE_INPUT         23000000
#define TESTNUM_QP_NOISE_SOURCE         24000000
#define TESTNUM_QP_IF_DSA               25000000
#define TESTNUM_QP_AMP_CAL              26000000

#define TESTNUM_MUX_DIAGNOSTICS         40000000
#define TESTNUM_MUX_MODES               41000000
#define TESTNUM_MUX_GAIN                42000000
#define TESTNUM_MUX_DETECTORS           43000000
#define TESTNUM_MUX_INPUT_DSA           44000000
#define TESTNUM_MUX_OUTPUT_DSA          45000000
#define TESTNUM_MUX_ISOLATION           46000000
#define TESTNUM_MUX_VECTOR              47000000

#define TESTNUM_MSB_DIAGNOSTICS         50000000

#define TESTNUM_QP_MEAS_CONV_GAIN_8GHz  80000000
#define TESTNUM_MUX_GAIN_8GHz           90000000

#define SPEC_AN_GPIB_ADDR 18

enum RF_MODTEST_PWR_SENSOR_TYPE
{
    RF_MODTEST_NRPZ311,
    RF_MODTEST_URV5,
    RF_MODTEST_SPECAN
};

typedef EnumS<RF_MODTEST_PWR_SENSOR_TYPE> RFModTestPowerSensorTypeS;

BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit);

double * readSRCFrequencies(int numCWFreqs, double startFreq, double stepFreq, double firstStepFreq,double  * cwFreq);

extern int numFreqs;

extern  int  ReadSrcFreqFile();
extern  int  ReadMSBFreqFile();
extern  int  ReadIFMatrixPaths();
extern  int  ReadMSBFreqFileGali();

extern double	freqArray[100];
extern float	loLimitArray[100];
extern float	hiLimitArray[100];

extern double * srcLimit[2];
extern double * msbLimit[2];
extern double * msbLimitGali[2];

extern double * srcFreq;
extern double * msbFreq;

extern int * brickNum;
extern int * inPath; 
extern int * outPath;
extern int * portNum;
extern bool * boolType;


typedef enum{RF32_7MHz_Diplexer, RF32_50MHz_Diplexer, RF32_200MHz_Diplexer, Bypass, RF32_1MHz_BPF,
                    RF32_25MHz_LPF, RF32_50MHz_LPF, RF32_100MHz_LPF, RF32_200MHz_LPF}RF32_IF_FILTER;

//extern int numFreqs;
extern int numIFPaths;

extern double * filterLimit[2];

//extern double * filterFreq;


extern int readFilterFrequencies(RF32_IF_FILTER filter);

extern double calCorrection(int numreadFilterFrequenciesCWFreqs, double startFreq, double stepFreq, double firstStepFreq,double  * corrLevel);

extern int  CalculateBin(int N,  double  Fs, double *Ftone);

//extern bool ContinueProg();

extern float hsbDigMeasure(double *toneFreq);
extern FloatS hsbDigMeasure_NoisePower(BoolS HSBDIG_PlotTime, BoolS HSBDIG_PlotFreq);


extern void QP_Get_LO_Settings(
        FloatS RF_Freq, 
        FloatS IF_Freq, 
        FloatS &LO_Freq,
        FloatS &LO_Level,
		BoolS  &LOLowFreq
		);


extern StringS GetSerialNum(UnsignedS Brick = 4, UnsignedS ModuleNum = 0x1);

extern BoolS BreakpointHere();

void RF_ModTest_Reset_RFTester();

void RF_ModTest_Reset_RF32Tester();

FloatS Power(int numPoints, FloatS1D inArray, double clkFreq, double chFreq);
FloatS dsptest_dual_raven_2(PinML pin, FloatS ClkRate, UnsignedS avg, BoolS debugPlot, FloatS inputFreq);

#define LOWLIM 0
#define HIGHLIM 1


