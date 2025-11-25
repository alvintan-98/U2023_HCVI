/* *****************************************************************************

    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Scott Slocum,  Date 6-11-92

    Purpose: RTTS routine for ev_get_error_log and data collection routine
		for functional patterns.

    Example:

    Performance:



    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      07-01-93  -bed-   Added code to support D100.
      07-19-93  -bed-   Changed ifdef to support D50.
	07-28-93 .JNN. Removed MM and D100 register references from the D50 builds.
      08-25-93 -bed- Changed ifdef to remove second iteration of ev_get_error_log().
      11-22-93 -bed- Fixed faemm extraction from FAEMM register for D100.
      01-04-94 -bed- Updated D50 register references.
       4-12-95  vas  Revised to use EV_ALLPIN_WRITE macro
      06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

   ***************************************************************************** */
#include <rtts_stubs.h>
#include <tpa_context.h>

#if !defined(MULTI_BOOLEAN_HXX)
#endif
#if !defined(pattern_exec_hxx)
#include <pattern_exec.hxx>
#endif


/*
 * First dimension is accessed by TGENX events. Second dimension corresponds to FailA/B information from
 * the response log (FALOGD). The extra (fifth) column is indexed when Master Mask condition is set.
 * Content is the pass / fail status enumeration which will be translated into datalog pass/fail characters
 * in the datalog output.
 *
 * The FailA/B information is as follows:
 *
 *     Table 1 : EWM Close Window FAILS
 *   
 *    FAILA/B            Event Code = Close_window
 *      0                PASS
 *      1                FAIL expect LOW / FAIL expect VALID
 *      2                FAIL expect HIGH
 *      3                FAIL expect FLOAT
 *   
 *    Table 2 : EWM Edge Mode FAILS
 *   
 *    FAILA/B            All other compare event codes
 *      0                PASS
 *      1                FAIL ct1 strobe
 *      2                FAIL ct2 strobe
 *      3                FAIL ct1 strobe and FAIL ct2 
 */

/*
 * First dimension is accessed by TGENZ events. Second dimension corresponds to FailA/B information from
 * the response log (FALOGD16).
 * Content is the pass / fail status enumeration which will be translated into datalog pass/fail characters
 * in the datalog output.
 *
 * The FailA/B information is as follows:
 *
 *      0                PASS
 *      1                FAIL ct1 OR ct2 strobe
 *      2                FAIL ct3 OR ct4 strobe
 *      3                FAIL ct1 OR ct2 strobe AND FAIL ct3 OR ct4 strobe 
 */

static ev_RTLS_func_results eve_SVM_DVM_PassFail[32][2] = {                 // Vx4 hardware
	/* Pass */		/* Fail */
	FR_DONT_CARE,		FR_DONT_CARE,		  /* EV_NOA       0  */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      1  */   
	FR_DONT_CARE,		FR_DONT_CARE,		  /* EV_LOW       2  */   
	FR_DONT_CARE,		FR_DONT_CARE,		  /* EV_HIGH      3  */   
	FR_DONT_CARE,		FR_DONT_CARE,		  /* EV_OFF       4  */   
	FR_DONT_CARE,		FR_DONT_CARE,		  /* EV_ON        5  */   
	FR_DONT_CARE,		FR_DONT_CARE,		  /* EV_ON_LOW    6  */   
	FR_DONT_CARE,		FR_DONT_CARE,		  /* EV_ON_HIGH   7  */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      8  */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      9  */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      10 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      11 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      12 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      13 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      14 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      15 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      16 */   
	PASS_EDGE_FLOAT,	FAIL_EDGE_FLOAT,	  /* EV_ES1_FLOAT 17 */   
	PASS_EDGE_LOW,		FAIL_EDGE_LOW,		  /* EV_ES1_LOW   18 */   
	PASS_EDGE_HI,		FAIL_EDGE_HI,		  /* EV_ES1_HIGH  19 */   
	PASS_VALID_LEVEL,	FAIL_VALID_LEVEL,	  /* EV_OW_VALID  20 */   
	PASS_FLOAT_WINDOW,	FAIL_FLOAT_WINDOW,	  /* EV_OW_FLOAT  21 */   
	PASS_ACTIVE_WINDOW_LOW,	FAIL_ACTIVE_WINDOW_LOW,	  /* EV_OW_LOW    22 */   
	PASS_ACTIVE_WINDOW_HI,	FAIL_ACTIVE_WINDOW_HI,	  /* EV_OW_HIGH   23 */   
	PASS_EDGE_VALID,	FAIL_EDGE_VALID,	  /* EV_ES_VALID  24 */   
	PASS_EDGE_FLOAT,	FAIL_EDGE_FLOAT,	  /* EV_ES2_FLOAT 25 */   
	PASS_EDGE_LOW,		FAIL_EDGE_LOW,		  /* EV_ES2_LOW   26 */   
	PASS_EDGE_HI,		FAIL_EDGE_HI,		  /* EV_ES2_HIGH  27 */   
	FR_DONT_CARE,   	FR_DONT_CARE,		  /* EV_WIN       28 */   
	PASS_EDGE_FLOAT,	FAIL_EDGE_FLOAT,	  /* EV_ES3_FLOAT 29 ** */
	PASS_EDGE_LOW,		FAIL_EDGE_LOW,		  /* EV_ES3_LOW   30 ** */
	PASS_EDGE_HI,		FAIL_EDGE_HI,		  /* EV_ES3_HIGH  31 ** */
   
    // ** Hardware codes 29, 30, and 31 do not exist.  ES3 strobes are only valid for CT1 and CT3 while ES2 strobes
    //    are only valid for CT2 and CT4.  Both ES2 and ES3 share the same TGENY code 25, 26, and 27.  Therefore, the
    //    consumer of this array needs to offset the index by 4 for codes 25, 26, 27.    
};

