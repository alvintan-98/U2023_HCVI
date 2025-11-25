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
#include "MP_ResourceAllocator.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/ResourceCache.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "Profiler/Region_Timer.hxx"
#include <algorithm>
#include <sstream>
#include <stdexcept>

static const int PHX_MAX_PHYSICAL_SLOTS = 256;
static const int MAX_CHANNELS_PER_PORT = 12;
static const int MAX_PORTS_PER_SLOT = 7;
static const int MAX_CHANNELS_PER_SLOT = (MAX_CHANNELS_PER_PORT * MAX_PORTS_PER_SLOT);

using namespace LTXC;
using namespace LTXC::MP;
using namespace LTXC::PHX_MP1::SEG1::PAT;

// Array of managers, one per ConcurrentTest section 
static vector<unique_ptr<WFCompilerManager>> managers;

// Field Id for Instrument mode selection (used with AddInstrumentMode and GetInstrumentRow).
static int mp_XORModeFieldId = 1;

struct mp_XORChanMapT {
    int chanA;
    int chanB;
    int masterChan;
};

static struct mp_XORChanMapT mp_XORMapAInfo[] = {
    {   0,    12,    0 }, // Port 0 to Port 1
    {   1,    13,    1 },
    {   2,    14,    2 },
    {   3,    15,    3 },
    {   4,    16,    4 },
    {   5,    17,    5 },
    {   6,    18,    6 },
    {   7,    19,    7 },
    {   8,    20,    8 },
    {   9,    21,    9 },
    {  10,    22,    10},
    {  11,    23,    11},
    {  12,    0,     0 },  // Port 1 to Port 0
    {  13,    1,     1 },
    {  14,    2,     2 },
    {  15,    3,     3 },
    {  16,    4,     4 },
    {  17,    5,     5 },
    {  18,    6,     6 },
    {  19,    7,     7 },
    {  20,    8,     8 },
    {  21,    9,     9 },
    {  22,    10,    10},
    {  23,    11,    11},
    {  24,    36,    24},  // Port 2 to Port 3 
    {  25,    37,    25},
    {  26,    38,    26},
    {  27,    39,    27},
    {  28,    40,    28},
    {  29,    41,    29},
    {  30,    42,    30},
    {  31,    43,    31},
    {  32,    44,    32},
    {  33,    45,    33},
    {  34,    46,    34},
    {  35,    47,    35},
    {  36,    24,    24},  // Port 3 to Port 2 
    {  37,    25,    25},
    {  38,    26,    26},
    {  39,    27,    27},
    {  40,    28,    28},
    {  41,    29,    29},
    {  42,    30,    30},
    {  43,    31,    31},
    {  44,    32,    32},
    {  45,    33,    33},
    {  46,    34,    34},
    {  47,    35,    35},
};
static struct mp_XORChanMapT mp_XORMapBInfo[] = {
    {   0,    12,    0 }, // Port 0 to Port 1
    {   1,    13,    1 },
    {   2,    14,    2 },
    {   3,    15,    3 },
    {   4,    16,    4 },
    {   5,    17,    5 },
    {   6,    18,    6 },
    {   7,    19,    7 },
    {   8,    20,    8 },
    {   9,    21,    9 },
    {  10,    54,    54},  // Port 0 Clocks to Port 4 Data
    {  11,    55,    55},
    {  12,    0,     0 },  // Port 1 to Port 0
    {  13,    1,     1 },
    {  14,    2,     2 },
    {  15,    3,     3 },
    {  16,    4,     4 },
    {  17,    5,     5 },
    {  18,    6,     6 },
    {  19,    7,     7 },
    {  20,    8,     8 },
    {  21,    9,     9 },
    {  22,    48,    48},  // Port 1 Clocks to Port 4 Data
    {  23,    49,    49},
    {  24,    36,    24},  // Port 2 to Port 3 
    {  25,    37,    25},
    {  26,    38,    26},
    {  27,    39,    27},
    {  28,    40,    28},
    {  29,    41,    29},
    {  30,    42,    30},
    {  31,    43,    31},
    {  32,    44,    32},
    {  33,    45,    33},
    {  34,    56,    56},  // Port 2 Clocks to Port 4 Data
    {  35,    57,    57},
    {  36,    24,    24},  // Port 3 to Port 2 
    {  37,    25,    25},
    {  38,    26,    26},
    {  39,    27,    27},
    {  40,    28,    28},
    {  41,    29,    29},
    {  42,    30,    30},
    {  43,    31,    31},
    {  44,    32,    32},
    {  45,    33,    33},
    {  46,    50,    50}, // Port 3 Clocks to Port 4 Data
    {  47,    51,    51},
    {  48,    22,    48}, // Port 4 Data to Other Port Clocks 
    {  49,    23,    49},
    {  50,    46,    50},
    {  51,    47,    51},
    {  52,    70,    52},
    {  53,    71,    53},
    {  54,    10,    54},
    {  55,    11,    55},
    {  56,    34,    56},
    {  57,    35,    57},
    {  58,    82,    58},
    {  59,    83,    59},
    {  60,    72,    72}, // Port 5 to Port 6 
    {  61,    73,    73},
    {  62,    74,    74},
    {  63,    75,    75},
    {  64,    76,    76},
    {  65,    77,    77},
    {  66,    78,    78},
    {  67,    79,    79},
    {  68,    80,    80}, // Not used
    {  69,    81,    81}, // Not used
    {  70,    52,    52}, // Port 5 Clocks to Port 4 Data
    {  71,    53,    53},
    {  72,    60,    72}, // Port 6 to Port 5
    {  73,    61,    73},
    {  74,    62,    74},
    {  75,    63,    75},
    {  76,    64,    76},
    {  77,    65,    77},
    {  78,    66,    78},
    {  79,    67,    79},
    {  80,    68,    80}, // Not used
    {  81,    69,    81}, // Not used
    {  82,    58,    58}, // Port 6 Clocks to Port 4 Data
    {  83,    59,    59},
};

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

static const char *GetMarkerName(MP_Marker marker)
{
    switch(marker) {
        case DRV:              return "DRV";
        case CMP:              return "CMP";
        case IOE:              return "IO";
        case NUM_MARKERS:
        default:               return "NUM_MARKERS";
    }
}

static const char *GetPinFunctionName(MP_PinFunction function)
{
    switch(function) {
        case MP_PF_DATA:       return "DATA";
        case MP_PF_CLOCK:      return "CLOCK";
        case MP_PF_UNDEF:
        default:               return "UNDEF";
    }
}

static const char *GetExprTypeName(MP_ExprType type)
{
    switch(type) {
        case DRV_DATA:         return "DRV_DATA";
        case DRV_CLOCK:        return "DRV_CLOCK";
        case CMP_DATA_CLOCK:   return "CMP_DATA_CLOCK";
        case CMP_PHASE:        return "CMP_PHASE";
        case NUM_PORT_EXPR:
        default:               return "NUM_PORT_EXPR";
    }
}

static const char *GetXORModeName(MP_XORModes xor_mode)
{
    switch(xor_mode) {
        case XOR_DISABLED:		return "DISABLED";
        case XOR_EN_MAP_A:	        return "EN_MAP_A";
	case XOR_EN_MAP_B:	        return "EN_MAP_B";
	case NUM_XORMODES:
        default:		return "NUM_XORMODES";
    }
}

static std::string GetPMRowString(int row, int subrow)
{
    std::string ret;
    char buff[128];
    if (subrow < 0)
	sprintf (buff, "row %d", row);
    else
	sprintf (buff, "row %d, subrow %d,", row, subrow);
    ret = buff;
    return ret;
}

// pinmode functions
static bool ValidPinModeMux(UTL::PINMODE_MUX mode, MP_XORModes InstrMode) {
    if (InstrMode == XOR_DISABLED)    
        return (mode == UTL::PMMUX_NONE) ? true : false; 
    else
        return (mode == UTL::PMMUX_DUAL) ? true : false; 
    return false;
}

static bool ValidPinModeDiff(UTL::PINMODE_DIFF mode) {
    // none(norm)/input/output/bidirect
    return (mode == UTL::PMDIF_NONE) ? true : (mode == UTL::PMDIF_IN) ? true : (mode == UTL::PMDIF_OUT) ? true : (mode == UTL::PMDIF_BIDIRECT) ? true : false;
}

static bool ValidPinModeDrive(UTL::PINMODE_DRIVE mode) {
  // on/pattern/low/high/off
  return (mode == UTL::PMDRV_ON) ? true : (mode == UTL::PMDRV_PATTERN) ? true : (mode == UTL::PMDRV_LOW) ? true :  (mode == UTL::PMDRV_HIGH) ? true : (mode == UTL::PMDRV_OFF) ? true : false;
}

static bool ValidPinModeCompare(UTL::PINMODE_COMPARE mode) {
  // mask/ssyncrise/ssyncfall/ssyncrisefall
    return (mode == UTL::PMCMP_MASK) ? true : (mode == UTL::PMCMP_PATTERN) ? true : (mode == UTL::PMCMP_SRC_SYNC) ? true : false;

}

static bool ValidPinModeLoad(UTL::PINMODE_LOAD mode) {
    // off/vtt
    return (mode == UTL::PMLD_OFF) ? true : (mode == UTL::PMLD_VTT) ? true : false;
}

static bool ValidPinModeClock(UTL::PINMODE_CLOCK mode) {
    // none
    return (mode == UTL::PMCLK_T0) ? true : false;
}

static bool ValidPinModeInstr(MP_XORModes pin_InstrMode, MP_XORModes &patsetup_InstrMode) {
    if (pin_InstrMode == XOR_DISABLED)
        return true;
    else if ((pin_InstrMode == XOR_EN_MAP_A) && ((patsetup_InstrMode == XOR_EN_MAP_A) || (patsetup_InstrMode == XOR_DISABLED))) {
        patsetup_InstrMode = XOR_EN_MAP_A;
        return true;
    }
    else if ((pin_InstrMode == XOR_EN_MAP_B) && ((patsetup_InstrMode == XOR_EN_MAP_B) || (patsetup_InstrMode == XOR_DISABLED))) {
        patsetup_InstrMode = XOR_EN_MAP_B;
        return true;
    }
    else
        return false;
}

static int GetLargestPgid(const PinML &pins) {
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

static bool IsClockChannel(int channel) {
    if ((channel >= 0) && (channel < MAX_CHANNELS_PER_SLOT)) {
        return (((channel % MAX_CHANNELS_PER_PORT) >> 0x1) == 0x5);
    }
    return false;
}

static bool IsDataChannel(int channel) {
    return !IsClockChannel(channel);
}

static bool IsDifferentialChannelOnly(int channel) {
    if ((channel >= 0) && (channel < MAX_CHANNELS_PER_SLOT)) {
        if (IsClockChannel(channel) && (channel % MAX_CHANNELS_PER_PORT)) {
            return true;
        }
        else if (((channel / MAX_CHANNELS_PER_PORT) < 0x5) && ((channel % MAX_CHANNELS_PER_PORT) == 0x9)) {
            // data port pin P<0..4>D9 (paired with P<0..4>D8) 
            return true;
        }
    }
    return false;
}

static int GetPortIndex(int channel) {
    return (int) (channel / MAX_CHANNELS_PER_PORT);
}

static bool IsBrokenChannel(int channel)
{
	// D8 and D9 on port 5 and 6 are broken in hardware. They are attached to the clock vernier instead
	// of the data vernier. The decision was to remove them from the PWT but leave them available as
	// DC pins.
    int port = GetPortIndex(channel);
    int port_chan = channel % MAX_CHANNELS_PER_PORT;
    if (((port == 5) || (port == 6)) && ((port_chan == 8) || (port_chan == 9)))
        return true;
    return false;
}

static bool IsNativeClockChannel(int data_channel, int clock_channel) {
    if ((IsDataChannel(data_channel) || IsClockChannel(data_channel)) && IsClockChannel(clock_channel)) {
        return ((data_channel / MAX_CHANNELS_PER_PORT) == (clock_channel / MAX_CHANNELS_PER_PORT));
    }
    else {
        return false;
    }
}

static std::string mp_GetBoardList(int64_t bds)
{
    std::vector<int> slots;
    for (int ii = 0; ii < 64; ii++)
       if (bds & (1LL << ii))
            slots.push_back(ii);

    std::string ret;
    if (slots.size() == 0)
       ret = "No Boards";
    else if (slots.size() == 1) {
        char buff[32];
        sprintf(buff, "Slot %d", slots[0]);
        ret = buff;
    }
    else {
        char buff[32];
        sprintf(buff, "Slots %d", slots[0]);
        ret = buff;
        for (int zz = 1; zz < slots.size(); zz++) {
            sprintf(buff, ",%d", slots[zz]);
            ret += buff;
        }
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

static std::string MPT_GetPinNames(const PinML &pins) {
    if (pins.Valid()) {
        std::ostringstream pinNames;
        utl_IPinML ip = UTL_GetInternalPinML(pins);
        // Only look at MPT pins.
        ip.SetFilter((utl_HWAttr) WFCompilerManager::Instance() -> GetHWType());
        bool first(true);
        for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1) {
            int pgid = (*it1).GetPgid();
            std::string pname = UTL_GetPinName(pgid);
            if (pname.size() > 0)
            {
                if (!first)
                    pinNames << ", ";
                pinNames << pname;
                first = false;
            }
        } // all pins
        return pinNames.str();
    }
    static std::string noName("Unknown");
    return noName;
}

// ---------------------------------------------------------------------------
// Class : AliasGroup
// Notes : Support class for the WFCompilerSlice class. Contains MP specific
//         data related to the WaveformCells
// ---------------------------------------------------------------------------

AliasGroup::
AliasGroup(int wft_name_id, int pin, WFCompilerSlice &parent) : 
    WFTNameId(wft_name_id),
    Parent(parent),
    Pin(pin),
    CCells(),
    EdgeExprs(),
    ResolvedCCells()
{
    for (int ii = 0; ii < NUM_MARKERS; ++ii) {
        EdgeExprs[ii] = UTL_VOID;
        ResolvedCCells[ii] = -1;
    }
}

AliasGroup::
AliasGroup(const AliasGroup &ot) :
    WFTNameId(ot.WFTNameId),
    Parent(ot.Parent),
    Pin(ot.Pin),
    CCells(ot.CCells)
{
    for (int ii = 0; ii < NUM_MARKERS; ++ii) {
        EdgeExprs[ii] = ot.EdgeExprs[ii];
        ResolvedCCells[ii] = ot.ResolvedCCells[ii];
    }
}

AliasGroup::
~AliasGroup()
{
    CCells.clear();
}
 
AliasGroup &AliasGroup::
operator=(const AliasGroup &ot)
{
    WFTNameId = ot.WFTNameId;
    CCells = ot.CCells;
    for (int ii = 0; ii < NUM_MARKERS; ++ii) {
        EdgeExprs[ii] = ot.EdgeExprs[ii];
        ResolvedCCells[ii]= ot.ResolvedCCells[ii];
    }
    return *this;
}

bool AliasGroup::
operator==(const AliasGroup &ot) const
{
    if ((WFTNameId == ot.WFTNameId) && (CCells == ot.CCells))
        return true;
    return false;
}

bool AliasGroup::
operator!=(const AliasGroup &ot) const
{
    return ((*this) == ot) ? false : true;
}


// ---------------------------------------------------------------------------
// AliasGroup::Resolve validates the following user definitions:
// 1. Validate the user waveform against the MP translation table
// 2. Validate the same timing expression is used for common functions within
//    a given Alias group (drive, compare, mask)
// ---------------------------------------------------------------------------
bool AliasGroup::
Resolve()
{
    bool status = true;
    UTLWFCompilerSupport wfc_support = Parent.GetGenericWFCompiler();
    if (wfc_support.Valid()) {
        std::set<int> drv_error_done;           // We want to process errors once per WaveformTable Row for translation table type errors
        std::set<int> cmp_error_done;
        std::set<int>::iterator eit;
        std::set<unsigned int>::iterator it1;
        const std::set<unsigned int> &ccells = GetCompositeCells();
        int hwtype = WFCompilerManager::Instance()->GetHWType();

        // 1. Validate the user waveform against the MP translation table
        for (it1 = ccells.begin(); it1 != ccells.end(); ++it1) {
            UTLCCellSupport ccell(*it1);
            if (ccell.Valid()) {
                int wfrowid = ccell.GetWFRowId();
                if (wfrowid >= 0) {
                    UTLCCellSupport::UCellAliasInfoStruct alias_info = ccell.GetAliasInfo();

                    // Verify a drive waveform against the drive translation table, and
                    // Verify a compare waveform against the compare translation table
                    switch (alias_info.AliasDirection) {
                        case UTLCCellSupport::AM_DIR_INPUT: {
                            if (ccell.GetTranslationTableId(UTL_DriveWFType, hwtype, GetInstrumentName(hwtype, true)) < 0) {
                                eit = drv_error_done.find(wfrowid);
                                if (eit == drv_error_done.end()) {
                                    drv_error_done.insert(wfrowid);
                                    char buff[1024];
                                    PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                    UTLGCellSupport gcell = ccell.GetGCell();
                                    sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WFTRef \"%s\", Alias \'%c\', Waveform Row \"%s\":\nDrive Waveform usage is not supported on the %s instrument.", 
                                            (const char *)wfc_support.GetParentName(),
                                            (const char *)PMPin.GetName(),
                                            (const char *)gcell.GetWFTRef(Pin),
                                            ccell.GetAlias(),
                                            (const char *)ccell.GetWFCellName(),
                                            GetInstrumentName(hwtype));
                                    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                                }
                                status = false;
                            }
                            break;
                        }
                        case UTLCCellSupport::AM_DIR_OUTPUT:
                        case UTLCCellSupport::AM_DIR_MASK: {
                            if (ccell.GetTranslationTableId(UTL_CompareWFType, hwtype, GetInstrumentName(hwtype, true)) < 0) {
                                eit = cmp_error_done.find(wfrowid);
                                if (eit == cmp_error_done.end()) {
                                    cmp_error_done.insert(wfrowid);
                                    char buff[1024];
                                    PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                    UTLGCellSupport gcell = ccell.GetGCell();
                                    sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WFTRef \"%s\", Alias \'%c\', Waveform Row \"%s\":\nCompare Waveform usage is not supported on the %s instrument.", 
                                            (const char *)wfc_support.GetParentName(),
                                            (const char *)PMPin.GetName(),
                                            (const char *)gcell.GetWFTRef(Pin),
                                            ccell.GetAlias(),
                                            (const char *)ccell.GetWFCellName(),
                                            GetInstrumentName(hwtype));
                                    wfc_support.CompileError(hwtype, UTLBaseWrapper::Critical, buff);
                                }
                                status = false;
                            }
                            break;
                        }
                        case UTLCCellSupport::AM_DIR_BOTH: {
                            eit = drv_error_done.find(wfrowid);
                            if (eit == drv_error_done.end()) {
                                drv_error_done.insert(wfrowid);
                                char buff[1024];
                                PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                UTLGCellSupport gcell = ccell.GetGCell();
                                sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WFTRef \"%s\", Alias \'%c\', Waveform Row \"%s\":\nAlias Direction of \"Both\" is not supported on the %s instrument.", 
                                        (const char *)wfc_support.GetParentName(),
                                        (const char *)PMPin.GetName(),
                                        (const char *)gcell.GetWFTRef(Pin),
                                        ccell.GetAlias(),
                                        (const char *)ccell.GetWFCellName(),
                                        GetInstrumentName(hwtype));
                                wfc_support.CompileError(hwtype, UTLBaseWrapper::Critical, buff);
                            }
                            status = false;
                            break;
                        }
                        default: {
                            eit = drv_error_done.find(wfrowid);
                            if (eit == drv_error_done.end()) {
                                drv_error_done.insert(wfrowid);
                                char buff[1024];
                                PinM PMPin = UTL_GetPinMFromPgid(Pin);
                                UTLGCellSupport gcell = ccell.GetGCell();
                                sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WFTRef \"%s\", Alias \'%c\', Waveform Row \"%s\":\nInvalid Alias Map defintion.", 
                                        (const char *)wfc_support.GetParentName(),
                                        (const char *)PMPin.GetName(),
                                        (const char *)gcell.GetWFTRef(Pin),
                                        ccell.GetAlias(),
                                        (const char *)ccell.GetWFCellName());
                                wfc_support.CompileError(hwtype, UTLBaseWrapper::Critical, buff);
                            }
                            status = false;
                            break;
                        }
                    }
                }
                else {
                    throw std::runtime_error("MP::AliasGroup::Resolve - Unable to identify WaveformTable row.");
                }
            }
        }

        // 2. Validate the timing expressions within the Alias Group

        if (status == true) {
            drv_error_done.clear();             // We want to process errors once per WaveformTable Row for expression errors
            cmp_error_done.clear();             // We want to process errors once per WaveformTable Row for expression errors

            UTL_StateType reference_drv_state_type = UTL_FIRST_STATE;
            UTL_StateType reference_io_state_type = UTL_FIRST_STATE;

            for (it1 = ccells.begin(); it1 != ccells.end(); ++it1) {
                bool unexpected_error = false;

                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {
                    int wfrowid = ccell.GetWFRowId();
                    if (wfrowid >= 0) {
                        UTLCCellSupport::UCellAliasInfoStruct alias_info = ccell.GetAliasInfo();

                        switch (alias_info.AliasDirection) {

                            // Check Drive Marker Expression
                            case UTLAliasMapSupport::UTL_AM_DIR_INPUT: {
                                std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                                int num_edges = ccell.GetWaveformInfo (UTL_DriveWFType, events);
                                // The following code expects a single entry-state, followed by a "drive-data" event.
                                // If something else is found, it implies the translation table check failed.
                                int drv_edge = 1; // the location in the "events" array for the UTL_DR_D event
                                if ((num_edges == 2) && (events[drv_edge].first == UTL_DR_D)) {
                                    if (EdgeExprs[DRV] == UTL_VOID) {
                                        EdgeExprs[DRV] = events[drv_edge].second;
                                        ResolvedCCells[DRV] = ccell.GetID();
                                        reference_drv_state_type = events[drv_edge].first;
                                    }
                                }
                                break;
                            }
                        
                            // Check IO & Compare Marker Expression
                            case UTLAliasMapSupport::UTL_AM_DIR_OUTPUT:
                            case UTLAliasMapSupport::UTL_AM_DIR_MASK: {
                                std::vector<std::pair<UTL_StateType, UTL::Expression> > events;
                                int num_edges = ccell.GetWaveformInfo (UTL_CompareWFType, events);
                                // The following code expects a single entry-state, followed by a driver-off event, followed
                                // by a compare-data events. If something else is found, it implies the translation table check
                                // failed.
                                if (num_edges == 3) {
                                    // Check IO marker
                                    int io_edge = 1; // the location in the "events" array for the UTL_DR_OFF event
                                    if (events[io_edge].first == UTL_DR_OFF) {
                                        if (EdgeExprs[IOE] == UTL_VOID) {
                                            EdgeExprs[IOE] = events[io_edge].second;
                                            ResolvedCCells[IOE] = ccell.GetID();
                                            reference_io_state_type = events[io_edge].first;
                                        }
                                    }

                                    // Compare marker
                                    int cmp_edge = 2; // the location in the "events" array for the UTL_CP_D event
                                    if (events[cmp_edge].first == UTL_CP_D) {
                                        EdgeExprs[CMP] = events[cmp_edge].second;
                                        ResolvedCCells[CMP] = ccell.GetID();
                                    }
                                    else {
                                        unexpected_error = true;
                                    }
                                }
                                break;
                            }
                                
                            // Alias direction of "both" is not supported; this code should be unreachable.
                            case UTLAliasMapSupport::UTL_AM_DIR_BOTH:
                            case UTLAliasMapSupport::UTL_AM_DIR_UNDEFINED:
                            default: {
                                unexpected_error = true;
                                break;
                            }
                        }

                        if (unexpected_error == true) {
                            char buff[4096];
                            PinM PMPin = UTL_GetPinMFromPgid(Pin);
                            sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WaveformTable Row \"%s\":\nUnsupported waveform detected.",
                                    (const char *)wfc_support.GetParentName(),
                                    (const char *)PMPin.GetName(),
                                    (const char *)ccell.GetWFCellName());
                            wfc_support.CompileError(hwtype, UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
            }
            if ((EdgeExprs[DRV] != UTL_VOID) && (EdgeExprs[IOE] != UTL_VOID)) {
                if (EdgeExprs[DRV].SameComposition (EdgeExprs[IOE]) == false) {
                    UTLCCellSupport ccell (ResolvedCCells[DRV]);
                    if (ccell.Valid()) {
                        int wfrowid = ccell.GetWFRowId();
                        eit = drv_error_done.find(wfrowid);
                        if (eit == drv_error_done.end()) {
                            drv_error_done.insert (wfrowid);
                            char buff[4096];
                            PinM PMPin = UTL_GetPinMFromPgid(Pin);
                            sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WaveformTable Row \"%s\":\nThe %s digital instrument requires \
the same timing expression on the %s event and the %s event. The following expressions were found: \"%s\" for %s and \"%s\" for %s.",
                                    (const char *)wfc_support.GetParentName(),
                                    (const char *)PMPin.GetName(),
                                    (const char *)ccell.GetWFCellName(),
                                    GetInstrumentName(hwtype),
                                    UTL_StateName (reference_drv_state_type),
                                    UTL_StateName (reference_io_state_type),
                                    (const char *)EdgeExprs[DRV].GetInputString(),
                                    UTL_StateName (reference_drv_state_type),
                                    (const char *)EdgeExprs[IOE].GetInputString(),
                                    UTL_StateName (reference_io_state_type));
                            wfc_support.CompileError(hwtype, UTLBaseWrapper::Critical, buff);
                        }
                    }
                    status = false;
                }
            }
        }
    }
    return status;
}


// ---------------------------------------------------------------------------
// AliasGroup::CompatibleTiming
// ---------------------------------------------------------------------------
bool AliasGroup::
CompatibleTiming(AliasGroup *ref_alias_group)
{
    bool status = true;
    UTLWFCompilerSupport wfc_support = Parent.GetGenericWFCompiler();
    if ((wfc_support.Valid()) && (ref_alias_group != NULL)) {
        if ((EdgeExprs[DRV] != UTL_VOID) && (ref_alias_group->EdgeExprs[DRV] != UTL_VOID)) {
            if (EdgeExprs[DRV].SameComposition (ref_alias_group->EdgeExprs[DRV]) == false) {
                char buff[4096];
                PinM PMPin = UTL_GetPinMFromPgid(Pin);
                UTLCCellSupport this_cell (ResolvedCCells[DRV]);
                UTLCCellSupport ref_cell (ref_alias_group->ResolvedCCells[DRV]);
                sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WaveformTable Row \"%s\":\nThe %s digital instrument requires \
the same drive timing expression across all the alias characters submitted. The drive timing expression of \"%s\" \
from this WaveformTable Row is incompatible with the drive timing expression of \"%s\" from WaveformTable Row: %s.",
                        (const char *)wfc_support.GetParentName(),
                        (const char *)PMPin.GetName(),
                        this_cell.Valid() ? (const char *)this_cell.GetWFCellName() : "Unknown",
                        GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                        (const char *)EdgeExprs[DRV].GetInputString(),
                        (const char *)ref_alias_group->EdgeExprs[DRV].GetInputString(),
                        ref_cell.Valid() ? (const char *)ref_cell.GetWFCellName() : "Unknown");
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
        }
        if ((EdgeExprs[CMP] != UTL_VOID) && (ref_alias_group->EdgeExprs[CMP] != UTL_VOID)) {
            if (EdgeExprs[CMP].SameComposition (ref_alias_group->EdgeExprs[CMP]) == false) {
                char buff[4096];
                PinM PMPin = UTL_GetPinMFromPgid(Pin);
                UTLCCellSupport this_cell (ResolvedCCells[CMP]);
                UTLCCellSupport ref_cell (ref_alias_group->ResolvedCCells[CMP]);
                sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WaveformTable Row \"%s\":\nThe %s digital instrument requires \
the same compare timing expression across all the alias characters submitted. The compare timing expression of \"%s\" \
from this WaveformTable Row is incompatible with the compare timing expression of \"%s\" from WaveformTable Row: %s.",
                        (const char *)wfc_support.GetParentName(),
                        (const char *)PMPin.GetName(),
                        this_cell.Valid() ? (const char *)this_cell.GetWFCellName() : "Unknown",
                        GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                        (const char *)EdgeExprs[CMP].GetInputString(),
                        (const char *)ref_alias_group->EdgeExprs[CMP].GetInputString(),
                        ref_cell.Valid() ? (const char *)ref_cell.GetWFCellName() : "Unknown");
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
        }
    }
    else {
        status = false;
    }
    return status;
}


// ---------------------------------------------------------------------------
// AliasGroup::MasterPinCompatible
// ---------------------------------------------------------------------------
bool AliasGroup::
MasterPinCompatible(AliasGroup *other)
{
    bool status = false;
    if (other != NULL) {
        if (WFTNameId == other->WFTNameId) {
            int num_ccells = CCells.size();
            int num_ref_ccells = other->CCells.size();
            if (num_ccells == num_ref_ccells) {
                std::set<std::pair<char, int> > aliases;
                std::set<std::pair<char, int> > ref_aliases;
                std::set<unsigned int>::iterator it1;
                for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
                    UTLCCellSupport ccell(*it1);
                    if (ccell.Valid()) {
                        std::pair<char, int> info (ccell.GetAlias(), ccell.GetWFRowId());
                        aliases.insert (info);
                    }
                }
                for (it1 = other->CCells.begin(); it1 != other->CCells.end(); ++it1) {
                    UTLCCellSupport ref_ccell(*it1);
                    if (ref_ccell.Valid()) {
                        std::pair<char, int> ref_info (ref_ccell.GetAlias(), ref_ccell.GetWFRowId());
                        ref_aliases.insert (ref_info);
                    }
                }
                if (aliases == ref_aliases)
                    status = true;
            }
        }
    }
    return status;
}


