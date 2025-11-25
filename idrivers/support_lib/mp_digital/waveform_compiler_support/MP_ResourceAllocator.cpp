/*************************************************************************\
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "MP_WFCompiler.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/MsyncEvents.h"
#include "phx_digital/phx_global_digital.h"
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "UTLDigitalSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include <algorithm>
#include <cmath>
#include <set>
#include <tuple>
#include "config/phx_mp1/MP1BoardCalData.h"


#if !defined(STAND_ALONE)
    #include "support_lib/mp_digital/burst_support/MP_BurstLoader.h"
    #include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
    #include "testerbus/manager/TesterBusIf.h"
    #include "testerbus/manager/ThreadInfo.h"
    #include "testerbus/manager/InstrumentTable.h"
    #include "testerbus/resource/SiteRsrcIter.h"
    #include "testerbus/resource/RsrcItemIter.h"
#endif

using namespace LTXC;
using namespace LTXC::MP;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace LTXC::PHX_MP1::SEG0::CPIN;

namespace {
    COSMOS_DEFINE_EXCEPTION(MP1FlatLineRecovery, Cosmos::BaseException);
}

// static constants
static unsigned int const MP_MAX_IOS_ADDR = 256;
static unsigned int const MP_MAX_IOS_MEM_SIZE = MP_MAX_IOS_ADDR * 2;
static unsigned int const LMK01000_CLKOUT_MUX_OFFSET = 17;
static unsigned int const LMK01000_CLKOUT_DIV_OFFSET = 8;
static unsigned int const LMK01000_CLKOUT_EN_OFFSET = 16;

static unsigned int const PE_CH_DA_PATH_CTL_restore_we  = (PE_CH_DA_PATH_CTL_1_2_POL_WE        |
                                                           PE_CH_DA_PATH_CTL_HIZ_MD_WE         |
                                                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE      |
                                                           PE_CH_DA_PATH_CTL_HOLD_EN_WE        |
                                                           PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE     |
                                                           PE_CH_DA_PATH_CTL_SEL_FD_DA_WE      |
                                                           PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE |
                                                           PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE     |
                                                           PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE   |
                                                           PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE   |
                                                           PE_CH_DA_PATH_CTL_SEL_T_CK_WE       |
                                                           PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE     |
                                                           PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE     |
                                                           PE_CH_DA_PATH_CTL_SP_D_WE           );

static unsigned int const PE_CH_CMP_PATH_CTL_restore_we = (PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE      |
                                                           PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE |
                                                           PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE      |
                                                           PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE   |
                                                           PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE |
                                                           PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE       |
                                                           PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE       |
                                                           PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE  |
                                                           PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE      |
                                                           PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE      |
                                                           PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE       |
                                                           PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE    |
                                                           PE_CH_CMP_PATH_CTL_SEL_CA_WE           |
                                                           PE_CH_CMP_PATH_CTL_SP_CA_WE            );

static unsigned int const PE_DRV_CTL_restore_we =         (PE_DRV_CTL_DBG_MODE_WE |
                                                           PE_DRV_CTL_SAFE_EN_WE  |
                                                           PE_DRV_CTL_VI_CON_WE   |
                                                           PE_DRV_CTL_DIG_CON_WE  );

static unsigned int const SEG_ORDER_LEN_restore_we =      (SEG_ORDER_LEN_EN_WE    |
                                                           SEG_ORDER_LEN_LGTH_WE  );

static unsigned int const FCC_CSR_restore_we =            (FCC_CSR_TRIG_WE        |
                                                           FCC_CSR_ST_WE          |
                                                           FCC_CSR_IF_WE          );

static unsigned int const PIN_STATE_restore_we  =         (PIN_STATE_CMP_EN_WE    |
                                                           PIN_STATE_XOR_EN_WE);

static bool mp_pipe_align_debug = false;
static bool mp_pipe_align_log_debug = false;
static int indentCounter;

// ***************************************************************************** 

static const char *GetInstrumentName(int hwtype, bool family_name = false)
{
    UTL_RESOURCE_MANAGER *res_mngr = UTL_RESOURCE_MANAGER::instance();
    if (family_name == true)
        return res_mngr -> GetHardwareTypeFamilyName (hwtype);
    else
        return res_mngr -> GetHardwareTypeName (hwtype);

    return "UNDEF";
}


// ***************************************************************************** 

static const char *mp_GetParameterName(int param)
{
    switch(param) {
        case TX_T0_OFFSET_PE:  return "Drive Edge";
        case RX_T0_OFFSET_PE:  return "Compare Edge";
        default:
            break;
    }
    return "Unknown";
}


// ***************************************************************************** 

static bool mp_ExecParameterCheck(int param, const utl_IPinML &pins, const double &value, const double &min, const double &max)
{
    bool status = ((value < min) || (value > max)) ? false : true;
    if (status == false) {
        std::ostringstream pin_names;
        int count = 0;
        for (utl_IPinMLIter it1 = pins.Begin(NO_SITES); !it1.End(); ++it1) {
            int pgid = (*it1).GetPgid();
            std::string pname = UTL_GetPinName(pgid);
            if (pname.size() > 0) {
                if (count > 0)
                    pin_names << ", ";
                pin_names << pname;
                count++;
                if (count >= 5) {
                    pin_names << "...";
                    break;
                }
            }
        }
        
        UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
        bool use_us = (value > 1e-6) ? true : false;
        char buff[4096];
        sprintf(buff, "PatternSetup \"%s\": WaveformTable timing value out of range for the %s instrument. Parameter: %s, value: %f%cs, min: %fns, max: %fns, for pins: %s",
                (const char *)setup.GetName(),
                GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                mp_GetParameterName(param),
                use_us ? value * 1e6 : value * 1e9,
                use_us ? 'u' : 'n',
                min * 1e9,
                max * 1e9,
                pin_names.str().c_str());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
    }
    return status;
}


// ***************************************************************************** 
static bool mp_ExecParameterCheck(int param, const utl_IPinML &pins, const FloatM &value, const double &min, const double &max)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        return mp_ExecParameterCheck(param, pins, fvalue, min, max);
    }
    bool status = (value.AnyLess(FloatM(min)) || value.AnyGreater(FloatM(max))) ? false : true;
    if (status == false) {
       for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {               // find the first site and report the error
           double fvalue = value[*s1];
           if ((fvalue < min) || (fvalue > max))
               return mp_ExecParameterCheck(param, pins, fvalue, min, max);
       }
    }
    return status;
}


// ***************************************************************************** 
// singleton instance
static RsrcAllocManager * rsrcAllocManager = NULL;

static int MP_GetLargestPgid(const PinML &pins) {
    int ret = -1;
    if (pins.Valid()) {
        utl_IPinML ip = UTL_GetInternalPinML(pins);
        // Only look at MP pins.
        ip.SetFilter(WFCompilerManager::Instance()->GetHWType());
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
// RA_RPTI class

const int NumRPTILocs = 1024;

RA_RPTI::
RA_RPTI(const NSResourceAllocatorSlice &parent) : Parent(&parent), Usage(), NewUsage(), Assignments(), Repeats(), IsDirty(true)
{
}

RA_RPTI::
~RA_RPTI()
{
}

// Submit repeat values for a Pattern
void RA_RPTI::
Submit(const std::map<unsigned int, std::vector<int> > &repeats)
{
    std::map<unsigned int, std::vector<int> >::const_iterator it1;
    for (it1 = repeats.begin(); it1 != repeats.end(); ++it1) {
        NewUsage[it1 -> first] += it1 -> second.size();     // We update NewUsage - the ExecPrep will compare the usage
        if (Usage.find(it1 -> first) == Usage.end())        // new repeat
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
    if (repeat == orig_repeat) {            // easy way for them to find a repeat without causing an incremental change
        it1 = Assignments.find(repeat);
        if (it1 != Assignments.end())
            return it1 -> second;
    }
    std::map<unsigned int, unsigned int>::iterator it2;
    int loc = -1;
    if (orig_repeat > 0) {              // Update usage on original repeat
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
        if (it2 != Usage.end()) {           // Existing repeat
            it1 = Assignments.find(repeat);
            if (it1 != Assignments.end()) {
                it2 -> second++;
                return it1 -> second;
            }
            else { throw std::runtime_error("Internal issue 1 in MP::RA_RPTI::Modify"); }
        }
            // new location
        if (loc < 0)
            loc = Repeats.size();
        if (loc > (NumRPTILocs - 10)) {         // This will get called in runtime, only slow down when necessary
#if 0
        // Look for repeats where the usage is zero
            // NOTE:  JH, I don't think this will be hit since we erased them when the usage count hit zero before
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
#endif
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
                    ipins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
                    for ( Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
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

// Prepare to Execute, get all software structures up to date
bool RA_RPTI::
ExecPrep()
{
    if (IsDirty || ((Repeats.size() > (NumRPTILocs - 10)) && (NewUsage.size() > 0))) {      // Do a much more thorough check for changes
    // Find any new repeats and any repeats that are no longer used and build a list of changes. We
    // want any existing repeat that is still in use to stay in the it's previous location.
        std::vector<unsigned int> adds, rems;
        std::map<unsigned int, unsigned int>::iterator it1, it2;
        for (it1 = NewUsage.begin(); it1 != NewUsage.end(); ++it1) {
            it2 = Usage.find(it1 -> first);
            if (it2 == Usage.end())         // new repeat
                adds.push_back(it1 -> first);
        }
        for (it1 = Usage.begin(); it1 != Usage.end(); ++it1) {
            it2 = NewUsage.find(it1 -> first);
            if (it2 == Usage.end())         // abandoned repeat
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
            sprintf(buff, "ExecPrep: Pattern Namespace %s requires more large Repeats (values greater than %d) than will fit in hardware. Maximum supported per Namespace is %d, usage = %zd.",
                (const char *)Parent -> GetParentName(), 1 << 20, NumRPTILocs, Repeats.size());
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return false;
        }
    }
    return true;
}

// Execute each section, load as needed into the hardware
bool RA_RPTI::
Execute(int wfcomp)
{
// ???   MP_TesterBusTracer TraceScope(MP_TesterBusTracer::RA_RPTI);
    UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
    if (ns.Valid()) {
        if (Repeats.size() > 0) {
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register &reg(hwc.getRegister());
            PinML pins = ns.GetPins(Parent -> GetSlice());
            if (pins.GetNumPins() > 0) {
                utl_IPinML ipins = UTL_GetInternalPinML(pins);
                ipins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
                Cosmos::ConstArrayOfInt dmaArr((int *)(&(Repeats.at(0))), Repeats.size(), false);
                for ( Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr ) {
                    
                    // loop to recover from dma interrupt
                    long long TryLimit = 3;
                    for (int tryCount(TryLimit); tryCount > 0; ) {
                        try {
                            reg.setResource(segItr.getFirstResourceItem());
                            reg.write(RPTI_MEM_P, 0);
                            reg.dmaWrite(RPTI_MEM, dmaArr);
                            tryCount = 0; // Good dma, terminate try loop.
                        }
                        catch (LTXC::Cosmos::DmaInterrupt& err) {
                            if (--tryCount <= 0) {
                                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                                throw err;
                            }
                        }
                        Cosmos::BaseException::clearException();
                    }
                }
            }
        }
        return true;
    }
    return false;
}

// Access for real RPTI indexes for a specific Pattern
const std::map<unsigned int, int> &RA_RPTI::
GetAssignments() const
{
    return Assignments;
}

// Dump debug info.
void RA_RPTI::
DebugDump(FILE *fout, int indent) const
{
    fprintf(fout, "%sMP::RA_RPTI uses %zd locations, IsDirty = %s\n", GetIndent(indent), Repeats.size(), IsDirty ? "true" : "false");
    for (int ii = 0; ii < Repeats.size(); ii++) {
        unsigned int rep = Repeats[ii];
        if (rep > 0) {
            std::map<unsigned int, unsigned int>::const_iterator it1 = Usage.find(rep);
            fprintf(fout, "%sAddr %4d, Repeat %10d, Usage %d\n", GetIndent(indent+1), ii, rep, (it1 != Usage.end()) ? it1 -> second : 0);
        }
    }
}

#define MAX_CHANNELS_PER_PORT 12
#define MAX_PORTS_PER_SLOT 7
#define MAX_CHANNELS_PER_SLOT (MAX_CHANNELS_PER_PORT * MAX_PORTS_PER_SLOT)
#define NUM_DR_PORTS_PER_SLOT (MAX_PORTS_PER_SLOT * 2)

static bool IsClockPin(int channel) {
    if ((channel >= 0) && (channel < MAX_CHANNELS_PER_SLOT)) {
        return (((channel % MAX_CHANNELS_PER_PORT) >> 0x1) == 0x5);
    }
    return false;
}

static int GetPortIndex(int channel) {
    return (int) (channel / MAX_CHANNELS_PER_PORT);
}

// This creates a unique number for each half (data and clock) of each port across all slots.
static int GetSlotPortIndex(int slot, int channel)
{
    int slot_offs = slot * NUM_DR_PORTS_PER_SLOT;
    int chan_offs = (channel / MAX_CHANNELS_PER_PORT);
    int type_offs = IsClockPin(channel) ? MAX_PORTS_PER_SLOT : 0;
    int sp = slot_offs + chan_offs + type_offs;
    if ((sp == 14) && ((slot != 1) || (channel > 8))) fprintf(stdout, "SlotPort 14 from slot %d, channel %d, slot_offs %d, chan_offs %d, type_offs %d\n", slot, channel, slot_offs, chan_offs, type_offs);
    return slot_offs + chan_offs + type_offs;
//    return (slot * NUM_DR_PORTS_PER_SLOT) + (channel / MAX_CHANNELS_PER_PORT) + IsClockPin(channel) ? MAX_PORTS_PER_SLOT : 0;
}

static int GetWordIndex(int channel) {
    // 0:  Msk[15:0], 2'b00, PE[6:0][Alt-Central-En, Central-En]
    // 1:  Msk[47:16]
    // 2:  Msk[71:48]
    static int WordIndex[84] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // port 0
        0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, // port 1
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, // port 2
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, // port 3
        1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, // port 4
        2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, // port 5
        2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2  // port 6
    };

    return WordIndex[channel];
}

static int GetMaskOffset(int channel) {
    // 0:  Msk[15:0], 2'b00, PE[6:0][Alt-Central-En, Central-En]
    // 1:  Msk[47:16]
    // 2:  Msk[71:48]    
    static int MaskOffset[84] = {
        16, 17, 18, 19, 20, 21, 22, 23, 24, 24, 25, 25, // port 0
        26, 27, 28, 29, 30, 31, 32, 33, 34, 34, 35, 35, // port 1
        36, 37, 38, 39, 40, 41, 42, 43, 44, 44, 45, 45, // port 2
        46, 47, 48, 49, 50, 51, 52, 53, 54, 54, 55, 55, // port 3
        56, 57, 58, 59, 60, 61, 62, 63, 64, 64, 65, 65, // port 4
        66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 76, // port 5
        77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 87  // port 6
    };

    return MaskOffset[channel];
}

// -----------------------------------------------------------------------------
// RA_IOSet::RA_IOSet
// -----------------------------------------------------------------------------
RA_IOSet::
RA_IOSet (NSResourceAllocatorSlice &parent, bool is_ka) :
    Parent(&parent),
    IsKA(is_ka),
    WFCIdToIndex(),
    WFCIndexToId(),
    DirIdReqs(),
    NumWFCompilers(0),
    HWAddrDirIdUsage(),
    DirIdHWAddr(),
    HWData(),
    AvailHWAddrs()
{
    InitResolveData();
}


// -----------------------------------------------------------------------------
// RA_IOSet::~RA_IOSet
// -----------------------------------------------------------------------------
RA_IOSet::
~RA_IOSet ()
{
}


// -----------------------------------------------------------------------------
// DirIdReqData - Support structure for the RA_IOSet class
// -----------------------------------------------------------------------------
DirIdStatus DirIdReqData::
GetStatus() const
{
    return Status;
}

void DirIdReqData::
SetStatus(int bits)
{
    Status = DirIdStatus(Status | bits);
}

void DirIdReqData::
ResetStatus(int bits)
{
    Status = DirIdStatus(Status & ~bits);
}


// -----------------------------------------------------------------------------
// RA_IOSet::AddWFCompiler atomic operation; clean up data structures
// -----------------------------------------------------------------------------
void RA_IOSet::
AddWFCompiler(int wfc_id)
{
    InitResolveData();
}


// -----------------------------------------------------------------------------
// RA_IOSet::RemoveWFCompiler atomic operation; clean up data structures
// -----------------------------------------------------------------------------
void RA_IOSet::
RemoveWFCompiler(int wfc_id)
{
    // Remove the wfcompiler from the requirements list
    for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1)
        Unsubmit (wfc_id, it1->first);
    InitResolveData();
}


// -----------------------------------------------------------------------------
// RA_IOSet::Submit
// -----------------------------------------------------------------------------
void RA_IOSet::
Submit (unsigned int wfcomp_id, unsigned int dir_id)
{
    if (wfcomp_id >= WFCIdToIndex.size())
        WFCIdToIndex.resize(wfcomp_id + 1, -1);
    if (WFCIdToIndex[wfcomp_id] == -1) {
        WFCIdToIndex[wfcomp_id] = NumWFCompilers;

        // update the reverse lookup
        if (NumWFCompilers >= WFCIndexToId.size())
            WFCIndexToId.resize(NumWFCompilers + 1, -1);
        if (WFCIndexToId[NumWFCompilers] == -1)
            WFCIndexToId[NumWFCompilers] = wfcomp_id;

        NumWFCompilers++;
    }

    int wfcomp_index = WFCIdToIndex[wfcomp_id];
    int word_index = wfcomp_index / WORD_SIZE;
    int bit_index = wfcomp_index % WORD_SIZE;

    if (word_index >= DirIdReqs[dir_id].WFCIndexes.size())
        for (auto dir_iter = DirIdReqs.begin(); dir_iter != DirIdReqs.end(); ++dir_iter)
            dir_iter->second.WFCIndexes.resize(word_index + 1); // resize all the wfc_bit arrays
    std::vector<unsigned int> &wfc_bits = DirIdReqs[dir_id].WFCIndexes;

    int wfc_bit = 0x1 << bit_index;
    if ((wfc_bits[word_index] & wfc_bit) == 0) {
        wfc_bits[word_index] |= wfc_bit;
        DirIdReqs[dir_id].SetStatus(DirIdDirty);
    }
}


// -----------------------------------------------------------------------------
// RA_IOSet::Unsubmit
// -----------------------------------------------------------------------------
void RA_IOSet::
Unsubmit (unsigned int wfcomp_id, unsigned int dir_id)
{
    if (wfcomp_id < WFCIdToIndex.size()) {
        if (WFCIdToIndex[wfcomp_id] != -1) {
            int wfcomp_index = WFCIdToIndex[wfcomp_id];
            int word_index = wfcomp_index / WORD_SIZE;
            int bit_index = wfcomp_index % WORD_SIZE;

            auto it1 = DirIdReqs.find(dir_id);
            if (it1 != DirIdReqs.end()) {
                // remove the DirId from the DirIdReqs
                DirIdStatus dir_status = DirIdVirgin;
                std::vector<unsigned int> &wfc_bits = DirIdReqs[dir_id].WFCIndexes;
                if (word_index < wfc_bits.size()) {
                    unsigned int wfc_bit = 0x1 << bit_index;
                    if ((wfc_bits[word_index] & wfc_bit) != 0) {
                        wfc_bits[word_index] &= ~(0x1 << bit_index);
                        dir_status = DirIdDirty;
                    }
                }

                // determine if the DirId is still in use; remove it if no WFCompilers are using it
                bool dir_id_in_use = false;
                for (int ii=0; ii<wfc_bits.size(); ++ii) {
                    if (wfc_bits[ii] != 0) {
                        dir_id_in_use = true;
                        break;
                    }
                }
                if (dir_id_in_use == false)
                    dir_status = DirIdStatus(dir_status | DirIdDelete);
                it1->second.SetStatus(dir_status);
            }
        }
    }
}


// -----------------------------------------------------------------------------
// RA_IOSet::GetDirIds
// -----------------------------------------------------------------------------
void RA_IOSet::
GetDirIds (unsigned int wfcomp_id, std::set<unsigned int>& dir_ids) const
{
    if (wfcomp_id < WFCIdToIndex.size()) {
        if (WFCIdToIndex[wfcomp_id] != -1) {

            int wfcomp_index = WFCIdToIndex[wfcomp_id];
            int word_index = wfcomp_index / WORD_SIZE;
            int bit_index = wfcomp_index % WORD_SIZE;

            for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
                const std::vector<unsigned int> &wfc_bits = it1->second.WFCIndexes;
                if (word_index < wfc_bits.size()) {
                    unsigned int wfc_bit = 0x1 << bit_index;
                    if ((wfc_bits[word_index] & wfc_bit) != 0) {
                        dir_ids.insert (it1->first);
                    }
                }
            }
        }
    }
}



// -----------------------------------------------------------------------------
// RA_IOSet::AssignReqToHWAddr
// -----------------------------------------------------------------------------
void RA_IOSet::
AssignReqToHWAddr(std::map<unsigned int, DirIdReqData>::const_iterator it, std::vector<int> &WFCUsages)
{
    for (int ii=0; ii<it->second.WFCIndexes.size(); ++ii) {
        unsigned int wfc_bits = it->second.WFCIndexes[ii];
        int shift = 0;
        while (wfc_bits != 0) {
            if (wfc_bits & 0x1) {
                int wfc_index = (ii * WORD_SIZE) + shift;
                WFCUsages[wfc_index] = it->first;
            }
            wfc_bits = wfc_bits >> 0x1;
            shift++;
        }
    }
}


// -----------------------------------------------------------------------------
// RA_IOSet::ClearResolveData(). This method clears all resolved data to an
// unresolved state. It also marks all requirements as unresolved (dirty).
// -----------------------------------------------------------------------------
void RA_IOSet::
InitResolveData()
{
    for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1)
        it1->second.SetStatus(DirIdDirty);

    for (int ii=0; ii<HWAddrDirIdUsage.size(); ++ii)
        HWAddrDirIdUsage[ii].clear();
    HWAddrDirIdUsage.clear();

    AvailHWAddrs.clear();

    int max_addr = IsKA == true ? MP_MAX_IOS_ADDR - 1 : MP_MAX_IOS_ADDR; // Addr 511 is reserved for TxRxPipeAlignment in the WFCompiler; hence "MP_MAX_IOS_ADDR-1"
        for (int ii=0; ii<max_addr; ++ii)
            AvailHWAddrs.insert(ii);

    DirIdHWAddr.clear();
}


// -----------------------------------------------------------------------------
// RA_IOSet::Resolve(). This method is used to assign hardware addresses for
// each of the DirId requirements. It operates on temporary data for incremental
// purposes. It returns TRUE if all the requirements fit into the available
// hardware addresses; it returns FALSE otherwise.
// -----------------------------------------------------------------------------
bool RA_IOSet::
Resolve(std::vector<std::vector<int> > &Temp_HWAddrDirIdUsage)
{
    bool status = true;
    int num_hw_locs_req = 0;
    for (auto it1 = DirIdReqs.cbegin(); it1 != DirIdReqs.end(); ++it1)
        if (it1->second.GetStatus() & DirIdDirty)
            num_hw_locs_req++;

    int num_hw_locs_avail = AvailHWAddrs.size();
    bool use_compression = num_hw_locs_req > num_hw_locs_avail ? true : false;

    if (use_compression == true) {
        // compress based on mutually exclusive usage of DirIds across the WFCompilers
        int virtual_hw_addr = 0;
        for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
            if (it1->second.GetStatus() & DirIdDirty) {
                if (virtual_hw_addr >= Temp_HWAddrDirIdUsage.size())
                    Temp_HWAddrDirIdUsage.resize(virtual_hw_addr + 1);

                // merge the requirements into Temp_HWAddrDirIdUsage
                std::vector<int> &Usages = Temp_HWAddrDirIdUsage[virtual_hw_addr];
                virtual_hw_addr++;
                Usages.resize (NumWFCompilers, -1);
                AssignReqToHWAddr(it1, Usages);
                it1->second.ResetStatus(DirIdDirty);

                // create an array of WFCompiler Usages that will contain all the OR'd WFCompilers
                std::vector<unsigned int> CompressedWFCIndexes;
                CompressedWFCIndexes.resize (NumWFCompilers, -1);
                for (int ii=0; ii<it1->second.WFCIndexes.size(); ++ii)
                    CompressedWFCIndexes[ii] = it1->second.WFCIndexes[ii];

                // look for mutual exclusive DirIds
                for (auto it2 = DirIdReqs.begin(); it2 != DirIdReqs.end(); ++it2) {
                    if ((it1->first != it2->first) && (it2->second.GetStatus() & DirIdDirty)) {
                        // check if DirId from "it2" can be compressed with what we have so far in CompressedWFCIndexes
                        bool compress = true;
                        for (int ii=0; ii<it2->second.WFCIndexes.size(); ++ii) {
                            if ((it2->second.WFCIndexes[ii] & CompressedWFCIndexes[ii]) != 0) {
                                compress = false;
                                break;
                            }
                        }
                        if (compress == true) {
                            for (int ii=0; ii<it2->second.WFCIndexes.size(); ++ii)
                                CompressedWFCIndexes[ii] |= it2->second.WFCIndexes[ii];
                            it2->second.ResetStatus(DirIdDirty);
                            // update the hardware address map with the requirements from "it2"
                            AssignReqToHWAddr(it2, Usages);
                        }
                    }
                }
            }
        }

        if (virtual_hw_addr > num_hw_locs_avail)
            status = false;

        if (status == false) {
            // ran out of time sets; set the dirty status of all the DirIds that were just resolved
            int temp_size = Temp_HWAddrDirIdUsage.size();
            for (int ii=0; ii<temp_size; ++ii) {
                int usage_size = Temp_HWAddrDirIdUsage[ii].size();
                for (int jj=0; jj<usage_size; ++jj) {
                    int dir_id = Temp_HWAddrDirIdUsage[ii][jj];
                    if (dir_id != -1)
                        DirIdReqs[dir_id].SetStatus(DirIdDirty);
                }
            }
        }
    }
    else {
        // transfer requirements straight over to hardware addresses
        int virtual_hw_addr = 0;
        for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
            if (it1->second.GetStatus() & DirIdDirty) {
                if (virtual_hw_addr >= Temp_HWAddrDirIdUsage.size())
                    Temp_HWAddrDirIdUsage.resize(virtual_hw_addr + 1);

                std::vector<int> &Usages = Temp_HWAddrDirIdUsage[virtual_hw_addr];
                virtual_hw_addr++;
                Usages.resize (NumWFCompilers, -1);
                AssignReqToHWAddr(it1, Usages);
                it1->second.ResetStatus(DirIdDirty);
            }
        }
    }

    return status;
}


// -----------------------------------------------------------------------------
// RA_IOSet::ExecPrep. ExecPrep will resolve the DirId requirements and provide
// physical hardware addresses for each. ExecPrep will compress the usages
// should the number of requirements exceed the hardware's IOSet mememory.
// -----------------------------------------------------------------------------
bool RA_IOSet::
ExecPrep ()
{
    // Deal with incremental edits.
    // Step 1) First look for DirIds that were removed
    for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
        if (it1->second.GetStatus() & DirIdDelete) {
	    bool remove_dir_id = true;
            for (int ii=0; ii<it1->second.WFCIndexes.size(); ++ii) {
                if (it1->second.WFCIndexes[ii] != 0) {
                    remove_dir_id = false;
                    break;
                }
            }
            if (remove_dir_id == true) {
                // 1A) Find the (potential) other DirIds that are compressed with this DirId, mark
                //     those DirIds as dirty for re-resolve
                // 1B) Remove the target DirId, and all the DirIds that were compressed with it,
                //     from the hardware address map (HWAddrDirIdUsage)
                // 1C) Mark this hw_address as available
                // 1D) Remove the target DirId from the requirements list (DirIdReqs)
                auto it2 = DirIdHWAddr.find(it1->first);
                if (it2 != DirIdHWAddr.end()) {
                    int hw_addr = it2->second;
                    if (hw_addr < HWAddrDirIdUsage.size()) {
                        for (int ii=0; ii<HWAddrDirIdUsage[hw_addr].size(); ++ii) {
                            int dir_id = HWAddrDirIdUsage[hw_addr][ii];
                            if (dir_id >= 0) {
                                auto it3 = DirIdReqs.find(dir_id);
                                if (it3 != DirIdReqs.end())
                                    // 1A) Mark DirId, that were previously comparessed with the DirID 
                                    //     that is going away as "dirty". This will cause these DirIDs
                                    //     to be re-resolved.
                                    DirIdReqs[dir_id].SetStatus(DirIdDirty);
                                // 1B) Remove the deleted DirId from the resolved hardware address map
                                HWAddrDirIdUsage[hw_addr][ii] = -1;
                            }
                        }
                        // 1C) mark this address as available
                        AvailHWAddrs.insert(hw_addr);
                        DirIdHWAddr.erase(it2);
                    }
                }
                // 1D) remove this DirId from the requirements
                it1->second.WFCIndexes.clear();
            }
            else {
                it1->second.ResetStatus(DirIdDelete);
                it1->second.SetStatus(DirIdDirty);
            }
        }
    }

    // 1D) remove this DirId from the requirements
    std::map<unsigned int, DirIdReqData>::iterator it1 = DirIdReqs.begin();
    while (it1 != DirIdReqs.end()) {
        if (it1->second.GetStatus() & DirIdDelete)
            DirIdReqs.erase (it1++);
        else
            ++it1;
    }

    // Deal with incremental edits.
    // Step 2) Second, look for DirId marked as Dirty, but were previously
    // assigned to a HW address (from another WFCompiler). Check to see if
    // compression was used on this DirId. If so, mark the DirIds used with
    // this DirId as dirty - and remove them from the hardware map
    for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
        if (it1->second.GetStatus() & DirIdDirty) {
            auto it2 = DirIdHWAddr.find(it1->first);
            if (it2 != DirIdHWAddr.end()) {
                int hw_addr = it2->first;
                if (hw_addr < HWAddrDirIdUsage.size()) {
                    bool uses_compression = false;
                    for (int ii=0; ii<HWAddrDirIdUsage[hw_addr].size(); ++ii) {
                        int other_dir_id = HWAddrDirIdUsage[hw_addr][ii];
                        if ((other_dir_id >= 0) && (other_dir_id != it1->first)) {
                            uses_compression = true;
                            break;
                        }
                    }
                    if (uses_compression == true) {
                        for (int ii=0; ii<HWAddrDirIdUsage[hw_addr].size(); ++ii)
                            if (HWAddrDirIdUsage[hw_addr][ii] != -1)
                                HWAddrDirIdUsage[hw_addr][ii] = -1;
                        AvailHWAddrs.insert(hw_addr);
                        DirIdHWAddr.erase(it2);
                    }
                }
            }
        }
    }

    // Deal with incremental edits
    // Step 3:3) Now that the deleted DirIds are removed (step 1:3), and the map is uncompressed
    // for DirIds that were marked as dirty (step 2:3), we can assign the existing hardware
    // address to already existing DirId that came in via a different WFCompiler. This condition
    // is detected as a "dirty" DirId that has a hardware assignment in DirIdHWAddr
    for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
        if (it1->second.GetStatus() & DirIdDirty) {
            auto it2 = DirIdHWAddr.find(it1->first);
            if (it2 != DirIdHWAddr.end()) {
                // use previous hw assignment
                int hw_addr = DirIdHWAddr[it1->first];
                if (hw_addr >= HWAddrDirIdUsage.size())
                    HWAddrDirIdUsage.resize(hw_addr + 1);

                std::vector<int> &WFCUsages = HWAddrDirIdUsage[hw_addr];
                if (NumWFCompilers > WFCUsages.size())
                    WFCUsages.resize(NumWFCompilers);

                AssignReqToHWAddr (it1, WFCUsages);
                it1->second.ResetStatus(DirIdDirty);
                AvailHWAddrs.erase(it1->first);
            }
        }
    }

    // Resolve the DirIds marked as "dirty". The following logic (decision tree) is used:
    //  - Resolve the requirements to hardware addresses
    //  - IF requirements fit in the hardware then
    //    -- program the hardware
    //  - ELSE
    //    -- IF incremental edit was used
    //       --- Erase all resolved data (clean slate)
    //       --- Resolve the requirements to hardware addresses
    //       --- IF requirements fit in the hardware then
    //           ---- program the hardware
    //       --- ELSE
    //           ---- user resolve error (too many requirements)
    //    -- ELSE
    //       --- user resolve error (too many requirements)

    bool status = true;
    std::vector<std::vector<int> > Temp_HWAddrDirIdUsage;
    bool notify_pattern_system = false;
    if (Resolve(Temp_HWAddrDirIdUsage) == true) {
        // transfer temp data into member data (OR in the new data with potential existing data)
        for (int ii=0; ii<Temp_HWAddrDirIdUsage.size(); ++ii) {
            std::set<int>::iterator it1 = AvailHWAddrs.begin();
            if (it1 != AvailHWAddrs.end()) {
                int hw_addr = *it1;
                if ((hw_addr+1) > HWAddrDirIdUsage.size())
                    HWAddrDirIdUsage.resize(hw_addr+1);
                int usage_size = Temp_HWAddrDirIdUsage[ii].size();
                if (usage_size > HWAddrDirIdUsage[hw_addr].size())
                    HWAddrDirIdUsage[hw_addr].resize(usage_size, -1);

                for (int jj=0; jj<usage_size; ++jj) {
                    int dir_id = Temp_HWAddrDirIdUsage[ii][jj];
                    if (dir_id != -1) {
                        DirIdHWAddr[dir_id] = hw_addr;
                        HWAddrDirIdUsage[hw_addr][jj] = dir_id;
                    }
                }
                AvailHWAddrs.erase(it1);
                notify_pattern_system = true;

            }
            else {
                status = false;
            }
        }
    }
    else {
        int max_addr = IsKA == true ? MP_MAX_IOS_ADDR - 1 : MP_MAX_IOS_ADDR;
        bool incremental_resolve = AvailHWAddrs.size() != max_addr;
        if (incremental_resolve == true) {
            // clear the resolved data, and resolve from scratch
            InitResolveData();
            int temp_size = Temp_HWAddrDirIdUsage.size();
            for (int ii=0; ii<temp_size; ++ii)
                Temp_HWAddrDirIdUsage[ii].clear();
            Temp_HWAddrDirIdUsage.clear();
            
            if (Resolve(Temp_HWAddrDirIdUsage) == true) {
                // transfer temp data into member data (OR in the new data with potential existing data)
                for (int ii=0; ii<Temp_HWAddrDirIdUsage.size(); ++ii) {
                    std::set<int>::iterator it1 = AvailHWAddrs.begin();
                    if (it1 != AvailHWAddrs.end()) {
                        int hw_addr = *it1;
                        if (hw_addr > HWAddrDirIdUsage.size())
                            HWAddrDirIdUsage.resize(hw_addr+1);
                        int usage_size = Temp_HWAddrDirIdUsage[ii].size();
                        if (usage_size > HWAddrDirIdUsage[hw_addr].size())
                            HWAddrDirIdUsage[hw_addr].resize(usage_size, -1);

                        for (int jj=0; jj<usage_size; ++jj) {
                            int dir_id = Temp_HWAddrDirIdUsage[ii][jj];
                            if (dir_id != -1) {
                                DirIdHWAddr[dir_id] = hw_addr;
                                HWAddrDirIdUsage[hw_addr][jj] = dir_id;
                            }
                        }
                        AvailHWAddrs.erase(it1);
                        notify_pattern_system = true;
                    }
                    else {
                        status = false;
                    }
                }
            }
            else {
                status = false;
            }
        }
        status = false;
    }

    if (status == false) {
        char buff[65535];
        int max_addr = IsKA == true ? MP_MAX_IOS_ADDR - 1 : MP_MAX_IOS_ADDR; // Addr 511 is reserved for TxRxPipeAlignment in the WFCompiler; hence "MP_MAX_IOS_ADDR-1"
        sprintf(buff, "Pattern Namespace %s requires %zd IOSet locations. The %s instrument is limited to %d IOSet locations per Pattern Namespace. A pattern vector containing a unique direction signature (input, output, and mask) across the pins consumes 1 IOSet.",  
                (const char *)Parent -> GetParentName(),
                Temp_HWAddrDirIdUsage.size(),
                GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                max_addr);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
    }

    if (notify_pattern_system == true) {
        UTLPatternNamespaceSupport ns = Parent -> GetNamespace();
        if (ns.Valid()) {
            const UTLDigitalSlice &slice = Parent -> GetSlice();
            Parent->IncPatternDataTransactionCount();
        }
    }

    return status;
}

static int mp_find_dir_in_pat(unsigned int dir_id, std::string &pat_name, int wfcid, const UTLDigitalSlice &slice)
{
    pat_name = "";
    UTLDigitalSetupSupport dig(wfcid);
    if (dig.Valid()) {
        int npats = dig.GetNumPatterns();
        for (int pi = 0; pi < npats; pi++) {
            UTLPatternSupport pat = dig.GetPattern(pi);
            if (pat.Valid()) {
                UTLSrcPatVarSupport src_pat = pat.GetSourcePatternVar(slice);
                if (src_pat.Valid()) {
                    std::vector<unsigned int> LU = src_pat.GetLDirIdToDirIdLookup();
                    int ldir_id = -1;
                    for (int ii = 0; ii < LU.size(); ii++) {
                        if (LU[ii] == dir_id) {
                            ldir_id = ii;
                            break;
                        }
                    }
                    std::set<unsigned int> dir_ids;
                    src_pat.GetDirIdsBySlice(slice, dir_ids);
                    if (dir_ids.find(dir_id) != dir_ids.end()) {		// DirId is used somewhere in pattern
                        int nblocks = src_pat.GetNumBlocks();
                        int vec_off = 0;
                        for (int blk = 0; blk < nblocks; blk++) {
                            std::vector<unsigned int> dir_list;
                            src_pat.GetVectorDirIdsBySlice(slice, blk, dir_list);
                            for (int ii = 0; ii < dir_list.size(); ii++) {
                                if (dir_list[ii] == ldir_id) {
                                    pat_name = src_pat.GetName();
                                    return (vec_off + ii) / slice.GetDataRatio();
                                }
                            }
                            vec_off += dir_list.size();
                        }
                    }
                }
            }
        }
    }
    return -1;
}

static const char *mp_get_dir_name(int dir)
{
     switch(dir) {
           case UTLCCellSupport::AM_DIR_INPUT:		return "Input (Drive)";
           case UTLCCellSupport::AM_DIR_OUTPUT:		return "Output (Compare)";
           case UTLCCellSupport::AM_DIR_MASK:		return "Mask (Compare)";
           case UTLCCellSupport::AM_DIR_BOTH:		return "Both (Drive and Compare)";
           default:					return "Unknown";
     }
}

struct mp_PortDirInfo {
    int Pgid;
    int Site;
    int Dir;
    int DirAttr;

    mp_PortDirInfo() : Dir(UTLCCellSupport::AM_DIR_UNDEF), DirAttr(0), Pgid(-1), Site(0) { }
    bool Valid() const { return (Pgid >= 0); }
};

struct mp_PinDirInfo {
    int Slot;
    int Chan;
    int Site;

    mp_PinDirInfo(int slot = -1, int chan = -1, int site = 0) : Slot(slot), Chan(chan), Site(site) { }
};

// The following keep track of the Direction HW attributes for a specific port. It
// processes the drive enable and up to 10 compare mask bits. For each defined
// state there is a valid flag that is exactly 16 bits above it. The drive enable
// is put in bit 0, the default drive enable is put into bit 1, and the compare enable 
// bits start at bit 4. CV = Compare Valid, DV = Drive Valid, Cx = Compare channel, 
// DD = Drive Default, and DE = Drive Enable.
//
// 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
// -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- 
// CV CV CV CV CV CV CV CV CV CV       DV DV       C9 C8 C7 C6 C4 C4 C3 C2 C1 C0       DD DE - Data pins
//                            CV       DV DV                                  C0       DD DE - Clock pins
//
static int GetDirectionAttr(int dir, int wfc_dir, int chan)
{
    int dr_ena = ((dir == UTLCCellSupport::AM_DIR_INPUT) || (dir == UTLCCellSupport::AM_DIR_BOTH)) ? 1 : 0;
    int cp_mask = ((dir == UTLCCellSupport::AM_DIR_INPUT) || (dir == UTLCCellSupport::AM_DIR_MASK)) ? 1 : 0;
    int ret = 0;
    switch(wfc_dir) {
        case LSDriveOn:
            ret = 0x20002;	// set drive on as default
            break;
        case LSDriveOff:
            ret = 0x20000;	// set drive off as default
            break;
        default:
            ret = dr_ena | 0x10000;
            break;
    }
    int offs = IsClockPin(chan) ? 4 : 4 + (chan % MAX_CHANNELS_PER_PORT);
    ret += (cp_mask << offs) | (0x10000 << offs);
    return ret;
}

static bool TestDirectionAttr(int d1, int d2)
{
    int mask = ((d1 >> 16) & 0xFFF1) & ((d2 >> 16) & 0xFFF1);
    return ((d1 & mask) != (d2 & mask)) ? false : true;
}

static int MergeDirectionAttr(int d1, int d2)
{
    	// d2 is the first in
    if (d2 & 0x20000)		// D2 has the default set
        return (d1 & 0xFFF1FFF1) | d2;
    return d1 | d2;
}

static bool DirAttrDrEna(int d1)
{
    if ((d1 & 0x10000) == 0)		// No forced direction, used default
        return (d1 & 0x2) ? true : false;
    return (d1 & 0x1) ? true : false;
}

static bool DirAttrCpDef(int d1, int chan)
{
    int offs = IsClockPin(chan) ? 20 : 20 + (chan % MAX_CHANNELS_PER_PORT);
    return (d1 & (0x1 << offs)) ? true : false;
}

static bool DirAttrCpMask(int d1, int chan)
{
    int offs = IsClockPin(chan) ? 4 : 4 + (chan % MAX_CHANNELS_PER_PORT);
    return (d1 & (0x1 << offs)) ? false : true;
}


// Validate proper usage of the DirId information. The WFCompiler PinMode setting that determines if a
// pin has a fixed direction (input only, output only, or bidirect) is factored in and the busses are
// checked to insure there is no conflict of direction for any DirId on any port.
bool RA_IOSet::
Validate()
{
    bool status = true;
    DirData.clear();
    const NSResourceAllocator *RA = Parent -> GetParent();
	// Collect pgids with slot and channel of each site
    std::map<int, std::vector<mp_PinDirInfo> > pgid_info;
    const PinML &pins = Parent -> GetPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::Instance()->GetHWType());
    utl_IPinMLIter pinItr;
    for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); pinItr++)
        pgid_info[(*pinItr).GetPgid()].push_back(mp_PinDirInfo((*pinItr).GetBoardSlot(), (*pinItr).GetBoardChannel(), (*pinItr).GetSite()));

	// Walk each DirId and sort the information per port, factor out any contributions from pins 
	// with fixed direction PinMode settings, and validate each port (data or clock) uses consistent
	// direction. Fault and return false if any port is not used correctly.
    std::map<int, std::set<int> > error_done;
    for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
        UTLDirIdSupport dir_id(it1 -> first);
        auto it2 = DirIdReqs.find(it1 -> first);
        if (dir_id.Valid() && (it2 != DirIdReqs.end())) {
            std::vector<int> dirid_data = dir_id.GetDirectionData();
		// indexed by slot/port combination
            std::map<int, mp_PortDirInfo> port_dirs;
            if (dirid_data.size() > 0) {
                int hw_addr = DirIdHWAddr[it1 -> first];
		// Walk each WFCompiler
                for (int ii = 0; ii < it2 -> second.WFCIndexes.size(); ++ii) {
                    if (it2 -> second.WFCIndexes[ii] != 0) {
                        for (int bit = 0; bit < WORD_SIZE; bit++) {
                            if (it2 -> second.WFCIndexes[ii] & (1 << bit)) {
				// This WFCompiler is using this DirId
                                int wfcindex = (ii * WORD_SIZE) + bit;
                                if ((wfcindex >= 0) && (wfcindex < WFCIndexToId.size())) {
                                    const std::vector<std::set<int> > &pin_directions = RA -> GetLSInfo(WFCIndexToId[wfcindex]);
					// Walk each pin and see if the PinModes for this WFCmopiler and see if the DirId is relevant.
					// If the user forces the pin direction in the WFCompiler PinModes then we do not want to make
					// a decision or fault on the overall port due to this pin on this WFCompiler. This is needed so 
					// the user can have mixture of direction on the same port and control it with PinModes.
                                    for (auto pit = pgid_info.begin(); pit != pgid_info.end(); ++pit) {
                                        int pgid = pit -> first;
                                        if ((pgid >= 0) && (pgid < dirid_data.size()) && (dirid_data[pgid] > UTLCCellSupport::AM_SOURCE_UNDEF)) {
                                            int direction = dirid_data[pgid];
                                            int wfc_dir = (pin_directions[LSDriveOn].find(pgid) != pin_directions[LSDriveOn].end()) ? LSDriveOn :
                                                          (pin_directions[LSDriveOff].find(pgid) != pin_directions[LSDriveOff].end()) ? LSDriveOff : LSDrivePat;
                                            for (auto it3 = pgid_info[pgid].begin(); it3 != pgid_info[pgid].end(); ++it3) {
                                                int slotport = GetSlotPortIndex(it3 -> Slot, it3 -> Chan); 
                                                int dattr = GetDirectionAttr(direction, wfc_dir, it3 -> Chan);
                                                if ((port_dirs.find(slotport) == port_dirs.end()) || (port_dirs[slotport].Valid() == false)) {
                                                        port_dirs[slotport].Pgid = pgid;
                                                        port_dirs[slotport].Site = it3 -> Site;
                                                        port_dirs[slotport].Dir = direction;
                                                        port_dirs[slotport].DirAttr = dattr;
                                                        DirData[hw_addr][slotport] = dattr;
                                                }
                                                else if (TestDirectionAttr(dattr, port_dirs[slotport].DirAttr) == false) {
                                                    if (error_done[pgid].find(slotport) == error_done[pgid].end()) {
							// Error condition
                                                        char buff[16384];
                                                        PinM TPin = UTL_GetPinMFromPgid(pgid);
                                                        int tsite = it3 -> Site;
                                                        PinM RPin = UTL_GetPinMFromPgid(port_dirs[slotport].Pgid);
                                                        int rsite = port_dirs[slotport].Site;
                                                        int slot = slotport / NUM_DR_PORTS_PER_SLOT;
                                                        int port = slotport % MAX_CHANNELS_PER_PORT;
                                                        bool is_clock = (slotport % NUM_DR_PORTS_PER_SLOT) >= MAX_CHANNELS_PER_PORT ? true : false;
                                                        int st_chan = (port * MAX_CHANNELS_PER_PORT) + (is_clock ? 10 : 0);
                                                        int sp_chan = st_chan + (is_clock ? 1 : 9);
                                                        std::string pat_name;
                                                        int pat_vec = mp_find_dir_in_pat(it1 -> first, pat_name, WFCIndexToId[wfcindex], Parent -> GetSlice());
                                                        sprintf(buff, "Pattern Namespace %s, %s in slot %d, port %d %s pins (channels %d - %d)\nhas a conflict in direction for pattern %s, vector %d. %s, site %d for this\nvector uses direction %s but direction was determined as %s by Pin %s, site %d.\nThere can be multiple vectors with this error.",  
                                                                (const  char *)Parent -> GetParentName(), GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                                                                slot, port, is_clock ? "Clock" : "Data", st_chan, sp_chan, pat_name.c_str(), pat_vec, 
                                                            (const char *)TPin.GetName(), tsite, mp_get_dir_name(direction), mp_get_dir_name(port_dirs[slotport].Dir),
                                                            (const char *)RPin.GetName(), rsite);
                                                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                                                        error_done[pgid].insert(slotport);
                                                    }
                                                    status = false;
                                                }
                                                else {
                                                    int merged_dattr = MergeDirectionAttr(dattr, port_dirs[slotport].DirAttr);
                                                    port_dirs[slotport].DirAttr = merged_dattr;
                                                    DirData[hw_addr][slotport] = merged_dattr;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }         
        }
    }

    return status;
}

// Build will build up the load data needed for Execute
bool RA_IOSet::
Build()
{
    if (Parent == NULL)
        return false;
    bool status = Validate();
    if (status == false)
        return false;
    std::set<int> slots, hw_addrs;
    const PinML &pins = Parent -> GetPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::Instance()->GetHWType());
    utl_IPinMLIter pinItr;
    for (pinItr = ipins.Begin(); !pinItr.End(); pinItr++)
        slots.insert((*pinItr).GetBoardSlot());
    HWData.clear();
    int ka_offset = IsKA == true ? MP_MAX_IOS_ADDR : 0;
    int ii;
    HWData.resize(WFCIndexToId.size());
    for (int wfc = 0; wfc < WFCIndexToId.size(); wfc++) {	// For each WFCompiler
        hw_addrs.clear();			    		// have to clear it each time through
        int wfc_wd = wfc / WORD_SIZE;
        int wfc_bit = 1 << (wfc % WORD_SIZE);
        for (auto it1 = DirIdReqs.begin(); it1 != DirIdReqs.end(); ++it1) {
            unsigned int dir_id = it1 -> first;
            auto it2 = DirIdHWAddr.find(it1 -> first);
            if (it2 != DirIdHWAddr.end()) {
                int hw_addr = DirIdHWAddr[it1 -> first] + ka_offset;
                // Initialize this address for each WFC that uses it
                bool addr_valid = false;
                if ((wfc_wd < it1 -> second.WFCIndexes.size()) && (it1 -> second.WFCIndexes[wfc_wd] & wfc_bit)) {
                    hw_addrs.insert(hw_addr);
                    Parent -> GlobalDirIdToIOSTableEntry[it1 -> first] = hw_addr;
                }
            }
        }
        if ((hw_addrs.size() > 0) && (slots.size() > 0)) {
            std::map<int, std::map<int, std::vector<unsigned int> > > &hwdata = HWData[wfc];
            for (auto it3 = slots.begin(); it3 != slots.end(); ++it3) {
                for (auto it4 = hw_addrs.begin(); it4 != hw_addrs.end(); ++it4) {
                    std::vector<unsigned int> &slot_info = hwdata[*it3][*it4];
                    slot_info.resize(NUM_WORDS_PER_IOSET, -1);
                    slot_info[0] &= 0xFFFF0000;		// zero out drive enable bits
                    slot_info[2] &= 0x00FFFFFF;		// zero out unused mask bits
                }
            }
            // go back and setup the channel information as needed
            for (auto it4 = hw_addrs.begin(); it4 != hw_addrs.end(); ++it4) {
                for (pinItr = ipins.Begin(); !pinItr.End(); pinItr++) {
                    int pgid = (*pinItr).GetPgid();
                    int slot = (*pinItr).GetBoardSlot();
                    int chan = (*pinItr).GetBoardChannel();
                    int slotport = GetSlotPortIndex(slot, chan);
		    int index = *it4 - ka_offset; // DirData is always index starting at 0
                    int dir_attr = DirData[index][slotport];
                    if (dir_attr != 0) {
                        unsigned int dr_mask = 0, cp_mask = 0xFFFFFFFF;
                        int word_index = -1;
                        if (DirAttrDrEna(dir_attr)) {
                            int portIdx = GetPortIndex(chan);
                            unsigned int mask = IsClockPin(chan) ? (0x2 << (portIdx * 2)) : (0x1 << (portIdx * 2));
                            dr_mask |= mask;
                        }
                        if (DirAttrCpDef(dir_attr, chan) && DirAttrCpMask(dir_attr, chan)) {
                            word_index = GetWordIndex(chan);
                            int mask_offset = GetMaskOffset(chan);
                            cp_mask &= ~(0x1 << (mask_offset - word_index * WORD_SIZE));
                        }
                        if ((dr_mask != 0) || (cp_mask != 0xFFFFFFFF)) {
                            auto it5 = hwdata.find(slot);
                            if (it5 != hwdata.end()) {
                                auto it6 = it5 -> second.find(*it4);
                                if (it6 != it5 -> second.end()) {
                                    if (dr_mask != 0)
                                        it6 -> second[0] |= dr_mask;
                                if (cp_mask != 0xFFFFFFFF)
                                        it6 -> second[word_index] &= cp_mask;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

// Execute each section, load as needed into the hardware
bool RA_IOSet::
Execute(int wfcomp_id)
{
    int wfcindex = (wfcomp_id < WFCIdToIndex.size()) ? WFCIdToIndex[wfcomp_id] : -1;
    if (wfcindex < 0)
        return true;
    const PinML &pins = Parent -> GetPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::Instance()->GetHWType());
    Core::Resource res = ipins.GetFilteredTesterBusResource();
    if (res.any() == false)
        return true;            // No channels for this slice
    if (wfcindex >= HWData.size())
        return true;            // Must have been an error previous, defensive programming
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        int slot = segItr.getSlotId();
        auto it1 = HWData[wfcindex].find(slot);
        if (it1 != HWData[wfcindex].end()) {
            for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2) {
                reg.write(IOS_MAP_P, IOS_MAP_P_INC_WE | IOS_MAP_P_PTR_WE | ((it2 -> first << IOS_MAP_P_PTR_OFFSET) & IOS_MAP_P_PTR));
                for (int ii = 0; ii < it2 -> second.size(); ii++)
                    reg.write(IOS_MAP_DAT0, it2 -> second[ii]);
            }
        }
    }
    return true;
}

const std::map<int, std::vector<unsigned int> > &RA_IOSet::
GetDirectionHW(int wfcomp_id, int slot)
{
    if ((wfcomp_id >= 0) && (wfcomp_id < WFCIdToIndex.size())) {
        int wfcindex = WFCIdToIndex[wfcomp_id];
        if ((wfcindex >= 0) && (wfcindex < HWData.size())) {
            auto it1 = HWData[wfcindex].find(slot);
            if (it1 != HWData[wfcindex].end())
                return it1 -> second;
        }
    }
    static std::map<int, std::vector<unsigned int> > NIL;
    return NIL;
}

// -----------------------------------------------------------------------------
// RA_IOSet::DebugDump
// -----------------------------------------------------------------------------
void RA_IOSet::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "\n%sBegin of RA_IOSet::DebugDump\n", GetIndent(indent));

    fprintf (fout, "\n%sNumWFCompilers: %d, IsKA: %s\n", GetIndent(indent+1), NumWFCompilers, IsKA == true ? "TRUE" : "FALSE");
    fprintf (fout, "\n%sWFCIdToIndex Content (size: %zd)\n", GetIndent(indent+1), WFCIdToIndex.size());
    int ii;
    for (ii=0; ii<WFCIdToIndex.size(); ++ii)
        if (WFCIdToIndex[ii] != -1)
            fprintf (fout, "%sWFCIdToIndex[%2d] = %2d\n", GetIndent(indent+2), ii, WFCIdToIndex[ii]);

    fprintf (fout, "\n%sWFCIndexToId Content (size: %zd)\n", GetIndent(indent+1), WFCIndexToId.size());
    for (int ii=0; ii<WFCIndexToId.size(); ++ii)
        fprintf (fout, "%sWFCIndexToId[%2d] = %2d\n", GetIndent(indent+2), ii, WFCIndexToId[ii]);

    fprintf (fout, "\n%sDirIdReqs Content (size: %zd):\n", GetIndent(indent+1), DirIdReqs.size());
    for (auto it1 = DirIdReqs.cbegin(); it1 != DirIdReqs.end(); ++it1) {
        fprintf (fout, "%sDirId: 0x%08x, Status: 0x%08x - ", GetIndent(indent+2), it1->first, it1->second.GetStatus());
        for (ii=0; ii<it1->second.WFCIndexes.size(); ++ii) {
            if (ii == 0)
                fprintf (fout, "[%d]:0x%08x", ii, it1->second.WFCIndexes[ii]);
            else
                fprintf (fout, ", [%d]:0x%08x", ii, it1->second.WFCIndexes[ii]);
        }
        fprintf (fout, "\n");
    }

    fprintf (fout, "\n%sHWAddrDirIdUsage Content (size: %zd):\n", GetIndent(indent+1), HWAddrDirIdUsage.size());
    for (ii=0; ii<HWAddrDirIdUsage.size(); ++ii) {
        fprintf (fout, "%sHWAddr:%3d", GetIndent(indent+2), ii);
        for (int jj=0; jj<HWAddrDirIdUsage[ii].size(); ++jj) {
            char buff[128];
            sprintf (buff, "0x%08x", HWAddrDirIdUsage[ii][jj]);
            if (jj == 0)
                fprintf (fout, " | [%2d]:%s", jj, HWAddrDirIdUsage[ii][jj] != 0xffffffff ? buff : "----------");
            else
                fprintf (fout, ", [%2d]:%s", jj, HWAddrDirIdUsage[ii][jj] != 0xffffffff ? buff : "----------");
        }
        fprintf (fout, "\n");
    }

    fprintf (fout, "\n%sDirIdHWAddr Content (size: %zd):\n", GetIndent(indent+1), DirIdHWAddr.size());
    for (auto it1 = DirIdHWAddr.begin(); it1 != DirIdHWAddr.end(); ++it1)
        fprintf (fout, "%sDirIdHWAddr[0x%08x]: %d\n", GetIndent(indent+2), it1->first, it1->second);

    fprintf (fout, "\n%sAvailHWAddrs Content (size: %zd): ", GetIndent(indent+1), AvailHWAddrs.size());
    bool do_once = true;
    for (auto it1 = AvailHWAddrs.begin(); it1 != AvailHWAddrs.end(); ++it1) {
        if (do_once == true) {
            fprintf (fout, "%d", *it1);
            do_once = false;
        }
        else
            fprintf (fout, ", %d", *it1);
    }
    fprintf (fout, "\n");

    // dump IOS table
    int wfc;
    for (wfc = 0; wfc < HWData.size(); wfc++) {
        if (HWData[wfc].size() > 0) {
            UTLDigitalSetupSupport dig(WFCIndexToId[wfc]);
            fprintf(fout, "\n%sWFCompiler %s (ID %d) Direction Register Data    \n", GetIndent(indent+1), (const char *)dig.GetName(), WFCIndexToId[wfc]);
            fprintf(fout, "%sSlot  HWAddr     WORD_2      WORD_1      WORD_0    \n", GetIndent(indent+1));
            fprintf(fout, "%s---------------------------------------------------\n", GetIndent(indent+1));
            for (auto it2 = HWData[wfc].begin(); it2 != HWData[wfc].end(); ++it2) {
                int slot = it2 -> first;
                for (auto it3 = it2 -> second.begin(); it3 != it2 -> second.end(); ++it3) {
                    int hw_addr = it3 -> first;
                    if (it3 -> second.size() == NUM_WORDS_PER_IOSET)
                        fprintf(fout, "%s%4d  %6d   0x%08X  0x%08X  0x%08X\n", GetIndent(indent+1), slot, hw_addr, it3 -> second[2], it3 -> second[1], it3 -> second[0]);
                }
            }
        }
    }
    
#if 0           // This information is very verbose.
    fprintf(fout, "\n%sDirection Data\n", GetIndent(indent+1));
    fprintf(fout, "%sIndex  Slot  Port  Which  DrEna  CpMask\n", GetIndent(indent+1));
    fprintf(fout, "%s---------------------------------------\n", GetIndent(indent+1));
    for (auto it4 = DirData.begin(); it4 != DirData.end(); ++it4) {
        fprintf(fout, "%sDirData DirId %d:\n", GetIndent(indent+1), it4 -> first);
        for (auto it5 = it4 -> second.begin(); it5 != it4 -> second.end(); ++it5) {
            int slot = it5 -> first / NUM_DR_PORTS_PER_SLOT;
            int port = it5 -> first % MAX_PORTS_PER_SLOT;
            bool is_clock = (it5 -> first % NUM_DR_PORTS_PER_SLOT) >= MAX_PORTS_PER_SLOT ? true : false;
            fprintf(fout, "%s%5d  %4d  %4d  %5s  %5d  0x%04X\n", GetIndent(indent+1), 
                    it5 -> first,
                    slot,
                    port,
                    is_clock ? "Clock" : "Data",
                    GetDirAttrDrEna(it5 -> second),
                    GetDirAttrCpMask(it5 -> second));
        }
    }
#endif

    fprintf (fout, "%sEnd of RA_IOSet::DebugDump\n", GetIndent(indent));
}

// ***************************************************************************** 
// The MP Resource Allocator is created and accessed per pattern namespace id.
// The allocator manage list of wfcompilers and their associated digital slices.
NSResourceAllocatorSlice::
NSResourceAllocatorSlice (const NSResourceAllocator &parent, int slice_index, const UTLDigitalSlice &slice) :
    Parent(&parent),
    SliceIndex(slice_index),
    Slice(slice),
    SlicePinML (),
    SlicePins (),
    RepeatI(*this),
    GlobalDirIdToIOSTableEntry(),
    IOSets(*this, false),
    IOSetsKA(*this, true),
    PinDataLookUp (),
    PatternDataTransactionCount(0)
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        SlicePinML = ns.GetPins(Slice);
        if (SlicePinML.Valid()) {
            int maxPin = MP_GetLargestPgid(SlicePinML);
            SlicePins.resize(maxPin + 1, false);
            // get all IPinML resources
            utl_IPinML iPins = UTL_GetInternalPinML(SlicePinML);
            iPins.SetFilter(WFCompilerManager::Instance()->GetHWType());
            // walk through all pins and make assignments
            for (utl_IPinMLIter it = iPins.Begin(NO_SITES); !it.End(); ++it) {
                SlicePins[(*it).GetPgid()] = true;
            }
        }
    }
}

NSResourceAllocatorSlice::
~NSResourceAllocatorSlice () {
    SlicePins.clear();
    PinDataLookUp.clear();
}

bool NSResourceAllocatorSlice::
IsValidPin(int pin) const {
    // check for valid slice pin
    if ((pin >= 0) && pin < SlicePins.size())
        return SlicePins[pin];
    else
        return false;
}

const int NSResourceAllocatorSlice::
GetIOSMapEntryIndex(unsigned int dirId) const
{
    std::map<unsigned int, int>::const_iterator it = GlobalDirIdToIOSTableEntry.find(dirId);
    if (it != GlobalDirIdToIOSTableEntry.end())
        return it -> second;
    return -1;
}

// Get the hardware data out for testing
void NSResourceAllocatorSlice::
GetIOSHWInfo(int wfcId, int slot, std::map<int, std::vector<unsigned int> > &info)
{
    info.clear();
    const std::map<int, std::vector<unsigned int> > &hwdata1 = IOSets.GetDirectionHW(wfcId, slot);
    for (auto it1 = hwdata1.begin(); it1 != hwdata1.end(); ++it1)
        info[it1 -> first] = it1 -> second;
    const std::map<int, std::vector<unsigned int> > &hwdata2 = IOSetsKA.GetDirectionHW(wfcId, slot);
    for (auto it2 = hwdata2.begin(); it2 != hwdata2.end(); ++it2)
        info[it2 -> first] = it2 -> second;
}

bool NSResourceAllocatorSlice::
ResolveRPTI()
{
    std::set<unsigned int> patterns;
    // get ns allocator
    // Walk the WFCompilers and get the total setup of patterns
    int nwfcomps = Parent -> GetNumWFCompilers();
    int ii;
    for (int wfc = 0; wfc < nwfcomps; wfc++) {
        const WFCompiler *WFC = Parent -> GetWFCompiler(wfc);
        if (WFC != NULL) {
            UTLWFCompilerSupport wfcomp(WFC -> GetWFCId());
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
    }
    // Walk the patterns and get the RPTI usage
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType mp_pattype(MP_PAT, digital_typeid, Slice.GetDataRatio());

    std::set<unsigned int>::iterator it1;
    for (it1 = patterns.begin(); it1 != patterns.end(); ++it1) {
        UTLPatternSupport pat(*it1);
        if (pat.Valid()) {
            UTLInstrPatVarSupport translv = pat.GetTranslatedPatternVar(Slice, mp_pattype);
            if (translv.Valid()) {
                MP_PatternLV *MPLV = MP_PatternLVManager::Instance() -> GetPatternLV(translv.GetID());
                if (MPLV != NULL) {
                  const std::map<unsigned int, std::vector<int> > &RPTIData = MPLV -> GetRptILookupTable();
                  if (RPTIData.size() > 0)
                      RepeatI.Submit(RPTIData);
                }
            }
        }
    }
    return RepeatI.ExecPrep();
}

// Get my parent
const NSResourceAllocator *NSResourceAllocatorSlice::
GetParent() const
{
    return Parent;
}

const StringS NSResourceAllocatorSlice::
GetParentName() const
{
    if (Parent != NULL) {
        UTLPatternNamespaceSupport nis = Parent -> GetNamespace();
        if (nis.Valid())
            return nis.GetName();
    }
    return "Unknown";
}

UTLPatternNamespaceSupport NSResourceAllocatorSlice::
GetNamespace() const
{
    return Parent -> GetNamespace();
}


const UTLDigitalSlice &NSResourceAllocatorSlice::
GetSlice() const {
    return Slice;
}

const PinML &NSResourceAllocatorSlice::
GetPins() const {
    return SlicePinML;
}

// return information for Pattern Load driver
const MP_DataLookUp &NSResourceAllocatorSlice::
GetPatternData(int pin) const {
    if (pin >= 0 && pin < PinDataLookUp.size()) {
        return PinDataLookUp[pin];
    }
    // invalid pin
    static MP_DataLookUp PD_NIL;
    return PD_NIL;
}

// RPTI addresses indexed by Pattern local index
const std::map<unsigned int, int> &NSResourceAllocatorSlice::
GetRPTIAddr() const {
    return RepeatI.GetAssignments();
}

// Incremental Pattern edit service, use zero to clear a value
int NSResourceAllocatorSlice::
ModifyRPTI(unsigned int PatId, unsigned int repeat, unsigned int orig_repeat) {
    return RepeatI.Modify(PatId, repeat, orig_repeat);
}


// house keeping methods for when WFCompilers are added/removed
void NSResourceAllocatorSlice::
AddWFCompiler(int wfc_id)
{
    IOSets.AddWFCompiler(wfc_id);
    IOSetsKA.AddWFCompiler(wfc_id);
}


// house keeping methods for when WFCompilers are added/removed
void NSResourceAllocatorSlice::
RemoveWFCompiler(int wfc_id)
{
    IOSets.RemoveWFCompiler(wfc_id);
    IOSetsKA.RemoveWFCompiler(wfc_id);
}


void NSResourceAllocatorSlice::
Submit (unsigned int wfcomp_id, unsigned int dir_id) {
    UTLDirIdSupport dir_id_support(dir_id);
    std::vector<int> dir_id_data = dir_id_support.GetDirectionData();
    if (dir_id_data.back() == 0)		// last location identifies KAP
	IOSets.Submit (wfcomp_id, dir_id);
    else
	IOSetsKA.Submit (wfcomp_id, dir_id);
}

void NSResourceAllocatorSlice::
Unsubmit (unsigned int wfcomp_id, unsigned int dir_id) {
    UTLDirIdSupport dir_id_support(dir_id);
    std::vector<int> dir_id_data = dir_id_support.GetDirectionData();
    if (dir_id_data.back() == 0)
	IOSets.Unsubmit (wfcomp_id, dir_id);
    else
	IOSetsKA.Unsubmit (wfcomp_id, dir_id);
}

void NSResourceAllocatorSlice::
GetDirIds (unsigned int wfcomp_id, std::set<unsigned int>& dir_ids) const
{
    dir_ids.clear();
    IOSets.GetDirIds (wfcomp_id, dir_ids);
    IOSetsKA.GetDirIds (wfcomp_id, dir_ids);
}

// set pattern data
void  NSResourceAllocatorSlice::
SetPatternData (int pin, unsigned int gcellId, unsigned char data) {
    if (pin >= PinDataLookUp.size()) {
        PinDataLookUp.resize(pin + 1);
    }
    // possible data overwrite
    PinDataLookUp[pin][gcellId] = data;
}

// Process all data
bool NSResourceAllocatorSlice::
ExecPrep () {
    bool status = true;

    // resolve the RPTI
    status &= ResolveRPTI();

    // resolve the IOSets for non keep-alive patterns
    status &= IOSets.ExecPrep();

    // resolve the IOSet for keep-alive patterns
    status &= IOSetsKA.ExecPrep();

    // build IOS map
    if (status == true) {
        GlobalDirIdToIOSTableEntry.clear();
        status &= IOSets.Build();
        status &= IOSetsKA.Build();
    }

    return status;
}

// Load to HW
bool NSResourceAllocatorSlice::
Execute (int wfcId) {
    bool status = true;
    
    // get namespace
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        // Execute the IOSets as needed
        status &= IOSets.Execute(wfcId);
        status &= IOSetsKA.Execute(wfcId);
    } // valid namespace
    
    // load RPTIs
    status &= RepeatI.Execute(wfcId);

    // return
    return status;
}

// Dump debug info.
void NSResourceAllocatorSlice::
DebugDump(FILE *fout, int indent) const
{
    bool status = true;

    fprintf(fout, "\n%sResourceAllocatorSlice for Slice Index: %d, DomainId: %d, DataRatio: %d\n", GetIndent(indent), SliceIndex, Slice.GetDomainId(), Slice.GetDataRatio());

    for (std::map<unsigned int, int>::const_iterator iter = GlobalDirIdToIOSTableEntry.begin(); iter != GlobalDirIdToIOSTableEntry.end(); ++iter)
        fprintf(fout, "%s  GlobalDirIdToIOSTableEntry[0x%08x] = %d\n",  GetIndent(indent), (*iter).first, GetIOSMapEntryIndex((*iter).first));

    RepeatI.DebugDump(fout, indent + 1);
    IOSets.DebugDump(fout, indent + 1);
    IOSetsKA.DebugDump(fout, indent + 1);

    // dump Pattern Data
    fprintf(fout, "\n%sPattern Data Lookup Table (0xb2b1b0, with b2 == IO_BIT; b1 == MASK_BIT; and b0 == DATA_BIT.)\n", GetIndent(indent));
    for (int pinIdx = 0; pinIdx < SlicePins.size(); ++pinIdx) {
        if (IsValidPin(pinIdx)) {
            fprintf(fout, "%sPin Name %20s pgid %6d \n", GetIndent(indent+1), UTL_GetPinName(pinIdx), pinIdx);
            fprintf(fout, "%s------------------------------------------- \n", GetIndent(indent+1));
            const MP_DataLookUp &pinData =  GetPatternData(pinIdx);
            for (MP_DataLookUp::const_iterator pItr = pinData.begin(); pItr != pinData.end(); ++pItr) {
                fprintf(fout, "%sDataLookup[%10d] = 0x%1x (%1d) \n", GetIndent(indent+1), (*pItr).first, (*pItr).second, (*pItr).second);
            }
        }
    }
}

// ***************************************************************************** 
// The MP Resource Allocator is created and accessed per pattern namespace id.
// The allocator manage list of wfcompilers and their associated digital slices.
NSResourceAllocator::
NSResourceAllocator (unsigned int id) :
    Id(id),
    RASlices(),
    WFCompilers()
{
    UTLPatternNamespaceSupport ns(Id);
    if (ns.Valid()) {
        UTLDigitalSliceIter siter = ns.GetDigitalSliceIter();
        for (; !siter.End(); ++siter) {
            NSResourceAllocatorSlice *RASlice = new NSResourceAllocatorSlice(*this, RASlices.size(), *siter);
            RASlices.push_back(RASlice);
        }
    }
    else { throw std::runtime_error("Internal issue in MP::NSResourceAllocator::NSResourceAllocator"); }
}

NSResourceAllocator::
~NSResourceAllocator () {
    for (NSResourceAllocatorSliceArray::iterator raItr(RASlices.begin()); raItr != RASlices.end(); ++raItr) {
        if ((*raItr) != NULL)
            delete *raItr;
    }
    RASlices.clear();
    WFCompilers.clear();
    RsrcAllocManager::Instance() -> RemoveResourceAllocator(Id);
}

// Get a Slice based off UTLDigitalSlice   - will allocate as needed  
NSResourceAllocatorSlice *NSResourceAllocator::
GetSlice(const UTLDigitalSlice &slice) {
    for (int ii = 0; ii < RASlices.size(); ii++)
        if (RASlices[ii] != NULL)
            if (RASlices[ii] -> GetSlice() == slice)
                return RASlices[ii];
    // create new one
    NSResourceAllocatorSlice *RASlice = new NSResourceAllocatorSlice(Id, RASlices.size(), slice);
    RASlices.push_back(RASlice);
    return  RASlices.back();    
}


 // Get the number of Slices in this class  
int NSResourceAllocator::
GetNumSlices() const {
    return RASlices.size();
}

// Get a Slice based off slice index
NSResourceAllocatorSlice *NSResourceAllocator::
GetSlice(int slice_index) {
    if ((slice_index >= 0) && (slice_index < RASlices.size()))
        return RASlices[slice_index];
    return NULL;
}

// const version for making queries  
const NSResourceAllocatorSlice *NSResourceAllocator::
GetSlice(int slice_index) const {
    if ((slice_index >= 0) && (slice_index < RASlices.size()))
        return RASlices[slice_index];
    return NULL;
}

// wfc submits
void NSResourceAllocator::
SubmitWFCompiler(const WFCompiler &wfc) {
    unsigned int id(wfc.GetWFCId());
    if (id >= WFCompilers.size())
        WFCompilers.resize (id + 1, NULL);
    if (WFCompilers[id] == NULL) {
	// A new WFCompiler is being added
	WFCompilers[id] = &wfc;
	for (int ii=0; ii<GetNumSlices(); ++ii) {
	    NSResourceAllocatorSlice *ra_slice = GetSlice(ii);
	    if (ra_slice != NULL) 
		ra_slice->AddWFCompiler(id);
	}
    }
}

// wfc unsubmits
void NSResourceAllocator::
UnsubmitWFCompiler(unsigned int wfcId) {
    if (wfcId < WFCompilers.size()) {
	if (WFCompilers[wfcId] != NULL) {
	    // An old WFCompiler is being deleted
	    for (int ii=0; ii<GetNumSlices(); ++ii) {
		NSResourceAllocatorSlice *ra_slice = GetSlice(ii);
		if (ra_slice != NULL) 
		    ra_slice->RemoveWFCompiler(wfcId);
	    }
	    WFCompilers[wfcId] = NULL;
	}
    }
    bool delete_me = true;
    for (int wfc = 0; wfc < WFCompilers.size(); wfc++)
	if (WFCompilers[wfc] != NULL)
	    delete_me = false;
    if (delete_me == true)
	delete this;
}

// Number of wfc submitted
int NSResourceAllocator::
GetNumWFCompilers() const
{
    return WFCompilers.size();
}

// get wfc by id
const WFCompiler *NSResourceAllocator::
GetWFCompiler(int wfcId) const {
    if (wfcId < WFCompilers.size())
        return WFCompilers[wfcId];
    // return
    return NULL;
}

// Submit low speed overall setting so it can be used to filter out conflicts
void NSResourceAllocator::
SubmitLS(unsigned int wfcId, int pgid, const LSDirection direction)
{
    if ((wfcId >= 0) && (direction >= LSDrivePat) && (direction <= LSDriveOff)) {
        std::vector<std::set<int> > &arr = PinDirections[wfcId];
        arr.resize(LSDriveOff + 1);
        PinML pins = UTL_GetPinMLFromPgid(pgid);
        if (pins.GetNumPins() > 0) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::Instance()->GetHWType());
            for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); pinItr++)
                arr[direction].insert((*pinItr).GetPgid());
        }
    }
}

// Clear all low speed direction information for WFCompiler before submitting
void NSResourceAllocator::
UnsubmitLS(unsigned int wfcId)
{
    auto it1 = PinDirections.find(wfcId);
    if (it1 != PinDirections.end())
        PinDirections.erase(it1);
}

// Get the information for my WFCompiler
const std::vector<std::set<int> > &NSResourceAllocator::
GetLSInfo(int wfcId) const
{
    auto it1 = ((NSResourceAllocator *)this) -> PinDirections.find(wfcId);
    if (it1 != PinDirections.end()) {
        if (it1 -> second.empty())
            it1 -> second.resize(LSDriveOff + 1);	// Make sure it is big enough
        return it1 -> second;
    }
    static std::vector<std::set<int> > NIL;
    if (NIL.empty())
        NIL.resize(LSDriveOff + 1);	// Make sure it is big enough
    return NIL;
}

// Process all data
bool NSResourceAllocator::
ExecPrep () {
    bool status = true;

    for (int ii = 0; ii < RASlices.size(); ii++) {
        if (RASlices[ii] != NULL) {
            status = RASlices[ii] -> ExecPrep();
            // drop outs on first failure
            if (status == false)
                return status;
        } // valid slice
    } // all slices
    // return
    return status;
}

// Load to HW
bool NSResourceAllocator::
Execute (int wfcId) {
    
    bool status = true;
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    
    // load ios map, rptis & others
    for (int ii = 0; ii < RASlices.size(); ii++) {
        if (RASlices[ii] != NULL) {
            status = RASlices[ii] -> Execute(wfcId);
            // drop outs on first failure
            if (status == false)
                return status;
        } // valid slice
    } // all slices

    // return
    return status;

}

// Get the Pattern Namespace class instance
UTLPatternNamespaceSupport NSResourceAllocator::
GetNamespace() const
{
    return UTLPatternNamespaceSupport(Id);
}

// Dump debug info.
void NSResourceAllocator::
DebugDump(FILE *fout, int indent) const
{
    fprintf(fout, "\n%sResourceAllocator Namespace Id: %d\n", GetIndent(indent), Id);

    int ii;
    int num_wfcs = GetNumWFCompilers();
    for (ii = 0; ii < num_wfcs; ii++) {
	const WFCompiler *wfc = GetWFCompiler(ii);
	if (wfc != NULL) {
	    UTLWFCompilerSupport wfcomp(wfc->GetWFCId());
	    fprintf(fout, "%sWFCompilers[%d:%d] = %s (WFCId: %d)\n", GetIndent(indent+1), ii, num_wfcs, (const char *)wfcomp.GetParentName(), wfc->GetWFCId());
	}
    }

    for (auto it1 = PinDirections.begin(); it1 != PinDirections.end(); ++it1) {
        if (it1 -> second.size() > 0) {
            UTLDigitalSetupSupport dig(it1 -> first);
            fprintf(fout, "%sWFCompiler %s (ID %d) Pin Directions\n", GetIndent(indent+1), (const char *)dig.GetName(), it1 -> first);
            for (ii = 0; ii < it1 -> second.size(); ii++) {
                switch(ii) {
                    case LSDrivePat:
                        fprintf(fout, "%s%10s Pgids: ", GetIndent(indent+2), "DrivePat");
                        break;
                    case LSDriveOn:
                        fprintf(fout, "%s%10s Pgids: ", GetIndent(indent+2), "DriveOn");
                        break;
                    case LSDriveOff:
                        fprintf(fout, "%s%10s Pgids: ", GetIndent(indent+2), "DriveOff");
                        break;
                    default:
                        break;
                }
                int num = 0;
                for (auto it6 = it1 -> second[ii].begin(); it6 != it1 -> second[ii].end(); ++it6) {
                    if (num > 0)
                        fprintf(fout, ", %d", *it6);
                    else
                        fprintf(fout, "%d", *it6);
                    num++;
                }
                fprintf(fout, "\n");
            }
        }
    }

    // dump all ra slices
    fprintf(fout, "\n%sDump of RASlices, NumSlices: %d\n", GetIndent(indent), GetNumSlices());
    for (int ii = 0; ii < GetNumSlices(); ii++) {
	const NSResourceAllocatorSlice *ra_slice = GetSlice(ii);
	if (ra_slice != NULL) 
            ra_slice-> DebugDump(fout, indent + 1);
    }
}

//#define MP_FORCE_MOON_ALIGN
//#define MP_DO_PERIOD_DEBUG 
//#define MP_DO_PIPE_ALIGN_DEBUG
//#define MP_DO_PIPE_CREEP_DEBUG
//#define MP_SHOW_PIPE_ALIGN_TIME

// ***************************************************************************** 
// The MP Resource Allocator Manager will be accessed via a singleton interface.
// Its sole service is to create & provide per namespace resource allocators
// ***************************************************************************** 
RsrcAllocManager::
RsrcAllocManager () : RsrcAllocs(), PgidToSignalIdVector(), SignalCount(0), RemovedIds()
{
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    UpdatePgidToSignalId();
    if (ResourceByUid.empty()) {
        Core::Resource all_res(UTL_PHX_BOARD_NAME_MP1);
        for (Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr)
            ResourceByUid[(*segItr).currRegisterBus() -> getUid()] = *segItr;
    }
}

RsrcAllocManager::
~RsrcAllocManager ()
{
    // clean up
    for (NSResourceAllocatorArray::iterator raItr(RsrcAllocs.begin()); raItr != RsrcAllocs.end(); ++raItr) {
        if ((*raItr) != NULL)
            delete *raItr;
    }
    RsrcAllocs.clear();
}

RsrcAllocManager * RsrcAllocManager::
Instance ()
{
    if (rsrcAllocManager == NULL) {
        rsrcAllocManager = new RsrcAllocManager ();
    }
    // return
    return rsrcAllocManager;
}

int RsrcAllocManager::
GetNumResourceAllocators() const
{
    return RsrcAllocs.size();
}

void RsrcAllocManager::
RemoveResourceAllocator(unsigned int id)
{
    if (id < RsrcAllocs.size())
        RsrcAllocs[id] = NULL;
}

NSResourceAllocator * RsrcAllocManager::
GetResourceAllocator (unsigned int id, bool create)
{
    if (create == true) {
        if (id >= RsrcAllocs.size())
            RsrcAllocs.resize(id + 1, NULL);
        if (RsrcAllocs[id] == NULL)
            RsrcAllocs[id] = new NSResourceAllocator (id);
        return RsrcAllocs[id];
    }
    if (id < RsrcAllocs.size())
        return RsrcAllocs[id];
    return NULL;
}

OperationMode RsrcAllocManager::
GetOperationMode()
{
    return OperMode;
}

void RsrcAllocManager::
ProgramOperationMode()
{
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    if (allPins.Valid()) {

    Core::Resource mpRsrcs(Core::Resource(LTXC::UTL_PHX_HWTYPE_MP1));
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    SitesContext site_cxt(LOADED_SITES_TYPE);
    unsigned int mpat_csr_data = MPAT_CSR_HS_RC_WE | (OperMode == Mode1066Mbit ? MPAT_CSR_HS_RC : 0);
    unsigned int clc_csr_data = CLC_CSR_HS_RC_WE | (OperMode == Mode1066Mbit ? CLC_CSR_HS_RC : 0);
    for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(MPAT_CSR, mpat_csr_data);
        reg.write(CLC_CSR, clc_csr_data);
    }
    }
}

void RsrcAllocManager::
UpdatePgidToSignalId()
{
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    std::vector<int> new_pins;
    std::vector<int> new_ids;
    int ii;
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    static bool mp_Force800Mode = (getenv("ForceMP800") != NULL) ? true : false;
    OperMode = (mp_Force800Mode) ? Mode800Mbit : Mode1066Mbit;
    if (allPins.Valid()) {
        int maxPin = MP_GetLargestPgid(allPins);
        new_ids.resize (maxPin + 1, -1);
        // get all IPinML resources
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(WFCompilerManager::Instance()->GetHWType());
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
        for (utl_IPinMLIter it2 = iPins.Begin(); !it2.End(); ++it2) {
            int port_index = GetPortIndex((*it2).GetBoardChannel());
            if (port_index >= 4) {		// if any channels found in ports 4, 5, or 6 cause downgrade
                OperMode = Mode800Mbit;
                break;
            }
        }
        ProgramOperationMode();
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

const std::vector<int> & RsrcAllocManager::
GetPgidToSignalIdVector() const
{
    return PgidToSignalIdVector;
}

static long double mp_DefaultMinPeriod = 7.5e-9 / 8.0;
static long double mp_DefaultMaxPeriod = 15.0e-9 / 8.0;
static long double mp_DefaultMinMarker = 0.0;
static long double mp_DefaultMaxMarker = 10.0e-9;
static long double mp_PeriodSteps = 192.0;
static long double mp_MarkerSteps = 768;
static long double mp_800MbitRatio = 10.0e-9 / 7.5e-9;
static long double mp_PhaseDelayLSB = 80.0E-12;


// LSB weight of DDS phase offset word, expressed in pico seconds.
static double mp_POW_LSB = 80000.0 / 16384.0;  // approx 4.88 psec

long double RsrcAllocManager::PeriodLSB = mp_DefaultMinPeriod / mp_PeriodSteps;                 // LSB of the Period 
long double RsrcAllocManager::HalfPeriodLSB = (mp_DefaultMinPeriod / mp_PeriodSteps) / 2.0;     // Half of LSB the Period resolution
long double RsrcAllocManager::PeriodMulti = 1.0 / (mp_DefaultMinPeriod / mp_PeriodSteps);       // 1 over the LSB so FPU can use multiplication

long double RsrcAllocManager::MarkerLSB = mp_DefaultMinPeriod / mp_MarkerSteps;                 // LSB of the Marker
long double RsrcAllocManager::HalfMarkerLSB = (mp_DefaultMinPeriod / mp_MarkerSteps) / 2.0;     // Half of LSB the Marker resolution
long double RsrcAllocManager::MarkerMulti = 1.0 / (mp_DefaultMinPeriod / mp_MarkerSteps);       // 1 over the LSB so FPU can use multiplication

long double RsrcAllocManager::MinPeriod = mp_DefaultMinPeriod;                                  // Minimum Period (fastest native frequency)
long double RsrcAllocManager::MaxPeriod = mp_DefaultMaxPeriod;                                  // Maximum Period (slowest native frequency)
long double RsrcAllocManager::MinMarker = mp_DefaultMinMarker;                                  // Minimum Marker (smallest T0 offset)
long double RsrcAllocManager::MaxMarker = mp_DefaultMaxMarker;                                  // Maximum Marker (largest T0 offset)
long double RsrcAllocManager::HalfMasterClock = 10.0e-9;                                        // Half the Master Clock value

std::map<int, RsrcAllocManager::PerBoardPeriodInfo> RsrcAllocManager::LastBoardPeriod;          // Period board cache
long double RsrcAllocManager::LastMasterClock = 0.0;
int RsrcAllocManager::LastRef50MoonCnt = 0;
std::vector<RsrcAllocManager::MoonAlignData> RsrcAllocManager::MoonAlignDataArr;
int RsrcAllocManager::CurrentMoonPeriod = -1;
Core::Resource RsrcAllocManager::TxRxResources;
std::vector<int> UsedPorts;
std::map<int, int> uidToIndex;
std::vector<RsrcAllocManager::TxRxPipeAlignData> RsrcAllocManager::TxRxPipeAlignDataArr;
int RsrcAllocManager::RxPipeAlignPatPid = -1;
int RsrcAllocManager::TxPipeAlignPatPid = -1;
int RsrcAllocManager::RxPipeAlignSOTPid = -1;
int RsrcAllocManager::TxPipeAlignSOTPid = -1;
bool RsrcAllocManager::TxMarkerChangeFlag = false;
bool RsrcAllocManager::RxMarkerChangeFlag = false;
OperationMode RsrcAllocManager::OperMode = Mode1066Mbit;

int RsrcAllocManager::CurrentSSId = -1;
std::vector<int> RsrcAllocManager::SSId2Index;
std::vector<int> RsrcAllocManager::SSIdStack;
std::vector<std::vector<RsrcAllocManager::SSContents> > RsrcAllocManager::SSContent;

std::map<int, Core::Resource> RsrcAllocManager::ResourceByUid;

RsrcAllocManager::PerBoardPeriodInfo::
PerBoardPeriodInfo() :
    SequencerPeriod(0),
    DecimationRate(0),
    PeriodChanged(false),
    ActiveBoard(false)
{
}


RsrcAllocManager::MoonAlignData::
MoonAlignData() :
    Ref50MoonCount(0),
    SeqMoonCount(0),
    AlignStage(-1),
    Delta(0),
    CurrentValue(0),
    PreviousValue(0),
    SimTarget(0),
    Res(),
    StageSteps(0)
{
}


RsrcAllocManager::TxRxPipeAlignData::
TxRxPipeAlignData () :
    TxRxRes(),
    AllRes(),
    repdec_rate_val(0),
    seg_order_ptr_val(0),
    seg_order_len_val(0),
    cgen_data_len_val(0),
    cgen_input_filt_csr_val(0),
    tx_t0_offset_pe_vals(),
    pe_ch_da_path_ctl_vals(),
    pe_ch_cmp_path_ctl_vals(),
    pin_state_vals(),
    pe_drv_ctl_vals(),
    tx_4ui_state_vals(),
    tx_4ui_delay_vals(),
    tx_4ui_phase_vals()
{
}


void RsrcAllocManager::TxRxPipeAlignData::
DumpCache () const
{
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    std::cout << "  Begin of TxRxPipeAlignData::DumpCache()" << std::endl;

    for (Core::RsrcItemIter iter(TxRxRes); !iter.atEnd(); ++iter)
        std::cout << "                          TxRxRes:   " << *iter << std::endl;
    for (Core::RsrcItemIter iter(AllRes); !iter.atEnd(); ++iter)
        std::cout << "                           AllRes:   " << *iter << std::endl;

    std::map<int, unsigned int>::const_iterator iter;
    std::cout << "                  repdec_rate_val: 0x" << std::hex << repdec_rate_val         << std::dec << std::endl;
    std::cout << "                seg_order_ptr_val: 0x" << std::hex << seg_order_ptr_val       << std::dec << std::endl;
    std::cout << "                seg_order_len_val: 0x" << std::hex << seg_order_len_val       << std::dec << std::endl;
    std::cout << "                cgen_data_len_val: 0x" << std::hex << cgen_data_len_val       << std::dec << std::endl;
    std::cout << "          cgen_input_filt_csr_val: 0x" << std::hex << cgen_input_filt_csr_val << std::dec << std::endl;

    for (iter = tx_t0_offset_pe_vals.begin(); iter != tx_t0_offset_pe_vals.end(); ++iter)
        std::cout << "       tx_t0_offset_pe_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;
    for (iter = pe_ch_da_path_ctl_vals.begin(); iter != pe_ch_da_path_ctl_vals.end(); ++iter)
        std::cout << "     pe_ch_da_path_ctl_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;
    for (iter = pe_ch_cmp_path_ctl_vals.begin(); iter != pe_ch_cmp_path_ctl_vals.end(); ++iter)
        std::cout << "    pe_ch_cmp_path_ctl_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;
    for (iter = pin_state_vals.begin(); iter != pin_state_vals.end(); ++iter)
        std::cout << "             pin_state_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;
    for (iter = pe_drv_ctl_vals.begin(); iter != pe_drv_ctl_vals.end(); ++iter)
        std::cout << "            pe_drv_ctl_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;

    for (iter = tx_4ui_state_vals.begin(); iter != tx_4ui_state_vals.end(); ++iter)
        std::cout << "          tx_4ui_state_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;
    for (iter = tx_4ui_delay_vals.begin(); iter != tx_4ui_delay_vals.end(); ++iter)
        std::cout << "          tx_4ui_delay_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;
    for (iter = tx_4ui_phase_vals.begin(); iter != tx_4ui_phase_vals.end(); ++iter)
        std::cout << "          tx_4ui_phase_vals[" << iter -> first << "]: 0x" << std::hex << iter -> second << std::dec << std::endl;

    std::cout << "  End of TxRxPipeAlignData::DumpCache()" << std::endl;
#endif
}

void RsrcAllocManager::TxRxPipeAlignData::
DumpRegs () const
{
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    std::cout << "  Begin of TxRxPipeAlignData::DumpRegs()" << std::endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    bool do_once_per_board = true;
    unsigned int reg_val;
    for (Core::RsrcItemIter iter(TxRxRes); !iter.atEnd(); ++iter) {
	reg.setResource(*iter);
	std::cout << std::endl << "  Resource: " << *iter << std::endl;
	if (do_once_per_board == true) {
	    reg_val = reg.read(MPAT_CSR);            std::cout << "                MPAT_CSR: 0x" << std::hex << reg_val << std::dec << std::endl;
	    reg_val = reg.read(CLC_CSR);             std::cout << "                 CLC_CSR: 0x" << std::hex << reg_val << std::dec << std::endl;
	    do_once_per_board = false;
	}
        reg_val = reg.read(PE_DRV_CTL);          std::cout << "              PE_DRV_CTL: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(PE_CH_DA_PATH_CTL);   std::cout << "       PE_CH_DA_PATH_CTL: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(PE_CH_CMP_PATH_CTL);  std::cout << "      PE_CH_CMP_PATH_CTL: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(PIN_STATE);           std::cout << "               PIN_STATE: 0x" << std::hex << reg_val << std::dec << std::endl;

        reg_val = reg.read(TX_T0_OFFSET_PE);     std::cout << "         TX_T0_OFFSET_PE: 0x" << std::hex << reg_val << std::dec << " " << reg_val * MarkerLSB << "pS" << std::endl;
        reg_val = reg.read(TX_PORT2PORT_DESKEW); std::cout << "     TX_PORT2PORT_DESKEW: 0x" << std::hex << reg_val << std::dec << " " << reg_val * MarkerLSB << "pS"  << std::dec << std::endl;
        reg_val = reg.read(PE_TX_BIT_SHIFT);     std::cout << "         PE_TX_BIT_SHIFT: 0x" << std::hex << reg_val << std::dec << std::endl;

        reg_val = reg.read(PE_TX_PHASE);         std::cout << "             PE_TX_PHASE: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(TX_PE_PHASE_ADJ);     std::cout << "         TX_PE_PHASE_ADJ: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(TX_CLK_DIV_OS);       std::cout << "         TX_CLK_DIV_OS  : 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(TX_CLK_DLY_OS);       std::cout << "         TX_CLK_DLY_OS  : 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(TX_PE_CLK_DLY_ADJ);   std::cout << "      TX_PE_CLK_DLY_ADJ : 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(RX_T0_OFFSET_CM);     std::cout << "         RX_T0_OFFSET_CM: 0x" << std::hex << (reg_val & int(RX_T0_OFFSET_CM_VAL)) << std::dec << " " << (reg_val & int(RX_T0_OFFSET_CM_VAL)) * MarkerLSB << "pS"  << std::dec << std::endl;
        reg_val = reg.read(RX_PORT2PORT_DESKEW); std::cout << "     RX_PORT2PORT_DESKEW: 0x" << std::hex << reg_val << std::dec << " " << reg_val * MarkerLSB << "pS"  << std::dec << std::endl;

        reg_val = reg.read(PE_RX_BIT_SHIFT);     std::cout << "         PE_RX_BIT_SHIFT: 0x" << std::hex << reg_val << std::dec << std::endl;

        reg_val = reg.read(PE_RX_PHASE_SHIFT);   std::cout << "       PE_RX_PHASE_SHIFT: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(PE_RX_PHASE);         std::cout << "             PE_RX_PHASE: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(RX_PE_PHASE_ADJ);     std::cout << "         RX_PE_PHASE_ADJ: 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(RX_CLK_DIV_OS);       std::cout << "         RX_CLK_DIV_OS  : 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(RX_CLK_DLY_OS);       std::cout << "         RX_CLK_DLY_OS  : 0x" << std::hex << reg_val << std::dec << std::endl;
        reg_val = reg.read(RX_PE_CLK_DLY_ADJ);   std::cout << "      RX_PE_CLK_DLY_ADJ : 0x" << std::hex << reg_val << std::dec << std::endl;
    }

    std::cout << "  End of TxRxPipeAlignData::DumpRegsCache()" << std::endl;
#endif
}

void RsrcAllocManager::
UpdateMasterClock(const long double &ratio)
{
    if (ratio != 1.0) {
        UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
        const PinML &pins = setup.GetPatternPins();
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(WFCompilerManager::Instance()->GetHWType());
        Core::Resource res = ipins.GetFilteredTesterBusResource();
        if (res.any() == true) {
            char buff[65535];
            const char *hwtype_name = GetInstrumentName(WFCompilerManager::Instance()->GetHWType());
            sprintf (buff, "PatternSetup \"%s\": Unable to program the period value for the %s instrument. The %s instrument is \
restricted to a Master Clock setting of 50MHz. A non 50MHz value was computed due to either the \"Auto Compute Base\" selection \
or a \"Primary Period\" selection within the clocking panel.\n",
                     (const char *)setup.GetName(), hwtype_name, hwtype_name);
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
        }
    }

    MinPeriod = mp_DefaultMinPeriod * ratio;
    MaxPeriod = mp_DefaultMaxPeriod * ratio;
    MaxMarker = mp_DefaultMaxMarker * ratio;

    PeriodLSB = MinPeriod / mp_PeriodSteps;
    HalfPeriodLSB = PeriodLSB / 2.0;
    PeriodMulti = 1.0 / PeriodLSB;

    MarkerLSB = MinPeriod / mp_MarkerSteps;
    HalfMarkerLSB = MarkerLSB / 2.0;
    MarkerMulti = 1.0 / MarkerLSB;

    HalfMasterClock = (10.0e-9 * ratio);
}

RsrcAllocManager::SSContents::
SSContents(int param, const Core::Resource &res, const UTL::FloatM &value) : 
    Param(param), 
    Res(res),
    Value(value)
{
}

// ***************************************************************************** 

bool RsrcAllocManager::
ValidPeriodForMode(const UTL::FloatM &per, bool show_error)
{
    double fvalue = 0.0;
    if (per.GetDataConfig() == SV_SCALAR_S)                  // siteless value
        fvalue = per.GetScalarValue();
    else {
        fvalue = 100.0;
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int ii = 0; ii < nsites; ii++)
            if (per[sites[ii]] < fvalue)
                fvalue = per[sites[ii]];
    }
    double min_per = OperMode == Mode1066Mbit ? MinPeriod : MinPeriod * mp_800MbitRatio;
    if ((fvalue + 1e-15) < min_per) {
        if (show_error) {
            char buff[1024];
            sprintf(buff, "Frequency %fMHz (%fns) higher than maximum frequency %fMHz (%fns) of operation mode for test program", 1.0 / (fvalue * 1.0e6), fvalue * 1e9, 1.0 / (min_per * 1.0e6), min_per * 1e9);
	    UTL_ReportCriticalError(buff);
        }
        return false;
    }
    return true;
}

// ***************************************************************************** 

const Core::Resource &RsrcAllocManager::
GetResourceForUid(int uid)
{
    std::map<int, Core::Resource>::iterator it1 = ResourceByUid.find(uid);
    if (it1 != ResourceByUid.end())
        return it1 -> second;
    return Core::ResourceManager::Reference().getNullResource();
}

// ***************************************************************************** 
// Execution callback for executing timing on MP

void RsrcAllocManager::
ExecMPTiming(int param, const utl_IPinML &pins, const UTL::FloatM &value)
{
    // Currently we are using a slower version of StoredStates which is implemented
    // in the ProcessSSEvent method below. If you add a register entry here you need
    // to add it into the dispatch in ProcessSSEvent as well.

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    const Core::Resource res(pins.GetFilteredTesterBusResource());

    MP_PatSeqHwAccess seqAccess;  // HELP - Checking whether we are in keep alive here is the incorrect place. This is called for each MCL entry (hence it is redundent and slows down mcl execution)
    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
        reg.setResource(segItr.getFirstResourceItem());
        if (seqAccess.isSeqInKeepAlive(reg) == true) {
            UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
            char buff[4096];
            sprintf(buff, "PatternSetup \"%s\": The %s instrument does not support changing timing parameters (period or marker values) while a keep alive pattern is active.",
                    (const char *)setup.GetName(),
                    GetInstrumentName(WFCompilerManager::Instance()->GetHWType()));
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
        }
    }

    bool record_valid = false;
    try {
        switch(param) {
            case DDS_DATA_L: {                    // Write of overall period
                SitesContext site_cxt(LOADED_SITES_TYPE);
                ExecOverallPeriod(res, value);
                record_valid = true;
                break;
            }
            case TGEN_MOON_DDS_CNT: {            // Moon alignment needed
                SitesContext site_cxt(LOADED_SITES_TYPE);
                ExecMoonAlign(hwc, reg, res, value);
                record_valid = true;
                break;
            }
            case REPDEC_RATE: {                   // Write of individual period
                if (ValidPeriodForMode(value)) {
                    SitesContext site_cxt(LOADED_SITES_TYPE);
                    ExecPeriod(res, value);
                    record_valid = true;
                }
                break;
            }
            case TX_T0_OFFSET_PE:               // Write drive marker offset values
            case RX_T0_OFFSET_PE: {             // Write compare marker offset values
                if (mp_ExecParameterCheck(param, pins, value, 0.0, MaxMarker)) {
                    ExecMarkerTiming(reg, res, param, value);
                    record_valid = true;
                }
                break;
            }
            case PE_CH_CMP_PATH_CTL: {           // Write compare marker phase values
                ExecMarkerPhase(reg, res, value);
                record_valid = true;
                break;
            }
            default: {
                break;
            }
        }
    }
    catch(std::runtime_error &e) {
        std::ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
    }

    if ((CurrentSSId >= 0) && (record_valid == true)) {
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        SSContent[CurrentSSId].push_back(SSContents(param, res, value));
    }
}

// ***************************************************************************** 
// Stored State event handler

bool RsrcAllocManager::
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
                if (localid >= SSContent.size())
                    SSContent.resize(localid + 1);
            }
            break;
        case UTL_SS_DELETE:
            if ((ssid < SSId2Index.size())) {
                int localid = SSId2Index[ssid];
                if ((localid >= 0) && (localid < SSContent.size())) {
                    SSContent[localid].clear();
                    SSId2Index[ssid] = -1;
                    SSIdStack.push_back(localid);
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
            CurrentSSId = -1;
            break;
        case UTL_SS_EXECUTE:
            do_exec = true;
            break;
    }
    if (do_exec) {
        // This is a temporary solution for StoredState functionality. Using the DataSequence feature
        // will need some work to package a solution where the sequence is executed via a CPU event.
        // We need time to build a general StoredState package using the DataSequence feature.
        // This solution calls the execution functions of the non-StoredStates functionality.
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        int localid = (ssid < SSId2Index.size()) ? SSId2Index[ssid] : -1;
        if ((localid >= 0) && (localid < SSContent.size()) && (SSContent[localid].size() > 0)) {
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register &reg(hwc.getRegister());
            for (int ii = 0; ii < SSContent[localid].size(); ii++) {
                switch(SSContent[localid][ii].Param) {
                    case DDS_DATA_L:
                        ExecOverallPeriod(SSContent[localid][ii].Res, SSContent[localid][ii].Value);
                        break;
                    case TGEN_MOON_DDS_CNT:
                        ExecMoonAlign(hwc, reg, SSContent[localid][ii].Res, SSContent[localid][ii].Value);
                        break;
                    case REPDEC_RATE:
                        ExecPeriod(SSContent[localid][ii].Res, SSContent[localid][ii].Value);
                        break;
                    case TX_T0_OFFSET_PE:
                    case RX_T0_OFFSET_PE:
                        ExecMarkerTiming(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Param, SSContent[localid][ii].Value);
                        break;
                    case PE_CH_CMP_PATH_CTL:
                        ExecMarkerPhase(reg, SSContent[localid][ii].Res, SSContent[localid][ii].Value);
                        break;
                    default:
                        break;
                }
            }
        }
    }

    return true;
}


// ***************************************************************************** 
// Start of MCL handlers

void RsrcAllocManager::
ExecOverallPeriod(const Core::Resource &res, const UTL::FloatM &value)
{
        // Compute values, compare to cache, and mark changed flag as needed
    if (value.GetDataConfig() == SV_SCALAR_S) {                 // siteless value
        double fvalue = value.GetScalarValue();
        int period_tick = (int)((fvalue - MinPeriod + HalfPeriodLSB) * PeriodMulti);
        if (period_tick < 0) period_tick = 0;
        else if (period_tick > 192) period_tick = 192;
#if defined(MP_DO_PERIOD_DEBUG)
        fprintf(stdout, "ExecOverallPeriod, period: %fns MinPeriod: %Lfns, PeriodLSB: %Lfps, HalfPeriodLSB: %Lfps, PeriodMulti: %Lf - period tick: %d\n", 
                fvalue * 1e9, MinPeriod * 1e9, PeriodLSB * 1e12, HalfPeriodLSB * 1e12, PeriodMulti, period_tick);
#endif
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
            int uid = (*segItr).currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            if (board_rec.SequencerPeriod != period_tick) {
                board_rec.PrevSequencerPeriod = board_rec.SequencerPeriod;
                board_rec.PeriodChanged = true;
                board_rec.SequencerPeriod = period_tick;
            }
        }
    }
    else {                                                      // multisite value
        std::set<int> boards_done;
        for (UTL::SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            double fvalue = value[*s1];
            int period_tick = (int)((fvalue - MinPeriod + HalfPeriodLSB) * PeriodMulti);
            if (period_tick < 0) period_tick = 0;
            else if (period_tick > 192) period_tick = 192;
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
                int uid = (*segItr).currRegisterBus() -> getUid();
                PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
                if ((boards_done.find(uid) != boards_done.end()) && (board_rec.SequencerPeriod != period_tick)) {
                   char buff[4096];
                   sprintf(buff, "Attempt to send multisite Period values to the same %s board: slot %d",
                           GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), segItr.getSlotId());
                   throw std::runtime_error(buff);
                }
                else {
                   if (board_rec.SequencerPeriod != period_tick) {
                       board_rec.PrevSequencerPeriod = board_rec.SequencerPeriod;
                       board_rec.PeriodChanged = true;
                       board_rec.SequencerPeriod = period_tick;
                   }
                   boards_done.insert(uid);
                }
            }
        }
    }
}

// ***************************************************************************** 

static const int MPMinMoonPeriod = 1000;
static const int MPMaxMoonPeriod = 10000;

static long double mp_FLCM(long double n1, long double n2)
{
    long double aa = (n1 < n2) ? n1 : n2;
    long double bb = (n1 < n2) ? n2 : n1;
    while (bb > 1e-12) {
        long double rem = fmod(aa, bb);
        aa = bb;
        bb = rem;
    }
    return (aa != 0.0) ? (n1 * n2) / aa : 1e12;         // return a real large number if it's zero
}


static void mp_CalcMoonCounts(long double ref50_per, const std::vector<long double> &seq_per, int &ref50_moon_cnt, std::vector<int> &seq_moon_cnt, int &moon_period)
{
    if (seq_per.size() > 0) {
                // Find GCD for all the periods
        long double per_gcd = mp_FLCM(ref50_per, seq_per[0]);
        int ii;
        for (ii = 1; ii < seq_per.size(); ii++)
            per_gcd = mp_FLCM(per_gcd, seq_per[ii]);
                // Find 1st multiple of moon period greater than or equal to 1us
        int64_t moon_per_multi_int = static_cast<int64_t>((1.0e-6 + (per_gcd - 1e-15)) / per_gcd);
                // Moon counters have to be even
        moon_per_multi_int = moon_per_multi_int + (moon_per_multi_int & 1LL);
                // Get the new gcd value based on insuring the moon period is 1us or greater
        long double moon_per_fs = moon_per_multi_int * per_gcd;
                // Compute the results
        ref50_moon_cnt = static_cast<int>((moon_per_fs + 1e-12) / ref50_per);
        seq_moon_cnt.resize(seq_per.size());
        for (ii = 0; ii < seq_per.size(); ii++)
            seq_moon_cnt[ii] = static_cast<int>((moon_per_fs + 1e-12) / seq_per[ii]);
        moon_period = static_cast<int>((moon_per_fs * (20.0e-9L / ref50_per)) * 1.0e9L);        // return in terms of ns
    }
    else
        moon_period = MPMaxMoonPeriod * 10;     // Will insure failure from caller
}

// ***************************************************************************** 

// Based on the frequency a different step size is programmed for the ALIGN operation.
// There are three groups:
//     800MHz or greater use default reset values: BIG 256 (313ps) MED 32 (39ps) SM 4 (4.9ps)
//     640MHz to less than 800MHz:                 BIG 320 (391ps) MED 40 (49ps) SM 4 (4.9ps)
//     533MHz to less than 640MHz:                 BIG 384 (469ps) MED 48 (59ps) SM 4 (4.9ps) 
// These values were specified by the FW team to meet a 200uS wait time needed for the
// Align Statemachine to complete. The user will be responsible for waiting a minimum
// of 200uS in their pattern (using RPTs).
//
// An update to the number of entries in the mp_AlignSteps array will require an update to the
// mp_MoonInfo[].AlignStepSizeIndex values.

static int mp_AlignSteps [] = {
    (PE_ALIGN_STEPS_BIG_WE | (256 << PE_ALIGN_STEPS_BIG_OFFSET) |   // used for 800MHz up to 1066MHz
     PE_ALIGN_STEPS_MED_WE | ( 32 << PE_ALIGN_STEPS_MED_OFFSET) |
     PE_ALIGN_STEPS_SM_WE  | (  4 << PE_ALIGN_STEPS_SM_OFFSET)  ),

    (PE_ALIGN_STEPS_BIG_WE | (320 << PE_ALIGN_STEPS_BIG_OFFSET) |   // used for 640MHz to less then 800MHz
     PE_ALIGN_STEPS_MED_WE | ( 40 << PE_ALIGN_STEPS_MED_OFFSET) |
     PE_ALIGN_STEPS_SM_WE  | (  8 << PE_ALIGN_STEPS_SM_OFFSET)  ),

    (PE_ALIGN_STEPS_BIG_WE | (384 << PE_ALIGN_STEPS_BIG_OFFSET) |   // used for 533MHz to less then 640MHz
     PE_ALIGN_STEPS_MED_WE | ( 48 << PE_ALIGN_STEPS_MED_OFFSET) |
     PE_ALIGN_STEPS_SM_WE  | (  8 << PE_ALIGN_STEPS_SM_OFFSET)  )
};

// ***************************************************************************** 

// Here are selected Register bit field definitions for the DDS.  The DDS device is the AD9956.  Data sheet 
// available from Analog Devices.  Since the DDS is accessed only via the FPGA, the DDS register definitions do
// not appear directly in the XDB bit charts.
unsigned int const DDS_INST_CFR1 = (0x00 << DDS_INST_INST_OFFSET);      // DDS Control Function Register 1
unsigned int const DDS_INST_CFR2 = (0x01 << DDS_INST_INST_OFFSET);      // DDS Control Function Register 2
unsigned int const DDS_INST_PCR0 = (0x06 << DDS_INST_INST_OFFSET);      // DDS Profile Control  Register 0
unsigned int const NUM_MP_VALID_REPDEC_RATES = 8;

struct mp_MoonSetupT {
    int PeriodIndex;
    int Ref50MoonCount;
    int SeqMoonCount;
    int MoonPeriod;
    int64_t FTW;
    int AlignStepSizeIndex; // see mp_AlignSteps for valid values
    int EVTRG_DLY_SCDLY[NUM_MP_VALID_REPDEC_RATES];  // event delay values based on DDS frequency and ratio selection
};
static struct mp_MoonSetupT mp_MoonInfo[] = { // For REPDEC rate:  1,  2,  4,  8, 16, 32, 64,128
    {   0,    102,    136,     1020,       13194139533312LL, 0, { 17, 17, 17, 17, 17, 17, 17, 17 }},  // per: 0.937500ns,   freq: 1066.666667MHz
    {   1,    386,    512,     3860,       13262859010048LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.942383ns,   freq: 1061.139896MHz
    {   2,    194,    256,     1940,       13331578486784LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.947266ns,   freq: 1055.670103MHz
    {   3,    390,    512,     3900,       13400297963520LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.952148ns,   freq: 1050.256410MHz
    {   4,    196,    256,     1960,       13469017440256LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.957031ns,   freq: 1044.897959MHz
    {   5,    394,    512,     3940,       13537736916992LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.961914ns,   freq: 1039.593909MHz
    {   6,    198,    256,     1980,       13606456393728LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.966797ns,   freq: 1034.343434MHz
    {   7,    398,    512,     3980,       13675175870464LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.971680ns,   freq: 1029.145729MHz
    {   8,    100,    128,     1000,       13743895347200LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.976562ns,   freq: 1024.000000MHz
    {   9,    402,    512,     4020,       13812614823936LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.981445ns,   freq: 1018.905473MHz
    {  10,    202,    256,     2020,       13881334300672LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.986328ns,   freq: 1013.861386MHz
    {  11,    406,    512,     4060,       13950053777408LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.991211ns,   freq: 1008.866995MHz
    {  12,    102,    128,     1020,       14018773254144LL, 0, { 17, 18, 19, 21, 25, 31, 31, 31 }},  // per: 0.996094ns,   freq: 1003.921569MHz
    {  13,    410,    512,     4100,       14087492730880LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.000977ns,   freq:  999.024390MHz
    {  14,    206,    256,     2060,       14156212207616LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.005859ns,   freq:  994.174757MHz
    {  15,    414,    512,     4140,       14224931684352LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.010742ns,   freq:  989.371981MHz
    {  16,    104,    128,     1040,       14293651161088LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.015625ns,   freq:  984.615385MHz
    {  17,    418,    512,     4180,       14362370637824LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.020508ns,   freq:  979.904306MHz
    {  18,    210,    256,     2100,       14431090114560LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.025391ns,   freq:  975.238095MHz
    {  19,    422,    512,     4220,       14499809591296LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.030273ns,   freq:  970.616114MHz
    {  20,    106,    128,     1060,       14568529068032LL, 0, { 17, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.035156ns,   freq:  966.037736MHz
    {  21,    426,    512,     4260,       14637248544768LL, 0, { 18, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.040039ns,   freq:  961.502347MHz
    {  22,    214,    256,     2140,       14705968021504LL, 0, { 18, 18, 19, 21, 26, 31, 31, 31 }},  // per: 1.044922ns,   freq:  957.009346MHz
    {  23,    430,    512,     4300,       14774687498240LL, 0, { 18, 18, 19, 22, 26, 31, 31, 31 }},  // per: 1.049805ns,   freq:  952.558140MHz
    {  24,    108,    128,     1080,       14843406974976LL, 0, { 18, 18, 19, 22, 26, 31, 31, 31 }},  // per: 1.054687ns,   freq:  948.148148MHz
    {  25,    434,    512,     4340,       14912126451712LL, 0, { 18, 18, 20, 22, 26, 31, 31, 31 }},  // per: 1.059570ns,   freq:  943.778802MHz
    {  26,    218,    256,     2180,       14980845928448LL, 0, { 18, 18, 20, 22, 26, 31, 31, 31 }},  // per: 1.064453ns,   freq:  939.449541MHz
    {  27,    438,    512,     4380,       15049565405184LL, 0, { 18, 18, 20, 22, 27, 31, 31, 31 }},  // per: 1.069336ns,   freq:  935.159817MHz
    {  28,    110,    128,     1100,       15118284881920LL, 0, { 18, 18, 20, 22, 27, 31, 31, 31 }},  // per: 1.074219ns,   freq:  930.909091MHz
    {  29,    442,    512,     4420,       15187004358656LL, 0, { 18, 18, 20, 22, 27, 31, 31, 31 }},  // per: 1.079102ns,   freq:  926.696833MHz
    {  30,    222,    256,     2220,       15255723835392LL, 0, { 18, 18, 20, 22, 27, 31, 31, 31 }},  // per: 1.083984ns,   freq:  922.522523MHz
    {  31,    446,    512,     4460,       15324443312128LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.088867ns,   freq:  918.385650MHz
    {  32,    112,    128,     1120,       15393162788864LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.093750ns,   freq:  914.285714MHz
    {  33,    450,    512,     4500,       15461882265600LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.098633ns,   freq:  910.222222MHz
    {  34,    226,    256,     2260,       15530601742336LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.103516ns,   freq:  906.194690MHz
    {  35,    454,    512,     4540,       15599321219072LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.108398ns,   freq:  902.202643MHz
    {  36,    114,    128,     1140,       15668040695808LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.113281ns,   freq:  898.245614MHz
    {  37,    458,    512,     4580,       15736760172544LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.118164ns,   freq:  894.323144MHz
    {  38,    230,    256,     2300,       15805479649280LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.123047ns,   freq:  890.434783MHz
    {  39,    462,    512,     4620,       15874199126016LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.127930ns,   freq:  886.580087MHz
    {  40,    116,    128,     1160,       15942918602752LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.132812ns,   freq:  882.758621MHz
    {  41,    466,    512,     4660,       16011638079488LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.137695ns,   freq:  878.969957MHz
    {  42,    234,    256,     2340,       16080357556224LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.142578ns,   freq:  875.213675MHz
    {  43,    470,    512,     4700,       16149077032960LL, 0, { 18, 19, 20, 22, 27, 31, 31, 31 }},  // per: 1.147461ns,   freq:  871.489362MHz
    {  44,    118,    128,     1180,       16217796509696LL, 0, { 18, 19, 20, 22, 28, 31, 31, 31 }},  // per: 1.152344ns,   freq:  867.796610MHz
    {  45,    474,    512,     4740,       16286515986432LL, 0, { 18, 19, 20, 22, 28, 31, 31, 31 }},  // per: 1.157227ns,   freq:  864.135021MHz
    {  46,    238,    256,     2380,       16355235463168LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.162109ns,   freq:  860.504202MHz
    {  47,    478,    512,     4780,       16423954939904LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.166992ns,   freq:  856.903766MHz
    {  48,    120,    128,     1200,       16492674416640LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.171875ns,   freq:  853.333333MHz
    {  49,    482,    512,     4820,       16561393893376LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.176758ns,   freq:  849.792531MHz
    {  50,    242,    256,     2420,       16630113370112LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.181641ns,   freq:  846.280992MHz
    {  51,    486,    512,     4860,       16698832846848LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.186523ns,   freq:  842.798354MHz
    {  52,    122,    128,     1220,       16767552323584LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.191406ns,   freq:  839.344262MHz
    {  53,    490,    512,     4900,       16836271800320LL, 0, { 18, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.196289ns,   freq:  835.918367MHz
    {  54,    246,    256,     2460,       16904991277056LL, 0, { 19, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.201172ns,   freq:  832.520325MHz
    {  55,    494,    512,     4940,       16973710753792LL, 0, { 19, 19, 20, 23, 28, 31, 31, 31 }},  // per: 1.206055ns,   freq:  829.149798MHz
    {  56,    124,    128,     1240,       17042430230528LL, 0, { 19, 19, 21, 23, 28, 31, 31, 31 }},  // per: 1.210938ns,   freq:  825.806452MHz
    {  57,    498,    512,     4980,       17111149707264LL, 0, { 19, 19, 21, 23, 28, 31, 31, 31 }},  // per: 1.215820ns,   freq:  822.489960MHz
    {  58,    250,    256,     2500,       17179869184000LL, 0, { 19, 19, 21, 23, 28, 31, 31, 31 }},  // per: 1.220703ns,   freq:  819.200000MHz
    {  59,    502,    512,     5020,       17248588660736LL, 0, { 19, 19, 21, 23, 28, 31, 31, 31 }},  // per: 1.225586ns,   freq:  815.936255MHz
    {  60,    126,    128,     1260,       17317308137472LL, 0, { 19, 19, 21, 23, 28, 31, 31, 31 }},  // per: 1.230469ns,   freq:  812.698413MHz
    {  61,    506,    512,     5060,       17386027614208LL, 0, { 19, 19, 21, 23, 29, 31, 31, 31 }},  // per: 1.235352ns,   freq:  809.486166MHz
    {  62,    254,    256,     2540,       17454747090944LL, 0, { 19, 19, 21, 23, 29, 31, 31, 31 }},  // per: 1.240234ns,   freq:  806.299213MHz
    {  63,    510,    512,     5100,       17523466567680LL, 0, { 19, 19, 21, 23, 29, 31, 31, 31 }},  // per: 1.245117ns,   freq:  803.137255MHz
    {  64,    100,    100,     1000,       17592186044416LL, 0, { 19, 19, 21, 23, 29, 31, 31, 31 }},  // per: 1.250000ns,   freq:  800.000000MHz

    {  65,    514,    512,     5140,       17660905521152LL, 1, { 19, 20, 21, 23, 29, 31, 31, 31 }},  // per: 1.254883ns,   freq:  796.887160MHz
    {  66,    258,    256,     2580,       17729624997888LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.259766ns,   freq:  793.798450MHz
    {  67,    518,    512,     5180,       17798344474624LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.264648ns,   freq:  790.733591MHz
    {  68,    130,    128,     1300,       17867063951360LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.269531ns,   freq:  787.692308MHz
    {  69,    522,    512,     5220,       17935783428096LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.274414ns,   freq:  784.674330MHz
    {  70,    262,    256,     2620,       18004502904832LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.279297ns,   freq:  781.679389MHz
    {  71,    526,    512,     5260,       18073222381568LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.284180ns,   freq:  778.707224MHz
    {  72,    132,    128,     1320,       18141941858304LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.289062ns,   freq:  775.757576MHz
    {  73,    530,    512,     5300,       18210661335040LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.293945ns,   freq:  772.830189MHz
    {  74,    266,    256,     2660,       18279380811776LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.298828ns,   freq:  769.924812MHz
    {  75,    534,    512,     5340,       18348100288512LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.303711ns,   freq:  767.041199MHz
    {  76,    134,    128,     1340,       18416819765248LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.308594ns,   freq:  764.179104MHz
    {  77,    538,    512,     5380,       18485539241984LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.313477ns,   freq:  761.338290MHz
    {  78,    270,    256,     2700,       18554258718720LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.318359ns,   freq:  758.518519MHz
    {  79,    542,    512,     5420,       18622978195456LL, 1, { 19, 20, 21, 24, 29, 31, 31, 31 }},  // per: 1.323242ns,   freq:  755.719557MHz
    {  80,    102,     96,     1020,       18691697672192LL, 1, { 19, 20, 21, 24, 30, 31, 31, 31 }},  // per: 1.328125ns,   freq:  752.941176MHz
    {  81,    546,    512,     5460,       18760417148928LL, 1, { 19, 20, 21, 24, 30, 31, 31, 31 }},  // per: 1.333008ns,   freq:  750.183150MHz
    {  82,    274,    256,     2740,       18829136625664LL, 1, { 19, 20, 21, 24, 30, 31, 31, 31 }},  // per: 1.337891ns,   freq:  747.445255MHz
    {  83,    550,    512,     5500,       18897856102400LL, 1, { 19, 20, 21, 24, 30, 31, 31, 31 }},  // per: 1.342773ns,   freq:  744.727273MHz
    {  84,    138,    128,     1380,       18966575579136LL, 1, { 19, 20, 21, 24, 30, 31, 31, 31 }},  // per: 1.347656ns,   freq:  742.028986MHz
    {  85,    554,    512,     5540,       19035295055872LL, 1, { 19, 20, 21, 24, 30, 31, 31, 31 }},  // per: 1.352539ns,   freq:  739.350181MHz
    {  86,    278,    256,     2780,       19104014532608LL, 1, { 19, 20, 22, 25, 30, 31, 31, 31 }},  // per: 1.357422ns,   freq:  736.690647MHz
    {  87,    558,    512,     5580,       19172734009344LL, 1, { 19, 20, 22, 25, 30, 31, 31, 31 }},  // per: 1.362305ns,   freq:  734.050179MHz
    {  88,    140,    128,     1400,       19241453486080LL, 1, { 19, 20, 22, 25, 30, 31, 31, 31 }},  // per: 1.367188ns,   freq:  731.428571MHz
    {  89,    562,    512,     5620,       19310172962816LL, 1, { 19, 20, 22, 25, 30, 31, 31, 31 }},  // per: 1.372070ns,   freq:  728.825623MHz
    {  90,    282,    256,     2820,       19378892439552LL, 1, { 19, 20, 22, 25, 30, 31, 31, 31 }},  // per: 1.376953ns,   freq:  726.241135MHz
    {  91,    566,    512,     5660,       19447611916288LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.381836ns,   freq:  723.674912MHz
    {  92,    142,    128,     1420,       19516331393024LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.386719ns,   freq:  721.126761MHz
    {  93,    570,    512,     5700,       19585050869760LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.391602ns,   freq:  718.596491MHz
    {  94,    286,    256,     2860,       19653770346496LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.396484ns,   freq:  716.083916MHz
    {  95,    574,    512,     5740,       19722489823232LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.401367ns,   freq:  713.588850MHz
    {  96,    108,     96,     1080,       19791209299968LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.406250ns,   freq:  711.111111MHz
    {  97,    578,    512,     5780,       19859928776704LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.411133ns,   freq:  708.650519MHz
    {  98,    290,    256,     2900,       19928648253440LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.416016ns,   freq:  706.206897MHz
    {  99,    582,    512,     5820,       19997367730176LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.420898ns,   freq:  703.780069MHz
    { 100,    146,    128,     1460,       20066087206912LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.425781ns,   freq:  701.369863MHz
    { 101,    586,    512,     5860,       20134806683648LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.430664ns,   freq:  698.976109MHz
    { 102,    294,    256,     2940,       20203526160384LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.435547ns,   freq:  696.598639MHz
    { 103,    590,    512,     5900,       20272245637120LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.440430ns,   freq:  694.237288MHz
    { 104,    148,    128,     1480,       20340965113856LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.445313ns,   freq:  691.891892MHz
    { 105,    594,    512,     5940,       20409684590592LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.450195ns,   freq:  689.562290MHz
    { 106,    298,    256,     2980,       20478404067328LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.455078ns,   freq:  687.248322MHz
    { 107,    598,    512,     5980,       20547123544064LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.459961ns,   freq:  684.949833MHz
    { 108,    150,    128,     1500,       20615843020800LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.464844ns,   freq:  682.666667MHz
    { 109,    602,    512,     6020,       20684562497536LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.469727ns,   freq:  680.398671MHz
    { 110,    302,    256,     3020,       20753281974272LL, 1, { 20, 21, 22, 25, 31, 31, 31, 31 }},  // per: 1.474609ns,   freq:  678.145695MHz
    { 111,    606,    512,     6060,       20822001451008LL, 1, { 20, 21, 22, 26, 31, 31, 31, 31 }},  // per: 1.479492ns,   freq:  675.907591MHz
    { 112,    114,     96,     1140,       20890720927744LL, 1, { 20, 21, 22, 26, 31, 31, 31, 31 }},  // per: 1.484375ns,   freq:  673.684211MHz
    { 113,    610,    512,     6100,       20959440404480LL, 1, { 20, 21, 22, 26, 31, 31, 31, 31 }},  // per: 1.489258ns,   freq:  671.475410MHz
    { 114,    306,    256,     3060,       21028159881216LL, 1, { 20, 21, 22, 26, 31, 31, 31, 31 }},  // per: 1.494141ns,   freq:  669.281046MHz
    { 115,    614,    512,     6140,       21096879357952LL, 1, { 20, 21, 22, 26, 31, 31, 31, 31 }},  // per: 1.499023ns,   freq:  667.100977MHz
    { 116,    154,    128,     1540,       21165598834688LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.503906ns,   freq:  664.935065MHz
    { 117,    618,    512,     6180,       21234318311424LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.508789ns,   freq:  662.783172MHz
    { 118,    310,    256,     3100,       21303037788160LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.513672ns,   freq:  660.645161MHz
    { 119,    622,    512,     6220,       21371757264896LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.518555ns,   freq:  658.520900MHz
    { 120,    156,    128,     1560,       21440476741632LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.523438ns,   freq:  656.410256MHz
    { 121,    626,    512,     6260,       21509196218368LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.528320ns,   freq:  654.313099MHz
    { 122,    314,    256,     3140,       21577915695104LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.533203ns,   freq:  652.229299MHz
    { 123,    630,    512,     6300,       21646635171840LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.538086ns,   freq:  650.158730MHz
    { 124,    158,    128,     1580,       21715354648576LL, 1, { 20, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.542969ns,   freq:  648.101266MHz
    { 125,    634,    512,     6340,       21784074125312LL, 1, { 21, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.547852ns,   freq:  646.056782MHz
    { 126,    318,    256,     3180,       21852793602048LL, 1, { 21, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.552734ns,   freq:  644.025157MHz
    { 127,    638,    512,     6380,       21921513078784LL, 1, { 21, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.557617ns,   freq:  642.006270MHz
    { 128,    100,     80,     1000,       21990232555520LL, 1, { 21, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.562500ns,   freq:  640.000000MHz

    { 129,    642,    512,     6420,       22058952032256LL, 2, { 21, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.567383ns,   freq:  638.006231MHz
    { 130,    322,    256,     3220,       22127671508992LL, 2, { 21, 21, 23, 26, 31, 31, 31, 31 }},  // per: 1.572266ns,   freq:  636.024845MHz
    { 131,    646,    512,     6460,       22196390985728LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.577148ns,   freq:  634.055728MHz
    { 132,    162,    128,     1620,       22265110462464LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.582031ns,   freq:  632.098765MHz
    { 133,    650,    512,     6500,       22333829939200LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.586914ns,   freq:  630.153846MHz
    { 134,    326,    256,     3260,       22402549415936LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.591797ns,   freq:  628.220859MHz
    { 135,    654,    512,     6540,       22471268892672LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.596680ns,   freq:  626.299694MHz
    { 136,    164,    128,     1640,       22539988369408LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.601563ns,   freq:  624.390244MHz
    { 137,    658,    512,     6580,       22608707846144LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.606445ns,   freq:  622.492401MHz
    { 138,    330,    256,     3300,       22677427322880LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.611328ns,   freq:  620.606061MHz
    { 139,    662,    512,     6620,       22746146799616LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.616211ns,   freq:  618.731118MHz
    { 140,    166,    128,     1660,       22814866276352LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.621094ns,   freq:  616.867470MHz
    { 141,    666,    512,     6660,       22883585753088LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.625977ns,   freq:  615.015015MHz
    { 142,    334,    256,     3340,       22952305229824LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.630859ns,   freq:  613.173653MHz
    { 143,    670,    512,     6700,       23021024706560LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.635742ns,   freq:  611.343284MHz
    { 144,    126,     96,     1260,       23089744183296LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.640625ns,   freq:  609.523810MHz
    { 145,    674,    512,     6740,       23158463660032LL, 2, { 21, 22, 23, 27, 31, 31, 31, 31 }},  // per: 1.645508ns,   freq:  607.715134MHz
    { 146,    338,    256,     3380,       23227183136768LL, 2, { 21, 22, 24, 27, 31, 31, 31, 31 }},  // per: 1.650391ns,   freq:  605.917160MHz
    { 147,    678,    512,     6780,       23295902613504LL, 2, { 21, 22, 24, 27, 31, 31, 31, 31 }},  // per: 1.655273ns,   freq:  604.129794MHz
    { 148,    170,    128,     1700,       23364622090240LL, 2, { 21, 22, 24, 27, 31, 31, 31, 31 }},  // per: 1.660156ns,   freq:  602.352941MHz
    { 149,    682,    512,     6820,       23433341566976LL, 2, { 21, 22, 24, 27, 31, 31, 31, 31 }},  // per: 1.665039ns,   freq:  600.586510MHz
    { 150,    342,    256,     3420,       23502061043712LL, 2, { 21, 22, 24, 27, 31, 31, 31, 31 }},  // per: 1.669922ns,   freq:  598.830409MHz
    { 151,    686,    512,     6860,       23570780520448LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.674805ns,   freq:  597.084548MHz
    { 152,    172,    128,     1720,       23639499997184LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.679688ns,   freq:  595.348837MHz
    { 153,    690,    512,     6900,       23708219473920LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.684570ns,   freq:  593.623188MHz
    { 154,    346,    256,     3460,       23776938950656LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.689453ns,   freq:  591.907514MHz
    { 155,    694,    512,     6940,       23845658427392LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.694336ns,   freq:  590.201729MHz
    { 156,    174,    128,     1740,       23914377904128LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.699219ns,   freq:  588.505747MHz
    { 157,    698,    512,     6980,       23983097380864LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.704102ns,   freq:  586.819484MHz
    { 158,    350,    256,     3500,       24051816857600LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.708984ns,   freq:  585.142857MHz
    { 159,    702,    512,     7020,       24120536334336LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.713867ns,   freq:  583.475783MHz
    { 160,    110,     80,     1100,       24189255811072LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.718750ns,   freq:  581.818182MHz
    { 161,    706,    512,     7060,       24257975287808LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.723633ns,   freq:  580.169972MHz
    { 162,    354,    256,     3540,       24326694764544LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.728516ns,   freq:  578.531073MHz
    { 163,    710,    512,     7100,       24395414241280LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.733398ns,   freq:  576.901408MHz
    { 164,    178,    128,     1780,       24464133718016LL, 2, { 21, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.738281ns,   freq:  575.280899MHz
    { 165,    714,    512,     7140,       24532853194752LL, 2, { 22, 22, 24, 28, 31, 31, 31, 31 }},  // per: 1.743164ns,   freq:  573.669468MHz
    { 166,    358,    256,     3580,       24601572671488LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.748047ns,   freq:  572.067039MHz
    { 167,    718,    512,     7180,       24670292148224LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.752930ns,   freq:  570.473538MHz
    { 168,    180,    128,     1800,       24739011624960LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.757813ns,   freq:  568.888889MHz
    { 169,    722,    512,     7220,       24807731101696LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.762695ns,   freq:  567.313019MHz
    { 170,    362,    256,     3620,       24876450578432LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.767578ns,   freq:  565.745856MHz
    { 171,    726,    512,     7260,       24945170055168LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.772461ns,   freq:  564.187328MHz
    { 172,    182,    128,     1820,       25013889531904LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.777344ns,   freq:  562.637363MHz
    { 173,    730,    512,     7300,       25082609008640LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.782227ns,   freq:  561.095890MHz
    { 174,    366,    256,     3660,       25151328485376LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.787109ns,   freq:  559.562842MHz
    { 175,    734,    512,     7340,       25220047962112LL, 2, { 22, 23, 25, 28, 31, 31, 31, 31 }},  // per: 1.791992ns,   freq:  558.038147MHz
    { 176,    138,     96,     1380,       25288767438848LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.796875ns,   freq:  556.521739MHz
    { 177,    738,    512,     7380,       25357486915584LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.801758ns,   freq:  555.013550MHz
    { 178,    370,    256,     3700,       25426206392320LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.806641ns,   freq:  553.513514MHz
    { 179,    742,    512,     7420,       25494925869056LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.811523ns,   freq:  552.021563MHz
    { 180,    186,    128,     1860,       25563645345792LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.816406ns,   freq:  550.537634MHz
    { 181,    746,    512,     7460,       25632364822528LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.821289ns,   freq:  549.061662MHz
    { 182,    374,    256,     3740,       25701084299264LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.826172ns,   freq:  547.593583MHz
    { 183,    750,    512,     7500,       25769803776000LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.831055ns,   freq:  546.133333MHz
    { 184,    188,    128,     1880,       25838523252736LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.835938ns,   freq:  544.680851MHz
    { 185,    754,    512,     7540,       25907242729472LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.840820ns,   freq:  543.236074MHz
    { 186,    378,    256,     3780,       25975962206208LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.845703ns,   freq:  541.798942MHz
    { 187,    758,    512,     7580,       26044681682944LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.850586ns,   freq:  540.369393MHz
    { 188,    190,    128,     1900,       26113401159680LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.855469ns,   freq:  538.947368MHz
    { 189,    762,    512,     7620,       26182120636416LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.860352ns,   freq:  537.532808MHz
    { 190,    382,    256,     3820,       26250840113152LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.865234ns,   freq:  536.125654MHz
    { 191,    766,    512,     7660,       26319559589888LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }},  // per: 1.870117ns,   freq:  534.725849MHz
    { 192,    102,     68,     1020,       26388279066624LL, 2, { 22, 23, 25, 29, 31, 31, 31, 31 }}   // per: 1.875000ns,   freq:  533.333333MHz
};

// The following value ("mp_step_size") is the step size used to transition the
// DDS from a higher freqency to a lower frequency. The DDS does not have to be 
// stepped when changing from a lower frequency to a higher frequency. 
// The mp_step_size is 20% of overal  range; i.e.(max_FTW - min_FTW) * 20% (or div by 5).
// The delay values were specified by HW engineering (see SPR 151939)
static const int64_t mp_step_size = (mp_MoonInfo[(int)mp_PeriodSteps - 1].FTW - mp_MoonInfo[0].FTW) / 5;

void RsrcAllocManager::
ExecMoonAlign(Core::HWContext &hwc, Core::Register &reg, const Core::Resource &res, const UTL::FloatM &value)
{

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter = 0;
    UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
    printf("%sStart of ExecMoonAlign\nPatternSetup \"%s\" is currently active.\n", GetIndent(indentCounter), (const char *)setup.GetName());
    Cosmos::CpuTickTime start_time;
    indentCounter++;
#endif

        // Evaluate the cache and see if something has changed, collect the unique set of SequencerPeriod values and board numbers while there
    std::set<int> period_vals;
    bool changing = (UTLTestProgSupport::GetActiveMasterClock() == LastMasterClock) ? false : true;
    int num_segments = 0;
    for (Core::SegmentRsrcIter segIt1(res); !segIt1.atEnd(); ++segIt1) {
        int uid = (*segIt1).currRegisterBus() -> getUid();
        PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
        period_vals.insert(board_rec.SequencerPeriod);
        num_segments++;
        if ((board_rec.PeriodChanged) || (board_rec.ActiveBoard == false))
            changing = true;
    }
#if defined(MP_DO_PERIOD_DEBUG)
        changing = true;                        // causes it to redo the alignment each execution
#endif

#if defined(MP_FORCE_MOON_ALIGN)
        if (changing == false) {
            FILE *fp = fopen("mp_force_change.txt", "r");
            if (fp != NULL) {
                changing = true;                // causes it to redo the alignment each execution
                fclose(fp);
            }
        }
#endif
    if (changing && (period_vals.size() > 0)) {
        LastMasterClock = UTLTestProgSupport::GetActiveMasterClock();
        int ii;
        MoonAlignDataArr.clear();
        MoonAlignDataArr.resize(num_segments);
        std::set<int>::iterator it1;
        CurrentMoonPeriod = 0;
        // Calculate new moon settings, error if values are incompatible from a performance perspective
        if (period_vals.size() == 1) {          // simple application, just write it out
            it1 = period_vals.begin();
            int period_val = *it1;
            int cnt = 0;
            CurrentMoonPeriod = mp_MoonInfo[period_val].MoonPeriod;
            for (Core::SegmentRsrcIter segIt2(res); !segIt2.atEnd(); ++segIt2 ) {
                MoonAlignDataArr[cnt].Ref50MoonCount = mp_MoonInfo[period_val].Ref50MoonCount;
                MoonAlignDataArr[cnt].SeqMoonCount = mp_MoonInfo[period_val].SeqMoonCount;
                MoonAlignDataArr[cnt].FTW = mp_MoonInfo[period_val].FTW;
                MoonAlignDataArr[cnt].Res = *segIt2;
                int uid = (*segIt2).currRegisterBus() -> getUid();
                PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
                MoonAlignDataArr[cnt].PreviousValue = board_rec.PrevSequencerPeriod;
                cnt++;
            }
        }
        else {
                // See if we can find a reasonable setup where the periods align
            std::vector<long double> seqPeriods(period_vals.size());
            int cnt = 0;
            for (it1 = period_vals.begin(); it1 != period_vals.end(); ++it1) {
                long double mp = mp_MoonInfo[*it1].MoonPeriod;
                long double sm = mp_MoonInfo[*it1].SeqMoonCount;
                seqPeriods[cnt++] = (mp / sm) * 1e-9;
            }
            int ref50_count = 0;
            std::vector<int> seq_moon_cnt;
            mp_CalcMoonCounts(10.0e-9L, seqPeriods, ref50_count, seq_moon_cnt, CurrentMoonPeriod);      // seqPeriods do not have MasterClock in them so Ref50 should not either
            if ((CurrentMoonPeriod >= MPMinMoonPeriod) && (CurrentMoonPeriod < MPMaxMoonPeriod)) {
                cnt = 0;
                for (Core::SegmentRsrcIter segIt2(res); !segIt2.atEnd(); ++segIt2 ) {
                    int uid = (*segIt2).currRegisterBus() -> getUid();
                    int period_val = LastBoardPeriod[uid].SequencerPeriod;
                    it1 = period_vals.find(period_val);
                    if (it1 != period_vals.end()) {
                        int index = std::distance(period_vals.begin(), it1);
                        MoonAlignDataArr[cnt].Ref50MoonCount = ref50_count;
                        MoonAlignDataArr[cnt].SeqMoonCount = seq_moon_cnt[index];
                        MoonAlignDataArr[cnt].FTW = static_cast<int64_t>(((0x01LL << 48) * (seqPeriods[index] * 1e9) + 1e-12) / (2 * 80));
                        MoonAlignDataArr[cnt].Res = *segIt2;
                        cnt++;
                    }
                }
            }
            else {
                char buff[4096];
                sprintf(buff, "Unable to resolve %s period combination of ", GetInstrumentName(WFCompilerManager::Instance()->GetHWType()));
                cnt = 0;
                for (it1 = period_vals.begin(); it1 != period_vals.end(); ++it1) {
                   char buff2[64];
                   long double mp = mp_MoonInfo[*it1].MoonPeriod;
                   long double sm = mp_MoonInfo[*it1].SeqMoonCount;
                   long double rper = (mp / sm) / 8.0 * (HalfMasterClock / 10e-9);              // remove sequence multiplier and resolve to ns
                   long double rfreq = 1000.0 / rper;           // convert to MHz
                   if (cnt < 1)
                       sprintf(buff2, "%12.7Lfns (%12.6LfMHz)", rper, rfreq);
                   else
                       sprintf(buff2, ",%12.7Lfns (%12.6LfMHz)", rper, rfreq);
                   strcat(buff, buff2);
                }
                strcat(buff, ". Unable to load hardware.");
                throw std::runtime_error(buff);
            }
        }

        std::vector<int64_t> step_vals(MoonAlignDataArr.size(), 0LL);
        for (ii = 0; ii < MoonAlignDataArr.size(); ii++)
            if ((MoonAlignDataArr[ii].PreviousValue >= 0) && (MoonAlignDataArr[ii].PreviousValue <= 192))
                step_vals[ii] = mp_MoonInfo[MoonAlignDataArr[ii].PreviousValue].FTW;
            else
                step_vals[ii] = mp_MoonInfo[0].FTW;

        std::set<int> boards_done;
        while(boards_done.size() != MoonAlignDataArr.size()) {
            for (ii = 0; ii < MoonAlignDataArr.size(); ii++) {                  // Program FTW - must increment in steps
                int64_t delta = MoonAlignDataArr[ii].FTW - step_vals[ii];
#if defined(MP_DO_PERIOD_DEBUG)
                fprintf(stdout, "MoonAlignDataArr[%d].FTW: 0x%LX, MoonAlignDataArr[%d].Ref50MoonCount: %d, MoonAlignDataArr[%d].SeqMoonCount: %d\n", ii, MoonAlignDataArr[ii].FTW, ii, MoonAlignDataArr[ii].Ref50MoonCount, ii, MoonAlignDataArr[ii].SeqMoonCount);
                fprintf(stdout, "step_vals[%d]: 0x%LX, delta: 0x%LX, mp_step_size: 0x%LX\n", ii, step_vals[ii], delta, mp_step_size);
#endif
                if (delta != 0LL) {
                    if ((delta < 0) || (delta <= mp_step_size)) {
                        MoonAlignDataArr[ii].CurrentValue = 0x1FFF;
                        reg.setResource(MoonAlignDataArr[ii].Res.getFirstResourceItem());
                        reg.write(DDS_DATA_L, MoonAlignDataArr[ii].FTW & 0xFFFFFFFF);
                        reg.write(DDS_DATA_U, (0x1FFF << 16) | ((MoonAlignDataArr[ii].FTW >> 32) & 0xFFFF));    // 50% of range
                        reg.write(DDS_INST, (0 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_PCR0);
                            // clear the PLL lock error flag
                        reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_CFR1);
                        int dds_data_L = reg.read(DDS_DATA_L);
                        hwc.usDelay() |= reg.getTag(50).get();              // Post settling delay 50uS per step (as per SPR 151939)
                        step_vals[ii] = MoonAlignDataArr[ii].FTW;
                        boards_done.insert(ii);
                    }
                    else {
                        step_vals[ii] += mp_step_size;
#if defined(MP_DO_PERIOD_DEBUG)
                        fprintf(stdout, "step_vals[%d]: 0x%LX\n", ii, step_vals[ii]);
#endif
                        reg.setResource(MoonAlignDataArr[ii].Res.getFirstResourceItem());
                        reg.write(DDS_DATA_L, step_vals[ii] & 0xFFFFFFFF);
                        reg.write(DDS_DATA_U, (0x1FFF << 16) | ((step_vals[ii] >> 32) & 0xFFFF));   // 50% of range
                        reg.write(DDS_INST, (0 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_PCR0);
                            // clear the PLL lock error flag
                        reg.write(DDS_INST, (1 << DDS_INST_RW_CTRL_OFFSET) | DDS_INST_CFR1);
                        int dds_data_L = reg.read(DDS_DATA_L);
                        hwc.usDelay() |= reg.getTag(100).get();              // Post settling delay 100uS per step (as per SPR 151939)
                    }
                }
                else
                    boards_done.insert(ii);
            }
            hwc.usDelay().wait();                                   // This will wait for all segments at one time.
        }

        GlobalPhxDigital::instance() -> SetDDSChangeFlag();             // tell the global driver that we need Moon Alignment

        // Reset the changed flags
        for (Core::SegmentRsrcIter segIt3(res); !segIt3.atEnd(); ++segIt3 ) {
            int uid = (*segIt3).currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            if (board_rec.PeriodChanged)
                board_rec.PeriodChanged = false;
        }


        for (ii = 0; ii < MoonAlignDataArr.size(); ii++) {

            // Program TX / RX timing cal values (AKA bit cell alignment) into the
            // hardware.   There are cal values for four different frequencies, and 193
            // possible user periods, so linear interpolation will be used to calculate
            // the proper cal values. The interpolation (and updating the HW) is done 
            // within the calibration data structure.

            MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(MoonAlignDataArr[ii].Res.getInstrInfo(), LTXC::Core::InstrCal::PREVIOUS_CALMODE));
            Core::RegisterBus &regBus = MoonAlignDataArr[ii].Res.getRegisterBus();
            Core::Resource busRsrc(regBus.getRsrcId());
            Core::HWContext::ResourcePusher pushit(hwc, busRsrc); 

            int uid = MoonAlignDataArr[ii].Res.currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            double period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
            double seq_period = period * 8.0;
            double freq = 1/period;
            unsigned int frame_len = (4e-6 + (seq_period - 1e-12)) / seq_period;
	    frame_len -= 1;

            calData.timing.setTargetFrequency(freq);
            calData.timing.bitCellVern0.writeDataToHw(hwc);
            calData.timing.bitCellPhaserMod.writeDataToHw(hwc);

            // Program the ALIGN step size based on the frequency being set
            if ((board_rec.SequencerPeriod >= 0) && (board_rec.SequencerPeriod <= (int)mp_PeriodSteps)) {
                reg.setResource(MoonAlignDataArr[ii].Res);
                reg.write(PE_ALIGN_STEPS, mp_AlignSteps[mp_MoonInfo[board_rec.SequencerPeriod].AlignStepSizeIndex]);
                reg.write(VGEN_FRAME, frame_len);
            }
        }
    }

    bool newPort (false);
    TxRxInitialize(res, newPort);
    if (!changing && newPort) {
        GlobalPhxDigital::instance() -> SetDDSChangeFlag();             // tell the global driver that we need Moon Alignment
    }

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sExecMoonAlign took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}

static bool mp_ValidRatio(int ratio, int &ratio_index)
{
    static int mp_valid_ratios[] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    for (ratio_index = 0; ratio_index < sizeof(mp_valid_ratios)/sizeof(mp_valid_ratios[0]); ++ratio_index)
        if (ratio == mp_valid_ratios[ratio_index])
            return true;
    ratio_index = 0;
    return false;
}

double RsrcAllocManager::
GetPeriodValue(int uid)
{
    auto it1 = LastBoardPeriod.find(uid);
    if (it1 != LastBoardPeriod.end()) {
        double overall_period = MinPeriod + ((it1 -> second.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
        overall_period *= it1 -> second.DecimationRate; 
        return overall_period;    
    }
    return 0.0;
}

void RsrcAllocManager::
ExecPeriod(const Core::Resource &res, const UTL::FloatM &value)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    if (value.GetDataConfig() == SV_SCALAR_S) {                 // siteless value
        double fvalue = value.GetScalarValue();
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
            int uid = (*segItr).currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            double overall_period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
            int ratio = (fvalue + HalfPeriodLSB) / overall_period, ratio_index = 0;
            if (mp_ValidRatio(ratio, ratio_index) == false) {
                board_rec.DecimationRate = 1;
                UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
                char buff[4096];
                sprintf(buff, "PatternSetup: %s, %s board, slot %d, Overall Period %12.8fns, Period %12.8fns: Invalid Decimation Ratio %d (must be 1, 2, 4, 8, 16, 32, 64, or 128).",
                        (const char *)setup.GetName(), GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), segItr.getSlotId(), overall_period * 1e9, fvalue * 1e9, ratio);
                throw std::runtime_error(buff);
            }
            else {
                board_rec.DecimationRate = ratio;
                reg.setResource(segItr.getFirstResourceItem());
                reg.write(REPDEC_RATE, ratio);

                // Program the EVTRG_DLY based on board_rec.SequencerPeriod
                unsigned int evtrg_dly_scdly_value = mp_MoonInfo[board_rec.SequencerPeriod].EVTRG_DLY_SCDLY[ratio_index];
                using namespace LTXC::PHX_MP1::SEG1;
                reg.write(CPIN::EVTRG_DLY, (CPIN::EVTRG_DLY_SCDLY_WE | (evtrg_dly_scdly_value << CPIN::EVTRG_DLY_SCDLY_OFFSET)));  // default delay value to 23 for coarse delay for events generated in the segment (@30ns LSB)
            }
        }
    }
    else {
        std::vector<double> periods(ActiveSites.GetLargestSite() + 1);
        std::vector<double> board_periods(80, -1.0);
        for (UTL::SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            periods[*s1] = value[*s1];
        std::set<int> SegUids;
        std::set<int>::iterator it1;
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr ) {
            int uid = (*segItr).currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            double overall_period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
            Core::SiteRsrcIter siteItr(*segItr);
            int site = (*siteItr).getSiteId();
            int ratio = (periods[site] + HalfPeriodLSB) / overall_period, ratio_index = 0;
            if (mp_ValidRatio(ratio, ratio_index) == false) {
                UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
                char buff[4096];
                sprintf(buff, "PatternSetup: %s, %s board, slot %d, Overall Period %12.8fns, Period %12.8fns: Invalid Decimation Ratio %d (must be 1, 2, 4, 8, 16, 32, 64, or 128).",
                        (const char *)setup.GetName(), GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), segItr.getSlotId(), overall_period * 1e9, periods[site] * 1e9, ratio);
                throw std::runtime_error(buff);
            }
            else {
                for (; !siteItr.atEnd(); ++siteItr) {
                    int site2 = (*siteItr).getSiteId();
                    int ratio2 = (periods[site2] + HalfPeriodLSB) / overall_period;
                    if (ratio2 != ratio) {
                        UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
                        char buff[4096];
                        sprintf(buff, "PatternSetup: %s, %s board, slot %d: Conflicting multisite (sites %d, %d) values for Decimation Ratio %d, %d.",
                                (const char *)setup.GetName(), GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), segItr.getSlotId(), site2 + 1, site + 1, ratio2, ratio);
                    }
                    else {
                        reg.setResource(segItr.getFirstResourceItem());
                        reg.write(REPDEC_RATE, ratio);

                        // Program the EVTRG_DLY based on board_rec.SequencerPeriod
                        unsigned int evtrg_dly_scdly_value = mp_MoonInfo[board_rec.SequencerPeriod].EVTRG_DLY_SCDLY[ratio];
                        using namespace LTXC::PHX_MP1::SEG1;
                        reg.write(CPIN::EVTRG_DLY, (CPIN::EVTRG_DLY_SCDLY_WE | (evtrg_dly_scdly_value << CPIN::EVTRG_DLY_SCDLY_OFFSET)));  // default delay value to 23 for coarse delay for events generated in the segment (@30ns LSB)
                   }
                }
            }
        }
    }
}

void RsrcAllocManager::
ExecMarkerTiming (Core::Register &reg, const Core::Resource &res, unsigned int marker_reg, const FloatM &value)
{

    int mask = marker_reg == TX_T0_OFFSET_PE ? TX_T0_OFFSET_PE_VAL : RX_T0_OFFSET_PE_VAL;
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int ivalue = static_cast<unsigned int>(static_cast<int>((fvalue + GetHalfMarkerLSB()) * GetMarkerMulti())) & mask;
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(marker_reg, ivalue);
        }
    }
    else {
        long double half_marker_lsb = GetHalfMarkerLSB();
        long double marker_multi = GetMarkerMulti();
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int ii = 0; ii < nsites; ii++) {
            unsigned int ivalue = static_cast<unsigned int>(static_cast<int>((value[sites[ii]] + half_marker_lsb) * marker_multi)) & mask;
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(marker_reg, ivalue);
            }
        }
    }
    if (marker_reg == TX_T0_OFFSET_PE)
        SetTxMarkerChangeFlag();
    if (marker_reg == RX_T0_OFFSET_PE)
        SetRxMarkerChangeFlag();

    GlobalPhxDigital::instance() -> SetMarkerChangeFlag();
}

void RsrcAllocManager::
ExecMarkerPhase (Core::Register &reg, const Core::Resource &res, const FloatM &value)
{
    if (value.GetDataConfig() == SV_SCALAR_S) {
        double fvalue = value.GetScalarValue();
        unsigned int pe_ch_cmp_path_ctl_val = PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE;
        unsigned int pe_align_scr_val       = PE_ALIGN_CSR_UI_OS_WE;
        unsigned int pe_rx_phase_shift_val  = PE_RX_PHASE_SHIFT_HALFUI_WE;
        if (fvalue == MP_PHASE_P180D) {
            pe_ch_cmp_path_ctl_val |= PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY;
            pe_align_scr_val       |= PE_ALIGN_CSR_UI_OS;
            pe_rx_phase_shift_val  |= PE_RX_PHASE_SHIFT_HALFUI;
        }
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(PE_CH_CMP_PATH_CTL, pe_ch_cmp_path_ctl_val);
            reg.write(PE_ALIGN_CSR, pe_align_scr_val);
            reg.write(PE_RX_PHASE_SHIFT, pe_rx_phase_shift_val);
        }
    }
    else {
        int nsites;
        const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int ii = 0; ii < nsites; ii++) {
            unsigned int pe_ch_cmp_path_ctl_val = PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE;
            unsigned int pe_align_scr_val       = PE_ALIGN_CSR_UI_OS_WE;
            unsigned int pe_rx_phase_shift_val  = PE_RX_PHASE_SHIFT_HALFUI_WE;
            if (value[sites[ii]] == MP_PHASE_P180D) {
                pe_ch_cmp_path_ctl_val |= PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY;
                pe_align_scr_val       |= PE_ALIGN_CSR_UI_OS;
                pe_rx_phase_shift_val  |= PE_RX_PHASE_SHIFT_HALFUI;
            }
            for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(PE_CH_CMP_PATH_CTL, pe_ch_cmp_path_ctl_val);
                reg.write(PE_ALIGN_CSR, pe_align_scr_val);
                reg.write(PE_RX_PHASE_SHIFT, pe_rx_phase_shift_val);
            }
        }
    }
    SetRxMarkerChangeFlag();
    GlobalPhxDigital::instance() -> SetMarkerChangeFlag();
}


// ***************************************************************************** 

static unsigned int mp_CalcMoonDelay(int moon_period, int phase, int prev_phase)
{
    static int mp_DelayPoints[] = { 32, 96, 256, 768, 2048, 6144, 16384 };
    int phase_delta = (phase > prev_phase) ? phase - prev_phase : prev_phase - phase;
    unsigned int phase_delay = 6;
    for (int ii = 0; ii < (sizeof(mp_DelayPoints)/sizeof(mp_DelayPoints[0])); ii++) {
        if (phase_delta <= mp_DelayPoints[ii]) {
            phase_delay = ii;
            break;
        }
    }
    return (moon_period / 1000) + phase_delay;
}

void RsrcAllocManager::
SetupMsync(std::vector<MoonAlignData> &data, bool ready_msync)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int ii;
    if (ready_msync) {
        for (ii = 0; ii < data.size(); ii++) {
            reg.setResource(data[ii].Res.getFirstResourceItem());
            reg.write(TGEN_MOON_REF50_CNT, TGEN_MOON_REF50_CNT_MSYNC_EN_WE | TGEN_MOON_REF50_CNT_MSYNC_EN);
        }
        hwc.usDelay().wait(); // Wait for bus write. 
    }
    
    for (ii = 0; ii < data.size(); ii++) {              // Setup trigger data
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(data[ii].Res.getSlotId());
        if (instr != NULL) {
            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(0));         // zero is for Seg0
            reg.setRegisterBus(regBus);
						// This is a debug register.  It does not enable Msync, nor does
						// it generate one.
            reg.write(EMSYNC_OP, (LTXC::Phoenix::MSYNC_OP_DATA << EMSYNC_OP_DAT_OFFSET) | EMSYNC_OP_DAT_WE);
        }
        else { throw std::runtime_error("Internal error 1 in RsrcAllocManager::SetupMsync()"); }
    }
}

// This function will do the initial coarse alignment of the DDS phase on each board
void RsrcAllocManager::
SetupCoarseAlign(int moon_period, std::vector<MoonAlignData> &data)
{
    bool InSim = (Core::TesterBusIf().isSimMode()) ? true : false;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int ii;

    // Modeled after the diag routine: setTxClockDivider
    // Start of setting the TxClockDivider to 8. This setting is required for the upcoming 
    // TxRxPipeAlignment routine, but is required before programming the DDS and before
    // the moon alignment is performed.
    int rate = 8 / 2; // LMK01000 data sheet states to program 1/2 the desired divider ratio.
    unsigned int left_bank_data = (1 << LMK01000_CLKOUT_MUX_OFFSET) | (rate << LMK01000_CLKOUT_DIV_OFFSET) | (1 << LMK01000_CLKOUT_EN_OFFSET) | (2 << RATE_CLKDIV_ADR_OFFSET);
    unsigned int right_bank_data = (1 << LMK01000_CLKOUT_MUX_OFFSET) | (rate << LMK01000_CLKOUT_DIV_OFFSET) | (1 << LMK01000_CLKOUT_EN_OFFSET) | (1 << RATE_CLKDIV_ADR_OFFSET);
    for (ii = 0; ii < data.size(); ii++) {
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(RATE_CLKDIV, left_bank_data);
        reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);
        reg.write(RATE_CLKDIV, right_bank_data);
        reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);
        hwc.usDelay() |= reg.getTag(2).get();

        // Set DDS phase delay to a known starting point (middle of range).
        // Coarse alignment does not change this value, but fine alignment
        // must start with sufficient plus and minus adjustment range.
        // Starting where the previous fine alignment completed is not safe,
        // because coarse alignment can produce a different result (up to 15
        // nsec uncertainty) every time.
        int delay = 8191;  // Middle of DDS phase adjust range
        reg.write(DDS_DATA_L, data[ii].FTW & 0xFFFFFFFF);
        reg.write(DDS_DATA_U, (delay << 16) | ((data[ii].FTW >> 32) & 0xFFFF));
        reg.write(DDS_INST, DDS_INST_PCR0);
        Cosmos::MicroSecDelay::wait(100);
    }
    hwc.usDelay().wait();
        // End of setting the TxClockDivider to 8

    unsigned int moon_delay = mp_CalcMoonDelay(moon_period, 0x1FFFF, 0);
    for (ii = 0; ii < data.size(); ii++) {                      // Program moon counters
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(TGEN_MOON_CAL_CNT, 0);

        reg.write(TGEN_MOON_REF50_CNT, TGEN_MOON_REF50_CNT_CVAL_WE | (data[ii].Ref50MoonCount - 1));
        // TODO: TREF moon count currently tracks REF50 moon count, but must
        // eventually be independent.
        reg.write(TGEN_MOON_TREF_CNT, (data[ii].Ref50MoonCount - 1));
        // END TODO
        reg.write(TGEN_MOON_DDS_CNT, data[ii].SeqMoonCount - 1);
    }
    for (ii = 0; ii < data.size(); ii++) {
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);            // Reset the clock divider, without this write an 2~4UI bitshift is observed (at times)
        hwc.usDelay() |= reg.getTag(moon_delay).get();          // Post settling delay
    }
    hwc.usDelay().wait();                                       // This will wait for all segments at one time.

    for (ii = 0; ii < data.size(); ii++) {
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(MPAT_RST, MPAT_RST_SEQ_RST);                  // Reset the MPAT sequencer whenever the DDS changes values
        hwc.usDelay() |= reg.getTag(5).get();                   // Post settling delay
    }
    hwc.usDelay().wait();                                       // This will wait for all segments at one time.

    for (ii = 0; ii < data.size(); ii++) {
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(MPAT_RST, MPAT_RST_PE_DIV_RST);
        hwc.usDelay() |= reg.getTag(3).get();
    }
    hwc.usDelay().wait();                                       // This will wait for all segments at one time.

    for (ii = 0; ii < data.size(); ii++) {
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(MPAT_RST, MPAT_RST_PE_EN_RST);
        hwc.usDelay() |= reg.getTag(3).get();
    }
    hwc.usDelay().wait();                                       // This will wait for all segments at one time.
    SetupMsync(data, true);                                     // Do Msync
}

void RsrcAllocManager::
FinishCoarseAlign(std::vector<MoonAlignData> &data)
{

    Cosmos::MicroSecDelay::wait(100);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int ii;
    bool InSim = (Core::TesterBusIf().isSimMode()) ? true : false;
#if defined(MP_DO_PERIOD_DEBUG)
    for (ii = 0; ii < data.size(); ii++) {                      // read CPIN to see if MSync really happened
        int slot = data[ii].Res.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr != NULL) {
            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(0));
            reg.setRegisterBus(regBus);
            int data = reg.read(EMSYNC_OP);
            if (((data & EMSYNC_OP_LAST) >> EMSYNC_OP_LAST_OFFSET) == LTXC::Phoenix::MSYNC_OP_DATA) {
                std::cout << "MSYNC event received properly in EMSYNC_OP_LAST for slot " << slot << ", data " << data << std::endl;
            }
            else {
                std::cout << "EMSYNC_OP for slot " << slot << " was " << data << ", expected " << LTXC::Phoenix::MSYNC_OP_DATA << " in bit loc " << EMSYNC_OP_LAST_OFFSET << std::endl;
            }
        }
    }
#endif

    Cosmos::MicroSecDelay::wait(10);                            // Needs fine tuning
    int loop1;
    for (loop1 = 0; loop1 < 100; loop1++) {                     // Wait for Msync to reach all boards
        unsigned int CTL_mask = TGEN_CTL_MOON_CTL_MSK;
        for (ii = 0; ii < data.size(); ii++) {
            reg.setResource(data[ii].Res.getFirstResourceItem());
            unsigned int tgen_ctl_val = reg.read(TGEN_CTL);
            CTL_mask &= (tgen_ctl_val & TGEN_CTL_MOON_CTL_MSK);
        }
        if ((CTL_mask == TGEN_CTL_MOON_CTL_MSK) || InSim)
            break;
    }
    for (ii = 0; ii < data.size(); ii++) {                      // Enable firmware state machine
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(TGEN_CTL, TGEN_CTL_PH_ADJ_LOOP_ERR | TGEN_CTL_PH_ADJ_LOOP_EN_WE | TGEN_CTL_PH_ADJ_LOOP_EN);
    }
    int loop2;
    for (loop2 = 0; loop2 < 100; loop2++) {                     // Wait for Msync to reach all boards
        unsigned int CTL_busy = 0;
        for (ii = 0; ii < data.size(); ii++) {
            reg.setResource(data[ii].Res.getFirstResourceItem());
            unsigned int tgen_ctl_val = reg.read(TGEN_CTL);
            CTL_busy |= (tgen_ctl_val & TGEN_CTL_PH_ADJ_LOOP_STAT);
        }
        if ((CTL_busy == 0) || InSim)
            break;
    }
#if defined(MP_DO_PERIOD_DEBUG)
    fprintf(stdout, "CTL_mask took %d%s, CTL_busy took %d%s\n", loop1, (loop1 > 90) ? " ***" : "", loop2, (loop2 > 90) ? " ***" : "");
#endif
    for (ii = 0; ii < data.size(); ii++) {                      // Disable firmware state machine
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(TGEN_CTL, TGEN_CTL_PH_ADJ_LOOP_EN_WE);
    }
}






struct mp_AlignStageT {
    int Stage;
    int Delta;
    int NSamples;
};

static mp_AlignStageT mp_AlignStages[] = {
    {   0,      256,    3 },
    {   1,      128,    3 },
    {   2,      64,     3 },
    {   3,      32,     3 },
    {   4,      16,     3 },
    {   5,      8,      3 },
    {   6,      4,      3 },
    {   7,      2,      7 },
    {   8,      1,      7 },            // Go for 50% between pass and fail, 1 going to 0
    {   9,      0,      0 }
};

// This method will do a fine alignment of the DDS phase
void RsrcAllocManager::
FineAlign(int moon_period, std::vector<MoonAlignData> &data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int ii;
    bool InSim = (Core::TesterBusIf().isSimMode()) ? true : false;
    int end_stage = (sizeof(mp_AlignStages)/sizeof(mp_AlignStages[0])) - 1;
    if (InSim) {
        for (ii = 0; ii < data.size(); ii++)
            data[ii].SimTarget = 0x1fff - ((ii + 1) * 271);
    }
        // Setup the aligment
    for (ii = 0; ii < data.size(); ii++) {
        reg.setResource(data[ii].Res.getFirstResourceItem());
        data[ii].AlignStage = 0;
        data[ii].Delta = mp_AlignStages[0].Delta;
        data[ii].StageSteps = 0;
        unsigned int tgen_ctl_val = reg.read(TGEN_CTL);
        if ((tgen_ctl_val & TGEN_CTL_MOON_CTL_MSK) == 0)
            data[ii].Delta *= -1;
    }
    bool not_done = true;
#if defined(MP_DO_PERIOD_DEBUG)
    if (data.size() > 0)
      reg.setResource(data[0].Res.getFirstResourceItem());
      for (int delay = 8191; delay > 8190; delay--) {
          reg.write(DDS_DATA_L, data[0].FTW & 0xFFFFFFFF);
          reg.write(DDS_DATA_U, (delay << 16) | ((data[0].FTW >> 32) & 0xFFFF));
          reg.write(DDS_INST, DDS_INST_PCR0);
          Cosmos::MicroSecDelay::wait(100);
          int cnt1 = 0, cnt0 = 0;
          for (int zz = 0; zz < 32; zz++)
              if (reg.read(TGEN_CTL) & TGEN_CTL_MOON_CTL_MSK)
                  cnt1++;
              else
                  cnt0++;
          fprintf(stdout, "    Delay %4d = %d 1s, %d 0s : %s\n", delay, cnt1, cnt0, ((cnt1 == 0) || (cnt0 == 0)) ? "Stable" : "*** Unstable ***");
      }
#endif
    while(not_done) {
        not_done = false;
        for (ii = 0; ii < data.size(); ii++) {
            if (data[ii].AlignStage < end_stage) {
                        // Program new Phase Offset Word
                int previous_data = data[ii].CurrentValue;
                data[ii].CurrentValue += data[ii].Delta;
                if (data[ii].StageSteps > 64) {                                                 // Something is wrong, time to bail
#if defined(MP_DO_PERIOD_DEBUG)
                    fprintf(stdout, "Spent too much time in stage %d... aborting\n", data[ii].AlignStage);
#endif
                    data[ii].CurrentValue = 0x1FFF;
                    data[ii].AlignStage = end_stage;      
                }
                if ((data[ii].CurrentValue < 0) || (data[ii].CurrentValue > 0x3FFF)) {          // Something is wrong, time to bail
#if defined(MP_DO_PERIOD_DEBUG)
                    fprintf(stdout, "Ran off the %s. Aborting stage %d\n", (data[ii].CurrentValue < 0) ? "bottom" : "top", data[ii].AlignStage);
#endif
                    data[ii].CurrentValue = 0x1FFF;                                             // Mid point, HWEng may want this somewhere else
                    data[ii].AlignStage = end_stage;                                            // shuts this board off in the search
                }
                else
                    not_done = true;
#if defined(MP_DO_PERIOD_DEBUG)
                fprintf(stdout, "    Setting value to %d (%d)\n", data[ii].CurrentValue, data[ii].Delta);
#endif
                reg.setResource(data[ii].Res.getFirstResourceItem());
                reg.write(DDS_DATA_L, data[ii].FTW & 0xFFFFFFFF);
                reg.write(DDS_DATA_U, (data[ii].CurrentValue << 16) | ((data[ii].FTW >> 32) & 0xFFFF));
                reg.write(DDS_INST, DDS_INST_PCR0);
                data[ii].StageSteps++;
                unsigned int moon_delay = mp_CalcMoonDelay(moon_period, data[ii].CurrentValue, previous_data);
                if (InSim == false)
                    hwc.usDelay() |= reg.getTag(moon_delay).get();              // Post settling delay
            }
        }
        if (not_done && (InSim == false))
            hwc.usDelay().wait();                                       // This will wait for all segments at one time.

                        // Measure fail density
        for (ii = 0; ii < data.size(); ii++) {
            if (data[ii].AlignStage < end_stage) {
                double fail_density;
                int num_samples = mp_AlignStages[data[ii].AlignStage].NSamples;
                if (InSim)
                    fail_density = (data[ii].CurrentValue == data[ii].SimTarget) ? 0.5 : (data[ii].CurrentValue < data[ii].SimTarget) ? 1.0 : 0.0;
                else {                                                          // hardware mode
                    reg.setResource(data[ii].Res.getFirstResourceItem());
                    if (num_samples > 1) {                                      // use TGEN_MOON_FAIL_CNT
                        reg.write(TGEN_MOON_FAIL_CNT, TGEN_MOON_FAIL_CNT_FAIL_CLR);     // clear the fail counter, it will start again
                        unsigned int moon_fail_count = reg.read(TGEN_MOON_FAIL_CNT);
                        int fail_count = ((moon_fail_count & TGEN_MOON_FAIL_CNT_FAIL_CNT) >> TGEN_MOON_FAIL_CNT_FAIL_CNT_OFFSET);
                        int base_count = ((moon_fail_count & TGEN_MOON_FAIL_CNT_BASE_CNT) >> TGEN_MOON_FAIL_CNT_BASE_CNT_OFFSET);
                        int timeout = 1000;
                        while(base_count < num_samples) {
                            moon_fail_count = reg.read(TGEN_MOON_FAIL_CNT);
                            fail_count = ((moon_fail_count & TGEN_MOON_FAIL_CNT_FAIL_CNT) >> TGEN_MOON_FAIL_CNT_FAIL_CNT_OFFSET);
                            base_count = ((moon_fail_count & TGEN_MOON_FAIL_CNT_BASE_CNT) >> TGEN_MOON_FAIL_CNT_BASE_CNT_OFFSET);
                            if (--timeout < 1)
                                break;
                        }
                        fail_density = static_cast<double>(fail_count) / base_count;
#if defined(MP_DO_PERIOD_DEBUG)
                        fprintf(stdout, "%d (%d, %d),", fail_count, base_count, (reg.read(TGEN_CTL) & TGEN_CTL_MOON_CTL_MSK) ? 1 : 0);
#endif
                    }
                    else {
                        unsigned int tgen_ctl_val = reg.read(TGEN_CTL);
                        fail_density = (tgen_ctl_val & TGEN_CTL_MOON_CTL_MSK) ? 1.0 : 0.0;
                    }
                }
                        // Figure out what is next
                if (num_samples == 1) {
                    if (data[ii].Delta < 0) {
                        if (fail_density > 0.99) {
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, "    Stage %d resolved at %4d, fail_density %f", data[ii].AlignStage, data[ii].CurrentValue, fail_density);
#endif
                            data[ii].AlignStage++;
                            data[ii].StageSteps = 0;
                            data[ii].Delta = mp_AlignStages[data[ii].AlignStage].Delta;
                            data[ii].CurrentValue -= ((num_samples < 2) ? 3 : 0 + mp_AlignStages[data[ii].AlignStage].Delta);           // 1 delta because of the algorithm
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, " - new Delta %5d, new value %d\n", data[ii].Delta, data[ii].CurrentValue);
#endif
                        }
                    }
                    else if (data[ii].Delta > 0) {
                        if (fail_density < 0.01) {
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, "    Stage %d resolved at %4d, fail_density %f", data[ii].AlignStage, data[ii].CurrentValue, fail_density);
#endif
                            data[ii].AlignStage++;
                            data[ii].StageSteps = 0;
                            data[ii].Delta = mp_AlignStages[data[ii].AlignStage].Delta * -1;
                            data[ii].CurrentValue += ((num_samples < 2) ? 3 : 0 + mp_AlignStages[data[ii].AlignStage].Delta);
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, " - new Delta %5d, new value %d\n", data[ii].Delta, data[ii].CurrentValue);
#endif
                        }
                    }
                }
                else if (num_samples > 1) {
                    if (data[ii].Delta < 0) {
                        if (fail_density > 0.25) {
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, "    Stage %d resolved at %4d, fail_density %f", data[ii].AlignStage, data[ii].CurrentValue, fail_density);
#endif
                            data[ii].AlignStage++;
                            data[ii].StageSteps = 0;
                            data[ii].Delta = mp_AlignStages[data[ii].AlignStage].Delta;
                            data[ii].CurrentValue -= ((num_samples < 2) ? 3 : 0 + mp_AlignStages[data[ii].AlignStage].Delta);
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, " - new Delta %5d, new value %d\n", data[ii].Delta, data[ii].CurrentValue);
#endif
                        }
                    }
                    else if (data[ii].Delta > 0) {
                        if (fail_density < 0.75) {
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, "    Stage %d resolved at %4d, fail_density %f", data[ii].AlignStage, data[ii].CurrentValue, fail_density);
#endif
                            data[ii].AlignStage++;
                            data[ii].StageSteps = 0;
                            data[ii].Delta = mp_AlignStages[data[ii].AlignStage].Delta * -1;
                            data[ii].CurrentValue += ((num_samples < 2) ? 3 : 0 + mp_AlignStages[data[ii].AlignStage].Delta);
#if defined(MP_DO_PERIOD_DEBUG)
                            fprintf(stdout, " - new Delta %5d, new value %d\n", data[ii].Delta, data[ii].CurrentValue);
#endif
                        }
                    }
                }
            }
        }
    }
}


void RsrcAllocManager::
CleanupAlign(std::vector<MoonAlignData> &data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int ii;
    for (ii = 0; ii < data.size(); ii++) {
        reg.setResource(data[ii].Res.getFirstResourceItem());
        reg.write(TGEN_CTL, TGEN_CTL_PH_ADJ_LOOP_EN_WE);
        reg.write(TGEN_MOON_REF50_CNT, TGEN_MOON_REF50_CNT_MSYNC_EN_WE);        // clear msync enable
        unsigned int startup = reg.read(STARTUP_DLY);                           // This is needed to restore edge timing
        reg.write(STARTUP_DLY, startup);
    }
    hwc.usDelay().wait();
    SetupMsync(data, false);

    // Reset the ActiveBoard flag for all the boards known to this ResourceAllocator, then
    // set the ActiveBoard flag for the boards that were just programmed
    std::map<int, PerBoardPeriodInfo>::iterator it1;
    for (it1 = LastBoardPeriod.begin(); it1 != LastBoardPeriod.end(); ++it1) {
        PerBoardPeriodInfo &board_rec = LastBoardPeriod[it1 -> first];
        board_rec.ActiveBoard = false;
    }
    for (ii = 0; ii < data.size(); ii++) {
        int uid = data[ii].Res.currRegisterBus() -> getUid();
        PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
        board_rec.ActiveBoard = true;
    }
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxRxPipeAlignLoadPattern
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxRxPipeAlignLoadPattern()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxRxPipeAlignLoadPattern\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    MP_MTDPatternAllocator *pat_alloc = MP_MTDPatternAllocator::Instance();
    if (pat_alloc != NULL) {
        std::vector<unsigned int> seg_ids;
        Core::Resource allMP(UTL_PHX_BOARD_NAME_MP1);
        for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {
            unsigned int id = segItr.getRegisterBus().getUid();
            seg_ids.push_back(id);
        }

        // ------------------------------------------- IOS -----------------------------------------------------------

        // Load the IOS map entry (at 511) for the Rx and Tx Pattern
        for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            reg.write(IOS_MAP_P, (IOS_MAP_P_PTR_WE | 511));
            reg.write(IOS_MAP_DAT0, 0x00003FFF);
            reg.write(IOS_MAP_DAT0, 0x0);
            reg.write(IOS_MAP_DAT0, 0x0);
        }

        // ------------------------------------------- RX ------------------------------------------------------------

        // Allocate the Rx Pattern
        int num_seq_instructions = 16;
        int num_words_per_32 = OperMode == Mode1066Mbit ? 52 : 84;
        int num_mp_pins = OperMode == Mode1066Mbit ? 40 : 72;
        int hw_pat_length = (num_seq_instructions / 4) * num_words_per_32; // num-sequencer-instructions - 16 sequencer vectors

        RxPipeAlignPatPid = pat_alloc->AllocPid();
        pat_alloc->AllocPattern(seg_ids, hw_pat_length, RxPipeAlignPatPid, 4 * num_words_per_32, false); // MP_PATTERN_LOAD_MODULO in MP_BurstLoader.cpp. false for load at bottom
        unsigned int rx_load_addr;
        unsigned int returned_length;
        pat_alloc->GetPatternInfo(RxPipeAlignPatPid, rx_load_addr, returned_length);

        // Create the Rx pattern data and load it
        int pat_data[hw_pat_length];
        int index = 0;
        for (int ii=0; ii<4; ++ii) {
            for (int jj=0; jj<num_mp_pins; jj++)
                pat_data[index++] = 0xC3C3C3C3;  // pattern data (4 highs followed by 4 lows)
            for (int jj=0; jj<8; jj++)
                pat_data[index++] = 0xffffffff;  // ios map pointer (pointing to 255 in the upper bank)
            for (int jj=0; jj<4; jj++)
                pat_data[index++] = 0x00000000;  // opcode (NOPs)
        }
        Cosmos::ConstArrayOfInt rx_data((int*)pat_data, hw_pat_length, false);
        for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(TXR_DIR_ADR, rx_load_addr);
                    reg.dmaWrite(TXR_DIR_DAT, rx_data);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt& err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
        }

        // Allocate the Rx Segment Order Table
        int sot_size = 4;                                    // four 32-bit words per segment table entry, single pattern execution for the SOT
        RxPipeAlignSOTPid = pat_alloc->AllocPid();
        pat_alloc->AllocPattern(seg_ids, sot_size, RxPipeAlignSOTPid, 4 * num_words_per_32, false); // MP_PATTERN_LOAD_MODULO in MP_BurstLoader.cpp. false for load at bottom

        // Load the Rx Segment Order Table
        unsigned int buffer[sot_size];
        buffer[0] = rx_load_addr;
        // buffer[1] = 0x1d70000;         // type bit (PAR), enable subrate (SR=3 (this feature does not work - see 155356)), disable ignore fail (IF=1), disable data capture (DC=1), enable  fail capture (FC=3)
        buffer[1] = 0x1dd0000;            // type bit (PAR), enable subrate (SR=3 (this feature does not work - see 155356)), disable ignore fail (IF=1), enable  data capture (DC=3), disable fail capture (FC=1)
        buffer[2] = rx_load_addr;
        buffer[3] = 0xe000100 | (num_seq_instructions - 1); // end-flag, repeat of 1, length of pattern

        pat_alloc->GetPatternInfo(RxPipeAlignSOTPid, rx_load_addr, returned_length);
        for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            MP_PatMemHwAccess().loadBufferToPatMemory(reg, *buffer, sot_size, rx_load_addr, true);
        }

        // ------------------------------------------- TX ------------------------------------------------------------

        // Allocate the Tx Pattern
        num_seq_instructions = 16;
        hw_pat_length = (num_seq_instructions / 4) * num_words_per_32; // num-sequencer-instructions - 16 sequencer vectors

        TxPipeAlignPatPid = pat_alloc->AllocPid();
        pat_alloc->AllocPattern(seg_ids, hw_pat_length, TxPipeAlignPatPid, 4 * num_words_per_32, false); // MP_PATTERN_LOAD_MODULO in MP_BurstLoader.cpp. false for load at bottom
        unsigned int tx_load_addr;
        pat_alloc->GetPatternInfo(TxPipeAlignPatPid, tx_load_addr, returned_length);

        // Create the Tx pattern data and load it
        index = 0;
        for (int jj=0; jj<num_mp_pins; jj++)
            pat_data[index++] = 0xf0f0f000;      // pattern data (4 lows followed by 4 highs (held off by 8 leading lows))
        for (int jj=0; jj<8; jj++)
            pat_data[index++] = 0xffffffff;      // ios map pointer (pointing to 255 in the upper bank)
        pat_data[index++] = 0x00000000;          // opcode (NOPs)
        pat_data[index++] = 0x00000000;          // opcode (NOPs)
        pat_data[index++] = 0x02000000;          // opcode (RPT 2 on vector 16 (of 336)
        pat_data[index++] = 0x02000000;          // opcode (RPT 2 on vector 24 (of 336)
        for (int ii=0; ii<2; ++ii) {
            for (int jj=0; jj<num_mp_pins; jj++)
                pat_data[index++] = 0xf0f0f0f0;  // pattern data (4 highs followed by 4 lows)
            for (int jj=0; jj<8; jj++)
                pat_data[index++] = 0xffffffff;  // ios map pointer (pointing to 256 in the upper bank)
            for (int jj=0; jj<4; jj++)
                pat_data[index++] = 0x00000000;  // opcode (NOPs)
        }
	for (int jj=0; jj<num_mp_pins; jj++)
	    pat_data[index++] = 0x00f0f0f0;      // pattern data (4 highs followed by 4 lows); ending with 8 low's
	for (int jj=0; jj<8; jj++)
	    pat_data[index++] = 0xffffffff;      // ios map pointer (pointing to 256 in the upper bank)
	for (int jj=0; jj<4; jj++)
	    pat_data[index++] = 0x00000000;      // opcode (NOPs)
	
        Cosmos::ConstArrayOfInt tx_data((int*) &pat_data, hw_pat_length, false);
        for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {

            // loop to recover from dma interrupt
            long long TryLimit = 3;
            for (int tryCount(TryLimit); tryCount > 0; ) {
                try {
                    reg.setResource(segItr.getFirstResourceItem());
                    reg.write(TXR_DIR_ADR, tx_load_addr);
                    reg.dmaWrite(TXR_DIR_DAT, tx_data);
                    tryCount = 0; // Good dma, terminate try loop.
                }
                catch (LTXC::Cosmos::DmaInterrupt& err) {
                    if (--tryCount <= 0) {
                        err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                        throw err;
                    }
                }
                Cosmos::BaseException::clearException();
            }
        }

        // Allocate the Tx Segment Order Table
        TxPipeAlignSOTPid = pat_alloc->AllocPid();
        pat_alloc->AllocPattern(seg_ids, sot_size, TxPipeAlignSOTPid, 336, false); // 336 is MP_PATTERN_LOAD_MODULO in MP_BurstLoader.cpp. false for load at bottom

        // Load the Tx Segment Order Table
        buffer[0] = tx_load_addr;
        // buffer[1] = 0x1d70000;         // type bit (PAR), enable subrate (SR=3 (this feature does not work - see 155356)), disable ignore fail (IF=1), disable data capture (DC=1), enable  fail capture (FC=3)
        buffer[1] = 0x1dd0000;            // type bit (PAR), enable subrate (SR=3 (this feature does not work - see 155356)), disable ignore fail (IF=1), enable  data capture (DC=3), disable fail capture (FC=1)
        buffer[2] = tx_load_addr;
        buffer[3] = 0xe000100 | (num_seq_instructions - 1); // end-flag, repeat of 1, length of pattern

        pat_alloc->GetPatternInfo(TxPipeAlignSOTPid, tx_load_addr, returned_length);
        for (Core::SegmentRsrcIter segItr(allMP); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            MP_PatMemHwAccess().loadBufferToPatMemory(reg, *buffer, sot_size, tx_load_addr, true);
        }

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
        if (mp_pipe_align_debug == true) {
            printf ("PIPE_ALIGN_DEBUG:\n");
            unsigned int tmp_load_addr;
            pat_alloc->GetPatternInfo(TxPipeAlignPatPid, tmp_load_addr, returned_length);
            printf ("  TxPipeAlignPatPid: %d, load_addr: %d (0x%08x), length: %d\n", TxPipeAlignPatPid, tmp_load_addr, tmp_load_addr, returned_length);
            pat_alloc->GetPatternInfo(TxPipeAlignSOTPid, tmp_load_addr, returned_length);
            printf ("  TxPipeAlignSOTPid: %d, load_addr: %d (0x%08x), length: %d\n", TxPipeAlignSOTPid, tmp_load_addr, tmp_load_addr, returned_length);
            pat_alloc->GetPatternInfo(RxPipeAlignPatPid, tmp_load_addr, returned_length);
            printf ("  RxPipeAlignPatPid: %d, load_addr: %d (0x%08x), length: %d\n", RxPipeAlignPatPid, tmp_load_addr, tmp_load_addr, returned_length);
            pat_alloc->GetPatternInfo(RxPipeAlignSOTPid, tmp_load_addr, returned_length);
            printf ("  RxPipeAlignSOTPid: %d, load_addr: %d (0x%08x), length: %d\n", RxPipeAlignSOTPid, tmp_load_addr, tmp_load_addr, returned_length);
        }
#endif
    }
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxRxPipeAlignLoadPattern took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif

}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxRxPipeAlignRunPattern
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxRxPipeAlignRunPattern(unsigned int sot_load_addr)
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxRxPipeAlignRunPattern\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    int const pat_prime_timeout(10000); // 10ms
    int const pat_busy_timeout (1000000); // 1s
    typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;
    HwStatusItems pat_run_enables;

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {

            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes.getFirstResourceItem());
            reg.write(VGEN_CSR, VGEN_CSR_EN_KAP_WE | VGEN_CSR_CLR_PAT);                   // clear keep alive enable, clear pseq cache load enables
            reg.write(SEG_ORDER_PTR, sot_load_addr & SEG_ORDER_PTR_ADR);
            reg.write(SEG_ORDER_LEN, (SEG_ORDER_LEN_EN_WE | SEG_ORDER_LEN_EN | SEG_ORDER_LEN_LGTH_WE | 0x1));
            reg.write(VGEN_CSR, VGEN_CSR_MODE_WE | VGEN_CSR_INIT_SEQ);                    // prime caches

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
            if (mp_pipe_align_log_debug == true) {
                reg.write(CSC_DATA_PTR, 0);
                reg.write(CGEN_DATA_LEN, 1024);
                reg.write(CGEN_INPUT_FILT_CSR, CGEN_INPUT_FILT_CSR_QUAL_WE     | 1 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC always
                                                                                 0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // FC disabled
                                               CGEN_INPUT_FILT_CSR_ARM_TRIG_WE | 2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
                                                                                 1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET     ); // arm always
            }
#endif
            // wait for prime
            Core::HwStatus::ItemPtr pat_run_en = reg.getStatusItem("PAT_RUN_EN");
            Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
            if (!isSim) {
                tag->append(Core::HwStatus::Event(pat_run_en, Core::HwStatus::IsSet), pat_prime_timeout);
                pat_run_enables.push_back(pat_run_en);
            }
            hwc.usDelay() |= tag.get();
        }
    }
    hwc.usDelay().wait();

    // check for prime timeout
    for (HwStatusItems::const_iterator str(pat_run_enables.begin()), sEnd(pat_run_enables.end()); str != sEnd; ++str)
        if ((*str)->isClear())
            COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager sequencer prime timeout.", "");

    // run and wait for the pattern to complete
    pat_run_enables.clear();
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes.getFirstResourceItem());
            reg.write(VGEN_CSR, 0x400); // Bit 10 or VGEN_SCR causes a pattern execution (local to the instrument (marked as "Reserved" in the FW spec - hence the usage of a hex code))
            Core::HwStatus::ItemPtr pat_busy(reg.getStatusItem("PAT_RUN_EN"));
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            if (!isSim) {
                tag->append(Core::HwStatus::Event(pat_busy, Core::HwStatus::IsClear), pat_busy_timeout);
                pat_run_enables.push_back(pat_busy);
            }
            hwc.usDelay() |= tag.get();
        }
    }
    hwc.usDelay().wait(); // wait for the pattern to start and complete

    // check for pattern run timeout
    for (HwStatusItems::const_iterator str(pat_run_enables.begin()), sEnd(pat_run_enables.end()); str != sEnd; ++str)
        if ((*str)->isSet())
            COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager sequencer execution timeout.", "");

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxRxPipeAlignRunPattern took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// The Tx4UIAdjustMap is used to perform a lookup of 4 independent input values to provide one output value.
// The four input values are:
// -- The first value represents the difference between current delay value and the baseline delay value
// -- The second value is the baseline state of the PE_FIFO_DLY_TST::EDGE_F and PE_FIFO_DLY_TST::EDGE_R bits
// -- The third value is the current state of the PE_FIFO_DLY_TST::EDGE_F and PE_FIFO_DLY_TST::EDGE_R bits
// -- The fourth value is the difference between the baseline phase and the current phase setting
// The output value:
// -- The fifth value is the output value of the table. It is the tx_bit_shift value
// Values not in the map are treated as error conditions
// ----------------------------------------------------------------------------------------------------------
typedef std::tuple<int,int,int,int> mapkey;
std::map<mapkey, int> Tx4UIAdjustMap = {
    // For the cases where new pipe delay == initial pipe delay, new R/F bit
    // state == initial R/F bit state, and TX_PHASE is don't-care.  Action is do
    // nothing (no UI slip).
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 0, 0,  0) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 0, 0,  0) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 2, 2,  0) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 3, 3,  0) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 0, 0, -1) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 2, 2, -1) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 3, 3, -1) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 0, 0,  1) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 2, 2,  1) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 3, 3,  1) ),   0)},

    // For the case where new pipe delay == initial pipe delay, R/F bit changed
    // from 0x2 to 0x3, and new TX_PHASE > old TX_PHASE.
    // state == initial R/F bit state.  Action is do nothing (2 UI slip).
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 2, 3,  1) ),   0)},

    // New pipe delay == initial pipe delay, R/F bit changed from 0x2 to 0x3,
    // and new TX_PHASE < old TX_PHASE.
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 2, 3, -1) ),   0)},

    // New pipe delay == initial pipe delay, R/F bit changed from 0x3 to 0x2,
    // and TX_PHASE is don't-care.  Action is do nothing (saw 2UI shift).
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 3, 2,  0) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 2, 3,  0) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 3, 2, -1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 0, 3, 2,  1) ),   0)},

    // New pipe delay == (initial pipe delay + 1), R/F bit state unchanged and
    // TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT by 4 (saw 2UI
    // shift).
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 0, 0,  0) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 2, 2,  0) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 3, 3,  0) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 0, 0, -1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 2, 2, -1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 3, 3, -1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 0, 0,  1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 2, 2,  1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 3, 3,  1) ),  -4)},

    // New pipe delay == (initial pipe delay + 1), R/F bit state changed from
    // 0x3 to 0x2, and TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT
    // by 4 (saw 4UI shift).
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 3, 2,  0) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 3, 2, -1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 3, 2,  1) ),  -4)},

    // New pipe delay == (initial pipe delay + 1), R/F bit state changed from
    // 0x2 to 0x3, and TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT
    // by 4 (saw 6UI shift).
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 2, 3,  0) ),   0)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 2, 3, -1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 1, 2, 3,  1) ),   0)},

    // New pipe delay == (initial pipe delay + 2), R/F bit state changed from
    // 0x3 to 0x2, and TX_PHASE is don't-care.  Action is decrement TX_BIT_SHIFT
    // by 4 (saw 6UI shift).
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 3, 2,  0) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 3, 2, -1) ),  -4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 3, 2,  1) ),  -4)},

    // New Phaser delay < initial phaser delay.  Do nothing.
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 3, 2, -1) ),  0)},
    // New TX phase == prev TX phase.  Saw 2 UI jump, adjust by 4.
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 3, 2,  0) ),  0)},

    // This is to handle jumps (FIFO was clocked twice), as opposed to the
    // more common slips (FIFO got deeper).
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 2, 2,  0) ),   4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 2, 2, -1) ),   4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 2, 2,  1) ),   4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 3, 3,  0) ),   4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 3, 3, -1) ),   4)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-1, 3, 3,  1) ),   4)},

    {std::pair<mapkey,int>(mapkey( std::make_tuple(-2, 2, 2,  0) ),   8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-2, 2, 2, -1) ),   8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-2, 2, 2,  1) ),   8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-2, 3, 3,  0) ),   8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-2, 3, 3, -1) ),   8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-2, 3, 3,  1) ),   8)},

    // These rules deal with 8, 12, and 16 UI jumps.  2015-03-10
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 2, 2,  0) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 3, 3,  0) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 0, 0, -1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 2, 2, -1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 3, 3, -1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 0, 0,  1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 2, 2,  1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 3, 3,  1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 2, 2, 3, -1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 3, 2,  0) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 3, 2, -1) ),  -8)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 3, 2,  1) ),  -8)},

    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 0, 0,  0) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 2, 2,  0) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 3, 3,  0) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 0, 0, -1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 2, 2, -1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 3, 3, -1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 0, 0,  1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 2, 2,  1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 3, 3,  1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 3, 2, 3, -1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 4, 3, 2,  0) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 4, 3, 2, -1) ), -12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple( 4, 3, 2,  1) ), -12)},

    {std::pair<mapkey,int>(mapkey( std::make_tuple(-3, 2, 2,  0) ),  12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-3, 2, 2, -1) ),  12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-3, 2, 2,  1) ),  12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-3, 3, 3,  0) ),  12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-3, 3, 3, -1) ),  12)},
    {std::pair<mapkey,int>(mapkey( std::make_tuple(-3, 3, 3,  1) ),  12)}
};


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxRxPipeAlignmentLogDump
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxRxPipeAlignmentLogDump(bool align_rx, int board_index, int exec_counter, bool done, bool two_ui_slip_mode)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    if (mp_pipe_align_debug == true) {
        Core::DmaAccessBuffer dmabuff(hwc.getRegister());
        printf ("PIPE_ALIGN_DEBUG:\n");
        printf ("  Search Done: %s, Exec Counter: %d, Segment Index: %d\n", done == true ? "TRUE" : "FALSE", exec_counter, board_index);
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[board_index].TxRxRes); !iter.atEnd(); ++iter) {
            reg.setResource(*iter);
            int fail_count = reg.read(PFC_FAIL_CNT);
            int test_count = reg.read(FCC_TSTCA);
            unsigned int bit_shift_val = 0;
            if (align_rx == true)
                bit_shift_val = reg.read(PE_RX_BIT_SHIFT);
            else 
                bit_shift_val = reg.read(PE_TX_BIT_SHIFT);
            
            printf ("  Pin %2d, %s Bit Shift: 0x%08x, Fail Counter: %3d, Test Counter: %3d\n",
                    (*iter).getInstrRelativeId(), align_rx == true ? "Rx" : "Tx", bit_shift_val, fail_count, test_count);
        }

        if (mp_pipe_align_log_debug == true) {
            reg.setResource(TxRxPipeAlignDataArr[board_index].TxRxRes.getFirstResourceItem());
            reg.write(CLC_PTR, 1 << CLC_PTR_DATA_MD_OFFSET);
            reg.write(DCM_MAP_P, DCM_MAP_P_VEC_DATA_MD_WE | DCM_MAP_P_WORDN_WE | 0x2 << DCM_MAP_P_WORDN_OFFSET); // enable count and vector address; 3 word for 32 bit map

            int num_log_entries = reg.read(CSC_DATA) & CSC_DATA_VAL;
            int num_words_per_entry = 5; // 5 words (vector-addr, cycle-cnt, data0, data1, and data2)
            int log_data_size = num_log_entries * num_words_per_entry;
            std::vector<unsigned int> log_data;
            log_data.resize(log_data_size);

            dmabuff.setResource(TxRxPipeAlignDataArr[board_index].TxRxRes.getFirstResourceItem());
            for (int jj=0; jj<log_data_size; ++jj)
                dmabuff.postRead(CLC_DAT_0, log_data[jj]);

            dmabuff.doDma();
            dmabuff.clear();

            for (int kk=0; kk<num_log_entries; ++kk) {
                int index = kk * num_words_per_entry;
                if ((kk != 0) && ((kk % 8) == 0))
                    printf ("\n");

                if (kk == 0) {
                    printf ("                                                                                           \n");
                    printf ("                                  1 12 23 34 45 67 78                                      \n");
                    printf ("    Cycle Count   Vect Address   00 22 44 66 88 00 22        Data0       Data1       Data2 \n");
                    printf ("    ------------  ------------   --------------------   ----------  ----------  ----------  (%s%s Exec: %d, Slot: %d)\n",
                            align_rx == true ? "RX" : "TX",
                            ((align_rx == true) && (two_ui_slip_mode == true)) ? "2UI" : "",
                            exec_counter,
                            TxRxPipeAlignDataArr[board_index].TxRxRes.getSlotId());
                }
                printf("    %12d  %12d   %d%d %d%d %d%d %d%d %d%d %d%d %d%d   0x%08x  0x%08x  0x%08x \n",
                       log_data[index+1], (log_data[index+0] & 0x3fffffff),
                       ((log_data[index+2] >>  0) & 0x1),       // chan  0  port 0
                       ((log_data[index+2] >>  9) & 0x1),       // chan 10        
                       ((log_data[index+2] >> 10) & 0x1),       // chan 12  port 1
                       ((log_data[index+2] >> 19) & 0x1),       // chan 22        
                       ((log_data[index+2] >> 20) & 0x1),       // chan 24  port 2
                       ((log_data[index+2] >> 29) & 0x1),       // chan 34        
                       ((log_data[index+2] >> 30) & 0x1),       // chan 36  port 3
                       ((log_data[index+3] >> (39-32)) & 0x1),  // chan 46        
                       ((log_data[index+3] >> (40-32)) & 0x1),  // chan 48  port 4
                       ((log_data[index+3] >> (49-32)) & 0x1),  // chan 58
                       ((log_data[index+3] >> (50-32)) & 0x1),  // chan 60  port 5
                       ((log_data[index+3] >> (60-32)) & 0x1),  // chan 70
                       ((log_data[index+3] >> (61-32)) & 0x1),  // chan 72  port 6
                       ((log_data[index+4] >> (71-64)) & 0x1),  // chan 82
                       log_data[index+2], log_data[index+3], log_data[index+4]);
            }
        }
    }
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxRxPipeAlignmentUserBackup
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxRxPipeAlignmentUserBackup()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxRxPipeAlignmentUserBackup\n", GetIndent(indentCounter));
    Cosmos::CpuTickTime start_time;
    indentCounter++;
#endif

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Backup the user register settings. This will be restored once both Rx and Tx PipeAlignment is complete.
    Core::DmaAccessBuffer dmabuff(hwc.getRegister());
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        // Per pin & per port registers to save and restore
        // The code does not make provisons to save and restore port registers once, instead the 
        // code iterates over resource-items. The overhead of this expected to be minimal since
        // only pins 0,10 of each port are in the TxRxPipeAlignDataArr[ii].TxRxRes resouce.
        bool do_once_per_board = true;
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
	    dmabuff.setResource(*iter);
            if (do_once_per_board == true) {
                dmabuff.postRead(REPDEC_RATE,         TxRxPipeAlignDataArr[ii].repdec_rate_val);
                dmabuff.postRead(SEG_ORDER_PTR,       TxRxPipeAlignDataArr[ii].seg_order_ptr_val);
                dmabuff.postRead(SEG_ORDER_LEN,       TxRxPipeAlignDataArr[ii].seg_order_len_val);
                dmabuff.postRead(FCC_CSR,             TxRxPipeAlignDataArr[ii].fcc_csr_val);
                // Note: This needs to be updated to backup/restore the SCAN segment order table when the system supports SCAN
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                if (mp_pipe_align_log_debug == true) {
                    dmabuff.postRead(CGEN_DATA_LEN,       TxRxPipeAlignDataArr[ii].cgen_data_len_val);
                    dmabuff.postRead(CGEN_INPUT_FILT_CSR, TxRxPipeAlignDataArr[ii].cgen_input_filt_csr_val);
                }
#endif
                do_once_per_board = false;
            }
            dmabuff.postRead(TX_T0_OFFSET_PE,    TxRxPipeAlignDataArr[ii].tx_t0_offset_pe_vals[iter.getIterId()]);
            dmabuff.postRead(PE_CH_CMP_PATH_CTL, TxRxPipeAlignDataArr[ii].pe_ch_cmp_path_ctl_vals[iter.getIterId()]);
            dmabuff.postRead(PIN_STATE,          TxRxPipeAlignDataArr[ii].pin_state_vals[iter.getIterId()]);
            dmabuff.postRead(PE_DRV_CTL,         TxRxPipeAlignDataArr[ii].pe_drv_ctl_vals[iter.getIterId()]);
        }
        dmabuff.doDma();
        dmabuff.clear();
    }
    
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].AllRes); !iter.atEnd(); ++iter) {
            dmabuff.setResource(*iter);
            dmabuff.postRead(PE_CH_DA_PATH_CTL,  TxRxPipeAlignDataArr[ii].pe_ch_da_path_ctl_vals[iter.getIterId()]);
        }
        dmabuff.doDma();
        dmabuff.clear();
    }

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxRxPipeAlignmentUserBackup took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxRxPipeAlignmentUserRestore
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxRxPipeAlignmentUserRestore(bool restore_due_to_exception)
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxRxPipeAlignmentUserRestore\n", GetIndent(indentCounter));
    Cosmos::CpuTickTime start_time;
    indentCounter++;
#endif

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Restore the user register settings. This data was read at the start of RxPipeAlignment
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        bool do_once_per_board = true;
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
            reg.setResource(*iter);
            if (do_once_per_board == true) {
                reg.write(IOS_MAP_P,           IOS_MAP_P_KAP_IOS_BANK_EN_WE); // disable the upper bank for KA IOSets
                reg.write(REPDEC_RATE,         TxRxPipeAlignDataArr[ii].repdec_rate_val);
                reg.write(SEG_ORDER_PTR,        TxRxPipeAlignDataArr[ii].seg_order_ptr_val);
                reg.write(SEG_ORDER_LEN,       (TxRxPipeAlignDataArr[ii].seg_order_len_val   | SEG_ORDER_LEN_restore_we));
                reg.write(FCC_CSR,             (TxRxPipeAlignDataArr[ii].fcc_csr_val         | FCC_CSR_restore_we));
                // Note: This needs to be updated to backup/restore the SCAN segment order table when the system supports SCAN
                reg.write(CSC_DATA_PTR, 0);
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                if (mp_pipe_align_log_debug == true) {
                    reg.write(CGEN_DATA_LEN,       TxRxPipeAlignDataArr[ii].cgen_data_len_val);
                    reg.write(CGEN_INPUT_FILT_CSR, (TxRxPipeAlignDataArr[ii].cgen_input_filt_csr_val | CGEN_INPUT_FILT_CSR_QUAL_WE | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE));
                }
#endif
                do_once_per_board = false;
            }
            reg.write(PE_DRV_CTL,         (TxRxPipeAlignDataArr[ii].pe_drv_ctl_vals[iter.getIterId()]         | PE_DRV_CTL_restore_we));         // PE_DRV_CTL will clear DBG mode and re-establish the pin connections (see 156316 & 158170)
            reg.write(TX_T0_OFFSET_PE,     TxRxPipeAlignDataArr[ii].tx_t0_offset_pe_vals[iter.getIterId()]);
            reg.write(PE_CH_CMP_PATH_CTL, (TxRxPipeAlignDataArr[ii].pe_ch_cmp_path_ctl_vals[iter.getIterId()] | PE_CH_CMP_PATH_CTL_restore_we));
            reg.write(PIN_STATE,          (TxRxPipeAlignDataArr[ii].pin_state_vals[iter.getIterId()]          | PIN_STATE_restore_we));         
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

    if (restore_due_to_exception == false) {
        TxCorrect4UISlip(false);
    }
    else {
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
                MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(TxRxPipeAlignDataArr[ii].TxRxRes.getInstrInfo(), LTXC::Core::InstrCal::PREVIOUS_CALMODE));
                Core::RegisterBus &regBus = TxRxPipeAlignDataArr[ii].TxRxRes.getRegisterBus();
                Core::Resource busRsrc(regBus.getRsrcId());
                Core::HWContext::ResourcePusher pushit(hwc, busRsrc); 

                int uid = TxRxPipeAlignDataArr[ii].TxRxRes.currRegisterBus() -> getUid();
                PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
                double period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
                double seq_period = period * 8.0;
                double freq = 1/period;

                calData.timing.setTargetFrequency(freq);
                calData.timing.bitCellVern0.writeDataToHw(hwc);
            }
        }
    }

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].AllRes); !iter.atEnd(); ++iter) {
            reg.setResource(*iter);
            reg.write(PE_CH_DA_PATH_CTL,  (TxRxPipeAlignDataArr[ii].pe_ch_da_path_ctl_vals[iter.getIterId()] | PE_CH_DA_PATH_CTL_restore_we));
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxRxPipeAlignmentUserRestore took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::RxPipeAlignmentSearch
// ----------------------------------------------------------------------------------------------------------
struct mp_ShiftPointT {
    int anchorPoint;
    double crossoverFrequency;
};

static struct mp_ShiftPointT mp_ShiftPoints[] = {
    {15, 0.0},
    {15, 596.0E+6}, 
    {15, 721.0E+6}, 
    {16, 847.0E+6}, 
    {16, 972.0E+6} 
};

static const int mp_NumShiftPoints = sizeof(mp_ShiftPoints) / sizeof(mp_ShiftPoints[0]);

void RsrcAllocManager::
RxPipeAlignmentSearch(bool TwoUISlipMode)
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of RxPipeAlignmentSearch\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    std::cout << "RsrcAllocManager::RxPipeAlignmentSearch" << std::endl;
    if (TwoUISlipMode == true)
    { std::cout << "TwoUISlipMode = TRUE" << std::endl; }
    else
    { std::cout << "TwoUISlipMode = FLASE" << std::endl; }

#endif
    bool InSim = (Core::TesterBusIf().isSimMode()) ? true : false;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    unsigned int const init_bit_shift = 0;   // start value for rx align is 0;
    unsigned int const max_bit_shift = 31;   // max value obtained from MP1SetPeriod
    std::map<Core::Resource, unsigned int> bit_shift_values;

    if (TwoUISlipMode == true) {
        // For 2 UI slip detection, the search must start at initial RX bit shift
        // minus 4, and end at initial RX bit shift plus 4 (or sooner, if the pin fail
        // counter == 0).  This code sets the proper starting value for RX bit
        // shift.
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                reg.setResource(*iter);
                unsigned data = (reg.read(PE_RX_BIT_SHIFT) & PE_RX_BIT_SHIFT_VAL) >> PE_RX_BIT_SHIFT_VAL_OFFSET;
                if (data >= 4)
                    data -= 4;
                else
                    data = 0;
                reg.write(PE_RX_BIT_SHIFT, ((data & PE_RX_BIT_SHIFT_VAL) << PE_RX_BIT_SHIFT_VAL_OFFSET));

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                std::cout << "slot " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId() << " channel " << (*iter).getInstrRelativeId() << " initial RX bit shift = " << data << std::endl;
#endif

                bit_shift_values[*iter] = data;
                hwc.usDelay() |= reg.getTag(0).get();
            }
        }
        hwc.usDelay().wait();
    }
    else {
        // This code determines where to start the search for each port; i.e.
        // where to set PE_RX_BIT_SHIFT before running the pattern.
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
                int uid = TxRxPipeAlignDataArr[ii].TxRxRes.currRegisterBus() -> getUid();
                PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
                double period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
                double freq = 1/period;

                for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                    reg.setResource(*iter);
                    // Read PE_RX_BIT_SHIFT.  Calculate the difference between the actual bit
                    // shift value and the programmed bit shift value.  The actual is normally
                    // expected to be >= the programmed value.
                    unsigned data = reg.read(PE_RX_BIT_SHIFT);
                    unsigned const peRxBitShiftActual     = (data & PE_RX_BIT_SHIFT_ACT) >> PE_RX_BIT_SHIFT_ACT_OFFSET;
                    unsigned const peRxBitShiftProgrammed = (data & PE_RX_BIT_SHIFT_VAL) >> PE_RX_BIT_SHIFT_VAL_OFFSET;
                    int const actualMinusProgrammed       = (peRxBitShiftActual - peRxBitShiftProgrammed);

                    // Read PE_RX_PHASE.  If the programmed phaser setting is greater than the
                    // actual (all timing registers applied) phaser setting, then the phaser
                    // has "wrapped" around through zero, and PE_RX_BIT_SHIFT must be changed
                    // to compensate.
                    // Phase settings are calculated as ratios for this determination
                    // (0 <= x <= 1), and the actual phaser setting is also adjusted for the
                    // calibrated phaser bit weight.
                    data = reg.read(PE_RX_PHASE);
                    unsigned const rxPhaseActual     = (data & PE_RX_PHASE_ACT) >> PE_RX_PHASE_ACT_OFFSET;
                    unsigned const rxPhaseProgrammed = (data & PE_RX_PHASE_VAL) >> PE_RX_PHASE_VAL_OFFSET;
                    unsigned const rxPhaseWrap       = (data & PE_RX_PHASE_CARRY) >> PE_RX_PHASE_CARRY_OFFSET;
                    if ((rxPhaseWrap) && (TxRxPipeAlignDataArr[ii].rx_clock_wrap[iter.getIterId()])) {
                        // clear the implied RX clock wrap flag from above
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                    std::cout << "slot " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                        << " channel " << (*iter).getInstrRelativeId()
                        << " >>>RX phaser wrapped<<<" << std::endl;
#endif
                        TxRxPipeAlignDataArr[ii].rx_clock_wrap[iter.getIterId()] = 0;
                    }
                    else if ((rxPhaseWrap == 0) && (TxRxPipeAlignDataArr[ii].rx_clock_wrap[iter.getIterId()])) {
                        if (rxPhaseActual > rxPhaseProgrammed)
                            TxRxPipeAlignDataArr[ii].rx_clock_wrap[iter.getIterId()] = 0;
                    }

                    // Determine PE_RX_BIT_SHIFT difference value from the cal file, and interpolate for
                    // the target frequency.
                    data = (reg.read(RX_PE_PHASE_ADJ) & RX_PE_PHASE_ADJ_VAL) >> RX_PE_PHASE_ADJ_VAL_OFFSET;
                    double actualPhaserBitWeight = data / 4.0;

                    int oneUiShift = 0;
                    oneUiShift -= rxPhaseWrap;
                    oneUiShift -= TxRxPipeAlignDataArr[ii].rx_clock_wrap[iter.getIterId()];

                    int offset = actualMinusProgrammed + oneUiShift;
                    offset -= TxRxPipeAlignDataArr[ii].rx_shift_flag[iter.getIterId()];

                    // Reduce the start of the search from the default value by the offset
                    // just computed.  In order to keep the actual starting values within an
                    // 8 UI window, the default starting value increases with frequency.
                    int anchorPoint = 0;
                    for (int jj = mp_NumShiftPoints - 1; jj >= 0; --jj) {
                        if (freq > mp_ShiftPoints[jj].crossoverFrequency) {
                            anchorPoint = mp_ShiftPoints[jj].anchorPoint;
                            break;
                        }
                    }

                    int searchStartValue = anchorPoint - offset;
                    while (searchStartValue < 0) {
                        // Compensate for negative RX bit shift values by adding 8, which is the
                        // period of the divided TX clock that is used as the test pattern for
                        // RX pipe alignment.
                        searchStartValue += 8;
                        offset -= 8;
                    }
                    // Write the Starting offset to hardware (to PE_RX_BIT_SHIFT).  The
                    // current hardware context includes just one pin.  Note that an increase
                    // in RX_BIT_SHIFT effectively means that the compare data arrive sooner
                    // at the compare (fail) logic.  The drive side (TX_BIT_SHIFT) functions
                    // in the opposite way.
                    TxRxPipeAlignDataArr[ii].rx_search_start_offset[iter.getIterId()] = offset;

                    reg.write(PE_RX_BIT_SHIFT, ((searchStartValue & PE_RX_BIT_SHIFT_VAL) << PE_RX_BIT_SHIFT_VAL_OFFSET));
                    bit_shift_values[*iter] = searchStartValue;
                    hwc.usDelay() |= reg.getTag(0).get();
                }
            }
        }
        hwc.usDelay().wait();
    }

    MP_MTDPatternAllocator *pat_alloc = MP_MTDPatternAllocator::Instance();
    if (pat_alloc != NULL) {
        unsigned int sot_load_addr;
        unsigned int length;
        if (TwoUISlipMode == true)
            pat_alloc->GetPatternInfo(TxPipeAlignSOTPid, sot_load_addr, length);
        else
            pat_alloc->GetPatternInfo(RxPipeAlignSOTPid, sot_load_addr, length);

        bool done = false;
        int exec_counter = 0;
        while ((done == false) && (exec_counter < 100)) {

            // Prime the pattern burst with one "dummy" burst. This is to *hide* what appears to be FW bug.
            // Without the extra burst an intermittent failure in the user pattern is observed. The fail
            // signature shows an 8UI slip. In such cases we found that the RxPattern (as part of RxPipeAlignment)
            // produces a failcount value of 3 (or 4) however, the pattern log shows a passing pattern. This issue
            // can also be seen in the DCV software, however, root cause was never performed.
            // The intermittent fails were observed in the WFCompiler 193 period test.
            // HZ 4-3-2015, see SPR 157772
            if (exec_counter == 0)
                TxRxPipeAlignRunPattern(sot_load_addr);

            TxRxPipeAlignRunPattern(sot_load_addr);

            // Detect flat-line log condition. If this condition present, throw an exception
            // and try again. See SPR 156710
            if ((exec_counter == 0) && (TwoUISlipMode == false)) {
                for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
                    for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                        reg.setResource(*iter);
                        if ((InSim == false) && ((reg.read(PE_RX_RB) & PE_RX_RB_RX) == 0)) {
                            std::ostringstream detail;
                            detail << "Stage: Rx"
                                   << ", slot: "    << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                                   << ", channel: " << (*iter).getInstrRelativeId();
                            COSMOS_THROW(MP1FlatLineRecovery, "Internal error: RsrcAllocManager zero log detected.",  detail.str());

                        }
                    }
                }
            }

            done = true;
            for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {

                // Is the fail counter == zero for the current port?  If yes, the RX (or TX)
                // pipe for that port is aligned.  If not, increment the RX (or TX) bit shift,
                // and try again.  Increment by 1, regardless of how many fails were found.
                // If bit shift > upper limit, abort.

                for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                    reg.setResource(*iter);
                    int fail_count = reg.read(PFC_FAIL_CNT);
                    if (fail_count != 0) {
                        bit_shift_values[*iter]++;
                        if (bit_shift_values[*iter] > max_bit_shift) {
                            std::ostringstream detail;
                            detail << "Unable to set the Rx shift value for slot: " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                                   << ", channel: " << (*iter).getInstrRelativeId();
                            COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager reached maximum range (code 0x1).", detail.str());
                            done = true;
                            break;
                        }
                        else {
                            reg.write(PE_RX_BIT_SHIFT, (bit_shift_values[*iter] << PE_RX_BIT_SHIFT_VAL_OFFSET));
                            done = false;
                            hwc.usDelay() |= reg.getTag(0).get();
                        }
                    }
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                    std::cout << "slot " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId() << " channel " << (*iter).getInstrRelativeId() << " fail count = " << fail_count << " for RX BIT SHIFT of " << bit_shift_values[*iter] << std::endl;
#endif
                }

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                TxRxPipeAlignmentLogDump(true, ii, exec_counter, done, TwoUISlipMode);
#endif
            }
            if ((TwoUISlipMode == false) && (done == true)) {
                for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
                    for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                        reg.setResource(*iter);
                        int data = bit_shift_values[*iter] + TxRxPipeAlignDataArr[ii].rx_search_start_offset[iter.getIterId()];
                        if (data > max_bit_shift) {
                            std::ostringstream detail;
                            detail << "Unable to set the Rx shift value for slot: " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                                   << ", channel: " << (*iter).getInstrRelativeId();
                            COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager reached maximum range (code 0x2).", detail.str());
                            done = true;
                            break;
                        }
                        else {
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                            std::cout << "Writing slot " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                                << " channel " << (*iter).getInstrRelativeId()
                                << " PE_RX_BIT_SHIFT to " << data << std::endl;
#endif
                            reg.write(PE_RX_BIT_SHIFT, (data << PE_RX_BIT_SHIFT_VAL_OFFSET));
                            hwc.usDelay() |= reg.getTag(0).get();
                        }
                    }
                }
            }
            exec_counter++;
            hwc.usDelay().wait();
        }
    }

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sRxPipeAlignmentSearch took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxPipeAlignmentSearch
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxPipeAlignmentSearch()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxPipeAlignmentSearch\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif
    bool InSim = (Core::TesterBusIf().isSimMode()) ? true : false;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    unsigned int const init_bit_shift = 0;   // start value for tx align is 0
    unsigned int const max_bit_shift = 31;   // max value obtained from MP1SetPeriod
    std::map<Core::Resource, unsigned int> bit_shift_values;

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes);
            reg.write(PE_TX_BIT_SHIFT, ((init_bit_shift & PE_TX_BIT_SHIFT_VAL) << PE_TX_BIT_SHIFT_VAL_OFFSET));
            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter)
                bit_shift_values[*iter] = init_bit_shift;
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

    MP_MTDPatternAllocator *pat_alloc = MP_MTDPatternAllocator::Instance();
    if (pat_alloc != NULL) {
        unsigned int sot_load_addr;
        unsigned int length;
        pat_alloc->GetPatternInfo(TxPipeAlignSOTPid, sot_load_addr, length);

        bool done = false;
        int exec_counter = 0;
        while ((done == false) && (exec_counter < 100)) {

            TxRxPipeAlignRunPattern(sot_load_addr);

            done = true;
            for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {

                // Is the fail counter == zero for the current port?  If yes, the RX (or TX)
                // pipe for that port is aligned.  If not, increment the RX (or TX) bit shift,
                // and try again.  Increment by 1, regardless of how many fails were found.
                // If bit shift > upper limit, abort.

                for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                    reg.setResource(*iter);
                    int fail_count = reg.read(PFC_FAIL_CNT);
                    if (fail_count != 0) {
                        bit_shift_values[*iter]++;
                        if (bit_shift_values[*iter] > max_bit_shift) {
                            std::ostringstream detail;
                            detail << "Unable to set the Tx shift value for slot: " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                                   << ", channel: " << (*iter).getInstrRelativeId();
                            COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager reached maximum range (code 0x1).", detail.str());
                            done = true;
                            break;
                        }
                        else {
                            reg.write(PE_TX_BIT_SHIFT, (bit_shift_values[*iter] << PE_TX_BIT_SHIFT_VAL_OFFSET));
                            done = false;
                            hwc.usDelay() |= reg.getTag(0).get();
                        }
                    }
                }
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                TxRxPipeAlignmentLogDump(false, ii, exec_counter, done);
#endif
            }
            if (done == true) {
                // Modeled after the diag routine: DoTxBitShiftCompensation
                for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
                    for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                        reg.setResource(*iter);
                        if (TxRxPipeAlignDataArr[ii].one_ui_shift_flag[iter.getIterId()] != 0) {
                            int data = bit_shift_values[*iter] - TxRxPipeAlignDataArr[ii].one_ui_shift_flag[iter.getIterId()];
                            if (data < 0) {
                                std::ostringstream detail;
                                detail << "Unable to set the Tx shift value for slot: " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                                       << ", channel: " << (*iter).getInstrRelativeId();
                                COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager reached beyond minimum range (code 0x3).", detail.str());
                                done = true;
                                break;
                            }
                            else { 
                                if (data > max_bit_shift) {
                                    std::ostringstream detail;
                                    detail << "Unable to set the Tx shift value for slot: " << TxRxPipeAlignDataArr[ii].TxRxRes.getSlotId()
                                           << ", channel: " << (*iter).getInstrRelativeId();
                                    COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager reached maximum range (code 0x2).", detail.str());
                                    done = true;
                                    break;
                                }
                                else {
                                    reg.write(PE_TX_BIT_SHIFT, (data << PE_TX_BIT_SHIFT_VAL_OFFSET));
                                    hwc.usDelay() |= reg.getTag(0).get();
                                }
                            }
                        }
                    }
                }
            }
            exec_counter++;
            hwc.usDelay().wait();
        }
    }
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxPipeAlignmentSearch took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::GetTxClkDlyOsAtCalTime
// ----------------------------------------------------------------------------------------------------------
// Get the TX_CLK_DIV_OS value from pipe phase calibration.  Interpolate it
// for the target frequency, scale it for the actual bit weight measured
// during calibration, and return it to the caller.  Do not program hardware
// at this time.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
//   freq    - cal values are chosen based on DUT data frequency (1/period)
//   caldata - reference to the cal data structure.
// Returns:
//   Clock vernier offset value, scaled to 1.22 psec LSB
// ----------------------------------------------------------------------------------------------------------
static int GetTxClkDlyOsAtCalTime(Core::HWContext &hwc, double freq, MP1::MP1BoardCalData const &calData)
{
    Core::Register &reg(hwc.getRegister());
    // Iterate over a single pin
    Core::RsrcItemIter rItr(hwc.getResource());
    reg.setResource(*rItr);  //Set reg to current resource
    int const chan = (*rItr).getInstrRelativeId();
    int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

    // Choose the two calibrated frequencies that bracket the desired test
    // frequency.
    int data1(0), data2(0);
    int freqIdx1=0, freqIdx2=0;
    double delta_x;
    calData.interpolate(freq, freqIdx1, freqIdx2, delta_x);

    if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0) {
        // The MP1BoardCalData class calls the element txPhaseAlign.  It is
        // called TX Clock Align pretty much everywhere else.
        data1 = (static_cast<int>(calData.timing.pipeStageAlign. txPhaseAlign.getElement()[freqIdx1][portNum].getD()));
        data2 = (static_cast<int>(calData.timing.pipeStageAlign. txPhaseAlign.getElement()[freqIdx2][portNum].getD()));
    }
    else if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10) {
        data1 = (static_cast<int>(calData.timing.pipeStageAlign.atxPhaseAlign.getElement()[freqIdx1][portNum].getD()));
        data2 = (static_cast<int>(calData.timing.pipeStageAlign.atxPhaseAlign.getElement()[freqIdx2][portNum].getD()));
    }
    else {
        // we don't handle channels other than 0 and 10 (per port)
        int const slot = (*rItr).getSlotId();
        std::ostringstream detail;
        detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
        COSMOS_THROW(Cosmos::OutOfBounds,
                     "ERROR:  Requested cal data for unexpected channel: ", detail.str());
    }

    // Interpolate between calibrated frequencies.
    int data = (rint((delta_x * (data2 - data1))) + data1);
    // Scale for actual LSB bit weight measured during calibration.
    double bitWeight=0.0;
    if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0)
        bitWeight = (static_cast<double>(calData.timing.clockVernier. tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
    else
        bitWeight = (static_cast<double>(calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));

    // Convert the TX_CLK_DIV_OS data from sequencer period to 1.22 psec ticks.
    // Then adjust for actual scaling of the clock divider.
    double floatData = 4 * (data * bitWeight / (mp_POW_LSB * 1.0e-12));
    if (floatData < 0) {
        int const slot = (*rItr).getSlotId();
        std::ostringstream detail;
        detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
        COSMOS_THROW(Cosmos::OutOfBounds,
                     "ERROR:  saved TX_CLK_DLY_OS value < 0: ", detail.str());
    }
    data = rint(floatData);

    return data;
}


// ----------------------------------------------------------------------------------------------------------
// Get the RX_CLK_DLY_OS value from pipe phase calibration (not
// frequency-dependent).  Do not program hardware at this time.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
//   caldata - reference to the cal data structure.
// Returns:
//   RX_CLK_DLY_OS from cal file, LSB = ~~ 1.22 psec
// ----------------------------------------------------------------------------------------------------------
static int GetRxClkDlyOsAtCalTime(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData)
{
    Core::Register &reg(hwc.getRegister());
    // Iterate over the one selected pin
    Core::RsrcItemIter rItr(hwc.getResource());
    reg.setResource(*rItr);  //Set reg to current resource
    int const chan = (*rItr).getInstrRelativeId();
    int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

    // There is only one RX_CLK_DLY_OS per PE.  Both channels 0 and 10 (port
    // relative) can use the same cal value.
    int data = 0;
    if (((chan % MAX_CHANNELS_PER_PORT_MP1) == 0) || ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10)) {
        data = (static_cast<int>(calData.timing.pipeStageAlign.txRxClkDlyOs.getElement()[portNum].getD()));
    }
    else {
        // we don't handle channels other than 0 and 10 (per port)
        int const slot = (*rItr).getSlotId();
        std::ostringstream detail;
        detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
        COSMOS_THROW(Cosmos::OutOfBounds,
                     "ERROR:  Unexpected channel requested: ", detail.str());
    }

    // Scale for actual LSB bit weight measured during calibration.
    double bitWeight=0.0;
    bitWeight = (static_cast<double>(calData.timing.clockVernier.rx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));

    // Convert the TX_CLK_DIV_OS data from sequencer period to 1.22 psec ticks.
    // Then adjust for actual scaling of the clock divider.
    double floatData = 4 * (data * bitWeight / (mp_POW_LSB * 1.0e-12));
    if (floatData < 0) {
        int const slot = (*rItr).getSlotId();
        std::ostringstream detail;
        detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
        COSMOS_THROW(Cosmos::OutOfBounds,
                     "ERROR:  saved RX_CLK_DLY_OS value < 0: ", detail.str());
    }
    data = rint(floatData);

    return data;
}


// ----------------------------------------------------------------------------------------------------------
// Get the current TX_CLK_DLY_OS from hardware, and adjust it for the
// calibrated bit-weight.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
// Returns:
//   TX_CLK_DLY_OS value, LSB = ~~ 1.22 psec
// ----------------------------------------------------------------------------------------------------------
static int GetTxClkDlyOs(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData)
{
    Core::Register &reg(hwc.getRegister());
    // Iterate over the one selected pin
    Core::RsrcItemIter rItr(hwc.getResource());
    reg.setResource(*rItr);  //Set reg to current resource
    int const chan = (*rItr).getInstrRelativeId();
    int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

    int data = (reg.read(TX_CLK_DLY_OS) & TX_CLK_DLY_OS_ACT) >> TX_CLK_DLY_OS_ACT_OFFSET;

    // Scale for actual LSB bit weight measured during calibration.
    double bitWeight=0.0;
    if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0)
        bitWeight = (static_cast<double>(calData.timing.clockVernier. tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
    else if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10)
        bitWeight = (static_cast<double>(calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
    else {
        // we don't handle channels other than 0 and 10 (per port)
        int const slot = (*rItr).getSlotId();
        std::ostringstream detail;
        detail << __PRETTY_FUNCTION__ << " slot " << slot << " chan " << chan;
        COSMOS_THROW(Cosmos::OutOfBounds,
                     "ERROR:  Unexpected channel requested: ", detail.str());
    }

    // Convert the TX_CLK_DIV_OS data from sequencer period to 1.22 psec.  Then
    // adjust for actual scaling of the clock divider.
    double floatData = 4 * (data * bitWeight / (mp_POW_LSB * 1.0e-12));
    data = rint(floatData);

    return data;
}


// ----------------------------------------------------------------------------------------------------------
// Get the current RX_CLK_DLY_OS from hardware, and adjust it for the
// calibrated bit-weight.
// Args:
//   hwc     - current testerbus hardware context:  this function expects only
//             a single pin (resource)
// Returns:
//   RX_CLK_DLY_OS value, LSB = ~~ 1.22 psec
// ----------------------------------------------------------------------------------------------------------
static int GetRxClkDlyOs(Core::HWContext &hwc, MP1::MP1BoardCalData const &calData)
{
    Core::Register &reg(hwc.getRegister());
    // Iterate over all selected pins for current board
    Core::RsrcItemIter rItr(hwc.getResource());
    reg.setResource(*rItr);  //Set reg to current resource
    int const chan = (*rItr).getInstrRelativeId();
    int const portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number

    // There is only one RX_CLK_DLY_OS per PE.  Both channels 0 and 10 (port
    // relative) can use the same cal value.
    int data = (reg.read(RX_CLK_DLY_OS) & RX_CLK_DLY_OS_ACT) >> RX_CLK_DLY_OS_ACT_OFFSET;

    // Scale for actual LSB bit weight measured during calibration.
    double bitWeight=0.0;
    bitWeight = (static_cast<double>(calData.timing.clockVernier.rx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));

    // Convert to 1.22 psec LSB scaling, as used in TX_T0_OFFSET_PE.  Then
    // adjust for actual scaling of the clock divider.
    double floatData = 4 * (data * bitWeight / (mp_POW_LSB * 1.0e-12));
    data = rint(floatData);

    return data;
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::RxPipeAlignmentSetTxT0Offset
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
RxPipeAlignmentSetTxT0Offset ()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of RxPipeAlignmentSetTxT0Offset\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Modeled after the diag routine: setTxT0OffsetPeForRxPipeAlign
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {

            MP1::MP1BoardCalData const &calData(MP1::MP1BoardCalData::reference(TxRxPipeAlignDataArr[ii].TxRxRes.getInstrInfo(), LTXC::Core::InstrCal::PREVIOUS_CALMODE));
            int uid = TxRxPipeAlignDataArr[ii].TxRxRes.currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            double period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
            double freq = 1/period;

            for (Core::RsrcItemIter rItr(TxRxPipeAlignDataArr[ii].TxRxRes); !rItr.atEnd(); ++rItr) {
                int chan = (*rItr).getInstrRelativeId();
                int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
                Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                TxRxPipeAlignDataArr[ii].rx_shift_flag[rItr.getIterId()] = 0;
                TxRxPipeAlignDataArr[ii].rx_clock_wrap[rItr.getIterId()] = 0;

                // The TX_CLK_DLY_OS setting at cal time is saved in the cal file as
                // txPhase and atxPhase.  RX_CLK_DLY_OS is the RX clock setting at cal
                // time, and is also saved in the cal file.  Subtract these two quantities
                // to determine the TX-to-RX clock relationship that existed at the time
                // of pipe stage calibration.  This value can be positive or negative.
                int txClkDlyOsAtCalTime = GetTxClkDlyOsAtCalTime(hwc, freq, calData);
                int rxClkDlyOsAtCalTime = GetRxClkDlyOsAtCalTime(hwc, calData);
                int ClockRelationshipAtPipeCal = txClkDlyOsAtCalTime - rxClkDlyOsAtCalTime;

                // Now determine the current TX-to-RX clock relationship.
                int txClkDlyOsAct = GetTxClkDlyOs(hwc, calData);
                int rxClkDlyOsAct = GetRxClkDlyOs(hwc, calData);
                // If the current RX clock setting is within TBD ticks (at 1.22 psec
                // each) of the current UI, then we treat it as an implied wrap of the
                // RX side of the timing engine:  implied in the sense that we must
                // treat it as a wrap, to keep in sync with the phaser math behavior.
                if (((period / ((mp_POW_LSB/4) * 1.0e-12)) - 15) < rxClkDlyOsAct) {
                    TxRxPipeAlignDataArr[ii].rx_clock_wrap[rItr.getIterId()] = 1;
                }

                int targetTxClkDly = rxClkDlyOsAct + ClockRelationshipAtPipeCal;
                int txAdjustment = (targetTxClkDly - txClkDlyOsAct) ;

                // Compensate for frequency walk, i.e. the change in TX to RX clock
                // relationship due to change of period.  937.5 is the interval between
                // min and max period (in psec).  FTW_LSB is the bit weight of
                // TX_T0_OFFSET_PE, and 0.4 is the measured constant describing the
                // frequency walk.
                if (txAdjustment < 0) {
                    // If result is negative, add 1 UI .
                    txAdjustment += period / ((mp_POW_LSB/4) * 1.0e-12);
                    TxRxPipeAlignDataArr[ii].rx_shift_flag[rItr.getIterId()] += 1;
                }

                // Re-scale the txAdjustment for the bit weight of TX_CLK_DIV_OS, and
                // then write the data to that register.  No need to save and restore
                // the value.
                double bitWeight=0.0;
                // Scale for actual LSB bit weight measured during calibration.
                if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 0)
                    bitWeight = (static_cast<double>(calData.timing.clockVernier. tx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
                else if ((chan % MAX_CHANNELS_PER_PORT_MP1) == 10)
                    bitWeight = (static_cast<double>(calData.timing.clockVernier.atx.getElement()[portNum].getD(MP1::CK_VERN_CAL_LSB)));
                else {
                    // we don't handle channels other than 0 and 10 (per port)
                    std::ostringstream detail;
                    detail << __PRETTY_FUNCTION__ << " slot: " << (*rItr).getSlotId() << ", chan: " << chan;
                    COSMOS_THROW(Cosmos::OutOfBounds,
                                 "ERROR:  Unexpected channel requested: ", detail.str());
                }
                bitWeight = ((mp_POW_LSB * 1.0e-12) / bitWeight);
                int data = rint(((txAdjustment/4.0) * bitWeight));
                data = (data & TX_CLK_DIV_OS_VAL) << TX_CLK_DIV_OS_VAL_OFFSET;
                reg.setResource(*rItr);
                reg.write(TX_CLK_DIV_OS, data);
            }
        }
    }
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sRxPipeAlignmentSetTxT0Offset took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::RxPipeAlignmentSetup
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
RxPipeAlignmentSetup()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of RxPipeAlignmentSetup\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    if (mp_pipe_align_debug == true) {
        printf ("PIPE_ALIGN_DEBUG:\n");
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            printf ("TxRxPipeAlignDataArr[%d].DumpCache(): \n", ii);
            TxRxPipeAlignDataArr[ii].DumpCache();
        }
    }
#endif

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes);

            reg.write(REPDEC_RATE, 1); // disable replication/decimation during TxRx pipe alignment
            reg.write(FCC_CSR, (FCC_CSR_ST_WE | FCC_CSR_IF_WE | FCC_CSR_TRIG_WE)); // disable potential user TRIG, SOC or IFC enable settings

            // Modeled after the diag routine: enableKapIosBank(hwc, true /*enable*/);
            reg.write(IOS_MAP_P, IOS_MAP_P_KAP_IOS_BANK_EN_WE | (1 << IOS_MAP_P_KAP_IOS_BANK_EN_OFFSET));    // enable the upper bank for KA IOSets

            // Modeled after the diag routine: LoadTxT0_OffsetPe(hwc, freq, MP1::clearCalData);
            reg.write(TX_T0_OFFSET_PE, 0);
        
            // Modeled after the diag routine LoadTxClkDivOs(hwc, freq, MP1::clearCalData);
            for (Core::RsrcItemIter rsrcItr(TxRxPipeAlignDataArr[ii].TxRxRes); !rsrcItr.atEnd(); ++rsrcItr) {
                reg.setResource(*rsrcItr);
                reg.write(TX_CLK_DIV_OS, 0);
            }
        }
    }

    RxPipeAlignmentSetTxT0Offset();

    // Modeled after SetupTxClkLoopback(hwc, true); 
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes);           // Using Res (vs. RxRes) to set the per pin paths for both Rx and Tx

            reg.write(PE_DRV_CTL, ( PE_DRV_CTL_DBG_MODE_WE | PE_DRV_CTL_DBG_MODE ));  // enable debug mode as the user may have the pin disconnected (which would inhibit writes to Data-Path-Control); also see 156316 and 158170
            // Modeled after the diag routine: SetupTxClkLoopback(hwc, true);
            reg.write(PE_CH_CMP_PATH_CTL, ( PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE      | PE_CH_CMP_PATH_CTL_SEL_DIAG_CK      |   // T_CK input
                                            PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE  | PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG  |   // Diag_CK input
                                            PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE                                            |   // CA_Dig_Diag input
                                            PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE                                             |   // CA_Diag input
                                            PE_CH_CMP_PATH_CTL_SEL_CA_WE                                                 |   // FD vern bypass
                                            PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE                                             |   // FEA vern bypass
                                            PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE                                             |   // real-time data path
                                            PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE   | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT   |   // Synch path
                                            PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE                                       |   // Latched CA
                                            PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE                                            )); // no toggle
        
            reg.write(PIN_STATE, (PIN_STATE_XOR_EN_WE | PIN_STATE_CMP_EN_WE | (1 << PIN_STATE_CMP_EN_OFFSET))); // enable pin fails
        }
    }

    // Set the Driver-Data and the Driver-Enable hold bits. This is to ensure that the training pattern is not exposed to the DUT
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].AllRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].AllRes);
            reg.write(PE_CH_DA_PATH_CTL, ( PE_CH_DA_PATH_CTL_HOLD_DATA_WE | PE_CH_DA_PATH_CTL_HOLD_DATA |
                                           PE_CH_DA_PATH_CTL_HOLD_EN_WE   | PE_CH_DA_PATH_CTL_HOLD_EN   ));
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sRxPipeAlignmentSetup took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::RxPipeAlignmentRestoreSetup
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
RxPipeAlignmentRestoreSetup()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of RxPipeAlignmentRestoreSetup\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes.getFirstResourceItem());

            // Modeled after the diag routine: setTxClockDivider(hwc, 1);
            unsigned int left_bank_data = (0 << LMK01000_CLKOUT_MUX_OFFSET) | (1 << LMK01000_CLKOUT_EN_OFFSET) | (2 << RATE_CLKDIV_ADR_OFFSET);
            reg.write(RATE_CLKDIV, left_bank_data); // note a write to CLKDIV_CTL_RATE_SYNC is not needed as doing so causes an interruption to the fpga clock which then looses pipe-align
            unsigned int right_bank_data = (0 << LMK01000_CLKOUT_MUX_OFFSET) | (1 << LMK01000_CLKOUT_EN_OFFSET) | (1 << RATE_CLKDIV_ADR_OFFSET);
            reg.write(RATE_CLKDIV, right_bank_data); // note a write to CLKDIV_CTL_RATE_SYNC is not needed as doing so causes an interruption to the fpga clock which then looses pipe-align
            hwc.usDelay() |= reg.getTag(2).get();
        }
    }
    hwc.usDelay().wait();

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            Core::HWContext::ResourcePusher pushit(hwc, TxRxPipeAlignDataArr[ii].TxRxRes);

            // Modeled after the diag routine: LoadTxClkDivOs(hwc, freq, MP1::restoreTxClkDivOs);
            MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(hwc.getResource().getInstrInfo(), LTXC::Core::InstrCal::PREVIOUS_CALMODE));
            calData.timing.clockDivOffset. tx.writeDataToHw(hwc);
            calData.timing.clockDivOffset.atx.writeDataToHw(hwc);

            // Modeled after the diag routine: AdjustFirstEdgeTiming(hwc, freq);
            // Correct for frequency-related creep of the first DUT pin edge, relative
            // to the pattern start event.
            // START_EDGE_CREEP_FACTOR is the amount by which the first DUT edge changes
            // as MP1 period changes, in nansosec.  For example, at period = 1.875 nsec,
            // the DUT edge is 0 (relative to pattern start).  At period = 0.9375 nsec,
            // the DUT edge will be 190 nsec later.

            int uid = TxRxPipeAlignDataArr[ii].TxRxRes.currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            double period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);

            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes.getFirstResourceItem());
            unsigned int startup = static_cast<unsigned>(static_cast<int>(calData.timing.deskewSlotOffset.getElement().getD()))
                & STARTUP_DLY_VAL;
            unsigned int driveCreepCal = static_cast<unsigned>(static_cast<int>(calData.timing.driveCreepFactor.getElement().getD()));
