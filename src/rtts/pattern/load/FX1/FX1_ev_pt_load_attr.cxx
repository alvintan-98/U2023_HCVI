/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:     FX1/FX1_ev_pt_load_attr.cxx

    Created:  Niraj Rangwala,  Date 12-09-2004

    Purpose: RTTS routine for ev_PT_load_attr. This routine is used to load the
	WCM and TSSM memories using the waveform Attribute information. The routine
	is designed to create code written to the tester in a form most efficient
	for a stored state generation. This is why performance is not the highest
	proiority in the code.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */
#include "rtts_stubs.h"
#include "reg_exceptions.h"
#include <ev_stored_state.h>
#if !defined(EVX_TYPES_HXX)
#endif
#ifndef VIRTARRAY_HXX
#endif
#include <tpa_stage3.h>

/********************************************************************************/
/* FX1 RTTS                                                                     */
/********************************************************************************/

#include <Vx6_Attr.hxx>

#include <dev/PinSupport.h>

typedef Vx6_Attr FX1_Attr;
extern void GetPemodeCacheUpdateValues (int32 old_PEMODE_value, int32 &value, int32 &restored_cached_PEMODE_value);	// Defined in ex_SWFFX.cxx

static std::map<int, std::map<int, std::set<int> > > SimPemodeCache;

void ev_PT_exec_pinmode_ss(int ssid)
{
    ev_ss_execute(ssid);
    if (tr_sp->hwp_to_reg_sim) {
        std::map<int, std::map<int, std::set<int> > >::iterator it1 = SimPemodeCache.find(ssid);
        if (it1 != SimPemodeCache.end()) {
            for (std::map<int, std::set<int> >::iterator it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2)
                for (std::set<int>::iterator it3 = it2 -> second.begin(); it3 != it2 -> second.end(); ++it3)
                    evReg.Write(PEMODE, *it3, it2 -> first);
        }
    }
}

void ev_PT_reset_care_pins()
{
    if (tr_sp->hwp_to_reg_sim) {
        for (int ii = 0; ii < (PINS_PER_TPA / PINS_PER_PE); ii++)
            evReg.Write(FAPFM, ii * PINS_PER_PE, 0xAAAAAAAA);
    }
    else {
        evReg.Write(CBALL, 0, 3);
        evReg.Write(FAPFM, 0, 0xAAAAAAAA);                  // enable all pins
        evReg.Write(CBALL, 0, 2);
    }
}

void ev_PT_set_care_pins(const utl_IPinML &ipins)
{
    if (tr_sp->hwp_to_reg_sim) {
        for (int ii = 0; ii < (PINS_PER_TPA / PINS_PER_PE); ii++)
            evReg.Write(FAPFM, ii * PINS_PER_PE, 0xFFFFFFFF);
    }
    else {
        evReg.Write(CBALL, 0, 3);
        evReg.Write(FAPFM, 0, 0xFFFFFFFF);                  // disable all pins
        evReg.Write(CBALL, 0, 2);
    }
    static int32 PFMVals[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_FARM];
    memset(PFMVals, char(0), sizeof(PFMVals));
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
	int inst = (*it1).GetInstance();
        if ((inst >= 0) && (inst < MAX_TESTER_PINS))
            PFMVals[inst / PINS_PER_FARM] |= (0x2 << ((inst & 0xF) * 2));
    }
    for (int ii = 0; ii < MAX_TESTER_PINS/PINS_PER_FARM; ii++)
        if (PFMVals[ii] != 0)
            evReg.Write(FAPFM, ii * PINS_PER_FARM, PFMVals[ii]);
}

