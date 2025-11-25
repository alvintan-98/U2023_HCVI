// ***************************************************************************** 
// UTL_PatSetupSupport.cpp
// Model support library functions and classes
// ***************************************************************************** 

#include <PatSetup.hxx>

#include <utl_PinML.h>

#include <utl_Expression.h>
#include <TIPattern.hxx>
#include <UTL_TimingResolver.h>
#include "UNO_WaveformTable.h"
#include "PatternGroup.hxx"

#undef TC // This #define in our builds screws up boost
#include <boost/assign/list_of.hpp>
using namespace boost::assign;

using namespace UTL;
using namespace std;

// ***************************************************************************** 
// PinModes support - this should be updated along with any additional
// changes from /vobs/objects/include/user/PatternSetup.h
static const StringS PinModeMuxName[UTL::PMMUX_NOT_DEFINED + 1] = {
    "None",
    "DualPin",
    "QuadPin",
    "Undefined"
};
static const StringS PinModeDiffName[UTL::PMDIF_NOT_DEFINED + 1] = {
    "None",
    "Bidirect",
    "Input",
    "Output",
    "Undefined"
};
static const StringS PinModeDriveName[UTL::PMDRV_NOT_DEFINED + 1] = {
    "Pattern",
    "DriveLow",
    "DriveHigh",
    "DriveOff",
    "DriveOn",
    "Undefined"
};
static const StringS PinModeCompareName[UTL::PMCMP_NOT_DEFINED + 1] = {
    "Pattern",
    "Mask",
    "SrcSync",
    "Undefined"
};
static const StringS PinModeLoadName[UTL::PMLD_NOT_DEFINED + 1] = {
    "ActiveLoad",
    "Off",
    "VTT",
    "HVTT",
    "ResistiveLoad",
    "Undefined"
};
static const StringS PinModeClockName[UTL::PMCLK_NOT_DEFINED + 1] = {
    "T0",
    "C0_Sync",
    "C0_ASync",
    "C1_Sync",
    "C1_ASync",
    "C2_Sync",
    "C2_ASync",
    "C3_Sync",
    "C3_ASync",
    "Undefined"
};
static const StringS PinModeIOTypeName[UTL::PMIO_NOT_DEFINED + 1] = {
    "IOUnidirect",
    "IOBidirect",
    "Undefined"
};

// ***************************************************************************** 

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ***************************************************************************** 
// ***************************************************************************** 
// ***************************************************************************** 
// New class structures. These will persist
// ***************************************************************************** 
// ***************************************************************************** 
// ***************************************************************************** 

// ***************************************************************************** 

#define PATSETUP_ID_MASK	0x000001FF
#define PATSETUP_ID_SHIFT	0
#define PMROW_MASK		0x001FFE00
#define PMROW_SHIFT		9
#define PMSUBROW_MASK		0xFFE00000
#define PMSUBROW_SHIFT		21
#define CCELL_MASK		0x001FFE00
#define CCELL_SHIFT		9
#define CCELL_PIN_MASK		0xFFE00000
#define CCELL_PIN_SHIFT		21
#define WFCGROUP_MASK		0x001FFE00
#define WFCGROUP_SHIFT		9
#define WFCGROUP_SLICE_MASK	0xFFE00000
#define WFCGROUP_SLICE_SHIFT	21

// 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
// -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --
// [ PinMode SubRow Index      ] [ PinMode Row Index         ] [ PatSetup ID                     ]    UTLPinModeInfoSupport Identifier
// [ Pin Number          ] [ Composite Cell Index            ] [ PatSetup ID                     ]    UTLCCellSupport Identifier
// [ Digital Slice Index ] [ WFCGroup Index                  ] [ PatSetup ID                     ]    UTLWFCGroupSupport Identifier
// [ Spare                                                   ] [ PatSetup ID                     ]    UTLWFCompilerSupport Identifier
//
// The UTLBaseWrapper class stores a different type for each of these objects, stores any DUT pin identifier needed for 
// the context. All of these objects refer to the EVO_PatSetup class and the UTL_TimingResolver class. The additional
// information is used to find the specific instance of the data.

inline EVO_PatSetup *utl_GetPatSetup(unsigned int id)
{
	EVO_PatSetup *ptr = (EVO_PatSetup *)EV_CURTP -> GetPatSetup(id & PATSETUP_ID_MASK);
	return ptr;
}

// ---------------------------------------------------------------------------
static inline EVM_PinModesRow *utl_GetPinModesRow(unsigned int id)
{
        EVO_PatSetup *setup = utl_GetPatSetup(id);
        if (!setup) return 0;

        unsigned int row = (id & PMROW_MASK);
        unsigned int sub = (id & PMSUBROW_MASK);
	return setup->GetPinModesRow((row != PMROW_MASK ? row >> PMROW_SHIFT : -1),
                                     (sub != PMSUBROW_MASK ? sub >> PMSUBROW_SHIFT : -1));
}

// ---------------------------------------------------------------------------

static int utl_LastPatSetupId = -1;
static EVO_PatSetup *utl_PatSetupCache = NULL;
static UTL_TimingResolver *utl_TimingResolverCache = NULL;

inline UTL_TimingResolver *utl_GetResolver(unsigned int id)
{
	if ((id & PATSETUP_ID_MASK) != utl_LastPatSetupId) {
		EVO_PatSetup *setup = (EVO_PatSetup *)EV_CURTP -> GetPatSetup(id & PATSETUP_ID_MASK);
		utl_PatSetupCache = setup;
		utl_TimingResolverCache = (setup != NULL) ? setup -> GetTimingResolver() : NULL;
		utl_LastPatSetupId = id & PATSETUP_ID_MASK;
	}
	return utl_TimingResolverCache;
}

inline int utl_getPinIndexFromPgid(unsigned int id, unsigned int pgid)
{
    static int last_index = -1;
    if ((id & PATSETUP_ID_MASK) != utl_LastPatSetupId) {
        // should never happen, utl_GetResolver should be called before this function
        utl_PatSetupCache = (EVO_PatSetup *)EV_CURTP -> GetPatSetup(id & PATSETUP_ID_MASK);
    }
    if (!utl_PatSetupCache)
        UTL_ReportError (UTL_ERR_INTERNAL, "utl_GetPinIndexFromPgid Error, PatSetup not found."); // should never happen
    EV_Pgid setupPgid = utl_PatSetupCache->GetPatSetupPgid();
    int num_setup_pins = 0;
    int *setup_pin_list = setupPgid.GetPinList (num_setup_pins);  // List of pins under current timing resolver
    //
    // First check the results of the last lookup to see if it contains the pgid that we are looking for
    if ((last_index < 0) || (last_index >= num_setup_pins) || (setup_pin_list[last_index] != pgid)) // performance optimization
    {
        int* found_index = std::find(setup_pin_list, setup_pin_list+num_setup_pins, pgid);
        if (found_index != (setup_pin_list+num_setup_pins))
            last_index = (found_index - setup_pin_list);
        else 
            last_index = -1;
    }
    if (last_index < 0)
        UTL_ReportError (UTL_ERR_INTERNAL, "utl_GetPinIndexFromPgid Error, pin was not found in pattern setup."); // should never happen
    else if (last_index > 4095) // this will overflow our CCell ID
        UTL_ReportError (UTL_ERR_INTERNAL, "utl_GetPinIndexFromPgid Error, more than 4095 digital pins in a pattern setup.");
    return (last_index);
}

inline int utl_getPgidFromPinIndex(unsigned int id, unsigned int pinIndex)
{
    if ((id & PATSETUP_ID_MASK) != utl_LastPatSetupId) {
        // should never happen, utl_GetResolver should be called before this function
        utl_PatSetupCache = (EVO_PatSetup *)EV_CURTP -> GetPatSetup(id & PATSETUP_ID_MASK);
    }
    if (!utl_PatSetupCache)
        UTL_ReportError (UTL_ERR_INTERNAL, "utl_getPgidFromPinIndex Error, PatSetup not found."); // should never happen

    EV_Pgid setupPgid = utl_PatSetupCache->GetPatSetupPgid();
    return setupPgid.GetPin(pinIndex);
}

// ---------------------------------------------------------------------------

inline const UTL_TRGroup *utl_GetTRGroup(unsigned int id)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(id);
	if (wfcomp != NULL)
		return wfcomp -> GetTRGroup((id & WFCGROUP_MASK) >> WFCGROUP_SHIFT, (id & WFCGROUP_SLICE_MASK) >> WFCGROUP_SLICE_SHIFT);
	return NULL;
}

// ---------------------------------------------------------------------------

const UTL_CompositeCell *utl_GetCCell(unsigned int id)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(id);
	if (wfcomp != NULL)
        {
            int pgid = utl_getPgidFromPinIndex(id, (id & CCELL_PIN_MASK) >> CCELL_PIN_SHIFT);
            return &(wfcomp -> GetCompositeCell(pgid, (id & CCELL_MASK) >> CCELL_SHIFT));
        }
	return NULL;
}

const UTL_CompositeCell *utl_GetCCell(int pin, unsigned int id)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(id);
	if (wfcomp != NULL)
        {
            return &(wfcomp -> GetCompositeCell(pin, (id & CCELL_MASK) >> CCELL_SHIFT));
        }
	return NULL;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ***************************************************************************** 
// UTLPinModeInfoSupport class

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

UTLPinModeInfoSupport::UTLPinModeInfoSupport() : UTLBaseWrapper(UTLBaseWrapper::WFC_PIN_MODE)
{
}

// ---------------------------------------------------------------------------

UTLPinModeInfoSupport::UTLPinModeInfoSupport(const unsigned int pmId) : UTLBaseWrapper(UTLBaseWrapper::WFC_PIN_MODE, pmId)
{
}

// ---------------------------------------------------------------------------

UTLPinModeInfoSupport::UTLPinModeInfoSupport(const UTLPinModeInfoSupport& ot) : UTLBaseWrapper(ot)
{
}

// ---------------------------------------------------------------------------

UTLPinModeInfoSupport& UTLPinModeInfoSupport::operator=(const UTLPinModeInfoSupport& ot)
{
	SetID(ot.GetID());
	return *this;
}

// ---------------------------------------------------------------------------

UTLPinModeInfoSupport::~UTLPinModeInfoSupport()
{
}

// ---------------------------------------------------------------------------

void UTLPinModeInfoSupport::GetPinModeRowIndex(int& rowIndex, int& subRowIndex) const
{
	rowIndex = -1;
	subRowIndex = -1;
	if (Valid()) {
		unsigned int id = GetID();
		if ((id & PMROW_MASK) != PMROW_MASK)
			rowIndex = (id & PMROW_MASK) >> PMROW_SHIFT;
		if ((id & PMSUBROW_MASK) != PMSUBROW_MASK)
			subRowIndex = (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT;
	}
}

// ---------------------------------------------------------------------------

int UTLPinModeInfoSupport::GetNumSubRows() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		return setup -> GetNumPinModesSubRows(row_index);
	}
	return 0;
}

// ---------------------------------------------------------------------------

UTLPinModeInfoSupport UTLPinModeInfoSupport::GetPinModeSubRow(int subRowIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		unsigned int config = id | PMSUBROW_MASK;
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, subRowIdx);
		if (row != NULL)
			config = (config & ~PMSUBROW_MASK) | (subRowIdx << PMSUBROW_SHIFT);
		return UTLPinModeInfoSupport(id);
	}
	return UTLPinModeInfoSupport();
}

// ---------------------------------------------------------------------------

const UTL::PinML UTLPinModeInfoSupport::GetPinModeRowPins() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			int pgid = (int)(row -> GetPgid());
			return UTL_GetPinMLFromPgid(pgid);
		}
	}
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

UTL::PINMODE_MUX UTLPinModeInfoSupport::GetMuxMode() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			evPM_pin_mux_t mux = row -> GetMux();
			switch(mux) {
				case EVPM_MuxNone:	return UTL::PMMUX_NONE;
				case EVPM_MuxDualPin:	return UTL::PMMUX_DUAL;
				case EVPM_MuxQuadPin:	return UTL::PMMUX_QUAD;
				default:
				break;
			}
		}
	}
	return UTL::PMMUX_NOT_DEFINED;
}

