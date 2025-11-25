//
//  Confidential and Proprietary.  Copyright (C) 2000 by LTX, San Jose, CA.      **
//  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
//                         All Rights Reserved.                                  **
//                                                                               **
//  LTX reserves all rights, title and interest with respect to copying,         **
//  modification or the distribution of such software programs and associated    **
//  documentation.                                                               **
//
// Author: Vincent Schommer
// Module: EVe_PpmuSearch.cxx
// Created: July 24, 2000
//
// Purpose: This ETIC uses the PPMU to perform a voltage levels search. The ETIC
//       assumes that the PPMU is connected to the proper resource and programmed
//       to the starting voltage. Multisite is supported and there is one pin
//       connected per site. Also a functional test will have just been performed
//       on the pattern file of interest with the PPMU voltage set at "Reset Voltage".
//       The global fail per site feature of the Fusion is used to determine pass
//       fail for each device so searches for multiple sites can be done in parallel.
//
// History:
//    08-07-00  vas  Initial Creation.
//    08-11-00  vas  Changed ppmu_search() to not be in-line.
//    08-14-00  vas  Corrected coding errors in the three GetXXX() functions (SPR LTXun12372).
//    08-17-04  glm  Add validate functions
//    04-18-07  glm  Add ProfilerTimer calls
//    10-03-08  ldo  Only allow use in VLSI digital model and fix InvalidParameter() calls to use get_ppmu_FV_register() instead of get_ppmu_MV_register().
//    01-21-09  ldo  Do not allow use in digital hardware after HFi = VX5.

#include <etic/EVe_PpmuSearch.hxx>
#include <evIterator.hxx>
#include <math.h>
#include <etic/EVe_Validate.hxx>
#include <EVResource.hxx>
#if !defined(TPA)
#include <RunTimeData.hxx>
#endif
#if defined(TPA)
#include <rtts_macros.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#endif
#include "UTLErrorHandler.hxx"

ETIC_DEFINITIONS(EVe_PpmuSearch);

EVe_PpmuSearch::
EVe_PpmuSearch(const EV_Pgid& pin_def,
	       float min_voltage,
	       float max_voltage,
	       float reset_voltage,
	       float delay,
	       const ev_MinorId& minor_id,
	       const char *file,
	       unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    PinDef(pin_def),
    VMin(min_voltage),
    VMax(max_voltage),
    VReset(reset_voltage),
    Delay(delay),
    Result(TRUE)
{

#if !TPA
    // TM user's simulated result for TPA server to use and return
    EVe_simulated_user_result = EVt_simulated_user_result;
#endif
    for (int ii = 1; ii <= ev_MaxSite; ii++) {
        Measurement[ii] = TR_NO_FLOAT;
	SStatus[ii] = NO_SEARCH;
    }

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_PpmuSearch);
}

#if defined(ENVISION_TC)
#include <rtus_stubs.h>

//#########################################################################
//  Print data to trace or breakpoint function.
//#########################################################################
void EVe_PpmuSearch::
FormatBreakBefore(char *buf,int buflen) const
{

    char line[1024];
    char substring[1024];
    char lbuf[1024];
    ev_SiteNumber site;

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    strcat(line,"ppmu_search");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"(%s, ",EV_NS(pin_names));
    strcat(line,substring);

    /**********/
    if (VMin == TR_NO_FLOAT)
         sprintf(substring,"Min Voltage = , ");
    else sprintf(substring,"Min Voltage = %sV, ", EV_NS(feng(VMin)));
    PackTraceBuffer(buf,line,substring,buflen);

    /**********/
    if (VMax == TR_NO_FLOAT)
         sprintf(substring,"Max Voltage = , ");
    else sprintf(substring,"Max Voltage = %sV, ", EV_NS(feng(VMax)));
    PackTraceBuffer(buf,line,substring,buflen);

    /**********/
    if (VReset == TR_NO_FLOAT)
         sprintf(substring,"Reset Voltage = , ");
    else sprintf(substring,"Reset Voltage = %sV, ", EV_NS(feng(VReset)));
    PackTraceBuffer(buf,line,substring,buflen);

    /**********/
    if (Delay == TR_NO_FLOAT)
         sprintf(substring,"Delay = , ");
    else sprintf(substring,"Delay = %ss, ", EV_NS(feng(Delay)));
    PackTraceBuffer(buf,line,substring,buflen);

   /**********/
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    boolean FirstValue = TRUE;
    ev_multi_float meas = GetMeasurement();
    sprintf(substring,"\n\tMeasurement = [");
    FirstValue = TRUE;
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (!FirstValue) strcat(substring,",");
	    sprintf(lbuf,"%s%c", meas.GetValue(site) == TR_NO_FLOAT ? " " : EV_NS(feng(meas.GetValue(site))), meas.GetValue(site) == TR_NO_FLOAT ? '\0' : 'V');
	    strcat(substring,lbuf);
	    FirstValue = FALSE;
    }
    strcat(substring,"], ");
    PackTraceBuffer(buf,line,substring,buflen);

   /**********/
    sprintf(substring,"Status = [");
    FirstValue = TRUE;
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (!FirstValue) strcat(substring,",");
	    sprintf(lbuf,"%s", EV_NS((SStatus.GetValue(site)) == 0 ? "NO_SEARCH" : (SStatus.GetValue(site)) == 1 ? "SRCH_PASS" : (SStatus.GetValue(site)) == 2 ? "ALL_PASS" : (SStatus.GetValue(site)) == 3 ? "ALL_FAIL" : "RESET_FAIL"));
	    strcat(substring,lbuf);
	    FirstValue = FALSE;
    }
    strcat(substring,"], ");
    PackTraceBuffer(buf,line,substring,buflen);

   /**********/
    ev_multi_boolean result	= GetResult();
    sprintf(substring,"Result = [");
    FirstValue = TRUE;
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (!FirstValue) strcat(substring,",");
	    sprintf(lbuf,"%s", EV_NS((result.GetValue(site)) ? "TRUE" : "FALSE"));
	    strcat(substring,lbuf);
	    FirstValue = FALSE;
    }
    strcat(substring,"], ");
    PackTraceBuffer(buf,line,substring,buflen);

   /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
} 


