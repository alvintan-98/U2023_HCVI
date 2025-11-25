// ***************************************************************************** 
// PD_ResourceAllocator.cpp

#include "PD_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "UTLDigitalSupport.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "phx_global_digital.h"
#include "Profiler/Region_Timer.hxx"
#include "PD_ResourceAllocator.h"

using namespace PD;
using namespace UTL;
using namespace std;
using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

static unsigned int UTL_NULL_ID = UTLBaseWrapper::InvalidID;

#ifdef MAKE_PD_DIGITAL
#include "PDModesCache.h"
#include "pd_support/PDDigitalSupport.h"
#endif // MAKE_PD_DIGITAL

// ***************************************************************************** 
static int PD_GetLargestPgid(const PinML &pins) {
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
// ResAllocatorManager class

static ResAllocatorManager *PD_RAManagerPtr = NULL;

static long double PD_LSBtoMinPeriod = 512.0;  // 9 bits of period divide
static long double PD_LSBtoMaxPeriod = 8388608.0; // 23 bits
static long double PD_DefaultPeriodLSB = 5.0e-9 / PD_LSBtoMinPeriod; //9.76pS
static long double PD_DefaultMarkerLSB = 1.25e-9;

long double ResAllocatorManager::MarkerLSB = PD_DefaultMarkerLSB;
long double ResAllocatorManager::MarkerMulti = (1.0 / PD_DefaultMarkerLSB);
long double ResAllocatorManager::HalfMarkerLSB = (PD_DefaultMarkerLSB / 2.0);
long double ResAllocatorManager::MarkerRetrigger = 10e-9;

long double ResAllocatorManager::PeriodLSB = PD_DefaultPeriodLSB;
long double ResAllocatorManager::PeriodMulti = (1.0 / PD_DefaultPeriodLSB);
long double ResAllocatorManager::HalfPeriodLSB = (PD_DefaultPeriodLSB / 2.0);

long double ResAllocatorManager::MinPeriod = 20.0e-9; 
long double ResAllocatorManager::MaxPeriod = PD_DefaultPeriodLSB * PD_LSBtoMaxPeriod; //81.92e-6 
long double ResAllocatorManager::MasterClockRatio = 1.0;
int ResAllocatorManager::CurrentSSId = -1;
std::vector<int> ResAllocatorManager::SSId2Index;
std::vector<int> ResAllocatorManager::SSIdStack;
std::vector<std::vector<ResAllocatorManager::SSContents> > ResAllocatorManager::SSContent;
std::vector<std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> > > ResAllocatorManager::SSDmaInfo;
std::vector<std::vector<Core::Resource> > ResAllocatorManager::AllPDBySlot;
std::vector<LTXC::Core::Resource> ResAllocatorManager::AllPDByPatSetup;
std::map<int, LTXC::Core::Resource> ResAllocatorManager::AllPDByUid;
std::vector<int> ResAllocatorManager::PatSetupBySection;


ResAllocatorManager::
ResAllocatorManager() : ResAllocs(), PgidToSignalIdVector(), SignalCount(0), RemovedIds() 
{
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    UpdatePgidToSignalId();
    AllPDByUid.clear();

    // get all resources for instance (program) so we can create a uid to segmentid lookup
    std::map<int, int> segUidToSegmentId;
    LTXC::Core::Resource allPDres(UTL_PHX_BOARD_NAME_PD3x);
    int segId = 0;
    int slot = 0;
    for (Core::SegmentRsrcIter segItr(allPDres); !segItr.atEnd(); ++segItr) {
	int uid = (*segItr).currRegisterBus() -> getUid();
        int rsrcSlot = segItr.getSlotId();
	if (rsrcSlot != slot) {
	    segId = 1;
	    slot = rsrcSlot;
	}
	segUidToSegmentId[uid] = segId++;
    }

    
    utl_HWAttr hwTypes = WFCompilerManager::GetHardwareTypes();
    LTXC::Core::Resource all_res = hwTypes.getTesterBusResource();
    std::vector<std::map<int, Core::Resource> > res_cache;

    AllPDByPatSetup.resize(1);
    AllPDByPatSetup[0] = all_res;
    for (Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr) {
        int slot = segItr.getSlotId();
        int uid = segItr.getRegisterBus().getUid();
        if (slot >= res_cache.size())
            res_cache.resize(slot + 1);
        res_cache[slot][uid] = *segItr;
        AllPDByUid[uid] = *segItr;
    }
    std::map<int, Core::Resource>::iterator it1;
    AllPDBySlot.clear();
    if (res_cache.size() > 0) {
        AllPDBySlot.resize(res_cache.size());
        for (int slot = 0; slot < res_cache.size(); slot++) {
            if (res_cache[slot].size() > 0) {
                AllPDBySlot[slot].resize(5);  // 1 for board, 4 for segments
                for (it1 = res_cache[slot].begin(); it1 != res_cache[slot].end(); ++it1) {
		    int seg = segUidToSegmentId[it1->first];
		    AllPDBySlot[slot][seg] = (*it1).second;
		    AllPDBySlot[slot][0] |= (*it1).second;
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
        int maxPin = PD_GetLargestPgid(allPins);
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
    if (PD_RAManagerPtr == NULL)
        PD_RAManagerPtr = new ResAllocatorManager();
    return PD_RAManagerPtr;
}
// ---------------------------------------------------------------------------

void ResAllocatorManager::
UpdateMasterClock(const long double &xratio)
{
    /*long double ratio = ((xratio >= 0.999999999999999999999999999L) && (xratio <= 1.02041L)) ? xratio : 1.0L;
    MarkerLSB = PD_DefaultMarkerLSB * ratio;
    MarkerMulti = 1.0 / MarkerLSB;
    HalfMarkerLSB = MarkerLSB / 2.0;
    MinPeriod = MarkerLSB * PD_LSBtoMinPeriod;
    MaxPeriod = MarkerLSB * PD_LSBtoMaxPeriod;

    static int skip_spear_training = -1;
    std::string debugEnv;
    if (skip_spear_training < 0) {
        Cosmos::EnvAccess::getStr(debugEnv, "PD3x_SKIP_SPEAR_TRAINING");
        skip_spear_training = (debugEnv.empty()) ? 0 : 1;
    }
    static int serialize_spear_training = -1;
    if (serialize_spear_training < 0) {
        Cosmos::EnvAccess::getStr(debugEnv, "PD3x_SERIALIZE_SPEAR_TRAINING");
        serialize_spear_training = (debugEnv.empty()) ? 0 : 1;
    }

    // Need to do training on all the boards
    if ((!Core::TesterBusIf().isSimMode()) && (ratio != MasterClockRatio) && (skip_spear_training == 0)) {
        MasterClockRatio = ratio;
        static int disp_pll_reset_training_time = -1;
        if (disp_pll_reset_training_time < 0) {
            Cosmos::EnvAccess::getStr(debugEnv, "PD3x_DISPLAY_TRAINING_TIMING_INFO");
            disp_pll_reset_training_time = (debugEnv.empty()) ? 0 : 1;
        }
        Cosmos::CpuTickTime startTime;

        // Ensure loaded sites are set, so we programs all PD3x instruments / segments whether used in currrent test or not.
        LTXC::Core::SiteHelper setLoadedSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
        Cosmos::ManagedObjectVector<MasterRefClockTraining> thread_objs;
        const std::vector<std::vector<LTXC::Core::Resource> > &all_pd_res = ResAllocatorManager::GetAllPDResources();
        for (int slot = 0; slot < all_pd_res.size(); ++slot) {
            if (all_pd_res[slot].size() > 0) {
                MasterRefClockTraining *ptr = new MasterRefClockTraining(slot);
                thread_objs.push_back(ptr);
                if (serialize_spear_training) {
                    ptr -> UserCode();
                }
                else {
                    ptr -> triggerExecution();
                }
            }
        }
        if (!serialize_spear_training) {
            Cosmos::MicroSecDelay timeOut(1000000000);
            int ii;
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> waitForDone(timeOut);
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> CheckForErrors();
        }
        if (disp_pll_reset_training_time == 1) {
            Cosmos::CpuTickTime stopTime;
            std::cout << "ResAllocatorManager::UpdateMasterClock() - Pll lock and Training time (in ms): " << (stopTime.time(startTime) * 1e3) << std::endl;
        }
    }*/
}

#define PSMask      0xFFF
#define PSShift     0
#define SLMask      0xFF
#define SLShift     12
#define NSMask      0x7FF
#define NSShift     20
#define PSKeyMask   0xFFFFF

// ***************************************************************************** 
// For now we are only supported 64 GTS on the PD digital. If we decide to enable the
// upper bits (to 256) then this code will need some refactoring. The easiest way will
// be to used the UTLMarkerSetArray and UTLMarkerFixedSet classes that are defined
// in UTLPatSetupSupport.h.
static std::map<int64_t, int> PD_Arr2TSet;
static std::vector<int64_t> PD_TSet2TArr;
static const int PD_EmptyTSet = 64;                     // Put this right at the end of 0 - 63, have the lists continue after that
static const int PD_StartTSet = (PD_EmptyTSet + 1);;    // Put this right at the end of 0 - 63, have the lists continue after that

// For submitting the list, returns the tset number
int ResAllocatorManager::
SubmitTimesets(const std::set<int> &list)
{
    int lsize = list.size();
    if (lsize > 1) {
        int64_t bits = 0;
        for (std::set<int>::const_iterator it1 = list.begin(); it1 != list.end(); ++it1)
            if ((*it1 >= 0) && (*it1 < PD_EmptyTSet))
                bits |= ((int64_t)1 << *it1);
        if (bits != 0) {
            std::map<int64_t, int>::iterator it2 = PD_Arr2TSet.find(bits);
            if (it2 == PD_Arr2TSet.end()) {
                int loc = PD_TSet2TArr.size();
                PD_TSet2TArr.push_back(bits);
                PD_Arr2TSet[bits] = loc + PD_StartTSet;
                return loc + PD_StartTSet;
            }
            return it2 -> second;
        }
    }
    else if (lsize > 0) {
        int timeset = *(list.begin());
        if ((timeset >= 0) && (timeset < PD_EmptyTSet))
            return timeset; 
    }
    return PD_EmptyTSet;
}

// Return a list of timesets based on tset number
const std::set<int> &ResAllocatorManager::
GetTimesets(int timeset)
{
    static std::set<int> timesets;
    timesets.clear();
    if ((timeset >= PD_StartTSet) && ((timeset - PD_StartTSet) < PD_TSet2TArr.size())) {
        int64_t bits = PD_TSet2TArr[timeset - PD_StartTSet];
        for (int ts = 0; ts < PD_EmptyTSet; ts++)
            if (bits & ((int64_t)1 << ts))
                timesets.insert(ts);
    }
    else if ((timeset >= 0) && (timeset < PD_EmptyTSet))
        timesets.insert(timeset);
    return timesets;
}

static const char *pd_GetParameterName(int param)
{
    switch(param) {
      case TG_MASK:     return "Marker Mask";
      case TG_PERIOD:   return "Period";
      case TG_STB:      return "Strobe Edge";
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


static bool pd_ExecParameterCheck(int param, const utl_IPinML &pins, const double &value, int timeset, const double &min, const double &max, const char *modifier = NULL)
{
    bool status = ((value < min) || (value > max)) ? false : true;
    if (status == false) {
       char buff[4096];
       bool use_us = (value > 1e-6) ? true : false;
       if ((modifier != NULL) && (strlen(modifier) > 0))
           sprintf(buff, "WaveformTable Timing value out of range: Parameter %s %s, %fns <= %f%cs <= %fus.", pd_GetParameterName(param), modifier,
               min * 1e9, use_us ? value * 1e6 : value * 1e9, use_us ? 'u' : 'n', max * 1e6);
       else
           sprintf(buff, "WaveformTable Timing value out of range: Parameter %s, %fns <= %f%cs <= %fus.", pd_GetParameterName(param),
               min * 1e9, use_us ? value * 1e6 : value * 1e9, use_us ? 'u' : 'n', max * 1e6);
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
    }
    return status;
}

static bool pd_ExecParameterCheck(int param, const utl_IPinML &pins, const FloatM &value, int timeset, const double &min, const double &max, const char *modifier = NULL)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        return pd_ExecParameterCheck(param, pins, fvalue, timeset, min, max, modifier);
    }
    bool status = (value.AnyLess(FloatM(min)) || value.AnyGreater(FloatM(max))) ? false : true;
    if (status == false) {
       for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {  // find the first site and report the error
           double fvalue = value[*s1];
           if ((fvalue < min) || (fvalue > max))
               return pd_ExecParameterCheck(param, pins, fvalue, timeset, min, max, modifier);
       }
    }
    return status;
}

static void pd_WritePeriodTiming(Core::Register &reg, const Core::Resource &res, int lts, unsigned int ivalue)
{
    if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
        int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
        for (int ts = 0; ts < PD_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(TG_PERIOD_P, ts); 
                    reg.write(TG_PERIOD, ivalue);
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(TG_PERIOD_P, lts);
            reg.write(TG_PERIOD, ivalue);
        }
    }
}

static void pd_WritePeriodTiming(Core::Register &reg, const Core::Resource &res, int lts, const std::vector<unsigned int> &ivalues)
{
    if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
        int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
        for (int ts = 0; ts < PD_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(TG_PERIOD_P, ts);
                    for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                        reg.setResource(siteItr.getFirstResourceItem());
                        reg.write(TG_PERIOD, ivalues[(*siteItr).getSiteId()]);  // write the value for each site
                    }
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(TG_PERIOD_P, lts);
            for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                reg.setResource(siteItr.getFirstResourceItem());
                reg.write(TG_PERIOD, ivalues[(*siteItr).getSiteId()]);  // write the value for each site
            }
        }
    }
}

static void pd_WritePeriodTiming(Core::Register &reg, const Core::Resource &res, int lts, const FloatM &value)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int ivalue = static_cast<unsigned int>(static_cast<int>((fvalue + ResAllocatorManager::GetHalfPeriodLSB()) * ResAllocatorManager::GetPeriodMulti()));   
        pd_WritePeriodTiming(reg, res, lts, ivalue);
        return;
    }
    long double HalfPeriodLSB = ResAllocatorManager::GetHalfPeriodLSB();
    long double PeriodMulti = ResAllocatorManager::GetPeriodMulti();
    int nsites;
    const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
    std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1);
    for (int ii = 0; ii < nsites; ii++)
        ivalues[sites[ii]] = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + HalfPeriodLSB) * PeriodMulti));
    pd_WritePeriodTiming(reg, res, lts, ivalues);
}

