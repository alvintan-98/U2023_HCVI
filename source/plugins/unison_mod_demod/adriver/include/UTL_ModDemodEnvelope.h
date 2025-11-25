/** @file UTL_ModDemodEnvelope.h
 * @brief RF Envelope Object
 * 
 */
/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodEnvelope.h
//Purpose:       RF Envelope
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Apr 12, 2013   Created
/////////////////////////////////////////////////////////////////// 

#pragma once
#ifndef _MOD_ENVELOPE_H_
#define _MOD_ENVELOPE_H_

#include <Unison.h>

namespace UTL {
    namespace APPS {

        class RfEnvelope
        {
            public:
                RfEnvelope();
                ~RfEnvelope();
                
                /// @brief Provides the complex time domain information from which the envelope will be created
                /// 
                /// The RfEnvelope class will take the time domain information provided to this api and compute the envelope directly
                /// 
                /// @param [in] complexTimeDomain Complex time domain array
                /// @param [in] sampleRate    Sample rate in Hz of the complex time domain array
                void CreateFromCplxTime(FloatM1D &complexTimeDomain, const FloatS &sampleRate);
                
                /// @brief Provides the real time domain information from which the envelope will be created
                /// 
                /// The RfEnvelope class will perform a Hilbert transform on the time domain information provided to this api and compute 
                /// the envelope from this transformed data. 
                /// 
                /// @param [in] realTimeDomain Real time domain array
                /// @param [in] sampleRate Sample rate in Hz of the input time domain array
                void CreateFromRealTime(FloatM1D &realTimeDomain, const FloatS &sampleRate);
                
                /// @brief Returns the sampling interval of the envelope in seconds
                FloatS GetSampleInterval();
                
                /// @brief Returns the sample rate of the envelope in Hz
                FloatS GetSampleRate();
                
                /// @brief Returns the total period of the envelope in Hz
                FloatS GetPeriod();
                
         
                
                
                /// @brief Returns the average envelope power in dBm
                /// 
                /// Provides the average power of the envelope in dBm
                FloatM GetAveragePower();
                FloatM GetAveragePower(const UnsignedM &timeGateStartSample , const UnsignedS &timeGateDurationSamples = UTL_VOID);
                FloatM GetAveragePower(const FloatM &timeGateStart , const FloatS &timeGateDuration = UTL_VOID);
                
                
                
                /// @brief Returns the peak envelope power in dBm
                /// 
                /// Provides the maximum power of the envelope in dBm
                FloatM GetPeakPower();
                
                //BoolM IsBurstSignal();
                
                /// @brief Locate the first signal burst within the envelope
                /// 
                /// Locates the rising and falling edges of a signal burst within the envelope.
                /// The edge detection algorithm utilizes an envelope filter to suppress
                /// variation in signal amplitude within the burst. This filter has variable width which 
                /// must be specified through the input argument symbolPeriodSeconds. Typically this parameter is
                /// set to to at least one symbol period of the signal captured. 
                /// 
                /// The returned UnsignedM1D is 2 elements in length, with the burst rising edge location in index [0] and the 
                /// burst falling edge in index [1]
                UnsignedM1D GetBurstIndices(const FloatS &symbolPeriodSeconds);
                
                /// @brief Locate the first signal burst within the envelope
                /// 
                /// Locates the rising and falling edges of a signal burst within the envelope.
                /// The edge detection algorithm utilizes an envelope filter to suppress
                /// variation in signal amplitude within the burst. This filter has variable width which 
                /// must be specified through the input argument symbolPeriodSeconds. Typically this parameter is
                /// set to to at least one symbol period of the signal captured. 
                /// 
                /// The returned UnsignedM1D is 2 elements in length, with the burst rising edge location in index [0] and the 
                /// burst falling edge in index [1]
                UnsignedM1D GetBurstIndices(const FloatS &symbolPeriodSeconds, const FloatS &thresholdRelativeToPeakdB);
                
                /// @brief Locate the rising edge of the first signal burst within the envelope
                /// 
                /// Locates the rising edge of a signal burst within the envelope.
                /// The edge detection algorithm utilizes an envelope filter to suppress
                /// variation in signal amplitude within the burst. This filter has variable width which 
                /// must be specified in seconds through the input argument symbolPeriodSeconds. Typically this parameter is
                /// set to to at least one symbol period of the signal captured. 
                /// 
                /// The returned UnsignedM contains the location of the burst rising edge.
                UnsignedM   GetBurstStartIndex(const FloatS &symbolPeriodSeconds);
                
                /// @brief Locate the rising edge of the first signal burst within the envelope
                /// 
                /// Locates the rising edge of a signal burst within the envelope.
                /// The edge detection algorithm utilizes an envelope filter to suppress
                /// variation in signal amplitude within the burst. This filter has variable width which 
                /// must be specified in seconds through the input argument symbolPeriodSeconds. Typically this parameter is
                /// set to to at least one symbol period of the signal captured. 
                /// 
                /// The returned UnsignedM contains the location of the burst rising edge.
                UnsignedM   GetBurstStartIndex(const FloatS &symbolPeriodSeconds, const FloatS &thresholdRelativeToPeakdB);
                
               
                /// @brief Compute the duty cycle of the signal envelope
                /// 
                /// Returns the duty cycle of the signal as a value between 0 and 1. 
                FloatM GetDutyCycle(const FloatS &symbolPeriodSeconds = UTL_VOID, const FloatS &thresholdRelativeToPeakdB = UTL_VOID);
                
                FloatM GetDutyCyclePowerCorrection(const FloatS &symbolPeriodSeconds = UTL_VOID, const FloatS &thresholdRelativeToPeakdB = UTL_VOID);
               
               /// @brief Plot the envelope to the Data Analysis tool
                void Plot(const StringS &plotTag= "");
                
                
        
            private:
                FloatM1D m_Envelope;
                FloatS m_Period;
                FloatS m_SampleInterval;
               
                FloatM1D m_Marker;
                
                BoolS m_debug;
        };
    }; // namespace APPS
};     // namespace UTL

#endif
