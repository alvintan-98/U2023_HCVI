///////////////////////////////////////////////////////////////////
//Name:          
//Purpose:        
//Author:        
//Copyright:      
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
// 
///////////////////////////////////////////////////////////////////
#pragma once

#include "UTL_ModDemod.h" 
#include <memory>

namespace UTL {
    namespace APPS {

////////////////////////////////////////////////////////////////////////////////
//
//  IQ Calibration Implementation
//
////////////////////////////////////////////////////////////////////////////////

class WaveCorrector : public IqCorrector
{

    public:
        WaveCorrector();
        virtual ~WaveCorrector();
        
        WaveCorrector(const WaveCorrector& other);

        WaveCorrector(WaveCorrector&& other) = default;
        WaveCorrector& operator=(WaveCorrector&& other) = default;
        
		/// @brief Applies IQ calibration to a waveform
        /// 
        /// This API will apply calibration to a baseband waveform. 
        virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin, const BoolS &splitMode = false, const StringS &waveName = "" ) override;

        /// @brief Does this calibration require a unique waveform per center frequency? Yes!
        virtual BoolS RequiresWaveformPerCenterFreq() override {return(true);};
        
        /// @brief Required clone method. 
        virtual IqCorrector * Clone() override;

        /// @brief Sets the baseband source instrument used for cal
        virtual void SetBasebandSource(RfBasebandSourceS sourceInstrument);
        
        /// @brief Gets the baseband source instrument used for cal
        virtual RfBasebandSourceS GetBasebandSource();
        
        FloatM GetErrorValue();
        
        void SetDbg(int dbg);
        
    private: 
        class WaveCorrectorImpl;
        std::unique_ptr<WaveCorrectorImpl> m_corrector;
  


};



    }; //APPS
}; //UTL