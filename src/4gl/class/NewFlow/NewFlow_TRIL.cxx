//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Shelley Jeng
// Module: NewFlow_TRIL.cxx
// Created: Nov 29, 1994
// Description: This file contains all the Execute function for Flow, SubFlow
// and FlowNode. It is built under the stage 2.
//
//
// 	History:
//        9/25/95 -mpb-  Moved dirty system code from Flow::Exec to Ghost.cxx.
//       04-07-97  RST  Added AutoProfiler.
//       08/11/98  RST  Adding an execution on EVOF_ON_RESTART when the
//                      EV_CURTP->GetRunMode() is RETEST, only when there is
//                      OnRestart subflow.
//       06/20/00  YUX  Break out the loop in EV_SubFlow::Execute__vtl in case
//                      it get reset(tr_sp->reset_flag is not EVs_RUN_MODE)
//       02/12/02  son  Alignment project: Modified CadenceExecute__vtl() using stack classes

#include <NewFlow.hxx>
#include <TimeStamp.hxx>
#include <RunTimeData.hxx>
#include <UTL_FunctionCall.h>
#include <UTL_ProgramConfigFlag.h>

#include <Profiler/Region_Timer.hxx>
#include <dlog/EV_DlogBase.hxx>
#include <contextStack.hxx>
#include "thread_exception.hxx"
#include "UtlDatalogMethod.h"

#ifdef PHASE_EXEC_LIB
#include "SubflowSyncPublisherImpl.h"
#endif

#include <vector>

void EVO_FlowNode::
Stage2Initialize()
{
    Stage3Initialize();
};

boolean EVO_Flow::DoingOnLoadFlow = FALSE;
bool EVO_Flow::DoingOnBeginLot    = false;
bool EVO_Flow::DoingOnBinOverflow = false;
bool EVO_Flow::DoingOnWaferStart  = false;
bool EVO_Flow::DoingOnEndSite     = false;

#if PHASE_EXEC_LIB 

void EVO_Flow::ExecProgramConfig()
{
    // Execute Program Config function call
    if (!ProgramConfig.IsNull())
    {
	EnableProgramConfig epc;    // disable driver calls from accessing pin funcs.
	DoingOnLoadFlow = TRUE;     // allow function calls that set active objects
	UTL_FunctionCall *programConfig = ProgramConfig.dref();
	programConfig->Execute();
	DoingOnLoadFlow = FALSE;
    }
}

void EVO_Flow::
BeforeExec(bool inReset)
{
   Region_Timer rt( "EVO_Flow::BeforeExec", __FILE__, __LINE__, this );
    ExecMask();

    // Null out only the SelectedSites bins (otherwise RETEST bin count doesn't match,
    // as it looks for Bin object pointer to decrement the last test's Bins).
    ev_SiteIterator Iter (EV_CURTP->GetSelectedSites());
    for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ()) {
        if (!Bin()[site].IsNull())
        {
            if (inReset)
            {
                EVO_Bin * bin = static_cast<EVO_Bin*>(Bin()[site].dref());
                bin->DecPerSiteCount(site);
            }
            Bin()[site]->DelAncestor(this);
            Bin()[site].SetNull();  
        }
        // We need to clear CombinedBin as well, but not decrement the per site count.
        // The combined bin getting set does not increment the count
        if (!CombinedBin[site].IsNull())
            CombinedBin[site].SetNull();

        if( !BinWithNullHardware[site].IsNull() )
        {
            if (inReset)
            {
                EVO_Bin * bin = static_cast<EVO_Bin*>(BinWithNullHardware[site].dref());
                bin->DecPerSiteCount(site);
            }
            BinWithNullHardware[site]->DelAncestor(this);
            BinWithNullHardware[site].SetNull();  
        }
    }
    if (FlowTimer.GetEnableTimers())
    {
        eVt_timestamp start_time_stamp = FlowTimer.GetCumulativeTimer().synchro_start( FlowTimer.GetLastExecTimer().synchro_start(0.0) );  // 2-20-95 VG
        FlowTimer.StartTimers( start_time_stamp );  // 2-20-95 VG
        EffectiveTime = 0.0;
    }
}