// ---------------------------------------------------------------------------

UTL::PINMODE_DIFF UTLPinModeInfoSupport::GetDiffMode() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			evPM_pin_diff_t diff = row -> GetDiff();
			switch(diff) {
				case EVPM_DiffNorm:		return UTL::PMDIF_NONE;
				case EVPM_DiffIn:		return UTL::PMDIF_IN;
				case EVPM_DiffOut:		return UTL::PMDIF_OUT;
				case EVPM_DiffBidirect:		return UTL::PMDIF_BIDIRECT;
				break;
				default:
				break;
			}
		}
	}
	return UTL::PMDIF_NOT_DEFINED;
}

// ---------------------------------------------------------------------------

UTL::PINMODE_DRIVE UTLPinModeInfoSupport::GetDriveMode() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			evPM_pin_drive_t drive = row -> GetDrive();
			switch(drive) {
				case EVPM_DriveNorm:			return UTL::PMDRV_PATTERN;
				case EVPM_DriveLow:			return UTL::PMDRV_LOW;
				case EVPM_DriveHigh:			return UTL::PMDRV_HIGH;
                case EVPM_DriveOff:			return UTL::PMDRV_OFF;
                case EVPM_DriveOn:			return UTL::PMDRV_ON;
				default:
				break;
			}
		}
	}
	return UTL::PMDRV_NOT_DEFINED;
}

// ---------------------------------------------------------------------------

UTL::PINMODE_COMPARE UTLPinModeInfoSupport::GetCompareMode() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			evPM_pin_compare_t comp = row -> GetCompare();
			switch(comp) {
				case EVPM_CompareNorm:		return UTL::PMCMP_PATTERN;
				case EVPM_CompareMask:		return UTL::PMCMP_MASK;
				case EVPM_SourceSyncDDR:	return UTL::PMCMP_SRC_SYNC;
				default:
				break;
			}
		}
	}
	return UTL::PMCMP_NOT_DEFINED;
}

// ---------------------------------------------------------------------------

UTL::PINMODE_LOAD UTLPinModeInfoSupport::GetLoadMode() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			evPM_pin_termination_t load = row -> GetTermination();
			switch(load) {
				case EVPM_TerminationActiveLoad:		return UTL::PMLD_ACTIVE_LOAD;
				case EVPM_TerminationLoadOff:		return UTL::PMLD_OFF;
				case EVPM_TerminationVTT:		return UTL::PMLD_VTT;
				case EVPM_TerminationHVTT:		return UTL::PMLD_HVTT;
				case EVPM_TerminationRLV:		return UTL::PMLD_RLOAD;
				default:
				break;
			}
		}
	}
	return UTL::PMLD_NOT_DEFINED;
}

// ---------------------------------------------------------------------------

UTL::PINMODE_CLOCK UTLPinModeInfoSupport::GetClockMode() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			evPM_pin_clock_source clock = row -> GetClockSource ();
			switch (clock)
			{
				case EVPM_T0_Clock:    return UTL::PMCLK_T0;
				case EVPM_C0_Slave:    return UTL::PMCLK_C0_SYNC;
				case EVPM_C0_FreeRun:  return UTL::PMCLK_C0_ASYNC;
				case EVPM_C1_Slave:    return UTL::PMCLK_C1_SYNC;
				case EVPM_C1_FreeRun:  return UTL::PMCLK_C1_ASYNC;
				case EVPM_C2_Slave:    return UTL::PMCLK_C2_SYNC;
				case EVPM_C2_FreeRun:  return UTL::PMCLK_C2_ASYNC;
				case EVPM_C3_Slave:    return UTL::PMCLK_C3_SYNC;
				case EVPM_C3_FreeRun:  return UTL::PMCLK_C3_ASYNC;
				default:               break;
			}
		}
	}
	return UTL::PMCLK_NOT_DEFINED;
}

const UTL::PinML UTLPinModeInfoSupport::GetSrcSyncClockPin() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		unsigned int id = GetID();
		int row_index = ((id & PMROW_MASK) != PMROW_MASK) ? (id & PMROW_MASK) >> PMROW_SHIFT : -1;
		int sub_index = ((id & PMSUBROW_MASK) != PMSUBROW_MASK) ? (id & PMSUBROW_MASK) >> PMSUBROW_SHIFT : -1;
		EVM_PinModesRow *row = setup -> GetPinModesRow(row_index, sub_index);
		if (row != NULL) {
			int pgid = (int)(row -> GetSourceSyncClkPin());
			return UTL_GetPinMLFromPgid(pgid);
		}
	}
	return UTL_VOID;
}

StringS UTLPinModeInfoSupport::GetInstrumentRow(const std::string &instrField) const
{
        const EVM_PinModesRow *row = utl_GetPinModesRow(GetID());
        if (row) {
                std::string val;
                val = row->GetInstrModeValue(instrField);
                if (!val.empty())
                        return val.c_str();
        }

        return UTL_VOID;
}

// ---------------------------------------------------------------------------

int UTLPinModeInfoSupport::GetInstrumentRow(int hwType, int fieldId) const
{
        const EVM_PinModesRow *row = utl_GetPinModesRow(GetID());
        return (row ? row->GetInstrModeValue(hwType, fieldId) : -1);
}

// ---------------------------------------------------------------------------

const UTL::StringS& UTLPinModeInfoSupport::GetPinModeMuxName(const UTL::PINMODE_MUX mux)
{
	return PinModeMuxName[mux];
}

// ---------------------------------------------------------------------------

const UTL::StringS& UTLPinModeInfoSupport::GetPinModeDiffName(const UTL::PINMODE_DIFF diff)
{
	return PinModeDiffName[diff];
}

// ---------------------------------------------------------------------------

const UTL::StringS& UTLPinModeInfoSupport::GetPinModeDriveName(const UTL::PINMODE_DRIVE drv)
{
	return PinModeDriveName[drv];
}

// ---------------------------------------------------------------------------

const UTL::StringS& UTLPinModeInfoSupport::GetPinModeCompareName(const UTL::PINMODE_COMPARE cmp)
{
	return PinModeCompareName[cmp];
}

// ---------------------------------------------------------------------------

const UTL::StringS& UTLPinModeInfoSupport::GetPinModeLoadName(const UTL::PINMODE_LOAD ld)
{
	return PinModeLoadName[ld];
}

// ---------------------------------------------------------------------------

const UTL::StringS& UTLPinModeInfoSupport::GetPinModeClockName(const UTL::PINMODE_CLOCK clk)
{
	return PinModeClockName[clk];
}

// ---------------------------------------------------------------------------

const UTL::StringS& UTLPinModeInfoSupport::GetPinModeIOTypeName(const UTL::PINMODE_IOTYPE iotype)
{
	return PinModeIOTypeName[iotype];
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ***************************************************************************** 
// UTLCCellSupport class

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

UTLCCellSupport::UTLCCellSupport() : UTLBaseWrapper(UTLBaseWrapper::WFC_COMP_CELL)
{
}

// ---------------------------------------------------------------------------

UTLCCellSupport::UTLCCellSupport(const unsigned int cCellId) : UTLBaseWrapper(UTLBaseWrapper::WFC_COMP_CELL, cCellId)
{
}

// ---------------------------------------------------------------------------

UTLCCellSupport::UTLCCellSupport(const unsigned int cCellId, int pin) : UTLBaseWrapper(UTLBaseWrapper::WFC_COMP_CELL2, cCellId, pin)
{
}

// ---------------------------------------------------------------------------

UTLCCellSupport::UTLCCellSupport(const UTLCCellSupport& ot) : UTLBaseWrapper(ot)
{
}

// ---------------------------------------------------------------------------

UTLCCellSupport& UTLCCellSupport::operator=(const UTLCCellSupport& ot)
{
	SetID(ot.GetID());
	return *this;
}

// ---------------------------------------------------------------------------

UTLCCellSupport::~UTLCCellSupport()
{
}

// ---------------------------------------------------------------------------

UTL::StringS UTLCCellSupport::GetWFCellName() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL) {
		int timing_id = ccell -> GetTimingId();
		if (timing_id >= 0) {
			const UNO_WaveformRow *wfrow = EV_CURTP -> GetWaveformRowObject(timing_id);
			const char *row_name = (wfrow != NULL) ? wfrow -> GetRowName() : NULL;
			if (wfrow != NULL) {
				char buff[1024];
				if ((row_name != NULL) && (strlen(row_name) > 0))
					sprintf(buff, "%s.%s", wfrow -> GetWaveformTable().GetName(), row_name);
				else
					sprintf(buff, "%s[%d]", wfrow -> GetWaveformTable().GetName(), wfrow -> GetUid());
				return buff;
			}
		}
	}
	return "";
}

// ---------------------------------------------------------------------------

UTLGCellSupport UTLCCellSupport::GetGCell() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL)
		return UTLGCellSupport(ccell -> GetGCellId());
	return UTLGCellSupport();
}

// ---------------------------------------------------------------------------

int UTLCCellSupport::GetWFCGroupIndex() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL)
		return ccell -> GetGroupId();
	return -1;
}

// ---------------------------------------------------------------------------

UTLCCellSupport::UCellAliasInfoStruct UTLCCellSupport::GetAliasInfo() const
{
        EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
        EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	UTLCCellSupport::UCellAliasInfoStruct as;
        if ((ccell != NULL) && (pg != NULL)) {
                int pin = utl_getPgidFromPinIndex(GetID(), (GetID() & CCELL_PIN_MASK) >> CCELL_PIN_SHIFT);
                const UNO_AliasMap *amap = pg -> GetAliasMap(pin);
		if (amap != NULL) {
			as.AliasId = ccell -> GetAliasId();
			as.AliasGroupId = ccell -> GetAliasGroupId();
			as.WFRowId = ccell -> GetTimingId();
			as.Alias = ccell -> GetAlias();
			as.AliasData = amap -> GetAliasData(as.Alias);
			as.AliasDirection = AM_DIR_UNDEF;
			switch(amap -> GetAliasDirection(as.Alias)) {
				case UNAM_DIR_INPUT:
					as.AliasDirection = AM_DIR_INPUT;
					break;
				case UNAM_DIR_OUTPUT:
					as.AliasDirection = AM_DIR_OUTPUT;
					break;
				case UNAM_DIR_MASK:
					as.AliasDirection = AM_DIR_MASK;
					break;
				case UNAM_DIR_BOTH:
					as.AliasDirection = AM_DIR_BOTH;
					break;
				default:
					break;
			}
			as.AliasSource = AM_SOURCE_UNDEF;
			switch(amap -> GetAliasSource(as.Alias)) {
				case UNAM_SOURCE_PAT:
					as.AliasSource = AM_SOURCE_PAT;
					break;
				case UNAM_SOURCE_REGSEND:
				case UNAM_SOURCE_REGSEND_I:
					as.AliasSource = AM_SOURCE_REGSEND;
					break;
				case UNAM_SOURCE_DSPSEND:
					as.AliasSource = AM_SOURCE_DSPSEND;
					break;
				case UNAM_SOURCE_PREV:
					as.AliasSource = AM_SOURCE_PREV;
					break;
			}
			EVP_GCellID gcell(ccell -> GetGCellId());
			as.IsKap = (gcell.GetGCellType().IsKeepAlive()) ? true : false;
			as.IsScan = (gcell.GetGCellType().GetTypeContent() == EVP_ScanId) ? true : false;
			return as;
		}
	}
	as.AliasId = 0;
	as.AliasGroupId = 0;
	as.AliasData = 0;
	as.AliasDirection = AM_DIR_UNDEF;
	as.AliasSource = AM_SOURCE_UNDEF;
	as.IsScan = false;
	as.IsKap = false;
	return as;
}

