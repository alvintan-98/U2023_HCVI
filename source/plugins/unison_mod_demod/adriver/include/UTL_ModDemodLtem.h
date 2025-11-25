/// @file UTL_ModDemodLtem.h
/// @brief LTE Demodulation Libary
/////////////////////////////////////////////////////////////////// 
//Name:          ModDemodLtem.h
//Purpose:       LTE Uplink/Downlink Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
//2.0           Aug 1, 2013    Added Waveform Methods
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_LTEM_H_
#define _MOD_DEMOD_LTEM_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodLte.h"
   
namespace UTL {
    namespace APPS {

        /**
         * Structure of data returned by the EVM function
         */
         /// Structure of results returned from the demodulator
        typedef struct
        {
            FloatM      evm;            ///< Overall RMS Error Vector Magnitude in percent. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
            FloatM      dataEvm;        ///<  RMS Error Vector Magnitude of the data portions of the signal only. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
            FloatM      iqOffsetdB;     ///< IQ Offset in dB. Represents the magnitude of the carrier leakage. Note: This result is only available when DC offset correction is enabled for uplink signals. 
            FloatM      gainImbalancedB; ///< IQ Gain imbalance in dB. Represents the magnitude imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals;
            FloatM      quadratureErrorDeg; ///< IQ Quadrature Error in Degrees. Represents the phase imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals;
            FloatM      frequencyError;  ///< Carrier frequency offset in Hz
            
            FloatM      phaseErrorRmsDeg;   ///<RMS constellation phase error in degrees. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
            FloatM      magErrorRmsPct;     ///<RMS constellation magnitude error in degrees. If the enableEvmWindow option of the demodulator is enabled this value is calculated at the end of the EVM window, otherwise it is taken in the center. 
            
            
            
            FloatM      evmRmsHi; ///< Overall RMS EVM in percent measured at the beginning of the 3GPP EVM timing window. Is populated only if the EVM window is enabled. 
            FloatM      evmRmsLo; ///< Overall RMS EVM in percent measured at the end of the 3GPP EVM timing window. Is populated only if the EVM window is enabled.
            FloatM      phaseErrorRmsDegHi; ///< RMS phase error in degrees measured at the beginning of the 3GPP evm window. Is populated only if the EVM window is enabled.
            FloatM      phaseErrorRmsDegLo; ///< RMS phase error in degrees measured at the end of the 3GPP evm window. Is populated only if the EVM window is enabled.
            FloatM      magErrorRmsPctHi; ///< RMS Mag error measured at the beginning of the 3GPP evm window.Is populated only if the EVM window is enabled.
            FloatM      magErrorRmsPctLo; ///< RMS Mag error measured at the end of the 3GPP evm window. Is populated only if the EVM window is enabled.
            
            FloatM      maxDataEvm;  ///< Maximum RMS Error Vector Magnitude in percent of data symbols only
            IntM        maxDataEvmSymbol; ///< Symbol number at which maximum EVM occurs
            FloatM1D    constellation;  ///< Constellation array
        } LtemEvmData;
         
        /// Defines the LTE channel bandwidth
        typedef EnumS <LTE_BANDWIDTH> LtemBandwidth;
        
         
        /// LTE Cyclic Prefix
        typedef EnumS <LTE_CP_TYPE> LtemCpType;
        
         
        /// LTE Link Direction
        typedef EnumS <LTE_LINK_DIRECTION> LtemLinkDirection;
        
         
        /// LTE Uplink/Downlink configurations for Frame structure type 2 (TDD)
        typedef EnumS <LTE_UD_CONFIG> LtemUdConfig;
        
         
        /// LTE Frame structures
        typedef EnumS <LTE_FRAME_STRUCTURE> LtemFrameStructure;
        
         
        typedef EnumS <LTE_TRIGGER> LtemTrigger;
        
        typedef EnumS <LTE_RESAMPLE_MODE> LtemResampleMode;
        
        /// @brief Ltem Demodulator Configuration Options
        class LtemDemodOptions
        {
        
        public:
            LtemDemodOptions();
            
