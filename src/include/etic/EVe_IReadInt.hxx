// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:   Rajshri Kumar
// Module:   EVe_IReadInt.hxx
// Created:
// Description:
//
// History:


#ifndef EVE_IREAD_INT_HXX
#define EVE_IREAD_INT_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>

class EVe_IReadInt
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation
    {		        // is a read format 0 register operation.
	READ,
	READFMT0
    };

    EVe_IReadInt(Action_E action,
		reg_names reg_name,
		const EV_Pgid& pin_def,
		const ev_MinorId& minor_id,
		char *file, unsigned32 line);

    const ev_multi_int32& GetReturnVal() const;
    int GetFmt0ReturnVal();
    virtual boolean ParamCheck() const;
    
  private:	// arguments of EVe_IReadInt
    Action_E Action;
    reg_names RegName;
    EV_Pgid PinDef;
    ev_multi_int32 Result;
    int Format0Result;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    int RepeatCount;          // Repeat N'th times. If RepeatCount is less than 0, then Repeat until reset

    ETIC_DECLARATIONS(EVe_IReadInt);
};

#if !TPA
int
iread_int(reg_names reg_name,
	 const ev_MinorId& minor_id = ev_MinorId::NIL,
	 char *source_file = NULL,
	 unsigned32 line_num = 0); 

const ev_multi_int32&
iread_int(reg_names reg_name,
	 const EV_Pgid& pin_def,
	 const ev_MinorId& minor_id = ev_MinorId::NIL,
	 char *source_file = NULL,
	 unsigned32 line_num = 0) ; 

#endif//#if !TPA
#endif
