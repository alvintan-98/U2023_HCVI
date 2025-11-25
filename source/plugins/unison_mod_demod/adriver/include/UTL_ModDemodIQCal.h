/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemodIQCal.h
//Purpose:       I/Q Modulator Calibration Wrapper
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0          Nov 11, 2014    Created
//
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MD_MODULATOR_CAL_H_
#define _MD_MODULATOR_CAL_H_

#include "Unison.h"
#include "UTL_ModDemod.h"
#include "UTL_ModDemodIQCorrection.h"
#include "UTL_IQModulatorCal.h"
#include "UTL_IQModulatorCalV2.h" //New 802.11ac cal
#include "UTL_ModDemodRecorder.h"  

#include <map>
 
namespace UTL {
    namespace APPS {

        enum IQCalibrationRunMode{IQ_CAL_RUN_IMMEDIATE_AS_REQUIRED, IQ_CAL_RUN_DEFERRED}; 
        
        class IqCalibration:public IqCorrector
        {
        
            public:
                IqCalibration();
                IqCalibration(const IqCalibration& that);
                ~IqCalibration();
                
                /// @brief Set the IQ Calibration mode. Either run immediate or run later
                /// 
                /// Sets the IQ calibration mode. The default mode is IQ_CAL_RUN_IMMEDIATE_AS_REQUIRED which
                /// will initiate an IQ calibration whenver required during the execution of the test program. 
                /// Please note that this calibration will present a 0dBm signal at the pins being calibrated. 
                /// If the device is unable to handle this 0dBm signal the run mode can be set to IQ_CAL_RUN_DEFERRED
                /// which will require running the calibration at a later time
                /// 
                /// @param [in] mode IQCalibrationRunMode  Sets the run mode
                void SetIqCalibrationRunMode(const IQCalibrationRunMode &mode);
                
              
                
                void AddCalPoint(const FloatS &frequency, const PinM &rfPin);
                void ClearCalPoints();
                void RunCalibration();
                
                
                /// @brief Applies IQ calibration to a waveform
                /// 
                /// This API will apply calibration to a baseband waveform. 
                 virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode = false, const StringS &waveName = "" );
                
                /// @brief Does this calibration require a unique waveform per center frequency? Yes!
                virtual BoolS RequiresWaveformPerCenterFreq(){return(true);};
                
                /// @brief Required clone method. 
                virtual IqCorrector * Clone();
                
                
                
            private://JPK: Need namespace to avoid clashing when cal lib is being developed standalone
                MDIQCALIBRATION::IQModulatorCal m_CorrectionAlgo;
                CalFreqRecorder m_FreqRecorder;
                std::string m_recorderPath;
        
        
        };
        
        class IqCalibrationRegistrar:public IqCorrectorRegistrar
        {
        public:
            IqCalibrationRegistrar():IqCorrectorRegistrar("IqCalibration"){};
        
        
        };
        
        extern IqCalibrationRegistrar IQCALREG;
        
        //////////////////////////////////////////////////////////////////////////////// 
        //
        //  Nighthawk FM Band Modulator Calibration
        //
        //////////////////////////////////////////////////////////////////////////////// 
        class NighthawkFmBandIqCalibration: public IqCorrector
        {
        
            public:
                NighthawkFmBandIqCalibration();
                NighthawkFmBandIqCalibration(const NighthawkFmBandIqCalibration& that);
                ~NighthawkFmBandIqCalibration();
        
        
                /// @brief Applies IQ calibration to a waveform
                /// 
                /// This API will apply calibration to a baseband waveform. 
                virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode = false, const StringS &waveName = "" );
                
                /// @brief Does this calibration require a unique waveform per center frequency? Yes!
                virtual BoolS RequiresWaveformPerCenterFreq(){return(true);};
                
                virtual BoolS SupportsNighthawk(){return(true);};
                
                /// @brief Required clone method. 
                virtual IqCorrector * Clone();
                
           private:
                FloatM RunMeasure(const FloatM &RfFrequency, const PinM &RfSourcePin, FloatM &perr, FloatM &merr , const UnsignedS &numAvg);
          
                std::map<FloatS, FloatM> m_CarrierFreqToGain;
                std::map<FloatS, FloatM> m_CarrierFreqToPhase;
          
          
        };
        class NighthawkFmBandIqCalibrationRegistrar:public IqCorrectorRegistrar
        {
        public:
            NighthawkFmBandIqCalibrationRegistrar():IqCorrectorRegistrar("NighthawkFmBandIqCalibration"){};
        
        
        };
        
        extern NighthawkFmBandIqCalibrationRegistrar NHFMBANDIQCALREG;
        
        
        
        //////////////////////////////////////////////////////////////////////////////// 
        //
        //  802.11ac Specific IQ calibration
        //
        //////////////////////////////////////////////////////////////////////////////// 
        class Dot11AcIqCalibration:public IqCorrector
        {
        
            public:
                Dot11AcIqCalibration();
                Dot11AcIqCalibration(const Dot11AcIqCalibration& that);
                ~Dot11AcIqCalibration();
        
        
                /// @brief Applies IQ calibration to a waveform
                /// 
                /// This API will apply calibration to a baseband waveform. 
                virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode = false, const StringS &waveName = "" );
                
                /// @brief Does this calibration require a unique waveform per center frequency? Yes!
                virtual BoolS RequiresWaveformPerCenterFreq(){return(true);};
                
                /// @brief Required clone method. 
                virtual IqCorrector * Clone();
                
                
                
            private: 
            
             IQCALV2::IQModulatorCalx m_CorrectionAlgo;
         
          
        
        
        };
        class Dot11AcIqCalibrationRegistrar:public IqCorrectorRegistrar
        {
        public:
            Dot11AcIqCalibrationRegistrar():IqCorrectorRegistrar("Dot11AcIqCalibration"){};
        
        
        };
        
        extern Dot11AcIqCalibrationRegistrar DOT11ACIQCALREG;
        
    }; // namespace APPS
};     // namespace UTL

#endif
