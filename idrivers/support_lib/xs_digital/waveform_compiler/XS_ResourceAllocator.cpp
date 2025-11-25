// ***************************************************************************** 
// XS_ResourceAllocator.cpp
// The X-Series Each XS::ResAllocator represents a unique UTLPatternNamespaceSupport
// instance. Each ResAllocator supports one to n XS::WFCompiler classes which represent
// each individual PatternSetup object. The ResAllocator supplies allocation of attributes
// that must be shared by Patterns that are associated to the same Namespace (needed to
// prevent Pattern reload during run-time execution). For the X-Series the information common
// to the Patterns is Period (Global Timeset), Pattern Data (Local Timeset), and grouping
// of pins that are programmed with the same input (very common on busses).
// Each XS::ResAllocator is composed of an array of XS::ResAllocatorSlice instances, one
// per UTLDigitalSlice (MTD support). Each XS::ResAllocatorSlice is composed of the following
// classes:
// 	RA_PeriodMap - Single instance per ResAllocatorSlice. Used to resolve Period TSA (Timeset Address).
// 	RA_CCellInfo - One per DUT pin, contains inputs from WFCompilers and output to Pattern systems.
// 	RA_HWLTSMap - One per DUT pin, contains LTS resolve for DIG 16 mode (DIGHW).
// 	RA_HDLTSMap - One per DUT pin, contains LTS resolve for DIG 32 mode (DIGHD).
// At this time there is no pin specific classes to support MSD 16 (MSDHW) and MSD 32 (MSDHD) because they 
// they have no per pin resolve requirements due to the way that the WFCompiler code is handled.

#include "XS_WFCompiler.h"
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include "XS_TimesetLookup.h"
#include "UTLDigitalSupport.h"
#include <stdexcept>
#include <algorithm>
#include "tester_struct.h"

using namespace XS;
using namespace UTL;
using namespace std;
using namespace LTXC;

static unsigned int UTL_NULL_ID = UTLBaseWrapper::InvalidID;

// ***************************************************************************** 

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

static const char *GetSliceStr(const UTLDigitalSlice &slice, const UTLPatternNamespaceSupport &ns)
{
    if (slice.GetDomainId() == 0)
        return "";
    char buff[1024];
    sprintf(buff, ", Domain %s, DataRatio %d", (const char *)ns.GetDomainName(slice), slice.GetDataRatio());
    static std::string ret;
    ret = buff;
    return ret.c_str();
}

const char *xs_GetUserDirectionName(int dir)
{
    switch(dir) {
        case UTLAliasMapSupport::UTL_AM_DIR_INPUT:	return "Input";
        case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:	return "Output";
        case UTLAliasMapSupport::UTL_AM_DIR_MASK:	return "Mask";
        case UTLAliasMapSupport::UTL_AM_DIR_BOTH:	return "Both";
        default:					return "???";
    }
}

// ***************************************************************************** 

const char *XS::GetWFCTypesName(WFCTypes type)
{
    switch(type) {
        case WFCT_MSDHW:	return "MSDHW";
        case WFCT_MSDHD:	return "MSDHD";
        case WFCT_DIGHW:	return "DIGHW";
        case WFCT_DIGHD:	return "DIGHD";
        default:		return "???";
    }
}

const char *XS::GetWFCHWModeName(WFCHWModes hwmode)
{
    switch(hwmode) {
        case MSD_HW:	return "MSD";
        case DIG_HW:	return "DIG";
        case EITHER_HW:	return "EITHER";
        case HFM4_HW:	return "evx4";
	case HFM8_HW:	return "evX8";
        default:	return "???";
    }
}

// This routine will be called once for each DIG type (DIGHW and DIGHD)
void xs_GetSpecificSites(int pin, std::set<int> &sites, bool is_hd = false)
{
    PinML pins = UTL_GetPinMLFromPgid(pin);
    if (pins.Valid()) {
        sites.clear();
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
        for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
            int tpin = (*it1).GetInstance();
            int base_slot = (tpin / PINS_PER_PE) & 0x1F;
            if (is_hd) {
                 if (ev_ts -> UserConfig.FXSlot32ModeChanMap[base_slot])
                    sites.insert((*it1).GetSite());
            }
            else if (ev_ts -> UserConfig.FXSlot32ModeChanMap[base_slot] == false)
                sites.insert((*it1).GetSite());
        }
    }
}

// This routine will be called once for both MSD types (MSDHW and MSDHD)
void xs_GetSpecificSites(int pin, std::vector<EV_PIN_PEC_MODE_DATA> &modes, std::vector<std::set<int> > &sites)
{
    modes.clear();
    sites.clear();
    PinML pins = UTL_GetPinMLFromPgid(pin);
    if (pins.Valid()) {
        std::set<int> hw_sites, hd_sites;
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
        for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
            int tpin = (*it1).GetInstance();
            int base_slot = (tpin / PINS_PER_PE) & 0x1F;
            int site = (*it1).GetSite();
            if (ev_ts -> UserConfig.FXSlot32ModeChanMap[base_slot])
                hd_sites.insert(site);
            else
                hw_sites.insert(site);
        }
        if ((hw_sites.size() > 0) && (hd_sites.size() > 0)) {
            modes.resize(2, EV_PIN_PEC_MODE_4CH);
            sites.resize(2);
            modes[1] = EV_PIN_PEC_MODE_FX2_8CH;
            sites[0] = hw_sites;
            sites[1] = hd_sites;
        }
        else if (hw_sites.size() > 0) {
            modes.resize(1, EV_PIN_PEC_MODE_4CH);
            sites.resize(1);
        }
        else if (hd_sites.size() > 0) {
            modes.resize(1, EV_PIN_PEC_MODE_FX2_8CH);
            sites.resize(1);
        }
    }
}


// Slice Segment context
SliceSegContext::
SliceSegContext(const UTLDigitalSlice &slice) : IsValid(false), Slice(slice), Site(UTL::NO_SITES)
{
    IsValid = ResAllocatorManager::instance() -> EnableSlice(Slice, true);
}

SliceSegContext::
SliceSegContext(const UTLDigitalSlice &slice, SITE site) : IsValid(false), Slice(slice), Site(site)
{
    IsValid = ResAllocatorManager::instance() -> EnableSite(Slice, Site, true);
}

SliceSegContext::
~SliceSegContext()
{
    if (IsValid) 
        ResAllocatorManager::instance() -> EnableSlice(Slice, false);
}

// SITE Segment context
SiteSegContext::
SiteSegContext(UTL::SITE site) : IsValid(false), Site(site)
{
    IsValid = ResAllocatorManager::instance() -> EnableSite(Site, true);
}

SiteSegContext::
~SiteSegContext()
{
    if (IsValid)
        ResAllocatorManager::instance() -> EnableSite(Site, false);
}

// SegmentId context
SegIdContext::
SegIdContext(unsigned int seg_id) : IsValid(false), SegId(seg_id)
{
    IsValid = ResAllocatorManager::instance() -> EnableSegmentId(SegId, true);
}

SegIdContext::
~SegIdContext()
{
    if (IsValid)
        ResAllocatorManager::instance() -> EnableSegmentId(SegId, false);
}

// PatSetup context, used for SUT, EUT, HUT
PatSetupContext::
PatSetupContext(unsigned int patsetup_id) : IsValid(false), PatSetupId(patsetup_id)
{
    IsValid = ResAllocatorManager::instance() -> SetPatSetup(PatSetupId, true);
}

PatSetupContext::
~PatSetupContext()
{
    if (IsValid)
        ResAllocatorManager::instance() -> SetPatSetup(PatSetupId, false);
}

// Pattern Namespace context, used for Pattern Load
PatNamespaceContext::
PatNamespaceContext(unsigned int nsid) : IsValid(false), NamespaceId(nsid)
{
    IsValid = ResAllocatorManager::instance() -> SetPatNamespace(NamespaceId, true);
}

PatNamespaceContext::
~PatNamespaceContext()
{
    if (IsValid)
        ResAllocatorManager::instance() -> SetPatNamespace(NamespaceId, false);
}

// Namespace Domain context, used for Pattern Load
DomainSegContext::
DomainSegContext(int domain_id) : IsValid(false), DomainId(domain_id)
{
    IsValid = ResAllocatorManager::instance() -> EnableDomain(DomainId, true);
}

DomainSegContext::
~DomainSegContext()
{
    if (IsValid)
        ResAllocatorManager::instance() -> EnableDomain(DomainId, false);
}

// ***************************************************************************** 

class SegmentId {
public:
    SegmentId(unsigned int id = 0) : Word(id)
    {
    }
    SegmentId(unsigned int psid, int slice_index, UTL::SITE site) : Word(0)
    {
        PSBits.ObjId = psid;
        PSBits.Slice = ((slice_index >= 0) && (slice_index < 63)) ? slice_index : 0x3F;
        PSBits.Site = site;
    }
    SegmentId(unsigned int nsid, int slice_index, int domain_id) : Word(0)
    {
        NSBits.ObjId = nsid;
        NSBits.Slice = ((slice_index >= 0) && (slice_index < 63)) ? slice_index : 0x3F;
        NSBits.DomainId = ((domain_id >= 0) && (domain_id < 4095)) ? domain_id : 0xFFF;
        NSBits.IsNS = 1;
    }
    ~SegmentId()
    {
        Word = 0;
    }

    SegmentId &operator=(const SegmentId &ot)
    {
        Word = ot.Word;
        return *this;
    }
    operator unsigned int() const
    {
        return Word;
    }
    bool IsPatSetup() const
    {
        return PSBits.IsNS ? false : true;
    }
    unsigned int GetObjectId() const
    {
        return PSBits.ObjId;
    }
    unsigned int GetSliceSegId() const
    {
        return (PSBits.IsNS == 1) ? Word : (unsigned int)SegmentId(PSBits.ObjId, PSBits.Slice, UTL::NO_SITES);
    }
    unsigned int GetSiteSegId() const
    {
        return (PSBits.IsNS == 1) ? UTL_NULL_ID : (unsigned int)SegmentId(PSBits.ObjId, 0x3F, UTL::SITE(PSBits.Site));
    }
    unsigned int GetObjectSegId() const
    {
        return (PSBits.IsNS == 1) ? (unsigned int)SegmentId(NSBits.ObjId, 0x3F, 0xFFF) : (unsigned int)SegmentId(PSBits.ObjId, 0x3F, UTL::NO_SITES);
    }
    unsigned int GetDomainSegId() const
    {
        return (PSBits.IsNS == 1) ? (unsigned int)SegmentId(NSBits.ObjId, 0x3F, NSBits.DomainId) : UTL_NULL_ID;
    }

    int GetSliceIndex() const
    {
        return (PSBits.IsNS == 1) ? (NSBits.Slice == 0x3F) ? -1 : NSBits.Slice : (PSBits.Slice == 0x3F) ? -1 : PSBits.Slice;
    }
    SITE GetSite() const
    {
        return (PSBits.IsNS == 1) ? NO_SITES : SITE(PSBits.Site);
    }
    int GetDomainId() const
    {
        return (PSBits.IsNS == 1) ? (NSBits.DomainId == 0xFFF) ? -1 : NSBits.DomainId : -1;
    }
private:
    union {
        struct {
            unsigned int ObjId:         12;		// PatternSetup Id - up to 4096
            unsigned int Slice:         6;		// Slice index, up to 63 (64th is reserved)
            unsigned int Site:          13;		// Site number (HWMS), up to 4096 plus overhead
            unsigned int IsNS:		1;		// Always 0 for PatSetup
        } PSBits;
        struct {
            unsigned int ObjId:         12;		// PatternNamespace Id - up to 4096
            unsigned int Slice:         6;		// Slice index, up to 62 (63 is reserved)
            unsigned int DomainId:      12;		// DomainId, up to 4094 (4095 is reserved)
            unsigned int Spare:         1;		// Spare bit
            unsigned int IsNS:		1;		// Always 1 for Namespace
        } NSBits;
        unsigned int Word;
    };
};

// ***************************************************************************** 
// Segment storage

static const int NumPhySegments = 8;		// HELP - Is this 8 or 16? Mike Davis thinks 16 but upper 8 result in global fail interconnect back to same board (no sharing).

SegmentInfo::
SegmentInfo(bool is_ns) : ObjId(UTL_NULL_ID), ObjectSegId(UTL_NULL_ID), IsNamespace(is_ns), NumSegs(0), IsValid(false), HWMSEnabled(false)
{
}

SegmentInfo::
~SegmentInfo()
{
    IsValid = false;
}

// Get Object id that I represent
unsigned int SegmentInfo::
GetObjectId() const
{
    return ObjId;
}

// Get Segment Id for PatSetup
unsigned int SegmentInfo::
GetObjectSegId() const
{
    return ObjectSegId;
}

// Returns the number phy segments this consumes
int SegmentInfo::
GetNumPhySegments() const
{
    return NumSegs;
}

// Is it PatSetup or PatternNamespace
bool SegmentInfo::
IsPatSetup() const
{
    return !IsNamespace;
}

// Will return true if all checks out
bool SegmentInfo::
Valid() const
{
    return IsValid;
}

// Are we in HWMS mode?
bool SegmentInfo::
InHWMSMode() const
{
    return HWMSEnabled;
}

// Change HWMS mode
void SegmentInfo::
SetHWMSMode(bool ena)
{
    HWMSEnabled = ena;
}

// Return a string with the information for the segment id
std::string SegmentInfo::
IdStr(unsigned int seg_id) const
{
    char buff[4096];
    if (seg_id != UTL_NULL_ID) {
        SegmentId sid(seg_id);
        if (sid.IsPatSetup()) {
            int slice_index = sid.GetSliceIndex();
            SITE site = sid.GetSite();
            if (slice_index >= 0) {
                if (site == NO_SITES)
                    sprintf(buff, "Setup %d, SliceIndex %d, AllSites", sid.GetObjectId(), slice_index);
                else
                    sprintf(buff, "Setup %d, SliceIndex %d, SITE_%d", sid.GetObjectId(), slice_index, site);
                return buff;
             }
             if (site == NO_SITES)
                 sprintf(buff, "Setup %d, AllSlices, AllSites", sid.GetObjectId());
             else
                 sprintf(buff, "Setup %d, AllSlices, SITE_%d", sid.GetObjectId(), site);
             return buff;
        }
        int slice_index = sid.GetSliceIndex();
        int domain_id = sid.GetDomainId();
        if (slice_index >= 0) {
            if (domain_id >= 0)
                sprintf(buff, "Namespace %d, SliceIndex %d, DomainId %d", sid.GetObjectId(), slice_index, domain_id);
            else
                sprintf(buff, "Namespace %d, SliceIndex %d", sid.GetObjectId(), slice_index);
            return buff;
        }
        if (domain_id >= 0)
            sprintf(buff, "Namespace %d, DomainId %d", sid.GetObjectId(), domain_id);
        else
            sprintf(buff, "Namespace %d, AllSlices", sid.GetObjectId()); 
        return buff;
    }
    return "Invalid";
}

// ***************************************************************************** 

PSSegmentInfo::
PSSegmentInfo() : SegmentInfo(false), SliceSegIds(), Boards(), SiteSegIds(), Slice2Index()
{
}

PSSegmentInfo::
~PSSegmentInfo()
{
}

// Build up segment info based on PatSetup
bool PSSegmentInfo::
Build(unsigned int psid)
{
		// Clear out any previous data
   SliceSegIds.clear();
   SiteSegIds.clear();
   Slice2Index.clear();
   Boards.clear();
   IsValid = false;
   NumSegs = 0;
		// Build the new data
    UTLDigitalSetupSupport setup(psid);
    if (setup.Valid()) {
        SitesContext SitesCxt;		// This will insure the utl_IPinMLIter below resolves all sites
        ObjId = psid;
        ObjectSegId = (unsigned int)SegmentId(psid, -1, UTL::NO_SITES);
        bool hwms = setup.HasHardwareMultisite();
        int nsites = 0, ii;
        const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
        int num_site = LoadedSites.GetLargestSite() + 1;
        UTLDigitalSliceIter si = setup.GetDigitalSliceIter();
        for (si.Begin(); !si.End(); ++si) {
            int slice_index = SliceSegIds.size();
            Slice2Index[*si] = slice_index;
            if (hwms) {
                std::vector<unsigned int> temp(num_site, UTL_NULL_ID);
                std::vector<std::set<int> > bds(num_site);
                temp[UTL::NO_SITES] = (unsigned int)SegmentId(psid, slice_index, UTL::NO_SITES);
                PinML pins = setup.GetPins(*si);
                if (pins.GetNumPins() > 0) {
                    utl_IPinML ipins = UTL_GetInternalPinML(pins);
                    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                    for (ii = 0; ii < nsites; ii++) {
                        for (utl_IPinMLIter ipt = ipins.Begin(sites[ii]); !ipt.End(); ++ipt) {
                            int tpin = (*ipt).GetInstance();
                            int base_slot = (tpin / PINS_PER_PE) & 0x1F;
                            bds[sites[ii]].insert(base_slot);
                            bds[UTL::NO_SITES].insert(base_slot);		// NO_SITES contains all boards for Slice
                        }
                    }
                }
                for (int ii = 0; ii < nsites; ii++) {
                    temp[sites[ii]] = (unsigned int)SegmentId(psid, slice_index, sites[ii]);
                    NumSegs++;
                }
                SliceSegIds.push_back(temp);
                Boards.push_back(bds);
            }
            else {
                std::vector<unsigned int> temp(1, (unsigned int)SegmentId(psid, slice_index, UTL::NO_SITES));
                std::vector<std::set<int> > bds(1);
                PinML pins = setup.GetPins(*si);
                if (pins.GetNumPins() > 0) {
                    utl_IPinML ipins = UTL_GetInternalPinML(pins);
                    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                    for (utl_IPinMLIter ipt = ipins.Begin(); !ipt.End(); ++ipt) {
                        int tpin = (*ipt).GetInstance();
                        int base_slot = (tpin / PINS_PER_PE) & 0x1F;
                        bds[UTL::NO_SITES].insert(base_slot);
                    }
                }
                SliceSegIds.push_back(temp);
                Boards.push_back(bds);
                NumSegs++;
            }
        }
        SiteSegIds.resize(hwms ? num_site : 1, UTL_NULL_ID);
        SiteSegIds[NO_SITES] = (unsigned int)SegmentId(psid, -1, UTL::NO_SITES);		// same as PatSetup
        if (hwms) {
            for (ii = 0; ii < nsites; ii++)
                SiteSegIds[sites[ii]] = (unsigned int)SegmentId(psid, -1, sites[ii]);
        }
        if (NumSegs > NumPhySegments) {
            char buff[4096];
            sprintf(buff, "Pattern Setup %s: Requires %d Segment resources (Num Domain/DataRatio %lu, Num HW Sites %lu) than supported by XS Digital (%d). Cannot proceed.",
                    (const char *)setup.GetName(), NumSegs, SliceSegIds.size(), SliceSegIds[0].size(), NumPhySegments);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return false;
        }
        IsValid = true;
        return true;
    }
    return false;
}

// Get Site Segment Id
unsigned int PSSegmentInfo::
GetSiteSegId(UTL::SITE site) const
{
    if (site < SiteSegIds.size())
        return SiteSegIds[site];
    return (SiteSegIds.size() > 0) ? SiteSegIds[0] : UTL_NULL_ID;
}

// Get Slice Segment Id
unsigned int PSSegmentInfo::
GetSliceSegId(const UTLDigitalSlice &slice) const
{
    std::map<UTLDigitalSlice, int>::const_iterator it1 = Slice2Index.find(slice);
    int slice_index = (it1 != Slice2Index.end()) ? it1 -> second : 0;
    if ((slice_index >= 0) && (slice_index <= SliceSegIds.size()) && (SliceSegIds[slice_index].size() > UTL::NO_SITES))
        return SliceSegIds[slice_index][UTL::NO_SITES];
    return UTL_NULL_ID;
}

// Get Site Segment Id within Segment Id
unsigned int PSSegmentInfo::
GetSiteSegId(const UTLDigitalSlice &slice, UTL::SITE site) const
{
    std::map<UTLDigitalSlice, int>::const_iterator it1 = Slice2Index.find(slice);
    int slice_index = (it1 != Slice2Index.end()) ? it1 -> second : 0;
    if ((slice_index >= 0) && (slice_index <= SliceSegIds.size()) && (SliceSegIds[slice_index].size() > 0))
        return (site < SliceSegIds[slice_index].size()) ? SliceSegIds[slice_index][site] : SliceSegIds[slice_index][0];
    return UTL_NULL_ID;
}

// Get Domain Segment Id 
unsigned int PSSegmentInfo::
GetDomainSegId(int domain_id) const
{
    return UTL_NULL_ID;		// Not supported on PatSetup
}

// Get an array of individual Ids for allocation of Phys ids
bool PSSegmentInfo::
StuffSegmentInfo(std::vector<unsigned int> &seg_ids, std::vector<std::set<int> > &boards) const
{
    seg_ids.clear();
    seg_ids.resize(NumSegs);
    boards.clear();
    boards.resize(NumSegs);
    int num = 0;
    for (int si = 0; si < SliceSegIds.size(); si++) {
        if (SliceSegIds[si].size() > 1) {		// indictes HWMS
            for (int site = 1; site < SliceSegIds[si].size(); site++) {
                if (SliceSegIds[si][site] != UTL_NULL_ID) {
                   boards[num] = Boards[si][site];
                   seg_ids[num++] = SliceSegIds[si][site];
                }
            }
        }
        else if ((SliceSegIds[si].size() > 0) && (SliceSegIds[si][UTL::NO_SITES] != UTL_NULL_ID)) {
            boards[num] = Boards[si][UTL::NO_SITES];
            seg_ids[num++] = SliceSegIds[si][UTL::NO_SITES];
        }
    }
    return IsValid;
}

// Return a string with the information for the segment id
std::string PSSegmentInfo::
IdStr(unsigned int seg_id) const
{
    char buff[4096];
    if (seg_id != UTL_NULL_ID) {
        SegmentId sid(seg_id);
        if (sid.GetObjectId() == GetObjectId()) {
            int slice_index = sid.GetSliceIndex();
            SITE site = sid.GetSite();
            if (slice_index >= 0) {
                for (std::map<UTLDigitalSlice, int>::const_iterator it1 = Slice2Index.begin(); it1 != Slice2Index.end(); ++it1) {
                    if (it1 -> second == slice_index) {
                        if (site == NO_SITES)
                            sprintf(buff, "Setup %d, Slice(%d, %d), AllSites", sid.GetObjectId(), it1 -> first.GetDomainId(), it1 -> first.GetDataRatio());
                        else
                            sprintf(buff, "Setup %d, Slice(%d, %d), SITE_%d", sid.GetObjectId(), it1 -> first.GetDomainId(), it1 -> first.GetDataRatio(), site);
                        return buff;
                    }
                }
            }
            if (site == NO_SITES)
                sprintf(buff, "Setup %d, AllSlices, AllSites", sid.GetObjectId());
            else
                sprintf(buff, "Setup %d, AllSlices, SITE_%d", sid.GetObjectId(), site);
            return buff;
       }
    }
    return SegmentInfo::IdStr(seg_id);
}

// ***************************************************************************** 

NSSegmentInfo::
NSSegmentInfo() : SegmentInfo(true), SliceSegIds(), Boards(), DomainSegIds(), Slice2Index(), DomainUsed()
{
}

NSSegmentInfo::
~NSSegmentInfo()
{
}

// Build up segment info based on PatSetup
bool NSSegmentInfo::
Build(unsigned int nsid)
{
		// Clear out any previous data
    SliceSegIds.clear();
    Slice2Index.clear();
    Boards.clear();
    DomainSegIds.clear();
    DomainUsed.clear();
    IsValid = false;
    NumSegs = 0;
    UTLPatternNamespaceSupport ns(nsid);
    if (ns.Valid()) {
		// Build the new data
        SitesContext SitesCxt;		// This will insure the utl_IPinMLIter below resolves all sites
        ObjId = nsid;
        ObjectSegId = (unsigned int)SegmentId(nsid, -1, -1);
        UTLDigitalSliceIter si = ns.GetDigitalSliceIter();
        for (si.Begin(); !si.End(); ++si) {
            int slice_index = SliceSegIds.size();
            Slice2Index[*si] = slice_index;
            int domain_id = (*si).GetDomainId();
            unsigned int slice_segid = (unsigned int)SegmentId(nsid, slice_index, domain_id);
            std::set<int> bds;
            PinML pins = ns.GetPins(*si);
            if (pins.GetNumPins() > 0) {
                utl_IPinML ipins = UTL_GetInternalPinML(pins);
                ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                for (utl_IPinMLIter ipt = ipins.Begin(); !ipt.End(); ++ipt) {
                    int tpin = (*ipt).GetInstance();
                    int base_slot = (tpin / PINS_PER_PE) & 0x1F;
                    bds.insert(base_slot);
                }
                SliceSegIds.push_back(slice_segid);
                Boards.push_back(bds);
                NumSegs++;
                if (DomainUsed.find(domain_id) == DomainUsed.end()) {
                    DomainSegIds.push_back((unsigned int)SegmentId(ObjId, -1, domain_id));
                    DomainUsed.insert(domain_id);
                }
            }
        }
        if (NumSegs > NumPhySegments) {
            char buff[4096];
            sprintf(buff, "Pattern Namespace %s: Requires %d Segment resources than supported by XS Digital (%d). Cannot proceed.",
                    (const char *)ns.GetName(), NumSegs, NumPhySegments);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
            return false;
        }
        IsValid = true;
        return true;
    }
    return UTL_NULL_ID;
}

// Get Site Segment Id
unsigned int NSSegmentInfo::
GetSiteSegId(UTL::SITE site) const
{
    return UTL_NULL_ID;
}

// Get Slice Segment Id
unsigned int NSSegmentInfo::
GetSliceSegId(const UTLDigitalSlice &slice) const
{
    std::map<UTLDigitalSlice, int>::const_iterator it1 = Slice2Index.find(slice);
    int slice_index = (it1 != Slice2Index.end()) ? it1 -> second : 0;
    if ((slice_index >= 0) && (slice_index <= SliceSegIds.size()))
        return SliceSegIds[slice_index];
    return UTL_NULL_ID;
}

