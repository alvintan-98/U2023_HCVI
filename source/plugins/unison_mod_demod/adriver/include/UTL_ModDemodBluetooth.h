/** @file UTL_ModDemodBluetooth.h
 * @brief Bluetooth Measurement API's
 * 
 */
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodBluetooth.h
//Purpose:       Bluetooth library
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Sep 4, 2013   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_BLUETOOTH_H_
#define _MOD_DEMOD_BLUETOOTH_H_

#include "Unison.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodWaveform.h"

namespace UTL {
    namespace APPS {

        class BluetootheWaveformData: public BasicRfWaveform{};
        
        /// Defines the Bluetooth Packet Type
        enum BTLE_SYMBOL_RATE
        {
            BTLE_SYM_RATE_1M,
            BTLE_SYM_RATE_2M 
         
        };
        typedef EnumS <BTLE_SYMBOL_RATE> BtLeSymbolRate;
        
        
        /// @brief Structure of data returned by the Bluetooth analysis routines
        typedef struct
        {
            FloatM      initialCarrierFrequencyError;        /// <Initial carrier frequency error of the packet
            FloatM      preambleAveragePower;    /// <Average power of the GFSK preamble expressed in dBm (Not currently supported)
            FloatM      preamblePeakPower;      /// <Peak power of the GFSK preamble expressed in dBm (Not currently supported)
            
            UnsignedM   packetStartSampleIndex;       /// <Sample location in the envelope signal where the packet begins
            UnsignedM   packetStopSampleIndex;       /// <Sample location in the envelope signal where the packet ends;
             
        } BluetoothData;
        
        /// @brief Structure of data returned by the Bluetooth Standard Rate Modulation Characteristics Demodulator
        class BluetoothModCharResults
        {
        public:
        
            IntM numBlocksAnalyzed;
            IntM numBlocksAnalyzedDrift;
            IntM pduType;
            IntM dataStartIndex;
            
            FloatM minDeviation;
            FloatM maxDeviation;
            FloatM avgDeviation; 
            
            FloatM maxDriftPer50us;
            FloatM maxDriftRelativeToF0;
            FloatM F0;
            IntM maxDriftRelativeToF0Block;
            
            IntM driftAnalysisStartIdx;
            IntM driftAnalysisStopIdx;
            
            IntM minDeviationLoc;
            IntM maxDeviationLoc;
            
            
            
            FloatM1D demodfsk;
            FloatM1D envelope;
        
        };
        
        /// @brief Structure of data returned by the Bluetooth EDR Demodulator
        class BluetoothEdrDemodResults
        {
        public:
            BluetoothEdrDemodResults();
            
            
            FloatM rmsEvmPct;   /// <RMS EVM in percent
            FloatM rmsDevm;     /// <RMS DEVM in percent
            FloatM peakDevm;    /// <Peak DEVM value in percent
            UnsignedM peakDevmLocation;   /// <Symbol number where the peak DEVM value occurs
            FloatM devm99pct;   /// <RMS DEVM value for which 99% of the measured DEVM symbol values are lower
            FloatM carrierFrequencyError; /// <Average carrier frequency error (relative to center channel) in Hz
            FloatM maximumEdrBlockFrequencyError; /// <Maximum carrier frequency error (relative to the center channel) of all measured EDR 50Symbol blocks in Hz. Note: This value is only populated if EDR Frequency Tracking is enabled
            FloatM rmsPhaseErrorDegrees; /// <RMS phase error in degrees
            FloatM rmsMagErrorPct;      /// <RMS Magnitude error in percent
            FloatM gfskBurstPowerdBm;   /// <Power of the GFSK portion of the measured signal
            FloatM edrBurstPowerdBm;    /// <Power of the EDR portion of the measured signal
            
            IntM numSlots;      /// <Number of bluetooth timeslots occupied by the burst
            IntM burstDurationSamples;/// <Duration of the RF burst in samples
            IntM oversamplingRatio; /// <Oversampling ratio (number of samples per symbol) used in the analysis
            IntM edrSyncLocation;   /// <Sample location at which the EDR synchronization field was found
            IntM burstStartIndex; /// <Location of burst start in main time domain signal
            
         
            FloatM1D GfskDeviationSignal;
        
        };
        
