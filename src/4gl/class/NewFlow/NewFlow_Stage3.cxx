//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Shelley Jeng
// Module: NewFlow_Stage3.cxx
// Created: Dec 02, 1994
// Description: Execute() for FlowNode 
// History:
//
//   04-07-97  RST  Added AutoProfiler.
//   02-12-02  son  Alignment project: Modified CadenceExecute__vtl() using stack classes
//   04-12-07  glm  Added ProfilerTimers

#include <UTL_UTest.h>
#include <Levels.hxx>
#include <dlog/EV_TestBlock.hxx>
#include <Profiler/Region_Timer.hxx>
#include <iostream>
#include <sstream>

#ifdef PHASE_EXEC_LIB
#include "dev/UTLDigitalSupport.h"
#endif

#if !defined(TEST_PROG_STAGE3_HXX)
#include <TestProg_Stage3.hxx>
#endif

#if !defined(PIN_STATE_HXX)
#include <PinState.hxx>
#endif

#ifndef EVO_SYNCREFERENCE_HXX
#endif

#include <contextStack.hxx>

#ifndef UTILITY_MACRO_H
#endif

// for GetSessionType
#include <mtplib/mtp_client.hxx>

#include "thread_exception.hxx"

#include <UTL_ModelInterface.h>
#include "UNO_Shmoo.h"

using namespace std;

inline int
MaxInt(int a1, int a2)  // Utility routine used below
{
    return ((a1 >= a2) ? a1 : a2);
}
 
inline int
MinInt(int a1, int a2)  // Utility routine used below
{
    return ((a1 < a2) ? a1 : a2);
}

void EVO_FlowNode::
Stage3Initialize()
{
    CalID.FixType(EXPR_INTEGER);
    /*  
     *  FlowNodeID needs to be the first MCL entry. FlowNodeID is used
     *  as a change context in the tpa.
     */
};

void EVO_FlowNode::
PutCalObj (EVO_Calibration* cal_obj)
{
    TR_DEBUG1(FLOW_NODE, BIT_26, FALSE, "ENTER EVO_FlowNode::PutCalObj(): this = %s", Id());    

    tr_check_shm_sem_c CheckShmSem (__FILE__,__LINE__);
    if (cal_obj == NULL)
        cal_obj = EVO_Calibration::GetStandardCalObject();

    if (!Calibration.IsNull())
        Calibration->DelAncestor(this);

    Calibration = *cal_obj;
    cal_obj->AddAncestor (this);
    SharedFlowNode->PutCalObj(cal_obj);

    char buf[128]; // deal with the CalID expression.
    sprintf(buf, "%s.%s", 
            EV_NS(cal_obj->GetFullName()),
            EV_NS(EVO_Calibration::CalIDExprName));
    CalID.Change(buf);
    
    if (cal_obj != EVO_Calibration::GetStandardCalObject())
       CalTransactionCount.Reset();

    IncTransactionCount(FN_CAL_OBJ_TC);    
    EV_CURTP->Stage3()->IncCTMUTransactionCount();
}

