/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

    Module: NewFlowWalk.cxx

    Created: Shelley Jeng Dec.20, 1994

    Purpose: ev_exec action to walk the selected flow and do all load
        time actions such as pattern load, focus calibration, and
        stored_state generation.
	This file is based on the NewFlow object.

        History:
        9/25/95 -mpb- Updated DoFocusCalibration.
                      Commented out flow walk in boolean Flow::ExecPrep__vtl.
       04-07-97  RST  Added AutoProfiler.
       08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
                      NULL pointer.
       03-24-04  JT   Remove EVO_CalDataId
 ***************************************************************************/
#include <TestProg.hxx>
#include <RunTimeData.hxx>

#include <Profiler/Region_Timer.hxx>
#include <contextStack.hxx>
#include <Device.hxx>
#include <UTLErrorHandlerSA.hxx>
#include <EVO_GDT.hxx>
#include "thread_exception.hxx"
#include <evxa/ProgramControl.hxx>
#include <UTL_ModelInterface.h>
#include <unistd.h>
#if PHASE_EXEC_LIB
#include <PWTResolver.h>
#endif
#include "cosmlib/autolog/AutoLog.h"
#include <mutex>
using namespace LTXC; 			// All our code is in the LTXC namespace. (should be)

static unsigned32 evo_WalkInProgress  = 0;

namespace {
  // class to handle recursive tree walk
  class WalkInProgress {
    public:
      WalkInProgress(unsigned32 b) : bit(b) { evo_WalkInProgress |= bit; }
      ~WalkInProgress()                     { evo_WalkInProgress &= ~bit; }

    private:
      WalkInProgress();
      WalkInProgress(const WalkInProgress &);
      WalkInProgress &operator=(const WalkInProgress &);

      unsigned32 bit;
  };
};

#if PHASE_EXEC_LIB
#include <pthread.h>
#include <mtplib/mtp_client.hxx>
#include <etic/EVe_Utilities.hxx>


//the purpose of this variable is to handle evtc execution thread crash while in the
//middle of flow walk, because the bit is set in evo_WalkInProgress and not cleared
//(because the walk is not done yet), if crashed and continue, the new execution thread
//will see the bit is set and gives "recursive flow walk" warning
static pthread_t thr_id = (pthread_t)0; //init to non-exist thread id (default value)
#endif

static const char *evog_flow_walk_t_names[] = {
    "EVg_LOAD_PATTERN",
    "EVg_EVALUATE_PATTERN",
    "EVg_ALLOCATE_PATTERN",
    "EVg_EVALUATE_PATTERN_EXEC",
    "EVg_GENERATE_WAVEFORM",
    "EVg_PATTERN_RESYNC",
    "EVg_PATTERN_CLEAR",
    "EVg_ON_LOAD_EXEC",
    "EVg_TS_WF_RESOLVE_STAGE1",
    "EVg_TS_WF_RESOLVE_STAGE2",
    "EVg_CHANGE_PATTERN_RELOAD",
    "EVg_GET_PATTERN_RELOAD",
    "EVg_PROGRAM_VALIDATION",
    "EVg_ON_LOAD_MAKE_READY_TM",
    "EVg_GENERIC_WALK",
    "EVg_GENERIC_FUNCTION",
    "EVg_LICENSE_VALIDATE",
    "EVg_TESTER_RESOURCE_REPORT",
    "Out Of Range"
};

/* After the Walk of EVg_LICENSE_VALIDATE, the evDigBaseCache array will contain each unique
   DigitalBase (PatSeq or PatSetup) in the connect FlowNodes */
static VirtVPtrArray evDigBaseCache;
static int evNumDigBaseInCache = 0;
/* After the Walk of EVg_LICENSE_VALIDATE, the evFNDigBaseCache and evFNCache arrays will
   contain each EVO_FlowNode that contains a PatternSequence and it's associated PatternSequence. */
static VirtVPtrArray evFNDigBaseCache;
static VirtVPtrArray evFNCache;
static int evNFNCache = 0;

// Global mutex used to handshake between exec_thread and dlog_thread during running focus cal
// TODO SWARM: dlog_thread has been replaced by the new datalog threads, this mutex should not be useless.
std::recursive_mutex cal_notification_key;
typedef std::unique_lock<std::recursive_mutex> lock_type;

const char *
evoG_flow_walk_t_name (evG_flow_walk_t action)
{
    if ((action >= 0) && (action < EVg_MAX_WALK_INDEX))
	return evog_flow_walk_t_names[action];
    else
	return evog_flow_walk_t_names[EVg_MAX_WALK_INDEX];
}

/* ***************************************************************************** */

static EVO_FlowNode *evGetFirstValidPort(EVO_FlowNode *FN)
{
    if (FN != NULL) {
        int nch = FN -> NumOfChildren();
        for (int ii = 0; ii < nch; ii++) {
            if (FN -> GetChild(ii) != NULL)
                return FN -> GetChild(ii);
        }
    }
    return NULL;
}

static int evFindPort(EVO_FlowNode *from, EVO_FlowNode *to)
{
    if ((from != NULL) && (to != NULL)) {
        int NumPorts = from -> NumOfChildren();
        for (int ii = 0; ii < NumPorts; ii++)
            if (from -> GetChild(ii) == to)
                return ii;
    }
    return -1;
}

static int evDisconnectNode(EVO_FlowNode *from, EVO_FlowNode *to)
{
    if ((from != NULL) && (to != NULL)) {
        EVO_SubFlow *subflow = from -> GetSubFlowParent();
        EVO_SharedFlowNode *shared_fn = from -> GetSharedFlowNode();
        int port_number = evFindPort(from, to);
        if ((subflow != NULL) && (shared_fn != NULL) && (port_number >= 0)) {
            if (shared_fn -> GetExitPortMap(port_number) != NULL) {
                ev_InstanceExitPort *oldPort = from -> ObtainExitPort(port_number);
                int keepUIFPort = (oldPort != NULL) ? oldPort -> GetUIFPort() : -1;
                from -> CutNode(port_number);
                ev_InstanceExitPort *newPort = from -> ObtainExitPort(port_number);
                if (newPort != NULL)
                    newPort -> PutUIFPort(keepUIFPort);
                return port_number;
            }
        }
    }
    return -1;
}

static void evConnectNode(EVO_FlowNode *from, EVO_FlowNode *to, int port_number)
{
    if ((from != NULL) && (to != NULL) && (port_number >= 0)) {
        int to_state = to -> GetState();
        if (to_state >= 0)
            from -> PutNode(port_number, to_state);
    }
}

