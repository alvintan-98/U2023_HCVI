// Copyright (C) LTX Corp. 1994-2001
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_CurrentPs.cxx
// Created: Dec 16, 1994
// Description:
//
// History:
//    12-29-94  vas  Initial version
//     1-09-95  vas  RTLS parameter revisions
//     1-19-95  vas  Pin loop revision
//     1-24-95  vas  Code corrections
//     2-03-95  vas  Corrected test result limit comparison code
//     2-14-95  vas  Added datalogging code
//     2-21-95  vas  Removed meas range determination for TEST
//     2-23-95  vas  Removed unecessary measurement/averaging for TR_AUTO_RANGE
//                   Corrected missing DPS measure disconnect
//     2-28-95  vas  Corrected calls of evWrite/evRead for calibrated float values
//     3-17-95  vas  Corrected TEST limit checking (did not use TR_NO_FLOAT as a limit)
//     5-22-95  JFA  Added support for Callbacks, and fixed trace problems.
//     5-31-95  vas  Revised call of adc_measure()
//     6-26-95  JWY  Added ParamCheck()
//    10-18-95  JFA  Changed the m_range to a single valued argument in the TPA code.
//    10-20-95  JFA  Corrected Minor ID computation, per site, during datalog.
//    11-06-95  vas  Revised for D100 multiple TPAs
//    11-30-95  vas  Revised initialization of ETIC variables
//    12-05-95  vas  Corrected missing FAIL indication in DataLog for pin data
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//     4-08-97  RST  Added AutoProfiler.
//     1-31-97  JFA  Added Test Column name option.
//    12-05-97  vas  Revised to remove compiler warnings.
//     1-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//     3- 3-98  JFA  Corrected Multisite datalog problem.
//     8-11/98  al   Added Simulation mode.
//     7-30-98  vas  Fusion HF Synchro DPS integration (SPR LTXsj20758).
//     9-09-98  vas  Fix Datalog On Trigger (SPR LTXun00036)
//     9-18-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     7- 5-01  JFA  Added support to datalog message.
//     9- 7-01  JFA  Allowed Datalog to be bypassed by calling Method.
//     6-26-02  JFA  Added Ganged/serial switch.
//    08-11-04  glm  Added validate functions
//    04-18-07  glm  Add ProfilerTimer calls

#include <etic/EVe_CurrentPs.hxx>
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
#include <ev_TM_cps.hxx>
#else
#include <ev_datalog.hxx>
#include <RunTimeData.hxx>
#include <evc_RunTime.hxx>
#include <etic/EVe_VoltagePs.hxx>
#endif
#include <evIterator.hxx>

//#include <tc_driver_comm.hxx>

ETIC_DEFINITIONS(EVe_CurrentPs);

EVe_CurrentPs::EVe_CurrentPs(Action_E action,
                const EV_Pgid&        pin_def,
                const ev_multi_float& i_min,
                const ev_multi_float& i_max,
                float                 m_range,
                int                   average,
                float                 delay,
                boolean               serial,
                ev_RTLS_expected      expect,
                const char*           log_msg,
                const ev_MinorId&     minor_id,
                const char*                 file,
                unsigned32            line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    I_Min(i_min),
    I_Max(i_max),
    M_Range(m_range),
    Average(average),
    Delay(delay),
    Serial(serial),
    Expect(expect),
    Measurement(0.0),
    ForceValue(0.0),
    Result(TRUE),
    TPADone(FALSE)
{
    for ( int i = 0; i < (ev_LAST_PS+1); i++ ) {
        MeasVal[i] = TR_NO_FLOAT;
        ResultAttr[i] = FALSE;
    }

    LogMsg[0] = '\0'; 
    if (log_msg != NULL && log_msg[0] != '\0')
         strcat(LogMsg,log_msg);
    else strcat(LogMsg,  "PS");

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_CurrentPs);
#if !TPA
    // TM user's simulated result for TPA server to use and return
    EVe_simulated_user_result = EVt_simulated_user_result;

    ForceValFlag = FALSE ;
    if (EV_CURTP -> GetExtendedDlog()) //if extended datalog is on, turn the flag for forced value to TRUE
        ForceValFlag = TRUE;

#endif    
}


