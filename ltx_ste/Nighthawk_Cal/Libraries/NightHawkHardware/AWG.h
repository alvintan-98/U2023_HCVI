
#ifndef _AWG_SIMPLE_H_
#define _AWG_SIMPLE_H_
#include "UnisonDiag.h"
//#include "Unison.h"
//#include "peekPoke.h"
//#include "ppCmds.h"
#include "InterfaceSwitcher.h"
#include "NightHawkControl.h"
#include <vector>

#define MAX_FULLSCALE_AMP_CODE 1023

typedef struct {
    std::string name;
    unsigned  *memptr;
    unsigned startAddr;
    unsigned len;
    std::string Ipattern;
    std::string Qpattern;
} Waveform;

enum DacChannel {DAC_I=0, DAC_Q, DAC_I_CORR, DAC_Q_CORR, DAC_CHAN_END};
enum DacMode {DAC_NORMAL, DAC_UPCONVERSION, DAC_DC};
enum UpconverterMode {POS_USB=1, POS_LSB, NEG_USB, NEG_LSB};
enum DacAdcConnection {DAC_CH1=0,DAC_CH2, DAC03p3, DAC01p8a, DAC01p8d, DAC13p3, DAC11p8a, DAC11p8d};

enum DacConnection {DAC_SRC, DAC_DUT, DAC_CAL};

class NhAwg
{
public:
    NhAwg();
    ~NhAwg();
    void ResetAll();
    void Initialize();

    void Connect(DacConnection conn);

    void Calibrate();

    //Some Lower Level Stuff
    void SetDDSFreq(double freq);
    void DacWrite(unsigned bank, unsigned reg, unsigned data);
    void DacWriteCorr(unsigned bank, unsigned reg, unsigned data);
    void SetSampleRate(FloatS FS);
    void PlayWaveform(FloatS1D iWaveform, FloatS1D qWaveform, unsigned loops);
    void PlayWaveform(FloatS1D iWaveform, FloatS1D qWaveform, FloatS WaveFS, unsigned loops);
    
    
    void SetInterpolationRatio(unsigned ratio);

    void StopWaveform();

    void SetPeakOutputVoltagePoly(DacChannel channel, FloatS Vpeak);

    void SetFullscaleCode(DacChannel channel, unsigned code);

    void SetOffsetVoltage(DacChannel channel, FloatS Voffset);


    void SetOffsetCode(DacChannel channel, unsigned code);

    void SetUpconverter(FloatS freq, UpconverterMode mode);
    FloatS SetNCOFreq(FloatS freq);  //Returns the actual frequency

    void SetAwgMode(DacMode mode);
    void SetStaticOutput(DacChannel channel, FloatS value); //Value is between 1.0 and -1.0
    
    void  ProgramStaticDCRegisters(DacChannel channel, FloatS value);
    void SetClockDelay(UnsignedS dataDelay, UnsignedS clockDelay);
    void SetCorrectionClockDelay(UnsignedS dataDelay, UnsignedS clockDelay);
    void SetupDac(DacMode mode);
    unsigned ReadADC(DacAdcConnection connection);
    double   ReadADCVoltage(DacAdcConnection connection);
    double   ReadADCVoltageCalibrated(DacAdcConnection connection, const double &slope, const double &intercept);

    void QuadraturePhaseCorrection(float phaseDegrees);
    void GainImbalanceCorrection(float imbalance);

    bool   IsCalibrated();
    
    void SetCalFactors(DacChannel chan, const double &mDacOffsetSlope, const double &mDacOffsetIntercept, 
                                        const double &mDacAmpSlope   , const double &mDacAmpIntercept, 
                                        const double &oDacSlopez,        const double &oDacInterceptz);
                                        
    void SetPolyCalFactors(DacChannel chan, std::vector<double> coeffs);
    
private:
    void OpenDriver();
    FloatS MinimumFS;
    double  SampleRate;
    double  DacRate;
    unsigned IntFr;
    unsigned nBits;
    Waveform theWave; //For debug we only need one waveform


    //CALIBRATION FACTORS/////////////////////

    bool    actualCalfactors;

    double mDacOffsetFactorSlope[DAC_CHAN_END];
    double mDacOffsetFactorIntercept[DAC_CHAN_END];

    double mDacAmplitudeFactorSlope[DAC_CHAN_END];
    double mDacAmplitudeFactorIntercept[DAC_CHAN_END];

    double oDacSlope[DAC_CHAN_END];
    double oDacIntercept[DAC_CHAN_END];
    
    std::vector<double> mDacAmplitudePoly[DAC_CHAN_END];
     


    //////////////////////////////////////////

    unsigned AmpCodeCache[DAC_CHAN_END];
    unsigned OffsetCodeCache[DAC_CHAN_END];
    double   OffsetVoltageCache[DAC_CHAN_END];

    void LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept );



    double OutputGain, OutputIntercept;


    DacMode modeCache;

    //Cache the values for the NCO
    unsigned char R8Code, R7Code, R6Code, R5Code, R4Code;


    void LoadWaveform(unsigned *data,unsigned numelements);
    void StartWaveform(unsigned loop);
    
    
    


    void Quantize16(double *interleaved_wave,  unsigned long nelm, unsigned short bits,  unsigned   *quantized_wave);
    void FlipBit(unsigned   *quantized_wave, unsigned long nelm, unsigned short bit_to_flip);
};
extern NhAwg NHAWG;


#endif
