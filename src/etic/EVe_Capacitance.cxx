// Copyright (C) LTX Corporation 1998-2001  ALL RIGHTS RESERVED
// Author: Vincent A. Schommer 
// Module: EVe_Capacitance.cxx
// Created: January 16, 1998
// Description:
//
//    This ETIC performs a capacitance measurement on device pin(s). It has
//  three "actions", CALIBRATE, MEASURE and TEST. The CALIBRATE mode performs
//  capacitance measurements that are saved in a calibration table and are
//  later used by the MEASURE and TEST functions. The calibration values are
//  subtracted from the subsequent values and yield the actual device pin
//  capacitance values.
//
//    The measurement procedure is that of running a functional test having
//  two test cycles. This is done for one device pin at a time. The first test
//  cycle consists of turning the driver on and forcing the pin to a low
//  voltage (typically 0V). This is followed by the second cycle in which the
//  driver is turned off and the load current drives the pin to the reference
//  voltage (typically 1mA and 5V). Both cycles use a default period of 8us.
//  During the second cycle a timing search is made to determine first the
//  20% point of the programmed voltage swing and then the 80% point. These
//  two time points along with the programmed current are used to calculate
//  the capacitance value according to the relation C = I * dt/dV.
//
//    The calibration values are stored on the TPA in the test context
//  structure and are subtracted from the measurement before it is returned
//  to the caller for the MEASURE and TEST modes. The calibration status
//  is maintained in the test program object in the form of a valid flag and
//  the name of the calibrated adapterboard. If the adapterboard is changed
//  or the TPA server is reset, the calibration code will need to be re-run.
//  This condition is indicated by checking the valid flag and adapterboard name.
//  
// History:
//     4-21-98  vas  Initial version (SPR LTXtr05919)
//     5-11-98  vas  Correct DNT simulation mode error (SPR LTXtr05919)
//     9-04-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     4-09-99  vas  Revised ParamCheck to check Vil instead of Vih (SPR LTXun03630).
//     5-17-99  vas  Updated version for Fusion HF (SPR LTXun02291)
//     7-06-00  vas  Updated for VX500 (SPR LTXun10606)
//     9-14-00  vas  Revised initialization due to pattern load code changes. Revised save and restore code. Removed inlines for compiler limitation (SPR LTXun10474)
//     3-16-01  JFA  Changed cal value, on fail, to 0F.
//     3-30-01  vas  Corrected FAPM save and restore coding error and error in setting all strobe masks when the caller changes the active sites (SPR LTXun16327).
//     7- 5-01  JFA  Added support to datalog message.
//     9- 7-01  JFA  Allowed Datalog to be bypassed by calling Method.
//     8-26-02  LDO  Return 0pF if capacitance searches fail.
//    12-16-02  vas  Revised for Digital pin expansion above 1024 (SPR LTXun23525).

#include <etic/EVe_Capacitance.hxx>
#include <evIterator.hxx>
#include <math.h>

#if defined(TPA)
#else
#include <ev_datalog.hxx>
#endif


