/* *****************************************************************************

    File: FX1_ev_tester_config.cxx

    Created: Rajshri

    Purpose: Routines to setup and initialize static and dynamic configurations.

    History:

   ***************************************************************************** */

#include <tpa_bus.h>
#include <rtts_stubs.h>
#include <stdarg.h>
#include <sram.h>
#include <MemoryDescriptor.hxx>
#include <byteswap.h>

 // Temporary code - This need to be updated for FX1
#include <Vx6_PatternExec.hxx>

#define EV_BASE_PER_DELTA_MULTIPLIER      1.6e+8
#define EV_MIN_TIME_BETN_REFCLK_AND_FACB  0.5e-3
#define EV_INIT_BASE_PER -20
#define EV_INIT_BASE_PERHR -20L
#define EV_MAX_BID_WORDS (int32)((EV_SB_MAX_CONFIG + 3) / 4)
#define EV_MAX_BID_INDEX (EV_MAX_BID_WORDS - EVc_MAX_SRAM_CF)

#define EV_GET_STORED_CONFIG(xindex) (ev_sram_rword(EV_MAX_BID_INDEX - (xindex)))
#define EV_STORE_CONFIG(xindex,value) (ev_sram_wword(EV_MAX_BID_INDEX - (xindex), (value)))
#define EV_AD_5A 6
#define EV_AD_2V 4

extern const int MAX_DPS_CONTROLLERS;

static char IRLookup[] = {                                 // for PECFX as defined by rdbu
   EV_PE_R2uA,
   EV_PE_R2uA,
   EV_PE_R20uA,
   EV_PE_R200uA,
   EV_PE_R2mA,
   EV_PE_R25mA,
   EV_PE_R25mA,
   EV_PE_R25mA
};
static char FIRLookup[] = {                                // for PECFX as defined by rdbu
   EV_PE_RANGE_E,
   EV_PE_RANGE_E,
   EV_PE_RANGE_D,
   EV_PE_RANGE_C,
   EV_PE_RANGE_B,
   EV_PE_RANGE_A,
   EV_PE_RANGE_A,
   EV_PE_RANGE_A
};
static char IRLookupHS[] = {                               // for PECHS as defined by rdbu
   EV_PE_R2uA_HS,
   EV_PE_R2uA_HS,
   EV_PE_R20uA_HS,
   EV_PE_R200uA_HS,
   EV_PE_R2mA_HS,
   EV_PE_R32mA_HS,
   EV_PE_R32mA_HS,
   EV_PE_R32mA_HS
};
static char FIRLookupHS[] = {                             // for PECHS as defined by rdbu
   EV_PE_RANGE_N,
   EV_PE_RANGE_N,
   EV_PE_RANGE_M,
   EV_PE_RANGE_L,
   EV_PE_RANGE_K,
   EV_PE_RANGE_J,
   EV_PE_RANGE_J,
   EV_PE_RANGE_J
};

static char IRLookupHV[] = {                              // for PECHV as defined by rdbu
   EV_PE_R20uA_HV,
   EV_PE_R20uA_HV,
   EV_PE_R20uA_HV,
   EV_PE_R200uA_HV,
   EV_PE_R2mA_HV,
   EV_PE_R25mA_HV,
   EV_PE_R25mA_HV,
   EV_PE_R25mA_HV
};
static char FIRLookupHV[] = {                            // for PECHV as defined by rdbu
   EV_PE_RANGE_I,
   EV_PE_RANGE_I,
   EV_PE_RANGE_I,
   EV_PE_RANGE_H,
   EV_PE_RANGE_G,
   EV_PE_RANGE_F,
   EV_PE_RANGE_F,
   EV_PE_RANGE_F
};


//*****************************
#include <ev_stored_state.h>
//*****************************

static struct evC_bid_config_t evC_bid_config[MAX_BOARDS_PER_SYS/MAX_TPA];

static void ev_AddToSS (void *ptr, int size)
{
    tr_assert (Current_SS_Open != NULL);
    int32 *Ptr = (int32 *) ptr;
    int Size = size >> 2;
    for (int ii = 0; ii < Size; ii++)
	Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) Ptr + (ii * sizeof (int32)), Ptr[ii]);//32_to_64_porting
}

/* ***************************************************************************** */
/* ***************************************************************************** */

FatsptrData::
FatsptrData()
{
    Init();
}

void FatsptrData::
Init ()
{
    memset (BoardData, char(0), sizeof (BoardData));
    memset (BoardFlags, char(TRUE), sizeof (BoardFlags));
    memset (PinData, char(0), sizeof (PinData));
}

void FatsptrData::
SetBoard (int32 brd, int ptr)
{
    if ((brd >= 0) && (brd < (MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE))) {
	BoardFlags[brd] = TRUE;
	BoardData[brd] = ptr & EVr_FATSPTR_MASK;
    }
}

void FatsptrData::
SetPin (int32 brd, int32 tpin, int ptr)
{
    if ((brd >= 0) && (brd < (MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE)) &&
	(tpin >= 0) && (tpin < MAX_TESTER_PINS)) {
	if (BoardFlags[brd] == TRUE) {
	    BoardFlags[brd] = FALSE;
	    int board_channel = brd * PINS_PER_PE;
	    for (int ii=0; ii<PINS_PER_PE; ii++)
		PinData[board_channel+ii] = BoardData[brd];
	}
	PinData[tpin] = ptr & EVr_FATSPTR_MASK;
    }
}

char FatsptrData::
Get (int tpin) const
{
    int32 ret = 0;
    if ((tpin >= 0) && (tpin < MAX_TESTER_PINS)) {
	int brd = tpin / PINS_PER_PE;
	ret = (BoardFlags[brd] == TRUE) ? BoardData[brd] : PinData[tpin];
    }
    return ret;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

ev_EMREventData::
ev_EMREventData()
{
    Init(FALSE);
}

void ev_EMREventData::
Init (boolean ClearHW)
{
    TR_DEBUG1 (PAT_SIM, BIT_4, 0, "Init ClearHW: %s", ClearHW ? "TRUE " : "FALSE");
    if (ClearHW == TRUE) {
	if ((StatusFlags & ev_EMR_Valid) != 0) {
	    for (int site=0; site<ev_MaxSite; site++) {
		if ((SiteFlags[site] & ev_EMR_Valid) != 0) {
		    if ((SiteFlags[site] & ev_EMR_Dirty) != 0) {
			ProgramEvents (site, ev_EMR_UNSET_EVENTS);
			Resolve (site);
		    }
		    ProgramEvents (site, ev_EMR_UNSET_EVENTS);
		}
	    }
	}
    }

    StatusFlags = ev_EMR_Virgin;
    memset (SiteFlags, char(ev_EMR_Virgin), sizeof (SiteFlags));
    memset (PinData, char(0), sizeof (PinData));
}

boolean ev_EMREventData::
IsEMRUsed () const
{
    TR_DEBUG1 (PAT_SIM, BIT_4, 0, "IsEMRUsed: 0x%08x", StatusFlags);
    if ((StatusFlags & ev_EMR_Valid) != 0)
	return TRUE;
    return FALSE;
}

int ev_EMREventData::
RegNameToIndex (reg_names reg, boolean t13)
{
    switch (reg) {
        case TGD12EV: return (t13 == TRUE ? 0 : 1);
        case TGD34EV: return (t13 == TRUE ? 2 : 3);
        case TGR12EV: return (t13 == TRUE ? 4 : 5);
        case TGR34EV: return (t13 == TRUE ? 6 : 7);
        default: return -1;
    }
    return -1;
}

void ev_EMREventData::
SetEvent (int pin, int event, reg_names reg, boolean t13, boolean doSS)
{
    TR_DEBUG5 (PAT_SIM, BIT_5, 0, "SetEvent pin: %4d, event: %4d, reg: %10s, t13: %s, doSS: %s",
	       pin, event, EV_NS(reg_info[reg].name), t13 ? "TRUE " : "FALSE", doSS ? "TRUE " : "FALSE");
    int ltsa = ev_conf.GetCachedFATSPTR(pin);
    if ((pin >= 0) && (pin < MAX_TESTER_PINS) && (ltsa >= 0) && (ltsa < TOTAL_TIMING_SETS)) {
	int tg_index = RegNameToIndex (reg, t13);
	if ((tg_index >= 0) && (tg_index < EVc_MAX_TG_MARKERS)) {
	    int site = ev_conf.GetSite (pin);
	    if ((site >= 0) && (site < ev_MaxSite)) {

		if (PinData[pin].Events[ltsa][tg_index] != event) {
		    PinData[pin].Events[ltsa][tg_index] = event;
		    if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
			Current_SS_Open -> Write (ev_sb_blk::CatchUpdate,  reinterpret_cast<uintptr_t>(&PinData[pin].Events[ltsa][tg_index]), event);  // 32_to_64_porting
		    ev_EMRFlags flags = ev_EMRFlags (ev_EMR_Valid | ev_EMR_Dirty);

		    if (PinData[pin].Flags != flags) {
			PinData[pin].Flags = flags;
			if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
			    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate,  reinterpret_cast<uintptr_t>(&PinData[pin].Flags), flags);  // 32_to_64_porting
		    }

		    if (SiteFlags[site] != flags) {
			SiteFlags[site] = flags;
			if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
			    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&SiteFlags[site]), flags); // 32_to_64_porting
		    }

		    if (StatusFlags != flags) {
			StatusFlags = flags;
			if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
			    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&StatusFlags), flags); // 32_to_64_porting
		    }
		}
	    }
	}
    }
}

void ev_EMREventData::
ClearEvent (int pin, reg_names reg, boolean t13)
{
    TR_DEBUG3 (PAT_SIM, BIT_5, 0, "ClearEvent pin: %4d, reg: %10s, t13: %s", pin, EV_NS(reg_info[reg].name), t13 ? "TRUE " : "FALSE");
    if ((StatusFlags & ev_EMR_Valid) != 0) {
	if ((pin >= 0) && (pin < MAX_TESTER_PINS)) {
	    if ((PinData[pin].Flags & ev_EMR_Valid) != 0) {
		int ltsa = ev_conf.GetCachedFATSPTR(pin);
		int tg_index = RegNameToIndex (reg, t13);
		if ((ltsa >= 0) && (ltsa < TOTAL_TIMING_SETS) && (tg_index >= 0) && (tg_index < EVc_MAX_TG_MARKERS)) {
		    if (PinData[pin].Events[ltsa][tg_index] != 0) {
			PinData[pin].Events[ltsa][tg_index] = 0;
			SetStatus (ev_EMR_Dirty);
			SetStatus (pin, ev_EMR_Dirty);
			SetSiteStatus (ev_conf.GetSite (pin), ev_EMR_Dirty);
		    }
		}
	    }
	}
    }
}

void ev_EMREventData::
Resolve (int site)
{
    TR_DEBUG2 (PAT_SIM, BIT_4, 0, "ResolveEvents site: %2d (0x%08x)", site, GetSiteStatus (site));
    if ((StatusFlags & ev_EMR_Dirty) == 0)
	return;

    int index = 0;
    if ((site >= 0) && (site < ev_MaxSite)) {
	if ((SiteFlags[site] & ev_EMR_Resolve) == ev_EMR_Resolve) {
	    for (int pin = 0; pin<MAX_TESTER_PINS; pin++) { // HELP needs a pin site list
		if (ev_conf.GetSite(pin) != site)
		    continue;
		if ((PinData[pin].Flags & ev_EMR_Resolve) == ev_EMR_Resolve) {
		    PinData[pin].NumResolvedLtsa = 0;
		    for (int ltsa=0; ltsa<TOTAL_TIMING_SETS; ltsa++) {
			boolean init_ltsa = TRUE;
			for (int tg=0; tg<EVc_MAX_TG_MARKERS; tg++) {
			    if (PinData[pin].Events[ltsa][tg] != 0) {
				if (init_ltsa == TRUE) {
				    index = PinData[pin].NumResolvedLtsa;
				    PinData[pin].ResolvedRegs[index].Init();
				    PinData[pin].ResolvedRegs[index].Ltsa = ltsa + 64;
				    PinData[pin].NumResolvedLtsa++;
				    init_ltsa = FALSE;
				}
				int reg_event_data = (tg & 0x1) ? ((PinData[pin].Events[ltsa][tg] << 16) | 0x200000) : (PinData[pin].Events[ltsa][tg] | 0x20);
				PinData[pin].ResolvedRegs[index].RegData[tg/2] |= reg_event_data;
			    }
			}
		    }
		    ResetStatus (pin, ev_EMR_Dirty);
		}
	    }
	    ResetSiteStatus (site, ev_EMR_Dirty);
	    // check remaining sites for dirty bit and reset the global dirty if applicable
	    boolean global_dirty = FALSE;
	    for (int site_index=0; site_index<ev_MaxSite; site_index++) {
		if ((SiteFlags[site_index] & ev_EMR_Dirty) != 0) {
		    global_dirty = TRUE;
		    break;
		}
	    }
	    if (global_dirty == FALSE) {
		ResetStatus (ev_EMR_Dirty);
	    }
	}
    }
}

void ev_EMREventData::
ProgramEvents (int site, ev_EMRAction Action)
{
    TR_DEBUG3 (PAT_SIM, BIT_4, 0, "ProgramEvents site: %2d (0x%08x), action: %d", site, GetSiteStatus (site), Action);
    if ((Action == ev_EMR_UNSET_EVENTS) || (Action == ev_EMR_SET_EVENTS)) {
	int mask = (Action == ev_EMR_UNSET_EVENTS) ? 0x200020 : 0xffffffff;
	int dcl_pin = -1;
        TPAPinIterator DclPinsIter(cxt -> init_dcl_pins);
        while ((dcl_pin = DclPinsIter.Next ()) != TR_NULL_PIN) {
            evPin DclPin ((EV_Pgid)(dcl_pin));
            int pin = DclPin.MapToTestCh(site + 1);
	    if ((Action == ev_EMR_UNSET_EVENTS) && cxt -> GetSiteManager().IsActiveSharedChannel(pin))
		continue;				// Can't disable shared pins that are active on other sites
	    for (int index=0; index<PinData[pin].NumResolvedLtsa; index++) {
		tr_write (FATSPTR, pin, (0x80 | PinData[pin].ResolvedRegs[index].Ltsa));
		for (int reg = 0; reg < EVc_MAX_TG_MARKERS/2; reg++) {
		    if (PinData[pin].ResolvedRegs[index].RegData[reg] != 0) {
			switch (reg) {
  		            case 0:
				tr_write (TGD12EV, pin, (mask & PinData[pin].ResolvedRegs[index].RegData[reg]));
				break;
  		            case 1:
				tr_write (TGD34EV, pin, (mask & PinData[pin].ResolvedRegs[index].RegData[reg]));
				break;
  		            case 2:
				tr_write (TGR12EV, pin, (mask & PinData[pin].ResolvedRegs[index].RegData[reg]));
				break;
  		            case 3:
				tr_write (TGR34EV, pin, (mask & PinData[pin].ResolvedRegs[index].RegData[reg]));
				break;
		            default:
			        break;
			}
		    }
		}
	    }
	}
    }
}

void ev_EMREventData::
SetStatus (int pin, int bits)
{
    if ((pin >= 0) && (pin < MAX_TESTER_PINS))
	PinData[pin].Flags = ev_EMRFlags (PinData[pin].Flags | bits);
}

ev_EMRFlags ev_EMREventData::
GetStatus (int pin) const
{
    if ((pin >= 0) && (pin < MAX_TESTER_PINS))
	return PinData[pin].Flags;
    return  ev_EMR_Virgin;
}

void ev_EMREventData::
ResetStatus (int pin, int bits)
{
    if ((pin >= 0) && (pin < MAX_TESTER_PINS))
	PinData[pin].Flags = ev_EMRFlags (PinData[pin].Flags & ~bits);
}

void ev_EMREventData::
SetSiteStatus (int site, int bits)
{
    if ((site >= 0) && (site < ev_MaxSite))
	SiteFlags[site] = ev_EMRFlags (SiteFlags[site] | bits);
}

ev_EMRFlags ev_EMREventData::
GetSiteStatus (int site) const
{
    if ((site >= 0) && (site < ev_MaxSite))
	return SiteFlags[site];
    return  ev_EMR_Virgin;
}

void ev_EMREventData::
ResetSiteStatus (int site, int bits)
{
    if ((site >= 0) && (site < ev_MaxSite))
	SiteFlags[site] = ev_EMRFlags (SiteFlags[site] & ~bits);
}

