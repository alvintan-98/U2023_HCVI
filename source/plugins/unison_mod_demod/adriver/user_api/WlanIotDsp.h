#pragma once

/////////////////////////////////////////////////////////////////
//WLAN Demodulation for IOT/SOC devices
/////////////////////////////////////////////////////////////////
//Implements blind demodulation and measurement of 802.11 OFDM signals 
//including Legacy, HT-MM, HT-GF, VHT, HE and EHT frame types
/////////////////////////////////////////////////////////////////
//This file is for the implementation of the signal processing required 
//for the measurement
//////////////////////////////////////////////////////////////////

#include <vector>
#include <string>
#include <complex>
#include <chrono>
#include "WlanIotFrameParams.h"

namespace UTL {
    namespace APPS {

class FftInterface;
class Dot11Params;
class Dot11Output;
class GenMath;
class Dot11Settings;

/////////////////////////////////////////////////////////////////////
//Constellation De-mappers
/////////////////////////////////////////////////////////////////////
class SoftDecoder
{
public:
    SoftDecoder() {};
    virtual ~SoftDecoder() {};

    virtual double Decode(std::vector< std::complex<double> > &measured, const std::vector<int> &subcarrierBins, std::vector<std::complex< double> > &ideal, std::vector<double > &evmSpectrum, double scale = 1.0);
    virtual std::complex<double> findNearest(const std::complex<double> &val);
	virtual int GetStates(){return(2);};

    virtual std::complex<double> findNearestFast(const std::complex<double> &val);
    virtual void squareBuilderLoopFast(double start, int nPerAxis, double kmod);

protected:
    virtual void buildValidPoints() = 0;
    std::vector< std::complex<double> > m_ValidPoints;
    virtual void squareBuilderLoop(double start, int nPerAxis, double kmod);

    std::vector< double > m_ValidPointsIonly;
    std::vector< double > m_ValidPointsQonly;
    std::vector< double > m_ValidPointsIonlyQuad1;
    std::vector< double > m_ValidPointsQonlyQuad1;
    std::vector< double > m_ValidPointsIonlyQuad2;
    std::vector< double > m_ValidPointsQonlyQuad2;
    std::vector< double > m_ValidPointsIonlyQuad3;
    std::vector< double > m_ValidPointsQonlyQuad3;
    std::vector< double > m_ValidPointsIonlyQuad4;
    std::vector< double > m_ValidPointsQonlyQuad4;
};

class QAM1024Decoder:public SoftDecoder
{
public:
    QAM1024Decoder();
    virtual ~QAM1024Decoder() {};
    virtual int GetStates(){return(1024);};

    std::complex<double> findNearest(const std::complex<double> &val);
    void squareBuilderLoop(double start, int nPerAxis, double kmod);

protected:
    void buildValidPoints();
};

class QAM256Decoder:public SoftDecoder
{
public:
    QAM256Decoder();
    virtual ~QAM256Decoder() {};
    virtual int GetStates(){return(256);};

    std::complex<double> findNearest(const std::complex<double> &val);
    void squareBuilderLoop(double start, int nPerAxis, double kmod);

protected:
    void buildValidPoints();
};

class QAM64Decoder:public SoftDecoder
{
public:
    QAM64Decoder();
    virtual ~QAM64Decoder() {};
    virtual int GetStates(){return(64);};

    std::complex<double> findNearest(const std::complex<double> &val);
    void squareBuilderLoop(double start, int nPerAxis, double kmod);

protected:
    void buildValidPoints();
};

class QAM16Decoder:public SoftDecoder
{
public:
    QAM16Decoder();
    virtual ~QAM16Decoder() {};
    
    virtual int GetStates(){return(16);};

protected:
    void buildValidPoints();
};

class QAM4Decoder:public SoftDecoder
{
public:
    QAM4Decoder();
    virtual ~QAM4Decoder() {};
    
    virtual int GetStates(){return(4);};

protected:
    void buildValidPoints();
};

class BPSKDecoder:public SoftDecoder
{
public:
    BPSKDecoder();
    virtual ~BPSKDecoder() {};
    
