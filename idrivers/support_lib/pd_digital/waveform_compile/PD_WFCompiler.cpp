// ***************************************************************************** 
// PD_WFCompiler.cpp

#include <cinttypes> //32_to_64_porting
#include "testerbus/resource/ResourceCache.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "UTLDigitalSupport.h"
#include <Profiler/Region_Timer.hxx>
#include "PD_PatternLV.h"
#include "testerbus/resource/SiteHelper.h" 


#ifdef MAKE_PD_DIGITAL
#include "PDModesCache.h"
#include "pd_support/PDDigitalSupport.h"
#endif // MAKE_PD_DIGITAL

using namespace PD;
using namespace std;
using namespace LTXC::PHX_PD3x;
using namespace UTL;
using namespace LTXC;

// ****************************************************************************

// Array of managers, one per ConcurrentTest section 
static vector<unique_ptr<WFCompilerManager>> managers;

// representative hardware type ids - future support for addition PD instruments
static vector<int> hardwareTypes;

const char *PD_TypeName = "PD";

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

// ---------------------------------------------------------------------------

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

union pd_lookup_t {
    int Word;
    struct {
        unsigned int SliceIndex : 5;
        unsigned int Pin        : 14;
        unsigned int Mk         : 4;
        unsigned int Lts        : 9;
    };
    pd_lookup_t(int wd = -1) : Word(wd) { }
    ~pd_lookup_t() { Word = -1; }
    void Set(int si, int pin, int mk, int lts) { SliceIndex = si; Pin = pin; Mk = mk; Lts = lts; }
    void Set(int si, int pltsa) { SliceIndex = si; Lts = pltsa; Pin = 0x3FFF; Mk = 0xF; }
    bool IsPeriod() const { return ((Pin == 0x3FFF) && (Mk == 0xF)) ? true : false; }
    operator int() const { return Word; };
};

// ***************************************************************************** 
// WFTAliasGroupId class

std::vector<std::pair<unsigned int, int> > WFTAliasGroupId::LUTable;
 
WFTAliasGroupId::
WFTAliasGroupId() : ID(-1)
{
}

WFTAliasGroupId::
WFTAliasGroupId(unsigned int id) : ID(-1)
{
    if ((id >= 0) && (id < LUTable.size()) && (LUTable[id].second >= 0))
        ID = id;
}

WFTAliasGroupId::
WFTAliasGroupId(unsigned int wftnameid, int aliasgroupid) : ID(-1)
{
    if ((wftnameid != UTLBaseWrapper::InvalidID) && (aliasgroupid >= 0)) {
        for (int ii = 0; ii < LUTable.size(); ii++) {
            if ((LUTable[ii].first == wftnameid) && (LUTable[ii].second == aliasgroupid)) {
                ID = ii;
                break;
            }
        }
        if (ID < 0) {
            ID = LUTable.size();
            std::pair<unsigned int, int> temp(wftnameid, aliasgroupid);
            LUTable.push_back(temp);
        }
    }
}

WFTAliasGroupId::
WFTAliasGroupId(const WFTAliasGroupId &ot) : ID(ot.ID)
{
}

WFTAliasGroupId::
~ WFTAliasGroupId()
{
    ID = -1;
}

WFTAliasGroupId &WFTAliasGroupId::
operator=(const WFTAliasGroupId &ot)
{
    ID = ot.ID;
    return *this;
}

// returns index into the array or negative 1 (-1)
WFTAliasGroupId::
operator int() const
{
    return ID;
}

// return valid WFTNameId or UTLBaseWrapper::InvalidID
unsigned int WFTAliasGroupId::
GetWFTNameId() const
{
    if ((ID >= 0) && (ID < LUTable.size()))
        return LUTable[ID].first;
    return UTLBaseWrapper::InvalidID;
}

// return valid AliasGroupId or negative 1 (-1)
int WFTAliasGroupId::
GetAliasGroupId() const
{
    if ((ID >= 0) && (ID < LUTable.size()))
        return LUTable[ID].second;
    return -1;
}

// ***************************************************************************** 
// PDCellRecord struct

PDCellRecord::
PDCellRecord() : WFTAliasGroup(-1), AliasUsage(0), WFRowId(-1), LSBits(0)
{
}

void PDCellRecord::
Set(int aliasgroup, unsigned int wftref, int wfrowid, int lsbits)
{
    WFTAliasGroupId wgi(wftref, aliasgroup);
    WFTAliasGroup = (int)wgi;
    WFRowId = wfrowid;
    LSBits = lsbits;
}

PDCellRecord &PDCellRecord::
operator=(const PDCellRecord &ot)
{
    WFTAliasGroup = ot.WFTAliasGroup;
    AliasUsage = ot.AliasUsage;
    WFRowId = ot.WFRowId;
    LSBits = ot.LSBits;
    return *this;
}

bool PDCellRecord::
operator==(const PDCellRecord &ot) const
{
    return ((WFTAliasGroup == ot.WFTAliasGroup) && (AliasUsage == ot.AliasUsage) && (WFRowId == ot.WFRowId) && (LSBits == ot.LSBits)) ? true : false;
}

bool PDCellRecord::
operator!=(const PDCellRecord &ot) const
{
    return ((*this) == ot) ? false : true;
}

bool PDCellRecord::
PatUsageCompatible(const PDCellRecord &ot) const
{
    // We do not want to compress KAP usage together with non - KAP
    if ((LSBits & WA_KAP) && (ot.LSBits & WA_KAP))
        return true;
    else if ((LSBits & WA_KAP) || (ot.LSBits & WA_KAP))
        return false;
    return true;
}

void PDCellRecord::
Zap()
{
    WFTAliasGroup = -1;
    AliasUsage = 0;
    WFRowId = -1;
    LSBits = 0;
}

bool PDCellRecord::
Valid() const
{
    return (AliasUsage == 0) ? false : true;
}

// ***************************************************************************** 
// WaveformData class

const char *PD::GetWFFormatName(int fmt)
{
    return(fmt == WFNormal ? "WFNormal" : "NoWFFormat");
}

const char *PD::GetMarkerName(PD_Marker mk)
{
    switch(mk) {
    case IOE:         return "IOE";
    case STB:         return "STB";
    case NoMarker:
    default:          return "NMK";
    }
}

const char *PD::GetMarkerUserName(PD_Marker mk)
{
    switch(mk) {
    case IOE:         return "Drive Enable";
    case STB:         return "Compare Data";
    case NoMarker:
    default:          return "NMK";
    }
}

WaveformData::
WaveformData() : UTL_BaseWaveformData(), Markers(), LSBits(0)
{
}

WaveformData::
WaveformData(const WaveformData &ot) : UTL_BaseWaveformData(ot), Markers(ot.Markers), LSBits(ot.LSBits)
{
}

WaveformData::
~ WaveformData()
{
}

WaveformData WaveformData::
operator=(const WaveformData &ot)
{
    Markers = ot.Markers;
    LSBits = ot.LSBits;
    return *this;
}

// Set the marker information in, will return false if the waveform is invalid.
bool WaveformData::
SetEvents(const UTL_StateType *events, PD_Marker *markers, int num_events, int ls_bits)
{
    Markers.clear();
    AddEvents(events, num_events);
    Markers.resize(num_events + 1, NoMarker); // fluffed up for entry state
    for (int ii = 0; ii < num_events; ii++)
        Markers[ii + 1] = markers[ii];
    LSBits = ls_bits;
    return true;
}


PD_Marker WaveformData::
GetMarker(int index) const
{
    if ((index >= 0) && (index < Markers.size()))
         return Markers[index];
    return NoMarker;
}

int WaveformData::
GetLSBits() const
{
    return LSBits;
}

void WaveformData::
DebugDump(FILE *fptr, int indent) const
{
    FILE *fp = (fptr == NULL) ? stdout : fptr;
    const char *events = GetEventString();
    if (events != NULL) {
        int len = strlen(events);  
        if (len > 0) {
            fprintf(fp, "%sWF: %d events, LSBits 0x%02X, Entry %s: ", GetIndent(indent), len, LSBits, UTL_StateName(UTL_StateType(events[0])));
            for (int ii = 1; ii < len; ii++) {
                if (ii > 1)
                    fprintf(fp, ", ");
                fprintf(fp, "[ %20s : %4s ]", UTL_StateName(UTL_StateType(events[ii])), GetMarkerName(GetMarker(ii)));
            }
            fprintf(fp, "\n");
        }
    }
}

// ***************************************************************************** 
// WFCompilerManager class

// Array of WFCompilers indexed by GetID() of UTLWFCompilerSupport
std::vector<WFCompiler *> WFCompilerManager::WFComps;

WFCompilerManager::
WFCompilerManager() : ActiveWFCompiler(NULL), EnableMask(), SynchedSites()
{
}
 
WFCompilerManager::
~WFCompilerManager()
{
    ActiveWFCompiler = NULL;
}

// access to WFCompiler, create as needed 
WFCompiler *WFCompilerManager::
GetWFCompiler(unsigned int id, bool create)
{
    if (id != UTLBaseWrapper::InvalidID) {
        if (create) {
        if (id >= WFComps.size())
            WFComps.resize(id + 1, NULL);
        if (WFComps[id] == NULL)
            WFComps[id] = new WFCompiler(id);
            return WFComps[id];
        }
        if (id < WFComps.size())
        return WFComps[id];
    }
    return NULL;
}
 
// interface to events, will create WFCompiler as needed 
bool WFCompilerManager::
ProcessEvent(unsigned int id, UTL_WFC_EXEC_EVENTS event, int data1, intptr_t data2)
{
    if (id != UTLBaseWrapper::InvalidID) {
        if (id >= WFComps.size())
            WFComps.resize(id + 1, NULL);
        if (WFComps[id] == NULL)
            WFComps[id] = new WFCompiler(id);
        if ((event >= UTL_WFC_RESOLVE_EVENT) && (event < UTL_WFC_CARRY_EVENT))
            ActiveWFCompiler = WFComps[id];
        switch(event) {
        case UTL_WFC_DEBUG_DUMP:       
            DebugDump(((data2 != -1) && (data2 != 0)) ? (FILE *)data2 : stdout, (data1 >= 0) ? data1 : 0);
            break;
        }
        return WFComps[id] -> ProcessEvent(event, data1, data2);
    }
    return false;
}

// Access to Active WFCompiler 
WFCompiler *WFCompilerManager::
GetActiveWFCompiler() const
{
    return ActiveWFCompiler;
}


// access to default hardware type 
int WFCompilerManager::
GetHardwareType() // good for now
{
    return (hardwareTypes.size() > 0) ? hardwareTypes[0] : -1;
}

utl_HWAttr WFCompilerManager::
GetHardwareTypes() 
{
    utl_HWAttr attr;
    for (int ii = 0; ii < hardwareTypes.size(); ii++)
        attr += hardwareTypes[ii];
    return attr;
}

// Reports hardware Types to the system software.
void WFCompilerManager::
ReportHWTypes(const std::vector<int> &hwtypes) 
{
    static bool HWTypesReported = false;
    if (HWTypesReported)
        return;
    int ii;
    hardwareTypes.clear();
    for (ii = 0; ii < hwtypes.size(); ii++)
        if (hwtypes[ii] >= 0)
            hardwareTypes.push_back(hwtypes[ii]);
    HWTypesReported = true;
}

void WFCompilerManager::
RemoveWFCompiler(unsigned int id)
{
    if (id < WFComps.size())
        WFComps[id] = NULL;
}

struct WFDef {
        int NEvents;
        UTL_StateType Events[4];
        PD_Marker Markers[4]; 
        int LSBits;
};

static int LSWFNormal = 1; 
static int LSWFAll = LSWFNormal;
static int LSNumBits = NumWFFormats;

static WFDef CpEvents[] = { 
// IONone - no I/O events
{ 0, { UTL_NO_STATE }, { NoMarker }, LSWFAll }, // Nothing
{ 1, { UTL_CP_D }, { STB }, LSWFAll },          // Edge
{ 1, { UTL_CP_F }, { STB }, LSWFAll },          // EdgeFloat
{ 1, { UTL_CP_FNOT }, { STB }, LSWFAll },       // EdgeValid
       // IOBidirect events
{ 1, { UTL_DR_OFF }, { IOE }, LSWFAll },                   // Driver Off
{ 2, { UTL_DR_OFF, UTL_CP_D }, { IOE, STB }, LSWFAll },    // Edge
{ 2, { UTL_DR_OFF, UTL_CP_F }, { IOE, STB }, LSWFAll },    // EdgeFloat
{ 2, { UTL_DR_OFF, UTL_CP_FNOT }, { IOE, STB }, LSWFAll }, // EdgeValid
};

static WFDef DrEvents[] = {
// IONone - no I/O events
{ 0, { UTL_NO_STATE }, { NoMarker }, LSWFNormal } // Nothing
};


// Array of Translation Tables, drive and compare
vector<UTL_WaveformLib *> &WFCompilerManager::TransTables()
{
    static vector<UTL_WaveformLib *> *instance = new vector<UTL_WaveformLib *>;
    return *instance;
}

// Generation of Translation Tables 
bool WFCompilerManager::
GenerateTranslationTables()
{
    int ii = 0;
    // Only proceed if there is atleast one valid hardware type
    if ((hardwareTypes.size() > 0) && TransTables().empty()) {
        TransTables().resize(UTL_AllWFTypes, NULL);
        TransTables()[UTL_DriveWFType] = new UTL_WaveformLib(UTL_DriveWFType);
        for (ii = 0; ii < (sizeof(DrEvents) / sizeof(DrEvents[0])); ii++) {
            WaveformData *wf = new WaveformData();
            if (wf -> SetEvents(DrEvents[ii].Events, DrEvents[ii].Markers, DrEvents[ii].NEvents, DrEvents[ii].LSBits))
                TransTables()[UTL_DriveWFType] -> AddWaveform(*wf);
        }
        TransTables()[UTL_DriveWFType] -> SubmitToUnison(hardwareTypes[0], PD_TypeName);
        TransTables()[UTL_CompareWFType] = new UTL_WaveformLib(UTL_CompareWFType);
        for (ii = 0; ii < (sizeof(CpEvents) / sizeof(CpEvents[0])); ii++) {
            WaveformData *wf = new WaveformData();
            if (wf -> SetEvents(CpEvents[ii].Events, CpEvents[ii].Markers, CpEvents[ii].NEvents, CpEvents[ii].LSBits))
                TransTables()[UTL_CompareWFType] -> AddWaveform(*wf);
        }
        TransTables()[UTL_CompareWFType] -> SubmitToUnison(hardwareTypes[0], PD_TypeName);
        return true;
    }
    return false;
} // Reviewed till here- Henk
 
// Access to TranslationTables 
const UTL_WaveformLib *WFCompilerManager::
GetTranslationTable(bool is_compare)
{
    if (TransTables().size() > 0)
        return (is_compare) ? TransTables()[UTL_CompareWFType] : TransTables()[UTL_DriveWFType];
    return NULL;
}

static std::string pd_FormatEventString(const char *events)
{
    std::string ret;
    if (events != NULL) {
        int len = strlen(events);
        char buff[1024];
        for (int ii = 0; ii < len; ii++) {
            sprintf(buff, "%20s", UTL_StateName(UTL_StateType(events[ii])));
            ret += buff;
        }
    }
    return ret;
}

// Task under DebugDump event 
void WFCompilerManager::DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sStart of PD WFCompilerManager::DebugDump()\n", GetIndent(indent));
    fprintf(file, "%sActiveWFCompiler = %s\n", GetIndent(indent+1), (ActiveWFCompiler != NULL) ? (const char *)(ActiveWFCompiler->GetParentName()) : "NULL");
    std::ostringstream ostr;
    ostr << GetIndent(indent+1) << "EnableMask = " << EnableMask << std::endl;
    ostr << GetIndent(indent+1) << "SynchedSites = " << SynchedSites << std::endl;
    fprintf(file, "%s", ostr.str().c_str());
    fprintf(file, "%sEnd of PD WFCompilerManager::DebugDump()\n", GetIndent(indent));
}

// Debug Dump of Translation Table
void WFCompilerManager::
DumpTranslationTable(bool is_compare, FILE *fp, int indent)
{
    if (TransTables().size() > 1) {
        const UTL_WaveformLib *lib = (is_compare) ? TransTables()[UTL_CompareWFType] : TransTables()[UTL_DriveWFType];
        if (lib != NULL) {
            int num_unique = lib -> GetNumWaveforms();
            fprintf(fp, "%s PD TranslationTable for %s has %d unique waveforms\n", GetIndent(indent), is_compare ? "Compare" : "Drive", num_unique);
            for (int ii = 0; ii < num_unique; ii++) {
                const UTL_UniqueWaveform &uwf = (*lib)[ii];
                int num_wf = uwf.GetNumWaveforms();
                fprintf(fp, "\n%s    Waveform %d has %d waveforms:  %s\n", GetIndent(indent), ii, num_wf, pd_FormatEventString(uwf.GetEventString()).c_str());
                for (int zz = 0; zz < num_wf; zz++) {
                    const PD::WaveformData &wf = static_cast<const PD::WaveformData &>(uwf[zz]);
                    wf.DebugDump(fp, indent+2);
                }
            }
        }
    }
}

// singleton access 
WFCompilerManager *WFCompilerManager::instance()
{
    int section = UTLRuntimeSupport::GetActiveSection();
    if (section < 0)
        section = 0; // can be -1 on non concurrent configs

    // Should do managers.resize(section + 1), but that doesn't compile
    while (section >= managers.size())
        managers.push_back(unique_ptr<WFCompilerManager>(static_cast<WFCompilerManager*>(0)));

    if (managers[section].get() == NULL)
        managers[section] = unique_ptr<WFCompilerManager>(new WFCompilerManager());

    return managers[section].get();
}