// ---------------------------------------------------------------------------

const char UTLCCellSupport::GetAlias() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL)
		return ccell -> GetAlias();
	return char(0);
}

// ---------------------------------------------------------------------------

int UTLCCellSupport::GetAliasId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL)
		return ccell -> GetAliasId();
 	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCellSupport::GetAliasGroupId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL)
		return ccell -> GetAliasGroupId();
	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCellSupport::GetWFRowId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL)
		return ccell -> GetTimingId();
	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCellSupport::GetPinModeRowId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL)
		return ccell -> GetLowSpeedId();
	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCellSupport::GetWaveformInfo(const UTL_TableWFType wftype, std::vector<std::pair<UTL_StateType, UTL::Expression> >& events) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL) {
		std::vector<std::pair<UTL_StateType, const Expr *> > ievents;
		int num_tr = ccell -> GetWaveformInfo(wftype, ievents);
		events.resize(num_tr);
		for (int ii = 0; ii < num_tr; ii++) {
			const Expr *ee = ievents[ii].second;
			if (ee != NULL)
				events[ii] = make_pair(ievents[ii].first, ObtainUTLExpression((Expr *)ee));
			else
				events[ii] = make_pair(ievents[ii].first, UTL::Expression());
		}
		return num_tr;
	}
	return 0;
}

// ---------------------------------------------------------------------------

int UTLCCellSupport::GetTranslationTableId(const UTL_TableWFType wftype, int hwType, const char *user_name) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	if (ccell != NULL) {
		std::vector<std::pair<UTL_StateType, const Expr *> > ievents;
		int num_events = ccell -> GetWaveformInfo(wftype, ievents);
            	if (num_events > 0) {
                	char buff[4096];
                	for (int ii = 0; ii < num_events; ii++)
                    		buff[ii] = char(ievents[ii].first);
                	buff[num_events] = '\0';
       			EV_WaveformValidate &WFV = (wftype == UTL_CompareWFType) ? EV_CURTP -> GetCompareWFValidate() : EV_CURTP -> GetDriveWFValidate();
                	return WFV.GetHWTypeData(WFV.FindWaveform(buff), WFV.GetHardwareIndex(hwType, user_name));
		}
	}
	return -1;
}

// ---------------------------------------------------------------------------

bool UTLCCellSupport::IsCompatible(const UTLCCellSupport& ot) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	const UTL_CompositeCell *ot_ccell = utl_GetCCell(ot.GetID());
	if ((ccell != NULL) && (ot_ccell != NULL)) {
		if (ccell -> GetGroupId() == ot_ccell -> GetGroupId()) {
			int timing_id = ccell -> GetTimingId();
			int ot_timing_id = ot_ccell -> GetTimingId();
			if (timing_id == ot_timing_id)
				return true;
			const UNO_WaveformRow *wfrow = EV_CURTP -> GetWaveformRowObject(timing_id);
			const UNO_WaveformRow *ot_wfrow = EV_CURTP -> GetWaveformRowObject(ot_timing_id);
			if ((wfrow != NULL) && (ot_wfrow != NULL) && wfrow -> Compare(*ot_wfrow))
				return true;
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

bool UTLCCellSupport::IsSameWFCells(const UTLCCellSupport& ot) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetID());
	const UTL_CompositeCell *ot_ccell = utl_GetCCell(ot.GetID());
	if ((ccell != NULL) && (ot_ccell != NULL)) {
		int timing_id = ccell -> GetTimingId();
		int ot_timing_id = ot_ccell -> GetTimingId();
		if ((timing_id >= 0) && (ot_timing_id >= 0))
			return timing_id == ot_timing_id;
	}
	return false;
}

// ---------------------------------------------------------------------------

bool UTLCCellSupport::WFCellsCompatible(int wf_rowid1, int wf_rowid2)
{
	if (wf_rowid1 == wf_rowid2)
		return true;
	const UNO_WaveformRow *wfrow = EV_CURTP -> GetWaveformRowObject(wf_rowid1);
	const UNO_WaveformRow *ot_wfrow = EV_CURTP -> GetWaveformRowObject(wf_rowid2);
	if ((wfrow != NULL) && (ot_wfrow != NULL) && wfrow -> Compare(*ot_wfrow))
		return true;
	return false;
}


//======================================================================================================================================

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ***************************************************************************** 
// UTLCCell2Support class

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

UTLCCell2Support::UTLCCell2Support()
{
}

// ---------------------------------------------------------------------------

UTLCCell2Support::UTLCCell2Support(int pin, const unsigned int cCellId) : UTLCCellSupport(cCellId, pin)
{
}

// ---------------------------------------------------------------------------

UTLCCell2Support::UTLCCell2Support(const UTLCCell2Support& ot) : UTLCCellSupport(ot.GetID(), ot.GetPin())
{
}

// ---------------------------------------------------------------------------

UTLCCell2Support& UTLCCell2Support::operator=(const UTLCCell2Support& ot)
{
        SetID(ot.GetID());
        SetPin(ot.GetPin());
	return *this;
}

// ---------------------------------------------------------------------------

UTLCCell2Support::~UTLCCell2Support()
{
}

// ---------------------------------------------------------------------------

UTL::StringS UTLCCell2Support::GetWFCellName() const
{
        const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL) {
		int timing_id = ccell -> GetTimingId();
		if (timing_id >= 0) {
			const UNO_WaveformRow *wfrow = EV_CURTP -> GetWaveformRowObject(timing_id);
			const char *row_name = (wfrow != NULL) ? wfrow -> GetRowName() : NULL;
			if (wfrow != NULL) {
				char buff[1024];
				if ((row_name != NULL) && (strlen(row_name) > 0))
					sprintf(buff, "%s.%s", wfrow -> GetWaveformTable().GetName(), row_name);
				else
					sprintf(buff, "%s[%d]", wfrow -> GetWaveformTable().GetName(), wfrow -> GetUid());
				return buff;
			}
		}
	}
	return "";
}

// ---------------------------------------------------------------------------

UTLGCellSupport UTLCCell2Support::GetGCell() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL)
		return UTLGCellSupport(ccell -> GetGCellId());
	return UTLGCellSupport();
}

// ---------------------------------------------------------------------------

int UTLCCell2Support::GetWFCGroupIndex() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL)
		return ccell -> GetGroupId();
	return -1;
}

// ---------------------------------------------------------------------------

UTLCCell2Support::UCellAliasInfoStruct UTLCCell2Support::GetAliasInfo() const
{
        EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
        EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	UTLCCell2Support::UCellAliasInfoStruct as;
        if ((ccell != NULL) && (pg != NULL)) {
                int pin = GetPin();
                const UNO_AliasMap *amap = pg -> GetAliasMap(pin);
		if (amap != NULL) {
			as.AliasId = ccell -> GetAliasId();
			as.AliasGroupId = ccell -> GetAliasGroupId();
			as.WFRowId = ccell -> GetTimingId();
			as.Alias = ccell -> GetAlias();
			as.AliasData = amap -> GetAliasData(as.Alias);
			as.AliasDirection = AM_DIR_UNDEF;
			switch(amap -> GetAliasDirection(as.Alias)) {
				case UNAM_DIR_INPUT:
					as.AliasDirection = AM_DIR_INPUT;
					break;
				case UNAM_DIR_OUTPUT:
					as.AliasDirection = AM_DIR_OUTPUT;
					break;
				case UNAM_DIR_MASK:
					as.AliasDirection = AM_DIR_MASK;
					break;
				case UNAM_DIR_BOTH:
					as.AliasDirection = AM_DIR_BOTH;
					break;
				default:
					break;
			}
			as.AliasSource = AM_SOURCE_UNDEF;
			switch(amap -> GetAliasSource(as.Alias)) {
				case UNAM_SOURCE_PAT:
					as.AliasSource = AM_SOURCE_PAT;
					break;
				case UNAM_SOURCE_REGSEND:
				case UNAM_SOURCE_REGSEND_I:
					as.AliasSource = AM_SOURCE_REGSEND;
					break;
				case UNAM_SOURCE_DSPSEND:
					as.AliasSource = AM_SOURCE_DSPSEND;
					break;
				case UNAM_SOURCE_PREV:
					as.AliasSource = AM_SOURCE_PREV;
					break;
			}
			EVP_GCellID gcell(ccell -> GetGCellId());
			as.IsKap = (gcell.GetGCellType().IsKeepAlive()) ? true : false;
			as.IsScan = (gcell.GetGCellType().GetTypeContent() == EVP_ScanId) ? true : false;
			return as;
		}
	}
	as.AliasId = 0;
	as.AliasGroupId = 0;
	as.AliasData = 0;
	as.AliasDirection = AM_DIR_UNDEF;
	as.AliasSource = AM_SOURCE_UNDEF;
	as.IsScan = false;
	as.IsKap = false;
	return as;
}

// ---------------------------------------------------------------------------

const char UTLCCell2Support::GetAlias() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL)
		return ccell -> GetAlias();
	return char(0);
}

// ---------------------------------------------------------------------------

int UTLCCell2Support::GetAliasId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL)
		return ccell -> GetAliasId();
 	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCell2Support::GetAliasGroupId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL)
		return ccell -> GetAliasGroupId();
	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCell2Support::GetWFRowId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL)
		return ccell -> GetTimingId();
	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCell2Support::GetPinModeRowId() const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL)
		return ccell -> GetLowSpeedId();
	return -1;
}

// ---------------------------------------------------------------------------

int UTLCCell2Support::GetWaveformInfo(const UTL_TableWFType wftype, std::vector<std::pair<UTL_StateType, UTL::Expression> >& events) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL) {
		std::vector<std::pair<UTL_StateType, const Expr *> > ievents;
		int num_tr = ccell -> GetWaveformInfo(wftype, ievents);
		events.resize(num_tr);
		for (int ii = 0; ii < num_tr; ii++) {
			const Expr *ee = ievents[ii].second;
			if (ee != NULL)
				events[ii] = make_pair(ievents[ii].first, ObtainUTLExpression((Expr *)ee));
			else
				events[ii] = make_pair(ievents[ii].first, UTL::Expression());
		}
		return num_tr;
	}
	return 0;
}

// ---------------------------------------------------------------------------

int UTLCCell2Support::GetTranslationTableId(const UTL_TableWFType wftype, int hwType, const char *user_name) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	if (ccell != NULL) {
		std::vector<std::pair<UTL_StateType, const Expr *> > ievents;
		int num_events = ccell -> GetWaveformInfo(wftype, ievents);
            	if (num_events > 0) {
                	char buff[4096];
                	for (int ii = 0; ii < num_events; ii++)
                    		buff[ii] = char(ievents[ii].first);
                	buff[num_events] = '\0';
       			EV_WaveformValidate &WFV = (wftype == UTL_CompareWFType) ? EV_CURTP -> GetCompareWFValidate() : EV_CURTP -> GetDriveWFValidate();
                	return WFV.GetHWTypeData(WFV.FindWaveform(buff), WFV.GetHardwareIndex(hwType, user_name));
		}
	}
	return -1;
}

// ---------------------------------------------------------------------------

