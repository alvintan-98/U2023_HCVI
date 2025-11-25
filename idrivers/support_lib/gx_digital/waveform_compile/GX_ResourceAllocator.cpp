// ***************************************************************************** 
// GX_ResourceAllocator.cpp

#include "GX_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "UTLDigitalSupport.h"
#include "GXModesCache.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "phx_global_digital.h"
#include <stdexcept>
#include "Profiler/Region_Timer.hxx"


using namespace GX;
using namespace UTL;
using namespace std;
using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1::STG;

static unsigned int UTL_NULL_ID = UTLBaseWrapper::InvalidID;

// ***************************************************************************** 
static int GX_GetLargestPgid(const PinML &pins) {
    int ret = -1;
    if (pins.Valid()) {
        utl_IPinML ip = UTL_GetInternalPinML(pins);
        // Only look at MP pins.
        ip.SetFilter(WFCompilerManager::GetHardwareTypes());
        for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1)
            if ((*it1).GetPgid() > ret)
                ret = (*it1).GetPgid();
    }
    return ret;
}

static const char *GetIndent(int indent)
{
    static std::string IBuff;
    static int last_term = -1;
    if (IBuff.empty())
        IBuff.resize(1024, ' ');
    if (last_term >= 0)
        IBuff[last_term] = ' ';
    last_term = indent * 4;
    IBuff[last_term] = '\0';
    return IBuff.c_str();
}

// ***************************************************************************** 

static bool gx_CheckForChange(const std::set<unsigned int> &newids, const std::set<unsigned int> &orig, std::vector<unsigned int> &additions, std::vector<unsigned int> &deletions)
{
    std::set<unsigned int>::const_iterator itn = newids.begin();
    unsigned int idn = (newids.size() > 0) ? *itn : UTL_NULL_ID;
    std::set<unsigned int>::const_iterator ito = orig.begin();
    unsigned int ido = (orig.size() > 0) ? *ito : UTL_NULL_ID;
    bool donen = (newids.size() > 0) ? false : true; 
    bool doneo = (orig.size() > 0) ? false : true;
    bool changed = false;
    while((donen == false) || (doneo == false)) {
        if (idn < ido) {		// additional id
            additions.push_back(idn);
            changed = true;
            ++itn;
            if (itn != newids.end())
                idn = *itn;
            else {
                donen = true;
                idn = UTL_NULL_ID;	// make it large so it is never lower than orig
            }
        }
        else if (ido < idn) {		// id that is no longer being used
            deletions.push_back(ido);
            changed = true;
            ++ito;
            if (ito != orig.end())
                ido = *ito;
            else {
                doneo = true;
                ido = UTL_NULL_ID;	// make it large so it is never lower than newids
            }
        }
        else {				// nothing changed
           if (donen == false) {
                ++itn;
                if (itn != newids.end())
                    idn = *itn;
                else {
                    donen = true;
                    idn = UTL_NULL_ID;	// make it large so it is never lower than orig
                }
            }
            if (doneo == false) {
                ++ito;
                if (ito != orig.end())
                    ido = *ito;
                else {
                    doneo = true;
                    ido = UTL_NULL_ID;	// make it large so it is never lower than newids
                }
            }
        }
    }
    return changed;
}

// ***************************************************************************** 
// ResAllocatorManager class

static ResAllocatorManager *GX_RAManagerPtr = NULL;

static long double GX_LSBtoMinPeriod = 512.0;			// 9 bits of period divide
static long double GX_LSBtoMaxPeriod = 8192000.0;		// 80uS specification for max: 80us / (5ns / 512))
static long double GX_DefaultMarkerLSB = 5.0e-9 / GX_LSBtoMinPeriod;

long double ResAllocatorManager::MarkerLSB = GX_DefaultMarkerLSB;
long double ResAllocatorManager::MarkerMulti = (1.0 / GX_DefaultMarkerLSB);
long double ResAllocatorManager::HalfMarkerLSB = (GX_DefaultMarkerLSB / 2.0);
long double ResAllocatorManager::MinPeriod = GX_DefaultMarkerLSB * GX_LSBtoMinPeriod;
long double ResAllocatorManager::MaxPeriod = GX_DefaultMarkerLSB * GX_LSBtoMaxPeriod;
int ResAllocatorManager::CurrentSSId = -1;
std::vector<int> ResAllocatorManager::SSId2Index;
std::vector<int> ResAllocatorManager::SSIdStack;
std::vector<std::vector<ResAllocatorManager::SSContents> > ResAllocatorManager::SSContent;
std::vector<std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> > > ResAllocatorManager::SSDmaInfo;
std::vector<std::vector<Core::Resource> > ResAllocatorManager::AllGXBySlot;
std::vector<LTXC::Core::Resource> ResAllocatorManager::AllGXByPatSetup;
std::map<int, LTXC::Core::Resource> ResAllocatorManager::AllGXByUid;
std::vector<int> ResAllocatorManager::PatSetupBySection;
std::map<int, ResAllocatorManager::SLContents> ResAllocatorManager::SpeedLicenseInfo;
int ResAllocatorManager::num100Mkeys = 0;


ResAllocatorManager::
ResAllocatorManager() : ResAllocs(), PgidToSignalIdVector(), SignalCount(0), RemovedIds() 
{
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    UpdatePgidToSignalId();
    AllGXByUid.clear();

    // get all the gx resources so we can create and segUid to segmentId lookup
    std::map<int, int> segUidToSegmentId;
    Core::Resource allGXres(UTL_PHX_BOARD_NAME_GX1);
    allGXres |= Core::Resource(UTL_PHX_BOARD_NAME_GX1_256);
    allGXres |= Core::Resource(UTL_PHX_BOARD_NAME_GX1_SPEARLET);
    int segId = 0;
    int slot = 0;
    for (Core::SegmentRsrcIter segItr(allGXres); !segItr.atEnd(); ++segItr) {
	int uid = (*segItr).currRegisterBus() -> getUid();
        int rsrcSlot = segItr.getSlotId();
	if (rsrcSlot != slot) {
	    segId = 1;
	    slot = rsrcSlot;
	}
	segUidToSegmentId[uid] = segId++;
    }
    
    // get the resources for the instance (program)
    std::vector<std::map<int, Core::Resource> > res_cache;
    utl_HWAttr hwTypes = WFCompilerManager::GetHardwareTypes();
    Core::Resource all_res = hwTypes.getTesterBusResource();
    AllGXByPatSetup.resize(1);
    AllGXByPatSetup[0] = all_res;
    for (Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr) {
        int slot = segItr.getSlotId();
        int uid = segItr.getRegisterBus().getUid();
        if (slot >= res_cache.size())
            res_cache.resize(slot + 1);
        res_cache[slot][uid] = *segItr;
        AllGXByUid[uid] = *segItr;
    }
    std::map<int, Core::Resource>::iterator it1;
    AllGXBySlot.clear();
    if (res_cache.size() > 0) {
        AllGXBySlot.resize(res_cache.size());
        for (int slot = 0; slot < res_cache.size(); slot++) {
            if (res_cache[slot].size() > 0) {
                AllGXBySlot[slot].resize(4);		// 1 for board, 3 for segments
                for (it1 = res_cache[slot].begin(); it1 != res_cache[slot].end(); ++it1) {
		    int seg = segUidToSegmentId[it1->first];
		    AllGXBySlot[slot][seg] = (*it1).second;
		    AllGXBySlot[slot][0] |= (*it1).second;
                }
            }
        }
    }
}

ResAllocatorManager::
~ResAllocatorManager()
{
    for (int ii = 0; ii < ResAllocs.size(); ii++)
        if (ResAllocs[ii] != NULL)
            delete ResAllocs[ii];
    ResAllocs.clear();
}

// return the number of ResourceAllocators
int ResAllocatorManager::
GetNumResourceAllocators() const
{
    return ResAllocs.size();
}

// create as needed. Id is Pattern Namespace id.  
ResAllocator *ResAllocatorManager::
GetResourceAllocator(unsigned int id, bool create)
{
    if (create) {
        if (id >= ResAllocs.size())
            ResAllocs.resize(id + 1, NULL);
        if (ResAllocs[id] == NULL)
            ResAllocs[id] = new ResAllocator(id);
        return ResAllocs[id];
    }
    if (id < ResAllocs.size())
        return ResAllocs[id];
    return NULL;
}

void ResAllocatorManager::
UpdatePgidToSignalId()
{
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    std::vector<int> new_pins;
    std::vector<int> new_ids;
    int ii;
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    if (allPins.Valid()) {
        int maxPin = GX_GetLargestPgid(allPins);
        new_ids.resize (maxPin + 1, -1);
        // get all IPinML resources
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(WFCompilerManager::GetHardwareTypes());
        for (utl_IPinMLIter it = iPins.Begin(NO_SITES); !it.End(); ++it) {
            int pin = (*it).GetPgid();
            if ((pin >= 0) && (pin < PgidToSignalIdVector.size()) && (PgidToSignalIdVector[pin] >= 0)) {
                if (pin < new_ids.size())
                    new_ids[pin] = PgidToSignalIdVector[pin];
                else
                    RemovedIds.push_back(PgidToSignalIdVector[pin]);
                PgidToSignalIdVector[pin] = -1;
            }
            else
                new_pins.push_back(pin);
        }
        for (ii = 0; ii < PgidToSignalIdVector.size(); ii++) 
            if (PgidToSignalIdVector[ii] >= 0)
                RemovedIds.push_back(PgidToSignalIdVector[ii]);
        PgidToSignalIdVector.clear();
        for (ii = 0; ii < new_pins.size(); ii++) {
            if (RemovedIds.size() > 0) {
                new_ids[new_pins[ii]] = RemovedIds.back();
                RemovedIds.pop_back();
            }
            else
                 new_ids[new_pins[ii]] = SignalCount++; 
        }
        PgidToSignalIdVector = new_ids;
    }
}

const std::vector<int> & ResAllocatorManager::
GetPgidToSignalIdVector() const
{
    return PgidToSignalIdVector;
}

void ResAllocatorManager::
RemoveResourceAllocator(unsigned int id)
{
    if (id < ResAllocs.size())
        ResAllocs[id] = NULL;
}

// singleton access  
ResAllocatorManager *ResAllocatorManager::
instance()
{
    if (GX_RAManagerPtr == NULL)
        GX_RAManagerPtr = new ResAllocatorManager();
    return GX_RAManagerPtr;
}

// ---------------------------------------------------------------------------

void ResAllocatorManager::
UpdateMasterClock(const long double &xratio)
{
    long double ratio = ((xratio >= 0.999999999999999999999999999L) && (xratio <= 1.02041L)) ? xratio : 1.0L;
    MarkerLSB = GX_DefaultMarkerLSB * ratio;
    MarkerMulti = 1.0 / MarkerLSB;
    HalfMarkerLSB = MarkerLSB / 2.0;
    MinPeriod = MarkerLSB * GX_LSBtoMinPeriod;
    MaxPeriod = MarkerLSB * GX_LSBtoMaxPeriod;
}


void ResAllocatorManager::
ResetSpeedLicense(int PatSetupId)
{

    if (PatSetupId < 0) {
        SpeedLicenseInfo.clear();
    }
    else {
		// This loop looks ugly but the map index contains a combination of the PatSetupId and
		// the slice information so I cannot do a direct find. I need to clear all records
		// for this PatSetupId. I cannot erase an element in the middle of an iterator loop
		// or the iterator gets lost and valgrind complains. So I am doing iterative searches
		// until no matches are found. If you have a better way of doing this then good luck
		// testing it. The license software does not fit will with our unit test structure.
        bool found = true;
        while(found) {
            found = false;
            for (auto it1 = SpeedLicenseInfo.begin(); it1 != SpeedLicenseInfo.end(); ++it1) {
                if (it1 -> second.PatSetupId == PatSetupId) {
                    SpeedLicenseInfo.erase(it1);
                    found = true;
                    break;
                }
            }
        }
    }
}

#define PSMask 		0xFFF
#define PSShift		0
#define SLMask		0xFF
#define SLShift 	12
#define NSMask		0x7FF
#define NSShift 	20
#define PSKeyMask	0xFFFFF

int ResAllocatorManager::
EncodeLicenseData(int PatSetupId, int SliceIndex, int NumSegs)
{
    return ((PatSetupId & PSMask) << PSShift) | ((SliceIndex & SLMask) << SLShift) | ((NumSegs & NSMask) << NSShift);
}

void ResAllocatorManager::
ReportSpeedLicenseInfo(int encoded_val, double period)
{
    int setup_id = (encoded_val >> PSShift) & PSMask;
    int nsegs = (encoded_val >> NSShift) & NSMask;
    int key = encoded_val & PSKeyMask;

    SLContents &rec = SpeedLicenseInfo[key];    
    rec.PatSetupId = setup_id;
    rec.Num100MhzKeys = ((period+1E-12) > 2E-8) ? 0 : (1E-8/(period+1E-12)) +1;
    rec.NumSegs = nsegs;
    rec.MinPeriod = period;

#if 0
    int numKeys = SpeedLicenseInfo.size();
    std::cout << "ReportSpeeLicense : numKeys = " << numKeys << std::endl;
    for (auto it1 = SpeedLicenseInfo.begin(); it1 != SpeedLicenseInfo.end(); ++it1) {
        std::cout <<"  SpeedLicenseInfo[" << it1->first << "] = PS (" << it1 -> second.PatSetupId << "), NumSegs(" << it1->second.NumSegs << "), NumKeys(" << it1->second.Num100MhzKeys << "), Period(" <<  it1->second.MinPeriod << ")" << std::endl;
    }
#endif

    GlobalPhxDigital::instance() -> SetSpeedLicenseCheck(true);
}

static UTLDigitalSlice gx_GetSliceFromIndex(int encoded_val)
{
    UTLDigitalSlice ret(0, 1);		// default
    int setup_id = (encoded_val >> PSShift) & PSMask;
    int slice_index = (encoded_val >> SLShift) & SLMask;
    UTLDigitalSetupSupport dig_setup(setup_id);
    if (dig_setup.Valid()) {
        unsigned int nsid = dig_setup.GetPatternNameSpace().GetID();
        ResAllocator *RA = ResAllocatorManager::instance() -> GetResourceAllocator(nsid);
        if (RA != NULL) {
            int nslice = RA -> GetNumSlices();
            for (int ii = 0; ii < nslice; ii++) {
                ResAllocatorSlice *RAS = RA -> GetSlice(ii);
                if ((RAS != NULL) && (RAS -> GetSliceIndex() == slice_index))
                    return RAS -> GetSlice();
            }
        }
    }
    return ret;
}

bool ResAllocatorManager::
TestSpeedLicense()
{
    bool status = true;
    int num100MhzKeysRequired = 0;
    for (auto it1 = SpeedLicenseInfo.begin(); it1 != SpeedLicenseInfo.end(); ++it1) {
	num100MhzKeysRequired += (it1 -> second.Num100MhzKeys * it1 -> second.NumSegs);
    }
    if (num100MhzKeysRequired < num100Mkeys)
	// we already have checked out the required number of keys.
	return status;

    status  = UTLRuntimeSupport::TestAndCheckoutLicense("GX-F100M", num100MhzKeysRequired);
    if (status == true && (num100MhzKeysRequired > num100Mkeys))
	num100Mkeys = num100MhzKeysRequired;

    if (status == false) {			// License error
        char buff[16384];
        int index = 0;
        for (auto it1 = SpeedLicenseInfo.begin(); it1 != SpeedLicenseInfo.end(); ++it1) {
	    UTLDigitalSetupSupport dig_setup(it1 -> second.PatSetupId);
	    UTLDigitalSlice slice = gx_GetSliceFromIndex(it1 -> first);
	    char buff1[4096];
            if (index == 0)
                sprintf(buff, "Unable to execute PatternSetup %s for GX digital. This PatternSetup requires a total of %d GX-F100M license keys which are not currently available.\n", 
                        (const char *)dig_setup.GetName(), num100MhzKeysRequired);
	    if (dig_setup.GetNumDomains() > 1)
		sprintf(buff1, "The Domain %s which utilizes DataRatio %d is running at %fMHz and uses %d hardware segments, it therefore requires %d GX-F100M frequency licenses.\n",
                         (const char *)dig_setup.GetDomainName(slice), slice.GetDataRatio(), 
			1.0e-6 / it1 -> second.MinPeriod, it1 -> second.NumSegs,  it1->second.Num100MhzKeys * it1 -> second.NumSegs);
	    else
                if (slice.GetDataRatio() > 1) 
                    sprintf(buff1, "The Domain which utilizes DataRatio %d is running at %fMHz and uses %d hardware segments, it therefore requires %d GX-F100M frequency licenses.\n",
                            slice.GetDataRatio(), 1.0e-6 / it1 -> second.MinPeriod, it1 -> second.NumSegs, it1->second.Num100MhzKeys * it1 -> second.NumSegs);
                else {
                    if (SpeedLicenseInfo.size() > 1)
                        sprintf(buff1, "The PatternSetup %s is running at %fMHz and uses %d hardware segments, it therefore requires %d GX-F100M frequency licenses.\n",
                                (const char *)dig_setup.GetName(), 1.0e-6 / it1 -> second.MinPeriod, it1 -> second.NumSegs, it1->second.Num100MhzKeys * it1 -> second.NumSegs);
                    else
                        sprintf(buff1, "This PatternSetup is running at %fMHz and uses %d hardware segments, it therefore requires %d GX-F100M frequency licenses.\n",
                                1.0e-6 / it1 -> second.MinPeriod, it1 -> second.NumSegs, it1->second.Num100MhzKeys * it1 -> second.NumSegs);
                }


	    strcat(buff, buff1);
            index++;
	}
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
        status = false;
    }
    return status;
}

// ***************************************************************************** 
// For now we are only supported 64 GTS on the GX digital. If we decide to enable the
// upper bits (to 256) then this code will need some refactoring. The easiest way will
// be to used the UTLMarkerSetArray and UTLMarkerFixedSet classes that are defined
// in UTLPatSetupSupport.h.
static std::map<int64_t, int> GX_Arr2TSet;
static std::vector<int64_t> GX_TSet2TArr;
static const int GX_EmptyTSet = 64;			// Put this right at the end of 0 - 63, have the lists continue after that
static const int GX_StartTSet = (GX_EmptyTSet + 1);;	// Put this right at the end of 0 - 63, have the lists continue after that

// For submitting the list, returns the tset number
int ResAllocatorManager::
SubmitTimesets(const std::set<int> &list)
{
    int lsize = list.size();
    if (lsize > 1) {
        int64_t bits = 0;
        for (std::set<int>::const_iterator it1 = list.begin(); it1 != list.end(); ++it1)
            if ((*it1 >= 0) && (*it1 < GX_EmptyTSet))
                bits |= ((int64_t)1 << *it1);
        if (bits != 0) {
            std::map<int64_t, int>::iterator it2 = GX_Arr2TSet.find(bits);
            if (it2 == GX_Arr2TSet.end()) {
                int loc = GX_TSet2TArr.size();
                GX_TSet2TArr.push_back(bits);
                GX_Arr2TSet[bits] = loc + GX_StartTSet;
                return loc + GX_StartTSet;
            }
            return it2 -> second;
        }
    }
    else if (lsize > 0) {
        int timeset = *(list.begin());
        if ((timeset >= 0) && (timeset < GX_EmptyTSet))
            return timeset; 
    }
    return GX_EmptyTSet;
}

// Return a list of timesets based on tset number
const std::set<int> &ResAllocatorManager::
GetTimesets(int timeset)
{
    static std::set<int> timesets;
    timesets.clear();
    if ((timeset >= GX_StartTSet) && ((timeset - GX_StartTSet) < GX_TSet2TArr.size())) {
        int64_t bits = GX_TSet2TArr[timeset - GX_StartTSet];
        for (int ts = 0; ts < GX_EmptyTSet; ts++)
            if (bits & ((int64_t)1 << ts))
                timesets.insert(ts);
    }
    else if ((timeset >= 0) && (timeset < GX_EmptyTSet))
        timesets.insert(timeset);
    return timesets;
}

static const char *gx_GetParameterName(int param)
{
    switch(param) {
    case TG_MASK:	return "Marker Mask";
    case TG_PERIOD:	return "Period";
    case TG_DRV:	return "Drive Edge";
    case TG_IOE:	return "IO Edge";
    case TG_STB:	return "Strobe Edge";
    case DDSDAT0:	return "Async Clock";
    case DDSINST:	return "Async Clock";
    case TG_MODE_DRV:	return "Clock Ratio";
    case TG_PERIOD_P:	return "License Check";
    case TG_IOCK_T0:	return "CalId Update";
    default:
        break;
    }
    return "Unknown";
}

ResAllocatorManager::SSContents::SSContents(int param, int pgid, const Core::Resource &res, int timeset, const UTL::FloatM &value) : Param(param), Res(res), Timeset(timeset), Value(value), Pgid(pgid)
{
}

ResAllocatorManager::SSContents::SSContents(const ResAllocatorManager::SSContents &ot) : Param(ot.Param), Res(ot.Res), Timeset(ot.Timeset), Value(ot.Value), Pgid(ot.Pgid)
{
}

ResAllocatorManager::SSContents &ResAllocatorManager::SSContents::operator =(const ResAllocatorManager::SSContents &ot)
{
    Param = ot.Param;
    Res = ot.Res;
    Pgid = ot.Pgid;
    Timeset = ot.Timeset;
    Value = ot.Value;
    return *this;
}


static bool gx_ExecParameterCheck(int param, const utl_IPinML &pins, const double &value, int timeset, const double &min, const double &max, const char *modifier = NULL)
{
    bool status = ((value < min) || (value > max)) ? false : true;
    if (status == false) {
       char buff[4096];
       bool use_us = (value > 1e-6) ? true : false;
       if ((modifier != NULL) && (strlen(modifier) > 0))
           sprintf(buff, "WaveformTable Timing value out of range: Parameter %s %s, %fns <= %f%cs <= %fus.", gx_GetParameterName(param), modifier,
               min * 1e9, use_us ? value * 1e6 : value * 1e9, use_us ? 'u' : 'n', max * 1e6);
       else
           sprintf(buff, "WaveformTable Timing value out of range: Parameter %s, %fns <= %f%cs <= %fus.", gx_GetParameterName(param),
               min * 1e9, use_us ? value * 1e6 : value * 1e9, use_us ? 'u' : 'n', max * 1e6);
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
    }
    return status;
}

static bool gx_ExecParameterCheck(int param, const utl_IPinML &pins, const FloatM &value, int timeset, const double &min, const double &max, const char *modifier = NULL)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        return gx_ExecParameterCheck(param, pins, fvalue, timeset, min, max, modifier);
    }
    bool status = (value.AnyLess(FloatM(min)) || value.AnyGreater(FloatM(max))) ? false : true;
    if (status == false) {
       for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {		// find the first site and report the error
           double fvalue = value[*s1];
           if ((fvalue < min) || (fvalue > max))
               return gx_ExecParameterCheck(param, pins, fvalue, timeset, min, max, modifier);
       }
    }
    return status;
}

static void gx_WritePeriodTiming(Core::Register &reg, const Core::Resource &res, int lts, unsigned int ivalue)
{
    if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
        int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];
        for (int ts = 0; ts < GX_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(TG_PERIOD_P, ts);
                    reg.write(TG_PERIOD, ivalue);
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < GX_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(TG_PERIOD_P, lts);
            reg.write(TG_PERIOD, ivalue);
        }
    }
}

static void gx_WritePeriodTiming(Core::Register &reg, const Core::Resource &res, int lts, const std::vector<unsigned int> &ivalues)
{
    if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
        int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];
        for (int ts = 0; ts < GX_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(TG_PERIOD_P, ts); 	// write all pointer registers for the segment
                    for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                        reg.setResource(siteItr.getFirstResourceItem());
                        reg.write(TG_PERIOD, ivalues[(*siteItr).getSiteId()]);	// write the value for each site
                    }
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < GX_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(TG_PERIOD_P, lts);	// write all pointer registers for the segment
            for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                reg.setResource(siteItr.getFirstResourceItem());
                reg.write(TG_PERIOD, ivalues[(*siteItr).getSiteId()]);	// write the value for each site
            }
        }
    }
}

static void gx_WritePeriodTiming(Core::Register &reg, const Core::Resource &res, int lts, const FloatM &value)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int ivalue = static_cast<unsigned int>((fvalue + ResAllocatorManager::GetHalfMarkerLSB()) * ResAllocatorManager::GetMarkerMulti()) & TG_DRV_DAT;
        gx_WritePeriodTiming(reg, res, lts, ivalue);
        return;
    }
    long double HalfMarkerLSB = ResAllocatorManager::GetHalfMarkerLSB();
    long double MarkerMulti = ResAllocatorManager::GetMarkerMulti();
    int nsites;
    const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
    std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1);
    for (int ii = 0; ii < nsites; ii++)
        ivalues[sites[ii]] = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + HalfMarkerLSB) * MarkerMulti)) & TG_DRV_DAT;
    gx_WritePeriodTiming(reg, res, lts, ivalues);
}

static void gx_WritePinTiming(Core::Register &reg, const Core::Resource &res, int lts, unsigned int marker_reg, unsigned int ivalue)
{
    if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
        int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];
        for (int ts = 0; ts < GX_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE);
                    reg.write(marker_reg, ivalue);
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < GX_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
            reg.write(marker_reg, ivalue);
        }
    }
}

static void gx_WritePinTiming(Core::Register &reg, const Core::Resource &res, int lts, unsigned int marker_reg, const std::vector<unsigned int> &ivalues)
{
    if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
        int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];
        for (int ts = 0; ts < GX_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                        reg.setResource(*siteItr);
                        reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE); 	// write all pointer registers for the segment
                        reg.write(marker_reg, ivalues[(*siteItr).getSiteId()]);	// write the value for each site
                    }
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < GX_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                reg.setResource(*siteItr);
                reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);	// write all pointer registers for the segment
                reg.write(marker_reg, ivalues[(*siteItr).getSiteId()]);	// write the value for each site
            }
        }
    }
}

static bool gx_KAP_unit_test_enable = false;
static unsigned int gx_KAP_unit_test_errors = 0;

void gx_SetKAPTestEnable(bool ena)
{
    gx_KAP_unit_test_enable = ena;
}

unsigned int gx_GetKAPTestErrors(bool reset)
{
    int ret = gx_KAP_unit_test_errors;
    if (reset)
        gx_KAP_unit_test_errors = 0;
    return ret;
}

static bool gx_check_if_KAP_running(const UTLDigitalSlice &slice)
{
    UTLBurstExecSupport burst(UTLBurstExecSupport::GetActiveBurstId());
    if (burst.Valid() && (Core::TesterBus::TesterItf::isSimMode() == false)) {
        PinML pins = burst.GetPins(slice);
        if (pins.GetNumPins() > 0) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            utl_IPinMLIter it1 = ipins.Begin(NO_SITES);
            if (it1.End() == false) {			// It's possible that there are no GX pins in slice
                PinML pins2 = UTL_GetPinMLFromPgid((*it1).GetPgid());
                utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
                Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
                for (utl_IPinMLIter it2 = ipins2.Begin(); !it2.End(); ++it2) {
                    reg.setResource((*it2).GetTesterBusResourceItem());
                    if (reg.getStatusItem("KEEP_ALIVE")->isSet())
                        return true;
                }
            }
        }
    }
    if (gx_KAP_unit_test_enable)
        return true;
    return false;
}

