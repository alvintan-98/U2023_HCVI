//
// Copyright (C) LTX Corporation 1999  ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer 
// Module: EVe_TdrMeas.hxx
// Created: June 14, 1999
// Description:
//
// History:
//    06-15-99  vas  Initial version (SPR LTXtr03775)
//

#ifndef EVE_TDRMEAS_HXX
#define EVE_TDRMEAS_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>

#include <Profiler/Region_Timer.hxx>

extern tr_float_t EVt_simulated_user_result;  // TestMethod user's simulated result

class EVe_TdrMeas : public EVe_BaseEtic
{
  public:

    EVe_TdrMeas(const EV_Pgid& pin_def,
	      float v_drive_min,
	      float v_drive_max,
	      const ev_MinorId& minor_id,
	      char *file,
	      unsigned32 line);

    float GetMeasurement(int channel) const;

    virtual ev_RTLS_types EticType() const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;

  private:
    EV_Pgid PinDef;
    float VDriveMin;  // mimumn drive voltage level
    float VDriveMax;  // maximum drive voltage level
    ev_multi_boolean Result;
    float MeasVal[MAX_TESTER_PINS_ARRAYSIZE];
    float EVe_simulated_user_result;  // for TPA server to return in simulation mode

    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site

    ETIC_DECLARATIONS(EVe_TdrMeas);
};


#if defined(ENVISION_TC)

const ev_multi_boolean&
tdr_measure(const EV_Pgid& pin_def,
	    float v_drive_min,
	    float v_drive_max,
	    float* measurement,
	    const ev_MinorId& minor_id = ev_MinorId::NIL,
	    const char *source_file = __FILE__,
	    unsigned32 line_num = __LINE__);

#endif//#if defined(ENVISION_TC)

#endif