void EVO_FlowNode::
Resync() const
{
    TR_DEBUG1(FLOW_NODE, BIT_26, FALSE,
	      "ENTER EVO_FlowNode::Resync(): this = %s",
	      Id());    
    EVO_FlowNode* local_this   = (EVO_FlowNode* )this; 
    EVO_SharedFlowNode* shared = local_this->GetSharedFlowNode();
    if (shared != NULL)
    {
	if (TransactionCount != shared->GetTransactionCount(FN_TC))
	{
	    if (TCList[FN_TESTID_TC]
                != shared->GetTransactionCount(FN_TESTID_TC))		/* Not shared */
	    {
              // diana, 6/2006, spr108501
              // I don't want to add a transaction count for each id unless I have to
              // and right now I don't see a real need for it. That means that I
              // don't know which one changed so I have to update them all, but I
              // don't see that as an issue.
              Expr *idExpr = local_this->AllocateTestIDExpr();
              idExpr->Change(shared->GetTestIDStr());
              local_this->TCList[FN_TESTID_TC] = shared->GetTransactionCount(FN_TESTID_TC);
            }
            
	    if (TCList[FN_EXECUTEOBJ_TC]
                != shared->GetTransactionCount(FN_EXECUTEOBJ_TC))	/* Shared, but SubFlow is an issue */
	    {
		BaseSymbol* old_exec = ExecuteObj.dref();
		BaseSymbol* new_exec = shared->GetExecuteObj(); 
		boolean Normal = TRUE;
		if ((old_exec != NULL) && (old_exec -> GetType () == EV_SUBFLOW)) {
		    Normal = FALSE;
		    boolean DoDelete = TRUE;
		    boolean DoAdd = FALSE;
		    EVO_SubFlow *old_subf = (EVO_SubFlow *) old_exec;
		    if ((new_exec != NULL) && (new_exec -> GetType () == EV_SHARED_SUBFLOW)) {
			if (new_exec == old_subf -> GetSharedSubFlow ())
			    DoDelete = FALSE;
			else
			    DoAdd = TRUE;
		    }
		    if (DoDelete && new_exec && new_exec->GetType() != EV_NULL_SYMBOL) {
			old_exec->DelAncestor(this);
			local_this->ExecuteObj.SetNull();
			old_exec -> Destruct ();
		    }
		    if (DoAdd) {
			EVO_SharedSubFlow *shared_sub = (EVO_SharedSubFlow *) new_exec;
			tr_assert (shared_sub != NULL);
			new_exec = new(BASE_SYMBOL_SHMINFO) EVO_SubFlow (NULL, shared_sub);
			local_this->ExecuteObj = *new_exec;
		    	new_exec->AddAncestor(this);
		    	local_this->TCList[FN_PORTSELECT_TC] = 0; /* force the port select rule to go off */
		    }
		}
		else if ((new_exec != NULL) && (new_exec -> GetType () == EV_SHARED_SUBFLOW)) {
		    Normal = FALSE;
		    EVO_SharedSubFlow *shared_sub = (EVO_SharedSubFlow *) new_exec;
		    tr_assert (shared_sub != NULL);
		    new_exec = new(BASE_SYMBOL_SHMINFO) EVO_SubFlow (NULL, shared_sub);
		    local_this->ExecuteObj = *new_exec;
		    new_exec->AddAncestor(this);
		    local_this->TCList[FN_PORTSELECT_TC] = 0;	/* force the port select rule to go off */
		}
		if (Normal) {
		    if (old_exec != NULL)
		    {
		    	old_exec->DelAncestor(this);
		    	if (EVT_OBJ_IS_TEST(old_exec))
		    	    {
				((EVO_Test *)old_exec)->GetEntryMcl().DelParent(local_this->EntryMcl);
				((EVO_Test *)old_exec)->GetExitMcl().DelParent(local_this->ExitMcl);
		    	    }
		    }
		    if (new_exec != NULL) {
		    	local_this->ExecuteObj = *new_exec;
		    	new_exec->AddAncestor(this);
		    	if (EVT_OBJ_IS_TEST(new_exec))
		    	{
		            ((EVO_Test *)new_exec)->GetEntryMcl().AddParent(local_this->EntryMcl);
		            ((EVO_Test *)new_exec)->GetExitMcl().AddParent(local_this->ExitMcl);
		    	}
		    } else
		    	local_this->ExecuteObj.SetNull();
		}
		local_this->TCList[FN_EXECUTEOBJ_TC] = shared->GetTransactionCount(FN_EXECUTEOBJ_TC);
	    }
	    if (TCList[FN_PORTSELECT_TC]
                != shared->GetTransactionCount(FN_PORTSELECT_TC))	/* Shared, but name of SubFlow is issue */
	    {
		const char *select_str = shared->GetPortSelectStr();
		BaseSymbol *exec = ExecuteObj.dref();
		BaseSymbol *sexec = shared->GetExecuteObj();
		char lbuff[8192];
		if ((select_str != NULL) && (sexec != NULL) && (sexec -> GetType () == EV_SHARED_SUBFLOW)) {
		    const char *sub_name = exec -> GetName ();
		    const char *ssub_name = sexec -> GetName ();
		    if ((sub_name != NULL) && (ssub_name != NULL)) {
			int len = strlen (ssub_name);
			if ((len > 0) && (strncmp (ssub_name, select_str, len) == 0)) {
			    sprintf (lbuff, "%s.ExecResult", sub_name);
			    select_str = lbuff;
			}
		    }
		}
		local_this->PortSelectExpr.Change(select_str);
		local_this->TCList[FN_PORTSELECT_TC] = shared->GetTransactionCount(FN_PORTSELECT_TC);
	    }
            
	    if (TCList[FN_SUSPENDOBJ_TC]				/* Shared */
                != shared->GetTransactionCount(FN_SUSPENDOBJ_TC))
	    {
		BaseSymbol* old_suspend = SuspendObj.dref();
		BaseSymbol* new_suspend = shared->GetSuspendObj(); 
		if (old_suspend != NULL)
		{
		    old_suspend->DelAncestor(this);
		}
		if (new_suspend != NULL)
		{
		    local_this->SuspendObj = *new_suspend;
		    new_suspend->AddAncestor(this);
		} else
		    local_this->SuspendObj.SetNull();
		local_this->TCList[FN_SUSPENDOBJ_TC] = shared->GetTransactionCount(FN_SUSPENDOBJ_TC);
	    }

            if (TCList[FN_CAL_OBJ_TC]
                != shared->GetTransactionCount(FN_CAL_OBJ_TC))		/* Shared */
            {
                if (!Calibration.IsNull())
                {
                    local_this->Calibration->DelAncestor(this);
                    local_this->Calibration.SetNull();
                }
                if (shared->GetCalObj() != NULL)
                {
                    local_this->Calibration = *shared->GetCalObj();
                    local_this->Calibration->AddAncestor(this);
                    char buf[128]; // deal with the CalID expression.
                    sprintf(buf, "%s.%s", 
                            EV_NS(Calibration->GetFullName()),
                            EV_NS(EVO_Calibration::CalIDExprName));
                    local_this->CalID.Change(buf);
                }
                local_this->TCList[FN_CAL_OBJ_TC] = shared->GetTransactionCount(FN_CAL_OBJ_TC);
            }
            
	    if (TCList[FN_TMMID_TC]
                != shared->GetTransactionCount(FN_TMMID_TC))		/* Shared */
	    {
		local_this->SyncMethodsToShared();
                local_this->TCList[FN_TMMID_TC] = shared->GetTransactionCount(FN_TMMID_TC);
	    }

	    if (TCList[FN_TMMID_ARGS_TC]
                != shared->GetTransactionCount(FN_TMMID_ARGS_TC))	/* Shared */
	    {
                local_this->MarkMethodsAsDirty();
                local_this->TCList[FN_TMMID_ARGS_TC] = shared->GetTransactionCount(FN_TMMID_ARGS_TC);
	    }

	    if (TCList[FN_MCL_TC]
                != shared->GetTransactionCount(FN_MCL_TC))		/* Shared */
	    {
		local_this->EntryMcl.SetNeedsEval();
		local_this->ExitMcl.SetNeedsEval();
		local_this->MarkSetupMclNeedsEval();
		local_this->TCList[FN_MCL_TC] = shared->GetTransactionCount(FN_MCL_TC); 
	    }
	    if (TCList[FN_EXITPORT_TC]
                != shared->GetTransactionCount(FN_EXITPORT_TC))		/* Shared */
	    {
		for (int i = shared->GetExitPortMapLargestDefined(); i >= 0; i--)
		{
		    ev_SharedExitPort* map		= shared->GetExitPortMap(i);
		    ev_InstanceExitPort* exit_port	= ExitPort[i].dref();
		    ev_SharedExitPort* shared_exit_port	= NULL; 
		    if (exit_port != NULL)
			shared_exit_port = exit_port->GetSharedExitPort();
		    
		    if (map == NULL)
			local_this->DeleteExitPort(i);
		    else if (map != shared_exit_port)
		    {
			local_this->DeleteExitPort(i);
			local_this->ExitPort[i]	= *new(BASE_SYMBOL_SHMINFO) ev_InstanceExitPort(local_this, map);
		    }
		    
		}
		local_this->TCList[FN_EXITPORT_TC] = shared->GetTransactionCount(FN_EXITPORT_TC);
	    }
	    if (TCList[FN_ACTION_TC] != shared->GetTransactionCount(FN_ACTION_TC))	/* Shared */
	    {
		for (int i = shared->GetExitPortMapLargestDefined(); i >= 0; i--)
		{
		    ev_SharedExitPort* map = shared->GetExitPortMap(i);
		    if (map != NULL && map->GetActionStr() != NULL)
			local_this->SetAction(i, map->GetActionStr(), ev_False);
		}
		local_this->TCList[FN_ACTION_TC] = shared->GetTransactionCount(FN_ACTION_TC); 
	    }
	    local_this->TransactionCount = shared->GetTransactionCount(FN_TC); 
	}
    }
    TR_DEBUG1(FLOW_NODE, BIT_26, FALSE,
	      "EXIT EVO_FlowNode::Resync(): this = %s",
	      Id());
}

/***************************************************************************
		Execution Support (EXEC_LIB)
 ***************************************************************************/
#ifdef PHASE_EXEC_LIB
#include <TimeStamp.hxx>
#include <RunTimeData.hxx>
#include <etic/EVe_Sites.hxx>

void EVO_FlowNode::
ManageSuspend(ev_PackedSiteInfo &enabled_sites, std::vector<SuspendedNode> &suspendedNodes)
{
    manage_suspended_sites(enabled_sites, suspendedNodes, GetState(), __FILE__, __LINE__);
}

/* ***************************************************************************** */

