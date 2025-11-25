#pragma once

////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <string.h>


#include <dev/UTLDigitalSupport.h>

#include <iostream>
#include "GX_DSPSendDev.h"
#include "GX_DSPSendMgr.h"
#include "include/dev/UTL_ModelSupport.h"

////////////////////////////////////////////////////////////////////////////////
using namespace GX_DSP;
using namespace UTL;

////////////////////////////////////////////////////////////////////////////////
namespace GX_DSPSEND
{

typedef UTL_ReferenceType ReferenceType;
const char* getReferenceTypeName(ReferenceType type);

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
typedef enum tagOPTIONS
{
    USE_MULTI_THREADING = 0x00000001,
    USE_TRACER = 0x00000004,
    ENABLE_MEMMGR = 0x00000008,
    USE_DUMP = 0x000000010
} OPTIONS;

////////////////////////////////////////////////////////////////////////////////
extern BitSet options;

////////////////////////////////////////////////////////////////////////////////
typedef enum tagDataLayoutType
{
    LAYOUT_UNDEFINED,
    LAYOUT_PARALLEL,
    LAYOUT_MSBFIRST,
    LAYOUT_LSBFIRST
} DataLayout;

const char* getSendTypeName(DataLayout type);

////////////////////////////////////////////////////////////////////////////////
class GroupInfo;
class SendMgr;

////////////////////////////////////////////////////////////////////////////////
typedef enum tagFLAGS
{
    // state flags
    DATA_CHANGED = 0x00000001,
    DATA_LOADED = 0x00000002,
    GROUP_CHANGED = 0x00000008,
    DSPG_ARMED = 0x00000020,
    RSPG_ARMED = 0x00000040,
    USE_MSPGSCHEME = 0x00000080,
    FORCE_DIRECT_MAPPING  = 0x00000100,
} FLAGS;

////////////////////////////////////////////////////////////////////////////////
class SendInfo
{
public:
    uint32_t mNumWords;
    uint32_t mNumBits;    // Note : mNumBits is reused for Number of Pins if waveform is PARALLEL;
    uint32_t mPatternLength;
    std::string mName;
    UTL::PinML mPinML;
    GroupInfo* mGroup;
    PinMap mPinMap;

public:
    ~SendInfo();

    void dump();

private:
    SendInfo & operator=(const SendInfo &);
};

////////////////////////////////////////////////////////////////////////////////
struct Sends: public std::map<std::string, SendInfo*>
{
public:
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
struct PinVectors: public std::map<PinNo, std::vector<uint32_t> >
{
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
struct SegmentVectors: public std::map<SegmentNo, PinVectors>
{
    void dump();
};

struct ChannelInfo
{
    PinNo mPinNo;
    uint32_t mModuleNo;
    uint32_t mModuleChannelNo;
    ChannelNo mChannelNo;
};
////////////////////////////////////////////////////////////////////////////////
struct ChannelsMap: public std::vector<ChannelInfo>
{
    void dump();
};


////////////////////////////////////////////////////////////////////////////////
struct SegmentInfo
{
public:
    uint32_t mSegmentNo;
    uint32_t mMemId;
    uint32_t mMemSize;
    uint32_t mMemOffset;
    uint32_t mNumPins;
    uint32_t mNumModules;
    uint32_t mModeNo;
    SiteSet mSiteSet;

    ChannelsMap mPinToChannel;
    std::map<SiteNo, std::vector<PinNo> > mPinSets;
    BitSet flags;

public:
    SegmentInfo();
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
struct GroupInfo
{
public:
    BitSet flags;

    std::map<SegmentNo, SegmentInfo> mSegmentInfo;
    SegmentVectors mSegmentVectors;

    DataLayout mDataLayoutType;
    ReferenceType mReferenceType;
    std::map<SegmentNo, uint32_t> mPatternLength;

    Sends mSends;
    std::string mName;

public:
    ////////////////////////////////////////////////////////////////////////////
    GroupInfo();
    virtual ~GroupInfo();

    ////////////////////////////////////////////////////////////////////////////
    virtual SendInfo* addSend(const UTL::PinML& pinML, const std::string& name, DataLayout dataLayout, ReferenceType refType, uint32_t numWords, uint32_t numBits);
    virtual void loadSend(const UTL::UnsignedM1D& data, SendInfo& send,const UnsignedM& offset, const UnsignedM& wordCount)=0;
    virtual void start();

    ////////////////////////////////////////////////////////////////////////////
    virtual void allocMem()=0;
    virtual void freeMem()=0;

