/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: CCTSupport.cxx

	Created: 01/17/2006 Ravi Kant

	Purpose:

	History:

 ***************************************************************************/

#include <tpa_stage3.h>

#if !defined(TR_REG_BIT_VALUES_H)
#endif

metrics_comm_struct& GetMetricsComm() 
{
    return EVt_DPR_NAME->MetricsComm;
}

/********************************************************************************/

#if defined (TPA)

#include <tpa_test_context.h>

#ifndef UTL_MODEL_SUPPORT_H
#include <UTL_ModelSupport.h>
#endif


void ev_CachedExecSetup::
CacheExec (unsigned32 pmdg, unsigned32 tssof, unsigned32 tssmode)
{
    PMDGReg = pmdg;
    TSSOFReg = tssof;
    TSSMODEReg = tssmode;
    CacheFlags &= (~1);
}


void ev_CachedExecSetup::
CacheBusy (tr_float_t dret, boolean segstop)
{
    DRet = dret;
    SegStop = segstop;
    CacheFlags &= (~2);
}


// ---------------------------------------------------------------------------

int32 ev_CachedExecSetup::
GetNumFailCacheBoardEnabled () const
{
    return ((NumFailCacheBoardEnabled >= 0) ? NumFailCacheBoardEnabled : 0);
} // ev_CachedExecSetup::GetNumFailCacheBoardEnabled ()

// ---------------------------------------------------------------------------

int32 ev_CachedExecSetup::
FailCacheBoardEnabled (const int index) const
{
    int32 return_value = -1; // default invalid value
    if ((index >= 0) && (index < NumFailCacheBoardEnabled)) {
	return_value = FailCacheBoardEnabledArray [index];
    } // if ((index >= 0) && ...)
    return (return_value);
} // ev_CachedExecSetup::FailCacheBoardEnabled ()


/********************************************************************************/

const int WORDS_PER_PT_USER_MASK = sizeof(ev_PT_User_mask)/sizeof(int32);
const int WORDS_PER_PT_PM_MASK = sizeof(ev_PT_PM_mask)/sizeof(int32);
const int WORDS_PER_PT_MASK_COMMON = sizeof(ev_PT_mask_common)/sizeof(int32);
const int WORDS_PER_PACKEDSITEINFO = sizeof(ev_PackedSiteInfo)/sizeof(int32);
const int WORDS_PER_CACHED_EXECSETUP = sizeof(ev_CachedExecSetup)/sizeof(int32);
const int WORDS_PER_DPRO_INFO = sizeof(ev_PT_dpro_info)/sizeof(int32);
const int WORDS_PER_FX2_DVM_FAIL_INFO = sizeof(ev_PT_fx2_dvm_fail_info)/sizeof(int32);

/********************************************************************************/

ev_SectionInfo::
ev_SectionInfo(int step_size, int start_size):
    UserMaskPerSection (0, step_size*WORDS_PER_PT_USER_MASK, start_size*WORDS_PER_PT_USER_MASK),
    PMMaskPerSection (0, step_size*WORDS_PER_PT_PM_MASK, start_size*WORDS_PER_PT_PM_MASK),
    CommonMaskInfoPerSection (0,step_size*WORDS_PER_PT_MASK_COMMON, start_size*WORDS_PER_PT_MASK_COMMON),
    LastActiveSites (0, step_size * WORDS_PER_PACKEDSITEINFO, start_size * WORDS_PER_PACKEDSITEINFO),
    ev_PT_section_ssid_arr(sizeof(ev_PT_section_ssid), step_size, start_size),
    PinModeActiveSites (0, step_size * WORDS_PER_PACKEDSITEINFO, start_size * WORDS_PER_PACKEDSITEINFO),
    ev_ExecCache (0, step_size * WORDS_PER_CACHED_EXECSETUP, start_size * WORDS_PER_CACHED_EXECSETUP),
    ev_PT_dpro_info_arr (0, step_size * WORDS_PER_DPRO_INFO, start_size * WORDS_PER_DPRO_INFO),
    ev_PT_fx2_dvm_fail_info_arr (0, step_size * WORDS_PER_FX2_DVM_FAIL_INFO, start_size * WORDS_PER_FX2_DVM_FAIL_INFO)
{
}

