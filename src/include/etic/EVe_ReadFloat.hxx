// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer 
// Module: EVe_ReadFloat.hxx
// Created: December 16, 1994
// Description:
//
// History:
//    12-27-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     1-13-95  vas  Minor format revisions
//     5-25-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    09-10-04  glm  Add validate functions

#ifndef EVE_READ_FLOAT_HXX
#define EVE_READ_FLOAT_HXX

#include <etic/BaseEtic.hxx>

class EVe_ReadFloat
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation
    {		        // is a read format 0 register operation.
	READ,
	READFMT0
    };

    EVe_ReadFloat(Action_E action,
		  reg_names reg_name,
		  const EV_Pgid& pin_def,
		  const ev_multi_int32& range,
		  const ev_MinorId& minor_id,
		  const char *file, unsigned32 line);

    const ev_multi_float& GetReturnVal() const;
    float GetFmt0ReturnVal();
    virtual void FormatBreakBefore(char *buf, int buflen) const;
    virtual boolean ParamCheck() const;

  private:	// arguments of EVe_ReadFloat
    Action_E Action;
    reg_names RegName;
    EV_Pgid PinDef;
    ev_multi_float Result;
	ev_multi_int32 Range;
    float Format0Result;
    ev_tpa_num TpaIds;        // all TPAs for pgid

    ETIC_DECLARATIONS(EVe_ReadFloat);
};

#if !TPA
float
read_float(const reg_names reg_name,
	   const ev_MinorId& minor_id = ev_MinorId::NIL,
	   const char *source_file = NULL,
	   unsigned32 line_num = 0); //moved to EVe_ReadFloat.cxx

const ev_multi_float&
read_float(const reg_names reg_name,
	   const EV_Pgid& pin_def,
	   const ev_MinorId& minor_id = ev_MinorId::NIL,
	   const char *source_file = NULL,
	   unsigned32 line_num = 0); //moved to EVe_ReadFloat.cxx

float
read_float_first_site(reg_names reg_name,
       const EV_Pgid& pin_def,
       const ev_MinorId& minor_id = ev_MinorId::NIL,
       const char *source_file = NULL,
       unsigned32 line_num = 0); //moved to EVe_ReadFloat.cxx

#endif
#endif
