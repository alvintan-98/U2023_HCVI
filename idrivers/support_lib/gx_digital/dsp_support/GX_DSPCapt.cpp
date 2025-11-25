
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <queue>
#include <string.h>

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////


#include <config/phx_gx1/GX1Globals.h>
#include <XDB/Phoenix/derived/registers/PHX_GX1.h>

//#include <Profiler/ProfilerTimer.hxx>  //for ProfilerTimer rt("Something", __FILE__, __LINE__, 0);

////////////////////////////////////////////////////////////////////////////////
#include <iostream>
#include "GX_DSPCaptDev.h"

#define PARALLEL_CAPT_ALG 1
#define SERIAL_CAPT_ALG 1
////////////////////////////////////////////////////////////////////////////////

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace XDB;
using namespace PHX_GX1;
using namespace SEG1;
using namespace STG;
using namespace Cosmos;
using namespace std;

using namespace GX_DSP;

////////////////////////////////////////////////////////////////////////////////
namespace GX_DSPCAPT
{
////////////////////////////////////////////////////////////////////////////////
BitSet options;

#define NUM_LOCKS  64

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
Capture::Capture(const StringS& name, const PinML& pinML, const utl_HWAttr& hwAttr) :
    SegmentBeeHive()
{
    PinInfo pinInfo;

    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

    iPins.SetFilter(hwAttr);

    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter)
    {
        pinInfo.mSiteNo = siteIter.GetValue();

        for (pinInfo.mBitNo = 0; pinInfo.mBitNo < numPins; pinInfo.mBitNo++)
        {
            const utl_PinSRec& pinSrec = iPins.GetPinRec(pinInfo.mSiteNo, numPins - pinInfo.mBitNo - 1);

            if (hwAttr.Contains(pinSrec.GetHardwareType()))
            {
                const RegisterBus* registerBus = &pinSrec.GetTesterBusResourceItem().getRegisterBus();

                pinInfo.mSegmentNo = getSegmentNo(registerBus);
                pinInfo.mPinNo = (SegmentNo) pinSrec.GetBoardChannel() % 64;

                mSiteSet.insert(pinInfo.mSiteNo);
                mSegmentSet.insert(pinInfo.mSegmentNo);
                mSiteToSegments[pinInfo.mSiteNo].insert(pinInfo.mSegmentNo);
                mPinMap.push_back(pinInfo);
            }
        }
    }

    mLayout = PARALLEL;
    mName = name;
    mPinML = pinML;
    mNumPins = numPins;

    mNumWords = 0;
    mNumBits = 0;
    mWordSize = 0;
    mNumCycles = 0;
}

////////////////////////////////////////////////////////////////////////////////
Capture::~Capture()
{
    // Intentionally left blank
}

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
ParallelCapture::ParallelCapture(const StringS& name, const PinML& pinML, const utl_HWAttr& hwAttr, uint32_t numWords) :
    Capture(name, pinML, hwAttr)
{
    for (SegmentSet::iterator it = mSegmentSet.begin(); it != mSegmentSet.end(); it++)
    {
        SegmentNo segmentNo = *it;

        Bee* bee = new Bee(segmentNo, this);

        if (bee)
        {
            for (PinMap::iterator it = mPinMap.begin(); it != mPinMap.end(); it++)
            {
                PinInfo & pinInfo = *it;

                if (pinInfo.mSegmentNo == segmentNo)
                {
                    bee->mPinMap.push_back(pinInfo);
                }
            }
            insert(segmentNo, bee);
        }
    }

    mNumSegments = 0;
    mReadFrom = 0;
    mReadWords = 0;

    mNumBits = mNumPins;
    mLayout = PARALLEL;
    mNumWords = numWords;
    mWordSize = CEIL2N(mNumBits,32) / 32;
    mNumCycles = 1;
}

