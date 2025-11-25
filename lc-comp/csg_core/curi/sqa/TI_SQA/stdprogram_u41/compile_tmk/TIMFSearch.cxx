 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMFSearch.cxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 09/04/08 08:50:55
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMFSearch.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMFSearch.cxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     07/22/01    First releae of TIMFSearch           ***/
/***  dvo   1.2     07/23/01    Linear Search now works              ***/
/***  dvo   1.3     07/23/01    LIN_LIN Search now works             ***/
/***  dvo   1.4     07/29/01    This sort of works, but is not right ***/
/***                            yet. Search.Setup does not set the   ***/
/***                            system voltages, so you have to have ***/
/***                            a MicroFlow or LevelsObject in the   ***/
/***                            call. Also, error return is not right***/
/***  dvo   1.5     04/30/02    Update TIMFSearch for multisite      ***/
/***  dvo   1.6     05/20/02    Remove debug fprintf statements      ***/
/***  dvo   1.7     05/04/06    Linux compile updates                ***/
/***  dvo   1.8     05/30/06    More Linux updates                   ***/
/***  dvo   1.9     09/04/08    Changes for R15.2 compatibility      ***/
/***                                                                 ***/
/***********************************************************************/

/***********************************************************************/
/***                                                                 ***/
/***  TIMFSearch is a TI-specific Test Method that is similar to     ***/
/*** the LTX Method PARmeas. In fact, it was copied from PARMeas and ***/
/*** modified. The modifications allow a LevelsObject and a MicroFlow***/
/*** to be executed immediately before the execution of each point   ***/
/*** of the search. This allows the user to deal with issues such    ***/
/*** as requiring a "timing sync" before each search point, or any   ***/
/*** other special setup requirements that must be repeated for each ***/
/*** point of a search.                                              ***/
/***                                                                 ***/
/***********************************************************************/


//################################################################################
//
//   Copyright (C) LTX 1992-2001. All rights reserved.
//
//   Created:  Jose Avila, 4-23-1992
//   Purpose:  This TestMethod is used to obtain the result of a search
//             measurement, as specified by the user.
//   History:
//         1092  -JFA-  Developed TestMethod with single column Axis_setup.  Updated to new Mid syntax.  Updated to handle Analysis differently.
//                      Updated to Beta.2.2 level.  Fixed functional pin check.  Added Levels input.  Implemented Parameter Check.  Changed Column_result to Test_result and Column_number to Column_test.  Upgraded Debug info.
//                      Added Test_enable argument, and more Parameter checks.  Modified Log to LogTool to perform all columns.
//                      Moved simulate results to after column execution, and gated Parameter check from Execute routine, with the Operator enable switch.  Added TestID support.
//               -DLC-  Added Log_enable condition to memory allocate, deallocate and initialization of log object.
//         1993  -JFA-  Removed Mask pins and used Test_pins to define which pins to mask.  Added first example of characterization data (ASCII).  Changed the way to do Simulate_results and Log to be specified per column.  Created conditional named Log objects.  Eliminated column test function, and simplified code with the addition of several common functions.  Fixed the creation of Serch objects to be unique per Test object.
//                      Added Characterization_enable argument, and started DS support.  Fixed Minor_ID handling problem.
//                      Fixed PatternSeq object parameter check.  Modified all Test Method functions to start with EVt_, and created new macros to simplify Test Method code.  Added MicroFlow support.
//      3- 3-94  -JFA-  Fixed error checking problem with Pattern_index, and wrong error message.
//      4-22-94  -JFA-  Changed Test_enable argument to enumeration.  Added Simulator setting of results.  Migrated from Tmeas Test Method, which now becomes obsolete.
//      5- 2-94  -JFA-  Initialized output argument units.
//      5-31-94  -JFA-  Fixed error checking for compatible units.
//      8- 5-94  -JFA-  Added ON_FAIL_ONLY_EXECUTION Test_enable support.  Fixed problem with return value as AUTO,
//     11- 7-94  -JFA-  Fixed problem with FLOW_ONLY Test_enable and parameter checks.
//      3-30-95  -JFA-  Converted to support Multisite.
//      4- 2-95  -JFA-  Removed the word AUTOS from showing up on Log Tool.
//      6- 8-95  -JFA-  Added Scan range option to Characterization..
//      9-11-95  -JFA-  Added other options to Characterization..
//      4- 8-97  -RST-  Added AutoProfiler.
//      6-20-97  -JFA-  Added checks for empty non-NULL Axis objects.
//
//################################################################################