            BoolS enableDcOffsetCorrection; ///< When set true the demodulator will compensate for any I/Q offset present in the signal. The I/Q offset is compensated per-slot. This feature applies to the uplink only and is useful for testing transceivers or modulators, where the carrier leakage of the DUT may impact the EVM at subcarriers near DC. Default is false. 
            BoolS enableDataEqualizer;  ///< Sets the equalizer mode of the demodulator. If true the demodulator will compute the equalizer frequency response using the DMRS and data subcarriers. If set false the equalizer response will be computed using the DMRS subcarriers only. This option applies to LTE uplink demodulation only. Default is false. 
            BoolS enableIqImbalanceCalc; ///< When set true the demodulator will run additional calculations to determine the gain imbalance and quadrature phase error of the signal being measured.
            BoolS enableCfoCorrection; ///< Set true to enable carrier frequency offset correction
            BoolS enableEvmWindow; ///< Set true to enable the 3GPP EVM window.
        
        #ifdef LTE_ENABLE_FASTREF
            BoolS useFastReference;
        #endif
        
            BoolS dbg;
        
        };
        
        
        /// @brief Structure of LTE Waveform Data
        class LtemWaveformData:public BasicRfWaveform
        {
        public:
            LtemWaveformData();
            
            LtemBandwidth    channelBandwidth; ///<Defines the LTE channel bandwidth
            LtemCpType       cyclicPrefixType;   ///<Defines the cyclic prefix length used in the waveform
            LtemLinkDirection linkDirection; ///<See UTL::APPS::LTE_LINK_DIRECTION
            LtemUdConfig udConfig;  ///< set to LTE_TDD_UD_CONFIG_NONE for FDD
            LtemFrameStructure frameStructure;  ///<TDD or FDD
            
            
            
            FloatM1D    refArray;       ///<Reference waveform array for the demodulator
            FloatS      refSampleRate;  ///<Sample rate of the reference waveform specified in Hz
            
            
            virtual void Plot(const StringS &plotIdString = "");    ///<Plot the waveform to the DataAnalysis tool
            
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
            
        #ifdef LTE_ENABLE_FASTREF
            virtual void GenerateFastReference();
            std::vector< std::vector<double> > FastReferenceData;
        #endif
        
        
        };
        
        /// @brief Structure containing results of the LTE Aclr measurement. 
        typedef struct
        {
            FloatM MainChannelAbsolutePower;            ///<Absolute power of the Main channel in dBm
            FloatM UpperEutraAclr1;          ///<Power of the upper adjacent LTE channel relative to the absolute power of the main channel (dB)
            FloatM LowerEutraAclr1;         ///<Power of the lower adjacent LTE channel relative to the absolute power of the main channel (dB)
            FloatM UpperUtraAclr1;          ///<Power of the upper adjacent UTRA channel relative to the absolute power of the main channel (dB)
            FloatM LowerUtraAclr1;          ///<Power of the lower adjacent UTRA channel relative to the absolute power of the main channel (dB)
            FloatM UpperUtraAclr2;          ///<Power of the upper alternate UTRA channel relative to the absolute power of the main channel (dB)
            FloatM LowerUtraAclr2;          ///<Power of the lower alternate UTRA channel relative to the absolute power of the main channel (dB)
        }LtemAclrResults;
         
        /// @brief LTE Source/Measure HW extension object
        class ModDemodLtem:  public ModDemodHw     
        {
        public:
            ModDemodLtem();
           ~ModDemodLtem();
           
           /// @brief Not Supported
           void ResampleReference(FloatS1D &cplxReferenceIn, const FloatS &refSampleRateIn, const LtemCpType &cpType, const LtemBandwidth &bandwidth, const FloatS &desiredFs, FloatS1D &complexRefOut);
           void  ExtractSyncArray(FloatS1D &cplxReferenceIn, const FloatS &refSampleRateIn, const LtemCpType &cpType, const LtemBandwidth &bandwidth, const FloatS &desiredFs, FloatS1D &complexRefOut);
        
