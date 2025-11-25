///////////////////////////////////////////////////////////////////
//Name:          ModDemodHardware.h
//Purpose:       RF Modulation Demodulation Hardware Control
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 17, 2011   Created
///////////////////////////////////////////////////////////////////

#ifndef _MOD_DEMOD_HW_H_
#define _MOD_DEMOD_HW_H_
#include "Unison.h"
#include "ModDemodMath.h"
#include "ModDemodPowerSpectrum.h"
#include "ModDemodEnvelope.h"
#include <vector>

#define MD_HW_MSR_SETUP_STRING "LTXC_MD_MEASURE_SETUP"


//Forward declarations
class BasicRfWaveform;
  
enum RF_TYPE{RF_TYPE_NONE = 0, RF_TYPE_32,RF_TYPE_16, RF_TYPE_NH};
typedef EnumS <RF_TYPE> RfHardwareType;

enum RF_SITE_SETUP_MODE{RF_SELECTED_SITES, RF_LOADED_SITES}; typedef EnumS<RF_SITE_SETUP_MODE> RfSiteSetupMode;

enum SIDEBAND_MODE{RF_UPPER_SIDEBAND=0, RF_LOWER_SIDEBAND}; typedef EnumS<SIDEBAND_MODE>   RfSidebandMode;
enum SOURCE_POWER_MODE{RF_POWER_AVERAGE=0, RF_POWER_PEAK}; typedef EnumS<SOURCE_POWER_MODE> RfSourcePowerMode;

enum TRIGGER_EDGE_MODE{RF_RISING_EDGE = 0, RF_FALLING_EDGE}; typedef EnumS<TRIGGER_EDGE_MODE> RfTriggerEdgeMode;
class ModDemodHw
{

public:
    ModDemodHw();
    ~ModDemodHw();
    
    ///\brief Returns the RF Instrument connected to the system
    RfHardwareType GetHardwareType();
    
    ///\brief Defines the multisite hardware setup mode for the RF Source hardware
    ///
    ///Defines if the source hardware will be setup across loaded sites or selected sites. 
    ///Default is loaded sites. 
    void SetSourceSiteMode(const RfSiteSetupMode &mode);
    
    ///\brief Returns the site setup mode for the source
    RfSiteSetupMode GetSourceSiteMode();
    
    ///\brief Returns the site setup mode for the measure
    RfSiteSetupMode GetMeasureSiteMode();
    
    ///\brief Defines the multisite hardware setup mode for the RF measure hardware
    ///
    ///Defines if the source hardware will be setup across loaded sites or selected sites. 
    ///Default is loaded sites. 
    void SetMeasureSiteMode(const RfSiteSetupMode &mode);
    
