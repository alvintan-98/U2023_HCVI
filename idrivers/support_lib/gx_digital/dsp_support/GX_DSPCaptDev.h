#pragma once

#include "GX_DSPCapt.h"
#include "support_lib/gx_digital/dsp_support/GX_DSPDebug.h"

namespace GX_DSPCAPT
{

////////////////////////////////////////////////////////////////////////////////
struct Params
{
    typedef enum tagType
    {
        TYPE_0 = 0,
        TYPE_1 = 1,
        TYPE_2 = 2,
        TYPE_3 = 3
    } Type;

    Type mType;
    uint32_t mMemOffset;
    void* mBuffer;
    uint32_t mNumWords;

    Params() :
            mType(TYPE_0),
            mMemOffset(0),
            mBuffer(0),
            mNumWords(0)
    {
    }
};

////////////////////////////////////////////////////////////////////////////////
struct ParamsType0: Params
{
    ParamsType0()
    {
        mType = TYPE_0;
    }
};

////////////////////////////////////////////////////////////////////////////////
struct ParamsType1: Params
{
    std::map<uint32_t, uint32_t> clcMap;
    uint32_t mWordSize;
    ParamsType1()
    {
        mType = TYPE_1;
        mWordSize = 2;
    }
};

/////////////////////////////////////////////////////////////////////////////////
struct ParamsType2: Params
{
    Layout mLayout;
    uint32_t mPinNo;
    uint32_t mNumBits;

    ParamsType2() :
            mLayout(MSBFIRST),
            mPinNo(0),
            mNumBits(1)
    {
        mType = TYPE_2;
    }
};


////////////////////////////////////////////////////////////////////////////////
class Device
{

public:
    std::vector<uint8_t> mCache;
    SegmentNo mSegmentNo;
    LTXC::Core::RegisterBus* mRegisterBus;

public:

    Device(SegmentNo segmentNo);
    virtual ~Device();

    ////////////////////////////////////////////////////////////////////////////
    virtual void dump();

    ////////////////////////////////////////////////////////////////////////////
    virtual void reset();
    virtual void enableCapture(uint32_t numWords);

    ////////////////////////////////////////////////////////////////////////////
    virtual void start(uint32_t numCycles);

    ////////////////////////////////////////////////////////////////////////////
#if 1 //QQQ INCLUDE_UNUSED_CODE
    virtual bool wait(uint32_t timeout);
#endif
    ////////////////////////////////////////////////////////////////////////////
    virtual void flush();
    virtual void read(ParamsType0* params);
#ifdef INCLUDE_UNUSED_CODE //QQQ INCLUDE_UNUSED_CODE
    virtual void read(ParamsType1* params);
#endif
    virtual void read(ParamsType2* params);

    ////////////////////////////////////////////////////////////////////////////
    virtual uint32_t getNumCycles();
};

////////////////////////////////////////////////////////////////////////////////
class Devices: public std::map<SegmentNo, Device*>
{
private:
    static Devices* mInstance;

private:
    Devices();
    Devices(const Devices& rhs);
    Devices& operator =(const Devices& rhs);

public:
    static Devices* getInstance();
    ~Devices();

    void add(SegmentNo segmentNo);
    void dump();

};

}

