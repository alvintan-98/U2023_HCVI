//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer
// Module: EVe_VoltageCalibrator.cxx
// Created: April 26, 1995
// Description:
//    This is a version for the HP 3458A meter. It is not written for multi-site.
//
// History:
//    04-26-95  vas  Initial version
//     5-24-95  JFA  Added support for Callbacks, and fixed trace problems.
//     6-20-95  vas  Added Delta Series code for HP3458A meter
//    10-05-95  vas  Revised for D100 multiple TPAs
//    01-08-96  vas  Added "integration time" parameter
//     3-18-96  vas  Added check for TR_NO_FLOAT delay
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-08-97  RST  Added AutoProfiler.
//    01-18-02  vas  Revised for Fusion HF (SPR LTXun19661).
//    05-14-04  SS   Added support for Fusion HFi.
//    08-18-04  glm  Add validate functions
//    04-18-07  glm  Add ProfilerTimer calls

#include <etic/EVe_VoltageCalibrator.hxx>
#include <math.h>
#include <etic/EVe_Validate.hxx>

#ifdef TPA
#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <primitives.h>
#include <rtls_bit_codes.h>
#include <tr_magic.h>
#include <tr_reg_bit_values.h>
#include <tpa.h>
#include <packet.h>
#include <reg_exceptions.h>
#include <rtts_macros.h>
#include <hwp.h>
#else /* !TPA */
#include <ev_TM_cbit.hxx>
#include <RunTimeData.hxx>
#include <ev_datalog.hxx>
#include <tr_reg_bit_values.h>
#include <rtts_stubs.h>
#include "include/tc_intp.ph"

#endif /* TPA */

#if !defined(TPA)

unsigned32 EVe_VoltageCalibrator::ErrorFlags = 0;

#endif

#include <evIterator.hxx>

ETIC_DEFINITIONS(EVe_VoltageCalibrator);

EVe_VoltageCalibrator::
EVe_VoltageCalibrator(Action_E action,
	       const EV_Pgid& pin_def,
	       const ev_multi_float& lo_limit,
	       const ev_multi_float& hi_limit,
	       float v_range,
	       int averages,
	       float delay,
	       float integration_time,
	       ev_RTLS_on_off unit_c,
	       ev_RTLS_expected expected,
	       const ev_MinorId& minor_id,
	       const char *file,
	       unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    LoLimit(lo_limit),
    HiLimit(hi_limit),
    VRange(v_range),
    Average(averages),
    Delay(delay),
    IntTime(integration_time),
    Unit_C(unit_c),
    Expected(expected),
    Result(TRUE),
    Measurement(0.0)
{
    COPY_ETIC_DATA(EVe_VoltageCalibrator);
}

const float EVe_VoltageCalibrator::
GetMeasurement() const 
{ 
    return Measurement; 
}


#if !TPA
#include <rtus_stubs.h>
ev_RTLS_types EVe_VoltageCalibrator::
EticType() const
{
    if (Action == TEST)
	return EVr_RTLS_TEST;
    else
	return EVe_BaseEtic::EticType();
}

int EVe_VoltageCalibrator::
i_ResultSize() const
{
    return PinDef.NumPins();
}

float EVe_VoltageCalibrator::
i_ResultFloat(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0)
	return MeasVal[tc];
    else
	return EVe_BaseEtic::i_ResultFloat(pin,site);
}

boolean EVe_VoltageCalibrator::
i_ResultAttr(EV_Pgid pin, ev_SiteNumber site) const
{
    int tc = pin.GetTCNum(site);
    if (tc >= 0)
	return ResultAttr[tc];
    else
	return EVe_BaseEtic::i_ResultAttr(pin,site);
}

void EVe_VoltageCalibrator::
i_ResultFloat(EV_Pgid pin, ev_multi_float& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start();
	 !Iter.Done();
	 site = Iter.Next())
    {
	int tc = pin.GetTCNum(site);
	if (tc >= 0)
	    result[site] = MeasVal[tc];
	else
	    result[site] = EVe_BaseEtic::i_ResultFloat(pin,site);
    }
}

void EVe_VoltageCalibrator::
i_ResultAttr(EV_Pgid pin, ev_multi_boolean& result) const
{
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start();
	 !Iter.Done();
	 site = Iter.Next())
    {
	int tc = pin.GetTCNum(site);
	if (tc >= 0)
	    result[site] = ResultAttr[tc];
	else
	    result[site] = EVe_BaseEtic::i_ResultAttr(pin,site);
    }
}

void EVe_VoltageCalibrator::
DataLog(FILE*, int) const	// Only use the FILE ptr for direct ascii
			// output. Otherwise use the datalog objects.
{
    if (Action == TEST) {
    }
}