    virtual int GetStates(){return(2);};

protected:
    void buildValidPoints();
};

class QBPSKDecoder:public SoftDecoder
{
public:
    QBPSKDecoder();
    virtual ~QBPSKDecoder() {};

    double Decode(std::vector< std::complex<double> > &measured, const std::vector<int> &subcarrierBins, std::vector<std::complex< double> > &ideal,  std::vector<double > &evmSpectrum, double scale = 1.0);

	virtual int GetStates(){return(4);};
protected:
    void buildValidPoints();
};


class Dot11Dsp {
public:
    Dot11Dsp(FftInterface *fftEngine, Dot11Settings *settings);
    ~Dot11Dsp();

    void SetParameters( Dot11Params *params);
    void SetOutputSampleRate(double outputSampleRate){m_outputSampleRate = outputSampleRate;};

    int SetTimeDomain(const double *cplxTimeDomain, unsigned cplxTimeDomainNelm, double sampleRate);
    int SetTimeDomain(double *cplxTimeDomain, unsigned cplxTimeDomainNelm, double sampleRate);
    int SetTimeDomain(std::vector< std::complex<double> > &timeDomain, double sampleRate);
    int SetTimeDomain(std::vector<double> &iArray, std::vector<double> &qArray, double sampleRate);

    int RunCalc();
    void ResetDemod(bool resetTimeDomain = true);
    void SetDebugFileDump(bool enb){m_FileDump = enb;};
    void EnableIdealBasebandGeneration(bool enb){m_BasebandRegen = enb;};

    void interpolateTwoPoints(int inIndexFloor, int inIndexCeil, int maxIndexJ, double resolutionRatioDouble, std::vector< std::complex<double> > &hf, int &ii);
    int equalizerInterpolator(int len, int lenOut, int resolutionRatio, std::vector< std::complex<double> > &hf);

    void interpolateTwoPointsExpanded(int inIndexFloor, int inIndexCeil, int startIndexInterpolated, int stopIndexInterpolated, double resolutionRatioDouble, std::vector< std::complex<double> > &hf);

    int equalizerInterpolatorGeneric(int len, int lenOut, int resolutionRatio, std::vector<int> &binIndices, std::vector< std::complex<double> > &hf, std::vector< std::complex<double> > &outputVec);
    void interpolateTwoPointsGeneric(int inIndexFloor, int inIndexCeil, int maxIndexJ, double resolutionRatioDouble, std::vector< std::complex<double> > &hf, int &ii, std::vector< std::complex<double> > &outputVec);

    std::vector<double> GetCommonPilotPhases() {return(m_dataSymbolPilotPhase);};
    std::vector<double> GetCommonPilotMag() {return(m_dataSymbolPilotMag);};
    std::vector<double> GetEvmVsSubcarrier();
    std::vector<double> GetEvmVsSymbol();
    std::vector<double> GetEnvelope();
    std::vector<double> GetFrameSpectrum();
    std::vector<double> GetEqualizerMagLog();
    std::vector<double> GetEqualizerPhaseDeg();
    std::vector<double> GetEqualizerMagLog(const std::vector<std::complex<double>> &inputEqVec, bool forPlot = false);
    std::vector<double> GetEqualizerPhaseDeg(const std::vector<std::complex<double>> &inputEqVec, bool forPlot = false);
    std::vector<double> GetEqualizerComplex();
    std::vector< std::vector<double> > GetEvmVsSymbolVsSubcarrier();
    std::vector< std::complex<double> > GetConstellation(bool ideal = false);