ev_SectionInfo::
~ev_SectionInfo()
{
    int length(ev_PT_fx2_dvm_fail_info_arr.GetSize());
    for(int i(0); i < length; i += WORDS_PER_FX2_DVM_FAIL_INFO) {
        ev_PT_fx2_dvm_fail_info *ptr = (ev_PT_fx2_dvm_fail_info *) & ev_PT_fx2_dvm_fail_info_arr[i];
        ptr->~ev_PT_fx2_dvm_fail_info(); // SPR160021 deletes dynamic memory in DvmFailTChPerSite but does not call free on ev_PT_fx2_dvm_fail_info_arr
    }
}

ev_PT_User_mask& ev_SectionInfo::
GetActiveSectionUserMask()
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if ((section_id < 0) || (section_id >= ev_MaxHWSection))
	section_id = 0;
    return *(ev_PT_User_mask *) & UserMaskPerSection[WORDS_PER_PT_USER_MASK * section_id];
}

ev_PT_PM_mask& ev_SectionInfo::
GetActiveSectionPMMask()
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if ((section_id < 0) || (section_id >= ev_MaxHWSection))
	section_id = 0;
    return *(ev_PT_PM_mask *) & PMMaskPerSection[WORDS_PER_PT_PM_MASK * section_id];
}

ev_PT_mask_common& ev_SectionInfo::
GetActiveSectionCommonMaskInfo()
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if ((section_id < 0) || (section_id >= ev_MaxHWSection))
	section_id = 0;
    return *(ev_PT_mask_common *) & CommonMaskInfoPerSection[WORDS_PER_PT_MASK_COMMON * section_id];
}

ev_PackedSiteInfo& ev_SectionInfo::
GetActiveSectionLastActiveSites() 
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if ((section_id < 0) || (section_id >= ev_MaxHWSection))
	section_id = 0;
    return *(ev_PackedSiteInfo *) & LastActiveSites[WORDS_PER_PACKEDSITEINFO * section_id];
}

ev_PT_section_ssid& ev_SectionInfo::
GetActiveSectionSSID()
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if ((section_id < 0) || (section_id >= ev_MaxHWSection))
	section_id = 0;
    return *(ev_PT_section_ssid *) & ev_PT_section_ssid_arr[section_id]; 
}

ev_PT_section_ssid* ev_SectionInfo::
GetSectionSSID(int section_id) const 
{
    ev_PT_section_ssid *return_struct = NULL;	// Default to NULL
    if ((section_id >= 0) && (section_id <= ev_PT_section_ssid_arr.LargestDefined())) {
	ev_SectionInfo *non_const_this = (ev_SectionInfo *) this;
	return_struct = ((ev_PT_section_ssid *) & (non_const_this->ev_PT_section_ssid_arr)[section_id]);
    }
    return (return_struct);
}

int ev_SectionInfo::
NumSsidSections () const
{
    return ev_PT_section_ssid_arr.LargestDefined()+1;
}

ev_PackedSiteInfo& ev_SectionInfo::
GetActiveSectionPinModeActiveSites() 
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if ((section_id < 0) || (section_id >= ev_MaxHWSection))
	section_id = 0;
    return *(ev_PackedSiteInfo *) & PinModeActiveSites[WORDS_PER_PACKEDSITEINFO * section_id];
}

ev_CachedExecSetup& ev_SectionInfo::
GetActiveSectionCachedExecSetup ()
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if (section_id < 0)
	section_id = 0; 
    { return *(ev_CachedExecSetup *) & ev_ExecCache[WORDS_PER_CACHED_EXECSETUP * section_id]; }
	
}

ev_PT_dpro_info& ev_SectionInfo::
GetActiveSectionDproInfo()
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if (section_id < 0)
	section_id = 0; 
    { return *(ev_PT_dpro_info *) & ev_PT_dpro_info_arr[WORDS_PER_DPRO_INFO * section_id]; }
}

// ---------------------------------------------------------------------------

ev_PT_fx2_dvm_fail_info &ev_SectionInfo::
GetFx2DvmFailCheckInfo ()
{
    int section_id = UTLRuntimeSupport::GetActiveSection ();
    if ((section_id < 0) || (section_id >= ev_MaxHWSection)) {
	section_id = 0;
    } // if ((section_id < 0) || ...)
    return *((ev_PT_fx2_dvm_fail_info *)(&ev_PT_fx2_dvm_fail_info_arr[WORDS_PER_FX2_DVM_FAIL_INFO * section_id]));
} // ev_SectionInfo::GetFx2DvmFailCheckInfo ()

// ---------------------------------------------------------------------------