#include "TIMFSearch.hxx"
#include "TIMFSearch.mid"
#include <evc_Search.hxx>

//######## Globals:
class ev_PARM_Context : public ev_TM_LocalContext {
public:
    EVO_Axis*      measure_axis;
    evc_Search*    meas_parameter;
    Search_method  PAR_method;

    ev_PARM_Context();
    ~ev_PARM_Context();
};
inline ev_PARM_Context::ev_PARM_Context() : ev_TM_LocalContext(),
          measure_axis(NULL), meas_parameter(NULL) { };
inline ev_PARM_Context::~ev_PARM_Context ()                                     { };



//######################################################### ExecuteOnePoint
//#                                                                       #
//#  This function executes one point of the search                       #
//#                                                                       #
//#########################################################################


boolean
evS_ExecLastTest(ev_SiteNumber site) {

    if (ev_rtls_id::IsLastTestRtls ())
        return ev_rtls_id::ExecLastTest ();
    return EVe_BaseEtic::ExecLastTest().GetValue (site);
}

//######################################################### ExecuteOnePoint
//#                                                                       #
//#  This function executes the actual search, returns multisite values   #
//#                                                                       #
//#########################################################################

ev_multi_float TISearch (BaseSymbol *Axis, BaseSymbol *Microflow, BaseSymbol *Levels, 
                         evS_search_types method)
{

    ev_multi_float ret = 0.0;

    ev_SiteIterator  EVs_ActiveIter(&EVs_ACTIVE_SITES);
    ev_SiteInfo      present_sites = EVs_ACTIVE_SITES;
    
    for (ev_SiteNumber EVs_Search_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_Search_site = EVs_ActiveIter.Next()) {
        if (tr_sp->reset_flag != EVs_RUN_MODE)
            return(ret);
        
	set_active_sites(EVs_Search_site, __FILE__, __LINE__, "TIMFSearch");
	evS_search_errors  search_status = EVS_NO_ERRORS;
	if ((Axis != NULL) && (Axis -> GetType () == EV_AXIS)) {
                                        /* Setup search object */
        evc_Search Search ("AnyName", Axis, ev_RunTime.GetTMColumn ());
                                        /* Ask the Search object for the number of points in the Axis */
        int NumPoints = Search.GetNumSteps ();
        int point;
        int bigstep = NumPoints/20;
        int steps, binstep, pass_point, fail_point;
        boolean TransitionFound;
        boolean StartCondition;
        boolean PointCondition;
        boolean EndCondition;
        if (NumPoints > 0) {
            switch (method) {
              case EVS_BINARY_SEARCH:                                   /* Regular binary search */
                                   TransitionFound = FALSE;
                                   Search.Setup (0, search_status);
                                   if (Levels != NULL) {                    /* Test start point */
                                     Levels -> Execute ();
                                   }
                                   if (Microflow != NULL) {   
                                     Microflow -> Execute ();
                                   }
                                   if (search_status == EVS_NO_ERRORS) {
                                      StartCondition = evS_ExecLastTest(EVs_Search_site);
                                   }

                                   point=NumPoints;
                                   Search.Setup (point, search_status);
                                   if (Levels != NULL) {
                                     Levels -> Execute ();
                                   }
                                   if (Microflow != NULL) {   
                                     Microflow -> Execute ();
                                   }
                                   if (search_status == EVS_NO_ERRORS) {
                                      EndCondition = evS_ExecLastTest(EVs_Search_site);
                                      if (EndCondition != StartCondition) {
                                         if (StartCondition) {
                                           pass_point = 0;
                                           fail_point = point;
                                         }
                                         else {
                                           pass_point = point;
                                           fail_point = 0;
                                         }


                                         steps = (int) log((double)NumPoints) / log(2.) + 1;
                                         for (binstep = 1; binstep <= steps; binstep++)  {
                                            point = (pass_point + fail_point)/2;
                                            Search.Setup (point, search_status);
                                            if (Levels != NULL) {
                                              Levels -> Execute ();
                                            }
                                            if (Microflow != NULL) {   
                                              Microflow -> Execute ();
                                            }
                                            if (search_status == EVS_NO_ERRORS) {
                                               if (evS_ExecLastTest(EVs_Search_site)) {
                                                 pass_point = point;
                                               }
                                               else {
                                                 fail_point = point;
                                               }
                                            } /* if search_status */
                                         } /*for*/
                                         Search.Setup (pass_point, search_status);
                                         ret[EVs_Search_site] = ((EVO_Axis *) Axis) -> GetVariance (0) -> GetValue();
                                         TransitionFound = TRUE;
                                      } /* if EndCondition */
                                      else {
                                         TransitionFound = FALSE;
                                      }
                                   } /* if search_status */
                                   else {
                                      TransitionFound = FALSE;
                                   }
                                                              /* Put things back where they started */
                                   Search.RestoreParameters ();
                                   if (TransitionFound == FALSE) {
                                     cerr << "Binary search DID NOT CONVERGE \n";
                                   }
                                   break;
              case EVS_LINEAR_SEARCH:                                   /* Regular linear search */
                                   TransitionFound = FALSE;
                                   Search.Setup (0, search_status);
                                       if (Levels != NULL) { 
                                         Levels -> Execute ();          /* Execute custom levels if needed */
                                       }
                                       if (Microflow != NULL) {   
                                         Microflow -> Execute ();       /* Execute custom microflow if needed */
                                       }
                                   StartCondition = evS_ExecLastTest(EVs_Search_site);
                                   for (point = 1; point < NumPoints; point++) {             /* Setup the tester for the next point*/
                                       Search.Setup (point, search_status);
                                       if (Levels != NULL) { 
                                         Levels -> Execute ();          /* Execute custom levels if needed */
                                       }
                                       if (Microflow != NULL) {   
                                         Microflow -> Execute ();       /* Execute custom microflow if needed */
                                       }
                                       if (search_status == EVS_NO_ERRORS) {
                                           PointCondition = evS_ExecLastTest(EVs_Search_site);
                                           if (PointCondition != StartCondition) {
                                                                       /* if Pass to Fail transition, need to backup one step */
                                               if (StartCondition)
                                                   Search.Setup (point - 1, search_status);
                                               ret[EVs_Search_site] = ((EVO_Axis *) Axis) -> GetVariance (0) -> GetValue();
                                               TransitionFound = TRUE;
                                               break;
                                           }
                                       }
                                   }
                                                              /* Put things back where they started */
                                   Search.RestoreParameters ();
                                   if (TransitionFound == FALSE) {
                                     cerr << "Linear search DID NOT CONVERGE \n";
                                   }
                                   break;
              case EVS_BIN_LIN_SEARCH: break;
              case EVS_LIN_LIN_SEARCH:  /* example of linear search */
                                   TransitionFound = FALSE;
                                   Search.Setup (0, search_status);     /* This is one limit of the search           */
                                   if (Levels != NULL) {
                                     Levels -> Execute ();         /* Execute custom levels if needed */
                                   }
                                   if (Microflow != NULL) {   
                                     Microflow -> Execute ();     /* Execute custom microflow if needed */
                                   }
                                   StartCondition = evS_ExecLastTest(EVs_Search_site);
                                   for (point = 1; point < NumPoints; point += bigstep) {  /* Setup the tester for the next point*/
                                       Search.Setup (point, search_status);
                                       if (Levels != NULL) { 
                                         Levels -> Execute ();         /* Execute custom levels if needed */
                                       }
                                       if (Microflow != NULL) {   
                                         Microflow -> Execute ();     /* Execute custom microflow if needed */
                                       }
                                       if (search_status == EVS_NO_ERRORS) {
                                           PointCondition = evS_ExecLastTest(EVs_Search_site);
                                           if (PointCondition != StartCondition) {      /* Found first transition. Now go back one step */
                                             int smallpoint;
                                             for (smallpoint = point - bigstep; smallpoint < point+bigstep; smallpoint++) {
                                               Search.Setup (smallpoint, search_status);
                                               if (Levels != NULL) { 
                                                 Levels -> Execute ();         /* Execute custom levels if needed */
                                               }
                                               if (Microflow != NULL) {   
                                                 Microflow -> Execute ();     /* Execute custom microflow if needed */
                                               }
                                               if (search_status == EVS_NO_ERRORS) {
                                                   PointCondition = evS_ExecLastTest(EVs_Search_site);
                                                   if (PointCondition != StartCondition) {      /* Found second transition, the answer    */
                                                     if (StartCondition)                        /* Back up to pass point, it tran to fail */
                                                         Search.Setup (smallpoint - 1, search_status);
                                                   ret[EVs_Search_site] = ((EVO_Axis *) Axis) -> GetVariance (0) -> GetValue();
                                                   TransitionFound = TRUE;
                                                   break;
                                                   }
                                               }
                                             }
                                             break;
                                           }
                                       }
                                   }
                                                              /* Put things back where they started */
                                   Search.RestoreParameters ();
                                   if (TransitionFound == FALSE) {
                                     cerr << "Linear-Linear search DID NOT CONVERGE \n";
                                   }

                                   break;
            }
        }
        else {
                 /* Process an error of choice */
        }
        
	}
    }
    set_active_sites(present_sites, __FILE__, __LINE__, "TIMFSearch");
    return ret;
}





