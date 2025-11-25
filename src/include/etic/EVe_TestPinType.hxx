//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_TestPinType.hxx
// Created: Jan 16, 1995
// Description:
//
// History:
//     6- 1-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//     4-08-97  RST  Added AutoProfiler.
//     9-04-98  vas  Added "expected result" support for 'test' ETICS (SPR LTXun00079).
//     6- 7-01  JFA  Removed disconnected traceback.
//     8-20-04  glm  Add validate functions

#ifndef EVE_TestPinType_HXX
#define EVE_TestPinType_HXX
#include <etic/BaseEtic.hxx>

class EVe_TestPinType : public EVe_BaseEtic
{
  public:
    EVe_TestPinType(const EV_Pgid& pin_def,
		    ev_RTLS_pin_type_flags wanted,
		    ev_RTLS_pin_type_flags actual,
		    ev_RTLS_expected expect,
		    const ev_MinorId& minor_id,
		    const char *file,
		    unsigned32 line);
#if !TPA
    void Process();
#endif
    virtual boolean AllSitesPassed() const;
  private:
    EV_Pgid PinDef;
    ev_RTLS_pin_type_flags Wanted;
    ev_RTLS_pin_type_flags Actual;
    ev_RTLS_expected Expected;
    boolean Result;

    ETIC_DECLARATIONS(EVe_TestPinType);
};


#if !TPA

boolean
test_pin_type(const EV_Pgid& pin_def,
	      ev_RTLS_pin_type_flags wanted,
	      ev_RTLS_pin_type_flags& actual,
	      ev_RTLS_expected expect,
	      const ev_MinorId& minor_id = ev_MinorId::NIL,
	      const char *source_file	 = __FILE__,
	      unsigned32 line_num	 = __LINE__); //moved to EVe_TestPinType.cxx
		/* Give the resource type, return number of resources within it */
int
get_num_resources (	ev_TesterResourceType );


#endif
#endif