bool UTLCCell2Support::IsCompatible(const UTLCCell2Support& ot) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	const UTL_CompositeCell *ot_ccell = utl_GetCCell(ot.GetPin(), ot.GetID());
	if ((ccell != NULL) && (ot_ccell != NULL)) {
		if (ccell -> GetGroupId() == ot_ccell -> GetGroupId()) {
			int timing_id = ccell -> GetTimingId();
			int ot_timing_id = ot_ccell -> GetTimingId();
			if (timing_id == ot_timing_id)
				return true;
			const UNO_WaveformRow *wfrow = EV_CURTP -> GetWaveformRowObject(timing_id);
			const UNO_WaveformRow *ot_wfrow = EV_CURTP -> GetWaveformRowObject(ot_timing_id);
			if ((wfrow != NULL) && (ot_wfrow != NULL) && wfrow -> Compare(*ot_wfrow))
				return true;
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

bool UTLCCell2Support::IsSameWFCells(const UTLCCell2Support& ot) const
{
	const UTL_CompositeCell *ccell = utl_GetCCell(GetPin(), GetID());
	const UTL_CompositeCell *ot_ccell = utl_GetCCell(ot.GetPin(), ot.GetID());
	if ((ccell != NULL) && (ot_ccell != NULL)) {
		int timing_id = ccell -> GetTimingId();
		int ot_timing_id = ot_ccell -> GetTimingId();
		if ((timing_id >= 0) && (ot_timing_id >= 0))
			return timing_id == ot_timing_id;
	}
	return false;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ***************************************************************************** 
// UTLWFCGroupSupport class

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

UTLWFCGroupSupport::UTLWFCGroupSupport() : UTLBaseWrapper(UTLBaseWrapper::WFC_WFT_GROUP)
{
}

// ---------------------------------------------------------------------------

UTLWFCGroupSupport::UTLWFCGroupSupport(const unsigned int wfcGrpId) : UTLBaseWrapper(UTLBaseWrapper::WFC_WFT_GROUP, wfcGrpId)
{
}

// ---------------------------------------------------------------------------

UTLWFCGroupSupport::UTLWFCGroupSupport(const UTLWFCGroupSupport& ot) : UTLBaseWrapper(ot)
{
}

// ---------------------------------------------------------------------------

UTLWFCGroupSupport& UTLWFCGroupSupport::operator=(const UTLWFCGroupSupport& ot)
{
	SetID(ot.GetID());
	return *this;
}

// ---------------------------------------------------------------------------

UTLWFCGroupSupport::~UTLWFCGroupSupport()
{
}

// ---------------------------------------------------------------------------

const UTL::PinML UTLWFCGroupSupport::GetPins() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		int slice_index = (GetID() & WFCGROUP_SLICE_MASK) >> WFCGROUP_SLICE_SHIFT;
		EV_Pgid pins = group -> GetTimingResolver() -> GetSlicePins(slice_index);
		return UTL_GetPinMLFromPgid((int)pins);
	}
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetDomainId() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		int slice_index = (GetID() & WFCGROUP_SLICE_MASK) >> WFCGROUP_SLICE_SHIFT;
		int data_ratio;
		return group -> GetTimingResolver() -> GetSliceInfo(slice_index, data_ratio);
	}
	return 0;
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetPeriodRatio() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	EVO_PatSetup *setup =  (group != NULL) ? group -> GetPatSetup() : NULL;
	EVP_PatternGroup *pg = (setup != NULL) ? setup -> GetCpgid().GetPatternGroup() : NULL;
	if (pg != NULL) {
		int slice_index = (GetID() & WFCGROUP_SLICE_MASK) >> WFCGROUP_SLICE_SHIFT;
		int data_ratio;
		int domain_id = group -> GetTimingResolver() -> GetSliceInfo(slice_index, data_ratio);
		int domain_index = (domain_id >= 1) ? pg -> GetDomainIndex(domain_id) : -1;
		if (domain_index >= 0)
			return pg -> GetPeriodRatio(domain_index);
	}
	return 1;
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetDomainRatio() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	EVO_PatSetup *setup =  (group != NULL) ? group -> GetPatSetup() : NULL;
	EVP_PatternGroup *pg = (setup != NULL) ? setup -> GetCpgid().GetPatternGroup() : NULL;
	if (pg != NULL) {
		int slice_index = (GetID() & WFCGROUP_SLICE_MASK) >> WFCGROUP_SLICE_SHIFT;
		int data_ratio;
		int domain_id = group -> GetTimingResolver() -> GetSliceInfo(slice_index, data_ratio);
		int domain_index = (domain_id >= 1) ? pg -> GetDomainIndex(domain_id) : -1;
		if (domain_index >= 0)
			return pg -> GetDomainRatio(domain_index);
	}
	return 1;
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetDataRatio() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		int slice_index = (GetID() & WFCGROUP_SLICE_MASK) >> WFCGROUP_SLICE_SHIFT;
		int data_ratio;
		(void) group -> GetTimingResolver() -> GetSliceInfo(slice_index, data_ratio);
		return data_ratio;
	}
	return 1;
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetGroupIndex() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL)
		return group -> GetGroupId();
	return -1;
}

// ---------------------------------------------------------------------------

std::vector<int> UTLWFCGroupSupport::GetWaveformTableIds() const
{
	std::vector<int> ret;
        EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if ((setup != NULL) && (group != NULL)) {
		EV_Clocking *clock = setup -> GetClockingControl();
		if (clock != NULL) {
			const EV_WFTNameId nid = group -> GetWFTNameId();
			int loc = clock -> GetWaveformIndex(nid);
			if (loc >= 0) {
				int num_wfs = clock -> GetNumWaveformTables(loc);
				for (int ii = 0; ii < num_wfs; ii++) {
					const UNO_WaveformTable *wftable = clock -> GetWaveformTablePtr(loc, ii);
					if (wftable != NULL)
						ret.push_back(wftable -> GetUid());
				}
			}
		}
	}
	return ret;
}

// ---------------------------------------------------------------------------

UTL::Expression UTLWFCGroupSupport::GetPeriod(const UTLWFCGroupSupport::PeriodType pType, int instance) const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		int per_num = (pType == UTLWFCGroupSupport::CLOCK) ? instance + 1 : 0;
		const UTL_TRGroupPeriod &trper = group -> GetGroupPeriod ();
		Expr *ee = trper.GetPeriod(per_num);
		if (ee != NULL)
			return ObtainUTLExpression(ee);
	}
	return UTL::Expression();
}

// ---------------------------------------------------------------------------

bool UTLWFCGroupSupport::IsPeriodDash() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL)
		return group -> GetDashPeriodHandling();
	return false;
}

// ---------------------------------------------------------------------------

UTL::StringS UTLWFCGroupSupport::GetName() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EV_WFTNameId nid = group -> GetWFTNameId();
		return nid.GetName();
	}
	return "";
}

// ---------------------------------------------------------------------------

UTLWFTNameSupport UTLWFCGroupSupport::GetWFTName() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EV_WFTNameId nid = group -> GetWFTNameId();
		return UTLWFTNameSupport((int)nid);
	}
	return UTLWFTNameSupport();
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetNumGCells(int pin) const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EVP_PatRefReqTable *patreq = group -> GetCellIdTable();
		if (patreq != NULL)
			return patreq -> GetNumGCellIdsUsed(pin);
	}
	return 0;
}

// ---------------------------------------------------------------------------

UTLGCellSupport UTLWFCGroupSupport::GetGCell(int pin, int gcellIdx) const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EVP_PatRefReqTable *patreq = group -> GetCellIdTable();
		if (patreq != NULL) {
			int ngcells = patreq -> GetGCellIdListSize(pin);
			if ((gcellIdx >= 0) && (gcellIdx < ngcells)) {
				int *gcells = patreq -> GetGCellIDList(pin);
				if (gcells != NULL)
					return UTLGCellSupport(gcells[gcellIdx]);
			}
		}
	}
	return UTLGCellSupport();
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetWaveformSlot(int pin, int gcellIdx) const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EVP_PatRefReqTable *patreq = group -> GetCellIdTable();
		if (patreq != NULL) {
			int ngcells = patreq -> GetGCellIdListSize(pin);
			if ((gcellIdx >= 0) && (gcellIdx < ngcells)) {
				int *gcells = patreq -> GetGCellIDList(pin);
				int gcell = (gcells != NULL) ? gcells[gcellIdx] : -1;
				if (gcell >= 0) {
					int slot;
					(void) group -> GetTimingResolver() -> FindCompositeCell(pin, gcell, slot);
					return slot; 
				}
			}
		}
	}
	return 0;
}

// ---------------------------------------------------------------------------

bool UTLWFCGroupSupport::GetDisableCompression() const
{
        EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if ((setup != NULL) && (group != NULL)) {
		EV_Clocking *clock = setup -> GetClockingControl();
		if (clock != NULL) {
			const EV_WFTNameId nid = group -> GetWFTNameId();
			int loc = clock -> GetWaveformIndex(nid);
			if (loc >= 0)
				return clock -> GetDisableCompression(loc);
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

int64_t UTLWFCGroupSupport::GetWFCellID(int pin, int gcellIdx) const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EVP_PatRefReqTable *patreq = group -> GetCellIdTable();
		if (patreq != NULL) {
			int ngcells = patreq -> GetGCellIdListSize(pin);
			if ((gcellIdx >= 0) && (gcellIdx < ngcells)) {
				int *gcells = patreq -> GetGCellIDList(pin);
				int gcell = (gcells != NULL) ? gcells[gcellIdx] : -1;
				if (gcell >= 0) {
					int slot;
					const UTL_CompositeCell *ccell =  group -> GetTimingResolver() -> FindCompositeCell(pin, gcell, slot);
					if (ccell != NULL)
						return ccell -> GetTag(); 
				}
			}
		}
	}
	return 0;
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetNumGWids() const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EVP_PatRefReqTable *patreq = group -> GetCellIdTable();
		if (patreq != NULL)
			return patreq -> GetGwidListSize();
	}
	return 0;
}

// ---------------------------------------------------------------------------

UTLGWidSupport UTLWFCGroupSupport::GetGWid(int gwidIdx) const
{
	const UTL_TRGroup *group = utl_GetTRGroup(GetID());
	if (group != NULL) {
		const EVP_PatRefReqTable *patreq = group -> GetCellIdTable();
		if (patreq != NULL) {
			int ngwids = patreq -> GetGwidListSize();
			if ((gwidIdx >= 0) && (gwidIdx < ngwids)) {
				int *gwids = patreq -> GetGwidArray();
				if (gwids != NULL)
					return UTLGWidSupport(gwids[gwidIdx]);
			}
			
		}
	}
	return UTLGWidSupport();
}

// ---------------------------------------------------------------------------

int UTLWFCGroupSupport::GetWaveformSlot(int pin, const UTLGWidSupport& gwid) const
{
	if (gwid.Valid()) {
		const UTL_TRGroup *group = utl_GetTRGroup(GetID());
		EVO_PatSetup *setup =  (group != NULL) ? group -> GetPatSetup() : NULL;
		EVP_PatternGroup *pg = (setup != NULL) ? setup -> GetCpgid().GetPatternGroup() : NULL;
		const EVP_PatRefReqTable *patreq = (group != NULL) ? group -> GetCellIdTable() : NULL;
		if ((group != NULL) && (pg != NULL) && (patreq != NULL)) {
			int alias_group_id = gwid.GetAliasGroupId(pin);
                       	int num_gwids = patreq -> GetNumGCellIdsUsed(pin);
			int *gcells = patreq -> GetGCellIDList(pin);
			if ((alias_group_id >= 0) && (gcells != NULL)) {
				for (int ii = 0; ii < num_gwids; ii++) {
					EVP_GCellID gcell(gcells[ii]);
					char Alias = gcell.GetAlias(pin);
					if (pg -> GetAliasGrpId(pin, Alias) == alias_group_id) {
						int slot;
						(void) group -> GetTimingResolver() -> FindCompositeCell(pin, gcells[ii], slot);
						return slot;
					}
				}
			}
		}
	}
	return -1;
}

// ---------------------------------------------------------------------------

UTLWFCGroupSupport* UTLWFCGroupSupport::GetPtr(const unsigned int wfcGrpId)
{
	return NULL;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ***************************************************************************** 
// UTLWFCompilerSupport class

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

UTLWFCompilerSupport::UTLWFCompilerSupport() : UTLBaseWrapper(UTLBaseWrapper::WFC_COMP)
{
}

// ---------------------------------------------------------------------------

UTLWFCompilerSupport::UTLWFCompilerSupport(const unsigned int wfcId) : UTLBaseWrapper(UTLBaseWrapper::WFC_COMP, wfcId)
{
}

// ---------------------------------------------------------------------------

UTLWFCompilerSupport::UTLWFCompilerSupport(const UTLWFCompilerSupport& ot) : UTLBaseWrapper(ot)
{
}

// ---------------------------------------------------------------------------

UTLWFCompilerSupport& UTLWFCompilerSupport::operator=(const UTLWFCompilerSupport& ot)
{
	SetID(ot.GetID());
	return *this;
}

// ---------------------------------------------------------------------------

UTLWFCompilerSupport::~UTLWFCompilerSupport()
{
}

// ---------------------------------------------------------------------------

UTL::StringS UTLWFCompilerSupport::GetParentName() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL)
		return setup -> GetName();
	return "";
}

