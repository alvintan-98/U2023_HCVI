// Copyright (C) LTX Corp. 1994-2001
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_CurrentPsPattern.cxx
// Created: Dec 16, 1994
// Description:
//
// History:
//    12-27-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     2-03-95  vas  Code revisions
//     2-14-95  vas  Added datalogging code
//     3-17-95  vas  Corrected TEST limit checking (did not use TR_NO_FLOAT as a limit)
//     5-22-95  JFA  Added support for Callbacks, and fixed trace problems.
//     5-31-95  vas  Revised call of adc_measure()
//     6-26-95  JWY  Added ParamCheck()
//    10-20-95  JFA  Corrected Minor ID computation, per site, during datalog.
//    11-06-95  vas  Revised for D100 multiple TPAs
//    11-30-95  vas  Revised initialization of ETIC variables
//    12-05-95  vas  Corrected missing FAIL indication in DataLog for pin data
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//     4-08-97  RST  Added AutoProfiler.
//     1-31-97  JFA  Added Test Column name option.
//    12-05-97  vas  Revised to remove compiler warnings.
//     3- 3-98  JFA  Corrected Multisite datalog problem.
//     8-11-98  al   Added Simulation mode.
//     7-30-98  vas  Fusion HF Synchro DPS integration (SPR LTXsj20758).
//     9-09-98  vas  Fix Datalog On Trigger (SPR LTXun00036)
//     9-18-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//    12-15-99  jhj  LTXun07690: Added checks for existence of EvExecTc connection.
//     7- 5-01  JFA  Added support to datalog message.
//     9- 7-01  JFA  Allowed Datalog to be bypassed by calling Method.
//    08-11-04  glm  Added validate functions
//     1-05-05  glm  Move validate functions from stage 3 to stage 1 files
//    04-18-07  glm  Add ProfilerTimer calls
//    11-10-08  ldo  Added error check to ensure the VLSI digital model is active for dynamic current measurements.

#include <mtplib/evx_typedefs.hxx>
#include <etic/EVe_CurrentPsPattern.hxx>
#include <etic/EVe_Fifo.hxx>
#include <etic/EVe_Validate.hxx>
#include <math.h>

#ifdef TPA
#include <stdio.h>
#include <tr_typedefs.h>
#include <primitives.h> 
#include <param_limits.h>
#include <shmem_struct.h>
#include <reg_arrays.h> 
#include <tr_magic.h>      
#include <tr_reg_bit_values.h>  
#include <tpa.h>
#include <packet.h>
#include <rtts_macros.h>
#include <dutp_macros.h>
#include <rtts_stubs.h>
#include <hwp.h>
#include <pin_group.h>
#include <ev_TM_dps.hxx>
#else
#include <ev_datalog.hxx>
#include <RunTimeData.hxx>
#include <evc_RunTime.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <TestProg_TRIL.hxx>
#endif


#include <evIterator.hxx>
#include <tester_struct.h>
#include "UTLErrorHandler.hxx"

#if !defined(TPA)
/*-h- lwalign (num) 
 * 
 *      LWORD       num     - number to lword align
 * 
 *      lwalign lword aligns num.  This simply implies returning
 *      the next multiple-of-4 number if num is not a multiple of 4 yet.
 */ 

#define lwalign(num)     (((num) + 3) & ~3)


unsigned32 EVe_CurrentPsPattern::ErrorFlags = 0;

#endif

ETIC_DEFINITIONS(EVe_CurrentPsPattern);

