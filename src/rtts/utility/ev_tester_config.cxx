/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_tester_config.cxx

    Created:  Mark Deome,  Date 4-6-90

    Purpose: Routines to setup and initialize static and dynamic configurations.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        5-19-93  -tjl-  Updated to get CPMU cal to work. (delta series)
        6-07-93  -tjl-  Added DpsIMRangeStatic and DpsIMRangeHold for DUTP.
       10-05-93   vas   Updated for revised tester_config_struct
       10-22-93   vas   Revised evC_bid_config[] location
	1-03-94   vas   Revised to correctly read Delta Series PE card board IDs
	1-25-94   vas   Revised for Delta Series WTM and EMM memories
	4-22-94   vas   Added check for second TPAT on D50
	6-15-94   vas   Changed ev_set_bid_array() return parameter type to void
        4-14-95   vas   Revised to use EV_ALLPIN_WRITE macro
	6-01-95  ISOBE  Supported Delta50C and DeltaET/AL7260
        6-28-95   vas   Corrected initial value of EV_TpaDConfig::DpsType[] for D50
	7-11-95   vas   Revised setting of ValidPPmu[] in EV_TpaDConfig::UpdateConfig() for DS
       08-30-96  DHJ  LTXtr07688:  Added EVb_DWBFM using same data as EVB_DWBF
       12-17-96  vas    Revised for Delta NT (SPR LTXtr08407).
       04-07-97  vas    Revised for Delta NT - retrofit two TPATs (SPR LTXtr08407).
       06-17-97  vas    Revised for improved register R/W handling (SPR LTXtr11584)
       07-21-97  vas    Revised to remove DNT conditional compile symbol (SPR LTXtr12059)
       07-29-98  vas    Revised 'ev_get_board_ids()' to find VME boards (SPR LTXsj22232)
       08-06-98  vas    Revised 'ev_get_board_ids()' for PECHF boards (SPR LTXsj22352)
       12-02-98  vas    Added check for TSINTs used by test program (SPR LTXun01461)
       12/03/98  -mpb-  Change default base period from 5nS to 1nS (SPR LTXun01445)
       05-25-99  vas    Added initialization of FARM/HSDC mapping (SPR LTXun04326)
       06-02-99  vas    Added load of FARM/HSDC mapping (SPR LTXun04326)
       06-08-99  vas    Base Period Primitive Support for Fusion HF (SPR LTXun03974)
       07-21-99  vas    Added tester config baseline for Fusion HF (SPR LTXun05617)
       08-20-99  vas    Revised for MUXed Test Heads (SPR LTXun05291)
       09-10-99  vas    Update TSW For Two Test Heads (SPR LTXun05291)
       01-13-00  vas    Deleted obsolete D50 board types (SPR LTXun08265)
       03-20-00  vas    Revise for MUX head split memory (SPR LTXun09930)
       07-05-00  eyy    Added ABDB starting channel info (SPR LTXun11993)
       01-10-01  jw     Added assignment statement and initialization 
                        for BusType (SPR LTXun14702)
       05-15-02  jw     Added VX4 PPmuMeasRange (SPR LTXun21491)
       12-21-02  vas    Deleted obsolete code and revised for pin expansion to 2048 pins (SPR LTXun23525)
       08-09-04  vas    Added PECVX/JPEC GTO boards to config (SPR 90653)

   ***************************************************************************** */
#include <tpa_context.h>
#include <stdarg.h>


#define EV_MAX_BID_WORDS (int32)((EV_SB_MAX_CONFIG + 3) / 4)
#define EV_MAX_BID_INDEX (EV_MAX_BID_WORDS - EVc_MAX_SRAM_CF)

#define EV_GET_STORED_CONFIG(xindex) (ev_sram_rword(EV_MAX_BID_INDEX - (xindex)))
#define EV_STORE_CONFIG(xindex,value) (ev_sram_wword(EV_MAX_BID_INDEX - (xindex), (value)))
#define EV_INIT_BASE_PER -20

/* ***************************************************************************** */
			/* the following should be killed in near future */
static struct tpa_dconfig_t tpa_config;         /* dynamic config struct */
struct tpa_dconfig_t *tpa_cf = &tpa_config;     /* dynamic config pointer */

/* configuration board ID array */
static struct evC_bid_config_t evC_bid_config[MAX_BOARDS_PER_SYS/MAX_TPA];

/* TPA globals */
// moved externs to tester_config.h 
// extern boolean second_tpat;        /* flags presence of second TPAT board for the TPA (Delta 50) */
// extern int PinsPerTPA;		   /* should contain the correct number of pins per TPA based on TPAT */

/* *****************************************************************************
   Routine: ev_load_tpa_config
   Purpose: Routine to load user config data to TPA dynamic and static config.
   ***************************************************************************** */
   

/* ***************************************************************************** */

EV_TpaDConfig::
~EV_TpaDConfig()
{
}

/* ***************************************************************************** */
/* PPMU Config */

int32 EV_TpaDConfig::
GetPPmuMeasRange (int32 pin) const
{
    if ((pin >= 0) && (pin < PPMU_PER_TPA))
	return PPmuMeasRange[pin] & 0xFF;		/* calculated calibration range is in first byte */
    return 0;
}

//*****************************
#include <ev_stored_state.h>
//*****************************

 

void EV_TpaDConfig::
SetRtdValue (int hd, int pin, int value, boolean NoStoredState)   
{ 
    RtdValue[hd][pin] = value; 
    if ((NoStoredState == FALSE) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
	Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &RtdValue[hd][pin], value);
}


void EV_TpaDConfig::
SetBasePeriod (double base_per)
{
    double freq = double (1.0 / (base_per * PTS_TO_TGEN_CONVERSION_FACTOR));
    int32 steps = int (((PTS_CLOCK_DEFAULT - freq) * BASE_PERIOD_STEP_RATIO) + 0.5);
    SetBasePeriod (steps);
    UpdateRTD ();
}

/* 
 * EV_VCO_DIVIDER = Number used to obtain a number between 0 and 255 with a linear 
 * representation of the base period steps between 1ns ~ 1.125nS
 */
#define EV_VCO_DIVIDER (int32 (((250e6 -  (1 / (4 * 1.125e-9))) * 10.0)) / 255.95)

/* ***************************************************************************** */

static const int MinSpanRatio = int (65535.0 / 1.125);
int32 EV_TpaDConfig::
GetBaseOffset (int32)
{

    return SpanRatio;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedSPEDIFF (int32 tch, int32 value)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	int32 old_cached_value = Cached_SPEDIFF [tch];
	int32 new_cached_value = 0;
	// Update Compare Differential
	new_cached_value |= (((value & EVr_SPEDIFF_COMPARE_DIFF_WP_MASK ) ? value : old_cached_value) & EVr_SPEDIFF_COMPARE_DIFF_DATA_MASK );
	// Update Compare Mux
	new_cached_value |= (((value & EVr_SPEDIFF_COMPARE_MUX_WP_MASK  ) ? value : old_cached_value) & EVr_SPEDIFF_COMPARE_MUX_DATA_MASK  );
	// Update Compare ZRTD
	new_cached_value |= (((value & EVr_SPEDIFF_COMPARE_ZRTD_WP_MASK ) ? value : old_cached_value) & EVr_SPEDIFF_COMPARE_ZRTD_DATA_MASK );
	// Update Compare Reclock
	new_cached_value |= (((value & EVr_SPEDIFF_COMPARE_RECLK_WP_MASK) ? value : old_cached_value) & EVr_SPEDIFF_COMPARE_RECLK_DATA_MASK);
	// Update Compare Swap (Not supported)
	new_cached_value |= (((value & EVr_SPEDIFF_COMPARE_SWAP_WP_MASK ) ? value : old_cached_value) & EVr_SPEDIFF_COMPARE_SWAP_DATA_MASK );
	// Update Drive Mux
	new_cached_value |= (((value & EVr_SPEDIFF_DRIVE_MUX_WP_MASK    ) ? value : old_cached_value) & EVr_SPEDIFF_DRIVE_MUX_DATA_MASK    );
	// Update Drive Invert
	new_cached_value |= (((value & EVr_SPEDIFF_DRIVE_INV_WP_MASK    ) ? value : old_cached_value) & EVr_SPEDIFF_DRIVE_INV_DATA_MASK    );
	// Update Drive Low Voltage Mode
	new_cached_value |= (((value & EVr_SPEDIFF_DRIVE_LV_WP_MASK     ) ? value : old_cached_value) & EVr_SPEDIFF_DRIVE_LV_DATA_MASK     );
	// Update Drive Reclock
	new_cached_value |= (((value & EVr_SPEDIFF_DRIVE_RECLK_WP_MASK  ) ? value : old_cached_value) & EVr_SPEDIFF_DRIVE_RECLK_DATA_MASK  );
	// Update Source Sync Bits
	new_cached_value |= (((value & BIT_22                           ) ? value : old_cached_value) & (BIT_21 | BIT_20)                  );
	// Update the cache with new SPEDIFF value
	Cached_SPEDIFF [tch] = new_cached_value;
    }
}

void EV_TpaDConfig::
PresetCachedSPEDIFF (int32 value)
{
    if (value == 0) {
	// exception for value == 0, as that is what tr_system_reset() is calling with
	for (int ii = 0; ii < MAX_TESTER_PINS; ii++) {
	    Cached_SPEDIFF[ii] = value;
	}
    }
    else {
	// Update the value with all write-protect mask, as its used by SetCachedSPEDIFF ()
	// to identify which cache to clear
	value |= (EVr_SPEDIFF_COMPARE_DIFF_WP_MASK  |
		  EVr_SPEDIFF_COMPARE_MUX_WP_MASK   |
		  EVr_SPEDIFF_COMPARE_ZRTD_WP_MASK  |
		  EVr_SPEDIFF_COMPARE_RECLK_WP_MASK |
		  EVr_SPEDIFF_COMPARE_SWAP_WP_MASK  |
		  EVr_SPEDIFF_DRIVE_MUX_WP_MASK     |
		  EVr_SPEDIFF_DRIVE_INV_WP_MASK     |
		  EVr_SPEDIFF_DRIVE_LV_WP_MASK      |
		  EVr_SPEDIFF_DRIVE_RECLK_WP_MASK   |
		  BIT_22);
	for (int tch = 0; tch < MAX_TESTER_PINS; tch++) {
	    SetCachedSPEDIFF (tch, value);
	}
    }
}

/* ********************************************************************** */

int32 EV_TpaDConfig::
GetCachedPEDIFF (int32 tch) const
{
    int32 cached_value = 0;
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	int32 cache_array_index = tch >> 1;
	cached_value = Cached_PEDIFF_DriveMode[cache_array_index];
	cached_value |= Cached_PEDIFF_InvertData[cache_array_index];
	cached_value |= Cached_PEDIFF_CompareMode[cache_array_index];
	cached_value |= Cached_PEDIFF_ReclockMode[cache_array_index];
	cached_value |= Cached_PEDIFF_SourceSyncMode[cache_array_index];
	cached_value |= Cached_PEDIFF_LowVoltageMode[cache_array_index];
	cached_value |= Cached_PEDIFF_FireWireMode[cache_array_index];
    }
    return (cached_value);
}

void EV_TpaDConfig::
SetCachedPEDIFF (int32 tch, int32 value, boolean doSS)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	int32 cache_array_index = tch >> 1;
	if (value & EVr_PEDIFF_DRIVE_MODE_WP_MASK) {
	    int32 drive_mode_value = value & EVr_PEDIFF_DRIVE_MODE_DATA_MASK;
	    Cached_PEDIFF_DriveMode[cache_array_index] = drive_mode_value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDIFF_DriveMode[cache_array_index], drive_mode_value);
	    }
	}
	if (value & EVr_PEDIFF_DRIVE_INV_WP_MASK) {
	    int32 invert_data_value = value & EVr_PEDIFF_DRIVE_INV_AB_DATA_MASK;
	    Cached_PEDIFF_InvertData[cache_array_index] = invert_data_value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDIFF_InvertData[cache_array_index], invert_data_value);
	    }
	}
	if (value & EVr_PEDIFF_COMPARE_MODE_WP_MASK) {
	    int32 compare_mode_value = value & EVr_PEDIFF_COMPARE_MODE_DATA_MASK;
	    Cached_PEDIFF_CompareMode[cache_array_index] = compare_mode_value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDIFF_CompareMode[cache_array_index], compare_mode_value);
	    }
	}
	if (value & EVr_PEDIFF_COMPARE_RECLK_WP_MASK) {
	    int32 reclock_mode_value = value & EVr_PEDIFF_COMPARE_RECLK_AB_DATA_MASK;
	    Cached_PEDIFF_ReclockMode[cache_array_index] = reclock_mode_value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDIFF_ReclockMode[cache_array_index], reclock_mode_value);
	    }
	}
	if (value & EVr_PEDIFF_COMPARE_SS_WP_MASK) {
	    int32 source_sunc_mode = value & EVr_PEDIFF_COMPARE_SS_DATA_MASK;
	    Cached_PEDIFF_SourceSyncMode[cache_array_index] = source_sunc_mode;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDIFF_SourceSyncMode[cache_array_index], source_sunc_mode);
	    }
	}
	if (value & EVr_PEDIFF_DRIVE_LV_WP_MASK) {
	    int32 low_voltage_mode = value & EVr_PEDIFF_DRIVE_LV_DATA_MASK;
	    Cached_PEDIFF_LowVoltageMode[cache_array_index] = low_voltage_mode;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDIFF_LowVoltageMode[cache_array_index], low_voltage_mode);
	    }
	}
	if (value & EVr_PEDIFF_FIRE_WIRE_WP_MASK) {
	    int32 fire_wire_mode = value & EVr_PEDIFF_FIRE_WIRE_DATA_MASK;
	    Cached_PEDIFF_FireWireMode[cache_array_index] = fire_wire_mode;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDIFF_FireWireMode[cache_array_index], fire_wire_mode);
	    }
	}
    }
}