           /// @brief Retrieves LTE waveform parameters from a previously loaded waveform file
           /// 
           /// @param [in] waveIdString User defined string to identify a loaded waveform
           LtemWaveformData GetWaveformData(const StringS &waveIdString);
            
         
            /// @brief Configures the RF measure hardware for an ACLR measurement
            /// 
            /// This API configures the RF measure hardware for an ACLR measurement. This setup may also be used for EVM and power measurements if a single aquisition 
            /// measurement is desired. 
            /// 
            /// @param [in] measurePin RF Pin on which to setup the measurement
            /// @param [in] measureLevel Expected peak signal level into the RF measure port (dBm)
            /// @param [in] measureFrequency Center frequency at which to make the measurement (Hz)
            /// @param [in] BW Ltem bandwidth of the signal to be measured
            /// @param [in] capturePeriodSeconds Period of the measurement in seconds. 
            /// @param [in] includeAclr2 Set true if measurement of alternate channels is desired. 
            /// @param [in] numDreAverages Number of dynamic range enhancement averages to apply to the measurement. NOTE: If this measurement will also be used for EVM measurements, the number of averages should be set to 1. 
            /// @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer. 
            void AclrMeasureSetup (const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const LtemBandwidth &BW, const FloatS &capturePeriodSeconds,   const BoolS &includeAclr2 = true, const UnsignedS numDreAverages = 1,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
            
            /// @brief Configures the RF measure hardware for a power measurement
            /// 
            /// This API configures the RF measure hardware for a LTE power measurement. 
            /// This API should be used for power measurements only, it will not capture sufficient bandwidth for EVM or ACLR measurements. 
            /// 
            /// @param [in] measurePin RF Pin on which to setup the measurement
            /// @param [in] measureLevel Expected peak signal level into the RF measure port (dBm)
            /// @param [in] measureFrequency Center frequency at which to make the measurement (Hz)
            /// @param [in] BW Ltem bandwidth of the signal to be measured
            /// @param [in] capturePeriodSeconds Period of the measurement in seconds. 
            /// @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer.
            /// 
            void PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const LtemBandwidth &BW, const FloatS &capturePeriodSeconds,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
        
            
            /// @brief Configures the RF measure hardware for an EVM measurement
            /// 
            /// This API configures the RF measure hardware for a LTE EVM measurement
            /// This API should be used for EVM or power measurements only, it will not capture sufficient bandwidth for ACLR measurements. 
            /// 
            /// @param [in] measurePin RF Pin on which to setup the measurement
            /// @param [in] measureLevel Expected peak signal level into the RF measure port (dBm)
            /// @param [in] measureFrequency Center frequency at which to make the measurement (Hz)
            /// @param [in] waveformData LTE waveform object describing the signal to be demodulated
            /// @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer.
            /// 
            void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const LtemWaveformData &waveformData,RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
        
            
        
            /// @brief Retrieve channel power after a measurement has been made
            /// 
            /// This API can be called after execution of a Power, Aclr or Evm measure setup. It measures
            /// channel power from the spectrum of the acquired signal
            /// 
            /// @param [in] RfFreq Center frequency to calculate the power (does not necessarily need to be the center frequency of the measurement, but needs to be within the capture bandwidth)
            /// @param [in] BW LtemBandwidth of the channel to be measured
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// @return Channel power in dBm
            FloatM  GetChannelPower(const FloatM &RfFreq,const LtemBandwidth &BW,  const BoolS &enablePlots = false, const StringS &plotTag = "" );
            
            /// @brief Retrieve average power after a measurement has been made
            /// 
            /// This API can be called after execution of a Power, Aclr, or Evm measure setup. 
            /// It measures the average power from the RF envelope of the acquired signal. 
            /// This version of the API allows setting of a calculation time gate in seconds. 
            /// 
            /// @param [in] timeGateStartTime Defines the starting point of the power measurement gate relative to the beginning of the capture (seconds)
            /// @param [in] timeGateStopTime Defines the stopping point of the power measurement gate relative to the beginning of the capture (seconds). UTL_VOID will set the gate stop time to the end of the capture.
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// @return Average envelope power in dBm
            FloatM  GetAveragePower(const FloatS &timeGateStartTime = 0, const FloatS &timeGateStopTime = UTL_VOID, const BoolS &enablePlots = false, const StringS &plotTag = "");
            
             /// @brief Retrieve average power after a measurement has been made
            /// 
            /// This API can be called after execution of a Power, Aclr, or Evm measure setup. 
            /// It measures the average power from the RF envelope of the acquired signal. 
            /// This version of the API allows setting of a calculation time gate in samples. See GetMeasureSampleRateCache() to retrieve
            /// the sample rate used by the measurement. See GetMeasureNumSamplesCache() to retrieve the number of smples if required.  
            /// 
            /// @param [in] timeGateStartSample Defines the starting point of the power measurement gate relative to the beginning of the capture (samples)
            /// @param [in] timeGateStopSample Defines the stopping point of the power measurement gate relative to the beginning of the capture (samples). UTL_VOID will set the gate stop time to the end of the capture.
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// @param [in] displayPlotAsTime Optional argument to set the x-axis scaling in the plot to seconds rather than samples. Default is false which will set the x-axis scaling to samples 
            /// @return Average envelope power in dBm
            FloatM  GetAveragePower(const UnsignedS &timeGateStartSample = 0, const UnsignedS &timeGateStopSample = UTL_VOID, const BoolS &enablePlots = false, const StringS &plotTag = "", const BoolS &displayPlotAsTime = false);
           
             /// @brief Retrieve average power after a measurement has been made
            /// 
            /// This API can be called after execution of a Power, Aclr, or Evm measure setup. 
            /// It measures the average power from the RF envelope of the acquired signal. 
            /// This version of the API measures power over the entire capture period. 
            /// 
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// @return Average envelope power in dBm
            FloatM  GetAveragePower(const BoolS &enablePlots = false, const StringS &plotTag = "");
           
            /// @brief Retrieve ACLR results after a measurement has been made
            /// 
            /// This API can be called after execution of a ACLR measure setup
            /// 
            /// @param [in] RfFreq Center frequency to calculate main channel power (does not necessarily need to be the center frequency of the measurement, but needs to be within the capture bandwidth)
            /// @param [in] BW LtemBandwidth of the signal to be measured
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// @return LtemAclrResults object
            LtemAclrResults GetAclr(const FloatM &RfFreq, const LtemBandwidth &BW, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
        
         
         
            /// @brief Helper API to retrieve an array of burst periods for a given UD config and link direction
            FloatS1D GetTddBurstPeriods(const LtemUdConfig &uplinkDownlinkConfig, const LtemLinkDirection &uplinkOrDownlink);
        
        
        
            /// @brief LTE Uplink EVM Calculation
            /// 
            /// The LTE demodulator supports the following:
            /// -    Up to 20slot RMS EVM measurement
            /// -    QPSK, 16QAM and 64QAM modulation schemes
            /// -     Normal and Extended Cyclic Prefix
            /// -    IF or Baseband input options 
            /// -    1.4MHz, 1.6MHz, 3MHz, 3.2MHz, 5MHz, 10MHz, 15MHz and 20MHz bandwidths.
            /// -    Continuous or triggered demodulation
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array may take one of two forms depending on the F_IF parameter. If F_IF = 0.0 this array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
            /// If F_IF != 0.0 This array is treated as "real", where the captured data is assumed to be a modulated signal on carrier frequency IF. In this case measArray is simply a single dimension array of real time domain data.\n\n
            /// Although there is no limit placed on the max size of this array, the demodulator is designed to operated over a maximum of 280 symbols. In the situation where measArray contains more than 280 symbols worth of data, only the first 280 symbols will be utilized in the evm calculation. Also measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
            /// 
            /// @param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
            /// Like measArray, this input array may take one of two forms depending on the value of F_IF. If F_IF = 0.0 this array is treated as "complex", where the reference data is assumed to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
            /// If F_IF!=0.0 this array is treated as "real", where the reference data is assumed to be a modulated signal on carrier frequency F_IF. In this case ref_array is simply a single dimension array of real time domain data. \n\n
            /// The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 2 slots and measArray contains 20 slots, EVM will only be measured over the first 2 slots. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
            /// 
            /// @param [in] BW Defines the bandwidth of the LTE signal. See UTL::APPS::LTE_BANDWIDTH for more information. 
            /// 
            /// @param [in] CP_TYPE Defines the cyclic prefix type of the waveform. See UTL::APPS::LTE_CP_TYPE for more information. 
            /// 
            /// @param [in] TRIGGER Defines the trigger mode of the measurement. See UTL::APPS::LTE_TRIGGER for further information
            /// 
            /// @param [in] F_IF Defines the carrier frequency of the digitized capture waveform. 
            ///                    F_IF should be set to 0.0 when the capture waveform is at baseband. This will be the case when using the DDC (digital downconverter) of the digitizer to downconvert the RF subsystem IF directly to DC. NOTE: This is the recommended mode of operation.\n\n
            ///                    The capture may also be made at IF if the DDC is not available. In this case F_IF should be equal to the IF of the RF subsystem. It is recommended to place the IF at 0.25*FS.\n\n
            ///                 <em> NOTE: The demodulator assumes that the RF subsystem LO has been placed below the carrier frequency. Negative IF's passed to the demodulator will not invert the spectrum. </em>\n
            /// 
            /// @param [in]     sampleRate Parameter which defines the waveform sample rate. 
            /// 
            /// @param [out] results Parameter which returns the LtemEvmData structure containing rms EVM in percent along with the measured constellation which is used for debug.
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// 
            /// \image html LteConstellation.jpg
            IntS UplinkEvm  (FloatM1D &measArray, FloatM1D &refArray,const LtemBandwidth &BW,const LtemCpType &CP_TYPE,const LtemTrigger &TRIGGER,const FloatS &F_IF,const FloatS &sampleRate, LtemEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
            
            
            
          /// @brief LTE Uplink EVM Calculation
            /// 
            /// The LTE demodulator supports the following:
            /// -    Up to 20slot RMS EVM measurement
            /// -    QPSK, 16QAM and 64QAM modulation schemes
            /// -     Normal and Extended Cyclic Prefix
            /// -    IF or Baseband input options 
            /// -    1.4MHz, 1.6MHz, 3MHz, 3.2MHz, 5MHz, 10MHz, 15MHz and 20MHz bandwidths.
            /// -    Continuous or triggered demodulation
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array may take one of two forms depending on the F_IF parameter. If F_IF = 0.0 this array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
            /// If F_IF != 0.0 This array is treated as "real", where the captured data is assumed to be a modulated signal on carrier frequency IF. In this case measArray is simply a single dimension array of real time domain data.\n\n
            /// Although there is no limit placed on the max size of this array, the demodulator is designed to operated over a maximum of 280 symbols. In the situation where measArray contains more than 280 symbols worth of data, only the first 280 symbols will be utilized in the evm calculation. Also measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
            /// 
            /// @param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
            /// Like measArray, this input array may take one of two forms depending on the value of F_IF. If F_IF = 0.0 this array is treated as "complex", where the reference data is assumed to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
            /// If F_IF!=0.0 this array is treated as "real", where the reference data is assumed to be a modulated signal on carrier frequency F_IF. In this case ref_array is simply a single dimension array of real time domain data. \n\n
            /// The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 2 slots and measArray contains 20 slots, EVM will only be measured over the first 2 slots. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
            /// 
            /// @param [in] BW Defines the bandwidth of the LTE signal. See UTL::APPS::LTE_BANDWIDTH for more information. 
            /// 
            /// @param [in] CP_TYPE Defines the cyclic prefix type of the waveform. See UTL::APPS::LTE_CP_TYPE for more information. 
            /// 
            /// @param [in] TRIGGER Defines the trigger mode of the measurement. See UTL::APPS::LTE_TRIGGER for further information
            /// 
            /// @param [in] F_IF Defines the carrier frequency of the digitized capture waveform. 
            ///                    F_IF should be set to 0.0 when the capture waveform is at baseband. This will be the case when using the DDC (digital downconverter) of the digitizer to downconvert the RF subsystem IF directly to DC. NOTE: This is the recommended mode of operation.\n\n
            ///                    The capture may also be made at IF if the DDC is not available. In this case F_IF should be equal to the IF of the RF subsystem. It is recommended to place the IF at 0.25*FS.\n\n
            ///                 <em> NOTE: The demodulator assumes that the RF subsystem LO has been placed below the carrier frequency. Negative IF's passed to the demodulator will not invert the spectrum. </em>\n
            /// 
            /// @param [in]     sampleRate Parameter which defines the waveform sample rate. 
            /// 
            /// @param [in]  demodOpts LtemDemodOptions object which defines optional control settings for the Uplink demodulator. See LtemDemodOptions for more information. 
            /// 
            /// @param [out] results Parameter which returns the LtemEvmData structure containing rms EVM in percent along with the measured constellation which is used for debug.
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// 
            /// \image html LteConstellation.jpg
            IntS UplinkEvm  (FloatM1D &measArray, FloatM1D &refArray,const LtemBandwidth &BW,const LtemCpType &CP_TYPE,const LtemTrigger &TRIGGER,const FloatS &F_IF,const FloatS &sampleRate, const LtemDemodOptions &demodOpts, LtemEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
           
            /// @brief LTE Uplink EVM Calculation
            /// 
            /// The LTE demodulator supports the following:
            /// -    Up to 20slot RMS EVM measurement
            /// -    QPSK, 16QAM and 64QAM modulation schemes
            /// -     Normal and Extended Cyclic Prefix
            /// -    IF or Baseband input options 
            /// -    1.4MHz, 1.6MHz, 3MHz, 3.2MHz, 5MHz, 10MHz, 15MHz and 20MHz bandwidths.
            /// -    Continuous or triggered demodulation
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array may take one of two forms depending on the F_IF parameter. If F_IF = 0.0 this array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
            /// If F_IF != 0.0 This array is treated as "real", where the captured data is assumed to be a modulated signal on carrier frequency IF. In this case measArray is simply a single dimension array of real time domain data.\n\n
            /// Although there is no limit placed on the max size of this array, the demodulator is designed to operated over a maximum of 280 symbols. In the situation where measArray contains more than 280 symbols worth of data, only the first 280 symbols will be utilized in the evm calculation. Also measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
            /// 
            /// @param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
            /// Like measArray, this input array may take one of two forms depending on the value of F_IF. If F_IF = 0.0 this array is treated as "complex", where the reference data is assumed to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
            /// If F_IF!=0.0 this array is treated as "real", where the reference data is assumed to be a modulated signal on carrier frequency F_IF. In this case ref_array is simply a single dimension array of real time domain data. \n\n
            /// The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 2 slots and measArray contains 20 slots, EVM will only be measured over the first 2 slots. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
            /// 
            /// @param [in] BW Defines the bandwidth of the LTE signal. See UTL::APPS::LTE_BANDWIDTH for more information. 
            /// 
            /// @param [in] CP_TYPE Defines the cyclic prefix type of the waveform. See UTL::APPS::LTE_CP_TYPE for more information. 
            /// 
            /// @param [in] TRIGGER Defines the trigger mode of the measurement. See UTL::APPS::LTE_TRIGGER for further information
            /// 
            /// @param [in] F_IF Defines the carrier frequency of the digitized capture waveform. 
            ///                    F_IF should be set to 0.0 when the capture waveform is at baseband. This will be the case when using the DDC (digital downconverter) of the digitizer to downconvert the RF subsystem IF directly to DC. NOTE: This is the recommended mode of operation.\n\n
            ///                    The capture may also be made at IF if the DDC is not available. In this case F_IF should be equal to the IF of the RF subsystem. It is recommended to place the IF at 0.25*FS.\n\n
            ///                 <em> NOTE: The demodulator assumes that the RF subsystem LO has been placed below the carrier frequency. Negative IF's passed to the demodulator will not invert the spectrum. </em>\n
            /// 
            /// @param [in]     sampleRate Parameter which defines the waveform sample rate. 
            /// @param [in] subcarrierSpacing Subcarrier spacing. Default for LTE is 15 kHz. If demodulating NB-IoT, can be set up to a different value.
            /// 
            /// @param [in]  demodOpts LtemDemodOptions object which defines optional control settings for the Uplink demodulator. See LtemDemodOptions for more information. 
            /// 
            /// @param [out] results Parameter which returns the LtemEvmData structure containing rms EVM in percent along with the measured constellation which is used for debug.
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// 
            /// \image html LteConstellation.jpg
            IntS UplinkEvm  (FloatM1D &measArray, FloatM1D &refArray,const LtemBandwidth &BW,const LtemCpType &CP_TYPE,const LtemTrigger &TRIGGER,const FloatS &F_IF,const FloatS &sampleRate, const LteSubcarrierSpacing subcarrierSpacing, const LtemDemodOptions &demodOpts, LtemEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "");  
        
            /// @brief Given LtemBandwidth parameter this API returns the main channel integration bandwidth (in Hz) to be used for power and ACP measurements
            FloatS GetIntegrationBandwidth(const LtemBandwidth &bandwidth);
            
             /// @brief Given LtemBandwidth parameter this API returns the main channel bandwidth in Hz. 
            FloatS GetChannelBandwidth(const LtemBandwidth &bandwidth);
            
            /// @brief Given LtemBandwidth parameter this API returns the base sample rate in Hz
            FloatS GetBaseSampleRate(const LtemBandwidth &bandwidth);
            
         
        private:
            /// @brief Register the LTE waveform parameters with the .urf waveform parser
            /// 
            /// The LTE object registers the required LTE waveform parameters with the generic .urf waveform loader. 
            /// The following parameters are registered
            /// 
            /// 
            /// "LtemBandwidth" (RF_UNSIGNED)
            /// 
            /// 0    LTE_BW_UNDEFINED  
            /// 1    LTE_BW_1p4MHZ,        ///< 1.4MHz
            /// 2    LTE_BW_1p6MHZ,        ///< 1.6MHz        Not Used
            /// 3    LTE_BW_3MHZ,        ///< 3MHz
            /// 4    LTE_BW_3p2MHZ,        ///< 3.2MHz        Not Used
            /// 5    LTE_BW_5MHZ,        ///< 5MHz
            /// 6    LTE_BW_10MHZ,        ///< 10MHz
            /// 7    LTE_BW_15MHZ,        ///< 15MHz
            /// 8    LTE_BW_20MHZ,        ///< 20MHz
            /// 9    LTE_BW_200KHZ        ///< 200KHz
            /// 
          
            /// "LtemCpType" (RF_UNSIGNED)
         
            /// 0    LTE_CP_UNDEFINED  
            /// 1    LTE_NCP      ///< Normal Cyclic Prefix
            /// 2    LTE_ECP   ///< Extended Cyclic Prefix
            /// 
           
            /// "LtemLinkDirection" (RF_UNSIGNED)
            
            /// 0    LTE_LINK_UNDEFINED = 0, 
            /// 1    LTE_UPLINK,         ///<Uplink signal (handset to base)
            /// 2    LTE_DOWNLINK        ///<Downlink signal (base to handset)
        
            /// "LtemFrameStructure" (RF_UNSIGNED)
         
            /// 0    LTE_FRAME_STRUCTURE_UNDEFINED = 0, 
            /// 1    LTE_FRAME_STRUCTURE_FDD,         ///<FDD:Frame structure type 1
            /// 2    LTE_FRAME_STRUCTURE_TDD       ///<TDD:Frame structure type 2
            /// 
            /// "LtemUDConfig" (RF_UNSIGNED)
         
         
            /// 0    LTE_TDD_UD_CONFIG_0
            /// 1    LTE_TDD_UD_CONFIG_1
            /// 2    LTE_TDD_UD_CONFIG_2
            /// 3    LTE_TDD_UD_CONFIG_3
            /// 4    LTE_TDD_UD_CONFIG_4
            /// 5    LTE_TDD_UD_CONFIG_5
            /// 6    LTE_TDD_UD_CONFIG_6
            /// 999    LTE_TDD_UD_CONFIG_NONE       //Default for FDD mode. There is no U-D config for frams struct 1
            /// 
            void RegisterRfWaveParameters();
            StringS BandwidthParamToString(const unsigned &bandwidth);
            StringS CyclicParamToString(const unsigned &cyclicNum);
            StringS DirectionParamToString(const unsigned &directionNum);
            
            UnsignedS GetFFTSize(const LtemBandwidth &bandwidth);
            UnsignedS GetMaxRB(const LtemBandwidth &bandwidth);
            
            RfWaveform m_waveAccess;
            ModDemodLib m_pluginLibAccess;
            
            BoolS m_WantAclr2;
            
            void PlotDemod(const LtemEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,  const StringS &optionalPlotID = "");
        
            IntS UplinkEvmInternal  (FloatM1D &measure_array, FloatM1D &reference_array,const std::vector< std::vector<double> > &fastRef, const LtemBandwidth &BW,const LtemCpType &CP_TYPE,const LtemTrigger &TRIGGER,const FloatS &F_IF,const FloatS &SAMPLE_RATE, const LtemDemodOptions &demodOpts, LtemEvmData &results,  const BoolS &enablePlots = false , const StringS &plotTag = "", const LteSubcarrierSpacing subcarrierSpacing = LTE_SUBCARRIER_SPACING_15kHz );
             
        };
    }; // namespace APPS
};     // namespace UTL

#endif