EVe_CurrentPsPattern::
EVe_CurrentPsPattern(Action_E action,
             const EV_Pgid& pin_def,
             const ev_multi_float& i_min,
             const ev_multi_float& i_max,
             int averages,
             int num_meas_events,
             ev_RTLS_trigger_source trigger_source,
             boolean asyncmeas,
             ev_RTLS_expected expected,
             const char* log_msg,
             const ev_MinorId& minor_id,
             const char *file,
             unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    I_Min(i_min),
    I_Max(i_max),
    Average(averages),
    NumMeasEvents(num_meas_events),
    TriggerSource(trigger_source),
    AsyncMeas(asyncmeas),
    Expected(expected),
    Measurement(0.0),
    Result(TRUE)
{
    for ( int i = 0; i < EV_MAX_HW_RESOURCES; i++ ) {
        MeasVal[i] = TR_NO_FLOAT; 
	ResultAttr[i] = FALSE;
    }

     LogMsg[0] = '\0'; 
    if (log_msg != NULL && log_msg[0] != '\0')
         strcat(LogMsg,log_msg);
    else strcat(LogMsg,"PSPAT");

   SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_CurrentPsPattern);
#if !TPA
    // TM user's simulated result for TPA server to use and return
    EVe_simulated_user_result = EVt_simulated_user_result;
#endif    
}


#if !TPA
#include <rtus_stubs.h>
#include "include/tc_intp.ph"

//#########################################################################
//
//  Print data to trace or breakpoint function.
//
//#########################################################################
void EVe_CurrentPsPattern::
FormatBreakBefore(char *buf, int buflen) const
{

char line[1024];
char substring[1024];
char lbuf[1024];
ev_SiteNumber site;
boolean Meas = (boolean)(Action == MEASURE);
boolean Set = (boolean)(Action == SETUP);

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Meas)
         strcat(line,"measure_");
    else if (Set)
         strcat(line,"setup_");
    else strcat(line,"test_");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"current_ps_pattern(%s, ",EV_NS(pin_names));
    strcat(line,substring);
    /**********/
ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
boolean FirstValue = TRUE;
    if (!Meas && !Set) {
        sprintf(substring,"I_min = [");
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (!FirstValue) strcat(substring,",");
float       value = I_Min.GetValue(site);
            if (value != TR_NO_FLOAT) {
                sprintf(lbuf,"%sA", EV_NS(fabs(value) > 1e-10 ? EV_NS(feng(value)) : "0"));
                strcat(substring,lbuf);
            }
            FirstValue = FALSE;
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        sprintf(substring,"I_max = [");
        FirstValue = TRUE;
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (!FirstValue) strcat(substring,",");
float       value = I_Max.GetValue(site);
            if(value != TR_NO_FLOAT) {
                sprintf(lbuf,"%sA", EV_NS(fabs(value) > 1e-10 ? EV_NS(feng(value)) : "0"));
                strcat(substring,lbuf);
            }
            FirstValue = FALSE;
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
    }
    if (!Set) {
        /**********/
        if (Average == TR_NO_INT)
             sprintf(substring,"Average = , ");
        else sprintf(substring,"Average = %1d, ",Average);
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        sprintf(substring,"AsyncMeas = %s, ", EV_NS(evR_get_boolean(AsyncMeas)));
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (!Meas && !Set) {
        if (Expected == TR_NO_INT)
             sprintf(substring,"Expect = , ");
        else sprintf(substring,"Expect = %s, ",EV_NS(evR_get_expect_state(Expected)));
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        sprintf(substring,"Datalog_message = %s, ", EV_NS(LogMsg));
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
ev_multi_boolean result = GetResult();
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
    }
    /**********/
    if (Meas) {
        FirstValue = TRUE;
ev_multi_float measurement = GetMeasurement();
        sprintf(substring,"Measurement = [");
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (!FirstValue) strcat(substring,",");
float       value = measurement.GetValue(site);
            if (value != TR_NO_FLOAT) {
                sprintf(lbuf,"%sA", EV_NS(fabs(value) > 1e-10 ? EV_NS(feng(value)) : "0"));
                strcat(substring,lbuf);
            }
            FirstValue = FALSE;
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        sprintf(substring,"AsyncMeas = %s, ", EV_NS(evR_get_boolean(AsyncMeas)));
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
    }
    /**********/
    if (Set) {
        sprintf(substring, "TriggerSource = %s, ", EV_NS(evR_get_trigger_source(TriggerSource)));
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
} 

ev_RTLS_types EVe_CurrentPsPattern::
EticType() const
{
    if (Action == TEST)
    return EVr_RTLS_TEST;
    else
	return EVe_BaseEtic::EticType();
}

const ev_multi_float& EVe_CurrentPsPattern::
GetMeasurement() const
{
    static ev_multi_float result = 0.0;
    boolean first_tpa = TRUE; 

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
	if (tpa_bit & TpaIds)
	    if (first_tpa) {
		first_tpa = FALSE;	
		result = EticPtr[tpa_index]->Measurement;
	    } else
		result += EticPtr[tpa_index]->Measurement;

    return result;
}

const ev_multi_boolean& EVe_CurrentPsPattern::
i_GetResult() const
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
		    if ((result[site] == TRUE) && (EticPtr[tpa_index]->Result[site] == FALSE))
			result[site] = FALSE;
	    }

	    // process the test result according to the "Expected Result" parameter
	    //    EV_EX_PASS : return the actual test result
	    //    EV_EX_FAIL : complement the actual test result
	    //    EV_DONT_CARE or EX_NC: return the actual test result but the trigger processing
	    //                           in TriggerAfter() will be based on a PASS condition that
	    //                           is forced in AllSitesPassed()

	    switch (Expected) {
	    case EV_DONT_CARE: 
	      result = TRUE; 
	      break;
	    case EV_EX_FAIL:
	      result[site] = (boolean)(result[site] == FALSE);
	      break;
	    case EV_EX_PASS:
	    default:   
	      break;

	    }
	}
    }
    return result;
}


