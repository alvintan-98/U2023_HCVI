//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_SetPins.hxx
// Created: Dec 06, 1994
// Description:
//
//     1- 8-95  vas  RTLS parameter revisions
//     5-25-95  JFA  Added Callback function declaration.
//     4- 8-97  RST  Added AutoProfiler.
//     5-31-01  JFA  Removed obsolete prototypes.
//    07-02-03  ss   Added ParamCheck() routine for SSync Clock Pins.
//    11-19-03  GLM  Added validate functions.

#ifndef EVE_SETPINS_HXX
#define EVE_SETPINS_HXX

#include <etic/BaseEtic.hxx>

class EVe_SetPins
  : public EVe_BaseEtic
{
  public:
    EVe_SetPins(const EV_Pgid& pin_def,
		ev_RTLS_pin_states pin_state,
		const ev_MinorId& minor_id,
		const char* file,
		unsigned32 line);
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual boolean ParamCheck() const;

  private:
    EV_Pgid PinDef;
    ev_RTLS_pin_states PinState;
    boolean DisableSetPinFixes;
    ETIC_DECLARATIONS(EVe_SetPins);
};

#if !TPA

void
set_pins(const EV_Pgid& pin_def,
	 ev_RTLS_pin_states pin_state,
	 const ev_MinorId& minor_id = ev_MinorId::NIL,
	 const char *file = NULL,
	 unsigned32 line = 0);

#endif
#endif