void WFCompilerManager::SyncToActiveSites()
{
    Region_Timer rt("WFCompilerManager::SyncToActiveSites()", __FILE__, __LINE__, 0);
    using namespace LTXC::PHX_PD3x::SEG1::PD3; 

    static unsigned int PSR_MODE_STB_DisableFail_bits = (PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
    static unsigned int PSR_MODE_STB_EnableFail_bits  = (PSR_MODE_STB_MASK_WE);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const LTXC::Cosmos::BitMask ActiveSites = hwc.getSites();
    if ((SynchedSites != ActiveSites) && (ActiveWFCompiler != NULL)) {
        unsigned int id = ActiveWFCompiler->GetID();
        Core::Register &reg(hwc.getRegister());
        LTXC::Cosmos::BitMask AddSites = ActiveSites - SynchedSites;
        LTXC::Cosmos::BitMask DelSites = SynchedSites - ActiveSites;

        Core::SiteHelper siteHelper;
        LTXC::Core::Resource wfcActivePins(ActiveWFCompiler->GetWFCResource());
         if (DelSites.any()) {
             siteHelper.changeSites(DelSites);
             // Process the deleted site resources, iters will only operate on select site Rsrcs.
             for (Core::SegmentRsrcIter segItr(wfcActivePins); !segItr.atEnd(); ++segItr) {
                 reg.setResource(*segItr);
                 reg.write(PSR_MODE_STB, PSR_MODE_STB_DisableFail_bits);
             }
         } // if (DelSites.any())
        if (AddSites.any()) {
            siteHelper.changeSites(AddSites);
            // Process the added site resources, iters will only operate on select site Rsrcs.
            // Only enable comparator for (AddRes & EnableMask) resources
            wfcActivePins &= EnableMask;
            for (Core::SegmentRsrcIter segItr(wfcActivePins); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(PSR_MODE_STB, PSR_MODE_STB_EnableFail_bits);
            }
        } // if (AddSites.any())
        // Update the SynchedSites with ActiveSites
        SynchedSites = ActiveSites;
    } // if ((SynchedSites != ActiveSites) && ...)
    
}

void WFCompilerManager::ResetEnableMask()
{
    Core::ResourceManager& refMgr = Core::ResourceManager::Reference();
    // Clear the enable resource mask (e.g., start of PatternSetup execution)
    EnableMask = refMgr.getNullResource();
    // Save the initial WFCompiler low-speed sites
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const LTXC::Cosmos::BitMask& ActiveSites = hwc.getSites();
    SynchedSites = ActiveSites;
}

void WFCompilerManager::UpdateSetActivePins(const LTXC::Core::Resource& tpRes)
{
    LTXC::Core::ResourceCache tpResCache(tpRes);
    if (ActiveWFCompiler != NULL) {
        const LTXC::Core::Resource& wfcRes = ActiveWFCompiler->GetWFCResource();
        const LTXC::Core::ResourceCache wfcResCache(wfcRes);
        EnableMask -= wfcResCache;  // Remove the resources for currrently active site
    }
    EnableMask += tpResCache; // Add resources bits for currently active site
}

void WFCompilerManager::UpdateSetCompareMode (const LTXC::Core::Resource& tpRes, bool flag)
{
    LTXC::Core::ResourceCache tpResCache(tpRes);
    if (flag) {
        EnableMask += tpResCache; // Set resources bits for currently active site
    }
    else {
        EnableMask -= tpResCache; // Remove resources bits for currently active site
    }
}
// ***************************************************************************** 
// WFCompiler class

WFCompiler::
WFCompiler(unsigned int id) : ID(id), WFCompId(-1), TransactionCount(0), Slices(), ValidPins(), BoardSlice(), PMCache(), PMRes(),
                              UniqueSlotUsage(), IsHWMS(false), PMRows(), PMRowByPgid(), WFCResource(),
                              ChHash1(0), ChHash2(0), NonPatternRes(), failLoopBack(false)
{
    ResAllocator *RA = GetResouceAllocator();
    if (RA != NULL)
        WFCompId = RA -> SubmitWFCompiler(*this);
    UTLWFCompilerSupport wfcomp(ID);
    
    failLoopBack = (getenv("PD_FAIL_LOOPBACK") != NULL);

}

WFCompiler::
~WFCompiler()
{
    int ii;
    for (ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            delete Slices[ii];
    Slices.clear();
    for (ii = 0; ii < PMRows.size(); ii++)
        if (PMRows[ii] != NULL)
            delete PMRows[ii];
    PMRows.clear();
    PMRowByPgid.clear();
    PMRes.clear();
    ResAllocator *RA = GetResouceAllocator();
    if (RA != NULL)
        RA -> UnsubmitWFCompiler(WFCompId);
    WFCompilerManager::RemoveWFCompiler(ID);
}

// Access to member information
unsigned int WFCompiler::
GetID() const
{
    return ID;
}

UTLWFCompilerSupport WFCompiler::
GetGenericCompiler() const
{
    return (const UTLWFCompilerSupport)UTLWFCompilerSupport(ID);
}

int WFCompiler::
GetNumSlices() const
{
    return Slices.size();
}

WFCompilerSlice *WFCompiler::
GetSlice(int index)
{
    if ((index >= 0) && (index < Slices.size()))
        return Slices[index];
    return NULL;
}

int WFCompiler::
FindSliceIndex(const UTLDigitalSlice &slice) const
{
    for (int ii = 0; ii < Slices.size(); ii++)
        if ((Slices[ii] != NULL) && (Slices[ii] -> Slice == slice))
            return ii;
    return -1;
}

int WFCompiler::
GetNumPgids() const
{
    return ValidPins.size();
}

bool WFCompiler::
IsValidPgid(int pin) const
{
    if ((pin >= 0) && (pin < ValidPins.size()))
        return ValidPins[pin];
    return false;
}

// Execute WFCompiler event 
bool WFCompiler::
ProcessEvent(UTL_WFC_EXEC_EVENTS event, int data1, intptr_t data2)
{
    try {
        if ((Slices.empty()) && (event != UTL_WFC_RESOLVE_EVENT))
            return true;
        switch(event) {
        case UTL_WFC_RESOLVE_EVENT:      return !data1 ? true : Resolve(); // data1 in this case is the dirty bit
        case UTL_WFC_COMPILE_EVENT:      return Compile(); 
        case UTL_WFC_EXECUTE_EVENT:      return Execute();
        case UTL_WFC_CARRY_EVENT:        return true; // Presently we do not do anything on a Carry event
        case UTL_WFC_PINMODE_LOAD_EVENT: return ExecutePinModes();
        case UTL_WFC_TESTPIN_EVENT:      return ProcessTestPins();
        case UTL_WFC_REPORT_EVENT:       return CompileInfo(data1);
        case UTL_WFC_VALIDATE_EVENT:     return TimingValidate((data1 >= 0) ? data1 : 0, (data2 == 0) ? false : true);
        case UTL_WFC_DEBUG_DUMP:       
            DebugDump(((data2 != -1) && (data2 != 0)) ? (FILE *)data2 : stdout, (data1 >= 0) ? data1 : 0);
            return true;
            break;
        default:
            break;
        }
    }
    catch(std::runtime_error &e) {
        std::ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
    }
    return false;
}

// Task under RESOLVE event 
bool WFCompiler::
Resolve()
{
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    bool status = SetupWFCompiler();
    if ((status) && (Slices.size() > 0)) {
        if (ResolvePinModes() == false)
            status = false;
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> Resolve() == false))
                status = false;
    }
    if (status == false) {
        UTLWFCompilerSupport wfcomp(ID);
        wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
    }
    return status;
}

// Task under COMPILE event 
bool WFCompiler::
Compile()
{
    SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
    bool status = false;
    ResAllocator *RA = GetResouceAllocator();
    if ((RA != NULL) && RA -> ExecPrep()) {
        status = true;
        // note low-jitter processing is only done once per namespace and not per slice
        // if the MasterCellList within a slice has changed all cells within that slice are invalid
        // the resource allocator has the most up-to date addresses for the cells in the slice's cell list for all pattern
        // setups within this namespace so if the WFCompiler's slice has not been updated since the resource
        // allocator was last updated for that slice the cell list needs to be updated
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++) {
            if ((Slices[slice_index] != NULL) && RA->GetSliceTransactionCount(slice_index) != Slices[slice_index]->TransactionTracker)
            {
                if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> Compile() == false))
                   status = false;
                Slices[slice_index]->TransactionTracker = RA->GetSliceTransactionCount(slice_index);
            }
        }
            
    }
    if (status == false) {
        UTLWFCompilerSupport wfcomp(ID);
        wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if (Slices[slice_index] != NULL)
                Slices[slice_index] -> ResetMCLs();
    }
    return status;
}

class PinmodeLoad : public LTXC::Cosmos::FutureData {
public:
    PinmodeLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff);
    virtual void UserCode();
private:
   const Core::Resource &AllRes;
   const Core::DmaScatterBuffer &DmaBuff;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

   ~PinmodeLoad();  // Only deletable by base class destroy method
    PinmodeLoad(const PinmodeLoad&);
    PinmodeLoad &operator=(const PinmodeLoad&);
};

PinmodeLoad::
PinmodeLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff) :
    FutureData(),
    AllRes(all_res),
    DmaBuff(dma_buff),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

PinmodeLoad::
~PinmodeLoad()
{
    // Intentionally left blank
}

void PinmodeLoad::
UserCode()
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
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
        Cosmos::BaseException::clearException();
    }
}
// Task under EXECUTE event 
bool WFCompiler::
ExecutePinModes()
{
    Region_Timer rt("WFCompiler::ExecutePinModes()", __FILE__, __LINE__, 0);
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    bool status = true;
    // Hold all channels and then have the PinModes re-enable the pins through ActiveSites.
    // This is the most efficient method for setting up everything  to HOLD short of multi-threading
    // to each segment.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Reset the mask before updating with PinModes execution below
    WFCompilerManager::instance()->ResetEnableMask();

    // Execute PinModes 
    for (int ii = 0; ii < PMRes.size(); ii++) {
        if (PMRes[ii].any()) {
            switch(ii) {
                case PM_CmpPat: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            if (failLoopBack == false) {
                                reg.write(TG_MODE_STB, TG_MODE_STB_STB_WE);
                                reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE);
                            }
                        }
                        WFCompilerManager::instance() -> UpdateSetCompareMode(PMRes[ii], true);
                    }
                    break;
                case PM_CmpOff: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_STB, TG_MODE_STB_STB_WE);
                            reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
                        }
                    }
                    break;
                case PM_LdOff: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE);
                        }
                    }
                    break;
                case PM_LdActiveLoad: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT);
                            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE | (0x1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET));
                        }
                    }
                    break;                    
                case PM_LdRLoad: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT);
                            reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE | (0x2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET)); 
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }
    return status;
}

bool WFCompiler::
Execute()
{
    bool status = true; 
    ResAllocator *RA = GetResouceAllocator();
    if ((RA != NULL) && RA -> Execute(WFCompId)) {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        UTLWFCompilerSupport wfcomp(ID);
        static unsigned int PSRMODE_MASK = PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK;
        UTL::PinML pins = wfcomp.GetPins();
        if (pins.GetNumPins() > 0) {
            SitesContext site_cxt(LOADED_SITES_TYPE);  // will cause LoadedSites to be enforced for the duration of this scope
            const Core::Resource &all_res = ResAllocatorManager::GetSegmentResources();
            for (Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                if (failLoopBack == false) {
                    reg.write(PSR_MODE_STB, PSRMODE_MASK);
                }
            }
        }
        ExecutePinModes(); 
        if (NonPatternRes.any()) {  // Insure PinMode only pins don't have retrigger issues
            for (Core::SegmentRsrcIter segItr(NonPatternRes); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(TG_MASK, TG_MASK_MSKSTB);
            }
        }
        // Execute all the Slices
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> Execute() == false))
                status = false;
    }
    if (status == false) {
        UTLWFCompilerSupport wfcomp(ID);
        wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
    }
    return status;
}
// Task under TestPins event 
bool WFCompiler::
ProcessTestPins()
{
    if (failLoopBack == true)
        return true;

    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    static unsigned int PSR_MODE_STB_DisableFail_bits = (PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
    static unsigned int PSR_MODE_STB_EnableFail_bits  = (PSR_MODE_STB_MASK_WE);
    // PERF - Need to verify execution time of this method on HW.
    //        It needs to be less than 200us, preferably less than 50us
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid() && (ValidPins.size() > 0)) {
        bool status = true;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
    // Mask all WFCompiler pins off
    PinML pins = wfcomp.GetPins();
        if (pins.Valid()) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            const Core::Resource all_res(ipins.GetFilteredTesterBusResource());
            for ( Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr ) {
                reg.setResource(segItr.getRsrcId());
                reg.write(PSR_MODE_STB, PSR_MODE_STB_DisableFail_bits); // Disable these pins
            }
        }
        // Enable the care pins
        pins = wfcomp.GetCachedTestPins();
        if (pins.Valid()) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            const Core::Resource tpres(ipins.GetFilteredTesterBusResource());
            for ( Core::SegmentRsrcIter segItr(tpres); !segItr.atEnd(); ++segItr ) {
                reg.setResource(*segItr);
                reg.write(PSR_MODE_STB, PSR_MODE_STB_EnableFail_bits); // Enable these pins
            }
            // Update the EnableMask with tpres resources
            WFCompilerManager::instance()->UpdateSetActivePins(tpres);
        }
        if (status == false)
            wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
        return status;
    }
    return false;
}

// Task under Compile Info event 
bool WFCompiler::
CompileInfo(int pgid) const
{
    bool status = true;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid() && (ValidPins.size() > 0)) {
        int slice_index = 0;
        for (slice_index = 0; slice_index < Slices.size(); slice_index++)
            if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> CompileInfo(Slices.size(), pgid) == false))
                status = false;
        if (IsHWMS)
            fprintf(stdout, "%sHardware Multsite feature enabled.\n", GetIndent(1));
        fprintf(stdout, "%sSlot segment usage:\n", GetIndent(1));
        std::map<int, std::vector<std::set<std::pair<int, int> > > > slot_info;
        std::map<int, std::set<int> > site_usage;
        for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
            if (Slices[slice_index] != NULL) {
                const UTLDigitalSlice &slice = Slices[slice_index] -> GetSlice();
                PinML SPins = wfcomp.GetPins(slice);
                utl_IPinML iSPins = UTL_GetInternalPinML(SPins);
                iSPins.SetFilter(WFCompilerManager::GetHardwareTypes());
                int npins = iSPins.GetNumPins();
                int nsites = 0;
                const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                int ii = 0;
                for (ii = 0; ii < npins; ii++) {
                    for (int si = 0; si < nsites; si++) {
                        const utl_PinSRec rec = iSPins.GetFilteredPinRec(sites[si], ii);
                        int res = rec.GetResource();
                        if (res >= 0) {
                            int slot = rec.GetBoardSlot();
                            int seg = (rec.GetBoardChannel()) / MAX_RESOURCES_PER_SEGMENT;
                            if (slot_info[slot].size() < NUM_SEGMENTS)
                                slot_info[slot].resize(NUM_SEGMENTS);
                            int site = IsHWMS ? sites[si] : NO_SITES;
                            slot_info[slot][seg].insert(std::pair<int, int>(slice_index, site));
                            site_usage[site].insert(slot);
                        }
                    }
                }
            }
        }
        for (std::map<int, std::vector<std::set<std::pair<int, int> > > >::iterator slit = slot_info.begin(); slit != slot_info.end(); ++slit) {
            fprintf(stdout, "%sSlot %2d usage: ", GetIndent(2), slit -> first);
            int num = 0;
            std::set<int> sites_used;
            for (int seg = 0; seg < NUM_SEGMENTS; seg++) {
                if (slit -> second[seg].size() > 0) {
                    const std::pair<int, int> &sinfo = *(slit -> second[seg].begin()); // get first entry. There should only be 1
                    sites_used.insert(sinfo.second);
                    if (num++ > 0)
                        fprintf(stdout, ", ");
                    if (IsHWMS && (Slices.size() > 1)) { // HWMS and MTD
                        fprintf(stdout, "Seg%d (%s, DataRatio %d, Site %d)", seg+1, (const char *)Slices[sinfo.first] -> GetDomainName(), Slices[sinfo.first] -> GetSlice().GetDataRatio(), sinfo.second);
                    }
                    else if (IsHWMS) { // HWMS only
                        fprintf(stdout, "Seg%d (Site %d)", seg+1, sinfo.second);
                    }
                    else if (Slices.size() > 1) { // MTD only
                        fprintf(stdout, "Seg%d (%s, DataRatio %d)", seg+1, (const char *)Slices[sinfo.first] -> GetDomainName(), Slices[sinfo.first] -> GetSlice().GetDataRatio());
                    }
                    else // Normal usage
                        fprintf(stdout, "Seg%d", seg+1);
                }
            }
            num = 0;
            for (std::set<int>::iterator si1 = sites_used.begin(); si1 != sites_used.end(); ++si1)
                if (site_usage[*si1].size() > 1)
                    num++;
            fprintf(stdout, " -------- %d Global Fail connections needed.\n", num);
        }
        if (status == false) {
            UTLWFCompilerSupport wfcomp(ID);
            wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
        }
    }
    return status;
}

// Task under Timing Validate event 
bool WFCompiler::
TimingValidate(int indent, bool show_header) const
{
    bool status = true;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid() && (ValidPins.size() > 0)) {
        if (show_header) {
            fprintf(stdout, "%sPD3x Digital: MasterClock %12.9LfMHz, LSB %12.9Lfns\n", GetIndent(indent), UTLTestProgSupport::GetActiveMasterClock() / 1e6, ResAllocatorManager::GetMarkerLSB() * 1e9);
            fprintf(stdout, "%s%s : Greater than or equal to %12.9Lfns\n", GetIndent(indent+1), "Marker Retrigger",ResAllocatorManager::GetMarkerRetrigger() * 1e9);
            fprintf(stdout, "%sNote: Unless a marker is masked, it is subject to retrigger violations. Most timesets have multiple characters combined and use the Format Table\n", GetIndent(indent+1));
            fprintf(stdout, "%s      to switch between them. A marker suppressed by the Format Table is not masked from retrigger violations.\n\n", GetIndent(indent+1));
        }
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> TimingValidate(indent) == false))
                status = false;
        if (status == false) {
            fprintf(stdout, "\n");
            wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
        }
    }
    return status;
}

// Task under DebugDump event 
void WFCompiler::
DebugDump(FILE *file, int indent) const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (ValidPins.size() == 0)
        return;
    fprintf(file, "%sWFCompiler for %s (%d), RA WFCompId %d, NumPgids %zd, Num Slices %zd\n", 
        GetIndent(indent), (const char *)wfcomp.GetParentName(), ID, WFCompId, ValidPins.size(), Slices.size());
    int ii = 0;
    for (ii = 0; ii < PMRows.size(); ii++) {
        if (PMRows[ii] != NULL) {
            fprintf(file, "%sPinMode Row %d:\n", GetIndent(indent+1), ii);
            PMRows[ii] -> DebugDump(file, indent+2);
        }
    }
    for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
        if (Slices[slice_index] != NULL)
            Slices[slice_index] -> DebugDump(file, indent+1);
    std::ostringstream ostr;
    ostr << WFCResource;
    fprintf(file, "%sWFCResource: %s\n", GetIndent(indent+2), ostr.str().c_str());
    // Dump the LTSA Manager dump as part of WFCompiler (till it has its own path for DebugDump())
    ResAllocator *RA = GetResouceAllocator();
    if (RA != NULL) {
        RA->DebugDump(file, indent);
    }
}

// Resource Manager that represents my data 
ResAllocator *WFCompiler::
GetResouceAllocator() const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        UTLPatternNamespaceSupport ns = wfcomp.GetPatternNameSpace();
        if (ns.Valid())
            return ResAllocatorManager::instance() -> GetResourceAllocator(ns.GetID());
    }
    return NULL;
}

// Will return index of first Slice reported 
int WFCompiler::
SetBoardSlice(int board_index, int slice_index)
{
    if (board_index >= 0) {
        if (board_index >= BoardSlice.size())
            BoardSlice.resize(board_index + 1, -1);
        if (BoardSlice[board_index] < 0) {
            BoardSlice[board_index] = slice_index;
            return slice_index;
        }
        else
            return BoardSlice[board_index];
    }
    return -1;
}

// return Compiler's index into Resource Allocator
int WFCompiler::
GetWFCompilerId() const
{
    return WFCompId;
}

// Return PinMode usage signature
int WFCompiler::
GetPinModeSignature(int pgid) const
{
    if ((pgid >= 0) && (pgid < PMRowByPgid.size())) {
        int index = PMRowByPgid[pgid];
        if ((index >= 0) && (index < PMRows.size()) && (PMRows[index] != NULL))
            return PMRows[index] -> GetPinModeSignature();
    }
    return 0;
}


// Initial setup and incremental update of WFCompiler structure 
bool WFCompiler::
SetupWFCompiler()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;

        std::set<int> wfc_pins;
        if (wfcomp.GetPins().Valid()) {
            utl_IPinML iPins = UTL_GetInternalPinML(wfcomp.GetPins());
            iPins.SetFilter(WFCompilerManager::GetHardwareTypes());
            for (utl_IPinMLIter pinIter = iPins.Begin (NO_SITES); !pinIter.End (); ++pinIter)
                wfc_pins.insert((*pinIter).GetPgid());
        }
        if (wfc_pins.empty()) {
            for (int ii=0; ii<Slices.size(); ++ii)
                if (Slices[ii] != NULL)
                    delete Slices[ii];
            Slices.clear();
            return true;
        }

        // Check for a change in Slices
        int slice_index = 0, ii = 0, nslices = 0;
        UTLDigitalSliceIter it1 = wfcomp.GetDigitalSliceIter(); 
        for (it1.Begin(); !it1.End(); ++it1)
            nslices++;
        bool need_rebuild = false;
        std::vector<WFCompilerSlice *>tslices(nslices);
        std::vector<bool> slice_reused(nslices, false);
        int num_pd_slices = 0;
        for (it1.Begin(); !it1.End(); ++it1) {
            bool slice_needed = false;
            UTLDigitalSlice slice = *it1;
            PinML slice_pins = wfcomp.GetPins(slice);
            if (slice_pins.GetNumPins() > 0) {
                utl_IPinML ipins = UTL_GetInternalPinML(slice_pins);
                ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                Core::Resource res(ipins.GetFilteredTesterBusResource());
                if (res.any()) {
                    slice_needed = true;
                    num_pd_slices++;
                }
            }
            if (slice_needed) {
                for (ii = 0; ii < Slices.size(); ii++) {
                    if ((Slices[ii] != NULL) && (Slices[ii] -> GetSlice() == slice)) {
                        if (slice_index != ii) {            // Atomic change, delete slice and start again
                            delete Slices[ii];
                            Slices[ii] = NULL;
                            need_rebuild = true;
                        }
                        else {
                            tslices[slice_index] = Slices[ii];
                            Slices[ii] = NULL;
                            slice_reused[ii] = true;
                        }
                        break;
                    }
                }
                if (tslices[slice_index] == NULL) {
                    tslices[slice_index] = new WFCompilerSlice(*this, slice_index, slice);
                    need_rebuild = true;
                }
            }
            slice_index++;
        }
        for (ii = 0; ii < Slices.size(); ii++) {        // clean out any deleted slices
            if (Slices[ii] != NULL) {
                delete Slices[ii];
                need_rebuild = true;
            }
        }
        Slices.clear();
        Slices = tslices;
        if (num_pd_slices == 0) return true;

        // Resolve and validate global attributes
        bool complete_rebuild = false;
        if (ValidatePinUsage(need_rebuild, complete_rebuild) == false)
            status = false;
        else if (complete_rebuild) {
        // start from scratch
            for (ii = 0; ii < Slices.size(); ii++) {
                if (slice_reused[ii]) {
                    UTLDigitalSlice slice = Slices[ii] -> GetSlice();
                    delete Slices[ii];
                    Slices[ii] = new WFCompilerSlice(*this, ii, slice);
                }
            }           
        }

        // Resync the PinMode arrays, has to be before ResyncAliasGroups()
        bool pinmode_changed = ResyncPinModes();

        // Validate PinMode usage
        for (ii = 0; ii < PMRows.size(); ii++)
            if ((PMRows[ii] != NULL) && (PMRows[ii] -> Validate() == false))
                status = false;

        // Call the Slices to setup
        if (status)
            for (slice_index = 0; slice_index < Slices.size(); slice_index++)
                if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> SetupWFCompiler() == false))
                    status = false;
        return status;
    }
    return false;
}

