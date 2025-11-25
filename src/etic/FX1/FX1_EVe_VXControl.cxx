//
// Copyright (C) LTX Corporation 2008  ALL RIGHTS RESERVED
//
// Author: John Dulleck
//
// Module: FX1_EVe_VXControl.hxx
//
// Created: May 12, 2008
//

#include <etic/EVe_VXControl.hxx>

#include <tpa_stage3.h>
#include <tpa_context.h>



extern double ev_GetTime();

void EVe_VXControl::
ReadCaptureStatus(boolean IsRTHCapture)
{
  boolean not_done = TRUE;
  double finishtime = 0.0;
  finishtime = TimeOut + ev_GetTime();
  reg_names status_reg = (IsRTHCapture) ? CAPHCNL: CAPCNL;

  boolean LocalActiveSites[ev_MaxSite+1];
  memset (LocalActiveSites, (char) FALSE, sizeof (LocalActiveSites));
  ev_SiteNumber site;
  ev_PackedSiteInfo ActiveSites = cxt -> ActiveSites;
  ev_PackedSiteIterator ActiveSiteLoop (ActiveSites);
  for (site = ActiveSiteLoop.Start (); !ActiveSiteLoop.Done(); site = ActiveSiteLoop.Next ()) {
    BusyStatus[site] = FALSE; 
    LocalActiveSites[site] = TRUE;
  }

  if (Pgid.Valid()) {

    const int max_boards = MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE;
    boolean channels[ev_MaxSite+1][max_boards];
    memset (channels, (char) FALSE, sizeof (channels));

    TPAChannelIterator ChanLoop (Pgid);
    int32 tpin = TR_NULL_PIN;
    while ((tpin = ChanLoop.Next()) != TR_NULL_PIN) {
      site = ChanLoop.Site();
      int board = (tpin / PINS_PER_PE) & 0x1f;
      if ((site > 0) && (site <= ev_MaxSite) && (board >= 0) && (board < max_boards)) {
	channels[site][board] = TRUE;
      }
    }

    not_done = TRUE;
    do {
      for (site = ActiveSiteLoop.Start (); !ActiveSiteLoop.Done(); site = ActiveSiteLoop.Next ()) {
	if ((site > 0) && (site <= ev_MaxSite)) {
	  if (BusyStatus[site] == FALSE) {
	    boolean site_busy = FALSE;
	    for (int board=0; board<max_boards; board++) {
	      if (channels[site][board] == TRUE) {
		if (evReg.Read (status_reg, board * PINS_PER_PE) & 0x80000000) {
		  site_busy = TRUE;
		  break;
		}
	      }
	    }
	    if (site_busy == FALSE) {
	      BusyStatus[site] = TRUE;
	      LocalActiveSites[site] = FALSE;
	      not_done = FALSE;
	      for (int ii=0; ii<ev_MaxSite+1; ii++) {
		if (LocalActiveSites[ii] == TRUE) {
		  not_done = TRUE;
		  break;
		}
	      }
	    }
	  }
	}
      }
      if (ev_tpa_pause_flag | (EVt_DPR_NAME->ExecComm.SoftReset == TRUE)) {    /* reset was hit */
	not_done = FALSE;
      }
    } while (not_done && (finishtime > ev_GetTime()));
  }
}

void EVe_VXControl::
ReadSegmentPerSiteInfo ()
{
    if (cxt != NULL) {
	// Check for valid test context. If no valid test context, do nothing.
	int test_context_id = cxt -> GetTestSegmentSetId ();
	if (test_context_id > 0) {
	    ev_TestSectionInfo *tinfo = cxt -> GetTestDomainSet (test_context_id);
	    if (tinfo != NULL) {
		// Check for valid digital context. If no valid digital context, do nothing.
		int active_SegmentContextId = cxt -> GetSegmentContextId ();
		if (active_SegmentContextId > 0) {
		    int num_sections = tinfo -> NumSectionIds ();
		    for (int sec = 0; sec < num_sections; sec++) {
			int domain_id = (*tinfo)[sec];
			// Only get segment information for currenly active digital context.
			if (domain_id == active_SegmentContextId) {
			    ev_VSegmentInfo_struct *info = cxt -> GetSegmentContext (domain_id);
			    if (info != NULL) {
				bool hwms = info -> HasHardwareMultisite ();
				// Only get segment information, if the active digital context is HWMS.
				if (hwms == true) {
				    ev_SiteIterator Iter (cxt -> LoadedSites);	// Need to enable segments for all Loaded sites
				    int num_vseg_ids = info -> NumVSegmentIds ();
				    for (int vindex = 0; vindex < num_vseg_ids; vindex++) {
					int VSegId = (*info)[vindex];
					if (VSegId >= 0) {
					    // Iterate though the LoadedSites and get the segment information
					    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
						ev_SegmentConfig *config = cxt -> GetSegmentConfig (VSegId, site);
						if (config != NULL) {
						    // Update the SEGEN to be programmed
						    int segment_id = cxt -> GetPhysicalSegmentId (VSegId, site);
						    if ((segment_id >= 0) && (segment_id < ev_MaxSegment)) {
							MultisiteReturnValue[site] = segment_id;
						    } // if ((segment_id >= 0) && ...)
						} // if (config != NULL)
					    } // for (int site = Iter.Start (); ...)
					    // Return information only for 1st VSegId (at present)
					    break; // out of for (int vindex = 0; ...) loop
					} // if (VSegId >= 0)
				    } // for (int vindex = 0; ...)
				} // if (hwms == true)
			    } // if (info != NULL)
			} // if (domain_id == active_SegmentContextId)
		    } // for (int sec = 0; ...)
		} // if (active_SegmentContextId > 0)
	    } // if (tinfo != NULL)
	} // if (test_context_id > 0)
    } // if (cxt != NULL)
} // EVe_VXControl::ReadSegmentPerSiteInfo ()



