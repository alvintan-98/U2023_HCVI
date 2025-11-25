/// @file UTL_ModDemodPre5G.h
/// @brief PRE5G Demodulation Libary
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodPre5G.h
//Purpose:       Pre-5G Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2018
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Jan 15, 2018   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_PRE5G_H_
#define _MOD_DEMOD_PRE5G_H_

#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodWaveform.h"

namespace UTL {
    namespace APPS {
   

        /**
         * Structure of data returned by the EVM function
         */
         /// Structure of results returned from the demodulator
        typedef struct
        {
            FloatM      evm;            ///< Overall RMS Error Vector Magnitude in percent
            FloatM      dataEvm;        ///< RMS Error Vector Magnitude of the data portions of the signal only
            FloatM      iqOffsetdB;     ///< IQ Offset in dB. Represents the magnitude of the carrier leakage. Note: This result is only available when DC offset correction is enabled for uplink signals. 
            FloatM      gainImbalancedB; ///< IQ Gain imbalance in dB. Represents the magnitude imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals;
            FloatM      quadratureErrorDeg; ///< IQ Quadrature Error in Degrees. Represents the phase imbalance between I and Q. Note: This result is only available when IQ imbalance calculation is enabled for uplink signals;
            FloatM      maxDataEvm;
            IntM        maxDataEvmSymbol;
            FloatM1D    constellation;  ///< Constellation array
        } Pre5GEvmData;
        
        /// Defines the PRE5G channel bandwidth
        enum PRE5G_BANDWIDTH
        {
            PRE5G_BW_UNDEFINED =0,
            PRE5G_BW_1p4MHZ,        ///< 1.4MHz
            PRE5G_BW_1p6MHZ,        ///< 1.6MHz (NOT USED)
            PRE5G_BW_3MHZ,        ///< 3MHz
            PRE5G_BW_3p2MHZ,        ///< 3.2MHz (NOT USED)
            PRE5G_BW_5MHZ,        ///< 5MHz
            PRE5G_BW_10MHZ,        ///< 10MHz
            PRE5G_BW_15MHZ,        ///< 15MHz
            PRE5G_BW_20MHZ        ///< 20MHz
        };
        /// Defines the PRE5G channel bandwidth
        typedef EnumS <PRE5G_BANDWIDTH> Pre5GBandwidth;
        
        /// @brief PRE5G Cyclic Prefix
        enum PRE5G_CP_TYPE
        {
            PRE5G_CP_UNDEFINED = 0,
            PRE5G_NCP = 1,        ///< Normal Cyclic Prefix
            PRE5G_ECP = 2            ///< Extended Cyclic Prefix
        };
        /// PRE5G Cyclic Prefix
        typedef EnumS <PRE5G_CP_TYPE> Pre5GCpType;
        
        /// @brief PRE5G Link Direction
        enum PRE5G_LINK_DIRECTION
        {
            PRE5G_LINK_UNDEFINED = 0, 
            PRE5G_UPLINK,         ///<Uplink signal (handset to base)
            PRE5G_DOWNLINK        ///<Downlink signal (base to handset)
        };
        /// PRE5G Link Direction
        typedef EnumS <PRE5G_LINK_DIRECTION> Pre5GLinkDirection;
        
        /// @brief PRE5G Uplink/Downlink configurations for Frame structure type 2 (TDD)
        enum PRE5G_UD_CONFIG
        {
            PRE5G_TDD_UD_CONFIG_0 = 0,     
            PRE5G_TDD_UD_CONFIG_1,
            PRE5G_TDD_UD_CONFIG_2,
            PRE5G_TDD_UD_CONFIG_3,
            PRE5G_TDD_UD_CONFIG_4,
            PRE5G_TDD_UD_CONFIG_5,
            PRE5G_TDD_UD_CONFIG_6,
            PRE5G_TDD_UD_CONFIG_NONE = 999
        };
        /// PRE5G Uplink/Downlink configurations for Frame structure type 2 (TDD)
        typedef EnumS <PRE5G_UD_CONFIG> Pre5GUdConfig;
        
