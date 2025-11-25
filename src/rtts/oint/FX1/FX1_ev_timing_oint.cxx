/*
 * *****************************************************************************
 * 
 * Copyright (C) LTX 1991.  All rights reserved.
 * 
 * File: FX1_ev_timing_oint.cxx
 *  
 * Created:  Mark Deome,  Date 4-29-91
 * 
 * Purpose: RTTS routines for timing portion of Object Interpreter.
 * 
 * Example:
 * 
 * Performance:
 * 
 * Bugs:
 * 
 * Limitations and Side Effects:
 * 
 * Coding and Maintenance Information:
 * 
 * History: 8-2-91	.MED.	Converted from evTimingOint.c
 *          2/27/94     -mpb-   Added code for DS testers.
 *         06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
 *	   08-15-98  vas  Deleted temporary DNT #ifdef's (SPR LTXtr15056)
 * 
 ****************************************************************************/

#include <tpa_context.h>
#include <ev_stored_state.h>


#define EVENT12 0xA000A0
#define EVENT34 0xA000A0

/* ***************************************************************************** */
/* car_list drivers for timing */
/* ***************************************************************************** */

int32 evR_SOC_driver (int32 param, int32 instance, tr_float_t , float64 value, int32 range)
{
    TR_DEBUG5 (OINT, BIT_3, 0, "evR_SOC_driver(%s, %d, 0x%08x (%d), %d)", reg_info[param].name, instance, (int)value, (int)value, range);
    if (value != TR_NO_FLOAT)
	EVe_BaseEtic::SetSOC ((int) value);
    else
	EVe_BaseEtic::SetSOC (-1);
    return 0;
}

/* ***************************************************************************** */

int32 evR_IFC_driver (int32 param, int32 instance, tr_float_t , float64 value, int32 range)
{
    TR_DEBUG5 (OINT, BIT_3, 0, "evR_IFC_driver(%s, %d, 0x%08x (%d), %d)", reg_info[param].name, instance, (int)value, (int)value, range);
    if (value != TR_NO_FLOAT)
	EVe_BaseEtic::SetIFC ((int) value);
    else
	EVe_BaseEtic::SetIFC (-1);
    return 0;
}

/* ***************************************************************************** */

int32 evR_VXTOC_driver (int32 param, int32 instance, tr_float_t , float64 value, int32 range)
{
    TR_DEBUG5 (OINT, BIT_3, 0, "evR_VXTOC_driver(%s, %d, 0x%08x, (%d), %d)", (param < LAST_REG) ? reg_info[param].name : "Vx_Trigger", instance, (int)value, (int)value, range);
    if (value != TR_NO_FLOAT)
	EVe_BaseEtic::SetVXTOC ((int) value);
    else
	EVe_BaseEtic::SetVXTOC (-1);
    return 0;
}

/* ***************************************************************************** */

int32
evR_pin_state_driver (int32 /*param*/, int32 instance, tr_float_t /*value*/, float64, int32 pinstate)
{
    TR_DEBUG0 (OINT, BIT_13, 0, "enter evR_pin_state_driver ()");

    switch (pinstate) {
	case EVr_PIN_STATE_OFF:
	    {
		TR_DEBUG3 (OINT, BIT_13, 0, "evR_pin_state_driver (PIN_STATE_OFF, %s, %d, 0x%X)", reg_info[FAFMTMD].name, instance, EVr_LS_OFF_BITS);
		tr_write_b (FAFMTMD, instance, EVr_LS_OFF_BITS);
	    }
	break;
	case EVr_PIN_STATE_ON_LO:
	    {
		TR_DEBUG3 (OINT, BIT_13, 0, "evR_pin_state_driver (PIN_STATE_ON_LO, %s, %d, 0x%X)", reg_info[PEMODE].name, instance, EVr_PE2_DRIVE_LO);
		tr_write_b (PEMODE, instance, EVr_PE2_DRIVE_LO);
	    }
	break;
	case EVr_PIN_STATE_ON_HI:
	    {
		TR_DEBUG3 (OINT, BIT_13, 0, "evR_pin_state_driver (PIN_STATE_ON_HI, %s, %d, 0x%X)", reg_info[PEMODE].name, instance, EVr_PE2_DRIVE_HI);
		tr_write_b (PEMODE, instance, EVr_PE2_DRIVE_HI);
	    }
	break;
	case EVr_PIN_STATE_PAT:
	    {
		TR_DEBUG3 (OINT, BIT_13, 0, "evR_pin_state_driver (PIN_STATE_PAT, %s, %d, 0x%X)", reg_info[PEMODE].name, instance, EVr_PE2_NORMAL);
		tr_write_b (PEMODE, instance, EVr_PE2_NORMAL);
	    }
	break;
	case EVr_PIN_STATE_DISC:
	    {
		TR_DEBUG3 (OINT, BIT_13, 0, "evR_pin_state_driver (PIN_STATE_DISC, %s, %d, 0x%X)", reg_info[PERLY].name, instance, EVr_DUT_RELAY_OFF);
		tr_write_b (PERLY, instance, EVr_DUT_RELAY_OFF);
	    }
	break;
    }

    TR_DEBUG0 (OINT, BIT_13, 0, "evR_pin_state_driver () complete");
    return 0;
}