#if defined(MP_DO_PIPE_CREEP_DEBUG)
            printf("RsrcAllocManager::RxPipeAlignmentRestoreSetup --  drive creep factor = %d\n", creepCal);
#endif
            startup += (driveCreepCal * (MaxPeriod - period)) / (MarkerLSB);
            reg.write(STARTUP_DLY, startup);

            unsigned t0_offset = (static_cast<unsigned>(static_cast<int>(calData.timing.deskew.rxT0OffsetCm.getElement().getD())) & RX_T0_OFFSET_CM_VAL);

            int txCreepDiff = (driveCreepCal - mp_START_EDGE_CREEP_FACTOR);
            int rxCreep(mp_RX_CREEP_FACTOR - txCreepDiff);

            t0_offset += (rxCreep * (MaxPeriod - period)) / (MarkerLSB);

            reg.write(RX_T0_OFFSET_CM, t0_offset);
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sRxPipeAlignmentRestoreSetup took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxPipeAlignmentSetup
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxPipeAlignmentSetup()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxPipeAlignmentSetup\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif
    // Modeled after the diag routine: SetupTxDataLoopback
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes);

            //  Modeled after the diag routine: SetupTxDataLoopback(hwc, true);
            reg.write(PE_CH_CMP_PATH_CTL, ( PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE    | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG | 
                                            PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE                                     ));

            reg.write(PE_CH_DA_PATH_CTL,  ( PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE                                       |
                                            PE_CH_DA_PATH_CTL_SEL_FD_DA_WE                                        |
                                            PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE                                   |
                                            PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE                                     |
                                            PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE      | PE_CH_DA_PATH_CTL_SEL_PAT_DA   ));
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxPipeAlignmentSetup took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxPipeAlignmentSetTxT0Offset
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxPipeAlignmentSetTxT0Offset()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxPipeAlignmentSetTxT0Offset\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif
    // Modeled after the diag routine: LoadTxT0_OffsetPe
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            //  Modeled after the diag routine: LoadTxT0_OffsetPe(hwc, freq)
            double const TX_TO_OFFSET_LSB = (mp_POW_LSB/4) * 1.0e-12;
            MP1::MP1BoardCalData const &calData(MP1::MP1BoardCalData::reference(TxRxPipeAlignDataArr[ii].TxRxRes.getInstrInfo(), LTXC::Core::InstrCal::PREVIOUS_CALMODE));
            // Choose the two calibrated frequencies that bracket the desired test frequency.
            int uid = TxRxPipeAlignDataArr[ii].TxRxRes.currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            double period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);
            double freq = 1/period;
            int freqIdx1=0, freqIdx2=0;
            double delta_x;
            calData.interpolate(freq, freqIdx1, freqIdx2, delta_x);

            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes.getFirstResourceItem());
            int rxT0_OffsetVal_CM = (reg.read(RX_T0_OFFSET_CM) & RX_T0_OFFSET_CM_VAL) >> RX_T0_OFFSET_CM_VAL_OFFSET;
            int rxT0_OffsetVal_CM_cal = (static_cast<unsigned>(static_cast<int>(calData.timing.deskew.rxT0OffsetCm.getElement().getD())) & RX_T0_OFFSET_CM_VAL);
            unsigned int driveCreepCal = static_cast<unsigned>(static_cast<int>(calData.timing.driveCreepFactor.getElement().getD()));

            int txCreepDiff = (driveCreepCal - mp_START_EDGE_CREEP_FACTOR);
            int rxCreep(mp_RX_CREEP_FACTOR - txCreepDiff);

            rxT0_OffsetVal_CM_cal += ((rxCreep * (MaxPeriod - period)) / MarkerLSB);

