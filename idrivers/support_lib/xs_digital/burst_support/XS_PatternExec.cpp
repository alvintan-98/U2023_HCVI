// *******************************************************************************************************
// XS_PatternExec.cpp
//    X-Series-specific MSDI Model Pattern Exec Support Classes.
//    Ported from legacy /vobs/src/4gl/class/pattern_exec files.
// *******************************************************************************************************

//Description----------------------------------
// This file contains implementation of Evaluate, Allocate, Load, ExecPrep, (PreExec TBD_ASH) and Execute
// for X Series.
//---------------------------------------------

// ---------------------------------------------------------------------------
// Legacy enVision include files
// ---------------------------------------------------------------------------

#ifndef PATTERN_LOAD_H
#include <pattern_load.h>
#endif


#ifdef TPA
#undef TPA
#endif



// The following are required if UTL_CommonPatExec.h is not included, which includes these indirectly
// #include <Multisite.hxx>			// needed for ev_MaxSite declaration
// #include <tester_config.h>			// needed for pin/crate sizes
// #include <tr_reg_bit_values.h>		// needed for register content defines
// #include <tr_error_codes.h>			// needed for EVe_RTTS_ERRORS definitions
// #include <VX6_STAGE3_register_names.h>	// needed for TSSMODE register definition
// #include <rtls_bit_codes.h>			// needed for EVr_NUM_TEST_COUNT_REGS definition

#include "XS_BurstLoader.h"
#include "XS_Plid.h"

#include "XS_PatternExec.h"
#include "XS_ResourceAllocator.h"
#include <XS_CaptureFails.h>
#include "stgcore/licensing/server/InstanceContext.h"

using namespace stgcore::Licensing;

extern int32 XS_PT_cpm_auto(tr_tpa_number vsegid, int32 pid, int32 sid, int32 SidOffset, void *Data, tr_send_block_size DataSize);

#define EVe_ALL_EXEC_OFF        (EVr_AC_STPADD_OFF | \
                                 EVr_AC_STPCNT_OFF | \
                                 EVr_AC_IGNADD_OFF | \
                                 EVr_AC_IGNCNT_OFF | \
                                 EVr_AC_PAUSE_OFF)

/* ***************************************************************************** */
boolean CheckDmsdPatternLabels_ = false;
extern int GetNumUserCycles (EVP_ExecutionMode mode);		// copied from EV_Attr.hxx

#define EVP_SVM_CPM_DIVISOR             1
#define EVP_SVM_CPM_SHIFT_BITS          0
#define EVP_SVM_DPM_DIVISOR             1
#define EVP_SVM_DPM_SHIFT_BITS          0

#define EVP_DVM_CPM_DIVISOR             2
#define EVP_DVM_CPM_SHIFT_BITS          1
#define EVP_DVM_DPM_DIVISOR             1
#define EVP_DVM_DPM_SHIFT_BITS          0


enum EVP_StuffLabelUsage {
    EVP_StuffGenericLabel,
    EVP_StuffStartLabel,
    EVP_StuffStopLabel
};

inline bool xs_InDVMMode(XS_ExecutionMode mode)
{
    return (mode >= XS_Execute_evX2) ? true : false;
}



// *****************************************************************************
//Static helper functions ---------------------------------

static int Get_CPM_SHIFT_BITS (XS_ExecutionMode mode)
{
    if (xs_InDVMMode (mode))
        return (EVP_DVM_CPM_SHIFT_BITS);
    return (EVP_SVM_CPM_SHIFT_BITS);
}

static int Get_DPM_SHIFT_BITS (XS_ExecutionMode mode)
{
    if (xs_InDVMMode (mode)) {
        return (EVP_DVM_DPM_SHIFT_BITS);
    }
    return (EVP_SVM_DPM_SHIFT_BITS);
}

static int
EVP_StuffLabel (unsigned int threadId, XS_ExecutionMode mode, boolean Entry, XS_pattern_label_t *label, const XS_Plid &patLabel, XS_PatternLV *xs_pat,
                boolean checkLabel = false, EVP_StuffLabelUsage LUsage = EVP_StuffGenericLabel)
{
    UTLPatLabelSupport Label;
    UTLBurstExecSupport burst(threadId);

    int shift_bits = 0;
    label -> SetType (XSL_LabelMode);
    label -> SetPid (-1);
    if (patLabel.Valid ()) {
        shift_bits = Get_CPM_SHIFT_BITS (mode);
        int offset = patLabel.GetVectorOffset(); 
        label -> SetPid (patLabel.GetPid ());
        label -> SetOffset (offset);
        label -> SetShiftBits(shift_bits);
        return shift_bits;
    }
    else if (xs_pat != NULL) {
        label -> SetPid (xs_pat->GetPID ());
        if (Entry) {
            label -> SetOffset (0);
            label -> SetShiftBits(0);
        } else {
            UTLPatternContent pat_content = xs_pat->GetPatternContent();
            shift_bits = ((pat_content == XS_DPM_PAT) || (pat_content == UTL_KAP_PAT) || (pat_content == UTL_SCAN_PAT)) ? 
                         Get_DPM_SHIFT_BITS (mode) : Get_CPM_SHIFT_BITS (mode);
            int num_vecs = xs_pat->GetPatternSize ();
            int offset = (num_vecs - 1) >> shift_bits; 
            label -> SetOffset (offset); 
            label -> SetShiftBits(shift_bits);
        }
        return shift_bits;
    }
    return shift_bits;
}

static bool evP_ProcessControlExec (int pid, int seq_start_offs, int seq_stop_offs, XS_FX_PatExec_t * Exec)
{
    if (Exec == NULL)
        return false;
    if (seq_start_offs >= 0) {
    	Exec -> SetStatus (XS_TS_SequenceStartV);
    	XS_pattern_label_t *ExecStart = Exec -> GetSequenceStart ();
    	ExecStart -> SetType (XSL_LabelMode);
    	ExecStart -> SetPid (pid);
    	ExecStart -> SetOffset (seq_start_offs);
    }
    if (seq_stop_offs >= 0) {
    	Exec -> SetStatus (XS_TS_SequenceStopV);
    	XS_pattern_label_t *ExecStop = Exec -> GetSequenceStop ();
    	ExecStop -> SetType (XSL_LabelMode);
    	ExecStop -> SetPid (pid);
    	ExecStop -> SetOffset (seq_stop_offs);
    }
    return true;
}

// ***************************************************************************************
// XS_PatternExecMgr implementation
// ***************************************************************************************

XS_PatternExecMgr *XS_PatternExecMgr::m_instance = NULL;    // static singleton pointer

XS_PatternExecMgr::XS_PatternExecMgr() : m_PatternExecArray(), ActiveExecs()
{
}

XS_PatternExecMgr::~XS_PatternExecMgr()
{
    for(XS_FX_PatternExecArray::iterator iter(m_PatternExecArray.begin()); iter != m_PatternExecArray.end(); ++iter)
        delete iter->second;
    m_PatternExecArray.clear();
    ActiveExecs.clear();
}

// get pointer to singleton
XS_PatternExecMgr * XS_PatternExecMgr::Instance()
{
    if(m_instance == NULL)
        m_instance = new XS_PatternExecMgr();
    return m_instance;
}

// get pointer to PatternExec instance, or create one if missing
XS_FX_PatternExec * XS_PatternExecMgr::GetPatternExec(unsigned int burstId)
{
    XS_FX_PatternExec* pPatExec;
    std::map < int, XS_FX_PatternExec* >::iterator it;
    it=m_PatternExecArray.find(burstId);
    if(it == m_PatternExecArray.end()) {  // if needed, create an instance of XS_PatternExec
        //Requested PatternExec is not in m_PatternExecArray, 
        //so create new XS_FX_PatternExec
        pPatExec = new XS_FX_PatternExec(burstId);
        //and add it to m_PatternExecArray
        m_PatternExecArray[burstId] = pPatExec;
    }
    else {
        //Requested PatternExec is found in m_PatternExecArray,
        //so retrieve it
        pPatExec = it->second;
    }

    return pPatExec;
}

void XS_PatternExecMgr::RemoveExec(int burstId)
{
    std::map<int, XS_FX_PatternExec*>::iterator it1 = m_PatternExecArray.find(burstId);
    if (it1 != m_PatternExecArray.end())
        m_PatternExecArray.erase(it1);
}

XS_FX_PatternExec *XS_PatternExecMgr::GetActivePatternExec() const
{
    int section = UTLRuntimeSupport::GetActiveSection();
    if (section < 0) section = 0;
    if (section < ActiveExecs.size())
        return ActiveExecs[section];
    return NULL;
}

void XS_PatternExecMgr::SetActiveExec(XS_FX_PatternExec *exec)
{
    int section = UTLRuntimeSupport::GetActiveSection();
    if (section < 0) section = 0;
    if (section >= ActiveExecs.size())
        ActiveExecs.resize(section + 1, NULL);
    ActiveExecs[section] = exec;
}

//=============================================================================================
// XS_FX_PatternExec implementation
//=============================================================================================

//constructor
XS_FX_PatternExec::XS_FX_PatternExec(unsigned int burstId) : 
    m_burstId(burstId),
    m_loaderId(UTLBaseWrapper::InvalidID),
    m_SeqDataTableArray(),
    ValidFXPins(false),
    KAPSupportUsed(false),
    StopKAUsed(false),
    KAPId(UTLBaseWrapper::InvalidID),
    execStatus(EVP_Dmsd_AllExecDirty),
    NumOfRegSendBd(0),
    NumOfRegCapBd(0)
{
    memset (RegSendBdArr, 0, sizeof (RegSendBdArr));
    memset (RegCapBdArr,  0, sizeof (RegCapBdArr));
    UTLBurstExecSupport burst(m_burstId);
    m_loaderId = burst.GetLoader().GetID();
}

