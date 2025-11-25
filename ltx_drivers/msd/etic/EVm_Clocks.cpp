//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Todor Petrov
// Module: EVm_Clocks.cpp
// Created: November 19, 2004
// Description: Support for master clock and T0 and C0 clocks.
//
// History:
//    11-19-2004  tkp   Initial version
//
#define _USE_MATH_DEFINES
#include <math.h>
#include <stdio.h>
#include <EVm_Clocks.h>
#include <EVm_WriteReg.h>
#include <EVm_ReadReg.h>
#include <EVm_Iterator.h>
#include <EVm_Trace.h>
#include <EVm_Context.hxx>

#include <FXInstrumentShadow.h>
#include "FXPatternLoadData.h"
#include <TestProg.hxx>

#define TMBD_FX_SLOT 17 

void ev_CreateInvalidHWError (const EV_Pgid pins)
{
    fprintf (stdout, "\nMSD use model does not support FXHS, nor FX2 in 32 channel mode. The following pins are in error:\n\n");
    fprintf (stdout, "  Pin                         Site  Channel  FX Digital  \n");
    fprintf (stdout, "  --------------------------  ----  -------  ----------  \n");

    evTestChAttrFilter InvalidHWFilter (evAttr_PECHS, evAttr_MD32CH, evAttrFilterMatchesAny);
    MsdChannelIterator ChanIter (pins, MSD_LOADED_SITES);
    char FXTypeBuff[256];
    for (ChanIter.Start(); !ChanIter.Done(); ChanIter.Next()) 
    {
	int channel = ChanIter.Channel();
	const evTestChAttr *attr = EV_CURTP -> GetTesterChannelAttr (channel);
	if (attr != NULL)
	{
	    if (attr->IsAttrFlagSet (evAttr_MD32CH) == true)
		sprintf (FXTypeBuff, "FX2-32");
	    else if (attr->IsAttrFlagSet (evAttr_PECHS) == true)
		sprintf (FXTypeBuff, "FXHS");
	    else
		sprintf (FXTypeBuff, "Unknown");
	}
	else
        {
	    sprintf (FXTypeBuff, "Unknown");
	}
	EV_Pgid pin = ChanIter.Pin();
	fprintf (stdout, "  %-26s  %4d  %7d  %10s\n", EV_NS(pin.GetName()), ChanIter.Site(), channel, EV_NS(FXTypeBuff));
    }
    fprintf (stdout, "\n");
}


int EVm_InitClocks ()
// Initializes the master clocks.
{
    int init_rc = 0;
    
    // Do the initialization for Windows. For Solaris it's done as part
    // of tr_system_reset on the TPA side.
#ifdef WIN32
    init_rc = ev_init_refclk();    // 0 - internal, -1 - external clock available
#else    
    // Enable the REFCLK bus. It will be disabled by the other calls later on.
    EVm_EnableRefclkRiderBus(TMBD_FX_SLOT);

    // Check if the test register of the board is there:
    msd_write_int (RCTEST, TCH(0), 0xaa55aa55);
    init_rc = (msd_read_int(RCTEST) == 0xaa55aa55) ? 0: -1;
#endif    

    // Initialize the timing shadow:
    (fx_inst_shadow()).InitTiming();    
    
    // Initialize the frequency and stuff:
    EVm_SetMasterClockReference (MSD_MCLK_REF_EXTERNAL);
    EVm_SetMasterClock (MSD_MCLK0, MSD_MCLK_Max_Freq, 
        (!init_rc) ? MSD_MCLK_INTERNAL: MSD_MCLK_EXTERNAL);
    
    // Don't do this yet, until we start playing with time domains. MCLK0 is 
    // the default time domain at power up.
    // EVm_SelectMasterClock (MSD_MCLK0);
    return MSD_OK;
}