#if defined(MP_DO_PIPE_CREEP_DEBUG)
            std::cout << "RsrcAllocManager::TxPipeAlignmentSetTxT0Offset found non-default drive creep cal of " << driveCreepCal << std::endl;
            std::cout << "RsrcAllocManager::TxPipeAlignmentSetTxT0Offset rxT0_OffsetVal_CM_cal = " << rxT0_OffsetVal_CM_cal << std::endl;
            std::cout << "    RX adjustment = " << ((mp_RX_CREEP_FACTOR * (MaxPeriod - period)) / MarkerLSB) << std::endl;
 #endif
            rxT0_OffsetVal_CM -= rxT0_OffsetVal_CM_cal;

#if defined(MP_DO_PIPE_CREEP_DEBUG)
            std::cout << "    FINAL rxT0_OffsetVal_CM_cal = " << rxT0_OffsetVal_CM_cal << std::endl;
            std::cout << "    FINAL RX_T0_OFFSET_CM = " << rxT0_OffsetVal_CM << std::endl;
#endif

            for (Core::RsrcItemIter rsrcItr(TxRxPipeAlignDataArr[ii].TxRxRes); !rsrcItr.atEnd(); ++rsrcItr) {
                reg.setResource(*rsrcItr);  //Set reg to current resource
                int chan = (*rsrcItr).getInstrRelativeId();
                int port_num = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
                TxRxPipeAlignDataArr[ii].one_ui_shift_flag[rsrcItr.getIterId()] = 0;

                int rxT0_OffsetVal = (reg.read(RX_T0_OFFSET_PE) & RX_T0_OFFSET_PE_VAL) >> RX_T0_OFFSET_PE_VAL_OFFSET;

                // Get the Data Align cal value from the cal data object.  Choose the two
                // calibrated frequencies that bracket the desired test frequency.
                int modChan = chan % MAX_CHANNELS_PER_PORT_MP1;
                int data1 = 0;
                int data2 = 0;
                if (modChan == 0) {
                    data1 = (calData.timing.pipeStageAlign.txDataAlign.getElement()[freqIdx1][port_num].getI() & TX_T0_OFFSET_PE_VAL);
                    data2 = (calData.timing.pipeStageAlign.txDataAlign.getElement()[freqIdx2][port_num].getI() & TX_T0_OFFSET_PE_VAL);
                }
                else if (modChan == 10) {
                    data1 = (calData.timing.pipeStageAlign.atxDataAlign.getElement()[freqIdx1][port_num].getI() & TX_T0_OFFSET_PE_VAL);
                    data2 = (calData.timing.pipeStageAlign.atxDataAlign.getElement()[freqIdx2][port_num].getI() & TX_T0_OFFSET_PE_VAL);
                }
                else {
                    // we don't handle channels other than 0 and 10 (per port)
                    std::ostringstream detail;
                    detail << __PRETTY_FUNCTION__ << " slot " << (*rsrcItr).getSlotId() << " chan " << chan;
                    COSMOS_THROW(Cosmos::OutOfBounds,
                                 "ERROR:  Requested cal data for unexpected channel: ", detail.str());
                }

                // Interpolate between calibrated frequencies.
                int data = (rint((delta_x * (data2 - data1))) + data1);
                // Add 40% UI delay at the target frequency.  This moves the clock from
                // the cal point (which is the edge of the transition region found) to
                // the approximate center of the region.
                data += ((1.0/freq) / (TX_TO_OFFSET_LSB)) * 0.4;

                if (data < 0) {
                    std::ostringstream detail;
                    detail << __PRETTY_FUNCTION__ << " slot " << (*rsrcItr).getSlotId() << " chan " << chan;
                    COSMOS_THROW(Cosmos::OutOfBounds,
                                 "ERROR:  Cal data interpolation failed: ", detail.str());
                }
                // If the RX Clock invert bit is set, add an additional 1/2 UI to the data
                // align cal value.
                unsigned const halfUiMode = (reg.read(PE_RX_PHASE_SHIFT) & PE_RX_PHASE_SHIFT_HALFUI) >> PE_RX_PHASE_SHIFT_HALFUI_OFFSET;
                if (halfUiMode) {
                    data += rint((0.5 * period) / (TX_TO_OFFSET_LSB));
                }

                unsigned txT0_OffsetPeVal = 0;
                txT0_OffsetPeVal += rxT0_OffsetVal;
                txT0_OffsetPeVal += rxT0_OffsetVal_CM;
                txT0_OffsetPeVal += data;

                // Adjust for the fixture cal values
                int tx_p2p_deskew_cal = 0;
                int rx_p2p_deskew_cal = 0;
                int drv_port_num = port_num * 2;
                if (modChan == 0) {
                    tx_p2p_deskew_cal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[drv_port_num].getD()));     // tx
                    rx_p2p_deskew_cal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.comparePort.getElement()[port_num].getD()));       // rx
                }
                else if (modChan == 10) {
                    tx_p2p_deskew_cal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[drv_port_num + 1].getD())); // atx
                    rx_p2p_deskew_cal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.comparePort.getElement()[port_num].getD()));       // rx
                }
                else {
                    // we don't handle channels other than 0 and 10 (per port)
                    std::ostringstream detail;
                    detail << __PRETTY_FUNCTION__ << " slot " << (*rsrcItr).getSlotId() << " chan " << chan;
                    COSMOS_THROW(Cosmos::OutOfBounds,
                                 "ERROR:  Requested cal data for unexpected channel: ", detail.str());
                }

                int tx_p2p_deskew_value = (reg.read(TX_PORT2PORT_DESKEW) & TX_PORT2PORT_DESKEW_VAL) >> TX_PORT2PORT_DESKEW_VAL_OFFSET;
                int rx_p2p_deskew_value = (reg.read(RX_PORT2PORT_DESKEW) & RX_PORT2PORT_DESKEW_VAL) >> RX_PORT2PORT_DESKEW_VAL_OFFSET;
                int fix_cal_adjust = ((tx_p2p_deskew_cal - tx_p2p_deskew_value) + (rx_p2p_deskew_value - rx_p2p_deskew_cal));
                txT0_OffsetPeVal += fix_cal_adjust;

                // If the sum exceeds the range of TX_T0_OFFSET_PE, reduce the value by
                // multiples of 1 UI, until it is within range, and save a count for later
                // compensation.
                unsigned int TX_T0_OFFSET_PE_MAXVAL = 8191;   // 10 nsec - 1 lsb
                unsigned int one_ui = rint(period / ((mp_POW_LSB/4) * 1.0e-12));
                if (Core::TesterBusIf().isSimMode())
                    txT0_OffsetPeVal = 0;
                while (txT0_OffsetPeVal > TX_T0_OFFSET_PE_MAXVAL) {
                    txT0_OffsetPeVal -= one_ui;
                    TxRxPipeAlignDataArr[ii].one_ui_shift_flag[rsrcItr.getIterId()] += 1;
                }
                reg.write(TX_T0_OFFSET_PE, txT0_OffsetPeVal);
            }
        }
    }
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxPipeAlignmentSetTxT0Offset took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxRxInitialize
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxRxInitialize(const Core::Resource &res, bool &newPort)
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxRxInitialize\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif

    newPort = false;
    if (!TxRxResources.fullyContains(res)) {
        TxRxResources += res;

	// Create custom resources. The routine starts with the resources from MoonAlignData. If a particular
	// port is used (regardless of what pin), appropriate resources are added to the TxRxPipeAlignDataArr
	// structure. 
        // If a data pin is used - Pin 0 of that port is added to TxRxRes
        // If a clock pin is used - Pin 10 (Clock Positive) of that port is added to TxRxRes
	// TxRxPipeAlignDataArr[<>].TxRxRes - will contain the TxRx pin 0 and/or pin 10 resources for all used ports
	// TxRxPipeAlignDataArr[<>].AllRes  - will contain the combination of TxRxRes and the user resources

	int seg_index = 0;
	for (Core::SegmentRsrcIter seg_iter(res); !seg_iter.atEnd(); ++seg_iter)
	    seg_index++;
	TxRxPipeAlignDataArr.resize(seg_index);

	seg_index = 0;
	Core::ResourceManager &rsrc_mgr(Core::ResourceManager::Reference());
	Core::Resource allClocksRsrcs("MP1_CLOCK");

	int board_id = uidToIndex.size();
	for (Core::SegmentRsrcIter seg_iter(res); !seg_iter.atEnd(); ++seg_iter) { 
	    int uid = (*seg_iter).currRegisterBus() -> getUid();
	    if (uidToIndex.find(uid) == uidToIndex.end()) {
		uidToIndex.insert (std::pair<int, int> (uid, board_id));
		board_id++;
	    }


            // MoonAlignment and PipeAlignment are performed if the period switches, or if a new
            // port is used. This code uses either Pin 0 or Pin 10 (or both) of whichever port is
            // being used. Any time a new port is introduced, Pin 0 or Pin 10 of that new port is
            // added. Hence, the set of resources on a board grows each time a test runs. If any
            // ports are unused, its pins will not be set up.

	    for (PortRsrcIter port_iter(*seg_iter); !port_iter.atEnd(); ++port_iter) {
                if ((OperMode == Mode1066Mbit) && (port_iter.getInstrRelativeId() >= 4))     // filter out ports that are not in use when operating in 1066Mb mode
                    continue;

		int rsrc_id(port_iter.getIterId());
		Core::Resource clockRsrcs(*port_iter);
		clockRsrcs &= allClocksRsrcs;
		if (clockRsrcs.any()) {
		    Core::ResourceItem &pin_10_rsrc(rsrc_mgr.getResourceItem(rsrc_id + 10));
		    TxRxPipeAlignDataArr[uidToIndex[uid]].TxRxRes += pin_10_rsrc;	
		}
		Core::Resource dataRsrcs(*port_iter);
		dataRsrcs -= allClocksRsrcs;
		if (dataRsrcs.any()) {
		    Core::ResourceItem &pin_0_rsrc(rsrc_mgr.getResourceItem(rsrc_id));
		    TxRxPipeAlignDataArr[uidToIndex[uid]].TxRxRes += pin_0_rsrc;
		}

 		if (std::find(UsedPorts.begin(), UsedPorts.end(), port_iter.getInstrRelativeId()) == UsedPorts.end()) {
 		    UsedPorts.push_back(port_iter.getInstrRelativeId());
 		    newPort = true;
 		}
	    }

	    TxRxPipeAlignDataArr[uidToIndex[uid]].AllRes += *seg_iter;
            TxRxPipeAlignDataArr[uidToIndex[uid]].AllRes += TxRxPipeAlignDataArr[uidToIndex[uid]].TxRxRes;
	    seg_index++;
	}
    }