int EVO_SubFlow::
ManageExecBranchStack(EV_FlowBranchStack& branch_stack,
		      ev_SiteInfo& enabled_sites,
		      EVO_FlowNode* flownode,
                      std::vector<SuspendedNode> &suspendedNodes)
{
    int rval		   = -1; 
    if ((flownode != NULL)
	&& (enabled_sites.NumberOfSites() > 0))
    {
        ev_PackedSiteInfo orgEnabledSites = enabled_sites;
        EVO_SuspendState *suspend         = (EVO_SuspendState *)flownode->GetSuspendObj();

	int smallest_port	= INT_MAX;
			// Initialized to INT_MAX so that it is larger than any
			// port number that might be returned by the flownode so
			// that it can be updated with MinInt() properly.
	ev_multi_int32 exit_port	= INT_MAX;
	ev_multi_int32 next_state	= INT_MAX;
	int local_sync_state	= 0;
			// Need a local_sync_state as a kind of running
			// total. Check the value of sync state, and if its
			// EVF_NO_SYNC_STATE then it's ok to update
			// local_sync_state, which is pushed onto the stack.
	boolean first_time	= TRUE;
			// first_time is used to control whether or not the
			// exit_port and smallest_port variables are modified
			// inside the site iterator below
			//
			// Note that the above variables are initialized outside
			// the loop below
	
	FOREVER		// Break out of loop when smallest_port == largest_port
			// (see below)
        {
	    int largest_port = INT_MIN;
			// Reset largest_port so that it will break out of the
			// loop if no change happens to it. Note, don't reset
			// the value of smallest port.
	    
	    ev_PackedSiteInfo branch_sites;
			// used to store the sites that are going to be pushed
			// onto the stack for later execution
	    ev_SiteIterator Iter(enabled_sites);
	    for (ev_SiteNumber site = Iter.Start();
		 !Iter.Done();
		 site = Iter.Next())
			// Loop through the sites and foreach one,
	    {
		if (first_time == TRUE)
			// If first_time is TRUE then exit_port, next_state and 
			// smallest_port need to be initialized/modified. Note
			// that this must happen before new_largest_port is
			// initialized and evaluated below.
		{
		    exit_port[site]  = flownode->UpdateExitedPort(site);
		    next_state[site] = flownode->GetNextStateByPort(exit_port[site]); 
		    smallest_port    = MinInt(smallest_port, exit_port[site]);
		}
		int new_largest_port = MaxInt(largest_port, exit_port[site]);
		if (new_largest_port > largest_port)
			// Reset the contents of the branch sites because we've
			// encountered a larger site to branch to.
		{
		    largest_port = new_largest_port; 
		    branch_sites.SetSite(site);
			local_sync_state = next_state[site]; 
		}
		else if (exit_port[site] == largest_port)
			// Only add this site onto the branch_sites if the
			// exit_port[site] is the same as the current value of
			// largest_port
		    branch_sites.AddSite(site);
	    }
	    first_time = FALSE;
			// Make sure to set first_time to false so that
			// exit_port and smallest_port won't be initialized
			// again. 
	    if (largest_port == smallest_port)
			// this means that we've pushed all the branched sites
			// onto the stack already and we don't need to push
			// anything more onto the stack.
		break;

			// Push the state to syncronize to, 
			// Push all of the sites in the branch sites on the
			// stack for later executions

	    if (DoEarlyBinOut(local_sync_state, branch_sites))
			// If we actually bin out the branch sites, then we want
			// to push a sync state of -1 on the stack which will
			// cause the subflow to not execute those sites later.
		local_sync_state = -1;
		
	    branch_stack.Push(local_sync_state, branch_sites);
			// Push the branched sites on the stack for later
			// execution. 
	    set_suspended_sites (branch_sites);
			// Suspend the branched sites. This function also keeps track of the
			// sites that are already suspended, so that we do not re-suspend
			// suspended sites.
	    enabled_sites.RemoveSite(branch_sites);
			// Remove the branch sites from the enabled sites so
			// that they wont be executed any more.

            // save node and suspend obj in case the node needs to suspend other sites
            if (suspend) {
                bool found = false;
                for (const auto &node : suspendedNodes) {
                    if (local_sync_state == node.nodeState &&
                        suspend == node.suspend && orgEnabledSites <= node.sites) {
                        found = true;
                        break;
                    }
                }
                if (!found)
                    suspendedNodes.emplace_back(SuspendedNode{local_sync_state, suspend, orgEnabledSites});
            }
	}
	rval = smallest_port; 
    }
    return rval;
}

/****************************************************/
/* ParamCheckRun() added to fix SPR 1133            */
/* Jim Ward 9/8/93                                  */
/****************************************************/
void EVO_FlowNode::
ParamCheckRun()
{
    TR_DEBUG0 (GHOST,BIT_1,0,"Enter FlowNode:: ParamCheckRun()");
    tr_check_shm_sem_c ShmSem(__FILE__,__LINE__);
    BaseSymbol *symbol = GetExecuteObj();
    if ((symbol != NULL) && (EVT_OBJ_IS_TEST(symbol))) {
    	EVO_Test *test = (EVO_Test *) symbol;
    	if (EV_CURTP->GetExecNestLevel() > 1) {	/* at a breakpoint, need to protect present setup */
	    if (EV_CURTP->GetActiveEVOFlowNode() != this) {
		/* need to setup new test, do action, and then restore old test */
		EVO_FlowNode *save_fn = EV_CURTP->GetActiveEVOFlowNode();
		EVR_RuntimeData Backup = ev_RunTime;
		ev_RunTime.Zap();           /* Clear out run-time tracking structure */
		ev_RunTime.RegisterFlowNode(this);
    	    	test->ExecMasks();
    	    	test->ReportEntryObjects();     /* register entry objects (especially the PatternSequence */
    	    	test->ExecParamCheck();
    	    	ev_RunTime.Zap();           /* Clear out run-time tracking structure */
		if (save_fn != NULL) {     /* Restore original run-time tracking structure*/
		    ev_RunTime = Backup;
		    ev_RunTime.RegisterFlowNode(save_fn);
		    symbol = save_fn->GetExecuteObj();
    		    if ((symbol != NULL) && (EVT_OBJ_IS_TEST(symbol))) {
    			test = (EVO_Test *) symbol;
    	    	    	test->ExecMasks();
			test->ReportEntryObjects(); 
			EV_CURTP->SetActiveTest(symbol); 	/* SPR 80445 Restore to EV_CURTP the test at BreakPoint */
		    }
		}
	    }
	    else 
    	    	test->ExecParamCheck();
    	}
    	else {
    	    ev_RunTime.RegisterFlowNode(this);  /* register this node to run-time software (RTLS,RTUS) */
    	    ExecSpec();
    	    test->ExecMasks();
    	    test->ReportEntryObjects();     /* register entry objects (especially the PatternSequence */
    	    test->ExecParamCheck();
    	    ev_RunTime.Zap();           /* Clear out run-time tracking structure */
	}
    }
    TR_DEBUG0 (GHOST,BIT_1,0,"Exit FlowNode:: ParamCheckRun()");
}

/*--------------------------------------------------------------------------
                        WhereStack
 --------------------------------------------------------------------------*/
#if 0
#include <WhereStack.hxx>
class ev_NewFlowNodeWhereStack : public ev_BaseWhereStack
{
  private:
    EVO_FlowNode* flownode_ptr;
    ev_NewFlowNodeWhereStack(); /* not implemented */
    ev_NewFlowNodeWhereStack(ev_NewFlowNodeWhereStack&); /* not implemented */
    operator=(ev_NewFlowNodeWhereStack&); /* not implemented */
  public:
    ev_NewFlowNodeWhereStack(const char*file, int line, EVO_FlowNode* ptr) :
      ev_BaseWhereStack(file,line), flownode_ptr(ptr) {};
    ~ev_NewFlowNodeWhereStack()	{};
    virtual	const char*	UserStackTraceback() const;
};

const char* ev_NewFlowNodeWhereStack::
UserStackTraceback()
const
{
    char buffer[400];
    if(flownode_ptr) {
	const Expr *expr_ptr = flownode_ptr -> GetTestIDExpr();
	sprintf(buffer,"Executing FlowNode: MajorId=%s (%s)", 
		EV_NS(expr_ptr -> GetString()), EV_NS(expr_ptr -> GetValueConst(NATURAL_FORMAT) ));
    }
    else
	sprintf(buffer,"NULL FlowNode! [%s,%d]", EV_NS(GetFileName()), GetLineNo() );
    return EV_Buffer::Submit(buffer);
};
#endif

