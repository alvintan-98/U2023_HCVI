//
// Copyright (C) LTX 1994-2001
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_CurrentPmu.hxx
// Created: Dec 05, 1994
// Description:
//
// History:
//     1-06-95  vas  Revised RTLS parameters and etic to match
//     1-17-95  vas  Corrected Action_E coding error
//                   Added remaining PPMU stubs
//     2-09-95  vas  Added MeasVal[] for datalog
//     5-12-95  JFA  Added Callback function declaration.
//     5-18-95  vas  Added remaining PPMU functions
//     6-14-95  JWY  Added ParamCheck function, make it non-const func.
//    10-20-95  vas  Revised for D100 multiple TPAs
//    12-14-95  vas  Added member GangedMeas for ganged pin group measurements
//     4-19-96  vas  Added parameter check for high/low voltage clamp value relationship (SPR LTXtr05846)
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//     4-08-97  RST  Added AutoProfiler.
//     9-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     7- 5-01  JFA  Added support to datalog message.
//     7-30-03  ss   Revised ResultAttr and MeasVal array size to accomodate SSync Pins also


#ifndef EVE_CURRENTPMU_HXX
#define EVE_CURRENTPMU_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Profiler/Region_Timer.hxx>

extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

class EVe_CurrentPmu
  : public EVe_BaseEtic
{
  public:
    enum Action_E
    {
    GET,
    SET,
    MEASURE,
    TEST,
    GET_PPMU,
    SET_PPMU,
    SET_PPMU_ARRAY,
    MEASURE_PPMU,
    TEST_PPMU,
    TEST_PPMU_ARRAY,
    CAD_SET
    };

    EVe_CurrentPmu(Action_E action,
           const EV_Pgid& pin_def,
           const ev_multi_float& value,
           float i_range,
           float v_range,
           float clamp_lo,
           float clamp_hi,
           const ev_multi_float& lo_lim,
           const ev_multi_float& hi_lim,
           ev_RTLS_on_off state,
           ev_RTLS_meas_method method,
           ev_RTLS_expected expect,
           float delay,
           int averages,
           ev_ArrayId *pin_defarray,
           ev_ArrayId *valuearray,
           ev_ArrayId *lo_limarray,
           ev_ArrayId *hi_limarray,
           const char* log_msg,
           const ev_MinorId& minor_id,
           const char *source,
           unsigned32 line);

    void Get(ev_multi_float& value,
         float& i_range,
         float& v_range,
         float& clamp_lo,
         float& clamp_hi,
         ev_RTLS_on_off& state,
         float& delay);

    const ev_multi_float& GetMeasurement() const;
    boolean GetReturnVal() const;
    boolean ClampParamCheck() const;

    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual ev_RTLS_types EticType() const;
    virtual void FormatBreakBefore(char *, int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;
    virtual boolean AllSitesPassed() const;
    
  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_multi_float Value;
    float I_Range;
    float V_Range;
    float Clamp_Lo;
    float Clamp_Hi;
    ev_multi_float Lo_Lim;
    ev_multi_float Hi_Lim;
    ev_RTLS_on_off State;
    ev_RTLS_meas_method MeasMethod;
    ev_RTLS_expected Expect;
    char LogMsg[128];
    float Delay;
    int Average;

    ev_multi_float Measurement;
    ev_multi_boolean Result;
    boolean ResultAttr[EV_MAX_POSSIBLE_TESTER_PINS];
    float MeasVal[EV_MAX_POSSIBLE_TESTER_PINS];
    tr_error_codes_t Error;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    boolean GangedMeas;       // TRUE for ganged pin group measurements
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode  
    volatile EVe_TMSCommBlock Data;   // Used to send Array Data to TPA
    ev_ArrayId *PinDefArray;
    ev_ArrayId *ValueArray;
    ev_ArrayId *Lo_LimArray;
    ev_ArrayId *Hi_LimArray;
    boolean DlogOFF;  // datalog flag :- TURE if datalog is off
    ev_multi_float DlogVal;  // To read the force value from TPA  for using in datalog
    volatile boolean TPADone;
    bool DisableVoltageClampFixes;

#if !TPA
    virtual void TriggerAfterHook() const;
    virtual int i_ResultSize() const;
    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid, ev_multi_float&) const;
    virtual void i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;
#endif
    ETIC_DECLARATIONS(EVe_CurrentPmu);
};

#if !TPA
boolean
get_current_pmu(const EV_Pgid& pin_def,
        ev_multi_float& value,
        float& i_range,
        float& v_range,
        float& v_lim_lo,
        float& v_lim_hi,
        ev_RTLS_on_off& state,
        float& delay,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);

void
current_pmu(const EV_Pgid& pin_def,
        const ev_multi_float& value,
        float i_range,
        float v_range,
        float v_limit_lo,
        float v_limit_hi,
        ev_RTLS_on_off state,
        float delay,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);


void
current_pmu(int32 pin_def, 
            float value=TR_NO_FLOAT, 
            float i_range=TR_NO_FLOAT, 
            float v_range=TR_NO_FLOAT, 
            float clamp_lo=TR_NO_FLOAT, 
            float clamp_hi=TR_NO_FLOAT, 
            ev_RTLS_on_off state=OO_NC, 
            float delay=TR_NO_FLOAT, 
            const char *source_file=NULL,
            unsigned32 line_num=0, 
            boolean param_check=FALSE);

const ev_multi_float&
measure_current_pmu(const EV_Pgid& pin_def,
            float i_range,
            int averages,
            float delay,
            const ev_MinorId& minor_id = ev_MinorId::NIL,
            const char *source_file = __FILE__,
            unsigned32 line_num = 0);


void
current_ppmu(const EV_Pgid& pin_def,
        const ev_multi_float& value,
        float i_range,
        float v_limit_lo,
        float v_limit_hi,
        ev_RTLS_on_off state,
        float delay,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);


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
          const ev_MinorId& minor_id = ev_MinorId::NIL,
          const char *source_file = __FILE__,
          unsigned32 line_num = __LINE__);

boolean
validate_current_pmu( const char *method_name,
                      boolean runtime,
                      int32 pin_def,
                      const char *value_name="",    float value=TR_NO_FLOAT,
                      const char *i_range_name="",  float i_range=TR_NO_FLOAT,
                      const char *v_range_name="",  float v_range=TR_NO_FLOAT,
                      const char *v_lim_lo_name="", float v_lim_lo=TR_NO_FLOAT,
                      const char *v_lim_hi_name="", float v_lim_hi=TR_NO_FLOAT,
                      const char *state_name="",    ev_RTLS_on_off state=OO_NC,
                      const char *delay_name="",    float delay=TR_NO_FLOAT,
                      const char *source_file=NULL,
                      unsigned32 line_num=0, 
                      boolean param_check=FALSE);
#endif

#endif
