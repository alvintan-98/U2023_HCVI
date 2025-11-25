/// @file UTL_ModDemodDot11AX.h
/// @brief OFDM Demodulation Library for 802.11ax

#pragma once
 
#include "Unison.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodDot11Ofdm.h"
#include "UTL_ModDemodDot11axEnums.h"

namespace UTL {
    namespace APPS {

        class AxPlotData;
        
        /// @brief Status of waveform reference data precomputation
        enum DOT11AX_PRECOMPUTE_STATUS
        {
            DOT11AX_PC_OK,              ///< Computation of reference data completed. Reference Data OK
            DOT11AX_PC_HIGH_EVM,        ///< Computation of reference data failed due to high EVM. Reference Data is not usable.
            DOT11AX_PC_INVALID_PARAMS   ///< Computation of reference data failed due to incorrect wave params. Reference Data is not usable.
        };
        
        
        enum DOT11AX_DB_MODES{DOT11AX_DB_SAMPLE_CLK_COMP=0x8000};
        
        /// @brief Structure of 802.11ax Waveform Data
        class Dot11AxWaveformData:public BasicRfWaveform
        {
        public:
            Dot11AxWaveformData();
        
            FloatM1D    refArray;       /// <Reference waveform array for the demodulator
            FloatS      refSampleRate;  /// <Sample rate of the reference waveform specified in Hz
            
            
            
            DOT11AX_CYCLIC_PREFIX_INTERVAL  cyclicPrefix;   /// < {CP_1_16TH, CP_1_8TH, CP_1_4TH};
            DOT11AX_PPDU_FORMAT ppduFormat;  /// < {NON_HT, HT_MM, HT_GF, VHT, HE_SU, HE_MU, HE_EXT_SU, HE_TRIG};
            DOT11AX_SIGNAL_BANDWIDTH signalBandwidth;  /// <{BW_20, BW_40, BW_80, BW_160};
            DOT11AX_HE_LTF_LENGTH heLtfLength;  /// <{HE_LTF_1X, HE_LTF_2X, HE_LTF_4X};
            
    
            
            /// @brief Load the waveform data from disk
            virtual int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath);
        
           
               
        };
         
        /// @brief Structure of 802.11ax Waveform Data With Pre-compute cache for demodulation
        class Dot11AxWaveformDataPc:public Dot11AxWaveformData
        {
        public:
            Dot11AxWaveformDataPc();

            /// @brief Load the waveform data from disk. 
            
            /// This version allows precalculation of reference data which may be used by the demodulator at runtime.
            /// preComputeDemodData = true will enable generation of reference data upon loading the waveform. 
            /// Note, if the raw baseband waveform has EVM>0.25 the reference data will not be computed.
            int LoadFromFile(const StringS &waveIdString, const StringS &waveformFilePath, const BoolS &preComputeDemodData);
            
            
            /// @brief PrecomputeDemodData
             
            /// This method may be used to demodulate the reference signal and 
            /// precalculate data that may be used by the demodulator during the
            /// measurement. Precomputing this data at load time will allow the 
            /// for a faster demodulation at runtime. 
             
            /// This particular API should be used when the refArray has
            /// been set manually. If the waveform data is loaded from .urf file 
            /// the demodulator data may be calculated by setting the preComputeDemodData
            /// argument of the LoadFromFile API. 
            /// Note, if the raw baseband waveform has EVM>0.25 the reference data will not be computed.
            DOT11AX_PRECOMPUTE_STATUS PrecomputeDemodData(const BoolS printErrors);
            
            
            /// @brief Clears the precomputed reference data 
            void ClearPrecomputeDemodData();
 
        private:

             std::vector< std::vector<double> > demodPrecomputeData;
             std::vector< std::vector<double> > demodPrecomputeData2;
             
             
             friend class ModDemodDot11AX;
        

        };
         
        /// @brief 802.11ax Demodulator   Options
        class Dot11axDemodOptions
        {
        
        public:
            Dot11axDemodOptions();
          
            DOT11_EQUALIZER_TRAINING equalizerTraining; 
            DOT11_TRIGGER synchronizationMode; 
        
            bool enablePilotPhaseTracking;
            bool enablePilotMagnitudeTracking; 
            int dbg;
            
        };
        
         /// @brief 802.11ax Demodulator Configuration 
        class Dot11axDemodConfiguration
        {
        
        public:
            Dot11axDemodConfiguration()
            {
                heLtfLength = HE_LTF_4X;
                dataCyclicPrefixLength = CP_1_4TH; 
                ppduFormat = HE_SU; 
                signalBandwidth = BW_80;
            };
            Dot11axDemodConfiguration(const Dot11AxWaveformData &waveData);
            