EVe_CurrentPs::EVe_CurrentPs(Action_E action,
                const EV_Pgid&        pin_def,
                ev_multi_float&       force_ival,
                float                 force_irange,
                float                 m_range,
                float                 clmp_vmax,
                float                 clmp_vmin,
                int                   average,
                float                 delay,
                const                 ev_MinorId& minor_id,
                const char                  *source_file,
                unsigned32             line_num)

  : EVe_BaseEtic(TPA_EticId, LocalEticName, source_file, line_num, minor_id),
    Action(action),
    PinDef(pin_def),
    ForceValue(force_ival),
    ForceRange(force_irange),
    M_Range(m_range),
    ClampVmax(clmp_vmax),
    ClampVmin(clmp_vmin),
    Average(average),
    Delay(delay),
    TPADone(FALSE)
{

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_CurrentPs);
}


#if !TPA
#include <rtus_stubs.h>

//#########################################################################
//  Print data to trace or breakpoint function.
//#########################################################################
void EVe_CurrentPs::
FormatBreakBefore(char *buf,int buflen) const {

char line[1024] = "";
char substring[1024] = "";
char lbuf[1024] = "";
ev_SiteNumber site = ev_AllSites;
boolean Meas = (boolean)(Action == MEASURE);

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Meas)
         strcat(line,"measure_");
    else strcat(line,"test_");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"current_ps(%s, ",EV_NS(pin_names));
    strcat(line,substring);
    /**********/
ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
boolean FirstValue = TRUE;
    if (!Meas) {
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
        /**********/
        if (Average == TR_NO_INT)
             sprintf(substring,"Average = , ");
        else sprintf(substring,"Average = %1d, ",Average);
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        if (Delay == TR_NO_FLOAT)
             sprintf(substring,"Delay = , ");
        else sprintf(substring,"Delay = %ss, ",EV_NS(feng(Delay)));
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (M_Range == TR_NO_FLOAT)
         sprintf(substring,"I_Range = , ");
    else sprintf(substring,"I_range = %sA, ", EV_NS(feng(M_Range)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    sprintf(substring,"Serial = %s, ", Serial ? "TRUE" : "FALSE");
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Meas) {
        if (Average == TR_NO_INT)
             sprintf(substring,"Average = , ");
        else sprintf(substring,"Average = %1d, ",Average);
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        if (Delay == TR_NO_FLOAT)
             sprintf(substring,"Delay = , ");
        else sprintf(substring,"Delay = %sS, ", EV_NS(feng(Delay)));
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (!Meas) {
        /**********/
        sprintf(substring,"Datalog_message = %s, ", EV_NS(LogMsg));
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        if (Expect == TR_NO_INT)
             sprintf(substring,"Expect = , ");
        else sprintf(substring,"Expect = %s, ",EV_NS(evR_get_expect_state(Expect)));
        PackTraceBuffer(buf,line,substring,buflen);
    /**********/
ev_multi_boolean result = GetResult();
        sprintf(substring,"Result = [");
        FirstValue = TRUE;
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (!FirstValue)
                strcat(substring,",");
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
            if (!FirstValue)
                strcat(substring,",");
float       value = measurement.GetValue(site);
            if (value != TR_NO_FLOAT) {
                sprintf(lbuf,"%sA", EV_NS(fabs(value) > 1e-10 ? EV_NS(feng(value)) : "0"));
                strcat(substring,lbuf);
            }
            FirstValue = FALSE;
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
} 

ev_RTLS_types EVe_CurrentPs::
EticType() const
{
    if (Action == TEST)
       return EVr_RTLS_TEST;

    return EVe_BaseEtic::EticType();
}

const ev_multi_float& EVe_CurrentPs::
GetMeasurement() const
{
    static ev_multi_float result = 0.0;
    boolean first_tpa = TRUE; 

    int tpa_bit = 1;
    
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
    if (tpa_bit & TpaIds)
        if (first_tpa) {
        first_tpa = FALSE;  
        result = EticPtr[tpa_index]->Measurement;
        }
        else
        result += EticPtr[tpa_index]->Measurement;

    return result;
}

const ev_multi_float& EVe_CurrentPs::
GetForceValue() const
{
    static ev_multi_float force_val = 0.0;
    boolean first_tpa = TRUE; 

    int tpa_bit = 1;
    
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1){
	if (tpa_bit & TpaIds)
	    if (first_tpa) {
		first_tpa = FALSE;  
		force_val = EticPtr[tpa_index]->ForceValue;
	    }
	    else
		force_val += EticPtr[tpa_index]->ForceValue;
    }
    
    return force_val;
}

const ev_multi_boolean& EVe_CurrentPs::
i_GetResult() const
{
    static ev_multi_boolean result = TRUE;
    ev_multi_boolean first_tpa_per_site = TRUE;

    int tpa_bit = 1;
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

        switch (Expect) {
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

boolean EVe_CurrentPs::
AllSitesPassed() const
{
    // This function is called by TriggerAfter() and sets the overall PASS/FAIL result
    // for all sites for trigger use according to the "Expected Result" parameter:
    //       EV_DONT_CARE or EX_NC: a PASS condition is forced for trigger processing

    ev_multi_boolean& result = (ev_multi_boolean&)i_GetResult();  // get the test results
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {

        if ((Expect == EV_DONT_CARE) || (Expect == EX_NC)) result[site] = TRUE;

    if (!result[site])
        return FALSE;
    }

    return TRUE;
}

int EVe_CurrentPs::
i_ResultSize() const
{
    return PinDef.NumPins();
}

float EVe_CurrentPs::
i_ResultFloat(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    int tpa_index = 0;
    
    if (tc >= 0) {
	int tpa_bit = 1;
	
	if ((tc >= ev_FIRST_PS) && (tc < ev_LAST_PS))
	    if (tpa_bit & TpaIds) 
		return EticPtr[tpa_index]->MeasVal[tc];
	return EVe_BaseEtic::i_ResultFloat(pin,site);
    }

    return EVe_BaseEtic::i_ResultFloat(pin,site);
}

boolean EVe_CurrentPs::
i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    int tpa_index = 0;

    if (tc >= 0) {
	int tpa_bit = 1;
	
   	if ((tc >= ev_FIRST_PS) && (tc < ev_LAST_PS))
	    if (tpa_bit & TpaIds) 
		return EticPtr[tpa_index]->ResultAttr[tc];
    }
	
    return EVe_BaseEtic::i_ResultAttr(pin,site);
}


void EVe_CurrentPs::
i_ResultFloat(EV_Pgid pin, ev_multi_float& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
    int tc = pin.GetTCNum(site);
    int tpa_index = 0;

    if (tc >= 0) {
        int tpa_bit = 1;

   	if ((tc >= ev_FIRST_PS) && (tc < ev_LAST_PS))
            if (tpa_bit & TpaIds) {
            result[site] = EticPtr[tpa_index]->MeasVal[tc];
            break;
            }
        }
        if (tpa_index == ev_max_tpa) result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
    else
        result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
    }
}

void EVe_CurrentPs::
i_ResultAttr(EV_Pgid pin, ev_multi_boolean& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
        int tpa_bit = 1;
        int tpa_index = 0; 

   	if ((tc >= ev_FIRST_PS) && (tc < ev_LAST_PS))
	    if (tpa_bit & TpaIds) {
		result[site] = EticPtr[tpa_index]->ResultAttr[tc];
		break;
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
void EVe_CurrentPs::
DataLog(FILE*, int mode) const
{

    if (Action != TEST || Expect == EV_DONT_CARE) // Do not datalog
        return;
    if (PinDef.NumPins() > 0) {
        EV_CurrentPSDlog *dlog = new EV_CurrentPSDlog;
        dlog->SetPinDef(PinDef);
        dlog->SetLogMsg(LogMsg);
        if (Serial)
             dlog->SetResultSize(PinDef.NumPins());
        else dlog->SetResultSize(1);
        dlog->SetFile(__FILE__);
        dlog->SetLine(__LINE__);
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	ev_multi_float fvalue = GetForceValue();
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next()) {
            dlog->SetMin(I_Min.GetValue(site), site);
            dlog->SetMax(I_Max.GetValue(site), site);
	    dlog->SetForce(fvalue[site], site);
	    
            evPinIterator PIter(PinDef);
            ev_multi_boolean multi_result = i_GetResult(); 
            ev_multi_float measurement = GetMeasurement();
            boolean result = multi_result.GetValue(site);
            int ii = 0; 
            if (Serial) {
                for (EV_Pgid pin = PIter.Next(); PIter.Done() == FALSE; pin = PIter.Next(), ii++) {
                    dlog->SetPins(pin,ii);
                    dlog->SetAttr(i_ResultAttr(pin,site),ii, site);
                    dlog->SetValue(i_ResultFloat(pin,site),ii, site);
                }
            }
            else {
                dlog->SetPins(PinDef,0);
                dlog->SetAttr(multi_result.GetValue(site),0, site);
                dlog->SetValue(measurement.GetValue(site),0, site);
            }
            dlog->SetResult(result,site);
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
void EVe_CurrentPs::
UpdateTestSummary() const
{

    if (Action != TEST)
        return;

    unsigned short num_pins = PinDef.NumPins();
    unsigned short num_values = Serial ? num_pins : 1;
    
    if (num_pins > 0)
    {
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            evPinIterator PIter(PinDef);
            const ev_multi_boolean& multi_result = i_GetResult(); 
            const ev_multi_float& measurement = GetMeasurement();
            float *values = new float[num_values];
            boolean *results = new boolean[num_values];

            int index = 0; 
            if (Serial)
            {
                for (EV_Pgid pin = PIter.Next();
                     PIter.Done() == FALSE;
                     pin = PIter.Next(), index++)
                {
                    values[index] = (float) i_ResultFloat(pin, site);
                    results[index] = i_ResultAttr(pin, site);
                }
            }
            else
            {
                results[0] = multi_result.GetValue(site);
                values[0] = measurement.GetValue(site);
            }

            DlogTestInfo::UpdateSummaryRecord(site,
                                              LogMsg,
                                              num_values,
                                              results,
                                              values,
                                              PinDef);

            delete[] values;
            delete[] results;
        }
    }
}
#endif

#if !TPA
const ev_multi_float&
measure_current_ps(const EV_Pgid& pin_def,
           float m_range,
           float delay,
           const ev_MinorId& minor_id,
           const char *source_file,
           unsigned32 line_num) 
{
    ProfilerTimer pt("measure_current_ps driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_CurrentPs* etic = 
    new EVe_CurrentPs(EVe_CurrentPs::MEASURE,
              pin_def,
              _NV_,
              _NV_,
              m_range,
              4,
              FALSE,
              (int)delay,
              EX_NC,
              "",
              minor_id,
              source_file,
              line_num);

    if(etic->ParamCheck() == FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetMeasurement());
    }
    etic->DoRPC(TRUE);
    return etic->GetMeasurement();
}

const ev_multi_float&
measure_current_ps(const EV_Pgid& pin_def,
           float m_range,
           float averages,
           float delay,
           const ev_MinorId& minor_id,
           const char *source_file,
           unsigned32 line_num) 
{
    ProfilerTimer pt("measure_current_ps driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_CurrentPs* etic = 
    new EVe_CurrentPs(EVe_CurrentPs::MEASURE,
              pin_def,
              _NV_,
              _NV_,
              m_range,
              (int)averages,
              delay,
              FALSE,
              EX_NC,
              "",
              minor_id,
              source_file,
              line_num);

    if(etic->ParamCheck() == FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetMeasurement());
    }
    etic->DoRPC(TRUE);
    return etic->GetMeasurement();
}

const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
        const ev_multi_float& i_min,
        const ev_multi_float& i_max,
        float delay,
        float m_range,
        ev_RTLS_expected expect,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num) 
{
    ProfilerTimer pt("test_current_ps driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    // Ensure EVr_RTLS_TEST type etics (used by LastTest) are created on GlobalFifo
    // instead of BreakPoint fifo. If we are already on GlobalFifo, the constructor/
    // destructor of EV_FifoSwitchReverse would do nothing. If we are BreakPointFifo,
    // the constructor would switch it to GlobalFifo before the following etic call
    // and the destructor would automatically switch it back to BreakPointFifo.
    EV_FifoSwitchReverse switch_fifo_reverse(__FILE__, __LINE__);

    EVe_CurrentPs *etic =  
    new EVe_CurrentPs(EVe_CurrentPs::TEST,
                  pin_def,
                  i_min,
                  i_max,
                  m_range,
                  4,
                  delay,
                  FALSE,
                  expect,
                  "",
                  minor_id,
                  source_file,
                  line_num);
    if(etic->ParamCheck() == FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetResult());
    }
    etic->DoRPC(TRUE);
    return etic->GetResult();
}

const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
        const ev_multi_float& i_min,
        const ev_multi_float& i_max,
        float averages,
        float delay,
        float m_range,
        ev_RTLS_expected expect,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num) 
{
    ProfilerTimer pt("test_current_ps driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    // Ensure EVr_RTLS_TEST type etics (used by LastTest) are created on GlobalFifo
    // instead of BreakPoint fifo. If we are already on GlobalFifo, the constructor/
    // destructor of EV_FifoSwitchReverse would do nothing. If we are BreakPointFifo,
    // the constructor would switch it to GlobalFifo before the following etic call
    // and the destructor would automatically switch it back to BreakPointFifo.
    EV_FifoSwitchReverse switch_fifo_reverse(__FILE__, __LINE__);

    EVe_CurrentPs *etic =  
    new EVe_CurrentPs(EVe_CurrentPs::TEST,
                  pin_def,
                  i_min,
                  i_max,
                  m_range,
                  (int)averages,
                  delay,
                  FALSE,
                  expect,
                  "",
                  minor_id,
                  source_file,
                  line_num);
    if(etic->ParamCheck() == FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetResult());
    }
    etic->DoRPC(TRUE);
    return etic->GetResult();
}

const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
        const ev_multi_float& i_min,
        const ev_multi_float& i_max,
        float averages,
        float delay,
        float m_range,
        ev_RTLS_expected expect,
        const char* log_msg,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num) 
{
    ProfilerTimer pt("test_current_ps driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    // Ensure EVr_RTLS_TEST type etics (used by LastTest) are created on GlobalFifo
    // instead of BreakPoint fifo. If we are already on GlobalFifo, the constructor/
    // destructor of EV_FifoSwitchReverse would do nothing. If we are BreakPointFifo,
    // the constructor would switch it to GlobalFifo before the following etic call
    // and the destructor would automatically switch it back to BreakPointFifo.
    EV_FifoSwitchReverse switch_fifo_reverse(__FILE__, __LINE__);

    EVe_CurrentPs *etic =  new EVe_CurrentPs(EVe_CurrentPs::TEST,
                  pin_def,
                  i_min,
                  i_max,
                  m_range,
                  (int)averages,
                  delay,
                  FALSE,
                  expect,
                  log_msg,
                  minor_id,
                  source_file,
                  line_num);
    if (!etic->ParamCheck()) {
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetResult());
    }
    etic->DoRPC(TRUE);
    return etic->GetResult();
}

const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
		const ev_multi_float& i_min,
		const ev_multi_float& i_max,
		float m_range,
		int   averages,
		float delay,
        boolean serial,
		ev_RTLS_expected expect,
        const char* log_msg,
		const ev_MinorId& minor_id,
		const char *source_file,
		unsigned32 line_num) 
{
    ProfilerTimer pt("test_current_ps driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    // Ensure EVr_RTLS_TEST type etics (used by LastTest) are created on GlobalFifo
    // instead of BreakPoint fifo. If we are already on GlobalFifo, the constructor/
    // destructor of EV_FifoSwitchReverse would do nothing. If we are BreakPointFifo,
    // the constructor would switch it to GlobalFifo before the following etic call
    // and the destructor would automatically switch it back to BreakPointFifo.
    EV_FifoSwitchReverse switch_fifo_reverse(__FILE__, __LINE__);

    EVe_CurrentPs *etic =  
	new EVe_CurrentPs(EVe_CurrentPs::TEST,
			      pin_def,
			      i_min,
			      i_max,
			      m_range,
			      averages,
			      delay,
                  serial,
			      expect,
                  log_msg,
			      minor_id,
			      source_file,
			      line_num);
    if(etic->ParamCheck() == FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetResult());
    }
    etic->DoRPC(TRUE);
    return etic->GetResult();
}


 
boolean
validate_measure_current_ps( const char *method_name,
                             boolean runtime,
                             evc_Pgid &pin_def,
                             const char *m_range_name,  float m_range,
                             const char *delay_name,    float delay,
                             const ev_MinorId& minor_id,
                             const char *source_file,
                             unsigned32 line_num)
{
    // the following variables are to remove compiler warnings
    const ev_MinorId& dummy_minor_id = minor_id;
    const char *dummy_source_file          = source_file;
    unsigned32 dummy_line            = line_num;

    return(validate_measure_current_ps( method_name, runtime, pin_def, m_range_name, m_range, "", TR_NO_INT, delay_name, delay));
}

boolean
validate_test_current_ps( const char *method_name,
                          boolean runtime,
                          evc_Pgid &pin_def,
                          const char *i_min_name,    const ev_multi_float& i_min,
                          const char *i_max_name,    const ev_multi_float& i_max,
                          const char *delay_name,    float delay,
                          const char *m_range_name,  float m_range,
                          const char *expect_name,   ev_RTLS_expected expect,
                          const ev_MinorId& minor_id,
                          const char *source_file,
                          unsigned32 line_num)
{
    // the following variables are to remove compiler warnings
    const ev_MinorId& dummy_minor_id = minor_id;
    const char *dummy_source_file          = source_file;
    unsigned32 dummy_line            = line_num;

    return( validate_test_current_ps(method_name, runtime, pin_def, i_min_name, i_min, i_max_name, i_max, m_range_name, m_range,
                                     "", TR_NO_INT, delay_name, delay, "", FALSE, expect_name, expect, "", ""));
}

boolean
validate_test_current_ps( const char *method_name,
                          boolean runtime,
                          evc_Pgid &pin_def,
                          const char *i_min_name,    const ev_multi_float& i_min,
                          const char *i_max_name,    const ev_multi_float& i_max,
                          const char *averages_name, float averages,
                          const char *delay_name,    float delay,
                          const char *m_range_name,  float m_range,
                          const char *expect_name,   ev_RTLS_expected expect,
                          const ev_MinorId& minor_id,
                          const char *source_file,
                          unsigned32 line_num)
{
    // the following variables are to remove compiler warnings
    const ev_MinorId& dummy_minor_id = minor_id;
    const char *dummy_source_file          = source_file;
    unsigned32 dummy_line            = line_num;

    return( validate_test_current_ps(method_name, runtime, pin_def, i_min_name, i_min, i_max_name, i_max, m_range_name, m_range,
                                     averages_name, (int)averages, delay_name, delay, "", FALSE, expect_name, expect, "", ""));
}

boolean
validate_test_current_ps( const char *method_name,
                          boolean runtime,
                          evc_Pgid &pin_def,
                          const char *i_min_name,    const ev_multi_float& i_min,
                          const char *i_max_name,    const ev_multi_float& i_max,
                          const char *averages_name, float averages,
                          const char *delay_name,    float delay,
                          const char *m_range_name,  float m_range,
                          const char *expect_name,   ev_RTLS_expected expect,
                          const char *log_msg_name,  const char* log_msg,
                          const ev_MinorId& minor_id,
                          const char *source_file,
                          unsigned32 line_num)
{
    // the following variables are to remove compiler warnings
    const ev_MinorId& dummy_minor_id = minor_id;
    const char *dummy_source_file          = source_file;
    unsigned32 dummy_line            = line_num;

    return( validate_test_current_ps(method_name, runtime, pin_def, i_min_name, i_min, i_max_name, i_max, m_range_name, m_range,
                                     averages_name, (int)averages, delay_name, delay, "", FALSE, expect_name, expect, log_msg_name, log_msg));
}



// removed 5/2005 W. Brune
#if 0

void EVe_CurrentPs::
TriggerAfterHook() const
{
	// if we are using the tc_driver interface, then we need to sync with the tpa here
	// Brune 2/2005 (currently FX1 only)
    if( tc_driver_active() )
    {
	while( TPADone == FALSE) 
	{
		if( tr_sp->reset_flag != EVs_RUN_MODE ) 
		{
			tc_driver_quit();
			break;
		}
	}

    }
}
#endif


#endif
