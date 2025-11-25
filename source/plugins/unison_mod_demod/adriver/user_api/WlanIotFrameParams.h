#pragma once

#include <vector>
#include <complex>
#include <map>


#ifdef USING_GUI
#include "ModDemodDot11axEnums.h"
#include "ModDemodWlanTxEnums.h"
#else
#include "../include/UTL_ModDemodDot11axEnums.h"
#include "UTL_ModDemodWlanTxEnums.h"
#endif

 
namespace UTL {
    namespace APPS {

class SymbolParamsWlanIoT
{
    public:
        size_t startIndex;
        size_t stopIndex;
        size_t cpSize;
        size_t fftSize;
        size_t symbolSize;
};

class Dot11Settings{
public: 
	Dot11Settings();
	virtual ~Dot11Settings();

	static Dot11Settings* prepareSettingsWlanIot(DOT11_FORMAT frameBwType);

	void setFrameBwType(DOT11_FORMAT setit);
	DOT11_FORMAT getFrameBwType();

	void setAmplitudeTracking(bool setit);
	bool getAmplitudeTracking();

	void setPhaseTracking(bool setit);
	bool getPhaseTracking();

	void setTimingTracking(bool setit);
	bool getTimingTracking();

	void setFrequencyCorrection(bool setit);
	bool getFrequencyCorrection();

	void setPulseSearch(bool setit);
	bool getPulseSearch();

	void setGuardType(DOT11_GUARD setit);
	DOT11_GUARD getGuardType();

	void setDataMapping(DOT11_MAPPING setit);
	DOT11_MAPPING getDataMapping();
	std::string getDataMappingString();


	void setSampleRate(double setit);
	double getSampleRate();

	void setDataEqualizer(bool setit);
	bool getDataEqualizer();

	void setSpectralInversion(bool setit);
	bool getSpectralInversion();

	void setCpSize(DOT11AX_CYCLIC_PREFIX_INTERVAL setit);
	DOT11AX_CYCLIC_PREFIX_INTERVAL getCpSize();
	
	void setLtfLength(DOT11AX_HE_LTF_LENGTH setit);
	DOT11AX_HE_LTF_LENGTH getLtfLength();

	void setSymbolTimeOffsetPercent(double setit);
	double getSymbolTimeOffsetPercent();

	void enableEqualizerSmoothing(bool setit);
	bool getEnableEqualizerSmoothing();
	void setEqualizerSmoothingWindowSize(size_t setit);
	size_t getEqualizerSmoothingWindowSize();

	void setUniqueCalcId(std::string setit);
	std::string getUniqueCalcId();

	void setDebugLevel(int setit);
	int getDebugLevel();

	void setIsEnabledConstellationResult(int setit); 
	bool getIsEnabledConstellationResult();
	void setIsEnabledEvmVsSymbolResult(int setit);
	bool getIsEnabledEvmVsSymbolResult();
	void setIsEnabledPilotMagVsSymbolResult(int setit);
	bool getIsEnabledPilotMagVsSymbolResult();
	void setIsEnabledPilotPhaseVsSymbolResult(int setit);
	bool getIsEnabledPilotPhaseVsSymbolResult();
	void setIsEnabledChannelMagResponseResult(int setit);
	bool getIsEnabledChannelMagResponseResult();
	void setIsEnabledFrameSpectrumResponseResult(int setit);
	bool getIsEnabledFrameSpectrumResponseResult();

	void setIsEnabledComputeTimeDelayResult(int setit);
	bool getIsEnabledComputeTimeDelayResult();
	void setIsEnabledComputeSymClockErrorResult(int setit);
	bool getIsEnabledComputeSymClockErrorResult();
	void setIsEnabledComputeIqErrorsResult(int setit);
	bool getIsEnabledComputeIqErrorsResult();


private:
	DOT11_FORMAT m_settingsFrameBwType;
	bool m_settingsPhaseTracking;
	bool m_settingsAmpTracking;
	bool m_settingsTimingTracking;
	bool m_settingsFreqCorrection;
	bool m_settingsPulseSearch;
	bool m_settingsEqData;
	bool m_settingsInvertQ;
	DOT11_GUARD m_settingsGuardType;
	DOT11_MAPPING m_settingsMappingType;
	double m_settingsSampleRate;
	DOT11AX_CYCLIC_PREFIX_INTERVAL m_settingsCpSize;
	DOT11AX_HE_LTF_LENGTH m_settingsLtfLength;
	double m_symbolTimeOffsetPercent;
	bool m_settingsEnableEqualizerSmoothing;
	size_t m_settingsEqualizerSmoothingWindowSize;
	std::string m_settingsUniqueCalcId;
	int m_settingsDebugLevel;
	