void EVO_FlowNode::
PreExec()
{
    if (CalTransactionCount != EV_CURTP->GetCalTransactionCount())
    {
        if (GetCalObj() == EVO_Calibration::GetStandardCalObject())
            CalTransactionCount = EV_CURTP->GetCalTransactionCount();
        else if (EVO_TestProgData::GetTestProgData()->StandardCalOnly() == FALSE)
        {
            if (CalID.IsStatusFlagSet(JAMMED) == TRUE)
                // If the CalID expression is jammed, then an error occurred the last
                // time verification was tried (see below). In that case, we want to
                // unjam it now in case verification works this time.
            {
                CalID.UnJam();
                SetAncChange(this, EVO_Status::ChangedExpr);
            }

            CalTransactionCount = EV_CURTP->GetCalTransactionCount();
        }
    }
    { ProfilerTimer pt ("PinTypeAtTest", __FILE__, __LINE__, 0);
    EV_CURTP->GetPTRanges().Execute();
    }
    BaseSymbol *exec = GetExecuteObj();
    if (exec && EVT_OBJ_IS_CTEST(exec) && (EV_CURTP -> GetMclExecutionContextId () != 0)) { // Concurrent Test (when GlobalMclExecutionContext != 0)
	// DO NOT EXECUTE STORED STATE IN CASE OF CTEST when GlobalMclExecutionContext is set (i.e., != 0).
    }
    else { // C++Test, ETest and for CTest (when GlobalMclExecutionContext == 0)
	if ((exec != NULL) && (EVT_OBJ_IS_TEST (exec) == TRUE)) {
	    EVO_Test *test = (EVO_Test *) exec;
	    // Ensure that the TestSegmentConfig is upto date, before checking it
	    if (test -> IsTestStatusSet (EVT_SegmentOutofDate) == TRUE) {
		test -> SetupTestSegmentConfig ();	// Setup/Download the new Test Segment Context
	    } // if (test -> IsTestStatusSet (EVT_SegmentOutofDate) == TRUE)
	    // Ensure that there are no errors with TestSegmentConfig
	    if (test -> IsTestStatusSet (EVT_SegmentOutofDate) == FALSE) {
		// Check whether there is any change in TestDomainId, from the last node
		// No change needed, if TestDomainId == EVr_INVALID_TEST_SEGCXT_ID
		int test_domain_id = test -> GetTestDomainId ();
		if (test_domain_id != ev_RunTime.GetTestDomainId ()) {
		    // Only abort the pattern, if there is need to
		    if (test -> GetTestAbortPattern () != 0) {
			UTL_SegmentContextEvent (UTL_ABORT_PATTERN_EVENT, 1);
		    } // if (test -> GetTestAbortPattern () != 0)
		    ev_RunTime.SetTestDomainId (test_domain_id);
		} // if (test_domain_id != ev_RunTime.GetTestDomainId ())
	    } // if (test -> IsTestStatusSet (EVT_SegmentOutofDate) == FALSE)
	} // if ((exec != NULL) && ...)
    }
    UTL_SpeedLicenseEvent (0); // Clear speed license information at the start of FlowNode execution
}


// SPR145634 - added this to manage the enabled sites based on the new FlowNode
// enable expression. It is used below in Execute.
class ManageEnabledSites
{
public:
  ManageEnabledSites(EVO_FlowNode &fn);
  ~ManageEnabledSites();

  bool HaveSites() { return haveSites; }

  void UpdateSites();

private:
  ev_SiteInfo origEnabledSites;
  bool haveSites;
};


ManageEnabledSites::ManageEnabledSites(EVO_FlowNode &fn) : haveSites(false)
{
  ev_SiteInfo &enabledSites = EV_CURTP->GetEnabledSites();
  ev_SiteInfo fnEnabledSites = fn.GetEnableExpr().GetEnabledSites(EV_CURTP->GetEnabledSites());

  // don't change enabled sites if the flownode doesn't have any sites at all enabled
  // it is the consumer's responsibility to check this and act accordingly
  if (fnEnabledSites.NumberOfSites() > 0) {
    origEnabledSites = enabledSites;
    enabledSites = fnEnabledSites;
    fn.SetSitesNotExecuted(origEnabledSites & ~fnEnabledSites);
    haveSites = true;
  }
  else
    fn.SetSitesNotExecuted(enabledSites);
}

ManageEnabledSites::~ManageEnabledSites()
{
  if (haveSites) {
    ev_SiteInfo &enabledSites = EV_CURTP->GetEnabledSites();
    enabledSites = origEnabledSites;
  }
}

void ManageEnabledSites::UpdateSites()
{
  origEnabledSites = EV_CURTP->GetEnabledSites();
}


void EVO_FlowNode::
UpdatePWT()
{
#if PHASE_EXEC_LIB
    //
    // Only check for a PatSetup entry object if the PWT global dirty flag is set.
    if (EV_CURTP->TestChangeFlags(EVG_PWT_CHANGE))
    {
        //
        // Only do a PWT resolve if the node in question has a PatSetup. This is kind of a hack
        // to prevent the resolve from going off until after the adapterboard has been set up
        // in the on-load flow. Also, we check for entry point of EXECUTE to make sure that PWT
        // Resolve only happens during the Execute flow walk and not during MAKE_READY or STARTUP
        bool nodeHasPatSetup = false;
        BaseSymbol *symb = GetExecuteObj();
        if (symb && 
            (
             symb->GetType() == EV_CTEST || 
             symb->GetType() == EV_ETEST || 
             symb->GetType() == EV_UTEST))
        {
            EVO_Test *test = ((EVO_Test *)symb);
            if (test != NULL && test -> GetEntryPoint () == evm_BaseTestMethod::EXECUTE)
            {
                // Concurrent test has its entry objects down in the sections. Don't worry
                // about that, just do the PWTResolve, since a concurrent test is probably 
                // not going to be done before the adapter board resolve.
                if (symb->GetType() == EV_CTEST)
                    nodeHasPatSetup = true;
                else
                {
                    int num_setup = test->GetNumOfSetupObjects(EVT_ON_ENTRY);
                    for (int ii = 0; ii < num_setup; ii++)
                    {
                        BaseSymbol *obj = test->GetSetupObject(EVT_ON_ENTRY, ii);
                        if (obj && obj->GetType() == EV_PAT_SETUP)
                        {
                            nodeHasPatSetup = true;
                            break;
                        }
                    }
                }
            }
        }
        if (nodeHasPatSetup)
            EVO_Flow::UpdatePWT();     
    }
#endif
}


boolean EVO_FlowNode::
Execute__vtl()
{
    return ExecuteFlowNode(0, ShmooPoints());
}