static bool gx_check_for_KAP(int timeset, int marker_reg)
{
	// The following behavior is here to deal with an issue in the SPEAR where updating the timeset used by the KAP pattern
	// can corrupt the timing on the pin. The following routine will look if a KAP pattern is posted, if so will look to see
	// if that KAP is using this timeset, if so will then check if KAP is currently running, if so will log an error into
	// the Extended Validation (if enabled) and will exit this function so the timing is not updated. This design was
	// agreed upon with Marketing. The WFCompiler will insure the KAP patterns have unique timesets from the Logic and
	// Scan patterns so this situation only impacts the timing of the KAP which is considered non critical to most
	// variance situations.
    UTLBurstExecSupport burst(UTLBurstExecSupport::GetActiveBurstId());
    if (burst.Valid()) {
        UTL::Pattern pat = burst.GetActiveKAP();
        if (pat.Valid()) {					// KAP will not be valid if not armed
            ProfilerTimer("GX Timing Update on KAP Timeset", __FILE__, __LINE__, 0);
            int lts = timeset & GXMarkerTSMask;
            UTLPatternSupport upat(pat.GetIdentifier());
            ResAllocator *RA = ResAllocatorManager::instance() -> GetResourceAllocator(UTLPatternNamespaceSupport(upat.GetPatternNameSpace()).GetID(), false);
            if (RA != NULL) {
                UTLDigitalSliceIter slice_iter(upat);
                for (slice_iter.Begin(WFCompilerManager::GetHardwareTypes()); !slice_iter.End(); ++slice_iter) {
			// If any Slice is being not modified, we don't want to change any of them or they will lose their MTD framing.
                    ResAllocatorSlice *RAS = RA -> GetSlice(*slice_iter);
                    if (RAS != NULL) {
                        const std::vector<int> &gts = RAS -> GetGlobalTimesets();
                        UTLSrcPatVarSupport src_pat = upat.GetSourcePatternVar(*slice_iter);
                        std::set<unsigned int> gwids;
                        src_pat.GetGWidsBySlice(*slice_iter, gwids);
                        std::set<unsigned int>::iterator it1 = gwids.begin(); 	// KAP pattern has a single GWID as validated in translator
                        if (it1 != gwids.end()) {
                            int gwid_index = UTLGWidSupport(*it1).GetCellId();
                            if ((gwid_index >= 0) && (gwid_index < gts.size())) {
                                std::set<int> tsnums;
                                if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
                                    int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];
                                    for (int ts = 0; ts < GX_EmptyTSet; ts++)
                                        if (bits & ((int64_t)1 << ts))
                                            tsnums.insert(ts);
                                }
                                else if ((lts >= 0) && (lts < GX_EmptyTSet))
                                    tsnums.insert(lts);
                                if (tsnums.find(gts[gwid_index]) != tsnums.end()) {
                                    if (gx_check_if_KAP_running(*slice_iter)) {
                                        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                                            std::string ts_str;
                                            if (tsnums.size() > 1) {
                                                for (std::set<int>::iterator itx = tsnums.begin(); itx != tsnums.end(); ++itx) {
                                                    char buffx[32];
                                                    if (ts_str.size() < 1)
                                                        sprintf(buffx, "timesets %d", *itx);
                                                    else
                                                        sprintf(buffx, ", %d", *itx);
                                                    ts_str += buffx;
                                                }
                                            }
                                            else {
                                                ts_str = "timeset ";
                                                char buffx[32];
                                                sprintf(buffx, "%d", lts);
                                                ts_str += buffx;
                                            }
                                            char buff[4096];
                                            sprintf(buff, "Attempt to modify %s on KAP Pattern %s for %s while KAP is running on GX. Update ignored.", 
                                                    gx_GetParameterName(marker_reg), (const char *)upat.GetName(), ts_str.c_str());
                                            UTL_ReportExtValidationError(buff);
                                        }
                                        gx_KAP_unit_test_errors++;
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

static void gx_WritePinTiming(Core::Register &reg, const Core::Resource &res, int timeset, unsigned int marker_reg, const FloatM &value)
{
    if ((timeset & GXMarkerKAPFlag) && gx_check_for_KAP(timeset, marker_reg))
        return;
    int lts = timeset & GXMarkerTSMask;
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int ivalue = static_cast<unsigned int>(static_cast<int>((fvalue + ResAllocatorManager::GetHalfMarkerLSB()) * ResAllocatorManager::GetMarkerMulti())) & TG_DRV_DAT;
        gx_WritePinTiming(reg, res, lts, marker_reg, ivalue);
        return;
    }
    long double HalfMarkerLSB = ResAllocatorManager::GetHalfMarkerLSB();
    long double MarkerMulti = ResAllocatorManager::GetMarkerMulti();
    int nsites;
    const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
    std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1);
    for (int ii = 0; ii < nsites; ii++)
        ivalues[sites[ii]] = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + HalfMarkerLSB) * MarkerMulti)) & TG_DRV_DAT;
    gx_WritePinTiming(reg, res, lts, marker_reg, ivalues);
}

static void gx_WriteMarkerMask(Core::Register &reg, const Core::Resource &res, unsigned int value)
{
    if (value & GXMarkerMaskAFlag) {
        for ( Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
            reg.setResource(*segItr);
            reg.write(TG_MASK, TG_MASK_MSKSTB | TG_MASK_MSKIOE | TG_MASK_MSKDRV);
        }
    }
    else if (value & (GXMarkerMaskDFlag | GXMarkerMaskIFlag | GXMarkerMaskSFlag)) {
        if ((value & GXMarkerKAPFlag) && gx_check_for_KAP(value, TG_MASK))
            return;				// Do not update if this is the KAP timeset
        int lts = value & GXMarkerTSMask;
        if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
            int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];
            for (int ts = 0; ts < GX_EmptyTSet; ts++) {
                if (bits & ((int64_t)1 << ts)) {
                    for ( Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
                        reg.setResource(*segItr);
                        if (value & GXMarkerMaskDFlag) {
                            reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                            reg.write(TG_DRV, TG_DRV_MSK);
                        }
                        if (value & GXMarkerMaskIFlag) {
                            reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                            reg.write(TG_IOE, TG_IOE_MSK);
                        }
                        if (value & GXMarkerMaskSFlag) {
                            reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                            reg.write(TG_STB, TG_STB_MSK);
                        }
                    }
                }
            }
        }
        else if ((lts >= 0) && (lts < GX_EmptyTSet)) {
            for ( Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
                reg.setResource(*segItr);
                if (value & GXMarkerMaskDFlag) {
                    reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                    reg.write(TG_DRV, TG_DRV_MSK);
                }
                if (value & GXMarkerMaskIFlag) {
                    reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                    reg.write(TG_IOE, TG_IOE_MSK);
                }
                if (value & GXMarkerMaskSFlag) {
                    reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                    reg.write(TG_STB, TG_STB_MSK);
                }
            }
        }
    }
}

static void gx_UpdateMarkersCache(std::map<int, std::map<int, std::map<unsigned int, std::map<LTXC::Core::Resource, unsigned int>>>>&MarkersInfo, int uid, const Core::Resource &res, int lts, unsigned int param, const FloatM &value)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int ivalue = static_cast<unsigned int>((fvalue + ResAllocatorManager::GetHalfMarkerLSB()) * ResAllocatorManager::GetMarkerMulti()) & TG_DRV_DAT;

    	if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
    	    int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];			    
    	    for (int ts = 0; ts < GX_EmptyTSet; ts++) { 			    
    		if (bits & ((int64_t)1 << ts)) {
                    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
		        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) 
			    MarkersInfo[uid][ts][param][*rItr] = ivalue;
	            }
    		}								    
    	    }									    
    	}									    
    	else if ((lts >= 0) && (lts < GX_EmptyTSet)) {
	    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {				    
    	        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) 		    
    		    MarkersInfo[uid][lts][param][*rItr] = ivalue;
            }	   		    
    	}
    }
    else {
        long double HalfMarkerLSB = ResAllocatorManager::GetHalfMarkerLSB();
        long double MarkerMulti = ResAllocatorManager::GetMarkerMulti();
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1);
        for (int ii = 0; ii < nsites; ii++)
    	    ivalues[sites[ii]] = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + HalfMarkerLSB) * MarkerMulti)) & TG_DRV_DAT;
	    
        if ((lts >= GX_StartTSet) && ((lts - GX_StartTSet) < GX_TSet2TArr.size())) {
            int64_t bits = GX_TSet2TArr[lts - GX_StartTSet];
            for (int ts = 0; ts < GX_EmptyTSet; ts++) {
                if (bits & ((int64_t)1 << ts)) {
                    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                        for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
		            for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) 
			        MarkersInfo[uid][ts][param][*rItr] = ivalues[(*siteItr).getSiteId()];    // write the value for each site
                        }
                    }
                }
            }
        }
        else if ((lts >= 0) && (lts < GX_EmptyTSet)) {
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
		    for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) 
	                MarkersInfo[uid][lts][param][*rItr] = ivalues[(*siteItr).getSiteId()];    // write the value for each site
                }
            }
        }	    
    }    									    
}
 
static const char *gx_GetClockName(int clock_num)
{
    switch(clock_num) {
        case 0:		return "C0";
        case 1:		return "C1";
        case 2:		return "C2";
        case 3:		return "C3";
        default:	return "";
    }
}

static void gx_WriteDDSValue(Core::Register &reg, const Core::Resource &res, int slotset, const FloatM &value)
{
    static double DDS_MULTI = 262144.0;
    static double HALF_DDS_LSB = 0.5 / DDS_MULTI;
    int64_t ivalue = 0;
    if (value.GetDataConfig() != SV_SCALAR_S) {
        SITE first_site = (*ActiveSites.Begin());
        if (value == value[first_site])
            ivalue = static_cast<int64_t>(((1.0/value[first_site]) + HALF_DDS_LSB) * DDS_MULTI);
        else {
            char buff[8192];
            sprintf(buff, "Attempt to program Low Jitter Clock value with a multisite variable (%s). This is not supported on GX1.", (const char *)value.GetText());
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return;
        }
    }
    else
        ivalue = static_cast<int64_t>(((1.0/value.GetScalarValue()) + HALF_DDS_LSB) * DDS_MULTI);
    const std::set<int> &slots = ResAllocatorManager::GetTimesets(slotset);
    const std::vector<std::vector<LTXC::Core::Resource> > &all_gx_res = ResAllocatorManager::GetAllGXResources();
    for (std::set<int>::const_iterator it1 = slots.begin(); it1 != slots.end(); ++it1) {
        if ((*it1 < all_gx_res.size()) && (all_gx_res[*it1].size() >= 2)) {
            reg.setResource(all_gx_res[*it1][1]);			// DDS is written through Seg1 only
            reg.write(DDSCSR, DDSCSR_EN_WE | DDSCSR_EN);		// too many things reset this so force it back on as it is needed for LJC
            reg.write(DDSDAT0, static_cast<unsigned int>(ivalue & 0xFFFFFFFF));
            reg.write(DDSDAT1, static_cast<unsigned int>((ivalue >> 32) & 0xFFFF));
            reg.write(DDSINST, DDSINST_INST_WE | (0x14 << DDSINST_INST_OFFSET));
        }
     }
     UTL_DELAY_MANAGER::GetDelayManager() -> QueueSystemDelay(150e-6);		// HELP! not sure if this is correct
}

static void gx_UpdateLicenseInfo(Core::Register &reg, const Core::Resource &res, int data, const FloatM &value)
{
    if (value.GetDataConfig() == SV_SCALAR_S)
        ResAllocatorManager::ReportSpeedLicenseInfo(data, value.GetScalarValue());
    else {
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        double min = 100.0;
        for (int ii = 0; ii < nsites; ii++) {
            double val = value[sites[ii]];
            if (val < min)
                min = val;
        }
        ResAllocatorManager::ReportSpeedLicenseInfo(data, min);
    }
}

static int gx_GetRatioRegValue(int ratio)
{
    switch(ratio) {
        case 64:	return 6;
        case 32:	return 5;
        case 16:	return 4;
        case 8:		return 3;
        case 4:		return 2;
        case 2:		return 1;
        default:
			return 0;
    }
}

static void gx_WriteLJCRatio(Core::Register &reg, const Core::Resource &res, int slotset, const FloatM &value)
{
    Core::Resource filter_res;
    const std::set<int> &slots = ResAllocatorManager::GetTimesets(slotset);
    const std::vector<std::vector<LTXC::Core::Resource> > &all_gx_res = ResAllocatorManager::GetAllGXResources();
    for (std::set<int>::const_iterator it1 = slots.begin(); it1 != slots.end(); ++it1)
        if ((*it1 < all_gx_res.size()) && (all_gx_res[*it1].size() >= 1))
            filter_res |= all_gx_res[*it1][0];
    filter_res &= res;
    if (value.GetDataConfig() == SV_SCALAR_S) {
        unsigned int ivalue = (gx_GetRatioRegValue(static_cast<int>(value.GetScalarValue() + 0.5)) << TG_MODE_DRV_LJCDIV_OFFSET) | TG_MODE_DRV_LJCDIV_WE;
        for ( Core::SegmentRsrcIter segItr(filter_res); !segItr.atEnd(); ++segItr ) {
            reg.setResource(*segItr);
            reg.write(TG_MODE_DRV, ivalue);
        }
        return;
    }
    int nsites;
    const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
    std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1);
    for (int ii = 0; ii < nsites; ii++)
        ivalues[sites[ii]] = (gx_GetRatioRegValue(static_cast<int>(value[sites[ii]] + 0.5)) << TG_MODE_DRV_LJCDIV_OFFSET) | TG_MODE_DRV_LJCDIV_WE;
    for (Core::SegmentRsrcIter segItr(filter_res); !segItr.atEnd(); ++segItr) {
        for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
            reg.setResource(*siteItr);
            reg.write(TG_MODE_DRV, ivalues[(*siteItr).getSiteId()]); // write the value for each site
        }
    }
}

static void gx_UpdateCalIdTiming(Core::Register & /* reg */, const Core::Resource &res, int /* data */, const FloatM & /* value */)
{
    GXModesCache *modes_cache = GXModesCache::instance();
    if (modes_cache != NULL) {
        unsigned int CalID = UTLFlowNode::GetActiveCalibrationID();
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        // Set the resources for this call into the context
        Core::HWContext::ResourcePusher pushit(hwc, res);
	modes_cache -> ExecCalibrateTiming(hwc, CalID);
    }
}

// For Stored States we need to create a DmaAccessBuffer with all the pin participation
// in the pins field. Execution of the stored states has to be as fast as possible. We
// will want to introduce multi-threaded write per segment if possible.

// Execution callback for executing timing on GX
void ResAllocatorManager::
ExecGXTiming(int param, const utl_IPinML &pins, const FloatM &value, int timeset)
{
	// Currently we are using a slower version of StoredStates which is implemented
	// in the ProcessSSEvent method below. If you add a register entry here you need
	// to add it into the dispatch in ProcessSSEvent as well.
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::RA_TimingExec);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource res(pins.GetFilteredTesterBusResource());
    bool record_valid = false;
    switch(param) {
        case TG_MASK:
            gx_WriteMarkerMask(reg, res, timeset);
            record_valid = true;
            break;
        case DDSINST:
            if (gx_ExecParameterCheck(param, pins, value, timeset, 5.0e-9, 1e-6, gx_GetClockName(timeset))) {
                gx_WriteDDSValue(reg, res, timeset, value);
                record_valid = true;
            }
            break;
        case TG_MODE_DRV:
            gx_WriteLJCRatio(reg, res, timeset, value);
            record_valid = true;
            break;
        case TG_PERIOD:
            if (gx_ExecParameterCheck(param, pins, value, timeset, MinPeriod, MaxPeriod)) {
                UTLBurstExecSupport BS(UTLBurstExecSupport::GetActiveBurstId());
                bool is_hwms = BS.Valid() ? BS.HasHardwareMultisite() : false;
                if (is_hwms)
                    gx_WritePeriodTiming(reg, res, timeset, value);
                else {	// If not in HWMS mode, we need to insure period on all sites gets updated to insure PatternTriggers work correctly
                    SitesContext site_cxt(LOADED_SITES_TYPE);
                    gx_WritePeriodTiming(reg, res, timeset, value);
                }
                record_valid = true;
            }
            break;
        case TG_PERIOD_P:		// Speed License check information
            gx_UpdateLicenseInfo(reg, res, timeset, value);
            record_valid = true;
            break;
        case TG_DRV:
        case TG_IOE:
        case TG_STB:
            if (gx_ExecParameterCheck(param, pins, value, timeset, 0.0, MaxPeriod)) {
                gx_WritePinTiming(reg, res, timeset, param, value);
                record_valid = true;
            }
            break;
        case TG_IOCK_T0:		// CalId, MasterClock update check
            gx_UpdateCalIdTiming(reg, res, timeset, value);
            record_valid = true;
            break;
        default:
            break;
    }
    if ((CurrentSSId >= 0) && record_valid) {
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        SSContent[CurrentSSId].push_back(SSContents(param, pins.GetPgid(), res, timeset, value));
    }
}

class StoredStateLoad : public LTXC::Cosmos::FutureData {
public:
    StoredStateLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff);
    virtual void UserCode();
    void CheckForErrors();
private:
   const Core::Resource &AllRes;
   const Core::DmaScatterBuffer &DmaBuff;
   Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
   Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

   ~StoredStateLoad(); 				// Only deletable by base class destroy method
    StoredStateLoad(const StoredStateLoad&);		// Disable
    StoredStateLoad &operator=(const StoredStateLoad&);	// Disable
};

StoredStateLoad::
StoredStateLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff) :
    FutureData(),
    AllRes(all_res),
    DmaBuff(dma_buff),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

StoredStateLoad::
~StoredStateLoad()
{
    // Intentionally left blank
}

void StoredStateLoad::
UserCode()
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    bool runningInParent(&hwc == &_parContext);
    if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
        hwc.usDelay().clear();              // Clear any remnants from threads delay.
        if (_sites != hwc.getSites())
            Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
    }
    Core::Register &reg(hwc.getRegister());

    
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(AllRes);
            reg.dmaScatter(DmaBuff);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (Cosmos::DmaInterrupt &err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        LTXC::Cosmos::BaseException::clearException();
    }

}

void StoredStateLoad::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in GX timing StoredState load");
    }
}

static void gx_ClearScatterMap(std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> > &arr)
{
    arr.clear();
}

bool ResAllocatorManager::
ProcessSSEvent(int task, unsigned int ssid)
{
    bool do_exec = false;
    switch(task) {
        case UTL_SS_CREATE: {
                if (ssid >= SSId2Index.size())
                    SSId2Index.resize(ssid + 1, -1);
                int localid = SSContent.size();
                if (SSIdStack.size() > 0) {
                    localid = SSIdStack.back();
                    SSIdStack.pop_back();
                }
                SSId2Index[ssid] = localid;
                if (localid >= SSContent.size()) {
                    SSContent.resize(localid + 1);
                    SSDmaInfo.resize(localid + 1);
                }
            }
            break;
        case UTL_SS_DELETE:
            if ((ssid < SSId2Index.size())) {
                int localid = SSId2Index[ssid];
                if ((localid >= 0) && (localid < SSContent.size())) {
                    SSContent[localid].clear();
                    SSId2Index[ssid] = -1;
                    SSIdStack.push_back(localid);
                    gx_ClearScatterMap(SSDmaInfo[localid]);	// has allocated pointers in it
                }
            }
            break;
        case UTL_SS_OPEN:
            if ((ssid < SSId2Index.size())) {
                int localid = SSId2Index[ssid];
                if ((localid >= 0) && (localid < SSContent.size()))
                    CurrentSSId = localid;
            }
            break;
        case UTL_SS_CLOSE:
            CloseSS();
            CurrentSSId = -1;
            break;
        case UTL_SS_EXECUTE:
            do_exec = true;
            break;
    }
    if (do_exec) {
		// Some features cannot be added to the DMA so the Stored State can be composed of components of DMA and
		// components of callback to the non SS drivers.
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        int localid = (ssid < SSId2Index.size()) ? SSId2Index[ssid] : -1;
        if ((localid >= 0) && (localid < SSContent.size()) && ((SSContent[localid].size() > 0) || (SSDmaInfo[localid].size() > 0))) {
            GX_TesterBusTracer TraceScope(GX_TesterBusTracer::RA_TimingExec);
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register &reg(hwc.getRegister());
		// Exec the DMA (multi-threaded)
            if (SSDmaInfo[localid].size() > 0) {
                Cosmos::FutureData::ThreadPool::Reserve(SSDmaInfo[localid].size());
                Cosmos::ManagedObjectVector<StoredStateLoad> thread_objs;
                for (std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> >::iterator it1 = SSDmaInfo[localid].begin(); it1 != SSDmaInfo[localid].end(); ++it1) {
                    std::map<int, LTXC::Core::Resource>::iterator it2 = AllGXByUid.find(it1 -> first);
                    if (it2 != AllGXByUid.end()) {
                        StoredStateLoad *ptr = new StoredStateLoad(it2 -> second, *(it1 -> second));
                        thread_objs.push_back(ptr);
                        ptr -> triggerExecution();
                    }
                }
                Cosmos::MicroSecDelay timeOut(1000000000);
                int ii;
                for (ii = 0; ii < thread_objs.size(); ++ii)
                    thread_objs[ii] -> waitForDone(timeOut);
                for (ii = 0; ii < thread_objs.size(); ++ii)
                    thread_objs[ii] -> CheckForErrors();
            }
		// Exec
            for (int ii = 0; ii < SSContent[localid].size(); ii++) {
                switch(SSContent[localid][ii].Param) {
                    case TG_MASK:
                        gx_WriteMarkerMask(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset);
                        break;
                    case DDSINST:
                        gx_WriteDDSValue(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Value);
                        break;
                    case TG_MODE_DRV:
                        gx_WriteLJCRatio(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Value);
                        break;
                    case TG_PERIOD:
                        gx_WritePeriodTiming(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Value);
                        break;
                    case TG_PERIOD_P:		// Speed License check information
                        gx_UpdateLicenseInfo(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Value);
                        break;
                    case TG_DRV:
                    case TG_IOE:
                    case TG_STB:
                        gx_WritePinTiming(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Param, SSContent[localid][ii].Value);
                        break;
                    case TG_IOCK_T0:		// CalId, MasterClock update check
                        gx_UpdateCalIdTiming(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Value);
                        break;
                    default:
                        break;
                }
            }
        }
    }
    return true;
}

void ResAllocatorManager::
CloseSS()
{
    static int use_dma = -1;
    if (use_dma < 0) {
	// Timing Scatter Dma is broken on all STGPAT below 1.1.25. Once the baseline is set, this should be inverted so
	// an environment variable is needed to disable the Dma.
        const char *udma = getenv("STINGER_DISABLE_TIMING_DMA");
        use_dma = (udma != NULL) ? 0 : 1;
    }
	// This routine will walk the SSContent array for the recorded stored state index and transfer everything that is not
	// a KAP timeset into ScatterDmas by segment. Any remaining records (KAP records) will reamin in SSContent and be executed
	// independently through the original interface by the ProcessSSEvent method above.
    if ((CurrentSSId >= 0) && (CurrentSSId < SSDmaInfo.size())) {
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        int localid = CurrentSSId;		// makes the code easier to read
        gx_ClearScatterMap(SSDmaInfo[localid]);	// has allocated pointers in it
        int ii;
        std::vector<SSContents> reduced;
	//       uid,          timeset,       register,              resource,             marker value
	std::map<int, std::map<int, std::map<unsigned int, std::map<LTXC::Core::Resource, unsigned int> > > >MarkersInfo;	
        int current_pgid = -1, current_ts = -1, num_cells = SSContent[localid].size();
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        for (ii = 0; ii < num_cells; ii++) {
            bool optimized = false;
            if (use_dma) {
                switch(SSContent[localid][ii].Param) {
                    case TG_MASK:
                        if ((SSContent[localid][ii].Timeset & GXMarkerKAPFlag) == 0) {	// KAP timesets have to be tested to see if they are running. Don't put them into the DMA
                            for (SegmentRsrcIter segItr(SSContent[localid][ii].Res); !segItr.atEnd(); ++segItr) {
                                int uid = segItr.getRegisterBus().getUid();
                                std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> >::iterator it1 = SSDmaInfo[localid].find(uid);
                                if (it1 == SSDmaInfo[localid].end())  {
                                    std::map<int, LTXC::Core::Resource>::iterator it2 = AllGXByUid.find(uid);
                                    reg.setResource(it2 != AllGXByUid.end() ? it2 -> second : *segItr);
                                    SSDmaInfo[localid][uid] = std::shared_ptr<LTXC::Core::DmaScatterBuffer>(new DmaScatterBuffer(reg));
                                    it1 = SSDmaInfo[localid].find(uid);
                                }
                                gx_WriteMarkerMask(*(it1 -> second), *segItr, SSContent[localid][ii].Timeset);
                            }
                            optimized = true;
                        }
                        break;
                    case TG_DRV:
                    case TG_IOE:
                    case TG_STB:
                        if ((SSContent[localid][ii].Timeset & GXMarkerKAPFlag) == 0) {	// KAP timesets have to be tested to see if they are running. Don't put them into the DMA
                            for (SegmentRsrcIter segItr(SSContent[localid][ii].Res); !segItr.atEnd(); ++segItr) {
                                int uid = segItr.getRegisterBus().getUid();
				gx_UpdateMarkersCache(MarkersInfo, uid, *segItr, SSContent[localid][ii].Timeset, SSContent[localid][ii].Param, SSContent[localid][ii].Value);
                            }
                            optimized = true;
                        }
                        break;
                    case TG_PERIOD: {
                            for (SegmentRsrcIter segItr(SSContent[localid][ii].Res); !segItr.atEnd(); ++segItr) {
                                int uid = segItr.getRegisterBus().getUid();
				gx_UpdateMarkersCache(MarkersInfo, uid, *segItr, SSContent[localid][ii].Timeset, SSContent[localid][ii].Param, SSContent[localid][ii].Value);				
                            }
                            optimized = true;
                        }
                        break;
                    case DDSINST: 		// Cannot deal with delays in ScatterDma so this is done with callback
                    case TG_MODE_DRV:		// This is very interactive with filtering... keep it simple
                    case TG_PERIOD_P:		// Software only functionality
                    default:
                        break;
                }
            }
            if (optimized == false)
                reduced.push_back(SSContent[localid][ii]);
        }
	if (use_dma) {
	    //Walk through the cache to create register writes into the scatter DMA per segment. 
	    //For each marker look across the cache for that timeset and combine writes of the
	    //same marker with the same value into a single write using pin participation.
	    //Hardware limitation prevents us to do single write of timeset pointer per timeset so
	    //for now we have to write timeset pointer for every optimized resource. The period pointer
	    //does not have this limitation so it is written once per timeset. Note that this code
	    //is in between run time and resolve time performance critical so it is ok to be slow.
	    //       uid,          timeset,       register,              resource,             marker value
	    std::map<int, std::map<int, std::map<unsigned int, std::map<LTXC::Core::Resource, unsigned int>>>>::iterator it1; //uid map iterator
	    std::map<int, std::map<unsigned int, std::map<LTXC::Core::Resource, unsigned int>>>::iterator it2; //timeset map iterator
	    std::map<unsigned int, std::map<LTXC::Core::Resource, unsigned int>>::iterator it3; //register map iterator                       
	    std::map<LTXC::Core::Resource, unsigned int>::iterator it4; //resource map iterator  
            for (it1 = MarkersInfo.begin(); it1 != MarkersInfo.end(); ++it1) { 
	        int uid = (*it1).first;
		std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> >::iterator it5 = SSDmaInfo[localid].find(uid);
		std::map<int, LTXC::Core::Resource>::iterator it6 = AllGXByUid.find(uid);		
		if (it5 == SSDmaInfo[localid].end())  {
		    reg.setResource(it6 -> second);
		    SSDmaInfo[localid][uid] = std::shared_ptr<LTXC::Core::DmaScatterBuffer>(new DmaScatterBuffer(reg));
		    it5 = SSDmaInfo[localid].find(uid);
		}
		Core::Register &reg(*(it5 -> second));
		for (it2 = (*it1).second.begin(); it2 != (*it1).second.end(); ++it2) { 
		    int ts = (*it2).first;
		    reg.setResource(it6 -> second);
		    reg.write(TG_PERIOD_P, ts | TG_TIMESET_P_ADR_WE); 
		    for (it3 = (*it2).second.begin(); it3 != (*it2).second.end(); ++it3) { 		        
		        unsigned int marker_reg = (*it3).first;
			if ((ts & GXMarkerKAPFlag) && gx_check_for_KAP(ts, marker_reg))
                            continue;
		        std::set<LTXC::Core::Resource> ResourceSet; 
			for (it4 = (*it3).second.begin(); it4 != (*it3).second.end(); ++it4) { // iterate through resource map 
			    unsigned int ivalue = (*it4).second;			
			    LTXC::Core::Resource optimized_res((*it4).first); 			    			    
			    if (ResourceSet.find(optimized_res) == ResourceSet.end()) {  
			        ResourceSet.insert(optimized_res); 
			        for (auto it = (*it3).second.begin(); it != (*it3).second.end(); ++it) { //optimization loop
			            if ((*it).second == ivalue) {
				        std::set<LTXC::Core::Resource>::iterator RSetItr = ResourceSet.find((*it).first);
				        if (RSetItr == ResourceSet.end()) { 
				            ResourceSet.insert((*it).first);
					    optimized_res |= (*it).first;
				        }
				    }
			        }
				if (marker_reg == TG_DRV || marker_reg == TG_IOE || marker_reg == TG_STB) { 				 
			    	    int lts = ts & GXMarkerTSMask;
			    	    reg.setResource(optimized_res);
			    	    reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
			    	    reg.write(marker_reg, ivalue);
			        }
			        else if (marker_reg == TG_PERIOD) {
			    	    reg.setResource(optimized_res);
			    	    reg.write(TG_PERIOD, ivalue);
			        }
			    }				    
			}			
		    }
		}
	    }
        }	
        if (reduced.size() < SSContent[localid].size()) {
            SSContent[localid].clear();
            if (reduced.size() > 0)
                SSContent[localid] = reduced;
        }
    }
}

