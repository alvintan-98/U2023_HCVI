//
// Copyright (C) LTX-Credence 2009
//               ALL RIGHTS RESERVED
//
// Author: Charles Ko
// Module: EVe_SerdesVoltagePpmu.cxx
//
// History:
//    12/08/09  cko  Initial version
//		removed all calls to ParamCheck - OC 8/19/2011

#include <etic/EVe_SerdesVoltagePpmu.hxx>

#ifndef TPA
#include <RunTimeData.hxx>
#endif
#include <math.h>


// includes for UTL mapping
//#include "enVisionToUnisonDictionary.h"
//using namespace enVisionToUnison;

const int num_hsio_tester_chans =  EV_NUM_HSIO_PINS;


ETIC_DEFINITIONS(EVe_SerdesVoltagePpmu);

#if !TPA

extern boolean IsHSIOPinType(const EV_Pgid& pin_def, const char *funcName );

EVe_SerdesVoltagePpmu::
EVe_SerdesVoltagePpmu(Action_E              action,
		      const EV_Pgid         &pin_def,
		      const ev_multi_float  &value,
		      float                 v_range,
		      float                 i_range,
		      float                 meas_range,
		      float                 clamp_lo,
		      float                 clamp_hi,
		      ev_multi_float        lo_lim,
		      ev_multi_float        hi_lim,
		      ev_RTLS_on_off        state,
		      ev_RTLS_expected      expected,
		      ev_RTLS_serdes_ppmu_mode ppmu_mode,
		      float                 delay,
		      int                   averages,
		      const char            * /* log_msg */,
		      const ev_MinorId&     minor_id,
		      const char            *source_file,
		      unsigned32            line_num      )
    : EVe_BaseEtic(TPA_EticId, LocalEticName, source_file, line_num, minor_id),
      Action(action),
      PinDef(pin_def),
      Value(value),
      V_Range(v_range),
      I_Range(i_range),
      Meas_Range(meas_range),
      Clamp_Lo(clamp_lo),
      Clamp_Hi(clamp_hi),
      Lo_Lim(lo_lim),
      Hi_Lim(hi_lim),
      State(state),
      Expect(expected),
      Ppmu_Mode(ppmu_mode),
      Delay(delay),
      Averages(averages),
      Result(TRUE),
      Measurement(0.0),
      Error(EVe_NO_ERROR),
      TPADone(FALSE)
{   

    for( int tIdx=0; tIdx < EV_NUM_HSIO_PINS; tIdx++ ) {
	MeasVal   [ tIdx ] = TR_NO_FLOAT;
	ResultAttr[ tIdx ] = FALSE;
    }

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_SerdesVoltagePpmu);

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

void EVe_SerdesVoltagePpmu::
Get(ev_multi_float& value,
    float& v_range,
    float& i_range,
    float& clamp_lo,
    float& clamp_hi,
    ev_RTLS_on_off& state,
    float& delay)
{
    int tpa_index = 0;

    v_range   = EticPtr[tpa_index]->V_Range;
    i_range   = EticPtr[tpa_index]->I_Range;
    clamp_lo  = EticPtr[tpa_index]->Clamp_Lo;
    clamp_hi  = EticPtr[tpa_index]->Clamp_Hi;
    state     = EticPtr[tpa_index]->State;
    delay     = EticPtr[tpa_index]->Delay;
    
    // merge multi-valued data
    ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()){
	value[site] = EticPtr[tpa_index]->Value[site];
    }
}


// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())


bool EVe_SerdesVoltagePpmu::
GetPpmuMeasMode(const EV_Pgid &pin_def, ev_RTLS_serdes_ppmu_mode &ppmu_mode, float &meas_rng ) const
{
   int tpa_index = 0;

    bool rval = true;
    if( !pin_def.IsPin() ) 
	rval = false;
    else {
	ppmu_mode  = EticPtr[tpa_index]->Ppmu_Mode;
        meas_rng   = EticPtr[tpa_index]->Meas_Range;
	rval       = true;
    }

    return rval;
}

boolean EVe_SerdesVoltagePpmu::
GetReturnVal() const
{
    tr_error_codes_t result = EVe_NO_ERROR;
    int tpa_index = 0;  
    result = EticPtr[tpa_index]->Error;
    if ( result == EVe_NO_ERROR ) 
	return TRUE;
    else 
	return FALSE;
}