static void evRemoveNode(EVO_FlowNode *fn, EV_DigitalBase *dig_base)
{
    if ((dig_base != NULL) && (fn != NULL)) {
	BaseSymbol *tsymb = fn -> GetExecuteObj();
	const char *fn_name = fn -> GetName();
        fprintf(stdout, "Removing %s (%s) from flow due to license needs in Sequence or PatSetup %s\n", 
                        (fn_name != NULL) ? fn_name : "anonymous", EV_NS(tsymb -> GetName()), 
			EV_NS(dig_base -> GetName()));
        EVO_FlowNode *first_child = evGetFirstValidPort(fn);
        int first_child_state = (first_child != NULL) ? first_child -> GetState() : -1;
        int nparents = fn -> NumOfParents();
        VirtVPtrArray Par;
        int nump = 0;
        int ii = 0;
        for (ii = 0; ii < nparents; ii++)
            if (fn -> GetParent(ii) != NULL)
                Par[nump++] = fn -> GetParent(ii);
        EVO_SubFlow *subflow = fn -> GetSubFlowParent();
        if (subflow != NULL) {
            int start = subflow -> GetSharedSubFlow() -> GetStartState();
            EVO_FlowNode *startnode = subflow -> GetFlowNode(start);
            if (startnode == fn)
                subflow -> SetStartState(first_child_state);
        }
        for (ii = 0; ii < nump; ii++) {
            EVO_FlowNode *from = (EVO_FlowNode *)Par[ii].dref();
            int port_number = evDisconnectNode(from, fn);
            if (first_child != NULL)
                evConnectNode(from, first_child, port_number);
        }
    }
}

static void evModifyFlow(VirtVPtrArray &dig_bases, int ndig_bases)
{
    if (ndig_bases < 1)
	return;

    fprintf(stdout, "\n");
    for (int ii = 0; ii < ndig_bases; ii++) {
        EV_DigitalBase *dig_base = (EV_DigitalBase *)dig_bases[ii].dref();
	for (int zz = 0; zz < evNFNCache; zz++) {
	    if (evFNDigBaseCache[zz].dref() == dig_base) {
        	EVO_FlowNode *fn = (EVO_FlowNode *)evFNCache[zz].dref();
		evRemoveNode(fn, dig_base);
	    }
	}
    }
}

/* ***************************************************************************** */
#if PHASE_EXEC_LIB
static bool isFaprocRunning()
{
    std::string faPath("/opt/ltx/testers/");
    std::string tname(EV_CURTP->GetProgramControlPtr()->getTestheadConnection()->getName());
    faPath += tname;
    faPath += "/ports/Faproc";
    if (access(faPath.c_str(), F_OK) == -1) { // Faproc doesn't exist
	return false;
    }
    return true;
}
#endif
/* ***************************************************************************** */

void EV_NotifyBeginOfCalibration ()
{
#if PHASE_EXEC_LIB
    // Set the expression so you can wait for the expression to change
    const char* orig_val;
    Expr* gen_expr = BaseSymbol::ExprLookup( "TestProgData.ExternalResponseString" );
    if (NULL != gen_expr) {
	orig_val = gen_expr->GetValue(NATURAL_FORMAT);
	gen_expr->JamString("NONE");
    }
    
    // Send state notification for before cal.
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_BEGIN_CALIBRATION, "Begin Calibration");

    // Check if faproc is running.  If it is not running then continue.
    // Otherwise wait for faproc to tell utlrt that it is done with
    // Before Cal.


    if (true == isFaprocRunning()) {
        {
            // Following mutex is used to handshake between exec_thread and dlog_thread.
            // There are some situation when shared memory should be released from
            // this process (i.e. evtc) so that other process say EIM_Proc can do its job.
            // During this time if dlog_thread wants to get shared memory it will
            // fail. So dlog_thread and this thread (i.e. main_exec) need to snychronize 
            // to use shared memory. This has been done using cal_notification_key mutex.

            // TODO SWARM: dlog_thread has been replaced by the new datalog threads, this mutex should not be useless.

            lock_type mutex_lock(cal_notification_key);

            { // Additional block to keep mutex in order
                // wait for EIM_Proc to report it is done with BEFORE_CAL
                // There's no timeout set/changed so just work on top loop.
                SharedMemory::reverse_lock reverseShmLock;
		
		// wait up to 100sec for a response then just continue to avoid a hang.
		// In IMA mode with OnLoad this is the 1st sync point and I have seen
		// differneces of up to 46 secs from Mod0 to Mod2 sending the state 
		// notification.  Thus the long max wait.
		// If the notifications come earlier this will continue earlier 
		// and not wait the entire 100sec.
		bool done = false;
		int cnt = 0;
		int MAX_COUNT = 5;
		if (true == tr_sp->InMIMAMode()) {
		    MAX_COUNT = 100;
		}
		while ((false == done) && (cnt++ < MAX_COUNT)) {
		    if (NULL != gen_expr) {
			SharedMemory::lock shmLock;
			const char* val = gen_expr->GetValue(NATURAL_FORMAT);
			if (strcmp(val, "BEGIN_CAL_DONE") == 0)
			    done = true;
		    }
		    if (false == done) 
			sleep(1);
		}
		
            }
        }
    }

    // set the expr back to what it was.
    if (NULL != gen_expr) {
	gen_expr->JamString(orig_val);
    }

#endif
}


/* ***************************************************************************** */
void EV_NotifyEndOfCalibration ()
{
#if PHASE_EXEC_LIB
    // Set the expression so you can wait for the expression to change
    const char* orig_val;
    Expr* gen_expr = BaseSymbol::ExprLookup( "TestProgData.ExternalResponseString" );
    if (NULL != gen_expr) {
	orig_val = gen_expr->GetValue(NATURAL_FORMAT);
	gen_expr->JamString("NONE");
    }

    // Send state notification for before cal.
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_CALIBRATING_DONE, "Calibrating Done");

    // Check if faproc is running.  If it is not running then continue.
    // Otherwise wait for faproc to tell utlrt that it is done with
    // Before Cal.

    if (true == isFaprocRunning()) {
        {
            // Following mutex is used to handshake between exec_thread and dlog_thread.
            // There are some situation when shared memory should be released from
            // this process (i.e. evtc) so that other process say EIM_Proc can do its job.
            // During this time if dlog_thread wants to get shared memory it will
            // fail. So dlog_thread and this thread (i.e. main_exec) need to snychronize 
            // to use shared memory. This has been done using cal_notification_key mutex.

            // TODO SWARM: dlog_thread has been replaced by the new datalog threads, this mutex should not be useless.

            lock_type mutex_lock(cal_notification_key);

            { // Additional block to keep mutex in order
                // wait for EIM_Proc to report it is done with AFTER_CAL
                // There's no timeout set/changed so just work on top loop.
                SharedMemory::reverse_lock reverseShmLock;
  
		// wait up to 100sec for a response then just continue to avoid a hang.
		bool done = false;
		int cnt = 0;
		int MAX_COUNT = 5;
		if (true == tr_sp->InMIMAMode()) {
		    MAX_COUNT = 100;
		}
		while ((false == done) && (cnt++ < MAX_COUNT)) {
		    if (NULL != gen_expr) {
            SharedMemory::lock shmLock;
			const char* val = gen_expr->GetValue(NATURAL_FORMAT);
			if (strcmp(val, "END_CAL_DONE") == 0)
			    done = true;
		    }
		    if (false == done) 
			sleep(1);
		}
            }
        }
    }
    // set the expr back to what it was.
    if (NULL != gen_expr) {
	gen_expr->JamString(orig_val);
    }

