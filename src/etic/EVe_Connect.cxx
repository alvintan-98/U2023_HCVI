//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Connect.cxx
// Created: Nov 21, 1994
// Description:
//
// History:
//    12-22-94  vas  Initial version
//     1-10-95  vas  Created site specific eve_connect, eve_disconnect and eve_get_connect
//     1-20-95  vas  Revised code to make eve_connect/disconnect/get_connect single pin oriented
//     2-07-95  vas  Removed unecessary BIALL in single pin connect/disconnect
//                   Revised pin type for single pin eve_connect/disconnect
//     2-20-95  vas  Corrected coding error that wrote BIALL for disconnect
//     5-15-95  JFA  Added support for Callbacks.  Added trace for
//                   get_connect_pins.
//     6-05-95  vas  Removed write to PEALLPIN for DS
//     6-07-95  vas  Revised to use EV_ALLPIN_WRITE macro
//     7-03-95  JWY  Added ParamCheck()
//    10-23-95  vas  Revised for D100 multiple TPAs
//    09-25-96  vas  Code cleanup (Purify) SPR LTXtr07960
//    12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
//    04-08-97  RST  Added AutoProfiler.
//    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
//    11-20-03  glm  Added validate functions.
//     1-27-04  glm  Updated validate for DC_REF pins
//    12-10-04  glm  Added i_GetResult function
//    04-18-07  glm  Add ProfilerTimer calls

#include <etic/EVe_Connect.hxx>
#include <etic/EVe_Validate.hxx>
#include <etic/EVe_TestPinType.hxx>
#include <evIterator.hxx>

#include <tester_struct.h>

const int num_tester_pins =  EV_MAX_POSSIBLE_TESTER_PINS;

ETIC_DEFINITIONS(EVe_Connect);
#if !TPA
EVe_Connect::
EVe_Connect(Action_E aa, const EV_Pgid& pin_def,
	    ev_RTLS_relays relay_cntl,
	    float delay,
	    const ev_MinorId& minor_id,
	    const char *file, unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(aa),
    PinDef(pin_def),
    RelayCntl(relay_cntl),
    Delay(delay),
    TCSetupNum(-1),
    TCSetupReqDone(FALSE),
    Result(TRUE)
{
    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_Connect);
}
#endif


#if !TPA
#include <rtus_stubs.h>
void EVe_Connect::
SetSiteResult(boolean data, ev_SiteNumber site)
{
    if (site == ev_AllSites)
    {
        ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
        for (ev_SiteNumber lsite = Iter.Start();
             Iter.Done() == FALSE;
             lsite = Iter.Next())
        {
            Result[lsite] = data;
        }
    }
    else
        Result[site] = data;
}

void EVe_Connect::
FormatBreakBefore(char* buf, int buflen) const
{
char line[1024];
char substring[1024];
    sprintf(buf,"\n");
    /**********/
    sprintf(line,"\t");
    if (Action == GETCONNECT)
    	strcat(line,"get_");
    else if (Action == DISCONNECT)
    	strcat(line,"dis");
    const char *pin_names = PinDef.GetExprString(100, TRUE);	// Large enough pin names for break point display
    sprintf(substring,"connect_pins(%s, ",EV_NS(pin_names));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    sprintf(substring,"Relay = %s, ",EV_NS(evR_get_relay_cntl(RelayCntl)));
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Delay == TR_NO_FLOAT)
		sprintf(substring,"Delay = , ");
    else
		sprintf(substring,"Delay = %gS, ",Delay);
    PackTraceBuffer(buf,line,substring,buflen);
    /**********/
    if (Action == GETCONNECT) {
		sprintf(substring,"Result = %s, ", EV_NS(Error ? "FALSE" : "TRUE"));
	    PackTraceBuffer(buf,line,substring,buflen);
    }
    /**********/
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}