// ---------------------------------------------------------------------------

const UTLPatternNamespaceSupport UTLWFCompilerSupport::GetPatternNameSpace() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL)
		return UTLPatternNamespaceSupport((int)(setup -> GetCpgid()));
	return UTLPatternNamespaceSupport();
}

// ---------------------------------------------------------------------------

UTLDigitalSliceIter UTLWFCompilerSupport::GetDigitalSliceIter() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return UTLDigitalSliceIter(*this);
	return UTLDigitalSliceIter();
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetNumDigitalSlices() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetNumDigitalSlices();
	return 0;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetNumDomains() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetNumDomains();
	return 0;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetDomainId(int domainIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetDomainId(domainIdx);
	return -1;
}

// ---------------------------------------------------------------------------

UTL::StringS UTLWFCompilerSupport::GetDomainName(int domainIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		EVP_DomainId domainId(pg -> GetDomainId(domainIdx));
		return UTL::StringS(domainId.GetDomainName());
	}
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

UTL::StringS UTLWFCompilerSupport::GetDomainName(const UTLDigitalSlice &slice) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
		EVP_DomainId domainId(slice.GetDomainId());
		return UTL::StringS(domainId.GetDomainName());
	}
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

UTL::StringS UTLWFCompilerSupport::GetDomainGroupName(int domainIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return UTL::StringS(pg -> GetDomainGroupName(domainIdx));
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

UTL::StringS UTLWFCompilerSupport::GetDomainGroupName(const UTLDigitalSlice &slice) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
		int domainIdx = pg -> GetDomainIndex(slice.GetDomainId());
		return UTL::StringS(pg -> GetDomainGroupName(domainIdx));
        }
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetPeriodRatio(int domainIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		return pg -> GetPeriodRatio(domainIdx);
	}
	return -1;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetPeriodRatio(const UTLDigitalSlice &slice) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
		int domain_index = pg -> GetDomainIndex(slice.GetDomainId());
		if (domain_index >= 0)
			return pg -> GetPeriodRatio(domain_index);
	}
	return -1;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetDomainRatio(int domainIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		return pg -> GetDomainRatio(domainIdx);
	}
	return -1;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetDomainRatio(const UTLDigitalSlice &slice) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
		int domain_index = pg -> GetDomainIndex(slice.GetDomainId());
		if (domain_index >= 0)
			return pg -> GetDomainRatio(domain_index);
	}
	return -1;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetNumDataRatio(int domainIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetNumDataRatios(domainIdx);
	return -1;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetDataRatio(int domainIdx, int dataRatioIdx) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL)
		return pg -> GetDataRatio(domainIdx, dataRatioIdx);
	return 1;
}

// ---------------------------------------------------------------------------

const UTL::PinML UTLWFCompilerSupport::GetPins() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL)
		return UTL_GetPinMLFromPgid((int)(setup -> GetPatSetupPgid()));
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

const UTL::PinML UTLWFCompilerSupport::GetPins(const UTLDigitalSlice& digSlice) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		int domain_index = pg -> GetDomainIndex(digSlice.GetDomainId());
		return pg -> GetDataRatioPinML(domain_index, digSlice.GetDataRatio());
	}
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetValidPinList(const UTLDigitalSlice& digSlice, std::vector<int>& pinList) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		pinList = pg -> GetDigitalSlicePins(digSlice);
		return pinList.size();
	}
	return 0;
}

// ---------------------------------------------------------------------------

bool UTLWFCompilerSupport::IsValidPinForHwType(int pin, int hwtype) const
{
#if !defined(STAND_ALONE)
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EV_Pgid pgid = (setup != NULL) ? EV_Pgid(setup -> GetPatSetupPgid()) : EV_Pgid(-1);
#else
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	EV_Pgid pgid = (wf_comp != NULL) ? EV_Pgid(wfcomp -> GetSetupPins()) : EV_Pgid(-1);
#endif
	if (EV_Pgid(pin).IsPin() && pgid.Valid()) {
		if (pgid.ElementOf(pin)) {
			UTL::PinML pinml = UTL_GetPinMLFromPgid(pin);
			utl_IPinML ipinml = UTL_GetInternalPinML(pinml);
			if (ipinml.GetHWTypes(0).Contains(hwtype))
				return true;
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

bool UTLWFCompilerSupport::IsValidPinForHwType(int pin, std::vector<int> hwtypes) const
{
#if !defined(STAND_ALONE)
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EV_Pgid pgid = (setup != NULL) ? EV_Pgid(setup -> GetPatSetupPgid()) : EV_Pgid(-1);
#else
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	EV_Pgid pgid = (wf_comp != NULL) ? EV_Pgid(wfcomp -> GetSetupPins()) : EV_Pgid(-1);
#endif
	if (EV_Pgid(pin).IsPin() && pgid.Valid()) {
		if (pgid.ElementOf(pin)) {
			UTL::PinML pinml = UTL_GetPinMLFromPgid(pin);
			utl_IPinML ipinml = UTL_GetInternalPinML(pinml);
			utl_HWAttr hwt = ipinml.GetHWTypes(0);
			for (int ii = 0; ii < hwtypes.size(); ii++)
				if (hwt.Contains(hwtypes[ii]))
					return true;
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

const UTL::PinML UTLWFCompilerSupport::GetCachedTestPins() const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		int test_pins = wfcomp -> GetMaskUntestedPins();
		if (EV_Pgid(test_pins).Valid())
			return UTL_GetPinMLFromPgid(test_pins);
	}
	return UTL_VOID;
}

// ---------------------------------------------------------------------------

UTL::Expression UTLWFCompilerSupport::GetPinExpr(int pin) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
  	if (wfcomp != NULL) {
		Expr *ee = wfcomp -> GetPinExpression(pin);
		if (ee != NULL)
			return ObtainUTLExpression(ee);
	}
	return UTL::Expression();
}

// ---------------------------------------------------------------------------

UTLDigitalSlice UTLWFCompilerSupport::GetPinContext(int pin) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	if (pg != NULL) {
		int domain_id, data_ratio;
		if (pg -> GetPinContext(pin, domain_id, data_ratio))
			return UTLDigitalSlice(domain_id, data_ratio);
	}
	return UTLDigitalSlice();
}

// ---------------------------------------------------------------------------

UTLAliasMapSupport UTLWFCompilerSupport::GetPinAliasMap(int pin) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
	EV_Pgid pgid(pin);
	if ((pg != NULL) && (pgid.IsPin())) {
		const UNO_AliasMap *amap = pg -> GetAliasMap(pin);
		if (amap != NULL)
			return UTLAliasMapSupport(amap -> GetId());
	}
	return UTLAliasMapSupport();
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetPinRequirementsId(int pin) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL)
		return wfcomp -> GetPinRequirementsId(pin);
	return -1;
}

// ---------------------------------------------------------------------------


const int utl_NumWarningsBeforeError = 20;

void UTLWFCompilerSupport::SetFailStatus(int hw_type)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		wfcomp -> SetStatusBit(UTL_TRS_EXTERNAL_ERROR);
		int nerrs = wfcomp -> GetErrorCount(hw_type);
		if ((nerrs > 0) && (nerrs < utl_NumWarningsBeforeError))
			UTLBaseWrapper::DisplayError(hw_type, UTLBaseWrapper::Critical, "PatternSetup Advisory messages in Error Log must be fixed before Waveform Compile can proceed.");
	}
}

bool UTLWFCompilerSupport::CompileError(int hw_type, ErrorType err_type, const UTL::StringS &message)
{
	if (err_type == UTLBaseWrapper::Critical) {
		UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
		if (wfcomp != NULL) {
			int err_count = wfcomp -> IncrementErrorCount(hw_type);
			if (err_count < utl_NumWarningsBeforeError)
				err_type = UTLBaseWrapper::Advisory;
		}
	}
	return UTLBaseWrapper::DisplayError(hw_type, err_type, message);
}

bool UTLWFCompilerSupport::CompileError(int hw_type, ErrorType err_type, const UTL::StringS &message, const UTL::PinML &pins)
{
	if (err_type == UTLBaseWrapper::Critical) {
		UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
		if (wfcomp != NULL) {
			int err_count = wfcomp -> IncrementErrorCount(hw_type);
			if (err_count < utl_NumWarningsBeforeError)
				err_type = UTLBaseWrapper::Advisory;
		}
	}
	return UTLBaseWrapper::DisplayError(hw_type, err_type, message, pins);
}


// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetNumGroups(const UTLDigitalSlice& digSlice) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		int slice_index = wfcomp -> GetSliceIndex(digSlice.GetDomainId(), digSlice.GetDataRatio());
		return wfcomp -> NumGroups(slice_index);
	}
	return 0;
}

// ---------------------------------------------------------------------------

UTLWFCGroupSupport UTLWFCompilerSupport::GetGroup(const UTLDigitalSlice& digSlice, int wfcGrpIdx) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if ((wfcomp != NULL) && (wfcGrpIdx >= 0) && (wfcGrpIdx < wfcomp -> NumGroups())) {
		int slice_index = wfcomp -> GetSliceIndex(digSlice.GetDomainId(), digSlice.GetDataRatio());
		return UTLWFCGroupSupport(	(GetID() & PATSETUP_ID_MASK) | 
						((wfcGrpIdx << WFCGROUP_SHIFT) & WFCGROUP_MASK) |
						((slice_index << WFCGROUP_SLICE_SHIFT) & WFCGROUP_SLICE_MASK));
	}
	return UTLWFCGroupSupport();
}

// ---------------------------------------------------------------------------

UTLPinModeInfoSupport UTLWFCompilerSupport::GetPinModeInfo(int pin) const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		int pm_row = -1;
		int pm_sub_row = -1;
		if (setup -> FindPinModesRow(pin, pm_row, pm_sub_row))
			return UTLPinModeInfoSupport(	(GetID() & PATSETUP_ID_MASK) |
							((pm_row << PMROW_SHIFT) & PMROW_MASK) |
							((pm_sub_row << PMSUBROW_SHIFT) & PMSUBROW_MASK));
	}
	return UTLPinModeInfoSupport();
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetNumInstrumentRows() const
{
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL)
		return setup -> GetNumInstrumentRows();
	return 0;
}

// ---------------------------------------------------------------------------

bool UTLWFCompilerSupport::GetInstumentRowExpr(int instRowIdx, const UTLWFCompilerSupport::IRExprType exprType, UTL::Expression& instExpr) const
{
        bool return_status = false;
	EVO_PatSetup *setup = utl_GetPatSetup(GetID());
	if (setup != NULL) {
		const Expr *ee = NULL;
		switch (exprType) {
			case IR_PINS:               ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_PINS);             break;
			case IR_T0_USER:            ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_USER);          break;
			case IR_T0_FREQ:            ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_FREQ);          break;
			case IR_T0_PERIOD:          ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_PERIOD);        break;
			case IR_T0_ACTUAL:          ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_ACTUAL);        break;
			case IR_T0_ACTUAL_FREQ:     ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_ACTUAL_FREQ);   break;
			case IR_T0_ACTUAL_PERIOD:   ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_ACTUAL_PERIOD); break;
			case IR_T0_ERROR:           ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_ERROR);         break;
			case IR_T0_ERROR_FREQ:      ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_ERROR_FREQ);    break;
			case IR_T0_ERROR_PERIOD:    ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_T0_ERROR_PERIOD);  break;
			// Following HSIO cases are temp. solution till HSIO expressions are reworked to come from physical driver
			case IR_HSIO_REFCLK_PERIOD: ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_HSIO_REFCLK_PERIOD); break;
			case IR_HSIO_M_N_SUBRATE:   ee = setup -> GetInstrumentRowCellExpr(instRowIdx, EV_IR_HSIO_M_N_SUBRATE); break;
			default: break;
		}
		if (ee != NULL) {
			instExpr = ObtainUTLExpression((Expr *)ee);
			return_status = true;
		}
	}
	return (return_status);
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetNumCCells(int pin) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL)
		return wfcomp -> GetNumCompositeCell(pin);
	return 0;
}

