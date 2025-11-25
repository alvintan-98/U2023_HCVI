// Copyright (C) LTX Corp. 1994-2001
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: EVe_CurrentPmu.cxx
// Created: Dec 05, 1994
// Description:
//
// History:
//    12-29-94  vas  Initial version.
//     1- 4-94  vas  Corrected coding errors.
//     1-10-95  vas  Changed calls of tr_connect, tr_disconnect and tr_get_connect.
//     1-20-95  vas  Revised for single tester channel eve_connect functions.
//     1-23-95  vas  Corrected calls of eve_connect_pin(), eve_disconnect_pin().
//     1-25-95  vas  Corrected parameter type error for eve_measure_current_pmu() for D50.
//     2-06-95  vas  Revised pin types.
//     2-14-95  vas  Added missing data collection for datalogging and limit compare for TEST.
//     2-28-95  vas  Removed redundant hardware programming for PMU Mode register.
//                   Removed unecessary measurement/averaging for TR_AUTO_RANGE.
//                   Corrected calls of evWrite/evRead for calibrated float values.
//     4-11-95  vas  Corrected erroneous call of multi-valued GetValue() for invalid values.
//     5-16-95  JFA  Added support for Callbacks, and fixed trace problems.
//     6- 1-95  vas  Added PPMU code to Execute().
//     6- 9-95  JFA  Added PPMU Callback code.
//     6-12-95  vas  Corrected measure_current auto-ranging for DS
//     6-13-95  JFA  Fixed PPMU Callbacks.
//     6-23-95  JFA  Added support for TR_AUTO_RANGE on Traceback.
//     6-23-95  vas  Revised 'current_pmu' sequence to program clamps after voltage range
//                   Corrected 'test_current_ppmu' measure range selection
//     6-26-95  JWY  add ParamCheck()
//    10-20-95  JFA  Corrected Minor ID computation, per site, during datalog.
//    11-06-95  vas  Revised for D100 multiple TPAs
//    11-30-95  vas  Revised initialization of ETIC variables
//    12-05-95  vas  Corrected missing FAIL indication in DataLog for pin data
//    12-06-95  vas  Revised for high current switching improvements
//    12-12-95  vas  Improved high current switching
//    12-14-95  vas  Corrected datalogging of ganged PMU current measurements
//     4-23-96  vas  Revised high/low current clamp parameter checking (SPR LTXtr05846)
//     9-23-96  vas  Corrected coding error in 'get_voltage_ppmu()' (SPR LTXtr07773)
//     9-27-96  vas  Improved PMU power up/down sequences (SPR LTXtr06332)
//                   Added a new RSEQ_SWAP mode to be a 'make before break' operation and renamed old 'break before make'
//                   mode from RSEQ_SWAP to RSEQ_SWAP_FROM
//                   Removed SWAP_TO, SWAP_FROM, CONN and DISCONN from "test_current_pmu"
//    10-17-96  vas  Revised Delta Series PMU negative force current patch (SPR LTXtr06332)
//    10-17-96  vas  Revised 'current_pmu' sequence to program clamps after voltage range (again) SPR LTXtr08324)
//    10-18-96  vas  Revised 'current_pmu' sequence to program clamps after current range (SPR LTXtr08324)
//    10-21-96  vas  Added RSEQ_SWAP_FROM to PPMU drivers (SPR LTXtr08406)
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//     4-08-97  RST  Added AutoProfiler.
//     1-31-97  JFA  Added Test Column name option.
//     8-07-97  DHJ  LTX06472:  use i_GetResult instead of GetResult in order
//                   to make datalog show **FAIL:OV instead of OVERRIDE when failed
//     1-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//     6-03-98  las  Add support for Fusion HF (WWs DPS board)
//     8-11/98  al   Added Simulation mode.
//     9-05-98  vas  Fix Datalog On Trigger (SPR LTXun00036)
//     9-18-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     4-07-99  vas  Revised to use one datalog class for PMU and PPMU (SPR LTXsj21402)
//     7-30-99  vas  PMU/PPMU relay sequencing support for Test Methods (SPR LTXun02409).
//    10-15-99  vas  Corrected SubmitToMicroflow parameters (SPR LTXun06962).
//    03-20-00  AJI  Added if condition to read_float to avoid printing (..)V in datalog (SPR LTXuc09728)
//     1-16-01  vas  Revised ChannelIterator to use int32 for channels (SPR LTXun14997).
//     4-11-01  JFA  Added datalog for test_current_ppmu_array.
//     7- 5-01  JFA  Added support to datalog message.
//     7-23-01  JW   Added support for VX4 (SPR LTXun16348)
//     9- 7-01  JFA  Allowed Datalog to be bypassed by calling Method.
//    12-16-02  vas  Revised for Digital pin expansion above 1024 (SPR LTXun23525).
//    07-28-03  ss   Updated evWrite/evRead to evWriteDigital/evReadDigital to handle SSync Clk Pins.(SRP ID# 76631)
//    09-08-03  ss   Deferred the programing of PPMU clamps (SPR 77592)
//    09-14-03  ss   Put the PPMU clamps back after PEPPCH/PEPPCL cal factors were put in.
//    06-15-04  nbg  split up writes to PPRNG register due to failures seen on Blade computers
//                   where multiple mode changes sent via single write to PPRNG(ie. - voltage
//                   mode and range) would result in lost data on some pins - SPR 87890.
//    12-24-03  glm  Add validate functions
//    04-07-05  ss   Moved the ParamCheck function to tester specific files
//    04-13-07  glm  Add ProfilerTimer calls

#include <etic/EVe_CurrentPmu.hxx>
#include <etic/EVe_Fifo.hxx>
#include "tc_driver_comm.hxx"

#include <math.h>

#if !defined(EVX_TYPES_HXX)
#endif

#ifndef TPA
#include <ev_datalog.hxx>
#endif

#include <evIterator.hxx>
#include <tester_struct.h>

#define EVr_PMU_FORCEI_DELAY_ON 1e-3  // TEMP DEFINE for pmu force current
#define EVr_PMU_FORCEI_DELAY_OFF 2e-3  // TEMP DEFINE for pmu force current

const int num_tester_pins =  EV_MAX_POSSIBLE_TESTER_PINS;