        /// @brief Optional arguments to the Bluetooth EDR Demodulator API
        class BluetoothEdrDemodOptions
        {
        
        public:
            BluetoothEdrDemodOptions();
            
             /// @brief Number of PSK symbols to include in the demodulation analysis. 
             /// Default is UTL_VOID, which allows the demodulator to automatically determine the number of symbols to use
             /// This parameter does not involve the power measurements
            IntS numberOfPskSymbolsToAnalyze;      
            
            /// @brief Enables or disables tracking of carrier phase drift over the packet
            /// Default value is false, carrier frequency drift will not be tracked or compensated. 
            /// If set true the center frequency offset will be tracked over the DPSK portion 
            /// of the packet and the measured signal will be compensated. 
            /// Tracking will reduce the measured DEVM/EVM.
            /// Tracking is accomplished by paritioning the incoming packet into 50 symbol blocks. Each
            /// 50 symbol block is analyzed to compute the frequency error of the block and this error
            /// is then used to compensate the block. 
            /// When this option is enabled the maximum frequency error out of all the 50us blocks is returned to the user
            /// as a result of the demodulation process. 
            /// In the event that the incoming packet does not contain an exact multiple of 50 symbol blocks, the error is calculated for the last
            /// block using a reduced number of symbols but this partial block is not used in the maximum frequency error calculation. 
            BoolS enablePskDriftTracking;
            
            /// @brief Controls the power calculation backoff factor for the GFSK portion of the RF burst
            /// The GfskPowerBackoffFactor specifies the percentage of the GFSK waveform which will be omitted from 
            /// the power calculation at the beginning and end of the GFSK portion. The default value is 0.1 and so
            /// the power calculation is made from 10% to 90% of the GFSK time period.
            /// Max value is 0.3, min value is 0.0;
            FloatS GfskPowerBackoffFactor;
            
            /// @brief Controls the power calculation backoff factor for the DPSK portion of the RF burst
            /// The DpskPowerBackoffFactor specifies the percentage of the DPSK signal which will be omitted from
            /// the power calculation at the beginning and end of the DPSK portion of the burst. The default value is 0.1 and so 
            /// the power calculatino is made from 10% to 90% of the DPSK time period.
            /// Max value is 0.3, min value is 0.0;
            FloatS DpskPowerBackoffFactor; 
        
            /// @brief Enables or disables the raw deviation array as a returned parameter from the demodulator
            /// Default value is false, the raw deviation array will not be returned
            /// Set this value to true if the deviaton array is required for post processing and custom measurements
            BoolS returnDemodulatedDeviationArray;

            FloatS pulseDetectHoldoffTimeSeconds;
            IntS phaseIntSymbols;
        
        
        };
        /// @brief Optional arguments to the Bluetooth LE Demodulator API
        class BluetoothLeDemodOptions
        {
        
        public:
            BluetoothLeDemodOptions();
        
        
            /// @brief Specifies the number of bursts in the capture to analyze
            /// 
            /// Specifies the number of bursts in the capture to analyze. If set to -1 (the default) all of the detected bursts in the capture will
            /// be analyzed.
            IntS numberOfBurstsToAnalyze;
            
            /// @brief Specifies the starting burst in the analysis
            /// 
            /// The variable is used to specify the burst number (0 based) where the analysis will begin. The default is 0, which will 
            /// start the analysis on the first detected burst in the capture
            IntS burstStartOffset;
            
            BoolS disablePacketLengthMask;
            
            /// @brief Specifies the symbol rate of the Bluetooth LE signal. 
            /// 
            /// Default value is     BTLE_SYM_RATE_1M,
            BTLE_SYMBOL_RATE symbolRate;
            
            
        };
        
        
        /// @brief Structure of data returned by the Bluetooth LE Demodulator
        class BluetoothLeDemodResults
        {
        public:
            BluetoothLeDemodResults();
            
