//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_VoltagePs.cxx
// Created: Dec 15, 1994
// Description:
//
// History:
//    12-30-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     1-20-95  vas  Revised pin looping
//     2-03-95  vas  Code corrections
//     2-18-95  vas  Modified evWrite calls for float->reg conversion
//     2-28-95  vas  Modified evRead calls for reg->float conversion
//     5-22-95  JFA  Added support for Callbacks, and fixed trace problems.
//     7-2-95   JWY  Added ParamCheck
//    10-27-95  vas  Revised for D100 multiple TPAs
//    11-30-95  vas  Revised initialization of ETIC variables
//     6-13-96  vas  Revised Delta Series power up/down sequence
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-08-97  RST  Added AutoProfiler.
//    01-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//    06-03-98  las  Add support for Fusion HF (WWs DPS board)
//    08-11-04  glm  Added validate functions
//    04-18-07  glm  Add ProfilerTimer calls

#include <etic/EVe_VoltagePs.hxx>
#include "include/Profiler/Region_Timer.hxx"
#include "include/etic/EVe_Utilities.hxx"
#include <math.h>

#ifdef TPA
#include <stdio.h>
#else
//#include <tc_driver_comm.hxx>
#endif


ETIC_DEFINITIONS(EVe_VoltagePs);

#if !TPA
EVe_VoltagePs::
EVe_VoltagePs(Action_E action,
	      const EV_Pgid& pin_def,
	      const ev_multi_float& vcc,
	      float i_range,
	      float i_limit,
	      ev_RTLS_on_off state,
	      float delay,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    Vcc(vcc),
    I_Range(i_range),
    I_Limit(i_limit),
    State(state),
    Delay(delay),
    TPADone(FALSE)
{
    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_VoltagePs);
}

EVe_VoltagePs::
EVe_VoltagePs(Action_E action,
	      const EV_Pgid& pin_def,
	      ev_multi_float& vcc,
              float force_vrange,
	      float meas_irange,
              boolean meas_v,
              float clamp_imax,
              float clamp_imin,
              int   average,
              float delay,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    PinDef(pin_def),
    Vcc(vcc),
    Average(average),
    Force_Vrange(force_vrange),
    Meas_Irange(meas_irange),
    Meas_V(meas_v),
    Clamp_Imax(clamp_imax),
    Clamp_Imin(clamp_imin),
    Delay(delay),
    TPADone(FALSE)
{
    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_VoltagePs);
}
#endif


#if !TPA
#include <rtus_stubs.h>
void EVe_VoltagePs::
FormatBreakBefore(char *buf,int buflen) const
{
char line[1024];
char substring[1024];
char lbuf[1024];
ev_SiteNumber site;
boolean GetAction = (boolean)(Action == GET);

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (GetAction) strcat(line,"get_");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"voltage_ps(%s, ",EV_NS(pin_names));
    strcat(line,substring);
    /**********/
ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
boolean FirstValue = TRUE;

