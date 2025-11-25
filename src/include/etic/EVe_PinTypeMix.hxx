//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_PinTypeMix.hxx
// Created: Jan 16, 1995
// Description:
//
// History:
//     5-24-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//    04-08-97  RST  Added AutoProfiler.
//     8-20-04  glm  Add validate function

#ifndef EVE_PINTYPEMIX_HXX
#define EVE_PINTYPEMIX_HXX

#include <etic/BaseEtic.hxx>


class EVe_PinTypeMix
  : public EVe_BaseEtic
{
  public:
    EVe_PinTypeMix(const EV_Pgid& pin_def,
		   const ev_pintype_states_t& states,
		   const ev_MinorId& minor_id,
		   const char *file,
		   unsigned32 line);

    void Process();
    const ev_pintype_states_t GetStates() const;
#if !TPA
    const ev_multi_boolean& IsMix();
#endif
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual boolean ParamCheck() const;
  private:
    EV_Pgid PinDef;
    ev_pintype_states_t States;

    ev_multi_boolean Result;
    ETIC_DECLARATIONS(EVe_PinTypeMix);
};


#if !TPA

const ev_multi_boolean&
pin_type_mix(const EV_Pgid& pin_def,
	     ev_pintype_states_t& states,
	     const ev_MinorId& minor_id	= ev_MinorId::NIL,
	     const char *source_file	= __FILE__,
	     unsigned32 line_num	= __LINE__); //moved to EVe_PinTypeMix.cxx


#endif
#endif
