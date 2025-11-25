// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author:  Rajshri Kumar
// Module:  EVe_IReadInt.cxx
// Created: 
// Description: ETIC for read_int 
//
// History:

#include <etic/EVe_IReadInt.hxx>

#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_IReadInt);

#if !TPA
EVe_IReadInt::
EVe_IReadInt (Action_E action,
	      reg_names reg_name,
	      const EV_Pgid& pin_def,
	      const ev_MinorId& minor_id,
	      char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    RegName(reg_name),
    PinDef(pin_def),
    Result(0),
    Format0Result(TR_NO_INT),
    RepeatCount(0)
{
    SetStatusBits(EVe_BaseEtic::InternalEtic);  /* Makes it work like an RTUS */    
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_IReadInt);
}
#endif

int EVe_IReadInt::
GetFmt0ReturnVal() 
{ 
    return Format0Result; 
}
#if !TPA
#include<rtus_stubs.h>

boolean EVe_IReadInt::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action == READ){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                EVe_IReadInt *tmp = (EVe_IReadInt *)this;
                tmp->Result      = TR_NO_INT;
                return(FALSE);
            }
        }
        if(Action == READFMT0){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_REG_NAME,RegName,PinDef)){
                EVe_IReadInt *tmp = (EVe_IReadInt *)this;
                tmp->Format0Result      = TR_NO_INT;
                return(FALSE);
            }
        }
        
    }
    return(TRUE);
}

const ev_multi_int32& EVe_IReadInt::
GetReturnVal() const
{
    static ev_multi_int32 result = 0;
    boolean first_tpa = TRUE;

    int tpa_bit	= 1;
    for (int tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1)
	if (tpa_bit & TpaIds) {
	    if (first_tpa) {
		first_tpa = FALSE;
		result = EticPtr[tpa_index]->Result;
	    }
	    else
	    {
		ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
		for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
		    if (result[site] != EticPtr[tpa_index]->Result[site]) result[site] = TR_MULTI_INT;
	    }
	}

    return result;
}

#endif

#if TPA

void EVe_IReadInt::
Execute()

    // Micromaster RTTS - Delta Series RTTS
{
    do { // Repeat (RepeatCount) times. If RepeatCount is less than 0, then Repeat Util Reset
	    if (Action == READ)
	    {
	      // read pin/pins in Pindef across all sites:
		  // no pins read: returns TR_NO_INT (per site)
		  // if all pins in PinDef do not have same value: returns TR_MULTI_INT (per site)
		TPAChannelIterator Loop(PinDef, reg_info[RegName].mapped);
		int32 channel = 0;

		ev_multi_int32 FirstVal;
		for (int cnt = 0; cnt <= ev_MaxSite; cnt++) {
		    FirstVal[cnt] = TR_NO_INT;
		    Result[cnt] = TR_NO_INT;
		}

		while ((channel = Loop.Next()) != TR_NULL_PIN) {
		    ev_SiteNumber site = Loop.Site(); 
			if (site == ev_NoSite) site = 1;
		    if (second_tpat)
			Result[site] = evReg.Read(RegName, channel);
		    else   /* second TPAT is not present, check for valid 1st TPAT channel */
			if (!second_tpat && EVr_TPAT_CHAN_CHECK(channel))
			    Result[site] = evReg.Read(RegName, channel);
			else
			    Result[site] = TR_NO_INT;

		    if (FirstVal[site] != TR_NO_INT) {
			if (FirstVal[site] != Result[site]) {
			    Result[site] = TR_MULTI_INT;
			}
		    } else FirstVal[site] = Result[site];
		}
	    }
	    else
	    {
	      // read a single format 0 register
		Format0Result = evRead(RegName, (evTestCh)0, Format0Result);
	    }
	    if (RepeatCount > 0) {
		RepeatCount--;
	    }
	} while (!ev_tpa_pause_flag && (RepeatCount != 0));
}
#endif  // ifdef TPA

#if !TPA

int
iread_int(reg_names reg_name,
	 const ev_MinorId& minor_id,
	 char *source_file,
	 unsigned32 line_num)
{
    minor_id.Set();

    EVe_IReadInt* etic = 
	new EVe_IReadInt(EVe_IReadInt::READFMT0,
			reg_name,
			EV_Pgid::NIL,
			minor_id,
			source_file,
			line_num);

    if(etic->ParamCheck()==FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetFmt0ReturnVal());
    }
    etic->DoRPC(TRUE);

    return (etic->GetFmt0ReturnVal());
}

const ev_multi_int32&
iread_int(reg_names reg_name,
	 const EV_Pgid& pin_def,
	 const ev_MinorId& minor_id,
	 char *source_file,
	 unsigned32 line_num)
{
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);

    EVe_IReadInt* etic = 
	new EVe_IReadInt(EVe_IReadInt::READ,
			reg_name,
			pin_def,
			minor_id,
			source_file,
			line_num);

    if(etic->ParamCheck()==FALSE){
        etic->SetStatusBits(EVe_BaseEtic::ParamError);
        etic->SetParamCheckFail(TRUE);
        return(etic->GetReturnVal());
    }
    etic->DoRPC(TRUE);

    return (etic->GetReturnVal());
}

#endif //endif !TPA