static boolean eve_is_compare[32] = {       // Vx4
	FALSE,	/* EV_NOA       0      */   
	FALSE,	/* INVALID      1      */   
	FALSE,	/* EV_LOW       2      */   
	FALSE,	/* EV_HIGH      3      */   
	FALSE,	/* EV_OFF       4      */   
	FALSE,	/* EV_ON        5      */   
	FALSE,	/* EV_ON_LOW    6      */   
	FALSE,	/* EV_ON_HIGH   7      */   
	FALSE,	/* INVALID      8      */   
	FALSE,	/* INVALID      9      */   
	FALSE,	/* INVALID      10     */   
	FALSE,	/* INVALID      11     */   
	FALSE,	/* INVALID      12     */   
	FALSE,	/* INVALID      13     */   
	FALSE,	/* INVALID      14     */   
	FALSE,	/* INVALID      15     */   
	FALSE,	/* INVALID      16     */   
	TRUE,	/* EV_ES1_FLOAT 17     */   
	TRUE,	/* EV_ES1_LOW   18     */   
	TRUE,	/* EV_ES1_HIGH  19     */   
	TRUE,	/* EV_OW_VALID  20     */   
	TRUE,	/* EV_OW_FLOAT  21     */   
 	TRUE,	/* EV_OW_LOW    22     */   
	TRUE,	/* EV_OW_HIGH   23     */   
	TRUE,   /* EV_ES_VALID  24     */   
        TRUE,   /* EV_ES2_FLOAT 25     */   
        TRUE,   /* EV_ES2_LOW   26     */   
        TRUE,   /* EV_ES2_HIGH  27     */   
        TRUE,   /* EV_WIN       28     */   
        TRUE,   /* EV_ES3_FLOAT 29 **  */
        TRUE,   /* EV_ES3_LOW   30 **  */
        TRUE,   /* EV_ES3_HIGH  31 **  */
};

#define EVe_PINS_PER_PECVX 		16
#define EVe_VECTORS_PER_REG 		4
#define EVe_DATA_BITS_PER_PIN 		8
#define EVe_PASS_CONDITION		0
#define EVe_DONT_CARE_CONDITION		4
#define EVe_PAT_SEL_CPM			0
#define EVe_PAT_SEL_DPM			1
#define EVe_PAT_SEL_SS			2
#define EVe_PAT_SEL_APG			3
#define EVe_PAT_SEL_SEND		4	/* FALSE pattern select */

static boolean 
EVe_HasFail (ev_RTLS_func_results fail_status)
{
    if ((fail_status >= FAIL_ACTIVE_WINDOW_LOW) && (fail_status < FR_INVALID_RESULT)) {
	return TRUE;
    } 
    return FALSE;
}

static boolean 
EVe_Passes (ev_RTLS_func_results fail_status)
{
    if ((fail_status > FR_DONT_CARE) && (fail_status < FAIL_ACTIVE_WINDOW_LOW)) {
	return TRUE;
    } 
    return FALSE;
}

/* evR_GetLtsaSVM (VX4) */

