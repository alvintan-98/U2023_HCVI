/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMemoryBIST.cxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 05/30/06 17:03:47
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMemoryBIST.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMemoryBIST.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/06/04    First release of TIMemoryBIST        ***/
/***  hho   1.2     10/06/04    Update ParamCheck section            ***/
/***  hho   1.3     10/13/04    Remove the limitation of # failwords ***/
/***                            to collect in ParamCheck.            ***/
/***  hho   1.4     10/21/04    Remove the paramcheck for            ***/
/***                            Mbist_failwords_to_collect &         ***/
/***                            Mbist_cycle_timeout                  ***/
/***  hho   1.5     11/04/04    Updated to be compatible w/          ***/
/***                            R12.0.4.2 OS:  Remove the etic abort ***/
/***                            at 4095 pattern executions.          ***/
/***                            Return an enum of status values.     ***/
/***                            Use Mbist_datalog_enable switch to   ***/
/***                            printout extended dataloging instead ***/
/***                            of using the Optool's Extended data. ***/
/***  hho   1.6     01/06/05    Add BitMap Creation Microflow name   ***/
/***                            to the datalog printout.             ***/ 
/***  hho   1.7     02/22/05    Use GetName function to get BitMap   ***/
/***                            Creation Microflow's name.           ***/  
/***  hho   1.8     03/01/05    Add \n to the end of the BitMap      ***/
/***                            Creation Microflow's name print line.***/  
/***  dvo   1.9     05/30/06    Update for Linux                     ***/
/***********************************************************************/

// ****************************************************************************
// * This program is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R12.0.4 OS and later
// * Module : TIMemoryBIST.cxx
// * Purpose: This Test Method consists of running MemBIST and returning
// *          the result in an array data structure. The bitmap creation microflow
// *          is called every execution and moves the array data to bitmaps.
// * 
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 
// *   
// * Revision History:
// * HongHo     10/06/04       First release of TIMemoryBIST 
// *                           Update ParamCheck section
// * HongHo     10/13/04       Remove the limitation of # failwords to collect
// *                           in ParamCheck.
// * HongHo     10/21/04       Remove the paramcheck for Mbist_failwords_to_collect &
// *                           Mbist_cycle_timeout.
// * HongHo     11/04/04       Updated to be compatible w/ R12.0.4.2 OS which fixes SPR 93659:
// *                           Remove the etic abort at 4095 pattern executions.
// *                           Return an enum of status values. 
// *                           Use Mbist_datalog_enable switch to printout 
// *                           extended dataloging instead of using the Optool's Extended data.
// * HongHo     01/06/05       Add BitMap Creation Microflow name to the datalog printout.  
// * HongHo     02/22/05       Use GetName function to get BitMap Creation Microflow's name.  
// * HongHo     03/01/05       Add \n to the end of the BitMap Creation MicroFlow's print line.
//******************************************************************************


#include "TIMemoryBIST.hxx"
#include "TIMemoryBIST.mid"
#include <MemBistSupport.hxx>
#include <evc_RunTime.hxx>
#include <evc_Objects.hxx>
#include <TIPattern.hxx>

#define MBISTDATA_BMARG 0 
#define MBISTDATA_MDSCARG 3 
#define MBISTDATA_ACCFLARG 8 

//############################################ Stand alone global functions
//#  This section contains Stand alone global to Ev_exec functions and    #
//#  Variables to be used by the Test Method Services.                    #
//#########################################################################

char TIMBerrstr[1024];

static const char *TIMBexecpatwarn = 
      "\nWARNING - The pattern specified in Mbist_execute_pattern has some very \n"
      "specific requirements. It is meant to be automatically generated by Jazz, \n"
      "Comtest, or other test program generator which understands these requirements.\n"
      "\nModifying mBIST Logfail pattern may compromise the functionality of this method.\n";