void ev_EMREventData::
DebugDump ()
{
    fprintf (stderr, "\nStatusFlags = 0x%08x\n", GetStatus());
    for (int site=0; site<ev_MaxSite; site++)
	fprintf (stderr, "SiteFlags[%2d] = 0x%08x\n", site, GetSiteStatus(site));
    fprintf (stderr, "\n");

    fprintf (stderr, "pin  flags       site  - ltsa  tgd1  tgd2  tgd3  tgd4  tgr1  tgr2  tgr3  tgr4\n");
    for (int pin=0; pin<MAX_TESTER_PINS_ARRAYSIZE; pin++) {
	boolean printed_pin_header = FALSE;
	if (PinData[pin].Flags != 0) {
	    fprintf (stderr, "%3d  0x%08x  %4d\n", pin, GetStatus(pin), ev_conf.GetSite(pin));
	    printed_pin_header = TRUE;
	}
	for (int ltsa=0; ltsa<TOTAL_TIMING_SETS; ltsa++) {
	    for (int tg=0; tg<EVc_MAX_TG_MARKERS; tg++) {
		if (PinData[pin].Events[ltsa][tg] != 0) {
		    if (printed_pin_header == FALSE) {
			fprintf (stderr, "%3d  0x%08x  %4d\n", pin, GetStatus(pin), ev_conf.GetSite(pin));
		    }
		    fprintf (stderr, "                         %4d  ", ltsa);
		    for (int tg_index=0; tg_index<EVc_MAX_TG_MARKERS; tg_index++) {
			fprintf (stderr, "%4d  ", PinData[pin].Events[ltsa][tg_index]);
		    }
		    fprintf (stderr, "\n");
		    break;
		}
	    }
	}
    }
    fprintf (stderr, "\n");

    // dump out the resolved list
    for (int pin=0; pin<MAX_TESTER_PINS_ARRAYSIZE; pin++) {
	for (int index=0; index<PinData[pin].NumResolvedLtsa; index++) {
	    fprintf (stderr, "Pin: %d, ResolvedRegs[%d] Ltsa: %d = ", pin, index, PinData[pin].ResolvedRegs[index].Ltsa);
	    for (int reg=0; reg<EVc_MAX_TG_MARKERS/2; reg++) {
		fprintf (stderr, "0x%08x  ", PinData[pin].ResolvedRegs[index].RegData[reg]);
	    }
	    fprintf (stderr, "\n");
	}
    }
    fprintf (stderr, "\n\n");
}

/* ***************************************************************************** */
/* ***************************************************************************** */

ev_FX2RTD::
ev_FX2RTD() : NeedsInit (true)
{
}

ev_FX2RTD::
~ev_FX2RTD()
{
}

void ev_FX2RTD::
Init ()
{
    MaxRow = 0;
    memset (TesterChannelFlags, char(0), sizeof (TesterChannelFlags));
    NeedsInit = false;
}

void ev_FX2RTD::
AddChannel (int channel)
{
    if (NeedsInit == true)
	Init();
    if ((channel >= 0) && (channel < MAX_TESTER_PINS_ARRAYSIZE)) {
	int row_index = channel >> 5;  // same as "channel / 32"
	int bit_index = channel & 0x1f;
	TesterChannelFlags[row_index] |= (0x1 << bit_index);
	if (row_index >= MaxRow)
	    MaxRow = row_index+1;
    }
}

void ev_FX2RTD::
WriteRTD () const
{
    int half_num_boards = MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE / 4;  // 1024 / 16 / 4 = 16
    for (int row=0; row<half_num_boards; row++) {
	if (row > MaxRow)
	    break;
	if (TesterChannelFlags[row] ^ TesterChannelFlags[row+16]) {
	    // There are differences between lower and upper channels
	    for (int bit=0; bit<32; bit++) {
		int32 src_channel = -1;
		int32 dest_channel = -1;
		int32 mask = 0x1 << bit;
		if ((TesterChannelFlags[row] & mask) != (TesterChannelFlags[row+16] & mask)) {
		    if ((TesterChannelFlags[row] & mask) != 0) {
			// an FX2 channel in the range of 0-511 is used, and there
			// is no channel mate in the 512-1024 range
			src_channel = (row * 32) + bit;
			dest_channel = ((row+16) * 32) + bit;

		    }
		    else {
			// an FX2 channel in the range of 512-1024 is used, and there
			// is no channel mate in the 0-511 range
			src_channel = ((row+16) * 32) + bit;
			dest_channel = (row * 32) + bit;
		    }
		}
		if (dest_channel != -1) {
		    tr_float_t RTD = TR_NO_FLOAT; // default to bad value
		    // If FocusCal is set, get the RTD for the "destination channel"  from it. Focus
		    // cal is responsible for using the same 5ns counter value for both pin mates.
		    if (cxt -> CurrentFocusCal != NULL) {
			RTD = cxt -> CurrentFocusCal -> GetRTD (dest_channel);
		    }
		    // If RTD is still invalid, it implies that the "destination channel" is not used by
		    // this focus cal setup. In this case use the "source channel" value for the
		    // "destination channel" rtd value.
		    if (RTD == TR_NO_FLOAT) {
			if (cxt -> CurrentFocusCal != NULL) {
			    RTD = cxt -> CurrentFocusCal -> GetRTD (src_channel);
			}
			if (RTD == TR_NO_FLOAT) {
			    if (ev_scal.GetTiming () != NULL) {
				RTD = ev_scal.GetTiming () -> GetRTD (src_channel);
			    }
			}
		    }
		    // Update the RTD, only if it's a valid value
		    if (RTD != TR_NO_FLOAT) {
			evReg.Write (FAPRTD, dest_channel, int32 (RTD * ev_conf.GetMarkerMulti () + 0.5));
		    }
		}
	    }
	}
    }
}

void ev_FX2RTD::
DebugDump () const
{
    fprintf (stdout, "\nFX2RTD Channel Dump (MaxRow: %d, NeedsInit: %s)\n\n", MaxRow, EV_NS(NeedsInit ? "TRUE" : "FALSE"));
    fprintf (stdout, "                         1111111111222222222233 \n");
    fprintf (stdout, " Channels      01234567890123456789012345678901 \n");
    fprintf (stdout, " ------------  -------------------------------- \n");

    int half_num_boards = MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE / 4;  // 1024 / 16 / 4 = 16 cards
    for (int row=0; row<half_num_boards; row++) {
	if ((TesterChannelFlags[row] != 0) || (TesterChannelFlags[row+16] != 0)) {

	    // dump the lower channels (from 0-511)
	    fprintf (stdout, " %4d - %4d   ", (row * 32), (row * 32 + 31));
	    for (int bit=0; bit<32; bit++) {
		char flag = (TesterChannelFlags[row] & (0x1 << bit)) ? 'x' : '.';
		fprintf (stdout, "%c", flag);
	    }
	    fprintf (stdout, " (row: %2d)\n", row);

	    // dump the upper channels (from 512-1024)
	    fprintf (stdout, " %4d - %4d   ", ((row+16) * 32), ((row+16) * 32 + 31));
	    for (int bit=0; bit<32; bit++) {
		char flag = (TesterChannelFlags[row+16] & (0x1 << bit)) ? 'x' : '.';
		fprintf (stdout, "%c", flag);
	    }
	    fprintf (stdout, " (row: %2d)\n", row+16);
	}
    }
}


/* ***************************************************************************** */
/* ***************************************************************************** */

/* *****************************************************************************
   Routine: evC_bid_array_find
   Purpose: find first instance of a board type in the config array
   ***************************************************************************** */

int32 evC_bid_array_find(evC_board_cat_t type)
{
  int32 ii = 0;
  int32 elements = 0;

  for (ii = 0; evC_bid_config[ii].reg != 0; ii++) {
      if (evC_bid_config[ii].category == type)		/* match found */
          return(elements);
      elements += evC_bid_config[ii].per_tpa;
  }
  return(0);
}

void EV_TpaDConfig::
SetPPmuMeasRange (int32 pin, int32 range_bits, boolean doSS)
{
   if ((pin >= 0) && (pin < PPMU_PER_TPA)) {            // This routine is intimate with the PEPMEM register. The
      ByteOrderLongs Bytes( PPmuMeasRange[pin] );      // upper two byte of PPmuMeasRange are used as a cache.
      char new_mode;

      if (range_bits & BIT_13) {                         /* measure mode changing */
         new_mode = (range_bits >> 12) & 1;              /* 0 = measure current; 1 = measure voltage */
         if (!new_mode){
	    if ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
	        Bytes[3] = IRLookupHV[ Bytes[1] & 0x7 ];
	    else if ((ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 ))
	        Bytes[3] = IRLookupHS[ Bytes[1] & 0x7 ];
	    else
	        Bytes[3] = IRLookup[ Bytes[1] & 0x7 ];
	 }
         else {
	     if ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
	       Bytes[3] = EV_PE_VOL_HV;
	     else if ((ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 ))
	       Bytes[3] = EV_PE_VOL_HS;
	     else
	       Bytes[3] = EV_PE_VOLTAGE;
	 }

         Bytes[0] = new_mode;
      }

      if (range_bits & BIT_11) {			 /* current range changing */
         Bytes[1] = (range_bits & 0x700)>>8;
         if (!Bytes[0]){
	    if ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
	        Bytes[3] = IRLookupHV[ Bytes[1] & 0x7 ];
	    else if ((ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 ))
	        Bytes[3] = IRLookupHS[ Bytes[1] & 0x7 ];
	    else	                         /* In measure current mode */
	        Bytes[3] = IRLookup[ Bytes[1] & 0x7 ];
	 }
      }
      if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
         Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&PPmuMeasRange[pin]), PPmuMeasRange[pin]);
   }
}


int32 EV_TpaDConfig::
GetPPmuFrcRange (int32 pin) const
{
    if ((pin >= 0) && (pin < PPMU_PER_TPA))
	return PPmuForceRange[pin] & 0xFF;		/* calculated calibration range is in first byte */
    return 0;
}

void EV_TpaDConfig::
SetPPmuFrcRange (int32 pin, int32 range_bits, boolean doSS)
{
   if ((pin >= 0) && (pin < PPMU_PER_TPA)) {
      /* This routine is intimate with the PEPPMUFI register. The
         upper two byte of PPmuForceRange are used as a cache. */
      ByteOrderLongs Bytes( PPmuForceRange[pin] );

      if (range_bits & BIT_11) {				/* current range changing */
         Bytes[1] = (range_bits & 0x700)>>8;
	 if ( ev_conf.GetFXBoardChanMap(pin) == EVb_PECFXHV )
	     Bytes[3] = FIRLookupHV[ Bytes[1] & 0x7 ];
	 else if ((ev_conf.GetFXBoardChanMap(pin) == EVb_PECHS ) || (ev_conf.GetFXBoardChanMap(pin) == EVb_PECFX2 ))
	     Bytes[3] = FIRLookupHS[ Bytes[1] & 0x7 ];
	 else
	     Bytes[3] = FIRLookup[Bytes[1] & 0x7];
      }
      if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
       Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&PPmuForceRange[pin]), PPmuForceRange[pin]);   // 32_to_64_porting
   }
}

tr_float_t EV_TpaDConfig::
GetPPmuVForce (int32 pin) const
{
    if ((pin >= 0) && (pin < PPMU_PER_TPA))
	return PpmuForceVValue[pin];
    return 0;
}

void EV_TpaDConfig::
SetPPmuVForce (int32 pin, tr_float_t value)
{
    if ((pin >= 0) && (pin < PPMU_PER_TPA))
	PpmuForceVValue[pin] = value;
}

void evC_CheckForAPG()
{

        ev_conf.ResetConfigFlagBit(EVc_APG_FLAG);
        return;
}


void evC_BID_exceptions ()
{
    int flags = 0;
    ev_conf.SetConfigFlags (flags);
    TR_DEBUG1 (EV_LOAD_TPA_CONFIG, BIT_4, 0, "Exit evC_BID_exceptions () - flags = 0x%X", flags);
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ProgramBasePeriod (int64 steps)
// Programs the FX1 base period. It is derived from the TMBD REFCLK rider card.
{
    // Program the clock:
    ev_set_refclk_freq (0, steps);

    // Compute the FACB early reset time:
    static double last_base_per = 0.0;
    double        base_period_delta = 0.0;
    double        freq = PTS_CLOCK_DEFAULT - double(steps) / BASE_PERIOD_STEP_RATIO;
    double        base_per = 1 / (freq * PTS_TO_TGEN_CONVERSION_FACTOR);
    if (last_base_per >= MIN_BASE_PERIOD && last_base_per <= MAX_BASE_PERIOD_5P
        && base_per >= MIN_BASE_PERIOD && base_per <= MAX_BASE_PERIOD_5P)
        base_period_delta = (last_base_per > base_per) ?
	    (last_base_per - base_per) : (base_per - last_base_per);

    // Memorize this base period so we can compute the delta the next time:
    last_base_per = base_per;

    double current_time = ev_GetTime ();
    // Formula for FACB reset offset = (delta in BasePeriod) * 1.6e+8 + 0.5e-3
    double early_reset_time = current_time + EV_MIN_TIME_BETN_REFCLK_AND_FACB +
                              (base_period_delta * EV_BASE_PER_DELTA_MULTIPLIER);
    TR_DEBUG2 (CLOCK, BIT_13, 0, "-->>current_time = %f<<-->> early_reset_time= %f<<--", current_time, early_reset_time);
    Vx6_pat_exec_comm_struct::GetComm().SetFacbResetTime (early_reset_time);
}

int64 global_base_steps = -1L;	// declared global, since tr_system_reset also needs to reset it

void EV_TpaDConfig::
SetBasePeriodHR(long double bp_val)
{
    long double freq = (long double)(1.0 / (bp_val * 32.0));		// 32 is ratio between 20ns and 625ps
    int64 steps = int64 (((50.0e6 - freq) * HR_BASE_PER_STEPS) + 0.5);
    SetBasePeriodHR (steps);
    UpdateRTD ();
}

bool EV_TpaDConfig::
SetBasePeriodHR (int64 base_steps)
{
    if (base_steps < 0) {
	base_steps = 0;		// Protect against floating point error when using write_float service to program BASE_PER
    }
    if ((base_steps != BasePeriodSteps.Bit64) || ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))) {
	/* init = TRUE, indicates that the register interface may not be available yet */
	bool init = (base_steps == EV_INIT_BASE_PERHR) ? true : false;
	if ((ConfigFlags & EVc_USING_PTS) == 0)
	    base_steps = 0;

	BasePeriodSteps.Bit64 = init ? 0L : base_steps;

    	PrevMarkerLSB = MarkerLSB;  /* this LSB was used to scale all present RtdValue values */

	double freq = double (PTS_CLOCK_DEFAULT - (double (base_steps) / HR_BASE_PER_STEPS));
    	BasePeriod = double (1.0 / (freq * PTS_TO_TGEN_CONVERSION_FACTOR));
    /*
     * LSB should scale as a function of base period programmed. For example, if the base
     * period changes by 10% from 1nS to 1.1nS, the LSB should scale by 10%.
     */
	MarkerLSB = EVr_DNT_MARKER_LSB * (1.0 + ((BasePeriod - MIN_BASE_PERIOD) * LSB_SCALING_MULTIPLIER));
    	PeriodLSB = EVr_DNT_PERIOD_LSB * (1.0 + ((BasePeriod - MIN_BASE_PERIOD) * LSB_SCALING_MULTIPLIER));

    /*
     * These multiplier are for dividing the user value by the LSB to obtain the appropiate
     * register binary value.
     */
    	MarkerMulti = 1.0 / MarkerLSB;
    	PeriodMulti = 1.0 / PeriodLSB;
	PeriodOffset = BasePeriod * NUM_BASE_TICKS;
	if (!init) {
		// We need to execute the setup even during StoredState generation but the StoredState is
		// designed to store the Base Period information but with the enVision sequence. The Unison
		// sequence is different and incompatible with saving the Base Period in the Stored state. So
		// during Stored State generation we want to execute the Base Period but we do not want it
		// saved into the Stored State. The logic below gives us that behavior.
            ev_StoredState *save_SS = NULL;
            if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
                save_SS = Current_SS_Open;
                Current_SS_Open = NULL;
                ev_SwitchToNormal();
            }
	    ProgramBasePeriod (BasePeriodSteps.Bit64);
	    global_base_steps = BasePeriodSteps.Bit64;	// Update the global_base_steps as reset is done to FACB
	    evReg.Write(RESET, 0, 0x64000000);		/* reset FAC, REG, and REGCAP FPGAs (includes send/capture FPGA) */
	    evReg.Write(RESET, 0, 0x10000000);		/* reset half clock */
	    ev_delay (100e-6);
	    ev_conf.Update_REGSEGID ();			// Update _REGSEGID to be in sync with SEGID
            if (save_SS != NULL) {
                Current_SS_Open = save_SS;
                ev_SwitchToSS();
            }
	}
    	SpanRatio = int32 ((BasePeriod - MIN_BASE_PERIOD) * 3.2 * MarkerMulti);  //The 3.2 is the default RTD of 3.2nS
    	TR_DEBUG6 (CLOCK, BIT_13, 0, "BasePeriod %sS, MarkerLSB %sS, PeriodLSB %sS, Marker Multiplier %s, Period Multiplier %s, SpanRatio %d",
		feng (BasePeriod), feng (MarkerLSB), feng (PeriodLSB), feng (MarkerMulti), feng (PeriodMulti), SpanRatio);
    	if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
            for (int zz = 0; zz < sizeof(BasePeriodSteps)/sizeof(BasePeriodSteps.Bit32[0]); zz++)
	        ev_AddToSS (&BasePeriodSteps.Bit32[zz], sizeof (BasePeriodSteps.Bit32[zz]));
	    ev_AddToSS (&PrevMarkerLSB, sizeof (PrevMarkerLSB));
	    ev_AddToSS (&BasePeriod, sizeof (BasePeriod));
	    ev_AddToSS (&MarkerLSB, sizeof (MarkerLSB));
	    ev_AddToSS (&PeriodLSB, sizeof (PeriodLSB));
	    ev_AddToSS (&PeriodOffset, sizeof (PeriodOffset));
	    ev_AddToSS (&MarkerMulti, sizeof (MarkerMulti));
	    ev_AddToSS (&PeriodMulti, sizeof (PeriodMulti));
	    ev_AddToSS (&SpanRatio, sizeof (SpanRatio));
	}
	return true;
    }
    else {
	// Fire the FACB reset, if needed (while generating StoredState and during execution of RTV)
	if ((base_steps != EV_INIT_BASE_PERHR) && (base_steps != global_base_steps)) {
	    TR_DEBUG2 (CLOCK, BIT_13, 0, "Global base_steps(%d) != global_base_steps(%d) : _FCRESET and delay called", base_steps, global_base_steps);
	    global_base_steps = BasePeriodSteps.Bit64;	// Update the global_base_steps as reset is done to FACB
	    ProgramBasePeriod (BasePeriodSteps.Bit64);
            evReg.Write(RESET, 0, 0x64000000);          /* reset FAC, REG, and REGCAP FPGAs (includes send/capture FPGA) */
	    evReg.Write(RESET, 0, 0x10000000);		/* reset half clock */
	    ev_delay (100e-6);		// Delay to let FACB stablize after its reset is hit
	    ev_conf.Update_REGSEGID ();			// Update _REGSEGID to be in sync with SEGID
	}
    }
    return false;
}

