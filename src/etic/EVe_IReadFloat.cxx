// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:    Rajshri Kumar
// Module:    EVe_IReadFloat.cxx
// Created: 
// Description: ETIC for iread_float 
//
// History:


#include <etic/EVe_IReadFloat.hxx>

#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif


ETIC_DEFINITIONS(EVe_IReadFloat);
#if !TPA
EVe_IReadFloat::
EVe_IReadFloat(Action_E action,
	      reg_names reg_name,
	      const EV_Pgid& pin_def,
		  const ev_multi_int32& range,
	      const ev_MinorId& minor_id,
	      char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    RegName(reg_name),
    PinDef(pin_def),
    Result(0.0),
	Range(range),
    Format0Result(TR_NO_FLOAT)
{
    SetStatusBits(EVe_BaseEtic::InternalEtic);  /* Makes it work like an RTUS */   
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_IReadFloat);
}
#endif

#if !TPA

boolean EVe_IReadFloat::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action == READ){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                                              //hack
                EVe_IReadFloat *tmp = (EVe_IReadFloat *)this;
                tmp->Result        = TR_NO_FLOAT;
                return(FALSE);
            }
        }
        if(Action == READFMT0){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                                              //hack
                EVe_IReadFloat *tmp = (EVe_IReadFloat *)this;
                tmp->Format0Result        = TR_NO_FLOAT;
                return(FALSE);
            }
        }
    }
    return(TRUE);
}

#endif

#if TPA

void EVe_IReadFloat::
Execute()

    // Micromaster RTTS - Delta Series RTTS
{
    if (Action == READ)
    {
	// read pin/pins in Pindef across all sites:
	// no pins read: returns TR_NO_FLOAT (per site)
	// if all pins in PinDef do not have same Result: returns TR_MULTI_FLOAT (per site)
	ev_multi_float FirstVal	= TR_NO_FLOAT;
	Result = TR_NO_FLOAT;
	int32 channel = 0;
	int32 binary_value = 0;
	boolean valid_result = TRUE;

	TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);

	while((channel = Loop.Next()) != TR_NULL_PIN) {
	    valid_result = TRUE;
	    ev_SiteNumber site = Loop.Site();
	    if (site == ev_NoSite) site = 1;
	    if (second_tpat)
		binary_value = evReg.Read(RegName, channel) & ~reg_info[RegName].extend_bits;
	    else   /* second TPAT is not present, check for valid 1st TPAT channel */
		if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel))
		    binary_value = evReg.Read(RegName, channel) & ~reg_info[RegName].extend_bits;
		else
		    valid_result = FALSE;

	    if (valid_result == TRUE) {
		if (binary_value & reg_info[RegName].sign_bit)
		    binary_value |= reg_info[RegName].extend_bits;
		Result[site] = reg_info[RegName].read_cal(RegName, channel, binary_value, Range[site]);
	    }

	    if (FirstVal[site] != TR_NO_FLOAT) {
		if (FirstVal[site] != Result[site]) {
		    Result[site] = TR_MULTI_FLOAT;
		}
	    } else FirstVal[site] = Result[site];
	}
    }
    else
    {
      // read a single format 0 register
	Format0Result = evRead(RegName, (evTestCh)0, Format0Result, 0);
    }
}


#endif  // ifdef TPA

