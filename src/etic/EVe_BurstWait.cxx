// Copyright (C) LTX Corporation 2006
//               ALL RIGHTS RESERVED
//
// Author:  Alexei Goriainov
// Module:  EVe_BurstWait.cxx
// Created: 
// Description: ETIC to wait for pattern burst
//
// History:

#include <etic/EVe_BurstWait.hxx>

#ifdef TPA
#include <stdio.h>
#endif

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_BurstWait);
#if !TPA
EVe_BurstWait::
EVe_BurstWait (EV_BURST_WAIT_MODE mode, const EV_Pgid& pin_def, double timeout,
	      const ev_MinorId& minor_id, char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Mode(mode), PinDef(pin_def), Timeout(timeout), PatternStopped(FALSE)
{
    SetStatusBits(EVe_BaseEtic::InternalEtic);  /* Makes it work like an RTUS */    
    SET_TPA_IDS(pin_def);
    COPY_ETIC_DATA(EVe_BurstWait);
}
#endif

#if !TPA
#include<rtus_stubs.h>


boolean EVe_BurstWait::ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
		if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef)) {
			return(FALSE);
		}
    }
    return(TRUE);
}


#endif


