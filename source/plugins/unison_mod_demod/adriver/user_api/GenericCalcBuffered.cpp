#include "GenericCalcBuffered.h"

#include "data_buffer/DataBuffer.h"
#include "dev/UnisonErrors.h"
#include "CalcManager.h"

namespace UTL { 
    namespace APPS {
    
    
    GenericCalcBuffered::GenericCalcBuffered(const std::string &CalcName, const PinM &MeasurePin)
    : BufferExec(CalcName.c_str()),
      m_mu(),
      m_guardBuffName(CalcName+"_GUARD"),
      m_calcOffsetName(CalcName+"_OFFSET"),
      m_captureName(), 
      m_capturePin(MeasurePin),
      m_sampleRate(0),
      m_rfFrequency(0),
      m_dataTimeout(1),
      m_samples(0),
      m_captureSamples(0),
      m_offset(0),
      m_activeSites(UTL_VOID),
      m_calcLocked(false),
      m_calcEnabled(true),
      m_calcStarted(false),
      m_digLoops(1)
    {
        SitesContext cxt(LOADED_SITES_TYPE);
        m_capturePin = MeasurePin;
        DATABUFF.Create(m_guardBuffName.c_str());
        

        DATABUFF.Create(m_calcOffsetName.c_str(), DATABUFF_DOUBLE_DATA);
        FloatM1D offsets(1, 0);
        DATABUFF.Write(m_calcOffsetName.c_str(), CapturePin(), offsets);
    }
    
    GenericCalcBuffered::~GenericCalcBuffered() = default;
    
    std::string GenericCalcBuffered::CalcName() const
    { return getName(); }
    
    void GenericCalcBuffered::SetCaptureName(const StringS &CaptureName)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_captureName = CaptureName;
    }
    
    std::string GenericCalcBuffered::CaptureName() const
    {
        return m_captureName;
    }
    

    PinM GenericCalcBuffered::CapturePin() const
    {return m_capturePin; }
    
    void GenericCalcBuffered::SetDataTimeOut(const FloatS &timeout)
    {
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_dataTimeout = timeout;
    }
    
    FloatS GenericCalcBuffered::DataTimeout() const
    {
        return m_dataTimeout;
    }
    
    void GenericCalcBuffered::SetOffsetSamples(const UnsignedM &OffsetSamples)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_offset = OffsetSamples;
    }
    
    void GenericCalcBuffered::SetOffsetTime(const FloatM &OffsetTime)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_offset = (MATH.Round(m_sampleRate/OffsetTime));
    }
    
    
    UnsignedS GenericCalcBuffered::CalcSamples() const
    {
        return m_samples;
    }
    
    void GenericCalcBuffered::SetNumLoops(const UnsignedS &loops)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_digLoops = loops;
    }
    
    UnsignedS GenericCalcBuffered::GetNumLoops() 
    {
        return m_digLoops;
    }
    
    UnsignedM GenericCalcBuffered::CalcOffsetSamples() const
    {
        return m_offset;
    }
    
    FloatS GenericCalcBuffered::CalcTime() const
    {
        return (m_samples/m_sampleRate);
    }
    
    FloatM GenericCalcBuffered::CalcOffsetTime() const
    {
        return (m_offset/m_sampleRate);
    }
    
    double GenericCalcBuffered::SampleRate() const
    {
        return m_sampleRate;
    }
    
    FloatS GenericCalcBuffered::RfFrequency() const
    {
        return m_rfFrequency;
    }
    
    void GenericCalcBuffered::SetCalcSamples(const UnsignedS &Samples)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_samples = Samples;
    }
    
    void GenericCalcBuffered::SetCalcSampleRate(const FloatS &SampleRate)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_sampleRate = SampleRate;
    }
    
    void GenericCalcBuffered::SetCalcFrequency(const FloatS &RfFrequency)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_rfFrequency = RfFrequency;
    }
    
    
    Sites GenericCalcBuffered::GetActiveCalcSites() const
    {
        return m_activeSites;
    }
    
    void GenericCalcBuffered::SetActiveCalcSites(const Sites ActiveSites)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        m_activeSites = ActiveSites;
    }
    
    void GenericCalcBuffered::SetBufferOffset(const UnsignedM &bufferOffset)
    {
        CalcGuard();
        m_bufferOffset = bufferOffset;
        DATABUFF.Write(m_calcOffsetName.c_str(), CapturePin(), FloatM1D(1, bufferOffset));
    }
    
    UnsignedM GenericCalcBuffered::BufferOffset() const
    {
        return m_bufferOffset;
    }
    
    void GenericCalcBuffered::LockCalcForExecution()
    {
        DATABUFF.ReenableExecution(m_guardBuffName.c_str());
        m_calcLocked = true;
    }
    
    void GenericCalcBuffered::CalcGuard()
    {
        //check first if the calc is unlocked and return if it is
        if(!m_calcLocked || !m_calcStarted)
            return;
        
        ResultsSitesContext ctx(GetActiveCalcSites());

        //The logic below is not affected by the known IsDataComplete() bug because 
        //it relies only on the timeout wait from WaitForData() and on the IsComplete flag 
        //that is manually set by ReleaseGuard().
        DATABUFF.WaitForData(m_guardBuffName.c_str(), m_capturePin, m_dataTimeout);
        if(DATABUFF.IsDataComplete(m_guardBuffName.c_str(), m_capturePin).AllNotEqual(false)) { 
            m_calcLocked = false;
            m_calcStarted = false;
            return;
        }
        //throw error since the calc is still locked and the check has reached the timeout
         UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                          "Attempt to change calc settings while calc is already running. Timeout while waiting for calc to finish", 
                          CapturePin(), 
                          NO_SITES, 
                          StringS(CalcName().c_str()),  
                          __FILE__, __LINE__);
    }
    
    std::string GenericCalcBuffered::GuardBuffName() const
    {
        return m_guardBuffName;
    }
    
    std::string GenericCalcBuffered::OffsetName() const
    {
        return m_calcOffsetName;
    }
    
    void GenericCalcBuffered::ReleaseGuard(LTXC::DataBuffer::BufferHandle &buff)
    {
        LTXC::DataBuffer::BufferHandle guardBuff(LTXC::DataBuffer::get().getDataBuffer(m_guardBuffName.c_str(), buff.getPinId(), false, LTXC::DataBuffer::NonData));
        guardBuff.setDataComplete(true);
    }
    
    void GenericCalcBuffered::SetDeviceId()
    {
        m_deviceSerialNum = TestProg.GetCurrentSerial();
    }
    
    bool GenericCalcBuffered::IsWrongDeviceId() const
    {
        if(m_deviceSerialNum.Equal(TestProg.GetCurrentSerial()).AnyEqual(false)) {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, 
                          "Attempt to read results from a previous run. Check that new calc is being initiated on current run", 
                          CapturePin(), 
                          NO_SITES, 
                          StringS(CalcName().c_str()),  
                          __FILE__, __LINE__);
             return true;
         }
        
        return false;
    }
    
    void GenericCalcBuffered::EnableCalc(const bool enable)
    {
        CalcGuard();
        LTXC::Cosmos::Mutex::Lock lock(m_mu);
        
        m_calcEnabled = enable;
    }
    bool GenericCalcBuffered::IsCalcEnabled() const
    {
        return m_calcEnabled;
    }

    
    } //APPS
} // UTL