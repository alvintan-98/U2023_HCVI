//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_VoltagePs.hxx
// Created: Dec 15, 1994
// Description:
//
// History:
//    12-30-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     1-20-95  vas  Corrected "state" parameter in voltage_ps()
//     1-23-95  vas  Added code for GetReturnVal()
//     2-03-95  vas  Corrected parameter type "state" in Get()
//     5-22-95  JFA  Added Callback function declaration.
//     6-26-95  JWY  Added ParamCheck
//    10-19-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//    08-11-04  glm  Added validate functions

#ifndef EVE_VOLTAGE_PS_HXX
#define EVE_VOLTAGE_PS_HXX

#include <etic/BaseEtic.hxx>


class EVe_VoltagePs
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation of the
			// voltage_ps is a get or set operation.
    {
	GET,
	SET,
        //PS generic syntax actions
        CAD_SET,
        CAD_MEASURE,
        CONNECT_REMOTE,
        CONNECT_LOCAL,
        DISCONNECT,
        GATE_ON,
        GATE_OFF
    };


    EVe_VoltagePs(Action_E action,
		  const EV_Pgid& pin_def,
		  const ev_multi_float& vcc,
		  float i_range,
		  float i_limit,
		  ev_RTLS_on_off state,
		  float delay,
		  const ev_MinorId& minor_id,
		  const char *file,
		  unsigned32 line);
    
    //PS generic syntax
    EVe_VoltagePs(Action_E action,
		  const EV_Pgid& pin_def,
		  ev_multi_float& vcc,
                  float force_vrange,
                  float meas_irange,
                  boolean meas_v,
                  float clamp_imax,
                  float clamp_imin,
                  int   average,
		  float delay,
		  const ev_MinorId& minor_id,
		  const char *file,
		  unsigned32 line);

    void Get(ev_multi_float& vcc,
	     float& i_range,
	     float& i_limit,
	     ev_RTLS_on_off& state,
	     float& delay);

    boolean GetReturnVal() const;
//    virtual void TriggerAfterHook() const;
    virtual void FormatBreakBefore(char *,int) const;
    virtual boolean ParamCheck() const; //JWY 6-26-95
// NOTE: W. Brune 5/2005 -removed this feature
//#ifdef VX6
//    virtual boolean tc_driver_active() const { return TRUE; }
//#endif

  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_multi_float Vcc;
    float I_Range;
    float I_Limit;
    float Delay;
    volatile boolean TPADone;
    tr_error_codes_t Result;  // initialize to EVe_NO_ERROR;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site

    //add the following vars for ps extm driver
    ///////////////////////////////////////////
    float             Force_Vrange;
    float             Meas_Irange;
    boolean           Meas_V;
    float             Clamp_Imax;
    float             Clamp_Imin;
    int               Average;

    //////////////////////////////////////////

    ev_RTLS_on_off State;


    ETIC_DECLARATIONS(EVe_VoltagePs);
};


#if !TPA
boolean
get_voltage_ps(const EV_Pgid& pin_def,
	       ev_multi_float& vcc,
	       float& i_range,
	       float& i_limit,
	       ev_RTLS_on_off& state,
	       float& delay,
	       const ev_MinorId& minor_id = ev_MinorId::NIL,
	       const char *source_file = NULL,
	       unsigned32 line_num = 0);
// moved to EVe_VoltagePs.cxx

void
voltage_ps(const EV_Pgid& pin_def,
	   const ev_multi_float& vcc,
	   float i_range,
	   float i_limit,
	   ev_RTLS_on_off state,
	   float delay,
	   const ev_MinorId& minor_id = ev_MinorId::NIL,
	   const char *source_file = NULL,
	   unsigned32 line_num = 0); //moved to EVe_VoltagePs.cxx

//PS generic syntax
void
voltage_ps(EVe_VoltagePs::Action_E action,
           const EV_Pgid& pin_def,
           ev_multi_float& vcc,
           int   average      = TR_NO_INT,
           float delay        = TR_NO_FLOAT,
           float force_vrange = TR_NO_FLOAT,
           float meas_irange  = TR_NO_FLOAT,
           boolean meas_v     = FALSE,
           float clamp_imax    = TR_NO_FLOAT,
           float clamp_imin    = TR_NO_FLOAT,
           const ev_MinorId& minor_id = ev_MinorId::NIL,
           const char *source_file = NULL,
           unsigned32 line_num = 0); //moved to EVe_VoltagePs.cxx

#endif
#endif