void EV_TpaDConfig::
PresetCachedPEDIFF (int32 value)
{
    if (value == 0) {
	// exception for value == 0, as that is what tr_system_reset() is calling with
	int MaxIndex = MAX_TESTER_PINS / 2;
	for (int ii = 0; ii < MaxIndex; ii++) {
	    Cached_PEDIFF_DriveMode[ii]      = value;
	    Cached_PEDIFF_InvertData[ii]     = value;
	    Cached_PEDIFF_CompareMode[ii]    = value;
	    Cached_PEDIFF_ReclockMode[ii]    = value;
	    Cached_PEDIFF_SourceSyncMode[ii] = value;
	    Cached_PEDIFF_LowVoltageMode[ii] = value;
	    Cached_PEDIFF_FireWireMode[ii]   = value;
	}
	PresetCachedSPEDIFF (0);	// preset the SPEDIFF cache, along with PEDIFF cache
    }
    else {
	// Update the value with all write-protect mask, as its used by SetCachedPEDIFF ()
	// to identify which cache to clear
	value |= (EVr_PEDIFF_DRIVE_MODE_WP_MASK    |
		  EVr_PEDIFF_DRIVE_INV_WP_MASK     |
		  EVr_PEDIFF_COMPARE_MODE_WP_MASK  |
		  EVr_PEDIFF_COMPARE_RECLK_WP_MASK |
		  EVr_PEDIFF_COMPARE_SS_WP_MASK    |
		  EVr_PEDIFF_DRIVE_LV_WP_MASK      |
		  EVr_PEDIFF_FIRE_WIRE_WP_MASK);
	for (int tch = 0; tch < MAX_TESTER_PINS; tch += 2) {
	    SetCachedPEDIFF (tch, value);
	}
	// PresetCachedSPEDIFF (converted value from PEDIFF format to SPEDIFF format)	Not done as not needed at present
    }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedPEDVH (int32 tch, int32 value, boolean doSS)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	Cached_PEDVH[tch] = value;
	if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDVH[tch], value);
	}
    }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedPEDVL (int32 tch, int32 value, boolean doSS)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	Cached_PEDVL[tch] = value;
	if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEDVL[tch], value);
	}
    }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedPEVTRM (int32 tch, int32 value, boolean doSS)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	Cached_PEVTRM[tch] = value;
	if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEVTRM[tch], value);
	}
    }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedPERLY (int32 tch, int32 value, boolean doSS)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
        if (value & 0x800 ) {
	    Cached_PERLY[tch] = value & 0x400;
	    if (doSS && (Current_SS_Open != NULL)) {
	        Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PERLY[tch], Cached_PERLY[tch]);
	    }
	}
    }
}

/* ***************************************************************************** */


void EV_TpaDConfig::
PresetCachedPEVTRM (int32 value)
{
    for (int ii = 0; ii < MAX_TESTER_PINS; ii++)
	Cached_PEVTRM[ii] = value;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedPEVPUP (int32 tch, int32 value, boolean doSS)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	Cached_PEVPUP[tch] = value;
	if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEVPUP[tch], value);
	}
    }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
PresetCachedPEVPUP (int32 value)
{
    for (int ii = 0; ii < MAX_TESTER_PINS; ii++)
	Cached_PEVPUP[ii] = value;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedPEVPDN (int32 tch, int32 value, boolean doSS)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	Cached_PEVPDN[tch] = value;
	if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &Cached_PEVPDN[tch], value);
	}
    }
}

/* ***************************************************************************** */

void EV_TpaDConfig::
PresetCachedPEVPDN (int32 value)
{
    for (int ii = 0; ii < MAX_TESTER_PINS; ii++)
	Cached_PEVPDN[ii] = value;
}


/* ***************************************************************************** */

void EV_TpaDConfig::
InitSSCache (boolean ResetRTD)
{
    if (ResetRTD == TRUE) {
	UpdateRTD (TRUE);       /* this call must be performed prior to memset of SSRtdAddition */
    }
    memset (SSClkMode, char(0), sizeof(SSClkMode));
    memset (SSDataMode, char(0), sizeof(SSDataMode));
    memset (MCLSSDataMode, char(0), sizeof(MCLSSDataMode));
    memset (SSRtdAddition, char (0), sizeof (SSRtdAddition));
    memset (SSClockValue, char (0), sizeof (SSClockValue));
    memset (SSClockPeriod, char (0), sizeof (SSClockPeriod));
    memset (SSDataPhase, char (0), sizeof (SSDataPhase));
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetSSClkMode (int32 clk_tch) const
{
    int32 ret = 0;
    if ((clk_tch >= 0) && (clk_tch < MAX_TESTER_PINS)) {		/* internal clock pin */
	int bd = clk_tch / PINS_PER_PE;
	int chan = clk_tch & (PINS_PER_PE - 1);
	if ((chan >= EVr_INT_SSCP_B) && (chan <= EVr_INT_SSCN_B) && (SSClkMode[bd][0] == 1))	/* lower half of the board */
	    ret |= 0xF;				                                                /* one bit for every two pins */
	if ((chan >= EVr_INT_SSCP_A) && (chan <= EVr_INT_SSCN_A) && (SSClkMode[bd][1] == 1))    /* upper half of the board */
	    ret |= 0xF0;			                                                /* one bit for every two pins */
    }
    else if ((clk_tch >= ev_FIRST_EXT_SS_CLOCK) && (clk_tch <= ev_LAST_EXT_SS_CLOCK)) {		/* external clock pin */
	int bd = (clk_tch <= SSCP_CLOCK) ? clk_tch - SSCP0 : clk_tch - SSCN0;
	if (SSClkMode[bd][0] == 0)
	    ret |= 0xF;
	if (SSClkMode[bd][1] == 0)
	    ret |= 0xF0;
    }
    return ret;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetSSClockValue(int32 clk_tch, tr_float_t value)
{
    if ((clk_tch >= 0) && (clk_tch < MAX_TESTER_PINS)) {		/* internal clock pin */
	int bd = clk_tch / PINS_PER_PE;
	int chan = clk_tch & (PINS_PER_PE - 1);
	if ((chan >= EVr_INT_SSCP_B) && (chan <= EVr_INT_SSCN_B) && (SSClkMode[bd][0] == 1))
	    SSClockValue[bd][0] = value;
	if ((chan >= EVr_INT_SSCP_A) && (chan <= EVr_INT_SSCN_A) && (SSClkMode[bd][1] == 1))
	    SSClockValue[bd][1] = value;
    }
    else if ((clk_tch >= ev_FIRST_EXT_SS_CLOCK) && (clk_tch <= ev_LAST_EXT_SS_CLOCK)) {		/* external clock pin */
	int bd = (clk_tch <= SSCP_CLOCK) ? clk_tch - SSCP0 : clk_tch - SSCN0;
	if (SSClkMode[bd][0] == 0)
	    SSClockValue[bd][0] = value;
	if (SSClkMode[bd][1] == 0)
	    SSClockValue[bd][1] = value;
    }
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
SetMCLSSDataMode (int tch, int value, boolean doAP)
{
    int mode = value & 0x3;

    if ((tch >= 0) && (tch < PINS_PER_TPA)) {
	switch (mode) {
	    case EVs_PIN_SS_CLEAR:
		MCLSSDataMode[tch] = 0;
		break;
	    case EVs_PIN_IS_NON_DDR3:
		MCLSSDataMode[tch] = EVs_PIN_IS_NON_DDR3;
		break;
	    case EVs_PIN_IS_DDR3:
		MCLSSDataMode[tch] = EVs_PIN_IS_DDR3 | MCLSSDataMode[tch ^ 1];
		break;
	    case EVs_PIN_IS_DDR4:
		if (tch & 0x1) {
		    MCLSSDataMode[tch | 0x1] = EVs_PIN_IS_DDR4;
		    MCLSSDataMode[tch & 0xfffffffe] = EVs_PIN_IS_NON_DDR3;
		}
		break;
	    default:
		break;
	}
	MCLSSDataMode[tch] |= value & EVS_PIN_IS_DMM;
	return (MCLSSDataMode[tch] & 0x3);
    }
    return 0;
}

/* ***************************************************************************** */

int EV_TpaDConfig::
GetMCLSSDataMode (int32 tch, boolean InclDMMBit) const
{
    if ((tch >= 0) && (tch < PINS_PER_TPA))
	return InclDMMBit == TRUE ? MCLSSDataMode[tch] : MCLSSDataMode[tch] & 0xf;
    return 0;
}

/* ***************************************************************************** */


void EV_TpaDConfig::
ResetDCTestCache (int instance)
{
    DCTestSetupData.ResetDCTestCache (instance);
}

/* ***************************************************************************** */

void EV_TpaDConfig::
UpdateDCTestCache (int reg, int instance, int value, boolean doSS, boolean doAP)
{
    DCTestSetupData.UpdateDCTestCache (reg, instance, value, doSS, doAP);
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetDCTestCacheValue (int reg, int instance) const
{
    return DCTestSetupData.GetDCTestCacheValue (reg, instance);
}

/* ***************************************************************************** */

void EV_TpaDConfig::
DumpDCTestCache (FILE *fp, int indent) const
{
    DCTestSetupData.DumpDCTestCache (fp, indent);
}

/* ***************************************************************************** */

boolean EV_TpaDConfig::
GetDCTestSetup (int instance, ev_dctest_setup_t &setup) const
{
    return DCTestSetupData.GetDCTestSetup (instance, setup);
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ResetDCRefCache (int instance)
{
    DCRefSetupData.ResetDCRefCache (instance);
}

/* ***************************************************************************** */

void EV_TpaDConfig::
UpdateDCRefCache (int reg, int instance, int value, boolean doSS, boolean doAP)
{
    DCRefSetupData.UpdateDCRefCache (reg, instance, value, doSS, doAP);
}

/* ***************************************************************************** */

boolean EV_TpaDConfig::
GetDCRefSetup (int instance, ev_dcref_setup_t &setup) const
{
    return DCRefSetupData.GetDCRefSetup (instance, setup);
}

void EV_TpaDConfig::
SetCurrentFlowNodeId (int32 id)
{
    if (CurrentFlowNodeId != id) {
	CurrentFlowNodeId = id;
	InitEMRCache();
    }
}

/* ***************************************************************************** */
					/*** general config ***/
/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetMaxDigitalPins ()
{
    return max_digital_pins;
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetSysType ()
{
    return SysType;
}


/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetTestHeads ()
{
    return TestHeads;
}
/* ***************************************************************************** */

boolean EV_TpaDConfig::
GetPPMUFIValidFlag ()
{
    return ValidBaselineForPPMUFI;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetAllPinWrite (boolean state)
{
    AllPinWrite = state;
}

/* ***************************************************************************** */

boolean EV_TpaDConfig::
GetAllPinWrite () const
{
    return AllPinWrite;
}

/* ***************************************************************************** */

pe_type_t EV_TpaDConfig::
GetHeadType (int32 head)
{
    return (pe_type_t)THImpedance[head];
}


/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetMaxCPM ()
{
    return MaxCPM;
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetMaxDPM ()
{
    return MaxDPM;
}


/* ***************************************************************************** */

void EV_TpaDConfig::
SetDpsDelay (int32 dps, tr_float_t delay)
{
    DpsDelays[dps] = delay;
}

/* ***************************************************************************** */

tr_float_t EV_TpaDConfig::
GetDpsDelay (int32 dps)
{
    return DpsDelays[dps];
}

/* ***************************************************************************** */
					/*** PMU config ***/
/* ***************************************************************************** */

/* ***************************************************************************** */

void EV_TpaDConfig::
SetPmuDelay (int32 pmu, tr_float_t delay)
{
    PmuDelays[pmu] = delay;
}

/* ***************************************************************************** */
					/*** PPMU config ***/
/* ***************************************************************************** */

void EV_TpaDConfig::
SetPPmuHiZMode (int32 pin, bool value)
{
    if (pin >= 0 && pin < PINS_PER_TPA)
	PPmuHiZMode[pin] = value;
}

bool EV_TpaDConfig::
GetPPmuHiZMode (int32 pin) const
{
    return (pin >= 0 && pin < PINS_PER_TPA) ? PPmuHiZMode[pin] : false;
}
/* ***************************************************************************** */

double EV_TpaDConfig::
GetBasePeriod ()
{
    return BasePeriod;
}
/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetBasePeriodStepsLR ()
{
    double val = (double)BasePeriodSteps.Bit64 * HR2LR_BASEPER_MULTIPLIER;
    return int32(val + 0.5);;
}

/* ***************************************************************************** */

int EV_TpaDConfig::
GetRtdValue (int hd, int pin)
{
    return RtdValue[hd][pin];
}

/* ***************************************************************************** */
					/*** Pattern Controller config ***/
/* ***************************************************************************** */

void EV_TpaDConfig::
SetPattController (int32 instance, boolean status)
{
    PattContUsed[instance] = status;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetCachedFAFFLGS(int32 tpin, int32 value, boolean AP)
{
    if ((tpin >= 0) && (tpin < PINS_PER_TPA)) {
	if (CachedFAFFLGS == NULL) {
	    CachedFAFFLGS = new int32[PINS_PER_TPA / 4];
	    memset (CachedFAFFLGS, char(0), (PINS_PER_TPA / 4) * sizeof(int32));
	}
	int32 slot = tpin >> 2;
	int32 mask = ((value & 0x00000020) ? 0x000000FF : 0) | ((value & 0x00002000) ? 0x0000FF00 : 0) | 
			((value & 0x00200000) ? 0x00FF0000 : 0) | ((value & 0x20000000) ? 0xFF000000 : 0);
	if (AP) {
	    for (int ii = 0; ii < (PINS_PER_TPA / 4); ii++)
	    	CachedFAFFLGS[ii] = (CachedFAFFLGS[ii] & ~mask) | (value & mask);
	}
	else
	    CachedFAFFLGS[slot] = (CachedFAFFLGS[slot] & ~mask) | (value & mask);
    }
}

/* ***************************************************************************** */

int32 *EV_TpaDConfig::
GetCachedFAFFLGS() const
{
    if (CachedFAFFLGS == NULL) {
	EV_TpaDConfig *Ptr = ((EV_TpaDConfig *) this);
	Ptr -> CachedFAFFLGS = new int32[PINS_PER_TPA];
	memset (Ptr -> CachedFAFFLGS, char(0), PINS_PER_TPA * sizeof(int32));
    }
    return CachedFAFFLGS;
}

/* ***************************************************************************** */

int32 EV_TpaDConfig::
GetSite (int pin) const
{
    int32 site = 0;
    if ((CachedFAFFLGS != NULL) && (pin >= 0) && (pin < PINS_PER_TPA)) {
	site = (CachedFAFFLGS[pin/4] >> ((pin % 4) * 8)) & 0xF;
    }
    return site;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetToOldTPAT (boolean state)
{
    old_tpat_board = state;
}

/* ***************************************************************************** */

double EV_TpaDConfig::
GetMarkerLSB ()
{
    return MarkerLSB;
}

/* ***************************************************************************** */

double EV_TpaDConfig::
GetMarkerMulti ()
{
    return MarkerMulti;
}

/* ***************************************************************************** */

double EV_TpaDConfig::
GetPeriodLSB ()
{
    return PeriodLSB;
}

/* ***************************************************************************** */

double EV_TpaDConfig::
GetPeriodMulti ()
{
    return PeriodMulti;
}

/* ***************************************************************************** */


/* ***************************************************************************** */


int32 EV_TpaDConfig::
GetFCMask (int which) const
{
    return FCMask[which];
}

int32 EV_TpaDConfig::
GetCachedPEVTRM (int32 tch) const
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	return Cached_PEVTRM[tch];
    }
    return 0;
}

int32 EV_TpaDConfig::
GetCachedPERLY (int32 tch) const
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	return Cached_PERLY[tch];
    }
    return 0;
}

int32 EV_TpaDConfig::
GetCachedPEVPUP (int32 tch) const
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	return Cached_PEVPUP[tch];
    }
    return 0;
}

int32 EV_TpaDConfig::
GetCachedPEVPDN (int32 tch) const
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	return Cached_PEVPDN[tch];
    }
    return 0;
}

void EV_TpaDConfig::
InitWFCaptureClkState ()
{
    memset (WFCaptureClkState, char(0), sizeof(WFCaptureClkState));
}

void EV_TpaDConfig::
SetWFCaptureClkState (int32 tch, int state)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	WFCaptureClkState[tch] = state;
    }
}