ETIC_DEFINITIONS(EVe_Capacitance);
#if !TPA
EVe_Capacitance::
EVe_Capacitance(Action_E action,
        const EV_Pgid& pin_def,
        float period,
        float i_pull_up,
        float v_pull_up,
        float v_drive,
        float min_tcl,
        float max_tch,
        const ev_multi_float& lo_lim,
        const ev_multi_float& hi_lim, 
        ev_RTLS_expected expect,
        const char* log_msg,
        const ev_MinorId& minor_id,
        const char *file,
        unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    Period(period),
    IPullUp(i_pull_up),
    VPullUp(v_pull_up),
    VDrive(v_drive),
    MinTcl(min_tcl),
    MaxTch(max_tch),
    LoLimit(lo_lim),
    HiLimit(hi_lim),
    Expect(expect),
    Measurement(0.0),
    Result(TRUE)
{

#if !TPA
    if (((PinDef.NumPins ()) * (EV_CURTP->GetActiveSites().NumberOfSites())) < 48) {
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            evPinIterator PIter(PinDef);
            for (EV_Pgid pin = PIter.Next(); !PIter.Done(); pin = PIter.Next()) {
                MeasVal[pin.GetTCNum(site)]    = TR_NO_FLOAT; 
                ResultAttr[pin.GetTCNum(site)] = FALSE;
            }
        }
    }
    else
#endif
        for (int i = 0; i < MAX_TESTER_PINS; i++) {
            MeasVal[i] = TR_NO_FLOAT; 
            ResultAttr[i] = FALSE;
        }

    for (int a = 1; a < ev_MaxSite; a++)
        Result[a] = TRUE;        // default all sites to PASS

#if !TPA
    // TM user's simulated result for TPA server to use and return
    EVe_simulated_user_result = EVt_simulated_user_result;
#endif

    LogMsg[0] = '\0'; 
    if (log_msg != NULL && log_msg[0] != '\0')
         strcat(LogMsg,log_msg);
    else strcat(LogMsg, "CAPACITANCE");

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_Capacitance);
}
#endif


#if defined(ENVISION_TC)
#include <rtus_stubs.h>

//#########################################################################
//
//  Print data to trace or breakpoint function.
//
//#########################################################################
void EVe_Capacitance::
FormatBreakBefore(char *buf,int buflen) const
{
char line[1024];
char substring[1024];
char lbuf[1024];
ev_SiteNumber site;

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if ((boolean)(Action == MEASURE))
        strcat(line,"measure_");
    else if ((boolean)(Action == TEST))
        strcat(line,"test_");
    else if ((boolean)(Action == CALIBRATE))
        strcat(line,"cal_");
    /**********/
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"capacitance(%s, ",EV_NS(pin_names));
    strcat(line,substring);
    /**********/
    if (Period == TR_NO_FLOAT)
         sprintf(substring,"Period = , ");
    else sprintf(substring,"Period = %sS, ", EV_NS(feng(Period)));
    PackTraceBuffer(buf,line,substring,buflen);
   /**********/
    if (IPullUp == TR_NO_FLOAT)
         sprintf(substring,"Pullup Current = , ");
    else sprintf(substring,"Pullup Current = %sA, ", EV_NS(feng(IPullUp)));
    PackTraceBuffer(buf,line,substring,buflen);
   /**********/
    if (VPullUp == TR_NO_FLOAT)
         sprintf(substring,"Max Allowed Voltage = , ");
    else sprintf(substring,"Max Allowed Voltage = %sV, ", EV_NS(feng(VPullUp)));
    PackTraceBuffer(buf,line,substring,buflen);
   /**********/
    if (VDrive == TR_NO_FLOAT)
         sprintf(substring,"Min Allowed Voltage = , ");
    else sprintf(substring,"Min Allowed Voltage = %sV, ", EV_NS(feng(VDrive)));
    PackTraceBuffer(buf,line,substring,buflen);
   /**********/
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    boolean FirstValue = TRUE;
    if ((boolean)(Action == TEST)) {
        sprintf(substring,"Low Limit = [");
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (!FirstValue) strcat(substring,",");
        float value = LoLimit.GetValue(site);
            if (value != TR_NO_FLOAT) {
                sprintf(lbuf,"%sF", EV_NS(value < 0.0 ? "0" : EV_NS(feng(value))));
                strcat(substring,lbuf);
            }
            FirstValue = FALSE;
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        sprintf(substring,"High Limit = [");
        FirstValue = TRUE;
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (!FirstValue) strcat(substring,",");
        float value = HiLimit.GetValue(site);
            if(value != TR_NO_FLOAT) {
                sprintf(lbuf,"%sF", EV_NS(value < 0.0 ? "0" : EV_NS(feng(value))));
                strcat(substring,lbuf);
            }
            FirstValue = FALSE;
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        sprintf(substring,"Expect = %s, ", Expect == TR_NO_INT ? "" : EV_NS(evR_get_expect_state(Expect)));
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
    if ((boolean)(Action == MEASURE) || (boolean)(Action == CALIBRATE)) {
        FirstValue = TRUE;
ev_multi_float measurement = GetMeasurement();
        sprintf(substring,"Measurement = [");
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (!FirstValue) strcat(substring,",");
            float value = Measurement.GetValue(site);
            if (value != TR_NO_FLOAT) {
                sprintf(lbuf,"%sF", EV_NS(value < 0.0 ? "0" : EV_NS(feng(value))));
                strcat(substring,lbuf);
            }
            FirstValue = FALSE;
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
    }
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
} 

