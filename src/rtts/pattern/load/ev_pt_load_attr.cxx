/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 10-2-91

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
          4-14-95  vas  Revised to use EV_ALLPIN_WRITE macro
         06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
         07-11-97  vas  Fix reg_info[].write_routine call that slipped through (SPR LTXtr11584)
	 09-18-01  yux  Added disable DSP capture(3GL+ mode) pins

   ***************************************************************************** */
#include "reg_exceptions.h"
#if !defined(EVX_TYPES_HXX)
#endif

#define EVr_FWRITE(reg, pin, value) (evReg.Write(reg, pin, value))
#define EVr_FREAD(reg, pin) (evReg.Read(reg, pin))

ev_SectionInfo GlobalSectionInfo;

//currently, in order to do dsp receive capture, user has to specify F- at the
//beginning of the thread to be tested to disable fails on the pins to
//test. i.e. user can not do functional test together with dpro capture in the
//same thread; in order to do this they have to run the same thread twice. Now
//we want to change it in such a way so that only those pins used in dpro
//capture will be set to disable fail; all other pins will still be able to be
//used in functional test. So we can do both functional test and dpro capture in
//the same thread; if the functional test fails, the thread stops running and
//capture stops, that's fine because the functional test fails anyway; if the
//functional test is ok, then the thread will finish running and the dpro
//capture will also finish - fantastic!!!


//this function clear both the prev and current dpro pins
void ev_PT_DproPinMask_reset_all()
    {
    ev_PT_dpro_info& dpro_info = GlobalSectionInfo.GetActiveSectionDproInfo();
    dpro_info.num_dpro_prev_pgids = 0;
    dpro_info.num_dpro_curr_pgids = 0;
    }

    
/* ***************************************************************************** */

void ev_PT_UserMask_reset ()
{
    ev_PT_mask_common& ASCommonMask = GlobalSectionInfo.GetActiveSectionCommonMaskInfo();
    ASCommonMask.ev_PT_num_ad_pairs = 0;
}

void ev_PT_PinModeMask_reset ()
{
    ev_PT_mask_common& ASCommonMask = GlobalSectionInfo.GetActiveSectionCommonMaskInfo();
    ASCommonMask.ev_PT_num_pm_pairs = 0;
}


void ev_PT_PinModeMask_add (reg_names reg, int pin_group, int32 data, boolean cache_active_sites)
{
    ev_PT_mask_common& ASCommonMask = GlobalSectionInfo.GetActiveSectionCommonMaskInfo();
    if (ASCommonMask.ev_PT_num_pm_pairs < EV_PT_NUM_MAX_PAIRS) {
	ev_PT_PM_mask& ASPMMask = GlobalSectionInfo.GetActiveSectionPMMask();
    	ASPMMask.ev_PT_pm_mask_reg[ASCommonMask.ev_PT_num_pm_pairs] = reg;
    	ASPMMask.ev_PT_pm_mask_pins[ASCommonMask.ev_PT_num_pm_pairs] = pin_group;
    	ASPMMask.ev_PT_pm_mask_data[ASCommonMask.ev_PT_num_pm_pairs++] = data;
    }
    if (cache_active_sites == TRUE) {
	ev_PackedSiteInfo &PinModeActiveSites = GlobalSectionInfo.GetActiveSectionPinModeActiveSites();  
	PinModeActiveSites |= (cxt -> ActiveSites);
    }
    ASCommonMask.ev_PT_mask_data_dirty = TRUE;
}