#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxRxInitialize took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif

}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxRxPipeAlignment
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxRxPipeAlignment()
{

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("\n%sStart of TxRxPipeAlignment\n", GetIndent(indentCounter));
    Cosmos::CpuTickTime start_time;
    indentCounter++;
#endif

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    FILE *fp = fopen("mp_pipe_align.txt", "r");
    if (fp != NULL) {
        fclose(fp);
        mp_pipe_align_debug = true;
        mp_pipe_align_log_debug = true;
    }
    else {
        mp_pipe_align_debug = false;
        mp_pipe_align_log_debug = false;
    }
#endif

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    if (mp_pipe_align_debug == true) {
        printf ("PIPE_ALIGN_DEBUG:\n");
        UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
        printf ("Performing TxRxPipeAlignment. Active PatternSetup: \"%s\"\n", (const char *)setup.GetName());
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                reg.setResource(*iter);
                int rx_bit_shift_val = reg.read(PE_RX_BIT_SHIFT);
                int tx_bit_shift_val = reg.read(PE_TX_BIT_SHIFT);
                printf ("  Before TxRxPipeAlignment: Pin: %2d rx: 0x%08x tx: 0x%08x (segment index: %d)\n",
                        (*iter).getInstrRelativeId(), rx_bit_shift_val, tx_bit_shift_val, ii);
            }
            printf ("\n");
        }
    }