#endif
}


/* ***************************************************************************** */

EV_TESTPROGSTATE 
evoF_SetTPState (EV_TESTPROGSTATE new_state, EV_TP_NOTIFY_TY nflag)
{
    EV_TESTPROGSTATE SaveState = EV_CURTP -> GetState ();
    EV_CURTP -> SetState (new_state);
    EV_CURTP -> Notify (nflag, 0, 0);
    return SaveState;
}

/* ***************************************************************************** */

EV_TESTPROGSTATE 
evoF_ProcessTPState (EV_TESTPROGSTATE old, evG_flow_walk_t action)
{
    switch (action) {
	case EVg_EVALUATE_PATTERN:
	case EVg_ALLOCATE_PATTERN:
	case EVg_EVALUATE_PATTERN_EXEC:
	case EVg_LOAD_PATTERN:
	if (old == EV_TP_READY)
	    return evoF_SetTPState (EV_TP_PATLOADING, EV_TP_NT_PATLOAD);
	else
	    return evoF_SetTPState (old, EV_TP_NT_ENDPATLOAD);
    case EVg_GENERATE_WAVEFORM:
    case EVg_TS_WF_RESOLVE_STAGE1:
    case EVg_TS_WF_RESOLVE_STAGE2:
	if (old == EV_TP_READY)
	    return evoF_SetTPState (EV_TP_RESOLVING, EV_TP_NT_STARTRESOLVE);
	else
	    return evoF_SetTPState (old, EV_TP_NT_ENDRESOLVE);
    default:
	return EV_TP_READY;
    }
}

/* ***************************************************************************** */

void EVO_FlowNode::
GenericWalk__vtl ()
{
    BaseSymbol *symb = GetExecuteObj();
    if (symb != NULL) {
	switch (symb -> GetType ()) {
	    case EV_CTEST:
	    case EV_ETEST:
	    case EV_UTEST:
	    {
		EVO_Test *test = ((EVO_Test *) symb);
#if PHASE_EXEC_LIB
		if (EV_CURTP -> HasGenericWalkExecuteFlags (ev_GWE_ExecSpecs) == TRUE) {
		    ExecSpec ();
		}
		if (EV_CURTP -> HasGenericWalkExecuteFlags (ev_GWE_ExecMasks) == TRUE) {
		    test -> ExecMasks ();
		}
#endif
		EV_CURTP -> GenericWalkProcessObject (test);
	    }
	    break;
	}
    }
}

/* ***************************************************************************** */

class SetEntryPoint	// This helps to make code exception safe.
{
public:
    SetEntryPoint(EVO_Test *test, evm_BaseTestMethod::TMFunction epoint) : test(test)
    {
	old = test->GetEntryPoint();
	test->SetEntryPoint(epoint);
    }

    ~SetEntryPoint()
    {
	test->SetEntryPoint(old);
    }

private:
    EVO_Test *test;
    evm_BaseTestMethod::TMFunction old;
};

//
// Simple class for modifying the scoping of PWTResolve. This cannot
// be a parameter passed to UpdatePWT because UpdatePWT is called from
// a variety of places (notably pattern execution) and we want to make
// sure that within the scope of the on load flow execution (for example)
// we always do a PWT resolve only on the on load flow.
class ScopePWT
{
public:
    enum PWTScope
    {
        PWTScopeActiveFlow,  // perform PWTResolve on the entire active flow (all subflows)
        PWTScopeOnLoad,      // perform PWTResolve on the ON_LOAD flow
        PWTScopeCalibration  // perform PWTResolve on the USR_CAL flow
    };
    static PWTScope GetPWTScope() { return m_pwtscope; }
    ScopePWT (PWTScope new_pwtscope)
    {
        m_oldpwtscope = m_pwtscope;
        m_pwtscope = new_pwtscope;
        // changing the scoping invalidates the PWT resolve so flag it dirty.
        if (m_oldpwtscope != new_pwtscope)
            EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE);
    }
    ~ScopePWT () 
    { 
        // changing the scoping invalidates the PWT resolve so flag it dirty.
        if (m_oldpwtscope != m_pwtscope)
            EV_CURTP->SetChangeFlags(EVG_PWT_CHANGE);
        m_pwtscope = m_oldpwtscope; 
    }

private:
    static PWTScope m_pwtscope;
    PWTScope m_oldpwtscope;
};

// instantiate and initialize class static variable
ScopePWT::PWTScope ScopePWT::m_pwtscope = ScopePWT::PWTScopeActiveFlow;