	std::map<DOT11_MAPPING, std::string> m_mappingToStringMap;

	bool m_settingsEnableConstellationResult;
	bool m_settingsEnableEvmVsSymbolResult;
	bool m_settingsEnablePilotMagVsSymbolResult;
	bool m_settingsEnablePilotPhaseVsSymbolResult;
	bool m_settingsEnableChannelMagResponseResult;
	bool m_settingsEnableFrameSpectrumResult;

	bool m_settingsEnableDemodTimeDelayResult;
	bool m_settingsEnableDemodSymClockErrorResult;
	bool m_settingsEnableDemodIqErrorsResult;

};

class Dot11Params
{
public: 
	Dot11Params();
	virtual ~Dot11Params(){};

	static Dot11Params* GetParams(Dot11Settings *settings);
	
	virtual void SetSettings(Dot11Settings *settings);
	
	virtual void SetSampleRate( double sampleRate);
	virtual double GetSampleRate(){return(m_SampleRate);};

	virtual void SetGuardType(DOT11_GUARD type);
	
	void SetDataMapping(DOT11_MAPPING type);
	DOT11_MAPPING GetDataMapping();
	std::string GetDataMappingString();
	
	virtual DOT11_FORMAT GetFormat() = 0;
	virtual DOT11AX_PPDU_FORMAT GetFrameType() = 0;
	
	virtual void SetPulseSearch(bool enablePulseSearch){m_PulseSearch = enablePulseSearch;};
	virtual bool GetPulseSearch(){return(m_PulseSearch);};

	virtual void SetPhaseTracking(bool enablePhaseTracking){m_PhaseTracking = enablePhaseTracking;};
	virtual bool GetPhaseTracking(){return(m_PhaseTracking);};
	
	virtual void SetFrameBwType(DOT11_FORMAT setit){m_FrameBwType = setit;};
	virtual DOT11_FORMAT GetFrameBwType(){return(m_FrameBwType);};
	
	virtual void SetAmplitudeTracking(bool enableAmplitudeTracking){m_AmpTracking = enableAmplitudeTracking;};
	virtual bool GetAmplitudeTracking(){return(m_AmpTracking);};
	
	virtual void SetTimingTracking(bool enableTimingTracking){m_TimingTracking = enableTimingTracking;};
	virtual bool GetTimingTracking(){return(m_TimingTracking);};
	
	virtual void SetDataEqualizer(bool enableDataEqualizer){m_EqData = enableDataEqualizer;};
	virtual bool GetDataEqualizer(){return(m_EqData);};
	
	virtual void SetFrequencyCorrection(bool enableFrequencyCorrection){m_FreqCorrection = enableFrequencyCorrection;};
	virtual bool GetFrequencyCorrection(){return(m_FreqCorrection);};
	
	virtual void SetSpectralInversion(bool enableSpectralInversion){m_InvertQ = enableSpectralInversion;};
	virtual bool GetSpectralInversion(){return(m_InvertQ);};
	
	virtual void SetSymbolTimeOffsetPercent(double symbolTimeOffsetPercent);
	virtual double GetSymbolTimeOffsetPercent(){return(m_symbolTimeOffsetPct);};
	virtual size_t GetSymbolTimeOffsetSamples();
	virtual size_t GetSymbolTimeOffsetSamples(size_t symbolIndex);
	
	virtual void SetNumMeasureSymbols(int numSymbols){m_numSymbols = numSymbols;};
	virtual size_t  GetNumMeasureSymbols(){return(m_numSymbols);};
	
	virtual void SetBaseSampleRate(double setit){m_baseSampleRate = setit;};
	virtual double GetBaseSampleRate(){return(m_baseSampleRate);};

	virtual size_t GetNumSamplesPerSymbol();
	virtual size_t GetNumSamplesPerSymbol(double timeDuration);
	virtual size_t GetNumCpSamples();
	virtual size_t GetNumCpSamples(double timeDuration);
	virtual size_t GetFftSize();
	virtual size_t GetFftSize(double timeDuration);
	virtual size_t GetFftSize(size_t symbolIndex);
	virtual size_t GetDataSymbolStart();
	virtual size_t GetHighestSubcarrierIndex();
	virtual size_t GetEqSequenceStart(){return(m_EqSequenceSymbolStart);};