void ev_PT_UserMask_dump ()
{
    ev_PT_User_mask& ASUserMask = GlobalSectionInfo.GetActiveSectionUserMask();
    ev_PT_PM_mask& ASPMMask = GlobalSectionInfo.GetActiveSectionPMMask();
    ev_PT_mask_common& ASCommonMask = GlobalSectionInfo.GetActiveSectionCommonMaskInfo();
    fprintf (stdout, "User Mask array has %d elements, dirty = %s.\n",  
			ASCommonMask.ev_PT_num_ad_pairs, EV_NS(ASCommonMask.ev_PT_mask_data_dirty ? "TRUE" : "FALSE"));
    int ii = 0;
    for ( ii = 0; ii < ASCommonMask.ev_PT_num_ad_pairs; ii++)
	fprintf (stdout, "    %3d) Mask[0] - Addr = 0x%08X, Data = 0x%X, Reg = %30s, TCh = %4d\n",
		 ii, ASUserMask.ev_PT_mask_addr[ii], ASUserMask.ev_PT_mask_data[ii], EV_NS(reg_info[ASUserMask.ev_PT_mask_reg[ii]].name), ASUserMask.ev_PT_mask_tch[ii]);
    fprintf (stdout, "PinMode Mask array has %d elements.\n", ASCommonMask.ev_PT_num_pm_pairs);
    for (ii = 0; ii < ASCommonMask.ev_PT_num_pm_pairs; ii++)
	fprintf (stdout, "    %3d) %30s, %5d, 0x%X\n", ii, EV_NS(reg_info[ASPMMask.ev_PT_pm_mask_reg[ii]].name), 
			ASPMMask.ev_PT_pm_mask_pins[ii], ASPMMask.ev_PT_pm_mask_data[ii]);
}

/* ***************************************************************************** */

ev_PT_map_loader::
ev_PT_map_loader () : NumPairs (0), NumAlloc (0), Rec (NULL)
{
}

ev_PT_map_loader::
~ev_PT_map_loader ()
{
    NumPairs = 0;
    NumAlloc = 0;
    if (Rec != NULL) {
	delete Rec;
	Rec = NULL;
    }
}
void ev_PT_map_loader::
DebugDump ()
{
    fprintf (stdout, "ev_PT_map_loader Dump, NumPairs = %d, NumAlloc = %d\n", NumPairs, NumAlloc);
    for (int ii = 0; ii < NumPairs; ii++) {
	if (tr_sp->hwp_to_hw == 0)
	    fprintf (stdout, "    %3d> %15s, %3d = 0x%08X, 0x%08X\n",  ii, EV_NS(reg_info[Rec[ii].Addr.shorts[0]].name), 
			Rec[ii].Addr.shorts[1], Rec[ii].Pos1, Rec[ii].Pos2);
	else
	    fprintf (stdout, "    %3d> 0x%08X = 0x%08X, 0x%08X\n", ii, Rec[ii].Addr.word, Rec[ii].Pos1, Rec[ii].Pos2);
    }
    fprintf (stdout, "\n");
}
/* ***************************************************************************** */

ev_PT_analog_mode::
ev_PT_analog_mode (): SNumPairs (0), SNumAlloc (0), SRec (NULL), RNumPairs (0), RNumAlloc (0),
			RRec (NULL)
{
}

ev_PT_analog_mode::
~ev_PT_analog_mode ()
{
    if (SRec != NULL) {
	delete SRec;
	SRec = NULL;
    }
    SNumAlloc = 0;
    SNumPairs = 0;
    if (RRec != NULL) {
	delete RRec;
	RRec = NULL;
    }
    RNumAlloc = 0;
    RNumPairs = 0;
}

struct ev_PT_areg_struct {
    reg_names reg;
    int offset;
    int Sdata;
    int Rdata;
};

void ev_PT_analog_mode::
DebugDump ()
{
    fprintf (stdout, "ev_PT_analog_mode Dump, NumPairs = %d %d, NumAlloc = %d %d\n", 
		SNumPairs, RNumPairs, SNumAlloc, RNumAlloc);
    int ii = 0; 
    for ( ii = 0; ii < SNumPairs; ii++) {
	if (tr_sp->hwp_to_hw == 0)
	    fprintf (stdout, "    S %3d> %15s, %3d = 0x%08X\n",  ii, EV_NS(reg_info[SRec[ii].Addr.shorts[0]].name), 
			SRec[ii].Addr.shorts[1], SRec[ii].Data);
	else
	    fprintf (stdout, "    S %3d> 0x%08X = 0x%08X\n", ii, SRec[ii].Addr.word, SRec[ii].Data);
    }
    for (ii = 0; ii < RNumPairs; ii++) {
	if (tr_sp->hwp_to_hw == 0)
	    fprintf (stdout, "    R %3d> %15s, %3d = 0x%08X\n",  ii, EV_NS(reg_info[RRec[ii].Addr.shorts[0]].name), 
			RRec[ii].Addr.shorts[1], RRec[ii].Data);
	else
	    fprintf (stdout, "    R %3d> 0x%08X = 0x%08X\n", ii, RRec[ii].Addr.word, RRec[ii].Data);
    }
    fprintf (stdout, "\n");
}