// Return the Pin this object represents
int AliasGroup::
GetPin() const
{
    return Pin;
}


// Return the WFTNameId this object represents
int AliasGroup::
GetWFTNameId() const
{
    return WFTNameId;
}


const UTL::Expression &AliasGroup::
GetExpression(MP_Marker marker) const
{
    if ((marker >= DRV) && (marker < NUM_MARKERS))
        return EdgeExprs[marker];
    return UTL_VOID;
}


// Set the Composite Cells for the group
void AliasGroup::
AddCompositeCell(unsigned int id)
{
    if (id != UTLBaseWrapper::InvalidID) {
        CCells.insert(id);
    }
}

// Get the set of Composite Cells for the group
const std::set<unsigned int> &AliasGroup::
GetCompositeCells() const
{
    return CCells;
}


int AliasGroup::
GetResolvedCompositeCellId(MP_Marker type) const
{
    return ResolvedCCells[type];
}


void AliasGroup::
DebugDump(FILE *file, int indent) const
{
    UTLWFTNameSupport wft_name (GetWFTNameId());
    if (wft_name.Valid()) {
	fprintf(file, "%s Pin: %d, WFTNameId: %d (%s)\n", GetIndent(indent),
		Pin,
		GetWFTNameId(),
		(const char *)wft_name.GetName());

	fprintf(file, "%sAlias set: ", GetIndent(indent+1));
	std::set<unsigned int>::iterator it1;
	int num = 0;
	for (it1 = CCells.begin(); it1 != CCells.end(); ++it1) {
	    UTLCCellSupport ccell(*it1);
	    if (ccell.Valid()) {
		char alias = ccell.GetAlias();
		if (num == 0)
		    fprintf(file, "%c (%d)", alias, ccell.GetID());
		else
                    fprintf(file, ", %c (%d)", alias, ccell.GetID());
		num++;
	    }
	}
	fprintf(file, "\n");

	for (int ii = 0; ii < NUM_MARKERS; ++ii) {
	    if (EdgeExprs[ii].Valid() == true) {
		fprintf(file, "%s%s resolve info:\n", GetIndent(indent+1), GetMarkerName ((MP_Marker)ii));
		StringS expr_name = EdgeExprs[ii].GetName();
		fprintf(file, "%sExprName:     %s\n", GetIndent(indent+2), (const char *)expr_name != NULL ? (const char *)expr_name : "NULL");
		StringS expr_string = EdgeExprs[ii].GetInputString();
		fprintf(file, "%sExprString:   %s\n", GetIndent(indent+2), (const char *)expr_string != NULL ? (const char *)expr_string : "NULL");
		fprintf(file, "%sCCell:        0x%08X\n", GetIndent(indent+2), ResolvedCCells[ii]);
		UTLCCellSupport ccell (ResolvedCCells[ii]);
		if (ccell.Valid()) {
		    fprintf(file, "%sWFTRow:       %d (%s)\n", GetIndent(indent+2), ccell.GetWFRowId(), (const char *)ccell.GetWFCellName());
		    fprintf(file, "%sAlias:        %c\n", GetIndent(indent+2), ccell.GetAlias());
		}
	    }
	}
    }
}


// ---------------------------------------------------------------------------
// Class : PortUsage
// Notes : Support class for the WFCompilerSlice class. Contains the pin and
//         marker expressions for a given port and function (data-pins & 
//         clock-pins)
// ---------------------------------------------------------------------------
PortUsage::
PortUsage(WFCompilerSlice &parent) :
    Parent(parent),
    WFTNameId(-1),
    MasterPortFlag(false),
    MasterPortIndex(-1),
    DataWFTableRowId(-1),
    ClockWFTableRowId(-1),
    DataPinInfo(),
    ClockPinInfo(),
    DataPortExprs(),
    ClockPortExprs(),
    LocalExprIds()
{
    int ii = 0;
    for (ii = 0; ii < NUM_MARKERS; ++ii) {
        DataPortExprs[ii] = UTL_VOID;
        ClockPortExprs[ii] = UTL_VOID;
    }
    for (ii = 0; ii < NUM_PORT_EXPR; ++ii) {
        LocalExprIds[ii] = -1;
    }    
}


PortUsage::
~PortUsage()
{
    Zap();
}


int PortUsage::
GetWFTNameId() const
{
    return WFTNameId;
}


void PortUsage::
Zap()
{
    WFTNameId = -1;
    MasterPortFlag = false;
    MasterPortIndex = -1;
    DataWFTableRowId = -1;
    ClockWFTableRowId = -1;
    DataPinInfo.clear();
    ClockPinInfo.clear();
    int ii = 0;
    for (ii = 0; ii < NUM_MARKERS; ++ii) {
        DataPortExprs[ii] = UTL_VOID;
        ClockPortExprs[ii] = UTL_VOID;
    }
    for (ii = 0; ii < NUM_PORT_EXPR; ++ii) {
        if (LocalExprIds[ii] >= 0) {
            UTLExpressionSupport::DeleteExpression (LocalExprIds[ii]);
            LocalExprIds[ii] = -1;
        }
    }
}


bool PortUsage::
AddUsage(MP_PinFunction function, const AliasGroup *alias_group, MP_UsageInfo &usage)
{
    bool status = true;
    bool found = false;
    if (function == MP_PF_DATA) {
        for (int ii = 0; ii < DataPinInfo.size(); ++ii) {
            if ((DataPinInfo[ii].Pin == usage.Pin) &&
                (DataPinInfo[ii].Site == usage.Site) &&
                (DataPinInfo[ii].AliasGroupIndex == usage.AliasGroupIndex)) {
                found = true;
                break;
            }
        }
        if (found == false) {
            DataPinInfo.push_back (usage);
        }

        if (alias_group != NULL) {
            std::set<unsigned int>::iterator it1;
            const std::set<unsigned int> &ccells = alias_group -> GetCompositeCells();
            for (it1 = ccells.begin(); it1 != ccells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {
                    int wfrowid = ccell.GetWFRowId();
                    if (wfrowid >= 0) {
                        if (DataWFTableRowId < 0) {
                            DataWFTableRowId = wfrowid;
                        }
                        else {
                            if (DataWFTableRowId != wfrowid) {
                                UTLWFCompilerSupport wfc_support = Parent.GetGenericWFCompiler();
                                if (wfc_support.Valid()) {
                                    char buff[65535];
                                    PinM NewPin = UTL_GetPinMFromPgid(alias_group->GetPin());
                                    PinM ExistingPin = UTL_GetPinMFromPgid(DataPinInfo[0].Pin);
                                    
                                    // Get the WFTRow name of the exiting data-pin
                                    UTL::StringS existing_wftrow_name ("Unknown");
                                    const AliasGroup *existing_alias_group = Parent.GetAliasGroup (DataPinInfo[0].Pin, DataPinInfo[0].AliasGroupIndex);
                                    if (existing_alias_group != NULL) {
                                        int existing_ccell_id = existing_alias_group->GetResolvedCompositeCellId(DRV);
                                        if (existing_ccell_id == -1) {
                                            existing_ccell_id = existing_alias_group->GetResolvedCompositeCellId(IOE);
                                        }
                                        UTLCCellSupport existing_ccell(existing_ccell_id);
                                        if (existing_ccell.Valid()) {
                                            existing_wftrow_name = existing_ccell.GetWFCellName();
                                        }
                                    }

                                    sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WaveformTable Row \"%s\":\nThe %s digital instrument \
utilizes a shared timing architecture for all the data-pins of a given port. Therefore, the same WaveformTable Row must be used to resolve \
all the data-pins of a given port. The following two pins violate this rule as they share the same port:\nPin \"%s\" is defined by \
WaveformTable Row \"%s\", and\nPin \"%s\" is defined by WaveformTable Row \"%s\".",
                                            (const char *)wfc_support.GetParentName(),
                                            (const char *)NewPin.GetName(),
                                            (const char *)ccell.GetWFCellName(),
                                            GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                                            (const char *)NewPin.GetName(),
                                            (const char *)ccell.GetWFCellName(),
                                            (const char *)ExistingPin.GetName(),
                                            (const char *)existing_wftrow_name);
                                    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                                    status = false;
                                    break; // break the for-loop, as there is no sence in reporting the same error for the remaining cells.
                                }
                            }
                        }
                    }
                }
            }
	    if (status == true) {
		if (DataPortExprs[DRV] == UTL_VOID)
		    DataPortExprs[DRV] = alias_group->GetExpression(DRV);
		if (DataPortExprs[CMP] == UTL_VOID)
		    DataPortExprs[CMP] = alias_group->GetExpression(CMP);
		if (DataPortExprs[IOE] == UTL_VOID)
		    DataPortExprs[IOE] = alias_group->GetExpression(IOE);
		if (WFTNameId < 0) 
		    WFTNameId = alias_group->GetWFTNameId();
	    }
        }
    }
    if (function == MP_PF_CLOCK) {
        for (int ii = 0; ii < ClockPinInfo.size(); ++ii) {
            if ((ClockPinInfo[ii].Pin == usage.Pin) &&
                (ClockPinInfo[ii].Site == usage.Site) &&
                (ClockPinInfo[ii].AliasGroupIndex == usage.AliasGroupIndex)) {
                found = true;
                break;
            }
        }
        if (found == false) {
            ClockPinInfo.push_back (usage);
        }

        if (alias_group != NULL) {
            std::set<unsigned int>::iterator it1;
            const std::set<unsigned int> &ccells = alias_group -> GetCompositeCells();
            for (it1 = ccells.begin(); it1 != ccells.end(); ++it1) {
                UTLCCellSupport ccell(*it1);
                if (ccell.Valid()) {
                    int wfrowid = ccell.GetWFRowId();
                    if (wfrowid >= 0) {
                        if (ClockWFTableRowId < 0) {
                            ClockWFTableRowId = wfrowid;
                        }
                        else {
                            if (ClockWFTableRowId != wfrowid) {
                                UTLWFCompilerSupport wfc_support = Parent.GetGenericWFCompiler();
                                if (wfc_support.Valid()) {
                                    char buff[65535];
                                    PinM NewPin = UTL_GetPinMFromPgid(alias_group->GetPin());
                                    PinM ExistingPin = UTL_GetPinMFromPgid(ClockPinInfo[0].Pin);
                                    
                                    // Get the WFTRow name of the exiting clock-pin
                                    UTL::StringS existing_wftrow_name ("Unknown");
                                    const AliasGroup *existing_alias_group = Parent.GetAliasGroup (ClockPinInfo[0].Pin, ClockPinInfo[0].AliasGroupIndex);
                                    if (existing_alias_group != NULL) {
                                        int existing_ccell_id = existing_alias_group->GetResolvedCompositeCellId(CMP);
                                        UTLCCellSupport existing_ccell(existing_ccell_id);
                                        if (existing_ccell.Valid()) {
                                            existing_wftrow_name = existing_ccell.GetWFCellName();
                                        }
                                    }

                                    sprintf(buff, "PatternSetup \"%s\", Pin \"%s\", WaveformTable Row \"%s\":\nThe %s digital instrument \
utilizes a shared timing architecture for both the clock-pins of a given port. Therefore, the same WaveformTable Row must be used to resolve \
both clock-pins of a given port. The following two pins violate this rule as they share the same port:\nPin \"%s\" is defined by \
WaveformTable Row \"%s\", and\nPin \"%s\" is defined by WaveformTable Row \"%s\".",
                                            (const char *)wfc_support.GetParentName(),
                                            (const char *)NewPin.GetName(),
                                            (const char *)ccell.GetWFCellName(),
                                            GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                                            (const char *)NewPin.GetName(),
                                            (const char *)ccell.GetWFCellName(),
                                            (const char *)ExistingPin.GetName(),
                                            (const char *)existing_wftrow_name);
                                    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                                    status = false;
                                    break; // break the for-loop, as there is no sence in reporting the same error for the remaining cells.
                                }
                            }
                        }
                    }
                }
            }
	    if (status == true) {
		if (ClockPortExprs[DRV] == UTL_VOID)
		    ClockPortExprs[DRV] = alias_group->GetExpression(DRV);
		if (ClockPortExprs[CMP] == UTL_VOID)
		    ClockPortExprs[CMP] = alias_group->GetExpression(CMP);
		if (ClockPortExprs[IOE] == UTL_VOID)
		    ClockPortExprs[IOE] = alias_group->GetExpression(IOE);
		if (WFTNameId < 0) 
		    WFTNameId = alias_group->GetWFTNameId();
	    }
        }
    }
    return status;
}


int PortUsage::
GetLocalExprId (MP_ExprType type, bool create)
{
    if ((LocalExprIds[type] == -1) && (create == true))
        LocalExprIds[type] = UTLExpressionSupport::AllocateExpression();
    return LocalExprIds[type];
}


// ---------------------------------------------------------------------------
// PortUsage::MasterPinCompatible
// ---------------------------------------------------------------------------
bool PortUsage::
MasterPinCompatible(PortUsage *other)
{
    bool status = true;
    if (other != NULL) {
        // Check if the WaveformTableRowsId matches; if so, then it is a candidate for mcl master grouping
        if ((DataWFTableRowId == other->DataWFTableRowId) &&
            (ClockWFTableRowId == other->ClockWFTableRowId)) {
            // Check if the expressions on the ports match; if so, then it is a candidate for mcl master grouping
            for (int ii=0; ii<NUM_MARKERS; ++ii) {
                // Check the DataPort expressions
                if (DataPortExprs[ii] != UTL_VOID) {
                    if (other->DataPortExprs[ii] != UTL_VOID) {
                        if (DataPortExprs[ii].SameComposition (other->DataPortExprs[ii]) == false) {
                            status = false;
                            break;
                        }
                    }
                    else {
                        status = false;
                        break;
                    }
                }
                else {
                    if (other->DataPortExprs[ii] != UTL_VOID) {
                        status = false;
                        break;
                    }
                }
                // Check the ClockPort expressions
                if (ClockPortExprs[ii] != UTL_VOID) {
                    if (other->ClockPortExprs[ii] != UTL_VOID) {
                        if (ClockPortExprs[ii].SameComposition (other->ClockPortExprs[ii]) == false) {
                            status = false;
                            break;
                        }
                    }
                    else {
                        status = false;
                        break;
                    }
                }
                else {
                    if (other->ClockPortExprs[ii] != UTL_VOID) {
                        status = false;
                        break;
                    }
                }
            }
        }
        else {
            status = false;
        }
    }
    else {
        status = false;
    }
    return status;
}


void PortUsage::
SetMaster (bool is_master, int master_port_index)
{
    MasterPortFlag = is_master;
    MasterPortIndex = master_port_index;
}


bool PortUsage::
IsMaster () const
{
    return MasterPortFlag;
}

int PortUsage::
GetMasterPortIndex() const
{
    return MasterPortIndex;
}

void PortUsage::
DebugDump(FILE *file, int indent) const
{
    fprintf(file, "%sMasterPortFlag: %s, MasterPortIndex: %d\n", GetIndent(indent), IsMaster() == true ? "True" : "False", MasterPortIndex);
    fprintf(file, "%sDataWFTableRowId: %d\n", GetIndent(indent), DataWFTableRowId);
    int ii = 0;
    for (ii = 0; ii < NUM_MARKERS; ++ii) {
        if (DataPortExprs[ii] != UTL_VOID) {
            StringS expr_name = DataPortExprs[ii].GetName();
            StringS expr_string = DataPortExprs[ii].GetInputString();
            fprintf(file, "%sDataPortExprs[%3s]: ExprName (String):     %s (%s)\n", GetIndent(indent), 
                    GetMarkerName ((MP_Marker)ii), 
                    (const char *)expr_name != NULL ? (const char *)expr_name : "NULL",
		    (const char *)expr_string != NULL ? (const char *)expr_string : "NULL");
        }
    }
    for (ii = 0; ii < DataPinInfo.size(); ++ii)
        fprintf(file, "%sData-Pin[%d]:  %4d, Site: %4d, AliasGroupIndex: %4d\n", GetIndent(indent+1),
                ii,
                DataPinInfo[ii].Pin,
                (int)DataPinInfo[ii].Site,
                DataPinInfo[ii].AliasGroupIndex);

    fprintf(file, "\n%sClockWFTableRowId: %d\n", GetIndent(indent), ClockWFTableRowId);
    for (ii = 0; ii < NUM_MARKERS; ++ii) {
        if (ClockPortExprs[ii] != UTL_VOID) {
            StringS expr_name = ClockPortExprs[ii].GetName();
            StringS expr_string = ClockPortExprs[ii].GetInputString();
            fprintf(file, "%sClockPortExprs[%3s]: ExprName (String):     %s (%s)\n", GetIndent(indent),
                    GetMarkerName ((MP_Marker)ii),
                    (const char *)expr_name != NULL ? (const char *)expr_name : "NULL",
                    (const char *)expr_string != NULL ? (const char *)expr_string : "NULL");
        }
    }
    for (ii = 0; ii < ClockPinInfo.size(); ++ii)
        fprintf(file, "%sClock-Pin[%d]:  %4d, Site: %4d, AliasGroupIndex: %4d\n", GetIndent(indent+1),
                ii,
                ClockPinInfo[ii].Pin,
                (int)ClockPinInfo[ii].Site,
                ClockPinInfo[ii].AliasGroupIndex);

    fprintf(file, "\n");
    for (ii = 0; ii < NUM_PORT_EXPR; ii++) {
        UTL::Expression ee = UTLExpressionSupport::GetExpression (LocalExprIds[ii]);
        fprintf(file, "%sLocalExprIds[%-14s]: %d (%s)\n", GetIndent(indent),
                GetExprTypeName((MP_ExprType)ii),
                LocalExprIds[ii],
                ee.Valid() == true ? (const char *)ee.GetInputString() : "NULL");
    }
}


// The following is a function that will get called when the allocated expression (LocalExprId)
// in WFCGroupData is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
static double mp_period_expression_callback(SITE site, const std::vector<double> &vals)
{
    if (vals.size() == 2) {
        double overall_period = vals[0];
        double period = vals[1];
        int ratio = (period + 1e-12) / overall_period;
        if (period < (overall_period + (overall_period / 2.0)))		// closer to overall period then decimate by 2
            return overall_period;
        for (int ii = 1; ii < 7; ii++) {				// 2 - 128:   2, 4, 8, 16, 32, 64, 128
            double prev = overall_period * (1 << (ii - 1));
            double curr = prev * 2.0;
            double next = curr * 2.0;
            if ((period >= (prev + ((curr - prev) / 2.0))) && (period < (curr + ((next - curr) / 2.0))))
                return curr;
        }
        return overall_period * ratio;
    }
    else throw std::runtime_error("MP::WFCGroupData mp_period_expression_callback");
    return 1e-6;
}

int WFCGroupData::PeriodCBHandle = -1;

// ---------------------------------------------------------------------------
// WFCGroupData::WFCGroupData will contain group based information
// that will be used for quick access to wfcgroup setup and execution
// ---------------------------------------------------------------------------

WFCGroupData::
WFCGroupData (WFCompilerSlice &parent, unsigned int group_id) :
    Parent(parent),
    GroupId(group_id),
    UserExpr(),
    LocalExprId(-1),
    IsValid(false)
{
    if (PeriodCBHandle < 0)
        PeriodCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::Instance()->GetHWType(), mp_period_expression_callback);
}

WFCGroupData::
~WFCGroupData ()
{
    if (LocalExprId >= 0) {
        UTLExpressionSupport::DeleteExpression(LocalExprId);
        LocalExprId = -1;
    }
}

bool WFCGroupData::
ValidatePeriod()
{
    UTLWFCGroupSupport group(GroupId);
    IsValid = false;
    if (group.Valid()) {
        const UTL::Expression &ee = group.GetPeriod (UTLWFCGroupSupport::VECTOR, 0);
        if (ee.Valid() && ee.GetFloatValue() != UTL_VOID) {
            UserExpr = ee;
            IsValid = true;
            return true;
        }
        else {
            UTLWFCompilerSupport wfc_support = Parent.GetGenericWFCompiler();
            char buff[4096];
            sprintf(buff, "PatternSetup \"%s\", Invalid or incomplete period expression assigned to WFTRef \"%s\"", (const char *)wfc_support.GetParentName(), (const char *)group.GetName());
            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
        }
    } 
    return false;
}

bool WFCGroupData::
ResolvePeriod(const UTL::Expression &ref_period)
{
    if (IsValid && ref_period.Valid()) {
         if (LocalExprId < 0)
             LocalExprId = UTLExpressionSupport::AllocateExpression();		// This has to come from UTLExpressionSupport pool for ChangeExpression below to work 
         const char *ref_name = UTLExpressionSupport::GetExpressionName(ref_period);
         const char *user_name = UTLExpressionSupport::GetExpressionName(UserExpr);
         if ((ref_name != NULL) && (user_name != NULL)) {
             std::string str = ref_name;					// overall period goes into the first location
             str += ",";							// comma delimited
             str += user_name;							// this period goes into the second location
             if (UTLExpressionSupport::ChangeExpression(LocalExprId, PeriodCBHandle, str.c_str()))
                 return true;
         }
         else throw std::runtime_error("MP::WFCGroupData::ResolvePeriod");
    }
    return false;
}

const UTL::StringS WFCGroupData::
GetGroupName() const
{
    UTLWFCGroupSupport group(GroupId);
    if (group.Valid())
        return group.GetName();
    return "";
}

const UTL::Expression &WFCGroupData::
GetUserExpression() const
{
    return UserExpr;
}

int WFCGroupData::
GetLocalExprId() const
{
    return LocalExprId;
}

unsigned int WFCGroupData::
GetWFCGroupId() const
{
    return GroupId;
}

// The following is a function that will get called when the allocated expression (OverallPeriodExprId)
// in WFCompilerSlice is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
static double mp_overall_period_expression_callback(SITE site, const std::vector<double> &vals)
{
        // At this point in time, we expect all expressions to be the same but they could be below 533MHz to which we need to multiply them into the correct range
    if (vals.size() > 0) {
        int ii;
        bool all_same = true;
        for (ii = 1; ii < vals.size(); ii++) {
            double diff = vals[ii] - vals[0];
            if ((diff < -1e-15) || (diff > 1e-15))
                all_same = false;
        }
        if (all_same) {
            double period_val = vals[0];
            if (period_val < RsrcAllocManager::GetMinPeriod()) {                      // running too fast, display an error
                char buff[65535];
                WFCompiler *wfc = WFCompilerManager::Instance() -> GetActiveWFCompiler();
                if (wfc != NULL) {
                    UTLWFCompilerSupport wfc_support(wfc -> GetWFCId());
                    char buff2[65535];
                    for (ii = 0; ii < vals.size(); ii++) {
                        if (ii != 0) {
                            int len = strlen(buff2);
                            snprintf(&buff2[len], sizeof(buff2) - len, ", %16.10fns", vals[ii] * 1e9);
                        }
                        else
                            snprintf(buff2, sizeof(buff2), "%16.10fns", vals[ii] * 1e9);
                    }
                    snprintf(buff, sizeof(buff), "PatternSetup \"%s\": Minimum period violation for %s digital. Minimum period is %16.10Lfns, period value(s) detected: %s",
                            (const char *)wfc_support.GetParentName(),
                            GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                            RsrcAllocManager::GetMinPeriod() * 1e9,
                            buff2);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                    return RsrcAllocManager::GetMinPeriod();
                }
            }
            double max_period = RsrcAllocManager::GetMaxPeriod() + 1e-12;
            while(period_val > max_period)                                            // running too slow, fix with decimation
                period_val /= 2.0;
            return period_val;
        }
        else {
            char buff[65535];
            WFCompiler *wfc = WFCompilerManager::Instance() -> GetActiveWFCompiler();
            if (wfc != NULL) {
                UTLWFCompilerSupport wfc_support(wfc -> GetWFCId());
                char buff2[65535];
                for (ii = 0; ii < vals.size(); ii++) {
                    if (ii != 0) {
                        int len = strlen(buff2);
                        snprintf(&buff2[len], sizeof(buff2) - len, ", %16.10fns", vals[ii] * 1e9);
                    }
                    else
                        snprintf(buff2, sizeof(buff2), "%16.10fns", vals[ii] * 1e9);
                }
                snprintf(buff, sizeof(buff), "PatternSetup \"%s\": Mixed %s Period values programmed in the same Domain. %s supports a single period per Domain, period value(s) detected: %s",
                        (const char *)wfc_support.GetParentName(), 
                        GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), 
                        GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
                        buff2);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                return RsrcAllocManager::GetMinPeriod();
            }
        }
    }
    return RsrcAllocManager::GetMinPeriod();
}

// The following is a function that will get called when the allocated drive timing expression
// in WFCompilerSlice is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
static double mp_drive_timing_expression_callback(SITE site, const std::vector<double> &values)
{
    double ret = 0.0;
    if (values.size() > 0) {
        bool all_same = true;
        for (int ii = 1; ii < values.size(); ii++) {
            double diff = values[ii] - values[0];
            if ((diff < -1e-12) || (diff > 1e-12))
                all_same = false;
        }
        if (all_same) {
            ret = values[0];
        }
        else {
            char buff[65535];
            WFCompiler *wfc = WFCompilerManager::Instance() -> GetActiveWFCompiler();
            if (wfc != NULL) {
                UTLWFCompilerSupport wfc_support(wfc -> GetWFCId());
                if (wfc_support.Valid()) {
                    char buff2[65535];
                    for (int ii = 0; ii < values.size(); ii++) {
                        if (ii != 0) {
                            int len = strlen(buff2);
                            snprintf(&buff2[len], sizeof(buff2) - len, ", %4.5fns", values[ii] * 1e9);
                        }
                        else
                            snprintf(buff2, sizeof(buff2), "%4.5fns", values[ii] * 1e9);
                    }
                    snprintf(buff, sizeof(buff), "PatternSetup \"%s\": The MP1 digital instrument requires the same drive timing value across all DriveData and DriveIO events across all WaveformTable Row definitions. The following values were detected: %s %s",  //SPR 161389
                            (const char *)wfc_support.GetParentName(), 
                            GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), 
                            buff2);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                    ret = RsrcAllocManager::GetMinMarker();
                }
            }
        }
    }
    return ret;
}
    
// The following is a function that will get called when the allocated compare timing expression
// in WFCompilerSlice is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
static double mp_compare_timing_expression_callback(SITE site, const std::vector<double> &values)
{
    // This function expects 2 values:
    //     values[0] = data-pin-compare timing value
    //     values[1] = clock-pin compare timing value
    // anything else is considered an internal error
    // This function will return the minimum (lowest) value of the two compare timing values (either the data-pin-compare ore the clock-pin-compare value)
    
    if (values.size() == 2)
	return (std::min (values[0], values[1]));
    else
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Internal error in: mp_compare_timing_expression_callback; Unexpected number of expressions.");
    return 0.0;
}