#endif

    std::ostringstream errMsg;
    bool status = true;
    bool restore = false;
    try {
        if ((RxPipeAlignPatPid == -1) || (TxPipeAlignPatPid == -1))
            TxRxPipeAlignLoadPattern();

        // RxPipeAlignment
        TxRxPipeAlignmentUserBackup();
        RxPipeAlignmentSetup();
        RxPipeAlignmentSearch(false);
        RxPipeAlignmentRestoreSetup();

        // TxPipeAlignment
        TxPipeAlignmentSetup();
	TxEstablishBaselinePhaseSettings(); 
        TxPipeAlignmentSetTxT0Offset();
        TxPipeAlignmentSearch();
        TxRxPipeAlignmentUserRestore();
    }
    catch (MP1FlatLineRecovery &e) {
        GlobalPhxDigital *global_phx = GlobalPhxDigital::instance();
        if (global_phx != NULL) {
            if (global_phx -> GetRetryCounter() < 1) {
                global_phx -> SetNeedsRetry(true);
                status = true;
                restore = true;
            }
            else {
                errMsg << e.what();
                status = false;
                restore = true;
            }
        }
    }
    catch (Cosmos::BaseException &e) {
        errMsg << e.what();
        status = false;
        restore = true;
    }
    catch (...) {
        status = false;
        restore = true;
    }
    Cosmos::BaseException::clearException(); // Re-enable thread cancelation.

    if (restore == true) {
        // an exception occured, restore the system
        RxPipeAlignmentRestoreSetup();
        TxRxPipeAlignmentUserRestore(true);
        GlobalPhxDigital::instance() -> SetDDSChangeFlag(); // inform the global driver that moon alignment is still needed
    }

    if (status == false) {
        // raise a user error for an internal system fault
        char buff[65535];
        UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
        sprintf (buff, "PatternSetup \"%s\": Unable to set the period for the %s instrument.\n%s\n",
                 (const char *)setup.GetName(), GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), errMsg.str().c_str());
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
    }
    
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    if (mp_pipe_align_debug == true) {
        printf ("PIPE_ALIGN_DEBUG:\n");
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                reg.setResource(*iter);
                int rx_bit_shift_val = reg.read(PE_RX_BIT_SHIFT);
                int tx_bit_shift_val = reg.read(PE_TX_BIT_SHIFT);
                printf ("  After  TxRxPipeAlignment: Pin: %2d rx: 0x%08x tx: 0x%08x (segment: %d)\n",
                        (*iter).getInstrRelativeId(), rx_bit_shift_val, tx_bit_shift_val, ii);
            }
            printf ("\n");
        }
    }
