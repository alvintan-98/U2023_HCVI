//
// Copyright (C) LTX 1994-2001
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_CurrentPsPattern.hxx
// Created: Dec 16, 1994
// Description:
//
// History:
//    12-27-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     2-09-95  vas  Added MeasVal[] for datalog
//     2-14-95  vas  Added ResultAttr[] for datalog
//     5-23-95  JFA  Added Callback function declaration.
//     6-26-95  JWY  Added ParamCheck
//    11-06-95  vas  Revised for D100 multiple TPAs
//     4-08-97  RST  Added AutoProfiler.
//     9-03-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     7- 5-01  JFA  Added support to datalog message.
//    08-11-04  glm  Added validate functions

#ifndef EVE_CURRENTPSPATTER_HXX
#define EVE_CURRENTPSPATTER_HXX

#include <etic/BaseEtic.hxx>

#if !defined(TPA)
#define EV_ETIC_MOD_NOT_LOADED 0x00000001
#endif

extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

class EVe_CurrentPsPattern
  : public EVe_BaseEtic
{
  public:
    enum Action_E
    {
    TEST,
    MEASURE,
    SETUP
    };
    EVe_CurrentPsPattern(Action_E action,
             const EV_Pgid& pin_def,
             const ev_multi_float& i_min,
             const ev_multi_float& i_max,
             int average,
             int num_meas_events,
             ev_RTLS_trigger_source trigger_source,
             boolean AsyncMeas,
             ev_RTLS_expected expected,
             const char* log_msg,
             const ev_MinorId& minor_id,
             const char *file,
             unsigned32 line);

    const ev_multi_float& GetMeasurement() const;
    virtual ev_RTLS_types EticType() const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean AllSitesPassed() const;

#if !TPA
    static void SetErrorFlags(unsigned32 flags);
    static boolean GetErrorFlags(unsigned32 flags);
#endif


  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_multi_float I_Min;
    ev_multi_float I_Max;
    int Average;
    ev_RTLS_expected Expected;
    char LogMsg[128];
    ev_multi_float Measurement;
    ev_multi_boolean Result;
    int NumMeasEvents;
    ev_RTLS_trigger_source TriggerSource;
    boolean AsyncMeas;
    float MeasVal[EV_MAX_HW_RESOURCES];
    boolean ResultAttr[EV_MAX_HW_RESOURCES];
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode  
#if !TPA
    static unsigned32 ErrorFlags;
#endif

    virtual void TriggerBeforeHook() const;
    virtual int i_ResultSize() const;
    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid, ev_multi_float&) const;
    virtual void i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;
    ETIC_DECLARATIONS(EVe_CurrentPsPattern);
};


#if !TPA

boolean
validate_measure_current_ps_pattern( const char *method_name,
                                     boolean runtime,
                                     evc_Pgid &pin_def,
                                     const char *averages_name,   const int averages,
                                     const char *AsyncMeas_name,  const boolean AsyncMeas,
                                     const ev_MinorId& minor_id = ev_MinorId::NIL,
                                     const char *source_file = __FILE__,
                                     unsigned32 line_num = __LINE__);

boolean
validate_setup_current_ps_pattern( const char *method_name,
                                   boolean runtime,
                                   evc_Pgid &pin_def,
                                   const char *trigger_source_name, const ev_RTLS_trigger_source trigger_source,
                                   const ev_MinorId& minor_id = ev_MinorId::NIL,
                                   const char *source_file = __FILE__,
                                   unsigned32 line_num = __LINE__);

#endif
#endif
