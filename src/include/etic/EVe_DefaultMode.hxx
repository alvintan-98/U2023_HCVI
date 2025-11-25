//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_DefaultMode.hxx
// Created: Dec 06, 1994
// Description:
//
//     1-08-95  vas  RTLS parameter revisions
//     7-05-95  JWY  Added ParamCheck()
//     8-20-04  glm  Add validate functions

#ifndef EVE_DEFAULTMODE_HXX
#define EVE_DEFAULTMODE_HXX

#include <etic/BaseEtic.hxx>

class EVe_DefaultMode
  : public EVe_BaseEtic
{
  public:
    EVe_DefaultMode(ev_RTLS_on_off on_off,
		    const ev_MinorId& minor_id,
		    const char* file,
		    unsigned32 line);
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual boolean ParamCheck() const;
    
  private:
    ev_RTLS_on_off OnOff;

    ETIC_DECLARATIONS(EVe_DefaultMode);
};

#if !TPA

#endif

#endif