boolean EVe_CurrentPsPattern::
AllSitesPassed() const
{
    // This function is called by TriggerAfter() and sets the overall PASS/FAIL result
    // for all sites for trigger use according to the "Expected Result" parameter:
    //       EV_DONT_CARE or EX_NC: a PASS condition is forced for trigger processing

    ev_multi_boolean& result = (ev_multi_boolean&)i_GetResult();  // get the test results
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if ((Expected == EV_DONT_CARE) || (Expected == EX_NC)) result[site] = TRUE;
    	if (!result[site])
	        return FALSE;
    }
    return TRUE;
}

void EVe_CurrentPsPattern::
SetErrorFlags(unsigned32 flags) 
{ 
    ErrorFlags |= flags; 
}

boolean EVe_CurrentPsPattern::
GetErrorFlags(unsigned32 flags) 
{ 
    return (boolean) ((ErrorFlags & flags) == flags); 
} 
/* ***************************************************************************** */

#include <mtplib/mtp_proc_info.hxx>

#include <mtplib/mtp_client.hxx>
#include <mtplib/evx_msg.hxx>
#include <mtplib/evx_utils.hxx>
#include <include/sock_ipc.hxx>
#include <include/tc_cmds.h>
#include <TestProg.hxx>
#include <alloca.h>
#include <Device.hxx>

#define EVE_SETUP_PS_PATTERN    "etic.mod.eve_setup_ps_pattern"
#define EVE_PS_PATTERN_RESULTS  "etic.mod.eve_ps_pattern_results"
#define EV_NUM_INSTRUMENTS      (EVl_MAX_NUM_DPS)
#define EV_NUM_RESULTS          (EVl_MAX_NUM_DPS + EVl_MAX_NUM_CPS)
#define EV_ETIC_MOD_FILE	"/ltx/apps_modules/etic.mod"
#define EV_ETIC_MOD_FILE_NAME	"etic.mod"

#ifdef UNUSED_CADENCE
extern const char* cadence_proc_rtos; //defined in tc_intp.c
#endif // UNUSED_CADENCE

/* ***************************************************************************** */


void EVe_CadenceModuleNotFound (const char *module_name, const char *module_path_name)
{
    char buff0[256];
    char buff1[256];
    char buff2[256];
    sprintf (buff0, "This requires the Cadence module '%s', which was not found.", module_name);
    sprintf (buff1, "use module \"%s\",", module_path_name);
    sprintf (buff2, "to load the module %s.", module_path_name);
    tr_error_handler (ERR_CONTINUE, DEVICE_SUPPORT, TR, "ERROR_7_STR", 0, __FILE__, __LINE__,
	"Performing a power pin current measurement.",
	buff0, "If a Cadence test program is loaded, add the statement:",
	buff1, "otherwise, use the \"Overlay File...\" option in the optool",
	buff2, "Then save the program and reload.");
}

