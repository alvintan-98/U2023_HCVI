#pragma once

////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include <string>
#include <map>
#include <set>


#include <cosmlib/thread_support/FutureData.h>

#include <include/dev/UTLDriver.h>

////////////////////////////////////////////////////////////////////////////////
using namespace LTXC;
using namespace Core;
using namespace Cosmos;


////////////////////////////////////////////////////////////////////////////////
#define CEILM(a,m)      (((a) - 1) + (m) - ((a) - 1)%(m))
#define CEIL2N(a,m)     (((a) + (m) - 1)&( - (m)))
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
namespace GX_DSP
{

////////////////////////////////////////////////////////////////////////////////
class BitSet
{
public:
    BitSet(uint32_t flags = 0);
    ~BitSet();

    void reset(uint32_t flags);
    void set(uint32_t flags);
    void clear();
    bool isSet(uint32_t flags);
    bool isReset(uint32_t flags);

private:
    uint32_t mSet;
};

////////////////////////////////////////////////////////////////////////////////
typedef UTL::SITE SiteNo;
typedef uint32_t BitNo;
typedef uint32_t SegmentNo;
typedef uint32_t PinNo;
typedef uint32_t DomainNo;
typedef uint32_t SliceNo;
typedef uint32_t NamespaceId;

////////////////////////////////////////////////////////////////////////////////
struct SegmentSet: public std::set<SegmentNo>
{
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
struct SiteSet: public std::set<SiteNo>
{
    void dump();
};

struct Namespace
{
    Namespace();

    std::string mName;
    SegmentSet mSegmentSet;

    std::map<SegmentNo, DomainNo> mSegmentToDomain;
    std::map<SegmentNo, SliceNo> mSegmentToSlice;
    std::map<SliceNo, DomainNo> mSliceToDomain;
    std::map<SliceNo, std::set<SegmentNo> > mSliceToSegments;
    std::map<DomainNo, std::set<SegmentNo> > mDomainToSegments;
    std::map<DomainNo, std::set<SliceNo> > mDomainToSlices;
    std::map<DomainNo, std::string> mDomainNoToDomainName;

    static utl_HWAttr mHwAttr;

    void dump();
};
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
struct PinInfo
{
public:
    SiteNo mSiteNo;
    BitNo mBitNo;
    SegmentNo mSegmentNo;
    PinNo mPinNo;

public:
    PinInfo();

};

////////////////////////////////////////////////////////////////////////////////
struct PinMap: public std::vector<PinInfo>
{
public:
    SiteSet mSiteSet;
    std::map<SiteNo,SegmentSet> mSiteToSegmentSet;
    SegmentSet mSegmentSet;
    uint32_t mNumBits;

public:
    void push_back(const PinInfo& desc);
    void add(const UTL::PinML& pinML, const utl_HWAttr& hwAttr);
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#define isSimMode() Core::TesterBus::TesterItf::isSimMode()

LTXC::Core::RegisterBus* findRegisterBus(SegmentNo segmentNo);
SegmentNo getSegmentNo(const LTXC::Core::RegisterBus* registerBus);


////////////////////////////////////////////////////////////////////////////////
//  multi-threading
////////////////////////////////////////////////////////////////////////////////
class SegmentBee: public LTXC::Cosmos::FutureData
{
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)
public:
    SegmentBee();

    virtual void UserCode()=0;
    void UpdateCacheSites();
    void SyncHWContextSites();
    virtual void dump();
};

////////////////////////////////////////////////////////////////////////////////
class SegmentBeeHive: public LTXC::Cosmos::ManagedObjectMap<SegmentNo, SegmentBee>
{
public:
    enum FLAGS
    {
        USE_MULTI_THREADING = 1
    };

    BitSet flags;
    LTXC::Cosmos::MicroSecDelay mTimeOut;

public:
    SegmentBeeHive();
    virtual void doJob();

    virtual void handleTimeout(SegmentNo segmentNo);
    virtual void handleExcepton(LTXC::Cosmos::BaseException* exception = 0);
    virtual void handleExcepton(const std::string& str);

    virtual void dump();
};

////////////////////////////////////////////////////////////////////////////////
}// Namespace /////////////////////////////////////////////////////////////////
