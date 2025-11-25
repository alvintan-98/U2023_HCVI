// Copyright (C) LTX Corp 1993-2002.  All rights reserved.
// Module: EVO_Search_TRIL.cxx
// Created: Don Organ  August 27, 1993 - Split out from EVO_Search.cxx, as part of the StagedBuild project.
// History:
//   04-07-1997 -RST-  Added AutoProfiler.
//   12-21-2001 -JFA-  Added more search methods.
//   02-12-1002 -son-  Alignment project: Modified CadenceExecute__vtl() using stack classes

#include <EVO_Search.hxx>
#include <math.h>

#ifdef PHASE_EXEC_LIB
#include <RunTimeData.hxx>
#include <TimeStamp.hxx>
#include <etic/EVe_Sites.hxx>
#include <Profiler/Region_Timer.hxx>
#include <contextStack.hxx>
#include <EV_RuntimeParamCheck.hxx>
#include <UTL_TestInterfaceSupport.h>
#include <UTL_UTest.h>


extern int ev_i_am_utlrt;

static boolean
evS_ExecLastTest(ev_SiteNumber site) {
         // load parameters
         UUT_Block *block = ev_RunTime.GetActiveTestBlock();
         if (block)
              block->LoadParamsIntoExecObj();

         return UTL_CallbackFunctionStack::CallCallbackTF(site);
}

// *************************************************************************
void EVO_Search::
ProcessPostCommands(ev_SiteNumber site)
{
    TR_DEBUG2(SEARCH_SUPPORT, BIT_4, FALSE, "Enter EVO_Search::ProcessPostCommands() - " "stage = %d - index = %d", stage_number, (int)present_step[site]);
    switch (post_commands[stage_number]) {
        case EVS_LAST_PASS:
            if (present_step[site] != last_state[TRUE][site]) {
                present_step[site] = last_state[TRUE][site];
                ActiveAxis->Execute((int)present_step[site]); // modify parameters
                Mcl.Execute(); // load to HW
            }
            break;
        case EVS_LAST_MIN_STATE:
            present_step[site] = last_state[min_state][site];
            if (present_step[site] > 3.0) // backup by 3 (or to zero)
                 present_step[site] -= 3.0;
            else present_step[site] = 0.0;
            break;
        case EVS_LAST_FAIL:
            if (present_step[site] != last_state[FALSE][site]) {
                present_step[site] = last_state[FALSE][site];
                ActiveAxis->Execute((int)present_step[site]);  // modify parameters
                Mcl.Execute(); // load to HW
            }
        case EVS_LAST_MAX_STATE:
            present_step[site] = last_state[TRUE - min_state][site];
            break;
        case EVS_NO_ACTION:
        default:
            break;
    }
    TR_DEBUG2(SEARCH_SUPPORT, BIT_4, FALSE, "Exit  EVO_Search::ProcessPostCommands() - " "index = %d - value[0] = %s", (int)present_step[site], feng (GetValue().GetValue(site), 8));
}

// *************************************************************************
void EVO_Search::
SetParamCheck(boolean param_check_fail)
{
    state = SearchState_E(state & ~EVS_NEEDS_PCHECK);
    if (param_check_fail == TRUE)
         state = SearchState_E(state | EVS_FAILED_PCHECK);
    else state = SearchState_E(state & ~EVS_FAILED_PCHECK);
}