static int
evR_GetLtsaSVM (int channel, int FailCpmAddr, int FailDpmAddr, int /*count*/)
{
    evReg.Write (CPMPTR_D2, channel, FailCpmAddr);
    unsigned32 vector = evReg.Read (FACPM, channel);
    TR_DEBUG4 (EV_GET_ERROR_LOG, BIT_1, FALSE, "Wrote channel %d CPMPTR_D2 to = %d (0x%03X) FACPM = 0x%X (SVM)", channel, FailCpmAddr, FailCpmAddr, vector);

    unsigned32 ltsa = (vector >> ((3 - (FailCpmAddr % EVe_VECTORS_PER_REG)) * EVe_DATA_BITS_PER_PIN)) & 0x3F;
    int active_pat = ((vector >> ((3 - (FailCpmAddr % EVe_VECTORS_PER_REG)) * EVe_DATA_BITS_PER_PIN)) & 0xC0) >> 6;

    if ((active_pat == EVe_PAT_SEL_DPM) && (evReg.Read (PMDP, channel) & 1))
	active_pat = EVe_PAT_SEL_SEND;

    if (active_pat == EVe_PAT_SEL_DPM) {
	evReg.Write (DPASTR, channel, FailDpmAddr);
	vector = evReg.Read (FADPM, channel);
	TR_DEBUG3 (EV_GET_ERROR_LOG, BIT_1, FALSE, "Wrote channel %d DPASTR to = %d, FADPM = 0x%X", channel, FailDpmAddr, vector);
	ltsa = (vector >> ((3 - (FailDpmAddr % EVe_VECTORS_PER_REG)) * EVe_DATA_BITS_PER_PIN)) & 0x3F;
    }
    else if (active_pat == EVe_PAT_SEL_SS) {
// help - not sure what to do here
//    	ltsa &= 0xFC;
//    	evReg.Write (LGPTR, channel, count);
//    	unsigned32 falogd = evReg.Read (FALOGD, channel);
//    	falogd = falogd >> (((count % EVe_FAILED_VECTORS_PER_REG) * EVe_FAIL_BITS_PER_PIN) + 2) & 3;
//    	ltsa |= falogd;
    }
    else if ((active_pat == EVe_PAT_SEL_APG) || (active_pat == EVe_PAT_SEL_SEND)) {
// help - not sure what to do here
//	ltsa &= 0xFE;
//    	evReg.Write (FALOGP, channel, count);
//    	unsigned32 falogd = evReg.Read (FALOGD, channel);
//    	falogd = falogd >> (((count % EVe_FAILED_VECTORS_PER_REG) * EVe_FAIL_BITS_PER_PIN) + 2) & 1;
//    	ltsa |= falogd;
    }
    TR_DEBUG3 (EV_GET_ERROR_LOG, BIT_4, 0, "Vector = 0x%x, LTSA = %d, active_pat = %d", vector, ltsa, active_pat);

    return ltsa;
}

/* evR_GetLtsaDVM (VX4) */

static void
evR_GetLtsaDVM (int channel, int log_pointer, int *ltsa)
{
    for (int cycle = EVe_A_CYCLE; cycle <= EVe_B_CYCLE; cycle++) {
	evReg.Write (LGPTR, 0, log_pointer++);
	int FailCpmAddr = evReg.Read (CPMALD, channel) & 0xFFF; /* This read does the log dump */
	int FailDpmAddr = evReg.Read (_DPMAL, channel) & 0xFFFFFFF;

	/* CPM */
	evReg.Write (CPMPTR_D2, channel, FailCpmAddr);
	unsigned32 cpm_vector = evReg.Read (FACPM, channel);

	int cpm_shift = (3 - (FailCpmAddr % EVe_VECTORS_PER_REG)) * EVe_DATA_BITS_PER_PIN;
	ltsa[cycle] = (cpm_vector >> cpm_shift) & 0x3F;
	int active_pat = (cpm_vector >> (cpm_shift + EVe_DATA_BITS_PER_PIN)) & 0x3;

	/* DPM */
	unsigned32 dpm_vector =  0;
	if (active_pat == EVe_PAT_SEL_DPM) {
	    evReg.Write (DPASTR, channel, FailDpmAddr);
	    dpm_vector = evReg.Read (FADPM, channel);

	    int dpm_shift = (3 - (FailDpmAddr % EVe_VECTORS_PER_REG)) * EVe_DATA_BITS_PER_PIN;
	    ltsa[cycle] = (dpm_vector >> (dpm_shift + EVe_DATA_BITS_PER_PIN)) & 0x3F;
	}

	TR_DEBUG8 (EV_GET_ERROR_LOG, BIT_4, 0, "%s cycle DVM channel %4d CPM = 0x%08X (addr = %03X), DPM = 0x%08X (addr = %07X), LTSA = %d (sel = %d)", 
		cycle == EVe_A_CYCLE ? "A" : "B", channel, cpm_vector, FailCpmAddr, dpm_vector, FailDpmAddr, ltsa[cycle], active_pat);
    }
}