    ///\brief Configures the RF measure hardware to make an aquisition
    ///
    /// This API configures the RF measure hardware and digitizer to make a non-complex waveform capture. 
    ///
    ///@param [in] measurePin   RF measure pins to be used for the measurement.
    ///@param [in] measureLevel Expected signal level into the RF measure port, in dBm.
    ///@param [in] measureFrequency Center frequency of the signal to be measured, in Hz.
    ///@param [in] rfLoOffset Frequency of the measure LO relative to the programmed center frequency (measureFrequency), in Hz.
    ///@param [in] sampleRate Sampling frequency of the measure digitizer, in Hz.
    ///@param [in] numSamples Number of samples to acquire with the digitizer. 
    ///@param [in] numAverages Number of waveform periods to average.
    ///@param [in] filterDigitizer Cutoff frequency of the digitizer low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency. 
    ///@param [in] filterIfPath Cutoff frequency of the IF Path low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency.
    void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages, const FloatS &filterDigitizer, const FloatS &filterIfPath);
    
    
    ///\brief Configures the RF measure hardware to make an aquisition
    ///
    /// This API configures the RF measure hardware and digitizer to make a complex waveform capture. 
    ///
    ///@param [in] measurePin   RF measure pins to be used for the measurement.
    ///@param [in] measureLevel Expected signal level into the RF measure port, in dBm.
    ///@param [in] measureFrequency Center frequency of the signal to be measured, in Hz.
    ///@param [in] rfLoOffset Frequency of the measure LO relative to the programmed center frequency (measureFrequency), in Hz.
    ///@param [in] sampleRate Sampling frequency of the measure digitizer, in Hz.
    ///@param [in] numSamples Number of samples to acquire with the digitizer. 
    ///@param [in] numAverages Number of waveform periods to average.
    ///@param [in] filterDigitizer Cutoff frequency of the digitizer low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency. 
    ///@param [in] filterIfPath Cutoff frequency of the IF Path low pass filter in Hz. Note, this will select the physical filter which is nearest and above the specified cutoff frequency.
    ///@param [in] digLoFrequency Frequency of the digitizer digital downconverter LO signal, in Hz; 
    void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &rfLoOffset, const FloatS &sampleRate, const UnsignedS &numSamples, const UnsignedS &numAverages,  const FloatS &filterDigitizer, const FloatS &filterIfPath, const FloatS &digLoFrequency);
    
    
    void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &captureBandwidth, const FloatS &capturePeriod);
    void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &captureBandwidth, const FloatS &capturePeriod, const UnsignedS &numAverages);
    
    
    ///\brief Initiates and completes a capture with the RF measure hardware. 
    ///
    /// Initiates a previously setup RF measurement (see MeasureSetup). 
    /// This API will wait for (numSamples/sampleRate) * numAverages * 1.5 for the capture to complete. 
    ///
    ///@return Returns true if the capture completed, false if the capture timed out.
    BoolM Measure();
    
    
    ///\brief Initiates a capture with the RF measure hardware
    ///
    ///Initiates a previously setup RF measurement (see MeasureSetup).
    ///This API will NOT WAIT for the capture to complete and MUST be followed 
    ///with a call to WaitForMeasure();
    ///
    void StartMeasure(const BoolS &enableDutTrigger=false,const RfTriggerEdgeMode &triggerEdge = RF_RISING_EDGE );
    void StartMeasure(const FloatM &rfTriggerLevel, const FloatS &filterPeriod,  const FloatM &triggerDelay, const RfTriggerEdgeMode &triggerEdge = RF_RISING_EDGE);
    
    
    BoolM WaitForMeasure(const FloatS &timeoutPeriod);
    
    ///\brief Initiates and completes a capture with the RF measure hardware. 
    ///
    /// Initiates a previously setup RF measurement (see MeasureSetup). 
    /// This API will wait for a user specified amount of time for the capture to complete. 
    ///
    ///@param [in] timeout Time in seconds that the API will wait for the capture to complete.
    ///
    ///@return Returns true if the capture completed, false if the capture timed out.
    BoolM Measure(const FloatS &timeout);
    
    
    ///\brief Initiates and completes a capture with the RF measure hardware. 
    ///
    /// Arms the measure hardware for a RF level triggered capture. 
    /// This API triggers the measurement to begin after the RF envelope at the input to the RF port
    /// exceeds the user specified level for a user specified period of time. Also provided is the ability 
    /// to delay the start of the capture in both positive and negative time. 
    /// This API will wait for the specified timeout period for the capture to begin and complete. 
    ///
    ///@param [in] timeout Time in seconds that the API will wait for the capture to begin and complete.
    ///@param [in] rfTriggerLevel Level of the RF Envelope at which to trigger the measurement, in dBm
    ///@param [in] triggerValidPeriod Period of time that the RF Envelope must exceed rfTriggerLevel for the acquisition to begin, in seconds. 
    ///@param [in] triggerDelay Period of time to wait after the trigger before the acquisition is started, in seconds. 
    ///
    ///@return Returns true if the capture completed, false if the capture timed out.
    BoolM Measure(const FloatS &timeout, const FloatM &rfTriggerLevel, const FloatS &triggerValidPeriod, const FloatM &triggerDelay);
    
    
    
    
    ///\brief Returns the period in seconds of the most recent capture
    FloatS GetMeasurePeriod();
    
    ///\brief Returns the time domain waveform of the most recent capture
    ///
    ///@param [in] calibrated Time domain scaling by the RF calibration factor will be applied if set true
    ///
    ///@return Returns a FloatM1D array of time domain data, either complex or real depending on measure setup. 
    virtual FloatM1D GetMeasureTimeDomain(const BoolS &calibrated=true);
    
    ///\brief Allows setting of the time domain array cache internal to the ModDemodHw class. 
    void SetMeasureTimeDomain(const FloatM1D &timeDomain);
    
    ///\brief Returns the RF calibration factor in dB. This can be used to calibrate time domain data (after converting to linear scale) or directly applied to power measurement results. 
    ///
    ///@return Returns the RF calibration factor in dB
    FloatM   GetMeasureCalfactor();
    
    ///\brief Returns a RfPowerSpectrum object created from the captured signal. 
    ///
    ///Creates and returns a RfPowerSpectrum object from the captured signal. This spectrum object will be created
    ///with the same resolution bandwidth as specified by the MeasureSetup.\n
    virtual RfPowerSpectrum GetMeasurePowerSpectrum();
    
    ///\brief Returns a RfPowerSpectrum object created from the captured signal. 
    ///
    ///Creates and returns a RfPowerSpectrum object from the captured signal. The spectrum object will be created
    ///with the specified resolution bandwidth, or as close to the specified resolution bandwidth as possible given the 
    ///capture parameters.
    ///
    ///@param [in] desiredRbw Desired resolution bandwidth specified in Hz. 
    ///
    ///@return Returns a RfPowerSpectrum object. 
    virtual RfPowerSpectrum GetMeasurePowerSpectrum(const FloatS &desiredRbw);
    
    ///\brief Returns a RfEnvelope object created from the captured signal. 
    ///
    ///Creates and returns a RfEnvelope object from the captured signal. 
    ///
    ///@return Returns a RfEnvelope object.
    RfEnvelope GetMeasureEnvelope();
    
 
 
    virtual void PrintHardwareSetup();
 
        
    PinM GetMeasurePinCache(){return(m_MeasurePinCache);};
    UnsignedS GetMeasureNumSamplesCache(){return(m_NumSamplesCache);};
    BoolS   GetMeasureIsComplexCache(){return(m_IsComplexCache);};
    FloatS  GetMeasureSampleRateCache(){return(m_SampleRateCache);};
    UnsignedS GetMeasureNumAveragesCache(){return(m_NumAveragesCache);};
    FloatS  GetMeasureFreqCache(){return(m_MeasureFreqCache);};
    FloatS  GetMeasureLoOffsetCache(){return(m_loOffsetCache);};
    FloatS  GetMeasureDigLoFreqCache(){return(m_DigLoFreqCache);};
    
    
    
    void SourceCw( const PinM& SourcePin,const FloatM& SourceLevel,const FloatM& SourceFreq);
    
    ///\brief Defines the output power mode for the SourceWaveform API's
    ///
    ///Defines the operation of the SourceLevel argument to the SourceWaveform API's. RF_POWER_AVERAGE will add the peak to average
    ///ratio of the waveform to the user defined SourceLevel so that the total average power of the signal is equivalent to the 
    ///user specified value. RF_POWER_PEAK does not add the peak to average ratio of the waveform to the output power, so that the
    ///user specified power value defines the peak power of the output waveform. 
    ///
    ///@param [in] powerMode Rf power setting mode. Either Peak power or average power
    void SetSourcePowerMode(const RfSourcePowerMode &powerMode);
    

    virtual void SourceWaveform( const PinM& SourcePin, const StringS& UrfTag, const FloatM& SourceFrequency, const FloatM& SourceLevel, const BoolS& LoadWave);
   
    virtual  void SourceWaveform( const PinM &SourcePin,const StringS& waveName, const BasicRfWaveform &wave, const FloatM &SourceFrequency, const FloatM &SourceLevel, const BoolS &LoadWave);
    virtual  void SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const BoolS& LoadWave);
    virtual  void SourceWaveform( const PinM& SourcePin, const StringS& waveName, const FloatM& SourceFrequency, const FloatM& SourceLevel,FloatM1D iArray, FloatM1D qArray, const FloatS& SampleRate, const FloatS& FilterFreq, const BoolS& LoadWave);
    
    virtual void Terminate(const PinM &PinVal);

    private:
        RF_TYPE  RfSubsystem;
        bool     m_SimulationMode;
        RF_SITE_SETUP_MODE m_SourceSetupMode;
        RF_SITE_SETUP_MODE m_MeasureSetupMode;
        
        
        //Measure Cache
        PinM m_MeasurePinCache;
        UnsignedS m_NumSamplesCache;
        BoolS m_IsComplexCache;
        FloatS m_SampleRateCache;
        UnsignedS m_NumAveragesCache;
        FloatM1D m_DigitizerWaveformCache;
        BoolS m_MeasureIsComplete;
        FloatS m_MeasureFreqCache;
        FloatS m_loOffsetCache;
        BoolS m_envelopeTriggerCache;
        BoolS m_dutTriggerCache;
        FloatS m_DigLoFreqCache;
        
        //Static calfactors, not accounting for IF flatness
        FloatM m_IfCalfactor;
        FloatM m_RfCalfactor;
        
        
        RfSourcePowerMode m_SourcePowerMode;
        
        std::vector <float> DiplexerCutoffFreqs;
        int NumDiplexerFilters(){return(DiplexerCutoffFreqs.size());};
        unsigned MaxDREAverages;
       
        
        BoolS1D SourceGenerators;
        BoolS   LoGeneratorPresent;
        
        void DisconnectTriggers();
        
        std::map<StringS, FloatM> m_WaveNameToParMap;
         

};


#endif