// The following is a function that will get called when the allocated expression (the compare PhaseExpression)
// in WFCompilerSlice is evaluated in the Expression processor. The routine is registered once and
// then referred to by the handle returned by UTLExpressionSupport::AllocateCallbackFunction.
static double mp_compare_phase_expression_callback(SITE site, const std::vector<double> &values)
{
    // This function expects 3 values:
    //     values[0] = the user period value 
    //     values[1] = a data-pin-compare value
    //     values[2] = a clock-pin-compare value
    // anything else is considered an internal error
    // This function will check that that the delta between the data-pin-compare value and the clock-pin-compare value is either 0, or +180 degree of the period value
    // This function will return:
    //      0.0 (MP_PHASE_0D  ) when the clock-pin-compare value is the same as  the data-pin-compare value
    //     +1.0 (MP_PHASE_P180D) when the clock-pin-compare value is greater than the data-pin-compare value by 180 degrees of the period value

    double ret = 0.0;
    if (values.size() == 3) {

        double diff = values[1] - values[2];                   // data-pin-value - clock-pin-value              => check data equal clock           => MP_PHASE_0D
        if ((diff > -1e-12) && (diff < 1e-12)) {
            ret = MP_PHASE_0D;
        }
        else {
            double p180_degrees = values[0] / 2;
	    diff = values[1] - values[2] + p180_degrees;       // data-pin-value - clock-pin-value + 180degrees => check data is earlier than clock => MP_PHASE_P180D
            if ((diff > -1e-12) && (diff < 1e-12)) {
                ret = MP_PHASE_P180D;
            }
	    else {
		double dec_trigger_period = 1.875e-9;
		double period_diff = values[0] - dec_trigger_period;
		if ((period_diff > -1e-12) && (period_diff < 1e-12))
		    period_diff = 0.0;

		if (period_diff > 0.0) {                       // decimation / replication is used              => fault as data-pin-value != clock-pin-value
		    char buff[65535];
		    WFCompiler *wfc = WFCompilerManager::Instance() -> GetActiveWFCompiler();
		    if (wfc != NULL) {
			UTLWFCompilerSupport wfc_support(wfc -> GetWFCId());
			if (wfc_support.Valid()) {
			    double clock_data_delta = (values[2] - values[1]);
			    sprintf(buff, "PatternSetup \"%s\": The %s digital instrument does not support different compare timing values \
between the clock-pins and the data-pins of a given port when the period value is greater than 1.875ns (frequency less than 533.333MHz). \
Values detected:\n\
    Compare timing value of the data-pins:   %4.5fns\n\
    Compare timing value of the clock-pins:  %4.5fns\n\
    Delta:                                   %4.5fns\n\
    Period value:                            %4.5fns\n\
Expected delta:\n\
    %4.5fns\n\
Note: The instrument does support a +180 degree phase offset between the compare value of the clock-pins and the compare value of the data-pins of a given port \
provided the period value is less than (or equal to) 1.875ns (frequency values of greater than (or equal to) 533.333MHz).", 
				    (const char *)wfc_support.GetParentName(),
				    GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
				    values[1] * 1e9,          // data-pin value
				    values[2] * 1e9,          // clock-pin value
				    clock_data_delta * 1e9,   // delta of clock-pin and the data-pin
				    values[0] * 1e9,          // period value
				    0.0);                     //   0 degrees 
			    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
			    ret = 0.0;
			}
		    }
		}
		else {                                         // decimation / replication is *NOT* used        => fault as the delta between data-pin-value and clock-pin-value is not 180 degrees of the user period
		    char buff[65535];
		    WFCompiler *wfc = WFCompilerManager::Instance() -> GetActiveWFCompiler();
		    if (wfc != NULL) {
			UTLWFCompilerSupport wfc_support(wfc -> GetWFCId());
			if (wfc_support.Valid()) {
			    double clock_data_delta = (values[2] - values[1]);
			    sprintf(buff, "PatternSetup \"%s\": The %s digital instrument requires a specific phase relationship of the \
compare timing between the clock-pins and the data-pins of a given port. The phase relationship between those two compare values must \
be either 0 degrees of +180 degrees of the period.\n\
Values detected:\n\
    Compare timing value of the data-pins:   %4.5fns\n\
    Compare timing value of the clock-pins:  %4.5fns\n\
    Delta:                                   %4.5fns\n\
    Period value:                            %4.5fns\n\
Expected delta:\n\
    %4.5fns, or\n\
    %4.5fns (+180 degrees of the period value)\n", 
				    (const char *)wfc_support.GetParentName(),
				    GetInstrumentName(WFCompilerManager::Instance()->GetHWType()),
				    values[1] * 1e9,          // data-pin value
				    values[2] * 1e9,          // clock-pin value
				    clock_data_delta * 1e9,   // delta of clock-pin and the data-pin
				    values[0] * 1e9,          // period value
				    0.0,                      //   0 degrees 
				    p180_degrees * 1e9);      // 180 degrees value
			    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
			    ret = 0.0;
			}
		    }
		}
	    }
	}
    }
    else { throw std::runtime_error("MP unexpected number of values in mp_compare_phase_expression_callback"); } // henk - ensure there is a catch
    
    return ret;
}

int WFCompilerSlice::OverallPeriodCBHandle = -1;
int WFCompilerSlice::DriveTimingCBHandle = -1;
int WFCompilerSlice::CompareTimingCBHandle = -1;
int WFCompilerSlice::ComparePhaseCBHandle = -1;

// ---------------------------------------------------------------------------
// WFCompiler::WFCompilerSlice will contain slice based information
// that will be used for quick access to slice setup and execution
// ---------------------------------------------------------------------------
WFCompilerSlice::
WFCompilerSlice (WFCompiler &parent, const UTLDigitalSlice &slice) :
    Parent(parent),
    Slice(slice),
    Id(-1),
    WFCGroups(),
    SlicePinML(),
    SlicePinsExprId(-1),
    SlicePins(),
    MasterPins(),
    MasterGroups(),
    MCLMasterPins(),
    MCLMasterGroups(),
    AliasGroups(),
    PortUsages(),
    PinDirectionData(),
    OverallPeriodExprId(-1),
    MarkerMCLHandle(-1)
{
    // initialize
    Id = Parent.GetWFCId();
    if (OverallPeriodCBHandle < 0)
        OverallPeriodCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::Instance()->GetHWType(), mp_overall_period_expression_callback);

    if (DriveTimingCBHandle < 0)
        DriveTimingCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::Instance()->GetHWType(), mp_drive_timing_expression_callback);

    if (CompareTimingCBHandle < 0)
        CompareTimingCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::Instance()->GetHWType(), mp_compare_timing_expression_callback);

    if (ComparePhaseCBHandle < 0)
        ComparePhaseCBHandle = UTLExpressionSupport::AllocateCallbackFunction(WFCompilerManager::Instance()->GetHWType(), mp_compare_phase_expression_callback);
}

WFCompilerSlice::
~WFCompilerSlice () {
    for (std::map<unsigned int, WFCGroupData *>::iterator it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1)
        if (it1 -> second != NULL)
            delete it1 -> second;
    WFCGroups.clear();
    SlicePins.clear();
    MasterPins.clear();
    MCLMasterPins.clear();
    PinDirectionData.clear();
    if (OverallPeriodExprId >= 0)
        UTLExpressionSupport::DeleteExpression(OverallPeriodExprId);
    if (SlicePinsExprId >= 0)
        UTLExpressionSupport::DeleteExpression(SlicePinsExprId);

    for (int ii = 0; ii < AliasGroups.size(); ++ii) {
        for (int jj = 0; jj < AliasGroups[ii].size(); ++jj) {
            if (AliasGroups[ii][jj] != NULL) {
                delete AliasGroups[ii][jj];
		AliasGroups[ii][jj] = NULL;
	    }
	}
        AliasGroups[ii].clear();
    }
    AliasGroups.clear();

    for (int ii = 0; ii < PortUsages.size(); ++ii)
        if (PortUsages[ii] != NULL)
            delete PortUsages[ii];
    PortUsages.clear();

    UTLWFCompilerSupport wfc_support(Id);
    if (wfc_support.Valid()) {

	if (MarkerMCLHandle >= 0) {
            wfc_support.DeallocateMclHandle(MarkerMCLHandle);
	    MarkerMCLHandle = -1;
	}

        UTLPatternNamespaceSupport ns = wfc_support.GetPatternNameSpace();
	for (int ii = 0; ii < MasterGroups.size(); ii++)
	    if (MasterGroups[ii] >= 0)
		ns.DeleteLocalExpression(MasterGroups[ii]);
	MasterGroups.clear();

	for (int ii = 0; ii < MCLMasterGroups.size(); ii++)
	    if (MCLMasterGroups[ii] >= 0)
		ns.DeleteLocalExpression(MCLMasterGroups[ii]);
	MCLMasterGroups.clear();
    }
}

UTLWFCompilerSupport WFCompilerSlice::
GetGenericWFCompiler() const {
    return UTLWFCompilerSupport(Parent.GetWFCId());    
}

const int WFCompilerSlice::
GetDomainID() const {
    return Slice.GetDomainId();
}

const int WFCompilerSlice::
GetDataRatio() const {
    return Slice.GetDataRatio();
}

const UTLDigitalSlice & WFCompilerSlice::
GetSlice() const {
    return Slice;
}

const PinML & WFCompilerSlice::
GetSlicePinML() const {
    return SlicePinML;
}

int WFCompilerSlice::
GetSlicePinExprId()
{
    if (SlicePinsExprId < 0) {
        SlicePinsExprId = UTLExpressionSupport::AllocateExpression();
        std::string str;
        for (PinMLIter p1 = SlicePinML.Begin(); !p1.End(); ++p1) {
            if (str.size() > 0)
                str += "+";
            str += (*p1).GetName();
        }
        if (str.size() > 0)
            UTLExpressionSupport::ChangeExpression(SlicePinsExprId, str.c_str());
    }
    return SlicePinsExprId;
}

bool WFCompilerSlice::
IsValidPin(const int pin) const {
    // check for valid slice pin
    if ((pin >= 0) && pin < SlicePins.size())
        return SlicePins[pin];
    else
        return false;
}



// ---------------------------------------------------------------------------
// WFCompilerSlice::CalcMasterPins operates on the content of the AliasGroups
// it therefore requires that the AliasGroups are created for all the pins;
// not just the master pins
// ---------------------------------------------------------------------------
bool WFCompilerSlice::
CalcMasterPins ()
{
    bool status = true;
    if (SlicePinML.Valid()) { // valid pins
        int num_pins = SlicePins.size();
        std::vector<int> master_pins (num_pins, -1);

        for (int pin1 = 0; pin1 < num_pins; ++pin1) {
            if ((IsValidPin(pin1)) && (master_pins[pin1] < 0)) {
                master_pins[pin1] = pin1;

                const LowSpeedAttr *pin1_attr = Parent.GetPinLSAttr(pin1);
                MP_PinFunction pin1_function = (pin1_attr != NULL) ? pin1_attr->GetPinModeFunction() : MP_PF_UNDEF;
                int pin1_clock_pin = (pin1_function == MP_PF_DATA) ? Parent.GetClockPin(pin1) : -1;

                for (int pin2 = pin1 + 1; pin2 < num_pins; ++pin2) {
                    // Discard invalid pins
                    if (IsValidPin(pin2) == false)
                        continue;

                    // Discard pin2, if pin2 is allready associated in a master-slave relationship
                    if (master_pins[pin2] >= 0)
                        continue;

                    // Only allow master-slave relationship for pins that have the same pin-function (data-pin or clock-pin)
                    const LowSpeedAttr *pin2_attr = Parent.GetPinLSAttr(pin2);
                    MP_PinFunction pin2_function = (pin2_attr != NULL) ? pin2_attr->GetPinModeFunction() : MP_PF_UNDEF;
                    if (pin1_function != pin2_function)
                        continue;

                    // Only allow master-slave relationship for data-pins that share the same source synchronous clock pin definition
                    int pin2_clock_pin = (pin2_function == MP_PF_DATA) ? Parent.GetClockPin(pin2) : -1;
                    if (pin1_clock_pin != pin2_clock_pin)
                        continue;

                    // Only allow master-slave relationship incase the pattern requirements created the same number of alias groups.
                    if (AliasGroups[pin1].size() != AliasGroups[pin2].size())
                        continue;

                    // Only allow master-slave relationship incase the content of the alias group is master-pin-compatible
                    bool compatible = true;
                    for (int ii = 0; ii < AliasGroups[pin1].size(); ++ii) {
                        if (AliasGroups[pin1][ii] != NULL) {
                            compatible &= AliasGroups[pin1][ii] -> MasterPinCompatible (AliasGroups[pin2][ii]);
                        }
                    }
                    if (compatible == true)
                        master_pins[pin2] = pin1;
                }
            }
        }
        if ((MasterPins.size() != master_pins.size()) || (MasterPins != master_pins)) {
            MasterPins = master_pins; 
        }
    }
    return status;
}


// ---------------------------------------------------------------------------
// WFCompilerSlice::CalcMCLMasterPins operates on the content of the PortUsage
// data structures
// ---------------------------------------------------------------------------
bool WFCompilerSlice::
CalcMCLMasterPins ()
{
    bool status = true;
    // Look through all the data-pins port usages. Pins can be marked master/slave provided that the
    // WFTableRow is the same for each of the ports.

    if (SlicePinML.Valid()) { // valid pins
        int num_ports = PortUsages.size();
        std::vector<int> master_ports (num_ports, -1);

        for (int ii = 0; ii < num_ports; ++ii) {
            if (master_ports[ii] == -1) {
                if (PortUsages[ii] != NULL) {
                    master_ports[ii] = ii;
                    for (int jj = ii+1; jj < num_ports; ++jj) {
                        if (master_ports[jj] == -1) {
                            if (PortUsages[jj] != NULL) {
                                if (PortUsages[ii]->MasterPinCompatible (PortUsages[jj])) {
                                    master_ports[jj] = ii;
                                }
                            }
                        }
                    }
                }
            }
        }

        int num_pins = SlicePins.size();
        MCLMasterPins.clear();
        MCLMasterPins.resize (num_pins, -1);

        for (int ii = 0; ii < master_ports.size(); ++ii) {
            if (master_ports[ii] != -1) {
                // process the data-pins
                int ref_pin = -1;
                if (PortUsages[ii] != NULL) {
                    for (int zz = 0; zz < PortUsages[ii]->DataPinInfo.size(); ++zz) {
                        int pin = PortUsages[ii]->DataPinInfo[zz].Pin;
                        if (MCLMasterPins[pin] < 0) {
                            if (ref_pin == -1) {
                                ref_pin = pin;
                            }
                            MCLMasterPins[pin]= ref_pin;
                        }
                    }
                }
                for (int jj = ii + 1; jj < master_ports.size(); ++jj) {
                    if (master_ports[ii] == master_ports[jj]) {
                        if (PortUsages[jj] != NULL) {
                            for (int zz = 0; zz < PortUsages[jj]->DataPinInfo.size(); ++zz) {
                                int pin = PortUsages[jj]->DataPinInfo[zz].Pin;
                                if (MCLMasterPins[pin] < 0) {
                                    MCLMasterPins[pin] = ref_pin;
                                }
                            }
                        }
                    }
                }
                // process the clock-pins
                ref_pin = -1;
                if (PortUsages[ii] != NULL) {
                    for (int zz = 0; zz < PortUsages[ii]->ClockPinInfo.size(); ++zz) {
                        int pin = PortUsages[ii]->ClockPinInfo[zz].Pin;
                        if (MCLMasterPins[pin] < 0) {
                            if (ref_pin == -1) {
                                ref_pin = pin;
                            }
                            MCLMasterPins[pin] = ref_pin;
                        }
                    }
                }
                for (int jj = ii + 1; jj < master_ports.size(); ++jj) {
                    if (master_ports[ii] == master_ports[jj]) {
                        if (PortUsages[jj] != NULL) {
                            for (int zz = 0; zz < PortUsages[jj]->ClockPinInfo.size(); ++zz) {
                                int pin = PortUsages[jj]->ClockPinInfo[zz].Pin;
                                if (MCLMasterPins[pin] < 0) {
                                    MCLMasterPins[pin] = ref_pin;
                                }
                            }
                        }
                    }
                }
            }
        }
	for (int ii = 0; ii < num_ports; ++ii) {
	    if (PortUsages[ii] != NULL) {
		if (master_ports[ii] == ii) {
		    PortUsages[ii]->SetMaster(true, master_ports[ii]);
		}
		else {
		    PortUsages[ii]->SetMaster(false, master_ports[ii]);
		}
	    }
	}
    }
    return status;
}


// Get Master Pin Expression by pgid   - created as needed  
const UTL::Expression WFCompilerSlice::
GetMCLMasterPinExpr(int pin) const
{
    UTLWFCompilerSupport wfc_support(Id);
    if (wfc_support.Valid()) {
        UTLPatternNamespaceSupport ns = wfc_support.GetPatternNameSpace();
        if (ns.Valid() && (pin >= 0) && (pin < MCLMasterPins.size())) {
            int master_pin = MCLMasterPins[pin];
            if (master_pin >= 0) {              // is Valid if not negative
                if (master_pin >= MCLMasterGroups.size())
                    ((WFCompilerSlice *)this) -> MCLMasterGroups.resize(master_pin + 1, -1);
                if (MCLMasterGroups[master_pin] < 0)
                    ((WFCompilerSlice *)this) -> MCLMasterGroups[master_pin] = ns.AllocateLocalPinGroupExpression();
                if (MCLMasterGroups[master_pin] >= 0) {
                    Expression ee = ns.GetLocalExpression(MCLMasterGroups[master_pin]);
                    PinML pins = ee.GetPinValue();
                    if (pins.GetNumPins() < 1) {                        // needs to be rebuilt
                        std::string pin_names;
                        for (int ii = 0; ii < MCLMasterPins.size(); ii++) {
                            if (MCLMasterPins[ii] == master_pin) {
                                PinM pin = UTL_GetPinMFromPgid(ii);
                                if (pin.Valid()) {
                                    if (pin_names.size() > 0)
                                        pin_names += "+";
                                    pin_names += ((const char *)pin.GetName());
                                }
                            }
                        }
                        ns.ChangeLocalExpression(MCLMasterGroups[master_pin], pin_names.c_str());
                    }
                    return ee;
                }    
                { throw std::runtime_error("MP::WFCompilerSlice::GetMCLMasterPinExpr"); }
            }
        }
    }
    return UTL_VOID;
}


int WFCompilerSlice::
GetNumAliasGroups(int pin) const
{
    if ((pin >= 0) && (pin < AliasGroups.size()))
        return AliasGroups[pin].size();
    return 0;
}


const AliasGroup * WFCompilerSlice::
GetAliasGroup(int pin, int index) const
{
    if ((pin >= 0) && (pin < AliasGroups.size()))
	if ((index >= 0) && (index < AliasGroups[pin].size()))
	    return AliasGroups[pin][index];
    return NULL;
}


int WFCompilerSlice::
GetNumWFCGroups() const
{
    return WFCGroups.size();
}

const WFCGroupData * WFCompilerSlice::
GetWFCGroup(int index) const {
    if ((index >= 0) && (index < WFCGroups.size())) {
        std::map<unsigned int, WFCGroupData *>::const_iterator it1 = WFCGroups.begin();
        if (index > 0)
            std::advance(it1, index);
        return it1 -> second;
    }
    return NULL;
}

const UTL::Expression WFCompilerSlice::
GetOverallPeriodExpr() const
{
    return UTLExpressionSupport::GetExpression(OverallPeriodExprId);
}

const UTL::Expression WFCompilerSlice::
GetFirstPeriodExpr() const
{
    UTLWFCompilerSupport wfc_support = GetGenericWFCompiler();
    if (wfc_support.Valid() && (SlicePins.size() > 0)) {                // Some Slices may not have MP1 pins
        for (std::map<unsigned int, WFCGroupData *>::const_iterator it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1) {
            if (it1 -> second != NULL) {
                int local_expr_id =  it1 -> second -> GetLocalExprId();
                if (local_expr_id >= 0) {
                    Expression ee1 = UTLExpressionSupport::GetExpression(local_expr_id);
                    if (ee1.Valid())
                        return ee1;
                }
            }
        }
    }
    return UTLExpressionSupport::GetExpression(OverallPeriodExprId);
}

const PortUsageArray &WFCompilerSlice::
GetPortUsage() const
{
    return PortUsages;
}

static unsigned char GetPatternData(const UTLCCellSupport::UCellAliasInfoStruct &cellInfo) {
    unsigned char pData(0);
    int data = cellInfo.AliasData;
    UTLCCellSupport::UCellAliasDirEnum dir = cellInfo.AliasDirection;
    // MP instrument supports only Input, Output, or Mask
    // Pattern data would be in the following format:  IO Mask Data (unsigned char, with Data being the LSB)
    static unsigned char IO_HIGH   (0x4); // drivers on
    static unsigned char IO_LOW    (0x0); // drivers off
    static unsigned char MASK_HIGH (0x2); // comparators off
    static unsigned char MASK_LOW  (0x0); // comparators on
    static unsigned char DATA_HIGH (0x1); // data high
    static unsigned char DATA_LOW  (0x0); // data low
    switch (dir) {
        case UTLCCellSupport::AM_DIR_INPUT:
            if (data % 2)
                pData = IO_HIGH | MASK_HIGH | DATA_HIGH;
            else
                pData = IO_HIGH | MASK_HIGH | DATA_LOW;
            break;
        case UTLCCellSupport::AM_DIR_OUTPUT:
            if (data % 2)
                pData = IO_LOW | MASK_LOW | DATA_HIGH;
            else
                pData = IO_LOW | MASK_LOW | DATA_LOW;
            break;
        case UTLCCellSupport::AM_DIR_MASK:
        default:
            pData = IO_LOW | MASK_HIGH | DATA_LOW; // force data low
            break;
    }
    return pData;
}

bool WFCompilerSlice::
ResolveValidation(UTLWFCompilerSupport &wfc_support)
{
    bool status = true;

    std::vector<std::vector<std::set<int> > > perSlotPortPins;
    if (SlicePinML.Valid()) { // valid pins
        utl_IPinML pins = UTL_GetInternalPinML(SlicePinML);
        // filter out non-mp pins
        pins.SetFilter(WFCompilerManager::Instance()->GetHWType());
        for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int pgid = (*pinItr).GetPgid();
            if (IsValidPin(pgid)) {
                int slotId = (*pinItr).GetBoardSlot();
                int channel = (*pinItr).GetBoardChannel();
                int portIdx = channel / MAX_CHANNELS_PER_PORT;
                if (perSlotPortPins.size() <= slotId)
                    perSlotPortPins.resize(slotId + 1, std::vector<std::set<int> > ());
                if (perSlotPortPins[slotId].size() <= portIdx)
                    perSlotPortPins[slotId].resize(portIdx + 1, std::set<int>());
                // add pin
                perSlotPortPins[slotId][portIdx].insert(pgid);
            } // valid pin
        } // pinIter
    } // SlicePinML

    // ensure that all pins within a slice has the same waveform/waveformslot/expressions
    for (int slotIdx = 0; slotIdx < perSlotPortPins.size(); ++slotIdx) {
        if (!perSlotPortPins[slotIdx].empty()) {
            for (int portIdx = 0; portIdx < perSlotPortPins[slotIdx].size(); ++portIdx) {
                std::set<int> &port_pins(perSlotPortPins[slotIdx][portIdx]);
                if (!port_pins.empty()) { // multiple pins found
                    int first_pin(0);
                    UTLPinModeInfoSupport pinInfo;
                    std::set<std::pair<int, int> > firstPinConfig, currPinConfig;
                    // check all pins for consistency (lowspeed + wfcell definitions)
                    for (std::set<int>::iterator pItr = port_pins.begin(); pItr != port_pins.end(); ++pItr) {
                        // cache lowspeed settings + waveform usages of the first pin
                        if (pItr == port_pins.begin()) { // first pin
                            pinInfo = wfc_support.GetPinModeInfo(*pItr);
                            int num_ccells = wfc_support.GetNumCCells(*pItr);
                            for (int cIdx = 0; cIdx < num_ccells; ++cIdx) {
                                UTLCCellSupport ccell = wfc_support.GetCompositeCell(*pItr, cIdx);
                                if (ccell.Valid()) {
                                    // pins must have the same number of wftrefs
                                    // cells that have the same wfcgroupID & aliasgroupID must match (same formats/expressions)
                                    firstPinConfig.insert(std::pair<int, int>(ccell.GetWFCGroupIndex(), ccell.GetAliasGroupId()));
                                } // valid cell
                            } // all cells
                            first_pin = *pItr;
                            continue; // move to next pin
                        }
                        else {
                            // first check if lowspeeds are the same
                            UTLPinModeInfoSupport currPinInfo = wfc_support.GetPinModeInfo(*pItr);
//                             if (currPinInfo != pinInfo) { // not the same - error - HELP
//                                 std::ostringstream errStr;
//                                 errStr << "PatternSetup '" << wfc_support.GetParentName() << "' pin '" << UTL_GetPinName(*pItr) << "' contains different PinMode definitions ";
//                                 errStr << "than other pins '" << UTL_GetPinName(first_pin) << "' in the same port.  All pins within a port of MP instrument must contain the same PinMode settings.";
//                                 UTLBaseWrapper::DisplayError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
//                                 status = false;
//                             }
                            // second check for waveform definitions
                            int num_ccells = wfc_support.GetNumCCells(*pItr);
                            for (int cIdx = 0; cIdx < num_ccells; ++cIdx) {
                                UTLCCellSupport ccell = wfc_support.GetCompositeCell(*pItr, cIdx);
                                if (ccell.Valid()) {
                                    // pins must have the same number of wftrefs
                                    // cells that have the same wfcgroupID & aliasgroupID must match (same formats/expressions)
                                    currPinConfig.insert(std::pair<int, int>(ccell.GetWFCGroupIndex(), ccell.GetAliasGroupId()));
                                } // valid cell
                            } // all cells
                            // check if pin usages are the same
                            if (firstPinConfig != currPinConfig) { // not the same - error - HELP
                                std::ostringstream errStr;
                                errStr << "PatternSetup '" << wfc_support.GetParentName() << "' pin '" << UTL_GetPinName(*pItr) << "' contains different waveform definitions ";
                                errStr << "than other pins in the same port.  All pins within a port of a " << GetInstrumentName(WFCompilerManager::Instance()->GetHWType()) << " instrument must contain the same waveform definitions.";
                                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                                status = false;
                            }
                            // clear
                            currPinConfig.clear();
                        } // error check
                    } // port pins
                } // port pins found
            } // all ports
        } // slot pins found
    } // all slots

    // get RA (created per namespace)
    NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID(), true);
    if (RA == NULL) return false;
    // get Slice RA
    NSResourceAllocatorSlice *RAS = RA->GetSlice(Slice);
    if (RAS == NULL) return false;
    int num_groups = WFCGroups.size();
    // submit pattern data to RA
    for (int pinIdx = 0; pinIdx < SlicePins.size(); ++pinIdx) {
        if (IsValidPin(pinIdx)) {
            // loop through all cells
            int num_ccells = wfc_support.GetNumCCells(pinIdx);
            for (int cIdx = 0; cIdx < num_ccells; ++cIdx) {
                UTLCCellSupport ccell = wfc_support.GetCompositeCell(pinIdx, cIdx);
                const UTLCCellSupport::UCellAliasInfoStruct &cellInfo = ccell.GetAliasInfo();
                unsigned int gcellId = ccell.GetGCell().GetID();
                if (ccell.Valid()) {
                    // RA submission ?
                    RAS->SetPatternData(pinIdx, gcellId, GetPatternData(cellInfo)); 
               } // valid cell
            } // all cells
        } // valid pins
    } // pinIdx


    // no crossed segments - get dir ids by slice
    std::set<unsigned int> dirIds;
    wfc_support.GetDirIdsBySlice(Slice, dirIds);
    // obtain existing DirIds from ResourceAllocator
    std::set<unsigned int> unusedDirIds;
    RAS->GetDirIds (wfc_support.GetID(), unusedDirIds);
    // submit direction ids to RA
    for (std::set<unsigned int>::iterator dIter = dirIds.begin(); dIter != dirIds.end(); ++dIter) {
        RAS->Submit(wfc_support.GetID(), *dIter);
        auto it1 = unusedDirIds.find(*dIter);
        if (it1 != unusedDirIds.end())
            unusedDirIds.erase(it1);
    }
    // unsubmit the unused direction ids from the RA
    for (std::set<unsigned int>::iterator dIter = unusedDirIds.begin(); dIter != unusedDirIds.end(); ++dIter)
        RAS->Unsubmit(wfc_support.GetID(), *dIter);


    // now build pin direction info.
    PinDirectionData.resize(SlicePins.size());
    for (std::set<unsigned int>::iterator dIter = dirIds.begin(); dIter != dirIds.end(); ++dIter) {
        UTLDirIdSupport DirId(*dIter);
        for (int pinIdx = 0; pinIdx < SlicePins.size(); ++pinIdx) {
            if (IsValidPin(pinIdx)) {
                PinDirectionData[pinIdx].resize(MP_Direction_Bidirect);
                int direction = DirId.GetDirection(pinIdx);
                switch (direction) {
                case UTLCCellSupport::AM_DIR_INPUT:
                    PinDirectionData[pinIdx][MP_Direction_Input].insert(*dIter);
                    break;
                case UTLCCellSupport::AM_DIR_OUTPUT:
                    PinDirectionData[pinIdx][MP_Direction_Output].insert(*dIter);
                    break;
                case UTLCCellSupport::AM_DIR_MASK:
                    PinDirectionData[pinIdx][MP_Direction_Mask].insert(*dIter);
                    break;
                default:
                    break;
                }
            } // valid pin
        } // pins
    } // dirids

    return status;
}

bool WFCompilerSlice::
LoadLowSpeed(UTLWFCompilerSupport &wfc_support)
{
    bool status(true);
    // program pin channel data rate
    if (SlicePinML.Valid()) {
        utl_IPinML iPins = UTL_GetInternalPinML(SlicePinML);
        // Only look at MP pins.
        iPins.SetFilter(WFCompilerManager::Instance()->GetHWType());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            // release
            reg.write(PHX_MP1::SEG1::PAT::DUT_PIN_MODE, 0x0); // 1:1 (default DDR mode)
        } // segItr    
    }
    // return
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::ResolvePeriods will obtain periods information from the
// PatternSetup, resolve them, getting ready for MCL generation.
// ---------------------------------------------------------------------------
bool WFCompilerSlice::
ResolvePeriods() 
{
    bool status(true);
    std::map<unsigned int, WFCGroupData *>::iterator it1;
    for (it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1)
        if (it1 -> second -> ValidatePeriod() == false)
            status = false;

    if (status && (WFCGroups.size() > 0)) {
	// Verify all periods are the same composition
	it1 = WFCGroups.begin();
        const UTL::Expression &ref = it1 -> second -> GetUserExpression();
        WFCGroupData *ref_data = it1 -> second;
        for (++it1; it1 != WFCGroups.end(); ++it1) {
            if (ref.SameComposition(it1 -> second  -> GetUserExpression()) == false) {
                UTLWFCompilerSupport wfc_support = GetGenericWFCompiler();
                char buff[4096];
		// HELP - this is capability has been removed - only single WFTable definition is allowed
                sprintf(buff, "PatternSetup %s: All period %s Expressions for Domain %s must have the same composition.\nWFTRef %s, Expression: %s\ndoes not match\nWFTRef %s, Expression: %s", 
                    (const char *)wfc_support.GetParentName(), GetInstrumentName(WFCompilerManager::Instance()->GetHWType()), (const char *)wfc_support.GetDomainName(Slice),
                    (const char *)it1 -> second -> GetGroupName(), (const char *)it1 -> second -> GetUserExpression().GetInputString(),
                    (const char *)ref_data -> GetGroupName(), (const char *)ref.GetInputString());
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                status = false;
            }
        }
    }

    if (status) {
	// Build the DDS expression
        if (OverallPeriodExprId < 0)
            OverallPeriodExprId = UTLExpressionSupport::AllocateExpression();
        std::string str;
        int num = 0;
        for (it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1) {
            const UTL::Expression &user_expr = it1 -> second -> GetUserExpression();
            const char *name = UTLExpressionSupport::GetExpressionName(user_expr);
            if (name != NULL) {
                if (num > 0)
                    str += ",";
                str += name;
                num += 1; // inc.
            }
        }
        if (UTLExpressionSupport::ChangeExpression(OverallPeriodExprId, OverallPeriodCBHandle, str.c_str()) == false)
            status = false;
         
	UTL::Expression ref_ee = UTLExpressionSupport::GetExpression(OverallPeriodExprId);
	// Build the individual period expressions
        for (it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1)
            if ((it1 -> second != NULL) && (it1 -> second -> ResolvePeriod(ref_ee) == false))
                status = false;
    }
    return status;
}