//destructor
XS_FX_PatternExec::~XS_FX_PatternExec()
{
    std::map<int, XS_FX_SequenceDataTable*>::iterator it;
    for (it = m_SeqDataTableArray.begin(); it != m_SeqDataTableArray.end(); ++it) {
        XS_FX_SequenceDataTable* seq_table = GetSequenceDataTable(it->first);
        delete seq_table; 
    }
    XS_PatternExecMgr::Instance() -> RemoveExec(m_burstId);
}


//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//Evaluate ----------------------------------------------------------------
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

// Evaluate() ----
// Evaluate will recalculate Sequencer for the currently active XS_FX_SequenceDataTable
// if there are changes in burst and/or in modifiers of this burst.
// If there is no change then Evaluate will do nothing.
bool XS_FX_PatternExec::
Evaluate()
{
    bool res = true;
    UTLBurstExecSupport burst(m_burstId);
    XS_BurstLoader* xs_loader = XS_BurstLoaderManager::Instance()->GetBurstLoader(m_loaderId);
    if (xs_loader != NULL)
        xs_loader -> PrepareForBurstExecution(NULL);

    XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable(); 
    //Get Resolve Transaction Count for current Burst
    int trCount = burst.GetResolveTransactionCount();
    //if Resolve Transaction Count count has changed then the current SequenceDataTable has to be re-evaluated
    bool bNeedEvaluate = (trCount == seq_table -> m_TransactionCount) ? false : true;
    
    bNeedEvaluate = CheckKAP(bNeedEvaluate);

    if(bNeedEvaluate) {
        SetExecStatus(EVP_dmsd_ExecStatus_t(EVP_Dmsd_LoadDirty | EVP_Dmsd_AllocationDirty));
        //run Evaluate for all existing Slices
        res = EvaluateSlices(seq_table);
    }
    return res;
}

// EvaluateSlices(...) ----
// EvaluateSlices activates Evaluation for each Slice
bool XS_FX_PatternExec::
EvaluateSlices(XS_FX_SequenceDataTable* seq_table)
{
    UTLBurstExecSupport burst(m_burstId);
    UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        //get pins for current Slice
        UTL::PinML pins = burst.GetPins(*dsIter);
        //If the pins are FX pins then Evaluate Sequencer for current Slice
        if(AreFxPins(pins)) {
            int sliceID = static_cast<int>(*dsIter);
            XS_SequenceData* seq_data = seq_table->GetSeqDataPtr(sliceID);
            UTLDigitalSlice slice = *dsIter;
            if (!EvaluateSlice(seq_data, slice))
                return false;
        }
    }
    return true;
}

bool XS_FX_PatternExec::
EvaluateSlice(XS_SequenceData *seq_data, const UTLDigitalSlice& digSlice)
{
    bool status = true;
    if (seq_data == NULL)
        return false;
    UTLBurstExecSupport burst(m_burstId);
    int dataRatio = digSlice.GetDataRatio();
    
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType patTypeCPM(XS_CPM_PAT, digital_typeid, dataRatio);
    UTLPatternType patTypeDPM(XS_DPM_PAT, digital_typeid, dataRatio);
    
    XS_ExecutionMode exec_mode = GetExecutionMode(digSlice);
    int index = 0;
    int startRow = 0;
    int rows = 0;
	
    if(seq_data -> m_SingleRowExecution < 0) { 		// if not SingleRowExecution mode
        startRow = 0;
        rows = burst.GetNumRows();
    }
    else {
        startRow = seq_data -> m_SingleRowExecution;
        rows = startRow + 1;
    }
    
    int vsegid = (int)digSlice;
    seq_data -> ExecPolicy = XS_EXEC_AS_BURST;
    memset(seq_data -> StopPid, char(0), sizeof(seq_data -> StopPid));
    memset(seq_data -> StopLocation, char (-1), sizeof(seq_data -> StopLocation));
    int stop_ka_row = -1;
    XS_PatternLV *stop_ka_patlv = NULL;
    UTLPatternSupport stop_ka_pat;
    StopKAUsed = false;
    XS_BurstLoader* xs_loader = XS_BurstLoaderManager::Instance()->GetBurstLoader(m_loaderId);
    XS_AG_launch_type pat_select;
    if (xs_loader->ContainsDspSend())
        pat_select = XS_SQ_PATSEL_DSP;
    else
        pat_select = XS_SQ_PATSEL_DXS;
    
    bool hasScanPattern(false);
    for (int burstRow = startRow; burstRow < rows; burstRow++) {
        bool isLastRow = (burstRow == (rows - 1)) ? true : false;
        //Get Start and Stop labels, get start label, if given
        XS_Plid entry_label; //no entry label
        if (burst.GetFlags(burstRow) & UTL_PB_ROW_HAS_ENTRY_LABEL) { //first pattern in burst
            UTLPatLabelSupport entryLabel = burst.GetEntryLabel(burstRow); 
            entry_label = XS_Plid(digSlice, entryLabel);
        }
        ResetExecStatus (EVP_Dmsd_StartLabelDirty);
        
        // get end label, if given
        XS_Plid exit_label; //no exit label
        if (burst.GetFlags(burstRow) & UTL_PB_ROW_HAS_EXIT_LABEL) {
            UTLPatLabelSupport exitLabel = burst.GetExitLabel(burstRow);
            exit_label = XS_Plid(digSlice, exitLabel);
        }
        
        UTLPatternSupport patSupport = burst.GetPattern(burstRow);
        UTLSrcPatVarSupport SrcPatSupport = patSupport.GetSourcePatternVar(digSlice);
        
        //Get pattern type i.e. CPM or DPM or CPM & DPM
        //Is it CPM pattern
        UTLInstrPatVarSupport InstrPatSupport_CPM = patSupport.GetTranslatedPatternVar(digSlice, patTypeCPM);
        UTLPatternType currentPatTypeInstrCPM = InstrPatSupport_CPM.GetPatternType();
        bool bIsCPM = (currentPatTypeInstrCPM.GetPatternContent() == XS_CPM_PAT);
        //Is it DPM pattern
        UTLInstrPatVarSupport InstrPatSupport_DPM = patSupport.GetTranslatedPatternVar(digSlice, patTypeDPM);
        UTLPatternType currentPatTypeInstrDPM = InstrPatSupport_DPM.GetPatternType();
        bool bIsDPM = (currentPatTypeInstrDPM.GetPatternContent() == XS_DPM_PAT) || (currentPatTypeInstrDPM.GetPatternContent() == UTL_SCAN_PAT);
        
        XS_PatternLV* xs_pat = NULL;
        if(bIsCPM) {
            UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, patTypeCPM);
            if (translv.Valid()) {
                xs_pat = XS_PatternLVManager::Instance()->GetPatternLV(translv.GetID());
                if (xs_pat != NULL) {
                    if (xs_pat -> HasStopKA()) {
                        if (isLastRow == false) {
                           EV_String errorStr;
                           errorStr.sprintf("PatternBurst \"%s\", row %d (\"%s\") has STOP_KA microinstruction but is not the last row in the burst.\nEach PatternBurst can have a single pattern with the STOP_KA instruction and that pattern must be the last pattern defined in the PatternBurst.", (const char *)burst.GetName(), burstRow, (const char *)patSupport.GetName());
                           UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                           return false;
                        }
                        else if (stop_ka_row < 0) {
                            stop_ka_row = burstRow;
                            stop_ka_pat = patSupport;
                            stop_ka_patlv = xs_pat;
                            StopKAUsed = true;
                        }
                        else {
                           EV_String errorStr;
                           errorStr.sprintf("More than a single pattern in PatternBurst \"%s\" using the STOP_KA microinstruction.\nA STOP_KA instruction was found on row %d (\"%s\") and row %d (\"%s\").\nEach PatternBurst can have a single pattern with the STOP_KA instruction and that pattern must be the last pattern defined in the PatternBurst.", (const char *)burst.GetName(), stop_ka_row, (const char *)stop_ka_pat.GetName(), burstRow, (const char *)patSupport.GetName());
                           UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                           return false;
                        }
                    }
                    const std::map<int, std::pair<XSStopType, int> > &stop_info = xs_pat -> GetStopInstructions();
                    if (stop_info.size() > 0)
                        seq_data -> ExecPolicy = XS_EXEC_COND_STOP;
                }
            }
        }
        else if(bIsDPM) {
            UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, patTypeDPM);
            if (translv.Valid())
                xs_pat = XS_PatternLVManager::Instance()->GetPatternLV(translv.GetID());
        }

        if (xs_pat == NULL)
            return false;

        if(bIsCPM) {
            XS_AG_load_t *SeqEntry = seq_data->GetSeqData(index);
            if (isLastRow)
                SeqEntry->SetType (XS_AG_launch_type(XS_SQ_CPM_END | pat_select));
            else
                SeqEntry->SetType (XS_AG_launch_type(XS_SQ_CPM | pat_select));
            
            XS_pattern_label_t *cpm_start = SeqEntry->GetCPMStart();
            XS_pattern_label_t *cpm_stop = SeqEntry->GetCPMStop();
            EVP_StuffLabel (m_burstId, exec_mode, true, cpm_start, entry_label, xs_pat, CheckDmsdPatternLabels_, EVP_StuffStartLabel);
            EVP_StuffLabel (m_burstId, exec_mode, false, cpm_stop, exit_label,  xs_pat, CheckDmsdPatternLabels_, EVP_StuffStopLabel );
            if (isLastRow && StopKAUsed && (exit_label.Valid() == false))
                cpm_stop -> SetOffset(cpm_stop ->GetOffset() - 1);		// Remove transition vector if that is the stop condition
            index++;
        }
        else if(bIsDPM) {
            XS_AG_load_t *SeqEntry = seq_data->GetSeqData(index);
            if (xs_pat->IsScanPatternType())
            {
                hasScanPattern = true;
                if (isLastRow)
                    SeqEntry->SetType (XS_AG_launch_type(XS_SQ_DPMOS_END | XS_SQ_PATSEL_DXS));
                else
                    SeqEntry->SetType (XS_AG_launch_type(XS_SQ_DPMOS | XS_SQ_PATSEL_DXS));
            }
            else
            {
                if (isLastRow)
                    SeqEntry->SetType (XS_AG_launch_type(XS_SQ_DPM_END | XS_SQ_PATSEL_DXS));
                else
                    SeqEntry->SetType (XS_AG_launch_type(XS_SQ_DPM | XS_SQ_PATSEL_DXS));
            }
            
            SeqEntry->SetDPMCount (xs_pat->GetPatternCount ());
            XS_pattern_label_t *dpm_start = SeqEntry->GetDPMStart();
            XS_pattern_label_t *dpm_stop = SeqEntry->GetDPMStop();
            EVP_StuffLabel (m_burstId, exec_mode, true, dpm_start, entry_label, xs_pat, CheckDmsdPatternLabels_, EVP_StuffStartLabel);
            EVP_StuffLabel (m_burstId, exec_mode, false, dpm_stop, exit_label,  xs_pat, CheckDmsdPatternLabels_, EVP_StuffStopLabel );
            index++;
        }
        else
            return false; // xs_pat is not CPM nor DPM
    }

    if (KAPSupportUsed) {
        if (StopKAUsed) {		// space needed for transition DPM entry
            int offset = (stop_ka_patlv != NULL) ? (stop_ka_patlv -> GetPatternSize() - 1) / digSlice.GetDataRatio() : -1;
            seq_data -> SetKAPRow(~index, offset);	// needs to point to entry after user pattern, ones complement indicates StopKA
            XS_AG_load_t *SeqEntry = seq_data -> GetSeqData(index);
            SeqEntry->SetType(XS_AG_launch_type(XS_SQ_DPM | pat_select));
            index++;
        }
        else
            seq_data -> SetKAPRow(index);	// needs to point to entry after user pattern
		// if there is any KAP patterns, add the KAP row to all SOTs. This will get filled
		// out properly but the KAP loader.
        XS_AG_load_t *SeqEntry = seq_data -> GetSeqData(index);
        SeqEntry->SetType (XS_AG_launch_type(XS_SQ_PKAP | pat_select));
        index++;
    }
        
    /* Fill in the "look ahead" data for CPM seq table entries */
    for (int current_entry = 0; current_entry < (index - 1); current_entry++) {
        XS_AG_load_t *CurrentSeqEntry = seq_data -> GetSeqData (current_entry);
        if (CurrentSeqEntry != NULL) {
            int32 current_entry_sq_ltype = CurrentSeqEntry -> GetType () & XS_SQ_MASK;
            if ((current_entry_sq_ltype == XS_SQ_CPM) || (current_entry_sq_ltype == XS_SQ_CPMK) || (current_entry_sq_ltype == XS_SQ_CPM_END)) {
                for (int next_entry = current_entry + 1; next_entry < index; next_entry++) {
                    XS_AG_load_t *NextSeqEntry = seq_data -> GetSeqData (next_entry);
                    if (NextSeqEntry != NULL) {
                        int32 next_entry_sq_ltype = NextSeqEntry -> GetType () & XS_SQ_MASK;
                        if ((next_entry_sq_ltype == XS_SQ_DPM) || (next_entry_sq_ltype == XS_SQ_DPM_END) || (next_entry_sq_ltype == XS_SQ_KAP)) {
                            XS_pattern_label_t *current_entry_dpm_start = CurrentSeqEntry -> GetDPMStart ();
                            XS_pattern_label_t *current_entry_dpm_stop = CurrentSeqEntry -> GetDPMStop ();
                            XS_pattern_label_t *next_entry_dpm_start = NextSeqEntry -> GetDPMStart ();
                            XS_pattern_label_t *next_entry_dpm_stop = NextSeqEntry -> GetDPMStop ();
                            if ((current_entry_dpm_start != NULL) && (next_entry_dpm_start != NULL)) {
                                current_entry_dpm_start -> Copy (next_entry_dpm_start);
                            }
                            if ((current_entry_dpm_stop != NULL) && (next_entry_dpm_stop != NULL)) {
                                current_entry_dpm_stop -> Copy (next_entry_dpm_stop);
                            }
                            break;
                        }
                    }
                }
            }
        }
    }

    if(index > 0) {
        seq_data->SetNumData(index);
        seq_data->SetNumSeqVecs(index);
    }
    else
        status = false;

    InstanceContext ctx { InstanceContext::Mode::PerSession };
    if (hasScanPattern && (!UTLRuntimeSupport::TestAndCheckoutLicense("SCAN"))) {
        char errMsg[1000];
        sprintf(errMsg, "Pattern execution of burst \"%s\" contains usage of the SCAN feature, but this tester does not have a SCAN license.\nCannot continue.", (const char *) burst.GetFullName());
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg);
        return false;
    }



    return status;
}