        /// @brief PRE5G Frame structures
        enum PRE5G_FRAME_STRUCTURE
        {
            PRE5G_FRAME_UNDEFINED = 0,
            PRE5G_FRAME_FDD,
            PRE5G_FRAME_TDD
        };
        /// PRE5G Frame structures
        typedef EnumS <PRE5G_FRAME_STRUCTURE> Pre5GFrameStructure;
        
        /// Defines the triggering used while capturing the signal
        enum PRE5G_TRIGGER
        {
            PRE5G_TRIGGER_UNDEFINED = 0,
            PRE5G_FREE_RUN,    ///< Capture timing is made asynchronously. PRE5G frame may be anywhere in the capture.
            PRE5G_TRIGGERED    ///< Capture was triggered. Beginning of the PRE5G frame is guaranteed to occur at the beginning of the capture
        };
        typedef EnumS <PRE5G_TRIGGER> Pre5GTrigger;
        
        /// @brief Pre5G Demodulator Configuration Options
        class Pre5GDemodOptions
        {
        public:
            Pre5GDemodOptions();
            
            BoolS enableDcOffsetCorrection; ///< When set true the demodulator will compensate for any I/Q offset present in the signal. The I/Q offset is compensated per-slot. This feature applies to the uplink only and is useful for testing transceivers or modulators, where the carrier leakage of the DUT may impact the EVM at subcarriers near DC. Default is false. 
            BoolS enableDataEqualizer;  ///< Sets the equalizer mode of the demodulator. If true the demodulator will compute the equalizer frequency response using the DMRS and data subcarriers. If set false the equalizer response will be computed using the DMRS subcarriers only. This option applies to PRE5G uplink demodulation only. Default is false. 
            BoolS enableIqImbalanceCalc; ///< When set true the demodulator will run additional calculations to determine the gain imbalance and quadrature phase error of the signal being measured.
        
            #ifdef PRE5G_ENABLE_FASTREF
            BoolS useFastReference;
            #endif
        
        };
        
        
        /// @brief Structure of PRE5G Waveform Data
        class Pre5GWaveformData:public BasicRfWaveform
        {
        public:
            Pre5GWaveformData();
            
            Pre5GBandwidth    channelBandwidth; ///<Defines the PRE5G channel bandwidth
            Pre5GCpType       cyclicPrefixType;   ///<Defines the cyclic prefix length used in the waveform
            Pre5GLinkDirection linkDirection; ///<See ::PRE5G_LINK_DIRECTION
            Pre5GUdConfig udConfig;  ///< set to PRE5G_TDD_UD_CONFIG_NONE for FDD
            Pre5GFrameStructure frameStructure;  ///<TDD or FDD
            
            
            
            FloatM1D    refArray;       ///<Reference waveform array for the demodulator
            FloatS      refSampleRate;  ///<Sample rate of the reference waveform specified in Hz
            
            
            virtual void Plot(const StringS &plotIdString = "");    ///<Plot the waveform to the DataAnalysis tool
            
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
            
            #ifdef PRE5G_ENABLE_FASTREF
            virtual void GenerateFastReference();
            std::vector< std::vector<double> > FastReferenceData;
            #endif
        };
        
        /// @brief Structure containing results of the PRE5G Aclr measurement. 
        typedef struct
        {
            FloatM MainChannelAbsolutePower;            ///<Absolute power of the Main channel in dBm
            FloatM UpperEutraAclr1;          ///<Power of the upper adjacent PRE5G channel relative to the absolute power of the main channel (dB)
            FloatM LowerEutraAclr1;         ///<Power of the lower adjacent PRE5G channel relative to the absolute power of the main channel (dB)
            FloatM UpperUtraAclr1;          ///<Power of the upper adjacent UTRA channel relative to the absolute power of the main channel (dB)
            FloatM LowerUtraAclr1;          ///<Power of the lower adjacent UTRA channel relative to the absolute power of the main channel (dB)
            FloatM UpperUtraAclr2;          ///<Power of the upper alternate UTRA channel relative to the absolute power of the main channel (dB)
            FloatM LowerUtraAclr2;          ///<Power of the lower alternate UTRA channel relative to the absolute power of the main channel (dB)
        } Pre5GAclrResults;
         