ev_RTLS_types EVe_Capacitance::
EticType() const
{
    if (Action == TEST)
        return EVr_RTLS_TEST;
    else
    return EVe_BaseEtic::EticType();
}

const ev_multi_float& EVe_Capacitance::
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

const ev_multi_boolean& EVe_Capacitance::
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

float EVe_Capacitance::
i_ResultFloat(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * PINS_PER_TPA) && (tc < (tpa_index+1) * PINS_PER_TPA))
        if (tpa_bit & TpaIds) {
            return EticPtr[tpa_index]->MeasVal[tc - tpa_index * PINS_PER_TPA];
        }
    }
    return EVe_BaseEtic::i_ResultFloat(pin,site);
    } 
    else 
    return EVe_BaseEtic::i_ResultFloat(pin,site);
}

void EVe_Capacitance::
i_ResultFloat(EV_Pgid pgid, ev_multi_float& m_float) const
{
    EVe_BaseEtic::i_ResultFloat(pgid, m_float) ;
}
    
boolean EVe_Capacitance::
i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * PINS_PER_TPA) && (tc < (tpa_index+1) * PINS_PER_TPA))
        if (tpa_bit & TpaIds) {
            return EticPtr[tpa_index]->ResultAttr[tc - tpa_index * PINS_PER_TPA];
        }
    }
    return EVe_BaseEtic::i_ResultAttr(pin,site);
    } 
    else 
    return EVe_BaseEtic::i_ResultAttr(pin,site);
}

void EVe_Capacitance::
i_ResultAttr(EV_Pgid pgid, ev_multi_boolean& m_boolean) const
{
    EVe_BaseEtic::i_ResultAttr(pgid, m_boolean) ;
}
    
boolean EVe_Capacitance::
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

//#########################################################################
//
//  Datalog function.
//
//#########################################################################
void EVe_Capacitance::
DataLog(FILE*, int mode) const
{
    if (Action != TEST || Expect == EV_DONT_CARE) // Do not datalog
        return;
    if (PinDef.NumPins() > 0) {
        // SPR 161384
        //EV_CapacitanceDlog *dlog = new EV_CapacitanceDlog;
        EV_CapacitanceDlog dlog;
        // first do the non multisite specific stuff
        dlog.SetPinDef(PinDef);
        dlog.SetLogMsg(LogMsg);
        dlog.SetResultSize(PinDef.NumPins());
        dlog.SetFile(__FILE__);
        dlog.SetLine(__LINE__);
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next()) {
            dlog.SetMin(LoLimit.GetValue(site), site);
            dlog.SetMax(HiLimit.GetValue(site), site);
            evPinIterator PIter(PinDef);
            int index = 0; 
            for (EV_Pgid pin = PIter.Next(); !PIter.Done(); pin = PIter.Next(), index++) {
                dlog.SetPins(pin ,index);
                dlog.SetAttr(i_ResultAttr(pin,site),index, site);
                dlog.SetValue(i_ResultFloat(pin,site),index, site);
            }
            ev_multi_boolean multi_result = i_GetResult();
            boolean result = multi_result.GetValue(site);
            dlog.SetResult(result,site);
            EV_DlogCompositeResult CompResult = (EV_DlogCompositeResult) ((int)result & EV_DLOG_RESULT_PASS);
            CompResult = (EV_DlogCompositeResult) (CompResult | (mode & EV_DLOG_OVERRIDE_FAIL));
            dlog.SetCompositeResult(CompResult, site);
        }
        dlog.DlogImmediateFormats();
    }
}