    double getDbFromPercentage(double inputPercentage){return(20.0 * log10((inputPercentage + 1e-20)/100.0));};
    double getDb(double inputVal){return(20.0 * log10((inputVal + 1e-20)));};
    double GetEvm() {return(m_combinedEvm);};
    double GetEvmDb() {return(getDbFromPercentage(m_combinedEvm));};
    double GetDataEvm() {return(m_dataEvm1st);};
    double GetPilotEvm() {return(m_pilotEvm1st);};
    double GetDataEvmDb() {return(getDbFromPercentage(m_dataEvm1st));};
    double GetPilotEvmDb() {return(getDbFromPercentage(m_pilotEvm1st));};
    double GetPeakSymbolEvm() {return(m_maxDataSymEvm);};
    double GetPeakSymbolEvmDb() {return(getDbFromPercentage(m_maxDataSymEvm));};
    size_t GetPeakEvmSymbol() {return(m_maxDataSymEvmLoc);};
    double GetMagImbalance() {return(m_magImbalanceLin);};
    double GetMagImbalancedB() {return(getDb(m_magImbalanceLin));};
    double GetQuadratureError() {return(m_quadErrorDeg);};
    double GetIqSkew() {return(m_iqSkewSecs);};
    double GetSymClockError() {return(m_symbolClockErrorPpm);};
    double GetFrequencyError() {return(m_freqError);};
    double GetSyncCorrelation() {return(m_frameCorrelationPct);};
	double GetDcOffsetRatio() {return(10.0*log10(m_dcRatio));};
    double GetChannelPower() {return(m_chanPower);}
    double GetSampleRate() {return(m_Params->GetSampleRate());	};
    double GetEqStartTime() {return(m_eqTimeOffset);}; //time where we have aligned with the sequence used for equalization
    double GetFramePeriod(){return((double)(m_frameStopIdx-m_syncSampleLoc)/m_sampleRate);};
    int GetBurstStart() {return(m_burstStartIdx);};
    int GetBurstStop() {return(m_burstStopIdx);};
    int GetFrameStart() {return(m_syncSampleLoc);}; //m_syncIdx adjusted to the beginning of the burst (also adjusted by GetSymbolTimeOffsetSamples() )
    int GetFrameStop() {return(m_frameStopIdx);};
    int GetFrameDurationSamples(){return(m_frameStopIdx-m_syncSampleLoc);};
    int GetSyncIndex() {return(m_syncIdx);}; //the first sample of L-LTF (minus CP backoff from GetSymbolTimeOffsetSamples() )
    int GetFrameSpectrumFftSize() {return(m_frameSpectrumFftSize);};
    int GetDetectedModMapping() {return(m_lockedDecoderToUse);};
    int GetSymbolTimeOffsetSamplesPreamble(){return( m_Params->GetSymbolTimeOffsetSamples());};
    int GetSymbolTimeOffsetSamplesData(){return( m_Params->GetSymbolTimeOffsetSamples(m_Params->GetDataSymbolStart()));};
    int GetNumSymbolsTotal(){return(m_Params->GetNumPreambleSymbolsFinal()+(int)m_dataSymbolsCorrected.size());};
    int GetNumSymbolsPreamble(){return(m_Params->GetNumPreambleSymbolsFinal());};
    int GetNumSymbolsData(){return((int)m_dataSymbolsCorrected.size());};

    size_t GetConstellationSize();
    size_t GetNumTones();
    void CopyEvmVsSymbol(double *outputArray, int arraySize);
    void CopyConstellationMsr(double *outputArray, int arraySize);
    void CopyConstellationRef(double *outputArray, int arraySize);
    void CopyPilotMagVsSymbol(double *outputArray, int arraySize);
    void CopyPilotPhaseVsSymbol(double *outputArray, int arraySize);
    void CopyChannelMagResponse(double *outputArray, const int &arraySize);
    void CopyFrameSpectrum(double *outputArray, const int &arraySize);

    std::vector<size_t> getOccupiedSubcarriersDcCenteredZeroBasedIndex(size_t symbolIndex);
    void computeIQparameters(std::vector<double> &phaseMask, std::vector<double> &tempPhaseArrayNoRamp, bool magImbalance, std::string fileName="");

    Dot11Params* GetParams() {return(m_Params);};
    
    void SetOffsetStart(double offset){m_offsetStart = offset;};
    void updateSettings(Dot11Settings *settings);
    
    int SaveIdealReference(double sampleRate, std::string &filepath, Dot11Settings *settings);

    void ClearTimingInfo();
    void PrintTimingInfo();

    void computeIqSkewUsingDataSymbols();