/* ***************************************************************************** */
// Bring PWT up to date for the flow
void EVO_Flow::
UpdatePWT (bool execute_on_previous_failure, bool loadActivePatSetup)
{
#if PHASE_EXEC_LIB
    if (EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE) || (execute_on_previous_failure && PWTResolver::GetPWTResolverStatus() == false))
    {
        TR_DEBUG1 (PAT_SETUP, BIT_4, 0, "%s", __PRETTY_FUNCTION__);

        bool waveformOnly = false; // execute only the waveform compile if true, do not load patterns
        EVO_Flow *ActiveFlow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
        if (!ActiveFlow)
            return;
        Region_Timer rt( "EVO_Flow::UpdatePWT", __FILE__, __LINE__, ActiveFlow );

        // Save the active FlowNode object
        EVO_FlowNode *flow_node = EV_CURTP->GetActiveEVOFlowNode();
        //
        // Build the list of patsetups with a flow walk
        PWTResolver::Instance()->Clear();
        //
        // Scope the PWT resolve to the flow we are going to execute.
        ScopePWT::PWTScope pwtScope = ScopePWT::GetPWTScope();
        if (pwtScope == ScopePWT::PWTScopeActiveFlow)
        {
            ActiveFlow->Walk(EVg_SUBMIT_PWT_OBJECTS);
        }
        else
        {
            EVO_SubFlow * subflow = NULL;
            switch (pwtScope)
            {
            case ScopePWT::PWTScopeOnLoad: subflow = ActiveFlow->GetEntryPoint(EVOF_ON_LOAD); break;
            case ScopePWT::PWTScopeCalibration: 
                {
                    waveformOnly = true; // only do waveform compile for calibration flow, do not load patterns
                    subflow = ActiveFlow->GetEntryPoint(EVOF_USR_CAL); 
                    break;
                }
            }
            if (subflow)
                subflow->Walk(EVg_SUBMIT_PWT_OBJECTS);
            else // this flow does not exist
                return;
        }
        //
        // Add current node to the list in case it is not part of the flow
        BaseSymbol *symb = flow_node ? flow_node->GetExecuteObj() : NULL;
        ev_type type = symb ? symb->GetType() : EV_NOTHING;
        if (
            type == EV_CTEST || type == EV_ETEST || type == EV_UTEST)
        {
            EVO_Test *test = static_cast<EVO_Test *>(symb);
            test -> SubmitPWTObjectsForFlowNode (flow_node);
        }
        //
        // PWTResolver could throw exceptions, aborting this function. Clear the flag now in case that happens
        EV_CURTP->ResetChangeFlags(EVG_PWT_CHANGE);

        if (waveformOnly)
            PWTResolver::Instance()->ExecuteWFCompile();
        else
            PWTResolver::Instance()->Execute();
	extern bool LtxUnitTestProgram;
	if (PWTResolver::GetVecLicenseError() == false || LtxUnitTestProgram ==false)
	    EV_CURTP->ResetChangeFlags(EVG_PWT_CHANGE); // reset the flag again, since PWTResolve could have set it dirty
        //
        // Validate licensing
        evLicenseState licenseState = ActiveFlow->ValidateLicense(TRUE);
        if (licenseState != evLicensePass)
        {

            char buff1[8192], buff2[8192];
            // Issue a message for the worst license offense.
            if (licenseState & evLicenseError)
            {
                sprintf(buff1, "Flow %s does not conform to the tester license. Test execution",
                        EV_NS(ActiveFlow->GetDisplayName()));
                sprintf(buff2, "will be denied. Please check your transcript for details.");
                int ans = tr_error_handler(ERR_YES_NO, NEW_FLOW, ERR_TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                                           buff1, buff2, "Do you want to abort pattern load while you correct the issue?");
                if (ans)
                    return;
            }
            else if (licenseState & evLicenseWarning)
            {
                sprintf(buff1, "Flow %s does not conform to the tester license. Please check your "
                        "transcript for details. Test execution will be allowed, however, "
                        "a subsequent Unison release will promote this condition from a "
                        "WARNING message to an ERROR message. At which Test execution will be denied.",
                        EV_NS(ActiveFlow->GetDisplayName()));

                tr_error_handler(ERR_CONTINUE, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                                 buff1);
            }
            else if (licenseState & evLicenseAdvisory)
            {
                sprintf(buff1, "Flow %s does not conform to the tester license. Please check your "
                        "transcript for details. Test execution will be allowed, however, "
                        "a subsequent Unison release will promote this condition from an "
                        "ADVISORY message to a WARNING or ERROR message.",
                        EV_NS(ActiveFlow->GetDisplayName()));

                tr_error_handler(ERR_ADVISORY, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                                 buff1);
            }
        }
        //
        // If this flag is set and there is an active patsetup object, load the timing and pin modes
        // into the hardware.
        // This should be used only within a test block as the result of incremental edits.
        if (loadActivePatSetup)
        {
            EVO_PatSetup* patSetup = EV_CURTP->GetActivePatSetup();
            if (patSetup)
            {
                static_cast<BaseSymbol *>(patSetup)->Execute();   // load low speed pin modes
                patSetup->LoadTiming(); // execute the MCL to load timing
            }

        }
        //
        // Restore context
        // PAR - HELP, this function throws an error when called. It has been removed everywhere else it's
        // being called. At this point I do not know whether it is necessary or not.
        // If the concurrent test context is not being properly restored then we will have to fix this
        // and put it back.
//         if (flow_node != NULL)                  // Enable Test Segment Context, before Active Context
//             flow_node->EnableTestSegmentContext();

    }
    else if (PWTResolver::GetPWTResolverStatus() == false)
    {
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "Flow execution cannot continue because the previous timing resolve was not successful. Please fix any timing resolver errors before continuing.");
    }
#endif
}


/* ***************************************************************************** */
/* Process the FlowNode and walk it's exit ports */