//End of Evaluate ----------------------------------------------------------------

// ***************************************************************************** 
// KAP Support

bool XS_FX_PatternExec::
CheckKAP(bool need_evaluate)
{
    bool ret = need_evaluate;
	// Track the current state of KAP
    UTLBurstExecSupport burst(m_burstId);
    UTL::Pattern kap_pat = burst.GetActiveKAP();
    unsigned int new_kapid = UTLBaseWrapper::InvalidID;
    if (kap_pat.Valid()) {
        if (KAPSupportUsed == false)
            ret = true;		// need to force everyone to rebuild to get the KAP entry into SOT
        KAPSupportUsed = true;
        new_kapid = kap_pat.GetIdentifier();
    }
    if ((ret == false) && (new_kapid != KAPId)) {		// Check to make sure all slices are KAP ready
        XS_FX_SequenceDataTable *seq_table = GetActiveSequenceDataTable();
        if (seq_table != NULL) {
            UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                UTLDigitalSlice slice = *dsIter;
                if (AreFxPins(burst.GetPins(slice))) {
                    XS_SequenceData* seq_data = seq_table -> GetSeqDataPtr((int)slice);
                    if ((seq_data != NULL) && (seq_data -> GetKAPRow() == 0))
                        ret = true;
                }
            }
        }
    }
    KAPId = new_kapid;
    return ret;
}

void XS_FX_PatternExec::
UpdateKAP(XS_SequenceData *seq_data, const UTLDigitalSlice& slice)
{
    if (seq_data != NULL) {
        XS_PatternLV *patlv = GetXS_KAP(slice);
        int kap_row = seq_data -> GetKAPRow();
        if ((patlv != NULL) && (kap_row != 0)) {		// There is a KAP pattern
            XS_ExecutionMode exec_mode = GetExecutionMode(slice);
            int dpm_count = patlv -> GetPatternCount();
            int new_num_vecs = 0;
            int kap_multi = patlv -> FluffKapNumVectors(new_num_vecs);
            if (kap_multi > 1)
               dpm_count *= kap_multi;
            int real_kap_row = (kap_row < 0) ? ~kap_row : kap_row;
            XS_pattern_label_t *dpm_start = NULL;
            XS_pattern_label_t *dpm_stop = NULL;
            XS_AG_load_t *seq_entry = seq_data -> GetSeqData(StopKAUsed ? real_kap_row + 1 : real_kap_row);
            if (seq_entry != NULL) {
                seq_entry -> SetType(XS_AG_launch_type(XS_SQ_KAP | XS_SQ_PATSEL_DXS));
                seq_entry -> SetDPMCount (dpm_count);
                dpm_start = seq_entry -> GetDPMStart();
                EVP_StuffLabel(m_burstId, exec_mode, true, dpm_start, XS_Plid(), patlv);		// EVP_StuffLabel deals with KAP fluff
                dpm_stop = seq_entry -> GetDPMStop();
                EVP_StuffLabel(m_burstId, exec_mode, false, dpm_stop, XS_Plid(), patlv, FALSE);	// EVP_StuffLabel deals with KAP fluff
            }
		// Check for CPM pattern and update with CPMK info as needed
            XS_AG_load_t *seq_entry_prev = seq_data -> GetSeqData(real_kap_row - 1);
            if (seq_entry_prev != NULL) { 
                int seq_type = seq_entry_prev -> GetType() & XS_SQ_MASK;
                if ((seq_type == XS_SQ_CPM_END) || (seq_type == XS_SQ_CPMK)) {
                    dpm_start = seq_entry_prev -> GetDPMStart();
                    EVP_StuffLabel(m_burstId, exec_mode, true, dpm_start, XS_Plid(), patlv);
                    if (StopKAUsed)
                        dpm_start -> SetOffset(dpm_start -> GetOffset() + slice.GetDataRatio());
                    dpm_stop = seq_entry_prev -> GetDPMStop();
                    EVP_StuffLabel(m_burstId, exec_mode, false, dpm_stop, XS_Plid(), patlv, FALSE);
                    if (StopKAUsed) {		// update transition DPM entry
                       seq_entry = seq_data -> GetSeqData(real_kap_row);
                       if (seq_entry != NULL) {
                           seq_entry -> SetType(XS_AG_launch_type(XS_SQ_DPM | XS_SQ_PATSEL_DXS));
                           seq_entry -> SetDPMCount (dpm_count - 1);
                           dpm_start = seq_entry -> GetDPMStart();
                           EVP_StuffLabel(m_burstId, exec_mode, true, dpm_start, XS_Plid(), patlv);
                           dpm_start -> SetOffset(dpm_start -> GetOffset() + slice.GetDataRatio());
                           dpm_stop = seq_entry -> GetDPMStop();
                           EVP_StuffLabel(m_burstId, exec_mode, false, dpm_stop, XS_Plid(), patlv, FALSE);
                        }
                    }
                }
            }
        }
        seq_data -> UpdateKAP(KAPId, slice);		// This will modify the end instruction and load update into hardware
    }
}

//Allocate ----------------------------------------------------------------
bool XS_FX_PatternExec::
Allocate()
{
UTLBurstExecSupport burst(m_burstId);

    bool res = true;

    XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
    int trCount = burst.GetResolveTransactionCount();
    if (trCount == seq_table->m_TransactionCount) 
        return res;

    res = AllocateSlices(seq_table);

    return res;
}