void EVO_Flow::
AfterExec()
{
   Region_Timer rt( "EVO_Flow::AfterExec", __FILE__, __LINE__, this );
    if (FlowTimer.GetEnableTimers())
    {
        FlowTimer.GetCumulativeTimer().synchro_stop( FlowTimer.GetLastExecTimer().synchro_stop() ); // 2-20-95 VG
        Expr* cumulative_expr = FlowTimer.GetCumulativeTimeExpr();
        Expr* last_exec_expr = FlowTimer.GetLastExecTimeExpr();

        ev_SiteIterator Iter(EV_CURTP->GetSelectedSites());
        for (ev_SiteNumber site = Iter.Start();
             !Iter.Done();
             site = Iter.Next())
        {
            float effective_time = EffectiveTime.GetValue(site); 
            last_exec_expr->Jam(effective_time,site);
            float cumulative_value = cumulative_expr->GetValue(site)
                                     + effective_time;
            cumulative_expr->Jam(cumulative_value, site);
        }
        // The Jamming of the timer expression is handled with during the binout.
    }

    int global_bits = EV_CURTP->GetGlobalBits();
    if ((global_bits & EV_DO_DLOG)
        && (EV_DlogBase::GetDlogSamplingFlag() == TRUE))
        // Update the bin info in the dlog stream
    {
        ev_SiteIterator Iter(EV_CURTP->GetSelectedSites());
        for (ev_SiteNumber site = Iter.Start();
             Iter.Done() == FALSE;
             site = Iter.Next())
        {
            if (!Bin()[site].IsNull())
            {
#if NEVER
                EV_BinDlog* dlog = new EV_BinDlog((EVO_Bin*)Bin[site].dref(), site);
                dlog->SetDLogSite(site);
                dlog->SetFile(__FILE__);
                dlog->SetLine(__LINE__);
                dlog->DlogImmediateFormats();
#endif
            }
        }
    }
}

void EVO_Flow::
LoadOnLoadFlow ()
{
   Region_Timer rt( "EVO_Flow::LoadOnLoadFlow", __FILE__, __LINE__, this );
   int change_flags = EV_CURTP -> TestChangeFlags (EVG_ONLOAD_FLOW_DONE);
   BaseSymbol *anf = EV_CURTP -> GetActiveNewFlow ();
   TR_DEBUG3 (NEW_FLOW, BIT_16, FALSE, "EVO_Flow::LoadOnLoadFlow(),this=%s, change flags = %d, anf = 0x%X",
 Id(), change_flags, anf );
   if ( change_flags == 0 && this == anf )
   {
       ExecuteEvent(EVOF_ON_LOAD);
       EV_CURTP -> SetChangeFlags (EVG_ONLOAD_FLOW_DONE);
   }
//     if ((EV_CURTP -> TestChangeFlags (EVG_ONLOAD_FLOW_DONE) == 0)
// 	&& (this == EV_CURTP -> GetActiveNewFlow ()))
//     {
// 	EVO_SubFlow* subflow = GetEntryPoint(EVOF_ON_LOAD);
// 	if (subflow != NULL) 
// 	    subflow->Execute();
// 	EV_CURTP -> SetChangeFlags (EVG_ONLOAD_FLOW_DONE);
//     }
}

boolean EVO_Flow::
ExecuteEvent(evo_flow_entry_point event, boolean do_site_enable  )
{
   ProfilerTimer rt( "Event Execution", __FILE__, __LINE__, this );
    boolean rval = FALSE; 

	WNQueue SetupNotify;
	TR_DEBUG3 (NEW_FLOW, BIT_16, FALSE, "ENTER EVO_Flow::ExecuteEvent(),this=%s, entry = %d, site enable = %d",
           Id(), (int)event, (int)do_site_enable );

	ev_RunTime.ReportFlowExec (event);
        DoingUsrCal        = false;
        DoingOnLoadFlow    = false;
        DoingOnBeginLot    = false;
        DoingOnBinOverflow = false;
        DoingOnWaferStart  = false;
        DoingOnEndSite     = false;

	if ( do_site_enable ) // for LTXtr08136, others,  6-24-97 VG
	{
  	    EV_CURTP->GetEnabledSites() = EV_CURTP->GetSelectedSites(); // LTXtr07168 6-20-97 VG
        }
        
	EVO_SubFlow* subflow = NULL;    // execute the subflow
	subflow	= GetEntryPoint(event);
	if (subflow != NULL)
    {
        DatalogStopDoCollection safeGuard((event == EVOF_ON_BEGIN_LOT // Restores Datalog in destructor
                                        || event == EVOF_START_OF_WAFER));
        StackContext stkCtx(this); // Push BaseSymbol ptr onto stack
	      rval = subflow->Execute();
    }

	if ( event == EVOF_ON_INIT_FLOW ) // this code should really be in Ghost.cxx directly after the call
        {                                 // flow->ExecuteEvent(EVOF_ON_INIT_FLOW); for LTXtr08136  6-26-97 VG
	  TR_DEBUG2 (NEW_FLOW, BIT_16, FALSE, "ENTER EVO_Flow::ExecuteEvent(),this=%s, entry = %d, doing disable check",
		     Id(), (int)event );
	  ev_SiteInfo& enabled_sites = EV_CURTP->GetEnabledSites();
	  // enabled sites is an alias for the object in EV_CURTP. 
	  ev_SiteIterator Iter(enabled_sites);
	  for (ev_SiteNumber site = Iter.Start();
	       !Iter.Done();
	       site = Iter.Next())
	    // Loop through the sites that are still enabled. If there's a bin
	    // registered for them in the Bin array, disable them so that they
	    // won't execute with the next event.
	    {
	      if (!Bin()[site].IsNull())
		enabled_sites.RemoveSite(site);
	    }
	}
	
	ev_RunTime.ReportFlowExec ();	
        DoingUsrCal = FALSE;
        DoingOnLoadFlow = FALSE;
        // Make sure that this is always turned off at this point.

    return rval;
}

