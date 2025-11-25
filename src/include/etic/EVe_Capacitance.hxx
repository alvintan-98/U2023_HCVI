//
// Copyright (C) LTX Corporation 1998-2001  ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer 
// Module: EVe_Capacitance.hxx
// Created: January 16, 1998
// Description:
//
// History:
//    4-21-98  VAS  Initial version (SPR LTXtr05919)
//    9-03-98  VAS  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//    4-05-99  VAS  Updated to use pin group instead of a single pin (SPR LTXun2291)
//    9-08-00  VAS  Corrected levels save and restore code (SPR LTXun10474)
//    9-13-00  VAS  Removed inlines for compiler limitation(SPR LTXun10474)
//    7- 5-01  JFA  Added support to datalog message.
//   12-16-02  vas  Digital pin expansion above 1024. (SPR LTXun23525)

#ifndef EVE_CAPACITANCE_HXX
#define EVE_CAPACITANCE_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Levels.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Profiler/Region_Timer.hxx>
#include "evxa/EVX_Types.hxx"

#if defined(TPA)
class ev_CapacitanceCal {
  private:
    float CapCalValue[MAX_TESTER_PINS_ARRAYSIZE];
  public:
    ev_CapacitanceCal();
    ~ev_CapacitanceCal();

    void SetCalValue(int channel, float value);
    float GetCalValue(int channel);
};
#include <tpa_context.h>
#else
extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result
#endif

class EVe_Capacitance : public EVe_BaseEtic
{
  public:
    enum Action_E   // Indicates whether or not this instantiation of
    {               // EVe_Capacitance is a measure, test or calibration operation.
    MEASURE,
    TEST,
    CALIBRATE
    };

    EVe_Capacitance(Action_E action,
            const EV_Pgid& pin_def,
            float period,
            float i_pull_up,
            float v_pull_up,
            float v_drive,
            float min_tcl,
            float max_tch,
            const ev_multi_float& lo_lim,
            const ev_multi_float& hi_lim, 
            ev_RTLS_expected expect,
            const char* log_msg,
            const ev_MinorId& minor_id,
            const char* file,
            unsigned32 line);

    const ev_multi_float& GetMeasurement() const;

#if defined(TPA)
    void MeasureCapacitance(); // capacitance measure driver
#endif

    virtual ev_RTLS_types EticType() const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void UpdateTestSummary() const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;
    virtual boolean AllSitesPassed() const;

    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid pgid, ev_multi_float& m_float) const;

    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultAttr(EV_Pgid pgid, ev_multi_boolean& m_boolean) const;

  private:
    Action_E Action;
    EV_Pgid PinDef;
    float Period;
    float IPullUp;
    float VPullUp;
    float VDrive;
    float MinTcl;
    float MaxTch;

    ev_multi_float LoLimit;
    ev_multi_float HiLimit;
    ev_RTLS_expected Expect;
    char LogMsg[128];

    ev_multi_float Measurement;
    ev_multi_boolean Result;
    float MeasVal[MAX_TESTER_PINS_ARRAYSIZE];
    boolean ResultAttr[MAX_TESTER_PINS_ARRAYSIZE];
    boolean CalStatus;
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode

    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site

    ETIC_DECLARATIONS(EVe_Capacitance);
};


#if defined(ENVISION_TC)


#endif

#endif