bool EVO_FlowNode::ValidOnEndSiteSetup()
{
    BaseSymbol *symb = GetExecuteObj();
    if (!symb || !IsTestGroupType())
        return true;

    char buf[512];
    snprintf(buf, 512, "Failed to execute %s '%s', SubFlow '%s'. "
                       "Spec, Mask/Category and Entry/Exit setup object(PatternSetup, "
                       "SyncTable) are not allowed on TestGroups of the OnEndSite SubFlow. ",
             (IsTestGroup() ? "TestGroup" : "ConcurrentTestGroup"),
             GetDisplayName(), GetSubFlowParent()->GetDisplayName());

    if (SharedFlowNode->GetSpecCatArray().GetNumPairs() > 0) {
        strcat(buf, "Detected SpecPairs.");
        tr_error_handler(ERR_EVERROR, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    EVO_Test *test = static_cast<EVO_Test *>(symb);
    int numEntries = test->GetNumOfSetupObjects(EVT_ON_ENTRY);
    for (int idx = 0; idx < numEntries; ++idx) {
        BaseSymbol *obj = test->GetSetupObject(EVT_ON_ENTRY, idx);
        if (obj && obj->GetType() == EV_PAT_SETUP || obj->GetType() == EV_SYNC_REFERENCE) {
            if (obj->GetType() == EV_PAT_SETUP)
                strcat(buf, "Detected PatternSetup.");
            else
                strcat(buf, "Detected SyncTable.");
            tr_error_handler(ERR_EVERROR, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
            return false;
        }
    }

    if (test->GetNumOfSetupObjects(EVT_MASK) > 0) {
        strcat(buf, "Detected Mask.");
        tr_error_handler(ERR_EVERROR, NEW_FLOW, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buf);
        return false;
    }

    return true;
}

// NOTE: This is a temporary for SPR184478. Should be removed when a correct solution is implemented.
static void checkRunTimeVariantSpecPair(EVO_SharedFlowNode *node)
{
    // check if exteneded validation mode
    if (!EV_CURTP->GetExtendedValidationMode())
        return;

    ev_SpecPairArray& arr = node->GetSpecCatArray();
    int               num = arr.GetNumPairs();
    for (int idx = 0; idx < num; ++idx)
    {
        Expr* expr = arr.GetCatNumExpr(idx);
        if (!expr || !expr->IsRunTimeVariant(true))
            continue;

        std::ostringstream strm;
        strm << "TestGroup '" << node->GetName()
            << "', Category Expression '" << expr->DisplayCell(ev_ShowExpr)
            << "' was configured with a Runtime Variant Category selection which can cause a TEST ESCAPE when using Levels objects and/or PatternSetup objects in the Entry objects or Levels objects in the Test Blocks.";
        UTL_ReportExtValidationWarning(strm.str().c_str());
    }
}

bool EVO_FlowNode::ExecuteFlowNode(UNO_Shmoo *shmoo, const ShmooPoints &points)
{
    // SPR145634 - see if we have enabled sites
    ManageEnabledSites siteManager(*this);
    if (!siteManager.HaveSites())
      return TRUE;

    // LTE check if we can skip this node

    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
        BaseSymbol *symbol = GetExecuteObj();
        if (symbol && symbol->GetType() == EV_UTEST)
        {
            UTL_UTest *test = static_cast<UTL_UTest*>(symbol);
            if (!test->CheckIfGoingToRun())
                return TRUE;
        }
    }

    // check if the test has valid setup for the OnEndSite subflow
    if (EVO_Flow::IsDoingOnEndSite() && !ValidOnEndSiteSetup())
        return false;

	StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    Region_Timer rt( "EVO_FlowNode::Execute__vtl", __FILE__, __LINE__, this );
    DoTrigger(EV_TRIG_BEFORE);
    TIMESTAMP_SECTION("EVO_FlowNode::Execute()");
    TS_RANDOM_SECTION("EVO_FlowNode::Execute()");
    //ev_NewFlowNodeWhereStack dummy(__FILE__, __LINE__, this);
    if (GetTestIDExpr()->IsIntegerScalar())
	EV_CURTP -> SetMajorId( GetTestIDExpr()->GetIntValue() ); /* int version */
    else
	EV_CURTP -> SetMajorId( GetTestIDExpr()->GetValue(NATURAL_FORMAT) ); /* string version */

    FailingMinorId = 0;
    
    Expr::StrobePersistance(PERSIST_TEST_OBJECT);
			// Reset the etic recording

    int test_begin_shmem = 0;
    int test_end_shmem = 0;

    eVt_timestamp start_time_stamp;
    boolean enable_timers = boolean(FlowNodeTimer.GetEnableTimersExpr()->GetValue());
    boolean rval          = (boolean) FALSE; 
    boolean is_subflow    = FALSE; 
    Resync();

    UpdatePWT();
    
    if (enable_timers) 
    {
        start_time_stamp = FlowNodeTimer.GetCumulativeTimer().synchro_start(FlowNodeTimer.GetLastExecTimer().synchro_start(0.0) );	
        FlowNodeTimer.StartTimers(start_time_stamp);
    }
    
    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	TIMESTAMP("EVO_FlowNode::Execute() - Semaphores and pointers");
    
        force_active_sites(EV_CURTP->GetEnabledSites());
	BaseSymbol *symbol = GetExecuteObj();
	if (symbol == NULL) {
	    TR_DEBUG0 (GHOST, BIT_19, FALSE, "\tEXECUTING SPECS");
	    (void)ExecSpec ();
	    TIMESTAMP("EVO_FlowNode::Execute() - ExecSpecs");
	}
	else {
	    TR_DEBUG1(GHOST, BIT_17, FALSE,
		      "\tGoing to execute %s\n",
		      symbol->Id());
	    switch (symbol -> GetType ())
            {
	      case EV_CTEST:
	      case EV_ETEST:
	      case EV_UTEST:
		{
            IndividualTestProfilerWrapper profiler(symbol->GetDisplayName());
                   //
                   // If the current_stage is EVt_UTEST_EXECUTE then we just executed a single test
                   // from TestTool. Run the test regardless of the state of the ParamCheckFailed flag.
                   // Otherwise, we are in a flow. Check the ParamCheckFailed flag and abort if the
                   // flag is set.
                   if (evm_BaseTestMethod::current_stage != evm_BaseTestMethod::EVt_UTEST_EXECUTE &&
                       GetParamCheckStatus () != EVT_NoParamCheckFails)
                   {
                        ostringstream os;
                        os << "Aborting flow at " << EV_NS(GetDisplayName())<< " due to a previous failure.";
                        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, os.str().c_str());
                        EVO_Test *test = (EVO_Test *) symbol;
                        test->UpdateExitedPorts();
                        break;
                   }
		   {
                      ProfilerTimer a_rt( "Execute Flow Node", __FILE__, __LINE__, symbol );

                    // We need to create the EV_TestBlock dlog object even if datalogging is
                    // currently turned off, since it may be turned on later during the
                    // course of the object's execution...
                    if (MTP_Client::GetSessionType() != EVX_UNISON_SESSION_TYPE &&
                        (EV_DlogBase::GetDlogSamplingFlag() == TRUE
                       || DlogTestInfo::GetTestSummaryEnabled()))
                    {
                    // SPR 161384 Klocwork memory leak
                        EV_TestBlock(this);
                    }

		    ev_RunTime.RegisterFlowNode(this); 	/* register this node to run-time software (RTLS,RTUS) */
		    EVO_SuspendState *suspend = (EVO_SuspendState *) GetSuspendObj ();
		    ev_RunTime.RegisterSuspendState (suspend);
			
		    TIMESTAMP("EVO_FlowNode::Execute():Test - ev_RunTime.RegisterFlowNode()");
		    EVO_Test *test = (EVO_Test *) symbol;

	            if (TR_DEBUG (EV_SID_SPARE9, BIT_0, FALSE)) {
                       test_begin_shmem = EV_SharedMemory::AllocatedMemorySize();
	            }
                    boolean ExecPrepOnly = boolean (test -> GetEntryPoint () == evm_BaseTestMethod::STARTUP);
		    boolean ExecToHw = boolean ((test -> GetEntryPoint () == evm_BaseTestMethod::EXECUTE) ||
						((test -> GetEntryPoint () == evm_BaseTestMethod::MAKE_READY) &&
						 (evm_BaseTestMethod::current_stage == evm_BaseTestMethod::EVt_POST_ON_LOAD)));
		    bool ExecEntryPoint = (test -> GetEntryPoint () == evm_BaseTestMethod::EXECUTE) ? true : false;
		    TR_DEBUG2 (GHOST, BIT_17, FALSE, "\tExecToHw = %s - GetEntryPoint() = %d",
			       BooleanName (ExecToHw), test -> GetEntryPoint ());
		    TIMESTAMP("EVO_FlowNode::Execute() - Enter Into Test");
		    if ((tr_sp->hwp_to_hw) || (TR_DEBUG(TIMING_CAL, BIT_31, FALSE))) {
			if (test -> GetEntryPoint () == evm_BaseTestMethod::EXECUTE) {
			    if (!EVO_Flow::IsDoingUsrCal()) {
				if ((GetCalObj() != EVO_Calibration::GetStandardCalObject()) && (strcmp(GetCalObj()->GetName(), EVO_Calibration::StandardCalObjectName) !=0) && (EVO_TestProgData::GetTestProgData()->StandardCalOnly() == FALSE))
				{
				    EVO_Calibration *evocal = GetCalObj ();
				    if ((evocal != NULL) && (evocal -> GetType () == EV_CALIBRATION)) {
					if (evocal->GetCalObjStatus() == FALSE) {
                                            EV_String buff1;
					    buff1.sprintf("TestGroup %s is using the calibration object '%s', but %s. The test execution may be invalid",
                                                          EV_NS(GetDisplayName()),
                                                          EV_NS(evocal->GetName()), evocal->GetStatusErrMsg());
					    tr_error_handler(ERR_CONTINUE, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,__FILE__,__LINE__, buff1.getString());
					}
                                        else if (evocal->IsaComposite()) {
                                          // make sure a composite cal is permitted here
                                          EV_String compNotAllowedMsg;
                                          if (!AllowedToUseCompCal(&compNotAllowedMsg)) {
                                            EV_String buff1;
					    buff1.sprintf("TestGroup %s is using composite calibration object %s, but %s. This is not supported.",
                                                          EV_NS(GetDisplayName()), 
                                                          EV_NS(evocal->GetName()),
                                                          compNotAllowedMsg.getString());
					    tr_error_handler(ERR_CONTINUE, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0,__FILE__,__LINE__, buff1.getString());

                                          }
                                        }
				    }
				}
			    }
			}
		    }
		    if (ExecToHw) {
			test -> StartSetupTimer (EVT_ON_ENTRY);
			// Set the Test Segment Context, at the beginning of TestGroup execution
			test -> SetTestSegmentContext (ExecEntryPoint);
			PreExec();	/* send the pre stuff off */
		    }
                    {
                        ProfilerTimer pt( "Execute Specs & Masks", __FILE__, __LINE__, symbol );
		        TIMESTAMP("EVO_FlowNode::Execute() - PreExec");
		        TR_DEBUG0 (GHOST, BIT_19, FALSE, "\tEXECUTING SPECS");

                        boolean checkSpecs = EV_CURTP -> GetCheckSpecsOnFlownode();

		        int number_specs_executed = ExecSpec ();
		        if (checkSpecs &&
			    (number_specs_executed == 0)) {
			    tr_error_handler (ERR_ADVISORY, GHOST, TR, 
					      "NO_SPECS_ON_FLOW_NODE", 0, __FILE__, __LINE__,
					      EV_NS(GetDisplayName()),
					      EV_NS(EV_CURTP->GetActiveNewFlow() ->GetDisplayName()) );
			
		        }
		        TIMESTAMP("EVO_FlowNode::Execute() - ExecSpecs");
		        int number_masks_executed = test->ExecMasks();
		        if (checkSpecs &&
			    (number_masks_executed == 0)) {
			    tr_error_handler (ERR_ADVISORY, GHOST, TR, 
					      "NO_MASKS_ON_FLOW_NODE", 0, __FILE__, __LINE__, 
					      EV_NS(test -> GetDisplayName()),
					      EV_NS(EV_CURTP->GetActiveNewFlow() -> GetDisplayName()) );
		        }
                        checkRunTimeVariantSpecPair(GetSharedFlowNode());
		    }
	    
		    TIMESTAMP("EVO_FlowNode::Execute():Test - ExecMasks()");

		    // Set the category in the GlobalBasePeriodSpec
		    EV_BasePeriodSpec::SelectCat(test->GetBasePeriodCategoryIndex());
		    
                    int numEntryObj = test->GetNumOfSetupObjects(EVT_ON_ENTRY);
                    if (numEntryObj > 0) {
                        UTL::ProfilerContext pc(symbol->GetDisplayName());
                        ProfilerTimer pt( "Execute Entry Objects", __FILE__, __LINE__, symbol );

                        if (ExecPrepOnly || ExecToHw)
                        {
                            TS_RANDOM("EVO_FlowNode::Execute() - Setup before Entry objects");
                            //
                            // only process dirty entry objects for the setup flow walk. Execute
                            // then unconditionally for normal execution
                            evTestSetupContext context = (ExecPrepOnly) ? 
                                EVT_SETUP_ONLY_IF_DIRTY : EVT_SETUP_NORMAL;

                                 // SetupEntryObjects () needs to happen before EntryMcl.Execute() because it 
                                 // might cause side effects that change the contents of EntryMcl.
                            test->SetupEntryObjects(context);
                        }
		        if (ExecToHw) {
		            {  
		            	ProfilerTimer pt1( "Execute Levels & PinState Content", __FILE__, __LINE__, 0 );
			    	EntryMcl.ExecStoredState();
			    	TIMESTAMP("EVO_FlowNode::Execute():Test - ExecEntryObjects()");
			    	if (EntryMcl.NeedToRun()) {
			        	EntryMcl.Execute();			/* Send the stuff from the entry objects down to the tester */
			    	}
			    }

			    LTXC::Exception::ThrowExceptionOnReset();
			    test->ReadyEntryObjects();
			    test->ExecEntryObjects();

			    TS_RANDOM("EVO_FlowNode::Execute() - ExecEntryObjects () & EntryMcl.Execute ()");
			    TIMESTAMP("EVO_FlowNode::Execute():Test - EntryMcl.Execute()");

                // sbadalya 151182 12-16-2013
                // if background checking is enabled
                if (EV_CURTP->GetTransientDetect("VoltageEnable") || EV_CURTP->GetTransientDetect("CurrentEnable"))
                {
                    // Generate the TransientDetect driver event
                    UTL_ProcessEvent(UTL_TRANSIENT_DETECT_EVENT);
                }

		        } else {
			    test->ReportEntryObjects();
			    TIMESTAMP("EVO_FlowNode::Execute():Test - ReportEntryObjects()");
		        }
		    }
		    if (ExecToHw)
		        test -> StopSetupTimer (EVT_ON_ENTRY);
	    
		    if (tr_sp->reset_flag == EVs_RUN_MODE)
		    {
                        ProfilerTimer pt( "Execute Test Method", __FILE__, __LINE__, symbol );
                        int generation = EV_CURTP->GetCurrentGeneration();

                        if (shmoo)
                            rval = shmoo->ExecuteTestGroup(points);
                        else
			rval = test->Execute();

                        // if the generation counter changed, the user modified the site list
                        // in the test (by changing the active adapterboard). So we
                        // need to tell the enabled sites manager to update its sites
                        // to the new set of enabled sites, otherwise it will wipe
                        // out these new sites when it does its restore.
                        if (EVO_Flow::IsDoingOnLoadFlow() && generation != EV_CURTP->GetCurrentGeneration())
                          siteManager.UpdateSites(); 

			TIMESTAMP("EVO_FlowNode::Execute():Test - Execute()");
		    }
	    
		    if (ExecToHw && (tr_sp->reset_flag == EVs_RUN_MODE)) {
                      test -> StartSetupTimer (EVT_ON_EXIT);

                      int numExitObj = test->GetNumOfSetupObjects(EVT_ON_EXIT);
                      if (numExitObj > 0) {
                        ProfilerTimer pt( "Execute Exit Objects", __FILE__, __LINE__, symbol );
				force_active_sites(EV_CURTP->GetEnabledSites());
				test->SetupExitObjects();// Execute the exit
				// objects. Needs to happen before
				// ExitMcl.Execute() because
				// it might cause side effects
				// which change the
				// contents of ExitMcl
				TIMESTAMP("EVO_FlowNode::Execute():Test - ExecPrepExitObjects()");
				{		
					ProfilerTimer pt1( "Execute Levels & PinState Content", __FILE__, __LINE__, 0 );
					ExitMcl.ExecStoredState();
					if (ExitMcl.NeedToRun())
					{
			    			ExitMcl.Execute();	// Send the stuff from the exit
			                        // objects down to the tester. This is
						// normally done to power down
						// the device. 
			    			TIMESTAMP("EVO_FlowNode::Execute():Test - ExitMcl.Execute()");
					}
				}
			test->ExecExitObjects();
			TIMESTAMP("EVO_FlowNode::Execute():Test - ExecExitObjects()");

            // sbadalya 151182 12-16-2013
            // if background checking is enabled
            if (EV_CURTP->GetTransientDetect("VoltageEnable") || EV_CURTP->GetTransientDetect("CurrentEnable"))
            {
                // Generate the TransientDetect driver event
                UTL_ProcessEvent(UTL_TRANSIENT_DETECT_EVENT);
            }

                      }
                      {
                        ProfilerTimer pt( "Update Exited Ports", __FILE__, __LINE__, symbol );
                        test->UpdateExitedPorts(); // Does nothing for old test
                                                   // objects, which update exit
                                                   // ports inside Execute()
			test -> StopSetupTimer (EVT_ON_EXIT);
			TIMESTAMP("EVO_FlowNode::Execute():Test - Bad port detection & handling");
                      }
		    }
		    if (ExecToHw) {
			// Release the Test Segment Context, at the end of TestGroup execution
			test -> ReleaseTestSegmentContext (ExecEntryPoint);
		    }
		    // Unset the FlowNode PWT Execution Context, before ev_RunTime.Zap () is called
		    test -> UnSetFlowNodeExecutionContext ();
		    ev_RunTime.Zap();	// Clear out run-time tracking structure 
		    TIMESTAMP("EVO_FlowNode::Execute():Test - ev_RunTime.Zap()");

	            if (TR_DEBUG (EV_SID_SPARE9, BIT_0, FALSE)) {
                       test_end_shmem = EV_SharedMemory::AllocatedMemorySize();
		       char newName[PATH_MAX];
		       snprintf(newName, PATH_MAX, "%s/testers/%s/log/tests_run.log",
                           EV_NS(getenv("LTXHOME")),
                           EV_NS(tr_sp->tester_name));
		       static FILE *auto_sqa_log = NULL;
		       if ((auto_sqa_log = fopen (newName, "a+")) != NULL) {
                          fprintf(auto_sqa_log, "%-45s %10d %10d %10d\n", EV_NS(test->GetDisplayName()), test_begin_shmem, test_end_shmem, test_end_shmem - test_begin_shmem);
			  fclose( auto_sqa_log );
		       }
	            }
		   }

		}
		break;
	      case EV_SUBFLOW:
		{
                    is_subflow            = TRUE; 
		    EVO_SubFlow *sub_flow = (EVO_SubFlow *) symbol;
		    EntryMcl.Execute();
		    TIMESTAMP("EVO_FlowNode::Execute():SubFlow - EntryMcl.Execute()");
	
		    rval =  sub_flow -> Execute ();
		    TIMESTAMP("EVO_FlowNode::Execute():SubFlow - Execute()");
	
		    ExitMcl.Execute();
		    TIMESTAMP("EVO_FlowNode::Execute():SubFlow - ExitMcl.Execute()");
		}
		break;
	      case EV_BIN:
		  {
		      EVO_Bin* bin = (EVO_Bin*) symbol;
		      rval	   = bin->Execute(); 
		      // Moved the fix for LTXtr06226 in here from $ms/4gl_tools/bin_tool/bin_frame.cxx.
		      // That is because the bin information is not available if the test is executed
		      // from the test tool and not through the Flowtool of Operator Tool.This behaviour caused
		      // the following message to pop up, incorrectly ofcourse, although the hardware bins
		      // were actually assigned to the software bins.
		      // LTXtr15118.
		      int num_of_entries =(GetSharedFlowNode())->NumOfChildren();
		      // If the bin has no exit ports it can be assumed to be a terminal bin.
		      if ((num_of_entries == 0) && (bin->GetHWBin() == -1)) 
			tr_error_handler( ERR_EVERROR, BIN_TOOL, ERR_TR, "ERROR_2_STR",
					 0,__FILE__,__LINE__, "No hardware bin assigned.",
                                         "Please return to Bin Spreadsheet to complete the assignments");
		  }
		  break;
	      case EV_PLOT:
		{
		}
		break;
	      case EV_NULL_SYMBOL:
		break;
	      default:
		{
			/* this should NEVER happen */
		    tr_assert (0);
		    break;
		}
	    }
	    TIMESTAMP("EVO_FlowNode::Execute() - switch on node type");
	}
    } // if (tr_sp->reset_flag == EVs_RUN_MODE)
    if (enable_timers)
        // If timers are enabled, then stop the timers and loop through the
        // sites storing the current value of the timers.
    {
        FlowNodeTimer.GetCumulativeTimer().synchro_stop(FlowNodeTimer.GetLastExecTimer().synchro_stop() );
        ev_multi_float& effective_time = EVO_Flow::GetEffectiveTime(); 
        float last_exec_time           = FlowNodeTimer.GetLastExecTimer().read();
        float timer_val                = 0.0; 
        if (is_subflow == FALSE)
        {
            // SPR144493 - stop dividing per-site times by the number of sites
            timer_val = last_exec_time;
        }
        
        auto & enabledSites = EV_CURTP->GetEnabledSites();
        FlowNodeTimer.GetLastExecTimeExpr()->Jam(last_exec_time, enabledSites);
        FlowNodeTimer.GetCumulativeTimeExpr()->Jam(FlowNodeTimer.GetCumulativeTimer().read(), enabledSites);

        ev_SiteIterator Iter(EV_CURTP->GetEnabledSites());
        for (ev_SiteNumber site = Iter.Start();
             !Iter.Done();
             site = Iter.Next())
        {
            effective_time[site] += timer_val; 
        }
    }
    
    DoTrigger(EV_TRIG_AFTER);
    return rval;
}


