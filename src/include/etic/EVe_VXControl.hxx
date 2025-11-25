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
//    11-25-98  vas  Initial version
//    09-20-04  glm  Add validate functions
//

#ifndef EVE_VXControl_HXX
#define EVE_VXControl_HXX

#include <pattern_load.h>
#include <etic/BaseEtic.hxx>

class EVe_VXControl : public EVe_BaseEtic
{
  public:
    enum Action_E   // Digital Pattern Controller actions
    {
	ABORT_DP,
	SET_DP_FLAG,
	GET_DP_FLAG,
	GET_DP_FLAG_MS,
	WAIT_DP_FLAG,
	SET_DP_CONT,
	GET_DP_CONT,
	GET_DP_CONT_MS,
	GET_DP_STATE,
	GET_DP_STATE_MS,
	DP_JSRI,
        GET_RTH_STATE,			// Internal enVision driver interface
        GET_CAPTURE_STATE,		// Internal enVision driver interface
	GET_SEGMENT_PER_SITE_INFO	// Internal enVision driver interface
    };

    EVe_VXControl (Action_E action,
		   const int ipg_num,
		   const int flag_num,
		   const int flag_state,
		   const float time_out,
		   const int label,
		   const ev_MinorId& minor_id,
		   const char *file,
		   unsigned32 line);

    EVe_VXControl (Action_E action,
		   const int ipg_num,
                   const EV_Pgid& pgid,
		   const int flag_num,
		   const int flag_state,
		   const float time_out,
                   const ev_SiteInfo &sites,
		   const int label,
		   const ev_MinorId& minor_id,
		   const char *file,
		   unsigned32 line);

    // Internal enVision driver interface
    EVe_VXControl (Action_E action,
		   const EV_Pgid& pgid,
		   const float time_out,
		   const ev_MinorId& minor_id,
		   const char *file,
		   unsigned32 line);

    virtual void FormatBreakBefore (char *,int) const;
    virtual boolean ParamCheck () const;
#if !TPA
    const ev_multi_boolean &GetBusyStatus() const;
    const ev_multi_int     &GetSegmentPerSiteInfo () const;
#endif
    const ev_multi_int &GetMultisiteReturnValue () const;

  private:
    Action_E Action;           // ETIC function select
    int IPGNum;                // VX digital controller instance (0 - 3)
    int FlagNum;               // IGEN flag number (1 - 3)
    int FlagState;             // IGEN flag state (0 or 1)
    float TimeOut;             // flag state wait timeout (seconds)
    int Label;                 // label ID for JSRI instruction
    ev_pattern_label_t Addr;   // label address for JSRI instruction
    int DPState;               // VX digital controller state
    boolean FlagStatus;        // controller flag test status (TRUE = flag state match
                               //                              FALSE = wait timeout or reset)
    ev_SiteInfo Sites;         // List of sites on which to perform action
    boolean SitesValid;        // True if the Sites field is valid
    EV_Pgid Pgid;
    ev_multi_boolean BusyStatus;
    ev_multi_int     MultisiteReturnValue;

    void ReadCaptureStatus (boolean);
    void ReadSegmentPerSiteInfo ();
    ETIC_DECLARATIONS (EVe_VXControl);
};


#if !TPA
const ev_multi_boolean&
ev_read_rth_status (const EV_Pgid& pgid,
		    const float timeout_value,
		    const ev_MinorId& minor_id = ev_MinorId::NIL,
		    char *source_file = NULL,
		    unsigned32 line_num = 0);
const ev_multi_int &
ev_get_segment_per_site_info (const ev_MinorId& minor_id = ev_MinorId::NIL,
			      char *source_file = NULL,
			      unsigned32 line_num = 0);

// validate function prototypes

#endif
#endif





