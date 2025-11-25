// ***************************************************************************** 
// GX_WFCompiler.cpp

#include <cinttypes> //32_to_64_porting
#include "GXModesCache.h"
#include "GX_PatternLV.h"
#include "testerbus/resource/ResourceCache.h"
#include "testerbus/resource/SiteHelper.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "UTLDigitalSupport.h"
#include "gx_support/GXDigitalSupport.h"
#include <stdexcept>
#include <Profiler/Region_Timer.hxx>

using namespace std;
using namespace GX;
using namespace UTL;
using namespace LTXC;

// ****************************************************************************

// Array of managers, one per ConcurrentTest section 
static vector<unique_ptr<WFCompilerManager>> managers;

// representative hardware type ids - future support for addition GX instruments
static vector<int> hardwareTypes;

const char *GX_TypeName = "GX";

enum gx_LJClockIndex {
    LJCPinIndex,
    LJCRatioIndex,
    LJCNumIndex
};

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

// ***************************************************************************** 

union gx_lookup_t {
    int Word;
    struct {
        unsigned int SliceIndex : 5;
        unsigned int Pin        : 14;
        unsigned int Mk         : 4;
        unsigned int Lts        : 9;
    };
    gx_lookup_t(int wd = -1) : Word(wd) { }
    ~gx_lookup_t() { Word = -1; }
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
// GXCellRecord struct

GXCellRecord::
GXCellRecord() : WFTAliasGroup(-1), AliasUsage(0), WFRowId(-1), LSBits(0)
{
}

void GXCellRecord::
Set(int aliasgroup, unsigned int wftref, int wfrowid, int lsbits)
{
    WFTAliasGroupId wgi(wftref, aliasgroup);
    WFTAliasGroup = (int)wgi;
    WFRowId = wfrowid;
    LSBits = lsbits;
}

GXCellRecord &GXCellRecord::
operator=(const GXCellRecord &ot)
{
    WFTAliasGroup = ot.WFTAliasGroup;
    AliasUsage = ot.AliasUsage;
    WFRowId = ot.WFRowId;
    LSBits = ot.LSBits;
    return *this;
}

bool GXCellRecord::
operator==(const GXCellRecord &ot) const
{
    return ((WFTAliasGroup == ot.WFTAliasGroup) && (AliasUsage == ot.AliasUsage) && (WFRowId == ot.WFRowId) && (LSBits == ot.LSBits)) ? true : false;
}

bool GXCellRecord::
operator!=(const GXCellRecord &ot) const
{
    return ((*this) == ot) ? false : true;
}

bool GXCellRecord::
PatUsageCompatible(const GXCellRecord &ot) const
{
	// We do not want to compress KAP usage together with non - KAP
    if ((LSBits & WA_KAP) && (ot.LSBits & WA_KAP))
        return true;
    else if ((LSBits & WA_KAP) || (ot.LSBits & WA_KAP))
        return false;
    return true;
}

void GXCellRecord::
Zap()
{
    WFTAliasGroup = -1;
    AliasUsage = 0;
    WFRowId = -1;
    LSBits = 0;
}

bool GXCellRecord::
Valid() const
{
    return (AliasUsage == 0) ? false : true;
}

// ***************************************************************************** 
// WaveformData class

const char *GX::GetWFFormatName(WFFormats fmt)
{
    switch(fmt) {
    case WFNormal:       return "WFNormal";
    case WFClock:        return "WFClock";
    case WFClockRZ:      return "WFClockRZ";
    case WFClockRO:      return "WFClockRO";
    case WFClockNRZ:     return "WFClockNRZ";
    case WFClockRTC:     return "WFClockRTC";
    case WFClockCLK:     return "WFClockCLK";
    case WFClockCLKC:    return "WFClockCLKC";
    case NoWFFormat:
    default:             return "NoWFFormat";
    }
}

const char *GX::GetMarkerName(GX_Marker mk)
{
    switch(mk) {
    case DRV:         return "DRV";
    case IOE:         return "IOE";
    case STB:         return "STB";
    case IOE_DRV:     return "DRI";
    case NoMarker:
    default:          return "NMK";
    }
}

const char *GX::GetMarkerUserName(GX_Marker mk, bool in_clock_mode)
{
    switch(mk) {
    case DRV:         return in_clock_mode ? "Drive Complement" : "Drive Data";
    case IOE:         return in_clock_mode ? "Drive Data" : "Drive Enable";
    case STB:         return "Compare Data";
    case IOE_DRV:     return "Drive Data";
    case NoMarker:
    default:          return "NMK";
    }
}

const char *GX::GetPowerModeName(GX_PowerModes power_mode)
{
    switch(power_mode) {
        case HighSpeed:		return "HISPEED";
        case HighVoltage:	return "HIVOLTAGE";
        case FastEdge:		return "FASTEDGE";
        default:		return "NOPWRMODE";
    }
}

const char *GX::GetSlewRateName(GX_SlewRates slew_rate)
{
    switch(slew_rate) {
        case SlewRateMax:	return "MAX";
        case SlewRateMin:	return "MIN";
        default:		return "NOSLEWRATE";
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
SetEvents(const UTL_StateType *events, GX_Marker *markers, int num_events, int ls_bits)
{
    Markers.clear();
    AddEvents(events, num_events);
    Markers.resize(num_events + 1, NoMarker);		// fluffed up for entry state
    for (int ii = 0; ii < num_events; ii++)
        Markers[ii + 1] = markers[ii];
    LSBits = ls_bits;
    return true;
}


GX_Marker WaveformData::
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
GetHardwareType()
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

std::set<int> WFCompilerManager::
GetHardwareTypeSet()
{
    std::set<int> hwtypes;
    for (int ii = 0; ii < hardwareTypes.size(); ii++)
        hwtypes.insert(hardwareTypes[ii]);
    return hwtypes;
}

static int gx_PowerModeFieldId = 1;
static int gx_SlewRateFieldId = 2;

// Returns the Field Id for the PowerMode Instrument selection (used with UTLPinModeInfoSupport::GetInstrumentRow()).
int WFCompilerManager::
GetPowerModeFieldId()
{
    return gx_PowerModeFieldId;
}

// Returns the Field Id for the PowerMode Instrument selection (used with UTLPinModeInfoSupport::GetInstrumentRow()).
int WFCompilerManager::
GetSlewRateFieldId()
{
    return gx_SlewRateFieldId;
}

// Reports any Instrument modes to the system software. Currently on PowerMode is reported.
void WFCompilerManager::
ReportInstrumentModes(const std::vector<int> &hwtypes)
{
    static bool InstrModesReported = false;
    if (InstrModesReported)
        return;
    int ii;
    hardwareTypes.clear();
    for (ii = 0; ii < hwtypes.size(); ii++)
        if (hwtypes[ii] >= 0)
            hardwareTypes.push_back(hwtypes[ii]);
	// Report PowerMode control
    std::string pmtooltip = "GX1x selectable power tradeoff";
    std::vector<std::string> pmvals(NumPowerModes);
    for (ii = 0; ii < NumPowerModes; ii++)
        pmvals[ii] = GetPowerModeName(GX_PowerModes(ii));
    std::vector<std::string> pmvaltooltips(NumPowerModes);
    pmvaltooltips[HighSpeed] = "High Speed Mode (default) provides a maximum voltage swing of 0V to 3V with a typical slew rate of 2V/1.8ns.";
    pmvaltooltips[HighVoltage] = "High Voltage Mode provides a maximum voltage swing of -1V to 5.7V with a typical programmable slew rate of Max=5V/3ns and Min=5V/8ns.";
    pmvaltooltips[FastEdge] = "Fast Edge Mode provides a maximum voltage swing of 0V to 2.6V with a typical slew rate of 2V/1.5ns.";
    UTLInstrumentModes::AddInstrumentMode("GX1", GetHardwareTypeSet(), "PWRMODE", gx_PowerModeFieldId, pmtooltip, "HISPEED", pmvals, pmvaltooltips);
	// Report Slew control
    std::string sltooltip = "GX1x selectable slew rate control";
    std::vector<std::string> slvals(NumSlewRates);
    for (ii = 0; ii < NumSlewRates; ii++)
        slvals[ii] = GetSlewRateName(GX_SlewRates(ii));
    std::vector<std::string> slvaltooltips(NumSlewRates);
    slvaltooltips[SlewRateMax] = "Maximum slew rate (default) for maximum throughput."; 
    slvaltooltips[SlewRateMin] = "Minimum slew rate to minimize overshoot (invalid in HIGH_SPEED and FAST_EDGE PowerMode).";
    UTLInstrumentModes::AddInstrumentMode("GX1", GetHardwareTypeSet(), "SLEWRATE", gx_SlewRateFieldId, sltooltip, "MAX", slvals, slvaltooltips);
    InstrModesReported = true;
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
        GX_Marker Markers[4];
        int LSBits;
};

static int LSWFNormal = 1 << WFNormal;
static int LSWFClock = 1 << WFClock;
static int LSWFClockRZ = (LSWFClock | (1 << WFClockRZ));
static int LSWFClockRO = (LSWFClock | (1 << WFClockRO));
static int LSWFClockNRZ = (LSWFClock | (1 << WFClockNRZ));
static int LSWFClockRTC = (LSWFClock | (1 << WFClockRTC));
static int LSWFClockCLK = (LSWFClock | (1 << WFClockCLK));
static int LSWFClockCLKC = (LSWFClock | (1 << WFClockCLKC));
static int LSWFAll = (LSWFNormal | LSWFClock);
static int LSNumBits = NoWFFormat;

static WFDef DrEvents[] = {
	// IONone - no I/O events
{ 0, { UTL_NO_STATE }, { NoMarker }, LSWFNormal },			// Nothing
{ 1, { UTL_DR_SET_L }, { DRV }, LSWFNormal },				// Low
{ 1, { UTL_DR_SET_H }, { DRV }, LSWFNormal },				// High
{ 1, { UTL_DR_SET_D }, { DRV }, LSWFNormal },				// NRZ Data
{ 1, { UTL_DR_SET_D }, { IOE }, LSWFClockNRZ },				// CLK NRZ Data
{ 2, { UTL_DR_SET_D, UTL_DR_SET_L }, { IOE, DRV }, LSWFClockRZ },	// CLK RZ Data
{ 2, { UTL_DR_SET_D, UTL_DR_SET_H }, { IOE, DRV }, LSWFClockRO },	// CLK RO Data
{ 2, { UTL_DR_SET_D, UTL_DR_SET_DNOT }, { IOE, DRV }, LSWFClockRTC },	// CLK RTC Data
{ 2, { UTL_DR_SET_H, UTL_DR_SET_L }, { IOE, DRV }, LSWFClockCLK },	// CLK
{ 2, { UTL_DR_SET_L, UTL_DR_SET_H }, { IOE, DRV }, LSWFClockCLKC },	// CLKC
	// IOBidirect events
{ 1, { UTL_DR_P }, { IOE }, LSWFAll },					// Driver On
{ 2, { UTL_DR_P, UTL_DR_SET_L }, { IOE, DRV }, LSWFNormal },		// Low
{ 2, { UTL_DR_P, UTL_DR_SET_H }, { IOE, DRV }, LSWFNormal },		// High
{ 2, { UTL_DR_P, UTL_DR_SET_D }, { IOE, DRV }, LSWFNormal },		// NRZ Data
{ 2, { UTL_DR_P, UTL_DR_SET_D }, { IOE, IOE }, LSWFClockNRZ },		// CLK NRZ Data
{ 3, { UTL_DR_P, UTL_DR_SET_D, UTL_DR_SET_L }, { IOE, IOE, DRV }, LSWFClockRZ },	// CLK RZ Data
{ 3, { UTL_DR_P, UTL_DR_SET_D, UTL_DR_SET_H }, { IOE, IOE, DRV }, LSWFClockRO },	// CLK RO Data
{ 3, { UTL_DR_P, UTL_DR_SET_D, UTL_DR_SET_DNOT }, { IOE, IOE, DRV }, LSWFClockRTC },	// CLK RTC Data
{ 3, { UTL_DR_P, UTL_DR_SET_H, UTL_DR_SET_L }, { IOE, IOE, DRV }, LSWFClockCLK },	// CLK
{ 3, { UTL_DR_P, UTL_DR_SET_L, UTL_DR_SET_H }, { IOE, IOE, DRV }, LSWFClockCLKC },	// CLKC
{ 1, { UTL_DR_L }, { IOE_DRV }, LSWFNormal },		// Low
{ 1, { UTL_DR_H }, { IOE_DRV }, LSWFNormal },		// High
{ 1, { UTL_DR_D }, { IOE_DRV }, LSWFNormal },		// NRZ Data
{ 1, { UTL_DR_D }, { IOE }, LSWFClockNRZ },		// CLK NRZ Data
{ 2, { UTL_DR_D, UTL_DR_SET_L }, { IOE, DRV }, LSWFClockRZ },	// CLK RZ Data
{ 2, { UTL_DR_D, UTL_DR_SET_H }, { IOE, DRV }, LSWFClockRO },	// CLK RO Data
{ 2, { UTL_DR_D, UTL_DR_SET_DNOT }, { IOE, DRV }, LSWFClockRTC },	// CLK RTC Data
{ 2, { UTL_DR_H, UTL_DR_SET_L }, { IOE, DRV }, LSWFClockCLK },	// CLK
{ 2, { UTL_DR_L, UTL_DR_SET_H }, { IOE, DRV }, LSWFClockCLKC },	// CLKC
};

static WFDef CpEvents[] = {
	// IONone - no I/O events
{ 0, { UTL_NO_STATE }, { NoMarker }, LSWFAll }, 			// Nothing
{ 1, { UTL_CP_D }, { STB }, LSWFAll },					// Edge
{ 1, { UTL_CP_F }, { STB }, LSWFAll },					// EdgeFloat
{ 1, { UTL_CP_FNOT }, { STB }, LSWFAll },				// EdgeValid
	// IOBidirect events
{ 1, { UTL_DR_OFF }, { IOE }, LSWFAll },				// Driver Off
{ 2, { UTL_DR_OFF, UTL_CP_D }, { IOE, STB }, LSWFAll }, 		// Edge
{ 2, { UTL_DR_OFF, UTL_CP_F }, { IOE, STB }, LSWFAll }, 		// EdgeFloat
{ 2, { UTL_DR_OFF, UTL_CP_FNOT }, { IOE, STB }, LSWFAll }, 		// EdgeValid
                // IOInput and IOOutput events are not supported due to single IO edge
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
        TransTables()[UTL_DriveWFType] -> SubmitToUnison(hardwareTypes[0], GX_TypeName);
        TransTables()[UTL_CompareWFType] = new UTL_WaveformLib(UTL_CompareWFType);
        for (ii = 0; ii < (sizeof(CpEvents) / sizeof(CpEvents[0])); ii++) {
            WaveformData *wf = new WaveformData();
            if (wf -> SetEvents(CpEvents[ii].Events, CpEvents[ii].Markers, CpEvents[ii].NEvents, CpEvents[ii].LSBits))
                TransTables()[UTL_CompareWFType] -> AddWaveform(*wf);
        }
        TransTables()[UTL_CompareWFType] -> SubmitToUnison(hardwareTypes[0], GX_TypeName);
        return true;
    }
    return false;
}
 
// Access to TranslationTables 
const UTL_WaveformLib *WFCompilerManager::
GetTranslationTable(bool is_compare)
{
    if (TransTables().size() > 0)
        return (is_compare) ? TransTables()[UTL_CompareWFType] : TransTables()[UTL_DriveWFType];
    return NULL;
}

static std::string gx_FormatEventString(const char *events)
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
    fprintf(file, "%sStart of GX WFCompilerManager::DebugDump()\n", GetIndent(indent));
    fprintf(file, "%sActiveWFCompiler = %s\n", GetIndent(indent+1), (ActiveWFCompiler != NULL) ? (const char *)(ActiveWFCompiler->GetParentName()) : "NULL");
    std::ostringstream ostr;
    ostr << GetIndent(indent+1) << "EnableMask = " << EnableMask << std::endl;
    ostr << GetIndent(indent+1) << "SynchedSites = " << SynchedSites << std::endl;
    fprintf(file, "%s", ostr.str().c_str());
    fprintf(file, "%sEnd of GX WFCompilerManager::DebugDump()\n", GetIndent(indent));
}

