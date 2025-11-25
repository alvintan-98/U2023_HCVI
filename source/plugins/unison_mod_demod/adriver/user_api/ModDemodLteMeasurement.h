#pragma once

#include "ModDemodCalcRunner.h"
#include "UTL_ModDemodLte.h"

namespace UTL {
    namespace APPS {

        class LteDemodulator; // Forward declaration
        class FftInterface;
        
        class LteFddUplinkMeasurement
        {
          public:
            LteFddUplinkMeasurement(const StringS &measureName, const PinM &measurePin = UTL_VOID);
            ~LteFddUplinkMeasurement();
        
            void EvmSetup(FloatM1D &refArray, const FloatS &refSampleRate, const FloatS &capturePeriodSeconds,
                          const LteBandwidth &BW, const LteCpType &CP_TYPE, const LteTrigger &TRIGGER,
                          const LteDemodOptions &demodOpts);
        
            // Extract the setup information from a LteWaveform
            void EvmSetup(LteWaveformData &waveformData, const LteTrigger &TRIGGER, const LteDemodOptions &demodOpts);
        
            void EvmEnable(const BoolS &enableEvm);
        
            LteEvmData GetEvmResults();
        
            void PowerSetup(const LteWaveformData &waveformData);
            void PowerSetup(const LteBandwidth &BW);
            void PowerEnable(const BoolS &enablePower);
        
            void PrepareMeasurement(); // TODO: Put in base
        
            void RunMeasurement(FloatM1D &timeDomain, const FloatS &sampleRate, const BoolS &isComplex = true,
                                const FloatS &centerFreq = 0.0);
            void RunMeasurement();
        
          private:
            std::vector<LteDemodulator *> m_Demodulators;
            std::map<SITE, int>           m_DemodSiteToIndexMap;
            FftInterface *                m_fftAlgorith;
        
            std::vector<pthread_t>           m_demod_thread;
            std::vector<pthread_attr_t>      m_demod_thread_attrib;
            std::vector<bool>                m_threadRunningStatus;
            std::vector<demodCalcDataStruct> m_calcdata;
        
            PinM    m_MeasurePin;
            StringS m_MeasureName;
        
            FloatM1D        m_refArray;
            FloatS          m_refSampleRate;
            FloatS          m_capturePeriodSeconds;
            LteBandwidth    m_BW;
            LteCpType       m_CP_TYPE;
            LteTrigger      m_TRIGGER;
            LteDemodOptions m_demodOpts;
        
            BoolS m_EvmEnabled;
        
            LteEvmData m_demodResults;
        
            void DemodProcessing(FloatM1D &timeDomain, const FloatS &sampleRate, const BoolS &isComplex);
        };

    }; // namespace APPS
};     // namespace UTL