boolean EV_TpaDConfig::
SetBasePeriod (int32 base_steps32)
{
    double val = double(base_steps32) * LR2HR_BASEPER_MULTIPLIER;
    int64 base_steps = int64(val + 0.5);
    return boolean(SetBasePeriodHR(base_steps));
}

/* *****************************************************************************
   Routine: ev_load_tpa_config
   Purpose: Routine to load user config data to TPA dynamic and static config.
   ***************************************************************************** */
void ev_load_tpa_config(int32 mode, void *config, int32 size)
{

  RTTS_TRACE3(EV_LOAD_TPA_CONFIG,"  evC_load_tpa_config(%d, 0x%08X, %d)",mode,config,size);

  int32 ii = 0;

  if (mode == EVc_HS_PIN_CONFIG) {  /* load the HSDC board to FARM board instance mapping */

  } else if (mode == EVc_HV_PIN_CONFIG)
      {  /* load the FARM board to HVDP board instance mapping */
      } else if (mode == EVc_PPMU_CONFIG)
      {
	  struct evC_ppmu_limits *ppmu_lim = (struct evC_ppmu_limits*)config;
	  ev_conf.MinPpmuFV = ppmu_lim->min_ppmu_fv;
	  ev_conf.MaxPpmuFV = ppmu_lim->max_ppmu_fv;
	  ev_conf.MinPpmuMV = ppmu_lim->min_ppmu_mv;
	  ev_conf.MaxPpmuMV = ppmu_lim->max_ppmu_mv;
	  ev_conf.MinPpmuFI = ppmu_lim->min_ppmu_fi;
	  ev_conf.MaxPpmuFI = ppmu_lim->max_ppmu_fi;
	  ev_conf.MinPpmuMI = ppmu_lim->min_ppmu_mi;
	  ev_conf.MaxPpmuMI = ppmu_lim->max_ppmu_mi;
      } else if (mode == EVc_GTO_PIN_CONFIG)
      {
      } else {

  struct tester_config_struct *cf = (struct tester_config_struct *)config;


  tr_assert(size == sizeof(struct tester_config_struct));
  tr_assert(cf != NULL);
  tr_assert(((cf->test_head >= 0) && (cf->test_head < MAX_TEST_HEAD)));

  if (mode == EVc_PHYSICAL_CONFIG)
      {
          tpa_cf->system_type = cf->tester_type;
          tpa_cf->baseline = cf->baseline;
// 	  tpa_cf->ValidBaselineForHWSS = cf->valid_baseline_for_hw_ss; HELP SS
          tpa_cf->test_heads = cf->max_test_head;
          tpa_cf->split_mem = cf->split_mem;
          tpa_cf->BusType = cf->bus_type;
	  tpa_cf->DvmHwDecompress = cf->dvm_hw_decompress;

          if (ev_sram_rword(EVc_SYS_TYPE) != cf->tester_type)
              ev_sram_wword(EVc_SYS_TYPE, cf->tester_type);
						/* get largest pin count */
          tpa_cf->max_installed_pins = ((cf->head[0].max_pin > cf->head[1].max_pin) ? cf->head[0].max_pin : cf->head[1].max_pin);
          tpa_cf->max_installed_pins -= (physical_tpa_number * PINS_PER_TPA);	/* make tpa adjustment */
          if (tpa_cf->max_installed_pins < 0)
              tpa_cf->max_installed_pins = 0;
          if (tpa_cf->max_installed_pins > PINS_PER_TPA)
              tpa_cf->max_installed_pins = PINS_PER_TPA;
	  if (tpa_cf->max_installed_pins == 0) {
              tpa_cf->max_installed_pins = 512;
	  }

          int32  currentDps    = 0;
          int32  dpsController = 0;
          for( dpsController = 0; dpsController < MAX_DPS_CONTROLLERS; dpsController++ )
          {
             ii = 0;
             switch(cf->ps_type[dpsController])
             {
                case EVd_SOVI:			// Synchro OVI
                while( ii < DPS_PER_SOVI ) {
                   tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
                   tpa_cf->dps_range[currentDps] = NULL;
                   currentDps++;
                   ii++;
                }
                break;

                case EVd_SVI16:			// Synchro VI16
                while( ii < DPS_PER_SVI16 ) {
                   tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
                   tpa_cf->dps_range[currentDps] = NULL;
                   currentDps++;
                   ii++;
                }
                break;
	     case EVd_SVI16B:			// Synchro VI16B
		 while( ii < DPS_PER_SVI16B ) {
		     tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
		     tpa_cf->dps_range[currentDps] = NULL;
		     currentDps++;
		     ii++;
		 }
		 break;
	       case EVd_HCOVI:
		 while( ii < DPS_PER_HCOVI ) {
                   tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
                   tpa_cf->dps_range[currentDps] = NULL;
                   currentDps++;
                   ii++;
                }
                break;

		// if the controller is not installed then fill it's dps'
                // slots with null data
                default:
                // the first dps' are SOVI
                if( dpsController < MAX_SOVI ) {
                   while( ii < DPS_PER_SOVI) {
                      tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
                      tpa_cf->dps_range[currentDps] = NULL;
                      currentDps++;
                      ii++;
                   }
                }
		else  //  VI16  controller
		if (dpsController < (MAX_SOVI + MAX_SVI16)) {
		    while( ii < DPS_PER_SVI16) {
                      tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
                      tpa_cf->dps_range[currentDps] = NULL;
                      currentDps++;
                      ii++;
                   }
                }
		else  //  VI16B  controller
		if (dpsController < (MAX_SOVI + MAX_SVI16 +MAX_SVI16B)) {
		    while( ii < DPS_PER_SVI16B) {
                      tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
                      tpa_cf->dps_range[currentDps] = NULL;
                      currentDps++;
                      ii++;
                   }
                }
		else //HCOVI controller
		 if (dpsController < (MAX_SOVI + MAX_SVI16 + MAX_SVI16B + MAX_HCOVI)) {
		    while( ii < DPS_PER_HCOVI) {
                      tpa_cf->dps_type[currentDps] = EV_NULL_CONFIG;
                      tpa_cf->dps_range[currentDps] = NULL;
                      currentDps++;
                      ii++;
                   }
                }

                break;
             }  // switch
          }  // for

	  tpa_cf->cmos_reference = FALSE;

          for (ii = 0; ii < MAX_TEST_HEAD; ii++)
	      tpa_cf->th_impedance[ii] = cf->head[ii].head_type;

          bool first_installed_board = false;
	  bool /*has_fx1 = false,*/ has_hs = false, has_hv = false, has_fx2 = false;
	  ev_conf.ZapSystemTestChAttr ();	// Clear the system level PinAttr information. It gets updated via SetTesterChannelAttr () calls below
	  for (ii = 0; ii < MAX_TESTER_PINS; ii ++){
	      evC_board_types_t board_type = cf -> FX_BoardChan_Map[ii];
	      ev_conf.SetFXBoardChanMap (ii, board_type);
	      bool known_pecfx_board = false;
	      evAttrFlags TestChAttrFlag = evAttr_InvalidFlag;
	      switch (board_type) {
	      case EVb_PECFX:   known_pecfx_board = true; TestChAttrFlag = evAttr_PECFX; //has_fx1 = true;
		    if( ev_conf.first_board_tch[evAttr_PECFX] ==-1){ev_conf.first_board_tch[evAttr_PECFX] = ii;} break;
	      case EVb_PECFXHV: known_pecfx_board = true; TestChAttrFlag = evAttr_PECHV; ev_conf.HasAnyFXHV = TRUE; has_hv = true;
		    if( ev_conf.first_board_tch[evAttr_PECHV] ==-1){ev_conf.first_board_tch[evAttr_PECHV] = ii;} break;
	      case EVb_PECHS:   known_pecfx_board = true; TestChAttrFlag = evAttr_PECHS; has_hs = true;
		    if( ev_conf.first_board_tch[evAttr_PECHS] ==-1){ev_conf.first_board_tch[evAttr_PECHS] = ii;} break;
	      case EVb_PECFX2:  known_pecfx_board = true; TestChAttrFlag = evAttr_PECHD; has_fx2 = true;
		    if( ev_conf.first_board_tch[evAttr_PECHD] ==-1){ev_conf.first_board_tch[evAttr_PECHD] = ii;} break;
	      }
	      if (known_pecfx_board == true) {
		  evTestChAttr TestChAttrObj (TestChAttrFlag);
		  ev_conf.SetTesterChannelAttr (ii, TestChAttrObj);
		  if ( !first_installed_board )
		      {
			first_installed_board = true;
			evCxt_GetFirstinstalledChannel(ii);
		      }
	      }
	  }

	  // Set the hsio board channel map.
	  for (int chnl = 0; chnl < EV_HSIO_MAX_CHANNEL; ++chnl){
	      evC_board_types_t board_type = cf -> HSIO_BoardChan_Map[chnl];
	      ev_conf.SetHSIOBoardChanMap (chnl, board_type);
	  }

	  if(has_hs || has_hv || has_fx2)
	      ev_conf.SetRemoteConnectionFlag();

	  ev_PPMU_Cache_Config();

	  evReg.Write(BIALL, 0, 0xC);			/* set hardware register */

          tpa_cf->max_cpm = cf->CPM.max;			/* get memory settings */
          tpa_cf->max_dpm = cf->DPM.max;
          tpa_cf->max_wcm = cf->DWSM.max;

          tpa_cf->max_timesets = 0;
          for (ii = 0; ii < TOTAL_TIMING_SETS; ii++)
              if (cf->time_sets[ii])
                  tpa_cf->max_timesets = ii;

	  tpa_cf->max_segments= cf->max_segments;

          ev_conf.UpdateConfig(config);			/* update dynamic config */

      }
  else if (mode == EVc_USER_CONFIG)
      {					/* update user config parameters */
          for (ii = 0; ii < MAX_PMU; ii++)
              evCxt_PmuConfig()[ii] = ii;         /* Pmu Map defaults 1 to 1 for Delta Series */
      }
  else if (mode == EVc_CONTROLLER_CONFIG)
     {
          for (ii = 0; ii < MAX_TESTER_PINS/PINS_PER_TSEQ; ii++)
	      ev_conf.SetPattController (ii, cf->tsint_used[ii]);	/* update Pattern Controller config */
     }
  else if (mode == EVc_FX2_PIN_CONFIG)
     {
	 // Clear the InstalledResource, before filling it again for the configured/installed boards
	 BoardResourceDatabase &InstalledResource = ev_conf.GetBoardResourceDatabase ();
	 InstalledResource.Zap ();
	 for (ii = 0; ii < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE); ii++) {
	     ev_conf.FXSlot32ModeChanMap [ii] = cf -> FXSlot32ModeChanMap [ii];
	     if (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_PECFX2) {
		 if (ev_conf.FXSlot32ModeChanMap [ii]) {
		     for (int jj = 0; jj < PINS_PER_PE; jj++) {
			 evTestChAttr AddTestChAttrObj (evAttr_PECHD, evAttr_MD32CH);
			 int channel = (ii * PINS_PER_PE) + jj;
			 ev_conf.AddTesterChannelAttr (channel, AddTestChAttrObj);
			 InstalledResource.SetResourecInstalled (channel, true);
			 ev_conf.AddTesterChannelAttr ((channel + FX1_MAX_TESTER_PINS), AddTestChAttrObj);
			 InstalledResource.SetResourecInstalled ((channel + FX1_MAX_TESTER_PINS), true);
		     } // for (int jj = 0; ...)
		 } // if (ev_conf.FXSlot32ModeChanMap [ii])
		 else {
		     for (int jj = 0; jj < PINS_PER_PE; jj++)  {
			 evTestChAttr DelTestChAttrObj (evAttr_MD32CH);
			 evTestChAttr AddTestChAttrObj (evAttr_PECHD);
			 int channel = (ii * PINS_PER_PE) + jj;
			 ev_conf.DelTesterChannelAttr (channel, DelTestChAttrObj);
			 ev_conf.AddTesterChannelAttr (channel, AddTestChAttrObj);
			 InstalledResource.SetResourecInstalled (channel, true);
			 // Reset all the attributes from the upper +512 tester channel (as it is no longer available)
			 evTestChAttr *TestChAttrPtr = ev_conf.GetTesterChannelAttr ((channel + FX1_MAX_TESTER_PINS));
			 if (TestChAttrPtr != NULL) {
			     ev_conf.DelTesterChannelAttr ((channel + FX1_MAX_TESTER_PINS), *TestChAttrPtr);
			 } // if (TestChAttrPtr != NULL)
		     } // for (int jj = 0; ...)
		 } // else part of if (ev_conf.FXSlot32ModeChanMap [ii])
	     } // if (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) == EVb_PECFX2)
	     else if (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) != EVb_BD_NOT_INSTALLED) {
		 int board_start_channel = ii * PINS_PER_PE;
		 for (int jj = 0; jj < PINS_PER_PE; jj++)  {
		     int channel = board_start_channel + jj;
		     InstalledResource.SetResourecInstalled (channel, true);
		 } // for (int jj = 0; ...)
	     } // else if (ev_conf.GetFXBoardChanMap (ii * PINS_PER_PE) != EVb_BD_NOT_INSTALLED)
	 } // for (ii = 0; ...)
	 InstalledResource.UpdateBoardsDatabase ();

	 evReg.Write (PSTREVMODE, 0, 0);

	 // When a PATGEN is changed from MD4CH to MD8CH (32 TCH), verniers for the
	 // upper tester channels are powered on. As part of that its possible to
	 // have mismatch in FAFMTMD register state and actual state of the flip-flop.
	 // Hence to make sure they are in sync the following writes is carried out 2 times.
	 for (ii = 0; ii < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE); ii++) {
	     if (ev_conf.FXSlot32ModeChanMap [ii]) {
	         for (int jj = 0; jj < PINS_PER_PE; jj++) {
		     int channel =  (ii * PINS_PER_PE) + jj + FX1_MAX_TESTER_PINS;
		     evReg.Write(FAFMTMD, channel, EVr_LS_ON_BITS  | EVr_LS_HI_BITS);
		     evReg.Write(FAFMTMD, channel, EVr_LS_OFF_BITS | EVr_LS_LO_BITS);
		     evReg.Write(FAFMTMD, channel, EVr_LS_ON_BITS  | EVr_LS_HI_BITS);
		     evReg.Write(FAFMTMD, channel, EVr_LS_OFF_BITS | EVr_LS_LO_BITS);
		 }
	     }
	 }
	 // Update the System Tester channel attribute with new setting (base on changed in AdapaterBoard).
	 ev_conf.ReComputeSystemTestChAttr ();
	 // In the end, call the reset routine to reset the PWT related information/cache
	 tr_system_reset (RESET_PWT);
     }
// UHSIO
//   else if (mode == EVc_HSIO_PIN_CONFIG)
//      {
// 	 // UHSIO ev_conf.SetHSIOCouplingArray ( (cf->hsio_setup).ac_dc_coupling);
// 	 // UHSIO ev_conf.SetHSIOModeArray ( (cf->hsio_setup).hsio_mode);
//      }

  }

  RTTS_TRACE0(EV_LOAD_TPA_CONFIG,"ev_load_tpa_config() complete!");


}

/* ***************************************************************************** */
/* TPA dynamic config initialization */
/* ***************************************************************************** */