bool WFCompilerSlice::
BuildPeriodMCL(std::string &expr_names)
{
    UTLWFCompilerSupport wfc_support = GetGenericWFCompiler();
    if (wfc_support.Valid() && (SlicePins.size() > 0)) {                // Some Slices may not have MP1 pins
        int mcl_handle = Parent.GetPeriodMCLHandle();
                // Build and get the Pins expression
        UTL::Expression pin_ee = UTLExpressionSupport::GetExpression(GetSlicePinExprId());
                // Get the Overall Period expression
        UTL::Expression ee = UTLExpressionSupport::GetExpression(OverallPeriodExprId);
                // Report the Overall Period expression to parent so it has a proper dependency for it's expression
        if (expr_names.size() > 0)
            expr_names += ",";
        expr_names += UTLExpressionSupport::GetExpressionName(ee);
                // Add Overall Period to MCL
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_mp_digital") -> GetDriverID();
        int hw_type = WFCompilerManager::Instance() -> GetHWType();
        wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, DDS_DATA_L, pin_ee, ee, 0);
                // Add individual Periods to MCL
        for (std::map<unsigned int, WFCGroupData *>::iterator it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1) {
            if (it1 -> second != NULL) {
                int local_expr_id =  it1 -> second -> GetLocalExprId();
                if (local_expr_id >= 0) {
                    Expression ee1 = UTLExpressionSupport::GetExpression(local_expr_id);
                    wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, REPDEC_RATE, pin_ee, ee1, 0);
                }
            }
        }
        return true;
    }
    return false;

}


bool WFCompilerSlice::
BuildMarkerMCL()
{
    bool status = true;
    UTLWFCompilerSupport wfc_support = GetGenericWFCompiler();
    if (wfc_support.Valid()) {
        int mcl_handle = GetMarkerMCLHandle();
        int hw_type = WFCompilerManager::Instance()->GetHWType();
        intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_mp_digital") -> GetDriverID();

	wfc_support.ResetMCL(mcl_handle);
	for (int ii = 0; ii < PortUsages.size(); ++ii) {
	    if (PortUsages[ii] != NULL) {
		if (PortUsages[ii]->IsMaster() == true) {

		    // Drive timing for data-pins
		    int pin = PortUsages[ii]->DataPinInfo.size() >= 1 ? PortUsages[ii]->DataPinInfo[0].Pin : -1;
		    UTL::Expression pin_ee = GetMCLMasterPinExpr(pin);
		    if (pin_ee.Valid()) {
			int expr_id = PortUsages[ii]->GetLocalExprId(DRV_DATA);
			if (expr_id >= 0) {
			    UTL::Expression timing_ee = UTLExpressionSupport::GetExpression(expr_id);
			    wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TX_T0_OFFSET_PE, pin_ee, timing_ee, 0);
			}
		    }

		    // Drive timing for clock-pins
		    pin = PortUsages[ii]->ClockPinInfo.size() >= 1 ? PortUsages[ii]->ClockPinInfo[0].Pin : -1;
		    pin_ee = GetMCLMasterPinExpr(pin);
		    if (pin_ee.Valid()) {
			int expr_id = PortUsages[ii]->GetLocalExprId(DRV_CLOCK);
			if (expr_id >= 0) {
			    UTL::Expression timing_ee = UTLExpressionSupport::GetExpression(expr_id);
			    wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TX_T0_OFFSET_PE, pin_ee, timing_ee, 0);
			}
		    }

		    // Compare timing for the data-pins
		    pin = PortUsages[ii]->DataPinInfo.size() >= 1 ? PortUsages[ii]->DataPinInfo[0].Pin : -1;
		    pin_ee = GetMCLMasterPinExpr(pin);
		    if (pin_ee.Valid()) {
			int expr_id = PortUsages[ii]->GetLocalExprId(CMP_DATA_CLOCK);
			if (expr_id >= 0) {
			    UTL::Expression timing_ee = UTLExpressionSupport::GetExpression(expr_id);
			    wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, RX_T0_OFFSET_PE, pin_ee, timing_ee, 0);
			}
		    }

		    // Compare timing for the clock-pins
		    // NOTE: This block and the the block above (for "data-pins") ends up writing to the same
		    //       register in hw. Hence the MCL entry is redudent. The cause for this short coming
		    //       is due to the fact that the data-pin of a port and the clock-pin of the port will 
		    //       never be part of the same master pin grouping. Hence they are entered seperately
		    //       (if omitted the searches will not work when filtered down to only a clock (or only
		    //       a data) pin.
		    pin = PortUsages[ii]->ClockPinInfo.size() >= 1 ? PortUsages[ii]->ClockPinInfo[0].Pin : -1;
		    pin_ee = GetMCLMasterPinExpr(pin);
		    if (pin_ee.Valid()) {
			int expr_id = PortUsages[ii]->GetLocalExprId(CMP_DATA_CLOCK);
			if (expr_id >= 0) {
			    UTL::Expression timing_ee = UTLExpressionSupport::GetExpression(expr_id);
			    wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, RX_T0_OFFSET_PE, pin_ee, timing_ee, 0);
			}
		    }

		    // Compare phase for the clock-pins (the compare phase for the data-pins is initialized off)
		    pin = PortUsages[ii]->ClockPinInfo.size() >= 1 ? PortUsages[ii]->ClockPinInfo[0].Pin : -1;
		    if (pin != -1) {
			pin_ee = GetMCLMasterPinExpr(pin);
			if (pin_ee.Valid()) {
			    int expr_id = PortUsages[ii]->GetLocalExprId(CMP_PHASE);
			    if (expr_id >= 0) {
				UTL::Expression timing_ee = UTLExpressionSupport::GetExpression(expr_id);
				wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, PE_CH_CMP_PATH_CTL, pin_ee, timing_ee, 0);
			    }
			}
		    }
		}
	    }
	}
    }
    return status;
}


int WFCompilerSlice::
GetMarkerMCLHandle()
{
    if (MarkerMCLHandle < 0) {
        UTLWFCompilerSupport wfc_support = GetGenericWFCompiler();
        if (wfc_support.Valid()) {
            MarkerMCLHandle = wfc_support.AllocateMclHandle();
        }
    }
    return MarkerMCLHandle;
}