            UnsignedM1D syncStartIndices;
            
            //General Results
            FloatM1D F0;            /// <Initial carrier frequency measurement for each detected burst 
            FloatM1D BurstPower;    /// <Average Power in dBm for each detected burst. Power is calculated over 20% to 80% of the burst duration
            FloatM1D BurstPeakPower; /// <Power in dBmPeak for each detected burst. Peak power is calculated over the entire duration of the burst, starting from the beginning of the first bit in the preamble.
            UnsignedM1D PacketType; /// <Packet type for each detected burst. 1=0x0F data payload 2=0xAA data payload, otherwise unknown
            UnsignedM1D BurstStartIndices; /// <Sample index value representing the start of each detected burst in the raw time domain capture
            UnsignedM1D BurstDuration;  /// <Duration in samples of the detected burst
            UnsignedM1D PduLengthOctets; /// <Decoded number of octets in the payload
            UnsignedM1D PduStartIndex;
            
            UnsignedS OversamplingRatio;  /// <Measure Oversampling Ratio
            
            FloatM2D DemodSignal; /// <Demodulated bluetooth packet array for each detected burst. [burstNumberIndex][burstArrayIndex]
            
            UnsignedM NumBurstsAnalyzed;    /// <Number of detected bursts
            
            //Modulation Characteristics
            FloatM1D dFxAverage;    /// <Array of either dF1Average or dF2Average values, depending on packet type. For Packet type 1 this will contain dF1Avg values and for packet type 2 will contain dF2Avg values. dF1/2Avg is defined as the average frequency value of all deltaF1max or deltaF2max frequencies. 
            
            UnsignedM1D FxCcfNumValuesPerBurst; /// <Number of F1/2ccf values calculated per burst. The array is indexed by burst.
            FloatM2D FxCcf; /// <f1ccf or f2ccf values, depending on packet type. Array is indexed: [burst index][ccfIndex].  Ccf is the sequence center frequency and is either calculated as the average frequency of all samples over each 10101010 sequence (Packet 2) or 00001111 sequence (packet type 1)
            
            UnsignedM1D dFxMaxNumValuesPerBurst;     /// <Number of dF1Max or dF2Max values calculated per burst. Array is indexed by burst
            FloatM2D dFxMaxValues; /// <dF1Max or dF2Max values depending on packet type. Array is indexed: [burst index][dFxMaxIndex]. dF1Max/dF2Max is defined as the absolute value of the frequency offset from f1ccf or f2ccf. dF1Max is calculated as the average frequency of the samples within each bit period, where dF2Max is calculated as the max deviation from f2ccf for ecah individual data bit.
            
            //Drift
            UnsignedM1D FnNumValuesPerBurst;   /// <Number of Fn values beasured per detected burst
            FloatM2D Fn;    /// <Array of Fn values per burst. Array is indexed: [burst index][FnIndex]. Fn is defined as the integral sum of the FM demodulated signal in 10-bit intervals over the payload portion of the burst, not including the CRC fields of the packet. 
            UnsignedM1D DriftPer50usNumValuesPerBurst;  /// <Number of frequency drift/50us values calculated per burst      
            FloatM2D DriftPer50us;  /// <Array of drift values per 50us calculated per burst. Array is indexed: [burst index][driftIndex]
            FloatM1D MaxDriftPer50us; /// <Maximum drift/50us for each burst
            FloatM1D MaxDriftFromPreamble; /// <Maxumum drift from the preamble center frequency for each burst
            
            
            /// @brief Returns the average F0 (initial carrier frequency offset) for all packets included in the analysis
            /// 
            /// F0 is measured by integrating frequency over the preamble portion of the packet. The F0 value for each detected burst is average and returned by this API. 
            FloatM GetF0Average();
            
            
            /// @brief Returns the delta F1avg value for all packets included in the analysis
            /// 
            /// This method returns the average frequency value of all deltaF1max frequencies included in the analysis. 
            /// The value returned is the average for all packets including the 11110000 payload sequence. 
            /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 11110000 payload sequence. 
            FloatM GetDeltaF1Average();
            