const std::vector<std::vector<LTXC::Core::Resource> > &ResAllocatorManager::
GetAllGXResources()
{
    return AllGXBySlot;
}

const std::map<int, LTXC::Core::Resource> &ResAllocatorManager::
GetAllGXResourceByUid()
{
    return AllGXByUid;
}

void ResAllocatorManager::
ReportPatSetup(int section_index, int patsetup_id)
{
    Core::TesterBus::InstanceTable& it = Core::TesterBus::InstanceTable::Reference();
    bool instancing = it.isActive();
    if (instancing && section_index < 0 && patsetup_id >=0)
	section_index = 0;
    if (section_index >= 0) {
        if (section_index <= PatSetupBySection.size())
            PatSetupBySection.resize(section_index + 1, -1);
        int patsetup_index = patsetup_id + 1;		// We use index zero for all pins
        if (PatSetupBySection[section_index] != patsetup_index) {
            if (patsetup_id >= 0) {
                if (AllGXByPatSetup.size() <= patsetup_index)
                    AllGXByPatSetup.resize(patsetup_index + 1);
                if (AllGXByPatSetup[patsetup_index].empty()) {
                    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
                    UTLWFCompilerSupport wfcomp(patsetup_id);
                    if (wfcomp.Valid()) {
                        UTL::PinML pins = wfcomp.GetPins();
                        if (pins.GetNumPins() > 0) {
                            utl_IPinML ipins = UTL_GetInternalPinML(pins);
                            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                            for (Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                                int uid = (*segItr).currRegisterBus() -> getUid();
                                std::map<int, LTXC::Core::Resource>::iterator it1 = AllGXByUid.find(uid);
                                if (it1 != AllGXByUid.end())
                                    AllGXByPatSetup[patsetup_index] |= it1 -> second;
                            }
                        }
                    }
                }
            }
            PatSetupBySection[section_index] = patsetup_index;
        }
    }
}


const LTXC::Core::Resource &ResAllocatorManager::
GetSegmentResources()
{
    Core::TesterBus::InstanceTable& it = Core::TesterBus::InstanceTable::Reference();
    bool instancing = it.isActive();

    int section_index = UTLRuntimeSupport::GetActiveSection();
    if (instancing == true && section_index < 0)
	section_index = 0;
    if ((section_index >= 0) && (section_index < PatSetupBySection.size())) {
        int patsetup_index = PatSetupBySection[section_index];
        if (patsetup_index < AllGXByPatSetup.size())
            return AllGXByPatSetup[patsetup_index];
        return Core::ResourceManager::Reference().getNullResource();
    }
    return AllGXByPatSetup[0];
}


// ***************************************************************************** 
// ResAllocator class

ResAllocator::
ResAllocator(unsigned int namespace_id) : ID(namespace_id), WFComps(), Slices()
{
    UTLPatternNamespaceSupport ns(ID);
    if (ns.Valid()) {
        UTLDigitalSliceIter siter = ns.GetDigitalSliceIter();
        for (; !siter.End(); ++siter)
            Slices.push_back(new ResAllocatorSlice(*this, Slices.size(), *siter));
    }
    else { throw std::runtime_error("Internal issue in GX::ResAllocator::ResAllocator"); }
}

ResAllocator::
~ResAllocator()
{
    WFComps.clear();
    for (int ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            delete Slices[ii];
    Slices.clear();
    ResAllocatorManager::instance() -> RemoveResourceAllocator(ID);
}

// Submit a Waveform Compiler, return index  
int ResAllocator::
SubmitWFCompiler(const WFCompiler &wfcomp)
{
    for (int ii = 0; ii < WFComps.size(); ii++) {
        if (WFComps[ii] == &wfcomp)
            return ii;					// Make sure we only have a single ID per WFCompiler
    }
    int wfcompid = WFComps.size();
    WFComps.push_back(&wfcomp);				// Do not reuse previous slot
    return wfcompid;
}

// Unsubmit a Waveform Compiler  
bool ResAllocator::
UnsubmitWFCompiler(int index)
{
    if ((index >= 0) && (index < WFComps.size()) && (WFComps[index] != NULL)) {
        for (int ii = 0; ii < Slices.size(); ii++)
            if (Slices[ii] != NULL)
                Slices[ii] -> Clear(index);		// clear out all reference to this WFCompiler
        WFComps[index] = NULL;
        bool delete_me = true;
        for (int wfc = 0; wfc < WFComps.size(); wfc++)
            if (WFComps[wfc] != NULL)
                delete_me = false;
        if (delete_me)
            delete this;
        return true;
    }
    return false;
}
  
// Number of WFCompilers submitted  
int ResAllocator::
GetNumWFCompilers() const
{
    return WFComps.size();
}

// Return each WFCompiler
const WFCompiler *ResAllocator::
GetWFCompiler(int index) const
{
    if ((index >= 0) && (index < WFComps.size()))
        return WFComps[index];
    return NULL;
}

// Get a Slice based off UTLDigitalSlice   - will allocate as needed  
ResAllocatorSlice *ResAllocator::
GetSlice(const UTLDigitalSlice &slice)
{
    for (int ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            if (Slices[ii] -> GetSlice() == slice)
                return Slices[ii];
    return NULL;
}

// const version for making queries  
const ResAllocatorSlice *ResAllocator::
GetSlice(const UTLDigitalSlice &slice) const
{
    for (int ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            if (Slices[ii] -> GetSlice() == slice)
                return Slices[ii];
    return NULL;
}

// Get the number of Slices in this class  
int ResAllocator::
GetNumSlices() const
{
    return Slices.size();
}

// Get a Slice based off slice index - will allocate as needed  
GX::ResAllocatorSlice *ResAllocator::
GetSlice(int slice_index)
{
    if ((slice_index >= 0) && (slice_index < Slices.size()))
        return Slices[slice_index];
    return NULL;
}

// const version for making queries  
const ResAllocatorSlice *ResAllocator::
GetSlice(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < Slices.size()))
        return Slices[slice_index];
    return NULL;
}

// Prepare to Execute, get all software structures up to date  
bool ResAllocator::
ExecPrep()
{
    bool status = true;
    for (int ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            if (Slices[ii] -> ExecPrep() == false)
                status = false;
    return status;
}

// Execute each section, load as needed into the hardware  
bool ResAllocator::
Execute(int wfcomp)
{
    bool status = true;
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    for (int ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            if (Slices[ii] -> Execute(wfcomp) == false)
                status = false;
    return status;
}

// Get the Pattern Namespace class instance  
UTLPatternNamespaceSupport ResAllocator::
GetNamespace() const
{
    return UTLPatternNamespaceSupport(ID);
}

int64_t ResAllocator::
GetSliceTransactionCount(int slice_index)
{
    if (slice_index < Slices.size() && Slices[slice_index] != NULL)
        return Slices[slice_index]->GetTransactionCount();
    return -1;
}

void ResAllocator::
DebugDump(FILE *file, int indent) const
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        fprintf(file, "%sGX::ResAllocator for Namespace %s (ID = %d)\n", GetIndent(indent), (const char *)ns.GetName(), ID);
        fprintf(file, "%s%zd Associated WFCompilers:\n", GetIndent(indent+1), WFComps.size());
        int ii;
        for (ii = 0; ii < WFComps.size(); ii++) {
            if (WFComps[ii] != NULL) {
                UTLWFCompilerSupport wfcomp = WFComps[ii] -> GetGenericCompiler();
                fprintf(file, "%sSlot %2d = %s\n", GetIndent(indent+2), ii, (const char *)wfcomp.GetParentName());
            }
        }
        for (ii = 0; ii < Slices.size(); ii++)
            if (Slices[ii] != NULL)
                Slices[ii] -> DebugDump(file, indent+1);
    }
}

// ***************************************************************************** 
// ResAllocatorSlice class

ResAllocatorSlice::
ResAllocatorSlice(const ResAllocator &parent, int slice_index, const UTLDigitalSlice &slice) : 
			Parent(&parent), SliceIndex(slice_index), Slice(slice), TSMap(*this),
			PatSelect(*this), RepeatI(*this), CCellInfo(), PinsExprId(-1),
			MasterPins(), MasterGroups(), AliasMaps(), IsDirty(true), TransactionCount(0),
                        PatternDataTransactionCount(0)
{
}
  
ResAllocatorSlice::
~ResAllocatorSlice()
{
    int ii = 0;
    for (ii = 0; ii < CCellInfo.size(); ii++)
        if (CCellInfo[ii] != NULL)
            delete CCellInfo[ii];
    CCellInfo.clear();
    for (ii = 0; ii < AliasMaps.size(); ii++)
        if (AliasMaps[ii] != NULL)
            delete AliasMaps[ii];
    AliasMaps.clear();
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        if (PinsExprId >= 0)
            ns.DeleteLocalExpression(PinsExprId);
        for (ii = 0; ii < MasterGroups.size(); ii++)
            if (MasterGroups[ii] >= 0)
                ns.DeleteLocalExpression(MasterGroups[ii]);
    }
    MasterGroups.clear();
}

// Get my parent  
const ResAllocator *ResAllocatorSlice::
GetParent() const
{
    return Parent;
}

UTLPatternNamespaceSupport ResAllocatorSlice::
GetNamespace() const
{
    return Parent -> GetNamespace();
}

StringS ResAllocatorSlice::
GetParentName() const
{
    if (Parent != NULL) {
        UTLPatternNamespaceSupport nis = Parent -> GetNamespace();
        if (nis.Valid())
            return nis.GetName();
    }
    return "Unknown";
}
  
// Get my slice index  
int ResAllocatorSlice::
GetSliceIndex() const
{
    return SliceIndex;
}
  
// Get my DigitalSlice  
const UTLDigitalSlice &ResAllocatorSlice::
GetSlice() const
{
    return Slice;
}

// Get the number of pins that I support
int ResAllocatorSlice::
GetNumPins() const
{
    return CCellInfo.size();
}

// Check a pin to see if I support it
bool ResAllocatorSlice::
ValidPin(int pin) const
{
    return ((pin >= 0) && (pin < CCellInfo.size()) && (CCellInfo[pin] != NULL)) ? true : false;
}
   
// Submit CompositeCell based information, return wftaliasgroup  
int ResAllocatorSlice::
Submit(int wfcomp, int pin, const GX::GXCellRecord &info, const std::set<unsigned int> &gcells)
{
    if ((wfcomp >= 0) && (wfcomp < Parent -> GetNumWFCompilers()) && (pin >= 0)) {
        if (pin >= CCellInfo.size())
            CCellInfo.resize(pin + 1, NULL);
        if (CCellInfo[pin] == NULL)
            CCellInfo[pin] = new RA_CCellInfo(pin, *this);
        IsDirty = true;
        return CCellInfo[pin] -> Submit(wfcomp, info, gcells);
    }
    return -1;
}

// Unsubmit CompositeCell info by handle  
bool ResAllocatorSlice::
Unsubmit(int wfcomp, int pin, int wftaliasgroup)
{
    if ((wfcomp >= 0) && (wfcomp < Parent -> GetNumWFCompilers())) {
        if ((pin >= 0) && (pin < CCellInfo.size()) && (CCellInfo[pin] != NULL)) {
            if (CCellInfo[pin] -> Unsubmit(wfcomp, wftaliasgroup)) {
                IsDirty = true;
                return true;
            }
        }
    }
    return false;
}

// Submit period information 
void ResAllocatorSlice::
SubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname, const UTL::Expression &period, bool disable_compression)
{
    if ((wfcomp >= 0) && (wfcomp < Parent -> GetNumWFCompilers()) && wftname.Valid() && period.Valid()) {
        IsDirty = true;
        TSMap.SubmitPeriod(wfcomp, wftname, period, disable_compression);
    }
}

// Unsubmit period  
bool ResAllocatorSlice::
UnsubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname)
{
    if ((wfcomp >= 0) && (wfcomp < Parent -> GetNumWFCompilers()) && wftname.Valid()) {
        if (TSMap.UnsubmitPeriod(wfcomp, wftname)) {
            IsDirty = true;
            return true;
        }
    }
    return false;
}

// Clear out CompositeCell and Period info for wfcompiler  
void ResAllocatorSlice::
Clear(int wfcomp)
{
    if ((wfcomp >= 0) && (wfcomp < Parent -> GetNumWFCompilers())) {
        TSMap.Clear(wfcomp);
        IsDirty = true;
    }
}

// Submit GWid information for WFCompiler, will resubmit as needed
void ResAllocatorSlice::
SubmitGWids(int wfcomp, const std::set<unsigned int> &gwids)
{
    if (TSMap.SubmitGWids(wfcomp, gwids))
        IsDirty = true;
}

// Get Master Pin assignment by pgid  
int ResAllocatorSlice::
GetMasterPin(int pin) const
{
    if ((pin >= 0) && (pin < MasterPins.size()))
        return MasterPins[pin];
    return -1;
}

// Get Master Pin Expression by pgid   - created as needed  
const UTL::Expression ResAllocatorSlice::
GetMasterPinExpr(int pin) const
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid() && (pin >= 0) && (pin < MasterPins.size())) {
        int master_pin = MasterPins[pin];
        if (master_pin >= 0) {		// is Valid if not negative
            if (master_pin >= MasterGroups.size())
                ((ResAllocatorSlice *)this) -> MasterGroups.resize(master_pin + 1, -1);
            if (MasterGroups[master_pin] < 0)
                ((ResAllocatorSlice *)this) -> MasterGroups[master_pin] = ns.AllocateLocalPinGroupExpression();
            if (MasterGroups[master_pin] >= 0) {
                Expression ee = ns.GetLocalExpression(MasterGroups[master_pin]);
                PinML pins = ee.GetPinValue();
                if (pins.GetNumPins() < 1) {			// needs to be rebuilt
                    std::string pin_names;
                    for (int ii = 0; ii < MasterPins.size(); ii++) {
                        if (MasterPins[ii] == master_pin) {
                            PinM pin = UTL_GetPinMFromPgid(ii);
                            if (pin.Valid()) {
                                if (pin_names.size() > 0)
                                    pin_names += "+";
                                pin_names += ((const char *)pin.GetName());
                            }
                        }
                    }
                    ns.ChangeLocalExpression(MasterGroups[master_pin], pin_names.c_str());
                }
                return ee;
            }    
            { throw std::runtime_error("Internal issue 1 in GX::ResAllocatorSlice::GetMasterPinExpr"); }
        }
    }
    return UTL_VOID;
}

const UTL::Expression ResAllocatorSlice::
GetPinsExpr() const
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        if (PinsExprId < 0)
            ((ResAllocatorSlice *)this) -> PinsExprId = ns.AllocateLocalPinGroupExpression();
        const UTL::PinML pins = ns.GetPins(Slice);
        if ((PinsExprId >= 0) && (pins.GetNumPins() > 0)) {
            UTL::Expression ee = ns.GetLocalExpression(PinsExprId);
            if ((ee.Valid() == false) || ((pins == ee.GetPinValue()) == false)) {
                std::string pin_names;
                for (UTL::PinMLIter it1 = pins.Begin(); !it1.End(); ++it1) {
                    if (pin_names.size() > 0)
                        pin_names += "+";
                    pin_names += ((const char *)(*it1).GetName());
                }
                ns.ChangeLocalExpression(PinsExprId, pin_names.c_str());
            }
            return ee;
        }
    }
    return UTL_VOID;
}

// Prepare to Execute, get all software structures up to date  
bool ResAllocatorSlice::
ExecPrep()
{
    bool status = true;
    if (IsDirty) {
        if (CalcMasterPins() == false)
            status = false;
        if (ResolveAliasMaps() == false)
            status = false;
        if (ResolvePatData() == false)
            status = false;
        if (TSMap.ExecPrep(CCellInfo) == false)
            status = false;
        if (PatSelect.ExecPrep() == false)
            status = false;
        if (ResolveRPTI() == false)
            status = false;
        if (status) {
            IsDirty = false;
            ++TransactionCount;
        }
    }

    return status;
}

// Execute each section, load as needed into the hardware  
bool ResAllocatorSlice::
Execute(int wfcomp)
{
    Region_Timer rt("ResAllocatorSlice::Execute()", __FILE__, __LINE__, 0);
    bool status = ExecPrep();
    if (status) {
	// Load PatSelect table
        if (PatSelect.Execute(wfcomp) == false)
            status = false;
	// Load RPTI table
        if (RepeatI.Execute(wfcomp) == false)
            status = false;
        return status;
    }
    return false;
}

// Get assigned marker LTSA for pin based on WFTAliasGroupId  
int ResAllocatorSlice::
GetLTSA(int wfcomp, int pin, int wftaliasgroup) const
{
    int master_pin = GetMasterPin(pin);
    const vector<int> &map = TSMap.GetLTSAs(wfcomp, master_pin);
    if ((wftaliasgroup >= 0) && (wftaliasgroup < map.size()))
        return map[wftaliasgroup];
    return -1;
}


// Get all assigned LTSAs for pin, indexed by WFTAliasGroupId  
const vector<int> &ResAllocatorSlice::
GetLTSAs(int wfcomp, int pin) const
{
    int master_pin = GetMasterPin(pin);
    return TSMap.GetLTSAs(wfcomp, master_pin);
}

// Get the assigned Period LTSA based of WFTName  
int ResAllocatorSlice::
GetPeriodLTSA(int wfcomp, const UTLWFTNameSupport &wftname) const
{
    const std::vector<int> &ptsas = TSMap.GetPLTSAs(wfcomp);
    int index = wftname.GetID();
    if (index < ptsas.size())
        return ptsas[index];
    return -1;
}

// One of eight assignment indexed by GCell  
const std::vector<int> &ResAllocatorSlice::
GetPatternData(int pin) const
{
    if ((pin >= 0) && (pin < CCellInfo.size()) && (CCellInfo[pin] != NULL))
        return CCellInfo[pin] -> GetPatternData();
    static std::vector<int> PD_NIL;
    return PD_NIL;
}

// Get global timesets assigned by GWid  
const vector<int> &ResAllocatorSlice::
GetGlobalTimesets() const
{
    return TSMap.GetGlobalTimesets();
}

// Pattern Select addresses indexed by PSelId  
const std::vector<int> &ResAllocatorSlice::
GetPatSelectAddr() const
{
    return PatSelect.GetAssignments();
}

// RPTI addresses indexed repeat count
const std::map<unsigned int, int> &ResAllocatorSlice::
GetRPTIAddr() const
{
    return RepeatI.GetAssignments();
}

// Incremental Pattern edit service, use zero to clear a value  
int ResAllocatorSlice::
ModifyRPTI(unsigned int PatId, unsigned int repeat, unsigned int orig_repeat)
{
    return RepeatI.Modify(PatId, repeat, orig_repeat);
}


// Get the rpt value for the specified index of rptCount or 0xFFFFFFFF if index is not valid
unsigned int ResAllocatorSlice::
GetRPTI(int repeat_index) const
{
    return RepeatI.GetRPTI(repeat_index);
}


// Get the number of WFCompilers registered with parent
int ResAllocatorSlice::
GetNumWFCompilers() const
{
    return Parent -> GetNumWFCompilers();
}

void ResAllocatorSlice::
ForceFullTimingResolve()
{
    TSMap.ForceFullResolve();
}

bool ResAllocatorSlice::
CalcMasterPins()
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        bool status = true;
                // Calculate new MasterPins based off CCellInfo
        vector<int> mpins(CCellInfo.size(), -1);
        int ii;
        for (ii = 0; ii < CCellInfo.size(); ii++) {
            if ((CCellInfo[ii] != NULL) && (mpins[ii] < 0)) {
                mpins[ii] = ii;
                for (int zz = ii + 1; zz < CCellInfo.size(); zz++) {
                    if ((CCellInfo[zz] != NULL) && (mpins[zz] < 0) && ((*CCellInfo[ii]) == (*CCellInfo[zz])) && TSMap.GWidCompatible(ii, zz))
                        mpins[zz] = ii;
                }
            }
        }
        if ((mpins.size() != MasterPins.size()) || (mpins != MasterPins)) {    // Master pins have changed
        // Clear any MasterGroup PinGroups so they are rebuilt
            for (ii = 0; ii < MasterGroups.size(); ii++) {
                if ((MasterGroups[ii] >= 0) && ((ii >= mpins.size()) || (mpins[ii] != ii)))
                    ns.ChangeLocalExpression(MasterGroups[ii], "");
            }
            MasterPins = mpins;
            TSMap.ForceFullResolve(); // Insure Timing is completely redone
        }
        return status;
    }
    return false;
}

bool ResAllocatorSlice::
ResolveAliasMaps()
{
    bool modified = false;
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        bool status = true;
	AliasMaps.resize(CCellInfo.size(), NULL);
        for (int pin = 0; pin < CCellInfo.size(); pin++) {
            if ((MasterPins[pin] == pin) && (CCellInfo[pin] != NULL)) {		// Indicates Master pin
                unsigned int amap;
                std::set<char> alias_usage;
                bool scan_in = false, scan_out = false;
                if (CCellInfo[pin] -> GetAliasInfo(amap, alias_usage, scan_in, scan_out)) {
                    if (AliasMaps[pin] == NULL)
                        AliasMaps[pin] = new RA_AliasMap(pin, *this);
                    AliasMaps[pin] -> SetAliasMap(amap);
                    AliasMaps[pin] -> SetUsage(alias_usage);
                    AliasMaps[pin] -> SetScanUsage(scan_in, scan_out);
                    bool AMmodified = false;
                    if (AliasMaps[pin] -> ExecPrep(*(CCellInfo[pin]), AMmodified) == false)
                        status = false;
                    if (AMmodified)
                        modified = true;
                }
            }
            else if (AliasMaps[pin] != NULL) {		// Changed out from underneath us
                delete AliasMaps[pin];
                AliasMaps[pin] = NULL;
            }
        }

        if (modified)
            // timeset mapping has changed need to reload patterns.
            IncPatternDataTransactionCount();
        return status;
    }
    return false;
}

bool ResAllocatorSlice::
ResolvePatData()
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        bool status = true;
        for (int pin = 0; pin < CCellInfo.size(); pin++) {
            int master_pin = (pin < MasterPins.size()) ? MasterPins[pin] : -1;
            if ((master_pin >= 0) && (CCellInfo[pin] != NULL) && (master_pin < AliasMaps.size()) && (AliasMaps[master_pin] != NULL)) {
                if (CCellInfo[pin] -> ExecPrep(*(AliasMaps[master_pin])) == false)
                    status = false;
            }
        }
        return status;
    }
    return false;
}

bool ResAllocatorSlice::
ResolveRPTI()
{
    set<unsigned int> patterns;
	// Walk the WFCompilers and get the total setup of patterns
    int nwfcomps = Parent -> GetNumWFCompilers();
    int ii;
    for (int wfc = 0; wfc < nwfcomps; wfc++) {
        const WFCompiler *WFC = Parent -> GetWFCompiler(wfc);
        UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
        if (wfcomp.Valid()) {
            UTLDigitalSetupSupport dsetup(wfcomp.GetID());
            int npats = dsetup.GetNumPatterns();
            for (ii = 0; ii < npats; ii++) {
                UTLPatternSupport pat = dsetup.GetPattern(ii);
                if (pat.Valid())
                    patterns.insert(pat.GetID());
            }
        }
    }
	// Walk the patterns and get the RPTI usage
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLPatternType gx_pattype(GX_PAT, digital_typeid, Slice.GetDataRatio());

    std::set<unsigned int>::iterator it1;
    for (it1 = patterns.begin(); it1 != patterns.end(); ++it1) {
        UTLPatternSupport pat(*it1);
        if (pat.Valid()) {
            UTLInstrPatVarSupport translv = pat.GetTranslatedPatternVar(Slice, gx_pattype);
            if (translv.Valid()) {
                GX_PatternLV *GXLV = GX_PatternLVManager::Instance() -> GetPatternLV(translv);
                if (GXLV != NULL) {
                    const std::map<unsigned int, std::vector<GX_RPTiVecInfo> > &RPTIData = GXLV -> GetRPTiLookupTable();
                    if (RPTIData.size() > 0)
                        RepeatI.Submit(RPTIData);
                }
            }
        }
    }
    return RepeatI.ExecPrep();
}

void ResAllocatorSlice::
DebugDump(FILE *file, int indent) const
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    fprintf(file, "%sGX::ResAllocatorSlice for Slice Index %d, DomainId %d, DataRatio %d: IsDirty = %s\n", 
       GetIndent(indent), SliceIndex, Slice.GetDomainId(), Slice.GetDataRatio(), IsDirty ? "true" : "false");
    int pin;
    fprintf(file, "%sMasterPin Usage:\n", GetIndent(indent+1));
    for (pin = 0; pin < CCellInfo.size(); pin++) {
        if (CCellInfo[pin] != NULL) {
            if ((pin < MasterGroups.size()) && (MasterGroups[pin] >= 0)) {
                UTL::Expression ee = ns.GetLocalExpression(MasterGroups[pin]);
                fprintf(file, "%sPin %4d - MasterPin %4d, MasterGroup %s\n",
                    GetIndent(indent+2), pin, (pin < MasterPins.size()) ? MasterPins[pin] : -1, (const char *)ee.GetDisplayString());
            }
            else
                fprintf(file, "%sPin %4d - MasterPin %d\n", GetIndent(indent+2), pin, (pin < MasterPins.size()) ? MasterPins[pin] : -1);
        }
    }
    for (pin = 0; pin < CCellInfo.size(); pin++)
        if (CCellInfo[pin] != NULL)
            CCellInfo[pin] -> DebugDump(file, indent+1);
    for (pin = 0; pin < AliasMaps.size(); pin++)
        if (AliasMaps[pin] != NULL)
            AliasMaps[pin] -> DebugDump(file, indent+1);
    TSMap.DebugDump(file, indent+1);
    PatSelect.DebugDump(file, indent+1);
    RepeatI.DebugDump(file, indent+1);
}