void EVO_FlowNode::
ExecuteColumnSetup (int col, BaseSymbol *obj)
{
    EVf_PerColumnSetup *Setup = GetPerColumnSetup(col);
    if (Setup) Setup->Execute (obj);
}

void EVO_FlowNode::
ExecuteBlockSetup (int index, BasePtrArray &objs)
{
    EVf_PerColumnSetup *Setup = GetPerColumnSetup(index);
    if (Setup) Setup->Execute (objs);
}

EVf_PerColumnSetup* EVO_FlowNode::
GetPerColumnSetup (int index)
{
    EVf_PerColumnSetup *Setup = NULL;

    if (index >= 0)
    {
        Setup = (EVf_PerColumnSetup *)PerColumnSetup[index].dref();
        if (Setup == NULL)
        {
            Setup = new(BASE_SYMBOL_SHMINFO) EVf_PerColumnSetup();
            tr_assert (Setup != NULL);
            PerColumnSetup[index] = *Setup;
        }
    }

    return Setup;
}

/* ***************************************************************************** */

void EVO_FlowNode::
ExecuteReferencedTestSetup (int test_tm_index, bool entry, int reftest_domain_id, BasePtrArray &objs, bool skip_level, bool skip_digital_base)
{
    EVf_ReferencedTestSetup *Setup = GetReferencedTestSetup (test_tm_index, entry);
    if (Setup != NULL) {
	Setup -> ExecuteReferencedTest (reftest_domain_id, objs, skip_level, skip_digital_base);
    }
}