int32 EV_TpaDConfig::
GetWFCaptureClkState (int32 tch) const
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	return WFCaptureClkState[tch];
    }
    return 0;
}

void EV_TpaDConfig::
SetAMVCO4 (int32 tch, int val)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	AMVCO4[tch] = (char) val;
    }
}

int32 EV_TpaDConfig::
GetAMVCO4 (int32 tch) const
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	return AMVCO4[tch];
    }
    return 0;
}

void EV_TpaDConfig::
SetAMVCO16 (int32 tch, int val)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	AMVCO16[tch / 16] = (char) val;
    }
}

int32 EV_TpaDConfig::
GetAMVCO16 (int32 tch) const
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	return AMVCO16[tch / 16];
    }
    return 0;
}

/* *****************************************************************************/
/* *****************************************************************************/

void EV_TpaDConfig::
ZapSystemTestChAttr ()
{
    SystemTestChAttr.Zap ();
}

// ---------------------------------------------------------------------------

void EV_TpaDConfig::
ReComputeSystemTestChAttr ()
{
   SystemTestChAttr.Zap ();
   boolean ev_AttrPECFX   = false;
   boolean ev_AttrPECHS   = false;
   boolean ev_AttrPECHV   = false;
   boolean ev_AttrPECHD   = false;
   boolean ev_AttrPECHD32 = false;
   int ii =0;
   for (int jj = 0; jj < (MAX_TESTER_PINS_LIMIT / PINS_PER_PE); jj++) {
     ii = jj*PINS_PER_PE;
     if ( (!ev_AttrPECFX) && (ev_conf.GetFXBoardChanMap(ii) == EVb_PECFX) ) {
          ev_AttrPECFX = true;
	  evTestChAttr AddTestChAttrObj (evAttr_PECFX);
	  AddSystemTestChAttr(AddTestChAttrObj);
       }
     if ( (!ev_AttrPECHS) && (ev_conf.GetFXBoardChanMap(ii) == EVb_PECHS) ) {
         ev_AttrPECHS = true;
         evTestChAttr AddTestChAttrObj (evAttr_PECHS);
	 AddSystemTestChAttr(AddTestChAttrObj);
     }
     if ( (!ev_AttrPECHV) && (ev_conf.GetFXBoardChanMap(ii) == EVb_PECFXHV) ) {
         ev_AttrPECHV = true;
         evTestChAttr AddTestChAttrObj (evAttr_PECHV);
	 AddSystemTestChAttr(AddTestChAttrObj);
     }
     if ( ev_conf.GetFXBoardChanMap(ii) == EVb_PECFX2) {
       if (ev_conf.FXSlot32ModeChanMap [jj]) {
	   if (!ev_AttrPECHD32) {
	       ev_AttrPECHD32 = true;
	       evTestChAttr AddTestChAttrObj (evAttr_MD32CH);
	       AddSystemTestChAttr(AddTestChAttrObj);
	   }
	 }
	 else {
	     if (!ev_AttrPECHD) {
	         ev_AttrPECHD = true;
		 evTestChAttr AddTestChAttrObj (evAttr_PECHD);
		 AddSystemTestChAttr(AddTestChAttrObj);
	     }
	 }
      }
   }
}


/* *****************************************************************************/

void EV_TpaDConfig::
AddSystemTestChAttr (evTestChAttr &TestChAttr)
{
    SystemTestChAttr += TestChAttr;
}

/* *****************************************************************************/

evTestChAttr EV_TpaDConfig::
GetSystemTestChAttr () const
{
    return SystemTestChAttr;
}

/* *****************************************************************************/

void EV_TpaDConfig::
SetTesterChannelAttr (int channel, evTestChAttr &TestChAttr)
{
    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
    if (TestChAttrPtr != NULL) {
	(*TestChAttrPtr) = TestChAttr;
	// Also update the system level PinAttr information
	// AddSystemTestChAttr (TestChAttr);
    }
}

/* *****************************************************************************/

void EV_TpaDConfig::
AddTesterChannelAttr (int channel, evTestChAttr &TestChAttr)
{
    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
    if (TestChAttrPtr != NULL) {
	(*TestChAttrPtr) += TestChAttr;
	// Also update the system level PinAttr information
	// AddSystemTestChAttr (TestChAttr);
    }
}

/* *****************************************************************************/

void EV_TpaDConfig::
DelTesterChannelAttr (int channel, evTestChAttr &TestChAttr)
{
    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
    if (TestChAttrPtr != NULL) {
	(*TestChAttrPtr) -= TestChAttr;
	// Note: Nothing done to the system level PinAttr information
	//       If needed, traverse though all the channels recompute system level PinAttr information.
	//       DelSystemTestChAttr (TestChAttr);
    }
}

/* *****************************************************************************/

evTestChAttr *EV_TpaDConfig::
GetTesterChannelAttr (int channel)
{
    evTestChAttr *TestChAttrPtr = NULL;
    if (channel >= 0) {
	TestChAttrPtr = TestChAttrArray[channel];
    }
    return (TestChAttrPtr);
}

/* *****************************************************************************/

void EV_TpaDConfig::
ResetResourceLookup ()
{
    Pin_PinAttrArray.Zap ();
    PinGroup_PinAttrArray.Zap ();
}

/* *****************************************************************************/

void EV_TpaDConfig::
ComputePinAttr (int pgid)
{
    if (((EV_IsPin (pgid)) || (EV_IsGroup (pgid))) && (cxt != NULL)) {
	// Clear the PinAttr information for given pgid
	ZapPinAttr (pgid);
	// Now fill-up the PinAttr for given pgid (for LoadedSites)
	ev_PackedSiteInfo loaded_sites = cxt -> GetLoadedSites ();
	ev_PackedSiteInfo saved_active_sites = cxt -> GetActiveSites ();
	bool restore_active_sites = false;
	if (loaded_sites != saved_active_sites) {
	    restore_active_sites = true;
	    cxt -> SetActiveSites (loaded_sites);
	}
	TPAChannelIterator ChanIter (pgid, TRUE);
	int channel;
	while ((channel = ChanIter.Next()) != TR_NULL_PIN) {
	    evTestChAttr *TestChAttrPtr = GetTesterChannelAttr (channel);
	    if (TestChAttrPtr != NULL) {
		AddPinAttr (pgid, *TestChAttrPtr, ChanIter.Site ());
	    }
	}
	if (restore_active_sites) {
	    cxt -> SetActiveSites (saved_active_sites);
	}
    }
}

/* *****************************************************************************/

void EV_TpaDConfig::
ZapPinAttr (int pgid)
{
    if (EV_IsPin (pgid)) {
	Pin_PinAttrArray.Zap (pgid);
    }
    else if (EV_IsGroup (pgid)) {
	PinGroup_PinAttrArray.Zap (ev_grp_array::PgidToIndex (pgid));
    }
}

/* *****************************************************************************/

void EV_TpaDConfig::
AddPinAttr (int pgid, const evTestChAttr &pin_attr, ev_SiteNumber site)
{
    if (EV_IsPin (pgid)) {
	Pin_PinAttrArray.AddPinAttr (pgid, pin_attr, site);
    }
    else if (EV_IsGroup (pgid)) {
	PinGroup_PinAttrArray.AddPinAttr (ev_grp_array::PgidToIndex (pgid), pin_attr, site);
    }
}

/* *****************************************************************************/

evTestChAttr EV_TpaDConfig::
GetPinAttr (int pgid, const ev_SiteInfo &site_info)
{
    if (EV_IsPin (pgid)) {
	return Pin_PinAttrArray.GetPinAttr (pgid, site_info);
    }
    else if (EV_IsGroup (pgid)) {
	evt_PG_UpdatePinAttr (pgid);		// To ensure pgid has its PinAttr updated
	return PinGroup_PinAttrArray.GetPinAttr (ev_grp_array::PgidToIndex (pgid), site_info);
    }
    return evTestChAttr::InvalidTestChAttr;
}

/* *****************************************************************************/

evTestChAttr EV_TpaDConfig::
GetPinAttr (int pgid, ev_SiteNumber site)
{
    if (site == ev_ActiveSites) {
	if (cxt != NULL) {
	    return GetPinAttr (pgid, cxt -> GetActiveSites ());
	}
    }
    if (EV_IsPin (pgid)) {
	return Pin_PinAttrArray.GetPinAttr (pgid, site);
    }
    else if (EV_IsGroup (pgid)) {
	evt_PG_UpdatePinAttr (pgid);		// To ensure pgid has its PinAttr updated
	return PinGroup_PinAttrArray.GetPinAttr (ev_grp_array::PgidToIndex (pgid), site);
    }
    return evTestChAttr::InvalidTestChAttr;
}

/* *****************************************************************************/