/* evR_CollectPerPinFailSVM (VX4) */

static void
evR_CollectPerPinFailSVM (int channel, int32 &channel_fail, int ltsa, int /*count*/, int log_ptr_loc, boolean pec_failed, ev_multi_int32 &fail_ab, int site)
{
    int32 MasterMask = (evReg.Read (FAPFM, channel) >> ((channel % (EVe_PINS_PER_PECVX)) * 2)) & 1;       // Look for pin masking conditions.
    if (MasterMask) {
	channel_fail = FR_DONT_CARE;
	TR_DEBUG1 (EV_GET_ERROR_LOG, BIT_4, 0, "MasterMask = %d", MasterMask);
	return;
    }
    evReg.Write (FATSPTR, channel, EVr_FATSPTR_WP | ltsa);	
    unsigned32 fatg12ev = evReg.Read (FATG12EV, channel);
    unsigned32 fatg34ev = evReg.Read (FATG34EV, channel);
    int32 tg1_evt = fatg12ev & 0x1F;
    int32 tg2_evt = (fatg12ev & 0x1F0000) >> 16;
    int32 tg3_evt = fatg34ev & 0x1F;
    int32 tg4_evt = (fatg34ev & 0x1F0000) >> 16;

    /* create an unique number for ES3 events */
    if ((tg1_evt >= 25) && (tg1_evt <= 27)) tg1_evt += 4;
    if ((tg3_evt >= 25) && (tg3_evt <= 27)) tg3_evt += 4;
    
    TR_DEBUG7 (EV_GET_ERROR_LOG, BIT_4, 0, "TG1,2,3,4 = %d, %d, %d, %d (0x%X, 0x%X), pin masking = 0x%X", 
	       tg1_evt, tg2_evt, tg3_evt, tg4_evt, fatg12ev, fatg34ev, MasterMask);

    char fail_condition = 0;
    unsigned32 failsreg = 0;
    if (pec_failed) {
	evReg.Write (LGPTR, channel, log_ptr_loc);
	failsreg = evReg.Read (FAILSD16, channel);
	fail_condition = (failsreg >> ((channel % 16) * 2)) & 0x3; // FAILSD16 contains fail data from one cycle for 16 pins
    }
    if (fail_condition) {
	fail_ab[site] = 0x1; /* A cycle fail (SVM mode) */
    }
    
    TR_DEBUG5 (EV_GET_ERROR_LOG, BIT_4, 0, "lgptr = %d, failsreg = 0x%X, fail condition = 0x%X, fail_ab[%d] = %d", 
	       log_ptr_loc, failsreg, fail_condition, site, fail_ab.GetValue(site));

    /*
     * The fail_condition information (read from FAILSD16) is as follows:
     *      0                PASS
     *      1                FAIL ct1 OR ct2 strobe
     *      2                FAIL ct3 OR ct4 strobe
     *      3                FAIL ct1 OR ct2 strobe AND FAIL ct3 OR ct4 strobe
     */
    ev_RTLS_func_results tg1_status = eve_SVM_DVM_PassFail[tg1_evt][(fail_condition & 0x1) ? 1 : 0];
    ev_RTLS_func_results tg2_status = eve_SVM_DVM_PassFail[tg2_evt][(fail_condition & 0x1) ? 1 : 0];
    ev_RTLS_func_results tg3_status = eve_SVM_DVM_PassFail[tg3_evt][(fail_condition & 0x2) ? 1 : 0];
    ev_RTLS_func_results tg4_status = eve_SVM_DVM_PassFail[tg4_evt][(fail_condition & 0x2) ? 1 : 0];
    TR_DEBUG2 (EV_GET_ERROR_LOG, BIT_4, 0, "tg1_status = %d, tg2_status = %d", tg1_status, tg2_status);
    TR_DEBUG2 (EV_GET_ERROR_LOG, BIT_4, 0, "tg3_status = %d, tg4_status = %d", tg3_status, tg4_status);
    channel_fail = FR_INVALID_RESULT;

    if ((tg1_status == FR_INVALID_RESULT) || (tg2_status == FR_INVALID_RESULT) ||
	(tg3_status == FR_INVALID_RESULT) || (tg4_status == FR_INVALID_RESULT)) {
	channel_fail = FR_INVALID_RESULT;
	return;
    }

    if (fail_condition) {
	int total_fails = 0;
	boolean tg1_failed = EVe_HasFail (tg1_status);
	boolean tg2_failed = EVe_HasFail (tg2_status);
	boolean tg3_failed = EVe_HasFail (tg3_status);
	boolean tg4_failed = EVe_HasFail (tg4_status);
	if (tg1_failed) total_fails++;
	if (tg2_failed) total_fails++;
	if (tg3_failed) total_fails++;
	if (tg4_failed) total_fails++;

	if (total_fails >= 2) {
	    channel_fail = MULTIPLE_STROBES_FAILED;
	    return;
	}
	else if (total_fails == 1) {
	    // there is only one fail and fail_condition is set
	    // find which TG event has failed
	    if (tg1_failed) {
		channel_fail = tg1_status;
		return;
	    }
	    if (tg2_failed) {
		channel_fail = tg2_status;
		return;
	    }
	    if (tg3_failed) {
		channel_fail = tg3_status;
		return;
	    }
	    if (tg4_failed) {
		channel_fail = tg4_status;
		return;
	    }
	}
	else {	// (total_fails == 0)
	    channel_fail = FR_INVALID_RESULT;
	    return;
	}
    }
    else {
	int num_compare_markers = 0;
	if (eve_is_compare[tg1_evt]) num_compare_markers++;
	if (eve_is_compare[tg2_evt]) num_compare_markers++;
	if (eve_is_compare[tg3_evt]) num_compare_markers++;
	if (eve_is_compare[tg4_evt]) num_compare_markers++;

	if (num_compare_markers >= 1) {
	    int total_passes = 0;
	    boolean tg1_passed = EVe_Passes (tg1_status);
	    boolean tg2_passed = EVe_Passes (tg2_status);
	    boolean tg3_passed = EVe_Passes (tg3_status);
	    boolean tg4_passed = EVe_Passes (tg4_status);
	    if (tg1_passed) total_passes++;
	    if (tg2_passed) total_passes++;
	    if (tg3_passed) total_passes++;
	    if (tg4_passed) total_passes++;

	    if (total_passes >= 2) {
		channel_fail = MULTIPLE_STROBES_PASSES;
		return;
	    }
	    else if (total_passes == 1) {
		// there is only one compare maker and it has passed
		// find which TG event has passed
		if (tg1_passed) {
		    channel_fail = tg1_status;
		    return;
		}
		if (tg2_passed) {
		    channel_fail = tg2_status;
		    return;
		}
		if (tg3_passed) {
		    channel_fail = tg3_status;
		    return;
		}
		if (tg4_passed) {
		    channel_fail = tg4_status;
		    return;
		}
	    }
	    else {	// (total_passes == 0)
		// num_compare_markers >= 1, but neither of them have passed (also fail_condition == FALSE)
		channel_fail = FR_INVALID_RESULT;
		return;
	    }
	}
	// Neither TG passed, but nothing has failed as well (mean no-action for all TGs)
	channel_fail = FR_DONT_CARE;
	return;
    }
}

