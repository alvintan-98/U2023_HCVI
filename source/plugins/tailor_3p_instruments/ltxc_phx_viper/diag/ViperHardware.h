

#pragma once

#include "Unison.h"
#include <stdio.h>

#include "PMEReadWriteReg.h"

class ViperControl
{
public:
    ViperControl(){};
    ~ViperControl(){};
    
    
    virtual void WriteRegister(const unsigned &address, const unsigned &data) = 0;
    virtual unsigned ReadRegister(const unsigned &address) = 0;






};

class Gx1TxControl:public ViperControl
{
public:
    Gx1TxControl(){};
    ~Gx1TxControl(){};
     
    virtual void WriteRegister(const unsigned &address, const unsigned &data)
    {
        //printf("Writing Register %u with value 0x%x\n", address, data);
        PEM_TXMod_Write ( address, data);
    
        
    };
    
    
    virtual unsigned ReadRegister(const unsigned &address)
    {
       // printf("Reading Register %u\n", address);
        UnsignedM val =  PEM_TXMod_Read ( address);
        return(val[*ActiveSites.Begin()]);
    
    };
    



};


class Gx1RxControl:public ViperControl
{
public:
    Gx1RxControl(){};
    ~Gx1RxControl(){};
     
    virtual void WriteRegister(const unsigned &address, const unsigned &data)
    {
       // printf("Writing Register %u with value 0x%x\n", address, data);
        PEM_RXMod_Write (address,data);
        
    };
    
    
    virtual unsigned ReadRegister(const unsigned &address)
    {
       // printf("Reading Register %u\n", address);
        UnsignedM value = PEM_RXMod_Read (address) ;

    
        return(value[*ActiveSites.Begin()]);
    
    };
    



};

class ViperMath
{
public:
    ViperMath() {};
    ~ViperMath() {};

///\brief Phase formatting as Degrees or Radians
    enum PhaseFormat {PHASE_DEG, /**<Degrees*/ PHASE_RAD /**<Radians*/};

///\brief Phase formatting as Degrees or Radians
    typedef EnumS<PhaseFormat>   PhaseFormatS;


    void    NormalizeToRss(FloatM1D& i_ary, FloatM1D& q_ary);
    void    NormalizeToRss(FloatS1D& i_ary, FloatS1D& q_ary);
    void    QuadraturePhaseCorrection(FloatM1D& i_ary, FloatM1D& q_ary, FloatM phasedeg);
    void    QuadraturePhaseCorrection(FloatS1D& i_ary, FloatS1D& q_ary, FloatS phasedeg);
    void    SkewIQ(const FloatM1D& i_ary, FloatM1D& q_ary, const FloatM& sample_rate, const FloatM& skew_seconds);
    void    SkewIQ(const FloatS1D& i_ary, FloatS1D& q_ary, const FloatS& sample_rate, const FloatS& skew_seconds);
    IntS    BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);
    void    InterleaveComplex(const FloatM1D& i_ary, const FloatM1D& q_ary, FloatM1D& cplx_ary);
    void    InterleaveComplex(const FloatS1D& i_ary, const FloatS1D& q_ary, FloatS1D& cplx_ary);
    void    DeInterleaveComplex(const FloatM1D& cplx_ary, FloatM1D& i_ary, FloatM1D& q_ary);
    void    DeInterleaveComplex(const FloatS1D& cplx_ary, FloatS1D& i_ary, FloatS1D& q_ary);
    void    Envelope(const FloatM1D& cplx_in, FloatM1D& envelope_out);
    void    Envelope(const FloatS1D& cplx_in, FloatS1D& envelope_out);
    void    PhaseProfile(const FloatM1D& cplx_in, PhaseFormatS format, FloatM1D& phase_out);
    void    PhaseProfile(const FloatS1D& cplx_in, PhaseFormatS format, FloatS1D& phase_out);
    void  LeastSquaresFit(const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept);
    
    void  FrequencyCorrect(  FloatS1D& cplxArray, const FloatS &sampleRate, const FloatS &frequencyError);
    void  FrequencyCorrect(  FloatM1D& cplxArray, const FloatM &sampleRate, const FloatM &frequencyError);
    void  CosSin(const FloatM1D& in_ary, FloatM1D& cplx_out);
    void  CosSin(const FloatS1D& in_ary, FloatS1D& cplx_out);
    
    void PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues, const unsigned &numCoeffs, std::vector<double> &coefficients);
    double  PolyValue(const std::vector<double> &coefficients, const double &xValue);


    void  GenerateMultitone (FloatS1D &timeDomain, IntS1D &toneBins, const BoolS &enableSinXCorrection = BoolS(false), const FloatS &phaseOffsetDegrees = FloatS(0.0));
       
    FloatS  ModuloPhaseDeg (FloatS &phase);
};