void ev_PT_fx2_dvm_fail_info::
SetDvmFailPins (int32 pgid)
{
    DvmFailPgid = pgid;
    // Reset the CurrentExecMode as well as PerSiteExecMode
    CurrentExecMode = EVP_END_EXECUTE_MODE;
    for (int ii = 0; ii < (ev_MaxSite + 1); ii++) {
	PerSiteMsfmmExecMode[ii] = EVP_END_EXECUTE_MODE;
	NumDvmFailTChPerSite[ii] = -1;
    } // for (int ii = 0; ...)
    // Set the PerSiteExecMode to SVM for all active site (default low-speed setup for MSFMM is SVM)
    ev_PackedSiteInfo &ActiveSites = cxt -> ActiveSites;
    ev_SiteIterator SiteIter (ActiveSites);
    for (ev_SiteNumber site = SiteIter.Start (); !SiteIter.Done (); site = SiteIter.Next ()) {
	PerSiteMsfmmExecMode[site] = EVP_ExecuteNormal;
    } // for (ev_SiteNumber site = SiteIter.Start (); ...)
} // ev_PT_fx2_dvm_fail_info::SetDvmFailPins ()

// ---------------------------------------------------------------------------

void ev_PT_fx2_dvm_fail_info::
CheckAndUpdateMsfmm ()
{
    if (cxt != NULL) {
	unsigned32 fx2_dvm_msfmm_value = (CurrentExecMode == EVP_ExecuteNormal) ? EVr_MSFMM_DRIVE_OFF_AT_RECEIVE : EVr_MSFMM_DRIVE_OFF_AT_RECEIVE_DVM;
	ev_SiteIterator Iter (cxt -> ActiveSites);
	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	    if (PerSiteMsfmmExecMode[site] != CurrentExecMode) {
		PerSiteMsfmmExecMode[site] = CurrentExecMode;
		// Step 1 : Build the channel list for site (if needed)
		if (NumDvmFailTChPerSite[site] == -1) {
		    VIntArray &SiteDvmFailTCh = DvmFailTChPerSite[site];
		    int num_DvmFailTChPerSite = 0;
		    // Iterate though all tester channels of DvmFailPgid for site 'site' to update MSFMM
		    TPAChannelIterator ChanIter (DvmFailPgid, TRUE);
		    int channel;
		    while ((channel = ChanIter.Next()) != TR_NULL_PIN) {
			if (ChanIter.Site () == site) {
			    evTestChAttr *PgidChAttr = ev_conf.GetTesterChannelAttr (channel);
			    // Look for all tester channels which are not operating in 32-TCH mode
			    if ((PgidChAttr != NULL) && (PgidChAttr -> IsAnyAttrFlagSet (evAttr_MD32CH) == false)) {
				SiteDvmFailTCh [num_DvmFailTChPerSite++] = channel;
			    } // if ((PgidChAttr != NULL) && ...)
			} // if (ChanIter.Site () == site)
		    } // while ((channel = ChanIter.Next()) != TR_NULL_PIN)
		    NumDvmFailTChPerSite[site] = num_DvmFailTChPerSite;
		} // if (NumDvmFailTChPerSite[site] == -1)
		// Step 2 : Use the channel list for the site and update the MSFMM
		int num_DvmFailTChPerSite = NumDvmFailTChPerSite[site];
		VIntArray &SiteDvmFailTCh = DvmFailTChPerSite[site];
		int *SiteDvmFailTChArray = SiteDvmFailTCh.GetArray ();
		for (int ii = 0; ii < num_DvmFailTChPerSite; ii++) {
		    int channel = SiteDvmFailTChArray[ii];
		    evReg.Write (MSFMM, channel, fx2_dvm_msfmm_value);
		    TR_DEBUG2 (EV_TEST_4GL_PATTERN, BIT_13, 0, "evReg.Write (MSFMM, %3d, 0x%08x)", channel, fx2_dvm_msfmm_value);
		} // for (int ii = 0; ...)
	    } // if (PerSiteMsfmmExecMode[site] != CurrentExecMode)
	} // for (int site = Iter.Start(); ...)
    } // if (cxt != NULL)
} // ev_PT_fx2_dvm_fail_info::CheckAndUpdateMsfmm ()

// ---------------------------------------------------------------------------

void ev_PT_fx2_dvm_fail_info::
SetSiteExecMode (ev_SiteNumber site, EVP_ExecutionMode exec_mode)
{
    if (ValidSite(site)) {
	PerSiteMsfmmExecMode[site] = exec_mode;
    } // if (ValidSite(site))
} // ev_PT_fx2_dvm_fail_info::SetSiteExecMode ()

/********************************************************************************/

#endif // #if defined (TPA)
