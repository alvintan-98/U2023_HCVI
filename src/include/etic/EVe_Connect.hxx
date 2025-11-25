//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Connect.hxx
// Created: Nov 21, 1994
// Description:
//
// History:
//    12-23-94  vas  Initial version
//     1-06-95  vas  Minor parameter revisions
//     1-19-95  vas  Added return value for 'get_connect_pins()'
//     5- 9-95  JFA  Added Callback function declaration.
//     6-30-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//    11-20-03  GLM  Added validate functions.
//    12-10-04  glm  Added i_GetResult function

#ifndef EVE_CONNECT_HXX
#define EVE_CONNECT_HXX

#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>


class EVe_Connect
  : public EVe_BaseEtic
{
  public:
    enum Action_E
    {
	CONNECT,	// connect the relays
	DISCONNECT,	// disconnect the relays
	GETCONNECT,	// get the relays that are connected
        VALIDATE        // validate acceptable setup exists
    };
    EVe_Connect(Action_E aa,
		const EV_Pgid& pin_def,
		ev_RTLS_relays relay_cntl,
		float delay,
		const ev_MinorId& minor_id,
		const char *file, unsigned32 line);

#if !TPA
    void    SetSiteResult(boolean result, ev_SiteNumber site = ev_AllSites);
#endif
    virtual void FormatBreakBefore(char *, int) const;
    virtual const ev_multi_boolean& i_GetResult() const;
    virtual boolean ParamCheck() const;

  private:
    Action_E Action;
    EV_Pgid PinDef;
    ev_RTLS_relays RelayCntl;
    float Delay;
    tr_error_codes_t Error;
    ev_tpa_num TpaIds;        // all TPAs for pgid
    ev_multi_int32 TPAsPerSite; // all TPAs for pgid by site
    ev_multi_boolean Result;
    int TCSetupNum;
    volatile  boolean TCSetupReqDone;
    volatile EVe_TMSCommBlock Data;   // Used to send Array Data to TPA
    
#if !TPA
    virtual void TriggerAfterHook() const;
#endif

    ETIC_DECLARATIONS(EVe_Connect);

};

#if !TPA
void 
connect_pins(int32 pin_def, 	
	ev_RTLS_relays relay_cntl, 	
	float delay=TR_NO_FLOAT, 	
	const char *source_file=NULL, 	
	unsigned32 line_num=0, 	
	boolean param_check=FALSE);

void
connect_pins(const EV_Pgid& pin_def,
	     ev_RTLS_relays relay_cntl,
	     float delay,
	     const ev_MinorId& minor_id	= ev_MinorId::NIL,
	     const char *source_file = NULL ,
	     unsigned32 line_num = 0); 

void
disconnect_pins(const EV_Pgid& pin_def,
		ev_RTLS_relays relay_cntl,
		float delay,
		const ev_MinorId& minor_id = ev_MinorId::NIL,
		const char *source_file = NULL,
		unsigned32 line_num = 0); 

boolean
get_connect_pins(const EV_Pgid& pin_def,
		 ev_RTLS_relays& relay_cntl,
		 float& delay,
		 const ev_MinorId& minor_id = ev_MinorId::NIL,
		 const char *source_file = NULL ,
		 unsigned32 line_num = 0);

void
disconnect_pins( int32 pin_def, 
		ev_RTLS_relays relay_cntl, 
		float delay=TR_NO_FLOAT, 
		const char *source_file=NULL, 
		unsigned32 line_num=0, 
		boolean param_check=FALSE);


#endif//#if !TPA

#endif