// ***************************************************************************** 
// RA_PatSelect class

RA_PatSelect::
RA_PatSelect(const ResAllocatorSlice &parent) : Parent(&parent), PSelIds(), Assignments(), PSelLocs(), PatSelValues(), HWMapping()
{
}

RA_PatSelect::
~RA_PatSelect()
{
}

static unsigned int PSEL_MASK =		0xF;
static unsigned int PSEL_PAT = 		0x8;
static unsigned int PSEL_DSP1 = 	0x9;
static unsigned int PSEL_REG1 = 	0xA;
static unsigned int PSEL_DSP2 = 	0xB;

static unsigned int gx_GetPSel(int loc, UTL::PatSelField field)
{
    switch(field) {
        case PatSelDSP:
        case PatSelSCANI:
            return PSEL_DSP1 << ((loc & 7) * 4);
        case PatSelREG:
            return PSEL_REG1 << ((loc & 7) * 4);
        case PatSelSCANO:
            return PSEL_DSP2 << ((loc & 7) * 4);
        case PatSelPAT:
        case PatSelAPG:
        case InvalidPatSel:
        default:
            return PSEL_PAT << ((loc & 7) * 4);
    }
    return 0;
}

static char gx_GetPSelChar(int loc, const std::vector<unsigned int> &data)
{
    int word = loc / 8;
    if ((word >= 0) && (word < data.size())) {
        unsigned bits = (data[word] >> ((loc & 0x7) * 4)) & PSEL_MASK;
        if (bits == PSEL_PAT)
            return 'P';
        if (bits == PSEL_DSP1)
            return 'D';
        if (bits == PSEL_REG1)
            return 'R';
        if (bits == PSEL_DSP2)
            return 'S';
    }
    return ' ';
}

// Prepare to Execute, get all software structures up to date
bool RA_PatSelect::
ExecPrep()
{
    UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
    if (ns.Valid()) {
        std::vector<int> OrigAssignments = Assignments;

        bool status = true;
        std::set<unsigned int> psels;
        const UTLDigitalSlice &slice = Parent -> GetSlice();
        int nwfcomps = Parent -> GetNumWFCompilers();
        for (int wfc = 0; wfc < nwfcomps; wfc++) {
            const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(wfc);
            UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
            if (wfcomp.Valid()) {
                std::set<unsigned int> wfc_psels;
                wfcomp.GetPatSelIdsBySlice(slice, wfc_psels);
                if (wfc_psels.size() > 0) {
                    std::set<unsigned int>::iterator start = wfc_psels.begin();
                    std::set<unsigned int>::iterator end = wfc_psels.end();
                    psels.insert(start, end);
                }
            }
        }
        std::vector<unsigned int> adds, dels;
        if (gx_CheckForChange(psels, PSelIds, adds, dels)) {
            int ii = 0, pin;
            int npins = Parent -> GetNumPins();
		// We want everything that is the same to stay where it is.
            for (ii = 0; ii < dels.size(); ii++) {
                int psel_index = UTLPatSelectSupport(dels[ii]).GetPatSelIdIndex();
                if ((psel_index >= 0) && (psel_index < Assignments.size())) {
                    int loc = Assignments[psel_index];
                    if (loc < PSelLocs.size())
                        PSelLocs[loc] = UTL_NULL_ID;
                    Assignments[psel_index] = -1;
                }
            }
            for (ii = 0; ii < adds.size(); ii++) {
                int loc = -1;
                UTLPatSelectSupport psel(adds[ii]);
                int psel_index = psel.GetPatSelIdIndex();		// This is a small number where adds contains large numbers
                if (psel.Valid() && (psel_index >= 0)) {
                    loc = PSelLocs.size();
                    for (int zz = 0; zz < PSelLocs.size(); zz++) {		// look for an open spot
                        if (PSelLocs[zz] == UTL_NULL_ID) {
                            loc = zz;
                            break;
                        }
                    }
                    if (psel_index >= Assignments.size())
                        Assignments.resize(psel_index + 1, -1);
                    Assignments[psel_index] = loc;
                    if (loc >= PSelLocs.size())
                        PSelLocs.resize(loc + 1, UTL_NULL_ID);
                    PSelLocs[loc] = adds[ii];
    			// Stuff the data into the assigned location
                    for (pin = 0; pin < npins; pin++) {
                        if (Parent -> ValidPin(pin)) {
                            UTL::PatSelField field = psel.GetPatternSelect(pin);
                            if (pin >= PatSelValues.size())
                                PatSelValues.resize(pin + 1);
                            int word = loc / 8;				// 8 locations per 32 bit word
                            if (word >= PatSelValues[pin].size())
                                PatSelValues[pin].resize(word + 1, 0);
                            PatSelValues[pin][word] = (PatSelValues[pin][word] & ~(PSEL_MASK << ((loc & 0x7) * 4))) | gx_GetPSel(loc, field);
                        }
                    }
                }
            }
            if (PSelLocs.size() > 256) {		// attempt compression
                std::vector<int> squeeze;
                for (ii = PSelLocs.size() - 1; ii >= 0; ii--)
                    if (PSelLocs[ii] == UTL_NULL_ID)
                        squeeze.push_back(ii);
                std::set<unsigned int> squeeze_ids;
                for (ii = 0; ii < squeeze.size(); ii++) {
                    int loc = squeeze[ii];
                    std::vector<unsigned int>::iterator its = PSelLocs.begin();
                    std::advance(its, loc);
                    PSelLocs.erase(its);
                    for (int zz = loc; zz < PSelLocs.size(); zz++) {
                        int psel_index = UTLPatSelectSupport(PSelLocs[zz]).GetPatSelIdIndex();
                        if ((psel_index >= 0) && (psel_index < Assignments.size()))
                            Assignments[psel_index] -= 1;
                        squeeze_ids.insert(PSelLocs[zz]);
                    }
                }
            }
            if (PSelLocs.size() > 256) {
		// At this time I don't expect that we will get anywhere close to the 256 location limit on PatternSelect. If
		// at some point we do, the only option is make the assignments per WFCompiler instead of per Pattern Namespace.
		// There should not be any opportunity for compression by value because the UTLPatSelectSupport does this by
		// design. .MED.
                char buff[4096];
                sprintf(buff, "Pattern Namespace %s requires %zd global Pattern Select locations. GX hardware is limited to %d per Pattern Namespace.",  
                    (const char *)Parent -> GetParentName(), PSelLocs.size(), 256);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                status = false;
            }
            PSelIds = psels;
		// Build the Mapping used for the DMA
            HWMapping.clear();
            SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
            std::vector<bool> done_flag(npins, false);
            for (pin = 0; pin < npins; pin++) {
                if (Parent -> ValidPin(pin) && (done_flag[pin] == false) && (PatSelValues[pin].size() > 0)) {
			// Look forward to find any other pins programmed the same way
                    LTXC::Core::Resource cres;
                    UTL::PinML pinml = UTL_GetPinMLFromPgid(pin);
                    utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                    cres += ipins.GetFilteredTesterBusResource();
                    done_flag[pin] = true;
                    for (int pi2 = pin + 1; pi2 < npins; pi2++) {
                        if (Parent -> ValidPin(pi2) && (done_flag[pi2] == false)) {
                            if ((PatSelValues[pi2].size() == PatSelValues[pin].size()) && (PatSelValues[pi2] == PatSelValues[pin])) {
                                pinml = UTL_GetPinMLFromPgid(pi2);
                                ipins = UTL_GetInternalPinML(pinml);
                                ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                                cres += ipins.GetFilteredTesterBusResource();
                                done_flag[pi2] = true;
                            }
                        }
                    }

                    for (Core::SegmentRsrcIter segItr(cres); !segItr.atEnd(); ++segItr)
                        HWMapping[(*segItr).currRegisterBus() -> getUid()].push_back(std::make_pair(pin, *segItr));
                }
            }
        }
        if (OrigAssignments != Assignments)
            Parent->IncPatternDataTransactionCount();
        return status;
    }
    return false;
}

class PatSelLoad : public LTXC::Cosmos::FutureData {
public:
    PatSelLoad(const std::vector<std::pair<int, LTXC::Core::Resource> > &res_info, const std::vector<std::vector<unsigned int> > &table_data);
    virtual void UserCode();
    void CheckForErrors();
private:
   const std::vector<std::pair<int, LTXC::Core::Resource> > &ResInfo;
   const std::vector<std::vector<unsigned int> > &TableData;  
   Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
   Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

   ~PatSelLoad(); 				// Only deletable by base class destroy method
    PatSelLoad(const PatSelLoad&);		// Disable
    PatSelLoad &operator=(const PatSelLoad&);	// Disable
};

PatSelLoad::
PatSelLoad(const std::vector<std::pair<int, LTXC::Core::Resource> > &res_info, const std::vector<std::vector<unsigned int> > &table_data) :
    FutureData(),
    ResInfo(res_info),
    TableData(table_data),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

PatSelLoad::
~PatSelLoad()
{
    // Intentionally left blank
}

void PatSelLoad::
UserCode()
{
    using namespace LTXC::PHX_GX1::SEG1::STG;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    bool runningInParent(&hwc == &_parContext);
    if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
        hwc.usDelay().clear();              // Clear any remnants from threads delay.
        if (_sites != hwc.getSites())
            Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
    }
    Core::DmaAccessBuffer access_buf(hwc.getRegister(), TableData.size());
    access_buf.clear();
    bool valid_to_exec = false;
    for (int ii = 0; ii < ResInfo.size(); ii++) {
        int pin = ResInfo[ii].first;
        if ((pin >= 0) && (pin < TableData.size()) && ResInfo[ii].second.siteAny()) {
            valid_to_exec = true;
            access_buf.setResource(ResInfo[ii].second);
            access_buf.write(PAT_SEL_P, 0);
            Cosmos::ConstArrayOfInt dmaArr((int *)(&(TableData[pin].at(0))), TableData[pin].size(), false);
            access_buf.postDmaWrite(PAT_SEL, dmaArr);
        }
    }
    if (valid_to_exec)
        access_buf.doDma();
}

void PatSelLoad::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in GX Pattern Select memory load");
    }
}

// Execute each section, load as needed into the hardware
bool RA_PatSelect::
Execute(int wfcomp)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::RA_PatSelect);
    if (HWMapping.size() > 0) {
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

        Cosmos::FutureData::ThreadPool::Reserve(HWMapping.size());
        Cosmos::ManagedObjectVector<PatSelLoad> thread_objs;
        for (std::map<int, std::vector<std::pair<int, LTXC::Core::Resource> > >::iterator it1 = HWMapping.begin(); it1 != HWMapping.end(); ++it1) {
            PatSelLoad *ptr = new PatSelLoad(it1 -> second, PatSelValues);
            thread_objs.push_back(ptr);
            ptr -> triggerExecution();
         }
         Cosmos::MicroSecDelay timeOut(1000000000);
         int ii;
         for (ii = 0; ii < thread_objs.size(); ++ii)
             thread_objs[ii] -> waitForDone(timeOut);
         for (ii = 0; ii < thread_objs.size(); ++ii)
            thread_objs[ii] -> CheckForErrors();
    }
    return true;
}

// Get the assignments for the Pattern Load driver
const std::vector<int> &RA_PatSelect::
GetAssignments() const
{
    return Assignments;
}

void RA_PatSelect::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sGX::RA_PatSelect has %zd PatSelect IDs\n", GetIndent(indent), PSelIds.size());
    for (std::set<unsigned int>::const_iterator it1 = PSelIds.begin(); it1 != PSelIds.end(); ++it1) {
        int psel_index = UTLPatSelectSupport(*it1).GetPatSelIdIndex();
        fprintf(file, "%sPatSelId %6d - Physical location %d\n", GetIndent(indent+1), *it1, (psel_index < Assignments.size()) ? Assignments[psel_index] : -1);
    }
    int npins = Parent -> GetNumPins();
    fprintf(file, "%sAddr   PSelID   Index  Pin Information (P = PVPG, D = DSP send / Scan Input, R = REG send, S = Scan Output)\n", GetIndent(indent+1));
    fprintf(file, "%s---- ---------- ----- ------------------------------------------------------------------------------------\n", GetIndent(indent+1));
    for (int ii = 0; ii < PSelLocs.size(); ii++) {
        if (PSelLocs[ii] != UTL_NULL_ID) {
            int psel_index = UTLPatSelectSupport(PSelLocs[ii]).GetPatSelIdIndex();
            fprintf(file, "%s%4d %10d %5d ", GetIndent(indent+1), ii, PSelLocs[ii], psel_index);
            for (int pin = 0; pin < npins; pin++)
                if (Parent -> ValidPin(pin))
                    fprintf(file, "%c", (pin < PatSelValues.size()) ? gx_GetPSelChar(ii, PatSelValues[pin]) : ' ');
            fprintf(file, "\n");
        }
    }
}

// ***************************************************************************** 
// RA_RPTI class

const int NumRPTILocs = 1024;

RA_RPTI::
RA_RPTI(const ResAllocatorSlice &parent) : Parent(&parent), Usage(), NewUsage(), Assignments(), Repeats(), IsDirty(true)
{
}

RA_RPTI::
~RA_RPTI()
{
}

// Submit repeat values for a Pattern
void RA_RPTI::
Submit(const std::map<unsigned int, std::vector<GX_RPTiVecInfo> > &repeats)
{
    std::map<unsigned int, std::vector<GX_RPTiVecInfo> >::const_iterator it1;
    for (it1 = repeats.begin(); it1 != repeats.end(); ++it1) {
        NewUsage[it1 -> first] += it1 -> second.size();		// We update NewUsage - the ExecPrep will compare the usage
        if (Usage.find(it1 -> first) == Usage.end())		// new repeat
            IsDirty = true;
    }
}


// Modify an existing repeat - return real location or -1 if location
// is not used. Use a repeat value of zero to unsubmit
int RA_RPTI::
Modify(unsigned int PatId, unsigned int repeat, unsigned int orig_repeat)
{
    if (IsDirty)
        ExecPrep();
    std::map<unsigned int, int>::iterator it1;
    if (repeat == orig_repeat) {			// easy way for them to find a repeat without causing an incremental change
        it1 = Assignments.find(repeat);
        if (it1 != Assignments.end())
            return it1 -> second;
    }
    std::map<unsigned int, unsigned int>::iterator it2;
    int loc = -1;
    if (orig_repeat > 0) {				// remove usage on original repeat
        it2 = Usage.find(orig_repeat);
        if (it2 != Usage.end()) {
            if (it2 -> second > 0) {
                it2 -> second--;
                if (it2 -> second < 1) {
							// if it has a single usage and that usage is changing we want to update the original location
                    it1 = Assignments.find(orig_repeat);
                    if (it1 != Assignments.end()) {
                        loc = it1 -> second;
                        Assignments.erase(it1);
                        Usage.erase(it2);
                        Repeats[loc] = 0;
                    }
                }
            }
        }
    }
    if (repeat > 0) {
        it2 = Usage.find(repeat);
        if (it2 != Usage.end()) {			// Existing repeat
            it1 = Assignments.find(repeat);
            if (it1 != Assignments.end()) {
                it2 -> second++;
                return it1 -> second;
            }
            else { throw std::runtime_error("Internal issue 1 in GX::RA_RPTI::Modify"); }
        }
			// new location
        if (loc < 0)
            loc = Repeats.size();
        if (loc > (NumRPTILocs - 10)) {			// This will get called in runtime, only slow down when necessary
		// Look for repeats where the usage is zero
            for (it2 = Usage.begin(); it2 != Usage.end(); ++it2) {
                if (it2 -> second < 1) {
                    it1 = Assignments.find(it2 -> first);
                    if (it1 != Assignments.end()) {
                        int loc = it1 -> second;
                        Repeats[loc] = 0;
                        Assignments.erase(it1);
                        Usage.erase(it2);
                    }
                }
            }
            for (int ii = 0; ii < Repeats.size(); ii++) {
                if (Repeats[ii] < 1) {
                    loc = ii;
                    break;
                }
            }
        }
        if (loc < NumRPTILocs) {
            Usage[repeat] = 1;
            Assignments[repeat] = loc;
            if (loc >= Repeats.size())
                Repeats.resize(loc + 1, 0);
            Repeats[loc] = repeat;
            UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
            if (ns.Valid()) {
			// Update the hardware for this addition
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                Core::Register &reg(hwc.getRegister());
                PinML pins = ns.GetPins(Parent -> GetSlice());
                if (pins.Valid()) {
                    utl_IPinML ipins = UTL_GetInternalPinML(pins);
                    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                    const Core::Resource &res(ipins.GetFilteredTesterBusResource());
                    for ( Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
                        reg.setResource(segItr.getFirstResourceItem());
                        reg.write(RPTI_MEM_P, loc);
                        reg.write(RPTI_MEM, repeat);
                    }
                }
            }
            return loc;
        }
        else {
            char buff[1024];
            sprintf(buff, "ModifyRepeat(%d): Pattern Namespace %s requires more large Repeats (values greater than %d) than will fit in hardware. Maximum supported per Namespace is %d, usage = %d.",
				repeat, (const char *)Parent -> GetParentName(), 1 << 20, NumRPTILocs, loc + 1);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return -1;
        }
    }
    return -1;
}



// Get the rpt value for the specified index of rptCount or 0xFFFFFFFF if index is not valid
unsigned int RA_RPTI::
GetRPTI(int repeat_index) const
{
    if (repeat_index >= Repeats.size()) return 0xFFFFFFFF;
    return Repeats[repeat_index];
}


// Prepare to Execute, get all software structures up to date
bool RA_RPTI::
ExecPrep()
{
    if (IsDirty || ((Repeats.size() > (NumRPTILocs - 10)) && (NewUsage.size() > 0))) {		// Do a much more thorough check for changes
	// Find any new repeats and any repeats that are no longer used and build a list of changes. We
	// want any existing repeat that is still in use to stay in the it's previous location.
        std::vector<unsigned int> adds, rems;
        std::map<unsigned int, unsigned int>::iterator it1, it2;
        for (it1 = NewUsage.begin(); it1 != NewUsage.end(); ++it1) {
            it2 = Usage.find(it1 -> first);
            if (it2 == Usage.end())			// new repeat
                adds.push_back(it1 -> first);
        }
        for (it1 = Usage.begin(); it1 != Usage.end(); ++it1) {
            it2 = NewUsage.find(it1 -> first);
            if (it2 == Usage.end())			// abandoned repeat
                rems.push_back(it1 -> first);
        }
	// Relocate any repeats above 1024 using abandoned locations
        std::map<unsigned int, int>::iterator it3;
        int num = Repeats.size();
        int ii;
        if ((Repeats.size() >= NumRPTILocs) && (rems.size() > 0)) {
            for (ii = Repeats.size() - 1; rems.size() > 0; ii--) {
                unsigned int rep = Repeats[ii];
                if (rep > 0) {
                    it3 = Assignments.find(Repeats[ii]);
                    if (it3 != Assignments.end()) {
                        int old_loc = it3 -> second;
                        Assignments.erase(it3);
                        it3 = Assignments.find(rems.back());
                        rems.pop_back();
                        if (it3 != Assignments.end()) {
                            int loc = it3 -> second;
                            Repeats[loc] = rep;
                            Repeats[ii] = 0;
                            Assignments[rep] = loc;
                        }
                    }
                }
                num--;
            }
        }
        if (num < Repeats.size())
            Repeats.resize(num);
	// Allocate locations for all new repeats, using the abandoned locations first
        for (ii = 0; ii < adds.size(); ii++) {
            int loc = Repeats.size();
            if (rems.size() > 0) {
                it3 = Assignments.find(rems.back());
                rems.pop_back();
                if (it3 != Assignments.end()) {
                    loc = it3 -> second;
                    Assignments.erase(it3);
                }
            }
            if (loc >= Repeats.size())
                Repeats.resize(loc + 1, 0);
            Repeats[loc] = adds[ii];
            Assignments[adds[ii]] = loc;
        }
	// clear out the remaining abandoned repeats
        for (ii = 0; ii < rems.size(); ii++) {
           it3 = Assignments.find(rems[ii]);
           if (it3 != Assignments.end()) {
               Repeats[it3 -> second] = 0;
               Assignments.erase(it3);
           }
        }
	// Clean up usage
        Usage = NewUsage;
        NewUsage.clear();
        IsDirty = false;
        if (Repeats.size() > NumRPTILocs) {
            char buff[1024];
            sprintf(buff, "Pattern Namespace %s requires more large Repeats (values greater than %d) than will fit in hardware. Maximum supported per Namespace is %d, usage = %zd.",
				(const char *)Parent -> GetParentName(), 1 << 20, NumRPTILocs, Repeats.size());
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return false;
        }
    }
    return true;
}

class RPTILoad : public LTXC::Cosmos::FutureData {
public:
    RPTILoad(const LTXC::Core::ResourceItem &res, const Cosmos::ConstArrayOfInt &data);
    virtual void UserCode();
    void CheckForErrors();
private:
   const LTXC::Core::Resource Res;
   const Cosmos::ConstArrayOfInt &Data;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

   ~RPTILoad(); 				// Only deletable by base class destroy method
    RPTILoad(const RPTILoad&);			// Disable
    RPTILoad &operator=(const RPTILoad&);	// Disable
};

RPTILoad::
RPTILoad(const LTXC::Core::ResourceItem &res, const Cosmos::ConstArrayOfInt &data) :
    FutureData(),
    Res(res),
    Data(data),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

RPTILoad::
~RPTILoad()
{
    // Intentionally left blank
}

void RPTILoad::
UserCode()
{
    using namespace LTXC::PHX_GX1::SEG1::STG;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    bool runningInParent(&hwc == &_parContext);
    if (!runningInParent) { // If current UserCode is NOT running in parent thread, make sure current thread sites are in-sync with parent thread sites (cached during constructor).
        hwc.usDelay().clear();              // Clear any remnants from threads delay.
        if (_sites != hwc.getSites())
            Core::ResourceManager::Reference().setCurrThreadSiteMask(_sites);
    }
    Core::Register &reg(hwc.getRegister());
    
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(Res);
            reg.write(RPTI_MEM_P, 0);
            reg.dmaWrite(RPTI_MEM, Data);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (Cosmos::DmaInterrupt &err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        LTXC::Cosmos::BaseException::clearException();
    }
}

void RPTILoad::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in GX RPTI memory load");
    }
}

// Execute each section, load as needed into the hardware
bool RA_RPTI::
Execute(int wfcomp)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::RA_RPTI);
    UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
    if (ns.Valid() && (Repeats.size() > 0)) {
        PinML pins = ns.GetPins(Parent -> GetSlice());
        if (pins.GetNumPins() > 0) {
            Cosmos::ManagedObjectVector<RPTILoad> thread_objs;
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            Cosmos::ConstArrayOfInt dmaArr((int *)(&(Repeats.at(0))), Repeats.size(), false);
            const Core::Resource &all_res(ipins.GetFilteredTesterBusResource());
            for ( Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr ) {
                RPTILoad *ptr = new RPTILoad(segItr.getFirstResourceItem(), dmaArr);
                thread_objs.push_back(ptr);
                ptr -> triggerExecution();
            }
            Cosmos::MicroSecDelay timeOut(1000000000);
            int ii;
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> waitForDone(timeOut);
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> CheckForErrors();
        }
    }
    return true;
}

// Access for real RPTI indexes for a specific Pattern
const std::map<unsigned int, int> &RA_RPTI::
GetAssignments() const
{
    return Assignments;
}

void RA_RPTI::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sGX::RA_RPTI uses %zd locations, IsDirty = %s\n", GetIndent(indent), Repeats.size(), IsDirty ? "true" : "false");
    for (int ii = 0; ii < Repeats.size(); ii++) {
        unsigned int rep = Repeats[ii];
        if (rep > 0) {
            std::map<unsigned int, unsigned int>::const_iterator it1 = Usage.find(rep);
            fprintf(file, "%sAddr %4d, Repeat %10d, Usage %d\n", GetIndent(indent+1), ii, rep, (it1 != Usage.end()) ? it1 -> second : 0);
        }
    }
}

// ***************************************************************************** 
// RA_CCellInfo class

RA_CCellInfo::
RA_CCellInfo(int pgid, const ResAllocatorSlice &parent) : 
		Parent(&parent), Pin(pgid), AliasMapId(UTL_NULL_ID), CellInfo(), GCellInfo(), 
		PatternData(), IsDirty(true), TransactionCount(-1), ScanUsed(false)
{
    UTLPatternNamespaceSupport ns = parent.GetNamespace();
    if (ns.Valid()) {
        UTLAliasMapSupport amap = ns.GetAliasMap(pgid);
        if (amap.Valid())
            AliasMapId = amap.GetID();
    }
    if (AliasMapId == UTL_NULL_ID)
        { throw std::runtime_error("Internal issue 1 in GX::RA_CCellInfo::RA_CCellInfo"); }
}

RA_CCellInfo::
~RA_CCellInfo()
{
}

// Checks if this info is compatible with another pin's info
bool RA_CCellInfo::
operator==(const RA_CCellInfo &ot) const
{
    if ((AliasMapId == ot.AliasMapId) && (CellInfo.size() == ot.CellInfo.size()) && (ScanUsed == ot.ScanUsed)) {
        for (int ii = 0; ii < CellInfo.size(); ii++)
            if (CellInfo[ii].size() != ot.CellInfo[ii].size())
                return false;
        for (int ii = 0; ii < CellInfo.size(); ii++)
            for (int zz = 0; zz < CellInfo[ii].size(); zz++)
               if (CellInfo[ii][zz] != ot.CellInfo[ii][zz])
                   return false;
        return true;
    }
    return false;
}

bool RA_CCellInfo::
operator!=(const RA_CCellInfo &ot) const
{
    return ((*this) == ot) ? false : true;
}

// Submit information, return index as handle
int RA_CCellInfo::
Submit(int wfcomp, const GXCellRecord &info, const std::set<unsigned int> &gcells)
{
    if ((wfcomp >= 0) && (info.WFTAliasGroup >= 0) && (info.AliasUsage != 0)) {
        if (info.WFTAliasGroup >= CellInfo.size())
            CellInfo.resize(info.WFTAliasGroup + 1);
        if (wfcomp >= CellInfo[info.WFTAliasGroup].size())
            CellInfo[info.WFTAliasGroup].resize(wfcomp + 1);
        CellInfo[info.WFTAliasGroup][wfcomp] = info;
        SubmitGCells(wfcomp, info.WFTAliasGroup, gcells);
	IsDirty = true;
        return info.WFTAliasGroup;
    }
    return -1;
}

// Remove information based off handle
bool RA_CCellInfo::
Unsubmit(int wfcomp, int wftaliasgroup)
{
    if ((wftaliasgroup >= 0) && (wftaliasgroup < CellInfo.size()) && (wfcomp >= 0) && (wfcomp < CellInfo[wftaliasgroup].size())) {
        CellInfo[wftaliasgroup][wfcomp].Zap(); 
        UnsubmitGCells(wfcomp, wftaliasgroup);
	IsDirty = true;
        return true;
    }
     return false;
}

