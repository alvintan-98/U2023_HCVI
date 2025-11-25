/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Module: PatternExec.cxx

	Created: Mark Deome 9-16-91

	Purpose: This file has the class functions for the EVR_RuntimeData object.

	History:

          12-15-99  jhj  LTXun07690: Added checks for existence of EvExecTc
                         connection.
	   8-02-99  vas  Added retrieval of Test Method parameters. (SPR LTXun05797)

 ***************************************************************************/
#include <RunTimeData.hxx>

#if PHASE_EXEC_LIB
#include <mtplib/mtp_client.hxx>
#include <alloca.h>
#include <Axis.hxx>
#include <EVO_CTest.hxx>
#include <UTL_UTest.h>

#ifndef EVO_SYNCREFERENCE_HXX
#endif
#include <UTL_ModelInterface.h>
/* ***************************************************************************** */

EVR_RuntimeData::
EVR_RuntimeData ()
  : flownode(NULL),
    DelayedOnExitObj(NULL),
    DelayedOnExitSites(ev_AllSites),
    NumPatSetups(0),
    NumStops(0),
    suspend(NULL),
    suspended_sites(),
    allSuspendedSites(),
    ActiveSite(ev_AllSites),
    trans_ptr(NULL),
    numAxes(0),
    ActiveAxis(0),
    AxisEvent(0),
    MCharOutput(0),
    VarianceObj(NULL),
    LastSpecCxt(0),
    LastLowSpeedSpecCxt (0),
    NDiagLoops(0),
    AxisTestResult(0),
    ActiveSection(-1),
    ActiveSectionTest(-1),
    ActivePhase(0),
    ForceTimingReload (false),
    TestDomainId (EVr_INVALID_TEST_SEGCXT_ID),
    functionCall(NULL),
    testBlock(NULL),
    shmooAxis(0),
    TestInExecution(false),
    MeasureWaitTime(false),
    WaitTime(0.0)
{
    TR_DEBUG1 (GHOST, BIT_29, FALSE, "Entering EVR_RuntimeData::EVR_RuntimeData() - this = %X", this);

    for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	digitals[ii] = NULL;
	LastDigitalArray[ii] = NULL;
	SyncRefArray[ii] = NULL;
    }

    for (int jj = 0; jj < MAX_AXES; jj++)
      axes[jj] = NULL;

    memset (FlowExecStack, char (0), sizeof (FlowExecStack));
    memset (DiagLoops, char (0), sizeof (DiagLoops));
    memset (LastBurstCycleCount, char (0), sizeof (LastBurstCycleCount));
    // Initialize ActiveSection, NumSectionPSeqs, NumSectionPatSetups, DigitalIndex, TestMethodColumn, ActiveExecEntryIndex, NumSectionStops, CurrentExecMode, KAModeRunCache, BPChangeCache, HWMS_FlagDiff, ConnectedSyncRefLoaderId
    SetActiveSection (EVr_INIT_ALL_SECTION_INFO);

    TR_DEBUG0 (GHOST, BIT_29, FALSE, "Exiting EVR_RuntimeData::EVR_RuntimeData()");
}

/* ***************************************************************************** */
EVR_RuntimeData::
EVR_RuntimeData (const EVR_RuntimeData &other):
    flownode(other.flownode),
    NumPatSetups(other.NumPatSetups),
    DelayedOnExitObj(other.DelayedOnExitObj),
    DelayedOnExitSites(other.DelayedOnExitSites),
    NumStops(other.NumStops),
    ActiveSite(other.ActiveSite),
    suspend(other.suspend),
    suspended_sites(other.suspended_sites),
    allSuspendedSites(other.allSuspendedSites),
    trans_ptr(other.trans_ptr),
    numAxes(other.numAxes),
    VarianceObj(other.VarianceObj),
    AxisTestResult(other.AxisTestResult),
    ActiveAxis(other.ActiveAxis),
    AxisEvent(other.AxisEvent),
    LastSpecCxt(other.LastSpecCxt),
    LastLowSpeedSpecCxt (other.LastLowSpeedSpecCxt),
    NDiagLoops(other.NDiagLoops),
    MCharOutput(other.MCharOutput),
    ActiveSection(other.ActiveSection),
    ActiveSectionTest(other.ActiveSectionTest),
    ActivePhase(other.ActivePhase),
    ForceTimingReload (other.ForceTimingReload),
    TestDomainId (other.TestDomainId),
    functionCall(other.functionCall),
    testBlock(other.testBlock),
    shmooAxis(other.shmooAxis),
    TestInExecution (other.TestInExecution),
    MeasureWaitTime(other.MeasureWaitTime),
    WaitTime(other.WaitTime)
{
    int ii = 0;
    for (ii = 0; ii<MAX_AXES; ii++){	
	axes[ii] = other.axes[ii];
    }
    for (ii =0; ii<EVr_MAX_FLOW_STACK; ii++){
	FlowExecStack[ii] = other.FlowExecStack[ii];
    }
    memcpy (DiagLoops, other.DiagLoops, sizeof (DiagLoops));
    for (ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	digitals[ii] = other.digitals[ii];
	LastDigitalArray[ii] = other.LastDigitalArray[ii];
	SyncRefArray[ii] = other.SyncRefArray[ii];
    }
    memcpy (NumSectionPatSetups, other.NumSectionPatSetups, sizeof (NumSectionPatSetups));
    memcpy (DigitalIndex, other.DigitalIndex, sizeof (DigitalIndex));
    memcpy (TestMethodColumn, other.TestMethodColumn, sizeof (TestMethodColumn));
    memcpy (ActiveExecEntryIndex, other.ActiveExecEntryIndex, sizeof (ActiveExecEntryIndex));
    memcpy (NumSectionStops, other.NumSectionStops, sizeof (NumSectionStops));
    memcpy (CurrentExecMode, other.CurrentExecMode, sizeof (CurrentExecMode));
    memcpy (KAModeRunCache, other.KAModeRunCache, sizeof (KAModeRunCache));
    memcpy (BPChangeCache, other.BPChangeCache, sizeof (BPChangeCache));
    memcpy (HWMS_FlagDiff, other.HWMS_FlagDiff , sizeof (HWMS_FlagDiff));
    memcpy (ConnectedSyncRefLoaderId, other.ConnectedSyncRefLoaderId, sizeof (ConnectedSyncRefLoaderId));
    memcpy (LastBurstCycleCount, other.LastBurstCycleCount, sizeof (LastBurstCycleCount));
}
/* ***************************************************************************** */
EVR_RuntimeData& EVR_RuntimeData ::
operator = (EVR_RuntimeData &other)
{
    if (this != &other)
    {
	flownode = other.flownode;
	NumPatSetups = other.NumPatSetups;
	DelayedOnExitObj = other.DelayedOnExitObj;
	DelayedOnExitSites = other.DelayedOnExitSites;
	NumStops = other.NumStops;
	ActiveSite = other.ActiveSite;
	suspend = other.suspend;
	suspended_sites = other.suspended_sites;
	allSuspendedSites = other.allSuspendedSites;
	trans_ptr = other.trans_ptr;
	numAxes = other.numAxes;
	VarianceObj = other.VarianceObj;
	AxisTestResult = other.AxisTestResult;
	ActiveAxis = other.ActiveAxis;
	AxisEvent = other.AxisEvent;
	MCharOutput = other.MCharOutput;
	ActiveSection = other.ActiveSection;
	ActiveSectionTest = other.ActiveSectionTest;
        ActivePhase = other.ActivePhase;
	ForceTimingReload = other.ForceTimingReload;
	TestDomainId = other.TestDomainId;
        functionCall = other.functionCall;
        testBlock = other.testBlock;
        shmooAxis = other.shmooAxis;
        TestInExecution = other.TestInExecution;
	MeasureWaitTime = other.MeasureWaitTime;
	WaitTime = other.WaitTime;
	NDiagLoops = other.NDiagLoops;
	LastSpecCxt = other.LastSpecCxt;
	LastLowSpeedSpecCxt = other.LastLowSpeedSpecCxt;
	int ii = 0;
	int num_digitals = NumPatSetups;
	for (ii = 0; ii<num_digitals; ii++){
	    digitals[ii] = other.digitals[ii];
	}
	for (ii = 0; ii<numAxes; ii++){	
	    axes[ii] = other.axes[ii];
	}
	for (ii =0; ii<EVr_MAX_FLOW_STACK; ii++){
	    FlowExecStack[ii] = other.FlowExecStack[ii];
	}
	for (ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	    LastDigitalArray[ii] = other.LastDigitalArray[ii];
	    SyncRefArray[ii] = other.SyncRefArray[ii];
	}
	for (ii = 0; ii < NDiagLoops; ii++) {
	    DiagLoops[ii] = other.DiagLoops[ii];
	}
	memcpy (NumSectionPatSetups, other.NumSectionPatSetups, sizeof (NumSectionPatSetups));
	memcpy (DigitalIndex, other.DigitalIndex, sizeof (DigitalIndex));
	memcpy (TestMethodColumn, other.TestMethodColumn, sizeof (TestMethodColumn));
	memcpy (ActiveExecEntryIndex, other.ActiveExecEntryIndex, sizeof (ActiveExecEntryIndex));
	memcpy (NumSectionStops, other.NumSectionStops, sizeof (NumSectionStops));
	memcpy (CurrentExecMode, other.CurrentExecMode, sizeof (CurrentExecMode));
	memcpy (KAModeRunCache, other.KAModeRunCache, sizeof (KAModeRunCache));
	memcpy (BPChangeCache, other.BPChangeCache, sizeof (BPChangeCache));
        memcpy (HWMS_FlagDiff, other.HWMS_FlagDiff , sizeof (HWMS_FlagDiff));
        memcpy (ConnectedSyncRefLoaderId, other.ConnectedSyncRefLoaderId, sizeof (ConnectedSyncRefLoaderId));
	memcpy (LastBurstCycleCount, other.LastBurstCycleCount, sizeof (LastBurstCycleCount));

	EVO_PatSetup *currPatSetup = GetPatSetup (0);
	if (currPatSetup != NULL)
	    EV_CURTP->SetActivePatSetup(currPatSetup);
    }
    return *this;
}