// *****************************************************************************
// Standard Binary Search
evS_search_errors EVO_Search::
ExecBinarySearch(int stage_index, ev_SiteNumber site, boolean& param_check_fail)
{
    Region_Timer rt("EVO_Search::ExecBinarySearch", __FILE__, __LINE__, this);
    TR_DEBUG3(SEARCH_SUPPORT, BIT_9, FALSE, "Entering EVO_Search::ExecBinarySearch(stage_index = %d) - " "this = %X %s", stage_index, this, to_cmd_line());
    TIMESTAMP_SECTION("EVO_Search::ExecBinarySearch()");
    EVO_SearchExecFunction func = evS_ExecLastTest;
    if (ExecFunction != NULL)
        func = ExecFunction;  // do min state
    boolean do_param_check = boolean((state & (EVS_NEEDS_PCHECK | EVS_FAILED_PCHECK)) != 0);
    ActiveAxis->Execute((int)present_step[site]); // modify parameters
    TIMESTAMP("EVO_Search::ExecBinarySearch(): ActiveAxis->Execute()");
    Mcl.Execute(FALSE, do_param_check);  // load to HW
    param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
    TIMESTAMP("EVO_Search::ExecBinarySearch(): Mcl.Execute()");

	if (func == evS_ExecLastTest){	// check for last etic validity
            if( ev_i_am_utlrt ) {
                if( !UTL_CallbackFunctionStack::ValidCallback() )
                    return EVS_NO_LAST_TEST;
            }
	}
	min_state[site] = func(site);

    if (state & EVS_POST_AXIS) {
	ev_RunTime.SetVariancePointResult(min_state[site]);
	ActiveAxis->EvaluatePostProcessExpr();
    }
    TIMESTAMP("EVO_Search::ExecBinarySearch(): Call of func argument");
    last_state[min_state[site]][site] = present_step[site];
    TR_DEBUG3(SEARCH_SUPPORT, BIT_8, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ActiveAxis->GetVariance(0)->GetValue(site), BooleanName(min_state[site]));
    if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
        char buff[1024];
        sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(ActiveAxis->GetVariance(0)->GetFunction(ev_ShowValue)), EV_NS(BooleanName (min_state[site])));
        EV_BreakPoint(buff);
    }
    present_step[site] += step_deltas[stage_index];
    ActiveAxis->Execute((int)present_step[site]);    // modify parameters
    TIMESTAMP("EVO_Search::ExecBinarySearch(): ActiveAxis->Execute()");
    Mcl.Execute(FALSE, do_param_check);  // load to HW
    param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
    TIMESTAMP("EVO_Search::ExecBinarySearch(): Mcl.Execute()");
    boolean xstate;
    xstate = func(site);
    if (state & EVS_POST_AXIS) {
	ev_RunTime.SetVariancePointResult(xstate);
	ActiveAxis->EvaluatePostProcessExpr();
    }
    TIMESTAMP("EVO_Search::ExecBinarySearch(): Call of func argument");
    last_state[xstate][site] = (int)present_step[site];
    ResultValue[site] = ActiveAxis->GetVariance(0)->GetValue(site);
    if (xstate)
         LastPassValue[site] = ResultValue[site];
    else LastFailValue[site] = ResultValue[site];
    TR_DEBUG3(SEARCH_SUPPORT, BIT_8, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ResultValue[site], BooleanName(xstate));
    if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
        char buff[1024];
        sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(feng (ResultValue[site], 0)), EV_NS(BooleanName(xstate)));
        EV_BreakPoint(buff);
    }
    if (xstate == min_state[site]) {
        if (xstate)
             return EVS_NO_TRANSITION_FAIL;
        else return EVS_NO_TRANSITION_PASS;
    }
    if (min_state[site])
        step_deltas[stage_index] *= -1;
    while (fabs(step_deltas[stage_index]) > end_info[stage_index]) {
        step_deltas[stage_index] /= 2;
        if (xstate)
             present_step[site] -= step_deltas[stage_index];
        else present_step[site] += step_deltas[stage_index];
        ActiveAxis->Execute((int)present_step[site]); // modify parameters
        TIMESTAMP("EVO_Search::ExecBinarySearch(): In loop: ActiveAxis->Execute()");
        Mcl.Execute(FALSE, do_param_check);  // load to HW
        param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
        TIMESTAMP("EVO_Search::ExecBinarySearch(): In loop: Mcl.Execute()");
        xstate = func(site);
        if (state & EVS_POST_AXIS) {
	    ev_RunTime.SetVariancePointResult(xstate);
	    ActiveAxis->EvaluatePostProcessExpr();
    	}
        TIMESTAMP("EVO_Search::ExecBinarySearch(): In loop: call of func argument");
        last_state[xstate][site] = present_step[site];
        ResultValue[site] = ActiveAxis->GetVariance(0)->GetValue(site);
        if (xstate)
             LastPassValue[site] = ResultValue[site];
        else LastFailValue[site] = ResultValue[site];
        TR_DEBUG3(SEARCH_SUPPORT, BIT_9, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ResultValue[site], BooleanName (xstate));
        if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
            char buff[1024];
            sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(feng(ResultValue[site], 0)), EV_NS(BooleanName(xstate)));
            EV_BreakPoint(buff);
        }
    }
    ProcessPostCommands(site);   // do post search processing
    TR_DEBUG0(SEARCH_SUPPORT, BIT_9, FALSE, "Exiting  EVO_Search::ExecBinarySearch(): " "ret_val EVS_NO_ERRORS");
    return EVS_NO_ERRORS;
}