void EVe_Connect::
TriggerAfterHook() const
{
    if (Action == VALIDATE) {
        enum err_type_enum { ev_ERR_NO_ERROR, ev_ERR_INVALID_SETUP, ev_ERR_MODE_NOT_SUPPORTED, ev_ERR_UNDEFINED_PIN };
        err_type_enum err_type = ev_ERR_NO_ERROR;
        EVe_Connect *Ptr = (EVe_Connect *)this;
        ev_dcref_setup_t setup;
        int sitenum = 0;
        boolean fail_found = FALSE;

        evPinIterator PinLoop(Ptr->PinDef);

        int Pin = 0;
        evTestCh Channel = 0;

        while (!fail_found && (Pin = PinLoop.Next()) >= 0) {

            ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
            for (ev_SiteNumber site = Iter.Start(); !fail_found && !Iter.Done(); site = Iter.Next()) {

                ev_SiteInfo site_info(site);

	        evSinglePinIterator SLoop(Pin,TRUE,&site_info);
	        while(!fail_found && (Channel = SLoop.Next()) != TR_NULL_PIN) {	    

                    ev_RTLS_pin_type_flags pin_type = (ev_RTLS_pin_type_flags) 0;

                    // only check setup on valid DCREF pins
                    if ((Pin < num_tester_pins) && (Pin >= 0) && test_pin_type((EV_Pgid)Pin, PT_DCREF, pin_type, EV_EX_PASS)) {

                        Ptr->TCSetupNum = Channel.Get();  // notify TPA server which tester channel's setup data to send

                        Ptr->Data.Receive ((void *)&setup, sizeof (setup));

	                if (!fail_found) {                            
                            if (setup.force_unit == EVr_INVALID_UNIT) { // setup not defined - error
                                err_type = ev_ERR_INVALID_SETUP;
                                fail_found = TRUE;
                            }
                            else if (setup.force_unit == EVr_CURRENT_UNIT) { // current force selected, ensure platform supports it
                                if (!(ev_ts->TesterHWConfig.tester_config.valid_baseline_for_ppmu_fi)) {// ppmu does not support force current mode
                                    err_type = ev_ERR_MODE_NOT_SUPPORTED;
                                    fail_found = TRUE;
                                }
                            }
                        }
                        if (fail_found) {
                            Ptr->SetSiteResult(FALSE,site);

                            if (err_type != ev_ERR_NO_ERROR) {  // found invalid or unsupported setup, process error locally

                                char error_msg[512];
                                char pin_name[128];

                                if (!ev_StuffPinNameFromChannel(pin_name, 128, sitenum, Channel.Get())) { // retrieve pin name based on failing channel
                                    err_type = ev_ERR_UNDEFINED_PIN;
                                    fail_found = TRUE;
                                }

                                switch (err_type) {
                                    case ev_ERR_INVALID_SETUP: { sprintf(error_msg,"   Invalid DCREF setup (%s) on pin %s\n   in pin_group %s.",
                			 		                 EV_NS(setup.force_unit == EVr_CURRENT_UNIT ? "FI" : setup.force_unit == EVr_VOLTAGE_UNIT ? "FV" : "F?"),
                                                                         EV_NS(pin_name), EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                                 StoreTextError(error_msg,"Connect");
                                                                 break; 
                                    }
                                    case ev_ERR_MODE_NOT_SUPPORTED:   
                                                               { sprintf(error_msg,"   Force Current mode not supported on this tester platform.\n   Mode requested by pin %s in pin_group %s.",
                                                                         EV_NS(pin_name), EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                                 StoreTextError(error_msg,"Connect");
	        	                                         break; 
        		            }
	                            case ev_ERR_UNDEFINED_PIN: { sprintf(error_msg,"   Tester channel number %d is not a currently defined pin\n   in pin_group %s.",
                                                                         Channel.Get(), EV_NS(evR_get_pin_name (Ptr->PinDef)));
                                                                 StoreTextError(error_msg,"Connect");
	        	                                         break; 
        			    }
                                    default:                   { break;
        		            }
                                }
			    }
			}
		    }
		}
	    }
	}
        Ptr->TCSetupReqDone = TRUE;
    }
}


const ev_multi_boolean&  EVe_Connect::
i_GetResult() const
{
    static ev_multi_boolean result = TRUE;
    ev_multi_boolean first_tpa_per_site = TRUE;
    
    int tpa_bit = 1;
    int tpa_index = 0;
    for ( tpa_index = 0; tpa_index < ev_max_tpa; tpa_index++, tpa_bit <<= 1) {
	ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
	for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
	    if (tpa_bit & TPAsPerSite.GetValue(site)) {
		if (first_tpa_per_site[site]) {
		    first_tpa_per_site[site] = FALSE;
		    result[site] = EticPtr[tpa_index]->Result[site];
		}else
		    if ((result[site] == TRUE) && (EticPtr[tpa_index]->Result[site] == FALSE))
			result[site] = FALSE;
	    }
     	}
    }
    return result;
}

boolean EVe_Connect::
ParamCheck() const
{
    if(ETIC_NEED_PARAM_CHECK()){
        if(Action == CONNECT){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_RELAY_CNTL,(int)RelayCntl,PinDef) ||
               BadParameter((reg_names)EVp_DLY,Delay,PinDef)) 
                return(FALSE);
            if(RelayCntl & AUX_RELAY) // Make sure the channels contain an aux relay
                if (BadParameter((reg_names)EVp_AUX_RELAY,(int)PinDef,PinDef))
                    return(FALSE);
        }
        if(Action == DISCONNECT){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef) ||
               BadParameter((reg_names)EVp_RELAY_CNTL,(int)RelayCntl,PinDef) ||
               BadParameter((reg_names)EVp_DLY,Delay,PinDef))
                return(FALSE);
            if(RelayCntl & AUX_RELAY) // Make sure the channels contain an aux relay
                if (BadParameter((reg_names)EVp_AUX_RELAY,(int)PinDef,PinDef))
                    return(FALSE);
        }
        if(Action == GETCONNECT){
            if(BadParameter((reg_names)EVp_PIN_DEF,(int)PinDef,PinDef))
                return(FALSE);
        }
    }
    return(TRUE);
}

