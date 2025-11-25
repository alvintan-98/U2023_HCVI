
#pragma once

#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <string.h>


#include "GX_DSPCommon.h"
#include <iostream>
#include "GX_DSPCaptMgr.h"
#include "include/dev/UTLDigitalSupport.h"

using namespace GX_DSP;

namespace GX_DSPCAPT
{

////////////////////////////////////////////////////////////////////////////////
typedef enum tagOPTION
{
    USE_MULTI_THREADING = 0x00000001,
    USE_SIMULATOR = 0x00000002,
    USE_TRACER = 0x00000004,
    USE_DUMP = 0x00000008,
    FORCE_MODE1 = 0x00000100,    //QQQ delete later

} OPTION;

extern BitSet options;

typedef enum tagLayout
{
    PARALLEL = 0,
    MSBFIRST = 1,
    LSBFIRST = 2
} Layout;


////////////////////////////////////////////////////////////////////////////////
class Capture: public SegmentBeeHive
{
public:

    Capture(const StringS& name, const PinML& pinML, const utl_HWAttr& hwAttr);
    virtual ~Capture();

    void dump();

public:
    std::string mName;
    UTL::PinML mPinML;
    uint32_t mNumPins;
    std::vector<PinInfo> mPinMap;
    SiteSet mSiteSet;
    SegmentSet mSegmentSet;
    std::map<SiteNo, SegmentSet> mSiteToSegments;

    Layout mLayout;

    uint32_t mNumWords;
    uint32_t mWordSize;

    uint32_t mNumBits;
    uint32_t mNumCycles;  // num cycles per word : 1 for parallel capture, word size for serial

    SegmentSet mActiveSegments;
    uint32_t* mData[MAX_SUPPORTED_SITES];

    virtual void read(UTL::UnsignedM1D& data, UnsignedM offset, uint32_t numWords)=0;
};

////////////////////////////////////////////////////////////////////////////////
class ParallelCapture: public Capture
{
public:

    uint32_t mReadFrom;
    uint32_t mReadWords;
    uint32_t mNumSegments;
    uint32_t mIsActiveSite[MAX_SUPPORTED_SITES];

    class Bee: public SegmentBee
    {
    public:
        ParallelCapture* mCapture;
        SegmentNo mSegmentNo;
        bool mEmployed;

        std::vector<PinInfo> mPinMap;

        struct SwizzleInfo
        {
            SiteNo mSiteNo;
            uint32_t mWordNo;
            uint32_t mValue;
        } mSwizzleTable[64];

        uint64_t mMask;

        Bee(SegmentNo segmentNo, ParallelCapture* capture);
        virtual void UserCode();
        void dump();

    protected:
        virtual ~Bee();
    };
public:
    ParallelCapture(const StringS& name, const PinML& pinML, const utl_HWAttr& hwAttr, uint32_t numWords);
    virtual void read(UTL::UnsignedM1D& data, UnsignedM offset, uint32_t numWords);
   
    void read1(uint32_t segmentNo);
    void read2(uint32_t segmentNo);
    void read3(uint32_t segmentNo);
    void read4(uint32_t segmentNo);
    void read5(uint32_t segmentNo);
    void read6(uint32_t segmentNo);
    void read7(uint32_t segmentNo);
    void read8(uint32_t segmentNo);
};

////////////////////////////////////////////////////////////////////////////////
class SerialCapture: public Capture
{
public:

    uint32_t mReadFrom;
    uint32_t mReadWords;
    uint32_t mSiteToOffset[MAX_SUPPORTED_SITES];
    uint32_t mSiteToNumWords[MAX_SUPPORTED_SITES];
    uint32_t mIsActiveSite[MAX_SUPPORTED_SITES];

    class Bee: public SegmentBee
    {
    public:
        SegmentNo mSegmentNo;
        SerialCapture* mCapture;
        bool mEmployed;

        std::vector<PinInfo> mPinMap;

        Bee(SegmentNo segmentNo, SerialCapture* capture);
        virtual void UserCode();
    };

public:
    SerialCapture(const UTL::StringS& name, const UTL::PinML& pinML, const utl_HWAttr& hwAttr, Layout layout, uint32_t numWords, uint32_t numBits);

    
    void read1(uint32_t segmentNo);
    void read2(uint32_t segmentNo);
    void read3(uint32_t segmentNo);
    void read4(uint32_t segmentNo);
    void read5(uint32_t segmentNo);
    void read6(uint32_t segmentNo);
    void read7(uint32_t segmentNo);
    void read8(uint32_t segmentNo);

    virtual void read(UTL::UnsignedM1D& data, UnsignedM offset, uint32_t numWords);
};

////////////////////////////////////////////////////////////////////////////////
struct Captures: public std::map<UTL::StringS, Capture*>
{
    void dump();
};

class CaptMgr: public GX_DSPCaptMgr, public Namespace
{
public:

    CaptMgr();
    ~CaptMgr();

    void addParallelCapture(const UTL::PinML& pinML, const UTL::StringS& name, uint32_t numWords);
    void addSerialCapture(const UTL::PinML& pinML, const UTL::StringS& name, uint32_t numWords, uint32_t wordSize, WordOrientationS wordOrientation);

    Capture* find(const UTL::StringS& name);

    void removeAllCaptures();
    void removeCapture(const UTL::StringS& name);
    void startCapture(const std::vector<UTL::StringS>& names);
    void readCapture(const UTL::StringS& name, UTL::UnsignedM1D& data, UnsignedM offset, UnsignedS numWords);
    void getNumWords(const UTL::StringS& name, UTL::UnsignedM& numWords);
    void waitForCapture(const UTL::StringS& name, UTL::BoolM& timeout);

    void dump();

    Captures mCaptures;
};

}

