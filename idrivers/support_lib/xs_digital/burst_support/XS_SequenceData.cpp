// *******************************************************************************************************
// XS_SequenceData.cpp
//    X-Series-specific Pattern Exec Support Classes.
//    Extracted from legacy /vobs/src/4gl/class/pattern_exec/Vx6_PatternExec.cxx.
// *******************************************************************************************************


#include <XS_SequenceData.h>
#include "XS_ResourceAllocator.h"

#include <string.h>
#include <stage_dependencies.h>

/* ***************************************************************************** */

const char *XS_AGLaunchToName (XS_AG_launch_type type)
{
    switch (type) {
        case XS_NullLaunch:     return "NullLaunch";
#if ENABLE_AG
    	case XS_AG_JSR:         return "AG_JSR";
    	case XS_AG_JSR_EF:      return "AG_JSR_EF";
    	case XS_AG_JSR_DF:      return "AG_JSR_DF";
    	case XS_AG_LDA:         return "AG_LDA";
    	case XS_AG_LDA_EF:      return "AG_LDA_EF";
    	case XS_AG_LDA_DF:      return "AG_LDA_DF";
    	case XS_AG_RET_JSR:     return "AG_RET_JSR";
    	case XS_AG_LDA_SEAM:    return "AG_LDA_SEAM";
    	case XS_AG_LDA_EF_SEAM: return "AG_LDA_EF_SEAM";
    	case XS_AG_LDA_DF_SEAM: return "AG_LDA_DF_SEAM";
    	case XS_AG_EF_SEAM:     return "AG_EF_SEAM";
    	case XS_AG_DF_SEAM:     return "AG_DF_SEAM";
    	case XS_AG_JMP_TO_SELF: return "AG_JMP_TO_SELF";
    	case XS_LAUNCH_MASK:    return "LAUNCH_MASK";
    	case XS_AG_RPT_EF:      return "AG_RPT_EF";
    	case XS_AG_RPT_DF:      return "AG_RPT_DF";
    	case XS_AG_RPT_ED:      return "AG_RPT_ED";
    	case XS_AG_RPT_DE:      return "AG_RPT_DE";
    	case XS_AG_RPT:         return "AG_RPT";
    	case XS_AG_RPT_NA:      return "AG_RPT_NA";
    	case XS_AG_REPEAT_MASK: return "AG_REPEAT_MASK";
    	case XS_AG_LDA_RET:     return "AG_LDA_RET";
    	case XS_AG_LDA_RET_EF:  return "AG_LDA_RET_EF";
    	case XS_AG_LDA_RET_DF:  return "AG_LDA_RET_DF";
    	case XS_AG_CPM_END:     return "AG_CPM_END";
    	case XS_AG_LDA_RET_END: return "AG_LDA_RET_END";
    	case XS_AG_END_MASK:    return "AG_END_MASK";
	case XS_AG_LC1_DPM:     return "AG_LC1_DPM";
	case XS_AG_LC1_CPM:     return "AG_LC1_CPM";
	case XS_AG_LC2_DPM:     return "AG_LC2_DPM";
	case XS_AG_LC2_CPM:     return "AG_LC2_CPM";
	case XS_AG_LC3_DPM:     return "AG_LC3_DPM";
	case XS_AG_LC3_CPM:     return "AG_LC3_CPM";
	case XS_AG_COND_NZC1:   return "AG_COND_NZC1";
	case XS_AG_COND_NZC2:   return "AG_COND_NZC2";
	case XS_AG_COND_NZC3:   return "AG_COND_NZC3";
	case XS_AG_COND_NZC2_SCAN: return "AG_COND_NZC2_SCAN";
	case XS_AG_COND_NZC3_SCAN: return "AG_COND_NZC3_SCAN";
	case XS_AG_RPT_SCAN:    return "AG_RPT_SCAN";
	case XS_AG_SWCDPM:      return "AG_SWCDPM";
	case XS_AG_SDP_DPM:     return "AG_SDP_DPM";
	case XS_AG_RET_SCAN:    return "AG_RET_SCAN";
	case XS_AG_RET_CPM:     return "AG_RET_CPM";
	case XS_AG_CJMP_DC1_CPM: return "AG_CJMP_DC1_CPM";
	case XS_AG_CJMP_DC1_DPM: return "AG_CJMP_DC1_DPM";
	case XS_AG_CJMP_DC2_CPM: return "AG_CJMP_DC2_CPM";
	case XS_AG_CJMP_DC2_DPM: return "AG_CJMP_DC2_DPM";
	case XS_AG_CJMP_DC3_CPM: return "AG_CJMP_DC3_CPM";
	case XS_AG_CJMP_DC3_DPM: return "AG_CJMP_DC3_DPM";
	case XS_AG_JSR_DPM:     return "AG_JSR_DPM";
// 	case XS_AG_SCANJMP_MASK: return "AG_SCANJMP_MASK";
	case XS_AG_SCAN_MASK:   return "AG_SCAN_MASK";
	case XS_AG_MASK:        return "AG_MASK";
#endif
    	case XS_SQ_MASK:        return "SQ_MASK";
    	case XS_SQ_CPM:         return "SQ_CPM";
    	case XS_SQ_CPM_END:     return "SQ_CPM_END";
    	case XS_SQ_CPMK:        return "SQ_CPMK";
    	case XS_SQ_DPM:         return "SQ_DPM";
    	case XS_SQ_DPM_END:     return "SQ_DPM_END";
    	case XS_SQ_DPMOS:       return "SQ_DPMOS";
    	case XS_SQ_DPMOS_END:   return "SQ_DPMOS_END";
    	case XS_SQ_KAP:         return "SQ_KAP";
    	case XS_SQ_PKAP:	 return "SQ_PKAP";
    	case XS_SQ_ILDA:        return "SQ_ILDA";
        case XS_SQ_PATSEL_DSP:  return "SQ_PATSEL_DSP";
        case XS_SQ_PATSEL_DXS:  return "SQ_PATSEL_DXS";
	default:		 return "Unknown";
    }
}