//SKPY Remove Fail injection Pin and data Thread before release
// Stand-alone Execute function forces each column to be independent.
static ev_multi_boolean ExecuteMBist( int32 Column,
      int32 pat_thread,
      EV_Plid Mbist_reentry_label, 
      evc_Pgid Mbist_logout_pin,
      evc_Pgid Mbist_fail_indicator_pin,
      evc_Pgid Mbist_done_indicator_pin,
      int32 Mbist_bits_per_failword,
      int32 Mbist_failwords_to_collect,
      int32 Mbist_cycle_timeout,
      ev_multi_evc_ArrayId Result_data,
      EVO_MicroFlow *Mbist_microflow, 
      evc_ArrayId Result_data_to_simulate,
      double Timeout,
      ev_multi_int32 &frames_collected,
      ev_multi_boolean &boolean_result,
      boolean verbose = FALSE)
{

  char tmpbuff[1024];
  int32 returnval = -1;

  //configure a FailCaptureInfo object
  ev_mBist_FailCaptureInfo FailCaptureInfo;
  FailCaptureInfo.ConfigureRLM(Mbist_logout_pin, Mbist_fail_indicator_pin, Mbist_done_indicator_pin, 
                               Mbist_reentry_label, Mbist_cycle_timeout, Mbist_bits_per_failword);

  //Execute Fail Capture
  boolean MSBFirst = FALSE; //Return Result_data MSBFirst format
  ev_multi_int32 frames = (ev_multi_int32)frames_collected;
  ev_multi_int32 return_status = EVMB_Status_Unknown; //copy to all sites
  
  int32 result = FailCaptureInfo.MbistExecute(Column, pat_thread, Mbist_failwords_to_collect, Result_data, MSBFirst, Mbist_microflow, 
     Timeout, Result_data_to_simulate, frames, boolean_result, return_status, verbose); 
  frames_collected = frames;

  if (verbose) { 
    fprintf(stdout, "\n  TIMemoryBist Result Summary");
    fprintf(stdout, "\n  ===========================");

    char buff[1024];
    ev_SiteIterator iter (EV_CURTP->GetActiveSites());
    for (ev_SiteNumber site = iter.Start(); !iter.Done(); site = iter.Next()) {

       switch (return_status[site]) {
          case EVMB_Status_Abort :
             strcpy(buff, "EVMB_Status_Abort");
	     break;
          case EVMB_EarlyTermByFrameCount :
             strcpy(buff, "EVMB_EarlyTermByFrameCount");
	     break;
          case EVMB_EarlyTermByTime :
             strcpy(buff, "EVMB_EarlyTermByTime");
	     break;
          case EVMB_Status_Complete :
             strcpy(buff, "EVMB_Status_Complete");
	     break;
          case EVMB_Status_Unknown :
          default : 
             strcpy(buff, "EVMB_Status_Unknown");
       }

       fprintf(stdout, "\n  Site [%d] - BitMap Creation Microflow: (%s)", site, EV_NS(Mbist_microflow->GetName()));
       fprintf(stdout, "\n              boolean_result (%s), frames_collected (%d), return_status (%s)\n", 
                               ((boolean_result[site]) ? "TRUE" : "FALSE"), frames[site], buff);
     }   
  }

  if (result < 0) {
    sprintf(tmpbuff, "ERROR: Couldn't Execute Mbist pattern to collect bitmap data.\n");
    EVt_error(tmpbuff, __FILE__, __LINE__);
    return returnval;
  }

  return (result);
}



//################################################################# Execute
//#  This is the actual main TestMethod function, where execution starts  #
//#########################################################################
ev_multi_int32 TIMemoryBIST::Execute() {
Region_Timer rt("TIMemoryBIST::Execute", __FILE__, __LINE__, 0);
TIMemoryBIST_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;
ev_multi_int32 TM_result = (ev_multi_int32)PASS;   //Test Result per column
boolean log_object_initialized = FALSE; 


//----- EV_TMData is a class that processes and holds all the argument data. Arguments are interpreted every execution.
EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
            Analysis_pins_arg,  Log_enable_arg, Simulate_Test_result_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
            TM_FUNCTIONAL, "TIMemoryBIST", __FILE__, __LINE__, Test_result_arg, &TM_result);