// ---------------------------------------------------------------------------

UTLCCellSupport UTLWFCompilerSupport::GetCompositeCell(int pgid, int cCellIdx) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if ((wfcomp != NULL) && (cCellIdx >= 0) && (cCellIdx < wfcomp -> GetNumCompositeCell(pgid)))
        {
            int pinIndex = utl_getPinIndexFromPgid(GetID(), pgid);
            return UTLCCellSupport(	(GetID() & PATSETUP_ID_MASK) |
                                        ((cCellIdx << CCELL_SHIFT) & CCELL_MASK) |
                                        ((pinIndex << CCELL_PIN_SHIFT) & CCELL_PIN_MASK));
        }
	return UTLCCellSupport();
}

UTLCCell2Support UTLWFCompilerSupport::GetCompositeCell2(int pgid, int cCellIdx) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if ((wfcomp != NULL) && (cCellIdx >= 0) && (cCellIdx < wfcomp -> GetNumCompositeCell(pgid)))
        {
            return UTLCCell2Support(pgid, (GetID() & PATSETUP_ID_MASK) |
                                     ((cCellIdx << CCELL_SHIFT) & CCELL_MASK));
        }
	return UTLCCell2Support();
}


// ---------------------------------------------------------------------------

void UTLWFCompilerSupport::
GetPatSelIdsByDomain(int domain_id, std::set<unsigned int>& arr) const
{
	arr.clear();
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
        if (wfcomp != NULL)
		wfcomp -> GetPatSelIds(domain_id, arr);
}

// ---------------------------------------------------------------------------

void UTLWFCompilerSupport::
GetPatSelIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& arr) const
{
	arr.clear();
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
        if (wfcomp != NULL)
		wfcomp -> GetPatSelIds(digSlice.GetDomainId(), digSlice.GetDataRatio(), arr);
}

// ---------------------------------------------------------------------------

void UTLWFCompilerSupport::
GetDirIdsByDomain(int domain_id, std::set<unsigned int>& arr) const
{
	arr.clear();
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
        if (wfcomp != NULL)
		wfcomp -> GetDirIds(domain_id, arr);
}

// ---------------------------------------------------------------------------

void UTLWFCompilerSupport::
GetDirIdsBySlice(const UTLDigitalSlice& digSlice, std::set<unsigned int>& arr) const
{
	arr.clear();
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
        if (wfcomp != NULL)
		wfcomp -> GetDirIds(digSlice.GetDomainId(), digSlice.GetDataRatio(), arr);
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::AllocateMclHandle()
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL)
		return wfcomp -> AllocateMclHandle();
	return -1;
}

// ---------------------------------------------------------------------------

void UTLWFCompilerSupport::DeallocateMclHandle(int mclHandle)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL)
		wfcomp -> DeallocateMclHandle(mclHandle);
}

// ---------------------------------------------------------------------------

void UTLWFCompilerSupport::ResetMCL(int mclHandle)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL)
		wfcomp -> ResetMCL(mclHandle);
}

// ---------------------------------------------------------------------------

void UTLWFCompilerSupport::AddMarkerHardwareCell(int mclHandle, int hwtype, int property_id, intptr_t driver_id, int param, const UTL::Expression& pins, const UTL::Expression& value, int modifier, unsigned int flags)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		EV_Mcl *mcl = wfcomp -> GetMcl(mclHandle);
		if (mcl != NULL) {
			const utl_ObjHdr *pin_hd = reinterpret_cast<const utl_ObjHdr *>(&pins);
			const EVO_PinGroupExpr *pin_expr = ((pin_hd != NULL) && (pin_hd -> LO.Ptr != NULL)) ? static_cast<const EVO_PinGroupExpr *>(utl_Expression::GetExprPtr(*pin_hd)) : NULL;
			const utl_ObjHdr *val_hd = reinterpret_cast<const utl_ObjHdr *>(&value);
			const Expr *val_expr = (val_hd != NULL) ? utl_Expression::GetExprPtr(*val_hd) : NULL;
			if (val_expr != NULL)
				mcl -> AddHwCell (val_expr, pin_expr, param, flags, modifier, 0, hwtype, property_id, driver_id);
		}
	}
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::GetNumTransitions(int pin) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL)
		return wfcomp -> GetNumTransitions(pin);
	return 0;	
}

// ---------------------------------------------------------------------------

bool UTLWFCompilerSupport::GetTransition(int pin, int trIndex, UTLWFCompilerSupport::UTLTVTransition& tranRec) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		std::string pat_name;
		int from, to, tr_vec;
		if (wfcomp -> GetTransition(pin, trIndex, pat_name, from, to, tr_vec)) {
			if (pat_name.size() > 0) {
				EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol(pat_name.c_str(), EV_TI_PATTERN);
				if (tipat != NULL) {
					EVP_GCellID fgcell(from, EVP_ID_GCellID);
					EVP_GCellID tgcell(to, EVP_ID_GCellID);
					int fslot = -1, tslot = -1;
					(void)wfcomp -> FindCompositeCell(pin, fgcell, fslot);
					(void)wfcomp -> FindCompositeCell(pin, tgcell, tslot);
					tranRec.FromSlot = fslot;
					tranRec.ToSlot = tslot;
					tranRec.FromPat = tipat -> GetTIPatternID();
					tranRec.ToPat = tipat -> GetTIPatternID();
					return true;
				}
			}
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

bool UTLWFCompilerSupport::GetTransitionVectorInfo(int pin, const UTLWFCompilerSupport::UTLTVTransition& tranRec, int& fromVec, int& toVec) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		const UTL_CompositeCell &fcell = wfcomp -> GetCompositeCell(pin, tranRec.FromSlot);
		int fgcell = EVP_GCellID(fcell.GetGCellId(), EVP_ID_GCellID).GetIdIndex();
		const UTL_CompositeCell &tcell = wfcomp -> GetCompositeCell(pin, tranRec.ToSlot);
		int tgcell = EVP_GCellID(tcell.GetGCellId(), EVP_ID_GCellID).GetIdIndex();
		std::string pat_name;
		int from, to, tr_vec;
		int num_tr = wfcomp -> GetNumTransitions(pin);
		for (int ii = 0; ii < num_tr; ii++) {
			if (wfcomp -> GetTransition(pin, ii, pat_name, from, to, tr_vec)) {
				if ((from == fgcell) && (to == tgcell)) {
					fromVec = tr_vec;
					toVec = tr_vec + 1;
					return true;
				}
			}
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::AllocateLocalExpression(const UTLWFCompilerSupport::ExprType type)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		switch(type) {
			case UTLWFCompilerSupport::TIMING:	return wfcomp -> AllocLocalExpr(true);
			case UTLWFCompilerSupport::PIN_GROUP:	return wfcomp -> AllocLocalExpr(EXPR_PIN);
			case UTLWFCompilerSupport::NONE: 	return wfcomp -> AllocLocalExpr(EXPR_ANY);
			default:
				break;
		}
	}
	return -1;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::AllocateLocalExpression(UTL::Expression& sourceExpr)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		const utl_ObjHdr *hdVal = reinterpret_cast<const utl_ObjHdr *>(&sourceExpr);
		const Expr *source_ee = (hdVal != NULL) ? utl_Expression::GetExprPtr(*hdVal) : NULL;
		return wfcomp -> AllocLocalExpr(source_ee, true);
	}
	return -1;
}

// ---------------------------------------------------------------------------

int UTLWFCompilerSupport::AllocateLocalExpression(const std::vector<UTL::Expression>& sourceExprs)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
                std::vector<const Expr *> exprs;
                for (int ii = 0; ii < sourceExprs.size(); ii++) {
			const utl_ObjHdr *hdVal = reinterpret_cast<const utl_ObjHdr *>(&sourceExprs[ii]);
			const Expr *source_ee = (hdVal != NULL) ? utl_Expression::GetExprPtr(*hdVal) : NULL;
                	if (source_ee != NULL)
                		exprs.push_back(source_ee);
                }
		return wfcomp -> AllocLocalExpr(exprs, true);
	}
	return -1;
}

// ---------------------------------------------------------------------------

bool UTLWFCompilerSupport::DeleteLocalExpression(int handle)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		Expr *ee = wfcomp -> GetLocalExpr(handle);
		bool ret = (ee != NULL) ? true : false;
		wfcomp -> DeleteLocalExpr(handle);
		return ret;
	}
	return false;
}

// ---------------------------------------------------------------------------

bool UTLWFCompilerSupport::ChangeLocalExpression(int handle, const char* new_string)
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL) {
		Expr *ee = wfcomp -> GetLocalExpr(handle);
		if (ee != NULL) {
			ee -> Change(new_string);
			return true;
		}
	}
	return false;
}

// ---------------------------------------------------------------------------

UTL::Expression UTLWFCompilerSupport::GetLocalExpression(int handle) const
{
	UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
	if (wfcomp != NULL)
		return ObtainUTLExpression(wfcomp -> GetLocalExpr(handle));
	return UTL::Expression();
}

bool UTLWFCompilerSupport::
WFTableRowCompatible(int row1, int row2)
{
	if (row1 != row2) {
		const UNO_WaveformRow *wf1 = EV_CURTP -> GetWaveformRowObject(row1);
		const UNO_WaveformRow *wf2 = EV_CURTP -> GetWaveformRowObject(row2);
		if (wf1 != wf2) {
			if ((wf1 != NULL) && (wf2 != NULL)) {
				bool res = wf1 -> Compare(*wf2);
        			return res;
			}
			return false;
		}
	}
	return true;
}

static std::map<int, std::pair<int, UTLWFCompilerSupport::driver_expr_func_ptr> > DriverFuncTable;

int UTLWFCompilerSupport::AllocateCallbackFunction(int hardware_type, driver_expr_func_ptr func_ptr)
{
    if ((hardware_type >= 0) && (func_ptr != NULL)) {
        for (std::map<int, std::pair<int, driver_expr_func_ptr> >::iterator it1 = DriverFuncTable.begin(); it1 != DriverFuncTable.end(); ++it1)
            if ((it1 -> second.first == hardware_type) && (it1 -> second.second == func_ptr))
                return it1 -> first;
        int handle = DriverFuncTable.size();
        DriverFuncTable[handle] = std::make_pair(hardware_type, func_ptr);
        return handle;
    }
    return -1;
}

bool UTLWFCompilerSupport::ChangeLocalExpression(int expr_handle, int function_handle, int lookup_id, const char *str)
{
    UTL_TimingResolver *wfcomp = utl_GetResolver(GetID());
    if (wfcomp != NULL) {
        std::map<int, std::pair<int, driver_expr_func_ptr> >::iterator it1 = DriverFuncTable.find(function_handle);
        if ((it1 != DriverFuncTable.end()) && (str != NULL)) {
            Expr *ee = wfcomp -> GetLocalExpr(expr_handle);
	    if (ee != NULL) {
                char buff[4096];
                sprintf(buff, "WFCDriverBasedExpr(%d, %d, %d, %s)", it1 -> second.first, function_handle, lookup_id, str);
                if (ee -> Change(buff))
                    return true;
            }
        }
    }
    return false;
}