/* ***************************************************************************** */

XS_SequenceData::
XS_SequenceData () : 
    SeqData (sizeof (XS_AG_load_t)),
    NumData(0),
    NumSeqVecs(0),
    Offset(0),
    SeqPid(0),
    KAPRow(0),
    ActiveKAP(UTLBaseWrapper::InvalidID),
    ExecPolicy(XS_EXEC_AS_BURST),
    StopKATransVec(-1),
    EndRowType(0),
    ExecSetups (sizeof (XS_FX_PatExec_t))
{
    memset(StopLocation, char(-1), sizeof(StopLocation));
    memset(StopPid, char(0), sizeof(StopPid));
}


/* ***************************************************************************** */

XS_SequenceData::
~XS_SequenceData ()
{
    int size = SeqData.LargestDefined () + 1;
    for (int ii = 0; ii < size; ii++)
	SeqData.Zap (ii);
}

/* ***************************************************************************** */

void XS_SequenceData::
SetKAPRow(int index, int trans_vec)
{
    ActiveKAP = UTLBaseWrapper::InvalidID;
    EndRowType = 0;
    KAPRow = 0;
    StopKATransVec = -1;
    if (index > 0) {
        KAPRow = index;
        XS_AG_load_t *seq_entry = GetSeqData(index - 1);
        EndRowType = seq_entry -> GetType();
    }
    else if (index <= -2) {		// indicates a STOP_KA situation
        KAPRow = index;
        XS_AG_load_t *seq_entry = GetSeqData(~index - 1);
        EndRowType = seq_entry -> GetType();
        StopKATransVec = trans_vec;
    }
}

