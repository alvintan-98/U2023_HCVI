//
// Copyright (C) LTX 1994-2001
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_VoltagePmu.hxx
// Created: Dec 05, 1994
// Description:
//
// History:
//    12-28-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     1-17-95  vas  Added remaining PPMU stubs
//     1-26-95  vas  Corrected error in test_voltage_pmu Action_E
//     2-09-95  vas  Revised pin dimension of MeasVal[]
//     2-14-95  vas  Added ResultAttr[] for datalog
//     5-19-95  JFA  Added Callback function declaration.
//     5-30-95  vas  Added remaining PPMU functions
//     6-19-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    12-11-95  vas  Added overloaded test_voltage_pmu() for high current switching
//     4-19-96  vas  Added parameter check for high/low current clamp value relationship (SPR LTXtr05846)
//     9-23-96  vas  Corrected coding error in 'get_voltage_ppmu()' parameter check (SPR LTXtr07773)
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//     4-08-97  RST  Added AutoProfiler.
//     9-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     6-28-99  vas  PMU/PPMU relay sequencing support for Test Methods (SPR LTXun02409).
//     8-03-99  vas  Added overloaded measure_voltage_ppmu() (SPR LTXun02409).
//     7- 5-01  JFA  Added support to datalog message.
//     7-30-03  ss   Revised ResultAttr and MeasVal array size to accomodate SSync Pins also
//    06-08-04  glm  Add validate functions

#ifndef EVE_VOLTAGEPMU_HXX
#define EVE_VOLTAGEPMU_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <evc_ArrayId.hxx>
#include <Profiler/Region_Timer.hxx>

extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

class EVe_VoltagePmu : public EVe_BaseEtic {
  public:
    enum Action_E {
        GET,
        SET,
        MEASURE,
        MEASURE_MULTI,
        TEST,
        GET_PPMU,
        SET_PPMU,
        SET_PPMU_ARRAY,
        MEASURE_PPMU,
        MEASURE_MULTI_PPMU,
        TEST_PPMU,
        TEST_PPMU_ARRAY,
	CAD_SET
    };
    EVe_VoltagePmu(Action_E action,
           EV_Pgid pin_def,
           const ev_multi_float& value,
           float v_range,
           float i_range,
           float clamp_lo,
           float clamp_hi,
           const ev_multi_float& lo_lim,
           const ev_multi_float& hi_lim,
           ev_RTLS_on_off state,
           ev_RTLS_expected expected,
           float delay,
           int averages,
           ev_ArrayId *pin_defarray,
           ev_ArrayId *valuearray,
           ev_ArrayId *lo_limarray,
           ev_ArrayId *hi_limarray,
           const char* log_msg,
           const ev_MinorId& minor_id,
           const char *source_file,
           unsigned32 line_num);

    void Get(ev_multi_float& value,
         float& v_range,
         float& i_range,
         float& clamp_lo,
         float& clamp_hi,
         ev_RTLS_on_off& state,
         float& delay);

    const ev_multi_float& GetMeasurement() const;
    boolean GetReturnVal() const;
    boolean ClampParamCheck() const;
    virtual ev_RTLS_types EticType() const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;
    virtual boolean AllSitesPassed() const;
  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_multi_float Value;
    float V_Range;
    float I_Range;
    float Clamp_Lo;
    float Clamp_Hi;
    ev_multi_float Lo_Lim;
    ev_multi_float Hi_Lim;
    ev_RTLS_on_off State;
    ev_RTLS_expected Expect;
    float Delay;
    int Averages;
    char LogMsg[128];
    ev_multi_boolean Result;
    ev_multi_float Measurement;
    float MeasVal[EV_MAX_POSSIBLE_TESTER_PINS]; // to include SSync Clk pins
    boolean ResultAttr[EV_MAX_POSSIBLE_TESTER_PINS];// to include SSync Clk pins
    tr_error_codes_t Error;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode  
    volatile EVe_TMSCommBlock Data;   // Used to send Array Data to TPA
    ev_ArrayId *PinDefArray;
    ev_ArrayId *ValueArray;
    ev_ArrayId *Lo_LimArray;
    ev_ArrayId *Hi_LimArray;
    boolean DlogOFF; // datalog flag : TRUE if datalog is OFF
    ev_multi_float DlogVal;// to read the force value from TPA for using in datalog
    volatile boolean TPADone;
    bool DisableVoltageClampFixes;

    virtual void TriggerAfterHook() const;
    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid pgid, ev_multi_float& result) const;
     virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultAttr(EV_Pgid pgid, ev_multi_boolean& m_boolean) const;
    ETIC_DECLARATIONS(EVe_VoltagePmu);
};

#if !TPA
boolean
get_voltage_pmu(EV_Pgid   pin_def,
        ev_multi_float&   value,
        float&            v_range,
        float&            i_range,
        float&            i_clamp_lo,
        float&            i_clamp_hi,
        ev_RTLS_on_off&   state,
        float&            delay,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char*             source_file = __FILE__,
        unsigned32        line_num = __LINE__);