            /// @brief Returns the delta F2avg value for all packets included in the analysis
            /// 
            /// This method returns the average frequency value of all deltaF2max frequencies included in the analysis. 
            /// The value returned is the average for all packets including the 10101010 payload sequence. 
            /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 10101010 payload sequence. 
            FloatM GetDeltaF2Average();
            
            /// @brief Returns the maximum delta F1Max value for all packets included in the analysis
            /// 
            /// This method returns the maximum of all deltaF1max values included in the analysis. This is the maximum deviation value 
            /// for all measured packets with a 11110000 payload sequence
            /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 11110000 payload sequence. 
            FloatM GetMaximumDeltaF1Max();
            
            /// @brief Returns the minimum delta F1Max value for all packets included in the analysis
            /// 
            /// This method returns the minimum of all deltaF1max values included in the analysis. This is the minimum deviation value 
            /// for all measured packets with a 11110000 payload sequence
            /// A value of 0.0Hz will be returned if the analysis did not include valid packets including the 11110000 payload sequence. 
            FloatM GetMinimumDeltaF1Max();
            
            /// @brief Returns the maximum delta F2Max for all packets included in the analysis
            /// 
            /// This method returns the maximum of all deltaF2Max values included in the analysis. This is the maximum deviation value
            /// for all measured packets with a 10101010 payload sequence
            FloatM GetMaximumDeltaF2Max();
            
            
            /// @brief Returns the minimum delta F2Max for all packets included in the analysis
            /// 
            /// This method returns the minimum of all deltaF2Max values included in the analysis. This is the minimum deviation value
            /// for all measured packets with a 10101010 payload sequence
            FloatM GetMinimumDeltaF2Max();
            
            FloatM GetDeltaF2Max99p9Pct();
            
            
            
            /// @brief Returns the average power of all packets analyzed
            /// 
            /// Average Power in dBm for all packets included in the demodulation. Power is calculated over 20% to 80% of the duration of each burst. The
            /// resulting burst powers are averaged and returned. 
            FloatM GetAverageBurstPower();
            
            /// @brief Returns the peak power (dBmPk) measured over all packets analyzed.
            /// 
            /// Peak power for each burst is calculated over the entire duration of the burst, starting from the beginning of the first preamble bit. 
            /// The maximum peak power value for all bursts included in the analysis is selected and returned by this method. 
            FloatM GetPeakBurstPower();
             
            
            /// @brief Returns the maximum drift rate calculated across all packets analyzed
            /// 
            /// This method returns the maximum drift rate found across all packets analyzed. Drift rate is
            /// defined as the difference in frequency between 10-bit payload data groups separated 50us in time. 
            /// The frequency of each 10-bit group is calculated by computing the integral sum of the FM demodulated signal in 10-bit
            /// blocks. 
            FloatM GetMaximumDriftRate();
            
            
            /// @brief Returns the maximum frequency difference between F0 and F1 measurements across all packets
            /// 
            /// This method returns the maximum frequency difference between the initial frequency measurement (F0) and the frequency
            /// measurement of the first 10-bit payload sequence (F1) calculated across all packets analyzed. F0 is measured by integrating the demodulated FM signal
            /// over the preamble, starting from the center of the first preamble bit and stopping at the center of the bit after 
            /// the 8th preamble bit. F1 is computed by integrating the demodulated FM signal over the first 10-bit sequence of the 
            /// payload, starting at the second bit of the payload. F0 and F1 are separated 55us in time. 
            FloatM GetMaximumF1F0Delta();
            
            
            /// @brief Returns the maximum frequency drift from the initial frequency measurement across all packets
            /// 
            /// This method returns the maximum absolute frequency difference between the initial frequency measurement (F0) of each packet
            /// and frequency measurements for all following 10-bit sequences within the packet. The maximum value calculated across all analyzed packets
            /// is returned. 
            FloatM GetMaximumDriftFromF0();
            
            /// @brief Returns the maximum Fn measurement across all packets
            FloatM GetMaximumFn();
            
