//
// Copyright (C) LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_CurrentPs.hxx
// Created: Dec 16, 1994
// Description:
//
// History:
//    12-29-94  vas  Initial version
//     1-06-95  vas  RTLS parameter revisions
//     2-09-95  vas  Added MeasVal[] for datalog
//     5-22-95  JFA  Added Callback function declaration.
//     6-26-95  JWY  Added ParamCheck
//    11-06-95  vas  Revised for D100 multiple TPAs
//     4-08-97  RST  Added AutoProfiler.
//     9-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     7- 5-01  JFA  Added support to datalog message.
//     6-26-02  JFA  Added Ganged/serial switch.
//    08-11-04  glm  Added validate functions

#ifndef EVE_CURRENTPS_HXX
#define EVE_CURRENTPS_HXX

#include <etic/BaseEtic.hxx>

extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

class EVe_CurrentPs
  : public EVe_BaseEtic
{
  public:
    enum Action_E   // Indicates whether or not this instantiation of
    {               // EVe_CurrentPs is a measure or test operation.
    MEASURE,
    TEST,
    SET,
    //PS generic syntax
    CAD_MEASURE,
    CAD_SET
    };

    EVe_CurrentPs(Action_E action,
          const EV_Pgid& pin_def,
          const ev_multi_float& i_min,
          const ev_multi_float& i_max,
          float m_range,
          int average,
          float delay,
          boolean serial,
          ev_RTLS_expected expect,
          const char* log_msg,
          const ev_MinorId& minor_id,
          const char *file,
          unsigned32 line);

    EVe_CurrentPs(Action_E      action,
          const EV_Pgid&        pin_def,
          ev_multi_float&       force_ival,
          float                 force_irange,
          float                 m_range,        
          float                 clmp_vmax,
          float                 clmp_vmin,
          int                   average,
          float                 delay,
          const                 ev_MinorId& minor_id = ev_MinorId::NIL,
          const char                 *source_file = NULL,
          unsigned32            line_num = 0);


    const ev_multi_float& GetMeasurement() const;
    const ev_multi_float& GetForceValue() const;

    virtual ev_RTLS_types EticType() const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean AllSitesPassed() const;

  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_multi_float I_Min;
    ev_multi_float I_Max;
    //add the following vars for ps extm driver
    ///////////////////////////////////////////
    float ForceRange;
    float ClampVmax;
    float ClampVmin;
    //////////////////////////////////////////
    float M_Range;
    int Average;
    float Delay;
    boolean Serial;
    ev_RTLS_expected Expect;
    char LogMsg[128];
    ev_multi_float Measurement;
    ev_multi_float ForceValue;
    ev_multi_boolean Result;
    boolean ResultAttr[ev_LAST_PS+1];
    float MeasVal[ev_LAST_PS+1];
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode  
    boolean ForceValFlag;  // extended datalog flag :- if TRUE , then get the force value
    ev_RTLS_on_off State;
    volatile boolean TPADone;

#if !TPA
    virtual int i_ResultSize() const;
//    virtual void TriggerAfterHook() const;
    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid, ev_multi_float&) const;
    virtual void i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;
// NOTE: W. Brune 5/2005 -removed this feature
//#ifdef VX6
//    virtual boolean tc_driver_active() const { return TRUE; }
//#endif
#endif
    ETIC_DECLARATIONS(EVe_CurrentPs);
};


#if !TPA
const ev_multi_float&
measure_current_ps(const EV_Pgid& pin_def,
           float m_range,
           float delay,
           const ev_MinorId& minor_id = ev_MinorId::NIL,
           const char *source_file = __FILE__,
           unsigned32 line_num = __LINE__); 

const ev_multi_float&
measure_current_ps(const EV_Pgid& pin_def,
           float m_range,
           float averages,
           float delay,
           const ev_MinorId& minor_id = ev_MinorId::NIL,
           const char *source_file = __FILE__,
           unsigned32 line_num = __LINE__);
 
const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
        const ev_multi_float& i_min,
        const ev_multi_float& i_max,
        float delay,
        float m_range,
        ev_RTLS_expected expect,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);

const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
        const ev_multi_float& i_min,
        const ev_multi_float& i_max,
        float averages,
        float delay,
        float m_range,
        ev_RTLS_expected expect,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);

const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
        const ev_multi_float& i_min,
        const ev_multi_float& i_max,
        float averages,
        float delay,
        float m_range,
        ev_RTLS_expected expect,
        const char* log_msg,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);

const ev_multi_boolean&
test_current_ps(const EV_Pgid& pin_def,
        const ev_multi_float& i_min,
        const ev_multi_float& i_max,
        float m_range,
        int averages,
        float delay,
        boolean serial,
        ev_RTLS_expected expect,
        const char* log_msg,
        const ev_MinorId& minor_id = ev_MinorId::NIL,
        const char *source_file = __FILE__,
        unsigned32 line_num = __LINE__);

#endif
#endif