void ev_init_tpa_config()
{
  int32 ii = 0;

  void evTpatReset(int Board);
  evTpatReset(0);

  ev_conf.SetToOldTPAT (FALSE);

  tr_download_tpat_timing();

  ev_PT_reset();
  tpa_cf->am_meas_range = 0;
  for (ii = 0; ii < MAX_TEST_HEAD; ii++)
      tpa_cf->th_impedance[ii] = EVc_PE_HF;
  tpa_cf->all_pin_write = 0;
  for (ii = 0; ii < PMU_PER_TPA; ii++) {
      tpa_cf->pmu_force_range[ii] = 0;
      tpa_cf->pmu_delay[ii] = 0.0;
      tpa_cf->pmu_vm_range[ii] = EV_NULL_CONFIG;
      tpa_cf->pmu_im_range[ii] = EV_NULL_CONFIG;
      tpa_cf->pmu_irange_stale[ii] = FALSE;
      tpa_cf->pmu_vrange_stale[ii] = FALSE;
  }
  for (ii = 0; ii < DPS_PER_TPA; ii++) {
      tpa_cf->dps_type[ii] = 0;
      tpa_cf->dps_range[ii] = evR_dps5A8R_ranges;
      tpa_cf->dps_delay[ii] = 0.0;
      tpa_cf->dps_range_stale[ii] = FALSE;
      tpa_cf->dps_im_range[ii] = EV_AD_5A;
  }
  tpa_cf->valid_cbits[0] = tpa_cf->valid_cbits[1] = TRUE;
  tpa_cf->vil_index = EVp_VIL;
  tpa_cf->vih_index = EVp_VIH;
  tpa_cf->vol_index = EVp_VOL;
  tpa_cf->voh_index = EVp_VOH;
  tpa_cf->iol_index = EVp_IOL;
  tpa_cf->ioh_index = EVp_IOH;
  tpa_cf->vref_index = EVp_VREF;

  for (ii = 0; ii < PINS_PER_TPA; ii++) {
      tpa_cf->sink_load_index[ii] = 0;		/* zeroed equals low range */
      tpa_cf->source_load_index[ii] = 0;	/* zeroed equals low range */
      tpa_cf->pin_range_index[ii] = 0;		/* zeroed equals high range */
  }
  tpa_cf->cmos_reference = 0;				/* use PREF3 */
  tpa_cf->am_bus_setting = 0;
  for (ii = 0; ii < EVr_MAX_ADC_BUS; ii++)
      tpa_cf->am_bus_offset[ii] = NULL;

  for (ii = 0; ii < EVr_SM_MAX; ii++)
      tpa_cf->meas_samples[ii] = 1;

  tpa_cf->max_installed_pins = PINS_PER_TPA;
  tpa_cf->max_cpm = EV_MAX_CPM_SIZE;
  tpa_cf->max_dpm = EV_MAX_DPM_SIZE;
  tpa_cf->max_wcm = 0;
  tpa_cf->max_tssm = 0;

  tpa_cf->rtd_stages = EVr_MMP_RTD_STAGES_R2;
  tpa_cf->base_period = 5e-9;
  tpa_cf->rtd_values[0] = tpa_cf->rtd_values[1] = (tpa_cf->base_period * tpa_cf->rtd_stages) + 10e-9;
  if (tr_sp->hwp_to_hw == 0)
    tpa_cf->rtd_lsb = 1.4e-12;
  else {
    int32 *rtd_lsb_ptr = (int32 *)&(tpa_cf->rtd_lsb);
    *rtd_lsb_ptr = ev_sram_rword(EVc_RTD_LSB);
    if ((tpa_cf->rtd_lsb < 1.1e-12) || (tpa_cf->rtd_lsb > 1.9e-12)) {	/* out of range */
        tpa_cf->rtd_lsb = 1.4e-12;
        ev_sram_wword(EVc_RTD_LSB, *rtd_lsb_ptr);
    }
  }
}


/* ***************************************************************************** */
/* EV_TpaDConfig class */
/* ***************************************************************************** */

EV_TpaDConfig::
EV_TpaDConfig() :
	ExecMode (EVP_ExecuteNormal),
	LastBaseSteps (-1),
	LastCalId (0),
	BasePeriodSteps (-1),
	BasePeriod (0.0),
	SpanRatio (58254),		/* default for 1nS base period */
        RTDFlowNodeId (-1),
	CurrentFlowNodeId (-1),
	CachedFAFFLGS (NULL),
	InstalledResource (),
        Cached_SWCALMODE (0),
	TestChAttrArray (128, 1024),
	Pin_PinAttrArray (128, 0),
	PinGroup_PinAttrArray (128, 0),
	FatsptrCache (),
	EMREventCache ()
{
  int32 ii = 0, jj = 0;
					/* reset general info */
  max_digital_pins = 1024;
  SysType = EVs_MMP;
  Baseline = 0;
  ValidBaselineForHWSS = FALSE;
  ValidBaselineForPPMUFI = FALSE;
  TestHeads = 0;
  THImpedance[0] = THImpedance[1] = 0;
  AllPinWrite = FALSE;
  MaxPins[0] = MaxPins[1] = PINS_PER_TPA;
  MaxCPM = EV_MAX_CPM_SIZE;
  MaxDPM = EV_MAX_DPM_SIZE;
  MaxMem1 = 0;
  MaxMem2 = 0;
  MaxTimesets = TOTAL_TIMING_SETS;

					/* reset Adc stuff */
  AdcDMSelect = EVr_CAL_BUS;
  AdcVMRange = EV_AD_2V;
  for (ii = 0; ii < EVr_MAX_ADC_BUS; ii++)
      AdcDM[ii] = NULL;
  AdcDM[EVr_CAL_BUS] = &AdcVMRange;
  for (ii = 0; ii < EVr_SM_MAX; ii++)
      MeasSamples[ii] = 1;
					/* reset Dps stuff */
  for (ii = 0; ii < DPS_PER_TPA; ii++) {
      DpsIMRangeStatic[ii] = (ii * EVc_DPS_IM_SIZE * 2);
      DpsIMRangeHold[ii] = (ii * EVc_DPS_IM_SIZE * 2 + EVc_DPS_IM_SIZE);
      DpsType[ii] = EV_NULL_CONFIG;
      DpsRanges[ii] = evR_dps5A8R_ranges;
      DpsDelays[ii] = 0.0;
  }
					/* reset Pmu stuff */
  for (ii = 0; ii < PMU_PER_TPA; ii++) {
      PmuIMRange[ii] = (ii * EVc_PMU_IM_SIZE);
      PmuVMRange[ii] = (ii * EVc_PMU_VM_SIZE);
      ValidPmu[ii] = TRUE;
      PmuForceRange[ii] = 0;
      PmuDelays[ii] = 0.0;
  }
					/* reset PPmu stuff */
  for (ii = 0; ii < PINS_PER_TPA; ii++){
	PPmuMeasRange[ii] = 0;
	PPmuForceRange[ii] = 0;
        PpmuForceVValue[ii] = 0.0;
}

  MinPpmuFV = 0.0;                    /* minimum ppmu force voltage limit */
  MaxPpmuFV = 0.0;                    /* maximum ppmu force voltage limit */
  MinPpmuMV = 0.0;                    /* minimum ppmu measure voltage limit */
  MaxPpmuMV = 0.0;                    /* maximum ppmu measure voltage limit */
  MinPpmuFI = 0.0;                    /* minimum ppmu force current limit */
  MaxPpmuFI = 0.0;                    /* maximum ppmu force current limit */
  MinPpmuMI = 0.0;                    /* minimum ppmu measure current limit */
  MaxPpmuMI = 0.0;                    /* maximum ppmu measure current limit */

/* reset Cbit stuff */
  ValidCbit[0] = ValidCbit[1] = TRUE;
					/* reset Levels stuff */
  memset (LoadRange, char (0), sizeof (LoadRange));
  memset (first_board_tch, -1 , sizeof (first_board_tch));
                                /* This just defaults all segments active and sets all master pins to 0 */
  memset (FCMask, char (0), sizeof (FCMask));
  memset (Cached_SPEDIFF, char (0), sizeof (Cached_SPEDIFF));
  memset (Cached_PEDIFF_DriveMode,      char (0), sizeof (Cached_PEDIFF_DriveMode));
  memset (Cached_PEDIFF_InvertData,     char (0), sizeof (Cached_PEDIFF_InvertData));
  memset (Cached_PEDIFF_CompareMode,    char (0), sizeof (Cached_PEDIFF_CompareMode));
  memset (Cached_PEDIFF_ReclockMode,    char (0), sizeof (Cached_PEDIFF_ReclockMode));
  memset (Cached_PEDIFF_SourceSyncMode, char (0), sizeof (Cached_PEDIFF_SourceSyncMode));
  memset (Cached_PEDIFF_LowVoltageMode, char (0), sizeof (Cached_PEDIFF_LowVoltageMode));
  memset (Cached_PEDIFF_FireWireMode,   char (0), sizeof (Cached_PEDIFF_FireWireMode));
  memset (SSClkMode, char (0), sizeof (SSClkMode));
  memset (SSRtdAddition, char (0), sizeof (SSRtdAddition));
  memset (SSClockValue, char (0), sizeof (SSClockValue));
  memset (SSClockPeriod, char (0), sizeof (SSClockPeriod));
  memset (SSDataPhase, char (0), sizeof (SSDataPhase));
  memset (SSDataMode, char (0), sizeof (SSDataMode));
  memset (MCLSSDataMode, char (0), sizeof (MCLSSDataMode));
  memset (AMVCO4, char(-1), sizeof(AMVCO4));
  memset (AMVCO16, char(-1), sizeof(AMVCO16));

  ResetCachedSEGEN ();
  ResetCachedPEMODE ();
  ResetCachedTGMODE ();
  ResetCachedFAFMTMD ();
  ResetCachedPSeqFAFMTMD ();
  SetCachedAutoIncr(0);

					/* reset Timing stuff */
  SetBasePeriod(EV_INIT_BASE_PER);
  ActiveRTD[0] = ActiveRTD[1] = BasePeriod;
					/* reset Cal stuff */
  RefLsb = 19.53125e-12;
  MeasLsb = RefLsb / 10;
					/* initialize pattern manager */

  old_tpat_board = FALSE;

  MarkerLSB = EVr_DNT_MARKER_LSB;
  MarkerMulti = EVr_DNT_MarkerMulti;
  PrevMarkerLSB = EVr_DNT_MARKER_LSB;
  PinPeriodOffset = 0;
  PeriodLSB = EVr_DNT_PERIOD_LSB;
  PeriodMulti = EVr_DNT_PeriodMulti;
  PeriodOffset = EVr_DNT_PERIOD_OFFSET;

 PeriodMask = EVr_DNT_PERIOD_MASK;

  CpmStartVal = -1;
  DpmStartVal = -1;
//DpmOnlyFlags = 0;
  ConfigFlags = 0;
  memset (Hiper2Boards, char (FALSE), sizeof (Hiper2Boards));
  for (jj=0; jj<MAX_TEST_HEAD; jj++)
      for (ii=0; ii<MAX_PINS; ii++)
	  RtdValue[jj][ii] = 0;

  DCTestSetupData.ResetDCTestCache (-1);
  DCRefSetupData.ResetDCRefCache (-1);
  ResetRemoteConnectionFlag();
}

/* *************************************************************************** */
/* Class : BoardResourceDatabase                                               */
/* Note  : This class keeps track of installed boards/pins using register      */
/*         format. Its used to identify whether given board is installed or    */
/*         nor for AllPinRead functionality.                                   */
/* *************************************************************************** */

BoardResourceDatabase::
BoardResourceDatabase ()
{
    Zap ();
}

void BoardResourceDatabase::
Zap ()
{
    memset (fmt001,  char(FALSE), sizeof (fmt001));
    memset (fmt002,  char(FALSE), sizeof (fmt002));
    memset (fmt004,  char(FALSE), sizeof (fmt004));
    memset (fmt008,  char(FALSE), sizeof (fmt008));
    memset (fmt016,  char(FALSE), sizeof (fmt016));
    memset (fmt032,  char(FALSE), sizeof (fmt032));
    memset (fmt064,  char(FALSE), sizeof (fmt064));
    memset (fmt128,  char(FALSE), sizeof (fmt128));
    memset (fmt256,  char(FALSE), sizeof (fmt256));
    memset (fmt512,  char(FALSE), sizeof (fmt512));
    memset (fmt1024, char(FALSE), sizeof (fmt1024));
    boards_database_dirty = false;
    num_logical_boards  = 0;
    num_physical_boards = 0;
    memset (logical_boards,  0, sizeof (logical_boards));
    memset (physical_boards, 0, sizeof (physical_boards));
}

void BoardResourceDatabase::
SetResourecInstalled (int tch, bool installed)
{
    if (installed == true) {
	if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	    fmt001[tch]        = TRUE;
	    fmt002[tch >> 1]   = TRUE;
	    fmt004[tch >> 2]   = TRUE;
	    fmt008[tch >> 3]   = TRUE;
	    fmt016[tch >> 4]   = TRUE;
	    fmt032[tch >> 5]   = TRUE;
	    fmt064[tch >> 6]   = TRUE;
	    fmt128[tch >> 7]   = TRUE;
	    fmt256[tch >> 8]   = TRUE;
	    fmt512[tch >> 9]   = TRUE;
	    fmt1024[tch >> 10] = TRUE;
	    boards_database_dirty = true;
	}
    }
}