ETIC_DEFINITIONS(EVe_CurrentPmu);

#if !TPA
EVe_CurrentPmu::EVe_CurrentPmu(Action_E action,
                  const EV_Pgid&        pin_def,
                  const ev_multi_float& value,
                  float                 i_range,
                  float                 v_range,
                  float                 clamp_lo,
                  float                 clamp_hi,
                  const ev_multi_float& lo_lim,
                  const ev_multi_float& hi_lim,
		  ev_RTLS_on_off        state,
                  ev_RTLS_meas_method   method,
                  ev_RTLS_expected      expect,
                  float                 delay,
                  int                   averages,
                  ev_ArrayId*           pin_defarray,
		  ev_ArrayId*           valuearray,
                  ev_ArrayId*           lo_limarray,
                  ev_ArrayId*           hi_limarray,
                  const char*                 log_msg,
                  const ev_MinorId&     minor_id,
                  const char*                 file,
                  unsigned32            line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    Value(value),
    I_Range(i_range),
    V_Range(v_range),
    Clamp_Lo(clamp_lo),
    Clamp_Hi(clamp_hi),
    Lo_Lim(lo_lim),
    Hi_Lim(hi_lim),
    State(state),
    MeasMethod(method),
    Expect(expect),
    Delay(delay),
    Average(averages),
    Measurement(float(0.0)),
    Result(TRUE),
    Error(EVe_NO_ERROR),
    GangedMeas(FALSE),
    PinDefArray(pin_defarray),
    ValueArray(valuearray),
    Lo_LimArray(lo_limarray),
    Hi_LimArray(hi_limarray),
    TPADone(FALSE),
    DisableVoltageClampFixes(FALSE)
{
    boolean UseArray = ((Action == SET_PPMU_ARRAY) || (Action == TEST_PPMU_ARRAY));
    if (!UseArray && (((PinDef.NumPins()) * (EV_CURTP->GetActiveSites().NumberOfSites())) < 48)) {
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
	for (int i = 0; i < num_tester_pins; i++) {
	    MeasVal[i] = TR_NO_FLOAT;
	    ResultAttr[i] = FALSE;
	}

    LogMsg[0] = '\0';
    if (log_msg != NULL && log_msg[0] != '\0')
         strcat(LogMsg,log_msg);
    else strcat(LogMsg, Action == GET || Action == SET || Action == MEASURE || Action == TEST ? "PMU" : "PPMU");

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_CurrentPmu);
    // TM user's simulated result for TPA server to use and return
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    int site = Iter.Start();
    if (EVt_simulated_user_result == 0.0) {
	if ((Lo_Lim != (float)TR_NO_FLOAT) && (Hi_Lim != (float)TR_NO_FLOAT))
	    EVe_simulated_user_result = (Lo_Lim.GetValue(site) + Hi_Lim.GetValue(site)) / 2.0;
	else if (Lo_Lim != (float)TR_NO_FLOAT)
	    EVe_simulated_user_result = Lo_Lim.GetValue(site) + 0.1;
	else if (Hi_Lim != (float)TR_NO_FLOAT)
	    EVe_simulated_user_result = Hi_Lim.GetValue(site) - 0.1;
	else
	    EVe_simulated_user_result = 0.0;
    }
    else
	EVe_simulated_user_result = EVt_simulated_user_result;

    DlogOFF = FALSE ;
    DlogVal = 0.0 ;
    if (EV_CURTP -> GetDlogFilter() == EV_FILTER_OFF) //if datalog is OFF
        DlogOFF = TRUE;
    if ((Action == GET) || (Action == SET) || (Action == MEASURE) || (Action == TEST))
        if (ev_ts -> DynamicConfig.GetDps1_Is_Ps () == TRUE) {
            SetStatusBits (BlockCpmu);
                if (ev_ts -> DynamicConfig.GetDps1_Is_Ps_Error () == FALSE) {
                    ev_ts -> DynamicConfig.SetDps1_Is_Ps_Error ();
                    char Buf[512];
		    if(evC_TesterType == EVX_FX1)
			sprintf (Buf, "OVI1 is being used as a Power Source and may not be used as a CPMU also");
		    else
			sprintf (Buf, "DPS1 is being used as a Power Source and may not be used as a CPMU also");
                    tr_error_handler (ERR_CONTINUE, DEVICE_SUPPORT, TR, "ERROR_1_STR", 0, file, line, Buf);
                }
        }
}
#endif


#if !TPA
#include <rtus_stubs.h>

//#########################################################################
//  Print data to trace or breakpoint function.
//#########################################################################
void EVe_CurrentPmu::
FormatBreakBefore(char* buf, int buflen) const
{
char line[1024] = "";
char substring[1024] = "";
char lbuf[1024] = "";
ev_SiteNumber site = ev_AllSites;
float value = 0.0;
boolean Meas = (boolean)(Action == MEASURE || Action == MEASURE_PPMU);
boolean Test = (boolean)(Action == TEST || Action == TEST_PPMU || Action == TEST_PPMU_ARRAY);
boolean Get = (boolean)(Action == GET || Action == GET_PPMU);
boolean Set = (boolean)(Action == SET || Action == SET_PPMU || Action == SET_PPMU_ARRAY);
boolean PPmu = (boolean)(Action == GET_PPMU || Action == SET_PPMU || Action == TEST_PPMU || Action == TEST_PPMU 
			 || Action == MEASURE_PPMU || Action == TEST_PPMU_ARRAY|| Action == SET_PPMU_ARRAY);
boolean UseArray = (boolean)(Action == TEST_PPMU_ARRAY || Action == SET_PPMU_ARRAY);

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Meas) strcat(line,"measure_");
    else if (Test) strcat(line,"test_");
    else if (Get) strcat(line,"get_");
    const char *pin_names = NULL;
    if (PPmu) {
        if (UseArray) {
            int num_pins = PinDefArray->GetNumPoints ();
            const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray();
	    pin_names = ((EV_Pgid)pin_array[0]).GetExprString(32, TRUE);
            sprintf(substring,"current_ppmu_array([%s",EV_NS(pin_names)); // beginning of pin array
            // SPR 161384 Klocwork memory leak
            if (pin_names)
            {
            for (int ii = 1; ii < num_pins; ii++) {
		pin_names = ((EV_Pgid)pin_array[ii]).GetExprString(32, TRUE);
                sprintf(lbuf,", %s",EV_NS(pin_names));
                strcat (substring, lbuf);
            }
            sprintf(lbuf, "], "); // end of pin array
            strcat (substring, lbuf);
            }
        }
        else {
	    pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
	    sprintf(substring,"current_ppmu(%s, ",EV_NS(pin_names));
	}
    }
    else {
	pin_names = PinDef.GetExprString(100, TRUE);		// Large enough pin names for break point display
	sprintf(substring,"current_pmu(%s, ",EV_NS(pin_names));
    }
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    boolean FirstValue = TRUE;
    if (Get || Set) {
        sprintf(substring,"Value = [");
        if (Value.GetState () == ev_multi_float::GT_NO_CHANGE)
            strcat(substring, "_NC_");
        else {
            for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                if (!FirstValue)
                    strcat(substring,",");
                value = Value.GetValue(site);
                if (value != TR_NO_FLOAT) {
                    sprintf(lbuf,"%sA", EV_NS(fabs(value) > 1e-10 ? EV_NS(feng(value)) : "0"));
                    strcat(substring,lbuf);
                }
                FirstValue = FALSE;
            }
        }
        strcat(substring,"], ");
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (Test) {
        if (UseArray) {
            int num_pins = Lo_LimArray->GetNumPoints ();
            sprintf(substring,"I_min = ["); // beginning of lolimit array
            //boolean FirstPin = TRUE;
            int ii = 0;
            for ( ii = 0; ii < num_pins; ii++) {
                if (ii == 0)
                     strcat(substring,"[");
                else strcat(substring,", [");
                FirstValue = TRUE;
                for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                    const ev_ArrayFloat *value_array = Lo_LimArray->GetConstFloatArray(site);
                    float single_value = value_array[ii];
                    if (!FirstValue)
                        strcat(substring,",");
                    if(single_value != TR_NO_FLOAT) {
                        sprintf(lbuf,"%sA", EV_NS(fabs(single_value) > 1e-10 ? EV_NS(feng(single_value)) : "0"));
                        strcat(substring,lbuf);
                    }
                    FirstValue = FALSE;
                }
                strcat(substring,"]");
            }
            strcat(substring,"], "); // end of lolimit array
            PackTraceBuffer(buf,line,substring,buflen);
            /**********/
            num_pins = Hi_LimArray->GetNumPoints ();
            sprintf(substring,"I_max = ["); // beginning of hilimit array
            //FirstPin = TRUE;
            for (ii = 0; ii < num_pins; ii++) {
                if (ii == 0)
                     strcat(substring,"[");
                else strcat(substring,", [");
                FirstValue = TRUE;
                for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                    const ev_ArrayFloat *value_array = Hi_LimArray->GetConstFloatArray(site);
                    float single_value = value_array[ii];
                    if (!FirstValue)
                        strcat(substring,",");
                    if(single_value != TR_NO_FLOAT) {
                        sprintf(lbuf,"%sA", EV_NS(fabs(single_value) > 1e-10 ? EV_NS(feng(single_value)) : "0"));
                        strcat(substring,lbuf);
                    }
                    FirstValue = FALSE;
                }
                strcat(substring,"]");
            }
            strcat(substring,"], "); // end of hilimit array
        }
        else {
            FirstValue = TRUE;
            sprintf(substring,"I_min = [");
            for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()){
                if (!FirstValue)
                    strcat(substring,",");
                value = Lo_Lim.GetValue(site);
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
                if (!FirstValue)
                    strcat(substring,",");
                value = Hi_Lim.GetValue(site);
                if(value != TR_NO_FLOAT) {
                    sprintf(lbuf,"%sA", EV_NS(fabs(value) > 1e-10 ? EV_NS(feng(value)) : "0"));
                    strcat(substring,lbuf);
                }
                FirstValue = FALSE;
            }
            strcat(substring,"], ");
        }
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (I_Range == TR_NO_FLOAT)
        sprintf(substring,"I_range = , ");
    else if (I_Range == TR_AUTO_RANGE)
         sprintf(substring,"I_range = AUTO, ");
    else sprintf(substring,"I_range = %sA, ", EV_NS(feng(I_Range)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Meas || Test) {
        if (Average == TR_NO_INT)
             sprintf(substring,"Averages = , ");
        else sprintf(substring,"Averages = %d, ",Average);
        PackTraceBuffer(buf,line,substring,buflen);
    }
    else {
        /**********/
        if (!(Action == GET_PPMU || Action == SET_PPMU)) {
            if (V_Range == TR_NO_FLOAT)
                 sprintf(substring,"V_range = , ");
            else sprintf(substring,"V_range = %sV, ", EV_NS(feng(V_Range)));
            PackTraceBuffer(buf,line,substring,buflen);
        }
        /**********/
        if (Clamp_Lo == TR_NO_FLOAT)
             sprintf(substring,"V_clamp_lo = , ");
        else sprintf(substring,"V_clamp_lo = %sV, ", EV_NS(feng(Clamp_Lo)));
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        if (Clamp_Lo == TR_NO_FLOAT)
             sprintf(substring,"V_clamp_hi = , ");
        else sprintf(substring,"V_clamp_hi = %sV, ", EV_NS(feng(Clamp_Hi)));
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    if (State == TR_NO_INT)
         sprintf(substring,"State = , ");
    else sprintf(substring,"State = %s, ",EV_NS(evR_get_state(State)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Delay == TR_NO_FLOAT)
         sprintf(substring,"Delay = , ");
    else sprintf(substring,"Delay = %sS, ", EV_NS(feng(Delay)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Test) {
        /**********/
        if (MeasMethod == MM_NC)
             sprintf(substring,"Measure_method = , ");
        else sprintf(substring,"Measure_method = %s, ",EV_NS(evR_get_meas_method(MeasMethod)));
        PackTraceBuffer(buf,line,substring,buflen);
        /**********/
        if (Expect == TR_NO_INT)
             sprintf(substring,"Expect = , ");
        else sprintf(substring,"Expect = %s, ",EV_NS(evR_get_expect_state(Expect)));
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
        value = measurement.GetValue(site);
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
    if (Get) {
        sprintf(substring,"Result = %s, ", EV_NS(Error ? "FALSE" : "TRUE"));
        PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}

ev_RTLS_types EVe_CurrentPmu::
EticType() const {
    if (Action == TEST || Action == TEST_PPMU || Action == TEST_PPMU_ARRAY)
         return EVr_RTLS_TEST;
    else return EVe_BaseEtic::EticType();
}

boolean EVe_CurrentPmu::
GetReturnVal() const {
Region_Timer rt("EVe_CurrentPmu::GetReturnVal", __FILE__, __LINE__, this);
tr_error_codes_t result = EVe_NO_ERROR;
int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
        if ((tpa_bit & TpaIds) && EticPtr[tpa_index]->Error != EVe_NO_ERROR)
            result = EticPtr[tpa_index]->Error;
    return (result ? FALSE : TRUE);
}

const ev_multi_float& EVe_CurrentPmu::
GetMeasurement() const
{
   Region_Timer rt( "EVe_CurrentPmu::GetMeasurement", __FILE__, __LINE__, this );
    static ev_multi_float result = float(0.0);
    boolean first_tpa = TRUE;

    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
    if (tpa_bit & TpaIds)
        if (first_tpa) {
        first_tpa = FALSE;
        result = EticPtr[tpa_index]->Measurement;
        } else
        result += EticPtr[tpa_index]->Measurement;

    return result;
}
const ev_multi_boolean& EVe_CurrentPmu::
i_GetResult() const
{
   Region_Timer rt( "EVe_CurrentPmu::i_GetResult", __FILE__, __LINE__, this );
    static ev_multi_boolean result = TRUE;
    ev_multi_boolean first_tpa_per_site = TRUE;

    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    ev_SiteNumber site = ev_AllSites;
    for ( site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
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

boolean EVe_CurrentPmu::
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

void EVe_CurrentPmu::
TriggerAfterHook() const
{
    if (Action == SET_PPMU_ARRAY){

 	if( (evC_VX5_TESTER)||(evC_TesterType == EVX_VX4) ){
	    EVe_CurrentPmu *Ptr = (EVe_CurrentPmu *)this;
	    int num_pins = PinDefArray->GetNumPoints ();
	    int num_vals = ValueArray->GetNumPoints ();
	    const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray ();
	    
	    ev_multi_float *values = NULL;
	    if (num_vals > 0){
		values = new ev_multi_float[num_vals];
		EV_ASSERT0(values != NULL, "EVe_CurrentPmu::TriggerAfterHook () cannot allocate more memory!");
	    }
	    
	    if (num_vals > 0){
		ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
		for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()){
		    const ev_ArrayFloat *valuearray = ValueArray->GetConstFloatArray (site);
		    for (int ii = 0; ii < num_vals; ii++){
			values[ii][site] = valuearray[ii];
		    }
		}
	    }
	    
	    Data.WaitTillReceived ();
	    Ptr->Data.Send ((void *)&num_pins, sizeof (num_pins));
	    Data.WaitTillReceived ();
	    Ptr->Data.Send ((void *)&num_vals, sizeof (num_vals));
	    
	    Data.WaitTillReceived ();
	    Ptr->Data.Send ((void *)pin_array, sizeof (pin_array[0]) * num_pins);
	    
	    if (num_vals > 0){
		Data.WaitTillReceived ();
		Ptr->Data.Send ((void *)values, sizeof (values[0]) * num_vals);
	    }
	    
	    Data.WaitTillReceived ();
	    
	    if (values){
		delete [] values;
		values = NULL;
	    }
	}
        /* Don't have to wait until the tpa is done executing */
    }
    else    if (Action == TEST_PPMU_ARRAY)
    {
        EVe_CurrentPmu *Ptr = (EVe_CurrentPmu *)this;
        int num_pins = PinDefArray->GetNumPoints ();
        int num_los = Lo_LimArray->GetNumPoints ();
        int num_his = Hi_LimArray->GetNumPoints ();
        const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray ();

        ev_multi_float *lo_limits = NULL;
        ev_multi_float *hi_limits = NULL;

        if (num_los > 0)
        {
            lo_limits = new ev_multi_float[num_los];
            EV_ASSERT0(lo_limits != NULL, "EVe_CurrentPmu::TriggerAfterHook () cannot allocate more memory!");
        }

        if (num_his > 0)
        {
            hi_limits = new ev_multi_float[num_his];
            EV_ASSERT0(hi_limits != NULL, "EVe_CurrentPmu::TriggerAfterHook () cannot allocate more memory!");
        }

        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        {
            if (num_los > 0)
            {
                const ev_ArrayFloat *lo_limarray = Lo_LimArray->GetConstFloatArray (site);
                for (int ii = 0; ii < num_los; ii++)
                {
                    lo_limits[ii][site] = lo_limarray[ii];
                }
            }
            if (num_his > 0)
            {
                const ev_ArrayFloat *hi_limarray = Hi_LimArray->GetConstFloatArray (site);
                for (int ii = 0; ii < num_his; ii++)
                {
                    hi_limits[ii][site] = hi_limarray[ii];
                }
            }
        }

        Data.WaitTillReceived ();
        Ptr->Data.Send ((void *)&num_pins, sizeof (num_pins));
        Data.WaitTillReceived ();
        Ptr->Data.Send ((void *)&num_los, sizeof (num_los));
        Data.WaitTillReceived ();
        Ptr->Data.Send ((void *)&num_his, sizeof (num_his));

        Data.WaitTillReceived ();
        Ptr->Data.Send ((void *)pin_array, sizeof (pin_array[0]) * num_pins);

        if (num_los > 0)
        {
            Data.WaitTillReceived ();
            Ptr->Data.Send ((void *)lo_limits, sizeof (lo_limits[0]) * num_los);
        }
        if (num_his > 0)
        {
            Data.WaitTillReceived ();
            Ptr->Data.Send ((void *)hi_limits, sizeof (hi_limits[0]) * num_his);
        }

        int32 sync_data = 0;
        Ptr->Data.Send ((void *)&sync_data, sizeof (sync_data));
        Data.WaitTillReceived (); /* Wait for TPA to finish Execute () before continuing */

        if (lo_limits)
            delete [] lo_limits;
        if (hi_limits)
            delete [] hi_limits;
    }

	// if we are using the tc_driver interface, then we need to sync with the tpa here
    // removed 5/2005 W. Brune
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

int EVe_CurrentPmu::
i_ResultSize() const
{
    return PinDef.NumPins();
}

float EVe_CurrentPmu::
i_ResultFloat(EV_Pgid pin, ev_SiteNumber site) const
{
   Region_Timer rt( "EVe_CurrentPmu::i_ResultFloat", __FILE__, __LINE__, this );
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
        if (tpa_bit & TpaIds) {
            return EticPtr[tpa_index]->MeasVal[tc - tpa_index * num_tester_pins];
        }
    }
    return EVe_BaseEtic::i_ResultFloat(pin,site);
    }

    return EVe_BaseEtic::i_ResultFloat(pin,site);
}

boolean EVe_CurrentPmu::
i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
        if (tpa_bit & TpaIds) {
            return EticPtr[tpa_index]->ResultAttr[tc - tpa_index * num_tester_pins];
        }
    }
    return EVe_BaseEtic::i_ResultAttr(pin,site);
    }

    return EVe_BaseEtic::i_ResultAttr(pin,site);
}

void EVe_CurrentPmu::
i_ResultFloat(EV_Pgid pin, ev_multi_float& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
        int tpa_bit = 1;
        int tpa_index = 0;
        for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
            if (tpa_bit & TpaIds) {
            result[site] = EticPtr[tpa_index]->MeasVal[tc - tpa_index * num_tester_pins];
            break;
            }
        }
        if (tpa_index == ev_max_tpa) result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
    }
    else
        result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
    }
}