boolean EV_TpaDConfig::
HasMixedPECAttr (int pgid, const ev_SiteInfo &site_info)
{
    bool return_value = false;
    if (EV_IsPin (pgid)) {
	return_value = Pin_PinAttrArray.HasMixedPECAttr (pgid, site_info);
    }
    else if (EV_IsGroup (pgid)) {
	evt_PG_UpdatePinAttr (pgid);		// To ensure pgid has its PinAttr updated
	return_value = PinGroup_PinAttrArray.HasMixedPECAttr (ev_grp_array::PgidToIndex (pgid), site_info);
    }
    return ((return_value == true) ? TRUE : FALSE);
}

/* *****************************************************************************/

boolean EV_TpaDConfig::
HasMixedPECAttr (int pgid, ev_SiteNumber site)
{
    if (site == ev_ActiveSites) {
	if (cxt != NULL) {
	    return HasMixedPECAttr (pgid, cxt -> GetActiveSites ());
	}
    }
    bool return_value = false;
    if (EV_IsPin (pgid)) {
	return_value = Pin_PinAttrArray.HasMixedPECAttr (pgid, site);
    }
    else if (EV_IsGroup (pgid)) {
	evt_PG_UpdatePinAttr (pgid);		// To ensure pgid has its PinAttr updated
	return_value = PinGroup_PinAttrArray.HasMixedPECAttr (ev_grp_array::PgidToIndex (pgid), site);
    }
    return ((return_value == true) ? TRUE : FALSE);
}

/* *****************************************************************************/

boolean EV_TpaDConfig::
HasPinAttr (int pgid, evAttrFlags flag, const ev_SiteInfo &site_info)
{
    bool return_value = false;
    if (EV_IsPin (pgid)) {
	return_value = Pin_PinAttrArray.HasPinAttr (pgid, flag, site_info);
    }
    else if (EV_IsGroup (pgid)) {
	evt_PG_UpdatePinAttr (pgid);		// To ensure pgid has its PinAttr updated
	return_value = PinGroup_PinAttrArray.HasPinAttr (ev_grp_array::PgidToIndex (pgid), flag, site_info);
    }
    return ((return_value == true) ? TRUE : FALSE);
}

/* *****************************************************************************/

boolean EV_TpaDConfig::
HasPinAttr (int pgid, evAttrFlags flag, ev_SiteNumber site)
{
    if (site == ev_ActiveSites) {
	if (cxt != NULL) {
	    return HasPinAttr (pgid, flag, cxt -> GetActiveSites ());
	}
    }
    bool return_value = false;
    if (EV_IsPin (pgid)) {
	return_value = Pin_PinAttrArray.HasPinAttr (pgid, flag, site);
    }
    else if (EV_IsGroup (pgid)) {
	evt_PG_UpdatePinAttr (pgid);		// To ensure pgid has its PinAttr updated
	return_value = PinGroup_PinAttrArray.HasPinAttr (ev_grp_array::PgidToIndex (pgid), flag, site);
    }
    return ((return_value == true) ? TRUE : FALSE);
}

/* *****************************************************************************/
/* *****************************************************************************/


/* ***************************************************************************** */

int EV_TpaDConfig::
GetConfigFlags () const
{
    return ConfigFlags;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetConfigFlags (int flags)
{
    ConfigFlags = flags;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
SetConfigFlagBit (int bit)
{
    ConfigFlags |= bit;
}

/* ***************************************************************************** */

void EV_TpaDConfig::
ResetConfigFlagBit (int bit)
{
    ConfigFlags &= ~bit;
}


/* ***************************************************************************** */
/* ******************* class DCTestSetupDatabase ******************************* */
/* ***************************************************************************** */

DCTestSetupDatabase::
DCTestSetupDatabase ()
{
    ev_dctest_converter bad_value;
    bad_value.floating_value = TR_NO_FLOAT;
    no_float_in_int = bad_value.integer_value;

    ResetDCTestCache (-1);
}

/* ***************************************************************************** */

DCTestSetupDatabase::
~DCTestSetupDatabase ()
{
}

/* ***************************************************************************** */

void DCTestSetupDatabase::
ResetDCTestCache (int instance)
{
    if (instance == -1) {	// Clear the entier cache
	for (int ii = 0; ii < PINS_PER_TPA; ii++) {
	    PPMU_Setup[ii].force_value   = no_float_in_int;
	    PPMU_Setup[ii].force_range   = no_float_in_int;
	    PPMU_Setup[ii].measure_range = no_float_in_int;
	    PPMU_Setup[ii].low_clamp     = no_float_in_int;
	    PPMU_Setup[ii].high_clamp    = no_float_in_int;
	    PPMU_Setup[ii].low_limit     = no_float_in_int;
	    PPMU_Setup[ii].high_limit    = no_float_in_int;
	    PPMU_Setup[ii].force_unit    = EVr_INVALID_UNIT;
	    PPMU_Setup[ii].measure_unit  = EVr_INVALID_UNIT;
	}
	for (int ap = 0; ap < EVr_NUM_AP; ap++) {
	    AP_Setup[ap].force_value   = no_float_in_int;
	    AP_Setup[ap].force_range   = no_float_in_int;
	    AP_Setup[ap].measure_range = no_float_in_int;
	    AP_Setup[ap].low_clamp     = no_float_in_int;
	    AP_Setup[ap].high_clamp    = no_float_in_int;
	    AP_Setup[ap].low_limit     = no_float_in_int;
	    AP_Setup[ap].high_limit    = no_float_in_int;
	    AP_Setup[ap].force_unit    = EVr_INVALID_UNIT;
	    AP_Setup[ap].measure_unit  = EVr_INVALID_UNIT;
	}
	for (int ovi = 0; ovi < EVr_NUM_OVI; ovi++) {
	    OVI_Setup[ovi].force_value   = no_float_in_int;
	    OVI_Setup[ovi].force_range   = no_float_in_int;
	    OVI_Setup[ovi].measure_range = no_float_in_int;
	    OVI_Setup[ovi].low_clamp     = no_float_in_int;
	    OVI_Setup[ovi].high_clamp    = no_float_in_int;
	    OVI_Setup[ovi].low_limit     = no_float_in_int;
	    OVI_Setup[ovi].high_limit    = no_float_in_int;
	    OVI_Setup[ovi].force_unit    = EVr_INVALID_UNIT;
	    OVI_Setup[ovi].measure_unit  = EVr_INVALID_UNIT;
	}
	for (int vi16 = 0; vi16 < EVr_NUM_VI16; vi16++) {
	    VI16_Setup[vi16].force_value   = no_float_in_int;
	    VI16_Setup[vi16].force_range   = no_float_in_int;
	    VI16_Setup[vi16].measure_range = no_float_in_int;
	    VI16_Setup[vi16].low_clamp     = no_float_in_int;
	    VI16_Setup[vi16].high_clamp    = no_float_in_int;
	    VI16_Setup[vi16].low_limit     = no_float_in_int;
	    VI16_Setup[vi16].high_limit    = no_float_in_int;
	    VI16_Setup[vi16].force_unit    = EVr_INVALID_UNIT;
	    VI16_Setup[vi16].measure_unit  = EVr_INVALID_UNIT;
	}
	for (int vi16b = 0; vi16b < EVr_NUM_VI16B; vi16b++) {
	    VI16_Setup[vi16b].force_value   = no_float_in_int;
	    VI16_Setup[vi16b].force_range   = no_float_in_int;
	    VI16_Setup[vi16b].measure_range = no_float_in_int;
	    VI16_Setup[vi16b].low_clamp     = no_float_in_int;
	    VI16_Setup[vi16b].high_clamp    = no_float_in_int;
	    VI16_Setup[vi16b].low_limit     = no_float_in_int;
	    VI16_Setup[vi16b].high_limit    = no_float_in_int;
	    VI16_Setup[vi16b].force_unit    = EVr_INVALID_UNIT;
	    VI16_Setup[vi16b].measure_unit  = EVr_INVALID_UNIT;
	}
	for (int hcovi = 0; hcovi < EVr_NUM_HCOVI; hcovi++) {
	    HCOVI_Setup[hcovi].force_value   = no_float_in_int;
	    HCOVI_Setup[hcovi].force_range   = no_float_in_int;
	    HCOVI_Setup[hcovi].measure_range = no_float_in_int;
	    HCOVI_Setup[hcovi].low_clamp     = no_float_in_int;
	    HCOVI_Setup[hcovi].high_clamp    = no_float_in_int;
	    HCOVI_Setup[hcovi].low_limit     = no_float_in_int;
	    HCOVI_Setup[hcovi].high_limit    = no_float_in_int;
	    HCOVI_Setup[hcovi].force_unit    = EVr_INVALID_UNIT;
	    HCOVI_Setup[hcovi].measure_unit  = EVr_INVALID_UNIT;
	}

	for (int ss = 0; ss < EVr_NUM_EXT_SS_CLK; ss++) {
	    ExtSSPin_Setup[ss].force_value   = no_float_in_int;
	    ExtSSPin_Setup[ss].force_range   = no_float_in_int;
	    ExtSSPin_Setup[ss].measure_range = no_float_in_int;
	    ExtSSPin_Setup[ss].low_clamp     = no_float_in_int;
	    ExtSSPin_Setup[ss].high_clamp    = no_float_in_int;
	    ExtSSPin_Setup[ss].low_limit     = no_float_in_int;
	    ExtSSPin_Setup[ss].high_limit    = no_float_in_int;
	    ExtSSPin_Setup[ss].force_unit    = EVr_INVALID_UNIT;
	    ExtSSPin_Setup[ss].measure_unit  = EVr_INVALID_UNIT;
	}
    }
    else {
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].force_value   = no_float_in_int;
	    PPMU_Setup[instance].force_range   = no_float_in_int;
	    PPMU_Setup[instance].measure_range = no_float_in_int;
	    PPMU_Setup[instance].low_clamp     = no_float_in_int;
	    PPMU_Setup[instance].high_clamp    = no_float_in_int;
	    PPMU_Setup[instance].low_limit     = no_float_in_int;
	    PPMU_Setup[instance].high_limit    = no_float_in_int;
	    PPMU_Setup[instance].force_unit    = EVr_INVALID_UNIT;
	    PPMU_Setup[instance].measure_unit  = EVr_INVALID_UNIT;
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].force_value   = no_float_in_int;
	    AP_Setup[ap_instance].force_range   = no_float_in_int;
	    AP_Setup[ap_instance].measure_range = no_float_in_int;
	    AP_Setup[ap_instance].low_clamp     = no_float_in_int;
	    AP_Setup[ap_instance].high_clamp    = no_float_in_int;
	    AP_Setup[ap_instance].low_limit     = no_float_in_int;
	    AP_Setup[ap_instance].high_limit    = no_float_in_int;
	    AP_Setup[ap_instance].force_unit    = EVr_INVALID_UNIT;
	    AP_Setup[ap_instance].measure_unit  = EVr_INVALID_UNIT;
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].force_value   = no_float_in_int;
	    OVI_Setup[ovi_instance].force_range   = no_float_in_int;
	    OVI_Setup[ovi_instance].measure_range = no_float_in_int;
	    OVI_Setup[ovi_instance].low_clamp     = no_float_in_int;
	    OVI_Setup[ovi_instance].high_clamp    = no_float_in_int;
	    OVI_Setup[ovi_instance].low_limit     = no_float_in_int;
	    OVI_Setup[ovi_instance].high_limit    = no_float_in_int;
	    OVI_Setup[ovi_instance].force_unit    = EVr_INVALID_UNIT;
	    OVI_Setup[ovi_instance].measure_unit  = EVr_INVALID_UNIT;
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].force_value   = no_float_in_int;
	    VI16_Setup[vi16_instance].force_range   = no_float_in_int;
	    VI16_Setup[vi16_instance].measure_range = no_float_in_int;
	    VI16_Setup[vi16_instance].low_clamp     = no_float_in_int;
	    VI16_Setup[vi16_instance].high_clamp    = no_float_in_int;
	    VI16_Setup[vi16_instance].low_limit     = no_float_in_int;
	    VI16_Setup[vi16_instance].high_limit    = no_float_in_int;
	    VI16_Setup[vi16_instance].force_unit    = EVr_INVALID_UNIT;
	    VI16_Setup[vi16_instance].measure_unit  = EVr_INVALID_UNIT;
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].force_value   = no_float_in_int;
	    VI16B_Setup[vi16b_instance].force_range   = no_float_in_int;
	    VI16B_Setup[vi16b_instance].measure_range = no_float_in_int;
	    VI16B_Setup[vi16b_instance].low_clamp     = no_float_in_int;
	    VI16B_Setup[vi16b_instance].high_clamp    = no_float_in_int;
	    VI16B_Setup[vi16b_instance].low_limit     = no_float_in_int;
	    VI16B_Setup[vi16b_instance].high_limit    = no_float_in_int;
	    VI16B_Setup[vi16b_instance].force_unit    = EVr_INVALID_UNIT;
	    VI16B_Setup[vi16b_instance].measure_unit  = EVr_INVALID_UNIT;
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].force_value   = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].force_range   = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].measure_range = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].low_clamp     = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].high_clamp    = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].low_limit     = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].high_limit    = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].force_unit    = EVr_INVALID_UNIT;
	    HCOVI_Setup[hcovi_instance].measure_unit  = EVr_INVALID_UNIT;
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    ExtSSPin_Setup[ext_ss_clk_instance].force_value   = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].force_range   = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_range = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].low_clamp     = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].high_clamp    = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].low_limit     = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].high_limit    = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].force_unit    = EVr_INVALID_UNIT;
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_unit  = EVr_INVALID_UNIT;
	}
    }
}

