/** @file UTL_ModDemodWaveform.h
 * @brief Generic Rf Waveform interface
 * 
 */
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodWaveform.h
//Purpose:       Generic RF Waveform Loader and BasicRfWaveform object
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Dec 7, 2012   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _RF_WAVEZ_H_
#define _RF_WAVEZ_H_

#include "Unison.h"

namespace UTL {
    namespace APPS {

        class BasicRfWaveform;
        
        /// @brief RfWaveform Class
        class RfWaveform
        {
            public:
                RfWaveform();
                ~RfWaveform();
                
                /// @brief Loads a waveform file from disk
                /// 
                /// This function loads a RF waveform file fom the path specified by the input parameter filePathName.
                /// The waveform file (usually identified by the file extension .urf) is parsed and all valid parameters are 
                /// cached internally by the waveform engine. A string (the waveIdString parameter) must be defined as a handle
                /// to later address the loaded waveform
                /// 
                /// @param [in] waveIdString User defined string to identify the loaded waveform
                /// @param [in] filePathName User specified file path to the location of the waveform file. 
                ///     
                IntS LoadWaveformFile(const StringS &waveIdString, const StringS &filePathName);
                
                /// @brief Deletes a waveform from the internal cache
                /// 
                /// This function removes all cached waveform parameters for the loaded waveform identified by the parameter waveIdString.
                /// It also permanently removes the waveform from the cache. 
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// 
                void DeleteWaveform(const StringS &waveIdString);
                
                /// @brief Returns true if a waveform exists in the internal cache
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// 
                BoolS WaveformExists(const StringS &waveIdString);
                
                /// @brief Prints all valid waveform parameters to stdout
                /// 
                /// This function will print all valid parameters loaded from the waveform file.
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform 
                /// 
                void PrintWaveformParameters(const StringS &waveIdString);
                
                /// @brief Plots a waveform and displays its parameters in the Data Analysis tool
                /// 
                /// Plots the RF waveform and displays text parameters in the Data Analysis tool. 
                /// This API plots the baseband I/Q waveform arrays, waveform spectrum and envelope. Additionally it will display
                /// baseband sample rate, number of samples, fourier frequency, period, peak to average ratio and 99% power bandwidth. 
                /// 
                /// \image html urfWlan.png
                /// 
                /// <em> Note: This function may be reimplemented by classes which inherit RfWaveform, possibly altering the content of the plots. </em>
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// 
                virtual void PlotRfWaveform(const StringS &waveIdString);
                
                 
                /// @brief Retrieves baseband I and Q data arrays from a loaded waveform
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [out] iArray Returned array of I waveform data
                /// @param [out] qArray Returned array of Q waveform data
                /// 
                IntS GetBasebandArrays(const StringS &waveIdString, FloatS1D &iArray, FloatS1D &qArray);
                
                //     IntS SetBasebandArrays(const StringS &waveIdString, FloatS1D &iArray, FloatS1D &qArray);
                
                /// @brief Returns the sample rate of the baseband I/Q arrays in the file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @return Sample rate in Hz
                FloatS GetBasebandSampleRate(const StringS &waveIdString);
                
                /// @brief Returns the peak to average ratio of the baseband waveform in the file
                /// 
                /// <em> NOTE: If the PAR is not specified in the waveform file this function returns the peak to average power ratio of the entire waveform, including zero padded portions </em>
                /// 
                /// @param [in] waveIdString user defined string to identify a loaded waveform.
                /// @return Peak to average power ratio in dB
                FloatS GetBasebandPeakToAverage(const StringS &waveIdString);

                /// @cond INTERNAL
                //   FloatS GetBasebandDutyCycle(const StringS &waveIdString);
                /// @endcond // INTERNAL
                /// @brief Returns the Fourier frequency of the baseband waveform in the loaded waveform file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform. 
                /// @return Fourier frequency in Hz
                FloatS GetBasebandFourierFreq(const StringS &waveIdString);
                
                /// @brief Returns the number of samples of the baseband waveform in the loaded waveform file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @return Number of waveform samples
                UnsignedS GetBasebandSamples(const StringS &waveIdString);
                
                
                BasicRfWaveform GetBasicWaveform(const StringS &waveIdString);
                FloatS GetBasebandBandwidth(const StringS &waveIdString);
        