            void ConfigureFromWaveform(const Dot11AxWaveformData &waveData);
            
            DOT11AX_HE_LTF_LENGTH heLtfLength;
            DOT11AX_CYCLIC_PREFIX_INTERVAL dataCyclicPrefixLength; 
            
            DOT11AX_PPDU_FORMAT ppduFormat; 
            DOT11AX_SIGNAL_BANDWIDTH signalBandwidth;
         
        };
        
        
        class ModDemodDot11AX:  public ModDemodHw
        {
         public:
         
         
            ModDemodDot11AX();
           ~ModDemodDot11AX();
           
           
            void  EvmMeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency,const FloatS &capturePeriod, const DOT11AX_SIGNAL_BANDWIDTH chanBandwidth, const UnsignedS &averages, RfTriggerSource &trigger);
        
           
        
            /// @brief OFDM Demodulator supporting 802.11a/g/n/j/p/ac/ax/be
            /// 
            /// This demodulator supports the following:
            /// -    802.11 EHT, HE, VHT, HT and Non-HT Modes
            /// -    BPSK, QPSK, 16QAM, 64QAM, 256QAM, 1024QAM and 4096QAM Modulation schemes
            /// -    20MHz, 40MHz, 80MHz, 160MHz and 320MHz bandwidths
            /// -    Continuous or triggered demodulation
            /// -  Debug Display in the data analysis tool
            /// 
            /// @param [in] measArray Float array of captured data from the digitizer. \n\n
            /// This array is treated as "complex", where the captured data is assumed to be at baseband. The "Complex" array format is defined as a single dimension array of interleaved I/Q pairs. (IQIQIQIQIQ)\n\n
            /// Although there is no limit placed on the max size of this array (aside from physical memory limitations of the workstation), the demodulator is designed to operate over a maximum of 140 symbols. In the situation where measArray contains more than 140 symbols worth of data, only the first 140 symbols will be utilized in the evm calculation. measArray must also be at least as long as refArray and should <b>NOT</b> be odd in length.\n\n
            /// 
            /// @param [in] refArray Float array of reference data corresponding to the baseband source waveforms.\n\n
            /// Like measArray, this input array is treated as "complex", where the reference data is assumed to be at baseband. The "complex" data format is defined as a single dimension array of interleaved I/Q pairs.\n\n
            /// The length of active data in this array defines the number of symbols that will be measured in measArray. For example, if refArray contains 10 symbols and measArray contains 20 symbols, EVM will only be measured over the first 10 symbols. Generally this reference array will be provided along with the baseband source waveforms. It is not a requirement that the reference and capture arrays be the same length, so make sure the correct reference waveforms are being used for a given set of baseband source waveforms. \n\n
            /// @param sampleRate    Float variable which specifies the digitizer sample rate
            /// @param demodConfig 
            /// @param demodOptions 
            /// @param [out] evmResults Structure of results returned from the demodulator. See UTL::APPS::OfdmEvmData for further information \n
            /// @param enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
            /// @param plotTag Optional label for the debug display in the data analysis tool. \n
            IntS  OfdmDemod               (FloatM1D &measArray, FloatM1D &refArray, const FloatS sampleRate,Dot11axDemodConfiguration &demodConfig, Dot11axDemodOptions &demodOptions, OfdmEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");
            IntS  OfdmDemod               (FloatM1D &measArray, Dot11AxWaveformData &waveData,  const FloatS sampleRate , Dot11axDemodOptions &demodOptions, OfdmEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");

            IntS OfdmDemod                (const FloatS1D measArray,const FloatS1D refArray, const FloatS sampleRate, const Dot11axDemodConfiguration demodConfig, const Dot11axDemodOptions demodOptions, FloatS1D &evmResults);                 
           
           
            IntS  OfdmDemod               (FloatM1D &measArray, Dot11AxWaveformDataPc &waveData,  const FloatS sampleRate , Dot11axDemodOptions &demodOptions, OfdmEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");

        private:
            void Plot (const AxPlotData &plotData, const StringS &optionalPlotID);
            void RegisterRfWaveParameters();
         
            RfWaveform m_waveAccess;
            ModDemodLib m_pluginAccess;
            
            
            IntS OfdmDemodInternal(FloatM1D &measArray, FloatM1D &refArray,  std::vector< std::vector<double>> &refSymArray,  std::vector< std::vector<double> > &refArrayVector, const FloatS sampleRate,
                                Dot11axDemodConfiguration &demodConfig, Dot11axDemodOptions &demodOptions,
                                OfdmEvmData &evmResults, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
        };
         
    }; // namespace APPS
};     // namespace UTL