boolean BoardResourceDatabase::
IsResourceInstalled (int instance, int RegFormat) const
{
    boolean return_value = FALSE;
    switch (RegFormat) {
	case 1:		// FMT001
	    if ((instance >= 0) && (instance < sizeof (fmt001))) {
		return_value = fmt001[instance];
	    }
	    break;
	case 2:		// FMT002
	    if ((instance >= 0) && (instance < sizeof (fmt002))) {
		return_value = fmt002[instance];
	    }
	    break;
	case 4:		// FMT004
	    if ((instance >= 0) && (instance < sizeof (fmt004))) {
		return_value = fmt004[instance];
	    }
	    break;
	case 8:		// FMT008
	    if ((instance >= 0) && (instance < sizeof (fmt008))) {
		return_value = fmt008[instance];
	    }
	    break;
	case 16:	// FMT016
	    if ((instance >= 0) && (instance < sizeof (fmt016))) {
		return_value = fmt016[instance];
	    }
	    break;
	case 32:	// FMT032
	    if ((instance >= 0) && (instance < sizeof (fmt032))) {
		return_value = fmt032[instance];
	    }
	    break;
	case 64:	// FMT064
	    if ((instance >= 0) && (instance < sizeof (fmt064))) {
		return_value = fmt064[instance];
	    }
	    break;
	case 128:	// FMT128
	    if ((instance >= 0) && (instance < sizeof (fmt128))) {
		return_value = fmt128[instance];
	    }
	    break;
	case 256:	// FMT256
	    if ((instance >= 0) && (instance < sizeof (fmt256))) {
		return_value = fmt256[instance];
	    }
	    break;
	case 512:	// FMT512
	    if ((instance >= 0) && (instance < sizeof (fmt512))) {
		return_value = fmt512[instance];
	    }
	    break;
	case 1024:	// FMT1024
	    if ((instance >= 0) && (instance < sizeof (fmt1024))) {
		return_value = fmt1024[instance];
	    }
	    break;
	default:	// Unknown FMT???
	    return_value = FALSE;
	    break;
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

boolean BoardResourceDatabase::
FastIsResourceInstalled (int instance, int RegFormat) const
{
    switch (RegFormat) {
	case 1:    return (fmt001[instance]);	// FMT001
	case 2:    return (fmt002[instance]);	// FMT002
	case 4:    return (fmt004[instance]);	// FMT004
	case 8:    return (fmt008[instance]);	// FMT008
	case 16:   return (fmt016[instance]);	// FMT016
	case 32:   return (fmt032[instance]);	// FMT032
	case 64:   return (fmt064[instance]);	// FMT064
	case 128:  return (fmt128[instance]);	// FMT128
	case 256:  return (fmt256[instance]);	// FMT256
	case 512:  return (fmt512[instance]);	// FMT512
	case 1024: return (fmt1024[instance]);	// FMT1024
	default:   return (FALSE);		// Unknown FMT???
    } // switch (RegFormat)
} // BoardResourceDatabase::FastIsResourceInstalled ()

// ---------------------------------------------------------------------------

void BoardResourceDatabase::
UpdateBoardsDatabase ()
{
    if (boards_database_dirty == true) {
	boards_database_dirty = false;
	num_logical_boards = 0;
	num_physical_boards = 0;
	for (int lbd = 0; lbd < sizeof (fmt016); lbd++) {
	    if (fmt016[lbd] == TRUE) {
		logical_boards[num_logical_boards] = lbd;
		num_logical_boards++;
		// Find the physical board for the current logical board
		int pbd = lbd & FX1_32PEC_MASK;
		bool found_pbd = false;
		// Check whether the pbd is already present or not
		for (int ii = 0; ii < num_physical_boards; ii++) {
		    if (physical_boards[ii] == pbd) {
			found_pbd = true;
			break; // out of for (int ii = 0; ...) loop
		    }
		}
		// If not found, add the physical board
		if (found_pbd == false) {
		    physical_boards[num_physical_boards] = pbd;
		    num_physical_boards++;
		} // if (found_pbd == false)
	    } // if (fmt016[lbd] == TRUE)
	} // for (int lbd = 0; ...)
    } // if (boards_database_dirty == true)
} // BoardResourceDatabase::UpdateBoardsDatabase ()

// ---------------------------------------------------------------------------

const int *BoardResourceDatabase::
GetInstalledBoards (int &num_boards, const BoardsResourceView view) const
{
    // Return either the logical view or the physical view of the installed boards
    if (view == BoardResourceLogicalView) {
	num_boards = num_logical_boards;
	return (logical_boards);
    } // if (view == BoardResourceLogicalView)
    else {
	num_boards = num_physical_boards;
	return (physical_boards);
    } // else part of if (view == BoardResourceLogicalView)
} // BoardResourceDatabase::GetInstalledBoards ()

/* *************************************************************************** */

//int evMX20CSlotMap[] = {0, 1, 2, 3, 5, 4, 7, 6};

static evC_board_types_t PollBoardTypes[] = {
    EVb_PECHS,
    EVb_PECFX2,
    EVb_PECFXHV,
};


void EV_TpaDConfig::
UpdateConfig(void *config)
{
  int32 ii = 0;
  struct tester_config_struct *cf = (struct tester_config_struct *)config;

						/* update general config */
  max_digital_pins = cf->max_digital_pins;
  MAX_TESTER_PINS = max_digital_pins ;
  SysType = cf->tester_type;
  Baseline = cf->baseline;
  ValidBaselineForHWSS = cf->valid_baseline_for_hw_ss;
  ValidBaselineForPPMUFI = cf->valid_baseline_for_ppmu_fi;
  TestHeads = cf->max_test_head;
  TestHeadType = cf->test_head_type;

  if (ev_sram_rword(EVc_SYS_TYPE) != SysType)
      ev_sram_wword(EVc_SYS_TYPE, SysType);
  for (ii = 0; ii < MAX_TEST_HEAD; ii++) {
      THImpedance[ii] = cf->head[ii].head_type;
      MaxPins[ii] = cf->head[ii].max_pin - (physical_tpa_number * PINS_PER_TPA);
      if (MaxPins[ii] < 0) MaxPins[ii] = 0;
      if (MaxPins[ii] > PINS_PER_TPA) MaxPins[ii] = PINS_PER_TPA;
  }
  int32 andmask, value;
  for(ii = 0; ii < MAX_TESTER_PINS; ii++) {
     andmask = 1 << ( ii % 32 );
     // either 1 or 0 so EVc_NoPinResource or EVc_LogicPin
     value = cf->digital_pin_used[ii/32] & andmask;
     InstalledResource.SetResourecInstalled (ii, (value != 0) ? true : false);
  }
  InstalledResource.UpdateBoardsDatabase ();

  MaxCPM = cf->CPM.max + 1;				/* get memory settings */
  MaxDPM = EV_MAX_DPM_SIZE;
  MaxMem1 = 0;
  MaxMem2 = 0;

  MaxTimesets = 0;
  for (ii = 0; ii < TOTAL_TIMING_SETS; ii++)
      if (cf->time_sets[ii])
          MaxTimesets = ii;

  for (ii = 0; ii < DPS_PER_TPA; ii++) {
    int dps_bd;
    if (ii <( MAX_SOVI * DPS_PER_SOVI)){
      dps_bd = ii /DPS_PER_SOVI;
    }
    else if (ii < (( MAX_SOVI * DPS_PER_SOVI) + (MAX_SVI16 * DPS_PER_SVI16))){
      dps_bd = (ii - ( MAX_SOVI * DPS_PER_SOVI))/DPS_PER_SVI16;
    }
    else if (ii < (( MAX_SOVI * DPS_PER_SOVI) + (MAX_SVI16 * DPS_PER_SVI16) + (MAX_SVI16B * DPS_PER_SVI16B))){
	dps_bd = (ii - (( MAX_SOVI * DPS_PER_SOVI + MAX_SVI16 * DPS_PER_SVI16 )))/DPS_PER_SVI16B;
    }
    else if (ii < ((MAX_SOVI * DPS_PER_SOVI) + (MAX_SVI16 * DPS_PER_SVI16) + (MAX_SVI16B * DPS_PER_SVI16B) + (MAX_HCOVI *DPS_PER_HCOVI))){
	dps_bd = (ii - (( MAX_SOVI * DPS_PER_SOVI) + (MAX_SVI16 * DPS_PER_SVI16 ) + (MAX_SVI16B * DPS_PER_SVI16B )))/DPS_PER_HCOVI;
    }



    ev_conf.SetDpsType(ii, cf->ps_type[dps_bd]);
  }

  /* update Timing config */
  /* update Cal config */
  int32 t_pin = 0, zz = 0;
  int32 elements = evC_bid_array_find(EVc_FARM_BD);
  MarkerLSB = EVr_DNT_MARKER_LSB;
  MarkerMulti = EVr_DNT_MarkerMulti;
  PinPeriodOffset = 0;
  PeriodLSB = EVr_DNT_PERIOD_LSB;
  PeriodMulti = EVr_DNT_PeriodMulti;
  PeriodOffset = EVr_DNT_PERIOD_OFFSET;

  memset (FCMask, char (0xFF), sizeof (FCMask));
  char Bds[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
  memset (Bds, char (0), sizeof (Bds));
  for (ii = 0; ii < MAX_TESTER_PINS_LIMIT; ii++) {
     andmask = 1 << ( ii % 32 );
     // either 1 or 0 so EVc_NoPinResource or EVc_LogicPin
     value = cf->digital_pin_used[ii/32] & andmask;
     if( value ) {
      Bds[ii / PINS_PER_PE] = 1;
    }
  }
  for (ii = 0; ii < sizeof (Bds); ii++) {
      if (Bds[ii] > 0) {
	 FCMask[0] &= ~(1 << (ii & 0x1F));
      }
  }

  evReg.Write (FCMASKA, 0, FCMask[0]);

  evC_BID_exceptions ();				/* process any board ID oriented exceptions */
  evC_CheckForAPG();

  ev_scal.Resync();					/* resync non - calibration factors */
  ev_PT_config_update();				/* update pattern manager */
  int testr_type = GetSysType ();
  memset (Hiper2Boards, char (FALSE), sizeof (Hiper2Boards));
  ConfigFlags &= ~EVc_HIPER2_FLAG;
  int NumBoards = (second_tpat) ? ( max_digital_pins/ PINS_PER_PE) : ( max_digital_pins/ PINS_PER_PE);
  for (int head = 0; head < MAX_TEST_HEAD; head++) {
    evC_board_types_t *PE = &cf->head[head].pe_type[0];

    for (ii = 0; ii < NumBoards; ii++) {
      PEType[head][ii] = cf->head[head].pe_type[ii];  /* save installed PEC types for reference */
      if ((PE[ii] == EVb_PECHF) || (PE[ii] == EVb_PECVX) || (PE[ii] == EVb_JPEC) || (PE[ii] == EVb_CPEC) || (PE[ii] == EVb_PECVX_GTO) || (PE[ii] == EVb_JPEC_GTO) || (PE[ii] == EVb_PECFX) || (PE[ii] == EVb_PECHS) || (PE[ii] == EVb_PECFX2) || (PE[ii] == EVb_PECFXHV) ) {

         Hiper2Boards[head][ii] = char (TRUE);
         ConfigFlags |= EVc_HIPER2_FLAG;
      }
    }

  }

  // Vx4 onwards, we only have PTS so turn on this bit unconditionally.
  SetConfigFlagBit (EVc_USING_PTS);

  if (cf -> EX2HFi_adapter_rev > 0)
    SetConfigFlagBit (EVc_EX2HFI_ADAPTER);
  else
    ResetConfigFlagBit (EVc_EX2HFI_ADAPTER);

    EV_RegHolder::UpdateNumTsintUsed ();   /* TsintUsed Array is used for EV_RegHolder::WriteAll */

    /* This part is added to check whether TSINT has ASYNC freq meas mode or not */

    EnableFirmwarePoll = FALSE;
    for (ii = 0; ii < EV_DIM(FXBoardChanMap); ii++) {
	for (int zzz = 0; zzz < EV_DIM(PollBoardTypes); zzz++) {
	    if (FXBoardChanMap[ii] == PollBoardTypes[zzz]) {
		EnableFirmwarePoll = TRUE;
		break;
	    }
	}
	if (EnableFirmwarePoll)
	    break;
    }

    evReg.Reset();
    ResolveFirmwarePoll();
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetDpsType(int32 dps, int32 bd_type)
{

    switch(bd_type)
        {
//          case EVb_DUTP:
//            DpsType[dps] = NULL;
//            DpsRanges[dps] = evR_dps5A8R_ranges;
//            DpsIMIndex[dps] = EV_AD_5A;
//            break;
          default: // for D100 it falls into the default causing a Saber warning for
                   //questinable array index only 2 spaces and it trys to index 4
            DpsType[dps] = EV_NULL_CONFIG;
            DpsRanges[dps] = NULL;
            DpsRanges[dps] = evR_dps5A8R_ranges;
            DpsIMIndex[dps] = EV_AD_5A;
/*            DpsIMIndex[dps] = NULL;	*/
            break;
        }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedSEGEN (int32 value, boolean doSS)
{
    Cached_SEGEN = (value & EVr_SEGEN_DATA_MASK);
    if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_SEGEN), Cached_SEGEN); // 32_to_64_porting
    }
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetCachedSEGEN () const
{
    return (Cached_SEGEN);
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedSWCALMODE (int32 value, boolean doSS)
{
   if (value & BIT_1) {
      Cached_SWCALMODE = (value & BIT_0);
      if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
         Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_SWCALMODE), Cached_SWCALMODE);  // 32_to_64_porting
      }
   }
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetCachedSWCALMODE () const
{
    return (Cached_SWCALMODE);
}

/******************************************************************************
   Routine: evC_bid_array_size
   Purpose: Calculate size of bid array in elements.
***************************************************************************** */

int32 evC_bid_array_size()
{
  int32 ii = 0;
  int32 elements = 0;

  for (ii = 0; evC_bid_config[ii].reg != 0; ii++)
    elements += evC_bid_config[ii].per_tpa;
  return(elements);
}


/* *****************************************************************************
   Routine: evC_set_tpat_limits
   Purpose: set limits for maximum tester channel (used for read of board IDs)
   ***************************************************************************** */



void evC_set_tpat_limits(int32 *tpat_pin_limit, int32 *tpat_dps_limit)
{

  *tpat_pin_limit = MAX_TESTER_PINS;
  *tpat_dps_limit = EV_NUM_LOGIC_PINS + MAX_DPS;
  PinsPerTPA = PINS_PER_TPA;
}


/*	On the PECHF / TLBD / THBDHF connection, someone needs to be read once before the hardware
 	will work. The following routine is a safe way to do that. */
static void InitTHBus ()
{
    int ret = 0;
    /* Need to update this code for FX1 */
    //  unsigned long *address = (unsigned long *)reg_info[PEMODE].reg_base_addr;
    // ev_boot_routine(VSB_PEEK, &address, &ret);
    //  if (!ret)        /* if failure, try one more time */
    //      ev_boot_routine(VSB_PEEK, &address, &ret);

    //   if (ret) {
    //  	for (int ii = 0; ii < 10; ii++)
    //	    (void) evReg.Read (PEMODE, 0);
    //  }
}

/* *****************************************************************************
   Routine: ev_get_bd_ids
   Purpose: read board ids, check for changes, and insert in board id array.
   ***************************************************************************** */

int32 ev_get_board_ids( tr_tpa_number , int32 mode, void *boards, tr_read_block_size size)
{
  int32 ii = 0;
  int32 tpa_num = evCxt_TestHead();
  int32 elements = 0;
  int32 zz = 0, last_value = 0, new_value = 0, stat = 0/*, crate = 0*/;
  int32 t_pin = 0;
  int32 status = EVe_NO_ERROR;
  evC_bid_array_t bds = (evC_bid_array_t)boards;
  int32 pmu_map[PMU_PER_TPA];    memset( pmu_map, 0, sizeof( pmu_map ));

  RTTS_TRACE3(EV_GET_BOARD_IDS,"  ev_get_board_ids(%d, 0x%08X, %d)",mode,boards,size);

  if (bds != NULL)				/* valid information required */
      if (size < (evC_bid_array_size()*sizeof(struct evC_bid_struct_t)))
          return(EVe_BID_ARRAY_ERROR);		/* RPC buffer too small */

  InitTHBus ();
  TR_DEBUG0(EV_GET_BOARD_IDS,BIT_1,0,"  start of board calculation!");

  	/* limit the board ID reads to max hardware per TPATs installed */
  int32 tpat_pin_limit = 0;		/* limits for read of board ID registers */
  int32 tpat_dps_limit = 0;
  evC_set_tpat_limits(&tpat_pin_limit, &tpat_dps_limit);

  while (evC_bid_config[ii].reg != 0) {
      for (zz = 0; zz < evC_bid_config[ii].per_tpa; zz++) {
          last_value = EV_GET_STORED_CONFIG(elements);
          if (mode == EVc_READ_FROM_SRAM)
              new_value = last_value;
          else {

	      /* calculate the tester channel numbers (both tester pin and DPS) */
	      int32 pin_instance = zz * (evC_bid_config[ii].max_amount / evC_bid_config[ii].per_tpa);
              t_pin = evC_bid_config[ii].offset + (zz * (evC_bid_config[ii].max_amount / evC_bid_config[ii].per_tpa));
              EV_ASSERT3((t_pin < (evC_bid_config[ii].offset + PINS_PER_TPA)),
		"Bad pin number calculation (%d) for %s in ev_get_board_ids (max = %d)",
		t_pin, reg_info[evC_bid_config[ii].reg].name, (PINS_PER_TPA + evC_bid_config[ii].offset - 1));

#if 0
              if (evC_bid_config[ii].crate_type == ALL_QUADS)	/* calculate quad number */
                  crate = QUAD_ONE + (t_pin / (PINS_PER_TPA / MAX_QUAD));
              else
                  crate = evC_bid_config[ii].crate_type;
#endif

	      /* boards in the VME crate use the board instance for register address calculation not the tester pin number */
	      if (evC_bid_config[ii].crate_type == VME_CRATE) t_pin = zz;

	      if (evC_bid_config[ii].test_head != tpa_num) {	/* test head number has changed */
		  tpa_num = evC_bid_config[ii].test_head;
		  ev_tpa_t_set_head(tpa_num);		/* set the test head */
	      }
	      /* if channel is outside of installed tester TPAT hardware, ignore the board ID read and return 0 */
	      if (pin_instance < tpat_pin_limit) {
		  int ret = 1;
#if 0		// VME_CRATE is valid only VX250 and VX500 - this is carry over code into FX1
		// Commented out because this is not compatible with 64 bit operation
		  if (evC_bid_config[ii].crate_type == VME_CRATE) { /* test for the presence of the VME/VSB board */
		      unsigned long *address = (unsigned long *)(reg_info[evC_bid_config[ii].reg].reg_base_addr +
                                    ((t_pin & reg_info[evC_bid_config[ii].reg].addr_mask) << reg_info[evC_bid_config[ii].reg].addr_shift));

		      ev_boot_routine(VSB_PEEK, &address, &ret);
		      if (!ret)        /* if failure, try one more time */
			  ev_boot_routine(VSB_PEEK, &address, &ret);
		  }
#endif

		  /* if one test head on system, return 0 for second test head board ID data */
		  if ((ev_conf.GetTestHeads() == 1) && (evC_bid_config[ii].test_head > 0))
		      new_value = 0;
		  else
		      new_value = (!ret ? 0 : evReg.Read(evC_bid_config[ii].reg, t_pin));
	      } else
		  new_value = 0;      /* above TPAT hardware limits, do not read BID just return 0 (i.e. no board present) */

	      if (TR_DEBUG (EV_GET_BOARD_IDS, BIT_16, 0)) {
		  fprintf (stderr, "Read %15s - instance %d : data = %x\n", EV_NS(reg_info[evC_bid_config[ii].reg].name), t_pin, new_value);
		  int dummy = 0;
		  for (int abc = 0; abc < 1000000; abc++)
		      dummy++;
	      }
	      if ((mode == EVc_READ_AND_UPDATE) && (new_value != last_value))
		  EV_STORE_CONFIG(elements, new_value);
          }
          if (new_value != last_value) {		/* something changed */
              stat = EVe_BID_CHANGE;
              status = EVe_BID_CHANGE;
          } else
              stat = EVe_NO_ERROR;

          if (bds != NULL) {			/* want return values */
              bds[elements].bid = new_value;
              bds[elements].stat = stat;
          }
          elements++;
      }
      ii++;
  }

  ev_tpa_t_set_head(evCxt_TestHead());	/* restore the test head */

  RTTS_TRACE0(EV_GET_BOARD_IDS,"ev_get_board_ids() complete!");
  return(status);
}		/* evC_get_bd_ids */

/* *****************************************************************************/

static int xs_GetCachedSEGEN(reg_names reg)
{
	// The XS Resource Allocator uses segments 0 - 7 to manage HW multisite and
	// MTD resources. When boards are not part of the program or part of the
	// PatternSetup context they are put to segment 15. Segment 15 is normally
	// left enabled so it functions for PPMU, levels, etc. This function will remove
	// section 15 for read of the global registers related to the PatternSetup.
    static std::set<reg_names> ignore_regs;
    if (ignore_regs.empty()) {

        ignore_regs.insert(TSDLY);
        ignore_regs.insert(PSTPN);
        ignore_regs.insert(PSTPN);
        ignore_regs.insert(PSTT);
        ignore_regs.insert(PPAV);
        ignore_regs.insert(DIALGA);
        ignore_regs.insert(DIALGB);
        ignore_regs.insert(DIALGC);
        ignore_regs.insert(DIALGD);
        ignore_regs.insert(DIALMA);
        ignore_regs.insert(DIALMB);
        ignore_regs.insert(DIALMC);
        ignore_regs.insert(DIALMD);
        ignore_regs.insert(DIALRA);
        ignore_regs.insert(DIALRB);
        ignore_regs.insert(DIALRC);
        ignore_regs.insert(DIALRD);
    }
    int segen = ev_conf.GetCachedSEGEN() & 0xFFFF;
    if (ignore_regs.find(reg) == ignore_regs.end()) {
        if ((segen != 0x8000) && (segen != 0xFFFF))	// if not (only 15 is or all are enabled (default))
            return segen & 0x7FFF;			// remove 15
    }
    return segen;
}

/* *****************************************************************************/

int32 EV_TpaDConfig::
ReadFirstInstancePerSystem (const ev_GlobalAllPinReadStruct &GlobalAllPinReadStruct) const
{
    static int MAX_FX1_BOARDS = MAX_TESTER_PINS / PINS_PER_PE;	// Initialized once
    boolean restore_AllPinWrite = FALSE;
    if (GetAllPinWrite () == TRUE) {
	restore_AllPinWrite = TRUE;
	evReg.Write (CBALL, 0, BIT_1);	// Switch off the AllPinWrite bit
    }
    int32 data_value = 0;
    for (int index = 0; index < EV_NUM_ALT_REG_NAMES; index++) {
	reg_names alt_register = GlobalAllPinReadStruct.AlternateRegNames[index];
	if (alt_register == FIRST_REG) {	// No more registers to look at
	    // return (data_value);
	    break;	// out of for (int index = 0; ...)
	}
	int NumElements = reg_info[alt_register].elements;
	if (NumElements > 0) {
	    int AltRegFormat = reg_info[alt_register].regformat ;
	    if (AltRegFormat > 0) {
		if (AltRegFormat <= PINS_PER_PE) {
		    int local_SEGEN_value = xs_GetCachedSEGEN (GlobalAllPinReadStruct.GlobalRegName);
		    for (int ii = 0; ii < MAX_FX1_BOARDS; ii++) {
			if (InstalledResource.FastIsResourceInstalled (ii, PINS_PER_PE)) {
			    if (GetCached_SEGEN_PerBoard (ii) & local_SEGEN_value) {
				int BoardTCh = ii * PINS_PER_PE;
				for (int TChIncrment = 0; TChIncrment < PINS_PER_PE; TChIncrment += AltRegFormat) {
				    int TCh = BoardTCh + TChIncrment;
				    data_value |= tr_read (alt_register, TCh);
				    // Note : Done with single read per board
				    break;	// out of for (int TChIncrment = 0; ...) loop
				}
				local_SEGEN_value &= ~GetCached_SEGEN_PerBoard (ii);	// Remove the boards SEGEN value
				if (local_SEGEN_value == 0) {	// No more boards to look at
				    // return (data_value);
				    index = EV_NUM_ALT_REG_NAMES;	// will help break out of for (int index = 0; ...)
				    break;	// out of for (int ii = 0; ...)
				}
			    }
			}
		    }
		    break;	// out of for (int index = 0; ...)
		}
		else {
		    // Note : Any register which have format larger than PINS_PER_PE would
		    //        itself have knowledge of SEGEN and would return ORed value.
		    //        We need to iterate though all the elements, as some many not
		    //        be valid for current SEGEN settting. This should not be issue
		    //        as NumElements should be smaller.
		    for (int element = 0; element < NumElements; element++) {
			if (InstalledResource.IsResourceInstalled (element, AltRegFormat)) {
			    int TCh = element * AltRegFormat;
			    data_value |= tr_read (alt_register, TCh);
			}
		    }
		    // return (data_value);
		    break;	// out of for (int index = 0; ...)
		}
	    }
	}
    }
    if (restore_AllPinWrite == TRUE) {
	evReg.Write (CBALL, 0, BIT_1 | BIT_0);
    }
    return (data_value);
}

/* *****************************************************************************/

int32 EV_TpaDConfig::
ReadFirstInstancePerBoard (const ev_GlobalAllPinReadStruct &GlobalAllPinReadStruct) const
{
    static int MAX_FX1_BOARDS = MAX_TESTER_PINS / PINS_PER_PE;	// Initialized once
    boolean restore_AllPinWrite = FALSE;
    if (GetAllPinWrite () == TRUE) {
	restore_AllPinWrite = TRUE;
	evReg.Write (CBALL, 0, BIT_1);	// Switch off the AllPinWrite bit
    }
    int32 data_value = 0;
    for (int index = 0; index < EV_NUM_ALT_REG_NAMES; index++) {
	reg_names alt_register = GlobalAllPinReadStruct.AlternateRegNames[index];
	if (alt_register == FIRST_REG) {	// No more registers to look at
	    // return (data_value);
	    break;	// out of for (int index = 0; ...)
	}
	int NumElements = reg_info[alt_register].elements;
	if (NumElements > 0) {
	    int AltRegFormat = reg_info[alt_register].regformat;
	    if (AltRegFormat > 0) {
		if (AltRegFormat <= PINS_PER_PE) {
		    int local_SEGEN_value = xs_GetCachedSEGEN (GlobalAllPinReadStruct.GlobalRegName);
		    for (int ii = 0; ii < MAX_FX1_BOARDS; ii++) {
			if (InstalledResource.FastIsResourceInstalled (ii, PINS_PER_PE)) {
			    if (GetCached_SEGEN_PerBoard (ii) & local_SEGEN_value) {
				int BoardTCh = ii * PINS_PER_PE;
				for (int TChIncrment = 0; TChIncrment < PINS_PER_PE; TChIncrment += AltRegFormat) {
				    int TCh = BoardTCh + TChIncrment;
				    data_value |= tr_read (alt_register, TCh);
				    // Note : Done with single read per board
				    break;	// out of for (int TChIncrment = 0; ...) loop
				}
			    }
			}
		    }
		    // return (data_value);	// Done with first register
		    break;	// out of for (int index = 0; ...)
		}
		else {
		    // Note : Any register which have format larger than PINS_PER_PE would
		    //        itself have knowledge of SEGEN and would return ORed value.
		    //        We need to iterate though all the elements, as some many not
		    //        be valid for current SEGEN settting. This should not be issue
		    //        as NumElements should be smaller.
		    for (int element = 0; element < NumElements; element++) {
			if (InstalledResource.IsResourceInstalled (element, AltRegFormat)) {
			    int TCh = element * AltRegFormat;
			    data_value |= tr_read (alt_register, TCh);
			}
		    }
		    // return (data_value);	// Done with first register
		    break;	// out of for (int index = 0; ...)
		}
	    }
	}
    }
    if (restore_AllPinWrite == TRUE) {
	evReg.Write (CBALL, 0, BIT_1 | BIT_0);
    }
    return (data_value);
}

/* *****************************************************************************/

int32 EV_TpaDConfig::
ReadAllInstancePerSystem (const ev_GlobalAllPinReadStruct &GlobalAllPinReadStruct) const
{
    static int MAX_FX1_BOARDS = MAX_TESTER_PINS / PINS_PER_PE;	// Initialized once
    boolean restore_AllPinWrite = FALSE;
    if (GetAllPinWrite () == TRUE) {
	restore_AllPinWrite = TRUE;
	evReg.Write (CBALL, 0, BIT_1);	// Switch off the AllPinWrite bit
    }
    int32 data_value = 0;
    for (int index = 0; index < EV_NUM_ALT_REG_NAMES; index++) {
	reg_names alt_register = GlobalAllPinReadStruct.AlternateRegNames[index];
	if (alt_register == FIRST_REG) {	// No more registers to look at
	    // return (data_value);
	    break;	// out of for (int index = 0; ...)
	}
	int NumElements = reg_info[alt_register].elements;
	if (NumElements > 0) {
	    int AltRegFormat = reg_info[alt_register].regformat;
	    if (AltRegFormat > 0) {
		if (AltRegFormat <= PINS_PER_PE) {
		    int local_SEGEN_value = xs_GetCachedSEGEN (GlobalAllPinReadStruct.GlobalRegName);
		    for (int ii = 0; ii < MAX_FX1_BOARDS; ii++) {
			if (InstalledResource.FastIsResourceInstalled (ii, PINS_PER_PE)) {
			    if (GetCached_SEGEN_PerBoard (ii) & local_SEGEN_value) {
				int BoardTCh = ii * PINS_PER_PE;
				for (int TChIncrment = 0; TChIncrment < PINS_PER_PE; TChIncrment += AltRegFormat) {
				    int TCh = BoardTCh + TChIncrment;
				    data_value |= tr_read (alt_register, TCh);
				}
			    }
			}
		    }
		}
		else {
		    // Note : Any register which have format larger than PINS_PER_PE would
		    //        itself have knowledge of SEGEN and would return ORed value.
		    //        We need to iterate though all the elements, as some many not
		    //        be valid for current SEGEN settting. This should not be issue
		    //        as NumElements should be smaller.
		    for (int element = 0; element < NumElements; element++) {
			if (InstalledResource.IsResourceInstalled (element, AltRegFormat)) {
			    int TCh = element * AltRegFormat;
			    data_value |= tr_read (alt_register, TCh);
			}
		    }
		}
	    }
	}
    }
    if (restore_AllPinWrite == TRUE) {
	evReg.Write (CBALL, 0, BIT_1 | BIT_0);
    }
    return (data_value);
}

/* *****************************************************************************/

static int32 ev_GetMaxBoardsToRead (reg_names reg_name)
{
    static int MAX_EX_BOARDS = MAX_TESTER_PINS / PINS_PER_PE;	// Initialized once
    int32 max_boards_to_read = MAX_EX_BOARDS;
    if (max_boards_to_read > (FX1_32PEC_MASK + 1)) {
	switch (reg_name) {
	    case TSSTAT:	// Same data for TCH and TCH+512
	    case TSFS:		// Same data for TCH and TCH+512
		max_boards_to_read = (FX1_32PEC_MASK + 1);
		break;
	    default: break;
	} // switch (reg_name)
    } // if (max_boards_to_read > (FX1_32PEC_MASK + 1))
    return (max_boards_to_read);
} // ev_GetMaxBoardsToRead (...)

/* *****************************************************************************/

int32 EV_TpaDConfig::
AllPinRead (reg_names reg_name) const
{
    boolean restore_AllPinWrite = FALSE;
    if (GetAllPinWrite () == TRUE) {
	restore_AllPinWrite = TRUE;
	evReg.Write (CBALL, 0, BIT_1);	// Switch off the AllPinWrite bit
    }
    int32 data_value = 0;
    int NumElements = reg_info[reg_name].elements;
    if (NumElements > 0) {
	int AltRegFormat = reg_info[reg_name].regformat;
	if (AltRegFormat > 0) {
	    if (AltRegFormat <= PINS_PER_PE) {
		int local_SEGEN_value = xs_GetCachedSEGEN (reg_name);
		int max_boards_to_read = ev_GetMaxBoardsToRead (reg_name);
		for (int ii = 0; ii < max_boards_to_read; ii++) {
		    if (InstalledResource.FastIsResourceInstalled (ii, PINS_PER_PE)) {
			if (GetCached_SEGEN_PerBoard (ii) & local_SEGEN_value) {
			    int BoardTCh = ii * PINS_PER_PE;
			    for (int TChIncrment = 0; TChIncrment < PINS_PER_PE; TChIncrment += AltRegFormat) {
				int TCh = BoardTCh + TChIncrment;
				data_value |= tr_read (reg_name, TCh);
			    }
			}
		    }
		}
	    }
	    else {
		// Note : Any register which have format larger than PINS_PER_PE would
		//        itself have knowledge of SEGEN and would return ORed value.
		//        We need to iterate though all the elements, as some many not
		//        be valid for current SEGEN settting. This should not be issue
		//        as NumElements should be smaller.
		for (int element = 0; element < NumElements; element++) {
		    if (InstalledResource.IsResourceInstalled (element, AltRegFormat)) {
			int TCh = element * AltRegFormat;
			data_value |= tr_read (reg_name, TCh);
		    }
		}
	    }
	}
    }
    if (restore_AllPinWrite == TRUE) {
	evReg.Write (CBALL, 0, BIT_1 | BIT_0);
    }
    return (data_value);
}

/* *****************************************************************************/

static int32 ev_hsio_boards[PINS_PER_TPA/PINS_PER_PE];
static int32 ev_num_hsio_boards = -1;
static int32 ev_hsio_locs[] = { 6, 7, 14, 15, 22, 23, 30, 31 };

int32 EV_TpaDConfig::
AllHsioRead (reg_names reg_name) const
{
    if (ev_num_hsio_boards < 0) {
	ev_num_hsio_boards = 0;
	for (int zz = 0; zz < sizeof(ev_hsio_locs) / sizeof(int32); zz++)
	    if (PEType[0][ev_hsio_locs[zz]] == EVb_HSIO)
		ev_hsio_boards[ev_num_hsio_boards++] = zz * 32;		// HSIO instances are 0 - 255, 32 channels for each of 8 boards
    }
    boolean restore_AllPinWrite = FALSE;
    if (GetAllPinWrite () == TRUE) {
	restore_AllPinWrite = TRUE;
	evReg.Write (CBALL, 0, BIT_1);	// Switch off the AllPinWrite bit
    }
    int32 data_value = 0;
    int num_regs = 32 / reg_info[reg_name].regformat;
    if (num_regs < 1)
	num_regs = 1;
    for (int ii = 0; ii < ev_num_hsio_boards; ii++) {
	int first_chan = ev_hsio_boards[ii];
	for (int chan = 0; chan < 32; chan += num_regs)
	    data_value |= evReg.Read(reg_name, first_chan + chan);
    }
    if (restore_AllPinWrite == TRUE)
	evReg.Write (CBALL, 0, BIT_1 | BIT_0);
    return data_value;
}

/* *****************************************************************************/

void EV_TpaDConfig::
SetCachedSEGID (int32 tpin, int32 SEGID_value, boolean doAP, boolean doSS)
{
    if (tpin < PINS_PER_TPA) {
	int32 SEGEN_value = (0x1 << (SEGID_value & 0xF));
	if (doAP == TRUE) {
	    int NumEntries = (PINS_PER_TPA / PINS_PER_PE);
	    for (int ii = 0; ii < NumEntries; ii++) {
		Cached_SEGEN_PerBoard[ii] = SEGEN_value;
		if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_SEGEN_PerBoard[ii]), SEGEN_value); // 32_to_64_porting
		}
	    }
	}
	else {
	    Cached_SEGEN_PerBoard[tpin / PINS_PER_PE] = SEGEN_value;
	    if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_SEGEN_PerBoard[tpin / PINS_PER_PE]), SEGEN_value); // 32_to_64_porting
	    }
	}
    }
}

