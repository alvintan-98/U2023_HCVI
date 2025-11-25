//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: 	Gerald Chan
// Module: 	EVe_ScopeTrigger.cxx
// Created:	8/27/97
// Description:
//
// History:
//    03-22-99  vas  Fusion HF integration (SPR LTXun02199)
//    05-01-00  vas  Revised for VX500 (SPR LTXun10606)
//    07-06-00  vas  Revised for VX500 (SPR LTXun10606)
//

#include <etic/EVe_ScopeTrigger.hxx>


ETIC_DEFINITIONS(EVe_ScopeTrigger);

#if !TPA
#include <RunTimeData.hxx>
#include "vector"
#include "UTLErrorHandlerSA.hxx"

static evE_LoadPids * 
evE_StuffThreadPattern (EVO_TIPattern *SubPat, int t_pin, int trigger_offset, int &num_pids)
{
    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
    //num_pids = 0;
    //int realloc_size = EVE_TC_TPA_BUFF_SIZE;
    evE_LoadPids *LoadPids = (evE_LoadPids *) malloc (EVE_TC_TPA_BUFF_SIZE * sizeof (evE_LoadPids));
    ///*
    // * If global channel is specified, only collect information about the pattern. Otherwise, we need to
    // * collection information about the entire thread. This is because the former does not require pattern
    // * loading (already dealt with at ev_PT_load_uinst()), while the latter has to zero out the channel.
    // */
    //if (t_pin == -1) {
    //    LoadPids[num_pids].Pids = SubPat -> GetPID ();
    //    LoadPids[num_pids].TriggerOffsets = trigger_offset;
    //    LoadPids[num_pids].NumVecs = SubPat -> NumVectors ();
    //    LoadPids[num_pids].PatType = (SubPat -> GetPatternType ().GetPatternContent () == EV_CPM_PAT) ? EVr_CPM : EVr_DPM;
    //    LoadPids[num_pids].PatMode = SubPat -> GetPatternType ().GetDataRatio ();
    //    num_pids++;
    //    return LoadPids;
    //}
    //boolean Stuffed = FALSE;
    //EVO_PSeq *seq = ev_RunTime.GetPSeq (0);
    //if (seq != NULL) {
    //	EVO_Thread *thread = seq -> GetThread (seq -> GetActiveThreadIndex ());
    //    if (thread != NULL) {
    //        EVO_GenericLoader &Loader = thread -> GetLoader ();
    //        int NumPats = Loader.GetNumPats ();
    //        PatternLV *SubPatLV = SubPat -> GetLoadVariation ();
    //        if (SubPatLV != NULL) {
    //    	/*
    //    	 * Check to see if pattern is part of a loaded thread.
    //    	 */
    //    	for (int ii = 0; (ii < NumPats) && (ii < EVE_TC_TPA_BUFF_SIZE); ii++) {
    //    	    if (Loader.GetPattern (ii) == SubPatLV) {
    //    		Stuffed = TRUE;
    //    		break;
    //    	    }
    //    	}
    //        }
    //        /*
    //         * If the pattern is part of a loaded thread, gather information about all patterns on this thread.
    //         */
    //        if (Stuffed) {
    //    	if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
    //    	    /* -2 means toggle */
    //    	    int other_trig_offset = (trigger_offset == -2) ? trigger_offset : -1;
    //    	    for (int ii = 0; (ii < NumPats) && (ii < EVE_TC_TPA_BUFF_SIZE); ii++) {
    //    	    	PatternLV *Pat = Loader.GetPattern (ii);
    //    	    	if (Pat != NULL) {
    //    		    if (num_pids >= realloc_size) {
    //    			realloc_size += EVE_TC_TPA_BUFF_SIZE;
    //    			LoadPids = (evE_LoadPids *) realloc (LoadPids, realloc_size * sizeof (evE_LoadPids));
    //    		    }
    //    		    LoadPids[num_pids].Pids = Pat -> GetParentObj () -> GetPID ();
    //    		    /*
    //    		     * Put the trigger address for the pattern specified, mark -1 otherwise such that no
    //    		     * data 1 will be loaded for the rest of the patterns.
    //    		     */
    //    		    LoadPids[num_pids].TriggerOffsets = (Pat == SubPatLV) ? trigger_offset : other_trig_offset;
    //    		    LoadPids[num_pids].NumVecs = Pat -> GetParentObj () -> NumVectors ();
    //    		    LoadPids[num_pids].PatType =
    //    			(Pat -> GetParentObj () -> GetPatternType ().GetPatternContent () == EV_CPM_PAT) ? EVr_CPM : EVr_DPM;
    //    		    LoadPids[num_pids].PatMode = SubPat -> GetPatternType ().GetDataRatio ();
    //    		    num_pids++;
    //    		}
    //    	    }
    //    	}
    //        }
    //    }
    //}
    ///*
    // * Stand alone pattern.
    // */
    //if (Stuffed == FALSE) {
    //    LoadPids[num_pids].Pids = SubPat -> GetPID ();
    //    LoadPids[num_pids].TriggerOffsets = trigger_offset;
    //    LoadPids[num_pids].NumVecs = SubPat -> NumVectors ();
    //    LoadPids[num_pids].PatType = (SubPat -> GetPatternType ().GetPatternContent () == EV_CPM_PAT) ? EVr_CPM : EVr_DPM;
    //    LoadPids[num_pids].PatMode = SubPat -> GetPatternType ().GetDataRatio ();
    //    num_pids++;
    //}
    return LoadPids;
}