void EVe_CurrentPmu::
i_ResultAttr(EV_Pgid pin, ev_multi_boolean& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
    int tc = pin.GetTCNum(site);
    if (tc >= 0) {
        int tpa_bit = 1;
        int tpa_index = 0;
        for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
        if ((tc >= tpa_index * num_tester_pins) && (tc < (tpa_index+1) * num_tester_pins))
            if (tpa_bit & TpaIds) {
            result[site] = EticPtr[tpa_index]->ResultAttr[tc - tpa_index * num_tester_pins];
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
void EVe_CurrentPmu::
DataLog(FILE*, int mode) const
{
    if (Expect == EV_DONT_CARE) // Do not datalog
        return;

    boolean first_index = TRUE;

    EVe_CurrentPmu *non_const_this = (EVe_CurrentPmu *) this;
    if (Action == TEST) {
        EV_CurrentPMUDlog *dlog = new EV_CurrentPMUDlog;
        dlog->SetPpmu(FALSE);
        dlog->SetPinDef(PinDef);
        dlog->SetLogMsg(LogMsg);
        if (!GangedMeas)
             dlog->SetResultSize(PinDef.NumPins());
        else dlog->SetResultSize(1);
        dlog->SetFile(__FILE__);
        dlog->SetLine(__LINE__);
        ev_multi_boolean multi_result = i_GetResult();
        ev_multi_float measurement = GetMeasurement();
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next()) {
            dlog->SetMin(Lo_Lim.GetValue(site), site);
            dlog->SetMax(Hi_Lim.GetValue(site), site);
            EV_TRIG_BIT_FIELD dl_trig_bits = EV_CURTP->GetLastDlogBits();
            dlog->SetForce(non_const_this -> DlogVal[site], site);
            EV_CURTP->SetLastDlogBits(dl_trig_bits);   /* restore the DatalogOnTrigger bits */
            int size = PinDef.NumPins();
            if (!GangedMeas)
            {
                evPinIterator PIter(PinDef);
                int ii = 0;
                for (EV_Pgid pin = PIter.Next();
                     PIter.Done() == FALSE;
                     pin = PIter.Next(), ii++)
                {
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
            boolean result = multi_result.GetValue(site);
            dlog->SetResult(result,site);
            EV_DlogCompositeResult CompResult = (EV_DlogCompositeResult) ((int)result & EV_DLOG_RESULT_PASS);
            CompResult = (EV_DlogCompositeResult) (CompResult | (mode & EV_DLOG_OVERRIDE_FAIL));
            dlog->SetCompositeResult(CompResult, site);
        }
        dlog->DlogImmediateFormats();
        // SPR 161384 Klocwork memory leak
        delete dlog;
    }
    //
    //  Datalog Test ppmu
    //
    else if (Action == TEST_PPMU)
    {
        EV_CurrentPMUDlog *dlog = new EV_CurrentPMUDlog;
          dlog->SetLogMsg(LogMsg);
          dlog->SetPpmu(TRUE);
          dlog->SetPinDef(PinDef);
          dlog->SetResultSize(PinDef.NumPins());
          dlog->SetFile(__FILE__);
          dlog->SetLine(__LINE__);

          ev_multi_boolean multi_result = i_GetResult();
     
     
          ev_multi_float   measurement = GetMeasurement();
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        ev_SiteNumber site = 0;
        for ( site = Iter.Start();
             Iter.Done() == FALSE;
             site = Iter.Next())
        {
            dlog->SetMin(Lo_Lim.GetValue(site), site);
            dlog->SetMax(Hi_Lim.GetValue(site), site);
            /* save the DatalogOnTrigger bits since the following ETIC call may change them */
            EV_TRIG_BIT_FIELD dl_trig_bits = EV_CURTP->GetLastDlogBits();
            dlog->SetForce(non_const_this -> DlogVal[site], site); 
            EV_CURTP->SetLastDlogBits(dl_trig_bits);   /* restore the DatalogOnTrigger bits */
            int size = PinDef.NumPins();
            if (size > 0)
            {
                if (!GangedMeas)
                {
                    evPinIterator PIter(PinDef);
                    int ii = 0;
                    for (EV_Pgid pin = PIter.Next();
                         PIter.Done() == FALSE;
                         pin = PIter.Next(), ii++)
                    {
                        dlog->SetPins(pin,ii);
                        dlog->SetAttr(i_ResultAttr(pin,site),ii, site);
                        dlog->SetValue(i_ResultFloat(pin,site),ii, site);
                    }
                }
                else
                {
                    dlog->SetResultSize(1);
                    dlog->SetPins(PinDef,0);
                    dlog->SetAttr(multi_result.GetValue(site),0, site);
                    dlog->SetValue(measurement.GetValue(site),0, site);
                }
            }
            else
            {
                if (!GangedMeas)
                {
                    dlog->SetResultSize(1);
                    dlog->SetPins(PinDef,0);
                    dlog->SetAttr(i_ResultAttr(PinDef, 1),0, site);
                    dlog->SetValue(i_ResultFloat(PinDef, 1),0, site);
                }
                else
                {
                    dlog->SetResultSize(1);
                    dlog->SetPins(PinDef,0);
                    dlog->SetAttr(multi_result.GetValue(site),0, site);
                    dlog->SetValue(measurement.GetValue(site),0, site);
                }
            }
            boolean result = multi_result.GetValue(site);
            dlog->SetResult(result, site);
            EV_DlogCompositeResult CompResult = (EV_DlogCompositeResult) ((int)result & EV_DLOG_RESULT_PASS);
            CompResult = (EV_DlogCompositeResult) (CompResult | (mode & EV_DLOG_OVERRIDE_FAIL));
            dlog->SetCompositeResult(CompResult, site);
        }
          dlog->DlogImmediateFormats();
          // SPR 161384 Klocwork memory leak
        delete dlog;
    }
    else if (Action == TEST_PPMU_ARRAY) {
        //ev_multi_boolean multi_result = i_GetResult();
        //ev_multi_float   measurement = GetMeasurement();
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        ev_multi_float *lo_limits = NULL;
        ev_multi_float *hi_limits = NULL;
        int num_pins = PinDefArray->GetNumPoints ();
        int num_los = Lo_LimArray->GetNumPoints ();
        int num_his = Hi_LimArray->GetNumPoints ();
        const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray ();
        ev_multi_boolean *result_array = new ev_multi_boolean[num_pins];

        EV_ASSERT0(result_array != NULL, "EVe_CurrentPmu::DataLog () cannot allocate more memory!");

        if (num_los > 0) {
            lo_limits = new ev_multi_float[num_los];
            EV_ASSERT0(lo_limits != NULL, "EVe_CurrentPmu::DataLog () cannot allocate more memory!");
        }
        if (num_his > 0) {
            hi_limits = new ev_multi_float[num_his];
            EV_ASSERT0(hi_limits != NULL, "EVe_CurrentPmu::DataLog () cannot allocate more memory!");
        }
        ev_SiteNumber site = 0; 
        for ( site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (num_los > 0) {
                const ev_ArrayFloat *lo_limarray = Lo_LimArray->GetConstFloatArray (site);
                for (int ii = 0; ii < num_los; ii++)
                    lo_limits[ii][site] = lo_limarray[ii];
            }
            if (num_his > 0) {
                const ev_ArrayFloat *hi_limarray = Hi_LimArray->GetConstFloatArray (site);
                for (int ii = 0; ii < num_his; ii++)
                    hi_limits[ii][site] = hi_limarray[ii];
            }
            for (int ii = 0; ii < num_pins; ii++) {
                result_array[ii][site] = TRUE;;
                evPinIterator   PIter((EV_Pgid)pin_array[ii]);
                for (EV_Pgid pin = PIter.Next(); !PIter.Done(); pin = PIter.Next()) {
                    if (i_ResultAttr(pin,site) != TRUE)
                        result_array[ii][site] = FALSE;
                }
            }
        }

        for (int iarray = 0; iarray < num_pins; iarray++) {
            EV_Pgid this_pin = (EV_Pgid) pin_array[iarray];

            // The first of these is already created in BaseEtic:TriggerAfter()
            if(!first_index)
              {
                char buffer[200];
                int col = ev_RunTime.GetTMColumn();
                if (col != -1)
                  sprintf(buffer, "%s", EV_NS(evc_RunTime::GetTestColTitle(col)));
                else sprintf(buffer, "Microflow:  %s", "");
                // SPR 161384 Memory leak
                EV_TestColDlog(buffer, col);
              }
            else
              first_index = FALSE;

            EV_CurrentPMUDlog *dlog = new EV_CurrentPMUDlog();
            dlog->SetPpmu(TRUE);
            dlog->SetLogMsg(LogMsg);
            dlog->SetTestId(EV_CURTP->GetTestId());
            dlog->SetTestId(EV_CURTP->GetTestIdObj());
            dlog->SetTestObject(ev_RunTime.GetTestName());
            dlog->SetPinDef(this_pin);

            /* save the DatalogOnTrigger bits since the following ETIC call may change them */
            EV_TRIG_BIT_FIELD dl_trig_bits = EV_CURTP->GetLastDlogBits();
            (ev_MinorId::NIL).Set();
            EV_CURTP->SetLastDlogBits(dl_trig_bits);   /* restore the DatalogOnTrigger bits */

            dlog->SetResultSize(this_pin.NumPins());

            evPinIterator PIter(this_pin);
            int index = 0;
            EV_Pgid pin;
            for ( pin = PIter.Next(); !PIter.Done(); pin =
                      PIter.Next(), index++)
            {
                dlog->SetPins(pin ,index);
            }

            for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
            {
                float this_lo_lim = TR_NO_FLOAT;
                float this_hi_lim = TR_NO_FLOAT;
                if (num_los > iarray)
                    this_lo_lim = lo_limits[iarray].GetValue(site);
                if (num_his > iarray)
                    this_hi_lim = hi_limits[iarray].GetValue(site);

                dlog->SetMin(this_lo_lim, site);
                dlog->SetMax(this_hi_lim, site);

                dlog->SetForce(non_const_this -> DlogVal[site], site);


                index = 0;
		PIter.Start();
                for (pin = PIter.Next(); !PIter.Done(); pin = PIter.Next(), index++)
                {
                    dlog->SetAttr(i_ResultAttr(pin,site),index, site);
                    dlog->SetValue(i_ResultFloat(pin,site),index, site);
                }
                boolean result = FALSE;
                dlog->SetResult(result = result_array[iarray].GetValue(site), site);
                EV_DlogCompositeResult CompResult = (EV_DlogCompositeResult) ((int)result & EV_DLOG_RESULT_PASS);
                CompResult = (EV_DlogCompositeResult) (CompResult | (mode & EV_DLOG_OVERRIDE_FAIL));
                dlog->SetCompositeResult(CompResult, site);
            }
            dlog->SetFileName(__FILE__);
            dlog->SetLineNo(__LINE__);
            dlog->SetTime();
            dlog->DlogImmediateFormat();
            // SPR 161384 Klocwork memory leak
            delete dlog;
        }
        if (lo_limits)
            delete [] lo_limits;
        if (hi_limits)
            delete [] hi_limits;
        if (result_array)
            delete [] result_array;
    }
}

//#########################################################################
//
//  UpdateTestSummary function.
//
//#########################################################################
void EVe_CurrentPmu::
UpdateTestSummary() const
{
    if (Action == TEST)
    {
        const ev_multi_boolean& multi_result = i_GetResult();
        const ev_multi_float& measurement = GetMeasurement();
        unsigned short num_pins = PinDef.NumPins();
        unsigned short num_values = (GangedMeas || num_pins <= 0) ? 1 : num_pins;
        float *values = new float[num_values];
        boolean *results = new boolean[num_values];

        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            if (!GangedMeas)
            {
                int index = 0;
                evPinIterator PIter(PinDef);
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
        }

        delete[] values;
        delete[] results;
    }
    else if (Action == TEST_PPMU)
    {
        ev_multi_boolean multi_result = i_GetResult();
        ev_multi_float measurement = GetMeasurement();
        unsigned short num_pins = PinDef.NumPins();
        unsigned short num_values = (GangedMeas || num_pins <= 0) ? 1 : num_pins;
        float *values = new float[num_values];
        boolean *results = new boolean[num_values];

        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        ev_SiteNumber site = 0;
        for ( site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())
        {
            if (num_pins > 0)
            {
                if (!GangedMeas)
                {
                    evPinIterator PIter(PinDef);
                    int index = 0;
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
            }
            else
            {
                if (!GangedMeas)
                {
                    values[0] = (float) i_ResultFloat(PinDef, 1);
                    results[0] = i_ResultAttr(PinDef, 1);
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
            }
        }

        delete[] values;
        delete[] results;
    }
    else if (Action == TEST_PPMU_ARRAY)
    {
       unsigned short num_pins = PinDefArray->GetNumPoints ();
       const ev_ArrayInt *pin_array = PinDefArray->GetConstIntArray ();

        for (int iarray = 0; iarray < num_pins; iarray++)
        {
            EV_Pgid this_pin = (EV_Pgid) pin_array[iarray];

            ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
            ev_SiteNumber site = 0;
            for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
            {
                unsigned short num_values = this_pin.NumPins();
                float *values = new float[num_values];
                boolean *results = new boolean[num_values];

                evPinIterator PIter(this_pin);
                int index = 0;
                EV_Pgid pin;

		PIter.Start();
                for (pin = PIter.Next(); !PIter.Done(); pin = PIter.Next(), index++)
                {
                    values[index] = (float) i_ResultFloat(pin, site);
                    results[index] = i_ResultAttr(pin, site);
                }

                DlogTestInfo::UpdateSummaryRecord(site,
                                                  LogMsg,
                                                  num_values,
                                                  results,
                                                  values,
                                                  this_pin);                                                  

                delete[] values;
                delete[] results;
            }

            // EVe_CurrentPmu::Datalog() calls read_float() here to
            // retrieve the force value, which also increments the
            // MinorId.  We'll explicitly increment the MinorId here so
            // both CurrentPMU and VoltagePMU handle TestIds the same.  
            // (LTXun17661)
            (ev_MinorId::NIL).Set();
        }
    }
}


boolean EVe_CurrentPmu::
ClampParamCheck() const
{
   // this relationship check of upper to lower clamp values is always done for Delta Series
   if(BadParameter((reg_names)EVp_PMU_VMIN,Clamp_Lo,(reg_names)EVp_PMU_VMAX,Clamp_Hi,(float)0.0,PinDef,EVp_LESS_THAN))
      return(FALSE);

      return(TRUE);
}

void EVe_CurrentPmu::
Get(ev_multi_float& value,
    float& i_range,
    float& v_range,
    float& clamp_lo,
    float& clamp_hi,
    ev_RTLS_on_off& state,
    float& delay)
{
    boolean first_tpa = TRUE;
    ev_multi_boolean first_tpa_per_site = TRUE;
    int tpa_bit = 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
            // merge single-valued data
    if (tpa_bit & TpaIds) {
        if (first_tpa) {
        first_tpa = FALSE;
        i_range  = EticPtr[tpa_index]->I_Range;
        v_range  = EticPtr[tpa_index]->V_Range;
        clamp_lo = EticPtr[tpa_index]->Clamp_Lo;
        clamp_hi = EticPtr[tpa_index]->Clamp_Hi;
        state    = EticPtr[tpa_index]->State;
        delay    = EticPtr[tpa_index]->Delay;
        }
        else
        {
        if (i_range != EticPtr[tpa_index]->I_Range) i_range = TR_MULTI_FLOAT;
        if (v_range != EticPtr[tpa_index]->V_Range) v_range = TR_MULTI_FLOAT;
        if (clamp_lo != EticPtr[tpa_index]->Clamp_Lo) clamp_lo = TR_MULTI_FLOAT;
        if (clamp_hi != EticPtr[tpa_index]->Clamp_Hi) clamp_hi = TR_MULTI_FLOAT;
        if (state != EticPtr[tpa_index]->State) state = (ev_RTLS_on_off)TR_MULTI_INT;
        if (delay != EticPtr[tpa_index]->Delay) delay = TR_MULTI_FLOAT;
        }
    }
            // merge multi-valued data
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (tpa_bit & TPAsPerSite[site]) {
        if (first_tpa_per_site[site]) {
            first_tpa_per_site[site] = FALSE;
            value[site] = EticPtr[tpa_index]->Value[site];
        } else
            if (value[site] != EticPtr[tpa_index]->Value[site]) value[site] = TR_MULTI_FLOAT;
        }
    }
    }
}

#endif


/* Outlined Global Functions */
#if !TPA
boolean
get_current_pmu(const EV_Pgid&    pin_def,
                ev_multi_float&   value,
                float&            i_range,
                float&            v_range,
                float&            v_lim_lo,
                float&            v_lim_hi,
                ev_RTLS_on_off&   state,
                float&            delay,
                const ev_MinorId& minor_id,
                const char*             source_file,
                unsigned32        line_num)
{
    ProfilerTimer pt("get_current_pmu driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_CurrentPmu* pmu = new EVe_CurrentPmu(EVe_CurrentPmu::GET,
               pin_def,
               value,
               i_range,
               v_range,
               v_lim_lo,
               v_lim_hi,
               _NV_,
               _NV_,
               state,
               MM_NC,
               EX_NC,
               delay,
               TR_NO_INT,
               NULL,
               NULL,
               NULL,
               NULL,
               "",
               minor_id,
               source_file,
               line_num);
    if (pmu->ParamCheck()==FALSE) {
        pmu->SetStatusBits(EVe_BaseEtic::ParamError);
        pmu->SetParamCheckFail(TRUE);
        return(FALSE);
    }
    pmu->DoRPC(TRUE);
    pmu->Get(value, i_range, v_range, v_lim_lo, v_lim_hi, state, delay);
    return(pmu->GetReturnVal());
}

void
current_pmu(int32 pin_def,
            float value,
            float i_range,
            float v_range,
            float clamp_lo,
            float clamp_hi,
            ev_RTLS_on_off state,
            float delay,
            const char *source_file,
            unsigned32 line_num,
            boolean)
{
    EV_Pgid sPin(pin_def);
    const ev_MinorId minor_id(ev_MinorId::NIL);
    const ev_multi_float Val(value);
    int num_averages = 1;
    current_pmu(sPin, Val, i_range, v_range, clamp_lo, clamp_hi, state, delay, minor_id, source_file, line_num);

}

const ev_multi_float&
measure_current_pmu(const EV_Pgid& pin_def,
            float i_range,
            int averages,
            float delay,
            const ev_MinorId& minor_id,
            const char *source_file,
            unsigned32 line_num)
{
    ProfilerTimer pt( "measure_current_pmu driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_CurrentPmu* pmu =
    new EVe_CurrentPmu(EVe_CurrentPmu::MEASURE,
               pin_def,
               _NV_,
               i_range,
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               _NV_,
               _NV_,
               OO_NC,
               MM_NC,
               EX_NC,
               delay,
               averages,
               NULL,
               NULL,
               NULL,
               NULL,
               "",
               minor_id,
               source_file,
               line_num);
    if(pmu->ParamCheck()== FALSE){
        pmu->SetStatusBits(EVe_BaseEtic::ParamError);
        pmu->SetParamCheckFail(TRUE);
        return(pmu->GetMeasurement());
    }
    if(ev_ts->pec_to_gto_pin_map.gto_hardware_flag)
	pmu->DoRPC(FALSE);
    else
	pmu->DoRPC(TRUE);
    return pmu->GetMeasurement();
}


void
current_ppmu(const EV_Pgid& pin_def,
        const ev_multi_float& value,
        float i_range,
        float v_limit_lo,
        float v_limit_hi,
        ev_RTLS_on_off state,
        float delay,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num)
{
    ProfilerTimer pt( "current_ppmu driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    if(EV_CURTP -> HasPinAttr (pin_def, evAttr_PECHV) == TRUE)
	ev_ts->TesterHWConfig.tester_config.PpmuInFIMode = TRUE;

    EVe_CurrentPmu* ppmu =
    new EVe_CurrentPmu(EVe_CurrentPmu::SET_PPMU,
               pin_def,
               value,
               i_range,
               TR_NO_FLOAT,
               v_limit_lo,
               v_limit_hi,
               _NV_,
               _NV_,
               state,
               MM_NC,
               EX_NC,
               delay,
               TR_NO_INT,
               NULL,
               NULL,
               NULL,
               NULL,
               "",
               minor_id,
               source_file,
               line_num);
    if(ppmu->ParamCheck()==FALSE){
        ppmu->SetStatusBits(EVe_BaseEtic::ParamError);
        ppmu->SetParamCheckFail(TRUE);
        return;
    }
    ppmu->DoRPC(FALSE);
}


const ev_multi_boolean&
test_current_ppmu(const EV_Pgid& pin_def,
          const ev_multi_float& i_min,
          const ev_multi_float& i_max,
          float i_range,
          int averages,
          float delay,
          ev_RTLS_on_off state,
          ev_RTLS_expected expect,
          ev_multi_float *meas_array,
          const ev_MinorId& minor_id,
          const char *source_file,
          unsigned32 line_num)
{
    ProfilerTimer pt( "test_current_ppmu driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    // Ensure EVr_RTLS_TEST type etics (used by LastTest) are created on GlobalFifo
    // instead of BreakPoint fifo. If we are already on GlobalFifo, the constructor/
    // destructor of EV_FifoSwitchReverse would do nothing. If we are BreakPointFifo,
    // the constructor would switch it to GlobalFifo before the following etic call
    // and the destructor would automatically switch it back to BreakPointFifo.
    EV_FifoSwitchReverse switch_fifo_reverse(__FILE__, __LINE__);

    EVe_CurrentPmu* ppmu =
    new EVe_CurrentPmu(EVe_CurrentPmu::TEST_PPMU,
               pin_def,
               _NV_,
               i_range,
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               TR_NO_FLOAT,
               i_min,
               i_max,
               state,
               MM_NC,
               expect,
               delay,
               averages,
               NULL,
               NULL,
               NULL,
               NULL,
               "",
               minor_id,
               source_file,
               line_num);
    if(ppmu->ParamCheck()==FALSE){
        ppmu->SetStatusBits(EVe_BaseEtic::ParamError);
        ppmu->SetParamCheckFail(TRUE);
        return(ppmu->GetResult());
    }
    if(ev_ts->pec_to_gto_pin_map.gto_hardware_flag)
	ppmu->DoRPC(FALSE);
    else
	ppmu->DoRPC(TRUE);

    if (meas_array) {
        evPinIterator PIter(pin_def);
        int index = 0;
        for (EV_Pgid pin = PIter.Next(); !PIter.Done(); pin = PIter.Next(), index++) {
            ppmu->ResultFloat(pin,meas_array[index]);
        }
    }
    return ppmu->GetResult();
}

#endif