            /// @brief Returns the minimum Fn measurement across all packets
            FloatM GetMinimumFn();
            
            
            /// @brief Returns the number of Bluetooth bursts detected by the demodulation process
            UnsignedM GetNumberOfBurstsAnalyzed();
            
            /// @brief Returns TRUE if different packet types were found in the demodulation process
            BoolM IsMixedPacketAnalysis();
            
            
            void PlotEyeDiagram(const int &burstNum, const StringS &plotTag = "");
            
            
            
            private:
                FloatM GetMaxdFx(const int &pduType);
                FloatM GetMindFx(const int &pduType);
        };
        
        typedef struct
        {
            BluetoothLeDemodResults demodResults;
            FloatM1D cplxTime;
        } BluetoothLeDemodPlotData;
        
        typedef struct
        {
            BluetoothModCharResults demodResults;
            FloatM1D cplxTime;
        } BluetoothBrDemodPlotData;
        
        
        typedef struct
        {
            BluetoothEdrDemodOptions demodOptions;
            BluetoothEdrDemodResults demodResults;
            FloatM1D evmVsSymbol;
            FloatM1D devmVsSymbol;
            FloatM1D magErrorVsSymbol;
            FloatM1D phaseErrorVsSymbol;
            FloatM1D powerEnvelope;
            FloatM1D measuredEdrSymbolsCplx;
            FloatM1D idealEdrSymbolsCplx;
            FloatM1D cplxTimeDomainBurst;
            IntM     originalBurstSz;
            FloatM1D cplxTimeDomainTotal;
        } BluetoothEdrDemodPlotData;
         
        /// Defines the Bluetooth Packet Type
        enum BT_PACKET_TYPE
        {
            PACKET_UNDEFINED = 0, 
            PACKET_DM1, 
            PACKET_DH1, 
            PACKET_DM3, 
            PACKET_DH3, 
            PACKET_DM5, 
            PACKET_DH5, 
            PACKET_2DH1, 
            PACKET_2DH3, 
            PACKET_2DH5, 
            PACKET_3DH1, 
            PACKET_3DH3, 
            PACKET_3DH5
        };
        typedef EnumS <BT_PACKET_TYPE> BtPacketType;
        
        class BluetoothWaveformData: public BasicRfWaveform{};
        
        class ModDemodBluetooth:  public ModDemodHw      
        {
         public:
            ModDemodBluetooth();
           ~ModDemodBluetooth();
           
           BluetoothWaveformData GetWaveformData(const StringS &urfTag);
           
           /// @brief Configures the measure hardware for a Bluetooth measurement. 
           /// 
           /// This API configures the measure hardware to make a Bluetooth measurement. By default this API captures the 
           /// Bluetooth signal at 16x Oversampling. 
           /// 
           /// @param [in] measurePin The RF measure pin on which the measurement will be made
           /// @param [in] measureLevel Peak power of the expected measure signal, specified in dBm. 
           /// @param [in] measureFrequency Nominal center frequency of the expected signal, specified in Hz. 
           /// @param [in] capturePeriod Period of the capture in seconds. 
           /// @param [in] oversamplingRatio Waveform oversampling ratio used when calculating the sample rate. Default of 16x OSR, or 16MHz sample Rate. Minimum is 4xOSR
           /// @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer
           void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const FloatS &capturePeriod, const UnsignedS &oversamplingRatio = 16,  RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
           
