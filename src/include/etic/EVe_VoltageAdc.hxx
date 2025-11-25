//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_VoltageAdc.hxx
// Created: Dec 16, 1994
// Description:
//
// History:
//    12-28-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     2-09-95  vas  Revised pin dimension of MeasVal[]
//     5-23-95  JFA  Added Callback function declaration.
//     6-26-95  JWY  Added ParamCheck function
//    11-06-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//    09-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//    08-18-04  glm  Add validate functions

#ifndef EVE_VOLTAGEADC_HXX
#define EVE_VOLTAGEADC_HXX

#include <etic/BaseEtic.hxx>


extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

class EVe_VoltageAdc
  : public EVe_BaseEtic
{
  public:
    enum Action_E
    {
	TEST,
	MEASURE
    };
    EVe_VoltageAdc(Action_E action,
		   const EV_Pgid& pin_def,
		   const ev_multi_float& low_limit,
		   const ev_multi_float& hi_limit,
		   float v_range,
		   int averages,
		   float delay,
		   ev_RTLS_on_off unit_c,
		   ev_RTLS_expected expected,
		   const ev_MinorId& minor_id,
		   const char *file,
		   unsigned32 line);

    const ev_multi_float& GetMeasurement() const;
    virtual ev_RTLS_types EticType() const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const; //JWY 6-26-95
    virtual boolean AllSitesPassed() const;
  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_multi_float LoLimit;
    ev_multi_float HiLimit;
    float VRange;
    int Average;
    float Delay;
    ev_RTLS_on_off Unit_C;
    ev_RTLS_expected Expected;

    ev_multi_boolean Result;
    ev_multi_float Measurement;
    float MeasVal[EV_MAX_POSSIBLE_TESTER_PINS];
    boolean ResultAttr[EV_MAX_POSSIBLE_TESTER_PINS];
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode  

    virtual int i_ResultSize() const;
    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid, ev_multi_float&) const;
    virtual void i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;
    ETIC_DECLARATIONS(EVe_VoltageAdc);
};


#if !TPA

float measure_voltage_adc (
	evc_Pgid pin_number, 
	float v_range, 
	float delay, 
	ev_RTLS_on_off unit_c, 
	const char *source_file=NULL, 
	unsigned32 line_num=0, 
	boolean /* param_check */ = FALSE);
	
const ev_multi_float&
measure_voltage_adc(const EV_Pgid& pin_def,
		    float v_range,
		    int averages,
		    float delay,
		    ev_RTLS_on_off unit_c,
		    const ev_MinorId& minor_id = ev_MinorId::NIL,
		    const char *source_file = __FILE__,
		    unsigned32 line_num = __LINE__) ; // moved to EVe_VoltageAdc.cxx

const ev_multi_boolean&
test_voltage_adc(const EV_Pgid& pin_def,
		 const ev_multi_float& low_limit,
		 const ev_multi_float& high_limit,
		 float v_range,
		 int32 averages,
		 float delay,
		 ev_RTLS_on_off unit_c,
		 ev_RTLS_expected expect,
		 const ev_MinorId& minor_id = ev_MinorId::NIL,
		 const char *source_file = __FILE__,
		 unsigned32 line_num = __LINE__) ; //moved to EVe_VoltageAdc.cxx

// -- validate function prototypes --
boolean
validate_measure_voltage_adc( const char *method_name,
                              boolean runtime,
                              evc_Pgid &pin_def,
		              const char *v_range_name,     float v_range,
		              const char *averages_name,    int averages,
		              const char *delay_name,       float delay,
		              const char *state_name,       ev_RTLS_on_off state,
		              const ev_MinorId& minor_id = ev_MinorId::NIL,
		              const char *source_file = __FILE__,
		              unsigned32 line_num = __LINE__) ;

boolean
validate_test_voltage_adc( const char *method_name,
                           boolean runtime,
                           evc_Pgid &pin_def,
		           const char *v_min_name,         const ev_multi_float& v_min,
		           const char *v_max_name,         const ev_multi_float& v_max,
		           const char *v_range_name,       float v_range,
		           const char *averages_name,      int32 averages,
		           const char *delay_name,         float delay,
		           const char *state_name,         ev_RTLS_on_off state,
		           const char *expect_name,        ev_RTLS_expected expect,
		           const ev_MinorId& minor_id = ev_MinorId::NIL,
		           const char *source_file = __FILE__,
		           unsigned32 line_num = __LINE__) ; 
#endif

#endif