//###################################################### EVt_execute_search
//#                                                                       #
//#  This function executes the search and returns the measured value     #
//#                                                                       #
//#########################################################################
ev_multi_float
TIMF_execute_search(evc_Search&    Param_search,
             const Search_method  Search_algorithm,
             const boolean        OK_to_log,
             const int            column,
             BaseSymbol*          AxisObj,
             BaseSymbol*          MicroFlowObj,
             BaseSymbol*          LevelsObj,
             const char*          file,
             const int            line)
{

//############## Local data area:
ev_multi_float  Parameter_result = 0.0;

    if (tr_sp->reset_flag != EVs_RUN_MODE) {
        return Parameter_result;
    }

ev_TM_BaseContext* Globals = EVt_TM_GetContext();

ev_multi_search_errors  search_status = EVS_NO_ERRORS;

//----- Allow LastTest to work properly in searches:
EV_FifoSwitch switch_fifo(__FILE__, __LINE__);

//----- Perform error checking:
    if (Param_search.GetNumDependents() == 0) {
        EVt_column_error("Search affects no parameters defined in Entry objects.", column, file, line);
        return((ev_multi_float)-TR_NO_FLOAT);
    }

//----- Perform actual search, if in the hardware:
    if (EVt_CONNECTED_TO_TESTER || TR_DEBUG(TEST_METHOD, BIT_4, FALSE)) {
        switch(Search_algorithm) {
            case BINARY_SEARCH:
                Parameter_result = TISearch(AxisObj, MicroFlowObj, LevelsObj, EVS_BINARY_SEARCH);
                break;
            case LINEAR_SEARCH:
                Parameter_result = TISearch(AxisObj, MicroFlowObj, LevelsObj, EVS_LINEAR_SEARCH);
                break;
            case BIN_LIN_SEARCH:
                Param_search.Execute(search_status, EVS_BIN_LIN_SEARCH);
                Parameter_result = Param_search.GetValue();
                break;
            case LIN_LIN_SEARCH:
                Parameter_result = TISearch(AxisObj, MicroFlowObj, LevelsObj, EVS_LIN_LIN_SEARCH);
                break;
        }

//----- Process errors, if any, otherwise the data:
ev_SiteIterator  EVs_ActiveIter(&EVs_ACTIVE_SITES);
        for (ev_SiteNumber EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next())
            if (search_status[EVs_site] != EVS_NO_ERRORS) {
                if (OK_to_log) {
                    char EVt_globals_msg[256];
                    (void)sprintf(EVt_globals_msg, 
                                 "Test Method:  %s\nTest column(%d):  %s\n\t\n\tSearch failed. Reason:  %s",
                                 EV_NS(Globals->TMName), column, EV_NS(evc_RunTime::GetTestColTitle(column)), 
                                 EV_NS((char*)Param_search.SearchStatus(search_status[EVs_site])));
                    EVt_warning(EVt_globals_msg, file, line);
                }
                if (search_status[EVs_site] == EVS_NO_TRANSITION_FAIL)
                    Parameter_result[EVs_site] = TR_NO_FLOAT;
                else
                    Parameter_result[EVs_site] = TR_NO_FLOAT / 2;
            }
//----- Restore the parameter to original value:
        Param_search.RestoreParameters();
    }  // if (EVt_CONNECTED_TO_TESTER)
//----- If in Simulator, force return value:
    else
        Parameter_result = EVt_simulated_user_result;

//---- Breakpoint if used:
    EVt_breakpoint(BIT_2, "after search", column);

    return(Parameter_result);
} // End of TIMF_execute_search