/* ***************************************************************************** */

ev_PT_map_holder::
ev_PT_map_holder () : WFCNum (0), NumSites (0), NumWFCs (0), NumAlloc (0), Recs (NULL),
			AnalogExecCount (1), ARecs (NULL)
{
}

ev_PT_map_holder::
~ev_PT_map_holder ()
{
    Reset ();
}

void ev_PT_map_holder::
Reset ()
{
    for (int ii = 0; ii < NumAlloc; ii++) {
	if (Recs[ii] != NULL) {
	    delete Recs[ii];
	    Recs[ii] = NULL;
	}
	if (ARecs[ii] != NULL) {
	    delete ARecs[ii];
	    ARecs[ii] = NULL;
	}
    }
    if (Recs != NULL) {
    	delete [] Recs;
	Recs = NULL;
    }
    if (ARecs != NULL) {
    	delete [] ARecs;
	ARecs = NULL;
    }
    NumAlloc = 0;
}

void ev_PT_map_holder::
PreSize (int num)
{
    if (num >= NumAlloc) {
	ev_PT_map_loader **temp = new ev_PT_map_loader *[num + 1];
	tr_assert (temp != NULL);
	memset (temp, char (0), (num + 1) * sizeof (ev_PT_map_loader *));
	ev_PT_analog_mode **temp2 = new ev_PT_analog_mode *[num + 1];
	tr_assert (temp2 != NULL);
	memset (temp2, char (0), (num + 1) * sizeof (ev_PT_analog_mode *));
	if (NumAlloc > 0) {
	    memcpy (temp, Recs, NumAlloc * sizeof (ev_PT_map_loader *));
	    delete [] Recs;
	    memcpy (temp2, ARecs, NumAlloc * sizeof (ev_PT_analog_mode *));
	    delete [] ARecs;
	}
	Recs = temp;
	ARecs = temp2;
	NumAlloc = num + 1;
    }
}

void ev_PT_map_holder::
SetWFCNum (int num)
{
    WFCNum = num;
    if (WFCNum >= NumWFCs)
	NumWFCs = WFCNum + 1;
}

void ev_PT_map_holder::
SetNumSites (int num_sites)
{
    if ((num_sites > 0) && (num_sites != NumSites)) {
	Reset ();
	NumSites = num_sites;
	PreSize (16);
    }
}


/********************************************************************************/

// This function will be called at the end of test program execution
// from tr_system_reset.cxx to clear the cached values of ssids for
// the last executed PatternSequence object.
void ev_reset_cached_pseq_ss_ids ()
{
    int num_sections = GlobalSectionInfo.NumSsidSections();
    for (int jj = 0; jj < num_sections; jj++) {
	ev_PT_section_ssid* secssid = GlobalSectionInfo.GetSectionSSID(jj);
	if (secssid != NULL) {
	    for (int ii = 1; ii < (ev_MaxSite + 1); ii++) {
		secssid->EV_PT_drv_ssids [ii]     = EV_SS_ID_INVALID;
		secssid->EV_PT_cmp_ssids [ii]     = EV_SS_ID_INVALID;
		secssid->EV_PT_cmp_off_ssids [ii] = EV_SS_ID_INVALID;
	    }
	}
    }
}

/********************************************************************************/
/* VX250 RTTS                                                                   */
/********************************************************************************/


/********************************************************************************/
/* VX500 RTTS                                                                   */
/********************************************************************************/

/********************************************************************************/
/* VX4 RTTS                                                                     */
/********************************************************************************/

/* ***************************************************************************** */