#define MAX_SLOTS 60

bool WFCompiler::
ValidatePinUsage(bool force_rebuild, bool &complete_rebuild)
{
    UTLWFCompilerSupport wfcomp(ID);
    UTLDigitalSetupSupport digsetup(ID);
    complete_rebuild = false;
    if (wfcomp.Valid() && digsetup.Valid()) {
        bool status = true;
        bool need_rebuild = force_rebuild;
        bool is_hwms = digsetup.HasHardwareMultisite();
        if (IsHWMS != is_hwms)
            need_rebuild = true;
        int ii = 0, slice_index = 0;
        // Check for a change in ValidPins
        utl_HWAttr PD_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins();
        std::vector<int> pgids;
        int max_pgid = -1;
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        iPins.SetFilter(PD_hwtypes);
        for (utl_IPinMLIter pi1 = iPins.Begin(NO_SITES); !pi1.End(); ++pi1) {
            int pgid = (*pi1).GetPgid();
            pgids.push_back(pgid);
            if (pgid > max_pgid)
                max_pgid = pgid;
        }
        std::vector<bool> vpins(max_pgid + 1, false);
        for (ii = 0; ii < pgids.size(); ii++)
            vpins[pgids[ii]] = true;
        int npgids = max_pgid + 1;
        if ((ValidPins.size() != npgids) || (ValidPins != vpins)) {
            need_rebuild = true;
            complete_rebuild = true;
            ValidPins = vpins;
        }
        unsigned int chan_hash1 = 0x7FFFFFFF, chan_hash2 = 5381; 
        int hwTypePD3x = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x);
        int hwType = WFCompilerManager::GetHardwareType();
        int segs_per_bd = (hwType == hwTypePD3x) ? NUM_SEGMENTS : 0;
        int nsegs = MAX_SLOTS * segs_per_bd; // 60 slots times # segments per board
        std::vector<std::set<int> > segment_sites(nsegs);
        int total_sites = LoadedSites.GetLargestSite() + 1;
        std::vector<std::set<int> > site_segments(total_sites);
        std::vector<std::set<int> > slice_segments(Slices.size());
        std::vector<std::vector<std::set<int> > > slot_usage(Slices.size());
        std::vector<std::vector<int> > seg_slice_usage(Slices.size());
        for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
            seg_slice_usage[slice_index].resize(nsegs, 0);
            if (Slices[slice_index] == NULL) 
                continue;
            slot_usage[slice_index].resize(total_sites);
            int mask = (1 << slice_index);
            const UTLDigitalSlice &slice = Slices[slice_index] -> GetSlice();
            PinML SPins = wfcomp.GetPins(slice);
            utl_IPinML iSPins = UTL_GetInternalPinML(SPins);
            iSPins.SetFilter(PD_hwtypes);
            int npins = iSPins.GetNumPins();
            int nsites = 0;
            const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
            for (ii = 0; ii < npins; ii++) {
                for (int si = 0; si < nsites; si++) {
                    const utl_PinSRec rec = iSPins.GetFilteredPinRec(sites[si], ii);
                    int res = rec.GetResource();
                    if (res >= 0) {
                        int slot = rec.GetBoardSlot();
                        int chan = rec.GetBoardChannel();
                        int seg = chan / MAX_RESOURCES_PER_SEGMENT;
                        int seg_index = (slot * segs_per_bd) + seg;
                        seg_slice_usage[slice_index][seg_index]++;
                        slice_segments[slice_index].insert(seg_index);
                        int site = rec.GetSite();
                        segment_sites[seg_index].insert(site);
                        site_segments[site].insert(seg_index);
                        slot_usage[slice_index][NO_SITES].insert(slot);
                        slot_usage[slice_index][site].insert(slot);
                        // This is needed to detect a change in resources - FNV-1a and djb2 hash algorithms
                        chan_hash1 = (chan_hash1 ^ res) + 16777619;
                        chan_hash2 = ((chan_hash2 << 5) + chan_hash2) + res;
                    }
                }
            }
        }
        if ((chan_hash1 != ChHash1) || (chan_hash2 != ChHash2)) {
            need_rebuild = true;
            complete_rebuild = true;
        }

        // If there is a change, rebuild BoardSlice array
        if (need_rebuild) {
            BoardSlice.clear();
            BoardSlice.resize(nsegs, -1);
            WFCResource = iPins.GetFilteredTesterBusResource(); // Cache the WFCompiler resource usage (both high-speed and pin-modes pins)
            Core::Resource all_shared_res("SharedAdapterBoardResources");
            WFCResource -= all_shared_res; // Remove the shared resources, so SyncToActiveSites do not update them
            IsHWMS = is_hwms;
            ChHash1 = chan_hash1;
            ChHash2 = chan_hash2;

            // This routine will select the slice index based of most usage
            std::vector<int> pin_slice_usage(npgids, 0);
            bool has_error = false;
            for (ii = 0; ii < nsegs; ii++) {
                int ref_slice = -1;
                int ref_num = 0;
                int num_slice_used = 0;       
                for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
                    if ((seg_slice_usage[slice_index].size() > ii) && (seg_slice_usage[slice_index][ii] > 0)) {
                        num_slice_used++;
                        if (seg_slice_usage[slice_index][ii] > ref_num) {
                            ref_slice = slice_index;
                            ref_num = seg_slice_usage[slice_index][ii];
                        }
                    }
                }
                if (ref_slice >= 0)
                    SetBoardSlice(ii, ref_slice);
                if (num_slice_used > 1)
                    has_error = true;
            }
            // go back and catch the error
            if (has_error) {
                for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
                    if (Slices[slice_index] == NULL)
                        continue;
                    const UTLDigitalSlice &slice = Slices[slice_index] -> GetSlice();
                    PinML SPins = wfcomp.GetPins(slice);
                    utl_IPinML iSPins = UTL_GetInternalPinML(SPins);
                    iSPins.SetFilter(PD_hwtypes);
                    int npins = iSPins.GetNumPins();
                    int nsites = 0;
                    const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                    for (ii = 0; ii < npins; ii++) {
                        for (int si = 0; si < nsites; si++) {
                            const utl_PinSRec rec = iSPins.GetFilteredPinRec(sites[si], ii);
                            if (rec.GetResource() >= 0) {
                                int slot = rec.GetBoardSlot();
                                int chan = rec.GetBoardChannel();
                                int seg = chan / MAX_RESOURCES_PER_SEGMENT;
                                int seg_index = (slot * segs_per_bd) + seg;
                                int ret_index = SetBoardSlice(seg_index, slice_index);
                                if (ret_index != slice_index) {
                                    char buff[1024];
                                    sprintf(buff, "PatternSetup %s, Domain %s, DataRatio %d: Pin %s, Site %d is assigned to slot %d, channel %d.\nSlot %d, channels %d to %d are already used by Domain %s, DataRatio %d",
                                        (const char *)wfcomp.GetParentName(), (const char *)Slices[slice_index] -> GetDomainName(), Slices[slice_index] -> GetSlice().GetDataRatio(),
                                        (const char *)SPins[ii].GetName(), sites[si], slot, chan + 1, slot, (seg*MAX_RESOURCES_PER_SEGMENT) + 1, (seg*MAX_RESOURCES_PER_SEGMENT) + MAX_RESOURCES_PER_SEGMENT,
                                        (const char *)Slices[ret_index] -> GetDomainName(), Slices[ret_index] -> GetSlice().GetDataRatio());
                                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                    status = false;
                                }
                            }
                        }
                    }
                }
            }
            else if (IsHWMS) {  // Check that no segment contains pins from another site
                for (ii = 0; ii < nsegs; ii++) {
                    if (segment_sites[ii].size() > 1) {
                        // error condition
                        char buff[1024];
                        sprintf(buff, "PatternSetup %s uses Hardware Multisite but slot %d, segment %d (channels %d to %d)\nis used by more than a single site.\nSites used: ",
                            (const char *)wfcomp.GetParentName(), ii / segs_per_bd, ii % segs_per_bd, ((ii % segs_per_bd) * MAX_RESOURCES_PER_SEGMENT) + 1, ((ii % segs_per_bd) * MAX_RESOURCES_PER_SEGMENT) + MAX_RESOURCES_PER_SEGMENT);
                        int num = 0;
                        for (std::set<int>::iterator it1 = segment_sites[ii].begin(); it1 != segment_sites[ii].end(); ++it1) {
                            char buff1[32];
                            if (num > 0)
                                sprintf(buff1, ", %d", *it1);
                            else
                                sprintf(buff1, "%d", *it1);
                            strcat(buff, buff1);
                            num++;
                        }
                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                }
            }
            if (status && IsHWMS) {
                // Check that no slot has more than 2 unique global fail interconnects. The 2 can come from slices and from sites when in HWMS.
                // This is a limitation of the Event fabric of the Diamondx. F0 and F1 go to the Event switch, F2 and F3 loop back on themselves.
                int nsites = 0;
                const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                std::set<int>::iterator it1;
                for (int slot = 0; slot < MAX_SLOTS; slot++) {
                    std::set<int> usage;
                    for (int si = 0; si < Slices.size(); si++) {
                        for (ii = 0; ii < nsites; ii++) {
                            it1 = slot_usage[si][sites[ii]].find(slot);
                            if ((it1 != slot_usage[si][sites[ii]].end()) && (slot_usage[si][sites[ii]].size() > 1)) // only sites that have more than 1 slot need interconnect
                                usage.insert(sites[ii]);
                        }
                    }
                    if (usage.size() > 2) {
                        char buff[8192];
                        sprintf(buff, "Unable to interconnect global fail for PatternSetup %s, slot %d. The Phoenix fabric supports no more\nthan two global fail interconnections per slot.\nUsage: ",
                            (const char *)wfcomp.GetParentName(), slot);
                        int num = 0;
                        for (std::set<int>::iterator it1 = usage.begin(); it1 != usage.end(); ++it1) {
                            char buff1[256];
                            if (num > 0)
                                sprintf(buff1, ", Site %d", *it1);
                            else
                                sprintf(buff1, "Site %d", *it1);
                            strcat(buff, buff1);
                            num++;
                        }
                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                }
            }
        }
        return status;
    }
    return false;
}

bool WFCompiler::
ResyncPinModes()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool changed = false;
        int ii = 0, pin = 0;
        // Build up a new array
        std::vector<int> pmbypgid(ValidPins.size(), -1);
        std::vector<PinModeRow *> pmrows;
        std::map<unsigned int, int> pmlookup;
        std::map<unsigned int, int>::iterator it1;
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(pin);
                if (PMI.Valid()) {
                    it1 = pmlookup.find(PMI.GetID());
                    if (it1 != pmlookup.end())
                        pmbypgid[pin] = it1 -> second;
                    else {
                        PinModeRow *row = new PinModeRow(PMI.GetID(), *this);
                        pmbypgid[pin] = pmrows.size();
                        pmlookup[PMI.GetID()] = pmrows.size();
                        pmrows.push_back(row);
                        changed = true;
                    }
                }
                else {  // Flag user error
                    char buff[1024];
                    PinM PMPin = UTL_GetPinMFromPgid(pin);
                    sprintf(buff, "PatternSetup %s: No PinMode information found for Pin %s.", (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName());
                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                    changed = true;
                }
            }
        }
        // Compare to existing array, transfer as needed
        std::vector<int> changed_rows;
        for (ii = 0; ii < PMRows.size(); ii++) {
            if (PMRows[ii] != NULL) {
                it1 = pmlookup.find(PMRows[ii] -> GetID());
                if (it1 == pmlookup.end()) {
                    delete PMRows[ii];
                    PMRows[ii] = NULL;
                    changed = true;
                }
                else if (PMRows[ii] -> HasChanged(*(pmrows[it1 -> second]))) {
                    delete PMRows[ii];
                    PMRows[ii] = NULL;
                    changed_rows.push_back(it1 -> second);
                    changed = true;
                }
                else {  // transfer old to new's position
                    delete pmrows[it1 -> second];
                    pmrows[it1 -> second] = PMRows[ii];
                }
            }
        }
        // Clear out AliasGroups for pins with functional change in them
        for (ii = 0; ii < changed_rows.size(); ii++) {
            for (int pin = 0; pin < pmbypgid.size(); pin++) {
                if (pmbypgid[pin] == changed_rows[ii]) {
                    // cause pin to completely rebuild due to atomic change
                    for (int si = 0; si < Slices.size(); si++)
                        if (Slices[si] != NULL)
                            Slices[si] -> ClearAliasGroups(pin);
                }
            }
        }
        // Clear out any abandoned rows
        for (ii = 0; ii < PMRows.size(); ii++) {
            if (PMRows[ii] != NULL) {
                delete PMRows[ii];
                PMRows[ii] = NULL;
                changed = true;
            }
        }
        PMRows.clear();
        PMRows = pmrows;
        PMRowByPgid.clear();
        PMRowByPgid = pmbypgid;
        return changed;
    }
    return false;
}

bool WFCompiler::
ResolvePinModes()
{
    bool status = true;
    int ii;
    for (ii = 0; ii < PMRows.size(); ii++) {
        if ((PMRows[ii] != NULL) && (PMRows[ii] -> Resolve() == false))
            status = false;
        else {
            std::set<int> pmpins;
            for (int pin = 0; pin < PMRowByPgid.size(); pin++)
                if (PMRowByPgid[pin] == ii)
                    pmpins.insert(pin);
            if (pmpins.size() > 0)
               PMRows[ii] -> ReportPins(pmpins);
        }
    }
    if (status) {
        UTLWFCompilerSupport wfcomp(ID);
        PinML pat_pins, pm_pins;
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++) {
            if (Slices[slice_index] != NULL) {
                const UTLDigitalSlice &slice = Slices[slice_index] -> GetSlice();
                pat_pins += wfcomp.GetPins(slice);
            }
        }
        PMRes.clear();
        PMRes.resize(PM_NumSettings);
        for (ii = 0; ii < PMRows.size(); ii++) {
            if (PMRows[ii] != NULL) {
                PMRows[ii] -> Build(PMRes);
                pm_pins += PMRows[ii] -> GetPins();
            }
        }
        NonPatternRes = Core::ResourceManager::Reference().getNullResource();
        PinML non_pat_pins = pm_pins - pat_pins;
        if (non_pat_pins.GetNumPins() > 0) {
            utl_IPinML i_non_pat_pins = UTL_GetInternalPinML(non_pat_pins);
            i_non_pat_pins.SetFilter(WFCompilerManager::GetHardwareTypes());
            NonPatternRes += i_non_pat_pins.GetFilteredTesterBusResource();
        }
    }
    return status;
}

// Unit test access to PinModeRows
const PinModeRow *WFCompiler::
GetPinModeRow(int pin) const
{
    if ((pin >= 0) && (pin < PMRowByPgid.size())) {
        int pmr = PMRowByPgid[pin];
        if ((pmr >= 0) && (pmr < PMRows.size()))
            return PMRows[pmr];
    }
    return NULL;
}

int WFCompiler::
GetPinModeRowIndex(int pin) const
{
    if ((pin >= 0) && (pin < PMRowByPgid.size()))
        return PMRowByPgid[pin];
    return -1;
}

// return PatternSetup name 
StringS WFCompiler::
GetParentName() const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid())
        return wfcomp.GetParentName();
    return "Unknown";
}

// return resource representing WFCompiler pins across slices
const LTXC::Core::Resource& WFCompiler::
GetWFCResource() const
{
    return WFCResource;
}

std::string WFCompiler::
FormatCompressVarianceError(int lookup_id, const std::vector<double> &vals) const
{
    pd_lookup_t LU(lookup_id);
    if ((LU.SliceIndex < Slices.size()) && (Slices[LU.SliceIndex] != NULL))
        return Slices[LU.SliceIndex] -> FormatCompressVarianceError(lookup_id, vals);
    return std::string();
}
// ***************************************************************************** 
// WFCompilerSlice class

WFCompilerSlice::
WFCompilerSlice(WFCompiler &parent, int slice_index, const UTLDigitalSlice &slice) : 
            Parent(parent), SliceIndex(slice_index), Slice(slice), ID(parent.GetID()),
            ValidPins(), MasterPins(), Groups(), AliasGroups(), FormatTableData(),
            FormatTableRes(), FormatTableDma(), PeriodMCLHandle(-1), MarkerMCLHandle(-1),
            ZeroExprId(-1), CompressedPeriodIds(), CompressedMarkerIds(), TransactionTracker(-1),
            CStbExprs()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        PeriodMCLHandle = wfcomp.AllocateMclHandle();
        MarkerMCLHandle = wfcomp.AllocateMclHandle();
    }
    CStbExprs.resize(NStrobes);
    for (int ii = 0; ii < NStrobes; ++ii) 
        CStbExprs[ii].resize(PD_NumLTS);
    
    for (int ii = 0; ii < NStrobes; ++ii) { // Intialize CStbExprs to UTL_VOID
        for (int jj = 0; jj < PD_NumLTS; ++jj) {
            CStbExprs[ii][jj] = UTL_VOID;
        }   
    }
    
}

WFCompilerSlice::
~WFCompilerSlice()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        if (PeriodMCLHandle >= 0)
            wfcomp.DeallocateMclHandle(PeriodMCLHandle);
        if (MarkerMCLHandle >= 0)
            wfcomp.DeallocateMclHandle(MarkerMCLHandle);
        if (ZeroExprId >= 0)
            wfcomp.DeleteLocalExpression(ZeroExprId);
    }
    Zap();
}
void WFCompilerSlice::
Zap()
{
    int ii = 0;
    MasterPins.clear();
    for (ii = 0; ii < Groups.size(); ii++)
        if (Groups[ii] != NULL)
            delete Groups[ii];
    Groups.clear();
    for (std::map<int, LTXC::Core::DmaScatterBuffer *>::iterator it1 = FormatTableDma.begin(); it1 != FormatTableDma.end(); ++it1)
        if (it1 -> second != NULL)
            delete it1 -> second;
    FormatTableDma.clear();
    for (ii = 0; ii < AliasGroups.size(); ii++) {
        for (int zz = 0; zz < AliasGroups[ii].size(); zz++)
            if (AliasGroups[ii][zz] != NULL)
                delete AliasGroups[ii][zz];
        AliasGroups[ii].clear();
    }
    AliasGroups.clear();
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        for (ii = 0; ii < CompressedPeriodIds.size(); ii++)
            if ((CompressedPeriodIds[ii].first.size() > 1) && (CompressedPeriodIds[ii].second >= 0)) // have to check both because auto init puts a zero in second
                wfcomp.DeleteLocalExpression(CompressedPeriodIds[ii].second);
        for (auto it1 = CompressedMarkerIds.begin(); it1 != CompressedMarkerIds.end(); ++it1)
            for (ii = 0; ii < it1 -> second.size(); ii++)
                for (int mk = 0; mk < it1 -> second[ii].size(); mk++)
                    if ((it1 -> second[ii][mk].first.size() > 1) && (it1 -> second[ii][mk].second >= 0)) // have to check both because auto init puts a zero in second
                        wfcomp.DeleteLocalExpression(it1 -> second[ii][mk].second);
    }
    CompressedPeriodIds.clear();
    CompressedMarkerIds.clear();
    for (ii = 0; ii < CStbExprs.size(); ii++) {
        for (int jj = 0; jj < CStbExprs[ii].size(); jj++) {
            if (CStbExprs[ii][jj].Valid())
                CStbExprs[ii][jj] = UTL_VOID;
        }
    }
}