bool WFCompilerSlice::
ResyncAliasGroups()
{
    bool status = true;
    int ii = 0, pin = 0;

    for (int pin = 0; pin < AliasGroups.size(); pin++) {
        for (ii = 0; ii < AliasGroups[pin].size(); ++ii) {
            if (AliasGroups[pin][ii] != NULL) {
                delete AliasGroups[pin][ii];
                AliasGroups[pin][ii] = NULL;
            }
        }
        AliasGroups[pin].clear();
    }
    AliasGroups.clear();

    UTLWFCompilerSupport wfc_support = GetGenericWFCompiler();
    if (wfc_support.Valid()) {
        // Resync AliasGroups array
        // Build up a new array
        int num_pins = SlicePins.size();
        AliasGroups.resize (num_pins);
        for (int pin = 0; pin < num_pins; ++pin) {
            if (IsValidPin(pin)) {
                int ncells = wfc_support.GetNumCCells(pin);
                for (ii = 0; ii < ncells; ii++) {
                    UTLCCellSupport ccell = wfc_support.GetCompositeCell(pin, ii);
                    if (ccell.Valid()) {
                        UTLWFCGroupSupport wfc_group = wfc_support.GetGroup(Slice, ccell.GetWFCGroupIndex());
                        if (wfc_group.Valid()) {
                            UTLWFTNameSupport wft_name = wfc_group.GetWFTName();
                            if (wft_name.Valid()) {
                                int wft_name_id = wft_name.GetID();
                                if (wft_name_id >= 0) {
                                    if (wft_name_id >= AliasGroups[pin].size())
                                        AliasGroups[pin].resize(wft_name_id + 1, NULL);
                                    if (AliasGroups[pin][wft_name_id] == NULL)
                                        AliasGroups[pin][wft_name_id] = new AliasGroup(wft_name_id, pin, *this);
                                    AliasGroups[pin][wft_name_id] -> AddCompositeCell(ccell.GetID());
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

bool WFCompilerSlice::
ResolveAliasGroups()
{

    bool status = true;
    int num_pins = SlicePins.size();
    for (int pin = 0; pin < num_pins; ++pin) {
        if (IsValidPin(pin)) {
            for (int ii = 0; ii < AliasGroups[pin].size(); ++ii) {
                if (AliasGroups[pin][ii] != NULL) {
                    if (AliasGroups[pin][ii] -> Resolve() == false) {
                        status = false;
                    }
                }
            }

            // Validate the timing restrictions across all the waveform rows. The 
            // AliasGroup::Resolve method already validated the timing restrictions
            // within a waveform row.
            AliasGroup *ref_alias_group = NULL;
            for (int ii = 0; ii < AliasGroups[pin].size(); ++ii) {
                if (AliasGroups[pin][ii] != NULL) {
                    if (ref_alias_group == NULL) {
                        ref_alias_group = AliasGroups[pin][ii];
                    }
                    else {
                        if (AliasGroups[pin][ii] -> CompatibleTiming(ref_alias_group) == false) {
                            status = false;
                        }
                    }
                }
            }
        }
    }
    return status;
}


bool WFCompilerSlice::
ResolvePorts()
{
    bool status = true;

    for (int ii = 0; ii < PortUsages.size(); ++ii)
        if (PortUsages[ii] != NULL)
            delete PortUsages[ii];
    PortUsages.clear();

    for (int pin = 0; pin < AliasGroups.size(); ++pin) {
        if (IsValidPin(pin)) {
            const LowSpeedAttr *pin_attr = Parent.GetPinLSAttr(pin);
            MP_PinFunction pin_function = (pin_attr != NULL) ? pin_attr->GetPinModeFunction() : MP_PF_UNDEF;
            for (SiteIter site_iter = LoadedSites.Begin(); !site_iter.End(); ++site_iter) {
                const utl_PinSRec &pin_rec = UTL_GetPinRecFromPgid(pin, *site_iter);
                int index = pin_rec.GetBoardSlot() * MP_NUM_PORTS_PER_BRD;
                index += (int)(pin_rec.GetBoardChannel() / MP_NUM_CH_PER_PORT);
                if (index >= 0) {
                    if (index >= PortUsages.size())
                        PortUsages.resize(index+1);
                    if (PortUsages[index] == NULL)
                        PortUsages[index] = new PortUsage(*this);

                    for (int ii = 0; ii < AliasGroups[pin].size(); ++ii) {
                        const AliasGroup *alias_group = AliasGroups[pin][ii];
                        if (alias_group != NULL) {
                            MP_UsageInfo usage;
                            usage.Pin = pin;
                            usage.Site = *site_iter;
                            usage.AliasGroupIndex = ii;
                            status &= PortUsages[index]->AddUsage(pin_function, alias_group, usage);
                        }
                    }
                }
            }
        }
    }
    return status;
}


bool WFCompilerSlice::
ResolveMarkers()
{
    bool status = true;
    for (int ii = 0; ii < PortUsages.size(); ++ii) {
        if (PortUsages[ii] != NULL) {
            if (PortUsages[ii]->IsMaster() == true) {

                // task 1:4 process the data-pin drive timing expression
                std::string str;
                if ((PortUsages[ii]->DataPortExprs[DRV] != UTL_VOID) && 
                    (PortUsages[ii]->DataPortExprs[IOE] == UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->DataPortExprs[DRV]);
                    if (ee_name != NULL) {
                        str += ee_name;
                        str += ",";
                        str += ee_name;
                    }
                }
                if ((PortUsages[ii]->DataPortExprs[DRV] == UTL_VOID) && 
                    (PortUsages[ii]->DataPortExprs[IOE] != UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->DataPortExprs[IOE]);
                    if (ee_name != NULL) {
                        str += ee_name;
                        str += ",";
                        str += ee_name;
                    }
                }
                if ((PortUsages[ii]->DataPortExprs[DRV] != UTL_VOID) && 
                    (PortUsages[ii]->DataPortExprs[IOE] != UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->DataPortExprs[DRV]);
                    if (ee_name != NULL) {
                        str += ee_name;
                    }
                    ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->DataPortExprs[IOE]);
                    if (ee_name != NULL) {
                        str += ",";
                        str += ee_name;
                    }
                }
                if (str.size() > 0) {
                    int expr_id = PortUsages[ii]->GetLocalExprId(DRV_DATA, true);
                    if (UTLExpressionSupport::ChangeExpression(expr_id, DriveTimingCBHandle, str.c_str()) == false)
                        status = false;
                }

                // task 2:4 process the clock-pin drive timing expression
                str.clear();
                if ((PortUsages[ii]->ClockPortExprs[DRV] != UTL_VOID) && 
                    (PortUsages[ii]->ClockPortExprs[IOE] == UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->ClockPortExprs[DRV]);
                    if (ee_name != NULL) {
                        str += ee_name;
                        str += ",";
                        str += ee_name;
                    }
                }
                if ((PortUsages[ii]->ClockPortExprs[DRV] == UTL_VOID) && 
                    (PortUsages[ii]->ClockPortExprs[IOE] != UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->ClockPortExprs[IOE]);
                    if (ee_name != NULL) {
                        str += ee_name;
                        str += ",";
                        str += ee_name;
                    }
                }
                if ((PortUsages[ii]->ClockPortExprs[DRV] != UTL_VOID) && 
                    (PortUsages[ii]->ClockPortExprs[IOE] != UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->ClockPortExprs[DRV]);
                    if (ee_name != NULL) {
                        str += ee_name;
                    }
                    ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->ClockPortExprs[IOE]);
                    if (ee_name != NULL) {
                        str += ",";
                        str += ee_name;
                    }
                }
                if (str.size() > 0) {
                    int expr_id = PortUsages[ii]->GetLocalExprId(DRV_CLOCK, true);
                    if (UTLExpressionSupport::ChangeExpression(expr_id, DriveTimingCBHandle, str.c_str()) == false)
                        status = false;
                }

                // task 3:4 process the data/clock-pin compare timing expression
                str.clear();
                if ((PortUsages[ii]->DataPortExprs[CMP] != UTL_VOID) && 
                    (PortUsages[ii]->ClockPortExprs[CMP] == UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->DataPortExprs[CMP]);
                    if (ee_name != NULL) {
                        str = ee_name;
                        str += ",";
                        str += ee_name;
                    }
                }
                if ((PortUsages[ii]->DataPortExprs[CMP] == UTL_VOID) && 
                    (PortUsages[ii]->ClockPortExprs[CMP] != UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->ClockPortExprs[CMP]);
                    if (ee_name != NULL) {
                        str = ee_name;
                        str += ",";
                        str += ee_name;
                    }
                }
                if ((PortUsages[ii]->DataPortExprs[CMP] != UTL_VOID) && 
                    (PortUsages[ii]->ClockPortExprs[CMP] != UTL_VOID)) {
                    const char *ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->DataPortExprs[CMP]);
                    if (ee_name != NULL) {
                        str = ee_name;
                    }
                    ee_name = UTLExpressionSupport::GetExpressionName(PortUsages[ii]->ClockPortExprs[CMP]);
                    if (ee_name != NULL) {
                        str += ",";
                        str += ee_name;
                    }
                }
                if (str.size() > 0) {
                    int expr_id = PortUsages[ii]->GetLocalExprId(CMP_DATA_CLOCK, true);
                    if (UTLExpressionSupport::ChangeExpression(expr_id, CompareTimingCBHandle, str.c_str()) == false)
                        status = false;

                    // task 4:4 process the data/clock-pin compare timing phase relationship with reference to the period

                    std::map<unsigned int, WFCGroupData *>::iterator it1;
                    for (it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1) {
                        if (it1->second != NULL) {
			    UTLWFCGroupSupport wfc_group (it1->second->GetWFCGroupId());
			    if (wfc_group.Valid()) {
				UTLWFTNameSupport wft_name = wfc_group.GetWFTName();
				if (wft_name.Valid()) {
				    int wft_name_id = wft_name.GetID();
				    if (wft_name_id == PortUsages[ii]->GetWFTNameId()) {
					const UTL::Expression &per_ee = it1->second->GetUserExpression();
					if (per_ee.Valid()) {
					    const char *ee_name = UTLExpressionSupport::GetExpressionName(per_ee);
					    if (ee_name != NULL) {
						std::string period_str;
						period_str = ee_name;
						period_str += ",";
						period_str += str;

						expr_id = PortUsages[ii]->GetLocalExprId(CMP_PHASE, true);
						if (UTLExpressionSupport::ChangeExpression(expr_id, ComparePhaseCBHandle, period_str.c_str()) == false)
						    status = false;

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
        }
    }
    return status;
}


bool WFCompilerSlice::
ResolveHighSpeed () {

    bool status = ResolvePeriods();

    if (status == true)
        ResyncAliasGroups();

    if (status == true) 
        status = ResolveAliasGroups();

    if (status == true) 
        status = CalcMasterPins();

    if (status == true) 
        status = ResolvePorts();

    if (status == true) 
        status = CalcMCLMasterPins();

    if (status == true) 
        status = ResolveMarkers();

    return status;
}

bool WFCompilerSlice::
Execute(UTLWFCompilerSupport &wfc_support)
{
    bool status = true;

    // TODO - Any WFC Slice specific setups???

    // return
    return status;
}

static void mp_SortAliases(std::string &str)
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

#define FIELD_WIDTH_ALIASES 24
#define FIELD_WIDTH_WFTREF 16
#define FIELD_WIDTH_WFTROW 20
#define FIELD_WIDTH_GENERIC 16
struct AliasTimingInfoStruct {
    std::string Aliases;
    std::string Wftref;
    std::string Wftrow;
    std::string PeriodVal;
    std::string DriveVal;
    std::string CompareVal;
};

bool WFCompilerSlice::
ResourceReport(UTLWFCompilerSupport &wfc_support, int pgid)
{
    bool status = true;
    ostringstream detailStr;

    detailStr << std::endl;
    detailStr << left;            // Left justify
    detailStr << setw(2) << " ";  // add spaces
    detailStr << GetInstrumentName(WFCompilerManager::Instance()->GetHWType(), true) << " Digital Timing Report";
    detailStr << std::endl;
    detailStr << left;            // Left justify
    detailStr << setw(2) << " ";  // add spaces
    if (MP::RsrcAllocManager::GetOperationMode() == MP::Mode1066Mbit)
        detailStr << "1066 Mbit (4 port) mode" << std::endl << std::endl;
    else
        detailStr << "800 Mbit (7 port) mode" << std::endl << std::endl;

    UTL::PinML Pins = wfc_support.GetPins(Slice);
    if (pgid >= 0)
        Pins = UTL_GetPinMLFromPgid(pgid);
    utl_IPinML iPinML = UTL_GetInternalPinML(Pins);

    // Get the Master pins used by this PinML
    std::set<int> myMasterPins;
    for (int pin = 0; pin < MasterPins.size(); pin++) {
        if (IsValidPin(pin)) {
            UTL::PinM Pin = UTL_GetPinMFromPgid(pin);
            if (Pins >= Pin)
                myMasterPins.insert(MasterPins[pin]);
        }
    }
    if (myMasterPins.size() > 0) {
        for (std::set<int>::iterator it1 = myMasterPins.begin(); it1 != myMasterPins.end(); ++it1) {
            // For each of the Master Pins used, collect the pins in this PinML
            //   that are tied to the Master Pin.
            int masterPin = *it1;
            std::set<int> pins;
            for (utl_IPinMLIter pinItr = iPinML.Begin(NO_SITES); !pinItr.End(); ++pinItr) {
                // get pin pindex
                int pinIdx = (*pinItr).GetPgid();
                if ((pinIdx >= 0) && (pinIdx < MasterPins.size()) && (MasterPins[pinIdx] == masterPin)) {
                    pins.insert(pinIdx);
                }
            }

            // Print the pins
            detailStr << left;
            detailStr << setw(4) << " "; // add spaces
            if (pins.size() > 1)
                detailStr << "Pins: ";
            else
                detailStr << "Pin:  ";
            std::set<int>::iterator it2;
            int pinCount = 0;
            for (it2 = pins.begin(); it2 != pins.end(); ++it2) {
                UTL::PinM Pin2 = UTL_GetPinMFromPgid(*it2);
                if (Pin2.Valid()) {
                    if (pinCount % 12) {
                        detailStr << ", ";
                    }
                    detailStr << (const char *)Pin2.GetName();
                    pinCount++;
                    if ((pinCount > 0) && !(pinCount % 12)) {
                        // add spaces on subsequent lines (12 names per line)
                        detailStr << ",";
                        detailStr << std::endl << setw(10) << " ";
                    }
                }
            }
            detailStr << std::endl << std::endl;

            // Print the Modes for the Master Pin.  Only the Master Pin is resolved.
            const UTLPinModeInfoSupport &pinInfo = wfc_support.GetPinModeInfo(masterPin);
            UTL::PINMODE_DRIVE pDrive = pinInfo.GetDriveMode();
            UTL::PINMODE_COMPARE pCompare = pinInfo.GetCompareMode();
            UTL::PINMODE_DIFF pDiff = pinInfo.GetDiffMode();
            UTL::PINMODE_LOAD pLoad = pinInfo.GetLoadMode();
            detailStr << setw(4) << " "; // add spaces
            detailStr << "Modes: ";
            detailStr << "Drive ";
            detailStr << pinInfo.GetPinModeDriveName(pDrive);
            detailStr << ", Compare ";
            detailStr << pinInfo.GetPinModeCompareName(pCompare);
            detailStr << ", Load ";
            detailStr << pinInfo.GetPinModeLoadName(pLoad);
            detailStr << ", Differential ";
            detailStr << pinInfo.GetPinModeDiffName(pDiff);
            int clkSrcPin = Parent.GetClockPin(masterPin);
            if (clkSrcPin != -1) {
                detailStr << ", Source Synchronous Clock Pin ";
                detailStr << "\"" << UTL_GetPinName(clkSrcPin) << "\"";
            }
            detailStr << std::endl << std::endl;

            // Gather all the information needed to display the Timing Information and
            //   determine the max field width needed to display the strings.  We only
            //   do this for the Master Pin since it's the only one that's resolved.
            int AliasCharacters_Max_Width = FIELD_WIDTH_ALIASES;
            int WFTRef_Max_Width = FIELD_WIDTH_WFTREF;
            int WaveformTableRow_Max_Width = FIELD_WIDTH_WFTROW;
            int Generic_Max_Width = FIELD_WIDTH_GENERIC;

            // Set up a container to store the timing information in so that we only need to
            //   go thru this loop once.
            int numAliasTimingInfo = 0;
            std::vector<AliasTimingInfoStruct> AliasTimingInfoArray;

            int numAliasGroups = AliasGroups[masterPin].size();
            for (int ii = 0; ii < numAliasGroups; ++ii) {
                AliasGroup *AG = AliasGroups[masterPin][ii];
                if (AG != NULL) {
                    const std::set<unsigned int> &ccells = AG -> GetCompositeCells();
                    if (ccells.size() > 0) {
                        // Grab a new Timing Information Struct
                        numAliasTimingInfo++;
                        AliasTimingInfoArray.resize (numAliasTimingInfo);
                        AliasTimingInfoStruct &agTiming = AliasTimingInfoArray[numAliasTimingInfo - 1];
                        // Make sure it's initialized
                        agTiming.Aliases = "";
                        agTiming.Wftref = "";
                        agTiming.Wftrow = "";
                        agTiming.PeriodVal = "";
                        agTiming.DriveVal = "";
                        agTiming.CompareVal = "";

                        std::string aliasesStr, wftrowStr, wftrefStr, pervalStr, drvalStr, cmpvalStr;
                        std::set<unsigned int>::const_iterator it2;
                        for (it2 = ccells.begin(); it2 != ccells.end(); ++it2) {
                            UTLCCellSupport ccell(*it2);
                            if (ccell.Valid()) {
                                if (aliasesStr.size() > 0)
                                    aliasesStr += ",";
                                else {
                                    // Collect WFTRef, WFTableRow, and Period value
                                    wftrowStr = ccell.GetWFCellName();
                                    int wfcgroupindex = ccell.GetWFCGroupIndex();
                                    if ((wfcgroupindex >= 0) && (wfcgroupindex < wfc_support.GetNumGroups(Slice))) {
                                        UTLWFCGroupSupport wfcg = wfc_support.GetGroup(Slice, wfcgroupindex);
                                        if (wfcg.Valid()) {
                                            wftrefStr = wfcg.GetName();
                                            UTL::Expression per_ee = wfcg.GetPeriod(UTLWFCGroupSupport::VECTOR, 0);
                                            if (per_ee.Valid())
                                                pervalStr = per_ee.GetDisplayString();
                                        }
                                    }
                                }
                                aliasesStr += ccell.GetAlias();
                            }
                        }
                        mp_SortAliases(aliasesStr);
                        int inputDirSize  = PinDirectionData[masterPin][MP_Direction_Input].size();
                        int outputDirSize = PinDirectionData[masterPin][MP_Direction_Output].size();
                        int maskDirSize   = PinDirectionData[masterPin][MP_Direction_Mask].size();
                        if (inputDirSize > 0) {
                            UTL::Expression input_ee = AG->GetExpression(DRV);
                            if (input_ee.Valid())
                                drvalStr = input_ee.GetDisplayString();
                        }
                        if ((outputDirSize > 0) || (maskDirSize > 0)) {
                            UTL::Expression output_ee = AG->GetExpression(CMP);
                            if (output_ee.Valid())
                                cmpvalStr = output_ee.GetDisplayString();
                        }

                        // Store the information to print out later.
                        agTiming.Aliases = aliasesStr;
                        agTiming.Wftref = wftrefStr;
                        agTiming.Wftrow = wftrowStr;
                        agTiming.PeriodVal = pervalStr;
                        agTiming.DriveVal = drvalStr;
                        agTiming.CompareVal = cmpvalStr;

                        // Determine the max field width
                        int iLen;
                        if ((iLen = strlen(aliasesStr.c_str())) > AliasCharacters_Max_Width)
                            AliasCharacters_Max_Width = iLen;
                        if ((iLen = strlen(wftrefStr.c_str())) > WFTRef_Max_Width)
                            WFTRef_Max_Width = iLen;
                        if ((iLen = strlen(wftrowStr.c_str())) > WaveformTableRow_Max_Width)
                            WaveformTableRow_Max_Width = iLen;
                    }
                }
            }

            // Print Timing details for the Master Pin.  Only the Master Pin is resolved.
            detailStr << left;
            detailStr << setw(8) << " "; // add spaces

            detailStr << setw(AliasCharacters_Max_Width) << "Alias Characters";
            detailStr << setw(2) << " ";

            detailStr << setw(WFTRef_Max_Width) << "WFTRef";
            detailStr << setw(2) << " ";

            detailStr << setw(WaveformTableRow_Max_Width) << "WaveformTable Row";
            detailStr << setw(2) << " ";

            detailStr << setw(Generic_Max_Width) << "Period Value";
            detailStr << setw(2) << " ";

            detailStr << setw(Generic_Max_Width) << "Drive";
            detailStr << setw(2) << " ";

            detailStr << setw(Generic_Max_Width) << "Compare";
            detailStr << setw(2) << " ";
            detailStr << std::endl;

            detailStr << left;
            detailStr << setw(8) << " "; // add spaces

            detailStr << setfill('-') << setw(AliasCharacters_Max_Width) << "-";
            detailStr << setfill(' ') << setw(2) << " ";

            detailStr << setfill('-') << setw(WFTRef_Max_Width) << "-";
            detailStr << setfill(' ') << setw(2) << " ";

            detailStr << setfill('-') << setw(WaveformTableRow_Max_Width) << "-";
            detailStr << setfill(' ') << setw(2) << " ";

            detailStr << setfill('-') << setw(Generic_Max_Width) << "-";
            detailStr << setfill(' ') << setw(2) << " ";

            detailStr << setfill('-') << setw(Generic_Max_Width) << "-";
            detailStr << setfill(' ') << setw(2) << " ";

            detailStr << setfill('-') << setw(Generic_Max_Width) << "-";
            detailStr << setfill(' ') << setw(2) << " ";
            detailStr << std::endl;

            int infoCount = AliasTimingInfoArray.size();
            for (int ii = 0; ii < infoCount; ++ii) {
                AliasTimingInfoStruct &agTiming = AliasTimingInfoArray[ii];
                detailStr << left;
                detailStr << setw(8) << " "; // add spaces

                detailStr << setw(AliasCharacters_Max_Width) << agTiming.Aliases;
                detailStr << setw(2) << " ";

                detailStr << setw(WFTRef_Max_Width) << agTiming.Wftref;
                detailStr << setw(2) << " ";

                detailStr << setw(WaveformTableRow_Max_Width) << agTiming.Wftrow;
                detailStr << setw(2) << " ";

                detailStr << setw(Generic_Max_Width) << agTiming.PeriodVal;
                detailStr << setw(2) << " ";

                detailStr << setw(Generic_Max_Width) << agTiming.DriveVal;
                detailStr << setw(2) << " ";

                detailStr << setw(Generic_Max_Width) << agTiming.CompareVal;
                detailStr << setw(2) << " ";
                detailStr << std::endl;
            }
            detailStr << std::endl;
        } // for each pin
    } // myMasterPins > 0
    // Send out the details.
    fprintf (stdout, (detailStr.str()).c_str());

    // return
    return status;
}

bool WFCompilerSlice::
TimingValidate(UTLWFCompilerSupport &wfc_support)
{
    bool status = true;
    fprintf(stdout, "\n  %s Timing Validate\n", GetInstrumentName(WFCompilerManager::Instance()->GetHWType(), true));
    fprintf(stdout, "  Not tested.  All timing validation checks are performed at PatternSetup resolve time.\n");
    // return
    return status;
}

bool WFCompilerSlice::
DebugDump(UTLWFCompilerSupport &wfc_support, FILE *fout, int indent) const
{
    bool status = true;

    fprintf(fout, "%sBegin for %s::WFCompilerSlice dump ParentId %d, DomainId %d, DataRatio %d.\n", GetIndent(indent),
            GetInstrumentName(WFCompilerManager::Instance()->GetHWType(), true), wfc_support.GetID(), Slice.GetDomainId(), Slice.GetDataRatio());

    int ii = 0;
    fprintf(fout, "%s      Pin Name        pgid       Master Pin       pgid     MCL Master Pin      pgid \n", GetIndent(indent+1));
    fprintf(fout, "%s-------------------- ------ -------------------- ------ -------------------- ------\n", GetIndent(indent+1));
    for (ii = 0; ii < SlicePins.size(); ++ii) {
        if (IsValidPin(ii)) {
            fprintf(fout, "%s%20s %6d %20s %6d %20s %6d\n", GetIndent(indent+1),
		    UTL_GetPinName(ii),
		    ii,
		    ii < MasterPins.size() ? UTL_GetPinName(MasterPins[ii]) : "NULL",
		    ii < MasterPins.size() ? MasterPins[ii] : -1,
		    ii < MCLMasterPins.size() ? UTL_GetPinName(MCLMasterPins[ii]) : "NULL",
		    ii < MCLMasterPins.size() ? MCLMasterPins[ii] : -1);
        }
    }
    
    fprintf (fout, "\n%sHighSpeed Attributes:\n", GetIndent(indent));
    for (int pin = 0; pin < AliasGroups.size(); ++pin) {
        if (IsValidPin(pin)) {
            PinM PMPin = UTL_GetPinMFromPgid(pin);
            fprintf (fout, "\n%sAliasGroup dump for pin: %d (%s)\n", GetIndent(indent+1), pin, (const char *)PMPin.GetName());
            for (int ii = 0; ii < AliasGroups[pin].size(); ++ii) {
                AliasGroup *alias_group = AliasGroups[pin][ii];
                if (alias_group != NULL) {
                    alias_group->DebugDump (fout, indent+2);
                }
            }
        }
    }

    fprintf (fout, "\n%sPort Usages:\n", GetIndent(indent));
    for (int ii = 0; ii < PortUsages.size(); ++ii) {
	if (PortUsages[ii] != NULL) {
	    int board = (int)( ii / MP_NUM_PORTS_PER_BRD);
	    int port = ii - (board * MP_NUM_PORTS_PER_BRD);
	    fprintf (fout, "\n%sPort[%d:%zd] (slot: %d, port: %d):\n", GetIndent(indent), ii, PortUsages.size(), board, port);
	    PortUsages[ii]->DebugDump (fout, indent+1);
	}
    }

    // Dump slice RA
    NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID());
    if (RA != NULL)
	RA->DebugDump(fout, indent);

    // period info:
    const UTL::Expression expr = GetOverallPeriodExpr();
    if (expr.Valid()) {
	FloatM val = expr.GetFloatValue();
	if (val.Valid()) {
	    double per_val = (double)(val[*(ActiveSites.Begin())]);
	    fprintf (fout, "\n%sPeriod value: %fns\n", GetIndent(indent), per_val * 1e9);
	}
    }

    return status;
}

// ***************************************************************************** 

void WFCompilerSlice::
SetupWFCompilerSlice(const UTLWFCompilerSupport &wfc_support) {
    int size = wfc_support.GetNumGroups(Slice);
	// create groups
    std::map<unsigned int, WFCGroupData *> new_groups;
    std::map<unsigned int, WFCGroupData *>::iterator it1;
    for (int grpIdx = 0; grpIdx < size; ++grpIdx) {
        const UTLWFCGroupSupport &group = wfc_support.GetGroup(Slice, grpIdx);
        if (group.Valid()) {
            it1 = WFCGroups.find(group.GetID());
            if (it1 == WFCGroups.end())
                new_groups[group.GetID()] = new WFCGroupData(*this, group.GetID());
            else {
                new_groups[group.GetID()] = it1 -> second;
                WFCGroups.erase(it1);
            }
        }
    }
	// Clear out abandoned groups
    for (it1 = WFCGroups.begin(); it1 != WFCGroups.end(); ++it1)
        if (it1 -> second != NULL)
            delete it1 -> second;
    WFCGroups = new_groups;
    // validate slice pins
    SlicePinML = wfc_support.GetPins(Slice);
    if (SlicePinML.Valid()) { // valid pins
        int numPins = GetLargestPgid(SlicePinML) + 1;
        SlicePins.resize(numPins);
        utl_IPinML ip = UTL_GetInternalPinML(SlicePinML);
        // Only look at MP pins.
        ip.SetFilter(WFCompilerManager::Instance()->GetHWType());
        for (utl_IPinMLIter it1 = ip.Begin(NO_SITES); !it1.End(); ++it1) {
            // valid slice pin
            SlicePins[(*it1).GetPgid()] = true;
        }
    } // valid pins
}


// ---------------------------------------------------------------------------
// WFCompiler::WFCompiler Constructor
// ---------------------------------------------------------------------------
WFCompiler::
WFCompiler (int wfc_id) :
    WFCId (wfc_id),
    WFCPins (),
    SrcSyncClkPinsLU (),
    SrcSyncClkPinsMap (),
    PerSlotClkToDataLU (),
    PinModes (), 
    DifferentialPins (),
    DrivePins (),
    ComparePins (),
    LoadPins (),
    InstrumentModePins (),
    Slices(),
    SliceLU(),
    PeriodMCLHandle(-1),
    PeriodAlignExprId(-1),
    AllPinsExprId(-1)
{
    UTLWFCompilerSupport wfc_support (wfc_id);
    // initialize
    DifferentialPins.resize(UTL::PMDIF_NOT_DEFINED + 1, UTL_VOID);
    DrivePins.resize(UTL::PMDIF_NOT_DEFINED + 1, UTL_VOID);
    ComparePins.resize(UTL::PMDIF_NOT_DEFINED + 1, UTL_VOID);
    LoadPins.resize(UTL::PMDIF_NOT_DEFINED + 1, UTL_VOID);
    InstrumentModePins.resize(NUM_XORMODES + 1, UTL_VOID);
    // get RA (created per namespace)
    NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID(), true);
    if (RA != NULL)
        RA->SubmitWFCompiler(*this);
}


// ---------------------------------------------------------------------------
// WFCompiler::~WFCompiler Destructor
// ---------------------------------------------------------------------------
WFCompiler::
~WFCompiler ()
{
    // clear
    WFCPins.clear();
    SrcSyncClkPinsLU.clear();
    SrcSyncClkPinsMap.clear();
    PerSlotClkToDataLU.clear();
    
    DifferentialPins.clear();
    DrivePins.clear();
    ComparePins.clear();
    LoadPins.clear();
    InstrumentModePins.clear();
    // clear ls info
    ClearPinModeInfo();
    for (int ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            delete Slices[ii];
    Slices.clear();
    SliceLU.clear();
    
    UTLWFCompilerSupport wfc_support (WFCId); 
    if (PeriodMCLHandle >= 0)
        wfc_support.DeallocateMclHandle(PeriodMCLHandle);
    if (PeriodAlignExprId >= 0)
        UTLExpressionSupport::DeleteExpression(PeriodAlignExprId);
    if (AllPinsExprId >= 0)
        UTLExpressionSupport::DeleteExpression(AllPinsExprId);

    NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID());
    if (RA != NULL)
        RA->UnsubmitWFCompiler(WFCId);

    WFCompilerManager::Instance() -> RemoveWFCompiler(WFCId);
}

// ---------------------------------------------------------------------------
// WFCompiler::GetWFCId returns the wfcompiler id
// ---------------------------------------------------------------------------
int WFCompiler::
GetWFCId () const
{
    return WFCId;
}

// ---------------------------------------------------------------------------
// WFCompiler::GetWFCompilerSlice returns the wfcompiler for the slice
// ---------------------------------------------------------------------------
const WFCompilerSlice * WFCompiler::
GetWFCompilerSlice(const UTLDigitalSlice &slice) const {
    std::map<UTLDigitalSlice, int>::const_iterator it1 = SliceLU.find(slice);
    if (it1 != SliceLU.end()) {
        if ((it1 -> second >= 0) && (it1 -> second < Slices.size()))
            return Slices[it1 -> second];
    }
    // return
    return NULL;
}

// ---------------------------------------------------------------------------
// WFCompiler::SetupWFCompiler will obtain the PatternSetup digital slices 
// and initialize internal compiler data structures. The method will return
// true if no errors were detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
SetupWFCompiler ()
{
    bool status = true;
    UTLWFCompilerSupport wfc_support (GetWFCId ());
    std::vector<UTLDigitalSlice> dig_slices;
    std::vector<int64_t> board_usage;
    
    // Process slice and pin information
    UTLDigitalSliceIter dsIter = wfc_support.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        int64_t bds = 0;
        // get slice pins
        const PinML &slicePins =  wfc_support.GetPins(*dsIter);
        if (slicePins.Valid()) { // valid pins
            utl_IPinML iSlicePins = UTL_GetInternalPinML(slicePins);
            // filter out non-mp pins
            iSlicePins.SetFilter(WFCompilerManager::Instance()->GetHWType());
            for (utl_IPinMLIter pinIter = iSlicePins.Begin (); !pinIter.End (); ++pinIter) {
                int slot_num = (*pinIter).GetBoardSlot();
                if ((slot_num >= 0) && (slot_num < 64))
                    bds |= (1LL << slot_num);
            }
        }
	if (bds != 0) {
	    dig_slices.push_back(*dsIter);
	    board_usage.push_back(bds);
	}
    }

    // Build WFCPins (PS + LS pins)
    int maxPgid = GetLargestPgid(wfc_support.GetPins());
    WFCPins.resize(maxPgid + 1, false);
    if (WFCPins.size() > 0 && wfc_support.GetPins().Valid()) { // has valid MP pins
        utl_IPinML iPins = UTL_GetInternalPinML(wfc_support.GetPins());
        iPins.SetFilter(WFCompilerManager::Instance()->GetHWType());
        WFCRes = LTXC::Core::ResourceManager::Reference().getNullResource();
        std::map<int, std::set<int> > usage;
        std::map<int, bool> needed;
        for (utl_IPinMLIter it1 = iPins.Begin(); !it1.End(); ++it1) {
            int pgid = (*it1).GetPgid();
            if (pgid >= 0) {
                auto it2 = usage.find(pgid);
                if (it2 == usage.end())
                    needed[pgid] = true;
                else if (it2 -> second.find((*it1).GetInstance()) != it2 -> second.end()) 		// duplicate pin
                    needed[pgid] = false;
                usage[pgid].insert((*it1).GetInstance());
            }
        }
        for (auto it3 = needed.begin(); it3 != needed.end(); ++it3) {
            if (it3 -> second == true) {
                utl_IPinML ip = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(it3 -> first));
                WFCRes += iPins.GetFilteredTesterBusResource();
            }
        }
        for (utl_IPinMLIter pinIter = iPins.Begin (NO_SITES); !pinIter.End (); ++pinIter)
            WFCPins[(*pinIter).GetPgid()] = true;
    }

    if (WFCPins.size() > 0) {
	UTLDigitalSetupSupport dsetup (GetWFCId ());
	if (dsetup.HasHardwareMultisite()) {
	    char buff[4096];
	    sprintf(buff, "PatternSetup \"%s\" has Pattern or PatternBurst objects with the 'Per Site Execute' flag set (Hardware Multisite feature). This feature is currently not supported on MP digital.",
		    (const char *)wfc_support.GetParentName());
	    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
	    status = false;
	}
    }

    std::map<UTLDigitalSlice, int> new_slice_lu;
    WFCompilerSliceArray new_slices;
    int ii = 0;
    if (WFCPins.size() > 0) {				// MP pins found
	// Calculate and validate usage
        std::vector<int> dual_usage(dig_slices.size(), -2);		// -3 = error, -2 = not processed, -1 = single, zero or greater is first slice of dual pair
        int num_locs = 0;
        for (ii = 0; ii < dig_slices.size(); ii++) {
            if (dual_usage[ii] == -2) {
                dual_usage[ii] = -1;
                new_slice_lu[dig_slices[ii]] = num_locs;
                int ref = dig_slices[ii].GetDataRatio();
                for (int zz = ii + 1; zz < dig_slices.size(); zz++) {
                    if ((dual_usage[zz] == -2) && (board_usage[ii] & board_usage[zz])) {
                        int other = dig_slices[zz].GetDataRatio();
                        int ldr = (ref < other) ? ref : other;
                        int hdr = (ref < other) ? other : ref;
                        if (dig_slices[ii].GetDomainId() != dig_slices[zz].GetDomainId()) {		// Error condition
                            char buff[4096];
                            sprintf(buff, "PatternSetup \"%s\", Domain \"%s\" (%d) and Domain \"%s\" (%d) using the same boards. %s",
                                (const char *)wfc_support.GetParentName(), (const char *)wfc_support.GetDomainName(ii), dig_slices[ii].GetDomainId(),
                                (const char *)wfc_support.GetDomainName(zz), dig_slices[zz].GetDomainId(), mp_GetBoardList(board_usage[ii] & board_usage[zz]).c_str());
                            dual_usage[ii] = -3;
                            dual_usage[zz] = -3;
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
                            status = false;
                        }
                        else if ((ldr * 2) != hdr) {					// Error condition
                            char buff[4096];
                            sprintf(buff, "PatternSetup \"%s\", Domain \"%s\" (%d) has board sharing but Data Ratios are incompatible (%d, %d) . %s",
                                (const char *)wfc_support.GetParentName(), (const char *)wfc_support.GetDomainName(ii), dig_slices[ii].GetDomainId(),
                                ldr, hdr, mp_GetBoardList(board_usage[ii] & board_usage[zz]).c_str());
                            dual_usage[ii] = -3;
                            dual_usage[zz] = -3;
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
                            status = false;
                        }
                        else {								// All good
                            dual_usage[ii] = ii;
                            dual_usage[zz] = ii;
                            new_slice_lu[dig_slices[zz]] = num_locs;
                            break;
                        }
                    }
                }
                num_locs++;
            }
        }
    	// Create any new Slices, check original and fix
        std::map<UTLDigitalSlice, int>::iterator it1;
        new_slices.resize(num_locs);
        for (ii = 0; ii < dig_slices.size(); ii++) {
            it1 = new_slice_lu.find(dig_slices[ii]);
            if ((it1 != new_slice_lu.end()) && (dual_usage[ii] == -1)) {			// Single Slice
                int loc = it1 -> second;
                it1 = SliceLU.find(dig_slices[ii]);
                if (it1 != SliceLU.end()) {
                   int orig_loc = it1 -> second;
		   new_slices[loc] = Slices[orig_loc];
                   Slices[orig_loc] = NULL;
                }
                if (new_slices[loc] == NULL) {
                    new_slices[loc] = new WFCompilerSlice(*this, dig_slices[ii]);
    					// Change - do any dirty system things needed
                }
            }
        }
    }
	// Clear out abandoned slices
    for (ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            delete Slices[ii];
	// Transfer setup
    Slices = new_slices;
    SliceLU = new_slice_lu;
    for (ii = 0; ii < Slices.size(); ii++)
        if (Slices[ii] != NULL)
            Slices[ii] -> SetupWFCompilerSlice(wfc_support);
    return status;
}

struct DiffData {
    int pgid;
    UTL::SITE site;
    UTL::PINMODE_DIFF mode;
    DiffData () : pgid(-1), site(NO_SITES), mode(PMDIF_NONE) { }
};

// ---------------------------------------------------------------------------
// WFCompiler::ValidateLowSpeed will obtain the PatternSetup pin model 
// settings and validate them. The method will return true if no errors were 
// detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
ValidateLowSpeed ()
{
    bool status = true;
 
    int wfcId = GetWFCId();
    UTLWFCompilerSupport wfc_support (wfcId);
    NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID(), true);

    // clear existing data if any
    ClearPinModeInfo();

    // initialize
    PinModes.resize(WFCPins.size(), NULL);
    SrcSyncClkPinsLU.resize(WFCPins.size(), -1);

    int hwtype = WFCompilerManager::Instance()->GetHWType();
    MP_XORModes patsetup_InstrMode = XOR_DISABLED;

    // validate all pins
    for (int pinIdx = 0; pinIdx < PinModes.size(); ++pinIdx) {
        if (IsValidPin(pinIdx)) { // valid wfc pin
            PinModes[pinIdx] = new LowSpeedAttr(); // all attrs undefined
            // get pin's type info
            const UTLPinModeInfoSupport &pinInfo = wfc_support.GetPinModeInfo(pinIdx);
            // mux
            UTL::PINMODE_MUX pMux = pinInfo.GetMuxMode();
	    MP_XORModes pInstr = (MP_XORModes)(pinInfo.GetInstrumentRow(WFCompilerManager::Instance()->GetHWType(), mp_XORModeFieldId));
            if (!ValidPinModeMux(pMux, pInstr)) {
                int rowIdx(0), subrowIdx(0);
                // get row/subrow index
                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                std::ostringstream errStr;
		if (pMux == UTL::PMMUX_QUAD)
                    errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Mux setting of \"" << pinInfo.GetPinModeMuxName(pMux) << "\" used in PinMode row "
                           <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This mode is not supported by the " << GetInstrumentName(hwtype, true) << " instrument.";
		else if (pMux == UTL::PMMUX_DUAL)
                    errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Mux setting of \"" << pinInfo.GetPinModeMuxName(pMux) << "\" used in PinMode row "
                           <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This setting is only supported with XOR mode by the " << GetInstrumentName(hwtype, true) << " instrument.";
		else if (pMux == UTL::PMMUX_NONE)
                    errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Mux setting of \"" << pinInfo.GetPinModeMuxName(pMux) << "\" used in PinMode row "
                           <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This setting is not supported with XOR mode by the " << GetInstrumentName(hwtype, true) << " instrument.";
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                status = false;
            }
            // differential
            UTL::PINMODE_DIFF pDiff = pinInfo.GetDiffMode();
            if (!ValidPinModeDiff(pDiff)) {
                int rowIdx(0), subrowIdx(0);
                // get row/subrow index
                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                std::ostringstream errStr;
                errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Differential setting of \"" << pinInfo.GetPinModeDiffName(pDiff) << "\" used in PinMode row "
                       <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This mode is not supported by the " << GetInstrumentName(hwtype, true) << " instrument.";
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                status = false;
            }
            if (pDiff == UTL::PMDIF_NONE) { // SE pins
                PinML pinml = UTL_GetPinMLFromPgid(pinIdx); // validated pin
                utl_IPinML iPins = UTL_GetInternalPinML(pinml);
                for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                    int boardChannel = (*pinItr).GetBoardChannel();
                    if (IsDifferentialChannelOnly(boardChannel)) {
                        int rowIdx(0), subrowIdx(0);
                        // get row/subrow index
                        pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                        std::ostringstream errStr;
                        errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Differential setting of \"" << pinInfo.GetPinModeDiffName(pDiff)
                               << "\" used in PinMode row " <<  rowIdx  << ", for pin \"" << UTL_GetPinName(pinIdx) << "\", site " << (*pinItr).GetSite() 
                               << ", resource " << (*pinItr).GetResourceName() << ". This resource can only operate in differential mode on the " << GetInstrumentName(hwtype, true)
                               << " instrument.";
                        wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                        status = false;
                    }
                }
            }
            PinModes[pinIdx]->SetPinModeDiff(pDiff);
            // drive
            UTL::PINMODE_DRIVE pDrv = pinInfo.GetDriveMode();
            if (!ValidPinModeDrive(pDrv)) {
                int rowIdx(0), subrowIdx(0);
                // get row/subrow index
                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                std::ostringstream errStr;
                errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Drive setting of \"" << pinInfo.GetPinModeDriveName(pDrv) << "\" used in PinMode row "
                       <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This mode is not supported by the " << GetInstrumentName(hwtype, true) << " instrument.";
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                status = false;
            }
            PinModes[pinIdx]->SetPinModeDrive(pDrv);
            // compare
            UTL::PINMODE_COMPARE pCmp = pinInfo.GetCompareMode();
            if (!ValidPinModeCompare(pCmp)) {
                int rowIdx(0), subrowIdx(0);
                // get row/subrow index
                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                std::ostringstream errStr;
                errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Compare setting of \"" << pinInfo.GetPinModeCompareName(pCmp) << "\" used in PinMode row "
                       <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This mode is not supported by the " << GetInstrumentName(hwtype, true) << " instrument.";
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                status = false;
            }
            if (RA != NULL) {
                LSDirection dir = LSDrivePat;
                if (pDrv == PMDRV_PATTERN)
                    dir = LSDrivePat;
                else if (pDrv == PMDRV_OFF)
                    dir = LSDriveOff;
                else
                    dir = LSDriveOn;
                RA -> SubmitLS(wfcId, pinIdx, dir);
            }
            if (pCmp == UTL::PMCMP_SRC_SYNC) { // source sync compares
                // srcsyncclock
                const PinML ssClkPin = pinInfo.GetSrcSyncClockPin();
                if (ssClkPin.Valid()) {
                    utl_IPinML ssClkIPin = UTL_GetInternalPinML(ssClkPin);
                    ssClkIPin.SetFilter(WFCompilerManager::Instance()->GetHWType());
                    if (ssClkIPin.GetNumPins() > 0) {
                        PinML pinml = UTL_GetPinMLFromPgid(pinIdx); // validated pin
                        utl_IPinML iPins = UTL_GetInternalPinML(pinml);
                        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                            int boardSlot = (*pinItr).GetBoardSlot();
                            int boardChannel = (*pinItr).GetBoardChannel();
                            bool native_found(false), clock_found(false), multi_clks(false);
                            for (utl_IPinMLIter ssClkItr = ssClkIPin.Begin((*pinItr).GetSite()); !ssClkItr.End(); ++ssClkItr) {
                                 int clkBoardSlot = (*ssClkItr).GetBoardSlot();
                                 int clkBoardChannel = (*ssClkItr).GetBoardChannel();
                                 if (boardSlot == clkBoardSlot) {
                                     if (IsClockChannel(clkBoardChannel)) {
                                         if (IsNativeClockChannel(boardChannel, clkBoardChannel)) {
                                             // found native clock
                                             SrcSyncClkPinsMap[pinIdx][boardSlot].push_back(std::make_pair(boardChannel, clkBoardChannel));
                                             SrcSyncClkPinsLU[pinIdx] = (*ssClkItr).GetPgid();
                                             native_found = true;
                                             clock_found = true;
                                         }
                                         else if (ssClkIPin.GetNumPins() == 1) { // single SSClk
                                             SrcSyncClkPinsMap[pinIdx][boardSlot].push_back(std::make_pair(boardChannel, clkBoardChannel));
                                             SrcSyncClkPinsLU[pinIdx] = (*ssClkItr).GetPgid();
                                             clock_found = true;
                                         }
                                         else {
                                             multi_clks = true;
                                         }
                                     }
                                     else {
                                         int rowIdx(0), subrowIdx(0);
                                         // get row/subrow index
                                         pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                                         std::ostringstream errStr;
                                         errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\", Pin \"" <<  UTL_GetPinName(pinIdx)
						<< "\": Use of the source synchronous compare setting requires a valid clock pin to be specified in the SrcSyncClockPin field. Pin \"" <<UTL_GetPinName((*ssClkItr).GetPgid())
						<< "\" on PinMode row " <<  rowIdx  << " is not a valid clock pin on the " << GetInstrumentName(hwtype, true) <<  " instrument.";
                                         wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                                         status = false;
                                     }
                                 }
                                 else { // clock pin's on different board - error
                                     int rowIdx(0), subrowIdx(0);
                                     // get row/subrow index
                                     pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                                     std::ostringstream errStr;
                                     errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\", Pin \"" <<  UTL_GetPinName(pinIdx)
					    << "\": Use of the source synchronous compare setting requires that this pin and the SrcSyncClockPin resides on the same "
					    << GetInstrumentName(hwtype, true) << " instrument. On PinMode row " << rowIdx << ", pin \"" <<  UTL_GetPinName(pinIdx) << "\" resides in slot " << boardSlot 
					    << " while pin \"" << UTL_GetPinName((*ssClkItr).GetPgid()) << "\" resides in slot " << clkBoardSlot << ".";
                                     wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                                     status = false;          
                                 }
                            } // ssClkItr
                            if (!native_found && multi_clks) {
                                int rowIdx(0), subrowIdx(0);
                                // get row/subrow index
                                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                                std::ostringstream errStr;
                                errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Ambiguous clock pin resources found in SrcSyncClockPin setting in PinMode row "
                                       <<  rowIdx  << " for pin \"" << UTL_GetPinName(pinIdx) << "\".  Clock pins specified " << MPT_GetPinNames(ssClkPin)
                                       <<". Use of source synchronous compares requires a single valid clock pin specified on the " << GetInstrumentName(hwtype, true) << " instrument.";
                                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                                status = false;
                            }
                            else if (!clock_found) { // no clock found - error
                                // no matching clock pin found
                                int rowIdx(0), subrowIdx(0);
                                // get row/subrow index
                                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                                std::ostringstream errStr;
                                errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\", Pin \"" << UTL_GetPinName(pinIdx)
				       << "\": Use of the source synchronous compare setting requires a SrcSyncClockPin selection. The pins on PinMode row " << rowIdx << " violate this rule.";
                                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                                status = false;
                            }
                        } // pinItr
                    } // ssClkIPin.GetNumPins() > 0
                    else {
                        // no SrcSyncClkPin defined - error
                        int rowIdx(0), subrowIdx(0);
                        // get row/subrow index
                        pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                        std::ostringstream errStr;
                        errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": No pin resources defined for SrcSyncClockPin setting in PinMode row "
                               <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\".  This is not supported by " << GetInstrumentName(hwtype, true) << " instrument.";
                        wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                        status = false;                                      
                    }
                } // valid pin
                else {
                    int rowIdx(0), subrowIdx(0);
                    // get row/subrow index
                    pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                    std::ostringstream errStr;
                    errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid or null pin resources defined for SrcSyncClockPin setting \"" << pinInfo.GetSrcSyncClockPin() << "\" used in PinMode row "
                           <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". Use of source synchronous compares requires a valid clock pin specified on the " << GetInstrumentName(hwtype, true) << " instrument.";
                    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                    status = false;                                      
                }
            } // source sync compares
            PinModes[pinIdx]->SetPinModeCompare(pCmp);
            // term
            UTL::PINMODE_LOAD pLd = pinInfo.GetLoadMode();
            if (!ValidPinModeLoad(pLd)) {
                int rowIdx(0), subrowIdx(0);
                // get row/subrow index
                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                std::ostringstream errStr;
                errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Term setting of \"" << pinInfo.GetPinModeLoadName(pLd ) << "\" used in PinMode row "
                       <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This mode is not supported by the " << GetInstrumentName(hwtype, true) << " instrument.";
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                status = false;
            }
            PinModes[pinIdx]->SetPinModeLoad(pLd);
            // clock
            UTL::PINMODE_CLOCK pClk = pinInfo.GetClockMode();
            if (!ValidPinModeClock(pClk)) {
                int rowIdx(0), subrowIdx(0);
                // get row/subrow index
                pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
                std::ostringstream errStr;
                errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": Invalid Clock setting of \"" << pinInfo.GetPinModeClockName(pClk) << "\" used in PinMode row "
                       <<  rowIdx  << " for pin(s) \"" << UTL_GetPinName(pinIdx) << "\". This mode is not supported by the " << GetInstrumentName(hwtype, true) << " instrument.";
                wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                status = false;
            }

            // MP1 instrument contains clock pins and data pins. The following code sets the data or clock attribute; known as a pin-function. It also
            // checks that a pin only has a single pin-function across the sites. It will fault otherwise.
            MP_PinFunction pin_function = MP_PF_UNDEF;
            int saved_site_num = 0;
	    int saved_channel = 0;
            for (SiteIter site_iter = LoadedSites.Begin(); !site_iter.End(); ++site_iter) {
                const utl_PinSRec &pin_rec = UTL_GetPinRecFromPgid(pinIdx, *site_iter);
                if (pin_rec.GetResource() >= 0) {
                    int chan = pin_rec.GetBoardChannel();
                    if (pin_function == MP_PF_UNDEF) {
                        pin_function = IsDataChannel (chan) ? MP_PF_DATA : MP_PF_CLOCK;
                        saved_site_num = site_iter.GetValue();
			saved_channel = chan;
                    }
                    else {
                        bool is_data_pin = IsDataChannel (chan);
                        if (((pin_function == MP_PF_DATA) && (is_data_pin == false)) ||
                            ((pin_function == MP_PF_CLOCK) && (is_data_pin == true))) {
                            char buff[65535];
                            PinM PMPin = UTL_GetPinMFromPgid(pinIdx);
                            sprintf (buff, "PatternSetup \"%s\", Pin \"%s\": A given pin can be assigned to either a data channel or \
a clock channel of the instrument. Pin \"%s\" is assigned to a %s channel (board channel %d) for site %d and is assigned to a %s \
channel (board channel %d) for site %d.",
                                     (const char *)wfc_support.GetParentName(),
                                     (const char *)PMPin.GetName(),
                                     (const char *)PMPin.GetName(),
                                     pin_function == MP_PF_DATA ? "data" : "clock",
				     saved_channel,
                                     saved_site_num,
                                     is_data_pin == true ? "data" : "clock",
				     chan,
                                     site_iter.GetValue());
                            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
            }
            PinModes[pinIdx]->SetPinModeFunction(pin_function);
	    
	    // Instr
	    MP_XORModes pin_InstrMode = (MP_XORModes)(pinInfo.GetInstrumentRow(WFCompilerManager::Instance()->GetHWType(), mp_XORModeFieldId));
	    if (!ValidPinModeInstr(pin_InstrMode, patsetup_InstrMode)) {
                char buff[4096];
		int rowIdx(0), subrowIdx(0);
		pinInfo.GetPinModeRowIndex(rowIdx, subrowIdx);
		sprintf(buff, "Unable to resolve pin \"%s\" in PatternSetup \"%s\". Pin \"%s\" in PinMode row %d resolves to \"%s\" \
XOR InstrumentMode, while some of the other pins within the PatternSetup \"%s\" resolve to \"%s\" XOR InstrumentMode.\nAll pins that \
utilize XOR mode within the PatternSetup need to resolve to the same XOR InstrumentMode.",
		        (const char *)UTL_GetPinName(pinIdx), (const char *)wfc_support.GetParentName(), 
			(const char*)UTL_GetPinName(pinIdx), rowIdx, GetXORModeName(pin_InstrMode), 
			(const char *)wfc_support.GetParentName(), GetXORModeName(patsetup_InstrMode));
		wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
		status = false;
	    }
            PinModes[pinIdx]->SetPinModeInstrument(pin_InstrMode);

        } // valid wfc pin
    } // all pins
    
    // Now bind data pins to clock pins & check for consistency (data pins in a port should have only one single clock source)
    // the data structure used for data-clock bindings need to be HW centric (ready/easy to program to HW)
    for (int pinIdx3 = 0; pinIdx3 < PinModes.size(); ++pinIdx3) {
        std::map<int, std::map<int, std::vector<std::pair<int, int> > > >::iterator it3 = SrcSyncClkPinsMap.find(pinIdx3);
        if (it3 != SrcSyncClkPinsMap.end()) {
            for (std::map<int, std::vector<std::pair<int, int> > >::iterator it4 = it3->second.begin(); it4 != it3->second.end(); ++it4) {
                std::map<int, std::vector<int> > &ClkToDataLU = PerSlotClkToDataLU[it4->first];
                for (std::vector<std::pair<int, int> >::iterator it5 = it4->second.begin(); it5 != it4->second.end(); ++it5) {
                    ClkToDataLU[it5->second].push_back(it5->first);
                }
            }
        }
    }

    // if rel is missing --> plug it in
    // else if not match to existing (different clock source) --> error!!!
    // per slot port to data pins LU
    std::map<int, std::vector<int> > PerSlotDataPortToClkPortConfig;
    for (std::map<int, std::map<int, std::vector<int> > >::iterator it6 = PerSlotClkToDataLU.begin(); it6 != PerSlotClkToDataLU.end(); ++it6) {
        std::map<int, std::vector<int> > &ClkToDataLU = it6->second;
        std::vector<int> &DataToClockPortConfig = PerSlotDataPortToClkPortConfig[it6->first];
        DataToClockPortConfig.resize(8, -1);
        for (std::map<int, std::vector<int> >::iterator it7 = ClkToDataLU.begin(); it7 != ClkToDataLU.end(); ++it7) {
            for (std::vector<int>::iterator it8 = it7->second.begin(); it8 != it7->second.end(); ++it8) {
                if (DataToClockPortConfig[((*it8) / MAX_CHANNELS_PER_PORT)] == -1) {
                    DataToClockPortConfig[((*it8) / MAX_CHANNELS_PER_PORT)] = (it7->first / MAX_CHANNELS_PER_PORT);
                }
                else if (DataToClockPortConfig[((*it8) / MAX_CHANNELS_PER_PORT)] != (it7->first / MAX_CHANNELS_PER_PORT)) {
                    std::ostringstream errStr;
                    errStr << "PatternSetup \"" << wfc_support.GetParentName() << "\": PE module #" << (*it8) / MAX_CHANNELS_PER_PORT
                           << " data pins is programmed to utilize both SrcSyncClockPin in PE module #"  << DataToClockPortConfig[((*it8) / MAX_CHANNELS_PER_PORT)]
                           << " and SrcSyncClockPin in PE module #" << it7->first / MAX_CHANNELS_PER_PORT << "; whereas only one SrcSyncClockPin source is allowed in " << GetInstrumentName(hwtype, true) << " instrument.";
                    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
                    status = false;
                }                
            }
        }
    }

    // Validate the differential mode selections
    std::vector<DiffData> DiffUsages (MAX_CHANNELS_PER_SLOT, DiffData());
    for (int pin = 0; pin < WFCPins.size(); ++pin) {
        if (IsValidPin(pin)) {
            for (SiteIter site_iter = LoadedSites.Begin(); !site_iter.End(); ++site_iter) {
                const utl_PinSRec &pin_rec = UTL_GetPinRecFromPgid(pin, *site_iter);
                if (pin_rec.Valid()) {
                    int inst = pin_rec.GetInstance();
                    if (DiffUsages.size() <= inst)
                        DiffUsages.resize (inst + MAX_CHANNELS_PER_SLOT, DiffData());
                    DiffUsages[inst].pgid = pin;
                    DiffUsages[inst].site = *site_iter;
                    DiffUsages[inst].mode = PinModes[pin]->GetPinModeDiff();
                }
            }
        }
    }

    std::set<pair<int, int> > error_pgid;
    std::set<pair<int, int> >::iterator eit;

    int num_diff_usages = DiffUsages.size();
    for (int ii=0; ii<num_diff_usages; ii+=2) {
	if ((ii^1) >= num_diff_usages) 
	    break;
        if (DiffUsages[ii].mode != DiffUsages[ii^1].mode) {

            // Check for the condition of a missing differential pin
            if (((DiffUsages[ii].pgid != -1) && (DiffUsages[ii^1].pgid == -1)) ||
                ((DiffUsages[ii].pgid == -1) && (DiffUsages[ii^1].pgid != -1))) {
                int pin = ((DiffUsages[ii].pgid != -1) && (DiffUsages[ii^1].pgid == -1)) ? DiffUsages[ii].pgid : DiffUsages[ii^1].pgid;
                eit = error_pgid.find(std::make_pair (pin, -1));
                if (eit == error_pgid.end()) {                      // only report the error once for a pgid
                    error_pgid.insert(std::make_pair (pin, -1));
                    const UTLPinModeInfoSupport &pin_info =  wfc_support.GetPinModeInfo(pin);
                    int row(0), subrow(0);
                    pin_info.GetPinModeRowIndex(row, subrow);
                    char buff[65535];
                    PinM pin_ml = UTL_GetPinMFromPgid(pin);
                    int site = ((DiffUsages[ii].pgid != -1) && (DiffUsages[ii^1].pgid == -1)) ? DiffUsages[ii].site : DiffUsages[ii^1].site;
                    sprintf (buff, "PatternSetup \"%s\", Pin \"%s\": When using differential mode, both pins of the differential pair (positive \
and negative) must be specified in Pattern Setup pins panel. The adjacent pin is not found for Pin \"%s\" on pin mode %s for site %d.",
                             (const char *)wfc_support.GetParentName(),
                             (const char *)pin_ml.GetName(),
                             (const char *)pin_ml.GetName(),
                             GetPMRowString (row, subrow).c_str(),
                             site);
                    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                    status = false;
                }
            }

            // Error due to non matching differential mode selections
            if ((DiffUsages[ii].pgid != -1) && (DiffUsages[ii^1].pgid != -1)) {
                eit = error_pgid.find(std::make_pair (DiffUsages[ii].pgid, DiffUsages[ii^1].pgid));
                if (eit == error_pgid.end()) {                      // only report the error once for a set of pgids
                    error_pgid.insert(std::make_pair (DiffUsages[ii].pgid, DiffUsages[ii^1].pgid));

                    const UTLPinModeInfoSupport &even_pin_info= wfc_support.GetPinModeInfo(DiffUsages[ii].pgid);
                    int even_row(0), even_subrow(0);
                    even_pin_info.GetPinModeRowIndex(even_row, even_subrow);
                                    
                    const UTLPinModeInfoSupport &odd_pin_info= wfc_support.GetPinModeInfo(DiffUsages[ii^1].pgid);
                    int odd_row(0), odd_subrow(0);
                    odd_pin_info.GetPinModeRowIndex(odd_row, odd_subrow);

                    PinM even_pin_ml = UTL_GetPinMFromPgid(DiffUsages[ii].pgid);
                    PinM odd_pin_ml = UTL_GetPinMFromPgid(DiffUsages[ii^1].pgid);

                    char buff[65535];
                    sprintf (buff, "PatternSetup \"%s\", Pin \"%s\" and \"%s\": The differential mode selection for the positive pin and the \
negative pin must be the same. Pin \"%s\" defined on %s uses \"%s\", while Pin \"%s\" defined on %s uses \"%s\".",
                             (const char *)wfc_support.GetParentName(),
                             (const char *)even_pin_ml.GetName(),
                             (const char *)odd_pin_ml.GetName(),
                             (const char *)even_pin_ml.GetName(),
                             GetPMRowString (even_row, even_subrow).c_str(),
                             (const char *)even_pin_info.GetPinModeDiffName(DiffUsages[ii].mode),
                             (const char *)odd_pin_ml.GetName(),
                             GetPMRowString (odd_row, odd_subrow).c_str(),
                             (const char *)odd_pin_info.GetPinModeDiffName(DiffUsages[ii^1].mode));
                    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                    status = false;
                }
            }
        }
        else {
            if (DiffUsages[ii].mode != UTL::PMDIF_NONE) {
                eit = error_pgid.find(std::make_pair (DiffUsages[ii].pgid, DiffUsages[ii^1].pgid));
                if (eit == error_pgid.end()) {                      // only report the error once for a set of pgids
                    error_pgid.insert(std::make_pair (DiffUsages[ii].pgid, DiffUsages[ii^1].pgid));

                    // Validate the compare mode selection of a differential pair
                    if ((PinModes[DiffUsages[ii].pgid] != NULL) && (PinModes[DiffUsages[ii^1].pgid] != NULL)) {
                        if (PinModes[DiffUsages[ii].pgid]->GetPinModeCompare() != PinModes[DiffUsages[ii^1].pgid]->GetPinModeCompare()) {

                            const UTLPinModeInfoSupport &even_pin_info= wfc_support.GetPinModeInfo(DiffUsages[ii].pgid);
                            int even_row(0), even_subrow(0);
                            even_pin_info.GetPinModeRowIndex(even_row, even_subrow);
                                    
                            const UTLPinModeInfoSupport &odd_pin_info= wfc_support.GetPinModeInfo(DiffUsages[ii^1].pgid);
                            int odd_row(0), odd_subrow(0);
                            odd_pin_info.GetPinModeRowIndex(odd_row, odd_subrow);

                            PinM even_pin_ml = UTL_GetPinMFromPgid(DiffUsages[ii].pgid);
                            PinM odd_pin_ml = UTL_GetPinMFromPgid(DiffUsages[ii^1].pgid);

                            char buff[65535];
                            sprintf (buff, "PatternSetup \"%s\", Pin \"%s\" and \"%s\": When using differential mode, the compare mode selection \
for the positive pin must be the same as the negative pin. Pin \"%s\" defined on %s uses \"%s\", while Pin \"%s\" defined on %s uses \"%s\".",
                                     (const char *)wfc_support.GetParentName(),
                                     (const char *)even_pin_ml.GetName(),
                                     (const char *)odd_pin_ml.GetName(),
                                     (const char *)even_pin_ml.GetName(),
                                     GetPMRowString (even_row, even_subrow).c_str(),
                                     (const char *)even_pin_info.GetPinModeCompareName(PinModes[DiffUsages[ii].pgid]->GetPinModeCompare()),
                                     (const char *)odd_pin_ml.GetName(),
                                     GetPMRowString (odd_row, odd_subrow).c_str(),
                                     (const char *)odd_pin_info.GetPinModeCompareName(PinModes[DiffUsages[ii^1].pgid]->GetPinModeCompare()));
                            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                            status = false;
                        }
                    }
                }
            }
        }
    }
    for (int ii=0; ii<DiffUsages.size(); ++ii) {
        if (DiffUsages[ii].mode != UTL::PMDIF_NONE) {
            for (int jj=ii+1; jj<DiffUsages.size(); ++jj) {
                if (DiffUsages[ii].pgid == DiffUsages[jj].pgid) {
                    if ((ii & 1) != (jj & 1)) {
                        // a pgid is being used for both a positive and a negative
                        PinM pin_ml = UTL_GetPinMFromPgid(DiffUsages[ii].pgid);
                        char buff[65535];
                        sprintf (buff, "PatternSetup \"%s\", Pin \"%s\": A pin configured to use differential mode must be either be a positive channel or \
a negative channel across all sites. Pin \"%s\" is the %s channel on site %d, while it is the %s channel on site %d.",
                                 (const char *)wfc_support.GetParentName(),
                                 (const char *)pin_ml.GetName(),
                                 (const char *)pin_ml.GetName(),
                                 (ii & 1) ? "negative" : "positive",
                                 DiffUsages[ii].site,
                                 (jj & 1) ? "negative" : "positive",
                                 DiffUsages[jj].site);
                        wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
                        status = false;
                    }
                }
            }
        }
    }
    
    // Validate the XOR mode selections
    for (int pin = 0; pin < WFCPins.size(); ++pin) {
        if (IsValidPin(pin)) {
	    const UTLPinModeInfoSupport &pinInfo = wfc_support.GetPinModeInfo(pin);
            for (SiteIter site_iter = LoadedSites.Begin(); !site_iter.End(); ++site_iter) {
                const utl_PinSRec &pin_rec = UTL_GetPinRecFromPgid(pin, *site_iter);
                if (pin_rec.Valid()) {
                    int inst = pin_rec.GetInstance();
                    if (XORUsages.size() <= inst)
                        XORUsages.resize (inst + MAX_CHANNELS_PER_SLOT, XORData());
                    XORUsages[inst].pgid = pin;
                    XORUsages[inst].site = *site_iter;
                    XORUsages[inst].mode = (MP_XORModes)(pinInfo.GetInstrumentRow(WFCompilerManager::Instance()->GetHWType(), mp_XORModeFieldId));
                    int channel = pin_rec.GetBoardChannel();
		    XORUsages[inst].chan = channel;		    
		    XORUsages[inst].slot = pin_rec.GetBoardSlot();		    
                }
            }
        }
    }
    int num_xor_usages = XORUsages.size();
    int paired_chan = -1, paired_slot = -1, master_chan = -1;
    MP_XORModes paired_mode = XOR_DISABLED;
    int max_index_mapA = (sizeof(mp_XORMapAInfo)/sizeof(mp_XORMapAInfo[0])) - 1;
    
    for (int ii=0; ii<num_xor_usages; ++ii) {
        if (XORUsages[ii].pgid != -1) {	    
	    if (XORUsages[ii].mode == XOR_EN_MAP_A) {
	        int chanA = XORUsages[ii].chan;
		if (chanA <= max_index_mapA) {
		    paired_chan = mp_XORMapAInfo[chanA].chanB;
		    master_chan = mp_XORMapAInfo[chanA].masterChan;
		    paired_mode = XORUsages[ii].mode;
		    paired_slot = XORUsages[ii].slot; 
		}
		else {
		    char buff[4096];
		    const UTLPinModeInfoSupport &pin_info= wfc_support.GetPinModeInfo(XORUsages[ii].pgid);
		    PinM pin_ii = UTL_GetPinMFromPgid(XORUsages[ii].pgid);
		    sprintf(buff, "Unable to resolve pin \"%s\" in PatternSetup \"%s\". The channel %d for site %d is not supported for \"%s\" XOR InstrumentMode.",
		            (const char *)pin_ii.GetName(), (const char *)wfc_support.GetParentName(), chanA, XORUsages[ii].site, GetXORModeName(XORUsages[ii].mode));		    
		    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
		    status = false;
		    continue;	
		}
	    }
	    else if (XORUsages[ii].mode == XOR_EN_MAP_B){	    
	        int chanA = XORUsages[ii].chan;
		if (!IsBrokenChannel(chanA)) {
		    paired_chan = mp_XORMapBInfo[chanA].chanB;
		    master_chan = mp_XORMapBInfo[chanA].masterChan;
		    paired_mode = XORUsages[ii].mode;
		    paired_slot = XORUsages[ii].slot;
		}
		else {
		    char buff[4096];
		    const UTLPinModeInfoSupport &pin_info= wfc_support.GetPinModeInfo(XORUsages[ii].pgid);
		    PinM pin_ii = UTL_GetPinMFromPgid(XORUsages[ii].pgid);
		    sprintf(buff, "Unable to resolve pin \"%s\" in PatternSetup \"%s\". The channel %d for site %d is not supported for \"%s\" XOR InstrumentMode.",
		            (const char *)pin_ii.GetName(), (const char *)wfc_support.GetParentName(), chanA, XORUsages[ii].site, GetXORModeName(XORUsages[ii].mode));		    
		    wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
		    status = false;
		    continue;	
		}
	    }
	    else 
	        continue;
	     
	    bool pair_found = false;
	    for (int jj=0; jj<num_xor_usages; jj+=MAX_CHANNELS_PER_SLOT) {
                if (XORUsages[jj+paired_chan].pgid != -1) {	    
	            if ((XORUsages[jj+paired_chan].chan == paired_chan) && (XORUsages[jj+paired_chan].slot == paired_slot)) {
		        pair_found = true;		
		        if (XORUsages[jj+paired_chan].mode != paired_mode) {
			    char buff[4096];
			    int rowIdx(0), subrowIdx(0);
			    const UTLPinModeInfoSupport &pin_info= wfc_support.GetPinModeInfo(XORUsages[ii].pgid);
                            PinM pin_ii = UTL_GetPinMFromPgid(XORUsages[ii].pgid);
                            PinM pin_jj = UTL_GetPinMFromPgid(XORUsages[jj+paired_chan].pgid);
			    
			    pin_info.GetPinModeRowIndex(rowIdx, subrowIdx);
			    sprintf(buff, "Unable to resolve pin \"%s\" in PatternSetup \"%s\". Pin \"%s\" for site %d in PinMode row %d resolves to \"%s\" \
XOR InstrumentMode, while its paired Pin \"%s\" resolves to \"%s\" XOR InstrumentMode.\nAll paired pins that utilize XOR mode within the PatternSetup \
need to resolve to the same XOR InstrumentMode.",
		                    (const char *)pin_ii.GetName(), (const char *)wfc_support.GetParentName(), 
			            (const char *)pin_ii.GetName(), XORUsages[ii].site, rowIdx, GetXORModeName(XORUsages[ii].mode), 
			            (const char *)pin_jj.GetName(), GetXORModeName(XORUsages[jj+paired_chan].mode));
		            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
			    status = false;
		        }
		        else if (XORUsages[jj+paired_chan].mode == paired_mode) { // XOR modes for chanB and chanA are same
			    XORUsages[ii].partnerPgid = XORUsages[jj+paired_chan].pgid;			    
			    if (master_chan == XORUsages[ii].chan)
			        XORUsages[ii].masterPgid = XORUsages[ii].pgid;
			    else if (master_chan == XORUsages[jj+paired_chan].chan)
			        XORUsages[ii].masterPgid = XORUsages[jj+paired_chan].pgid;
			    break;
			}		        
		    }
	        } 
	    }
	    if (!pair_found) {
                char buff[4096];
		int rowIdx(0), subrowIdx(0);
		const UTLPinModeInfoSupport &pin_info= wfc_support.GetPinModeInfo(XORUsages[ii].pgid);
		PinM pin_ii = UTL_GetPinMFromPgid(XORUsages[ii].pgid);
		
		pin_info.GetPinModeRowIndex(rowIdx, subrowIdx);
		sprintf(buff, "Unable to resolve pin \"%s\" in PatternSetup \"%s\". Pin \"%s\" for site %d in PinMode row %d uses XOR Mode \"%s\" \
, while its associated channel %d is not found in the PatternSetup.",
		        (const char *)pin_ii.GetName(), (const char *)wfc_support.GetParentName(), 
			(const char *)pin_ii.GetName(), XORUsages[ii].site, rowIdx, GetXORModeName(XORUsages[ii].mode), paired_chan);
		wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, buff);
		status = false;
	    }
	}
        
    }    
    
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::ResolveLowSpeed will obtain the PatternSetup pin model 
// settings and resolve them. The method will return true if no errors were
// detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
ResolveLowSpeed ()
{
    bool status = true;

    std::vector<std::vector<int> > pmDiff(UTL::PMDIF_NOT_DEFINED + 1);
    std::vector<std::vector<int> > pmDrive(UTL::PMDRV_NOT_DEFINED + 1);
    std::vector<std::vector<int> > pmCompare(UTL::PMCMP_NOT_DEFINED + 1);
    std::vector<std::vector<int> > pmLoad(UTL::PMLD_NOT_DEFINED + 1);
    std::vector<std::vector<int> > pmInstrument(NUM_XORMODES + 1);

    // Loop through all pins & perform pin grouping
    for (int pin = 0; pin < PinModes.size(); ++pin) {
        if (IsValidPin(pin)) {
            pmDrive[PinModes[pin]->GetPinModeDrive()].push_back(pin);       // build 'Drive' pinlist
            pmCompare[PinModes[pin]->GetPinModeCompare()].push_back(pin);   // build 'Compare' pinlist
            pmLoad[PinModes[pin]->GetPinModeLoad()].push_back(pin);         // build 'Term' pinlist
	    pmInstrument[PinModes[pin]->GetPinModeInstrument()].push_back(pin);   // build 'Instrument' pinlist

            // Look for pgids that represent the odd /even tester channel of a differential pair
	    // The drive differential setting is unique for the odd pin (while the even pin is same as "normal" drive)
	    // The compare differential setting is unique for the even pin (while the odd pin is same as "normal" compare - other then it has to be masked)
	    // Note: The ValidateLowSpeed ensures that a differential pin pair is consistent for even / odd channel assignment across all sites.

            UTL::PINMODE_DIFF mode = PinModes[pin]->GetPinModeDiff();
            if (mode == UTL::PMDIF_NONE) {
                pmDiff[UTL::PMDIF_NONE].push_back(pin);
            }
            else {
                for (SiteIter site_iter = LoadedSites.Begin(); !site_iter.End(); ++site_iter) {
                    const utl_PinSRec &pin_rec = UTL_GetPinRecFromPgid(pin, *site_iter);
                    if (pin_rec.Valid()) {
                        int chan = pin_rec.GetBoardChannel();
			switch (mode) {

			    case UTL::PMDIF_IN:
				if ((chan & 1) != 1) {
				    pmDiff[UTL::PMDIF_NONE].push_back(pin);         // for diff drive treat the even channel as a "normal" pin
				}
				else {
				    pmDiff[mode].push_back(pin);                    // for diff drive only add odd channels to the pmDiff array
				}
				break;

			    case UTL::PMDIF_OUT:
				if ((chan & 1) != 1) {
				    pmDiff[mode].push_back(pin);                    // for diff compare only add even channels to the pmDiff array
				}
				else {
				    pmDiff[UTL::PMDIF_NONE].push_back(pin);         // for diff compare treat the odd channel as a "normal" pin
				}
				break;

			    case UTL::PMDIF_BIDIRECT:
				if ((chan & 1) != 1) {
				    pmDiff[UTL::PMDIF_OUT].push_back(pin);         // in case of even pin only mark it for diff compare
				}
				else {
				    pmDiff[UTL::PMDIF_IN].push_back(pin);          // in case of odd pin only mark it for diff drive
				}
				break;
				
  			    case UTL::PMDIF_NONE:
			    default:
				break;
			}
                    }
                }
            }
        }
    }

    // FIX ME - Add optimization here
    // clear DifferentialPins for each of the resolved modes
    for (int pmIdx = UTL::PMDIF_NONE; pmIdx != UTL::PMDIF_NOT_DEFINED; ++pmIdx) {
        DifferentialPins[pmIdx] = UTL_VOID;
    }
    // clear DrivePins for each of the resolved modes
    for (int pmIdx = UTL::PMDRV_PATTERN; pmIdx != UTL::PMDRV_NOT_DEFINED; ++pmIdx) {
        DrivePins[pmIdx] = UTL_VOID;
    }

    // clear ComparePins for each of the resolved modes
    for (int pmIdx = UTL::PMCMP_PATTERN; pmIdx != UTL::PMCMP_NOT_DEFINED; ++pmIdx) {
        ComparePins[pmIdx] = UTL_VOID;
    }

    // clear LoadPins for each of the resolved modes
    for (int pmIdx = UTL::PMLD_ACTIVE_LOAD; pmIdx != UTL::PMLD_NOT_DEFINED; ++pmIdx) {
        LoadPins[pmIdx] = UTL_VOID;
    }
    // clear InstrumentModePins for each of the resolved modes
    for (int pmIdx = XOR_DISABLED; pmIdx != NUM_XORMODES; ++pmIdx) {
        InstrumentModePins[pmIdx] = UTL_VOID;
    }

    // create DifferentialPins for each of the resolved modes
    for (int pmIdx = UTL::PMDIF_NONE; pmIdx != UTL::PMDIF_NOT_DEFINED; ++pmIdx) {
        std::vector<int> &pgids = pmDiff[pmIdx];
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr) {
            DifferentialPins[pmIdx] += UTL_GetPinMLFromPgid(*pgidItr);
        }
    }
    
    // create DrivePins for each of the resolved modes
    for (int pmIdx = UTL::PMDRV_PATTERN; pmIdx != UTL::PMDRV_NOT_DEFINED; ++pmIdx) {
        std::vector<int> &pgids = pmDrive[pmIdx];
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr) {
            DrivePins[pmIdx] += UTL_GetPinMLFromPgid(*pgidItr);
        }
    }

    // create ComparePins for each of the resolved modes
    for (int pmIdx = UTL::PMCMP_PATTERN; pmIdx != UTL::PMCMP_NOT_DEFINED; ++pmIdx) {
        std::vector<int> &pgids = pmCompare[pmIdx];
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr) {
            ComparePins[pmIdx] += UTL_GetPinMLFromPgid(*pgidItr);
        }
    }

    // create LoadPins for each of the resolved modes
    for (int pmIdx = UTL::PMLD_ACTIVE_LOAD; pmIdx != UTL::PMLD_NOT_DEFINED; ++pmIdx) {
        std::vector<int> &pgids = pmLoad[pmIdx];
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr) {
            LoadPins[pmIdx] += UTL_GetPinMLFromPgid(*pgidItr);
        }
    }
    
    // create InstrumentModePins for each of the resolved modes
    for (int pmIdx = XOR_DISABLED; pmIdx != NUM_XORMODES; ++pmIdx) {
        std::vector<int> &pgids = pmInstrument[pmIdx];
        for (std::vector<int>::iterator pgidItr = pgids.begin(); pgidItr != pgids.end(); ++pgidItr) {
            InstrumentModePins[pmIdx] += UTL_GetPinMLFromPgid(*pgidItr);
        }
    }

    // return
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::LoadLowSpeed will obtain the PatternSetup pin model 
// settings and load them to hardware. The method will return true if 
// no errors were detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
LoadLowSpeed ()
{
    using namespace PHX_MP1::SEG1::PAT;
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    bool status = true;

    UTLWFCompilerSupport wfc_support (GetWFCId ());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    UTL_PROPERTY_MANAGER *PM = NULL;
    UTL_DRIVER_MANAGER *DM = UTL_DRIVER_MANAGER::GetDriverManager();
    if (DM != NULL) {
        PM = DM -> GetPropertyManager(DIGITAL_NAME);
    }
    if (!DM || !PM)
        return false; // something's seriously wrong - do not continue

		// Disable everything (drives to HOLD, compare enable off)
		// This disables pins outside of PatSetup and inactive sites
    if (WFCRes.any()) {
        SitesContext site_cxt(LOADED_SITES_TYPE);
        for (Core::SegmentRsrcIter segItr2(WFCRes); !segItr2.atEnd(); ++segItr2) {
            const Core::Resource &seg_res = RsrcAllocManager::GetResourceForUid((*segItr2).currRegisterBus() -> getUid());
            if (seg_res.empty() == false) {
                reg.setResource(seg_res);
                reg.write(PE_CH_DA_PATH_CTL, (PE_CH_DA_PATH_CTL_HOLD_EN_WE | PE_CH_DA_PATH_CTL_HOLD_EN | PE_CH_DA_PATH_CTL_HOLD_DATA_WE | PE_CH_DA_PATH_CTL_HOLD_DATA));
                reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);
            }
        }
    }

    WFCompilerManager *wfman = WFCompilerManager::Instance();
    wfman -> ResetEnableMask();			// reset enable

    // for all diffs
    for (int pmIdx = UTL::PMDIF_NONE; pmIdx != UTL::PMDIF_NOT_DEFINED; ++pmIdx) {
        const PinML &grpPins = DifferentialPins[pmIdx];
        if (grpPins.Valid() && (grpPins.GetNumPins() > 0)) {
            utl_IPinML pins = UTL_GetInternalPinML(grpPins);
            DigitalDiffModeM1D difMode(grpPins.GetNumPins(), DIGITAL_DIFF_NONE);
            pins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
            //std::cout << "Load LS DIff on pins " << MPT_GetPinNames(grpPins) << std::endl;
            const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                // Write to PE_CH_DA_PATH_CTL
                // Write to PE_CH_PWR_DN3
                // Write to PE_CH_CMP_PATH_CTL
                unsigned int data(0);
                switch (pmIdx) {
                case UTL::PMDIF_NONE:
                    difMode = DIGITAL_DIFF_NONE;
                    // asserting differential drive mode off
                    data = PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE      |  // set the mux to 00 (1:1-Sync-D)
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE             |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE           |
                           PE_CH_DA_PATH_CTL_1_2_POL_WE;               // reset the polarity (1:2 fanout)
                    reg.write(PE_CH_DA_PATH_CTL, data);

                    // asserting differential compare mode off
                    data = PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE;        // set the mux to 0 (Raw-CA)
                    reg.write(PE_CH_CMP_PATH_CTL, data);

                    // turn off differential comparator
                    data = PE_CH_PWR_DN3_DIFF_COMP_ON_WE;              // shuts down diff. comparator
                    reg.write(PE_CH_PWR_DN3, data);
                    break;

                case UTL::PMDIF_IN:
                    difMode = DIGITAL_DIFF_INPUT;
                    data = PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE               |
                           (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET)  | // set the mux to 01 (1:2-Sync-D)
                           PE_CH_DA_PATH_CTL_1_2_POL_WE                      |
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE                      |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE                    |
                           PE_CH_DA_PATH_CTL_1_2_POL;                          // set the polarity (Differential)
                    reg.write(PE_CH_DA_PATH_CTL, data);

                    // asserting differential compare mode off
                    data = PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE;        // set the mux to 0 (Raw-CA)
                    reg.write(PE_CH_CMP_PATH_CTL, data);

                    // turn off differential comparator
                    data = PE_CH_PWR_DN3_DIFF_COMP_ON_WE;              // shuts down diff. comparator
                    reg.write(PE_CH_PWR_DN3, data);
                    break;

                case UTL::PMDIF_OUT:
                    difMode = DIGITAL_DIFF_OUTPUT;
                    // asserting differential drive mode off
                    data = PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE      |  // set the mux to 00 (1:1-Sync-D)
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE             |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE           |
                           PE_CH_DA_PATH_CTL_1_2_POL_WE;               // reset the polarity (1:2 fanout)
                    reg.write(PE_CH_DA_PATH_CTL, data);

                    // power on differential comparator
                    data = PE_CH_PWR_DN3_DIFF_COMP_ON_WE |
                           PE_CH_PWR_DN3_DIFF_COMP_ON;                 // set differential comparator on
                    reg.write(PE_CH_PWR_DN3, data);

                    // comparator A path control
                    data = PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE |
                           PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC;           // set the mux to 1 (Raw-Diff-CA)
                    reg.write(PE_CH_CMP_PATH_CTL, data);
                    break;

                case UTL::PMDIF_BIDIRECT:
                    difMode = DIGITAL_DIFF_BIDIRECT;
                    // asserting differential drive mode on
                    data = PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE               |
                           (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET)  | // set the mux to 01 (1:2-Sync-D)
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE                      |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE                    |
                           PE_CH_DA_PATH_CTL_1_2_POL_WE                      |
                           PE_CH_DA_PATH_CTL_1_2_POL;                          // set the polarity (Differential)
                    reg.write(PE_CH_DA_PATH_CTL, data);

                    // power on differential comparator
                    data = PE_CH_PWR_DN3_DIFF_COMP_ON_WE |
                           PE_CH_PWR_DN3_DIFF_COMP_ON;                 // set differential comparator on
                    reg.write(PE_CH_PWR_DN3, data);

                    // comparator A path control
                    data = PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE |
                           PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC;           // set the mux to 1 (Raw-Diff-CA)
                    reg.write(PE_CH_CMP_PATH_CTL, data);
                    break;

                default:
                    break;
                }
                // write to hw (to be cached if pins are not connected)
                // PM->WriteProperty(DIGITAL_PR_DIFFMODE, grpPins, difMode);
            } // segItr
            // sync to PM caches
            UTL_DRIVER *difDriver = PM->GetDriver(UTL::DIGITAL_PR_DIFFMODE, WFCompilerManager::Instance()->GetHWType());
            UTL_PROPERTY_ENUM_PM1D<DIGITAL_DIFF_MODE> *prDifMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_DIFF_MODE> *)difDriver->GetProperty(DIGITAL_PR_DIFFMODE);
            utl_IPinMLIter pinIter;
            utl_IREnumM1DIter valueIter(difMode, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                prDifMode->SetCache((*pinIter).GetInstance(), *valueIter);
            }
        }
    }

    // for all drives
    for (int pmIdx = UTL::PMDRV_PATTERN; pmIdx != UTL::PMDRV_NOT_DEFINED; ++pmIdx) {
        const PinML &grpPins = DrivePins[pmIdx];
        if (grpPins.Valid() && (grpPins.GetNumPins() > 0)) {
            utl_IPinML pins = UTL_GetInternalPinML(grpPins);
            DigitalDrvModeM1D drvMode(grpPins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
            pins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
            //std::cout << "Load LS Drive on pins " << MPT_GetPinNames(grpPins) << std::endl;
            const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                // Write to PE_CH_DA_PATH_CTL
                // Write to PE_CH_EN_PATH_CTL
                unsigned int data(0);
                switch (pmIdx) {
                case UTL::PMDRV_PATTERN:
                    drvMode = DIGITAL_DRV_MODE_PATTERN;
                    // Data path control
                    data = PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE      |
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE         |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE       |
                           PE_CH_DA_PATH_CTL_SEL_PAT_DA;            // set mux to 1 (Sync-Data path)
                    reg.write(PE_CH_DA_PATH_CTL, data);
                        
                    // Enable path control
                    data = PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE     |
                           PE_CH_EN_PATH_CTL_SEL_SYNC_EN        |   // set mux to 1 (Sync-Central-En)
                           PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE      |
                           PE_CH_EN_PATH_CTL_SEL_PAT_EN;            // set mux to 1 (Sync-En path)
                    reg.write(PE_CH_EN_PATH_CTL, data);

		    // DUT pin config control
                    reg.write(DUT_PIN_CFG, (0x0 << DUT_PIN_CFG_DIR_OFFSET));   // set to dut-pin-cnf to input
                    break;

                case UTL::PMDRV_ON:
                    drvMode = DIGITAL_DRV_MODE_ON;
                    // Data path control
                    data = PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE      |
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE         |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE       |
                           PE_CH_DA_PATH_CTL_SEL_PAT_DA;            // set mux to 1 (Sync-Data path)
                    reg.write(PE_CH_DA_PATH_CTL, data);
                        
                    // Enable path control
                    data = PE_CH_EN_PATH_CTL_SP_EN_WE           |
                           PE_CH_EN_PATH_CTL_SP_EN              |   // set enable high (driver-on)
                           PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE     |   // set mux to 0 (Select Diagnostics Enable path)
                           PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE    |   // set mux to 0 (Diag-En)
                           PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE;         // set mux to 0 (Async-En path)
                    reg.write(PE_CH_EN_PATH_CTL, data);

		    // DUT pin config control
                    reg.write(DUT_PIN_CFG, (0x0 << DUT_PIN_CFG_DIR_OFFSET));   // set to dut-pin-cnf to input
                    break;

                case UTL::PMDRV_LOW:
                    drvMode = DIGITAL_DRV_MODE_LOW;
                    // Data path control
                    data = PE_CH_DA_PATH_CTL_SP_D_WE            |   // set drive data low
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE         |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE       |
                           PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE      |   // set mux to 0 (Select Diagnostics Drive Data)
                           PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE    |   // set mux to 0 (Diag-D)
                           PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE;         // set mux to 0 (Async-Data path)
                    reg.write(PE_CH_DA_PATH_CTL, data);
                        
                    // Enable path control
                    data = PE_CH_EN_PATH_CTL_SP_EN_WE           |
                           PE_CH_EN_PATH_CTL_SP_EN              |   // set enable high (driver-on)
                           PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE     |   // set mux to 0 (Select Diagnostics Enable path)
                           PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE    |   // set mux to 0 (Diag-En)
                           PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE;         // set mux to 0 (Async-En path)
                    reg.write(PE_CH_EN_PATH_CTL, data);

		    // DUT pin config control
                    reg.write(DUT_PIN_CFG, (0x0 << DUT_PIN_CFG_DIR_OFFSET));   // set to dut-pin-cnf to input
                    break;

                case UTL::PMDRV_HIGH:
                    drvMode = DIGITAL_DRV_MODE_HIGH;
                    // Data path control
                    data = PE_CH_DA_PATH_CTL_SP_D_WE            |
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE         |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE       |
                           PE_CH_DA_PATH_CTL_SP_D               |   // set drive data high
                           PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE      |   // set mux to 0 (Select Diagnostics Drive Data)
                           PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE    |   // set mux to 0 (Diag-D)
                           PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE;         // set mux to 0 (Async-Data path)
                    reg.write(PE_CH_DA_PATH_CTL, data);
                        
                    // Enable path control
                    data = PE_CH_EN_PATH_CTL_SP_EN_WE           |
                           PE_CH_EN_PATH_CTL_SP_EN              |   // set enable high (driver-on)
                           PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE     |   // set mux to 0 (Select Diagnostics Enable path)
                           PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE    |   // set mux to 0 (Diag-En)
                           PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE;         // set mux to 0 (Async-En path)
                    reg.write(PE_CH_EN_PATH_CTL, data);

		    // DUT pin config control
                    reg.write(DUT_PIN_CFG, (0x0 << DUT_PIN_CFG_DIR_OFFSET));   // set to dut-pin-cnf to input
                    break;

                case UTL::PMDRV_OFF:
                    drvMode = DIGITAL_DRV_MODE_OFF;
                    // Data path control
                    data = PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE      |
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE         |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE       |
                           PE_CH_DA_PATH_CTL_SEL_PAT_DA;            // set mux to 1 (Sync-Data path)
                    reg.write(PE_CH_DA_PATH_CTL, data);

                    // Enable path control
                    data = PE_CH_EN_PATH_CTL_SP_EN_WE           |   // set enable low (driver-off)
                           PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE     |   // set mux to 0 (Select Diagnostics Enable path)
                           PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE    |   // set mux to 0 (Diag-En)
                           PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE;         // set mux to 0 (Async-En path)
                    reg.write(PE_CH_EN_PATH_CTL, data);

		    // DUT pin config control
                    reg.write(DUT_PIN_CFG, (0x1 << DUT_PIN_CFG_DIR_OFFSET));   // set to dut-pin-cnf to output
                    break;

                default:
                    break;
                }
                // What about DUT_PIN_CFG (Reg.255 DUT pin direction)
                // write to hw (to be cached if pins are not connected)
                // PM->WriteProperty(DIGITAL_PR_DRVMODE, grpPins, drvMode);
            } // segItr
            // sync to PM caches
            UTL_DRIVER *drvDriver = PM->GetDriver(UTL::DIGITAL_PR_DRVMODE, WFCompilerManager::Instance()->GetHWType());
            UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *prDrvMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *)drvDriver->GetProperty(DIGITAL_PR_DRVMODE);
            utl_IPinMLIter pinIter;
            utl_IREnumM1DIter valueIter(drvMode, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                prDrvMode->SetCache((*pinIter).GetInstance(), *valueIter);
            }
        }
    }

    // for all compares
    for (int pmIdx = UTL::PMCMP_PATTERN; pmIdx != UTL::PMCMP_NOT_DEFINED; ++pmIdx) {
        const PinML &grpPins = ComparePins[pmIdx];
        if (grpPins.Valid() && (grpPins.GetNumPins() > 0)) {
            DigitalCmpModeM1D cmpMode(grpPins.GetNumPins(), DIGITAL_CMP_MODE_MASK);
            utl_IPinML pins = UTL_GetInternalPinML(grpPins);
            pins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
            //std::cout << "Load LS Compare on pins " << MPT_GetPinNames(grpPins) << std::endl;
            const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            if ((pmIdx == UTL::PMCMP_PATTERN) || (pmIdx == UTL::PMCMP_SRC_SYNC))
                wfman -> UpdateSetCompareMode(rsrc, true);
            Core::Register &reg(hwc.getRegister());
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                // Write to PIN_STATE
                // [5]  WE      0       CEN_WE: Write enable for bit[4] field.
                // [4]  RW      0       CEN: 
                //                              0 = Compare is disabled. No fails are generated. 
                //                              1 = Compare is under pattern control.
                unsigned int data(0);
                switch (pmIdx) {
                case UTL::PMCMP_MASK:
                    cmpMode = DIGITAL_CMP_MODE_MASK;
                    // disable comparators
                    data = PIN_STATE_CMP_EN_WE;    // Compare is disabled
                    reg.write(PIN_STATE, data);
                    break;

                case UTL::PMCMP_PATTERN:
                case UTL::PMCMP_SRC_SYNC:
                    cmpMode = DIGITAL_CMP_MODE_PATTERN;
                    // enable comparators
                    data = PIN_STATE_CMP_EN_WE |
                           PIN_STATE_CMP_EN;       // Compare is under pattern control
                    reg.write(PIN_STATE, data);
                    break;

                default:
                    break;
                }
                // Write to PE_CH_CMP_PATH_CTL
                // write to hw (to be cached if pins are not connected)
                //PM->WriteProperty(DIGITAL_PR_CMPMODE, grpPins, cmpMode);
            } // segItr
        }
    }

    // for all terminations
    for (int pmIdx = UTL::PMLD_ACTIVE_LOAD; pmIdx != UTL::PMLD_NOT_DEFINED; ++pmIdx) {
        const PinML &grpPins = LoadPins[pmIdx];
        if (grpPins.Valid() && (grpPins.GetNumPins() > 0)) {
            DigitalLoadModeM1D ldMode(grpPins.GetNumPins(), DIGITAL_LD_MODE_OFF);
            utl_IPinML pins = UTL_GetInternalPinML(grpPins);
            pins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
            //std::cout << "Load LS Termination on pins " << MPT_GetPinNames(grpPins) << std::endl;
            const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                // Write to PE_CH_DA_PATH_CTL
                unsigned int data(0);
                switch (pmIdx) {
                case UTL::PMLD_VTT:
                    ldMode = DIGITAL_LD_MODE_VTT;
                    // Data path control
                    data = PE_CH_DA_PATH_CTL_HIZ_MD_WE        |
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE     |
                           PE_CH_DA_PATH_CTL_HIZ_MD;           // VTT mode - 50 Ohm termination(write 1)
                    reg.write(PE_CH_DA_PATH_CTL, data);
                    break;

                case UTL::PMLD_OFF:
                    // Data path control
                    data = PE_CH_DA_PATH_CTL_HIZ_MD_WE        | // non-VTT mode (write 0)
                           PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
                           PE_CH_DA_PATH_CTL_HOLD_DATA_WE;
                    reg.write(PE_CH_DA_PATH_CTL, data);
                    break;

                default:
                    break;
                }
                // write to hw (to be cached if pins are not connected)
                //PM->WriteProperty(DIGITAL_PR_LOADMODE, grpPins, ldMode);
            } // segItr
            // sync to PM caches
            UTL_DRIVER *ldDriver = PM->GetDriver(UTL::DIGITAL_PR_LOADMODE, WFCompilerManager::Instance()->GetHWType());
            UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *prLdMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> *)ldDriver->GetProperty(DIGITAL_PR_LOADMODE);
            utl_IPinMLIter pinIter;
            utl_IREnumM1DIter valueIter(ldMode, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                prLdMode->SetCache((*pinIter).GetInstance(), *valueIter);
            }
        }
    }

    // program SrcSyncClockPin
    PinML pins =  wfc_support.GetPins();
    if (pins.Valid()) {
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
        const Core::Resource &rsrc(iPins.GetFilteredTesterBusResource());
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
            // first shuts down all clock alignments on all PEs
            reg.setResource(segItr.getRsrcId());
            reg.write(PE_ALIGN_CSR, PE_ALIGN_CSR_EN_WE | PE_ALIGN_CSR_EN_RESET);
            // calculate clock alignments
            int slotId = segItr->getSlotId();
            std::vector<int> PESyncClks(MAX_PORTS_PER_SLOT, -1);

            const std::map<int, std::vector<int> > &ClkToDataLU = PerSlotClkToDataLU[slotId];
            for (std::map<int, std::vector<int> >::const_iterator clkItr = ClkToDataLU.begin(); clkItr !=  ClkToDataLU.end(); ++clkItr) {
                for (std::vector<int>::const_iterator slvItr = clkItr->second.begin();  slvItr != clkItr->second.end(); ++slvItr) {
                    if (PESyncClks[(*slvItr / MAX_CHANNELS_PER_PORT)] == -1) {
                        // assignments
                        PESyncClks[(*slvItr / MAX_CHANNELS_PER_PORT)] = (clkItr->first / MAX_CHANNELS_PER_PORT);
                    }
                } // slvItr
            } // clkItr

	    // set any unused ports to itself
            for (int pIdx = 0; pIdx < MAX_PORTS_PER_SLOT; ++pIdx)
		if (PESyncClks[pIdx] == -1)
		    PESyncClks[pIdx] = pIdx;

            // program clock alignments on participating PEs
            for (PortRsrcIter portItr(*segItr); !portItr.atEnd(); ++portItr) {
                reg.setResource(*portItr);
                int portIdx = portItr.getInstrRelativeId();
                if (portIdx >= 0 && portIdx < MAX_PORTS_PER_SLOT) {
                    if (PESyncClks[portIdx] == portIdx) { // master port
                        unsigned int data = PE_ALIGN_CSR_CTL_WE                |
                                            (0x1 << PE_ALIGN_CSR_CTL_OFFSET)   |
                                            PE_ALIGN_CSR_EN_WE                 |
                                            PE_ALIGN_CSR_EN;
                        reg.write(PE_ALIGN_CSR, data);
                    }
                    else { // slave port
                        unsigned int data = PE_ALIGN_CSR_CTL_WE                                                     |
                                            (PE_ALIGN_CSR_CTL_RESET << PE_ALIGN_CSR_CTL_OFFSET) |
                                            PE_ALIGN_CSR_SLV_SEL_WE                                                 |
                                            (PESyncClks[portIdx]) << PE_ALIGN_CSR_SLV_SEL_OFFSET                    |
                                            PE_ALIGN_CSR_EN_WE                                                      |
                                            PE_ALIGN_CSR_EN;
                        reg.write(PE_ALIGN_CSR, data);
                    }
                }
            } // portItr
        } // segItr
    } // valid pins
    
    //program InstrumentMode
    for (int pmIdx = XOR_DISABLED; pmIdx != NUM_XORMODES; ++pmIdx) {
        const PinML &grpPins = InstrumentModePins[pmIdx];
        if (grpPins.Valid() && (grpPins.GetNumPins() > 0)) {
            utl_IPinML pins = UTL_GetInternalPinML(grpPins);
            pins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
            const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
            Core::Register &reg(hwc.getRegister());
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                // Write to PIN_STATE
                // [9]    WE      0       XOR_EN_WE: Write enable for bit[8:6] field.
                // [8:6]  RW      0       XOR_EN: 
                //                        Value 0 = Disabled 
                //                        Value 1 = EN_MAP_A
		//                        Value 2 = EN_MAP_B
                unsigned int data(0);
                switch (pmIdx) {
                case XOR_DISABLED:
                    // disable 
                    data = PIN_STATE_XOR_EN_WE;    //0x200
                    reg.write(PIN_STATE, data);
                    break;

                case XOR_EN_MAP_A:
                    // enable Map A
                    data = PIN_STATE_XOR_EN_WE | (0x1 << PIN_STATE_XOR_EN_OFFSET);    //0x240   
                    reg.write(PIN_STATE, data);
                    break;
                case XOR_EN_MAP_B:
                    // enable Map B
                    data = PIN_STATE_XOR_EN_WE | (0x2 << PIN_STATE_XOR_EN_OFFSET);   //0x280    
                    reg.write(PIN_STATE, data);
                    break;

                default:
                    break;
                }
            } // segItr
        }
    }

    // program channel data rate
    for  (WFCompilerSliceArray::iterator dsItr = Slices.begin(); dsItr != Slices.end(); ++dsItr) {
        status &= (*dsItr)->LoadLowSpeed(wfc_support);
    }

    // return
    return status;
}