/* *****************************************************************************/

int32 EV_TpaDConfig::
GetCached_SEGEN_PerBoard (int board) const
{
    static int MAX_FX1_BOARDS = MAX_TESTER_PINS / PINS_PER_PE;	// Initialized once
    int32 return_value = 0;
    if ((board >= 0) && (board < MAX_FX1_BOARDS)) {
	int physical_board = board & FX1_32PEC_MASK;
	return_value = Cached_SEGEN_PerBoard[physical_board];
    } // if ((board >= 0) && ...)
    return (return_value);
} // EV_TpaDConfig::GetCached_SEGEN_PerBoard ()

/* *****************************************************************************/
int32 EV_TpaDConfig::
GetResourceInstalled (int board)
{
  return InstalledResource.IsResourceInstalled(board, PINS_PER_PE);
}
/* *****************************************************************************/

int32 EV_TpaDConfig::
GetCachedAutoIncr()
{
  return Cached_CBALL;

}

/* *****************************************************************************/

void EV_TpaDConfig::
SetCachedAutoIncr(int32 value)
{
  Cached_CBALL = value;
}

/* *****************************************************************************/

void EV_TpaDConfig::
ResetCachedSEGEN (boolean doSS)
{
    Cached_SEGEN = 0xFF;	/* By default all eight segments are enabled */
    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_SEGEN), Cached_SEGEN); // 32_to_64_porting
    }
    int NumCachedSEGENBoards = sizeof (Cached_SEGEN_PerBoard) / sizeof (int32);
    for (int ii = 0; ii < NumCachedSEGENBoards; ii++) {
	Cached_SEGEN_PerBoard[ii] = 0x1;	/* By default all boards belong to segment 0 */
	if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_SEGEN_PerBoard[ii]), Cached_SEGEN_PerBoard[ii]); // 32_to_64_porting
	}
    }
}

/* *****************************************************************************/

void EV_TpaDConfig::
SetCachedPEMODE (int32 tpin, int32 PEMODE_value, boolean doAP, boolean doSS)
{
    if (tpin < PINS_PER_TPA) {
	if (doAP == TRUE) {
	    int NumEntries = PINS_PER_TPA;
	    for (int ii = 0; ii < NumEntries; ii++) {
		Cached_PEMODE[ii] = PEMODE_value;
		if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_PEMODE[ii]), PEMODE_value);  // 32_to_64_porting
		}
	    }
	}
	else {
	    Cached_PEMODE[tpin] = PEMODE_value;
	    if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_PEMODE[tpin]), PEMODE_value);  // 32_to_64_porting
	    }
	}
    }
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetCachedPEMODE (int32 tpin) const
{
    if (tpin < PINS_PER_TPA) {
	return (Cached_PEMODE[tpin]);
    }
    return 0;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ResetCachedPEMODE (boolean doSS)
{
    for (int32 tpin = 0; tpin < PINS_PER_TPA; ++tpin)
        Cached_PEMODE[tpin] = 0x110200;  // HVTT off, VTT off, LOAD off, DIO normal, DHL normal
    
    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	int NumCachedPEMODE = sizeof (Cached_PEMODE) / sizeof (int32);
	for (int ii = 0; ii < NumCachedPEMODE; ii++) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_PEMODE[ii]), Cached_PEMODE[ii]);  // 32_to_64_porting
	}
    }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ResetCachedTGMODE (boolean doSS)
{
    memset (Cached_TGMODE, 0, sizeof (Cached_TGMODE));
    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	int NumCachedTGMODE = sizeof (Cached_TGMODE) / sizeof (int32);
	for (int ii = 0; ii < NumCachedTGMODE; ii++) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_TGMODE[ii]), Cached_TGMODE[ii]);  // 32_to_64_porting
	}
    }
}