	// Debug Dump of Translation Table
void WFCompilerManager::
DumpTranslationTable(bool is_compare, FILE *fp, int indent)
{
    if (TransTables().size() > 1) {
        const UTL_WaveformLib *lib = (is_compare) ? TransTables()[UTL_CompareWFType] : TransTables()[UTL_DriveWFType];
        if (lib != NULL) {
            int num_unique = lib -> GetNumWaveforms();
            fprintf(fp, "%s GX TranslationTable for %s has %d unique waveforms\n", GetIndent(indent), is_compare ? "Compare" : "Drive", num_unique);
            for (int ii = 0; ii < num_unique; ii++) {
                const UTL_UniqueWaveform &uwf = (*lib)[ii];
                int num_wf = uwf.GetNumWaveforms();
                fprintf(fp, "\n%s    Waveform %d has %d waveforms:  %s\n", GetIndent(indent), ii, num_wf, gx_FormatEventString(uwf.GetEventString()).c_str());
                for (int zz = 0; zz < num_wf; zz++) {
                    const GX::WaveformData &wf = static_cast<const GX::WaveformData &>(uwf[zz]);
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
        section = 0;				// can be -1 on non concurrent configs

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
    using namespace LTXC::PHX_GX1::SEG1::STG; // for PSR_MODE_STB
    using namespace LTXC::PHX_GX1::SEG1::PE;  // for TGFMT

    static unsigned int TG_PEFMT_HOLD_SET_bits   = TG_PEFMT_HOLD_WE | TG_PEFMT_HOLD;
    static unsigned int TG_PEFMT_HOLD_RESET_bits = TG_PEFMT_HOLD_WE;
    static unsigned int PSR_MODE_STB_DisableFail_bits = (PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
    static unsigned int PSR_MODE_STB_EnableFail_bits  = (PSR_MODE_STB_MASK_WE);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    const LTXC::Cosmos::BitMask ActiveSites = hwc.getSites();
    if ((SynchedSites != ActiveSites) && (ActiveWFCompiler != NULL)) {
        unsigned int id = ActiveWFCompiler->GetID();
        Core::Register &reg(hwc.getRegister());
        LTXC::Cosmos::BitMask AddSites = ActiveSites - SynchedSites;
        LTXC::Cosmos::BitMask DelSites = SynchedSites - ActiveSites;

        LTXC::Core::SiteHelper siteHelper;
        LTXC::Core::Resource wfcActivePins(ActiveWFCompiler->GetWFCResource());
         if (DelSites.any()) {
             siteHelper.changeSites(DelSites);
             // Process the deleted site resources, iters will only operate on select site Rsrcs.
             for (Core::SegmentRsrcIter segItr(wfcActivePins); !segItr.atEnd(); ++segItr) {
                 reg.setResource(*segItr);
                 reg.write(TG_PEFMT, TG_PEFMT_HOLD_SET_bits);
                 reg.write(PSR_MODE_STB, PSR_MODE_STB_DisableFail_bits);
             }
         } // if (DelSites.any())
        if (AddSites.any()) {
            siteHelper.changeSites(AddSites);
            // Process the added site resources, iters will only operate on select site Rsrcs.
            for (Core::SegmentRsrcIter segItr(wfcActivePins); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(TG_PEFMT, TG_PEFMT_HOLD_RESET_bits);
            }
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

static bool gx_is_rev_C(int pin)
{
    static set<int> slots;
    utl_IPinML ipins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pin));
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    int npins = ipins.GetNumPins();
    for (int pi = 0; pi < npins; pi++)
        for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1)
            slots.insert(ipins.GetFilteredPinRec(*s1, pi).GetBoardSlot());
    bool ret = true;
    bool val = false;
    for (auto it1 = slots.begin(); it1 != slots.end(); ++it1) {
        if (GX::GXDigitalSupport::IsSpearRevABorC(*it1) == false)
            ret = false;
        val = true;
    }
    return val ? ret : false;
}

// ***************************************************************************** 
// WFCompiler class

WFCompiler::
WFCompiler(unsigned int id) : ID(id), WFCompId(-1), TransactionCount(0), Slices(), ValidPins(), BoardSlice(), PMCache(), PMRes(), ClockUsage(), ClockSource(),
                              UniqueSlotUsage(), LJCSameExprId(), LJCExprId(), LJCMCLHandle(-1), LJCDirty(true), IsHWMS(false), PMRows(), PMRowByPgid(), WFCResource(),
                              ChHash1(0), ChHash2(0), IsMSPG(false), MSPGInfo(), MSPGSiteGroups(), ClockZeroRes(), ClockOneRes(), NonPatternRes()
{
    ResAllocator *RA = GetResouceAllocator();
    if (RA != NULL)
        WFCompId = RA -> SubmitWFCompiler(*this);
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid())
        LJCMCLHandle = wfcomp.AllocateMclHandle();
}

WFCompiler::
~WFCompiler()
{
    ClearLJCs();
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
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::WFC_Execute);
    try {
        if ((Slices.empty()) && (event != UTL_WFC_RESOLVE_EVENT))
            return true;
        switch(event) {
        case UTL_WFC_RESOLVE_EVENT:      return !data1 ? true : Resolve(); // data1 in this case is the dirty bit
        case UTL_WFC_COMPILE_EVENT:      return Compile(); 
        case UTL_WFC_EXECUTE_EVENT:      return Execute();
        case UTL_WFC_CARRY_EVENT:        return true;		// Presently we do not do anything on a Carry event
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
    SitesContext site_cxt(LOADED_SITES_TYPE);		// will cause LoadedSites to be enforced for the duration of this scope
    bool status = SetupWFCompiler();
    if ((status) && (Slices.size() > 0)) {
        if (ResolvePinModes() == false)
            status = false;
        ClockZeroRes = ClockOneRes = Core::ResourceManager::Reference().getNullResource();
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> Resolve() == false))
                status = false;
    	// Resolve Low Jitter Clocks (LJC)
        if (ResolveLJCs() == false)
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
    SitesContext site_cxt(LOADED_SITES_TYPE);		// will cause LoadedSites to be enforced for the duration of this scope
    bool status = false, didLJMCL = false;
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
	        if (!didLJMCL) {
                    if (ProcessLJCMCL() == false)
                        status = false;
	            didLJMCL = true;
                }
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

   ~PinmodeLoad(); 				// Only deletable by base class destroy method
    PinmodeLoad(const PinmodeLoad&);		// Disable
    PinmodeLoad &operator=(const PinmodeLoad&);	// Disable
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
    using namespace LTXC::PHX_GX1::SEG1::STG; // for PSR_MODE_STB, TG_FMT
    using namespace LTXC::PHX_GX1::SEG1::PE; // for TGFMT
    bool status = true;
	// Hold all channels and then have the PinModes re-enable the pins through ActiveSites.
	// This is the most efficient method for setting up everything  to HOLD short of multi-threading
	// to each segment.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Reset the mask before updating with PinModes execution below
    WFCompilerManager::instance()->ResetEnableMask();

	// Execute PinModes
    static unsigned int DrvWE1 = (TG_PEFMT_FIOE_WE | TG_PEFMT_FDAT_WE | TG_PEFMT_HOLD_WE);
    static unsigned int CmpWE1 = (TG_MODE_STB_FRCPTR_WE | TG_MODE_STB_DDS_STB_WE | TG_MODE_STB_STB_SEL_WE | TG_MODE_STB_PRE_WE);
    static unsigned int ClkT0  = (TG_MODE_DRV_DRIVER_MODE_WE | TG_MODE_DRV_LJCDIV_WE | (6 << TG_MODE_DRV_LJCDIV_OFFSET));
    static unsigned int ClkLJC = (TG_MODE_DRV_DRIVER_MODE_WE | (1 << TG_MODE_DRV_DRIVER_MODE_OFFSET));
    static unsigned int LoadWE1 = (TG_MODE_DRV_TERM_RLOAD_WE | TG_MODE_DRV_TERM_VTT_WE);
    static unsigned int PowerHS = (DRVR_MODE_SLEW_WE| (1 << DRVR_MODE_SLEW_OFFSET) | DRVR_MODE_LEV_WE | (1 << DRVR_MODE_LEV_OFFSET));		// HS
    static unsigned int PowerHV = (DRVR_MODE_SLEW_WE| (1 << DRVR_MODE_SLEW_OFFSET) | DRVR_MODE_LEV_WE | (0 << DRVR_MODE_LEV_OFFSET));		// HV
    static unsigned int PowerHVS = (DRVR_MODE_SLEW_WE| (0 << DRVR_MODE_SLEW_OFFSET) | DRVR_MODE_LEV_WE | (0 << DRVR_MODE_LEV_OFFSET));		// HV Slew
    static unsigned int PowerFE = (DRVR_MODE_SLEW_WE| (1 << DRVR_MODE_SLEW_OFFSET) | DRVR_MODE_LEV_WE | (3 << DRVR_MODE_LEV_OFFSET));           // FE/SS
    GXModesCache *mcache = GXModesCache::instance();
    for (int ii = 0; ii < PMRes.size(); ii++) {
        if (PMRes[ii].any()) {
            switch(ii) {
                case PM_DrvPat: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_PEFMT, DrvWE1);
                        }
                    }
                    break;
                case PM_DrvLow: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_PEFMT, DrvWE1 | (2 << TG_PEFMT_FDAT_OFFSET) | (3 << TG_PEFMT_FIOE_OFFSET));
                        }
                    }
                    break;
                case PM_DrvHigh: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_PEFMT, DrvWE1 | (3 << TG_PEFMT_FDAT_OFFSET) | (3 << TG_PEFMT_FIOE_OFFSET));
                        }
                    }
                    break;
                case PM_DrvOff: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_PEFMT, DrvWE1 | (2 << TG_PEFMT_FIOE_OFFSET));
                        }
                    }
                    break;
                case PM_DrvOn: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_PEFMT, DrvWE1 | (3 << TG_PEFMT_FIOE_OFFSET));
                        }
                    }
                    break;
                case PM_CmpPat: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_STB, CmpWE1);
                            reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE);
                        }
                        WFCompilerManager::instance() -> UpdateSetCompareMode(PMRes[ii], true);
                    }
                    break;
                case PM_CmpOff: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_STB, CmpWE1);
                            reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
                        }
                    }
                    break;
                case PM_LdOff: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_DRV, LoadWE1);
                        }
                    }
                    break;
                case PM_LdVtt: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_DRV, LoadWE1 | (1 << TG_MODE_DRV_TERM_VTT_OFFSET));
                        }
                    }
                    break;
                case PM_LdRLoad: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_DRV, LoadWE1 | (1 << TG_MODE_DRV_TERM_RLOAD_OFFSET));
                        }
                    }
                    break;
                case PM_PwrHS: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(DRVR_MODE, PowerHS);
                        }
                        if (mcache != NULL)
                            mcache -> setPowerMode(PMRes[ii], HighSpeed);
                    }
                    break;
                case PM_PwrHV: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(DRVR_MODE, PowerHV);
                        }
                        if (mcache != NULL)
                            mcache -> setPowerMode(PMRes[ii], HighVoltage);
                    }
                    break;
                case PM_PwrHVSlew: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(DRVR_MODE, PowerHVS);
                        }
                        if (mcache != NULL)
                            mcache -> setPowerMode(PMRes[ii], HighVoltage);
                    }
                    break;
                case PM_ClkT0: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_DRV, ClkT0);
                        }
                    }
                    break;
                case PM_ClkLJC: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(TG_MODE_DRV, ClkLJC);
                        }
                    }
                    break;
                case PM_PwrFE: {
                        for (Core::SegmentRsrcIter segItr(PMRes[ii]); !segItr.atEnd(); ++segItr) {
                            reg.setResource(*segItr);
                            reg.write(DRVR_MODE, PowerFE);
                        }
                        if (mcache != NULL)
                            mcache -> setPowerMode(PMRes[ii], FastEdge);
                    }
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
        using namespace LTXC::PHX_GX1::SEG1::STG; 
        using namespace LTXC::PHX_GX1::SEG1::PE; 
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        UTLWFCompilerSupport wfcomp(ID);
        static unsigned int TG_PEFMT_HOLD_bits = TG_PEFMT_HOLD_WE | TG_PEFMT_HOLD;
        static unsigned int PSRMODE_MASK = PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK;
        UTL::PinML pins = wfcomp.GetPins();
        if (pins.GetNumPins() > 0) {
            SitesContext site_cxt(LOADED_SITES_TYPE);		// will cause LoadedSites to be enforced for the duration of this scope
            const Core::Resource &all_res = ResAllocatorManager::GetSegmentResources();
            for (Core::SegmentRsrcIter segItr(all_res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(TG_PEFMT, TG_PEFMT_HOLD_bits);
                reg.write(PSR_MODE_STB, PSRMODE_MASK);
                reg.write(TG_MODE_DRV, TG_MODE_DRV_CLKMODE_WE);		// reset clock mode on all pins
            }
        }
        ExecutePinModes();
        for (int ii = 0; ii < MSPGInfo.size(); ii++) {
            if (MSPGInfo[ii].second.any()) {
                for (Core::SegmentRsrcIter segItr(MSPGInfo[ii].second); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(MSP_CHN_CFG, MSPGInfo[ii].first);
                }
            }
        }
        if (NonPatternRes.any()) {		// Insure PinMode only pins don't have retrigger issues
            for (Core::SegmentRsrcIter segItr(NonPatternRes); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(TG_MASK, TG_MASK_MSKSTB | TG_MASK_MSKIOE | TG_MASK_MSKDRV);
            }
        }
        // Execute all the Slices
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if ((Slices[slice_index] != NULL) && (Slices[slice_index] -> Execute() == false))
                status = false;
	// The following issue was found in the initial deliveries of the RevD SPEAR. Something in the Execution
	// of the PinModes and something in the execution of the Slice objects causes the driver to be disabled
	// on the some of the clock pins. Any pin that has this problem shows it consistently under these conditions.
	// At this point we have not debugged this to a register level and the current belief is that the new die
	// with the fixed manufacturing issue may not show the issue. So we may want to remove this code in the
	// future. The issue showed in the Microchip applications.
        Core::Resource clock_res(ClockZeroRes);
        clock_res += ClockOneRes;
        if (clock_res.any()) {
            for (Core::SegmentRsrcIter segItr(clock_res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(TG_PEFMT, TG_PEFMT_SIOE_WE | (1 << TG_PEFMT_SIOE_OFFSET));	// set on
            }
        }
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
    using namespace LTXC::PHX_GX1::SEG1::STG; // for TG_MODE_STB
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
                reg.write(PSR_MODE_STB, PSR_MODE_STB_DisableFail_bits);	// Disable these pins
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
                reg.write(PSR_MODE_STB, PSR_MODE_STB_EnableFail_bits);	// Enable these pins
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
                            int seg = rec.GetBoardChannel() >> 6;            // 64 channels per segment
                            if (slot_info[slot].size() < 3)
                                slot_info[slot].resize(3);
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
            for (int seg = 0; seg < 3; seg++) {
                if (slit -> second[seg].size() > 0) {
                    const std::pair<int, int> &sinfo = *(slit -> second[seg].begin());	// get first entry. There should only be 1
                    sites_used.insert(sinfo.second);
                    if (num++ > 0)
                        fprintf(stdout, ", ");
                    if (IsHWMS && (Slices.size() > 1)) {		// HWMS and MTD
                        fprintf(stdout, "Seg%d (%s, DataRatio %d, Site %d)", seg+1, (const char *)Slices[sinfo.first] -> GetDomainName(), Slices[sinfo.first] -> GetSlice().GetDataRatio(), sinfo.second);
                    }
                    else if (IsHWMS) {					// HWMS only
                        fprintf(stdout, "Seg%d (Site %d)", seg+1, sinfo.second);
                    }
                    else if (Slices.size() > 1) {			// MTD only
                        fprintf(stdout, "Seg%d (%s, DataRatio %d)", seg+1, (const char *)Slices[sinfo.first] -> GetDomainName(), Slices[sinfo.first] -> GetSlice().GetDataRatio());
                    }
                    else 						// Normal usage
                        fprintf(stdout, "Seg%d", seg+1);
                }
            }
            num = 0;
            for (std::set<int>::iterator si1 = sites_used.begin(); si1 != sites_used.end(); ++si1)
                if (site_usage[*si1].size() > 1)
                    num++;
            fprintf(stdout, " -------- %d Global Fail connections needed.\n", num);
        }
        if (UniqueSlotUsage.size() > 0) {
            fprintf(stdout, "\n%sLow Jitter Clock setup:\n", GetIndent(1));
            for (int ii = 0; ii < UniqueSlotUsage.size(); ii++)  {
                if ((UniqueSlotUsage[ii].second.size() > 0) && (ii < LJCExprId.size()) && (LJCExprId[ii].size() > 2) && (LJCExprId[ii][0] >= 0)) {
                    UTL::Expression ee = UTLExpressionSupport::GetExpression(LJCExprId[ii][0]);		// Overall expression
                    fprintf(stdout, "%sGroup %2d, Overall clock period %s, Slots:", GetIndent(2), ii, (const char *)ee.GetDisplayString());
                    std::set<int>::const_iterator it1;
                    for (it1 = UniqueSlotUsage[ii].second.begin(); it1 != UniqueSlotUsage[ii].second.end(); ++it1) 
                        if (it1 == UniqueSlotUsage[ii].second.begin())
                            fprintf(stdout, " %d", *it1);
                        else
                            fprintf(stdout, ", %d", *it1);
                    fprintf(stdout, "\n");
                    int offs = 1;
                    for (it1 = ClockSource[UniqueSlotUsage[ii].first].begin(); it1 != ClockSource[UniqueSlotUsage[ii].first].end(); ++it1) {
                        if ((offs < LJCExprId[ii].size()) && (LJCExprId[ii][offs + LJCRatioIndex] >= 0)) {
                            GXLJClockSource CS(*it1);
                            Expression ee2 = UTLExpressionSupport::GetExpression(LJCExprId[ii][offs + LJCRatioIndex]);
                            FloatM ratio_val = ee2.GetFloatValue();
                            if ((Slices.size() > 1) && (CS.FDs.SliceIndex < Slices.size()) && (Slices[CS.FDs.SliceIndex] != NULL)) {
                                if (ratio_val.GetDataConfig() == SV_SCALAR_S)
                                    fprintf(stdout, "%sC%d_ASync clock for Domain %s, DataRatio %d: Ratio %d\n", GetIndent(3), CS.FDs.ClockNum, 
                                        (const char *)Slices[CS.FDs.SliceIndex] -> GetDomainName(), Slices[CS.FDs.SliceIndex] -> Slice.GetDataRatio(), static_cast<int>(ratio_val.GetScalarValue() + 0.5));
                                else
                                    fprintf(stdout, "%sC%d_ASync clock for Domain %s, DataRatio %d: Ratio %s\n", GetIndent(3), CS.FDs.ClockNum, 
                                        (const char *)Slices[CS.FDs.SliceIndex] -> GetDomainName(), Slices[CS.FDs.SliceIndex] -> Slice.GetDataRatio(), (const char *)ratio_val.GetText());
                            }
                            else {
                                if (ratio_val.GetDataConfig() == SV_SCALAR_S)
                                    fprintf(stdout, "%sC%d_ASync clock: Ratio %d\n", GetIndent(3), CS.FDs.ClockNum, static_cast<int>(ratio_val.GetScalarValue() + 0.5));
                                else
                                    fprintf(stdout, "%sC%d_ASync clock: Ratio %s\n", GetIndent(3), CS.FDs.ClockNum, (const char *)ratio_val.GetText());
                            }
                        }
                        offs += 2;
                    }
                }
                fprintf(stdout, "\n");
            }
        }
        if (status == false) {
            UTLWFCompilerSupport wfcomp(ID);
            wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
        }
    }
    return status;
}

const double GX1_DriveMinPulseWidthHS = 3.5e-9;		// High Speed mode
const double GX1_DriveMinPulseWidthHV = 5.0e-9;		// High Voltage mode
const double GX1_DriveMinPulseWidthHVS = 10.0e-9;	// High Voltage Slew mode
const double GX1_DriveMinPulseWidthFE = 2.5e-9;         // Fast Edge mode