           /// @brief Configures the measure hardware for a Bluetooth measurement. 
           /// 
           /// This API configures the measure hardware to make a Bluetooth measurement. By default this API captures the 
           /// Bluetooth signal at 16x Oversampling. 
           /// 
           /// @param [in] measurePin The RF measure pin on which the measurement will be made
           /// @param [in] measureLevel Peak power of the expected measure signal, specified in dBm. 
           /// @param [in] measureFrequency Nominal center frequency of the expected signal, specified in Hz. 
           /// @param [in] numSlotsToCapture Number of Bluetooth slots to acquire
           /// @param [in] oversamplingRatio Waveform oversampling ratio used when calculating the sample rate. Default of 16x OSR, or 16MHz sample Rate. Minimum is 4xOSR
           /// @param [in] trigger Optional RfTriggerSource object to trigger start the measurement digitizer
           void MeasureSetup(const PinM &measurePin, const FloatM &measureLevel, const FloatS &measureFrequency, const UnsignedS &numSlotsToCapture, const UnsignedS &oversamplingRatio = 16, RfTriggerSource &trigger = NO_RF_TRIGGER_SOURCE);
           
           
           /// @brief Retrieve the average burst power of a Bluetooth signal
           /// 
           /// This API returns the average power of a captured Bluetooth burst signal. The method will isolate each RF burst in the capture and compute the average burst power
           /// between 20% and 80% of the burst period. Power will be returned either for the first burst (averageAllBursts=false) or of the average value for all bursts (averageAllBursts=true)
           /// Optionally, DataAnalysis plots may be enabled by setting enablePlots TRUE and a plot ID tag may be provided through the plotTag argument. 
           FloatM GetAverageBurstPower(const BoolS averageAllBursts = false, const BoolS &enablePlots = false, const StringS &plotTag = "");
             
           
           /// @brief Isolates all bluetooth bursts within a complex time domain capture. 
           /// 
           /// Bursts are placed in the cplxBurstsOut multidimensional array, with the active burst duration and number of slots for each burst returned in burstDurationOut
           /// and numSlotsOut respectively. The IntM return value provides the number of full bursts found within the capture. 
           IntM FindBursts(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, FloatM2D &cplxBurstsOut, UnsignedM1D &burstDurationOut, UnsignedM1D &numSlotsOut);  
           
           
           /// @brief Demodulates a captured Bluetooth signal
           BluetoothEdrDemodResults GetEdrDemodulationResults(const BoolS &enablePlots = false, const StringS &plotTag = "");
           BluetoothEdrDemodResults GetEdrDemodulationResults(const UnsignedS &burstNumToAnalyze = 0, const BoolS &enablePlots = false, const StringS &plotTag = "");
           BluetoothEdrDemodResults GetEdrDemodulationResults(const BluetoothEdrDemodOptions &optionArgs, const UnsignedS &burstNumToAnalyze = 0, const BoolS &enablePlots = false, const StringS &plotTag = "");
           
           /// @brief Demodulates a Bluetooth EDR signal
           /// 
           /// This API demodulates a Bluetooth EDR signal. 
           /// 
           /// @param [in] cplxTimeDomainIn Complex measured time domain input signal to the demod.
           /// @param [in] sampleRate Sampling rate of the complex input time domain signal specified in Hz. This should be 4MHz, 8MHz or 16MHz 
           /// @param [out] results BluetoothEdrDemodResults object populated with demodulation results. 
           /// @param [in] burstNumToAnalyze Specifies which burst in the capture to demodulate. The cplxTimeDomainIn signal may contain multiple valid BluetoothEDR bursts which the demodulator will detect, this parameter allows the user to specify which of these bursts to demodulate and analyze. The value passed here is zero based, so passing a value of 0 will demodulate the very first burst detected in the capture (default parameter). 
           /// @param enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off
           /// @param plotTag Optional label for the debug display in the data analysis tool. 
           ///              
           IntS EdrDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, BluetoothEdrDemodResults &results, const UnsignedS &burstNumToAnalyze = 0,  const BoolS &enablePlots = false, const StringS &plotTag = "");
           IntS EdrDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, BluetoothEdrDemodResults &results,const BluetoothEdrDemodOptions &optionArgs, const UnsignedS &burstNumToAnalyze = 0,   const BoolS &enablePlots = false, const StringS &plotTag = "");
            
           
           
           /// @brief Demodulates a captured Bluetooth LE signal using cached capture data
           BluetoothLeDemodResults GetLeDemodulationResults(const BoolS &enablePlots = false, const StringS &plotTag = "");
           BluetoothLeDemodResults GetLeDemodulationResults(const BluetoothLeDemodOptions &optionArgs, const BoolS &enablePlots = false, const StringS &plotTag = "");
           