ev_RTLS_types EVe_PpmuSearch::
EticType() const
{
    return EVe_BaseEtic::EticType();
}

const ev_multi_boolean& EVe_PpmuSearch::
GetResult() const
{
    static ev_multi_boolean result = TRUE;
    ev_multi_boolean first_tpa_per_site	= TRUE;

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
	ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	    if (tpa_bit & TPAsPerSite.GetValue(site)) {
		if (first_tpa_per_site[site]) {
		    first_tpa_per_site[site] = FALSE;
		    result[site] = EticPtr[tpa_index]->Result[site];
		}else
		    if (EticPtr[tpa_index]->Result[site] == FALSE)
			result[site] = FALSE;
	    }

	}
    }
    return result;
}

const ev_multi_float& EVe_PpmuSearch::
GetMeasurement() const
{
    static ev_multi_float result = 0.0;
    ev_multi_boolean first_tpa_per_site	= TRUE;

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
	ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	    if (tpa_bit & TPAsPerSite.GetValue(site)) {
		if (first_tpa_per_site[site]) {
		    first_tpa_per_site[site] = FALSE;
		    result[site] = EticPtr[tpa_index]->Measurement[site];
		}else
		    if (EticPtr[tpa_index]->Measurement[site] == TR_NO_FLOAT)
			result[site] = TR_NO_FLOAT;
	    }

	}
    }
    return result;
}

const ev_multi_int32& EVe_PpmuSearch::
GetStatus() const
{
    static ev_multi_int32 result = NO_SEARCH;
    ev_multi_boolean first_tpa_per_site	= TRUE;

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
	ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	    if (tpa_bit & TPAsPerSite.GetValue(site)) {
		if (first_tpa_per_site[site]) {
		    first_tpa_per_site[site] = FALSE;
		    result[site] = EticPtr[tpa_index]->SStatus[site];
		}else
		    if (EticPtr[tpa_index]->SStatus[site] == NO_SEARCH)
			result[site] = NO_SEARCH;
	    }

	}
    }
    return result;
}

boolean EVe_PpmuSearch::
ParamCheck() const
{
    return(TRUE);
}
#endif

#if defined(TPA)

// Run the previously set up functional

static boolean
run_func_test()
{
    int loop_count = 0;
    unsigned32 status = 0;
    boolean not_done = TRUE;

    evReg.Write(TSSMODE, 0, 0X3);
 
    if (tr_sp -> hwp_to_hw)
      status = evReg.Read(TSSMODE, 0);  	// prime one time

    while (not_done) {
	loop_count++;
	if (tr_sp -> hwp_to_hw)
	  status = evReg.Read(TSSMODE, 0);    // poll busy flag

	if (!(status & EVr_AC_BUSY_BIT))
	    not_done = FALSE;
	if (ev_tpa_pause_flag) {       // reset was hit
	    evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT);	// jam busy off
	    return FALSE;
	}
    }
    TR_DEBUG4(EV_PPMU_SEARCH, BIT_0, 0, "TSSMODE = 0x%08x, CPATM1 = 0x%08x, TSTCA = %d, TSTCB = %d",
	      evReg.Read(TSSMODE, 0), evReg.Read(CPATM1, 0), evReg.Read(TSTCA, 0), evReg.Read(TSTCB, 0));
    return TRUE;
}