bool XS_SequenceData::
UpdateKAP(unsigned int kap_pat, const UTLDigitalSlice &slice)
{
    if ((kap_pat != ActiveKAP) && (KAPRow != 0)) {
        XS::SliceSegContext scxt(slice);
       
        int pat_row = (KAPRow < -1) ? ~KAPRow - 1 : KAPRow - 1;
        XS_AG_load_t *seq_entry = GetSeqData(pat_row);
        if (kap_pat == UTLBaseWrapper::InvalidID) { 	// disable KAP on SOT
            seq_entry -> SetType(XS_AG_launch_type(EndRowType & XS_SQ_MASK));
            if (StopKATransVec > 0) {
                XS_pattern_label_t *cpm_stop = seq_entry -> GetCPMStop();
                if (cpm_stop != NULL) {
                    cpm_stop -> SetOffset(StopKATransVec - 1);
                }
            }
        }
        else {
            int end_type = EndRowType & XS_SQ_MASK;
            int new_type = EndRowType & ~XS_SQ_MASK;
            switch(end_type) {
                case XS_SQ_CPM_END:
                   new_type |= ((KAPRow < -1) ? XS_SQ_CPM : XS_SQ_CPMK);
                   break; 
                case XS_SQ_DPM_END:
                   new_type |= XS_SQ_DPM;
                   break; 
                case XS_SQ_DPMOS_END:
                   new_type |= XS_SQ_DPMOS;
                   break; 
                default:
                   new_type = EndRowType;
                   break;
            }
            seq_entry -> SetType(XS_AG_launch_type(new_type));
            if (StopKATransVec > 0) {
                XS_pattern_label_t *cpm_stop = seq_entry -> GetCPMStop();
                if (cpm_stop != NULL) {
                    cpm_stop -> SetOffset(StopKATransVec);
                }
            }
        }
        ActiveKAP = kap_pat;
	// Update hardware
        xs_update_sot((int)slice, GetSeqData(), GetSid(), pat_row, GetNumSeqVecs() - pat_row);
        return true;
    }
    return false;
}

/* ***************************************************************************** */

void XS_SequenceData::
Zap ()
{
    int size = SeqData.LargestDefined () + 1;
    for (int ii = 0; ii < size; ii++)
	SeqData.Zap (ii);
    NumData = 0;
    NumSeqVecs = 0;
    Offset = 0;
    ExecPolicy = XS_EXEC_AS_BURST;
    memset(StopPid, char(0), sizeof(StopPid));
    memset(StopLocation, char(-1), sizeof(StopLocation));
}

/* ***************************************************************************** */

void XS_SequenceData::
DebugDump (FILE * file, int indent)
{
    int size = SeqData.LargestDefined () + 1;
    fprintf (file, "%sXS_SequenceData (size: %d, NumData: %d, NumSeqVecs: %d, Offset: %d)\n", 
                EV_NS(BaseSharedObject::Indent(indent)), size, NumData, NumSeqVecs, Offset);
    XS_AG_load_t *array = GetSeqData();
    if (array != NULL) {
        for (int ii = 0; ii < size; ii++) {
            array[ii].DebugDump (file, indent);
        }
    }
    XS_FX_PatExec_t* patExec = GetExecSetup();
    if (patExec)
        patExec->DebugDump(file, indent);
}

/* ***************************************************************************** */
/* XS_AG_load_t class */
/* ***************************************************************************** */

XS_AG_load_t::
XS_AG_load_t () 
{
    Zap();
}

/* ***************************************************************************** */

XS_AG_load_t::
~XS_AG_load_t ()
{
}

/* ***************************************************************************** */

void XS_AG_load_t::
Zap ()
{
    LType = XS_NullLaunch;
    AutoGen.RefVec  = 0;
    AutoGen.NumVecs = 0;
    AutoGen.RepCount1 = 0;
    AutoGen.RepCount2 = 0;
    AutoGen.Operand1.Zap();

    SeqTable.DPMCount = 0;
    SeqTable.CPMStart.Zap();
    SeqTable.CPMStop.Zap();
    SeqTable.DPMStart.Zap();
    SeqTable.DPMStop.Zap();
}

/* ***************************************************************************** */

boolean XS_AG_load_t::
Valid ()
{
    return boolean (LType != XS_NullLaunch);
}