// *************************************************************************
// Standard Linear Search
evS_search_errors EVO_Search::
ExecLinearSearch(int stage_index, ev_SiteNumber site, boolean& param_check_fail)
{

    TR_DEBUG3(SEARCH_SUPPORT, BIT_9, FALSE, "Entering EVO_Search::ExecLinearSearch(stage_index = %d) - " "this = %X %s", stage_index, this, to_cmd_line());
    EVO_SearchExecFunction func = evS_ExecLastTest;
    if (ExecFunction != NULL)
        func = ExecFunction; 
    boolean do_param_check = boolean((state & (EVS_NEEDS_PCHECK | EVS_FAILED_PCHECK)) != 0);
    ActiveAxis->Execute((int)present_step[site]); // modify parameters
    Mcl.Execute(FALSE, do_param_check);           // load to HW
    param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));

	if (func == evS_ExecLastTest){	// check for last etic validity
            if( ev_i_am_utlrt ) {
                if( !UTL_CallbackFunctionStack::ValidCallback() )
                    return EVS_NO_LAST_TEST;
            }
	}
	min_state[site] = func(site);

    if (state & EVS_POST_AXIS) {
	ev_RunTime.SetVariancePointResult(min_state[site]);
	ActiveAxis->EvaluatePostProcessExpr();
    }
    last_state[min_state[site]][site] = present_step[site];
    TR_DEBUG3(SEARCH_SUPPORT, BIT_8, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ActiveAxis->GetVariance(0)->GetValue(site), BooleanName(min_state[site]));
    if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
        char buff[1024];
        sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(ActiveAxis->GetVariance(0)->GetFunction(ev_ShowValue)), EV_NS(BooleanName(min_state[site])));
        EV_BreakPoint(buff);
    }
    boolean xstate = min_state[site];
    while (xstate == min_state[site]) {
        present_step[site] += step_deltas[stage_index];
        ActiveAxis->Execute((int)present_step[site]);   // modify parameters
        Mcl.Execute(FALSE, do_param_check);    // load to HW
        param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
        xstate = func(site);
        if (state & EVS_POST_AXIS) {
	    ev_RunTime.SetVariancePointResult(xstate);
	    ActiveAxis->EvaluatePostProcessExpr();
    	}
        last_state[xstate][site] = present_step[site];
        ResultValue[site] = ActiveAxis->GetVariance(0)->GetValue(site);
        if (xstate)
             LastPassValue[site] = ResultValue[site];
        else LastFailValue[site] = ResultValue[site];
        TR_DEBUG3(SEARCH_SUPPORT, BIT_9, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ResultValue[site], BooleanName (xstate));
        if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
            char buff[1024];
            sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(feng (ResultValue[site], 0)), EV_NS(BooleanName (xstate)));
            EV_BreakPoint(buff);
        }
        if (present_step[site] >= end_info[stage_index]) {
            if (min_state[site])
                 return EVS_NO_TRANSITION_FAIL;
            else return EVS_NO_TRANSITION_PASS;
        }
    }
    ProcessPostCommands(site);  // do post search processing
    TR_DEBUG0(SEARCH_SUPPORT, BIT_9, FALSE, "Exiting  EVO_Search::ExecLinearSearch(): " "ret_val EVS_NO_ERRORS");
    return EVS_NO_ERRORS;
}