// Task under Timing Validate event 
bool WFCompiler::
TimingValidate(int indent, bool show_header) const
{
    bool status = true;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid() && (ValidPins.size() > 0)) {
        if (show_header) {
            fprintf(stdout, "%sGX1x Digital: MasterClock %12.9LfMHz, LSB %12.9Lfps\n", GetIndent(indent), UTLTestProgSupport::GetActiveMasterClock() / 1e6, ResAllocatorManager::GetMarkerLSB() * 1e12);
            fprintf(stdout, "%s%-30s : Greater than or equal to %12.9Lfns\n", GetIndent(indent+1), "Marker Retrigger",ResAllocatorManager::GetMinPeriod() * 1e9);
            fprintf(stdout, "%s%-30s : Greater than or equal to %12.9fns (HISPEED Mode, MAX SlewRate)\n", GetIndent(indent+1), "Drive Minimum Pulse Width", GX1_DriveMinPulseWidthHS * 1e9);
            fprintf(stdout, "%s%-30s : Greater than or equal to %12.9fns (HIVOLTAGE Mode, MAX SlewRate)\n", GetIndent(indent+1), "Drive Minimum Pulse Width", GX1_DriveMinPulseWidthHV * 1e9);
            fprintf(stdout, "%s%-30s : Greater than or equal to %12.9fns (HIVOLTAGE Mode, MIN SlewRate)\n", GetIndent(indent+1), "Drive Minimum Pulse Width", GX1_DriveMinPulseWidthHVS * 1e9);
            fprintf(stdout, "%s%-30s : Greater than or equal to %12.9fns (FASTEDGE Mode, MAX SlewRate)\n", GetIndent(indent+1), "Drive Minimum Pulse Width", GX1_DriveMinPulseWidthFE * 1e9);
            fprintf(stdout, "%s%-30s : Clock mode driver off cycle must be followed by drive on cycle before clock data is valid\n", GetIndent(indent+1), "Clock Mode IO Transition");
            fprintf(stdout, "%s%-30s : Clock mode RZ Data 0 cycle must be preceded by a low driver state\n", GetIndent(indent+1), "Clock Mode RZ Transition");
            fprintf(stdout, "%s%-30s : Clock mode RO Data 1 cycle must be preceded by a high driver state\n", GetIndent(indent+1), "Clock Mode RO Transition");
	    fprintf(stdout, "%s%-30s : Undefined Pin-Driver IO\n", GetIndent(indent+1), "IO Control");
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
    for (int sl = 0; sl < ClockUsage.size(); sl++) {
        for (int ii = 0; ii < ClockUsage[sl].size(); ii++) {
            if (ClockUsage[sl][ii].size() > 0) {
                fprintf(file, "%sSliceIndex %2d, LJC C%d Board Slots : ", GetIndent(indent+1), sl, ii);
                bool first = true;
                for (std::set<int>::const_iterator it1 = ClockUsage[sl][ii].begin(); it1 != ClockUsage[sl][ii].end(); ++it1) {
                    if (first)
                        fprintf(file, "%d", *it1);
                    else
                        fprintf(file, ",%d", *it1);
                    first = false;
                }
                fprintf(file, "\n");
            }
        }
    }
    for (ii = 0; ii < ClockSource.size(); ii++) {
        if (ClockSource[ii].size() > 0) {
            for (std::set<int>::const_iterator it1 = ClockSource[ii].begin(); it1 != ClockSource[ii].end(); ++it1) {
                GXLJClockSource CS(*it1);
                if (CS.Valid())
                    fprintf(file, "%sClock source for slot %3d : SliceIndex %2d, Clock number %d\n", GetIndent(indent+1), ii, CS.FDs.SliceIndex, CS.FDs.ClockNum);
            }
        }
    }
    for (ii = 0; ii < UniqueSlotUsage.size(); ii++) {
        if (UniqueSlotUsage[ii].second.size() > 0) {
            fprintf(file, "%sLJC Expressions for slots ", GetIndent(indent+1));
            bool first = true;
            for (std::set<int>::const_iterator it1 = UniqueSlotUsage[ii].second.begin(); it1 != UniqueSlotUsage[ii].second.end(); ++it1) {
                if (first)
                    fprintf(file, "%d", *it1);
                else
                    fprintf(file, ",%d", *it1);
                first = false;
            }
            fprintf(file, "\n");
            if (LJCExprId[ii][0] >= 0)
                fprintf(file, "%sOverall = %s\n", GetIndent(indent+2), (const char *)UTLExpressionSupport::GetExpression(LJCExprId[ii][0]).GetDisplayString());
            for (int zz = 1; zz < LJCExprId[ii].size(); zz++)
                if (LJCExprId[ii][zz] >= 0)
                    fprintf(file, "%s%6s[%d] = %s\n", GetIndent(indent+2), (zz & 1) ? "Pins" : "Ratio", (zz - 1) / LJCNumIndex, (const char *)UTLExpressionSupport::GetExpression(LJCExprId[ii][zz]).GetDisplayString());
        }
    }
    std::ostringstream ostr;
    ostr << WFCResource;
    fprintf(file, "%sWFCResource: %s\n", GetIndent(indent+2), ostr.str().c_str());
    fprintf(file, "%sMSPGInfo: size() = %zd\n", GetIndent(indent+2), MSPGInfo.size());
    for (auto it1 = MSPGInfo.begin(); it1 != MSPGInfo.end(); ++it1) {
        std::ostringstream ostr;
        ostr << (*it1).second;
        fprintf(file, "%sRes: %s, Value: 0x%08x\n", GetIndent(indent+3), ostr.str().c_str(), (*it1).first);
    }
    fprintf(file, "%sMSPGSiteGroups: size() = %zd\n", GetIndent(indent+2), MSPGSiteGroups.size());
    for (auto it1 = MSPGSiteGroups.begin(); it1 != MSPGSiteGroups.end(); ++it1) {
        fprintf(file, "%sMSPGSiteGroups[%2d]: size() = %zd [ ", GetIndent(indent+3), it1->first, it1->second.size());
        bool addComma = false;
        for (auto it2 = it1->second.begin(); it2 != it1->second.end(); ++it2) {
            if (addComma) fprintf(file, ", ");
            std::ostringstream ostr;
            ostr << (*it2);
            fprintf(file, "%s", ostr.str().c_str());
            addComma = true;
        }
        fprintf(file, " ]\n");
    }
    // Dump the LTSA Manager dump as part of WFCompiler (till it has its own path for DebugDump())
    ResAllocator *RA = GetResouceAllocator();
    if (RA != NULL) {
        RA->DebugDump(file, indent);
    }
}

const std::set<Core::Resource> &WFCompiler::
GetPerSiteMSPGGroups(int site) const
{
    auto it1 = MSPGSiteGroups.find(site);
    if (it1 != MSPGSiteGroups.end())
        return it1 -> second;
    static std::set<Core::Resource> NIL;
    return NIL;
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

int WFCompiler::
GetNumberLJCSetups() const
{
    return UniqueSlotUsage.size();
}

bool WFCompiler::
GetLJCSetup(int which, std::set<int> &slots, std::vector<int> &slice_index, std::vector<int> &clock_num, UTL::FloatM &overall, std::vector<UTL::PinML> &pins, std::vector<UTL::FloatM> &ratio) const
{
    slots.clear();
    slice_index.clear();
    clock_num.clear();
    overall = UTL_VOID;
    pins.clear();
    ratio.clear();
    if ((which >= 0) && (which < UniqueSlotUsage.size()) && (UniqueSlotUsage[which].second.size() > 0) && (which < LJCExprId.size()) && (LJCExprId[which].size() > 0)) {
        int mslot = UniqueSlotUsage[which].first;
        if ((mslot >= 0) && (mslot < ClockSource.size())) {
            bool status = false;
            slots = UniqueSlotUsage[which].second;
            int num_cs = ClockSource[mslot].size();
            slice_index.resize(num_cs, -1);
            clock_num.resize(num_cs, -1);
            pins.resize(num_cs, UTL_VOID);
            ratio.resize(num_cs, UTL_VOID);
            if (LJCExprId[which][0] >= 0)
                overall = UTLExpressionSupport::GetExpression(LJCExprId[which][0]).GetFloatValue();
            int index = 0;
            for (std::set<int>::const_iterator it1 = ClockSource[mslot].begin(); it1 != ClockSource[mslot].end(); ++it1) {
                GXLJClockSource CS(*it1);
                if (CS.Valid()) {
                    slice_index[index] = CS.FDs.SliceIndex;
                    clock_num[index] = CS.FDs.ClockNum;
                    int pin_index = (index * LJCNumIndex) + 1 + LJCPinIndex;
                    int ratio_index = (index * LJCNumIndex) + 1 + LJCRatioIndex;
                    if ((pin_index < LJCExprId[which].size()) && (LJCExprId[which][pin_index] >= 0))
                        pins[index] = UTLExpressionSupport::GetExpression(LJCExprId[which][pin_index]).GetPinValue();
                    if ((ratio_index < LJCExprId[which].size()) && (LJCExprId[which][ratio_index] >= 0))
                        ratio[index] = UTLExpressionSupport::GetExpression(LJCExprId[which][ratio_index]).GetFloatValue();
                    status = true;
                }
                index++;
            }
            return status;
        }
    }
    return false;
}

// Return a GX specific signature of the PinMode usage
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
        int num_gx_slices = 0;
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
                    num_gx_slices++;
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
        if (num_gx_slices == 0) return true;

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
            ClearLJCs();
        }

        // Reset the clock board usage before calling SetupWFCompiler on the Slices
        if (status && SetupLJClock(need_rebuild) == false)
            status = false;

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

#define SEGS_PER_BD 3
#define MAX_SLOTS 60
#define NUM_MSPG_PER_SEG 8
#define NUM_MSPG_PER_BD (NUM_MSPG_PER_SEG * SEGS_PER_BD)

static std::string gx_get_mspg_port_name(int pgid, const std::set<unsigned int> &mspg_pats)
{
    std::string ret("Empty");
    PinML pins = UTL_GetPinMLFromPgid(pgid);
    if (pins.Valid()) {
        for (auto it1 = mspg_pats.begin(); it1 != mspg_pats.end(); ++it1) {
            UTLSrcPatVarSupport spat(*it1);
            if (spat.Valid()) {
                int nmspg_pin_groups = spat.GetNumPinLists(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE);
                for (int ii = 0; ii < nmspg_pin_groups; ii++) {
                    if (pins == spat.GetPinListPins(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, ii)) {
                        ret = (const char *)spat.GetPinListName(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, ii);
                        ret += " from pattern ";
                        ret += spat.GetName();
                        return ret;
                    }
                }
            }
        }
        int npins = pins.GetNumPins();
        if (npins > 0) {
            ret = (const char *)pins[0].GetName();
            if (npins > 1) {
                ret += "..";
                ret += (const char *)pins[npins - 1].GetName();
            }
        } 
    }
    return ret;
}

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
        utl_HWAttr GX_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins();
        std::vector<int> pgids;
        int max_pgid = -1;
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        iPins.SetFilter(GX_hwtypes);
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
        int nsegs = MAX_SLOTS * SEGS_PER_BD;			// 60 slots times 3 segments per board
        std::vector<std::set<int> > segment_sites(nsegs);
        int total_sites = LoadedSites.GetLargestSite() + 1;
        std::vector<std::set<int> > site_segments(total_sites);
        std::vector<std::set<int> > slice_segments(Slices.size());
        std::vector<std::vector<std::set<int> > > slot_usage(Slices.size());
        std::vector<std::vector<int> > seg_slice_usage(Slices.size());
        std::map<int, std::vector<std::set<int> > > all_mspg_seg_usage;	// index by seg_index, contains set of sites per 8 channel group within segment
        std::map<int, std::set<int> > all_mspg_site_usage;			// indexed by site, contains seg_indexes used by this site
        std::map<int, std::vector<std::vector<int> > > all_mspg_sites;	
        for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
            seg_slice_usage[slice_index].resize(nsegs, 0);
            if (Slices[slice_index] == NULL) 
                continue;
            slot_usage[slice_index].resize(total_sites);
            int mask = (1 << slice_index);
            const UTLDigitalSlice &slice = Slices[slice_index] -> GetSlice();
            PinML SPins = wfcomp.GetPins(slice);
            utl_IPinML iSPins = UTL_GetInternalPinML(SPins);
            iSPins.SetFilter(GX_hwtypes);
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
                        int seg = chan >> 6;		// 64 channels per segment
                        int seg_index = (slot * SEGS_PER_BD) + seg;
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
                        if (all_mspg_seg_usage[seg_index].size() < NUM_MSPG_PER_SEG)
                            all_mspg_seg_usage[seg_index].resize(NUM_MSPG_PER_SEG);
                        if (all_mspg_sites[seg_index].size() < NUM_MSPG_PER_SEG)
                            all_mspg_sites[seg_index].resize(NUM_MSPG_PER_SEG);
                        int mspg = ((chan & 0x3F) / NUM_MSPG_PER_SEG) & (NUM_MSPG_PER_SEG - 1);
                        all_mspg_seg_usage[seg_index][mspg].insert(site);
                        all_mspg_sites[seg_index][mspg].push_back(site);
                        all_mspg_site_usage[site].insert(seg_index);
                    }
                }
            }
        }
        if ((chan_hash1 != ChHash1) || (chan_hash2 != ChHash2)) {
            need_rebuild = true;
            complete_rebuild = true;		// too many GX attributes are resource dependent such as LJC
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
			// Figure out if MSPG is being used and validate the pin usage for MSPG
            IsMSPG = false;
            std::set<unsigned int> mspg_pats;
            unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
            UTLPatternType gx_pattype(GX_PAT, digital_typeid, 1);
            int npats = digsetup.GetNumPatterns();
            for (ii = 0; ii < npats; ii++) {
                UTLPatternSupport pat = digsetup.GetPattern(ii);
                if (pat.Valid()) {
                    for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
                        if (Slices[slice_index] != NULL) {
                            UTLSrcPatVarSupport spat = pat.GetSourcePatternVar(Slices[slice_index] -> GetSlice());
                            if (spat.Valid() && (spat.GetPatternType().GetPatternContent() == UTL_USEQ_PAT)) {
                                IsMSPG = true;
                                mspg_pats.insert(spat.GetID());
                            }
                        }
                    }
                }
            }
            if (IsMSPG) {
			// Find all the USeq pin usage, consider each unique pin group as an mspg group
                std::set<int> mspg_pin_groups;
                for (auto su1 = mspg_pats.begin(); su1 != mspg_pats.end(); ++su1) {
                    UTLSrcPatVarSupport spat(*su1);
                    if (spat.Valid()) {
                        int nmspg_pin_groups = spat.GetNumPinLists(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE);
                        for (ii = 0; ii < nmspg_pin_groups; ii++) {
                            PinML spins = spat.GetPinListPins(UTLSrcPatVarSupport::UTL_PAT_SRC_USEQ_PIN_TYPE, ii);
                            int pgid = UTL_GetPgidFromPinML(spins);
                            bool found = false;
                            for (auto si1 = mspg_pin_groups.begin(); si1 != mspg_pin_groups.end(); ++si1) {
                                if (spins == UTL_GetPinMLFromPgid(*si1)) {
                                    found = true;
                                    break;
                                }
                            }
                            if (found == false) {
                                mspg_pin_groups.insert(pgid);
                            }
			}
                    }
                }

                std::map<int, std::map<int, std::set<int> > > mspg_group_usage;		// indexed by group pgid, contains map from site to MSPG number
                std::map<int, int> mspg_group_assignment;				// indexed by MSPG id (24 ids per slot), contains site and group pgid
			// Validate usage
			// Each single MSPG used must resolve to a single site
			// Each single MSPG must resolve to a single mspg_pin_group
			// Each mspg_pin_group must resolve to a single segment (mspg fail cannot span segment)
                for (auto si1 = mspg_pin_groups.begin(); si1 != mspg_pin_groups.end(); ++si1) {
                    PinML pins = UTL_GetPinMLFromPgid(*si1);
                    utl_IPinML ipins = UTL_GetInternalPinML(pins);
                    std::map<int, int> site_segs;
                    ipins.SetFilter(GX_hwtypes);
                    for (utl_IPinMLIter ip1 = ipins.Begin(); !ip1.End(); ++ip1) {
                        int slot = (*ip1).GetBoardSlot();
                        int chan = (*ip1).GetBoardChannel();
                        int site = (*ip1).GetSite();
                        int seg = (slot * SEGS_PER_BD) + (chan >> 6);
                        int mspgid = (slot * NUM_MSPG_PER_BD) + (chan / 8);
                        int mspg_group_id = *si1 | (site << 20);
                        mspg_group_usage[*si1][site].insert(mspgid);
                        auto mii1 = mspg_group_assignment.find(mspgid);
                        if (mii1 == mspg_group_assignment.end())
                            mspg_group_assignment[mspgid] = mspg_group_id;
                        else if (mii1 -> second != mspg_group_id) {		// Error condition, multiple groups going into same MSPG
                            int seg_mspg = (chan / 8) & 7;
                            char buff[8192];
                            int osite = (mii1 -> second >> 20) & 0xFFF;
                            if ((mii1 -> second & 0xFFFFF) == *si1) {			// cross site error
                                std::string port_name = gx_get_mspg_port_name(*si1, mspg_pats);
                                sprintf(buff, "PatternSetup %s: Slot %d, channels %d to %d resolves to multiple sites (site %d and %d)\nfor USeqPins %s. This is not supported.",
                                    (const char *)wfcomp.GetParentName(), slot, (chan & 0xFFFF8), (chan & 0xFFFF8) + 7, osite, site, port_name.c_str());
                            }
                            else {							// cross group error
                                std::string port_name1 = gx_get_mspg_port_name(mii1 -> second & 0xFFFFF, mspg_pats);
                                std::string port_name2 = gx_get_mspg_port_name(*si1, mspg_pats);
                                sprintf(buff, "PatternSetup %s: Slot %d, channels %d to %d resolves to multiple USeqPins clauses:\nSite %d %s and site %d %s.\nThis is not supported.",
                                   (const char *)wfcomp.GetParentName(), slot, (chan & 0xFFFF8), (chan & 0xFFFF8) + 7, osite, port_name1.c_str(), site, port_name2.c_str()); 
                            }
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                        if (site_segs.find(site) == site_segs.end())
                            site_segs[site] = seg;
                        else if (site_segs[site] != seg) {			// Error condition, multiple segments in a site for this mspg_group
                            char buff[8192];
                            std::string port_name = gx_get_mspg_port_name(*si1, mspg_pats);
                            sprintf(buff, "PatternSetup %s: USeqPins %s spans multiple segments for site %d:\nSlot %d, %d to %d and Slot %d, %d to %d.\nThis is not supported.",
                                (const char *)wfcomp.GetParentName(), port_name.c_str(), site, site_segs[site] / SEGS_PER_BD, (site_segs[site] % SEGS_PER_BD) * 64,
                                ((site_segs[site] % SEGS_PER_BD) * 64) + 63, slot, chan & 0xFFFC0, (chan & 0xFFFC0) + 63);
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
                std::map<int, std::vector<std::set<int> > >::iterator mit1;
                if (status) {
                         // insure that each 8-pin segment is resolved to a single site based on highest site usage
                    for (mit1 = all_mspg_seg_usage.begin(); mit1 != all_mspg_seg_usage.end(); ++mit1) {
                        for (ii = 0; ii < mit1 -> second.size(); ii++) {
                            int site = *(mit1 -> second[ii].begin());
                            if (mit1 -> second[ii].size() > 1) {       // Find the majority site usage
                                std::map<int, int> counts;
                                std::map<int, std::vector<std::vector<int> > >::iterator itx = all_mspg_sites.find(mit1 -> first);
                                if (itx != all_mspg_sites.end()) {
                                    for (int zz = 0; zz < itx -> second[ii].size(); zz++) {
                                        counts[itx -> second[ii][zz]]++;
                                    }
                                    int cnt = 0;
                                    for (auto ity = counts.begin(); ity != counts.end(); ++ity) {
                                        if (ity -> second > cnt) {
                                            site = ity -> first;
                                            cnt = ity -> second;
                                        }
                                    }
                                }
                                mit1 -> second[ii].clear();
                                mit1 -> second[ii].insert(site);                // correct it to only have master site
                            }
                        }
                    }
                    		// identify MSPGs that do not map to a port and add to the assignment data structure
                    for (mit1 = all_mspg_seg_usage.begin(); mit1 != all_mspg_seg_usage.end(); ++mit1) {
                        for (ii = 0; ii < mit1 -> second.size(); ii++) {
                            if (mit1 -> second[ii].size() > 0) {
                                int mspgid = (mit1 -> first * NUM_MSPG_PER_SEG) + ii;	// mit1 -> first contains slot * 3 + seg
                                int site = *(mit1 -> second[ii].begin());
                                if (mspg_group_assignment.find(mspgid) == mspg_group_assignment.end())
                                    mspg_group_assignment[mspgid] = (site << 20);	// use group id zero to identify non group pins
                            }
                        }
                    }
                    
                	// build up structure for programming hardware
                    using namespace LTXC::PHX_GX1::SEG1::STG;
                    MSPGInfo.clear();
                    MSPGSiteGroups.clear();
                    std::map<int, std::set<int> > sorted_assignments;	// indexed by seg, contains set of mspgids used
                    for (auto mii1 = mspg_group_assignment.begin(); mii1 != mspg_group_assignment.end(); ++mii1)
                        sorted_assignments[mii1 -> first / NUM_MSPG_PER_SEG].insert(mii1 -> second);
			// max_num_site will contain the maximum number of sites used on any segment which must be 8 or less. The index will serve
			// as the groupid 
                    std::map<int, std::set<int> >::iterator it2;
                    int max_num_sites = 0;
                    for (it2 = sorted_assignments.begin(); it2 != sorted_assignments.end(); ++it2)
                        if (it2 -> second.size() > max_num_sites)
                            max_num_sites = it2 -> second.size();
                    MSPGInfo.resize(max_num_sites + 1);			// one for disabling non-used MSPG channels

			// MSPGInfo contains enable and MSPID number for MSP_CHN_CFG and a Core::Resouce to program with that value
                    unsigned int wp_bits = MSP_CHN_CFG_MSPID_WE | MSP_CHN_CFG_CHN_WE;
                    MSPGInfo[0].first = wp_bits;
                    MSPGInfo[0].second = Core::ResourceManager::Reference().getNullResource();
                    for (ii = 1; ii < MSPGInfo.size(); ii++) {
				// Program groupid based on index minus 1 (first index of MSPGInfo is for disabled MSPGs)
                        MSPGInfo[ii].first = wp_bits | (1 << MSP_CHN_CFG_CHN_OFFSET) | MSP_CHN_CFG_CHN_WE | ((ii - 1) << MSP_CHN_CFG_MSPID_OFFSET);
                        MSPGInfo[ii].second = Core::ResourceManager::Reference().getNullResource();
                    }
			// This gives us an array of resources sorted by slot and then by segment
                    const std::vector<std::vector<LTXC::Core::Resource> > &all_res = ResAllocatorManager::GetAllGXResources();
			// Now go back and fill in all the resources in MSPG Info and populate MSPGSiteGroups.
			// All the MSPGs in the setup (based on pin usage) need to be enabled and assigned to one of the groups. These MSPGs will
			// either be part of the mspg_groups or they will be the backgroud MSPGs. All MSPGs on any used segment that is not part
			// of the PatternSetup should be disabled.
                    for (mit1 = all_mspg_seg_usage.begin(); mit1 != all_mspg_seg_usage.end(); ++mit1) {		// for each segment in PatternSetup
                        int site_id = 1;
                        std::map<int, int> site_ids;							// indexed by site, contains index into MSPGInfo
                        int slot = mit1 -> first / SEGS_PER_BD;
                        int seg = (mit1 -> first % SEGS_PER_BD) + 1;
                        std::set<int> group_done;
                        int base_res = all_res[slot][seg].getRegisterBus().getBaseRsrc();
                        for (ii = 0; ii < mit1 -> second.size(); ii++) {				// for each MSPG within segment
                            int mspgid = (mit1 -> first * NUM_MSPG_PER_SEG) + ii;
                            auto it3 = mspg_group_assignment.find(mspgid);
                            if (it3 == mspg_group_assignment.end())
                                MSPGInfo[0].second += Core::ResourceManager::Reference().getResourceId(base_res + (ii * 8));	// index 0 is for disable
                            else {
                                auto it4 = sorted_assignments[mspgid / NUM_MSPG_PER_SEG].find(it3 -> second);
                                if (it4 == sorted_assignments[mspgid / NUM_MSPG_PER_SEG].end()) {
                                    throw std::runtime_error("Internal issue 1 in GX::WFCompiler::ValidatePinUsage");	// sorted_assignments was generated by mspg_group_assignment
                                }
                                int loc = std::distance(sorted_assignments[mspgid / NUM_MSPG_PER_SEG].begin(), it4);
                                int pgid = it3 -> second & 0xFFFFF;
                                int site = (it3 -> second >> 20) & 0xFFF;
                                MSPGInfo[loc + 1].second += Core::ResourceManager::Reference().getResourceId(base_res + (ii * 8));
                                if ((pgid > 0) && (group_done.find(it3 -> second) == group_done.end())) {	// don't want MSPGSiteGroup set for non USEQPins
                                    MSPGSiteGroups[site].insert(Core::ResourceManager::Reference().getResourceId(base_res + (ii * 8)));
                                    group_done.insert(it3 -> second);
                                }
                            }
                        }
                    }
                }
            }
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
                    iSPins.SetFilter(GX_hwtypes);
                    int npins = iSPins.GetNumPins();
                    int nsites = 0;
                    const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
                    for (ii = 0; ii < npins; ii++) {
                        for (int si = 0; si < nsites; si++) {
                            const utl_PinSRec rec = iSPins.GetFilteredPinRec(sites[si], ii);
                            if (rec.GetResource() >= 0) {
                                int slot = rec.GetBoardSlot();
                                int chan = rec.GetBoardChannel();
                                int seg = chan >> 6;		// 64 channels per segment
                                int seg_index = (slot * SEGS_PER_BD) + seg;
                                int ret_index = SetBoardSlice(seg_index, slice_index);
                                if (ret_index != slice_index) {
                                    char buff[1024];
                                    sprintf(buff, "PatternSetup %s, Domain %s, DataRatio %d: Pin %s, Site %d is assigned to slot %d, channel %d.\nSlot %d, channels %d to %d are already used by Domain %s, DataRatio %d",
                                        (const char *)wfcomp.GetParentName(), (const char *)Slices[slice_index] -> GetDomainName(), Slices[slice_index] -> GetSlice().GetDataRatio(),
                                        (const char *)SPins[ii].GetName(), sites[si], slot, chan, slot, chan & ~0x3F, (chan & ~0x3F) + 63,
                                        (const char *)Slices[ret_index] -> GetDomainName(), Slices[ret_index] -> GetSlice().GetDataRatio());
                                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                    status = false;
                                }
                            }
                        }
                    }
                }
            }
            else if (IsHWMS) {		// Check that no segment contains pins from another site
                for (ii = 0; ii < nsegs; ii++) {
                    if (segment_sites[ii].size() > 1) {
 					// error condition
                        char buff[1024];
                        sprintf(buff, "PatternSetup %s uses Hardware Multisite but slot %d, segment %d (channels %d to %d)\nis used by more than a single site.\nSites used: ",
                            (const char *)wfcomp.GetParentName(), ii / SEGS_PER_BD, ii % SEGS_PER_BD, (ii % SEGS_PER_BD) * 64, ((ii % SEGS_PER_BD) * 64) + 63);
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

static int gx_GetClockNum(PINMODE_CLOCK clock)
{
    switch(clock) {
        case PMCLK_C0_ASYNC:      return 0;
        case PMCLK_C1_ASYNC:      return 1;
        case PMCLK_C2_ASYNC:      return 2;
        case PMCLK_C3_ASYNC:      return 3;
        default:
            break;
    }
    return -1;
}

bool WFCompiler::
SetupLJClock(bool force_rebuild)
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int pin = 0, sl = 0;
        std::vector<std::vector<std::set<int> > > clock_usage(Slices.size());
        for (sl = 0; sl < Slices.size(); sl++)
            clock_usage[sl].resize(NumAsyncClocks);
		// Walk the pins and figure out the clock usage
        std::set<int> ljc_even_chans;				// overall channel (192 * slot) + bd channel
        std::set<int> ljc_odd_chans;				// overall channel (192 * slot) + bd channel
        std::map<int, std::pair<int, int> > ljc_pair_usage;	// indexed by overall channel, contains clock number and pin number
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(pin);
                int clock_num = PMI.Valid() ? gx_GetClockNum(PMI.GetClockMode()) : -1;
                if (clock_num >= 0) {
                    UTLDigitalSlice slice = wfcomp.GetPinContext(pin);
                    int slice_index = FindSliceIndex(slice);
                    if (slice_index >= 0) {
                        PinML pins = UTL_GetPinMLFromPgid(pin);
                        utl_IPinML ipins = UTL_GetInternalPinML(pins);
                        for (utl_IPinMLIter pi = ipins.Begin(); !pi.End(); ++pi) {
                            int chnum = ((*pi).GetBoardSlot() * 192) + (*pi).GetBoardChannel();
                            ljc_pair_usage[chnum] = make_pair(clock_num, pin);
                            if (chnum & 1)
                                ljc_odd_chans.insert(chnum);
                            else
                                ljc_even_chans.insert(chnum);
                            clock_usage[slice_index][clock_num].insert((*pi).GetBoardSlot());
                        }
                    }
                    else {
				// See if this pin resolves to one of the existing Slices	
                        int slice_index = -1;
                        bool is_good = true;
                        std::set<int> bds;
                        PinML pins = UTL_GetPinMLFromPgid(pin);
                        utl_IPinML ipins = UTL_GetInternalPinML(pins);
                        for (utl_IPinMLIter pi = ipins.Begin(); !pi.End(); ++pi) {
                            int seg_num = ((*pi).GetBoardSlot() * 3) + ((*pi).GetBoardChannel());
                            bds.insert((*pi).GetBoardSlot());
                            int local_slice_index = (seg_num < BoardSlice.size()) ? BoardSlice[seg_num] : -1;
                            if (local_slice_index < 0) {
                                is_good = false;
                                break;
                            }
                            if (slice_index < 0)
                                slice_index = local_slice_index;
                            else if (local_slice_index != slice_index) {
                                is_good = false;
                                break;
                            }
                        }
                        if (is_good)
                            clock_usage[slice_index][clock_num].insert(bds.begin(), bds.end());
                        else {
                            char buff[8192];
                            PinM PMPin = UTL_GetPinMFromPgid(pin);
                            int pmrow, subrow;
                            PMI.GetPinModeRowIndex(pmrow, subrow);
                            char buff1[512];
                            if (subrow >= 0)
                                sprintf(buff1, "PinMode row %d, SubRow %d", pmrow, subrow);
                            else
                                sprintf(buff1, "PinMode row %d", pmrow);
                            sprintf(buff, "PatternSetup %s, pin %s, %s: Low Jitter Clock must resolve to a single existing Domain and DataRatio so Clock values can be read from WaveformTables.", 
                                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), buff1);
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
            }
        }
        for (std::set<int>::iterator it1 = ljc_odd_chans.begin(); it1 != ljc_odd_chans.end(); ++it1) {
            int even = *it1 & 0xFFFFFFFE;
            if (ljc_even_chans.find(even) == ljc_even_chans.end()) {	// Error, even cannot stand alone
                char buff[8192];
                PinM PMPinO = UTL_GetPinMFromPgid(ljc_pair_usage[*it1].second);
                sprintf(buff, "PatternSetup %s, pin %s (slot %d, channel %d), ASync clock cannot be used on odd channel alone. Cannot continue.", 
                                (const char *)wfcomp.GetParentName(), (const char *)PMPinO.GetName(), *it1 / 192, *it1 % 192);
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
            else {						// Check both channels using the same clock source
                if (ljc_pair_usage[*it1].first != ljc_pair_usage[even].first) {
                    char buff[8192];
                    PinM PMPinE = UTL_GetPinMFromPgid(ljc_pair_usage[even].second);
                    PinM PMPinO = UTL_GetPinMFromPgid(ljc_pair_usage[*it1].second);
                    if (PMPinE != PMPinO)
                        sprintf(buff, "PatternSetup %s, pin %s and pin %s (slot %d, channels %d and %d), ASync clock number (C0 - C3) must be the same on even/odd channel pairs. Cannot continue.", 
                                    (const char *)wfcomp.GetParentName(), (const char *)PMPinE.GetName(), (const char *)PMPinO.GetName(), even / 192, even % 192, (even % 192) + 1);
                    else
                        sprintf(buff, "PatternSetup %s, pin %s (slot %d, channels %d and %d), ASync clock number (C0 - C3) must be the same on even/odd channel pairs. Cannot continue.", 
                                    (const char *)wfcomp.GetParentName(), (const char *)PMPinE.GetName(), even / 192, even % 192, (even % 192) + 1);
                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                    status = false;
                }
            }
        }
        if (status && (force_rebuild || (clock_usage != ClockUsage))) {
            ClockUsage = clock_usage;
            ClearLJCs();
        }
        return status;
    }
    return false;
}

void WFCompiler::
ClearLJCs()
{
    int ii;
    std::set<int> expr_ids;
	// These expressions need to be deleted in reverse order that they were created.
	// Luckily the UTLExpressionSupport allocator allocates the ids in ascending order
	// so this sorting routine deletes them in the correct order. If you start to get
	// errors, it means the order is no longer true.
    for (ii = 0; ii < LJCExprId.size(); ii++)
        for (int zz = 0; zz < LJCExprId[ii].size(); zz++)
            if (LJCExprId[ii][zz] >= 0)
                expr_ids.insert(LJCExprId[ii][zz]);
    for (ii = 0; ii < LJCSameExprId.size(); ii++)
        for (int zz = 0; zz < LJCSameExprId[ii].size(); zz++)
            if (LJCSameExprId[ii][zz] >= 0)
                expr_ids.insert(LJCSameExprId[ii][zz]);
    for (auto it1 = expr_ids.rbegin(); it1 != expr_ids.rend(); ++it1)
        UTLExpressionSupport::DeleteExpression(*it1);
    LJCExprId.clear();
    LJCSameExprId.clear();
    ClockSource.clear();
    UniqueSlotUsage.clear();
    LJCDirty = true;
}

// The following is a function that will get called when the allocated LJC expression (LJCExprId)
// in WFCompiler is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
// It expects the value expression in first location and the overall value expression in the
// second location. It will calulate the clock ratio and validate that it to be within the LJC
// ratio capabilities.
static double gx_ljc_ratio_callback(SITE site, const std::vector<double> &vals)
{
    static int valid_ratios[] = { 1, 2, 4, 8, 16, 32, 64 };
    if (vals.size() == 2) {
        int ratio = static_cast<int>((vals[0] + (ResAllocatorManager::GetMarkerLSB() / 2.0))/vals[1]);
        bool good = false;
        for (int ii = 0; ii < sizeof(valid_ratios)/sizeof(valid_ratios[0]); ii++) {
            if (ratio == valid_ratios[ii]) {
                good = true;
                break;
            }
        }
        if (good == false) {
            char buff[8192];
            sprintf(buff, "Invalid Low Jitter Clock divider value %d (Period %12.8fns, Ref %12.8fns).\nValid ratios for GX hardware is 1, 2, 4, 8, 16, 32, and 64.", ratio, vals[0] * 1.0e9, vals[1] * 1.0e9);
            UTLBaseWrapper::DisplayError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            return 0.0;
        }
        return ratio * 1.0;
    }
    return 0.0;
}

int WFCompiler::LJCRatioCBHandle = -1;

// The following is a function that will get called when the allocated LJC expression (LJCExprId)
// in WFCompiler is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
// This will calculate the min of the specified period values and bump down the min within the
// minimum supported frequency of the DDS.
static double gx_ljc_value_callback(SITE site, const std::vector<double> &vals)
{
    static double min_period = 1e-6;
    if (vals.size() > 0) {
        double min = vals[0];
        for (int ii = 1; ii < vals.size(); ii++)
            if (vals[ii] < min)
                min = vals[ii];
        while(min > (min_period + 1e-12))
            min /= 2.0;
        return min;
    }
    return 0.0;
}

int WFCompiler::LJCValueCBHandle = -1;

// The following is a function that will get called when the allocated LJC expression (LJCExprId)
// in WFCompiler is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
// This expects all values to be exactly the same within tolorance of the second value.
static double gx_ljc_allsame_callback(SITE site, const std::vector<double> &vals)
{
    if (vals.size() > 0) {
        double min = vals[0] - 1e-12;
        double max = vals[0] + 1e-12;
        for (int ii = 1; ii < vals.size(); ii++) {
            if ((vals[ii] < min) || (vals[ii] > max)) {
                char buff[8192];
                sprintf(buff, "Low Jitter Clock not same on each WFTRef. Expected %12.8fns: Found %12.8fns.", vals[0] * 1.0e9, vals[ii] * 1.0e9);
                UTLBaseWrapper::DisplayError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                return 0.0;
            }
        }
        return vals[0];
    }
    return 0.0;
}

int WFCompiler::LJCSameCBHandle = -1;

bool WFCompiler::
ResolveLJCs()
{
	// The LJC solution consists of a single DDS per board which spans all three segments of the GX1. So it is
	// possible that the user will program multiple clocks that point to the same DDS. Because of the divider
	// network (LJCDIV in TG_MODE_DRV) those clocks can be different frequencies. Adding in the MTD feature
	// into the program statement, a single DDS may need to represent multiple clocks from multiple Slices.
	// The solution below is Adapterboard specific. The information is sorted per board (slot), and all boards
	// that have the same inputs (same Slice and Cx clock number) grouped together, then each board is
	// resolved into three parts:
	// 	Overall clock value:	This is the min period (max frequency) for all clock definitions but also bumped up to be at least 1MHz.
	// 	An array (one for each Slice and Cx clock number):
	// 		Clock ratio value:	The ratio between the overall clock and the input clock definition.
	// 		Clock ratio pins:	The pins for each ratio to be programmed.
	// The setups are put into the MCL. There are custom expression functions defined above for each stage:
	// 	AllSame:	Verifies all WFTRef CLOCK expressions resolve to the same value (needed due to Exceptioning language).
	//	Overall:	Does the min period computation along with the bump up to 1MHz.
	//	Ratio:		Calculates the ratio and insures a value of 1, 2, 4, 8, 16, 32, or 64.
	// Along with the setup described above the the board slots are put into the MCL in the timeset field so the
	// MCL driver can filter each programmed setup to the boards that it represents. This is needed because different
	// boards can have different sets of input clocks and thus their overall clock value can be different.
    UTLWFCompilerSupport wfcomp(ID);
    bool status = true;
    if (LJCDirty && wfcomp.Valid() && (Slices.size() > 0)) {
        int ii = 0, sl = 0;
		// Sort through the usage and see if there is anything assigned to each Slice
		// Find largest slot number that has clock usage
        bool clocks_found = false;
        int largest_board = -1;
        std::set<int>::iterator it1;
        for (sl = 0; sl < Slices.size(); sl++) {
            for (ii = 0; ii < NumAsyncClocks; ii++) {
                if (ClockUsage[sl][ii].size() > 0) {
                    clocks_found = true;
                    for (it1 = ClockUsage[sl][ii].begin(); it1 != ClockUsage[sl][ii].end(); ++it1)
                        if (*it1 > largest_board)
                            largest_board = *it1;
                }
            }
        }
        if (clocks_found) {
            if (LJCRatioCBHandle < 0)
                LJCRatioCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::GetHardwareType(), gx_ljc_ratio_callback);
            if (LJCValueCBHandle < 0)
                LJCValueCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::GetHardwareType(), gx_ljc_value_callback);
            if (LJCSameCBHandle < 0)
                LJCSameCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::GetHardwareType(), gx_ljc_allsame_callback);

           ClockSource.resize(largest_board + 1);
		// Process through each clock of each slice and build Same value expressions.
	    LJCSameExprId.resize(Slices.size());
            for (sl = 0; sl < Slices.size(); sl++) {
                if (Slices[sl] != NULL) {
                    LJCSameExprId[sl].resize(NumAsyncClocks, -1);
                    for (ii = 0; ii < NumAsyncClocks; ii++) {
                        if (ClockUsage[sl][ii].size() > 0) {
				/// Update ClockSource information
                            GXLJClockSource CS(sl, ii);
                            for (it1 = ClockUsage[sl][ii].begin(); it1 != ClockUsage[sl][ii].end(); ++it1)
                                ClockSource[*it1].insert(CS.Word);
				// generate string for Expression
                            int ngroups = wfcomp.GetNumGroups(Slices[sl] -> Slice);
                            std::vector<Expression> clk_exprs;
                            for (int gr = 0; gr < ngroups; gr++) {
                                UTLWFCGroupSupport group = wfcomp.GetGroup(Slices[sl] -> Slice, gr);
                                if (group.Valid() && (group.IsPeriodDash() == false))
                                    clk_exprs.push_back(group.GetPeriod(UTLWFCGroupSupport::CLOCK, ii));
                            }
                            std::string str;
                            int num = 0;
                            for (int zz = 0; zz < clk_exprs.size(); zz++) {
                                const char *ee_name = UTLExpressionSupport::GetExpressionName(clk_exprs[zz]);
                                if ((ee_name != NULL) && (strlen(ee_name) > 0)) {
                                    if (num > 0)
                                        str += ",";
                                    str += ee_name;
                                    num++;
                                }
                            }
                            if (num > 0) {
                                LJCSameExprId[sl][ii] = UTLExpressionSupport::AllocateExpression();
                                UTLExpressionSupport::ChangeExpression(LJCSameExprId[sl][ii], LJCSameCBHandle, str.c_str());
                            }
                        }
                    }
                }
            }
		// Find all unique LJC usage by slot
            vector<bool> bd_done(ClockSource.size(), false);
            for (ii = 0; ii < ClockSource.size(); ii++) {
                if ((ClockSource[ii].size() > 0) && (bd_done[ii] == false)) {
                    bd_done[ii] = true;
                    std::set<int> bds;
                    bds.insert(ii);
                    for (int zz = ii + 1; zz < ClockSource.size(); zz++) {
                        if ((ClockSource[zz].size() > 0) && (bd_done[zz] == false) && (ClockSource[ii] == ClockSource[zz])) {
                            bd_done[zz] = true;
                            bds.insert(zz);
                        }
                    } 
                    UniqueSlotUsage.push_back(std::make_pair(ii, bds));
                    LJCExprId.resize(UniqueSlotUsage.size());
                }
            }
		// Find all pins per slice and clock number to be used for calculating the Ratio pins below
            vector<std::vector<std::set<int> > > clock_pins(Slices.size());
            for (ii = 0; ii < ValidPins.size(); ii++) {
                if (ValidPins[ii]) {
                    UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(ii);
                    int clock_num = PMI.Valid() ? gx_GetClockNum(PMI.GetClockMode()) : -1;
                    if (clock_num >= 0) {
                        UTLDigitalSlice slice = wfcomp.GetPinContext(ii);
                        int slice_index = FindSliceIndex(slice);
                        PinML pins = UTL_GetPinMLFromPgid(ii);
                        utl_IPinML ipins = UTL_GetInternalPinML(pins);
                        if (slice_index < 0) {	// Pin not in the patterns, find the matching slice index by channels (all rules were already checked in ValidateLJC)
                            PinML pins = UTL_GetPinMLFromPgid(ii);
                            utl_IPinML ipins = UTL_GetInternalPinML(pins);
                            for (utl_IPinMLIter pi = ipins.Begin(NO_SITES); !pi.End(); ++pi) {
                                int seg_num = ((*pi).GetBoardSlot() * 3) + ((*pi).GetBoardChannel());
                                slice_index = (seg_num < BoardSlice.size()) ? BoardSlice[seg_num] : -1;
                                if (slice_index >= 0)
                                    break;
                            }
                        }
                        if ((slice_index >= 0) && (slice_index < clock_pins.size())) {
                            clock_pins[slice_index].resize(NumAsyncClocks);
                            clock_pins[slice_index][clock_num].insert(ii);
                        }
                    }
                }
            }
		// Process through each group of boards and setup Value and Ratio expressions
            LJCExprId.resize(UniqueSlotUsage.size());
            for (ii = 0; ii < UniqueSlotUsage.size(); ii++) {
                int usage_index = UniqueSlotUsage[ii].first;
                if ((usage_index >= 0) && (usage_index < ClockSource.size())) {
                    LJCExprId[ii].resize(1 + (ClockSource[usage_index].size() * LJCNumIndex), -1);
                    std::string str1;
                    LJCExprId[ii][0] = UTLExpressionSupport::AllocateExpression();
                    const char *overall_str = UTLExpressionSupport::GetExpressionName(UTLExpressionSupport::GetExpression(LJCExprId[ii][0]));
                    for (it1 = ClockSource[usage_index].begin(); it1 != ClockSource[usage_index].end(); ++it1) {
                        GXLJClockSource CS(*it1);
                        if (CS.Valid() && (CS.FDs.SliceIndex < LJCSameExprId.size()) && (CS.FDs.ClockNum < LJCSameExprId[CS.FDs.SliceIndex].size()) && (LJCSameExprId[CS.FDs.SliceIndex][CS.FDs.ClockNum] >= 0)) {
                            const char *clock_str = UTLExpressionSupport::GetExpressionName(UTLExpressionSupport::GetExpression(LJCSameExprId[CS.FDs.SliceIndex][CS.FDs.ClockNum]));
                            if (clock_str != NULL) {
                                if (str1.size() > 0)
                                    str1 += ",";
                                str1 += clock_str;
                            }
                        }
                    }
                    UTLExpressionSupport::ChangeExpression(LJCExprId[ii][0], LJCValueCBHandle, str1.c_str());
                }
            }
            for (ii = 0; ii < UniqueSlotUsage.size(); ii++) {
                int usage_index = UniqueSlotUsage[ii].first;
                if ((usage_index >= 0) && (usage_index < ClockSource.size())) {
                    const char *overall_str = UTLExpressionSupport::GetExpressionName(UTLExpressionSupport::GetExpression(LJCExprId[ii][0]));
                    int cnt = 1;			// offset by overall expression index
                    for (it1 = ClockSource[usage_index].begin(); it1 != ClockSource[usage_index].end(); ++it1) {
                        GXLJClockSource CS(*it1);
                        if (CS.Valid() && (CS.FDs.SliceIndex < LJCSameExprId.size()) && (CS.FDs.ClockNum < LJCSameExprId[CS.FDs.SliceIndex].size()) && (LJCSameExprId[CS.FDs.SliceIndex][CS.FDs.ClockNum] >= 0)) {
                            const char *clock_str = UTLExpressionSupport::GetExpressionName(UTLExpressionSupport::GetExpression(LJCSameExprId[CS.FDs.SliceIndex][CS.FDs.ClockNum]));
                            if (clock_str != NULL) {
				// Process Ratio expression for this clock source
                                std::string str2 = clock_str;
                                str2 += ",";
                                str2 += overall_str;
                                LJCExprId[ii][cnt + LJCRatioIndex] = UTLExpressionSupport::AllocateExpression();
                                UTLExpressionSupport::ChangeExpression(LJCExprId[ii][cnt + LJCRatioIndex], LJCRatioCBHandle, str2.c_str());
				// Find all intersecting PinMode pins and that match this clock source and build Ratio pins
                                if ((CS.FDs.SliceIndex < clock_pins.size()) && (CS.FDs.ClockNum < clock_pins[CS.FDs.SliceIndex].size())) {
                                    std::string str3;
                                    for (std::set<int>::iterator it2 = clock_pins[CS.FDs.SliceIndex][CS.FDs.ClockNum].begin(); it2 != clock_pins[CS.FDs.SliceIndex][CS.FDs.ClockNum].end(); ++it2) {
                                        UTL::PinM pinm = UTL_GetPinMFromPgid(*it2);
                                        if (pinm.Valid()) {
                                            if (str3.size() > 0)
                                                str3 += "+";
                                            str3 += (const char *)pinm.GetName();
                                        }
                                    }
                                    if (str3.size() > 0) {
                                        LJCExprId[ii][cnt + LJCPinIndex] = UTLExpressionSupport::AllocateExpression();
                                        UTLExpressionSupport::ChangeExpression(LJCExprId[ii][cnt + LJCPinIndex], str3.c_str());
                                    }
                                }
                                cnt += LJCNumIndex;
                            }
                        }
                    }
                }
            }
        }
        LJCDirty = false;
    }
    return status;
}

bool WFCompiler::
ProcessLJCMCL()
{
    using namespace LTXC::PHX_GX1::SEG1::STG;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        wfcomp.ResetMCL(LJCMCLHandle);
        if (UniqueSlotUsage.size() > 0) {
            int ii = 0;
            int hwtype = WFCompilerManager::GetHardwareType();
            intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_gx_digital") -> GetDriverID();
            UTL::Expression first_slice_pin_ee;
            ResAllocator *RA = GetResouceAllocator();
            if (RA != NULL) {
                for (ii = 0; ii < Slices.size(); ii++) {
                    if (Slices[ii] != NULL) {
                        ResAllocatorSlice *RAS = RA -> GetSlice(Slices[ii] -> Slice);
                        if (RAS != NULL) {
                            first_slice_pin_ee = RAS -> GetPinsExpr();
                            break;
                        }
                    }
                }
            }
		// Process the overall LJC expressions first
            for (ii = 0; ii < UniqueSlotUsage.size(); ii++) {
                if ((UniqueSlotUsage[ii].second.size() > 0) && (ii < LJCExprId.size()) && (LJCExprId[ii].size() > 0)) {
                    int set_id = ResAllocatorManager::SubmitTimesets(UniqueSlotUsage[ii].second);		// Tells the driver what boards to scope this to
                    UTL::Expression ee = UTLExpressionSupport::GetExpression(LJCExprId[ii][0]);
                    wfcomp.AddMarkerHardwareCell(LJCMCLHandle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, DDSINST, first_slice_pin_ee, ee, set_id);
                }
            }
		// Process the LJC Ratio expressions
            for (ii = 0; ii < UniqueSlotUsage.size(); ii++) {
                if ((UniqueSlotUsage[ii].second.size() > 0) && (ii < LJCExprId.size()) && (LJCExprId[ii].size() > 1)) {
                    int set_id = ResAllocatorManager::SubmitTimesets(UniqueSlotUsage[ii].second);		// Tells the driver what boards to scope this to
                    for (int offs = 1; offs < LJCExprId[ii].size(); offs += LJCNumIndex) {			// first slot is for overall period
                        UTL::Expression pin_ee = UTLExpressionSupport::GetExpression(LJCExprId[ii][offs + LJCPinIndex]);
                        UTL::Expression ee = UTLExpressionSupport::GetExpression(LJCExprId[ii][offs + LJCRatioIndex]);
                        wfcomp.AddMarkerHardwareCell(LJCMCLHandle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_MODE_DRV, pin_ee, ee, set_id);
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
                else {				// Flag user error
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
                else {			// transfer old to new's position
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

const LTXC::Core::Resource &WFCompiler::
GetZeroClockResource() const
{
    return ClockZeroRes;
}

const LTXC::Core::Resource &WFCompiler::
GetOneClockResource() const
{
    return ClockOneRes;
}

std::string WFCompiler::
FormatCompressVarianceError(int lookup_id, const std::vector<double> &vals) const
{
    gx_lookup_t LU(lookup_id);
    if ((LU.SliceIndex < Slices.size()) && (Slices[LU.SliceIndex] != NULL))
        return Slices[LU.SliceIndex] -> FormatCompressVarianceError(lookup_id, vals);
    return std::string();
}

// ***************************************************************************** 
// WFCompilerSlice class

WFCompilerSlice::
WFCompilerSlice(WFCompiler &parent, int slice_index, const UTLDigitalSlice &slice) : 
			Parent(parent), SliceIndex(slice_index), Slice(slice), ID(parent.GetID()),
			ValidPins(), MasterPins(), Groups(), AliasGroups(), ClockRes(), FormatTableData(),
			FormatTableRes(), FormatTableDma(), PeriodMCLHandle(-1), MarkerMCLHandle(-1),
			ZeroExprId(-1), LicExprId(-1), CompressedPeriodIds(), CompressedMarkerIds(), TransactionTracker(-1)
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        PeriodMCLHandle = wfcomp.AllocateMclHandle();
        MarkerMCLHandle = wfcomp.AllocateMclHandle();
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
    if (LicExprId >= 0) {
        UTLExpressionSupport::DeleteExpression(LicExprId);
        LicExprId = -1;
    }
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
            if ((CompressedPeriodIds[ii].first.size() > 1) && (CompressedPeriodIds[ii].second >= 0))	// have to check both because auto init puts a zero in second
                wfcomp.DeleteLocalExpression(CompressedPeriodIds[ii].second);
        for (auto it1 = CompressedMarkerIds.begin(); it1 != CompressedMarkerIds.end(); ++it1)
            for (ii = 0; ii < it1 -> second.size(); ii++)
                for (int mk = 0; mk < it1 -> second[ii].size(); mk++)
                    if ((it1 -> second[ii][mk].first.size() > 1) && (it1 -> second[ii][mk].second >= 0))	// have to check both because auto init puts a zero in second
                        wfcomp.DeleteLocalExpression(it1 -> second[ii][mk].second);
    }
    CompressedPeriodIds.clear();
    CompressedMarkerIds.clear();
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
        utl_HWAttr GX_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins(Slice);
        std::vector<int> pgids;
        int max_pgid = -1;
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        iPins.SetFilter(GX_hwtypes);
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
            Zap();            				// changing pins is an atomic operation, just rebuild everything
            ValidPins = vpins;
        }

        bool group_changed = ResyncWFCGroups();		// Resync the WFCGroups array
        bool alias_group_change = ResyncAliasGroups();	// Resync the AliasGroups array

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
        ResolveCompression();			// Build intermediate expressions for compressed period and timing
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

   ~FmtTblLoad(); 				// Only deletable by base class destroy method
    FmtTblLoad(const FmtTblLoad&);		// Disable
    FmtTblLoad &operator=(const FmtTblLoad&);	// Disable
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
            UTL_ReportError(UTL_ERR_INTERNAL, "Encountered an unknown exception in GX FormatTable memory load");
    }
}

// Task under EXECUTE event 
bool WFCompilerSlice::
Execute()
{
    Region_Timer rt("WFCompilerSlice::Execute", __FILE__, __LINE__, 0);
	// PERF - Need to verify execution time of this method on HW.
	//        It needs to be less than 500us, preferably less than 200us
    using namespace LTXC::PHX_GX1::SEG1::STG; // for TG_MODE_DRV, TG_FMT
    static unsigned int TG_MODE_DRV_ClkMode_bits = TG_MODE_DRV_CLKMODE_WE | TG_MODE_DRV_CLKMODE;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int ii;
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
	// Load the Normal / Clock mode settings. This is done separate from PinMode rows because the pin usage
	// doesn't necessarily align. The PinMode row execution will reset all pins to Normal and this loop put
	// the clocks into Clock mode as needed. Typically there will be much less Clock pins than Normal pins.
	if (ClockRes.empty() == false) {
            for (Core::SegmentRsrcIter segItr(ClockRes); !segItr.atEnd(); ++segItr) {
                if (segItr -> siteAny()) {
                    reg.setResource(*segItr);
                    reg.write(TG_MODE_DRV, TG_MODE_DRV_ClkMode_bits);
                }
            }
        }
	// Update the Format table settings. This uses a DmaAccessBuffer which will help out once this routine is converted
	// to multi-threaded loading per segment. The DmaAccessBuffer allows multiple DMAs per segement to be specified with
	// a single DMA. For the FormatTable it will be typical that different pins in the segments will have different setups
	// so combining all the pins into a single DMA is the best for multi-threaded performance.
        if (FormatTableRes.size() > 0) {
            Cosmos::FutureData::ThreadPool::Reserve(FormatTableRes.size());
            Cosmos::ManagedObjectVector<FmtTblLoad> thread_objs;
            const std::map<int, LTXC::Core::Resource> &all_gx_by_uid = ResAllocatorManager::GetAllGXResourceByUid();
            for (std::map<int, std::vector<std::pair<int, LTXC::Core::Resource> > >::iterator it1 = FormatTableRes.begin(); it1 != FormatTableRes.end(); ++it1) {
                int uid = it1 -> first;
                FmtTblLoad *ptr = new FmtTblLoad(all_gx_by_uid.find(uid) -> second, *(FormatTableDma[uid]));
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

static void gx_SortAliases(std::string &str)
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
    if (wfcomp.Valid()) {
        bool status = true;
        if (nslices > 1)
            fprintf(stdout, "GX Digital Timing Report for Domain %s, DataRatio %d\n\n", (const char *)wfcomp.GetDomainName(Slice), Slice.GetDataRatio());
        else
            fprintf(stdout, "GX Digital Timing Report\n\n");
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

const int GX_SCAN_IN_BIT = 	0x1;
const int GX_SCAN_OUT_BIT = 	0x2;
const int GX_DSPSEND_BIT = 	0x4;
const int GX_REGSEND_BIT = 	0x8;
const int GX_KAP_BIT = 		0x10;
const int GX_NR_CLK_BIT = 	0x20;
const int GX_RZ_CLK_BIT = 	0x40;
const int GX_RO_CLK_BIT = 	0x80;
const int GX_RC_CLK_BIT = 	0x100;
const int GX_PC_CLK_BIT = 	0x200;
const int GX_NC_CLK_BIT = 	0x400;
const int GX_DASH_BIT = 	0x800;

static bool gx_print_bit(const char *str, bool first_done)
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
        bool pin_in_clock_mode = PinInClockMode(pin);
        if (pin_in_clock_mode)
            fprintf(stdout, ", Clock Format");
        fprintf(stdout, "\n");
        std::vector<int> ag_index(64, -1);		// indexed by LTSA, contains AliasGroup index
        const std::vector<int> &patdata = RAS -> GetPatternData(pin);
        std::vector<std::set<char> > aliases;
        std::vector<std::vector<int> > alias_usage;	// indexed by 1 of 8, index 0 = PatSel usage, index 1 = PatData, index 2 = PatDir
	// Table of use model usage:
	// Aliases, WFTRef, WaveformRow, Period value, LTS assignment
        fprintf(stdout, "%sAlias Characters          WFTRef                WaveformTable Row                         Period Value      Local Timeset (LTS)\n", GetIndent(indent+1));
        fprintf(stdout, "%s------------------------  --------------------  ----------------------------------------  ----------------  -------------------\n", GetIndent(indent+1));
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
                        UTLCCellSupport ccell(*it2);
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
                                        UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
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
                                        if (ainfo.IsScan) {
                                            if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) || 
                                                    (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH))
                                                alias_usage[loc][0] |= GX_SCAN_IN_BIT;
                                            if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || 
                                                    (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH) ||
                                                    (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK))
                                                alias_usage[loc][0] |= GX_SCAN_OUT_BIT;
                                        }
                                        if (ainfo.AliasSource == UTLCCellSupport::AM_SOURCE_DSPSEND)
                                            alias_usage[loc][0] |= GX_DSPSEND_BIT;
                                        else if (ainfo.AliasSource == UTLCCellSupport::AM_SOURCE_REGSEND)
                                            alias_usage[loc][0] |= GX_REGSEND_BIT;
                                        else if (ainfo.AliasSource == UTLCCellSupport::AM_SOURCE_PREV)
                                            alias_usage[loc][0] |= GX_DASH_BIT;
                                        if (ainfo.IsKap)
                                            alias_usage[loc][0] |= GX_KAP_BIT;
                                        if ((ainfo.AliasData >= 0) && (ainfo.AliasData < 256) && (ainfo.AliasDirection != UTLCCellSupport::AM_DIR_OUTPUT)) {
                                            if (ls_bits & WA_ClockNRZ)
                                                alias_usage[loc][0] |= GX_NR_CLK_BIT;
                                            else if (ls_bits & WA_ClockRZ)
                                                alias_usage[loc][0] |= GX_RZ_CLK_BIT;
                                            else if (ls_bits & WA_ClockRO)
                                                alias_usage[loc][0] |= GX_RO_CLK_BIT;
                                            else if (ls_bits & WA_ClockRTC)
                                                alias_usage[loc][0] |= GX_RC_CLK_BIT;
                                            else if (ls_bits & WA_ClockCLK)
                                                alias_usage[loc][0] |= GX_PC_CLK_BIT;
                                            else if (ls_bits & WA_ClockCLKC)
                                                alias_usage[loc][0] |= GX_NC_CLK_BIT;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    gx_SortAliases(str1);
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
                                ag_index[*it3] = ii;			// record AliasGroup index for timing assignments below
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
	// LTS, DRV value, IOE Value, STB Value
        fprintf(stdout, "%sLocal Timeset Assignments:\n", GetIndent(indent));
        if (pin_in_clock_mode)
            fprintf(stdout, "%sLTS  TG_IOE                            TG_DRV                            TG_STB\n", GetIndent(indent+1));
        else
            fprintf(stdout, "%sLTS  TG_DRV                            TG_IOE                            TG_STB\n", GetIndent(indent+1));
        fprintf(stdout, "%s---  --------------------------------  --------------------------------  --------------------------------\n", GetIndent(indent+1));
        for (ii = 0; ii < ag_index.size(); ii++) {
           if (ag_index[ii] >= 0) {
                const AliasGroup *AG = GetGroup(pin, ag_index[ii]);
                if (AG != NULL) {
                    UTL::StringS vals[NMarkers];
                    for (zz = 0; zz < NMarkers; zz++) {
                        int local_id = AG -> GetLocalExprId(GX_Marker(zz));
                        if (local_id >= 0) {
                            UTL::Expression ee = wfcomp.GetLocalExpression(local_id);
                            if (ee.Valid())
                                vals[zz] = ee.GetDisplayString();
                        }
                    }
                    if (pin_in_clock_mode)
                        fprintf(stdout, "%s%3d  %32s  %32s  %32s\n", GetIndent(indent+1), ii, (const char *)vals[1], (const char *)vals[0], (const char *)vals[2]);
                    else
                        fprintf(stdout, "%s%3d  %32s  %32s  %32s\n", GetIndent(indent+1), ii, (const char *)vals[0], (const char *)vals[1], (const char *)vals[2]);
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
                        if (alias_usage[ii][2] == UTLCCellSupport::AM_DIR_INPUT)
                            fprintf(stdout, "%s%-4d  %-20s     On  ", GetIndent(indent+1), ii, str2.c_str());
                        else
                            fprintf(stdout, "%s%-4d  %-20s  Float  ", GetIndent(indent+1), ii, str2.c_str());
                    }
                    else if (alias_usage[ii][1] == 257)
                        fprintf(stdout, "%s%-4d  %-20s  Valid  ", GetIndent(indent+1), ii, str2.c_str());
                    else if (alias_usage[ii][1] < 0)
                        fprintf(stdout, "%s%-4d  %-20s NoData  ", GetIndent(indent+1), ii, str2.c_str());
                    else
                        fprintf(stdout, "%s%-4d  %-20s  %5d  ", GetIndent(indent+1), ii, str2.c_str(), alias_usage[ii][1]);
                    switch(alias_usage[ii][2]) {
                    case UTLCCellSupport::AM_DIR_INPUT:
                        fprintf(stdout, "%-9s  ", "Input");
                        break;
                    case UTLCCellSupport::AM_DIR_OUTPUT:
                        fprintf(stdout, "%-9s  ", "Output");
                        break;
                    case UTLCCellSupport::AM_DIR_MASK:
                        if (alias_usage[ii][0] & GX_DASH_BIT)
                            fprintf(stdout, "%-9s  ", "Dash");
                        else
                            fprintf(stdout, "%-9s  ", "Mask");
                        break;
                    case UTLCCellSupport::AM_DIR_BOTH:
                        fprintf(stdout, "%-9s  ", "IO");
                        break;
                    default:
                        fprintf(stdout, "%-9s  ", "");
                    }
                    first_done = false;
                    if (alias_usage[ii][0] & GX_SCAN_IN_BIT)
                        first_done = gx_print_bit("ScanIn", first_done);
                    if (alias_usage[ii][0] & GX_SCAN_OUT_BIT)
                        first_done = gx_print_bit("ScanOut", first_done);
                    if (alias_usage[ii][0] & GX_DSPSEND_BIT)
                        first_done = gx_print_bit("DSPSend", first_done);
                    if (alias_usage[ii][0] & GX_REGSEND_BIT)
                        first_done = gx_print_bit("REGSend", first_done);
                    if (alias_usage[ii][0] & GX_KAP_BIT)
                        first_done = gx_print_bit("KAP", first_done);
                    if (alias_usage[ii][0] & (GX_RC_CLK_BIT))
                        first_done = gx_print_bit("RCClock", first_done);
                    else if (alias_usage[ii][0] & GX_NR_CLK_BIT)
                        first_done = gx_print_bit("NRClock", first_done);
                    if (alias_usage[ii][0] & GX_RZ_CLK_BIT)
                        first_done = gx_print_bit("RZClock", first_done);
                    if (alias_usage[ii][0] & GX_RO_CLK_BIT)
                        first_done = gx_print_bit("ROClock", first_done);
                    if (alias_usage[ii][0] & GX_PC_CLK_BIT)
                        first_done = gx_print_bit("PosClock", first_done);
                    if (alias_usage[ii][0] & GX_NC_CLK_BIT)
                        first_done = gx_print_bit("NegClock", first_done);
                    fprintf(stdout, "\n");
                }
            }
        }

        fprintf(stdout, "\n");		// extra CR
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

bool WFCompilerSlice::
PinInClockMode(int pin) const
{
    if ((pin >= 0) && (pin < AliasGroups.size())) {
        for (int ii = 0; ii < AliasGroups[pin].size(); ii++) {
            if (AliasGroups[pin][ii] != NULL)
                return AliasGroups[pin][ii] -> GetClockMode();
        }
    }
    return false;
}

int WFCompilerSlice::
GetPinClockLevel(int pin) const
{
	// The rev D SPEAR currently has issues with the pipe reset on a set of pins so the rules for protecting
	// the drive state during pipe reset are still needed. The agreed upon behavior is to protect using the
	// complement level (I.E. 0 for RZ and 1 for RO). If there is a mixture then the following should choose
	// the most used from a timeset basis and choose 0 if they are the same. If there is no RZ or RO usage
	// then we want to always reset to 0 (that should only happen with RC usage).
    int ret_level = 0;
    static int ROMask = ((1 << WFClockRO) | (1 << WFClockCLKC));
    static int RZMask = ((1 << WFClockRZ) | (1 << WFClockCLK));
    if ((pin >= 0) && (pin < AliasGroups.size())) {
        int num_rz = 0, num_ro = 0;
        for (int ii = 0; ii < AliasGroups[pin].size(); ii++) {
            if (AliasGroups[pin][ii] != NULL) {
                int level = AliasGroups[pin][ii] -> GetClockLevel();
                if (level & ROMask)
                    num_ro++;
                else if (level & RZMask)
                    num_rz++;
            }
        }
        ret_level = (num_ro > num_rz) ? ROMask : RZMask;
    }
    return ret_level;
}

bool WFCompilerSlice::
PinInHSMode(int pin) const
{
    const PinModeRow *pmrow = Parent.GetPinModeRow(pin);
    if (pmrow != NULL)
        return pmrow -> InHSMode();
    return true;		// default to HS
}

bool WFCompilerSlice::
PinInFEMode(int pin) const
{
    const PinModeRow *pmrow = Parent.GetPinModeRow(pin);
    if (pmrow != NULL)
        return pmrow -> InFEMode();
    return true;
}


bool WFCompilerSlice::
PinInMaxSlewRate(int pin) const
{
    const PinModeRow *pmrow = Parent.GetPinModeRow(pin);
    if (pmrow != NULL)
        return pmrow -> InMaxSlewRate();
    return true;		// default to HS mode
}

static double gx_timing_expression_callback(SITE site, const std::vector<double> &values, int lookup_id)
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
                gx_lookup_t LU(lookup_id);
                std::string info = wfc -> FormatCompressVarianceError(lookup_id, values);
                sprintf(buff, "PatternSetup \"%s\": GX %s usage error. Compressed timing changed differently. This issue is usually caused by the use of the DIGITAL.%s method or from shmoo of a WaveformTable %s.\n%s.\nTo correct this issue you can force timing to not compress by setting the Disable Compression field for this WaveformTable in the PatternSetup Clocking panel or if you are doing characterization you can Disable All Compression from the TestTool Services menu.",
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
    gx_lookup_t LU(lookup_id);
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
        if (CBHandle < 0)		// This function returns negative numbers
            CBHandle = UTLWFCompilerSupport::AllocateCallbackFunction(hwtype, gx_timing_expression_callback);
        int ii, pin;
    	// Clear previous LocalExprIds (incremental)
        for (int ii = 0; ii < CompressedPeriodIds.size(); ii++)
            if ((CompressedPeriodIds[ii].first.size() > 1) && (CompressedPeriodIds[ii].second >= 0))	// have to check both because auto init puts a zero in second
                wfcomp.DeleteLocalExpression(CompressedPeriodIds[ii].second);
        CompressedPeriodIds.clear();
        for (auto it1 = CompressedMarkerIds.begin(); it1 != CompressedMarkerIds.end(); ++it1)
            for (ii = 0; ii < it1 -> second.size(); ii++)
                for (int mk = 0; mk < it1 -> second[ii].size(); mk++)
                    if ((it1 -> second[ii][mk].first.size() > 1) && (it1 -> second[ii][mk].second >= 0))	// have to check both because auto init puts a zero in second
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
                        gx_lookup_t LU;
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
                            for (int mk = 0; mk < NMarkers; mk++) {
                                int expr_id = AliasGroups[pin][ii] -> GetLocalExprId(GX_Marker(mk));
                                if (expr_id >= 0) {
                                    CompressedMarkerIds[pin][lts][mk].first.insert(ii);
                                    meids[lts][mk].insert(expr_id);
                                }
                            }
                        }
                    }
                    for (ii = 0; ii < CompressedMarkerIds[pin].size(); ii++) {
                        for (int mk = 0; mk < NMarkers; mk++) {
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
                                    gx_lookup_t LU;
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

// Stuff a vector with marker timing, indexed by WFTAliasGroupId and then by GX_Marker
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
                UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);
                if (ccell.Valid()) {
                    int gid = ccell.GetGCell().GetCellId();
                    if (gid > max_gid)
                        max_gid = gid;
                }
            }
            timing.resize(max_gid + 1);
            ls_bits.resize(max_gid + 1, 0);
            for (ii = 0; ii < ncells; ii++) {
                UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);
                if (ccell.Valid()) {
                    UTLWFCGroupSupport wfc = wfcomp.GetGroup(Slice, ccell.GetWFCGroupIndex());
                    if (wfc.Valid()) {
                        int wftagid = (int)WFTAliasGroupId(wfc.GetWFTName().GetID(), ccell.GetAliasGroupId());
                        int gid = ccell.GetGCell().GetCellId();
                        if ((wftagid >= 0) && (wftagid < AliasGroups[pin].size()) && (AliasGroups[pin][wftagid] != NULL) && (AliasGroups[pin][wftagid] -> IsPeriodDash() == false)) {
                            timing[gid].resize(NoMarker + 1, UTL_VOID);		// Period is put into the NoMarker slot
                            UTL::Expression ee = wfc.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
                            if (ee.Valid()) {
                                timing[gid][NoMarker] = ee.GetFloatValue();
                                status = true;
                            }
                            for (int mk = 0; mk < NMarkers; mk++) {
                                int expr_id = AliasGroups[pin][wftagid] -> GetLocalExprId(GX_Marker(mk));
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

static bool gx_stuff_alias_info(UTLAliasMapSupport &amap, std::map<char, UTLAliasMapSupport::UTLAliasInfo> &lu)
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

static const int gx_all_drive_mk = (1 << IOE) | (1 << DRV);

static int gx_get_marker_mask(char alias, const std::map<char, UTLAliasMapSupport::UTLAliasInfo> &lu)
{
    std::map<char, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it1 = lu.find(alias);
    if (it1 != lu.end()) {
        switch(it1 -> second.AliasDirection) {
            case UTLAliasMapSupport::UTL_AM_DIR_INPUT:	return gx_all_drive_mk;
            case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:	return (1 << IOE) | (1 << STB);
            case UTLAliasMapSupport::UTL_AM_DIR_MASK:	return (1 << IOE);
            case UTLAliasMapSupport::UTL_AM_DIR_BOTH:	return gx_all_drive_mk | (1 << STB);
        }
    }
    return 0;
}

static int gx_get_alias_data(char alias, const std::map<char, UTLAliasMapSupport::UTLAliasInfo> &lu)
{
    std::map<char, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it1 = lu.find(alias);
    if (it1 != lu.end())
        return it1 -> second.AliasData;
    return 0;
}


// Task under Timing Validate event 
bool WFCompilerSlice::
TimingValidate(int indent) const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int pin, ii, mk;
        SITE fsite = ActiveSites.Begin().GetValue();		// First site
        double retrigger_spec = ResAllocatorManager::GetMinPeriod();
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                int ntrans = wfcomp.GetNumTransitions(pin);
                UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
			// Timing is indexed by WFTAliasGroupId and contains an array of FloatM variables, one per GX_Marker
                std::vector<std::vector<UTL::FloatM> > timing;
                std::vector<int> ls_bits;
                std::map<char, UTLAliasMapSupport::UTLAliasInfo> ainfo;
                if ((ntrans > 0) && GetTiming(pin, timing, ls_bits) && gx_stuff_alias_info(amap, ainfo)) {
                    bool pin_failed = false;
                    bool in_clock_mode = PinInClockMode(pin);
                    double mpw_spec = PinInHSMode(pin) ? GX1_DriveMinPulseWidthHS : (PinInFEMode(pin) ? GX1_DriveMinPulseWidthFE : (PinInMaxSlewRate(pin) ? GX1_DriveMinPulseWidthHV : GX1_DriveMinPulseWidthHVS));                   
                    for (int ii = 0; ii < ntrans; ii++) {
                        UTLWFCompilerSupport::UTLTVTransition trans;
                        if (wfcomp.GetTransition(pin, ii, trans)) {
                            UTLCCellSupport fcell = wfcomp.GetCompositeCell(pin, trans.FromSlot);
                            UTLCCellSupport tcell = wfcomp.GetCompositeCell(pin, trans.ToSlot);
                            if (fcell.Valid() && tcell.Valid()) {
                                int fid = fcell.GetGCell().GetCellId();
                                int tid = tcell.GetGCell().GetCellId();
                                if ((timing[fid].size() > 0) && (timing[tid].size() > 0)) {
                                    int fmmask = gx_get_marker_mask(fcell.GetAlias(), ainfo);
                                    int tmmask = gx_get_marker_mask(tcell.GetAlias(), ainfo);
					// Do retrigger test
                                    bool transition_fail = false;
                                    for (mk = 0; mk < NMarkers; mk++) {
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
                                            if (worst < (retrigger_spec - 1e-12)) {		// account for rounding errors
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
                                                    GetIndent(indent+1), GetMarkerUserName(GX_Marker(mk), in_clock_mode), GetMarkerName(GX_Marker(mk)), retrigger_spec * 1e9, worst * 1e9);
                                            }
                                        }
                                    }
                                    if (in_clock_mode) {
					// Check for driver off to clock data transition which indicates improper pattern construction. Any driver off cycle (Mask or Output direction) 
					// must be followed by either another driver off cycle or by an Input with a driver on data.
                                        UTLGCellSupport fgcell = fcell.GetGCell();
                                        char falias = fgcell.GetAlias(pin);
                                        UTLAliasMapSupport::UTLAliasInfo from_dir = amap.GetAliasInfo(falias);
                                        if ((from_dir.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_OUTPUT) || (from_dir.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_MASK)) {
                                            UTLGCellSupport tgcell = tcell.GetGCell();
                                            char talias = tgcell.GetAlias(pin);
                                            UTLAliasMapSupport::UTLAliasInfo to_dir = amap.GetAliasInfo(talias);
                                            if ((to_dir.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) && (to_dir.AliasData != 256)) {
                                                if (transition_fail == false) {
                                                    if (pin_failed == false)
                                                        fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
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
                                                fprintf(stdout, "%sClock Mode IO Transition violation from Alias %c (driver off) to Alias %c (clock data). Driver on cycle required between off and clock data.\n",
                                                GetIndent(indent+1), from_dir.Alias, to_dir.Alias);
                                                transition_fail = pin_failed = true;
                                            }
                                        }
                                        else if ((from_dir.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) || (from_dir.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_BOTH)) {
                                            UTLGCellSupport tgcell = tcell.GetGCell();
                                            char talias = tgcell.GetAlias(pin);
                                            UTLAliasMapSupport::UTLAliasInfo to_dir = amap.GetAliasInfo(talias);
                                            if ((to_dir.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) || (to_dir.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_BOTH)) {
                                                bool has_issue = false, is_rz = false;
                                                std::string from_info;
                                                if ((ls_bits[fid] & WA_ClockNRZ) && (ls_bits[tid] & WA_ClockRZ) && (from_dir.AliasData == 1) && (to_dir.AliasData == 0)) {
                                                    has_issue = true;
                                                    from_info = "NRZ Data 1";
                                                    is_rz = true;
                                                }
                                                else if ((ls_bits[fid] & WA_ClockNRZ) && (ls_bits[tid] & WA_ClockRO) && (from_dir.AliasData == 0) && (to_dir.AliasData == 1)) {
                                                    has_issue = true;
                                                    from_info = "NRZ Data 0";
                                                    is_rz = false;
                                                }
                                                else if ((ls_bits[fid] & WA_ClockRTC) && (ls_bits[tid] & WA_ClockRZ) && (from_dir.AliasData == 0) && (to_dir.AliasData == 0)) {
                                                    has_issue = true;
                                                    from_info = "RC Data 0";
                                                    is_rz = true;
                                                }
                                                else if ((ls_bits[fid] & WA_ClockRTC) && (ls_bits[tid] & WA_ClockRO) && (from_dir.AliasData == 1) && (to_dir.AliasData == 1)) {
                                                    has_issue = true;
                                                    from_info = "RC Data 1";
                                                    is_rz = false;
                                                }
                                                else if ((ls_bits[fid] & WA_ClockRZ) && (ls_bits[tid] & WA_ClockRO) && (to_dir.AliasData == 1)) {
                                                    has_issue = true;
                                                    from_info = "RZ";
                                                    is_rz = false;
                                                }
                                                else if ((ls_bits[fid] & WA_ClockRO) && (ls_bits[tid] & WA_ClockRZ) && (to_dir.AliasData == 0)) {
                                                    has_issue = true;
                                                    from_info = "RO";
                                                    is_rz = true;
                                                }
                                                else if ((ls_bits[fid] & WA_ClockCLKC) && (ls_bits[tid] & WA_ClockRZ) && (to_dir.AliasData == 0)) {
                                                    has_issue = true;
                                                    from_info = "CLKC";
                                                    is_rz = true;
                                                }
                                                else if ((ls_bits[fid] & WA_ClockCLK) && (ls_bits[tid] & WA_ClockRO) && (to_dir.AliasData == 1)) {
                                                    has_issue = true;
                                                    from_info = "CLK";
                                                    is_rz = false;
                                                }
                                                if (has_issue) {
                                                    if (transition_fail == false) {
                                                        if (pin_failed == false)
                                                            fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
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
                                                    if (is_rz)
                                                        fprintf(stdout, "%sClock Mode RZ Transition violation from Alias %c (%s) to Alias %c (RZ Data 0). RZ Data 0 does not pull low.\n",
                                                            GetIndent(indent+1), from_dir.Alias, from_info.c_str(), to_dir.Alias);
                                                    else
                                                        fprintf(stdout, "%sClock Mode RO Transition violation from Alias %c (%s) to Alias %c (RO Data 1). RO Data 1 does not pull high.\n",
                                                            GetIndent(indent+1), from_dir.Alias, from_info.c_str(), to_dir.Alias);
                                                    transition_fail = pin_failed = true;
                                                }
                                            }
                                       }
                                    }
                                    if (in_clock_mode) {
					// Do minimum pulse width test from this cycle to next cycle
                                        if ((fmmask & (1 << DRV)) && (tmmask & (1 << IOE)) && timing[fid][DRV].Valid() && timing[tid][IOE].Valid()) {
                                            int fdata = gx_get_alias_data(fcell.GetAlias(), ainfo);
                                            int tdata = gx_get_alias_data(tcell.GetAlias(), ainfo);
                                            if ((fdata & 1) == (tdata & 1)) {		// return edge to data edge will differ when data is the same in clock mode
                                                double worst = 1.0;
                                                if ((timing[fid][DRV].GetDataConfig() != SV_SCALAR_S) || 
                                                    (timing[fid][NoMarker].GetDataConfig() != SV_SCALAR_S) || 
                                                    (timing[tid][IOE].GetDataConfig() != SV_SCALAR_S)) {
	    					// Have to check per site because at least one is multi-valued
                                                    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                        SITE site = s1.GetValue();
                                                        double fval = (timing[fid][DRV].GetDataConfig() != SV_SCALAR_S) ? double(timing[fid][DRV][site]) : timing[fid][DRV].GetScalarValue();
                                                        double pval = (timing[fid][NoMarker].GetDataConfig() != SV_SCALAR_S) ? double(timing[fid][NoMarker][site]) : timing[fid][NoMarker].GetScalarValue();
                                                        double tval = (timing[tid][IOE].GetDataConfig() != SV_SCALAR_S) ? double(timing[tid][IOE][site]) : timing[tid][IOE].GetScalarValue();
                                                        double temp_ret = (tval + pval) - fval;
                                                        if (temp_ret < worst)
                                                            worst = temp_ret;
                                                    }
                                                }
                                                else
                                                    worst = (timing[tid][IOE].GetScalarValue() + timing[fid][NoMarker].GetScalarValue()) - timing[fid][DRV].GetScalarValue();
                                                if (worst < (mpw_spec - 1e-12)) {		// account for rounding errors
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
                                                    fprintf(stdout, "%s%-20s (%s to %s) Minimum Pulse Width violation (spec %fns - actual %fns).\n", 
                                                        GetIndent(indent+1), GetMarkerUserName(GX_Marker(DRV), in_clock_mode), GetMarkerName(GX_Marker(DRV)), GetMarkerName(GX_Marker(IOE)), mpw_spec * 1e9, worst * 1e9);
                                                }
                                            }
                                        }
					// Do minimum pulse width test only on the from
                                        if (((fmmask & gx_all_drive_mk) == gx_all_drive_mk) && timing[fid][DRV].Valid() && timing[fid][IOE].Valid()) {
					    double worst = 1.0;
                                            if ((timing[fid][DRV].GetDataConfig() != SV_SCALAR_S) || (timing[fid][IOE].GetDataConfig() != SV_SCALAR_S)) {
                                                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                    SITE site = s1.GetValue();
                                                    double temp = timing[fid][DRV][site] - timing[fid][IOE][site]; 
                                                    if (temp < worst)
                                                        worst = temp;
                                                }
                                            }
                                            else 
                                                worst = timing[fid][DRV][fsite] - timing[fid][IOE][fsite];
                                            if (worst < (mpw_spec - 1e-12)) {
                                                UTLGCellSupport fgcell = fcell.GetGCell();
                                                UTLGCellSupport tgcell = tcell.GetGCell();
                                                if (pin_failed)
                                                    fprintf(stdout, "\n");
                                                else
                                                    fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                fprintf(stdout, "%sDriver Pulse Width violation (IOE to DRV) on WFTRef %s, Alias %c, WaveformRow %s. spec %fns - actual %fns\n",
                                                GetIndent(indent+1), (const char *)fgcell.GetWFTRef(pin), fgcell.GetAlias(pin), (const char *)fcell.GetWFCellName(), mpw_spec * 1e9, worst * 1e9);
                                                pin_failed = true;
                                            }
                                        }
                                    }
                                    else if ((fmmask & (1 << DRV)) && (tmmask & (1 << DRV)) && timing[fid][DRV].Valid() && timing[tid][DRV].Valid()) {
					// Do minimum pulse width to next cycle on DRV
                                        int fdata = gx_get_alias_data(fcell.GetAlias(), ainfo);
                                        int tdata = gx_get_alias_data(tcell.GetAlias(), ainfo);
                                        if ((fdata & 1) != (tdata & 1)) {		// data has to be opposite to have a transition
                                            double worst = 1.0;
                                            if ((timing[fid][DRV].GetDataConfig() != SV_SCALAR_S) || 
                                                (timing[fid][NoMarker].GetDataConfig() != SV_SCALAR_S) || 
                                                (timing[tid][DRV].GetDataConfig() != SV_SCALAR_S)) {
 					// Have to check per site because at least one is multi-valued
                                                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                    SITE site = s1.GetValue();
                                                    double fval = (timing[fid][DRV].GetDataConfig() != SV_SCALAR_S) ? double(timing[fid][DRV][site]) : timing[fid][DRV].GetScalarValue();
                                                    double pval = (timing[fid][NoMarker].GetDataConfig() != SV_SCALAR_S) ? double(timing[fid][NoMarker][site]) : timing[fid][NoMarker].GetScalarValue();
                                                    double tval = (timing[tid][DRV].GetDataConfig() != SV_SCALAR_S) ? double(timing[tid][DRV][site]) : timing[tid][DRV].GetScalarValue();
                                                    double temp = (tval + pval) - fval;
                                                    if (temp < worst)
                                                        worst = temp;
                                                }
                                            }
                                            else
                                                worst = (timing[tid][DRV].GetScalarValue() + timing[fid][NoMarker].GetScalarValue()) - timing[fid][DRV].GetScalarValue();
                                            if (worst < (mpw_spec - 1e-12)) {		// account for rounding errors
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
                                                        else
                                                            fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                        fprintf(stdout, "%sTransition from %s: vector %d (WFTRef %s, Alias %c, WaveformRow %s) to %s: vector %d (WFTRef %s, Alias %c, WaveformRow %s)\n",
                                                            GetIndent(indent), (const char *)fpat.GetName(), fvec, (const char *)fgcell.GetWFTRef(pin), fgcell.GetAlias(pin),
                                                            (const char *)fcell.GetWFCellName(), (const char *)tpat.GetName(), tvec, (const char *)tgcell.GetWFTRef(pin), 
                                                            tgcell.GetAlias(pin), (const char *)tcell.GetWFCellName());
                                                    }
                                                }
                                                transition_fail = pin_failed = true;
                                                fprintf(stdout, "%s%-20s (%s to %s) Minimum Pulse Width violation (spec %fns - actual %fns).\n", 
                                                    GetIndent(indent+1), GetMarkerUserName(GX_Marker(DRV), in_clock_mode), GetMarkerName(GX_Marker(DRV)), GetMarkerName(GX_Marker(DRV)), mpw_spec * 1e9, worst * 1e9);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (pin_failed) {			// show resource usage
                        fprintf(stdout, "\n");
                        PrintPinInfo(pin, true, indent);
                        fprintf(stdout, "\n");
                    }
                }
                const PinModeRow *pmrow = GetPinModeRow(pin);
                bool pin_failed = false;
                if (pmrow != NULL) {
                     UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(pin);
                     UTL::PINMODE_DRIVE Drive  = PMI.GetDriveMode();
                     UTL::PINMODE_COMPARE Compare = PMI.GetCompareMode();
                     bool timing_valid = GetTiming(pin, timing, ls_bits);
                     bool pin_header = false;     
                     if (Drive == PMDRV_PATTERN) {
                          bool drv_ccell = false;
                          bool io_found = false;          
                          int ncells = wfcomp.GetNumCCells(pin);
                          std::set<string> drv_wfcnames;
                          for (ii = 0; ii < ncells; ii++) {
                              UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);      
                              if (ccell.Valid() && timing_valid) {
                                  int gid = ccell.GetGCell().GetCellId();
                                  UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                                  if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                      drv_ccell = true;
                                      drv_wfcnames.insert((const char*)ccell.GetWFCellName());
                                      if ((timing[gid][IOE].Valid()) && (timing[gid][IOE] != UTL_VOID)) {
                                          io_found = true;
                                          break;
                                      }
                                  }  
                              }
                          }
                          if (drv_ccell && (io_found == false)) {
                              pin_failed = true;
                              fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                              fprintf(stdout, "%sIO Control: Undefined Pin-Driver IO violation. The IO state for this pin is undefined within the PatternSetup object. The PatternSetup pin-mode is set to Drv:Pattern and none of the following waveform cells contain an IO event:\n", GetIndent(indent));
                              std::set<string>::iterator it1;
                              for (it1= drv_wfcnames.begin(); it1!= drv_wfcnames.end(); ++it1) {
                                  fprintf(stdout, "%s%s\n", GetIndent(indent+1), (*it1).c_str());         
                              }
                              pin_header = true;      
                          }
                     }
                     if (Compare == PMCMP_PATTERN) {          
                          bool cmp_ccell = false;
                          bool io_found = false;          
                          int ncells = wfcomp.GetNumCCells(pin);
                          std::set<string> cmp_wfcnames;
                          for (ii = 0; ii < ncells; ii++) {
                              UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);      
                              if (ccell.Valid() && timing_valid) {
                                  int gid = ccell.GetGCell().GetCellId();
                                  UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                                  if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) && (ainfo.AliasSource != UTLCCellSupport::AM_SOURCE_PREV)) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                      cmp_ccell = true;
                                      cmp_wfcnames.insert((const char*)ccell.GetWFCellName());
                                      if ((timing[gid][IOE].Valid()) && (timing[gid][IOE] != UTL_VOID)) {
                                          io_found = true;
                                          break;
                                      }
                                  }  
                              }
                          }
                          if (cmp_ccell && (io_found == false)) {
                              pin_failed = true;
                              if (!pin_header)
                                  fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                              fprintf(stdout, "%sIO Control: Undefined Pin-Driver IO violation. The IO state for this pin is undefined within the PatternSetup object. The PatternSetup pin-mode is set to Cmp:Pattern and none of the following waveform cells contain an IO event:\n", GetIndent(indent));
                              std::set<string>::iterator it1;
                              for (it1= cmp_wfcnames.begin(); it1!= cmp_wfcnames.end(); ++it1) {
                                  fprintf(stdout, "%s%s\n", GetIndent(indent+1), (*it1).c_str());          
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
    fprintf(file, "%sWFCompilerSlice index %d, DomainId %d, DataRatio %d. ID %d, PeriodMCLHandle %d, MarkerMCLHandle %d, LicExprId = %d\n", GetIndent(indent),
            SliceIndex, Slice.GetDomainId(), Slice.GetDataRatio(), ID, PeriodMCLHandle, MarkerMCLHandle, LicExprId);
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

// Return a GX specific signature of the PinMode usage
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

	// Validate AliasMap usage
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
                if (amap.Valid()) {
                    std::vector<unsigned int> alias_usage(4, 0);	// 128 bits for all possible ASCII characters
                    int ncells = wfcomp.GetNumCCells(pin);
                    int nalias = 0;
                    for (ii = 0; ii < ncells; ii++) {
                        UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);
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
                                        if (ausage.Fields.Prev == 1) {
						// If dash is used the alias and data do not matter so we set them to a known default to save space in format table
                                            ausage.Fields.Data = 0;
                                            ausage.Fields.Direction = 0;
                                        }
                                        else {
                                            ausage.Fields.Data = (ainfo.AliasData >= 0) ? ainfo.AliasData : 0;
                                            ausage.Fields.Direction = ainfo.AliasDirection;
                                        }
                                        std::set<int>::iterator it1 = unique_usage.find(ausage.Word);
                                        if (it1 == unique_usage.end())
                                            unique_usage.insert(ausage.Word);
                                    }
                                }
                            }
                        }
                    }
			// At this point, there should be eight or less Alias usages on this pin
                    if (unique_usage.size() > 8) {
                        char buff[1024];
                        PinM PMPin = UTL_GetPinMFromPgid(pin);
                        sprintf(buff, "PatternSetup %s, Pin %s has %zd combinations of Alias data, direction, and previous used. GX digital supports no more than eight combinations per PatternSetup.", (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), unique_usage.size());
                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                }
            }
        }

	// Validate Waveform usage
        int hwtype = WFCompilerManager::GetHardwareType();
        std::set<int> dr_error_done;		// We want to process errors once per WaveformTable Row
        std::set<int> cp_error_done;		// We want to process errors once per WaveformTable Row
        std::set<int>::iterator eit;
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                int ncells = wfcomp.GetNumCCells(pin);
                for (ii = 0; ii < ncells; ii++) {
                    UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);
                    if (ccell.Valid()) {
                        int wfrowid = ccell.GetWFRowId();
                        if (wfrowid >= 0) {	// Rowid will be -1 if this is a PeriodDash cell
                            UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                            if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                if (ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, GX_TypeName) < 0) {
                                    eit = dr_error_done.find(wfrowid);
                                    if (eit == dr_error_done.end()) {
                                        dr_error_done.insert(wfrowid);
                                        char buff[1024];
                                        PinM PMPin = UTL_GetPinMFromPgid(pin);
                                        UTLGCellSupport gcell = ccell.GetGCell();
                                        sprintf(buff, "PatternSetup %s, Pin %s, WFTRef %s, Alias %c, Waveform Row %s:\n Drive Waveform usage is not supported on GX.", 
                                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)gcell.GetWFTRef(pin),
                                            ccell.GetAlias(), (const char *)ccell.GetWFCellName());
                                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                    }
                                    status = false;
                                }
                            }
                            if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) && (ainfo.AliasSource != UTLCCellSupport::AM_SOURCE_PREV)) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                if (ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, GX_TypeName) < 0) {
                                    eit = cp_error_done.find(wfrowid);
                                    if (eit == cp_error_done.end()) {
                                        cp_error_done.insert(wfrowid);
                                        char buff[1024];
                                        PinM PMPin = UTL_GetPinMFromPgid(pin);
                                        UTLGCellSupport gcell = ccell.GetGCell();
                                        sprintf(buff, "PatternSetup %s, Pin %s, WFTRef %s, Alias %c, Waveform Row %s:\n Compare Waveform usage is not supported on GX.", 
                                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)gcell.GetWFTRef(pin),
                                            ccell.GetAlias(), (const char *)ccell.GetWFCellName());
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
		// Validate valid LJC expression and a single LJC formula per Clock
	int ngroups = wfcomp.GetNumGroups(Slice);
        for (int clock_num = 0; clock_num < Parent.ClockUsage[SliceIndex].size(); clock_num++) {
            if (Parent.ClockUsage[SliceIndex][clock_num].size() > 0) {
                Expression ref = UTL_VOID;
                for (ii = 0; ii < ngroups; ii++) {
                    UTLWFCGroupSupport group = wfcomp.GetGroup(Slice, ii);
                    if (group.IsPeriodDash())
                        continue;
                    Expression clk_ee = group.GetPeriod(UTLWFCGroupSupport::CLOCK, clock_num);
                    if (clk_ee.Valid() && (clk_ee.GetInputString().Length() > 0)) {
                        if (ref == UTL_VOID)
                            ref = clk_ee;
                        else if (ref.SameComposition(clk_ee) == false) {
                            char buff[8192];
                            sprintf(buff, "PatternSetup %s, WFTRef %s, Clock C%d: Incompatible Expression assignments.\nGX hardware supports a formula definition per PatternSetup per Clock.\nclock = %s\nref = %s",
                                (const char *)wfcomp.GetParentName(), (const char *)group.GetName(), clock_num, (const char *)clk_ee.GetDisplayString(), (const char *)ref.GetDisplayString());
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                    else {		// process an error
                        char buff[8192];
                        sprintf(buff, "PatternSetup %s, WFTRef %s, Clock C%d: Invalid or missing Clock Expression. Clock C%d_Async is selected in PinModes.",
                            (const char *)wfcomp.GetParentName(), (const char *)group.GetName(), clock_num, clock_num);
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
                if (it1 == Groups.end()) {		// not found, create it
                    WFCGroup *wfc_group = new WFCGroup(wfcg_id, *this);
                    groups[wfcg_id] = wfc_group;
                    changed = true;
                }
                else {		// move it over to the temporary map
                    groups[wfcg_id] = it1 -> second;
                    Groups.erase(it1);
                }
            }
        }
		// clean out any abandoned groups
        for (it1 = Groups.begin(); it1 != Groups.end(); ++it1) {
            if (it1 -> second != NULL) {		// if any previous group is going away, we need to remove dependent expressions
                if (LicExprId >= 0) {
                    UTLExpressionSupport::DeleteExpression(LicExprId);
                    LicExprId = -1;
                }
                break;
            }
        }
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
        if (LicExprId >= 0) {		// This needs to be done before messing with the WFCGroups.
            UTLExpressionSupport::DeleteExpression(LicExprId);
            LicExprId = -1;
        }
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
        std::vector<std::vector<GX::AliasGroup *> > agroups(ValidPins.size());
        for (pin = 0; pin < ValidPins.size(); pin++) {
            if (ValidPins[pin]) {
                int ncells = wfcomp.GetNumCCells(pin);
                for (ii = 0; ii < ncells; ii++) {
                    UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);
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
                int ntest = (nold > nnew) ? nnew : nold;		// smallest size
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
                    delete AliasGroups[pin][ii];		// should cause it to release it's resources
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

// static bool GetClockFeatureEnable()
// {
//     OpVar override = OpVar::Find("GXClkOR");
//     return (override.Valid() && (override.GetContent().GetFloatValue() == 23.0)) ? true : false;
// }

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
                        else if ((AliasGroups[pin][ii] -> GetStatus() & AliasGroupBuilt) == 0) {		// indicates something changed
                            need_ls = true;
                        }
                    }
                }
                if (need_ls) {
                    int ls_choice = 0xFFFFFFF;
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if ((AliasGroups[pin][ii] != NULL) && (AliasGroups[pin][ii] -> IsPeriodDash() == false)) {
                            int group_lsbits = AliasGroups[pin][ii] -> GetLSBits() & LSWFAll;
                            if (group_lsbits != 0) 		// This error is caught earlier, don't use it for this decision
                                ls_choice &= group_lsbits;
                            else
                                status = false;
                        }
                    }

                    if (ls_choice == 0) {		// Error condition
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
                                    fmts.insert(GetWFFormatName(WFFormats(ii)));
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
                                        UTLCCellSupport ccell(*(ccells.begin()));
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
                        sprintf(buff, "PatternSetup %s: Failed to find a common waveform format mode for pin %s due to conflicting user definitions.\nA pin can resolve to a single waveform format mode per PatternSetup: WFNormal, WFClock, or Low Jitter Clock.\n%s", 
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
        if (status)  {
            SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
            ClockRes = Core::ResourceManager::Reference().getNullResource();
            for (pin = 0; pin < ValidPins.size(); pin++) {
                if (ValidPins[pin] && PinInClockMode(pin)) {
                    UTL::PinML pinml = UTL_GetPinMLFromPgid(pin);
                    if (pinml.Valid()) {
                        utl_IPinML ipins = UTL_GetInternalPinML(pinml);
                        ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                        ClockRes += ipins.GetFilteredTesterBusResource();
                        const PinModeRow *pmrow = Parent.GetPinModeRow(pin);
                        PINMODE_DRIVE dr_mode = (pmrow != NULL) ? pmrow -> GetDriveMode() : PMDRV_ON;
                        if ((dr_mode != PMDRV_LOW) && (dr_mode != PMDRV_HIGH)) {		// don't want to mess with forced levels
                            int level = GetPinClockLevel(pin);
                            if (level != 0) {
                                if (level & (LSWFClockCLKC | LSWFClockRO))
                                    Parent.ClockOneRes += ipins.GetFilteredTesterBusResource();
                                else
                                    Parent.ClockZeroRes += ipins.GetFilteredTesterBusResource();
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

const int GX_FmtTblSize = 8;
const unsigned int GX_FmtTblIOLo =      0x00;
const unsigned int GX_FmtTblIOHi =      0x20;
const unsigned int GX_FmtTblIOPrev =    0x40;
const unsigned int GX_FmtTblDatLo =     0x00;
const unsigned int GX_FmtTblDatHi =     0x08;
const unsigned int GX_FmtTblDatPrev =   0x10;
const unsigned int GX_FmtTblStbLo =     0x00;
const unsigned int GX_FmtTblStbHi =     0x02;
const unsigned int GX_FmtTblStbMid =    0x04;
const unsigned int GX_FmtTblStbVal =    0x06;
const unsigned int GX_FmtTblMask =      0x01;
const unsigned int GX_FmtTblNoAction = GX_FmtTblIOPrev | GX_FmtTblDatPrev | GX_FmtTblStbHi | GX_FmtTblMask;

// Ready Format Table loading
bool WFCompilerSlice::
ProcessAliasGroups(const ResAllocatorSlice &RAS)
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
        using namespace LTXC::PHX_GX1::SEG1::STG;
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
        const std::map<int, LTXC::Core::Resource> &all_gx_by_uid = ResAllocatorManager::GetAllGXResourceByUid();
        for (int pin = 0; pin < MasterPins.size(); pin++) {
            if ((MasterPins[pin] == pin) && (pin < AliasGroups.size())) {		// Only process Master pins
                const std::vector<int> &patdata = RAS.GetPatternData(pin);
                FormatTableData[pin].resize(GX_FmtTblSize, GX_FmtTblNoAction);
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
                        std::map<int, LTXC::Core::Resource>::const_iterator it2 = all_gx_by_uid.find(uid);
                        reg.setResource(it2 != all_gx_by_uid.end() ? it2 -> second : *segItr);
                        FormatTableDma[uid] = new Core::DmaScatterBuffer(reg);
                    }
                    Core::DmaScatterBuffer *dma = FormatTableDma[uid];
                    if (dma != NULL) {
                        dma -> setResource(*segItr);
                        dma -> write(DAT_SEL_CFG, DAT_SEL_CFG_HOLD_WE | (has_dash ?  DAT_SEL_CFG_HOLD : 0));	// Dash control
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
    using namespace LTXC::PHX_GX1::SEG1::STG; // for TG_PERIOD
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        UTL::Expression pin_ee = RAS.GetPinsExpr();
        int wfcompid = Parent.GetWFCompilerId();
        int hwtype = WFCompilerManager::GetHardwareType();
        int handle = GetPeriodMCLHandle();
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_gx_digital") -> GetDriverID();
        if (ZeroExprId < 0) {
            ZeroExprId = wfcomp.AllocateLocalExpression();
            wfcomp.ChangeLocalExpression(ZeroExprId, "0s");
        }
        if (handle >= 0) {
            bool status = true;
            wfcomp.ResetMCL(handle);					// clear it before we rebuild it
		// First entry in PeriodMCL to resolve current context of CalId and MasterClock
            UTL::Expression ZeroExpr = wfcomp.GetLocalExpression(ZeroExprId);
            wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_IOCK_T0, pin_ee, ZeroExpr, 0);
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
            if (LicExprId >= 0) {
                UTLExpressionSupport::DeleteExpression(LicExprId);
                LicExprId = -1;
            }
            if (status && (all_period_ids.size() > 0)) {		// Generate Speed License entries
                utl_IPinML ipins = UTL_GetInternalPinML(wfcomp.GetPins(Slice));
                ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
                Core::Resource res(ipins.GetFilteredTesterBusResource());
                int nsegs = 0;
                for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr)
                    nsegs++; 
                int encoded_info = ResAllocatorManager::EncodeLicenseData(ID, SliceIndex, nsegs);
                std::string str("min(");
                for (ii = 0; ii < all_period_ids.size(); ii++) {
                    if (ii > 0)
                        str += ",";
                    UTL::Expression ee = wfcomp.GetLocalExpression(all_period_ids[ii]);
                    str += UTLExpressionSupport::GetExpressionName(ee);
                }
                str += ")";
                LicExprId = UTLExpressionSupport::AllocateExpression();
                UTLExpressionSupport::ChangeExpression(LicExprId, str.c_str());
                UTL::Expression ee = UTLExpressionSupport::GetExpression(LicExprId);
                wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_PERIOD_P, pin_ee, ee, encoded_info);
            }
            return status;
        }
    }
    return false;
}

bool WFCompilerSlice::
ProcessPinMCL(const ResAllocatorSlice &RAS)
{
    using namespace LTXC::PHX_GX1::SEG1::STG; // for TG_DRV, TG_IOE, TG_STB
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        int wfcompid = Parent.GetWFCompilerId();
        int hwtype = WFCompilerManager::GetHardwareType();
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_gx_digital") -> GetDriverID();
        if (ZeroExprId < 0) {
            ZeroExprId = wfcomp.AllocateLocalExpression();
            wfcomp.ChangeLocalExpression(ZeroExprId, "0s");
        }
        int handle = GetMarkerMCLHandle();
        if (handle >= 0) {
            int pin, ii, mk;
            bool status = true;
            std::vector<int> regs(NMarkers, -1);
            regs[DRV] = TG_DRV;
            regs[IOE] = TG_IOE;
            regs[STB] = TG_STB;
            UTL::Expression ZeroExpr = wfcomp.GetLocalExpression(ZeroExprId);
            wfcomp.ResetMCL(handle);					// clear it before we rebuild it
            for (pin = 0; pin < MasterPins.size(); pin++) {
                if ((MasterPins[pin] == pin) && (pin < AliasGroups.size())) {
                    const std::vector<int> &ltsa = RAS.GetLTSAs(wfcompid, pin);
                    UTL::Expression pg = RAS.GetMasterPinExpr(pin);
                    bool has_kap = false;
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if ((AliasGroups[pin][ii] != NULL) && (ii < ltsa.size())) {	// AliasGroups are indexed by WFTAliasGroupId
                            if (AliasGroups[pin][ii] -> GetPatUsage() & WA_KAP) {
                                has_kap = true;
                                break;
                            }
                        }
                    }
                    if (has_kap == false)
                        wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_MASK, pg, ZeroExpr, GXMarkerMaskAFlag);
                    std::set<int> marker_done;
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if ((AliasGroups[pin][ii] != NULL) && (ii < ltsa.size()) && (AliasGroups[pin][ii] -> IsPeriodDash() == false) && (marker_done.find(ltsa[ii]) == marker_done.end())) {	// AliasGroups are indexed by WFTAliasGroupId
                            marker_done.insert(ltsa[ii]);
                            int flags = (AliasGroups[pin][ii] -> GetPatUsage() & WA_KAP) ? GXMarkerKAPFlag : 0;
                            if (has_kap) {
                                int modifier_mask = 0;
                                for (mk = 0; mk < NMarkers; mk++) {
                                    int expr_id = AliasGroups[pin][ii] -> GetLocalExprId(GX_Marker(mk));
                                    if (expr_id < 0)
                                        modifier_mask |= (GXMarkerMaskDFlag << mk);
                                }
                                if (modifier_mask != 0)
                                    wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TG_MASK, pg, ZeroExpr, modifier_mask | flags | ltsa[ii]);
                            }
                            for (mk = 0; mk < NMarkers; mk++) {
                                int expr_id = GetCompressedTiming(pin, mk, ltsa[ii]);
                                if (expr_id < 0)
                                    expr_id = AliasGroups[pin][ii] -> GetLocalExprId(GX_Marker(mk));
                                if (expr_id >= 0) {
                                    UTL::Expression ee = wfcomp.GetLocalExpression(expr_id);
                                    wfcomp.AddMarkerHardwareCell(handle, hwtype, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, regs[mk], pg, ee, flags | ltsa[ii]);
                                }
                            }
                        }
                    }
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
static void gx_StuffUserStrings(const UTL::Expression &ee, std::string &str, bool disable_comp)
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
        gx_StuffUserStrings(ee, ustr, wfcg.GetDisableCompression());
        if (ee.Valid() && (ustr.size() > 0) && (ee.GetFloatValue() != UTL_VOID)) {
            if (UserPeriodStr != ustr) {	// It's changing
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
        else {				// Process error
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
                Pin(pin), AliasUsage(0), LSBits(0), LSBitUsed(0), DrLSBits(0), CCells(), WaveformLU(-1, -1), MergedExprs(), LocalExprIds(),
		LSSignature(0), PatUsage(0), DashWFT(is_dash)
{
    for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
        MergedExprs[ii] = UTL_VOID;
    memset(&LocalExprIds, -1, sizeof(LocalExprIds));
}

AliasGroup::
AliasGroup(const AliasGroup &ot) : WFTAliasGroup(ot.WFTAliasGroup), Parent(ot.Parent), Pin(ot.Pin), AliasUsage(ot.AliasUsage), Status(ot.Status),
		LSBits(ot.LSBits), LSBitUsed(ot.LSBitUsed), DrLSBits(ot.DrLSBits), CCells(ot.CCells), WaveformLU(ot.WaveformLU), MergedExprs(), LocalExprIds(),
		LSSignature(ot.LSSignature), PatUsage(ot.PatUsage), DashWFT(ot.DashWFT)
{
    for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
        MergedExprs[ii] = ot.MergedExprs[ii];
    memset(&LocalExprIds, -1, sizeof(LocalExprIds));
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
    for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
        MergedExprs[ii] = ot.MergedExprs[ii];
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
    const UTL_WaveformLib *dr_table = WFCompilerManager::instance() -> GetTranslationTable(false);
    const UTL_WaveformLib *cp_table = WFCompilerManager::instance() -> GetTranslationTable(true);
    int hwtype = WFCompilerManager::GetHardwareType();
    if (wfcomp.Valid() && amap.Valid() && (dr_table != NULL) && (cp_table != NULL)) {
        bool status = true;
        std::set<unsigned int>::iterator it1;
        if ((Status & AliasGroupResolved) == 0) {
            ResetStatusBit(AliasGroupBuilt);
            AliasUsage = 0;
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
		// Build up the AliasUsage and submit to Resource Allocator
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    char alias = ccell.GetAlias();
                    int alias_index = amap.GetAliasIndexInGroup(alias);
                    if (alias_index >= 0) 		// This should always be positive or the object structure is broken
                        AliasUsage |= ((int64_t)1 << alias_index);
                }
            }
            SetStatusBit(AliasGroupResolved);
        }
        else {					// Check to see if the Waveform choices have changed and if so, update LSBits
            for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {			// This should always be valid or the object structure is broken
                    int dr_index = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, GX_TypeName);
                    if (dr_index != WaveformLU.first)
                        ResetStatusBit(AliasGroupBuilt);
                    int cp_index = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, GX_TypeName);
                    if (cp_index != WaveformLU.second)
                        ResetStatusBit(AliasGroupBuilt);
                }
                else { throw std::runtime_error("Internal issue 1 in GX::AliasGroup::Resolve"); }
            }
        }
        if (((Status & AliasGroupBuilt) == 0) && (DashWFT == false)) {
            LSBits = 0;
            it1 = CCells.begin();
            UTLCCellSupport ccell(*it1);
            if (ccell.Valid()) {		// This should always be valid or the object structure is broken
		// Find the Waveform LSBit choices, waveforms should have already been validated
                WaveformLU.first = ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, GX_TypeName);
                WaveformLU.second = ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, GX_TypeName);
                DrLSBits = 0;
                int cp_ls_bits = 0;
                if (WaveformLU.first >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &dr_unique = (*dr_table)[WaveformLU.first];
                    int num_unique = dr_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const GX::WaveformData &>(dr_unique[wfn]);
                        DrLSBits |= wf.GetLSBits();
                    }
                }
                if (WaveformLU.second >= 0) {	// Validate figured out what is expected, this tells us the answer        
                    const UTL_UniqueWaveform &cp_unique = (*cp_table)[WaveformLU.second];
                    int num_unique = cp_unique.GetNumWaveforms();
                    for (int wfn = 0; wfn < num_unique; wfn++) {
                        const WaveformData &wf = static_cast<const GX::WaveformData &>(cp_unique[wfn]);
                        cp_ls_bits |= wf.GetLSBits();
                    }
                }
                if ((DrLSBits != 0) && (cp_ls_bits != 0)) {
                    LSBits = (DrLSBits & cp_ls_bits);
                    if (LSBits == 0) {			// Error condition
                        char buff[1024];
                        PinM PMPin = UTL_GetPinMFromPgid(Pin);
                        UTLCCellSupport ccell(*(CCells.begin()));
                        UTLGCellSupport gcell = ccell.GetGCell();
                        sprintf(buff, "PatternSetup %s, Pin %s, WFTRef %s, Waveform Row %s:\n Drive and Compare waveforms are incompatible.",
                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)gcell.GetWFTRef(Pin), (const char *)ccell.GetWFCellName());
                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                }
                else
                    LSBits = (DrLSBits | cp_ls_bits);
            }
            else { throw std::runtime_error("Internal issue 2 in GX::AliasGroup::Resolve"); }
        }
        return status;
    }
    return false;
}

static std::string gx_get_alias_list(const std::set<char> &alias)
{
    std::string str;
    for (auto it1 = alias.begin(); it1 != alias.end(); ++it1) {
        if (str.empty() == false)
            str += ", ";
        str += *it1;
    }
    return str;
}

// Finish the resolve using per pin LSBit choice
bool AliasGroup::
Build(int lsbit)
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    const UTL_WaveformLib *dr_table = WFCompilerManager::instance() -> GetTranslationTable(false);
    const UTL_WaveformLib *cp_table = WFCompilerManager::instance() -> GetTranslationTable(true);
    if (wfcomp.Valid() && (dr_table != NULL) && (cp_table != NULL) && ((Status & AliasGroupBuilt) == 0)) {
        bool status = true;
        LSBitUsed = lsbit;
        for (int ii = 0; ii < (sizeof(MergedExprs) / sizeof(MergedExprs[0])); ii++)
            MergedExprs[ii] = UTL_VOID;
        std::vector<UTL_StateType> mk_events(NMarkers, UTL_FIRST_STATE);
        std::vector<std::string> mk_types(NMarkers);
        std::vector<int> mk_index(NMarkers, -1);
        
		// Transfer the expressions to the marker locations as per TranslationTable
        std::set<unsigned int>::iterator it1;
        int dr_pick = -1, cp_pick = -1, ii, ls_additions = 0;
        bool is_clock = (LSBitUsed & LSWFClock) ? true : false;
        if ((WaveformLU.first >= 0) && (DashWFT == false)) {
			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &dr_unique = (*dr_table)[WaveformLU.first];
            int num_unique = dr_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const GX::WaveformData &>(dr_unique[wfn]);
                if (wf.GetLSBits() & LSBitUsed) {
                    if (dr_pick < 0) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                    else if (wf.NumEvents() < nedges) {
                        dr_pick = wfn;
                        nedges = wf.NumEvents();
                    }
                }
            }
            if (dr_pick >= 0) {		// If this is not true there is some algorithm error in this code
                const WaveformData &wf = static_cast<const GX::WaveformData &>(dr_unique[dr_pick]);
                if (is_clock) {
                    int full_ls_bits = wf.GetLSBits();
                    if ((full_ls_bits & LSWFClockRZ) == LSWFClockRZ)
                        ls_additions = WA_ClockRZ;
                    else if ((full_ls_bits & LSWFClockRO) == LSWFClockRO)
                        ls_additions = WA_ClockRO;
                    else if ((full_ls_bits & LSWFClockNRZ) == LSWFClockNRZ)
                        ls_additions = WA_ClockNRZ;
                    else if ((full_ls_bits & LSWFClockRTC) == LSWFClockRTC)
                        ls_additions = WA_ClockRTC;
                    else if ((full_ls_bits & LSWFClockCLK) == LSWFClockCLK)
                        ls_additions = WA_ClockCLK;
                    else if ((full_ls_bits & LSWFClockCLKC) == LSWFClockCLKC)
                        ls_additions = WA_ClockCLKC;
                }
                it1 = CCells.begin();
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {		// This should always be valid or the object structure is broken
                    std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                    ccell.GetWaveformInfo(UTL_DriveWFType, events);
			// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 			// to the minimum number of edge rule above. This can change in the future to which this algorithm
			// will have to made much more intelligent.
                    for (ii = 1; ii < events.size(); ii++) {
                        if (events[ii].second.Valid()) {		// Expression must be valid
                            GX_Marker mk = wf.GetMarker(ii);
                            if (mk < NoMarker) {
                                if (MergedExprs[mk].Valid()) {		// Expression already defined, check that it is same composition
                                    if (MergedExprs[mk].SameComposition(events[ii].second) == false) {
                                        char buff[4096];
                                        PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                        sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s%s: Marker for drive edge %d (%s)\nis shared with %s edge %d (%s) on GX hardware. Expressions must have same composition.\n\"%s\" does not equal \"%s\".", 
                                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), is_clock ? ", Clock Mode" : "", 
                                            ii, UTL_StateName(events[ii].first), mk_types[mk].c_str(), mk_index[mk], UTL_StateName(mk_events[mk]),
                                            (const char *)MergedExprs[mk].GetInputString(), (const char *)events[ii].second.GetInputString());
                                        wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                        status = false;
                                    }
                                }
                                else {
                                    MergedExprs[mk] = events[ii].second;
                                    mk_events[mk] = events[ii].first;
                                    mk_types[mk] = "drive";
                                    mk_index[mk] = ii;
                                }
                            }
                            else if (mk == IOE_DRV) {
                                for (int mki = DRV; mki <= IOE; mki++) {
                                    mk = GX_Marker(mki);
                                    if (MergedExprs[mk].Valid()) {		// Expression already defined, check that it is same composition
                                        if (MergedExprs[mk].SameComposition(events[ii].second) == false) {
                                            char buff[4096];
                                            PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                            sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s%s: Marker for drive edge %d (%s)\nis shared with %s edge %d (%s) on GX hardware. Expressions must have same composition.\n\"%s\" does not equal \"%s\".", 
                                                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), is_clock ? ", Clock Mode" : "", 
                                                ii, UTL_StateName(events[ii].first), mk_types[mk].c_str(), mk_index[mk], UTL_StateName(mk_events[mk]),
                                                (const char *)MergedExprs[mk].GetInputString(), (const char *)events[ii].second.GetInputString());
                                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                            status = false;
                                        }
                                    }
                                    else {
                                        MergedExprs[mk] = events[ii].second;
                                        mk_events[mk] = events[ii].first;
                                        mk_types[mk] = "drive";
                                        mk_index[mk] = ii;
                                    }
                                }
                            }
                        }
                        else {			// Missing expression, flag error
                            char buff[1024];
                            PinM PMPin = UTL_GetPinMFromPgid(Pin);
                            sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Drive edge %d is missing a valid Expression.", 
                                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), ii);
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
                else { throw std::runtime_error("Internal issue 2 in GX::AliasGroup::Build"); }
            }
        }
        if ((WaveformLU.second >= 0) && (DashWFT == false)) {
			// Find first waveform with LS choice and the least number of edges (minimizes retrigger issues)
            const UTL_UniqueWaveform &cp_unique = (*cp_table)[WaveformLU.second];
            int num_unique = cp_unique.GetNumWaveforms();
            int pick = -1, nedges = 1000;
            for (int wfn = 0; wfn < num_unique; wfn++) {
                const WaveformData &wf = static_cast<const GX::WaveformData &>(cp_unique[wfn]);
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
            if (cp_pick >= 0) {		// If this is not true there is some algorithm error in this code
                const WaveformData &wf = static_cast<const GX::WaveformData &>(cp_unique[cp_pick]);
                it1 = CCells.begin();
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {		// This should always be valid or the object structure is broken
                    std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                    ccell.GetWaveformInfo(UTL_CompareWFType, events);
			// At present, there is a 1 to 1 relationship between the TranslationTable and user waveform due
 			// to the minimum number of edge rule above. This can change in the future to which this algorithm
			// will have to made much more intelligent.
                    for (ii = 1; ii < events.size(); ii++) {
                        if (events[ii].second.Valid()) {		// Expression must be valid
                            GX_Marker mk = wf.GetMarker(ii);
                            if (mk < NoMarker) {
                                if (MergedExprs[mk].Valid()) {		// Expression already defined, check that it is same composition
                                    if (MergedExprs[mk].SameComposition(events[ii].second) == false) {
                                        char buff[4096];
                                        PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                        sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s%s: Marker for compare edge %d (%s)\nis shared with %s edge %d (%s) on GX hardware. Expressions must have same composition.\n\"%s\" does not equal \"%s\".", 
                                            (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), is_clock ? ", Clock Mode" : "", 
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
                        else {			// Missing expression, flag error
                            char buff[1024];
                            PinM PMPin = UTL_GetPinMFromPgid(Pin);
                            sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Compare edge %d is missing a valid Expression.", 
                                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), ii);
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
                else { throw std::runtime_error("Internal issue 3 in GX::AliasGroup::Build"); }
            }
            else { throw std::runtime_error("Internal issue 4 in GX::AliasGroup::Build"); }
        }
		// Check GCell usage
        ResAllocatorSlice *RA = Parent.GetResourceAllocator();
        std::set<unsigned int>gcells;
        int waveform_id = -1;
        std::set<char> dash_alias, norm_alias;
        PatUsage = 0;
        for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
            UTLCCellSupport ccell(*it1);
            if (ccell.Valid()) {
                UTLGCellSupport gcell = ccell.GetGCell();
                gcells.insert(gcell.GetID());
                if (waveform_id < 0)
                    waveform_id = ccell.GetWFRowId();
                if (gcell.IsScanCell())
                    PatUsage |= WA_Scan;
                else if (gcell.IsKeepAliveCell())
                    PatUsage |= WA_KAP;
                else
                    PatUsage |= WA_Logic;
                if (is_clock) {		// look for dash alias
                    UTLCCellSupport::UCellAliasInfoStruct alias_info = ccell.GetAliasInfo();
                    if (alias_info.AliasSource == UTLCCellSupport::AM_SOURCE_PREV)
                        dash_alias.insert(alias_info.Alias);
                    else
                        norm_alias.insert(alias_info.Alias);
                }
            }
        }
        if ((PatUsage & WA_KAP) && ((PatUsage & (WA_Logic | WA_Scan)) != 0)) {
            char buff[1024];
            PinM PMPin = UTL_GetPinMFromPgid(Pin);
            UTLWFTNameSupport wftname(WFTAliasGroupId(WFTAliasGroup).GetWFTNameId());
            sprintf(buff, "PatternSetup %s, Pin %s, same WFT (%s) used for KAP Pattern as Logic/Scan Patterns. Not supported on GX.", 
                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)wftname.GetName());
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if (is_clock) {
		// At this point we need to error if the user uses dash alias on a clock pin under normal user wftref usage and we
		// need to error is the user uses non-dash alias on the dash wftref. The clock pins put waveform information into
		// the FormatTable that is incompatible with the dash feature.
            if (DashWFT) {		// verify this pin uses only the dash alias under the dash wftref
                if (norm_alias.size() > 0) {
                    char buff[1024];
                    std::string alias_list = gx_get_alias_list(norm_alias);
                    PinM PMPin = UTL_GetPinMFromPgid(Pin);
                    UTLWFTNameSupport wftname(WFTAliasGroupId(WFTAliasGroup).GetWFTNameId());
                    sprintf(buff, "PatternSetup %s, WFTRef %s, Pin %s is in Clock mode and using non dash alias characters (%s) with a dash WFTRef. Not supported on GX.", 
                        (const char *)wfcomp.GetParentName(), (const char *)wftname.GetName(), (const char *)PMPin.GetName(), alias_list.c_str());
                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                    status = false;
                }
            }
            else {			// verify this pin does not use any dash alias under user wftref
                if (dash_alias.size() > 0) {
                    char buff[1024];
                    std::string alias_list = gx_get_alias_list(dash_alias);
                    PinM PMPin = UTL_GetPinMFromPgid(Pin);
                    UTLWFTNameSupport wftname(WFTAliasGroupId(WFTAliasGroup).GetWFTNameId());
                    sprintf(buff, "PatternSetup %s, WFTRef %s, Pin %s is in Clock mode and using dash alias (%s) without a dash WFTRef. Not supported on GX.", 
                        (const char *)wfcomp.GetParentName(), (const char *)wftname.GetName(), (const char *)PMPin.GetName(), alias_list.c_str());
                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                    status = false;
                }
            }
        }
		// Build local expressions
        for (ii = 0; ii < NMarkers; ii++) {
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

            GXCellRecord crec;
            crec.WFTAliasGroup = WFTAliasGroup;
            crec.AliasUsage = AliasUsage;
            crec.WFRowId = waveform_id;
            crec.LSBits = LSSignature;
            if (RA -> Submit(wfcompid, Pin, crec, gcells) != WFTAliasGroup)
                status = false;				// HELP? What does this mean?
        }
        else { throw std::runtime_error("Internal issue 5 in GX::AliasGroup::Build"); }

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

// Return true if the pin is in Clock Mode. Will return false if pin is in Normal mode.
bool AliasGroup::
GetClockMode() const
{
    return (LSBitUsed & LSWFClock) ? true : false;
}

int AliasGroup::
GetClockLevel() const
{
    static int ClockMask = (1 << WFClockRZ) | (1 << WFClockRO) | (1 << WFClockNRZ) | (1 << WFClockRTC) | (1 << WFClockCLK) | (1 << WFClockCLKC);
    return (LSBitUsed & LSWFClock) ? DrLSBits & ClockMask : 0;
}

// Return the local expression id for specified Marker or -1 when the
// marker should be masked.
int AliasGroup::
GetLocalExprId(GX_Marker which) const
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

static unsigned int gx_SelectFormat(int data, unsigned int d0, unsigned int d1, unsigned int d256 = 0, unsigned int d257 = 0)
{
    switch(data) {
        case 0:		return d0;
        case 1:		return d1;
        case 256:	return d256;
        case 257:	return d257;
    }
    return 0;
}

// Append FormatTable data for hardware load
bool AliasGroup::
AppendFormatData(std::vector<unsigned int> &fmt_data, const std::vector<int> &pat_lookup, bool &has_dash) const
{
    bool in_clock_mode = (LSBitUsed & LSWFClock) ? true : false;
    bool is_rev_C = gx_is_rev_C(Pin);
    std::set<unsigned int>::const_iterator it1;
    for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
        UTLCCellSupport ccell(*it1);
        if (ccell.Valid()) {
            UTLGCellSupport gcell = ccell.GetGCell();
            int gcellid = gcell.GetCellId();
            if ((gcellid >= 0) && (gcellid < pat_lookup.size())) {
                int slot = pat_lookup[gcellid];
                if ((slot >= 0) && (slot < fmt_data.size()) && (fmt_data[slot] == GX_FmtTblNoAction)) {
                    UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                    if (in_clock_mode) {
			// Clock mode works differently than Normal mode. In Clock mode the the IO and Data bits are
			// used to send two bits of data into the Spear where:
			// Dat low, IO off = Driver Off
			// Dat low, IO on = Drive On
			// Data high, IO off = Negative clock
			// Data high, IO on = Positive clock
                        static const unsigned int ClockOff   = GX_FmtTblIOLo | GX_FmtTblDatLo | GX_FmtTblStbLo | GX_FmtTblMask;
                        static const unsigned int ClockOn    = GX_FmtTblIOHi | GX_FmtTblDatLo | GX_FmtTblStbLo | GX_FmtTblMask;
                        static const unsigned int ClockNeg   = GX_FmtTblIOLo | GX_FmtTblDatHi | GX_FmtTblStbLo | GX_FmtTblMask;
                        static const unsigned int ClockPos   = GX_FmtTblIOHi | GX_FmtTblDatHi | GX_FmtTblStbLo | GX_FmtTblMask;
                        static const unsigned int ClockCLo   = GX_FmtTblIOLo | GX_FmtTblDatLo | GX_FmtTblStbLo;
                        static const unsigned int ClockCHi   = GX_FmtTblIOLo | GX_FmtTblDatLo | GX_FmtTblStbHi;
                        static const unsigned int ClockCFl   = GX_FmtTblIOLo | GX_FmtTblDatLo | GX_FmtTblStbMid;
                        static const unsigned int ClockCVa   = GX_FmtTblIOLo | GX_FmtTblDatLo | GX_FmtTblStbVal;
                        if (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) {
                            if (LSSignature & WA_ClockRZ) {
                                if (is_rev_C) 
                                    fmt_data[slot] = gx_SelectFormat(ainfo.AliasData, ClockNeg, ClockPos, ClockOn);	// work around for RevC or lower bug
                                else
                                    fmt_data[slot] = gx_SelectFormat(ainfo.AliasData, ClockOn, ClockPos, ClockOn);
                            }
                            else if (LSSignature & WA_ClockRO)
                                fmt_data[slot] = gx_SelectFormat(ainfo.AliasData, ClockNeg, ClockOn, ClockOn);
                            else if (LSSignature & (WA_ClockRTC | WA_ClockNRZ)) 
                                fmt_data[slot] = gx_SelectFormat(ainfo.AliasData, ClockNeg, ClockPos, ClockOn);
                            else if (LSSignature & WA_ClockCLK) 
                                fmt_data[slot] = gx_SelectFormat(ainfo.AliasData, ClockPos, ClockPos, ClockOn);
                            else if (LSSignature & WA_ClockCLKC)
                                fmt_data[slot] = gx_SelectFormat(ainfo.AliasData, ClockNeg, ClockNeg, ClockOn);
                        }
                        else if (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) {
                            if (ainfo.AliasSource == UTLCCellSupport::AM_SOURCE_PREV)
                                has_dash = true;
                            fmt_data[slot] = ClockOff;
                        }
                        else if (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT)
                            fmt_data[slot] = gx_SelectFormat(ainfo.AliasData, ClockCLo, ClockCHi, ClockCFl, ClockCVa);
                    }
                    else {			// Normal operation
                        switch(ainfo.AliasDirection) {
                        case UTLCCellSupport::AM_DIR_INPUT:
                            if (ainfo.AliasData == 0)
                                fmt_data[slot] = GX_FmtTblIOHi | GX_FmtTblDatLo | GX_FmtTblStbLo | GX_FmtTblMask;
                            else if (ainfo.AliasData == 1)
                                fmt_data[slot] = GX_FmtTblIOHi | GX_FmtTblDatHi | GX_FmtTblStbHi | GX_FmtTblMask;
                            else if (ainfo.AliasData == 256)
                                fmt_data[slot] = GX_FmtTblIOHi | GX_FmtTblDatPrev | GX_FmtTblStbHi | GX_FmtTblMask;
                            break;
                        case UTLCCellSupport::AM_DIR_OUTPUT:
                            if (ainfo.AliasData == 0)
                                fmt_data[slot] = GX_FmtTblIOLo | GX_FmtTblDatPrev | GX_FmtTblStbLo;
                            else if (ainfo.AliasData == 1)
                                fmt_data[slot] = GX_FmtTblIOLo | GX_FmtTblDatPrev | GX_FmtTblStbHi;
                            if (ainfo.AliasData == 256)
                                fmt_data[slot] = GX_FmtTblIOLo | GX_FmtTblDatPrev | GX_FmtTblStbMid;
                            else if (ainfo.AliasData == 257)
                                fmt_data[slot] = GX_FmtTblIOLo | GX_FmtTblDatPrev | GX_FmtTblStbVal;
                            break;
                        case UTLCCellSupport::AM_DIR_MASK:
                            if (ainfo.AliasSource == UTLCCellSupport::AM_SOURCE_PREV)
                                has_dash = true;
                            fmt_data[slot] =  GX_FmtTblIOLo | GX_FmtTblDatPrev | GX_FmtTblStbLo | GX_FmtTblMask;
                            break;
                        case UTLCCellSupport::AM_DIR_BOTH:
                            if (ainfo.AliasData == 0)
                                fmt_data[slot] = GX_FmtTblIOHi | GX_FmtTblDatLo | GX_FmtTblStbLo;
                            else if (ainfo.AliasData == 1)
                                fmt_data[slot] = GX_FmtTblIOHi | GX_FmtTblDatHi | GX_FmtTblStbHi;
                            break;
                        default:
                            break;
                        }
                    }
                }
                else if (has_dash == false) {
                    UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                    if (ainfo.AliasSource == UTLCCellSupport::AM_SOURCE_PREV)
                        has_dash = true;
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
        UTLCCellSupport ccell(*(CCells.begin()));   
        if (ccell.Valid()) {
            char buff[4096];
            sprintf(buff, "\n    WFCell %s %s value %f%s", (const char *)ccell.GetWFCellName(), GetMarkerUserName(GX_Marker(mk), GetClockMode()), (value > 1e-6) ? value * 1e6 : value * 1e9, (value >= 1e-6) ? "us" : "ns");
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
    fprintf(file, "\n%sWaveform Lookup: Drive %d, Compare %d\n", GetIndent(indent+1), WaveformLU.first, WaveformLU.second);
    fprintf(file, "%sDRV = %6d : %s (%s)\n", GetIndent(indent+1), LocalExprIds[DRV],
        MergedExprs[DRV].Valid() ? (const char *)MergedExprs[DRV].GetInputString() : "UTL_VOID", MergedExprs[DRV].Valid() ? (const char *)MergedExprs[DRV].GetDisplayString() : "");
    fprintf(file, "%sIOE = %6d : %s (%s)\n", GetIndent(indent+1), LocalExprIds[IOE],
        MergedExprs[IOE].Valid() ? (const char *)MergedExprs[IOE].GetInputString() : "UTL_VOID", MergedExprs[IOE].Valid() ? (const char *)MergedExprs[IOE].GetDisplayString() : "");
    fprintf(file, "%sSTB = %6d : %s (%s)\n", GetIndent(indent+1), LocalExprIds[STB],
        MergedExprs[STB].Valid() ? (const char *)MergedExprs[STB].GetInputString() : "UTL_VOID", MergedExprs[STB].Valid() ? (const char *)MergedExprs[STB].GetDisplayString() : "");
}

// ***************************************************************************** 
// PinModeRow class

PinModeRow::
PinModeRow(unsigned int id, WFCompiler &parent) : ID(id), Parent(parent), IsDirty(true),
              Mux(PMMUX_NOT_DEFINED), Diff(PMDIF_NOT_DEFINED), Drive(PMDRV_NOT_DEFINED), Compare(PMCMP_NOT_DEFINED), Pins(UTL_VOID), PinSet(),
              Load(PMLD_NOT_DEFINED), PowerMode(HighSpeed), SlewMode(false)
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
	// Look for changes that can cause different resolve of the waveforms
		// Drive change can mean that full waveform resolve is needed
    PINMODE_DRIVE odrive = oPMI.GetDriveMode();
    if (odrive == PMDRV_NOT_DEFINED)
        odrive = PMDRV_PATTERN;		// set it to default value
    if (odrive != Drive)
        return true;
		// Compare change can mean that full waveform resolve is needed
    PINMODE_COMPARE ocompare = oPMI.GetCompareMode();
    if (ocompare == PMCMP_NOT_DEFINED)
        ocompare = PMCMP_PATTERN;
    if (ocompare != Compare)
        return true;
		// Diff change can mean that full waveform resolve is needed
    PINMODE_DIFF odiff = oPMI.GetDiffMode();
    if (odiff == PMDIF_NOT_DEFINED)
        odiff = PMDIF_NONE;
    if (odiff != Diff)
        return true;
		// Clock change can mean that full waveform resolve is needed
    PINMODE_CLOCK oclock = oPMI.GetClockMode();
    if (oclock == PMCLK_NOT_DEFINED)
        oclock = PMCLK_T0;
    if (oclock != Clock)
        return true;
		// PowerMode change
    int oPowerMode = oPMI.GetInstrumentRow(WFCompilerManager::GetHardwareType(), WFCompilerManager::GetPowerModeFieldId());
    if (oPowerMode < 0)
        oPowerMode = HighSpeed;
    if (oPowerMode != PowerMode)
        return true;		
                // SlewMode change
    int slew_mode = oPMI.GetInstrumentRow(WFCompilerManager::GetHardwareType(), WFCompilerManager::GetSlewRateFieldId());
    if (slew_mode < 0)
        slew_mode = SlewRateMax;
    if ((slew_mode == SlewRateMax) && SlewMode)
        return true;
    else if ((slew_mode == SlewRateMin) && (SlewMode == false))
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
	// Validate Mux usage
        Mux = PMI.GetMuxMode();
        if (Mux == PMMUX_NOT_DEFINED)
            Mux = PMMUX_NONE;
        if ((Mux == PMMUX_DUAL) || (Mux == PMMUX_QUAD))  {
            sprintf(buff, "PatternSetup %s, %s: Mux Mode assigned to %s which is not supported on GX digital.", (const char *)Parent.GetParentName(), buff1, 
                (Mux == PMMUX_QUAD) ? "QuadMux" : "DualMux");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

	// All possible Drive usage is valid on GX1
        Drive = PMI.GetDriveMode();
        if (Drive == PMDRV_NOT_DEFINED)
            Drive = PMDRV_PATTERN;

	// Validate Compare usage
        Compare = PMI.GetCompareMode();
        if (Compare == PMCMP_NOT_DEFINED)
            Compare = PMCMP_PATTERN;
        if (Compare == PMCMP_SRC_SYNC) {
            sprintf(buff, "PatternSetup %s, %s: Compare Mode assigned to SourceSync which is not supported on GX digital.", (const char *)Parent.GetParentName(), buff1);
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

	// Validate Load usage
        Load = PMI.GetLoadMode();
        if (Load == PMLD_NOT_DEFINED)
           Load = PMLD_OFF;
        if ((Load == PMLD_ACTIVE_LOAD) || (Load == PMLD_HVTT))  {
            sprintf(buff, "PatternSetup %s, %s: Load Mode assigned to %s which is not supported on GX digital.", (const char *)Parent.GetParentName(), buff1, 
                (Load == PMLD_HVTT) ? "HVTT" : "ActiveLoad");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

	// Validate Clock usage
        bool using_LJC = false;
        Clock = PMI.GetClockMode();
        if (Clock == PMCLK_NOT_DEFINED)
            Clock = PMCLK_T0;
        switch(Clock) {
        case PMCLK_C0_SYNC:
        case PMCLK_C1_SYNC:
        case PMCLK_C2_SYNC:
        case PMCLK_C3_SYNC: {
                sprintf(buff, "PatternSetup %s, %s: Clock Mode assigned to SYNC clock which is not supported on GX digital.", (const char *)Parent.GetParentName(), buff1);
                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
            break;
        case PMCLK_C0_ASYNC:
        case PMCLK_C1_ASYNC:
        case PMCLK_C2_ASYNC:
        case PMCLK_C3_ASYNC:
            using_LJC = true;
            break;
        default:
            break;
        }

	// Validate Diff usage
        Diff = PMI.GetDiffMode();
        if (Diff == PMDIF_NOT_DEFINED)
            Diff = PMDIF_NONE;
        if ((Diff == PMDIF_IN) && (using_LJC == false)) {
            sprintf(buff, "PatternSetup %s, %s: Diff Mode assigned to %s supported only with the Asynchronous Clock option on GX digital.", (const char *)Parent.GetParentName(), buff1,
                "InputDiff");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Diff == PMDIF_BIDIRECT) || (Diff == PMDIF_OUT))  {
            sprintf(buff, "PatternSetup %s, %s: Diff Mode assigned to %s which is not supported on GX digital.", (const char *)Parent.GetParentName(), buff1, 
                (Diff == PMDIF_OUT) ? "OutputDiff" : "BidirectDiff");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
	// Validate PowerMode
	int power_mode = PMI.GetInstrumentRow(WFCompilerManager::GetHardwareType(), WFCompilerManager::GetPowerModeFieldId());
        PowerMode = (power_mode == FastEdge) ? FastEdge : ((power_mode == HighVoltage) ? HighVoltage : HighSpeed);

        // Validate SlewRate
        SlewMode = (PMI.GetInstrumentRow(WFCompilerManager::GetHardwareType(), WFCompilerManager::GetSlewRateFieldId()) == SlewRateMax) ? false : true;
        if (((PowerMode == HighSpeed) || (PowerMode == FastEdge)) && SlewMode) {			// Don't support HISPEED or FASTEDGE with MIN SlewRate
            sprintf(buff, "PatternSetup %s, %s: PowerMode assigned to %s with SlewRate assigned to %s which is not supported on GX digital.", (const char *)Parent.GetParentName(), buff1,
		GetPowerModeName(PowerMode), GetSlewRateName(SlewRateMin));
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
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
        const std::map<int, LTXC::Core::Resource> &all_gx_by_uid = ResAllocatorManager::GetAllGXResourceByUid();
        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
        Core::Resource pmres(ipins.GetFilteredTesterBusResource());
        switch(Drive) {
            case PMDRV_PATTERN:
                pm_res[PM_DrvPat] |= pmres;
                break;
            case PMDRV_LOW:
                pm_res[PM_DrvLow] |= pmres;
                break;
            case PMDRV_HIGH:
                pm_res[PM_DrvHigh] |= pmres;
                break;
            case PMDRV_OFF:
                pm_res[PM_DrvOff] |= pmres;
                break;
            case PMDRV_ON:
                pm_res[PM_DrvOn] |= pmres;
                break;
            default:
                break;
        }
        if (Compare == PMCMP_PATTERN)
            pm_res[PM_CmpPat] |= pmres;
        else
            pm_res[PM_CmpOff] |= pmres;
        switch(Load) {
            case PMLD_OFF:
                pm_res[PM_LdOff] |= pmres;
                break;
            case PMLD_VTT:
                pm_res[PM_LdVtt] |= pmres;
                break;
            case PMLD_RLOAD:
                pm_res[PM_LdRLoad] |= pmres;
                break;
            default:
                break;
        }
        if (PowerMode == HighSpeed)
            pm_res[PM_PwrHS] |= pmres;
        else if (PowerMode == FastEdge)
            pm_res[PM_PwrFE] |= pmres;
        else if (SlewMode == false)
            pm_res[PM_PwrHV] |= pmres;
        else
            pm_res[PM_PwrHVSlew] |= pmres;
        if (Clock == PMCLK_T0)
            pm_res[PM_ClkT0] |= pmres;
        else
            pm_res[PM_ClkLJC] |= pmres;
    }
}


int PinModeRow::
GetPinModeSignature() const
{
// For GX we care about the Clock setting, the Drive mode, the Diff mode, and the Compare mode.
// We set BIT 0 to indicate valid data because zero on the other bits is a valid condition.
// We have 5 bits for Clock to provide up to the possible 16 clocks even though UDIG only
// supports 4 clocks currently. Bit index 15 is available for use. Two bits for 3 power modes.
//  15  14  13  12  11  10  09  08  07  06  05  04  03  02  01  00 
//  ---[SM][ PWRMD][        Clock         ][   Drive  ][ D][ C]  1
    int bits = ((Compare == PMCMP_MASK) ? 2 : 0) | ((Diff == PMDIF_IN) ? 4 : 0) | 1;
    bits |= ((Drive & 0x07) << 3);
    bits |= ((Clock & 0x3F) << 6);
    bits |= ((PowerMode & 0x03) << 12);
    if (SlewMode)
        bits |= (1 << 14);
    return bits;
}


// Return a string representing the user mode setup
std::string PinModeRow::
GetUserDesc() const
{
    char buff[1024];
    sprintf(buff, "Drive %s, Compare %s, Load %s, Clock %s, PowerMode %s, SlewRate %s", (const char *)UTLPinModeInfoSupport::GetPinModeDriveName(Drive),
        (const char *)UTLPinModeInfoSupport::GetPinModeCompareName(Compare), (const char *)UTLPinModeInfoSupport::GetPinModeLoadName(Load),
        (const char *)UTLPinModeInfoSupport::GetPinModeClockName(Clock), GetPowerModeName(PowerMode), SlewMode ? "MIN" : "MAX");
    std::string str = buff;
    if (Clock != PMCLK_T0) {
        str += ", Diff ";
        str += (const char *)(const char *)UTLPinModeInfoSupport::GetPinModeDiffName(Diff);
    }
    return str;
}

bool PinModeRow::
InHSMode() const
{
    return PowerMode == HighSpeed;
}

bool PinModeRow::
InFEMode() const
{
    return PowerMode == FastEdge;
}

bool PinModeRow::
InMaxSlewRate() const
{
    return SlewMode ? false : true;
}

UTL::PINMODE_DRIVE PinModeRow::
GetDriveMode() const
{
    return Drive;
}


void PinModeRow::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sPinModeRow ID 0x%08X, Mux %s, Diff %s, Drive %s, Compare %s, Load %s, Clock %s, PowerMode %s, SlewRate %s\n", 
        GetIndent(indent), ID, (const char *)UTLPinModeInfoSupport::GetPinModeMuxName(Mux), (const char *)UTLPinModeInfoSupport::GetPinModeDiffName(Diff), 
        (const char *)UTLPinModeInfoSupport::GetPinModeDriveName(Drive), (const char *)UTLPinModeInfoSupport::GetPinModeCompareName(Compare), 
        (const char *)UTLPinModeInfoSupport::GetPinModeLoadName(Load), (const char *)UTLPinModeInfoSupport::GetPinModeClockName(Clock), 
        GetPowerModeName(PowerMode), GetSlewRateName(SlewMode ? SlewRateMin : SlewRateMax));
}
