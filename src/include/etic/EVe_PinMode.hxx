//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_PinMode.hxx
// Created: Dec 01, 1994
// Description:
//
// History:
//    12-22-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     1-19-95  vas  Added return(value) to get_pin_mode()
//     5-19-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//     8-20-04  glm  Add validate functions

#ifndef EVE_PINMODE_HXX
#define EVE_PINMODE_HXX

#include <etic/BaseEtic.hxx>

#include <Profiler/Region_Timer.hxx>

class EVe_PinMode
  : public EVe_BaseEtic
{
  public:
    enum Action_E
    {
	GET,
	SET
    };

    enum EV_USER_CONTROLS
    {
	EV_DISABLE_PIN_MODE_FIXES = 0x1,
	EV_DISABLE_SET_PIN_FIXES  = 0x2,
	EV_DISABLE_ALL            = (EV_DISABLE_PIN_MODE_FIXES |  EV_DISABLE_SET_PIN_FIXES) // Please keep it updated if new controls get added to the enum	    
     };

    EVe_PinMode(Action_E aa,
		const EV_Pgid& pin_def,
		ev_RTLS_drive_format_efm drive_format,
		ev_RTLS_driver_mode driver_mode,
		ev_RTLS_strobe_mode strobe_mode,
		ev_RTLS_pin_mode load_mode,
		ev_RTLS_driver_state driver_state_hl,
		ev_RTLS_driver_state driver_state_io,
		ev_RTLS_load_state load_state,
		const ev_MinorId& minor_id,
		const char *file, unsigned32 line);
    void Get(ev_RTLS_drive_format_efm& DriveFormat,
	     ev_RTLS_strobe_mode& strobeMode,
	     ev_RTLS_driver_state& DriverStateHL,
	     ev_RTLS_driver_state& DriverStateIO,
	     ev_RTLS_load_state& LoadState);
    boolean GetRetVal();
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual boolean ParamCheck() const;
  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_RTLS_drive_format_efm DriveFormat;
    ev_RTLS_driver_mode DriverMode;
    ev_RTLS_strobe_mode StrobeMode;
    ev_RTLS_pin_mode LoadMode;
    ev_RTLS_driver_state DriverStateHL;
    ev_RTLS_driver_state DriverStateIO;
    ev_RTLS_load_state LoadState;
    tr_error_codes_t Error;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    int32 DisableFixes;

#if TPA
    void GetPinMode();
    void SetPinMode();	// Called by Execute() (declared in ETIC_DECLARATIONS)
#endif

    ETIC_DECLARATIONS(EVe_PinMode);
};

#if !TPA

void
pin_mode(const EV_Pgid& pin_def,
	 ev_RTLS_driver_mode driver_mode,
	 ev_RTLS_strobe_mode strobe_mode,
	 ev_RTLS_pin_mode load_mode,
	 const ev_MinorId& minor_id = ev_MinorId::NIL,
	 const char *source_file = NULL, 
	 unsigned32 line_num = 0) ;// moved to EVe_PinMode.cxx

void
pin_mode(const EV_Pgid& pin_def,
    ev_RTLS_drive_format_efm drive_format,
    ev_RTLS_driver_mode driver_mode,
    ev_RTLS_strobe_mode strobe_mode,
    ev_RTLS_pin_mode load_mode,
    const char *source_file = NULL,
    unsigned32 line_num = 0,
    boolean /* param_check */ =FALSE);// moved to EVe_PinMode.cxx

void 
pin_mode(int32 pin_def,
    ev_RTLS_driver_mode driver_mode=EV_DRIVER_NC, 
    ev_RTLS_strobe_mode strobe_mode = EV_STROBE_NC,
    ev_RTLS_pin_mode load_mode=PM_NC,
    const char * /* source_file */=NULL,
    unsigned32 /* line_num */ =0,
    boolean /* param_check */ =FALSE);// moved to EVe_PinMode.cxx         

boolean
get_pin_mode(const EV_Pgid& pin_def,
	     ev_RTLS_driver_mode& driver_mode,
	     ev_RTLS_strobe_mode& strobe_mode,
	     ev_RTLS_pin_mode& load_mode,
	     const ev_MinorId& minor_id	= ev_MinorId::NIL,
	     const char *source_file = NULL, 
	     unsigned32 line_num = 0); //moved to EVe_PinMode.cxx
boolean
get_pin_mode(const EV_Pgid& pin_def,
	     ev_RTLS_strobe_mode& strobe_mode,
	     ev_RTLS_driver_state& driver_state_HL,
	     ev_RTLS_driver_state& driver_state_IO,
	     ev_RTLS_load_state& load_state,
	     const ev_MinorId& minor_id	= ev_MinorId::NIL,
	     const char *source_file = NULL, 
	     unsigned32 line_num = 0); //moved to EVe_PinMode.cxx

#endif

#endif