void RA_CCellInfo::
SubmitGCells(int wfcomp, int wftaliasgroup, const std::set<unsigned int> &gcells)
{
    int nwords = ((Parent -> GetNumWFCompilers() + 31) / 32) + 1;		// one extra to store WFTAliasGroup identifer
    int bword = (wfcomp >> 5) + 1;
    int bit = (1 << (wfcomp & 0x1F));
    bool change = false;
    std::map<unsigned int, std::vector<int> >::iterator it2;
    for (std::set<unsigned int>::const_iterator it1 = gcells.begin(); it1 != gcells.end(); ++it1) {
        unsigned int gcellid = *it1;
        it2 = GCellInfo.find(gcellid);
        if (it2 == GCellInfo.end()) {
            std::vector<int> info(nwords, 0);
            info[0] = wftaliasgroup;
            info[bword] = bit;
            UTLGCellSupport gcell(gcellid);
            if (gcell.Valid())
                GCellInfo[gcell.GetID()] = info;
        }
        else {
            if (it2 -> second.size() < nwords)
                it2 -> second.resize(nwords, 0);
            it2 -> second[0] = wftaliasgroup;
            it2 -> second[bword] |= bit;
        }
    }
			// recompute Scan usage, needed for operator== method
    ScanUsed = false;
    for (it2 = GCellInfo.begin(); it2 != GCellInfo.end(); ++it2) {
        UTLGCellSupport gcell(it2 -> first);
        bool gcell_used = false;
        for (int ii = 1; ii < it2 -> second.size(); ii++)
            if (it2 -> second[ii] != 0)
                gcell_used = true;
        if (gcell.Valid() && gcell_used && gcell.IsScanCell()) {
            ScanUsed = true;
            break;
        }
    }
}

void RA_CCellInfo::
UnsubmitGCells(int wfcomp, int wftaliasgroup)
{
    int nwords = ((wfcomp + 31) / 32) + 1;
    int bword = (wfcomp >> 5) + 1;
    int mask = ~(1 << (wfcomp & 0x1F));
    for (std::map<unsigned int, std::vector<int> >::iterator it2 = GCellInfo.begin(); it2 != GCellInfo.end(); ++it2) {
        if ((nwords < it2 -> second.size()) && (it2 -> second[0] == wftaliasgroup))
            it2 -> second[bword] &= mask;
    }
}


static GXCellRecord GXCellNIL;

// Access to the GXCellRecords
const GXCellRecord &RA_CCellInfo::
GetInfo(int wfcomp, int wftaliasgroup) const
{
    if ((wftaliasgroup >= 0) && (wftaliasgroup < CellInfo.size()) && (wfcomp >= 0) && (wfcomp < CellInfo[wftaliasgroup].size()))
        return CellInfo[wftaliasgroup][wfcomp];
    return GXCellNIL;
}


// Get the largest WFTAliasGroupId on the specified pin
int RA_CCellInfo::
GetMaxWFTAliasGroup(int pin) const
{
    return CellInfo.size();
}


bool RA_CCellInfo::
GetAliasInfo(unsigned int &amapid, std::set<char> &alias_usage, bool &scan_in, bool &scan_out) const
{
    UTLAliasMapSupport amap(AliasMapId);
    if (amap.Valid()) {
        amapid = AliasMapId;
        alias_usage.clear();
        scan_in = false;
        scan_out = false;
        std::map<unsigned int, std::vector<int> >::const_iterator it1;
        for (it1 = GCellInfo.begin(); it1 != GCellInfo.end(); ++it1) {
            UTLGCellSupport gcell(it1 -> first);
            bool gcell_used = false;
            for (int ii = 1; ii < it1 -> second.size(); ii++)
                if (it1 -> second[ii] != 0)
                    gcell_used = true;
            if (gcell.Valid() && gcell_used) {
                char alias = gcell.GetAlias(Pin);
                if (alias != ' ') {
                    alias_usage.insert(alias);
                    if (gcell.IsScanCell()) {
                        UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(alias);
                        if (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_INPUT)
                            scan_in = true;
                        else if (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_OUTPUT)
                            scan_out = true;
                        else std::runtime_error("Internal issue 1 in GX::RA_CCellInfo::GetAliasInfo");
                    }
                }
            }
        }
        if (alias_usage.size() > 0)
            return true;
    }
    return false;
}

// Go through the CellInfo and return the union of the LSBits
int RA_CCellInfo::
GetLSSignature() const
{
    int ls_signature = 0;
    for (int ii = 0; ii < CellInfo.size(); ii++)
        for (int zz = 0; zz < CellInfo[ii].size(); zz++)
            if (CellInfo[ii][zz].Valid())
                ls_signature |= CellInfo[ii][zz].LSBits;
    return ls_signature;
}

const int RZClockId  = 1;
const int ROClockId  = 2;
const int RTCClockId = 3;
const int PCClockId  = 4;
const int NCClockId  = 5;
const int PosClockId = 6;
const int NegClockId = 7;
const int DOnClockId = 8;

static const char *gx_get_clockid_str(int id)
{
    switch(id) {
        case RZClockId:  return "RZ";
        case ROClockId:  return "RO";
        case RTCClockId: return "RC";
        case PCClockId:  return "PC";
        case NCClockId:  return "NC";
        case PosClockId: return "HL";
        case NegClockId: return "LH";
        case DOnClockId: return "On";
        default:         return "na";
    }
}

static const char *gx_get_clockid_user_str(int id)
{
    switch(id) {
        case RZClockId:  return "RZ Clock";
        case ROClockId:  return "RO Clock";
        case RTCClockId: return "NRZ/RC Clock";
        case PCClockId:  return "Pos Clock";
        case NCClockId:  return "Neg Clock";
        default:         return "";
    }
}

// Go through the CellInfo for specified WFTAliasGroupId and return Clock usage by WFCompiler.
// If specified WFTAliasGroupId is not used, the array will be empty.
std::vector<unsigned char> RA_CCellInfo::
GetClockUsage(int wagid) const
{
    std::vector<unsigned char> clock_usage;
    if ((wagid >= 0) && (wagid < CellInfo.size())) { 
        int nwfcomps = Parent -> GetNumWFCompilers();
        clock_usage.resize(nwfcomps, 0);
        for (int wfc = 0; wfc < CellInfo[wagid].size(); wfc++) {
            if (CellInfo[wagid][wfc].Valid()) {
                if (CellInfo[wagid][wfc].LSBits & WA_ClockRZ)
                    clock_usage[wfc] = RZClockId;
                else if (CellInfo[wagid][wfc].LSBits & WA_ClockRO)
                    clock_usage[wfc] = ROClockId;
                else if (CellInfo[wagid][wfc].LSBits & (WA_ClockNRZ | WA_ClockRTC))	// these two are compatible, NRZ is done by masking the return edge
                    clock_usage[wfc] = RTCClockId;
                else if (CellInfo[wagid][wfc].LSBits & WA_ClockCLK)
                    clock_usage[wfc] = PCClockId;
                else if (CellInfo[wagid][wfc].LSBits & WA_ClockCLKC)
                    clock_usage[wfc] = NCClockId;
            }
        } 
    }
    return clock_usage;
}

std::vector<unsigned char> RA_CCellInfo::
GetCompressClockUsage(int data, const std::vector<unsigned char> &usage) const
{
    std::vector<unsigned char> clock_usage;
    int nwfcomps = Parent -> GetNumWFCompilers();
    if (data == 256)
        clock_usage.resize(nwfcomps, DOnClockId);	// Fluff up the driver on so it can be compressed into
    else if (usage.size() > 0) {
        clock_usage.resize(nwfcomps, 0);
        for (int ii = 0; ii < usage.size(); ii++) {
            switch(usage[ii]) {
                case RZClockId:
                    clock_usage[ii] = (data == 1) ? PosClockId : DOnClockId;
                    break;
                case ROClockId:
                    clock_usage[ii] = (data == 0) ? NegClockId : DOnClockId;
                    break;
                case RTCClockId:
                    clock_usage[ii] = (data == 1) ? PosClockId : NegClockId;
                    break;
                case PCClockId:
                    clock_usage[ii] = PosClockId;
                    break;
                case NCClockId:
                    clock_usage[ii] = NegClockId;
                    break;
                default:
                    break;
            }
        }
    }
    return clock_usage;
}

static const int DashAliasDirection = UTLAliasMapSupport::UTL_AM_DIR_BOTH + 1;
static const int DashAliasData = 0;

// Will process the PatternData table. The mapping comes from the RA_AliasMap for the MasterPin
// representing this pin. The mappin is indexed by Alias character value and contains the one
// of eight assignment.
bool RA_CCellInfo::
ExecPrep(const RA_AliasMap &AM)
{
    if (IsDirty) {
        int ii = 0, wfc;
		// Find all the GCells that are used by at least one WFCompiler
        std::set<unsigned int> gcells;
        unsigned int max_gcell_id = 0;
        std::map<unsigned int, std::vector<int> >::iterator it1;
        for (it1 = GCellInfo.begin(); it1 != GCellInfo.end(); ++it1) {
            for (int ii = 1; ii < it1 -> second.size(); ii++) {
                if (it1 -> second[ii] != 0) {
                    gcells.insert(it1 -> first);
                    UTLGCellSupport gcell(it1 -> first);
                    int gcellid = gcell.GetCellId();
                    if (gcellid > max_gcell_id)
                        max_gcell_id = gcellid;
                    break;
                }
            }
        }
        PatternData.clear();
        PatternData.resize(max_gcell_id + 1, -1);
        if (AM.InClockMode) {			// WFFormat Clock
            std::set<unsigned int>::iterator it2;
            for (it2 = gcells.begin(); it2 != gcells.end(); ++it2) {
                UTLGCellSupport gcell(*it2);
                it1 = GCellInfo.find(*it2);
                UTLAliasMapSupport amap(AM.AliasMapId);
                if (amap.Valid() && gcell.Valid() && (it1 != GCellInfo.end()) && (it1 -> second.size() > 0)) {
                    int wagid = it1 -> second[0];
                    std::vector<unsigned char> clock_usage;
			// most of the time the one that the mapping points to will be correct so start with that
                    char alias = gcell.GetAlias(Pin);
                    UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(alias);
                    int dir = ainfo.AliasDirection;
                    if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS)
                        dir = DashAliasDirection;
                    if ((ainfo.AliasData >= 0) && (ainfo.AliasData < 256) && (dir == UTLAliasMapSupport::UTL_AM_DIR_INPUT))
                        clock_usage = GetClockUsage(wagid);
                    for (ii = 0; ii < AM.AliasInfo.size(); ii++) {
                        if ((AM.AliasInfo[ii].Data == ainfo.AliasData) && (AM.AliasInfo[ii].Direction == dir)) {
				// Need to compare Clock usage, can be subset
                            bool compatible = true;
                            if ((ainfo.AliasData >= 0) && (dir == UTLAliasMapSupport::UTL_AM_DIR_INPUT)) {
                                for (wfc = 0; wfc < clock_usage.size(); wfc++) {
                                    if ((clock_usage[wfc] > 0) && (AM.AliasInfo[ii].Clock[wfc] > 0) && (clock_usage[wfc] != AM.AliasInfo[ii].Clock[wfc])) {
                                        compatible = false;
                                        break;
                                    }
                                }
                            }
                            if (compatible) {
                                PatternData[gcell.GetCellId()] = AM.SlotAssignment[ii];
                                break;
                            }
                        }
                    }
                }
            }
            for (it2 = gcells.begin(); it2 != gcells.end(); ++it2) {		// go back and catch any non-clock information that did not get assigned yet
                UTLGCellSupport gcell(*it2);
                if (gcell.Valid()) {
                    char alias = gcell.GetAlias(Pin);
                    if ((alias > 0) && (alias < AM.AliasMapping.size()) && (PatternData[gcell.GetCellId()] < 0))
                        PatternData[gcell.GetCellId()] = AM.AliasMapping[alias];
                }
            }
        }
        else {					// WFFormat Normal
		// For each GCell, lookup the assignment and update the PatternData assignement
            for (std::set<unsigned int>::iterator it2 = gcells.begin(); it2 != gcells.end(); ++it2) {
                UTLGCellSupport gcell(*it2);
                if (gcell.Valid()) {
                    char alias = gcell.GetAlias(Pin);
                    if ((alias > 0) && (alias < AM.AliasMapping.size()))
                        PatternData[gcell.GetCellId()] = AM.AliasMapping[alias];
                    else
                        { throw std::runtime_error("Internal issue 4 in GX::RA_CCellInfo::ExecPrep"); }
                }
            }
        }
        IsDirty = false;
    }
    return true;
}

// Access for Pattern Load driver to get Pattern Data lookup.
// Indexed by GCell ID, contains one of eight assignment.
const std::vector<int> &RA_CCellInfo::
GetPatternData() const
{
    return PatternData;
}

static const char *gx_GetAliasChars(const UTLAliasMapSupport &amap, int alias_group_id, int64_t ausage)
{
    static std::string temp;
    temp = "";
    if (amap.Valid()) {
        char buff[70];
        int cnt = 0;
        int grp_idx = amap.GetAliasGroupIdIndex(alias_group_id);
        int nalias = (grp_idx >= 0) ? amap.GetNumAliases(grp_idx) : 0;
        if (nalias > 0) {
            for (int ii = 0; ii < 64; ii++) {
                if (ausage & ((int64_t)1 << ii)) {
                    UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(grp_idx, ii);
                    if (ainfo.Alias > 0)
                        buff[cnt++] = ainfo.Alias;
                }
            }
        }
        if (cnt > 0) {
            buff[cnt] = '\0';
            temp = buff;
        }
    }
    return temp.c_str();
}

void RA_CCellInfo::
DebugDump(FILE *file, int indent) const
{
    UTLAliasMapSupport amap(AliasMapId);
    fprintf(file, "%sGX::RA_CCellInfo: Pin %d, AliasMap %d (%s), ScanUsed = %s, IsDirty = %s\n", 
        GetIndent(indent), Pin, AliasMapId, (const char *)amap.GetParentName(), ScanUsed ? "true" : "false", IsDirty ? "true" : "false");
    fprintf(file, "%s%zd GCells:\n", GetIndent(indent+1), GCellInfo.size());
    fprintf(file, "%sGCellId Pat WFTAGId  0 - 31  32 - 63  64 - 95  96 - 127\n", GetIndent(indent+1));
    fprintf(file, "%s------- --- ------- -------- -------- -------- --------\n", GetIndent(indent+1));
    std::map<unsigned int, std::vector<int> >::const_iterator it1;
    for (it1 = GCellInfo.begin(); it1 != GCellInfo.end(); ++it1) {
        UTLGCellSupport gcell(it1 -> first);
        if (gcell.Valid()) {
            int loc = gcell.GetCellId();
            fprintf(file, "%s%7d %3d", GetIndent(indent+1), loc, (loc < PatternData.size()) ? PatternData[loc] : -1);
            for (int ii = 0; ii < it1 -> second.size(); ii++) {
                if (ii > 0)
                    fprintf(file, " %08X", it1 -> second[ii]);
                else
                    fprintf(file, " %7d", it1 -> second[ii]);
            }
            fprintf(file, "\n"); 
        }
    }
    fprintf(file, "%sCellInfo\n", GetIndent(indent+1));
    for (int ii = 0; ii < CellInfo.size(); ii++) {
        if (CellInfo[ii].size() > 0) {
            WFTAliasGroupId wagid(ii);
            UTLWFTNameSupport wft(wagid.GetWFTNameId());
            fprintf(file, "%sWFTAGId %7d, WFTName %20s, AliasGroupId %d\n", GetIndent(indent+2), ii, (const char *)wft.GetName(), wagid.GetAliasGroupId());
            for (int zz = 0; zz < CellInfo[ii].size(); zz++) 
                if (CellInfo[ii][zz].Valid())
                    fprintf(file, "%sWFComp %4d, WFTRow %7d, LSBits %08X, Aliases %s\n", GetIndent(indent+3), zz,
                        CellInfo[ii][zz].WFRowId, CellInfo[ii][zz].LSBits, gx_GetAliasChars(amap, wagid.GetAliasGroupId(), CellInfo[ii][zz].AliasUsage));
        }
    }
}

// ***************************************************************************** 
// RA_AliasMap class

RA_AliasMap::
RA_AliasMap(int master_pin, const ResAllocatorSlice &parent) : 
		Parent(&parent), MasterPin(master_pin), AliasMapId(UTL_NULL_ID), SlotAssignment(), NumWFComps(0),
		AliasUsage(), AliasInfo(), AliasMapping(), ScanInUsed(false), ScanOutUsed(false), IsDirty(true)
{
}

RA_AliasMap::
~RA_AliasMap()
{
}

bool RA_AliasMap::
operator==(const RA_AliasMap &ot)
{
    if ((AliasMapId == ot.AliasMapId) && (AliasInfo.size() == ot.AliasInfo.size()) && (AliasUsage == ot.AliasUsage))
        return true;
    return false;
}

bool RA_AliasMap::
operator!=(const RA_AliasMap &ot)
{
    return ((*this) == ot) ? false : true;
}

// Resolve Alias usage and insure it fits into the 8 format table locations, make assignments
struct AltDataAttributes {
    int Bit;
    int NRefs;
    int NData;
    int Ref[4];
};
static AltDataAttributes AltDataFieldsBits[] = { 
{ RA_AliasMap::DASHUsed,  1, 1, { 7, 0, 0, 0 } },		// Dash must be first becuase it must go into location 7
{ RA_AliasMap::SCANOUsed, 2, 4, { 4, 0, 0, 0 } },		// Scan Output has first precedence after dash because it requires up to 4 locations
{ RA_AliasMap::SCANIUsed, 4, 2, { 0, 2, 4, 6 } },
{ RA_AliasMap::DSPSIUsed, 4, 2, { 0, 2, 4, 6 } },
{ RA_AliasMap::REGSIUsed, 4, 2, { 0, 2, 4, 6 } },
{ RA_AliasMap::DSPSOUsed, 4, 2, { 6, 4, 2, 0 } },
{ RA_AliasMap::REGSOUsed, 4, 2, { 6, 4, 2, 0 } }
};

static int GetAltDataOffset(int data, int type)
{
    if (type == RA_AliasMap::SCANOUsed) {
        switch(data) {
            case 0:     return 0;
            case 1:     return 1;
            case 256:   return 3;
            default:    return 2;

        }
    }
    return (data & 1);
}

static const char *GetAliasString(const std::set<char> &aliases)
{
    static char buff[512];
    int num = 0;
    for (std::set<char>::const_iterator it1 = aliases.begin(); it1 != aliases.end(); ++it1) {
        if (num > 0)
            buff[num++] = ',';
        buff[num++] = *it1;
    }
    buff[num] = '\0';
    return buff;
}

static bool gx_clock_compatible(const std::vector<unsigned char> &u1, const std::vector<unsigned char> &u2)
{
	// Need to compare Clock usage, can be subset
    if ((u1.size() > 0) && (u2.size() > 0)) {
        for (int wfc = 0; wfc < u1.size(); wfc++)
            if ((u1[wfc] > 0) && (u2[wfc] > 0) && (u1[wfc] != u2[wfc]))
                return false;
    }
    return true;
}

static void gx_clock_merge(std::vector<unsigned char> &to, const std::vector<unsigned char> &from)
{
    if (to.size() > 0)
        for (int wfc = 0; wfc < to.size(); wfc++)
            if ((from[wfc] > 0) && (to[wfc] == 0))
                to[wfc] = from[wfc];
}

static const int FormatTableSize = 8;