/* ***************************************************************************** */

EVf_ReferencedTestSetup *EVO_FlowNode::
GetReferencedTestSetup (int test_tm_index, bool entry)
{
    EVf_ReferencedTestSetup *Setup = NULL;

    int index = (test_tm_index * 2) + (entry ? 0 : 1);
    if (index >= 0) {
        Setup = (EVf_ReferencedTestSetup *)ReferencedTestSetup[index].dref();
        if (Setup == NULL) {
            Setup = new(BASE_SYMBOL_SHMINFO) EVf_ReferencedTestSetup ();
            tr_assert (Setup != NULL);
            ReferencedTestSetup[index] = *Setup;
        }
    }

    return Setup;
}

/* ***************************************************************************** */

void EVf_PerColumnSetup::
Execute (BaseSymbol *obj)
{
    BaseSymbol *lev = GetObject(0);

    // clear the levels object list if it doesn't match
    if ((LastObject() > 0) || (lev && (obj != lev))) Reset();

    // rebuild the levels object list if necessary
    if ((LastObject() < 0) && obj && (obj->GetType() == EV_LEVELS))
    {
        Objects[0] = *obj;
        Mcl.AddChild (((Levels *) obj)->GetMcl());
    }

    // execute the levels object list
    Execute();
}

/* ***************************************************************************** */

