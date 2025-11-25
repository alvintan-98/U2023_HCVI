
//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: Plot.cxx
// Created: May 03, 1995
// Description:
//

class EV_VSegData;
class EV_VSegVectorMap;
class EV_SegErrorData;

#include <Plot.hxx>
#include <RunTimeData.hxx>
#include <contextStack.hxx>
#include <EV_RuntimeParamCheck.hxx>
#include <UTL_TestInterfaceSupport.h>
#include <UTL_UTest.h>
#include <UtlDatalogMethod.h>
#include <UTL_ModelInterface.h>


#ifdef PHASE_EXEC_LIB
#include "UTL_GenBurstExec.h"

extern int ev_i_am_utlrt;

namespace {
  boolean ExecCallbackFunc() {
      EV_RuntimeParamCheck::SetCheckFail(false); // init to no fails
      EV_RuntimeParamCheck::SetCheckFlag(false); // suppress errors
            
      // load parameters
      UUT_Block *block = ev_RunTime.GetActiveTestBlock();
      if (block)
          block->LoadParamsIntoExecObj();

      boolean result = UTL_CallbackFunctionStack::CallCallbackTF(EV_CURTP->GetDisplayableSite());
      EV_RuntimeParamCheck::SetCheckFlag(true);
      if (EV_RuntimeParamCheck::GetCheckFail())
	  return FALSE;
      return result;
  }
}

class PlotContextFlagger {
public:
    PlotContextFlagger() { 
        if (UTL_BurstManager::instance() -> GetActivePatSetup() != NULL)
            UTL_SetCaptFirstFailCycle(true); 
    }
    ~PlotContextFlagger() { 
        if (UTL_BurstManager::instance() -> GetActivePatSetup() != NULL)
            UTL_SetCaptFirstFailCycle(false); 
    }
};

boolean EVO_Plot::
LastTestValid()
{
    boolean rval = FALSE; 
    rval = UTL_CallbackFunctionStack::ValidCallback();
    return rval;
}

boolean EVO_Plot::
ExecLastTest()
{
    return ExecCallbackFunc();
}

boolean EVO_Plot::
ExecLastTestComplete()
{
    return ExecCallbackFunc();
}

int EVO_Plot::
LastTestCount()
{
    return ev_RunTime.GetLastBurstCycleCount(EV_CURTP->GetDisplayableSite());
}

void EVO_Plot::
DatalogLastTest()
{
}

void EVO_Plot::
Restore()
{
   RestoreAxes();
   RestoreTester(false);
}

