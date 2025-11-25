#pragma once

#include <UnisonDriver.h>
#include <stdint.h>

/////////////////////////////////////////////////////////////////////////////////////////////////
class GX_DSPCaptMgr
{
public:
    GX_DSPCaptMgr()
    {
    }

    virtual ~GX_DSPCaptMgr();

    static GX_DSPCaptMgr * getInstance();

    virtual void addParallelCapture(const UTL::PinML& pinML, const UTL::StringS& name, uint32_t numWords)=0;
    virtual void addSerialCapture(const UTL::PinML& pinML, const UTL::StringS& name, uint32_t numWords, uint32_t wordSize, WordOrientationS wordOrientation)=0;
    virtual void removeCapture(const UTL::StringS& name)=0;
    virtual void removeAllCaptures()=0;

    virtual void startCapture(const std::vector<UTL::StringS>& names)=0;
    virtual void readCapture(const UTL::StringS& name, UTL::UnsignedM1D& data, UnsignedM offset, UnsignedS numWords)=0;
    virtual void getNumWords(const UTL::StringS& name, UTL::UnsignedM& numWords)=0;
    virtual void waitForCapture(const UTL::StringS& name, UTL::BoolM& timeout)=0;

    virtual void dump() = 0;
private:
    GX_DSPCaptMgr(const GX_DSPCaptMgr &);
    GX_DSPCaptMgr & operator=(const GX_DSPCaptMgr &);
};