void EVO_FlowNode::
Walk (evG_flow_walk_t action, unsigned32 counterVal)
{
   Region_Timer rt( "EVO_FlowNode::Walk", __FILE__, __LINE__, this );
    tr_check_shm_sem_c ShmSem (__FILE__, __LINE__);
    TR_DEBUG4 (GHOST, BIT_16, FALSE, "Enter EVO_FlowNode::Walk(%s, %X) at %X, %s",
	       evoG_flow_walk_t_name (action), counterVal, this, to_cmd_line ());

    if (node_visited[action] == counterVal)
	return;
				  //recursive call
    node_visited[action] = counterVal;

    BaseSymbol *symb	 = GetExecuteObj();
    if (symb != NULL)
	switch (symb -> GetType ()) {
	  case EV_CTEST:
	  case EV_ETEST:
	  case EV_UTEST:
	    {
	      EVO_Test *test = ((EVO_Test *) symb);
	      switch (action) {
#if PHASE_EXEC_LIB
		case EVg_PATTERN_RESYNC:
		  test -> PatternResync ();
		  break;
		case EVg_ON_LOAD_EXEC:
		{
                    evm_BaseTestMethod::EVt_MethodStages old_stage = evm_BaseTestMethod::current_stage;
                    evm_BaseTestMethod::current_stage = evm_BaseTestMethod::EVt_PRE_SETUP;
		    SetEntryPoint sep(test, evm_BaseTestMethod::STARTUP);
		    Execute();
                    evm_BaseTestMethod::current_stage = old_stage;

		}
		break;
		case EVg_PROGRAM_VALIDATION:
		{
		    ProgramValidateTransport *trans_obj = (ProgramValidateTransport *)ev_RunTime.GetTransportObject();
		    if ((trans_obj != NULL) && (trans_obj->abort == FALSE)) {
			boolean return_value = ProgramValidate(trans_obj);
			trans_obj->result &= return_value;
			if ((trans_obj->result == FALSE) && (trans_obj->abort_mode == EVC_ABORT_ON_ERROR)) {
			    trans_obj->abort = TRUE;
			    return;
			}
		    }
		}
		break;
                case EVg_TESTER_RESOURCE_REPORT:
                {
                    GetCompileInfoTransport *trans_obj = (GetCompileInfoTransport *)ev_RunTime.GetTransportObject();
                    if ((trans_obj != NULL) /* && (trans_obj->abort == FALSE) */ ) {
			boolean return_value = GetCompileInfo(trans_obj);
			trans_obj->result &= return_value;
                    }
                }
                break;
		case EVg_ON_LOAD_MAKE_READY_TM:
		{
		    SetEntryPoint sep(test, evm_BaseTestMethod::MAKE_READY);
		    Execute();
		}
		break;
#endif
		case EVg_CHANGE_PATTERN_RELOAD:
		{
		    boolean reload_flag = EV_CURTP->GetForcePatternReloadFlag();
		    test -> SetForcePatternReload (reload_flag);
		}
		break;
		case EVg_GET_PATTERN_RELOAD:
		{
		    EVP_OverrideMode return_value = test -> GetForcePatternReload ();
		    EV_CURTP->UpdateForcePatternReloadStatus(return_value);
		}
		break;
		case EVg_GENERIC_WALK:
		{
		    EV_CURTP -> GenericWalkProcessObject (this);
		}
		break;
                 case EVg_GENERIC_FUNCTION:
                 {
#if PHASE_EXEC_LIB
                    if( EV_CURTP->HasGenericWalkExecuteFlags( ev_GWE_ExecSpecs ))
                       ExecSpec();
                    if( EV_CURTP->HasGenericWalkExecuteFlags( ev_GWE_ExecMasks ))
                       test->ExecMasks();
                    (*ev_RunTime.GetGenericFunction())();
#endif
                 }
                 break;
                case EVg_LICENSE_VALIDATE:
                {
		    if (test != NULL) {
			int num_setup = test -> GetNumOfSetupObjects(EVT_ON_ENTRY);
			for (int ii = 0; ii < num_setup; ii++) {
			    BaseSymbol *obj = test -> GetSetupObject (EVT_ON_ENTRY, ii);
			    if ((obj != NULL) && ((obj -> GetType() == EV_PAT_SEQ) || (obj -> GetType() == EV_PAT_SETUP))) {
				boolean found = FALSE;
				for (int zz = 0; zz < evNumDigBaseInCache; zz++) {
				    if (evDigBaseCache[zz].dref() == obj) {
					found = TRUE;
					break;
				    }
				}
				if (found == FALSE) {
				    evDigBaseCache[evNumDigBaseInCache++] = obj;
				}
				evFNDigBaseCache[evNFNCache] = obj;
				evFNCache[evNFNCache++] = this;
			    }
			}
		    }
                }
                break;
          case EVg_SUBMIT_PWT_OBJECTS:
              {
#if PHASE_EXEC_LIB
                  test -> SubmitPWTObjectsForFlowNode (this); // Submit Mask and PatSetup
#endif
                  break;
              }
		case EVg_MAX_WALK_INDEX:
		default:
		  break;
	      }
	    }
	    break;
	  case EV_FLOW:
	    ((EVO_Flow *) symb) -> WalkTrees (action);
#if PHASE_EXEC_LIB
	    if ((action == EVg_ON_LOAD_MAKE_READY_TM) &&
		(evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)) {
		// Generate Stored-States for the SubFlow's Entry/Exit MCL's.
		PreExec();
		if (EntryMcl.NeedToRun()) {
		    /* Send the stuff from the entry objects down to the tester */
		    EntryMcl.Execute();
		}
		ExitMcl.ExecStoredState();
		if (ExitMcl.NeedToRun())
		{
		    // Send the stuff from the exit
		    // objects down to the tester. This is
		    // normally done to power down
		    // the device. 
		    ExitMcl.Execute();
		}
	    }
#endif
	    break;
	  case EV_BIN:
#if PHASE_EXEC_LIB
             if( action == EVg_GENERIC_FUNCTION )
                (*ev_RunTime.GetGenericFunction())();

	    if ((action == EVg_ON_LOAD_MAKE_READY_TM) &&
		(evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)) {
		// Generate Stored-States for the SubFlow's Entry/Exit MCL's.
		PreExec();
		if (EntryMcl.NeedToRun()) {
		    /* Send the stuff from the entry objects down to the tester */
		    EntryMcl.Execute();
		}
		ExitMcl.ExecStoredState();
		if (ExitMcl.NeedToRun())
		{
		    // Send the stuff from the exit
		    // objects down to the tester. This is
		    // normally done to power down
		    // the device. 
		    ExitMcl.Execute();
		}
	    }
#endif
	    break;
	  case EV_SUBFLOW:
	    ((EVO_SubFlow*) symb)->Walk(action);
#if PHASE_EXEC_LIB
	    if ((action == EVg_ON_LOAD_MAKE_READY_TM) &&
		(evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)) {
		// Generate Stored-States for the SubFlow's Entry/Exit MCL's.
		PreExec();
		if (EntryMcl.NeedToRun()) {
		    /* Send the stuff from the entry objects down to the tester */
		    EntryMcl.Execute();
		}
		ExitMcl.ExecStoredState();
		if (ExitMcl.NeedToRun())
		{
		    // Send the stuff from the exit
		    // objects down to the tester. This is
		    // normally done to power down
		    // the device. 
		    ExitMcl.Execute();
		}
	    }
#endif
	    break;
	default:
	    {
		EVO_SubFlow*  parent_flow = GetSubFlowParent();
		EV_WARNING8 (FALSE,
			     "Illegal Object type (%s) in SubFlow %s.\n"
			     "This node is ignored.\nNode's Name = %s, Object's Name = %s, "
			     "Coordinates = %d,%d\nTestID = %s, Id = %s",
			     EV_NS(ev_GetTypeStr (symb -> GetType ())),
			     EV_NS((parent_flow == NULL) ? "UNKNOWN" : parent_flow->GetFullName()),
			     EV_NS(GetFullName()),
			     EV_NS(symb -> GetName()), GetX(), GetY(),
			     EV_NS(GetTestIDExpr()->GetString()), EV_NS(Id()));
		break;
	    }
	    
	}

    int NumPorts = NumOfChildren ();
    for (int ii = 0; ii < NumPorts; ii++)
			//walk each exit port
    {
	EVO_FlowNode* child = GetChild (ii);
	if (child != NULL) {
#if PHASE_EXEC_LIB
	    EVO_FlowNode *old_node = ev_RunTime.GetEVOFlowNode ();
	    ev_RunTime.RegisterFlowNode (child);
#endif
	    child -> Walk (action, counterVal);
#if PHASE_EXEC_LIB
	    ev_RunTime.RegisterFlowNode (old_node);
#endif
	}
    }

    TR_DEBUG3 (GHOST, BIT_16, FALSE, "Exit  FlowNode:Walk(%s) at %X, %s",
	       evoG_flow_walk_t_name (action), this, to_cmd_line ());
}

/* ***************************************************************************** */
/* Walk all nodes under a Flow */

void EVO_Flow::
WalkTrees (evG_flow_walk_t action)
{
	Region_Timer rt( "EVO_Flow::WalkTrees", __FILE__, __LINE__, this );
	TR_DEBUG3 (GHOST, BIT_16, FALSE, "Enter EVO_Flow::WalkTrees(%s) at %X, %s",
			   evoG_flow_walk_t_name (action), this, to_cmd_line ());

	for (int ii = EVOF_ON_START; ii < EVOF_LAST_EVENT; ii++)
	{
		LTXC::Exception::ThrowExceptionOnReset();

		//this will walk all defined flows
		EVO_SubFlow * subflow = GetEntryPoint((evo_flow_entry_point)(ii));
		if (subflow != NULL)
			subflow -> Walk (action);
	}

	TR_DEBUG3 (GHOST, BIT_16, FALSE, "Exit  EVO_Flow::WalkTrees(%s) at %X, %s",
			   evoG_flow_walk_t_name (action), this, to_cmd_line ());
}

/* ***************************************************************************** */

