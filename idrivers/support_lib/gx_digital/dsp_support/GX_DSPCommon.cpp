#include "GX_DSPCommon.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/ResourceManager.h"
#include <iostream>
#include <algorithm>

#include "dev/UTLPatSetupSupport.h"       // for UTLDigitalSetupSupport
#include <config/phx_gx1/GX1Globals.h>
////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace std;

////////////////////////////////////////////////////////////////////////////////
namespace GX_DSP
{

////////////////////////////////////////////////////////////////////////////////
BitSet::BitSet(uint32_t bits)
{
    clear();
    set(bits);
}
////////////////////////////////////////////////////////////////////////////////
BitSet::~BitSet()
{
}

////////////////////////////////////////////////////////////////////////////////
void BitSet::reset(uint32_t bits)
{
    mSet &= ~bits;
}

////////////////////////////////////////////////////////////////////////////////
void BitSet::set(uint32_t bits)
{
    mSet |= bits;
}

////////////////////////////////////////////////////////////////////////////////
void BitSet::clear()
{
    mSet = 0;
}

////////////////////////////////////////////////////////////////////////////////
bool BitSet::isSet(uint32_t bits)
{
    return (mSet & bits) == bits;
}

////////////////////////////////////////////////////////////////////////////////
bool BitSet::isReset(uint32_t bits)
{
    return !isSet(bits);
}


////////////////////////////////////////////////////////////////////////////////
//RegisterBus from segmentNo
////////////////////////////////////////////////////////////////////////////////
LTXC::Core::RegisterBus* findRegisterBus(SegmentNo segmentNo)
{
    LTXC::Core::RegisterBus* registerBus = NULL;
    LTXC::Core::ResourceManager::SegmentGroups::const_iterator it =
            LTXC::Core::ResourceManager::Reference().getSegmentGroups().find(segmentNo);

    if (it != LTXC::Core::ResourceManager::Reference().getSegmentGroups().end())
    {
        registerBus = it->second.first;
    }
    return registerBus;
}

////////////////////////////////////////////////////////////////////////////////
//Segment No from RegisterBus;
////////////////////////////////////////////////////////////////////////////////
SegmentNo getSegmentNo(const LTXC::Core::RegisterBus* registerBus)
{
    return (SegmentNo) registerBus->getUid();
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
SegmentBee::SegmentBee() :
    _sites(Core::HWContext::getCurrentThreadHWContext().getSites())
{
    // Intentionally left blank
}

////////////////////////////////////////////////////////////////////////////////
void SegmentBee::UpdateCacheSites()
{
    _sites = Core::HWContext::getCurrentThreadHWContext().getSites();
}

////////////////////////////////////////////////////////////////////////////////
void SegmentBee::SyncHWContextSites()
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    if (_sites != hwc.getSites())
        Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
SegmentBeeHive::SegmentBeeHive()
{
    flags.clear();
    flags.set(USE_MULTI_THREADING);
    mTimeOut = 5000000;
}

////////////////////////////////////////////////////////////////////////////////
void SegmentBeeHive::doJob()
{
    SegmentBee* bee = NULL;

    if (flags.isSet(USE_MULTI_THREADING))
    {
        mTimeOut = max((long long) 10000000, (long long) 500000 * size()); // 0.5 second per thread
        FutureData::ThreadPool::Reserve(size());

        for (const_iterator it = begin(); it != end(); ++it)
        {
            bee = it->second;
            bee->reinitialize();
            bee->triggerExecution();
        }

        for (const_iterator it = begin(); it != end(); ++it)
        {
            bee = it->second;
            bee->waitForDone(mTimeOut);
        }

        for (const_iterator it = begin(); it != end(); ++it)
        {
            bee = it->second;

            if (bee->hasException())
            {
                BaseException* except = bee->getBaseException();
                const std::string& str = bee->getStdExceptionString();

                if (except) handleExcepton(except);
                else if (!str.empty()) handleExcepton(str);
                else handleExcepton(0);

                it = end();
            }
            else if (!bee->isDone())
            {
                handleTimeout(it->first);
            }
        }
    }
    else
    {
        for (const_iterator it = begin(); it != end(); it++)
        {
            bee = it->second;
            bee->UserCode();
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void SegmentBeeHive::handleExcepton(BaseException* except)
{
    if (except)
        UTL_ReportError(UTL_ERR_INTERNAL, except -> what());
    else
        UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in LoadSend/ReadCapture");
}

////////////////////////////////////////////////////////////////////////////////
void SegmentBeeHive::handleExcepton(const std::string& str)
{
    UTL_ReportError(UTL_ERR_INTERNAL, str.c_str());
}

////////////////////////////////////////////////////////////////////////////////
void SegmentBeeHive::handleTimeout(SegmentNo segmentNo)
{
    stringstream s;
    s << "Timeout while LoadSend/ReadCapture. Segment id =" << segmentNo;
    UTL_ReportError(UTL_ERR_INTERNAL, s.str().c_str());
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
PinInfo::PinInfo() :
        mSiteNo((SiteNo) 0),
        mBitNo(0),
        mSegmentNo(0),
        mPinNo(0)
{
}

////////////////////////////////////////////////////////////////////////////////
void PinMap::push_back(const PinInfo& pinInfo)
{
    mSiteSet.insert(pinInfo.mSiteNo);
    mSegmentSet.insert(pinInfo.mSegmentNo);
    mSiteToSegmentSet[pinInfo.mSiteNo].insert(pinInfo.mSegmentNo);
    std::vector<PinInfo>::push_back(pinInfo);
}

////////////////////////////////////////////////////////////////////////////////
void PinMap::add(const PinML& pinML, const utl_HWAttr& hwAttr)
{
    clear();
    set<StringS> resourceNames;
    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

    iPins.SetFilter(hwAttr);

    PinInfo pinInfo;

    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter)
    {
        pinInfo.mSiteNo = siteIter.GetValue();

        for (pinInfo.mBitNo = 0; pinInfo.mBitNo < numPins; pinInfo.mBitNo++)
        {
            const utl_PinSRec& pinSrec = iPins.GetPinRec(pinInfo.mSiteNo, numPins - pinInfo.mBitNo - 1);

            if (hwAttr.Contains(pinSrec.GetHardwareType()))
            {
                StringS resourceName = pinSrec.GetResourceName();
                if (resourceNames.find(resourceName) == resourceNames.end()) //process only one instance of shared pin
                {
                    resourceNames.insert(resourceName);
                    const RegisterBus* registerBus = &pinSrec.GetTesterBusResourceItem().getRegisterBus();

                    pinInfo.mSegmentNo = getSegmentNo(registerBus);
                    pinInfo.mPinNo = (SegmentNo) pinSrec.GetBoardChannel() % 64;
                    push_back(pinInfo);
                }
            }
        }
    }
    mNumBits = numPins;
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
utl_HWAttr Namespace::mHwAttr;

////////////////////////////////////////////////////////////////////////////////
Namespace::Namespace()
{
    PatternSetup patternSetup = RunTime.GetActivePatternSetup();
    mName = (string) patternSetup.GetNamespace();

    int patternSetupId = patternSetup.GetIdentifier();
    UTLDigitalSetupSupport dsSupport(patternSetupId);
    UTLDigitalSliceIter sliceIter = dsSupport.GetDigitalSliceIter();

    if (mHwAttr.GetNumHWTypes() == 0)
    {
        mHwAttr.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1));
        mHwAttr.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_GX1_256));
        mHwAttr.DisableInvalidPins();
    }

    for (sliceIter.Begin(); !sliceIter.End(); ++sliceIter)
    {
        string domainName = (string) (*sliceIter).GetDomainName();
        SliceNo sliceNo = (*sliceIter).GetSliceIndex();
        DomainNo domainNo = (*sliceIter).GetDomainIndex();

        PinML pinML = dsSupport.GetPins(*sliceIter);
        utl_IPinML iPins = UTL_GetInternalPinML(pinML);
        uint32_t numPins = pinML.GetNumPins();
        iPins.SetFilter(mHwAttr);

        mDomainNoToDomainName[domainNo] = domainName;
        mDomainToSlices[domainNo].insert(sliceNo);
        mSliceToDomain[sliceNo] = domainNo;

        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter)
        {
            SiteNo siteNo = siteIter.GetValue();

            for (uint32_t bitNo = 0; bitNo < numPins; bitNo++)
            {
                const utl_PinSRec& pinSrec = iPins.GetPinRec(siteNo, bitNo);

                if (mHwAttr.Contains(pinSrec.GetHardwareType()))
                {
                    const RegisterBus* registerBus = &pinSrec.GetTesterBusResourceItem().getRegisterBus();

                    SegmentNo segmentNo = getSegmentNo(registerBus);
                    if (mSegmentSet.find(segmentNo) == mSegmentSet.end())
                    {
                        mSegmentSet.insert(segmentNo);
                        mSliceToSegments[sliceNo].insert(segmentNo);
                        mSegmentToSlice[segmentNo] = sliceNo;
                        mSegmentToDomain[segmentNo] = domainNo;
                        mDomainToSegments[domainNo].insert(segmentNo);
                    }
                }
            }
        }
    }
}


////////////////////////////////////////////////////////////////////////////////
}///////////////////////////////////////////////////////////////////////////////