EVR_RuntimeData::
~EVR_RuntimeData ()
{
    TR_DEBUG1 (GHOST, BIT_29, FALSE, "Entering EVR_RuntimeData::~EVR_RuntimeData() - this = %X", this);
    for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	LastDigitalArray[ii] = NULL;
    }
    // Initialize ActiveSection, NumSectionPSeqs, NumSectionPatSetups, DigitalIndex, TestMethodColumn, ActiveExecEntryIndex, NumSectionStops, CurrentExecMode, KAModeRunCache, BPChangeCache, HWMS_FlagDiff, ConnectedSyncRefLoaderId
    SetActiveSection (EVr_INIT_ALL_SECTION_INFO);
    SetActivePhase(0);
    DelayedOnExitObj = NULL;
    TR_DEBUG0 (GHOST, BIT_29, FALSE, "Exiting EVR_RuntimeData::~EVR_RuntimeData()");
}

/* ***************************************************************************** */
void EVR_RuntimeData::
RegisterFlowNode (EVO_FlowNode * fn)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    flownode = fn;
    EV_CURTP -> SetActiveEVOFlowNode (flownode);
    // Initialize ActiveSection, NumSectionPSeqs, NumSectionPatSetups, DigitalIndex, TestMethodColumn, ActiveExecEntryIndex, NumSectionStops, ConnectedSyncRefLoaderId
    SetActiveSection (EVr_INIT_PARTIAL_SECTION_INFO);
    SetActivePhase(0);
}


/* ***************************************************************************** */

void EVR_RuntimeData::
RegisterSuspendState(EVO_SuspendState* ss)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    suspend = ss;
}

/* ***************************************************************************** */

void EVR_RuntimeData::
RegisterTransportObject(ev_ObjectDataTransport* ptr)
{
    tr_check_shm_sem_c CheckShmSem(__FILE__, __LINE__);
    trans_ptr = ptr;
}

/* ***************************************************************************** */

void EVR_RuntimeData::
RegisterSyncRef (const EVO_SyncReference *new_srPtr)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    const ev_SiteInfo &TempActiveSite = EV_CURTP -> GetActiveSites (); // Register active site together with syncref pointer

    int section_index = GetActiveSection ();
    if (section_index != -1) {
	SyncRefArray[section_index] = (EVO_SyncReference *)new_srPtr;
    }
    else {
	SyncRefArray[0] = (EVO_SyncReference *)new_srPtr;
    }
} // EVR_RuntimeData::RegisterSyncRef

/* ***************************************************************************** */

void EVR_RuntimeData::
UnregisterSyncRef (const EVO_SyncReference *srPtr)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    const EVO_SyncReference *old_srPtr = GetSyncRef ();
    if ((old_srPtr == srPtr) || (srPtr == NULL)) {
	int section_index = GetActiveSection ();
	if (section_index != -1) {
	    SyncRefArray[section_index] = NULL;
	}
	else {
	    SyncRefArray[0] = NULL;
	}
    } // if ((old_srPtr == srPtr) || ...)
} // EVR_RuntimeData::UnregisterSyncRef

/* ***************************************************************************** */

