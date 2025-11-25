// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer 
// Module: EVe_WriteFloat.hxx
// Created: December 16, 1994
// Description:
//
// History:
//    12-30-94  vas  Initial version
//     1-10-95  vas  RTLS parameter revisions
//     6- 2-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//    11-22-96  vas  Added call of TC special function
//    09-20-04  glm  Add validate functions

#ifndef EVE_WRITE_INT_HXX
#define EVE_WRITE_INT_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <utility_macros.h>

class EVe_WriteInt
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation
    {		        // is a write format 0 register operation.
	WRITE,
	WRITEFMT0,
	WRITESINGLE
    };

    EVe_WriteInt(Action_E action,
		 tr_tpa_number tpa,
		 reg_names reg_name,
		 const EV_Pgid& pin_def,
		 const ev_multi_int32& multi_value,
		 int value,
		 int32 security_code,
		 const ev_MinorId& minor_id,
		 const char *source_file,
		 unsigned32 line);
    virtual void FormatBreakBefore(char *, int) const;
    virtual boolean ParamCheck() const;
    virtual void CallBackFunc() const;
  private:
    Action_E Action;
    tr_tpa_number Tpa;
    reg_names RegName;
    EV_Pgid PinDef;
    ev_multi_int32 MultiValue;
    int Value;
    int32 SecurityCode;
    int RepeatCount;

    ETIC_DECLARATIONS(EVe_WriteInt);
};

#if !TPA
void
write_int(reg_names reg_name,
	  int value,
	  const ev_MinorId& minor_id = ev_MinorId::NIL,
	  const char *source_file = NULL,
	  unsigned32 line_num = 0); //moved to EVe_WriteInt.cxx
void
write_int(tr_tpa_number tpa,
	  reg_names reg_name,
	  int value,
	  const ev_MinorId& minor_id = ev_MinorId::NIL,
	  const char *source_file = NULL,
	  unsigned32 line_num = 0);
void
write_int(tr_tpa_number tpa,
	  reg_names reg_name,
	  const EV_Pgid& pin_def,
	  int value,
	  const ev_MinorId& minor_id = ev_MinorId::NIL,
	  const char *source_file = NULL,
	  unsigned32 line_num = 0);

void
write_int(reg_names reg_name,
	  const EV_Pgid& pin_def,
	  int value,
	  const ev_MinorId& minor_id = ev_MinorId::NIL,
	  const char *source_file = NULL,
	  unsigned32 line_num = 0); //moved to EVe_WriteInt.cxx


#endif
#endif
