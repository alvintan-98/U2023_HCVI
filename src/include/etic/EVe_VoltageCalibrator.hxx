//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer
// Module: EVe_VoltageCalibrator.hxx
// Created: April 26, 1995
// Description:
//
// History:
//    04-26-95  vas  Initial version
//     5-24-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//    01-08-96  vas  Added "integration time" parameter
//    04-08-97  RST  Added AutoProfiler.
//    08-18-04  glm  Add validate functions

#ifndef EVE_VOLTAGECALIBRATOR_HXX
#define EVE_VOLTAGECALIBRATOR_HXX

#include <etic/EVe_WriteFloat.hxx>


#if !TPA

#define FLUKE_8505_ADDRESS 4
#define HP_ADDRESS 22
#endif


#if !defined(TPA)
#define EV_ETIC_MOD_NOT_LOADED 0x00000001
#endif

class EVe_VoltageCalibrator
  : public EVe_BaseEtic
{
  public:
    enum Action_E
    {
	TEST,
	MEASURE
    };
    EVe_VoltageCalibrator(Action_E action,
		   const EV_Pgid& pin_def,
		   const ev_multi_float& low_limit,
		   const ev_multi_float& hi_limit,
		   float v_range,
		   int averages,
		   float delay,
		   float integration_time,
		   ev_RTLS_on_off unit_c,
		   ev_RTLS_expected expected,
		   const ev_MinorId& minor_id,
		   const char *file,
		   unsigned32 line);

    const float GetMeasurement() const;
    virtual ev_RTLS_types EticType() const;
    virtual void DataLog(FILE* file = stderr, int mode = 0) const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;
#if !TPA
#endif
  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_multi_float LoLimit;
    ev_multi_float HiLimit;
    float VRange;
    int Average;
    float Delay;
    float IntTime;
    ev_RTLS_on_off Unit_C;
    ev_RTLS_expected Expected;

    ev_multi_boolean Result;
    float Measurement;
    float MeasVal[EV_MAX_HW_RESOURCES];
    boolean ResultAttr[EV_MAX_HW_RESOURCES];
    virtual int i_ResultSize() const;
    virtual float i_ResultFloat(EV_Pgid, ev_SiteNumber) const;
    virtual boolean i_ResultAttr(EV_Pgid, ev_SiteNumber) const;
    virtual void i_ResultFloat(EV_Pgid, ev_multi_float&) const;
    virtual void i_ResultAttr(EV_Pgid, ev_multi_boolean&) const;
#if !TPA
    static unsigned32 ErrorFlags;
#endif
    ETIC_DECLARATIONS(EVe_VoltageCalibrator);
};


#if !TPA

boolean
validate_measure_voltage_calibrator( const char *method_name,
                                     boolean runtime,
                                     evc_Pgid &pin_def,
		                     const char *v_range_name,          float v_range,
		                     const char *delay_name,            float delay,
		                     const char *integration_time_name, float integration_time,
		                     const char *state_name,            ev_RTLS_on_off state,
		                     const ev_MinorId& minor_id = ev_MinorId::NIL,
		                     const char *source_file = __FILE__,
                                     unsigned32 line_num = __LINE__) ; 

#endif//#if !TPA

#endif