double utl_ExecWFCDriverBasedExpr(int hwtype, int func_handle, int lookup_id, int site, const std::vector<double> &values)
{
    std::map<int, std::pair<int, UTLWFCompilerSupport::driver_expr_func_ptr> >::iterator it1 = DriverFuncTable.find(func_handle);
    if (it1 != DriverFuncTable.end())
        return it1 -> second.second((site == ev_AllSites) ? NO_SITES : SITE(site), values, lookup_id);
    return BAD_FLOAT_NUMBER;
}

// ***************************************************************************** 

union BitCountT {
    uint64_t Word;
    unsigned char Bytes[sizeof(uint64_t)];
};  

static int utl_ByteValues[256] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7, 4, 5, 5, 6, 5, 6, 6, 7, 5, 6, 6, 7, 6, 7, 7, 8
};

static int utl_CountBits(uint64_t word)
{
    int ret = 0;
    if (word != 0) {
    	BitCountT xx;
    	xx.Word = word;
    	for (int ii = 0; ii < sizeof(uint64_t); ii++)
            ret += utl_ByteValues[xx.Bytes[ii]];
    }
    return ret;
}

// ***************************************************************************** 

UTLMarkerFixedSet::
UTLMarkerFixedSet(int num_markers) : Arr()
{
    if (num_markers > 0)
	Config(num_markers);
}

UTLMarkerFixedSet::
UTLMarkerFixedSet(const UTLMarkerFixedSet &ot) : Arr()
{
    *this = ot;
}

UTLMarkerFixedSet::
~UTLMarkerFixedSet()
{
}

UTLMarkerFixedSet &UTLMarkerFixedSet::
operator = (const UTLMarkerFixedSet &ot)
{
    if (this != &UTLMarkerSetArray::NIL)
    	Arr = ot.Arr;
    return *this;
}

UTLMarkerFixedSet &UTLMarkerFixedSet::
operator = (int marker_no)
{
    if (this == &UTLMarkerSetArray::NIL)
	return *this;
    int len = Arr.size();
    int wd = marker_no >> 6;
    if ((wd >= 0) && (wd < len)) {
    	Arr.assign(len, 0);
	Arr[wd] = ((uint64_t)1 << (marker_no & 0x3F));
    }
    return *this;
}

UTLMarkerFixedSet &UTLMarkerFixedSet::
operator += (int marker_no)
{
    if (this == &UTLMarkerSetArray::NIL)
	return *this;
    int wd = marker_no >> 6;
    if ((wd >= 0) && (wd < Arr.size()))
	Arr[wd] |= ((uint64_t)1 << (marker_no & 0x3F));
    return *this;
}

UTLMarkerFixedSet &UTLMarkerFixedSet::
operator -= (int marker_no)
{
    if (this == &UTLMarkerSetArray::NIL)
	return *this;
    int wd = marker_no >> 6;
    if ((wd >= 0) && (wd < Arr.size()))
	Arr[wd] &= ~((uint64_t)1 << (marker_no & 0x3F));
    return *this;
}

bool UTLMarkerFixedSet::
operator == (const UTLMarkerFixedSet &ot)
{
    return Arr == ot.Arr;
}

bool UTLMarkerFixedSet::
operator != (const UTLMarkerFixedSet &ot)
{
    return Arr != ot.Arr;
}

void UTLMarkerFixedSet::
Config(int num_markers)
{
    if (this == &UTLMarkerSetArray::NIL)
	return;
    int len = Arr.size();
    int nw = (num_markers + 63) >> 6;
    if (nw != len) {
	Arr.resize(nw);
	Arr.assign(nw, 0);
    }
}

void UTLMarkerFixedSet::
Clear()
{
    int len = Arr.size();
    if (len > 0)
	Arr.assign(len, 0);
}

int UTLMarkerFixedSet::
GetNumMarkers() const
{
    return Arr.size() * (sizeof(uint64_t)*8);
}

int UTLMarkerFixedSet::
GetNumMarkersSet() const
{
    int len = Arr.size();
    int num = 0;
    for (int ii = 0; ii < len; ii++)
	num += utl_CountBits(Arr[ii]);
    return num;
}

int *UTLMarkerFixedSet::
GetList(int &num) const
{
    static vector<int> Cache[16];
    static int CachePtr = 0;

    vector<int> &buff = Cache[CachePtr++ & 0xF];
    int nbits = GetNumMarkersSet();
    buff.resize(nbits);
    int len = Arr.size();
    num = 0;
    for (int ii = 0; ii < len; ii++) {
	uint64_t word = Arr[ii];
	if (word != 0) {
	    for (int zz = 0; zz < 64; zz++) {
		if (word & ((uint64_t)1 << zz))
		    buff[num++] = (ii * 64) + zz;
	    }
	}
    }
    return (buff.empty()) ? NULL : &(buff.at(0));
}

void UTLMarkerFixedSet::
SetBits(int *arr, int num)
{
    Clear();
    if ((arr != NULL) && (num > 0)) {
	for (int ii = 0; ii < num; ii++) {
	    *this += arr[ii];
	}
    }
}

uint64_t UTLMarkerFixedSet::
GetSignature() const
{
    int len = Arr.size();
    int rlen = (len <= 8) ? len : 8;
    BitCountT xx;
    xx.Word = 0;
    for (int ii = 0; ii < rlen; ii++)
	xx.Bytes[ii] = utl_CountBits(Arr[ii]);
    return xx.Word;
}

// ***************************************************************************** 

UTLMarkerFixedSet UTLMarkerSetArray::NIL;

UTLMarkerSetArray::
UTLMarkerSetArray(int num_markers) : NumMarkers(0), Arr(), Next(), LU()
{
    if (num_markers > 0)
	Config(num_markers);
}

UTLMarkerSetArray::
UTLMarkerSetArray(const UTLMarkerSetArray &ot) : NumMarkers(0), Arr(), Next(), LU()
{
    *this = ot;
}

UTLMarkerSetArray::
~UTLMarkerSetArray()
{
}

UTLMarkerSetArray &UTLMarkerSetArray::
operator = (const UTLMarkerSetArray &ot)
{
    NumMarkers = ot.NumMarkers;
    Arr = ot.Arr;
    Next = ot.Next;
    LU = ot.LU;
    return *this;
}

UTLMarkerFixedSet &UTLMarkerSetArray::
operator[](int num)
{
    if ((num >= 0) && (num < Arr.size()))
	return Arr[num];
    return NIL;
}

const UTLMarkerFixedSet &UTLMarkerSetArray::
operator[](int num) const
{
    if ((num >= 0) && (num < Arr.size()))
	return Arr[num];
    return NIL;
}

void UTLMarkerSetArray::
Config(int num_markers)
{
    if (num_markers != NumMarkers) {
	Arr.clear();
	Next.clear();
	LU.clear();
	NumMarkers = num_markers;
	if (NumMarkers > 0) {
	    Arr.resize(NumMarkers);
	    Next.resize(NumMarkers, -1);
	    for (int ii = 0; ii < NumMarkers; ii++) {
		Arr[ii].Config(NumMarkers);
		Arr[ii] = ii;
		uint64_t sig = Arr[ii].GetSignature();
		map<uint64_t, int>::iterator it1 = LU.find(sig);
		if (it1 == LU.end())
		    LU[sig] = ii;
		else {
		    int cur = LU[sig];
		    if (cur >= 0) {
		   	int next = Next[cur];
			while(next >= 0) {
			    cur = next;
			    next = Next[cur];
			}
			Next[cur] = ii;
		    }
		}
	    }
	}
    }
}

void UTLMarkerSetArray::
Clear()
{
    int nm = NumMarkers;
    NumMarkers = -1;
    Config(nm);
}

int UTLMarkerSetArray::
GetNumMarkers() const
{
    return NumMarkers;
}

int UTLMarkerSetArray::
GetNumSets()
{
    return Arr.size();
}

int UTLMarkerSetArray::
Submit(const UTLMarkerFixedSet &mks)
{
    if (mks.GetNumMarkers() == NumMarkers) {
    	uint64_t sig = mks.GetSignature();
	map<uint64_t, int>::iterator it1 = LU.find(sig);
	if (it1 == LU.end()) {
	    int ret = Arr.size();
	    Arr.push_back(mks);
	    Next.push_back(-1);
	    LU[sig] = ret;
	    return ret;
	}
	int cur = LU[sig];
	if (cur >= 0) {
	    if (Arr[cur] == mks)
		return cur;
	    int next = Next[cur];
	    while(next >= 0) {
		cur = next;
	    	if (Arr[cur] == mks)
		    return cur;
		next = Next[cur];
	    }
	    int ret = Arr.size();
	    Next[cur] = ret;
	    Arr.push_back(mks);
	    Next.push_back(-1);
	    return ret;
	}
    }
    return -1;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Start of UTLDigitalSetupSupport support
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of UTLDigitalSetupSupport objects.
/// For normal usage, use the UTLDigitalSetupSupport with identifier.
UTLDigitalSetupSupport::UTLDigitalSetupSupport() :
    UTLBaseWrapper(UTLBaseWrapper::DIGITAL_SETUP)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Creates new UTLDigitalSetupSupport object given the identifier.
/// This is the most common way UTLDigitalSetupSupport object is created.
UTLDigitalSetupSupport::UTLDigitalSetupSupport(const unsigned int dsId) :
    UTLBaseWrapper(UTLBaseWrapper::DIGITAL_SETUP, dsId)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Copy constructor
UTLDigitalSetupSupport::UTLDigitalSetupSupport(const UTLDigitalSetupSupport& ot) :
    UTLBaseWrapper(UTLBaseWrapper::DIGITAL_SETUP, ot.GetID())
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// Assignment operator
UTLDigitalSetupSupport& UTLDigitalSetupSupport::operator=(const UTLDigitalSetupSupport& ot)
{
    SetID(ot.GetID());
    return (*this);
}

// ---------------------------------------------------------------------------

/// @par
/// Destructor
UTLDigitalSetupSupport::~UTLDigitalSetupSupport()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

/// @par
/// This method is used to return the name of the current Digital Setup.
/// Returns UTL_VOID, for invalid Digital Setup object.
UTL::StringS UTLDigitalSetupSupport::GetName() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL)
        return setup -> GetName();
    return "";
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the namespace for the parent Digital Setup object.
/// Returns invalid UTLPatternNameSpace, for invalid Digital Setup object.
const UTLPatternNamespaceSupport UTLDigitalSetupSupport::GetPatternNameSpace() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL)
        return UTLPatternNamespaceSupport((int)(setup -> GetCpgid()));
    return UTLPatternNamespaceSupport();
}

// ---------------------------------------------------------------------------

/// @par
/// This method return a UTLDigitalSliceIter representing the Digital Setup object.
UTLDigitalSliceIter UTLDigitalSetupSupport::GetDigitalSliceIter() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return UTLDigitalSliceIter(*this);
    return UTLDigitalSliceIter();
}

// ---------------------------------------------------------------------------

/// @par
/// This method return information about how many digital slices the Digital Setup object contains.
/// Return value is valid (>= 1), for valid multi-time-domain Digital Setup object.
/// Return value is invalid (= 0), for non multi-time-domain or for invalid Digital Setup object.
int UTLDigitalSetupSupport::GetNumDigitalSlices() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return pg -> GetNumDigitalSlices();
    return 0;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return information whether Digital Setup object has any PerSite execution defined.
/// Return value = true, for valid per-site usage in the Digital Setup object.
/// Return value = false, for non per-site usage or for invalid Digital Setup object.
bool UTLDigitalSetupSupport::HasHardwareMultisite() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL)
        return (setup -> GetHardwareMultisiteFlag(-1));
    return false;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of domains within the Digital Setup object.
/// Return value = 1, for valid non multi-time-domain Digital Setup object.
/// Return value >= 1, for valid multi-time-domain Digital Setup object.
/// Return value = 0, for invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLDigitalSetupSupport::GetNumDomains() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return pg -> GetNumDomains();
    return 0;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the domainIdx domain identifier within the Digital Setup object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 0, for valid non multi-time-domain Digital Setup object.