        /// @brief PRE5G Source/Measure HW extension object
        class ModDemodPre5G:  public ModDemodHw     
        {
        public:
            ModDemodPre5G();
           ~ModDemodPre5G();
           
            /// @brief Not Supported
            void ResampleReference(FloatS1D &cplxReferenceIn, const FloatS &refSampleRateIn, const Pre5GCpType &cpType, const Pre5GBandwidth &bandwidth, const FloatS &desiredFs, FloatS1D &complexRefOut);
            void  ExtractSyncArray(FloatS1D &cplxReferenceIn, const FloatS &refSampleRateIn, const Pre5GCpType &cpType, const Pre5GBandwidth &bandwidth, const FloatS &desiredFs, FloatS1D &complexRefOut);
         
            /// @brief Retrieves PRE5G waveform parameters from a previously loaded waveform file
            /// 
            /// @param [in] waveIdString User defined string to identify a loaded waveform
            Pre5GWaveformData GetWaveformData(const StringS &waveIdString);
            
         
            // @brief Configures the RF measure hardware for an ACLR measurement
            // 
            // This API configures the RF measure hardware for an ACLR measurement. This setup may also be used for EVM and power measurements if a single aquisition 
            // measurement is desired. 
            // 
            // @param [in] measurePin RF Pin on which to setup the measurement
            // @param [in] measureLevel Expected peak signal level into the RF measure port (dBm)
            // @param [in] measureFrequency Center frequency at which to make the measurement (Hz)
            // @param [in] BW Pre5G bandwidth of the signal to be measured
            // @param [in] capturePeriodSeconds Period of the measurement in seconds. 
            // @param [in] includeAclr2 Set true if measurement of alternate channels is desired. 
            // @param [in] numDreAverages Number of dynamic range enhancement averages to apply to the measurement. NOTE: If this measurement will also be used for EVM measurements, the number of averages should be set to 1. 
            // @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer. 
            //void AclrMeasureSetup (const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const Pre5GBandwidth &BW, const FloatS &capturePeriodSeconds,   const BoolS &includeAclr2 = true, const UnsignedS numDreAverages = 1,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
            
            // @brief Configures the RF measure hardware for a power measurement
            // 
            // This API configures the RF measure hardware for a PRE5G power measurement. 
            // This API should be used for power measurements only, it will not capture sufficient bandwidth for EVM or ACLR measurements. 
            // 
            // @param [in] measurePin RF Pin on which to setup the measurement
            // @param [in] measureLevel Expected peak signal level into the RF measure port (dBm)
            // @param [in] measureFrequency Center frequency at which to make the measurement (Hz)
            // @param [in] BW Pre5G bandwidth of the signal to be measured
            // @param [in] capturePeriodSeconds Period of the measurement in seconds. 
            // @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer.
            // 
            //void PowerMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const Pre5GBandwidth &BW, const FloatS &capturePeriodSeconds,   RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
        
            
            /// @brief Configures the RF measure hardware for an EVM measurement
            /// 
            /// This API configures the RF measure hardware for a PRE5G EVM measurement
            /// This API should be used for EVM or power measurements only, it will not capture sufficient bandwidth for ACLR measurements. 
            /// 
            /// @param [in] measurePin RF Pin on which to setup the measurement
            /// @param [in] measureLevel Expected peak signal level into the RF measure port (dBm)
            /// @param [in] measureFrequency Center frequency at which to make the measurement (Hz)
            /// @param [in] waveformData PRE5G waveform object describing the signal to be demodulated
            /// @param [in] capturePeriodSeconds 
            /// @param [in] avgs Optional
            /// @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer.
            /// 
            void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const Pre5GWaveformData &waveformData, const FloatS &capturePeriodSeconds,const IntS &avgs =1, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
        
            
        