// return UTLWFCompilerSupport ID of parent 
unsigned int WFCompilerSlice::
GetID() const
{
    return ID;
}

int WFCompilerSlice::
GetWFCompilerId() const
{
    return Parent.GetWFCompilerId();
}

// return UTLDigitalSlice for this Slice
const UTLDigitalSlice &WFCompilerSlice::
GetSlice() const
{
    return Slice;
}

// return PatternSetup slice index for this Slice
int WFCompilerSlice::
GetSliceIndex() const
{
    return SliceIndex;
}
// Initial setup and incremental update of WFCompiler structure 
bool WFCompilerSlice::
SetupWFCompiler()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int ii = 0;

        // Check for a change in ValidPins
        utl_HWAttr PD_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins(Slice);
        std::vector<int> pgids;
        int max_pgid = -1;
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        iPins.SetFilter(PD_hwtypes);
        for (utl_IPinMLIter pi1 = iPins.Begin(NO_SITES); !pi1.End(); ++pi1) {
            int pgid = (*pi1).GetPgid();
            pgids.push_back(pgid);
            if (pgid > max_pgid)
                max_pgid = pgid;
        }
        std::vector<bool> vpins(max_pgid + 1, false);
        for (ii = 0; ii < pgids.size(); ii++)
            vpins[pgids[ii]] = true;
        int npgids = max_pgid + 1;
        if ((ValidPins.size() != npgids) || (ValidPins != vpins)) {
            Zap();            // changing pins is an atomic operation, just rebuild everything
            ValidPins = vpins;
        }

        bool group_changed = ResyncWFCGroups();  // Resync the WFCGroups array
        bool alias_group_change = ResyncAliasGroups();  // Resync the AliasGroups array

        if (ValidateInputs() == false)
            status = false;
        return status;
    }
    return false;
}
// Task under RESOLVE event 
bool WFCompilerSlice::
Resolve()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        if (ResolveWFCGroups() == false)
            status = false;
        if (ResolveAliasGroups() == false)
            status = false;
        if (ResolveGWids() == false)
            status = false;
        return status;
    }
    return false;
}

// Task under COMPILE event 
bool WFCompilerSlice::
Compile()
{
    UTLWFCompilerSupport wfcomp(ID);
    ResAllocatorSlice *RAS = GetResourceAllocator();
    if (wfcomp.Valid() && (RAS != NULL)) {
        bool status = true;
        int ii, pin;
        // Get MasterPins from ResAllocatorSlice
        MasterPins.resize(ValidPins.size(), -1);
        for (pin = 0; pin < ValidPins.size(); pin++)
            if (ValidPins[pin])
                 MasterPins[pin] = RAS -> GetMasterPin(pin);
        // Process MasterCellLists
        ResolveCompression();  // Build intermediate expressions for compressed period and timing
        if (ProcessPeriodMCL(*RAS) == false)
            status = false;
        if (ProcessPinMCL(*RAS) == false)
            status = false;
        // Ready Format Table load
        if (ProcessAliasGroups(*RAS) == false)
            status = false;
        return status;
    }
    return false;
}

class FmtTblLoad : public LTXC::Cosmos::FutureData {
public:
    FmtTblLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff);
    virtual void UserCode();
    void CheckForErrors();
private:
   const Core::Resource &AllRes;
   const Core::DmaScatterBuffer &DmaBuff;
    Core::HWContext& _parContext;  // Parent thread hw context reference (Note: Only use its address/reference in sub-thread. Do NOT use its content, as they could change and are not thread-safe for accessing)
    Cosmos::BitMask _sites;        // Sites to run with under thread context (assigned during constructor and used to validate during UserCode)

   ~FmtTblLoad();  // Only deletable by base class destroy method
    FmtTblLoad(const FmtTblLoad&);
    FmtTblLoad &operator=(const FmtTblLoad&);
};

FmtTblLoad::
FmtTblLoad(const Core::Resource &all_res, const Core::DmaScatterBuffer &dma_buff) :
    FutureData(),
    AllRes(all_res),
    DmaBuff(dma_buff),
    _parContext(Core::HWContext::getCurrentThreadHWContext()),
    _sites(_parContext.getSites())
{
    // Intentionally left blank
}

FmtTblLoad::
~FmtTblLoad()
{
    // Intentionally left blank
}

void FmtTblLoad::
UserCode()
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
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
        Cosmos::BaseException::clearException();
    }
}

void FmtTblLoad::
CheckForErrors()
{
    if (hasException()) {
        if (getBaseException() != NULL)
            UTL_ReportError(UTL_ERR_INTERNAL, getBaseException() -> what());
        else if (!getStdExceptionString().empty())
            UTL_ReportError(UTL_ERR_INTERNAL, getStdExceptionString().c_str());
        else 
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in PD FormatTable memory load");
    }
}

// Task under EXECUTE event 
bool WFCompilerSlice::
Execute()
{
    Region_Timer rt("WFCompilerSlice::Execute", __FILE__, __LINE__, 0);

    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int ii;
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
    // Update the Format table settings. This uses a DmaAccessBuffer which will help out once this routine is converted
    // to multi-threaded loading per segment. The DmaAccessBuffer allows multiple DMAs per segement to be specified with
    // a single DMA. For the FormatTable it will be typical that different pins in the segments will have different setups
    // so combining all the pins into a single DMA is the best for multi-threaded performance.
        if (FormatTableRes.size() > 0) {
            Cosmos::FutureData::ThreadPool::Reserve(FormatTableRes.size());
            Cosmos::ManagedObjectVector<FmtTblLoad> thread_objs;
            const std::map<int, LTXC::Core::Resource> &all_pd_by_uid = ResAllocatorManager::GetAllPDResourceByUid();
            for (std::map<int, std::vector<std::pair<int, LTXC::Core::Resource> > >::iterator it1 = FormatTableRes.begin(); it1 != FormatTableRes.end(); ++it1) {
                int uid = it1 -> first;
                FmtTblLoad *ptr = new FmtTblLoad(all_pd_by_uid.find(uid) -> second, *(FormatTableDma[uid]));
                thread_objs.push_back(ptr);
                ptr -> triggerExecution();
            }
            Cosmos::MicroSecDelay timOut(500000);
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> waitForDone(timOut);
            for (ii = 0; ii < thread_objs.size(); ++ii)
                thread_objs[ii] -> CheckForErrors();
        }
        return status;
    }
    return false;
}

static void pd_SortAliases(std::string &str)
{
    bool has_comma = false;
    std::set<char> chars;
    for (int ii = 0; ii < str.size(); ii++) {
        switch(str[ii]) {
        case ',':
            has_comma = true;
            break;
        case ' ':
            break;
        default:
            chars.insert(str[ii]);
        }
    }
    std::string temp;
    for (std::set<char>::iterator it1 = chars.begin(); it1 != chars.end(); ++it1) {
        if (has_comma && (temp.size() > 0))
            temp += ',';
        temp += *it1; 
    }
    str = temp;
}

// Task under Compile Info event 
bool WFCompilerSlice::
CompileInfo(int nslices, int pgid) const
{
    UTLWFCompilerSupport wfcomp(ID);
    int hwtype = WFCompilerManager::GetHardwareType();
    if (wfcomp.Valid()) {
        bool status = true;
        if (nslices > 1)
            fprintf(stdout, "%s Digital Timing Report for Domain %s, DataRatio %d\n\n", GetInstrumentName(hwtype, true), (const char *)wfcomp.GetDomainName(Slice), Slice.GetDataRatio());
        else
            fprintf(stdout, "%s Digital Timing Report\n\n", GetInstrumentName(hwtype, true));
        UTL::PinML pinml = wfcomp.GetPins(Slice);
        if (pgid >= 0)
            pinml = UTL_GetPinMLFromPgid(pgid);
        std::map<std::pair<int, int>, std::vector<int> > usage;
        for (int pin = 0; pin < MasterPins.size(); pin++) {
            if (ValidPins[pin]) {
                UTL::PinM pinm = UTL_GetPinMFromPgid(pin);
                if (pinml >= pinm) {
                    std::pair<int, int> key(MasterPins[pin], Parent.GetPinModeRowIndex(pin));
                    usage[key].push_back(pin);
                }
            }
        }
        if (usage.size() > 0) {
            for (std::map<std::pair<int, int>, std::vector<int> >::iterator it1 = usage.begin(); it1 != usage.end(); ++it1)
                if (it1 -> second.size() > 0)
                   PrintPinInfo(it1 -> second[0], false, 1);
            PrintGWidInfo();
        }
        return status;
    }
    return false;
}
const int PD_KAP_BIT = 0x1;

static bool pd_print_bit(const char *str, bool first_done)
{
    if (first_done)
        fprintf(stdout, ",%s", str);
    else
        fprintf(stdout, "%s", str);
    return true;
}

void WFCompilerSlice::
PrintPinInfo(int pin, bool in_tval, int indent) const
{
    UTLWFCompilerSupport wfcomp(ID);
    ResAllocatorSlice *RAS = GetResourceAllocator();
    if ((RAS != NULL) && wfcomp.Valid() && (pin >= 0) && (pin < AliasGroups.size()) && (AliasGroups[pin].size() > 0)) {
        int ii, zz;
        // First line is the set of pins
        std::set<int> pins;
        pins.insert(pin);
        if (in_tval == false) {
            int mp = MasterPins[pin];
            int pmrow = Parent.GetPinModeRowIndex(pin);
            for (ii = 0; ii < MasterPins.size(); ii++)
                if ((MasterPins[ii] == mp) && (ii != pin) && (Parent.GetPinModeRowIndex(ii) == pmrow))
                    pins.insert(ii);
        }
        fprintf(stdout, "%s%s ", GetIndent(indent), pins.size() > 1 ? "Pins" : "Pin");
        std::set<int>::iterator it1;
        zz = 0;
        for (it1 = pins.begin(); it1 != pins.end(); ++it1) {
            UTL::PinM pinm = UTL_GetPinMFromPgid(*it1);
            if (pinm.Valid()) {
                if (zz > 0)
                    fprintf(stdout, ", %s", (const char *)pinm.GetName());
                else
                    fprintf(stdout, "%s", (const char *)pinm.GetName());
                zz++;
            }
        }
        fprintf(stdout, "\n");
        // Second line is the modes
        fprintf(stdout, "%sModes:", GetIndent(indent));
        const PinModeRow *pmrow = GetPinModeRow(pin);
        if (pmrow != NULL) {
            std::string str = pmrow -> GetUserDesc();
            if (str.size() > 0)
                fprintf(stdout, " %s", str.c_str());
        }
        fprintf(stdout, "\n");
        std::vector<int> ag_index(64, -1); // indexed by LTSA, contains AliasGroup index
        const std::vector<int> &patdata = RAS -> GetPatternData(pin);
        std::vector<std::set<char> > aliases;
        std::vector<std::vector<int> > alias_usage; // indexed by 1 of 8, index 0 = PatSel usage, index 1 = PatData, index 2 = PatDir
        // Table of use model usage:
        // Aliases, WFTRef, WaveformRow, Period value, LTS assignment
        fprintf(stdout, "%sAlias Characters          WFTRef                WaveformTable Row                         Period Value      Timeset\n", GetIndent(indent+1));
        fprintf(stdout, "%s------------------------  --------------------  ----------------------------------------  ----------------  -------\n", GetIndent(indent+1));
        const std::vector<int> &ltsas = RAS -> GetLTSAs(Parent.GetWFCompilerId(), pin);
        int num_ag = GetNumAliasGroups(pin);
        std::vector<std::pair<std::string, std::string> > DashInfo;
        for (ii = 0; ii < num_ag; ii++) {
            const AliasGroup *AG = GetGroup(pin, ii);
            if (AG != NULL) {
                WFTAliasGroupId wag(AG -> GetWFTAliasGroupId());
                const std::set<unsigned int> &ccells = AG -> GetCompositeCells();
                if (((int)wag >= 0) && (ccells.size() > 0)) {
                    std::string str1;
                    UTL::StringS wfrow, wftref, perval;
                    int ls_bits = AG -> GetLSSignature();
                    std::set<unsigned int>::const_iterator it2;
                    for (it2 = ccells.begin(); it2 != ccells.end(); ++it2) {
                        UTLCCell2Support ccell(pin, *it2);
                        if (ccell.Valid()) {
                            if (str1.size() > 0)
                                str1 += ",";
                            else {
                                // Collect WFTRef, WFTableRow, and Period value
                                wfrow = ccell.GetWFCellName();
                                int wfcgroupindex = ccell.GetWFCGroupIndex();
                                if ((wfcgroupindex >= 0) && (wfcgroupindex < wfcomp.GetNumGroups(Slice))) {
                                    UTLWFCGroupSupport wfcg = wfcomp.GetGroup(Slice, wfcgroupindex);
                                    if (wfcg.Valid()) {
                                        wftref = wfcg.GetName();
                                        UTL::Expression per_ee = wfcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
                                        if (per_ee.Valid())
                                            perval = per_ee.GetDisplayString();
                                    }
                                }
                            }
                            str1 += ccell.GetAlias();
                            // Collect FormatTable usage for display below
                            UTLGCellSupport gcell = ccell.GetGCell();
                            if (gcell.Valid()) {
                                int gcell_index = gcell.GetCellId();
                                if ((gcell_index >= 0) && (gcell_index < patdata.size())) {
                                    int loc = patdata[gcell_index];
                                    if (loc >= 0) {
                                        UTLCCell2Support::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                                        if (loc >= aliases.size())
                                            aliases.resize(loc + 1);
                                        aliases[loc].insert(ainfo.Alias);
                                        if (loc >= alias_usage.size()) 
                                            alias_usage.resize(loc + 1);
                                        if (alias_usage[loc].size() < 1) {
                                            alias_usage[loc].resize(3, 0);
                                            alias_usage[loc][1] = ainfo.AliasData;
                                            alias_usage[loc][2] = ainfo.AliasDirection;
                                        }
                                        if (ainfo.IsKap)
                                            alias_usage[loc][0] |= PD_KAP_BIT;
                                    }
                                }
                            }
                        }
                    }
                    pd_SortAliases(str1);
                    if (AG -> IsPeriodDash()) {
                        DashInfo.push_back(std::pair<std::string, std::string>(str1, (const char *)wftref));
                        continue;
                    }
                    fprintf(stdout, "%s%-24s  %-20s  %-40s  %-16s  ", GetIndent(indent+1), str1.c_str(), (const char *)wftref, (const char *)wfrow, (const char *)perval); 
                    int wagid = (int)wag;
                    if ((wagid >= 0) && (wagid < ltsas.size())) {
                        const std::set<int> &timesets = ResAllocatorManager::GetTimesets(ltsas[wagid]);
                        bool first_done = false;
                        for (std::set<int>::const_iterator it3 = timesets.begin(); it3 != timesets.end(); ++it3) {
                            if (*it3 >= 0) {
                                if (first_done)
                                    fprintf(stdout, ",%d", *it3);
                                else
                                    fprintf(stdout, "%d", *it3);
                                if (*it1 >= ag_index.size())
                                    ag_index.resize(*it1 + 1, -1);
                                ag_index[*it3] = ii; // record AliasGroup index for timing assignments below
                                first_done = true;
                            }
                        }
                    }
                    fprintf(stdout, "\n");
                }
            }
        }
        for (int zz = 0; zz < DashInfo.size(); zz++)
            fprintf(stdout, "%s%-24s  %-20s  %-40s  %-16s  %s\n", GetIndent(indent+1), DashInfo[zz].first.c_str(), DashInfo[zz].second.c_str(),  "", "", "Previous"); 
        // Table of timing assignments:
        // TS, STB Value
        fprintf(stdout, "%sTimeset Assignments:\n", GetIndent(indent));
        fprintf(stdout, "%sTS  TG_STB     \n", GetIndent(indent+1));
        fprintf(stdout, "%s--  --------   \n", GetIndent(indent+1));
        for (ii = 0; ii < ag_index.size(); ii++) {
           if (ag_index[ii] >= 0) {
                const AliasGroup *AG = GetGroup(pin, ag_index[ii]);
                if (AG != NULL) {
                    UTL::StringS val;
                    UTL::Expression ee = AG -> GetCSTBExpr();
                    if (ee.Valid())
                        val = ee.GetDisplayString();
                    
                    fprintf(stdout, "%s%-4d %-10s\n", GetIndent(indent+1), ii, (const char *)val);
                }
           }
        }
        // Table of FormatTable assignements:
        // Slot, Aliases, Attributes (DSP, REG, Scan)
        if (in_tval == false) {
            fprintf(stdout, "\n%sFormat Table Assignments:\n", GetIndent(indent));
            fprintf(stdout, "%sSlot  Alias Characters      Data   Direction  Attributes\n", GetIndent(indent+1));
            fprintf(stdout, "%s----  --------------------  -----  ---------  ------------------------------------\n", GetIndent(indent+1));
            for (ii = 0; ii < aliases.size(); ii++) {
                if (aliases[ii].size() > 0) {
                    std::string str2;
                    bool first_done = false;
                    for (std::set<char>::iterator it4 = aliases[ii].begin(); it4 != aliases[ii].end(); ++it4) {
                        if (first_done)
                           str2 += ",";
                        str2 += *it4;
                        first_done = true;
                    }
                    if (alias_usage[ii][1] == 256) {
                        fprintf(stdout, "%s%-4d  %-20s  Float  ", GetIndent(indent+1), ii, str2.c_str());
                    }
                    else if (alias_usage[ii][1] < 0)
                        fprintf(stdout, "%s%-4d  %-20s NoData  ", GetIndent(indent+1), ii, str2.c_str());
                    else
                        fprintf(stdout, "%s%-4d  %-20s  %5d  ", GetIndent(indent+1), ii, str2.c_str(), alias_usage[ii][1]);
                    switch(alias_usage[ii][2]) {
                    case UTLCCell2Support::AM_DIR_OUTPUT:
                        fprintf(stdout, "%-9s  ", "Output");
                        break;
                    case UTLCCell2Support::AM_DIR_MASK:
                        fprintf(stdout, "%-9s  ", "Mask");
                        break;
                    default:
                        fprintf(stdout, "%-9s  ", "");
                    }
                    first_done = false;
                    if (alias_usage[ii][0] & PD_KAP_BIT)
                        first_done = pd_print_bit("KAP", first_done);
                     fprintf(stdout, "\n");
                }
            }
        }

        fprintf(stdout, "\n");  // extra CR
    }
}

void WFCompilerSlice::
PrintGWidInfo(int indent) const
{
    UTLWFCompilerSupport wfcomp(ID);
    ResAllocatorSlice *RAS = GetResourceAllocator();
    if (wfcomp.Valid() && (RAS != NULL)) {
        int wfcompid = Parent.GetWFCompilerId();
        fprintf(stdout, "%sGlobal Waveform (GWid) usage:\n", GetIndent(indent));
        fprintf(stdout, "%sWFTRef                Global Timeset Usage\n", GetIndent(indent+1));
        fprintf(stdout, "%s--------------------  --------------------\n", GetIndent(indent+1));
        int ngroups = wfcomp.GetNumGroups(Slice);
        const std::vector<int> &gts_array = RAS -> GetGlobalTimesets();
        for (int gr = 0; gr < ngroups; gr++) {
            UTLWFCGroupSupport wfcg = wfcomp.GetGroup(Slice, gr);
            if (wfcg.Valid() && (wfcg.IsPeriodDash() == false)) {
                UTLWFTNameSupport wftname = wfcg.GetWFTName();
                unsigned int wftid = wfcg.GetWFTName().GetID();
                int ngwids = wfcg.GetNumGWids();
                std::set<int> gts_used;
                for (int gw = 0; gw < ngwids; gw++) {
                    UTLGWidSupport gwid = wfcg.GetGWid(gw);
                    if (gwid.Valid()) {
                        int gwid_index = gwid.GetCellId();
                        int gts =  ((gwid_index >= 0) && (gwid_index < gts_array.size())) ? gts_array[gwid_index] : -1;
                        if (gts >= 0)
                            gts_used.insert(gts);
                    }
                }
                fprintf(stdout, "%s%-20s  ", GetIndent(indent+1), (const char *)wfcg.GetName());
                bool first_done = false;
                for (std::set<int>::iterator it1 = gts_used.begin(); it1 != gts_used.end(); ++it1) {
                    if (first_done)
                        fprintf(stdout, ", %d", *it1);
                    else
                        fprintf(stdout, "%d", *it1);
                    first_done = true;
                }
                fprintf(stdout, "\n");
            }
        }
        fprintf(stdout, "\n");
    }
}