#endif

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxRxPipeAlignment took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxSearchPhaseDelay 
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxSearchPhaseDelay(Core::HWContext &hwc, std::map<int, TxSearchPhaseResult> &SearchResults)
{

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxSearchPhaseDelay\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif

    Core::Register &reg(hwc.getRegister());
    Core::Resource incomplete_rsrc (hwc.getResource());
    reg.setResource (incomplete_rsrc);

    reg.write(PE_TX_FRC_MODE, PE_TX_FRC_MODE_SEL); // Force drive data to be zero (ignore vector memory).
    reg.write(PE_TX_FRC, 0);

    bool rsrc_changed = false;
    for (int uiDelay = 0; uiDelay < 16; ++uiDelay) {
        if (rsrc_changed == true) {
            rsrc_changed = false;
            reg.setResource (incomplete_rsrc);
        }

        // Set the phaser delay.
        reg.write(PE_FIFO_DLY_TST, (PE_FIFO_DLY_TST_UI_SEL_WE | (uiDelay << PE_FIFO_DLY_TST_UI_SEL_OFFSET)));
        // Only about 100 nsec of delay is needed for the data to propagate
        // through the slip detect circuit, but 1 usec is the minimum delay
        // available with the tag mechanism.
        Core::HwStatus::TagPtr tag = reg.getTag(1);
        reg.waitForTag(tag);

        // Drive a rising edge into the slip detector.
        reg.write(PE_FIFO_DLY_TST, (PE_FIFO_DLY_TST_STRT_WE | PE_FIFO_DLY_TST_STRT));
        tag = reg.getTag(1);
        reg.waitForTag(tag);    // This will wait for each tag (i.e. each port) sequentially.

        std::map<int, unsigned int> pe_fifo_dly_tst_values;
        Core::DmaAccessBuffer dmabuff(hwc.getRegister());
        for (Core::RsrcItemIter iter(incomplete_rsrc); !iter.atEnd(); ++iter) {
            dmabuff.setResource(*iter);
            dmabuff.postRead(PE_FIFO_DLY_TST, pe_fifo_dly_tst_values[iter.getIterId()]);
        }
        dmabuff.doDma();
        dmabuff.clear();

        // Drive a falling edge into the slip detector used by the next itteration of the for-loop
	reg.setResource (incomplete_rsrc); 
        reg.write(PE_FIFO_DLY_TST, PE_FIFO_DLY_TST_STRT_WE);
        tag = reg.getTag(1);
        reg.waitForTag(tag);

        for (Core::RsrcItemIter iter1(incomplete_rsrc); !iter1.atEnd(); ++iter1) {
            int rise_fall_state = (pe_fifo_dly_tst_values[iter1.getIterId()] & (PE_FIFO_DLY_TST_EDGE_F | PE_FIFO_DLY_TST_EDGE_R)) >> PE_FIFO_DLY_TST_EDGE_R_OFFSET;
            
            if (rise_fall_state != 0) {
                if ((uiDelay == 0) || (rise_fall_state == 0x1)) {
		    if (uiDelay == 0) {
			reg.setResource (hwc.getResource());
			reg.write(PE_TX_FRC_MODE, 0); // restore drive data
			std::ostringstream detail;
			detail << "Slot: "      << iter1.getSlotId()
			       << ", channel: " << iter1.getInstrRelativeId() 
			       << ", state: "   << rise_fall_state;
			COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager initial state failed. ", detail.str());
		    }
		    if (rise_fall_state == 0x1) {
			reg.setResource (hwc.getResource());
			reg.write(PE_TX_FRC_MODE, 0); // restore drive data
			std::ostringstream detail;
			detail << "Slot: "      << iter1.getSlotId()
			       << ", channel: " << iter1.getInstrRelativeId()
			       << ", delay: "   << uiDelay;
			COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager illegal state detected. ", detail.str());
		    }
		}
                else {
		    if (SearchResults.find(iter1.getIterId()) == SearchResults.end()) {
			TxSearchPhaseResult result;
			result.ui_delay = uiDelay;
			result.rise_fall_state = rise_fall_state;
			result.phase_delay = -1;
			reg.setResource (*iter1);
			result.actual_phase_delay = (reg.read (PE_TX_PHASE) & PE_TX_PHASE_ACT) >> PE_TX_PHASE_ACT_OFFSET;
			SearchResults.insert (std::pair<int, TxSearchPhaseResult> (iter1.getIterId(), result));
			incomplete_rsrc -= *iter1;
			rsrc_changed = true;
		    }
		    else {
			SearchResults[iter1.getIterId()].ui_delay = uiDelay;
			SearchResults[iter1.getIterId()].rise_fall_state = rise_fall_state;
 			reg.setResource (*iter1);
			SearchResults[iter1.getIterId()].actual_phase_delay = (reg.read (PE_TX_PHASE) & PE_TX_PHASE_ACT) >> PE_TX_PHASE_ACT_OFFSET;
 			incomplete_rsrc -= *iter1;
 			rsrc_changed = true;
		    }
                }
            }
        }
    }

    if ((incomplete_rsrc.siteAny() == true) && (Core::TesterBusIf().isSimMode() == false)) {
        // One or more resources did not find a transition. Report an internal
        // error condition. Only the first resource will be reported.
	reg.setResource (hwc.getResource());
	reg.write(PE_TX_FRC_MODE, 0); // restore drive data
        const Core::ResourceItem &rsrc_item = incomplete_rsrc.getFirstResourceItem();
        std::ostringstream detail;
        detail << "Slot: " << rsrc_item.getSlotId()
               << ", channel: "  << rsrc_item.getInstrRelativeId();
        COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager state detection failed. ", detail.str());
    }

    reg.setResource (hwc.getResource());
    reg.write(PE_TX_FRC_MODE, 0); // Restore drive data to normal mode (i.e. use vector memory).

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    if (mp_pipe_align_debug == true) {
        fprintf (stdout, "TxSearchPhaseDelay results:\n");
        for (Core::RsrcItemIter iter(hwc.getResource()); !iter.atEnd(); ++iter)
	    fprintf (stdout, "  Resource: %d, ActualPhaser: %d, UIDelay: %d, PhaseDelay: %d, RiseFallState: %d\n",
		     iter.getIterId(), 
		     SearchResults[iter.getIterId()].actual_phase_delay,
		     SearchResults[iter.getIterId()].ui_delay,
		     SearchResults[iter.getIterId()].phase_delay,
		     SearchResults[iter.getIterId()].rise_fall_state);
    }
#endif

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxSearchPhaseDelay took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxEstablishBaselinePhaseSettings is used to correct a 4UI offset realized in FW anytime
// the TX timing registers are changed. This routine reads the hardware to estables a baseline that is used
// later by TxCorrect4UISlip
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxEstablishBaselinePhaseSettings()
{

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxEstablishBaselinePhaseSettings\n", GetIndent(indentCounter));
    indentCounter++;
    Cosmos::CpuTickTime start_time;
#endif

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    if (mp_pipe_align_debug == true)
        printf ("TxEstablishBaselinePhaseSettings:\n");
#endif

    // Modeled after the diag routine: findInitialSlipState (was: searchForUiSlip)
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {

            int uid = TxRxPipeAlignDataArr[ii].TxRxRes.currRegisterBus() -> getUid();
            PerBoardPeriodInfo &board_rec = LastBoardPeriod[uid];
            double period = MinPeriod + ((board_rec.SequencerPeriod * (MaxPeriod - MinPeriod)) / 192.0);

            std::map<int, TxSearchPhaseResult> PrevSearchResults;
            std::map<int, TxSearchPhaseResult> SearchResults;

	    Core::Resource incomplete_rsrc (TxRxPipeAlignDataArr[ii].TxRxRes);

            for (int phase_delay=0; phase_delay<32; ++phase_delay) {

		Core::HWContext::ResourcePusher pushit(hwc, incomplete_rsrc);
		reg.setResource (incomplete_rsrc);

                // Write the new programmable delay value to hdw.
                reg.write(PE_FIFO_DLY_TST, PE_FIFO_DLY_TST_PHASE_WE | ((phase_delay << PE_FIFO_DLY_TST_PHASE_OFFSET) & PE_FIFO_DLY_TST_PHASE));
		Core::HwStatus::TagPtr tag = reg.getTag(1);
		reg.waitForTag(tag);

                TxSearchPhaseDelay(hwc, SearchResults);

                if (phase_delay == 0) {
                    PrevSearchResults = SearchResults;
		}
                else {
                    for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                        if ((SearchResults[iter.getIterId()].phase_delay == -1) && (SearchResults[iter.getIterId()].rise_fall_state != PrevSearchResults[iter.getIterId()].rise_fall_state)) {
                            SearchResults[iter.getIterId()].phase_delay = phase_delay;
			    incomplete_rsrc -= *iter;
			}
		    }
		}
		if (incomplete_rsrc.empty() == true)
		    break;
            }

            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                double phaserValueAtStateChange = SearchResults[iter.getIterId()].actual_phase_delay / 64.0;
                if (SearchResults[iter.getIterId()].phase_delay != -1) {
                    // A state change was seen during the delay element search. Increment
                    // (or decrement, to stay within the range of PE_FIFO_DLY_TST_PHASE) the
                    // delay value by 4 ticks (320 psec) to avoid the metastable point, and
                    // then repeat the UI slip search.

                    // Calculate how far the phaser is away from start of the UI, and from
                    // the end.
                    double phaserOffsetFromStart  = phaserValueAtStateChange * period;
                    double phaserOffsetFromEnd    = (period - phaserOffsetFromStart);
                    phaserOffsetFromStart /= mp_PhaseDelayLSB;
                    phaserOffsetFromEnd   /= mp_PhaseDelayLSB;

                    if ((SearchResults[iter.getIterId()].phase_delay - phaserOffsetFromEnd) >= 5) {
                        // Convert to 80 psec ticks (the nominal LSB weight of the
                        // programmable delay element), and add 4 ticks (320 psec).
                        phaserOffsetFromEnd += 5.0;
                        SearchResults[iter.getIterId()].phase_delay -= rint(phaserOffsetFromEnd);
                    }
                    else if ((SearchResults[iter.getIterId()].phase_delay + phaserOffsetFromStart) <= 26) {
                        // Convert to 80 psec ticks (the nominal LSB weight of the
                        // programmable delay element), and add 4 ticks (320 psec).
                        phaserOffsetFromStart += 5.0;
                        SearchResults[iter.getIterId()].phase_delay += rint(phaserOffsetFromStart);
                    }
                    else {
                        int lowError  = ((SearchResults[iter.getIterId()].phase_delay - phaserOffsetFromEnd));
                        int highError = 31 - ((SearchResults[iter.getIterId()].phase_delay + phaserOffsetFromStart));
                        if (abs(lowError) > abs(highError))
                            SearchResults[iter.getIterId()].phase_delay = 31;
                        else
                            SearchResults[iter.getIterId()].phase_delay = 0;
                    }
                }
                else {
                    // No state change was seen during the phase-delay (iDelay) search. Calculate the
                    // fraction of a UI by which the phaser is offset from zero.
                    // This places the delay element away from the metastable point, for
                    // now, and also in case PE_TX_BIT_SHIFT is adjusted later.
                    SearchResults[iter.getIterId()].phase_delay = ((phaserValueAtStateChange) * 31);
                }
            }

            
            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                reg.setResource(*iter);
                // Set the programmable phase-delay and search for the rise/fall transition one more time
                reg.write(PE_FIFO_DLY_TST, PE_FIFO_DLY_TST_PHASE_WE | ((SearchResults[iter.getIterId()].phase_delay << PE_FIFO_DLY_TST_PHASE_OFFSET) & PE_FIFO_DLY_TST_PHASE));
                hwc.usDelay() |= reg.getTag(0).get(); 
            }
	    hwc.usDelay().wait();

	    Core::HWContext::ResourcePusher pushit(hwc, TxRxPipeAlignDataArr[ii].TxRxRes);
            TxSearchPhaseDelay(hwc, SearchResults);

            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
                TxRxPipeAlignDataArr[ii].tx_4ui_state_vals[iter.getIterId()] = SearchResults[iter.getIterId()].rise_fall_state;
                TxRxPipeAlignDataArr[ii].tx_4ui_delay_vals[iter.getIterId()] = SearchResults[iter.getIterId()].ui_delay;
                TxRxPipeAlignDataArr[ii].tx_4ui_phase_vals[iter.getIterId()] = SearchResults[iter.getIterId()].actual_phase_delay;
            }
        }
    }

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxEstablishBaselinePhaseSettings took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif

}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::TxCorrect4UISlip is used to correct a 4UI offset realized in FW anytime the TX timing
// registers are changed.
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
TxCorrect4UISlip(bool stand_alone)
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of TxCorrect4UISlip\n", GetIndent(indentCounter));
    Cosmos::CpuTickTime start_time;
    indentCounter++;