bool XS_FX_PatternExec::
AllocateSlices(XS_FX_SequenceDataTable* seq_table)
{
    if (!(GetExecStatus() & EVP_Dmsd_AllocationDirty))
         return true;

    UTLBurstExecSupport burst(m_burstId);
    UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();
    
    ValidFXPins = false;
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTL::PinML pins = burst.GetPins(*dsIter);
        if (AreFxPins(pins)) {
            int sliceID = static_cast<int>(*dsIter);
            XS_SequenceData* seq_data = seq_table->GetSeqDataPtr(sliceID);
            AllocateSlice(seq_data, *dsIter);
            ValidFXPins = true;
        }
    }
    ResetExecStatus (EVP_Dmsd_AllocationDirty);
    return true;
}

bool XS_FX_PatternExec::
AllocateSlice (XS_SequenceData *seq_data, const UTLDigitalSlice& digSlice)
{
    XS::SliceSegContext scxt(digSlice);		// This will setup SEGEN to the correct values

    bool status = true;
    UTLBurstExecSupport burst(m_burstId);
    
    XS_ExecutionMode exec_mode = GetExecutionMode(digSlice);
    int sliceID = static_cast<int>(digSlice);

    int seq_locs = seq_data->GetNumData()+2;  // allocate seq_locs locations for the sequence table (pattern(s), opt. dpm, kap)
    int old_sid = seq_data->GetSid();

    int new_sid = evP_DmsdProcessPattID (digSlice, exec_mode, old_sid, seq_locs, EVr_LOAD_SEQTABLE);
    seq_data->SetSid(new_sid);
    if (!((new_sid > 0) && (new_sid < EVe_RTTS_ERRORS)))
        status = false;
    return status;
}

//End of Allocate ----------------------------------------------------------------

//Load ----------------------------------------------------------------
bool XS_FX_PatternExec::Load()
{
    bool status = true;
    XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
    status = LoadSlices(seq_table);
    if (status)
        ResetExecStatus (EVP_Dmsd_LoadDirty);
    return status;
}

bool XS_FX_PatternExec::
LoadSlices(XS_FX_SequenceDataTable* seq_table)
{
    UTLBurstExecSupport burst(m_burstId);
    bool status = true;

    UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTL::PinML pins = burst.GetPins(*dsIter);
        if(AreFxPins(pins)) {
            int sliceID = static_cast<int>(*dsIter);
            XS_SequenceData* seq_data = seq_table->GetSeqDataPtr(sliceID);
            
            UTLDigitalSlice slice = *dsIter;
            
            status = LoadSlice(seq_data, slice);
            if(!status)
                break;
        }
    }
    return status;
}

bool XS_FX_PatternExec::
LoadSlice (XS_SequenceData *seq_data, const UTLDigitalSlice& digSlice)
{
    XS::SliceSegContext scxt(digSlice);		// This will setup SEGEN to the correct values
    
    bool status = true;

    if (1) { //TBD ASH: maybe this should be moved to LoadSlices ?????
//        status = LoadKATransitionVector (digSlice);
        ResetExecStatus (EVP_Dmsd_KeepAliveTransDirty);
    }
    if (status && !LoadSequenceTable (seq_data, digSlice))
        status = false;
    if (status && !LoadExecutionData (seq_data, digSlice))
        status = false;
    return status;
}

void XS_FX_PatternExec::
ResolveStop(XS_FX_SequenceDataTable *seq_table, const UTLDigitalSlice& slice)
{
    XS_SequenceData *seq_data = (seq_table != NULL) ? seq_table -> GetSeqDataPtr((int)slice) : NULL;
    if ((seq_data != NULL) && (seq_data -> ExecPolicy != XS_EXEC_AS_BURST)) {
        UTLBurstExecSupport burst(m_burstId);
        seq_data -> ExecPolicy = XS_EXEC_COND_STOP;
        UTL::Pattern pat;
        unsigned int cycles = 0;
        int vec = -1;
        bool stat = burst.SimulateExecution(slice, seq_table -> m_SingleRowExecution, cycles, pat, vec);
        if (stat && pat.Valid()) {
            UTLPatternSupport patSupport(pat.GetIdentifier());
            XS_PatternLV *xs_pat = XS_PatternLVManager::Instance()->GetPatternLV(patSupport, XS_CPM_PAT, slice);
            if (xs_pat != NULL) {
                const std::map<int, std::pair<XSStopType, int> > &stop_info = xs_pat -> GetStopInstructions();
                auto it1 = stop_info.find(vec);
                if (it1 != stop_info.end()) {
                    seq_data -> ExecPolicy = XS_EXEC_HAS_STOP;
                    seq_data -> StopPid[it1 -> second.first] = xs_pat -> GetPID();
                    seq_data -> StopLocation[it1 -> second.first] = it1 -> second.second;
                }
            }
        }
        else {		// non deterministic stop
            std::vector<XS_PatternLV *> exec_cpms;
            std::vector<UTLPatLabelSupport> entry_labs;
            std::vector<UTLPatLabelSupport> exit_labs;
            std::set<XS_PatternLV *> ref_cpms;
            int nrows = burst.GetNumRows();
            for (int row = 0; row < nrows; row++) {
                UTL_PB_ROW_STATUS_FLAGS flags = burst.GetFlags(row);    
                if ((flags & UTL_PB_ROW_HAS_PATTERN) && (flags & UTL_PB_ROW_HAS_REF_PATTERN)) {
                    UTLPatternSupport row_pat = burst.GetPattern(row);
                    XS_PatternLV *xs_pat = XS_PatternLVManager::Instance()->GetPatternLV(row_pat, XS_CPM_PAT, slice);
                    if ((xs_pat != NULL) && (xs_pat -> GetStopInstructions().size() > 0))
                        ref_cpms.insert(xs_pat);
                }
                else if (flags & (UTL_PB_ROW_START_LAUNCH | UTL_PB_ROW_END_LAUNCH | UTL_PB_ROW_CONTIG_ROW)) {
                    UTLPatternSupport row_pat = burst.GetPattern(row);
                    XS_PatternLV *xs_pat = XS_PatternLVManager::Instance()->GetPatternLV(row_pat, XS_CPM_PAT, slice);
                    if ((xs_pat != NULL) && (xs_pat -> GetStopInstructions().size() > 0)) {
                        exec_cpms.push_back(xs_pat);
                        UTLPatLabelSupport entry, exit;
                        if (flags & UTL_PB_ROW_HAS_ENTRY_LABEL)
                            entry = burst.GetEntryLabel(row);
                        entry_labs.push_back(entry);
                        if (flags & UTL_PB_ROW_HAS_EXIT_LABEL)
                            exit = burst.GetExitLabel(row);
                        exit_labs.push_back(exit);
                    }
                }
            }
            std::vector<int> stop_pids(XS_STOP_NONE, -2), stop_locs(XS_STOP_NONE, -2);
            int ii;
            for (ii = 0; ii < exec_cpms.size(); ii++) {
		// The FindStops method will look for a single instance of stop for each type. If it finds more than one instance
		// it will change the pid = 0 and the stop_loc to -1 which means the datalog stop will be incorrect which is the
		// least of the evils. If you are given an SPR to fix this I suggest you talk to a senior PWT engineer. Re-execution
		// of these type of patterns can lead to hangs due to user intevention. The assumption is that datalogging fails is
		// more important than the stop location. If that is proven incorrect for non deterministic patterns then the solution
		// is to run these type patterns in NFOM (non fail only mode) and give up on datalogging fails.
                if (exec_cpms[ii] != NULL)
                    exec_cpms[ii] -> FindStops(slice, entry_labs[ii], exit_labs[ii], ref_cpms, stop_pids, stop_locs);
            }
            for (ii = 0; ii < XS_STOP_NONE; ii++) {
                if (stop_locs[ii] >= 0) {
                    seq_data -> StopPid[ii] = stop_pids[ii];
                    seq_data -> StopLocation[ii] = stop_locs[ii];
                }
            }
        }
    }
}

//End of Load ----------------------------------------------------------------

//ExecPrep ----------------------------------------------------------------
bool XS_FX_PatternExec::
ExecPrep()
{
    boolean status = true;
    
    if (Evaluate () == false)          // Interprete the threads on this pattern sequence to be executed.
        status = false;
    if (status && (GetExecStatus () & EVP_Dmsd_AllocationDirty)) {
        if (Allocate () == false) {             // Allocate auto gen or dpm auto patterns (if required)
            status = false;
        }
    }
    if (status && (GetExecStatus () & EVP_Dmsd_LoadDirty)) {
        if (Load () == false) {                 // Load auto gen or dpm auto patterns.
            status = false;
        }
    }
    if (status && (GetExecStatus () & EVP_Dmsd_RegSendCapDirty)) {
//+         if (ResolveRegSendCapBds () == false) {
//+             status = false;
//+         }
    }
    
    if (status) {
        UTLBurstExecSupport burst(m_burstId);
        int trCount = burst.GetResolveTransactionCount();
		// Update KAP as needed
        XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
        if (seq_table != NULL) {
            seq_table -> m_TransactionCount = trCount; //update Transaction Count value
            UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                UTLDigitalSlice slice = *dsIter;
                if (AreFxPins(burst.GetPins(slice))) {
                    ResolveStop(seq_table, slice);
                    XS_SequenceData* seq_data = seq_table -> GetSeqDataPtr((int)slice);
                    if ((seq_data != NULL) && (seq_data -> GetActiveKAP() != KAPId))
                        UpdateKAP(seq_data, slice);
                }
            }
        }
    }
    else
        SetExecStatus(EVP_Dmsd_NeedsExecPrep);
    return status;
    
}