#if !TPA
#endif

#include <RunTimeData.hxx>

void EVe_ConnectSetup (ev_RTLS_relays relay, const EV_Pgid &pgid)
{
    if (relay & USER_SETUP)
    	ev_RunTime.ExecPinSetup (pgid, TRUE);
}

void EVe_DisconnectSetup (ev_RTLS_relays relay, const EV_Pgid &pgid)
{
    if (relay & USER_SETUP)
    	ev_RunTime.ExecPinSetup (pgid, FALSE);
}

void
connect_pins(int32 pin_def,
        ev_RTLS_relays relay_cntl,
        float delay,
        const char *source_file,
        unsigned32 line_num,
        boolean)
{
    ProfilerTimer pt("connect_pins driver", __FILE__, __LINE__, 0);
    const ev_MinorId& minor_id(ev_MinorId::NIL);
    minor_id.Set();
    const EV_Pgid sPin(pin_def);
    EVe_VerifyPinGroup(sPin);
    EVe_Connect* connect =
        new EVe_Connect(EVe_Connect::CONNECT,sPin, relay_cntl, delay,
                        minor_id, source_file,line_num);
    if(connect->ParamCheck()==FALSE){
        connect->SetStatusBits(EVe_BaseEtic::ParamError);
        connect->SetParamCheckFail(TRUE);
        return;
    }
    EVe_ConnectSetup (relay_cntl, sPin);
    connect->DoRPC(FALSE);
}
 
void
connect_pins(const EV_Pgid& pin_def,
             ev_RTLS_relays relay_cntl,
             float delay,
             const ev_MinorId& minor_id,
             const char *source_file,
             unsigned32 line_num)
{
    ProfilerTimer pt("connect_pins driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_Connect* connect =
        new EVe_Connect(EVe_Connect::CONNECT,pin_def, relay_cntl, delay,
                        minor_id, source_file,line_num);
    if(connect->ParamCheck()==FALSE){
        connect->SetStatusBits(EVe_BaseEtic::ParamError);
        connect->SetParamCheckFail(TRUE);
        return;
    }
    EVe_ConnectSetup (relay_cntl, pin_def);
    connect->DoRPC(FALSE);
}
 
void
disconnect_pins(const EV_Pgid& pin_def,
                ev_RTLS_relays relay_cntl,
                float delay,
                const ev_MinorId& minor_id,
                const char *source_file,
                unsigned32 line_num)
{
    ProfilerTimer pt("disconnect_pins driver", __FILE__, __LINE__, 0);
    minor_id.Set();
    EVe_VerifyPinGroup(pin_def);
    EVe_Connect* connect =
        new EVe_Connect(EVe_Connect::DISCONNECT,pin_def, relay_cntl, delay,
                        minor_id, source_file,line_num);
 
    if(connect->ParamCheck()==FALSE){
        connect->SetStatusBits(EVe_BaseEtic::ParamError);
        connect->SetParamCheckFail(TRUE);
        return;
    }
    EVe_DisconnectSetup (relay_cntl, pin_def);
    connect->DoRPC(FALSE);
}
void
disconnect_pins( int32 pin_def,
                ev_RTLS_relays relay_cntl,
                float delay,
                const char *source_file,
                unsigned32 line_num,
                boolean)
{
   const ev_MinorId minor_id(ev_MinorId::NIL);
   EV_Pgid sPin(pin_def);
   disconnect_pins(sPin, relay_cntl, delay, minor_id, source_file, line_num);
}


#endif
