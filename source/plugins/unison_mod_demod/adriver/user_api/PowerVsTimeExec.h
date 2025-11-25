#pragma once

#include "data_buffer/DataBuffer.h"
#include "SpectrumExec.h"
#include "GenericCalcBuffered.h"
#include <functional>
#include <algorithm>

namespace UTL {
    namespace APPS {
    
    using ConstBuffView = BufferView<const double>;
    using BuffView = BufferView<double>;
    
    template<class T1, class T2>
    class Calc 
    {
        public:
        Calc(std::function<void(T1, T2)> doCalc)
        : m_doCalc(doCalc) {};
        
        
        void DoCalc(T1 capture, T2 result) { m_doCalc(capture, result); };
        
        private:
        std::function<void(T1, T2)> m_doCalc;
    };
    
    class PowerVsTimeExec : public GenericCalcBuffered
    {
        public:
        
        PowerVsTimeExec(std::string calcIdString, const PinM &MeasurePin);
        
        PowerVsTimeExec(const PowerVsTimeExec&) = delete;
        PowerVsTimeExec& operator=(PowerVsTimeExec&) = delete;
        PowerVsTimeExec(PowerVsTimeExec&& other) = delete;
        
        PowerVsTimeExec& operator=(PowerVsTimeExec&& a) = delete;
        
        
        void userCode(LTXC::DataBuffer::BufferHandle &buff) override;
        
        std::string GetPvTBufferName() { return m_pvtName; };
        std::string GetResultBufferName() { return m_resultsName; };
        
        enum PVT_RESULTS 
        {
             AVERAGE_INDEX       = 0,
             PEAK_INDEX          = 1,
             BURST_START_INDEX   = 2,
             BURST_STOP_INDEX    = 3 
        };
        
        //##################
        //buffered
        virtual void Prepare() override;
        virtual void ClearCalcBuffers() override;
        virtual void RemoveResultsDataBuffers() override;
        virtual void UpdateCaptureParams() override;
     
        void GetPowerVsTimeArray(FloatM1D &array);
        
        FloatM GetAveragePower();
        FloatM GetAveragePower(const unsigned CaptureNum);
        
        FloatM GetPeakPower();
        FloatM GetPeakPower(const unsigned CaptureNum);

        void ReadAveragePower(FloatM1D &power);
        void ReadPeakPower(FloatM1D &power);
        //#####################
        
        private:

        void ReadPower(FloatM1D &power, const std::string buffName);
        
        Calc<ConstBuffView, BuffView> LoadPowerVsTime();
        Calc<BuffView, BuffView> LoadCoreCalcs();
        
        
        Calc<ConstBuffView, BuffView> m_pvt;
        //if too many extra measurements are added this should be split up
        Calc<BuffView, BuffView> m_coreMeasurements;
        
        FloatM GetResult(int index, const std::string &buffName);
        
        double m_sampleRate;
        int m_samples;
        std::string m_pvtName;
        std::string m_resultsName;
        std::string m_peakPowName;
        std::string m_avgPowName;
        
        //mainly to support digitizer loop feature, 
        // but should be able to handle generic multi capture
        unsigned m_numSegments;
        unsigned m_segmentSize;
        
    };
    
    

    
    
    
    
    } //APPS
} //UTL