	virtual int GetSymbolStartIndex(size_t symbolIndex);
	virtual int GetDataSymbolIndex();
	virtual int GetSymbolSize(size_t symbolIndex);
	virtual int GetNumPreambleSymbolsFinal(){return m_numPreambleSymbolsFinal;};
	virtual int GetNumSubcarriersTotal();
	virtual int GetSubcarrierStartBin(); //first bin +/-0Hz
	virtual int GetNumPilots();
	virtual int GetNumDataSubcarriers();
	virtual int GetNumEqSequences(){return(m_numEqSequences);};
	virtual int GetSyncSequenceStart(){return(m_SyncStart);};	
	virtual int GetPilotSubcarriers(std::vector<int> &pilots);
	virtual int GetPilotFftBins(std::vector<int> &pilotBins);
	virtual int GetDataFftBins(std::vector<int> &dataBins);
	virtual int GetLegacyLongTrainingSequence(std::vector< std::complex<double> > &lltfCplx);
	virtual int GetHt20LongTrainingSequence(std::vector< std::complex<double> > &htltfCplx);
	virtual int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	virtual int GetSyncSequence(std::vector< std::complex<double> > &syncCplx);
	virtual int GetVhtStf(std::vector< std::complex<double> > &vhtstfCplx);
	virtual int GetLegacyStf(std::vector< std::complex<double> > &stfCplx) =0;
	virtual int GetNumTonesField(DOT11_FIELD_TYPE field);
	 
	virtual void BuildDataAndPilotsFftBins();
	
	virtual double GetSubcarrierSpacing(){return(m_deltaF);};
	virtual double GetLegacyStfSequenceDuration(){return(m_Tlstf);};
	virtual double GetEqualizerDuration(){return(m_eqDuration);};
	virtual double GetPreHeDataDuration(){return(m_preHesuDataDuration);};
	virtual double GetHesuDataDuration(){return(m_hesuDataDuration);};
	virtual double GetTdft(){return(m_Tdft);};
	virtual double GetTgi(){return(m_Tgi);};
	virtual double GetDeltaFPreHe(){return(m_deltaFPreHE);};
	virtual double GetTHeLtf(){return(m_THeLtf);};
	
	virtual std::vector<size_t> GetSignalFieldSymbolIndices() = 0;
	
	virtual DOT11_FIELD_TYPE GetFieldType(int symbolIndex) = 0;

	virtual void CreateMapNonZeroSubcsZeroCentral(  std::vector<std::complex<double> >  &inputSeqVec, std::map<int, std::complex<double> > &outputSeqMap);
	virtual size_t signalTimeToSamples(DOT11AX_SIGNAL_TIME_US signalLen, double sampleRate);
	virtual size_t signalTimeToSamples(double signalLen, double sampleRate);
	virtual size_t cpToSamples(DOT11AX_CYCLIC_PREFIX_INTERVAL cpLen, DOT11AX_SIGNAL_TIME_US signalLen, double sampleRate);
	virtual int getSymbolIndices(int syncIdx);
	virtual int GetHt20LegacyStf(std::vector< std::complex<double> > &stfCplx);
	virtual int GetHt40LegacyStf(std::vector< std::complex<double> > &syncCplx);
	virtual int GetHt40LegacyLtf(std::vector< std::complex<double> > &syncCplx);
	virtual int GetVht80LegacyStf(std::vector< std::complex<double> > &stfCplx);
	virtual int GetVht80LegacyLtf(std::vector< std::complex<double> > &syncCplx);
	virtual int GetVht160LegacyStf(std::vector< std::complex<double> > &stfCplx);
	virtual int GetVht160LegacyLtf(std::vector< std::complex<double> > &syncCplx);
	virtual std::vector<SymbolParamsWlanIoT> getSymbolParams();

	virtual void SetEqualizerOccupiedSubcarriers(std::vector<int> setit){m_eqOccupiedSubs = setit;};
	
	virtual std::vector<int> GetEqualizerOccupiedSubcarriers(){return m_eqOccupiedSubs;};

	virtual void setCpSize(DOT11AX_CYCLIC_PREFIX_INTERVAL setit);
	virtual void setLtfLength(DOT11AX_HE_LTF_LENGTH setit);