MSD_ETIC_API MSD_STATUS EVm_UpdateTiming ()
// Programs the the period timing sets for the specified pattern if dirty, i.e. the
// user has requested new values, the master clock has changed, or the pattern
// execution mode has changed.
{
    // First check if any timing update is needed at all:
    FXInstrumentShadow&      shadow = fx_inst_shadow();
    if (shadow.GetGlobalTimingStatus() == MSD_UPDATE_NOT_NEEDED)
        return MSD_OK;
    
    // Proceed with the update need checks and the updates themselves:
    FXPatternList* patternlist = MSDPatternList();
    if (!patternlist)
    {
    	TraceError ("No patterns have been loaded (EVm_UpdateTiming).");
    	return MSD_BAD_PARAM;
    }
    const FXPatternLoadData* patterndata = patternlist->CurPatternFile();
    const EV_Pgid&           pins = patternlist->AllUsedPins();

    // Test the pgid for FX2-32 or FXHS hardware. Fault if such hardware is detected.
    if (pins.Valid())
    {
	evTestChAttr GroupAttr = EV_CURTP->GetPinAttr (pins, EV_CURTP->GetLoadedSites());
	if ((GroupAttr.IsAttrFlagSet (evAttr_PECHS) == true) || (GroupAttr.IsAttrFlagSet (evAttr_MD32CH) == true))
	{
	    TraceError ("Invalid digital options. See transcript for additional details (EVm_UpdateTiming).");
	    ev_CreateInvalidHWError (pins);
	    return MSD_BAD_PARAM;
	}
    }

    MsdChannelIterator chanLoop(pins);
    int                      tchan, tchan2, marker;
    double                   resolution, overhead;
    EVP_ExecutionMode        exec_mode;
    // Assume DVM mode if no pattern is current, because it's less restrictive
    // for the timing:
    exec_mode = (patterndata) ? patterndata->ExecutionMode(): EVP_ExecuteDVM;
    
    // Iterate through the timesets and update the hardware:
    msd_start_block_write (chanLoop.NumSites() * pins.NumPins() *
        Num_MSD_TimeSets * 23 + // <- timing sets
	    chanLoop.NumSites() * pins.NumPins() + // <- pin modes 
        Num_MSD_PECs * (Num_MSD_TimeSets * 14 + 2)); // <- Sync Bus

    bool     per_tset_address_ok;			   
    double   sh_tset_t0_period, sh_tset_c0_period, period, sh_a0_period, tset_t0_period;
    float    drive_marker_timing[MSD_DRV_MARKER_NUM], a0_rise_timing;
    float    compare_marker_timing[MSD_CMP_MARKER_NUM];
    unsigned a0_rise_timing_ticks;
    TSetRec  *tsetrec, *tsetrec2;
    bool     emr_possible;
    for (int tset = 0; tset < patternlist->TSetListSize(); tset++) 
    {	
        // Ignore a timeset if not in use.
	    if (!(tsetrec = patternlist->GetTSetRec(tset)))
	        continue;
	    
	// Set this flag if it is a low-half tset, the upper extension tset is 
	// not used, and therefore EMR is possible.
	// An EMR timing set should not be greater that 30, because 63 is 
	// reserved for the dash and we could not use that for the extension. 
        emr_possible = (tset < MSD_MAX_TSET_COUNT/2 - 1 &&
	        !patternlist->GetTSetRec((tset + MSD_MAX_TSET_COUNT/2) % MSD_MAX_TSET_COUNT)) ?
			    true: false;
	    
	// Check if a T0 period has been defined for this timeset:
        shadow.GetTSetT0Period (tset, sh_tset_t0_period);
	    if (sh_tset_t0_period == TR_NO_FLOAT)
        {
	        char buff[256];
	        sprintf (buff, "Unknown period T0 for timing set %s (EVm_UpdateTiming).", tsetrec->Name());
            TraceError (buff);
            return MSD_BAD_PARAM;
        }

        // Get the C0 period for this timeset:
        shadow.GetTSetC0Period (tset, sh_tset_c0_period);

        // This indicates that period timeset address has not been set yet:
        per_tset_address_ok = false;
    
        // Iterate through the pins for the current timeset and update the
	    // dirty channels:
        for (chanLoop.Start(); !chanLoop.Done(); chanLoop.Next()) 
	    {
	        // Get the channel timeset shadow:
            tchan = chanLoop.Channel();
            EVm_MsdPinTS& sh_chan_tset = shadow.MsdPinTimeSets (tchan, tset);

	        // Get the period resolution and overhead for this channel:
	        shadow.GetPinClockResolution (tchan, resolution);
            if (resolution == TR_NO_FLOAT)
            {
		        char buff[256];
		        sprintf (buff, "Unknown master clock frequency for channel %d (EVm_UpdateTiming).", tchan);
                TraceError (buff);
                return MSD_BAD_PARAM;
            }
            overhead = resolution * 0x100;
	    
		    // Compute the actual T0 period. We will need it later.
		    tset_t0_period = resolution *
		    	(unsigned)(sh_tset_t0_period / resolution + 0.5);
			
		    // Check if a T0 or C0 clock has been selected for the channel:
		    MSD_TSET_CLK      sh_pin_clock;
		    MSD_SYNC_CLK_MODE sh_pin_sync_mode;
		    shadow.GetPinClock (tchan, sh_pin_clock, sh_pin_sync_mode);
            if (sh_pin_clock == TR_NO_INT)
            {
		        char buff[256];
		        sprintf (buff, "T0 or C0 clock not selected for channel %d (EVm_UpdateTiming).", tchan);
                TraceError (buff);
                return MSD_BAD_PARAM;
            }

            // Check if the T0 period needs to be updated:
		    if (sh_chan_tset.IsT0PeriodDirty())
	        {
		        // Set the period timeset address if not set yet:
		        if (!per_tset_address_ok)
		        {
		            msd_write_int (TSPERIOD_PTR, TCH(0), tset);
			        per_tset_address_ok = true;
		        }	
			
		        // Test the period:
                if (tset_t0_period > resolution * MSD_Max_Period_Word ||
		    	    tset_t0_period < ((exec_mode == EVP_ExecuteDVM ) ? MSD_Min_DVM_PER:
		    		   2*overhead))
                {
		    	    char buff[256];
		    	    sprintf (buff, "Invalid T0 period of %gs for timing set %s and channel %d (EVm_UpdateTiming).",
		    	        tset_t0_period, tsetrec->Name(), tchan);
                    TraceError (buff);
                    return MSD_BAD_PARAM;
                }
                
		        // Make sure that we are not reducing the period and leaving 
		        // EMR markers out of it, because it will cause a patgen 
		        // lockup:
	            if (tset < MSD_MAX_TSET_COUNT/2 - 1)
		        {
                    MsdChannelIterator chanLoop2(pins);
                    for (chanLoop2.Start(); !chanLoop2.Done(); chanLoop2.Next())
	            	{
	            	    // Get the channel timeset shadow:
                    	tchan2 = chanLoop2.Channel();
                    	EVm_MsdPinTS& sh_chan_tset2 = shadow.MsdPinTimeSets (tchan2, tset);

	            	    // Compute and test the drive EMR timing if used:
		    	        if (sh_chan_tset2.IsDriveValid())
                        {
		    		        for (marker = MSD_TD1; marker < MSD_DRV_MARKER_NUM; marker++)
		    		        {
		    		            drive_marker_timing[marker] = float(resolution *
		    		            (unsigned)(sh_chan_tset2.GetDriveTime(
                                    (MSD_DRV_MARKER)marker) / resolution + 0.5));
 
                                if (drive_marker_timing[marker] > MSD_Max_TG_Delay &&
                                    drive_marker_timing[marker] > tset_t0_period)
                    		    {
                                    char buff[256];
                                    sprintf (buff, "Invalid timing of %gs for drive marker %d, timing set %s, channel %d - cannot be greater than the T0 period of %gs (EVm_UpdateTiming).",
                                             drive_marker_timing[marker], marker+1, tsetrec->Name(), 
                                             tchan2, tset_t0_period);
                                    TraceError (buff);
                                    return MSD_BAD_PARAM;
                    		    }
                    		}
                        }

	            	    // Compute and test the compare EMR timing if used:
  		    	        if (sh_chan_tset2.IsCompareValid())
                        {
                            for (marker = MSD_TD1; marker < MSD_DRV_MARKER_NUM; marker++)
                            {
                                compare_marker_timing[marker] = float(resolution *
                                    (unsigned)(sh_chan_tset2.GetCompareTime(
		    	    	            (MSD_CMP_MARKER)marker) / resolution + 0.5));
 
                                if (compare_marker_timing[marker] > MSD_Max_TG_Delay &&
                                    compare_marker_timing[marker] > tset_t0_period)
                    		    {
                                    char buff[256];
                                    sprintf (buff, "Invalid timing of %gs for compare marker %d, timing set %s, channel %d - cannot be greater than the T0 period of %gs (EVm_UpdateTiming).",
                                             compare_marker_timing[marker], marker+1, 
                                             tsetrec->Name(), tchan2, tset_t0_period);
                                    TraceError (buff);
                                    return MSD_BAD_PARAM;
                    		    }
                    		}
                        }
                    } // for
                } // if
                
                // Write the period. The HWP takes care of the resolution.
                msd_write_float (TSPERIOD, TCH(tchan), float(sh_tset_t0_period));

                // Mark the shadow as clean:
                sh_chan_tset.SetT0PeriodStatus (MSD_UPDATE_NOT_NEEDED); 

                // Report a timing change to the current MSD context:
                evm_GetContext()->PeriodWSUsage(chanLoop.Pin(), tset, tset);
            }
                
            // Check if the C0 period needs to be updated:
            if (sh_pin_clock == MSD_C0_CLK && sh_chan_tset.IsC0PeriodDirty())
            {
                if (sh_tset_c0_period == TR_NO_FLOAT)
                {
	                char buff[256];
	                sprintf (buff, "Unknown period C0 for timing set %s (EVm_UpdateTiming).", tsetrec->Name());
                    TraceError (buff);
                    return MSD_BAD_PARAM;
                }

                // Set the period timeset address if not set yet:
                if (!per_tset_address_ok)
                {
                    msd_write_int (TSPERIOD_PTR, TCH(0), tset);
                    per_tset_address_ok = true;
                }	
			
                // Compute and test the period:	
                period = resolution * (unsigned)(sh_tset_c0_period / resolution + 0.5);

                if (period < overhead || 
                    period > resolution * MSD_Max_Period_Word)
                {
                    char buff[256];
                    sprintf (buff, "Invalid C0 period of %gs for timing set %s and channel %d (EVm_UpdateTiming).", 
                             period, tsetrec->Name(), tchan);
                    TraceError (buff);
                    return MSD_BAD_PARAM;
                }

                // Write the period. The HWP takes care of the resolution.	
                msd_write_float (FASCPERIOD, TCH(tchan), float(sh_tset_c0_period));

                // Mark the shadow as clean:
                sh_chan_tset.SetC0PeriodStatus (MSD_UPDATE_NOT_NEEDED); 

                // Report a timing change to the current MSD context:
                evm_GetContext()->PeriodWSUsage(chanLoop.Pin(), tset, tset);
            }

            // Check if the drive markers need to be updated:
            if (sh_chan_tset.IsDriveDirty())
	        {
                // Check if we are trying to stick a tset in the upper 
                // half and the corresponding one from the lower half is in
                // EMR mode:
	            if (tset >= MSD_MAX_TSET_COUNT/2 &&
                    (tsetrec2 = patternlist->GetTSetRec(
                        tset - MSD_MAX_TSET_COUNT/2)) != NULL)
                {
                    // Get the shadow of the lower tset:
                    EVm_MsdPinTS& sh_chan_tset2 =
                        shadow.MsdPinTimeSets (tchan, tset - MSD_MAX_TSET_COUNT/2);

                    for (marker = MSD_TD1; marker < MSD_DRV_MARKER_NUM; marker++)
                    {
                        drive_marker_timing[marker] = float(resolution * 
                            (unsigned)(sh_chan_tset2.GetDriveTime((MSD_DRV_MARKER)marker) / 
                                       resolution + 0.5));
                        
                        // Is it an EMR?
                        if (drive_marker_timing[marker] > MSD_Max_TG_Delay)
                        {
                            char buff[256];
                            sprintf (buff, "Extended timing of %gs for drive marker %d, timing set %s and channel %d impossible with so many timing sets (EVm_UpdateTiming).", 
                                     drive_marker_timing[marker], marker+1, tsetrec2->Name(), tchan);
                            TraceError (buff);
                            return MSD_BAD_PARAM;
                        }
                    }
                }

	            // Compute and test the drive timing. The GetDriveTime 
                // routine doesn't return TR_NO_FLOAT by design so no such
                // checking is necessary.
                for (marker = MSD_TD1; marker < MSD_DRV_MARKER_NUM; marker++)
                {
                    drive_marker_timing[marker] = float(resolution * 
		                (unsigned)(sh_chan_tset.GetDriveTime((MSD_DRV_MARKER)marker) / 
                                   resolution + 0.5));
                        
                    if (drive_marker_timing[marker] > MSD_Max_EMR_TG_Delay)
                    {
                        char buff[256];
                        sprintf (buff, "Invalid timing of %gs for drive marker %d, timing set %s, channel %d (EVm_UpdateTiming).", 
                                 drive_marker_timing[marker], marker+1, tsetrec->Name(), tchan);
                        TraceError (buff);
                        return MSD_BAD_PARAM;
                    }

                    // Check for extended marker mode constraints:
                    if (drive_marker_timing[marker] > MSD_Max_TG_Delay)
                    {
                        // Check for tset extension availability:
                        if (!emr_possible)
                        {
                            char buff[256];
                            sprintf (buff, "Extended timing of %gs for drive marker %d, timing set %s and channel %d impossible with so many timing sets (EVm_UpdateTiming).", 
                                     drive_marker_timing[marker], marker+1, tsetrec->Name(), tchan);
                            TraceError (buff);
                            return MSD_BAD_PARAM;
                        }
			    
                        // Make sure the EMR is not beyond the period to
                        // prevent lockups:
                        if (drive_marker_timing[marker] > tset_t0_period)
                        {
                            char buff[256];
                            sprintf (buff, "Invalid timing of %gs for drive marker %d, timing set %s, channel %d - cannot be greater than the T0 period of %gs (EVm_UpdateTiming).", 
                                     drive_marker_timing[marker], marker+1, tsetrec->Name(), 
                                     tchan, tset_t0_period);
                            TraceError (buff);
                            return MSD_BAD_PARAM;
                        }
                    }
                }
		    
                // Write the marker events and timing for data low:
                msd_write_int (FATSPTR, TCH(tchan), (tset * 2) | EVr_FATSPTR_WP);
                for (marker = MSD_TD1; marker < MSD_DRV_MARKER_NUM; marker++)
                {
                    msd_write_float (sh_chan_tset.GetDriveEvent0((MSD_DRV_MARKER)marker),
			                 TCH(tchan), drive_marker_timing[marker]);
                }

                // Write the marker events and timing for data high:
                msd_write_int (FATSPTR, TCH(tchan), ((tset * 2) + 1) | EVr_FATSPTR_WP);
                for (marker = MSD_TD1; marker < MSD_DRV_MARKER_NUM; marker++)
                {
                    msd_write_float (sh_chan_tset.GetDriveEvent1((MSD_DRV_MARKER)marker),
			                 TCH(tchan), drive_marker_timing[marker]);
                }
					 
                // Mark the drive shadow as clean:
                sh_chan_tset.SetDriveStatus (MSD_UPDATE_NOT_NEEDED); 

                // Report a timing change to the current MSD context:
                evm_GetContext()->MarkerWSUsage(chanLoop.Pin(), tset*2, tset*2 +1);
            }
		
            // Check if the compare markers need to be updated:
            if (sh_chan_tset.IsCompareDirty())
	        {
                // Check if we are trying to stick a tset in the upper 
		        // half and the corresponding one from the lower half is in
		        // EMR mode:
	            if (tset >= MSD_MAX_TSET_COUNT/2 &&
                    (tsetrec2 = patternlist->GetTSetRec(
                        tset - MSD_MAX_TSET_COUNT/2)) != NULL)
                {
                    // Get the shadow of the lower tset:
                    EVm_MsdPinTS& sh_chan_tset2 =
                        shadow.MsdPinTimeSets (tchan, tset - MSD_MAX_TSET_COUNT/2);

                    for (marker = MSD_TD1; marker < MSD_DRV_MARKER_NUM; marker++)
                    {
                        compare_marker_timing[marker] = float(resolution * 
		                    (unsigned)(sh_chan_tset2.GetCompareTime((MSD_CMP_MARKER)marker) / 
                                       resolution + 0.5));
                        
                        // Is it an EMR?
                        if (compare_marker_timing[marker] > MSD_Max_TG_Delay)
                        {
		                    char buff[256];
                            sprintf (buff, "Extended timing of %gs for compare marker %d, timing set %s and channel %d impossible with so many timing sets (EVm_UpdateTiming).", 
                                     compare_marker_timing[marker], marker+1, tsetrec2->Name(), tchan);
                            TraceError (buff);
                            return MSD_BAD_PARAM;
                        }
                    }
                }
	            // Compute and test the compare timing. The GetCompareTime 
                // routine doesn't return TR_NO_FLOAT by design so no such
                // checking is be necessary.
                for (marker = MSD_TC1; marker < MSD_CMP_MARKER_NUM; marker++)
                {
                    compare_marker_timing[marker] = float(resolution * 
		            (unsigned)(sh_chan_tset.GetCompareTime((MSD_CMP_MARKER)marker) / 
                               resolution + 0.5));
                        
                    if (compare_marker_timing[marker] > MSD_Max_EMR_TG_Delay)
                    {
                        char buff[256];
                        sprintf (buff, "Invalid timing of %gs for compare marker %d, timing set %s, channel %d (EVm_UpdateTiming).", 
                                 compare_marker_timing[marker], marker+1, tsetrec->Name(), tchan);
                        TraceError (buff);
                        return MSD_BAD_PARAM;
                    }
                        
                    // Check for extended marker mode constraints:
                    if (compare_marker_timing[marker] > MSD_Max_TG_Delay)
                    {
                        // Check for tset extension availability:
                        if (!emr_possible)
                        {
                            char buff[256];
                            sprintf (buff, "Extended timing of %gs for compare marker %d, timing set %s and channel %d impossible with so many timing sets (EVm_UpdateTiming).", 
                                     compare_marker_timing[marker], marker+1, 
                                     tsetrec->Name(), tchan);
                            TraceError (buff);
                            return MSD_BAD_PARAM;
                        }
			    
                        // Make sure the EMR is not beyond the period to
                        // prevent lockups:
                        if (compare_marker_timing[marker] > tset_t0_period)
                        {
                            char buff[256];
                            sprintf (buff, "Invalid timing of %gs for compare marker %d, timing set %s, channel %d - cannot be greater than the T0 period of %gs (EVm_UpdateTiming).", 
                                     compare_marker_timing[marker], marker+1, 
                                     tsetrec->Name(), tchan, tset_t0_period);
                            TraceError (buff);
                            return MSD_BAD_PARAM;
                        }
                    }
                }
		    
                // Write the marker events and timing for data low:
                msd_write_int (FATSPTR, TCH(tchan), (tset * 2) | EVr_FATSPTR_WP);
                for (marker = MSD_TC1; marker < MSD_CMP_MARKER_NUM; marker++)
                {
                    msd_write_float (sh_chan_tset.GetCompareEvent0((MSD_CMP_MARKER)marker),
			                 TCH(tchan), compare_marker_timing[marker]);
                }

                // Write the marker events and timing for data high:
                msd_write_int (FATSPTR, TCH(tchan), ((tset * 2) + 1) | EVr_FATSPTR_WP);
                for (marker = MSD_TC1; marker < MSD_CMP_MARKER_NUM; marker++)
                {
                    msd_write_float (sh_chan_tset.GetCompareEvent1((MSD_CMP_MARKER)marker),
			                 TCH(tchan), compare_marker_timing[marker]);
                }
					 
                // Mark the compare shadow as clean:
                sh_chan_tset.SetCompareStatus (MSD_UPDATE_NOT_NEEDED); 

                // Report a timing change to the current MSD context:
                evm_GetContext()->MarkerWSUsage(chanLoop.Pin(), tset*2, tset*2 +1);
            }
        }
    }
    		
    // Update the sync bus clock and trigger timing:
    for (int pec = 0; pec < Num_MSD_PECs; pec++) 
    {
        if (shadow.IsPECA0PeriodDirty(pec))
        {
            // We will need the first channel of the pec to identify the card:
            tchan = pec * Num_MSD_Pins_per_PEC;

            // Get the A0 period for this PEC:
            shadow.GetPECA0Period (pec, sh_a0_period);
            if (sh_a0_period == TR_NO_FLOAT)
            {
                char buff[256];
                sprintf (buff, "Unknown period A0 for pin card %d (EVm_UpdateTiming).", pec);
                TraceError (buff);
                return MSD_BAD_PARAM;
            }

            // Get the period resolution for this pec:
            shadow.GetPinClockResolution (tchan, resolution);
            if (resolution == TR_NO_FLOAT)
            {
                char buff[256];
                sprintf (buff, "Unknown master clock frequency for pin card %d (EVm_UpdateTiming).", pec);
            	TraceError (buff);
            	return MSD_BAD_PARAM;
            }

            // Compute and test the period:	
            period = resolution * (unsigned)(sh_a0_period / resolution + 0.5);

            if (period > resolution * MSD_Max_Period_Word)
            {
                char buff[256];
                sprintf (buff, "Invalid A0 period of %gs for pin card %d (EVm_UpdateTiming).", 
                         period, pec);
                TraceError (buff);
                return MSD_BAD_PARAM;
            }

            // Write the period. The floating point interface doesn't work at 
            // this point for this register. The register has an overhead of 
            // 0x100 (~5ns) so it has to be subtracted.
            msd_write_int (VXMSBCPER, TCH(tchan), 
	        (unsigned)(sh_a0_period / resolution + 0.5) - 0x100);
             
            // Put channel C of the control patgen in MSD mode:
            // msd_write_int (TGMODECTC, TCH(tchan), MSD_TGMODE);

            // Put channel C of the control patgen in sync bus mode:
            msd_write_int (VXSCMDCT, TCH(tchan), EVr_VXSCMDCT_SBUS);

            // Set the marker masks for channel C of the control patgen to
            // enable the drive markers for all alias characters:
            // msd_write_int (MSFMMCTC, TCH(tchan), EVr_MSFMMCTC);

            // Figure out the A0 timing. Starts at T0 as low and goes high at 
            // period/2, unless that's too long:
            a0_rise_timing = resolution * (unsigned)(period / 2 / resolution + 0.5);
            if (a0_rise_timing > resolution * MSD_Max_TG_Word) 
                a0_rise_timing = resolution * MSD_Max_TG_Word;
	    
            a0_rise_timing_ticks = (unsigned)(a0_rise_timing / resolution + 0.5);

            // For timing set 0 program the waveforms for the clock and the
            // trigger signal. The clock is the l/h line and the trigger is
            // the on/off line for channel C of the control patgen.
            // The PatgenCT is wired to use only timing set 0 for sync bus.

            // Set the address for the data 0 timing set:
            msd_write_int (TSPTRCTC, TCH(tchan), EVr_FATSPTR_WP);
	
            // Write the timing for data 0. The floating point interface
            // doesn't work at this point for these registers.
            msd_write_int (TGD1CTC, TCH(tchan), 0);
            msd_write_int (TGD2CTC, TCH(tchan), a0_rise_timing_ticks);
            msd_write_int (TGD3CTC, TCH(tchan), 0);
	        msd_write_int (TGD4CTC, TCH(tchan), 0);

            // Write the events for data 0:
            msd_write_int (TGD12EVCTC, TCH(tchan), EVr_TGD12EV_SBUS_DATA0);
            msd_write_int (TGD34EVCTC, TCH(tchan), EVr_TGD34EV_SBUS_DATA0);

            // Set the address for the data 1 timing set:
            msd_write_int (TSPTRCTC, TCH(tchan), 1 | EVr_FATSPTR_WP);
	
            // Write the timing for data 1:
            msd_write_int (TGD1CTC, TCH(tchan), 0);
            msd_write_int (TGD2CTC, TCH(tchan), a0_rise_timing_ticks);
	        msd_write_int (TGD3CTC, TCH(tchan), 0);
            msd_write_int (TGD4CTC, TCH(tchan), 0);

            // Write the events for data 1:
            msd_write_int (TGD12EVCTC, TCH(tchan), EVr_TGD12EV_SBUS_DATA1);
            msd_write_int (TGD34EVCTC, TCH(tchan), EVr_TGD34EV_SBUS_DATA1);

            // Report a sync bus usage to the current MSD context:
            evm_GetContext()->SyncBusUsage(tchan);
            
            // Mark the A0 shadow as clean:
            shadow.SetPECA0PeriodStatus(pec, MSD_UPDATE_NOT_NEEDED);
        }
    }
    
    // Check whether the current active site is same as the registered msfmm siteinfo.
    bool same_site = shadow.Check_msfmm_siteinfo_with_active_siteinfo ();
    // Update the drive off marker mode:
    static int drive_off_mask[] = {EVr_MSFMM_ALWAYS_DRIVE_OFF, 
                                   EVr_MSFMM_DRIVE_OFF_AT_RECEIVE};
    for (chanLoop.Start(); !chanLoop.Done(); chanLoop.Next())
	{
        // Check if the drive off marker mode needs to be updated:
        tchan = chanLoop.Channel();
        if ((shadow.IsDriveOffModeDirty(tchan)) || (same_site == false))
	    {
            // Write the marker mask:
            msd_write_int (MSFMM, TCH(tchan), 
		               drive_off_mask[shadow.GetDriveOffMode(tchan)]);

            // Report a low-speed mode change to the current MSD context:
            evm_GetContext()->LowSpeedModeUsage(chanLoop.Pin());

            // Mark the shadow as clean:
    	    shadow.SetDriveOffModeStatus (tchan, MSD_UPDATE_NOT_NEEDED);
	    }	
	}    

    // Execute the recorded register writes:
    msd_execute_block_write();		
    
    // Set the global timing update flag so that we skip all this work next time
    // if the user doesn't fiddle with the timing API:
    shadow.SetGlobalTimingStatus(MSD_UPDATE_NOT_NEEDED);
    
    return MSD_OK;
}