static void pd_WritePinTGSTB(Core::Register &reg, const Core::Resource &res, int lts, unsigned int marker_reg,  unsigned int ivalue)
{
    if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
        int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
        for (int ts = 0; ts < PD_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
                        reg.setResource(*rsrcItr);
                        reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE);
                        reg.write(marker_reg, ivalue);
                    }
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
                reg.setResource(*rsrcItr);
                reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                reg.write(marker_reg, ivalue);
            }
        }
    }    
}

static void pd_WritePinTiming(Core::Register &reg, const Core::Resource &res, int lts, unsigned int marker_reg, unsigned int ivalue)
{
    if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
        int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
        for (int ts = 0; ts < PD_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
                    reg.write(marker_reg, ivalue);
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(TG_CSTB_P, lts & TG_CSTB_P_ADR);
            reg.write(marker_reg, ivalue);
        }
    }
}

static void pd_WritePinTiming(Core::Register &reg, const Core::Resource &res, int lts, unsigned int marker_reg, const std::vector<unsigned int> &ivalues)
{
    if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
        int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
        for (int ts = 0; ts < PD_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                        reg.setResource(segItr.getFirstResourceItem());
                        reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);  // write all pointer registers for the segment
                        reg.write(marker_reg, ivalues[(*siteItr).getSiteId()]); // write the value for each site
                    }
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                reg.setResource(segItr.getFirstResourceItem());
                reg.write(TG_CSTB_P, lts & TG_CSTB_P_ADR);  // write all pointer registers for the segment
                reg.write(marker_reg, ivalues[(*siteItr).getSiteId()]); // write the value for each site
            }
        }
    }
}

static bool pd_KAP_unit_test_enable = false;
static unsigned int pd_KAP_unit_test_errors = 0;

void pd_SetKAPTestEnable(bool ena)
{
    pd_KAP_unit_test_enable = ena;
}

unsigned int pd_GetKAPTestErrors(bool reset)
{
    int ret = pd_KAP_unit_test_errors;
    if (reset)
        pd_KAP_unit_test_errors = 0;
    return ret;
}