////////////////////////////////////////////////////////////////////////////////
void ParallelCapture::read(UnsignedM1D& data, UnsignedM offset, uint32_t numWords)
{
    SegmentSet segmentSet;
    uint32_t wordSize = mWordSize;

    memset(mIsActiveSite, 0, sizeof(mIsActiveSite));

    numWords = min(numWords, mNumWords - (uint32_t) offset[ActiveSites.Begin().GetValue()]);

    uint32_t maxWords = 0;
    for (const_iterator it = begin(); it != end(); it++)
    {
        SegmentNo segmentNo = it->first;
        maxWords = max(maxWords, Devices::getInstance()->at(segmentNo)->getNumCycles());
        if (isSimMode()) maxWords = mNumWords*mNumCycles;
    }

    numWords = min(numWords, maxWords / mNumCycles);

    if (data.GetSize(0) < numWords * wordSize)
    {
        std::stringstream txt;
        txt << "ReadCapture" << " \"" << mName
                << "\" " << "requires " << numWords * wordSize
                << "words. Supplied size of data array is "
                << data.GetSize() << "words";
        UTL_ReportError(UTL_ERR_INTERNAL, txt.str().c_str());
    }

    for (const_iterator it = begin(); it != end(); it++)
    {
        SegmentNo segmentNo = it->first;
        Bee* bee = reinterpret_cast<Bee*>(it->second);
        bee->mEmployed = false;
    }

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SiteNo siteNo = (SiteNo) (*it);
        mIsActiveSite[siteNo] = 1;
        mReadFrom = offset[siteNo];
        mReadWords = numWords;

        segmentSet.insert(mSiteToSegments[siteNo].begin(), mSiteToSegments[siteNo].end());

        uint32_t* startPtr;  // unused variable;
        uint32_t* endPtr;    // unused variable;

        data[(SITE) siteNo].GetPointers(startPtr, endPtr);
        memset(startPtr, 0, (numWords * wordSize) * sizeof(uint32_t));

        mData[siteNo] = startPtr;
    }

    for (SegmentSet::const_iterator it = segmentSet.begin(); it != segmentSet.end(); it++)
    {
        SegmentNo segmentNo = *it;
        Bee* bee = reinterpret_cast<Bee*>(operator[](segmentNo));
        bee->mEmployed = true;
        bee->UpdateCacheSites();
    }

    mNumSegments = segmentSet.size();

    flags.set(USE_MULTI_THREADING);

    if (mNumWords < 64 || segmentSet.size() < 2 || options.isReset(USE_MULTI_THREADING)) flags.reset(USE_MULTI_THREADING);

    doJob();
}

////////////////////////////////////////////////////////////////////////////////
ParallelCapture::Bee::Bee(SegmentNo segmentNo, ParallelCapture* capture) :
    SegmentBee()
{
    mSegmentNo = segmentNo;
    mCapture = capture;
    mMask = 0;
    mEmployed = false;
}

////////////////////////////////////////////////////////////////////////////////
ParallelCapture::Bee::~Bee()
{
}

////////////////////////////////////////////////////////////////////////////////

struct Job
{
    Job() :
            mOffset(0),
            mNumWords(0),
            mLockNo(0)
    {
    }
    uint32_t mOffset;
    uint32_t mNumWords;
    uint32_t mLockNo;
};

////////////////////////////////////////////////////////////////////////////////


class Locks: public std::vector<LTXC::Cosmos::Mutex*>
{
public:
    static Locks* getInstance();

private:
    static Locks* mInstance;
    Locks();
    ~Locks();
};

Locks* Locks::mInstance = 0;

////////////////////////////////////////////////////////////////////////////////
Locks::Locks()
{
    resize(NUM_LOCKS);
    for (uint32_t i = 0; i < NUM_LOCKS; i++)
    {
        at(i) = new LTXC::Cosmos::Mutex();
    }
}

////////////////////////////////////////////////////////////////////////////////
Locks::~Locks()
{
    for (uint32_t i = 0; i < NUM_LOCKS; i++)
    {
        delete at(i);
    }
}

////////////////////////////////////////////////////////////////////////////////
Locks* Locks::getInstance()
{
    if (mInstance == 0)
    {
        mInstance = new Locks();
    }
    return mInstance;
}