//############## Execute the loop through each column...
    //----- This iteration structure has all site level enabling and checking for P/F of prev cols (per site) 
    //----- and random results simulation.
    for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
        Region_Timer rt1("TIMemoryBIST::Execute -- Column Loop", __FILE__, __LINE__, 0);
        //----- If envision is not ready
        if (tr_sp->reset_flag != EVs_RUN_MODE) {
	    //This actually updates TM_result AND EVs_global_result with NO_TEST for all sites.
            TM_pre_return(&TM_result, NO_TEST);
            continue;
        }
	//----- Check additional errors, if enabled. Check if There are invalid pattern sequences. 
	//----- or if invalid char pairs.
        ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
        if (Test_enable_arg[Globals.Column][Site_loop.Start()] != FLOW_ONLY) {
          //----- If the global TestProg param_check enable is set:
          if (Param_check_on()) {

              //----- Check pattern indexes. First arg to EVt_invalid_pattern_index is a boolean
	      //----- Indicating whether pattern is required or not.  Hence pattern is not required 
              //----- if a microflow is specified.  Assumption is that pattern execution is in flow. 
	      boolean MicroFlowEmpty = Micro_flow_sequence_arg[Globals.Column] == NULL ? TRUE : FALSE;
	      if (EVt_invalid_pattern_index(MicroFlowEmpty, Globals.Column, __FILE__, __LINE__)) { 
                TM_pre_return(&TM_result, PARAM_FAIL);
                continue;
              } //EVt_invalid_pattern_index

	      //----- Check for Valid characterization dependent axis:
              if (EVt_invalid_char_pairs(Characterization_enable_arg[Globals.Column], 
		 Acquisition_method_arg[Globals.Column], 
		 Micro_flow_control_arg[Globals.Column], 
		 (EVO_Axis*)Dependent_axis_arg[Globals.Column],
		 Characterization_enable_1_arg[Globals.Column],
		 Acquisition_method_1_arg[Globals.Column],
		 Micro_flow_control_1_arg[Globals.Column],
		 (EVO_Axis*)Dependent_axis_1_arg[Globals.Column],
                 Characterization_enable_2_arg[Globals.Column],
		 Acquisition_method_2_arg[Globals.Column],
		 Micro_flow_control_2_arg[Globals.Column],
		 (EVO_Axis*)Dependent_axis_2_arg[Globals.Column],
                 Characterization_enable_3_arg[Globals.Column],
		 Acquisition_method_3_arg[Globals.Column],
		 Micro_flow_control_3_arg[Globals.Column],
		 (EVO_Axis*)Dependent_axis_3_arg[Globals.Column],
                 Characterization_enable_4_arg[Globals.Column],
		 Acquisition_method_4_arg[Globals.Column],
		 Micro_flow_control_4_arg[Globals.Column],
		 (EVO_Axis*)Dependent_axis_4_arg[Globals.Column],
	         Globals.Column, __FILE__, __LINE__)) 
	      {
                TM_pre_return(&TM_result, PARAM_FAIL);
                continue;
              } // EVt_invalid_char_pairs
	   } //Param_check on
           //----- Change pattern return result, if in simulator:
	   //----- Actually puts Simulator_measurement in a simulated TSFS register.
           //if (!tr_sp->hwp_to_hw)
              //EVt_force_simulation_result(Simulator_measurement_arg[Globals.Column], EVt_FUNCTIONAL_REG);

           //----- Setup levels, if requested:
           if (Levels_setup_arg[Globals.Column] != NULL)
              ev_RunTime.ExecuteColumnSetup(Globals.Column, Levels_setup_arg[Globals.Column]);
        } // If not FLOW_ONLY
        TM_result = (ev_multi_int32)PASS;  // Initialize variable
        ev_SiteInfo present_sites = EV_CURTP->GetActiveSites();