void EVe_VoltageCalibrator::
FormatBreakBefore(char *buf,int buflen) const
{

char line[1024];
char substring[1024];
boolean Meas = (boolean)(Action == MEASURE);

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Meas)
		strcat(line,"measure_");
    else
		strcat(line,"test_");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"voltage_calibrator(%s, ",EV_NS(pin_names));
    strcat(line,substring);
    /**********/
    if (VRange == TR_NO_FLOAT)
		sprintf(substring,"V_range = , ");
    else if (VRange == TR_AUTO_RANGE)
		sprintf(substring,"V_range = AUTO, ");
    else
		sprintf(substring,"V_range = %sV, ", EV_NS(feng(VRange)));
    /**********/
    if (Delay == TR_NO_FLOAT)
		sprintf(substring,"Delay = , ");
    else
		sprintf(substring,"Delay = %sS, ", EV_NS(feng(Delay)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (IntTime == TR_NO_FLOAT)
		sprintf(substring,"Integration Time = , ");
    else
		sprintf(substring,"Integration Time = %sS, ", EV_NS(feng(IntTime)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
	if (Unit_C == TR_NO_INT)
	    sprintf(substring,"State = , ");
	else
	    sprintf(substring,"State = %s, ",EV_NS(evR_get_state(Unit_C)));
	PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Meas) {
		if (Measurement == TR_NO_FLOAT)
		    sprintf(substring,"Measurement = , ");
		else
			sprintf(substring,"Measurement = %sV, ", EV_NS(fabs(Measurement) > 1e-7 ? EV_NS(feng(Measurement)) : "0"));
		PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}

const ev_multi_boolean& EVe_VoltageCalibrator::
i_GetResult() const 
{ 
    return Result; 
}


boolean EVe_VoltageCalibrator::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK() && Action==MEASURE){
        if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
           BadParameter((reg_names)EVp_PMU_VR,VRange,PinDef) ||
           BadParameter((reg_names)EVp_DLY,Delay,PinDef) ||
           BadParameter((reg_names)EVp_DLY,IntTime,PinDef) ||
           BadParameter((reg_names)EVp_UNIT_C,(int)Unit_C,PinDef)){
                        //nasty trick for handling
                                          //indirect return value to the calling routine
            EVe_VoltageCalibrator *tmp = (EVe_VoltageCalibrator *)this;
            tmp->Measurement           = TR_NO_FLOAT; 
            return(FALSE);
        }
    }
    return(TRUE);
}

#endif

#if !TPA
#endif

#if TPA
void EVe_VoltageCalibrator::
Execute()
{
}
#endif

#if !TPA

boolean
validate_measure_voltage_calibrator( const char *method_name,
                                     boolean runtime,
                                     evc_Pgid &pin_def,
		                     const char *v_range_name,          float v_range,
		                     const char *delay_name,            float delay,
		                     const char *integration_time_name, float integration_time,
		                     const char *state_name,            ev_RTLS_on_off state,
		                     const ev_MinorId& minor_id,
		                     const char *source_file,
                                     unsigned32 line_num)
{
    // the following variables are to remove compiler warnings
    const ev_MinorId& dummy_minor_id  = minor_id;
    const char *dummy_source_file           = source_file;
    unsigned32 dummy_line             = line_num;

    char error_msg[512];

    Region_Timer rt( "validate_measure_voltage_calibrator", __FILE__, __LINE__, 0 );

    if (VALIDATE_NEED_PARAM_CHECK()) {
	if (!runtime) {
            if (InvalidParameter((reg_names)EVp_PIN_DEF,(int)pin_def,"",pin_def,method_name) ||
                InvalidParameter((reg_names)EVp_PMU_VR,v_range,v_range_name,pin_def,method_name) ||
                InvalidParameter((reg_names)EVp_UNIT_C,state,state_name,pin_def,method_name) ||
                InvalidParameter((reg_names)EVp_DLY,delay,delay_name,pin_def,method_name) ||
                InvalidParameter((reg_names)EVp_DLY,integration_time,integration_time_name,pin_def,method_name)) {
                return(FALSE); 
            }
            if (pin_def.Valid() && !pin_def.IsPin()) {
                StoreTextError("Measurement of multiple pins is not supported by this method.\n   The Test_pins field must contain a single pin",method_name);
                return(FALSE);
            }
            if (state != TR_NO_INT && !((state >= RSEQ && state <= RSEQ_SWAP) || state == RSEQ_SWAP_FROM)) {
                sprintf(error_msg,"%s selection is not allowed.\n   Double-click the %s field for a list of valid selections",
                        EV_NS(state_name),EV_NS(state_name));
                StoreTextError(error_msg,method_name);
                return(FALSE);
            }
	}
        else {
            if (!pin_def.Valid()) {
                StoreTextError("No pins are specified in the Test_pins field. \n   Test_pins are required for this method",method_name);
                return(FALSE);
            }
            if (!pin_def.IsPin()) {
                StoreTextError("Measurement of multiple pins is not supported by this method.\n   The Test_pins field must contain a single pin",method_name);
                return(FALSE);
            }
	}
    }
    return(TRUE);
}

#endif //if !TPA