void XS_FX_PatternExec::SetJSRISingle(unsigned int jsriLabelId, std::vector<int> &sites)
{
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    if (jsriLabelId == -1) {
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::stringstream errMsg;
            errMsg << "Attempt to execute pattern burst \"" << (const char *)(ActBurstSupport.GetFullName()) << "\""  
                   << " which has JSRI or CJSRI micro-instructions without first calling DIGITAL.SetJSRIAddress(Label)";
            UTL_ReportExtValidationError(errMsg.str().c_str());
        }
        return;
    }
    UTLDigitalSlice slice = ActBurstSupport.GetReferenceSlice();
    XS_Plid xsPlid(slice, jsriLabelId);
    int pid = xsPlid.GetPid();
    XS_PatternLV* xsPatLV = XS_PatternLVManager::Instance()->GetPatternPid(pid);
    if (xsPatLV != NULL) {
        int patLoadAddr = xsPatLV->GetPhysicalAddr();
        XS_ExecutionMode execMode = (XS_ExecutionMode) (GlobalAllocator::GetPidExecMode(pid));
        if (execMode != XS_ExecuteNormal)
            patLoadAddr >>= 1;
        int labelOffset = xsPlid.GetVectorOffset();
        int jsriAddr = patLoadAddr + labelOffset;

        if (sites.empty())		// indicates non HWMS
            evReg.Write (IGJSRI, 0, jsriAddr);
        else {
            for (int ii = 0; ii < sites.size(); ii++) {
                XS::SliceSegContext xseg(slice, (SITE)sites[ii]);
                evReg.Write (IGJSRI, 0, jsriAddr);
            }
        }
    }
    else  {
        std::stringstream errMsg;
        errMsg << "Internal error in XS_FX_PatternExec::SetJSRISingle: Unable to get XS_PatternLV object";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

void XS_FX_PatternExec::SetJSRI()
{
    UTLBurstExecSupport burst(m_burstId);
    if(burst.HasJSRIUsage() == false)
        return;
    bool hasHardwareMultisite(burst.HasHardwareMultisite());
    if (!hasHardwareMultisite && !burst.IsSingleValueJSRI()) {
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::stringstream errMsg;
            errMsg << "Attempt to execute Pattern burst \"" << (const char *)(burst.GetFullName()) << "\""
                   << " in non-PerSite mode after calling DIGITAL.SetJSRIAddress(label) with a label that has different values for active sites.";
            UTL_ReportExtValidationError(errMsg.str().c_str());
        }
        return;
    }
    if (hasHardwareMultisite == false) {
        // Same value across allsites
        std::vector<int> site_arr;
        SetJSRISingle((unsigned int)burst.GetJSRILabelId(), site_arr);
    } 
    else {
        // group all sites with same labelId
        std::map<unsigned int, std::vector<int> > sort;
        int nsites;
        const SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
        for (int ii = 0; ii < nsites; ii++) {
            unsigned int jsriLabelId((unsigned int)burst.GetJSRILabelId(sites[ii]));
            sort[jsriLabelId].push_back(sites[ii]);
        }
        for (auto itr(sort.begin()), etr(sort.end()); itr != etr; ++itr) {
            SetJSRISingle(itr -> first, itr -> second);
        }
    }
}
//End of ExecPrep ----------------------------------------------------------------

//UDIG_StartBurst ------------------------------
#define EVr_IGN_CNT_BIT     (EVr_AC_IGNCNT_ON & (~EVr_AC_IGNCNT_OFF))
#define EVr_IGN_ADD_BIT     (EVr_AC_IGNADD_ON & (~EVr_AC_IGNADD_OFF))
#define EVr_IGN_ADDCNT      (EVr_IGN_CNT_BIT | EVr_IGN_ADD_BIT)

// ***************************************************************************** 

static bool xs_RunBurst(int burstId, XS_TS_ExecMode ExecMode, XS_FX_PatternBurstStruct &ExecObj, TMResultM  &result, XS_ExecPhase phase, bool disable_dlog)
{
    bool status = true;
    UTLBurstExecSupport burst(burstId);
    if (burst.Valid() == false)
        return false;
    int dlog_count = disable_dlog ? 0 : burst.GetActiveDatalogSize();
    XS_ScanDatalogFails *scan_datalog = ((dlog_count > 0) && (burst.GetActiveDatalogMode() == DIGITAL_COLLECT_SCAN)) ? new XS_ScanDatalogFails() : NULL;
    EVe_TestPatternsResult Returns;

    if ((phase == XS_EXEC_PHASE_1) || (phase == XS_EXEC_ALL_PHASES)) {
        ExecObj.ExecPrep();
            // wait for any delays requested by other instrument drivers before starting the burst
        static UTL_DELAY_MANAGER*  delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
        delayMgr->WaitForSystem();
        if (scan_datalog != NULL)
            scan_datalog -> Setup();
        status &= ExecObj.TSPatternExecExecute(burstId, ExecMode, dlog_count, &Returns, 0, XS_EXEC_PHASE_1); 
    } 
    if ((phase == XS_EXEC_PHASE_3) || (phase == XS_EXEC_ALL_PHASES)) {
        status &= ExecObj.TSPatternExecWait(burstId, ExecMode, dlog_count, &Returns, XS_EXEC_PHASE_3); 
        if (scan_datalog != NULL)
            scan_datalog -> Execute();
    }

    result = TM_NOTEST;
    boolean *Results = ExecObj.GetResults();
    if (Results != NULL) {
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter) {
            int site = *iter;
            if ((phase == XS_EXEC_PHASE_3) || (phase == XS_EXEC_ALL_PHASES)) {
                if ((Returns.fail_word[site] != XS_PATTERN_EXECUTION_PASS) && (Returns.fail_word[site] != XS_PATTERN_IN_CONTINUOUS_MODE)) {
                    Results[site] = FALSE;
                    if (Returns.fail_word[site] == XS_PATTERN_EXECUTION_TIMEOUT)
                        result[*iter] = TM_TIMEOUT;
                    else
                        result[*iter] = TM_FAIL;
                }
                else if ( Returns.fail_word[site] == XS_PATTERN_IN_CONTINUOUS_MODE) {
                    Results[site] = TRUE;
                    result[*iter] = TM_NOTEST;
                }
                else {
                    Results[site] = TRUE;
                    result[*iter] = TM_PASS;
                }
            }
        }
    }
    if (scan_datalog != NULL)
        delete scan_datalog;
    return status;
}

//Execute ----------------------------------------------------------------
bool XS_FX_PatternExec::
Execute (XS_TS_ExecMode PatExecMode, double timeout, TMResultM& BurstResult, XS_ExecPhase phase, bool disable_dlog)
{
    bool status = true;
    XS_FX_PatternBurstStruct ExecObj;
    ExecObj.SetTimeout(timeout);

    if ((phase == XS_EXEC_PHASE_1) || (phase == XS_EXEC_ALL_PHASES)) {
        if (ExecPrep () == false)			
	    return false;
        XS_BurstLoader* burst_loader = XS_BurstLoaderManager::Instance()->GetBurstLoader(m_loaderId);
        XS_PatternLV *kap_pat = NULL;
        burst_loader -> PrepareForBurstExecution(kap_pat);
        XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
        status &= ExecuteSlices(PatExecMode, ExecObj, seq_table);
        
    }
    if (ValidFXPins == false) {
        BurstResult = TM_NOTEST;
        return true;
    }

    if ((phase == XS_EXEC_PHASE_1) || (phase == XS_EXEC_ALL_PHASES)) {
        SetJSRI();
    }
    xs_RunBurst(m_burstId, PatExecMode, ExecObj, BurstResult, phase, disable_dlog);

    return status;
}

bool XS_FX_PatternExec::
Execute (XS_TS_ExecMode PatExecMode, XS_FX_PatternBurstStruct &ExecObj, XS_ExecPhase phase, bool disable_dlog)
{
    bool status = true;
    if (ExecObj.ForcedFail() == TRUE) {
        ExecObj.ResetResults();
        return false;
    }
    if ((phase == XS_EXEC_PHASE_1) || (phase == XS_EXEC_ALL_PHASES)) {
        if (ExecPrep () == false)			
	    return false;
        XS_BurstLoader* burst_loader = XS_BurstLoaderManager::Instance()->GetBurstLoader(m_loaderId);
        XS_PatternLV *kap_pat = NULL;
        burst_loader -> PrepareForBurstExecution(kap_pat);
        XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
        status &= ExecuteSlices(PatExecMode, ExecObj, seq_table);
    }
    if (ValidFXPins == false) {
        ExecObj.ResetResults();
        return true;
    }

    if ((phase == XS_EXEC_PHASE_1) || (phase == XS_EXEC_ALL_PHASES)) {
        SetJSRI();
    }
    TMResultM BurstResult;
    xs_RunBurst(m_burstId, PatExecMode, ExecObj, BurstResult, phase, disable_dlog);

    return status;
}

bool XS_FX_PatternExec::
ExecuteSlices (XS_TS_ExecMode PatExecMode, XS_FX_PatternBurstStruct &test_pat_info, XS_FX_SequenceDataTable* seq_table)
{
    UTLBurstExecSupport burst(m_burstId);
    bool status = true;

    bool hwms_mode = burst.HasHardwareMultisite();
    XS::ResAllocatorManager::instance() -> EnableHWMS(hwms_mode);
    UTLDigitalSliceIter dsIter = burst.GetDigitalSliceIter();
    XS_PatternExecMgr::Instance() -> SetActiveExec(this);
    
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTL::PinML pins = burst.GetPins(*dsIter);
        if(AreFxPins(pins))
        {
            int sliceID = static_cast<int>(*dsIter);
            XS_SequenceData* seq_data = seq_table->GetSeqDataPtr(sliceID);
            
            UTLDigitalSlice slice = *dsIter;
            
            status = ExecuteSlice(PatExecMode, test_pat_info, seq_data, slice);
            if(!status)
                break;
        }
    }
    return status;
}