static bool pd_check_if_KAP_running(const UTLDigitalSlice &slice)
{
    UTLBurstExecSupport burst(UTLBurstExecSupport::GetActiveBurstId());
    if (burst.Valid() && (Core::TesterBus::TesterItf::isSimMode() == false)) {
        PinML pins = burst.GetPins(slice);
        if (pins.GetNumPins() > 0) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            utl_IPinMLIter it1 = ipins.Begin(NO_SITES);
            if (it1.End() == false) {     // It's possible that there are no PD pins in slice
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
    if (pd_KAP_unit_test_enable)
        return true;
    return false;
}

static bool pd_check_for_KAP(int timeset, int marker_reg)
{
    // The following behavior is here to deal with an issue in the SPEAR where updating the timeset used by the KAP pattern
    // can corrupt the timing on the pin. The following routine will look if a KAP pattern is posted, if so will look to see
    // if that KAP is using this timeset, if so will then check if KAP is currently running, if so will log an error into
    // the Extended Validation (if enabled) and will exit this function so the timing is not updated. This design was
    // agreed upon with Marketing. The WFCompiler will insure the KAP patterns have unique timesets from the Logic
    // so this situation only impacts the timing of the KAP which is considered non critical to most
    // variance situations.
    UTLBurstExecSupport burst(UTLBurstExecSupport::GetActiveBurstId());
    if (burst.Valid()) {
        UTL::Pattern pat = burst.GetActiveKAP();
        if (pat.Valid()) {     // KAP will not be valid if not armed
            ProfilerTimer("PD Timing Update on KAP Timeset", __FILE__, __LINE__, 0);
            int lts = timeset & PDMarkerTSMask;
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
                        std::set<unsigned int>::iterator it1 = gwids.begin(); // KAP pattern has a single GWID as validated in translator
                        if (it1 != gwids.end()) {
                            int gwid_index = UTLGWidSupport(*it1).GetCellId();
                            if ((gwid_index >= 0) && (gwid_index < gts.size())) {
                                std::set<int> tsnums;
                                if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
                                    int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
                                    for (int ts = 0; ts < PD_EmptyTSet; ts++)
                                        if (bits & ((int64_t)1 << ts))
                                            tsnums.insert(ts);
                                }
                                else if ((lts >= 0) && (lts < PD_EmptyTSet))
                                    tsnums.insert(lts);
                                if (tsnums.find(gts[gwid_index]) != tsnums.end()) {
                                    if (pd_check_if_KAP_running(*slice_iter)) {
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
                                            sprintf(buff, "Attempt to modify %s on KAP Pattern %s for %s while KAP is running on PD. Update ignored.", 
                                                    pd_GetParameterName(marker_reg), (const char *)upat.GetName(), ts_str.c_str());
                                            UTL_ReportExtValidationError(buff);
                                        }
                                        pd_KAP_unit_test_errors++;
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

static void pd_WritePinTiming(Core::Register &reg, const Core::Resource &res, int timeset, unsigned int param, const FloatM &value)
{
    if ((timeset & PDMarkerKAPFlag) && pd_check_for_KAP(timeset, param))
        return;
    unsigned int tgstb_val = 0;
    unsigned int tgcstb_reg = TG_CSTB0;
    if (timeset & PDMarkerCSTB0Flag) {
        tgstb_val = 0;
        tgcstb_reg = TG_CSTB0;
    }
    else if (timeset & PDMarkerCSTB1Flag) {
        tgstb_val = 1;
        tgcstb_reg = TG_CSTB1;
    }
    else if (timeset & PDMarkerCSTB2Flag) {
        tgstb_val = 2;
        tgcstb_reg = TG_CSTB2;
    }
    else if (timeset & PDMarkerCSTB3Flag) {
        tgstb_val = 3;
        tgcstb_reg = TG_CSTB3;
    }
    else { throw std::runtime_error("Internal issue in pd_WritePinTiming call from PD::ResAllocatorManager::ExecPDTiming"); }
    int lts = timeset & PDMarkerTSMask;
    pd_WritePinTGSTB(reg, res, lts, param, tgstb_val);
    
    long double HalfMarkerLSB = ResAllocatorManager::GetHalfMarkerLSB();
    long double MarkerMulti = ResAllocatorManager::GetMarkerMulti();
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue(); 
        unsigned int ivalue = static_cast<unsigned int>(static_cast<int>((fvalue + HalfMarkerLSB) * MarkerMulti));    
        pd_WritePinTiming(reg, res, lts, tgcstb_reg, ivalue);        
    }
    else {
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1); 
        for (int ii = 0; ii < nsites; ii++)
            ivalues[sites[ii]] = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + HalfMarkerLSB) * MarkerMulti));
        pd_WritePinTiming(reg, res, lts, tgcstb_reg, ivalues);
    }
}

static void pd_WriteMarkerMask(Core::Register &reg, const Core::Resource &res, unsigned int value)
{
    if (value & PDMarkerMaskAFlag) {
        for ( Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
            reg.setResource(*segItr);
            reg.write(TG_MASK, TG_MASK_MSKSTB);
        }
    }
    else if (value & (PDMarkerMaskSFlag)) {
        if ((value & PDMarkerKAPFlag) && pd_check_for_KAP(value, TG_MASK))
            return;  // Do not update if this is the KAP timeset
        int lts = value & PDMarkerTSMask;
        if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
            int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
            for (int ts = 0; ts < PD_EmptyTSet; ts++) {
                if (bits & ((int64_t)1 << ts)) {
                    for ( Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
                        reg.setResource(*segItr);
                        for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
                            reg.setResource(*rsrcItr);
                            if (value & PDMarkerMaskSFlag) {
                                reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                                reg.write(TG_STB, TG_STB_MSK);
                            }
                        }
                    }
                }
            }
        }
        else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
            for ( Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
                reg.setResource(*segItr);
                for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr) {
                    reg.setResource(*rsrcItr);
                    if (value & PDMarkerMaskSFlag) {
                        reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE);
                        reg.write(TG_STB, TG_STB_MSK);
                    }
                }
            }
        }
    }
}

static void pd_UpdateMarkersCache(std::map<int, std::map<int, std::map<unsigned int, std::map<LTXC::Core::Resource, unsigned int>>>>&MarkersInfo, int uid, const Core::Resource &res, int timeset, unsigned int param, const FloatM &value)
{
    unsigned int tgstb_val = 0;
    unsigned int tgcstb_reg = TG_CSTB0;
    if (timeset & PDMarkerCSTB0Flag) {
        tgstb_val = 0;
        tgcstb_reg = TG_CSTB0;
    }
    else if (timeset & PDMarkerCSTB1Flag) {
        tgstb_val = 1;
        tgcstb_reg = TG_CSTB1;
    }
    else if (timeset & PDMarkerCSTB2Flag) {
        tgstb_val = 2;
        tgcstb_reg = TG_CSTB2;
    }
    else if (timeset & PDMarkerCSTB3Flag) {
        tgstb_val = 3;
        tgcstb_reg = TG_CSTB3;
    }
    else { throw std::runtime_error("Internal issue in pd_UpdateMarkersCache call from PD::ResAllocatorManager::CloseSS()"); }
    int lts = timeset & PDMarkerTSMask;
    // Update Markers Cache for TG_STB
    if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
        int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
        for (int ts = 0; ts < PD_EmptyTSet; ts++) {
            if (bits & ((int64_t)1 << ts)) {
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr)
                        MarkersInfo[uid][ts][param][*rItr] = tgstb_val;
                    
                }
            }
        }
    }
    else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr)
                MarkersInfo[uid][lts][param][*rItr] = tgstb_val;
            
        }
    }
    // Update Markers Cache for TG_CSTB    
    long double HalfMarkerLSB = ResAllocatorManager::GetHalfMarkerLSB();
    long double MarkerMulti = ResAllocatorManager::GetMarkerMulti();
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int ivalue = static_cast<unsigned int>(static_cast<int>((fvalue + HalfMarkerLSB) * MarkerMulti)); 
        if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
            int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
            for (int ts = 0; ts < PD_EmptyTSet; ts++) {
                if (bits & ((int64_t)1 << ts)) {
                    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) 
                            MarkersInfo[uid][ts][tgcstb_reg][*rItr] = ivalue;
                    }
                }
            }
        }
        else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr)
                    MarkersInfo[uid][lts][tgcstb_reg][*rItr] = ivalue;
            }
        }
    }
    else {
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1);
        for (int ii = 0; ii < nsites; ii++)
            ivalues[sites[ii]] = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + HalfMarkerLSB) * MarkerMulti));
    
        if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
            int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
            for (int ts = 0; ts < PD_EmptyTSet; ts++) {
                if (bits & ((int64_t)1 << ts)) {
                    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                        for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                            for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) 
                                MarkersInfo[uid][ts][tgcstb_reg][*rItr] = ivalues[(*siteItr).getSiteId()];    // write the value for each site
                        }
                    }
                }
            }
        }
        else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                    for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) 
                        MarkersInfo[uid][lts][tgcstb_reg][*rItr] = ivalues[(*siteItr).getSiteId()];    // write the value for each site
                }
            }
        }    
    }
}