#endif

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    if (mp_pipe_align_debug == true)
        printf ("TxCorrect4UISlip (stand_alone = %s):\n", stand_alone == true ? "TRUE" : "FALSE");
#endif

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    if (stand_alone == true) {
        // Unable to perform UI corrections during keep-alive as it will disturb the user pattern
        MP_PatSeqHwAccess seqAccess;
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
                reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes);
                if (seqAccess.isSeqInKeepAlive(reg) == true)
                    return;
            }
        }

        // Backup the hold state
        Core::DmaAccessBuffer dmabuff(hwc.getRegister());
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].AllRes); !iter.atEnd(); ++iter) {
                dmabuff.setResource(*iter);
                dmabuff.postRead(PE_CH_DA_PATH_CTL, TxRxPipeAlignDataArr[ii].pe_ch_da_path_ctl_vals[iter.getIterId()]);
            }
            dmabuff.doDma();
            dmabuff.clear();
        }
    }

    // Modeled after the diag routine: checkUiSlip
    bool InSim = (Core::TesterBusIf().isSimMode()) ? true : false;
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (stand_alone == true) {
            // Establish the hold mode
            if (TxRxPipeAlignDataArr[ii].AllRes.siteAny()) {
                reg.setResource(TxRxPipeAlignDataArr[ii].AllRes);
                reg.write(PE_CH_DA_PATH_CTL, ( PE_CH_DA_PATH_CTL_HOLD_DATA_WE | PE_CH_DA_PATH_CTL_HOLD_DATA |
                                               PE_CH_DA_PATH_CTL_HOLD_EN_WE   | PE_CH_DA_PATH_CTL_HOLD_EN   ));
                hwc.usDelay() |= reg.getTag(0).get(); 
            }
        }

	std::map<int, TxSearchPhaseResult> SearchResults;

	Core::HWContext::ResourcePusher pushit (hwc, TxRxPipeAlignDataArr[ii].TxRxRes);
        TxSearchPhaseDelay(hwc, SearchResults);
	
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
            // Compare the current phaser state with the baseline state and take action accordingly.
            int ph = 0;
            int delta = SearchResults[iter.getIterId()].actual_phase_delay - TxRxPipeAlignDataArr[ii].tx_4ui_phase_vals[iter.getIterId()];
            if (delta > 0)
                ph = 1;
            if (delta < 0)
                ph = -1;

            std::tuple<int,int,int,int> key1 = std::make_tuple(static_cast<int>(SearchResults[iter.getIterId()].ui_delay-TxRxPipeAlignDataArr[ii].tx_4ui_delay_vals[iter.getIterId()]),
                                                               static_cast<int>(TxRxPipeAlignDataArr[ii].tx_4ui_state_vals[iter.getIterId()]),
                                                               static_cast<int>(SearchResults[iter.getIterId()].rise_fall_state), ph);
            int action = 0;
            if (Tx4UIAdjustMap.find(key1) != Tx4UIAdjustMap.end()) {
                action = Tx4UIAdjustMap[key1];
            }
            else {
                if (InSim == false) {
                    std::ostringstream detail;
                    detail << " Slot: "            << (*iter).getSlotId()
                           << ", channel: "        << (*iter).getInstrRelativeId()
                           << " (d:"  << TxRxPipeAlignDataArr[ii].tx_4ui_delay_vals[iter.getIterId()]
                           << ", s:"  << TxRxPipeAlignDataArr[ii].tx_4ui_state_vals[iter.getIterId()]
                           << ", p:"  << TxRxPipeAlignDataArr[ii].tx_4ui_phase_vals[iter.getIterId()]
                           << ", nd:" << SearchResults[iter.getIterId()].ui_delay
                           << ", ns:" << SearchResults[iter.getIterId()].rise_fall_state
                           << ", np:" << SearchResults[iter.getIterId()].actual_phase_delay << ").";

                    COSMOS_THROW(Cosmos::RuntimeError, "Internal error: RsrcAllocManager unable to find state change. ", detail.str());
                }
            }

            if (action != 0) {
                // Adjust the bit shift only if the required adjustment from the map
                // lookup is non-zero.  The adjustment is done on a per-phaser basis.
                reg.setResource(*iter);
                int tx_bit_shift_val = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
                int new_tx_bit_shift_val = tx_bit_shift_val + action;
                if (new_tx_bit_shift_val < 0)
                    new_tx_bit_shift_val = 0;
                reg.write(PE_TX_BIT_SHIFT, ((new_tx_bit_shift_val & PE_TX_BIT_SHIFT_VAL) << PE_RX_BIT_SHIFT_VAL_OFFSET)); // Help - what if this exceeds the range of tx-bit-shift
                hwc.usDelay() |= reg.getTag(0).get();

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                if (mp_pipe_align_debug == true) {
                    printf ("TxCorrect4UISlip slot: %2d, chan: %2d, action: %d, tx_bit_shift_val old: 0x%08x, new: 0x%08x, delay: %d, baseline state: %d, current state: %d, phase: %d\n",
                            (*iter).getSlotId(), (*iter).getInstrRelativeId(), action, tx_bit_shift_val, new_tx_bit_shift_val,
                            SearchResults[iter.getIterId()].ui_delay-TxRxPipeAlignDataArr[ii].tx_4ui_delay_vals[iter.getIterId()],
                            TxRxPipeAlignDataArr[ii].tx_4ui_state_vals[iter.getIterId()],
                            SearchResults[iter.getIterId()].rise_fall_state, 
                            ph);
                }
#endif
            }
            // Update the baseline
            TxRxPipeAlignDataArr[ii].tx_4ui_state_vals[iter.getIterId()] = SearchResults[iter.getIterId()].rise_fall_state;
            TxRxPipeAlignDataArr[ii].tx_4ui_delay_vals[iter.getIterId()] = SearchResults[iter.getIterId()].ui_delay;
            TxRxPipeAlignDataArr[ii].tx_4ui_phase_vals[iter.getIterId()] = SearchResults[iter.getIterId()].actual_phase_delay;
        }
        hwc.usDelay().wait();
    }

    if (stand_alone == true) {
        // Restore the hold state
        for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
            for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].AllRes); !iter.atEnd(); ++iter) {
                reg.setResource(*iter);
                // only restore the hold as the data-path itself did not change
                reg.write(PE_CH_DA_PATH_CTL,  (TxRxPipeAlignDataArr[ii].pe_ch_da_path_ctl_vals[iter.getIterId()] | PE_CH_DA_PATH_CTL_HOLD_DATA_WE | PE_CH_DA_PATH_CTL_HOLD_EN_WE)); 
                hwc.usDelay() |= reg.getTag(0).get();
            }
        }
        hwc.usDelay().wait();
    }

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sTxCorrect4UISlip took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif

}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::RxCorrect2UISlip is used to correct a 2UI offset realized in FW anytime the RX timing
// registers are changed.
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
RxCorrect2UISlip()
{
#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    printf("%sStart of RxCorrect2UISlip\n", GetIndent(indentCounter));
    Cosmos::CpuTickTime start_time;
    indentCounter++;
#endif

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    if (mp_pipe_align_debug == true)
        printf ("RxCorrect2UISlip:\n");
#endif

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    // Unable to perform UI corrections during keep-alive as it will disturb the user pattern
    MP_PatSeqHwAccess seqAccess;
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes);
            if (seqAccess.isSeqInKeepAlive(reg) == true)
                return;
        }
    }

    TxRxPipeAlignmentUserBackup();

    // -------------------------------------
    // Setup for TxPipeAlignment begins here
    // -------------------------------------

    // Set the Driver-Data and the Driver-Enable hold bits
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].AllRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].AllRes);
            reg.write(PE_CH_DA_PATH_CTL, ( PE_CH_DA_PATH_CTL_HOLD_DATA_WE      | PE_CH_DA_PATH_CTL_HOLD_DATA  |
                                           PE_CH_DA_PATH_CTL_HOLD_EN_WE        | PE_CH_DA_PATH_CTL_HOLD_EN    ));
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].TxRxRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].TxRxRes);
            reg.write(IOS_MAP_P, IOS_MAP_P_KAP_IOS_BANK_EN_WE | (1 << IOS_MAP_P_KAP_IOS_BANK_EN_OFFSET));    // enable the upper bank for KA IOSets
            reg.write(REPDEC_RATE, 1);
            reg.write(CSC_DATA_PTR, 0);
            reg.write(FCC_CSR, (FCC_CSR_ST_WE | FCC_CSR_IF_WE | FCC_CSR_TRIG_WE)); // disable potential user TRIG, SOC or IFC enable settings 
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
            if (mp_pipe_align_log_debug == true) {
                reg.write(CGEN_DATA_LEN,       TxRxPipeAlignDataArr[ii].cgen_data_len_val);
                reg.write(CGEN_INPUT_FILT_CSR, (TxRxPipeAlignDataArr[ii].cgen_input_filt_csr_val | CGEN_INPUT_FILT_CSR_QUAL_WE | CGEN_INPUT_FILT_CSR_ARM_TRIG_WE));
            }