            // @brief Retrieve channel power after a measurement has been made
            // 
            // This API can be called after execution of a Power, Aclr or Evm measure setup. It measures
            // channel power from the spectrum of the acquired signal
            // 
            // @param [in] RfFreq Center frequency to calculate the power (does not necessarily need to be the center frequency of the measurement, but needs to be within the capture bandwidth)
            // @param [in] BW Pre5GBandwidth of the channel to be measured
            // @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            // @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            // @return Channel power in dBm
            //FloatM  GetChannelPower(const FloatM &RfFreq,const Pre5GBandwidth &BW,  const BoolS &enablePlots = false, const StringS &plotTag = "" );
            
            // @brief Retrieve average power after a measurement has been made
            // 
            // This API can be called after execution of a Power, Aclr, or Evm measure setup. 
            // It measures the average power from the RF envelope of the acquired signal. 
            // This version of the API allows setting of a calculation time gate in seconds. 
            // 
            // @param [in] timeGateStartTime Defines the starting point of the power measurement gate relative to the beginning of the capture (seconds)
            // @param [in] timeGateStopTime Defines the stopping point of the power measurement gate relative to the beginning of the capture (seconds). UTL_VOID will set the gate stop time to the end of the capture.
            // @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            // @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            // @return Average envelope power in dBm
            // FloatM  GetAveragePower(const FloatS &timeGateStartTime = 0, const FloatS &timeGateStopTime = UTL_VOID, const BoolS &enablePlots = false, const StringS &plotTag = "");
            
             // @brief Retrieve average power after a measurement has been made
            // 
            // This API can be called after execution of a Power, Aclr, or Evm measure setup. 
            // It measures the average power from the RF envelope of the acquired signal. 
            // This version of the API allows setting of a calculation time gate in samples. See GetMeasureSampleRateCache() to retrieve
            // the sample rate used by the measurement. See GetMeasureNumSamplesCache() to retrieve the number of smples if required.  
            // 
            // @param [in] timeGateStartSample Defines the starting point of the power measurement gate relative to the beginning of the capture (samples)
            // @param [in] timeGateStopSample Defines the stopping point of the power measurement gate relative to the beginning of the capture (samples). UTL_VOID will set the gate stop time to the end of the capture.
            // @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            // @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            // @param [in] displayPlotAsTime Optional argument to set the x-axis scaling in the plot to seconds rather than samples. Default is false which will set the x-axis scaling to samples 
            // @return Average envelope power in dBm
            //  FloatM  GetAveragePower(const UnsignedS &timeGateStartSample = 0, const UnsignedS &timeGateStopSample = UTL_VOID, const BoolS &enablePlots = false, const StringS &plotTag = "", const BoolS &displayPlotAsTime = false);
           
            // @brief Retrieve average power after a measurement has been made
            // 
            // This API can be called after execution of a Power, Aclr, or Evm measure setup. 
            // It measures the average power from the RF envelope of the acquired signal. 
            // This version of the API measures power over the entire capture period. 
            //
            // @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            // @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            // @return Average envelope power in dBm
            // FloatM  GetAveragePower(const BoolS &enablePlots = false, const StringS &plotTag = "");
           
            // @brief Retrieve ACLR results after a measurement has been made
            // 
            // This API can be called after execution of a ACLR measure setup
            // 
            // @param [in] RfFreq Center frequency to calculate main channel power (does not necessarily need to be the center frequency of the measurement, but needs to be within the capture bandwidth)
            // @param [in] BW Pre5GBandwidth of the signal to be measured
            // @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            // @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            // @return Pre5GAclrResults object
            // Pre5GAclrResults GetAclr(const FloatM &RfFreq, const Pre5GBandwidth &BW, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
        
            // @brief Retrieve EVM results after a measurement has been made
            // 
            // This API can be called after execution of an EVM or ACLR measure setup.
            // 
            // @param [in] waveformData PRE5G waveform object describing the signal to be demodulated
            // @param [out] evmResults Pre5GEvmData object containing demodulation results. 
            // @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            // @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            // @return Demodulation status code. Should be 0 if error free demodulation was executed
            // IntS GetEvm(  Pre5GWaveformData &waveformData, Pre5GEvmData &evmResults, const BoolS &enablePlots = false , const StringS &plotTag = "");
            // IntS GetEvm(  Pre5GWaveformData &waveformData,const Pre5GDemodOptions &demodOpts, Pre5GEvmData &evmResults, const BoolS &enablePlots = false , const StringS &plotTag = "");
           