// ---------------------------------------------------------------------------
// WFCompiler::ResolveValidation will obtain the PatternSetup pin waveforms 
// usage and validate them. The method will return true if no errors were 
// detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
ResolveValidation () {
    bool status = true;

    UTLWFCompilerSupport wfc_support (GetWFCId ());

    for (WFCompilerSliceArray::iterator dsItr = Slices.begin(); dsItr != Slices.end(); ++dsItr) {
        status = (*dsItr)->ResolveValidation(wfc_support);
        if (status == false) {
            std::ostringstream errStr;
            errStr << "PatternSetup '" << wfc_support.GetParentName() << "':  Waveform resolve failed - Hardware will not be loaded. ";
            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        }
    }
	// Check for Slice usage of broken pins
	// These pins are available as static pins or DC pins
	// I wanted to put this in SetupWFCompiler but that caused all sorts of issues with destruction of objects.
	// My guess is there is a bug somewhere but I could not justify continuing to chase it at this point in time. .MED.
    for (int zz = 0; zz < Slices.size(); zz++) {
        utl_IPinML iPins = UTL_GetInternalPinML(wfc_support.GetPins(Slices[zz] -> GetSlice()));
        iPins.SetFilter(WFCompilerManager::Instance()->GetHWType());
        for (utl_IPinMLIter pinIter = iPins.Begin (); !pinIter.End (); ++pinIter) {
            int chan = (*pinIter).GetBoardChannel();
            if (IsBrokenChannel(chan)) {
	        char buff[4096];
                PinM pinM = UTL_GetPinMFromPgid((*pinIter).GetPgid());
	        sprintf(buff, "PatternSetup \"%s\", Pin %s, site %d is using Slot%d.DP_%d_D%d which is not available for pattern execution.",
		    (const char *)wfc_support.GetParentName(), (const char *)pinM.GetName(), (*pinIter).GetSite(), (*pinIter).GetBoardSlot(), GetPortIndex(chan), chan % MAX_CHANNELS_PER_PORT);
	        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
                status = false;
            }
        }
    }

    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::GetPeriodMCLHandle
// ---------------------------------------------------------------------------
int WFCompiler::
GetPeriodMCLHandle()
{
    if (PeriodMCLHandle < 0) {
        UTLWFCompilerSupport wfc_support(WFCId);
        PeriodMCLHandle = wfc_support.AllocateMclHandle();
    }
    return PeriodMCLHandle;
}

// ---------------------------------------------------------------------------
// WFCompiler::GetPeriodValue returns the overal period value for a given
// slice
// ---------------------------------------------------------------------------
double WFCompiler::
GetPeriodValue(const UTLDigitalSlice &slice) const
{
    const WFCompilerSlice *wfc_slice = GetWFCompilerSlice(slice);
    if (wfc_slice != NULL) {
        const PinML &pins = wfc_slice -> GetSlicePinML();
        if (pins.Valid() && (WFCompilerManager::Instance()->GetActiveWFCompiler() == this)) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
            const Core::Resource &rsrc(ipins.GetFilteredTesterBusResource());
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr ) {
                int uid = (*segItr).currRegisterBus() -> getUid();
                double val = RsrcAllocManager::GetPeriodValue(uid);
                if (val > 0.0)
                    return val;
            }
        }
        const UTL::Expression expr = wfc_slice->GetFirstPeriodExpr();
        if (expr.Valid()) {
            FloatM val = expr.GetFloatValue();
            if (val.Valid()) {
                double ret_val = (double)(val[*(ActiveSites.Begin())]);
                return ret_val;
            }
        }
    }
    return -1.0;
}