static void pd_UpdatePeriodCache(std::map<int, std::map<int, std::map<unsigned int, std::map<LTXC::Core::Resource, unsigned int>>>>&MarkersInfo, int uid, const Core::Resource &res, int lts, unsigned int param, const FloatM &value)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int ivalue = static_cast<unsigned int>(static_cast<int>((fvalue + ResAllocatorManager::GetHalfPeriodLSB()) * ResAllocatorManager::GetPeriodMulti()));
        if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
            int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
            for (int ts = 0; ts < PD_EmptyTSet; ts++) {
                if (bits & ((int64_t)1 << ts)) {
                    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) 
                            MarkersInfo[uid][ts][param][*rItr] = ivalue;
                    }
                }
            }
        }
        else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr)
                    MarkersInfo[uid][lts][param][*rItr] = ivalue;
            }
        }
    }
    else {
        long double HalfPeriodLSB = ResAllocatorManager::GetHalfPeriodLSB();
        long double PeriodMulti = ResAllocatorManager::GetPeriodMulti();
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        std::vector<unsigned int> ivalues(ActiveSites.GetLargestSite() + 1);
        for (int ii = 0; ii < nsites; ii++)
            ivalues[sites[ii]] = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + HalfPeriodLSB) * PeriodMulti));
    
        if ((lts >= PD_StartTSet) && ((lts - PD_StartTSet) < PD_TSet2TArr.size())) {
            int64_t bits = PD_TSet2TArr[lts - PD_StartTSet];
            for (int ts = 0; ts < PD_EmptyTSet; ts++) {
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
        else if ((lts >= 0) && (lts < PD_EmptyTSet)) {
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                for (Core::SiteRsrcIter siteItr(*segItr); !siteItr.atEnd(); ++siteItr) {
                    for (Core::RsrcItemIter rItr(*siteItr); !rItr.atEnd(); ++rItr) 
                        MarkersInfo[uid][lts][param][*rItr] = ivalues[(*siteItr).getSiteId()];    // write the value for each site
                }
            }
        }    
    }
}

// For Stored States we need to create a DmaAccessBuffer with all the pin participation
// in the pins field. Execution of the stored states has to be as fast as possible. We
// will want to introduce multi-threaded write per segment if possible.

// Execution callback for executing timing on PD
void ResAllocatorManager::
ExecPDTiming(int param, const utl_IPinML &pins, const FloatM &value, int timeset)
{
    // Currently we are using a slower version of StoredStates which is implemented
    // in the ProcessSSEvent method below. If you add a register entry here you need
    // to add it into the dispatch in ProcessSSEvent as well.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource res(pins.GetFilteredTesterBusResource());
    bool record_valid = false;
    switch(param) {
         case TG_MASK:
            pd_WriteMarkerMask(reg, res, timeset);
            record_valid = true;
            break;
        case TG_PERIOD:
            if (pd_ExecParameterCheck(param, pins, value, timeset, MinPeriod, MaxPeriod)) {
                UTLBurstExecSupport BS(UTLBurstExecSupport::GetActiveBurstId());
                bool is_hwms = BS.Valid() ? BS.HasHardwareMultisite() : false;
                if (is_hwms)
                    pd_WritePeriodTiming(reg, res, timeset, value);
                else { // If not in HWMS mode, we need to insure period on all sites gets updated to insure PatternTriggers work correctly
                    SitesContext site_cxt(LOADED_SITES_TYPE);
                    pd_WritePeriodTiming(reg, res, timeset, value);
                }
                record_valid = true;
            }
            break;
        case TG_STB:
            if (pd_ExecParameterCheck(param, pins, value, timeset, 0.0, MaxPeriod)) {
                pd_WritePinTiming(reg, res, timeset, param, value);
                record_valid = true;
            }
            break;
        default:
            break;
    }
    if ((CurrentSSId >= 0) && record_valid) {
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        SSContent[CurrentSSId].push_back(SSContents(param, pins.GetPgid(), res, timeset, value));
    }
}


class PD_StoredStateLoad : public LTXC::Cosmos::FutureData {
public:
    PD_StoredStateLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff);
    virtual void UserCode();
    void CheckForErrors();
private:
    const Core::Resource &AllRes;
    const Core::DmaScatterBuffer &DmaBuff;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
   Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

    ~PD_StoredStateLoad(); // Only deletable by base class destroy method
    PD_StoredStateLoad(const PD_StoredStateLoad&); // Disable
    PD_StoredStateLoad &operator=(const PD_StoredStateLoad&); // Disable
};

PD_StoredStateLoad::
PD_StoredStateLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff) :
    FutureData(),
    AllRes(all_res),
    DmaBuff(dma_buff),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

PD_StoredStateLoad::
~PD_StoredStateLoad()
{
    // Intentionally left blank
}

void PD_StoredStateLoad::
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

void PD_StoredStateLoad::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in PD timing StoredState load");
    }
}