/* ***************************************************************************** */

void DCTestSetupDatabase::
UpdateDCTestCache (int reg, int instance, int value, boolean doSS, boolean /* doAP - not implemeted */)
{
    switch (reg) {
    case SWCLRCACHE:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].force_value   = no_float_in_int;
	    PPMU_Setup[instance].force_range   = no_float_in_int;
	    PPMU_Setup[instance].measure_range = no_float_in_int;
	    PPMU_Setup[instance].low_clamp     = no_float_in_int;
	    PPMU_Setup[instance].high_clamp    = no_float_in_int;
	    PPMU_Setup[instance].low_limit     = no_float_in_int;
	    PPMU_Setup[instance].high_limit    = no_float_in_int;
	    PPMU_Setup[instance].force_unit    = EVr_INVALID_UNIT;
	    PPMU_Setup[instance].measure_unit  = EVr_INVALID_UNIT;

	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_value,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_range,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].measure_range, no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].low_clamp,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].high_clamp,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].low_limit,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].high_limit,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_unit,    EVr_INVALID_UNIT);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].measure_unit,  EVr_INVALID_UNIT);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].force_value   = no_float_in_int;
	    AP_Setup[ap_instance].force_range   = no_float_in_int;
	    AP_Setup[ap_instance].measure_range = no_float_in_int;
	    AP_Setup[ap_instance].low_clamp     = no_float_in_int;
	    AP_Setup[ap_instance].high_clamp    = no_float_in_int;
	    AP_Setup[ap_instance].low_limit     = no_float_in_int;
	    AP_Setup[ap_instance].high_limit    = no_float_in_int;
	    AP_Setup[ap_instance].force_unit    = EVr_INVALID_UNIT;
	    AP_Setup[ap_instance].measure_unit  = EVr_INVALID_UNIT;

	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_value,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_range,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].measure_range, no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].low_clamp,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].high_clamp,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].low_limit,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].high_limit,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_unit,    EVr_INVALID_UNIT);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].measure_unit,  EVr_INVALID_UNIT);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].force_value   = no_float_in_int;
	    OVI_Setup[ovi_instance].force_range   = no_float_in_int;
	    OVI_Setup[ovi_instance].measure_range = no_float_in_int;
	    OVI_Setup[ovi_instance].low_clamp     = no_float_in_int;
	    OVI_Setup[ovi_instance].high_clamp    = no_float_in_int;
	    OVI_Setup[ovi_instance].low_limit     = no_float_in_int;
	    OVI_Setup[ovi_instance].high_limit    = no_float_in_int;
	    OVI_Setup[ovi_instance].force_unit    = EVr_INVALID_UNIT;
	    OVI_Setup[ovi_instance].measure_unit  = EVr_INVALID_UNIT;

	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_value,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_range,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].measure_range, no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].low_clamp,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].high_clamp,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].low_limit,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].high_limit,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_unit,    EVr_INVALID_UNIT);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].measure_unit,  EVr_INVALID_UNIT);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].force_value   = no_float_in_int;
	    VI16_Setup[vi16_instance].force_range   = no_float_in_int;
	    VI16_Setup[vi16_instance].measure_range = no_float_in_int;
	    VI16_Setup[vi16_instance].low_clamp     = no_float_in_int;
	    VI16_Setup[vi16_instance].high_clamp    = no_float_in_int;
	    VI16_Setup[vi16_instance].low_limit     = no_float_in_int;
	    VI16_Setup[vi16_instance].high_limit    = no_float_in_int;
	    VI16_Setup[vi16_instance].force_unit    = EVr_INVALID_UNIT;
	    VI16_Setup[vi16_instance].measure_unit  = EVr_INVALID_UNIT;

	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_value,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_range,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].measure_range, no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].low_clamp,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].high_clamp,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].low_limit,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].high_limit,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_unit,    EVr_INVALID_UNIT);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].measure_unit,  EVr_INVALID_UNIT);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].force_value   = no_float_in_int;
	    VI16B_Setup[vi16b_instance].force_range   = no_float_in_int;
	    VI16B_Setup[vi16b_instance].measure_range = no_float_in_int;
	    VI16B_Setup[vi16b_instance].low_clamp     = no_float_in_int;
	    VI16B_Setup[vi16b_instance].high_clamp    = no_float_in_int;
	    VI16B_Setup[vi16b_instance].low_limit     = no_float_in_int;
	    VI16B_Setup[vi16b_instance].high_limit    = no_float_in_int;
	    VI16B_Setup[vi16b_instance].force_unit    = EVr_INVALID_UNIT;
	    VI16B_Setup[vi16b_instance].measure_unit  = EVr_INVALID_UNIT;

	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_value,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_range,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].measure_range, no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].low_clamp,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].high_clamp,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].low_limit,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].high_limit,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_unit,    EVr_INVALID_UNIT);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].measure_unit,  EVr_INVALID_UNIT);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].force_value   = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].force_range   = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].measure_range = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].low_clamp     = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].high_clamp    = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].low_limit     = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].high_limit    = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].force_unit    = EVr_INVALID_UNIT;
	    HCOVI_Setup[hcovi_instance].measure_unit  = EVr_INVALID_UNIT;

	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_value,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_range,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].measure_range, no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].low_clamp,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].high_clamp,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].low_limit,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].high_limit,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_unit,    EVr_INVALID_UNIT);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].measure_unit,  EVr_INVALID_UNIT);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    ExtSSPin_Setup[ext_ss_clk_instance].force_value   = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].force_range   = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_range = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].low_clamp     = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].high_clamp    = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].low_limit     = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].high_limit    = no_float_in_int;
	    ExtSSPin_Setup[ext_ss_clk_instance].force_unit    = EVr_INVALID_UNIT;
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_unit  = EVr_INVALID_UNIT;

	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_value,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_range,   no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].measure_range, no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].low_clamp,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].high_clamp,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].low_limit,     no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].high_limit,    no_float_in_int);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_unit,    EVr_INVALID_UNIT);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].measure_unit,  EVr_INVALID_UNIT);
	    }
	}
	break;
    case SWFORCEVALI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].force_value = value;
	    PPMU_Setup[instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].force_value = value;
	    AP_Setup[ap_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].force_value = value;
	    OVI_Setup[ovi_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].force_value = value;
	    VI16_Setup[vi16_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].force_value = value;
	    VI16B_Setup[vi16b_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].force_value = value;
	    HCOVI_Setup[hcovi_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    ExtSSPin_Setup[ext_ss_clk_instance].force_value = value;
	    ExtSSPin_Setup[ext_ss_clk_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	break;
    case SWFORCEVALV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].force_value = value;
	    PPMU_Setup[instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].force_value = value;
	    AP_Setup[ap_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].force_value = value;
	    OVI_Setup[ovi_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].force_value = value;
	    VI16_Setup[vi16_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].force_value = value;
	    VI16B_Setup[vi16b_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].force_value = value;
	    HCOVI_Setup[hcovi_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    ExtSSPin_Setup[ext_ss_clk_instance].force_value = value;
	    ExtSSPin_Setup[ext_ss_clk_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_value, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	break;
    case SWFORCERNGI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    PPMU_Setup[instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_range, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    AP_Setup[ap_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_range, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[ovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_range, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16_Setup[vi16_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_range, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16B_Setup[vi16b_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_range, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    HCOVI_Setup[hcovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_range, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_range, value);
	    }
	}
	break;
    case SWFORCERNGV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    PPMU_Setup[instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_range, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    AP_Setup[ap_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_range, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[ovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_range, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[vi16_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[vi16_instance].force_range, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[vi16b_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[vi16b_instance].force_range, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[hcovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[hcovi_instance].force_range, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].force_range, value);
	    }
	}
	break;
    case SWMEASRNGI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].measure_range = value;
	    PPMU_Setup[instance].measure_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].measure_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].measure_range = value;
	    AP_Setup[ap_instance].measure_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].measure_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].measure_range = value;
	    OVI_Setup[ovi_instance].measure_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].measure_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].measure_range = value;
	    VI16_Setup[vi16_instance].measure_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].measure_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].measure_range = value;
	    VI16B_Setup[vi16b_instance].measure_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].measure_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].measure_range = value;
	    HCOVI_Setup[hcovi_instance].measure_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].measure_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_range = value;
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].measure_unit,  EVr_CURRENT_UNIT);
	    }
	}
	break;
    case SWMEASRNGV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].measure_range = value;
	    PPMU_Setup[instance].measure_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].measure_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].measure_range = value;
	    AP_Setup[ap_instance].measure_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].measure_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].measure_range = value;
	    OVI_Setup[ovi_instance].measure_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].measure_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].measure_range = value;
	    VI16_Setup[vi16_instance].measure_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].measure_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].measure_range = value;
	    VI16B_Setup[vi16b_instance].measure_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].measure_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].measure_range = value;
	    HCOVI_Setup[hcovi_instance].measure_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].measure_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_range = value;
	    ExtSSPin_Setup[ext_ss_clk_instance].measure_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].measure_range, value);
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].measure_unit,  EVr_VOLTAGE_UNIT);
	    }
	}
	break;
    case SWLOCLAMPI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    PPMU_Setup[instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].low_clamp, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    AP_Setup[ap_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].low_clamp, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ap_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ap_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    OVI_Setup[ap_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ap_instance].low_clamp, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16_Setup[vi16_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].low_clamp, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16B_Setup[vi16b_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].low_clamp, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    HCOVI_Setup[hcovi_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].low_clamp, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].low_clamp, value);
	    }
	}
	break;
    case SWLOCLAMPV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    PPMU_Setup[instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].low_clamp, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    AP_Setup[ap_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].low_clamp, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    OVI_Setup[ovi_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].low_clamp, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16_Setup[vi16_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].low_clamp, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16B_Setup[vi16b_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].low_clamp, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    HCOVI_Setup[hcovi_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].low_clamp, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].low_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].low_clamp, value);
	    }
	}
	break;
    case SWHICLAMPI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    PPMU_Setup[instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].high_clamp, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    AP_Setup[ap_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].high_clamp, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[ovi_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].high_clamp, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16_Setup[vi16_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].high_clamp, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16B_Setup[vi16b_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].high_clamp, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    HCOVI_Setup[hcovi_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].high_clamp, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].high_clamp, value);
	    }
	}
	break;
    case SWHICLAMPV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    PPMU_Setup[instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].high_clamp, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    AP_Setup[ap_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].high_clamp, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    OVI_Setup[ovi_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].high_clamp, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16_Setup[vi16_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].high_clamp, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16B_Setup[vi16b_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].high_clamp, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    HCOVI_Setup[hcovi_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].high_clamp, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].high_clamp = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].high_clamp, value);
	    }
	}
	break;
    case SWLOLIMITI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    PPMU_Setup[instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].low_limit, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    AP_Setup[ap_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].low_limit, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    OVI_Setup[ovi_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].low_limit, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16_Setup[vi16_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].low_limit, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16B_Setup[vi16b_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].low_limit, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    HCOVI_Setup[hcovi_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].low_limit, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].low_limit, value);
	    }
	}
	break;
    case SWLOLIMITV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    PPMU_Setup[instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].low_limit, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    AP_Setup[ap_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].low_limit, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    OVI_Setup[ovi_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].low_limit, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16_Setup[vi16_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].low_limit, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16B_Setup[vi16b_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].low_limit, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    HCOVI_Setup[hcovi_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].low_limit, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].low_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].low_limit, value);
	    }
	}
	break;
    case SWHILIMITI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    PPMU_Setup[instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].high_limit, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    AP_Setup[ap_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].high_limit, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    OVI_Setup[ovi_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].high_limit, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16_Setup[vi16_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].high_limit, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16B_Setup[vi16b_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].high_limit, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    HCOVI_Setup[hcovi_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].high_limit, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].high_limit, value);
	    }
	}
	break;
    case SWHILIMITV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    PPMU_Setup[instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].high_limit, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    AP_Setup[ap_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].high_limit, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    OVI_Setup[ovi_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].high_limit, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16_Setup[vi16_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].high_limit, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    VI16B_Setup[vi16b_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].high_limit, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    HCOVI_Setup[hcovi_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].high_limit, value);
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the LowClamp
	    }
	    ExtSSPin_Setup[ext_ss_clk_instance].high_limit = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &ExtSSPin_Setup[ext_ss_clk_instance].high_limit, value);
	    }
	}
	break;
    default:	// Unknown register
	break;
    }
}

/* ***************************************************************************** */