bool RA_AliasMap::
ExecPrep(const RA_CCellInfo &CI, bool& modified)
{
    modified = false;
    UTLAliasMapSupport amap(AliasMapId);
    if (amap.Valid() && (AliasUsage.size() > 0)) {
        bool status = true;
        if (IsDirty || CI.IsDirty) {
            std::vector<int> SlotAssignmentOrig = SlotAssignment;
             
            IsDirty = true;		// need this in case we got here by CI.IsDirty
            int ii, wfc;
            AliasInfo.clear();
            InClockMode = false;
            std::set<char>::iterator it1;
            int ls_signature = CI.GetLSSignature();
            if (ls_signature & WA_ClockMask) {
		// Clock WFFormat mode
		// The GX hardware supports four possible clock states:
		//    Driver Off, Driver On, Positive Clock, Negative Clock 
		// The compile supports four formats:
		//    RZ, RO, NRZ, and RTC
		// The Alias structure is:
		//    MASK  -1 Data:	Driver Off.
		//    INPUT -1 Data:	Drive On.
		//    INPUT  0 Data:    Negative Clock for RO, NRZ, RTC, and CLKC. Driver On for RZ. Positive Clock for CLK.
		//    INPUT  1 Data:    Positive Clock for RZ, NRZ, RTC, and CLK. Driver On for RO. Negative Clock for CLKC.
		// The WFCompiler sends this intent over to the Resouce Allocator via the LSBits field of the GXCellRecord which is stored 
		// in the RA_CCellInfo::CellInfo member by WFTAliasGroupId. When in Clock mode the unique usage needs to be kept separated 
		// so a Clock mode pin can use up to 4 locations as shown above. This routine will allocate a slot in the 1 of 8 Format
		// Table for each unique usage of format with data and it will allocate a single slot each for driver off and driver on
		// as needed. The slot is programmed into the PatternData indexed by GCell index for each pin. Each WFCompiler will generate
		// the content of the FormatTable based on the definition of the clock waveform in their WaveformTables.
                InClockMode = true;
                std::map<unsigned int, std::vector<int> >::const_iterator it2;                
                for (it2 = CI.GCellInfo.begin(); it2 != CI.GCellInfo.end(); ++it2) {
                    UTLGCellSupport gcell(it2 -> first);
                    int wagid = (it2 -> second.size() > 0) ? it2 -> second[0] : -1;
                    if (gcell.Valid() && (wagid >= 0) && (wagid < CI.CellInfo.size())) {
                        char alias = gcell.GetAlias(CI.Pin);
                        UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(alias);
                        int loc = -1;
                        int dir = (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS) ? DashAliasDirection : ainfo.AliasDirection;
                        int data = (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS) ? DashAliasData : ainfo.AliasData;
                        std::vector<unsigned char> clock_usage;
                        if ((dir == UTLAliasMapSupport::UTL_AM_DIR_INPUT) && (ainfo.AliasData >= 0) && (ainfo.AliasData < 256))
                            clock_usage = CI.GetClockUsage(wagid);
                        for (ii = 0; ii < AliasInfo.size(); ii++) {
                            if ((AliasInfo[ii].Data == data) && (AliasInfo[ii].Direction == dir)) {
                                bool compatible = true;;
                                if ((clock_usage.size() > 0) && (AliasInfo[ii].Clock.size() > 0) && (gx_clock_compatible(AliasInfo[ii].Clock, clock_usage) == false))
                                    compatible = false;
                                if (compatible) {
                                    loc = ii;
                                    break;
                                }
                            }
                        }
                        if (loc < 0) {		// create a new entry
                            GX_AliasInfo gainfo;
                            gainfo.AliasUsage.insert(alias);
                            gainfo.Data = data;
                            gainfo.Direction = dir;
                            gainfo.MasterRow = -1;
                            gainfo.Clock = clock_usage;
                            gainfo.AltDataUsage = 0;
                            if (dir == DashAliasDirection)
                                gainfo.AltDataUsage = DASHUsed;
                            else if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                                gainfo.AltDataUsage = (ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? DSPSIUsed : DSPSOUsed;
                            else if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                                gainfo.AltDataUsage = (ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? REGSIUsed : REGSOUsed;
                            else if (ScanInUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_INPUT))
                                gainfo.AltDataUsage = SCANIUsed;
                            else if (ScanOutUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_OUTPUT))
                                gainfo.AltDataUsage = SCANOUsed;
                             AliasInfo.push_back(gainfo);
                        }                     
                        else {			// Merge information
                            AliasInfo[loc].AliasUsage.insert(alias);
					// Merge the clock usage
                            gx_clock_merge(AliasInfo[ii].Clock, clock_usage);
                            if (dir == DashAliasDirection)
                                AliasInfo[loc].AltDataUsage |= DASHUsed;
                            if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                                AliasInfo[loc].AltDataUsage |= ((ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? DSPSIUsed : DSPSOUsed);
                            else if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                                AliasInfo[loc].AltDataUsage |= ((ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? REGSIUsed : REGSOUsed);
                            else if (ScanInUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_INPUT))
                                AliasInfo[loc].AltDataUsage |= SCANIUsed;
                            else if (ScanOutUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_OUTPUT))
                                AliasInfo[loc].AltDataUsage |= SCANOUsed;
                        }
                    }
                }
            }
            else {
			// Normal WFFormat mode
			// Rebuild the alias info based on inputs that came from RA_CCellInfo (via Slice parent)
			// Sort the Alias characters based on content, Data, Direction, and Previous (dash) usage. Combine
                        // Alias characters together as needed (will be natural with alternative data usage).
                for (it1 = AliasUsage.begin(); it1 != AliasUsage.end(); ++it1) {
                    char alias = *it1;
                    UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(alias);
                    int loc = -1;
                    int dir = (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS) ? DashAliasDirection : ainfo.AliasDirection;
                    int data = (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS) ? DashAliasData : ainfo.AliasData;
                    for (ii = 0; ii < AliasInfo.size(); ii++) {
                        if ((AliasInfo[ii].Data == ainfo.AliasData) && (AliasInfo[ii].Direction == dir)) {
                            loc = ii;
                            break;
                        }
                    }
                    if (loc < 0) {		// create a new entry
                        GX_AliasInfo gainfo;
                        gainfo.AliasUsage.insert(alias);
                        gainfo.Data = data;
                        gainfo.Direction = dir;
                        gainfo.MasterRow = -1;
                        gainfo.Clock.clear();
                        if (dir == DashAliasDirection)
                            gainfo.AltDataUsage = DASHUsed;
                        else if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                            gainfo.AltDataUsage = (ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? DSPSIUsed : DSPSOUsed;
                        else if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                            gainfo.AltDataUsage = (ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? REGSIUsed : REGSOUsed;
                        else if (ScanInUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_INPUT))
                            gainfo.AltDataUsage = SCANIUsed;
                        else if (ScanOutUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_OUTPUT))
                            gainfo.AltDataUsage = SCANOUsed;
                        else
                            gainfo.AltDataUsage = 0;
                         AliasInfo.push_back(gainfo);
                    }
                    else {			// merge information
                        AliasInfo[loc].AliasUsage.insert(alias);
                        if (dir == DashAliasDirection)
                            AliasInfo[loc].AltDataUsage |= DASHUsed;
                        if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_DSPSEND)
                            AliasInfo[loc].AltDataUsage |= ((ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? DSPSIUsed : DSPSOUsed);
                        else if (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_REGSEND)
                            AliasInfo[loc].AltDataUsage |= ((ainfo.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) ? REGSIUsed : REGSOUsed);
                        else if (ScanInUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_INPUT))
                            AliasInfo[loc].AltDataUsage |= SCANIUsed;
                        else if (ScanOutUsed && (ainfo.ScanAliasDirection == UTLAliasMapSupport::UTL_AM_SCAN_DIR_OUTPUT))
                            AliasInfo[loc].AltDataUsage |= SCANOUsed;
                    }
                }
            }
		// Propagate DSPsend and REGsend to the data partners as needed
            for (ii = 0; ii < AliasInfo.size(); ii++) {
                if ((AliasInfo[ii].AltDataUsage & SendUsed) && (AliasInfo[ii].Data >= 0)) {
                   for (int zz = 0; zz < AliasInfo.size(); zz++) {
                       if ((zz != ii) && (AliasInfo[zz].Direction == AliasInfo[ii].Direction) && (AliasInfo[zz].Data >= 0) && gx_clock_compatible(AliasInfo[ii].Clock, AliasInfo[zz].Clock)) {
                           int data_diff = AliasInfo[ii].Data - AliasInfo[zz].Data;
                           if ((data_diff == -1) || (data_diff == 1)) {
                               AliasInfo[zz].AltDataUsage |= (AliasInfo[ii].AltDataUsage & SendUsed);
                               break;
                           }
                       }
                   }
                }
            }
            int num_master_rows = AliasInfo.size();
            bool error_done = false;
            if ((num_master_rows > FormatTableSize) && InClockMode) {
		// In 5.1.B6 we added compare to the clock mode which created a shortage of locations in the FormatTable. In the ruleset above, the
		// clock mode eats up FormatTable entries by separating the NRZ/RC, RZ, RO, CLK, and CLKC formats so they are each independent per
		// PatternSetup. But if we run out of locations in the FormatTable we need to be much more agressive. The opportunities are based
		// on reducing the clock formats to the one of four clock values (drive off, drive on, clock pos, clock neg):
		// Format	Data 0		Data 1
		// NRZ/RC:	clk neg		clk pos
		// RZ:		drv on		clk pos
		// RO:		clk neg		drv on
		// CLK:		clk pos		clk pos
		// CLKC:	clk neg		clk neg
		// So assuming the formats do not change between the PatternSetups for the same Alias characters (which is very possible) and that
		// the format is not used with Scan/DSPSend/REGSend (data 0 and 1 must be aligned on bit 0 of pattern) then this table can be used 
		// to compress the driver on with half of the RZ and RO, compress the NRZ with the other half of RZ and RO, compress the CLK into the 
		// NRZ/RC, the RZ, or itself, and compress the CLKC into the NRZ/RC, the RO, or itself.
		// There is also a potential for wastage due to the data pairing which can be removed if needed under these conditions.
		// Each row has the ability to point to another row as a master. So we can use the rules above and do another level of compression
		// and all slave rows will take on the assignment of the its master row after the assignments are made below. So we look for compression
		// and verify that the remaining number of master rows is 8 or less.

		// Go through the rows and find all the drive clock waveforms
                std::vector<int> dr_rows, comp_rows, lock_rows;
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    if (AliasInfo[ii].Direction == UTLAliasMapSupport::UTL_AM_DIR_INPUT) {
                        dr_rows.push_back(ii);
                        if (AliasInfo[ii].AltDataUsage == 0)
                            comp_rows.push_back(ii);		// Compressable
                        else
                            lock_rows.push_back(ii);
                    }
                }
                if ((num_master_rows - comp_rows.size()) <= FormatTableSize) {	// possibly can be compressed
			// Get the compress version of the clock usage
                    for (ii = 0; ii < dr_rows.size(); ii++) {
                        int dr_row = dr_rows[ii];
                        int data = AliasInfo[dr_row].Data;
                        AliasInfo[dr_row].HWClock = CI.GetCompressClockUsage(data, AliasInfo[dr_row].Clock);
                    }
			// Attempt to compress
                    std::vector<int> compressed_rows;
                    for (ii = 0; ii < comp_rows.size(); ii++) {
                        int row = comp_rows[ii];
                        if (AliasInfo[row].HWClock.size() > 0) {
                            for (int zz = 0; zz < lock_rows.size(); zz++) {
                                int lrow = lock_rows[zz];
                                if (AliasInfo[lrow].HWClock.size() > 0) {
                                    if (gx_clock_compatible(AliasInfo[lrow].HWClock, AliasInfo[row].HWClock)) {
                                        AliasInfo[row].MasterRow = lrow;
                                        compressed_rows.push_back(row);
                                        gx_clock_merge(AliasInfo[lrow].HWClock, AliasInfo[row].HWClock);
                                    }
                                }
                            }
                            if (AliasInfo[row].MasterRow < 0)
                                lock_rows.push_back(row);
                        }
                    }
                    num_master_rows -= compressed_rows.size();
                }
                if (num_master_rows > FormatTableSize) {		// Need comprehensive message due to the clock mode complexity
			// figure out alias rows with clock usage
                    std::vector<int> clock_rows, clock_flags; 
                    for (ii = 0; ii < AliasInfo.size(); ii++) {
                        if ((AliasInfo[ii].Direction == UTLAliasMapSupport::UTL_AM_DIR_INPUT) && (AliasInfo[ii].Clock.size() > 0)) {
                            int clkflgs = 0;
                            for (wfc = 0; wfc < AliasInfo[ii].Clock.size(); wfc++)
                                clkflgs |= (1 << AliasInfo[ii].Clock[wfc]);
                            clock_rows.push_back(ii);
                            clock_flags.push_back(clkflgs);
                        }
                    }
			// reduce clock rows to those with conflicting formats (not allowing compression)
                    std::vector<int> conflicting_rows; 
                    for (ii = 0; ii < clock_rows.size(); ii++) {
                        int nfmts = 0;
                        for (int zz = RZClockId; zz <= NCClockId; zz++)
                            if (clock_flags[ii] & (1 << zz))
                                nfmts++;
                        if (nfmts > 1)
                            conflicting_rows.push_back(clock_rows[ii]);
                    }
			// if there are conflicting alias rows, do a better error message by showing the WFCompilers that are conflicting
                    if (conflicting_rows.size() > 0) {
				// indexed by format, then by wfcid, set of clock alias characters
                        std::map<int, std::map<int, std::set<char> > > conflict_info;
                        for (ii = 0; ii < conflicting_rows.size(); ii++) {
                            int row = conflicting_rows[ii];
                            for (wfc = 0; wfc < AliasInfo[row].Clock.size(); wfc++)
                                if ((AliasInfo[row].Clock[wfc] >= RZClockId) && (AliasInfo[row].Clock[wfc] <= NCClockId))
                                    for (auto itz = AliasInfo[row].AliasUsage.begin(); itz != AliasInfo[row].AliasUsage.end(); ++itz)
                                        conflict_info[AliasInfo[row].Clock[wfc]][wfc].insert(*itz);
                        }
                        int num_errs = conflict_info.size();
                        std::string conflict_str;
                        for (auto it3 = conflict_info.begin(); it3 != conflict_info.end(); ++it3) {
                            std::stringstream str;
                            str << "Clock format " << gx_get_clockid_user_str(it3 -> first) << " usage: "; 
                            bool not_first1 = false;
                            for (auto it4 = it3 -> second.begin(); it4 != it3 -> second.end(); ++it4) {
                                if (not_first1)
                                    str << ", ";
                                const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(it4 -> first);
                                if (WFC != NULL)
                                    str << WFC -> GetParentName();
                                else
                                    str << "Unknown PatternSetup";
                                str << " (Alias ";
                                bool not_first2 = false;
                                for (auto it5 = it4 -> second.begin(); it5 != it4 -> second.end(); ++it5) {
                                    if (not_first2)
                                        str << ", ";
                                    str << *it5;
                                    not_first2 = true;
                                }
                                str << ")";
                                not_first1 = true;
                            }
                            str << std::endl;
                            conflict_str += str.str();
                        }
                        error_done = true;
                        status = false;
                        char buff[8192];
                        PinM Pin = UTL_GetPinMFromPgid(MasterPin);
                        sprintf(buff, "Pattern Namespace %s, Pin %s: %zd Alias characters (not counting any Alias using Reference Alias) used.\nGX hardware is limited to %d or less Alias configurations per pin per Namespace.\nThere is Clock Mode format usage between the PatternSetup objects that is preventing further optimization:\n%sRecommend separation of usage into multiple Namespaces based on common Clock Mode formats.", 
                            (const char *)Parent -> GetParentName(), (const char *)Pin.GetName(), AliasInfo.size(), FormatTableSize, conflict_str.c_str());
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                    }
                }
            }
            if ((num_master_rows > FormatTableSize) && (error_done == false)) {
			// The Alias compression above should result in the number of unique usages of Data, Direction, and Previous.
			// If it doesn't fit in the Format Table, we can't do it on GX.
                status = false;
                char buff[4096];
                PinM Pin = UTL_GetPinMFromPgid(MasterPin);
                sprintf(buff, "Pattern Namespace %s, Pin %s: %zd Alias characters (not counting any Alias using Reference Alias) used.\n GX hardware is limited to %d or less Alias configurations per pin per Namespace.",  
                    (const char *)Parent -> GetParentName(), (const char *)Pin.GetName(), AliasInfo.size(), FormatTableSize);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            }
            if (num_master_rows <= FormatTableSize) {
		// Make the location allocations
                std::vector<std::vector<int> > usage(sizeof(AltDataFieldsBits)/sizeof(AltDataFieldsBits[0]));		// number of possible AltDataFields values
			// Sort by usage
                for (ii = 0; ii < sizeof(AltDataFieldsBits)/sizeof(AltDataFieldsBits[0]); ii++)
                    for (int zz = 0; zz < AliasInfo.size(); zz++)
                        if ((AliasInfo[zz].MasterRow < 0) && (AliasInfo[zz].AltDataUsage & AltDataFieldsBits[ii].Bit))
                            usage[ii].push_back(zz);
			// work through the rules by precedence
                std::vector<int> slot_used_by(8, -1);
                SlotAssignment.clear();
		SlotAssignment.resize(AliasInfo.size(), -1);
                for (ii = 0; ii < sizeof(AltDataFieldsBits)/sizeof(AltDataFieldsBits[0]); ii++) {
                    int group_ref = -1/*, ref_row = -1*/;		// all of a type should be grouped together
                    for (int zz = 0; zz < usage[ii].size(); zz++) {
                        int aindex = usage[ii][zz];	// index into AliasInfo
                        if (SlotAssignment[aindex] >= 0) {	// This rule deals with multiple AltDataField rules on a single slot
                            if (group_ref < 0) {
                                group_ref = SlotAssignment[aindex];
                                //ref_row = aindex;
                            }
                            continue;
                        }
                        int offset = GetAltDataOffset(AliasInfo[aindex].Data, AltDataFieldsBits[ii].Bit);
                        int slot = -1;
                        if ((AltDataFieldsBits[ii].Bit == RA_AliasMap::SCANOUsed) && (group_ref >= 0))
                            slot = group_ref + offset;
                        if ((AltDataFieldsBits[ii].Bit != RA_AliasMap::SCANOUsed) && (slot < 0) && (AliasInfo[aindex].Data >= 0)) {		// look for existing data or data pair
                            int data = AliasInfo[aindex].Data;
                            int datap = data ^ 1;
                            for (int tr = 0; tr < AltDataFieldsBits[ii].NRefs; tr++) {
                                for (int offs = 0; offs < AltDataFieldsBits[ii].NData; offs++) {
                                    int slot_try = AltDataFieldsBits[ii].Ref[tr] + offs;
                                    int try_ainfo = slot_used_by[slot_try];
                                    if ((try_ainfo >= 0) && (AliasInfo[try_ainfo].Direction == AliasInfo[aindex].Direction) && 
                                        gx_clock_compatible(AliasInfo[try_ainfo].Clock, AliasInfo[aindex].Clock)) {
                                        if ((AliasInfo[try_ainfo].Data == data) || (AliasInfo[try_ainfo].Data == datap)) {
                                            slot = (slot_try & 0xFFFFE) | (data & 1);
                                            break;
                                        }
                                    }
                                }
                                if (slot >= 0)
                                    break;
                            }
                        }
                        if (slot < 0) {
                            for (int tr = 0; tr < AltDataFieldsBits[ii].NRefs; tr++) {				// try each reference slot
                                bool found = true;
                                int num = (usage.size() < AltDataFieldsBits[ii].NData) ? usage.size() : AltDataFieldsBits[ii].NData;
                                for (int offs = 0; offs < num; offs++) {
                                    int slot_try = AltDataFieldsBits[ii].Ref[tr] + offs;
                                    if ((slot_used_by[slot_try] >= 0) && 
                                            ((AliasInfo[slot_used_by[slot_try]].Data != AliasInfo[aindex].Data) || 
                                             (AliasInfo[slot_used_by[slot_try]].Direction != AliasInfo[aindex].Direction) ||
                                             (gx_clock_compatible(AliasInfo[slot_used_by[slot_try]].Clock, AliasInfo[aindex].Clock) == false))) {
                                       found = false;
                                       break;
                                    }
                                }
                                if (found) {
                                    slot = AltDataFieldsBits[ii].Ref[tr] + offset;
                                    if (group_ref < 0) {
                                       group_ref = AltDataFieldsBits[ii].Ref[tr];
                                       //ref_row = aindex;
                                    }
                                    break;
                                }
                            }
                        }
                        if (slot >= 0) {
                            if (slot_used_by[slot] < 0)
                                slot_used_by[slot] = aindex;
                            SlotAssignment[aindex] = slot;
                        }
                        else {				// Some sort of error condition
                            char buff[4096];
                            PinM Pin = UTL_GetPinMFromPgid(MasterPin);
                            sprintf(buff, "Pattern Namespace %s, Pin %s, Aliases %s: Reference Alias character usage too complex to fit in GX Format Table.",  
                                (const char *)Parent -> GetParentName(), (const char *)Pin.GetName(), GetAliasString(AliasInfo[aindex].AliasUsage));
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                            status = false;
                        }
                    }
                }
			// Find all data pairs and try to orient them on their data LSB
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    if ((SlotAssignment[ii] < 0) && (AliasInfo[ii].MasterRow < 0) && (AliasInfo[ii].Data >= 0)) {
                        			// See if I have a data partner
                        for (int zz = ii + 1; zz < AliasInfo.size(); zz++) {
                            if ((SlotAssignment[zz] < 0) && (AliasInfo[zz].MasterRow < 0) && (AliasInfo[zz].Direction == AliasInfo[ii].Direction) && 
                                ((AliasInfo[zz].Data & 0xFF00) == (AliasInfo[ii].Data & 0xFF00)) && 
                                ((AliasInfo[zz].Data & 0x1) != (AliasInfo[ii].Data & 0x1)) && gx_clock_compatible(AliasInfo[zz].Clock, AliasInfo[ii].Clock)) {
					// found my data pair, try to find a set of open, adjacent slots at 0, 2, 4, or 6
                                for (int es = 0; es < 8; es += 2) {
				    if ((slot_used_by[es] < 0) && (slot_used_by[es + 1] < 0)) {
                                        int ii_slot = es + (AliasInfo[ii].Data & 1);
                                        slot_used_by[ii_slot] = ii;
                                        SlotAssignment[ii] = ii_slot;
                                        int zz_slot = es + (AliasInfo[zz].Data & 1);
                                        slot_used_by[zz_slot] = zz;
                                        SlotAssignment[zz] = zz_slot;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
			// Fill in the rest anywhere that is open
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    if ((SlotAssignment[ii] < 0) && (AliasInfo[ii].MasterRow < 0)) {
                        int slot = -1;
                        for (int zz = 0; zz < 8; zz++) {
                            if (slot_used_by[zz] < 0) {
                                slot = zz;
                                break;
                            }
                        }
                        if (slot >= 0) {
                            slot_used_by[slot] = ii;
                            SlotAssignment[ii] = slot;
                        }
                        else { throw std::runtime_error("Internal issue 1 in GX::RA_AliasMap::ExecPrep"); }
                    }
                }
			// Transfer master row info to slave rows
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    if ((AliasInfo[ii].MasterRow >= 0) && (AliasInfo[ii].MasterRow < AliasInfo.size()))
                        SlotAssignment[ii] = SlotAssignment[AliasInfo[ii].MasterRow];
                }
			// Update AliasMapping variable
                AliasMapping.clear();
                AliasMapping.resize(128, -1);		// Allocate all visable characters pointing to no mapping
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    for (it1 = AliasInfo[ii].AliasUsage.begin(); it1 != AliasInfo[ii].AliasUsage.end(); ++it1)
                        AliasMapping[*it1] = SlotAssignment[ii];
                }
            }
            if (SlotAssignment != SlotAssignmentOrig)
                modified = true;
            if (status)
                IsDirty = false;
        }
        return status;
    }
    return false;
}



// Set the UTLAliasMapSupport assigned to this pin
void RA_AliasMap::
SetAliasMap(unsigned int id)
{
    if (id != AliasMapId) {
        AliasMapId = id;
        IsDirty = true;
    }
    if (Parent -> GetNumWFCompilers() != NumWFComps) {
        NumWFComps = Parent -> GetNumWFCompilers();
        IsDirty = true;
    }
}

// Set the Alias usage, will be called for each WFTAliasMapId
void RA_AliasMap::
SetUsage(const std::set<char> &alias_usage)
{
    if (alias_usage != AliasUsage) {
        AliasUsage = alias_usage;
        IsDirty = true;
    }
}

// Indicate if this pin has GCells for scan_in or scan_out
void RA_AliasMap::
SetScanUsage(bool scan_in, bool scan_out)
{
    if (scan_in != ScanInUsed) {
        ScanInUsed = scan_in;
        IsDirty = true;
    }
    if (scan_out != ScanOutUsed) {
        ScanOutUsed = scan_out;
        IsDirty = true;
    }
}


void RA_AliasMap::
DebugDump(FILE *file, int indent) const
{
    UTLAliasMapSupport amap(AliasMapId);
    fprintf(file, "%sGX::RA_AliasMap for pin %d, AliasMap %d (%s), IsDirty = %s, Aliases = %s\n", 
        GetIndent(indent), MasterPin, AliasMapId, (const char *)amap.GetParentName(), IsDirty ? "true" : "false", GetAliasString(AliasUsage));
    fprintf(file, "%s%zd Slots required:\n", GetIndent(indent+1), AliasInfo.size());
    int ii;
    for (ii = 0; ii < AliasInfo.size(); ii++) {
        int slot = (ii < SlotAssignment.size()) ? SlotAssignment[ii] : -1;
        fprintf(file, "%sRow %2d, Loc = %2d, MasterRow %2d, Data = %4d, Direction = %d, AltDataUsage = 0x%X, Aliases = %s\n",
            GetIndent(indent+2), ii, slot, AliasInfo[ii].MasterRow, AliasInfo[ii].Data, AliasInfo[ii].Direction, AliasInfo[ii].AltDataUsage, GetAliasString(AliasInfo[ii].AliasUsage));
        if (AliasInfo[ii].Clock.size() > 0) {
            if (AliasInfo[ii].HWClock.size() > 0) {
                fprintf(file, "%sClock = %s (%s)", GetIndent(indent+3), gx_get_clockid_str(AliasInfo[ii].Clock[0]), gx_get_clockid_str(AliasInfo[ii].HWClock[0]));
                for (int zz = 1; zz < AliasInfo[ii].Clock.size(); zz++)
                    fprintf(file, ", %s (%s)", gx_get_clockid_str(AliasInfo[ii].Clock[zz]), gx_get_clockid_str(AliasInfo[ii].HWClock[zz]));
            }
            else {
                fprintf(file, "%sClock = %s", GetIndent(indent+3), gx_get_clockid_str(AliasInfo[ii].Clock[0]));
                for (int zz = 1; zz < AliasInfo[ii].Clock.size(); zz++)
                    fprintf(file, ", %s", gx_get_clockid_str(AliasInfo[ii].Clock[zz]));
            }
            fprintf(file, "\n");
        }
    }
}

// ***************************************************************************** 
// RA_TimesetMap class

// The GX1 hardware has an 8 bits pointer for GTS (Global TimeSet) which provides
// 256 GTS but the SPEAR has only 64 LTS and a 6 bit pointer that is shared by all
// eight channels of the SPREAR. To compress any farther than the 64 GTS the usage
// of the Channels will have to be taken into consideration which will make the
// algorithm be sensitive to the PinMap of the program. We believe for multiple
// reasons that the GTS usage on GX1 will be much smaller than on preceeding testers
// so the POR is to do a allocation based of 64 GTS and only add the complex algorithm 
// if our assumptions on usage prove to be incorrect.

static unsigned int GX_NumHWGTS = 256;			// Hardware has 256 GTS locations
static unsigned int GX_NumGTS = 64;			// 64 GTS for now.
static unsigned int GX_NumLTS = 64;			// 64 LTS.

// ***************************************************************************** 

RA_TimesetMap::GTSInfo::
GTSInfo() : PLTSA(), LTSA(), GWids(), IsDirty(true)
{
}

RA_TimesetMap::GTSInfo::
GTSInfo(const RA_TimesetMap::GTSInfo &ot) : PLTSA(ot.PLTSA), LTSA(ot.LTSA), GWids(ot.GWids), IsDirty(ot.IsDirty)
{
}

RA_TimesetMap::GTSInfo &RA_TimesetMap::GTSInfo::
operator=(const RA_TimesetMap::GTSInfo &ot)
{
    PLTSA = ot.PLTSA;
    LTSA = ot.LTSA;
    GWids = ot.GWids;
    IsDirty = ot.IsDirty;
    return *this;
}

void RA_TimesetMap::GTSInfo::
Zap()
{
    PLTSA.clear();
    LTSA.clear();
    GWids.clear();
}


RA_TimesetMap::LTSAInfo::
LTSAInfo() : PVMap(), PLTSA(), LTSAMap(), LTSA()
{
}

RA_TimesetMap::LTSAInfo::
LTSAInfo(const RA_TimesetMap::LTSAInfo &ot) : PVMap(ot.PVMap), PLTSA(ot.PLTSA), LTSAMap(ot.LTSAMap), LTSA(ot.LTSA)
{
}

RA_TimesetMap::LTSAInfo &RA_TimesetMap::LTSAInfo::
operator=(const RA_TimesetMap::LTSAInfo &ot)
{ 
    PVMap = ot.PVMap;
    PLTSA = ot.PLTSA;
    LTSAMap = ot.LTSAMap;
    LTSA = ot.LTSA;
    return *this;
}


// ***************************************************************************** 

RA_TimesetMap::
RA_TimesetMap(const ResAllocatorSlice &parent) : 
		Parent(&parent), GWids(), GWidSums(), WFCUsed(), WFTAliasGroups(), GMap(), GWidAssignments(),
		LMap(), IsDirty(true), NeedFullResolve(true), Periods(), DisableCompression()
{
}

RA_TimesetMap::
~RA_TimesetMap()
{
}

// Submit a GWid based off wfcompiler index, return true upon change
bool RA_TimesetMap::
SubmitGWids(int wfcomp, const std::set<unsigned int> &gwids)
{
    if ((wfcomp >= WFCUsed.size()) || (WFCUsed[wfcomp] == false)) {
        WFCUsed.resize(Parent -> GetNumWFCompilers(), false);
        WFCUsed[wfcomp] = true;
        NeedFullResolve = true;
        IsDirty = true;
    }
    GWidSums.resize(wfcomp + 1, 0);		// make sure there is a valid sum for this WFCompiler
    std::set<unsigned int> new_gwids;
    std::map<unsigned int, std::vector<int> >::iterator it1;
    std::set<unsigned int>::const_iterator it2;
    std::set<unsigned int>::iterator it3;
    int offs = (wfcomp >> 5) + 1;		// First entry will be physical assignment
    int bit = (1 << (wfcomp & 0x1F));

	// Check for additional Gwid content for this WFCompiler
    for (it2 = gwids.begin(); it2 != gwids.end(); ++it2) {
        it1 = GWids.find(*it2);
        if (it1 == GWids.end())
            new_gwids.insert(*it2);
        else {
            if ((offs >= it1 -> second.size()) || ((it1 -> second[offs] & bit) == 0)) {
                if (offs >= it1 -> second.size())
                    it1 -> second.resize(offs + 1, 0);
                new_gwids.insert(*it2);
                it1 -> second[offs] |= bit;
            }
        }
    }
	// Check for removed Gwid content
    std::set<unsigned int> del_gwids;
    for (it1 = GWids.begin(); it1 != GWids.end(); ++it1) {
        it2 = gwids.find(it1 -> first);
        if (it2 == gwids.end()) {
            if ((offs < it1 -> second.size()) && (it1 -> second[offs] & bit)) {
                del_gwids.insert(it1 -> first);
            }
        }
    }
	// Decide if there is any incremental change needed
    if ((new_gwids.size() > 0) || (del_gwids.size() > 0)) {
	// See if the change can be done immediately or if we need a full re-resolve. A full
	// re-resolve will cause Patterns to be reloaded.
	// Update the dirty structures
        IsDirty = true;
        for (it2 = new_gwids.begin(); it2 != new_gwids.end(); ++it2) {
            it1 = GWids.find(*it2);
            if (it1 == GWids.end()) {
                int loc = -1;
                std::vector<int> ginfo(offs + 1, 0);
                ginfo[0] = loc;
                ginfo[offs] = bit;
                GWids[*it2] = ginfo;
            }
            else {
                it1 -> second.resize(offs + 1, 0);
                it1 -> second[offs] |= bit;
            }
        }
        bool need_cleanup = false;
        for (it2 = del_gwids.begin(); it2 != del_gwids.end(); ++it2) {
            it1 = GWids.find(*it2);
            if (it1 != GWids.end()) { 
                it1 -> second[offs] &= ~bit;
                need_cleanup = true;
            }
            else { throw std::runtime_error("Internal issue 1 in GX::RA_TimesetMap::SubmitGwids"); }
        }
        if (need_cleanup) {
            std::set<unsigned int> gwids2delete;
            for (it1 = GWids.begin(); it1 != GWids.end(); ++it1) {
                bool delete_it = true;
                for (int zz = 1; zz < it1 -> second.size(); zz++)
                    if (it1 -> second[zz] != 0)
                        delete_it = false;
                if (delete_it)
                    gwids2delete.insert(it1 -> first);
            }
            for (it2 = gwids2delete.begin(); it2 != gwids2delete.end(); ++it2) {
                it1 = GWids.find(*it2);
                if (it1 != GWids.end())
                    GWids.erase(it1);
            }
        }
        return true;
    }
    return false;
}

// Submit a Period Expression based on WFTName
void RA_TimesetMap::
SubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname, const UTL::Expression &period, bool disable_compression)
{
    if (wftname.Valid() && period.Valid()) {
        int nid = wftname.GetID();
        if (nid >= Periods.size())
            Periods.resize(nid + 1);
        if (wfcomp >= Periods[nid].size())
            Periods[nid].resize(wfcomp+1, UTL_VOID);
        Periods[nid][wfcomp] = period;
        if (nid >= DisableCompression.size())
            DisableCompression.resize(nid + 1);
        int offs = wfcomp / 32;
        if (offs >= DisableCompression[nid].size())
            DisableCompression[nid].resize(offs + 1, 0);
        if (disable_compression)
            DisableCompression[nid][offs] |= (1 << (wfcomp & 0x1F));
        else
            DisableCompression[nid][offs] &= ~(1 << (wfcomp & 0x1F));
        IsDirty = true;
     }
}

// Unsubmit a Period
bool RA_TimesetMap::
UnsubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname)
{
    if (wftname.Valid()) {
        int nid = wftname.GetID();
        if ((nid < Periods.size()) && (wfcomp < Periods[nid].size()) && (Periods[nid][wfcomp].Valid())) {
            Periods[nid][wfcomp] = UTL_VOID;
            int offs = wfcomp / 32;
            if ((nid < DisableCompression.size()) && (offs < DisableCompression[nid].size()))
                DisableCompression[nid][offs] &= ~(1 << (wfcomp & 0x1F));
            return true;
        }
    }
    return false;
}