bool XS_FX_PatternExec::
ExecuteSlice (XS_TS_ExecMode PatExecMode, XS_FX_PatternBurstStruct &test_pat_info, XS_SequenceData *seq_data, const UTLDigitalSlice& digSlice)
{
    XS::SliceSegContext scxt(digSlice);		// This will setup SEGEN to the correct values
    UTLBurstExecSupport burst(m_burstId);
	
    int DatalogCount = burst.GetActiveDatalogSize();
    boolean *status = test_pat_info.GetResults();
    int32 site;

    // Check whether or not in Keep Alive Mode. If yes, check whether the execmode is changed or not.
    // Also update the cache for KAModeRunCache & CurrentExecMode.
    bool keep_alive_violation = false;
    
    XS_ExecutionMode exec_mode = GetExecutionMode(digSlice);
    bool DvmExecMode = xs_InDVMMode (exec_mode);
	
// Mark HELP - need to test that SMV to evX2 switch does not happen during KAP.

    StuffAdjustedExec(test_pat_info.GetExecObj(digSlice), digSlice);

    // Check RegSend/Cap 32-bit mode DVM execution error condition.
    bool dvm_32_bit_error = false;
#if 0
    if (DvmExecMode == true) {
        // Check the bit mode of RegSend/Cap board in RunTime system as 32-bit DVM execution not allowed.
        int16 OffendingBoards [MAX_CPM_BOARDS];
        int num_boards_with_violations;
        if (NumOfRegSendBd > 0) {  // RegSend
            num_boards_with_violations = burstSupport.CheckSendFor32BitDVMViolation (NumOfRegSendBd, RegSendBdArr, OffendingBoards);
            if (num_boards_with_violations > 0) {
                const char* thread_name = (const char*) (burst.GetName());
                for (int idx0 = 0; idx0 < num_boards_with_violations; idx0++) {
                    const char *regsend_wavename = burstSupport.GetRegSendWaveName (OffendingBoards [idx0]);
                    EV_String errorStr;
                    errorStr.sprintf ("Unable to burst evX2 pattern \"%s\".  The FX2 digital option, in 32 channel mode, has limited RegSend and Capture capability for evX2 pattern executions. Per group of 8 tester channels (i.e. 0-3, 512-515) only 4 channels support RegSend and Capture operations in evX2 mode. The pins specified for the following waveform(s) violate this rule:\n\nRegSend waveform \"%s\"  Board number \"%d\"",
                                      thread_name, regsend_wavename, OffendingBoards [idx0]);
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
                dvm_32_bit_error = true;
            }
        }
        if (NumOfRegCapBd > 0) {  // RegCap
            num_boards_with_violations = burstSupport.CheckCapFor32BitDVMViolation (NumOfRegCapBd, RegCapBdArr, OffendingBoards);
            if (num_boards_with_violations > 0) {
                const char* thread_name = (const char*) (burst.GetName());
                for (int idx1 = 0; idx1 < num_boards_with_violations; idx1++) {
                    const char *regcap_wavename = burstSupport.GetRegCapWaveName (OffendingBoards [idx1]);
                    EV_String errorStr;
                    errorStr.sprintf ("Unable to burst evX2 pattern \"%s\".  The FX2 digital option, in 32 channel mode, has limited RegSend and Capture capability for evX2 pattern executions. Per group of 8 tester channels (i.e. 0-3, 512-515) only 4 channels support RegSend and Capture operations in evX2 mode. The pins specified for the following waveform(s) violate this rule:\n\nCapture waveform \"%s\"  Board number \"%d\"",
                                      thread_name, regcap_wavename, OffendingBoards [idx1]);
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
                dvm_32_bit_error = true;
            }
        }
        // Mark all sites as failed
        if (dvm_32_bit_error == true) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                status[*siteItr] = false;  // And not run the test.
            }
            return false;
        }
    }
#endif

    test_pat_info.SetExecMode (PatExecMode);

    switch (PatExecMode) {
        case XS_TS_ExecPreload:         // Used to generate stored states 
        case XS_TS_ExecLastPF:          // Repeat the last execution 
        case XS_TS_ExecLastFull:        // Repeat the last execution and process datalog info 
        case XS_TS_ExecPF:              // Do execution and return Pass / Fail status 
        case XS_TS_ExecFull:            // Do execution and process datalog info 
        case XS_TS_DatalogOnly:         // Don't do execute but process datalog info 
        case XS_TS_ExecOnly:            // Only do execution - no results 
        case XS_TS_ExecOnlyOF:          // Only do execution - overide fails 
        case XS_TS_ExecNoPolling:       // Start a pattern and return control right away 
        case XS_TS_ContinuousPF:        // Test pattern continue in Pass / Fail mode 
        case XS_TS_ContinuousFull:      // Test pattern continue in datalog mode 
        case XS_TS_ExecFullCONT:        // Do MSDI execution, continue at fail, and process datalog 
        case XS_TS_ExecFullSOF:         // Do MSDI execution, stop at fail, and process datalog 
            break;
        default:
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                status[*siteItr] = false;
            return false;
            break;
    }

    return true;
}
//End of Execute ----------------------------------------------------------------

/* ***************************************************************************** */

bool XS_FX_PatternExec::
LoadSequenceTable (XS_SequenceData *seq_data, const UTLDigitalSlice& digSlice)
{

    int status = true;
//+     if (!(GetExecSetupStatus() & EVP_Dmsd_SetupSequenceDirty))
    if (0)
        return status;

    XS_FX_SequenceDataTable* table = GetActiveSequenceDataTable();
    if (table == NULL) 
        return false;

    // Download the sequence table setup for Default Mode
    if (seq_data == NULL)
        return false;
    seq_data->Zap();

    /* Process the Default thread execution */
    if (EvaluateSlice (seq_data, digSlice) == false)
        status = false;

    int num_data = seq_data->GetNumData();
    int num_bytes = num_data * sizeof (XS_AG_load_t);

//    int32 *DataArray = new int32[(num_data * (sizeof(XS_AG_load_t)/sizeof(int32)))+1];
//    tr_assert (DataArray != NULL);
//    memcpy ((char*)DataArray, (char*)seq_data->GetSeqData(), num_bytes);
//    void *ldata = DataArray;
    void *ldata = seq_data -> GetSeqData();
    int SidOffset = 0;

    XS::SliceSegContext scxt(digSlice);		// This will setup SEGEN to the correct values

    XS_BurstLoader* burst_loader = XS_BurstLoaderManager::Instance()->GetBurstLoader(m_loaderId);
    if (burst_loader != NULL)
        burst_loader -> PrepareForBurstExecution(NULL);

    while (num_data > 0) {
        int current_transfer_num_data = num_data;
        int current_transfer_num_bytes = current_transfer_num_data * sizeof (XS_AG_load_t);

        int num_vecs = XS_PT_cpm_auto ((int)digSlice,  -1, seq_data->GetSid(), SidOffset, ldata, current_transfer_num_bytes);
        num_data -= current_transfer_num_data;
        SidOffset += current_transfer_num_data;
        ldata = ((char *)ldata) + current_transfer_num_bytes;
    }
//    delete[] DataArray;

    ResetExecSetupStatus(EVP_Dmsd_SetupSequenceDirty);
    // set execution dirty since sequence table has changed
    SetExecSetupStatus (EVP_Dmsd_SetupExecutionDirty);

    return status;
}

int32 XS_PT_exec_load(tr_tpa_number /* tpa */, int32 ThreadId, int32 VSegmentId, int32 ExecMode, int32 FirstExecSetup, int32 TotalExecSetup, int32 CurrentStartingExecSetup, void *PatternExecSetups, tr_send_block_size PatternExecSetupsSize);

bool XS_FX_PatternExec::
LoadExecutionData (XS_SequenceData *seq_data, const UTLDigitalSlice& digSlice)
{
    int status = true;
    UTLBurstExecSupport burst(m_burstId);

    if (!(GetExecSetupStatus() & EVP_Dmsd_SetupExecutionDirty))
        return status;

    int threadReload_id = -1;
    UTLBurstLoaderSupport loader(burst.GetLoader()); //ASH TBD: only if there exist any CPM pattern
    if(loader.Valid())
        threadReload_id =loader.GetID();
    
    if(threadReload_id == -1)
        return false;
    
    XS_ExecutionMode exec_mode = GetExecutionMode(digSlice);
    
    // Download the sequence table setup for Default Mode

    if (seq_data == NULL)
        return false;

    int num_data = seq_data->GetNumData();
    int offset = seq_data->GetOffset();
    int end_offset = offset + (((num_data-1) >= 0) ? (num_data-1) : 0);

    if (ProcessTriggerAndIFail (seq_data, digSlice) == false)
        status = false;

    XS_FX_PatExec_t *TSExec = GetExecSetup (digSlice);
    if ((status == true) && (evP_ProcessControlExec (seq_data->GetSid(), offset*4, end_offset*4, TSExec) == false))
        status = false;

    if (GetExecStatus() & EVP_Dmsd_HasKeepAlivePat)
        TSExec -> SetStatus (XS_TS_HasKeepAlive);

    // Update the LC/LCR micro-instruction flags, before downloading the exec object
    XS_BurstLoader* xs_loader = XS_BurstLoaderManager::Instance()->GetBurstLoader(m_loaderId);
    Set_LC_LCR_Flags (xs_loader->HasLC_MicroInstr(), xs_loader->HasLCR_MicroInstr(), digSlice);
    // Transfer the current virtual segments ExecSetup to tpa
    int TotalNumExecSetups = 1;
    int NumExecSetups = 1;

    int CurrentExecSetup = 0;

    XS_FX_PatExec_t* exec_setup = GetExecSetup (digSlice);
    void *ExecSetupArray = (void *)exec_setup;
    while (NumExecSetups > 0) {
        int current_transfer_num_setup = NumExecSetups;
        int current_transfer_num_bytes = current_transfer_num_setup * sizeof(XS_FX_PatExec_t);

        XS_PT_exec_load (TPA_0, threadReload_id, 1, exec_mode, false, TotalNumExecSetups, CurrentExecSetup, ExecSetupArray, current_transfer_num_bytes);
        NumExecSetups -= current_transfer_num_setup;
        CurrentExecSetup += current_transfer_num_setup;
        ExecSetupArray = ((char *)ExecSetupArray) + current_transfer_num_bytes;
    }

    ResetExecSetupStatus(EVP_Dmsd_SetupExecutionDirty);

    return status;
}