MSD_ETIC_API MSD_STATUS EVm_SetMasterClockReference (const MSD_MCLK_REF reference)
// Sets the reference type for the internal master clock generators.
{
    static uint32_t ref_sel_mask[] = {EVr_RCDDSCTRL_TMBD_10MHZ, 
                                      EVr_RCDDSCTRL_EXTERNAL_10MHZ};

    // Get the reference type from the shadow and see if we have to change it:
    MSD_MCLK_REF        sh_ref;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    shadow.GetMasterClockReference (sh_ref);
    if (sh_ref != reference)
    {
        // Start a register write block:
        msd_start_block_write (4);
	
	// Enable the REFCLK bus:
    EVm_EnableRefclkRiderBus(TMBD_FX_SLOT);
	 
        // Set the reference:
        msd_write_int (RCDDSCTRL, TCH(0), ref_sel_mask[reference]);

	// Set the reference on the TMBD so it's coming from the backplan:
 	msd_write_int (TMMUXSEL, TCH(0), EVr_TMMUXSEL_BACKPLANE_10MHZ);

	// Disable the REFCLK bus to keep it quiet at the rider card:
    EVm_DisableRefclkRiderBus (TMBD_FX_SLOT);
	
        // Execute the recorded register writes:
        msd_execute_block_write();		

        // Update the shadow:
	shadow.SetMasterClockReference (reference);
    }

    return MSD_OK;
}


