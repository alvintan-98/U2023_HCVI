// ***************************************************************************** 
// XS_WFCompiler.cpp

#include <cinttypes> //32_to_64_porting
#include "XS_WFCompiler.h"
#include "UTLDriver.h"
#include "UTLDigitalSupport.h"
#include "XS_Utilities.h"
#include "UTL_CommonPWT.h"
#include <stdexcept>
#include "rtts_stubs.h"
#include "Vx6_PatternExec.hxx"
#include <limits>

using namespace std;
using namespace XS;
using namespace UTL;
using namespace LTXC;

// ***************************************************************************** 
// Support functions

static unsigned int UTL_NULL_ID = UTLBaseWrapper::InvalidID;
static const int NumPhySegments = 8;
static const double tolerance = 1e-12;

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

const char *XS::GetLSModesName(const LSModes &mode, bool is_hd)
{
    switch(mode) {
        case LS_Off:		return "DriveOff";
        case LS_Low:		return "DriveLow";
        case LS_High:		return "DriveHigh";
        case LS_Pat4:		return (is_hd) ? "D4R0 mode" : "Pattern";
        case LS_Pat3:		return "D3R1 mode";
        case LS_Pat2:		return "D2R2 mode";
        default:
            break;
    }
    return "Unknown";
}

const char *XS::GetMarkerName(int mk)
{
    switch(mk) {
        case tgD1:	return "TGD1";
        case tgD2:	return "TGD2";
        case tgD3:	return "TGD3";
        case tgD4:	return "TGD4";
        case tgR1:	return "TGR1";
        case tgR2:	return "TGR2";
        case tgR3:	return "TGR3";
        case tgR4:	return "TGR4";
        default:	return "NoMarker";
    }
}

const char *XS::GetMarkerUserName(int mk)
{
    switch(mk) {
        case tgD1:	return "D1";
        case tgD2:	return "D2";
        case tgD3:	return "D3";
        case tgD4:	return "D4";
        case tgR1:	return "R1";
        case tgR2:	return "R2";
        case tgR3:	return "R3";
        case tgR4:	return "R4";
        default:	return "??";
    }
}

const char *XS::GetUserEdgeName(MSD_EdgeType etype)
{
    switch(etype) {
        case MSD_ET_DriveData:          return "DriveData";
        case MSD_ET_DriveReturn:        return "DriveReturn";
        case MSD_ET_DrivePrecede:       return "DrivePrecede";
        case MSD_ET_DriveData2:         return "DriveData2";
        case MSD_ET_DriveIOStart:       return "DriveOn";
        case MSD_ET_DriveIOReturn:      return "DriveOff";
        case MSD_ET_CompareIOStart:     return "DriveOff";
        case MSD_ET_CompareIOReturn:    return "DriveOn";
        case MSD_ET_CompareData:        return "CompareData";
        case MSD_ET_CompareClose:       return "CompareClose";
        default:                        return "???";
    }
}

struct xs_TvalSpecs {
    double dr_retrigger;		// event changing retrigger for drive and I/O edges
    double dr_se_retrigger;		// same event retrigger for drive and I/O edges
    double dr_mpw;			// drive minimum retrigger
    double cp_retrigger;		// event changing retrigger for compare
    double cp_se_retrigger;		// same event retrigger for compare
    double cp_mwpw;			// compare minimum retrigger
    double min_per;			// minimum period value
};

const int XS_FX1_Type =  0x1;
const int XS_FX2_Type =  0x2;
const int XS_FXHV_Type = 0x4;
const int XS_FXHS_Type = 0x8;

struct xs_BdTypes_t {
    int Type;
    const char *Name;
};
static xs_BdTypes_t xs_BdTypes[] = {
    { XS_FX1_Type,  "FX1" },
    { XS_FX2_Type,  "FX2" },
    { XS_FXHV_Type, "FXHV" },
    { XS_FXHS_Type, "FXHS" }
};

static int xs_GetXSBoardType(int channel)
{
    if ((channel >= 0) && (channel < 1024)) {
        int bd_type = ev_ts -> UserConfig.FX_BoardChan_Map[channel];
        switch(bd_type) {
            case EVb_PECFX: 	return XS_FX1_Type;
            case EVb_PECFX2:	return XS_FX2_Type;
            case EVb_PECFXHV:	return XS_FXHV_Type;
            case EVb_PECHS:	return XS_FXHS_Type;
            default:
                break;
        }
    }
    return 0;
}

static void xs_SetSpecs(int type, xs_TvalSpecs &specs, bool is_dvm = false)
{
    long double multi = UTLTestProgSupport::GetActivePeriodRatio();
		// default to FX2 / FXHS spec because it it best
    specs.dr_retrigger = 5e-9 * multi;
    specs.dr_se_retrigger = 3.75e-9 * multi;
    specs.dr_mpw = 1e-9;
    specs.cp_retrigger = 5e-9 * multi;
    specs.cp_se_retrigger = 3.75e-9 * multi;
    specs.cp_mwpw = 1e-9;
    specs.min_per = is_dvm ? 5e-9 : 10e-9 * multi;
    if (type & (XS_FX1_Type | XS_FXHV_Type)) {
        specs.cp_retrigger = 5.5e-9 * multi;
        specs.cp_se_retrigger = 5e-9 * multi;
        if (type & XS_FXHV_Type)
            specs.min_per = 20e-9;
    }
}

union xs_lookup_t {
    int Word;
    struct {
        unsigned int SliceIndex : 5;
        unsigned int Pin        : 13;
        unsigned int Mk         : 4;
        unsigned int Wfc        : 2;
        unsigned int Lts        : 8;
    };
    xs_lookup_t(int wd = -1) : Word(wd) { }
    ~xs_lookup_t() { Word = -1; }
    void Set(int si, int pin, int lts, int wfc, int mk) { SliceIndex = si; Pin = pin; Mk = mk; Wfc = wfc; Lts = lts; }
    void Set(int si, int pltsa, int clock) { SliceIndex = si; Lts = pltsa; Pin = 0x1FFF; Mk = clock; Wfc = 0x3; }
    bool IsPeriod() const { return (Pin == 0x1FFF) ? true : false; }
    operator int() const { return Word; };
};

int xs_GetTValSpecs(int pin, xs_TvalSpecs &specs, bool is_dvm = false)
{
    PinML pins = UTL_GetPinMLFromPgid(pin);
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int ret = 0;
    SitesContext scxt(LOADED_SITES_TYPE);	// asserted Loaded sites while in scope
    for (utl_IPinMLIter pi1 = ipins.Begin(); !pi1.End(); ++pi1)
        ret |= xs_GetXSBoardType((*pi1).GetInstance());
    xs_SetSpecs(ret, specs, is_dvm);
    return ret;
}

static int xs_GetDataLevel(UTL_StateType event)
{
    switch(event) {
        case UTL_DR_H:
        case UTL_DR_H_IF1:
        case UTL_DR_H_IFON:
        case UTL_DR_H_IFON_IF1:
        case UTL_DR_SET_H:
        case UTL_DR_SET_H_IF1:		return 1;
        case UTL_DR_L:
        case UTL_DR_L_IF0:
        case UTL_DR_L_IFON:
        case UTL_DR_L_IFON_IF0:
        case UTL_DR_SET_L:
        case UTL_DR_SET_L_IF0:		return 0;
        default:			return -1;
    }
}

struct TransTableUsage_t {
    PinConfig Config;
    WFCompilerManager::TTTypes TransDrive;
    WFCompilerManager::TTTypes TransCompare;
};
TransTableUsage_t xs_TransTableUsage[] = {
    { AllHW, WFCompilerManager::HW_Drive, WFCompilerManager::HW_Compare },
    { AllHD, WFCompilerManager::HD_Drive, WFCompilerManager::HD_Compare }
};
static const int xs_NumTransTableUsage = sizeof(xs_TransTableUsage) / sizeof(xs_TransTableUsage[0]);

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
// XSCellRecord struct

XSCellRecord::
XSCellRecord() : WFTAliasGroup(-1), AliasUsage(0), WFRowId(-1), LSBits(0)
{
}

void XSCellRecord::
Set(int aliasgroup, unsigned int wftref, int wfrowid, int lsbits)
{
    WFTAliasGroupId wgi(wftref, aliasgroup);
    WFTAliasGroup = (int)wgi;
    WFRowId = wfrowid;
    LSBits = lsbits;
}

XSCellRecord &XSCellRecord::
operator=(const XSCellRecord &ot)
{
    WFTAliasGroup = ot.WFTAliasGroup;
    AliasUsage = ot.AliasUsage;
    WFRowId = ot.WFRowId;
    LSBits = ot.LSBits;
    return *this;
}

bool XSCellRecord::
operator==(const XSCellRecord &ot) const
{
    return ((WFTAliasGroup == ot.WFTAliasGroup) && (AliasUsage == ot.AliasUsage) && (WFRowId == ot.WFRowId) && (LSBits == ot.LSBits)) ? true : false;
}

bool XSCellRecord::
operator!=(const XSCellRecord &ot) const
{
    return ((*this) == ot) ? false : true;
}

void XSCellRecord::
Zap()
{
    WFTAliasGroup = -1;
    AliasUsage = 0;
    WFRowId = -1;
    LSBits = 0;
}

bool XSCellRecord::
Valid() const
{
    return (AliasUsage == 0) ? false : true;
}

PinConfig XSCellRecord::
GetConfig() const
{
    return PinConfig(LSBits & AllPinConfig);
}

// ***************************************************************************** 
// WavesetId class

static const int WSDataMask = 0x000001FF;
static const int WSDirMask  = 0x00000E00;
static const int WSWFTMask  = 0xFFFFF000;

static const unsigned int WSInitData = WSDataMask | WSWFTMask;

WavesetId::
WavesetId() : Word(WSInitData)
{
}

WavesetId::
WavesetId(unsigned int info) : Word(info)
{
}

WavesetId::
WavesetId(int wftagid, int data, int direction) : Word(WSInitData)
{
    SetWFTAliasGroupId(wftagid);
    SetData(data);
    SetDirection(direction);
}

WavesetId::
WavesetId(const WavesetId &ot) : Word(ot.Word)
{
}

WavesetId::
~WavesetId()
{
    Zap();
}

WavesetId &WavesetId::
operator=(const WavesetId &ot)
{
    Word = ot.Word;
    return *this;
}

WavesetId::
operator unsigned int() const
{
    return Word;
}

bool WavesetId::
operator==(const WavesetId &ot) const
{
    return (Word == ot.Word) ? true : false;
}

bool WavesetId::
operator!=(const WavesetId &ot) const
{
    return (Word == ot.Word) ? false : true;
}

void WavesetId::
SetData(int data)
{
	// We support the first 4 data bits of the 8 available in the AliasMap which means we 
	// want bits 0 - 3, bits 8 - 11. Bit 9 is there so we can carry a data of -1 through.
    int data2 = (data < 0) ? WSDataMask : (data & 0xF) | ((data >> 4) & 0xF0);
    Word = (Word & ~WSDataMask) | (data2 & WSDataMask);
}

void WavesetId::
SetDirection(int dir)
{
    Word = (Word & ~WSDirMask) | ((dir << 9) & WSDirMask);
}

void WavesetId::
SetWFTAliasGroupId(int wftagid)
{
    Word = (Word & ~WSWFTMask) | ((wftagid << 12) & WSWFTMask);
}

int WavesetId::
GetData() const
{
    int data = Word & WSDataMask;
    return (data == WSDataMask) ? -1 : (data & 0xF) | ((data & 0xF0) << 4);
}

int WavesetId::
GetDirection() const
{
    return (Word & WSDirMask) >> 9;
}

int WavesetId::
GetWFTAliasGroupId() const
{
    return ((Word & WSWFTMask) == WSWFTMask) ? -1 : (Word & WSWFTMask) >> 12;
}

int WavesetId::
GetDataAndDirection() const
{
    return Word & (WSDataMask | WSDirMask);
}



bool WavesetId::
SameDataAndDirection(const WavesetId &ot) const
{
    return ((Word & (WSDataMask | WSDirMask)) == (ot.Word & (WSDataMask | WSDirMask))) ? true : false;
}




bool WavesetId::
Valid() const
{
    return (((Word & WSWFTMask) == WSWFTMask) || ((Word & WSDirMask) == 0)) ? false : true;
}

void WavesetId::
Zap()
{
    Word = WSInitData;
}



// ***************************************************************************** 
// XSWavesetInfo struct

XSWavesetInfo::
XSWavesetInfo() : Waveset(), GCells(), Flags(0)
{
}

bool XSWavesetInfo::
operator==(const XSWavesetInfo &ot) const
{
    return ((Waveset == ot.Waveset) && (Flags == ot.Flags) && (GCells == ot.GCells)) ? true : false;
}

bool XSWavesetInfo::
operator!=(const XSWavesetInfo &ot) const
{
    return ((Waveset == ot.Waveset) && (Flags == ot.Flags) && (GCells == ot.GCells)) ? false : true;
}

void XSWavesetInfo::
Zap()
{
    Waveset.Zap();
    GCells.clear();
    Flags = 0;
}

bool XSWavesetInfo::
Valid() const
{
    return (Waveset.Valid() && (GCells.size() > 0)) ? true : false;
}

// ***************************************************************************** 
// WFCompilerManager class

std::vector<WFCompiler *>& WFCompilerManager::GetWFComps()
{
    // Array of WFCompilers indexed by GetID() of UTLWFCompilerSupport
    static std::vector<WFCompiler *> *WFComps = new std::vector<WFCompiler *>();
    return *WFComps;
}

std::vector<UTL_WaveformLib *> &WFCompilerManager::GetTranslationTables()
{
    // Array of Translation Tables, drive and compare
    static std::vector<UTL_WaveformLib *> *TranslationTables = new std::vector<UTL_WaveformLib *>();
    return *TranslationTables;
}
	// representative hardware type ids
std::vector<int> WFCompilerManager::HardwareTypes;
	// Translation table names
std::vector<std::string> WFCompilerManager::TransTableNames;                  

WFCompilerManager::
WFCompilerManager() : ActiveWFCompiler(NULL)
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
            if (id >= GetWFComps().size())
                GetWFComps().resize(id + 1, NULL);
            if (GetWFComps()[id] == NULL)
                GetWFComps()[id] = new WFCompiler(id);
            return GetWFComps()[id];
        }
        if (id < GetWFComps().size())
            return GetWFComps()[id];
    }
    return NULL;
}
 
// interface to events, will create WFCompiler as needed 
bool WFCompilerManager::
ProcessEvent(unsigned int id, UTL_WFC_EXEC_EVENTS event, int data1, intptr_t data2)
{
    if (id != UTLBaseWrapper::InvalidID) {
        if (id >= GetWFComps().size())
            GetWFComps().resize(id + 1, NULL);
        if (GetWFComps()[id] == NULL)
            GetWFComps()[id] = new WFCompiler(id);
        if ((event >= UTL_WFC_RESOLVE_EVENT) && (event < UTL_WFC_CARRY_EVENT))
            ActiveWFCompiler = GetWFComps()[id];
        return GetWFComps()[id] -> ProcessEvent(event, data1, data2);
    }
    return false;
}

// Access to Active WFCompiler 
WFCompiler *WFCompilerManager::
GetActiveWFCompiler() const
{
    return ActiveWFCompiler;
}

void WFCompilerManager::
RemoveWFCompiler(unsigned int id)
{
    if (id < GetWFComps().size())
        GetWFComps()[id] = NULL;
}

// singleton access 
WFCompilerManager *WFCompilerManager::
instance()
{
    // Array of managers, one per ConcurrentTest section 
    static std::vector<WFCompilerManager *> &Mgrs = *(new std::vector<WFCompilerManager *>); 

    int section = UTLRuntimeSupport::GetActiveSection();
    if (section < 0)
        section = 0;				// can be -1 on non concurrent configs
    if (section >= Mgrs.size())
        Mgrs.resize(section + 1);
    if (Mgrs[section] == NULL)
        Mgrs[section] = new WFCompilerManager();
    return Mgrs[section];
}

// ***************************************************************************** 
// WFCompiler class

WFCompiler::
WFCompiler(unsigned int id) : ID(id), WFCompId(-1), TransactionCount(0), Slices(), PinConfigs(), BoardSlice(), PMRows(), PMRowByPgid(), LSAttrs(), HWFX2Pins(), T0ExprId(-1), IsHWMS(false), HasRealPins(false), MuxPartners()
				
{
    ResAllocator *RA = GetResourceAllocator();
    if (RA != NULL)
        WFCompId = RA -> SubmitWFCompiler(*this);
}