// Get Site Segment Id within Segment Id
unsigned int NSSegmentInfo::
GetSiteSegId(const UTLDigitalSlice &slice, UTL::SITE site) const
{
    return UTL_NULL_ID;
}

// Get Domain Segment Id 
unsigned int NSSegmentInfo::
GetDomainSegId(int domain_id) const
{
    for (int ii = 0; ii < DomainSegIds.size(); ii++)
        if (SegmentId(DomainSegIds[ii]).GetDomainId() == domain_id)
            return DomainSegIds[ii];
    return UTL_NULL_ID;		// Not supported on PatSetup
}

// Get an array of individual Ids for allocation of Phys ids
bool NSSegmentInfo::
StuffSegmentInfo(std::vector<unsigned int> &seg_ids, std::vector<std::set<int> > &boards) const
{
    seg_ids.clear();
    seg_ids.resize(NumSegs);
    boards.clear();
    boards.resize(NumSegs);
    int num = 0;
    for (int si = 0; si < SliceSegIds.size(); si++) {
        if (SliceSegIds[si] != UTL_NULL_ID) {
            boards[num] = Boards[si];
            seg_ids[num++] = SliceSegIds[si];
        }
    }
    return IsValid;
}

// Return a string with the information for the segment id
std::string NSSegmentInfo::
IdStr(unsigned int seg_id) const
{
    char buff[4096];
    if (seg_id != UTL_NULL_ID) {
        SegmentId sid(seg_id);
        if (sid.GetObjectId() == GetObjectId()) {
            int slice_index = sid.GetSliceIndex();
            int domain_id = sid.GetDomainId();
            if (slice_index >= 0) {
                for (std::map<UTLDigitalSlice, int>::const_iterator it1 = Slice2Index.begin(); it1 != Slice2Index.end(); ++it1) {
                    if (it1 -> second == slice_index) {
                        if (domain_id >= 0)
                            sprintf(buff, "Namespace %d, Slice(%d, %d), DomainId %d", sid.GetObjectId(), it1 -> first.GetDomainId(), it1 -> first.GetDataRatio(), domain_id);
                        else
                            sprintf(buff, "Namespace %d, Slice(%d, %d)", sid.GetObjectId(), it1 -> first.GetDomainId(), it1 -> first.GetDataRatio());
                        return buff;
                    }
                }
            }
            if (domain_id >= 0) {
                sprintf(buff, "Namespace %d, DomainId %d", sid.GetObjectId(), domain_id);
                return buff;
            }
        }
    }
    return SegmentInfo::IdStr(seg_id);
}

// ***************************************************************************** 
// ResAllocatorManager class

class ResAllocatorGlobalArrays
{
public:
    static ResAllocatorGlobalArrays* instance()
    {
        static ResAllocatorGlobalArrays* rval = new ResAllocatorGlobalArrays();
        return rval;
    }
    // Array of ResAllocators indexed by GetID() of UTLPatternNamespaceSupport  
    std::vector<XS::ResAllocator *> ResAllocs;
    // Array of ResAllocatorMangers, one per Concurrent Test Section
    std::vector<XS::ResAllocatorManager *> ResManagers;
    // Segment information database
    std::map<unsigned int, SegmentInfo *> PSSegmentDB;
    std::map<unsigned int, SegmentInfo *> NSSegmentDB;
    // Physical Segment Assignments - indexed by Phy segment, contains segment_id
    std::vector<unsigned int> SegmentAssignments;
    // Indexed by segment id, contains Phy segment/s
    std::map<unsigned int, int> SegmentLookup; 
private:
    ResAllocatorGlobalArrays() : SegmentAssignments(NumPhySegments, UTL_NULL_ID) {}
};

std::map<unsigned int, SegmentInfo *> & ResAllocatorManager::
GetPSSegmentDB()
{
    return ResAllocatorGlobalArrays::instance()->PSSegmentDB;
}

std::map<unsigned int, SegmentInfo *> & ResAllocatorManager::
GetNSSegmentDB()
{
    return ResAllocatorGlobalArrays::instance()->NSSegmentDB;
}

ResAllocatorManager::
ResAllocatorManager() : ActiveSegmentInfo(NULL), BackupSegmentInfo(NULL), PhySetting(1, 0xFFFF)
{
}

ResAllocatorManager::
~ResAllocatorManager()
{
}

// return the number of ResourceAllocators
int ResAllocatorManager::
GetNumResourceAllocators()
{
    return ResAllocatorGlobalArrays::instance()->ResAllocs.size();
}

// create as needed. Id is Pattern Namespace id.  
ResAllocator *ResAllocatorManager::
GetResourceAllocator(unsigned int id, bool create)
{
    if (create) {
        if (id >= ResAllocatorGlobalArrays::instance()->ResAllocs.size())
            ResAllocatorGlobalArrays::instance()->ResAllocs.resize(id + 1, NULL);
        if (ResAllocatorGlobalArrays::instance()->ResAllocs[id] == NULL)
            ResAllocatorGlobalArrays::instance()->ResAllocs[id] = new ResAllocator(id);
        return ResAllocatorGlobalArrays::instance()->ResAllocs[id];
    }
    if (id < ResAllocatorGlobalArrays::instance()->ResAllocs.size())
        return ResAllocatorGlobalArrays::instance()->ResAllocs[id];
    return NULL;
}

void ResAllocatorManager::
RemoveResourceAllocator(unsigned int id)
{
    if (id < ResAllocatorGlobalArrays::instance()->ResAllocs.size())
        ResAllocatorGlobalArrays::instance()->ResAllocs[id] = NULL;
}

// singleton access  
ResAllocatorManager *ResAllocatorManager::
instance()
{
    int section = UTLRuntimeSupport::GetActiveSection();
    if (section < 0)		// non ConcurrentTest will return -1
        section = 0;
    if (section >= ResAllocatorGlobalArrays::instance()->ResManagers.size())
        ResAllocatorGlobalArrays::instance()->ResManagers.resize(section + 1);
    if (ResAllocatorGlobalArrays::instance()->ResManagers[section] == NULL)
        ResAllocatorGlobalArrays::instance()->ResManagers[section] = new ResAllocatorManager();
    return ResAllocatorGlobalArrays::instance()->ResManagers[section];
}

// Will configure the specified PatSetup and return true if there is enough resources
bool ResAllocatorManager::
ConfigurePatSetup(unsigned int psid)
{
    UTLDigitalSetupSupport setup(psid);
    if (setup.Valid()) {
        std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->PSSegmentDB.find(psid);
        if (it1 == ResAllocatorGlobalArrays::instance()->PSSegmentDB.end()) {
            ResAllocatorGlobalArrays::instance()->PSSegmentDB[psid] = new PSSegmentInfo();
            it1 = ResAllocatorGlobalArrays::instance()->PSSegmentDB.find(psid);
        }
        return it1 -> second -> Build(psid);
    }
    return false;
}

// Will configure the specified Namespace and return true if there is enough resources
bool ResAllocatorManager::
ConfigureNamespace(unsigned int nsid)
{
    UTLPatternNamespaceSupport ns(nsid);
    if (ns.Valid()) {
        std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->NSSegmentDB.find(nsid);
        if (it1 == ResAllocatorGlobalArrays::instance()->NSSegmentDB.end()) {
            ResAllocatorGlobalArrays::instance()->NSSegmentDB[nsid] = new NSSegmentInfo();
            it1 = ResAllocatorGlobalArrays::instance()->NSSegmentDB.find(nsid);
        }
        return it1 -> second -> Build(nsid);
    }
    return false;
}

// Set/release the specified PatSetup, allocate physical segments and enable all segments for the active section.
bool ResAllocatorManager::
SetPatSetup(unsigned int psid, bool do_set)
{
    UTLDigitalSetupSupport setup(psid);
    if (setup.Valid()) {
        std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->PSSegmentDB.find(psid);
        if ((it1 != ResAllocatorGlobalArrays::instance()->PSSegmentDB.end()) && (it1 -> second != NULL)) {
            if (do_set) {
                if (ActiveSegmentInfo != NULL) {
                    if ((ActiveSegmentInfo -> IsPatSetup() == false) && (BackupSegmentInfo == NULL)) {
                        BackupSegmentInfo = ActiveSegmentInfo;
                        SetPatNamespace(ActiveSegmentInfo -> GetObjectId(), false);
                    }
                    else
                        ReleasePhySegments(ActiveSegmentInfo);
                    ActiveSegmentInfo = NULL;
                }
                if (AllocPhySegments(it1 -> second)) {
                    ActiveSegmentInfo = it1 -> second;
                    std::map<unsigned int, int>::iterator it2 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetObjectSegId());
                    if (it2 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
                        evReg.Write(SEGEN, 0, it2 -> second | 0x18000);
                        evReg.Write(XSEGF, 0, it2 -> second | 0x10000);		// interconnect all the segments
                        PhySetting.push_back(it2 -> second);
                        return true;
                    }
                }
            }
            else if ((ActiveSegmentInfo != NULL) && (ActiveSegmentInfo -> GetObjectId() == psid)) {
                ReleasePhySegments(ActiveSegmentInfo);
                ActiveSegmentInfo = NULL;
                if (PhySetting.size() > 1)
                    PhySetting.pop_back();
                if ((BackupSegmentInfo != NULL) && (BackupSegmentInfo -> IsPatSetup() == false)) {
                    unsigned int nsid = BackupSegmentInfo -> GetObjectId();
                    BackupSegmentInfo = NULL;
                    return SetPatNamespace(nsid, true);
                }
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// put back in previous context
                evReg.Write(XSEGF, 0, PhySetting.back() | 0x10000);		// interconnect all the segments
                return true;
            }
        }
    }
    return false;
}

// Enable the segments of the specified PatSetup
bool ResAllocatorManager::
EnablePatSetup()
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetObjectSegId());
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
            evReg.Write(SEGEN, 0, it1 -> second | 0x18000);
            return true;
        }
    }
    return false;
}

// set/release the specified Pattern Namespace for this section, allocate physical segments and enable all segments for the active section.
bool ResAllocatorManager::
SetPatNamespace(unsigned int nsid, bool do_set)
{
    UTLPatternNamespaceSupport ns(nsid);
    if (ns.Valid()) {
        std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->NSSegmentDB.find(nsid);
        if ((it1 != ResAllocatorGlobalArrays::instance()->NSSegmentDB.end()) && (it1 -> second != NULL)) {
            if (do_set) {
                if (ActiveSegmentInfo != NULL) {
                    if ((ActiveSegmentInfo -> IsPatSetup()) && (BackupSegmentInfo == NULL)) {
                        BackupSegmentInfo = ActiveSegmentInfo; 
                        SetPatSetup(ActiveSegmentInfo -> GetObjectId(), false);
                    }
                    else
                        ReleasePhySegments(ActiveSegmentInfo);
                    ActiveSegmentInfo = NULL;
                }
                if (AllocPhySegments(it1 -> second)) {
                    ActiveSegmentInfo = it1 -> second;
                    std::map<unsigned int, int>::iterator it2 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetObjectSegId());
                    if (it2 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
                        evReg.Write(SEGEN, 0, it2 -> second | 0x18000);
                        PhySetting.push_back(it2 -> second);
                        return true;
                    }
                }
            }
            else if ((ActiveSegmentInfo != NULL) && (ActiveSegmentInfo -> GetObjectId() == nsid)) {
                ReleasePhySegments(ActiveSegmentInfo);
                ActiveSegmentInfo = NULL;
                if (PhySetting.size() > 1)
                    PhySetting.pop_back();
                if ((BackupSegmentInfo != NULL) && BackupSegmentInfo -> IsPatSetup()) {
                    unsigned int psid = BackupSegmentInfo -> GetObjectId();
                    BackupSegmentInfo = NULL;
                    return SetPatSetup(psid, true);
                }
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// put back in previous context
                return true;
            }
        }
    }
    return false;
}

bool ResAllocatorManager::
EnableHWMS(bool ena)
{
    if (ActiveSegmentInfo != NULL) {
        if (ena != ActiveSegmentInfo -> InHWMSMode()) {
            if (ena) {
                int nsites;
                const UTL::SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                for (int ii = 0; ii < nsites; ii++) {
                    std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(sites[ii]));
                    if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
                        evReg.Write(SEGEN, 0, it1 -> second | 0x18000);
                        evReg.Write(XSEGF, 0, it1 -> second | 0x10000);
                    }
                }
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// Restore
                ActiveSegmentInfo -> SetHWMSMode(true);
            }
            else {
                std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(NO_SITES));
                if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
                    evReg.Write(XSEGF, 0, it1 -> second | 0x10000);
                    ActiveSegmentInfo -> SetHWMSMode(false);
                }
            }
        }
    }
    return false;
}

// Enable/disable the segment of the specified site within the active PatSetup, active section.
bool ResAllocatorManager::
EnableSite(UTL::SITE site, bool ena)
{
    if (ActiveSegmentInfo != NULL) {
        if (site == ACTIVE_SITES) {
            if (ena) {
                int nsites;
                unsigned int ena_mask = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                for (int ii = 0; ii < nsites; ii++) {
                    std::map<unsigned int, int>::iterator it2 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(sites[ii]));
                    if (it2 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end())
                        ena_mask |= it2 -> second;
                }
                if (ena_mask != 0) {
                    evReg.Write(SEGEN, 0, ena_mask | 0x10000);
                    PhySetting.push_back(ena_mask);
                    return true;
                }
            }
            site = NO_SITES;		// just need it to clear the lookup below
        }
        else if (site == LOADED_SITES)
            site = NO_SITES;
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(site));
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
            if (ena) {			// enable
                evReg.Write(SEGEN, 0, it1 -> second | 0x10000);
                PhySetting.push_back(it1 -> second);
            }
            else {			// disable
                if (PhySetting.size() > 1)
                    PhySetting.pop_back();
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// put back in previous context
            }
            return true;
        }
    }
    return false;
}

// Enable/disable only the specified slice within the active PatSetup for active section.
bool ResAllocatorManager::
EnableSlice(const UTLDigitalSlice &slice, bool ena)
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSliceSegId(slice));
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
            if (ena) {			// enable
                evReg.Write(SEGEN, 0, it1 -> second | 0x18000);
                PhySetting.push_back(it1 -> second);
            }
            else {			// disable
                if (PhySetting.size() > 1)
                    PhySetting.pop_back();
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// put back in previous context
            }
            return true;
        }
    }
    return false;
}

// Enable/disable on the specified site within the active slice, active PatSetup, active section.
bool ResAllocatorManager::
EnableSite(const UTLDigitalSlice &slice, UTL::SITE site, bool ena)
{
    if (ActiveSegmentInfo != NULL) {
        if (site == ACTIVE_SITES) {
            if (ena) {
                int nsites;
                unsigned int ena_mask = 0;
                const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                for (int ii = 0; ii < nsites; ii++) {
                    std::map<unsigned int, int>::iterator it2 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(slice, sites[ii]));
                    if (it2 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end())
                        ena_mask |= it2 -> second;
                }
                if (ena_mask != 0) {
                    evReg.Write(SEGEN, 0, ena_mask | 0x18000);
                    PhySetting.push_back(ena_mask);
                    return true;
                }
            }
            site = NO_SITES;		// just need it to clear the lookup below
        }
        else if (site == LOADED_SITES)
            site = NO_SITES;
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(slice, site));
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
            if (ena) {			// enable
                evReg.Write(SEGEN, 0, it1 -> second | 0x18000);
                PhySetting.push_back(it1 -> second);
            }
            else {			// disable
                if (PhySetting.size() > 1)
                    PhySetting.pop_back();
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// put back in previous context
            }
            return true;
        }
    }
    return false;
}

// Enable/disable the segments of the specified domain id within the active Namespace
bool ResAllocatorManager::
EnableDomain(int domain_id, bool ena)
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetDomainSegId(domain_id));
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
            if (ena) {			// enable
                evReg.Write(SEGEN, 0, it1 -> second | 0x18000);
                PhySetting.push_back(it1 -> second);
            }
            else {			// disable
                if (PhySetting.size() > 1)
                    PhySetting.pop_back();
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// put back in previous context
            }
            return true;
        }
    }
    return false;
}

// Enable/disable the segment of specified segment id
bool ResAllocatorManager::
EnableSegmentId(unsigned int seg_id, bool ena)
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(seg_id);
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
            if (ena) {			// enable
                evReg.Write(SEGEN, 0, it1 -> second | 0x18000);
                PhySetting.push_back(it1 -> second);
            }
            else {			// disable
                if (PhySetting.size() > 1)
                    PhySetting.pop_back();
                evReg.Write(SEGEN, 0, PhySetting.back() | 0x18000);	// put back in previous context
            }
            return true;
        }
    }
    return false;
}

unsigned int ResAllocatorManager::
GetSetupSegId(unsigned int psid)
{
    std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->PSSegmentDB.find(psid);
    if ((it1 != ResAllocatorGlobalArrays::instance()->PSSegmentDB.end()) && (it1 -> second != NULL))
        return it1 -> second -> GetObjectSegId();
    return UTL_NULL_ID;
}

unsigned int ResAllocatorManager::
GetSetupSegId(unsigned int psid, SITE site)
{
    std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->PSSegmentDB.find(psid);
    if ((it1 != ResAllocatorGlobalArrays::instance()->PSSegmentDB.end()) && (it1 -> second != NULL))
        return it1 -> second -> GetSiteSegId(site);
    return UTL_NULL_ID;
}

unsigned int ResAllocatorManager::
GetSetupSegId(unsigned int psid, const UTLDigitalSlice &slice)
{
    std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->PSSegmentDB.find(psid);
    if ((it1 != ResAllocatorGlobalArrays::instance()->PSSegmentDB.end()) && (it1 -> second != NULL))
        return it1 -> second -> GetSliceSegId(slice);
    return UTL_NULL_ID;
}

unsigned int ResAllocatorManager::
GetSetupSegId(unsigned int psid, const UTLDigitalSlice &slice, SITE site)
{
    std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->PSSegmentDB.find(psid);
    if ((it1 != ResAllocatorGlobalArrays::instance()->PSSegmentDB.end()) && (it1 -> second != NULL))
        return it1 -> second -> GetSiteSegId(slice, site);
    return UTL_NULL_ID;
}

// Get Segment id for overall Namespace object (all Slices). Will return UTLBaseWrapper::InvalidID 
// if namespace is invalid.
unsigned int ResAllocatorManager::
GetNamespaceSegId(unsigned int nsid)
{
    std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->NSSegmentDB.find(nsid);
    if ((it1 != ResAllocatorGlobalArrays::instance()->NSSegmentDB.end()) && (it1 -> second != NULL))
        return it1 -> second -> GetObjectSegId();
    return UTL_NULL_ID;
}

// Get Segment id for specified Namespace and domain id. Will return UTLBaseWrapper::InvalidID if namespace
// or domain_id are invalid.
unsigned int ResAllocatorManager::
GetNamespaceSegId(unsigned int nsid, int domain_id)
{
    std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->NSSegmentDB.find(nsid);
    if ((it1 != ResAllocatorGlobalArrays::instance()->NSSegmentDB.end()) && (it1 -> second != NULL))
        return it1 -> second -> GetDomainSegId(domain_id);
    return UTL_NULL_ID;
}


int ResAllocatorManager::
GetPhySegment(unsigned int segment_id)
{
    if (segment_id != UTL_NULL_ID) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(segment_id);
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end()) {
            SegmentId seg_id(segment_id);
            unsigned setup = seg_id.GetObjectId();
            int phy = it1 -> second;
            for (int ii = 0; ii < NumPhySegments; ii++) {
                if ((phy & (1 << ii)) && ((ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii] == UTL_NULL_ID) || (SegmentId(ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii]).GetObjectId() != setup)))
                    return -1;				// This PatSetup is not installed
            }
            return phy;
        }
    }
    return -1;
}

int ResAllocatorManager::
GetPhySegment() const
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetObjectSegId());
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end())
            return it1 -> second;
    }
    return -1;
}

int ResAllocatorManager::
GetPhySegment(UTL::SITE site) const
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(site));
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end())
            return it1 -> second;
    }
    return -1;
}

int ResAllocatorManager::
GetPhySegment(const UTLDigitalSlice &slice) const
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSliceSegId(slice));
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end())
            return it1 -> second;
    }
    return -1;
}

int ResAllocatorManager::
GetPhySegment(const UTLDigitalSlice &slice, UTL::SITE site) const
{
    if (ActiveSegmentInfo != NULL) {
        std::map<unsigned int, int>::iterator it1 = ResAllocatorGlobalArrays::instance()->SegmentLookup.find(ActiveSegmentInfo -> GetSiteSegId(slice, site));
        if (it1 != ResAllocatorGlobalArrays::instance()->SegmentLookup.end())
            return it1 -> second;
    }
    return -1;
}

// testing access
int ResAllocatorManager::
GetCurrentPhySegment()
{
    return PhySetting.back();
}

int ResAllocatorManager::
GetPhyStackSize()
{
    return PhySetting.size();
}

// Will reset everything to default (all boards to SEGID 0, SEGEN 0xFFFF, etc). This is very atomic so only call it from
// reset situations (or diagnostics).
void ResAllocatorManager::
ResetSegments(int seg)
{
    evReg.Write(SEGEN, 0, 0x1FFFF);		// Need all segments enabled to program SEGID
    evReg.Write(CBALL, 0, 0x3);
    evReg.Write(SEGID, 0, 0x10 | seg);
    evReg.Write(CBALL, 0, 0x2);
    evReg.Write(XSEGF, 0, 0x10000 | (1 << seg));
    evReg.Write(TSEGCXT, 0, 0x10000000 | (seg << 16));	// SegmentMasterPin = 0
    int ii;
    for (ii = 0; ii < NumPhySegments; ii++)
        ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii] = UTL_NULL_ID;
    for (ii = 0; ii < ResAllocatorGlobalArrays::instance()->ResManagers.size(); ii++) {	// Reset the Phy stacks on all possible sections
        if (ResAllocatorGlobalArrays::instance()->ResManagers[ii] != NULL) {
            ResAllocatorGlobalArrays::instance()->ResManagers[ii] -> PhySetting.clear();
            ResAllocatorGlobalArrays::instance()->ResManagers[ii] -> PhySetting.resize(1, 0xFFFF);
            ResAllocatorGlobalArrays::instance()->ResManagers[ii] -> ActiveSegmentInfo = NULL;
            ResAllocatorGlobalArrays::instance()->ResManagers[ii] -> BackupSegmentInfo = NULL;
        }
    }
}

bool ResAllocatorManager::
AllocPhySegments(SegmentInfo *info)
{
    if ((info != NULL) && info -> Valid()) {
        std::vector<unsigned int> seg_ids;
        std::vector<std::set<int> > boards;
        if (info -> StuffSegmentInfo(seg_ids, boards)) {
            int num_available = 0, ii;
            std::vector<int> phy_available;
            for (ii = 0; ii < NumPhySegments; ii++)
                if (ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii] == UTL_NULL_ID)
                    phy_available.push_back(ii);
            if (seg_ids.size() > phy_available.size()) {		// error condition
                std::string obj_type, obj_name;
                if (info -> IsPatSetup()) {
                    obj_type = "PatSetup";
                    obj_name = (const char *)UTLDigitalSetupSupport(info -> GetObjectId()).GetName();
                }
                else {
                    obj_type = "PatNamespace";
                    obj_name = (const char *)UTLPatternNamespaceSupport(info -> GetObjectId()).GetName();
                }
                std::set<unsigned int> patsetups;
                std::set<unsigned int> namespaces;
                for (ii = 0; ii < NumPhySegments; ii++) {
                    if (ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii] != UTL_NULL_ID) {
                        SegmentId segid(ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii]);
                        if (segid.IsPatSetup())
                            patsetups.insert(segid);
                        else
                            namespaces.insert(segid);
                    }
                }
                std::string setup_names, ns_names;
                if (patsetups.size() > 0) {
                    for (std::set<unsigned int>::iterator it1 = patsetups.begin(); it1 != patsetups.end(); ++it1) {
                        UTLDigitalSetupSupport setup(*it1);
                        if (setup.Valid()) {
                            if (setup_names.size() > 0)
                                setup_names += ", ";
                            setup_names += ((const char *)setup.GetName());
                        }
                    }
                }
                if (namespaces.size() > 0) {
                    for (std::set<unsigned int>::iterator it1 = namespaces.begin(); it1 != namespaces.end(); ++it1) {
                        UTLPatternNamespaceSupport ns(*it1);
                        if (ns.Valid()) {
                            if (ns_names.size() > 0)
                                ns_names += ", ";
                            ns_names += ((const char *)ns.GetName());
                        }
                    }
                }
                char buff[8192];
                if ((setup_names.size() > 0) && (ns_names.size() > 0))
                    sprintf(buff, "Physical segment allocation error. Request for %lu segments from %s %s but %lu available.\n%lu segments used (of %d) by PatSetup %s and Namespace %s.",
                        seg_ids.size(), obj_type.c_str(), obj_name.c_str(), phy_available.size(), NumPhySegments - phy_available.size(), NumPhySegments, setup_names.c_str(), ns_names.c_str());
                else if (ns_names.size() > 0)
                    sprintf(buff, "Physical segment allocation error. Request for %lu segments from %s %s but %lu available.\n%lu segments used (of %d) by Namespace %s.",
                        seg_ids.size(), obj_type.c_str(), obj_name.c_str(), phy_available.size(), NumPhySegments - phy_available.size(), NumPhySegments, ns_names.c_str());
                else if (setup_names.size() > 0)
                    sprintf(buff, "Physical segment allocation error. Request for %lu segments from %s %s but %lu available.\n%lu segments used (of %d) by PatSetup %s.",
                        seg_ids.size(), obj_type.c_str(), obj_name.c_str(), phy_available.size(), NumPhySegments - phy_available.size(), NumPhySegments, setup_names.c_str());
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                return false;
            }
			// Update the individual segment assignments
            evReg.Write(SEGEN, 0, 0x1FFFF);		// Need all segments enabled to program SEGID
            for (ii = 0; ii < seg_ids.size(); ii++) {
                int seg = phy_available[ii];
                ResAllocatorGlobalArrays::instance()->SegmentAssignments[seg] = seg_ids[ii];
                ResAllocatorGlobalArrays::instance()->SegmentLookup[seg_ids[ii]] = (1 << seg);
                bool first = true;
                for (std::set<int>::iterator it2 = boards[ii].begin(); it2 != boards[ii].end(); ++it2) {
                    if (first) {
                        evReg.Write(TSEGCXT, 0, 0x10000000 | (seg << 16) | *it2);	// program SegmentMasterPin
                        first = false;
                    }
                    evReg.Write(SEGID, (*it2) * PINS_PER_PE, 0x10 | seg);
                }
            }
			// Update the grouped segment assignments
            int all_segs = 0;
            std::map<unsigned int, int> grouped_phys;
            for (ii = 0; ii < seg_ids.size(); ii++) {
                int seg = phy_available[ii];
                evReg.Write(SEGEN, 0, 0x10000 | (1 << seg));
                all_segs |= (1 << seg);
                unsigned int seg_id = SegmentId(seg_ids[ii]).GetSliceSegId();
                if (seg_id != UTL_NULL_ID)
                    grouped_phys[seg_id] |= (1 << seg);
                seg_id = SegmentId(seg_ids[ii]).GetSiteSegId();
                if (seg_id != UTL_NULL_ID)
                    grouped_phys[seg_id] |= (1 << seg);
                seg_id = SegmentId(seg_ids[ii]).GetDomainSegId();
                if (seg_id != UTL_NULL_ID)
                    grouped_phys[seg_id] |= (1 << seg);
                grouped_phys[SegmentId(seg_ids[ii]).GetObjectSegId()] |= (1 << seg);
            }
            for (std::map<unsigned int, int>::iterator it3 = grouped_phys.begin(); it3 != grouped_phys.end(); ++it3)
                ResAllocatorGlobalArrays::instance()->SegmentLookup[it3 -> first] = it3 -> second;
            evReg.Write(SEGEN, 0, 0x18000 | all_segs);
            evReg.Write(XSEGF, 0, 0x10000 | all_segs);
            info -> SetHWMSMode(false);
            return true;
        }
    }
    else if (info != NULL) {
        char buff[8192];
        if (info -> IsPatSetup())
            sprintf(buff, "PatternSetup %s is incomplete and thus unable to be used with multiple segments.", (const char *)UTLDigitalSetupSupport(info -> GetObjectId()).GetName());
        else
            sprintf(buff, "PatternNamespace %s is incomplete and thus unable to be used with multiple segments.", (const char *)UTLPatternNamespaceSupport(info -> GetObjectId()).GetName());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
    }
    return false;
}

