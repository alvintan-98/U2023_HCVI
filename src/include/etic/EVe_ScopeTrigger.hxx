//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author:  	Gerald Chan
// Module:  	EVe_ScopeTrigger.hxx
// Created: 	8/27/97
// Description:
//
// History:
//    06-26-00  vas  Revised for VX500 (SPR LTXun10606)
//

#ifndef EVE_SCOPE_TRIGGER_HXX
#define EVE_SCOPE_TRIGGER_HXX

#include <etic/BaseEtic.hxx>


#define EVE_TC_TPA_BUFF_SIZE 256

struct evE_LoadPids {
    int32 		Pids;		// Pattern to be loaded.
    int32 		TriggerOffsets;	// If a trigger is to be set in this pattern, this tells where to set it. -1 otherwise.
    int32 		NumVecs;	// Number of vectors within this pattern.
    ev_PT_patt_types 	PatType;	// EVr_CPM or EVr_DPM.
    EVP_ExecutionMode   PatMode;        // EVP_ExecuteNormal or EVP_ExecuteDVM
};


class EVe_ScopeTrigger
  : public EVe_BaseEtic
{
  public:

    enum TC_TPA_SyncFlag {		// For communications between TC and TPA.
        CLEAR,				// Block.
        READY,				// Go ahead.
        DONE				// All done.
    };

    EVe_ScopeTrigger(evE_LoadPids *load_pids,
                	int num_pids,
                	int t_pin,
			int trigger_offset,
                	tr_float_t phase_offset,
		        int vseg_id,
			const ev_MinorId& minor_id,
			const char *file,
			unsigned32 line);

    virtual void 	TriggerAfterHook () const;
  private:

    evE_LoadPids	*LoadPids;				// Virtual memory residing in TC.
    int32		 NumPids;				// Size of the LoadPids array.
    int32		 TPin;					// Trigger pin. (Tester channel).
    int32		 TriggerOffset;				// Trigger offset from start of pattern.
    tr_float_t		 PhaseOffset;				// Time shift from T0 for the trigger pulse.
    evE_LoadPids	 PidsToProcess[EVE_TC_TPA_BUFF_SIZE];	// Buffer where LoadPids are copied so TPA can see.
    TC_TPA_SyncFlag 	 TCSyncFlag;				// Communication between TC and TPA.
    TC_TPA_SyncFlag 	 TPASyncFlag;				// Communication between TC and TPA.
    ev_SiteNumber	 DisplayableSite;			// To set up ev_PT_pin. 
    int32		 NumPidsProcessed;			// If NumPids > EVE_TC_TPA_BUFF_SIZE, this tells where we are at.
    int32		 VSegmentId;				// VSegmentId to setup trigger for segment.

    ETIC_DECLARATIONS(EVe_ScopeTrigger);
};


#if !TPA

void
evE_ScopeTrigger (EVO_TIPattern *SubPat,                                 
                int t_pin,                                                  
                int trigger_offset,
                tr_float_t PhaseOffset, 
		int vseg_id = EVr_PT_INVALID_VSEGID,
                const ev_MinorId& minor_id = ev_MinorId::NIL,           
                const char *source_file             = __FILE__,                    
                unsigned32 line_num           = __LINE__);

void
scope_trigger(EVO_TIPattern *SubPat,                                                       
		int t_pin,                                            
		int trigger_offset,                        
		tr_float_t PhaseOffset,
	        int vseg_id = EVr_PT_INVALID_VSEGID,
		const ev_MinorId& minor_id = ev_MinorId::NIL,
	const char *source_file	      = __FILE__,
		unsigned32 line_num	      = __LINE__);

#endif//#if !TPA


#endif