WFCompiler::
~WFCompiler()
{
    UTLWFCompilerSupport wfcomp(ID);
    if ((T0ExprId >= 0) && wfcomp.Valid()) {
        wfcomp.DeleteLocalExpression(T0ExprId);
        T0ExprId = -1;
    }
    int ii = 0;
    for (ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            delete Slices[ii];
    Slices.clear();
    for (ii = 0; ii < PMRows.size(); ii++)
        if (PMRows[ii] != NULL)
            delete PMRows[ii];
    ClearLSSS();
    PMRows.clear();
    PMRowByPgid.clear();
    ResAllocator *RA = GetResourceAllocator();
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
    return PinConfigs.size();
}

bool WFCompiler::
IsValidPgid(int pin) const
{
    if ((pin >= 0) && (pin < PinConfigs.size()))
        if (PinConfigs[pin] >= 0)
            return true;
    return false;
}

PinConfig WFCompiler::
GetPinConfig(int pin) const
{
    if ((pin >= 0) && (pin < PinConfigs.size()))
        return PinConfigs[pin];
    return NoPinConfig;
}

// Execute WFCompiler event 
bool WFCompiler::
ProcessEvent(UTL_WFC_EXEC_EVENTS event, int data1, intptr_t data2)
{
    try {
        switch(event) {
        case UTL_WFC_RESOLVE_EVENT:    return Resolve(data1 == 1 ? true : false);
	case UTL_WFC_POST_RESOLVE_EVENT: return PostResolve(data1 == 1 ? true : false);	
        case UTL_WFC_COMPILE_EVENT:    return HasRealPins ? Compile(data1 == 1 ? true : false) : true;
        case UTL_WFC_EXECUTE_EVENT:    return HasRealPins ? Execute() : true;
        case UTL_WFC_CARRY_EVENT:      return true;		// Presently we do not do anything on a Carry event
        case UTL_WFC_PINMODE_LOAD_EVENT: return HasRealPins ? ExecutePinModes(false) : true;
        case UTL_WFC_TESTPIN_EVENT:    return HasRealPins ? ProcessTestPins() : true;
        case UTL_WFC_REPORT_EVENT:     return HasRealPins ? CompileInfo(data1) : true;
        case UTL_WFC_VALIDATE_EVENT:   return HasRealPins ? TimingValidate((data1 >= 0) ? data1 : 0, (data2 == 0) ? false : true) : true;
        case UTL_WFC_DEBUG_DUMP:       
            if (HasRealPins)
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

// Calculate hw_mode and submit to resource allocator. 
bool WFCompiler::
PreResolve()
{ 
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
	// Check for a change in PinConfigs
        utl_HWAttr XS_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins();
        std::vector<int> pgids;
        int max_pgid = -1;
        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        ipins.SetFilter(XS_hwtypes);
        int numPins = ipins.GetNumPins();
        int numSites = 0;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(numSites);
        for (int pinIndex=0; pinIndex < numPins; ++pinIndex) {
            const utl_PinSRec ipinSRec = ipins.GetFilteredPinRec(sites[0], pinIndex);
            if (ipinSRec.Valid()) {
                int pgid = ipinSRec.GetPgid();
                pgids.push_back(pgid);
                if (pgid > max_pgid)
                    max_pgid = pgid;
            }
        }
	// Check for a change in Slices
        int slice_index = 0, ii = 0, nslices = 0;
	bool need_rebuild = false;
	
        UTLDigitalSliceIter it1 = wfcomp.GetDigitalSliceIter(); 
        for (it1.Begin(); !it1.End(); ++it1)
            nslices++;
        std::vector<WFCompilerSlice *>tslices(nslices);
        for (it1.Begin(); !it1.End(); ++it1) {
            UTLDigitalSlice slice = *it1;
            for (ii = 0; ii < Slices.size(); ii++) {
                if ((Slices[ii] != NULL) && (Slices[ii] -> GetSlice() == slice)) {
                    if (slice_index != ii) {		// Atomic change, delete slice and start again
                        delete Slices[ii];
                        Slices[ii] = NULL;
                        need_rebuild = true;
                    }
                    else {
                        tslices[slice_index] = Slices[ii];
                        Slices[ii] = NULL;
                    }
                    break;
                }
            }
            if (tslices[slice_index] == NULL) {
                tslices[slice_index] = new WFCompilerSlice(*this, slice_index, slice);
                need_rebuild = true;
            }
            slice_index++;
        }
        for (ii = 0; ii < Slices.size(); ii++) {	// clean out any deleted slices
            if (Slices[ii] != NULL) {
                delete Slices[ii];
                need_rebuild = true;
            }
        }
        Slices.clear();
        Slices = tslices;
	//
        if (need_rebuild)
            RebuildBoardInfo();
	
        for (ii = 0; ii < pgids.size(); ii++) {
            int pin = pgids[ii];
            WFCHWModes hw_mode = CalculateHWMode(pin);
	    UTLDigitalSlice slice = wfcomp.GetPinContext(pin);	    
	    int slice_index = FindSliceIndex(slice);
	    if (slice_index >= 0) {
	        ResAllocatorSlice *RAS = Slices[slice_index] -> GetResourceAllocator();
                if (RAS != NULL) 
                    RAS -> SubmitHWMode(pin, wfcomp, hw_mode);		
            }	    
        }
	return status;
    }
    return false;
}

// Task under RESOLVE event 
bool WFCompiler::
Resolve(bool need_update)
{
    bool status = true;
    if (need_update) {
        if (PreResolve() == false)
            status = false;
    }
    return status;
}

// Task under POST_RESOLVE event 
bool WFCompiler::
PostResolve(bool need_update)
{ 
    bool status = true;
    if (ResolveHWMode() == false)
        status = false;
    if (need_update) {
        if (SetupWFCompiler() == false)
            status = false;
        if (HasRealPins == false)
            return true;			// No pins, should not participate
        if (ResolvePinModes() == false)
            status = false;
    }
    for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
        if (Slices[slice_index] -> Resolve(need_update) == false)
            status = false;
    if (status == false) {
        UTLWFCompilerSupport wfcomp(ID);
        wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
    }
    return status;
}

// Task under COMPILE event 
bool WFCompiler::
Compile(bool need_update)
{
    bool status = false;
    ResAllocator *RA = GetResourceAllocator();
    if ((RA != NULL) && RA -> ExecPrep()) {
        status = true;
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if (Slices[slice_index] -> Compile(need_update) == false)
                status = false;
    }
    if (status == false) {
        UTLWFCompilerSupport wfcomp(ID);
        wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
    }
    return status;
}

// Task under EXECUTE event 
bool WFCompiler::
Execute()
{
    bool status = true;
    ResAllocator *RA = GetResourceAllocator();
    if ((RA != NULL) && RA -> Execute(WFCompId)) {
        ev_PT_load_bytes_h(0, EV_DOMAIN_CONTEXT, ID, 0, 0, NULL, 0);		// Sets up the segment context
        if (ExecutePinModes() == false)
            status = false;
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if (Slices[slice_index] -> Execute() == false)
                status = false;
    }
    if (status == false) {
        UTLWFCompilerSupport wfcomp(ID);
        wfcomp.SetFailStatus(WFCompilerManager::GetHardwareType());
    }
    return status;
}

extern void ev_PT_set_care_pins(const utl_IPinML &pins);        // defined in FX1_ev_pt_load_attr.cxx

// Task under TestPins event 
bool WFCompiler::
ProcessTestPins()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid() && (PinConfigs.size() > 0)) {
        bool status = true;
	// Enable the care pins
        PinML pins = wfcomp.GetCachedTestPins();
        if (pins.Valid()) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            ev_PT_set_care_pins(ipins);
        }
        return status;
    }
    return false;
}

// Task under Compile Info event 
bool WFCompiler::
CompileInfo(int pgid) const
{
    bool status = true;
    if (PinConfigs.size() > 0) {
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if (Slices[slice_index] -> CompileInfo(Slices.size(), pgid) == false)
                status = false;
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
    if (wfcomp.Valid() && (PinConfigs.size() > 0)) {
        if (show_header) {
            int mask = 0, num_types = 0;
            SitesContext scxt(LOADED_SITES_TYPE);	// asserted Loaded sites while in scope
		// Figure out board 
            for (int pin = 0; pin < PinConfigs.size(); pin++) {
                if (PinConfigs[pin] > NoPinConfig) {
                    PinML pins = UTL_GetPinMLFromPgid(pin);
                    utl_IPinML ipins = UTL_GetInternalPinML(pins);
                    for (utl_IPinMLIter pi1 = ipins.Begin(); !pi1.End(); ++pi1) {
                        int bd_type = xs_GetXSBoardType((*pi1).GetInstance());
                        if (bd_type != 0) {
                            if ((mask & bd_type) == 0)
                                num_types++;
                            mask |= bd_type;
                        }
                    }
                }
            }
            if (num_types == 0)
                return true;			// no pins configured for this WFCompiler
            std::vector<xs_TvalSpecs> specs(EV_DIM(xs_BdTypes));
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    xs_SetSpecs(xs_BdTypes[ii].Type, specs[ii]);
            fprintf(stdout, "%sX-Series Timing Validate checks for the following retrigger and pulse width violations:\n", GetIndent(indent));
            fprintf(stdout, "%s          %32s   %2s", GetIndent(indent), "  ", " ");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %-11s ", xs_BdTypes[ii].Name);
            fprintf(stdout, "\n%s          |-------------------------------|  --", GetIndent(indent));
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "  |-----------|");
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Drive Retrigger");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].dr_retrigger * 1e9);
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Drive Retrigger (same event)");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].dr_se_retrigger * 1e9);
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Drive Pulse Width");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].dr_mpw * 1e9);
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Compare Retrigger");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].cp_retrigger * 1e9);
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Compare Retrigger (same event)");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].cp_se_retrigger * 1e9);
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Compare Window Width");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].cp_mwpw * 1e9);
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Period Value (SVM)");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].min_per * 1e9);
            fprintf(stdout, "\n%s          %32s   < ", GetIndent(indent), "Period Value (DVM)");
            for (int ii = 0; ii < EV_DIM(xs_BdTypes); ii++)
                if (mask & xs_BdTypes[ii].Type)
                    fprintf(stdout, "   %9fns ", specs[ii].min_per * 5e8);
	    fprintf(stdout, "\n%s          %32s   :   Undefined Pin-Driver IO", GetIndent(indent), "IO Control");	    
            fprintf(stdout, "\n\n");
        }
        for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
            if (Slices[slice_index] -> TimingValidate(indent) == false)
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
    if (PinConfigs.size() == 0)
        return;
    fprintf(file, "%sWFCompiler for %s (%d), RA WFCompId %d, NumPgids %lu, Num Slices %lu\n", 
        GetIndent(indent), (const char *)wfcomp.GetParentName(), ID, WFCompId, PinConfigs.size(), Slices.size());
    std::map<unsigned int, XS::SegmentInfo *>::iterator it1 = ResAllocatorManager::GetPSSegmentDB().find(ID);
    if ((it1 != ResAllocatorManager::GetNSSegmentDB().end()) && (it1 -> second != NULL)) {
        unsigned int ps_segid = ResAllocatorManager::GetSetupSegId(ID);
        std::string idstr = it1 -> second -> IdStr(ps_segid);
        fprintf(file, "%sOverall Pattern Setup SegId 0x%08X (%s)\n", GetIndent(indent+1), ps_segid, idstr.c_str());
        for (int si = 0; si < Slices.size(); si++) {
            UTLDigitalSlice slice = Slices[si] -> GetSlice();
            unsigned int sl_segid = ResAllocatorManager::GetSetupSegId(ID, slice);
            idstr = it1 -> second -> IdStr(sl_segid);
            fprintf(file, "%sDomainId %d, DataRatio %d: Slice SegId 0x%08X (%s)\n", GetIndent(indent+2), slice.GetDomainId(), slice.GetDataRatio(), sl_segid, idstr.c_str());
        }
        std::vector<unsigned int> seg_ids;
        std::vector<std::set<int> > boards;
        it1 -> second -> StuffSegmentInfo(seg_ids, boards);
        fprintf(file, "%sNumber of hardware segments used = %lu\n", GetIndent(indent+1), seg_ids.size());
        for (int ii = 0; ii < seg_ids.size(); ii++) {
            if (seg_ids[ii] != UTL_NULL_ID) {
                idstr = it1 -> second -> IdStr(seg_ids[ii]);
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
    for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
        Slices[slice_index] -> DebugDump(file, indent+1);
    for (int ii = 0; ii < PMRows.size(); ii++) {
        if (PMRows[ii] != NULL) {
            fprintf(file, "%sPinMode Row %d:\n", GetIndent(indent+1), ii);
            PMRows[ii] -> DebugDump(file, indent+2);
        }
    }
    // Dump the LTSA Manager dump as part of WFCompiler (till it has its own path for DebugDump())
    ResAllocator *RA = GetResourceAllocator();
    if (RA != NULL) {
        RA->DebugDump(file, indent);
    }
}

// Resource Manager that represents my data 
ResAllocator *WFCompiler::
GetResourceAllocator() const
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

// Return LS attribute for specified pin. Will fault if the
// pin is not within 0 >= pin < NumPgids.
Vx6_Attr &WFCompiler::
GetLSAttr(int pin) const
{
    if ((pin >= 0) && (pin < LSAttrs.size()))
        return ((WFCompiler *)this) -> LSAttrs[pin];
    throw std::runtime_error("Internal issue 1 in XS::WFCompiler::GetAttr"); 
}

// Return a XS specific signature of the PinMode usage
int WFCompiler::
GetPinModeSignature(int pin) const
{
    if ((pin >= 0) && (pin < PMRowByPgid.size())) {
        int index = PMRowByPgid[pin];
        if ((index >= 0) && (index < PMRows.size()) && (PMRows[index] != NULL)) {
            int lsbit_union = 0;
            for (int sl = 0; sl < Slices.size(); sl++)
                if (Slices[sl] != NULL)
                    lsbit_union |= Slices[sl] -> GetLSBitUnion(pin);
            return PMRows[index] -> GetPinModeSignature(PinConfigs[pin]) | (lsbit_union << 14); 
        }
    }
    return 0;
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

// Unit test access to PinModeRows
int WFCompiler::
GetPinModeRowIndex(int pin) const
{
    if ((pin >= 0) && (pin < PMRowByPgid.size()))
        return PMRowByPgid[pin];
    return -1;
}

// return PatternSetup name 
const char *WFCompiler::
GetParentName() const
{
    static std::string rval; // persistent string that we can return a pointer to

    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid())
        rval = (const char *)wfcomp.GetParentName();
    else
        rval = "Unknown";
    return rval.c_str();
}

extern bool LtxUnitTestProgram;

// Initial setup and incremental update of WFCompiler structure 
bool WFCompiler::
SetupWFCompiler()
{
    UTLWFCompilerSupport wfcomp(ID);
    UTLDigitalSetupSupport digsetup(ID);
    if (wfcomp.Valid() && digsetup.Valid()) {
        bool status = true;
        bool need_rebuild = false;
	// Resolve and validate global attributes
        bool hwms = digsetup.HasHardwareMultisite();
        if (hwms != IsHWMS) {
            need_rebuild = true;
            IsHWMS = hwms;
        }
        if (ValidatePinUsage(need_rebuild) == false)
            status = false;
        if (HasRealPins == false)
            return true;
        if ((wfcomp.GetNumDigitalSlices() > 1) && (LtxUnitTestProgram == false)) {		// Indicates either multiple DataRatio or MTD which are currently not supported
            char buff[4096];
            if (wfcomp.GetNumDomains() > 1)		// MTD
                sprintf(buff, "PatternSetup %s is configured to use the\nMultiple Time Domains feature which is not supported on X-Series. Cannot continue.", (const char *)wfcomp.GetParentName());
            else
                sprintf(buff, "PatternSetup %s is configured to use multiple\nData Ratios which is not supported on X-Series. Cannot continue.", (const char *)wfcomp.GetParentName());
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
            return false;
        }
        bool pinmode_changed = ResyncPinModes();	// Resync the PinMode arrays
	// Validate PinMode usage
        int ii = 0, slice_index = 0;
        for (ii = 0; ii < PMRows.size(); ii++)
            if ((PMRows[ii] != NULL) && (PMRows[ii] -> Validate() == false))
                status = false;
        if (status) {
            std::map<int, int> ChToPin;
            PinML Pins = wfcomp.GetPins();
            utl_IPinML ipins = UTL_GetInternalPinML(Pins);
            ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
            utl_IPinMLIter pi1;
            for (pi1 = ipins.Begin(); !pi1.End(); ++pi1)
                ChToPin[(*pi1).GetInstance()] = (*pi1).GetPgid();
            MuxPartners.clear();
            MuxPartners.resize(PinConfigs.size(), -1);
            for (ii = 0; ii < PinConfigs.size(); ii++) {
                if (PinConfigs[ii] >= 0) {
                    const PinModeRow *pmrow = GetPinModeRow(ii);
                    if ((pmrow != NULL) && (pmrow -> IsMux())) {
                        utl_IPinML ipinml = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(ii));
                        int channel = ipinml.GetPinRec(*(LoadedSites.Begin()), 0).GetInstance();
                        int partner = (channel & 0xFFFFFE) | (~channel & 1);
                        MuxPartners[ii] = ChToPin[partner];
                    }
                }   
            }
        }

	// Call the Slices to setup
	if (status)
            for (slice_index = 0; slice_index < Slices.size(); slice_index++)
                if (Slices[slice_index] -> SetupWFCompiler() == false)
                    status = false;
        if (status)
            ResAllocatorManager::ConfigurePatSetup(ID);
        return status;
    }
    return false;
}

bool WFCompiler::
ValidatePinUsage(bool &need_rebuild)
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        int ii = 0, slice_index = 0;
	// Check for a change in PinConfigs
        utl_HWAttr XS_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins();
        std::vector<int> pgids;
        int max_pgid = -1;
        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        ipins.SetFilter(XS_hwtypes);
        utl_IPinMLIter pi1;
        HasRealPins = false;
        for (pi1 = ipins.Begin(); !pi1.End(); ++pi1) {
            if ((*pi1).GetResource() >= 0) {
                HasRealPins = true;
                break;
            }
        }
        int numPins = ipins.GetNumPins();
        int numSites = 0;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(numSites);
        for (int pinIndex=0; pinIndex < numPins; ++pinIndex) {
            const utl_PinSRec ipinSRec = ipins.GetFilteredPinRec(sites[0], pinIndex);
            if (ipinSRec.Valid()) {
                int pgid = ipinSRec.GetPgid();
                pgids.push_back(pgid);
                if (pgid > max_pgid)
                    max_pgid = pgid;
            }
        }
        std::vector<PinConfig> vpins(max_pgid + 1, BadPinConfig);
        utl_HWAttr hwtypes = WFCompilerManager::GetHardwareTypes();
        HWFX2Pins.Erase();
        std::map<int, std::set<int> > SlotSites;
        std::set<int> Sites;
        for (ii = 0; ii < pgids.size(); ii++) {
            int pin = pgids[ii];
            vpins[pin] = NoPinConfig;
            WFCHWModes hw_mode = GlobalHWModesMap[pin];
            PinML pins = UTL_GetPinMLFromPgid(pin);
            ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(hwtypes);
            bool has_FX2_in_HW_mode = false;
            for (pi1 = ipins.Begin(); !pi1.End(); ++pi1) {
		int channel = (*pi1).GetInstance();
                int base_slot = ((*pi1).GetInstance() / PINS_PER_PE) & 0x1F;
                int site = (*pi1).GetSite();
                SlotSites[base_slot].insert(site);
                Sites.insert(site);
                if (ev_ts -> UserConfig.FXSlot32ModeChanMap[base_slot])
                    vpins[pin] = PinConfig(vpins[pin] | ((hw_mode == MSD_HW) ? MSDHD : DIGHD));
                else {
                    vpins[pin] = PinConfig(vpins[pin] | ((hw_mode == MSD_HW) ? MSDHW : DIGHW));
			// The FX2 PatGen has an issue with TGR3 & TGR4 when in HW mode
                    if ((ev_ts -> UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2) || (ev_ts -> UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS))
                        has_FX2_in_HW_mode = true;
                }
            }
            if (has_FX2_in_HW_mode)
                HWFX2Pins += pins;
// fprintf(stdout, "Pin %s: PinConfig = 0x%X\n", (const char *)UTL_GetPinMFromPgid(pin).GetName(), vpins[pin]);
        }
        if (IsHWMS) {			// check the pin map and site count is correct for HWMS
            if (Sites.size() > NumPhySegments) {
                char buff[8192];
                sprintf(buff, "PatternSetup %s is configured to use PerSite feature with %lu sites.\nThe FX digital supports this feature up to %d sites.  Cannot continue.", (const char *)wfcomp.GetParentName(), Sites.size(), NumPhySegments);
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
                status = false;
            }
            std::string mbs;
            for (auto it1 = SlotSites.begin(); it1 != SlotSites.end(); ++it1) {
                if (it1 -> second.size() > 1) {
                    static int BdToSlot[] = { 16, 18, 15, 19, 14, 20, 13, 21, 48, 50, 47, 51, 46, 52, 45, 53, 80, 82, 79, 83, 78, 84, 77, 85, 112, 114, 111, 115, 110, 116, 109, 117 };
                    std::string str1;
                    for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2) {
                        char buffx[32];
                        sprintf(buffx, "%s%d", str1.empty() ? "" : ", ", *it2);
                        str1 += buffx;
                    }
                    char str[128];
                    sprintf(str, "\nSlot%d - Sites %s.", BdToSlot[it1 -> first], str1.c_str());
                    mbs += str;
                }
            }
            if (mbs.size() > 0) {
                char buff[8192];
                sprintf(buff, "PatternSetup %s is configured to use PerSite feature but each FX board must resolve to a single site:%s Cannot continue.", (const char *)wfcomp.GetParentName(), mbs.c_str());
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
                status = false;
            }
        }
        int npgids = max_pgid + 1;
        if ((PinConfigs.size() != npgids) || (PinConfigs != vpins)) {
            need_rebuild = true;
            PinConfigs = vpins;
            LSAttrs.clear();
            LSAttrs.resize(PinConfigs.size());
            for (ii = 0; ii < PinConfigs.size(); ii++) {
                if (PinConfigs[ii] >= 0) {
                    LSAttrs[ii].VAttrType(TRUE);
                    if (PinConfigs[ii] & MSDWD)
                        LSAttrs[ii].AttrType(AttrMSD);
                    else if (PinConfigs[ii] & DIGWD)
                        LSAttrs[ii].AttrType(AttrNorm);
                }
                else
                    LSAttrs[ii].VAttrType(FALSE);
            }
        }
        return status;
    }
    return false;
}