boolean EVO_Plot::
Execute__vtl()
			// BITS 28-31 are used for timing different parts of the
			// execution 
{
    // This constructor flags the runtime that it's executing in service to the PlotTool, and therefore should
    // always collect and store the first failing cycle number.  When we pass out of this function for any reason,
    // the destructor clears the runtime flag.
    PlotContextFlagger plotContext;

    StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1(PLOT,BIT_0,FALSE,
	      "ENTER EVO_Plot::Execute(), this = %s",
	      Id());
    EVO_FlowNode* node = ev_RunTime.GetEVOFlowNode();

    // 3/02 B. Brune added this check for ART tests
    extern int tr_sw_test_program;
    if(!tr_sw_test_program)
    {
	// LTXtr06506 by Tony Yee, 6/28/96
	if (node == NULL) {
	    TR_DEBUG0(PLOT,BIT_0,FALSE,
		      "EVO_Plot::Execute(), ev_RunTime->GetEVOFlowNode() is NULL");
	    tr_error_handler ( ERR_CONTINUE, PLOT, ERR_TR, "ERROR_2_STR", 0,
			       __FILE__, __LINE__, "Can't execute a plot until the active flow node is initialized.", "");
	    SetHalt( TRUE );   // Had to do this so the plotViewTool won't be spawn by the plotDataTool. tyee
	    return(FALSE);
	}
    }
    // Following code is a short term fix under spr 90230 to protect the crash until we can get a fully robust design.
    // This part of code will get removed in a later release when we have the fix.
    if (node != NULL) {
	BaseSymbol* exec_obj = node -> GetExecuteObj();
	if (exec_obj != NULL) {
	    for (int ii = 0; ii < NumTestSpaces; ii++) {
		if (GetTestSpaceStatus(ii).IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls) == FALSE) {
		    if (GetTestGroup(ii) == NULL) {
			EV_WARNING1 (FALSE, "Unable to execute Plot %s. No test group is specified.", EV_NS(GetName()));
			SetHalt( TRUE );   // Had to do this so the plotViewTool won't be spawned by the plotDataTool.
			return FALSE;
		    }
		    else if ((node->GetSharedFlowNode() != GetTestGroup(ii)->GetSharedFlowNode())) {
			tr_error_handler (ERR_EVERROR, PLOT, ERR_TR, "PLOT_TEST_OBJ", 0, __FILE__, __LINE__,
					  EV_NS(GetName()),
					  EV_NS(GetTestGroup(ii)->GetDisplayName()),
					  EV_NS(ev_RunTime.GetTestName()));
			SetHalt( TRUE );   // Had to do this so the plotViewTool won't be spawned by the plotDataTool.
			return(FALSE);      
		    }
		}
		else if (ev_i_am_utlrt && !LastTestValid()) {
		    EV_WARNING1(FALSE, "Unable to execute Plot %s. "
		                "No CallbackFunction is defined.", EV_NS(GetName()));
		    SetHalt(TRUE); // not to start plotViewTool
		    return FALSE;
                }
	    }
	}
    }

    //Register the Plot Object into the ShmptrArray in TestProg object
    EV_CURTP->RegisterGlobalPlotOrMarginObject (EVO_PlotPtr(this));

    EV_FILTER_TYPE break_type = EV_CURTP->GetBreakFilter();
    EV_TRIG_BIT_FIELD dlog_bits = EV_CURTP->GetGlobalBits();
    EV_TRIG_BIT_FIELD saved_bits = EV_CURTP->GetPureGlobalBits(); // LTXun16636
    bool savedMasterControl = UTLDatalogMethod::GetMasterControl();

    // Used for later restoration of the breakpoint setup
    // Turn off breakpoints for plot execution
    EV_CURTP->SetBreakFilter(EV_FILTER_OFF); // This needs to be done last because it sets the GlobalBits. peh 04-16-03

    if (PlotStatus.IsBitSet(EVP_PlotStatus::SinglePointExec))
    {
	//  EV_CURTP->SetGlobalBits(EV_TRIG_BIT_FIELD((dlog_bits | EV_DO_DLOG ) & ~EV_DLOG_FAIL_ONLY));
    }
    else
    {
       // Turn off breakpoints for plot execution
       EV_CURTP->SetGlobalBits(EV_TRIG_BIT_FIELD(dlog_bits & ~EV_DO_DLOG));
       UTLDatalogMethod::SetMasterControl(true); // disable all datalog
    }

    // save active test block if TestGroup mode
    UUT_Block *block = 0;
    for (int idx = 0; idx < NumTestSpaces; ++idx) {
        if (!GetTestSpaceStatus(idx).IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls)) {
            block = ev_RunTime.GetActiveTestBlock();
            break;
        }
    }

    // Restore to the state before Re-Execute Point
    LastSinglePointRestore();

    SetHalt(FALSE);	// Reset halt bit
    SetReadable(FALSE);	// Plot does not start out in a readable state
    
    double start_overall,stop_overall;
    if (TR_DEBUG(PLOT,BIT_28,FALSE))
	start_overall = ev_GetTime();

    if (SinglePointExec () == FALSE)
	ev_RunTime.CharStartEvent (this, GetAxis (0), GetAxis (1));
		
    if (PlotStatus.IsBitSet(EVP_PlotStatus::PreCondition))
			// precondition the device by executing the test in each
			// TestSpace for this plot before reducing the Mcl's 
    {
        TR_DEBUG1 (PLOT,BIT_0,FALSE,
         "EVO_Plot::Execute(), in EVP_PlotStatus::PreCondition loop, %d testspaces",
              NumTestSpaces );

	for (int test_space = 0; test_space < NumTestSpaces; test_space++)
	    TestSpace[test_space]->PreloadExecute();
    }

			// Now decide the style of execution
    if (PlotStatus.IsBitSet(EVP_PlotStatus::SinglePointExec))
    {
	TR_DEBUG1(PLOT, BIT_1, FALSE,
		  "EVO_Plot::Execute() Executing EVP_PlotStatus::SinglePointExec at %s",
		  SinglePoint.Print());
        GetLastValuesForAxes();
			// Finds out what the value of the axis tracking
			// parameters so that they can be restored later. Note
			// that the restore for this is a manual operation in
			// the plot view tool
	ExecutePoint(SinglePoint);

	LastSinglePoint = this;
    }
    else if (PlotStatus.IsBitSet(EVP_PlotStatus::TestMethodExec))
    {
	TR_DEBUG0(PLOT, BIT_1, FALSE,
		  "EVO_Plot::Execute() Executing EVP_PlotStatus::TestMethodExec" );
	SetReadable(SetupDataSpaces());
    }
    else
    {
        PlotStatus.SetState(EVP_PlotStatus::Readable, ExecPrep());
	if (PlotStatus.IsBitSet(EVP_PlotStatus::Readable))
	{
            TR_DEBUG1 (PLOT,BIT_0,FALSE,
                       "EVO_Plot::Execute(), PlotMode = %d",
                       (int)PlotMode );

            if ((PlotMode == BINARY_PLOT)
                || (PlotMode == BINARY_WITH_EDGE_DETECT)
                || (TR_DEBUG(PLOT, BIT_31, FALSE)))
            {
                NewExecuteBinary();
                if ((PlotMode == BINARY_WITH_EDGE_DETECT)
                    || (TR_DEBUG(PLOT, BIT_30, FALSE)))
                {
                    ExecuteEdgeDetect();
                }
            }
            else if (PlotMode == LINEAR_PLOT)
            {
                ExecuteLinear();
            }
            else
            {
                EV_ASSERT1(FALSE, "Illegal plot mode %d", PlotMode);
            }
            if (TR_DEBUG(PLOT, BIT_24, FALSE))
            {
                for (int ii = 0; ii < NumTestSpaces; ii++)
                {
                    fprintf(stderr,
                            "Data for TestSpace[%d]\n", ii);
                    TestSpace[ii]->GetDataHolder().DebugDump();
                }
            }
	}
	ExecCleanUp();
    }

    if (SinglePointExec () == FALSE)
	ev_RunTime.CharEndEvent (GetAxis (0), GetAxis (1));

    if (TR_DEBUG(PLOT,BIT_28,FALSE))
    {
	stop_overall = ev_GetTime();
	fprintf(stderr,"%s %d: EVO_Plot::Execute() Overall plot execution took %sS\n", 
		EV_NS(__FILE__),__LINE__,EV_NS(feng(stop_overall-start_overall,0)));
    }

    if (block) // restore active test block
        ev_RunTime.RegisterTestBlock(block);

    EV_CURTP->SetBreakFilter(break_type);
    EV_CURTP->SetGlobalBits(saved_bits);	 // LTXun16636 
    UTLDatalogMethod::SetMasterControl(savedMasterControl);
    // Reset the breakpoint state to its previous value
    
    Notify(EV_INTERTOOL, EV_CHANGE, 100);
    // Notify of 100% execution.

    //Remove the Plot Object from the ShmptrArray in TestProg object.
    EV_CURTP->RemovePlotOrMarginObject(EVO_PlotPtr(this));
    
    TR_DEBUG2(PLOT,BIT_0,FALSE,
	      "EXIT  EVO_Plot::Execute()=%d, this = %s",
	      PlotStatus.IsBitSet(EVP_PlotStatus::Readable),Id());

    return PlotStatus.IsBitSet(EVP_PlotStatus::Readable);
}