const LTXC::Core::Resource &WFCompiler::
GetWFCRes() const
{
    return WFCRes;
}

// ---------------------------------------------------------------------------
// WFCompiler::BuildAllPinsExpression
// ---------------------------------------------------------------------------
void WFCompiler::
BuildAllPinsExpression()
{
    UTLWFCompilerSupport wfc_support(WFCId);
    if (wfc_support.Valid() && (AllPinsExprId < 0)) {
        AllPinsExprId = UTLExpressionSupport::AllocateExpression();
        std::string str;
        UTL::PinML pins = wfc_support.GetPins(); 
        for (PinMLIter p1 = pins.Begin(); !p1.End(); ++p1) {
            if (str.size() > 0)
                str += "+";
            str += (*p1).GetName();
        }
        if (str.size() > 0)
            UTLExpressionSupport::ChangeExpression(AllPinsExprId, str.c_str());
    }
}

// ---------------------------------------------------------------------------
// WFCompiler::ExecPrep notifies Resource Allocator to prepare for executions
// The first PatternSetup will kick off the process for the Pattern Namespace
// and ResourceAllocator::ExecPrep() will not react on subsequent calls.
// ---------------------------------------------------------------------------
bool WFCompiler::
ExecPrep ()
{
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    bool status = true;
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    UTLWFCompilerSupport wfc_support(WFCId);
    if (wfc_support.Valid()) {
        // notify RA to prepare for execution
        NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID(), true);
        if (RA != NULL)
            status = RA->ExecPrep();
    }
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::BuildPeriodMCL walk the slices and have them generate their
// Period MasterCellList content. This is needed so a final event can be
// put in that causes the MP1 alignment process to happen.
// ---------------------------------------------------------------------------
bool WFCompiler::
BuildPeriodMCL ()
{
    UTLWFCompilerSupport wfc_support(WFCId);
    if (wfc_support.Valid()) {
        bool status = true;
        int mcl_handle = GetPeriodMCLHandle();
        wfc_support.ResetMCL(mcl_handle);
        std::string overall_exprs;
        for (int ii = 0; ii < Slices.size(); ii++) {
            if (Slices[ii] != NULL)
                Slices[ii] -> BuildPeriodMCL(overall_exprs);
        }
        if (overall_exprs.size() > 0) {
            BuildAllPinsExpression();
            UTL::Expression pin_ee = UTLExpressionSupport::GetExpression(AllPinsExprId);
            std::string str = "skip(" + overall_exprs;
            str += ")";
            if (PeriodAlignExprId < 0)
                PeriodAlignExprId = UTLExpressionSupport::AllocateExpression();
            UTLExpressionSupport::ChangeExpression(PeriodAlignExprId, str.c_str());
            UTL::Expression ee = UTLExpressionSupport::GetExpression(PeriodAlignExprId);
            intptr_t driverId = UTL_DRIVER_MANAGER::GetDriverManager() -> GetDriver("type_mp_digital") -> GetDriverID();
            int hw_type = WFCompilerManager::Instance() -> GetHWType();
            wfc_support.AddMarkerHardwareCell(mcl_handle, hw_type, UTL::DIGITAL_PR_DT_MCL_EXEC, driverId, TGEN_MOON_DDS_CNT, pin_ee, ee, 0);
        }
        return status;
    }
    return false;
}

