// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:   Rajshri Kumar
// Module:   EVe_IReadFloat.hxx
// Created: 
// Description:
//
// History:


#ifndef EVE_IREAD_FLOAT_HXX
#define EVE_IREAD_FLOAT_HXX

#include <etic/BaseEtic.hxx>

class EVe_IReadFloat
  : public EVe_BaseEtic
{
  public:
    enum Action_E	// Indicates whether or not this instantiation
    {		        // is a read format 0 register operation.
	READ,
	READFMT0
    };

    EVe_IReadFloat(Action_E action,
		  reg_names reg_name,
		  const EV_Pgid& pin_def,
		  const ev_multi_int32& range,
		  const ev_MinorId& minor_id,
		  char *file, unsigned32 line);
  
    virtual boolean ParamCheck() const;

  private:	// arguments of EVe_IReadFloat
    Action_E Action;
    reg_names RegName;
    EV_Pgid PinDef;
    ev_multi_float Result;
	ev_multi_int32 Range;
    float Format0Result;
    ev_tpa_num TpaIds;        // all TPAs for pgid

    ETIC_DECLARATIONS(EVe_IReadFloat);
};

#endif