           /// @brief Demodulates a Bluetooth LE signal using provided capture data
           IntS LeDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, BluetoothLeDemodResults &results, const BoolS &enablePlots = false, const StringS &plotTag = "");
           IntS LeDemodulation(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, BluetoothLeDemodResults &results,const BluetoothLeDemodOptions &optionArgs, const BoolS &enablePlots = false, const StringS &plotTag = "");
           
           /// @brief Basic Rate Modulation Characteristics 
           IntS BasicRateModCharacteristics(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, const unsigned &analysisBytes, BluetoothModCharResults &results, const BoolS &enablePlots = false, const StringS &plotTag = "");
           IntS BasicRateModCharacteristics(FloatM1D &cplxTimeDomainIn, const FloatS &sampleRate, const unsigned &analysisBytes, const bool &enableBurstDetect, BluetoothModCharResults &results, const BoolS &enablePlots=false, const StringS &plotTag = "");
        
           
           /// @brief Applies a measure filter to the digitized Bluetooth signal
           void ApplyGfskMeasureFilter(FloatM1D &complexIn, const FloatS &samplingRate);
           
           /// @brief Analyzes a Bluetooth GFSK signal
           /// 
           /// This API demodulates a complex Bluetooth GFSK signal. Characteristics of the demodulated waveform are measured and provided in the returned BluetoothData structure. 
           /// 
           /// @param [in] complexIn Complex input array containing the Bluetooth signal. The real and imaginary components of the signal shall be interleaved in the order I,Q,I,Q,I,Q....
           /// @param [in] samplingRate Sample rate of the complexIn input array. It is suggested to use sampling rates of 8MHz, 16MHz or 32MHz for Bluetooth signals. 
           /// @param [in] numSlots Number of Bluetooth slots to analyze. Currently this input is not used and should be set to a value of 1.
           /// @param [in] syncSequence Unsigned array of bits representing the synchronization sequence expected to exist in the waveform. 
           /// @param [in] doSymTiming  If set TRUE the demodulator will estimate the optimum symbol sampling location and make fine adjustments to the waveform timing accordingly. If FALSE the demodulator will utilize the 
           ///                            coarse symbol timing derived from synchronization with the provided syncSequence. 
           /// @param [in] pulseSearch If set TRUE the demodulator will locate the first rising signal edge and begin its analysis from this point. If FALSE the demodulator assumes that the input signal has been triggered and that 
           ///                            the rising edge of the signal burst is located within the first 10 samples of the complexIn input array. 
           /// @param enablePlots Optional boolean to enable debug display in the data analysis window. True = display on, False = display off\n
           /// @param plotTag Optional label for the debug display in the data analysis tool. \n
           /// 
           BluetoothData BluetoothGfskAnalysis(  FloatM1D complexIn, const FloatS &samplingRate, const UnsignedS &numSlots, const UnsignedS1D &syncSequence , const BoolS &doSymTiming, const BoolS &pulseSearch, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
           BluetoothData BluetoothLEAnalysis(  FloatM1D complexIn, const FloatS &samplingRate, const UnsignedS &numSlots, const UnsignedS1D &syncSequence , const BoolS &doSymTiming, const BoolS &pulseSearch, const BoolS &enablePlots = false, const StringS &plotTag = "");
        
           
           
        private:
            FloatS m_SlotPeriod;
            FloatS m_symRate;
        
            RfWaveform m_waveformAccess;
            ModDemodLib m_pluginAccess;
              
            
           void PlotEdrInfoTab( BluetoothEdrDemodPlotData &plotData, const StringS &plotTag);
           void PlotLeInfoTab(BluetoothLeDemodPlotData &plotData, const StringS &plotTag);
           void PlotBrInfoTab(BluetoothBrDemodPlotData &plotData, const StringS &plotTag);
           
           void CopyData(const std::vector<double> &dataIn, double *dataoot);
           void CopyDataComplex(const std::vector< std::complex<double> > &dataIn, double *dataoot);
        
        
        
        };
    }; // namespace APPS
};     // namespace UTL

#endif
