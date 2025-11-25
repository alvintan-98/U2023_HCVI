/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_get_flat.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-10-93   vas   Revised TPA number type
	1-25-95   vas   Revised to use EV_ALLPIN_WRITE macro
       06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
       01-21-99  vas  Added Scope Sync memories (SPR LTXun02199)
       05-22-00  vas  Revised call of ev_PT_get_words() for VX500 (SPR LTXun1606)
       11-17-00  vas  Added APG memory types for TSI500 registers (SPR LTXun14439).
       12-01-00  jcp  Added tsint num for VX500 (LTXun14655).
       05-01-01  eyy  Added EVr_CPM_ACTION for Action Bus (LTXun15842).

   ***************************************************************************** */
#include "rtts_stubs.h"
#include "reg_exceptions.h"

#define EVr_FAST_READ(reg, t_pin) (evReg.Read (reg, t_pin))


int32 
ev_PT_get_flat (tr_tpa_number /*tpa*/, int32 super, int32 pid, int32 mem_type, int32 offset, int32 vec_count, void *vectors, int32 v_size, int32 exec_mode, int32 tsint_num)
{
    RTTS_TRACE9 (EV_PT_GET_FLAT, "ev_PT_get_flat(%d, %d, %d, %d, %d, 0x%X, %d, %d)",
		 super, pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, tsint_num);

    EV_ASSERT2 ((vec_count <= EVr_MAX_PATT_SECTOR),
		"Too many vectors (%d) requested from ev_PT_get_flat() - max = %d",
		vec_count, EVr_MAX_PATT_SECTOR);

    if (pid == EVr_PT_GET_PID) {
	int * buf_ptr = (int *) vectors;
        return (ev_pt_reverse_lookup((ev_PT_patt_types)mem_type, offset, buf_ptr, buf_ptr+1));
    }

    switch (mem_type) {
    case EVr_FLOG:             /* Fail log data */
    case EVr_EFM:
    case EVr_DPM:		       	/* DPM vector data */
    case EVr_PLOG:		       	/* CPM pattern log data */
    case EVr_PLOG_EFM2:		   	/* EFM Phase B pattern log data */
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((mem_type == PatternManagement::GetPidType (pid)),
		    "Wrong pattern type in ev_PT_get_flat() - expect %d - got %d",
		    PatternManagement::GetPidType (pid), mem_type);
	}
	ev_PT_get_vecs ((boolean) super, pid, mem_type, offset, vec_count, (char *) vectors, v_size);
	break;

    case EVr_CPM:		       	/* CPM vector data */
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((mem_type == PatternManagement::GetPidType (pid)),
		    "Wrong pattern type in ev_PT_get_flat() - expect %d - got %d",
		    PatternManagement::GetPidType (pid), mem_type);
	}

	ev_PT_get_vecs ((boolean) super, pid, mem_type, offset, vec_count, (char *) vectors, v_size);
	break;


    case EVr_APG:		       	/* APG vector data */

	break;
      

    case EVr_DPM_WID:		       /* DPM WID pointers */
    case EVr_DPM_INST:		       /* DPM micro instructions */
    case EVr_DPM_SYNC:		       /* DPM Scope Sync */
    case EVr_DPM_VXTRIG:       
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT3 (((PatternManagement::GetPidType (pid) == EVr_DPM) || (PatternManagement::GetPidType (pid) == EVr_EFM)),
		    "Wrong pattern type in ev_PT_load_flat() - expect %d or %d - got %d",
		    EVr_DPM, EVr_EFM, PatternManagement::GetPidType (pid));
	}
	ev_PT_get_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, tsint_num);
	break;
    case EVr_CPM_WID:		       /* CPM WID pointers */
    case EVr_CPM_ACTION:	       /* CPM ACTION */
    case EVr_CPM_DATA:		       /* CPM micro instruction data */
    case EVr_DPACM:				   /* DPM Address data for DS CPM */
    case EVr_CPM_INST:		       /* CPM micro instructions */
    case EVr_APG_CPM:              /* CPM APG micro-instr and start-address */
    case EVr_CPM_SYNC:		       /* CPM Scope Sync */
    case EVr_APG_PERIOD:	        /* Period LTSA APG vector data */
    case EVr_APG_SYNC:		        /* Scope Sync APG vector data */
    case EVr_CPM_VXTRIG:                /*  CPM VxTrigger */
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_CPM),
		    "Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
		    EVr_CPM, PatternManagement::GetPidType (pid));
	}
	ev_PT_get_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, tsint_num);
	break;

    case EVr_PTSSM:		       /* period TSSM data */
    case EVr_PWTM:
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_TSSM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_TSSM, PatternManagement::GetPidType (pid));
	}
	ev_PT_get_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, tsint_num);
	break;

    case EVr_FWCM:		       /* format WCM data */
    case EVr_RWCM:		       /* response WCM data */
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_WCM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_WCM, PatternManagement::GetPidType (pid));
	}
	break;

    case EVr_FTSSM:		       /* format TSSM data */
    case EVr_RTSSM:		       /* response TSSM data */
    case EVr_WTM:
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_TSSM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_TSSM, PatternManagement::GetPidType (pid));
	}
	break;

    case EVr_PSEL:		       /* pattern select data */
    case EVr_EMM:		       /* error mask data */
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_WCM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_WCM, PatternManagement::GetPidType (pid));
	}
	break;

    case EVr_ATTR:		       /* vectors in attribute form */
	break;

    case EVr_PER_MAP:		       /* period map with lookup */
	break;

    case EVr_CPM_LOG:		       /* CPM address log */
    case EVr_DPM_LOG:		       /* DPM address log */
    case EVr_WCS_LOG:		       /* WCM address log */
    case EVr_WCS_LOG_EFM2:		   /* EFM Phase B WCM address log */
    case EVr_FAIL_COUNT:           /* TSEQ fail count memory */
    case EVr_APG_ALOG:             /* APG Log Address memory */
    case EVr_APG_DLOG:             /* APG Log Data memory */
    case EVr_APG_TOP_SCRM:         /* APG Topological scrambler memory */
	case EVr_APG_SHADOW_MEM:	   /* APG Shadow memory */
	ev_PT_get_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, tsint_num);
	break;

    case EVr_APG_INST:		       /* APG micro instructions */
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_APG),
		    "Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
		    EVr_APG, PatternManagement::GetPidType (pid));
	}
	ev_PT_get_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, tsint_num);

    case EVr_WFSRC_SEL:		       /* source select of PATI */
	ev_PT_get_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, tsint_num);

    default:
	break;
    }

    RTTS_TRACE0 (EV_PT_GET_FLAT, "ev_PT_get_flat complete");
    return (EVe_NO_ERROR);
}