//############################################################# TIMFSearch_log
//#                                                                       #
//#  Return the measured results to the Log function.                     #
//#                                                                       #
//#########################################################################
static const float TIMFSearch_log(evc_Pgid&  Pin_test) 
{
ev_PARM_Context*  Globals = (ev_PARM_Context*) EVt_TM_LocalContext();

//----- Change Search pins to Pin_test in Axis object, and run search...
    (*Globals->measure_axis).ChangeFilter(0, (char *)Pin_test.GetName());
ev_multi_float measurement;
//ev_multi_float measurement = TIMF_execute_search(*Globals->meas_parameter, Globals->PAR_method, TRUE, Globals->Column,
//                                        Axis_setup_arg[column], Micro_flow_sequence_arg[column], Levels_setup_arg[column], 
//                                         __FILE__, __LINE__);
//----- Return '...' if search failed:
    if (measurement[EVs_DISPLAYABLE_SITE] >= TR_AUTO_RANGE)
        measurement[EVs_DISPLAYABLE_SITE] = TR_MULTI_FLOAT;
    return(measurement[EVs_DISPLAYABLE_SITE]);
}  // End of TIMFSearch_log

#define column Globals.Column
//################################################################# Execute
//#                                                                       #
//#  This is the actual main TestMethod function, where execution starts  #
//#                                                                       #
//#########################################################################
ev_multi_int32 TIMFSearch::Execute() {
Region_Timer  rt("TIMFSearch::Execute", __FILE__, __LINE__, 0);
TIMFSearch_ARGUMENT_ARRAYS;
ev_PARM_Context Globals;

//############## Run common initialization routines:
    if (!EVt_TM_initialization((evm_BaseTestMethod*) this, number_of_columns,
       Test_enable_arg, Test_pins_arg, Preset_pattern_index_arg, Analysis_pins_arg,
       Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg,
       Characterization_pins_1_arg, Independent_axis_1_arg,
       Characterization_pins_2_arg, Independent_axis_2_arg,
       Characterization_pins_3_arg, Independent_axis_3_arg,
       Characterization_pins_4_arg, Independent_axis_4_arg, TM_FUNCTIONAL, "TIMFSearch", __FILE__, __LINE__, Test_result_arg)
    || !EVt_initialize_log_object((float *)NULL, (float *)NULL, 1, "Measured Timing Parameter", __FILE__, __LINE__, "", "s"))
        EVs_TM_RETURN(PARAM_FAIL);

//----- Clear output arguments and initialize units, if appropriate:
    EVt_initialize_output_args(number_of_columns, Test_result_arg, Parameter_results_arg);
    for (column = 0; column < number_of_columns; column++)
        if (Axis_setup_arg[column] != NULL)
            Parameter_results.SetUnit(column, (((EVO_Axis*)Axis_setup_arg[column])->GetVariance(0)->GetVariantType().PrintUnit()));

//############## Start the actual testing...
{EVt_EXECUTE_COLUMN_LOOP_START;
Region_Timer  rt1("TIMFSearch::Execute -- Column Loop", __FILE__, __LINE__, 0);

//----- Check additional fatal errors, if enabled:
    if (Test_enable_arg[column] != FLOW_ONLY && EVt_PARAM_CHECK_ON) {
        if (EVt_invalid_pattern_index(Micro_flow_sequence_arg[column] == NULL ? TRUE : FALSE, column, __FILE__, __LINE__))
            EVs_TM_RETURN(PARAM_FAIL);
        if (Axis_setup_arg[column] == NULL) {
            EVt_column_error("No Axis object specified for Axis_setup argument.", column, __FILE__, __LINE__);
            EVs_TM_RETURN(PARAM_FAIL);
        }
        if (EVt_invalid_axis_object((EVO_Axis*)Axis_setup_arg[column], column, __FILE__, __LINE__))
            EVs_TM_RETURN(PARAM_FAIL);
    }

//----- Change return result, if in simulator:
    if (!EVt_CONNECTED_TO_TESTER)
        EVt_simulated_user_result = Simulator_measurement_arg[column] == TR_NO_FLOAT ? 0.0 : Simulator_measurement_arg[column];

//############## Perform measurement:
//----- Setup levels, if requested:
    if (Test_enable_arg[column] != FLOW_ONLY && (Levels*)Levels_setup_arg[column] != NULL)
        ev_RunTime.ExecuteColumnSetup(column, Levels_setup_arg[column]);

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
ev_multi_int32  MF_result, TM_result;
    TM_result = (ev_multi_int32)PASS;  // Initialize variable
    if (Test_enable_arg[column] == DEFAULT_EXECUTION
     || Test_enable_arg[column] == ON_FAIL_ONLY_EXECUTION
     || Test_enable_arg[column] == UNCONDITIONAL_EXECUTION
     || Test_enable_arg[column] == FLOW_ONLY)
        TM_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);

    if (Test_enable_arg[column] != FLOW_ONLY) {
//----- Mask pins not under test:
        if (Test_enable_arg[column] != FLOW_ONLY && (column == 0 || Test_pins_arg[column] != Test_pins_arg[column - 1]
         || Test_enable_arg[column - 1] == BYPASS
         || Test_enable_arg[column - 1] == FLOW_ONLY))
            EVt_SET_ACTIVE_PINS(Test_pins_arg[column]);

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
        if (Test_enable_arg[column] == FLOW_AFTER_SETUP) {
            MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
            EVs_UPDATE_TM_RESULT(MF_result);
        }

//----- Run pattern, if selected:
        if (Preset_pattern_index_arg[column] != TR_NO_INT) {
ev_SiteIterator   EVs_Iter(&EVs_ACTIVE_SITES);
boolean           one_site_failed = FALSE;
ev_multi_boolean  result = test_patterns(Preset_pattern_index_arg[column], EV_PATT_NORM, EV_EX_PASS, TR_NO_INT, TR_NO_FLOAT, column * 10000 + 1000, __FILE__, __LINE__);
            for (ev_SiteNumber EVs_site = EVs_Iter.Start(); !EVs_Iter.Done(); EVs_site = EVs_Iter.Next())
                if (!result[EVs_site] && !Override_pattern_fails_arg[column]) {
                    TM_result[EVs_site] = DUT_SETUP_FAIL;
                    one_site_failed = TRUE;
                }
            if (one_site_failed && EVt_last_column_test(FALSE, TRUE, TRUE, &TM_result, column))
                break;
        }

//----- Guarantee that pattern is not in continuous mode:
        if (EVt_pattern_in_continuous_mode()) {
            EVt_column_error("Cannot search with pattern in continuous mode.", column, __FILE__, __LINE__);
            EVs_END_TEST(FALSE, TRUE, TRUE);
        }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
        if (Test_enable_arg[column] == FLOW_AFTER_PRESET) {
            MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
            EVs_UPDATE_TM_RESULT(MF_result);
        }

//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
//----- Define and create the Search object:
        sprintf(EVt_msg, "TIMFSearch_%s_", EV_NS(EVt_MAJOR_ID));
evc_Search Param_search(EVt_msg, Axis_setup_arg[column], column);

//----- Perform actual search:
        Parameter_results_arg[column] = TIMF_execute_search(Param_search,  (Search_method)Search_Algorithm_arg[column], FALSE, column,
                                        Axis_setup_arg[column], Micro_flow_sequence_arg[column], Levels_setup_arg[column], 
                                         __FILE__, __LINE__);

//############## Log results, if selected...
        if (EVt_log_this_column(column, __FILE__, __LINE__)) {
//----- Save the X-axis object group name:
	    ((EVO_Axis*)Axis_setup_arg[column])->SaveFilter(0);
	  
            Globals.measure_axis = (EVO_Axis*)Axis_setup_arg[column];
            Globals.PAR_method = (Search_method)Search_Algorithm_arg[column];
            Globals.meas_parameter = &Param_search;
//            if (!EVt_log_data(column, TIMFSearch_log,
//                              Axis_setup_arg[column], Micro_flow_sequence_arg[column], Levels_setup_arg[column], 
//                              __FILE__, __LINE__))
//                EVs_END_TEST(FALSE, TRUE, TRUE);
//----- Restore the X-axis object group name:
            ((EVO_Axis*)Axis_setup_arg[column])->RestoreFilter(0);
        } // End of if (EVt_log_this_column...

//----- Setup the applicable pass/fail information:
ev_SiteIterator EVs_ActiveIter(&EVs_ACTIVE_SITES);
        for (ev_SiteNumber site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); site = EVs_ActiveIter.Next()) {
            if (TM_result[site] == PASS) {
                if (Parameter_results_arg[column][site] == -TR_NO_FLOAT) // Search applied to no resources
                    TM_result[site] = PARAM_FAIL;
                else if (Parameter_results_arg[column][site] == TR_NO_FLOAT ||
                     Parameter_results_arg[column][site] == TR_NO_FLOAT / 2) // Search failed
                TM_result[site] = SEARCH_FAIL;
            }
//----- Return '...' if search failed:
            if (Parameter_results_arg[column][site] >= TR_AUTO_RANGE)
                Parameter_results_arg[column][site] = TR_MULTI_FLOAT;
        } // End of for (site...
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
        if (Test_enable_arg[column] == FLOW_AFTER_MEASUREMENT) {
            MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
            EVs_UPDATE_TM_RESULT(MF_result);
        }

//############## Perform characterization, if selected...
        if ((Characterization_enable_arg[column] || Characterization_enable_1_arg[column]
        || Characterization_enable_2_arg[column] || Characterization_enable_3_arg[column]
        || Characterization_enable_4_arg[column]) && !EVt_characterization(
           Characterization_enable_arg[column], Acquisition_method_arg[column], Micro_flow_control_arg[column], (EVO_Axis*)Axis_setup_arg[column],
           Characterization_enable_1_arg[column], Acquisition_method_1_arg[column], Micro_flow_control_1_arg[column], (EVO_Axis*)Axis_setup_arg[column],
           Characterization_enable_2_arg[column], Acquisition_method_2_arg[column], Micro_flow_control_2_arg[column], (EVO_Axis*)Axis_setup_arg[column],
           Characterization_enable_3_arg[column], Acquisition_method_3_arg[column], Micro_flow_control_3_arg[column], (EVO_Axis*)Axis_setup_arg[column],
           Characterization_enable_4_arg[column], Acquisition_method_4_arg[column], Micro_flow_control_4_arg[column], (EVO_Axis*)Axis_setup_arg[column],
           EVt_CHAR_PINS_PER_USER, EVt_CHAR_PINS_PER_USER_n(Characterize_by_pin_1_arg[column]),
           EVt_CHAR_PINS_PER_USER_n(Characterize_by_pin_2_arg[column]),
           EVt_CHAR_PINS_PER_USER_n(Characterize_by_pin_3_arg[column]),
           EVt_CHAR_PINS_PER_USER_n(Characterize_by_pin_4_arg[column]), column, NULL, "", "", __FILE__, __LINE__))
            EVs_END_TEST(TRUE, FALSE, FALSE);

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Run MicroFlow, if selected:
        if (Test_enable_arg[column] ==  FLOW_AT_END) {
            MF_result = EVs_execute_micro_flow(Micro_flow_sequence_arg[column], column, "tm_rslt:", __FILE__, __LINE__);
            EVs_UPDATE_TM_RESULT(MF_result);
        }
    } // End of if (Test_enable_arg...
