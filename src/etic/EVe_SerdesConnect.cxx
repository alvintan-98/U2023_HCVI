//
// Copyright (C) LTX-Credence 
//               ALL RIGHTS RESERVED
//
// Author: Charles Ko
// Module: EVe_SerdesConnect.cxx
// Created: Nov 21, 2009 
// Description:
//
// History:

#include <etic/EVe_SerdesConnect.hxx>
#include "include/etic/EVe_Validate.hxx"

// includes for UTL mapping
//#include "enVisionToUnisonDictionary.h"
//using namespace enVisionToUnison;
ETIC_DEFINITIONS(EVe_SerdesConnect);

#if !TPA
EVe_SerdesConnect::
EVe_SerdesConnect( Action_E aa, const EV_Pgid& pin_def,
                   ev_RTLS_serdes_relays relay_cntl,
		   ev_RTLS_serdes_couple rly_couple,
                   float   delay,
		   bool    safe_state,
		   bool    ppmu_act,
		   bool    vcom_act,
		   boolean rtn_state,
                   const ev_MinorId& minor_id,
                   const char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(aa),
    PinDef(pin_def),
    RelayCntl(relay_cntl),
    Rly_Couple(rly_couple),
    Safe_State(safe_state),
    Ppmu_Act(ppmu_act),
    Vcom_Act(vcom_act),
    RTN_State(rtn_state),
    Delay(delay)
{
    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_SerdesConnect);
}
#endif

#if !TPA

boolean IsHSIOPinType(const EV_Pgid& pin_def, const char *funcName );

boolean EVe_SerdesConnect::
ParamCheck() const
{
    boolean ret_val = TRUE;

    if(ETIC_NEED_PARAM_CHECK()) {
	
	if(!IsHSIOPinType( PinDef, "EVe_SerdesConnect::ParamCheck" ))
	    ret_val = FALSE;	
    }
    
    if(ETIC_NEED_PARAM_CHECK() && ((Action== CONNECT) || (Action== DISCONNECT)) ) {

	if( BadParameter((reg_names)EVp_DLY,Delay,PinDef))
	    ret_val = FALSE;	 
	
    }
    return ret_val;
}

void EVe_SerdesConnect::
Get (ev_RTLS_serdes_relays& relay_cntl, float& delay)
{
    int tpa_index = 0;

    relay_cntl= EticPtr[tpa_index]->RelayCntl;
    delay     = EticPtr[tpa_index]->Delay;
}

bool EVe_SerdesConnect::
GetState( bool &safe_state, bool &ppmu_act, bool &vcom_act, ev_RTLS_serdes_couple &rly_couple )
{
    bool     rtn = false;
    boolean  rtn_state;
    int      tpa_index = 0;
    safe_state = EticPtr[tpa_index]->Safe_State;
    ppmu_act   = EticPtr[tpa_index]->Ppmu_Act;
    vcom_act   = EticPtr[tpa_index]->Vcom_Act;
    rly_couple = EticPtr[tpa_index]->Rly_Couple;
    rtn_state  = EticPtr[tpa_index]->RTN_State;
    
    if( rtn_state == TRUE)
	rtn = true;
    else 
	rtn = false;
	
    return rtn;
}

//void
//serdes_connect_pins( const EV_Pgid& pin_def,
//                     ev_RTLS_serdes_relays relay_cntl,
//                     float delay,
//                     const char *source_file,
//                     unsigned32 line_num,
//		     boolean /* param_check */)
/*{
  ProfilerTimer pt("connect_pins driver", __FILE__, __LINE__, 0);
    const ev_MinorId& minor_id(ev_MinorId::NIL);
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesConnect* connect =
        new EVe_SerdesConnect(EVe_SerdesConnect::CONNECT,pin_def, relay_cntl, 
			      EV_SERDES_INVALID_COUPLE, delay,
			      false, false, false, TRUE,
			      minor_id, source_file,line_num);
  */
	/*
    if(connect->ParamCheck()==FALSE){
        connect->SetStatusBits(EVe_BaseEtic::ParamError);
        connect->SetParamCheckFail(TRUE);
        return;
    }
	*/
    //connect->DoRPC(TRUE);
//}

//void
/* serdes_disconnect_pins( const EV_Pgid& pin_def,
                        ev_RTLS_serdes_relays relay_cntl,
                        float delay,
                        const ev_MinorId& minor_id,
                        const char *source_file,
                        unsigned32 line_num)
{
    ProfilerTimer pt("serdes_disconnect_pins driver", __FILE__, __LINE__, 0);
  switch (relay_cntl)
	{
	case EV_SERDES_PPMU_LOCAL :
	case EV_SERDES_PPMU_REMOTE : {
	  break;
	}
	case EV_SERDES_DCL : {
	  break;
	}
	case EV_SERDES_NO_RELAY : {
	  break; // nothing to do
	}
	default : break;
	}
	*/
  //TIME.Wait(delay);
  // end of etic to UTL translation
  /*
  minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesConnect* connect =
        new EVe_SerdesConnect(EVe_SerdesConnect::DISCONNECT,pin_def, relay_cntl, 
			      EV_SERDES_INVALID_COUPLE, delay,
			      false, false, false, TRUE,
			      minor_id, source_file,line_num);
  */
	/*
    if(connect->ParamCheck()==FALSE){
        connect->SetStatusBits(EVe_BaseEtic::ParamError);
        connect->SetParamCheckFail(TRUE);
        return;
    }
	*/
    //connect->DoRPC(TRUE);
//}
 
boolean
serdes_get_connect( const EV_Pgid& pin_def,
                    ev_RTLS_serdes_relays& relay_cntl,
                    float& delay,
                    const ev_MinorId& minor_id,
                    const char *source_file,
                    unsigned32 line_num)
{
    boolean status = TRUE;
    ProfilerTimer pt("serdes_get_connect driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesConnect* connect =
        new EVe_SerdesConnect( EVe_SerdesConnect::GETCONNECT,pin_def, relay_cntl, 
			       EV_SERDES_INVALID_COUPLE, delay,
			       false, false, false, TRUE,
                               minor_id, source_file,line_num);
 
	/*
    if(connect->ParamCheck()==FALSE){
        connect->SetStatusBits(EVe_BaseEtic::ParamError);
        connect->SetParamCheckFail(TRUE);
	status = FALSE;
    }
	*/

    if (status == TRUE) {
	connect->DoRPC (TRUE);
	connect->Get (relay_cntl, delay);
    }
    return status;
}

boolean  get_serdes_connect_state( const EV_Pgid &pin_def,
				bool    &safe_state,
				bool    &ppmu_active,
				bool    &vcom_active,
				ev_RTLS_serdes_couple &rly_couple,
				const ev_MinorId& minor_id,
				const char *source_file,
				unsigned32 line_num 
				)
{
    boolean status = TRUE;
    ProfilerTimer pt("get_serdes_connect_state", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_SerdesConnect* connect =
        new EVe_SerdesConnect( EVe_SerdesConnect::GETSTATE,pin_def, EV_SERDES_DCL, 
			       EV_SERDES_INVALID_COUPLE, 0.0,
			       false, false, false, TRUE,
                               minor_id, source_file,line_num);
 
	/*
    if(connect->ParamCheck()==FALSE){
        connect->SetStatusBits(EVe_BaseEtic::ParamError);
        connect->SetParamCheckFail(TRUE);
	status = FALSE;
    }
	*/

    if (status == TRUE) {
	connect->DoRPC (TRUE);
	if( connect->GetState(safe_state, ppmu_active, vcom_active, rly_couple) == false )
	    status = FALSE;
    }

    return status;
}
#endif  // !TPA