void 
ev_PT_load_attr (int32 num_pins, int32 all_pins, int32 pins_under_test, int32 * mask, int32 m_words, int32 * data, int32 d_words, int32 site, int *ssids, int32 num_ssid, int32 cmp_off_with_CmpDiffFromPinModes, int32 wfc_pins, int32 wfcls_pins)
{

    RTTS_TRACE13 (EV_PT_LOAD_ATTR, "ev_PT_load_attr (%d, %d, %d, 0x%X, %d, 0x%X, %d, %d, 0x%X, %d, %d, %d, %d)",
		 num_pins, all_pins, pins_under_test, mask, m_words, data, d_words, site, ssids, num_ssid, cmp_off_with_CmpDiffFromPinModes, wfc_pins, wfcls_pins);
    int32 cmp_off = cmp_off_with_CmpDiffFromPinModes & ~EVr_EV_PT_LOAD_ATTR_CMPDIFF_MASK;
    bool CmpDiffFromPinModes = ((cmp_off_with_CmpDiffFromPinModes & EVr_EV_PT_LOAD_ATTR_CMPDIFF_MASK) != 0) ? true : false;
    ev_PackedSiteInfo &LastActiveSites = GlobalSectionInfo.GetActiveSectionLastActiveSites();  /* Get LastActiveSites for the active section (AS) */
    int ii = 0;
    if(num_ssid > 0) {
	RTTS_TRACE0 (EV_PT_LOAD_ATTR, "Caching SSids");
	EV_ASSERT2 (num_ssid == (ev_MaxSite + 1) * 3,
		"Number of SSids mismatched in ev_PT_load_attr(); expect %d - got %d", (ev_MaxSite + 1) * 3, num_ssid);

	ev_PT_section_ssid& AS_ssid = GlobalSectionInfo.GetActiveSectionSSID(); /* Operate on the ssids for active section */
	int32 *EV_PT_drv_ssids = AS_ssid.EV_PT_drv_ssids;
	int32 *EV_PT_cmp_ssids = AS_ssid.EV_PT_cmp_ssids;
	int32 *EV_PT_cmp_off_ssids = AS_ssid.EV_PT_cmp_off_ssids;

	// Check whether the call is made for MSD context (all_pins == -4), PatSetup context (all_pins == -2, -3) or PSeq (all_pins == WidId of WFCompiler)
	if (all_pins == -4) {
	    AS_ssid.DigitalControllerType = ev_Dig_MSD;
	    // For the MSD, reset the ssids for use by PatternExec/CaptureTool/PatternDebugTool when Site Enable/Disable is detected
	    (void) memset (EV_PT_drv_ssids,     ssids[0], (ev_MaxSite + 1) * sizeof (int32));
	    (void) memset (EV_PT_cmp_ssids,     ssids[0], (ev_MaxSite + 1) * sizeof (int32));
	    (void) memset (EV_PT_cmp_off_ssids, ssids[0], (ev_MaxSite + 1) * sizeof (int32));
	} // if (all_pins == -4)
	else if ((all_pins == -2) || (all_pins == -3)) {
	    AS_ssid.DigitalControllerType = ev_Dig_PatSetup;
	    // For the PatSetup, copy the ssids for use by PatternExec when Site Enable/Disable is detected
	    (void) memcpy (EV_PT_drv_ssids, ssids, (ev_MaxSite + 1) * sizeof (int32));
	    (void) memcpy (EV_PT_cmp_ssids, &ssids[(ev_MaxSite + 1)], (ev_MaxSite + 1) * sizeof (int32));
	    (void) memcpy (EV_PT_cmp_off_ssids, &ssids[2 * (ev_MaxSite + 1)], (ev_MaxSite + 1) * sizeof (int32));
	    if (all_pins == -2) {
		// Update the LastActiveSites, as we have executed the Drv/Cmp/CmpOff Low-speed stored state
		int the_site = 0;
		ev_PackedSiteInfo &ActiveSites = cxt -> ActiveSites;
		ev_PackedSiteInfo &LoadedSites = cxt -> LoadedSites;
		ev_SiteIterator Iter (LoadedSites);
		for (the_site = Iter.Start (); !Iter.Done (); the_site = Iter.Next ()) {
                    if (EV_PT_drv_ssids[the_site] != EV_SS_ID_INVALID)
                        ev_ss_execute (EV_PT_drv_ssids[the_site]);
                    if (ActiveSites.IsSiteSet(the_site)) {
                        if (EV_PT_cmp_ssids[the_site] != EV_SS_ID_INVALID)
                            ev_ss_execute (EV_PT_cmp_ssids[the_site]);
                    }
                    else if (EV_PT_cmp_off_ssids[the_site] != EV_SS_ID_INVALID)
                        ev_ss_execute (EV_PT_cmp_off_ssids[the_site]);
		}
		LastActiveSites = ActiveSites;
		// For the PatSetup, as context change was detected, clear the cache
		ev_PT_PinModeMask_reset ();
		ev_PT_UserMask_reset ();
		ev_PT_DproPinMask_reset_all ();
		/* Setup the FX2-DVM Fails cache for active section */
		ev_PT_fx2_dvm_fail_info &fx2_dvm_fail_info = GlobalSectionInfo.GetFx2DvmFailCheckInfo ();
		fx2_dvm_fail_info.SetDvmFailPins (pins_under_test);
	    } // if (all_pins == -2)
	} // if ((all_pins == -2) || ...)
	else {
	    AS_ssid.DigitalControllerType = ev_Dig_VLSI;
	    boolean OldPSeq = boolean ((ssids[1] != EV_SS_ID_INVALID) && (ssids[1] == EV_PT_drv_ssids[1]));
	    ev_PackedSiteInfo ActiveSites = cxt -> ActiveSites;
	    if (OldPSeq) {
		/* disable all LastActiveSites that are not in ActiveSites */
		ev_PackedSiteInfo SetInactiveSites = LastActiveSites &= ~ActiveSites;
		ev_SiteIterator Iter2 (SetInactiveSites);
		int the_site = 0;
		for (the_site = Iter2.Start (); !Iter2.Done (); the_site = Iter2.Next ()) {
		    if (EV_PT_cmp_off_ssids[the_site] != EV_SS_ID_INVALID)
			ev_ss_execute (EV_PT_cmp_off_ssids[the_site]);
		}
		if (TR_DEBUG (EV_PT_LOAD_ATTR, BIT_0, 0)) {
		    fprintf (stderr, "Dump of ActiveSites");
		    ActiveSites.DebugDump ();
		    fprintf (stderr, "Dump of SetInactiveSites");
		    SetInactiveSites.DebugDump ();
		}
		/* enable all ActiveSites */
		ev_SiteIterator Iter (ActiveSites);
		for (the_site = Iter.Start (); !Iter.Done (); the_site = Iter.Next ()) {
		    if (EV_PT_drv_ssids[the_site] != EV_SS_ID_INVALID)
			ev_ss_execute (EV_PT_drv_ssids[the_site]);
		    if (EV_PT_cmp_ssids[the_site] != EV_SS_ID_INVALID)
			ev_ss_execute (EV_PT_cmp_ssids[the_site]);
		}
	    } else {
		(void) memcpy (EV_PT_drv_ssids, ssids, (ev_MaxSite + 1) * sizeof (int32));
		(void) memcpy (EV_PT_cmp_ssids, &ssids[(ev_MaxSite + 1)], (ev_MaxSite + 1) * sizeof (int32));
		(void) memcpy (EV_PT_cmp_off_ssids, &ssids[2 * (ev_MaxSite + 1)], (ev_MaxSite + 1) * sizeof (int32));
	    }
	    // Update the LastActiveSites, as we have executed the Drv/Cmp/CmpOff Low-speed stored state
	    LastActiveSites = ActiveSites;
	    if (TR_DEBUG (EV_PT_LOAD_ATTR, BIT_0, 0)) {
		fprintf (stderr, "Drive SSid = ");
		for ( ii = 0; ii <= ev_MaxSite; ii++)
		    fprintf (stderr, " %d ", EV_PT_drv_ssids[ii]);
		fprintf (stderr, "\nCompare SSid = ");
		for (ii = 0; ii <= ev_MaxSite; ii++)
		    fprintf (stderr, " %d ", EV_PT_cmp_ssids[ii]);
		fprintf (stderr, "\n");
		fprintf (stderr, "\nCompare Off SSid = ");
		for (ii = 0; ii <= ev_MaxSite; ii++)
		    fprintf (stderr, " %d ", EV_PT_cmp_off_ssids[ii]);
		fprintf (stderr, "\n");
		fprintf (stderr, "Dump of LastActiveSites");
		LastActiveSites.DebugDump ();
	    }
	    // Clear the exception cache
	    ev_PT_PinModeMask_reset ();
	    ev_PT_UserMask_reset ();
	    ev_PT_DproPinMask_reset_all();
	    if (all_pins >= 0)
		cxt -> MapHolder.SetWFCNum (all_pins);
	} // else part of if (all_pins == -2)
	return;
    }
    else if (num_ssid == -1) {
	// Do everything that of upper block (num_ssid > 0) does minus the StoredState stuff.
	LastActiveSites = cxt -> ActiveSites;
	ev_PT_PinModeMask_reset ();
	ev_PT_UserMask_reset ();
        ev_PT_DproPinMask_reset_all();
	if (all_pins >= 0)
	    cxt -> MapHolder.SetWFCNum (all_pins);
	return;
    }

    EV_ASSERT2 (m_words == (sizeof (FX1_Attr) / sizeof (int32)),
		"Mask missing from ev_PT_load_attr() expect size of %d - got %d",
		sizeof (FX1_Attr) / sizeof (int32), m_words);
    EV_ASSERT0 (mask != NULL, "NULL mask field passed to ev_PT_load_attr ()");
    FX1_Attr masks ((unsigned32) mask[0], (unsigned32) mask[1],(unsigned32) mask[2], (unsigned32) mask[3]);
    TR_DEBUG1 (EV_PT_LOAD_ATTR, BIT_1, 0, "Mask Attribute = %s", masks.id ());

    int32 t_pin;
    if (masks.VAttrType () && ((masks.AttrType () == AttrNorm) || (masks.AttrType () == AttrMSD))) {
	FX1_Attr *attrs = (FX1_Attr *) data;

	if (masks.Complete (AttrDrvLoSpeed)) {
	    TR_DEBUG1 (EV_PT_LOAD_ATTR, BIT_6, 0, "***** Writing Drive Low Speed Setup (Site = %d) *****", site);
            unsigned32 Tgmode[MAX_TESTER_PINS_ARRAYSIZE];		// TGMODE is a FMT001 register
            memset ((char *) Tgmode, (char) 0, MAX_TESTER_PINS_ARRAYSIZE * sizeof (unsigned32));
            unsigned32 Fafmtmd[MAX_TESTER_PINS_ARRAYSIZE];		// FAFMTMD is a FMT001 register
            memset ((char *) Fafmtmd, (char) 0, MAX_TESTER_PINS_ARRAYSIZE * sizeof (unsigned32));
            unsigned32 Vxscmd[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI];// VXSCMD is a FMT004 register
            memset ((char *) Vxscmd, (char) 0, (MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI) * sizeof (unsigned32));
            unsigned32 Pemode[MAX_TESTER_PINS_ARRAYSIZE];		// PEMODE is a FMT001 register
            memset ((char *) Pemode, (char) 0, MAX_TESTER_PINS_ARRAYSIZE * sizeof (unsigned32));
            unsigned32 Pstmux[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI];// PSTMUX is a FMT004 register
            memset ((char *) Pstmux, (char) 0, (MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PATI) * sizeof (unsigned32));
            unsigned32 DclcrDiff[MAX_TESTER_PINS_ARRAYSIZE];		// DCLCR (for Diff control) is a FMT001 register
            memset ((char *) DclcrDiff, (char) 0, MAX_TESTER_PINS_ARRAYSIZE * sizeof (unsigned32));

	    /* 
	     * This code is order dependent. We also need to separate TH vs. MainFrame registers
	     * for stored state performance reasons.  So, TGMODE, FAFMTMD and VXSCMD are all
	     * cached and written to after PEMODE/DCLCR.
	     * Note : HELP, This comment needs to be written after FX1 code is ported to state the fact.
	     */
	       
	    for (ii = 0; ii < num_pins; ii++) {
		if (attrs[ii].VAttrType () && ((attrs[ii].AttrType () == AttrNorm) || (attrs[ii].AttrType () == AttrMSD))) {
		    evPin load_pin ((EV_Pgid)(ii));
		    t_pin = load_pin.MapToTestCh (site);
		    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {

			// Take care of Low speed Drive On/Off and Drive data (Low/High)
			Fafmtmd[t_pin] = attrs[ii].FafmtmdDrv ();

			// Take Care of Drive and Compare Mux.
			// Don't worry about even/odd tester channels.
			// Code below will transfer the Mux from even to odd tester channel.
			Tgmode[t_pin] = attrs[ii].Tgmode (t_pin);

			// Take Care of Drive and Compare Differential.
			// Don't worry about even/odd tester channels.
			// Code below will transfer the Diff from odd to even tester channel.
			DclcrDiff[t_pin] = attrs[ii].DclcrDiffWithCmpDiff (t_pin, CmpDiffFromPinModes);
			// Update the Compare Diffential Mode cache based on the Attribute definition
			if (CmpDiffFromPinModes == true) {
			    tpa_dpr->SetCachedCmpDiffMode (t_pin, ((attrs[ii].VCmpDiffMode () == true) ? attrs[ii].CmpDiffMode () : 0));
			} // if (CmpDiffFromPinModes == true)

			// Get the sync clock information & store it in buffer.
			Vxscmd[t_pin / PINS_PER_PATI] |= attrs[ii].Vxscmd (t_pin);

			// Get the QuadMux information & store it in buffer.
			Pstmux[t_pin / PINS_PER_PATI] |= attrs[ii].Pstmux (t_pin);

			// Program the load mode
			Pemode[t_pin] = attrs[ii].Pemode ();

 			// Program the HVtt bit of the Pin Electronics DCL Control Register
			// Don't set the other bits, they will be controlled through the PEMODE pseudo register
			// 			int Dclcr_HV = attrs[ii].Dclcr () & (EVr_DCLCR_HV_WP_MASK | EVr_DCLCR_HV_DATA_MASK);
			// 			evReg.Write (DCLCR, t_pin, Dclcr_HV);

			TR_DEBUG6 (EV_PT_LOAD_ATTR, BIT_6, 0, "   pin %3d (%3d), PEMODE = 0x%08X, VXSCMD = 0x%08X, TGMODE = 0x%08X, FAFMTMD = 0x%08X",
				   ii, t_pin, Pemode[t_pin], Vxscmd[t_pin / PINS_PER_PATI], Tgmode[t_pin], Fafmtmd[t_pin]);
		    }
		}
	    }

	    // loop through Tgmode buffer & program all tester channels
	    for (ii = 0; ii < MAX_TESTER_PINS; ii++) {
		if (Tgmode[ii] != 0) {
		    /*
		     * Only setup the odd channel for mux mode. However, PWT user model requires 
		     * mux intention on either even or odd channels, so transfer the mux bits from
		     * the even channel to the odd channel.
		     */
		    if (((ii & 0x1) == 0) && (Tgmode[ii] & 0x00700000)) {
			Tgmode[ii + 1] |= (Tgmode[ii] & 0x00700000);
		    }
		    evReg.Write (TGMODE, ii, Tgmode[ii]);
		    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (TGMODE, %3d, 0x%08x)", ii, Tgmode[ii]);
		}
		if (((ii & 0x1) == 0) && ((DclcrDiff[ii] != 0) || (DclcrDiff[ii + 1] != 0))) {
		    /*
		     * Only setup the even channel for differential mode. However, PWT user model requires 
		     * diff intention on either even and/or odd channels, so transfer the diff bits from
		     * the odd channel to the even channel.
		     */
		    evReg.Write (DCLCR, ii, DclcrDiff[ii] | DclcrDiff[ii + 1]);
		    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (DCLCR, %3d, 0x%08x)", ii, DclcrDiff[ii] | DclcrDiff[ii + 1]);
		}
	    }

	    // loop through Vxscmd, Pstmux buffer & program all tester channels (in sets of PINS_PER_PATI)
	    for (ii = 0; ii < MAX_TESTER_PINS; ii += PINS_PER_PATI) {
		if (Vxscmd[ii / PINS_PER_PATI]) {
		    evReg.Write (VXSCMD, ii, Vxscmd[ii / PINS_PER_PATI]);
		    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (VXSCMD, %3d, 0x%08x)", ii, Vxscmd[ii / PINS_PER_PATI]);
		}
		if (Pstmux[ii / PINS_PER_PATI]) {
		    evReg.Write (PSTMUX, ii, Pstmux[ii / PINS_PER_PATI]);
		    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (PSTMUX, %3d, 0x%08x)", ii, Pstmux[ii / PINS_PER_PATI]);
		}
	    }

	    // Moved out as separate loop going from higher tester channel to lower
	    // in order to program the Odd tester channel first and program the
	    // associated even tester channel second. This will ensure that under
	    // all circumstances the Off to On transition on even tester channel
	    // clears the latch. (to ensure Mux Differential mode works)
	    // Note : Not needed for FX1, but kept the same for compatibility reason.
	    for (ii = MAX_TESTER_PINS - 1; ii >= 0; ii--) {
		if (Fafmtmd[ii]) {
		    // Cache the FafmtmdDrv () setting for PEMODE : Normal restore operation
		    evReg.Write (FAFMTMD, ii, (EVr_FAFMTMD_PSEQ_CACHE_UPDATE | Fafmtmd[ii]));
		    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (FAFMTMD, %3d, 0x%08x)", ii, (EVr_FAFMTMD_PSEQ_CACHE_UPDATE | Fafmtmd[ii]));
		}
	    }

	    // loop through Pemode buffer & program all tester channels
	    // Note : Kept after FAFMTMD, so as it can update the FAFMTMD cache properly (if needed)
	    for (ii = 0; ii < MAX_TESTER_PINS; ii++) {
		if (Pemode[ii] != 0) {
		    evReg.Write (PEMODE, ii, Pemode[ii]);
		    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (PEMODE, %3d, 0x%08x)", ii, Pemode[ii]);
		}
	    }
            if ((tr_sp -> hwp_to_reg_sim) && (Current_SS_Open != NULL)) {		// need PEMODE cache updated in simulate mode
                int ssid = Current_SS_Open -> ID();
                if (ssid >= 0) {
                    std::map<int, std::set<int> > &rec = SimPemodeCache[ssid];
                    rec.clear();
	            for (ii = 0; ii < MAX_TESTER_PINS; ii++)
		        if (Pemode[ii] != 0)
                            rec[Pemode[ii]].insert(ii);
                }
            }
	}
	
	if (masks.Complete (AttrCmpLoSpeed)) {
	    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_6, 0, "***** Writing Compare Low Speed Setup (Site = %d, cmp_off = %d) *****", site, cmp_off);
            unsigned32 Setup_VD6SEL[MAX_TESTER_PINS_ARRAYSIZE];		// SETUP (for VD6SEL control) is a FMT001 register
            memset ((char *) Setup_VD6SEL, (char) 0, MAX_TESTER_PINS_ARRAYSIZE * sizeof (unsigned32));
	    //boolean ValidSetup = TRUE;
	    if (EV_ValidGroup (cxt -> init_dcl_pins)) {
		VIntArray ValidWFCompilerHighSpeedTCh (FALSE, 16); // indexed by tester channel. Contains TRUE if tester channel is a valid HighSpeed WFCompiler pin, else FALSE
		VIntArray ValidMSDHighSpeedPins (FALSE, 16, 1024); // indexed by Pin Pgid. Contains TRUE if Pin Pgid is a valid MSD TimingResolver pin, else FALSE
		VIntArray MSDHighSpeedMask (EVr_MSFMM_DRIVE_OFF_AT_RECEIVE, 16, 1024); // indexed by Pin Pgid. Contains MSFMM mask, if Pin Pgid is a valid MSD TimingResolver pin
		for (ii = 0; ii < num_pins; ii++) {
		    if (attrs[ii].VAttrType ()) {
			evPin load_pin ((EV_Pgid)(ii));
			t_pin = load_pin.MapToTestCh (site);
			if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
			    if (attrs[ii].AttrType () == AttrMSD) {
				ValidMSDHighSpeedPins[t_pin] = TRUE;
				MSDHighSpeedMask[t_pin] = attrs[ii].Msfmm (t_pin);
			    }
			    if (attrs[ii].VMuxMode () && (attrs[ii].MuxMode () == Vx6_Attr::QuadMuxed)) {
				unsigned32 Setup_VD6SEL_value = attrs[ii].Setup (t_pin) & 0x01800000;
				Setup_VD6SEL[t_pin] = Setup_VD6SEL_value;
			    }
			    if (attrs[ii].AttrType () == AttrNorm) {
				// Under the VLSI (32 TCH mode), we need to set the SETUP.VD6SEL = 10 : VD[6:3]  PTSA[3:0] for PTSA to have effect on marker timeset
				unsigned32 Setup_VD6SEL_value = attrs[ii].Setup (t_pin) & 0x01800000;
				Setup_VD6SEL[t_pin] = Setup_VD6SEL_value;
			    }
			}
		    }
		}
		int num_valid_wfcompiler_highspeed_tch = 0;
		if ((!cmp_off) && (EV_ValidGroup (wfc_pins))) {
		    ValidWFCompilerHighSpeedTCh.PreSize (1024);
		    TPAPinIterator WFCPinsIter (wfc_pins);
		    int wfc_pin = TR_NULL_PIN;
		    while ((wfc_pin = WFCPinsIter.Next ()) != TR_NULL_PIN) {
			evPin wfc_load_pin ((EV_Pgid)wfc_pin);
			t_pin = wfc_load_pin.MapToTestCh (site);
			// Add the WFCompiler pins tester channel (which includes the HighSpeed + LowSpeed WFCompiler pins tester channel)
			ValidWFCompilerHighSpeedTCh[t_pin] = TRUE;
			num_valid_wfcompiler_highspeed_tch++;
		    }
		    if (EV_ValidGroup (wfcls_pins)) {
			TPAPinIterator WFCLSPinsIter (wfcls_pins);
			int wfcls_pin = TR_NULL_PIN;
			while ((wfcls_pin = WFCLSPinsIter.Next ()) != TR_NULL_PIN) {
			    evPin wfcls_load_pin ((EV_Pgid)wfcls_pin);
			    t_pin = wfcls_load_pin.MapToTestCh (site);
			    // Remove the LowSpeed WFCompiler pins tester channel (leaving only HighSpeed WFCompiler pins tester channel)
			    ValidWFCompilerHighSpeedTCh[t_pin] = FALSE;
			    num_valid_wfcompiler_highspeed_tch--;
			}
		    }
		}
		TPAPinIterator DclPinsIter (cxt -> init_dcl_pins);
		int dcl_pin = TR_NULL_PIN;
		bool msd_mode = (masks.VAttrType () && (masks.AttrType () == AttrMSD)) ? true : false;

		while ((dcl_pin = DclPinsIter.Next ()) != TR_NULL_PIN) {
		    evPin DclPin ((EV_Pgid) dcl_pin);
		    t_pin = DclPin.MapToTestCh (site);
		    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
			if (!cmp_off) {
			    // Make sure the t_pin is part of WFCompiler HighSpeed pins tester channel
			    // Note: Added extra check of (num_valid_wfcompiler_highspeed_tch == 0) for ensuring that,
			    //       if by mistake there are no valid WFCompiler pins, it uses init_dcl_pins to enable (as in old logic).
			    if ((ValidWFCompilerHighSpeedTCh[t_pin] == TRUE) || (num_valid_wfcompiler_highspeed_tch == 0)) {
				// For enabled site pin, reenable its TG's by switching to lower 64 markers (used by VLSI mode)
				evReg.Write (SETUP, t_pin, (0x02000000 | Setup_VD6SEL[t_pin]));
				TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_31, 0, "Enabling tester channel : %3d for site : %d (Valid Compiler Pin)", t_pin, site);
				TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (SETUP, %3d, 0x%08x)", t_pin, 0x02000000);
				if (ValidMSDHighSpeedPins[t_pin] == TRUE) {
				    int t_pin_fsfmm = MSDHighSpeedMask[t_pin];
				    evReg.Write (MSFMM, t_pin, t_pin_fsfmm);
				    TR_DEBUG3 (EV_PT_LOAD_ATTR, BIT_31, 0, "Setting tester channel MSD mask of 0x%08x : %3d for site : %d", t_pin_fsfmm, t_pin, site);
				    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (MSFMM, %3d, 0x%08x)", t_pin, t_pin_fsfmm);
				} // if (ValidMSDHighSpeedPins[t_pin] == TRUE)
			    } // if ((ValidWFCompilerHighSpeedPins[dcl_pin] == TRUE) || ...)
			    else if (cxt -> GetSiteManager().IsSharedChannel(t_pin) == false) {
				// For enabled site pin as its not part of HighSpeed WFCompiler pins, disable its TG's by switching to upper 64 markers (pre-programmed to NO-ACTION) to avoid the PATGEN lockup
				evReg.Write (SETUP, t_pin, 0x03800000);
				TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_31, 0, "Disabling tester channel : %3d for site : %d (Invalid Compiler Pin)", t_pin, site);
				TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (SETUP, %3d, 0x%08x)", t_pin, 0x03800000);
				if (msd_mode == true) {
				    evReg.Write (MSFMM, t_pin, 0xFFFFFFFF);
				    TR_DEBUG3 (EV_PT_LOAD_ATTR, BIT_31, 0, "Setting tester channel MSD mask of 0x%08x : %3d for site : %d", 0xFFFFFFFF, t_pin, site);
				    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (MSFMM, %3d, 0x%08x)", t_pin, 0xFFFFFFFF);
				} // if (ValidMSDHighSpeedPins[t_pin] == TRUE)
			        evReg.Write (FAFMTMD, t_pin, 0x00230000);
			        TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (FAFMTMD, %3d, 0x%08x)", t_pin, 0x00230000);
			    } // else part of if ((ValidWFCompilerHighSpeedPins[dcl_pin] == TRUE) || ...)
			} // if (!cmp_off)
			else {
			    // Do not add entry to CompareOff for a site, if that tester channel is shared with other sites.
			    if (cxt -> GetSiteManager().IsSharedChannel(t_pin) == false) {
				// For disabled site pin, disable its TG's as well by switching to upper 64 markers (pre-programmed to NO-ACTION) to avoid the PATGEN lockup problem during Searches per site
				evReg.Write (SETUP, t_pin, 0x03800000);
				TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_31, 0, "Disabling tester channel : %3d for site : %d (Compare off)", t_pin, site);
				TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (SETUP, %3d, 0x%08x)", t_pin, 0x03800000);
				if (msd_mode == true) {
				    evReg.Write (MSFMM, t_pin, 0xFFFFFFFF);
				    TR_DEBUG3 (EV_PT_LOAD_ATTR, BIT_31, 0, "Setting tester channel MSD mask of 0x%08x : %3d for site : %d", 0xFFFFFFFF, t_pin, site);
				    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (MSFMM, %3d, 0x%08x)", t_pin, 0xFFFFFFFF);
				}
			    } // if (ValidMSDHighSpeedPins[t_pin] == TRUE)
			} // else part of if (!cmp_off)
		    }
		}
	    } else {
		//ValidSetup = FALSE;
	    }
	    
	    if (!cmp_off) {
		TR_DEBUG0 (EV_PT_LOAD_ATTR, BIT_6, 0, "***** Writing Compare Low Speed Setup, Compare Not Masked *****");
		for (ii = 0; ii < num_pins; ii++) {
		    if (attrs[ii].VAttrType () && ((attrs[ii].AttrType () == AttrNorm) || (attrs[ii].AttrType () == AttrMSD))) {
			evPin load_pin ((EV_Pgid)(ii));
			t_pin = load_pin.MapToTestCh (site);
			if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
                 	    int Fafmtmd_Value = attrs[ii].FafmtmdCmp ();
			    evReg.Write (FAFMTMD, t_pin, Fafmtmd_Value);
			    TR_DEBUG2 (EV_PT_LOAD_ATTR, BIT_1, 0, "evReg.Write (FAFMTMD, %3d, 0x%08x)", t_pin, Fafmtmd_Value);
			}
		    }
		}
	    }
            else {		// Compare off setup
                int32 FAPFMVal[MAX_TESTER_PINS/PINS_PER_PE];
                memset(FAPFMVal, char(0), sizeof(FAPFMVal));
		for (ii = 0; ii < num_pins; ii++) {
		    if (attrs[ii].VAttrType () && ((attrs[ii].AttrType () == AttrNorm) || (attrs[ii].AttrType () == AttrMSD))) {
			evPin load_pin ((EV_Pgid)(ii));
			t_pin = load_pin.MapToTestCh (site);
			if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS))
                 	    FAPFMVal[t_pin / PINS_PER_PE] |= (3 << ((t_pin & (PINS_PER_PE - 1)) * 2));
                    }
                }
                for (ii = 0; ii < sizeof(FAPFMVal)/sizeof(FAPFMVal[0]); ii++)
                    if (FAPFMVal[ii] != 0)
                        evReg.Write (FAPFM, ii * PINS_PER_PE, FAPFMVal[ii]);
            }
	}
    }
    RTTS_TRACE0 (EV_PT_LOAD_ATTR, "ev_PT_load_attr complete");
}

/* ***************************************************************************** */