	virtual void SetEnableEqualizerSmoothing(bool setit){m_equalizerSmoothing = setit;};
	virtual bool GetEnableEqualizerSmoothing(){return m_equalizerSmoothing;};
	virtual void SetEqualizerSmoothingWindowSize(size_t setit){m_equalizerSmoothingWindowSize = setit < 3 ? 3 : setit;};
	virtual size_t GetEqualizerSmoothingWindowSize(){return m_equalizerSmoothingWindowSize;};

	virtual void SetUniqueCalcId(std::string setit){m_uniqueCalcId = setit;};
	virtual std::string GetUniqueCalcId(){return m_uniqueCalcId;};

	virtual void SetDebugLevel(int setit){m_debugLevel = setit;};
	virtual int GetDebugLevel(){return m_debugLevel;};

	virtual void SetIsEnabledConstellationResult(int setit){m_enableConstellationResult = setit;};
	virtual bool GetIsEnabledConstellationResult(){return m_enableConstellationResult;};
	virtual void SetIsEnabledFrameSpectrumResponseResult(int setit){m_enableFrameSpectrumResult = setit;};
	virtual bool GetIsEnabledFrameSpectrumResponseResult(){return m_enableFrameSpectrumResult;};
	
	virtual void SetIsEnabledEvmVsSymbolResult(int setit){m_enableEvmVsSymbolResult = setit;};
	virtual bool GetIsEnabledEvmVsSymbolResult(){return m_enableEvmVsSymbolResult;};
	virtual void SetIsEnabledPilotMagVsSymbolResult(int setit){m_enablePilotMagVsSymbolResult = setit;};
	virtual bool GetIsEnabledPilotMagVsSymbolResult(){return m_enablePilotMagVsSymbolResult;};
	virtual void SetIsEnabledPilotPhaseVsSymbolResult(int setit){m_enablePilotPhaseVsSymbolResult = setit;};
	virtual bool GetIsEnabledPilotPhaseVsSymbolResult(){return m_enablePilotPhaseVsSymbolResult;};
	virtual void SetIsEnabledChannelMagResponseResult(int setit){m_enableChannelMagResponseResult = setit;};
	virtual bool GetIsEnabledChannelMagResponseResult(){return m_enableChannelMagResponseResult;};

	virtual void SetIsEnabledComputeTimeDelayResult(int setit){m_enableDemodTimeDelayResult = setit;};
	virtual bool GetIsEnabledComputeTimeDelayResult(){return m_enableDemodTimeDelayResult;};
	virtual void SetIsEnabledComputeSymClockErrorResult(int setit){m_enableDemodSymClockErrorResult = setit;};
	virtual bool GetIsEnabledComputeSymClockErrorResult(){return m_enableDemodSymClockErrorResult;};
	virtual void SetIsEnabledComputeIqErrorsResult(int setit){m_enableDemodIqErrorsResult = setit;};
	virtual bool GetIsEnabledComputeIqErrorsResult(){return m_enableDemodIqErrorsResult;};

	virtual void GetSymbolTimeDomainLltf(std::vector< std::complex<double> > &stfCplx);

	virtual void Replicate20MHzChannel(const   std::map<int,std::complex<double> > & mapSymbols,   // input map with data: 
                                       std::map<int,std::complex<double>> & mapSymbolsReplicated);  // output map with the data duplicated
	virtual void ApplyPhaseRotation(std::map<int, std::complex<double> > &mapSymbols);
	virtual void Phase20MHz(std::pair<const int, std::complex<double> >& freqSymbols);
	virtual void Phase40MHz(std::pair<const int, std::complex<double> >& freqSymbols);
	virtual void Phase80MHz(std::pair<const int, std::complex<double> >& freqSymbols);
	virtual void Phase160MHz(std::pair<const int, std::complex<double> >& freqSymbols);

	virtual void SetSettingsPointer(Dot11Settings *settings);
	virtual Dot11Settings* GetSettingsPointer();

	virtual DOT11AX_SIGNAL_BANDWIDTH GetSignalBw(){return m_signalBW;};
 
protected:
	const double m_deltaFPreHE = 312.5e3;	    // 312.5   kHz
	const double m_deltaFHe = 78.125e3; 		//  78.125 kHz
	const double m_preHesuDataDuration = 3.2e-6;
	const double m_hesuDataDuration = 12.8e-6;
	const double m_TgiPreHe = 0.8e-6;