                UnsignedS GetBasebandMarkerLocation(const StringS &waveIdString);
                
                /// @brief Sets the number of samples of the baseband waveform in the loaded waveform file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [in] Samples Number of waveform samples
                void SetBasebandSamples(const StringS &waveIdString, const UnsignedS &Samples);
                
                /// @brief Sets the time period of the baseband waveform in the loaded waveform file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [in] PeriodSeconds Time interval of the baseband waveform in seconds
                void SetBasebandPeriod(const StringS &waveIdString, const FloatS &PeriodSeconds);
                
                /// @brief Returns the time period of the baseband waveform in the loaded waveform file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @return Waveform period in seconds
                FloatS GetBasebandPeriod(const StringS &waveIdString);
                
                UnsignedS GetUnsignedParameter(const StringS &waveIdString, const StringS &parameterName);
                FloatS  GetFloatParameter(const StringS &waveIdString, const StringS &parameterName);
                
                BoolS   DoesParameterExist(const StringS &waveIdString, const StringS &parameterName);
                
                void RegisterFloatParameterType(const StringS &parameterName);
                void RegisterUnsignedParameterType(const StringS &parameterName);
                void RegisterBooleanParameterType(const StringS &parameterName);
                void RegisterStringParameterType(const StringS &parameterName);
                void RegisterIntParameterType(const StringS &parameterName);
                void RegisterFloatArrayParameterType(const StringS &parameterName);
                
                /// @brief Retrieves the demodulator complex reference array from a loaded waveform
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [out] refArray Returned array of reference waveform data
                /// 
                IntS GetCplxReferenceArray(const StringS &waveIdString, FloatS1D &refArray);
                
                /// @brief Retrieves the demodulator real reference array from a loaded waveform
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [out] refArray Returned array of reference waveform data
                /// 
                IntS GetReferenceArray(const StringS &waveIdString, FloatS1D &refArray);
                
                /// @brief Returns the sample rate of the reference array in the file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @return Sample rate in Hz
                FloatS GetReferenceSampleRate(const StringS &waveIdString);
                
                
                /// @brief Retrieves the frequency response of the demodulation filter from a loaded waveform
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [out] filterArray Returned array of filter data
                /// 
                IntS GetFilterFreqResponse(const StringS &waveIdString, FloatS1D &filterArray);
                
                 /// @brief Retrieves the ideal "I" chip sequence from a loaded waveform
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [out] iChips Returned array of I data
                /// 
                IntS GetIdealIChips(const StringS &waveIdString, FloatS1D &iChips);
                
                /// @brief Retrieves the ideal "Q" chip sequence from a loaded waveform
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @param [out] qChips Returned array of Q data
                /// 
                IntS GetIdealQChips(const StringS &waveIdString, FloatS1D &qChips);
                
                /// @brief Returns the chip rate for the ideal I/Q chip arrays in the file
                /// 
                /// @param [in] waveIdString User defined string to identify a loaded waveform
                /// @return Chip rate in Hz
                FloatS GetIdealChipRate(const StringS &waveIdString);
        };
        
        
        class BasicRfWaveform
        {
         public:
            BasicRfWaveform();
            ~BasicRfWaveform();
         
            StringS waveIdString;
         
            FloatM1D    iArray;         /// <Baseband I array. To be loaded into AWG memory
            FloatM1D    qArray;         /// <Baseband Q array. To be loaded into AWG memory
            UnsignedS   bbSamples;      /// <Number of samples in the baseband array
            FloatS      bbSampleRate;   /// <Sample rate of the baseband array in Hz
            FloatS      bbBandwidth;    /// <Bandwidth of the baseband signal 
            FloatS      bbPeakToAverage;/// <Peak to average power ratio of the baseband envelope in dB. Note: this is calculated over the entire waveform, including idle period if a peak to average tag is not specified in the file
            UnsignedS   bbMarkerSample; /// <Location of the waveform marker (represented in samples) if defined in the waveform
            