void EVO_Plot::
BreakpointCleanup__vtl(boolean ghost_cleanup)
{
    if(ghost_cleanup == TRUE) {
        RestoreAxes();
    }
    else if (ev_RunTime.GetEVOFlowNode() && SinglePointExec() == FALSE)
        RestoreTester(true);
}

void EVO_Plot::RestoreTester(bool execSetupMcls)
{
    EVO_FlowNode *node = ev_RunTime.GetEVOFlowNode();
    if (!node)
        return;

    node->PreExec();
    node->ExecuteEntryMcl();

    if (execSetupMcls && !(EV_CURTP->Stage2()->GetControlFlags() & EVt_DisableParallelSS)) {
        EV_Mcl *mcl = ev_RunTime.GetDigitalMcl();
        if (mcl)
            mcl->Execute();
    }

    BaseSymbol *symbol = node->GetExecuteObj();
    EVO_Test *test = ((symbol != NULL) && (EVT_OBJ_IS_TEST(symbol))) ? (EVO_Test *)symbol : NULL;
    if (test != NULL)
       test->RestoreEntryObjects();

    bool savedMasterControl = UTLDatalogMethod::GetMasterControl();
    UTLDatalogMethod::SetMasterControl(true); // disable all datalog

    for (int ii = 0; ii < NumTestSpaces; ii++)
    {
      if (GetTestSpaceStatus(ii).IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls) == TRUE)
        {
          if (execSetupMcls) {
            EV_Mcl *mcl = ev_RunTime.GetColumnSetupMcl();
            if (mcl)
              mcl->Execute();
          }

          if (LastTestValid())
            (void)ExecLastTest();
          break;
          // we only need to do this once.
        }
    }

    UTLDatalogMethod::SetMasterControl(savedMasterControl);
}

#endif