EVt_EXECUTE_COLUMN_LOOP_END(FALSE, TRUE, TRUE);}
    return(EVs_global_result);
} // End of TIMFSearch::Execute

//############################################################## ParamCheck
//#                                                                       #
//#  Parameter check function, to check integrity of user inputs.         #
//#                                                                       #
//#########################################################################
boolean TIMFSearch::ParamCheck() {
TIMFSearch_ARGUMENT_ARRAYS;
ev_PARM_Context Globals;

//----- Run initialization routine:
    EVt_ParamCheck_init(number_of_columns, Test_enable_arg, Test_result_arg,
        Test_pins_arg, Preset_pattern_index_arg, Analysis_pins_arg, Log_enable_arg,
        Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg,
        Characterization_pins_1_arg, Independent_axis_1_arg,
        Characterization_pins_2_arg, Independent_axis_2_arg,
        Characterization_pins_3_arg, Independent_axis_3_arg,
        Characterization_pins_4_arg, Independent_axis_4_arg,
        TM_FUNCTIONAL, "TIMFSearch");

EVt_PARAMCHECK_COLUMN_LOOP_START;
    if (EVt_NUMBER_OF_PATTERN_STOPS != 0)
        break;  // No need to continue, found PatternSeq object.
    else if (Micro_flow_sequence_arg[column] == NULL) {
        EVt_error("Test Method:  TIMFSearch\n\t\n\tPattern Sequence entry object is not specified.\n\tIt is required to execute a Pattern_index.", __FILE__, __LINE__);
        return(FALSE);
    }
} // End of EVt_PARAMCHECK_COLUMN_LOOP_START

