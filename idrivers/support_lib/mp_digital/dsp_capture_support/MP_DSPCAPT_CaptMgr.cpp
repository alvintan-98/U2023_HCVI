#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <string.h>



#include "dev/UTL_ModelSupport.h" // for UTLTestProgSupport

#include <config/phx_mp1/MP1Globals.h>
#include <XDB/Phoenix/derived/registers/PHX_MP1.h>

#include "MP_DSPCAPT_CaptMgr.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace XDB;
using namespace PHX_MP1;
using namespace SEG1;
using namespace Cosmos;
using namespace std;


#define ENABLE_THREADS 0
const char* const HWTYPE(UTL_PHX_HWTYPE_MP1);

namespace MP_DSPCAPT
{
    static const size_t bits_per_int = 32;

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: CaptMgr
    /////////////////////////////////////////////////////////////////////////////////////////   

    // Class constructor.
    CaptMgrList::CaptMgrList():
                 instanceList()
    {
    }

    // Class destructor.
    CaptMgrList::~CaptMgrList()
    {
        for (std::map<int, CaptMgr*>::iterator it = instanceList.begin(); it != instanceList.end(); ++it)
        {
            delete it->second;
        }

        instanceList.clear();
    }

    CaptMgr* CaptMgrList::GetInstance()
    {
        int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();   

        if (instanceList.count(namespaceID) <=0)
        {
            instanceList[namespaceID] = new CaptMgr();
        }

        return instanceList[namespaceID];
    }

    /////////////////////////////////////////////////////////////////////////////////////////
    // Class: CaptMgrImpl
    /////////////////////////////////////////////////////////////////////////////////////////

    // Class constructor.
    CaptMgr::CaptMgr(CaptureType type):
                    capType(type),
                    hwAttr(),
                    captureReaderMap()
    {
        hwAttr.Add(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(HWTYPE));
        hwAttr.DisableInvalidPins();
    }

    // Class destructor.
    CaptMgr::~CaptMgr()
    {
        RemoveAllCaptures();
    }

    const size_t num_mp_channels = 84;

    uint32_t board_channel_to_mem_channel[num_mp_channels] =
    {
       0,  1,  2,  3,  4,  5,  6,  7,  8,  8,  9,  9, //  0 - 11
      10, 11, 12, 13, 14, 15, 16, 17, 18, 18, 19, 19, // 12 - 23
      20, 21, 22, 23, 24, 25, 26, 27, 28, 28, 29, 29, // 24 - 35
      30, 31, 32, 33, 34, 35, 36, 37, 38, 38, 39, 39, // 36 - 47
      40, 41, 42, 43, 44, 45, 46, 47, 48, 48, 49, 49, // 48 - 59
      50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 60, // 60 - 71
      61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 71  // 72 - 83
    };

    // CaptMgr::AddCapture
    void CaptMgr::AddCapture(const StringS name,
    		                     const PinML& pins,
    		                     size_t numWords)
    {

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        size_t numPins = pins.GetNumPins();

        iPins.SetFilter(GetHwAttr());

        ChannelDescriptorVector channelDescriptorVector;
        ChannelDescriptor descriptor;
        SegmentSet segmentSet;
        SiteSet siteSet;
        SegmentToSiteSetMap segmentToSiteSetMap;
        SegmentToNumChannelsMap segmentToNumChannelsMap;

        CaptureInfo captureInfo(capType, numWords);

        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
        {
            descriptor.siteNo = siteIter.GetValue();

            for (int pinIndex = 0; pinIndex < numPins; pinIndex++)
            {
                const utl_PinSRec pinSrec = iPins.GetFilteredPinRec(descriptor.siteNo, pinIndex);

                if (pinSrec.Valid())
                {
                    RegisterBus& registerBus = pinSrec.GetTesterBusResourceItem().getRegisterBus();
                    descriptor.segmentNo = GetSegmentNo(&registerBus);
                    descriptor.memChannelNo = board_channel_to_mem_channel[pinSrec.GetBoardChannel()];  // Map Board Channel Number to MemChannelNo
                    descriptor.pinIndexNo = pinIndex;
                    descriptor.bitIndex = (numPins - 1 - descriptor.pinIndexNo);
                    descriptor.wordIndex = (descriptor.bitIndex) / bits_per_int;

                    channelDescriptorVector.push_back(descriptor);

                    segmentSet.insert(descriptor.segmentNo);
                    siteSet.insert(descriptor.siteNo);
                    segmentToSiteSetMap[descriptor.segmentNo].insert(descriptor.siteNo);

                    if (segmentToNumChannelsMap.count(descriptor.segmentNo) <= 0) {                   
                        segmentToNumChannelsMap[descriptor.segmentNo]=0;
                    }

                    segmentToNumChannelsMap[descriptor.segmentNo]++;
                }
            }
        }

        captureInfo.SetPins(pins);
        captureInfo.SetChannelDescriptorVector(channelDescriptorVector);
        captureInfo.SetSegmentSet(segmentSet);
        captureInfo.SetSiteSet(siteSet);
        captureInfo.SetSegmentToSiteSetMap(segmentToSiteSetMap);
        captureInfo.SetSegmentToNumChannelsMap(segmentToNumChannelsMap);

        AddCapture(name, captureInfo, numWords);
    }