int32 DCTestSetupDatabase::
GetDCTestCacheValue (int reg, int instance) const
{
    int32 return_value = no_float_in_int;

    switch (reg) {
    case SWCLRCACHE:
	return_value = 0;
	break;
    case SWFORCEVALI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = PPMU_Setup[instance].force_value;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = AP_Setup[ap_instance].force_value;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = OVI_Setup[ovi_instance].force_value;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = VI16_Setup[vi16_instance].force_value;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].force_value;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].force_value;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].force_value;
	    }
	}
	break;
    case SWFORCEVALV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = PPMU_Setup[instance].force_value;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = AP_Setup[ap_instance].force_value;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = OVI_Setup[ovi_instance].force_value;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16_Setup[vi16_instance].force_value;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].force_value;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].force_value;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].force_value;
	    }
	}
	break;
    case SWFORCERNGI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = PPMU_Setup[instance].force_range;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = AP_Setup[ap_instance].force_range;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = OVI_Setup[ovi_instance].force_range;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = VI16_Setup[vi16_instance].force_range;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].force_range;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].force_range;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].force_unit == EVr_CURRENT_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].force_range;
	    }
	}
	break;
    case SWFORCERNGV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = PPMU_Setup[instance].force_range;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = AP_Setup[ap_instance].force_range;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = OVI_Setup[ovi_instance].force_range;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16_Setup[vi16_instance].force_range;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].force_range;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].force_range;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].force_unit == EVr_VOLTAGE_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].force_range;
	    }
	}
	break;
    case SWMEASRNGI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = PPMU_Setup[instance].measure_range;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = AP_Setup[ap_instance].measure_range;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = OVI_Setup[ovi_instance].measure_range;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16_Setup[vi16_instance].measure_range;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].measure_range;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].measure_range;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].measure_range;
	    }
	}
	break;
    case SWMEASRNGV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = PPMU_Setup[instance].measure_range;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = AP_Setup[ap_instance].measure_range;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = OVI_Setup[ovi_instance].measure_range;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16_Setup[vi16_instance].measure_range;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].measure_range;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].measure_range;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].measure_range;
	    }
	}
	break;
    case SWLOCLAMPI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = PPMU_Setup[instance].low_clamp;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = AP_Setup[ap_instance].low_clamp;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = OVI_Setup[ovi_instance].low_clamp;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16_Setup[vi16_instance].low_clamp;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].low_clamp;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].low_clamp;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].low_clamp;
	    }
	}
	break;
    case SWLOCLAMPV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = PPMU_Setup[instance].low_clamp;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = AP_Setup[ap_instance].low_clamp;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = OVI_Setup[ovi_instance].low_clamp;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16_Setup[vi16_instance].low_clamp;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].low_clamp;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].low_clamp;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].low_clamp;
	    }
	}
	break;
    case SWHICLAMPI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = PPMU_Setup[instance].high_clamp;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = AP_Setup[ap_instance].high_clamp;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = OVI_Setup[ovi_instance].high_clamp;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16_Setup[vi16_instance].high_clamp;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].high_clamp;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].high_clamp;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].high_clamp;
	    }
	}
	break;
    case SWHICLAMPV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = PPMU_Setup[instance].high_clamp;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = AP_Setup[ap_instance].high_clamp;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = OVI_Setup[ovi_instance].high_clamp;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16_Setup[vi16_instance].high_clamp;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].high_clamp;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].high_clamp;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].high_clamp;
	    }
	}
	break;
    case SWLOLIMITI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = PPMU_Setup[instance].low_limit;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = AP_Setup[ap_instance].low_limit;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = OVI_Setup[ovi_instance].low_limit;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16_Setup[vi16_instance].low_limit;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].low_limit;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].low_limit;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].low_limit;
	    }
	}
	break;
    case SWLOLIMITV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = PPMU_Setup[instance].low_limit;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = AP_Setup[ap_instance].low_limit;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = OVI_Setup[ovi_instance].low_limit;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16_Setup[vi16_instance].low_limit;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].low_limit;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].low_limit;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].low_limit;
	    }
	}
	break;
    case SWHILIMITI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = PPMU_Setup[instance].high_limit;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = AP_Setup[ap_instance].high_limit;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = OVI_Setup[ovi_instance].high_limit;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16_Setup[vi16_instance].high_limit;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].high_limit;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].high_limit;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_CURRENT_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].high_limit;
	    }
	}
	break;
    case SWHILIMITV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = PPMU_Setup[instance].high_limit;
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = AP_Setup[ap_instance].high_limit;
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = OVI_Setup[ovi_instance].high_limit;
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16_Setup[vi16_instance].high_limit;
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = VI16B_Setup[vi16b_instance].high_limit;
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = HCOVI_Setup[hcovi_instance].high_limit;
	    }
	}
	else if (EVr_EXT_SS_CLK_VALID (instance)) {
	    int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	    if (ExtSSPin_Setup[ext_ss_clk_instance].measure_unit == EVr_VOLTAGE_UNIT) {
		return_value = ExtSSPin_Setup[ext_ss_clk_instance].high_limit;
	    }
	}
	break;
    default:	// Unknown register
	break;
    }
    return (return_value);
}

/* ***************************************************************************** */