void EVf_PerColumnSetup::
Execute (BasePtrArray &objs)
{
    int ii, count, last;
    BaseSymbol *obj, *lev;

    // clear the levels object list if it doesn't match
    for (ii=0, count=0, last=objs.LargestDefined(); ii <= last; ii++)
    {
        obj = (BaseSymbol *)objs[ii].dref();
        if (obj && (obj->GetType() == EV_LEVELS))
        {
            lev = GetObject(count++);
            if (lev && (obj != lev))
            {
                Reset();
                break;
            }
        }
    }
    last = LastObject();
    if ((last >= 0) && (count != (last+1))) Reset();

    // rebuild the levels object list if necessary
    if ((LastObject() < 0) && (count > 0))
    {
        for (ii=0, count=0, last=objs.LargestDefined(); ii <= last; ii++)
        {
            obj = (BaseSymbol *)objs[ii].dref();
            if (obj && (obj->GetType() == EV_LEVELS))
            {
                Objects[count++] = *obj;
                Mcl.AddChild (((Levels *) obj)->GetMcl());
            }
        }
    }

    // execute the levels object list
    Execute();
}

/* ***************************************************************************** */

void EVf_PerColumnSetup::
ExecuteReferencedTest (int reftest_domain_id, BasePtrArray &objs, bool skip_level, bool skip_digital_base)
{
    int ii, count, last;
    BaseSymbol *new_obj, *old_obj;

    // clear the object list, if it doesn't match
    for (ii = 0, count = 0, last = objs.LargestDefined (); ii <= last; ii++) {
        new_obj = (BaseSymbol *) objs[ii].dref ();
	if (new_obj != NULL) {
	    switch (new_obj -> GetType ()) {
		case EV_MSD_OBJ:
		case EV_PAT_SETUP:
		    if (skip_digital_base == false) {
			// Check whether its same object in list or not
			old_obj = GetObject (count++);
			if (old_obj && (new_obj != old_obj)) {
			    // Objects change detected, Reset () the list abort the for loop
			    Reset ();
			    ii = last + 1; // to break out of for loop
			} // if (old_obj && (new_obj != old_obj))
		    } // if (skip_digital_base == false)
		    break;
		case EV_LEVELS:
		    if (skip_level == false) {
			// Check whether its same object in list or not
			old_obj = GetObject (count++);
			if (old_obj && (new_obj != old_obj)) {
			    // Objects change detected, Reset () the list abort the for loop
			    Reset ();
			    ii = last + 1; // to break out of for loop
			} // if (old_obj && (new_obj != old_obj))
		    } // if (skip_level == false)
		    break;
		case EV_PIN_STATE:
		case EV_SYNC_REFERENCE:
		    // Check whether its same object in list or not
		    old_obj = GetObject (count++);
		    if (old_obj && (new_obj != old_obj)) {
			// Objects change detected, Reset () the list abort the for loop
			Reset ();
			ii = last + 1; // to break out of for loop
		    } // if (old_obj && (new_obj != old_obj))
		    break;
		default:
		    break;
	    } // switch (new_obj -> GetType ())
	} // if (new_obj != NULL)
    } // for (ii = 0, ...)
    // clear the object list, if it contains more objects than new list
    last = LastObject ();
    if ((last >= 0) && (count != (last + 1))) {
	// More objects in old list, as compared to new list
	Reset ();
    } // if ((last >= 0) ...)
    // clear the object list, if it domain_id does not match
    if ((last >= 0) && (Mcl.GetDomainId () != reftest_domain_id)) {
	Reset ();
    }

    // rebuild the object list (if necessary)
    if ((LastObject () < 0) && (count > 0)) {
	// Set the domain_id of the MCL
	Mcl.SetDomainId (reftest_domain_id);
        for (ii = 0, count = 0, last = objs.LargestDefined (); ii <= last; ii++) {
            new_obj = (BaseSymbol *) objs[ii].dref ();
	    if (new_obj != NULL) {
		switch (new_obj -> GetType ()) {
		    case EV_MSD_OBJ:
			if (skip_digital_base == false) {
			    Objects [count++] = *new_obj;
			    Mcl.AddChild (((EVO_MSD *) new_obj) -> GetMcl ());
			} // if (skip_digital_base == false)
			break;
		    case EV_PAT_SETUP:
			if (skip_digital_base == false) {
			    Objects [count++] = *new_obj;
			    Mcl.AddChild (((EVO_PatSetup *) new_obj) -> GetMcl ());
			} // if (skip_digital_base == false)
			break;
		    case EV_LEVELS:
			if (skip_level == false) {
			    Objects [count++] = *new_obj;
			    Mcl.AddChild (((Levels *) new_obj) -> GetMcl ());
			} // if (skip_level == false)
			break;
		    case EV_PIN_STATE:
			Objects [count++] = *new_obj;
			Mcl.AddChild (((EVO_PinState *) new_obj) -> GetMcl ());
			break;
		    case EV_SYNC_REFERENCE:
			Objects [count++] = *new_obj;
			break;
		    default:
			break;
		} // switch (new_obj -> GetType ())
	    } // if (new_obj != NULL)
        } // for (ii = 0, ...)
    } // if ((LastObject () < 0) ...)

    // execute the ReferencedTest object list
    Execute ();
}

/* ***************************************************************************** */

void EVf_PerColumnSetup::
Execute()
{
    // pre-execute the objects (the list is compressed at this point)
    int last = LastObject ();
    for (int ii = 0; ii <= last; ii++) {
	BaseSymbol *obj_ptr = GetObject (ii);
	if (obj_ptr != NULL) {
	    switch (obj_ptr -> GetType ()) {
		case EV_MSD_OBJ:
		case EV_PAT_SETUP:
		    // Execute() on PSeq, PatSetup, and MSD object would be by SetupEntryObjects ()
		    // hence nothing to do here.
		    break;
		case EV_LEVELS:
		    (void) ((Levels *) obj_ptr) -> ExecPrep ();
		    break;
		case EV_PIN_STATE:
		    (void) ((EVO_PinState *) obj_ptr) -> ExecPrep ();
		    break;
		case EV_SYNC_REFERENCE:
		    (void) ((EVO_SyncReference *) obj_ptr) -> Execute ();
		    break;
		default:
		    break;
	    } // switch (obj_ptr -> GetType ())
	} // if (obj_ptr != NULL)
    } // for (int ii = 0; ...)

    if (last >= 0) {
        // Mcl.ExecStoredState();
        if (Mcl.NeedToRun ()) {
            ProfilerTimer pt1( "Execute Levels & PinState Content", __FILE__, __LINE__, 0 );
	    (void) Mcl.Execute ();
	} // if (Mcl.NeedToRun ())
    } // if (last >= 0)
}

/* ***************************************************************************** */

#endif