const ev_multi_boolean& EVe_SerdesVoltagePpmu::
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

   
/* void serdes_voltage_ppmu(  const EV_Pgid        &pin_def,
			   const ev_multi_float &value,
			   float                v_range,
			   float                i_range,
			   float                clamp_lo,
			   float                clamp_hi,
			   ev_RTLS_on_off       state,
			   float                delay,
			   const ev_MinorId&    minor_id,
			   const char*          source_file,
			   unsigned32           line_num )
{
  ProfilerTimer pt( "serdes_voltage_pmu driver", __FILE__, __LINE__, 0 );


    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesVoltagePpmu* ppmu =
	new EVe_SerdesVoltagePpmu(EVe_SerdesVoltagePpmu::SET_PPMU,
				  pin_def,           // EV_Pgid
				  value,             // ev_multi_float
				  v_range,
				  i_range,
				  TR_NO_FLOAT,       // meas range
				  clamp_lo,
				  clamp_hi,
				  _NV_,              // lo_lim
				  _NV_,              // hi_lim
				  state,             // ev_RTLS_on_off
				  EX_NC,             // ev_RTLS_expected
				  EV_SERDES_NO_PPMU_MODE, // Ppmu_Mode
				  delay,
				  TR_NO_INT,         // average
				  "",
				  minor_id,
				  source_file,
				  line_num);
    ppmu->DoRPC(TRUE); 
}
*/

boolean get_serdes_voltage_ppmu(  const EV_Pgid  &pin_def,
				  ev_multi_float &value,
				  float          &v_range,
				  float          &i_range,
				  float          &clamp_lo,
				  float          &clamp_hi,
				  ev_RTLS_on_off &state,
				  float          &delay,
				  const ev_MinorId&  minor_id,
				  const char*        source_file,
				  unsigned32         line_num     )
{
    ProfilerTimer pt( "get_serdes_voltage_pmu driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesVoltagePpmu* ppmu =
	new EVe_SerdesVoltagePpmu(EVe_SerdesVoltagePpmu::GET_PPMU,
				  pin_def,
				  value,
				  v_range,
				  i_range,
				  TR_NO_FLOAT,
				  clamp_lo,
				  clamp_hi,
				  _NV_,
				  _NV_,
				  state,
				  EX_NC,
				  EV_SERDES_NO_PPMU_MODE,
				  delay,
				  TR_NO_INT,
				  "",
				  minor_id,
				  source_file,
				  line_num);
    ppmu->DoRPC(TRUE);
    ppmu->Get(value, v_range, i_range, clamp_lo, clamp_hi, state, delay);
    return(ppmu->GetReturnVal());
    
}

//const ev_multi_float &
/*measure_serdes_voltage_ppmu( const EV_Pgid    &pin_def,
			     float            v_range,
			     int32            averages, 
			     ev_RTLS_on_off   state,
			     float            delay,
			     const ev_MinorId &minor_id,
			     const char       *source_file,
			     unsigned32       line_num)
{
    ProfilerTimer pt( "measure_voltage_pmu driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesVoltagePpmu* ppmu = 
	new EVe_SerdesVoltagePpmu( EVe_SerdesVoltagePpmu::MEASURE_PPMU,
				   pin_def,
				   TR_NO_FLOAT,                    // value
				   v_range,
				   TR_NO_FLOAT,                    // irange
				   TR_NO_FLOAT,                    // meas_range
				   TR_NO_FLOAT,                    // clamp_lo
				   TR_NO_FLOAT,                    // clamp_hi
				   _NV_,                           // Lo_Lim
				   _NV_,                           // Hi_Lim
				   state,
				   EX_NC,                          // expected
				   EV_SERDES_NO_PPMU_MODE,         // Ppmu_Mode
				   delay,
				   averages,
				   "",                             // log_msg
				   minor_id,
				   source_file,
				   line_num);				  
    ppmu->DoRPC(TRUE);
    return ppmu->GetMeasurement();

}
*/


boolean
get_serdes_ppmu_status (      const EV_Pgid            &pin_def,
			      ev_RTLS_serdes_ppmu_mode &ppmu_mode,				
			      float                    &measure_rng,
			      const ev_MinorId&        minor_id,
			      const char               *source_file,
			      unsigned32               line_num      )
					    
{
    ProfilerTimer pt( "get_serdes_ppmu_status driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    ev_multi_float value;

    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesVoltagePpmu* ppmu =
	new EVe_SerdesVoltagePpmu(EVe_SerdesVoltagePpmu::GET_PPMU_MODE,
				  pin_def,
				  value,
				  TR_NO_FLOAT,                    // v_range,
				  TR_NO_FLOAT,                    //i_range,
				  TR_NO_FLOAT,
				  TR_NO_FLOAT,                    //clamp_lo,
				  TR_NO_FLOAT,                    //clamp_hi,
				  _NV_,
				  _NV_,
				  OO_NC,
				  EX_NC,			
				  EV_SERDES_NO_PPMU_MODE,         // Ppmu_Mode
				  TR_NO_FLOAT,                    // delay
				  TR_NO_INT,
				  "",
				  minor_id,
				  source_file,
				  line_num);
    ppmu->DoRPC(TRUE);        
    ppmu->GetPpmuMeasMode( pin_def, ppmu_mode, measure_rng );
    return(ppmu->GetReturnVal());

}
#endif // !TPA