void
evE_ScopeTrigger (EVO_TIPattern *SubPat,                                 
                  int t_pin,                                                  
                  int trigger_offset,
                  tr_float_t PhaseOffset, 
		  int vseg_id, 
                  const ev_MinorId& minor_id,           
                  const char *source_file,                    
                  unsigned32 line_num)
{
    if (ev_RunTime.IsCTestTriggerValid (EVST_TRTrigBrd, TRUE, "TR (Trigger)") == true) {
	int NumPids = 0;
	evE_LoadPids *LoadPids = evE_StuffThreadPattern (SubPat, t_pin, trigger_offset, NumPids);

	EVe_ScopeTrigger* etic =
	    new EVe_ScopeTrigger (LoadPids, NumPids, t_pin, trigger_offset, PhaseOffset,
				  vseg_id, minor_id, source_file,line_num);

	/*
	 * Use the etic locking mechanism. TPASyncFlag and TCSyncFlag are used in controlling access of
	 * the critical section.
	 */
	etic -> DoRPC (FALSE);
    }
}

void
scope_trigger(EVO_TIPattern *SubPat,                                                       
        int t_pin,                                            
        int trigger_offset,                        
        tr_float_t PhaseOffset,
        int vseg_id,
        const ev_MinorId& minor_id,
        const char *source_file,
        unsigned32 line_num)
{
    minor_id.Set ();
    evE_ScopeTrigger (SubPat, t_pin, trigger_offset, PhaseOffset, vseg_id, minor_id, source_file,line_num);
}
#endif


#if !TPA
void EVe_ScopeTrigger::
TriggerAfterHook () const
{
    EVe_ScopeTrigger *Ptr = (EVe_ScopeTrigger *)this;
    while (TRUE) {
	int tpa_done = 0;
	while (!tpa_done) { 			/* Wait for tpa to read the data in the fifo */
	    tpa_done = (EticPtr[0]->TCSyncFlag != CLEAR) ? 1 : 0;
	    if (!tpa_done) {
		TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_31, 0, "Blocked by TPA");
		;
	    }
	}

	if (NumPidsProcessed < NumPids) {
	    int32 copy_size = ((NumPids - NumPidsProcessed) > EVE_TC_TPA_BUFF_SIZE) ? 
					EVE_TC_TPA_BUFF_SIZE : NumPids - NumPidsProcessed;
	    (void) memcpy ((void *)Ptr -> PidsToProcess, &LoadPids[NumPidsProcessed], copy_size * sizeof (evE_LoadPids));
	    Ptr -> NumPidsProcessed += copy_size;

	    EticPtr[0]->TCSyncFlag  = CLEAR;
	    EticPtr[0]->TPASyncFlag = READY;
	} else {
	    EticPtr[0]->TCSyncFlag  = CLEAR;
	    EticPtr[0]->TPASyncFlag = DONE;
	    break;
	}
    }
    delete LoadPids;
}

#endif