/* *****************************************************************************/

void EV_TpaDConfig::
SetCachedFATSPTR (int32 tpin, int32 FATSPTR_value, boolean doAP)
{
    static int MAX_FX1_BOARDS = MAX_TESTER_PINS / PINS_PER_PE;	// Initialized once
    if (doAP == TRUE) {
	int segen = GetCachedSEGEN ();
	int num_boards = 0;
	const int *boardArray = InstalledResource.GetInstalledBoards (num_boards);
	for (int brd_index = 0; brd_index < num_boards; brd_index++) {
	    int brd = boardArray[brd_index];
	    if (GetCached_SEGEN_PerBoard (brd) & segen) {
		FatsptrCache.SetBoard (brd, FATSPTR_value);
	    }
        }
    }
    else {
	int segen = GetCachedSEGEN();
	int brd = tpin / PINS_PER_PE;
	if (InstalledResource.FastIsResourceInstalled (brd, PINS_PER_PE)) {
	    if (GetCached_SEGEN_PerBoard (brd) & segen) {
		FatsptrCache.SetPin (brd, tpin, FATSPTR_value);
	    }
	}
    }
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetCachedFATSPTR (int32 tpin) const
{
    return FatsptrCache.Get (tpin);
}


/* *****************************************************************************/
/* *****************************************************************************/

void EV_TpaDConfig::
InitEMRCache ()
{
    if (EMREventCache.IsEMRUsed() == TRUE)
	EMREventCache.Init();
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetEMREvent (int pin, int event, reg_names reg, boolean t13, boolean doSS)
{
    EMREventCache.SetEvent (pin, event, reg, t13, doSS);
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ClearEMREvent (int pin, reg_names reg, boolean t13)
{
    EMREventCache.ClearEvent (pin, reg, t13);
}
/* ***************************************************************************** */

void EV_TpaDConfig::
DebugEMRData ()
{
    EMREventCache.DebugDump ();
}
/* *****************************************************************************/
/* *****************************************************************************/

// UHSIO
// void EV_TpaDConfig::
// InitHSIOCoupling ()
// {
//     HSIO_State.InitHSIOCoupling();
// }

/* *****************************************************************************/

// void EV_TpaDConfig::
// InitHSIOMode ()
// {
//     memset (HSIO_Mode, EVH_NONE_MODE, sizeof (HSIO_Mode));
// }

/* *****************************************************************************/

// UHSIO
// void EV_TpaDConfig::
// SetHSIOCouplingArray (char (&coupling_array)[EV_NUM_HSIO_PINS] )
// {
//     HSIO_State.SetHSIOCouplingArray ( coupling_array );
// }

/* *****************************************************************************/

/* *****************************************************************************/

// void EV_TpaDConfig::
// SetHSIOModeArray (evh_hsio_mode (&mode_array)[EV_NUM_HSIO_BRDS] )
// {
//     for( int iidx=0; iidx < EV_NUM_HSIO_BRDS; iidx++ )
// 	HSIO_Mode[iidx] = mode_array[iidx];
// }

/* *****************************************************************************/

/* *****************************************************************************/

void EV_TpaDConfig::
SetCachedFAFMTMD (int32 tpin, int32 FAFMTMD_value, boolean doAP, boolean doSS)
{
    if (tpin < PINS_PER_TPA) {
	if (doAP == TRUE) {
	    int NumEntries = PINS_PER_TPA;
	    for (int ii = 0; ii < NumEntries; ii++) {
		Cached_FAFMTMD[ii] = FAFMTMD_value;
		if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_FAFMTMD[ii]), FAFMTMD_value);   // 32_to_64_porting
		}
	    }
	}
	else {
	    Cached_FAFMTMD[tpin] = FAFMTMD_value;
	    if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_FAFMTMD[tpin]), FAFMTMD_value);  // 32_to_64_porting
	    }
	}
    }
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetCachedFAFMTMD (int32 tpin) const
{
    if (tpin < PINS_PER_TPA) {
	return (Cached_FAFMTMD[tpin]);
    }
    return 0;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ResetCachedFAFMTMD (boolean doSS)
{
    memset (Cached_FAFMTMD, 0, sizeof (Cached_FAFMTMD));
    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	int NumCachedFAFMTMD = sizeof (Cached_FAFMTMD) / sizeof (int32);
	for (int ii = 0; ii < NumCachedFAFMTMD; ii++) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_FAFMTMD[ii]), Cached_FAFMTMD[ii]);  // 32_to_64_porting
	}
    }
}

/* *****************************************************************************/

void EV_TpaDConfig::
SetCachedPSeqFAFMTMD (int32 tpin, int32 PSeq_FAFMTMD_value, boolean doAP, boolean doSS)
{
    if (tpin < PINS_PER_TPA) {
	if (doAP == TRUE) {
	    int NumEntries = PINS_PER_TPA;
	    for (int ii = 0; ii < NumEntries; ii++) {
		Cached_PSeq_FAFMTMD[ii] = PSeq_FAFMTMD_value;
		if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_PSeq_FAFMTMD[ii]), PSeq_FAFMTMD_value); // 32_to_64_porting
		}
	    }
	}
	else {
	    Cached_PSeq_FAFMTMD[tpin] = PSeq_FAFMTMD_value;
	    if ((doSS == TRUE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_PSeq_FAFMTMD[tpin]), PSeq_FAFMTMD_value); // 32_to_64_porting
	    }
	}
    }
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetCachedPSeqFAFMTMD (int32 tpin) const
{
    if (tpin < PINS_PER_TPA) {
	return (Cached_PSeq_FAFMTMD[tpin]);
    }
    return 0;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ResetCachedPSeqFAFMTMD (boolean doSS)
{
    memset (Cached_PSeq_FAFMTMD, 0, sizeof (Cached_PSeq_FAFMTMD));
    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	int NumCachedPSeqFAFMTMD = sizeof (Cached_PSeq_FAFMTMD) / sizeof (int32);
	for (int ii = 0; ii < NumCachedPSeqFAFMTMD; ii++) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&Cached_PSeq_FAFMTMD[ii]), Cached_PSeq_FAFMTMD[ii]); // 32_to_64_porting
	}
    }
}

/* *****************************************************************************/
extern int32 EV_FX1_PATGEN_DISCREPANCY_BIT;	// Defined in $ms/4gl/class/pattern_exec/Vx6_ExecSupport.cxx
extern int32 EV_FX1_patgen_discrepancy_data;    // Defined in $ms/4gl/class/pattern_exec/Vx6_ExecSupport.cxx
/* *****************************************************************************/

void EV_TpaDConfig::
ResetIfMatch(int calId)
{
    ev_SiteIterator Iter (cxt -> ActiveSites);
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (calId == LastCalId[site]) {
            LastCalId = -1; // reset them all if any one matches
            break;
        }
    }
}

/* *****************************************************************************/

boolean EV_TpaDConfig::
UpdateRTD (boolean /* ForceIt */, int32 SSFlowNodeHandle)
{
    int current_cal_id= cxt->CurrentFocusCal->GetCalID();
    boolean UpdateForCalID = FALSE;
    ev_SiteIterator Iter (cxt -> ActiveSites);
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	if (current_cal_id != LastCalId[site]) {
	    LastCalId[site] = current_cal_id;
	    UpdateForCalID = TRUE;
	}
    }

    if (((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) || (UpdateForCalID == TRUE) || (LastBaseSteps.Bit64 != BasePeriodSteps.Bit64)) {
	if (EV_ValidGroup(cxt->init_dcl_pins)) {

	    // -------------------------------------------------------------------------------------
	    // The PatGenFX2 has a hardware bug which requires that the channel pair (in 8 channel
	    // mode) uses the same 5nS resolution counter value. A channel pair is defined as the
	    // tester channel and the tester channel + 512; for example 0&512, 1&513, etc.
	    // The UpdateRTD routine has been updated to detect the condition, and ensures that the
	    // channel pair uses the same RTD value. Class "ev_FX2RTD" is used to track the channel
	    // usage. This code should be removed for future PatGens which have this issue fixed.
	    // -------------------------------------------------------------------------------------
	    bool track_fx2_rtd = GetSystemTestChAttr().IsAttrFlagSet(evAttr_MD32CH) ? true : false;
	    ev_FX2RTD FX2RTD;

	    int channel;
            TPAChannelIterator Loop (cxt->init_dcl_pins, TRUE);
            while ((channel = Loop.Next()) != TR_NULL_PIN) {
		tr_float_t RTD = TR_NO_FLOAT; // default to bad value
		// If FocusCal is set, get the RTD from it
		if (cxt -> CurrentFocusCal != NULL) {
		    RTD = cxt -> CurrentFocusCal -> GetRTD (channel);
		}
		// If RTD is still invalid, get the RTD from standard cal
		if (RTD == TR_NO_FLOAT) {
		    if (ev_scal.GetTiming () != NULL) {
			RTD = ev_scal.GetTiming () -> GetRTD (channel);
		    }
		}
		// Update the RTD, only if it's a valid value
		if (RTD != TR_NO_FLOAT) {
		    evReg.Write (FAPRTD, channel, int32 (RTD * ev_conf.GetMarkerMulti () + 0.5));
		}

		if (track_fx2_rtd == true) {
		    evTestChAttr *attr = GetTesterChannelAttr (channel);
		    if ((attr != NULL) && (attr->IsAttrFlagSet(evAttr_MD32CH) == true))
			FX2RTD.AddChannel (channel);
		}
	    }

	    if (track_fx2_rtd == true)
		FX2RTD.WriteRTD();
	}
					/* Cache conditions */
	LastBaseSteps.Bit64 = BasePeriodSteps.Bit64;
	if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
            for (int zz = 0; zz < sizeof(LastBaseSteps)/sizeof(LastBaseSteps.Bit32[0]); zz++)
	        Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&LastBaseSteps.Bit32[zz]), LastBaseSteps.Bit32[zz]);
	}
	RTDFlowNodeId = (SSFlowNodeHandle >= 0) ? SSFlowNodeHandle : CurrentFlowNodeId;
	return TRUE;
    }
    return FALSE;
}

/* *****************************************************************************/

void EV_TpaDConfig::
ResetRTD ()
{
    if ((cxt != NULL) && (EV_ValidGroup(cxt->init_dcl_pins))) {

	ev_PackedSiteInfo SaveSites = cxt -> ActiveSites;
	cxt -> SetActiveSites (cxt -> LoadedSites);

	// -------------------------------------------------------------------------------------
	// The PatGenFX2 has a hardware bug which requires that the channel pair (in 8 channel
	// mode) uses the same 5nS resolution counter value. A channel pair is defined as the
	// tester channel and the tester channel + 512; for example 0&512, 1&513, etc.
	// The UpdateRTD routine has been updated to detect the condition, and ensures that the
	// channel pair uses the same RTD value. Class "ev_FX2RTD" is used to track the channel
	// usage. This code should be removed for future PatGens which have this issue fixed.
	// -------------------------------------------------------------------------------------
	bool track_fx2_rtd = GetSystemTestChAttr().IsAttrFlagSet(evAttr_MD32CH) ? true : false;
	ev_FX2RTD FX2RTD;

	int channel;
	TPAChannelIterator Loop (cxt->init_dcl_pins, TRUE);
	while ((channel = Loop.Next()) != TR_NULL_PIN) {
	    tr_float_t RTD = TR_NO_FLOAT; // default to bad value
	    // If FocusCal is set, get the RTD from it
	    if (cxt -> CurrentFocusCal != NULL) {
		RTD = cxt -> CurrentFocusCal -> GetRTD (channel);
	    }
	    // If RTD is still invalid, get the RTD from standard cal
	    if (RTD == TR_NO_FLOAT) {
		if (ev_scal.GetTiming () != NULL) {
		    RTD = ev_scal.GetTiming () -> GetRTD (channel);
		}
	    }
	    // Update the RTD, only if it's a valid value
	    if (RTD != TR_NO_FLOAT) {
		evReg.Write (FAPRTD, channel, int32 (RTD * ev_conf.GetMarkerMulti () + 0.5));
	    }

	    if (track_fx2_rtd == true) {
		evTestChAttr *attr = GetTesterChannelAttr (channel);
		if ((attr != NULL) && (attr->IsAttrFlagSet(evAttr_MD32CH) == true))
		    FX2RTD.AddChannel (channel);
	    }

	    // Restore the drive path delay, as SCLR resets this value
	    int32 wrVal = 0;
            if (ev_conf.GetFXBoardChanMap (channel) == EVb_PECFXHV) {
               wrVal = 0xC0000;  //Remove 2 stages from drive marker path.
               TR_DEBUG2(STD_CAL, BIT_15, FALSE, "ResetRTD - Channel %4d -- Setting Drive Path Delay to -10nS (0x%X) for PECHV", channel, wrVal);
	    }
            else if ((ev_conf.GetFXBoardChanMap (channel) == EVb_PECHS) ||
                     (ev_conf.GetFXBoardChanMap (channel) == EVb_PECFX2)) {
		wrVal = 0xA0000;  //Remove 1 stage1 from drive marker path.
		TR_DEBUG2(STD_CAL, BIT_15, FALSE, "ResetRTD - Channel %4d -- Setting Drive Path Delay to -5nS (0x%X) for PECHS/HD", channel, wrVal);
            }
            else {
               wrVal = 0x80000;  //No stages removed from drive marker path.
               TR_DEBUG2(STD_CAL, BIT_15, FALSE, "ResetRTD - Channel %4d -- Setting Drive Path Delay to default (0x%X)", channel, wrVal);
            }
            evReg.Write (SETUP, channel, wrVal);
	}

	if (track_fx2_rtd == true)
	    FX2RTD.WriteRTD();

	cxt -> SetActiveSites (SaveSites);
    }
}
//----------------------------------------------------------------------------
// HSIO Caching
// ----------------------------------------------------------------------------

void EV_TpaDConfig::SetCachedBPMUCFG    (int32 inst, int32 value)
{
    const int32 wr_ens =
           (1 <<  1)  // fvfi
         | (1 <<  3)  // mvmi
         | (1 <<  5)  // local loop
         | (1 <<  7)  // local sense
         | (1 <<  9)  // buffer MV
         | (1 << 11)  // voltage clamp
         | (1 << 13)  // sense disconnect
         | (1 << 15); // current clamp
    int32
        mask = (value & wr_ens) >> 1,
        &cache = HsioCacheRef(cacheBPMUCFG, inst, 0);

    cache = (mask & value) | (~mask & cache);
}
void EV_TpaDConfig::SetCachedBPMUIRANGE (int32 inst, int32 value)
{
    HsioCacheRef(cacheBPMUIRANGE, inst, 0) = value;
}
void EV_TpaDConfig::SetCachedBPMUMD     (int32 inst, int32 value)
{
    const int32 wr_ens = // Single bit fields
              (1 << 1)   // fvfi    calibration register access
            | (1 << 6)   // cm_inh  common mode correction enable
            | (1 << 8)   // cm_cal  select common mode cal values for software access
            | (1 << 10); // Bypass FPGA Calibratin
    int32
        mask = (value & wr_ens) >> 1,
        &cache = HsioCacheRef(cacheBPMUMD, inst, 5);

    if ((1 << 4) & value)
        mask |= (3 << 2); // current range for cal register access
    cache = (mask & value) | (~mask & cache);
}
void EV_TpaDConfig::SetCachedBADCMUXHI  (int32 inst, int32 value)
{
    HsioCacheRef(cacheBADCMUXHI, inst, 5) = value;
}

void EV_TpaDConfig::GetCachedBPMUCFG    (int32 inst, int32 &value) const
{
    value = HsioCacheRef(cacheBPMUCFG, inst, 0);
}
void EV_TpaDConfig::GetCachedBPMUIRANGE (int32 inst, int32 &value) const
{
    value = HsioCacheRef(cacheBPMUIRANGE, inst, 0);
}
void EV_TpaDConfig::GetCachedBPMUMD     (int32 inst, int32 &value) const
{
    value = HsioCacheRef(cacheBPMUMD, inst, 5);
}
int32 &EV_TpaDConfig::HsioCacheRef (int32 *cache, int32 instance, int gran)
{
    return cache[HsioCacheIdx(instance,gran)];
}
const int32 &EV_TpaDConfig::HsioCacheRef
    (const int32 *cache, int32 instance, int gran) const
{
    return cache[HsioCacheIdx(instance,gran)];
}

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

int EV_TpaDConfig::HsioCacheIdx (int32 instance, int gran) const
{
    if (instance >= HSIOTX1P)
        instance -= HSIOTX1P;
    tr_assert (instance < MAX_HSIO_SYS_BOARD_QTY * 32);
    return instance >> gran;
}
// ---------------------------------------------------------------------------
// Definition for Class : ev_CacheSegEnableContext
// ---------------------------------------------------------------------------

// Constructor : Save the SEGEN context information
ev_CacheSegEnableContext::
ev_CacheSegEnableContext ()
{
    // Save the SEGEN context information
    // Instead of reading from hardware, get the value from cache which is setup
    // to be updated whenever the SEGEN register is written.
    SavedSegmentEnableValue = ev_conf.GetCachedSEGEN (); // evReg.Read (SEGEN, 0);
} // ev_CacheSegEnableContext::ev_CacheSegEnableContext ()

// ---------------------------------------------------------------------------