	DOT11AX_HE_LTF_LENGTH m_ltfLengthType;
	DOT11AX_SIGNAL_TIME_US m_dataDuration;
	DOT11AX_CYCLIC_PREFIX_INTERVAL m_cpLengthType;
	DOT11AX_SIGNAL_BANDWIDTH m_signalBW;
	DOT11AX_PPDU_FORMAT m_frameType;
	DOT11_FORMAT m_FrameBwType;
	DOT11_GUARD m_guardType;
	DOT11_MAPPING m_mappingType;

	double m_eqDuration;
	double m_THeSigA;
    double m_THeStf;
    double m_TGi1HeData; // CP 1/16th (0.8 usec)
    double m_TGi2HeData; // CP 1/8th  (1.6 usec)
    double m_TGi4HeData; // CP 1/4th  (3.2 usec)
    double m_THeSym1;
    double m_THeSym2;
    double m_THeSym4;
    double m_THeLtf; // HESU-LTF THeLtfData (data duration only, no CP) ---> will be defined later depending on the choice of the HE-LTF size
    double m_THeLtf1xData;   // HE-LTF 1x (3.2  usec)
    double m_THeLtf2xData;   // HE-LTF 2x (6.4  usec)
    double m_THeLtf4xData;   // HE-LTF 4x (12.8 usec)
	double m_symbolTimeOffsetPct;
	double m_baseSampleRate;
	double m_deltaF; //Subcarrier frequency spacing
	double m_Tdft;  //FFT period
	double m_Tgi;	//Guard duration
	double m_Tgi2; //Double guard duration
	double m_Tgis; //Short guard duration
	double m_Tlstf; //legacy short training sequence duration
	double m_ThtGfStf; //HT greenfield short training field duration
	double m_Tsym;	//Symbol interval
	double m_Tsyms; 	//Symbol interval when using short guard
	double m_Tlsig;	//Non-HT signal field duration
	double m_Thtsig; //ht signal field duration
	double m_Thtstf;	//HT short training field duration
	double m_ThtLtf1; //First ht long training field duration
	double m_ThtLtfs; //Second and subsequent ht long training field duration
	double m_TVhtSigA; // VHTsignal a feld duration
	double m_TVhtStf; //	VHT short training field duration
	double m_TVhtLtf; //	Duration of each VHT-LTF symbol
	double m_TVhtSigB; //VHT signal B field duration
	double m_SamplePeriod;
	double m_SampleRate;
	
	size_t	m_numSymbols;
	size_t m_EqSequenceSymbolStart;
	size_t m_dataStartSymbol;
	size_t m_Nsr; //Highest data subcarrier index
	size_t m_equalizerSmoothingWindowSize;
	size_t m_numPreambleSamples;
	size_t m_numPostHeLTFsyms; //HE-LTF, EHT-LTF
	
	int m_NTonesRlSig;
	int m_NTonesHeSigA;
	int m_numPreambleSymbols;
	int m_numInputPreambleSamples;
	int m_oversamplingRatio;
	int m_MCS; 	//Modulation and coding scheme
	int m_Nsd;	//Number of complex data numbers
	int m_Nsp; 	//Number of pilot values
	int m_Nst; 	//Total number of subcarriers
	int m_Nservice;	//Number of bits in the service field
	int m_Ntail; 	//Number of tail bits per BCC encoder
	int m_numEqSequences;
	int m_SyncStart; 
	int m_NTonesLStf;
	int m_NTonesLLtf;
	int m_NTonesLSig;
	int m_NTonesHtGfStf;
	int m_NTonesHtSig;
	int m_NTonesHtStf;
	int m_NTonesHtLtf;
	int m_NTonesVhtSigA;
	int m_NTonesVhtStf;
	int m_NTonesVhtLtf;
	int m_NTonesVhtSigB;
	int m_numPreambleSymbolsFinal;
	int m_debugLevel;

	bool m_PhaseTracking;
	bool m_AmpTracking;
	bool m_TimingTracking;
	bool m_PulseSearch;
	bool m_FreqCorrection;
	bool m_EqData;
	bool m_InvertQ;
	bool m_equalizerSmoothing;
	bool m_enableConstellationResult;
	bool m_enableEvmVsSymbolResult;
	bool m_enablePilotMagVsSymbolResult;
	bool m_enablePilotPhaseVsSymbolResult;
	bool m_enableChannelMagResponseResult;
	bool m_enableFrameSpectrumResult;
	bool m_enableDemodTimeDelayResult;
	bool m_enableDemodSymClockErrorResult;
	bool m_enableDemodIqErrorsResult;

