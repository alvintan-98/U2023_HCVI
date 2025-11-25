// Copyright (C) LTX-Credence Corp. 2009
//               ALL RIGHTS RESERVED
//
// Author: Charles Ko
// Module: EVe_SerdesCurrentPpmu.cxx
// Created: Dec 23 2009
// Description:
//
// History:
//    12-23-09  cko Initial version
//		removed all calls to ParamCheck - OC 8/19/2011

#include <etic/EVe_SerdesCurrentPpmu.hxx>
#include "include/etic/EVe_Validate.hxx"

#include <math.h>

#if !defined(EVX_TYPES_HXX)
#endif

#ifndef TPA
#include <ev_datalog.hxx>
#endif



const int num_tester_pins = EV_NUM_HSIO_PINS;

ETIC_DEFINITIONS(EVe_SerdesCurrentPpmu);

#if !TPA

extern boolean IsHSIOPinType(const EV_Pgid& pin_def, const char *funcName );

EVe_SerdesCurrentPpmu::EVe_SerdesCurrentPpmu(Action_E              action,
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
					     const char*           /* log_msg */,
					     const ev_MinorId&     minor_id,
					     const char*           file,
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
      TPADone(FALSE)
{

    for( int tIdx=0; tIdx < EV_NUM_HSIO_PINS; tIdx++ ) {
	MeasVal   [ tIdx ] = TR_NO_FLOAT;
	ResultAttr[ tIdx ] = FALSE;
    }
   
    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_SerdesCurrentPpmu);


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



}





boolean EVe_SerdesCurrentPpmu::
GetReturnVal() const {
    Region_Timer rt("EVe_SerdesCurrentPpmu::GetReturnVal", __FILE__, __LINE__, this);
    tr_error_codes_t result = EVe_NO_ERROR;
    int tpa_index = 0;
    result = EticPtr[tpa_index]->Error;

    if( result == EVe_NO_ERROR )
	return TRUE;
    else
	return FALSE;
}

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

const ev_multi_boolean& EVe_SerdesCurrentPpmu::
i_GetResult() const
{
    
    static ev_multi_boolean result = TRUE;
    ev_multi_boolean first_tpa_per_site = TRUE;
    
 
    int tpa_index = 0;
    
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {		
	result[site] = EticPtr[tpa_index]->Result[site];
           	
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
    
    return result;
}



void EVe_SerdesCurrentPpmu::
Get(ev_multi_float &value,
    float          &i_range,
    float          &v_range,
    float          &clamp_lo,
    float          &clamp_hi,
    ev_RTLS_on_off &state,
    float          &delay    )
{
    int tpa_index = 0;
    
    i_range  = EticPtr[tpa_index]->I_Range;
    v_range  = EticPtr[tpa_index]->V_Range;
    clamp_lo = EticPtr[tpa_index]->Clamp_Lo;
    clamp_hi = EticPtr[tpa_index]->Clamp_Hi;
    state    = EticPtr[tpa_index]->State;
    delay    = EticPtr[tpa_index]->Delay;
    
    // merge multi-valued data
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {       	
	value[site] = EticPtr[tpa_index]->Value[site];		
    }
}


boolean get_serdes_current_ppmu( const EV_Pgid    &pin_def,
				 ev_multi_float   &value,
				 float       &i_range,
				 float       &v_range,
				 float       &v_lim_lo,
				 float       &v_lim_hi,
				 ev_RTLS_on_off   &state,
				 float       &delay,
				 const ev_MinorId &minor_id,
				 const char       *source_file,
				 unsigned32        line_num    )
{
    ProfilerTimer pt( "get_current_ppmu driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesCurrentPpmu* ppmu =
	new EVe_SerdesCurrentPpmu(EVe_SerdesCurrentPpmu::GET_PPMU,
				  pin_def,
				  value,
				  i_range,
				  v_range,
				  v_lim_lo,  // clamp_lo
				  v_lim_hi,  // clamp_hi
				  _NV_,      // ev_multi_float lo_lim
				  _NV_,      // ev_multi_float hi_lim
				  state,     // ev_RTLS_on_off state
				  MM_NC,     // ev_RTLS_meas_method method
				  EX_NC,     // ev_RTLS_expected expect
				  delay, 
				  TR_NO_INT, // average
				  "",        // log_msg
				  minor_id,
				  source_file,
				  line_num);
    ppmu->DoRPC(TRUE);
    ppmu->Get(value, i_range, v_range, v_lim_lo, v_lim_hi, state, delay);
    return(ppmu->GetReturnVal());
    
}
				 
//const ev_multi_float &
//measure_serdes_current_ppmu( const EV_Pgid       &pin_def,
/*			     float          i_range,
			     int32               averages,
			     ev_RTLS_on_off      state,
			     ev_RTLS_meas_method method,
			     float          delay,
			     const ev_MinorId&   minor_id,
			     const char          *source_file,
			     unsigned32          line_num      )
{
    ProfilerTimer pt( "measure_current_ppmu driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesCurrentPpmu* ppmu =
	new EVe_SerdesCurrentPpmu(EVe_SerdesCurrentPpmu::MEASURE_PPMU,
				  pin_def,
				  _NV_,           // ev_multi_float& value
				  i_range,         
				  TR_NO_FLOAT,    // v_range
				  TR_NO_FLOAT,    // clamp_lo
				  TR_NO_FLOAT,    // clamp_hi
				  _NV_,           // ev_multi_float& lo_lim
				  _NV_,           // ev_multi_float& hi_lim
				  state,  
				  method,          
				  EX_NC,          // ev_RTLS_expected expect
				  delay,
				  averages,
				  "",
				  minor_id,
				  source_file,
				  line_num);
    
    ppmu->DoRPC(TRUE);
    return ppmu->GetMeasurement();
    

}
*/


#endif // !TPA