static char* copy_to_stack(void* vstack, void* vdata, int num_bytes)
{
    char* stack = (char*)vstack;
    char* data  = (char*)vdata; 
    for (int ii = 0; ii < num_bytes; ii++)
        *stack++ = *data++;
    return stack;
}

boolean EVe_SetupPsPattern (int *Instrument, unsigned int cps_set, unsigned16 Averages, unsigned16 NumMeas, 
                            ev_RTLS_trigger_source TrigSource)
{
    STS sts;
    SOCK_IPC* server = mtp_get_socket (eEvTC_main, sts);
    if ((server == NULL) || (sts.ok () != YES))
        return FALSE;


    //in the new process model, the proc_id for this etic may change from
    //program to program (session to session), so it has to be reinitialized
    //for each session as zero - yux 12/24/2003
    static int proc_id           = 0;
    static LWORD total_data_size = 0;
    static LWORD npatch_args     = 0; 
    static LWORD data_size       = 0; 
    static LWORD out_arg_size    = 0; 
    static LWORD conf_array      = 0;

    static pthread_t old_tid = pthread_self();
    if (!pthread_equal(old_tid, pthread_self())) //if a different thread, reinitialize static variables
        {
        old_tid = pthread_self(); //update tid
        proc_id           = 0;
        total_data_size = 0;
        npatch_args     = 0; 
        data_size       = 0; 
        out_arg_size    = 0; 
        conf_array      = 0;
        }

    if (proc_id < 1)
    {
        if (proc_id < 1) {
	    if (!EVe_CurrentPsPattern::GetErrorFlags (EV_ETIC_MOD_NOT_LOADED)) {
		EVe_CurrentPsPattern::SetErrorFlags (EV_ETIC_MOD_NOT_LOADED);
		EVe_CadenceModuleNotFound (EV_ETIC_MOD_FILE_NAME, EV_ETIC_MOD_FILE);
	    }
            return FALSE;
	}
    }
 
    boolean status = FALSE;
    LWORD* Stack = (LWORD*)alloca(total_data_size);
    // we allocate stack_size bytes, but refer to it as an array of WORDs
    // for convenience.
    MTP_PROC_CALL_T mtp_cmd = {proc_id, 0, ev_AllSites, npatch_args, data_size, out_arg_size, 0 };
    
    char *stack, *stack_begin;
    stack_begin = stack = (char*)alloca(total_data_size);
    memset( stack_begin, 0, total_data_size );
    memset( stack, 0, total_data_size );

    WORD trig_source = (WORD)TrigSource;
    memcpy( stack, &trig_source, sizeof( trig_source ));
    stack += lwalign( sizeof( trig_source ));
    memcpy( stack, &NumMeas, sizeof( NumMeas ));
    stack += lwalign(sizeof( NumMeas ));
    memcpy( stack, &Averages, sizeof( Averages ));
    stack += lwalign( sizeof( Averages ));

    WORD top = cps_set & 0xFFFF0000;
    WORD bot = cps_set & 0x0000FFFF;
    memcpy( stack, &top, sizeof( top ));
    stack += sizeof( top );
    memcpy( stack, &bot, sizeof( bot ));
    stack += sizeof( bot );

    memcpy (stack, Instrument, sizeof (int) * EV_NUM_INSTRUMENTS);
    stack += sizeof (int) * EV_NUM_INSTRUMENTS;

    const char *reply = 0;
    int reply_status = mtp_direct_proc_call (mtp_cmd, stack_begin, reply);
    if ((reply != NULL) && (reply_status == MTP_PROC_STOP) &&
        (tr_sp->reset_flag == EVs_RUN_MODE))
        status = TRUE;
    
    return status;
}