void ResAllocatorManager::
ReleasePhySegments(SegmentInfo *info)
{
    if ((info != NULL) && info -> Valid()) {
        unsigned int setup_id = info -> GetObjectId();
        int all_segs = 0;
        for (int ii = 0; ii < NumPhySegments; ii++) {
            if (ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii] != UTL_NULL_ID) {
                unsigned int seg_id_num = ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii];
                SegmentId seg_id(seg_id_num);
                if (seg_id.GetObjectId() == setup_id) {
                    ResAllocatorGlobalArrays::instance()->SegmentAssignments[ii] = UTL_NULL_ID;
                    all_segs |= (1 << ii);
                }
            }
        }
        if (all_segs != 0) {
            evReg.Write(SEGEN, 0, 0x1FFFF);		// Need them all on or CBALL will not get reset
            evReg.Write(CBALL, 0, 0x3);
            evReg.Write(SEGID, 0, 0x1F);		// put out of usage
            evReg.Write(CBALL, 0, 0x2);
            evReg.Write(XSEGF, 0, 0x10000);
            evReg.Write(SEGEN, 0, 0x18000 | all_segs);
        }
    }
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
    else { throw std::runtime_error("Internal issue in XS::ResAllocator::ResAllocator"); }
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
XS::ResAllocatorSlice *ResAllocator::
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
    if (status)
        ResAllocatorManager::ConfigureNamespace(ID);
    return status;
}

// Execute each section, load as needed into the hardware  
bool ResAllocator::
Execute(int wfcomp)
{
    bool status = true;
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

void ResAllocator::
DebugDump(FILE *file, int indent) const
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid()) {
        fprintf(file, "\n%sXS::ResAllocator for Namespace %s (ID = %d)\n", GetIndent(indent), (const char *)ns.GetName(), ID);
        fprintf(file, "%s%lu Associated WFCompilers:\n", GetIndent(indent+1), WFComps.size());
        int ii;
        for (ii = 0; ii < WFComps.size(); ii++) {
            if (WFComps[ii] != NULL) {
                UTLWFCompilerSupport wfcomp = WFComps[ii] -> GetGenericCompiler();
                fprintf(file, "%sSlot %2d = %s\n", GetIndent(indent+2), ii, (const char *)wfcomp.GetParentName());
            }
        }
        std::map<unsigned int, SegmentInfo *>::iterator it1 = ResAllocatorGlobalArrays::instance()->NSSegmentDB.find(ns.GetID());
        if ((it1 != ResAllocatorGlobalArrays::instance()->NSSegmentDB.end()) && (it1 -> second != NULL)) {
            unsigned int ns_segid = ResAllocatorManager::GetNamespaceSegId(ns.GetID());
            std::string idstr = it1 -> second -> IdStr(ns_segid);
            fprintf(file, "%sOverall Pattern Namespace SegId 0x%08X (%s)\n", GetIndent(indent+1), ns_segid, idstr.c_str());
            std::set<int> domains_done;
            for (int si = 0; si < Slices.size(); si++) {
                UTLDigitalSlice slice = Slices[si] -> GetSlice();
                if (domains_done.find(slice.GetDomainId()) == domains_done.end()) {
                    unsigned int dom_segid = ResAllocatorManager::GetNamespaceSegId(ns.GetID(), slice.GetDomainId());
                    idstr = it1 -> second -> IdStr(dom_segid);
                    fprintf(file, "%sDomainId %d: Domain SegId 0x%08X (%s)\n", GetIndent(indent+2), slice.GetDomainId(), dom_segid, idstr.c_str());
                    domains_done.insert(slice.GetDomainId());
                }
            }
            std::vector<unsigned int> seg_ids;
            std::vector<std::set<int> > boards;
            it1 -> second -> StuffSegmentInfo(seg_ids, boards);
            fprintf(file, "%sNumber of hardware segments used = %lu\n", GetIndent(indent+1), seg_ids.size());
            for (ii = 0; ii < seg_ids.size(); ii++) {
                if (seg_ids[ii] != UTL_NULL_ID) {
                    std::string idstr = it1 -> second -> IdStr(seg_ids[ii]);
                    fprintf(file, "%s%2d: SegId 0x%08X (%s), Boards: ", GetIndent(indent+2), ii, seg_ids[ii], idstr.c_str());
                    bool done = false;
                    for (std::set<int>::iterator it2 = boards[ii].begin(); it2 != boards[ii].end(); ++it2) {
                        if (done)
                            fprintf(file, ", %2d", *it2);
                        else
                            fprintf(file, "%2d", *it2);
                        done = true;
                    }
                    fprintf(file, "\n");
                }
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
ResAllocatorSlice(ResAllocator &parent, int slice_index, const UTLDigitalSlice &slice) : 
			Parent(parent), SliceIndex(slice_index), Slice(slice), OverallConfig(NoPinConfig),
                        PinConfigs(), PeriodMap(*this), CCellInfo(), PinsExprId(-1), TransactionCount(1),
                        DIGHWInfo(), DIGHDInfo(), MasterPins(), MasterGroups(), IsDirty(true), PinConfigDirty(true), DisableComp(),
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
    for (ii = 0; ii < DIGHWInfo.size(); ii++)
        if (DIGHWInfo[ii] != NULL)
            delete DIGHWInfo[ii];
    DIGHWInfo.clear();
    for (ii = 0; ii < DIGHDInfo.size(); ii++)
        if (DIGHDInfo[ii] != NULL)
            delete DIGHDInfo[ii];
    DIGHDInfo.clear();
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
ResAllocator &ResAllocatorSlice::
GetParent() const
{
    return Parent;
}

UTLPatternNamespaceSupport ResAllocatorSlice::
GetNamespace() const
{
    return Parent.GetNamespace();
}

const char *ResAllocatorSlice::
GetParentName() const
{
    static string buffer;
    UTLPatternNamespaceSupport nis = Parent.GetNamespace();
    if (nis.Valid())
    {
        buffer = (const char *)nis.GetName();
        return buffer.c_str();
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
   
// Return Overall config for Resource Allocator
PinConfig ResAllocatorSlice::
GetConfig() const
{
    if (PinConfigDirty) {
        int overall = NoPinConfig;
        for (int pin = 0; pin < CCellInfo.size(); pin++)
            if (CCellInfo[pin] != NULL)
                overall |= CCellInfo[pin] -> GetConfig();
        ((ResAllocatorSlice *)this) -> OverallConfig = PinConfig(overall);
        ((ResAllocatorSlice *)this) -> PinConfigDirty = false;
    }
    return OverallConfig;
}

// Return config for specified pin
PinConfig ResAllocatorSlice::
GetPinConfig(int pin) const
{
    if ((pin >= 0) && (pin < CCellInfo.size()) && (CCellInfo[pin] != NULL))
       return CCellInfo[pin] -> GetConfig();
    return NoPinConfig;
}

// Submit CompositeCell based information, return wftaliasgroup  
int ResAllocatorSlice::
Submit(int wfcomp, int pin, const XS::XSCellRecord &info, const std::set<unsigned int> &gcells)
{
    if ((wfcomp >= 0) && (wfcomp < Parent.GetNumWFCompilers()) && (pin >= 0)) {
        if (pin >= CCellInfo.size())
            CCellInfo.resize(pin + 1, NULL);
        if (CCellInfo[pin] == NULL)
            CCellInfo[pin] = new RA_CCellInfo(pin, *this);
        IsDirty = true;
        PinConfigDirty = true;
        return CCellInfo[pin] -> Submit(wfcomp, info, gcells);
    }
    return -1;
}

// Unsubmit CompositeCell info by handle  
bool ResAllocatorSlice::
Unsubmit(int wfcomp, int pin, int wftaliasgroup)
{
    if ((wfcomp >= 0) && (wfcomp < Parent.GetNumWFCompilers())) {
        if ((pin >= 0) && (pin < CCellInfo.size()) && (CCellInfo[pin] != NULL)) {
            if (CCellInfo[pin] -> Unsubmit(wfcomp, wftaliasgroup)) {
                IsDirty = true;
                PinConfigDirty = true;
                return true;
            }
        }
    }
    return false;
}

// Submit period information 
void ResAllocatorSlice::
SubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname, const std::vector<UTL::Expression> &period, const std::vector<int> &wftableids, bool disable_compression)
{
    if ((wfcomp >= 0) && (wfcomp < Parent.GetNumWFCompilers()) && wftname.Valid()) {
        IsDirty = true;
        PeriodMap.Submit(wfcomp, wftname, period, wftableids);
        int wftnameid = wftname.GetID();
        if (wftnameid >= DisableComp.size())
            DisableComp.resize(wftnameid + 1);
        int offs = wfcomp / 32;
        if (offs >= DisableComp[wftnameid].size())
            DisableComp[wftnameid].resize(offs + 1, 0);
        int bit = 1 << (wfcomp & 0x1F);
        bool prev = DisableComp[wftnameid][offs] & bit ? true : false;
        if (disable_compression) {
            DisableComp[wftnameid][offs] |= bit;
            if (prev != disable_compression)
                SetPinsDirty(true, true);
        }
        else {
            DisableComp[wftnameid][offs] &= ~bit;
            if (prev != disable_compression)
                SetPinsDirty(true, false);
        }
    }
}

void ResAllocatorSlice::
SetPinsDirty(bool dirty, bool force_full)
{
    int pin;
    for (pin = 0; pin < DIGHWInfo.size(); pin++) {
        if (DIGHWInfo[pin] != NULL) {
            if (dirty)
                DIGHWInfo[pin] -> IsDirty = true;
            if (force_full)
                DIGHWInfo[pin] -> ForceFull = true;
        }
    }
    for (pin = 0; pin < DIGHDInfo.size(); pin++) {
        if (DIGHDInfo[pin] != NULL) {
            if (dirty)
                DIGHDInfo[pin] -> IsDirty = true;
            if (force_full)
                DIGHDInfo[pin] -> ForceFull = true;
        }
    }
}

// Unsubmit period  
bool ResAllocatorSlice::
UnsubmitPeriod(int wfcomp, const UTLWFTNameSupport &wftname)
{
    if ((wfcomp >= 0) && (wfcomp < Parent.GetNumWFCompilers()) && wftname.Valid()) {
        if (PeriodMap.Unsubmit(wfcomp, wftname)) {
            IsDirty = true;
            return true;
        }
    }
    return false;
}

// Submit DIG pin usage information
void ResAllocatorSlice::
SubmitPinInfo(WFCTypes type, int pin, int wfcomp, const XSWavesetInfo &info)
{
    switch(type) {
        case WFCT_DIGHW:
            if (pin >= DIGHWInfo.size())
                 DIGHWInfo.resize(pin + 1, NULL);
            if (DIGHWInfo[pin] == NULL)
                 DIGHWInfo[pin] = new RA_HWLTSMap(*this, pin);
            DIGHWInfo[pin] -> Submit(wfcomp, info);
            break;
        case WFCT_DIGHD:
            if (pin >= DIGHDInfo.size())
                 DIGHDInfo.resize(pin + 1, NULL);
            if (DIGHDInfo[pin] == NULL)
                 DIGHDInfo[pin] = new RA_HDLTSMap(*this, pin);
            DIGHDInfo[pin] -> Submit(wfcomp, info);
            break;
        default:
            break;
    }
}

// Unsubmit DIG pin usage information
void ResAllocatorSlice::
UnsubmitPinInfo(WFCTypes type, int pin, int wfcomp, unsigned int waveset_id)
{
    switch(type) {
        case WFCT_DIGHW:
            if ((pin < DIGHWInfo.size()) && (DIGHWInfo[pin] != NULL))
                DIGHWInfo[pin] -> Unsubmit(wfcomp, waveset_id);
            break;
        case WFCT_DIGHD:
            if ((pin < DIGHDInfo.size()) && (DIGHDInfo[pin] != NULL))
                DIGHDInfo[pin] -> Unsubmit(wfcomp, waveset_id);
            break;
        default:
            break;
    }
}

// Clear out CompositeCell and Period info for wfcompiler  
void ResAllocatorSlice::
Clear(int wfcomp)
{
    if ((wfcomp >= 0) && (wfcomp < Parent.GetNumWFCompilers())) {
        PeriodMap.Clear(wfcomp);
        for (int pin = 0; pin < DIGHWInfo.size(); pin++)
            if (DIGHWInfo[pin] != NULL)
                DIGHWInfo[pin] -> Clear(wfcomp);
        for (int pin = 0; pin < DIGHDInfo.size(); pin++)
            if (DIGHDInfo[pin] != NULL)
                DIGHDInfo[pin] -> Clear(wfcomp);
	WFCompHWModesMap.clear();
        IsDirty = true;
    }
}

// Submit pin HW mode usage information
void ResAllocatorSlice::
SubmitHWMode(int pin, int wfcomp, WFCHWModes hw_mode)
{
    WFCompHWModesMap[pin][wfcomp] = hw_mode; 
}

// Look if pin exists in WFCompHWModesMap, then loop through second dimension and count DIG and MSD to resolve hw mode
WFCHWModes ResAllocatorSlice::
GetHWMode(int pin) 
{
    int MSD = 0, DIG = 0;     
    auto pinItr = WFCompHWModesMap.find(pin);
    
    if (pinItr != WFCompHWModesMap.end()) { //pin found
        for (auto wfItr = (*pinItr).second.begin(); wfItr != (*pinItr).second.end(); ++wfItr) {
    	    if ((*wfItr).second == MSD_HW)
    		++MSD;
    	    else if ((*wfItr).second == DIG_HW)
    		++DIG;
        }
	return (DIG > MSD ? DIG_HW : MSD_HW);
    }
    else { throw std::runtime_error("Invalid Pin. Internal issue in XS::ResAllocatorSlice::GetHWMode");}
    
    return MSD_HW; 
}

// Get Master Pin assignment by pgid  
int ResAllocatorSlice::
GetMasterPin(int pin) const
{
    if ((pin >= 0) && (pin < MasterPins.size()))
        return MasterPins[pin];
    return -1;
}

// Get Master Pin Expression by pgid - Created as needed  
const UTL::Expression ResAllocatorSlice::
GetMasterPinExpr(int pin) const
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    if (ns.Valid() && (pin >= 0) && (pin < MasterPins.size())) {
        int master_pin = MasterPins[pin];
        if (master_pin >= 0) {		// is Valid if not negative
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
            { throw std::runtime_error("Internal issue 1 in XS::ResAllocatorSlice::GetMasterPinExpr"); }
        }
    }
    return UTL_VOID;
}

// This method will create a PinGroup Expression for all the pins in the Resource Allocator.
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
        if (PeriodMap.ExecPrep(CCellInfo) == false)
            status = false;
        int pin;
        for (pin = 0; pin < DIGHWInfo.size(); pin++)
            if ((MasterPins[pin] == pin) && (DIGHWInfo[pin] != NULL) && (DIGHWInfo[pin] -> ExecPrep(CCellInfo) == false))
                status = false;
        for (pin = 0; pin < DIGHDInfo.size(); pin++)
            if ((MasterPins[pin] == pin) && (DIGHDInfo[pin] != NULL) && (DIGHDInfo[pin] -> ExecPrep(CCellInfo) == false))
                status = false;
        if (status)
            IsDirty = false;
        TransactionCount++;
    }
    return status;
}

// Execute each section, load as needed into the hardware. At this point in time there is nothing
// directly updated by the ResourceAllocator on the X-Series. This method is supplied to insure
// the ExecPrep gets call and to make this structure similar to the other digital instruments.
bool ResAllocatorSlice::
Execute(int wfcomp)
{
    bool status = ExecPrep();
    return status;
}

// Get the assigned Period LTSA based of WFTName
int ResAllocatorSlice::
GetPeriodLTSA(const UTLWFTNameSupport &wftname) const
{
    const std::vector<int> &ptsas = PeriodMap.GetPLTSAs();
    int index = wftname.GetID();
    if (index < ptsas.size())
        return ptsas[index];
    return -1;
}

// Get global timesets assigned by WFTNameId  
const vector<int> &ResAllocatorSlice::
GetPeriodLTSA() const
{
    return PeriodMap.GetPLTSAs();
}

// Get LTSA assignment for specified information. 
// The DIG (VLSI) based solutions use a construct called WavesetId which is the combination
// of Data, Direction, and WFTAliasGroupId. Aliases that naturally compress together will naturally
// have the same WavesetId value.
int ResAllocatorSlice::
GetLTSA(WFCTypes type, int pin, int wfcomp, unsigned int waveset_id)
{
    PinConfig conf1 = PinConfig(1 << type);
    PinConfig conf2 = GetPinConfig(pin);
    if (conf1 & conf2) {
        if (type == WFCT_DIGHW) {
            int master_pin = MasterPins[pin];
            if ((master_pin >= 0) && (master_pin < DIGHWInfo.size()) && (DIGHWInfo[master_pin] != NULL))
                return DIGHWInfo[master_pin] -> GetLTSA(wfcomp, waveset_id);
        }
        else if (type == WFCT_DIGHD) {
            int master_pin = MasterPins[pin];
            if ((master_pin >= 0) && (master_pin < DIGHDInfo.size()) && (DIGHDInfo[master_pin] != NULL))
                return DIGHDInfo[master_pin] -> GetLTSA(wfcomp, waveset_id);
        }
    }
    return -1;
}


// Get the number of WFCompilers registered with parent
int ResAllocatorSlice::
GetNumWFCompilers() const
{
    return Parent.GetNumWFCompilers();
}

// MasterPin and associated Slave pins are calculated by comparing the information
// submitted by the WFCompilers. Because the ResourceAllocator makes this determination,
// any difference on any associated WFCompiler can cause fragmentation of the Master
// groups. The RA_CCellInfo information is used to determine equality based off the
// set of WFTAliasGroupIds used and the content in the XSCellRecord across the
// associated WFCompilers.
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
                    if ((CCellInfo[zz] != NULL) && (mpins[zz] < 0) && ((*CCellInfo[ii]) == (*CCellInfo[zz])))
                        mpins[zz] = ii;
                }
            }
        }
        if ((mpins.size() != MasterPins.size()) || (mpins != MasterPins)) {		// Master pins have changed
		// Clear any MasterGroup PinGroups so they are rebuilt
            for (ii = 0; ii < MasterGroups.size(); ii++) {
                if ((MasterGroups[ii] >= 0) && ((ii >= mpins.size()) || (mpins[ii] != ii)))
                    ns.ChangeLocalExpression(MasterGroups[ii], "");
            }
            MasterPins = mpins;
        }
        return status;
    }
    return false;
}

// Return my Transaction Count
unsigned int ResAllocatorSlice::
GetTransactionCount() const
{
    return TransactionCount;
}

bool ResAllocatorSlice::
GetDisableCompression(int wftref, int wfcomp) const
{
    if ((wftref >= 0) && (wftref < DisableComp.size())) {
        int offs = wfcomp / 32;
        int bit = 1 << (wfcomp & 0x1F);
        if (offs < DisableComp[wftref].size())
            return (DisableComp[wftref][offs] & bit) ? true : false;
    }
    return false;
}

void ResAllocatorSlice::
DebugDump(FILE *file, int indent) const
{
    UTLPatternNamespaceSupport ns = GetNamespace();
    fprintf(file, "%sXS::ResAllocatorSlice for Slice Index %d, DomainId %d, DataRatio %d: IsDirty = %s\n", 
       GetIndent(indent), SliceIndex, Slice.GetDomainId(), Slice.GetDataRatio(), IsDirty ? "true" : "false");
    int pin;
    fprintf(file, "%sMasterPin Usage:\n", GetIndent(indent+1));
    for (pin = 0; pin < CCellInfo.size(); pin++) {
        if (CCellInfo[pin] != NULL) {
            PinConfig config = CCellInfo[pin] -> GetConfig();
            if ((pin < MasterGroups.size()) && (MasterGroups[pin] >= 0)) {
                UTL::Expression ee = ns.GetLocalExpression(MasterGroups[pin]);
                fprintf(file, "%sPin %4d - PinConfig 0x%X - MasterPin %4d, MasterGroup %s\n", GetIndent(indent+2), 
                    pin, config, (pin < MasterPins.size()) ? MasterPins[pin] : -1, (const char *)ee.GetDisplayString());
            }
            else
                fprintf(file, "%sPin %4d - PinConfig 0x%X - MasterPin %4d\n", GetIndent(indent+2), pin, config, (pin < MasterPins.size()) ? MasterPins[pin] : -1);
        }
    }
    for (pin = 0; pin < CCellInfo.size(); pin++)
        if (CCellInfo[pin] != NULL)
            CCellInfo[pin] -> DebugDump(file, indent+1);
    PeriodMap.DebugDump(file, indent+1);
    for (pin = 0; pin < DIGHWInfo.size(); pin++)
        if (DIGHWInfo[pin] != NULL)
            DIGHWInfo[pin] -> DebugDump(file, indent+1);
    for (pin = 0; pin < DIGHDInfo.size(); pin++)
        if (DIGHDInfo[pin] != NULL)
            DIGHDInfo[pin] -> DebugDump(file, indent+1);
}

// ***************************************************************************** 
// RA_CCellInfo class
// This class stores the information submitted by the WFCompilers associated to the
// Parent ResAllocatorSlice. The information is submitted by WFTAliasGroupId and it
// contains all the information (XSCellRecord class) needed to numerically calculate 
// the MasterPins and to feed the resolver classes.
// It should be noted that this class is common for all hardware modes (MSD 16, MSD 32,
// DIG 16, DIG 32, etc.).

