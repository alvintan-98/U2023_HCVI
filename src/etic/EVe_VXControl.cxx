//
// Copyright (C) LTX Corporation 1998  ALL RIGHTS RESERVED
//
// Author: Vincent A. Schommer 
//
// Module: EVe_VXControl.hxx
//
// Created: November 11, 1998
//
// Description:  This module provides ETIC functions that are to be called
//    from Cadence via Microflow 'etic' calls. These functions provide basic
//    functional test hardware control.
//
// History:
//    12-01-98  vas  Initial version
//     9-21-04  glm  Add validate functions
//

#include <etic/EVe_VXControl.hxx>
#include <etic/EVe_Validate.hxx>
#ifndef TPA
#include <PatSetup.hxx>
#endif

#if defined(TPA)
#include <tpa_context.h>
#endif

extern double ev_GetTime();
extern bool ev_DISABLE_ABORTPAT_FIX;

ETIC_DEFINITIONS(EVe_VXControl);

/* *************************************************************************************** */
/* Pattern Handshake constructor                                                           */

#if !TPA
EVe_VXControl::
EVe_VXControl(Action_E action,
	      const int ipg_num,
	      const int flag_num,
	      const int flag_state,
	      const float time_out,
	      const int label,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    IPGNum(ipg_num),
    FlagNum(flag_num),
    FlagState(flag_state),
    TimeOut(time_out),
    Label(label),
    DPState(0),
    FlagStatus(FALSE),
    Sites (),
    SitesValid(FALSE),
    Pgid(EV_Pgid::NIL),
    BusyStatus(FALSE),
    MultisiteReturnValue (0)
{
    Addr.Zap();

#if defined(ENVISION_TC)
    // generate an ev_pattern_label_t parameter for the TPA driver
    // from the pattern label ID from the Microflow
    if (Action == DP_JSRI) {
        EV_Plid lid = (EV_Plid) Label;
	if (lid.Valid ()) {
	    Addr.SetType (EVL_LabelMode);
	    Addr.SetPid (lid.Pid ());
	    Addr.SetOffset (lid.Vector ());
	}
    }
#endif

    COPY_ETIC_DATA(EVe_VXControl);
}

/* *************************************************************************************** */
/* Multisite interface constructor                                                         */

EVe_VXControl::
EVe_VXControl(Action_E action,
	      const int ipg_num,
              const EV_Pgid& pgid,
	      const int flag_num,
	      const int flag_state,
	      const float time_out,
              const ev_SiteInfo &sites,
	      const int label,
	      const ev_MinorId& minor_id,
	      const char *file,
	      unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    IPGNum(ipg_num),
    FlagNum(flag_num),
    FlagState(flag_state),
    TimeOut(time_out),
    Label(label),
    DPState(0),
    FlagStatus(FALSE),
    Sites(sites),
    Pgid (pgid),
    BusyStatus(FALSE),
    MultisiteReturnValue (0)
{
    Addr.Zap();
    SitesValid = (sites.GetMaxSite() != ev_NoSite);

#if defined(ENVISION_TC)
    // generate an ev_pattern_label_t parameter for the TPA driver
    // from the pattern label ID from the Microflow
    if (Action == DP_JSRI) {
        EV_Plid lid = (EV_Plid) Label;
	if (lid.Valid ()) {
	    Addr.SetType (EVL_LabelMode);
	    Addr.SetPid (lid.Pid ());
	    Addr.SetOffset (lid.Vector ());
	}
    }
#endif
    COPY_ETIC_DATA(EVe_VXControl);
}

/* *************************************************************************************** */
/* DPS Polling constructor                                                                 */

EVe_VXControl::
EVe_VXControl (Action_E action,
	       const EV_Pgid& pgid,
               const float time_out,
	       const ev_MinorId& minor_id,
	       const char *file,
	       unsigned32 line)
  : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
    Action(action),
    IPGNum(0),
    FlagNum(0),
    FlagState(0),
    TimeOut(time_out),
    Label(0),
    DPState(0),
    FlagStatus(FALSE),
    Sites(),
    SitesValid(FALSE),
    Pgid (pgid),
    BusyStatus(FALSE),
    MultisiteReturnValue (0)
{
    SetStatusBits (EVe_BaseEtic::InternalEtic); 
    Addr.Zap();
    COPY_ETIC_DATA(EVe_VXControl);
}
#endif


/* *************************************************************************************** */

#if defined(ENVISION_TC)

boolean EVe_VXControl::
ParamCheck() const
{
    EV_Pgid pin_def = EV_Pgid::NIL;

        // abort_pattern, read_pattern_running and set_pattern_jsri_addr
    if (ETIC_NEED_PARAM_CHECK() && (Action == ABORT_DP) ||
	(Action == GET_DP_STATE) || (Action == DP_JSRI))

        if (BadParameter ((reg_names)EVp_DP_NUM, IPGNum, pin_def))
	    return(FALSE);


        // set_pattern_flag & read_pattern_flag
    if (ETIC_NEED_PARAM_CHECK() && (Action == SET_DP_FLAG) || (Action == GET_DP_FLAG))
        if (BadParameter ((reg_names)EVp_DP_NUM, IPGNum, pin_def) ||
	    (BadParameter ((reg_names)EVp_DP_FLAG, FlagNum, pin_def)))

	    return(FALSE);

        // wait_for_pattern_flag
    if (ETIC_NEED_PARAM_CHECK() && Action == WAIT_DP_FLAG)
        if (BadParameter ((reg_names)EVp_DP_NUM, IPGNum, pin_def) ||
	    (BadParameter ((reg_names)EVp_DP_FLAG, FlagNum, pin_def)) ||
	    (BadParameter ((reg_names)EVp_DP_TIMEOUT, TimeOut, pin_def)))

	    return(FALSE);

    return(TRUE);
}

const ev_multi_boolean &EVe_VXControl::
GetBusyStatus() const
{
  return (BusyStatus);
}

const ev_multi_int &EVe_VXControl::
GetMultisiteReturnValue () const
{
    return (MultisiteReturnValue);
}

void EVe_VXControl::
FormatBreakBefore(char *buf, int buflen) const
{
char line[1024], substring[1024];
    sprintf(buf,"\n");
    sprintf(line,"\t");
    // function name
    if (Action == ABORT_DP)
         sprintf(substring,"abort_pattern(");
    else if (Action == SET_DP_FLAG)
         sprintf(substring,"set_pattern_flag(");
    else if (Action == SET_DP_CONT)
         sprintf(substring,"set_pattern_cont(");
    else if (Action == GET_DP_FLAG)
         sprintf(substring,"read_pattern_flag(");
    else if (Action == GET_DP_FLAG_MS)
         sprintf(substring,"read_pattern_flag_ms(");
    else if (Action == GET_DP_CONT)
         sprintf(substring,"read_pattern_cont(");
    else if (Action == GET_DP_CONT_MS)
         sprintf(substring,"read_pattern_cont_ms(");
    else if (Action == WAIT_DP_FLAG)
         sprintf(substring,"wait_for_pattern_flag(");
    else if (Action == GET_DP_STATE)
         sprintf(substring,"read_pattern_running(");
    else if (Action == DP_JSRI)
         sprintf(substring,"set_pattern_jsri_addr(");
    else sprintf(substring,"unknown function");
    strcat(line,substring);
    // DP Controller number
    sprintf(substring,"IPGNum = %d, ", IPGNum);
    PackTraceBuffer(buf,line,substring,buflen);
    if (Action == SET_DP_FLAG || Action == GET_DP_FLAG || Action == GET_DP_FLAG_MS || Action == WAIT_DP_FLAG) {
        // DP Controller flag number
        sprintf(substring, "FlagNum = %d, ", FlagNum);
        PackTraceBuffer(buf,line,substring,buflen);
    }
    if (Action == SET_DP_FLAG || Action == WAIT_DP_FLAG|| Action == SET_DP_CONT) {
        // DP Controller flag state
        sprintf(substring,"FlagState = %d, ", FlagState);
        PackTraceBuffer(buf,line,substring,buflen);
        if (Action == WAIT_DP_FLAG) {
            // DP Controller flag wait time out
            if (TimeOut != TR_NO_FLOAT)
                 sprintf(substring,"TimeOut = %ss, ", EV_NS(feng(TimeOut, 0)));
            else sprintf(substring,"TimeOut = , ");
            PackTraceBuffer(buf,line,substring,buflen);
        }
    }
    if (Action == DP_JSRI) {
        // JSRI Address
        sprintf(substring,"Label = %d, ", Label);
        PackTraceBuffer(buf,line,substring,buflen);
    }
    sprintf(substring,"[%s.%d])\n",EV_NS(GetFile()),GetLine());
    PackTraceBuffer(buf,line,substring,buflen);
    strcat(buf,line);
}



#endif //if defined ENVISION_TC

#if defined(TPA)


void EVe_VXControl::
Execute()
{
    int flag_data = 0;                     // controller flag data
    boolean not_done = TRUE;
    boolean has_timeout = FALSE;
    double finishtime = 0.0;
    if (SitesValid) // this was called in hardware multisite mode with a list of sites
        cxt -> SetEnableSiteSet (Sites);

    switch (Action) {
        case ABORT_DP: // abort_pattern()
	    {
		if (ev_DISABLE_ABORTPAT_FIX == false) {
		    int tssmode = evReg.Read(TSSMODE, 0);
		    if (tssmode & EVr_AC_BUSY_BIT) { // pattern system is still running
			evReg.Write (TSSMODE, 0, EVr_AC_PATT_ABORT);
			double start_time = ev_GetTime();
			// escape while loop if the busy bit is low or loop time is bigger than 1.0sec
			while (not_done) {
			    tssmode = evReg.Read(TSSMODE, 0);
			    double end_time = ev_GetTime();
			    if (((tssmode & EVr_AC_BUSY_BIT) == 0) || (end_time - start_time > 1.0))
				not_done = FALSE;
			}
			evReg.Write(IGTSMD, 0, EVr_AC_RESET_CONT_FLAG); // reset CONT ON Flag.
		    }
		}
		else {
		    evReg.Write (TSSMODE, 0, EVr_AC_PATT_ABORT);
		    evReg.Write(IGTSMD, 0, EVr_AC_RESET_CONT_FLAG); // reset CONT ON Flag.
		}
	    }
	    break;

        case SET_DP_FLAG:  // set_pattern_flag()
	    flag_data = (FlagState | 0x2) << (FlagNum - 1) * 2;
            if (SitesValid) // this was called in hardware multisite mode with a list of sites
            {
                ev_CacheSegEnableContext SavedSegEnCxt;
                evReg.Write (VSITEEN, 0, EVr_PT_ENABLE_SITESET);
                evReg.Write (IGTSMD, 0, flag_data);
            }
            else
                evReg.Write (IGTSMD, 0, flag_data);
	    break;

        case GET_DP_FLAG:  // read_pattern_flag()

	    flag_data = evReg.Read (IGTSMD, 0);
	    FlagState = (flag_data >> (FlagNum - 1) * 2) & 0x1;
	    break;

        case GET_DP_FLAG_MS:  // read_pattern_flag_ms()
        {
            if (Pgid.Valid() && Pgid.IsPin())
            {
                TPASinglePinIterator TestChIter ((int)Pgid);
                int t_pin = 0;
                while ((t_pin = TestChIter.Next ()) != TR_NULL_PIN) {
                    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
                        flag_data = evReg.Read (_IGTSMD16, t_pin);
                        MultisiteReturnValue[TestChIter.GetSite ()] = (flag_data >> (FlagNum - 1) * 2) & 0x1;
                    }
                }
            }
            else
            {
                flag_data = evReg.Read (IGTSMD, 0);
                MultisiteReturnValue = (flag_data >> (FlagNum - 1) * 2) & 0x1;
            }
        }
        break;

        case WAIT_DP_FLAG: {  // wait_for_pattern_flag()

	    MultisiteReturnValue = FALSE;
            has_timeout = (TimeOut != 0.0) && (TimeOut != TR_NO_FLOAT);
            if (has_timeout)
                finishtime = TimeOut + ev_GetTime();

	    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();

            not_done = TRUE;
            do {
                // this was called with multiple sites, they all have to have flag set
                if (SitesValid && Pgid.Valid() && Pgid.IsPin()) {
                    boolean all_done = TRUE;
                    TPASinglePinIterator TestChIter ((int)Pgid);
                    int t_pin = 0;
                    while ((t_pin = TestChIter.Next ()) != TR_NULL_PIN) {
                        if (Sites.IsSiteSet(TestChIter.GetSite())){
                            if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
                                flag_data = (evReg.Read (_IGTSMD16, t_pin) >> (FlagNum - 1) * 2) & 0x1;
			    }
                            else {
                                flag_data = (evReg.Read (IGTSMD, 0) >> (FlagNum - 1) * 2) & 0x1;
			    }
                            if (flag_data != FlagState){ // found one that doesn't match
                                all_done = FALSE;
                                break;
                            }
                        }
                    }
                    if (all_done == TRUE) {
                        FlagStatus = TRUE;
                        not_done = FALSE;
                    }
                } 
		else if (ev_ExecCache.IsHWMSMode () == true) {
		    bool AllSiteFlagStatus = true;
		    ev_CacheSegEnableContext SegEnCxt; // Save[/Restore] the SEGEN context upon construction[/destruction]
		    ev_PackedSiteIterator Iter (cxt -> ActiveSites);
		    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
			evReg.Write (VSITEEN, 0, site);  // Set the segment enable for current site
			flag_data = (evReg.Read (IGTSMD, 0) >> (FlagNum - 1) * 2) & 0x1;
			if (flag_data != FlagState) {
			    AllSiteFlagStatus = false;
			    break; // out of for (ev_SiteNumber site = Iter.Start(); ...) loop
			} // if (flag_data != FlagState)
		    } // for (ev_SiteNumber site = Iter.Start(); ...)
		    // Only if all active sites are having the expected flag, we are done, else check again
		    if (AllSiteFlagStatus == true) {
			FlagStatus = TRUE;
			not_done = FALSE;
		    } // if (AllSiteFlagStatus == true)
		} // else if (ev_ExecCache.IsHWMSMode () == true)
                else {
                    flag_data = (evReg.Read (IGTSMD, 0) >> (FlagNum - 1) * 2) & 0x1;
                    if (flag_data == FlagState) {
                        FlagStatus = TRUE;
                        not_done = FALSE;
			MultisiteReturnValue = TRUE;
                    }
                }
		if ((has_timeout) && (finishtime < ev_GetTime())) {
		    not_done = FALSE;
		}
		if (ev_tpa_pause_flag) {     // reset was hit
		    FlagStatus = FALSE;
		    not_done = FALSE;
		}
	    } while (not_done == TRUE);

	    // this was called with a multisite interface, get the flag set status for each site
	    if (Pgid.Valid() && Pgid.IsPin()) {
		boolean all_done = TRUE;
		TPASinglePinIterator TestChIter ((int)Pgid);
		int t_pin = 0;
		while ((t_pin = TestChIter.Next ()) != TR_NULL_PIN) {
		    // if sites were specified, we only want to return status
		    // for those sites, else return status for all sites
		    if (SitesValid && !Sites.IsSiteSet(TestChIter.GetSite()))
			continue;
		    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
			flag_data = (evReg.Read (_IGTSMD16, t_pin) >> (FlagNum - 1) * 2) & 0x1;
			MultisiteReturnValue[TestChIter.GetSite ()] = (flag_data == FlagState);
		    }
		}
	    } 
        }
	break;

    case SET_DP_CONT:  // set_cont_flag
        flag_data = (FlagState | 0x2) << 8;
        if (SitesValid) // this was called in hardware multisite mode with a list of sites
        {
            ev_CacheSegEnableContext SavedSegEnCxt;
            evReg.Write (VSITEEN, 0, EVr_PT_ENABLE_SITESET);
            evReg.Write (IGTSMD, 0, flag_data);
        }
        else
            evReg.Write (IGTSMD, 0, flag_data);
        break;

    case GET_DP_CONT:  // read_pattern_flag()

        flag_data = evReg.Read (IGTSMD, 0);
        FlagState = (flag_data >> 8) & 0x1;
        break;

    case GET_DP_CONT_MS:  // read_pattern_flag_ms()
    {
        if (Pgid.Valid() && Pgid.IsPin())
        {
            TPASinglePinIterator TestChIter ((int)Pgid);
            int t_pin = 0;
            while ((t_pin = TestChIter.Next ()) != TR_NULL_PIN) {
                if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
                    flag_data = evReg.Read (_IGTSMD16, t_pin);
                    MultisiteReturnValue[TestChIter.GetSite ()] = (flag_data >> 8) & 0x1;
                }
            }
        }
        else
        {
            flag_data = evReg.Read (IGTSMD, 0);
            MultisiteReturnValue = (flag_data >> 8) & 0x1;
        }
    }
    break;

        case GET_DP_STATE: {  // read_pattern_running(). Keep alive pattern running returns false.
	    int TSSMODEVal = evReg.Read (TSSMODE, 0);
	    DPState = (TSSMODEVal & EVr_AC_BUSY_BIT) && ((TSSMODEVal & EVr_AC_KAP_BUSY) != EVr_AC_KAP_BUSY);
	    break;
	}
        case GET_DP_STATE_MS: {  // read_pattern_running(). Keep alive pattern running returns false.
            int TSSMODEVal;
            if (Pgid.Valid() && Pgid.IsPin())
            {
                TPASinglePinIterator TestChIter ((int)Pgid);
                int t_pin = 0;
                while ((t_pin = TestChIter.Next ()) != TR_NULL_PIN) {
                    if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
                        TSSMODEVal = evReg.Read (_TSSMODE16, t_pin);
                        MultisiteReturnValue[TestChIter.GetSite()] = (TSSMODEVal & EVr_AC_BUSY_BIT) && 
                                                    ((TSSMODEVal & EVr_AC_KAP_BUSY) != EVr_AC_KAP_BUSY);
                    }
                }
            }
            else
            {
                TSSMODEVal = evReg.Read (TSSMODE, 0);

                MultisiteReturnValue = (TSSMODEVal & EVr_AC_BUSY_BIT) && 
                                      ((TSSMODEVal & EVr_AC_KAP_BUSY) != EVr_AC_KAP_BUSY);
            }
            break;
        }
    case DP_JSRI: {  // set_pattern_jsri_addr()

            int addr = PatternManagement::GetPidAddr (Addr.GetPid ());
            if (addr != -1) {
                int offset = Addr.GetOffset ();

                int jsri_addr = addr + offset;

                EVP_ExecutionMode exec_mode = (EVP_ExecutionMode)(PatternManagement::GetExecMode(Addr.GetPid ()));
                if (exec_mode != EVP_ExecuteNormal)
                    jsri_addr >>= 1;

                if (SitesValid) // this was called in hardware multisite mode with a list of sites
                {
                    ev_CacheSegEnableContext SavedSegEnCxt;
                    evReg.Write (VSITEEN, 0, EVr_PT_ENABLE_SITESET);
                    evReg.Write (IGJSRI, 0, jsri_addr);
                }
                else
                    evReg.Write (IGJSRI, 0, jsri_addr);
            }
            break;
        }

        case GET_RTH_STATE:
	    ReadCaptureStatus(true);
	    break;
        case GET_CAPTURE_STATE:
	    ReadCaptureStatus(false);
	    break;
        case GET_SEGMENT_PER_SITE_INFO:
	    ReadSegmentPerSiteInfo ();
	    break;
        default:
	  break;
    }
}

