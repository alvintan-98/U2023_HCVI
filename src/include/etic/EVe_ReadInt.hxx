// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer 
// Module: EVe_ReadInt.hxx
// Created: December 16, 1994
// Description:
//
// History:
//    12-27-94  vas  Initial version
//     1-08-95  vas  RTLS parameter revisions
//     1-13-95  vas  Minor revision
//     5-25-95  JFA  Added Callback function declaration.
//     7-02-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    09-20-04  glm  Add validate functions

#ifndef EVE_READ_INT_HXX
#define EVE_READ_INT_HXX

#include <etic/BaseEtic.hxx>

class EVe_ReadInt
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation
    {		        // is a read format 0 register operation.
	READ,
	READFMT0
    };

    EVe_ReadInt(Action_E action,
		reg_names reg_name,
		const EV_Pgid& pin_def,
		const ev_MinorId& minor_id,
		const char *file, unsigned32 line);

    const ev_multi_int32& GetReturnVal() const;
    int GetFmt0ReturnVal();
    virtual void FormatBreakBefore(char *,int) const;
    virtual boolean ParamCheck() const;
    
  private:	// arguments of EVe_ReadInt
    Action_E Action;
    reg_names RegName;
    EV_Pgid PinDef;
    ev_multi_int32 Result;
    int Format0Result;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    int RepeatCount;          // Repeat N'th times. If RepeatCount is less than 0, then Repeat until reset

    ETIC_DECLARATIONS(EVe_ReadInt);
};

#if !TPA
int
read_int(reg_names reg_name,
	 const ev_MinorId& minor_id = ev_MinorId::NIL,
	 const char *source_file = NULL,
	 unsigned32 line_num = 0); //moved to EVe_ReadInt.cxx

const ev_multi_int32&
read_int(reg_names reg_name,
	 const EV_Pgid& pin_def,
	 const ev_MinorId& minor_id = ev_MinorId::NIL,
	 const char *source_file = NULL,
	 unsigned32 line_num = 0) ; //moved to EVe_ReadInt.cxx

int
read_int_first_site(reg_names reg_name,
             const EV_Pgid& pin_def,
             const ev_MinorId& minor_id = ev_MinorId::NIL,
             const char *source_file = NULL,
             unsigned32 line_num = 0); //moved to EVe_ReadInt.cxx


#endif
#endif