	std::vector<SymbolParamsWlanIoT> m_symbolIndices;
	
	std::vector< std::complex<double> > m_LLtf;	//stored at base rate
	std::vector< std::complex<double> > m_HTLtf;
	std::vector< std::complex<double> > m_VHTLtf;
	
	std::vector<int> m_pilotSubcarriers;
	std::vector<int> m_eqOccupiedSubs;
	std::vector<int> m_occupiedSubcarriersShifted;
	
	std::map<DOT11_MAPPING, std::string> m_mappingToStringMap;

	std::string m_uniqueCalcId;

	Dot11Settings *m_ParamsSettings;
};

class NonHt20Params: public Dot11Params
{
public:
	NonHt20Params(Dot11Settings *settings);
	virtual ~NonHt20Params(){};
	
	virtual DOT11_FORMAT GetFormat() {return(NON_HT_20);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(NON_HT);};
	
	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	DOT11_FIELD_TYPE GetFieldType(int symbolIndex);
	std::vector<size_t> GetSignalFieldSymbolIndices();
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
};

class Ht20Params: public Dot11Params
{
public:
	Ht20Params(Dot11Settings *settings);
	virtual ~Ht20Params(){};
	
	virtual DOT11_FORMAT GetFormat() {return(HT_20);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(HT_MM);};
	virtual DOT11_FIELD_TYPE GetFieldType(int symbolIndex);
	
	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	std::vector<size_t> GetSignalFieldSymbolIndices();
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
};
class Vht20Params:public Ht20Params
{
public:
	Vht20Params(Dot11Settings *settings);
	virtual ~Vht20Params(){};
	
	virtual DOT11_FORMAT GetFormat() {return(VHT_20);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(VHT);};
	virtual DOT11_FIELD_TYPE GetFieldType(int symbolIndex);
	
	std::vector<size_t> GetSignalFieldSymbolIndices();
};

class Ht20GreenfieldParams: public Dot11Params
{
public:
	Ht20GreenfieldParams(Dot11Settings *settings);
	virtual ~Ht20GreenfieldParams(){};
	
	virtual DOT11_FORMAT GetFormat() {return(HT_GF_20);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(HT_GF);};
	
	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetSyncSequence(std::vector< std::complex<double> > &syncCplx);
	DOT11_FIELD_TYPE GetFieldType(int symbolIndex);
	std::vector<size_t> GetSignalFieldSymbolIndices();
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
};

class Ht40Params: public Dot11Params
{
public:
	Ht40Params(Dot11Settings *settings);
	virtual ~Ht40Params(){};
	
	virtual DOT11_FORMAT GetFormat() {return(HT_40);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(HT_MM);};
	virtual DOT11_FIELD_TYPE GetFieldType(int symbolIndex);
	
	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetSyncSequence(std::vector< std::complex<double> > &syncCplx);
	std::vector<size_t> GetSignalFieldSymbolIndices();
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
	int GetLegacyLongTrainingSequence(std::vector< std::complex<double> > &syncCplx);

	void GetSymbolTimeDomainLltf(std::vector< std::complex<double> > &stfCplx);
};
class Vht40Params:public Ht40Params
{
public:
	Vht40Params(Dot11Settings *settings);
	virtual ~Vht40Params(){};
	
	virtual DOT11_FORMAT GetFormat() {return(VHT_40);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(VHT);};
	virtual DOT11_FIELD_TYPE GetFieldType(int symbolIndex);
	
	std::vector<size_t> GetSignalFieldSymbolIndices();
};

class Ht40GreenfieldParams: public Ht40Params
{
public:
	Ht40GreenfieldParams(Dot11Settings *settings);
	virtual ~Ht40GreenfieldParams(){};
	
	virtual DOT11_FORMAT GetFormat() {return(HT_GF_40);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(HT_GF);};
	
	DOT11_FIELD_TYPE GetFieldType(int symbolIndex);
	std::vector<size_t> GetSignalFieldSymbolIndices();	
};

class Vht80Params: public Dot11Params
{
public:
	Vht80Params(Dot11Settings *settings);
	virtual ~Vht80Params(){};
	