           // @brief Low level PRE5G demodulator
           // 
           // This API allows demodulation of a raw time domain signal. The user must provide the time domain signal (measArray) from file or 
           // manual digitizer capture. 
           // IntS Evm(FloatM1D &measArray,   Pre5GWaveformData &waveformData, Pre5GTrigger &TRIGGER, FloatS F_IF, FloatS sampleRate, Pre5GEvmData &results, const BoolS &enablePlots = false, const StringS &plotTag = "");
           // IntS  Evm(FloatM1D &measArray,   Pre5GWaveformData &waveformData, Pre5GTrigger &TRIGGER, FloatS F_IF, FloatS sampleRate, const Pre5GDemodOptions &demodOpts, Pre5GEvmData &results, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
            
            // @brief Helper API to retrieve an array of burst periods for a given UD config and link direction
           // FloatS1D GetTddBurstPeriods(const Pre5GUdConfig &uplinkDownlinkConfig, const Pre5GLinkDirection &uplinkOrDownlink);
        
        
        
            /// @brief PRE5G Uplink EVM Calculation
            /// 
         
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array is assumed "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
            /// 
            /// Although there is no limit placed on the max size of this array, the demodulator is designed to operated over 2 slots. Also measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
            /// 
            /// @param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
            /// Like measArray, this input is assumed "complex", where the reference data is required to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
             /// The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 2 slots and measArray contains 20 slots, EVM will only be measured over the first 2 slots. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
            /// 
            /// 
            /// @param [in] TRIGGER Defines the trigger mode of the measurement. See UTL::APPS::PRE5G_TRIGGER for further information
            /// 
            /// @param [in]     sampleRate Parameter which defines the waveform sample rate. 
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// 
            /// @param [out] results Parameter which returns the Pre5GEvmData structure containing rms EVM in percent along with the measured constellation
            /// 
            IntS UplinkEvm  (FloatM1D &measArray, FloatM1D &refArray,const Pre5GTrigger &TRIGGER,const FloatS &sampleRate, Pre5GEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
            
            /// @brief PRE5G Uplink EVM Calculation
            /// 
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array is assumed "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
            /// 
            /// Although there is no limit placed on the max size of this array, the demodulator is designed to operated over 2 slots. Also measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
            /// 
            /// @param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
            /// Like measArray, this input is assumed "complex", where the reference data is required to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
             /// The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 2 slots and measArray contains 20 slots, EVM will only be measured over the first 2 slots. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
            /// 
            /// @param [in] TRIGGER Defines the trigger mode of the measurement. See ::PRE5G_TRIGGER for further information
            /// 
            /// @param [in] sampleRate Parameter which defines the waveform sample rate. 
            /// @param [in] demodOpts 
            /// @param [in] enablePlots Enable debug plots to the DataAnalysis tool
            /// @param [in] plotTag Optional text tag to use when plotting to the DataAnalysis tool
            /// 
            /// @param [out] results Parameter which returns the Pre5GEvmData structure containing rms EVM in percent along with the measured constellation
            /// 
            IntS UplinkEvm  (FloatM1D &measArray, FloatM1D &refArray, const Pre5GTrigger &TRIGGER,const FloatS &sampleRate, const Pre5GDemodOptions &demodOpts, Pre5GEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
             
            /// @brief Given Pre5GBandwidth parameter this API returns the main channel integration bandwidth (in Hz) to be used for power and ACP measurements
            FloatS GetIntegrationBandwidth(const Pre5GBandwidth &bandwidth);
            
             /// @brief Given Pre5GBandwidth parameter this API returns the main channel bandwidth in Hz. 
            FloatS GetChannelBandwidth(const Pre5GBandwidth &bandwidth);
            
            /// @brief Given Pre5GBandwidth parameter this API returns the base sample rate in Hz
            FloatS GetBaseSampleRate(const Pre5GBandwidth &bandwidth);
         
        private:
            /// @brief Register the PRE5G waveform parameters with the .urf waveform parser
            /// 
            /// The PRE5G object registers the required PRE5G waveform parameters with the generic .urf waveform loader. 
            /// The following parameters are registered
            /// 
            /// 
            /// "Pre5GBandwidth" (RF_UNSIGNED)
            /// 
            /// 0    PRE5G_BW_UNDEFINED  
            /// 1    PRE5G_BW_1p4MHZ,        ///< 1.4MHz
            /// 2    PRE5G_BW_1p6MHZ,        ///< 1.6MHz        Not Used
            /// 3    PRE5G_BW_3MHZ,        ///< 3MHz
            /// 4    PRE5G_BW_3p2MHZ,        ///< 3.2MHz        Not Used
            /// 5    PRE5G_BW_5MHZ,        ///< 5MHz
            /// 6    PRE5G_BW_10MHZ,        ///< 10MHz
            /// 7    PRE5G_BW_15MHZ,        ///< 15MHz
            /// 8    PRE5G_BW_20MHZ        ///< 20MHz
            /// 
          
            /// "Pre5GCpType" (RF_UNSIGNED)
         
            /// 0    PRE5G_CP_UNDEFINED  
            /// 1    PRE5G_NCP      ///< Normal Cyclic Prefix
            /// 2    PRE5G_ECP   ///< Extended Cyclic Prefix
            /// 
           
            /// "Pre5GLinkDirection" (RF_UNSIGNED)
            
            /// 0    PRE5G_LINK_UNDEFINED = 0, 
            /// 1    PRE5G_UPLINK,         ///<Uplink signal (handset to base)
            /// 2    PRE5G_DOWNLINK        ///<Downlink signal (base to handset)
            
            /// "Pre5GFrameStructure" (RF_UNSIGNED)
         
            /// 0    PRE5G_FRAME_STRUCTURE_UNDEFINED = 0, 
            /// 1    PRE5G_FRAME_STRUCTURE_FDD,         ///<FDD:Frame structure type 1
            /// 2    PRE5G_FRAME_STRUCTURE_TDD       ///<TDD:Frame structure type 2
            /// 
            /// "Pre5GUDConfig" (RF_UNSIGNED)
         
         
            /// 0    PRE5G_TDD_UD_CONFIG_0
            /// 1    PRE5G_TDD_UD_CONFIG_1
            /// 2    PRE5G_TDD_UD_CONFIG_2
            /// 3    PRE5G_TDD_UD_CONFIG_3
            /// 4    PRE5G_TDD_UD_CONFIG_4
            /// 5    PRE5G_TDD_UD_CONFIG_5
            /// 6    PRE5G_TDD_UD_CONFIG_6
            /// 999    PRE5G_TDD_UD_CONFIG_NONE       //Default for FDD mode. There is no U-D config for frams struct 1
            /// 
            void RegisterRfWaveParameters();
            StringS BandwidthParamToString(const unsigned &bandwidth);
            StringS CyclicParamToString(const unsigned &cyclicNum);
            StringS DirectionParamToString(const unsigned &directionNum);
            
            UnsignedS GetFFTSize(const Pre5GBandwidth &bandwidth);
            UnsignedS GetMaxRB(const Pre5GBandwidth &bandwidth);
            
            RfWaveform m_waveAccess;
            ModDemodLib m_pluginLibAccess;
            
            BoolS m_WantAclr2;
            
            void PlotDemod(const Pre5GEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,  const StringS &optionalPlotID = "");
        
            IntS UplinkEvmInternal  (FloatM1D &measure_array, FloatM1D &reference_array,const std::vector< std::vector<double> > &fastRef,  const Pre5GTrigger &TRIGGER, const FloatS &SAMPLE_RATE, const Pre5GDemodOptions &demodOpts, Pre5GEvmData &results,  const BoolS &enablePlots = false , const StringS &plotTag = "" );
        };
    }; // namespace APPS
};     // namespace UTL

#endif