EVt_PARAMCHECK_COLUMN_LOOP_START
//----- Check for correct pin types:
    if (EVt_incorrect_pin_type(Test_pins_arg[column], EVt_DUT_PINS, "Test_pins", column, __FILE__, __LINE__)
//----- Check pattern_index:
    || EVt_invalid_pattern_index(FALSE, column, __FILE__, __LINE__)
//----- Verify Axis_input is of type Axis.
    || EVt_invalid_axis_object((EVO_Axis*)Axis_setup_arg[column], column, __FILE__, __LINE__)
//----- Verify Levels_input is of type Levels.
    || EVt_invalid_levels_object((Levels*)Levels_setup_arg[column], column, __FILE__, __LINE__)
//----- Check Device Analysis arguments:
    || EVt_invalid_analysis_arguments(EVt_DUT_PINS, column, __FILE__, __LINE__, FAIL)
//----- Check Characterization arguments:
    || EVt_invalid_char_arguments(Characterization_enable_arg[column], Characterization_enable_1_arg[column], Characterization_enable_2_arg[column], Characterization_enable_3_arg[column], Characterization_enable_4_arg[column], (EVt_DUT_OR_POWER), column, __FILE__, __LINE__, FALSE))
        return(FALSE);

//----- Check Method_of_test value:
    if (Search_Algorithm_arg[column] < BINARY_SEARCH || Search_Algorithm_arg[column] > LIN_LIN_SEARCH) {
        EVt_column_error("Search_Algorithm value is not allowed.\n\tDouble click Mouse button 1 on question\n\tfor a list of valid selections.", column, __FILE__, __LINE__);
        Test_result_arg[column] = PARAM_FAIL;
        return(FALSE);
    }