static double pd_timing_expression_callback(SITE site, const std::vector<double> &values, int lookup_id)
{
    double ret = 0.0;
    if (values.size() > 0) {
        bool all_same = true;
        for (int ii = 1; ii < values.size(); ii++) {
            double diff = values[ii] - values[0];
            if ((diff < -1e-12) || (diff > 1e-12))
                all_same = false;
        }
        if (all_same == false) {
            char buff[16384];
            WFCompiler *wfc = WFCompilerManager::instance() -> GetActiveWFCompiler();
            if (wfc != NULL) {
                pd_lookup_t LU(lookup_id);
                std::string info = wfc -> FormatCompressVarianceError(lookup_id, values);
                sprintf(buff, "PatternSetup \"%s\": PD %s usage error. Compressed timing changed differently. This issue is usually caused by the use of the DIGITAL.%s method or from shmoo of a WaveformTable %s.\n%s.\nTo correct this issue you can force timing to not compress by setting the Disable Compression field for this WaveformTable in the PatternSetup Clocking panel or if you are doing characterization you can Disable All Compression from the TestTool Services menu.",
                        (const char *)wfc -> GetParentName(), LU.IsPeriod() ? "Period timing" : "Pin Timing", LU.IsPeriod() ? "AdjustPeriod" : "AdjustTiming", LU.IsPeriod() ? "period expression" : "row edge expression", info.c_str());
                UTL_ReportWarning(buff);
            }
        }
        ret = values[0];
    }
    return ret;
}

std::string WFCompilerSlice::
FormatCompressVarianceError(int lookup_id, const std::vector<double> &vals) const
{
    std::string ret;
    pd_lookup_t LU(lookup_id);
    if (LU.IsPeriod()) {
        int pltsa = LU.Lts;
        if ((pltsa >= 0) && (pltsa < CompressedPeriodIds.size()) && (CompressedPeriodIds[pltsa].first.size() > 1)) {
            int ii = 0;
            for (auto it1 = CompressedPeriodIds[pltsa].first.begin(); it1 != CompressedPeriodIds[pltsa].first.end(); ++it1) {
                UTLWFCGroupSupport gr(*it1);
                if (gr.Valid()) {
                    if (ii == 0)
                        ret += "The following WaveformTable periods were compressed together:\n";
                    char buff[256];
                    sprintf(buff, "\n    WFTRef %s value %f%s", (const char *)gr.GetName(), (vals[ii] > 1e-6) ? vals[ii] * 1e6 : vals[ii] * 1e9, (vals[ii] > 1e-6) ? "us" : "ns");
                    ret += buff;
                }
                ii++;
            }
        }
    }
    else {
        auto itp = CompressedMarkerIds.find(LU.Pin);
        if ((itp != CompressedMarkerIds.end()) && (LU.Lts < itp -> second.size()) && (LU.Mk < itp -> second[LU.Lts].size()) && (itp -> second[LU.Lts][LU.Mk].first.size() > 1)) {
            int ii = 0;
            for (auto it1 = itp -> second[LU.Lts][LU.Mk].first.begin(); it1 != itp -> second[LU.Lts][LU.Mk].first.end(); ++it1) {
                if ((LU.Pin < AliasGroups.size()) && (*it1 < AliasGroups[LU.Pin].size()) && (AliasGroups[LU.Pin][*it1] != NULL)) {
                    if (ret.empty()) {
                        ret += "The following Waveform Cells were compressed together for Pin ";
                        PinM pinm = UTL_GetPinMFromPgid(LU.Pin);
                        ret += (const char *)pinm.GetName();
                        ret += ": ";
                    }
                    ret += AliasGroups[LU.Pin][*it1] -> FormatCompressVarianceError(LU.Mk, vals[ii]); 
                }
                ii++;
            }
        }
    }
    return ret;
}

// By default the Resource Allocator will compress anything it can. That can result in 
// multiple user expressions pointing to the same hardware register. The AdjustPeriod
// and AdjustTiming APIs can then try to change just one of them which will not work.
// The solution is to test for differences in the compressed markers and issue a runtime
// fault which will force the user to defeat the compression in support of their use of
// the Adjustxxx API. This is done by introducing an intermediate expression that does 
// the check and issues the fault as needed.
void WFCompilerSlice::
ResolveCompression()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        int hwtype = WFCompilerManager::GetHardwareType();
        static int CBHandle = -1;
        if (CBHandle < 0)  // This function returns negative numbers
            CBHandle = UTLWFCompilerSupport::AllocateCallbackFunction(hwtype, pd_timing_expression_callback);
        int ii, pin;
        // Clear previous LocalExprIds (incremental)
        for (int ii = 0; ii < CompressedPeriodIds.size(); ii++)
            if ((CompressedPeriodIds[ii].first.size() > 1) && (CompressedPeriodIds[ii].second >= 0))  // have to check both because auto init puts a zero in second
                wfcomp.DeleteLocalExpression(CompressedPeriodIds[ii].second);
        CompressedPeriodIds.clear();
        for (auto it1 = CompressedMarkerIds.begin(); it1 != CompressedMarkerIds.end(); ++it1)
            for (ii = 0; ii < it1 -> second.size(); ii++)
                for (int mk = 0; mk < it1 -> second[ii].size(); mk++)
                    if ((it1 -> second[ii][mk].first.size() > 1) && (it1 -> second[ii][mk].second >= 0))  // have to check both because auto init puts a zero in second
                        wfcomp.DeleteLocalExpression(it1 -> second[ii][mk].second);
        CompressedMarkerIds.clear();
        // Find compressed period and edges 
        ResAllocatorSlice *RAS = GetResourceAllocator();
        if (RAS != NULL) {
            int wfcompid = Parent.GetWFCompilerId();
            // Collect period info
            std::vector<std::set<int> > expr_ids;
            for (auto it1 = Groups.begin(); it1 != Groups.end(); ++it1) {
                UTLWFCGroupSupport gr(it1 -> first);
                if (gr.Valid()) {
                    int pltsa = RAS -> GetPeriodLTSA(wfcompid, gr.GetWFTName());
                    int expr_id = it1 -> second -> GetLocalExprId();
                    if ((expr_id >= 0) && (pltsa >= 0)) {
                        if (pltsa >= CompressedPeriodIds.size())
                            CompressedPeriodIds.resize(pltsa + 1);
                        if (pltsa >= expr_ids.size())
                            expr_ids.resize(pltsa + 1);
                        CompressedPeriodIds[pltsa].first.insert(it1 -> first);
                        expr_ids[pltsa].insert(expr_id);
                    }
                }
            }
            // Create intermediate period expressions as needed
            for (ii = 0; ii < CompressedPeriodIds.size(); ii++) {
                if ((CompressedPeriodIds[ii].first.size() > 1) && (ii < expr_ids.size()) && (expr_ids[ii].size() > 1)) {
                    char buff1[16384];
                    buff1[0] = '\0';
                    int num = 0;
                    for (auto it2 = expr_ids[ii].begin(); it2 != expr_ids[ii].end(); ++it2) {
                        UTL::Expression ee = wfcomp.GetLocalExpression(*it2);
                        if (ee.Valid()) {
                            StringS name = ee.GetName();
                            if (name.Length() > 0) {
                                if (num > 0)
                                    strcat(buff1, ",");
                                strcat(buff1, (const char *)name);
                                num++;
                            }
                        }
                    }
                    if (num > 0) {
                        CompressedPeriodIds[ii].second = wfcomp.AllocateLocalExpression();
                        pd_lookup_t LU;
                        LU.Set(SliceIndex, ii);
                        wfcomp.ChangeLocalExpression(CompressedPeriodIds[ii].second, CBHandle, (int)LU, buff1);
                    }
                }
            }
            // Collect pin info
            for (pin = 0; pin < MasterPins.size(); pin++) {
                if ((MasterPins[pin] == pin) && (pin < AliasGroups.size())) {
                    const std::vector<int> &ltsa = RAS -> GetLTSAs(wfcompid, pin);
                    std::vector<std::vector<std::set<int> > > meids;
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if ((AliasGroups[pin][ii] != NULL) && (ii < ltsa.size()) && (ltsa[ii] >= 0)) {
                            int lts = ltsa[ii];
                            if (lts >= CompressedMarkerIds[pin].size())
                                CompressedMarkerIds[pin].resize(lts + 1);
                            if (CompressedMarkerIds[pin][lts].empty())
                                CompressedMarkerIds[pin][lts].resize(NMarkers);
                            if (lts >= meids.size())
                                meids.resize(lts + 1);
                            if (meids[lts].empty())
                                meids[lts].resize(NMarkers);
                            for (int mk = 1; mk < NMarkers; mk++) {
                                int expr_id = AliasGroups[pin][ii] -> GetLocalExprId(PD_Marker(mk));
                                if (expr_id >= 0) {
                                    CompressedMarkerIds[pin][lts][mk].first.insert(ii);
                                    meids[lts][mk].insert(expr_id);
                                }
                            }
                        }
                    }
                    for (ii = 0; ii < CompressedMarkerIds[pin].size(); ii++) {
                        for (int mk = 1; mk < NMarkers; mk++) {
                            if ((CompressedMarkerIds[pin][ii].size() > mk) && (CompressedMarkerIds[pin][ii][mk].first.size() > 1) && (ii < meids.size()) && (mk < meids[ii].size()) && (meids[ii][mk].size() > 1)) {
                                char buff1[16384];
                                buff1[0] = '\0';
                                int num = 0;
                                for (auto it2 = meids[ii][mk].begin(); it2 != meids[ii][mk].end(); ++it2) {
                                    UTL::Expression ee = wfcomp.GetLocalExpression(*it2);
                                    if (ee.Valid()) {
                                        StringS name = ee.GetName();
                                        if (name.Length() > 0) {
                                            if (num > 0)
                                                strcat(buff1, ",");
                                            strcat(buff1, (const char *)name);
                                            num++;
                                        }
                                    }
                                }
                                if (num > 0) {
                                    CompressedMarkerIds[pin][ii][mk].second = wfcomp.AllocateLocalExpression();
                                    pd_lookup_t LU;
                                    LU.Set(SliceIndex, pin, mk, ii);
                                    wfcomp.ChangeLocalExpression(CompressedMarkerIds[pin][ii][mk].second, CBHandle, (int)LU, buff1);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
    
int WFCompilerSlice::
GetCompressedPeriod(int pltsa) const
{
    if ((pltsa >= 0) && (pltsa < CompressedPeriodIds.size()) && (CompressedPeriodIds[pltsa].first.size() > 1))
        return CompressedPeriodIds[pltsa].second;
    return -1;
}

int WFCompilerSlice::
GetCompressedTiming(int pin, int mk, int lts) const
{
    auto it1 = CompressedMarkerIds.find(pin);
    if ((it1 != CompressedMarkerIds.end()) && (lts >= 0) && (lts < it1 -> second.size()) && (mk >= 0) && (mk < it1 -> second[lts].size()) && (it1 -> second[lts][mk].first.size() > 1))
        return it1 -> second[lts][mk].second;
    return -1;
}
// Stuff a vector with marker timing, indexed by WFTAliasGroupId and then by PD_Marker
bool WFCompilerSlice::
GetTiming(int pin, std::vector<std::vector<UTL::FloatM> > &timing, std::vector<int> &ls_bits) const
{
    timing.clear();
    bool status = false;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid() && (pin >= 0) && (pin < AliasGroups.size()) && (AliasGroups[pin].size() > 0)) {
        int ncells = wfcomp.GetNumCCells(pin);
        if (ncells > 0) {
            int ii, max_gid = -1;
            for (ii = 0; ii < ncells; ii++) {
                UTLCCell2Support ccell = wfcomp.GetCompositeCell2(pin, ii);
                if (ccell.Valid()) {
                    int gid = ccell.GetGCell().GetCellId();
                    if (gid > max_gid)
                        max_gid = gid;
                }
            }
            timing.resize(max_gid + 1);
            ls_bits.resize(max_gid + 1, 0);
            for (ii = 0; ii < ncells; ii++) {
                UTLCCell2Support ccell = wfcomp.GetCompositeCell2(pin, ii);
                if (ccell.Valid()) {
                    UTLWFCGroupSupport wfc = wfcomp.GetGroup(Slice, ccell.GetWFCGroupIndex());
                    if (wfc.Valid()) {
                        int wftagid = (int)WFTAliasGroupId(wfc.GetWFTName().GetID(), ccell.GetAliasGroupId());
                        int gid = ccell.GetGCell().GetCellId();
                        if ((wftagid >= 0) && (wftagid < AliasGroups[pin].size()) && (AliasGroups[pin][wftagid] != NULL) && (AliasGroups[pin][wftagid] -> IsPeriodDash() == false)) {
                            timing[gid].resize(NoMarker + 1, UTL_VOID);  // Period is put into the NoMarker slot
                            UTL::Expression ee = wfc.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
                            if (ee.Valid()) {
                                timing[gid][NoMarker] = ee.GetFloatValue();
                                status = true;
                            }
                            for (int mk = 1; mk < NMarkers; mk++) {
                                int expr_id = AliasGroups[pin][wftagid] -> GetLocalExprId(PD_Marker(mk));
                                if (expr_id >= 0) {
                                    UTL::Expression ee = wfcomp.GetLocalExpression(expr_id);
                                    if (ee.Valid()) {
                                        timing[gid][mk] = ee.GetFloatValue();
                                        status = true;
                                    }
                                }
                            }
                            ls_bits[gid] = AliasGroups[pin][wftagid] -> GetLSSignature();
                        }
                    }
                }
            }
        }
    }
    return status;
}

static bool pd_stuff_alias_info(UTLAliasMapSupport &amap, std::map<char, UTLAliasMapSupport::UTLAliasInfo> &lu)
{
    lu.clear();
    if (amap.Valid()) {
        int ngroups = amap.GetNumAliasGroups();
        for (int gr = 0; gr < ngroups; gr++) {
            int num_alias = amap.GetNumAliases(gr);
            for (int ai = 0; ai < num_alias; ai++) {
                UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(gr, ai);
                if (ainfo.Alias > 0)
                    lu[ainfo.Alias] = ainfo;
            }
        }
        return true;
    }
    return false;
}

// Task under Timing Validate event 
bool WFCompilerSlice::
TimingValidate(int indent) const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int pin, ii, mk;
        SITE fsite = ActiveSites.Begin().GetValue();  // First site
        double retrigger_spec = ResAllocatorManager::GetMarkerRetrigger();
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                int ntrans = wfcomp.GetNumTransitions(pin);
                UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
                // Timing is indexed by WFTAliasGroupId and contains an array of FloatM variables, one per PD_Marker
                std::vector<std::vector<UTL::FloatM> > timing;
                std::vector<int> ls_bits;
                std::map<char, UTLAliasMapSupport::UTLAliasInfo> ainfo;
                if ((ntrans > 0) && GetTiming(pin, timing, ls_bits) && pd_stuff_alias_info(amap, ainfo)) {
                    bool pin_failed = false;
                     for (int ii = 0; ii < ntrans; ii++) {
                        UTLWFCompilerSupport::UTLTVTransition trans;
                        if (wfcomp.GetTransition(pin, ii, trans)) {
                            UTLCCell2Support fcell = wfcomp.GetCompositeCell2(pin, trans.FromSlot);
                            UTLCCell2Support tcell = wfcomp.GetCompositeCell2(pin, trans.ToSlot);
                            if (fcell.Valid() && tcell.Valid()) {
                                int fid = fcell.GetGCell().GetCellId();
                                int tid = tcell.GetGCell().GetCellId();
                                if ((timing[fid].size() > 0) && (timing[tid].size() > 0)) {
                                    // Do retrigger test
                                    bool transition_fail = false;
                                    for (mk = 1; mk < NMarkers; mk++) {
                                        // You may get an SPR complaining about checking for retrigger on STB on an input cycle or checking retrigger on DRV on
                                        // an output cycle but this is the way the hardware works. All markers that are not masked fire every cycle. We can tell
                                        // if a marker is masked by checking the timing value to see it is valid. Otherwise we have to check the marker because
                                        // the formatter suppressed it but the timing generator in the SPEAR fired it. Please BE CAREFUL!
                                        if (timing[fid][mk].Valid() && timing[tid][mk].Valid() && timing[fid][NoMarker].Valid()) {
                                            double worst = 1.0;
                                            if ((timing[fid][mk].GetDataConfig() != SV_SCALAR_S) || 
                                                (timing[fid][NoMarker].GetDataConfig() != SV_SCALAR_S) || 
                                                (timing[tid][mk].GetDataConfig() != SV_SCALAR_S)) {
                                                // Have to check per site because at least one is multi-valued
                                                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                    SITE site = s1.GetValue();
                                                    double fval = (timing[fid][mk].GetDataConfig() != SV_SCALAR_S) ? double(timing[fid][mk][site]) : timing[fid][mk].GetScalarValue();
                                                    double pval = (timing[fid][NoMarker].GetDataConfig() != SV_SCALAR_S) ? double(timing[fid][NoMarker][site]) : timing[fid][NoMarker].GetScalarValue();
                                                    double tval = (timing[tid][mk].GetDataConfig() != SV_SCALAR_S) ? double(timing[tid][mk][site]) : timing[tid][mk].GetScalarValue();
                                                    double temp_ret = (tval + pval) - fval;
                                                    if (temp_ret < worst)
                                                        worst = temp_ret;
                                                }
                                            }
                                            else
                                                worst = (timing[tid][mk].GetScalarValue() + timing[fid][NoMarker].GetScalarValue()) - timing[fid][mk].GetScalarValue();
                                            if (worst < (retrigger_spec - 1e-12)) { // account for rounding errors
                                                if (transition_fail == false) {
                                                    if (pin_failed == false)
                                                        fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                    UTLGCellSupport fgcell = fcell.GetGCell();
                                                    UTLGCellSupport tgcell = tcell.GetGCell();
                                                    UTLWFCompilerSupport::UTLTVTransition tempRec;
                                                    int fvec = -1, tvec = -1;
                                                    wfcomp.GetTransitionVectorInfo(pin, trans, fvec, tvec);
                                                    UTLPatternSupport fpat(trans.FromPat);
                                                    UTLPatternSupport tpat(trans.ToPat);
                                                    if (fgcell.Valid() && tgcell.Valid() && fpat.Valid() && tpat.Valid()) {
                                                        if (pin_failed)
                                                            fprintf(stdout, "\n");
                                                        fprintf(stdout, "%sTransition from %s: vector %d (WFTRef %s, Alias %c, WaveformRow %s) to %s: vector %d (WFTRef %s, Alias %c, WaveformRow %s)\n",
                                                            GetIndent(indent), (const char *)fpat.GetName(), fvec, (const char *)fgcell.GetWFTRef(pin), fgcell.GetAlias(pin),
                                                            (const char *)fcell.GetWFCellName(), (const char *)tpat.GetName(), tvec, (const char *)tgcell.GetWFTRef(pin), 
                                                            tgcell.GetAlias(pin), (const char *)tcell.GetWFCellName());
                                                    }
                                                }
                                                transition_fail = pin_failed = true;
                                                fprintf(stdout, "%s%-20s (%s) Retrigger violation (spec %fns - actual %fns).\n", 
                                                    GetIndent(indent+1), GetMarkerUserName(PD_Marker(mk)), GetMarkerName(PD_Marker(mk)), retrigger_spec * 1e9, worst * 1e9);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (pin_failed) { // show resource usage
                        fprintf(stdout, "\n");
                        PrintPinInfo(pin, true, indent);
                        fprintf(stdout, "\n");
                    }
                }
            }
        }
        return status;
    }
    return false;
}

// Task under DebugDump event 
void WFCompilerSlice::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sWFCompilerSlice index %d, DomainId %d, DataRatio %d. ID %d, PeriodMCLHandle %d, MarkerMCLHandle %d\n", GetIndent(indent),
            SliceIndex, Slice.GetDomainId(), Slice.GetDataRatio(), ID, PeriodMCLHandle, MarkerMCLHandle);
    fprintf(file, "%s      Pin Name        pgid       Master Pin       pgid  PinMode Row\n", GetIndent(indent+1));
    fprintf(file, "%s-------------------- ------ -------------------- ------ -----------\n", GetIndent(indent+1));
    int ii;
    for (ii = 0; ii < ValidPins.size(); ii++) {
        if (ValidPins[ii]) {
            PinM Pin = UTL_GetPinMFromPgid(ii);
            int master_pin = (ii < MasterPins.size()) ? MasterPins[ii] : -1;
            PinM MPin = UTL_GetPinMFromPgid(master_pin);
            fprintf(file, "%s%20s %6d %20s %6d %11d\n", GetIndent(indent+1), 
                (const char *)Pin.GetName(), ii, (const char *)MPin.GetName(), master_pin, Parent.GetPinModeRowIndex(ii));
        }
    }
    for (std::map<unsigned int, WFCGroup *>::const_iterator it1 = Groups.begin(); it1 != Groups.end(); ++it1)
        if (it1 -> second != NULL)
            it1 -> second -> DebugDump(file, indent+1);
    for (ii = 0; ii < AliasGroups.size(); ii++) {
        if (AliasGroups[ii].size() > 0) {
            PinM Pin = UTL_GetPinMFromPgid(ii);
            fprintf(file, "%sPin %s (%d) has %zd AliasGroups.\n", GetIndent(indent+1), (const char *)Pin.GetName(), ii, AliasGroups[ii].size());
            for (int zz = 0; zz < AliasGroups[ii].size(); zz++)
                if (AliasGroups[ii][zz] != NULL)
                    AliasGroups[ii][zz] -> DebugDump(file, indent+2);
        }
    }
}

// Will return true if pgid is part of this Slice 
bool WFCompilerSlice::
IsValidPgid(int pgid) const
{
    if ((pgid >= 0) && (pgid < ValidPins.size()))
        return ValidPins[pgid];
    return false;
}

// Will return master pin pgid or -1 if pgid is not valid 
int WFCompilerSlice::
GetMasterPin(int pgid) const
{
    if ((pgid >= 0) && (pgid < MasterPins.size()))
        return MasterPins[pgid];
    return -1;
}

// return PatternSetup name 
StringS WFCompilerSlice::
GetParentName() const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid())
        return wfcomp.GetParentName();
    return "Unknown";
}

        // Get the Domain Name for the Slice
StringS WFCompilerSlice::
GetDomainName() const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        StringS dm = wfcomp.GetDomainName(Slice);
        if (dm.Length() == 0)
            return "Default";
        return dm;
    }
    return "";
}

// Return a PD specific signature of the PinMode usage
int WFCompilerSlice::
GetPinModeSignature(int pgid) const
{
    return Parent.GetPinModeSignature(pgid);
}

// Resource Manager related to my Slice 
ResAllocatorSlice *WFCompilerSlice::
GetResourceAllocator() const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        UTLPatternNamespaceSupport ns = wfcomp.GetPatternNameSpace();
        if (ns.Valid()) {
            ResAllocator *RA = ResAllocatorManager::instance() -> GetResourceAllocator(ns.GetID());
            if (RA != NULL)
                return RA -> GetSlice(SliceIndex);
        }
    }
    return NULL;
}