EVO_SyncReference *EVR_RuntimeData::
GetSyncRef () const
{
    EVO_SyncReference *return_value = NULL;
    int section_index = GetActiveSection ();
    if (section_index != -1) {
	return_value = SyncRefArray[section_index];
    }
    else {
	return_value = SyncRefArray[0];
    }
    return (return_value);
} // EVR_RuntimeData::GetSyncRef

/* ***************************************************************************** */
/* ***************************************************************************** */

void EVR_RuntimeData::
RegisterAxis(EVO_Axis *ax)
{
  // I am just going to ignore the request if we exceed our fixed size array.
  // Mark Deome says he's never seen more than 2 and that 4 would be plenty.
  // So at 32 hopefully we're safe.
  if (numAxes < DEP_AXIS)
    axes[numAxes++] = ax;
}

void EVR_RuntimeData::
UnregisterAxis(EVO_Axis *ax)
{
  int index = -1;
  for (int i = 0; i < numAxes && index == -1; i++)
    if (axes[i] == ax)
      index = i;
  
  // If we found it, move everything after it one space up, which effectively
  // removes it from the list leaving no empty spaces.
  if (index >= 0) {
    for (int j = index; j < numAxes - 1; j++)
      axes[j] = axes[j+1];
    axes[numAxes-1] = NULL;
    numAxes--;
  }
}

void EVR_RuntimeData::
CharStartEvent (BaseSymbol *Obj, EVO_Axis *DepAxis, EVO_Axis *IndepAxis)
{
    VarianceObj = Obj;
    numAxes = 0;
    AxisEvent = EVS_CHAR_START_EVENT;
					/* first report the axis objects */
    if (IndepAxis != NULL) {
	axes[numAxes++] = IndepAxis;
	axes[INDEP_AXIS] = IndepAxis;
    }
    if (DepAxis != NULL) {
	axes[numAxes++] = DepAxis;
	axes[DEP_AXIS] = DepAxis;
    }
					/* Now do the execution of their expressions */
    if (IndepAxis != NULL)
	IndepAxis -> EvaluatePostProcessExpr ();
    if (DepAxis != NULL)
	DepAxis -> EvaluatePostProcessExpr ();

    AxisEvent = EVS_CHAR_EXECUTION;	/* Done with this event */
    numAxes = 0;			/* Put it back because Setup will re-register as needed */
}

void EVR_RuntimeData::
CharEndEvent (EVO_Axis *DepAxis, EVO_Axis *IndepAxis)
{
    numAxes = 0;
    AxisEvent = EVS_CHAR_END_EVENT;
					/* first report the axis objects */
    if (IndepAxis != NULL)
	axes[numAxes++] = IndepAxis;
    if (DepAxis != NULL)
	axes[numAxes++] = DepAxis;
					/* Now do the execution of their expressions */
    if (IndepAxis != NULL)
	IndepAxis -> EvaluatePostProcessExpr ();
    if (DepAxis != NULL)
	DepAxis -> EvaluatePostProcessExpr ();
    AxisEvent = EVS_CHAR_EXECUTION;	/* Done with this event */
    numAxes = 0;			/* Put it back because Setup will re-register as needed */
    axes[DEP_AXIS] = axes[INDEP_AXIS] = NULL;
    VarianceObj = NULL;
}

void EVR_RuntimeData::
SetActiveAxis (EVO_Axis *axis)
{
    ActiveAxis = -1;
    for (int ii = 0; ii < numAxes; ii++) {
	if (axes[ii] == axis) {
	    ActiveAxis = ii;
	    break;
	}
    }
}

/* ***************************************************************************** */

void EVR_RuntimeData::
Zap (boolean init_as_constructor)
{
//    extern void ClearHSIOSequenceBeingDefined();
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    TR_DEBUG1 (GHOST, BIT_29, FALSE, "Entering EVR_RuntimeData::Zap() - this = %X", this);
    flownode = NULL; 

    if (init_as_constructor == TRUE) {
	for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	    digitals[ii] = NULL;
	    LastDigitalArray[ii] = NULL;
	    SyncRefArray[ii] = NULL;
	}
	DelayedOnExitObj = NULL;
	SetKAModeRunCache (-1);
	SetCurrentExecMode (EVP_END_EXECUTE_MODE); // Reset the CurrentExecMode
	SetBPChangeCache (-1);
        SetHWMS_FlagDiff(HWMS_Flag_All, -1);
	LastSpecCxt = 0;
	LastLowSpeedSpecCxt = 0;
	TestDomainId = EVr_INVALID_TEST_SEGCXT_ID;
	TestInExecution = false;
	MeasureWaitTime = false;
	WaitTime = 0.0;
        functionCall = NULL;
        testBlock = NULL;
        shmooAxis = 0;
//        ClearHSIOSequenceBeingDefined();
    }
    else {
	int num_digitals = NumPatSetups;
	for (int ii = 0; ii < num_digitals; ii++) {
	    if (digitals[ii] != NULL) {
		// Do not clear the LastDigitalArray, if we are in MSDI context, clear it for non MSDI context (i.e., PSeq, MSD).
		if ((ForceTimingReload == true) && (digitals[ii] -> GetPatSetup () == NULL)) {
		    LastDigitalArray[ii] = NULL;
		}
		else {
		    LastDigitalArray[ii] = digitals[ii];
		}
	    }
	    digitals[ii] = NULL;
	}
    }
    NumPatSetups = NumStops = 0;
    ForceTimingReload = false;

    EV_CURTP -> SetActiveEVOFlowNode (EVO_FlowNodePtr::SHMNULL());    
    EV_CURTP -> SetActivePatSetup (EVO_PatSetupPtr::SHMNULL());

    MCharOutput = 0;
    numAxes = 0;
    ActiveAxis = 0;
    AxisEvent = 0;
    VarianceObj = NULL;
    AxisTestResult = 0;

    ActiveSite = ev_AllSites; 

    FlowExecStack[0] = 0;
    NDiagLoops = 0;
    // Initialize ActiveSection, NumSectionPSeqs, NumSectionPatSetups, DigitalIndex, TestMethodColumn, ActiveExecEntryIndex, NumSectionStops, ConnectedSyncRefLoaderId
    // If called as init_as_constructor, initialize CurrentExecMode, KAModeRunCache, BPChangeCache, HWMS_FlagDiff 
    SetActiveSection ((init_as_constructor == TRUE) ? EVr_INIT_ALL_SECTION_INFO : EVr_INIT_PARTIAL_SECTION_INFO);
    SetActivePhase(0);
    TR_DEBUG0 (GHOST, BIT_29, FALSE, "Exiting EVR_RuntimeData::Zap()");
}

/* ***************************************************************************** */

