#pragma once 

#include <Unison.h> 
#include <unordered_map>

#include "data_buffer/DataBuffer.h"
#include "cosmlib/thread_support/Mutex.h"

namespace UTL { 
    namespace APPS {
    
///////////////////////////////////////////////////////////////
// GenericCalcBuffered is the class that is designed to be a //
// base class for backgrounded calculations on buffered time //
// domain data from hardware. The calc manager should hold   //
// pointers to these genericCalcs that will be requested by  //
// the classes that need to use them. The derived classes    //
// need to have an enum defined in the calcManager and an    //
// associated string tag to allow for a unique instance to   //
// be created/accessed in the calc manager map.              //
// The CalcManageris then responsible for placement and      //
// retrieval from the map.                                    //
///////////////////////////////////////////////////////////////


class GenericCalcBuffered : public LTXC::DataBuffer::BufferExec
{
    public:
    GenericCalcBuffered(const std::string &CalcName, const PinM &MeasurePin);
    virtual ~GenericCalcBuffered();
    
    GenericCalcBuffered(const GenericCalcBuffered&) = delete;
    GenericCalcBuffered& operator=(GenericCalcBuffered&) = delete;
    GenericCalcBuffered(GenericCalcBuffered&& other) = delete;
    
    GenericCalcBuffered& operator=(GenericCalcBuffered&& a) = delete;
    
    virtual void userCode(LTXC::DataBuffer::BufferHandle &buff) = 0;
    
    //available for buffered objects to setup as needed
    //StartCalcs will call Prepare before reading data into the capture buff and starting the calc.
    virtual void Prepare() = 0;
    
    //releases all data from buffer memories owned by calc
    virtual void ClearCalcBuffers() = 0;
    
    //releases all data from calc buffers used for results
    //storage only, settings and data used for computation are kept intact
    virtual void RemoveResultsDataBuffers() = 0;
    
    //update calc samples and offset 
    //with the new information about the capture that
    //is set during StartCalcs if needed
    virtual void UpdateCaptureParams() = 0;
    
    //This is the unique name used to created and access the calc in the calc manager
    std::string CalcName() const; 

    //The name of the RF capture buffer that the calc will be attached to 
    //is defined in the StartCalcs and set using this api
    void SetCaptureName(const StringS &CaptureName);
    std::string CaptureName() const;
    
    PinM CapturePin() const;
    
    //set timeout to wait for results data from buffer
    void SetDataTimeOut(const FloatS &timeout);
    FloatS DataTimeout() const;
    
    //User can set the number of offset samples. This is the offset from the start of the
    // capture set up using the RF. measure setup, which could be different than 
    // the offset from actual readback data.
    void SetOffsetSamples(const UnsignedM &OffsetSamples);
    UnsignedM CalcOffsetSamples() const;
    
    void SetOffsetTime(const FloatM &OffsetTime);
    FloatM CalcOffsetTime()const;
    

     //User can set the number of samples used in the calc
    //the number of samples in the data read back may be different
    //if multiple calcs are involved
    void SetCalcSamples(const UnsignedS &Samples);
    UnsignedS CalcSamples() const;
    FloatS CalcTime() const;

    void SetNumLoops(const UnsignedS &loops);
    UnsignedS GetNumLoops();
    
    
    double SampleRate()const ;
    void SetCalcSampleRate(const FloatS &SampleRate);
    
    
    void SetCalcFrequency(const FloatS &RfFrequency);
    FloatS RfFrequency()const;
    
    //Need to keep try of what sites are active when
    //calc is created, we want to return results from 
    //currently disabled sites IF they were enabled at 
    //the time of calculation
    Sites GetActiveCalcSites() const;
    void SetActiveCalcSites(const Sites ActiveSites);
    
    
    //This is the offset between the start of the buffer
    //and the start of calculation. If there is only one
    //calc running it will always be 0.
    //this is for if there are multiple calcs with different
    //offsets.
    void SetBufferOffset(const UnsignedM &bufferOffset);
    UnsignedM BufferOffset() const;
    
    
    //The StartCalcs will call this as the last step before the capture data is read
    // into the buffer and the calc is initiated. Calc objects can then
    // call CalcGuard at the beginning of any non const member functions to 
    // make sure that they don't modify settings while the calc runs 
    // CalcGuard will block execution until the calc completes or in the
    // worst case return a timeout
    void LockCalcForExecution();
    void CalcGuard();
    
    void SetCalcStartedStatus(bool isCalcStarted) { m_calcStarted = isCalcStarted; };
    bool DidCalcStart() { return m_calcStarted; }
    
    
    //When the calc is started we will set the current run serial number,
    // later when results are returned this should be checked to ensure
    // the data in the buffer is not from previous run
    void SetDeviceId();
    bool IsWrongDeviceId() const;
    
    
    void SetCaptureSamples(const unsigned samples) 
    { 
        LTXC::Cosmos::Mutex::Lock lock(m_mu); 
        m_captureSamples = samples; 
    };
    
     //if user doesn't set calc samples then calc can
    //fall back to use the number in the capture setup
    unsigned CaptureSamples() const { return m_captureSamples; };
    
    void SetCaptureSampleRate(const double sampleRate) 
    { 
        LTXC::Cosmos::Mutex::Lock lock(m_mu); 
        m_captureSampleRate = sampleRate; 
    };
    
     //if user doesn't set calc samples then calc can
    //fall back to use the number in the capture setup
    double CaptureSampleRate() const { return m_captureSampleRate; };
    
    void EnableCalc(const bool enable);
    bool IsCalcEnabled() const;
    
    void SetSpectrumOptimizedEnable(const bool enable) {CalcGuard(); m_enableSpectrumOptimization = enable;};  
    bool GetSpectrumOptimizedEnable() const  {return(m_enableSpectrumOptimization);};
    
    protected:
    LTXC::Cosmos::Mutex m_mu;
    
    std::string GuardBuffName() const;
    std::string OffsetName() const;
    
    //this needs to be called in the UserCode function before any return statements
    //This will unlock the calc so that user can call setup functions and modify parameters again
    void ReleaseGuard(LTXC::DataBuffer::BufferHandle &buff);
    
    
        
    private:
    std::string m_guardBuffName;
    std::string m_calcOffsetName;
    std::string m_captureName;
    
    double m_sampleRate;
    double m_rfFrequency;
    
    PinM m_capturePin;
    FloatS m_dataTimeout;
    
    UnsignedS m_samples;
    
    //if user doesn't set calc samples then calc can
    //fall back to use the number in the capture setup
    unsigned m_captureSamples;
    
    unsigned m_captureSampleRate=0;
    
    //this is the total calc offset
    UnsignedM m_offset; 
    
    //This is the offset between the start of the buffer
    //and the start of calculation. If there is only one
    //calc running it will always be the same as offset.
    //this is for if there are multiple calcs with different
    //offsets.
    UnsignedM m_bufferOffset;
    

    
    Sites m_activeSites; 
    
    bool m_calcLocked;
    
    UnsignedM m_deviceSerialNum;
    
    bool m_calcEnabled;

    
    bool m_calcStarted;
    
    unsigned m_digLoops;
    
    bool m_enableSpectrumOptimization = false;
    
    
    
};    
    
    
    } //APPS
} //UTL