MSD_ETIC_API MSD_STATUS EVm_SetMasterClock (const MSD_MCLK mclk, 
                                            const double frequency, 
					    const MSD_MCLK_SRC source)
// Sets the frequency and the source for the specified master clock.
{
    double              sh_freq, actual_freq; 
    MSD_MCLK            sh_clock;
    MSD_MCLK_SRC        sh_src;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    static int          source_mask[MSD_MCLK_NUM][MSD_MCLK_REF_NUM] = 
                            {EVr_TMMUXSEL_CLK0_LOCAL, EVr_TMMUXSEL_CLK0_PTS,
                             EVr_TMMUXSEL_CLK1_LOCAL, EVr_TMMUXSEL_CLK1_PTS};
    static reg_names    per_reg[MSD_MCLK_NUM] = {BASE_PER, BASE_PER_2};

    // Test for invalid arguments:
    if (frequency < MSD_MCLK_Min_Freq || frequency > MSD_MCLK_Max_Freq)
    {
        TraceError ("Invalid frequency passed (EVm_SetMasterClock).");
        return MSD_BAD_PARAM;
    }

    // Round up the frequency if internally generated:
    actual_freq = (source == MSD_MCLK_INTERNAL) ? 
                   (unsigned)(frequency / MSD_MCLK_Resolution + 0.5) * 
                   MSD_MCLK_Resolution : frequency;
		
    // Get the frequency and the source from the shadow:
    shadow.GetMasterClock (mclk, sh_freq, sh_src);

    // Update the frequency if necessary. Don't use a block write, because the
    // BASE_PER register callback will not be invoked.
    if (source == MSD_MCLK_INTERNAL && 
        (actual_freq != sh_freq || sh_src != MSD_MCLK_INTERNAL))
    {
        // Update the base period:
	msd_write_int (per_reg[mclk], TCH(0), 
            (int)((MSD_MCLK_Max_Freq - actual_freq) / MSD_BASE_PER_Tick + 0.5));

        // Report a timing change to the current MSD context:
        evm_GetContext()->PeriodWSUsage(EV_Pgid::NIL, 0, 0);
    }

    // Mark the timing as dirty if necessary:
    if (actual_freq != sh_freq)
    {
        // Get the number of used timing sets:
	int tset_num = (MSDPatternList())->TSetListSize();

        // Mark the dependent channels' T0/C0 period sets as dirty:
        for (int pec = 0; pec < Num_MSD_PECs; pec++) 
	{   
	    // Check if the pin card is connected to this master clock and if so,
	    // mark the dependent T0/C0 period sets as dirty:
            shadow.GetPECClock (pec, sh_clock);	    
	    if (mclk == sh_clock)
                for (int chan = pec * Num_MSD_Pins_per_PEC; 
		         chan < (pec + 1) * Num_MSD_Pins_per_PEC; chan++) 
                    for (int tset = 0; tset < tset_num; tset++) 
	            {    
                        EVm_MsdPinTS& sh_tset = 
			    shadow.MsdPinTimeSets (chan, tset);
                        sh_tset.SetT0PeriodStatus (MSD_UPDATE_NEEDED);			    
                        sh_tset.SetC0PeriodStatus (MSD_UPDATE_NEEDED);			    
	            }   
	}   

        // Set the global timing update flag:
        shadow.SetGlobalTimingStatus(MSD_UPDATE_NEEDED);
    }

    // Update the source if necessary:
    if (source != sh_src)
	msd_write_int (TMMUXSEL, TCH(0), source_mask[mclk][source]);
    
    // Save the settings into the shadow:
    (fx_inst_shadow()).SetMasterClock (mclk, actual_freq, source);

    // Enable the master clock if disabled.
    return EVm_EnableMasterClock (mclk);
}