bool WFCompiler::
RebuildBoardInfo()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        utl_HWAttr XS_hwtypes = WFCompilerManager::GetHardwareTypes();
        BoardSlice.clear();
        BoardSlice.resize(60 * 3, -1);			// 60 slots times 3 segments per board
        int slice_index;
        for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
            const UTLDigitalSlice &slice = Slices[slice_index] -> GetSlice();
            PinML SPins = wfcomp.GetPins(slice);
            utl_IPinML iSPins = UTL_GetInternalPinML(SPins);
            iSPins.SetFilter(XS_hwtypes);
            int npins = iSPins.GetNumPins();
            int nsites = 0;
            const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
            for (int ii = 0; ii < npins; ii++) {
                for (int si = 0; si < nsites; si++) {
                    const utl_PinSRec rec = iSPins.GetFilteredPinRec(sites[si], ii);
                    if (rec.GetResource() >= 0) {
                        int slot = rec.GetBoardSlot();
                        int chan = rec.GetBoardChannel();
                        int seg = chan >> 6;		// 64 channels per segment
                        int seg_index = (slot * 3) + seg;
                        int ret_index = SetBoardSlice(seg_index, slice_index);
                        if (ret_index != slice_index) {
                            char buff[1024];
                            sprintf(buff, "PatternSetup %s, Domain %s, DataRatio %d: Pin %s, Site %d is assigned to slot %d, channel %d. Slot %d, channels %d to %d are already used by Domain %s, DataRatio %d",
                                (const char *)wfcomp.GetParentName(), Slices[slice_index] -> GetDomainName(), Slices[slice_index] -> GetSlice().GetDataRatio(),
                                (const char *)SPins[ii].GetName(), sites[si], slot, chan, slot, chan & ~0x3F, (chan & ~0x3F) + 63,
                                Slices[ret_index] -> GetDomainName(), Slices[ret_index] -> GetSlice().GetDataRatio());
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
            }
        }
        if (status) {
            int nsites = 0;
            const SITE *sites = UTL_SiteInfo::GetLoadedSites(nsites);
            ev_VSegmentInfo_struct slice_cxt;
            slice_cxt.Clear();
            std::vector<ev_SegmentConfig> ConfigArray(Slices.size());
            PSeqBoardsPerSiteSegment *BdArray = new PSeqBoardsPerSiteSegment[nsites * Slices.size()];
            Adapterboard adapt = TestProg.GetActiveAdapterboard();
            for (slice_index = 0; slice_index < Slices.size(); slice_index++) {
                ConfigArray[slice_index].Clear();
                const UTLDigitalSlice &slice = Slices[slice_index] -> GetSlice();
                int slice_id = (int)slice;
                slice_cxt.SetSegment(slice_id);
                PinML SPins = (Slices.size() > 1) ? wfcomp.GetPins(slice) : adapt.GetPinList();	// Get all digital pins for any domain 0 configurations so they all look the same
                utl_IPinML iSPins = UTL_GetInternalPinML(SPins);
                iSPins.SetFilter(XS_hwtypes);
                std::vector<int> chans;
                int npins = iSPins.GetNumPins();
                for (int ii = 0; ii < npins; ii++) {
                    for (int si = 0; si < nsites; si++) {
                        BdArray[(slice_index * nsites) + si].Init(ID, sites[si], slice_id);
                        const utl_PinSRec rec = iSPins.GetFilteredPinRec(sites[si], ii);
                        if (rec.GetResource() >= 0) {
                            int chan = rec.GetInstance();
                            chans.push_back(chan);
                            BdArray[(slice_index * nsites) + si].SetBoardUsedForTCh(chan);
                        }
                    }
                }
                ConfigArray[slice_index].SetData(&(chans[0]), chans.size(), slice_id);
            }
		// Setup cxt board information
            ev_PT_load_bytes_h(0, EV_BOARD_CONFIG, ID, 0, 0, (void *)(ConfigArray.empty() ? 0 : &(ConfigArray[0])), ConfigArray.size() * sizeof(ev_SegmentConfig));
 		// Setup cxt 
            ev_PT_load_bytes_h(0, EV_DOMAIN_CONTEXT, ID, 0, 0, (void *)&slice_cxt, sizeof(ev_SegmentConfig));
		// Setup board config
            ev_PT_load_bytes_h(0, EV_BOARD_CONFIG_PER_SITE_SEGMENT, 0, 0, 0, (void *)BdArray, nsites * Slices.size() * sizeof(PSeqBoardsPerSiteSegment));
            delete [] BdArray;
        }
        return status;
    }
    return false;
}


bool WFCompiler::
HasXSPins() const
{
    return HasRealPins;
}

const std::vector<int> &WFCompiler::
GetMuxPartners() const
{
    return MuxPartners;
}

std::string WFCompiler::
FormatCompressVarianceError(int lookup_id, const std::vector<double> &vals) const
{
    xs_lookup_t LU(lookup_id);
    if ((LU.SliceIndex < Slices.size()) && (Slices[LU.SliceIndex] != NULL))
        return Slices[LU.SliceIndex] -> FormatCompressVarianceError(lookup_id, vals);
    return std::string();
}

bool WFCompiler::
ResyncPinModes()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool changed = false;
        int ii = 0, pin = 0;
		// Build up a new array
        std::vector<int> pmbypgid(PinConfigs.size(), -1);
        std::vector<PinModeRow *> pmrows;
        std::map<unsigned int, int> pmlookup;
        std::map<unsigned int, int>::iterator it1;
        for (pin = 0; pin < PinConfigs.size(); pin++) {
            UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(pin);
            if (PMI.Valid()) {
                it1 = pmlookup.find(PMI.GetID());
                if (it1 != pmlookup.end()) {
                    pmbypgid[pin] = it1 -> second;
                    if (pmrows[it1 -> second] != NULL) {
                        pmrows[it1 -> second] -> UpdatePinConfig(PinConfigs[pin]);
                        pmrows[it1 -> second] -> AddPin(pin);
                    }
                }
                else {
                    PinModeRow *row = new PinModeRow(PMI.GetID(), *this, PinConfigs[pin], pin);
                    pmbypgid[pin] = pmrows.size();
                    pmlookup[PMI.GetID()] = pmrows.size();
                    pmrows.push_back(row);
                }
            }
        }
		// Compare to existing array, transfer as needed
        std::vector<int> changed_rows;
        for (ii = 0; ii < PMRows.size(); ii++) {
            if (PMRows[ii] != NULL) {
                it1 = pmlookup.find(PMRows[ii] -> GetID());
                if (it1 == pmlookup.end()) {	// row is no longer used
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
                    PMRows[ii] = NULL;
                }
            }
        }
        if (changed)
            ClearLSSS();
		// Clear out AliasGroups for pins with functional change in them
        for (ii = 0; ii < changed_rows.size(); ii++) {
            for (int pin = 0; pin < pmbypgid.size(); pin++) {
                if ((pmbypgid[pin] == changed_rows[ii]) && (PinConfigs[pin] != NoPinConfig)) {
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

WFCHWModes WFCompiler::
CalculateHWMode(int pin) const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
	// If UTL_AM_SRC_PREVIOUS Source is used then MSD is needed.
	// If Period Dash(-) is used then MSD is needed
	// If more than a single AliasMap group is used then DIG is needed.
	// If UTL_AM_DIR_BOTH Direction is used then DIG is needed.
	// If more than 1 Data bit is used then DIG is needed.
	// If Scan is used then DIG is needed.
        UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
        if (amap.Valid()) {
            UTLDigitalSlice slice = wfcomp.GetPinContext(pin);
            bool has_dash = false, has_both = false, has_mdata = false, has_scan = false, has_perioddash = false;
            std::set<int> agroup_ids;
            const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID());
            int ncells = wfcomp.GetNumCCells(pin);
            for (int ii = 0; ii < ncells; ii++) {
                UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);
                if (ccell.Valid()) {
                    agroup_ids.insert(ccell.GetAliasGroupId());
                    int agroup_index = amap.GetAliasGroupIdIndex(ccell.GetAliasGroupId());
                    if ((agroup_index >= 0) && (amap.GetGroupNumData(agroup_index) > 1))
                        has_mdata = true;
                    std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it1 = amap_info.find(ccell.GetAliasId());
                    if (it1 != amap_info.end()) {
                        if (it1 -> second.AliasSource == UTLAliasMapSupport::UTL_AM_SRC_PREVIOUS)
                            has_dash = true;
                        if (it1 -> second.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_BOTH)
                            has_both = true;
                    }
                    if (ccell.GetGCell().IsScanCell())
                        has_scan = true;
                    if (wfcomp.GetGroup(slice, ccell.GetWFCGroupIndex()).IsPeriodDash())
                        has_perioddash = true;
                }
            }
            if (has_both || has_mdata || has_scan || (agroup_ids.size() > 1)) {		// Can only be implemented by DIG
                if (has_dash || has_perioddash) {					// error condition
                    char buff[1024];
                    PinM PMPin = UTL_GetPinMFromPgid(pin);
                    std::string dig = "DIG mode needed for: ";
                    int dig_size = dig.size();
                    if (has_scan) {
                        if (dig.size() > dig_size)
                            dig += ", ";
                        dig += "Scan Usage";
                    }
                    if (has_both) {
                        if (dig.size() > dig_size)
                            dig += ", ";
                        dig += "BOTH Alias Direction";
                    }
                    if (has_mdata) {
                        if (dig.size() > dig_size)
                            dig += ", ";
                        dig += "Multiple Alias Data bits";
                    }
                    if (agroup_ids.size() > 1) {
                        if (dig.size() > dig_size)
                            dig += ", ";
                        dig += "Multiple Alias Groups";
                    }
                    if (has_dash && !has_perioddash)
                        sprintf(buff, "PatternSetup %s, Pin %s is using capabilites needing in both the DIG and MSD hardware modes.\nA single hardware mode can be used per pin per PatternSetup.\n%s\nMSD mode needed for: REPEAT Alias Source", (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), dig.c_str());
                    else if (!has_dash && has_perioddash)
                        sprintf(buff, "PatternSetup %s, Pin %s is using capabilites needing in both the DIG and MSD hardware modes.\nA single hardware mode can be used per pin per PatternSetup.\n%s\nMSD mode needed for: Period Dash(-)", (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), dig.c_str());
                    else if (has_dash && has_perioddash)
                        sprintf(buff, "PatternSetup %s, Pin %s is using capabilites needing in both the DIG and MSD hardware modes.\nA single hardware mode can be used per pin per PatternSetup.\n%s\nMSD mode needed for: REPEAT Alias Source and Period Dash(-)", (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), dig.c_str());
                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
		    return EITHER_HW;
                }
                return DIG_HW;
            }
	    else if (has_dash || has_perioddash)
	        return MSD_HW;
	    else
	        return EITHER_HW; 
        }
    }
    return EITHER_HW;
}

// Get answer for per pin hw_mode from resource allocator and wfcompiler. Compare and fail in conflict
bool WFCompiler::
ResolveHWMode()
{ 
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
	// Check for a change in PinConfigs
        utl_HWAttr XS_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins();
        std::vector<int> pgids;
        int max_pgid = -1, ii = 0;
        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        ipins.SetFilter(XS_hwtypes);
        int numPins = ipins.GetNumPins();
        int numSites = 0;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(numSites);
        for (int pinIndex=0; pinIndex < numPins; ++pinIndex) {
            const utl_PinSRec ipinSRec = ipins.GetFilteredPinRec(sites[0], pinIndex);
            if (ipinSRec.Valid()) {
                int pgid = ipinSRec.GetPgid();
                pgids.push_back(pgid);
                if (pgid > max_pgid)
                    max_pgid = pgid;
            }
        }
        for (ii = 0; ii < pgids.size(); ii++) {
            int pin = pgids[ii];
            WFCHWModes Local_HWmode = CalculateHWMode(pin);
	    UTLDigitalSlice slice = wfcomp.GetPinContext(pin);	    
	    int slice_index = FindSliceIndex(slice);
	    if (slice_index >= 0) {
	        ResAllocatorSlice *RAS = Slices[slice_index] -> GetResourceAllocator();
                if (RAS != NULL) {
		    WFCHWModes Global_HWmode = RAS -> GetHWMode(pin);
                    if ((Local_HWmode != Global_HWmode) && (Local_HWmode != EITHER_HW)) {
		        char buff[4096];					
		        sprintf(buff, "Unable to resolve pin %s in PatternSetup %s. Pin %s resolves to %s mode, while the Namespace %s resolves to %s mode."
			        "\nAll PatternSetup objects in the same Pattern Namespace need to resolve to either MSD mode or DIG mode for a given pin.",
			       (const char*)UTL_GetPinMFromPgid(pin).GetName(), (const char *)wfcomp.GetParentName(), (const char*)UTL_GetPinMFromPgid(pin).GetName(),
			       (const char *)GetWFCHWModeName(Local_HWmode), (const char*)wfcomp.GetPatternNameSpace().GetName(), (const char *)GetWFCHWModeName(Global_HWmode) );
			wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
		        status = false;						
		    }
		    else 
		        GlobalHWModesMap[pin] =  Global_HWmode; 
		}
            }
	}
	return status;
    }
    return false;
}

bool WFCompiler::
ResolvePinModes()
{
    bool status = true;
    for (int ii = 0; ii < PMRows.size(); ii++) {
        if ((PMRows[ii] != NULL) && (PMRows[ii] -> Resolve() == false))
            status = false;
    }
    return status;
}

static int CreateLSStoredState(SITE site, int pgid, std::vector<Vx6_Attr> &lsattrs, bool is_drive, bool cmp_off)
{
    if (lsattrs.size() > 0) {
        if (pgid >= 0)
            XS_VerifyPinGroup(pgid);
        static int AttrSize = sizeof(Vx6_Attr)/sizeof(int);
        static Vx6_Attr DrMask(0, 0, 0, 0);
        static Vx6_Attr CpMask(0, 0, 0, 0);
        if (DrMask.VAttrType() == FALSE) {
            DrMask.VAttrType(TRUE);
            DrMask.AttrType(AttrMSD);
            DrMask.SetComplete(AttrDrvLoSpeed);
        }
        if (CpMask.VAttrType() == FALSE) {
            CpMask.VAttrType(TRUE);
            CpMask.AttrType(AttrMSD);
            CpMask.SetComplete(AttrCmpLoSpeed);
        }
        int ssid = ev_ss_create(TPA_0, (int)EV_SS_TY_SEQ);
        ev_ss_open(TPA_0, ssid);
        ev_PT_load_attr(lsattrs.size(), -1, -1, (is_drive ? (int *)&DrMask : (int *)&CpMask), AttrSize, (int *)&(lsattrs.at(0)), lsattrs.size() * AttrSize, 
                        (int)site, NULL, 0, cmp_off | EVr_EV_PT_LOAD_ATTR_CMPDIFF_MASK, pgid, -1);
        ev_ss_close();
        return ssid;
    }
    return 0;
}
 
static int GetAllPinPgid(unsigned int id)
{
    UTLWFCompilerSupport wfcomp(id);
    if (wfcomp.Valid()) {
        PinML pins = wfcomp.GetPins();
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        return ipins.GetPgid();
    }
    return -1;
}

extern void ev_PT_reset_care_pins();        	// defined in FX1_ev_pt_load_attr.cxx
extern void ev_PT_exec_pinmode_ss(int ssid);	// defined in FX1_ev_pt_load_attr.cxx
extern void ev_PT_PinModeMask_reset();      // defined in ev_pt_load_attr.cxx

bool WFCompiler::
ExecutePinModes(bool load_ss)
{
    int all_pin_pgid = -1, offs;
    bool need_download = load_ss;
    bool status = true;
    ev_PT_PinModeMask_reset();
    if (SSIds.empty()) {
        SSIds.resize(MAX_SUPPORTED_SITES * 3, 0);		// 3 for Drive, Compare, and CompareOff
			// Generate the CompareOff SSIds for Loaded sites
        int num_loaded_sites = 0;
        const UTL::SITE *loaded_sites = UTL_SiteInfo::GetLoadedSites(num_loaded_sites);
        Vx6_Attr cmp_mask(0, 0, 0, 0);
        cmp_mask.VAttrType(TRUE);
        cmp_mask.AttrType(AttrMSD);
        cmp_mask.SetComplete(AttrCmpLoSpeed);
        if (all_pin_pgid < 0)
            all_pin_pgid = GetAllPinPgid(ID);

        offs = MAX_SUPPORTED_SITES * 2;
        for (int ii = 0; ii < num_loaded_sites; ii++)
            SSIds[offs + loaded_sites[ii]] = CreateLSStoredState(loaded_sites[ii], all_pin_pgid, LSAttrs, false, true);
        need_download = true;
    }
    ev_PT_reset_care_pins();
    int num_sites = 0;
    const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(num_sites);
    offs = MAX_SUPPORTED_SITES;

    for (int ii = 0; ii < num_sites; ii++) {
		// Drive StoredStates
        if (SSIds[sites[ii]] > 0)
            ev_PT_exec_pinmode_ss(SSIds[sites[ii]]);
        else {
            if (all_pin_pgid < 0)
                all_pin_pgid = GetAllPinPgid(ID);
            SSIds[sites[ii]] = CreateLSStoredState(sites[ii], all_pin_pgid, LSAttrs, true, false);
            need_download = true;
        }
		// Compare StoredStates
        if (SSIds[offs + sites[ii]] > 0)
            ev_PT_exec_pinmode_ss(SSIds[offs + sites[ii]]);
        else {
            if (all_pin_pgid < 0)
                all_pin_pgid = GetAllPinPgid(ID);
            SSIds[offs + sites[ii]] = CreateLSStoredState(sites[ii], all_pin_pgid, LSAttrs, false, false);
            need_download = true;
        }
    }
    if (need_download) {
        int fx2_fail_pgid = -1;
        if (HWFX2Pins.GetNumPins() > 0) {
            utl_IPinML ipins = UTL_GetInternalPinML(HWFX2Pins);
            fx2_fail_pgid = ipins.GetPgid();
        }
        ev_PT_load_attr(0, -2, fx2_fail_pgid, NULL, 0, NULL, 0, ev_NoSite, &SSIds.at(0), SSIds.size(), 0, -1, -1);
    }
    return status;
}

void WFCompiler::
ClearLSSS()
{
    for (int ii = 0; ii < SSIds.size(); ii++)
        if (SSIds[ii] > 0)
            ev_ss_delete(SSIds[ii]);
    SSIds.clear();
}

bool WFCompiler::
HasFX2HWIssue(int pin) const
{
    if ((pin >= 0) && (pin < PinConfigs.size()))
        return (HWFX2Pins >= UTL_GetPinMFromPgid(pin));
    return false;
}

const UTL::Expression WFCompiler::
GetT0Expr() const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        if (T0ExprId < 0) {
            ((WFCompiler *)this) -> T0ExprId = wfcomp.AllocateLocalExpression();
            wfcomp.ChangeLocalExpression(T0ExprId, "0s");
        }
        return wfcomp.GetLocalExpression(T0ExprId);
    }
    return Expression();
}

// ***************************************************************************** 
// WFCompilerSlice class

WFCompilerSlice::
WFCompilerSlice(WFCompiler &parent, int slice_index, const UTLDigitalSlice &slice) : 
			Parent(parent), SliceIndex(slice_index), Slice(slice), ID(parent.GetID()), HasDash(false),
			PinConfigs(), MasterPins(), Groups(), AliasGroups(), PeriodMCLHandle(-1), MarkerMCLHandle(-1),
                        LSBitUnion(), RA_Transaction(0), CompressedPeriodIds(), CompressedMarkerIds()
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
    }
    Zap();
}