void WFCompilerSlice::
ClearAliasGroups(int pin)
{
    if (pin < AliasGroups.size()) {
        for (int ii = 0; ii < AliasGroups[pin].size(); ii++) {
            if (AliasGroups[pin][ii] != NULL) {
                delete AliasGroups[pin][ii];
                AliasGroups[pin][ii] = NULL;
            }
        }
        AliasGroups[pin].clear();
    }
}

union alias_usage_t {
    int Word;
    struct {
        unsigned short Data;
        unsigned char Direction;
        char Prev;
    } Fields;
};

bool WFCompilerSlice::
ValidateInputs()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int pin, ii;
        int hwtype = WFCompilerManager::GetHardwareType();
        // Validate AliasMap usage
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
                if (amap.Valid()) {
                    std::vector<unsigned int> alias_usage(4, 0);  // 128 bits for all possible ASCII characters
                    int ncells = wfcomp.GetNumCCells(pin);
                    int nalias = 0;
                    for (ii = 0; ii < ncells; ii++) {
                        UTLCCell2Support ccell = wfcomp.GetCompositeCell2(pin, ii);
                        if (ccell.Valid()) {
                            char alias = ccell.GetAlias();
                            if ((alias_usage[alias >> 5] & (1 << (alias & 0x1F))) == 0) {
                                alias_usage[alias >> 5] |= (1 << (alias & 0x1F));
                                nalias++;
                            }
                        }
                    }
                    // Validate the set of Alias'
                    std::set<int> unique_usage;
                    for (int word = 0; word < alias_usage.size(); word++) {
                        if (alias_usage[word] != 0) {
                            for (ii = 0; ii < 32; ii++) {
                                if (alias_usage[word] & (1 << ii)) {
                                    char alias = (word * 32) + ii;
                                    UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(alias);
                                    if (ainfo.Alias == alias) {
                                        alias_usage_t ausage;
                                        ausage.Fields.Prev = (ainfo.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS) ? 1 : 0;
                                        ausage.Fields.Data = (ainfo.AliasData >= 0) ? ainfo.AliasData : 0;
                                        ausage.Fields.Direction = ainfo.AliasDirection;
                                        
                                        std::set<int>::iterator it1 = unique_usage.find(ausage.Word);
                                        if (it1 == unique_usage.end())
                                            unique_usage.insert(ausage.Word);
                                    }
                                }
                            }
                        }
                    }
                    // At this point, there should be eight or less Alias usages on this pin
                    if (unique_usage.size() > 4) {
                        char buff[1024];
                        PinM PMPin = UTL_GetPinMFromPgid(pin);
                        sprintf(buff, "PatternSetup %s, Pin %s has %zd combinations of Alias data, direction, and previous used. %s digital supports no more than four combinations per PatternSetup.", (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), unique_usage.size(), GetInstrumentName(hwtype, true));
                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                }
            }
        }

        // Validate Waveform usage
        std::set<int> dr_error_done;  // We want to process errors once per WaveformTable Row
        std::set<int> cp_error_done;  // We want to process errors once per WaveformTable Row
        std::set<int>::iterator eit;
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                int ncells = wfcomp.GetNumCCells(pin);
                for (ii = 0; ii < ncells; ii++) {
                    UTLCCell2Support ccell = wfcomp.GetCompositeCell2(pin, ii);
                    if (ccell.Valid()) {
                        int wfrowid = ccell.GetWFRowId();
                        if (wfrowid >= 0) {  // Rowid will be -1 if this is a PeriodDash cell
                            UTLCCell2Support::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                            if ((ainfo.AliasDirection == UTLCCell2Support::AM_DIR_INPUT) || (ainfo.AliasDirection == UTLCCell2Support::AM_DIR_BOTH)) {
                                if (ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, PD_TypeName) < 0) {
                                    eit = dr_error_done.find(wfrowid);
                                    if (eit == dr_error_done.end()) {
                                        dr_error_done.insert(wfrowid);
                                        char buff[1024];
                                        PinM PMPin = UTL_GetPinMFromPgid(pin);
                                        UTLGCellSupport gcell = ccell.GetGCell();
                                        sprintf(buff, "PatternSetup %s, Pin %s, WFTRef %s, Alias %c, Waveform Row %s:\n Drive Waveform usage is not supported on %s digital.", 
                                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)gcell.GetWFTRef(pin), ccell.GetAlias(), (const char *)ccell.GetWFCellName(), GetInstrumentName(hwtype, true));
                                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                    }
                                    status = false;
                                }
                            }
                            if ((ainfo.AliasDirection == UTLCCell2Support::AM_DIR_OUTPUT) || ((ainfo.AliasDirection == UTLCCell2Support::AM_DIR_MASK) && (ainfo.AliasSource != UTLCCell2Support::AM_SOURCE_PREV)) || (ainfo.AliasDirection == UTLCCell2Support::AM_DIR_BOTH)) {
                                if (ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, PD_TypeName) < 0) {
                                    eit = cp_error_done.find(wfrowid);
                                    if (eit == cp_error_done.end()) {
                                        cp_error_done.insert(wfrowid);
                                        char buff[1024];
                                        PinM PMPin = UTL_GetPinMFromPgid(pin);
                                        UTLGCellSupport gcell = ccell.GetGCell();
                                        sprintf(buff, "PatternSetup %s, Pin %s, WFTRef %s, Alias %c, Waveform Row %s:\n Invalid compare waveform usage found. The %s digital only supports Edge compares.\n", 
                                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)gcell.GetWFTRef(pin), ccell.GetAlias(), (const char *)ccell.GetWFCellName(), GetInstrumentName(hwtype, true));
                                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                    }
                                    status = false;
                                }
                            }
                        }
                    }
                }
            }
        }
        return status;
    }
    return false;
}

bool WFCompilerSlice::
ResyncWFCGroups()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        // Resync Groups array
        bool changed = false;
        int ngroups = wfcomp.GetNumGroups(Slice);
        std::map<unsigned int, WFCGroup *> groups;
        std::map<unsigned int, WFCGroup *>::iterator it1;
        // Build up a new array, transfer original content as needed
        for (int ii = 0; ii < ngroups; ii++) {
            UTLWFCGroupSupport wfcg = wfcomp.GetGroup(Slice, ii);
            if (wfcg.Valid()) {
                unsigned int wfcg_id = wfcg.GetID();
                it1 = Groups.find(wfcg_id);
                if (it1 == Groups.end()) {  // not found, create it
                    WFCGroup *wfc_group = new WFCGroup(wfcg_id, *this);
                    groups[wfcg_id] = wfc_group;
                    changed = true;
                }
                else {  // move it over to the temporary map
                    groups[wfcg_id] = it1 -> second;
                    Groups.erase(it1);
                }
            }
        }
        // clean out any abandoned groups
        for (it1 = Groups.begin(); it1 != Groups.end(); ++it1) {
            if (it1 -> second != NULL) {
                delete it1 -> second;
                changed = true;
            }
         }
         Groups.clear();
         Groups = groups;
         return changed;
    }
    return false;
}

bool WFCompilerSlice::
ResolveWFCGroups()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        // Resolve Periods
        for (std::map<unsigned int, WFCGroup *>::iterator it1 = Groups.begin(); it1 != Groups.end(); ++it1)
            if ((it1 -> second != NULL) && (it1 -> second -> ResolvePeriods()) == false)
                status = false;
        return status;
    }
    return false;
}

bool WFCompilerSlice::
ResyncAliasGroups()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        // Resync AliasGroups array
        bool changed = false;
        int ii = 0, pin = 0;
        // Build up a new array
        std::vector<std::vector<PD::AliasGroup *> > agroups(ValidPins.size());
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                int ncells = wfcomp.GetNumCCells(pin);
                for (ii = 0; ii < ncells; ii++) {
                    UTLCCell2Support ccell = wfcomp.GetCompositeCell2(pin, ii);
                    if (ccell.Valid()) {
                        UTLWFCGroupSupport wfcg = wfcomp.GetGroup(Slice, ccell.GetWFCGroupIndex());
                        int alias_group_id = ccell.GetAliasGroupId();
                        UTLWFTNameSupport wft = wfcg.GetWFTName();
                        if (wfcg.Valid() && (alias_group_id >= 0) && wft.Valid()) {
                            WFTAliasGroupId wftag(wft.GetID(), alias_group_id);
                            int wftagid = (int)wftag;
                            if (wftagid >= agroups[pin].size())
                                agroups[pin].resize(wftagid + 1, NULL);
                            if (agroups[pin][wftagid] == NULL)
                                agroups[pin][wftagid] = new AliasGroup(wftagid, pin, *this, wfcg.IsPeriodDash());
                            agroups[pin][wftagid] -> AddCompositeCell(ccell.GetID());
                        }
                    }
                }
            }
        }
        // Compare each group of each pin to see if they have changed, transfer as needed
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                int nnew = agroups[pin].size();
                int nold = (pin < AliasGroups.size()) ? AliasGroups[pin].size() : 0;
                int ntest = (nold > nnew) ? nnew : nold;  // smallest size
                for (ii = 0; ii < ntest; ii++) {
                    if ((agroups[pin][ii] != NULL) && (AliasGroups[pin][ii] != NULL) && ((*agroups[pin][ii]) == (*AliasGroups[pin][ii]))) {
                        // we want to keep the original if it has not changed so any information in ResourceAllocator is left intact
                        delete agroups[pin][ii];
                        agroups[pin][ii] = AliasGroups[pin][ii];
                        AliasGroups[pin][ii] = NULL;
                    }
                    else {
                        changed = true;
                    }
                }
            }
        }
        // clean out any abandoned or changed groups
        for (pin = 0; pin < AliasGroups.size(); pin++) {
            for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                if (AliasGroups[pin][ii] != NULL) {
                    delete AliasGroups[pin][ii];   // should cause it to release it's resources
                    AliasGroups[pin][ii] = NULL;
                    changed = true;
                }
                AliasGroups[pin].clear();
            }
        }
        AliasGroups.clear();
        AliasGroups = agroups;
        return changed;
    }
    return false;
}
// ResyncAliasGroups will replace the AliasGroups for all that have different CompositeCell 
// content thus the AliasGroup AliasUsage will be empty. For those that have changed the
// Build method will resolve and submit the information to the Resource Allocator.
bool WFCompilerSlice::
ResolveAliasGroups()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int ii, pin;
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                // First resolve and see if new LowSpeed decision is needed
                bool need_ls = false;
                for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                    if (AliasGroups[pin][ii] != NULL) {
                        if (AliasGroups[pin][ii] -> Resolve() == false)
                            status = false;
                        else if ((AliasGroups[pin][ii] -> GetStatus() & AliasGroupBuilt) == 0) {  // indicates something changed
                            need_ls = true;
                        }
                    }
                }
                if (need_ls) {
                    int ls_choice = 0xFFFFFFF;
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if ((AliasGroups[pin][ii] != NULL) && (AliasGroups[pin][ii] -> IsPeriodDash() == false)) {
                            int group_lsbits = AliasGroups[pin][ii] -> GetLSBits() & LSWFAll;
                            if (group_lsbits != 0)  // This error is caught earlier, don't use it for this decision
                                ls_choice &= group_lsbits;
                            else
                                status = false;
                        }
                    }

                    if (ls_choice == 0) {  // Error condition
                        // Group up the usage by lsbits
                        std::map<int, std::set<int> > ls2ag;
                        for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                            if ((AliasGroups[pin][ii] != NULL) && (AliasGroups[pin][ii] -> IsPeriodDash() == false)) {
                                int lsbits = AliasGroups[pin][ii] -> GetLSBits() & LSWFAll;
                                if (lsbits != 0)
                                    ls2ag[lsbits].insert(ii);
                            }
                        }
                        // format the usage string
                        std::string ls_usage;
                        for (auto it1 = ls2ag.begin(); it1 != ls2ag.end(); ++it1) {
                            int lsbits = it1 -> first;
                            std::set<std::string> fmts;
                            for (ii = 0; ii < LSNumBits; ii++)
                                if ((1 << ii) & lsbits)
                                    fmts.insert(GetWFFormatName(ii));
                            if ((lsbits != 0) && (fmts.size() > 0)) {
                                int cnt = 0;
                                ls_usage += "    ";
                                int nwfs = it1 -> second.size();
                                char buff2[32];
                                sprintf(buff2, "%d", nwfs);
                                ls_usage += buff2;
                                ls_usage += " WaveformTable Row";
                                ls_usage += ((nwfs > 1) ? "s resolve to " : " resolves to ");
                                if (fmts.size() == 1)
                                    ls_usage += (*fmts.begin());
                                else {
                                    cnt = 0;
                                    for (auto it2 = fmts.begin(); it2 != fmts.end(); ++it2) {
                                        if ((fmts.size() > 2) && (cnt > 0))
                                            ls_usage += ", ";
                                        if (cnt == (fmts.size() - 1))
                                            ls_usage += (fmts.size() > 2) ? "or " : " or ";
                                        else if (cnt > 0)
                                            ls_usage += " ";
                                        ls_usage += *it2;
                                        cnt++;
                                    }
                                }
                                ls_usage += ": ";
                                cnt = 0;
                                for (auto it3 = it1 -> second.begin(); it3 != it1 -> second.end(); ++it3) {
                                    if (AliasGroups[pin][*it3] != NULL) {
                                        const std::set<unsigned int> &ccells = AliasGroups[pin][*it3] -> GetCompositeCells();
                                        UTLCCell2Support ccell(pin, *(ccells.begin()));
                                        if (ccell.Valid() && (cnt < 3)) {
                                            if (cnt > 0)
                                                ls_usage += ", ";
                                            ls_usage += ((cnt < 2) ? (const char *)ccell.GetWFCellName() : "...");
                                            cnt++;
                                        }
                                    }
                                }
                                ls_usage += "\n";
                            }
                        }
                        char buff[1024];
                        PinM PMPin = UTL_GetPinMFromPgid(pin);
                        sprintf(buff, "PatternSetup %s: Failed to find a common waveform format mode for pin %s due to conflicting user definitions.\nA pin can resolve to a single waveform format mode per PatternSetup: WFNormal \n%s", 
                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), ls_usage.c_str());
                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                    else {
                        // Pick first valid
                        for (ii = 0; ii < 32; ii++) {
                            if (ls_choice & (1 << ii)) {
                                ls_choice = 1 << ii;
                                break;
                            }
                        }
                        // Build all AliasGroups
                        for (ii = 0; ii < AliasGroups[pin].size(); ii++)
                            if (AliasGroups[pin][ii] != NULL)
                                if (AliasGroups[pin][ii] -> Build(ls_choice) == false)
                                    status = false;
                    }
                }
            }
        }
        return status;
    }
    return false;
}

bool WFCompilerSlice::
ResolveGWids()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        std::set<unsigned int> gwids;
        int ngroups = wfcomp.GetNumGroups(Slice);
        for (int gr = 0; gr < ngroups; gr++) {
            UTLWFCGroupSupport group = wfcomp.GetGroup(Slice, gr);
            if (group.Valid()) {
                int ngwids = group.GetNumGWids();
                bool is_dash = group.IsPeriodDash();
                for (int ii = 0; ii < ngwids; ii++) {
                    UTLGWidSupport gwid = group.GetGWid(ii);
                    if (gwid.Valid())
                        gwids.insert(gwid.GetID());
                }
            }
        }
        ResAllocatorSlice *RA = GetResourceAllocator();
        if (RA != NULL)
            RA -> SubmitGWids(Parent.GetWFCompilerId(), gwids);
        return true;
    }
    return false;
}
const int PD_FmtTblSize = 4;

const unsigned int PD_FmtTblStbMid =     0x00;
const unsigned int PD_FmtTblStbLo =      0x02;
const unsigned int PD_FmtTblStbHi =      0x04;
const unsigned int PD_FmtTblStbVal =     0x06;
const unsigned int PD_FmtTblMask =       0x01;
const unsigned int PD_FmtTblNoAction = PD_FmtTblStbHi | PD_FmtTblMask;