void XS_AG_load_t::
DebugDump (FILE* file, int indent)
{
    indent = indent;
    XS_AG_launch_type type = GetType();

    if (type & XS_SQ_MASK) {
	fprintf (file, "%s  %-15s\n", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(XS_AGLaunchToName(XS_AG_launch_type(type & XS_SQ_MASK))));
	if (type & XS_SQ_PATSEL_MASK)
	    fprintf (file, "%s     Sequence PatSelect: %-15s\n", EV_NS(BaseSharedObject::Indent(indent)), EV_NS(XS_AGLaunchToName(XS_AG_launch_type(type & XS_SQ_PATSEL_MASK))));
	fprintf (file, "%s     CPM Start: ", EV_NS(BaseSharedObject::Indent(indent))); SeqTable.CPMStart.DebugDump(file);
	fprintf (file, "%s     CPM Stop:  ", EV_NS(BaseSharedObject::Indent(indent))); SeqTable.CPMStop.DebugDump(file);
	fprintf (file, "%s     DPM Start: ", EV_NS(BaseSharedObject::Indent(indent))); SeqTable.DPMStart.DebugDump(file);
	fprintf (file, "%s     DPM Stop:  ", EV_NS(BaseSharedObject::Indent(indent))); SeqTable.DPMStop.DebugDump(file);
	fprintf (file, "%s     DPM Count: %d\n", EV_NS(BaseSharedObject::Indent(indent)), GetDPMCount());
    }
#if ENABLE_AG
    else {
	char buff[1024];
	sprintf (buff, " ");
	if (type & XS_AG_REPEAT_MASK)
	    sprintf (buff, "%s%s ", EV_NS(buff), EV_NS(XS_AGLaunchToName(XS_AG_launch_type(type & XS_AG_REPEAT_MASK))));
	if (type & XS_AG_END_MASK)
	    sprintf (buff, "%s%s ", EV_NS(buff), EV_NS(XS_AGLaunchToName(XS_AG_launch_type(type & XS_AG_END_MASK))));
	if (type & XS_LAUNCH_MASK)
	    sprintf (buff, "%s%s ", EV_NS(buff), EV_NS(XS_AGLaunchToName(XS_AG_launch_type(type & XS_LAUNCH_MASK))));
	if (type & XS_AG_SCAN_MASK)
	    sprintf (buff, "%s%s ", EV_NS(buff), EV_NS(XS_AGLaunchToName(XS_AG_launch_type(type & XS_AG_SCAN_MASK))));

	fprintf (file, "%s %-15s RefVec: %3d, NumVecs: %3d, RepCnt1,2: %5d %3d, Operand1: ", EV_NS(BaseSharedObject::Indent(indent)),
		 EV_NS(buff),
		 GetRefVec(), GetNumVecs(),
		 GetRepCount1(), GetRepCount2());
	AutoGen.Operand1.DebugDump(file);
    }
#endif
}

/* ***************************************************************************** */
/* XS_FX_PatExec_t class */
/* ***************************************************************************** */

XS_FX_PatExec_t::
XS_FX_PatExec_t ():
    ControlWord (0),
    ValidFlags (XS_TS_NoAction),
    BooleanBits (XS_TS_ClearAll),
    DSPPins (-1),
    ThreadReloadId (-1)
{
    SequenceStart.Zap();
    SequenceStop.Zap();
    IFailInfo.Zap();
    StopInfo.Zap();
}

/* ***************************************************************************** */

XS_FX_PatExec_t::
~XS_FX_PatExec_t ()
{
}


/* ***************************************************************************** */

void XS_FX_PatExec_t::
SetStatus (XS_TS_ExecFlags_t bits)
{
    ValidFlags = XS_TS_ExecFlags_t (ValidFlags | bits);
}

/* ***************************************************************************** */

void XS_FX_PatExec_t::
SetExecMode (EVP_ExecutionMode mode)
{
    switch (mode) {
	case XS_Execute_evX2:
	    SetStatus (XS_TS_DVMMode);
	    break;
	case XS_Execute_evX4:
	    SetStatus (XS_TS_DVM2Mode);
	    break;
	case XS_Execute_evX6:
	    SetStatus (XS_TS_DVM3Mode);
	    break;
	case XS_Execute_evX8:
	    SetStatus (XS_TS_DVM4Mode);
	    break;
	case XS_ExecuteNormal:
	default:
	    break;
    }
}

/* ***************************************************************************** */

void XS_FX_PatExec_t::
ResetStatus (XS_TS_ExecFlags_t bits)
{
    ValidFlags = XS_TS_ExecFlags_t (ValidFlags & ~bits);
}