// *************************************************************************
// Special Linear Search with no testing of end points
evS_search_errors EVO_Search::
ExecLinNoEndsSearch(int stage_index, ev_SiteNumber site, boolean& param_check_fail)
{

    TR_DEBUG3(SEARCH_SUPPORT, BIT_9, FALSE, "Entering EVO_Search::ExecLinNoEndsSearch(stage_index = %d) - " "this = %X %s", stage_index, this, to_cmd_line());
    EVO_SearchExecFunction func = evS_ExecLastTest;
    if (ExecFunction != NULL)
        func = ExecFunction; 
    boolean do_param_check = boolean((state & (EVS_NEEDS_PCHECK | EVS_FAILED_PCHECK)) != 0);
    ActiveAxis->Execute((int)present_step[site]); // modify parameters
    Mcl.Execute(FALSE, do_param_check);           // load to HW
    param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
    if (func == evS_ExecLastTest){	// check for last etic validity
        if( ev_i_am_utlrt ) {
            if( !UTL_CallbackFunctionStack::ValidCallback() )
                return EVS_NO_LAST_TEST;
        }
    }
    min_state[site] = func(site);
    if (state & EVS_POST_AXIS) {
	ev_RunTime.SetVariancePointResult(min_state[site]);
	ActiveAxis->EvaluatePostProcessExpr();
    }
    last_state[min_state[site]][site] = present_step[site];
    TR_DEBUG3(SEARCH_SUPPORT, BIT_8, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ActiveAxis->GetVariance(0)->GetValue(site), BooleanName(min_state[site]));
    if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
        char buff[1024];
        sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(ActiveAxis->GetVariance(0)->GetFunction(ev_ShowValue)), EV_NS(BooleanName(min_state[site])));
        EV_BreakPoint(buff);
    }
    boolean xstate = min_state[site];
    while (xstate == min_state[site]) {
        present_step[site] += step_deltas[stage_index];
        ActiveAxis->Execute((int)present_step[site]);   // modify parameters
        Mcl.Execute(FALSE, do_param_check);    // load to HW
        param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
        xstate = func(site);
        if (state & EVS_POST_AXIS) {
	    ev_RunTime.SetVariancePointResult(xstate);
	    ActiveAxis->EvaluatePostProcessExpr();
    	}
        last_state[xstate][site] = present_step[site];
        ResultValue[site] = ActiveAxis->GetVariance(0)->GetValue(site);
        if (xstate)
             LastPassValue[site] = ResultValue[site];
        else LastFailValue[site] = ResultValue[site];
        TR_DEBUG3(SEARCH_SUPPORT, BIT_9, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ResultValue[site], BooleanName (xstate));
        if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
            char buff[1024];
            sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(feng (ResultValue[site], 0)), EV_NS(BooleanName (xstate)));
            EV_BreakPoint(buff);
        }
        if (present_step[site] >= end_info[stage_index]) {
            if (min_state[site])
                 return EVS_NO_TRANSITION_FAIL;
            else return EVS_NO_TRANSITION_PASS;
        }
    }
    if (methods[stage_index] == EVS_LIN_PASS_TO_FAIL_SEARCH && xstate) { // Transitioned from fail to pass
        boolean pstate = xstate;
        while (xstate == pstate) {
                present_step[site] += step_deltas[stage_index];
            ActiveAxis->Execute((int)present_step[site]);   // modify parameters
            Mcl.Execute(FALSE, do_param_check);    // load to HW
            param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
            xstate = func(site);
            if (state & EVS_POST_AXIS) {
	    	ev_RunTime.SetVariancePointResult(xstate);
	    	ActiveAxis->EvaluatePostProcessExpr();
    	    }
            last_state[xstate][site] = present_step[site];
            ResultValue[site] = ActiveAxis->GetVariance(0)->GetValue(site);
            if (xstate)
                 LastPassValue[site] = ResultValue[site];
            else LastFailValue[site] = ResultValue[site];
            TR_DEBUG3(SEARCH_SUPPORT, BIT_9, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ResultValue[site], BooleanName (xstate));
            if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
                char buff[1024];
                sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(feng (ResultValue[site], 0)), EV_NS(BooleanName (xstate)));
                EV_BreakPoint(buff);
            }
            if (present_step[site] >= end_info[stage_index])
                return EVS_NO_PASS_TO_FAIL_TRANSITION;
        }
    }
    if (methods[stage_index] == EVS_LIN_FAIL_TO_PASS_SEARCH && !xstate) { // Transitioned from pass to fail
        boolean pstate = xstate;
        while (xstate == pstate) {
                present_step[site] += step_deltas[stage_index];
            ActiveAxis->Execute((int)present_step[site]);   // modify parameters
            Mcl.Execute(FALSE, do_param_check);    // load to HW
            param_check_fail = boolean(do_param_check && (param_check_fail || EV_RuntimeParamCheck::GetCheckFail()));
            xstate = func(site);
            if (state & EVS_POST_AXIS) {
	    	ev_RunTime.SetVariancePointResult(xstate);
	    	ActiveAxis->EvaluatePostProcessExpr();
    	    }
            last_state[xstate][site] = present_step[site];
            ResultValue[site] = ActiveAxis->GetVariance(0)->GetValue(site);
            if (xstate)
                 LastPassValue[site] = ResultValue[site];
            else LastFailValue[site] = ResultValue[site];
            TR_DEBUG3(SEARCH_SUPPORT, BIT_9, 0, "step = %d (%e) - ev_test_4gl_pattern() = %s", (int)present_step[site], ResultValue[site], BooleanName (xstate));
            if (TR_DEBUG_PROD(SEARCH_SUPPORT, BIT_24, 0)) {
                char buff[1024];
                sprintf(buff, "Step %d (%s) - test result = %s", (int)present_step[site], EV_NS(feng (ResultValue[site], 0)), EV_NS(BooleanName (xstate)));
                EV_BreakPoint(buff);
            }
            if (present_step[site] >= end_info[stage_index])
                return EVS_NO_FAIL_TO_PASS_TRANSITION;
        }
    }
    ProcessPostCommands(site);  // do post search processing
    TR_DEBUG0(SEARCH_SUPPORT, BIT_9, FALSE, "Exiting  EVO_Search::ExecLinNoEndsSearch(): " "ret_val EVS_NO_ERRORS");
    return EVS_NO_ERRORS;
}