EVO_Flow::SubFlowContextFlag EVO_Flow::UpdateSubFlowContextFlag(const EVO_SubFlow *subflow)
{
    EVO_Flow *flow = (EVO_Flow *)EV_CURTP->GetActiveNewFlow();
    if (!flow || !subflow)
        return NoFlag;

    if (subflow == flow->GetEntryPoint(EVOF_ON_LOAD)) {
        DoingOnLoadFlow = true;
        return OnLoadFlag;
    }
    else if (subflow == flow->GetEntryPoint(EVOF_USR_CAL)) {
        // Check the entrypoint to see if it's a calibration run. If so make
        // sure that the runtime system will know about it.
        DoingUsrCal = true;

        // This will force a reverification of the cal setups to work properly 
        EV_CURTP->SetCalTransactionCount();

        return UsrCalFlag;
    }
    else if (subflow == flow->GetEntryPoint(EVOF_ON_BEGIN_LOT)) {
        DoingOnBeginLot = true;
        return OnBeginLot;
    }
    else if (subflow == flow->GetEntryPoint(EVOF_BIN_OVERFLOW)) {
        DoingOnBinOverflow = true;
        return OnBinOverflow;
    }
    else if (subflow == flow->GetEntryPoint(EVOF_START_OF_WAFER)) {
        DoingOnWaferStart = true;
        return OnWaferStart;
    }
    else if (subflow == flow->GetEntryPoint(EVOF_ON_END_OF_SITE)) {
        DoingOnEndSite = true;
        return OnEndSite;
    }

    return NoFlag;
}

void EVO_Flow::ResetSubFlowContextFlag(SubFlowContextFlag flag)
{
    switch (flag) {
        case OnLoadFlag   : DoingOnLoadFlow    = false; break;
        case UsrCalFlag   : DoingUsrCal        = false; break;
        case OnBeginLot   : DoingOnBeginLot    = false; break;
        case OnBinOverflow: DoingOnBinOverflow = false; break;
        case OnWaferStart : DoingOnWaferStart  = false; break;
        case OnEndSite    : DoingOnEndSite     = false; break;
        default: break;
    }
}


boolean EVO_Flow::
Execute__vtl()
{
	Region_Timer rt( "EVO_Flow::Execute__vtl", __FILE__, __LINE__, this );

	TIMESTAMP_SECTION("EVO_Flow::Execute__vtl()");
	IncRunNumber();

	LTXC::Exception::ThrowExceptionOnReset();

  {
    StackContext stkCtx(this); // Push BaseSymbol ptr onto stack to keep the error message of some SUTs consistent after this change
    // Bring the PWT system up to date
    UpdatePWT();
  }

        // if there is EVOF_ON_RESTART subflow, use that one instead
	if (( EV_CURTP->GetRunMode() == EV_TP_RETEST ) && GetEntryPoint( EVOF_ON_RESTART ))
		return ExecuteEvent( EVOF_ON_RESTART, FALSE );

	return ExecuteEvent( EVOF_ON_START, FALSE );  // this is the only case where the enabled sites are not
	// reset to the selected sites, 6-26-97 VG
}


