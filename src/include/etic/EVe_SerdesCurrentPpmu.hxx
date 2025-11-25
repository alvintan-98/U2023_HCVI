//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Ted Johns
// Module: EVe_SerdesCurrentPpmu.hxx
//
// History:
//    10/05/09  MED  Initial version

#ifndef EVE_SERDESCURRENTPPMU_HXX
#define EVE_SERDESCURRENTPPMU_HXX

#include <etic/BaseEtic.hxx>


extern tr_float_t EVt_simulated_user_result;

class EVe_SerdesCurrentPpmu
  : public EVe_BaseEtic
{
  public:
    enum Action_E {	
	GET_PPMU,
	SET_PPMU,
	MEASURE_PPMU,
	TEST_PPMU
    };
    
    EVe_SerdesCurrentPpmu(Action_E              action,
			  const EV_Pgid        &pin_def,
			  const ev_multi_float &value,
			  float                 i_range,
			  float                 v_range,
			  float                 clamp_lo,
			  float                 clamp_hi,
			  const ev_multi_float &lo_lim,
			  const ev_multi_float &hi_lim,
			  ev_RTLS_on_off        state,
			  ev_RTLS_meas_method   method,
			  ev_RTLS_expected      expect,
			  float                 delay,
			  int                   averages,
			  const char           *log_msg,
			  const ev_MinorId     &minor_id,
			  const char           *source,
			  unsigned32            line);
    
    void Get(ev_multi_float  &value,
	              float  &i_range,
	              float  &v_range,
	              float  &clamp_lo,
	              float  &clamp_hi,
	     ev_RTLS_on_off  &state,
	              float  &delay    );


    boolean GetReturnVal() const;

#if TPA
    void Measure_current_ppmu();
    void Test_current_ppmu();
#endif
    virtual boolean ParamCheck() const;
    virtual const ev_multi_boolean& i_GetResult() const;

private:
    Action_E            Action;
    EV_Pgid             PinDef;
    ev_multi_float      Value;
    float               I_Range;
    float               V_Range;
    float               Clamp_Lo;
    float               Clamp_Hi;
    ev_multi_float      Lo_Lim;
    ev_multi_float      Hi_Lim;
    ev_RTLS_on_off      State;
    ev_RTLS_meas_method MeasMethod;
    ev_RTLS_expected    Expect;
    float               Delay;
    int                 Average;    
    ev_multi_float      Measurement;
    ev_multi_boolean    Result;
    boolean             ResultAttr[EV_NUM_HSIO_PINS]; 
    float               MeasVal   [EV_NUM_HSIO_PINS];      
    tr_error_codes_t    Error;
    ev_tpa_num          TpaIds;                     // all TPAs for pgid
    ev_multi_int32      TPAsPerSite;                // all TPAs for pgid by site
    float               EVe_simulated_user_result;  // for TPA server to return in simulation mode
    boolean             GangedMeas;
    volatile boolean    TPADone;

    ETIC_DECLARATIONS(EVe_SerdesCurrentPpmu);
};


#if !TPA
/* void serdes_current_ppmu(		const EV_Pgid        &pin_def,
					const ev_multi_float &value,
					float            i_range,
					float            v_range,
					float            v_lim_lo,
					float            v_lim_hi,
					ev_RTLS_on_off        state,
					float            delay,
					const ev_MinorId     &minor_id = ev_MinorId::NIL,
					const char           *source_file = __FILE__,
					unsigned32           line_num = __LINE__
					);
*/
boolean get_serdes_current_ppmu(	const EV_Pgid    &pin_def,
					ev_multi_float   &value,
					float            &i_range,
					float            &v_range,
					float            &v_lim_lo,
					float            &v_lim_hi,
					ev_RTLS_on_off   &state,
					float       &delay,
					const ev_MinorId &minor_id = ev_MinorId::NIL,
					const char       *source_file = __FILE__,
					unsigned32       line_num = __LINE__
					);

//const ev_multi_float &
//measure_serdes_current_ppmu(		const EV_Pgid       &pin_def,
/*					float                i_range,
					int32                 averages,
					ev_RTLS_on_off        state,
					ev_RTLS_meas_method   method,
					float            delay,
					const ev_MinorId&     minor_id = ev_MinorId::NIL,
					const char           *source_file = __FILE__,
					unsigned32            line_num = __LINE__
					);
*/

#endif // !TPA

#endif		// #ifndef EVE_SERDESCURRENTPPMU_HXX