// Ready Format Table loading
bool WFCompilerSlice::
ProcessAliasGroups(const ResAllocatorSlice &RAS)
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        using namespace LTXC::PHX_PD3x::SEG1::PD3;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        int wfcompid = Parent.GetWFCompilerId();
        FormatTableData.clear();
        FormatTableRes.clear();
        for (std::map<int, LTXC::Core::DmaScatterBuffer *>::iterator it1 = FormatTableDma.begin(); it1 != FormatTableDma.end(); ++it1)
            if (it1 -> second != NULL)
                delete it1 -> second;
        FormatTableDma.clear();
        FormatTableData.resize(MasterPins.size());
        const std::map<int, LTXC::Core::Resource> &all_pd_by_uid = ResAllocatorManager::GetAllPDResourceByUid();
        for (int pin = 0; pin < MasterPins.size(); pin++) {
            if ((MasterPins[pin] == pin) && (pin < AliasGroups.size())) {  // Only process Master pins
                const std::vector<int> &patdata = RAS.GetPatternData(pin);
                FormatTableData[pin].resize(PD_FmtTblSize, PD_FmtTblNoAction);
                bool has_dash = false;
                for (int ii = 0; ii < AliasGroups[pin].size(); ii++)
                    if (AliasGroups[pin][ii] != NULL)
                        if (AliasGroups[pin][ii] -> AppendFormatData(FormatTableData[pin], patdata, has_dash) == false)
                            status = false;
                Core::Resource cres;                                                    // Create resource which include both Master and its Slave pins
                for (int pin2 = 0; pin2 < MasterPins.size(); pin2++) {
                    if (MasterPins[pin2] == pin) {
                        UTL::PinML pinml = UTL_GetPinMLFromPgid(pin2);
                        utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                        ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                        cres += ipins.GetFilteredTesterBusResource();
                    }
                }
                for (Core::SegmentRsrcIter segItr(cres); !segItr.atEnd(); ++segItr) {
                    int uid = (*segItr).currRegisterBus() -> getUid();
                    FormatTableRes[uid].push_back(std::make_pair(pin, *segItr));
                    if (FormatTableDma[uid] == NULL) {
                        std::map<int, LTXC::Core::Resource>::const_iterator it2 = all_pd_by_uid.find(uid);
                        reg.setResource(it2 != all_pd_by_uid.end() ? it2 -> second : *segItr);
                        FormatTableDma[uid] = new Core::DmaScatterBuffer(reg);
                    }         
                    Core::DmaScatterBuffer *dma = FormatTableDma[uid];
                    if (dma != NULL) {
                        dma -> setResource(*segItr);
                        dma -> write(TG_FMT_P, 0);
                        for (int zz = 0; zz < FormatTableData[pin].size(); zz++)
                            dma -> write(TG_FMT, FormatTableData[pin][zz]);
                    }
                }
            }
        }
        return status;
    }
    return false;
}

bool WFCompilerSlice::
ProcessPeriodMCL(const ResAllocatorSlice &RAS)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        UTL::Expression pin_ee = RAS.GetPinsExpr();
        int wfcompid = Parent.GetWFCompilerId();
        int hwtype = WFCompilerManager::GetHardwareType();
        int handle = GetPeriodMCLHandle();
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_pd_digital") -> GetDriverID();
        if (ZeroExprId < 0) {
            ZeroExprId = wfcomp.AllocateLocalExpression();
            wfcomp.ChangeLocalExpression(ZeroExprId, "0s");
        }
        if (handle >= 0) {
            bool status = true;
            wfcomp.ResetMCL(handle);  // clear it before we rebuild it
            // First entry in PeriodMCL to resolve current context of CalId and MasterClock
            UTL::Expression ZeroExpr = wfcomp.GetLocalExpression(ZeroExprId);
            int ii = 0, pin = 0;
            // Process Period expressions
            std::map<unsigned int, WFCGroup *>::iterator it1;
            std::vector<int> all_period_ids;
            for (it1 = Groups.begin(); it1 != Groups.end(); ++it1) {
                UTLWFCGroupSupport gr(it1 -> first);
                if (gr.Valid() && (gr.IsPeriodDash() == false)) {
                    int pltsa = RAS.GetPeriodLTSA(wfcompid, gr.GetWFTName());
                    int expr_id = GetCompressedPeriod(pltsa);
                    if (expr_id < 0)
                        expr_id = it1 -> second -> GetLocalExprId();
                    if (expr_id >= 0) {
                        all_period_ids.push_back(expr_id);
                        UTL::Expression ee = wfcomp.GetLocalExpression(expr_id);
                        wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_PERIOD, pin_ee, ee, pltsa);
                    }
                    else {
                        char buff[1024];
                        sprintf(buff, "PatternSetup %s, WFTRef %s: Valid Period expression was not found in WaveformTables.", 
                            (const char *)wfcomp.GetParentName(), (const char *)gr.GetName());
                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                }
            }
            return status;
        }
    }
    return false;
}

bool WFCompilerSlice::
ProcessPinMCL(const ResAllocatorSlice &RAS)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        int wfcompid = Parent.GetWFCompilerId();
        int hwtype = WFCompilerManager::GetHardwareType();
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_pd_digital") -> GetDriverID();
        if (ZeroExprId < 0) {
            ZeroExprId = wfcomp.AllocateLocalExpression();
            wfcomp.ChangeLocalExpression(ZeroExprId, "0s");
        }
        for (int yy = 0; yy < NStrobes; ++yy) { // Intialize CStbExprs to UTL_VOID
            for (int zz = 0; zz < PD_NumLTS; ++zz) {
                CStbExprs[yy][zz] = UTL_VOID;
            }   
        }
        int handle = GetMarkerMCLHandle();
        if (handle >= 0) {
            int pin, ii, mk;
            bool status = true;
            std::vector<int> regs(NMarkers, -1);
            regs[STB] = TG_STB;
            UTL::Expression ZeroExpr = wfcomp.GetLocalExpression(ZeroExprId);
            wfcomp.ResetMCL(handle);  // clear it before we rebuild it
            int cstb_index = 0; // keep track of number of central strobes used
            bool cstb_incr = false;
            for (pin = 0; pin < MasterPins.size(); pin++) {
                if ((MasterPins[pin] == pin) && (pin < AliasGroups.size())) {
                    const std::vector<int> &ltsa = RAS.GetLTSAs(wfcompid, pin);
                    UTL::Expression pg = RAS.GetMasterPinExpr(pin);
                    bool has_kap = false;
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if ((AliasGroups[pin][ii] != NULL) && (ii < ltsa.size())) {  // AliasGroups are indexed by WFTAliasGroupId
                            if (AliasGroups[pin][ii] -> GetPatUsage() & WA_KAP) {
                                has_kap = true;
                                break;
                            }
                        }
                    }
                    if (has_kap == false)
                       wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_MASK, pg, ZeroExpr, PDMarkerMaskAFlag);
                    std::set<int> marker_done;
                    cstb_incr = false;
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if ((AliasGroups[pin][ii] != NULL) && (ii < ltsa.size()) && (AliasGroups[pin][ii] -> IsPeriodDash() == false) && (marker_done.find(ltsa[ii]) == marker_done.end())) {  // AliasGroups are indexed by WFTAliasGroupId
                            marker_done.insert(ltsa[ii]);
                            int flags = (AliasGroups[pin][ii] -> GetPatUsage() & WA_KAP) ? PDMarkerKAPFlag : 0;
                            if (has_kap) {
                                int modifier_mask = 0;
                                for (mk = 1; mk < NMarkers; mk++) {
                                    int expr_id = AliasGroups[pin][ii] -> GetLocalExprId(PD_Marker(mk));
                                    if (expr_id < 0)
                                        modifier_mask |= PDMarkerMaskSFlag; 
                                }                                
                                if (modifier_mask != 0)
                                    wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_MASK, pg, ZeroExpr, modifier_mask | flags | (ltsa[ii] & PDMarkerTSMask));
                            }
                            for (mk = 1; mk < NMarkers; mk++) { // No MCL needed for IOE
                                int expr_id = GetCompressedTiming(pin, mk, ltsa[ii]);
                                if (expr_id < 0)
                                    expr_id = AliasGroups[pin][ii] -> GetLocalExprId(PD_Marker(mk));
                                if (expr_id >= 0) {
                                    UTL::Expression ee = wfcomp.GetLocalExpression(expr_id);
                                    if ((ee.Valid()) && (ee != UTL_VOID)) {
                                        bool found = false;
                                        int ts = ltsa[ii] & PDMarkerTSMask;
                                        StringS expr_val1 = ee.GetDisplayString();
                                        for(int jj = 0; !found && jj < CStbExprs.size(); ++jj) {
                                            for(int kk = 0; kk < CStbExprs[jj].size(); ++kk) {
                                                if ((kk == ts)&&(CStbExprs[jj][kk].Valid())&&(CStbExprs[jj][kk] != UTL_VOID)) { //found same expr on same timeset
                                                    StringS expr_val2 = (CStbExprs[jj][kk]).GetDisplayString();
                                                    if (expr_val2 == expr_val1) {
                                                        found = true;
                                                        flags |= (PDMarkerCSTB0Flag << jj);
                                                        wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_STB, pg, ee, flags | ts);
                                                        AliasGroups[pin][ii] -> SetCSTBExpr(ee, jj);
                                                        break;
                                                    }   
                                                }    
                                            }    
                                        }
                                        if (!found) {
                                            if (cstb_index >= NStrobes) {
                                                char buff[1024];
                                                sprintf(buff, "PatternSetup %s, Pin %s. %s digital supports no more than four unique strobe timings per timeset.",(const char *)wfcomp.GetParentName(), UTL_GetPinName(pin), GetInstrumentName(hwtype, true));
                                                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                                return false;
                                            }
                                            if (CStbExprs[cstb_index][ts] == UTL_VOID) {
                                                CStbExprs[cstb_index][ts] = ee;
                                                flags |= (PDMarkerCSTB0Flag << cstb_index);
                                                wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_STB, pg, ee, flags | ts);
                                                AliasGroups[pin][ii] -> SetCSTBExpr(ee, cstb_index);
                                                cstb_incr = true;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (cstb_incr)
                        cstb_index++;  
                }
            }
            return true;
        }
    }
    return false;
}

// Unit test access to WFCGroups
int WFCompilerSlice::
GetNumGroups() const
{
    return Groups.size();
}

const WFCGroup *WFCompilerSlice::
GetGroup(int groupIdx) const
{
    if ((groupIdx >= 0) && (groupIdx < Groups.size())) {
        std::map<unsigned int, WFCGroup *>::const_iterator it1 = Groups.begin();
        std::advance(it1, groupIdx);
        if (it1 != Groups.end())
            return it1 -> second;
    }
    return NULL;
}

// Unit test access to AliasGroups
int WFCompilerSlice::
GetNumAliasGroups(int pin) const
{
    if ((pin >= 0) && (pin < AliasGroups.size()))
        return AliasGroups[pin].size(); 
    return 0;
}

const AliasGroup *WFCompilerSlice::
GetGroup(int pin, int aliasgroupIdx) const
{
    if ((pin >= 0) && (pin < AliasGroups.size()))
        if ((aliasgroupIdx >= 0) && (aliasgroupIdx < AliasGroups[pin].size()))
            return AliasGroups[pin][aliasgroupIdx];
    return NULL;
}

// Unit test access to PinModeRows
const PinModeRow *WFCompilerSlice::
GetPinModeRow(int pin) const
{
    return Parent.GetPinModeRow(pin);
}

// Unit test access to MCL handles
int WFCompilerSlice::
GetPeriodMCLHandle() const
{
    return PeriodMCLHandle;
}

int WFCompilerSlice::
GetMarkerMCLHandle() const
{
    return MarkerMCLHandle;
}

void WFCompilerSlice::
ResetMCLs()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        if (PeriodMCLHandle >= 0)
            wfcomp.ResetMCL(PeriodMCLHandle);
        if (MarkerMCLHandle >= 0)
            wfcomp.ResetMCL(MarkerMCLHandle);
    }
}

// ***************************************************************************** 
// WFCGroup class

WFCGroup::
WFCGroup(unsigned int id, WFCompilerSlice &parent) : ID(id), Parent(parent), UserPeriod(UTL_VOID), UserPeriodStr(), LocalExprId(-1), IsDash(false)
{
}

WFCGroup::
~WFCGroup()
{
    Zap();
}

UTLWFTNameSupport WFCGroup::
GetWFTName() const
{
    UTLWFCGroupSupport wfcg(ID);
    if (wfcg.Valid())
        return wfcg.GetWFTName();
    return UTLWFTNameSupport();
}
// The generic WFCompiler returns a Period expression that has an expression function in it. That
// function hides the original user expression of the WaveformTable from the ResolvePeriods code
// below. This code grabs the first level of the expression ancestry which will contain both the
// user period expression as well as the BasePeriod expression. We cache this string so we can
// tell when either expression is changed.
static void pd_StuffUserStrings(const UTL::Expression &ee, std::string &str, bool disable_comp)
{
    if (ee.Valid()) {
        str.clear();
        str = (const char *)ee.GetInputString();
        int nanc = ee.GetNumberOfAncestors();
        for (int ii = 0; ii < nanc; ii++) {
            UTL::Expression ee1 = ee.GetAncestor(ii);
            if (ee1.Valid())
                str += (const char *)ee1.GetInputString();
        }
        str += disable_comp ? " true" : " false";
    }
}

// Resolve Task 
bool WFCGroup::
ResolvePeriods()
{
    UTLWFCGroupSupport wfcg(ID);
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid() && wfcg.Valid()) {
        IsDash = wfcg.IsPeriodDash();
        if (IsDash)
            return true;
        Expression ee = wfcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
        std::string ustr;
        pd_StuffUserStrings(ee, ustr, wfcg.GetDisableCompression());
        if (ee.Valid() && (ustr.size() > 0) && (ee.GetFloatValue() != UTL_VOID)) {
            if (UserPeriodStr != ustr) {  // It's changing
                Zap();
                UserPeriod = ee;
                UserPeriodStr = ustr;
                LocalExprId = wfcomp.AllocateLocalExpression(ee);
                ResAllocatorSlice *RA = Parent.GetResourceAllocator();
                if (RA != NULL)
                    RA -> SubmitPeriod(Parent.GetWFCompilerId(), wfcg.GetWFTName(), wfcomp.GetLocalExpression(LocalExprId), wfcg.GetDisableCompression());
            }
            return true;
        }
        else {  // Process error
            char buff[1024];
            sprintf(buff, "PatternSetup %s, WFTRef %s: T0 Period not properly defined.",
                (const char *)wfcomp.GetParentName(), (const char *)wfcg.GetName());
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
        }
    }
    return false;
}
// Get the local Period expression for this WFCGroup
int WFCGroup::
GetLocalExprId() const
{
    return LocalExprId;
}

// Get period value 
double WFCGroup::
GetPeriod() const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if ((wfcomp.Valid()) && (LocalExprId >= 0) && (IsDash == false)) {
        Expression ee = wfcomp.GetLocalExpression(LocalExprId);
        FloatM val = UserPeriod.GetFloatValue();
        if (val.Valid())
            return (double)(val[*(ActiveSites.Begin())]);
    }
    return 0.0;
}

bool WFCGroup::
IsPeriodDash() const
{
    return IsDash;
}

// Reset the class to initial state for incremental update 
void WFCGroup::
Zap()
{
    UserPeriod = UTL_VOID;
    IsDash = false;
    if (LocalExprId >= 0)  {
        UTLWFCompilerSupport wfcomp(Parent.GetID());
        UTLWFCGroupSupport wfcg(ID);
        if (wfcomp.Valid() && wfcg.Valid()) {
            ResAllocatorSlice *RA = Parent.GetResourceAllocator();
            if (RA != NULL)
                RA -> UnsubmitPeriod(Parent.GetWFCompilerId(), wfcg.GetWFTName());
            wfcomp.DeleteLocalExpression(LocalExprId);
                // HELP! Need to mark parent for rebuild of Period MCL
        }
    }
    LocalExprId = -1;
}

void WFCGroup::
DebugDump(FILE *file, int indent) const
{
    UTLWFCGroupSupport wfcg(ID);
    if (wfcg.Valid() && (IsDash == false))
        fprintf(file, "%sWFCGroup 0x%08X %s: UserPeriod %d, %s (%s)\n", GetIndent(indent), ID, (const char *)wfcg.GetName(), LocalExprId,
            UserPeriod.Valid() ? (const char *)UserPeriod.GetInputString() : "UTL_VOID", UserPeriod.Valid() ? (const char *)UserPeriod.GetDisplayString() : "");
    else if (wfcg.Valid() && IsDash)
        fprintf(file, "%sWFCGroup 0x%08X %s:\n", GetIndent(indent), ID, (const char *)wfcg.GetName());
    else
        fprintf(file, "%sWFCGroup 0x%08X is Invalid\n", GetIndent(indent), ID);
}


// ***************************************************************************** 
// AliasGroup class

AliasGroup::
AliasGroup(int alias_group_id, int pin, WFCompilerSlice &parent, bool is_dash) : Status(AliasGroupNoStatus), WFTAliasGroup(alias_group_id), Parent(parent), 
                Pin(pin), AliasUsage(0), LSBits(0), LSBitUsed(0), CCells(), WaveformLU(-1), MergedExprs(), LocalExprIds(),
                LSSignature(0), PatUsage(0), DashWFT(is_dash), CSTBIndex(-1), CSTBExpr()
{
    for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
        MergedExprs[ii] = UTL_VOID;
    memset(&LocalExprIds, -1, sizeof(LocalExprIds));
    CSTBExpr = UTL_VOID;
}

AliasGroup::
AliasGroup(const AliasGroup &ot) : WFTAliasGroup(ot.WFTAliasGroup), Parent(ot.Parent), Pin(ot.Pin), AliasUsage(ot.AliasUsage), Status(ot.Status),
        LSBits(ot.LSBits), LSBitUsed(ot.LSBitUsed), CCells(ot.CCells), WaveformLU(ot.WaveformLU), MergedExprs(), LocalExprIds(),
        LSSignature(ot.LSSignature), PatUsage(ot.PatUsage), DashWFT(ot.DashWFT)
{
    for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
        MergedExprs[ii] = ot.MergedExprs[ii];
    memset(&LocalExprIds, -1, sizeof(LocalExprIds));
    CSTBExpr = ot.CSTBExpr;
}

AliasGroup::
~AliasGroup()
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid()) {
        for (int ii = 0; ii < (sizeof(LocalExprIds) / sizeof(LocalExprIds[0])); ii++)
            if (LocalExprIds[ii] >= 0)
                wfcomp.DeleteLocalExpression(LocalExprIds[ii]);
    }
    CSTBExpr = UTL_VOID;
}
 
AliasGroup &AliasGroup::
operator=(const AliasGroup &ot)
{
    Status = ot.Status;
    WFTAliasGroup = ot.WFTAliasGroup;
    AliasUsage = ot.AliasUsage;
    LSBits = ot.LSBits;
    LSBitUsed = ot.LSBitUsed;
    CCells = ot.CCells;
    DashWFT = ot.DashWFT;
    WaveformLU = ot.WaveformLU;
    CSTBIndex = ot.CSTBIndex;
    for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
        MergedExprs[ii] = ot.MergedExprs[ii];
    CSTBExpr = ot.CSTBExpr;
    return *this;
}

// Get the status of the object
AliasGroupStatus AliasGroup::
GetStatus() const
{
    return Status;
}

void AliasGroup::
SetStatusBit(int bits)
{
    Status = AliasGroupStatus(Status | bits);
}

void AliasGroup::
ResetStatusBit(int bits)
{
    Status = AliasGroupStatus(Status & ~bits);
}

bool AliasGroup::
operator==(const AliasGroup &ot) const
{
    if ((WFTAliasGroup == ot.WFTAliasGroup) && (CCells == ot.CCells))
        return true;
    return false;
}

bool AliasGroup::
operator!=(const AliasGroup &ot) const
{
    return ((*this) == ot) ? false : true;
}

// Resolve waveform usage and find choices
bool AliasGroup::
Resolve()
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    UTLAliasMapSupport amap;
    if  (wfcomp.Valid())
        amap = wfcomp.GetPinAliasMap(Pin);
    const UTL_WaveformLib *cp_table = WFCompilerManager::instance() -> GetTranslationTable(true);
    int hwtype = WFCompilerManager::GetHardwareType();
    if (wfcomp.Valid() && amap.Valid() && (cp_table != NULL)) {
        bool status = true;
        std::set<unsigned int>::iterator it1;
        if ((Status & AliasGroupResolved) == 0) {
            ResetStatusBit(AliasGroupBuilt);
            AliasUsage = 0;
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                // Build up the AliasUsage and submit to Resource Allocator
                UTLCCell2Support ccell(Pin, *it1);
                if (ccell.Valid()) {   // This should always be valid or the object structure is broken
                    char alias = ccell.GetAlias();
                    int alias_index = amap.GetAliasIndexInGroup(alias);
                    if (alias_index >= 0)  // This should always be positive or the object structure is broken
                        AliasUsage |= ((int64_t)1 << alias_index);
                }
            }
            SetStatusBit(AliasGroupResolved);
        }
        else {   // Check to see if the Waveform choices have changed and if so, update LSBits
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                UTLCCell2Support ccell(Pin, *it1);
                if (ccell.Valid()) {   // This should always be valid or the object structure is broken
                    int cp_index = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, PD_TypeName);
                    if (cp_index != WaveformLU)
                        ResetStatusBit(AliasGroupBuilt);
                }
                else { throw std::runtime_error("Internal issue 1 in PD::AliasGroup::Resolve"); }
            }
        }
        if (((Status & AliasGroupBuilt) == 0) && (DashWFT == false)) {
            LSBits = 0;
            it1 = CCells.begin();
            UTLCCell2Support ccell(Pin, *it1);
            if (ccell.Valid()) {   // This should always be valid or the object structure is broken
                // Find the Waveform LSBit choices, waveforms should have already been validated
                WaveformLU = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, PD_TypeName);
                int cp_ls_bits = 0;
                if (WaveformLU >= 0) {  // Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &cp_unique = (*cp_table)[WaveformLU];
                    int num_unique = cp_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const PD::WaveformData &>(cp_unique[wfn]);
                        cp_ls_bits |= wf.GetLSBits();
                    }
                }
                LSBits = cp_ls_bits;
            }
            else { throw std::runtime_error("Internal issue 2 in PD::AliasGroup::Resolve"); }
        }
        return status;
    }
    return false;
}