void WFCompilerSlice::
Zap()
{
    int ii = 0;
    MasterPins.clear();
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        for (ii = 0; ii < CompressedPeriodIds.size(); ii++)
            for (int clock = 0; clock < CompressedPeriodIds[ii].size(); clock++)
                if ((CompressedPeriodIds[ii][clock].first.size() > 1) && (CompressedPeriodIds[ii][clock].second >= 0))    // have to check both because auto init puts a zero in second
                    wfcomp.DeleteLocalExpression(CompressedPeriodIds[ii][clock].second);
        for (auto it1 = CompressedMarkerIds.begin(); it1 != CompressedMarkerIds.end(); ++it1)
            for (ii = 0; ii < it1 -> second.size(); ii++)
                for (int wfc = 0; wfc < it1 -> second[ii].size(); wfc++)
                    for (int mk = 0; mk < it1 -> second[ii][wfc].size(); mk++)
                        if ((it1 -> second[ii][wfc][mk].first.size() > 1) && (it1 -> second[ii][wfc][mk].second >= 0))        // have to check both because auto init puts a zero in second
                            wfcomp.DeleteLocalExpression(it1 -> second[ii][wfc][mk].second);
    }
    CompressedPeriodIds.clear();
    CompressedMarkerIds.clear();
    for (ii = 0; ii < Groups.size(); ii++)
        if (Groups[ii] != NULL)
            delete Groups[ii];
    Groups.clear();
    for (ii = 0; ii < AliasGroups.size(); ii++) {
        for (int zz = 0; zz < AliasGroups[ii].size(); zz++)
            if (AliasGroups[ii][zz] != NULL)
                delete AliasGroups[ii][zz];
        AliasGroups[ii].clear();
    }
    AliasGroups.clear();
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

// Get my parent
WFCompiler &WFCompilerSlice::
GetParent() const
{
    return Parent;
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

	// Check for a change in PinConfigs
        utl_HWAttr XS_hwtypes = WFCompilerManager::GetHardwareTypes();
        PinML Pins = wfcomp.GetPins(Slice);
        std::vector<int> pgids;
        int max_pgid = -1;
        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        ipins.SetFilter(XS_hwtypes);
        int numPins = ipins.GetNumPins();
        int numSites = 0;
        const SITE *sites = UTL_SiteInfo::GetLoadedSites(numSites);
        for (int pinIndex=0; pinIndex < numPins; ++pinIndex) {
            const utl_PinSRec ipinSRec = ipins.GetFilteredPinRec(sites[0], pinIndex);
            if (ipinSRec.Valid()) {
                int pgid = ipinSRec.GetPgid();
                pgids.push_back(pgid);
                if (pgid > max_pgid)
                    max_pgid = pgid;
            }
        }
        std::vector<PinConfig> vpins(max_pgid + 1, NoPinConfig);
        for (ii = 0; ii < pgids.size(); ii++)
            vpins[pgids[ii]] = Parent.GetPinConfig(pgids[ii]);
        int npgids = max_pgid + 1;
        if ((PinConfigs.size() != npgids) || (PinConfigs != vpins)) {
            Zap();            				// changing pins is an atomic operation, just rebuild everything
            PinConfigs = vpins;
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
Resolve(bool need_update)
{
    if (need_update == false)
        return true;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        if (ResolveWFCGroups() == false)
            status = false;
        if (ResolveAliasGroups() == false)
            status = false;
        return status;
    }
    return false;
}

// Task under COMPILE event 
bool WFCompilerSlice::
Compile(bool need_update)
{
    UTLWFCompilerSupport wfcomp(ID);
    ResAllocatorSlice *RAS = GetResourceAllocator();
    if (wfcomp.Valid() && (RAS != NULL)) {
        if ((need_update == false) && (RA_Transaction == RAS -> GetTransactionCount()))
            return true;
        bool status = true;
        int ii, pin;
		// Get MasterPins from ResAllocatorSlice
        MasterPins.resize(PinConfigs.size(), -1);
        for (pin = 0; pin < PinConfigs.size(); pin++)
            if (PinConfigs[pin] > NoPinConfig)
                 MasterPins[pin] = RAS -> GetMasterPin(pin);
        ResolveCompression();
		// Process MasterCellLists
        if (ProcessPeriodMCL(*RAS) == false)
            status = false;
        if (ProcessPinMCL(*RAS) == false)
            status = false;
        if (status)
            RA_Transaction = RAS -> GetTransactionCount();
        return status;
    }
    return false;
}

// Task under EXECUTE event 
bool WFCompilerSlice::
Execute()
{
	// At this time there is nothing to do. The PinMode setup is executed in my Parent
    return true;
}

// Task under Compile Info event 
bool WFCompilerSlice::
CompileInfo(int nslices, int pgid) const
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
        if (nslices > 1)
            fprintf(stdout, "XS Digital Timing Report for Domain %s, DataRatio %d\n\n", (const char *)wfcomp.GetDomainName(Slice), Slice.GetDataRatio());
        else
            fprintf(stdout, "XS Digital Timing Report\n\n");
        UTL::PinML pinml = wfcomp.GetPins(Slice);
        if (pgid >= 0)
            pinml = UTL_GetPinMLFromPgid(pgid);
	std::map<std::pair<int, int>, std::vector<int> > usage;
        for (int pin = 0; pin < PinConfigs.size(); pin++) {
            if ((PinConfigs[pin] > NoPinConfig) && (pin < MasterPins.size())) {
                std::pair<int, int> key(MasterPins[pin], Parent.GetPinModeRowIndex(pin));
                usage[key].push_back(pin);
            }
        }
        if (usage.size() > 0) {
            for (std::map<std::pair<int, int>, std::vector<int> >::iterator it1 = usage.begin(); it1 != usage.end(); ++it1)
                if (it1 -> second.size() > 0)
                   PrintPinInfo(it1 -> second[0], false, 1);
        }
        return status;
    }
    return false;
}

const int XS_SCAN_IN_BIT = 	0x1;
const int XS_SCAN_OUT_BIT = 	0x2;
const int XS_DSPSEND_BIT = 	0x4;
const int XS_REGSEND_BIT = 	0x8;
const int XS_KAP_BIT = 		0x10;

struct PinConfigStruct {
    WFCTypes Type;
    PinConfig Conf;
    const char *Desc;
};
static PinConfigStruct PinConfInfo[] = {
    { WFCT_MSDHW, MSDHW, "MSD 16" },
    { WFCT_MSDHD, MSDHD, "MSD 32" },
    { WFCT_DIGHW, DIGHW, "DIG 16" },
    { WFCT_DIGHD, DIGHD, "DIG 32" }
};

std::string xs_format_alias_str(const std::set<char> &alias_set)
{
    std::string ret;
    for (std::set<char>::const_iterator it1 = alias_set.begin(); it1 != alias_set.end(); ++it1) {
        if (ret.size() > 0)
            ret += ",";
        ret += *it1;
    }
    return ret;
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
        int mp = MasterPins[pin];
        if (in_tval == false) {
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
        fprintf(stdout, "%sModes:", GetIndent(indent+1));
        const PinModeRow *pmrow = Parent.GetPinModeRow(pin);
        if (pmrow != NULL) {
            std::string str = pmrow -> GetUserDesc();
            if (str.size() > 0)
                fprintf(stdout, " %s", str.c_str());
        }
        fprintf(stdout, "\n");
        const std::vector<int> &pltsas = RAS -> GetPeriodLTSA();
	// Table of use model usage:
	// Aliases, WFTRef, WaveformRow, Period value, LTS assignment
        fprintf(stdout, "%sAlias Characters          WFTRef            WaveformTable Row                   PLTSA Period Value      Local Timeset (LTS)\n", GetIndent(indent+1));
        fprintf(stdout, "%s-------------------------|-----------------|-----------------------------------|-----|-----------------|------------------------\n", GetIndent(indent+1));
        int num_ag = GetNumAliasGroups(mp);
        std::vector<std::map<int, const AliasGroup *> > sorted(NumWFCTypes);
        for (ii = 0; ii < num_ag; ii++) {
            const AliasGroup *AG = GetGroup(mp, ii);
            if (AG != NULL) {
                WFTAliasGroupId wag(AG -> GetWFTAliasGroupId());
                const std::set<unsigned int> &ccells = AG -> GetCompositeCells();
                if (((int)wag >= 0) && (ccells.size() > 0)) {
                    std::map<int64_t, std::pair<std::set<char>, std::vector<unsigned int> > > usage;
                    std::string str1;
                    UTL::StringS wfrow, wftref, perval;
                    int pltsa = -1, mm;
			// Sort the usage
                    std::set<unsigned int>::iterator it2;
                    for (it2 = ccells.begin(); it2 != ccells.end(); ++it2) {
                        UTLCCellSupport ccell(*it2);
                        if (ccell.Valid()) {
                            int64_t lts_usage = 0;
                            for (zz = 0; zz < NumWFCTypes; zz++) {
                                if (PinConfigs[mp] & PinConfInfo[zz].Conf) {
                                    int lts = AG -> GetLTSA(PinConfInfo[zz].Conf, *it2, mm);
                                    if ((lts >= 0) && (sorted[PinConfInfo[zz].Type].find(lts) == sorted[PinConfInfo[zz].Type].end()))
                                        sorted[PinConfInfo[zz].Type][lts] = AG;
                                    lts_usage |= ((int64_t)(lts & 0xFF) << (PinConfInfo[zz].Type * 8));
                                }
                            }
                            usage[lts_usage].second.push_back(*it2);
                            usage[lts_usage].first.insert(ccell.GetAlias());
                            if (wfrow.Length() == 0) {
				// Collect WFTRef, WFTableRow, and Period value
                                wfrow = ccell.GetWFCellName();
                                int wfcgroupindex = ccell.GetWFCGroupIndex();
                                if ((wfcgroupindex >= 0) && (wfcgroupindex < wfcomp.GetNumGroups(Slice))) {
                                    UTLWFCGroupSupport wfcg = wfcomp.GetGroup(Slice, wfcgroupindex);
                                    if (wfcg.Valid()) {
                                        int wftnameid = wfcg.GetWFTName().GetID();
                                        if (wftnameid < pltsas.size())
                                            pltsa = pltsas[wftnameid];
                                        wftref = wfcg.GetName();
                                        UTL::Expression per_ee = wfcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
                                        if (per_ee.Valid())
                                            perval = per_ee.GetDisplayString();
                                    }
                                }
                            }
                        }
                    }
			// Display the information
                    std::map<int64_t, std::pair<std::set<char>, std::vector<unsigned int> > >::iterator it3;
                    char buff1[32];
                    for (it3 = usage.begin(); it3 != usage.end(); ++it3) {
                        std::string lts_str;
                        for (zz = 0; zz < NumWFCTypes; zz++) {
                            if (PinConfigs[mp] & PinConfInfo[zz].Conf) {
                                int lts = (it3 -> first >> (PinConfInfo[zz].Type * 8)) & 0xFF;
                                if (lts == 0xFF) lts = -1;
                                if (lts >= 0) 
                                    sprintf(buff1, "%s: %3d", PinConfInfo[zz].Desc, lts);
                                else
                                    sprintf(buff1, "%s:    ", PinConfInfo[zz].Desc);
                                if (lts_str.size() > 0)
                                    lts_str += ", "; 
                                lts_str += buff1;
                            }
                        }
                        fprintf(stdout, "%s%-25s %-17s %-35s %-5d %-17s %s\n", GetIndent(indent+1), xs_format_alias_str(it3 -> second.first).c_str(), (const char *)wftref, (const char *)wfrow, pltsa, (const char *)perval, lts_str.c_str());
                    }
                }
            }
        }
	// Table of timing assignments:
        std::map<int, const AliasGroup *>::iterator sort_it;
        int flags = 0;
        for (zz = 0; zz < NumWFCTypes; zz++) {
            if (PinConfigs[mp] & PinConfInfo[zz].Conf) {
                for (sort_it = sorted[PinConfInfo[zz].Type].begin(); sort_it != sorted[PinConfInfo[zz].Type].end(); ++sort_it)
                    if (sort_it -> second != NULL)
                        sort_it -> second -> PrintPinInfo(PinConfInfo[zz].Conf, sort_it -> first, indent+1, flags);
            }
        }
        fprintf(stdout, "\n\n");		// extra CR
    }
}

// Returns period value based on WFTName
double WFCompilerSlice::
GetPeriod(unsigned int nid, int clock) const
{
    UTLWFTNameSupport wftname(nid);
    if (wftname.Valid() && (clock >= 0) && (clock < MaxPeriodValues)) {
        for (std::map<unsigned int, WFCGroup *>::const_iterator it1 = Groups.begin(); it1 != Groups.end(); ++it1)
            if ((it1 -> second != NULL) && (it1 -> second -> GetWFTName() == wftname))
                return it1 -> second -> GetPeriod(clock);
    }
    return 0.0;
}

// Returns the union of all the LSBit selections
int WFCompilerSlice::
GetLSBitUnion(int pin) const
{
    if ((pin >= 0) && (pin < LSBitUnion.size()))
        return LSBitUnion[pin];
    return 0;
}

// Stuff a vector with marker timing, indexed by LTS and then by XS_Marker
bool WFCompilerSlice::
GetTiming(PinConfig conf, int pin, std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > &timing) const
{
    timing.clear();
    bool status = false;
    int mp = ((pin >= 0) && (pin < MasterPins.size())) ? MasterPins[pin] : -1;
    if (mp < 0)
        return false;
    for (int ii = 0; ii < AliasGroups[mp].size(); ii++)
        if (AliasGroups[mp][ii] != NULL)
            if (AliasGroups[mp][ii] -> GetTiming(conf, timing))
                status = true;
    return status;
}

static int xs_GetWFTAliasGroupId(const UTLDigitalSlice &slice, UTLWFCompilerSupport &wfcomp, UTLCCellSupport &ccell)
{
    if (wfcomp.Valid() && ccell.Valid()) {
       UTLWFCGroupSupport group = wfcomp.GetGroup(slice, ccell.GetWFCGroupIndex());
       if (group.Valid()) {
           WFTAliasGroupId wag(group.GetWFTName(), ccell.GetAliasGroupId());
           return (int)wag;
       }
    }
    return -1;
}

double xs_GetRetrigger(const xs_TvalSpecs &specs, int mk, UTL_StateType fstate, UTL_StateType tstate)
{
    if (fstate == tstate)
        return (mk < tgR1) ? specs.dr_se_retrigger : specs.cp_se_retrigger;
    return (mk < tgR1) ? specs.dr_retrigger : specs.cp_retrigger;
}

