#pragma once

#include <stdint.h>
#include <UnisonDriver.h>


////////////////////////////////////////////////////////////////////////////////
class GX_DSPSendMgr
{
public:
    typedef std::map<uint32_t, std::vector<uint32_t> > Slices;

    GX_DSPSendMgr();

    virtual ~GX_DSPSendMgr();

    static const int MAX_PINS_PER_WORD=128;
    static const int DSP_WORD_SIZE=32;

    static GX_DSPSendMgr * getInstance();

    virtual void addParallelSend(const UTL::PinML& pinML, const UTL::StringS& name, const UTL::StringS &sendRef, UTL_ReferenceType utlDspRefType, const UTL::StringS &groupName, uint32_t numWords)=0;
    virtual void addSerialSend(const UTL::PinML& pinML, const UTL::StringS& name, const UTL::StringS &sendRef, UTL_ReferenceType utlDspRefType, const UTL::StringS &groupName, uint32_t numWords, uint32_t wordSize,
            WordOrientationS wordOrientation)=0;
    virtual bool removeSend(const UTL::StringS& name)=0;
    virtual void removeAllSends()=0;

    virtual bool loadSend(const UTL::StringS& sendName, const UTL::UnsignedM1D &sendData)=0;
    virtual bool loadSend(const UTL::StringS& sendName, const UTL::UnsignedM1D &sendData, const UnsignedM& Offset, const UnsignedM& WordCount)=0;

    virtual void startSend(const std::vector<UTL::StringS>& startNames, const std::vector<uint32_t>& startIndexes)=0;

    virtual bool initHardwareBegin(uint32_t burstId, int scanConfigId)=0;
    virtual void initHardwareSegment(uint32_t segmentNo, int scanConfigId)=0;
    virtual bool initHardwareEnd(int scanConfigId)=0;

    void virtual dump()=0;

private:
    GX_DSPSendMgr(const GX_DSPSendMgr &);
    GX_DSPSendMgr & operator=(const GX_DSPSendMgr &);
};