/* ***************************************************************************** */

XS_TS_ExecFlags_t XS_FX_PatExec_t::
GetStatus () const
{
    return ValidFlags;
}

/* ***************************************************************************** */

void XS_FX_PatExec_t::
SetBooleanBits (XS_TS_BooleanBits_t bits)
{
    BooleanBits = XS_TS_BooleanBits_t (BooleanBits | bits);
}

/* ***************************************************************************** */

void XS_FX_PatExec_t::
ResetBooleanBits (XS_TS_BooleanBits_t bits)
{
   BooleanBits  = XS_TS_BooleanBits_t (BooleanBits & ~bits);
}

/* ***************************************************************************** */

XS_TS_BooleanBits_t XS_FX_PatExec_t::
GetBooleanBits () const
{
    return BooleanBits;
}

/* ***************************************************************************** */

void XS_FX_PatExec_t::
SetHasDspSendStrIncr ( boolean incr )
{ 
    	if (incr == TRUE)
	    SetBooleanBits (XS_TS_HasDspSendIncStrobes);
	else
	    ResetBooleanBits (XS_TS_HasDspSendIncStrobes);
}




/* ***************************************************************************** */

int *XS_FX_PatExec_t::
GetControlWord ()
{
    return (this != NULL) ? &ControlWord : NULL;
}

/* ***************************************************************************** */

XS_pattern_label_t *XS_FX_PatExec_t::
GetSequenceStart ()
{
    return (this != NULL) ? &SequenceStart : NULL;
}

/* ***************************************************************************** */

XS_pattern_label_t *XS_FX_PatExec_t::
GetSequenceStop ()
{
    return (this != NULL) ? &SequenceStop : NULL;
}

/* ***************************************************************************** */

XS_pattern_label_t *XS_FX_PatExec_t::
GetFailInfo ()
{
    return (this != NULL) ? &IFailInfo : NULL;
}

/* ***************************************************************************** */

XS_pattern_label_t *XS_FX_PatExec_t::
GetStopInfo ()
{
    return (this != NULL) ? &StopInfo : NULL;
}


/* ***************************************************************************** */

int XS_FX_PatExec_t::
GetThreadReloadId () const
{
    return ThreadReloadId;
}

/* ***************************************************************************** */

void XS_FX_PatExec_t::
DebugDump (FILE* file, int indent)
{
    fprintf (file, "%sDebugDump of XS_FX_PatExec_t :\n", EV_NS(ev_Indent(indent)));
    if (GetSequenceStart()->GetType() != XSL_NotDefined) {
	fprintf (file, "%sSequenceStart  : ", EV_NS(ev_Indent(indent + 1)));
	GetSequenceStart()->DebugDump(file);
    }
    if (GetSequenceStart()->GetType() != XSL_NotDefined) {
	fprintf (file, "%sSequenceStop   : ", EV_NS(ev_Indent(indent + 1)));
	GetSequenceStop()->DebugDump(file);
    }
    if (GetFailInfo()->GetType()    != XSL_NotDefined) {
	fprintf (file, "%sFailInfo       : ", EV_NS(ev_Indent(indent + 1)));
	GetFailInfo()->DebugDump(file);
    }
    fprintf (file, "%sControlWord    : 0x%08X\n", EV_NS(ev_Indent(indent + 1)), *GetControlWord ());
    fprintf (file, "%sValidFlags     : 0x%08X\n", EV_NS(ev_Indent(indent + 1)), GetStatus ());
    fprintf (file, "%sBooleanBits    : 0x%08X\n", EV_NS(ev_Indent(indent + 1)), GetBooleanBits ());
    fprintf (file, "%sDSPPins        : %d\n"    , EV_NS(ev_Indent(indent + 1)), DSPPins);
    fprintf (file, "%sThreadReloadId : %d\n"    , EV_NS(ev_Indent(indent + 1)), GetThreadReloadId ());
}

/* ***************************************************************************** */

void XS_FX_PatExec_t::
SetDSPPins (int pins)
{ 
    DSPPins = pins; 
}