// Clear all submissions for a specified wfcompiler
void RA_TimesetMap::
Clear(int wfcomp)
{
    if ((wfcomp >= 0) && (wfcomp < WFCUsed.size()) && WFCUsed[wfcomp]) {
        int ii;
        int offs = (wfcomp >> 5) + 1;		// First entry will be physical assignment
        int bit = (1 << (wfcomp & 0x1F));
    	// clear Period structures
        for (ii = 0; ii < Periods.size(); ii++) {
            if ((wfcomp < Periods[ii].size()) && (Periods[ii][wfcomp].Valid())) {
                Periods[ii][wfcomp] = UTL_VOID;
                IsDirty = true;
            }
        }
        int offs2 = wfcomp / 32;
        int mask = ~(1 << (wfcomp & 0x1F));
        for (ii = 0; ii < DisableCompression.size(); ii++)
            if (offs2 < DisableCompression[ii].size())
                DisableCompression[ii][offs2] &= mask;
    	// clear GWid structures
        for (std::map<unsigned int, std::vector<int> >::iterator it1 = GWids.begin(); it1 != GWids.end(); ++it1) {
            if (offs < it1 -> second.size()) {
                if (it1 -> second[offs] & bit) {
                    it1 -> second[offs] &= ~bit;
                    int loc = it1 -> second[0];
                    if ((loc >= 0) && (loc < GMap.size()))
                        GMap[loc].IsDirty = true;
                    IsDirty = true;
                } 
            }
        }
        WFCUsed[wfcomp] = false;
    }
}

void RA_TimesetMap::
ForceFullResolve()
{
    NeedFullResolve = true;
    IsDirty = true;
}

// Clear or reset all the output variables.
void RA_TimesetMap::
ResetOutput()
{
    GWidSums.clear();
    WFTAliasGroups.clear();
    GMap.clear();
    GWidAssignments.clear();
    LMap.clear();
}

static const int DashTimesetNumber = 255;

// 
bool RA_TimesetMap::
DoFullLTSAResolve(const std::vector<RA_CCellInfo *> &cell_info, const std::vector<int> &pins, int &max_gwid, int &max_wft, std::set<unsigned int> &wfts, std::vector<std::vector<int> > &wftags, std::vector<LTSAInfo> &lmap)
{
    UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
    max_gwid = -1;
    max_wft = -1;
    wfts.clear();
    wftags.clear();
    lmap.clear();
    if (ns.Valid()) {
        bool status = true;

	// Find the largest GWid used
        std::map<unsigned int, std::vector<int> >::iterator git;
        for (git = GWids.begin(); git != GWids.end(); ++git) {
            int gwid_index = UTLGWidSupport(git -> first).GetCellId();
            if (gwid_index > max_gwid)
                max_gwid = gwid_index;
        }
        int npins = Parent -> GetNumPins();
        int ii, pin;

	// Build wftags array.
	// This will contain the WFTAliasGroupId assignment for each WFTNameSupport of each Master Pin
        wftags.resize(max_gwid + 1);
        for (git = GWids.begin(); git != GWids.end(); ++git) {
            UTLGWidSupport gwid(git -> first);
            if (gwid.IsPeriodDash())
                continue;
            if (gwid.Valid()) {
               int gwid_index = gwid.GetCellId();
               UTLWFTNameSupport wft = gwid.GetWFTName();
               if (wft.Valid()) {
                   unsigned int wftid = wft.GetID();
                   wfts.insert(wftid);			// cache the set of UTLWFTNameSupport instances for later
                   if ((max_wft < 0) || (wftid > max_wft))
                       max_wft = wftid;
                   wftags[gwid_index].resize(npins);
                   for (pin = 0; pin < pins.size(); pin++) {
                       int alias_id = gwid.GetAliasGroupId(pins[pin]);
                       if (alias_id >= 0) {
                           WFTAliasGroupId wag(wftid, alias_id);
                           wftags[gwid_index][pins[pin]] = (int)wag;
                       }
                       else { throw std::runtime_error("Internal issue 2 in GX::RA_TimesetMap::DoFullLTSAResolve"); }
                   }
               }
            }
            else { throw std::runtime_error("Internal issue 1 in GX::RA_TimesetMap::DoFullLTSAResolve"); }
        }

        lmap.resize(WFCUsed.size());
        for (int wfc = 0; wfc < WFCUsed.size(); wfc++) {
            if (WFCUsed[wfc]) {
		// Set initial PVMap and PLTSA - should only contain valid Periods
                int offs = wfc / 32;
                int bit = 1 << (wfc & 0x1F);
                lmap[wfc].PLTSA.resize(max_wft + 1, -1);
                std::set<unsigned int>::iterator wftit;
                for (wftit = wfts.begin(); wftit != wfts.end(); ++wftit) {
                    unsigned int wftid = *wftit;
                    if ((wftid < Periods.size()) && (wfc < Periods[wftid].size()) && Periods[wftid][wfc].Valid()) {
                        if (wftid >= DisableCompression.size())			// insure that DisableCompression is in sync with Periods variable
                            DisableCompression.resize(wftid + 1);
                        if (offs >= DisableCompression[wftid].size())
                            DisableCompression[wftid].resize(offs + 1, 0);
                        int slot = lmap[wfc].PVMap.size();
                        if ((DisableCompression[wftid][offs] & bit) == 0) {
                            for (ii = 0; ii < lmap[wfc].PVMap.size(); ii++) {
                                bool good = true;
                                for (int zz = 0; zz < lmap[wfc].PVMap[ii].size(); zz++) {
                                    unsigned int owft = lmap[wfc].PVMap[ii][zz];
                                    if ((DisableCompression[wftid][offs] & bit) || (Periods[wftid][wfc].SameComposition(Periods[owft][wfc]) == false)) {
                                        good = false;
                                        break;
                                    }
                                }
                                if (good) {
                                    slot = ii;
                                    break;
                                }
                            }
                        }
                        if (slot >= lmap[wfc].PVMap.size()) {
                            std::vector<unsigned int> temp(1, wftid);
                            lmap[wfc].PVMap.push_back(temp);
                        }
                        else
                            lmap[wfc].PVMap[slot].push_back(wftid);
                        lmap[wfc].PLTSA[wftid] = slot;
                    }
                }
                if (lmap[wfc].PVMap.size() > GX_NumLTS) {
                    char buff[4096];
                    const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(wfc);
                    UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
                    sprintf(buff, "PatternSetup %s requires %zd Period Timesets. GX hardware supports %d Period Timesets per PatternSetup.",  
                                (const char *)wfcomp.GetParentName(), lmap[wfc].PVMap.size(), GX_NumLTS);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                    status = false;
                }

                std::map<unsigned int, std::vector<int> >::iterator git;
                lmap[wfc].LTSAMap.resize(npins);
                lmap[wfc].LTSA.resize(npins);
                for (int pin = 0; pin < npins; pin++) {
                    if (Parent -> GetMasterPin(pin) == pin) {
			// Set LTSAMap and LTSA, compress by value as we go along
                        int max_wagid = -1;
                        for (git = GWids.begin(); git != GWids.end(); ++git) {
                            UTLGWidSupport gwid(git -> first);
                            if (gwid.IsPeriodDash() == false) {
                                 int gwid_index = gwid.GetCellId();
                                 int wagid = wftags[gwid_index][pin];
                                 if (wagid > max_wagid)
                                     max_wagid = wagid;
                            }
                        }
                        lmap[wfc].LTSA[pin].resize(max_wagid + 1, -1);
                        for (git = GWids.begin(); git != GWids.end(); ++git) {
                            UTLGWidSupport gwid(git -> first);
                            if (gwid.IsPeriodDash())
                                continue;
                            int gwid_index = gwid.GetCellId();
                            int wagid = wftags[gwid_index][pin];
                            if (wagid >= 0) {
                                const GXCellRecord &CR = cell_info[pin] -> GetInfo(wfc, wagid);
                                if (CR.Valid())  {
					// try to optimize the new entry into existing entries for this pin
                                    int slot = lmap[wfc].LTSAMap[pin].size();
                                    for (ii = 0; ii < lmap[wfc].LTSAMap[pin].size(); ii++) {
                                        bool good = true;
                                        for (int zz = 0; zz < lmap[wfc].LTSAMap[pin][ii].size(); zz++) {
                                            int owagid = lmap[wfc].LTSAMap[pin][ii][zz];
                                            const GXCellRecord &OCR = cell_info[pin] -> GetInfo(wfc, owagid);
                                            if ((CR.PatUsageCompatible(OCR) == false) || (UTLWFCompilerSupport::WFTableRowCompatible(CR.WFRowId, OCR.WFRowId) == false)) {
                                                good = false;
                                                break; 
                                            }
                                        }
                                        if (good) {					// Compresses by value
                                            slot = ii;
                                            break;
                                        }
                                    }
                                    if (slot >= lmap[wfc].LTSAMap[pin].size()) {	// new entry
                                        std::vector<int> temp(1, wagid);
                                        lmap[wfc].LTSAMap[pin].push_back(temp);
                                    }
                                    else
                                        lmap[wfc].LTSAMap[pin][slot].push_back(wagid);
                                    lmap[wfc].LTSA[pin][wagid] = slot;
                                }
                            }
                        }
                        if (lmap[wfc].LTSAMap[pin].size() > GX_NumLTS) {
                            char buff[4096];
                            const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(wfc);
                            UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
                            PinM Pin = UTL_GetPinMFromPgid(pin);
                            sprintf(buff, "PatternSetup %s, Pin %s requires %zd Local Timesets. GX hardware supports %d Local Timesets per PatternSetup.",  
                                (const char *)wfcomp.GetParentName(), (const char *)Pin.GetName(), lmap[wfc].LTSAMap[pin].size(), GX_NumLTS);
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                            status = false;
                       }
                    }
                }
            }
        }
        return status;
    }
    return false;
}


// DoFullResolve is called so all previous usage can be abandoned and the resolve can focus 
// on the best approach given the full set of usage. This is called upon the first ExecPrep 
// and upon atomic changes.
bool RA_TimesetMap::
DoFullResolve(const std::vector<RA_CCellInfo *> &cell_info, bool disable_all_comp)
{
    UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
    if (ns.Valid()) {
        bool status = true;
        
        std::vector<int> origGwidAssignments = GWidAssignments;
	ResetOutput();
        int ii = 0, pin = 0, wfc = 0;
        std::map<unsigned int, std::vector<int> >::iterator git;
	// Build a local array of the valid pins
        std::vector<int> pins;
        int npins = Parent -> GetNumPins();
        for (int pin = 0; pin < npins; pin++)
            if (Parent -> ValidPin(pin) && (pin < cell_info.size()) && (cell_info[pin] != NULL))
                pins.push_back(pin);

        int max_gwid = -1, max_wft = -1;
        std::set<unsigned int> wfts;

	// Process the period and pin LTSA information
        if (DoFullLTSAResolve(cell_info, pins, max_gwid, max_wft, wfts, WFTAliasGroups, LMap) == false)
            status = false;
        
        bool has_dash = false;

	// Set inital VMap
	// This is indexed by physical location and contains list of GWids for that location
        GWidAssignments.resize(max_gwid + 1, -1);
        for (git = GWids.begin(); git != GWids.end(); ++git) {
            UTLGWidSupport gwid(git -> first);
            if (gwid.IsPeriodDash()) {
                has_dash = true;
                continue;
            }
            if (gwid.Valid()) {
                int slot = GMap.size();
                GMap.push_back(GTSInfo());
                GTSInfo &GI = GMap[slot];
                GI.GWids.insert(git -> first);
                GWidAssignments[gwid.GetCellId()] = slot;
                UTLWFTNameSupport wft = gwid.GetWFTName();
                if (wft.Valid()) {
                    unsigned int wftid = wft.GetID();
                    GI.PLTSA.resize(WFCUsed.size());
                    for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                        if (WFCUsed[wfc])
                            GI.PLTSA[wfc] = (wft.GetID() < LMap[wfc].PLTSA.size()) ? LMap[wfc].PLTSA[wft.GetID()] : -1;
                    GI.LTSA.resize(WFCUsed.size());
                    for (int pi = 0; pi < pins.size(); pi++) {
                        pin = pins[pi];
                        int mp = Parent -> GetMasterPin(pin);
                        WFTAliasGroupId wag(wftid, gwid.GetAliasGroupId(pin));
                        int wagid = (int)wag;
                        if (wagid >= 0) {                
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                if (WFCUsed[wfc]) {
                                    if (GI.LTSA[wfc].size() < npins)
                                        GI.LTSA[wfc].resize(npins, -1);
                                    GI.LTSA[wfc][pin] = (wagid < LMap[wfc].LTSA[mp].size()) ? LMap[wfc].LTSA[mp][wagid] : -1;
                                }
                            }
                        }
                        else
                            { throw std::runtime_error("Internal issue 5 in GX::RA_TimesetMap::DoFullResolve"); }
                    }
                }
                else
                    { throw std::runtime_error("Internal issue 4 in GX::RA_TimesetMap::DoFullResolve"); }
            }
            else
                { throw std::runtime_error("Internal issue 3 in GX::RA_TimesetMap::DoFullResolve"); }
        }

	// Compress GWid usage
	// To compress on GX the Period and the GWid content must be compatible between locations. The rules are:
	// 	Compress by subset / superset.
	// 	Compress by exclusive usage (between WFCompilers).

	// Compress by subset / superset
	// In this pass we only process GWids that have WFCompiler intersections. This should find places where
	// the customer re-used a WaveformTable or copied the WaveformTable content. There is additional opportunity
	// because we compressed the PTSA / LTSA usage above. This is needed because it is the only way to reduce
	// the GTS usage within a single WFCompiler. We want this done before looking for multual exclusive usage
	// between the WFCompilers so the algorithm does not thrash.
        std::set<unsigned int>::iterator it1;
        for (ii = 0; ii < GMap.size(); ii++) {
            if (GMap[ii].GWids.size() > 0) {	// This will be cleared upon compression
                for (int zz = ii + 1; zz < GMap.size(); zz++) {
                    if (GMap[zz].GWids.size() > 0) {	// This will be cleared upon compression
                        bool good = disable_all_comp ? false : true;
			// Test PLTSA first - fastest to preclude (single versus per pin)
			// If there is not a valid PLTSA on a WFCompiler for this GWid, then there will not be pin content either
                        int intersects = 0;
                        for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                            if (WFCUsed[wfc]) {
                                if ((GMap[ii].PLTSA[wfc] >= 0) && (GMap[zz].PLTSA[wfc] >= 0)) {
                                    if (GMap[ii].PLTSA[wfc] != GMap[zz].PLTSA[wfc]) {
                                        good = false;
                                        break;
                                    }
                                    intersects++;
                                }
                            }
                        }
                        if (intersects < 1)
                            good = false;			// We want to postpone exclusive compression to a final stage - otherwise this algorithm will thrash
    			// Test LTSA second
                        if (good) {
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                if ((WFCUsed[wfc]) && (wfc < GMap[ii].LTSA.size()) && (wfc < GMap[zz].LTSA.size())) {
                                    for (pin = 0; pin < pins.size(); pin++) {
                                        if ((GMap[ii].LTSA[wfc][pins[pin]] >= 0) && (GMap[zz].LTSA[wfc][pins[pin]] >= 0) && (GMap[ii].LTSA[wfc][pins[pin]] != GMap[zz].LTSA[wfc][pins[pin]])) {
                                            good = false;
                                            break;
                                        }
                                    }
                                }
                                if (good == false)
                                    break;
                            }
                        }
			// Merge as needed
                        if (good) {
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                                if (WFCUsed[wfc] && (GMap[ii].PLTSA[wfc] < 0) && (GMap[zz].PLTSA[wfc] >= 0))
                                    GMap[ii].PLTSA[wfc] = GMap[zz].PLTSA[wfc];
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                                if ((WFCUsed[wfc]) && (wfc < GMap[ii].LTSA.size()) && (wfc < GMap[zz].LTSA.size()))
                                    for (pin = 0; pin < pins.size(); pin++)
                                        if ((GMap[ii].LTSA[wfc][pins[pin]] < 0) && (GMap[zz].LTSA[wfc][pins[pin]] >= 0))
                                            GMap[ii].LTSA[wfc][pins[pin]] = GMap[zz].LTSA[wfc][pins[pin]];
                            for (it1 = GMap[zz].GWids.begin(); it1 != GMap[zz].GWids.end(); ++it1) {
                                GMap[ii].GWids.insert(*it1);
                                int gwid_index = UTLGWidSupport(*it1).GetCellId();
                                if ((gwid_index >= 0) && (gwid_index < GWidAssignments.size()))
                                    GWidAssignments[gwid_index] = ii;		// update physical location
                            }
                            GMap[zz].Zap();
                        }
                    }
                }
            }
        }
	// Compress by exclusive usage (between WFCompilers).
	// In this pass we preclude anything that has a direct conflict and take everything else. 
	// This will cause a multual exclusive compression between the WFCompilers which is very
	// likely.
        for (ii = 0; ii < GMap.size(); ii++) {
            if (GMap[ii].GWids.size() > 0) {		// This will be cleared upon compression
                for (int zz = ii + 1; zz < GMap.size(); zz++) {
                    if (GMap[zz].GWids.size() > 0) {	// This will be cleared upon compression
                        bool good = true;
			// Test PLTSA first - fastest to preclude (single versus per pin)
                        for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                            if (WFCUsed[wfc] && ((GMap[ii].PLTSA[wfc] >= 0) && (GMap[zz].PLTSA[wfc] >= 0) && (GMap[ii].PLTSA[wfc] != GMap[zz].PLTSA[wfc]))) {
                                good = false;
                                break;
                            }
                        }
    			// Test LTSA second
                        if (good) {
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                if ((WFCUsed[wfc]) && (wfc < GMap[ii].LTSA.size()) && (wfc < GMap[zz].LTSA.size())) {
                                    for (pin = 0; pin < pins.size(); pin++) {
                                        if ((GMap[ii].LTSA[wfc][pins[pin]] >= 0) && (GMap[zz].LTSA[wfc][pins[pin]] >= 0) && (GMap[ii].LTSA[wfc][pins[pin]] != GMap[zz].LTSA[wfc][pins[pin]])) {
                                            good = false;
                                            break;
                                        }
                                    }
                                }
                                if (good == false)
                                    break;
                            }
                        }
			// Merge as needed
                        if (good) {
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                                if (WFCUsed[wfc] && (GMap[ii].PLTSA[wfc] < 0) && (GMap[zz].PLTSA[wfc] >= 0))
                                    GMap[ii].PLTSA[wfc] = GMap[zz].PLTSA[wfc];
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                                if (WFCUsed[wfc])
                                    for (pin = 0; pin < pins.size(); pin++)
                                        if ((GMap[ii].LTSA[wfc][pins[pin]] < 0) && (GMap[zz].LTSA[wfc][pins[pin]] >= 0))
                                            GMap[ii].LTSA[wfc][pins[pin]] = GMap[zz].LTSA[wfc][pins[pin]];
                            for (it1 = GMap[zz].GWids.begin(); it1 != GMap[zz].GWids.end(); ++it1) {
                                GMap[ii].GWids.insert(*it1);
                                int gwid_index = UTLGWidSupport(*it1).GetCellId();
                                if ((gwid_index >= 0) && (gwid_index < GWidAssignments.size()))
                                    GWidAssignments[gwid_index] = ii;		// update physical location
                            }
                            GMap[zz].Zap();
                        }
                    }
                }
            }
        }
	// Remove holes
        std::vector<int> new_loc; 
        for (ii = 0; ii < GMap.size(); ii++)
            if (GMap[ii].GWids.size() > 0)
                new_loc.push_back(ii);
        if (new_loc.size() < GMap.size()) {
            for (ii = 0; ii < new_loc.size(); ii++)
                if (new_loc[ii] != ii)
                    GMap[ii] = GMap[new_loc[ii]];
            for (ii = new_loc.size(); ii < GMap.size(); ii++)
                GMap[ii].Zap();
            GMap.resize(new_loc.size());
            for (ii = 0; ii < GMap.size(); ii++) {
                for (it1 = GMap[ii].GWids.begin(); it1 != GMap[ii].GWids.end(); ++it1) {
                    int gwid_index = UTLGWidSupport(*it1).GetCellId();
                    if ((gwid_index >= 0) && (gwid_index < GWidAssignments.size()))
                        GWidAssignments[gwid_index] = ii;		// update physical location
                }
            }
        }
	// Build GWidSums
	// This identifies the GWid usage per WFCompiler. If any is over GX_NumGTS we have to compress it down.
        set<unsigned int> gwids;
        std::vector<std::set<int> > usage(WFCUsed.size());
        for (git = GWids.begin(); git != GWids.end(); ++git) {
            int gwid_index = UTLGWidSupport(git -> first).GetCellId();
            int loc = (gwid_index < GWidAssignments.size()) ? GWidAssignments[gwid_index] : -1;
            if (loc >= 0) {
                gwids.insert(git -> first);
                git -> second[0] = loc;
                int nwf = (git -> second.size() - 1) * 32;		// first element is intended for physical location
                if (nwf > WFCUsed.size())
                    nwf = WFCUsed.size();
                for (ii = 0; ii < nwf; ii++)
                    if (git -> second[1 + (ii >> 5)] & (1 << (ii & 0x1F)))
                        usage[ii].insert(loc);
             }
        }
        GWidSums.resize(WFCUsed.size(), 0);
        int max_num_gts = 0, max_index = -1;
        for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
            if (WFCUsed[wfc]) {
                int num = usage[wfc].size();
                GWidSums[wfc] = num;
                if (num > max_num_gts) {
                    max_num_gts = num;
                    max_index = wfc;
                }
            }
        }
        if ((GMap.size() > GX_NumGTS) && disable_all_comp) {
            bool ret = DoFullResolve(cell_info, false);		// If it doesn't fit with all compression disabled then try with it enabled and see if it works
            if (ret) {
                char buff[4096];
                sprintf(buff, "Pattern Namespace %s was unable to make the timing fit with compression disabled so the timing was compressed. You may encounter errors during characterization on this Pattern Namespace due to this.", (const char *)Parent -> GetParentName());
                UTL_ReportWarning(buff);
            }
            return ret;
        }
	// Test that result fits within GTS capability
        if (GMap.size() > GX_NumGTS) {
            char buff[4096];
            const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(max_index);
            UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
            sprintf(buff, "Pattern Namespace %s requires %zd global Timeset locations. GX hardware is limited to %d per Pattern Namespace.\n Largest PatternSetup %s requires %d global Timeset locations. ",
                    (const char *)Parent -> GetParentName(), GMap.size(), GX_NumGTS, (const char *)wfcomp.GetParentName(), max_num_gts);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            status = false;
        }
	// Update Period Assignments
        PeriodGTSA.resize(max_wft + 1, -1);
        std::vector<std::set<int> > ptimesets(max_wft + 1);
        for (ii = 0; ii < GMap.size(); ii++) {
            for (it1 = GMap[ii].GWids.begin(); it1 != GMap[ii].GWids.end(); ++it1) {
                UTLGWidSupport gwid(*it1);
                if (gwid.Valid()) {
                    unsigned int wftid = gwid.GetWFTName().GetID();
                    if (wftid <= max_wft)
                        ptimesets[wftid].insert(ii);
                }
            }
        }
        for (ii = 0; ii < GMap.size(); ii++) {
            for (it1 = GMap[ii].GWids.begin(); it1 != GMap[ii].GWids.end(); ++it1) {
                UTLGWidSupport gwid(*it1);
                if (gwid.Valid()) {
                    unsigned int wftid = gwid.GetWFTName().GetID();
                    if ((wftid <= max_wft) && (ptimesets[wftid].size() > 0)) {
                        PeriodGTSA[wftid] = ResAllocatorManager::SubmitTimesets(ptimesets[wftid]);
                    }
                }
            }
        }
	// Update LTSA Assignments
	// Because we are currently using a one to one map between the GTS and the LTSA, it is
	// probable that a single WFTAliasGroupId will be used on multiple GTS locations per pin.
	// So we have to find the set of GTS addresses (timesets) and submit them to get a 
	// single integer representing the set. The reason we need a single integer is because
	// the WFCompiler MasterCellList (MCL) has a single integer representing the timeset.
        PinGTSA.resize(npins);
        for (pin = 0; pin < npins; pin++) {
            if (Parent -> GetMasterPin(pin) == pin) {
                int max_wagid = (cell_info[pin] != NULL) ? cell_info[pin] -> GetMaxWFTAliasGroup(pin) : 0;
                if (max_wagid > 0) {
                    std::vector<std::set<int> > timesets(max_wagid);
                    PinGTSA[pin].resize(max_wagid);
                    for (it1 = gwids.begin(); it1 != gwids.end(); ++it1) {
                        int gwid_index = UTLGWidSupport(*it1).GetCellId();
                        int timeset = GWidAssignments[gwid_index];
                        int wagid = WFTAliasGroups[gwid_index][pin];
                        if ((wagid >= 0) && (wagid < timesets.size()))
                            timesets[wagid].insert(timeset);
                    }
                    for (it1 = gwids.begin(); it1 != gwids.end(); ++it1) {
                        UTLGWidSupport gwid(*it1);
                        int gwid_index = gwid.GetCellId();
                        int timeset = GWidAssignments[gwid_index];
                        int wagid = WFTAliasGroups[gwid_index][pin];
                        if ((wagid >= 0) && (wagid < timesets.size()) && (timesets[wagid].size() > 0))
                           PinGTSA[pin][wagid] = ResAllocatorManager::SubmitTimesets(timesets[wagid]);
                    }
                }
            }
        }
		// Fill in the DASH GWid assignments
        if (has_dash) {
            for (git = GWids.begin(); git != GWids.end(); ++git) {
                UTLGWidSupport gwid(git -> first);
                if (gwid.Valid() && gwid.IsPeriodDash()) {
                    int gwid_index = gwid.GetCellId();
                    if ((gwid_index >= 0) && (gwid_index < GWidAssignments.size()))
                        GWidAssignments[gwid_index] = DashTimesetNumber;
                }
            }
        }

        if (status) {
            IsDirty = false;
            NeedFullResolve = false;
            if (GWidAssignments != origGwidAssignments)
                Parent->IncPatternDataTransactionCount();
        }
        return status;
    }
    return false;
}

int RA_TimesetMap::
FindGwidLoc(unsigned int gwid, const std::vector<GTSInfo> &gts)
{
    for (int ii = 0; ii < gts.size(); ii++)
        if (gts[ii].GWids.find(gwid) != gts[ii].GWids.end())
            return ii;
    return -1;
}

static bool gx_gwid_intersect(const std::set<unsigned int> &arr1, const std::set<unsigned int> &arr2)
{
    for (std::set<unsigned int>::const_iterator it1 = arr1.begin(); it1 != arr1.end(); ++it1)
        if (arr2.find(*it1) != arr2.end())
            return true;
    return false;
}