void XS_FX_PatternExec::
Set_LC_LCR_Flags (boolean LC_Flag, boolean LCR_Flag, const UTLDigitalSlice& digSlice)
{
    XS_FX_PatExec_t *exec_obj = GetExecSetup (digSlice);
    if (exec_obj != NULL) {
        // Set/Reset LC micro instruction
        if (LC_Flag == true)
	    exec_obj -> SetStatus (XS_TS_MicroInst_LC);
	else
	    exec_obj -> ResetStatus (XS_TS_MicroInst_LC);
	// Set/Reset LCR micro instruction
	if (LCR_Flag == true)
	    exec_obj -> SetStatus (XS_TS_MicroInst_LCR);
	else
	    exec_obj -> ResetStatus (XS_TS_MicroInst_LCR);
    }
}

bool XS_FX_PatternExec::
ProcessTriggerAndIFail (XS_SequenceData *seq_data, const UTLDigitalSlice& digSlice)
{
    UTLBurstExecSupport burst(m_burstId);
    bool status = true;

    XS_ExecutionMode exec_mode = GetExecutionMode(digSlice);
    
    XS_FX_PatternExec *non_const_this = (XS_FX_PatternExec *) this;
    XS_FX_PatExec_t *TSExec = GetExecSetup(digSlice);
    
    int *ExecControl = TSExec->GetControlWord();
    *ExecControl = EVe_ALL_EXEC_OFF;
    TSExec->SetStatus (XS_TS_ControlWordV);
    TSExec->ResetStatus(XS_TS_IFailAddrV);
    TSExec->ResetStatus(XS_TS_TriggerAddrV);
    TSExec->ResetStatus(XS_TS_TriggerCntV);
    TSExec->SetExecMode (exec_mode);

//ASH: NEED HELP
#if 0
    UTLDmsdBurstSupport burstSupport(_threadId);
    if (burstSupport.HasIgnoreLabel()) {
	XS_Plid ignore_label = burstSupport.GetIgnoreLabel();
	if (ignore_label.Valid()) {
	    XS_pattern_label_t *fail_info = TSExec->GetFailInfo ();

	    TSExec -> SetStatus (XS_TS_IFailAddrV);
	    *ExecControl |= EVr_AC_IGNADD_ON;

//+ 	    EVP_StuffLabel (_threadId, burstSupport.GetExecMode (), true, fail_info, ignore_label, NULL, 0);
	    EVP_StuffLabel (m_burstId, exec_mode, true, fail_info, ignore_label, NULL, 0);
//+ 	    burstSupport.ResetExecStatus (EVP_Dmsd_IgnoreLabelDirty); // removed a label so reevaluate
	    ResetExecStatus (EVP_Dmsd_IgnoreLabelDirty); // removed a label so reevaluate
	}
	else {
	    status = false;
	}
    }

    // Frequency etic and PatternDebug tool use the same register CPATM1 && CPAFTA.
    // If frequency etic already use them, PatternDebug tool can not use them.

    // Trigger action is not supported under UDIG
    
    // Process user trigger for frequeuncy etic
    if (burstSupport.HasTriggerLabel()) {
	XS_Plid trigger_label = burstSupport.GetTriggerLabel();
	if (trigger_label.Valid()) {
	    XS_pattern_label_t *ExecTrigger = TSExec -> GetTriggerInfo ();

	    TSExec -> SetStatus (XS_TS_TriggerAddrV);
	    *ExecControl |= EVr_AC_PMADD_ON;

	    EVP_StuffLabel (_threadId, burstSupport.GetExecMode (), true, ExecTrigger, trigger_label, NULL, 0);
	    burstSupport.ResetExecStatus (EVP_Dmsd_TriggerLabelDirty);
	}
	else {
	    status = false;
	}
    }
#endif
    return status;
}

/* ***************************************************************************** */

void XS_FX_PatternExec::
StuffAdjustedExec (XS_FX_PatternBurstExecObject &exec_obj, const UTLDigitalSlice &slice)
{
    UTLBurstExecSupport burst(m_burstId);
    XS_BurstLoader* xs_loader = XS_BurstLoaderManager::Instance()->GetBurstLoader(m_loaderId);

    PinML dsp_pins = burst.GetDspPins(slice, UTL_DSP_SEND);
    if (dsp_pins.GetNumPins() > 0) {
        utl_IPinML ipins = UTL_GetInternalPinML(dsp_pins);
        exec_obj.SetDSPPins (ipins.GetPgid());
    }
    else exec_obj.SetDSPPins(-1);
    xs_loader -> LoadDspSendLLA ();
    UTLBurstLoaderSupport loader(burst.GetLoader());
    if(loader.Valid())
        exec_obj.SetThreadReloadId(loader.GetID());
    if (burst.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE)
        exec_obj.SetStatus(XS_TS_HardwareMultisite);
    XS_FX_PatExec_t *TSExec = GetExecSetup(slice);
    if (TSExec != NULL)
        exec_obj.StuffAdjustedExec(*TSExec, burst.GetIgnoreCount(slice), burst.GetStopOnCount(slice));
}

XS_ExecPolicy XS_FX_PatternExec::
GetExecPolicy(int segid) const
{
    XS_FX_SequenceDataTable *seq_table = ((XS_FX_PatternExec *)this) -> GetActiveSequenceDataTable();
    if (seq_table != NULL) {
        XS_SequenceData *seq_data = (seq_table != NULL) ? seq_table -> GetSeqDataPtr(segid) : NULL;
        if (seq_data != NULL)
            return seq_data -> ExecPolicy;
    }
    return XS_EXEC_AS_BURST;
}

int XS_FX_PatternExec::
GetStopLocation(int segid, const XSStopType stop_type) const
{
    XS_FX_SequenceDataTable *seq_table = ((XS_FX_PatternExec *)this) -> GetActiveSequenceDataTable();
    if (seq_table != NULL) {
        XS_SequenceData *seq_data = (seq_table != NULL) ? seq_table -> GetSeqDataPtr(segid) : NULL;
        if ((seq_data != NULL) && (stop_type >= 0) && (stop_type < XS_STOP_NONE))
            return seq_data -> StopLocation[stop_type];
    }
    return -1;
}

int XS_FX_PatternExec::
GetStopPid(int segid, const XSStopType stop_type) const
{
    XS_FX_SequenceDataTable *seq_table = ((XS_FX_PatternExec *)this) -> GetActiveSequenceDataTable();
    if (seq_table != NULL) {
        XS_SequenceData *seq_data = (seq_table != NULL) ? seq_table -> GetSeqDataPtr(segid) : NULL;
        if ((seq_data != NULL) && (stop_type >= 0) && (stop_type < XS_STOP_NONE))
            return seq_data -> StopPid[stop_type];
    }
    return 0;
}

// *****************************************************************************

//---- GetActiveSequenceDataTable()
//Returns pointer to currently active XS_FX_SequenceDataTable.
//See also description for GetSequenceDataTable(...) function
XS_FX_SequenceDataTable* XS_FX_PatternExec::GetActiveSequenceDataTable()
{
    UTLBurstExecSupport burst(m_burstId);
    //Get SingleRowExecution Modifier value
    int SingleRowExecution = burst.GetPatternRow();
    //HELP: sometimes SingleRowExecution returns -2 (?) The help says it should return -1 if not defined.
    if(SingleRowExecution < 0)
        SingleRowExecution = -1;
    //Get SequenceDataTable for current SingleRowExecution Modifier value
    XS_FX_SequenceDataTable* seq_table = GetSequenceDataTable(SingleRowExecution);
    return seq_table;
}

//---- GetSequenceDataTable(...)
//There is a separate instance of XS_FX_SequenceDataTable per "Single Row Execution" modifier value.
//New XS_FX_SequenceDataTable instance is creating for every "Single Row Execution" value entered by user.
//Pointers to XS_FX_SequenceDataTable per "Single Row Execution" are stored in m_SeqDataTableArray.
//If there is no record for requested SingleRowExecution then new XS_FX_SequenceDataTable instance will be created
//and added to m_SeqDataTableArray map.
XS_FX_SequenceDataTable* XS_FX_PatternExec::GetSequenceDataTable(unsigned int SingleRowExecution)
{
    std::map<int, XS_FX_SequenceDataTable*>::iterator it;
    it=m_SeqDataTableArray.find(SingleRowExecution);
    //if needed, create an instance of XS_FX_SequenceDataTable for requested SingleRowExecution
    if(it == m_SeqDataTableArray.end())
        m_SeqDataTableArray[SingleRowExecution] = new XS_FX_SequenceDataTable(this, m_burstId, SingleRowExecution);

    //return pointer to XS_FX_SequenceDataTable for requested SingleRowExecution
    return m_SeqDataTableArray[SingleRowExecution];
}

XS_PatternLV* XS_FX_PatternExec::GetXS_KAP(UTLDigitalSlice slice)
{
    UTLBurstExecSupport burst(m_burstId);
    UTLPatternSupport kap_pat = burst.GetKeepAlivePattern();
    if (kap_pat.Valid()) {
        int dataRatio = slice.GetDataRatio();
        unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
        UTLPatternType patTypeKA(UTL_KAP_PAT, digital_typeid, dataRatio);
    
        UTLInstrPatVarSupport kaTranslv = kap_pat.GetTranslatedPatternVar(slice, patTypeKA);
        if (kaTranslv.Valid())
            return XS_PatternLVManager::Instance()->GetPatternLV(kaTranslv.GetID());
    }
    return NULL;
}

XS_ExecutionMode XS_FX_PatternExec::GetExecutionMode(const UTLDigitalSlice& digSlice)
{
    return (digSlice.GetDataRatio() == 2) ?  XS_Execute_evX2 : XS_ExecuteNormal;
}