//----- Check argument compatibility:
    if (Simulator_measurement_arg[column] != TR_NO_FLOAT && Axis_setup_arg[column] != NULL
     && strcmp(((EVO_Axis*)Axis_setup_arg[column])->GetVarianceUnit(0), Simulator_measurement_unit[column]) != 0) {
        sprintf(EVt_msg, "Axis_setup parameter unit (%s) and\n\tSimulator_measurement unit (%s) are incompatible,", EV_NS(((EVO_Axis*)Axis_setup_arg[column])->GetVarianceUnit(0)), EV_NS(Simulator_measurement_unit[column]));
        EVt_column_error(EVt_msg, column, __FILE__, __LINE__);
        Test_result_arg[column] = PARAM_FAIL;
        return(FALSE);
    }
EVt_PARAMCHECK_COLUMN_LOOP_END;
    return(TRUE);
} // End of TIMFSearch::ParamCheck

//############################################################### MakeReady
//#                                                                       #
//#  This function is executed at load time.                              #
//#                                                                       #
//#########################################################################
void TIMFSearch::MakeReady(EVt_MethodStages stage) {
TIMFSearch_ARGUMENT_ARRAYS;

    if (stage == evm_BaseTestMethod::EVt_PRE_SETUP) {
        EVt_initialize_output_args(number_of_columns, Test_result_arg, Parameter_results_arg);
        if (!TIMFSearch::ParamCheck())
            return;  // Avoids error with empty Axis object
        for (int col = 0; col < number_of_columns; col++)
            if (Axis_setup_arg[col] != NULL)
                Parameter_results.SetUnit(col, (((EVO_Axis*)Axis_setup_arg[col])->GetVariance(0)->GetVariantType().PrintUnit()));
    }
    else if (stage == evm_BaseTestMethod::EVt_POST_ON_LOAD) {
ev_PARM_Context Globals;
        for (column = 0; column < number_of_columns; column++) {
            if (Test_enable_arg[column] == BYPASS || Test_enable_arg[column] == FLOW_ONLY)
                continue;
            evc_RunTime::VerifyPinGroup(Test_pins_arg[column]);
            if (Levels_setup_arg[column] != NULL)
                ev_RunTime.ExecuteColumnSetup(column, Levels_setup_arg[column]);
        }
    }
} // End of TIMFSearch::MakeReady

//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
const char* TIMFSearch::CompileDate() {

   return(__DATE__ " " __TIME__);
} // End of TIMFSearch::CompileDate