void DCTestSetupDatabase::
DumpDCTestCache (FILE *fp, int indent) const
{
    if (fp == NULL) fp = stdout;
    fprintf (fp, "%sStart of DCTestSetupDatabase dump:\n", ev_Indent (indent));
    fprintf (fp, "%s  TCh  Unit  ForceValue     ForceRange     Unit  MeasureRange   LowClamp       HighClamp      LowLimit       HighLimit    \n",  ev_Indent (indent + 1));
    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    for (int instance = 0; instance < PINS_PER_TPA; instance++) {
	ev_dctest_setup_t setup;
	if (GetDCTestSetup (instance, setup) == TRUE) {
	    fprintf (fp, "%s%5d  %4c  %+10e  %+10e  %4c  %+10e  %+10e  %+10e  %+10e  %+10e\n",  ev_Indent (indent + 1),
		     instance,
		     ((setup.force_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.force_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.force_value, setup.force_range,
		     ((setup.measure_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.measure_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.measure_range, setup.low_clamp, setup.high_clamp, setup.low_limit, setup.high_limit);
	}
    }
    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    for (int ap = 0; ap < EVr_NUM_AP; ap++) {
	ev_dctest_setup_t setup;
	if (GetDCTestSetup (ev_FIRST_AP + ap, setup) == TRUE) {
	    fprintf (fp, "%s%5d  %4c  %+10e  %+10e  %4c  %+10e  %+10e  %+10e  %+10e  %+10e\n",  ev_Indent (indent + 1),
		     ev_FIRST_AP + ap,
		     ((setup.force_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.force_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.force_value, setup.force_range,
		     ((setup.measure_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.measure_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.measure_range, setup.low_clamp, setup.high_clamp, setup.low_limit, setup.high_limit);
	}
    }
    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    for (int ovi = 0; ovi < EVr_NUM_OVI; ovi++) {
	ev_dctest_setup_t setup;
	if (GetDCTestSetup (OVI1 + ovi, setup) == TRUE) {
	    fprintf (fp, "%s%5d  %4c  %+10e  %+10e  %4c  %+10e  %+10e  %+10e  %+10e  %+10e\n",  ev_Indent (indent + 1),
		     OVI1 + ovi,
		     ((setup.force_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.force_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.force_value, setup.force_range,
		     ((setup.measure_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.measure_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.measure_range, setup.low_clamp, setup.high_clamp, setup.low_limit, setup.high_limit);
	}
    }
    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    for (int vi16 = 0; vi16 < EVr_NUM_VI16; vi16++) {
	ev_dctest_setup_t setup;
	if (GetDCTestSetup (VI16_1 + vi16, setup) == TRUE) {
	    fprintf (fp, "%s%5d  %4c  %+10e  %+10e  %4c  %+10e  %+10e  %+10e  %+10e  %+10e\n",  ev_Indent (indent + 1),
		     VI16_1 + vi16,
		     ((setup.force_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.force_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.force_value, setup.force_range,
		     ((setup.measure_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.measure_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.measure_range, setup.low_clamp, setup.high_clamp, setup.low_limit, setup.high_limit);
	}
    }
    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    for (int vi16b = 0; vi16b < EVr_NUM_VI16B; vi16b++) {
	ev_dctest_setup_t setup;
	if (GetDCTestSetup (VI16B1 + vi16b, setup) == TRUE) {
	    fprintf (fp, "%s%5d  %4c  %+10e  %+10e  %4c  %+10e  %+10e  %+10e  %+10e  %+10e\n",  ev_Indent (indent + 1),
		     VI16B1 + vi16b,
		     ((setup.force_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.force_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.force_value, setup.force_range,
		     ((setup.measure_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.measure_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.measure_range, setup.low_clamp, setup.high_clamp, setup.low_limit, setup.high_limit);
	}
    }
    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    for (int hcovi = 0; hcovi < EVr_NUM_HCOVI; hcovi++) {
	ev_dctest_setup_t setup;
	if (GetDCTestSetup (HCOVI1 + hcovi, setup) == TRUE) {
	    fprintf (fp, "%s%5d  %4c  %+10e  %+10e  %4c  %+10e  %+10e  %+10e  %+10e  %+10e\n",  ev_Indent (indent + 1),
		     HCOVI1 + hcovi,
		     ((setup.force_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.force_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.force_value, setup.force_range,
		     ((setup.measure_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.measure_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.measure_range, setup.low_clamp, setup.high_clamp, setup.low_limit, setup.high_limit);
	}
    }

    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    for (int ss = 0; ss < EVr_NUM_EXT_SS_CLK; ss++) {
	ev_dctest_setup_t setup;
	if (GetDCTestSetup (ev_FIRST_EXT_SS_CLOCK + ss, setup) == TRUE) {
	    fprintf (fp, "%s%5d  %4c  %+10e  %+10e  %4c  %+10e  %+10e  %+10e  %+10e  %+10e\n",  ev_Indent (indent + 1),
		     ev_FIRST_EXT_SS_CLOCK + ss,
		     ((setup.force_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.force_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.force_value, setup.force_range,
		     ((setup.measure_unit == EVr_CURRENT_UNIT) ? 'A' : ((setup.measure_unit == EVr_VOLTAGE_UNIT) ? 'V' : '?')),
		     setup.measure_range, setup.low_clamp, setup.high_clamp, setup.low_limit, setup.high_limit);
	}
    }
    fprintf (fp, "%s-----  ----  -------------  -------------  ----  -------------  -------------  -------------  -------------  -------------\n",  ev_Indent (indent + 1));
    fprintf (fp, "%sEnd   of DCTestSetupDatabase dump.\n", ev_Indent (indent));
}

/* ***************************************************************************** */

boolean DCTestSetupDatabase::
GetDCTestSetup (int instance, ev_dctest_setup_t &setup) const
{
    boolean status = FALSE;
    if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	ev_dctest_converter converter;
	setup.force_unit   = PPMU_Setup[instance].force_unit;
	setup.measure_unit = PPMU_Setup[instance].measure_unit;
	converter.integer_value = PPMU_Setup[instance].force_value;
	setup.force_value = converter.floating_value;
	converter.integer_value = PPMU_Setup[instance].force_range;
	setup.force_range = converter.floating_value;
	converter.integer_value = PPMU_Setup[instance].measure_range;
	setup.measure_range = converter.floating_value;
	converter.integer_value = PPMU_Setup[instance].low_clamp;
	setup.low_clamp = converter.floating_value;
	converter.integer_value = PPMU_Setup[instance].high_clamp;
	setup.high_clamp = converter.floating_value;
	converter.integer_value = PPMU_Setup[instance].low_limit;
	setup.low_limit = converter.floating_value;
	converter.integer_value = PPMU_Setup[instance].high_limit;
	setup.high_limit = converter.floating_value;
    }
    else if (EVr_AP_VALID (instance)) {
	int ap_instance = EVr_AP_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = AP_Setup[ap_instance].force_unit;
	setup.measure_unit = AP_Setup[ap_instance].measure_unit;
	converter.integer_value = AP_Setup[ap_instance].force_value;
	setup.force_value = converter.floating_value;
	converter.integer_value = AP_Setup[ap_instance].force_range;
	setup.force_range = converter.floating_value;
	converter.integer_value = AP_Setup[ap_instance].measure_range;
	setup.measure_range = converter.floating_value;
	converter.integer_value = AP_Setup[ap_instance].low_clamp;
	setup.low_clamp = converter.floating_value;
	converter.integer_value = AP_Setup[ap_instance].high_clamp;
	setup.high_clamp = converter.floating_value;
	converter.integer_value = AP_Setup[ap_instance].low_limit;
	setup.low_limit = converter.floating_value;
	converter.integer_value = AP_Setup[ap_instance].high_limit;
	setup.high_limit = converter.floating_value;
    }
    else if (EVr_OVI_VALID (instance)) {
	int ovi_instance = EVr_OVI_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = OVI_Setup[ovi_instance].force_unit;
	setup.measure_unit = OVI_Setup[ovi_instance].measure_unit;
	converter.integer_value = OVI_Setup[ovi_instance].force_value;
	setup.force_value = converter.floating_value;
	converter.integer_value = OVI_Setup[ovi_instance].force_range;
	setup.force_range = converter.floating_value;
	converter.integer_value = OVI_Setup[ovi_instance].measure_range;
	setup.measure_range = converter.floating_value;
	converter.integer_value = OVI_Setup[ovi_instance].low_clamp;
	setup.low_clamp = converter.floating_value;
	converter.integer_value = OVI_Setup[ovi_instance].high_clamp;
	setup.high_clamp = converter.floating_value;
	converter.integer_value = OVI_Setup[ovi_instance].low_limit;
	setup.low_limit = converter.floating_value;
	converter.integer_value = OVI_Setup[ovi_instance].high_limit;
	setup.high_limit = converter.floating_value;
    }
    else if (EVr_VI16_VALID (instance)) {
	int vi16_instance = EVr_VI16_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = VI16_Setup[vi16_instance].force_unit;
	setup.measure_unit = VI16_Setup[vi16_instance].measure_unit;
	converter.integer_value = VI16_Setup[vi16_instance].force_value;
	setup.force_value = converter.floating_value;
	converter.integer_value = VI16_Setup[vi16_instance].force_range;
	setup.force_range = converter.floating_value;
	converter.integer_value = VI16_Setup[vi16_instance].measure_range;
	setup.measure_range = converter.floating_value;
	converter.integer_value = VI16_Setup[vi16_instance].low_clamp;
	setup.low_clamp = converter.floating_value;
	converter.integer_value = VI16_Setup[vi16_instance].high_clamp;
	setup.high_clamp = converter.floating_value;
	converter.integer_value = VI16_Setup[vi16_instance].low_limit;
	setup.low_limit = converter.floating_value;
	converter.integer_value = VI16_Setup[vi16_instance].high_limit;
	setup.high_limit = converter.floating_value;
    }
    else if (EVr_VI16B_VALID (instance)) {
	int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = VI16B_Setup[vi16b_instance].force_unit;
	setup.measure_unit = VI16B_Setup[vi16b_instance].measure_unit;
	converter.integer_value = VI16B_Setup[vi16b_instance].force_value;
	setup.force_value = converter.floating_value;
	converter.integer_value = VI16B_Setup[vi16b_instance].force_range;
	setup.force_range = converter.floating_value;
	converter.integer_value = VI16B_Setup[vi16b_instance].measure_range;
	setup.measure_range = converter.floating_value;
	converter.integer_value = VI16B_Setup[vi16b_instance].low_clamp;
	setup.low_clamp = converter.floating_value;
	converter.integer_value = VI16B_Setup[vi16b_instance].high_clamp;
	setup.high_clamp = converter.floating_value;
	converter.integer_value = VI16B_Setup[vi16b_instance].low_limit;
	setup.low_limit = converter.floating_value;
	converter.integer_value = VI16B_Setup[vi16b_instance].high_limit;
	setup.high_limit = converter.floating_value;
    }
    else if (EVr_HCOVI_VALID (instance)) {
	int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = HCOVI_Setup[hcovi_instance].force_unit;
	setup.measure_unit = HCOVI_Setup[hcovi_instance].measure_unit;
	converter.integer_value = HCOVI_Setup[hcovi_instance].force_value;
	setup.force_value = converter.floating_value;
	converter.integer_value = HCOVI_Setup[hcovi_instance].force_range;
	setup.force_range = converter.floating_value;
	converter.integer_value = HCOVI_Setup[hcovi_instance].measure_range;
	setup.measure_range = converter.floating_value;
	converter.integer_value = HCOVI_Setup[hcovi_instance].low_clamp;
	setup.low_clamp = converter.floating_value;
	converter.integer_value = HCOVI_Setup[hcovi_instance].high_clamp;
	setup.high_clamp = converter.floating_value;
	converter.integer_value = HCOVI_Setup[hcovi_instance].low_limit;
	setup.low_limit = converter.floating_value;
	converter.integer_value = HCOVI_Setup[hcovi_instance].high_limit;
	setup.high_limit = converter.floating_value;
    }
    else if (EVr_EXT_SS_CLK_VALID (instance)) {
	int ext_ss_clk_instance = EVr_EXT_SS_CLK_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = ExtSSPin_Setup[ext_ss_clk_instance].force_unit;
	setup.measure_unit = ExtSSPin_Setup[ext_ss_clk_instance].measure_unit;
	converter.integer_value = ExtSSPin_Setup[ext_ss_clk_instance].force_value;
	setup.force_value = converter.floating_value;
	converter.integer_value = ExtSSPin_Setup[ext_ss_clk_instance].force_range;
	setup.force_range = converter.floating_value;
	converter.integer_value = ExtSSPin_Setup[ext_ss_clk_instance].measure_range;
	setup.measure_range = converter.floating_value;
	converter.integer_value = ExtSSPin_Setup[ext_ss_clk_instance].low_clamp;
	setup.low_clamp = converter.floating_value;
	converter.integer_value = ExtSSPin_Setup[ext_ss_clk_instance].high_clamp;
	setup.high_clamp = converter.floating_value;
	converter.integer_value = ExtSSPin_Setup[ext_ss_clk_instance].low_limit;
	setup.low_limit = converter.floating_value;
	converter.integer_value = ExtSSPin_Setup[ext_ss_clk_instance].high_limit;
	setup.high_limit = converter.floating_value;
    }
    status = ((setup.force_unit != EVr_INVALID_UNIT) && (setup.measure_unit != EVr_INVALID_UNIT)) ? TRUE : FALSE;

    return (status);
}

/* ***************************************************************************** */


/* **************************Class DCRefSetupDatabase ************************** */

DCRefSetupDatabase::
DCRefSetupDatabase()
{
    ev_dctest_converter bad_value; // using the same
    bad_value.floating_value = TR_NO_FLOAT;
    no_float_in_int = bad_value.integer_value;

    ResetDCRefCache (-1);
}

/* ***************************************************************************** */

DCRefSetupDatabase::
~DCRefSetupDatabase()
{

}

/* ***************************************************************************** */

void DCRefSetupDatabase::
ResetDCRefCache (int instance)
{
    if (instance == -1) {	// Clear the entier cache
	for (int ii = 0; ii < PINS_PER_TPA; ii++) {
	    PPMU_Setup[ii].force_range   = no_float_in_int;
	    PPMU_Setup[ii].force_unit    = EVr_INVALID_UNIT;
	}
	for (int ap = 0; ap < EVr_NUM_AP; ap++) {
	    AP_Setup[ap].force_range   = no_float_in_int;
	    AP_Setup[ap].force_unit    = EVr_INVALID_UNIT;
	}
	for (int ovi = 0; ovi < EVr_NUM_OVI; ovi++) {
	    OVI_Setup[ovi].force_range   = no_float_in_int;
	    OVI_Setup[ovi].force_unit    = EVr_INVALID_UNIT;
	}
	for (int vi16 = 0; vi16 < EVr_NUM_VI16; vi16++) {
	    VI16_Setup[vi16].force_range   = no_float_in_int;
	    VI16_Setup[vi16].force_unit    = EVr_INVALID_UNIT;
	}
	for (int vi16b = 0; vi16b < EVr_NUM_VI16B; vi16b++) {
	    VI16B_Setup[vi16b].force_range   = no_float_in_int;
	    VI16B_Setup[vi16b].force_unit    = EVr_INVALID_UNIT;
	}
	for (int hcovi = 0; hcovi < EVr_NUM_HCOVI; hcovi++) {
	    HCOVI_Setup[hcovi].force_range   = no_float_in_int;
	    HCOVI_Setup[hcovi].force_unit    = EVr_INVALID_UNIT;
	}
    }
    else {
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].force_range   = no_float_in_int;
	    PPMU_Setup[instance].force_unit    = EVr_INVALID_UNIT;
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].force_range   = no_float_in_int;
	    AP_Setup[ap_instance].force_unit    = EVr_INVALID_UNIT;
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].force_range   = no_float_in_int;
	    OVI_Setup[ovi_instance].force_unit    = EVr_INVALID_UNIT;
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].force_range   = no_float_in_int;
	    VI16_Setup[vi16_instance].force_unit    = EVr_INVALID_UNIT;
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].force_range   = no_float_in_int;
	    VI16B_Setup[vi16b_instance].force_unit    = EVr_INVALID_UNIT;
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].force_range   = no_float_in_int;
	    HCOVI_Setup[hcovi_instance].force_unit    = EVr_INVALID_UNIT;
	}
    }
}

/* ***************************************************************************** */

void DCRefSetupDatabase::
UpdateDCRefCache (int reg, int instance, int value, boolean doSS, boolean /* doAP - not implemeted */)
{
    switch (reg) {
    case SWDCREFMDI:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].force_unit  = EVr_CURRENT_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_unit,  EVr_CURRENT_UNIT);
	    }
	}
	break;
    case SWDCREFMDV:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    PPMU_Setup[instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_unit, EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    AP_Setup[ap_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_unit, EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    OVI_Setup[ovi_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_unit, EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    VI16_Setup[vi16_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_unit, EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    VI16B_Setup[vi16b_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_unit, EVr_VOLTAGE_UNIT);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    HCOVI_Setup[hcovi_instance].force_unit  = EVr_VOLTAGE_UNIT;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_unit, EVr_VOLTAGE_UNIT);
	    }
	}
	break;
    case SWIREFRNG:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    PPMU_Setup[instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_range, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    AP_Setup[ap_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_range, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[ovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_range, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16_Setup[vi16_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_range, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16B_Setup[vi16b_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_range, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit != EVr_CURRENT_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    HCOVI_Setup[hcovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_range, value);
	    }
	}
	break;
    case SWVREFRNG:
	if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	    if (PPMU_Setup[instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    PPMU_Setup[instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &PPMU_Setup[instance].force_range, value);
	    }
	}
	else if (EVr_AP_VALID (instance)) {
	    int ap_instance = EVr_AP_INSTANCE(instance);
	    if (AP_Setup[ap_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    AP_Setup[ap_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &AP_Setup[ap_instance].force_range, value);
	    }
	}
	else if (EVr_OVI_VALID (instance)) {
	    int ovi_instance = EVr_OVI_INSTANCE(instance);
	    if (OVI_Setup[ovi_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    OVI_Setup[ovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &OVI_Setup[ovi_instance].force_range, value);
	    }
	}
	else if (EVr_VI16_VALID (instance)) {
	    int vi16_instance = EVr_VI16_INSTANCE(instance);
	    if (VI16_Setup[vi16_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16_Setup[vi16_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16_Setup[vi16_instance].force_range, value);
	    }
	}
	else if (EVr_VI16B_VALID (instance)) {
	    int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	    if (VI16B_Setup[vi16b_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    VI16B_Setup[vi16b_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &VI16B_Setup[vi16b_instance].force_range, value);
	    }
	}
	else if (EVr_HCOVI_VALID (instance)) {
	    int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	    if (HCOVI_Setup[hcovi_instance].force_unit != EVr_VOLTAGE_UNIT) {
		value = no_float_in_int;	// invalid setup, clear the ForceRange
	    }
	    HCOVI_Setup[hcovi_instance].force_range = value;
	    if (doSS && (Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, (uintptr_t) &HCOVI_Setup[hcovi_instance].force_range, value);
	    }
	}
	break;
    default:	// Unknown register
	break;
    }
}

/* ***************************************************************************** */

boolean DCRefSetupDatabase::
GetDCRefSetup (int instance, ev_dcref_setup_t &setup) const
{
    boolean status = FALSE;
    if ((instance >= 0) && (instance < PINS_PER_TPA)) {
	ev_dctest_converter converter;
	setup.force_unit   = PPMU_Setup[instance].force_unit;
	converter.integer_value = PPMU_Setup[instance].force_range;
	setup.force_range = converter.floating_value;
    }
    else if (EVr_AP_VALID (instance)) {
	int ap_instance = EVr_AP_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = AP_Setup[ap_instance].force_unit;
	converter.integer_value = AP_Setup[ap_instance].force_range;
	setup.force_range = converter.floating_value;
    }
    else if (EVr_OVI_VALID (instance)) {
	int ovi_instance = EVr_OVI_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = OVI_Setup[ovi_instance].force_unit;
	converter.integer_value = OVI_Setup[ovi_instance].force_range;
	setup.force_range = converter.floating_value;
    }
    else if (EVr_VI16_VALID (instance)) {
	int vi16_instance = EVr_VI16_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = VI16_Setup[vi16_instance].force_unit;
	converter.integer_value = VI16_Setup[vi16_instance].force_range;
	setup.force_range = converter.floating_value;
    }
    else if (EVr_VI16B_VALID (instance)) {
	int vi16b_instance = EVr_VI16B_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = VI16B_Setup[vi16b_instance].force_unit;
	converter.integer_value = VI16B_Setup[vi16b_instance].force_range;
	setup.force_range = converter.floating_value;
    }
    else if (EVr_HCOVI_VALID (instance)) {
	int hcovi_instance = EVr_HCOVI_INSTANCE(instance);
	ev_dctest_converter converter;
	setup.force_unit   = HCOVI_Setup[hcovi_instance].force_unit;
	converter.integer_value = HCOVI_Setup[hcovi_instance].force_range;
	setup.force_range = converter.floating_value;
    }
    status = (setup.force_unit != EVr_INVALID_UNIT) ? TRUE : FALSE;

    return (status);
}

/******************************************************************************
   Routine: evC_bid_array_size
   Purpose: Calculate size of bid array in elements. 
***************************************************************************** */


/* *****************************************************************************/


ev_SiteManager::
ev_SiteManager() : IsDirty(false), NumLoadSite(0), MaxChanNum(0), BdChanInfo(), LoadedSiteMask(), SharedChans(-1)
{
    memset(NChansPerSite, char(0), sizeof(NChansPerSite));
    memset(ChansPerSite, char(0), sizeof(ChansPerSite));
    memset(BdMask, char(0), sizeof(BdMask));
}

ev_SiteManager::
ev_SiteManager(const ev_SiteManager &other) : IsDirty(true), NumLoadSite(other.NumLoadSite), MaxChanNum(other.MaxChanNum), 
						BdChanInfo(), LoadedSiteMask(), SharedChans(-1)
{
    (*this) = other;
}

ev_SiteManager::
~ev_SiteManager()
{
    Zap();
}

ev_SiteManager &ev_SiteManager::
operator = (const ev_SiteManager &other)
{
    Zap();
    NumLoadSite = other.NumLoadSite;
    LoadedSiteMask = other.LoadedSiteMask;
    MaxChanNum = other.MaxChanNum;
    memcpy(NChansPerSite, other.NChansPerSite, sizeof(NChansPerSite));
    for (int ii = 0; ii < ev_MaxPossibleSites; ii++) {
	int size = NChansPerSite[ii] >> 5;
	if (size > 0) {
	    ChansPerSite[ii] = new unsigned32[size];
	    memcpy(ChansPerSite[ii], other.ChansPerSite[ii], size * sizeof(unsigned32)); 
	}
    }
    memset(ChansPerSite, char(0), sizeof(ChansPerSite));
    SharedChans = other.SharedChans;
    IsDirty = true;

    return *this;
}

bool ev_SiteManager::
operator == (const ev_SiteManager &other)
{
    if (NumLoadSite != other.NumLoadSite)
	return false;
    int ii = 0;
    if (LoadedSiteMask != other.LoadedSiteMask)
	return false;
    for (ii = 0; ii < NumLoadSite; ii++)
	if (NChansPerSite[ii] != other.NChansPerSite[ii])
	    return false;
    for (ii = 0; ii < NumLoadSite; ii++) {
	int size = NChansPerSite[ii] >> 5;
	if (size > 0) {
	    for (int zz = 0; zz < size; zz++)
		if (ChansPerSite[ii][zz] != other.ChansPerSite[ii][zz])
		    return false;
	}
    }
		/* don't need to compare shared chans because they are the result of ChansPerSite */
    return true;
}

bool ev_SiteManager::
operator != (const ev_SiteManager &other)
{
    return ((*this) == other) ? false : true;
}

void ev_SiteManager::
SetLoadedSites(const ev_SiteInfo &sites, int flmy_pin)
{
    ev_SiteMaskT local;
    ev_SiteIterator iter(sites);
    for (ev_SiteNumber sn = iter.Start(); !iter.Done(); sn = iter.Next())
	local.SetBit(sn - 1);
    if (local != LoadedSiteMask) {
	LoadedSiteMask = local;
	NumLoadSite = sites.GetMaxSite();
	ClearUnusedSites();
	IsDirty = true;
    }
    FLMYPin = (flmy_pin >= 0) ? flmy_pin : -1;
}

void ev_SiteManager::
SetNumChansPerSite(int site, int max_ts)
{
    int rsite = site - 1;
    if ((rsite >= 0) && (rsite < ev_MaxPossibleSites)) {
	max_ts = (max_ts > MAX_TESTER_PINS_ARRAYSIZE) ? MAX_TESTER_PINS_ARRAYSIZE : max_ts;
	int nts = (max_ts + 32) & 0xFFFFFE0;
	if (NChansPerSite[rsite] != nts) {
	    ZapSite(site);
	    if (nts > 0) {
	    	ChansPerSite[rsite] = new unsigned32[nts >> 5];
		memset(ChansPerSite[rsite], char(0), (nts >> 5) * sizeof(unsigned32));
	    }
	    NChansPerSite[rsite] = nts;
	    UpdateNumChans();
	}
	else if (nts > 0) {
	    memset(ChansPerSite[rsite], char(0), (nts >> 5) * sizeof(unsigned32));
	    IsDirty = true;
	}
    }
}

void ev_SiteManager::
SetChannel(int site, int chan)
{
    int rsite = site - 1;
    if ((rsite >= 0) && (rsite < ev_MaxPossibleSites)) {
	if ((chan >= 0) && (chan < NChansPerSite[rsite]) && (chan < MAX_TESTER_PINS_ARRAYSIZE)) {
	    ChansPerSite[rsite][chan >> 5] |= (1 << (chan & 0x1F));
	    IsDirty = true;
	}
    }
}

int ev_SiteManager::
GetSiteInfo(int t_pin, bool &shared) const
{
    shared = false;
    if ((t_pin >= 0) && (t_pin < MaxChanNum)) {
	int num = 0;
	int ret = -1;
	for (int sn = 0; sn < NumLoadSite; sn++) {
	    if ((t_pin < NChansPerSite[sn]) && (ChansPerSite[sn][t_pin >> 5] & (1 << (t_pin & 0x1F)))) {
		num++;
		if (ret < 0)
		    ret = sn + 1;
	    }
	}
	if (num > 1)
	    shared = true;
	if (ret > 0)
	    return ret;
    }
    return 0;
}

bool ev_SiteManager::
IsSiteFailing(int bd, int site) const
{
    if (site < 0) {
	if ((FLMYPin >= 0) && ((FLMYPin / PINS_PER_PE) == bd)) {
	    int32 val = evReg.Read(FAFPIN, FLMYPin);
	    if (val & (1 << (FLMYPin & (PINS_PER_PE - 1))))
		return true;
	} 
    }
    int bd_chan = bd * PINS_PER_PE;
    if ((site >= 0) && (site < NumLoadSite) && (bd_chan < NChansPerSite[site])) {
	int chans = (bd & 1) ? (ChansPerSite[site][bd_chan >> 5] >> PINS_PER_PE) & 0xFFFF : ChansPerSite[site][bd_chan >> 5] & 0xFFFF;
	if (evReg.Read(FAFPIN, bd_chan) & chans)
	    return true;
    }
    return false;
}

int ev_SiteManager::
GetSiteFails(int bd, ev_SiteMaskT &fails) const
{
    int bd_chan = bd * PINS_PER_PE;
    fails.ResetAllBits();
    int ret = 0;
    if ((bd_chan >= 0) && (bd_chan < MaxChanNum)) {
	int32 fail_word = evReg.Read(FAFPIN, bd_chan);
	int chans = 0;
	for (int sn = 0; sn < NumLoadSite; sn++) {
	    if (cxt -> ActiveSites.IsSiteSet(ev_SiteNumber(sn + 1)) && (bd_chan < NChansPerSite[sn])) {
		chans = (bd & 1) ? (ChansPerSite[sn][bd_chan >> 5] >> PINS_PER_PE) & 0xFFFF : ChansPerSite[sn][bd_chan >> 5] & 0xFFFF;
		if (fail_word & chans) {
		    fails.SetBit(sn);
		    ret++;
		}
	    }
	}
    }
    return ret;
}

bool ev_SiteManager::
IsSharedChannel(int t_pin) const
{
    int num_sh_pin = NumSharedChannels();
    if ((num_sh_pin > 0) && (t_pin >= 0) && (t_pin < MaxChanNum)) {
	int *chans = SharedChans.GetArray();
	for (int ii = 0; ii < num_sh_pin; ii++) {
	    if (t_pin == chans[ii])
		return true;
	}
    }
    return false;
}

bool ev_SiteManager::
IsActiveSharedChannel(int t_pin) const
{
    if (IsSharedChannel(t_pin)) {
	ev_SiteIterator Iter(cxt -> ActiveSites);
	for (int sn = Iter.Start(); !Iter.Done(); sn = Iter.Next())
	    if ((t_pin < NChansPerSite[sn - 1]) && (ChansPerSite[sn - 1][t_pin >> 5] & (1 << (t_pin & 0x1F))))
		return true;
    }
    return false;
}


void ev_SiteManager::
Zap()
{
    for (int ii = 0; ii < ev_MaxPossibleSites; ii++)
	ZapSite(ii + 1);
    BdChanInfo.Zap();
    SharedChans.Zap();
    MaxChanNum = 0;
}

void ev_SiteManager::
ZapSite(int site)
{
    int rsite = site - 1;
    if ((rsite >= 0) && (rsite < ev_MaxPossibleSites) && (ChansPerSite[rsite] != NULL)) {
	delete[] ChansPerSite[rsite];
	ChansPerSite[rsite] = NULL;
	NChansPerSite[rsite] = 0;
	IsDirty = true;
    }
}

void ev_SiteManager::
ClearUnusedSites()
{
    for (int ii = 0; ii < ev_MaxPossibleSites; ii++) {
	if (LoadedSiteMask.IsBitSet(ii) == false)
	    ZapSite(ii + 1);
    }
    UpdateNumChans();
}

void ev_SiteManager::
UpdateNumChans()
{
    MaxChanNum = 0;
    for (int ii = 0; ii < ev_MaxPossibleSites; ii++)
	if (NChansPerSite[ii] > MaxChanNum)
	    MaxChanNum = NChansPerSite[ii];
}

int ev_SiteManager::
NumSharedChannels() const
{
    if (IsDirty) {
	((ev_SiteManager *)this) -> Resolve();
	if (TR_DEBUG(DEVICE_SUPPORT, BIT_16, 0))
	    DebugDump(stdout, 1);
    }
    return SharedChans.LargestDefined() + 1;
}

unsigned32 ev_SiteManager::
GetChannelMask(int site, int bd) const
{
    int bd_chan = bd * PINS_PER_PE;
    int sn = site - 1;
    unsigned32 ret = 0;
    if ((bd_chan >= 0) && (bd_chan < MaxChanNum) && (sn >= 0) && (sn < NumLoadSite))
        ret = (bd & 1) ? (ChansPerSite[sn][bd_chan >> 5] >> PINS_PER_PE) & 0xFFFF : ChansPerSite[sn][bd_chan >> 5] & 0xFFFF;
    return ret;
}

void ev_SiteManager::
DebugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sev_SiteManager Dump : Num loaded site %d, max channel %d, dirty = %s\n", ev_Indent(indent), 
				NumLoadSite, MaxChanNum, IsDirty ? "true" : "false");
    for (int t_pin = 0; t_pin < MaxChanNum; t_pin++) {
	int numf = 0;
	for (int ii = 0; ii < NumLoadSite; ii++)  {
	    if ((t_pin < NChansPerSite[ii]) && (ChansPerSite[ii][t_pin >> 5] & (1 << (t_pin & 0x1F)))) {
		if (numf == 0)
		    fprintf(fp, "%sChannel %4d : Site %2d", ev_Indent(indent+1), t_pin, ii + 1);
		else
		    fprintf(fp, ", %2d", ii + 1);
		numf++;
	    }
	}
 	if (numf > 1)
	    fprintf(fp, " : Shared\n");
	else if (numf > 0)
	    fprintf(fp, "\n");
    }

    fprintf(fp, "\n%sev_SiteManager Dump : BdChanInfo, NumRecs %d\n", ev_Indent(indent), NumRecs);
    int nboards = MaxChanNum / PINS_PER_PE;
    int trc = 0;
    for (int ii = 0; ii < nboards; ii++) {
	if (BdChanInfo.IsNull (ii) == false) {
	    ev_SiteChanInfoStruct *chinfo = (ev_SiteChanInfoStruct *)BdChanInfo[ii].GetArray();
	    if (chinfo != NULL) {
		int Max_num = (BdChanInfo[ii].LargestDefined() / ev_SiteChanInfoStructWords) + 1;
		int num = 0;
		for (int chan = 0; chan < PINS_PER_PE; chan++) {
		    int t_pin = (ii * PINS_PER_PE) + chan;
		    if ((trc < NumRecs) && (num < Max_num) && (chinfo[num].ChanMask & (1 << chan))) {
			fprintf(fp, "%sChannel %4d : BdNo %2d, BdChanMask %2d, SiteMask 0X%04X\n", 
				ev_Indent(indent+1), t_pin, ii, chan, chinfo[num].SiteMask.GetWord(0));
			num++;
			trc++;
		    }
		}
	    } // if (chinfo != NULL)
	} // if (BdChanInfo.IsNull (ii) == false)
    } // for (int ii = 0; ...)
    // Print shared pin channel numbers
    int shpin_no = NumSharedChannels();
    fprintf(fp, "\n%sev_SiteManager Dump : Num Shared Channels = %2d, FLMYPin %d\n", ev_Indent(indent), shpin_no, FLMYPin);
    int *chans = SharedChans.GetArray();
    if (chans != NULL) {
	for (int ii = 0; ii < shpin_no; ii++) {
	    fprintf(fp, "%sShared Chan = %2d\n", ev_Indent(indent+1), chans[ii]);
	}
    }
}