    ////////////////////////////////////////////////////////////////////////////
    virtual void dump();
};

////////////////////////////////////////////////////////////////////////////////
struct DspGroupInfo: public GroupInfo
{
public:
    ////////////////////////////////////////////////////////////////////////////
    DspGroupInfo();
    ~DspGroupInfo();

    virtual void loadSend(const UTL::UnsignedM1D& data, SendInfo& send, const UnsignedM& offset, const UnsignedM& wordCount);

    ////////////////////////////////////////////////////////////////////////////
    uint32_t calculateMemSize(uint32_t numModules, uint32_t numChannels, uint32_t patternLength);
    virtual void allocMem();
    virtual void freeMem();

};

////////////////////////////////////////////////////////////////////////////////
struct RegGroupInfo: public GroupInfo
{
public:
    ////////////////////////////////////////////////////////////////////////////
    RegGroupInfo();
    ~RegGroupInfo();

    virtual void loadSend(const UTL::UnsignedM1D& data, SendInfo& send, const UnsignedM& offset, const UnsignedM& wordCount);

    virtual void allocMem();
    virtual void freeMem();
    ////////////////////////////////////////////////////////////////////////////
    virtual void start();

};

////////////////////////////////////////////////////////////////////////////////
struct Groups: public std::map<std::string, GroupInfo*>
{
    void erase(iterator it);
    void erase(std::string name);
    void clear();

    void dump();
};

////////////////////////////////////////////////////////////////////////////////
class GroupOrderTable: public std::vector<std::string>
{
public:

    void dump();
};

////////////////////////////////////////////////////////////////////////////////
struct SegmentOrderTables: public std::map<SegmentNo, SegmentOrderTable>
{
    void dump();
};
struct MuxesConfig: public std::map<SegmentNo, MuxConfig>
{
    void dump();
};

struct Setup
{

    Setup();
    std::string  mName;
    std::set<uint32_t> mBurstSet;
    BitSet flags;
    GroupOrderTable mGroupOrderTable;
    DomainNo mDomainNo;
    SegmentOrderTables mSegmentOrderTables;
    MuxesConfig mMuxesConfig;

    void dump();
};

struct Setups: public std::map<std::string, Setup>
{
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
class SendMgr: public GX_DSPSendMgr, public Namespace
{
public:
    BitSet flags;
    Groups mGroups;
    Sends mSends;

    Setups mSetups;
    std::map<DomainNo, std::string> mArmedSetups;
    std::map<DomainNo, std::string> mLastSetups;
    uint32_t mLastBurstId;
public:

    SendMgr();
    ~SendMgr();

    ////////////////////////////////////////////////////////////////////////////
    virtual void addParallelSend(const UTL::PinML& pinML, const UTL::StringS& name, const UTL::StringS &sendRef, UTL_ReferenceType utlDspRefType, const UTL::StringS &groupName, uint32_t numWords);
    virtual void addSerialSend(const UTL::PinML& pinML, const UTL::StringS& name, const UTL::StringS &sendRef, UTL_ReferenceType utlDspRefType, const UTL::StringS &groupName, uint32_t numWords, uint32_t numBits,
            WordOrientationS wordOrientation);
    virtual void addSend(const UTL::PinML& pinML, std::string sendName, std::string sendRef, std::string groupName, DataLayout dataLayoutType, ReferenceType reerencefType, uint32_t numWords, uint32_t numBits);
    virtual bool removeSend(const UTL::StringS& name);
    virtual bool removeSend(std::string name);
    virtual void removeAllSends();
    virtual bool loadSend(const UTL::StringS& sendName, const UTL::UnsignedM1D &sendData);
    virtual bool loadSend(const UTL::StringS& sendName, const UTL::UnsignedM1D &sendData, const UnsignedM& Offset, const UnsignedM& WordCount);
    virtual bool checkLoadDataForSharedPins(const UnsignedM1D &data, SendInfo& send);

    virtual void startSend(const std::vector<UTL::StringS>& startNames, const std::vector<uint32_t>& startIndexes);

    ////////////////////////////////////////////////////////////////////////
    void removeGroup(std::string name);

    ////////////////////////////////////////////////////////////////////////////
    virtual bool initHardwareBegin(uint32_t burstId, int scanConfigId);
    virtual void initHardwareSegment(SegmentNo segmentNo, int scanConfigId);
    virtual bool initHardwareEnd(int scanConfigId);

    ////////////////////////////////////////////////////////////////////////////
    void computeDspgSegmentOrderTable(Setup& burstInfo);
    void computeDspgMuxMap(Setup& burstInfo);

    ////////////////////////////////////////////////////////////////////////////
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
}///////////////////////////////////////////////////////////////////////////////
