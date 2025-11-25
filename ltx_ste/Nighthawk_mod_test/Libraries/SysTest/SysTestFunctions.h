#ifndef _SYS_TEST_H_
#define _SYS_TEST_H_
#include "Unison.h"
#include "UnisonIncludeDiag.h"


#include <vector>


#define DEBUGGING if(1)

enum SOURCE_GAIN_PATH{SRC_PATH_THRU_THRU = 0, SRC_PATH_GAIN_THRU, SRC_PATH_THRU_GAIN, SRC_PATH_GAIN_GAIN, SRC_PATH_ISOLATION};
enum SOURCE_FILTER_PATH{SRC_PATH_105MHz_LP = 0, SRC_PATH_400MHz_LP, SRC_PATH_900MHz_LP, SRC_PATH_2500MHz_LP, SRC_PATH_6000MHz_LP};
enum RCV_SRC_PATH{RCV_SRC = 0, RCV_SRC_ISOLATION};
enum DigBBGainPath{DIG_BB_GAIN_1P55, DIG_BB_GAIN_4, DIG_BB_GAIN_16};
enum DigTerm{DIG_BB_HIZ, DIG_BB_LOZ};
enum SYNTH_POWER_LEVELS{
     M_4DBM = 0,  //source LO level
     M_1DBM = 1,
     P_2DBM = 2,
     P_5DBM = 3   //measure LO level
};
IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);
TMResultM CheckFPGA(void);
TMResultM NighthawkReadPowerStats();
TMResultM CheckBaseboardMemory(IntS NumAwgMemBlocks, IntS NumDigMemBlocks); 
void CheckAwgMemory(UnsignedS1D WriteAwgMemArray, unsigned NumAwgMemBlocks, unsigned AwgMemStartAddr, FloatS &numFails);
void CheckDigMemory(UnsignedS1D WriteDigMemArray, unsigned NumDigMemBlocks, unsigned DigMemStartAddr, FloatS &numFails);
TMResultM CheckAwgAdc(void); 
TMResultM CheckDigAdcBitsDiagR(FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio);
void CaptureDigitizerDiagPar(FloatS2D &digData2D, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, BoolS ShowPlot);
TMResultM CheckDigBBOffsetGain(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio);
TMResultM CheckDigBBOffsetGain_IO(UnsignedS1D &digOffset, FloatS1D &digForwardGain, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio);
TMResultM CheckDigIF(FloatS Fs, FloatS numPoints, UnsignedS numUtpAvgs, UnsignedS numDecRatio);
FloatS    CalculateLogDetectTemp(FloatS ADCfloat);
void SetCwSource(const PinM& sourcePin, const FloatS &rfLevelDbm, const FloatS &rfFreqHz);
FloatM MeasureCw(const PinM& measurePin, const FloatS &expectedRfLevelDbm, const FloatS &rfFreqHz);
void LoadAwgMemNco(UnsignedS numPoints, FloatS IawgMemValue, FloatS QawgMemValue);
void setAwgSourceUpconversion(UnsignedS nhBox, FloatS SourceFreq, UnsignedS sourceFilter, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold);
void SetAwgDcOutput(UnsignedS nhBox,FloatS VoltsIn, FloatS &VoltsOutI, FloatS &VoltsOutQ);
std::vector<double> BuildFreqList(bool BandFM, bool Band300_440, bool Band470_920, bool Band1p2_1p6, bool Band2p1_2p5, bool Band4p2_6 );
FloatS SetRcvSrcPathTest(const int portNumber, const FloatS &SRC_DSA_3, const double &rfLevel, const RCV_SRC_PATH &path );
//TMResultM AWGtoDIGLoopback ( PinM SrcPin, PinM MsrPin , PinM ClkPin );
TMResultM AWGtoDiagDIGLoopback ( PinM SrcPin, PinM MsrPin , PinM ClkPin );
//void SetSourceFilterTest(const RFBrickS brick, const double &frequency, const SOURCE_FILTER_PATH &path );
void setAwgNcoRFSource(FloatS SourceFreq, RFNHSourceFilterS sourceFilterI, RFNHSourceFilterS sourceFilterQ, FloatS BBfreq, FloatS Fs, UnsignedS numPoints, UnsignedS awgInterpolationRatio, BoolS awgZeroHold);
FloatS DIGBBmeasure ( PinM msrPin , PinM srcPin , FloatS toneFreq, FloatS DigRange1);
IntS CalculateBin (int N, double Fs, FloatS Ftone);
void SetAwgNco(UnsignedS nhBox, FloatS BBfreq, FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue);
void SetAwgBBOutput(UnsignedS nhBox, FloatS BBfreq);
TMResultM MeasureDigBBoutput(UnsignedS nhBox, FloatS BBfreq, RFNHDigBBGainS digBBGain, RFNHDigBBImpedanceS digBBImpedance, FloatS Fs, UnsignedS numPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq);
TMResultM TestAwgNco(FloatS awgFs, UnsignedS awgInterpolationRatio, BoolS awgZeroHold, FloatS IawgMemValue, FloatS QawgMemValue); 
void      CalcPowerFreq       (FloatS1D DigData,        FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio);
void      CalcPowerFreqComplex(FloatS1D DigDataComplex, FloatS &measPow, FloatS &measFreq, FloatS &measDigSnr, FloatS IFfreq, FloatS digFs, UnsignedS dignumPoints, FloatS numUtpAvgs, UnsignedS numDecRatio, FloatS NcoFreq, UnsignedS awgInterpolationRatio);
IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);
IntS PromptUserForOk(std::string message);
void SetSourceDsaAttenuation(FloatS Dsa1Atten, FloatS Dsa2Atten, FloatS Dsa3Atten);
void SetMeasureDsaAttenuation(FloatS ifAtten, FloatS rxAtten);
FloatS    CalculateRmsDetPow(FloatS ADCfloat);
TMResultM FEM_Src_DSA3Test(FloatS1D Freqs, FloatS portNumber);
TMResultS NHFemLoopbackConversionGainFilterFlatness(FloatS ifFreq, IntS portNumber, BoolS Debug, BoolS QuickMode, IntS SinglePortNum);
void ConnectToIfExternal();
#endif