RA_CCellInfo::
RA_CCellInfo(int pgid, const ResAllocatorSlice &parent) : 
		Parent(parent), Pin(pgid), AliasMapId(UTL_NULL_ID), CellInfo(), GCellUsage(),
		IsDirty(true), TransactionCount(-1), ScanUsed(false), PatData()
{
    UTLPatternNamespaceSupport ns = parent.GetNamespace();
    if (ns.Valid()) {
        UTLAliasMapSupport amap = ns.GetAliasMap(pgid);
        if (amap.Valid())
            AliasMapId = amap.GetID();
    }
    if (AliasMapId == UTL_NULL_ID)
        { throw std::runtime_error("Internal issue 1 in XS::RA_CCellInfo::RA_CCellInfo"); }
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
Submit(int wfcomp, const XSCellRecord &info, const std::set<unsigned int> &gcells)
{
    if ((wfcomp >= 0) && (info.WFTAliasGroup >= 0) && (info.AliasUsage != 0)) {
        if (info.WFTAliasGroup >= CellInfo.size())
            CellInfo.resize(info.WFTAliasGroup + 1);
        if (wfcomp >= CellInfo[info.WFTAliasGroup].size())
            CellInfo[info.WFTAliasGroup].resize(wfcomp + 1);
        CellInfo[info.WFTAliasGroup][wfcomp] = info;
        std::set<unsigned int>::const_iterator it1;
        std::map<unsigned int, std::pair<int, std::set<int> > >::iterator it2;
        for (it1 = gcells.begin(); it1 != gcells.end(); ++it1) {
            it2 = GCellUsage.find(*it1);
            if (it2 == GCellUsage.end()) {
                std::pair<int, std::set<int> > temp;
                temp.first = info.WFTAliasGroup;
                temp.second.insert(wfcomp);
                GCellUsage[*it1] = temp;
            }
            else
                it2 -> second.second.insert(wfcomp);
        }
	IsDirty = true;
	PinConfigDirty = true;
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
        std::map<unsigned int, std::pair<int, std::set<int> > >::iterator it1;
        std::set<int>::iterator it2;
        for (it1 = GCellUsage.begin(); it1 != GCellUsage.end(); ++it1) {
            if (it1 -> second.first == wftaliasgroup) {
                it2 = it1 -> second.second.find(wfcomp);
                if (it2 != it1 -> second.second.end())
                    it1 -> second.second.erase(it2);
            }
        }
	IsDirty = true;
	PinConfigDirty = true;
        return true;
    }
     return false;
}


// Access to the assigned AliasMap
const UTLAliasMapSupport RA_CCellInfo::
GetAliasMap() const
{
    return UTLAliasMapSupport(AliasMapId);
}

static XSCellRecord XSCellNIL;

// Access to the XSCellRecords
const XSCellRecord &RA_CCellInfo::
GetInfo(int wfcomp, int wftaliasgroup) const
{
    if ((wftaliasgroup >= 0) && (wftaliasgroup < CellInfo.size()) && (wfcomp >= 0) && (wfcomp < CellInfo[wftaliasgroup].size()))
        return CellInfo[wftaliasgroup][wfcomp];
    return XSCellNIL;
}

// Access to the GCell usage information
const std::map<unsigned int, std::pair<int, std::set<int> > > &RA_CCellInfo::
GetGCellUsage()
{
    return GCellUsage;
}

// Get the largest WFTAliasGroupId for Pin
int RA_CCellInfo::
GetMaxWFTAliasGroup() const
{
    return CellInfo.size();
}

// will return true if this WFTAliasGroupId is used
bool RA_CCellInfo::
ValidWFTAliasGroup(int wftaliasgroup) const
{
    return ((wftaliasgroup > 0) && (wftaliasgroup < CellInfo.size()) && (CellInfo[wftaliasgroup].size() > 0)) ? true : false;
}


// Get the PinConfig for this CCell
PinConfig RA_CCellInfo::
GetConfig() const
{
    if (PinConfigDirty) {
        int pconfig = NoPinConfig;
        for (int ii = 0; ii < CellInfo.size(); ii++) {
            for (int wfc = 0; wfc < CellInfo[ii].size(); wfc++)
                if (CellInfo[ii][wfc].Valid())
                    pconfig |= CellInfo[ii][wfc].GetConfig();
        }
        ((RA_CCellInfo *)this) -> Config = PinConfig(pconfig);
        ((RA_CCellInfo *)this) -> PinConfigDirty = false;
        if ((Config & DIGWD) == 0)
            ((RA_CCellInfo *)this) -> IsDirty = false;
    }
    return Config;
}


void RA_CCellInfo::
UpdateLTSAMap(WFCTypes type, const std::vector<std::vector<std::map<char, int> > > &lookup)
{
// This routine distributes the GCell to LTS across all the pins within a Master Pin group for the
// DIG (VLSI) operation modes (both HW and HD). The Master Pin is all that is compiled so that all 
// pins in the group have the exact same assigments and thus their timing can be programmed using 
// a pin group in the MCL. The number of entries in the MCL can have a large impact on performance, 
// particularly in searches and characterization.  The issue is that the GCell identifiers can be 
// (and typically are) different per Pin for the same content (WFTRef / Alias). This is because the 
// identifiers are created based off a first come first serve basis. So the lookup variable passed in
// has a lookup per WFTAliasGroupId (unique per WFTRef and AliasMap group identifier), per Alias
// character. This removes the GCell identifier from the lookup.
    int num_wfcs = Parent.GetNumWFCompilers();
    if (type >= PatData.size())
       PatData.resize(type + 1);
    PatData[type].clear();
    PatData[type].resize(num_wfcs);
    UTLPatternNamespaceSupport ns = Parent.GetNamespace();
    XS_TimeSetLookup *ts_lookup = XS_TSLookupManager::Instance() -> GetTimeSetLookup(ns.GetID());
    std::set<int> sites;
    if ((Pin < Parent.DIGHWInfo.size()) && (Parent.DIGHWInfo[Pin] != NULL) && (Pin < Parent.DIGHDInfo.size()) && (Parent.DIGHDInfo[Pin] != NULL))
        xs_GetSpecificSites(Pin, sites, (type == WFCT_DIGHD) ? true : false);		// mixed modes
    std::map<unsigned int, std::pair<int, std::set<int> > >::iterator it1;
    for (it1 = GCellUsage.begin(); it1 != GCellUsage.end(); ++it1) {
        UTLGCellSupport gcell(it1 -> first);
        int wftagid = it1 -> second.first;
        if (gcell.Valid() && (wftagid >= 0) && (wftagid < lookup.size())) {
            char alias = gcell.GetAlias(Pin);
            int gcellid = gcell.GetCellId();
            std::set<int>::iterator it2;
            for (it2 = it1 -> second.second.begin(); it2 != it1 -> second.second.end(); ++it2) {
                if (*it2 < lookup[wftagid].size()) {
                    if (gcellid >= PatData[type][*it2].size())
                        PatData[type][*it2].resize(gcellid + 1, -1);
                    std::map<char, int>::const_iterator it3 = lookup[wftagid][*it2].find(alias);
                    if (it3 != lookup[wftagid][*it2].end()) {
                        PatData[type][*it2][gcellid] = it3 -> second;
                        if (ts_lookup != NULL)
                            ts_lookup -> SetLTSAddress((type == WFCT_DIGHD) ? EV_PIN_PEC_MODE_FX2_8CH : EV_PIN_PEC_MODE_4CH, Pin, gcell, it3 -> second, sites);
                    }
                }
            }
        }
    }
}


void RA_CCellInfo::
AddWFCellUsage(std::set<int> &wfcellids)
{
    for (int ii = 0; ii < CellInfo.size(); ii++)
        for (int wfc = 0; wfc < CellInfo[ii].size(); wfc++)
            if (CellInfo[ii][wfc].Valid() && (CellInfo[ii][wfc].WFRowId >= 0))
                 wfcellids.insert(CellInfo[ii][wfc].WFRowId);
}

bool RA_CCellInfo::
WFCellsCompatible(const std::vector<int> &wftref1, int wftref2, const std::map<int, int> &wfcell_map)
{
    std::set<int> wftags1, wftags2;
    for (int ii = 0; ii < CellInfo.size(); ii++) {
        if (CellInfo[ii].size() > 0) {
            WFTAliasGroupId wftag(ii);
            unsigned int wftref = wftag.GetWFTNameId();
            for (int zz = 0; zz < wftref1.size(); zz++)
                if (wftref1[zz] == wftref)
                    wftags1.insert(ii);
            if (wftref2 == wftref)
                wftags2.insert(ii);
        }
    }
    int nintersect = 0;
    for (auto it1 = wftags1.begin(); it1 != wftags1.end(); ++it1) {
        for (auto it2 = wftags2.begin(); it2 != wftags2.end(); ++it2) {
            int from = *it1;
            int to = *it2;
            int num = CellInfo[from].size();
            if (CellInfo[to].size() < num)
                num = CellInfo[to].size();
            for (int wfc = 0; wfc < num; wfc++) {
                if (CellInfo[from][wfc].Valid() && CellInfo[to][wfc].Valid()) {
                    nintersect++;
                    auto itx1 = wfcell_map.find(CellInfo[from][wfc].WFRowId);
                    auto itx2 = wfcell_map.find(CellInfo[to][wfc].WFRowId);
                    if ((itx1 != wfcell_map.end()) && (itx2 != wfcell_map.end()) && (itx1 -> second != itx2 -> second))
                        return false;
                }
            }
        }
    }
    return nintersect ? true : false;
}

static const char *xs_GetAliasChars(const UTLAliasMapSupport &amap, int alias_group_id, int64_t ausage)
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
    fprintf(file, "%sXS::RA_CCellInfo: Pin %d, AliasMap %d (%s), ScanUsed = %s, IsDirty = %s\n", 
        GetIndent(indent), Pin, AliasMapId, (const char *)amap.GetParentName(), ScanUsed ? "true" : "false", IsDirty ? "true" : "false");
    fprintf(file, "%sCellInfo\n", GetIndent(indent+1));
    for (int ii = 0; ii < CellInfo.size(); ii++) {
        if (CellInfo[ii].size() > 0) {
            WFTAliasGroupId wagid(ii);
            UTLWFTNameSupport wft(wagid.GetWFTNameId());
            fprintf(file, "%sWFTAGId %7d, WFTName %20s, AliasGroupId %d\n", GetIndent(indent+2), ii, (const char *)wft.GetName(), wagid.GetAliasGroupId());
            for (int zz = 0; zz < CellInfo[ii].size(); zz++) 
                if (CellInfo[ii][zz].Valid())
                    fprintf(file, "%sWFComp %4d, WFTRow %7d, LSBits %08X, Aliases %s\n", GetIndent(indent+3), zz,
                        CellInfo[ii][zz].WFRowId, CellInfo[ii][zz].LSBits, xs_GetAliasChars(amap, wagid.GetAliasGroupId(), CellInfo[ii][zz].AliasUsage));
        }
    }
    fprintf(file, "%sGCell Usage: Num GCells %lu\n", GetIndent(indent+1), GCellUsage.size());
    std::map<unsigned int, std::pair<int, std::set<int> > >::const_iterator it1;
    std::set<int>::const_iterator it2;
    for (it1 = GCellUsage.begin(); it1 != GCellUsage.end(); ++it1) {
        UTLGCellSupport gcell(it1 -> first);
        if (gcell.Valid() && (it1 -> second.second.empty() == false)) {
            fprintf(file, "%sGCell 0x%08X, %4d, WFTAliasGroup %4d: Used by WFCompiler/s: ", GetIndent(indent+2), it1 -> first, gcell.GetCellId(), it1 -> second.first);
            bool first = true;
            for (it2 = it1 -> second.second.begin(); it2 != it1 -> second.second.end(); ++it2) {
                if (first == false)
                    fprintf(file, ", ");
                fprintf(file, "%d", *it2); 
            }
            fprintf(file, "\n");
        }
    }
}

// ***************************************************************************** 

RA_PeriodMap::
RA_PeriodMap(ResAllocatorSlice &parent) : Parent(parent), Config(NoPinConfig), WFCUsed(), Periods(), WFTableUsage(), CompressionMap(), Assignments(), PMap(), WFTDirty(), IsDirty(true), Rule(RASameWFT), DashWFTRef(-1)
{
}

RA_PeriodMap::
~RA_PeriodMap()
{
}

// Submit Period Expressions for WFTName
void RA_PeriodMap::
Submit(int wfcomp, const UTLWFTNameSupport &wftname, const std::vector<UTL::Expression> &periods, const std::vector<int> &wftableids)
{
    unsigned int wftnameid = wftname.GetID();
    if (wftnameid >= Periods.size()) {
        Periods.resize(wftnameid + 1);
        WFTableUsage.resize(wftnameid + 1);
        WFTDirty.resize(wftnameid + 1, false);
    }
    if (wfcomp >= Periods[wftnameid].size()) {
        Periods[wftnameid].resize(wfcomp + 1);
        WFTableUsage[wftnameid].resize(wfcomp + 1);
    }
    if (wftname.GetName() == "-")
        DashWFTRef = wftname.GetID();
    else {
        Periods[wftnameid][wfcomp] = periods;
        Periods[wftnameid][wfcomp].resize(MaxPeriodValues, UTL_VOID);	// insure all entries are the same size
        WFTableUsage[wftnameid][wfcomp] = wftableids;
        WFTDirty[wftnameid] = true;
    }
    IsDirty = true;
}

// Unsubmit a WFTName
bool RA_PeriodMap::
Unsubmit(int wfcomp, const UTLWFTNameSupport &wftname)
{
    unsigned int wftnameid = wftname.GetID();
    if (wftnameid == DashWFTRef) {
        DashWFTRef = -1;
        IsDirty = true;
        return true;
    }
    else if ((wftnameid < Periods.size()) && (wfcomp < Periods[wftnameid].size()) && (Periods[wftnameid][wfcomp].size() > 0)) {
        Periods[wftnameid][wfcomp].clear();
        WFTableUsage[wftnameid][wfcomp].clear();
        WFTDirty[wftnameid] = true;
        IsDirty = true;
        return true;
    }
    return false;
}

// Clear all submissions for a specified wfcompiler
void RA_PeriodMap::
Clear(int wfcomp)
{
    for (int wft = 0; wft < Periods.size(); wft++) {
        if (wfcomp < Periods[wft].size()) {
            Periods[wft][wfcomp].clear();
            WFTableUsage[wft][wfcomp].clear();
        }
    }
    IsDirty = true;
}

// ***************************************************************************** 
// This table is indexed by the PinConfig enum so it assumes that MSDHW is bit 0, MSDHD is bit 1,
// DIGHW is bit 2, DIGHD is bit 3, and DIGHF is bit 4. Currently PinConfig does not contain the
// DIGHF bit because that implementation is not scheduled.

struct PLTSAStruct {
    bool IsGTS;
    int Num;
    int PTSA[64];
};