boolean
EVe_PsPatternResults(int *Instrument, unsigned int cps_set, unsigned16 NumMeas,
                     float (&MeasResults)[EV_NUM_RESULTS],
                     unsigned16 asyncmeas,
                     unsigned16 averages)
{
    STS sts;
    SOCK_IPC* server = mtp_get_socket (eEvTC_main, sts);
    if ((server == NULL) || (sts.ok () != YES))
        return FALSE;

    //in the new process model, the proc_id for this etic may change from
    //program to program (session to session), so it has to be reinitialized
    //for each session as zero - yux 12/24/2003
    static int proc_id           = 0;
    static LWORD total_data_size = 0;
    static LWORD npatch_args     = 0; 
    static LWORD data_size       = 0; 
    static LWORD out_arg_size    = 0; 
    static LWORD conf_array      = 0;

    static pthread_t old_tid = pthread_self();
    if (!pthread_equal(old_tid, pthread_self())) //if a different thread, reinitialize static variables
        {
        old_tid = pthread_self(); //update tid
        proc_id           = 0;
        total_data_size = 0;
        npatch_args     = 0; 
        data_size       = 0; 
        out_arg_size    = 0; 
        conf_array      = 0;
        }
    
    if (proc_id < 1)
    {
        if (proc_id < 1) {
	    if (!EVe_CurrentPsPattern::GetErrorFlags (EV_ETIC_MOD_NOT_LOADED)) {
		EVe_CurrentPsPattern::SetErrorFlags (EV_ETIC_MOD_NOT_LOADED);
		EVe_CadenceModuleNotFound (EV_ETIC_MOD_FILE_NAME, EV_ETIC_MOD_FILE);
	    }
            return FALSE;
	}
    }
 
    boolean status = FALSE;
    MTP_PROC_CALL_T mtp_cmd = {proc_id, 0, ev_AllSites, npatch_args, data_size, out_arg_size, 0 };

    char *stack, *stack_begin;
    stack_begin = stack = (char*)alloca(total_data_size);
    memset( stack_begin, 0, total_data_size );
    memset( stack, 0, total_data_size );
    int arg_size            = 72; // 12 INTEGERS, 4 WORDS, 1 ADDRESS, 1 blank LWORD
    int meas_results_addr   = 16;
    int meas_results_offset = 0; 

    stack = copy_to_stack(stack, &arg_size, sizeof(arg_size));
    stack = copy_to_stack(stack, &meas_results_addr, sizeof(meas_results_addr));
    stack = copy_to_stack(stack, &meas_results_offset, sizeof(meas_results_offset));            

    stack = copy_to_stack(stack, &averages, lwalign(sizeof(averages)));
    stack = copy_to_stack(stack, &asyncmeas, lwalign(sizeof(asyncmeas)));
    stack = copy_to_stack(stack, &NumMeas, lwalign(sizeof(NumMeas)));

    WORD top = cps_set & 0xFFFF0000;
    WORD bot = cps_set & 0X0000FFFF;
    stack = copy_to_stack(stack, &top, sizeof(top));
    stack = copy_to_stack(stack, &bot, sizeof(bot));

    //    stack = copy_to_stack(stack, &cps_set, sizeof(LWORD));
    stack = copy_to_stack(stack, &meas_results_addr, sizeof(meas_results_addr));
    memcpy (stack, Instrument, sizeof (int) * EV_NUM_INSTRUMENTS);
    stack += sizeof (int) * EV_NUM_INSTRUMENTS;

    // This is to clear the blank LWORD, just need 32 bits of 0's
    stack = copy_to_stack(stack, &meas_results_offset, sizeof(meas_results_offset));            

    const char *reply = 0;
    int reply_status = mtp_direct_proc_call (mtp_cmd, stack_begin, reply);

    if ((reply != NULL) && (reply_status == MTP_PROC_STOP)
        && (tr_sp->reset_flag == EVs_RUN_MODE))
        {
        MTP_PROC_REPLY_T mtp_reply;
        memcpy(&mtp_reply, reply, sizeof(MTP_PROC_REPLY_T) - sizeof(LWORD));

        reply += (sizeof(MTP_PROC_REPLY_T) - sizeof(LWORD));

        char *  args_ptr = 0;
        memcpy (&args_ptr, reply, sizeof(args_ptr));
        reply += sizeof(args_ptr);
        
        WORD rval = *(WORD *)reply; // need to use a WORD because a boolean is only 16 bits in cadence.
        status = (boolean)rval;

        memcpy(&MeasResults, args_ptr, sizeof (MeasResults));
        status = TRUE;
        }
    else
        status = FALSE;

    if (tr_sp -> execute_mode == EVx_USING_HW)
	return status;
    else
	return TRUE;
}