/* evR_CollectPerPinFailDVM (VX4) */

static void
evR_CollectPerPinFailDVM (int channel, int32 &channel_fail, int32 &channel_bfail, int *ltsa, int /*count*/, int log_ptr_loc, boolean pec_failed, ev_multi_int32 &fail_ab, int site)
{
    int32 MasterMask = (evReg.Read (FAPFM, channel) >> ((channel % EVe_PINS_PER_PECVX) * 2)) & 1;
    TR_DEBUG1 (EV_GET_ERROR_LOG, BIT_4, 0, "pin masking = 0x%X", MasterMask);
    char fail_condition = EVe_DONT_CARE_CONDITION;
    if (MasterMask) {
	channel_fail = FR_DONT_CARE;
	channel_bfail = FR_DONT_CARE;
    } else {
	int *fail_status[EVe_B_CYCLE + 1];
	fail_status[EVe_A_CYCLE] = &channel_fail;
	fail_status[EVe_B_CYCLE] = &channel_bfail;

	for (int cycle = EVe_A_CYCLE; cycle <= EVe_B_CYCLE; cycle++) {
	    unsigned32 failsreg = 0;
	    if (pec_failed) {
		evReg.Write (LGPTR, channel, log_ptr_loc++);             /* Each cycle's log is in a separate location, so increment the pointer */
		failsreg = evReg.Read (FAILSD16, channel);    /* FAILSD16 contains fail data from one cycle for 16 pins */
		fail_condition = failsreg >> ((channel % 16) * 2) & 0x3; /* Get the fail bit for this pin */
	    }
	    if (fail_condition) {
		if (cycle & 1)
		    fail_ab[site] = fail_ab.GetValue(site) | 0x2; /* B cycle fail */
		else 
		    fail_ab[site] = fail_ab.GetValue(site) | 0x1; /* A cycle fail */
	    }
	    TR_DEBUG6 (EV_GET_ERROR_LOG, BIT_4, 0, 
		       "cycle %s, lgptr = %d, failsreg = 0x%X, fail condition = 0x%X, fail_ab[%d] = 0x%X", 
		       (cycle == EVe_A_CYCLE) ? "A" : "B", log_ptr_loc - 1, failsreg, fail_condition, site, fail_ab.GetValue(site));
	    
	    evReg.Write (FATSPTR, channel, EVr_FATSPTR_WP | ltsa[cycle]);	
	    unsigned32 fatg12ev = evReg.Read (FATG12EV, channel);
	    unsigned32 fatg34ev = evReg.Read (FATG34EV, channel);
	    int32 tg1_evt = fatg12ev & 0x1F;
	    int32 tg2_evt = (fatg12ev & 0x1F0000) >> 16;
	    int32 tg3_evt = fatg34ev & 0x1F;
	    int32 tg4_evt = (fatg34ev & 0x1F0000) >> 16;

	    /* create an unique number for ES3 events */
	    if ((tg1_evt >= 25) && (tg1_evt <= 27)) tg1_evt += 4;
	    if ((tg3_evt >= 25) && (tg3_evt <= 27)) tg3_evt += 4;
	    
	    TR_DEBUG7 (EV_GET_ERROR_LOG, BIT_4, 0, "TG1,2,3,4 = %d, %d, %d, %d (0x%X, 0x%X), pin masking = 0x%X", 
		       tg1_evt, tg2_evt, tg3_evt, tg4_evt, fatg12ev, fatg34ev, MasterMask);

	    /*
	     * The fail_condition information (read from FAILSD16) is as follows:
	     *      0                PASS
	     *      1                FAIL ct1 OR ct2 strobe
	     *      2                FAIL ct3 OR ct4 strobe
	     *      3                FAIL ct1 OR ct2 strobe AND FAIL ct3 OR ct4 strobe
	     */
	    ev_RTLS_func_results tg1_status = eve_SVM_DVM_PassFail[tg1_evt][(fail_condition & 0x1) ? 1 : 0];
	    ev_RTLS_func_results tg2_status = eve_SVM_DVM_PassFail[tg2_evt][(fail_condition & 0x1) ? 1 : 0];
	    ev_RTLS_func_results tg3_status = eve_SVM_DVM_PassFail[tg3_evt][(fail_condition & 0x2) ? 1 : 0];
	    ev_RTLS_func_results tg4_status = eve_SVM_DVM_PassFail[tg4_evt][(fail_condition & 0x2) ? 1 : 0];
	    TR_DEBUG2 (EV_GET_ERROR_LOG, BIT_4, 0, "tg1_status = %d, tg2_status = %d", tg1_status, tg2_status);
	    TR_DEBUG2 (EV_GET_ERROR_LOG, BIT_4, 0, "tg3_status = %d, tg4_status = %d", tg3_status, tg4_status);

	    if ((tg1_status == FR_INVALID_RESULT) || (tg2_status == FR_INVALID_RESULT) ||
		(tg3_status == FR_INVALID_RESULT) || (tg4_status == FR_INVALID_RESULT)) {
		*fail_status[cycle] = FR_INVALID_RESULT;
		continue;	// with next cycle
	    }
	    else {
		if (fail_condition) {
		    int total_fails = 0;
		    boolean tg1_failed = EVe_HasFail (tg1_status);
		    boolean tg2_failed = EVe_HasFail (tg2_status);
		    boolean tg3_failed = EVe_HasFail (tg3_status);
		    boolean tg4_failed = EVe_HasFail (tg4_status);
		    if (tg1_failed) total_fails++;
		    if (tg2_failed) total_fails++;
		    if (tg3_failed) total_fails++;
		    if (tg4_failed) total_fails++;

		    if (total_fails >= 2) {
			*fail_status[cycle] = MULTIPLE_STROBES_FAILED;
			continue;	// with next cycle
		    }
		    else if (total_fails == 1) {
			// there is only one fail and fail_condition is set
			// find which TG event has failed
			if (tg1_failed) {
			    *fail_status[cycle] = tg1_status;
			    continue;	// with next cycle
			}
			if (tg2_failed) {
			    *fail_status[cycle] = tg2_status;
			    continue;	// with next cycle
			}
			if (tg3_failed) {
			    *fail_status[cycle] = tg3_status;
			    continue;	// with next cycle
			}
			if (tg4_failed) {
			    *fail_status[cycle] = tg4_status;
			    continue;	// with next cycle
			}
		    }
		    else {	// (total_fails == 0) {
			*fail_status[cycle] = FR_INVALID_RESULT;
			continue;	// with next cycle
		    }
		}
		else {
		    int num_compare_markers = 0;
		    if (eve_is_compare[tg1_evt]) num_compare_markers++;
		    if (eve_is_compare[tg2_evt]) num_compare_markers++;
		    if (eve_is_compare[tg3_evt]) num_compare_markers++;
		    if (eve_is_compare[tg4_evt]) num_compare_markers++;

		    if (num_compare_markers >= 1) {
			int total_passes = 0;
			boolean tg1_passed = EVe_Passes (tg1_status);
			boolean tg2_passed = EVe_Passes (tg2_status);
			boolean tg3_passed = EVe_Passes (tg3_status);
			boolean tg4_passed = EVe_Passes (tg4_status);
			if (tg1_passed) total_passes++;
			if (tg2_passed) total_passes++;
			if (tg3_passed) total_passes++;
			if (tg4_passed) total_passes++;

			if (total_passes >= 2) {
			    *fail_status[cycle] = MULTIPLE_STROBES_PASSES;
			    continue;	// with next cycle
			}
			else if (total_passes == 1) {
			    // there is only one compare maker and it has passed
			    // find which TG event has passed
			    if (tg1_passed) {
				*fail_status[cycle] = tg1_status;
				continue;	// with next cycle
			    }
			    if (tg2_passed) {
				*fail_status[cycle] = tg2_status;
				continue;	// with next cycle
			    }
			    if (tg3_passed) {
				*fail_status[cycle] = tg3_status;
				continue;	// with next cycle
			    }
			    if (tg4_passed) {
				*fail_status[cycle] = tg4_status;
				continue;	// with next cycle
			    }
			}
			else {	// (total_passes == 0)
			    // num_compare_markers >= 1, but neither of them have passed (also fail_condition == FALSE)
			    channel_fail = FR_INVALID_RESULT;
			    return;
			}
		    }
		    // Neither TG passed, but nothing has failed as well (mean no-action for all TGs)
		    *fail_status[cycle] = FR_DONT_CARE;
		    continue;	// with next cycle
		}
	    }
	}	/* for (int cycle = EVe_A_CYCLE; ...) */
	TR_DEBUG2 (EV_GET_ERROR_LOG, BIT_4, 0, "channel_fail = %d, channel_bfail = %d", channel_fail, channel_bfail);
    }
}