const char *EVR_RuntimeData::
GetTestName ()
{
    EVO_FlowNode* nfn = GetEVOFlowNode(); 
    if (nfn != NULL  &&  nfn->IsTestGroupType())
    {
      return nfn->GetDisplayName();
    }
    return NULL;
}

/* ***************************************************************************** */

const int EVR_RuntimeData::
GetTMColumn ()
{
    int return_value = -1;
    ev_TM_LocalContext* Method_globals = EVt_TM_LocalContext ();
    if (Method_globals != NULL) {
	return_value = Method_globals -> Column;
    }
    // If its still -1, check if we are in PerColumn TestMethod
    if (return_value == -1) {
	return_value = GetTestMethodColumn ();
    }
    return (return_value);
}

/* ***************************************************************************** */

EV_Mcl *EVR_RuntimeData::
GetDigitalMcl () const
{
    EVO_PatSetup *pat_setup = GetPatSetup (0);
    if (pat_setup != NULL)
	return &(pat_setup -> GetMcl());

    return NULL;
}

/* ***************************************************************************** */

EV_Mcl *EVR_RuntimeData::
GetColumnSetupMcl () const
{
    EVR_RuntimeData *Ptr = (EVR_RuntimeData *) this;
    EVO_FlowNode* nfn = Ptr -> GetEVOFlowNode();
    if (nfn != NULL) {
        // Since the new test object is responsible for executing its own
        // block level entry/exit MCL, methods don't need to call this.
        // May need to reevaluate this when characterization is implemented
        // for new test objects.  JHJ, 2003-04-28
        BaseSymbol *exec = nfn->GetExecuteObj();
        if (exec && EVT_OBJ_IS_UTEST(exec)) {
            UUT_Block *Blk = Ptr->GetActiveTestBlock();
            if (Blk != NULL) 
                return nfn -> GetSetupMcl (Blk->GetBlockNumber());
        }
        else if (exec && EVT_OBJ_IS_CTEST(exec)) {
	    // For ConcurrentTest context, use the exec entry index as column index
	    int current_section_exec_entry_index = GetActiveExecEntryIndex ();
	    current_section_exec_entry_index = current_section_exec_entry_index << 1;
            return nfn -> GetSetupMcl (current_section_exec_entry_index);
	}
    }
    return NULL;
}

/* ***************************************************************************** */

void EVR_RuntimeData::
ExecuteColumnSetup (int column, BaseSymbol *obj)
{
    if (obj != NULL) {
	EVO_FlowNode* nfn = GetEVOFlowNode();
	if (nfn != NULL) {
            // Since the new test object is responsible for executing its own
            // block level entry/exit MCL, methods don't need to call this.
            // May need to reevaluate this when characterization is implemented
            // for new test objects.  JHJ, 2003-04-28
            BaseSymbol *exec = nfn->GetExecuteObj();
            if (exec && EVT_OBJ_IS_UTEST(exec)) {
                nfn -> ExecuteColumnSetup (column, obj);
	    }
	    else if (exec && EVT_OBJ_IS_CTEST(exec)) {
		// For ConcurrentTest context, use the exec entry index as column index
		int current_section_exec_entry_index = GetActiveExecEntryIndex ();
		current_section_exec_entry_index = current_section_exec_entry_index << 1;
                nfn -> ExecuteColumnSetup (current_section_exec_entry_index, obj);
	    }
        }
    }
}

/* ***************************************************************************** */

void EVR_RuntimeData::
ExecuteBlockSetup (int index, BasePtrArray &objs, bool exit)
{
    EVO_FlowNode* nfn = GetEVOFlowNode();
    if (nfn != NULL) {
	BaseSymbol *exec = nfn->GetExecuteObj();
	if (exec && EVT_OBJ_IS_ETEST(exec)) {
	    nfn -> ExecuteBlockSetup (index, objs);
	}
	else if (exec && EVT_OBJ_IS_CTEST(exec)) {
	    // For ConcurrentTest context, use the exec entry index as block index
	    int current_section_exec_entry_index = GetActiveExecEntryIndex ();
	    if (exit == true) // exit 
		current_section_exec_entry_index = (current_section_exec_entry_index << 1) + 1 ;
	    else // entry 
		current_section_exec_entry_index = (current_section_exec_entry_index << 1);
	    nfn -> ExecuteBlockSetup (current_section_exec_entry_index, objs);
	}
    }
}


/* ***************************************************************************** */
/* format string with pattern name + vector offset */

#define EVr_NUM_BUFFS       16
#define EVr_BUFF_SIZE       (EV_SYMBOL_NAME_LEN * 3)
static char evR_local_buff[EVr_NUM_BUFFS][EVr_BUFF_SIZE];
static int evR_buff_index = 0;

/* ***************************************************************************** */
/* ***************************************************************************** */

void EVR_RuntimeData::
ExecPinSetup(WORD num_pins, WORD* pin_list, WORD* proc_list)
{
#ifdef OLD_PROCESS_MODEL_USE_IPC
    if (num_pins > 0)
    {
	if (!evx_pin_proc_call(EV_CURTP->GetHead() + 1, num_pins, pin_list, proc_list)) 
	{
	    tr_error_handler(CONTINUE, CADENCE, TR, "ERROR_1_STR", FALSE, 
			     __FILE__, __LINE__, "Failed pin setup routines.");
        }
    }
#endif    
}

void EVR_RuntimeData::
ExecPinSetup (const EV_Pgid &pgid, boolean DoConnect)
{
    if (pgid.Valid ()) {
	int n_pins = 0;
	int *pins = pgid.GetPinList (n_pins);
	int n_MF = 0;
	int n_PR = 0;
	int n_PE = 0;
	int n_CE = 0;
	WORD *Ppins = (WORD *) alloca (n_pins * sizeof (WORD));
	WORD *Pproc = (WORD *) alloca (n_pins * sizeof (WORD));
	int *Mpins = (int *) alloca (n_pins * sizeof (int));
	EVO_BaseMid **Mproc = (EVO_BaseMid **) alloca (n_pins * sizeof (EVO_BaseMid *));
        int Expect = (DoConnect ? EV_RES_CONN_DEF : EV_RES_DISCON_DEF);

	for (int ii = 0; ii < n_pins; ii++) {
	    int pin = pins[ii];
	    if (EV_CURTP -> GetResourceFlags (pin) & Expect) {
		EVO_SetupConnection *setup = (EVO_SetupConnection *) EV_CURTP -> GetSetupFunc (pin);
		tr_assert (setup != NULL);
	    	EVO_BaseMid *Mid = (DoConnect ? setup -> GetConnectPtr () : setup -> GetDisconnectPtr ());
	        tr_assert (Mid != NULL);
            if (Mid->GetMidPtr()) {
		    Mpins[n_MF] = pin;
		    Mproc[n_MF++] = Mid;
		}
	    }
	}
	if (n_PR > 0) {
	    ExecPinSetup ((WORD) n_PR, Ppins, Pproc);
	}
	if (n_MF > 0) {
            ExprArray In(BASE_SHARED_SHMINFO);
	    Expr *temp = new(BASE_SHARED_SHMINFO) Expr ();
	    tr_assert (temp != NULL);
	    temp -> FixType (EXPR_PIN);
	    In[0] = *temp;
	    for (int jj = 0; jj < n_MF; jj++) {
	    }
	    delete temp;
	}
    }
}