static PLTSAStruct PLTSAUsage[] = {
        { false,  0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW 
        { false, 64, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
        , 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63 } },
        // MSDHD 
        {  false, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD 
        {  false, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // DIGHW 
        { false, 64, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
        , 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63 } },
        // MSDHW DIGHW 
        { false, 64, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
        , 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63 } },
        // MSDHD DIGHW 
        {  false, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD DIGHW 
        {  false, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // DIGHD 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW DIGHD 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHD DIGHD 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD DIGHD 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // DIGHW DIGHD 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW DIGHW DIGHD 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHD DIGHW DIGHD 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD DIGHW DIGHD 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // DIGHF 
        {  true, 32, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW DIGHF 
        {  true, 32, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHD DIGHF 
        {  true, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61, 63
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD DIGHF 
        {  true, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61, 63
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // DIGHW DIGHF 
        {  true, 32, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW DIGHW DIGHF 
        {  true, 32, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHD DIGHW DIGHF 
        {  true, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61, 63
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD DIGHW DIGHF 
        {  true, 32, { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59, 61, 63
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // DIGHD DIGHF 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW DIGHD DIGHF 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHD DIGHD DIGHF 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD DIGHD DIGHF 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // DIGHW DIGHD DIGHF 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW DIGHW DIGHD DIGHF 
        {  true, 16, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHD DIGHW DIGHD DIGHF 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
        // MSDHW MSDHD DIGHW DIGHD DIGHF 
        {  true, 16, { 0, 2, 4, 6, 8, 10, 12, 14, 17, 19, 21, 23, 25, 27, 29, 31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }
};

// Prepare to Execute, get all software structures up to date
bool RA_PeriodMap::
ExecPrep(const std::vector<RA_CCellInfo *> &cell_info)
{
    if (IsDirty) {
        bool status = true;
        UTLPatternNamespaceSupport ns = Parent.GetNamespace();
        int num_wfcs = Parent.GetNumWFCompilers();
        PinConfig new_config = Parent.GetConfig();
        if (new_config != Config) {
            Assignments.clear();
            PMap.clear();
            Config = new_config;
        }
        WFCUsed.clear();
        WFCUsed.resize(num_wfcs, false);
        int wfc, ii;
		// Figure out overall WFCompiler usage
        for (wfc = 0; wfc < num_wfcs; wfc++)
            if (Parent.GetParent().GetWFCompiler(wfc) != NULL)
                WFCUsed[wfc] = true;
        std::vector<int> wft_usage(Periods.size(), 0);
		// Figure out num WFCompilers are using each WFT
        for (ii = 0; ii < Periods.size(); ii++) {
            if ((Periods[ii].size() > 0) && (Periods[ii].size() != num_wfcs)) {
                Periods[ii].resize(num_wfcs);					// Make it the same on all
                WFTableUsage[ii].resize(num_wfcs);
            }
            for (wfc = 0; wfc < Periods[ii].size(); wfc++)
                if (Periods[ii][wfc].size() > 0)
                    wft_usage[ii]++;
        }
        int wfts_used = 0;
        for (ii = 0; ii < wft_usage.size(); ii++)
            if (wft_usage[ii] > 0)
                wfts_used++;

        SetupCompressionMap(wft_usage, cell_info);
        if (wfts_used > 0) {
            if (Assignments.size() > 0)
                status = IncrementalResolve(cell_info, wfts_used, wft_usage);	// try not to have the Patterns recompile
            else
                status = FullResolve(cell_info, wfts_used, wft_usage);
        }
        return status;
    }
    return true;
}

static void xs_calc_wfcell_compression(std::map<int, int> &cell_map, const std::vector<RA_CCellInfo *> &cell_info)
{
		// Collect all the WFCellIds and compare each, assigning all unique WFCellIds to a unique number and
		// all compatible WFCellIds to the same number.
    cell_map.clear();
    std::set<int> cellids;
    for (int ii = 0; ii < cell_info.size(); ii++)
        if (cell_info[ii] != NULL)
            cell_info[ii] -> AddWFCellUsage(cellids);
    int cnt = 0;
    for (auto it1 = cellids.begin(); it1 != cellids.end(); ++it1) {
        bool found = false;
        for (auto it2 = cell_map.begin(); it2 != cell_map.end(); ++it2) {
            if (UTLCCellSupport::WFCellsCompatible(*it1, it2 -> first)) {
                cell_map[*it1] = it2 -> second;
                found = true;
                break;
            }
        }
        if (found == false)
            cell_map[*it1] = cnt++;
    }
}

void RA_PeriodMap::
SetupCompressionMap(const std::vector<int> &wft_usage, const std::vector<RA_CCellInfo *> &cell_info)
{
    CompressionMap.clear();
    CompressionMap.resize(wft_usage.size());
    int num_wfcs = Parent.GetNumWFCompilers();
    bool has_msd = (Config & (MSDHW | MSDHD)) ? true : false;
    std::map<int, int> WFCellMap;
    if (has_msd)
        xs_calc_wfcell_compression(WFCellMap, cell_info);
    int ii, zz, wfc;
    for (ii = 0; ii < wft_usage.size(); ii++)
        if (wft_usage[ii] > 0)
            CompressionMap[ii].resize(RANumRules, -1);
    std::vector<bool> done;
    std::vector<std::vector<int> > same_loc;
	// RANoComp rule - 1 to 1
    int cnt = 0;
    for (ii = 0; ii < wft_usage.size(); ii++)
        if (wft_usage[ii] > 0)
            CompressionMap[ii][RANoComp] = cnt++;

	// RASameWFT rule - look for same or subset WaveformTables reported
    done.resize(wft_usage.size(), false);
    for (ii = 0; ii < wft_usage.size(); ii++) {
        if ((wft_usage[ii] > 0) && (done[ii] == false)) {
            int loc = same_loc.size();
            CompressionMap[ii][RASameWFT] = loc;
            same_loc.push_back(std::vector<int>(1, ii));
            done[ii] = true;
            for (zz = ii + 1; zz < wft_usage.size(); zz++) {
                if (done[zz] == false) {
                    bool good = true;
                    int nintersect = 0;
                    for (wfc = 0; wfc < num_wfcs; wfc++) {
                        if ((WFTableUsage[ii].size() > 0) && (WFTableUsage[zz].size() > 0)) {
                            nintersect++;
                            if (Parent.GetDisableCompression(ii, wfc) || Parent.GetDisableCompression(zz, wfc) || (WFTableUsage[ii] != WFTableUsage[zz])) {
                                good = false;
                                break;
                            }
                        }
                    }
                    if (good && (nintersect > 0)) {
                        CompressionMap[zz][RASameWFT] = loc;
                        same_loc[loc].push_back(zz);
                        done[zz] = true;
                    }
                }
            }
        }
    }
	// RAMutualEx1 rule - look for mutual exclusive usage and compress accordingly
    std::vector<int64_t> usage(same_loc.size(), 0LL);
    for (ii = 0; ii < same_loc.size(); ii++) {
        for (zz = 0; zz < same_loc[ii].size(); zz++) {
            int wft = same_loc[ii][zz];
            for (wfc = 0; wfc < num_wfcs; wfc++) {
                if (WFTableUsage[wft][wfc].size() > 0)
                    usage[ii] |= (1LL << wfc);
            }
        }
    }
    for (ii = 0; ii < same_loc.size(); ii++) {
        if (usage[ii] != 0LL) {
            for (zz = 0; zz < same_loc[ii].size(); zz++)
                CompressionMap[same_loc[ii][zz]][RAMutualEx1] = ii;
            for (zz = ii + 1; zz < same_loc.size(); zz++) {
                if ((usage[zz] != 0LL) && ((usage[ii] & usage[zz]) == 0LL)) {	// mutual exclusive usage
                    for (int yy = 0; yy < same_loc[zz].size(); yy++)
                        CompressionMap[same_loc[zz][yy]][RAMutualEx1] = ii;
                    usage[ii] |= usage[zz];
                    usage[zz] = 0LL;
                }
            }
        }
    }
	// RAByValue rule - look for same content or subset Period values
    std::vector<std::vector<int> > by_value;
    done.clear();
    done.resize(same_loc.size(), false);
    for (ii = 0; ii < same_loc.size(); ii++) {
        if (done[ii] == false) {
            done[ii] = true;
            int loc = by_value.size();
            by_value.push_back(std::vector<int>(same_loc[ii]));
            int from = same_loc[ii][0];
            std::vector<int> from_list(1, from);
            int yy;
            for (yy = 0; yy < same_loc[ii].size(); yy++)
                CompressionMap[same_loc[ii][yy]][RAByValue] = loc;
            for (zz = ii + 1; zz < same_loc.size(); zz++) {
                if (done[zz] == false) {
                    int nintersect = 0;
                    bool good = true;
                    int to = same_loc[zz][0];
                    for (wfc = 0; wfc < num_wfcs; wfc++) {
                        if ((Periods[from][wfc].size() > 0) && (Periods[to][wfc].size() > 0)) {
                            for (int per = 0; per < MaxPeriodValues; per++) {
                                if (Periods[to][wfc][per].Valid()) {
                                    for (yy = 0; yy < from_list.size(); yy++) {
                                        if ((from_list[yy] < Periods.size()) && (wfc < Periods[from_list[yy]].size()) && (per < Periods[from_list[yy]][wfc].size()) && (Periods[from_list[yy]][wfc][per].Valid())) {
                                            nintersect++;
                                            if (Parent.GetDisableCompression(from, wfc) || Parent.GetDisableCompression(to, wfc) || (Periods[to][wfc][per].SameComposition(Periods[from_list[yy]][wfc][per]) == false)) {
                                                good = false;
                                                break; 
                                            }
                                            continue;		// Only need to check the first expression in this period type
                                        }
                                    }
                                }
                                if (good == false)
                                    break; 
                            }
                            if (good && has_msd) {		// need to check MSD pins for WFCell compatibility before allowing compression
                                for (int pin = 0; pin < cell_info.size(); pin++) {
                                    if ((cell_info[pin] != NULL) && (Parent.GetPinConfig(pin) & (MSDHW | MSDHD))) {
                                        if (cell_info[pin] -> WFCellsCompatible(from_list, to, WFCellMap) == false) {
                                            good = false;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (good && (nintersect > 0)) {
                        from_list.push_back(to);
                        done[zz] = true;
                        for (yy = 0; yy < same_loc[zz].size(); yy++) {
                            by_value[loc].push_back(same_loc[zz][yy]);
                            CompressionMap[same_loc[zz][yy]][RAByValue] = loc;
                        }
                    }
                }
            }
        }
    }
	// RAMutualEx2 rule - look for mutual exclusive usage and compress accordingly
    usage.clear();
    usage.resize(by_value.size(), 0LL);
    for (ii = 0; ii < by_value.size(); ii++) {
        for (zz = 0; zz < by_value[ii].size(); zz++) {
            int wft = by_value[ii][zz];
            for (wfc = 0; wfc < num_wfcs; wfc++) {
                if (Periods[wft][wfc].size() > 0)
                    usage[ii] |= (1LL << wfc);
            }
        }
    }
    for (ii = 0; ii < by_value.size(); ii++) {
        if (usage[ii] != 0LL) {
            for (zz = 0; zz < by_value[ii].size(); zz++)
                CompressionMap[by_value[ii][zz]][RAMutualEx2] = ii;
            for (zz = ii + 1; zz < by_value.size(); zz++) {
                if ((usage[zz] != 0LL) && ((usage[ii] & usage[zz]) == 0LL)) {	// mutual exclusive usage
                    for (int yy = 0; yy < by_value[zz].size(); yy++)
                        CompressionMap[by_value[zz][yy]][RAMutualEx2] = ii;
                    usage[ii] |= usage[zz];
                    usage[zz] = 0LL;
                }
            }
        }
    }
}

bool RA_PeriodMap::
IncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info, int num_wfts, const std::vector<int> &wft_usage)
{
// This routine attempts to resolve new incrementally added data without moving the allocation of anything that has
// not changed. This is needed because the changes can cause Patterns to need reloading which can result in minutes
// to the customer.
    UTLPatternNamespaceSupport ns = Parent.GetNamespace();
    struct PLTSAStruct &conf = PLTSAUsage[Config];
    int ii, wfc, cnt = 0;
    std::vector<std::vector<unsigned int> > pmap(PMap);
    std::vector<int> assignments(Assignments);
	// Run down the WFTDirty flags and uncompress all dirty existing entries in pmap.  Also add all 
	// additions and remove all deletions from pmap.
    std::vector<int> open_slots;
    for (ii = 0; ii < pmap.size(); ii++) {
        bool wft_found = false;
        std::vector<std::vector<unsigned int> > new_wft;
        bool is_dirty = false;
        for (cnt = 0; cnt < pmap[ii].size(); cnt++) {
            if (WFTDirty[pmap[ii][cnt]]) {
                is_dirty = true;
                break;
            }
        }
        if (is_dirty) {
            for (cnt = 0; cnt < pmap[ii].size(); cnt++) {
                int wftnameid = pmap[ii][cnt];
                bool empty = true;
			// See if this WFT is now empty or not
                for (wfc = 0; wfc < Periods[wftnameid].size(); wfc++) {
                    if (Periods[wftnameid][wfc].size() > 0) {
                        empty = false;
                        break;
                    }
                }
                if (empty) {
                    Periods[wftnameid].clear();          
                    pmap[ii][cnt] = -1;		// mark for delete                    
                    assignments[wftnameid] = -1;
                }
                else {
                    if (new_wft.empty())
                        new_wft.push_back(std::vector<unsigned int>(1, wftnameid));
                    else {
                        bool found = false;
                        for (int zz = 0; zz < new_wft.size(); zz++) {
                            if (CompressionMap[wftnameid][Rule] == CompressionMap[new_wft[zz][0]][Rule]) {
                                new_wft[zz].push_back(wftnameid);
                                found = true;
                                break;
                            }
                        }
                        if (found == false)
                            new_wft.push_back(std::vector<unsigned int>(1, wftnameid));
                    }
                }
            }
            if (new_wft.empty()) {
                pmap[ii].clear();
                open_slots.push_back(ii);
            }
            else {
                int pick = 0, pick_num = 1, zz;
                for (zz = 0; zz < new_wft.size(); zz++) {		// find the group with the largest number of wfts in it, pick it to remain in this location
                    if (new_wft[zz].size() > pick_num) {
                        pick = zz;
                        pick_num = new_wft[zz].size();
                    }
                }
                pmap[ii] = new_wft[pick];
                for (zz = 0; zz < new_wft[pick].size(); zz++)
                    WFTDirty[new_wft[pick][zz]] = false;
                for (int gr = 0; gr < new_wft.size(); gr++) {
                if (gr != pick) {
                        bool found = false;
                        for (int yy = 0; yy < pmap.size(); yy++) {
                            if ((pmap[yy].size() > 0) && (yy != ii)) {
                                if (CompressionMap[new_wft[gr][0]][Rule] == CompressionMap[pmap[yy][0]][Rule]) {
                                    for (zz = 0; zz < new_wft[gr].size(); zz++) {
                                        pmap[yy].push_back(new_wft[gr][zz]);
                                        WFTDirty[new_wft[gr][zz]] = false;
                                        assignments[new_wft[gr][zz]] = (yy < (sizeof(conf.PTSA)/sizeof(conf.PTSA[0]))) ? conf.PTSA[yy] : -1;
                                    }
                                    found = true;
                                    break;
                                }
                            }
                        }
                        if (found == false) {
                            int loc = pmap.size();
                            if (open_slots.size() > 0) {
                                loc = open_slots.back();
                                open_slots.pop_back();
                            }
                            if (loc >= pmap.size())
                                pmap.resize(loc + 1);
                            pmap[loc] = new_wft[gr];
                            for (zz = 0; zz < new_wft[gr].size(); zz++) {
                                WFTDirty[new_wft[gr][zz]] = false;
                                assignments[new_wft[gr][zz]] = (loc < (sizeof(conf.PTSA)/sizeof(conf.PTSA[0]))) ? conf.PTSA[loc] : -1;
                            }
                        }
                    }
                }
            }
        }
    }
	// Add any additions found
    for (ii = 0; ii < WFTDirty.size(); ii++) {
        if (WFTDirty[ii]) {
            if ((ii >= CompressionMap.size()) || (CompressionMap[ii].size() == 0)) {	// means this WFT went away
                WFTDirty[ii] = false;
                continue;
            }
            int loc = pmap.size();
            for (int zz = 0; zz < pmap.size(); zz++) {
                if ((pmap[zz].size() > 0) && (CompressionMap[pmap[zz][0]][Rule] == CompressionMap[ii][Rule])) {
                    loc = zz;
                    break;
                } 
            }
            if (loc >= pmap.size())
                pmap.resize(loc + 1);
            pmap[loc].push_back(ii);
            if (ii >= assignments.size())
                assignments.resize(ii + 1, -1);
            assignments[ii] = (loc < (sizeof(conf.PTSA)/sizeof(conf.PTSA[0]))) ? conf.PTSA[loc] : -1;
            WFTDirty[ii] = false;
        }
    }
	// if needed, try a full resolve so all the holes are filled and the Rule can possibly be upgraded
    int num_period_ts = ((DashWFTRef >= 0) && (conf.Num > 63)) ? 63 : conf.Num;		// Need to protect PLTSA 63 for Period DASH functionality
    if (pmap.size() > num_period_ts)
        return FullResolve(cell_info, num_wfts, wft_usage);
    if (DashWFTRef >= 0) {
        if (DashWFTRef >= assignments.size())
            assignments.resize(DashWFTRef + 1, -1);
        assignments[DashWFTRef] = 63;		// WFTRef 63 defined by hardware
    }
	// if we get to here, we succeeded with the incremental update
	// Compare Assignments to assignments and mark changed WFTRefs for reload
    UTLDigitalSlice slice = Parent.GetSlice();
    XS_TimeSetLookup *ts_lookup = XS_TSLookupManager::Instance() -> GetTimeSetLookup(ns.GetID());

    bool mappingModified = false;
    for (ii = 0; ii < assignments.size(); ii++) {
        if (assignments[ii] >= 0) {
            if (ii < Assignments.size()) {
                if (assignments[ii] != Assignments[ii]) {
                    if (ts_lookup != NULL)
                        ts_lookup -> SetPeriodLTSAddress(ii, slice, assignments[ii]);
                    if (Assignments[ii] != -1)
                        // existing period timeset was modified.
                        mappingModified = true;
                }
            }
            else  {
                // adding a entry for a new period timeset that was not used by any exiting patterns.
                if (ts_lookup != NULL)
                    ts_lookup -> SetPeriodLTSAddress(ii, slice, assignments[ii]);
            }
        }
    }

    if (mappingModified)
        Parent.IncPatternDataTransactionCount();

	// Just reassign all the GCell content for MSD modes
    if (Config & (MSDHW | MSDHD)) {
        int npins = Parent.GetNumPins();
        for (int pin = 0; pin < npins; pin++) {
            if ((Parent.GetPinConfig(pin) & (MSDHW | MSDHD)) && (pin < cell_info.size()) && (cell_info[pin] != NULL)) {
                std::vector<std::set<int> > sites;
                std::vector<EV_PIN_PEC_MODE_DATA> modes;
                xs_GetSpecificSites(pin, modes, sites);
                std::set<unsigned int> gcells;
                const std::map<unsigned int, std::pair<int, std::set<int> > > &gcell_usage = cell_info[pin] -> GetGCellUsage();
                std::map<unsigned int, std::pair<int, std::set<int> > >::const_iterator it1;
                for (it1 = gcell_usage.begin(); it1 != gcell_usage.end(); ++it1) {
                    if ((it1 -> second.first >= 0) && (it1 -> second.second.empty() == false))
                        gcells.insert(it1 -> first);
                }
                UTLAliasMapSupport amap = cell_info[pin] -> GetAliasMap();
                std::set<unsigned int>::iterator it2;
                for (it2 = gcells.begin(); it2 != gcells.end(); ++it2) {
                    UTLGCellSupport gcell(*it2);
                    if (gcell.Valid()) {
                        const MSDValidAlias &valid_alias = MSDAliasGroup::GetValidAliasByAlias(amap.GetID(), gcell.GetAlias(pin));
                        if (valid_alias.Event != MSD_InvalidEvent) {
                            int pattern_data = valid_alias.PatData | valid_alias.PatSelect;
                            for (int ii = 0; ii < modes.size(); ii++)
                                ts_lookup -> SetLTSAddress(modes[ii], pin, gcell, pattern_data, sites[ii]);
                        }
                    }
                }
            }
        }
    }
	// Clean up 
    PMap = pmap;
    Assignments = assignments;
    for (ii = 0; ii < WFTDirty.size(); ii++)
        WFTDirty[ii] = false;
    IsDirty = false;
    return true;
}

RACompressionRules xs_pick_rule(int num_pers, const std::vector<std::vector<int> > &comp_map, bool using_gts, bool min_compression, const ResAllocatorSlice &wfc_slice)
{
    std::vector<std::set<int> > usage(RANumRules);
    int ii, rule;
    for (ii = 0; ii < comp_map.size(); ii++) {
        if (comp_map[ii].size() > 0) {
            for (rule = 0; rule < RANumRules; rule++)
                if (comp_map[ii][rule] >= 0)
                    usage[rule].insert(comp_map[ii][rule]);
        }
    }
    int max_rules = using_gts ? RAMutualEx1 : RAMutualEx2;
    if (min_compression) {
        int chosen_rule = RANumRules;
        for (rule = 0; rule <= max_rules; rule++) {
            if (usage[rule].size() <= num_pers) {
                chosen_rule = rule;
                break;
            }
        }
        if (chosen_rule == RANumRules)
            return RACompressionRules(max_rules);		// It's going to error due to usage
        if (chosen_rule > RAMutualEx1) {			// Warn user that all compression was not disabled. Compression by same WFT should not be an issue because WFTable expressions are used for variance
            char buff[4096];
            sprintf(buff, "Pattern Namespace %s was unable to make the timing fit with compression disabled so the timing was compressed. You may encounter errors during characterization on this Pattern Namespace due to this.", (const char *)wfc_slice.GetParentName());
            UTL_ReportWarning(buff);
        }
        return RACompressionRules(chosen_rule);
    }
    return RACompressionRules(max_rules);		// if we get here, it's going to fail, give them the best stats
}

bool RA_PeriodMap::
FullResolve(const std::vector<RA_CCellInfo *> &cell_info, int num_wfts, const std::vector<int> &wft_usage)
{
// We get here on the first resolve and when atomic incremental changes are made. This blasts everything and
// does the resolve from scratch.
    bool status = true;
    UTLPatternNamespaceSupport ns = Parent.GetNamespace();
    struct PLTSAStruct &conf = PLTSAUsage[Config];
    int ii, wfc, num_pers = 0, cnt = 0;
    std::vector<std::vector<unsigned int> > pmap(num_wfts);
    std::vector<int> assignments(wft_usage.size(), -1);
    Rule = xs_pick_rule(conf.Num, CompressionMap, conf.IsGTS, UTLTestProgSupport::GetDisableAllCompression(), Parent);
	// Make an initial pass and do first come, first serve assignments
    for (ii = 0; ii < wft_usage.size(); ii++) {
        if ((wft_usage[ii] > 0) && (assignments[ii] < 0)) {
            pmap[cnt].push_back(ii);
            assignments[ii] = conf.PTSA[cnt];
            num_pers++;
            for (int zz = ii + 1; zz < wft_usage.size(); zz++) {
                if ((wft_usage[zz] > 0) && (assignments[zz] < 0) && (CompressionMap[ii][Rule] == CompressionMap[zz][Rule])) {
                    pmap[cnt].push_back(zz);
                    assignments[zz] = conf.PTSA[cnt];
                    num_pers++;
                }
            }
            cnt++;
        }
    }
    int num_period_ts = ((DashWFTRef >= 0) && (conf.Num > 63)) ? 63 : conf.Num;		// Need to protect PLTSA 63 for Period DASH functionality
    if (pmap.size() > num_period_ts) {
        char buff[4096];
        sprintf(buff, "Pattern Namespace %s%s: Unable to compress Period usage to current configuration of %d periods.\nUsage: %d uncompressed periods, %lu compressed periods.", 
                (const char *)ns.GetName(), GetSliceStr(Parent.GetSlice(), ns), num_period_ts, num_pers, pmap.size());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
        status = false;
    }
    if (status) {
        if (DashWFTRef >= 0) {
            if (DashWFTRef >= assignments.size())
                assignments.resize(DashWFTRef + 1, -1);
            assignments[DashWFTRef] = 63;		// WFTRef 63 defined by hardware
        }
        PMap = pmap;
        Assignments = assignments;
        UTLDigitalSlice slice = Parent.GetSlice();
        XS_TimeSetLookup *ts_lookup = XS_TSLookupManager::Instance() -> GetTimeSetLookup(ns.GetID());
        if (ts_lookup != NULL) {
            for (ii = 0; ii < Assignments.size(); ii++)
                if (Assignments[ii] >= 0)
                    ts_lookup -> SetPeriodLTSAddress(ii, slice, Assignments[ii]);
        }    
	// Just reassign all the GCell content for MSD modes
        if (Config & (MSDHW | MSDHD)) {
            int npins = Parent.GetNumPins();
            for (int pin = 0; pin < npins; pin++) {
                if ((Parent.GetPinConfig(pin) & (MSDHW | MSDHD)) && (pin < cell_info.size()) && (cell_info[pin] != NULL)) {
                    std::vector<std::set<int> > sites;
                    std::vector<EV_PIN_PEC_MODE_DATA> modes;
                    xs_GetSpecificSites(pin, modes, sites);
                    std::set<unsigned int> gcells;
                    const std::map<unsigned int, std::pair<int, std::set<int> > > &gcell_usage = cell_info[pin] -> GetGCellUsage();
                    std::map<unsigned int, std::pair<int, std::set<int> > >::const_iterator it1;
                    for (it1 = gcell_usage.begin(); it1 != gcell_usage.end(); ++it1) {
                        if ((it1 -> second.first >= 0) && (it1 -> second.second.empty() == false))
                            gcells.insert(it1 -> first);
                    }
                    UTLAliasMapSupport amap = cell_info[pin] -> GetAliasMap();
                    std::set<unsigned int>::iterator it2;
                    for (it2 = gcells.begin(); it2 != gcells.end(); ++it2) {
                        UTLGCellSupport gcell(*it2);
                        if (gcell.Valid()) {
                            const MSDValidAlias &valid_alias = MSDAliasGroup::GetValidAliasByAlias(amap.GetID(), gcell.GetAlias(pin));
                            if (valid_alias.Event != MSD_InvalidEvent) {
                                int pattern_data = valid_alias.PatData | valid_alias.PatSelect;
                                for (int ii = 0; ii < modes.size(); ii++)
                                    ts_lookup -> SetLTSAddress(modes[ii], pin, gcell, pattern_data, sites[ii]);
                            }
                        }
                    }
                }
            }
        }
        for (ii = 0; ii < WFTDirty.size(); ii++)
            WFTDirty[ii] = false;
        IsDirty = false;
    }
    return status;
}


// Get global timesets assigned by WFTNameId
const std::vector<int> &RA_PeriodMap::
GetPLTSAs() const
{
    return Assignments;
}

static const char *xs_ClockNames[] = { "T0", "C0", "C1", "C2", "C3" };

void RA_PeriodMap::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sRA_PeriodMap - Config 0x%X, NumWFTNameIds %lu, DashWFTRef %d\n", GetIndent(indent), Config, Periods.size(), DashWFTRef);
    int num_wfcs = Parent.GetNumWFCompilers();
    std::vector<std::string> wfc_names(num_wfcs);
    int wfc;
    for (wfc = 0; wfc < num_wfcs; wfc++) {
        const WFCompiler *compiler = Parent.GetParent().GetWFCompiler(wfc);
        if (compiler != NULL) {
            UTLWFCompilerSupport genwfc = compiler -> GetGenericCompiler();
            if (genwfc.Valid())
                wfc_names[wfc] = (const char *)genwfc.GetParentName();
        }
    }
    for (int wft = 0; wft < Assignments.size(); wft++) {
        if ((Periods[wft].size() > 0) || ((DashWFTRef >= 0) && (wft == DashWFTRef))) {
            UTLWFTNameSupport wftname(wft);
            if (wftname.Valid()) {
                fprintf(file, "%sPeriods for WFTName %-20s, GTS %d:\n", GetIndent(indent+1), (const char *)wftname.GetName(), (wft < Assignments.size()) ? Assignments[wft] : -1);
                for (int wfc = 0; wfc < Periods[wft].size(); wfc++) {
                    if (Periods[wft][wfc].size() > 0) {
                        fprintf(file, "%s%s:\n", GetIndent(indent+2), wfc_names[wfc].c_str()); 
                        for (int ii = 0; ii < Periods[wft][wfc].size(); ii++)
                            if (Periods[wft][wfc][ii].Valid())
                                fprintf(file, "%s%s = %s\n", GetIndent(indent+3), xs_ClockNames[ii], (const char *)Periods[wft][wfc][ii].GetDisplayString());
                    }
                }
            }
        }
    }
}

// ***************************************************************************** 
// RA_HWLTSMap class
// DIG (VLSI) 16 pin mode resolve. Each DIGHW WFCompiler AliasMap will report their
// usage per WavesetId (Data, Direction, and WFTAliasGroupId) and associate a small
// class of information (XSWavesetInfo) that describes GCell usage and Attributes
// indicating Scan, DSP send, and REG send usage for special resolve handling. Given
// those factors this class will resolve each MasterPin and attempt to make it fit
// into the 64 Wavesets available in this mode.
// The default behavior is to compress WaveformTable Rows together (happens when user
// uses Inheritance) and only compress by value when usage is greater than can be
// handled. That decision is made in the SetupCompressionMap() method.

RA_HWLTSMap::
RA_HWLTSMap(ResAllocatorSlice &parent, int pin) : Parent(parent), Pin(pin),
                                                  Data(), Assignments(), LTSAs(), VMap(), DirtyFlags(), CompressionMap(), IsDirty(false), ForceFull(true)
{
}

RA_HWLTSMap::
~RA_HWLTSMap()
{
    Data.clear();
    LTSAs.clear();
}

// Submit pin information, return data key
int RA_HWLTSMap::
Submit(int wfcomp, const XSWavesetInfo &info)
{
    int num_wfc = Parent.GetParent().GetNumWFCompilers();
    if ((wfcomp >= 0) && (wfcomp < num_wfc) && info.Valid()) {
        unsigned int waveset_id = (int)info.Waveset;
        std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = Data.find(waveset_id);
        if ((it1 == Data.end()) || (it1 -> second.size() < num_wfc)) {
            Data[waveset_id].resize(num_wfc);
            it1 = Data.find(waveset_id);
        }
        if (info != it1 -> second[wfcomp]) {
            it1 -> second[wfcomp] = info;
            std::map<unsigned int, int>::iterator it2 = Assignments.find(waveset_id);
            if ((it2 != Assignments.end()) && (it2 -> second >= 0) && (it2 -> second < DirtyFlags.size()))
                DirtyFlags[it2 -> second] = true;
            IsDirty = true;
        }
        return waveset_id;
    }
    return -1;
}

// Unsubmit a WFTName
bool RA_HWLTSMap::
Unsubmit(int wfcomp, unsigned int waveset_id)
{
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = Data.find(waveset_id);
    if ((it1 != Data.end()) && (wfcomp < it1 -> second.size()) && it1 -> second[wfcomp].Valid()) {
        it1 -> second[wfcomp].Zap();
        bool do_remove = true;
        for (int ii = 0; ii < it1 -> second.size(); ii++)
            if (it1 -> second[ii].Valid())
                do_remove = false;
        if (do_remove)
            Data.erase(it1);
        std::map<unsigned int, int>::iterator it2 = Assignments.find(waveset_id);
        if ((it2 != Assignments.end()) && (it2 -> second >= 0) && (it2 -> second < DirtyFlags.size())) {
            DirtyFlags[it2 -> second] = true;
            if (do_remove)
                it2 -> second = -1;
        }
        IsDirty = true;
        return true;
    }
    return false;
}

// Clear all submissions for a specified wfcompiler
void RA_HWLTSMap::
Clear(int wfcomp)
{
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1;
    for (it1 = Data.begin(); it1 != Data.end(); ++it1)
        if ((wfcomp < it1 -> second.size()) && (it1 -> second[wfcomp].Valid()))
            Unsubmit(wfcomp, (int)(it1 -> second[wfcomp].Waveset));
}

const int DIGHW_NumWavesets = 64;

// Prepare to Execute, get all software structures up to date
bool RA_HWLTSMap::
ExecPrep(const std::vector<RA_CCellInfo *> &cell_info)
{
    if (IsDirty) {
        if ((ForceFull == false) && (Assignments.size() > 0))
            return IncrementalResolve(cell_info);
        else
            return FullResolve(cell_info, UTLTestProgSupport::GetDisableAllCompression());
    }
    return true;
}

static bool xs_FindDualLocation(const std::vector<int> &usage, const std::vector<std::vector<unsigned int> > &group, std::vector<int> &lts, int num = DIGHW_NumWavesets)
{
    WavesetId wsid1(group[0][0]);
    lts.clear();
    lts.resize(group.size());
    if (group.size() == 2) {
        WavesetId wsid2(group[1][0]);
        int data1 = wsid1.GetData();
        int data2 = wsid2.GetData();
        if ((data1 >= 0) && (data2 >= 0)) {
            lts[0] = data1 & 1;
            lts[1] = data2 & 1;
        }
        else if (data1 >= 0) {
            int loc = data1 & 1;
            lts[0] = loc;
            lts[1] = (~loc & 1);
        }
        else if (data2 >= 0) {
            int loc = data2 & 1;
            lts[1] = loc;
            lts[0] = (~loc & 1);
        }
    }
    else {
        int data1 = wsid1.GetData();
        lts[0] = data1 & 1;
    }
    int usage_size = usage.size() & 0xFFFFFFFE;		// Need modulo 2 slots
    if (usage_size > num)
        usage_size = num;
    int ii;
    for (ii = 0; ii < usage.size(); ii += 2) {
        bool good = true;
        for (int zz = 0; zz < lts.size(); zz++) {
            if ((lts[zz] >= 0) && (usage[ii + lts[zz]] >= 0)) {
                good = false;
                break;
            }
        }
        if (good) {
            for (int zz = 0; zz < lts.size(); zz++)
                if (lts[zz] >= 0)
                    lts[zz] += ii;
            return true;
        }
    }
		// If we get here, we need to just fill open slots
    int cnt = 0, zz;
    for (ii = 0; ii < usage.size(); ii += 2) {
        if (usage[ii] < 0) {
            for (zz = cnt; zz < lts.size(); zz++) {
                if (lts[zz] >= 0) {
                    lts[zz] = ii;
                }
            }
            cnt = zz + 1;
            if (cnt >= lts.size())
                return true;
        }
    }
    if (usage.size() < num) {
        int offs = (usage.size() + 1) & 0xFFFFFFFE;
        for (ii = 0; ii < lts.size(); ii++)
            if (lts[ii] >= 0)
                lts[ii] += offs;
        return true;
    }
    return xs_FindDualLocation(usage, group, lts, num * 2);	// let it allocate above the limit, the error will be caught by the caller
}

static int xs_FindQuadLocation(const std::vector<int> &usage, const std::vector<std::vector<unsigned int> > &group, std::vector<int> &orders)
{
    int ii, zz;
	// First sort the group by data and not data
    std::vector<unsigned int> has_data;
    std::vector<unsigned int> no_data;
    for (ii = 0; ii < group.size(); ii++) {
        int data = WavesetId(group[ii][0]).GetData();
        if (data >= 0) {
            int loc = (data >= 256) ? (2 + (data & 1)) : (data & 1);
            if (loc >= has_data.size())
                has_data.resize(loc + 1, -1);
            has_data[loc] = ii;
        }
        else
            no_data.push_back(ii);
    }
	// Second make the one of four slot assignments and place them into the orders variable
    orders.clear();
    orders.resize(group.size(), -1);
    std::vector<bool> slot_used(4, false);
    int start = (has_data.size() > 2) ? (((has_data[0] >= 0) || (has_data[1] >= 0)) ? 0 : 2) : 0;	// want to put 256/257 data in zero if there is no 0/1 data
    for (ii = start; ii < has_data.size(); ii++) {
        int loc = ii - start;
        slot_used[loc] = true;
        orders[has_data[ii]] = loc;
    }
    for (ii = 0; ii < no_data.size(); ii++) {
        for (zz = 0; zz < slot_used.size(); zz++) {
            if (slot_used[zz] == false) {
                orders[no_data[ii]] = zz;
                slot_used[zz] = true;
                break;
            }
        }
    }
	// Third make the slot allocation within the full array
    int usage_size = usage.size() & 0xFFFFFFFC;		// Need modulo 4 slots
    for (int base = 0; base < usage.size(); base += 4) {
        bool good = true;
        for (ii = 0; ii < usage.size(); ii++) {
            if ((orders[ii] >= 0) && (usage[ii + base] >= 0)) {
                good = false;
                break;
            }
        }
        if (good)
            return base;
    }
    return (usage.size() + 3) & 0xFFFFFFFC;		// Return the next slot up
}

static void xs_FoldTogether(std::vector<std::vector<unsigned int> > &group, const std::vector<unsigned int> &new_ids)
{
    for (int ii = 0; ii < new_ids.size(); ii++) {
        bool found = false;
        for (int zz = 0; zz < group.size(); zz++) {
            if (std::count(group[zz].begin(), group[zz].end(), new_ids[ii]) > 0) {
                found = true;
                break;
            }
        }
        if (found == false) {
            std::vector<unsigned int> temp(1, new_ids[ii]);
            group.push_back(temp);
        }
    }
}

bool RA_HWLTSMap::
IncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info)
{
    UTLPatternNamespaceSupport ns = Parent.GetNamespace();
    bool mappingModified = false;
    if (ns.Valid()) {
		// The following behavior is temporary until the incremental implementation can be done
        int num_wfc = Parent.GetParent().GetNumWFCompilers();
        std::map<unsigned int, int> assignments(Assignments);
        bool status = FullResolve(cell_info, UTLTestProgSupport::GetDisableAllCompression());					// Assignments will get populated in this call
        std::map<unsigned int, int>::iterator it1, it2;
        for (it1 = assignments.begin(); it1 != assignments.end(); ++it1) {
            it2 = Assignments.find(it1 -> first);
            if ((it2 != Assignments.end()) && (it1 -> second != it2 -> second)) {	// data value got relocated
                std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it3 = Data.find(it1 -> first);
                if (it3 != Data.end()) {
                    std::set<unsigned int> gcells_done;
                    for (int ii = 0; ii < it3 -> second.size(); ii++) {
                        if (it3 -> second[ii].Valid()) {
                            for (std::set<unsigned int>::iterator it4 = it3 -> second[ii].GCells.begin(); it4 != it3 -> second[ii].GCells.end(); ++it4) {
                                if (gcells_done.find(*it4) == gcells_done.end()) {
                                    mappingModified = true;
                                    gcells_done.insert(*it4);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (mappingModified)
            Parent.IncPatternDataTransactionCount();
        return status;
    }
    return false;
}

bool RA_HWLTSMap::
FullResolve(const std::vector<RA_CCellInfo *> &cell_info, bool min_comp)
{
// This routine will resolve all the inputs to the bank of 64 wavesets. The hardware has the following
// requirements for waveset (LTSA) assignments:
// 	Scan out (quad): Must be aligned on modulo 4 boundary with L, H in first two locations respectively.
// 	Scan in (dual): Must be aligned on modulo 2 boundary 0, 1 in that order.
// 	DSP send in (dual): Must be aligned on modulo 2 boundary 0, 1 in that order.
// 	DSP send out (dual): Must be aligned on modulo 2 boundary 0, 1 in that order.
// 	REG send in (dual): Must be aligned on modulo 2 boundary 0, 1 in that order.
// 	REG send out (dual): Must be aligned on modulo 2 boundary 0, 1 in that order.
// 	Data pairs (dual): Preferred to be aligned on modulo 2 boundary 0, 1 in that order.
// The routine deals with Scan out first, all the dual alternative data second (Scan in, DSP, and REG), Data
// Pairs third, then follows up by compressing single usages into the previous if appropriate and then adding
// the rest into any holes. The WavesetId is uses as the main data access and organization.
    UTLPatternNamespaceSupport ns = Parent.GetNamespace();
    if (ns.Valid() && (Pin < cell_info.size()) && (cell_info[Pin] != NULL)) {
        UTLAliasMapSupport amap = cell_info[Pin] -> GetAliasMap();
        bool status = true;
        SetupCompressionMap(min_comp);		// Will give an integer value to all Wavesets representing compression - speeds up the following algorithms
        std::map<unsigned int, int> assignments;
        std::vector<std::pair<int, std::vector<unsigned int> > > vmap;
        std::map<unsigned int, int> flags;
        std::vector<int> usage;
        int ii, zz, gr, cnt;
        std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1, it2;
	// Sum all the flags together for each Waveset
        int max_wftagid = -1;
        for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
            int flag = 0;
            for (ii = 0; ii < it1 -> second.size(); ii++)
                if (it1 -> second[ii].Valid())
                    flag |= it1 -> second[ii].Flags;
            flags[it1 -> first] = flag;
            int wftagid = WavesetId(it1 -> first).GetWFTAliasGroupId();
            if (wftagid > max_wftagid)
                max_wftagid = wftagid;
	}
        for (int st = 0; st < 2; st++) {
            AliasAttributes scan_type = (st == 0) ? AAScanOut : AAScanIn;	// ScanOut must be first
		// Compress and assign Quad groups (I.E. ScanOut and ScanIn)
            int num_quads = 0;
		// Find each group (associated by WFTAliasGroupId)
            std::vector<std::vector<unsigned int> > quad_groups(max_wftagid + 1);
            for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
                if (flags[it1 -> first] & scan_type) {
                    int wftagid = WavesetId(it1 -> first).GetWFTAliasGroupId();
                    if (quad_groups[wftagid].empty())
                        num_quads++;
                    quad_groups[wftagid].push_back(it1 -> first);
                }
            }
            if (num_quads > 0) {
    		// Fluff out any data pairs
                for (gr = 0; gr < quad_groups.size(); gr++) {
                    WavesetId wsid0, wsid1;
                    for (ii = 0; ii < quad_groups[gr].size(); ii++) {
                        WavesetId wsid(quad_groups[gr][ii]);
                        int data = wsid.GetData();
                        if ((data >= 0) && (data <= 1)) {
                            if (data == 0)
                                wsid0 = wsid;
                            else
                                wsid1 = wsid;
                        }
                    }
                    if (wsid0.Valid() && (wsid1.Valid() == false)) {
                        wsid1 = wsid0;
                        wsid1.SetData(1);
                        if (Data.find((unsigned int)wsid1) != Data.end())
                            quad_groups[gr].push_back((unsigned int)wsid1);
                    }
                    else if (wsid1.Valid() && (wsid0.Valid() == false)) {
                        wsid0 = wsid1;
                        wsid0.SetData(0);
                        if (Data.find((unsigned int)wsid0) != Data.end())
                            quad_groups[gr].push_back((unsigned int)wsid0);
                    }
                }
    		// Test for User error condition
                for (gr = 0; gr < quad_groups.size(); gr++) {
                    if (quad_groups[gr].size() > 4) {
                        status = false;
                        WavesetId wsid(quad_groups[gr][0]);
                        UTLWFTNameSupport wftname(WFTAliasGroupId(wsid.GetWFTAliasGroupId()).GetWFTNameId());
                        PinM pinm = UTL_GetPinMFromPgid(Pin);
                        char buff[1024];
                        sprintf(buff, "PatternNamespace %s, Pin %s: %lu unique Alias characters reported with Scan output for WFTRef %s. Must be <= 4 on XS.",
                            (const char *)ns.GetName(), (const char *)pinm.GetName(), quad_groups[gr].size(), (const char *)wftname.GetName());
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                        quad_groups[gr].clear();
                    }
                }
    		// Do the quad compression and assignments
                for (gr = 0; gr < quad_groups.size(); gr++) {
                    if ((quad_groups[gr].size() > 0) && (assignments.find(quad_groups[gr][0]) == assignments.end())) {
                        std::vector<std::vector<unsigned int> > group(quad_groups[gr].size());
                        for (zz = 0; zz < quad_groups[gr].size(); zz++)
                            group[zz].push_back(quad_groups[gr][zz]);
                        for (ii = gr + 1; ii < quad_groups.size(); ii++) {
                            if ((quad_groups[ii].size() > 0) && (assignments.find(quad_groups[ii][0]) == assignments.end())) {
                                bool do_compress = true;
                                int num_intersect = 0;
                                std::vector<std::vector<unsigned int> > new_group(group);
                                for (zz = 0; zz < group.size(); zz++) {
                                    WavesetId subws(group[zz][0]);
                                    int ref_ts = CompressionMap[group[zz][0]];
                                    int loc = -1;
                                    for (int aa = 0; aa < quad_groups[ii].size(); aa++) {
                                        if (subws.SameDataAndDirection(WavesetId(quad_groups[ii][aa]))) {
                                            if (ref_ts != CompressionMap[quad_groups[ii][aa]])
                                                do_compress = false;
                                            loc = aa;
                                            break;
                                        }
                                    }
                                    if (do_compress == false)
                                        break;
                                    if (loc >= 0) {
                                        new_group[zz].push_back(quad_groups[ii][loc]);
                                        num_intersect++;
                                    }
                                }
                                if (do_compress && (num_intersect > 0)) {
                                    int new_size = group.size() + quad_groups[ii].size() - num_intersect;
                                    if (new_size <= 4) {			// Quad size is 4, even with intersection we have to start a new group allocation
                                        if (new_size > new_group.size())
                                            xs_FoldTogether(new_group, quad_groups[ii]);
                                        group = new_group;
                                    }
                                }
                            }
                        }
    			// Make assignments
                        std::vector<int> orders;
                        int base = xs_FindQuadLocation(usage, group, orders);
                        if ((base + 3) >= usage.size()) {
                            usage.resize(base + 4, -1);    
                            vmap.resize(base + 4);
                        }
                        for (ii = 0; ii < group.size(); ii++) {
                            if ((group[ii].size() > 0) && (orders[ii] >= 0)) {
                                int loc = base + orders[ii];
                                usage[loc] = 0;
                                for (zz = 0; zz < group[ii].size(); zz++) {
                                    assignments[group[ii][zz]] = loc;
                                    usage[loc] |= flags[group[ii][zz]];
                                    vmap[loc].second.push_back(group[ii][zz]);
                                }
                                vmap[loc].first = usage[loc];
                            }
                            else { throw std::runtime_error("Internal issue 1 in XS::RA_HWLTSMap::FullResolve"); }
                        }
                    }
                }
            }
        }
	// Compress and assign Dual groups (I.E. DSP send, and REG send)
        int num_duals = 0;
        std::map<unsigned int, std::vector<unsigned int> > dual_groups;
        for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
            if ((assignments.find(it1 -> first) == assignments.end()) && (flags[it1 -> first] & (AADSPMask | AAREGMask))) {
                WavesetId wsid(it1 -> first);
                int data = wsid.GetData();
                if (data >= 0) {
                    WavesetId wsid0(it1 -> first);
                    wsid0.SetData(data & 0xFFFFFFFE);
                    unsigned int data0_ws = (unsigned int)wsid0;
                    if (dual_groups.find(data0_ws) == dual_groups.end())
                        num_duals++;
                    dual_groups[data0_ws].push_back(it1 -> first);
                }
                else {
                    if (dual_groups.find(it1 -> first) == dual_groups.end())
                        num_duals++;
                    dual_groups[it1 -> first].push_back(it1 -> first);
                }
            }
        }
        if (num_duals > 0) {
            std::map<unsigned int, std::vector<unsigned int> >::iterator dit1, dit2;
		// Fluff out any data pairs
            for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
                WavesetId wsid0, wsid1;
                for (ii = 0; ii < dit1 -> second.size(); ii++) {
                    WavesetId wsid(dit1 -> second[ii]);
                    int data = wsid.GetData();
                    if ((data >= 0) && (data <= 1)) {
                        if (data == 0)
                            wsid0 = wsid;
                        else
                            wsid1 = wsid;
                    }
                }
                if (wsid0.Valid() && (wsid1.Valid() == false)) {
                    wsid1 = wsid0;
                    wsid1.SetData(1);
                    if (Data.find((unsigned int)wsid1) != Data.end())
                        dit1 -> second.push_back((unsigned int)wsid1);
                }
                else if (wsid1.Valid() && (wsid0.Valid() == false)) {
                    wsid0 = wsid1;
                    wsid0.SetData(0);
                    if (Data.find((unsigned int)wsid0) != Data.end())
                        dit1 -> second.push_back((unsigned int)wsid0);
                }
            }
		// Test for User error condition
            for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
                if (dit1 -> second.size() > 2) {
                    status = false;
                    WavesetId wsid(dit1 -> second[0]);
                    UTLWFTNameSupport wftname(WFTAliasGroupId(wsid.GetWFTAliasGroupId()).GetWFTNameId());
                    PinM pinm = UTL_GetPinMFromPgid(Pin);
                    char buff[1024];
                    sprintf(buff, "PatternNamespace %s, Pin %s: %lu unique %s Alias characters reported with Scan input, DSP send, or REG send for WFTRef %s. Must be <= 2 on XS.",
                        (const char *)ns.GetName(), (const char *)pinm.GetName(), dit1 -> second.size(), xs_GetUserDirectionName(wsid.GetDirection()), (const char *)wftname.GetName());
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                    dual_groups.erase(dit1);
                }
            }
		// Look for non-typical data pairing, take the first matching WFTAliasGroupId
            cnt = 0;
            for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
		if (dit1 -> second.size() == 1) {
                    WavesetId wsid(dit1 -> second[0]);
                    int wftagid = wsid.GetWFTAliasGroupId();
                    dit2 = dual_groups.begin();
                    std::advance(dit2, cnt + 1);
                    for (; dit2 != dual_groups.end(); ++dit2) {
		        if (dit2 -> second.size() == 1) {
                            if (wftagid == WavesetId(dit2 -> second[0]).GetWFTAliasGroupId()) {	// fold them together
                                dit1 -> second.push_back(dit2 -> second[0]);
                                dual_groups.erase(dit2);
                            }
                        }
                    }
                }
                cnt++;
            }
		// Do the dual compression and assignments
            cnt = 0;
            for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
                if (assignments.find(dit1 -> second[0]) == assignments.end()) {
                    std::vector<std::vector<unsigned int> > group(dit1 -> second.size());
                    for (zz = 0; zz < dit1 -> second.size(); zz++)
                        group[zz].push_back(dit1 -> second[zz]);
                    dit2 = dual_groups.begin();
                    std::advance(dit2, cnt + 1);
                    for (; dit2 != dual_groups.end(); ++dit2) {
                        if ((dit2 -> second.size() > 0) && (assignments.find(dit2 -> second[0]) == assignments.end())) {
                            bool do_compress = true;
                            int num_intersect = 0;
                            std::vector<std::vector<unsigned int> > new_group(group);
                            for (zz = 0; zz < group.size(); zz++) {
                                WavesetId subws(group[zz][0]);
                                int ref_ts = CompressionMap[group[zz][0]];
                                int loc = -1;
                                for (int aa = 0; aa < dit2 -> second.size(); aa++) {
                                    if (subws.SameDataAndDirection(WavesetId(dit2 -> second[aa]))) {
                                        if (ref_ts != CompressionMap[dit2 -> second[aa]])
                                            do_compress = false;
                                        loc = aa;
                                        break;
                                    }
                                }
                                if (do_compress == false)
                                    break;
                                if (loc >= 0) {
                                    new_group[zz].push_back(dit2 -> second[loc]);
                                    num_intersect++;
                                }
                            }
                            if (do_compress && (num_intersect > 0)) {
                                int new_size = group.size() + dit2 -> second.size() - num_intersect;
                                if (new_size <= 2) {			// Dual size is 2, even with intersection we have to start a new group allocation
                                    if (new_size > new_group.size())
                                        xs_FoldTogether(new_group, dit2 -> second);
                                    group = new_group;
                                }
                            }
                        }
                    }
			// Make assignments
                    std::vector<int> lts;
                    if (xs_FindDualLocation(usage, group, lts, DIGHW_NumWavesets * 16)) {
                        std::vector<int>::iterator max_el = std::max_element(lts.begin(), lts.end());
                        if (max_el != lts.end()) {
                            int max_lts = *max_el;
                            if (max_lts >= usage.size()) {
                                usage.resize(max_lts + 1, -1); 
                                vmap.resize(max_lts + 1); 
                            }
                            for (ii = 0; ii < group.size(); ii++) {
                                if (lts[ii] >= 0) {
                                    usage[lts[ii]] = 0;
                                    for (zz = 0; zz < group[ii].size(); zz++) {
                                        assignments[group[ii][zz]] = lts[ii];
                                        usage[lts[ii]] |= flags[group[ii][zz]];
                                        vmap[lts[ii]].second.push_back(group[ii][zz]);
                                    }
                                    vmap[lts[ii]].first = usage[lts[ii]];		// transfer merged Flag
                                }
                                else { throw std::runtime_error("Internal issue 2 in XS::RA_HWLTSMap::FullResolve"); }
                            }
                        }
                    }
                }
                cnt++;
            }
        }
	// Compress and assign data pairs (don't have to align to bit but desired)
        num_duals = 0;
        dual_groups.clear();
        for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
            if (assignments.find(it1 -> first) == assignments.end()) {
                WavesetId wsid(it1 -> first);
                int data = wsid.GetData();
                if (data >= 0) {
                    WavesetId owsid(it1 -> first);
                    int odata = (data & 0xFFFFFFFE) | (~data & 1);
                    owsid.SetData(odata);
                    unsigned int oid = (unsigned int)owsid;
                    if ((Data.find(oid) != Data.end()) && (assignments.find(oid) == assignments.end())) {
                        WavesetId wsid0(it1 -> first);
                        wsid0.SetData(data & 0xFFFFFFFE);
                        unsigned int data0_ws = (unsigned int)wsid0;
                        if (dual_groups.find(data0_ws) == dual_groups.end()) {
                            num_duals++;
                            dual_groups[data0_ws].push_back(it1 -> first);
                            dual_groups[data0_ws].push_back(oid);
                        }
                    }
                }
            }
        }
        if (num_duals > 0) {
            std::map<unsigned int, std::vector<unsigned int> >::iterator dit1, dit2;
		// Do the data pair compression and assignments
            cnt = 0;
            for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
                if (assignments.find(dit1 -> second[0]) == assignments.end()) {
                    std::vector<std::vector<unsigned int> > group(dit1 -> second.size());
                    for (zz = 0; zz < dit1 -> second.size(); zz++)
                        group[zz].push_back(dit1 -> second[zz]);
                    dit2 = dual_groups.begin();
                    std::advance(dit2, cnt + 1);
                    for (; dit2 != dual_groups.end(); ++dit2) {
                        if ((dit2 -> second.size() > 0) && (assignments.find(dit2 -> second[0]) == assignments.end())) {
                            bool do_compress = true;
                            int num_intersect = 0;
                            std::vector<std::vector<unsigned int> > new_group(group);
                            for (zz = 0; zz < group.size(); zz++) {
                                WavesetId subws(group[zz][0]);
                                int ref_ts = CompressionMap[group[zz][0]];
                                int loc = -1;
                                for (int aa = 0; aa < dit2 -> second.size(); aa++) {
                                    if (subws.SameDataAndDirection(WavesetId(dit2 -> second[aa]))) {
                                        if (ref_ts != CompressionMap[dit2 -> second[aa]])
                                            do_compress = false;
                                        loc = aa;
                                        break;
                                    }
                                }
                                if (do_compress == false)
                                    break;
                                if (loc >= 0) {
                                    new_group[zz].push_back(dit2 -> second[loc]);
                                    num_intersect++;
                                }
                            }
                            if (do_compress && (num_intersect > 0)) {
                                int new_size = group.size() + dit2 -> second.size() - num_intersect;
                                if (new_size <= 2) {			// Dual size is 2, even with intersection we have to start a new group allocation
                                    if (new_size > new_group.size())
                                        xs_FoldTogether(new_group, dit2 -> second);
                                    group = new_group;
                                }
                            }
                        }
                    }
			// Make assignments
                    std::vector<int> lts;
                    if (xs_FindDualLocation(usage, group, lts, DIGHW_NumWavesets)) {
                        std::vector<int>::iterator max_el = std::max_element(lts.begin(), lts.end());
                        if (max_el != lts.end()) {
                            int max_lts = *max_el;
                            if (max_lts >= usage.size()) {
                                usage.resize(max_lts + 1, -1); 
                                vmap.resize(max_lts + 1); 
                            }
                            for (ii = 0; ii < group.size(); ii++) {
                                if (lts[ii] >= 0) {
                                    usage[lts[ii]] = 0;
                                    for (zz = 0; zz < group[ii].size(); zz++) {
                                        assignments[group[ii][zz]] = lts[ii];
                                        usage[lts[ii]] |= flags[group[ii][zz]];
                                        vmap[lts[ii]].second.push_back(group[ii][zz]);
                                    }
                                    vmap[lts[ii]].first = usage[lts[ii]];		// transfer merged Flag
                                }
                                else { throw std::runtime_error("Internal issue 3 in XS::RA_HWLTSMap::FullResolve"); }
                            }
                        }
                    }
                }
                cnt++;
            }
        }
	// See if any single datas naturally compress to the multi-datas
        for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
            if (assignments.find(it1 -> first) == assignments.end()) {
                int mapid = CompressionMap[it1 -> first];
                for (it2 = Data.begin(); it2 != Data.end(); ++it2) {
                    if ((assignments.find(it2 -> first) != assignments.end()) && WavesetId(it2 -> first).SameDataAndDirection(WavesetId(it1 -> first)) && (CompressionMap[it2 -> first] == mapid)) {
                        assignments[it1 -> first] = assignments[it2 -> first];
                        break;
                    }
                }
            }
        }
	// Compress and add everything else
        cnt = 0;
        for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
            if (assignments.find(it1 -> first) == assignments.end()) {
                it2 = Data.begin();
                std::advance(it2, cnt + 1);
                std::vector<unsigned int> wsids(1, it1 -> first);
                for (; it2 != Data.end(); ++it2) {
                    if (assignments.find(it2 -> first) == assignments.end()) {
                        if (WavesetId(it1 -> first).SameDataAndDirection(WavesetId(it2 -> first)) && (CompressionMap[it1 -> first] == CompressionMap[it2 -> first]))
                            wsids.push_back(it2 -> first);
                    }
                }
                int loc = -1;
                for (ii = 0; ii < usage.size(); ii++) {
                    if (usage[ii] < 0) {
                        loc = ii;
                        break;
                    }
                }
                if (loc < 0) {
                    loc = usage.size();
                    usage.resize(loc + 1, -1);
                    vmap.resize(loc + 1);
                }
                usage[loc] = 0;
                for (ii = 0; ii < wsids.size(); ii++) {
                    usage[loc] |= flags[wsids[ii]];
                    vmap[loc].second.push_back(wsids[ii]);
                    assignments[wsids[ii]] = loc;
                }
                vmap[loc].first = usage[loc];
            }
            cnt++;
        }
        Assignments = assignments;
        VMap = vmap;
        DirtyFlags.resize(vmap.size(), false);
  		// Build the LTSA lookup for the group of pins and report the LTSA usage to XS_TimeSetLookup
        const std::map<char, int> &alias2id = AliasGroup::GetAliasCharToId(amap.GetID());
        const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &alias_info = AliasGroup::GetAliasMapInfo(amap.GetID());
        std::map<unsigned int, int>::iterator it3;
        int num_wfc = Parent.GetParent().GetNumWFCompilers();
	LTSAs.clear();
        LTSAs.resize(max_wftagid + 1);
        
        for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
            it3 = Assignments.find(it1 -> first);
            int loc = DIGHW_NumWavesets - 1;
            if (it3 != Assignments.end()) {
                loc = it3 -> second;
                if ((loc < 0) || (loc >= DIGHW_NumWavesets))
                    loc = DIGHW_NumWavesets - 1;
            }
            WavesetId wsid(it1 -> first);
            std::set<unsigned int> gcell_done;
            int wftagid = wsid.GetWFTAliasGroupId();
            if (LTSAs[wftagid].size() < num_wfc)
                LTSAs[wftagid].resize(num_wfc);
            for (int wfc = 0; wfc < it1 -> second.size(); wfc++) {
                if (it1 -> second[wfc].Valid()) {
                    for (std::set<unsigned int>::iterator it4 = it1 -> second[wfc].GCells.begin(); it4 != it1 -> second[wfc].GCells.end(); ++it4) {
                        UTLGCellSupport gcell(*it4);
                        if (gcell.Valid() && (gcell_done.find(*it4) == gcell_done.end())) {
                            int pat_select = 0;
                            std::map<char, int>::const_iterator a2i = alias2id.find(gcell.GetAlias(Pin));
                            if (a2i != alias2id.end()) {
                                std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator ainfo = alias_info.find(a2i -> second);
                                if (ainfo != alias_info.end()) {
                                    switch(ainfo -> second.AliasSource) {
                                        case UTLAliasMapSupport::UTL_AM_SRC_REGSEND:
                                        case UTLAliasMapSupport::UTL_AM_SRC_REGSEND_I:
                                            pat_select = 0x80;
                                            break;
                                        case UTLAliasMapSupport::UTL_AM_SRC_DSPSEND:
                                            pat_select = 0x40;
                                            break;
                                        default:
                                            break;
                                    }
                                }
                            }
                            LTSAs[wftagid][wfc][gcell.GetAlias(Pin)] = loc | pat_select;
                            gcell_done.insert(*it4);
                        }
                    }
                }
            }
        }
		// Report the LTSA lookup
        for (ii = 0; ii < cell_info.size(); ii++) {
            if ((Parent.GetMasterPin(ii) == Pin) && (cell_info[ii] != NULL))
               cell_info[ii] -> UpdateLTSAMap(WFCT_DIGHW, LTSAs);
        }
        if (min_comp && (vmap.size() > DIGHW_NumWavesets)) {
            char buff[4096];
            sprintf(buff, "Pattern Namespace %s was unable to make the timing fit with compression disabled so the timing was compressed. You may encounter errors during characterization on this Pattern Namespace due to this.", (const char *)Parent.GetParentName());
            UTL_ReportWarning(buff);
            return FullResolve(cell_info, false);		// try with full compression
        }
        if (vmap.size() > DIGHW_NumWavesets) {		// error condition
            for (ii = DIGHW_NumWavesets; ii < vmap.size(); ii++)
                DirtyFlags[ii] = true;
            status = false;
            PinM pinm = UTL_GetPinMFromPgid(Pin);
            char buff[1024];
            sprintf(buff, "PatternNamespace %s, Pin %s: %lu wavesets needed to resolve user setup. XS DIG HW mode supports %d wavesets per Pattern Namespace.",
                (const char *)ns.GetName(), (const char *)pinm.GetName(), vmap.size(), DIGHW_NumWavesets);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
        }
        if (status) {
            IsDirty = false;
            ForceFull = false;
        }
        return status;
    }
    return false;
}

void RA_HWLTSMap::
SetupCompressionMap(bool min_comp)
{
    if ((Pin >= Parent.CCellInfo.size()) || (Parent.CCellInfo[Pin] == NULL))
        return;
    RA_CCellInfo &RAC = *Parent.CCellInfo[Pin];
	// This routine will generate integer values for each Waveset and resolve all compressable wavesets to
	// the same integer value. This gives the Resolve routines above a fast way to check for compression
	// opportunities. The reason this is done this way is because IncrementalResolve does not want to change
	// existing mapping unless it has to for performance reasons (changing the mapping causes the Patterns
	// to need reloading).
    int ii, wfc;
    int num_wfc = Parent.GetParent().GetNumWFCompilers();
	// per WFCompiler, set of WFTRowIds
    std::vector<std::set<int> > wftrows_by_wfcomp(num_wfc);
	// per WFTAliasGroupId, contains per WFCompiler WFTRowId and Compression id (as needed)
    std::vector<std::pair<std::vector<int>, int> > wftrow_usage;

	// Indexed by WavesetId::GetDataAndDirection, contains set of row compressions from wftrow_usage
    std::vector<unsigned int> wavesets;
    for (std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = Data.begin(); it1 != Data.end(); ++it1)
        wavesets.push_back(it1 -> first);
    CompressionMap.clear();

    if (min_comp) {
        int cnt2 = 0;
        for (auto wi1 = wavesets.begin(); wi1 != wavesets.end(); ++wi1)
            CompressionMap[*wi1] = cnt2++;
        if (CompressionMap.size() <= DIGHW_NumWavesets)
            return;
        CompressionMap.clear();			// reset for next phase
    }

    int nwftags = RAC.GetMaxWFTAliasGroup();
    wftrow_usage.resize(nwftags, std::pair<std::vector<int>, int>(std::vector<int>(), -1));
    int cnt = 0;
    for (ii = 0; ii < nwftags; ii++) {
        if (RAC.ValidWFTAliasGroup(ii)) {
            wftrow_usage[ii].second = cnt;
            wftrow_usage[ii].first.resize(num_wfc, -1);
            for (wfc = 0; wfc < num_wfc; wfc++) {
                const XSCellRecord &info = RAC.GetInfo(wfc, ii);
                if (info.Valid() && (info.WFRowId >= 0)) {
                    wftrows_by_wfcomp[wfc].insert(info.WFRowId);
                    wftrow_usage[ii].first[wfc] = info.WFRowId;
                }
           }
		// Do Row inheritance compression. Should only happen if all WFCompilers have inheritance
           int ot_cnt = cnt;
           for (int zz = 0; zz < ii; zz++) {
               if (wftrow_usage[zz].first.size() > 0) {
                   bool do_compress = true;
                   for (wfc = 0; wfc < num_wfc; wfc++) {
                       if ((wftrow_usage[ii].first[wfc] >= 0) && (wftrow_usage[zz].first[wfc] >= 0) && (wftrow_usage[ii].first[wfc] != wftrow_usage[zz].first[wfc])) {
                           do_compress = false;
                           break;
                       }
                   }
                   if (do_compress) {
                       ot_cnt = wftrow_usage[zz].second;
                       wftrow_usage[ii].second = ot_cnt;
                       break;
                   }
               }
           }
           if (cnt == ot_cnt)			// will be true when no compression by RowId was found
               cnt++;
       }
    }

    std::map<int, std::set<int> > usage_by_data_and_dir;
    for (ii = 0; ii < wavesets.size(); ii++) {
        WavesetId wsid(wavesets[ii]);
        int wftagid = wsid.GetWFTAliasGroupId();
        if ((wftagid >= 0) && (wftagid < wftrow_usage.size())) {
            usage_by_data_and_dir[wsid.GetDataAndDirection()].insert(wftrow_usage[wftagid].second);
            CompressionMap[wavesets[ii]] = wftrow_usage[wftagid].second;
        }
    }
    int num_unique = 0;
    for (std::map<int, std::set<int> >::iterator iu1 = usage_by_data_and_dir.begin(); iu1 != usage_by_data_and_dir.end(); ++iu1)
        num_unique += iu1 -> second.size();
   
    if (min_comp && (num_unique <= DIGHW_NumWavesets)) 
    	return;

	// Compress by subset / superset
    std::vector<std::vector<unsigned int> > map;
    std::vector<bool> done(wavesets.size(), false);
    for (int ii = 0; ii < wavesets.size(); ii++) {
        if (done[ii] == false) {
            int loc = map.size();
            CompressionMap[wavesets[ii]] = loc;
            std::vector<unsigned int> wsgroups(1, wavesets[ii]);
            done[ii] = true;
            for (int zz = ii + 1; zz < wavesets.size(); zz++) {
                if (done[zz] == false) {
                    if (Compatible(wavesets[ii], wavesets[zz])) {
                        CompressionMap[wavesets[zz]] = loc;
                        wsgroups.push_back(wavesets[zz]);
                        done[zz] = true;
                    }
                }
            }
            map.push_back(wsgroups);
        }
    }
	// Compress by mutual exculsive usage between PatternSetup objects. This is done second so the best subset /
	// superset compression can be found first.
    std::vector<bool> done2(map.size(), false);
    for (ii = 0; ii < map.size(); ii++) {
        if (done2[ii] == false) {
            done2[ii] = true;
            for (int zz = ii + 1; zz < map.size(); zz++) {
                if (done2[zz] == false) {
                    bool good = true;
                    for (int aa = 0; aa < map[ii].size(); aa++) {
                        for (int bb = 0; bb < map[zz].size(); bb++) {
                            if (Exclusive(map[ii][aa], map[zz][bb]) == false) {
                                good = false;
                                break;
                            }
                        }
                        if (good == false)
                            break;
                    }
                    if (good) {
			// If we get here, there were no intersections between any of the Wavesets for these two rows
                        for (int cc = 0; cc < map[zz].size(); cc++) {
                            map[ii].push_back(map[zz][cc]);
                            CompressionMap[map[zz][cc]] = ii;		// ii should be the new location
                        }
                        map[zz].clear();
                        done2[zz] = true;
                    }
                }
            }
        }
    }
}

bool RA_HWLTSMap::
Compatible(unsigned int ws1, unsigned int ws2) const
{
    if (ws1 == ws2)
        return true;
    if ((Pin >= Parent.CCellInfo.size()) || (Parent.CCellInfo[Pin] == NULL))
        return false;
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = ((RA_HWLTSMap *)this) -> Data.find(ws1);
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it2 = ((RA_HWLTSMap *)this) -> Data.find(ws2);
    if ((it1 == Data.end()) || (it2 == Data.end()))
        return false;
    int num_intersect = 0;
    int num_wfc = Parent.GetParent().GetNumWFCompilers();
    if (it1 -> second.size() < num_wfc)
        it1 -> second.resize(num_wfc);
    if (it2 -> second.size() < num_wfc)
        it2 -> second.resize(num_wfc);
    for (int wfc = 0; wfc < num_wfc; wfc++) {
        if (it1 -> second[wfc].Valid() && (it2 -> second[wfc].Valid())) {
            num_intersect++;
            WavesetId wsid1(ws1);
            int wftagid1 = wsid1.GetWFTAliasGroupId();
            int wf1 = (wftagid1 < Parent.CCellInfo[Pin] -> CellInfo.size()) ? Parent.CCellInfo[Pin] -> CellInfo[wftagid1][wfc].WFRowId : -1;
            WavesetId wsid2(ws2);
            int wftagid2 = wsid2.GetWFTAliasGroupId();
            WFTAliasGroupId wftag1(wftagid1);
            WFTAliasGroupId wftag2(wftagid2);
            unsigned int wftnameid1 = wftag1.GetWFTNameId();
            unsigned int wftnameid2 = wftag2.GetWFTNameId();
            if ((wftnameid1 != UTLBaseWrapper::InvalidID) && (wftnameid2 != UTLBaseWrapper::InvalidID) && (Parent.GetDisableCompression(wftnameid1, wfc) || Parent.GetDisableCompression(wftnameid2, wfc)))
                return false;
            int wf2 = (wftagid2 < Parent.CCellInfo[Pin] -> CellInfo.size()) ? Parent.CCellInfo[Pin] -> CellInfo[wftagid2][wfc].WFRowId : -1;
            if (UTLWFCompilerSupport::WFTableRowCompatible(wf1, wf2) == false)
                return false;
        }
    }
    return (num_intersect > 0) ? true : false;
}

bool RA_HWLTSMap::
Exclusive(unsigned int ref, unsigned int ot) const
{
    if (ref == ot)
        return true;
    std::map<unsigned int, std::vector<XSWavesetInfo> >::const_iterator it1 = Data.find(ref);
    std::map<unsigned int, std::vector<XSWavesetInfo> >::const_iterator it2 = Data.find(ot);
    if ((it1 == Data.end()) || (it2 == Data.end()))
        return false;
    int num_intersect = 0;
    int num_wfc = it1 -> second.size();
    if (num_wfc > it2 -> second.size())
        num_wfc = it2 -> second.size();
    for (int wfc = 0; wfc < num_wfc; wfc++)
        if (it1 -> second[wfc].Valid() && (it2 -> second[wfc].Valid()))
            return false;
    return true;
}


// Get LTSA assignment for specified information
int RA_HWLTSMap::
GetLTSA(int wfcomp, unsigned int waveset_id) const
{
    std::map<unsigned int, int>::const_iterator it1 = Assignments.find(waveset_id);
    if (it1 != Assignments.end())
        return it1 -> second;
    return -1;
}

void RA_HWLTSMap::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sRA_HWLTSMap for Pin %d\n", GetIndent(indent), Pin);
    std::map<unsigned int, std::vector<XSWavesetInfo> >::const_iterator it1;
    for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
        bool do_header = true;
        for (int wfc = 0; wfc < it1 -> second.size(); wfc++) {
            if (it1 -> second[wfc].Valid()) {
                if (do_header) {
                    WFTAliasGroupId wftag(it1 -> second[wfc].Waveset.GetWFTAliasGroupId());
                    UTLWFTNameSupport wftname(wftag.GetWFTNameId());
                    int lts = GetLTSA(wfc, it1 -> first);
                    fprintf(file, "%sWFTAG %5d, WFTRef %15s, AliasGroupId %2d, Data %3d, Dir %2d: LTS %d\n", GetIndent(indent+1), (int)wftag, (const char *)wftname.GetName(),
                        wftag.GetAliasGroupId(), it1 -> second[wfc].Waveset.GetData(), it1 -> second[wfc].Waveset.GetDirection(), lts);
                    do_header = false;
                }
                fprintf(file, "%sWFC %2d: Flags 0x%04X, GCells: ", GetIndent(indent+3), wfc, it1 -> second[wfc].Flags);
                bool first = true;
                for (std::set<unsigned int>::const_iterator it2 = it1 -> second[wfc].GCells.begin(); it2 != it1 -> second[wfc].GCells.end(); ++it2) {
                    UTLGCellSupport gcell(*it2);
                    if (first == false)
                        fprintf(file, ", ");
                    fprintf(file, "%d (%c - %d)", *it2, gcell.GetAlias(Pin), gcell.GetCellId());
                    first = false;
                }
                fprintf(file, "\n");
            }
        }
    }
}

// ***************************************************************************** 
// RA_HDLTSMap class
// DIG (VLSI) 32 pin mode resolve. Each DIGHD WFCompiler AliasMap will report their
// usage per WavesetId (Data, Direction, and WFTAliasGroupId) and associate a small
// class of information (XSWavesetInfo) that describes GCell usage and Attributes
// indicating Scan, DSP send, and REG send usage for special resolve handling. Given
// those factors this class will resolve each MasterPin and attempt to make it fit
// into the 8 Wavesets per WFTRef available in this mode.
// The default behavior is to compress WaveformTable Rows together (happens when user
// uses Inheritance) and only compress by value when usage is greater than can be
// handled. That decision is made in the SetupCompressionMap() method.


const int DIGHD_NumWavesets = 8;
const int DIGHD_NumSlots = 16;

RA_HDLTSMap::
RA_HDLTSMap(ResAllocatorSlice &parent, int pin) : Parent(parent), Pin(pin),
    Data(), Assignments(), LTSAs(), VMap(), DirtyFlags(), CompressionMap(), IsDirty(false), ForceFull(true)
{
}

RA_HDLTSMap::
~RA_HDLTSMap()
{
    Data.clear();
    LTSAs.clear();
}

// Submit pin information, return data key
int RA_HDLTSMap::
Submit(int wfcomp, const XSWavesetInfo &info)
{
    int num_wfc = Parent.GetParent().GetNumWFCompilers();
    if ((wfcomp >= 0) && (wfcomp < num_wfc) && info.Valid()) {
        unsigned int waveset_id = (int)info.Waveset;
        std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = Data.find(waveset_id);
        if ((it1 == Data.end()) || (it1 -> second.size() < num_wfc)) {
            Data[waveset_id].resize(num_wfc);
            it1 = Data.find(waveset_id);
        }
        if (info != it1 -> second[wfcomp]) {
            it1 -> second[wfcomp] = info;
            std::map<unsigned int, int>::iterator it2 = Assignments.find(waveset_id);
            if ((it2 != Assignments.end()) && (it2 -> second >= 0)) {
                int pltsa = it2 -> second / DIGHD_NumWavesets;
                int lts = it2 -> second - (pltsa * DIGHD_NumWavesets);
                if ((pltsa < DirtyFlags.size()) && (lts < DirtyFlags[pltsa].size()))
                    DirtyFlags[pltsa][lts] = true;
            }
            IsDirty = true;
        }
        return waveset_id;
    }
    return -1;
}

// Unsubmit a WFTName
bool RA_HDLTSMap::
Unsubmit(int wfcomp, unsigned int waveset_id)
{
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = Data.find(waveset_id);
    if ((it1 != Data.end()) && (wfcomp < it1 -> second.size()) && it1 -> second[wfcomp].Valid()) {
        it1 -> second[wfcomp].Zap();
        bool do_remove = true;
        for (int ii = 0; ii < it1 -> second.size(); ii++)
            if (it1 -> second[ii].Valid())
                do_remove = false;
        if (do_remove)
            Data.erase(it1);
        std::map<unsigned int, int>::iterator it2 = Assignments.find(waveset_id);
        if ((it2 != Assignments.end()) && (it2 -> second >= 0)) {
            int pltsa = it2 -> second / DIGHD_NumWavesets;
            int lts = it2 -> second - (pltsa * DIGHD_NumWavesets);
            if ((pltsa < DirtyFlags.size()) && (lts < DirtyFlags[pltsa].size()))
                DirtyFlags[pltsa][lts] = true;
            if (do_remove)
                it2 -> second = -1;
            IsDirty = true;
            return true;
        }
        return true;
    }
    return false;
}

// Clear all submissions for a specified wfcompiler
void RA_HDLTSMap::
Clear(int wfcomp)
{
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1;
    for (it1 = Data.begin(); it1 != Data.end(); ++it1)
        if ((wfcomp < it1 -> second.size()) && (it1 -> second[wfcomp].Valid()))
            Unsubmit(wfcomp, (int)(it1 -> second[wfcomp].Waveset));
}

int xs_HD_assign(int pltsa, int lts)
{
    int offs = ((lts / DIGHD_NumWavesets) * (DIGHD_NumWavesets * DIGHD_NumSlots)) + (pltsa * DIGHD_NumWavesets);	// this puts PLTSA over 15 and lts over 7 above 128
    return offs + (lts & (DIGHD_NumWavesets - 1));
}

// Prepare to Execute, get all software structures up to date
bool RA_HDLTSMap::
ExecPrep(const std::vector<RA_CCellInfo *> &cell_info)
{
    if (IsDirty) {
        if ((ForceFull == false) && (Assignments.size() > 0))
            return IncrementalResolve(cell_info);
        else
            return FullResolve(cell_info, UTLTestProgSupport::GetDisableAllCompression());
    }
    return true;
}

bool RA_HDLTSMap::
IncrementalResolve(const std::vector<RA_CCellInfo *> &cell_info)
{
    bool mappingModified = false;
    UTLPatternNamespaceSupport ns = Parent.GetNamespace();
    if (ns.Valid()) {
		// The following behavior is temporary until the incremental implementation can be done
        int num_wfc = Parent.GetParent().GetNumWFCompilers();
        std::map<unsigned int, int> assignments(Assignments);
        bool status = FullResolve(cell_info, UTLTestProgSupport::GetDisableAllCompression());			// Assignments will get populated in this call
        std::map<unsigned int, int>::iterator it1, it2;
        for (it1 = assignments.begin(); it1 != assignments.end(); ++it1) {
            it2 = Assignments.find(it1 -> first);
            if ((it2 != Assignments.end()) && (it1 -> second != it2 -> second)) {	// data value got relocated
                std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it3 = Data.find(it1 -> first);
                if (it3 != Data.end()) {
                    std::set<unsigned int> gcells_done;
                    for (int ii = 0; ii < it3 -> second.size(); ii++) {
                        if (it3 -> second[ii].Valid()) {
                            for (std::set<unsigned int>::iterator it4 = it3 -> second[ii].GCells.begin(); it4 != it3 -> second[ii].GCells.end(); ++it4) {
                                if (gcells_done.find(*it4) == gcells_done.end()) {
                                    mappingModified = true;
                                    gcells_done.insert(*it4);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (mappingModified)
            Parent.IncPatternDataTransactionCount();
        return status;
    }
    return false;
}

bool RA_HDLTSMap::
FullResolve(const std::vector<RA_CCellInfo *> &cell_info, bool min_comp)
{
// The DIG 32 functionality is that the Pattern data determines bits 0 - 2 of the LTSA and
// bits 0 - 3 of the Period TSA determines bits 3 - 6 of the LTSA. Effectively the marker
// memory is 16 banks (determined by bits 3 - 6) of 8 wavesets (determined by bits 0 - 2).
// The RA_Period Resolve will determine the location and compression of the PLTSA and thus
// determine which WFTName resolves to which of the 16 banks. The code below directly uses
// the PLTSA for breaking up the content into the banks and then resolving each bank
// independently.
// The algoirthms within each bank are consistent with the RA_HWLTSMap execept that the HW
// mode has a single bank of 64 wavesets.
    UTLPatternNamespaceSupport ns = Parent.GetNamespace();
    if (ns.Valid() && (Pin < cell_info.size()) && (cell_info[Pin] != NULL)) {
        UTLAliasMapSupport amap = cell_info[Pin] -> GetAliasMap();
        bool status = true;
        SetupCompressionMap(min_comp);		// Will give an integer value to all Wavesets representing compression - speeds up the following algorithms
        std::map<unsigned int, int> assignments;
        std::vector<std::vector<std::pair<int, std::vector<unsigned int> > > > vmap;
        std::map<unsigned int, int> flags;
        std::map<int, std::set<unsigned int> > pltsa_info;
        const std::vector<int> &period_ltsa = Parent.GetPeriodLTSA();
        std::vector<std::vector<bool> > dirty_flags;
        int max_pltsa = -1;
        int ii, zz, gr, cnt;
        std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1;
        std::set<unsigned int>::iterator it2, it3;
	// Sum all the flags together for each Waveset
        int max_wftagid = -1;
        for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
            int flag = 0;
            for (ii = 0; ii < it1 -> second.size(); ii++)
                if (it1 -> second[ii].Valid())
                    flag |= it1 -> second[ii].Flags;
            flags[it1 -> first] = flag;
            int wftagid = WavesetId(it1 -> first).GetWFTAliasGroupId();
            if (wftagid > max_wftagid)
                max_wftagid = wftagid;
            if (wftagid >= 0) {
                unsigned int wftnameid = WFTAliasGroupId(wftagid).GetWFTNameId();
                if (wftnameid < period_ltsa.size()) {
                    int lts = period_ltsa[wftnameid];
                    if (lts >= 0) {
                        if (lts > max_pltsa)
                            max_pltsa = lts;
                        pltsa_info[lts].insert(it1 -> first);
                    }
                }
            }
	}
        if (max_pltsa >= 0) {
            vmap.resize(max_pltsa + 1);
            dirty_flags.resize(max_pltsa + 1);
            std::map<int, std::set<unsigned int> >::iterator slit;		// slot iterator
            for (slit = pltsa_info.begin(); slit != pltsa_info.end(); ++slit) {
                int pltsa = slit -> first;
                std::vector<int> usage;
			// Compress and assign Quad groups (I.E. ScanOut and ScanIn)
                for (int st = 0; st < 2; st++) {
                    AliasAttributes scan_type = (st == 0) ? AAScanOut : AAScanIn;	// ScanOut must be first
                    int num_quads = 0;
                    std::vector<std::vector<unsigned int> > quad_groups(max_wftagid + 1);
			// Find each group (associated by WFTAliasGroupId)
                    for (it2 = slit -> second.begin(); it2 != slit -> second.end(); ++it2) {
                        if (flags[*it2] & scan_type) {
                            int wftagid = WavesetId(*it2).GetWFTAliasGroupId();
                            if (quad_groups[wftagid].empty())
                                num_quads++;
                            quad_groups[wftagid].push_back(*it2);
                        }
                    }
                    if (num_quads > 0) {
            		// Test for User error condition
                        for (gr = 0; gr < quad_groups.size(); gr++) {
                            if (quad_groups[gr].size() > 4) {
                                status = false;
                                WavesetId wsid(quad_groups[gr][0]);
                                UTLWFTNameSupport wftname(WFTAliasGroupId(wsid.GetWFTAliasGroupId()).GetWFTNameId());
                                PinM pinm = UTL_GetPinMFromPgid(Pin);
                                char buff[1024];
                                sprintf(buff, "PatternNamespace %s, Pin %s: %lu unique Alias characters reported with Scan output for WFTRef %s. Must be <= 4 on XS.",
                                    (const char *)ns.GetName(), (const char *)pinm.GetName(), quad_groups[gr].size(), (const char *)wftname.GetName());
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                                quad_groups[gr].clear();
                            }
                        }
            		// Do the quad compression and assignments
                        for (gr = 0; gr < quad_groups.size(); gr++) {
                            if ((quad_groups[gr].size() > 0) && (assignments.find(quad_groups[gr][0]) == assignments.end())) {
                                std::vector<std::vector<unsigned int> > group(quad_groups[gr].size());
                                for (zz = 0; zz < quad_groups[gr].size(); zz++)
                                    group[zz].push_back(quad_groups[gr][zz]);
                                for (ii = gr + 1; ii < quad_groups.size(); ii++) {
                                    if ((quad_groups[ii].size() > 0) && (assignments.find(quad_groups[ii][0]) == assignments.end())) {
                                        bool do_compress = true;
                                        int num_intersect = 0;
                                        std::vector<std::vector<unsigned int> > new_group(group);
                                        for (zz = 0; zz < group.size(); zz++) {
                                            WavesetId subws(group[zz][0]);
                                            int ref_ts = CompressionMap[group[zz][0]];
                                            int loc = -1;
                                            for (int aa = 0; aa < quad_groups[ii].size(); aa++) {
                                                if (subws.SameDataAndDirection(WavesetId(quad_groups[ii][aa]))) {
                                                    if (ref_ts != CompressionMap[quad_groups[ii][aa]])
                                                        do_compress = false;
                                                    loc = aa;
                                                    break;
                                                }
                                            }
                                            if (do_compress == false)
                                                break;
                                            if (loc >= 0) {
                                                new_group[zz].push_back(quad_groups[ii][loc]);
                                                num_intersect++;
                                            }
                                        }
                                        if (do_compress && (num_intersect > 0)) {
                                            int new_size = group.size() + quad_groups[ii].size() - num_intersect;
                                            if (new_size <= 4) {			// Quad size is 4, even with intersection we have to start a new group allocation
                                                if (new_size > new_group.size())
                                                    xs_FoldTogether(new_group, quad_groups[ii]);
                                                group = new_group;
                                            }
                                        }
                                    }
                                }
            			// Make assignments
                                std::vector<int> orders;
                                int base = xs_FindQuadLocation(usage, group, orders);
                                if ((base + 3) >= usage.size()) {
                                    usage.resize(base + 4, -1);    
                                    vmap[pltsa].resize(base + 4);
                                }
                                for (ii = 0; ii < group.size(); ii++) {
                                    if ((group[ii].size() > 0) && (orders[ii] >= 0)) {
                                        int loc = base + orders[ii];
                                        usage[loc] = 0;
                                        for (zz = 0; zz < group[ii].size(); zz++) {
                                            assignments[group[ii][zz]] = xs_HD_assign(pltsa, loc);
                                            usage[loc] |= flags[group[ii][zz]];
                                            vmap[pltsa][loc].second.push_back(group[ii][zz]);
                                        }
                                        vmap[pltsa][loc].first = usage[loc];
                                    }
                                    else { throw std::runtime_error("Internal issue 1 in XS::RA_HDLTSMap::FullResolve"); }
                                }
                            }
                        }
                    }
                }
		// Compress and assign Dual groups (I.E. DSP send and REG send)
                int num_duals = 0;
                std::map<unsigned int, std::vector<unsigned int> > dual_groups;
                for (it2 = slit -> second.begin(); it2 != slit -> second.end(); ++it2) {
                    if ((assignments.find(*it2) == assignments.end()) && (flags[*it2] & (AADSPMask | AAREGMask))) {
                        WavesetId wsid(*it2);
                        int data = wsid.GetData();
                        if (data >= 0) {
                            WavesetId wsid0(*it2);
                            wsid0.SetData(data & 0xFFFFFFFE);
                            unsigned int data0_ws = (unsigned int)wsid0;
                            if (dual_groups.find(data0_ws) == dual_groups.end())
                                num_duals++;
                            dual_groups[data0_ws].push_back(*it2);
                        }
                        else {
                            if (dual_groups.find(*it2) == dual_groups.end())
                                num_duals++;
                            dual_groups[*it2].push_back(*it2);
                        }
                    }
                }
                if (num_duals > 0) {
                    std::map<unsigned int, std::vector<unsigned int> >::iterator dit1, dit2;
        		// Test for User error condition
                    for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
                        if (dit1 -> second.size() > 2) {
                            status = false;
                            WavesetId wsid(dit1 -> second[0]);
                            UTLWFTNameSupport wftname(WFTAliasGroupId(wsid.GetWFTAliasGroupId()).GetWFTNameId());
                            PinM pinm = UTL_GetPinMFromPgid(Pin);
                            char buff[1024];
                            sprintf(buff, "PatternNamespace %s, Pin %s: %lu unique %s Alias characters reported with Scan input, DSP send, or REG send for WFTRef %s. Must be <= 2 on XS.",
                                (const char *)ns.GetName(), (const char *)pinm.GetName(), dit1 -> second.size(), xs_GetUserDirectionName(wsid.GetDirection()), (const char *)wftname.GetName());
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                            dual_groups.erase(dit1);
                        }
                    }
        		// Look for non-typical data pairing, take the first matching WFTAliasGroupId
                    cnt = 0;
                    for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
        		if (dit1 -> second.size() == 1) {
                            WavesetId wsid(dit1 -> second[0]);
                            int wftagid = wsid.GetWFTAliasGroupId();
                            dit2 = dual_groups.begin();
                            std::advance(dit2, cnt + 1);
                            for (; dit2 != dual_groups.end(); ++dit2) {
        		        if (dit2 -> second.size() == 1) {
                                    if (wftagid == WavesetId(dit2 -> second[0]).GetWFTAliasGroupId()) {	// fold them together
                                        dit1 -> second.push_back(dit2 -> second[0]);
                                        dual_groups.erase(dit2);
                                    }
                                }
                            }
                        }
                        cnt++;
                    }
        		// Do the dual compression and assignments
                    cnt = 0;
                    for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
                        if (assignments.find(dit1 -> second[0]) == assignments.end()) {
                            std::vector<std::vector<unsigned int> > group(dit1 -> second.size());
                            for (zz = 0; zz < dit1 -> second.size(); zz++)
                                group[zz].push_back(dit1 -> second[zz]);
                            dit2 = dual_groups.begin();
                            std::advance(dit2, cnt + 1);
                            for (; dit2 != dual_groups.end(); ++dit2) {
                                if ((dit2 -> second.size() > 0) && (assignments.find(dit2 -> second[0]) == assignments.end())) {
                                    bool do_compress = true;
                                    int num_intersect = 0;
                                    std::vector<std::vector<unsigned int> > new_group(group);
                                    for (zz = 0; zz < group.size(); zz++) {
                                        WavesetId subws(group[zz][0]);
                                        int ref_ts = CompressionMap[group[zz][0]];
                                        int loc = -1;
                                        for (int aa = 0; aa < dit2 -> second.size(); aa++) {
                                            if (subws.SameDataAndDirection(WavesetId(dit2 -> second[aa]))) {
                                                if (ref_ts != CompressionMap[dit2 -> second[aa]])
                                                    do_compress = false;
                                                loc = aa;
                                                break;
                                            }
                                        }
                                        if (do_compress == false)
                                            break;
                                        if (loc >= 0) {
                                            new_group[zz].push_back(dit2 -> second[loc]);
                                            num_intersect++;
                                        }
                                    }
                                    if (do_compress && (num_intersect > 0)) {
                                        int new_size = group.size() + dit2 -> second.size() - num_intersect;
                                        if (new_size <= 2) {			// Dual size is 2, even with intersection we have to start a new group allocation
                                            if (new_size > new_group.size())
                                                xs_FoldTogether(new_group, dit2 -> second);
                                            group = new_group;
                                        }
                                    }
                                }
                            }
        			// Make assignments
                            std::vector<int> lts;
                            if (xs_FindDualLocation(usage, group, lts, DIGHD_NumWavesets * 16)) {
                                std::vector<int>::iterator max_el = std::max_element(lts.begin(), lts.end());
                                if (max_el != lts.end()) {
                                    int max_lts = *max_el;
                                    if (max_lts >= usage.size()) {
                                        usage.resize(max_lts + 1, -1); 
                                        vmap[pltsa].resize(max_lts + 1); 
                                    }
                                    for (ii = 0; ii < group.size(); ii++) {
                                        if (lts[ii] >= 0) {
                                            usage[lts[ii]] = 0;
                                            for (zz = 0; zz < group[ii].size(); zz++) {
                                        assignments[group[ii][zz]] = xs_HD_assign(pltsa, lts[ii]);
                                                usage[lts[ii]] |= flags[group[ii][zz]];
                                                vmap[pltsa][lts[ii]].second.push_back(group[ii][zz]);
                                            }
                                            vmap[pltsa][lts[ii]].first = usage[lts[ii]];		// transfer merged Flag
                                        }
                                        else { throw std::runtime_error("Internal issue 2 in XS::RA_HDLTSMap::FullResolve"); }
                                    }
                                }
                            }
                        }
                        cnt++;
                    }
                }
		// Compress and assign data pairs (don't have to align to bit but desired)
                num_duals = 0;
                dual_groups.clear();
                for (it2 = slit -> second.begin(); it2 != slit -> second.end(); ++it2) {
                    if (assignments.find(*it2) == assignments.end()) {
                        WavesetId wsid(*it2);
                        int data = wsid.GetData();
                        if (data >= 0) {
                            WavesetId owsid(*it2);
                            int odata = (data & 0xFFFFFFFE) | (~data & 1);
                            owsid.SetData(odata);
                            unsigned int oid = (unsigned int)owsid;
                            if ((Data.find(oid) != Data.end()) && (assignments.find(oid) == assignments.end())) {
                                WavesetId wsid0(*it2);
                                wsid0.SetData(data & 0xFFFFFFFE);
                                unsigned int data0_ws = (unsigned int)wsid0;
                                if (dual_groups.find(data0_ws) == dual_groups.end()) {
                                    num_duals++;
                                    dual_groups[data0_ws].push_back(*it2);
                                    dual_groups[data0_ws].push_back(oid);
                                }
                            }
                        }
                    }
                }
                if (num_duals > 0) {
                    std::map<unsigned int, std::vector<unsigned int> >::iterator dit1, dit2;
        		// Do the data pair compression and assignments
                    cnt = 0;
                    for (dit1 = dual_groups.begin(); dit1 != dual_groups.end(); ++dit1) {
                        if (assignments.find(dit1 -> second[0]) == assignments.end()) {
                            std::vector<std::vector<unsigned int> > group(dit1 -> second.size());
                            for (zz = 0; zz < dit1 -> second.size(); zz++)
                                group[zz].push_back(dit1 -> second[zz]);
                            dit2 = dual_groups.begin();
                            std::advance(dit2, cnt + 1);
                            for (; dit2 != dual_groups.end(); ++dit2) {
                                if ((dit2 -> second.size() > 0) && (assignments.find(dit2 -> second[0]) == assignments.end())) {
                                    bool do_compress = true;
                                    int num_intersect = 0;
                                    std::vector<std::vector<unsigned int> > new_group(group);
                                    for (zz = 0; zz < group.size(); zz++) {
                                        WavesetId subws(group[zz][0]);
                                        int ref_ts = CompressionMap[group[zz][0]];
                                        int loc = -1;
                                        for (int aa = 0; aa < dit2 -> second.size(); aa++) {
                                            if (subws.SameDataAndDirection(WavesetId(dit2 -> second[aa]))) {
                                                if (ref_ts != CompressionMap[dit2 -> second[aa]])
                                                    do_compress = false;
                                                loc = aa;
                                                break;
                                            }
                                        }
                                        if (do_compress == false)
                                            break;
                                        if (loc >= 0) {
                                            new_group[zz].push_back(dit2 -> second[loc]);
                                            num_intersect++;
                                        }
                                    }
                                    if (do_compress && (num_intersect > 0)) {
                                        int new_size = group.size() + dit2 -> second.size() - num_intersect;
                                        if (new_size <= 2) {			// Dual size is 2, even with intersection we have to start a new group allocation
                                            if (new_size > new_group.size())
                                                xs_FoldTogether(new_group, dit2 -> second);
                                            group = new_group;
                                        }
                                    }
                                }
                            }
				// Make assignments
                            std::vector<int> lts;
                            if (xs_FindDualLocation(usage, group, lts, DIGHD_NumWavesets)) {
                                std::vector<int>::iterator max_el = std::max_element(lts.begin(), lts.end());
                                if (max_el != lts.end()) {
                                    int max_lts = *max_el;
                                    if (max_lts >= usage.size()) {
                                        usage.resize(max_lts + 1, -1); 
                                        vmap[pltsa].resize(max_lts + 1); 
                                    }
                                    for (ii = 0; ii < group.size(); ii++) {
                                        if (lts[ii] >= 0) {
                                            usage[lts[ii]] = 0;
                                            for (zz = 0; zz < group[ii].size(); zz++) {
                                                assignments[group[ii][zz]] = xs_HD_assign(pltsa, lts[ii]);
                                                usage[lts[ii]] |= flags[group[ii][zz]];
                                                vmap[pltsa][lts[ii]].second.push_back(group[ii][zz]);
                                            }
                                            vmap[pltsa][lts[ii]].first = usage[lts[ii]];		// transfer merged Flag
                                        }
                                        else { throw std::runtime_error("Internal issue 3 in XS::RA_HDLTSMap::FullResolve"); }
                                    }
                                }
                            }
                        }
                        cnt++;
                    }
                }
		// See if any single datas naturally compress to the quad, dual, or data pairs
                for (it2 = slit -> second.begin(); it2 != slit -> second.end(); ++it2) {
                    if (assignments.find(*it2) == assignments.end()) {
                        int mapid = CompressionMap[*it2];
                        for (it3 = slit -> second.begin(); it3 != slit -> second.end(); ++it3) {
                            if ((assignments.find(*it3) != assignments.end()) && WavesetId(*it3).SameDataAndDirection(WavesetId(*it2)) && (CompressionMap[*it3] == mapid)) {
                                assignments[*it2] = assignments[*it3];
                                break;
                            }
                        }
                    }
                }
		// Compress and add everything else
                cnt = 0;
                for (it2 = slit -> second.begin(); it2 != slit -> second.end(); ++it2) {
                    if (assignments.find(*it2) == assignments.end()) {
                        it3 = slit -> second.begin();
                        std::advance(it3, cnt + 1);
                        std::vector<unsigned int> wsids(1, *it2);
                        for (; it3 != slit -> second.end(); ++it3) {
                            if (assignments.find(*it3) == assignments.end()) {
                                if (WavesetId(*it2).SameDataAndDirection(WavesetId(*it3)) && (CompressionMap[*it2] == CompressionMap[*it3]))
                                    wsids.push_back(*it3);
                            }
                        }
                        int loc = -1;
                        for (ii = 0; ii < usage.size(); ii++) {
                            if (usage[ii] < 0) {
                                loc = ii;
                                break;
                            }
                        }
                        if (loc < 0) {
                            loc = usage.size();
                            usage.resize(loc + 1, -1);
                            vmap[pltsa].resize(loc + 1);
                        }
                        usage[loc] = 0;
                        for (ii = 0; ii < wsids.size(); ii++) {
                            usage[loc] |= flags[wsids[ii]];
                            vmap[pltsa][loc].second.push_back(wsids[ii]);
                            assignments[wsids[ii]] = xs_HD_assign(pltsa, loc);
                        }
                        vmap[pltsa][loc].first = usage[loc];
                    }
                    cnt++;
                }
                dirty_flags[pltsa].resize(vmap[pltsa].size(), false);
                if (min_comp && vmap[pltsa].size() > DIGHD_NumWavesets) {
                    char buff[4096];
                    sprintf(buff, "Pattern Namespace %s was unable to make the timing fit with compression disabled so the timing was compressed. You may encounter errors during characterization on this Pattern Namespace due to this.", (const char *)Parent.GetParentName());
                    UTL_ReportWarning(buff);
                    return FullResolve(cell_info, false);
                }
                if (vmap[pltsa].size() > DIGHD_NumWavesets) {		// error condition
                    for (ii = DIGHD_NumWavesets; ii < vmap.size(); ii++)
                        dirty_flags[pltsa][ii] = true;
                    status = false;
                    std::string wftnames;
                    std::set<unsigned int> unique_wftid;
                    for (std::set<unsigned int>::iterator itx = slit -> second.begin(); itx != slit -> second.end(); ++itx) {
                        WFTAliasGroupId wftagid = WavesetId(*itx).GetWFTAliasGroupId();
                        unsigned int wftnameid = WFTAliasGroupId(wftagid).GetWFTNameId();
                        if (unique_wftid.find(wftnameid) == unique_wftid.end()) {
                            unique_wftid.insert(wftnameid);
                            UTLWFTNameSupport wftname(wftnameid);
                            if (wftname.Valid()) {
                                if (wftnames.size() > 0)
                                    wftnames += ", ";
                                wftnames += (const char *)wftname.GetName();
                            }
                        }
                    }
                    PinM pinm = UTL_GetPinMFromPgid(Pin);
                    char buff[1024];
                    sprintf(buff, "PatternNamespace %s, Pin %s, WFTRef %s: %lu wavesets needed to resolve user setup. XS DIG HD mode supports %d wavesets per WFTRef per Pattern Namespace.",
                        (const char *)ns.GetName(), (const char *)pinm.GetName(), wftnames.c_str(), vmap[pltsa].size(), DIGHD_NumWavesets);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                }
            }
            Assignments = assignments;
            VMap = vmap;
            PLTSAInfo = pltsa_info;
            DirtyFlags = dirty_flags;
      		// Build the LTSA lookup for the group of pins and report the LTSA usage to XS_TimeSetLookup
            const std::map<char, int> &alias2id = AliasGroup::GetAliasCharToId(amap.GetID());
            const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &alias_info = AliasGroup::GetAliasMapInfo(amap.GetID());
            std::map<unsigned int, int>::iterator it3;
            int num_wfc = Parent.GetParent().GetNumWFCompilers();
            LTSAs.clear();
            LTSAs.resize(max_wftagid + 1);
            for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
                it3 = Assignments.find(it1 -> first);
                int loc = DIGHD_NumWavesets - 1;
                if (it3 != Assignments.end())
                    loc = it3 -> second;
                WavesetId wsid(it1 -> first);
                std::set<unsigned int> gcell_done;
                int wftagid = wsid.GetWFTAliasGroupId();
                if (LTSAs[wftagid].size() < num_wfc)
                    LTSAs[wftagid].resize(num_wfc);
                for (int wfc = 0; wfc < it1 -> second.size(); wfc++) {
                    if (it1 -> second[wfc].Valid()) {
                        for (std::set<unsigned int>::iterator it4 = it1 -> second[wfc].GCells.begin(); it4 != it1 -> second[wfc].GCells.end(); ++it4) {
                            UTLGCellSupport gcell(*it4);
                            if (gcell.Valid() && (gcell_done.find(*it4) == gcell_done.end())) {
                                int pat_select = 0;
                                std::map<char, int>::const_iterator a2i = alias2id.find(gcell.GetAlias(Pin));
                                if (a2i != alias2id.end()) {
                                    std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator ainfo = alias_info.find(a2i -> second);
                                    if (ainfo != alias_info.end()) {
                                        switch(ainfo -> second.AliasSource) {
                                            case UTLAliasMapSupport::UTL_AM_SRC_REGSEND:
                                            case UTLAliasMapSupport::UTL_AM_SRC_REGSEND_I:
                                                pat_select = 0x80;
                                                break;
                                            case UTLAliasMapSupport::UTL_AM_SRC_DSPSEND:
                                                pat_select = 0x40;
                                                break;
                                            default:
                                                break;
                                        }
                                    }
                                }
                                LTSAs[wftagid][wfc][gcell.GetAlias(Pin)] = loc | pat_select;
                                gcell_done.insert(*it4);
                            }
                        }
                    }
                }
            }
		// Report the LTSA lookup
            for (ii = 0; ii < cell_info.size(); ii++) {
                if ((Parent.GetMasterPin(ii) == Pin) && (cell_info[ii] != NULL))
                   cell_info[ii] -> UpdateLTSAMap(WFCT_DIGHD, LTSAs);
            }
            if (status) {
                IsDirty = false;
                ForceFull = false;
            }
            return status;
        }
    }
    return false;
}

void RA_HDLTSMap::
SetupCompressionMap(bool min_comp)
{
    if ((Pin >= Parent.CCellInfo.size()) || (Parent.CCellInfo[Pin] == NULL))
        return;
    RA_CCellInfo &RAC = *Parent.CCellInfo[Pin];
	// This routine will generate integer values for each Waveset and resolve all compressable wavesets to
	// the same integer value. This gives the Resolve routines above a fast way to check for compression
	// opportunities. The reason this is done this way is because IncrementalResolve does not want to change
	// existing mapping unless it has to for performance reasons (changing the mapping causes the Patterns
	// to need reloading).
    int ii, wfc;
    int num_wfc = Parent.GetParent().GetNumWFCompilers();
	// per WFCompiler, set of WFTRowIds
    std::vector<std::set<int> > wftrows_by_wfcomp(num_wfc);
	// per WFTAliasGroupId, contains per WFCompiler WFTRowId and Compression id (as needed)
    std::vector<std::pair<std::vector<int>, int> > wftrow_usage;

    int nwftags = RAC.GetMaxWFTAliasGroup();
    wftrow_usage.resize(nwftags, std::pair<std::vector<int>, int>(std::vector<int>(), -1));
    int cnt = 0;
    for (ii = 0; ii < nwftags; ii++) {
        if (RAC.ValidWFTAliasGroup(ii)) {
            wftrow_usage[ii].second = cnt;
            wftrow_usage[ii].first.resize(num_wfc, -1);
            for (wfc = 0; wfc < num_wfc; wfc++) {
                const XSCellRecord &info = RAC.GetInfo(wfc, ii);
                if (info.Valid() && (info.WFRowId >= 0)) {
                    wftrows_by_wfcomp[wfc].insert(info.WFRowId);
                    wftrow_usage[ii].first[wfc] = info.WFRowId;
                }
           }
		// Do Row inheritance compression. Should only happen if all WFCompilers have inheritance
           int ot_cnt = cnt;
           for (int zz = 0; zz < ii; zz++) {
               if (wftrow_usage[zz].first.size() > 0) {
                   bool do_compress = true;
                   for (wfc = 0; wfc < num_wfc; wfc++) {
                       if ((wftrow_usage[ii].first[wfc] >= 0) && (wftrow_usage[zz].first[wfc] >= 0) && (wftrow_usage[ii].first[wfc] != wftrow_usage[zz].first[wfc])) {
                           do_compress = false;
                           break;
                       }
                   }
                   if (do_compress) {
                       ot_cnt = wftrow_usage[zz].second;
                       wftrow_usage[ii].second = ot_cnt;
                       break;
                   }
               }
           }
           if (cnt == ot_cnt)			// will be true when no compression by RowId was found
               cnt++;
       }
    }

	// Indexed by WavesetId::GetDataAndDirection, contains set of row compressions from wftrow_usage
    std::vector<std::map<int, std::set<int> > > usage_by_data_and_dir;
    std::vector<unsigned int> wavesets;
    for (std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = Data.begin(); it1 != Data.end(); ++it1)
        wavesets.push_back(it1 -> first);

    const std::vector<int> &period_ltsa = Parent.GetPeriodLTSA();
    CompressionMap.clear();
    for (ii = 0; ii < wavesets.size(); ii++) {
        WavesetId wsid(wavesets[ii]);
        int wftagid = wsid.GetWFTAliasGroupId();
        if ((wftagid >= 0) && (wftagid < wftrow_usage.size())) {
            unsigned int wftnameid = WFTAliasGroupId(wftagid).GetWFTNameId();
            if (wftnameid < period_ltsa.size()) {
                int lts = period_ltsa[wftnameid];
                if (lts >= 0) {
                    if (lts >= usage_by_data_and_dir.size())
                        usage_by_data_and_dir.resize(lts + 1);
                    usage_by_data_and_dir[lts][wsid.GetDataAndDirection()].insert(wftrow_usage[wftagid].second);
                }
            }
            CompressionMap[wavesets[ii]] = wftrow_usage[wftagid].second;
        }
    }

    bool good = true;
    if (min_comp) {
        for (ii = 0; ii < usage_by_data_and_dir.size(); ii++) {
            int num_unique = 0;
            for (std::map<int, std::set<int> >::iterator iu1 = usage_by_data_and_dir[ii].begin(); iu1 != usage_by_data_and_dir[ii].end(); ++iu1)
                num_unique += iu1 -> second.size();
            if (num_unique > DIGHD_NumWavesets) {
                good = false;
                break;
            }
        }
        if (good)
            return;
    }

	// Compress by subset / superset
    std::vector<std::vector<unsigned int> > map;
    std::vector<bool> done(wavesets.size(), false);
    for (int ii = 0; ii < wavesets.size(); ii++) {
        if (done[ii] == false) {
            int loc = map.size();
            CompressionMap[wavesets[ii]] = loc;
            std::vector<unsigned int> wsgroups(1, wavesets[ii]);
            done[ii] = true;
            for (int zz = ii + 1; zz < wavesets.size(); zz++) {
                if (done[zz] == false) {
                    if (Compatible(wavesets[ii], wavesets[zz])) {
                        CompressionMap[wavesets[zz]] = loc;
                        wsgroups.push_back(wavesets[zz]);
                        done[zz] = true;
                    }
                }
            }
            map.push_back(wsgroups);
        }
    }
	// Compress by mutual exculsive usage between PatternSetup objects. This is done second so the best subset /
	// superset compression can be found first.
    std::vector<bool> done2(map.size(), false);
    for (ii = 0; ii < map.size(); ii++) {
        if (done2[ii] == false) {
            done2[ii] = true;
            for (int zz = ii + 1; zz < map.size(); zz++) {
                if (done2[zz] == false) {
                    bool good = true;
                    for (int aa = 0; aa < map[ii].size(); aa++) {
                        for (int bb = 0; bb < map[zz].size(); bb++) {
                            if (Exclusive(map[ii][aa], map[zz][bb]) == false) {
                                good = false;
                                break;
                            }
                        }
                        if (good == false)
                            break;
                    }
                    if (good) {
			// If we get here, there were no intersections between any of the Wavesets for these two rows
                        for (int cc = 0; cc < map[zz].size(); cc++) {
                            map[ii].push_back(map[zz][cc]);
                            CompressionMap[map[zz][cc]] = ii;		// ii should be the new location
                        }
                        map[zz].clear();
                        done2[zz] = true;
                    }
                }
            }
        }
    }
}

bool RA_HDLTSMap::
Compatible(unsigned int ws1, unsigned int ws2) const
{
    if (ws1 == ws2)
        return true;
    if ((Pin >= Parent.CCellInfo.size()) || (Parent.CCellInfo[Pin] == NULL))
        return false;
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it1 = ((RA_HDLTSMap *)this) -> Data.find(ws1);
    std::map<unsigned int, std::vector<XSWavesetInfo> >::iterator it2 = ((RA_HDLTSMap *)this) -> Data.find(ws2);
    if ((it1 == Data.end()) || (it2 == Data.end()))
        return false;
    int num_intersect = 0;
    int num_wfc = Parent.GetParent().GetNumWFCompilers();
    if (it1 -> second.size() < num_wfc)
        it1 -> second.resize(num_wfc);
    if (it2 -> second.size() < num_wfc)
        it2 -> second.resize(num_wfc);
    for (int wfc = 0; wfc < num_wfc; wfc++) {
        if (it1 -> second[wfc].Valid() && (it2 -> second[wfc].Valid())) {
            num_intersect++;
            WavesetId wsid1(ws1);
            int wftagid1 = wsid1.GetWFTAliasGroupId();
            int wf1 = (wftagid1 < Parent.CCellInfo[Pin] -> CellInfo.size()) ? Parent.CCellInfo[Pin] -> CellInfo[wftagid1][wfc].WFRowId : -1;
            WavesetId wsid2(ws2);
            int wftagid2 = wsid2.GetWFTAliasGroupId();
            int wf2 = (wftagid2 < Parent.CCellInfo[Pin] -> CellInfo.size()) ? Parent.CCellInfo[Pin] -> CellInfo[wftagid2][wfc].WFRowId : -1;
            WFTAliasGroupId wftag1(wftagid1);
            WFTAliasGroupId wftag2(wftagid2);
            unsigned int wftnameid1 = wftag1.GetWFTNameId();
            unsigned int wftnameid2 = wftag2.GetWFTNameId();
            if ((wftnameid1 != UTLBaseWrapper::InvalidID) && (wftnameid2 != UTLBaseWrapper::InvalidID) && (Parent.GetDisableCompression(wftnameid1, wfc) || Parent.GetDisableCompression(wftnameid2, wfc)))
                return false;
            if (UTLWFCompilerSupport::WFTableRowCompatible(wf1, wf2) == false)
                return false;
        }
    }
    return (num_intersect > 0) ? true : false;
}

bool RA_HDLTSMap::
Exclusive(unsigned int ref, unsigned int ot) const
{
    if (ref == ot)
        return true;
    std::map<unsigned int, std::vector<XSWavesetInfo> >::const_iterator it1 = Data.find(ref);
    std::map<unsigned int, std::vector<XSWavesetInfo> >::const_iterator it2 = Data.find(ot);
    if ((it1 == Data.end()) || (it2 == Data.end()))
        return false;
    int num_intersect = 0;
    int num_wfc = it1 -> second.size();
    if (num_wfc > it2 -> second.size())
        num_wfc = it2 -> second.size();
    for (int wfc = 0; wfc < num_wfc; wfc++)
        if (it1 -> second[wfc].Valid() && (it2 -> second[wfc].Valid()))
            return false;
    return true;
}


// Get LTSA assignment for specified information
int RA_HDLTSMap::
GetLTSA(int wfcomp, unsigned int waveset_id) const
{
    std::map<unsigned int, int>::const_iterator it1 = Assignments.find(waveset_id);
    if (it1 != Assignments.end())
        return it1 -> second;
    return -1;
}

void RA_HDLTSMap::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sRA_HDLTSMap for Pin %d\n", GetIndent(indent), Pin);
    std::map<unsigned int, std::vector<XSWavesetInfo> >::const_iterator it1;
    for (it1 = Data.begin(); it1 != Data.end(); ++it1) {
        bool do_header = true;
        for (int wfc = 0; wfc < it1 -> second.size(); wfc++) {
            if (it1 -> second[wfc].Valid()) {
                if (do_header) {
                    WFTAliasGroupId wftag(it1 -> second[wfc].Waveset.GetWFTAliasGroupId());
                    UTLWFTNameSupport wftname(wftag.GetWFTNameId());
                    int lts = GetLTSA(wfc, it1 -> first);
                    fprintf(file, "%sWFTAG %5d, WFTRef %15s, AliasGroupId %2d, Data %3d, Dir %2d: LTS %d\n", GetIndent(indent+1), (int)wftag, (const char *)wftname.GetName(),
                        wftag.GetAliasGroupId(), it1 -> second[wfc].Waveset.GetData(), it1 -> second[wfc].Waveset.GetDirection(), lts);
                    do_header = false;
                }
                fprintf(file, "%sWFC %2d: Flags 0x%04X, GCells: ", GetIndent(indent+3), wfc, it1 -> second[wfc].Flags);
                bool first = true;
                for (std::set<unsigned int>::const_iterator it2 = it1 -> second[wfc].GCells.begin(); it2 != it1 -> second[wfc].GCells.end(); ++it2) {
                    UTLGCellSupport gcell(*it2);
                    if (first == false)
                        fprintf(file, ", ");
                    fprintf(file, "%d (%c - %d)", *it2, gcell.GetAlias(Pin), gcell.GetCellId());
                    first = false;
                }
                fprintf(file, "\n");
            }
        }
    }
}