void EVO_Flow::
Walk (evG_flow_walk_t action)
{
   Region_Timer rt( "EVO_Flow::Walk", __FILE__, __LINE__, this );
    tr_check_shm_sem_c ShmSem (__FILE__, __LINE__);
    TR_DEBUG4 (GHOST, BIT_16, FALSE, "Enter Flow:Walk(%s) of %s at %X, %s",
	       evoG_flow_walk_t_name (action), GetName (), this, to_cmd_line ());

#if PHASE_EXEC_LIB
    // making sure that with EVg_GENERIC_FUNCTION, we do have the active Generic
    // Function in place
    if(( action == EVg_GENERIC_FUNCTION ) &&
       ( ev_RunTime.GetGenericFunction() == NULL ))
    {
       char err_str[256];
       sprintf( err_str, "Walking flow, %s, with action %s requires a function "
                "to be executed, but the function is NULL.  No walk will be "
                "done.", GetName(), evoG_flow_walk_t_name( action ));
       UTL_ReportError( UTL_ERR_GENERIC_WARNING, err_str, NEW_FLOW, __FILE__,
                        __LINE__ );
       return;
    }

    // This is entry point for all the FlowWalks. Ensure that for each
    // separate flow-walk, we do not have LastPSeq set (used by Execute()
    // method of WFCompiler). Cache and restore back LastPSeq at end of the
    // function. Before calling WalkTrees() clear the LastPSeq to NULL.
    EVR_RuntimeData Backup = ev_RunTime;
    EV_DigitalBase *saved_digital_base_ptr = EV_CURTP -> GetActiveDigital ();
    ev_RunTime.SetLastPatSetup (NULL);
    TR_DEBUG4 (GHOST, BIT_16, FALSE, "Before WalkTrees(%s) of %s at 0x%X, %s",
	       evoG_flow_walk_t_name (action), GetName (), this, to_cmd_line ());

#endif

    unsigned32 bit = (1 << action);
    
#if PHASE_EXEC_LIB
    //give warning only if it's same thread, if it's a different thread, that means the previous execution
    //thread crashed and we have reset and restarted, we should clear all the bits in evo_WalkInProgress
    //Note that SPR 111389, after thread crashed/abort, then reset, user decides unload
    //     and load program, we should reset all the bits in the evo_WalkInProgress    
    //     as well.( action == EVg_ON_LOAD_EXEC )                 
    TR_DEBUG6 (GHOST, BIT_16, FALSE, "EVO_Flow::Walk(), action = %s, FlowName = %s, \n       bit = 0x%X, evo_WalkInProgress = 0x%X, thr_id = 0x%X, pthread_self() = 0x%X",
	       evoG_flow_walk_t_name (action), GetName (), bit, evo_WalkInProgress, thr_id, pthread_self());
    if ((!pthread_equal(thr_id, pthread_self())) || (action == EVg_ON_LOAD_EXEC))
        {
        evo_WalkInProgress = 0;
        thr_id = pthread_self(); //save new thread ID
        TR_DEBUG6 (GHOST, BIT_16, FALSE, "EVO_Flow::Walk(), action = %s, FlowName = %s, \n Reset all, bit = 0x%X, evo_WalkInProgress = 0x%X, thr_id = 0x%X, pthread_self() = 0x%X",
	       evoG_flow_walk_t_name (action), GetName (), bit, evo_WalkInProgress, thr_id, pthread_self());
        }
#endif
    
    EV_ASSERT1 (((evo_WalkInProgress & bit) == 0), "Recursive call of EVO_Flow::Walk(%s) encountered",
		evoG_flow_walk_t_name (action));

  {
    WalkInProgress prog(bit); // destructor will clear the bit

    TR_DEBUG4 (GHOST, BIT_16, FALSE, "EVO_Flow::Walk(), action = %s, FlowName = %s, \n Assigned with action bit = 0x%X, evo_WalkInProgress = 0x%X ",
	       evoG_flow_walk_t_name (action), GetName (), bit, evo_WalkInProgress);
    EV_TESTPROGSTATE SaveState = evoF_ProcessTPState (EV_TP_READY, action);

    WalkTrees (action);

    if (SaveState != EV_TP_READY)
	evoF_ProcessTPState (SaveState, action);
  }
    

#if PHASE_EXEC_LIB
    TR_DEBUG6 (GHOST, BIT_16, FALSE, "EVO_Flow::Walk(), action = %s, FlowName = %s, \nMaskOff bit = 0x%X, evo_WalkInProgress = 0x%X, thr_id = 0x%X, pthread_self() = 0x%X",
	       evoG_flow_walk_t_name (action), GetName (), bit, evo_WalkInProgress, thr_id, pthread_self());
    TR_DEBUG4 (GHOST, BIT_16, FALSE, "After WalkTrees(%s) of %s at 0x%X, %s, Restoring ev_RunTime.LastPSeqArray ()",
	       evoG_flow_walk_t_name (action), GetName (), this, to_cmd_line ());
    // Restore back the RunTimeObject
    ev_RunTime = Backup;
    EV_CURTP -> SetActiveDigital (saved_digital_base_ptr);
#endif

    TR_DEBUG4 (GHOST, BIT_16, FALSE, "Exit  Flow:Walk(%s) of %s at %X, %s",
	       evoG_flow_walk_t_name (action), GetName (), this, to_cmd_line ());
}


#ifdef PHASE_EXEC_LIB
class RegisterFlowNode	// Exception safe.
{
public:
	RegisterFlowNode(EVO_FlowNode *flowNode)
	{
		oldNode = ev_RunTime.GetEVOFlowNode();
		ev_RunTime.RegisterFlowNode(flowNode);
	}

	~RegisterFlowNode()
	{
		ev_RunTime.RegisterFlowNode(oldNode);
	}

private:
	EVO_FlowNode *oldNode;
};
#endif // PHASE_EXEC_LIB


/* ***************************************************************************** */
/* Process the SubFlow Walk and make appropriate action */

void EVO_SubFlow::
Walk (evG_flow_walk_t action)
{
   Region_Timer rt( "EVO_SubFlow::Walk", __FILE__, __LINE__, this );
    tr_check_shm_sem_c ShmSem (__FILE__, __LINE__);
    TR_DEBUG3 (GHOST, BIT_16, FALSE, "Enter EVO_SubFlow::Walk(%s) at %X, %s",
	       evoG_flow_walk_t_name (action), this, to_cmd_line ());

    int StartState = GetSharedSubFlow () -> GetStartState ();
    EVO_FlowNode *FN = GetFlowNode (StartState);
    if (FN != NULL) {
#if PHASE_EXEC_LIB
	RegisterFlowNode reg(FN);
#endif
	FN -> Walk (action, ++walk_counters[action]);
    }
/*
    for (int i=0; i <= FlowNodeInstance.LargestDefined(); i++)
    {
	EVO_FlowNode* flownode = FlowNodeInstance[i].dref();
	if (flownode != NULL)
	    flownode -> Walk (action, ++walk_counters[action]);
    }
*/

    TR_DEBUG3 (GHOST, BIT_16, FALSE, "Exit  Port:Walk(%s) at %X, %s",
	       evoG_flow_walk_t_name (action), this, to_cmd_line ());
}

boolean EVO_Flow::UsageTestState = FALSE;