//#########################################################################
//
//  TPA execute function.
//
//#########################################################################

void EVe_PpmuSearch::
Execute()
{
    Region_Timer rt( "EVe_PpmuSearch::Execute", __FILE__, __LINE__, this );

    RTTS_TRACE5(EV_PPMU_SEARCH,"EVe_PpmuSearch::Execute (%d, %g, %g, %g, %g)",
		    (int)PinDef, VMin, VMax, VReset, Delay);

    const float PPMU_SEARCH_RESOLUTION = 1.325e-3;  // 1/2 LSB of PPMU voltage force range
    const float PPMU_VOLTAGE_DELAY = 2e-3;          // default delay for PPMU voltage settling

    boolean func_test_aborted = FALSE;  // flags user reset during functional test
    int site, fail_flags = 0;
    float delay;
    evTestCh TestPin;
    ev_multi_int32 dummy_multi_rng = 0; 
    ev_multi_boolean site_done = TRUE;       // search done on site basis
    ev_multi_boolean pass_fail_sense = TRUE; // TRUE: max voltage is PASS; FALSE: min voltage is PASS
    ev_multi_float v_max_pass = VMax;        // initial and last pass voltage value
    ev_multi_float v_max_fail = VMin;        // initial and last fail voltage value
    ev_multi_float v_test = VMax;            // test voltage value
    int number_of_sites = 0;                 // number of sites to search

    ev_SiteIterator Iter(cxt->ActiveSites);

    if (!(EV_IsPin(PinDef))) {    // only a single pin is allowed
        return;
    }

    if (F_SPECIFIED(Delay))
        delay = Delay;
    else
        delay = PPMU_VOLTAGE_DELAY;

    // On entry, all PPMU voltage levels for the pins under test are set to the
    // "Reset Voltage". This is the starting point. One pin for each site is
    // tested by executing a previously set up functional test.

    TPAChannelIterator SLoop(PinDef, TRUE);
    // set the multi-site fail flag hardware for each site
    while ((TestPin = SLoop.Next()) != TR_NULL_PIN) {
        site = SLoop.Site();
     number_of_sites++;
}

    if (number_of_sites > 1)
        // Set Ignore Fail to Shutdown so that the functional test pattern runs to completion
        evReg.Write (TSSMODE, 0, 0x300);

    // determine sense of pass/fail levels
    // program PPMU to max voltage level
    ev_delay (delay);

    // run functional test
    if (!run_func_test()) {
        // functional test was aborted
        Measurement = TR_NO_FLOAT;
	Result = FALSE;
	SStatus = RESET_FAIL;
	return;
    }

    evReg.Write (CBALL, 0, 3);
    fail_flags = evReg.Read (FAFFLG, 0);
    evReg.Write (CBALL, 0, 2);

    // check the pass/fail status for each active site with max PPMU level test result
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        if (fail_flags & (1 << site - 1))
	    pass_fail_sense[site] = FALSE;   // max level failed
	else
	    pass_fail_sense[site] = TRUE;    // max level passed

    // program PPMU to min voltage level
    v_test = VMin;
    ev_delay (delay);

    // run functional test
    if (!run_func_test()) {
        // functional test was aborted
        Measurement = TR_NO_FLOAT;
	Result = FALSE;
	SStatus = RESET_FAIL;
	return;
    }

    evReg.Write (CBALL, 0, 3);
    fail_flags = evReg.Read (FAFFLG, 0);
    evReg.Write (CBALL, 0, 2);

    // initialize 'all sites done' flag to done, set to not done if any site has valid pass/fail limits
    boolean all_sites_done = TRUE;
    number_of_sites = 0;  // set final number of sites to search

    // check the pass/fail status for each active site with min PPMU level test result
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (fail_flags & (1 << site - 1)) {
	    // min voltage check failed for this site
	    if (pass_fail_sense[site] == FALSE) { // max voltage level also failed, mark site as ALL_FAIL
	        Result[site] = FALSE;
		Measurement[site] = TR_NO_FLOAT;
		site_done[site] = TRUE;
		SStatus[site] = ALL_FAIL;

		TR_DEBUG1(EV_PPMU_SEARCH, BIT_0, 0, "site = %d, both Max & Min levels failed functional test", site);

	    } else { // max voltage level passed and min voltage level failed
	        pass_fail_sense[site] = TRUE;
		v_max_pass[site] = VMax;
		v_max_fail[site] = VMin;
		site_done[site] = FALSE;
		all_sites_done = FALSE;
		number_of_sites++;

		TR_DEBUG1(EV_PPMU_SEARCH, BIT_0, 0, "site = %d, Max level passed and Min level failed functional test", site);
	    }
	} else {
	    // min voltage check passed for this site
	    if (pass_fail_sense[site] == TRUE) { // max voltage level also passed, mark site as ALL_PASS
	        Result[site] = FALSE;
		Measurement[site] = TR_NO_FLOAT;
		site_done[site] = TRUE;
		SStatus[site] = ALL_PASS;

		TR_DEBUG1(EV_PPMU_SEARCH, BIT_0, 0, "site = %d, both Max & Min levels passed functional test", site);

	    } else { // max voltage level failed and min voltage level passed
	        pass_fail_sense[site] = FALSE;
		v_max_pass[site] = VMin;
		v_max_fail[site] = VMax;
		site_done[site] = FALSE;
		all_sites_done = FALSE;
		number_of_sites++;

		TR_DEBUG1(EV_PPMU_SEARCH, BIT_0, 0, "site = %d, Max level failed and Min level passed functional test", site);
	    }
	}
    }

    // set PPMU to the reset voltage level
    v_test = VReset;
    ev_delay (delay);

    if (number_of_sites > 1)
        // Set Ignore Fail to Shutdown so that the functional test pattern runs to completion for all sites
        evReg.Write (TSSMODE, 0, 0x300);
    else
        // turn off Ignore Fail to Shutdown for all a single site
        evReg.Write (TSSMODE, 0, 0x200);


    TR_DEBUG1(EV_PPMU_SEARCH, BIT_0, 0, "PPMU initial test level = %gV for all sites", VReset);

    // PPMU levels are maintained on a site basis and modified during search
    while (!all_sites_done) {

        // run functional test and check for PASS/FAIL conditions
        if (!run_func_test()) {
	    func_test_aborted = TRUE;  // functional test was aborted
	    continue;
	}

	evReg.Write (CBALL, 0, 3);
	fail_flags = evReg.Read (FAFFLG, 0);
	evReg.Write (CBALL, 0, 2);

	// check the pass/fail status for each active site
	TPAChannelIterator TLoop(PinDef, TRUE);
	while ((TestPin = TLoop.Next()) != TR_NULL_PIN) {
	    site = TLoop.Site();
		    
	    if (!(SStatus[site] == ALL_PASS) && !(SStatus[site] == ALL_FAIL) && (site_done[site] == FALSE)) {

	        if (fail_flags & (1 << site - 1)) {

		    TR_DEBUG1(EV_PPMU_SEARCH, BIT_0, 0, "Site %d failed", site);

		    // site failed, adjust the PPMU voltage upwards toward max PASS level
		    v_max_fail[site] = v_test[site];  // set new max fail voltage level

		    // set next PPMU voltage test level
		    v_test[site] = v_test[site] + (v_max_pass[site] - v_test[site]) / 2;

		} else {

		    TR_DEBUG1(EV_PPMU_SEARCH, BIT_0, 0, "Site %d passed", site);

		    // site passed, adjust the PPMU voltage downwards toward max FAIL level
		    v_max_pass[site] = v_test[site];  // set new max pass voltage level

		    // set next PPMU voltage test level
		    v_test[site] = v_test[site] - (v_test[site] - v_max_fail[site]) / 2;
		}

		// check for end of search
		float search_delta_v = v_max_pass[site] - v_max_fail[site];
		if (FLOAT_ABSOLUTE(search_delta_v) < PPMU_SEARCH_RESOLUTION) {
		    Measurement[site] = v_max_pass[site];
		    TR_DEBUG2(EV_PPMU_SEARCH, BIT_0, 0, "Last PASS value for site %d = %gV", site, v_max_pass[site]);
		    Result[site] = TRUE;
		    site_done[site] = TRUE;
		    SStatus[site] = SRCH_PASS;
		}

		if (site_done[site] == FALSE)
		    TR_DEBUG2(EV_PPMU_SEARCH, BIT_0, 0, "Next PPMU test level for site %d = %gV", site, v_test[site]);
	    }
	}

	// set PPMU to the next voltage levels for all sites
	ev_delay (delay);

	// check the active sites for "done"
	all_sites_done = TRUE;
	TPAChannelIterator DLoop(PinDef, TRUE);
	while ((TestPin = DLoop.Next()) != TR_NULL_PIN) {
	    site = DLoop.Site();
	    if (site_done[site] == FALSE) {
	        all_sites_done = FALSE;
		break;
	    }
	}

	if (func_test_aborted) {
	    all_sites_done = TRUE;
	    Measurement = TR_NO_FLOAT;
	    Result = FALSE;
	    SStatus = RESET_FAIL;
	}

    } // end while (!search_done)

    // restore PPMU voltage to "reset" value
    v_test = VReset;
    ev_delay (delay);

    RTTS_TRACE0(EV_PPMU_SEARCH, "EVe_PpmuSearch::Execute() complete");
}

#endif  // defined(TPA)

#if defined(ENVISION_TC)


#endif