#if NEVER
boolean EVO_SubFlow::
DoEarlyBinOut(int state, const ev_PackedSiteInfo& sites)
{
    boolean rval           = FALSE;
        // This policy causes more headaches than it fixes problems. This needs
        // to be revisted.
    EVO_FlowNode* flownode = GetFlowNode(state);
    if ((flownode != NULL)
	&& (flownode->GetExecuteObj()->GetType() == EV_BIN)
	&& (flownode->AnyChildren() == FALSE))
    {
	ev_SiteInfo old_enabled_sites = EV_CURTP->GetEnabledSites();
	EV_CURTP->GetEnabledSites().SetSite(sites);
	flownode->Execute();
	EV_CURTP->GetEnabledSites() = old_enabled_sites;
			// Cause the binout action
	rval = TRUE; 
    }
    return rval;
}
#else
boolean EVO_SubFlow::
DoEarlyBinOut(int, const ev_PackedSiteInfo&)
{
    return FALSE;
}
#endif


struct SyncPointBranchNode {
  int State;
  int SyncPointId;
  ev_SiteInfo Sites;

  SyncPointBranchNode() : State(-1), SyncPointId(-1), Sites(false) { }
  SyncPointBranchNode(int state, int id, const ev_SiteInfo &sites) 
    : State(state), SyncPointId(id), Sites(sites, false) 
  { }
  
  SyncPointBranchNode(const SyncPointBranchNode &other) 
    : State(other.State), SyncPointId(other.SyncPointId), Sites(other.Sites)
  { }

  SyncPointBranchNode& operator=(const SyncPointBranchNode &other)
  {
    if (this != &other) {
      State = other.State;
      SyncPointId = other.SyncPointId;
      Sites = other.Sites;
    }
    return *this;
  }
};

// used in SyncPointsTest unit test 
EV_FlowBranchStack dianas_branch_stack;