bool xs_is_drive_event(UTL_StateType state, UTLAliasMapSupport amap, int alias_id, int &level)
{
    if (UTL_HasDrive(state)) {
        const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amap_info = AliasGroup::GetAliasMapInfo(amap.GetID()); 
        std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it1 = amap_info.find(alias_id);
        if ((it1 != amap_info.end()) && ((it1 -> second.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_INPUT) || (it1 -> second.AliasDirection == UTLAliasMapSupport::UTL_AM_DIR_BOTH))) {
            level = xs_GetDataLevel(state);
            return true; 
        }
    }
    level = -1;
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
        SITE fsite = ActiveSites.Begin().GetValue();		// First site
        for (pin = 0; pin < PinConfigs.size(); pin++) {
            if (PinConfigs[pin] > NoPinConfig) {
                int ntrans = wfcomp.GetNumTransitions(pin);
			// Timing is indexed by WFTAliasGroupId and contains an array of FloatM variables, one per XS_Marker
                std::vector<std::vector<std::vector<std::pair<UTL_StateType, UTL::FloatM> > > > timing(NumWFCTypes);
                bool timing_good = false;
                int ci = 0, fmask = 0, tmask = 0;
                UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(pin);
                for (ci = 0; ci < NumWFCTypes; ci++)
                    if (PinConfigs[pin] & PinConfInfo[ci].Conf)
                        if (GetTiming(PinConfInfo[ci].Conf, pin, timing[ci]))
                            timing_good = true;
                if ((ntrans > 0) && timing_good) {
                    xs_TvalSpecs specs;
                    int bd_types = xs_GetTValSpecs(pin, specs, Slice.GetDataRatio() == 2 ? true : false);
                    bool pin_failed = false;
                    std::set<int> pulse_width_done;				// pulse width test done for specific lts
                    std::set<int> period_done;					// period done for specific WFTAliasGroup
                    int ii;
			// Do the single cycle tests (pulse width, period, etc.)
                    for (ii = 0; ii < ntrans; ii++) {
                        UTLWFCompilerSupport::UTLTVTransition trans;
                        if (wfcomp.GetTransition(pin, ii, trans)) {
                            UTLCCellSupport fcell = wfcomp.GetCompositeCell(pin, trans.FromSlot);
                            UTLCCellSupport tcell = wfcomp.GetCompositeCell(pin, trans.ToSlot);
                            int fid = xs_GetWFTAliasGroupId(Slice, wfcomp, fcell);
                            int tid = xs_GetWFTAliasGroupId(Slice, wfcomp, tcell);
                            if ((fid >= 0) && (tid >= 0) && (fid < AliasGroups[pin].size()) && (AliasGroups[pin][fid] != NULL) && (tid < AliasGroups[pin].size()) && (AliasGroups[pin][tid] != NULL)) {
                                for (ci = 0; ci < NumWFCTypes; ci++) {
                                    int flts = AliasGroups[pin][fid] -> GetLTSA(PinConfInfo[ci].Conf, fcell.GetID(), fmask);
                                    int tlts = AliasGroups[pin][tid] -> GetLTSA(PinConfInfo[ci].Conf, tcell.GetID(), tmask);
                                    if ((fmask & tmask) && (flts < timing[ci].size()) && (tlts < timing[ci].size()) && (timing[ci][flts].size() > 0) && (timing[ci][tlts].size() > 0)) {
                                        for (int ph = 0; ph < 2; ph++) {		// phase from and to so there is only a single block of code below
                                            int lts = (ph == 0) ? flts : tlts;
                                            int wftagid = (ph == 0) ? fid : tid;
                                        	// Do pulse width tests 
                                            if (pulse_width_done.find(lts) == pulse_width_done.end()) {
                                                std::vector<int> dr_edges;
                                                std::vector<int> cp_edges;       
							// Sort the edges by type
                                                for (mk = 0; mk < NMarkers; mk++) {
                                                    if ((lts < timing[ci].size()) && (mk < timing[ci][lts].size()) && (timing[ci][lts][mk].first > 0) && timing[ci][lts][mk].second.Valid()) {
                                                        UTL_StateType event = timing[ci][lts][mk].first;
                                                        if (UTL_HasDrive(event))
                                                            dr_edges.push_back(mk);
                                                        if (UTL_IsWindowEvent(event))
                                                            cp_edges.push_back(mk);
                                                    }
                                                }
                                                int fi, ti;
                                                if (dr_edges.size() > 1) {		// check drive window width
                                                    for (fi = 0; fi < dr_edges.size(); fi++) {
                                                        int level1 = xs_GetDataLevel(timing[ci][lts][dr_edges[fi]].first);
                                                        if (level1 >= 0) {
                                                            for (ti = fi + 1; ti < dr_edges.size(); ti++) {
                                                                int level2 = xs_GetDataLevel(timing[ci][lts][dr_edges[ti]].first);
                                                                if ((level2 >= 0) && (level2 != level1)) {
                                                                    double worst = 1.0;
                                                                    if ((timing[ci][lts][dr_edges[fi]].second.GetDataConfig() != SV_SCALAR_S) || (timing[ci][lts][dr_edges[ti]].second.GetDataConfig() != SV_SCALAR_S)) {
                                                                        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                                            SITE site = s1.GetValue();
                                                                            double val1 = (timing[ci][lts][dr_edges[fi]].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][lts][dr_edges[fi]].second[site]) : timing[ci][lts][dr_edges[fi]].second.GetScalarValue();
                                                                            double val2 = (timing[ci][lts][dr_edges[ti]].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][lts][dr_edges[ti]].second[site]) : timing[ci][lts][dr_edges[ti]].second.GetScalarValue();
                                                                            double pw = (val1 <= val2) ? val2 - val1 : val1 - val2;
                                                                            if (pw < worst)
                                                                                worst = pw;
                                                                        }
                                                                    }
                                                                    else {
                                                                        worst = timing[ci][lts][dr_edges[ti]].second.GetScalarValue() - timing[ci][lts][dr_edges[fi]].second.GetScalarValue();
                                                                        if (worst < 0.0)
                                                                            worst *= -1.0;
                                                                    }
                                                                    if (worst < (specs.dr_mpw - tolerance)) {   //account for rounding errors
                                                                        if (pin_failed == false)
                                                                            fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                                        pin_failed = true;
                                                                        UTLWFTNameSupport nid(WFTAliasGroupId(wftagid).GetWFTNameId());
                                                                        const char *wftref = (const char *)nid.GetName();
                                                                        const char *wfrow = (ph == 0) ? (const char *)fcell.GetWFCellName() : (const char *)tcell.GetWFCellName();
                                                                        fprintf(stdout, "%sDrive Pulse Width violation (WFTRef %s, WaveformRow %s, LTS %d) on marker %s to %s in %s mode. (spec %fns - actual %fns)\n", GetIndent(indent),
                                                                            wftref != NULL ? wftref : "Unknown", wfrow != NULL ? wfrow : "Unknown", lts, GetMarkerUserName(dr_edges[fi]), GetMarkerUserName(dr_edges[ti]),
                                                                            PinConfInfo[ci].Desc, specs.dr_mpw * 1e9, worst * 1e9);
                                                                        status = false;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                                if (cp_edges.size() > 1) {		// check compare window width
                                                    for (fi = 0; fi < cp_edges.size(); fi += 2) {
                                                        ti = fi + 1;
                                                        double worst = 1.0;
                                                        if ((timing[ci][lts][cp_edges[fi]].second.GetDataConfig() != SV_SCALAR_S) || (timing[ci][lts][cp_edges[ti]].second.GetDataConfig() != SV_SCALAR_S)) {
                                                            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                                SITE site = s1.GetValue();
                                                                double val1 = (timing[ci][lts][cp_edges[fi]].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][lts][cp_edges[fi]].second[site]) : timing[ci][lts][cp_edges[fi]].second.GetScalarValue();
                                                                double val2 = (timing[ci][lts][cp_edges[ti]].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][lts][cp_edges[ti]].second[site]) : timing[ci][lts][cp_edges[ti]].second.GetScalarValue();
                                                                double pw = (val1 <= val2) ? val2 - val1 : val1 - val2;
                                                                if (pw < worst)
                                                                    worst = pw;
                                                            }
                                                        }
                                                        else {
                                                            worst = timing[ci][lts][cp_edges[ti]].second.GetScalarValue() - timing[ci][lts][cp_edges[fi]].second.GetScalarValue();
                                                            if (worst < 0.0)
                                                                worst *= -1.0;
                                                        }
                                                        if (worst < (specs.cp_mwpw - tolerance)) {   //account for rounding errors
                                                            if (pin_failed == false)
                                                                fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                            pin_failed = true;
                                                            UTLWFTNameSupport nid(WFTAliasGroupId(wftagid).GetWFTNameId());
                                                            std::string wftref = (const char *)nid.GetName();
                                                            std::string wfrow = (ph == 0) ? (const char *)fcell.GetWFCellName() : (const char *)tcell.GetWFCellName();
                                                            fprintf(stdout, "%sCompare Window Width violation (WFTRef %s, WaveformRow %s, LTS %d) on marker %s to %s in %s mode. (spec %fns - actual %fns)\n", GetIndent(indent),
                                                                (wftref.size() > 0) ? wftref.c_str() : "Unknown", (wfrow.size() > 0) ? wfrow.c_str() : "Unknown", lts, GetMarkerUserName(cp_edges[fi]), GetMarkerUserName(cp_edges[ti]),
                                                                PinConfInfo[ci].Desc, specs.cp_mwpw * 1e9, worst * 1e9);
                                                            status = false;
                                                        }
                                                    }
                                                }
                                                pulse_width_done.insert(lts);
                                            }
						// Do minimum period test
                                            if (period_done.find(wftagid) == period_done.end()) {
                                                for (ci = 0; ci < NumWFCTypes; ci++) {
                                                    if ((lts < timing[ci].size()) && (timing[ci][lts].size() > NMarkers) && (timing[ci][lts][NMarkers].second.Valid())) {
                                                        double per = timing[ci][lts][NMarkers].second.GetScalarValue();
                                                        if (per < specs.min_per) {
                                                            if (pin_failed == false)
                                                                fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                            pin_failed = true;
                                                            UTLWFTNameSupport nid(WFTAliasGroupId(wftagid).GetWFTNameId());
                                                            std::string wftref = (const char *)nid.GetName();
                                                            StringS wfcell = (ph == 0) ? fcell.GetWFCellName() : tcell.GetWFCellName();
                                                            char buff1[128];
                                                            if (wfcell != NULL) {
                                                                strcpy(buff1, (const char *)wfcell);
                                                                char *dot = strstr(buff1, ".");
                                                                if (dot != NULL)
                                                                    *dot = '\0';
                                                            }
                                                            else
                                                               strcpy(buff1, "Unknown");
                                                            fprintf(stdout, "%sMinimum period violation on WFTRef %s, WaveformTable %s. (spec %fns - actual %fns)\n", GetIndent(indent),
                                                               wftref.c_str(), buff1, specs.min_per * 1e9, per * 1e9);
                                                            status = false;
                                                        }
                                                        period_done.insert(wftagid);
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
			// Do the cycle transition tests (retrigger, pulse width, etc.)
                    for (int ii = 0; ii < ntrans; ii++) {
                        UTLWFCompilerSupport::UTLTVTransition trans;
                        if (wfcomp.GetTransition(pin, ii, trans)) {
                            UTLCCellSupport fcell = wfcomp.GetCompositeCell(pin, trans.FromSlot);
                            UTLCCellSupport tcell = wfcomp.GetCompositeCell(pin, trans.ToSlot);
                            int fid = xs_GetWFTAliasGroupId(Slice, wfcomp, fcell);
                            int tid = xs_GetWFTAliasGroupId(Slice, wfcomp, tcell);
                            if ((fid >= 0) && (tid >= 0) && (fid < AliasGroups[pin].size()) && (AliasGroups[pin][fid] != NULL) && (tid < AliasGroups[pin].size()) && (AliasGroups[pin][tid] != NULL)) {
                                bool transition_fail = false;
                                for (ci = 0; ci < NumWFCTypes; ci++) {
                                    int flts = AliasGroups[pin][fid] -> GetLTSA(PinConfInfo[ci].Conf, fcell.GetID(), fmask);
                                    int tlts = AliasGroups[pin][tid] -> GetLTSA(PinConfInfo[ci].Conf, tcell.GetID(), tmask);
                                    if ((fmask & tmask) && (flts < timing[ci].size()) && (tlts < timing[ci].size()) && (timing[ci][flts].size() > 0) && (timing[ci][tlts].size() > 0)) {
						// Do retrigger tests
                                        if (flts != tlts) {
                                            bool local_fail = false;
                                            for (mk = 0; mk < NMarkers; mk++) {
                                                int mask = 1 << mk;
                                                if ((mask & fmask) && (mask & tmask) && timing[ci][flts][mk].second.Valid() && timing[ci][tlts][mk].second.Valid() && timing[ci][flts][NoMarker].second.Valid()) {
                                                    double retrigger_spec = xs_GetRetrigger(specs, mk, timing[ci][flts][mk].first, timing[ci][tlts][mk].first);
                                                    double worst = 1.0;
                                                    if ((timing[ci][flts][mk].second.GetDataConfig() != SV_SCALAR_S) || 
                                                        (timing[ci][flts][NoMarker].second.GetDataConfig() != SV_SCALAR_S) || 
                                                        (timing[ci][tlts][mk].second.GetDataConfig() != SV_SCALAR_S)) {
    			    			// Have to check per site because at least one is multi-valued
                                                        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                            SITE site = s1.GetValue();
                                                            double fval = (timing[ci][flts][mk].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][flts][mk].second[site]) : timing[ci][flts][mk].second.GetScalarValue();
                                                            double pval = (timing[ci][flts][NoMarker].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][flts][NoMarker].second[site]) : timing[ci][flts][NoMarker].second.GetScalarValue();
                                                            double tval = (timing[ci][tlts][mk].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][tlts][mk].second[site]) : timing[ci][tlts][mk].second.GetScalarValue();
                                                            double retval = (tval + pval) - fval;
                                                            if (retval < (retrigger_spec - tolerance)) {   //account for rounding errors
                                                                local_fail = true;
                                                                if (retval < worst)
                                                                    worst = retval;
                                                            }
                                                        }
                                                    }
                                                    else {
        						// Check the scalar values of each
                                                        double scalar1 = timing[ci][tlts][mk].second.GetScalarValue();
                                                        double scalar2 = timing[ci][flts][NoMarker].second.GetScalarValue();
                                                        double scalar3 = timing[ci][flts][mk].second.GetScalarValue();
                                                        double scalarCheck = (scalar1 + scalar2) - scalar3;
                                                        if (scalarCheck < (retrigger_spec - tolerance)) {   //account for rounding errors
                                                            local_fail = true;
                                                            worst = (timing[ci][tlts][mk].second.GetScalarValue() + timing[ci][flts][NoMarker].second.GetScalarValue()) - timing[ci][flts][mk].second.GetScalarValue();
                                                        }
                                                    }
                                                    if (local_fail) {
                                                        if (pin_failed == false)
                                                            fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                        if (transition_fail == false) {
                                                            UTLGCellSupport fgcell = fcell.GetGCell();
                                                            UTLGCellSupport tgcell = tcell.GetGCell();
                                                            UTLWFCompilerSupport::UTLTVTransition tempRec;
                                                            int fvec = -1, tvec = -1;
                                                            wfcomp.GetTransitionVectorInfo(pin, trans, fvec, tvec);
                                                            if (pin_failed)
                                                                fprintf(stdout, "\n");
                                                            UTLPatternSupport fpat(trans.FromPat);
                                                            UTLPatternSupport tpat(trans.ToPat);
                                                            if (fgcell.Valid() && tgcell.Valid() && fpat.Valid() && tpat.Valid()) {
                                                                fprintf(stdout, "%sTransition from %s vector %d (WFTRef %s, Alias %c, WaveformRow %s) to %s vector %d (WFTRef %s, Alias %c, WaveformRow %s)\n",
                                                                    GetIndent(indent), (const char *)fpat.GetName(), fvec, (const char *)fgcell.GetWFTRef(pin), fgcell.GetAlias(pin),
                                                                    (const char *)fcell.GetWFCellName(), (fpat.GetID() == tpat.GetID()) ? "" : (const char *)tpat.GetName(), tvec, (const char *)tgcell.GetWFTRef(pin), 
                                                                    tgcell.GetAlias(pin), (const char *)tcell.GetWFCellName());
                                                            }
                                                        }
                                                        transition_fail = pin_failed = true;
                                                        fprintf(stdout, "%s%-7s %12s Retrigger violation on marker %s from LTS %d to LTS %d in %s mode (spec %fns - actual %fns)\n", 
                                                            GetIndent(indent+1), (mk < tgR1) ? "Drive" : "Compare", (timing[ci][flts][mk].first == timing[ci][tlts][mk].first) ? "(same event)" : " ", 
                                                            GetMarkerUserName(mk), flts, tlts, PinConfInfo[ci].Desc, retrigger_spec * 1e9, worst * 1e9);
                                                    }
                                                }
                                            }
                                        }
						// Do drive minimum pulse width to next cycle
                                        for (mk = 0; mk < NMarkers; mk++) {
                                            int level1;
                                            if (xs_is_drive_event(timing[ci][flts][mk].first, amap, fcell.GetAliasId(), level1) && timing[ci][flts][mk].second.Valid() && timing[ci][flts][NoMarker].second.Valid()) {
                                                for (int mk2 = 0; mk2 < NMarkers; mk2++) {
                                                    int level2;
                                                    if (xs_is_drive_event(timing[ci][tlts][mk2].first, amap, tcell.GetAliasId(), level2) && (level1 != level2) && timing[ci][tlts][mk2].second.Valid()) {
                                                        double worst = 1.0;
                                                        if ((timing[ci][flts][mk].second.GetDataConfig() != SV_SCALAR_S) || 
                                                            (timing[ci][flts][NoMarker].second.GetDataConfig() != SV_SCALAR_S) || 
                                                            (timing[ci][tlts][mk2].second.GetDataConfig() != SV_SCALAR_S)) {
        			    			// Have to check per site because at least one is multi-valued
                                                            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                                                                SITE site = s1.GetValue();
                                                                double fval = (timing[ci][flts][mk].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][flts][mk].second[site]) : timing[ci][flts][mk].second.GetScalarValue();
                                                                double pval = (timing[ci][flts][NoMarker].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][flts][NoMarker].second[site]) : timing[ci][flts][NoMarker].second.GetScalarValue();
                                                                double tval = (timing[ci][tlts][mk2].second.GetDataConfig() != SV_SCALAR_S) ? double(timing[ci][tlts][mk2].second[site]) : timing[ci][tlts][mk2].second.GetScalarValue();
                                                                double pw = (tval + pval) - fval;
                                                                if (pw < worst)
                                                                    worst = pw;
                                                            }
                                                        }
                                                        else
                                                            worst = (timing[ci][tlts][mk2].second.GetScalarValue() + timing[ci][flts][NoMarker].second.GetScalarValue()) - timing[ci][flts][mk].second.GetScalarValue();
                                                        if (worst < (specs.dr_mpw - tolerance)) {   //account for rounding errors
                                                            if (pin_failed == false)
                                                                fprintf(stdout, "%sPin %s\n", GetIndent(indent), (const char *)UTL_GetPinMFromPgid(pin).GetName());
                                                            if (transition_fail == false) {
                                                                UTLGCellSupport fgcell = fcell.GetGCell();
                                                                UTLGCellSupport tgcell = tcell.GetGCell();
                                                                UTLWFCompilerSupport::UTLTVTransition tempRec;
                                                                int fvec = -1, tvec = -1;
                                                                wfcomp.GetTransitionVectorInfo(pin, trans, fvec, tvec);
                                                                if (pin_failed)
                                                                    fprintf(stdout, "\n");
                                                                UTLPatternSupport fpat(trans.FromPat);
                                                                UTLPatternSupport tpat(trans.ToPat);
                                                                if (fgcell.Valid() && tgcell.Valid() && fpat.Valid() && tpat.Valid()) {
                                                                    fprintf(stdout, "%sTransition from %s vector %d (WFTRef %s, Alias %c, WaveformRow %s) to %s vector %d (WFTRef %s, Alias %c, WaveformRow %s)\n",
                                                                        GetIndent(indent), (const char *)fpat.GetName(), fvec, (const char *)fgcell.GetWFTRef(pin), fgcell.GetAlias(pin),
                                                                        (const char *)fcell.GetWFCellName(), (fpat.GetID() == tpat.GetID()) ? "" : (const char *)tpat.GetName(), tvec, (const char *)tgcell.GetWFTRef(pin), 
                                                                        tgcell.GetAlias(pin), (const char *)tcell.GetWFCellName());
                                                                }
                                                            }
                                                            transition_fail = pin_failed = true;
                                                            fprintf(stdout, "%sDrive Pulse Width violation from marker %s of LTS %d to marker %s of LTS %d in %s mode (spec %fns - actual %fns)\n",
                                                                GetIndent(indent+1), GetMarkerUserName(mk), flts, GetMarkerUserName(mk2), tlts, PinConfInfo[ci].Desc, specs.dr_mpw * 1e9, worst * 1e9);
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
                    if (pin_failed) {			// show resource usage
                        fprintf(stdout, "\n");
                        PrintPinInfo(pin, true, indent);
                        fprintf(stdout, "\n");
                    }
                }
                const PinModeRow *pmrow = Parent.GetPinModeRow(pin);
                bool pin_failed = false;
                if (pmrow != NULL) {
                     UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(pin);
                     UTL::PINMODE_DRIVE Drive  = PMI.GetDriveMode();
                     UTL::PINMODE_COMPARE Compare = PMI.GetCompareMode();
                     bool pin_header = false;     
                     if (Drive == PMDRV_PATTERN) {
                          bool drv_ccell = false;
                          bool io_found = false;          
                          int ncells = wfcomp.GetNumCCells(pin);
                          std::set<string> drv_wfcnames;
                          for (ii = 0; ii < ncells; ii++) {
                              UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);      
                              if (ccell.Valid()) {
                                  UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                                  if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                      drv_ccell = true;
                                      drv_wfcnames.insert((const char*)ccell.GetWFCellName());
                                      std::vector<std::pair<UTL_StateType, UTL::Expression> > drv_events;
                                      ccell.GetWaveformInfo(UTL_DriveWFType, drv_events);
                                      if ((drv_events[1].first == UTL_DR_P) && ((drv_events[1].second.Valid()) && (drv_events[1].second.GetFloatValue().Valid()))) {
                                          io_found = true;
                                          break;
                                      }
                                      else if (drv_events.size() > 2) {
                                          if (((drv_events[1].first == UTL_DR_D) && (drv_events[2].first == UTL_DR_D2))&& ((drv_events[1].second.Valid()) && (drv_events[1].second.GetFloatValue().Valid()))) {
                                              io_found = true;
                                              break;
                                          }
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
                              if (ccell.Valid()) {
                                  UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                                  if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                      cmp_ccell = true;
                                      cmp_wfcnames.insert((const char*)ccell.GetWFCellName());
                                      std::vector<std::pair<UTL_StateType, UTL::Expression> > cmp_events;
                                      ccell.GetWaveformInfo(UTL_CompareWFType, cmp_events);      
                                     if ((cmp_events[1].first == UTL_DR_OFF) && ((cmp_events[1].second.Valid()) && (cmp_events[1].second.GetFloatValue().Valid()))) {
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
                     if (pin_failed) {  // show resource usage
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
    fprintf(file, "%s      Pin Name        pgid       Master Pin       pgid  PinMode Row               LSAttr\n", GetIndent(indent+1));
    fprintf(file, "%s-------------------- ------ -------------------- ------ ----------- -----------------------------------\n", GetIndent(indent+1));
    int ii;
    for (ii = 0; ii < PinConfigs.size(); ii++) {
        if (PinConfigs[ii] > NoPinConfig) {
            PinM Pin = UTL_GetPinMFromPgid(ii);
            int master_pin = (ii < MasterPins.size()) ? MasterPins[ii] : -1;
            PinM MPin = UTL_GetPinMFromPgid(master_pin);
            fprintf(file, "%s%20s %6d %20s %6d %11d %s\n", GetIndent(indent+1), 
                (const char *)Pin.GetName(), ii, (const char *)MPin.GetName(), master_pin, Parent.GetPinModeRowIndex(ii), Parent.GetLSAttr(ii).id());
        }
    }
    for (std::map<unsigned int, WFCGroup *>::const_iterator it1 = Groups.begin(); it1 != Groups.end(); ++it1)
        if (it1 -> second != NULL)
            it1 -> second -> DebugDump(file, indent+1);
    for (ii = 0; ii < AliasGroups.size(); ii++) {
        if (AliasGroups[ii].size() > 0) {
            PinM Pin = UTL_GetPinMFromPgid(ii);
            fprintf(file, "\n%sPin %s (%d) has %lu AliasGroups.\n", GetIndent(indent+1), (const char *)Pin.GetName(), ii, AliasGroups[ii].size());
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
    if ((pgid >= 0) && (pgid < PinConfigs.size()))
        return (PinConfigs[pgid] > NoPinConfig) ? true : false;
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
const char *WFCompilerSlice::
GetParentName() const
{
    static std::string rval; // persistent string that we can return a pointer to

    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid())
        rval = (const char *)wfcomp.GetParentName();
    else
        rval = "Unknown";
    return rval.c_str();
}

        // Get the Domain Name for the Slice
const char *WFCompilerSlice::
GetDomainName() const
{
    static std::string Buff;
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        int ndomains = wfcomp.GetNumDomains();
        for (int ii = 0; ii < ndomains; ii++) {
            if (wfcomp.GetDomainId(ii) == Slice.GetDomainId()) {
                Buff = (const char *)wfcomp.GetDomainName(ii);
                if (Buff.size() == 0)
                    return "Default";
                return Buff.c_str();
            }
        }
    }
    return "";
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

	// Validate Waveform usage
        int hwtype = WFCompilerManager::GetHardwareType();
        std::set<int> dr_error_done1, dr_error_done2;		// We want to process errors once per WaveformTable Row
        std::set<int> cp_error_done1, cp_error_done2;		// We want to process errors once per WaveformTable Row
        std::set<int>::iterator eit;
        for (pin = 0; pin < PinConfigs.size(); pin++) {
            if (PinConfigs[pin] > NoPinConfig) {
                int ncells = wfcomp.GetNumCCells(pin);
                for (ii = 0; ii < ncells; ii++) {
                    UTLCCellSupport ccell = wfcomp.GetCompositeCell(pin, ii);
                    UTLCCellSupport::UCellAliasInfoStruct ainfo = ccell.GetAliasInfo();
                    if (ccell.Valid()) {
                        int wfrowid = ccell.GetWFRowId();
                        if (wfrowid >= 0) {	// UTL_TimingResolver should only return an invalid wfrowid if dash WFTRef is used
                            for (int zz = 0; zz < xs_NumTransTableUsage; zz++) {
                                if (PinConfigs[pin] & xs_TransTableUsage[zz].Config) {
                                    const char *user_name = WFCompilerManager::instance() ->  GetTranslationTableName(xs_TransTableUsage[zz].TransDrive);
                                    if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_INPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                        if (ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, user_name) < 0) {
                                            eit = dr_error_done1.find(wfrowid);
                                            if (eit == dr_error_done1.end()) {
                                                dr_error_done1.insert(wfrowid);
                                                char buff[1024];
                                                PinM PMPin = UTL_GetPinMFromPgid(pin);
                                                UTLGCellSupport gcell = ccell.GetGCell();
                                                sprintf(buff, "PatternSetup %s, Pin %s, WFTRef %s, Alias %c, Waveform Row %s:\n Drive Waveform usage is not supported on %s.", 
                                                    (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)gcell.GetWFTRef(pin),
                                                    ccell.GetAlias(), (const char *)ccell.GetWFCellName(), user_name);
                                                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                            }
                                            status = false;
                                        }
                                        if (dr_error_done2.find(wfrowid) == dr_error_done2.end()) {
                                            dr_error_done2.insert(wfrowid);
                                            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                                            ccell.GetWaveformInfo(UTL_DriveWFType, events);
                                            for (int edge = 1; edge < events.size(); edge++) {
                                                if ((events[edge].second.Valid() == false) || (events[edge].second.GetFloatValue().Valid() == false)) {             // Missing expression, flag error
                                                    char buff[1024];
                                                    PinM PMPin = UTL_GetPinMFromPgid(pin);
                                                    sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Drive edge %d is missing a valid Expression.",
                                                         (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), edge);
                                                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                                    status = false;
                                                }
                                            }
                                        }
                                    }
                                    if ((ainfo.AliasDirection == UTLCCellSupport::AM_DIR_OUTPUT) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_MASK) || (ainfo.AliasDirection == UTLCCellSupport::AM_DIR_BOTH)) {
                                        if (ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, user_name) < 0) {
                                            eit = cp_error_done1.find(wfrowid);
                                            if (eit == cp_error_done1.end()) {
                                                cp_error_done1.insert(wfrowid);
                                                char buff[1024];
                                                PinM PMPin = UTL_GetPinMFromPgid(pin);
                                                UTLGCellSupport gcell = ccell.GetGCell();
                                                sprintf(buff, "PatternSetup %s, Pin %s, WFTRef %s, Alias %c, Waveform Row %s:\n Compare Waveform usage is not supported on %s.", 
                                                    (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)gcell.GetWFTRef(pin),
                                                    ccell.GetAlias(), (const char *)ccell.GetWFCellName(), user_name);
                                                wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                            }
                                            status = false;
                                        }
                                        if (cp_error_done2.find(wfrowid) == cp_error_done2.end()) {
                                            cp_error_done2.insert(wfrowid);
                                            std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                                            ccell.GetWaveformInfo(UTL_CompareWFType, events);
                                            for (int edge = 1; edge < events.size(); edge++) {
                                                if ((events[edge].second.Valid() == false) || (events[edge].second.GetFloatValue().Valid() == false)) {             // Missing expression, flag error
                                                    char buff[1024];
                                                    PinM PMPin = UTL_GetPinMFromPgid(pin);
                                                    sprintf(buff, "PatternSetup %s, Pin %s, WaveformTable Row %s: Compare edge %d is missing a valid Expression.",
                                                         (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), (const char *)ccell.GetWFCellName(), edge);
                                                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                                                    status = false;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if ((wfcomp.GetGroup(Slice, ccell.GetWFCGroupIndex()).IsPeriodDash()) && (ainfo.AliasSource != UTLCCellSupport::AM_SOURCE_PREV)) { // ccell with period dash
                            char alias = ccell.GetAlias();
                            for (auto it1 = AliasUsageInfo.begin(); it1 != AliasUsageInfo.end(); ++it1) {
                                if ((*it1).first == pin) { // found pin
                                    for (auto it2 = (*it1).second.begin(); it2 != (*it1).second.end(); ++it2) { // loop all wfc groups
                                        int wfcgroup_index = (*it2).first;
                                        auto it3  = (*it2).second.find(alias); // find alias in set
                                        if (it3 == (*it2).second.end()) {
                                           UTLWFCGroupSupport wfcg = wfcomp.GetGroup(Slice, wfcgroup_index);
                                           std::ostringstream errStr;
                                           errStr << "Unable to resolve PatternSetup '" << (const char *)wfcomp.GetParentName() << "' for Pin '" << UTL_GetPinName(pin) << "' alias character '" << alias << "' on vectors utilizing period dash(-). The system requires that the alias character '" << alias << "' is used on a pattern vector containing WFTRef '" << wfcg.GetName() << "' in order to use that alias character on a vector with period dash (-).";
                                           wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                                           status = false;
                                        }
                                    }
                                    break;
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

static int xs_GetClockMask(PINMODE_CLOCK clock)
{
    switch(clock) {
        case PMCLK_C0_SYNC:
        case PMCLK_C0_ASYNC:	return 1 << 1;
        case PMCLK_C1_SYNC:
        case PMCLK_C1_ASYNC: 	return 1 << 2;
        case PMCLK_C2_SYNC:
        case PMCLK_C2_ASYNC: 	return 1 << 3;
        case PMCLK_C3_SYNC:
        case PMCLK_C3_ASYNC: 	return 1 << 4;
        case PMCLK_T0:
        default:		return 1 << 0;		// default for clock is T0
    }
}

bool WFCompilerSlice::
ResolveWFCGroups()
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        bool status = true;
	// Figure out clock usage from PinModes
        int clock_mask = 0;			// assume T0 period
        for (int pin = 0; pin < PinConfigs.size(); pin++) {
            if (PinConfigs[pin] > NoPinConfig) {
                UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(pin);
                if (PMI.Valid())
                    clock_mask |= xs_GetClockMask(PMI.GetClockMode());
            }
        }
	// Figure out Dash usage
        HasDash = false;
        int ngroups = wfcomp.GetNumGroups(Slice);
        for (int gr = 0; gr < ngroups; gr++)
            if (wfcomp.GetGroup(Slice, gr).IsPeriodDash())
                HasDash = true;
	// Resolve Periods
        for (std::map<unsigned int, WFCGroup *>::iterator it1 = Groups.begin(); it1 != Groups.end(); ++it1)
            if ((it1 -> second != NULL) && (it1 -> second -> ResolvePeriods(clock_mask)) == false)
                status = false;
        return status;
    }
    return false;
}

static AliasGroup *AllocAliasGroup(XS::PinConfig config, int wftagid, int pin, WFCompilerSlice &slice)
{
    switch(config) {
        case MSDHW:
        case MSDHD:
        case MSDWD:	return new MSDAliasGroup(config, wftagid, pin, slice);
        case DIGHW:
        case DIGHD:
        case DIGWD:	return new DIGAliasGroup(config, wftagid, pin, slice);
        default:
            break;
    }
    return NULL;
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
        std::vector<std::vector<XS::AliasGroup *> > agroups(PinConfigs.size());
        for (pin = 0; pin < PinConfigs.size(); pin++) {
            if (PinConfigs[pin] > NoPinConfig) {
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
                                agroups[pin][wftagid] = AllocAliasGroup(PinConfigs[pin], wftagid, pin, *this);
                            agroups[pin][wftagid] -> AddCompositeCell(ccell.GetID());
			    if (wfcg.IsPeriodDash() == false)
                                AliasUsageInfo[pin][ccell.GetWFCGroupIndex()].insert(ccell.GetAlias());
                        }
                    }
                }
            }
        }
		// Compare each group of each pin to see if they have changed, transfer as needed
        for (pin = 0; pin < PinConfigs.size(); pin++) {
            if (PinConfigs[pin]) {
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
                    AliasGroups[pin][ii] -> Unsubmit();
                    delete AliasGroups[pin][ii];		// should cause it to release it's resources
                    AliasGroups[pin][ii] = NULL;
                    changed = true;
                }
            }
            AliasGroups[pin].clear();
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
        int ii, pin, gr;
        LSBitUnion.clear();
        LSBitUnion.resize(AliasGroups.size(), 0);
        for (pin = 0; pin < PinConfigs.size(); pin++) {
            if (PinConfigs[pin] >= 0) {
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
                    std::vector<int> ls_choice(NumWFCTypes, -1);
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                        if (AliasGroups[pin][ii] != NULL) {
                            std::vector<int> bits;
                            AliasGroups[pin][ii] -> GetLSBits(bits);
                            for (gr = 0; gr < bits.size(); gr++)
                                if (bits[gr] >= 0)
                                    ls_choice[gr] &= bits[gr];
                        }
                    }
                    bool pin_good = true;
                    for (gr = 0; gr < ls_choice.size(); gr++) {
                        if (ls_choice[gr] == 0) {		// Error condition
                            std::vector<int> ls_counts(NumLSModes, 0);
                            int ngroups_used = 0;
                            for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                                if (AliasGroups[pin][ii] != NULL) {
                                    ngroups_used++;
                                    std::vector<int> lsbits;
                                    AliasGroups[pin][ii] -> GetLSBits(lsbits);
                                    lsbits[gr] &= LSWFAll;
                                    for (int zz = 0; zz < NumLSModes; zz++)
                                        if (lsbits[gr] & (1 << zz))
                                            ls_counts[zz]++;
                                }
                            }
                            std::string ls_usage = GetWFCTypesName(WFCTypes(gr));
                            ls_usage += " Waveforms supporting ";
                            char buff1[32];
                            for (ii = 0; ii < NumLSModes; ii++) {
                                if (ii > 0)
                                    ls_usage += ", ";
                                ls_usage += GetLSModesName(LSModes(ii), (PinConfigs[pin] & AllHD) ? true : false);
                                sprintf(buff1, " = %d", ls_counts[ii]);
                                ls_usage += buff1;
                            }
                            char buff[4096];
                            PinM PMPin = UTL_GetPinMFromPgid(pin);
                            sprintf(buff, "PatternSetup %s, Pin %s: Cannot find a common XS waveform format in %d defined WaveformTable Rows:\n %s.", 
                                (const char *)wfcomp.GetParentName(), (const char *)PMPin.GetName(), ngroups_used, ls_usage.c_str());
                            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                            pin_good = false;
                        }
                    }
                    if (pin_good) {
                        for (gr = 0; gr < ls_choice.size(); gr++) {
                            if (ls_choice[gr] >= 0) {
     					// Pick first valid going downward
                                for (ii = (1 << NumLSModes); ii >= 1; ii--) {
                                    if (ls_choice[gr] & (1 << ii)) {
                                        ls_choice[gr] = 1 << ii;
                                        break;
                                    }
                                }
                            }
                        }
                        for (ii = 0; ii < ls_choice.size(); ii++)
                            if (ls_choice[ii] > 0)
                               LSBitUnion[pin] |= ls_choice[ii];	// This needs to be done before Build is called below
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

static double xs_timing_expression_callback(SITE site, const std::vector<double> &values, int lookup_id)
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
                xs_lookup_t LU(lookup_id);
                std::string info = wfc -> FormatCompressVarianceError(lookup_id, values);
                sprintf(buff, "PatternSetup \"%s\": FX %s usage error. Compressed timing changed differently. This issue is usually caused by the use of the DIGITAL.%s method or from shmoo of a WaveformTable %s.\n%s.\nTo correct this issue you can force timing to not compress by setting the Disable Compression field for this WaveformTable in the PatternSetup Clocking panel or if you are doing characterization you can Disable All Compression from the TestTool Services menu.",
                        (const char *)wfc -> GetParentName(), LU.IsPeriod() ? "Period timing" : "Pin Timing", LU.IsPeriod() ? "AdjustPeriod" : "AdjustTiming", LU.IsPeriod() ? "period expression" : "row edge expression", info.c_str());
                UTL_ReportWarning(buff);
            }
        }
        ret = values[0];
    }
    return ret;
}

static const char *xs_ClockNames[] = { "T0", "C0", "C1", "C2", "C3" };

std::string WFCompilerSlice::
FormatCompressVarianceError(int lookup_id, const std::vector<double> &vals) const
{
    std::string ret;
    xs_lookup_t LU(lookup_id);
    if (LU.IsPeriod()) {
        int pltsa = LU.Lts;
        int clock = LU.Mk;
        if ((pltsa >= 0) && (pltsa < CompressedPeriodIds.size()) && (clock >= 0) && (clock < CompressedPeriodIds[pltsa].size()) && (CompressedPeriodIds[pltsa][clock].first.size() > 1)) {
            int ii = 0;
            for (auto it1 = CompressedPeriodIds[pltsa][clock].first.begin(); it1 != CompressedPeriodIds[pltsa][clock].first.end(); ++it1) {
                UTLWFCGroupSupport gr(*it1);
                if (gr.Valid()) {
                    if (ii == 0) {
                        ret += "The following WaveformTable ";
                        ret += xs_ClockNames[clock];
                        ret += " periods were compressed together:";
                    }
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
        if ((itp != CompressedMarkerIds.end()) && (LU.Lts < itp -> second.size()) && (LU.Wfc < itp -> second[LU.Lts].size()) && (LU.Mk < itp -> second[LU.Lts][LU.Wfc].size()) && (itp -> second[LU.Lts][LU.Wfc][LU.Mk].first.size() > 1)) {
            int ii = 0;
            for (auto it1 = itp -> second[LU.Lts][LU.Wfc][LU.Mk].first.begin(); it1 != itp -> second[LU.Lts][LU.Wfc][LU.Mk].first.end(); ++it1) {
                if ((LU.Pin < AliasGroups.size()) && (*it1 < AliasGroups[LU.Pin].size()) && (AliasGroups[LU.Pin][*it1] != NULL)) {
                    if (ret.empty()) {
                        ret += "The following Waveform Cells were compressed together for Pin ";
                        PinM pinm = UTL_GetPinMFromPgid(LU.Pin);
                        ret += (const char *)pinm.GetName();
                        ret += ": ";
                    }
                    ret += AliasGroups[LU.Pin][*it1] -> FormatCompressVarianceError(WFCTypes(LU.Wfc), LU.Lts, LU.Mk, vals[ii]); 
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
        int ii, clock, wfc, pin;
		// Finish Resolve
        for (pin = 0; pin < AliasGroups.size(); pin++)
            for (ii = 0; ii < AliasGroups[pin].size(); ii++)
                if (AliasGroups[pin][ii] != NULL)
                    AliasGroups[pin][ii] -> FinishResolve();
        int hwtype = WFCompilerManager::GetHardwareType();
        static int CBHandle = -1;
        if (CBHandle < 0)		// This function returns negative numbers
            CBHandle = UTLWFCompilerSupport::AllocateCallbackFunction(hwtype, xs_timing_expression_callback);
    	// Clear previous LocalExprIds (incremental)
        for (ii = 0; ii < CompressedPeriodIds.size(); ii++)
            for (clock = 0; clock < CompressedPeriodIds[ii].size(); clock++)
                if ((CompressedPeriodIds[ii][clock].first.size() > 1) && (CompressedPeriodIds[ii][clock].second >= 0))	// have to check both because auto init puts a zero in second
                    wfcomp.DeleteLocalExpression(CompressedPeriodIds[ii][clock].second);
        CompressedPeriodIds.clear();
        for (auto it1 = CompressedMarkerIds.begin(); it1 != CompressedMarkerIds.end(); ++it1)
            for (ii = 0; ii < it1 -> second.size(); ii++)
                for (wfc = 0; wfc < it1 -> second[ii].size(); wfc++)
                    for (int mk = 0; mk < it1 -> second[ii][wfc].size(); mk++)
                        if ((it1 -> second[ii][wfc][mk].first.size() > 1) && (it1 -> second[ii][wfc][mk].second >= 0))	// have to check both because auto init puts a zero in second
                            wfcomp.DeleteLocalExpression(it1 -> second[ii][wfc][mk].second);
        CompressedMarkerIds.clear();
	// Find compressed period and edges 
        ResAllocatorSlice *RAS = GetResourceAllocator();
        if (RAS != NULL) {
            int wfcompid = Parent.GetWFCompilerId();
    		// Collect period info
            std::vector<std::vector<std::set<int> > > expr_ids;
            for (auto it1 = Groups.begin(); it1 != Groups.end(); ++it1) {
                UTLWFCGroupSupport gr(it1 -> first);
                if (gr.Valid()) {
                    int pltsa = RAS -> GetPeriodLTSA(gr.GetWFTName());
                    for (clock = 0; clock < MaxPeriodValues; clock++) {
                        int expr_id = it1 -> second -> GetLocalExprId(clock);
                        if ((expr_id >= 0) && (pltsa >= 0)) {
                            if (pltsa >= CompressedPeriodIds.size())
                                CompressedPeriodIds.resize(pltsa + 1);
                            if (clock >= CompressedPeriodIds[pltsa].size())
                                CompressedPeriodIds[pltsa].resize(MaxPeriodValues);
                            if (pltsa >= expr_ids.size())
                                expr_ids.resize(pltsa + 1);
                            if (clock >= expr_ids[pltsa].size())
                                expr_ids[pltsa].resize(MaxPeriodValues);
                            CompressedPeriodIds[pltsa][clock].first.insert(it1 -> first);
                            expr_ids[pltsa][clock].insert(expr_id);
                        }
                    }
                }
            }
		// Create intermediate period expressions as needed
            for (ii = 0; ii < CompressedPeriodIds.size(); ii++) {
                for (clock = 0; clock < CompressedPeriodIds[ii].size(); clock++) {
                    if ((CompressedPeriodIds[ii][clock].first.size() > 1) && (ii < expr_ids.size()) && (clock < expr_ids[ii].size()) && (expr_ids[ii][clock].size() > 1)) {
                        char buff1[16384];
                        buff1[0] = '\0';
                        int num = 0;
                        for (auto it2 = expr_ids[ii][clock].begin(); it2 != expr_ids[ii][clock].end(); ++it2) {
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
                            CompressedPeriodIds[ii][clock].second = wfcomp.AllocateLocalExpression();
                            xs_lookup_t LU;
                            LU.Set(SliceIndex, ii, clock);
                            wfcomp.ChangeLocalExpression(CompressedPeriodIds[ii][clock].second, CBHandle, (int)LU, buff1);
                        }
                    }
                }
            }
    		// Collect pin info
            int mm;
            for (pin = 0; pin < MasterPins.size(); pin++) {
                if ((MasterPins[pin] == pin) && (pin < AliasGroups.size())) {
                    for (int wfc = 0; wfc < NumWFCTypes; wfc++) {
                        if (PinConfigs[pin] & PinConfInfo[wfc].Conf) {
                            std::vector<std::vector<std::set<int> > > meids;
                            for (ii = 0; ii < AliasGroups[pin].size(); ii++) {
                                if (AliasGroups[pin][ii] != NULL) {
                                    const std::set<unsigned int> &ccells = AliasGroups[pin][ii] -> GetCompositeCells();
                                    for (auto it1 = ccells.begin(); it1 != ccells.end(); ++it1) {
                                        UTLCCellSupport ccell(*it1);
                                        if (ccell.Valid()) {
                                            int mm;
                                            int lts = AliasGroups[pin][ii] -> GetLTSA(PinConfInfo[wfc].Conf, *it1, mm);
                                            if (lts >= 0) {
                                                if (lts >= CompressedMarkerIds[pin].size())
                                                    CompressedMarkerIds[pin].resize(lts + 1);
                                                if (wfc >= CompressedMarkerIds[pin][lts].size())
                                                    CompressedMarkerIds[pin][lts].resize(wfc + 1);
                                                if (CompressedMarkerIds[pin][lts][wfc].empty())
                                                    CompressedMarkerIds[pin][lts][wfc].resize(NMarkers);
                                                if (lts >= meids.size())
                                                    meids.resize(lts + 1);
                                                if (meids[lts].empty())
                                                    meids[lts].resize(NMarkers);
                                                for (int mk = 0; mk < NMarkers; mk++) {
                                                    int expr_id = AliasGroups[pin][ii] -> GetLocalExprId(WFCTypes(wfc), lts, mk);
                                                    if (expr_id >= 0) {
                                                        CompressedMarkerIds[pin][lts][wfc][mk].first.insert(ii);
                                                        meids[lts][mk].insert(expr_id);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            for (ii = 0; ii < CompressedMarkerIds[pin].size(); ii++) {
                                for (int mk = 0; mk < NMarkers; mk++) {
                                    if ((wfc < CompressedMarkerIds[pin][ii].size()) && (mk < CompressedMarkerIds[pin][ii][wfc].size()) && (CompressedMarkerIds[pin][ii][wfc][mk].first.size() > 1) && (ii < meids.size()) && (mk < meids[ii].size()) && (meids[ii][mk].size() > 1)) {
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
                                            CompressedMarkerIds[pin][ii][wfc][mk].second = wfcomp.AllocateLocalExpression();
                                            xs_lookup_t LU;
                                            LU.Set(SliceIndex, pin, ii, wfc, mk);
                                            wfcomp.ChangeLocalExpression(CompressedMarkerIds[pin][ii][wfc][mk].second, CBHandle, (int)LU, buff1);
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
    
int WFCompilerSlice::
GetCompressedPeriod(int pltsa, int clock) const
{
    if ((pltsa >= 0) && (pltsa < CompressedPeriodIds.size()) && (clock >= 0) && (clock < CompressedPeriodIds[pltsa].size()) && (CompressedPeriodIds[pltsa][clock].first.size() > 1))
        return CompressedPeriodIds[pltsa][clock].second;
    return -1;
}

int WFCompilerSlice::
GetCompressedTiming(int pin, int wfc, int mk, int lts) const
{
    auto it1 = CompressedMarkerIds.find(pin);
    if ((it1 != CompressedMarkerIds.end()) && (lts >= 0) && (lts < it1 -> second.size()) && (wfc >= 0) && (wfc < it1 -> second[lts].size()) && (mk >= 0) && (mk < it1 -> second[lts][wfc].size()) && (it1 -> second[lts][wfc][mk].first.size() > 1))
        return it1 -> second[lts][wfc][mk].second;
    return -1;
}

std::set<int> WFCompilerSlice::
GetCompressAliasGroups(int pin, int wfc, int lts, int mk) const
{
    std::set<int> ret;
    auto it1 = CompressedMarkerIds.find(pin);
    if ((it1 != CompressedMarkerIds.end()) && (lts >= 0) && (lts < it1 -> second.size()) && (wfc >= 0) && (wfc < it1 -> second[lts].size())) {
        if (mk < 0) {
            for (int mk = 0; mk < it1 -> second[lts][wfc].size(); mk++) {
                for (auto it2 = it1 -> second[lts][wfc][mk].first.begin(); it2 != it1 -> second[lts][wfc][mk].first.end(); it2++)
                    ret.insert(*it2);
            }
        }
        else if ((mk >= 0) && (mk < it1 -> second[lts][wfc].size()))
            ret = it1 -> second[lts][wfc][mk].first;
    }
    return ret;
}

bool WFCompilerSlice::
ProcessPeriodMCL(const ResAllocatorSlice &RAS)
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        UTL::Expression all_pin_ee = RAS.GetPinsExpr();
        int wfcompid = Parent.GetWFCompilerId();
        int hwtype = WFCompilerManager::GetHardwareType();
        int handle = GetPeriodMCLHandle();
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("global_xs_digital") -> GetDriverID();
        if (handle >= 0) {
            bool status = true;
            wfcomp.ResetMCL(handle);					// clear it before we rebuild it
            unsigned int segment_id = ResAllocatorManager::GetSetupSegId(ID, GetSlice());
            int ii = 0, pin = 0;
            Expression t0_expr = Parent.GetT0Expr();
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driverId, SWABORTPAT, /* all_pin_ee */ UTL_VOID, t0_expr, 0, segment_id);
            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driverId, PSTT, /* all_pin_ee */ UTL_VOID, t0_expr, HasDash ? EVr_PSTT_ENABLE_GLOBAL_HOLD : EVr_PSTT_DISABLE_GLOBAL_HOLD, segment_id);
		// Process Period expressions
            std::map<unsigned int, WFCGroup *>::iterator it1;
            std::set<int> plts_done;
            for (it1 = Groups.begin(); it1 != Groups.end(); ++it1) {
                UTLWFCGroupSupport gr(it1 -> first);
                if (gr.Valid()) {
                    int pltsa = RAS.GetPeriodLTSA(gr.GetWFTName());
                    if ((pltsa >= 0) && (plts_done.find(pltsa) == plts_done.end())) {
                       plts_done.insert(pltsa);
                       int expr_id = GetCompressedPeriod(pltsa, 0);
                       if (expr_id < 0)
                           expr_id = it1 -> second -> GetLocalExprId(0);	// T0 period
                       if (expr_id >= 0) {
                           UTL::Expression ee = wfcomp.GetLocalExpression(expr_id);
                           bool is_dvm = Slice.GetDataRatio() == 2 ? true : false;
                           wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driverId, is_dvm ? TSPERIOD : TSPERIOD_SVM, /* all_pin_ee */ UTL_VOID, ee, pltsa, segment_id);
                       }
                        for (int per = 1; per < MaxPeriodValues; per++) {
                            expr_id = GetCompressedPeriod(pltsa, per);
                            if (expr_id < 0)
                                expr_id = it1 -> second -> GetLocalExprId(per);
                            if (expr_id >= 0) {
                                UTL::Expression ee = wfcomp.GetLocalExpression(expr_id);
                                for (int pin = 0; pin < MasterPins.size(); pin++) {
                                    if ((PinConfigs[pin] > NoPinConfig) && (pin < MasterPins.size()) && (MasterPins[pin] == pin)) {
                                        UTLPinModeInfoSupport PMI = wfcomp.GetPinModeInfo(pin);
                                        if (PMI.Valid() && (xs_GetClockMask(PMI.GetClockMode()) & (1 << per)))  {
                                            UTL::Expression pg = RAS.GetMasterPinExpr(pin);
                                            wfcomp.AddMarkerHardwareCell(handle, hwtype, DIGITAL_PR_MCL_TIMING, driverId, FASCPER, pg, ee, pltsa, segment_id);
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
    }
    return false;
}

bool WFCompilerSlice::
ProcessPinMCL(const ResAllocatorSlice &RAS)
{
    UTLWFCompilerSupport wfcomp(ID);
    if (wfcomp.Valid()) {
        int wfcompid = Parent.GetWFCompilerId();
        int hwtype = WFCompilerManager::GetHardwareType();
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("global_xs_digital") -> GetDriverID();
        int handle = GetMarkerMCLHandle();
        if (handle >= 0) {
            int pin, ii, edge, wfctype;
            bool status = true;
            wfcomp.ResetMCL(handle);					// clear it before we rebuild it
            unsigned int segment_id = ResAllocatorManager::GetSetupSegId(ID, GetSlice());
            for (pin = 0; pin < MasterPins.size(); pin++) {
                if ((MasterPins[pin] == pin) && (pin < AliasGroups.size())) {
			// Generate MCL content
                    UTL::Expression pg = RAS.GetMasterPinExpr(pin);
                    int flags = 0;
                    std::vector<std::vector<std::vector<bool> > > done(NumWFCTypes);
                    for (wfctype = 0; wfctype < NumWFCTypes; wfctype++) {
                        done[wfctype].resize(TOTAL_WAVEFORM_SETS);
                        for (ii = 0; ii < TOTAL_WAVEFORM_SETS; ii++)
                            done[wfctype][ii].resize(NMarkers + 1, false);		// the extra flag is for WFCType specific flagging
                    }
                    for (ii = 0; ii < AliasGroups[pin].size(); ii++)
                        if (AliasGroups[pin][ii] != NULL) 		// AliasGroups are indexed by WFTAliasGroupId so there are spaces
                            AliasGroups[pin][ii] -> ProcessPinMCL(handle, hwtype, driverId, pg, flags, segment_id, done);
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

// Clear out AliasGroups for a pin that is changing
void WFCompilerSlice::
ClearAliasGroups(int pin)
{
    if ((pin >= 0) && (pin < AliasGroups.size())) {
        for (int ii = 0; ii < AliasGroups[pin].size(); ii++)
            if (AliasGroups[pin][ii] != NULL)
                delete AliasGroups[pin][ii];
        AliasGroups[pin].clear();
    }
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
// ***************************************************************************** 
// WFCGroup class

WFCGroup::
WFCGroup(unsigned int id, WFCompilerSlice &parent) : ID(id), Parent(parent), UserPeriod(), UserPeriodStr(), LocalExprId(), ExprMask(0), WFTNameID(UTLBaseWrapper::InvalidID), PeriodDash(false), DisableComp(false)
{
    UTLWFCGroupSupport wfcg(id);
    if (wfcg.Valid()) {
        WFTNameID = wfcg.GetWFTName().GetID();
        PeriodDash = wfcg.IsPeriodDash();
    }
}

WFCGroup::
~WFCGroup()
{
    Zap();
}

UTLWFTNameSupport WFCGroup::
GetWFTName() const
{
    return UTLWFTNameSupport(WFTNameID);
}

// The generic WFCompiler returns a Period expression that has an expression function in it. That
// function hides the original user expression of the WaveformTable from the ResolvePeriods code
// below. This code grabs the first level of the expression ancestry which will contain both the
// user period expression as well as the BasePeriod expression. We cache this string so we can
// tell when either expression is changed.
static const char *xs_GetClockName(int per)
{
    switch(per) {
        case 0:		return "T0";
        case 1:		return "C1";
        case 2:		return "C2";
        case 3:		return "C3";
        case 4:		return "C4";
        default:	return "??";
    }
}

static void xs_StuffUserStrings(const UTL::Expression &ee, std::string &str)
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
    }
}

#define xs_DASH_STR "DASH"

// Resolve Task 
bool WFCGroup::
ResolvePeriods(int clock_mask)
{
    UTLWFCGroupSupport wfcg(ID);
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if (wfcomp.Valid() && wfcg.Valid()) {
        bool status = true;
        std::vector<Expression> pers(MaxPeriodValues, UTL_VOID);
        std::vector<std::string> per_strs(MaxPeriodValues);
        UserPeriodStr.resize(MaxPeriodValues);			// insure it is allocated
        bool changing = false;
        if (PeriodDash) {
            for (int per = 0; per < MaxPeriodValues; per++) {
                if ((UserPeriodStr.size() <= per) || (UserPeriodStr[per] != xs_DASH_STR))
                    changing = true;
                per_strs[per] = xs_DASH_STR;
            }
        }
        else {
            for (int per = 0; per < MaxPeriodValues; per++) {
                Expression ee = (per == 0) ? wfcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0) : wfcg.GetPeriod(UTLWFCGroupSupport::CLOCK, per - 1);
                xs_StuffUserStrings(ee, per_strs[per]);
                if (ee.Valid() && (per_strs[per].size() > 0) && (ee.GetFloatValue() != UTL_VOID)) {
                    if ((UserPeriodStr[per] != per_strs[per]) || (DisableComp != wfcg.GetDisableCompression())) 	// It's changing
                        changing = true;
                    pers[per] = ee;
                }
                else if (clock_mask & (1 << per)) {
                    char buff[1024];
                    sprintf(buff, "PatternSetup %s, WFTRef %s: PinModes are using %s Period but the Expression is not properly defined.",
                        (const char *)wfcomp.GetParentName(), (const char *)wfcg.GetName(), xs_GetClockName(per));
                    wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
                    status = false;
                }
            }
        }
        if (status && changing) {
            Zap();
            UserPeriod = pers;
            UserPeriodStr = per_strs;
            ExprMask = clock_mask;
            DisableComp = wfcg.GetDisableCompression();
            ResAllocatorSlice *RA = Parent.GetResourceAllocator();
            if (RA != NULL)
                    RA -> SubmitPeriod(Parent.GetWFCompilerId(), wfcg.GetWFTName(), UserPeriod, wfcg.GetWaveformTableIds(), DisableComp);
        }
        return status;
    }
    return false;
}

// Get the number of clock edges available
int WFCGroup::
GetNumClocks() const
{
    return UserPeriod.size();
}

// Get the local Period expression for this WFCGroup
int WFCGroup::
GetLocalExprId(int clock) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if ((wfcomp.Valid()) && (ExprMask & (1 << clock)) && (clock < UserPeriod.size()) && UserPeriod[clock].Valid()) {
        if (clock >= LocalExprId.size())
            ((WFCGroup *)this) -> LocalExprId.resize(MaxPeriodValues, -1);
        if (LocalExprId[clock] < 0)
            ((WFCGroup *)this) -> LocalExprId[clock] = wfcomp.AllocateLocalExpression(((WFCGroup *)this) -> UserPeriod[clock]);
        return LocalExprId[clock];
    }
    return -1;
}

// Get period value 
double WFCGroup::
GetPeriod(int clock) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    if ((wfcomp.Valid()) && (ExprMask & (1 << clock)) && (clock < UserPeriod.size()) && UserPeriod[clock].Valid()) {
        FloatM val = UserPeriod[clock].GetFloatValue();
        if (val.Valid())
            return (double)(val[*(ActiveSites.Begin())]);
    }
    return 0.0;
}

// Reset the class to initial state for incremental update 
void WFCGroup::
Zap()
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    UTLWFCGroupSupport wfcg(ID);
    ResAllocatorSlice *RAS = Parent.GetResourceAllocator();
    if ((WFTNameID != UTLBaseWrapper::InvalidID) && (RAS != NULL))
        RAS -> UnsubmitPeriod(Parent.GetWFCompilerId(), UTLWFTNameSupport(WFTNameID));
    if (wfcomp.Valid()) {
        for (int ii = 0; ii < LocalExprId.size(); ii++)
            if (LocalExprId[ii] >= 0) 
                wfcomp.DeleteLocalExpression(LocalExprId[ii]);
        LocalExprId.clear();
        UserPeriod.clear();
       
    }
}

// returns true if I belong to a WFTRef "-"
bool WFCGroup::
IsPeriodDash() const
{
    return PeriodDash;
}

void WFCGroup::
DebugDump(FILE *file, int indent) const
{
    UTLWFCGroupSupport wfcg(ID);
    if (wfcg.Valid()) {
        fprintf(file, "%sWFCGroup 0x%08X %s:\n", GetIndent(indent), ID, (const char *)wfcg.GetName());
        for (int per = 0; per < UserPeriod.size(); per++) {
            if (ExprMask & (1 << per))
                fprintf(file, "%sClock Period %s: LEID %4d, %s (%s)\n", GetIndent(indent+1), xs_GetClockName(per), (per < LocalExprId.size()) ? LocalExprId[per] : -1,
                UserPeriod[per].Valid() ? (const char *)UserPeriod[per].GetInputString() : "UTL_VOID", UserPeriod[per].Valid() ? (const char *)UserPeriod[per].GetDisplayString() : "");
        }
    }
    else
        fprintf(file, "%sWFCGroup 0x%08X is Invalid\n", GetIndent(indent), ID);
}


// ***************************************************************************** 
// AliasGroup class

AliasGroup::
AliasGroup(PinConfig config, int alias_group_id, int pin, WFCompilerSlice &parent) : 
		Status(AliasGroupNoStatus), WFTAliasGroup(alias_group_id), Parent(parent), Conf(config),
                Pin(pin), AliasUsage(0), CCells(), PeriodDash(false), WFTableRowId(-1)
{
}

AliasGroup::
AliasGroup(PinConfig config, const AliasGroup &ot) : WFTAliasGroup(ot.WFTAliasGroup), Parent(ot.Parent), Pin(ot.Pin), AliasUsage(ot.AliasUsage), Status(ot.Status),
		CCells(ot.CCells), WFTableRowId(ot.WFTableRowId)
{
    if (ot.Conf != Conf) { 
        throw std::runtime_error("Internal issue 1 in XS::AliasGroup:AliasGroup(const AliasGroup &)"); 
    }
}

AliasGroup::
~AliasGroup()
{
}
 
AliasGroup &AliasGroup::
operator=(const AliasGroup &ot)
{
    if (ot.Conf == Conf) {
        Status = ot.Status;
        WFTAliasGroup = ot.WFTAliasGroup;
        AliasUsage = ot.AliasUsage;
        CCells = ot.CCells;
        WFTableRowId = ot.WFTableRowId;
	VCopy(ot);
    }
    else
       { throw std::runtime_error("Internal issue 1 in XS::AliasGroup::operator="); }
    return *this;
}

// Get my parent's parent
WFCompilerSlice &AliasGroup::
GetParent() const
{
    return Parent;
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
    if ((WFTAliasGroup == ot.WFTAliasGroup) && (CCells == ot.CCells) && (WFTableRowId == ot.WFTableRowId))
        return true;
    return false;
}

bool AliasGroup::
operator!=(const AliasGroup &ot) const
{
    return ((*this) == ot) ? false : true;
}

// Return the AliasGroupId this class represents
int AliasGroup::
GetWFTAliasGroupId() const
{
    return WFTAliasGroup;
}

int AliasGroup::
GetPin() const
{
    return Pin;
}

// returns true if I belong to a WFTRef DASH
bool AliasGroup::
IsPeriodDash() const
{
    return PeriodDash;
}

// Unsubmit a submitted AliasGroup
void AliasGroup::
Unsubmit()
{
    ResAllocatorSlice *RAS = Parent.GetResourceAllocator();
    if ((RAS != NULL) && (Pin >= 0)) {
        int wfcompid = Parent.GetWFCompilerId();
        RAS -> Unsubmit(wfcompid, Pin, WFTAliasGroup);
    }
}

// Set the Composite Cells for the group
void AliasGroup::
AddCompositeCell(unsigned int id)
{
    if (id != UTLBaseWrapper::InvalidID) {
        CCells.insert(id);
        if ((Status & AliasGroupSetup) == 0) {
            UTLWFCompilerSupport wfcomp(Parent.GetID());
            UTLCCellSupport ccell(id);
            int group_loc = ccell.GetWFCGroupIndex();
            UTLWFCGroupSupport wfcgroup = wfcomp.GetGroup(Parent.GetSlice(), group_loc);
            PeriodDash = wfcgroup.IsPeriodDash();
        }
        SetStatusBit(AliasGroupSetup);
    }
}

// Get the set of Composite Cells for the group
const std::set<unsigned int> &AliasGroup::
GetCompositeCells() const
{
    return CCells;
}

// Reset the class to initial state for incremental update 
void AliasGroup::
Zap()
{
    WFTAliasGroup = -1;
    AliasUsage = 0;
    CCells.clear();
    Status = AliasGroupNoStatus;
}

// Get generic WFCompiler for my Parent
UTLWFCompilerSupport AliasGroup::
GetGenericCompiler() const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    return wfcomp;
}

// Get generic WFCGroup for my WFTRef
UTLWFCGroupSupport AliasGroup::
GetWFCGroup() const
{
    if (CCells.size() > 0) {
        UTLCCellSupport ccell(*(CCells.begin()));
        if (ccell.Valid()) {
            UTLWFCompilerSupport wfcomp(Parent.GetID());
            int group_loc = ccell.GetWFCGroupIndex();
            UTLWFCGroupSupport wfcgroup = wfcomp.GetGroup(Parent.GetSlice(), group_loc);
            return wfcgroup;
        }
    }
    return UTLWFCGroupSupport();
}

void AliasGroup::
DebugDump(FILE *file, int indent) const
{
    UTLWFCompilerSupport wfcomp(Parent.GetID());
    UTLAliasMapSupport amap = wfcomp.GetPinAliasMap(Pin);
    WFTAliasGroupId id(WFTAliasGroup);
    UTLWFTNameSupport ns(id.GetWFTNameId());
    PinM PMPin = UTL_GetPinMFromPgid(Pin);
    fprintf(file, "%sAliasGroup for %s, WFTAliasGroupId %d (%s, %d): Status 0x%X, Alias set: ", GetIndent(indent), 
        (const char *)PMPin.GetName(), WFTAliasGroup, (const char *)ns.GetName(), id.GetAliasGroupId(), Status);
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
    fprintf(file, "\n");
}

std::map<unsigned int, std::map<int, UTLAliasMapSupport::UTLAliasInfo> > AliasGroup::AliasMapInfo;
std::map<unsigned int, std::map<char, int> > AliasGroup::AliasCharLookup;

const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &AliasGroup::
GetAliasMapInfo(unsigned int alias_map_id)
{
	// This structure contains a cache of all the information for each alias_id

    std::map<unsigned int, std::map<int, UTLAliasMapSupport::UTLAliasInfo> >::iterator it1 = AliasMapInfo.find(alias_map_id);
    if (it1 != AliasMapInfo.end()) 
        return it1 -> second;
		// new AliasMap, build the information
    UTLAliasMapSupport amap(alias_map_id);
    if (amap.Valid()) {
        std::map<int, UTLAliasMapSupport::UTLAliasInfo> aminfo;
        std::map<char, int> alias_lu;
        int ngroups = amap.GetNumAliasGroups();
        for (int gi = 0; gi < ngroups; gi++) {
            int nalias = amap.GetNumAliases(gi);
            for (int ai = 0; ai < nalias; ai++) {
                UTLAliasMapSupport::UTLAliasInfo ainfo = amap.GetAliasInfo(gi, ai);
                if (ainfo.AliasId >= 0) {
                    aminfo[ainfo.AliasId] = ainfo;
                    alias_lu[ainfo.Alias] = ainfo.AliasId;
                }
            }
        }
        AliasMapInfo[alias_map_id] = aminfo;
        AliasCharLookup[alias_map_id] = alias_lu;
        return AliasMapInfo[alias_map_id];
    }
    throw std::runtime_error("Internal issue 1 in XS::GetAliasInfo");
}

const UTLAliasMapSupport::UTLAliasInfo &AliasGroup::
GetAliasInfo(unsigned int alias_map_id, int alias_id)
{
    const std::map<int, UTLAliasMapSupport::UTLAliasInfo> &amapinfo = GetAliasMapInfo(alias_map_id);
    std::map<int, UTLAliasMapSupport::UTLAliasInfo>::const_iterator it1 = amapinfo.find(alias_id);
    if (it1 != amapinfo.end())
        return it1 -> second;
    throw std::runtime_error("Internal issue 1 in XS::AliasGroup::GetAliasInfo");
}

const std::map<char, int> &AliasGroup::
GetAliasCharToId(unsigned int alias_map_id)
{
    (void)AliasGroup::GetAliasMapInfo(alias_map_id);                    // this is needed first to load the first lookup
    return AliasCharLookup[alias_map_id];
}

// ***************************************************************************** 
// PinModeRow class

PinModeRow::
PinModeRow(unsigned int id, WFCompiler &parent, PinConfig conf, int pgid) : ID(id), Parent(parent), Config(conf), IsDirty(true), Pins(UTL_VOID),
		Mux(), Diff(PMDIF_NOT_DEFINED), Drive(PMDRV_NOT_DEFINED), Compare(PMCMP_NOT_DEFINED), Load(), Clock(PMCLK_NOT_DEFINED),
		MSDHWInfo(*this), MSDHDInfo(*this), DIGHWInfo(*this), DIGHDInfo(*this)
{
    AddPin(pgid);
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

// Update the PinConfig for additional pins sharing this Row
void PinModeRow::
UpdatePinConfig(PinConfig conf)
{
   PinConfig new_conf = PinConfig(conf | Config);
   if (new_conf != Config) {
       Config = new_conf; 
       IsDirty = true;
   }
}

void PinModeRow::
AddPin(int pgid)
{
    Pins += UTL_GetPinMFromPgid(pgid);
}

bool PinModeRow::
HasChanged(const PinModeRow &ot) const
{
    UTLPinModeInfoSupport oPMI(ot.ID);
    if (IsDirty || (oPMI.Valid() == false))
        return true;
	// Look for changes that can cause different resolve of the waveforms
		// Drive change can mean that full waveform resolve is needed
    if (ot.Pins != Pins)
        return true;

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

     PINMODE_LOAD load = oPMI.GetLoadMode();
     if (load == PMLD_NOT_DEFINED)
         load = PMLD_OFF;
     if (load != Load)
         return true;
		// Diff change can mean that full waveform resolve is needed
    PINMODE_DIFF odiff = oPMI.GetDiffMode();
    if (odiff == PMDIF_NOT_DEFINED)
        odiff = PMDIF_NONE;
    if (odiff != Diff)
        return true;

    PINMODE_MUX mux = oPMI.GetMuxMode();
    if (mux == PMMUX_NOT_DEFINED)
        mux = PMMUX_NONE;
    if (mux != Mux)
        return true;
		// Clock change can mean that full waveform resolve is needed
    PINMODE_CLOCK oclock = oPMI.GetClockMode();
    if (oclock == PMCLK_NOT_DEFINED)
        oclock = PMCLK_T0;
    if (oclock != Clock)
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
        utl_IPinML ipins = UTL_GetInternalPinML(Pins);
        const utl_HWAttr hw_attr = ipins.GetAllTypes();
        UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
        int fx1_hwtype = RM -> GetHardwareType("FX1");
        int fxhv_hwtype = RM -> GetHardwareType("FXHV");

	// Validate Mux usage
        Mux = PMI.GetMuxMode();
        if (Mux == PMMUX_NOT_DEFINED)
            Mux = PMMUX_NONE;
        if (Mux == PMMUX_QUAD)  {
            sprintf(buff, "PatternSetup %s, %s: Mux Mode assigned to %s which is not supported on XS digital.", Parent.GetParentName(), buff1, "QuadMux");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

	// All possible Drive usage is valid on XS1
        Drive = PMI.GetDriveMode();
        if (Drive == PMDRV_NOT_DEFINED)
            Drive = PMDRV_PATTERN;

	// Validate Compare usage
        Compare = PMI.GetCompareMode();
        if (Compare == PMCMP_NOT_DEFINED)
            Compare = PMCMP_PATTERN;
        if (Compare == PMCMP_SRC_SYNC) {
            sprintf(buff, "PatternSetup %s, %s: Compare Mode assigned to %s which is not supported on XS digital.", Parent.GetParentName(), buff1, "SourceSync");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

	// Validate Load usage
        Load = PMI.GetLoadMode();
        if (Load == PMLD_NOT_DEFINED)
           Load = PMLD_OFF;
        if (Load == PMLD_RLOAD) {
            sprintf(buff, "PatternSetup %s, %s: Load Mode assigned to %s which is not supported on XS digital.", Parent.GetParentName(), buff1, "RLoad");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Load == PMLD_VTT) && hw_attr.Contains(fxhv_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Load Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FXHV", "VTT", "FXHV");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Load == PMLD_HVTT) && hw_attr.Contains(fxhv_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Load Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FXHV", "HVTT", "FXHV");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Load == PMLD_HVTT) && hw_attr.Contains(fx1_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Load Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FX1", "HVTT", "FX1");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }

	// Validate Clock usage
        Clock = PMI.GetClockMode();
        if (Clock == PMCLK_NOT_DEFINED)
            Clock = PMCLK_T0;

	// Validate Diff usage
        Diff = PMI.GetDiffMode();
        if (Diff == PMDIF_NOT_DEFINED)
            Diff = PMDIF_NONE;
        if ((Diff == PMDIF_BIDIRECT) && hw_attr.Contains(fxhv_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Diff Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FXHV", "Diff Bidirect", "FXHV");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Diff == PMDIF_IN) && hw_attr.Contains(fxhv_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Diff Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FXHV", "Diff Input", "FXHV");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Diff == PMDIF_BIDIRECT) && hw_attr.Contains(fx1_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Diff Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FX1", "Diff Bidirect", "FX1");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Diff == PMDIF_IN) && hw_attr.Contains(fx1_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Diff Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FX1", "Diff Input", "FX1");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        if ((Diff == PMDIF_OUT) && hw_attr.Contains(fx1_hwtype)) {
            sprintf(buff, "PatternSetup %s, %s: Contains %s pins and Diff Mode assigned to %s which is not supported on %s.", Parent.GetParentName(), buff1, "FX1", "Diff Output", "FX1");
            wfcomp.CompileError(WFCompilerManager::GetHardwareType(), UTLBaseWrapper::Critical, buff);
            status = false;
        }
        return status;
    }
    return false;
}

bool PinModeRow::
Resolve()
{
    bool status = true;
    if ((Config & MSDHW) && (MSDHWInfo.Resolve() == false))
        status = false;
    if ((Config & MSDHD) && (MSDHDInfo.Resolve() == false))
        status = false;
    if ((Config & DIGHW) && (DIGHWInfo.Resolve() == false))
        status = false;
    if ((Config & DIGHD) && (DIGHDInfo.Resolve() == false))
        status = false;
    if (status)
        IsDirty = false;
    return status;
}

int PinModeRow::
GetPinModeSignature(PinConfig conf) const
{
//  1  1  1  1  1  1  1  1  1
//  9  8  7  6  5  4  3  2  1  0  9  8  7  6  5  4  3  2  1  0
// ------------------------------------------
// [   LSBitUnion   ][  Clock   ][C][ Drive ][Mux ][  Config  ]
    int rconf = conf & Config;
    int bits = (rconf & 0xF) | ((Mux & 3) << 4) | ((Drive & 7) << 6) | ((Compare & 1) << 9) | ((Clock & 0xF) << 10);
	// Optional additional bits above bit 19
    if (rconf & MSDHW)
        bits |= MSDHWInfo.GetPinModeSignature();
    if (rconf & MSDHD)
        bits |= MSDHDInfo.GetPinModeSignature();
    if (rconf & DIGHW)
        bits |= DIGHWInfo.GetPinModeSignature();
    if (rconf & DIGHD)
        bits |= DIGHDInfo.GetPinModeSignature();
    return bits;
}


// Return a string representing the user mode setup
std::string PinModeRow::
GetUserDesc() const
{
    char buff[4096];
    sprintf(buff, "Drive %s, Compare %s, Load %s, Clock %s, Mux %s, Diff %s", (const char *)UTLPinModeInfoSupport::GetPinModeDriveName(Drive),
        (const char *)UTLPinModeInfoSupport::GetPinModeCompareName(Compare), (const char *)UTLPinModeInfoSupport::GetPinModeLoadName(Load),
        (const char *)UTLPinModeInfoSupport::GetPinModeClockName(Clock), (const char *)UTLPinModeInfoSupport::GetPinModeMuxName(Mux),
        (const char *)UTLPinModeInfoSupport::GetPinModeDiffName(Diff));
    std::string str = buff;
    return str;
}

// Transfer PinMode infor to specified Attribute class
void PinModeRow::
ResolveBaselineLS(PinConfig conf, Vx6_Attr &LSAttr) const
{
    switch (Mux) {
        case UTL::PMMUX_NONE:
            LSAttr.VMuxMode (TRUE);
            LSAttr.MuxMode (Vx6_Attr::Nonmuxed);
            break;
        case UTL::PMMUX_DUAL:
            LSAttr.VMuxMode (TRUE);
            LSAttr.MuxMode (Vx6_Attr::Muxed);
            break;
        default:
            break;
    }

    switch (Diff) {
        case UTL::PMDIF_NONE:
            LSAttr.VHiperMode (TRUE);
            LSAttr.HiperMode (Vx6_Attr::HNorm);
            LSAttr.VCmpDiffMode (TRUE);
            LSAttr.CmpDiffMode (Vx6_Attr::CNoDiff);
            break;
        case UTL::PMDIF_BIDIRECT:
            LSAttr.VHiperMode (TRUE);
            LSAttr.HiperMode (Vx6_Attr::DDiff);
            LSAttr.VCmpDiffMode (TRUE);
            LSAttr.CmpDiffMode (Vx6_Attr::CDiff);
            break;
        case UTL::PMDIF_IN:
            LSAttr.VHiperMode (TRUE);
            LSAttr.HiperMode (Vx6_Attr::DDiff);
            LSAttr.VCmpDiffMode (TRUE);
            LSAttr.CmpDiffMode (Vx6_Attr::CNoDiff);
            break;
        case UTL::PMDIF_OUT:
            LSAttr.VHiperMode (TRUE);
            LSAttr.HiperMode (Vx6_Attr::HNorm);
            LSAttr.VCmpDiffMode (TRUE);
            LSAttr.CmpDiffMode (Vx6_Attr::CDiff);
            break;
        default:
            break;
    }



    int wf_dir = 0;
    switch (Drive) {
        case UTL::PMDRV_PATTERN:
            LSAttr.VDrvEnable (FALSE);
            LSAttr.VDataEnable (FALSE);
            wf_dir |= 1;
            break;
        case UTL::PMDRV_LOW:
            LSAttr.VDrvEnable (TRUE);
            LSAttr.DrvEnable (Vx6_Attr::Don);
            LSAttr.VDataEnable (TRUE);
            LSAttr.DataEnable (Vx6_Attr::Drlow);
            break;
        case UTL::PMDRV_HIGH:
            LSAttr.VDrvEnable (TRUE);
            LSAttr.DrvEnable (Vx6_Attr::Don);
            LSAttr.VDataEnable (TRUE);
            LSAttr.DataEnable (Vx6_Attr::Drhigh);
            break;
        case UTL::PMDRV_OFF:
            LSAttr.VDrvEnable (TRUE);
            LSAttr.DrvEnable (Vx6_Attr::Doff);
            break;
        case UTL::PMDRV_ON:
            LSAttr.VDrvEnable (TRUE);
            LSAttr.DrvEnable (Vx6_Attr::Don);
            break;
        default:
            break;
    }

    // clear existing attribules for Compare and Direction, they are set below.
    LSAttr.VCmpEnable (FALSE);
    LSAttr.CmpEnable (Vx6_Attr::Con);
    LSAttr.VWaveformDirection (FALSE);

    switch (Compare) {
        case UTL::PMCMP_PATTERN:
            wf_dir |= 2;
            break;
        case UTL::PMCMP_MASK:
            LSAttr.VCmpEnable (TRUE);
            LSAttr.CmpEnable (Vx6_Attr::Coff);
            break;
        default:
            break;
    }

    switch(wf_dir) {
        case 1:
            LSAttr.VWaveformDirection (TRUE);
            LSAttr.WaveformDirection (Vx6_Attr::In);
            break;
        case 2:
            LSAttr.VWaveformDirection (TRUE);
            LSAttr.WaveformDirection (Vx6_Attr::Out);
            break;
        case 3:
            LSAttr.VWaveformDirection (TRUE);
            LSAttr.WaveformDirection (Vx6_Attr::InOut);
            break;
        default:
            break;
    }

    switch (Load) {
        case UTL::PMLD_ACTIVE_LOAD:
            LSAttr.VLoadMode (TRUE);
            LSAttr.LoadMode (Vx6_Attr::Lnorm);
            break;
        case UTL::PMLD_OFF:
            LSAttr.VLoadMode (TRUE);
            LSAttr.LoadMode (Vx6_Attr::Loff);
            break;
        case UTL::PMLD_VTT:
            LSAttr.VLoadMode (TRUE);
            LSAttr.LoadMode (Vx6_Attr::LVtt);
            break;
        case UTL::PMLD_HVTT:
            LSAttr.VLoadMode (TRUE);
            LSAttr.LoadMode (Vx6_Attr::LHVtt);
            break;
        default:
            break;
    }

    switch (Clock) {
        case PMCLK_C1_SYNC:
        case PMCLK_C0_SYNC:    
        case PMCLK_C2_SYNC:
        case PMCLK_C3_SYNC:
             LSAttr.VSyncMode (TRUE);
             LSAttr.SetSyncMode (AttrSyncGated);
             LSAttr.VSyncClock (TRUE);
             LSAttr.SetSyncType (AttrSingleSync);
            break;
        case PMCLK_C0_ASYNC: 
        case PMCLK_C1_ASYNC: 
        case PMCLK_C2_ASYNC: 
        case PMCLK_C3_ASYNC: 
             LSAttr.VSyncMode (TRUE);
             LSAttr.SetSyncMode (AttrSyncFreeRun);
             LSAttr.VSyncClock (TRUE);
             LSAttr.SetSyncType (AttrSingleSync);
             break;
    }
}

// For mode specific classes to get my parent
WFCompiler &PinModeRow::
GetWFCompiler() const
{
    return Parent;
}


bool PinModeRow::
IsMux() const
{
    return (Mux == UTL::PMMUX_DUAL) ? true : false;
}

void PinModeRow::
DebugDump(FILE *file, int indent) const
{
    std::string str = GetUserDesc();
    fprintf(file, "%sPinModeRow ID 0x%08X, Config %X, %s\n", GetIndent(indent), ID, Config, str.c_str());
}