// ---------------------------------------------------------------------------
// WFCompiler::BuildMarkerMCL walk the slices and have them generate their
// Marker MasterCellList content.
// ---------------------------------------------------------------------------
bool WFCompiler::
BuildMarkerMCL ()
{
    bool status = true;
    UTLWFCompilerSupport wfc_support (GetWFCId());
    if (wfc_support.Valid()) {
	for (int ii = 0; ii < Slices.size(); ++ii) {
	    if (Slices[ii] != NULL) {
		status &= Slices[ii] -> BuildMarkerMCL();
	    }
	}
    }
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::ResolveHighSpeed will obtain and resolve information from
// UTLWFCompilerSupport class for pin timing information
// ---------------------------------------------------------------------------
bool WFCompiler::
ResolveHighSpeed () {

    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    bool status = true;
    for (WFCompilerSliceArray::iterator dsItr = Slices.begin(); dsItr != Slices.end(); ++dsItr)
        if ((*dsItr)->ResolveHighSpeed() == false)
            status = false;

    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::Execute will obtain the PatternSetup pins' resolved 
// timesets/formats and load them to hardware. The method will return true if 
// no errors were detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
Execute () {
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    bool status = true;

    UTLWFCompilerSupport wfc_support (GetWFCId ());

    // Load Lowspeeds
    status = LoadLowSpeed();
    if (status == false) {
        std::ostringstream errStr;
        errStr << "PatternSetup '" << wfc_support.GetParentName() << "': Execute() failed loading pin modes - Hardware was not loaded. ";
        wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        return status; // exit
    }

    // Load IOSet map
    NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID(), true);
    if (RA != NULL) {
        status = RA->Execute(GetWFCId ());
    }
    if (status == false) {
        std::ostringstream errStr;
        errStr << "PatternSetup '" << wfc_support.GetParentName() << "': Execute() failed loading IOSet map - Hardware was not loaded. ";
        wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
        return status; // exit
    }

    for (WFCompilerSliceArray::iterator dsItr = Slices.begin(); dsItr != Slices.end(); ++dsItr) {
        status = (*dsItr)->Execute(wfc_support);
        if (status == false) {
            std::ostringstream errStr;
            errStr << "PatternSetup '" << wfc_support.GetParentName() << "': Execute() failed - Hardware was not loaded. ";
            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
            return status; // exit
        }
    }
    // return
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::SetupTestPins will obtain the PatternSetup's active pins list
// and enable the comparators on such pins. The method will return true if 
// no errors were detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
SetupTestPins () {
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    bool status = true;

    UTLWFCompilerSupport wfc_support (GetWFCId ());

    if (WFCPins.size() > 0) {
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
	// Mask all WFCompiler pins off
	PinML pins = wfc_support.GetPins();
        if (pins.Valid()) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
        	const Core::Resource &rsrc(ipins.GetFilteredTesterBusResource());
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(PHX_MP1::SEG1::PAT::PIN_STATE, PHX_MP1::SEG1::PAT::PIN_STATE_CMP_EN_WE); // 0x20	
            }
        }
	// Enable the care pins
        pins = wfc_support.GetCachedTestPins();
        if (pins.Valid()) {
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(utl_HWAttr(WFCompilerManager::Instance()->GetHWType()));
            const Core::Resource &rsrc(ipins.GetFilteredTesterBusResource());
            WFCompilerManager::Instance() -> UpdateSetActivePins(rsrc);
            for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(PHX_MP1::SEG1::PAT::PIN_STATE, PHX_MP1::SEG1::PAT::PIN_STATE_CMP_EN_WE | PHX_MP1::SEG1::PAT::PIN_STATE_CMP_EN); // 0x30	
            }
        }
    } // valid wfc pins
    // return
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::Execute will obtain the PatternSetup pins' resolved 
// timesets/formats and print them to DataViewer. The method will return true 
// if no errors were detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
ResourceReport (int pgid) {
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    bool status = true;

    UTLWFCompilerSupport wfc_support (GetWFCId ());

    for (WFCompilerSliceArray::iterator dsItr = Slices.begin(); dsItr != Slices.end(); ++dsItr) {
        status = (*dsItr)->ResourceReport(wfc_support, pgid);
        if (status == false) {
            std::ostringstream errStr;
            errStr << "PatternSetup '" << wfc_support.GetParentName() << "': ResourceReport() failed. ";
            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
            return status; // exit
        }
    }
    // return
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::Execute will obtain the PatternSetup pins' resolved 
// timesets/formats and validate them agains timing volations.  The method 
// will return true if no errors were detected; false otherwise
// ---------------------------------------------------------------------------
bool WFCompiler::
TimingValidate () {
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    bool status = true;

    UTLWFCompilerSupport wfc_support (GetWFCId ());

    for (WFCompilerSliceArray::iterator dsItr = Slices.begin(); dsItr != Slices.end(); ++dsItr) {
        status = (*dsItr)->TimingValidate(wfc_support);
        if (status == false) {
            std::ostringstream errStr;
            errStr << "PatternSetup '" << wfc_support.GetParentName() << "': TimingValidate() failed. ";
            wfc_support.CompileError(WFCompilerManager::Instance()->GetHWType(), UTLBaseWrapper::Critical, errStr.str().c_str());
            return status; // exit
        }
    }
    // return
    return status;
}

// ---------------------------------------------------------------------------
// WFCompiler::ProcessEvent is responsible for receiving (and processing) 
// the Waveform Compile event from the property manager
// ---------------------------------------------------------------------------
bool WFCompiler::
ProcessEvent (const UTL_WFC_EXEC_EVENTS &event, int data1, intptr_t data2)
{
    bool status = true;
    try {
        switch (event) {
            // Resolve events
            case UTL_WFC_RESOLVE_EVENT:
                if (data1 == 0) // data1 is dirty flag
                    return true;

                if (SetupWFCompiler() == false) {           // Must always execute SetupWFCompiler upon RESOLVE event
                    status = false;
                }
                if (Slices.size() == 0) {                   // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                if (ValidateLowSpeed() == false) {
                    ClearPinModeInfo();
                    status = false;
                }
                if (ResolveValidation() == false) {
                    status = false;
                }
                if (ResolveLowSpeed() == false) {
                    status = false;
                }
                if (ResolveHighSpeed() == false) {
                    status = false;
                }
                break;
            case UTL_WFC_COMPILE_EVENT:
                if (data1 == 0) // data1 is dirty flag
                    return true;

                if (Slices.size() == 0) {                   // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                if (ExecPrep() == false) {
                    status = false;
                }
                if (BuildPeriodMCL() == false) {
                    status = false;
                }
                if (BuildMarkerMCL() == false) {
                    status = false;
                }
                break;
                // Execute events
            case UTL_WFC_EXECUTE_EVENT:
                if (Slices.size() == 0) {                  // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                if (Execute() == false) {
                    status = false;
                }
                break;
            case UTL_WFC_CARRY_EVENT:
                if (Slices.size() == 0) {                  // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                // do nothing
                break;
            case UTL_WFC_PINMODE_LOAD_EVENT:
                if (Slices.size() == 0) {                  // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                status = LoadLowSpeed();
                break;
            case UTL_WFC_TESTPIN_EVENT:
                if (Slices.size() == 0) {                  // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                if (SetupTestPins() == false) {
                    status = false;
                }
                break;
                // Feature events
            case UTL_WFC_REPORT_EVENT:
                if (Slices.size() == 0) {                  // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                if (ResourceReport(data1) == false) {      // data1 is pgid
                    return false;
                }
                break;
            case UTL_WFC_VALIDATE_EVENT:
                if (Slices.size() == 0) {                  // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
                if (TimingValidate() == false) {
                    return false;
                }
                break;
            case UTL_WFC_DEBUG_DUMP: {
                if (Slices.size() == 0) {                  // It's valid to be called when there are no MP pins in the PatternSetup
                    return true;
                }
		int indent = (data1 >= 0) ? data1 : 0;
		FILE *fp = ((data2 != -1) && (data2 != 0)) ? (FILE *)data2 : stdout;
                DebugDump(fp, indent);
                break;
            }
            default:
                break;
        }
        if (status == false) {
            UTLWFCompilerSupport wfc_support (GetWFCId ());
            wfc_support.SetFailStatus (WFCompilerManager::Instance()->GetHWType());
        }
    }
    catch(std::runtime_error &e) {
        std::ostringstream errMsg;
        errMsg << "Internal error in: " << __PRETTY_FUNCTION__ << " " << e.what();
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
    }
    return status;
}


// ---------------------------------------------------------------------------
// WFCompiler::DebugDump dumps the contents of the WFCompiler object
// ---------------------------------------------------------------------------
bool WFCompiler::
DebugDump (FILE *fout, int indent) const
{
    bool status = true;

    UTLWFCompilerSupport wfc_support (GetWFCId ());

    fprintf(fout, "%sBegin for %s::WFCompiler dump for %s (%d), NumPgids %zd, Num Slices %zd\n",
            GetIndent(indent), GetInstrumentName(WFCompilerManager::Instance()->GetHWType(), true), (const char *)wfc_support.GetParentName(), WFCId, WFCPins.size(), Slices.size());

    // Dump LS
    fprintf(fout, "%sLowspeed Attributes\n", GetIndent(indent+1));
    fprintf(fout, "%s--------------------------------------------------------------------------------------------------------------------------------------------------------- \n", GetIndent(indent+1));
    fprintf(fout, "%s      Pin Name        pgid  DRIVE_MODE      COMPARE_MODE         DIFF_MODE       LOAD_MODE       FUNCTION        SS_CLOCK              INSTRUMENT_MODE    \n", GetIndent(indent+1));
    fprintf(fout, "%s--------------------------------------------------------------------------------------------------------------------------------------------------------- \n", GetIndent(indent+1));
    for (int pinIdx = 0; pinIdx < PinModes.size(); ++pinIdx) {
        if (IsValidPin(pinIdx)) {
            fprintf(fout, "%s%20s%6d  ", GetIndent(indent+1), UTL_GetPinName(pinIdx), pinIdx);
            const UTLPinModeInfoSupport &pinInfo = wfc_support.GetPinModeInfo(pinIdx);
            fprintf(fout, "DRV:%-10s  CMP:%-15s  DIF:%-10s  TRM:%-10s  PF:%-10s   %-20s  EXT_XOR:%-20s\n",
                    (const char *) pinInfo.GetPinModeDriveName(PinModes[pinIdx]->GetPinModeDrive()),
                    (const char *) pinInfo.GetPinModeCompareName(PinModes[pinIdx]->GetPinModeCompare()),
                    (const char *) pinInfo.GetPinModeDiffName(PinModes[pinIdx]->GetPinModeDiff()),
                    (const char *) pinInfo.GetPinModeLoadName(PinModes[pinIdx]->GetPinModeLoad()),
                    GetPinFunctionName(PinModes[pinIdx]->GetPinModeFunction()),
                    UTL_GetPinName(GetClockPin(pinIdx)),
                    (const char *)GetXORModeName((MP_XORModes)(pinInfo.GetInstrumentRow(WFCompilerManager::Instance()->GetHWType(), mp_XORModeFieldId))));
        } // valid pin
    } // all pins
    fprintf(fout, "\n");

    // Dump SrcSyncClocks
    fprintf(fout, "%sSrcSyncClock Pin Pairs (Pinname slot_num(data_channel,clock_channel)\n", GetIndent(indent+1));
    for (int pinIdx2 = 0; pinIdx2 < PinModes.size(); ++pinIdx2) {
        if (IsValidPin(pinIdx2)) {
            std::map<int, std::map<int, std::vector<std::pair<int, int> > > >::const_iterator it3 = SrcSyncClkPinsMap.find(pinIdx2);
            if (it3 != SrcSyncClkPinsMap.end()) {
                fprintf(fout, "%s%20s", GetIndent(indent+1), UTL_GetPinName(it3->first));
                for (std::map<int, std::vector<std::pair<int, int> > >::const_iterator it4 = it3->second.begin(); it4 != it3->second.end(); ++it4) {
                    for (std::vector<std::pair<int, int> >::const_iterator it5 = it4->second.begin(); it5 != it4->second.end(); ++it5) {
                        fprintf(fout, " %2d(%2d,%2d)", it4->first, it5->first, it5->second);
                    }
                }
                fprintf(fout, "\n");
            } // has SSClock
        } // valid pin
    }
    fprintf(fout, "\n");

    // Dump SrcSyncClocks to Data relationship
    fprintf(fout, "%sSrcSyncClock Channels to Data Channels Binding\n", GetIndent(indent+1));
    for (std::map<int, std::map<int, std::vector<int> > >::const_iterator it6 = PerSlotClkToDataLU.begin(); it6 !=  PerSlotClkToDataLU.end(); ++it6) {
        fprintf(fout, "%sSlot = %d\n", GetIndent(indent+1), it6->first);
        const std::map<int, std::vector<int> > &ClkToDataLU = it6->second;
        for (std::map<int, std::vector<int> >::const_iterator it7 = ClkToDataLU.begin(); it7 != ClkToDataLU.end(); ++it7) {
            const std::vector<int> &data_pins = it7->second;
            fprintf(fout, "%sclock_channel = %2d data_channel(s) =", GetIndent(indent+1), it7->first);
            for (std::vector<int>::const_iterator it8 = data_pins.begin(); it8 != data_pins.end(); ++it8) {
                fprintf(fout, " %2d", (*it8));
            }
            fprintf(fout, "\n");
        }
    }
    fprintf(fout, "\n");

    // Dump HS
    for (int slice_index = 0; slice_index < Slices.size(); slice_index++)
        Slices[slice_index] -> DebugDump(wfc_support, fout, indent+1);

    fprintf(fout, "%sEnd of %s::WFCompiler dump for %s (%d), NumPgids %zd, Num Slices %zd\n",
            GetIndent(indent), GetInstrumentName(WFCompilerManager::Instance()->GetHWType(), true), (const char *)wfc_support.GetParentName(), WFCId, WFCPins.size(), Slices.size());

    // return
    return status;
}


int WFCompiler::
GetClockPin(const int data_pin) const {
    if (IsValidPin(data_pin)) {
        return SrcSyncClkPinsLU[data_pin];
    }
    // otherwise
    return -1;
}

const LowSpeedAttr *WFCompiler::
GetPinLSAttr(int pin) const
{
    if ((pin >= 0) && (pin < PinModes.size()))
	return PinModes[pin];
    return NULL;
}


// -------------------------------------------------------------------------------------------
// WFCompiler::IsValidPin (private) returns true for valid mp wfc pins - false otherwise
// -------------------------------------------------------------------------------------------
bool  WFCompiler::
IsValidPin(const int pin) const
{
    if ((pin >= 0) && (pin < WFCPins.size())) {
        return WFCPins[pin];
    }
    // return
    return false;
}


// -------------------------------------------------------------------------------------------
// WFCompiler::ClearPinModeInfo (private) clears all resolved pinmode information
// -------------------------------------------------------------------------------------------
void WFCompiler::
ClearPinModeInfo()
{
    // clear all pinmode info
    SrcSyncClkPinsLU.clear();
    SrcSyncClkPinsMap.clear();
    PerSlotClkToDataLU.clear();
    for (PinModeArray::iterator pmItr(PinModes.begin()); pmItr != PinModes.end(); ++pmItr) {
        if (*pmItr != NULL) {
            delete *pmItr;
        }
    }
    PinModes.clear();
    UTLWFCompilerSupport wfc_support (WFCId);
    NSResourceAllocator *RA = RsrcAllocManager::Instance()->GetResourceAllocator(wfc_support.GetPatternNameSpace().GetID());
    if (RA != NULL)
        RA -> UnsubmitLS(WFCId);
}

// -------------------------------------------------------------------------------
// WFCompiler::ReportXORPartnerPins reports XOR partner pgid for the given pin 
// ------------------------------------------------------------------------------  	

void WFCompiler::
ReportXORPartnerPins(const utl_IPinML& pin, UTL_GENERIC_STRUCT& value)
{
    UTL_MUX_PIN_GROUP_STRUCT& MuxPinGroupStruct = (UTL_MUX_PIN_GROUP_STRUCT&) value;
    int pgid_A = pin.GetPgid();
    for (int ii = 0; ii < XORUsages.size(); ++ii) {
        if ((XORUsages[ii].pgid == pgid_A) && (XORUsages[ii].site == MuxPinGroupStruct.site)) {
	    int pgid_B = XORUsages[ii].partnerPgid;
	    int masterPgid = XORUsages[ii].masterPgid;
	    MuxPinGroupStruct.partnerPinsVector.push_back(UTL_GetPinMFromPgid(pgid_A)); //partnerPinsVector contains input pin and partner pin
	    MuxPinGroupStruct.partnerPinsVector.push_back(UTL_GetPinMFromPgid(pgid_B)); 
	    MuxPinGroupStruct.masterPin = UTL_GetPinMFromPgid(masterPgid);
	    break;
        }  
    }	    
}
// ---------------------------------------------------------------------------
// WFCompilerManager::WFCompilerManager Constructor
// ---------------------------------------------------------------------------
WFCompilerManager::
WFCompilerManager () : HWType (-1), EnableMask(), SyncedSites(), ActiveWFCompiler (NULL)
{
}


// ---------------------------------------------------------------------------
// WFCompilerManager::~WFCompilerManager Destructor
// ---------------------------------------------------------------------------
WFCompilerManager::
~WFCompilerManager ()
{
    ActiveWFCompiler = NULL;
    std::vector< UTL_WaveformLib * >::iterator wfIter;
    for (wfIter = TranslationTables.begin(); wfIter != TranslationTables.end(); wfIter++)
        delete *wfIter;
}


// ---------------------------------------------------------------------------
// WFCompilerManager::Instance Returns pointer to the static 
// WFCompilerManager
// ---------------------------------------------------------------------------
WFCompilerManager* WFCompilerManager::
Instance ()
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


// ---------------------------------------------------------------------------
// GetWFCompiler returns pointer to WFCompiler object given a 
// reference to a UTLWFCompiler object
// ---------------------------------------------------------------------------
//    WFCompiler* GetWFCompiler (UTLTimingResolver &parent); // MP-HELP incomplete

// ---------------------------------------------------------------------------
// WFCompilerManager::GetActiveWFCompiler returns pointer to current
// WFCompiler object in context
// ---------------------------------------------------------------------------
WFCompiler* WFCompilerManager::
GetActiveWFCompiler ()
{
    return ActiveWFCompiler;
}

// ---------------------------------------------------------------------------
// WFCompilerManager::GetWFCompiler returns pointer to a WFCompiler 
// object given a UTL WFCompiler Id
// ---------------------------------------------------------------------------
WFCompiler* WFCompilerManager::
GetWFCompiler (unsigned int wfc_id, bool create)
{
    WFCompiler *ret = NULL;
    if (wfc_id >= 0) {
        if (create) {
            if (wfc_id >= WFCompilers.size ()) {
                WFCompilers.resize (wfc_id + 1, NULL);
            }
            ret = WFCompilers[wfc_id];
            if (ret == NULL) {
                ret = new WFCompiler (wfc_id);
                WFCompilers[wfc_id] = ret;
            }
        }
        if (wfc_id < WFCompilers.size ()) {
            return WFCompilers[wfc_id];
        }
    }
    return ret;
}


// ---------------------------------------------------------------------------
// WFCompilerManager::RemoveWFCompiler remove the given WFCompiler
// ---------------------------------------------------------------------------
void WFCompilerManager::
RemoveWFCompiler (unsigned int wfc_id)
{
    if (wfc_id < WFCompilers.size())
        WFCompilers[wfc_id] = NULL;
}


// ---------------------------------------------------------------------------
// WFCompilerManager::ProcessEvent passes events from UTL_WFCompiler for 
// various stages and task to the physical driver
// ---------------------------------------------------------------------------
void WFCompilerManager::
ProcessEvent (unsigned int wfc_id, const UTL_WFC_EXEC_EVENTS &event, int data1, intptr_t data2)
{
    WFCompiler* wfc_ptr = GetWFCompiler (wfc_id);
    if (wfc_ptr != NULL) {
        ActiveWFCompiler = wfc_ptr;
	wfc_ptr -> ProcessEvent (event, data1, data2);
    }
}


// ---------------------------------------------------------------------------
// Translation table entries
// ---------------------------------------------------------------------------
struct WaveformDefinitions {
    int NumEvents;
    UTL_StateType Events[2];
};

static WaveformDefinitions DriveDefinitions[] = {
    { 1, { UTL_DR_D                      }}
};

static WaveformDefinitions CompareDefinitions[] = {
    { 1, { UTL_DR_OFF                    }},
    { 2, { UTL_DR_OFF,      UTL_CP_D     }}
};


// ---------------------------------------------------------------------------
// WFCompilerManager::Config setup the assigned HwTypeId in the compiler
// manager.  This would also generate the translation tables for MP instrument
// ---------------------------------------------------------------------------
void WFCompilerManager::
Config (unsigned int hwType)
{
    HWType = hwType;
    // generate xlation tables
    GenTranslationTables();
}

// ---------------------------------------------------------------------------
// WFCompilerManager::GenTranslationTables generates the translation tables
// containing all possible event combinations that the MP instrument supports.
// ---------------------------------------------------------------------------
void WFCompilerManager::
GenTranslationTables ()
{
    if (TranslationTables.empty()) {
        TranslationTables.resize (UTL_AllWFTypes, NULL);

        int hwtype = GetHWType ();

        // Create the Drive translation table
        TranslationTables[UTL_DriveWFType] = new UTL_WaveformLib(UTL_DriveWFType);
        int num_drive = sizeof (DriveDefinitions) / sizeof (WaveformDefinitions);
        for (int ii = 0; ii < num_drive; ++ii) {
            UTL_BaseWaveformData *waveform_data = new UTL_BaseWaveformData ();
            if (waveform_data != NULL) {
                waveform_data -> AddEvents (DriveDefinitions[ii].Events, DriveDefinitions[ii].NumEvents);
                TranslationTables[UTL_DriveWFType]->AddWaveform (*waveform_data);
            }
        }
        TranslationTables[UTL_DriveWFType]->SubmitToUnison (hwtype, GetInstrumentName(hwtype, true));

        // Create the Compare translation table
        TranslationTables[UTL_CompareWFType] = new UTL_WaveformLib(UTL_CompareWFType);
        int num_compare = sizeof (CompareDefinitions) / sizeof (WaveformDefinitions);
        for (int ii = 0; ii < num_compare; ++ii) {
            UTL_BaseWaveformData *waveform_data = new UTL_BaseWaveformData ();
            if (waveform_data != NULL) {
                waveform_data -> AddEvents (CompareDefinitions[ii].Events, CompareDefinitions[ii].NumEvents);
                TranslationTables[UTL_CompareWFType]->AddWaveform (*waveform_data);
            }
        }
        TranslationTables[UTL_CompareWFType]->SubmitToUnison (hwtype, GetInstrumentName(hwtype, true));
    }
}


// ---------------------------------------------------------------------------
// WFCompilerManager::GetTranslationTable returns a Translation Table
// ---------------------------------------------------------------------------
const UTL_WaveformLib* WFCompilerManager::
GetTranslationTable(UTL_TableWFType type) const
{
    if ((type == UTL_DriveWFType) || (type == UTL_CompareWFType))
	return TranslationTables[type];

    return NULL;
}


// ---------------------------------------------------------------------------
// WFCompilerManager::GetHWType returns a hardware type for MP1
// ---------------------------------------------------------------------------
int WFCompilerManager::
GetHWType () const
{
    return HWType;
}

// ---------------------------------------------------------------------------
// Reset Site control variables at beginning of WFCompiler::Execute
// ---------------------------------------------------------------------------
void WFCompilerManager::
ResetEnableMask()
{
    EnableMask = LTXC::Core::ResourceManager::Reference().getNullResource();
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    SyncedSites = hwc.getSites();
// cout << "ResetEnableMask: SyncedSites = " << SyncedSites << endl;
}

// ---------------------------------------------------------------------------
// Update active pins in WFCompiler::SetTestPins
// ---------------------------------------------------------------------------
void WFCompilerManager::
UpdateSetActivePins(const LTXC::Core::Resource &res)
{
	// This should only modify the Active sites, leaving all other sites alone
    if (ActiveWFCompiler != NULL) {
        LTXC::Core::ResourceCache wfc_cache(ActiveWFCompiler -> GetWFCRes());
        EnableMask -= wfc_cache;			// remove pins from Active sites
    }
    LTXC::Core::ResourceCache res_cache(res);
    EnableMask += res_cache;			// add pins to Active sites
// cout << "UpdateSetActivePins: EnableMask = " << EnableMask << endl;
}

// ---------------------------------------------------------------------------
// Update compare pin mask in WFCompiler::Execute and DIGITAL.SetCompareMode 
// ---------------------------------------------------------------------------
void WFCompilerManager::
UpdateSetCompareMode(const LTXC::Core::Resource &res, bool ena)
{
    LTXC::Core::ResourceCache res_cache(res);
    if (ena)
        EnableMask += res_cache; 	// Set resources bits
    else
        EnableMask -= res_cache; 	// Reset resources bits
// cout << "UpdateSetCompareMode: EnableMask = " << EnableMask << endl;
}

// ---------------------------------------------------------------------------
// WFCompilerManager::SyncToActiveSites() shuts down pin activities on
// disabled sites/resources and ensures ones on active sites are enabled
// ---------------------------------------------------------------------------
void WFCompilerManager::
SyncToActiveSites ()
{
    using namespace PHX_MP1::SEG1::PAT;
    using namespace LTXC::Core;
    using namespace LTXC::Cosmos;
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    BitMask ActiveSites = hwc.getSites();
    if ((SyncedSites != ActiveSites) && (ActiveWFCompiler != NULL)) {
        Core::Register &reg(hwc.getRegister());
        BitMask add_sites = ActiveSites - SyncedSites;
        BitMask del_sites = SyncedSites - ActiveSites;

        SiteHelper siteHelper;
        LTXC::Core::Resource wfc_res(ActiveWFCompiler -> GetWFCRes());
// cout << "SyncToActiveSites: Active sites " << ActiveSites << ", wfc_res " << wfc_res << endl;
	// Process the deleted site resources
        if (del_sites.any()) {
            siteHelper.changeSites(del_sites); 	// Scope it down before the iterator
//cout << "SyncToActiveSites: Disabling sites " << del_sites << ", wfc_res = " << wfc_res << endl;
            for (SegmentRsrcIter segItr(wfc_res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(PE_CH_DA_PATH_CTL, (PE_CH_DA_PATH_CTL_HOLD_EN_WE | PE_CH_DA_PATH_CTL_HOLD_EN | PE_CH_DA_PATH_CTL_HOLD_DATA_WE | PE_CH_DA_PATH_CTL_HOLD_DATA));
                reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);
            }
        }
	// Process the added site resources
        if (add_sites.any()) {
            siteHelper.changeSites(add_sites); 	// Scope it down before the iterator
// cout << "SyncToActiveSites drive: Enabling sites " << add_sites << ", wfc_res = " << wfc_res << endl;
            for (SegmentRsrcIter segItr(wfc_res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(PE_CH_DA_PATH_CTL, PE_CH_DA_PATH_CTL_HOLD_EN_WE | PE_CH_DA_PATH_CTL_HOLD_DATA_WE);
            }
		// Only enable comparator for (add_res & EnableMask) resources
            wfc_res &= EnableMask;
// cout << "SyncToActiveSites compare: Enabling sites " << add_sites << ", wfc_res = " << wfc_res << endl;
            for (SegmentRsrcIter segItr(wfc_res); !segItr.atEnd(); ++segItr) {
                reg.setResource(*segItr);
                reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE | PIN_STATE_CMP_EN);
            }
        }
	// Update the SyncedSites with ActiveSites
        SyncedSites = ActiveSites;
    }
}

// ---------------------------------------------------------------------------
// WFCompilerManager::DumpTranslationTable() outputs the contents of the 
// translation tables (used for debug purposes).
// ---------------------------------------------------------------------------

static std::string mp_FormatEventString(const char *events)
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

void WFCompilerManager::
DumpTranslationTable(bool is_compare, FILE *fp, int indent)
{
    if (TranslationTables.size() > 1) {
        const UTL_WaveformLib *lib = (is_compare) ? TranslationTables[UTL_CompareWFType] : TranslationTables[UTL_DriveWFType];
        if (lib != NULL) {
            int num_unique = lib -> GetNumWaveforms();
            fprintf(fp, "%s%s TranslationTable for %s has %d unique waveforms\n", GetIndent(indent), GetInstrumentName(GetHWType(), true), is_compare ? "Compare" : "Drive", num_unique);
            for (int ii = 0; ii < num_unique; ii++) {
                const UTL_UniqueWaveform &uwf = (*lib)[ii];
                fprintf(fp, "%sWaveform %d: %s\n", GetIndent(indent+1), ii, mp_FormatEventString(uwf.GetEventString()).c_str());
            }
        }
    }
}

// Returns the Field Id for Instrument mode selection
int WFCompilerManager::
GetXORModeFieldId()
{
    return mp_XORModeFieldId;
}

void WFCompilerManager::
ReportInstrumentModes(const std::vector<int> &hwtypes)
{
    static bool InstrModesReported = false;
    if (InstrModesReported)
        return;

    std::string pmtooltip = "MP1x External XOR control";
    std::vector<std::string> pmvals(NUM_XORMODES);
    int ii;
    
    for (ii = 0; ii < NUM_XORMODES; ii++)
        pmvals[ii] = GetXORModeName(MP_XORModes(ii));
    std::vector<std::string> pmvaltooltips(NUM_XORMODES);
    pmvaltooltips[XOR_DISABLED] = "Disable the MP1x External XOR control.";
    pmvaltooltips[XOR_EN_MAP_A] = "Enable the MP1x External XOR control utilizing MAP A.";
    pmvaltooltips[XOR_EN_MAP_B] = "Enable the MP1x External XOR control utilizing MAP B.";

    std::set<int> hwtypes1;
    for (int ii = 0; ii < hwtypes.size(); ii++)
        hwtypes1.insert(hwtypes[ii]);


    UTLInstrumentModes::AddInstrumentMode("MP1", hwtypes1, "EXT_XOR", mp_XORModeFieldId, pmtooltip, "DISABLED", pmvals, pmvaltooltips);
    InstrModesReported = true;
}
