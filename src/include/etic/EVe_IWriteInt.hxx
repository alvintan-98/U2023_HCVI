// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:    Rajshri Kumar
// Module:    EVe_IWriteInt.hxx
// Created: 
// Description:
//
// History:


#ifndef EVE_IWRITE_INT_HXX
#define EVE_IWRITE_INT_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <utility_macros.h>

class EVe_IWriteInt
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation
    {		        // is a write format 0 register operation.
	WRITE,
	WRITEFMT0,
	WRITESINGLE
    };

    EVe_IWriteInt(Action_E action,
		 tr_tpa_number tpa,
		 reg_names reg_name,
		 const EV_Pgid& pin_def,
		 const ev_multi_int32& multi_value,
		 int value,
		 int32 security_code,
		 const ev_MinorId& minor_id,
		 char *source_file,
		 unsigned32 line);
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

    ETIC_DECLARATIONS(EVe_IWriteInt);
};

#if !TPA
void
iwrite_int(reg_names reg_name,
	  int value,
	  const ev_MinorId& minor_id = ev_MinorId::NIL,
	  char *source_file = NULL,
	  unsigned32 line_num = 0); 


void
iwrite_int(reg_names reg_name,
	  const EV_Pgid& pin_def,
	  int value,
	  const ev_MinorId& minor_id = ev_MinorId::NIL,
	  char *source_file = NULL,
	  unsigned32 line_num = 0);  


#endif//#if !TPA
#endif