    // CaptMgr::AddCapture
    void CaptMgr::AddCapture(const StringS name,
    		       	             CaptureInfo& captureInfo,
    		       	             size_t numWords)
    {
        RemoveCapture(name); 

        CaptureReader* captureReader = NULL;

        switch(capType) {
        case PARALLEL:
        	captureReader = new ParallelCaptureReader(captureInfo);
        	break;
        }

        if (captureReader)
        {
            captureReader->SetName(name);
            captureReaderMap[name] = captureReader;
        }
    }

    // CaptMgr::Find
    CaptureReader* CaptMgr::Find(const StringS name)
    {
        CaptureReader* captureReader = NULL;
        CaptureReaderMap::const_iterator it = captureReaderMap.find(name);

        if (it != captureReaderMap.end())
            captureReader = it->second;

        return captureReader;
    }

    // CaptMgr::cFind
    const CaptureReader* CaptMgr::cFind(const StringS name) const
    {
        const CaptureReader* captureReader = NULL;
        CaptureReaderMap::const_iterator it = captureReaderMap.find(name);

        if (it != captureReaderMap.end())
            captureReader = it->second;

        return captureReader;
    }

    // CaptMgr::RemoveAllCaptures
    void CaptMgr::RemoveAllCaptures()
    {
        for (CaptureReaderMap::iterator it = captureReaderMap.begin(); it != captureReaderMap.end(); ++it)
        {
            delete it->second;
        }
        captureReaderMap.clear();
    }

    // CaptMgr::RemoveCapture
    void CaptMgr::RemoveCapture(const StringS name)
    {
        CaptureReader* captureReader = Find(name);

        if (captureReader)
        {
            delete captureReader;
            captureReaderMap.erase(name);
        }
    }

    // CaptMgr::StartCapture
    void CaptMgr::StartCapture(const StringSVector& names)
    {
        for (StringSVector::const_iterator name_iter(names.begin()), name_etr(names.end()); name_iter != name_etr; ++name_iter)
        {
            CaptureReader* captureReader = Find(*name_iter);

            if (captureReader)
                captureReader->Start();
        }
    }

    // CaptMgr::ReadCapture
    void CaptMgr::ReadCapture(const StringS name,  UTL::UnsignedM1D& resultData)
    {

        CaptureReader* captureReader = Find(name);

        if (captureReader)
	    captureReader->Read(resultData);
    }

    // CaptMgr::ReadCaptureWordCount
    void CaptMgr::ReadCaptureWordCount(const StringS name, UnsignedM& wordCount) const
    {
        wordCount = 0;

        const CaptureReader* captureReader = cFind(name);
        if (captureReader)
	   captureReader->ReadCaptureWordCount(wordCount);
    }

    // CaptMgr::WaitForCapture
    void CaptMgr::WaitForCapture(const StringS name, BoolM& isTimeOut) const
    {
        isTimeOut = true;

        const CaptureReader* captureReader = cFind(name);

        if (captureReader)
        {
            captureReader->WaitForCapture(isTimeOut);
        }
    }

    // CaptMgr::Dump
    void CaptMgr::Dump() const
    {
        dprintf("CaptMgrImpl %u CaptureReaders\n", captureReaderMap.size());
        dprintf("{\n");

        for (CaptureReaderMap::const_iterator it = captureReaderMap.begin(); it != captureReaderMap.end(); ++it)
        {
            CaptureReader* captureReader = it->second;
            if (captureReader)
            {
                captureReader->Dump();
            }
            else
            {
                dprintf("%s not exist\n", ((string)it->first).c_str());
            }
        }

        dprintf("}\n");
    }

    // CaptMgr::GetHwAttr
    utl_HWAttr& CaptMgr::GetHwAttr()
    {
        return hwAttr;
    }
}