/*
 * This routine should only be called when NOT in fail only mode. (VX4)
 */
void evR_collect_func_data (
	int32             pgid, 	// Expands this pgid into tester channels based on ActiveSites.
	int32             count, 	// TSTCA count as full rate.
	EVe_TPResultInfo &info,  	// Number of channels processed, and cycle A/B information for DVM mode
	int32            *pins,		// Pgids processed
	int32            *fails, 			
	int32            *b_fails,
	ev_multi_int32     &fail_ab)
{
    TR_DEBUG4 (EV_GET_ERROR_LOG, BIT_0, 0, 
	    "Enter non fail only evR_collect_func_data(%d, %d, %d, %X)", pgid, count, info.result_size, fails);

    ev_multi_boolean sites_processed = FALSE;
    boolean first_site = TRUE;
    TPAPinIterator Loop(pgid);
    int32 pin;    
    while ((pin = Loop.Next()) != TR_NULL_PIN) {
        int32 channel;
        TPASinglePinIterator SLoop(pin);

        while ((channel = SLoop.Next()) != TR_NULL_PIN) {
            TR_DEBUG2 (EV_GET_ERROR_LOG, BIT_4, 0, "\nIn evR_collect_func_data() Pin = %d (channel %d)", pin, channel);

	    /*
	     * Only process valid pins which failed. In addition, stop processing pins that belongs to sites
	     * which exceeded the users datalogging requirements (in terms of number of datalog they want
	     * to see).
	     */
	    int site = cxt -> PinToSite[channel];
	    if ((site != ev_NoSite) && (cxt -> ActiveSites.IsSiteSet (site) || cxt -> GetSiteManager().IsActiveSharedChannel(channel))) {
		int dvm_bit = 0x40;
		if (evReg.Read (PMDG, channel) & dvm_bit) {     // DVM
		    int32 ltsa[EVe_B_CYCLE + 1];
		    evR_GetLtsaDVM (channel, count * 2, ltsa);
		    evR_CollectPerPinFailDVM (channel, fails[channel], b_fails[channel], ltsa, count, count * 2, TRUE, fail_ab, site);

		} else {                                        // SVM
		    evReg.Write (LGPTR, 0, count);

		    /* Need to read the logs for each channel */
		    int FailCpmAddr = evReg.Read (CPMALD, channel) & 0xFFF; /* This read does the log dump */
		    TR_DEBUG3 (EV_GET_ERROR_LOG, BIT_1, FALSE, "Failing SVM CPM absolute address is %d (%03X) on channel %d", FailCpmAddr, FailCpmAddr, channel);

		    int FailDpmAddr = evReg.Read (_DPMAL, channel) & 0xFFFFFFF;
		    TR_DEBUG3 (EV_GET_ERROR_LOG, BIT_1, FALSE, "Failing SVM DPM absolute address is %d (%03X) on channel %d", FailDpmAddr, FailDpmAddr, channel);

	            int32 ltsa = evR_GetLtsaSVM (channel, FailCpmAddr, FailDpmAddr, count);
		    evR_CollectPerPinFailSVM (channel, fails[channel], ltsa, count, count, TRUE, fail_ab, site);
		}
		TR_DEBUG4 (EV_GET_ERROR_LOG, BIT_4, 0, "fails[%d] = %d, fail_ab[%d] = 0x%X", channel, fails[channel], site, fail_ab.GetValue(site));
		if (pins != NULL) pins[channel] = pin;
	    }
	}
	info.result_size++;	       /* Next pin, please.			 */
    }

    TR_DEBUG4 (EV_GET_ERROR_LOG, BIT_0, 0, "Exit  evR_collect_func_data(%d, %d, %d, 0x%X)",
		pgid, count, info.result_size, fails);
}