#endif
            reg.write(PE_DRV_CTL, ( PE_DRV_CTL_DBG_MODE_WE | PE_DRV_CTL_DBG_MODE ));  // enable debug mode as the user may have the pin disconnected (which would inhibit writes to Data-Path-Control); also see 156316 and 158170
        
            reg.write(PE_CH_CMP_PATH_CTL, ( PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE                                          |   // loopback data source
                                            PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE                                           |   // CA_Diag input
                                            PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE      | PE_CH_CMP_PATH_CTL_SEL_CA_DIAG    |   // loopback data src
                                            PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE   | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT |   // Synch path
                                            PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE                                     |   // Latched CA
                                            PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE                                          |   // no toggle
                                            PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE                                           |   // FEA vern bypass
                                            PE_CH_CMP_PATH_CTL_SEL_CA_WE                                               )); // FD vern bypass

            reg.write(PE_CH_DA_PATH_CTL, ( PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE                                    |
                                           PE_CH_DA_PATH_CTL_SEL_FD_DA_WE                                     |
                                           PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE                                  |
                                           PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE     | PE_CH_DA_PATH_CTL_SEL_PAT_DA ));

            reg.write(PIN_STATE, (PIN_STATE_XOR_EN_WE | PIN_STATE_CMP_EN_WE | (1 << PIN_STATE_CMP_EN_OFFSET))); // enable pin fails
        }
    }

    // Set the Driver-Data and the Driver-Enable hold bits
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        if (TxRxPipeAlignDataArr[ii].AllRes.siteAny()) {
            reg.setResource(TxRxPipeAlignDataArr[ii].AllRes);
            reg.write(PE_CH_DA_PATH_CTL, ( PE_CH_DA_PATH_CTL_HOLD_DATA_WE      | PE_CH_DA_PATH_CTL_HOLD_DATA  |
                                           PE_CH_DA_PATH_CTL_HOLD_EN_WE        | PE_CH_DA_PATH_CTL_HOLD_EN    ));
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

    // -------------------------------------
    // Setup for TxPipeAlignment ends here
    // -------------------------------------

    TxPipeAlignmentSetTxT0Offset(); // call the TxPipeAlignmentSetTxT0Offset (vs. RxPipeAlignmentSetTxT0Offset) according to DCV
    TxCorrect4UISlip(false);

    // If it was necessary to reduce TX_T0_OFFSET_PE by 1 or more UI, increase
    // the value now in PE_TX_BIT_SHIFT by that number of UI.
    std::map<unsigned, unsigned> pe_tx_bit_shift_vals;
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
            reg.setResource(*iter);
            pe_tx_bit_shift_vals[iter.getIterId()] = (reg.read(PE_TX_BIT_SHIFT) & PE_TX_BIT_SHIFT_VAL) >> PE_TX_BIT_SHIFT_VAL_OFFSET;
            if (TxRxPipeAlignDataArr[ii].one_ui_shift_flag[iter.getIterId()] != 0) {
#if defined(MP_DO_PIPE_ALIGN_DEBUG)
                std::cout << "RxCorrsect2UISlip: modifying TX bit shift" << std::endl;
#endif
                unsigned int data = pe_tx_bit_shift_vals[iter.getIterId()] + TxRxPipeAlignDataArr[ii].one_ui_shift_flag[iter.getIterId()];
                reg.write(PE_TX_BIT_SHIFT, (data << PE_TX_BIT_SHIFT_VAL_OFFSET));
                hwc.usDelay() |= reg.getTag(0).get();
            }
        }
    }
    hwc.usDelay().wait();

    // Run TX bit shift, stepping PE_RX_BIT_SHIFT 4 less than its starting value, to 
    // 4 more than its starting value.  Stop when the pin fail count == 0.
    RxPipeAlignmentSearch(true);

    // Restore the PE_TX_BIT_SHIFT
    for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
        for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].TxRxRes); !iter.atEnd(); ++iter) {
            reg.setResource(*iter);
            reg.write(PE_TX_BIT_SHIFT, (pe_tx_bit_shift_vals[iter.getIterId()] << PE_TX_BIT_SHIFT_VAL_OFFSET));
            hwc.usDelay() |= reg.getTag(0).get();
        }
    }
    hwc.usDelay().wait();

    TxRxPipeAlignmentUserRestore();

#if defined (MP_SHOW_PIPE_ALIGN_TIME)
    indentCounter--;
    double total_time(Cosmos::CpuTickTime().time(start_time));
    printf("%sRxCorrect2UISlip took %fms\n", GetIndent(indentCounter), total_time * 1e3);
#endif
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::SetTxMarkerChangeFlag
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
SetTxMarkerChangeFlag()
{
    TxMarkerChangeFlag = true;
}


// ----------------------------------------------------------------------------------------------------------
// RsrcAllocManager::SetRxMarkerChangeFlag
// ----------------------------------------------------------------------------------------------------------
void RsrcAllocManager::
SetRxMarkerChangeFlag()
{
    RxMarkerChangeFlag = true;
}


// -----------------------------------------------------------------------------
// RsrcAllocManager::CorrectUISlip
// -----------------------------------------------------------------------------
void RsrcAllocManager::
CorrectUISlip()
{

#if defined(MP_DO_PIPE_ALIGN_DEBUG)
    FILE *fp = fopen("mp_pipe_align.txt", "r");
    if (fp != NULL) {
        fclose(fp);
        mp_pipe_align_debug = true;
        mp_pipe_align_log_debug = true;
        printf ("CorrectUISlip:\n");
    }
    else {
        mp_pipe_align_debug = false;
        mp_pipe_align_log_debug = false;
    }
#endif

    if ((RxMarkerChangeFlag == true) || (TxMarkerChangeFlag == true)) {

        std::ostringstream errMsg;
        bool status = true;
        bool restore = false;
        try {
            if (RxMarkerChangeFlag == true) {
                RxCorrect2UISlip();
                RxMarkerChangeFlag = false;
                TxMarkerChangeFlag = false; // RxCorrect2UISlip corrects Rx and Tx UI slips; hence clear the Tx flag
            }
            if (TxMarkerChangeFlag == true) {
                TxCorrect4UISlip();
                TxMarkerChangeFlag = false;
            }
        }
        catch(Cosmos::BaseException &e) {
            errMsg << e.what();
            status = false;
            restore = true;
        }
        catch (...) {
            status = false;
            restore = true;
        }
        if (restore == true) {
            if (RxMarkerChangeFlag == true) {
                TxRxPipeAlignmentUserRestore(true);
            }
            else if (TxMarkerChangeFlag == true) {
                // Restore the hold state
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                Core::Register &reg(hwc.getRegister());
                for (int ii = 0; ii < TxRxPipeAlignDataArr.size(); ii++) {
                    for (Core::RsrcItemIter iter(TxRxPipeAlignDataArr[ii].AllRes); !iter.atEnd(); ++iter) {
                        reg.setResource(*iter);
                        reg.write(PE_CH_DA_PATH_CTL,  (TxRxPipeAlignDataArr[ii].pe_ch_da_path_ctl_vals[iter.getIterId()] | PE_CH_DA_PATH_CTL_restore_we)); 
                        hwc.usDelay() |= reg.getTag(0).get();
                    }
                }
                hwc.usDelay().wait();
            }
        }

        if (status == false) {
            // raise a user error for an internal system fault
            char buff[65535];
            UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
            sprintf (buff, "PatternSetup \"%s\": Unable to modify the marker value for the %s instrument.\n%s\n",
                     (const char *)setup.GetName(), GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), errMsg.str().c_str());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
        }
    }
}


// -----------------------------------------------------------------------------
// RsrcAllocManager::DoAlignment
// -----------------------------------------------------------------------------
int RsrcAllocManager::
DoAlignment(int stage, int moon_period)
{
    switch(stage) {
        case UTL_MOON_COLLECT_PER:
            return ((CurrentMoonPeriod >= MPMinMoonPeriod) && (CurrentMoonPeriod <= MPMaxMoonPeriod)) ? CurrentMoonPeriod : -1;
        case UTL_MOON_PRE_MSYNC:
            SetupCoarseAlign(moon_period, MoonAlignDataArr);
            break;
        case UTL_MOON_POST_MSYNC:
            FinishCoarseAlign(MoonAlignDataArr);
            FineAlign(moon_period, MoonAlignDataArr);
            CleanupAlign(MoonAlignDataArr);
            break;
        case UTL_MOON_PIPE_ALIGN:
            TxRxPipeAlignment();
            break;
        case UTL_MOON_MARKER_UPDATE:
            CorrectUISlip();
            break;
    }
    return 0;
}