void EVe_CurrentPsPattern::
TriggerBeforeHook() const
{
}

 
int EVe_CurrentPsPattern::
i_ResultSize() const
{
    return PinDef.NumPins();
}

float EVe_CurrentPsPattern::
i_ResultFloat(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
	int tpa_bit = 1;
	for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
            if ((tc >= (ev_FIRST_PS)) && (tc < (ev_LAST_PS )))
		if (tpa_bit & TpaIds) {
		    return EticPtr[tpa_index]->MeasVal[tc];
		}
	}
	return EVe_BaseEtic::i_ResultFloat(pin,site);
    } 
    else 
	return EVe_BaseEtic::i_ResultFloat(pin,site);
}

boolean EVe_CurrentPsPattern::
i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
	int tpa_bit = 1;
	for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
            if ((tc >= (ev_FIRST_PS)) && (tc < (ev_LAST_PS )))
		if (tpa_bit & TpaIds) {
		    return EticPtr[tpa_index]->ResultAttr[tc];
		}
	}
	return EVe_BaseEtic::i_ResultAttr(pin,site);
    } 
    else 
	return EVe_BaseEtic::i_ResultAttr(pin,site);
}


void EVe_CurrentPsPattern::
i_ResultFloat(EV_Pgid pin, ev_multi_float& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	int tc = pin.GetTCNum(site);
	if (tc >= 0) {
	    int tpa_bit	= 1;
	    int tpa_index = 0;
	    for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
            if ((tc >= (ev_FIRST_PS)) && (tc < (ev_LAST_PS )))
		    if (tpa_bit & TpaIds) {
			result[site] = EticPtr[tpa_index]->MeasVal[tc];
			break;
		    }
	    }
	    if (tpa_index == ev_max_tpa) result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
	}
	else
	    result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
    }
}

void EVe_CurrentPsPattern::
i_ResultAttr(EV_Pgid pin, ev_multi_boolean& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	int tc = pin.GetTCNum(site);
	if (tc >= 0) {
	    int tpa_bit	= 1;
	    int tpa_index = 0;
	    for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
            if ((tc >= (ev_FIRST_PS)) && (tc < (ev_LAST_PS )))
		    if (tpa_bit & TpaIds) {
			result[site] = EticPtr[tpa_index]->ResultAttr[tc];
			break;
		    }
	    }
	    if (tpa_index == ev_max_tpa) result[site] = EVe_BaseEtic::i_ResultAttr(pin,site);
	}
	else
	    result[site] = EVe_BaseEtic::i_ResultAttr(pin,site);
    }
}


//#########################################################################
//
//  Datalog function.
//
//#########################################################################
void EVe_CurrentPsPattern::
DataLog(FILE*, int mode) const
{
    if (Action != TEST || Expected == EV_DONT_CARE) // Do not datalog
        return;
    if (PinDef.NumPins() > 0) {
        EV_CurPSPatDlog *dlog = new EV_CurPSPatDlog;
        dlog->SetPinDef(PinDef);
        dlog->SetLogMsg(LogMsg);
        dlog->SetResultSize(PinDef.NumPins());
        dlog->SetFile(__FILE__);
        dlog->SetLine(__LINE__);
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            dlog->SetMin(I_Min.GetValue(site), site);
            dlog->SetMax(I_Max.GetValue(site), site);
            EV_TRIG_BIT_FIELD dl_trig_bits = EV_CURTP->GetLastDlogBits(); /* save the DatalogOnTrigger bits since the following ETIC call may change them */
            ev_multi_float  value = 0.0;
            ev_RTLS_on_off  state = OO_NC;
            float tr_no_float = TR_NO_FLOAT;
            boolean         returned = (boolean)(get_voltage_ps(PinDef,value,tr_no_float,tr_no_float,state,tr_no_float,EV_CURTP->GetMinorIdInt()));
            dlog->SetForce(value[site], site);
    		EV_CURTP->SetLastDlogBits(dl_trig_bits);   /* restore the DatalogOnTrigger bits */
            evPinIterator   PIter(PinDef);
            int             ii = 0; 
            for (EV_Pgid pin = PIter.Next(); PIter.Done() == FALSE; pin = PIter.Next(), ii++) {
                dlog->SetPins(pin,ii);
                dlog->SetAttr(i_ResultAttr(pin,site),ii, site);
                dlog->SetValue(i_ResultFloat(pin,site),ii, site);
            }
            ev_multi_boolean multi_result = i_GetResult();
            boolean         result = multi_result.GetValue(site);
            dlog->SetResult(result, site);
            EV_DlogCompositeResult CompResult = (EV_DlogCompositeResult) ((int)result & EV_DLOG_RESULT_PASS);
            CompResult = (EV_DlogCompositeResult) (CompResult | (mode & EV_DLOG_OVERRIDE_FAIL));
            dlog->SetCompositeResult(CompResult, site);
        }
        dlog->DlogImmediateFormats();
        // SPR 161384 Klocwork memory leak
        delete dlog;
    }
}