    std::vector<std::complex<double> > newFFT(std::vector<std::complex<double> > &input);
    std::vector<std::complex<double> > IFFT(std::vector<std::complex<double> > &input);
    std::vector<double> PowerFFT(std::vector<std::complex<double> > &input);
    double AvgSegment(std::vector<double> &inAry , int indexStart , int indexStop);
    std::vector<double> GetPhaseDifference(std::vector<std::complex<double> > &reference, std::vector<std::complex<double> > &capture);
    void FftShift(std::vector<double> &input);
    void PhaseUnwrapWithLocalAverage(std::vector<double> &phase, int activeHi, int activeLow, bool degrees);
    std::vector<double> GetSpectrumPowerNormalized(std::vector<std::complex<double> > &inputTimeArray);
    void ApplyPhaseCorrection(std::vector<std::complex<double> > &timeDomain, std::vector<double> &phases);
    void Least_squares_fit_weighted(std::vector<double> &y_values, std::vector<double> &x_values, std::vector<double> &weights, double &gain, double &offset);
    std::vector<double> GetBestFitPhaseLine(std::vector<double> &phaseErr, std::vector<double> &powers);
    std::vector<double> CorrelateComplex(std::vector<std::complex<double> > &pattern, std::vector<std::complex<double> > &search);
    double LocateInterpolatedPeak(const std::vector<double> &searchData);
    void FractionalSampleAlignment(double delay, std::vector<std::complex<double> > &input);
    void IntegerSampleAlignment(int delay, std::vector<std::complex<double> > &input);
    void SampleAlignment(double delay, std::vector<std::complex<double> > &input, bool alignFractional);
    void AlignSignalToReference(std::vector<std::complex<double> > &reference, std::vector<std::complex<double> > &signal);
    void scaleToRSS(std::vector<std::complex<double>> &array);
    bool IsPowerOfTwo(unsigned value);
    bool IsGoodFftSize(unsigned fftSize, bool allowSlowFft);
    unsigned findFftSize(unsigned value, bool allowLargerSize, bool allowSlowFft);
    void Least_squares_fit (double *y_values, int *x_values, double * res, unsigned long nelm);
    void correctSkewIQForQuadError(const std::vector<std::complex<double>> &inputArray, const double sampleDuration, const double skewSeconds,
                            int symbolStartIndex,
                            const int numLstfSymbols,
                            const size_t fftSize,
                            const size_t cpBackoffSamples,
                            const int numSamplesPerSymbol,
                            std::vector< std::vector<std::complex<double> > > &lstfCorrectedFreqDomain); //skew back

private:
    int buildEqualizer();
    void detectBurstStart();
    void detectFrameStart();
    void fineSync(const std::vector< std::complex<double> > &cplxInputArray);
    void cfoEstimation();
    void cfoEstimation2();
    void buildDataEqualizer();
    void dumpInputTimeDomain();
    void dumpEqualizer(std::string filename = "");
    void dumpDataEqualizer(std::string filename = "");
    void computeIqErrors(const std::vector<std::complex<double>> &inputVector, const std::vector<std::complex<double>> &eqComplexVec);
    void isolateDataSymbols();
    void isolateSignalFields();
    void buildIdealBaseband();
    void dumpCorrectedSymbols();
    void dumpCorrectedSignalSymbols();
    void buildFrameSpectrum();
    void ComputeTimeDelay();
	void dumpIdealSymbols();
	void dumpIdealSignalSymbols();
    void analyzeSymbols();
    void analyzeSymbolsUser();
    void cfoFineEstimation();
    void dumpEvmSpectrum();
    void writeReport();
    void computeSymClockError();
    void buildConstellation();
    void smoothEqualizer();

    void buildIdealBaseband(double sampleRate, std::string filepath=std::string(), Dot11Settings *settings = nullptr);
	void PackFftBlock(std::vector< std::complex<double> > &inputFdomain, std::vector< std::complex<double> > &outputFdomain);
    void calculateCpe(int symIdx, double &phaseCorrectionDegrees, double &magCorrection);//calculate common pilot error
    void applyPhaseCorrections( std::vector<std::complex<double> > &dataSymbol, double phaseSlope, double phaseOffset);
    
    double EstimateCarrierPhaseFromEq(const std::vector< std::complex<double> > &msrfd, const std::vector< std::complex<double> > &reffd, double sampleRate, double &magScale);
    double calculateSymbolPower(const std::vector<std::complex<double> > &dataSymbol);
    double calculateErrorVectors(std::vector< std::complex<double> > &measured, const std::vector<int> &subcarrierBins, std::vector<std::complex< double> > &ideal,  std::vector<double > &evmSpectrum);