	virtual DOT11_FORMAT GetFormat() {return(VHT_80);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(VHT);};
	
	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetSyncSequence(std::vector< std::complex<double> > &syncCplx);
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
	int GetLegacyLongTrainingSequence(std::vector< std::complex<double> > &lltfCplx);
	int GetVhtStf(std::vector< std::complex<double> > &vhtstfCplx);

	std::vector<size_t> GetSignalFieldSymbolIndices();	
	DOT11_FIELD_TYPE GetFieldType(int symbolIndex);

	void GetSymbolTimeDomainLltf(std::vector< std::complex<double> > &stfCplx);
};

class Vht160Params: public Dot11Params
{
public:
	Vht160Params(Dot11Settings *settings);
	virtual ~Vht160Params(){};
	
	virtual DOT11_FORMAT GetFormat() {return(VHT_160);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(VHT);};
	virtual int GetSubcarrierStartBin(); 
		
	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetSyncSequence(std::vector< std::complex<double> > &syncCplx);
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
	int GetLegacyLongTrainingSequence(std::vector< std::complex<double> > &lltfCplx);
	int GetVhtStf(std::vector< std::complex<double> > &vhtstfCplx);

	int GetDataFftBins(std::vector<int> &dataBins);
	std::vector<size_t> GetSignalFieldSymbolIndices();
	DOT11_FIELD_TYPE GetFieldType(int symbolIndex);	
	void BuildDataAndPilotsFftBins();

	void GetSymbolTimeDomainLltf(std::vector< std::complex<double> > &stfCplx);
};

class Hesu20Params: public Dot11Params
{
public:
	Hesu20Params(Dot11Settings *settings);
	virtual ~Hesu20Params(){};
	
	//virtual implementations
	virtual DOT11_FORMAT GetFormat() {return(HESU_20);};
	virtual DOT11AX_PPDU_FORMAT GetFrameType() {return(HE_SU);};

	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);

	//non-virtual implementations
	int GetDataFftBins(std::vector<int> &dataBins);
	std::vector<size_t> GetSignalFieldSymbolIndices();
	DOT11_FIELD_TYPE GetFieldType(int symbolIndex);	
	int GetHeStf(std::vector< std::complex<double> > &setit);
};

class Hesu40Params: public Hesu20Params
{
public:
	Hesu40Params(Dot11Settings *settings);
	virtual ~Hesu40Params(){};
	
	//virtual implementations
	virtual DOT11_FORMAT GetFormat() {return(HESU_40);};

	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
	int GetSyncSequence(std::vector< std::complex<double> > &stfCplx);

	//non-virtual implementations
	int GetDataFftBins(std::vector<int> &dataBins);
	int GetHeStf(std::vector< std::complex<double> > &setit);

	int GetLegacyLongTrainingSequence(std::vector< std::complex<double> > &syncCplx);
	void GetSymbolTimeDomainLltf(std::vector< std::complex<double> > &stfCplx);
};
class Hesu80Params: public Hesu20Params
{
public:
	Hesu80Params(Dot11Settings *settings);
	virtual ~Hesu80Params(){};
	
	//virtual implementations
	virtual DOT11_FORMAT GetFormat() {return(HESU_80);};

	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
	int GetSyncSequence(std::vector< std::complex<double> > &stfCplx);

	//non-virtual implementations
	int GetDataFftBins(std::vector<int> &dataBins);
	int GetHeStf(std::vector< std::complex<double> > &setit);

	int GetLegacyLongTrainingSequence(std::vector< std::complex<double> > &syncCplx);
	void GetSymbolTimeDomainLltf(std::vector< std::complex<double> > &stfCplx);
};
class Hesu160Params: public Hesu20Params
{
public:
	Hesu160Params(Dot11Settings *settings);
	virtual ~Hesu160Params(){};
	
	//virtual implementations
	virtual DOT11_FORMAT GetFormat() {return(HESU_160);};

	int GetEqualizerSequence(std::vector< std::complex<double> > &eqCplx);
	int GetLegacyStf(std::vector< std::complex<double> > &stfCplx);
	int GetSyncSequence(std::vector< std::complex<double> > &stfCplx);

	//non-virtual implementations
	int GetDataFftBins(std::vector<int> &dataBins);
	int GetHeStf(std::vector< std::complex<double> > &setit);

	int GetLegacyLongTrainingSequence(std::vector< std::complex<double> > &syncCplx);
	void GetSymbolTimeDomainLltf(std::vector< std::complex<double> > &stfCplx);
};


} //APPS
} //UTL
