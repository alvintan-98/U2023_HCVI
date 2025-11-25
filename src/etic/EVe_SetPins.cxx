//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_SetPins.cxx
// Created: Dec 06, 1994
// Description:
//
//     1-10-95  vas  RTLS parameter revisions
//     5-26-95  JFA  Added support for Callbacks, and fixed trace problems.
//    10-05-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//    07-22-97  vas  Revised for Delta NT (SPR LTXtr12059)
//    01-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).
//    07-02-03  ss   Added ParamCheck() routine for SSync Clock Pins.
//    11-19-03  GLM  Added validate functions.
//    04-13-07  glm  Add ProfilerTimer calls

#include <etic/EVe_SetPins.hxx>
#include "include/Profiler/Region_Timer.hxx"
#include "include/etic/EVe_Utilities.hxx"

#if !TPA
#endif

ETIC_DEFINITIONS(EVe_SetPins);

#ifndef TPA
EVe_SetPins::
EVe_SetPins(const EV_Pgid& pin_def,
	    ev_RTLS_pin_states pin_state,
	    const ev_MinorId& minor_id,
	    const char* file,
	    unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    PinDef(pin_def),
    PinState(pin_state),
    DisableSetPinFixes(FALSE)
{
    COPY_ETIC_DATA(EVe_SetPins);
}
#endif

#if !TPA
#include <rtus_stubs.h>
void EVe_SetPins::
FormatBreakBefore(char* buf, int buflen) const
{
char line[1024];
char substring[1024];

    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"set_pins(%s, ",EV_NS(pin_names));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    sprintf(substring, "State = %s, ",EV_NS(evR_get_pin_state(PinState)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}


boolean EVe_SetPins::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_PIN_STATE,(int)PinState,PinDef)) 
                return(FALSE);
    }
    return(TRUE);
}


#endif


#if TPA


void EVe_SetPins::
Execute()
{
   Region_Timer rt( "EVe_SetPins::Execute", __FILE__, __LINE__, this );
    RTTS_TRACE2(TR_SET_PINS,"EVe_SetPins::Execute(%d, %d)", (int)PinDef, PinState);

    int32 setbits = 0;
    switch(PinState) {
      	case LS_LOW:		
	    setbits = EVr_LS_ON_BITS | EVr_LS_LO_BITS;
	    break;
      	case LS_HIGH:
	    setbits = EVr_LS_ON_BITS | EVr_LS_HI_BITS;
	    break;
	default:
	    setbits = EVr_LS_OFF_BITS;
	    break;
    }

    TPAChannelIterator Loop((int) PinDef, TRUE);
    int32 channel = 0;
    while ((channel = Loop.Next()) != TR_NULL_PIN) {
	
	if((channel >=0) && (channel <EV_NUM_LOGIC_PINS)){
	    int32 bits = evReg.Read (FAFMTMD, channel);
	    // Note : As part of clearing of force bits, also update the PSeq cache of FAFMTMD.
	    //        This is needed, so as PEMODE : Normal does not restore the PSeq low-speed force bits.
	    if(DisableSetPinFixes == FALSE) {
		if ((bits & 0x1F) != 0)
		    evReg.Write (FAFMTMD, channel, (EVr_FAFMTMD_PSEQ_CACHE_UPDATE | 0x20));		/* shuts off any force bits */
	    }
	    evReg.Write (FAFMTMD, channel, setbits);
	}
    }


  RTTS_TRACE0(TR_SET_PINS,"EVe_SetPins::Execute complete");

}
#endif


#if !TPA
void set_pins(const EV_Pgid& pin_def,
         ev_RTLS_pin_states pin_state,
         const ev_MinorId& minor_id,
         const char *file, 
         unsigned32 line)
{
    ProfilerTimer pt( "set_pins driver", __FILE__, __LINE__, 0 );
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SetPins* spins =
        new EVe_SetPins(pin_def,
                        pin_state,
                        minor_id,
                        file,
                        line);
    if(spins->ParamCheck()==FALSE){
        spins->SetStatusBits(EVe_BaseEtic::ParamError);
        spins->SetParamCheckFail(TRUE);
        return;
    }
    spins->DoRPC(FALSE);
}


#endif