////////////////////////////////////////////////////////////////////////////////
#if PARALLEL_CAPT_ALG == 1
void ParallelCapture::read1(uint32_t segmentNo)
{

    Bee* bee = reinterpret_cast<Bee*>(operator[](segmentNo));

    if (!bee->mEmployed)
    {
        return; // Jobless bee
    }

    ////////////////////////////////////////////////////////////////////////////
    uint32_t numPins = bee->mPinMap.size();

    uint32_t offset = mReadFrom;
    uint32_t numWords = mReadWords;
    uint32_t wordSize = mWordSize;
    uint32_t wordOffset = 0;
    uint64_t mask = 0;

    Bee::SwizzleInfo swizzleTable[64];

    ////////////////////////////////////////////////////////////////////////////
    memset(swizzleTable, 0, sizeof(swizzleTable));

    for (uint32_t i = 0; i < numPins; i++)
    {
        PinInfo pinInfo = bee->mPinMap[i];
        SiteNo siteNo = pinInfo.mSiteNo;

        if (mIsActiveSite[siteNo])
        {
            PinNo pinNo = pinInfo.mPinNo;
            BitNo bitNo = pinInfo.mBitNo;

            swizzleTable[pinNo].mSiteNo = siteNo;
            swizzleTable[pinNo].mWordNo = bitNo / 32;
            swizzleTable[pinNo].mValue = 1 << (bitNo % 32);
            mask |= 1LL << pinNo;
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    Device* device = Devices::getInstance()->at(segmentNo);
    device->mCache.resize(numWords * sizeof(uint64_t));
    uint64_t* buffer = (uint64_t*) device->mCache.data();

    ParamsType0 params;

    params.mMemOffset = offset * 2;
    params.mNumWords = numWords * 2;
    params.mBuffer = buffer;

    device->read(&params);

    uint32_t** dataPtrs = mData;

    uint32_t numWordsPerJob = max(1U, numWords / NUM_LOCKS);
    uint32_t numJobs = (numWords + numWordsPerJob - 1) / numWordsPerJob;

    if (flags.isReset(USE_MULTI_THREADING))
    {
        numWordsPerJob = numWords;
        numJobs = 1;
    }

    queue<Job> jobList;

    for (uint32_t jobNo = 0; jobNo < numJobs; jobNo++)
    {
        Job job;
        job.mOffset = numWordsPerJob * jobNo;
        job.mNumWords = min(numWordsPerJob, numWords);
        job.mLockNo = jobNo % NUM_LOCKS;

        jobList.push(job);
        numWords -= job.mNumWords;
    }

    Locks* locks = Locks::getInstance();

    while (!jobList.empty())
    {
        Job job = jobList.front();
        jobList.pop();

        {
            LTXC::Cosmos::Mutex::Lock locker(*locks->at(job.mLockNo), true);

            {
                buffer = (uint64_t*) device->mCache.data() + job.mOffset;
                uint32_t numWords = job.mNumWords;
                wordOffset = wordSize * job.mOffset;

                while (numWords--)
                {
                    uint64_t data = *buffer++ & mask;

                    int bitNo = 0;

                    while (data)
                    {
                        if ((uint32_t) data & 1)
                        {
                            Bee::SwizzleInfo& swizzleInfo = swizzleTable[bitNo];
                            dataPtrs[swizzleInfo.mSiteNo][wordOffset + swizzleInfo.mWordNo] |= swizzleInfo.mValue;
                        }
                        data >>= 1;
                        bitNo++;
                    }
                    wordOffset += wordSize;
                }
            }
        }
    }
}

#endif
////////////////////////////////////////////////////////////////////////////////
void ParallelCapture::Bee::UserCode()
{
    if (mEmployed)
    {
        SyncHWContextSites();

#if PARALLEL_CAPT_ALG == 1
        mCapture->read1(mSegmentNo);
#endif

#if PARALLEL_CAPT_ALG == 2
        mCapture->read2(mSegmentNo);
#endif

    }
}

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
SerialCapture::SerialCapture(const UTL::StringS& name, const UTL::PinML& pinML, const utl_HWAttr& hwAttr, Layout layout, uint32_t numWords, uint32_t numBits) :
    Capture(name, pinML, hwAttr)
{
    mLayout = layout;
    mNumWords = numWords;
    mNumBits = numBits;
    mWordSize = CEIL2N(numBits,32) / 32;
    mNumCycles = mNumBits;
    mReadFrom = 0;
    mReadWords = 0;

    for (SegmentSet::iterator it = mSegmentSet.begin(); it != mSegmentSet.end(); it++)
    {
        SegmentNo segmentNo = *it;
        Bee* bee = new Bee(segmentNo, this);

        if (bee)
        {
            for (PinMap::iterator it = mPinMap.begin(); it != mPinMap.end(); it++)
            {
                PinInfo & pinInfo = *it;

                if (pinInfo.mSegmentNo == segmentNo)
                {
                    bee->mPinMap.push_back(pinInfo);
                }
            }
            insert(segmentNo, bee);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void SerialCapture::read(UnsignedM1D& data, UnsignedM offset, uint32_t numWords)
{
    SegmentSet segmentSet;

    uint32_t wordSize = mWordSize;

    memset(mIsActiveSite, 0, sizeof(mIsActiveSite));

    numWords = min(numWords, mNumWords - (uint32_t) offset[ActiveSites.Begin().GetValue()]);

    uint32_t maxWords = 0;
    for (const_iterator it = begin(); it != end(); it++)
    {
        SegmentNo segmentNo = it->first;
        maxWords = max(maxWords, Devices::getInstance()->at(segmentNo)->getNumCycles());
        if (isSimMode()) maxWords = mNumWords*mNumCycles;
    }

    numWords = min(numWords, maxWords / mNumCycles);

    if (data.GetSize(0) < numWords * wordSize)
    {
        std::stringstream txt;
        txt << "ReadCapture" << " \"" << mName
                << "\" " << "requires " << numWords * wordSize
                << "words. Supplied size of data array is "
                << data.GetSize() << "words";
        UTL_ReportError(UTL_ERR_INTERNAL, txt.str().c_str());
    }

    for (const_iterator it = begin(); it != end(); it++)
    {
        SegmentNo segmentNo = it->first;
        Bee* bee = reinterpret_cast<Bee*>(it->second);
        bee->mEmployed = false;
    }

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SiteNo siteNo = (SiteNo) (*it);
        mIsActiveSite[siteNo] = 1;

        segmentSet.insert(mSiteToSegments[siteNo].begin(), mSiteToSegments[siteNo].end());

        mReadFrom  = mSiteToOffset[siteNo] = offset[siteNo];
        mReadWords = mSiteToNumWords[siteNo] = numWords;

        uint32_t* startPtr;
        uint32_t* endPtr;    // unused variable;

        data[(SITE) siteNo].GetPointers(startPtr, endPtr);

        memset(startPtr, 0, (numWords * wordSize) * sizeof(uint32_t)); // QQQ may be it is already initialized by by data.Resize
        mData[siteNo] = startPtr;
    }

    for (SegmentSet::const_iterator it = segmentSet.begin(); it != segmentSet.end(); it++)
    {
        SegmentNo segmentNo = *it;
        Bee* bee = reinterpret_cast<Bee*>(operator[](segmentNo));
        bee->mEmployed = true;
        bee->UpdateCacheSites();
    }

    flags.set(USE_MULTI_THREADING);
    if (segmentSet.size() < 2 || options.isReset(USE_MULTI_THREADING)) flags.reset(USE_MULTI_THREADING);

    doJob();
}

////////////////////////////////////////////////////////////////////////////////
SerialCapture::Bee::Bee(SegmentNo segmentNo, SerialCapture* capture) :
    SegmentBee()
{
    mSegmentNo = segmentNo;
    mCapture = capture;
    mEmployed = false;
}

////////////////////////////////////////////////////////////////////////////////
#if SERIAL_CAPT_ALG == 1
void SerialCapture::read1(uint32_t segmentNo)
{
    Bee* bee = reinterpret_cast<Bee*>(operator[](segmentNo));
    if (bee->mEmployed)
    {
        Device* device = Devices::getInstance()->at(segmentNo);

        uint32_t numPins = bee->mPinMap.size();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const PinInfo& pinInfo = bee->mPinMap[pinNo];
            SiteNo siteNo = pinInfo.mSiteNo;

            if (mIsActiveSite[siteNo])
            {
                ParamsType2 params;

#if 1  //QQQ patch for  mWordSize == 3. Remove it with firmware update
                if (mWordSize == 3)
                {
                    Device* device = Devices::getInstance()->at(segmentNo);
                    device->mCache.resize(mSiteToNumWords[siteNo] * 4 * sizeof(uint32_t));
                    uint32_t* buffer = (uint32_t*) device->mCache.data();

                    params.mPinNo = pinInfo.mPinNo;
                    params.mBuffer = buffer;
                    params.mLayout = mLayout;
                    params.mMemOffset = mSiteToOffset[siteNo] * mNumBits * 2;
                    params.mNumWords = mSiteToNumWords[siteNo] * 4;
                    params.mNumBits = mNumBits;

                    device->read(&params);
                    for (uint32_t wordNo = 0; wordNo < mSiteToNumWords[siteNo]; wordNo++)
                    {
                        memcpy(&mData[siteNo][wordNo * 3], &buffer[wordNo * 4], 12);
                    }
                    continue;
                }
#endif
                params.mPinNo = pinInfo.mPinNo;
                params.mBuffer = mData[siteNo];
                params.mLayout = mLayout;
                params.mMemOffset = mSiteToOffset[siteNo] * mNumBits * 2;
                params.mNumWords = mSiteToNumWords[siteNo] * mWordSize;
                params.mNumBits = mNumBits;

                device->read(&params);
            }
        }
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
void SerialCapture::Bee::UserCode()
{
    if (mEmployed)
    {
        SyncHWContextSites();

#if SERIAL_CAPT_ALG == 1
        mCapture->read1(mSegmentNo);
#endif

#if SERIAL_CAPT_ALG == 2
        mCapture->read2(mSegmentNo);
#endif

#if SERIAL_CAPT_ALG == 3
        mCapture->read3(mSegmentNo);
#endif

    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
CaptMgr::CaptMgr()
{
    char* str = getenv("GX_DSPCAPT");

    options.clear();
    options.set(USE_MULTI_THREADING);

    if (str) options.reset(strtol(str, &str, 16));
    if (str) options.set(strtol(str, &str, 16));

    for (SegmentSet::iterator it = mSegmentSet.begin(); it != mSegmentSet.end(); it++)
    {
        SegmentNo segmentNo = *it;
        Devices::getInstance()->add(segmentNo);
    }
}

////////////////////////////////////////////////////////////////////////////////
CaptMgr::~CaptMgr()
{
    removeAllCaptures();
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::addParallelCapture(const UTL::PinML& pinML, const UTL::StringS& name, uint32_t numWords)
{
    Capture* capture = new ParallelCapture(name, pinML, mHwAttr, numWords);

    removeCapture(name);

    if (capture)
    {
        mCaptures[name] = capture;
    }
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::addSerialCapture(const UTL::PinML& pinML, const UTL::StringS& name, uint32_t numWords, uint32_t wordSize, WordOrientationS wordOrientation)
{

    Capture* capture = NULL;

    switch (wordOrientation)
    {
        case WORD_MSB_FIRST:
            capture = new SerialCapture(name, pinML, mHwAttr, MSBFIRST, numWords, wordSize);
            break;
        case WORD_LSB_FIRST:
            capture = new SerialCapture(name, pinML, mHwAttr, LSBFIRST, numWords, wordSize);
            break;
    }

    removeCapture(name);

    if (capture)
    {
        mCaptures[name] = capture;
    }
}

////////////////////////////////////////////////////////////////////////////////
Capture* CaptMgr::find(const StringS& name)
{
    Capture* capture = NULL;

    Captures::iterator it = mCaptures.find(name);

    if (it != mCaptures.end())
    {
        capture = it->second;
    }

    return capture;
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::removeAllCaptures()
{
    for (Captures::const_iterator it = mCaptures.begin(); it != mCaptures.end(); it++)
    {
        delete it->second;
    }
    mCaptures.clear();
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::removeCapture(const StringS& name)
{
    Captures::iterator it = mCaptures.find(name);
    if (it != mCaptures.end())
    {
        delete it->second;
        mCaptures.erase(it);

    }
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::readCapture(const UTL::StringS& name, UTL::UnsignedM1D& data, UnsignedM offset, UnsignedS numWords)
{
    Capture* capture = find(name);

    if (capture)
    {
        uint32_t wordCount = capture->mNumWords;

        if (numWords != UTL_VOID)
        {
            wordCount = numWords;
        }

        if (offset == UTL_VOID) capture->read(data, 0, wordCount);
        else capture->read(data, offset, wordCount);
    }
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::waitForCapture(const StringS& name, BoolM& timeout)
{
    Capture* capture = find(name);

#if 1
    if (capture)
    {
        map<SegmentNo, uint32_t> timeOutCache;
        Devices* device = Devices::getInstance();

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SiteNo siteNo = (SiteNo) (*it);
            SegmentSet& segmentSet = capture->mSiteToSegments[siteNo];
            SegmentNo segmentNo = *segmentSet.begin();

            if (timeOutCache.find(segmentNo) == timeOutCache.end())
            {
                timeOutCache[segmentNo] = !device->at(segmentNo)->wait(2e6);
            }

            timeout[siteNo] = timeOutCache[segmentNo];
        }
    }
#endif
#if 0
#else //QQQ Looks like that way is much faster
    if (capture)
    {
        map<SegmentNo, uint32_t> numCyclesCache;
        Devices* device = Devices::getInstance();

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SiteNo siteNo = (SiteNo) (*it);
            SegmentSet& segmentSet = capture->mSiteToSegments[siteNo];
            SegmentNo segmentNo = *segmentSet.begin();
            uint32_t numCycles = numCyclesCache[segmentNo];

            if (!numCycles)
            {
                numCycles = device->at(segmentNo)->getNumCycles();
                numCyclesCache[segmentNo] = numCycles;
            }

            timeout[siteNo] = capture->mNumWords > (numCycles / capture->mNumCycles);
        }
    }
#endif
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::getNumWords(const StringS& name, UnsignedM& numWords)
{
    Capture* capture = find(name);

    if (capture)
    {
        map<SegmentNo, uint32_t> numCyclesCache;
        Devices* device = Devices::getInstance();

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SiteNo siteNo = (SiteNo) (*it);
            SegmentSet& segmentSet = capture->mSiteToSegments[siteNo];
            SegmentNo segmentNo = *segmentSet.begin();
            uint32_t numCycles = numCyclesCache[segmentNo];

            if (!numCycles)
            {
                numCycles = device->at(segmentNo)->getNumCycles();
                numCyclesCache[segmentNo] = numCycles;
            }
            numWords[siteNo] = numCycles / capture->mNumCycles;
            if (isSimMode()) numWords[siteNo] = capture->mNumWords;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void CaptMgr::startCapture(const std::vector<UTL::StringS>& names)
{
    uint32_t maxCycles = 0;
    SegmentSet segmentSet;
    Devices* device = Devices::getInstance();

    for (uint32_t nameNo = 0; nameNo < names.size(); nameNo++)
    {
        Capture* capture = find(names[nameNo]);
        if (capture)
        {
            maxCycles = max(maxCycles, capture->mNumWords * capture->mNumCycles);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SiteNo siteNo = (SiteNo) (*it);
                SegmentSet& siteToSegmentSet = capture->mSiteToSegments[siteNo];
                segmentSet.insert(siteToSegmentSet.begin(), siteToSegmentSet.end());
            }
        }
    }

    for (SegmentSet::const_iterator it = segmentSet.begin(); it != segmentSet.end(); ++it)
    {
        SegmentNo segmentNo = (*it);
        device->at(segmentNo)->start(maxCycles);
    }
}

}