class ViperRefClock
{
public:
    ViperRefClock(const PinM &ClockPin);

    ~ViperRefClock();


    void SetAddress(const unsigned &addr){CAL_GEN_ADDR = addr;};
    void SetSour2(const bool &useSour2){if(useSour2)sour=2;else sour=1;};
    void SetFrequency(const double &clockFreq);

private:
    PinM m_Pin;
    
    unsigned CAL_GEN_ADDR;
    unsigned sour;

};


class ViperSource
{

public:

    ViperSource():m_RefClock("") {};
    ViperSource(const PinM &DspIPin, const PinM &DspQPin, const PinM &refClockPin, const double & pllN);
    ~ViperSource();
    
    void Initialize();


    PinM GetDspIPin() {
        return(m_DspIPin);
    };
    PinM GetDspQPin() {
        return(m_DspQPin);
    };

    void  RegisterDump();
    unsigned  GetVcoBand(const double &rfFreq);
    void SetCarrierFrequency(const double &rfFreq);
    void SetReferenceClock(const double &refFreq);

    void SetVgaGain(const double &gainDb);
    void SetVgaGain(const unsigned &vgavalue);

    void SourceWaveform(const StringS &waveName, FloatM1D &iArray, FloatM1D &qArray, const FloatS &sampleRate, const FloatS &filter, const FloatS &gainImbalance, const FloatS &quadratureError, const FloatS &timeSkew, const FloatS &dci, const FloatS &dcq);

    bool IsLocked();
    void SetSynth(const double &NDivider, const unsigned &bandBits);


    double GetCarrierFrequency() {
        return(m_RfFreq);
    };
    double GetRefClockFrequency() {
        return(m_RefClockFreq);
    };




private:

    ViperMath m_math;

    PinM m_DspIPin;
    PinM m_DspQPin;

    double m_pllN;

    double m_RfFreq;
    double m_RefClockFreq;

    double m_nominalBBLevel;

    ViperRefClock m_RefClock;
    
    
    
    Gx1TxControl m_control;
    
    
    std::map<double, unsigned> m_NToDividerMap;
    
    
    std::map<double, unsigned> m_FreqToVcoBandMap;
    

};

class ViperMeasure
{

public:
    ViperMeasure():m_RefClock("") {};
    ViperMeasure(const PinM &DspPin,const PinM &refClockPin, const unsigned &pllN);
    ~ViperMeasure();
    
    
    enum BBLPF{LPF_1p4G = 0, LPF_500M, LPF_300M, LPF_200M};
    enum BBHPF{HPF_800K = 0, HPF_1M, HPF_1p5M};
    

    PinM GetDspPin() {
        return(m_DspPin);
    };
    
    void Initialize();
    void  RegisterDump();
    unsigned  GetVcoBand(const double &rfFreq);
    void SetLoFrequency(const double &rfFreq);
    void SetReferenceClock(const double &refFreq);
    
    bool IsLocked();
    void SetSynth(const double &NDivider, const unsigned &bandBits);

    void SetVgaGain(const unsigned &vgavalue, const unsigned &filterQ = 0);
    void SetVgaGain(const double &gaindB, const unsigned &filterQ = 0);
    void SetBBFilters(const BBLPF &LowPassCutoff, const BBHPF &HiPassCutoff = HPF_1M);


    FloatM1D Capture(const FloatS &sampleRate, const UnsignedS &numPoints, const FloatS &ddcLoFreq, const UnsignedS &avgerages, const FloatS &filter);


private:

    PinM m_DspPin;
    double m_pllN;



    double m_RfFreq;
    double m_RefClockFreq;


    ViperRefClock m_RefClock;

    Gx1RxControl m_control;
    
    
    std::map<double, unsigned> m_NToDividerMap;
    std::map<double, unsigned> m_FreqToVcoBandMap;

};