ev_multi_float merged_vcc;

    if (GetAction) {  // merge multi-TPA 'Vcc' values
	ev_multi_boolean first_tpa_per_site = TRUE;
	int tpa_bit = 1;
	for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
	    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		if (tpa_bit & TPAsPerSite.GetValue(site)) {
		    if (first_tpa_per_site[site]) {
			first_tpa_per_site[site] = FALSE;
			merged_vcc[site] = EticPtr[tpa_index]->Vcc[site];
		    } else
			if (merged_vcc[site] != EticPtr[tpa_index]->Vcc[site]) merged_vcc[site] = TR_MULTI_FLOAT;
		}
	    }
	}
    }
    else
	merged_vcc = Vcc;

    sprintf(substring,"Value = [");

    if (merged_vcc.GetState () == ev_multi_float::GT_NO_CHANGE) {
        strcat(substring, "_NC_");
    }
    else {
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		if (!FirstValue) strcat(substring,",");
float  	value = merged_vcc.GetValue(site);
	    if(value != TR_NO_FLOAT) {
			sprintf(lbuf,"%sV", EV_NS(fabs(value) > 1e-4 ? EV_NS(feng(value)) : "0"));
			strcat(substring,lbuf);
	    }
		FirstValue = FALSE;
	}
    }
    strcat(substring,"], ");
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (I_Range == TR_NO_FLOAT)
		sprintf(substring,"I_range = , ");
    else
		sprintf(substring,"I_range = %sA, ", EV_NS(feng(I_Range)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (I_Limit == TR_NO_FLOAT)
		sprintf(substring,"I_clamp =  ,");
    else
		sprintf(substring,"I_clamp = %sA, ", EV_NS(feng(I_Limit)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
	if (State == TR_NO_INT)
	    sprintf(substring,"State = , ");
	else
	    sprintf(substring,"State = %s, ",EV_NS(evR_get_state(State)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Delay == TR_NO_FLOAT)
		sprintf(substring,"Delay = , ");
    else
		sprintf(substring,"Delay = %sS, ", EV_NS(feng(Delay)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (GetAction) {
		sprintf(substring,"Result = %s, ", EV_NS(Result ? "FALSE" : "TRUE"));
	    PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}


void EVe_VoltagePs::
Get(ev_multi_float& vcc,
    float& i_range,
    float& i_limit,
    ev_RTLS_on_off& state,
    float& delay)
{
   // Region_Timer rt( "EVe_VoltagePs::Get", __FILE__, __LINE__, this );
    boolean first_tpa = TRUE; 
    ev_multi_boolean first_tpa_per_site	= TRUE;
    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
			// merge single-valued data
	if (tpa_bit & TpaIds) {
                if (first_tpa) {
                    first_tpa = FALSE;
                    i_range = EticPtr[tpa_index]->I_Range;
                    i_limit = EticPtr[tpa_index]->I_Limit;
                    state = EticPtr[tpa_index]->State;
                    delay = EticPtr[tpa_index]->Delay; 
                }
                else
                {
                    if (i_range != EticPtr[tpa_index]->I_Range) i_range = TR_MULTI_FLOAT;
                    if (i_limit != EticPtr[tpa_index]->I_Limit) i_limit = TR_MULTI_FLOAT;
                    if (state != EticPtr[tpa_index]->State) state = (ev_RTLS_on_off)TR_MULTI_INT;
                    if (delay != EticPtr[tpa_index]->Delay) delay = TR_MULTI_FLOAT;
                }
			// merge multi-valued data
	    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		if (tpa_bit & TPAsPerSite[site]) {
		    if (first_tpa_per_site[site]) {
			first_tpa_per_site[site] = FALSE;
			vcc[site] = EticPtr[tpa_index]->Vcc[site];
		    } else
			if (vcc[site] != EticPtr[tpa_index]->Vcc[site]) vcc[site] = TR_MULTI_FLOAT;
		}
	    }
	}
}

boolean EVe_VoltagePs::
GetReturnVal() const
{
    tr_error_codes_t result = EVe_NO_ERROR;

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
	if ((tpa_bit & TpaIds) && (EticPtr[tpa_index]->Result != EVe_NO_ERROR))
	    result = EticPtr[tpa_index]->Result;

    return (result ? FALSE : TRUE);
}

boolean
get_voltage_ps(const EV_Pgid& pin_def,
	       ev_multi_float& vcc,
	       float& i_range,
	       float& i_limit,
	       ev_RTLS_on_off& state,
	       float& delay,
	       const ev_MinorId& minor_id,
	       const char *source_file,
	       unsigned32 line_num)
{
    ProfilerTimer pt( "get_voltage_ps driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_VoltagePs* etic = 
	new EVe_VoltagePs(EVe_VoltagePs::GET,
			   pin_def,
			   vcc,
			   i_range,
			   i_limit,
			   state,
			   delay,
			   minor_id,
			   source_file,
			   line_num);

    if(etic->ParamCheck() == FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(FALSE);
    }
    etic->DoRPC(TRUE);

    etic->Get(vcc, i_range, i_limit, state, delay);

    return(etic->GetReturnVal());
}

// removed 5/2005 W. Brune
#endif //if !TPA