void EVR_RuntimeData::
ReportFlowExec (evo_flow_entry_point entry)
{
    if (entry > EVOF_NOT_ENTRY_POINT) {
	if (FlowExecStack[0] < (EVr_MAX_FLOW_STACK - 1)) {
	    FlowExecStack[0]++;
	    FlowExecStack[FlowExecStack[0]] = entry;
	}
    }
    else {			/* pop last one off stack */
        if (FlowExecStack[0] > 0)
	    FlowExecStack[0]--;
    }
}

void EVR_RuntimeData::
SetLastPatSetup (EVO_PatSetup *pat_setup, bool force_timing_reload)
{ 
    if (pat_setup != NULL) {
	int section_index = GetActiveSection ();
	if ((section_index > -1) && (section_index < EVr_RT_MAX_DIGITALS))
	    LastDigitalArray[section_index] = pat_setup; 
	else
	    LastDigitalArray[0] = pat_setup; 
    }
    else {
	if (force_timing_reload)    // LastDigital cleared out at ev_RunTime.Zap()
	    ForceTimingReload = true;
	else {    // Clear out the LastDigitalArray now.
	    for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++)
		LastDigitalArray[ii] = NULL;
	}
    }
}

void EVR_RuntimeData::
ReportDiagLoops(evR_DiagLoopDef *defs, int num)
{
    NDiagLoops = 0;
    EV_CURTP -> ClearDiagLoops();
    if ((defs != NULL) && (num > 0)) {
	int rnum = (num < EV_DIM(DiagLoops)) ? num : EV_DIM(DiagLoops);
	for (int ii = 0; ii < rnum; ii++) {
	    if ((defs[ii].Name != NULL) && (strlen(defs[ii].Name) > 0) && (defs[ii].LoopFunc != NULL)) {
		DiagLoops[NDiagLoops].Name = defs[ii].Name;
		DiagLoops[NDiagLoops].LoopFunc = defs[ii].LoopFunc;
	    	EV_CURTP -> AddDiagLoop(defs[ii].Name);
		NDiagLoops++;
	    }
	}
    }
}

int ev_usleep_to_nanosleep(int usecs);

boolean EVR_RuntimeData::
ExecuteDiagLoop(int which)
{
    if ((which >= 0) && (which < NDiagLoops) && (DiagLoops[which].LoopFunc != NULL) && (tr_sp->reset_flag == EVs_RUN_MODE)) {
	tr_sp->diag_loop_status = which + 1;	/* tell BreakpointTool which loop is executing and
						   release BreakpointTool to it's X loop */
	if (DiagLoops[which].LoopFunc(1)) {	/* Normal register loop */
						/* keep calling the function until the flag is reset */
	    while((tr_sp->reset_flag == EVs_RUN_MODE) && (tr_sp->diag_loop_status != 0)) {
		for (int ii = 0; ii < 100; ii++)
		    DiagLoops[which].LoopFunc(2);
		ev_usleep_to_nanosleep(100);
	    }
	    if (tr_sp->reset_flag == EVs_RUN_MODE)
		DiagLoops[which].LoopFunc(0);	/* allow function to reset the loop conditions */
	}
	else {					/* just wait for the flag to be reset */
	    while((tr_sp->reset_flag == EVs_RUN_MODE) && (tr_sp->diag_loop_status != 0))
		ev_usleep_to_nanosleep(1000);
	    if (tr_sp->reset_flag == EVs_RUN_MODE)
		DiagLoops[which].LoopFunc(0);	/* allow function to reset the loop conditions */
	}
	tr_sp->diag_loop_status = 0;		/* insure the flag is reset */
	return TRUE;
    }
    return FALSE;
}

void EV_BreakPoint (const char *name);		/* external reference */