boolean EVO_SubFlow::
Execute__vtl()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    ProfilerTimer rt( "Execution of SubFlow", __FILE__, __LINE__, this );
    TIMESTAMP_SECTION("EVO_SubFlow::Execute__vtl()");
    TR_DEBUG1 (GHOST, BIT_16, FALSE, "ENTER EVO_SubFlow::Execute__vtl(),this=%s",Id());
    WNQueue SetupNotify;

    //ev_NewFlowWhereStack dummy(__FILE__, __LINE__, this );
    eVt_timestamp start_time_stamp;
    ev_multi_float& effective_time = EVO_Flow::GetEffectiveTime(); 
    boolean enable_timers          = boolean(SubFlowTimer.GetEnableTimersExpr()->GetValue());
    if (enable_timers)
    {
        start_time_stamp = SubFlowTimer.GetCumulativeTimer().synchro_start( SubFlowTimer.GetLastExecTimer().synchro_start(0.0) );	
    }

    // update context flag
    EVO_Flow::SubFlowContextFlag cxtFlag = EVO_Flow::UpdateSubFlowContextFlag(this);

    EV_CURTP->PushVerifyBinMode (GetVerifyBin());  // set this SubFlow's verify bin mode by pushing it onto the top of the stack
    boolean rval = TRUE;
    IncRunNumber();
    
    EV_FlowBranchStack branch_stack;
			// Use this to deal with branching during execution.
    
    std::vector<SuspendedNode> suspendedNodes;

    TIMESTAMP("EVO_SubFlow::Execute__vtl() - Semaphores, WNQuese, Timers init");

    DoTrigger(EV_TRIG_BEFORE);

    Resync();
    
    int StartState		   = GetSharedSubFlow()->GetStartState();

    ev_SiteInfo& enabled_sites			= EV_CURTP->GetEnabledSites();
			// This is purposefully a reference intended to act as
			// an alias for the enabled sites in EV_CURTP.

    ev_SiteInfo orig_enabled_sites = enabled_sites;
			// store the enabled sites, and before exiting this
			// routine, restore the enabled sites to what they were
			// before entering
    int orig_enabled_sites_generation = EV_CURTP->GetCurrentGeneration();
			// Store the generation counter too so we can tell if the
			// enabled sites is still valid
    branch_stack.Push(StartState, enabled_sites);

    // SPR146034 - new Sync Point support
    // Nodes that are Sync Points are kept in their own list and executed in the
    // order of their Sync Point IDs -- see RenumberSyncNodeIds for how this is managed.
    int syncPointFlowNodesSize = GetSharedSubFlow()->GetMaxSyncPointId() + 1;
    std::vector<SyncPointBranchNode> syncPointFlowNodes(syncPointFlowNodesSize);
    int numSyncPointFlowNodes = 0;


    if (enable_timers)
    {
        // SPR144493 - stop dividing per-site times by the number of sites
        float overhead_per_site = SubFlowTimer.GetLastExecTimer().read();
        ev_SiteIterator Iter(enabled_sites);
        for (ev_SiteNumber site = Iter.Start();
             !Iter.Done();
             site = Iter.Next())
        {
            effective_time[site] += overhead_per_site; 
        }
    }
    
    float overhead       = 0.0;
    float overhead_start = 0.0; 
    if (enable_timers)
    {
        overhead_start = SubFlowTimer.GetLastExecTimer().read(); 
    }

    while (!branch_stack.Empty()  ||  numSyncPointFlowNodes > 0)
    {
	int state       = 0;
	int port_number	= -1; 
	int next_port	= -1; 

	boolean NewState = TRUE;
        bool DoSyncExecution = false;

        if (branch_stack.Empty()) {
          // SPR146034 
          // if the branch_stack is empty, then execute the next sync node
          for (int i = 0; i < syncPointFlowNodesSize; i++) {
            if (syncPointFlowNodes[i].SyncPointId != -1) {
              state = syncPointFlowNodes[i].State;
              enabled_sites = syncPointFlowNodes[i].Sites;
              EVO_FlowNode* syncNode = GetFlowNode(state);
              syncPointFlowNodes[i] = SyncPointBranchNode();  // clear entry
              numSyncPointFlowNodes--;
              DoSyncExecution = true;
              break;
            }
          }
        }
        else
          branch_stack.Pop(state, enabled_sites);

	while (state != -1)
	{

            //it should break out the loop(in case self-loop) if get reset - YUX
            if (tr_sp->reset_flag != EVs_RUN_MODE)
                break;

	    EVO_FlowNode* flownode = GetFlowNode (state);
	    if (flownode == NULL)
		break;

            //SPR146034, new Sync Point support
	    if (flownode->IsSyncPoint() && !DoSyncExecution) {
              if (syncPointFlowNodes[flownode->GetSyncPointId()].SyncPointId != -1)
                syncPointFlowNodes[flownode->GetSyncPointId()].Sites.AddSite(enabled_sites);
              else {
                syncPointFlowNodes[flownode->GetSyncPointId()] = 
                  SyncPointBranchNode(state, flownode->GetSyncPointId(), enabled_sites);
                numSyncPointFlowNodes++;
              }
              break;
            }
            DoSyncExecution = false;

	    if (NewState) {
		flownode->ManageSuspend(enabled_sites, suspendedNodes);
		NewState = FALSE;
	    }
	    port_number	= flownode->GetPortNumber();
			// If the next_port is a -1 (which indicates that no
			// connection exists between this flownode out the given
			// exit port), then the port_number of the flownode is
			// used to indicate the execution results for the
			// currently enabled sites. The calling subflow can then
			// use this information to continue its execution.


            float before_exec = (enable_timers == TRUE
                                 ? SubFlowTimer.GetLastExecTimer().read()
                                 : 0.0); 

            // this is for the unit test
            //     /vobs/objects/flow/unit_test/SyncPointsTest.cpp
            extern bool LtxUnitTestProgram;
            if (LtxUnitTestProgram)
              dianas_branch_stack.Push(state, enabled_sites);

        // Let Sync Execution (above check) take priority over Alignment Anchor, so we don't actually 
        // execute the Alignment wait until the instance actively tries to execute the 
        // FlowNode that has the Alignment Anchor (not just reached it with one site as the case 
        // with SyncPoint)
        if (flownode->IsAlignmentAnchor()) {
            std::stringstream alignStack;
            {
              ContextStackIterator ctxIter;
              for (BaseSymbol* node = ctxIter.startLoop(); node; node = ctxIter.nextEntry())
                  alignStack << node->GetDisplayName() << ":";
            }
            alignStack << flownode->GetName();
            stgcore::SubflowSync::reachedSyncPoint(alignStack.str(), stgcore::SubflowSync::PointType::Align, alignStack.str());
            // function returns immediately unless in MIMA mode, but MIMA needs to wait
            // for notification from Host to continue
            stgcore::SubflowSync::waitAtSyncPoint();
        }

            flownode->Execute();


	    // diana, spr76300, 7/2003 - If this is the OnLoad subflow, then it is
	    // possible that the active loadboard can change in flownode->Execute().
	    // Added this new flag which SetActiveLoadboard sets specifically for
	    // this execution loop to monitor. When this happens we need to
	    // reinitialize the enabled sites cache that we use to reset the enabled
	    // sites at the end of the loop below (if the number of sites changes
	    // then the enabled sites will change with it).
	    if ( orig_enabled_sites_generation != EV_CURTP->GetCurrentGeneration() ) {
	      orig_enabled_sites = EV_CURTP->GetEnabledSites();
	      orig_enabled_sites_generation = EV_CURTP->GetCurrentGeneration();
	    }
	    
            float after_exec = (enable_timers == TRUE
                                ? SubFlowTimer.GetLastExecTimer().read()
                                : 0.0); 
	    next_port = ManageExecBranchStack(branch_stack,
					      enabled_sites,
					      flownode, suspendedNodes);

            const Expr* action = flownode->GetActionExpr(next_port);
            if (action != NULL)
                (void)action->GetValue();
            
	    state = flownode->GetNextStateByPort(next_port);
	    //SPR 97207
	    if (state != -1)
	    {
		flownode->IncTraverseCount(next_port);
		if (enable_timers)
		    flownode->GetIntervalTimeExpr(next_port)->Jam(SubFlowTimer.GetLastExecTimer().read());
	    }

            if (enable_timers)
            {
                // First jam the interval time
                float overhead_stop = SubFlowTimer.GetLastExecTimer().read();
                // now grab the time time since the start.
                overhead           += (overhead_stop - overhead_start
                                       - (after_exec-before_exec));
                // The overhead is the time between spent doing other things
                // than executing the flownode. Therefore we have to subtract
                // off the time spent in the flownode (which is handled
                // internally in the flownode execute).
                
                overhead_start = overhead_stop; 
            }
	}

			// Set the ExecResultExpr
	ExecResultExpr.Jam(port_number, enabled_sites);
        if (enable_timers) // If timers are enabled, then stop the timers and
            // loop through the sites storing the current value of the timers.
        {
            eVt_time last_exec_time        = SubFlowTimer.GetLastExecTimer().read();
            eVt_time cumulative_time       = SubFlowTimer.GetCumulativeTimer().read();
            
            // SPR144493 - stop dividing per-site times by the number of sites
            float overhead_per_site        = overhead;

            SubFlowTimer.GetLastExecTimeExpr()->Jam(last_exec_time,enabled_sites);
            SubFlowTimer.GetCumulativeTimeExpr()->Jam(cumulative_time,enabled_sites);

            ev_SiteIterator Iter(enabled_sites);
            for (ev_SiteNumber site = Iter.Start();
                 !Iter.Done();
                 site = Iter.Next())
            {
                effective_time[site] += overhead_per_site; 
            }
        }      // end if (enable_timers)
    }
    QueueEvent();

    DoTrigger(EV_TRIG_AFTER);
    EV_CURTP->PopVerifyBinMode (); // pop this SubFlow's verify bin mode off the stack
    enabled_sites = orig_enabled_sites; // Restore the original enabled site
        // value. The value of ExecResultExpr should store the exit patch of
        // each device so that the caller can branch as desired.
    ev_PackedSiteInfo temp_sites(orig_enabled_sites);
    ev_RunTime.GetSuspendedSites () &= ~temp_sites; // Revert the suspended sites to 
	// the original setup when entering the sub flow
    ev_RunTime.GetAllSuspendedSites() &= ~temp_sites; // for Unison SuspendedSites

    TIMESTAMP("EVO_SubFlow::Execute__vtl() - Actions after while loop (exit port, Queue, Trigger & timers)");
    TR_DEBUG2 (GHOST, BIT_16, FALSE, "EXIT  EVO_SubFlow::Execute__vtl()=%s, this=%s", BooleanName(rval),Id ());
    if (enable_timers)
    {
        SubFlowTimer.GetCumulativeTimer().synchro_stop(SubFlowTimer.GetLastExecTimer().synchro_stop());
    }

    // restore context flag
    if (cxtFlag != EVO_Flow::NoFlag)
        EVO_Flow::ResetSubFlowContextFlag(cxtFlag);
        
    return rval;
}


#endif