//---- Run MicroFlow, if selected:
        for (ev_SiteNumber active_site = Site_loop.Start(); !Site_loop.Done(); active_site = Site_loop.Next()) {
            if (Execute_sites_serially_arg[Globals.Column])
                set_active_sites(active_site, __FILE__, __LINE__, "Execute_sites_serially");
            if (Test_enable_arg[Globals.Column][active_site] == DEFAULT_EXECUTION
             || Test_enable_arg[Globals.Column][active_site] == ON_FAIL_ONLY_EXECUTION
             || Test_enable_arg[Globals.Column][active_site] == UNCONDITIONAL_EXECUTION
             || Test_enable_arg[Globals.Column][active_site] == FLOW_ONLY)
                EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
            if (Test_enable_arg[Globals.Column][active_site] != FLOW_ONLY) {
//----- Mask pins not under test:
                evc_RunTime::MaskUntestedPins(Test_pins_arg[Globals.Column]);
//---- Run MicroFlow, if selected:
                if (Test_enable_arg[Globals.Column][active_site] == FLOW_AFTER_SETUP
                || Test_enable_arg[Globals.Column][active_site] == FLOW_AFTER_PRESET)
                    EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
//----- Run Mbist:
                ev_multi_boolean    column_result = (ev_multi_boolean)FALSE;
                ev_multi_int32        Mbist_num_frames_collected; 
                if (Pattern_index_arg[Globals.Column] != TR_NO_INT) {

                  EVO_MicroFlow *uflow =  (EVO_MicroFlow *)Bitmap_creation_microflow_arg[Globals.Column];
                  int32 returnval = ExecuteMBist( 
                      Globals.Column,
                      Pattern_index_arg[Globals.Column],
                      Mbist_reentry_label_arg[Globals.Column],
                      Mbist_logout_pin_arg[Globals.Column],
                      Mbist_fail_indicator_pin_arg[Globals.Column],
                      Mbist_done_indicator_pin_arg[Globals.Column],
                      Mbist_bits_per_failword_arg[Globals.Column],
                      Mbist_failwords_to_collect_arg[Globals.Column],
                      Mbist_cycle_timeout_arg[Globals.Column],
                      Result_data_arg[Globals.Column],
                      uflow,
                      Result_data_to_simulate_arg[Globals.Column],
                      Mbist_clock_timeout_arg[Globals.Column],
                      Failwords_collected_arg[Globals.Column],
                      column_result,
                      Mbist_datalog_enable_arg[Globals.Column]
                  );

                  if ( returnval < 0 ) 
                    Update_TM_result(&TM_result, PARAM_FAIL);
                  else 
                    Update_TM_boolean_result(&TM_result, column_result);
                }
//----- Breakpoint if used:
                EVt_breakpoint(BIT_2, "after pattern execution", Globals.Column);
                if (tr_sp->reset_flag != EVs_RUN_MODE) {
                    TM_pre_return(&TM_result, NO_TEST);
                    break;
                }
//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.

//---- Run MicroFlow, if selected:
                if (Test_enable_arg[Globals.Column][active_site] == FLOW_AFTER_MEASUREMENT)
                    EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
//############## Perform Log operations, if selected...
                if (!Execute_sites_serially_arg[Globals.Column])
                    set_active_sites(EV_CURTP->GetDisplayableSite(), __FILE__, __LINE__, "Ftest_log");
                if (active_site == EV_CURTP->GetDisplayableSite() && EVt_log_this_column(Globals.Column, __FILE__, __LINE__)) {
                    if (!log_object_initialized) {
                        if (!EVt_initialize_log_object((float *)NULL, (float *)NULL, 3, "Individual Pin Functional Pass/Fail Information", __FILE__, __LINE__, "Pass/Fail", "", TM_LOG_COMPOSITE_STRING, "Test/Inhibit Count", "", TM_LOG_STRING, "CPM/DPM Fail Vector", "", TM_LOG_STRING, Globals.Column)) {
                            TM_pre_return(&TM_result, PARAM_FAIL);
                            break;
                        }
                        log_object_initialized = TRUE;
                    }
                    if (!EVt_functional_log_data(EVt_log_object, column_result[EV_CURTP->GetDisplayableSite()], Globals.Column, Test_pins_arg[Globals.Column], __FILE__, __LINE__)) {
                        Update_TM_result(&TM_result, PARAM_FAIL);
                        break;
                    }
                }
                if (!Execute_sites_serially_arg[Globals.Column])
                    set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");
//############## Perform characterization, if selected...
                if ((Characterization_enable_arg[Globals.Column] || Characterization_enable_1_arg[Globals.Column]
                || Characterization_enable_2_arg[Globals.Column] || Characterization_enable_3_arg[Globals.Column]
                || Characterization_enable_4_arg[Globals.Column]) && !EVt_two_axis_char(
                   Characterization_enable_arg[Globals.Column],   Acquisition_method_arg[Globals.Column],   Micro_flow_control_arg[Globals.Column],   (EVO_Axis*)Dependent_axis_arg[Globals.Column],
                   Characterization_enable_1_arg[Globals.Column], Acquisition_method_1_arg[Globals.Column], Micro_flow_control_1_arg[Globals.Column], (EVO_Axis*)Dependent_axis_1_arg[Globals.Column],
                   Characterization_enable_2_arg[Globals.Column], Acquisition_method_2_arg[Globals.Column], Micro_flow_control_2_arg[Globals.Column], (EVO_Axis*)Dependent_axis_2_arg[Globals.Column],
                   Characterization_enable_3_arg[Globals.Column], Acquisition_method_3_arg[Globals.Column], Micro_flow_control_3_arg[Globals.Column], (EVO_Axis*)Dependent_axis_3_arg[Globals.Column],
                   Characterization_enable_4_arg[Globals.Column], Acquisition_method_4_arg[Globals.Column], Micro_flow_control_4_arg[Globals.Column], (EVO_Axis*)Dependent_axis_4_arg[Globals.Column],
                   Characterize_by_pin_arg[Globals.Column]   ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                   Characterize_by_pin_1_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                   Characterize_by_pin_2_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                   Characterize_by_pin_3_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
                   Characterize_by_pin_4_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY, Globals.Column, __FILE__, __LINE__))                 {
                    Update_TM_result(&TM_result, PARAM_FAIL);
                    break;
                }
//---- Run MicroFlow, if selected:
                if (Test_enable_arg[Globals.Column][active_site] == FLOW_AT_END)
                    EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
            } // If not FLOW_ONLY
            if (!Execute_sites_serially_arg[Globals.Column])
                break;
        } // Site loop
        if (Execute_sites_serially_arg[Globals.Column])
            set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");
    } // ColIter loop
