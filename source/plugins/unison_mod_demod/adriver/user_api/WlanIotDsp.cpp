/////////////////////////////////////////////////////////////////
//WLAN Demodulation for IOT/SOC devices
/////////////////////////////////////////////////////////////////
//Implements blind demodulation and measurement of 802.11 OFDM signals 
//including Legacy, HT-MM, HT-GF, VHT, HE and EHT frame types
/////////////////////////////////////////////////////////////////

#include "WlanIotDsp.h"
#include "FftInterface.h"
#include <complex>
#include <algorithm>
#include <numeric>
#include <stdio.h>
#include <string>
#include <sstream>
#include <map>
#include <algorithm>
#include <map>
#include <iostream>
#include "WlanIotFrameParams.h"
#include "WlanIotSupport.h"

namespace UTL {
    namespace APPS {

namespace{    

const double M_2_times_PI =  M_PI+M_PI;
const double M_PI_over_180 = M_PI/180.0;
const double M_180_over_PI = 180.0/M_PI;
const double M_PI_over_2 = M_PI/2.0;

class TimingProfiler
{
    public:
        TimingProfiler(const std::string &tag, std::multimap<std::string, std::chrono::high_resolution_clock::duration> &profilerDuration, std::vector<std::string> &tagsVecPtr) :
        local_profilerDurationPtr(profilerDuration)
        , local_tagsVecPtr(tagsVecPtr)
        {
            m_entryTP = std::chrono::high_resolution_clock::now();
            m_tag = tag;
        };
        ~TimingProfiler()
        {
            m_exitTP = std::chrono::high_resolution_clock::now();
            auto dur = m_exitTP-m_entryTP;
            local_profilerDurationPtr.insert(std::pair<std::string,std::chrono::high_resolution_clock::duration>( m_tag, dur));
            local_tagsVecPtr.emplace_back(m_tag);
        };