void EVR_RuntimeData::
DiagBreakpoint(const char *str, const evR_DiagLoopDef *defs, int ndefs)
{
    ReportDiagLoops((evR_DiagLoopDef *)defs, ndefs);
    EV_BreakPoint(EV_NS(str));
    NDiagLoops = 0;
    EV_CURTP -> ClearDiagLoops();
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetActiveSection (int sec)
{
    if (sec != ActiveSection) {
	ActiveSection = -1;		// Defaults to invalid section
	if ((sec == EVr_INIT_ALL_SECTION_INFO) || (sec == EVr_INIT_PARTIAL_SECTION_INFO)) {
	    UTL_CTestSetActiveSection (-1);	// Reset the ActiveSection in UTL_PROPERTY and DynamicPin validation
	    memset (NumSectionPatSetups, char (0), sizeof (NumSectionPatSetups));
	    memset (DigitalIndex, char (-1), sizeof (DigitalIndex));
	    memset (TestMethodColumn, char (-1), sizeof (TestMethodColumn));
	    memset (ActiveExecEntryIndex, char (0), sizeof (ActiveExecEntryIndex));
	    memset (NumSectionStops, char (0), sizeof (NumSectionStops));
	    memset (ConnectedSyncRefLoaderId, char (-1), sizeof (ConnectedSyncRefLoaderId));
	    if (sec == EVr_INIT_ALL_SECTION_INFO) {
		memset (CurrentExecMode, char (EVP_ExecuteNormal), sizeof (CurrentExecMode));
		memset (KAModeRunCache, char (0), sizeof (KAModeRunCache));
		memset (BPChangeCache, char (0), sizeof (BPChangeCache));
                memset (HWMS_FlagDiff, char (0), sizeof (HWMS_FlagDiff));
                memset (HSIO_SD_SyncLine, char (0), sizeof (HSIO_SD_SyncLine));
	    } // if (sec == EVr_INIT_ALL_SECTION_INFO)
	}
	else {
	    if ((sec >= 0) && (sec < EVr_RT_MAX_DIGITALS)) {
		ActiveSection = sec;
		// Changing of section should update the active PatSetup object in TestProg
		EV_CURTP -> SetActivePatSetup (GetPatSetup (0));
	    }
	    // Update the ActiveSection in TestProg object as well
	    EV_CURTP -> SetActiveSection (ActiveSection);
	}
    }
}

/* ***************************************************************************** */

int EVR_RuntimeData::
GetActiveSection () const
{
    return ActiveSection;
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetActivePhase(int phase)
{
  // if EV_CURTP is null don't do anything
  // this can happen when called from the destructor for a static instance of 
  // RuntimeData (as discovered in an ART test that failed the build id check)
  if (EV_CURTP != NULL) {
    ActivePhase = phase;
    EV_CURTP->SetActivePhase(ActivePhase);
  }
}

/* ***************************************************************************** */

int EVR_RuntimeData::
GetNumPatSetups (int section) const
{
    int return_value = 0;
    if (section == -1) {
	return_value = NumPatSetups;
    }
    else if ((section >= 0) && (section < EVr_RT_MAX_DIGITALS)) {
	return_value = NumSectionPatSetups [section];
    }
    return (return_value);
}

/* ***************************************************************************** */

EVO_PatSetup *EVR_RuntimeData::
GetPatSetup (int which) const
{
    EVO_PatSetup *pat_setup = NULL;
    int section_index = GetActiveSection ();
    if (section_index != -1) {
        int digital_index = DigitalIndex[section_index];
        if ((digital_index >= 0) && (digital_index < EVr_RT_MAX_DIGITALS)) {
            EV_DigitalBase * ptr = digitals [digital_index];
            if (ptr)
                pat_setup = ptr -> GetPatSetup ();
            return pat_setup;
        }
    }
    EV_DigitalBase * ptr = digitals [which];
    if (ptr)
       pat_setup = ptr -> GetPatSetup ();
    return (pat_setup);
}


/* ***************************************************************************** */

EVO_PatSetup *EVR_RuntimeData::
GetLastPatSetup () const
{
    EVO_PatSetup *pat_setup = NULL;
    int section_index = GetActiveSection ();
	if ((section_index > -1) && (section_index < EVr_RT_MAX_DIGITALS))
    {
        if (LastDigitalArray[section_index])
            pat_setup = LastDigitalArray[section_index] -> GetPatSetup ();
    }
    else if (LastDigitalArray[0])   // By default return object at index 0
        pat_setup = LastDigitalArray[0] -> GetPatSetup ();

    return (pat_setup);
}

/* ***************************************************************************** */

boolean EVR_RuntimeData::
HasValidLastDigital () const
{
    boolean return_value = FALSE;
    int section_index = GetActiveSection ();
    if (section_index == -1) {
	// Only do this check if we are not under CTest context
	// For CTest, always return FALSE, so as it re-executes the context
    for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	if (LastDigitalArray[ii] != NULL) {
	    return_value = TRUE;
	    break;	// out of for (int ii = 0; ...) loop
	}
    }
    } // if (section_index == -1)
    return (return_value);
}

/* ***************************************************************************** */

boolean EVR_RuntimeData::
HasLastDigitalId (int id) const
{
    boolean return_value = FALSE;
    int section_index = GetActiveSection ();
    if (section_index == -1) {
	// Only do this check if we are not under CTest context
	// For CTest, always return FALSE, so as it re-executes the context
    for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	if (LastDigitalArray[ii] != NULL) {
	    if (LastDigitalArray[ii] -> GetDigitalId () == id) {
		return_value = TRUE;
		break;	// out of for (int ii = 0; ...) loop
	    }
	}
    }
    } // if (section_index == -1)
    return (return_value);
}

/* ***************************************************************************** */

ev_digital_base_change_enum EVR_RuntimeData::
GetLastDigitalChangeEnum () const
{
    ev_digital_base_change_enum return_value = EVDB_None;
    for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	if (LastDigitalArray[ii] != NULL) {
	    switch (LastDigitalArray[ii] -> GetDigControllerType ()) {
		case ev_Dig_VLSI:
		    return_value = (ev_digital_base_change_enum) (return_value | EVDB_Prev_was_VLSI);
		    break;
		case ev_Dig_MSD:
		    return_value = (ev_digital_base_change_enum) (return_value | EVDB_Prev_was_MSD);
		    break;
		default:
		    break;
	    }
	}
    }
    return (return_value);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetTestMethodColumn (int column)
{
    if (column != -1) {
	int section_index = GetActiveSection ();
	if (section_index != -1) {
	    TestMethodColumn[section_index] = column;
	}
	else {
	    TestMethodColumn[0] = column;
	}
    }
    else {
	memset (TestMethodColumn, char (-1), sizeof (TestMethodColumn));
    }
}

/* ***************************************************************************** */