// DoIncrementalResolve is called when minor changes to the setup are sensed. The goal is to 
// minimize the impact to the Pattern lookup table so the amount of Pattern reload required 
// by the change is minimized. This should only be called during incremental change and the 
// change should at most be an addition to the table. Any abandoned usage will be left intact 
// as long as everything fits. The thought is that many minor incremental changes are an
// attempt to try something different which can result in the user returning to the previous
// setup right after the experiment.
bool RA_TimesetMap::
DoIncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info)
{
    UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
    if (ns.Valid()) {
        //bool status = true;
        int ii = 0, pin = 0, wfc = 0;
        std::map<unsigned int, std::vector<int> >::iterator git;
        std::set<unsigned int>::iterator itg, itg2;
	// Build a local array of the valid pins
        std::vector<int> pins;
        int npins = Parent -> GetNumPins();
        for (int pin = 0; pin < npins; pin++)
            if (Parent -> ValidPin(pin) && (pin < cell_info.size()) && (cell_info[pin] != NULL))
                pins.push_back(pin);

        int max_gwid = -1, max_wft = -1;
        std::set<unsigned int> wfts;
        std::vector<std::vector<int> > wftags;
        std::vector<LTSAInfo> lmap;

	// Process the period and pin LTSA information with local variables
        /*if (*/DoFullLTSAResolve(cell_info, pins, max_gwid, max_wft, wfts, wftags, lmap)/* == false)
            status = false*/;
        std::vector<GTSInfo> new_gmap;
        std::vector<int> gwid_assignments(max_gwid + 1, -1);
        bool has_dash = false;
	// Set inital VMap
	// This is indexed by physical location and contains list of GWids for that location
        for (git = GWids.begin(); git != GWids.end(); ++git) {
            UTLGWidSupport gwid(git -> first);
            if (gwid.IsPeriodDash()) {
                has_dash = true;
                continue;
            }
            if (gwid.Valid()) {
                int slot = new_gmap.size();
                new_gmap.push_back(GTSInfo());
                GTSInfo &GI = new_gmap[slot];
                GI.GWids.insert(git -> first);
                gwid_assignments[gwid.GetCellId()] = slot;
                UTLWFTNameSupport wft = gwid.GetWFTName();
                if (wft.Valid()) {
                    unsigned int wftid = wft.GetID();
                    GI.PLTSA.resize(WFCUsed.size());
                    for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                        if (WFCUsed[wfc])
                            GI.PLTSA[wfc] = (wft.GetID() < lmap[wfc].PLTSA.size()) ? lmap[wfc].PLTSA[wft.GetID()] : -1;
                    GI.LTSA.resize(WFCUsed.size());
                    for (int pi = 0; pi < pins.size(); pi++) {
                        pin = pins[pi];
                        int mp = Parent -> GetMasterPin(pin);
                        WFTAliasGroupId wag(wftid, gwid.GetAliasGroupId(pin));
                        int wagid = (int)wag;
                        if (wagid >= 0) {                
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                if (WFCUsed[wfc]) {
                                    if (GI.LTSA[wfc].size() < npins)
                                        GI.LTSA[wfc].resize(npins, -1);
                                    GI.LTSA[wfc][pin] = (wagid < lmap[wfc].LTSA[mp].size()) ? lmap[wfc].LTSA[mp][wagid] : -1;
                                }
                            }
                        }
                        else
                            { throw std::runtime_error("Internal issue 3 in GX::RA_TimesetMap::DoIncrementalResolve"); }
                    }
                }
                else
                    { throw std::runtime_error("Internal issue 2 in GX::RA_TimesetMap::DoIncrementalResolve"); }
            }
            else
                { throw std::runtime_error("Internal issue 1 in GX::RA_TimesetMap::DoIncrementalResolve"); }
        }

        std::vector<GTSInfo> gmap;
	// Make initial pass and grab all GWids that have not changed. This will require that each is evaluated to make sure it is
	// still compatible with the rest. If some have changed and are no longer compatible the routine should pick the group with
	// the largest number of GWids and preserve their location. The others will be handled just like new GWids.
        std::set<unsigned int> gwids_done;
        for (ii = 0; ii < GMap.size(); ii++) {
            std::vector<std::set<unsigned int> > gwid_groups;
            for (itg = GMap[ii].GWids.begin(); itg != GMap[ii].GWids.end(); ++itg) {
                if (GWids.find(*itg) != GWids.end()) {
                    int loc1 = FindGwidLoc(*itg, new_gmap);
                    if (loc1 >= 0) {
                        int loc = -1;
                        for (int zz = 0; zz < gwid_groups.size(); zz++) {
                            bool good = true;
                            for (itg2 = gwid_groups[zz].begin(); itg2 != gwid_groups[zz].end(); ++itg2) {
                                int loc2 = FindGwidLoc(*itg2, new_gmap);
                                if (loc2 >= 0) {
					// Test PLTSA first - fastest to preclude (single versus per pin)
                                    for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                        if (WFCUsed[wfc] && ((new_gmap[loc1].PLTSA[wfc] >= 0) && (new_gmap[loc2].PLTSA[wfc] >= 0) && (new_gmap[loc1].PLTSA[wfc] != new_gmap[loc2].PLTSA[wfc]))) {
                                            good = false;
                                            break;
                                        }
                                    }
		    			// Test LTSA second
                                    if (good) {
                                        for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                            if ((WFCUsed[wfc]) && (wfc < new_gmap[loc1].LTSA.size()) && (wfc < new_gmap[loc2].LTSA.size())) {
                                                for (pin = 0; pin < pins.size(); pin++) {
                                                    if ((new_gmap[loc1].LTSA[wfc][pins[pin]] >= 0) && (new_gmap[loc2].LTSA[wfc][pins[pin]] >= 0) && (new_gmap[loc1].LTSA[wfc][pins[pin]] != new_gmap[loc2].LTSA[wfc][pins[pin]])) {
                                                        good = false;
                                                                    break;
                                                    }
                                                }
                                            }
                                            if (good == false)
                                                break;
                                        }
                                    }
                                }
                                else
                                   { throw std::runtime_error("Internal issue 5 in GX::RA_TimesetMap::DoIncrementalResolve"); }
                            }
                            if (good) {
                                loc = zz;
                                break;
                            }
                        }
                        if (loc >= 0)
                            gwid_groups[loc].insert(*itg);
                        else {
                            std::set<unsigned int> temp;
                            temp.insert(*itg);
                            gwid_groups.push_back(temp);
                        }
                    }
                    else
                       { throw std::runtime_error("Internal issue 4 in GX::RA_TimesetMap::DoIncrementalResolve"); }
                }
                if (gwid_groups.size() > 0) {
                    int pick = 0;
                    int ref = gwid_groups[0].size();
                    for (int zz = 1; zz < gwid_groups.size(); zz++) {
                        if (gwid_groups[zz].size() > ref) {
                            pick = zz;
                            ref = gwid_groups[zz].size();
                        }
                    }

                    int loc = FindGwidLoc(*(gwid_groups[pick].begin()), GMap);
                    if (loc < 0)
                        { throw std::runtime_error("Internal issue 6 in GX::RA_TimesetMap::DoIncrementalResolve"); }
                    if (loc >= gmap.size())
                       gmap.resize(loc + 1);
                    for (itg2 = gwid_groups[pick].begin(); itg2 != gwid_groups[pick].end(); ++itg2) {
                        gmap[loc].GWids.insert(*itg2);
                        gmap[loc].PLTSA.resize(WFCUsed.size(), -1);
                        gmap[loc].LTSA.resize(WFCUsed.size());
                        gmap[loc].IsDirty = false;
                        for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                            if (WFCUsed[wfc])
                                gmap[loc].LTSA[wfc].resize(npins, -1);
                        int loc3 = FindGwidLoc(*itg2, new_gmap);
                        if (loc3 >= 0) {
                            gwids_done.insert(*itg2);
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                if (WFCUsed[wfc]) {
                                    if (new_gmap[loc3].PLTSA[wfc] >= 0) {
                                        if (gmap[loc].PLTSA[wfc] < 0)
                                            gmap[loc].PLTSA[wfc] = new_gmap[loc3].PLTSA[wfc];
                                        else if (gmap[loc].PLTSA[wfc] != new_gmap[loc3].PLTSA[wfc])
                                            { throw std::runtime_error("Internal issue 8 in GX::RA_TimesetMap::DoIncrementalResolve"); }
                                    }
                                    for (int pin = 0; pin < pins.size(); pin++) {
                                        if (new_gmap[loc3].LTSA[wfc][pins[pin]] >= 0) {
                                            if (gmap[loc].LTSA[wfc][pins[pin]] < 0)
                                                gmap[loc].LTSA[wfc][pins[pin]] = new_gmap[loc3].LTSA[wfc][pins[pin]];
                                            else if (gmap[loc].LTSA[wfc][pins[pin]] != new_gmap[loc3].LTSA[wfc][pins[pin]])
                                                { throw std::runtime_error("Internal issue 9 in GX::RA_TimesetMap::DoIncrementalResolve"); }
                                        }
                                    }
                                }
                            }
                        }
                        int gwid_index = UTLGWidSupport(*itg2).GetCellId();
                        if ((gwid_index >= 0) && (gwid_index < gwid_assignments.size()))
                            gwid_assignments[gwid_index] = loc;
                        else
                           { throw std::runtime_error("Internal issue 7 in GX::RA_TimesetMap::DoIncrementalResolve"); }
                    }
                }
            }
        }

	// Now add new ones in and mark any existing that are changing as dirty in the Pattern Namespace. We must
	// fill in the holes before adding any addition on the end

        bool disable_all_comp = UTLTestProgSupport::GetDisableAllCompression();
	// First see if any new ones merge into existing ones by intersection
        for (git = GWids.begin(); git != GWids.end(); ++git) {
            UTLGWidSupport gwid(git -> first);
            if ((gwids_done.find(git -> first) == gwids_done.end()) && gwid.Valid()) {		// not transferred already
                int gwid_index = gwid.GetCellId();
                int loc1 = FindGwidLoc(git -> first, new_gmap);
                if (loc1 >= 0) {
			// Look to see if new gwid merges into existing gwid with intersection
                   int new_loc = gmap.size();
		   for (ii = 0; ii < gmap.size(); ii++) {
                       if (gmap[ii].GWids.size() > 0) {
                           bool good = disable_all_comp ? false : true;
                           bool has_intersect = false;
					// Test PLTSA first - fastest to preclude (single versus per pin)
                           for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                               if (WFCUsed[wfc] && (new_gmap[loc1].PLTSA[wfc] >= 0) && (gmap[ii].PLTSA[wfc] >= 0)) {
                                   if (new_gmap[loc1].PLTSA[wfc] != gmap[ii].PLTSA[wfc]) {
                                       good = false;
                                       break;
                                   }
                                   has_intersect = true;
                               }
                           }
		    			// Test LTSA second
                           if (good) {
                               for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                   if ((WFCUsed[wfc]) && (wfc < new_gmap[loc1].LTSA.size()) && (wfc < gmap[ii].LTSA.size())) {
                                       for (pin = 0; pin < pins.size(); pin++) {
                                           if ((new_gmap[loc1].LTSA[wfc][pins[pin]] >= 0) && (gmap[ii].LTSA[wfc][pins[pin]] >= 0)) {
                                               if (new_gmap[loc1].LTSA[wfc][pins[pin]] != gmap[ii].LTSA[wfc][pins[pin]]) {
                                                   good = false;
                                                   break;
                                               }
                                               has_intersect = true;
                                           }
                                       }
                                   }
                                   if (good == false)
                                       break;
                               }
                           }
                           if (good && has_intersect) {
                               new_loc = ii;
                               break;
                           }
                       }
                       else if (new_loc >= gmap.size()) {
                           new_loc = ii;					// capture open spot for new location
			   gmap[new_loc].PLTSA.resize(WFCUsed.size(), -1);
			   gmap[new_loc].LTSA.resize(WFCUsed.size());
			   gmap[new_loc].IsDirty = false;			   
		       }
                   }
                   if (new_loc >= gmap.size()) {
                       gmap.resize(new_loc + 1);
                       gmap[new_loc].PLTSA.resize(WFCUsed.size(), -1);
                       gmap[new_loc].LTSA.resize(WFCUsed.size());
                       gmap[new_loc].IsDirty = false;
                   }
                   for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                       if (WFCUsed[wfc]) {
                           if (gmap[new_loc].LTSA[wfc].size() < npins)
                                gmap[new_loc].LTSA[wfc].resize(npins, -1);
                           if ((gmap[new_loc].PLTSA[wfc] < 0) && (new_gmap[loc1].PLTSA[wfc] >= 0))
                               gmap[new_loc].PLTSA[wfc] = new_gmap[loc1].PLTSA[wfc];
                           for (pin = 0; pin < pins.size(); pin++)
                               if ((gmap[new_loc].LTSA[wfc][pins[pin]] < 0) && (new_gmap[loc1].LTSA[wfc][pins[pin]] >= 0))
                                   gmap[new_loc].LTSA[wfc][pins[pin]] = new_gmap[loc1].LTSA[wfc][pins[pin]];
                       }
                   }
                   if ((gwid_index < GWidAssignments.size()) && (GWidAssignments[gwid_index] >= 0) && (GWidAssignments[gwid_index] != new_loc))	// existing that got relocated
                       // existing period timeset mapping has been changed
                       Parent->IncPatternDataTransactionCount();
                   gmap[new_loc].GWids.insert(git -> first);
                   gwid_assignments[gwid_index] = new_loc;
                }
                else
                   { throw std::runtime_error("Internal issue 10 in GX::RA_TimesetMap::DoIncrementalResolve"); }
            }
        }
	// Second see if any new ones merge into others by mutual exclusive rule, everything should be in gmap and gwid_assignements. This is just
	// a compression but we cannot relocate any of the original gwids, only the new ones.

        for (ii = 0; ii < gmap.size(); ii++) {
            if ((gmap[ii].GWids.size() > 0) && (gx_gwid_intersect(gmap[ii].GWids, gwids_done) == false)) {		// This will be cleared upon compression
                for (int zz = ii + 1; zz < gmap.size(); zz++) {
                    if ((gmap[zz].GWids.size() > 0) && (gx_gwid_intersect(gmap[zz].GWids, gwids_done) == false)) {
                        bool good = true;
			// Test PLTSA first - fastest to preclude (single versus per pin)
                        for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                            if (WFCUsed[wfc] && ((gmap[ii].PLTSA[wfc] >= 0) && (gmap[zz].PLTSA[wfc] >= 0) && (gmap[ii].PLTSA[wfc] != gmap[zz].PLTSA[wfc]))) {
                                good = false;
                                break;
                            }
                        }
    			// Test LTSA second
                        if (good) {
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
                                if ((WFCUsed[wfc]) && (wfc < gmap[ii].LTSA.size()) && (wfc < gmap[zz].LTSA.size())) {
                                    for (pin = 0; pin < pins.size(); pin++) {
                                        if ((gmap[ii].LTSA[wfc][pins[pin]] >= 0) && (gmap[zz].LTSA[wfc][pins[pin]] >= 0) && (gmap[ii].LTSA[wfc][pins[pin]] != gmap[zz].LTSA[wfc][pins[pin]])) {
                                            good = false;
                                            break;
                                        }
                                    }
                                }
                                if (good == false)
                                    break;
                            }
                        }
			// Merge as needed
                        if (good) {
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                                if (WFCUsed[wfc] && (gmap[ii].PLTSA[wfc] < 0) && (gmap[zz].PLTSA[wfc] >= 0))
                                    gmap[ii].PLTSA[wfc] = gmap[zz].PLTSA[wfc];
                            for (wfc = 0; wfc < WFCUsed.size(); wfc++)
                                if (WFCUsed[wfc])
                                    for (pin = 0; pin < pins.size(); pin++)
                                        if ((gmap[ii].LTSA[wfc][pins[pin]] < 0) && (gmap[zz].LTSA[wfc][pins[pin]] >= 0))
                                            gmap[ii].LTSA[wfc][pins[pin]] = gmap[zz].LTSA[wfc][pins[pin]];
                            for (itg = gmap[zz].GWids.begin(); itg != gmap[zz].GWids.end(); ++itg) {
                                gmap[ii].GWids.insert(*itg);
                                int gwid_index = UTLGWidSupport(*itg).GetCellId();
                                if ((gwid_index >= 0) && (gwid_index < GWidAssignments.size()))
                                    GWidAssignments[gwid_index] = ii;		// update physical location
                            }
                            gmap[zz].Zap();
                        }
                    }
                }
            }
        }
	// Remove holes
        std::vector<int> free_locs;
        int next_free = 0;
        std::vector<int> new_locs(gmap.size(), -1); 
        for (ii = 0; ii < gmap.size(); ii++) {
            if (gmap[ii].GWids.size() > 0) {
                if (gx_gwid_intersect(gmap[ii].GWids, gwids_done))
                    new_locs[ii] = ii;
                else if (next_free < free_locs.size()) {
                    new_locs[free_locs[next_free++]] = ii;
                    free_locs.push_back(ii);
                }
                else
                   new_locs[ii] = ii;
            }
            else
                free_locs.push_back(ii);
        }
        int new_size = 0;
        if (free_locs.size() > 0) {
            for (ii = 0; ii < new_locs.size(); ii++) {
                if (new_locs[ii] >= 0) {
                    if (new_locs[ii] > new_size)
                        new_size = new_locs[ii] + 1;
                    if (new_locs[ii] != ii) {
                        gmap[ii] = gmap[new_locs[ii]];
                        for (itg = gmap[ii].GWids.begin(); itg != gmap[ii].GWids.end(); ++itg) {
                            int gwid_index = UTLGWidSupport(*itg).GetCellId();
                            if ((gwid_index >= 0) && (gwid_index < GWidAssignments.size()))
                                GWidAssignments[gwid_index] = ii;		// update physical location
                        }
                        gmap[new_locs[ii]].Zap();
                    }
                }
            }
        }
        if (new_size < gmap.size())
            gmap.resize(new_size);

	// Check that it fits and if not, try full resolve to see if it can make them fit
        if (gmap.size() > GX_NumGTS) {
            NeedFullResolve = true;
            return DoFullResolve(cell_info, disable_all_comp);
        }

//        int gsize = gwid_assignments.size();
//        if (GWidAssignments.size() > gsize) gsize = GWidAssignments.size();
//        for (ii = 0; ii < gsize; ii++) {
//            int was = ii < GWidAssignments.size() ? GWidAssignments[ii] : -1;
//            int now = ii < gwid_assignments.size() ? gwid_assignments[ii] : -1;
//            if ((was >= 0) || (now >= 0)) 
//                fprintf(stdout, "    GwidIndex %3d: Was GTS %2d, Now %2d\n", ii, was, now);
//        }
    
	// If we get here, transfer the temporary variables to the members
        GMap = gmap;
        GWidAssignments = gwid_assignments;
        LMap = lmap;
        WFTAliasGroups = wftags;
	// Update Period Assignments
        PeriodGTSA.clear();
        PeriodGTSA.resize(max_wft + 1, -1);
        std::vector<std::set<int> > ptimesets(max_wft + 1);
        for (ii = 0; ii < GMap.size(); ii++) {
            for (itg = GMap[ii].GWids.begin(); itg != GMap[ii].GWids.end(); ++itg) {
                UTLGWidSupport gwid(*itg);
                if (gwid.Valid()) {
                    unsigned int wftid = gwid.GetWFTName().GetID();
                    if (wftid <= max_wft)
                        ptimesets[wftid].insert(ii);
                }
            }
        }
        for (ii = 0; ii < GMap.size(); ii++) {
            for (itg = GMap[ii].GWids.begin(); itg != GMap[ii].GWids.end(); ++itg) {
                UTLGWidSupport gwid(*itg);
                if (gwid.Valid()) {
                    unsigned int wftid = gwid.GetWFTName().GetID();
                    if ((wftid <= max_wft) && (ptimesets[wftid].size() > 0)) {
                        PeriodGTSA[wftid] = ResAllocatorManager::SubmitTimesets(ptimesets[wftid]);
                    }
                }
            }
        }
	// Update LTSA Assignments
	// Because we are currently using a one to one map between the GTS and the LTSA, it is
	// probable that a single WFTAliasGroupId will be used on multiple GTS locations per pin.
	// So we have to find the set of GTS addresses (timesets) and submit them to get a 
	// single integer representing the set. The reason we need a single integer is because
	// the WFCompiler MasterCellList (MCL) has a single integer representing the timeset.
        PinGTSA.clear();
        PinGTSA.resize(npins);
        for (pin = 0; pin < npins; pin++) {
            if (Parent -> GetMasterPin(pin) == pin) {
                int max_wagid = (cell_info[pin] != NULL) ? cell_info[pin] -> GetMaxWFTAliasGroup(pin) : 0;
                if (max_wagid > 0) {
                    std::vector<std::set<int> > timesets(max_wagid);
                    PinGTSA[pin].resize(max_wagid);
                    for (git = GWids.begin(); git != GWids.end(); ++git) {
                        int gwid_index = UTLGWidSupport(git -> first).GetCellId();
                        int timeset = GWidAssignments[gwid_index];
                        int wagid = WFTAliasGroups[gwid_index][pin];
                        if ((wagid >= 0) && (wagid < max_wagid))
                            timesets[wagid].insert(timeset);
                    }
                    for (git = GWids.begin(); git != GWids.end(); ++git) {
                        UTLGWidSupport gwid(git -> first);
                        int gwid_index = gwid.GetCellId();
                        int timeset = GWidAssignments[gwid_index];
                        int wagid = WFTAliasGroups[gwid_index][pin];
                        if ((wagid >= 0) && (wagid < max_wagid) && (timesets[wagid].size() > 0))
                           PinGTSA[pin][wagid] = ResAllocatorManager::SubmitTimesets(timesets[wagid]);
                    }
                }
            }
        }
		// Fill in the DASH GWid assignments
        if (has_dash) {
            for (git = GWids.begin(); git != GWids.end(); ++git) {
                UTLGWidSupport gwid(git -> first);
                if (gwid.Valid() && gwid.IsPeriodDash()) {
                    int gwid_index = gwid.GetCellId();
                    if ((gwid_index >= 0) && (gwid_index < GWidAssignments.size()))
                        GWidAssignments[gwid_index] = DashTimesetNumber;
                }
            }
        }
        IsDirty = false;
        return true;
    }
    return false;
}

// Prepare to Execute, get all software structures up to date
bool RA_TimesetMap::
ExecPrep(const std::vector<RA_CCellInfo *> &cell_info)
{
    if (NeedFullResolve)
    	return DoFullResolve(cell_info, UTLTestProgSupport::GetDisableAllCompression());
    else if (IsDirty) 
    	return DoIncrementalResolve(cell_info);
    return true;
}


// Get LTSAs assigned to a Pin
const std::vector<int> &RA_TimesetMap::
GetPLTSAs(int wfcomp) const
{
    return PeriodGTSA;
}

// Get LTSAs assigned to a Master Pin
const vector<int> &RA_TimesetMap::
GetLTSAs(int wfcomp, int pin) const
{
    if ((pin >= 0) && (pin < PinGTSA.size()))
        return PinGTSA[pin];
    static std::vector<int> LTSA_NIL;
    return LTSA_NIL;
}



// Get global timesets assigned by GWid
const vector<int> &RA_TimesetMap::
GetGlobalTimesets() const
{
    return GWidAssignments;
}

bool RA_TimesetMap::
GWidCompatible(int pin1, int pin2) const
{
    bool compatible = true;
    for (std::map<unsigned int, std::vector<int> >::const_iterator it1 = GWids.begin(); it1 != GWids.end(); ++it1) {
        UTLGWidSupport gwid(it1 -> first);
        if (gwid.Valid()) {
            int aliasid1 = gwid.GetAliasGroupId(pin1);
            int aliasid2 = gwid.GetAliasGroupId(pin2);
            if ((aliasid1 >= 0) && (aliasid2 >= 0) && (aliasid1 != aliasid2))
                return false;
        }
    }
    return compatible;
}

void RA_TimesetMap::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sGX::RA_TimesetMap - IsDirty = %s, NeedFullResolve = %s\n", GetIndent(indent), IsDirty ? "true" : "false", NeedFullResolve ? "true" : "false");
    fprintf(file, "%s%zd GWids:\n", GetIndent(indent+1), GWids.size());
    int ii, pin, wfc;
    int npins = Parent -> GetNumPins();
	// GWid, WFCUsed, and WFTAliasGroups members
    std::map<unsigned int, std::vector<int> >::const_iterator it1;
    for (it1 = GWids.begin(); it1 != GWids.end(); ++it1) {
        int gwid_index = UTLGWidSupport(it1 -> first).GetCellId();
        fprintf(file, "%sGwid %10d, gwid_index %d, WFCs: ", GetIndent(indent+2), it1 -> first, gwid_index);
        int nwfc = 0;
        for (wfc = 0; wfc < WFCUsed.size(); wfc++) {
            if ((((wfc >> 5) + 1) < it1 -> second.size()) && (it1 -> second[1 + (wfc >> 5)] & (1 << (wfc & 0x1F)))) {
                if (nwfc > 0)
                    fprintf(file, ", %d", wfc);
                else
                    fprintf(file, "%d", wfc);
                nwfc++;
            }
        }
        fprintf(file, "\n");
        if (gwid_index < WFTAliasGroups.size()) {
            for (pin = 0; pin < npins; pin++)
                if (Parent -> ValidPin(pin))
                    fprintf(file, "%sPin %5d, %24s, WFTAGId = %4d\n", GetIndent(indent+3), pin, (const char *)UTL_GetPinMFromPgid(pin).GetName(), 
                        (pin < WFTAliasGroups[gwid_index].size()) ? WFTAliasGroups[gwid_index][pin] : -1);
        }
    }
	// GWidAssignments variable
    fprintf(file, "%sGWid to GTS assignments:\n", GetIndent(indent+1));
    for (ii = 0; ii < GWidAssignments.size(); ii++)
        if (GWidAssignments[ii] >= 0)
            fprintf(file, "%sgwid_index %5d = GTS %d\n", GetIndent(indent+2), ii, GWidAssignments[ii]);
	// PeriodGTSA variable
    fprintf(file, "%sWFTNameId to GTS assignments (for Period):\n", GetIndent(indent+1));
    for (ii = 0; ii < PeriodGTSA.size(); ii++) {
        if (PeriodGTSA[ii] >= 0) {
            if (PeriodGTSA[ii] >= GX_StartTSet) {
                fprintf(file, "%sWFTNameId %8d = GTS ", GetIndent(indent+2), ii);
                int64_t bits = GX_TSet2TArr[PeriodGTSA[ii] - GX_StartTSet];
                int num = 0;
                for (int ts = 0; ts < GX_EmptyTSet; ts++) {
                    if (bits & ((int64_t)1 << ts)) {
                        if (num > 0)
                            fprintf(file, ", %2d", ts);
                        else
                            fprintf(file, "%2d", ts);
                        num++;
                    }
                }
                fprintf(file, "\n");
            }
            else 
                fprintf(file, "%sWFTNameId %8d = GTS %d\n", GetIndent(indent+2), ii, PeriodGTSA[ii]);
        }
    }
    fprintf(file, "%sWFTAliasGroupId (WFTAGId) to GTS assignments (for Pins):\n", GetIndent(indent+1));
    for (pin = 0; pin < PinGTSA.size(); pin++) {
        if (PinGTSA[pin].size() > 0) {
            PinM Pinm = UTL_GetPinMFromPgid(pin);
            fprintf(file, "%sPin %3d (%s):\n", GetIndent(indent+2), pin, (const char *)Pinm.GetName());
            for (int ii = 0; ii < PinGTSA[pin].size(); ii++) {
                int gts = PinGTSA[pin][ii];
                if (gts >= GX_StartTSet) {
                    fprintf(file, "%sWFTAliasGroupId %4d = ", GetIndent(indent+3), ii);
                    int64_t bits = GX_TSet2TArr[gts - GX_StartTSet];
                    int num = 0;
                    for (int ts = 0; ts < GX_EmptyTSet; ts++) {
                        if (bits & ((int64_t)1 << ts)) {
                            if (num > 0)
                                fprintf(file, ", %2d", ts);
                            else
                                fprintf(file, "%2d", ts);
                            num++;
                        }
                    }
                    fprintf(file, "\n");
                }
                else if ((gts >= 0) && (gts < GX_EmptyTSet))
                    fprintf(file, "%sWFTAliasGroupId %4d = %d\n", GetIndent(indent+3), ii, gts);
            }
        }
    }
}