    private:
        std::string m_tag;
        std::chrono::high_resolution_clock::time_point m_entryTP;
        std::chrono::high_resolution_clock::time_point m_exitTP;
        std::multimap<std::string, std::chrono::high_resolution_clock::duration> &local_profilerDurationPtr;
        std::vector<std::string> &local_tagsVecPtr;
};
}//namespace


//////////////////////////////////////////////
//Constellation Demapping
//////////////////////////////////////////////
double SoftDecoder::Decode(std::vector< std::complex<double> > &measured, const std::vector<int> &subcarrierBins, std::vector<std::complex< double> > &ideal,  std::vector<double > &evmSpectrum, double scale)
{
    ideal.clear();
    ideal.resize(measured.size(), 0.0);
    evmSpectrum.resize(measured.size(), 0.0);
    int numsubl = subcarrierBins.size();
    double powerSumMeasure = 0.0;
    double powerSumIdeal = 0.0;
    double tempPowerSumMeasure = 0;
    double tempPowerSumIdeal = 0;
    double evm_rms_squared = 999.99;
    double evm_mod = 999.99;
    std::complex<double> nearest;
    std::complex<double> delta;

    for(int i = 0; i<numsubl; i++)
    {
        nearest = findNearest(measured[subcarrierBins[i]]) * scale;
        delta = nearest - measured[subcarrierBins[i]];

        tempPowerSumMeasure = std::norm(delta);
        powerSumMeasure += tempPowerSumMeasure;

        tempPowerSumIdeal = std::norm(nearest);
        powerSumIdeal += tempPowerSumIdeal;

		if(tempPowerSumIdeal == 0.0)
			evmSpectrum[subcarrierBins[i]] = 0.0;
        else
			evmSpectrum[subcarrierBins[i]] = 100*sqrt( tempPowerSumMeasure / tempPowerSumIdeal);

        ideal[subcarrierBins[i]] = nearest;
    }

    evm_rms_squared = powerSumMeasure/powerSumIdeal;
    evm_mod = sqrt(evm_rms_squared) * 100.0;

    return(evm_mod);
}
std::complex<double> SoftDecoder::findNearest(const std::complex<double> &val)
{
    std::complex<double> deltaC;
    double deltaMag;
    double minMag = std::norm(m_ValidPoints[0]-val);
    int minMagIdx = 0;

    for(size_t i = 1; i<m_ValidPoints.size(); i++)
    {
        deltaC = m_ValidPoints[i]-val;
        deltaMag = std::norm(deltaC);

        if(deltaMag<minMag)
        {
            minMag = deltaMag;
            minMagIdx = i;
        }
    }

    return(m_ValidPoints[minMagIdx]);
}
void SoftDecoder::squareBuilderLoop(double start, int nPerAxis, double kmod)
{
    m_ValidPoints.clear();
    double ist = start;
    double qst = start;
    double st = 2;
    for(int i = 0; i<nPerAxis; i++)
    {
        qst = start;
        for(int q = 0; q<nPerAxis; q++)
        {
            m_ValidPoints.push_back(std::complex<double> (ist*kmod, qst*kmod));
            qst+=st;
        }
        ist+=st;
    }
}

std::complex<double> SoftDecoder::findNearestFast(const std::complex<double> &val)
{
    size_t i, q;
    for(i = 0; i<m_ValidPointsIonly.size(); i++)
    {
        if(m_ValidPointsIonly[i] >= val.real())
            break;
    }
    for(q = 0; q<m_ValidPointsQonly.size(); q++)
    {
        if(m_ValidPointsQonly[q] >= val.imag())
            break;
    }
    if(i == m_ValidPointsIonly.size())
        i--;
    if(q == m_ValidPointsIonly.size())
        q--;

    size_t iRange = 1;
    size_t qRange = 1;
    if(i>0 && i<m_ValidPointsIonly.size())
        iRange = 2;
    if(q>0 && q<m_ValidPointsQonly.size())
        qRange = 2;
    
    m_ValidPoints.clear();
    for(size_t newIdxI=0; newIdxI<iRange; ++newIdxI)
    {
        for(size_t newIdxQ=0; newIdxQ<qRange; ++newIdxQ)
        {
            m_ValidPoints.emplace_back(m_ValidPointsIonly[i-newIdxI], m_ValidPointsQonly[q-newIdxQ]);
        }
    }

    std::complex<double> deltaC;
    double deltaMag;
    double minMag = std::norm(m_ValidPoints[0]-val);
    int minMagIdx = 0;

    for(size_t k = 1; k<m_ValidPoints.size(); ++k)
    {
        deltaC = m_ValidPoints[k]-val;
        deltaMag = std::norm(deltaC);

        if(deltaMag<minMag)
        {
            minMag = deltaMag;
            minMagIdx = k;
        }
    }

    return(m_ValidPoints[minMagIdx]);
}
void SoftDecoder::squareBuilderLoopFast(double start, int nPerAxis, double kmod)
{
    double ist = start;
    double qst = start;
    double st = 2;
    m_ValidPointsIonly.clear();
    m_ValidPointsQonly.clear();
    for(int i = 0; i<nPerAxis; i++)
    {
        m_ValidPointsIonly.emplace_back(ist*kmod);
        m_ValidPointsQonly.emplace_back(qst*kmod);
        ist+=st;
        qst+=st;
    }
}

QAM1024Decoder::QAM1024Decoder()
{
    buildValidPoints();
}
void QAM1024Decoder::squareBuilderLoop(double start, int nPerAxis, double kmod)
{
    squareBuilderLoopFast(start, nPerAxis, kmod); 
}
std::complex<double> QAM1024Decoder::findNearest(const std::complex<double> &val)
{
    return(findNearestFast(val));
}

void QAM1024Decoder::buildValidPoints()
{
    m_ValidPoints.clear();
    double kmod = 1/sqrt(682);
    int bps = 10;
    int states = (int)pow(2, bps);
    int pointPerAxis = states/32;
    double start = -31;
    squareBuilderLoop(start, pointPerAxis, kmod);
}

QAM256Decoder::QAM256Decoder()
{
    buildValidPoints();
}
void QAM256Decoder::squareBuilderLoop(double start, int nPerAxis, double kmod)
{
    squareBuilderLoopFast(start, nPerAxis, kmod); 
}
std::complex<double> QAM256Decoder::findNearest(const std::complex<double> &val)
{
    return(findNearestFast(val));
}
void QAM256Decoder::buildValidPoints()
{
    m_ValidPoints.clear();
    double kmod = 1/sqrt(170);
    int bps = 8;
    int states = (int)pow(2, bps);
    int pointPerAxis = states/16;
    double start = -15;
    squareBuilderLoop(start, pointPerAxis, kmod);
}

QAM64Decoder::QAM64Decoder()
{
    buildValidPoints();
}
void QAM64Decoder::squareBuilderLoop(double start, int nPerAxis, double kmod)
{
    squareBuilderLoopFast(start, nPerAxis, kmod); 
}
std::complex<double> QAM64Decoder::findNearest(const std::complex<double> &val)
{
    return(findNearestFast(val));
}
void QAM64Decoder::buildValidPoints()
{
    m_ValidPoints.clear();
    double kmod = 1/sqrt(42);
    int bps = 6;
    int states = (int)pow(2, bps);
    int pointPerAxis = states/8;
    double start = -7;
    squareBuilderLoop(start, pointPerAxis, kmod);
}
QAM16Decoder::QAM16Decoder()
{
    buildValidPoints();
}
void QAM16Decoder::buildValidPoints()
{
    m_ValidPoints.clear();
    double kmod = 1/sqrt(10);
    int bps = 4;
    int states = (int)pow(2, bps);
    int pointPerAxis = states/4;
    double start = -3;
    squareBuilderLoop(start, pointPerAxis, kmod);
}

QAM4Decoder::QAM4Decoder()
{
    buildValidPoints();
}
void QAM4Decoder::buildValidPoints()
{
    m_ValidPoints.clear();
    double kmod = 1/sqrt(2);
    int states = 4;
    int pointPerAxis = states/2;
    double start = -1;
    squareBuilderLoop(start, pointPerAxis, kmod);
}

BPSKDecoder::BPSKDecoder()
{
    buildValidPoints();
}
void BPSKDecoder::buildValidPoints()
{
    m_ValidPoints.clear();
    double kmod = 1;
    m_ValidPoints.push_back(std::complex<double> (kmod, 0));
    m_ValidPoints.push_back(std::complex<double> (-kmod, 0));
}

QBPSKDecoder::QBPSKDecoder()
{
    buildValidPoints();
}

void QBPSKDecoder::buildValidPoints()
{
    m_ValidPoints.clear();
    double kmod = 1;
    m_ValidPoints.push_back(std::complex<double> (kmod, 0));
    m_ValidPoints.push_back(std::complex<double> (-kmod, 0));
    m_ValidPoints.push_back(std::complex<double> (0, kmod));
    m_ValidPoints.push_back(std::complex<double> (0,-kmod));
}
double QBPSKDecoder::Decode(std::vector< std::complex<double> > &measured, const std::vector<int> &subcarrierBins, std::vector<std::complex< double> > &ideal,  std::vector<double > &evmSpectrum, double scale)
{
    int numsubl = subcarrierBins.size();
    std::complex<double> nearest;
    std::complex<double> delta;
    ideal.resize(measured.size(), 0.0);
    evmSpectrum.resize(measured.size(), 0.0);
    double powerSumMeasure = 0.0;
    double powerSumIdeal = 0.0;
    double tempPowerSumMeasure = 0;
    double tempPowerSumIdeal = 0;

    for(int i = 0; i<numsubl; i++)
    {
        nearest = findNearest(measured[subcarrierBins[i]])*scale;
        delta = nearest - measured[subcarrierBins[i]];

        tempPowerSumMeasure = std::norm(delta);
        powerSumMeasure += tempPowerSumMeasure;

        tempPowerSumIdeal = std::norm(nearest);
        powerSumIdeal += tempPowerSumIdeal;

		if(tempPowerSumIdeal == 0.0)
			evmSpectrum[subcarrierBins[i]] = 0.0;
        else
			evmSpectrum[subcarrierBins[i]] = 100*sqrt( tempPowerSumMeasure / tempPowerSumIdeal );

        ideal[subcarrierBins[i]] = nearest;
    }

    double evm_rms_squared = powerSumMeasure/powerSumIdeal;
    double evm_mod = sqrt(evm_rms_squared) * 100.0;

    return(evm_mod);
}

Dot11Dsp::Dot11Dsp(FftInterface *fftEngine, Dot11Settings *settings)
{  
    if(settings == nullptr)
    {
        printf("ERRROR Settings is null!!!!\n");
        return;
    }

    m_Params = Dot11Params::GetParams(settings);

    if(m_Params == nullptr)
    {
        printf("ERRROR Dot11Params is null!!!!\n");
        return;
    }

    if(fftEngine == nullptr)
    {
        printf("ERRROR fftEngine is null!!!!\n");
        return;
    }

    m_Fft = fftEngine;
    m_math = new GenMath(fftEngine);

    m_decoders.push_back(new QBPSKDecoder()); //HT-MM 40M / HT-GF 40M / VHT 40M only
    m_decoders.push_back(new BPSKDecoder());
    m_decoders.push_back(new QAM4Decoder());
    m_decoders.push_back(new QAM16Decoder());
    m_decoders.push_back(new QAM64Decoder());
    m_decoders.push_back(new QAM256Decoder());
    m_decoders.push_back(new QAM1024Decoder());
    m_pilotDecoderIndex = 0;

    m_mappingToDecoderIndexMap[MOD_QBPSK]   = 0; //HT-MM 40M / HT-GF 40M / VHT 40M only
    m_mappingToDecoderIndexMap[MOD_BPSK]    = 1;
    m_mappingToDecoderIndexMap[MOD_QPSK]    = 2;
    m_mappingToDecoderIndexMap[MOD_QAM16]   = 3;
    m_mappingToDecoderIndexMap[MOD_QAM64]   = 4;
    m_mappingToDecoderIndexMap[MOD_QAM256]  = 5;
    m_mappingToDecoderIndexMap[MOD_QAM1024] = 6;
    
    ResetDemod();
}

Dot11Dsp::~Dot11Dsp()
{
    delete m_math;

    for(size_t i = 0; i<m_decoders.size(); i++)
        delete m_decoders[i];

    delete m_Params;
    m_Params = nullptr;
}

void Dot11Dsp::ResetDemod(bool resetTimeDomain)
{
    m_debug = true;
    m_BasebandRegen = false;
    m_FileDump = false;
    m_usePhaseMask = false;

    m_lockedDecoderToUse  = -1;
    m_burstStartIdx = 0;
    m_burstStopIdx = 0;
    m_frameStartIdx = 0;
    m_frameStopIdx = 0;
    m_frameCorrelationPct = 0.0;
    m_syncIdx = 0;
    m_maxCorrelationVal = 0.0;
    m_fineFreqCorrection = 0.0;
    m_freqError = -9999.9999;
    m_symbolClockErrorPpm = 999.9;
    m_quadErrorDeg = 999.9;
    m_iqSkewSecs = 999.9;
    m_magImbalanceLin = 999.9;
    m_outputSampleRate = 160e6;
    m_frameCorrelationPower = 0.0;
    m_chanPower = 0.0;
    m_dataEvm1st = 999.99;   
    m_pilotEvm1st = 999.99;
    m_combinedEvm = 999.99;
    m_CarrierPhaseRad = 0.0;
    m_offsetStart = 0;
    m_eqTimeOffset = -999.9;
    m_dcRatio=0;
    m_NormalizedMagScale=0; 
    m_syncSampleLoc = 0;
    m_frameSpectrumFftSize = 0;
    m_maxDataSymEvmLoc = 0;
    m_maxDataSymEvm = 999.99;

    m_hf.clear();
    m_hfDataIncluded.clear();
    m_signalSymbolsCorrected.clear();
    m_timeDomainCorrected.clear();
    m_dataSymbolsCorrected.clear();
    m_dataSymbolsRaw.clear();
    m_dataSymbolsUserCorrected.clear();
    m_dataSymbolsIdeal.clear();
    m_modulationTypesVsSymbol.clear();
    m_dataEvmVsSymbol.clear();
    m_evmVsSubcarrier.clear();
    m_evmVsSubcarrierAvg.clear();
    m_dataSymbolPilotPhase.clear();
    m_dataSymbolPilotPhaseSlope.clear();
    m_dataSymbolPilotMag.clear();
    m_dataSymbolPower.clear();
    m_constellation.clear();
    m_constellationIdeal.clear();
    m_signalSymbolsRaw.clear();
    m_signalSymbolsIdeal.clear();
    m_frameSpectrum.clear();
    
    m_debugLevel = NODEBUG;
    
    if(resetTimeDomain)
    {
        m_timeDomain.clear();
        m_sampleRate = 0.0;
    }
}


void saveRealDoubleArray(std::string filenamel, std::vector<double> &arrayToSave){
    FILE* thelfile = fopen (filenamel.c_str(), "w");
    if(!thelfile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }
    for(size_t i = 0; i<arrayToSave.size(); i++)
    {
        fprintf(thelfile, "%f \n", arrayToSave[i] );
    }
    fclose(thelfile);
}
void saveComplexDoubleArray(std::string filenamel, const std::vector< std::complex<double> > &arrayToSave){
    FILE* thelfile = fopen (filenamel.c_str(), "w");
    if(!thelfile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }
    for(size_t i = 0; i<arrayToSave.size(); i++)
    {
        // fprintf(thelfile, "%f	%f \n",std::real(arrayToSave[i]), std::imag(arrayToSave[i]) );
        fprintf(thelfile, "%f	%f  %f  %f  %f  %f \n",std::real(arrayToSave[i]), std::imag(arrayToSave[i]), std::norm(arrayToSave[i]), std::abs(arrayToSave[i]), std::arg(arrayToSave[i])*M_180_over_PI, 10.0*std::log10((std::norm(arrayToSave[i]))*10) );
    }
    fclose(thelfile);
}



void Dot11Dsp::updateSettings(Dot11Settings *settings) 
{
    if(settings == nullptr)
    {
        printf("ERRROR Updating settings is null!!!!\n");
        return;
    }

    delete m_Params;
    m_Params = nullptr;

    ResetDemod(false);

    m_Params = Dot11Params::GetParams(settings);

    if(m_Params == nullptr)
    {
        printf("ERRROR Updating settings Dot11Params is null!!!!\n");
        return;
    }
}

void Dot11Dsp::SetParameters( Dot11Params *params)
{
    m_Params = params;
    m_Params->SetSampleRate(m_sampleRate);
}

int Dot11Dsp::SetTimeDomain(const double *cplxTimeDomain, unsigned cplxTimeDomainNelm, double sampleRate)
{
    m_sampleRate = sampleRate;
    m_Params->SetSampleRate(m_sampleRate);
    int numSamples = cplxTimeDomainNelm/2;
    m_timeDomain.resize(numSamples);
    for(int i = 0; i<numSamples; i++)
    {
        m_timeDomain[i] = std::complex<double>(cplxTimeDomain[i+i], cplxTimeDomain[i+i +1]); //TODO optimize this copy
    }
    return(0);
}
int Dot11Dsp::SetTimeDomain(double *cplxTimeDomain, unsigned cplxTimeDomainNelm, double sampleRate)
{
    m_sampleRate = sampleRate;
    m_Params->SetSampleRate(m_sampleRate);
    int numSamples = cplxTimeDomainNelm/2;
    m_timeDomain.resize(numSamples);
    for(int i = 0; i<numSamples; i++)
    {
        m_timeDomain[i] = std::complex<double>(cplxTimeDomain[i+i], cplxTimeDomain[i+i +1]);
    }
    return(0);
}
int Dot11Dsp::SetTimeDomain(std::vector< std::complex<double> > &timeDomain, double sampleRate)
{
    m_sampleRate = sampleRate;
    m_Params->SetSampleRate(m_sampleRate);
    int numSamples = timeDomain.size();
    m_timeDomain.resize(numSamples);
    std::copy(timeDomain.begin(), timeDomain.begin()+numSamples, m_timeDomain.begin());
    return(0);
}
int Dot11Dsp::SetTimeDomain(std::vector<double> &iArray, std::vector<double> &qArray, double sampleRate)
{
    if(iArray.size()!=qArray.size())
    {
        fprintf(stderr, "ERROR->Dot11Dsp::SetTimeDomain() I and Q arrays must have same dimensions\n");
        return(-1);
    }
    m_sampleRate = sampleRate;
    m_Params->SetSampleRate(m_sampleRate);
    int numSamples = iArray.size();
    m_timeDomain.resize(numSamples);
    for(int i = 0; i<numSamples; i++)
    {
        m_timeDomain[i] = std::complex<double>(iArray[i], qArray[i]);
    }
    return(0);
} 

int Dot11Dsp::RunCalc()
{
    if(m_Params == nullptr){
        return(-1);
    }
    if(m_Params->GetSampleRate()<m_Params->GetBaseSampleRate()){
        fprintf(stderr, "Dot11Dsp::RunCalc()->Error, time domain sample rate is too low. Minimum sample rate is %f Input sample rate is %f \n", m_Params->GetBaseSampleRate(), m_Params->GetSampleRate());
        return(-1);
    }
    
    ClearTimingInfo();

    if(m_FileDump)
        m_debugLevel = DUMP_FILES;

    if(m_timeDomain.size())
    {   
        TimingProfiler runProfiler("RunCalc"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);
        {
            TimingProfiler runProfiler("NormalizeToRss"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);
            m_NormalizedMagScale = m_math->NormalizeToRss(m_timeDomain);                                           
        }

        if(m_Params->GetDebugLevel() == DUMP_FILES)
            dumpInputTimeDomain();

        // Detect burst start
        if(m_Params->GetPulseSearch()){
            detectBurstStart(); 
        }

        //Detect frame start
        detectFrameStart();

        //Fine sync
        fineSync(m_timeDomain);
        
        //CFO estimation and correction
        if(m_Params->GetFrequencyCorrection()){
            
            cfoEstimation();

        }else{
            TimingProfiler runProfiler("Array copy"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);
            //Make copy
            m_timeDomainCorrected = m_timeDomain;
        }

        //Get symbols indices after sync location update
        m_syncSampleLoc = m_Params->getSymbolIndices(GetSyncIndex());
        if(m_Params->GetDebugLevel() == DUMP_FILES){
            printf("Input burst After CFO start m_syncSampleLoc %i m_burstStartIdx %i \n", m_syncSampleLoc, m_burstStartIdx);
        }

        //Build EQ
        //IQ impairments are computed in this step before EQ interpolation
        int ret = buildEqualizer();
        if(ret!=0)
            return(-1);

        // Compute Time Delay
        if(m_Params->GetIsEnabledComputeTimeDelayResult())
            ComputeTimeDelay();

        // Isolate Data Symbols
        isolateDataSymbols();

        //Analyze data symbols using all settings set to true and build local reference by any means
        analyzeSymbols();
        
        if(m_BasebandRegen) 
        {
            buildIdealBaseband(m_outputSampleRate);  //TODO --- FIX SIGNAL symbols
        }

        //Compute IQ Errors
        if(m_Params->GetIsEnabledComputeIqErrorsResult()){

            if(m_Params->GetDebugLevel() == DUMP_FILES){
                printf("PhaseMask %i \n", m_usePhaseMask);
                printf("IQ impairments before: m_iqSkewSecs %f m_quadErrorDeg %f m_magImbalanceLin %f \n", m_iqSkewSecs/(1e-12), m_quadErrorDeg, m_magImbalanceLin);
            }

            //IQ Skew [do not delete this comment]
            //Use data symbols to calculate IQSkew (based on the calculation of phaseMask, ie, mirrored subcarriers); HESU 80M/160M IQskew is better estimated using HE-LTF (and it is faster);

            // Legacy 20M *2X [PhaseMask 1]
            // GF     20M *2X [PhaseMask 1] / 40M *1X [PhaseMask 0]
            // MM     20M *2X [PhaseMask 1] / 40M *1X [PhaseMask 0]
            // VHT    20M *2X [PhaseMask 1] / 40M *1X [PhaseMask 0]                       / 80M *2X                 [PhaseMask 1] / 160M *2X (but can use either)  [PhaseMask 1]
            // HESU   20M *2X [PhaseMask 1] / 40M *2X (but can use either)  [PhaseMask 1] / 80M  frametype-LTF only [PhaseMask 1] / 160M frametype-LTF only        [PhaseMask 1]

            if(m_Params->GetSubcarrierSpacing() == m_Params->GetDeltaFPreHe() || m_Params->GetBaseSampleRate() < 80e6){        
                //This requires ideal data symbol calculation!
                computeIqSkewUsingDataSymbols();
                if(m_usePhaseMask){
                    m_iqSkewSecs+=m_iqSkewSecs;
                }
                
                if(m_Params->GetDebugLevel() == DUMP_FILES){
                    printf("IQ impairments after computeIqSkewUsingDataSymbols(): m_iqSkewSecs %f m_quadErrorDeg %f m_magImbalanceLin %f \n", m_iqSkewSecs/(1e-12), m_quadErrorDeg, m_magImbalanceLin);
                }
            }

            //IQ imbalance and IQ Quad Error for "PhaseMask 0"
            if(!m_usePhaseMask){
                computeIqImbalanceAndQuadErrors();

                if(m_Params->GetDebugLevel() == DUMP_FILES){
                    printf("IQ impairments after computeIqImbalanceAndQuadErrors(): m_quadErrorDeg %f m_magImbalanceLin %f \n", m_quadErrorDeg, m_magImbalanceLin);
                }
            }
        }//compute IQ errors

        //Compute Symbol Clock Error
        if(m_Params->GetIsEnabledComputeSymClockErrorResult())
            computeSymClockError();

        //Update EQ using data symbols
        if(m_Params->GetDataEqualizer()){
            buildDataEqualizer();
            m_hf = m_hfDataIncluded;
        }

        //Smooth EQ
        if(m_Params->GetEnableEqualizerSmoothing())
            smoothEqualizer();

        //Analyze data symbols using settings from User and pre-built local reference from above
        analyzeSymbolsUser();

        if(m_FileDump){
            // Write output report
            writeReport();
        }		

        if(m_Params->GetIsEnabledConstellationResult())
            buildConstellation();

        if(m_Params->GetIsEnabledFrameSpectrumResponseResult())
            buildFrameSpectrum();

        if(m_Params->GetDebugLevel() == DUMP_FILES){
                    dumpEqualizer(); 
                    dumpCorrectedSymbols();
                    dumpIdealSymbols();
                    dumpEvmSpectrum();
                    writeReport();
        }

    } else
        fprintf(stderr, "Dot11Dsp::runCalc()->ERROR: Empty time domain!\n");

    if(m_Params->GetDebugLevel() == PRINT_TIMING)
    {
        PrintTimingInfo();
    }

    return(0);
} //  Dot11Dsp::RunCalc()

void Dot11Dsp::buildFrameSpectrum()
{
	TimingProfiler runProfiler("buildFrameSpectrum"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

	int FrameStart = m_offsetStart*m_Params->GetSampleRate();
    int FrameStop = GetFrameStop();
    int FrameDuration = FrameStop-FrameStart;
    
    if(FrameDuration<2)
    {
		fprintf(stderr, "Dot11Dsp::buildFrameSpectrum()->Error frame duration too small for spectrum calculation!\n");
		return;
	}
        
	unsigned fftBlockSize = m_math->FindFftSize(FrameDuration, false);
    m_frameSpectrumFftSize = fftBlockSize;

	std::vector< std::complex<double> > timeDomain;
	timeDomain.reserve(fftBlockSize);
	
	for(size_t i = FrameStart;i<(FrameStart+fftBlockSize);i++)
	{
		timeDomain.push_back(m_timeDomain[i]);
	}
		
	std::vector<double> windowArray(fftBlockSize);
	m_math->BuildCosineWindow(windowArray, fftBlockSize, GenMath::WINDOW_HANN,GenMath::PERIODIC);
	 
	for(size_t i = 0;i<fftBlockSize;i++)
	{
		timeDomain[i]*=std::complex<double>(windowArray[i], windowArray[i]);
	}
	std::vector<double> pfftout;

	m_Fft->PowerFftComplex(timeDomain, pfftout);
	m_math->FftShift(pfftout, m_frameSpectrum);
	
	for(size_t i = 0;i<fftBlockSize;i++)
	{
		
		m_frameSpectrum[i]=10.0*log10(m_frameSpectrum[i]*10.0 + 1e-18);
	}
}

std::vector<double> Dot11Dsp::GetFrameSpectrum()
{
    return(m_frameSpectrum);	
}
   
std::vector< std::complex<double> > Dot11Dsp::GetConstellation(bool ideal)
{
    if(!ideal)
        return(m_constellation);
    return(m_constellationIdeal);
}
std::vector< double > Dot11Dsp::GetEvmVsSymbol()
{
    return(m_dataEvmVsSymbol);
}
std::vector< double> Dot11Dsp::GetEvmVsSubcarrier()
{
    std::vector<double> evmary;

    if(m_evmVsSubcarrierAvg.size())
    {
        evmary.reserve(m_Params->GetNumSubcarriersTotal());
        int startBin = m_Params->GetSubcarrierStartBin();
        int numSubsTotalHalf = m_Params->GetNumSubcarriersTotal()/2;
        for(int x = 0; x<numSubsTotalHalf; x++)
        {
            evmary.push_back(m_evmVsSubcarrierAvg[m_evmVsSubcarrierAvg.size()-numSubsTotalHalf + x - startBin+1]);
        }
        for(int x = startBin; x<numSubsTotalHalf+startBin; x++)
        {
            evmary.push_back(m_evmVsSubcarrierAvg[x]);
        }
    }
    return(evmary);
}
std::vector<double> Dot11Dsp::GetEnvelope()
{
    std::vector<double> retary;

    for(size_t i = 0; i<m_timeDomain.size(); i++)
    {
        retary.push_back(20.0*log10(std::abs(m_timeDomain[i]) + 1e-20));
    }

    return(retary);
}
std::vector< std::vector<double> > Dot11Dsp::GetEvmVsSymbolVsSubcarrier()
{
    std::vector< std::vector<double> > returnary;
    int startBin = m_Params->GetSubcarrierStartBin();
    int numSubsTotalHalf = m_Params->GetNumSubcarriersTotal()/2;
    for(size_t i = 0; i<m_evmVsSubcarrier.size(); i++)
    {
        std::vector<double> evmVs;
        for(int x = 0; x<numSubsTotalHalf; x++)
        {
            evmVs.push_back(m_evmVsSubcarrier[i][m_evmVsSubcarrier[i].size()-numSubsTotalHalf +x- startBin+1]);
        }
        for(int x = startBin; x<numSubsTotalHalf+startBin; x++)
        {
            evmVs.push_back(m_evmVsSubcarrier[i][x]);
        }
        returnary.push_back(evmVs);
    }
    return(returnary);
}
void Dot11Dsp::buildConstellation()
{
    TimingProfiler runProfiler("buildConstellation"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    m_constellation.clear();
    m_constellationIdeal.clear();
    int highestSubcarrierIdx = m_Params->GetHighestSubcarrierIndex();

    for(size_t i = 0; i<m_dataSymbolsUserCorrected.size(); i++){
        for(int x = 0; x<highestSubcarrierIdx; x++)
        {
            if(!std::isnan(m_dataSymbolsUserCorrected[i][m_dataSymbolsUserCorrected[i].size()-highestSubcarrierIdx +x].real())
                    && !std::isnan(m_dataSymbolsUserCorrected[i][m_dataSymbolsUserCorrected[i].size()-highestSubcarrierIdx +x].imag())){
                m_constellation.push_back(m_dataSymbolsUserCorrected[i][m_dataSymbolsUserCorrected[i].size()-highestSubcarrierIdx +x]);
            } else {
                m_constellation.push_back(0.0); 
            }
        }
        for(int x = 0; x<highestSubcarrierIdx+1; x++)
        {
            if(!std::isnan(m_dataSymbolsUserCorrected[i][x].real()) && !std::isnan(m_dataSymbolsUserCorrected[i][x].imag())){
                m_constellation.push_back(m_dataSymbolsUserCorrected[i][x]);
            }
        }
    }
    for(size_t i = 0; i<m_dataSymbolsIdeal.size(); i++){
        for(int x = 0; x<highestSubcarrierIdx; x++)
        {
            if(!std::isnan(m_dataSymbolsIdeal[i][m_dataSymbolsIdeal[i].size()-highestSubcarrierIdx+x].real()) 
                && !std::isnan(m_dataSymbolsIdeal[i][m_dataSymbolsIdeal[i].size()-highestSubcarrierIdx+x].imag())){
                m_constellationIdeal.push_back(m_dataSymbolsIdeal[i][m_dataSymbolsIdeal[i].size()-highestSubcarrierIdx+x]);
            } else {
                m_constellationIdeal.push_back(0.0); 
            }
        }
        for(int x = 0; x<highestSubcarrierIdx+1; x++)
        {
            if(!std::isnan(m_dataSymbolsIdeal[i][x].real()) && !std::isnan(m_dataSymbolsIdeal[i][x].imag())){
                m_constellationIdeal.push_back(m_dataSymbolsIdeal[i][x]);
            }else {
                m_constellationIdeal.push_back(0.0); 
            }
        }
    }
}

void Dot11Dsp::writeReport()
{
    TimingProfiler runProfiler("writeReport"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);
    std::string filename = "/tmp/demodReport"+m_Params->GetUniqueCalcId()+".txt";
    FILE *thefile         = fopen (filename.c_str(), "w");
    if(!thefile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }
    fprintf(thefile, "========== WLAN Tx Calc Report ========== \n");
    fprintf(thefile, "EVM: \n");
    fprintf(thefile, "    Data: %f %c%c%c \n", m_dataEvm1st, '[', '%',']');
    fprintf(thefile, "    Pilot: %f %c%c%c\n", m_pilotEvm1st, '[', '%',']');
    fprintf(thefile, "Frequency Error:  %f [Hz] \n", m_freqError);
    fprintf(thefile, "Sym Clock Error:  %f [ppm] \n", m_symbolClockErrorPpm);
    fprintf(thefile, "Frame Sync:       %f %c%c%c \n", m_frameCorrelationPct, '[', '%',']');
    fprintf(thefile, "IQ Quadrature Error: %f [deg] \n", m_quadErrorDeg);
    fprintf(thefile, "IQ Skew: %f [secs] \n", m_iqSkewSecs);
    fprintf(thefile, "IQ Mag Imbalance:    %f [dB] %f [linear] \n", 20.0*log10( m_magImbalanceLin + 1e-20), m_magImbalanceLin);
    fprintf(thefile, "\n");

    fprintf(thefile, "Burst Start:   %i Sync Idx: %i \n", m_burstStartIdx, m_syncIdx);
    fprintf(thefile, "Frame Start:   %i Frame Stop: %i Frame Duration: %i [samples] \n",  m_frameStartIdx, m_frameStopIdx, m_frameStopIdx-m_frameStartIdx);
    fprintf(thefile, "Frame Period:  %f [secs] \n",   (double)(m_frameStopIdx-m_frameStartIdx)/m_sampleRate);
    fprintf(thefile, "Total Symbols: %i Num Preamble symbols: %i Num Data Symbols: %i \n", m_Params->GetNumPreambleSymbolsFinal()+(int)m_dataSymbolsCorrected.size(), m_Params->GetNumPreambleSymbolsFinal(), (int) m_dataSymbolsCorrected.size());
    fprintf(thefile, "Sample Rate:   %f [Hz] \n", m_sampleRate);
    fprintf(thefile, "CP Timing Adj: %f %c%c%c \n", m_Params->GetSymbolTimeOffsetPercent(), '[', '%',']');
    fprintf(thefile, "    Preamble:    CP adj %lu [samples] \n", m_Params->GetSymbolTimeOffsetSamples());
    fprintf(thefile, "    EQ and Data: CP adj %lu [samples] \n", m_Params->GetSymbolTimeOffsetSamples(m_Params->GetDataSymbolStart()));
    fprintf(thefile, "Preamble size: CP %lu [samples] Symbol %lu [samples] \n", m_Params->GetNumCpSamples(), m_Params->GetFftSize(m_Params->GetPreHeDataDuration()));
    fprintf(thefile, "EQ size:       CP %lu [samples] Symbol %lu [samples] \n", m_Params->GetNumCpSamples(m_Params->GetTgi()), m_Params->GetFftSize(m_Params->GetEqualizerDuration()*m_Params->GetNumEqSequences()));
    fprintf(thefile, "Data size:     CP %lu [samples] Symbol %lu [samples] \n", m_Params->GetNumCpSamples(m_Params->GetTgi()), m_Params->GetFftSize(m_Params->GetHesuDataDuration()));
    fprintf(thefile, "\n");

    fprintf(thefile, "Amplitude Track: %i\n", m_Params->GetAmplitudeTracking());
    fprintf(thefile, "Phase Track:     %i\n", m_Params->GetPhaseTracking());
    fprintf(thefile, "Timing Track:    %i\n", m_Params->GetTimingTracking());
    fprintf(thefile, "Data Eq:         %i\n", m_Params->GetDataEqualizer());
    fprintf(thefile, "Burst Detect:    %i\n", m_Params->GetPulseSearch());

    fprintf(thefile, "\n\n");
    fprintf(thefile, "-------------------------------------------------------------------\n");
    int startBin = m_Params->GetSubcarrierStartBin();
    int numSubsTotalHalf = m_Params->GetNumSubcarriersTotal()/2;
    for(size_t i = 0; i<m_dataEvmVsSymbol.size(); i++)
    {
        fprintf(thefile, "SymID %lu	modulationTypesVsSymbol %i	dataSymbolPilotPhase %f	dataSymbolPilotMag %f		dataSymbolPower %f [dB]	dataEvmVsSymbol %f		| \n\n", i,  m_modulationTypesVsSymbol[i] ,m_dataSymbolPilotPhase[i], m_dataSymbolPilotMag[i], 10.0*log10(m_dataSymbolPower[i] + 1e-20), m_dataEvmVsSymbol[i]);

        for(int x = 0; x<numSubsTotalHalf; x++)
        {
            fprintf(thefile, "%f	", m_evmVsSubcarrier[i][m_evmVsSubcarrier[i].size()-numSubsTotalHalf +x- startBin+1]);
        }
        for(int x = startBin; x<numSubsTotalHalf+startBin; x++)
        {
            fprintf(thefile, "%f	",  (m_evmVsSubcarrier[i][x]));
        }

        fprintf(thefile, "\n");
    }
    fprintf(thefile, "\n ========== End of WLAN Tx Calc Report ==========");

    fclose(thefile);
}

void Dot11Dsp::cfoFineEstimation()
{
    TimingProfiler runProfiler("cfoFineEstimation"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    std::vector<double>ramp(m_dataSymbolPilotPhase.size());
    double sl, o;

    for(size_t i = 0; i<m_dataSymbolPilotPhase.size(); i++)
        ramp[i] = i;

    m_math->LeastSquaresFit(m_dataSymbolPilotPhase, ramp, sl, o);

    double radz = sl * M_PI_over_180;
    radz/=4e-6;
    radz/= ( -M_2_times_PI );

    if(m_Params->GetDebugLevel() == DUMP_FILES){
        printf("m_fineFreqCorrection %f original CFO %f updated CFO %f \n", radz, m_freqError, m_freqError+radz);
    }

    if(!std::isnan(radz)){
        m_fineFreqCorrection = radz;
        m_freqError+=radz;
    }
} // cfoFineEstimation()

void Dot11Dsp::computeSymClockError()
{
    TimingProfiler runProfiler("computeSymClockError"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    int nelem = m_dataSymbolPilotPhaseSlope.size();
    std::vector<double>   ramp(nelem);
    std::vector<double>   delayPerSymbol(nelem);
    double sl, o;
    double slopeRad;
    const double tempVar = M_2_times_PI * m_Params->GetDeltaFPreHe();
    for(int i = 0; i<nelem; i++)
    {
        ramp[i] = i;
        slopeRad = m_dataSymbolPilotPhaseSlope[i] * M_PI_over_180;
        delayPerSymbol[i] = slopeRad/(tempVar);
    }
    m_math->LeastSquaresFit(delayPerSymbol, ramp, sl, o);

    if(!std::isnan(sl)){
        m_symbolClockErrorPpm = -1e6*((fabs(sl))/(4e-6));
    }
} // computeSymClockError()

void Dot11Dsp::calculateCpe(int symIdx, double &phaseCorrectionDegrees, double &magCorrection)
{
    if(symIdx >= static_cast<int>(m_dataSymbolsCorrected.size()))
    {
        fprintf(stderr, "Dot11Dsp::calculateCpe::ERROR->Invalid symbol Index!\n");
        return;
    }

    std::vector<int> pilots;
    std::vector<int> pilotSubcarriers;
    m_Params->GetPilotFftBins(pilots);		//these are ordered from lowest freq to largest freq
    m_Params->GetPilotSubcarriers(pilotSubcarriers);
    size_t pilotsSize = pilots.size();
    double pilotPower = 0;
    std::vector<double> pilotPhases(pilotsSize);
    std::complex<double> val;
    double pilotScale = 0;
    QBPSKDecoder decoder;

    std::vector< std::complex<double> > idealpilots;
    std::vector<double> evmSpectrum;

    decoder.Decode(m_dataSymbolsCorrected[symIdx], pilots, idealpilots, evmSpectrum);

    double pilotAbs = 0.0;
    std::complex<double> tempVar(0.0, 0.0);

    for(size_t i =0; i<pilotsSize; i++)
    {
        pilotAbs = std::abs(m_dataSymbolsCorrected[symIdx][pilots[i]]);
        pilotPower+=pilotAbs*pilotAbs;		//power to the pilots

        val = idealpilots[pilots[i]];

        tempVar = val/m_dataSymbolsCorrected[symIdx][pilots[i]];
        pilotPhases[i] = std::arg(tempVar);
        pilotScale += std::abs(tempVar);
    }
    pilotPower/=pilotsSize;
    pilotPower=sqrt(pilotPower);
    pilotScale/=pilotsSize;
    double corrphase = 0.0;
    for(size_t i = 0; i<pilotsSize; i++)
    {
        if (fabs(pilotPhases[0] - pilotPhases[i]) > M_PI)
        {
            if (pilotPhases[0]<0.0)
            {
                pilotPhases[i] = pilotPhases[i] - M_2_times_PI;
            } else
            {
                pilotPhases[i] = pilotPhases[i] + M_2_times_PI;
            }
        }
        corrphase+=pilotPhases[i];
    }
    corrphase/=(double)pilotsSize;

    phaseCorrectionDegrees = corrphase * M_180_over_PI;
    magCorrection = pilotScale;

    ////////////////////////////
    //Track timing
    ////////////////////////////
    std::vector<double> subcarriers(pilotSubcarriers.size());
    double slope, offset;
    for(size_t i = 0; i<pilotSubcarriers.size(); i++)
    {
        subcarriers[i] = (double)pilotSubcarriers[i];
    }
    m_math->LeastSquaresFit(pilotPhases, subcarriers, slope, offset);		//offset should be exactly the same as corrphase

    m_dataSymbolPilotPhaseSlope.push_back(slope * M_180_over_PI);
    applyPhaseCorrections( m_dataSymbolsCorrected[symIdx], slope,offset);
}

double Dot11Dsp::EstimateCarrierPhaseFromEq(const std::vector< std::complex<double> > &msrfd, const std::vector< std::complex<double> > &reffd, double /*sampleRate*/, double &magScale)
{
    int signalSize = msrfd.size();
    std::vector< std::complex<double> > cdiv(signalSize); //not being used
    std::vector<double>  phase(signalSize);
    std::vector<double>  ramp(signalSize);
    std::vector<double>  weightArray(signalSize);

    double maxWeight = 0.0;
    double powmsr = 0.0, powref = 0.0;
    for(int i = 0; i<signalSize; i++)
    {
        cdiv[i] = msrfd[i]*std::conj(reffd[i]);
        phase[i] = (std::arg(cdiv[i]));
        weightArray[i] = (std::abs(reffd[i]));
        if(weightArray[i] > maxWeight  && i>0)
            maxWeight = weightArray[i];

        powmsr+=std::norm(msrfd[i]);
        powref+=std::norm(reffd[i]);
    }
    magScale = sqrt(powref/powmsr);

    double maglimit = maxWeight/8;
    for(int i = 0; i<signalSize; i++)
    {
        if(weightArray[i]<maglimit)
        {
            weightArray[i] = 0.00;
            phase[i]=0.0;
        }
        weightArray[i]/=maxWeight;
    }

    int signalSizeHalf = signalSize/2;
    int count = 0;

    std::vector<double> fshift(signalSize);
    std::vector<double> fshiftsave(signalSize);
    std::vector<double> weights(signalSize);

    for(int i = 0; i<signalSizeHalf; i++)
    {
        weights[i] = weightArray[signalSizeHalf+i];
        fshift[i] = phase[signalSizeHalf  +i];
        fshiftsave[i] = phase[signalSizeHalf  +i];
        ramp[count] = count;
        count++;
    }

    for(int i = 0; i<signalSizeHalf; i++)
    {
        weights[signalSizeHalf+i] = weightArray[i];
        fshift[signalSizeHalf+i] = phase[i];
        fshiftsave[signalSizeHalf+i] = phase[i];

        ramp[count] = count;
        count++;
    }

    fshift[signalSizeHalf] = 0.00 ;

    m_math->PhaseUnwrapRad(fshiftsave, M_PI, fshift );

    weights[signalSizeHalf] = 0.0;

    double gainz;
    double offsetz;

    m_math->LeastSquaresFitWeighted(fshift, ramp, weights, gainz, offsetz);

    double phasecarrier = ramp[ramp.size()/2]*gainz + offsetz;

    return(phasecarrier);
}

std::vector<std::complex<double> > Dot11Dsp::newFFT(std::vector<std::complex<double> > &input)
{
    std::vector<std::complex<double> > freqDomain(input.size());

    m_Fft->ScaledFft(input, freqDomain);

    double length = input.size();
    for(auto &bin : freqDomain){
        bin = bin/length;
    }
    
    return freqDomain;
}
std::vector<std::complex<double> > Dot11Dsp::IFFT(std::vector<std::complex<double> > &input)
{
    std::vector<std::complex<double> > output(input.size());
    std::vector<std::complex<double> > spectrum = input;
    
    double length = input.size();
    for(auto &bin : spectrum){
        bin = bin*length;
    }
    m_Fft->InverseFft(spectrum, output);

    return output;
}
std::vector<double> Dot11Dsp::PowerFFT(std::vector<std::complex<double> > &input)
{
    auto output = newFFT(input);
    std::vector<double> power;
    
    for(auto &sample : output){
        power.emplace_back(std::norm(sample));
    }
    return power;
}
double Dot11Dsp::AvgSegment(std::vector<double> &inAry , int indexStart , int indexStop)
{
    double avgVal;
    int i;
    avgVal = 0.0;
    for ( i = indexStart ; i < indexStop ; ++i )
        avgVal += inAry [ i ];
    avgVal /= ( 1 + indexStop - indexStart );
    return ( avgVal );
}
std::vector<double> Dot11Dsp::GetPhaseDifference(std::vector<std::complex<double> > &reference, std::vector<std::complex<double> > &capture)
{
    std::vector<std::complex<double> > refSpec = newFFT(reference);
    std::vector<std::complex<double> > capSpec = newFFT(capture);
    
    std::vector<double> phaseDiff(reference.size());
    std::transform( capSpec.begin(), 
                    capSpec.end(), 
                    refSpec.begin(), 
                    phaseDiff.begin(), 
                    [](std::complex<double> &arg1, std::complex<double> &arg2){
                            return std::arg(arg1/arg2);
                        });
    
    return phaseDiff;
}
void Dot11Dsp::FftShift(std::vector<double> &input)
{
    std::rotate(input.begin(), input.begin()+input.size()/2, input.end());
}
void Dot11Dsp::PhaseUnwrapWithLocalAverage(std::vector<double> &phase, int activeHi, int activeLow, bool degrees)
{
    double locAvg;
    double phaseOffset;
    double halfRotation;
    double fullRotation;
    if(degrees){
        halfRotation = 180.0;
        fullRotation = 360.0;
    }
    else{
        halfRotation = M_PI;
        fullRotation = 2*M_PI;
    }

    int i = 0;
    phaseOffset = 0.0;
    for ( i = activeLow  ; i < activeHi  ; ++i )
        {
        if ( phase [i + 1 ] + phaseOffset <  phase [ i ] - halfRotation )
            phaseOffset += fullRotation;
        else if ( phase [ i + 1 ] + phaseOffset >  phase [ i ] + halfRotation )
            phaseOffset -= fullRotation;
        phase [i + 1 ] += phaseOffset;
        }

    phaseOffset = 0.0;
    i =  activeLow +101;
    locAvg = AvgSegment ( phase , i - 100 , i-1 );
    for ( i =  activeLow +101  ; i <= activeHi  ; ++i )
        {
        locAvg += ( phase [ i - 1 ] - phase [ i - 100 ] ) / 100;
        if ( phase [ i ] - locAvg + phaseOffset < - halfRotation )
            phaseOffset += fullRotation;
        else if ( phase [ i ] - locAvg + phaseOffset > halfRotation )
            phaseOffset -= fullRotation;
        phase [ i ] += phaseOffset;
        }
    phaseOffset = 0.0;
    i =  activeHi - 101;
    locAvg = AvgSegment ( phase , i+1 , i + 100 );
    for ( i = activeHi - 101 ; activeLow < i  ; --i )
        {
        locAvg += ( phase [ i+1 ] - phase [ 100 + i ] ) / 100;
        if ( phase [i  ] - locAvg  + phaseOffset < - halfRotation )
            phaseOffset += fullRotation;
        else if ( phase [ i ] - locAvg + phaseOffset > halfRotation )
            phaseOffset -= fullRotation;
        phase [ i ] += phaseOffset;
        }
    phase [ 0 ] = locAvg;

}
std::vector<double> Dot11Dsp::GetSpectrumPowerNormalized(std::vector<std::complex<double> > &inputTimeArray)
{
    std::vector<double> power = PowerFFT(inputTimeArray);
    
    FftShift(power);
    
    auto maxElement = std::max_element(power.begin(), power.end());
    auto maxPower = *maxElement;
    
    for(auto &element : power){
        element /= maxPower; //normalize
    }
    return power;
}
void Dot11Dsp::ApplyPhaseCorrection(std::vector<std::complex<double> > &timeDomain, std::vector<double> &phases)
{
    std::vector<std::complex<double> > spectrum = newFFT(timeDomain);
    std::vector<std::complex<double> > correction(spectrum.size());

    std::transform( spectrum.begin(), 
                    spectrum.end(), 
                    phases.begin(), 
                    correction.begin(), 
                    [](std::complex<double> &arg1, double arg2){
                        return arg1*std::complex<double>{cos(arg2), sin(arg2)};
                    });

    timeDomain = IFFT(correction);
}
void Dot11Dsp::Least_squares_fit_weighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset)
{
    size_t nelements = y_values.size();
    if(nelements!=x_values.size())
    {
        fprintf(stderr, "LSFW->nelements not equal to xvalues size\n");
        return;
    }
    double D;

    double sum_x_squared = 0.0;
    double sum_x = 0.0;
    double sum_xy = 0.0;
    double sum_y = 0.0;
    double sum_w = 0.0;
    for(size_t i = 0; i<nelements; i++)
    {

        sum_x += ((double)x_values[i] * weights[i]);
        sum_y  += ((double)y_values[i] * weights[i]);
        sum_xy += ( (double)(x_values[i]*y_values[i]*weights[i]));
        sum_x_squared += ((double)(x_values[i]*x_values[i]*weights[i]));
        sum_w+=weights[i];
    }


    D   =  (double)(sum_w)*sum_x_squared - sum_x * sum_x;

    gain  = ((double)(sum_w)*sum_xy - sum_x * sum_y ) /D;
    offset = (sum_y * sum_x_squared - sum_x * sum_xy) /D;
}
std::vector<double> Dot11Dsp::GetBestFitPhaseLine(std::vector<double> &phaseErr, std::vector<double> &powers)
{
    double gain, offset;
    std::vector<double> pvals(phaseErr.size());
    std::vector<double> rampy(phaseErr.size());
    std::vector<double> weights(phaseErr.size());
    for(size_t i = 0;i<pvals.size();i++)
    {   
        pvals[i] = phaseErr[i]*180.0/M_PI;
        rampy[i] = i;
        // building the weight array 
        if(pvals[i] == 0.0)weights[i] = 0.0;
        else
        { weights[i] = 1;
            if(powers[i] < 0.000125) // guessing the noise floor to be around 0.000125
                weights[i] = 0;
        }
    }

    Least_squares_fit_weighted(pvals,rampy, weights,  gain,  offset);

    std::vector<double> rampit(phaseErr.size());
    for(size_t i = 0;i<pvals.size();i++)
    {  
        rampit[i] = (rampy[i]*gain+offset)*M_PI/180.0;
    }
    
    return rampit;
}
std::vector<double> Dot11Dsp::CorrelateComplex(std::vector<std::complex<double> > &pattern, std::vector<std::complex<double> > &search){
    auto inputSpec = newFFT(pattern);
    auto searchSpec = newFFT(search);

    std::vector<std::complex<double> > correlation(pattern.size());
    std::transform(searchSpec.begin(), searchSpec.end(), inputSpec.begin(), correlation.begin(), [](std::complex<double> &arg1, std::complex<double> &arg2){
        return arg1*std::conj(arg2);
        });
    auto corrArray = IFFT(correlation);
    std::vector<double> output(corrArray.size());
    std::transform(corrArray.begin(), corrArray.end(), output.begin(), [](std::complex<double> &arg1){ return sqrt(std::norm(arg1)); });
    return output;
}
double Dot11Dsp::LocateInterpolatedPeak(const std::vector<double> &searchData)
{
    auto maxIter = std::max_element(searchData.begin(), searchData.end());
    auto peakSampleLocation = std::distance(searchData.begin(), maxIter);
    auto magAtPeak = searchData[peakSampleLocation];
    
    //catching wrap around cases
    double magAtPeakMinusOne = (peakSampleLocation == 0 ? searchData[searchData.size()-1] : searchData[peakSampleLocation -1]);  
    double magAtPeakPlusOne = (peakSampleLocation == int(searchData.size())-1 ? 0 : searchData[peakSampleLocation + 1]);
    
    auto peakAdjustment = (magAtPeakPlusOne - magAtPeakMinusOne) / (2 * (2 * magAtPeak - magAtPeakPlusOne - magAtPeakMinusOne));
    double peakLocation = peakSampleLocation + peakAdjustment;
    
    //again need to adjust if it should wrap around
    if(peakLocation < 0)
        peakLocation = searchData.size()-1 + peakLocation;
    
    if(peakLocation > searchData.size()-1)
        peakLocation = peakLocation - searchData.size()-1;
        
    if(std::isnan(peakLocation)){
        peakLocation = 0;
    }
        
    return peakLocation;
}
void Dot11Dsp::FractionalSampleAlignment(double delay, std::vector<std::complex<double> > &input)
{   
    double slope = (delay * 2*M_PI) / input.size();
    double offset = -(delay * 2 * M_PI)/2;
    
    auto ramp = [&slope, &offset](int i){
        return slope*i+offset;
    };
    
    std::vector<std::complex<double> > phaseRamp;
    phaseRamp.reserve(input.size());
    
    for(unsigned i = 0; i < input.size(); ++i){
        phaseRamp.emplace_back(std::complex<double>{
            cos(ramp(i)), 
            sin(ramp(i))
        });
    }

    auto freqArray = newFFT(input);
    
    auto dc_nyq = freqArray[0];
    std::rotate(phaseRamp.begin(), phaseRamp.begin()+phaseRamp.size()/2, phaseRamp.end());
    
    std::transform(freqArray.begin(), 
                    freqArray.end(), 
                    phaseRamp.begin(),  
                    freqArray.begin(), 
                    [](std::complex<double> arg1, std::complex<double> arg2) { return arg1*arg2; });
                
    freqArray[0] = dc_nyq;
        input = IFFT(freqArray);
}
void Dot11Dsp::IntegerSampleAlignment(int delay, std::vector<std::complex<double> > &input)
{
    if(delay > int(input.size())-1){
        // std::cout << "SampleAlignment::Error delay exceeds input size " << std::endl;
        return;
    }
    std::rotate(input.begin(), input.begin()+delay, input.end());
}
void Dot11Dsp::SampleAlignment(double delay, std::vector<std::complex<double> > &input, bool alignFractional)
{
    if(delay < 0 ){
        // std::cout << "function doesn't support negative delay" << std::endl;
        return;
    }
        
    auto roundedDelay = floor(delay);
    auto sampleDelay = static_cast<int>(roundedDelay);
    auto fractionalDelay = delay - sampleDelay;
    
    if(sampleDelay != 0){
        IntegerSampleAlignment(sampleDelay, input);
        // printf("    doing IntegerSampleAlignment...\n");
    }

    if((fractionalDelay != 0.0) && alignFractional){
        FractionalSampleAlignment(fractionalDelay, input);
        // printf("    doing FractionalSampleAlignment...\n");
    }
}
void Dot11Dsp::AlignSignalToReference(std::vector<std::complex<double> > &reference, std::vector<std::complex<double> > &signal)
{
    auto corrArray = CorrelateComplex(reference, signal);
    auto signalLoc = LocateInterpolatedPeak(corrArray);
    SampleAlignment(signalLoc, signal, true);
}
/// Normalize a vector (in-place)
void Dot11Dsp::scaleToRSS(std::vector<std::complex<double>> &array)
{
    // Scale to RSS
    double maxElement = 0;
    double env;
    
    for(size_t i = 0; i<array.size(); ++i)
    {
        env = std::abs(array[i]);
        if(env > maxElement)
            maxElement = env;  
    }
    
    if (maxElement > 0)
    {
            for(size_t i = 0; i<array.size(); ++i)
            array[i] /= maxElement;
    }
}
bool Dot11Dsp::IsPowerOfTwo(unsigned value)
{
    unsigned bits = sizeof(value)*8;
    unsigned num  = 0;

    for(size_t i = 0; i<bits; ++i)
    {
        num += (value & 1);

        if(num > 1)
            return(false);

        value>>=1;
    }

    return(true);
}
bool Dot11Dsp::IsGoodFftSize(unsigned fftSize, bool allowSlowFft)
{
    unsigned i;
    // unsigned thenumber=value;

    if(IsPowerOfTwo(fftSize))
        return(true);

    // Must be even
    if (fftSize % 2 != 0)
        return false;

    // If the number is even, then a slow Fft works
    if (allowSlowFft)
        return true;

    std::vector<unsigned> factorz;

    for(i=2; i <= fftSize; ++i)
    {
        if((fftSize % i) == 0)
        {
            if((i!=2)&&(i!=3)&&(i!=5))
                return(false);

            fftSize/=i;

            if(fftSize == 1)
                break;

            i=1;
        }
    }

    return(true);
}
unsigned Dot11Dsp::findFftSize(unsigned value, bool allowLargerSize, bool allowSlowFft)
{
    std::map<unsigned, unsigned>  m_FftSizeMap;
    int two, three, five;
    two   = 2;
    three = 1;
    five  = 1;
    int currentValue;
    int closestValue=0;
    int compare = value;
    int diff1, diff2;

    if(allowLargerSize)
        compare += (value/2);

    if(m_FftSizeMap.count(value))
        return(m_FftSizeMap[value]);

    if(IsGoodFftSize(value, allowSlowFft))
    {
        m_FftSizeMap[value] = value;
        return(value);
    }

    currentValue = two;
    while(two<=compare )
    {
        three=1;
        while((three*two)<=compare )
        {
            five=1;
            while((three*two*five)<=compare )
            {
                currentValue = three*two*five;
                diff1 = currentValue - value;
                diff2 = closestValue-value;
                // printf("Diff1 = %i    Diff2 = %i    %u    %u \n", diff1, diff2, closestValue, currentValue);
                if(abs(diff1) < abs(diff2))
                {
                    closestValue = currentValue;
                    // printf("  -----   >   closestValuye = %u   Current Value = %u\n", closestValue, currentValue);
                }
                five*=5;
            }
            three*=3;
        }
        two*=2;
    }
    m_FftSizeMap[value] = closestValue;
    return(closestValue);
}
void Dot11Dsp::Least_squares_fit (double *y_values, int *x_values, double * res, unsigned long nelm)
{
    unsigned long i;
    double  sum_x=0;
    double  sum_x_squared=0;
    double  sum_xy=0;
    double  sum_y=0;
    double  D;

    double tempXval = 0;

    for (i=0; i<nelm; i++)
    {
        tempXval = (double)x_values[i];
        sum_x += tempXval;
        sum_y  += y_values[i];
        sum_xy += (tempXval*y_values[i]);
        sum_x_squared += (tempXval*tempXval);
    }

    D   =  (double)(nelm)*sum_x_squared - sum_x * sum_x;
 
    res[1]  = ((double)(nelm)*sum_xy - sum_x * sum_y ) /D;
    res[0] = (sum_y * sum_x_squared - sum_x * sum_xy) /D;
}

void cmulfConjugate(double *v1, long i1, double *v2,long i2,double *v3,long i3, long nel)
{
    long     i,ri1=i1,ri2=i2,ri3=i3,rnel=nel;
    double    *rv1=v1,*rv2=v2,*rv3=v3;
    double    *rv1IM=&rv1[1],*rv2IM=&rv2[1],*rv3IM=&rv3[1];


    for (i = 0; i < rnel; i++)
    {
        *rv3 = (*rv1 * *rv2)+(*rv1IM * *rv2IM);     //*rv3 = (*rv1 * *rv2)-(*rv1IM * *rv2IM);
        *rv3IM = (*rv1IM * *rv2) - (*rv1 * *rv2IM); //*rv3IM = *rv1 * *rv2IM + *rv1IM * *rv2;

        rv1 = &rv1[ri1];
        rv2 = &rv2[ri2];
        rv3 = &rv3[ri3];
        rv1IM = &rv1IM[ri1];
        rv2IM = &rv2IM[ri2];
        rv3IM = &rv3IM[ri3];
    }
}

void Dot11Dsp::computeIqSkewUsingDataSymbols()
{ 
    // COMPUTE IQ SKEW using data symbols only!!!!!
    //  Due to a lack of symmetric phases in the FFT of the VHT-LTF on 40MHz only (phase mask does not have pos and neg states, only negative), we 
    //  need a different approach to compute IQ Skew.
    const size_t eqStartSymbol = m_Params->GetEqSequenceStart();
    const size_t fftSize = m_Params->GetFftSize(eqStartSymbol);
    const size_t numsublHalf = m_Params->GetHighestSubcarrierIndex();
    const double deltaRange = 1e-7; //handling numerical oddities between 360 degrees and 0 degree
    const double fullCircleAngle = 360.0;
    const double halfCircleAngle = 180.0;
    const double epsilonStdVar = std::numeric_limits<double>::epsilon();
    double tempArcVal = 0, slopeQ=0, offQ=0, slopeI=0, offI=0;
    size_t i, j, fitCounter=0;

    std::vector< std::complex<double> > msrTime(fftSize);
    std::vector< std::complex<double> > idealTime(fftSize);
    std::vector< std::complex<double> > msrI(fftSize);
    std::vector< std::complex<double> > msrQ(fftSize);
    std::vector< std::complex<double> > idealI(fftSize);
    std::vector< std::complex<double> > idealQ(fftSize);
    std::vector< std::complex<double> > msrFftI(fftSize);
    std::vector< std::complex<double> > idealFftI(fftSize);
    std::vector< std::complex<double> > msrFftQ(fftSize);
    std::vector< std::complex<double> > idealFftQ(fftSize);
    std::vector< std::complex<double> > divI(fftSize);
    std::vector< std::complex<double> > divQ(fftSize);
    std::vector<double> arcTanI(fftSize), arcTanQ(fftSize);
    std::vector<double> arcTanToBeFitQNew, arcTanToBeFitINew, indicesVecNew, indicesVecNewI;

    for(i = 0; i<m_dataSymbolsIdeal.size(); i++)
    {
        msrI.clear();
        msrQ.clear();
        idealI.clear();
        idealQ.clear();
        msrFftI.clear();
        idealFftI.clear();
        msrFftQ.clear();
        idealFftQ.clear();
        divI.clear();
        divQ.clear();

        msrI.resize(fftSize);
        msrQ.resize(fftSize);
        idealI.resize(fftSize);
        idealQ.resize(fftSize);
        msrFftI.resize(fftSize);
        idealFftI.resize(fftSize);
        msrFftQ.resize(fftSize);
        idealFftQ.resize(fftSize);
        divI.resize(fftSize);
        divQ.resize(fftSize);

        msrTime.clear();
        idealTime.clear();
        m_Fft->InverseFft(m_dataSymbolsCorrected[i], msrTime);
        m_Fft->InverseFft(m_dataSymbolsIdeal[i], idealTime);

        m_math->NormalizeToAveragePower(msrTime);
        m_math->NormalizeToAveragePower(idealTime);

        for(j = 0; j<fftSize; j++){
            msrI[j].real(msrTime[j].real()) ;
            msrQ[j].real(msrTime[j].imag()) ;
            
            idealI[j].real(idealTime[j].real()) ;
            idealQ[j].real(idealTime[j].imag()) ;
        }

        m_Fft->ScaledFft(msrI, msrFftI);
        m_Fft->ScaledFft(msrQ, msrFftQ);
        m_Fft->ScaledFft(idealI, idealFftI);
        m_Fft->ScaledFft(idealQ, idealFftQ);

        //OPTIMIZE HERE.....
        //build divI and divQ only for occupied subcarriers and shift arrays all at once 
        //using numsublHalf (do it for the first half ie negative spectrum and second half ie pos spectrum)
        for(j = 1;j<fftSize; j++){ //skipping DC values
            if(std::abs(idealFftI[j]) > epsilonStdVar)
                divI[j] = msrFftI[j] / idealFftI[j];
            if(std::abs(idealFftQ[j]) > epsilonStdVar)
                divQ[j] = msrFftQ[j] / idealFftQ[j];
        }
        //DEBUG
        // saveComplexDoubleArray("/tmp/"+m_Params->GetUniqueCalcId()+"_divI.txt", divI);
        // saveComplexDoubleArray("/tmp/"+m_Params->GetUniqueCalcId()+"_divQ.txt", divQ);

        for(j = 0; j<fftSize; j++){ //wrapping phase values for each I and Q branches
            tempArcVal = 0;
            tempArcVal = (std::arg(divI[j])*(M_180_over_PI))+fullCircleAngle;
            tempArcVal = tempArcVal/fullCircleAngle;
            tempArcVal = (tempArcVal - std::floor(tempArcVal + deltaRange)) * fullCircleAngle; 
            if( (std::abs(tempArcVal) >= (fullCircleAngle - deltaRange)) && (std::abs(tempArcVal) <= (fullCircleAngle + deltaRange)) )   
                tempArcVal = 0;  
            if(tempArcVal > halfCircleAngle && tempArcVal < fullCircleAngle) // between PI and -PI
                tempArcVal = tempArcVal - fullCircleAngle;
            arcTanI[j] += tempArcVal ;
            
            tempArcVal = 0;
            tempArcVal = (std::arg(divQ[j])*(M_180_over_PI)) + fullCircleAngle;
            tempArcVal = tempArcVal/fullCircleAngle;
            tempArcVal = (tempArcVal - std::floor(tempArcVal + deltaRange)) * fullCircleAngle; 
            if( (std::abs(tempArcVal) >= (fullCircleAngle - deltaRange)) && (std::abs(tempArcVal) <= (fullCircleAngle + deltaRange)) )   
                tempArcVal = 0;     
            if(tempArcVal > halfCircleAngle && tempArcVal < fullCircleAngle) // between PI and -PI
                tempArcVal = tempArcVal - fullCircleAngle;  
            arcTanQ[j] += tempArcVal ;       
        }
        // saveRealDoubleArray("/tmp/"+m_Params->GetUniqueCalcId()+"_arcTanI.txt", arcTanI);
        // saveRealDoubleArray("/tmp/"+m_Params->GetUniqueCalcId()+"_arcTanQ.txt", arcTanQ);
    }//loop over data symbols

    //DEBUG 
    // for(j=0;j<fftSize;j++){
    //     arcTanI[j]/=m_dataSymbolsIdeal.size();
    //     arcTanQ[j]/=m_dataSymbolsIdeal.size();
    // }
    // saveRealDoubleArray("/tmp/"+m_Params->GetUniqueCalcId()+"_arcTanToBeFitINewAvg.txt", arcTanI);
    // saveRealDoubleArray("/tmp/"+m_Params->GetUniqueCalcId()+"_arcTanToBeFitQNewAvg.txt", arcTanQ);

    arcTanToBeFitQNew.clear();
    arcTanToBeFitINew.clear();
    indicesVecNew.clear();
    indicesVecNewI.clear();
    fitCounter=0;
    for(j = fftSize-numsublHalf; j<fftSize; j++){
        if(arcTanQ[j] != 0){
            arcTanToBeFitQNew.push_back(arcTanQ[j]/m_dataSymbolsIdeal.size()); //calculating average here...
            indicesVecNew.push_back(fitCounter);
        }
        if(arcTanI[j] != 0){
            arcTanToBeFitINew.push_back(arcTanI[j]/m_dataSymbolsIdeal.size()); //calculating average here...
            indicesVecNewI.push_back(fitCounter);
        }
        fitCounter++;
    }
    for(j = 0;j<numsublHalf;j++){
        if(arcTanQ[j] != 0){
            arcTanToBeFitQNew.push_back(arcTanQ[j]/m_dataSymbolsIdeal.size()); //calculating average here...
            indicesVecNew.push_back(fitCounter);
        }
        if(arcTanI[j] != 0){
            arcTanToBeFitINew.push_back(arcTanI[j]/m_dataSymbolsIdeal.size()); //calculating average here...
            indicesVecNewI.push_back(fitCounter);
        }
        fitCounter++;
    }
    m_math->LeastSquaresFit(arcTanToBeFitQNew, indicesVecNew, slopeQ, offQ);
    m_math->LeastSquaresFit(arcTanToBeFitINew, indicesVecNewI, slopeI, offI);
    double tempResult = ((((slopeQ-slopeI) * M_PI_over_180) / m_Params->GetSubcarrierSpacing()) / M_2_times_PI);
    if(!std::isnan(tempResult))
        m_iqSkewSecs = tempResult;

    // printf("        [symSkewAVG....]--> slopeI %f slopeQ %f  symSkewAVG %.17g \n", i, slopeI, slopeQ, m_iqSkewSecs);
    // printf("temp %f %f IMB %f QUAD %f \n", offI, offQ, std::abs(std::complex<double>(offI, offQ)), std::arg(std::complex<double>(offI, offQ))*M_180_over_PI);
}// computeIqSkewUsingDataSymbols()

void Dot11Dsp::correctSkewIQForQuadError(const std::vector<std::complex<double>> &inputArray, const double duration, const double skewSeconds,
                            int symbolStartIndex,
                            const int numLstfSymbols,
                            const size_t fftSize,
                            const size_t cpBackoffSamples,
                            const int numSamplesPerSymbol,
                            std::vector< std::vector<std::complex<double> > > &lstfCorrectedFreqDomain){
    const size_t array_size = inputArray.size() / 2;
    const size_t array_sizeTimesTwo = inputArray.size();
    const double    slope      = skewSeconds * duration * (M_PI+M_PI);
    const double    offset     = 0.0;
    std::vector<double>  phase_ramp(array_size);
    for(size_t i=0; i<array_size; i++){
        phase_ramp[i] = offset + (slope * i);
    }
    std::vector<double> cplx_aryReal(array_sizeTimesTwo);
    for(size_t i=0; i<array_size; i++){
        cplx_aryReal[i+i] = cos(phase_ramp[i]);
        cplx_aryReal[i+i+1] = sin(phase_ramp[i]);
    }
    std::vector<double> q_aryReal(array_sizeTimesTwo);
    for(size_t i=0; i<array_sizeTimesTwo; i++){
        q_aryReal[i] = inputArray[i].imag();
    }

    std::vector<double> qFftReal(array_sizeTimesTwo);
    m_Fft->ScaledFft( &q_aryReal[0], &qFftReal[0], array_sizeTimesTwo);
    std::complex<double> dc_nyq;
    dc_nyq = std::complex<double>(qFftReal[0], qFftReal[1]);

    for(size_t i=0; i<array_size/2; i++){
        std::complex<double> tempResult = std::complex<double>(qFftReal[i+i], qFftReal[i+i+1]) * std::complex<double>(cplx_aryReal[i+i], cplx_aryReal[i+i+1]);
        qFftReal[i+i] = tempResult.real();
        qFftReal[i+i+1] = tempResult.imag();
    }

    qFftReal[0] = dc_nyq.real();
    qFftReal[1] = dc_nyq.imag();
    m_Fft->InverseFft(&qFftReal[0], &q_aryReal[0], array_sizeTimesTwo);

    std::vector< std::complex<double> > msrSliceTemp;
    std::vector< std::complex<double> > msrSlice(fftSize);
    for(int k=0; k<numLstfSymbols; k++){
        //Applying CP Backoff
        for(size_t i = symbolStartIndex, j = 0; j<fftSize-cpBackoffSamples; j++, i++){
            msrSlice[j].real(inputArray[i].real());
            msrSlice[j].imag(q_aryReal[i]);
        }
        for(size_t i = symbolStartIndex-cpBackoffSamples, j = fftSize-cpBackoffSamples; j<fftSize; j++, i++){
            msrSlice[j].real(inputArray[i].real());
            msrSlice[j].imag(q_aryReal[i]);
        }
        symbolStartIndex += numSamplesPerSymbol;
        
        m_Fft->ScaledFft(msrSlice, msrSliceTemp);
        lstfCorrectedFreqDomain.push_back(msrSliceTemp);
    }
}// correctSkewIQForQuadError()

void Dot11Dsp::computeIqImbalanceAndQuadErrors()
{
    TimingProfiler runProfiler("computeIqImbalanceAndQuadErrors"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    const size_t dataSymbolStart = 0; //DOING LSTF sym
    const int numSamplesPerSymbol = m_Params->GetSymbolSize(dataSymbolStart);
    const size_t cpBackoffSamples = m_Params->GetSymbolTimeOffsetSamples(dataSymbolStart);
    const size_t fftSize = m_Params->GetFftSize(dataSymbolStart);

    std::vector< std::complex<double> > mfc(fftSize);
    std::vector< std::complex<double> > msrSlice(fftSize);
    std::vector< std::complex<double> > mfd(fftSize);
    std::vector< std::vector<std::complex<double> > > lstfCorrectedFreqDomain; // will be populated below after skew correction
    std::vector<double> tempNormVec(fftSize);
    
    bool dataValid = false;
    size_t symbolStartIndex = m_Params->GetSymbolStartIndex(dataSymbolStart) ;
    if(symbolStartIndex + fftSize < m_timeDomain.size()){
        dataValid = true;
    }

    /////////////////////////IQ imbalance /////////////////////////
    double accVal = 0;
    std::vector<int> tempActiveSubcarriers;
    std::vector< std::vector<int> >tempActiveSubcarriersPerSymbol;
    double gainImb = 0.0;
    double diffPower = 0;
    double diffPhase = 0;
    double tempPhaseWrapped = 0;
    int numLstfSymbols = 2;
    for(int k=0; k<numLstfSymbols; k++){
        if(!dataValid)
            break;
        
        if(symbolStartIndex + fftSize>=m_timeDomain.size() ){
            dataValid = false;
            break;
        }

        tempActiveSubcarriers.clear();
        accVal = 0;
        
        //Applying CP Backoff
        for(size_t i = symbolStartIndex, j = 0; j<fftSize-cpBackoffSamples; j++, i++){
            msrSlice[j] = m_timeDomainCorrected[i];
        }
        for(size_t i = symbolStartIndex-cpBackoffSamples, j = fftSize-cpBackoffSamples; j<fftSize; j++, i++){
            msrSlice[j] = m_timeDomainCorrected[i];
        }
        
        m_Fft->ScaledFft(msrSlice, mfd);

        for(size_t i = 0; i<fftSize; i++){
            mfc[i]=mfd[i]*m_hf[i];
            tempNormVec[i] = std::norm(mfd[i]);
            accVal += tempNormVec[i];
        }
        symbolStartIndex += numSamplesPerSymbol;
        
        //detect active subcarriers
        accVal/=fftSize;
        accVal+=accVal;
        for(size_t i = 0; i<fftSize; i++){
            if(tempNormVec[i] > accVal){
                tempActiveSubcarriers.emplace_back(i);
            }
        }
        tempActiveSubcarriersPerSymbol.emplace_back(tempActiveSubcarriers);

        //differentiate active adjacent subcarriers on LSTF
        //assumes there is an even number of subcarrier (x subcarrier pairs)
        size_t numDetectedSubs = tempActiveSubcarriers.size()/2;
        int detectedSubOne = 0;
        int detectedSubTwo = 0;
        diffPower = 0;
        diffPhase = 0;
        for(size_t i=0; i<numDetectedSubs; i++){
            detectedSubOne = tempActiveSubcarriers[i+i];
            detectedSubTwo = tempActiveSubcarriers[i+i +1];
            
            diffPower+= std::abs( (10.0*std::log10(tempNormVec[detectedSubOne])) - (10.0*std::log10(tempNormVec[detectedSubTwo]))  );
            tempPhaseWrapped = std::abs(std::arg(mfc[detectedSubOne])-std::arg(mfc[detectedSubTwo])) + M_2_times_PI;
            tempPhaseWrapped = tempPhaseWrapped/M_PI;
            double intPart, fracPart;
            fracPart = std::modf(tempPhaseWrapped, &intPart);
            tempPhaseWrapped =  fracPart * M_PI;
            if(tempPhaseWrapped > M_PI_over_2 )
                tempPhaseWrapped= std::abs(tempPhaseWrapped-M_PI);

            diffPhase+= tempPhaseWrapped;
            // printf("    detectedSubOne %i detectedSubTwo %i (tempNormVec[detectedSub] %f, tempNormVec[detectedSub+1]%f) diff %f ||| phaseOne %f phaseTwo %f phaseDiffUnwrapped %f \n", detectedSubOne, detectedSubTwo, (10.0*std::log10(tempNormVec[detectedSubOne])), (10.0*std::log10(tempNormVec[detectedSubTwo])), (10.0*std::log10(tempNormVec[detectedSubOne]))-(10.0*std::log10(tempNormVec[detectedSubTwo])),      std::arg(mfc[detectedSubOne]), std::arg(mfc[detectedSubTwo]), tempPhaseWrapped*M_180_over_PI );
        }//loop over subcarriers
        diffPower/=(double)numDetectedSubs;
        diffPhase/=(double)numDetectedSubs;
        // printf("IQimbalance_new SYM %i  %f [linear] %f [dB] diffPhase %f [rad] %f [deg]\n", k, std::pow(10, (diffPower/20.0)), diffPower, diffPhase, diffPhase*M_180_over_PI);

        gainImb += diffPower;
    }//loop over symbols
    
    if(!std::isnan(gainImb) && numLstfSymbols>0){
        m_magImbalanceLin = std::pow(10, ((gainImb/numLstfSymbols)/20.0));
    }

    /////////////////////////Quad Error /////////////////////////

    //trying to fix iqskew before quad error
    lstfCorrectedFreqDomain.clear();
    correctSkewIQForQuadError(m_timeDomainCorrected, m_sampleRate/(double)m_timeDomainCorrected.size(), -m_iqSkewSecs,
                                m_Params->GetSymbolStartIndex(0),
                                numLstfSymbols,
                                fftSize,
                                cpBackoffSamples,
                                numSamplesPerSymbol,
                                lstfCorrectedFreqDomain); //skew back
    //

    //This method uses the equalized lstf and the phase differences of differences (difference of phase difference pairs) of adjacent phases of the equalizer (this removes the phase offset from the equalizer)
    double newPhaseAvg = 0;
    for(size_t j=0; j<lstfCorrectedFreqDomain.size(); j++){
        std::vector<int> tempActiveSubcarriersLocal = tempActiveSubcarriersPerSymbol[j];
        size_t numDetectedSubs = tempActiveSubcarriersLocal.size()/2;
        std::vector<double> eqPhase(numDetectedSubs);
        std::vector<double> quadErr(numDetectedSubs);

        diffPower = 0;
        diffPhase = 0;
        int detectedSubOne = 0;
        int detectedSubTwo = 0;
        double eqPhaseOne = 0;
        double eqPhaseTwo = 0;
        double intPart = 0;
        double fracPart = 0;
        double phaseOne = 0;
        double phaseTwo = 0;
        double quadErrEqCorrectedAvg = 0;
        double quadErrEqCorrectedAvgLocal = 0;
        double quadErrEqCorrectedAvgPrevious = 0;
        double quadErrAvg = 0;
        bool alternatingSign = false;
        for(size_t i=0; i<numDetectedSubs; i++){
            detectedSubOne = tempActiveSubcarriersLocal[i+i];
            detectedSubTwo = tempActiveSubcarriersLocal[i+i +1];
            diffPower+= std::abs( (10.0*std::log10(lstfCorrectedFreqDomain[j][detectedSubOne])) - (10.0*std::log10(lstfCorrectedFreqDomain[j][detectedSubTwo]))  );  //DEBUG 
            phaseOne = std::arg(lstfCorrectedFreqDomain[j][detectedSubOne]);
            phaseTwo = std::arg(lstfCorrectedFreqDomain[j][detectedSubTwo]);
            tempPhaseWrapped = std::abs(phaseOne-phaseTwo) + M_2_times_PI;
            tempPhaseWrapped = tempPhaseWrapped/M_PI;
            fracPart = std::modf(tempPhaseWrapped, &intPart);
            tempPhaseWrapped =  fracPart * M_PI;
            if(tempPhaseWrapped > M_PI_over_2 )
                tempPhaseWrapped= std::abs(tempPhaseWrapped-M_PI);

            diffPhase+= tempPhaseWrapped;
            // printf("    newPhase detectedSubOne %i detectedSubTwo %i (tempNormVec[detectedSub] %f, tempNormVec[detectedSub+1]%f) diff[RESIDUAL IMBALANCE] %f ||| phaseOne %f phaseTwo %f phaseDiffUnwrapped %f \n", detectedSubOne, detectedSubTwo, (10.0*std::log10(std::norm(lstfCorrectedFreqDomain[j][detectedSubOne]))), (10.0*std::log10(std::norm(lstfCorrectedFreqDomain[j][detectedSubTwo]))), (10.0*std::log10(std::norm(lstfCorrectedFreqDomain[j][detectedSubOne])))-(10.0*std::log10(std::norm(lstfCorrectedFreqDomain[j][detectedSubTwo]))),      std::arg(lstfCorrectedFreqDomain[j][detectedSubOne])*M_180_over_PI, std::arg(lstfCorrectedFreqDomain[j][detectedSubTwo])*M_180_over_PI, tempPhaseWrapped*M_180_over_PI );
            eqPhaseOne = std::arg(m_hf[detectedSubOne])*M_180_over_PI;
            eqPhaseTwo = std::arg(m_hf[detectedSubTwo])*M_180_over_PI;
            eqPhaseOne = eqPhaseOne < 0 ? eqPhaseOne + 360.0 : eqPhaseOne;
            eqPhaseTwo = eqPhaseTwo < 0 ? eqPhaseTwo + 360.0 : eqPhaseTwo;
            if(std::abs(eqPhaseOne-eqPhaseTwo) > 180.0){
                eqPhaseOne = (eqPhaseOne > 0 && eqPhaseOne < 180.0) ? eqPhaseOne : (eqPhaseOne  - 360.0);
                eqPhaseTwo = (eqPhaseTwo > 0 && eqPhaseTwo < 180.0) ? eqPhaseTwo : (eqPhaseTwo  - 360.0);
            }
            eqPhase[i]=eqPhaseOne-eqPhaseTwo;
            quadErr[i]=tempPhaseWrapped*M_180_over_PI;
            // printf("    newPhase detectedSubOne %i detectedSubTwo %i phaseOne %f phaseTwo %f phaseDiffUnwrapped %f  |//| eqPhaseOne[%i] %f eqPhaseTwo[%i] %f  eqPhaseDiff %f  QUAD_ERR_EQ_corrected %f \n", detectedSubOne, detectedSubTwo,       phaseOne*M_180_over_PI, phaseTwo*M_180_over_PI, tempPhaseWrapped*M_180_over_PI , detectedSubOne, eqPhaseOne, detectedSubTwo, eqPhaseTwo, eqPhase[i], std::abs(tempPhaseWrapped*M_180_over_PI) - std::abs(eqPhase[i]));
            
            quadErrEqCorrectedAvgLocal = std::abs(quadErr[i]) - std::abs(eqPhase[i]);
            quadErrEqCorrectedAvg+=std::abs(quadErrEqCorrectedAvgLocal);
            if(i>0 && !alternatingSign && ( (quadErrEqCorrectedAvgPrevious>0 && quadErrEqCorrectedAvgLocal<0) || (quadErrEqCorrectedAvgPrevious<0 && quadErrEqCorrectedAvgLocal>0) ) ){
                alternatingSign = true;
            }
            quadErrEqCorrectedAvgPrevious = quadErrEqCorrectedAvgLocal;

            quadErrAvg+=std::abs(quadErr[i]);
        }//loop over subcarriers

        double quadErrSym = 0;
        if(alternatingSign){
            //alternating sign, so we have a phase offset in the 'phaseDiffUnwrapped' (values in quadErr[i]) that must be removed so we can extract the quad error
            //in this case the quad error is the 'quadErrEqCorrectedAvg' itself (no need to extract the offset from 'phaseDiffUnwrapped', already done through 'eqPhase')

            //extract the offset from 'phaseDiffUnwrapped'
            double newPhase = 0;
            for(size_t i=0; i<quadErr.size(); i++){
                newPhase+=std::abs(quadErr[i]);
            }
            newPhase/=quadErr.size();
            // printf("newPhase %f \n", newPhase);

            //removing offset and updating newPhase with average (this approach does not use EQ)
            double tempPhase = 0;
            for(size_t i=0; i<quadErr.size(); i++){
                quadErr[i]-=newPhase;
                // printf("quadErr without offset %f \n", quadErr[i]);
                tempPhase += std::abs(quadErr[i]);
            }
            quadErrSym=tempPhase/quadErr.size();
            // printf("newPhase without offset %f \n", quadErrSym);
        }else{
            //there is no alternating sign in the 'quadErrEqCorrectedAvg' so we can extract the quad error from the average of the quadErr[i]
            quadErrSym = (quadErrAvg/(double)numDetectedSubs);
        }
        newPhaseAvg += quadErrSym; 
        // printf("quadErrSym %f \n", quadErrSym);
    }//loop over symbols

    if(!std::isnan(newPhaseAvg) && lstfCorrectedFreqDomain.size()>0){
        m_quadErrorDeg = newPhaseAvg/lstfCorrectedFreqDomain.size();
    }
    
    // printf("final IQimbalance %f [linear] %f [dB] |-| final QuadError %f [rad] %f [deg] \n", m_magImbalanceLin, 20*log10(m_magImbalanceLin+1e-20), m_quadErrorDeg/M_180_over_PI, m_quadErrorDeg);
}//computeIqImbalanceAndQuadErrorsNEW()

void Dot11Dsp::analyzeSymbols()
{
    TimingProfiler runProfiler("analyzeSymbols"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    std::vector<int> dataSubBins;
    std::vector<int> pilotSubBins;

    m_Params->GetDataFftBins(dataSubBins);
    m_Params->GetPilotFftBins(pilotSubBins);
    // printf("Dot11Dsp::analyzeSymbols() -- dataSubBins.size() %i pilotSubBins.size() %i m_dataSymbolsCorrected.size() %i  \n", (int)dataSubBins.size(), (int)pilotSubBins.size(), (int)m_dataSymbolsCorrected.size());
    double dataEvmSquared = 0;
    double pilotEvmSquared = 0;

    m_dataSymbolsIdeal.resize(m_dataSymbolsCorrected.size());
    m_evmVsSubcarrier.resize(m_dataSymbolsCorrected.size());
    m_evmVsSubcarrierAvg.resize(m_Params->GetFftSize(m_Params->GetDataSymbolStart()));

    m_lockedDecoderToUse = -1;
    double dataEvm;
    double pilotEvm;
    double sumDataEvmSq = 0.0;
    double sumPilotEvmSq = 0.0;
    double phaseCorrectionDeg = 0.0;
    double magCorrection = 1.0;
    double prevPhase = 0.0;
    double eMin=9999.999;
    int decoderToUse = 0;
    const int numSymbols = m_dataSymbolsCorrected.size();
    const double numSymbolsDouble = numSymbols;
    
    m_dataEvmVsSymbol.clear();
    m_dataEvmVsSymbol.resize(numSymbols);

    m_dataSymbolPilotPhase.clear();
    m_dataSymbolPilotPhase.resize(numSymbols);
    
    m_dataSymbolPilotMag.clear();
    m_dataSymbolPilotMag.resize(numSymbols);

    m_modulationTypesVsSymbol.clear();
    m_modulationTypesVsSymbol.resize(numSymbols);

    for(int sym =0; sym<numSymbols; sym++)
    {
        phaseCorrectionDeg = 0.0;
        magCorrection = 1.0;
        prevPhase = 0.0;

        //Pre-rotate based on the previous estimate
        if(sym>0)
        {
            prevPhase =   m_dataSymbolPilotPhase[sym-1];
            m_math->CarrierRotation(m_dataSymbolsCorrected[sym], prevPhase);
        }

        calculateCpe(sym, phaseCorrectionDeg, magCorrection);//calculate pilot, update correction estimate

        //update pilot phase
        if(!std::isnan(phaseCorrectionDeg+prevPhase))
            m_dataSymbolPilotPhase[sym] = phaseCorrectionDeg+prevPhase;
        if(!std::isnan(magCorrection))
            m_dataSymbolPilotMag[sym] = magCorrection;

        if(m_Params->GetAmplitudeTracking())
        {
            for(size_t i = 0; i<m_dataSymbolsCorrected[sym].size(); i++)
                m_dataSymbolsCorrected[sym][i]*=magCorrection;
        }
   
        decoderToUse = 0;
        //Auto detection of constellation
        if(m_Params->GetDataMapping() == MOD_UNKNOWN)
        {
            if(m_lockedDecoderToUse>=0)
            {
                decoderToUse = m_lockedDecoderToUse;
            } else
            {
                eMin=9999.999;
                for(size_t i = 1; i<m_decoders.size(); i++) //skips the first decoder (starts at BPSK)
                {
                    dataEvm =  m_decoders[i]->Decode(m_dataSymbolsCorrected[sym], dataSubBins, m_dataSymbolsIdeal[sym], m_evmVsSubcarrier[sym]) * (sqrt(m_decoders[i]->GetStates()));
                    if(i == 1)
                        eMin = dataEvm;

                    if(dataEvm<=eMin)
                    {
                        eMin = dataEvm;
                        decoderToUse = i;
                    }
                }
            }
        }
        else
        {
            decoderToUse = 1;  
            decoderToUse = m_mappingToDecoderIndexMap[m_Params->GetDataMapping()];
        }
        m_lockedDecoderToUse = decoderToUse;

        m_modulationTypesVsSymbol[sym] = decoderToUse;
        dataEvm = m_decoders[decoderToUse]->Decode (m_dataSymbolsCorrected[sym], dataSubBins, m_dataSymbolsIdeal[sym], m_evmVsSubcarrier[sym]);
        pilotEvm = m_decoders[m_pilotDecoderIndex]->Decode(m_dataSymbolsCorrected[sym], pilotSubBins, m_dataSymbolsIdeal[sym], m_evmVsSubcarrier[sym]);	//Decode pilots..always bpsk
        
        dataEvmSquared = dataEvm*dataEvm;
        pilotEvmSquared = pilotEvm*pilotEvm;

        sumDataEvmSq += dataEvmSquared;
        sumPilotEvmSq += pilotEvmSquared;

        if(!std::isnan(dataEvm))
            m_dataEvmVsSymbol[sym] = dataEvm;
        else
            m_dataEvmVsSymbol[sym] = 999.99;

        for(size_t i = 0; i<m_evmVsSubcarrier[sym].size(); i++)
        {   m_evmVsSubcarrierAvg[i]+=m_evmVsSubcarrier[sym][i];
        }
    }

    if(numSymbols>0){
        sumDataEvmSq/=numSymbols;
        sumPilotEvmSq/=numSymbols;

        if(!std::isnan(sumDataEvmSq))
            m_dataEvm1st = sqrt(sumDataEvmSq);

        if(!std::isnan(sumPilotEvmSq))    
            m_pilotEvm1st = sqrt(sumPilotEvmSq);

        //no need to compute cumulative EVM at analyzeSymbols() -- will compute later at analyzeSymbolsUser()
        // if(!std::isnan(cumulativeEvm) && numDataSubs>0 && numPilotsSubs>0)
        //     m_combinedEvm = std::sqrt(cumulativeEvm / (numSymbols * (numDataSubs+numPilotsSubs)));
    }
    
    if(numSymbolsDouble>0){
        for(size_t i = 0; i<m_evmVsSubcarrierAvg.size(); i++)
        {   m_evmVsSubcarrierAvg[i]/=numSymbolsDouble;
        }
    }
}
void Dot11Dsp::applyPhaseCorrections( std::vector<std::complex<double> > &dataSymbol, double phaseSlope, double phaseOffset)
{
    const int numSubHalf = m_Params->GetHighestSubcarrierIndex();
    const int numsub = numSubHalf+numSubHalf;
    const int fftSize = m_Params->GetFftSize(m_Params->GetDataSymbolStart());
    double locPhaseSlope = phaseSlope;
    //On the Agilent 89600 they appear to use the user settings for building up the reference, rather then doing everything possible to build up a reference
    //Here I am going to allow the timing tracking to be disabled for reference buildup. Additionally the mag tracking is allowed to be disabled in a earlier routine
    //I am going to force a phase tracking though, since this is required for residual frequency error.
    if(!m_Params->GetTimingTracking())
    {
        locPhaseSlope = 0;
    }
    std::vector<double> phaseCorrection;
    phaseCorrection.reserve(numsub+1);
    
    for(int i = 0; i<=numsub; i++)
    {
        phaseCorrection.push_back((-numSubHalf +i) * locPhaseSlope + phaseOffset);
    }
    //pack this into the fft space
    int idx = fftSize-numSubHalf;
    std::vector<double> phaseCorrectionfft(fftSize, 0.0);
    int i = 0;
    for(i = 0; i<numSubHalf; i++)
    {
        phaseCorrectionfft[idx+i] = phaseCorrection[i];
    }
    for(i = 0; i<numSubHalf+1; i++)
    {
        phaseCorrectionfft[i] = phaseCorrection[i+numSubHalf];
    }
    std::complex<double> temp;
    double phaseCorrectionfftCosine = 0;
    double phaseCorrectionfftSine = 0;
    i = 0;
    for(std::vector< std::complex<double> >::iterator it = dataSymbol.begin(); it!=dataSymbol.end(); it++)
    {
        temp = *it;
        phaseCorrectionfftCosine = cos(phaseCorrectionfft[i]);
        phaseCorrectionfftSine = sin(phaseCorrectionfft[i]);
        *it = std::complex<double>(std::real(temp)*phaseCorrectionfftCosine - std::imag(temp)*phaseCorrectionfftSine, std::real(temp)*phaseCorrectionfftSine +std::imag(temp)*phaseCorrectionfftCosine);
        i++;
    }
}

double Dot11Dsp::calculateErrorVectors(std::vector< std::complex<double> > &measured, const std::vector<int> &subcarrierBins, std::vector<std::complex< double> > &ideal,  std::vector<double > &evmSpectrum)
{
    int numsubl = subcarrierBins.size();

    std::complex<double> delta;

    evmSpectrum.resize(measured.size(), 0.0);
    double powerSumMeasure = 0.0;
    double powerSumIdeal = 0.0;

    double powerSumMeasureTemp = 0.0;
    double powerSumIdealTemp = 0.0;

    for(int i = 0; i<numsubl; i++)
    {
        delta = ideal[subcarrierBins[i]] - measured[subcarrierBins[i]];

        powerSumMeasureTemp = std::norm(delta);
        powerSumMeasure += powerSumMeasureTemp;

        powerSumIdealTemp = std::norm(ideal[subcarrierBins[i]]);
        powerSumIdeal += powerSumIdealTemp;
        
        if(powerSumIdealTemp == 0.0)
			evmSpectrum[subcarrierBins[i]] = 0.0;
        else
			evmSpectrum[subcarrierBins[i]] = 100*sqrt( powerSumMeasureTemp / powerSumIdealTemp );
    }

    double evm_rms_squared = powerSumMeasure/powerSumIdeal;
    double evm_mod = sqrt(evm_rms_squared) * 100.0;

    return(evm_mod);
}

void Dot11Dsp::isolateSignalFields()
{
    TimingProfiler runProfiler("isolateSignalFields"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    std::vector<size_t> signalSymbolIndices = m_Params->GetSignalFieldSymbolIndices();

    m_signalSymbolsCorrected.resize(signalSymbolIndices.size());
    m_signalSymbolsRaw.resize(signalSymbolIndices.size());
    m_signalSymbolsIdeal.resize(m_signalSymbolsRaw.size());

    for(size_t signum = 0; signum<signalSymbolIndices.size(); signum++)
    {
        int dataStart = m_Params->GetSymbolStartIndex(signalSymbolIndices[signum]);
        size_t fftSize = m_Params->GetFftSize(signalSymbolIndices[signum]);

        std::vector< std::complex<double> > mfd;
        std::vector< std::complex<double> > mfc(fftSize);
        std::vector< std::complex<double> > msrSlice(fftSize);

        if(static_cast<size_t>(dataStart + fftSize)>=m_timeDomain.size())
        {
            fprintf(stderr, "Dot11Dsp::isolateSignalFields()->Error, was going to walk off the end of the time domain array. Jumping out\n");
            break;
        }

        for(size_t i = dataStart, j = 0; j<fftSize; j++, i++)
        {
            msrSlice[j] = m_timeDomainCorrected[i];
        }
        m_Fft->ScaledFft(msrSlice, mfd);

        for(size_t i = 0; i<fftSize; i++)
        {
            mfc[i]=mfd[i]*m_hf[i];
        }

        m_signalSymbolsCorrected[signum] = mfc;
        m_signalSymbolsRaw[signum] = mfd;

        // printf("sliced SIG SYM %i mfc.size() %i mfd.size() %i m_signalSymbolsRaw.size() %i m_signalSymbolsIdeal.size() %i \n", (int)signalSymbolIndices[signum], (int)mfc.size(), (int)mfd.size(), (int)m_signalSymbolsRaw.size(), (int)m_signalSymbolsIdeal.size() );
        std::vector<int> dataSubBins;
        std::vector<int> pilotSubBins;
        m_Params->GetDataFftBins(dataSubBins);
        m_Params->GetPilotFftBins(pilotSubBins);
        // QBPSKDecoder decoder;
        // DOT11_FIELD_TYPE type = m_Params->GetFieldType(signalSymbolIndices[signum]);
        // double scale =1.0;
        // double evm = decoder.Decode(mfc, dataSubBins,m_signalSymbolsIdeal[signum], evmspectrum, scale);
        // double pilotEvm =decoder.Decode(mfc, pilotSubBins, m_signalSymbolsIdeal[signum], evmspectrum, scale);	//Decode pilots..always bpsk..but can use the qbsk
    }

}
void Dot11Dsp::PackFftBlock(std::vector< std::complex<double> > &inputFdomain, std::vector< std::complex<double> > &outputFdomain)
{
    int inputSize = inputFdomain.size();
    int outputSize = outputFdomain.size();

    int inputSizeHalf = inputSize/2;
    int outputSizeHalf = outputSize/2;

    const std::complex<double> tempCplxZero(0.0, 0.0);

    int inIndex = 0;
    int outIndex = 0;

    if(inputSize == outputSize)
    {
        outputFdomain = inputFdomain;
        return;
    }

    for(int i = 0; i<outputSize; i++)
        outputFdomain[i] = tempCplxZero;

    for(int i = 0; i<outputSizeHalf+1; i++) //// OPTIMIZE this for loop (split into two loops)
    {
        if(i<inputSizeHalf+1)
            outputFdomain[i] = inputFdomain[i];
        else
            outputFdomain[i] = tempCplxZero;
    }
    for(int i = 0; i<outputSizeHalf; i++) //// OPTIMIZE this for loop (split into two loops)
    {
        inIndex = inputSize-outputSizeHalf+i;
        outIndex = outputSize-outputSizeHalf+i;
        if(inIndex<inputSize  && inIndex>inputSizeHalf )
            outputFdomain[outIndex] = inputFdomain[inIndex];
        else
            outputFdomain[outIndex] = tempCplxZero;
    }
}

void Dot11Dsp::buildIdealBaseband(double sampleRate, std::string filepath, Dot11Settings *settings)
{
    TimingProfiler runProfiler("buildIdealBaseband"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    Dot11Params *demodParams = Dot11Params::GetParams(settings);
    
    if(demodParams == NULL)
    {
        printf("ERRROR DemodParams is null!!!!\n");
        return;
    }

    demodParams->SetSampleRate(sampleRate);
    demodParams->SetSymbolTimeOffsetPercent(m_Params->GetSymbolTimeOffsetPercent());
    demodParams->SetPhaseTracking(m_Params->GetPhaseTracking());
    demodParams->SetTimingTracking(m_Params->GetTimingTracking());
    demodParams->SetAmplitudeTracking(m_Params->GetAmplitudeTracking());
    demodParams->SetPulseSearch(m_Params->GetPulseSearch());
    demodParams->SetDataMapping(m_Params->GetDataMapping());
    demodParams->SetDataEqualizer(m_Params->GetDataEqualizer());

    size_t dataStartSymbol = m_Params->GetDataSymbolStart();
    size_t numDataSymbols = m_dataSymbolsIdeal.size();
    size_t numTotalSymbols = dataStartSymbol + numDataSymbols;

    //BB Size at new rate
    size_t basebandSize = demodParams->GetNumSamplesPerSymbol()*numTotalSymbols;

    std::vector< std::complex<double> >baseband(basebandSize);

    //{LSTF, LLTF, LSIG,HTSIG, HTSTF, HTGFSTF, HTLTF, VHTSIGA, VHTSTF, VHTLTF, VHTSIGB, DOT11DATA};
    //Insert the training fields
    DOT11_FIELD_TYPE previousFieldType = DOT11DATA;
    for(size_t i = 0; i<dataStartSymbol; i++)
    {
        DOT11_FIELD_TYPE fieldType = demodParams->GetFieldType(i);
        if(fieldType == LSTF)
        {
            if(previousFieldType == fieldType)	//8us block
            {
                std::vector< std::complex<double> > cpxtime;
                demodParams->GetLegacyStf(cpxtime);

                std::vector< std::complex<double> > dualblock(cpxtime.size()*2);

                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }

                double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(LSTF));

                size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol() - demodParams->GetNumSamplesPerSymbol();  //because it is a dual block we back off one symbol

                //prepend cp
                for(size_t x = sampleIndex, w=dualblock.size()-demodParams->GetNumCpSamples()*2; w<dualblock.size(); w++, x++)
                    baseband[x]=dualblock[w]*scale;

                //insert data
                for(size_t x = sampleIndex+demodParams->GetNumCpSamples()*2, w=0; w<dualblock.size(); w++, x++)
                    baseband[x] = dualblock[w]*scale;
            }
        }

        if(fieldType == LLTF)
        {
            std::vector< std::complex<double> > cpxtime;
            demodParams->GetLegacyLongTrainingSequence(cpxtime);
            std::vector< std::complex<double> > dualblock(cpxtime.size());
                        
            if(previousFieldType == fieldType)
            {
                //cyclic delay by cp len
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[(z+demodParams->GetNumCpSamples())%cpxtime.size()];
                }
            } else
            {
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }
            }

            double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(LLTF));

            size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol() - demodParams->GetNumSamplesPerSymbol();  //because it is a dual block we back off one symbol
            sampleIndex = i*demodParams->GetNumSamplesPerSymbol();
            //prepend cp
            for(size_t x = sampleIndex, w=dualblock.size()-demodParams->GetNumCpSamples()*2; w<dualblock.size(); w++, x++)
                baseband[x]=dualblock[w]*scale;

            //insert data
            for(size_t x = sampleIndex+demodParams->GetNumCpSamples()*2, w=0; w<dualblock.size(); w++, x++)
                baseband[x] = dualblock[w]*scale;
        }

        if(fieldType == HTSTF)
        {
            std::vector< std::complex<double> > cpxtime;
            demodParams->GetLegacyStf(cpxtime);

            size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(HTSTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-demodParams->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=cpxtime[w]*scale;

            //insert data
            for(size_t x = sampleIndex+demodParams->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = cpxtime[w]*scale;
        }
        if(fieldType == HTLTF1)	//for greenfield
        {
            std::vector< std::complex<double> > cpxtime;
            demodParams->GetEqualizerSequence(cpxtime);

            std::vector< std::complex<double> > dualblock(cpxtime.size());
            if(previousFieldType != fieldType)
            {
                //cyclic delay by cp len
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[(dualblock.size()-demodParams->GetNumCpSamples()+z)%cpxtime.size()];
                }
            } else
            {
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }
            }

            size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(HTLTF1));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-demodParams->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=dualblock[w]*scale;

            //insert data
            for(size_t x = sampleIndex+demodParams->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = dualblock[w]*scale;
        }
        if(fieldType == HTLTF)
        {
            std::vector< std::complex<double> > cpxtime;
            demodParams->GetEqualizerSequence(cpxtime);

            std::vector< std::complex<double> > dualblock(cpxtime.size());

            for(size_t z=0; z<dualblock.size(); z++)
            {
                dualblock[z] = cpxtime[z%cpxtime.size()];
            }

            size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(HTLTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-demodParams->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=dualblock[w]*scale;

            //insert data
            for(size_t x = sampleIndex+demodParams->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = dualblock[w]*scale;
        }

        if(fieldType == HTGFSTF)
        {
            if(previousFieldType == fieldType)	//8us block
            {
                std::vector< std::complex<double> > cpxtime;
                demodParams->GetLegacyStf(cpxtime);

                std::vector< std::complex<double> > dualblock(cpxtime.size()*2);

                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }

                double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(LSTF));

                size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol() - demodParams->GetNumSamplesPerSymbol();  //because it is a dual block we back off one symbol

                //prepend cp
                for(size_t x = sampleIndex, w=dualblock.size()-demodParams->GetNumCpSamples()*2; w<dualblock.size(); w++, x++)
                    baseband[x]=dualblock[w]*scale;

                //insert data
                for(size_t x = sampleIndex+demodParams->GetNumCpSamples()*2, w=0; w<dualblock.size(); w++, x++)
                    baseband[x] = dualblock[w]*scale;
            }
        }

        if(fieldType == VHTSTF)
        {
            std::vector< std::complex<double> > cpxtime;
            demodParams->GetVhtStf(cpxtime);

            size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(VHTSTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-demodParams->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=cpxtime[w]*scale;

            //insert data
            for(size_t x = sampleIndex+demodParams->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = cpxtime[w]*scale;
        }

        if(fieldType == VHTLTF)
        {
            std::vector< std::complex<double> > cpxtime;
            demodParams->GetEqualizerSequence(cpxtime);
            size_t sampleIndex = i*demodParams->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)demodParams->GetNumTonesField(VHTLTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-demodParams->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=cpxtime[w]*scale;

            //insert data
            for(size_t x = sampleIndex+demodParams->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = cpxtime[w]*scale;
        }
        previousFieldType = fieldType;
    }

    //insert all of the signal fields
    std::vector<size_t> sigFieldIdx = demodParams->GetSignalFieldSymbolIndices();
    // printf("Starting to insert ideal SIG SYMs sigFieldIdx.size() %i \n", (int)sigFieldIdx.size());
    for(size_t i = 0; i<sigFieldIdx.size(); i++)
    {
        if(m_signalSymbolsIdeal.size()<=i)
            break;
        size_t sampleIndex = sigFieldIdx[i]*demodParams->GetNumSamplesPerSymbol();
        std::vector< std::complex<double> > cpxtime;

        std::vector< std::complex<double> > newRateFft;
        newRateFft.resize(demodParams->GetFftSize());
        // printf(" ideal SIG SYM %i GetNumSamplesPerSymbol() %i GetFftSize() %i m_signalSymbolsIdeal[i].size() %i \n", sigFieldIdx[i], demodParams->GetNumSamplesPerSymbol(), (int)demodParams->GetFftSize(), (int)m_signalSymbolsIdeal[i].size());
        PackFftBlock(m_signalSymbolsIdeal[i], newRateFft);
        m_Fft->InverseFft(newRateFft, cpxtime);

        double scale = 1.0/sqrt( (double) demodParams->GetNumTonesField(demodParams->GetFieldType(sigFieldIdx[i])));
        //prepend cp
        for(size_t x = sampleIndex, w=cpxtime.size()-demodParams->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
            baseband[x]=cpxtime[w]*scale;

        //insert data
        for(size_t x = sampleIndex+demodParams->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
            baseband[x] = cpxtime[w]*scale;
        // printf("inserted ideal SIG SYM %i \n", sigFieldIdx[i]);
    }

    //now do the data
    for(size_t i = 0; i<numDataSymbols; i++)
    {
        if(m_dataSymbolsIdeal.size()<=static_cast<size_t>(i))
            break;
        size_t sampleIndex =(dataStartSymbol+i)*demodParams->GetNumSamplesPerSymbol();
        std::vector< std::complex<double> > cpxtime;

        std::vector< std::complex<double> > newRateFft;
        newRateFft.resize(demodParams->GetFftSize());

        PackFftBlock(m_dataSymbolsIdeal[i], newRateFft);

        m_Fft->InverseFft(newRateFft, cpxtime);

        double scale = 1.0/sqrt( (double) demodParams->GetNumTonesField(DOT11DATA));
        //prepend cp
        for(size_t x = sampleIndex, w=cpxtime.size()-demodParams->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
            baseband[x]=cpxtime[w]*scale;

        //insert data
        for(size_t x = sampleIndex+demodParams->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
            baseband[x] = cpxtime[w]*scale;
    }

    double maxpow = 0.0;
    double avgpow = 0.0;

    for(size_t j = 0; j<baseband.size(); j++)
    {
        if(std::norm(baseband[j]) > maxpow)
            maxpow = std::norm(baseband[j]);

        avgpow +=std::norm(baseband[j]);
    }

    avgpow/= (double)baseband.size();
    // printf("****************PAR = %f\n", 10.0*log10(maxpow/avgpow));

    m_idealBaseband = baseband;

    // ///////////////////////////////
    //dump it out
    if(m_Params->GetDebugLevel() == DUMP_FILES)
    {
        std::string filename = "/tmp/basebandcp_" + m_math->DoubleToString(sampleRate)+m_Params->GetUniqueCalcId()+".txt";
        FILE *thefile         = fopen (filename.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File \n");
            return;
        }
        if(m_FileDump){
            for(size_t j = 0; j<baseband.size(); j++)
            {
                fprintf(thefile, "	%f	%f\n", std::real(baseband[j]), std::imag(baseband[j]));
            }
        }
        fclose(thefile);
        //write the interleaved version
        filename = "/tmp/basebandcpInterleaved_" + m_math->DoubleToString(sampleRate)+m_Params->GetUniqueCalcId()+".txt";
        if(filepath.size())filename=filepath;
        thefile         = fopen (filename.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File \n");
            return;
        }
        if(m_FileDump){
            for(size_t j = 0; j<baseband.size(); j++)
            {
                fprintf(thefile, "%f\n", std::real(baseband[j]));
                fprintf(thefile, "%f\n", std::imag(baseband[j]));
            }
        }
        fclose(thefile);
    }


    delete demodParams;
}

void Dot11Dsp::buildIdealBaseband()
{
    size_t dataStartSymbol = m_Params->GetDataSymbolStart();
    size_t numDataSymbols = m_dataSymbolsIdeal.size();
    size_t numTotalSymbols = dataStartSymbol + numDataSymbols;
    size_t basebandSize = m_Params->GetNumSamplesPerSymbol()*numTotalSymbols;

    std::vector< std::complex<double> >baseband(basebandSize);

    //{LSTF, LLTF, LSIG,HTSIG, HTSTF, HTGFSTF, HTLTF, VHTSIGA, VHTSTF, VHTLTF, VHTSIGB, DOT11DATA};
    //Insert the training fields
    DOT11_FIELD_TYPE previousFieldType = DOT11DATA;
    for(size_t i = 0; i<dataStartSymbol; i++)
    {
        DOT11_FIELD_TYPE fieldType = m_Params->GetFieldType(i);
        if(fieldType == LSTF)
        {
            if(previousFieldType == fieldType)	//8us block
            {
                std::vector< std::complex<double> > cpxtime;
                m_Params->GetLegacyStf(cpxtime);

                std::vector< std::complex<double> > dualblock(cpxtime.size()*2);

                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }

                double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(LSTF));

                int sampleIndex = i*m_Params->GetNumSamplesPerSymbol() - m_Params->GetNumSamplesPerSymbol();  //because it is a dual block we back off one symbol

                //prepend cp
                for(size_t x = sampleIndex, w=dualblock.size()-m_Params->GetNumCpSamples()*2; w<dualblock.size(); w++, x++)
                    baseband[x]=dualblock[w]*scale;

                //insert data
                for(size_t x = sampleIndex+m_Params->GetNumCpSamples()*2, w=0; w<dualblock.size(); w++, x++)
                    baseband[x] = dualblock[w]*scale;
            }
        }

        if(fieldType == LLTF)
        {
            std::vector< std::complex<double> > cpxtime;
            m_Params->GetLegacyLongTrainingSequence(cpxtime);
            std::vector< std::complex<double> > dualblock(cpxtime.size());
            if(previousFieldType == fieldType)
            {
                //cyclic delay by cp len
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[(z+m_Params->GetNumCpSamples())%cpxtime.size()];
                }
            } else
            {
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }
            }

            double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(LLTF));

            int sampleIndex = i*m_Params->GetNumSamplesPerSymbol() - m_Params->GetNumSamplesPerSymbol();  //because it is a dual block we back off one symbol
            sampleIndex = i*m_Params->GetNumSamplesPerSymbol();
            //prepend cp
            for(size_t x = sampleIndex, w=dualblock.size()-m_Params->GetNumCpSamples()*2; w<dualblock.size(); w++, x++)
                baseband[x]=dualblock[w]*scale;

            //insert data
            for(size_t x = sampleIndex+m_Params->GetNumCpSamples()*2, w=0; w<dualblock.size(); w++, x++)
                baseband[x] = dualblock[w]*scale;
        }

        if(fieldType == HTSTF)
        {
            std::vector< std::complex<double> > cpxtime;
            m_Params->GetLegacyStf(cpxtime);

            int sampleIndex = i*m_Params->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(HTSTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-m_Params->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=cpxtime[w]*scale;

            //insert data
            for(size_t x = sampleIndex+m_Params->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = cpxtime[w]*scale;
        }
        if(fieldType == HTLTF1)	//for greenfield
        {
            std::vector< std::complex<double> > cpxtime;
            m_Params->GetEqualizerSequence(cpxtime);

            std::vector< std::complex<double> > dualblock(cpxtime.size());
            if(previousFieldType != fieldType)
            {
                //cyclic delay by cp len
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[(dualblock.size()-m_Params->GetNumCpSamples()+z)%cpxtime.size()];
                }
            } else
            {
                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }
            }

            int sampleIndex = i*m_Params->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(HTLTF1));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-m_Params->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=dualblock[w]*scale;

            //insert data
            for(size_t x = sampleIndex+m_Params->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = dualblock[w]*scale;
        }
        if(fieldType == HTLTF)
        {
            std::vector< std::complex<double> > cpxtime;
            m_Params->GetEqualizerSequence(cpxtime);

            std::vector< std::complex<double> > dualblock(cpxtime.size());

            for(size_t z=0; z<dualblock.size(); z++)
            {
                dualblock[z] = cpxtime[z%cpxtime.size()];
            }

            int sampleIndex = i*m_Params->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(HTLTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-m_Params->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=dualblock[w]*scale;

            //insert data
            for(size_t x = sampleIndex+m_Params->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = dualblock[w]*scale;
        }

        if(fieldType == HTGFSTF)
        {
            if(previousFieldType == fieldType)	//8us block
            {
                std::vector< std::complex<double> > cpxtime;
                m_Params->GetLegacyStf(cpxtime);

                std::vector< std::complex<double> > dualblock(cpxtime.size()*2);

                for(size_t z=0; z<dualblock.size(); z++)
                {
                    dualblock[z] = cpxtime[z%cpxtime.size()];
                }

                double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(LSTF));

                int sampleIndex = i*m_Params->GetNumSamplesPerSymbol() - m_Params->GetNumSamplesPerSymbol();  //because it is a dual block we back off one symbol

                //prepend cp
                for(size_t x = sampleIndex, w=dualblock.size()-m_Params->GetNumCpSamples()*2; w<dualblock.size(); w++, x++)
                    baseband[x]=dualblock[w]*scale;

                //insert data
                for(size_t x = sampleIndex+m_Params->GetNumCpSamples()*2, w=0; w<dualblock.size(); w++, x++)
                    baseband[x] = dualblock[w]*scale;
            }
        }

        if(fieldType == VHTSTF)
        {
            std::vector< std::complex<double> > cpxtime;
            m_Params->GetVhtStf(cpxtime);

            int sampleIndex = i*m_Params->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(VHTSTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-m_Params->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=cpxtime[w]*scale;

            //insert data
            for(size_t x = sampleIndex+m_Params->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = cpxtime[w]*scale;
        }

        if(fieldType == VHTLTF)
        {
            std::vector< std::complex<double> > cpxtime;
            m_Params->GetEqualizerSequence(cpxtime);
            size_t sampleIndex = i*m_Params->GetNumSamplesPerSymbol();
            double scale =1.0/ sqrt((double)m_Params->GetNumTonesField(VHTLTF));
            //prepend cp
            for(size_t x = sampleIndex, w=cpxtime.size()-m_Params->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
                baseband[x]=cpxtime[w]*scale;

            //insert data
            for(size_t x = sampleIndex+m_Params->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
                baseband[x] = cpxtime[w]*scale;
        }

        previousFieldType = fieldType;
    }

    //insert all of the signal fields
    std::vector<size_t> sigFieldIdx = m_Params->GetSignalFieldSymbolIndices();
    for(size_t i = 0; i<sigFieldIdx.size(); i++)
    {
        if(m_signalSymbolsIdeal.size()<=i)
            break;
        size_t sampleIndex = sigFieldIdx[i]*m_Params->GetNumSamplesPerSymbol();
        std::vector< std::complex<double> > cpxtime;
        m_Fft->InverseFft(m_signalSymbolsIdeal[i], cpxtime);

        double scale = 1.0/sqrt( (double) m_Params->GetNumTonesField(m_Params->GetFieldType(sigFieldIdx[i])));
        //prepend cp
        for(size_t x = sampleIndex, w=cpxtime.size()-m_Params->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
            baseband[x]=cpxtime[w]*scale;

        //insert data
        for(size_t x = sampleIndex+m_Params->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
            baseband[x] = cpxtime[w]*scale;
    }

    //now do the data
    for(size_t i = 0; i<numDataSymbols; i++)
    {
        if(m_dataSymbolsIdeal.size()<=static_cast<size_t>(i))
            break;
        size_t sampleIndex =(dataStartSymbol+i)*m_Params->GetNumSamplesPerSymbol();

        std::vector< std::complex<double> > cpxtime;
        m_Fft->InverseFft(m_dataSymbolsIdeal[i], cpxtime);

        double scale = 1.0/sqrt( (double) m_Params->GetNumTonesField(DOT11DATA));
        //prepend cp
        for(size_t x = sampleIndex, w=cpxtime.size()-m_Params->GetNumCpSamples(); w<cpxtime.size(); w++, x++)
            baseband[x]=cpxtime[w]*scale;

        //insert data
        for(size_t x = sampleIndex+m_Params->GetNumCpSamples(), w=0; w<cpxtime.size(); w++, x++)
            baseband[x] = cpxtime[w]*scale;
    }

    // //dump it out
    // std::string filename = "/tmp/basebandcp_" + m_math->DoubleToString(m_Params->GetSampleRate())+m_Params->GetUniqueCalcId()+".txt";
    // FILE *thefile         = fopen (filename.c_str(), "w");
    // if(!thefile) {
    //     fprintf ( stderr, "ERROR! Unable To Open File \n");
    //     return;
    // }
    // if(m_FileDump){
    //     for(size_t j = 0; j<baseband.size(); j++)
    //     {
    //         fprintf(thefile, "	%f	%f\n", std::real(baseband[j]), std::imag(baseband[j]));
    //     }
    // }
    // fclose(thefile);
    // //write the interleaved version
    // filename = "/tmp/basebandcpInterleaved_" + m_math->DoubleToString(m_Params->GetSampleRate())+m_Params->GetUniqueCalcId()+".txt";
    // thefile         = fopen (filename.c_str(), "w");
    // if(!thefile) {
    //     fprintf ( stderr, "ERROR! Unable To Open File \n");
    //     return;
    // }
    // if(m_FileDump){
    //     for(size_t j = 0; j<baseband.size(); j++)
    //     {
    //         fprintf(thefile, "%f\n", std::real(baseband[j]));
    //         fprintf(thefile, "%f\n", std::imag(baseband[j]));
    //     }
    // }
    // fclose(thefile);
}


int Dot11Dsp::SaveIdealReference(double sampleRate, std::string &filepath, Dot11Settings *settings)
{
    buildIdealBaseband(sampleRate, filepath, settings);
    return(0);
}

void Dot11Dsp::analyzeSymbolsUser()
{
    TimingProfiler runProfiler("analyzeSymbolsUser"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    std::vector<int> dataSubBins;
    std::vector<int> pilotSubBins;
    std::complex<double> hfValue;

    m_Params->GetDataFftBins(dataSubBins);
    m_Params->GetPilotFftBins(pilotSubBins);

    size_t numDataSubs = dataSubBins.size();
    size_t numPilotsSubs = pilotSubBins.size();
    double cumulativeEvm = 0;
    double dataEvmSquared = 0;
    double pilotEvmSquared = 0;

    const int fftSize = m_Params->GetFftSize(m_Params->GetDataSymbolStart());
    const int numSymbols = m_dataSymbolsCorrected.size();
    const double evmAvgSize = numSymbols;
    
    double dataEvm;
    double pilotEvm;
    double sumDataEvmSq = 0.0;
    double sumPilotEvmSq = 0.0;
    double magCorr = 1.0;
    
    m_dataEvmVsSymbol.clear();
    m_dataEvmVsSymbol.resize(numSymbols);
    m_dataSymbolsUserCorrected.resize(numSymbols);

    if(numSymbols < 1)
        return;    
 
    for(int sym =0; sym<numSymbols; sym++)
    {
        magCorr = 1.0;
        if(m_Params->GetAmplitudeTracking()) magCorr = m_dataSymbolPilotMag[sym];
        m_dataSymbolsUserCorrected[sym].resize(fftSize);

        for(int i = 0; i<fftSize; i++){
            hfValue = m_hf[i];
            m_dataSymbolsUserCorrected[sym][i]=(m_dataSymbolsRaw[sym][i]*hfValue)*magCorr;
        }

        if(m_Params->GetPhaseTracking() || m_Params->GetTimingTracking()) 
        {
            double slope = 0;
            double offset = 0;

            if(m_Params->GetTimingTracking())
                slope = m_dataSymbolPilotPhaseSlope[sym] * M_PI_over_180;
            if(m_Params->GetPhaseTracking())
                offset = m_dataSymbolPilotPhase[sym] * M_PI_over_180;

            applyPhaseCorrections( m_dataSymbolsUserCorrected[sym],slope, offset);
        }

        dataEvm = calculateErrorVectors(m_dataSymbolsUserCorrected[sym], dataSubBins, m_dataSymbolsIdeal[sym],  m_evmVsSubcarrier[sym]);
        pilotEvm = calculateErrorVectors(m_dataSymbolsUserCorrected[sym], pilotSubBins, m_dataSymbolsIdeal[sym],  m_evmVsSubcarrier[sym]);

        dataEvmSquared = dataEvm*dataEvm;
        pilotEvmSquared = pilotEvm*pilotEvm;

        sumDataEvmSq += dataEvmSquared;
        sumPilotEvmSq += pilotEvmSquared;

        if(!std::isnan(dataEvm))
            m_dataEvmVsSymbol[sym] = dataEvm;
        else
            m_dataEvmVsSymbol[sym] = 999.99;

        for(size_t i = 0; i<m_evmVsSubcarrier[sym].size(); i++)
        {   m_evmVsSubcarrierAvg[i]+=m_evmVsSubcarrier[sym][i];
        }

        cumulativeEvm += ((dataEvmSquared*numDataSubs) + (pilotEvmSquared*numPilotsSubs));
    }

    if(numSymbols>0){
        sumDataEvmSq/=numSymbols;
        sumPilotEvmSq/=numSymbols;

        if(!std::isnan(sumDataEvmSq))
            m_dataEvm1st = sqrt(sumDataEvmSq);

        if(!std::isnan(sumPilotEvmSq))
            m_pilotEvm1st = sqrt(sumPilotEvmSq);

        if(!std::isnan(cumulativeEvm) && numDataSubs>0 && numPilotsSubs>0)
            m_combinedEvm = std::sqrt(cumulativeEvm / (numSymbols * (numDataSubs+numPilotsSubs)));
    }

    if(evmAvgSize>0){
        for(size_t i = 0; i<m_evmVsSubcarrierAvg.size(); i++){   
            m_evmVsSubcarrierAvg[i]/=evmAvgSize;
        }
    }

    m_maxDataSymEvm = m_dataEvmVsSymbol[0];
    m_maxDataSymEvmLoc = 0;
    for(int i=1; i<numSymbols; i++){
        if(m_dataEvmVsSymbol[i] > m_maxDataSymEvm){
            m_maxDataSymEvm = m_dataEvmVsSymbol[i];
            m_maxDataSymEvmLoc = i;
        }
    }
}// analyzeSymbolsUser()
void Dot11Dsp::dumpCorrectedSymbols()
{
    for(size_t dataSymbolNum =0; dataSymbolNum<m_dataSymbolsCorrected.size(); dataSymbolNum++){
        std::stringstream thestr(std::stringstream::in | std::stringstream::out);
        thestr << dataSymbolNum;

        std::string filename = "sym"+thestr.str()+"_corr";
        FILE *thefile         = fopen (filename.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File \n");
            return;
        }
        for(size_t i = 0; i<m_dataSymbolsCorrected[dataSymbolNum].size(); i++)
        {
            fprintf(thefile, "%f	%f\n", std::real(m_dataSymbolsCorrected[dataSymbolNum][i]), std::imag(m_dataSymbolsCorrected[dataSymbolNum][i]));
        }
        fclose(thefile);
    }
}
void Dot11Dsp::dumpIdealSignalSymbols()
{
    for(size_t dataSymbolNum =0; dataSymbolNum<m_signalSymbolsIdeal.size(); dataSymbolNum++){
        std::stringstream thestr(std::stringstream::in | std::stringstream::out);
        thestr << dataSymbolNum;

        std::string filename = "signal"+thestr.str()+"_ideal";
        FILE *thefile         = fopen (filename.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File \n");
            return;
        }
        for(size_t i = 0; i<m_signalSymbolsIdeal[dataSymbolNum].size(); i++)
        {
            fprintf(thefile, "%f	%f\n", std::real(m_signalSymbolsIdeal[dataSymbolNum][i]), std::imag(m_signalSymbolsIdeal[dataSymbolNum][i]));
        }
        fclose(thefile);
    }
}
void Dot11Dsp::dumpIdealSymbols()
{
    for(size_t dataSymbolNum =0; dataSymbolNum<m_dataSymbolsCorrected.size(); dataSymbolNum++){
        std::stringstream thestr(std::stringstream::in | std::stringstream::out);
        thestr << dataSymbolNum;

        std::string filename = "sym"+thestr.str()+"_ideal";
        FILE *thefile         = fopen (filename.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File \n");
            return;
        }
        for(size_t i = 0; i<m_dataSymbolsIdeal[dataSymbolNum].size(); i++)
        {
            fprintf(thefile, "%f	%f\n", std::real(m_dataSymbolsIdeal[dataSymbolNum][i]), std::imag(m_dataSymbolsIdeal[dataSymbolNum][i]));
        }
        fclose(thefile);
    }
}
void Dot11Dsp::dumpCorrectedSignalSymbols(){
    std::vector<size_t> sigFieldIndices = m_Params->GetSignalFieldSymbolIndices();
    if(sigFieldIndices.size()!=m_signalSymbolsCorrected.size()){
        fprintf(stderr, "Dot11Dsp::dumpCorrectedSignalSymbols()->Error->sigFieldIndices size does not match signamSymbolsCorrected size\n");
        return;
    }

    for(size_t dataSymbolNum =0; dataSymbolNum<m_signalSymbolsCorrected.size(); dataSymbolNum++){
        std::stringstream thestr(std::stringstream::in | std::stringstream::out);
        thestr << sigFieldIndices[dataSymbolNum];

        std::string filename = "signal"+thestr.str()+"_corr";
        FILE *thefile         = fopen (filename.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File \n");
            return;
        }
        for(size_t i = 0; i<m_signalSymbolsCorrected[dataSymbolNum].size(); i++)
        {
            fprintf(thefile, "%f	%f\n", std::real(m_signalSymbolsCorrected[dataSymbolNum][i]), std::imag(m_signalSymbolsCorrected[dataSymbolNum][i]));
        }
        fclose(thefile);
    }
}
double Dot11Dsp::calculateSymbolPower(const std::vector<std::complex<double> > &dataSymbol)
{
    const int numsublHalf = m_Params->GetNumSubcarriersTotal()/2;
    const int tempIndex = dataSymbol.size()-numsublHalf;
    double powah = 0;
    double tempPwr = 0;
    for(int i = 0; i<numsublHalf; i++)
    {
        tempPwr = std::abs((dataSymbol[tempIndex +i]));
        powah+=(tempPwr*tempPwr);
    }
    for(int i = 1; i<numsublHalf+1; i++)
    {
        tempPwr = std::abs(dataSymbol[i]); 
        powah+=(tempPwr*tempPwr);
    }
    return(powah);
}

void Dot11Dsp::isolateDataSymbols(){
    TimingProfiler runProfiler("isolateDataSymbols"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    const size_t dataSymbolStart = m_Params->GetDataSymbolStart();
    const int numSamplesPerSymbol = m_Params->GetSymbolSize(dataSymbolStart);
    const int cpBackoffSamples = m_Params->GetSymbolTimeOffsetSamples(dataSymbolStart);
    const size_t fftSize = m_Params->GetFftSize(dataSymbolStart);
    size_t x = 0;
    int chanPowerCount = 0;
    int chanPowerSymbolCount = 0;
    double powerValue = 0;
    double chanPowerSymbol = 0;
    double sumpow = 0.0;
    double mdfAbs = 0.0;
    double vrms = 0.0;
    double tempAbs = 0.0;
    double tempAbsTimesTwo = 0.0;

    std::vector< std::complex<double> > mfc(fftSize);
    std::vector< std::complex<double> > msrSlice(fftSize);
    std::vector< std::complex<double> > mfd(fftSize);
    
    bool dataValid = false;
    size_t symbolStartIndex = m_Params->GetSymbolStartIndex(dataSymbolStart) ;
    if(symbolStartIndex + fftSize < m_timeDomain.size()){
        dataValid = true;
    }
    
    m_dcRatio = 0.0;
    m_chanPower = 0.0;
    while(dataValid){
        if(symbolStartIndex + fftSize>=m_timeDomain.size() || (x > m_timeDomain.size()) ){
            dataValid = false;
            break;
        }
        if(m_Params->GetNumMeasureSymbols()>0 && x > m_Params->GetNumMeasureSymbols()){
            break;
        }

        powerValue = 0;
        chanPowerSymbol = 0;
        chanPowerSymbolCount = 0;
        
        //Applying CP Backoff
        for(size_t i = symbolStartIndex, j = 0; j<fftSize-cpBackoffSamples; j++, i++){
            msrSlice[j] = m_timeDomainCorrected[i];

            chanPowerSymbol+=std::norm(m_timeDomain[i]);	
			chanPowerSymbolCount++;
        }
        for(size_t i = symbolStartIndex-cpBackoffSamples, j = fftSize-cpBackoffSamples; j<fftSize; j++, i++){
            msrSlice[j] = m_timeDomainCorrected[i];

            chanPowerSymbol+=std::norm(m_timeDomain[i]);	
			chanPowerSymbolCount++;
        }
        
        m_Fft->ScaledFft(msrSlice, mfd);

        sumpow = 0.0;
        mdfAbs = 0.0;
        for(size_t i = 0; i<fftSize; i++){
            mdfAbs = std::abs(mfd[i]);
            sumpow+=(mdfAbs*mdfAbs);
            mfc[i]=mfd[i]*m_hf[i];
        }

        powerValue = calculateSymbolPower(mfc);

        if(std::isnan(powerValue) || (m_dataSymbolPower.size() && (powerValue<m_dataSymbolPower[m_dataSymbolPower.size()-1]/2))){
            dataValid = false;
            break;
        }
        
        tempAbs = std::abs(mfd[0]);
        tempAbsTimesTwo = tempAbs*tempAbs;
        m_dcRatio+=(tempAbsTimesTwo/(sumpow-tempAbsTimesTwo));

        m_chanPower+=chanPowerSymbol;
        chanPowerCount +=chanPowerSymbolCount;

        m_frameStopIdx=symbolStartIndex+fftSize;
        m_dataSymbolPower.push_back(powerValue);
        m_dataSymbolsCorrected.push_back(mfc);
        m_dataSymbolsRaw.push_back(mfd);
        symbolStartIndex += numSamplesPerSymbol;
        x++;
    }
    if(chanPowerCount>0){
        m_chanPower/=chanPowerCount;
        vrms = sqrt(m_chanPower/2.0);
        m_chanPower=10.0*log10(((vrms*vrms)/50.0)/0.001)+ 20.0*log10(m_NormalizedMagScale + 1e-18);
    }
    
    if(x>0)
        m_dcRatio/=x;    
} // isolateDataSymbols()

void Dot11Dsp::dumpEvmSpectrum(){
    int numsubl = m_Params->GetNumSubcarriersTotal();
    for(size_t dataSymbolNum =0; dataSymbolNum<m_evmVsSubcarrier.size(); dataSymbolNum++){
        std::stringstream thestr(std::stringstream::in | std::stringstream::out);
        thestr << dataSymbolNum;

        std::string filename = "evmSpectrum"+thestr.str();
        FILE *thefile         = fopen (filename.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File \n");
            return;
        }

        for(int i = 0; i<numsubl/2; i++)
        {
            fprintf(thefile, "%f\n", m_evmVsSubcarrier[dataSymbolNum][m_evmVsSubcarrier[dataSymbolNum].size()-numsubl/2 +i]);
        }
        for(int i = 1; i<numsubl/2+1; i++)
        {
            fprintf(thefile, "%f\n",  (m_evmVsSubcarrier[dataSymbolNum][i]));
        }

        fclose(thefile);
    }

    std::string filename = "evmSpectrumAvg";
    FILE *thefile         = fopen (filename.c_str(), "w");
    if(!thefile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }

    for(int i = 0; i<numsubl/2; i++){
        fprintf(thefile, "%f\n", m_evmVsSubcarrierAvg[m_evmVsSubcarrierAvg.size()-numsubl/2 +i]);
    }
    for(int i = 1; i<numsubl/2+1; i++){
        fprintf(thefile, "%f\n",  ( m_evmVsSubcarrierAvg[i]));
    }

    fclose(thefile);
}

void Dot11Dsp::ComputeTimeDelay(){
    TimingProfiler runProfiler("ComputeTimeDelay"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    int numsublHalf = m_Params->GetNumSubcarriersTotal()/2; 
    int tempVal = m_hf.size()-numsublHalf;

    std::vector< std::complex<double> > hfshiftpos;
    std::vector< std::complex<double> > hfshiftneg;
    int tempIndex = 0;
    for(int i = 0; i<numsublHalf; i++){
        tempIndex =  tempVal+i;
        hfshiftneg.push_back(m_hf[tempIndex]);
    }
    for(int i = 1; i<numsublHalf+1; i++){ //watch out for start indexing while optimizing this...!
        hfshiftpos.push_back(m_hf[i]);
    }

    std::vector<double> phapos, phaneg;
    double sl, o;
    double slneg, on;
    m_math->PhaseProfile(hfshiftneg, phaneg);
    m_math->PhaseProfile(hfshiftpos, phapos);

    std::vector<double>ramp(phaneg.size());

    for(size_t i = 0; i<phaneg.size(); i++)ramp[i] = i;

    m_math->LeastSquaresFit(phapos, ramp, sl, o);
    m_math->LeastSquaresFit(phaneg, ramp, slneg, on);

    sl+=slneg;
    sl/=2;
    
    sl*=M_PI_over_180;

    int eqStartSymbol = m_Params->GetEqSequenceStart();
    int syncStart = m_Params->GetSyncSequenceStart();
    int syncSeqOffset = eqStartSymbol-syncStart; //num symbols to offset;

    int sliceStart = m_syncIdx + m_Params->GetSymbolTimeOffsetSamples(); // removing user CP backoff from syncIdx (this considers 4us LSTF and LLTF symbols each);
    if(syncSeqOffset)
    {
        sliceStart+=((m_Params->GetFftSize()*2)+m_Params->GetNumCpSamples()) + (m_Params->GetNumSamplesPerSymbol()*(syncSeqOffset-2));
    }

    //This is lined up with the end of the CP for the symbol which is the first symbol used for creation of the equalizer
    //IE.. the first sample of the L-LTF after the CP
    double startTime = ((double)sliceStart/m_sampleRate) - (sl/(m_Params->GetSubcarrierSpacing()*M_2_times_PI));
    m_eqTimeOffset = startTime;
}

void Dot11Dsp::dumpInputTimeDomain()
{
    TimingProfiler runProfiler("dumpInputTimeDomain"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    std::string filename = "/tmp/inputWave"+m_Params->GetUniqueCalcId()+".txt";
    FILE *thefile         = fopen (filename.c_str(), "w");
    if(!thefile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
    }
    fprintf(thefile, "XDelta %e\n", 1.0/m_Params->GetSampleRate());
    fprintf(thefile, "Y\n");
    for(size_t j = 0; j<m_timeDomain.size(); j++){
        fprintf(thefile, "%f %f %f\n", std::real(m_timeDomain[j]), std::imag(m_timeDomain[j]), std::norm(m_timeDomain[j]));
    }
    fclose(thefile);
    
    filename = "/tmp/inputWaveInterleaved"+m_Params->GetUniqueCalcId()+".txt";
    thefile         = fopen (filename.c_str(), "w");
    if(!thefile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
    }

    for(size_t j = 0; j<m_timeDomain.size(); j++){
        fprintf(thefile, "%f\n", std::real(m_timeDomain[j]));
        fprintf(thefile, "%f\n", std::imag(m_timeDomain[j]));
    }
    fclose(thefile);
}

void Dot11Dsp::dumpEqualizer(std::string fileName)
{
    TimingProfiler runProfiler("dumpEqualizerPREAMBLE"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    int numsubl = m_Params->GetNumSubcarriersTotal();
    std::string filenamel = "/tmp/hfPREAMBLE__NEW__"+fileName+m_Params->GetUniqueCalcId()+".txt";
    FILE *thelfile         = fopen (filenamel.c_str(), "w");
    if(!thelfile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }

    std::vector< std::complex<double> > hfshiftl;
    for(int i = 0; i<numsubl/2; i++){
        hfshiftl.push_back(m_hf[m_hf.size()-numsubl/2 +i]);
    }
    for(int i = 1; i<numsubl/2+1; i++){
        hfshiftl.push_back(m_hf[i]);
    }

    for(size_t i = 0; i<hfshiftl.size(); i++)
        fprintf(thelfile, "%f	%f \n",std::real(hfshiftl[i]), std::imag(hfshiftl[i]) );
        // fprintf(thelfile, "%f	%f	%f 	%f %f %f\n",std::real(hfshiftl[i]), std::imag(hfshiftl[i]), 20.0*log10(1/std::abs(hfshiftl[i]) +1e-19)/2, std::abs(hfshiftl[i]), pha[i], std::arg(hfshiftl[i])*180.0/M_PI  );

    fclose(thelfile);
}


void interpolateTwoRealPoints(int x1, int x2, std::vector<double> &inputPhaseArrayNoRamp, std::vector<double> &curveArrayPos){
    // printf("x1 %i x2 %i inputPhaseArrayNoRamp.size() %lu curveArrayPos.size() %lu \n", x1, x2, inputPhaseArrayNoRamp.size(), curveArrayPos.size());
    double y1 = inputPhaseArrayNoRamp[x1];
    double y2 = inputPhaseArrayNoRamp[x2];

    if(x2-x1 == 1){
        curveArrayPos[x1+1] = (y1+y2) / 2;
        return;
    }

    double slope = (y2-y1)/(x2-x1);

    for(int i=x1+1; i<x2; i++){
        curveArrayPos[i] = (slope * (i-x1)) + y1 ;
    }
}

void Dot11Dsp::computeIQparameters(std::vector<double> &phaseMask, std::vector<double> &tempPhaseArrayNoRamp, bool magImbalance, std::string fileName)
{
    //Curve fitting pos and neg bands
    std::vector<double> phaseFittedPos(tempPhaseArrayNoRamp.size(), 0.0); //plotting only
    std::vector<double> phaseFittedNeg(tempPhaseArrayNoRamp.size(), 0.0); //plotting only
    std::vector<double> phaseFlat(tempPhaseArrayNoRamp.size(), 0.0); //plotting only 
    
    if(tempPhaseArrayNoRamp.size() < phaseMask.size()){
        printf("ERROR! - Computing IQ parameters - Insufficient data to compute IQ parameters! \n");
        return;
    }

    //interpolate pos
    size_t j = 0;
    size_t firstPosIndex = 0;
    double firstPosValue = 0;
    for(size_t i=0; i<phaseMask.size(); i++){ // find first pos index
        if(phaseMask[i] == 1){
            firstPosIndex = i;
            firstPosValue = tempPhaseArrayNoRamp[i];
            break;
        } 
    }
    for(size_t i=0; i<firstPosIndex; i++)
        phaseFittedPos[i] = firstPosValue; //hold first values
    // printf("Dot11Dsp::computeIQparameters() firstPosIndex %i phaseMask.size() %lu phaseFittedPos.size() %lu tempPhaseArrayNoRamp.size() %lu \n", firstPosIndex, phaseMask.size(), phaseFittedPos.size(), tempPhaseArrayNoRamp.size());
    for(size_t i=firstPosIndex; i<phaseMask.size(); i++){
        // printf("    i %i phaseFittedPos.size() %i tempPhaseArrayNoRamp.size() %i phaseFittedPos[i] %f tempPhaseArrayNoRamp[i] %f \n", i, (int)phaseFittedPos.size(), (int)tempPhaseArrayNoRamp.size(), phaseFittedPos[i], tempPhaseArrayNoRamp[i]);
        if(phaseMask[i] == -1 || std::abs(phaseMask[i]) < 1e-10 ){ //Interpolate
            for(j=i+1; j<phaseMask.size(); j++){ //find next positive anchor value
                if(phaseMask[j] == 1)
                    break;
            }
            if(j == phaseMask.size()){ //hold last values
                for(size_t k=i; k<phaseMask.size(); k++)
                    phaseFittedPos[k] = tempPhaseArrayNoRamp[i-1]; //hold last values
            }
            else{
                interpolateTwoRealPoints(i-1, j, tempPhaseArrayNoRamp, phaseFittedPos);
            }
            i = j-1;
        }
        else
            phaseFittedPos[i] = tempPhaseArrayNoRamp[i];
    }

    //interpolate neg
    j = 0;
    size_t firstNegIndex = 0;
    double firstNegValue = 0;
    for(size_t i=0; i<phaseMask.size(); i++){ // find first neg index
        if(phaseMask[i] == -1){
            firstNegIndex = i;
            firstNegValue = tempPhaseArrayNoRamp[i];
            break;
        } 
    }
    for(size_t i=0; i<firstNegIndex; i++)
        phaseFittedNeg[i] = firstNegValue; //hold first values
    for(size_t i=firstNegIndex; i<phaseMask.size(); i++){
        if(phaseMask[i] == 1 || std::abs(phaseMask[i]) < 1e-10){ //Interpolate
            for(j=i+1; j<phaseMask.size(); j++){ //find next negitive anchor value
                if(phaseMask[j] == -1)
                    break;
            }
            if(j == phaseMask.size()){ //hold last values
                for(size_t k=i; k<phaseMask.size(); k++)
                    phaseFittedNeg[k] = tempPhaseArrayNoRamp[i-1]; //hold last values
            }
            else{
                interpolateTwoRealPoints(i-1, j, tempPhaseArrayNoRamp, phaseFittedNeg);
            }
            i = j-1;
        }
        else
            phaseFittedNeg[i] = tempPhaseArrayNoRamp[i];
    }
    

    for(size_t i =0; i<tempPhaseArrayNoRamp.size(); i++){ //// TO DO ... REMOVE PHASEFLAT --- NOT USED !!!!
        if(std::abs(phaseMask[i]) < 1e-10){
            phaseFlat[i] = 0.0;
            continue;
        }
        if(phaseFittedNeg[i] < 0 && phaseFittedPos[i] < 0)
            phaseFlat[i] = tempPhaseArrayNoRamp[i] - (( (phaseFittedNeg[i] - phaseFittedPos[i])  / 2.0) + phaseFittedPos[i]);
        else
            phaseFlat[i] = tempPhaseArrayNoRamp[i] - (( (phaseFittedPos[i] - phaseFittedNeg[i])  / 2.0) + phaseFittedNeg[i]);
        // printf("i %i  avg %f input %f \n", i, ( (phaseFittedNeg[i] - std::abs(phaseFittedPos[i]))  / 2.0), tempPhaseArrayNoRamp[i]);
    }

    std::vector<double>phaseFittedPosOriginal = phaseFittedPos;
    std::vector<double>phaseFittedNegOriginal = phaseFittedNeg;

    //Fit lines pos/neg in pos freq and pos/neg in neg freq [fittin pos/neg lines directly from phaseFlat ]
    std::vector<double>valsToBeFittedPos(tempPhaseArrayNoRamp.size());
    std::vector<double>valsToBeFittedNeg(tempPhaseArrayNoRamp.size());
    for(size_t i =0; i<tempPhaseArrayNoRamp.size(); i++){
        if(std::abs(phaseMask[i]) < 1e-10){
            valsToBeFittedPos[i] = 0.0;
            valsToBeFittedNeg[i] = 0.0;
            continue;
        }
        if(phaseFittedNegOriginal[i] < 0 && phaseFittedPosOriginal[i] < 0){
            valsToBeFittedPos[i] = phaseFittedPosOriginal[i] - (( (phaseFittedNegOriginal[i] - phaseFittedPosOriginal[i])  / 2.0) + phaseFittedPosOriginal[i]);
            valsToBeFittedNeg[i] = phaseFittedNegOriginal[i] - (( (phaseFittedNegOriginal[i] - phaseFittedPosOriginal[i])  / 2.0) + phaseFittedPosOriginal[i]);
        }
        else{
            valsToBeFittedPos[i] = phaseFittedPosOriginal[i] - (( (phaseFittedPosOriginal[i] - phaseFittedNegOriginal[i])  / 2.0) + phaseFittedNegOriginal[i]);
            valsToBeFittedNeg[i] = phaseFittedNegOriginal[i] - (( (phaseFittedPosOriginal[i] - phaseFittedNegOriginal[i])  / 2.0) + phaseFittedNegOriginal[i]);
        }
    }
    
    //Fit lines pos/neg in pos freq and pos/neg in neg freq
    std::vector<double>indicesToBeFitted;
    std::vector<double>vecSlicePos;
    std::vector<double>vecSliceNeg;
    double slopePos, slopeNeg, offsetPos, offsetNeg;
    double fittedDcNeg = 0;
    double fittedDcPos = 0;
    double fittedSlopeNeg = 0;
    double fittedSlopePos = 0;
    //Fit NEG spectrum
    size_t fitIndexStart = 0;
    size_t fitIndexStop = (phaseFlat.size()/2)+1;
    for(size_t i=fitIndexStart; i<fitIndexStop; i++){ // neg spectrum
        if(phaseMask[i] > std::numeric_limits<double>::epsilon()){ //use only values where the mask is positive (subcarriers at these locations are mirrored in phase and affected by IQ Skew)
            indicesToBeFitted.push_back(i);
            vecSlicePos.push_back(valsToBeFittedPos[i]);
            vecSliceNeg.push_back(valsToBeFittedNeg[i]);
        }
    }

    if(indicesToBeFitted.size()<=1)
    {
        offsetPos = 0;
        offsetNeg = 0;
        slopePos = 0;
        slopeNeg = 0;
    } else{
        m_math->LeastSquaresFit(vecSlicePos, indicesToBeFitted, slopePos, offsetPos);
        m_math->LeastSquaresFit(vecSliceNeg, indicesToBeFitted, slopeNeg, offsetNeg);
    }
    std::vector<double>fittedLinePos(phaseFlat.size(), 0.0);
    std::vector<double>fittedLineNeg(phaseFlat.size(), 0.0);
    for(size_t k=fitIndexStart; k<fitIndexStop; k++){
        fittedLinePos[k] = (k*slopePos) + offsetPos;
        fittedLineNeg[k] = (k*slopeNeg) + offsetNeg;
    }
    fittedDcNeg = ((fitIndexStop-1)*slopeNeg) + offsetNeg;
    fittedDcPos = ((fitIndexStop-1)*slopePos) + offsetPos;
    fittedSlopeNeg = slopeNeg;
    fittedSlopePos = slopePos;
    // printf("NEG SPEC slopePos %f offsetPos %f slopeNeg, %f offsetNeg %f fittedDcNeg %f fittedDcPos %f \n", slopePos, offsetPos, slopeNeg, offsetNeg, fittedDcNeg, fittedDcPos);
    
    //Fit POS spectrum
    fitIndexStart = phaseFlat.size()/2;
    fitIndexStop = phaseFlat.size();
    indicesToBeFitted.clear();
    vecSlicePos.clear();
    vecSliceNeg.clear();
    for(size_t i=fitIndexStart; i<fitIndexStop; i++){ // pos spectrum
        if(phaseMask[i] > std::numeric_limits<double>::epsilon()){ //use only values where the mask is positive (subcarriers at these locations are mirrored in phase and affected by IQ Skew)
            indicesToBeFitted.push_back(i);
            
            vecSlicePos.push_back(valsToBeFittedPos[i]);
            vecSliceNeg.push_back(valsToBeFittedNeg[i]);
        }
    }

    if(indicesToBeFitted.size()<=1)
    {
        offsetPos = 0;
        offsetNeg = 0;
        slopePos = 0;
        slopeNeg = 0;
    } else{
        m_math->LeastSquaresFit(vecSlicePos, indicesToBeFitted, slopePos, offsetPos);
        m_math->LeastSquaresFit(vecSliceNeg, indicesToBeFitted, slopeNeg, offsetNeg);
    }
    // printf("POS SPEC slopePos %f offsetPos %f slopeNeg, %f offsetNeg %f \n", slopePos, offsetPos, slopeNeg, offsetNeg);
    fittedLinePos.clear();
    fittedLinePos.resize(phaseFlat.size(), 0.0);
    fittedLineNeg.clear();
    fittedLineNeg.resize(phaseFlat.size(), 0.0);
    for(size_t k=fitIndexStart; k<fitIndexStop; k++){
        fittedLinePos[k] = (k*slopePos) + offsetPos;
        fittedLineNeg[k] = (k*slopeNeg) + offsetNeg;
    }
    fittedDcNeg +=  (fitIndexStart*slopeNeg) + offsetNeg;
    fittedDcPos +=  (fitIndexStart*slopePos) + offsetPos;
    fittedDcNeg /=  2;
    fittedDcPos /=  2;
    fittedSlopeNeg += slopeNeg;
    fittedSlopePos += slopePos;
    fittedSlopeNeg /= 2;
    fittedSlopePos /= 2;

    double tempResult = 0;
    if(magImbalance){
        tempResult = fittedDcNeg-fittedDcPos;
        if(!std::isnan(tempResult))
            m_magImbalanceLin = std::pow(10, (tempResult)/20.0);
        // printf(" ---> new GainImb = [linear] %f |	[dB] %f\n", m_magImbalanceLin, (fittedDcNeg-fittedDcPos));	
    }
    else{
        tempResult = fittedDcPos-fittedDcNeg;
        if(!std::isnan(tempResult))
            m_quadErrorDeg = tempResult;
        
        // We compute iqSkew in another step [keep this equation here for now in case we need to revisit it.]
        tempResult = ((((fittedSlopePos - fittedSlopeNeg) * M_PI_over_180) / m_Params->GetSubcarrierSpacing()) / M_2_times_PI) / (m_Params->GetHesuDataDuration() / m_Params->GetTHeLtf());
        if(!std::isnan(tempResult))
            m_iqSkewSecs = tempResult;
        
        // printf(" --> new Skew (((slopePos - slopeNeg) * (M_PI/180.0)) / m_Params->GetSubcarrierSpacing()) / (2*M_PI)  %.17g \n", m_iqSkewSecs); 
        // printf("m_Params->GetSubcarrierSpacing() %f m_Params->GetHesuDataDuration() %f m_Params->GetTHeLtf() %f \n", m_Params->GetSubcarrierSpacing(), m_Params->GetHesuDataDuration(), m_Params->GetTHeLtf());
    }

    if(m_Params->GetDebugLevel() == DUMP_FILES){
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_phaseInterpPos.txt", phaseFittedPos);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_phaseInterpNeg.txt", phaseFittedNeg);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_phaseFlat.txt", phaseFlat);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_valsToBeFittedPos.txt", valsToBeFittedPos);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_valsToBeFittedNeg.txt", valsToBeFittedNeg);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_negSpecPosLineNEW.txt", fittedLinePos);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_negSpecNegLineNEW.txt", fittedLineNeg);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_posSpecPosLineNEW.txt", fittedLinePos);
        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_posSpecNegLineNEW.txt", fittedLineNeg);    
    }
} // computeIQparameters()

std::vector<size_t> Dot11Dsp::getOccupiedSubcarriersDcCenteredZeroBasedIndex(size_t symbolIndex){
    // Occupied subcarriers indices + DC
    std::vector<size_t> occupiedSubcarriers;
    const size_t fftSize = m_Params->GetFftSize(symbolIndex);
    const size_t fftSizeOverTwo = fftSize/2;
    const int numsublHalf = m_Params->GetHighestSubcarrierIndex() > fftSizeOverTwo ? fftSizeOverTwo : m_Params->GetHighestSubcarrierIndex();
    // printf(" numsublHalf %i fftSize %i symbolIndex %i \n", numsublHalf, fftSize, symbolIndex );
    std::vector<int> tempEqSubs = m_Params->GetEqualizerOccupiedSubcarriers();
    size_t tempEqSubsHalfSize = tempEqSubs.size()/2;
    int shiftSize = -fftSize+numsublHalf ;
    occupiedSubcarriers.resize(tempEqSubs.size());

    for(size_t i=tempEqSubsHalfSize; i<tempEqSubs.size(); i++){
        occupiedSubcarriers[i - tempEqSubsHalfSize] = tempEqSubs[i] + shiftSize;
        // printf("tempEqSubs[%i] %i centeredDC[%i] %i fftSize %i numsublHalf %i \n", i, tempEqSubs[i], i - tempEqSubsHalfSize, tempEqSubs[i]-fftSize+numsublHalf, fftSize, numsublHalf);
    }
    for(size_t i=0; i<tempEqSubsHalfSize; i++){
        occupiedSubcarriers[i + tempEqSubsHalfSize] = tempEqSubs[i]+numsublHalf;
        // printf("tempEqSubs[%i] %i centeredDC[%i] %i fftSize %i numsublHalf %i \n", i, tempEqSubs[i], i + tempEqSubsHalfSize, tempEqSubs[i]+numsublHalf, fftSize, numsublHalf);
    }
    return(occupiedSubcarriers);
}

void Dot11Dsp::computeIqErrors(const std::vector<std::complex<double>> &refEqVec, const std::vector<std::complex<double>> &eqComplexVec)
{
    TimingProfiler runProfiler("IQerrors_"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);
    const size_t numsublHalf = (size_t)m_Params->GetHighestSubcarrierIndex() > refEqVec.size()/2 ? refEqVec.size()/2 : m_Params->GetHighestSubcarrierIndex();
    std::string fileName = "IQerrors_";

    std::vector< std::complex<double> > inputVectorShifted;
    for(size_t i = 0; i<numsublHalf; i++)
    {
        if(refEqVec.size()-numsublHalf +i< refEqVec.size())
        {
            inputVectorShifted.push_back(refEqVec[refEqVec.size()-numsublHalf +i]);
        }
    }
    inputVectorShifted.push_back(std::complex<double>({0.0,0.0})); //DC
    for(size_t i = 1; i<numsublHalf+1; i++)
    {
        if(i<refEqVec.size())
        {
            inputVectorShifted.push_back(refEqVec[i]);
        }
    }
    // saveComplexDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_InputShifted.txt", inputVectorShifted);

    //Create phase mask using phase difference from reference EQ symbol mirror phases
    std::vector<double>phaseMask(numsublHalf+numsublHalf+1);
    double phaseSpectrumNeg = 0;
    double phaseSpectrumPos = 0;
    for(size_t i=1; i <= numsublHalf; i++)
    {
        phaseSpectrumNeg = (std::arg(inputVectorShifted[numsublHalf-i])*(M_180_over_PI))+360.0;
        phaseSpectrumNeg = phaseSpectrumNeg/360.0;
        phaseSpectrumNeg = (phaseSpectrumNeg - std::floor(phaseSpectrumNeg + std::numeric_limits<double>::epsilon())) * 360.0;        
        phaseSpectrumPos = (std::arg(inputVectorShifted[numsublHalf+i])*(M_180_over_PI))+360.0;
        phaseSpectrumPos = phaseSpectrumPos/360.0;
        phaseSpectrumPos = (phaseSpectrumPos - std::floor(phaseSpectrumPos + std::numeric_limits<double>::epsilon())) * 360.0;
        if(std::fabs(phaseSpectrumNeg -  phaseSpectrumPos) <= 1.0e-10 ){
            phaseMask[numsublHalf+i] = 1;
            phaseMask[numsublHalf-i] = 1;
            // printf("Same PhaseMASK %i %i  phaseSpectrumNeg %f phaseSpectrumPos %f \n", numsublHalf+i, numsublHalf-i, phaseSpectrumNeg, phaseSpectrumPos);
        }
        else{
            phaseMask[numsublHalf+i] = -1;
            phaseMask[numsublHalf-i] = -1;
            // printf("    DIFF PhaseMASK [%i] %f [%i] %f  phaseSpectrumNeg %f [origNeg %f] phaseSpectrumPos %f [origPos %f] \n", numsublHalf+i, phaseMask[numsublHalf+i], numsublHalf-i, phaseMask[numsublHalf-i], phaseSpectrumNeg, (std::arg(inputVectorShifted[numsublHalf-i])*(M_180_over_PI)), phaseSpectrumPos, (std::arg(inputVectorShifted[numsublHalf+i])*(M_180_over_PI)));
        }
        // printf("iter %i idx %i diff %f  [ shifted -i %f shifted +i %f ]  phaseMask[i] %f epsilon() %.17g \n", i, numsublHalf+i, std::fabs(phaseSpectrumNeg -  phaseSpectrumPos), phaseSpectrumNeg, phaseSpectrumPos, phaseMask[numsublHalf+i], std::numeric_limits<double>::epsilon());
    }

    // EQ occupied subcarriers indices + DC
    std::vector<size_t> eqOccupiedSubcarriers = getOccupiedSubcarriersDcCenteredZeroBasedIndex(m_Params->GetEqSequenceStart());
    //Mark disabled subcarriers on phase mask
    m_usePhaseMask = false;
    bool foundOccupiedSub = false;
    size_t i,j=0;
    for(i=0; i<phaseMask.size(); i++){
        foundOccupiedSub = false;
        //this assumes we will always have less occupied subcarriers than the total number of subcarriers(number of subcarriers in the phase mask array)
        for(j=0; j<eqOccupiedSubcarriers.size(); j++){ 
            if(i == eqOccupiedSubcarriers[j]){
                foundOccupiedSub = true;
                break;
            }
        }
        if(!foundOccupiedSub)
            phaseMask[i] = 0;

        if(!m_usePhaseMask && phaseMask[i] > std::numeric_limits<double>::epsilon())
            m_usePhaseMask = true;
    }
    
    std::vector<double> tempPhaseArrayNoRamp = GetEqualizerPhaseDeg(eqComplexVec);
    std::vector<double> tempEqMagLogNoRamp = GetEqualizerMagLog(eqComplexVec);

    // In case Phase Mask is not useful to compute IQ Measurements, we try to compute it again using measured and data symbols later...
    if(m_usePhaseMask){
        //IQ Quad error and IQ timing Skew
        computeIQparameters(phaseMask, tempPhaseArrayNoRamp, false, fileName);
        
        //IQ Gain Imbalance
        computeIQparameters(phaseMask, tempEqMagLogNoRamp, true, fileName+"_MAG_");   
    }
    
    if(m_Params->GetDebugLevel() == DUMP_FILES){
        std::string filename = "/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_PhaseArrayNoRamp.txt";
        saveRealDoubleArray(filename, tempPhaseArrayNoRamp);

        filename = "/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_EqMagLogNoRamp.txt";
        saveRealDoubleArray(filename, tempEqMagLogNoRamp);

        saveRealDoubleArray("/tmp/"+fileName+m_Params->GetUniqueCalcId()+"_phaseMask.txt", phaseMask);
    }
}// computeIqErrors()


void Dot11Dsp::dumpDataEqualizer(std::string fileName)
{
    TimingProfiler runProfiler("dumpEqualizerDATA"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    int numsubl = m_Params->GetNumSubcarriersTotal();
    std::string filenamel = "/tmp/hfDATA__NEW__"+fileName+m_Params->GetUniqueCalcId()+".txt";
    FILE *thelfile         = fopen (filenamel.c_str(), "w");
    if(!thelfile) {
        fprintf ( stderr, "ERROR! Unable To Open File \n");
        return;
    }

    std::vector< std::complex<double> > hfshiftl;
    for(int i = 0; i<numsubl/2; i++){
        hfshiftl.push_back(m_hfDataIncluded[m_hfDataIncluded.size()-numsubl/2 +i]);
    }
    for(int i = 1; i<numsubl/2+1; i++){
        hfshiftl.push_back(m_hfDataIncluded[i]);
    }

    for(size_t i = 0; i<hfshiftl.size(); i++)
        fprintf(thelfile, "%f	%f \n",std::real(hfshiftl[i]), std::imag(hfshiftl[i])  );
        // fprintf(thelfile, "%f	%f	%f 	%f %f %f\n",std::real(hfshiftl[i]), std::imag(hfshiftl[i]), 20.0*log10(1/std::abs(hfshiftl[i]) +1e-19)/2, std::abs(hfshiftl[i]), pha[i], std::arg(hfshiftl[i])*180.0/M_PI  );

    fclose(thelfile);
}

void Dot11Dsp::buildDataEqualizer()
{
    TimingProfiler runProfiler("buildDataEqualizer"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    const double thresholdVal = 0.015625/4;
    const int fftSize = m_Params->GetFftSize(m_Params->GetDataSymbolStart());
    const int numSymbols = m_dataSymbolsCorrected.size();
    const double numSymbolsDouble = (double)numSymbols;
    std::vector< std::complex<double> > hf(fftSize, 0.0);
    for(int i = 0; i<numSymbols; i++){
        for(int j = 0; j<fftSize; j++){
            if(std::abs(m_dataSymbolsIdeal[i][j]) < thresholdVal)
                hf[j] += 0;
            else{
                hf[j]+=m_dataSymbolsIdeal[i][j]/m_dataSymbolsCorrected[i][j]*m_hf[j];
            }
        }
    }

    if(numSymbols > 0){
        for(size_t i = 0; i<hf.size(); i++){
            hf[i]/=numSymbolsDouble;
        }
    }

    //average preamble EQ and data symbols to build final EQ
    for(size_t i = 0; i<hf.size(); i++){
        hf[i]=((hf[i])+(m_hf[i]))/2.0;
    }

    m_hfDataIncluded = hf;

    // /////DEBUG
    // std::vector< std::complex<double> > hfTemp(fftSize, 0.0);
    // std::vector< std::complex<double> > hfDataAvg(fftSize, 0.0);
    // std::vector< std::complex<double> > hfDataAvgEQ(fftSize, 0.0);
    // for(int i = 0; i<numSymbols; i++)
    // {
    //     for(int j = 0; j<fftSize; j++)
    //     {
    //         if(std::abs(m_dataSymbolsIdeal[i][j]) < thresholdVal)
    //             hfTemp[j] += 0;
    //         else
    //         {
    //             if((m_dataSymbolsCorrected[i][j]*m_hf[j]) != 0.0){
    //                 hfTemp[j]=m_dataSymbolsIdeal[i][j]/(m_dataSymbolsCorrected[i][j]*m_hf[j]);
    //                 hfDataAvg[j]+=hfTemp[j];
    //             }
    //         }
    //     }
    //     saveComplexDoubleArray("/tmp/hfTemp"+m_math->IntToString(i)+".txt", hfTemp);
    // }
    // if(numSymbols > 0)
    // {
    //     for(size_t i = 0; i<hfDataAvg.size(); i++)
    //     {
    //         hfDataAvg[i]/=numSymbolsDouble;
    //         hfDataAvgEQ[i] = hfDataAvg[i]*m_hf[i];
    //     }
    // }
    // saveComplexDoubleArray("/tmp/hfDataAvgEQ.txt", hfDataAvgEQ);
    // saveComplexDoubleArray("/tmp/hfDataAvg.txt", hfDataAvg);
    // saveComplexDoubleArray("/tmp/m_hf.txt", m_hf);
    // saveComplexDoubleArray("/tmp/m_hfDataIncluded.txt", m_hfDataIncluded);
    // /////DEBUG END
} // buildDataEqualizer()

std::vector<double> Dot11Dsp::GetEqualizerPhaseDeg(){
    std::vector<double> phaseDeg;
    phaseDeg = GetEqualizerPhaseDeg(m_hf, true);
    return(phaseDeg);
}
std::vector<double> Dot11Dsp::GetEqualizerMagLog(){
    return(GetEqualizerMagLog(m_hf, true));
}

std::vector<double> Dot11Dsp::GetEqualizerPhaseDeg(const std::vector<std::complex<double>> &inputEqVec, bool forPlot){
    size_t fftSizeOverTwo, numsublHalf;
    if(forPlot){
        numsublHalf = m_Params->GetHighestSubcarrierIndex();
    }else{
        fftSizeOverTwo = m_Params->GetFftSize(m_Params->GetEqSequenceStart())/2;
        numsublHalf = m_Params->GetHighestSubcarrierIndex() > fftSizeOverTwo ? fftSizeOverTwo : m_Params->GetHighestSubcarrierIndex();
    }
    std::vector< std::complex<double> > hfshiftpos;
    std::vector< std::complex<double> > hfshiftneg;
    
    int tempIndex = inputEqVec.size()-numsublHalf;

    // printf("GetEqualizerPhaseDeg inputEqVec.size() %lu numsublHalf %i \n", inputEqVec.size(), numsublHalf);

    for(size_t i = 0; i<numsublHalf; i++)          ///OPTIMIZE this based on indexing
    {
        if(inputEqVec.size()-numsublHalf +i< inputEqVec.size())
        {
            hfshiftneg.push_back(inputEqVec[tempIndex +i]);
        }
    }
    for(size_t i = 1; i<numsublHalf+1; i++)  ///watch out for indexing while optimizing
    {
        if(i<inputEqVec.size())
        {
            // hfshiftpos.push_back(hfx[i]);
            hfshiftneg.push_back(inputEqVec[i]);
        }
    }

    // if(!forPlot)saveComplexDoubleArray("/tmp/_PhaseProfileBeforeComplex.txt", hfshiftneg);

    std::vector<double> phapos, phaneg, pha;
    double sl, o;
    double slneg, on;
    m_math->PhaseProfile (hfshiftneg, phaneg);

    // if(!forPlot)saveRealDoubleArray("/tmp/_PhaseProfileBefore.txt", phaneg);
    
    if(phaneg.size()){
        phapos.resize(numsublHalf);
        for(size_t i = 0; i<numsublHalf; i++)
            phapos[i] = phaneg[i+numsublHalf];
        phaneg.resize(numsublHalf);
    }

    // if(!forPlot)saveRealDoubleArray("/tmp/_PhaseProfileBeforePos.txt", phapos);
    // if(!forPlot)saveRealDoubleArray("/tmp/_PhaseProfileBeforeNeg.txt", phaneg);

    if(m_Params->GetDebugLevel() == DUMP_FILES){
        std::string filenamel = "/tmp/phaseProfile.txt";
        FILE *thelfile = fopen (filenamel.c_str(), "w");
        for(size_t i = 0; i<phaneg.size(); i++)
        {
            fprintf(thelfile, "%f \n", phaneg[i] );
        }
        for(size_t i = 0; i<phapos.size(); i++)
        {
            fprintf(thelfile, "%f \n", phapos[i] );
        }
        fclose(thelfile);
    }

    std::vector<double> ramp(phaneg.size());

    for(size_t i = 0; i<phaneg.size(); i++)ramp[i] = i;

    m_math->LeastSquaresFit(phapos, ramp, sl, o);
    m_math->LeastSquaresFit(phaneg, ramp, slneg, on);

    sl+=slneg;
    sl/=2;

    for(size_t i = 0; i<numsublHalf; i++)
    {
        if(i<phaneg.size())pha.push_back(phaneg[i] -( i*sl + on));
    }
    if(!pha.size())return(pha);
    o+=(phapos[0] -( o)-pha[pha.size()-1]);
    pha.push_back(0); //DC
    for(size_t i = 0; i<numsublHalf; i++)
    {
        if(i<phapos.size())pha.push_back(phapos[i] -( i*sl + o));
    }

    // printf("hfshiftneg.size() %lu phaneg.size() %lu  pha.size() %lu \n", hfshiftneg.size(), phaneg.size(), pha.size());
    return(pha);
}// GetEqualizerPhaseDeg()

std::vector<double> Dot11Dsp::GetEqualizerMagLog(const std::vector<std::complex<double>> &inputEqVec, bool forPlot){
    size_t fftSizeOverTwo, numsublHalf;
    if(forPlot){
        numsublHalf = m_Params->GetHighestSubcarrierIndex();
    }else{
        fftSizeOverTwo = m_Params->GetFftSize(m_Params->GetEqSequenceStart())/2;
        numsublHalf = m_Params->GetHighestSubcarrierIndex() > fftSizeOverTwo ? fftSizeOverTwo : m_Params->GetHighestSubcarrierIndex();
    }

    std::vector<double> hfshiftl;
    size_t hfxSize = inputEqVec.size();
    double tempVal;
    if(hfxSize)
    {
        for(size_t i = 0; i<numsublHalf; i++)
        {
            if(hfxSize-numsublHalf +i< hfxSize)
            {
                tempVal = 20.0*log10(std::abs(inputEqVec[hfxSize-numsublHalf +i])+1e-19);
                if(!std::isnan(tempVal))
                    hfshiftl.push_back(tempVal);
            }
        }
        hfshiftl.push_back(20.0*log10(1e-19)); //DC for WLAN is always 0 
        for(size_t i = 1; i<numsublHalf+1; i++) ///watch out for indexing while optimizing
        {
            if(i<hfxSize)
            {
                tempVal = 20.0*log10(std::abs(inputEqVec[i])+1e-19);
                if(!std::isnan(tempVal))
                    hfshiftl.push_back(tempVal);
            }
        }
    }
    // printf("GetEqualizerMagLog inputEqVec.size() %lu numsublHalf %i hfshiftl.size() %lu\n", inputEqVec.size(), numsublHalf, hfshiftl.size());
    return(hfshiftl);
}// GetEqualizerMagLog()

std::vector<double> Dot11Dsp::GetEqualizerComplex(){
    const int numsublHalf = m_Params->GetHighestSubcarrierIndex();
    std::vector<  double > hfshiftl;
    std::vector< std::complex<  double> > hfx;

    hfx.reserve(m_hfDataIncluded.size());
    
    for(size_t i = 0; i<m_hfDataIncluded.size(); i++)
        hfx.push_back(m_hf[i]);
    
    int hfxSize = hfx.size();
    if(hfxSize)
    {
        for(int i = 0; i<numsublHalf; i++)
        {
            if(hfxSize-numsublHalf +i< hfxSize) ////OPTIMIZE this
            {
                hfshiftl.push_back(20.0*log10(std::abs(hfx[hfxSize-numsublHalf +i])+1e-19));
            }
        }
        for(int i = 1; i<numsublHalf+1; i++) ///watch out for indexing while optimizing
        {
            if(i<hfxSize)
            {
                hfshiftl.push_back(20.0*log10(std::abs(hfx[i])+1e-19));
            }
        }
    }

    std::vector<double> hfPlot;
    if(hfshiftl.size())
    {
        hfPlot.reserve(numsublHalf*2 *2);
        int startBin = m_Params->GetSubcarrierStartBin();
        for(int x = 0; x<numsublHalf; x++) ////OPTIMIZE this
        {
            hfPlot.push_back(hfx[hfxSize-numsublHalf +x- startBin+1].real());
            hfPlot.push_back(hfx[hfxSize-numsublHalf +x- startBin+1].imag());
        }
        for(int x = startBin; x<numsublHalf+startBin; x++) ///watch out for indexing while optimizing
        {
            hfPlot.push_back(hfx[x].real());
            hfPlot.push_back(hfx[x].imag());
        }
    }
    return(hfPlot);
}// GetEqualizerComplex()

void Dot11Dsp::interpolateTwoPoints(int inIndexFloor, int inIndexCeil, int maxIndexJ, double resolutionRatioDouble, std::vector< std::complex<double> > &hf, int &ii)
{
    std::complex<double> cplxAfter1;
    std::complex<double> cplxAfter2;

    cplxAfter1 = hf[inIndexFloor];
    cplxAfter2 = hf[inIndexCeil];
    
    int index1Scaled = inIndexFloor*resolutionRatioDouble;
    int index2Scaled = inIndexCeil*resolutionRatioDouble;
    int deltaIndex = (inIndexCeil-inIndexFloor)*resolutionRatioDouble;

    double mag1 = std::abs(cplxAfter1);
    double mag2 = std::abs(cplxAfter2);

    double phase1 = std::arg(cplxAfter1);
    double phase2 = std::arg(cplxAfter2);

    if(fabs(phase1-phase2) > M_PI_2)
    {
        if(phase1>phase2)
            phase2+=(M_2_times_PI);
        else
            phase1+=(M_2_times_PI);
    }

    double refp = phase1;
    double refm = mag1;

    double magSlope = (mag2-mag1)/(deltaIndex);
    double phaseSlope = (phase2-phase1)/(deltaIndex);
    
    double deltax = 0;
    double newMag = 0;
    double newPhase = 0;
    for(int j=ii; j<maxIndexJ; ++j) 
    {
        deltax = 0;
        
        if(ii<index1Scaled)                              
        {
            deltax=(double)(ii - index1Scaled);
        } 
        else  
        {
            deltax=(double)(ii - index2Scaled);
            refp = phase2;
            refm = mag2;
        }

        newMag = (deltax*magSlope) + refm;
        newPhase = (deltax*phaseSlope) + refp;
        
        m_hf[ii].real(newMag * cos(newPhase));
        m_hf[ii].imag(newMag * sin(newPhase));

        ++ii;
    }
}

int Dot11Dsp::equalizerInterpolator(int len, int lenOut, int resolutionRatio, std::vector< std::complex<double> > &hf){
    std::vector<int> binIndices = m_Params->GetEqualizerOccupiedSubcarriers();
    m_hf.clear();
    m_hf.resize(lenOut, std::complex<double>(0,0));

    bool extrapolateCenter = false;
    int ii = 1;
    int opID = -1;
    int binIndicesSize = binIndices.size();
    int numSubcarriersMax = m_Params->GetHighestSubcarrierIndex();
    int out = 0;
    int inIndexFloor = 0;
    int inIndexCeil = 0;
    int maxBinIndex = 0;
    int maxIndexJ = 0;
    int newIndexK = 0;
    double resolutionRatioDouble = (double)resolutionRatio;

    if(binIndicesSize <= 3)
    {
        return(-1);
    }

    int inIndexFloorThreshold = floor(len/2);
    bool centeredRUdc = false;
    if(m_Params->GetFrameType() == HE_TRIG && binIndicesSize == 4)
    {
        for(int k = 0; k<binIndicesSize-1; ++k)
        {
            if((binIndices[k] <= inIndexFloorThreshold) && (binIndices[k+1] > inIndexFloorThreshold))
                centeredRUdc = true;
        }
    }
    for(int k = -1; k<binIndicesSize; ++k)
    {
        if(centeredRUdc)
        {
            if(k == -1)   //extrapolate UP at beginning
            {
                inIndexFloor = binIndices[0]; 
                inIndexCeil =  binIndices[1];
                maxBinIndex = binIndices[0];
                opID = 2;
            }
            else if(k == binIndicesSize-1)    //extrapolate UP at the end
            {
                inIndexFloor = binIndices[binIndicesSize-2];
                inIndexCeil =  binIndices[binIndicesSize-1];
                maxBinIndex = lenOut/(resolutionRatio);
                opID = 2;
            }
            else if(((binIndices[k] <= inIndexFloorThreshold) && (binIndices[k+1] > inIndexFloorThreshold))  && !extrapolateCenter)    //extrapolate UP (left-side from center)
            {
                inIndexFloor =  binIndices[0];
                inIndexCeil =  binIndices[1];
                extrapolateCenter = true;
                maxBinIndex = binIndices[k];
                opID = 0;                        
            }
            else if (extrapolateCenter)   //extrapolate DOWN (right-side from center)
            {
                inIndexFloor = binIndices[2];
                inIndexCeil =  binIndices[3];
                ii = (binIndices[k]*resolutionRatio)+1;
                extrapolateCenter = false;
                maxBinIndex = binIndices[2];
                --k;
                opID = 1;                        
            }
            else if(k==0 || k==2)                                //interpolate
            {
                inIndexFloor = binIndices[k];
                inIndexCeil =  binIndices[k+1];
                maxBinIndex = binIndices[k+1];
                opID = 2;
            }
        }
        else
        {
            if(k == -1)   //extrapolate UP at beginning
            {
                inIndexFloor = binIndices[0];
                inIndexCeil =  binIndices[2];
                maxBinIndex = binIndices[0];
                opID = 0;
            }
            else if(k == binIndicesSize-1)    //extrapolate UP at the end
            {
                inIndexFloor = binIndices[k-2];
                inIndexCeil =  binIndices[k];
                maxBinIndex = lenOut/(resolutionRatio);
                opID = 0;
            }
            else if(((binIndices[k] <= inIndexFloorThreshold) && (binIndices[k+1] > inIndexFloorThreshold))  && !extrapolateCenter)    //extrapolate UP (left-side from center)
            {
                inIndexFloor = binIndices[k-2];
                inIndexCeil =  binIndices[k];
                extrapolateCenter = true;
                maxBinIndex = binIndices[k];
                opID = 0;
            }
            else if (extrapolateCenter)   //extrapolate DOWN (right-side from center)
            {
                inIndexFloor = binIndices[k];
                inIndexCeil =  binIndices[k+2];
                ii = (binIndices[k]*resolutionRatio)+1;
                extrapolateCenter = false;
                maxBinIndex = binIndices[k];
                --k;
                opID = 1;
            }
            else                                //interpolate
            {
                inIndexFloor = binIndices[k];
                inIndexCeil =  binIndices[k+1];
                maxBinIndex = binIndices[k+1];
                opID = 2;
            }
        }

        maxIndexJ = maxBinIndex*resolutionRatio;

        if(opID == 0) //extrapolate UP
        {
            if(extrapolateCenter)
            {
                maxIndexJ = (numSubcarriersMax) + 1;
            }

            interpolateTwoPoints(inIndexFloor, inIndexCeil, maxIndexJ, resolutionRatioDouble, hf, ii);
        }
        else if(opID == 1) //extrapolate DOWN
        {
            ii = ((lenOut)-numSubcarriersMax);

            interpolateTwoPoints(inIndexFloor, inIndexCeil, maxIndexJ, resolutionRatioDouble, hf, ii); 
        }
        else //interpolate
        {
            interpolateTwoPoints(inIndexFloor, inIndexCeil, maxIndexJ, resolutionRatioDouble, hf, ii); 
        }

        if(ii != lenOut && !extrapolateCenter) //no interpolation, and skips last element
        {
            newIndexK = maxBinIndex;
            m_hf[ii] = hf[newIndexK];
            ii++;
        }
    }  // for loop over binIndicesSize
    return(out);
}


void Dot11Dsp::interpolateTwoPointsGeneric(int inIndexFloor, int inIndexCeil, int maxIndexJ, double resolutionRatioDouble, std::vector< std::complex<double> > &hf, int &ii, std::vector< std::complex<double> > &outputVec)
{
    std::complex<double> cplxAfter1;
    std::complex<double> cplxAfter2;

    cplxAfter1 = hf[inIndexFloor];
    cplxAfter2 = hf[inIndexCeil];
    
    int index1Scaled = inIndexFloor*resolutionRatioDouble;
    int index2Scaled = inIndexCeil*resolutionRatioDouble;
    int deltaIndex = (inIndexCeil-inIndexFloor)*resolutionRatioDouble;

    double mag1 = std::abs(cplxAfter1);
    double mag2 = std::abs(cplxAfter2);

    double phase1 = std::arg(cplxAfter1);
    double phase2 = std::arg(cplxAfter2);

    if(fabs(phase1-phase2) > M_PI_2)
    {
        if(phase1>phase2)
            phase2+=(M_2_times_PI);
        else
            phase1+=(M_2_times_PI);
    }

    double refp = phase1;
    double refm = mag1;

    double magSlope = (mag2-mag1)/(deltaIndex);
    double phaseSlope = (phase2-phase1)/(deltaIndex);
    
    double deltax = 0;
    double newMag = 0;
    double newPhase = 0;
    for(int j=ii; j<maxIndexJ; ++j) 
    {
        deltax = 0;
        
        if(ii<index1Scaled)                              
        {
            deltax=(double)(ii - index1Scaled);
        } 
        else  
        {
            deltax=(double)(ii - index2Scaled);
            refp = phase2;
            refm = mag2;
        }

        newMag = (deltax*magSlope) + refm;
        newPhase = (deltax*phaseSlope) + refp;
        
        outputVec[ii].real(newMag * cos(newPhase));
        outputVec[ii].imag(newMag * sin(newPhase));

        ++ii;
    }
}
int Dot11Dsp::equalizerInterpolatorGeneric(int len, int lenOut, int resolutionRatio, std::vector<int> &binIndices, std::vector< std::complex<double> > &hf, std::vector< std::complex<double> > &outputVec)
{
    bool extrapolateCenter = false;
    int ii = 1;
    int opID = -1;
    int binIndicesSize = binIndices.size();
    int numSubcarriersMax = m_Params->GetHighestSubcarrierIndex();
    int out = 0;
    int inIndexFloor = 0;
    int inIndexCeil = 0;
    int maxBinIndex = 0;
    int maxIndexJ = 0;
    int newIndexK = 0;
    double resolutionRatioDouble = (double)resolutionRatio;
    
    if(binIndicesSize <= 3)
    {
        return(-1);
    }

    int inIndexFloorThreshold = floor(len/2);
    bool centeredRUdc = false;
    if(m_Params->GetFrameType() == HE_TRIG && binIndicesSize == 4)
    {
        for(int k = 0; k<binIndicesSize-1; ++k)
        {
            if((binIndices[k] <= inIndexFloorThreshold) && (binIndices[k+1] > inIndexFloorThreshold))
                centeredRUdc = true;
        }
    }
    for(int k = -1; k<binIndicesSize; ++k)
    {
        if(centeredRUdc)
        {
            if(k == -1)   //extrapolate UP at beginning
            {
                inIndexFloor = binIndices[0]; 
                inIndexCeil =  binIndices[1];
                maxBinIndex = binIndices[0];
                opID = 2;
            }
            else if(k == binIndicesSize-1)    //extrapolate UP at the end
            {
                inIndexFloor = binIndices[binIndicesSize-2];
                inIndexCeil =  binIndices[binIndicesSize-1];
                maxBinIndex = lenOut/(resolutionRatio);
                opID = 2;
            }
            else if(((binIndices[k] <= inIndexFloorThreshold) && (binIndices[k+1] > inIndexFloorThreshold))  && !extrapolateCenter)    //extrapolate UP (left-side from center)
            {
                inIndexFloor =  binIndices[0];
                inIndexCeil =  binIndices[1];
                extrapolateCenter = true;
                maxBinIndex = binIndices[k];
                opID = 0;                        
            }
            else if (extrapolateCenter)   //extrapolate DOWN (right-side from center)
            {
                inIndexFloor = binIndices[2];
                inIndexCeil =  binIndices[3];
                ii = (binIndices[k]*resolutionRatio)+1;
                extrapolateCenter = false;
                maxBinIndex = binIndices[2];
                --k;
                opID = 1;                        
            }
            else if(k==0 || k==2)                                //interpolate
            {
                inIndexFloor = binIndices[k];
                inIndexCeil =  binIndices[k+1];
                maxBinIndex = binIndices[k+1];
                opID = 2;
            }
        }
        else
        {
            if(k == -1)   //extrapolate UP at beginning
            {
                inIndexFloor = binIndices[0];
                inIndexCeil =  binIndices[2];
                maxBinIndex = binIndices[0];
                opID = 0;
            }
            else if(k == binIndicesSize-1)    //extrapolate UP at the end
            {
                inIndexFloor = binIndices[k-2];
                inIndexCeil =  binIndices[k];
                maxBinIndex = lenOut/(resolutionRatio);
                opID = 0;
            }
            else if(((binIndices[k] <= inIndexFloorThreshold) && (binIndices[k+1] > inIndexFloorThreshold))  && !extrapolateCenter)    //extrapolate UP (left-side from center)
            {
                inIndexFloor = binIndices[k-2];
                inIndexCeil =  binIndices[k];
                extrapolateCenter = true;
                maxBinIndex = binIndices[k];
                opID = 0;
            }
            else if (extrapolateCenter)   //extrapolate DOWN (right-side from center)
            {
                inIndexFloor = binIndices[k];
                inIndexCeil =  binIndices[k+2];
                ii = (binIndices[k]*resolutionRatio)+1;
                extrapolateCenter = false;
                maxBinIndex = binIndices[k];
                --k;
                opID = 1;
            }
            else                                //interpolate
            {
                inIndexFloor = binIndices[k];
                inIndexCeil =  binIndices[k+1];
                maxBinIndex = binIndices[k+1];
                opID = 2;
            }
        }

        maxIndexJ = maxBinIndex*resolutionRatio;

        if(opID == 0) //extrapolate UP
        {
            if(extrapolateCenter)
            {
                maxIndexJ = (numSubcarriersMax) + 1;
            }

            interpolateTwoPointsGeneric(inIndexFloor, inIndexCeil, maxIndexJ, resolutionRatioDouble, hf, ii, outputVec);
        }
        else if(opID == 1) //extrapolate DOWN
        {
            ii = ((lenOut)-numSubcarriersMax);

            interpolateTwoPointsGeneric(inIndexFloor, inIndexCeil, maxIndexJ, resolutionRatioDouble, hf, ii, outputVec); 
        }
        else //interpolate
        {
            interpolateTwoPointsGeneric(inIndexFloor, inIndexCeil, maxIndexJ, resolutionRatioDouble, hf, ii, outputVec); 
        }

        if(ii != lenOut && !extrapolateCenter) //no interpolation, and skips last element
        {
            newIndexK = maxBinIndex;
            outputVec[ii] = hf[newIndexK];
            ii++;
        }
    }  // for loop over binIndicesSize
    return(out);
}


void Dot11Dsp::interpolateTwoPointsExpanded(int inIndexFloor, int inIndexCeil, int startIndexInterpolated, int stopIndexInterpolated, double resolutionRatioDouble, std::vector< std::complex<double> > &hf)
{
    //This method assumes the input array is already expanded and ready to be filled with the newly computed values to be interpolated
    
    int index1Scaled = inIndexFloor *resolutionRatioDouble;
    int index2Scaled = inIndexCeil  *resolutionRatioDouble;
    int deltaIndex = (inIndexCeil-inIndexFloor) *resolutionRatioDouble;

    std::complex<double> cplxAfter1;
    std::complex<double> cplxAfter2;
    cplxAfter1 = hf[index1Scaled]; 
    cplxAfter2 = hf[index2Scaled]; 
    
    double mag1 = std::abs(cplxAfter1);
    double mag2 = std::abs(cplxAfter2);

    double phase1 = std::arg(cplxAfter1);
    double phase2 = std::arg(cplxAfter2);

    if(fabs(phase1-phase2) > M_PI_2)
    {
        if(phase1>phase2)
            phase2+=(M_2_times_PI);
        else
            phase1+=(M_2_times_PI);
    }

    double refp = phase1;
    double refm = mag1;

    double magSlope = (mag2-mag1)/(deltaIndex);
    double phaseSlope = (phase2-phase1)/(deltaIndex);
    
    double deltax = 0;
    double newMag = 0;
    double newPhase = 0;
    for(int j=startIndexInterpolated; j<stopIndexInterpolated; ++j) 
    {
        deltax = 0;
        
        if(j < index1Scaled)                              
        {
            deltax=(double)(j - index1Scaled);
        } 
        else  
        {
            deltax=(double)(j - index2Scaled);
            refp = phase2;
            refm = mag2;
        }

        newMag = (deltax*magSlope) + refm;
        newPhase = (deltax*phaseSlope) + refp;
        
        hf[j].real(newMag * cos(newPhase));
        hf[j].imag(newMag * sin(newPhase));
    }
}


int Dot11Dsp::buildEqualizer()
{
    TimingProfiler runProfiler("buildEqualizer"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    const size_t numEqSeq = m_Params->GetNumEqSequences();
    const size_t eqStartSymbol = m_Params->GetEqSequenceStart();
    const int preHeFftSize = m_Params->GetFftSize();
    const size_t fftSize = m_Params->GetFftSize(eqStartSymbol);
    const double testThreshold = 0.015625/2;

    int lenOut = m_Params->GetFftSize(m_Params->GetDataSymbolStart()); //data
    m_hf.resize(lenOut, std::complex<double>(0.0,0.0));
    
    int tonez = 0;
    size_t sliceStart = m_Params->GetSymbolStartIndex(eqStartSymbol);

    if(m_timeDomain.size()<=static_cast<size_t>(preHeFftSize + sliceStart+(fftSize*numEqSeq)))
    {
        fprintf(stderr, "Error:Dot11Dsp::buildEqualizer()->Not enough samples\n");
        return(-1);
    }

    std::vector< std::complex<double> > msrSlice(fftSize);
    std::vector< std::complex<double> > hf(fftSize,  std::complex<double>(0.0,0.0));
    std::vector< std::complex<double> > mfd(fftSize);
    std::vector< std::complex<double> > rfd(fftSize);
    std::vector< std::complex<double> > seq;
    m_Params->GetEqualizerSequence(seq);

    for(size_t x = 0; x<numEqSeq; x++)
    {
        sliceStart+=(fftSize*x);
        size_t cpBackoffSamples = m_Params->GetSymbolTimeOffsetSamples(eqStartSymbol); /// CP backoff 

        for(size_t i = sliceStart, j = 0; j<fftSize-cpBackoffSamples; j++, i++)
        {
            msrSlice[j] += m_timeDomainCorrected[i];
        }
        for(size_t i = sliceStart-cpBackoffSamples, j = fftSize-cpBackoffSamples; j<fftSize; j++, i++)
        {
            msrSlice[j] += m_timeDomainCorrected[i];
        }
    }
    
    if(numEqSeq>1)
    {
        for(size_t  j = 0; j<fftSize; j++ )
        {
            msrSlice[j]/=numEqSeq;
        }
    }
    m_Fft->ScaledFft(msrSlice, mfd);
    m_Fft->ScaledFft(seq, rfd);

    rfd.resize(fftSize);    
    for(size_t i = 0; i<fftSize; i++)
    {
        if(std::abs(rfd[i]) < testThreshold)
            hf[i] += 0;
        else
        {
            tonez++;
            hf[i]+=rfd[i]/mfd[i];
        }
    }

    // compute IQ errors before frame-type-LTF interpolation
    if(m_Params->GetIsEnabledComputeIqErrorsResult())
        computeIqErrors(rfd, hf);

    ///////// ------ Frame-LTF interpolation -------- //////////////////////////////////////////
    int out = 0;
    int len = fftSize; //frame_LTF
    int resolutionRatio = lenOut/len;//should be 1, 2 or 4

    if(resolutionRatio != 1) //Need to interpolate the channel response because fft sizes are not equal
    {        
        out = equalizerInterpolator(len, lenOut, resolutionRatio, hf);
    }
    else
    {
        m_hf = hf;                      //// ---> OPTIMIZE this.... so we can avoid need for copy
    }

    return(out);
}

void Dot11Dsp::smoothEqualizer()
{
    // Flat moving average algorithm
    const int fftSize = m_Params->GetFftSize(m_Params->GetDataSymbolStart()); //data
    int windowSize = m_Params->GetEqualizerSmoothingWindowSize();

    // ensure odd number of subcarriers
    if(!(windowSize % 2))
        windowSize -= 1;
    // ensure min number of subcarriers (upper limit is restricted by Demod)
    if(windowSize < 3)
        windowSize = 3;
            
    if(windowSize<1)
    {
        windowSize = 13; //default
        printf("WARNING! :: WLAN Demod EQ smoothing -- Window size is 0! Changed window size to default value %i. \n", windowSize);
    }
    const int halfWindowSize = int((windowSize-1)/2);

    //detect occupied subcarriers in EQ (after interpolation in the case of HESU and beyond...)
    //do not use m_Params->GetEqualizerOccupiedSubcarriers() because this returns the original occupied subcarriers before interpolation!!!
    double avgEq = 0;
    std::vector<int> dataIndicesVec;
    std::vector<int> tempEqAbs(m_hf.size());
    for(size_t i=0; i<m_hf.size(); i++){
        tempEqAbs[i] = std::abs(m_hf[i]);
        avgEq += tempEqAbs[i];
    }
    avgEq /= m_hf.size();
    for(size_t i=0; i<m_hf.size(); i++){
        if(tempEqAbs[i] > avgEq){
            dataIndicesVec.push_back(i);
        }
    }

    const int dataIndicesVecSize = dataIndicesVec.size();
    m_smoothedOutput.clear();
    m_smoothedOutput = m_hf;

    int i = 0;
    int bwStart = 0;
    int bwStop = 0;
    int L = 0; //bandwidth segment size
    int localWindowSize = 0;
    int localWindowHalfSize = 0;
    double accumulateWindowValuesI = 0;
    double accumulateWindowValuesQ = 0;
    while(i <= dataIndicesVecSize)
    {
        bwStart = dataIndicesVec[i];
        for(int j = i+1; j<dataIndicesVecSize-1; j++)
        {
            if((dataIndicesVec[j] + 1) != dataIndicesVec[j+1])
            {
                bwStop = dataIndicesVec[j];
                i = j+1;
                break;
            }
            else if(( j == dataIndicesVecSize-2) && ((dataIndicesVec[j] + 1) ==  dataIndicesVec[j+1]))
            {
                bwStop = dataIndicesVec[j];
                i = dataIndicesVecSize+1; //exit while
            }
        }
        L = bwStop-bwStart+1;
        
        if(windowSize > L)
        {
            windowSize = 13; //default
            printf("WARNING! :: WLAN Demod EQ smoothing -- Requested smoother window size exceeds maximum value allowed (%i)! Changed window size to default value %i. \n", L, windowSize);
        }

        localWindowSize = -1;
        localWindowHalfSize = 0;
        for(int z = bwStart; z < bwStop+1; z++)
        {
            //increase localWindowSize until size of W
            if(z < (bwStart + halfWindowSize))
            {
                localWindowSize = localWindowSize + 2; //always odd size s
                accumulateWindowValuesI = 0;
                accumulateWindowValuesQ = 0;
                for(int j = z-localWindowHalfSize; j < z+localWindowHalfSize+1; j++)
                {
                    accumulateWindowValuesI += m_hf[j].real();
                    accumulateWindowValuesQ += m_hf[j].imag();
                }
                m_smoothedOutput[z]   = {accumulateWindowValuesI / localWindowSize, accumulateWindowValuesQ / localWindowSize};
                localWindowHalfSize = localWindowHalfSize + 1;
            }

            //standard moving average (guaranteed to use window size of W)
            else if((z >= (bwStart + halfWindowSize)) && (z <= (bwStop - halfWindowSize)))
            {
                accumulateWindowValuesI = 0;
                accumulateWindowValuesQ = 0;
                for(int j = z-halfWindowSize; j < z+halfWindowSize+1; j++)
                {
                    accumulateWindowValuesI += m_hf[j].real();
                    accumulateWindowValuesQ += m_hf[j].imag();

                }
                m_smoothedOutput[z]   = {accumulateWindowValuesI / windowSize, accumulateWindowValuesQ / windowSize};
            }

            //decrease localWindowSize until size of 1
            else if(z > (bwStop - halfWindowSize))
            {
                localWindowHalfSize = localWindowHalfSize - 1;
                accumulateWindowValuesI = 0;
                accumulateWindowValuesQ = 0;
                for(int j = z-localWindowHalfSize; j < z+localWindowHalfSize+1; j++)
                {
                    accumulateWindowValuesI += m_hf[j].real();
                    accumulateWindowValuesQ += m_hf[j].imag();
                }
                m_smoothedOutput[z]   = {accumulateWindowValuesI / localWindowSize, accumulateWindowValuesQ / localWindowSize};
                
                localWindowSize = localWindowSize - 2; //always odd size 
            }
        } // for loop over [bwStart, bwStop]
    } // while
    for (int ii=0; ii<fftSize; ii++)
    {
        m_hf[ii] = m_smoothedOutput[ii];
    }
}// equalizerSmoother


void Dot11Dsp::cfoEstimation2() 
{
    //Carrier frequency error estimation
    double ferr = 0;
    std::vector< std::complex<double> > ltfCdiv(m_Params->GetFftSize());
    std::vector< std::complex<double> > syncArray(m_Params->GetFftSize());
    std::vector< std::complex<double> > searchArray(m_Params->GetFftSize());
    std::vector<double> phases;
    for(size_t i = m_syncIdx, j = 0; j<m_Params->GetFftSize(); j++, i++)
    {
        std::complex<double>  acc = 0.0;
        double  norm = 0.0;
        for(size_t x=0; x<1; x++)
        {
            syncArray[x] = m_timeDomain[(i+x)];
            searchArray[x] = std::conj(m_timeDomain[(i+m_Params->GetFftSize()+x)] ) ;

            acc+=(syncArray[x]*searchArray[x]);
            norm+=(std::abs(searchArray[x])*std::abs(searchArray[x]));  //power

        }

        norm/=m_Params->GetFftSize();
        acc/=(m_Params->GetFftSize());

        acc/=norm;

        double phz = std::arg(acc);

        while(std::abs(phz) > M_PI/2)
        {
            if(phz> 0.0)
                phz-=M_PI;
            else
                phz+=M_PI;
        }
        if(phz!=0.0)
        {
            if(phases.size())
            {
                if(std::abs(phz-phases[phases.size()-1]) > M_PI/2)
                {
                    if(phz-phases[phases.size()-1] > 0.0)
                        phz-=M_PI;
                    else
                        phz+=M_PI;
                }
            }
            phases.push_back(phz);
        }
    }

    m_math->PhaseUnwrapRad(phases, M_PI/2, phases);

    double phaseav = 0.0;
    double weight =0.0;
    for(size_t i = 0; i<phases.size(); i++)
    {
        phaseav+=(phases[i]);
        weight+=(1);
    }
    phaseav/=weight;

    ferr = phaseav/((1.0/m_Params->GetSampleRate())*m_Params->GetFftSize());
    ferr/=(2.0*M_PI);

    m_freqError = -ferr;
    m_math->FrequencyCorrection(m_timeDomainCorrected, m_Params->GetSampleRate(), -ferr);
}


void Dot11Dsp::coarseCfoEstimation(){
    TimingProfiler runProfiler("CfoCoarse"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);
    //FAST IMPLEMENTATION without arrays
    const int sliceStart = m_Params->GetSymbolStartIndex(0);
    const int fftSize = m_Params->GetFftSize();
    const double lstfSegmentDuration = m_Params->GetPreHeDataDuration()/4.0; //cp duration
    const int lstfSegmentSize = fftSize/4;
    const double tempValue = lstfSegmentDuration * M_2_times_PI;
    std::complex<double> tempCplx;
    double freqAvg = 0.0;
    //we use 8 segments of LSTF (we assume the first and last could be corrupted), resulting in 7 overlapping segments
    int numSamples = lstfSegmentSize*7;
    for(int i = sliceStart, j = 0; j<numSamples; j++, i++){
        tempCplx = m_timeDomain[i] * std::conj(m_timeDomain[i+sliceStart]);
        freqAvg += std::arg(tempCplx) ;
    }
    freqAvg/=(numSamples * tempValue);
    m_coarseFreqError = -freqAvg;

    if(m_Params->GetDebugLevel() == DUMP_FILES){
        printf("Dot11Dsp::coarseCfoEstimation() freqAvg %f \n", m_coarseFreqError);

        //DEBUG version using arrays
        const int sliceStart = m_Params->GetSymbolStartIndex(0);
        const double lstfSegmentDuration = m_Params->GetPreHeDataDuration()/4.0;
        const double tempValue = lstfSegmentDuration * M_2_times_PI;
        std::vector<double> magArray(fftSize+fftSize-sliceStart);
        std::vector<double> phaseArray(fftSize+fftSize-sliceStart);
        std::vector<double> cfoArray(fftSize+fftSize-sliceStart);
        std::complex<double> tempCplx;
        for(int i = sliceStart, j = 0; j<fftSize+fftSize-sliceStart; j++, i++){
            tempCplx = m_timeDomain[i] * std::conj(m_timeDomain[i+sliceStart]);
            magArray[j] = std::abs(tempCplx);
            phaseArray[j] = std::arg(tempCplx);
            cfoArray[j] = phaseArray[j] /(tempValue);

        }
        saveRealDoubleArray("/tmp/coarseCfo_magArray.txt", magArray);
        saveRealDoubleArray("/tmp/coarseCfo_phaseArray.txt", phaseArray);
        saveRealDoubleArray("/tmp/coarseCfo_cfoArray.txt", cfoArray);
    }
}// cfoEstimation2()

void Dot11Dsp::fineCfoEstimationAndCorrection(){
    TimingProfiler runProfiler("CfoFine"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);
    const int fftSize = m_Params->GetFftSize();

    std::vector< std::complex<double> > tempLltfOriginal = m_timeDomain; //TODO OPTIMIZE THIS CORRECTION PROCEDURE
    std::vector< std::complex<double> > tempLltf(fftSize+fftSize);
    m_math->FrequencyCorrectionOutOfPlace(m_timeDomain, tempLltfOriginal, m_Params->GetSampleRate(), m_coarseFreqError); //TODO OPTIMIZE THIS CORRECTION PROCEDURE
    for(int i = m_syncIdx, j = 0; j<fftSize+fftSize; j++, i++)
        tempLltf[j] = tempLltfOriginal[i];

    //Carrier frequency error estimation
    const double preHeDataDuration = m_Params->GetPreHeDataDuration();
    const double tempVar = preHeDataDuration * M_2_times_PI;
    double ferr = 0;
    double mag = 0.0;
    int counter = 0;
    std::complex<double> tempCplx;
    for(int j = 0; j<fftSize; j++)
    {
        tempCplx = tempLltf[j] * std::conj(tempLltf[j+fftSize]);
        mag = (std::abs(tempLltf[j]) + std::abs(tempLltf[j+fftSize]))/2.0; //not sure if we need to use this
        if(mag > m_frameCorrelationPower/12){
            ferr+=(std::arg(tempCplx)/ tempVar);
            counter++;
        }
    }
    if(counter > 0){
        ferr/=(double)counter;
    }
    m_freqError = -ferr +m_coarseFreqError;

    if(m_Params->GetDebugLevel() == DUMP_FILES){
        printf("Dot11Dsp::fineCfoEstimation() FINE ferr %f TOTAL %f \n", -ferr, m_freqError);
    }

    //Test CFO sign (check residual CFO before full correction)
    //First hypothesis is that the CFO is the same as the coarse CFO
    const double originalMaxCorrVal = m_maxCorrelationVal;
    double firstCfo = m_freqError;
    tempLltfOriginal.clear();
    tempLltfOriginal = m_timeDomain;                                                                                //TODO OPTIMIZE THIS CORRECTION PROCEDURE
    m_math->FrequencyCorrectionOutOfPlace(m_timeDomain, tempLltfOriginal, m_Params->GetSampleRate(), firstCfo);//TODO OPTIMIZE THIS CORRECTION PROCEDURE
    
    fineSync(tempLltfOriginal);
    double firstCfoSyncIdx = m_syncIdx;
    double firstMaxCorrVal = m_maxCorrelationVal;

    //Second hypothesis is that the CFO is the wrapped value
    double secondCfo = 0;
    if(m_freqError > 0)
        secondCfo = firstCfo - m_Params->GetDeltaFPreHe();
    else
        secondCfo = firstCfo + m_Params->GetDeltaFPreHe();
    tempLltfOriginal.clear();
    tempLltfOriginal = m_timeDomain;                                                                                //TODO OPTIMIZE THIS CORRECTION PROCEDURE
    m_math->FrequencyCorrectionOutOfPlace(m_timeDomain, tempLltfOriginal, m_Params->GetSampleRate(), secondCfo);//TODO OPTIMIZE THIS CORRECTION PROCEDURE
    
    fineSync(tempLltfOriginal);
    double secondCfoSyncIdx = m_syncIdx;
    double secondMaxCorrVal = m_maxCorrelationVal;

    if(m_Params->GetDebugLevel() == DUMP_FILES)
        printf("    Dot11Dsp::fineCfoEstimation() firstCfoValue %f firstCfoSyncIdx %f secondCfoValue %f secondCfoSyncIdx %f \n", firstCfo, firstCfoSyncIdx, secondCfo, secondCfoSyncIdx);
    
    //Choose the best hypothesis
    m_maxCorrelationVal = originalMaxCorrVal;
    if(secondMaxCorrVal > firstMaxCorrVal){
        m_syncIdx = secondCfoSyncIdx;
        m_freqError = secondCfo;
    }else{
        m_syncIdx = firstCfoSyncIdx;
        m_freqError = firstCfo;
    }
    
    if(m_Params->GetDebugLevel() == DUMP_FILES)
        printf("    Dot11Dsp::fineCfoEstimation() USING ... m_syncIdx %i m_freqError %f \n", m_syncIdx, m_freqError);

    //full CFO correction
    m_math->FrequencyCorrectionOutOfPlace(m_timeDomain, m_timeDomainCorrected, m_Params->GetSampleRate(), m_freqError);
}// fineCfoEstimationAndCorrection()

void Dot11Dsp::cfoEstimation()
{
    TimingProfiler runProfiler("cfoEstimation"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    //Carrier frequency error estimation
    const double preHeDataDuration = m_Params->GetPreHeDataDuration();
    const double tempVar = preHeDataDuration * M_2_times_PI;
    double ferr = 0;
    double mag = 0.0;
    int fftSize = m_Params->GetFftSize();
    std::vector< std::complex<double> > ltfCdiv(fftSize);
    int counter = 0;
    for(int i = m_syncIdx, j = 0; j<fftSize; j++, i++)
    {
        // printf("Dot11Dsp::cfoEstimation() m_syncIdx %i i %i j %i fftSize %i i+fftSize %i tempVar %f m_timeDomain[i].real() %f m_timeDomain[i].imag() %f m_timeDomain[i+fftSize].real() %f m_timeDomain[i+fftSize].imag() %f \n", m_syncIdx, i, j, fftSize, i+fftSize, tempVar, m_timeDomain[i].real(), m_timeDomain[i].imag(), m_timeDomain[i+fftSize].real(), m_timeDomain[i+fftSize].imag());
        ltfCdiv[j] = (m_timeDomain[i]+1e-20) /(m_timeDomain[i+fftSize] + 1e-20);
        mag = (std::abs(m_timeDomain[i]) + std::abs(m_timeDomain[i+fftSize]))/2.0;

        if(mag > m_frameCorrelationPower/12)
        {
            ferr+=(std::arg(ltfCdiv[j])/ tempVar);
            counter++;
        }
    }

    if(counter > 0){
        ferr/=(double)counter;
    }
    m_freqError = -ferr;

    //Test CFO sign (check residual CFO before full correction)
    size_t symbolSize = m_Params->GetNumSamplesPerSymbol();
    size_t arraySize = symbolSize+symbolSize+symbolSize+1+ m_frameStartIdx; //min array size used by fineSync()
    std::vector< std::complex<double> > tempLltfOriginal(arraySize);
    std::vector< std::complex<double> > tempArrayCorrected(arraySize);
    for(size_t i = 0; i<arraySize; i++)
        tempLltfOriginal[i] = m_timeDomain[i]; /////OPTIMIZE THIS COPY

    //First hypothesis: the CFO is the same as the coarse CFO
    const double originalMaxCorrVal = m_maxCorrelationVal;
    double firstCfo = m_freqError;
    m_math->FrequencyCorrectionOutOfPlace(tempLltfOriginal, tempArrayCorrected, m_Params->GetSampleRate(), firstCfo);//TODO OPTIMIZE THIS CORRECTION PROCEDURE
    fineSync(tempArrayCorrected);
    double firstCfoSyncIdx = m_syncIdx;
    double firstMaxCorrVal = m_maxCorrelationVal;
    
    //Second hypothesis: the CFO is the wrapped value
    double secondCfo = 0;
    if(m_freqError > 0)
        secondCfo = firstCfo - m_Params->GetDeltaFPreHe();
    else
        secondCfo = firstCfo + m_Params->GetDeltaFPreHe();
    m_math->FrequencyCorrectionOutOfPlace(tempLltfOriginal, tempArrayCorrected, m_Params->GetSampleRate(), secondCfo);//TODO OPTIMIZE THIS CORRECTION PROCEDURE
    fineSync(tempArrayCorrected);
    double secondCfoSyncIdx = m_syncIdx;
    double secondMaxCorrVal = m_maxCorrelationVal;

    if(m_Params->GetDebugLevel() == DUMP_FILES)
        printf("    Dot11Dsp::fineCfoEstimation() firstCfoValue %f firstCfoSyncIdx %f secondCfoValue %f secondCfoSyncIdx %f \n", firstCfo, firstCfoSyncIdx, secondCfo, secondCfoSyncIdx);
    
    //Choose the best hypothesis
    m_maxCorrelationVal = originalMaxCorrVal;
    if(secondMaxCorrVal > firstMaxCorrVal){
        m_syncIdx = secondCfoSyncIdx;
        m_freqError = secondCfo;
    }else{
        m_syncIdx = firstCfoSyncIdx;
        m_freqError = firstCfo;
    }
    
    if(m_Params->GetDebugLevel() == DUMP_FILES)
        printf("    Dot11Dsp::fineCfoEstimation() USING ... m_syncIdx %i m_freqError %f \n", m_syncIdx, m_freqError);

    m_math->FrequencyCorrectionOutOfPlace(m_timeDomain, m_timeDomainCorrected, m_Params->GetSampleRate(), m_freqError);
}// cfoEstimation()

void Dot11Dsp::fineSync(const std::vector< std::complex<double> > &cplxInputArray)
{
    //finds the first sample of L-LTF 
    TimingProfiler runProfiler("fineSync"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    std::vector< std::complex<double> > longTraining;

    m_Params->GetSyncSequence(longTraining);

    size_t symbolSize = m_Params->GetNumSamplesPerSymbol();

    if(cplxInputArray.size() <= (symbolSize+symbolSize+symbolSize+ m_frameStartIdx))
    {
        fprintf(stderr, "ERROR: Dot11Dsp::fineSync()->time domain not large enough\n");
        m_syncIdx = 0;
        return;
    }

    std::vector< std::complex<double> > slice(symbolSize+symbolSize+symbolSize);
    for(size_t i = 0; i<(symbolSize+symbolSize+symbolSize) && i<cplxInputArray.size()-1; i++)
    {
        slice[i] = cplxInputArray[i+m_frameStartIdx];
    }
    
    std::vector<double> correl;
    m_math->Correlate(longTraining, slice, correl);  ////////////// <<<<---------- OPTIMIZE this (create correlation funciton that correlates and searches for max aka syncLoc on-the-fly so we can get rid of the copy above!!!!)
    int syncLoc = 0;
    double maxval = 0;
    for(size_t i = 0; i<correl.size(); i++)
    {
        if(correl[i]>maxval)
        {
            syncLoc = i;
            maxval = correl[i];
        }
    }
    m_syncIdx = syncLoc + m_frameStartIdx - m_Params->GetSymbolTimeOffsetSamples();   
    if(m_syncIdx<0)
        m_syncIdx = 0; 

    m_maxCorrelationVal = maxval;

    if(m_Params->GetDebugLevel() == DUMP_FILES){
        printf("Dot11Dsp::fineSync() m_maxCorrelationVal %f syncLoc %i m_frameStartIdx %i m_syncIdx %i \n", m_maxCorrelationVal, syncLoc, m_frameStartIdx, m_syncIdx);
        saveRealDoubleArray("/tmp/correl.txt", correl);
    }

}// fineSync()

void Dot11Dsp::fineSyncWithCoarseCfoCorrection(const std::vector< std::complex<double> > &cplxInputArray)
{
    //finds the first sample of L-LTF 
    TimingProfiler runProfiler("fineSyncWithCoarseCfoCorrection"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    std::vector< std::complex<double> > longTraining;

    m_Params->GetSyncSequence(longTraining);

    size_t symbolSize = m_Params->GetNumSamplesPerSymbol();

    if(cplxInputArray.size() <= (symbolSize+symbolSize+symbolSize+ m_frameStartIdx))
    {
        fprintf(stderr, "ERROR: Dot11Dsp::fineSyncWithCoarseCfoCorrection()->time domain not large enough\n");
        m_syncIdx = 0;
        return;
    }

    std::vector< std::complex<double> > slice(symbolSize+symbolSize+symbolSize);
    for(size_t i = 0; i<(symbolSize+symbolSize+symbolSize) && i<cplxInputArray.size()-1; i++)
    {
        slice[i] = cplxInputArray[i+m_frameStartIdx];
    }

    //Coarse CFO correction
    m_math->FrequencyCorrection(slice, m_Params->GetSampleRate(), m_coarseFreqError);
    
    std::vector<double> correl;
    m_math->Correlate(longTraining, slice, correl);  ////////////// <<<<---------- OPTIMIZE this (create correlation funciton that correlates and searches for max aka syncLoc on-the-fly so we can get rid of the copy above!!!!)
    int syncLoc = 0;
    double maxval = 0;
    for(size_t i = 0; i<correl.size(); i++)
    {
        if(correl[i]>maxval)
        {
            syncLoc = i;
            maxval = correl[i];
        }
    }
    m_syncIdx = syncLoc + m_frameStartIdx - m_Params->GetSymbolTimeOffsetSamples();   
    if(m_syncIdx<0)
        m_syncIdx = 0; 

    if(m_Params->GetDebugLevel() == DUMP_FILES){
        printf("Dot11Dsp::fineSyncWithCoarseCfoCorrection() syncLoc %i m_frameStartIdx %i m_syncIdx %i \n", syncLoc, m_frameStartIdx, m_syncIdx);
        saveRealDoubleArray("/tmp/coarseCfoCorrel.txt", correl);
    }

}// fineSyncWithCoarseCfoCorrection()

void Dot11Dsp::detectFrameStart()
{
    TimingProfiler runProfiler("detectFrameStart"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    unsigned sizez = m_timeDomain.size();
    double samplePeriod = 1/m_sampleRate;
    double stfRepPeriod =m_Params->GetLegacyStfSequenceDuration()/10;
    size_t stfDelaySamples = round(stfRepPeriod/samplePeriod);
    double expoCorrelator = 0.0;
    double expoPower = 0.0;
    size_t expoLimit = round(1.0e-6/(samplePeriod));
    unsigned expoCount = 0;
    double normalizedValue = 0;
    size_t count = 0;
    int ok = 0;
    int frameStart = 0;
    double avgCorrel = 0;
    double tempAbsVar = 0.0;

    for(size_t i = m_burstStartIdx+ expoLimit*2+stfDelaySamples; i<sizez-stfDelaySamples; i++)
    {
        if(expoCount<expoLimit)
            expoCount++;

        expoCorrelator =0.0;
        expoPower = 0.0;
        for(int j=expoLimit; j>=0; j--)
        {
            expoCorrelator+=std::abs(m_timeDomain[i-j]*std::conj(m_timeDomain[i-stfDelaySamples-j]));
            tempAbsVar = std::abs(m_timeDomain[i-j]);
            expoPower+= tempAbsVar * tempAbsVar;
        }
        expoCorrelator/=expoLimit;
        expoPower/=expoLimit;

        normalizedValue =expoCorrelator/expoPower ;

        if(normalizedValue > 0.80)
        {
            count++;
            avgCorrel+=normalizedValue;
        }
        else
            count = 0;

        if(count> stfDelaySamples/4 && ok == 0)
        {
            ok = 1;
            frameStart = (i-count - expoLimit*2 ) ;
        }

        if(frameStart)
        {
            avgCorrel/=count;
            if(avgCorrel>1.0)
                avgCorrel = 1;
            break;
        }
    }

    m_frameStartIdx = frameStart;
    m_frameCorrelationPct = avgCorrel;
    m_frameCorrelationPower = expoPower;

}

void Dot11Dsp::detectBurstStart()
{
    TimingProfiler pprof("detectBurstStart"+m_Params->GetUniqueCalcId(), m_profilerDuration, m_tagsVec);

    m_burstStartIdx = 0;
    m_burstStopIdx = 0;


    //Look for an edge!
    unsigned inArraySize = m_timeDomain.size()*2;
    unsigned szReal = inArraySize/2;
    double symbolPeriodSeconds = 4e-6;
    double sampleInterval = 1.0/m_sampleRate;
    int OSR = (int)round(symbolPeriodSeconds/(sampleInterval));
    int windowWidth = OSR;
    double preWindowValue = 0.0;
    double postWindowValue = 0.0;
    double analysisFs =  m_Params->GetBaseSampleRate();
    double deciRatio = floor(m_sampleRate/analysisFs);
    unsigned decimate;
    if(deciRatio < 1)
        decimate = 1;
    else
        decimate = (unsigned) deciRatio;

    unsigned szDeciReal = szReal/decimate;
    windowWidth /=decimate;

    double threshold = 15.0;
    double thresholdNeg = -15.0;
    bool burstStartOk = false;
    bool burstStopOk = false;
    double deltaLog;

    std::vector<int> startIndices;
    std::vector<int> stopIndices;
    std::vector<double> envelope(szDeciReal, 0.0);
    std::vector<double> envelopeFilt(szDeciReal, 0.0);
    std::vector<double> prewindow(szDeciReal), postwindow(szDeciReal), diffwindow(szDeciReal);
    std::vector<double> prewindowSave(szDeciReal), postwindowSave(szDeciReal), diffwindowSave(szDeciReal);
    std::vector<double> thresholdval;
    std::vector<double> thresholdvalNeg;
    std::vector<double> thresholdvalPos;

    int i = 0;
    int j = 0;
    int k = 0;
    int startIdx = 0;
    double peppos = 0.0;
    double pepneg = 0.0;

    for(std::vector<double>::iterator it = envelope.begin(); it!=envelope.end(); ++it)
    {
        *(it) = std::norm(m_timeDomain[k]);

        if(i>=(windowWidth+windowWidth))                                                                   
        {
            if(j ==0  )                                                                                                 
            {
                preWindowValue = std::accumulate(it-windowWidth-windowWidth, it-windowWidth, 0.0) ;
                postWindowValue = std::accumulate(it-windowWidth, it, 0.0);
            } else
            {
                preWindowValue+=(*(it-windowWidth-1));
                postWindowValue+=(*(it-1));

            }
            diffwindow[j] = postWindowValue-preWindowValue;
            prewindow[j] = preWindowValue;
            postwindow[j] = postWindowValue;

            if( fabs(diffwindow[j])> peppos)
            {
                if(diffwindow[j]<0)
                {
                    peppos = -diffwindow[j] ;
                    pepneg = diffwindow[j];

                } else
                {
                    peppos = diffwindow[j] ;
                    pepneg = -diffwindow[j];
                }
            }

            postWindowValue-=(*(it-windowWidth));
            preWindowValue-=(*(it-windowWidth-windowWidth));
            j++;
        }
        i++;
        k+=decimate;
    }

    i = 0;
    j=0;
    threshold = peppos*0.75;
    thresholdNeg = pepneg*0.75;
    std::vector<double>::iterator itsave;
    double accumulate = 0;
    double sumPower = 0.0;

    for(std::vector<double>::iterator it = envelope.begin(); it!=envelope.end(); ++it)
    {
        if(i>=(windowWidth+windowWidth))
        {
            preWindowValue = prewindow[j];
            postWindowValue = postwindow[j];
            deltaLog = diffwindow[j];

            thresholdval.push_back((threshold));

            if(deltaLog < thresholdNeg)
            {
                thresholdvalNeg.push_back(-0.25);
                thresholdvalPos.push_back(0);

            } else{
                thresholdvalNeg.push_back(0);
                thresholdvalPos.push_back(-0.25);
            }

            //Burst Start
            if(deltaLog > threshold && !burstStopOk && !burstStartOk && deltaLog > preWindowValue ) //PVRF
            {
                accumulate = 0;
                for(int x = thresholdvalNeg.size()-1,  y = 0; y<16 && x>0; y++, x--)                
                    accumulate+=thresholdvalNeg[x];
                if(accumulate == 0.0)
                {
                    burstStartOk = true;

                    startIdx = j+windowWidth + windowWidth/2;
                    //Compute envelope power going forward from startIdx and for a period of one half the window width
                    sumPower = 0.0;
                    for(int j = startIdx; j>startIdx-windowWidth/2; j--)
                    {
                        sumPower+=envelope[j];
                    }
                    sumPower/=windowWidth/2;

                    //Now see where the power drops 6dB from the above calculated envelope power
                    for(int j = startIdx; j>startIdx-windowWidth*2; j--)
                    {
                        if(envelope[j]<(sumPower/8))     //search back for the point where the power drops 6dB. This is the burst start point
                        {
                            startIdx = j;
                            itsave = it;
                            break;
                        }
                    }

                    threshold = pepneg*0.75;
                }
            }
            
            if(burstStartOk)
                break;
            j++;
        }
        if(burstStartOk)
                break;
        i++;
    }

    m_burstStartIdx=startIdx*decimate;

    // //Find STOP starting from m_burstStartIdx ///// [TO DO .... complete this work for Burst Detection later, after we get HESU working...]
    // i = newI;
    // j = newJ;
    // printf("STOP.... i %i j %i \n", i, j);
    // for(std::vector<double>::iterator it = itsave; it!=envelope.end(); ++it)
    // {

    //     if(i>=(windowWidth+windowWidth))
    //     {

    //         preWindowValue = prewindow[j];
    //         postWindowValue = postwindow[j];
    //         deltaLog = diffwindow[j];

    //         thresholdval.push_back((threshold));

    //         if(deltaLog < thresholdNeg)
    //         {
    //             thresholdvalPos.push_back(0);

    //         } else{
    //             thresholdvalPos.push_back(-0.25);
    //         }

    //         //Burst Stop
    //         if(!burstStopOk) 
    //         {
    //             thresholdNeg = (pepneg*0.75) + 1;

    //             printf("Loking for STOP deltaLog %f thresholdNeg %f \n", deltaLog, thresholdNeg);
    //             if(deltaLog < thresholdNeg)
    //             {
    //             double accumulate = 0.0;
    //             for(int x = thresholdvalPos.size()-1,  y = 0; y<16 && x>0; y++, x--)
    //                 accumulate+=thresholdvalPos[x];

    //             printf("deltaLog < thresholdNeg accumulate %f cadidate idx %i \n", accumulate, (j+windowWidth + windowWidth/2)*decimate);

    //             if(accumulate == 0.0)
    //             {
    //                 burstStopOk = true;
    //                 stopIdx = j+windowWidth + windowWidth/2;
    //                 //Compute envelope power going forward from startIdx and for a period of one half the window width
    //                 double sumPower = 0.0;
    //                 for(int j = stopIdx; j>stopIdx-windowWidth/2; j--)
    //                 {
    //                     sumPower+=envelope[j];
    //                 }
    //                 sumPower/=windowWidth/2;
    //                 //Now see where the power drops 6dB from the above calculated envelope power
    //                 for(int j = stopIdx; j>stopIdx-windowWidth*2; j--)
    //                 {
    //                     if(envelope[j]>(sumPower/8))     //search back for the point where the power drops 6dB. This is the burst start point
    //                     {
    //                         printf("STOP OK!\n");
    //                         stopIdx = j;
    //                         break;
    //                     }
    //                 }
    //             }

    //             }
    //         }
    //         if(burstStopOk)
    //             break;
    //         j++;
    //     }
    //     if(burstStopOk)
    //             break;
    //     i++;
    // }
    // if(stopIdx < 1)
    //     m_burstStopIdx = szReal;
    // else
    //     m_burstStopIdx=stopIdx*decimate;
    // printf("Start Idx = %i decimate %u  -- m_burstStartIdx %i stopIdx*decimate %i \n", startIdx, decimate, m_burstStartIdx, m_burstStopIdx);
    // printf("sizez, %u inArraySize, %u szReal, %u szCplx %u\n", sizez, inArraySize, szReal, szCplx);

} //Dot11Dsp::detectBurstStart()

void Dot11Dsp::CopyEvmVsSymbol(double *outputArray, int arraySize)
{
    int copySize = GetNumSymbolsData();
    
    if(copySize>arraySize)
    {
        fprintf(stderr, "Dot11Dsp::CopyEvmVsSymbol->outputArray size is too small. Will only copy a subset of the data\n");
        copySize= arraySize;
    }
    
    if(outputArray && copySize>0)
    {
        for(int i = 0; i<copySize; i++)
            outputArray[i] = sqrt(m_dataEvmVsSymbol[i])*100;
        
    } else
        fprintf(stderr, "Dot11Dsp::CopyEvmVsSymbol->outputArray is NULL?\n");
}

size_t Dot11Dsp::GetConstellationSize()
{
    return(m_constellation.size()+m_constellation.size());
}

void Dot11Dsp::CopyConstellationMsr(double *outputArray, int arraySize)
{
    int copySize = m_constellation.size();
    
    if(copySize+copySize>arraySize)
    {
        fprintf(stderr, "Dot11Dsp::CopyEvmVsSymbol->outputArray size is too small. Will only copy a subset of the data\n");
        copySize= arraySize;
    }
    
    if(outputArray && copySize>0)
    {
        for(int i = 0; i<copySize; i++)
        {
            outputArray[i+i] = m_constellation[i].real();
            outputArray[i+i+1] = m_constellation[i].imag();
        }
    } else
        fprintf(stderr, "Dot11Dsp::CopyEvmVsSymbol->outputArray array is NULL?\n");
}

void Dot11Dsp::CopyConstellationRef(double *outputArray, int arraySize)
{
    int copySize = m_constellation.size();
    
    if(copySize+copySize>arraySize)
    {
        fprintf(stderr, "Dot11Dsp::CopyEvmVsSymbol->outputArray size is too small. Will only copy a subset of the data\n");
        copySize= arraySize;
    }
    
    if(outputArray && copySize>0)
    {
        for(int i = 0; i<copySize; i++)
        {
            outputArray[i+i] = m_constellationIdeal[i].real();
            outputArray[i+i+1] = m_constellationIdeal[i].imag();
        }
    } else
        fprintf(stderr, "Dot11Dsp::CopyEvmVsSymbol->evmVsSymbolArray is NULL?\n");
}

void Dot11Dsp::CopyPilotMagVsSymbol(double *outputArray, int arraySize)
{
    int copySize = GetNumSymbolsData();
    
    if(copySize>arraySize)
    {
        fprintf(stderr, "Dot11Dsp::CopyPilotMagVsSymbol->outputArray size is too small. Will only copy a subset of the data\n");
        copySize = arraySize;
    }
    
    if(outputArray && copySize>0)
    {
        for(int i = 0; i<copySize; i++)
            outputArray[i] = m_dataSymbolPilotMag[i];
        
    } else
        fprintf(stderr, "Dot11Dsp::CopyPilotMagVsSymbol->outputArray is NULL?\n");
}

void Dot11Dsp::CopyPilotPhaseVsSymbol(double *outputArray, int arraySize)
{
    int copySize = GetNumSymbolsData();
    
    if(copySize>arraySize)
    {
        fprintf(stderr, "Dot11Dsp::CopyPilotPhaseVsSymbol->outputArray size is too small. Will only copy a subset of the data\n");
        copySize = arraySize;
    }
    
    if(outputArray && copySize>0)
    {
        for(int i = 0; i<copySize; i++)
            outputArray[i] = m_dataSymbolPilotPhase[i];
        
    } else
        fprintf(stderr, "Dot11Dsp::CopyPilotPhaseVsSymbol->outputArray is NULL?\n");
}

size_t Dot11Dsp::GetNumTones()
{
    return(m_Params->GetHighestSubcarrierIndex()+m_Params->GetHighestSubcarrierIndex());
}

void Dot11Dsp::CopyChannelMagResponse(double *outputArray, const int &arraySize)
{
    int copySize = GetNumTones();

    std::vector<double> eqMagLog = GetEqualizerMagLog();

    if(copySize>arraySize)
    {
        fprintf(stderr, "Dot11axDemodulator::CopyChannelResponseCplx->outputArray size is too small. Will only copy a subset of the data\n");
        copySize = arraySize;
    }

    if(outputArray && eqMagLog.size())
    {
        for(int i =0; i<copySize; i++)
        {
            outputArray[i] = eqMagLog[i];
        }
    } else
        fprintf(stderr, "Dot11axDemodulator::CopyChannelResponseCplx->chanResponseArray is NULL?\n");
}

void Dot11Dsp::CopyFrameSpectrum(double *outputArray, const int &arraySize) 
{
    int copySize = GetFrameSpectrumFftSize();

    if(copySize>arraySize)
    {
        fprintf(stderr, "Dot11axDemodulator::CopyChannelPhaseResponse->outputArray size is too small. Will only copy a subset of the data\n");
        copySize = arraySize;
    }

    if(outputArray && m_frameSpectrum.size())
    {
        for(int i =0; i<copySize; i++)
        {
            outputArray[i] = m_frameSpectrum[i];
        }
    } else
        fprintf(stderr, "Dot11axDemodulator::CopyChannelPhaseResponse->chanResponseArray is NULL?\n");
}


void Dot11Dsp::ClearTimingInfo()
{
    m_profilerDuration.clear();
    m_tagsVec.clear();
}
void Dot11Dsp::PrintTimingInfo()
{
    double duration = 0;
    for(auto &tag : m_tagsVec){
        duration =  static_cast<double>((std::chrono::duration_cast<std::chrono::microseconds>(m_profilerDuration.lower_bound(tag)->second).count()))/1000.0;
        std::cout<<"*******************"<<m_profilerDuration.lower_bound(tag)->first<< " => "<<duration<<"ms"<<std::endl;
    }
}

void Dot11Dsp::CarrierRotation(std::vector< std::complex<double> > &cplx, const double &phasedeg)
{
    double phaserad = (M_PI/180.0)* phasedeg;

    std::complex<double> temp;
    for(std::vector< std::complex<double> >::iterator it = cplx.begin(); it!=cplx.end(); it++)
    {
        temp = *it;
        *it = std::complex<double>(std::real(temp)*cos(phaserad) - std::imag(temp)*sin(phaserad), std::real(temp)*sin(phaserad)+std::imag(temp)*cos(phaserad));

    }
}
void Dot11Dsp::CarrierRotation(double *cplx, const int nelemcomplex,  const double &phasedeg, const double &magscale)
{
    double phaserad = (M_PI/180.0)* phasedeg;

    double rtemp, imtemp;
    for(int i = 0; i<nelemcomplex; i++)
    {
        rtemp = cplx[i*2];
        imtemp = cplx[i*2 +1];
        cplx[i*2] = ( rtemp*cos(phaserad) - imtemp*sin(phaserad)) * magscale;
        cplx[i*2+1] = (rtemp*sin(phaserad)+imtemp*cos(phaserad))*magscale;
    }
}

}}  //namespaces