// Destructor : Restore the SEGEN context information
ev_CacheSegEnableContext::
~ev_CacheSegEnableContext ()
{
    // Restore the SEGEN context information
    if (SavedSegmentEnableValue != 0) {
	evReg.Write (SEGEN, 0, (EVr_SEGEN_WRITE_BIT | (SavedSegmentEnableValue & EVr_SEGEN_DATA_MASK)));
    } // if (SavedSegmentEnableValue != 0)
} // ev_CacheSegEnableContext::~ev_CacheSegEnableContext ()

// ---------------------------------------------------------------------------

void ev_CacheSegEnableContext::
DebugDump () const
{
    fprintf (stdout, "ev_CacheSegEnableContext::DebugDump ()\n");
    fprintf (stdout, "    SavedSegmentEnableValue = %d (0x%08x)\n", SavedSegmentEnableValue, SavedSegmentEnableValue);
} // ev_CacheSegEnableContext::DebugDump ()

// *****************************************************************************

static int32 PollBoardMask[MAX_TESTER_PINS_ARRAYSIZE/(PINS_PER_PE * 32)];		// one bit per board that has polling firmware
static int32 BdsToPoll[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];				// list of board numbers that need to be polled
static int32 NumBdsToPoll = 0;								// number in list
static int32 FWPollBoards[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];				// indexed by board, flag indicating a firmware poll was queued
static int32 DACPollBoards[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];			// indexed by board, flag indicating a DAC poll was queued

void EV_TpaDConfig::
SetFirmwarePoll (int t_pin, boolean AP)
{
    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS_ARRAYSIZE)) {
	if (AP) {
    	    for (int bd = 0; bd < (FX1_MAX_TESTER_PINS / PINS_PER_PE); bd++) {
		if (PollBoardMask[bd >> 5] & (1 << (bd & 0x1F))) {
		    FWPollBoards[bd] = 1;
	    	    if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	    		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&FWPollBoards[bd]), 1);  // 32_to_64_porting
		}
	    }
	}
	else {
	    FWPollBoards[(t_pin & FX1_512PIN_MASK) / PINS_PER_PE] = 1;
	    if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	    	Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&FWPollBoards[(t_pin & FX1_512PIN_MASK) / PINS_PER_PE]), 1); // 32_to_64_porting
	}
    }
}

void EV_TpaDConfig::
ResolveFirmwarePoll ()
{
    ProgramFirmwarePoll = FALSE;
    //
    // FirmwarePoll is always off in simulate mode
    if (tr_sp->hwp_to_hw == 0)
        return;

    memset(PollBoardMask, char(0), sizeof(PollBoardMask));
    memset(FWPollBoards, char(0), sizeof(FWPollBoards));
    memset(DACPollBoards, char(0), sizeof(DACPollBoards));
    NumBdsToPoll = 0;
    int t_pin;
    TPAChannelIterator Loop (cxt->init_dcl_pins, TRUE);
    while ((t_pin = Loop.Next()) != TR_NULL_PIN) {
	int rt_pin = t_pin & FX1_512PIN_MASK;
	bool found = false;
	for (int ii = 0; ii < EV_DIM(PollBoardTypes); ii++) {
	    if (FXBoardChanMap[rt_pin] == PollBoardTypes[ii])
		found = true;
	}
	if (found) {
	    int bd = rt_pin / PINS_PER_PE;
	    PollBoardMask[bd >> 5] |= (1 << (bd & 0x1F));
	}
    }
    for (int bd = 0; bd < (FX1_MAX_TESTER_PINS / PINS_PER_PE); bd++) {
	if (PollBoardMask[bd >> 5] & (1 << (bd & 0x1F)))
	    BdsToPoll[NumBdsToPoll++] = bd;
    }
    if (NumBdsToPoll > 0)
	ProgramFirmwarePoll = TRUE;
}
boolean EV_TpaDConfig::
ExecuteFirmwarePoll () const
{
    bool not_done = (BdsToPoll > reinterpret_cast<void*>(0)) ? true : false;
    int timeout = 0;
    boolean ret = FALSE;
    while(not_done) {
	int num_not_done = 0;
	for (int ii = 0; ii < NumBdsToPoll; ii++) {
	    if (FWPollBoards[BdsToPoll[ii]]) {
#ifndef TPA_SIM
	    	timeout++;
	    	if ((evReg.Read(PPBUG, BdsToPoll[ii] * PINS_PER_PE) & 1) == 0)
		    FWPollBoards[BdsToPoll[ii]] = 0;
		else
		    num_not_done++;
#endif
		ret = TRUE;
	    }
	}
	if ((num_not_done == 0) || (timeout > 1000))                        // 1000 register reads is around 3mS
	    not_done = false;
	else
	  sched_yield();
    }
    return ret;
}

void EV_TpaDConfig::
SetDACPoll(int t_pin)
{
    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS_ARRAYSIZE)) {
	ExecuteFirmwarePoll();						// need to protect against state machine (firmware) busy
	if (AllPinWrite) {
    	    for (int bd = 0; bd < (FX1_MAX_TESTER_PINS / PINS_PER_PE); bd++) {
		if (PollBoardMask[bd >> 5] & (1 << (bd & 0x1F))) {
		    DACPollBoards[bd] = 1;
	    	    if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	    		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&DACPollBoards[bd]), 1);  // 32_to_64_porting
		}
	    }
	}
	else {
	    DACPollBoards[(t_pin & FX1_512PIN_MASK) / PINS_PER_PE] = 1;
	    if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	    	Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&DACPollBoards[(t_pin & FX1_512PIN_MASK) / PINS_PER_PE]), 1);  // 32_to_64_porting
	}
    }
}

void EV_TpaDConfig::
DoDACLevelsBusy() const
{
    bool not_done = (BdsToPoll > reinterpret_cast<void*>(0)) ? true : false;
    int timeout = 0;
    while(not_done) {
	int num_not_done = 0;
	for (int ii = 0; ii < NumBdsToPoll; ii++) {
	    if (DACPollBoards[BdsToPoll[ii]]) {
	    	timeout++;
	    	if ((evReg.Read(PPBUG, BdsToPoll[ii] * PINS_PER_PE) & 1) == 0)
		    DACPollBoards[BdsToPoll[ii]] = 0;
		else
		    num_not_done++;
	    }
	}
	if ((num_not_done == 0) || (timeout > 1000))                        // 1000 register reads is around 3mS
	    not_done = false;
    }
}

/* ***************************************************************************** */
unsigned32 ev_SiteManager::
GetSiteFails(int bd, int word) const
{
    Region_Timer rt( "ev_SiteManager::GetSiteFails", __FILE__, __LINE__, 0);
    if (IsDirty) {
	((ev_SiteManager *)this) -> Resolve();
	if (TR_DEBUG(DEVICE_SUPPORT, BIT_16, 0))
	    DebugDump(stdout, 1);
    }
    unsigned32 ret = 0;
    if (NumRecs > 0) {
	int nboards = MaxChanNum / PINS_PER_PE;
	if ((bd >= 0) && (bd < nboards) && (BdChanInfo.IsNull (bd) == false)) {
	    const VIntArray &BdChanInfo_bd = BdChanInfo[bd];
	    int len = BdChanInfo_bd.GetSize() / ev_SiteChanInfoStructWords;
	    if (len > 0) {
    		ev_SiteMaskT active;
    		ev_SiteIterator iter(cxt -> ActiveSites);
    		for (ev_SiteNumber sn = iter.Start(); !iter.Done(); sn = iter.Next())
	    	    active.SetBit(sn - 1);
	        int pin_mask = -1;
		const ev_SiteChanInfoStruct *rec = (const ev_SiteChanInfoStruct *)BdChanInfo_bd.GetArray();
		for (int ii = 0; ii < len; ii++) {
		    if (active.GetWord(word) & rec[ii].SiteMask.GetWord(word)) {
			if (pin_mask < 0)
			    pin_mask = evReg.Read(FAFPIN, bd * PINS_PER_PE);
			if (pin_mask & rec[ii].ChanMask)
			    ret |= (rec[ii].SiteMask.GetWord(word) & active.GetWord(word));
		    }
		}
	    }
	}
    }
    return ret;
}

unsigned32 ev_SiteManager::
GetSiteFails(int word) const
{
    Region_Timer rt( "ev_SiteManager::GetSiteFails", __FILE__, __LINE__, 0);
    if (IsDirty) {
	((ev_SiteManager *)this) -> Resolve();
	if (TR_DEBUG(DEVICE_SUPPORT, BIT_16, 0))
	    DebugDump(stdout, 1);
    }
    unsigned32 ret = 0;
    if (NumRecs > 0) {
    	ev_SiteMaskT active;
    	ev_SiteIterator iter(cxt -> ActiveSites);
    	for (ev_SiteNumber sn = iter.Start(); !iter.Done(); sn = iter.Next())
	    active.SetBit(sn - 1);
	int nboards = MaxChanNum / PINS_PER_PE;
	for (int bd = 0; bd < nboards; bd++) {
	    if (BdChanInfo.IsNull (bd) == false) {
		const VIntArray &BdChanInfo_bd = BdChanInfo[bd];
		int len = BdChanInfo_bd.GetSize() / ev_SiteChanInfoStructWords;
		int pin_mask = -1;
		if (len > 0) {
		    const ev_SiteChanInfoStruct *rec = (const ev_SiteChanInfoStruct *)BdChanInfo_bd.GetArray();
		    for (int ii = 0; ii < len; ii++) {
			if (active.GetWord(word) & rec[ii].SiteMask.GetWord(word)) {
			    if (pin_mask < 0)
				pin_mask = evReg.Read(FAFPIN, bd * PINS_PER_PE);
			    if (pin_mask & rec[ii].ChanMask)
				ret |= (rec[ii].SiteMask.GetWord(word) & active.GetWord(word));
			}
		    }
		} // if (len > 0)
	    } // if (BdChanInfo.IsNull (bd) == false)
	} // for (int bd = 0; ...)
    }
    return ret;
}

void ev_SiteManager::
GetSiteFails(ev_SiteMaskT &fails) const
{
    Region_Timer rt( "ev_SiteManager::GetSiteFails", __FILE__, __LINE__, 0);
    if (IsDirty) {
	((ev_SiteManager *)this) -> Resolve();
	if (TR_DEBUG(DEVICE_SUPPORT, BIT_16, 0))
	    DebugDump(stdout, 1);
    }
    fails.ResetAllBits();
    if (NumRecs > 0) {
        int segen = ev_conf.GetCachedSEGEN();
        if (segen & 0xFF)
            segen &= 0xFF;
	int nboards = MaxChanNum / PINS_PER_PE;
	for (int bd = 0; bd < nboards; bd++) {
	    if ((BdChanInfo.IsNull (bd) == false) && (ev_conf.GetCached_SEGEN_PerBoard(bd) & segen)) {
		const VIntArray &BdChanInfo_bd = BdChanInfo[bd];
		int len = BdChanInfo_bd.GetSize() / ev_SiteChanInfoStructWords;
		int pin_mask = -1;
		if (len > 0) {
		    const ev_SiteChanInfoStruct *rec = (const ev_SiteChanInfoStruct *)BdChanInfo_bd.GetArray();
		    for (int ii = 0; ii < len; ii++) {
			if (pin_mask < 0)
			    pin_mask = evReg.Read(FAFPIN, bd * PINS_PER_PE);
			if (pin_mask & rec[ii].ChanMask)
			    fails |= rec[ii].SiteMask;
		    }
		} // if (len > 0)
	    } // if (BdChanInfo.IsNull (bd) == false)
	} // for (int bd = 0; ...)
    }
}

/* On the FX1 the all pin read does not work so it makes no sense to use FAFFLG. So we use FAFPIN for everything. */

void ev_SiteManager::
Resolve()
{
    if (IsDirty) {
	BdChanInfo.Zap();
	NumRecs = 0;
	memset(BdMask, char(0), sizeof(BdMask));
						/* sort the channels by board and usage */
	int ChanUsage[ev_MaxPossibleSiteBds][PINS_PER_PE];
	memset(ChanUsage, char(0), sizeof(ChanUsage));
	SharedChans.Zap();
	int ii = 0;
	for (ii = 0; ii < NumLoadSite; ii++) {
	    for (int t_pin = 0; t_pin < NChansPerSite[ii]; t_pin++) {
		if (ChansPerSite[ii][t_pin >> 5] & (1 << (t_pin & 0x1F))) {
		    ChanUsage[t_pin / PINS_PER_PE][t_pin & (PINS_PER_PE - 1)]++;
		    // If ChanUsage[][] == 2, it means that t_pin is shared.
		    // If number is bigger than 2, don't need to update as it already updated when it was 2.
		    if (ChanUsage[t_pin / PINS_PER_PE][t_pin & (PINS_PER_PE - 1)] == 2) {
			SharedChans[SharedChans.FindEmpty()] = t_pin;
		   }
		}
	    }
	}
	
	int nboards = MaxChanNum / PINS_PER_PE;
        if(nboards > 0) (void)BdChanInfo[nboards - 1];
	for (ii = 0; ii < nboards; ii++) {
	    /* count the number of channels used on the board */
	    int nchans = 0, chan = 0;
	    for (chan = 0; chan < PINS_PER_PE; chan++)
		if (ChanUsage[ii][chan] > 0)
		    nchans++;
	    if (nchans > 0) {			/* process the channels */
		NumRecs += nchans;
		BdChanInfo[ii].PreSize((nchans * ev_SiteChanInfoStructWords) - 1);
		ev_SiteChanInfoStruct *chinfo = (ev_SiteChanInfoStruct *)BdChanInfo[ii].GetArray();
		int num = 0;
		for (chan = 0; chan < PINS_PER_PE; chan++) {
		    if (ChanUsage[ii][chan] > 0) {
			chinfo[num].ChanMask = (1 << chan);
			int t_pin = (ii * PINS_PER_PE) + chan;
			for (int zz = 0; zz < NumLoadSite; zz++) {
			    // (NChansPerSite[zz] > 0) indicates site (zz + 1) is loaded site.
			    if ((NChansPerSite[zz] > 0) && (t_pin < NChansPerSite[zz]) && (ChansPerSite[zz][t_pin >> 5] & (1 << (t_pin & 0x1F))))
				chinfo[num].SiteMask.SetBit(zz);
			}
			num++;
		    }
		}
	    }
	}
	IsDirty = false;
    }
}

void ev_SiteManager::
DisableSharedPins(const ev_SiteInfo &disable_sites)
{
    int num_sh_pin = NumSharedChannels();
    if (num_sh_pin > 0) {
    	int sites[ev_MaxSite + 1];
    	int nsites = 0;
    	ev_SiteIterator Iter(cxt -> ActiveSites);
    	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    if (disable_sites.IsSiteSet(ev_SiteNumber(site)) == FALSE)
	    	sites[nsites++] = site - 1;
	int *chans = SharedChans.GetArray();
	for (int ii = 0; ii < num_sh_pin; ii++) {
	    bool do_disable = true;
	    int t_pin = chans[ii];
	    for (int sn = 0; sn < nsites; sn++)
		if ((NChansPerSite[sites[sn]] > 0) && (ChansPerSite[sites[sn]][t_pin >> 5] & (1 << (t_pin & 0x1F))))
		    do_disable = false;
	    if (do_disable) {
		// For disabled site pin, disable its TG's as well by switching to upper 64 markers (pre-programmed to NO-ACTION)
		// to avoid the PATGEN lockup problem during Searches per site
		evReg.Write (SETUP, t_pin, 0x03800000);
		evReg.Write (MSFMM, t_pin, 0xFFFFFFFF);
		// Maskout compare
		evReg.Write(FAPFMSK, t_pin, 0x3);
	    }
	}
    }
}

// ---------------------------------------------------------------------------

void EV_TpaDConfig::
Update_REGSEGID () const
{
    int segen = GetCachedSEGEN ();
    int num_boards = 0;
    const int *boardArray = InstalledResource.GetInstalledBoards (num_boards, BoardResourceDatabase::BoardResourcePhysicalView);
    for (int brd_index = 0; brd_index < num_boards; brd_index++) {
	int brd = boardArray[brd_index];
	int32 brd_segen = GetCached_SEGEN_PerBoard (brd);
	if (brd_segen & segen) {
	    int brd_segid = -1; // default to invalid value
	    // Convert the brd_segen to brd_segid
	    switch (brd_segen & EVr_SEGEN_DATA_MASK) {
		case 0x0001: brd_segid = 0; break;
		case 0x0002: brd_segid = 1; break;
		case 0x0004: brd_segid = 2; break;
		case 0x0008: brd_segid = 3; break;
		case 0x0010: brd_segid = 4; break;
		case 0x0020: brd_segid = 5; break;
		case 0x0040: brd_segid = 6; break;
		case 0x0080: brd_segid = 7; break;
		default: break;
	    } // switch (brd_segen & EVr_SEGEN_DATA_MASK)
	    if (brd_segid != -1) {
		evReg.Write (_REGSEGID, brd * PINS_PER_PE, (BIT_4 | brd_segid));
		evReg.Write (_REGSEGN16, brd * PINS_PER_PE, (BIT_16 | (brd_segen&0xffff)));
	    } // if (brd_segid != -1)
	} // if (brd_segen & segen)
    } // for (int brd_index = 0; ...)
} // EV_TpaDConfig::Update_REGSEGID ()

// ---------------------------------------------------------------------------

void ProgramBasePeriod(double base_per)
{
    ev_conf.SetBasePeriod(base_per);
}

void ProgramBasePeriodHR(long double base_per)
{
    ev_conf.SetBasePeriodHR(base_per);
}