/* ***************************************************************************** */
/* ***************************************************************************** */
XS_SequenceData* XS_FX_SequenceDataTable::GetSeqDataPtr(int sliceID)
{
    XS_SequenceData* seq_data = NULL;
    std::map < int, XS_SequenceData* > ::iterator it;  
    it=m_SeqSlicesArray.find(sliceID);
    if(it == m_SeqSlicesArray.end())  // if needed, create an instance of XS_SequenceData
    {
        seq_data = new XS_SequenceData;
        m_SeqSlicesArray[sliceID] = seq_data;
        seq_data->m_SingleRowExecution = m_SingleRowExecution;
    }
    else
    {
        seq_data = it->second;
    }
    
    return seq_data;
    
}
XS_FX_PatExec_t*  XS_FX_SequenceDataTable::GetExecSetup (const UTLDigitalSlice &digSlice)
{
    int sliceID = static_cast<int>(digSlice);
    XS_SequenceData* seq_data = GetSeqDataPtr(sliceID);
    return seq_data->GetExecSetup();
}

bool XS_FX_PatternExec::
AreFxPins(UTL::PinML pins)
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        static int const XS_HWTypeFX1  = PM->GetHardwareType("FX1");
        static int const XS_HWTypeFX2  = PM->GetHardwareType("FX2");
        static int const XS_HWTypeFXHV = PM->GetHardwareType("FXHV");
        static int const XS_HWTypeFXHS = PM->GetHardwareType("FXHS");
        DigitalFilter.Add(XS_HWTypeFX1);
        DigitalFilter.Add(XS_HWTypeFX2);
        DigitalFilter.Add(XS_HWTypeFXHV);
        DigitalFilter.Add(XS_HWTypeFXHS);
        DigitalFilter.DisableInvalidPins();
    }
    
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    return (iPins.GetAllTypes().Contains(DigitalFilter)) ? true : false;
}

XS_FX_PatExec_t* XS_FX_PatternExec::
GetExecSetup (const UTLDigitalSlice& digSlice)
{ 
    XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
    return seq_table->GetExecSetup(digSlice);
}

EVP_dmsd_ExecSetupStatus_t  XS_FX_PatternExec::
GetExecSetupStatus ()
{
    XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
    return seq_table->GetExecSetupStatus();
}

void XS_FX_PatternExec::
SetExecSetupStatus (EVP_dmsd_ExecSetupStatus_t bit)
{
    XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
    seq_table->SetExecSetupStatus(bit);
}

void XS_FX_PatternExec::
ResetExecSetupStatus (EVP_dmsd_ExecSetupStatus_t bit)
{
    XS_FX_SequenceDataTable* seq_table = GetActiveSequenceDataTable();
    seq_table->ResetExecSetupStatus(bit);
}


void XS_FX_PatternExec::
DebugDump (FILE* file, int indent)
{
    std::map<int, XS_FX_SequenceDataTable*>::iterator it;
    for (it=m_SeqDataTableArray.begin(); it!=m_SeqDataTableArray.end(); ++it)
    {
        XS_FX_SequenceDataTable* seq_table = GetSequenceDataTable(it->first);
        UTLBurstExecSupport burst(seq_table->m_burstId);
        std::string burstName(burst.GetName().Length() ? static_cast<const char*>(burst.GetName()) : "");
        fprintf (file, "%sBurst Name = %s\n", EV_NS(ev_Indent(indent)), burstName.c_str());
        fprintf (file, "%sBurst ID = %d\n", EV_NS(ev_Indent(indent)), seq_table->m_burstId);
        fprintf (file, "%sTransaction Count New = %d\n", EV_NS(ev_Indent(indent)), seq_table->m_TransactionCount);
        fprintf (file, "%sSingle Row = %d\n", EV_NS(ev_Indent(indent)), it->first);
        
        seq_table->DebugDump(file, indent+1);
    }
}

//=============================================================================================
// XS_FX_SequenceDataTable implementation
//=============================================================================================

//Constructor
XS_FX_SequenceDataTable::XS_FX_SequenceDataTable(XS_FX_PatternExec* parent, unsigned int burstId, unsigned int SingleRowExecution) :
    m_parent(parent),
    m_burstId(burstId),
    m_TransactionCount(-1),
    m_SingleRowExecution(SingleRowExecution),
    ExecSetupStatus(EVP_Dmsd_SetupNew)
{
}

//Destructor
XS_FX_SequenceDataTable::~XS_FX_SequenceDataTable()
{
    for(seqSlices::iterator iter(m_SeqSlicesArray.begin()); iter != m_SeqSlicesArray.end(); ++iter)
        delete iter->second;

    m_SeqSlicesArray.clear();
}


void XS_FX_SequenceDataTable::DebugDump (FILE* file, int indent)
{
    for(seqSlices::iterator iter(m_SeqSlicesArray.begin()); iter != m_SeqSlicesArray.end(); ++iter)
    {
        XS_SequenceData* seq_data = iter->second;
        fprintf (file, "%sSlice ID = %d\n", EV_NS(ev_Indent(indent)), iter->first);
        
        seq_data->DebugDump (file, indent+1);
    }
}
//=============================================================================================
// XS_FX_PatternBurstExecObject implementation
//=============================================================================================


XS_FX_PatternBurstExecObject::
XS_FX_PatternBurstExecObject () :
    ThreadReloadId (-1),
    DSPPins(-1),
    ValidFlags (XS_TS_NoAction),
    BooleanBits(XS_TS_ClearAll),
    IFC(-1)
{
}

/* ***************************************************************************** */

XS_FX_PatternBurstExecObject::
~XS_FX_PatternBurstExecObject ()
{
}


/* ***************************************************************************** */

void XS_FX_PatternBurstExecObject::
SetStatus (XS_TS_ExecFlags_t bits)
{
    ValidFlags = XS_TS_ExecFlags_t (ValidFlags | bits);
}


/* ***************************************************************************** */

XS_TS_ExecFlags_t XS_FX_PatternBurstExecObject::
GetStatus () const
{
    return (ValidFlags);
}

/* ***************************************************************************** */

XS_TS_BooleanBits_t XS_FX_PatternBurstExecObject::
GetBooleanBits () const
{
    return (BooleanBits);
}

/* ***************************************************************************** */

void XS_FX_PatternBurstExecObject::
SetDSPPins (int32 pins)
{
    DSPPins = pins; 
}


/* ***************************************************************************** */

boolean XS_FX_PatternBurstExecObject::
HasDspSendStrIncr() const
{
    if ((GetBooleanBits () & XS_TS_HasDspSendIncStrobes) == XS_TS_HasDspSendIncStrobes)
        return TRUE;
    else 
        return FALSE;
}

/* ***************************************************************************** */

void XS_FX_PatternBurstExecObject::
SetThreadReloadId (int32 threadId)
{
    ThreadReloadId = threadId;
}

/* ***************************************************************************** */

int32 XS_FX_PatternBurstExecObject::
GetThreadReloadId () const
{
    return ThreadReloadId;
}


/* ***************************************************************************** */

int32 XS_FX_PatternBurstExecObject::
GetIFC () const
{
    return (IFC);
}

/* ***************************************************************************** */

void XS_FX_PatternBurstExecObject::
DebugDump (FILE* file, int indent) const
{
    fprintf (file, "%sDebugDump of XS_FX_PatternBurstExecObject :\n", EV_NS(ev_Indent(indent)));
    fprintf (file, "%sThreadReloadId : %d\n",     EV_NS(ev_Indent(indent)), GetThreadReloadId ());
    fprintf (file, "%sDSPPins        : %d\n",     EV_NS(ev_Indent(indent)), DSPPins);
    fprintf (file, "%sValidFlags     : 0x%08X\n", EV_NS(ev_Indent(indent)), GetStatus ());
    fprintf (file, "%sBits           : 0x%08X\n", EV_NS(ev_Indent(indent)), GetBooleanBits ());
    fprintf (file, "%sIFC            : %d\n", EV_NS(ev_Indent(indent)), GetIFC ());
    fprintf (file, "%sIFC%8s  %8s  %8s  %8s  %8s\n", EV_NS(ev_Indent(indent)), EV_NS("Index"), EV_NS("SOC"), EV_NS("IFC"), EV_NS("VXTOC"), EV_NS("BITS"));  //SPR 161389
}

//=============================================================================================
// Start of code moved from EVe_MSDIPatternBurst.cxx
//=============================================================================================

XS_FX_PatternBurstStruct::
XS_FX_PatternBurstStruct () :
    ExecMode (XS_TS_ExecPreload),
    SSid (0),
    ExecObj (),
    UserSites (ActiveSites),
    Timeout (TR_NO_FLOAT),
    SitesValid (FALSE),
    WaitMode (EV_MSDIBURST_WAIT),
    ForceFail(FALSE),
    InX2Mode (FALSE)
{
    ResetStoppedFlag ();
    ResetResults ();
}

/*
 * Only turn on the TRUE flag for active sites. As a site start failing,
 * the pass/fail status is flipped to FALSE by the EVe_MSDIPatternBurst etic.
 */
void XS_FX_PatternBurstStruct::
ResetResults()
{
    for (int ii = 0; ii <= ev_MaxSite; ii++) {
        Results[ii] = FALSE;
    }

    if (ForceFail == FALSE) {   // if force fail is true leave all the results FALSE (fail)
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            TR_DEBUG1 (EV_TEST_4GL_PATTERN, BIT_13, 0, "Reset result of site %d to TRUE", *siteItr);
            Results[*siteItr] = TRUE;
        }
    }
}

void XS_FX_PatternBurstStruct::
ResetStoppedFlag ()
{
    for (int ii = 0; ii <= ev_MaxSite; ii++) {
        StoppedFlag[ii] = FALSE;
    }
}


ev_PattSysStatus XS_CheckToStopPattern (bool lCheckHWMSCxt);

boolean XS_FX_PatternBurstStruct::
ExecPrep()
{
    boolean status = TRUE;
    XS_CheckToStopPattern(true); // If pattern is still running then stop it unless in KAP.
    for (auto it1 = ExecObj.begin(); it1 != ExecObj.end(); ++it1)
        status &= it1 -> second.ExecPrep(it1 -> first);
    return status;
}

//=============================================================================================
// End of code moved from EVe_MSDIPatternBurst.cxx
//=============================================================================================