//#########################################################################
//
//  UpdateTestSummary function.
//
//#########################################################################
void EVe_CurrentPsPattern::
UpdateTestSummary() const
{
    if (Action != TEST)
        return;

    unsigned short num_pins = PinDef.NumPins();
    if (num_pins > 0)
    {
        float *values = new float[num_pins];
        boolean *results = new boolean[num_pins];

        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        {
            evPinIterator   PIter(PinDef);
            int index  = 0;
            for (EV_Pgid pin = PIter.Next();
                 PIter.Done() == FALSE;
                 pin = PIter.Next(), index++)
            {
                values[index] = (float) i_ResultFloat(pin, site);
                results[index] = i_ResultAttr(pin, site);
            }

            DlogTestInfo::UpdateSummaryRecord(site,
                                              LogMsg,
                                              num_pins,
                                              results,
                                              values,
                                              PinDef);
        }
        delete[] values;
        delete[] results;
    }
}
#endif

#if TPA

#endif /* TPA */

#if !defined(TPA)

// validate functions
boolean
validate_measure_current_ps_pattern( const char *method_name,
                                     boolean runtime,
                                     evc_Pgid &pin_def,
                                     const char *averages_name,   const int averages,
                                     const char *AsyncMeas_name,  const boolean AsyncMeas,
                                     const ev_MinorId& minor_id,
                                     const char *source_file,
                                     unsigned32 line_num)
{
    // the following variables are to remove compiler warnings
    const ev_MinorId& dummy_minor_id = minor_id;
    const char *dummy_source_file          = source_file;
    unsigned32 dummy_line            = line_num;
    const char *dummy_AsyncMeas_name       = AsyncMeas_name;

    char error_msg[512];

    Region_Timer rt( "validate_measure_current_ps_pattern", __FILE__, __LINE__, 0 );

    if (VALIDATE_NEED_PARAM_CHECK()) {
        if (!runtime) {
            if ((pin_def.Valid() && InvalidParameter((reg_names)EVp_DPS_DEF,(int)pin_def,"",pin_def,method_name)))
                return(FALSE);

            if ((averages == TR_NO_INT) || (averages <= 0)) {
                sprintf(error_msg,"Number of %s must be a positive integer value",EV_NS(averages_name));
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
            if ((!AsyncMeas) && (averages != TR_NO_INT) && (averages > 1)) {
                sprintf(error_msg,"%s must be set to 1 when using a Dynamic synchronous measurement.",EV_NS(averages_name));
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
        }
        else {
            if (!pin_def.Valid()) {
                StoreTextError("No pins are specified in the Test_pins field. \n   Test_pins are required for this method",method_name);
                return(FALSE);
            }
            if (InvalidParameter((reg_names)EVp_DPS_DEF,(int)pin_def,"",pin_def,method_name) ||
                InvalidParameter((reg_names)EVp_PWR_PIN_DEF,(int)pin_def,"",pin_def,method_name))
                return(FALSE);

            if ((averages == TR_NO_INT) || (averages <= 0)) {
                sprintf(error_msg,"Number of %s must be a positive integer value",EV_NS(averages_name));
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
            if ((!AsyncMeas) && ((averages == TR_NO_INT) || (averages > 1))) {
                sprintf(error_msg,"%s must be set to 1 when using a Dynamic synchronous measurement.",EV_NS(averages_name));
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
	    // This error check occurs at run time because the present driver is inherently linked to the VLSI digital context,
	    // regardless of synchronous or asynchronous mode. Synchronous versus asynchronous mode is determined by the
	    // calling method based upon a read of TSSMODE and IGTSMD and passed down to the test/measure_current_ps_pattern()
	    // services. In simulate mode, this TSSMODE and IGTSMD read is always interpreted as synchronous measurements
	    // (continuous mode). Also, the test/measure_current_ps_pattern() services will not disable the trigger resources
	    // if the active digital model is not VLSI, thus the error check. To reconcile the simulator versus hardware
	    // versus digital model behavior, the error check ensures VLSI digital context for dynamic current measurements.
            if (evc_RunTime::GetDigitalModelType() != EVC_VLSI_MODEL) {
                sprintf(error_msg,"A Pattern Sequence is required for dynamic current measurements.");
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
 	}
    }
    return(TRUE);
}

boolean
validate_setup_current_ps_pattern( const char *method_name,
                                   boolean runtime,
                                   evc_Pgid &pin_def,
                                   const char *trigger_source_name, const ev_RTLS_trigger_source trigger_source,
                                   const ev_MinorId& minor_id,
                                   const char *source_file,
                                   unsigned32 line_num)
{
    // the following variables are to remove compiler warnings
    const ev_MinorId& dummy_minor_id = minor_id;
    const char *dummy_source_file          = source_file;
    unsigned32 dummy_line            = line_num;

    char error_msg[512];

    Region_Timer rt( "validate_setup_current_ps_pattern", __FILE__, __LINE__, 0 );

    if (VALIDATE_NEED_PARAM_CHECK()) {
        if (!runtime) {
            if ((pin_def.Valid() && InvalidParameter((reg_names)EVp_DPS_DEF,(int)pin_def,"",pin_def,method_name)))
            return(FALSE);
        }
        else {
            if (!pin_def.Valid()) {
                StoreTextError("No pins are specified in the Test_pins field. \n   Test_pins are required for this method",method_name);
                return(FALSE);
            }
            if (InvalidParameter((reg_names)EVp_DPS_DEF,(int)pin_def,"",pin_def,method_name) ||
                InvalidParameter((reg_names)EVp_PWR_PIN_DEF,(int)pin_def,"",pin_def,method_name))
                return(FALSE);

            if ((trigger_source < EV_DPSTRIG) || (trigger_source > EV_SCOPE_SYNC)) {
                sprintf(error_msg,"%s selection is not allowed.\n   Double-click the %s field for a list of valid selections.",EV_NS(trigger_source_name),EV_NS(trigger_source_name));
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
	    // This error check occurs at setup run time because the present driver is inherently linked to the VLSI digital context,
	    // regardless of synchronous or asynchronous mode. Synchronous versus asynchronous mode is determined by the
	    // calling method based upon a read of TSSMODE and IGTSMD and passed down to the test/measure_current_ps_pattern()
	    // services. In simulate mode, this TSSMODE and IGTSMD read is always interpreted as synchronous measurements
	    // (continuous mode). Also, the test/measure_current_ps_pattern() services will not disable the trigger resources
	    // if the active digital model is not VLSI, and the setup_current_ps_pattern() services do not enable the trigger
	    // resources if the active digital model is not VLSI, thus the error check. To reconcile the simulator versus hardware
	    // versus digital model behavior, the error check ensures VLSI digital context for dynamic current measurements.
            if (evc_RunTime::GetDigitalModelType() != EVC_VLSI_MODEL) {
                sprintf(error_msg,"A Pattern Sequence is required to setup for dynamic current measurements.");
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
	}
    }
    return(TRUE);
}



#endif