MSD_ETIC_API MSD_STATUS EVm_EnableMasterClock (const MSD_MCLK mclk)
// Enables the given master clock.
{
    FXInstrumentShadow& shadow = fx_inst_shadow();
    double              frequency, other_frequency;
    MSD_MCLK_SRC        source, other_source;    
    MSD_MCLK            other_mclk = (mclk == MSD_MCLK0) ? MSD_MCLK1: MSD_MCLK0;
    static int          pts_enable_mask[] = {EVr_TMMUXSEL_PTS0_ENABLE, 
                                             EVr_TMMUXSEL_PTS1_ENABLE};
    static int          dds_enable_mask[] = {EVr_RCENABLE_DDS0_ENABLE, 
                                             EVr_RCENABLE_DDS1_ENABLE};
    static int          rc_enable_mask[] = {EVr_RCENABLE_CLK0_ENABLE, 
                                            EVr_RCENABLE_CLK1_ENABLE};
    
    // Check if the frequency has been set:
    shadow.GetMasterClock (mclk, frequency, source);
    if (frequency == TR_NO_FLOAT)
    {
        TraceError ("Master clock frequency not set (EVm_EnableMasterClock).");
        return MSD_BAD_PARAM;
    }
    
    // Get the other clock's shadow data:
    shadow.GetMasterClock (other_mclk, other_frequency, other_source);

    // Check if we need to update the hardware and do it if necessary:
    if (source == MSD_MCLK_EXTERNAL)
    {
        // We are running from PTS.
        // Bail out if enabled already:
        if (shadow.IsExternalMasterClockEnabled(mclk))
            return MSD_OK;
	
        // Update the hardware:
	msd_write_int (TMMUXSEL, TCH(0), pts_enable_mask[mclk]);

        // Update the shadow:
	shadow.SetExternalMasterClockEnable (mclk, true);
    }
    else	
    {
        // We are running from the REFCLK rider board.
        // Bail out if enabled already:
        if (shadow.IsInternalMasterClockEnabled(mclk))
            return MSD_OK;

        // Start a register write block:
        msd_start_block_write (4);
	
	// Enable the REFCLK bus:
    EVm_EnableRefclkRiderBus(TMBD_FX_SLOT);
	 
	// Enable the REFCLK.
	msd_write_int (RCENABLE, TCH(0), dds_enable_mask[mclk]);
	msd_write_int (RCENABLE, TCH(0), rc_enable_mask[mclk]);

	// Disable the REFCLK bus to keep it quiet at the rider card:
    EVm_DisableRefclkRiderBus (TMBD_FX_SLOT);
	
        // Execute the recorded register writes:
        msd_execute_block_write();		

        // Update the shadow:
	shadow.SetInternalMasterClockEnable (mclk, true);
    }
    
    return MSD_OK;
}

//functions to enable and disable rider card bus
MSD_ETIC_API MSD_STATUS EVm_EnableRefclkRiderBus (int slot)
{
    if(17 == slot)
        msd_write_int (TMBUSENB, TCH(0), EVr_TMBUSENB_REFCLK_ENABLE);
    return MSD_OK;                        
}


MSD_ETIC_API MSD_STATUS EVm_DisableRefclkRiderBus (int slot)
{
    if(17 == slot)
        msd_write_int (TMBUSENB, TCH(0), EVr_TMBUSENB_REFCLK_DISABLE);
    return MSD_OK;               
}