evLicenseState EVO_Flow::
ValidateLicense (boolean suppress)
{
    suppress = suppress;		/* This is so this will compile in all testers and phases */
    evLicenseState licenseState = evLicensePass;
    if ((ValidUsage == FALSE) || (EV_CURTP -> TestChangeFlags(EVG_CHECK_LICENSE))) {
      	evNumDigBaseInCache = 0;
	evNFNCache = 0;
      	Walk(EVg_LICENSE_VALIDATE);
	if ((suppress == FALSE) && (EV_CURTP -> TestChangeFlags (EVG_FLOW_FIRST_EXEC) == 0)) {
            UpdatePWT();
	}
	Loadboard *ALB = (Loadboard *)EV_CURTP -> GetActiveLoadboard();
	boolean InDiagProg = ((ALB != NULL) && (ALB -> GetType() == EV_LOADBOARD)) ? ALB -> IsSyncToConfig() : FALSE;
      	ValidUsage = TRUE;
	VirtVPtrArray DigBaseToRemove;
	int NDigBaseToRemove = 0;
	for (int ii = 0; ii < evNumDigBaseInCache; ii++) {
	    EV_DigitalBase *dig_base = (EV_DigitalBase *)evDigBaseCache[ii].dref();
	    if ((dig_base != NULL) && ((dig_base -> GetType() == EV_PAT_SEQ) || (dig_base -> GetType() == EV_PAT_SETUP))) {
		licenseState = static_cast<evLicenseState>( licenseState | dig_base-> ValidateLicense() );
		if (licenseState & evLicenseError) {
		    if (InDiagProg)
		    	DigBaseToRemove[NDigBaseToRemove++] = dig_base;
		    else
		    	ValidUsage = FALSE;
		}
	    }
	}
	if (InDiagProg)
	    licenseState = evLicensePass;

      	if ((licenseState != evLicensePass) && (suppress == FALSE)) {
            char buff1[8192];
            char buff2[8192];

	    // Issue a message for the worst license offense.
            if (licenseState & evLicenseError) {
            sprintf(buff1, "Flow %s does not conform to the tester license. Test execution",
                      EV_NS(GetDisplayName()));
            sprintf(buff2, "will be denied. Please check your transcript for details.");
                  tr_error_handler (ERR_CONTINUE, NEW_FLOW, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                        buff1, buff2);
      	}
	    else if(licenseState & evLicenseWarning) {
		sprintf(buff1, "Flow %s does not conform to the tester license. Please check your "
			"transcript for details. Test execution will be allowed, however, "
			"a subsequent Unison release will promote this condition from a "
			"WARNING message to an ERROR message. At which Test execution will be denied.",
			EV_NS(GetDisplayName()));

                tr_error_handler (ERR_CONTINUE, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                        buff1);
	    }
	    else if(licenseState & evLicenseAdvisory) {
		sprintf(buff1, "Flow %s does not conform to the tester license. Please check your "
			"transcript for details. Test execution will be allowed, however, "
			"a subsequent Unison release will promote this condition from an "
			"ADVISORY message to a WARNING or ERROR message.",
			EV_NS(GetDisplayName()));

		tr_error_handler (ERR_ADVISORY, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
			buff1);
	    }
      	}
      	if (ValidUsage)
            EV_CURTP -> ResetChangeFlags(EVG_CHECK_LICENSE);
	if (InDiagProg)					/* remove any nodes that don't conform */
	    evModifyFlow(DigBaseToRemove, NDigBaseToRemove);
    }
    return licenseState;
}

// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------

#if PHASE_EXEC_LIB

extern EVR_NestLevel evR_nest_level;
extern EVR_DebuggerNestLevel evR_debugger_nest_level;

/* ***************************************************************************** */

boolean EVO_Flow::
ExecPrep__vtl ()
{
    Region_Timer rt( "EVO_Flow::ExecPrep__vtl", __FILE__, __LINE__, this );
    tr_check_shm_sem_c ShmSem (__FILE__, __LINE__);

    EVO_Spec::ExecuteUnambiguousMasks();

    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("EVO_Flow.ExecPrep.Start"));
    EVe_CheckResolveNeeded();		/* try to insure Adapterboard is resolved */
    EVO_Flow *CachedActiveFlow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();

    if (!EV_CURTP->GetLoadWithNoBinaries())
    {
        // Any PWTResolve will be executed only on the on load flow
        // This should happen in the first FlowNode of the on_load flow which
        // contains a PatSetup entry object. (See EVO_FlowNode::UpdatePWT())
        // This is a bit of a hack to prevent PWRResolve from going off before
        // the adapterboard is set in the on load flow, but still allowing the
        // on load flow to do things which require a PatSetup object.
        ScopePWT scopePWT(ScopePWT::PWTScopeOnLoad);
        LoadOnLoadFlow ();		       /* Process on load flow */
    }
			/* The Active Flow could have been changed during the OnLoad Flow
			   execution so we need to use the Active Flow instead of the this
			   pointer for the remainder of this method. */
    EVO_Flow *Flow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
    if (Flow == NULL)
	Flow = this;
    // If active Flow is changed during OnLoadFlow, need to call ExecPrep() on it for
    // setting up its subflows (including ON_LOAD_EXEC and ON_LOAD_MAKE_READY_TM).
    if (Flow != CachedActiveFlow) {
	// Need to reset the EVG_ONLOAD_FLOW_DONE, else LoadOnLoadFlow does not
	// get executed on new active Flow
	EV_CURTP -> ResetChangeFlags (EVG_ONLOAD_FLOW_DONE);
	return Flow -> ExecPrep ();
    }

    EVe_CheckResolveNeeded();		/* try to insure Adapterboard is resolved again */
    if (EV_CURTP -> TestChangeFlags(EVG_LB_NEEDS_RESOLVE))
	return FALSE;

	Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("EVO_Flow.ExecPrep.BindPatterns"));
    // check for pattern map entries that have not been bound yet (dirty or contain expressions)
    // and bind the epf files to the pattern object.
    EVO_PatSetup::CheckAndBindPatterns(TRUE);

    // After Final Bind TestProg now knows if the program is Fractional Bus or not.
    // Go thru all the MSD objects and Register/Create VSegmentId for each object.
    int num = TR_GetNumOfNames( EV_MSD_OBJ );
    if (num > 0) {
        EVO_MSD* msd_list[num];
        int num_msd = EV_GetObjectPtrList( (BaseSymbol**)&msd_list, num, EV_MSD_OBJ );
        for( int ii = 0; ii < num_msd; ii++ ) {
            EVO_MSD* msd_ptr = msd_list[ii];
            if (msd_ptr != NULL)
                msd_ptr->RegisterVSegmentId();
        }
    }
    
    // After the final binding of patterns and OnLoadFlow execution, do
    // the validataion/checks on threads.
    // Setup generic flow walk to collect all active thread objects
    EV_CURTP->GenericWalkSetup(ev_GWS_CollectActiveThreads, EV_THREAD);
    // Do the actual generic flow walk to collect all thread objects used in current active flow
    Flow->Walk(EVg_GENERIC_WALK); 
    
    if (EV_CURTP -> GetTpaLoadFlag () == LOAD_ON_EVA_LOAD && !EV_CURTP->GetLoadWithNoBinaries()) {
	if (EV_CURTP->TestChangeFlags(EVG_FOCUS_CAL_DIRTY) && (evR_nest_level == 1) && (evR_debugger_nest_level == 1)) {
	    if ((tr_sp->hwp_to_hw) || (TR_DEBUG(TIMING_CAL, BIT_31, FALSE))) {
                EVO_SubFlow* cal_subflow = Flow -> GetEntryPoint(EVOF_USR_CAL);
                if (cal_subflow != NULL) {
                    if (!EVO_TestProgData::GetTestProgData()->StandardCalOnly())
                    {
                        Flow -> RunCalibration();
                    }
                    else
                    {
                        //If we have a focus cal flow and the user insists on selecting
                        //standard cal then tell them about it.
                        tr_error_handler ( ERR_ADVISORY, TIMING_CAL, TR, "STANDARD_CAL_ENABLED", 0, __FILE__, __LINE__);
                    }
                }
                else if (!EVO_TestProgData::GetTestProgData()->StandardCalOnly())
                {
                    //If there is no focus cal flow and the user insists on selecting
                    //focus cal then tell them about it.
                    tr_error_handler ( ERR_ADVISORY, TIMING_CAL, TR, "STANDARD_CAL_NOT_ENABLED", 0, __FILE__, __LINE__);
                }
            }
	}

        if (EV_CURTP->TestChangeFlags(EVG_COMP_CAL_DIRTY)  &&
            !EVO_TestProgData::GetTestProgData()->StandardCalOnly() &&
            (tr_sp->hwp_to_hw || TR_DEBUG(TIMING_CAL, BIT_31, FALSE)))
          EVO_Calibration::UpdateCompositeCalTables();

        // Bring the PWT system up to date
        EVO_Flow::UpdatePWT ();

       // Set the stage for TestMethod initialization (for ON_EVA_LOAD mode)
	evm_BaseTestMethod::EVt_MethodStages old_stage = evm_BaseTestMethod::current_stage;
	evm_BaseTestMethod::current_stage = evm_BaseTestMethod::EVt_POST_ON_LOAD;
        // This walk will invoke param-check, initialize and post_on_load
  StackContext stkCtx(this);  // Push BaseSymbol ptr onto stack for the Walk of ON_LOAD
	Flow -> Walk(EVg_ON_LOAD_MAKE_READY_TM);
	evm_BaseTestMethod::current_stage = old_stage;
    }
    else {
	// Set the stage for TestMethod initialization (for ON_DEMAND mode)
	evm_BaseTestMethod::EVt_MethodStages old_stage = evm_BaseTestMethod::current_stage;
	evm_BaseTestMethod::current_stage = evm_BaseTestMethod::EVt_POST_ON_DEMAND;
        // This walk will invoke post_on_demand
  StackContext stkCtx(this);  // Push BaseSymbol ptr onto stack for the Walk of ON_LOAD
	Flow -> Walk(EVg_ON_LOAD_MAKE_READY_TM);
	evm_BaseTestMethod::current_stage = old_stage;
    }
	Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("EVO_Flow.ExecPrep.End"));
    EVO_GDT::ResolveAllGDTs(); // update GDT pin groups from ascii values loaded in ObjectProcessor
    return TRUE;
}


