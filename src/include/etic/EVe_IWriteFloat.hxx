// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:   Rajshri Kumar
// Module:   EVe_IWriteFloat.hxx
// Created: 
// Description:
//
// History:


#ifndef EVE_IWRITE_FLOAT_HXX
#define EVE_IWRITE_FLOAT_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <utility_macros.h>

class EVe_IWriteFloat
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation
    {		        // is a write format 0 register operation.
	WRITE,
	WRITEFMT0,
	WRITESINGLE
   };

    EVe_IWriteFloat(Action_E action,
		   tr_tpa_number tpa,
		   reg_names reg_name,
		   const EV_Pgid& pin_def,
		   const ev_multi_float& multi_value,
		   float value,
		   const ev_multi_int32& multi_range,
		   int32 range,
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
    ev_multi_float MultiValue;
    ev_multi_int32 MultiRange;
    float Value;
    int32 Range;
    int32 SecurityCode;

    ETIC_DECLARATIONS(EVe_IWriteFloat);
};

#if !TPA
void
iwrite_float(reg_names reg_name,
	    const EV_Pgid& pin_def,
	    const ev_multi_float& value,
	    const ev_MinorId& minor_id = ev_MinorId::NIL,
	    char *source_file = NULL,
	    unsigned32 line_num = 0);

void
iwrite_float(reg_names reg_name,
	    const EV_Pgid& pin_def,
	    float value,
	    const ev_MinorId& minor_id = ev_MinorId::NIL,
	    char *source_file = NULL,
	    unsigned32 line_num = 0); 





#endif
#endif