int EVR_RuntimeData::
GetTestMethodColumn () const
{
    int return_value = -1;
    int section_index = GetActiveSection ();
    if (section_index != -1) {
	return_value = TestMethodColumn[section_index];
    }
    else {
	return_value = TestMethodColumn[0];
    }
    return (return_value);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetActiveExecEntryIndex (int exec_index)
{
    if (exec_index != -1) {
	int section_index = GetActiveSection ();
	if (section_index != -1) {
	    ActiveExecEntryIndex[section_index] = exec_index;
	}
	else {
	    ActiveExecEntryIndex[0] = exec_index;
	}
    }
    else {
	memset (ActiveExecEntryIndex, char (0), sizeof (ActiveExecEntryIndex));
    }
}

/* ***************************************************************************** */

int EVR_RuntimeData::
GetActiveExecEntryIndex () const
{
    int return_value = 0;
    int section_index = GetActiveSection ();
    if (section_index != -1) {
	return_value = ActiveExecEntryIndex[section_index];
    }
    else {
	return_value = ActiveExecEntryIndex[0];
    }
    return (return_value);
}

/* ***************************************************************************** */

bool EVR_RuntimeData::
IsCTestTriggerValid (evST_trigger_t trig_type, boolean display_error, const char *forced_resource_name) const
{
    bool trigger_valid = true;
    EVO_FlowNode *nfn = GetEVOFlowNode ();
    if (nfn != NULL) {
	BaseSymbol *exec = nfn -> GetExecuteObj ();
	if ((exec != NULL) && EVT_OBJ_IS_CTEST (exec)) {
	    EVO_CTest *ctest = (EVO_CTest *) exec;
	    trigger_valid = ctest -> IsTriggerValid (trig_type, display_error, forced_resource_name);
	}
    }
    return (trigger_valid);
}

void EVR_RuntimeData::
SetCurrentExecMode(EVP_ExecutionMode execmode, int segment_index)
{
    if ((execmode >= EVP_ExecuteNormal) && (execmode < EVP_END_EXECUTE_MODE)) {
	if ((segment_index < 0) || (segment_index > ev_MaxSegment)) {
	    segment_index = 0;  // For any invalid segment_index, default it to segment_index of 0.
	} // if ((segment_index < 0) || ...)
	int section_index = GetActiveSection ();
	if (section_index != -1) {
	    CurrentExecMode[section_index][segment_index + 0] = (unsigned8)execmode;
	    CurrentExecMode[section_index][segment_index + 1] = (unsigned8)EVP_END_EXECUTE_MODE;
	}
	else {
	    CurrentExecMode[0][segment_index + 0] = (unsigned8)execmode;
	    CurrentExecMode[0][segment_index + 1] = (unsigned8)EVP_END_EXECUTE_MODE;
	}
    }
    else {
	memset (CurrentExecMode, char (EVP_ExecuteNormal), sizeof (CurrentExecMode));
    }
}

/* ***************************************************************************** */

EVP_ExecutionMode EVR_RuntimeData::
GetCurrentExecMode(int segment_index) const
{
    EVP_ExecutionMode return_value = EVP_ExecuteNormal;
    if ((segment_index < 0) || (segment_index > ev_MaxSegment)) {
	segment_index = 0;  // For any invalid segment_index, default it to segment_index of 0.
    } // if ((segment_index < 0) || ...)
    int section_index = GetActiveSection ();
    if (section_index != -1) {
	return_value = (EVP_ExecutionMode)(CurrentExecMode[section_index][segment_index]);
    }
    else {
	return_value = (EVP_ExecutionMode)(CurrentExecMode[0][segment_index]);
    }
    return (return_value);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetKAModeRunCache(int kamode)
{
    if (kamode != -1) {
	int section_index = GetActiveSection ();
	if (section_index != -1) {
	     KAModeRunCache[section_index]= kamode;
	}
	else {
	    KAModeRunCache[0] = kamode;
	}
    }
    else {
	memset (KAModeRunCache, char (0), sizeof (KAModeRunCache));
    }
}


/* ***************************************************************************** */

void EVR_RuntimeData::
SetBPChangeCache(int changed)
{
    if (changed != -1) {
	int section_index = GetActiveSection ();
	if (section_index != -1) {
	     BPChangeCache[section_index]= changed;
	}
	else {
	    BPChangeCache[0] = changed;
	}
    }
    else {
	memset (BPChangeCache, char (0), sizeof (BPChangeCache));
    }
}


/* ***************************************************************************** */
// Access methods for HWMS flags that track whether all sites carry the same value in a Multisite context

void EVR_RuntimeData::
SetHWMS_FlagDiff (HWMS_FlagTypes flag, int different)
{
    if (different != -1) {
        int section_index = (GetActiveSection () != -1) ? GetActiveSection () : 0;
        if (flag == HWMS_Flag_All) {
            for (int ii = 0; ii < HWMS_Flag_Max; ii++)
                HWMS_FlagDiff[ii][section_index]= different;
        }
        else
            HWMS_FlagDiff[flag][section_index]= different;
    }
    else {
        if (flag == HWMS_Flag_All)
            memset (HWMS_FlagDiff, char (0), sizeof (HWMS_FlagDiff));
        else
            memset (HWMS_FlagDiff[flag], char (0), sizeof (HWMS_FlagDiff[flag]));
    }
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetTestDomainId (int test_domain_id)
{
    TestDomainId = test_domain_id;
} // EVR_RuntimeData::SetTestDomainId ()

/* ***************************************************************************** */

int EVR_RuntimeData::
GetTestDomainId () const
{
    return (TestDomainId);
} // EVR_RuntimeData::GetTestDomainId ()


/* ***************************************************************************** */

void EVR_RuntimeData::
SetLastBurstCycleCount(ev_SiteNumber site, unsigned int count)
{
    if (!EV_CURTP -> GetActiveSites ().IsSiteSet(site))
        return;
    LastBurstCycleCount[site] = count;
} // EVR_RuntimeData::SetLastBurstCycleCount

/* ***************************************************************************** */

unsigned int EVR_RuntimeData::
GetLastBurstCycleCount(ev_SiteNumber site) const
{
    if (!EV_CURTP -> GetActiveSites ().IsSiteSet(site))
        return 0;
    return LastBurstCycleCount[site];
} // EVR_RuntimeData::GetLastBurstCycleCount

/* ***************************************************************************** */

void EVR_RuntimeData::
EnableMeasureWaitTime(bool enabled) 
{ 
    MeasureWaitTime = enabled; 
} // EVR_RuntimeData::EnableMeasureWaitTime

  /* ***************************************************************************** */

bool EVR_RuntimeData::
IsMeasureWaitTimeEnabled() const 
{ 
    return MeasureWaitTime; 
} // EVR_RuntimeData::IsMeasureWaitTimeEnabled

/* ***************************************************************************** */

void EVR_RuntimeData::
AddWaitTime(double time) 
{ 
    if(MeasureWaitTime) {
	WaitTime += time; 
    }
} // EVR_RuntimeData::AddWaitTime

/* ***************************************************************************** */

double EVR_RuntimeData::
GetWaitTime() const
{ 
    if(MeasureWaitTime) {
	return WaitTime; 
    }
    else {
	return 0.0;
    }
} // EVR_RuntimeData::GetWaitTim

/* ***************************************************************************** */

void EVR_RuntimeData::
ResetWaitTime() 
{ 
    WaitTime = 0.0;; 
} // EVR_RuntimeData::ResetWaitTime

/* ***************************************************************************** */

void EVR_RuntimeData::
SetConnectedSyncRefLoaderId(int id)
{
    int section_index = GetActiveSection ();
    section_index = (section_index != -1) ? section_index : 0; // By default return object at index 0
    ConnectedSyncRefLoaderId[section_index] = id;

}

/* ***************************************************************************** */

int EVR_RuntimeData::
GetConnectedSyncRefLoaderId () const
{
    int section_index = GetActiveSection ();
    section_index = (section_index != -1) ? section_index : 0; // By default return object at index 0
    return ConnectedSyncRefLoaderId[section_index];
}

/* ***************************************************************************** */

void EVR_NestLevel::NTP () const         
{
extern int ev_i_am_ghost;

    if (ev_i_am_ghost) { 
    	if (EV_CURTP != NULL)  {
	    EV_CURTP -> SetExecNestLevel (nlevel); 
	}
    }
}

EVR_NestLevel::EVR_NestLevel () : nlevel (0)     
{ 
    NTP (); 
}

EVR_NestLevel::~EVR_NestLevel ()                 
{ 
    nlevel = 0; 
    NTP (); 
}

int EVR_NestLevel::operator=(int xx)            
{ 
    nlevel = xx; 
    NTP (); 
    return nlevel; 
}

int EVR_NestLevel::operator+=(int xx)            
{ 
    nlevel += xx; 
    NTP (); 
    return nlevel; 
}

int EVR_NestLevel::operator-=(int xx)            
{ 
    nlevel -= xx; 
    NTP (); 
    return nlevel; 
}

int EVR_NestLevel::operator*=(int xx)            
{ 
    nlevel *= xx; 
    NTP (); 
    return nlevel; 
}

int EVR_NestLevel::operator++()                  
{ 
    nlevel++; 
    NTP (); 
    return nlevel - 1; 
}

int EVR_NestLevel::operator--()                  
{ 
    nlevel--; 
    NTP (); 
    return nlevel + 1; 
}

int EVR_NestLevel::operator++(int)                  
{ 
    nlevel++; 
    NTP (); 
    return nlevel - 1; 
}

int EVR_NestLevel::operator--(int)                  
{
    nlevel--; 
    NTP (); 
    return nlevel + 1; 
}

/* ***************************************************************************** */

void EVR_DebuggerNestLevel::NTP () const         
{
    extern int ev_i_am_ghost;
    if (ev_i_am_ghost) { 
    	if (EV_CURTP != NULL)  {
		EV_CURTP -> SetCadenceExecNestLevel (nlevel);
	}
    }
}

EVR_DebuggerNestLevel::EVR_DebuggerNestLevel () :
    nlevel (0),
    CachedTPState(EV_TP_END, 1, 8)
{ 
    NTP (); 
}

EVR_DebuggerNestLevel::~EVR_DebuggerNestLevel ()                 
{ 
    nlevel = 0; 
    NTP (); 
}

int EVR_DebuggerNestLevel::operator=(int xx)            
{ 
    nlevel = xx;
    if (nlevel >= 0) {
	CachedTPState[nlevel] = EV_CURTP->GetState();
	TR_DEBUG4 (GHOST, BIT_7, FALSE, "(%s:%d) Set CachedTPState[%d] to %d",
		   __FILE__, __LINE__, nlevel, CachedTPState[nlevel]);
    }
    NTP (); 
    return nlevel; 
}

int EVR_DebuggerNestLevel::operator+=(int xx)            
{ 
    nlevel += xx;
    if (nlevel >= 0) {
	CachedTPState[nlevel] = EV_CURTP->GetState();
	EV_CURTP->SetState(EV_TP_CADENCE_BREAK);
	TR_DEBUG4 (GHOST, BIT_7, FALSE, "(%s:%d) Set CachedTPState[%d] to %d",
		   __FILE__, __LINE__, nlevel, CachedTPState[nlevel]);
    }
    NTP (); 
    return nlevel; 
}

int EVR_DebuggerNestLevel::operator-=(int xx)            
{
    if (nlevel >= 0) {
	EV_CURTP->SetState ((EV_TESTPROGSTATE)CachedTPState[nlevel]);
	TR_DEBUG4 (GHOST, BIT_7, FALSE, "(%s:%d) CachedTPState[%d] => EV_CURTP->SetState(%d)",
		   __FILE__, __LINE__, nlevel, CachedTPState[nlevel]);
	CachedTPState[nlevel] = EV_TP_END;
    }
    nlevel -= xx; 
    NTP (); 
    return nlevel; 
}

int EVR_DebuggerNestLevel::operator*=(int xx)            
{ 
    nlevel *= xx; 
    NTP (); 
    return nlevel; 
}

int EVR_DebuggerNestLevel::operator++()                  
{ 
    nlevel++;
    if (nlevel >= 0) {
	CachedTPState[nlevel] = EV_CURTP->GetState();
	EV_CURTP->SetState(EV_TP_CADENCE_BREAK);
	TR_DEBUG4 (GHOST, BIT_7, FALSE, "(%s:%d) Set CachedTPState[%d] to %d",
		   __FILE__, __LINE__, nlevel,  CachedTPState[nlevel]);
    }
    NTP (); 
    return nlevel - 1; 
}

int EVR_DebuggerNestLevel::operator--()                  
{
    if (nlevel >= 0) {
	EV_CURTP->SetState ((EV_TESTPROGSTATE)CachedTPState[nlevel]);
	TR_DEBUG4 (GHOST, BIT_7, FALSE, "(%s:%d) CachedTPState[%d] => EV_CURTP->SetState(%d)",
		   __FILE__, __LINE__, nlevel, CachedTPState[nlevel]);	
	CachedTPState[nlevel] = EV_TP_END;
    }
    nlevel--;
    NTP (); 
    return nlevel + 1; 
}

int EVR_DebuggerNestLevel::operator++(int)                  
{ 
    nlevel++;
    if (nlevel >= 0) {
	CachedTPState[nlevel] = EV_CURTP->GetState();
	EV_CURTP->NotifyState(EV_TP_CADENCE_BREAK);
	TR_DEBUG4 (GHOST, BIT_7, FALSE, "(%s:%d) Set CachedTPState[%d] to %d",
		   __FILE__, __LINE__, nlevel,  CachedTPState[nlevel]);
    }
    NTP (); 
    return nlevel - 1; 
}

int EVR_DebuggerNestLevel::operator--(int)                  
{
    if (nlevel >= 0) {
	EV_CURTP->NotifyState ((EV_TESTPROGSTATE)CachedTPState[nlevel]);
	TR_DEBUG4 (GHOST, BIT_7, FALSE, "(%s:%d) CachedTPState[%d] => EV_CURTP->NotifyState(%d)",
		   __FILE__, __LINE__, nlevel, CachedTPState[nlevel]);	
	CachedTPState[nlevel] = EV_TP_END;
    }
    nlevel--; 
    NTP (); 
    return nlevel + 1; 
}

/* ***************************************************************************** */
static ev_TM_LocalContext *LocalCxt[4];

ev_TM_LocalContext::
ev_TM_LocalContext () : Column (0)
{
    int offset = EV_CURTP->GetExecNestLevel() - 1;
    if ((offset >= 0) && (offset < 4))
	LocalCxt[offset] = this;
}

ev_TM_LocalContext::
~ev_TM_LocalContext ()
{
    int offset = EV_CURTP->GetExecNestLevel() - 1;
    if ((offset >= 0) && (offset < 4) && (LocalCxt[offset] == this))
	LocalCxt[offset] = NULL;
}

ev_TM_LocalContext *EVt_TM_LocalContext ()
{
    int offset = EV_CURTP->GetExecNestLevel() - 1;
    if ((offset < 0) || (offset >= 4))
	offset = 0;
    if ((LocalCxt[offset] == NULL) && (offset > 0)) {
        for (int xoff = offset - 1; xoff >= 0; xoff--)
            if (LocalCxt[xoff] != NULL)
                return LocalCxt[xoff];
        return NULL;
    }
    return LocalCxt[offset];
}

/* ***************************************************************************** */
#endif				       /* #if PHASE_EXEC_LIB */