/* ***************************************************************************** */
/* Stubs for delta series calibration drivers                                    */
/* ***************************************************************************** */

int32
evR_set_ts_to_no_action(int32 param, int32 instance, tr_float_t /*value*/, float64, int32 input_ts)
{
    TR_DEBUG3(OINT, BIT_13, 0, "evR_set_ts_to_no_action(%s, %d, input_ts:%d)", reg_info[param].name, instance, input_ts);

    // Step 1 : Identify how many channels per pin to write (4 if HS4 MASK is set, else 1 by default)
    int channels_to_write = 1;
    if ((input_ts & EVr_TIMESET_RANGE_HS4_MASK) != 0) {
	channels_to_write = 4;
	input_ts &= ~EVr_TIMESET_RANGE_HS4_MASK;	// Remove the HS4 mask (if set)
    } // if ((input_ts & EVr_TIMESET_RANGE_HS4_MASK) != 0)

    // Step 2 : Identify the range of timeset to write (both start_ts and stop_ts inclusive)
    int32 start_ts = input_ts;
    int32 stop_ts = input_ts;
    if ((input_ts & EVr_TIMESET_RANGE_STOP_MASK) != 0) {
	start_ts = (input_ts & EVr_TIMESET_RANGE_START_MASK);
	stop_ts = (input_ts & EVr_TIMESET_RANGE_STOP_MASK) >> EVr_TIMESET_RANGE_STOP_SHIFT;
    }
    // Write all the timesets to NO-ACTION (including start_ts and stop_ts)
    // NOTE: For normal case (when range is not specified, it would write only single timeset to NO-ACTION.
    for (int ts = start_ts; ts <= stop_ts; ts++) {
		// If in MSDI, 32 <= timeset < 96, then FATSPTR needs to be written per channel
        bool per_pin = ((ts >= 32) && (ts < 96)) ? true : false;
	if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) { // In a stored state
	    int pin = 0;
	    int t_pin = 0;
	    int site = 0;
	    evPin temp_pin;

	    TPAChannelIterator ch_iter (instance);
	    int pin_count = 0;
	    int last_pin;
	    while ((last_pin = ch_iter.Next ()) != TR_NULL_PIN && pin_count < 2) {
		t_pin = last_pin;
		pin_count++;
	    }

	    if (pin_count == 1) {
		int start_channel = t_pin;
		int stop_channel = t_pin + channels_to_write;
		for (int channel = start_channel; channel < stop_channel; channel++) {
		    if ((channel >= 0) && (channel < PINS_PER_TPA)) {
			evReg.Write (FATSPTR, channel, EVr_FATSPTR_WP | ts);
			evReg.Write (TGD12EV, channel, EVENT12);
			evReg.Write (TGD34EV, channel, EVENT34);
			evReg.Write (TGR12EV, channel, EVENT12);
			evReg.Write (TGR34EV, channel, EVENT34);
		    } // if ((channel >= 0) && ...)
		} // for (int channel = start_channel; ...)
	    } // if (pin_count == 1)
	    else {
		ev_SiteIterator site_iter (cxt -> ActiveSites);

                if (per_pin == false) {
   		    evReg.Write (CBALL, 0, 3);
		    evReg.Write (FATSPTR, 0, EVr_FATSPTR_WP | ts);
		    evReg.Write (CBALL, 0, 2);
                }

		for (site = site_iter.Start (); !site_iter.Done (); site = site_iter.Next ()) {
		    TPAPinIterator pin_iter (instance);
		    while ((pin = pin_iter.Next ()) != TR_NULL_PIN) {
			temp_pin.Set (pin);
			t_pin = temp_pin.MapToFilteredTestCh (site);
			if (t_pin != TR_NULL_PIN) {
			    int start_channel = t_pin;
			    int stop_channel = t_pin + channels_to_write;
			    for (int channel = start_channel; channel < stop_channel; channel++) {
				if ((channel >= 0) && (channel < PINS_PER_TPA)) {
                                    if (per_pin)
			                evReg.Write (FATSPTR, channel, EVr_FATSPTR_WP | ts);
				    evReg.Write (TGD12EV, channel, EVENT12);
				    evReg.Write (TGD34EV, channel, EVENT34);
				    evReg.Write (TGR12EV, channel, EVENT12);
				    evReg.Write (TGR34EV, channel, EVENT34);
				} // if ((channel >= 0) && ...)
			    } // for (int channel = start_channel; ...)
			} // if (t_pin != TR_NULL_PIN)
		    } // while ((pin = pin_iter.Next ()) != TR_NULL_PIN)
		} // for (site = site_iter.Start (); ...)
	    } // else part of if (pin_count == 1)
	} // if ((Current_SS_Open != NULL) && ...)
	else {
            if (per_pin == false) {
	        evReg.Write (CBALL, 0, 3);
	        evReg.Write (FATSPTR, 0, EVr_FATSPTR_WP | ts);
	        evReg.Write (CBALL, 0, 2);
            }

	    int pin;
	    int t_pin;
	    evPin temp_pin;

	    TPAPinIterator pin_iter (instance);
	    ev_SiteIterator site_iter (cxt -> ActiveSites);

	    while ((pin = pin_iter.Next ()) != TR_NULL_PIN) {
		temp_pin.Set (pin);
		for (int site = site_iter.Start (); !site_iter.Done (); site = site_iter.Next ()) {
		    t_pin = temp_pin.MapToFilteredTestCh (site);
		    if (t_pin != TR_NULL_PIN) {
			int start_channel = t_pin;
			int stop_channel = t_pin + channels_to_write;
			for (int channel = start_channel; channel < stop_channel; channel++) {
			    if ((channel >= 0) && (channel < PINS_PER_TPA)) {
                                if (per_pin)
			            evReg.Write (FATSPTR, channel, EVr_FATSPTR_WP | ts);
				evReg.Write (TGD12EV, channel, EVENT12);
				evReg.Write (TGD34EV, channel, EVENT34);
				evReg.Write (TGR12EV, channel, EVENT12);
				evReg.Write (TGR34EV, channel, EVENT34);
			    } // if ((channel >= 0) && ...)
			} // for (int channel = start_channel; ...)
		    } // if (t_pin != TR_NULL_PIN)
		} // for (int site = site_iter.Start (); ...)
	    } // while ((pin = pin_iter.Next ()) != TR_NULL_PIN)
	} // else part of if ((Current_SS_Open != NULL) && ...)
    } // for (int ts = start_ts; ...)

    TR_DEBUG0(OINT, BIT_3, 0, "evR_set_ts_to_no_action complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_base_period_driver(int32 param, int32 instance, tr_float_t, float64 value, int32 timeset)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_base_period_driver(%s, %d, %d)", reg_info[param].name, instance, timeset);
    if (value != TR_NO_FLOAT) {
	ev_conf.SetBasePeriod (value);
    }
    TR_DEBUG0(OINT, BIT_3, 0, "evR_base_period_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_pseudo_period_marker_driver(int32 param, int32 /* instance */, tr_float_t value, float64, int32 timeset)
{
    TR_DEBUG4(OINT, BIT_3, 0, "evR_pseudo_period_marker_driver(%s, %e, %d, %d)", 
	      reg_info[param].name, value, (timeset >> 16), (timeset & 0xFFFF));

    if (value != TR_NO_FLOAT) {
	if (TR_DEBUG(OINT, BIT_14, 0)) {
	    for (int ts = 0; ts < 64; ts++) {
		evReg.Write (TSPERIOD_PTR, 0, ts);
		tr_write_f ((reg_names)param, 0, value, ts);
	    }
	} else {
	    evReg.Write (TSPERIOD_PTR, 0, timeset);
	    tr_write_f ((reg_names)param, 0, value, timeset & 0x3F);
	}
    }
    TR_DEBUG0(OINT, BIT_3, 0, "evR_pseudo_period_marker_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_sync_period_marker_driver(int32 param, int32 instance, tr_float_t value, float64, int32 timeset)
{
    TR_DEBUG5(OINT, BIT_3, 0, "evR_sync_period_marker_driver(%s, %d, %e, %d, %d))", 
	      reg_info[param].name, instance, value, (timeset >> 16), (timeset & 0xFFFF));
    if (value != TR_NO_FLOAT) {
	bool AllPinWrite = false;
	if ((timeset & EVe_PERIOD_ALL_PIN_WRITE) != 0) {
	    AllPinWrite = true;
	    instance = 0; // Force the instance to be 0
	    timeset &= ~EVe_PERIOD_ALL_PIN_WRITE; // Remove the AllPin bit from the timeset
	}
	evReg.Write (TSPERIOD_PTR, 0, timeset);
	if (AllPinWrite == true) {
	    evReg.Write (CBALL, 0, 3);
	    tr_write_f (FASCPERIOD, instance, value, timeset & 0x3F);
	    evReg.Write (CBALL, 0, 2);
	}
	else {
	    tr_write_f (FASCPERIOD, instance, value, timeset & 0x3F);
	}
    }
    TR_DEBUG0(OINT, BIT_3, 0, "evR_sync_period_marker_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_period_marker_driver(int32 param, int32 instance, tr_float_t value, float64, int32 timeset)
{
    TR_DEBUG4(OINT, BIT_3, 0, "evR_period_marker_driver(%s, %d, %e %d)", reg_info[param].name, instance, value, timeset);
    if (value != TR_NO_FLOAT) {
	if (TR_DEBUG(OINT, BIT_14, 0)) {
	    for (int ts = 0; ts < 64; ts++) {
		evReg.Write (TSPLTSA, 0, ts);
		tr_write_f (TSPER, instance, value, ts);
	    }
	} else {
	    evReg.Write (TSPLTSA, 0, timeset);
	    tr_write_f (TSPER, instance, value, timeset & 0x3F);
	}
    }

    TR_DEBUG0(OINT, BIT_3, 0, "evR_period_marker_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_segment_enable_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_segment_enable_driver (%s, %d, %d)", reg_info[param].name, instance, (int)value);
//    evReg.Write (SEGEN, 0, (EVr_SEGEN_WRITE_BIT | (int)value));
    TR_DEBUG0(OINT, BIT_3, 0, "evR_segment_enable_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_segment_context_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_segment_context_driver (%s, %d, %d)", reg_info[param].name, instance, (int)value);
//    evReg.Write (SEGCXT, 0, (EVr_SEGCXT_SEN | (((int32) value) & EVr_SEGCXT_ID_MASK)));
    TR_DEBUG0(OINT, BIT_3, 0, "evR_segment_context_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_differential_control_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_differential_control_driver (%s, %d, %d)", reg_info[param].name, instance, (int)value);
    TR_DEBUG0(OINT, BIT_3, 0, "evR_differential_control_driver not supported on FX1 tester.");
    TR_DEBUG0(OINT, BIT_3, 0, "evR_differential_control_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_source_sync_vernier_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_source_sync_vernier_driver (%s, %d, %e)", reg_info[param].name, instance, value);
    TR_DEBUG0(OINT, BIT_3, 0, "evR_source_sync_vernier_driver not supported on FX1 tester.");
    TR_DEBUG0(OINT, BIT_3, 0, "evR_source_sync_vernier_driver complete");
    return 0;
}
/* ***************************************************************************** */

int32
evR_source_sync_mode_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_source_sync_mode_driver (%s, %d, 0x%08x)", reg_info[param].name, instance, (int)value);
    TR_DEBUG0(OINT, BIT_3, 0, "evR_source_sync_mode_driver not supported on FX1 tester.");
    TR_DEBUG0(OINT, BIT_3, 0, "evR_source_sync_mode_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_sync_bus_trig_driver(int32 param, int32 instance, tr_float_t value, float64, int32 data)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_sync_bus_trig_driver(%s, %d, %e, 0x%08x)", (param < LAST_REG) ? reg_info[param].name : "SyncBus_Trig", instance, value, data);
    // Setup has been moved to ExecPrep() of PatternExec on TPA side,
    // as it changes from Thread to Thread within same PSeq.
    TR_DEBUG0 (OINT, BIT_3, 0, "evR_sync_period_marker_driver complete");
    //
    // spr 108776 : By adding the following writing, 
    // the first pec failing problem goes away in MissingEdge test.
    // The storedstate operation is affected by this.
    //
    evReg.Write (VSEGEN, 0, -1);
    return 0;
}

/* ***************************************************************************** */

int32
evR_stop_pattern_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_stop_pattern_driver (%s, %d, 0x%08x)", reg_info[param].name, instance, (int)value);
    if ((int32)value != 0) {
	evReg.Write (SWABORTPAT, 0, 0);	// Use evReg.Write () for software psuedo registers
    }
    TR_DEBUG0(OINT, BIT_3, 0, "evR_stop_pattern_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_tgmode_driver (int32 param, int32 instance, tr_float_t value, float64, int32 cmd)
{
    TR_DEBUG4(OINT, BIT_3, 0, "evR_tgmode_driver (%s, %d, %e, 0x%08x)", reg_info[param].name, instance, value, cmd);

    if (cmd == EVr_TGMODE_VLSI_MODE) {
	// Ensure that the MSF bit is off in TGMODE prior to using FATSPTR. This
	// change was added to evR_exec_mode_driver to make sure that this bit
	// is off before FATSPTR is used in the MCL / and hence StoredState.
	// This is needed because the PEBIBB will handle the FATSPTR bit 5/6 swap 
	// bug in the PATGEN-00. This is a hardware workaround for the FX1 PATGEN.
	// Added for the R14.0.1 release 10/2005
	// NOTE: Ensure all pins are in VLSI mode.
	evReg.Write (CBALL, 0, 3);
	evReg.Write (TGMODE, 0, 0x10000);
	evReg.Write (CBALL, 0, 2);
    }
    else if (cmd == EVr_TGMODE_MSD_MODE) {
	// Ensure that the MSF bit is on in TGMODE prior to using FATSPTR. This
	// change was added to make sure that this bit is on before FATSPTR is
	// used in the MCL / and hence StoredState.
	// This is needed because the PEBIBB will handle the FATSPTR bit 5/6 swap 
	// bug in the PATGEN-00. This is a hardware workaround for the FX1 PATGEN.
	// NOTE: Ensure only the given pins are in MSD mode.
	tr_write_b (TGMODE, instance, 0x18000);
    }
    else if (cmd == EVr_TGMODE_VLSI_MODE2) {
	// Ensure that the MSF bit is off in TGMODE prior to using FATSPTR. This
	// change was added to make sure that this bit is off before FATSPTR is
	// used in the MCL / and hence StoredState.
	// This is needed because the PEBIBB will handle the FATSPTR bit 5/6 swap 
	// bug in the PATGEN-00. This is a hardware workaround for the FX1 PATGEN.
	// NOTE: Ensure only the given pins are in VLSI mode.
	tr_write_b (TGMODE, instance, 0x10000);
    }
    else if (cmd == EVr_TGMODE_HS4_VLSI_MODE2) {
	// Ensure that the MSF bit is off in TGMODE prior to using FATSPTR. This
	// change was added to make sure that this bit is off before FATSPTR is
	// used in the MCL / and hence StoredState.
	// This is needed because the PEBIBB will handle the FATSPTR bit 5/6 swap 
	// bug in the PATGEN-00. This is a hardware workaround for the FX1 PATGEN.
	// NOTE: Ensure only the given pins along with their MUX4 pins are in VLSI mode.
	int channel = 0;
	TPAChannelIterator Loop (instance, TRUE);
	while ((channel = Loop.Next ()) != TR_NULL_PIN) {
	    evReg.Write (TGMODE, channel,     0x10000);
	    evReg.Write (TGMODE, channel + 1, 0x10000);
	    evReg.Write (TGMODE, channel + 2, 0x10000);
	    evReg.Write (TGMODE, channel + 3, 0x10000);
	}
    } // else if (cmd == EVr_TGMODE_HS4_VLSI_MODE2)

    TR_DEBUG0(OINT, BIT_3, 0, "evR_tgmode_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_setup_driver (int32 param, int32 instance, tr_float_t, float64, int32 cmd)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_setup_driver (%s, %d, %e, 0x%08x)", reg_info[param].name, instance, cmd);
    {
	// Need to write the DnRn setting only for tester channels which are in 32-TCH mode (evAttr_MD32CH)
	evTestChAttrFilter HD_Filter (evAttr_PECHD, evAttr_MD32CH);
	tr_write_b ((reg_names)param, instance, cmd);
    }
    TR_DEBUG0(OINT, BIT_3, 0, "evR_setup_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_pstt_driver (int32 param, int32, tr_float_t, float64, int32 cmd)
{
    TR_DEBUG2(OINT, BIT_3, 0, "evR_pstt_driver (%s, 0x%08x)", reg_info[param].name, cmd);
    evReg.Write ((reg_names)param, 0, cmd);
    TR_DEBUG0(OINT, BIT_3, 0, "evR_pstt_driver complete");
    return 0;
}

/* ***************************************************************************** */

int32
evR_test_segment_context_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_test_segment_context_driver (%s, %d, %d)", reg_info[param].name, instance, (int)value);
//    evReg.Write (TSEGCXT, 0, (EVr_SEGCXT_SID | (((int32) value) & EVr_SEGCXT_ID_MASK)));
    TR_DEBUG0(OINT, BIT_3, 0, "evR_test_segment_context_driver complete");
    return 0;
}

/* ***************************************************************************** */