static void pd_ClearScatterMap(std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> > &arr)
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
                    pd_ClearScatterMap(SSDmaInfo[localid]); // has allocated pointers in it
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
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register &reg(hwc.getRegister());
            // Exec the DMA (multi-threaded)
            if (SSDmaInfo[localid].size() > 0) {
                Cosmos::FutureData::ThreadPool::Reserve(SSDmaInfo[localid].size());
                Cosmos::ManagedObjectVector<PD_StoredStateLoad> thread_objs;
                for (std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> >::iterator it1 = SSDmaInfo[localid].begin(); it1 != SSDmaInfo[localid].end(); ++it1) {
                    std::map<int, LTXC::Core::Resource>::iterator it2 = AllPDByUid.find(it1 -> first);
                    if (it2 != AllPDByUid.end()) {
                        PD_StoredStateLoad *ptr = new PD_StoredStateLoad(it2 -> second, *(it1 -> second));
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
                        pd_WriteMarkerMask(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset);
                        break;
                    case TG_PERIOD:
                        pd_WritePeriodTiming(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Value);
                        break;
                    case TG_STB:
                        pd_WritePinTiming(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Timeset, SSContent[localid][ii].Param, SSContent[localid][ii].Value);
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
    static int use_dma = 1;
    // This routine will walk the SSContent array for the recorded stored state index and transfer everything that is not
    // a KAP timeset into ScatterDmas by segment. Any remaining records (KAP records) will reamin in SSContent and be executed
    // independently through the original interface by the ProcessSSEvent method above.
    if ((CurrentSSId >= 0) && (CurrentSSId < SSDmaInfo.size())) {
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        int localid = CurrentSSId;// makes the code easier to read
        pd_ClearScatterMap(SSDmaInfo[localid]);// has allocated pointers in it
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
                        if ((SSContent[localid][ii].Timeset & PDMarkerKAPFlag) == 0) {// KAP timesets have to be tested to see if they are running. Don't put them into the DMA
                            for (SegmentRsrcIter segItr(SSContent[localid][ii].Res); !segItr.atEnd(); ++segItr) {
                                int uid = segItr.getRegisterBus().getUid();
                                std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer> >::iterator it1 = SSDmaInfo[localid].find(uid);
                                if (it1 == SSDmaInfo[localid].end())  {
                                    std::map<int, LTXC::Core::Resource>::iterator it2 = AllPDByUid.find(uid);
                                    reg.setResource(it2 != AllPDByUid.end() ? it2 -> second : *segItr);
                                    SSDmaInfo[localid][uid] = std::shared_ptr<LTXC::Core::DmaScatterBuffer>(new DmaScatterBuffer(reg));
                                    it1 = SSDmaInfo[localid].find(uid);
                                }
                                pd_WriteMarkerMask(*(it1 -> second), *segItr, SSContent[localid][ii].Timeset);
                            }
                            optimized = true;
                        }
                        break;
                    case TG_STB:
                        if ((SSContent[localid][ii].Timeset & PDMarkerKAPFlag) == 0) {// KAP timesets have to be tested to see if they are running. Don't put them into the DMA
                            for (SegmentRsrcIter segItr(SSContent[localid][ii].Res); !segItr.atEnd(); ++segItr) {
                                int uid = segItr.getRegisterBus().getUid();
                                pd_UpdateMarkersCache(MarkersInfo, uid, *segItr, SSContent[localid][ii].Timeset, SSContent[localid][ii].Param, SSContent[localid][ii].Value);
                            }
                            optimized = true;
                        }
                        break;
                    case TG_PERIOD: {
                            for (SegmentRsrcIter segItr(SSContent[localid][ii].Res); !segItr.atEnd(); ++segItr) {
                                int uid = segItr.getRegisterBus().getUid();
                                pd_UpdatePeriodCache(MarkersInfo, uid, *segItr, SSContent[localid][ii].Timeset, SSContent[localid][ii].Param, SSContent[localid][ii].Value);
                            }
                            optimized = true;
                        }
                        break;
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
            std::map<int, std::shared_ptr<LTXC::Core::DmaScatterBuffer>>::iterator it5 = SSDmaInfo[localid].find(uid);
            std::map<int, LTXC::Core::Resource>::iterator it6 = AllPDByUid.find(uid);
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
                    if ((ts & PDMarkerKAPFlag) && pd_check_for_KAP(ts, marker_reg))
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
                            if (marker_reg == TG_STB) { 
                                int lts = ts & PDMarkerTSMask;
                                reg.setResource(optimized_res);
                                reg.write(TG_TIMESET_P, lts | TG_TIMESET_P_ADR_WE); 
                                reg.write(marker_reg, ivalue);
                            }
                            else if ((marker_reg == TG_CSTB0) || (marker_reg == TG_CSTB1) || (marker_reg == TG_CSTB2) || (marker_reg == TG_CSTB3)) { 
                                int lts = ts & PDMarkerTSMask;
                                reg.setResource(optimized_res);
                                reg.write(TG_CSTB_P, lts & TG_CSTB_P_ADR);                                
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
GetAllPDResources()
{
    return AllPDBySlot;
}

const std::map<int, LTXC::Core::Resource> &ResAllocatorManager::
GetAllPDResourceByUid()
{
    return AllPDByUid;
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
        int patsetup_index = patsetup_id + 1; // We use index zero for all pins
        if (PatSetupBySection[section_index] != patsetup_index) {
            if (patsetup_id >= 0) {
                if (AllPDByPatSetup.size() <= patsetup_index)
                    AllPDByPatSetup.resize(patsetup_index + 1);
                if (AllPDByPatSetup[patsetup_index].empty()) {
                    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
                    UTLWFCompilerSupport wfcomp(patsetup_id);
                    if (wfcomp.Valid()) {
                        UTL::PinML pins = wfcomp.GetPins();
                        if (pins.GetNumPins() > 0) {
                            utl_IPinML ipins = UTL_GetInternalPinML(pins);
                            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                            for (Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                                int uid = (*segItr).currRegisterBus() -> getUid();
                                std::map<int, LTXC::Core::Resource>::iterator it1 = AllPDByUid.find(uid);
                                if (it1 != AllPDByUid.end())
                                    AllPDByPatSetup[patsetup_index] |= it1 -> second;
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
        if (patsetup_index < AllPDByPatSetup.size())
            return AllPDByPatSetup[patsetup_index];
        return Core::ResourceManager::Reference().getNullResource();
    }
    return AllPDByPatSetup[0];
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
    else { throw std::runtime_error("Internal issue in PD::ResAllocator::ResAllocator"); }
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
            return ii; // Make sure we only have a single ID per WFCompiler
    }
    int wfcompid = WFComps.size();
    WFComps.push_back(&wfcomp); // Do not reuse previous slot
    return wfcompid;
}

// Unsubmit a Waveform Compiler  
bool ResAllocator::
UnsubmitWFCompiler(int index)
{
    if ((index >= 0) && (index < WFComps.size()) && (WFComps[index] != NULL)) {
        for (int ii = 0; ii < Slices.size(); ii++)
            if (Slices[ii] != NULL)
                Slices[ii] -> Clear(index); // clear out all reference to this WFCompiler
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
PD::ResAllocatorSlice *ResAllocator::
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
        fprintf(file, "%sPD::ResAllocator for Namespace %s (ID = %d)\n", GetIndent(indent), (const char *)ns.GetName(), ID);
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
                        RepeatI(*this), CCellInfo(), PinsExprId(-1),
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
Submit(int wfcomp, int pin, const PD::PDCellRecord &info, const std::set<unsigned int> &gcells)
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
        if (master_pin >= 0) { // is Valid if not negative
            if (master_pin >= MasterGroups.size())
                ((ResAllocatorSlice *)this) -> MasterGroups.resize(master_pin + 1, -1);
            if (MasterGroups[master_pin] < 0)
                ((ResAllocatorSlice *)this) -> MasterGroups[master_pin] = ns.AllocateLocalPinGroupExpression();
            if (MasterGroups[master_pin] >= 0) {
                Expression ee = ns.GetLocalExpression(MasterGroups[master_pin]);
                PinML pins = ee.GetPinValue();
                if (pins.GetNumPins() < 1) { // needs to be rebuilt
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
            { throw std::runtime_error("Internal issue 1 in PD::ResAllocatorSlice::GetMasterPinExpr"); }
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
            if ((MasterPins[pin] == pin) && (CCellInfo[pin] != NULL)) { // Indicates Master pin
                unsigned int amap;
                std::set<char> alias_usage;
                if (CCellInfo[pin] -> GetAliasInfo(amap, alias_usage)) {
                    if (AliasMaps[pin] == NULL)
                        AliasMaps[pin] = new RA_AliasMap(pin, *this);
                    AliasMaps[pin] -> SetAliasMap(amap);
                    AliasMaps[pin] -> SetUsage(alias_usage);
                    bool AMmodified = false;
                    if (AliasMaps[pin] -> ExecPrep(*(CCellInfo[pin]), AMmodified) == false)
                        status = false;
                    if (AMmodified)
                        modified = true;
                }
            }
            else if (AliasMaps[pin] != NULL) { // Changed out from underneath us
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
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("PD");
    UTLPatternType pd_pattype(PD_PAT, digital_typeid, Slice.GetDataRatio());

    std::set<unsigned int>::iterator it1;
    for (it1 = patterns.begin(); it1 != patterns.end(); ++it1) {
        UTLPatternSupport pat(*it1);
        if (pat.Valid()) {
            UTLInstrPatVarSupport translv = pat.GetTranslatedPatternVar(Slice, pd_pattype);
            if (translv.Valid()) {
                PD_PatternLV *PDLV = PD_PatternLVManager::Instance() -> GetPatternLV(translv);
                if (PDLV != NULL) {
                    const std::map<unsigned int, std::vector<PD_RPTiVecInfo> > &RPTIData = PDLV -> GetRPTiLookupTable();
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
    fprintf(file, "%sPD::ResAllocatorSlice for Slice Index %d, DomainId %d, DataRatio %d: IsDirty = %s\n", 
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
    RepeatI.DebugDump(file, indent+1);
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
Submit(const std::map<unsigned int, std::vector<PD_RPTiVecInfo> > &repeats)
{
    std::map<unsigned int, std::vector<PD_RPTiVecInfo> >::const_iterator it1;
    for (it1 = repeats.begin(); it1 != repeats.end(); ++it1) {
        NewUsage[it1 -> first] += it1 -> second.size(); // We update NewUsage - the ExecPrep will compare the usage
        if (Usage.find(it1 -> first) == Usage.end()) // new repeat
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
    if (repeat == orig_repeat) { // easy way for them to find a repeat without causing an incremental change
        it1 = Assignments.find(repeat);
        if (it1 != Assignments.end())
            return it1 -> second;
    }
    std::map<unsigned int, unsigned int>::iterator it2;
    int loc = -1;
    if (orig_repeat > 0) { // remove usage on original repeat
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
        if (it2 != Usage.end()) { // Existing repeat
            it1 = Assignments.find(repeat);
            if (it1 != Assignments.end()) {
                it2 -> second++;
                return it1 -> second;
            }
            else { throw std::runtime_error("Internal issue 1 in PD::RA_RPTI::Modify"); }
        }
        // new location
        if (loc < 0)
            loc = Repeats.size();
        if (loc > (NumRPTILocs - 10)) { // This will get called in runtime, only slow down when necessary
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
            sprintf(buff, "ModifyRepeat(%d): Pattern Namespace %s requires more large Repeats (values greater than %d) than will fit in hardware. Maximum supported per Namespace is %d, usage = %d.", repeat, (const char *)Parent -> GetParentName(), 1 << 20, NumRPTILocs, loc + 1);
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
    if (IsDirty || ((Repeats.size() > (NumRPTILocs - 10)) && (NewUsage.size() > 0))) { // Do a much more thorough check for changes
        // Find any new repeats and any repeats that are no longer used and build a list of changes. We
        // want any existing repeat that is still in use to stay in the it's previous location.
        std::vector<unsigned int> adds, rems;
        std::map<unsigned int, unsigned int>::iterator it1, it2;
        for (it1 = NewUsage.begin(); it1 != NewUsage.end(); ++it1) {
            it2 = Usage.find(it1 -> first);
            if (it2 == Usage.end()) // new repeat
                adds.push_back(it1 -> first);
        }
        for (it1 = Usage.begin(); it1 != Usage.end(); ++it1) {
            it2 = NewUsage.find(it1 -> first);
            if (it2 == Usage.end()) // abandoned repeat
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
            sprintf(buff, "Pattern Namespace %s requires more large Repeats (values greater than %d) than will fit in hardware. Maximum supported per Namespace is %d, usage = %zd.", (const char *)Parent -> GetParentName(), 1 << 20, NumRPTILocs, Repeats.size());
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return false;
        }
    }
    return true;
}

class PD_RPTILoad : public LTXC::Cosmos::FutureData {
public:
    PD_RPTILoad(const LTXC::Core::ResourceItem &res, const Cosmos::ConstArrayOfInt &data);
    virtual void UserCode();
    void CheckForErrors();
private:
   const LTXC::Core::Resource Res;
   const Cosmos::ConstArrayOfInt &Data;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

   ~PD_RPTILoad(); // Only deletable by base class destroy method
    PD_RPTILoad(const PD_RPTILoad&); // Disable
    PD_RPTILoad &operator=(const PD_RPTILoad&); // Disable
};

PD_RPTILoad::
PD_RPTILoad(const LTXC::Core::ResourceItem &res, const Cosmos::ConstArrayOfInt &data) :
    FutureData(),
    Res(res),
    Data(data),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

PD_RPTILoad::
~PD_RPTILoad()
{
    // Intentionally left blank
}

void PD_RPTILoad::
UserCode()
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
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

void PD_RPTILoad::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in PD RPTI memory load");
    }
}

// Execute each section, load as needed into the hardware
bool RA_RPTI::
Execute(int wfcomp)
{
    UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
    if (ns.Valid() && (Repeats.size() > 0)) {
        PinML pins = ns.GetPins(Parent -> GetSlice());
        if (pins.GetNumPins() > 0) {
            Cosmos::ManagedObjectVector<PD_RPTILoad> thread_objs;
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            Cosmos::ConstArrayOfInt dmaArr((int *)(&(Repeats.at(0))), Repeats.size(), false);
            const Core::Resource &all_res(ipins.GetFilteredTesterBusResource());
            for ( Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr ) {
                PD_RPTILoad *ptr = new PD_RPTILoad(segItr.getFirstResourceItem(), dmaArr);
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
    fprintf(file, "%sPD::RA_RPTI uses %zd locations, IsDirty = %s\n", GetIndent(indent), Repeats.size(), IsDirty ? "true" : "false");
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
                 PatternData(), IsDirty(true), TransactionCount(-1)
{
    UTLPatternNamespaceSupport ns = parent.GetNamespace();
    if (ns.Valid()) {
        UTLAliasMapSupport amap = ns.GetAliasMap(pgid);
        if (amap.Valid())
            AliasMapId = amap.GetID();
    }
    if (AliasMapId == UTL_NULL_ID)
        { throw std::runtime_error("Internal issue 1 in PD::RA_CCellInfo::RA_CCellInfo"); }
}

RA_CCellInfo::
~RA_CCellInfo()
{
}

// Checks if this info is compatible with another pin's info
bool RA_CCellInfo::
operator==(const RA_CCellInfo &ot) const
{
    if ((AliasMapId == ot.AliasMapId) && (CellInfo.size() == ot.CellInfo.size())) {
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
Submit(int wfcomp, const PDCellRecord &info, const std::set<unsigned int> &gcells)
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
    int nwords = ((Parent -> GetNumWFCompilers() + 31) / 32) + 1; // one extra to store WFTAliasGroup identifer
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


static PDCellRecord PDCellNIL;

// Access to the PDCellRecords
const PDCellRecord &RA_CCellInfo::
GetInfo(int wfcomp, int wftaliasgroup) const
{
    if ((wftaliasgroup >= 0) && (wftaliasgroup < CellInfo.size()) && (wfcomp >= 0) && (wfcomp < CellInfo[wftaliasgroup].size()))
        return CellInfo[wftaliasgroup][wfcomp];
    return PDCellNIL;
}


// Get the largest WFTAliasGroupId on the specified pin
int RA_CCellInfo::
GetMaxWFTAliasGroup(int pin) const
{
    return CellInfo.size();
}


bool RA_CCellInfo::
GetAliasInfo(unsigned int &amapid, std::set<char> &alias_usage) const
{
    UTLAliasMapSupport amap(AliasMapId);
    if (amap.Valid()) {
        amapid = AliasMapId;
        alias_usage.clear();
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

        // WFFormat Normal
        // For each GCell, lookup the assignment and update the PatternData assignement
        for (std::set<unsigned int>::iterator it2 = gcells.begin(); it2 != gcells.end(); ++it2) {
            UTLGCellSupport gcell(*it2);
            if (gcell.Valid()) {
                char alias = gcell.GetAlias(Pin);
                if ((alias > 0) && (alias < AM.AliasMapping.size()))
                    PatternData[gcell.GetCellId()] = AM.AliasMapping[alias];
                else
                    { throw std::runtime_error("Internal issue 4 in PD::RA_CCellInfo::ExecPrep"); }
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

static const char *pd_GetAliasChars(const UTLAliasMapSupport &amap, int alias_group_id, int64_t ausage)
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
    fprintf(file, "%sPD::RA_CCellInfo: Pin %d, AliasMap %d (%s), IsDirty = %s\n", 
        GetIndent(indent), Pin, AliasMapId, (const char *)amap.GetParentName(), IsDirty ? "true" : "false");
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
                        CellInfo[ii][zz].WFRowId, CellInfo[ii][zz].LSBits, pd_GetAliasChars(amap, wagid.GetAliasGroupId(), CellInfo[ii][zz].AliasUsage));
        }
    }
}

// ***************************************************************************** 
// RA_AliasMap class

RA_AliasMap::
RA_AliasMap(int master_pin, const ResAllocatorSlice &parent) : 
                Parent(&parent), MasterPin(master_pin), AliasMapId(UTL_NULL_ID), SlotAssignment(), NumWFComps(0),
                AliasUsage(), AliasInfo(), AliasMapping(), IsDirty(true)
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
static const int FormatTableSize = 4;

bool RA_AliasMap::
ExecPrep(const RA_CCellInfo &CI, bool& modified)
{
    modified = false;
    UTLAliasMapSupport amap(AliasMapId);
    if (amap.Valid() && (AliasUsage.size() > 0)) {
        bool status = true;
        if (IsDirty || CI.IsDirty) {
            std::vector<int> SlotAssignmentOrig = SlotAssignment;
             
            IsDirty = true; // need this in case we got here by CI.IsDirty
            int ii, wfc;
            AliasInfo.clear();
            std::set<char>::iterator it1;
            int ls_signature = CI.GetLSSignature();
            // Normal WFFormat mode
            // Rebuild the alias info based on inputs that came from RA_CCellInfo (via Slice parent)
            // Sort the Alias characters based on content, Data, Direction, and Previous (dash) usage. Combine
            // Alias characters together as needed (will be natural with alternative data usage).
            for (it1 = AliasUsage.begin(); it1 != AliasUsage.end(); ++it1) {
                char alias = *it1;
                UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(alias);
                int loc = -1;
                int dir = ainfo.AliasDirection;
                int data = ainfo.AliasData;
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    if ((AliasInfo[ii].Data == ainfo.AliasData) && (AliasInfo[ii].Direction == dir)) {
                        loc = ii;
                        break;
                    }
                }
                if (loc < 0) { // create a new entry
                    PD_AliasInfo gainfo;
                    gainfo.AliasUsage.insert(alias);
                    gainfo.Data = data;
                    gainfo.Direction = dir;
                    gainfo.MasterRow = -1;
                    AliasInfo.push_back(gainfo);
                }    
                else // merge information
                    AliasInfo[loc].AliasUsage.insert(alias);
            }

            int num_master_rows = AliasInfo.size();
            bool error_done = false;
            if ((num_master_rows > FormatTableSize) && (error_done == false)) {
                // The Alias compression above should result in the number of unique usages of Data, Direction, and Previous.
                // If it doesn't fit in the Format Table, we can't do it on PD.
                status = false;
                char buff[4096];
                PinM Pin = UTL_GetPinMFromPgid(MasterPin);
                sprintf(buff, "Pattern Namespace %s, Pin %s: %zd Alias characters (not counting any Alias using Reference Alias) used.\n PD hardware is limited to %d or less Alias configurations per pin per Namespace.",  
                    (const char *)Parent -> GetParentName(), (const char *)Pin.GetName(), AliasInfo.size(), FormatTableSize);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            }
            if (num_master_rows <= FormatTableSize) {
                // work through the rules by precedence
                std::vector<int> slot_used_by(4, -1);
                SlotAssignment.clear();
                SlotAssignment.resize(AliasInfo.size(), -1);

                // Find all data pairs and try to orient them on their data LSB
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    if ((SlotAssignment[ii] < 0) && (AliasInfo[ii].MasterRow < 0) && (AliasInfo[ii].Data >= 0)) {
                        // See if I have a data partner
                        for (int zz = ii + 1; zz < AliasInfo.size(); zz++) {
                            if ((SlotAssignment[zz] < 0) && (AliasInfo[zz].MasterRow < 0) && (AliasInfo[zz].Direction == AliasInfo[ii].Direction) && 
                                ((AliasInfo[zz].Data & 0xFF00) == (AliasInfo[ii].Data & 0xFF00)) && 
                                ((AliasInfo[zz].Data & 0x1) != (AliasInfo[ii].Data & 0x1))) {
                                // found my data pair, try to find a set of open, adjacent slots at 0, 2, 4, or 6
                                for (int es = 0; es < 4; es += 2) {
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
                        for (int zz = 0; zz < 4; zz++) {
                            if (slot_used_by[zz] < 0) {
                                slot = zz;
                                break;
                            }
                        }
                        if (slot >= 0) {
                            slot_used_by[slot] = ii;
                            SlotAssignment[ii] = slot;
                        }
                        else { throw std::runtime_error("Internal issue 1 in PD::RA_AliasMap::ExecPrep"); }
                    }
                }
                // Transfer master row info to slave rows
                for (ii = 0; ii < AliasInfo.size(); ii++) {
                    if ((AliasInfo[ii].MasterRow >= 0) && (AliasInfo[ii].MasterRow < AliasInfo.size()))
                        SlotAssignment[ii] = SlotAssignment[AliasInfo[ii].MasterRow];
                }
                // Update AliasMapping variable
                AliasMapping.clear();
                AliasMapping.resize(128, -1); // Allocate all visable characters pointing to no mapping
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


void RA_AliasMap::
DebugDump(FILE *file, int indent) const
{
    UTLAliasMapSupport amap(AliasMapId);
    fprintf(file, "%sPD::RA_AliasMap for pin %d, AliasMap %d (%s), IsDirty = %s, Aliases = %s\n", 
        GetIndent(indent), MasterPin, AliasMapId, (const char *)amap.GetParentName(), IsDirty ? "true" : "false", GetAliasString(AliasUsage));
    fprintf(file, "%s%zd Slots required:\n", GetIndent(indent+1), AliasInfo.size());
    int ii;
    for (ii = 0; ii < AliasInfo.size(); ii++) {
        int slot = (ii < SlotAssignment.size()) ? SlotAssignment[ii] : -1;
        fprintf(file, "%sRow %2d, Loc = %2d, MasterRow %2d, Data = %4d, Direction = %d, Aliases = %s\n",
            GetIndent(indent+2), ii, slot, AliasInfo[ii].MasterRow, AliasInfo[ii].Data, AliasInfo[ii].Direction, GetAliasString(AliasInfo[ii].AliasUsage));
    }
}

// ***************************************************************************** 
// RA_TimesetMap class 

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
    GWidSums.resize(wfcomp + 1, 0); // make sure there is a valid sum for this WFCompiler
    std::set<unsigned int> new_gwids;
    std::map<unsigned int, std::vector<int> >::iterator it1;
    std::set<unsigned int>::const_iterator it2;
    std::set<unsigned int>::iterator it3;
    int offs = (wfcomp >> 5) + 1; // First entry will be physical assignment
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
            else { throw std::runtime_error("Internal issue 1 in PD::RA_TimesetMap::SubmitGwids"); }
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
        int offs = (wfcomp >> 5) + 1; // First entry will be physical assignment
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
                   wfts.insert(wftid); // cache the set of UTLWFTNameSupport instances for later
                   if ((max_wft < 0) || (wftid > max_wft))
                       max_wft = wftid;
                   wftags[gwid_index].resize(npins);
                   for (pin = 0; pin < pins.size(); pin++) {
                       int alias_id = gwid.GetAliasGroupId(pins[pin]);
                       if (alias_id >= 0) {
                           WFTAliasGroupId wag(wftid, alias_id);
                           wftags[gwid_index][pins[pin]] = (int)wag;
                       }
                       else { throw std::runtime_error("Internal issue 2 in PD::RA_TimesetMap::DoFullLTSAResolve"); }
                   }
               }
            }
            else { throw std::runtime_error("Internal issue 1 in PD::RA_TimesetMap::DoFullLTSAResolve"); }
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
                        if (wftid >= DisableCompression.size()) // insure that DisableCompression is in sync with Periods variable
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
                if (lmap[wfc].PVMap.size() > PD_NumLTS) {
                    char buff[4096];
                    const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(wfc);
                    UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
                    sprintf(buff, "PatternSetup %s requires %zd Period Timesets. PD hardware supports %d Period Timesets per PatternSetup.",  
                                (const char *)wfcomp.GetParentName(), lmap[wfc].PVMap.size(), PD_NumLTS);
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
                                const PDCellRecord &CR = cell_info[pin] -> GetInfo(wfc, wagid);
                                if (CR.Valid())  {
                                    // try to optimize the new entry into existing entries for this pin
                                    int slot = lmap[wfc].LTSAMap[pin].size();
                                    for (ii = 0; ii < lmap[wfc].LTSAMap[pin].size(); ii++) {
                                        bool good = true;
                                        for (int zz = 0; zz < lmap[wfc].LTSAMap[pin][ii].size(); zz++) {
                                            int owagid = lmap[wfc].LTSAMap[pin][ii][zz];
                                            const PDCellRecord &OCR = cell_info[pin] -> GetInfo(wfc, owagid);
                                            if ((CR.PatUsageCompatible(OCR) == false) || (UTLWFCompilerSupport::WFTableRowCompatible(CR.WFRowId, OCR.WFRowId) == false)) {
                                                good = false;
                                                break; 
                                            }
                                        }
                                        if (good) { // Compresses by value
                                            slot = ii;
                                            break;
                                        }
                                    }
                                    if (slot >= lmap[wfc].LTSAMap[pin].size()) { // new entry
                                        std::vector<int> temp(1, wagid);
                                        lmap[wfc].LTSAMap[pin].push_back(temp);
                                    }
                                    else
                                        lmap[wfc].LTSAMap[pin][slot].push_back(wagid);
                                    lmap[wfc].LTSA[pin][wagid] = slot;
                                }
                            }
                        }
                        if (lmap[wfc].LTSAMap[pin].size() > PD_NumLTS) {
                            char buff[4096];
                            const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(wfc);
                            UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
                            PinM Pin = UTL_GetPinMFromPgid(pin);
                            sprintf(buff, "PatternSetup %s, Pin %s requires %zd Local Timesets. PD hardware supports %d Local Timesets per PatternSetup.",  
                                (const char *)wfcomp.GetParentName(), (const char *)Pin.GetName(), lmap[wfc].LTSAMap[pin].size(), PD_NumLTS);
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
                            { throw std::runtime_error("Internal issue 5 in PD::RA_TimesetMap::DoFullResolve"); }
                    }
                }
                else
                    { throw std::runtime_error("Internal issue 4 in PD::RA_TimesetMap::DoFullResolve"); }
            }
            else
                { throw std::runtime_error("Internal issue 3 in PD::RA_TimesetMap::DoFullResolve"); }
        }

        // Compress GWid usage
        // To compress on PD the Period and the GWid content must be compatible between locations. The rules are:
        // Compress by subset / superset.
        // Compress by exclusive usage (between WFCompilers).

        // Compress by subset / superset
        // In this pass we only process GWids that have WFCompiler intersections. This should find places where
        // the customer re-used a WaveformTable or copied the WaveformTable content. There is additional opportunity
        // because we compressed the PTSA / LTSA usage above. This is needed because it is the only way to reduce
        // the GTS usage within a single WFCompiler. We want this done before looking for multual exclusive usage
        // between the WFCompilers so the algorithm does not thrash.
        std::set<unsigned int>::iterator it1;
        for (ii = 0; ii < GMap.size(); ii++) {
            if (GMap[ii].GWids.size() > 0) { // This will be cleared upon compression
                for (int zz = ii + 1; zz < GMap.size(); zz++) {
                    if (GMap[zz].GWids.size() > 0) { // This will be cleared upon compression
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
                            good = false; // We want to postpone exclusive compression to a final stage - otherwise this algorithm will thrash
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
                                    GWidAssignments[gwid_index] = ii; // update physical location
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
            if (GMap[ii].GWids.size() > 0) { // This will be cleared upon compression
                for (int zz = ii + 1; zz < GMap.size(); zz++) {
                    if (GMap[zz].GWids.size() > 0) { // This will be cleared upon compression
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
                                    GWidAssignments[gwid_index] = ii; // update physical location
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
                        GWidAssignments[gwid_index] = ii; // update physical location
                }
            }
        }
        // Build GWidSums
        // This identifies the GWid usage per WFCompiler. If any is over PD_NumGTS we have to compress it down.
        set<unsigned int> gwids;
        std::vector<std::set<int> > usage(WFCUsed.size());
        for (git = GWids.begin(); git != GWids.end(); ++git) {
            int gwid_index = UTLGWidSupport(git -> first).GetCellId();
            int loc = (gwid_index < GWidAssignments.size()) ? GWidAssignments[gwid_index] : -1;
            if (loc >= 0) {
                gwids.insert(git -> first);
                git -> second[0] = loc;
                int nwf = (git -> second.size() - 1) * 32; // first element is intended for physical location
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
        if ((GMap.size() > PD_NumGTS) && disable_all_comp) {
            bool ret = DoFullResolve(cell_info, false); // If it doesn't fit with all compression disabled then try with it enabled and see if it works
            if (ret) {
                char buff[4096];
                sprintf(buff, "Pattern Namespace %s was unable to make the timing fit with compression disabled so the timing was compressed. You may encounter errors during characterization on this Pattern Namespace due to this.", (const char *)Parent -> GetParentName());
                UTL_ReportWarning(buff);
            }
            return ret;
        }
        // Test that result fits within GTS capability
        if (GMap.size() > PD_NumGTS) {
            char buff[4096];
            const WFCompiler *WFC = Parent -> GetParent() -> GetWFCompiler(max_index);
            UTLWFCompilerSupport wfcomp = (WFC != NULL) ? WFC -> GetGenericCompiler() : UTLWFCompilerSupport();
            sprintf(buff, "Pattern Namespace %s requires %zd global Timeset locations. PD hardware is limited to %d per Pattern Namespace.\n Largest PatternSetup %s requires %d global Timeset locations. ",
                    (const char *)Parent -> GetParentName(), GMap.size(), PD_NumGTS, (const char *)wfcomp.GetParentName(), max_num_gts);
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

static bool pd_gwid_intersect(const std::set<unsigned int> &arr1, const std::set<unsigned int> &arr2)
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
                            { throw std::runtime_error("Internal issue 3 in PD::RA_TimesetMap::DoIncrementalResolve"); }
                    }
                }
                else
                    { throw std::runtime_error("Internal issue 2 in PD::RA_TimesetMap::DoIncrementalResolve"); }
            }
            else
                { throw std::runtime_error("Internal issue 1 in PD::RA_TimesetMap::DoIncrementalResolve"); }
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
                                   { throw std::runtime_error("Internal issue 5 in PD::RA_TimesetMap::DoIncrementalResolve"); }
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
                       { throw std::runtime_error("Internal issue 4 in PD::RA_TimesetMap::DoIncrementalResolve"); }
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
                        { throw std::runtime_error("Internal issue 6 in PD::RA_TimesetMap::DoIncrementalResolve"); }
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
                                            { throw std::runtime_error("Internal issue 8 in PD::RA_TimesetMap::DoIncrementalResolve"); }
                                    }
                                    for (int pin = 0; pin < pins.size(); pin++) {
                                        if (new_gmap[loc3].LTSA[wfc][pins[pin]] >= 0) {
                                            if (gmap[loc].LTSA[wfc][pins[pin]] < 0)
                                                gmap[loc].LTSA[wfc][pins[pin]] = new_gmap[loc3].LTSA[wfc][pins[pin]];
                                            else if (gmap[loc].LTSA[wfc][pins[pin]] != new_gmap[loc3].LTSA[wfc][pins[pin]])
                                                { throw std::runtime_error("Internal issue 9 in PD::RA_TimesetMap::DoIncrementalResolve"); }
                                        }
                                    }
                                }
                            }
                        }
                        int gwid_index = UTLGWidSupport(*itg2).GetCellId();
                        if ((gwid_index >= 0) && (gwid_index < gwid_assignments.size()))
                            gwid_assignments[gwid_index] = loc;
                        else
                           { throw std::runtime_error("Internal issue 7 in PD::RA_TimesetMap::DoIncrementalResolve"); }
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
            if ((gwids_done.find(git -> first) == gwids_done.end()) && gwid.Valid()) { // not transferred already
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
                            new_loc = ii; // capture open spot for new location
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
                    if ((gwid_index < GWidAssignments.size()) && (GWidAssignments[gwid_index] >= 0) && (GWidAssignments[gwid_index] != new_loc)) // existing that got relocated
                        // existing period timeset mapping has been changed
                        Parent->IncPatternDataTransactionCount();
                    gmap[new_loc].GWids.insert(git -> first);
                    gwid_assignments[gwid_index] = new_loc;
                }
                else
                    { throw std::runtime_error("Internal issue 10 in PD::RA_TimesetMap::DoIncrementalResolve"); }
            }
        }
        // Second see if any new ones merge into others by mutual exclusive rule, everything should be in gmap and gwid_assignements. This is just
        // a compression but we cannot relocate any of the original gwids, only the new ones.

        for (ii = 0; ii < gmap.size(); ii++) {
            if ((gmap[ii].GWids.size() > 0) && (pd_gwid_intersect(gmap[ii].GWids, gwids_done) == false)) { // This will be cleared upon compression
                for (int zz = ii + 1; zz < gmap.size(); zz++) {
                    if ((gmap[zz].GWids.size() > 0) && (pd_gwid_intersect(gmap[zz].GWids, gwids_done) == false)) {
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
                                    GWidAssignments[gwid_index] = ii; // update physical location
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
                if (pd_gwid_intersect(gmap[ii].GWids, gwids_done))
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
                                GWidAssignments[gwid_index] = ii; // update physical location
                        }
                        gmap[new_locs[ii]].Zap();
                    }
                }
            }
        }
        if (new_size < gmap.size())
            gmap.resize(new_size);

        // Check that it fits and if not, try full resolve to see if it can make them fit
        if (gmap.size() > PD_NumGTS) {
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
                        if (wagid >= 0)
                            timesets[wagid].insert(timeset);
                    }
                    for (git = GWids.begin(); git != GWids.end(); ++git) {
                        UTLGWidSupport gwid(git -> first);
                        int gwid_index = gwid.GetCellId();
                        int timeset = GWidAssignments[gwid_index];
                        int wagid = WFTAliasGroups[gwid_index][pin];
                        if ((wagid >= 0) && (timesets[wagid].size() > 0))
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
    fprintf(file, "%sPD::RA_TimesetMap - IsDirty = %s, NeedFullResolve = %s\n", GetIndent(indent), IsDirty ? "true" : "false", NeedFullResolve ? "true" : "false");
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
            if (PeriodGTSA[ii] >= PD_StartTSet) {
                fprintf(file, "%sWFTNameId %8d = GTS ", GetIndent(indent+2), ii);
                int64_t bits = PD_TSet2TArr[PeriodGTSA[ii] - PD_StartTSet];
                int num = 0;
                for (int ts = 0; ts < PD_EmptyTSet; ts++) {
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
                if (gts >= PD_StartTSet) {
                    fprintf(file, "%sWFTAliasGroupId %4d = ", GetIndent(indent+3), ii);
                    int64_t bits = PD_TSet2TArr[gts - PD_StartTSet];
                    int num = 0;
                    for (int ts = 0; ts < PD_EmptyTSet; ts++) {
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
                else if ((gts >= 0) && (gts < PD_EmptyTSet))
                    fprintf(file, "%sWFTAliasGroupId %4d = %d\n", GetIndent(indent+3), ii, gts);
            }
        }
    }
}