//----- Reset pattern result to TRUE, if in simulator:
    if (!tr_sp->hwp_to_hw)
        EVt_force_simulation_result(TRUE, EVt_FUNCTIONAL_REG);
    EVt_TM_conclusion();
    return(EVs_global_result);
} // End of TIMemoryBIST::Execute

//############################################################## ParamCheck
//#  Parameter check function, to check integrity of user inputs.         #
//#########################################################################
boolean TIMemoryBIST::ParamCheck() {
TIMemoryBIST_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
            Analysis_pins_arg, Log_enable_arg, Simulate_Test_result_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
            TM_FUNCTIONAL, "TIMemoryBIST", __FILE__, __LINE__, Test_result_arg, NULL);
    for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
//----- Entry objects:
        if (evc_RunTime::GetNumberOfStops() == 0 && Micro_flow_sequence_arg[Globals.Column] == NULL) {
            EVt_error("TIMemoryBIST:\n\t\n\tPatternSeq entry object is not specified.\n\tIt is required to execute a Pattern_index.", __FILE__, __LINE__);
            return(FALSE);
        }

//----- Check for correct pin types:
        if (EVt_incorrect_pin_type(Test_pins_arg[Globals.Column], EVt_DUT_PINS, "Test_pins", Globals.Column, __FILE__, __LINE__)
//----- Verify Levels_input is of type Levels:
        || EVt_invalid_levels_object((Levels*)Levels_setup_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
//----- Check Device Analysis arguments:
        || EVt_invalid_analysis_arguments(EVt_DUT_PINS, Globals.Column, __FILE__, __LINE__, DUT_SETUP_FAIL, SEARCH_FAIL)
//----- Check Characterization arguments:
        || EVt_invalid_char_arguments(Characterization_enable_arg[Globals.Column], Characterization_enable_1_arg[Globals.Column], Characterization_enable_2_arg[Globals.Column], Characterization_enable_3_arg[Globals.Column], Characterization_enable_4_arg[Globals.Column], (EVt_DUT_OR_POWER), Globals.Column, __FILE__, __LINE__, FALSE))
            return(FALSE);

        if (EVt_no_integer_specified(Mbist_bits_per_failword_arg[Globals.Column], "Mbist_bits_per_failword", Globals.Column, __FILE__, __LINE__)) {
            EVt_error("TIMemoryBIST:\n\t\n\tMbist bits per failword is not specified.", __FILE__, __LINE__);
            return(FALSE);
        }            
            

    } // ColIter loop
//----- Check Analysis argument across columns:
    if (EVt_invalid_device_tool_selection(__FILE__, __LINE__))
        return(FALSE);
    return(TRUE);
} // End of TIMemoryBIST::ParamCheck

//############################################################### MakeReady
//#  This function is executed at load time.                              #
//#########################################################################
void TIMemoryBIST::MakeReady( EVt_MethodStages stage ) {
TIMemoryBIST_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;

    if (stage == evm_BaseTestMethod::EVt_PRE_SETUP)
        (void)TIMemoryBIST::ParamCheck();
    else if (stage == evm_BaseTestMethod::EVt_POST_ON_LOAD) {
EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
            Analysis_pins_arg, Log_enable_arg, Simulate_Test_result_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
            TM_FUNCTIONAL, "TIMemoryBIST", __FILE__, __LINE__, Test_result_arg, NULL);
        for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
            if (tr_sp->reset_flag != EVs_RUN_MODE)
                break;
            evc_RunTime::VerifyPinGroup(Test_pins_arg[Globals.Column]);
            if (Levels_setup_arg[Globals.Column] != NULL)
                ev_RunTime.ExecuteColumnSetup(Globals.Column, Levels_setup_arg[Globals.Column]);
        }
    }
} // End of TIMemoryBIST::MakeReady

//############################################################# CompileDate
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#########################################################################
const char* TIMemoryBIST::CompileDate() {
   return(__DATE__ " " __TIME__);
} // End of TIMemoryBIST::CompileDate