            /// @brief Apply first order IQ corrections to the baseband I and Q arrays
            virtual void ApplyBasebandCorrections(const  FloatM quadraturePhaseDegrees, const FloatM gainImbalancedB, const FloatM iqTimeSkewSeconds)  ;
            
            /// @brief Set the baseband source data for the waveform
            virtual void SetBaseBandArrays(const FloatM1D &iWaveArray, const FloatM1D &qWaveArray, const FloatS &waveSampleRate, const FloatS &bandwidth, const FloatS &bbPar);
         
            /// @brief Get the peak to average ratio of the baseband waveform in dB
            virtual FloatM GetBaseBandPeakToAverage() const;
            
            /// @brief Get the 99% power bandwidth of the baseband waveform
            virtual FloatM GetBaseBandBandwidth() const;
            
            /// @brief Get the period of the baseband waveform
            virtual FloatM GetBaseBandPeriod() const;
            
            /// @brief Get the period of the longest baseband waveform across all sites
            virtual FloatS GetBaseBandPeriodMax() const;
            
            
            /// @brief Get the offset from time zero of the baseband marker
            virtual FloatS GetBaseBandMarkerTimeOffset() const;
            
              
            /// @brief Plot the waveform in the data analysis tool
            virtual void Plot(const StringS &plotIdString = "");
            
            virtual StringS GetWaveIdString(){return(waveIdString);};
            
            virtual int LoadFromFile(const StringS &waveId, const StringS &waveformFilePath);
            
            virtual void ApplyBaseBandFrequencyOffset(const FloatS &carrierFrequencyOffset);
            
        protected:
            RfWaveform m_waveReader;
            FloatS m_bbFrequencyOffset;
        };
        
        
        //Modulation Modes
        //      - L=R, L only, R only, L=-R, MONO
        //Pilot 
        //      -Pilot On/Off
        //      -Pilot Percentage
        //      -Pilot off when Mono
        //Pre-Emphasis
        //      -25us, 75us and 50us
        //Audio tone frequency
        //      -20Hz to 20KHz in 1Hz steps?
        //
        //
        class FmStereoWaveformData: public BasicRfWaveform
        {
        public:
            enum FM_MODULATION_MODE{FM_LEFT_EQ_RIGHT, FM_LEFT_ONLY, FM_RIGHT_ONLY, FM_LEFT_EQ_NEG_RIGHT, FM_MONO};
           
            FmStereoWaveformData();
            ~FmStereoWaveformData();
            
            /// @brief Configures the normalization for the FM signal
            /// 
            /// Controls how the signal is normalized prior to FM generation. 
            /// 
            /// When normalizeDeviationToPeak is TRUE the specified FM deviation of the signal will correspond to the peak value of the composite audio/pilot/stereo baseband signal. 
            /// When normalizeDeviationToPeak is FALSE the specified FM deviation may not directly correspond to the peak value of the composite audio/pilot/stereo signal. When pre-emphasis is
            /// enabled the composite baseband signal will be attenuated such that the specified deviation may be achieved with a fullscale amplitude tone present at the specified normalizationReferenceFrequency. 
            /// Put another way, the pre-emphasis amplitude curve is normalized such that the pre-emphasis filter has zero gain at the normalizationReferenceFrequency, 
            void SetNormalization(const BoolS &normalizeDeviationToPeak, const FloatS &normalizationReferenceFrequency = 15e3);
            
            void ConfigureWaveform(const FloatS &audioToneFrequency, const FM_MODULATION_MODE &modMode = FM_LEFT_EQ_RIGHT, const FloatS &totalDeviationHz = 75e3, const FloatS &pilotPercentDeviaton = 0.1, const FloatS &preEmphasisTau = 75e-6, const FloatS &sampleRate = UTL_VOID);
            
            void Generate();
            
        private:
            FloatS m_ToneFrequency;
            FM_MODULATION_MODE m_Mode;
            FloatS m_TotalDeviationHz;
            FloatS m_Tau;
            
            FloatS m_PilotDevPct;
            FloatS m_PilotFreq;
        
            FloatS m_SampleRate;
            
            BoolS m_Normalization;
            FloatS m_NormalizationReferenceFrequency;
        };
    }; // namespace APPS
};     // namespace UTL

#endif