#endif // if defined TPA

#if !TPA

#ifndef NEW_FLOW_HXX
#endif


const ev_multi_boolean& 
ev_read_rth_status (const EV_Pgid& pgid,
		    const float timeout_value,
		    const ev_MinorId& minor_id,
		    char *source_file,
		    unsigned32 line_num)
{
    minor_id.Set(); 
    EVe_VerifyPinGroup(pgid);
    EVe_VXControl* etic = new EVe_VXControl (EVe_VXControl::GET_RTH_STATE,
					     pgid,
					     timeout_value,
					     minor_id,
					     source_file,
					     line_num);

    etic->DoRPC (TRUE);
    return (etic->GetBusyStatus());
}
const ev_multi_int &
ev_get_segment_per_site_info (const ev_MinorId& minor_id,
			      char *source_file,
			      unsigned32 line_num)
{
    minor_id.Set(); 
    EVe_VXControl* etic = new EVe_VXControl (EVe_VXControl::GET_SEGMENT_PER_SITE_INFO,
                                             EV_Pgid::NIL,
					     0.0,
					     minor_id,
					     source_file,
					     line_num);

    etic -> DoRPC (TRUE);
    return (etic -> GetMultisiteReturnValue ());
}

  int ipg_max_num = 0;    // for FX1

// validate functions

#endif // if !TPA