//#########################################################################
//
//  UpdateTestSummary function.
//
//#########################################################################
void EVe_Capacitance::
UpdateTestSummary() const
{
  if (Action != TEST)
    return;

    if (PinDef.NumPins() > 0)
    {
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            unsigned short num_pins = PinDef.NumPins();
            float *values = new float[num_pins];
            boolean *results = new boolean[num_pins];

            evPinIterator PIter(PinDef);
            int index = 0;
            for (EV_Pgid pin = PIter.Next();
                 PIter.Done() == FALSE;
                 pin = PIter.Next(), index++)
            {
                values[index] = (float) i_ResultFloat(pin,site);
                results[index] = i_ResultAttr(pin,site);
            }

            DlogTestInfo::UpdateSummaryRecord(site,
                                              LogMsg,
                                              num_pins,
                                              results,
                                              values,
                                              PinDef);

            delete[] values;
            delete[] results;
        }
    }
}


boolean EVe_Capacitance::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK() && ((Action==MEASURE) || (Action==CALIBRATE))) {
        if (BadParameter((reg_names)EVp_PIN_DEF, (int)PinDef, PinDef) ||
        BadParameter((reg_names)EVp_SIG_PIN_DEF, (int)PinDef, PinDef) ||
        BadParameter((reg_names)EVp_VOH, VPullUp, PinDef) ||
        BadParameter((reg_names)EVp_IOL, IPullUp, PinDef) ||
        BadParameter((reg_names)EVp_VIL, VDrive, PinDef) ||
        BadParameter((reg_names)EVp_VREF, VPullUp, PinDef))
    {
        EVe_Capacitance *tmp = (EVe_Capacitance *)this;
            tmp->Measurement = TR_NO_FLOAT;
            return (FALSE);
        }
    }

    if(ETIC_NEED_PARAM_CHECK() && Action==TEST){
        if (BadParameter((reg_names)EVp_PIN_DEF, (int)PinDef, PinDef) ||
        BadParameter((reg_names)EVp_SIG_PIN_DEF, (int)PinDef, PinDef) ||
        BadParameter((reg_names)EVp_VOH, VPullUp, PinDef) ||
        BadParameter((reg_names)EVp_IOL, IPullUp, PinDef) ||
        BadParameter((reg_names)EVp_VIL, VDrive, PinDef) ||
        BadParameter((reg_names)EVp_FLT_VAL, LoLimit,PinDef) ||
        BadParameter((reg_names)EVp_FLT_VAL, HiLimit,PinDef) ||
        BadParameter((reg_names)EVp_VREF,VPullUp,PinDef))
    {
        EVe_Capacitance *tmp = (EVe_Capacitance *)this;
            tmp->Result = FALSE;
            return (FALSE);
        }
    }
    
    return(TRUE);
}

#endif

#if defined(TPA)

//--------------------------- Capacitance Calibration Member Functions ---------------------------

ev_CapacitanceCal::
ev_CapacitanceCal()
{
    for (int i = 0; i < MAX_TESTER_PINS; i++)
        CapCalValue[i] = 0.0;
}

ev_CapacitanceCal::
~ev_CapacitanceCal()
{
}


void ev_CapacitanceCal::
SetCalValue(int channel, float value) 
{ 
    CapCalValue[channel] = value; 
}

float ev_CapacitanceCal::
GetCalValue(int channel) 
{ 
    return CapCalValue[channel]; 
}
#endif  // defined(TPA)

//--------------------------- Capacitance Calibration ETIC Functions ---------------------------
#if defined(ENVISION_TC)


#endif  // defined(ENVISION_TC)