/// Return value > 0, for valid multi-time-domain Digital Setup object.
/// Return value = -1, for invalid domainIdx or invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLDigitalSetupSupport::GetDomainId(int domainIdx) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return pg -> GetDomainId(domainIdx);
    return -1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the domainIdx domain name within the Digital Setup object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
UTL::StringS UTLDigitalSetupSupport::GetDomainName(int domainIdx) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL) {
        EVP_DomainId domainId(pg -> GetDomainId(domainIdx));
	return UTL::StringS(domainId.GetDomainName());
    }
    return UTL_VOID;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the domain name for the specified slice within the Digital Setup
/// object. If the specified slice parameter is invalid the method will return UTL_VOID.
UTL::StringS UTLDigitalSetupSupport::GetDomainName(const UTLDigitalSlice &slice) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
        EVP_DomainId domainId(slice.GetDomainId());
	return UTL::StringS(domainId.GetDomainName());
    }
    return UTL_VOID;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the domain group name of the domainIdx domain within the Digital Setup object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
UTL::StringS UTLDigitalSetupSupport::GetDomainGroupName(int domainIdx) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return UTL::StringS(pg -> GetDomainGroupName(domainIdx));
    return UTL_VOID;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the domain group name for the specified slice within the Digital Setup
/// object. If the specified slice parameter is invalid the method will return UTL_VOID.
UTL::StringS UTLDigitalSetupSupport::GetDomainGroupName(const UTLDigitalSlice &slice) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
        int domainIdx = pg -> GetDomainIndex(slice.GetDomainId());
        return UTL::StringS(pg -> GetDomainGroupName(domainIdx));
    }
    return UTL_VOID;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return period ratio for the domainIdx domain within the Digital Setup object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain Digital Setup object.
/// Return value >= 1, for valid multi-time-domain Digital Setup object.
/// Return value = -1, for invalid domainIdx or invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLDigitalSetupSupport::GetPeriodRatio(int domainIdx) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL) {
        return pg -> GetPeriodRatio(domainIdx);
    }
    return -1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the period ratio for the specified slice within the Digital Setup
/// object. If the specified slice parameter is invalid the method will return negative one.
int UTLDigitalSetupSupport::GetPeriodRatio(const UTLDigitalSlice &slice) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
        int domain_index = pg -> GetDomainIndex(slice.GetDomainId());
        if (domain_index >= 0)
            return pg -> GetPeriodRatio(domain_index);
    }
    return -1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return domain ratio for the domainIdx domain within the Digital Setup object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain Digital Setup object.
/// Return value >= 1, for valid multi-time-domain Digital Setup object.
/// Return value = -1, for invalid domainIdx or invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLDigitalSetupSupport::GetDomainRatio(int domainIdx) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL) {
        return pg -> GetDomainRatio(domainIdx);
    }
    return -1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the domain ratio for the specified slice within the Digital Setup object.
/// If the specified slice parameter is invalid the method will return negative one.
int UTLDigitalSetupSupport::GetDomainRatio(const UTLDigitalSlice &slice) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if ((pg != NULL) && (slice.GetDomainId() >= 0)) {
        int domain_index = pg -> GetDomainIndex(slice.GetDomainId());
        if (domain_index >= 0)
            return pg -> GetDomainRatio(domain_index);
    }
    return -1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the number of data ratio variation within the domainIdx domain of the Digital Setup object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value >= 1, for valid non multi-time-domain Digital Setup object.
/// Return value >= 1, for valid multi-time-domain Digital Setup object.
/// Return value = -1, for invalid domainIdx or invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLDigitalSetupSupport::GetNumDataRatio(int domainIdx) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return pg -> GetNumDataRatios(domainIdx);
    return -1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return the data ratio of the dataRatioIdx ratio within the domainIdx domain of the Digital Setup object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx)
/// Return value >= 1, for valid non multi-time-domain Digital Setup object.
/// Return value >= 1, for valid multi-time-domain Digital Setup object.
/// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLDigitalSetupSupport::GetDataRatio(int domainIdx, int dataRatioIdx) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return pg -> GetDataRatio(domainIdx, dataRatioIdx);
    return 1;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the slice information for the Reference Domain and DataRatio. The reference is calculated
/// to be the highest DataRatio on the first Domain defined in the PatternSetup. If the PatternSetup is invalid
/// this method will return Domain 0 and DataRatio 0.
UTLDigitalSlice UTLDigitalSetupSupport::GetReferenceSlice() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL) {
        EV_Clocking *clocking = setup -> GetClockingControl();
        if (clocking != NULL)
            return UTLDigitalSlice(clocking -> GetReferenceDomainId(), clocking -> GetReferenceDataRatio());
    }
    return UTLDigitalSlice(0, 0);
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns the slice index for the Reference Domain and DataRatio. The reference is calculated
/// to be the highest DataRatio on the first Domain defined in the PatternSetup. If the PatternSetup is invalid
/// this method will return negative 1 (-1).
int UTLDigitalSetupSupport::GetReferenceSliceIndex() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL) {
        EV_Clocking *clocking = setup -> GetClockingControl();
        if (clocking != NULL)
            return clocking -> GetReferenceSliceIndex();
    }
    return -1;
}

// ---------------------------------------------------------------------------


/// @par
/// This method returns all the Pins of the Digital Setup object (includes all pattern pins and pins defined via the PinMode panel).
/// Return value is valid pins, for valid Digital Setup object.
/// Return value is invalid/empty pins, for invalid Digital Setup object.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLDigitalSetupSupport::GetPins() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL)
        return UTL_GetPinMLFromPgid((int)(setup -> GetPatSetupPgid()));
    return UTL_VOID;
}

// ---------------------------------------------------------------------------

/// @par
/// This method returns all the Pattern pins of the Digital Setup object (excludes non Pattern pins defined via the PinMode panel).
/// Return value is valid pins, for valid Digital Setup object.
/// Return value is invalid/empty pins, for invalid Digital Setup object.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLDigitalSetupSupport::GetPatternPins() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL)
        return UTL_GetPinMLFromPgid((int)(pg -> GetGroupPins()));
    return UTL_VOID;
}

// ---------------------------------------------------------------------------

/// @par
/// This method return Pins of the given digital slice of the Digital Setup object.
/// Return value is valid pins, for valid digSlice context.
/// Return value is invalid/empty pins, for invalid digSlice context or for invalid Digital Setup object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
///       Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLDigitalSetupSupport::GetPins(const UTLDigitalSlice& digSlice) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    EVP_PatternGroup *pg = (setup != NULL) ? (setup -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL) {
        int domain_index = pg -> GetDomainIndex(digSlice.GetDomainId());
	return pg -> GetDataRatioPinML(domain_index, digSlice.GetDataRatio());
    }
    return UTL_VOID;
}


// ---------------------------------------------------------------------------

int UTLDigitalSetupSupport::GetNumPatterns() const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL)
        return setup -> GetNumPatternListRows();
    return 0;
}

// ---------------------------------------------------------------------------

UTLBurstLoaderSupport UTLDigitalSetupSupport::GetPatternLoader(int index) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL) {
        const EV_PatternList *patlist = setup ->  GetPatternList();
        if (patlist != NULL) {
            const EV_PatternListRow *index_row = patlist->GetPatternListRow(index);
            if (index_row != NULL) {
                const UTL_BurstLoader *index_row_loader = index_row->GetLoader();
                if (index_row_loader != NULL) {
                    return UTLBurstLoaderSupport(index_row_loader -> GetLoaderId());
                }
            }
        }
    }
    return UTLBurstLoaderSupport();
}

// ---------------------------------------------------------------------------

bool UTLDigitalSetupSupport::GetA0Period(const UTL::StringS &syncRefName, UTL::FloatS& A0Period) const
{
    bool rval = false;
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL) {
        int ts_index = setup->GetSyncTimeSetIndex ((const char *)syncRefName);
        if (ts_index >= 0)
        {
            const Expr* A0PeriodExpr = setup->GetA0PeriodExpr(ts_index);
            if (A0PeriodExpr)
            {
                A0Period = A0PeriodExpr->GetValue();
                if(A0Period != TR_NO_FLOAT) {
                    rval = true;
                }
            }
        }
    }
    return rval;
}

// ---------------------------------------------------------------------------

UTLPatternSupport UTLDigitalSetupSupport::GetPattern(int index) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup != NULL) {
        const EV_PatternList *patlist = setup ->  GetPatternList();
        if (patlist != NULL) {
            const BaseSymbol *obj = patlist -> GetRowObject(index);
            if ((obj != NULL) && (obj -> GetType() == EV_TI_PATTERN)) {
                int id = ((EVO_TIPattern *)obj) -> GetTIPatternID();
                if (id >= 0)
                    return UTLPatternSupport(id);
            }
        }
    }
    return UTLPatternSupport();
}


// Modify the value of a WaveformSet period
// ---------------------------------------------------------------------------
void UTLDigitalSetupSupport::AdjustPeriod(const UTL::StringS& periodExprName, const UTL::FloatM& value)
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup)
        setup->AdjustPeriod(periodExprName, value);
}

void UTLDigitalSetupSupport::AdjustFrequency(const UTL::StringS& periodExprName, const UTL::FloatM& value)
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup)
        setup->AdjustFrequency(periodExprName, value);
}

// ---------------------------------------------------------------------------
// Get the value of a WaveformSet period. If the value has
// been modified, it will return the modified value, otherwise
// it will return the original programmed value.
UTL::FloatM UTLDigitalSetupSupport::GetPeriod(const UTL::StringS& periodExprName) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    return (setup ? setup->GetPeriod(periodExprName) : FloatM());
}

UTL::FloatM UTLDigitalSetupSupport::GetFrequency(const UTL::StringS& periodExprName) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    return (setup ? setup->GetFrequency(periodExprName) : FloatM());
}

// ---------------------------------------------------------------------------
// Modify the timing value of an edge within a WaveformSet
void UTLDigitalSetupSupport::AdjustTiming(const UTL::PinML& pins, const UTL::StringS& markerExprName, const UTL::FloatM& value)
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup)
        setup->AdjustTiming(pins, markerExprName, value);
}

// ---------------------------------------------------------------------------
// Modify the timing value of an edge within a WaveformSet
void UTLDigitalSetupSupport::AdjustTiming(const UTL::PinML& pins, const UTL::StringS& markerExprName, const UTL::FloatM1D& value)
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup)
        setup->AdjustTiming(pins, markerExprName, value);
}

// ---------------------------------------------------------------------------
// Get the timing value of an edge within a WaveformSet
UTL::FloatM1D UTLDigitalSetupSupport::GetTiming(const UTL::PinML& pins, const UTL::StringS& markerExprName) const
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    return (setup ? setup->GetTiming(pins, markerExprName) : FloatM1D());
}


/// Add the name of the Serdes Sequence, so TestResourceReport can be done of Serdes PatterSetup
void UTLDigitalSetupSupport::SubmitSerdesSequence(const UTL::StringS sequenceName)
{
    EVO_PatSetup *setup = utl_GetPatSetup(GetID());
    if (setup)
        setup->SubmitSerdesSequence(sequenceName);
}


// ---------------------------------------------------------------------------

/// @par
/// This method returns the active or currently running DigitalSetup identifier. The identifier
/// can be used to create a UTLDigitalSetupSupport instance or used to numerically tag and
/// store data associated with the DigitalSetup. If there is not a valid DigitalSetup active
/// this method will return UTLBaseWrapper::InvalidID.
/// @par
/// @code
/// UTLDigitalSetupSupport digSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
/// if (!digSupport.Valid()) return;
/// // Get the active digital setup pattern pins
/// const PinML digSetupPins = digSupport.GetPatternPins();
/// ...
/// @endcode
unsigned int UTLDigitalSetupSupport::GetActiveDigitalSetupId()
{
    EV_DigitalBase *DigitalBase = EV_CURTP -> GetActiveDigital();
    if (DigitalBase != NULL)
        return DigitalBase -> GetDigitalId();
    return UTLBaseWrapper::InvalidID;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

