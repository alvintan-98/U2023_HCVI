#pragma once

#include "UTL_ModDemod.h" 
#include <memory>

namespace UTL {
    namespace APPS {

////////////////////////////////////////////////////////////////////////////////
//
//  IQ Calibration Implementation for diag use
//  the difference is this implementation lets the user pass their own setup
//
////////////////////////////////////////////////////////////////////////////////

class WaveCorrectorDiag
{

    public:
        WaveCorrectorDiag();
        virtual ~WaveCorrectorDiag();
        
        WaveCorrectorDiag(const WaveCorrectorDiag& other);

        WaveCorrectorDiag(WaveCorrectorDiag&& other) = default;
        WaveCorrectorDiag& operator=(WaveCorrectorDiag&& other) = default;
        
		/// @brief Applies IQ calibration to a waveform
        /// 
        /// This API will apply calibration to a baseband waveform. 
        void ApplyCorrection(FloatM1D &iArray, 
                                FloatM1D &qArray, 
                                FloatS &sampleRate, 
                                const FloatS &awgFilter, 
                                const FloatM &RfFrequency, 
                                const PinM &RfSourcePin, 
                                const BoolS &splitMode , 
                                const StringS &waveName, 
                                const StringS &SetupName);

        /// @brief Does this calibration require a unique waveform per center frequency? Yes!
        BoolS RequiresWaveformPerCenterFreq();

        void SetPerFreqRequirement(bool requiresCalPerCenterFreq);

        /// @brief Sets the baseband source instrument used for cal
        void SetBasebandSource(RfBasebandSourceS sourceInstrument);
        
        /// @brief Gets the baseband source instrument used for cal
        RfBasebandSourceS GetBasebandSource();
        
        FloatM GetErrorValue();
        
        void SetDbg(int dbg);
        
    private: 
        class WaveCorrectorDiagImpl;
        std::unique_ptr<WaveCorrectorDiagImpl> m_corrector;
  


};



    }; //APPS
}; //UTL