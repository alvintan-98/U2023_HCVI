/// @file UTL_ModDemodPre5G.h
/// @brief PRE5G Demodulation Libary
///////////////////////////////////////////////////////////////////
//Name:          UTL_ModDemod5GNR.h
//Purpose:       5GNR Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2018
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Sep 10, 2019   Created
///////////////////////////////////////////////////////////////////
#pragma once

#ifndef _MOD_DEMOD_5GNR_H_
#define _MOD_DEMOD_5GNR_H_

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
            FloatM      evmRmsPct;            ///< Overall RMS Error Vector Magnitude of the signal in percent
            FloatM      dataEvmRmsPct;        ///< RMS Error Vector Magnitude of the data portions of the signal only, in percent
            FloatM         dmrsEvmRmsPct;          ///< RMS Error Vector Magnitude of the DMRS signal only, in percent
            FloatM      iqOffsetdB;         ///< IQ Offset in dB. Represents the magnitude of the carrier leakage. Note: This result is only available when DC offset correction is enabled. 
            
            FloatM1D constellation;
         
            RfPowerSpectrum spectrum;       ///< Optional power spectrum that can be created during the demodulation process
         
        } NR5GEvmData;
        
        
        
        /// Defines the 5GNR Channel bandwidth
        enum NR5G_BANDWIDTH
        {
            NR5G_BW_5MHZ,      ///< Channel Bandwidth of 5MHz. 
            NR5G_BW_10MHZ,     ///< Channel Bandwidth of 10MHz. 
            NR5G_BW_15MHZ,     ///< Channel Bandwidth of 15MHz. 
            NR5G_BW_20MHZ,     ///< Channel Bandwidth of 20MHz.
            NR5G_BW_25MHZ,     ///< Channel Bandwidth of 25MHz.
            NR5G_BW_30MHZ,     ///< Channel Bandwidth of 30MHz.            
            NR5G_BW_40MHZ,     ///< Channel Bandwidth of 40MHz.            
            NR5G_BW_50MHZ,     ///< Channel Bandwidth of 50MHz.
            NR5G_BW_60MHZ,     ///< Channel Bandwidth of 60MHz.
            NR5G_BW_70MHZ,     ///< Channel Bandwidth of 70MHz.
            NR5G_BW_80MHZ,     ///< Channel Bandwidth of 80MHz.
            NR5G_BW_90MHZ,     ///< Channel Bandwidth of 90MHz.
            NR5G_BW_100MHZ,    ///< Channel Bandwidth of 100MHz.
            NR5G_BW_200MHZ,    ///< Channel Bandwidth of 200MHz.
            NR5G_BW_400MHZ,    ///< Channel Bandwidth of 400MHz.
            NR5G_BW_35MHZ,     ///< Channel Bandwidth of 35MHz. Added for Release 17. 
            NR5G_BW_45MHZ      ///< Channel Bandwidth of 45MHz. Added for Release 17.
        };
        /// See UTL::APPS::NR5G_BANDWIDTH for more details.
        typedef EnumS <NR5G_BANDWIDTH> NR5GBandwidth;
        
        /// Defines the 5G NR Frequency Range
        enum NR5G_FREQ_RANGE
        {
            NR5G_FR1, ///< Sub 6GHz
            NR5G_FR2  ///< Above 6GHz
        };
        /// See UTL::APPS::NR5G_FREQ_RANGE for more details.
        typedef EnumS <NR5G_FREQ_RANGE> NR5GFreqRange;
        
        /// Defines the demodulator syncrhonization mode
        enum NR5G_SYNC_MODE
        {
            NR5G_FREE_RUN,          ///< Capture timing is made asynchronously. NR5G frame may be anywhere in the capture.
            NR5G_TRIGGERED,         ///< Capture was triggered. Beginning of the NR5G frame is guaranteed to occur at the beginning of the capture
            NR5G_TRIGGERED_BURST    ///< Capture is triggered. Sync fields are at the beginning of the capture. Assumes the waveform is an RF burst and the demod will not wrap around the end of the capture in the analysis. 
        };
        /// See UTL::APPS::NR5G_SYNC_MODE for more details.
        typedef EnumS <NR5G_SYNC_MODE> NR5GSyncMode;
        
        /// Defines the waveform Numerology
        enum NR5G_NUMEROLOGY
        {
            NR5G_15KHZ_SCS,     ///< Mu0        15kHz subcarrier spacing
            NR5G_30KHZ_SCS,     ///< Mu1        30kHz subcarrier spacing
            NR5G_60KHZNCP_SCS,  ///< Mu2 with Normal Cyclic Prefix    60kHz subcarrier spacing
            NR5G_60KHZECP_SCS,  ///< Mu2 with Extended Cyclic Prefix    60kHz subcarrier spacing
            NR5G_120KHZ_SCS,     ///< Mu3        120kHz subcarrier spacing
            NR5G_240KHZ_SCS     ///< Mu4        240kHz subcarrier spacing
        };
        /// See UTL::APPS::NR5G_NUMEROLOGY for more details.
        typedef EnumS <NR5G_NUMEROLOGY> NR5GNumerology;
        
        /// Defines the duration of the DMRS signal in the waveform
        enum NR5G_DMRS_DURATION
        {
            NR5G_DMRS_SINGLE_SYMBOL,     ///< Single symbol DMRS length
            NR5G_DMRS_DUAL_SYMBOL       ///< Dual symbol DMRS length
        };
        /// See UTL::APPS::NR5G_DMRS_DURATION for more details.
        typedef EnumS <NR5G_DMRS_DURATION> NR5GDmrsDuration;
        
        /// Defines the mapping type of the PUSCH channel 
        enum NR5G_PUSCH_MAPPING_TYPE
        {
            NR5G_PUSCH_TYPEA,        ///< Type A PUSCH mapping 
            NR5G_PUSCH_TYPEB        ///< Type B PUSCH mapping
        };
        /// See UTL::APPS::NR5G_PUSCH_MAPPING_TYPE for more details.
        typedef EnumS <NR5G_PUSCH_MAPPING_TYPE> NR5GPuschMapping;
        
        
        /// Defines the DMRS position for PUSCH mappint type A only. 
        enum NR5G_DMRS_TYPEA_POS
        {
            NR5G_DMRS_POS2,         ///< Position 2 for DMRS 
            NR5G_DMRS_POS3            ///< Position 3 for DMRS
        };
        /// See UTL::APPS::NR5G_DMRS_TYPEA_POS for more details. 
        typedef EnumS <NR5G_DMRS_TYPEA_POS> NR5GDmrsPosition; 
        
        
        /// Defines the DMRS configuration type
        enum NR5G_DMRS_CONFIG
        {
            NR5G_DMRS_CONFIG_TYPE1,     ///< DMRS configuration Type 1
            NR5G_DMRS_CONFIG_TYPE2        ///< DMRS configuration Type 2
        };
        /// See UTL::APPS::NR5G_DMRS_CONFIG for more details. 
        typedef EnumS <NR5G_DMRS_CONFIG> NR5GDmrsConfig;
        
        /// @brief Status of waveform reference data precomputation
        enum NR5G_PRECOMPUTE_STATUS
        {
            NR5G_PC_OK,             ///< Computation of reference data completed. Reference Data OK
            NR5G_PC_HIGH_EVM,       ///< Computation of reference data failed due to high EVM. Reference Data is not usable.
            NR5G_PC_INVALID_PARAMS  ///< Computation of reference data failed due to incorrect wave params. Reference Data is not usable.
        }; 
        
        /// @brief Type of resampling, upsample the reference/downsample the received signal
        enum NR5G_RESAMPLE_MODE
        {
            NR5G_DOWNSAMPLE_ONLY,   ///<  /Default (it is the fastest) When the reference sample rate < measure sample rate, the measured signal is downsampled to the reference sample rate. 
            NR5G_RESAMPLE_REF       ///< When the reference sample rate is different then the reference is up/down sampled to the measured sample rate.
            // NR5G_RESAMPLE_CAPTURE // TO DO for the future - 
        };
        /// See UTL::APPS::NR5G_RESAMPLE_MODE for more details.
        typedef EnumS <NR5G_RESAMPLE_MODE> NR5GResampleMode;
        
        /// @brief 5G NR Demodulator Configuration Options
        class NR5GDemodOptions
        {
        
        public:
            NR5GDemodOptions()
            {
                enableDcOffsetCorrection = false;
                demodSyncMode = NR5G_FREE_RUN;
                enableSpectrum = false;
                spectrumRBW = 100e3;
                spectrumCenterFreq = 0.0;
                spectrumOverlap = 0.5;
                debug = 0;
            };
            
            BoolS enableDcOffsetCorrection; ///< When set true the demodulator will compensate for any I/Q offset present in the signal. The I/Q offset is compensated per-slot. This feature is useful for testing transceivers or modulators, where the carrier leakage of the DUT may impact the EVM at subcarriers near DC. Default is false. 
          
            NR5G_SYNC_MODE demodSyncMode; ///<Specifies the synchronization mode of the demodulator. Default is free running sycnchronization
          
              
            BoolS enableSpectrum;       ///<Enables calculation of a RF power spectrum during the demod calculation. This is disabled by default. The spectrum will be available in the NR5GEvmData results struct. 
            FloatS spectrumRBW;         ///<Specifies the desired RBW of the RfPowerSpectrum. Default is 100KHz.
            FloatS spectrumCenterFreq;  ///<Specifies the center frequency of the RfPowerSpectrum. Default is 0Hz.
            FloatS spectrumOverlap;     ///<Specifies the overlap of the RfPowerSpectrum calculation. Default is 0.5. 
          
          
            IntS debug;
        };
        
        
        /// @brief Structure of PRE5G Waveform Data
        class NR5GWaveformData:public BasicRfWaveform
        {
        public:
            NR5GWaveformData();
            
            NR5G_BANDWIDTH  channelBandwidth;
            NR5G_FREQ_RANGE    frequencyRange;
            NR5G_NUMEROLOGY    numerology;
            
             NR5G_PUSCH_MAPPING_TYPE puschMappingType;
            NR5G_DMRS_DURATION dmrsDuration;
            NR5G_DMRS_TYPEA_POS dmrsPosition;
            NR5G_DMRS_CONFIG dmrsConfiguration;
            int dmrsAddPos;
         
            bool transformPrecodingEnabled;
         
            FloatM1D    refArray;       ///<Reference waveform array for the demodulator
            FloatS      refSampleRate;  ///<Sample rate of the reference waveform specified in Hz
            
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
        };
        

        /// @brief Structure of PRE5G Waveform Data With Pre-compute cache for demodulation
        class NR5GWaveformDataPc:public NR5GWaveformData
        {
        public:
            NR5GWaveformDataPc();
            
            /// @brief Load the waveform data from disk. 
            
            /// This version allows precalculation of reference data which may be used by the demodulator at runtime.
            /// preComputeDemodData = true will enable generation of reference data upon loading the waveform. 
            int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath, const BoolS &preComputeDemodData);


            /// @brief Load the waveform data from disk with preset precomputeDemodData set to false. 
            
            /// This version allows precalculation of reference data which may be used by the demodulator at runtime.
            /// preComputeDemodData = true will enable generation of reference data upon loading the waveform. 
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath) override;


            /// @brief PrecomputeDemodData
             
            /// This method may be used to demodulate the reference signal and 
            /// precalculate data that may be used by the demodulator during the
            /// measurement. Precomputing this data at load time will allow  
            /// for a faster demodulation at runtime. 
             
            /// This particular API should be used when the refArray has
            /// been set manually. If the waveform data is loaded from .urf file 
            /// the demodulator data may be calculated by setting the preComputeDemodData
            /// argument of the LoadFromFile API. 
            /// Note, if the raw baseband waveform has EVM>0.25 the reference data will not be computed.
            NR5G_PRECOMPUTE_STATUS PrecomputeDemodData(const BoolS printErrors);
            
            /// @brief Clears the precomputed reference data 
            void ClearPrecomputeDemodData();
 
        private:

            std::vector< std::vector<std::complex<double> > > m_demodPrecomputeData;
             
            // &m_data[s][0] <=> complex<double> *
            // &m_data[s][0] <=> vector<complex<double>> *   *array[]
             int m_totalNumSymb;
             int m_fftSizePc;
             
             
             friend class ModDemod5GNR; 

        };

        
        /// @brief 5G NR Demodulator Configuration Settings
        class NR5GDemodConfiguration
        {
        
        public:
            NR5GDemodConfiguration()
            {
                channelBandwidth = NR5G_BW_100MHZ;
                frequencyRange = NR5G_FR1;
                numerology = NR5G_30KHZ_SCS;
                dmrsDuration = NR5G_DMRS_SINGLE_SYMBOL;
                puschMappingType = NR5G_PUSCH_TYPEA;
                dmrsPosition = NR5G_DMRS_POS2;
                dmrsConfiguration = NR5G_DMRS_CONFIG_TYPE1;  
                dmrsAddPos = 1;
                transformPrecodingEnabled = true; ///< Transform precoding enabled = DFT-S-OFDM
            };
            NR5GDemodConfiguration(const NR5GWaveformData &waveData);
            
            void ConfigureFromWaveform(const NR5GWaveformData &waveData);
            
            NR5G_BANDWIDTH  channelBandwidth;
            NR5G_FREQ_RANGE    frequencyRange;
            NR5G_NUMEROLOGY    numerology;
            
            NR5G_PUSCH_MAPPING_TYPE puschMappingType;
            NR5G_DMRS_DURATION dmrsDuration;
            NR5G_DMRS_TYPEA_POS dmrsPosition;
            NR5G_DMRS_CONFIG dmrsConfiguration;
            int dmrsAddPos;
         
            bool transformPrecodingEnabled;
         
        };
        
         
        /// @brief 5GNR 
        class ModDemod5GNR:  public ModDemodHw     
        {
        public:
            ModDemod5GNR();
            ~ModDemod5GNR();
           
            // @brief Not Supported
        
            // @brief Retrieves PRE5G waveform parameters from a previously loaded waveform file
            // 
            // @param [in] waveIdString User defined string to identify a loaded waveform
            // Pre5GWaveformData GetWaveformData(const StringS &waveIdString);
            
          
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
            void EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const NR5GWaveformData &waveformData, const FloatS &capturePeriodSeconds,const IntS &avgs =1, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
        
            
         
            IntS PUSCHDemod  (FloatM1D &measArray, FloatM1D &refArray, const FloatS &sampleRate, NR5GDemodConfiguration &demodConfiguration, NR5GEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
            
            
         
            IntS PUSCHDemod  (FloatM1D &measArray, FloatM1D &refArray, const FloatS &sampleRate, NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts, NR5GEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
           
              
             
            IntS PUSCHDemod (FloatM1D &measArray, NR5GWaveformData &waveData, const FloatS &sampleRate, NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts, NR5GEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "" );
             
            // uses the Precompute Object with the fft for the reference array already precomputed within the LoadFromFile    
            IntS PUSCHDemod (FloatM1D &measArray, NR5GWaveformDataPc &waveData, const FloatS &sampleRate, NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts, NR5GEvmData &results, const BoolS &enablePlots = false , const StringS &plotTag = "");
 
             
             
            IntS PUSCHDemod  (FloatS1D measArray, FloatS1D refArray, const FloatS sampleRate, NR5GDemodConfiguration demodConfiguration, const NR5GDemodOptions demodOpts, FloatS1D &results);

            
             
            /// @brief Given NR5GBandwidth parameter this API returns the main channel integration bandwidth (in Hz) to be used for power and ACP measurements
             FloatS GetIntegrationBandwidth(const NR5GBandwidth &bandwidth, const NR5GFreqRange &freqRange);
            
             /// @brief Given NR5GBandwidth parameter this API returns the main channel bandwidth in Hz. 
            FloatS GetChannelBandwidth(const NR5GBandwidth &bandwidth);

            
            /// @brief Given Pre5GBandwidth parameter this API returns the base sample rate in Hz
            //FloatS GetBaseSampleRate(const Pre5GBandwidth &bandwidth);
            
         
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
            
            RfWaveform m_waveAccess;
            ModDemodLib m_pluginLibAccess;
            
            void PlotDemod(const NR5GEvmData &data, const FloatM1D &timeDomain, const FloatS &sampleRate,  const StringS &optionalPlotID = "");
            IntS PUSCHDemodInternal  (FloatM1D &measArray, FloatM1D &refArray, std::vector< std::vector< std::complex<double> > > &refSymArray, const FloatS &refSampleRate,  const FloatS &sampleRate, NR5GDemodConfiguration &demodConfiguration, const NR5GDemodOptions &demodOpts, NR5GEvmData &results, const BoolS &enablePlots, const StringS &plotTag );
        
        };
    }; // namespace APPS
};     // namespace UTL

#endif
