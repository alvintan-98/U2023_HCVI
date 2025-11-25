//
// Copyright (C) Trillium A Division of LTX 2009
//               ALL RIGHTS RESERVED
//
// Author: Ted Johns
// Module: EVe_SerdesVoltagePpmu.hxx
//
// History:
//    10/05/09  MED  Initial version

#ifndef EVE_SERDESVOLTAGEPMU_HXX
#define EVE_SERDESVOLTAGEPMU_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Validate.hxx>

#include <etic/unetics.h>

extern tr_float_t EVt_simulated_user_result;

class EVe_SerdesVoltagePpmu : public EVe_BaseEtic {
  public:
    enum Action_E {
        GET_PPMU,
        SET_PPMU,
        MEASURE_PPMU,  
        TEST_PPMU,
	GET_PPMU_MODE
    };


    EVe_SerdesVoltagePpmu(Action_E             action,
			  const EV_Pgid        &pin_def,
			  const ev_multi_float &value,
			  float                v_range,
			  float                i_range,
			  float                meas_range,
			  float                clamp_lo,
			  float                clamp_hi,
			  ev_multi_float       lo_lim,
			  ev_multi_float       hi_lim,
			  ev_RTLS_on_off       state,
			  ev_RTLS_expected     expected,
			  ev_RTLS_serdes_ppmu_mode ppmu_mode,
			  float                delay,
			  int                  averages,
			  const char           *log_msg,
			  const ev_MinorId&    minor_id,
			  const char           *source_file,
			  unsigned32           line_num);
    
    void Get( ev_multi_float &value,
	      float          &v_range,
	      float          &i_range,
	      float          &clamp_lo,
	      float          &clamp_hi,
	      ev_RTLS_on_off &state,
	      float          &delay    );
    bool  GetPpmuMeasMode    (const EV_Pgid &pin, ev_RTLS_serdes_ppmu_mode &ppmu_mode, float &meas_rng ) const;

    boolean GetReturnVal() const;
#if TPA
    void Measure_voltage_ppmu();
    void Test_voltage_ppmu();
#endif

    virtual boolean ParamCheck() const;
    virtual const ev_multi_boolean& i_GetResult() const;
private:
    Action_E          Action;
    EV_Pgid           PinDef;
    ev_multi_float    Value;
    float             V_Range;
    float             I_Range;
    float             Meas_Range;
    float             Clamp_Lo;
    float             Clamp_Hi;
    ev_multi_float    Lo_Lim;
    ev_multi_float    Hi_Lim;
    ev_RTLS_on_off    State;
    ev_RTLS_expected  Expect;
    ev_RTLS_serdes_ppmu_mode Ppmu_Mode;
    float             Delay;
    int               Averages;
    ev_multi_boolean  Result;
    ev_multi_float    Measurement;
    float             MeasVal    [EV_NUM_HSIO_PINS]; 
    boolean           ResultAttr [EV_NUM_HSIO_PINS];
    tr_error_codes_t  Error;
    ev_tpa_num        TpaIds;                       // all TPAs for pgid
    ev_multi_int32    TPAsPerSite;                // all TPAs for pgid by site
    float             EVe_simulated_user_result;    // for TPA server to return in simulation mode  
    volatile boolean  TPADone;
 
    ETIC_DECLARATIONS(EVe_SerdesVoltagePpmu);
};


#if !TPA
/* void serdes_voltage_ppmu(		const EV_Pgid &pin_def,
					const ev_multi_float &value,
					float v_range,
					float i_range,
					float clamp_lo,
					float clamp_hi,
					ev_RTLS_on_off state,
					float delay,
					const ev_MinorId&  minor_id = ev_MinorId::NIL,
					const char*        source_file = __FILE__,
					unsigned32         line_num = __LINE__   );
*/
boolean get_serdes_voltage_ppmu(        const EV_Pgid &pin_def,
				        ev_multi_float &value,
					float &v_range,
					float &i_range,
					float &clamp_lo,
					float &clamp_hi,
					ev_RTLS_on_off &state,
					float &delay,
					const ev_MinorId&  minor_id = ev_MinorId::NIL,
					const char*        source_file =  __FILE__,
					unsigned32         line_num = __LINE__ );

//const ev_multi_float &
/*measure_serdes_voltage_ppmu(		const EV_Pgid &pin_def,
					float v_range,
					int32 averages,
					ev_RTLS_on_off state,
					float delay,
					const ev_MinorId&  minor_id = ev_MinorId::NIL,
					const char*        source_file = __FILE__,
					unsigned32         line_num = __LINE__ );
*/

boolean
get_serdes_ppmu_status (                const EV_Pgid &pin_def,
					ev_RTLS_serdes_ppmu_mode &ppmu_mode,
					float         &measure_rng,
					const ev_MinorId &minor_id = ev_MinorId::NIL,
					const char *source_file = NULL,
					unsigned32  line_num = 0  );
					

#endif               // !TPA  
#endif               // #ifndef EVE_SERDESVOLTAGEPMU_HXX