// *****************************************************************************
// This method does a search using the last pattern execution loaded to hardware
boolean EVO_Search::
Execute(ev_SiteNumber site, evS_search_errors& status, evS_search_types)
{

    Region_Timer rt("EVO_Search::Execute", __FILE__, __LINE__, this);
    TR_DEBUG2(SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::Execute() - this = %X %s", this, to_cmd_line());
    TIMESTAMP_SECTION("EVO_Search::Execute()");
    if (status == EVS_NO_ERRORS) {
        boolean param_check_fail = FALSE;
        for (int ii = 0; ii < max_stages; ii++) {
            stage_number = ii;
            if (methods[ii] == EVS_BINARY_SEARCH) {
                status = ExecBinarySearch(ii, site, param_check_fail);
                TIMESTAMP ("EVO_Search::Execute(): ExecBinarySearch()");
            }
            else if (methods[ii] == EVS_LINEAR_SEARCH) {
                status = ExecLinearSearch(ii, site, param_check_fail);
                TIMESTAMP("EVO_Search::Execute(): ExecLinearSearch()");
            }
            else {
                status = ExecLinNoEndsSearch(ii, site, param_check_fail);
                TIMESTAMP ("EVO_Search::Execute(): ExecBinarySearch()");
            }
        }
        SetParamCheck(param_check_fail);
    }
    TR_DEBUG0(SEARCH_SUPPORT, BIT_0, FALSE, "Exiting  EVO_Search::Execute()");
    return(status == EVS_NO_ERRORS);
}

// Purpose: execute the EVO_Search object.
boolean EVO_Search::
Execute__vtl()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    Region_Timer rt("EVO_Search::Execute__vtl", __FILE__, __LINE__, this);
    TIMESTAMP_SECTION("EVO_Search::Execute__vtl()");
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    TR_DEBUG2(SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::Execute__vtl() - this = %X %s", this, to_cmd_line());
    boolean ret_val = ev_False;
    ev_SiteInfo ActiveSites = EV_CURTP->GetActiveSites();
    ev_SiteIterator Iter (&ActiveSites);
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        TR_DEBUG2(SEARCH_SUPPORT, BIT_0, FALSE, "EVO_Search::Execute__vtl(): " "error_status = %d, search_type = %d", error_status, search_type);
        set_active_sites(site);
        ret_val = Execute(site, error_status, search_type);
        TIMESTAMP("EVO_Search::Execute__vtl(): Execute()");
    }
    set_active_sites(ActiveSites);
    if (restore)
        RestoreParameters();
    TIMESTAMP("EVO_Search::Execute__vtl(): RestoreParameters()");
    TR_DEBUG1(SEARCH_SUPPORT, BIT_0, FALSE, "Exiting  EVO_Search::Execute__vtl(): ret_val = %d", ret_val);
    return ret_val;
}


// *************************************************************************
void EVO_Search::
RestoreParameters( bool axis_only )
{

    TR_DEBUG2(SEARCH_SUPPORT, BIT_0, FALSE, "Entering EVO_Search::RestoreParameters() - this = %X %s", this, to_cmd_line ());
    ActiveAxis = Axis.dref();
    if (ActiveAxis != NULL) {
        ActiveAxis->Cleanup();
        ActiveAxis->RestoreState();
        if( axis_only == false )
           Mcl.Execute();   // load to HW
    }
    TR_DEBUG0(SEARCH_SUPPORT, BIT_0, FALSE, "Exiting  EVO_Search::RestoreParameters()");
}
#endif