    void CarrierRotation(std::vector< std::complex<double> > &cplx, const double &phasedeg);
    void CarrierRotation(double *cplx, const int nelemcomplex,  const double &phasedeg, const double &magscale);
    void computeIqImbalanceAndQuadErrors();
    bool m_FileDump;
	bool m_debug;
    bool m_BasebandRegen;
    
    void coarseCfoEstimation();
    void fineCfoEstimationAndCorrection();
    void fineSyncWithCoarseCfoCorrection(const std::vector< std::complex<double> > &cplxInputArray);

    DOT11_DEBUGLEVEL m_debugLevel;
    
    int m_syncIdx;
    int m_burstStartIdx;
    int m_burstStopIdx;
    int m_frameStartIdx;
    int m_frameStopIdx;
    int m_lockedDecoderToUse;
    int m_pilotDecoderIndex;
    int m_syncSampleLoc;
    int m_frameSpectrumFftSize;
    size_t m_maxDataSymEvmLoc;
	
    double m_outputSampleRate;
    double m_offsetStart;
    double m_eqTimeOffset;
    double m_frameCorrelationPower;
    double m_frameCorrelationPct;
    double m_fineFreqCorrection;
    double m_freqError;
    double m_coarseFreqError;
    double m_symbolClockErrorPpm;
    double m_quadErrorDeg;
    double m_iqSkewSecs;
    double m_magImbalanceLin;
    double m_dcRatio;
    double m_chanPower;
    double m_NormalizedMagScale; //the scale value that results from the normalize to rss that is performed at the beginning of the analysis
    double m_CarrierPhaseRad;
    double m_dataEvm1st;
    double m_pilotEvm1st;
    double m_sampleRate;
    double m_maxDataSymEvm;
    double m_maxCorrelationVal;

    FftInterface *m_Fft;
    GenMath *m_math;
    Dot11Params *m_Params;
    
    std::vector<int> m_modulationTypesVsSymbol;
    std::vector<double>m_dataEvmVsSymbol;
    std::vector<double> m_evmVsSubcarrierAvg;
    std::vector<double> m_dataSymbolPilotPhase;
    std::vector<double> m_dataSymbolPilotPhaseSlope;
    std::vector<double> m_dataSymbolPilotMag;
    std::vector<double> m_dataSymbolPower;
    std::vector<double> m_frameSpectrum;
    std::vector< std::complex<double> > m_hf;
    std::vector< std::complex<double> > m_smoothedOutput;
    std::vector< std::complex<double> > m_hfDataIncluded;
    std::vector< std::complex<double> > m_timeDomain;
    std::vector< std::complex<double> > m_timeDomainCorrected;
    std::vector< std::complex<double> > m_constellation;
    std::vector< std::complex<double> > m_constellationIdeal;
    std::vector< std::vector<std::complex<double> > > m_dataSymbolsCorrected;
    std::vector< std::vector<std::complex<double> > > m_dataSymbolsRaw;
    std::vector< std::vector<std::complex<double> > > m_dataSymbolsUserCorrected;
    std::vector< std::vector<std::complex<double> > > m_dataSymbolsIdeal;
    std::vector< std::vector<std::complex<double> > > m_signalSymbolsCorrected;
    std::vector< std::vector<std::complex<double> > > m_signalSymbolsRaw;
    std::vector< std::vector<std::complex<double> > > m_signalSymbolsIdeal;

    std::vector< std::vector<double> > m_evmVsSubcarrier;

    std::vector < SoftDecoder* > m_decoders;

	std::map<DOT11_MAPPING, int> m_mappingToDecoderIndexMap;

    double m_combinedEvm;

    bool m_usePhaseMask;

    std::vector< std::complex<double> > m_idealBaseband;

    std::multimap<std::string, std::chrono::high_resolution_clock::duration> m_profilerDuration;
    std::vector<std::string> m_tagsVec;
}; //Dot11Dsp

} //APPS
} //UTL