// Finish the resolve using per pin LSBit choice
bool AliasGroup::
Build(int lsbit)
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    const UTL_WaveformLib *cp_table = WFCompilerManager::instance() -> GetTranslationTable(true);
    if (wfcomp.Valid() && (cp_table != NULL) && ((Status & AliasGroupBuilt) == 0)) {
        bool status = true;
        LSBitUsed = lsbit;
        for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
            MergedExprs[ii] = UTL_VOID;
        std::vector<UTL_StateType> mk_events(NMarkers, UTL_FIRST_STATE);
        std::vector<std::string> mk_types(NMarkers);
        std::vector<int> mk_index(NMarkers, -1);
        
        // Transfer the expressions to the marker locations as per TranslationTable
        std::set<unsigned int>::iterator it1;
        int cp_pick = -1, ii, ls_additions = 0;
        if ((WaveformLU >= 0) && (DashWFT == false)) {
            // Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &cp_unique = (*cp_table)[WaveformLU];
            int num_unique = cp_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const PD::WaveformData &>(cp_unique[wfn]);
                if (wf.GetLSBits() & LSBitUsed) {
                    if (cp_pick < 0) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        cp_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (cp_pick >= 0) {  // If this is not true there is some algorithm error in this code
                const WaveformData &wf = static_cast<const PD::WaveformData &>(cp_unique[cp_pick]);
                it1 = CCells.begin();
                UTLCCell2Support ccell(Pin, *it1);
                if (ccell.Valid()) {   // This should always be valid or the object structure is broken
                    std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                    ccell.GetWaveformInfo(UTL_CompareWFType, events);
                    // At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
                    // to the minimum number of edge rule above. This can change in the future to which this algorithm
                    // will have to made much more intelligent.
                    for (ii = 1; ii < events.size(); ii++) {
                        if (events[ii].second.Valid()) {    // Expression must be valid
                            PD_Marker mk = wf.GetMarker(ii);
                            if (mk == STB) {
                                if (MergedExprs[mk].Valid()) {  // Expression already defined, check that it is same composition
                                    if (MergedExprs[mk].SameComposition(events[ii].second) == false) {
                                        char buff[4096];
                                        PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                        sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s%s: Marker for compare edge %d (%s)\nis shared with %s edge %d (%s) on PD hardware. Expressions must have same composition.\n\"%s\" does not equal \"%s\".", 
                                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), "", 
                                            ii, UTL_StateName(events[ii].first), mk_types[mk].c_str(), mk_index[mk], UTL_StateName(mk_events[mk]),
                                            (const char *)MergedExprs[mk].GetInputString(), (const char *)events[ii].second.GetInputString());
                                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                        status = false;
                                    }
                                }
                                else
                                    MergedExprs[mk] = events[ii].second;
                            }
                        }
                        else {   // Missing expression, flag error
                            char buff[1024];
                            PinM PMPin = UTL_GetPinMFromPgid(Pin);
                            sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Compare edge %d is missing a valid Expression.", 
                                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), ii);
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
                else { throw std::runtime_error("Internal issue 3 in PD::AliasGroup::Build"); }
            }
            else { throw std::runtime_error("Internal issue 4 in PD::AliasGroup::Build"); }
        }
        // Check GCell usage
        ResAllocatorSlice *RA = Parent.GetResourceAllocator();
        std::set<unsigned int>gcells;
        int waveform_id = -1;
        std::set<char> dash_alias, norm_alias;
        PatUsage = 0;
        for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
            UTLCCell2Support ccell(Pin, *it1);
            if (ccell.Valid()) {
                UTLGCellSupport gcell = ccell.GetGCell();
                gcells.insert(gcell.GetID());
                if (waveform_id < 0)
                    waveform_id = ccell.GetWFRowId();
                if (gcell.IsKeepAliveCell())
                    PatUsage |= WA_KAP;
                else
                    PatUsage |= WA_Logic;
            }
        }
        if ((PatUsage & WA_KAP) && ((PatUsage & (WA_Logic)) != 0)) {
            char buff[1024];
            PinM PMPin = UTL_GetPinMFromPgid(Pin);
            UTLWFTNameSupport wftname(WFTAliasGroupId(WFTAliasGroup).GetWFTNameId());
            sprintf(buff, "PatternSetup %s, Pin %s, same WFT (%s) used for KAP Pattern as Logic/Scan Patterns. Not supported on PD.", 
                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)wftname.GetName());
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        // Build local expressions
        for (ii = 1; ii < NMarkers; ii++) {
        // The routine for relating to the MasterClock is built into the expression allocate so 
        // we have to clear out the old expression so it isn't a memory leak.
            if (LocalExprIds[ii] >= 0) {
                wfcomp.DeleteLocalExpression(LocalExprIds[ii]);
                LocalExprIds[ii] = -1;
            }
            if (MergedExprs[ii].Valid() && ((ii != STB) || ((PatUsage & WA_KAP) == 0)))
                LocalExprIds[ii] = wfcomp.AllocateLocalExpression(MergedExprs[ii]);
        }
        // Submit the data to the ResourceAllocator
        LSSignature = Parent.GetPinModeSignature(Pin) | ls_additions | PatUsage | (DashWFT ? WA_IsDash : 0);
        if ((gcells.size() > 0) && (RA != NULL)) {
            int wfcompid = Parent.GetWFCompilerId();
            RA -> Unsubmit(wfcompid, Pin, WFTAliasGroup);

            PDCellRecord crec;
            crec.WFTAliasGroup = WFTAliasGroup;
            crec.AliasUsage = AliasUsage;
            crec.WFRowId = waveform_id;
            crec.LSBits = LSSignature;
            if (RA -> Submit(wfcompid, Pin, crec, gcells) != WFTAliasGroup)
                status = false;
        }
        else { throw std::runtime_error("Internal issue 5 in PD::AliasGroup::Build"); }

        if (status)
            SetStatusBit(AliasGroupBuilt);
        return status;
    }
    return false;
}

// Return the AliasGroupId this class represents
int AliasGroup::
GetWFTAliasGroupId() const
{
    return WFTAliasGroup;
}

// Return the bit field for the low speed modes
int AliasGroup::
GetLSBits() const
{
    return LSBits;
}

// Get signature of PinMode plus any additions
int AliasGroup::
GetLSSignature() const
{
    return LSSignature;
}
// Return the local expression id for specified Marker or -1 when the
// marker should be masked.
int AliasGroup::
GetLocalExprId(PD_Marker which) const
{
    if ((which >= 0) && (which < (sizeof(LocalExprIds) / sizeof(LocalExprIds[0]))) && (MergedExprs[which].Valid()))
        return LocalExprIds[which];
    return -1;
}

// Set the Composite Cells for the group
void AliasGroup::
AddCompositeCell(unsigned int id)
{
    if (id != UTLBaseWrapper::InvalidID) {
        CCells.insert(id);
        SetStatusBit(AliasGroupSetup);
    }
}

// Set the CSTBExpr for the group
void AliasGroup::
SetCSTBExpr(UTL::Expression cstb_expr, int index)
{
    if (index < NStrobes) {
        CSTBExpr = cstb_expr;
        CSTBIndex = index;
    }
}

int AliasGroup::
GetCSTBIndex() const
{
    return CSTBIndex;
}

UTL::Expression AliasGroup::
GetCSTBExpr() const
{
    return CSTBExpr;
}

// Get the set of Composite Cells for the group
const std::set<unsigned int> &AliasGroup::
GetCompositeCells() const
{
    return CCells;
}

int AliasGroup::
GetPatUsage() const
{
    return PatUsage;
}

bool AliasGroup::
IsPeriodDash() const
{
    return DashWFT;
}

// Append FormatTable data for hardware load
bool AliasGroup::
AppendFormatData(std::vector<unsigned int> &fmt_data, const std::vector<int> &pat_lookup, bool &has_dash) const
{
    std::set<unsigned int>::const_iterator it1;
    for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
        UTLCCell2Support ccell(Pin, *it1);
        if (ccell.Valid()) {
            UTLGCellSupport gcell = ccell.GetGCell();
            int gcellid = gcell.GetCellId();
            if ((gcellid >= 0) && (gcellid < pat_lookup.size())) {
                int slot = pat_lookup[gcellid];
                if ((slot >= 0) && (slot < fmt_data.size()) && (fmt_data[slot] == PD_FmtTblNoAction)) {
                    UTLCCell2Support::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                    switch(ainfo.AliasDirection) {
                        case UTLCCell2Support::AM_DIR_OUTPUT:
                            if (ainfo.AliasData == 0)
                                fmt_data[slot] = PD_FmtTblStbLo;
                            else if (ainfo.AliasData == 1)
                                fmt_data[slot] = PD_FmtTblStbHi;                    
                            else if (ainfo.AliasData == 256)
                                fmt_data[slot] = PD_FmtTblStbMid;
                            else if (ainfo.AliasData == 257)
                                fmt_data[slot] = PD_FmtTblStbVal;
                            break;
                        case UTLCCell2Support::AM_DIR_MASK:
                            fmt_data[slot] =  PD_FmtTblStbMid | PD_FmtTblMask;
                            break;
                        default:
                            break;
                    }
                }
            }
        }
    }
    return true;
}


std::string AliasGroup::
FormatCompressVarianceError(int mk, double value) const
{
    std::string ret;
    if (CCells.size() > 0) {
        UTLCCell2Support ccell(Pin, *(CCells.begin()));   
        if (ccell.Valid()) {
            char buff[4096];
            sprintf(buff, "\n    WFCell %s %s value %f%s", (const char *)ccell.GetWFCellName(), GetMarkerUserName(PD_Marker(mk)), (value > 1e-6) ? value * 1e6 : value * 1e9, (value >= 1e-6) ? "us" : "ns");
            ret = buff;
        }
    } 
    return ret;
}

void AliasGroup::
DebugDump(FILE *file, int indent) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(Pin);
    WFTAliasGroupId id(WFTAliasGroup);
    UTLWFTNameSupport ns(id.GetWFTNameId());
    PinM PMPin = UTL_GetPinMFromPgid(Pin);
    fprintf(file, "%sAliasGroup for %s, WFTAliasGroupId %d (%s, %d): LSBits 0x%X, LSBitUsed 0x%X, Status 0x%X\n", GetIndent(indent), 
        (const char *)PMPin.GetName(), WFTAliasGroup, (const char *)ns.GetName(), id.GetAliasGroupId(), LSBits, LSBitUsed, Status);
    fprintf(file, "%sAlias set: ", GetIndent(indent+1));
    int num = 0, ii;
    if (wfcomp.Valid() && amap.Valid()) {
        int alias_group_index = amap.GetAliasGroupIdIndex(id.GetAliasGroupId());
        for (ii = 0; ii < (sizeof(AliasUsage) * 8); ii++) {
            if (AliasUsage & ((int64_t)1 << ii)) {
                UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(alias_group_index, ii);
                if (num == 0)
                    fprintf(file, "%c", ainfo.Alias);
                else
                    fprintf(file, ", %c", ainfo.Alias);
                num++;
            }
        }
    }
    else
        fprintf(file, "%" __PRI64_PREFIX "d", AliasUsage);//32_to_64_porting
    fprintf(file, "\n%sWaveform Lookup: Compare %d\n", GetIndent(indent+1), WaveformLU);
    fprintf(file, "%sSTB = %6d : %s (%s)\n", GetIndent(indent+1), LocalExprIds[STB],
        MergedExprs[STB].Valid() ? (const char *)MergedExprs[STB].GetInputString() : "UTL_VOID", MergedExprs[STB].Valid() ? (const char *)MergedExprs[STB].GetDisplayString() : "");
}
// ***************************************************************************** 
// PinModeRow class

PinModeRow::
PinModeRow(unsigned int id, WFCompiler &parent) : ID(id), Parent(parent), IsDirty(true),
              Compare(PMCMP_NOT_DEFINED), Pins(UTL_VOID), PinSet(),
              Load(PMLD_NOT_DEFINED)
{
}

PinModeRow::
~PinModeRow()
{
}

unsigned int PinModeRow::
GetID() const
{
    return ID;
}

const UTL::PinML &PinModeRow::
GetPins() const
{
    return Pins;
}
bool PinModeRow::
HasChanged(const PinModeRow &ot) const
{
    UTLPinModeInfoSupport oPMI(ot.ID);
    if (IsDirty || (oPMI.Valid() == false))
        return true;
    
    // Compare change can mean that full waveform resolve is needed
    PINMODE_COMPARE ocompare = oPMI.GetCompareMode();
    if (ocompare == PMCMP_NOT_DEFINED)
        ocompare = PMCMP_PATTERN;
    if (ocompare != Compare)
        return true;
 
    return false;
}

// Validate and ready the register settings  
bool PinModeRow::
Validate()
{
    UTLPinModeInfoSupport PMI(ID);
    if (PMI.Valid()) {
        UTLWFCompilerSupport wfcomp(Parent.GetID());
        bool status = true;
        char buff[1024];
        int pmrow, subrow;
        PMI.GetPinModeRowIndex(pmrow, subrow);
        char buff1[512];
        if (subrow >= 0)
            sprintf(buff1, "PinMode row %d, SubRow %d", pmrow, subrow);
        else
            sprintf(buff1, "PinMode row %d", pmrow);
    
        int hwtype = WFCompilerManager::GetHardwareType();
    // Validate Drive usage
        UTL::PINMODE_DRIVE Drive = PMI.GetDriveMode();
        if ((Drive == PMDRV_LOW) || (Drive == PMDRV_HIGH) || (Drive == PMDRV_ON))  {
            sprintf(buff, "PatternSetup %s, %s: Drive Mode assigned to %s which is not supported on %s digital.", (const char *)Parent.GetParentName(), buff1, 
                ((Drive == PMDRV_LOW) ? "DriveLow" : (Drive == PMDRV_HIGH) ? "DriveHigh" : "DriveOn"), GetInstrumentName(hwtype, true));
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        } 

    // Validate Compare usage
        Compare = PMI.GetCompareMode();
        if (Compare == PMCMP_NOT_DEFINED)
            Compare = PMCMP_PATTERN;
        if (Compare == PMCMP_SRC_SYNC) {
            sprintf(buff, "PatternSetup %s, %s: Compare Mode assigned to SrcSync which is not supported on %s digital.", (const char *)Parent.GetParentName(), buff1, GetInstrumentName(hwtype, true));
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

    // Validate Load usage
        Load = PMI.GetLoadMode();
        if (Load == PMLD_NOT_DEFINED)
           Load = PMLD_OFF;
        if ((Load == PMLD_VTT) || (Load == PMLD_HVTT))  {
            sprintf(buff, "PatternSetup %s, %s: Load Mode assigned to %s which is not supported on %s digital.", (const char *)Parent.GetParentName(), buff1, 
                ((Load == PMLD_VTT) ? "VTT" : "HVTT"), GetInstrumentName(hwtype, true));
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

    // Validate Mux usage
        UTL::PINMODE_MUX Mux = PMI.GetMuxMode();
        if ((Mux == PMMUX_DUAL) || (Mux == PMMUX_QUAD))  {
            sprintf(buff, "PatternSetup %s, %s: Mux Mode assigned to %s which is not supported on %s digital.", (const char *)Parent.GetParentName(), buff1, 
                ((Mux == PMMUX_QUAD) ? "QuadPin" : "DualPin"), GetInstrumentName(hwtype, true));
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

     // Validate Diff usage
        UTL::PINMODE_DIFF Diff = PMI.GetDiffMode();
        if ((Diff == PMDIF_IN) || (Diff == PMDIF_OUT) || (Diff == PMDIF_BIDIRECT))  {
            sprintf(buff, "PatternSetup %s, %s: Diff Mode assigned to %s which is not supported on %s digital.", (const char *)Parent.GetParentName(), buff1, 
                ((Diff == PMDIF_IN) ? "Input" : (Diff == PMDIF_OUT) ? "Output" : "Bidirect"), GetInstrumentName(hwtype, true));
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

     // Validate Clock usage
        UTL::PINMODE_CLOCK Clock = PMI.GetClockMode();
        switch(Clock) {
        case PMCLK_C0_SYNC:
        case PMCLK_C1_SYNC:
        case PMCLK_C2_SYNC:
        case PMCLK_C3_SYNC: {
                sprintf(buff, "PatternSetup %s, %s: Clock Mode assigned to SYNC clock which is not supported on %s digital.", (const char *)Parent.GetParentName(), buff1, GetInstrumentName(hwtype, true));
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
            break;
        case PMCLK_C0_ASYNC:
        case PMCLK_C1_ASYNC:
        case PMCLK_C2_ASYNC:
        case PMCLK_C3_ASYNC: {
                sprintf(buff, "PatternSetup %s, %s: Clock Mode assigned to ASYNC clock which is not supported on %s digital.", (const char *)Parent.GetParentName(), buff1, GetInstrumentName(hwtype, true));
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
            break;
        default:
            break;
        }        
        return status;
    }
    return false;
}

bool PinModeRow::
Resolve()
{
    UTLPinModeInfoSupport PMI(ID);
    if (PMI.Valid())
        return true;
    return false;
}

// Report the pins for this PMRow
void PinModeRow::
ReportPins(const std::set<int> &pins)
{
    if (pins != PinSet) {
        if (pins.size() == 1)
            Pins = UTL_GetPinMLFromPgid(*(pins.begin()));
        else if (pins.size() > 1) {
            Pins.Erase();
            for (std::set<int>::const_iterator it1 = pins.begin(); it1 != pins.end(); ++it1) {
                UTL::PinM pinm = UTL_GetPinMFromPgid(*it1);
                Pins += pinm;
            }
        }
        PinSet = pins;
    }
}

void PinModeRow::
Build(std::vector<LTXC::Core::Resource> &pm_res)
{
    if (Pins.GetNumPins() > 0) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        const std::map<int, LTXC::Core::Resource> &all_pd_by_uid = ResAllocatorManager::GetAllPDResourceByUid();
        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
        Core::Resource pmres(ipins.GetFilteredTesterBusResource());
        if (Compare == PMCMP_PATTERN)
            pm_res[PM_CmpPat] |= pmres;
        else if ( Compare == PMCMP_MASK)
            pm_res[PM_CmpOff] |= pmres;
        if (Load == PMLD_OFF)
            pm_res[PM_LdOff] |= pmres;
        else if (Load == PMLD_RLOAD)
            pm_res[PM_LdRLoad] |= pmres;
        else if (Load == PMLD_ACTIVE_LOAD)
            pm_res[PM_LdActiveLoad] |= pmres;
    }
}
int PinModeRow::
GetPinModeSignature() const
{
// For PD we care about the Compare mode and Load Mode.
// We set BIT 0 to indicate valid data.

//  15  14  13  12  11  10  09  08  07  06  05  04  03  02  01  00 
//  -------------------------------------------------- [LD] [C]  1
    int bits = ((Compare == PMCMP_MASK) ? 2 : 0) | 1;  
    return bits;
}


// Return a string representing the user mode setup
std::string PinModeRow::
GetUserDesc() const
{
    char buff[1024];
    sprintf(buff, "Compare %s, Load %s", (const char *)UTLPinModeInfoSupport::GetPinModeCompareName(Compare), (const char *)UTLPinModeInfoSupport::GetPinModeLoadName(Load));
    std::string str = buff;
    return str;
}

void PinModeRow::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sPinModeRow ID 0x%08X, Compare %s, Load %s\n", 
        GetIndent(indent), ID, 
        (const char *)UTLPinModeInfoSupport::GetPinModeCompareName(Compare), 
        (const char *)UTLPinModeInfoSupport::GetPinModeLoadName(Load));
}