void
voltage_pmu(const EV_Pgid&    pin_def,
        const ev_multi_float& value,
        float                 v_range,
        float                 i_range,
        float                 i_clamp_lo,
        float                 i_clamp_hi,
        ev_RTLS_on_off        state,
        float                 delay,
        const ev_MinorId&     minor_id = ev_MinorId::NIL,
        const char*                 source_file = __FILE__,
        unsigned32            line_num = __LINE__);

void 
voltage_pmu(int32 pin_def, 
        float value=TR_NO_FLOAT, 
        float v_range=TR_NO_FLOAT, 
        float i_range=TR_NO_FLOAT, 
        float i_limit_lo=TR_NO_FLOAT,
        float i_limit_hi=TR_NO_FLOAT, 
        ev_RTLS_on_off state=OO_NC, 
        float delay=TR_NO_FLOAT, 
        const char *source_file=NULL, 
        unsigned32 line_num=0,
        boolean param_check=FALSE);

const ev_multi_float&
measure_voltage_pmu(const EV_Pgid& pin_def,
            float v_range,
            int averages,
            float delay,
            const ev_MinorId& minor_id = ev_MinorId::NIL,
            const char *source_file = __FILE__,
            unsigned32 line_num = 0);


void
voltage_ppmu(const EV_Pgid& pin_def,
        const ev_multi_float& value,
        float i_range,
        ev_RTLS_on_off state,
        float delay,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);

const ev_multi_float&
measure_voltage_ppmu(const EV_Pgid& pin_def,
            float v_range,
            int averages,
            float delay,
            const ev_MinorId& minor_id = ev_MinorId::NIL,
            const char *source_file = __FILE__,
            unsigned32 line_num = 0);


const ev_multi_boolean&
test_voltage_ppmu(const EV_Pgid& pin_def,
         const ev_multi_float&   v_min,
         const ev_multi_float&   v_max,
         float                   v_range,
         int                     averages,
         float                   delay,
         ev_RTLS_on_off          state,
         ev_RTLS_expected        expect,
         ev_multi_float*         meas_array,
         const ev_MinorId&       minor_id = ev_MinorId::NIL,
         const char*                   source_file = __FILE__,
         unsigned32              line_num = __LINE__);

// -- validate function prototypes --
boolean
validate_voltage_pmu( const char *method_name,
                      boolean runtime,
                      int32 pin_def, 
                      const char *value_name="",      float value=TR_NO_FLOAT, 
                      const char *v_range_name="",    float v_range=TR_NO_FLOAT, 
                      const char *i_range_name="",    float i_range=TR_NO_FLOAT, 
                      const char *i_limit_name="",    float i_limit=TR_NO_FLOAT, 
                      const char *i_limit_lo_name="", float i_limit_lo=TR_NO_FLOAT,
                      const char *i_limit_hi_name="", float i_limit_hi=TR_NO_FLOAT,
                      const char *state_name="",      ev_RTLS_on_off state=OO_NC, 
                      const char *delay_name="",      float delay=TR_NO_FLOAT, 
                      const char *source_file=NULL, 
                      unsigned32 line_num=0, 
                      boolean param_check=FALSE);
boolean
validate_measure_voltage_ppmu( const char *method_name,
                               boolean runtime,
                               const evc_Pgid& pin_def,
                               const char *v_range_name,  float v_range,
                               const char *averages_name, int averages,
                               const char *delay_name,    float delay,
                               const char *state_name,    ev_RTLS_on_off state,
                               const ev_MinorId& minor_id = ev_MinorId::NIL,
                               const char *source_file = __FILE__,
                               unsigned32 line_num = 0);

boolean
validate_test_voltage_ppmu_array( const char *method_name,
                                  boolean runtime,
                                  evc_ArrayId& pin_def,
                                  const char *v_min_name,    ev_multi_evc_ArrayId& v_min,
                                  const char *v_max_name,    ev_multi_evc_ArrayId& v_max,
                                  const char *v_range_name,  float v_range,
                                  const char *averages_name, int averages,
                                  const char *delay_name,    float delay,
                                  const char *state_name,    ev_RTLS_on_off state,
                                  const char *expect_name,   ev_RTLS_expected expect,
                                  const char *log_msg_name,  const char* log_msg,
                                  const ev_MinorId& minor_id = ev_MinorId::NIL,
                                  const char *source_file = __FILE__,
                                  unsigned32 line_num = __LINE__);

boolean
validate_test_voltage_ppmu( const char *method_name,
                            boolean runtime,
                            const evc_Pgid& pin_def,
                            const char *v_min_name,    const ev_multi_float& v_min,
                            const char *v_max_name,    const ev_multi_float& v_max,
                            const char *v_range_name,  float v_range,
                            const char *averages_name, int averages,
                            const char *delay_name,    float delay,
                            const char *state_name,    ev_RTLS_on_off state,
                            const char *expect_name,   ev_RTLS_expected expect,
                            const char *log_msg_name,  const char* log_msg,
                            const ev_MinorId& minor_id = ev_MinorId::NIL,
                            const char *source_file = __FILE__,
                            unsigned32 line_num = __LINE__);


#endif  // !TPA
#endif