/* ***************************************************************************** */
/* Run calibration.                                                              */
/* ***************************************************************************** */

void EVO_Flow::
RunCalibration ()
{
    Region_Timer rt( "EVO_Flow::RunCalibration", __FILE__, __LINE__, this );

    double StartTime =  ev_GetTime();
    tr_check_shm_sem_c ShmSem (__FILE__, __LINE__);

    ev_SiteInfo old_OverallSelected = EV_CURTP->GetOverallSelectedSites();
    ev_SiteInfo old_selected = EV_CURTP->GetSelectedSites();
    EV_CURTP->GetOverallSelectedSites() = EV_CURTP->GetOverallLoadedSites();
    EV_CURTP->GetSelectedSites() = EV_CURTP->GetLoadedSites();
    UTL_ResyncUnisonSites();   

    EV_TESTPROGSTATE cache_state = EV_CURTP -> GetState();

    EV_CURTP -> NotifyState (EV_TP_CALIBRATING);
    EV_NotifyBeginOfCalibration ();
    TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "Executing UserCal flow!");
    EV_CURTP -> ResetChangeFlags(EVG_LB_QUESTION);  //Set to FALSE - This gets set in ev_FocusTiming
    //
    // Update the PWT system for the user cal flow
    ScopePWT scopePWT(ScopePWT::PWTScopeCalibration);
    UpdatePWT();

    // Flag Length calibration as needing to be remeasured. It will be measured on the first node of
    // the user cal flow only, after that it will use cached measurements.
    EV_CURTP->BumpLengthCacheVersion();
    // Now execute event
    if (GetEntryPoint(EVOF_USR_CAL) == NULL)
	{
		EV_CURTP -> ResetChangeFlags(EVG_FOCUS_CAL_DIRTY);
    }
	else
	{
        UTL_ProcessEvent(UTL_START_FOCUS_CAL_EVENT); // Issues ReportError if not possible to do FocusCal.
        if ( ExecuteEvent(EVOF_USR_CAL) )
		{
            EV_CURTP -> ResetChangeFlags(EVG_FOCUS_CAL_DIRTY);
        }
        UTL_ProcessEvent(UTL_END_FOCUS_CAL_EVENT); // Inform system the FocusCal action is complete.
	}
    EV_CURTP->GetOverallSelectedSites() = old_OverallSelected;
    EV_CURTP->GetSelectedSites() = old_selected;
    UTL_ResyncUnisonSites();
 
    if (ev_RunTime.GetNumPatSetups () == 0)
	ev_RunTime.SetLastPatSetup (NULL);   
    // take out the pattern sequence entry object in the focus cal test,
    // to get ready for loading the low speed information when running the
    // main flow. the rest of the content of the run time object are
    // cleaned up after the use cal test is executed.
    EV_NotifyEndOfCalibration ();
    EV_CURTP -> NotifyState (cache_state);
    // EV_CURTP -> NotifyState (EV_TP_READY);
    // If this bit gets set inside the cal flow, then we need to
    // prompt the user to put the device back in the adapter board.
    if ((EV_CURTP->TestChangeFlags(EVG_LB_QUESTION)) && (!getenv("ev_TcalNoPrompt"))) {
        //HACK, HACK!!! - yux
        //although focus cal has already finished, we dont want this error message be
        //treated as a run-time error in production mode, so we force it to behave like 
        //an error happened as part of focus cal. Per advice from Mark Deome.
        //yux - 02/20/2001 (this guaranteed to be SAFE!)
        DoingUsrCal = TRUE;   //temporarily set it
        UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG, "You may now put the DUT (device under test) back into the socket");
        DoingUsrCal = FALSE;   //reset it back to be FALSE
    }
    EV_CURTP->CalcTimingCalibration (StartTime);
}

#endif