int32 ev_get_error_log ( tr_tpa_number /*tpa*/, int32 pgid, int32 start, int32
                        stop, tr_int_array rec_sizes, tr_read_block_size s_size, tr_int_array
                        rec, tr_read_block_size r_size)
{
    RTTS_TRACE7 (EV_GET_ERROR_LOG, "Enter ev_get_error_log (%d, %d, %d, %X, %d, %X, %d)",
			pgid, start, stop, rec_sizes, s_size, rec, r_size);

    if ((rec_sizes == NULL) || (rec == NULL))
	return 0;
    int32 logged_count = tr_read_b (TSTCA, 0);

    if ((start < 0) || (stop < start))
	return 0;

    int NumCounts = stop - start + 1;
    if (s_size < NumCounts)			/* input error */
	return 0;

    if (NumCounts > EV_MAX_LOG_SIZE)		/* greater than log size */
	return logged_count;

    int channel;
    int NumPins = 0;
    TPAChannelIterator Loop(pgid, TRUE);
    while ((channel = Loop.Next()) != TR_NULL_PIN) {
	    NumPins ++;
    }

    if (NumPins == 0)				/* input error */
	return 0;

    if (r_size < (NumPins * NumCounts))		/* input error */
	return 0;

    int32 *ct1_ptr = rec;
    int32 counter = 0;
    EVe_TPResultInfo tpinfo;
    EVe_TestPatternsResult result;
    for (int ii = start; ii <= stop; ii++) {
	int32 *ct2_ptr = ct1_ptr + PINS_PER_TPA;
	tpinfo.result_size = rec_sizes[counter];
	//evR_collect_func_data (pgid, ii, rec_sizes[counter], NULL, ct1_ptr, ct2_ptr);
	evR_collect_func_data (pgid, ii, tpinfo, NULL, ct1_ptr, ct2_ptr, result.fail_AB);
	ct1_ptr += (PINS_PER_TPA * 2);
	counter++;
    }
    return logged_count;
}

/* ***************************************************************************** */
