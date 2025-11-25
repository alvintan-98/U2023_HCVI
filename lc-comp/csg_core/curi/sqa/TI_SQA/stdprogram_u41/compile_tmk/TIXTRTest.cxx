/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIXTRTest.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 09/04/08 11:34:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIXTRTest.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
            
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIXTRTest.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     02/14/08    First release of TIXTRTest           ***/
/***  dvo   1.2     09/04/08    Changes for R15.2.1 compatibility    ***/
/***********************************************************************/

// IMPORT LIBRARIES ************************************************************

#include "TIXTRTest.hxx"
#include "TIXTRTest.mid"
#include <evc_RunTime.hxx>
#include <evc_Objects.hxx>
#include <TIPattern.hxx>
#include "tm_globals.hxx"
#include "EV_FlexPath.hxx"
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_ExecutePatterns.hxx>
#include <etic/EVe_UpdateVectors.hxx>
#include <PatternLabels.hxx>
#include <PSeq.hxx>
#include <TIPattern.hxx>
#include <evc_Objects.hxx>
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

char ErrStr[1024] = "";
#define DefRowInThread 0
#define BUFSIZE  256


//---------------------- Begin Local Functions ----------------------------------------

static int ReadGlobSpec(const char * Flag, char * OutputStr ) {
   char ExprToRecieve[BUFSIZE];
   double result = 0.0;
   if (!TR_SymbolExists(Flag)) {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }   
   else if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       if (strcmp(ExprToRecieve, "???") == 0 || strcmp(ExprToRecieve, "") == 0)
          strcpy(OutputStr, "0");
       else
          strcpy(OutputStr, ExprToRecieve);
       return (int)result;
   }
   else {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }
}

boolean  UpdateVectors(ev_multi_str InputStr, int ThreadToUpdate, 
                       int32 RowInThread, evc_Pgid Pin, EV_Plid LabelName) {

  //Check Args 
  if ((ThreadToUpdate < 0) || (ThreadToUpdate > EVt_NUMBER_OF_PATTERN_STOPS)) 
    return FALSE;
  if (!(Pin.Valid()))
    return FALSE;


  ev_SiteInfo EnabledSites = EV_CURTP->GetActiveSites();
  ev_SiteIterator Iter (EnabledSites);
  ev_SiteNumber   site;
  ev_multi_int BitsUpdated = -1;
  EV_Pgid InPin(Pin);
  ev_multi_boolean retval;

  for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

    if (InputStr[site].isEmpty()) {
      sprintf(ErrStr,"UpdateVectors::ERROR - Site %: Enter an Input_string using the valid \n"
                     "input alias characters 'L' and 'H' used in this load pattern.\n", site);
      EVm_error(ErrStr, __FILE__, __LINE__);
      return FALSE; 
    }

    int32 len = strlen(InputStr[site].getSafeString());

    retval[site] = ev_update_vectors(ThreadToUpdate, InputStr[site], LabelName, InPin, BitsUpdated[site]);

    if (EVt_CONNECTED_TO_TESTER) {
      if (retval[site] == FALSE) { 
        sprintf(ErrStr,"UpdateVectors::ERROR - ev_update_vectors modified %d bits "
                       "in pattern thread %d. This should be equal to length of input "
                       "data %d.\n  Input data was %s\n", BitsUpdated[site], ThreadToUpdate, 
                        InputStr[site].length(), InputStr[site].getSafeString()); 
        EVm_error(ErrStr, __FILE__, __LINE__);
        return FALSE;
      }
    }
     
  } // end site loop
  
  return TRUE;
}


boolean TWPDLXTRData( char* name, EV_Float value, const char* units, ev_SiteNumber site ) {
  int rowindexoffset = (int) lastTWDataType;       

  evc_Log ControlLog (TWPDLControlName, TRUE);   
  TWPDLControlData = &ControlLog;

  evc_Log Log (TWPDLRecordName, TRUE);	         
  TWPDLData = &Log;

  if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue)                      
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) {   
      return LogData(TWPDLData, name, value, TWMinimumData, units, site);
    }

  return FALSE;

} 

//---------------------- End Local Functions ----------------------------------------

//################################################################# Execute
//#  This is the actual main TestMethod function, where execution starts  #
//#########################################################################
ev_multi_int32 TIXTRTest::Execute() {

Region_Timer rt("TIXTRTest::Execute", __FILE__, __LINE__, 0);
TIXTRTest_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;
ev_multi_int32 TM_result = PASS;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
                  Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, 
                  Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, 
                  Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
                  Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                  TM_FUNCTIONAL, "TIXTRTest", __FILE__, __LINE__, Test_result_arg, &TM_result);

//############## Execute the loop through each column...

  char OutStr[BUFSIZE] = "";
  boolean TIScreenPrint = ReadGlobSpec("TIScreenPrint", OutStr); 

  if (TIScreenPrint) printf("\n"); 

  for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {

    Region_Timer rt1("TIXTRTest::Execute -- Column Loop", __FILE__, __LINE__, 0);

    if (Check_for_reset(&TM_result)) continue;

//----- Get pin type first:
    ev_pintype_states_t Test_pins_types_used;
    (void)pin_type_mix(DC_IO_pin_arg[Globals.Column], Test_pins_types_used, "XTRTest_read_types", __FILE__, __LINE__);
    if (Test_pins_types_used.Power) {
        sprintf(ErrStr,"ERROR - DC_IO_pin should be an IO pin, not Power Pin type.\n");
        EVm_error(ErrStr, __FILE__, __LINE__);
        return PARAM_FAIL; 
    }

    disconnect_pins(DC_IO_pin_arg[Globals.Column], DCL,0.0, "Pin_connections_disconnect", __FILE__, __LINE__);
    

    boolean UpdateRslt = UpdateVectors(Input_string_arg[Globals.Column], Pattern_index_arg[Globals.Column], DefRowInThread, 
                                       Pattern_update_pin_arg[Globals.Column], Update_label_arg[Globals.Column]);

    if (!UpdateRslt) {
        printf("\n\nUNSUCCESSFULLY in Updating Load Pattern.\n");
        TM_result = FAIL; 
        return(TM_result);
    }
    execute_patterns(Pattern_index_arg[Globals.Column], TRUE, "Step to failing vector", __FILE__, __LINE__);

    if (TIScreenPrint) printf("\n"); 


//----- Determine if PMU is required:
    boolean using_PMU = EVt_pmu_required_for_current(Forced_voltage_arg[Globals.Column], Low_limit_arg[Globals.Column], 
                                                     High_limit_arg[Globals.Column], SERIAL, 
                                                     DC_IO_pin_arg[Globals.Column], Max_expected_current_arg[Globals.Column]);
//----- Change return result, if in simulator:
    tr_float_t measure_range;    
    if (Max_expected_current_arg[Globals.Column] != TR_NO_FLOAT)
        measure_range = Max_expected_current_arg[Globals.Column];

    ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
    ev_SiteInfo present_sites = EV_CURTP->GetActiveSites();

    for (ev_SiteNumber active_site = Site_loop.Start(); !Site_loop.Done(); active_site = Site_loop.Next()) {

      if (!evc_RunTime::ConnectedToTester()) {
         if (Max_expected_current_arg[Globals.Column] == TR_NO_FLOAT)
             measure_range = EVt_max_positive_value(measure_range, Simulator_measurement_arg[Globals.Column][active_site]);
         EVt_simulated_user_result = Simulator_measurement_arg[Globals.Column][active_site] == TR_NO_FLOAT ? 0.0 : Simulator_measurement_arg[Globals.Column][active_site];
      }

      if (Execute_sites_serially_arg[Globals.Column])
         set_active_sites(active_site, __FILE__, __LINE__, "Execute_sites_serially");
      Execute_levels_if_selected(Levels_setup_arg[Globals.Column], Globals.Column);
      Execute_microflow_if_default(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
      if (Test_enable_arg[Globals.Column][active_site] != FLOW_ONLY) {
//----- Mask pins not under test:
         evc_RunTime::MaskUntestedPins(Test_pins_arg[Globals.Column]);
         Execute_microflow_if_setup(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
         Execute_microflow_if_preset(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);

//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:

//----- Set the DC_IO_pin to the Forced_voltage:

//         float voltage_result = 0.0;
         float current_result = 0.0;

         if (using_PMU) {
            voltage_pmu(DC_IO_pin_arg[Globals.Column], Forced_voltage_arg[Globals.Column], Forced_voltage_arg[Globals.Column], 
                        measure_range, EVt_NEG_ABS(Max_expected_current_arg[Globals.Column]), EVt_ABS(Max_expected_current_arg[Globals.Column]), 
                        APPLY, 1e-3, "XTRTest_setup", __FILE__, __LINE__);
/*
            voltage_result = measure_voltage_pmu(DC_IO_pin_arg[Globals.Column], Forced_voltage_arg[Globals.Column], 
                                                 Averages_arg[Globals.Column], Measurement_delay_arg[Globals.Column]);
            if ((Forced_voltage_arg[Globals.Column] - voltage_result) > .250) {
               TM_result[active_site] = FAIL;
               return TM_result[active_site];
            }                                     
*/
            current_result = measure_current_pmu(DC_IO_pin_arg[Globals.Column], measure_range, Averages_arg[Globals.Column], 
                                                 Measurement_delay_arg[Globals.Column]);
         }
         else {
            voltage_ppmu(DC_IO_pin_arg[Globals.Column], Forced_voltage_arg[Globals.Column], measure_range, 
                         APPLY, 0.1e-3, "XTRTest_setup", __FILE__, __LINE__);
/*
            voltage_result = measure_voltage_ppmu(DC_IO_pin_arg[Globals.Column], Forced_voltage_arg[Globals.Column], 
                                                  Averages_arg[Globals.Column], Measurement_delay_arg[Globals.Column]);
            if ((Forced_voltage_arg[Globals.Column] - voltage_result) > .250) {
               if (TIScreenPrint)
                   printf("Site %d - Forced_voltage - Measured_voltage_sense = %f\n", active_site, voltage_result);       
                   TM_result[active_site] = FAIL;
                   return TM_result[active_site];
            }                                     
*/
            current_result = measure_current_ppmu(DC_IO_pin_arg[Globals.Column], measure_range, Averages_arg[Globals.Column], 
                                                  Measurement_delay_arg[Globals.Column]);
         }


         Measured_current_arg[Globals.Column][active_site] = current_result;
         
         if (TIScreenPrint)
          printf("Site %d - Input String: %s\tMeasured_current = %f\n", active_site, 
                 Input_string_arg[Globals.Column][active_site].getSafeString(), Measured_current_arg[Globals.Column][active_site]);       

         // Send data to testware
         TWPDLXTRData( (char*)TW_variable_arg[Globals.Column].getSafeString(), Measured_current_arg[Globals.Column][active_site], "A", active_site );

         if (((High_limit_arg[Globals.Column] != TR_NO_FLOAT) 
            && (Measured_current_arg[Globals.Column][active_site] > High_limit_arg[Globals.Column])) 
            || ((Low_limit_arg[Globals.Column] != TR_NO_FLOAT) 
            && (Measured_current_arg[Globals.Column][active_site] < Low_limit_arg[Globals.Column]))) {
               TM_result[active_site] = FAIL;
         }
         else  TM_result[active_site] = PASS;

//&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.

         Execute_microflow_if_measure(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);
//############## Perform Log operations, if selected...
         if ((!Execute_sites_serially_arg[Globals.Column] || active_site == EV_CURTP->GetDisplayableSite()) 
              && EVt_log_this_column(Globals.Column, __FILE__, __LINE__)) {
            set_active_sites(EV_CURTP->GetDisplayableSite(), __FILE__, __LINE__, "TIXTRTest_log");
            if (!EVt_func_to_log_tool(Test_pins_arg, TM_result, Globals.Column, __FILE__, __LINE__)) {
               Update_TM_result(&TM_result, PARAM_FAIL);
               break;
            }
            set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");
         }
        
//############## Perform characterization, if selected...
         if ((Characterization_enable_arg[Globals.Column] || Characterization_enable_1_arg[Globals.Column] 
             || Characterization_enable_2_arg[Globals.Column] || Characterization_enable_3_arg[Globals.Column] 
             || Characterization_enable_4_arg[Globals.Column])
             && !EVt_two_axis_char(Characterization_enable_arg[Globals.Column], Acquisition_method_arg[Globals.Column],   
             Micro_flow_control_arg[Globals.Column], (EVO_Axis*)Dependent_axis_arg[Globals.Column],
             Characterization_enable_1_arg[Globals.Column], Acquisition_method_1_arg[Globals.Column], 
             Micro_flow_control_1_arg[Globals.Column], (EVO_Axis*)Dependent_axis_1_arg[Globals.Column],
             Characterization_enable_2_arg[Globals.Column], Acquisition_method_2_arg[Globals.Column], 
             Micro_flow_control_2_arg[Globals.Column], (EVO_Axis*)Dependent_axis_2_arg[Globals.Column],
             Characterization_enable_3_arg[Globals.Column], Acquisition_method_3_arg[Globals.Column], 
             Micro_flow_control_3_arg[Globals.Column], (EVO_Axis*)Dependent_axis_3_arg[Globals.Column],
             Characterization_enable_4_arg[Globals.Column], Acquisition_method_4_arg[Globals.Column], 
             Micro_flow_control_4_arg[Globals.Column], (EVO_Axis*)Dependent_axis_4_arg[Globals.Column],
             Characterize_by_pin_arg[Globals.Column]   ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
             Characterize_by_pin_1_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
             Characterize_by_pin_2_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
             Characterize_by_pin_3_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY,
             Characterize_by_pin_4_arg[Globals.Column] ? EVt_CHAR_GROUP_AND_PER_PIN : EVt_CHAR_GROUP_ONLY, 
             Globals.Column, __FILE__, __LINE__)) {
               Update_TM_result(&TM_result, PARAM_FAIL);
               break;
         }

         Execute_microflow_if_at_end(&TM_result, Micro_flow_sequence_arg, Test_enable_arg, Globals.Column, active_site,__FILE__, __LINE__);

      } // If not FLOW_ONLY

      if (!Execute_sites_serially_arg[Globals.Column])  break;

    } // Site loop

    if (Execute_sites_serially_arg[Globals.Column])
        set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");

    connect_pins(DC_IO_pin_arg[Globals.Column], DCL, 0.0, "Pin_connections_connect", __FILE__, __LINE__);

  } // ColIter loop

  EVt_TM_conclusion();

  return(EVs_global_result);
} // End of TIXTRTest::Execute

//############################################################ RTParamCheck
//#  RunTime Parameter check function, to check integrity of user inputs. #
//#########################################################################
evm_ReturnValue TIXTRTest::RTParamCheck( boolean &result ) {
TIXTRTest_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;
ev_multi_int32 TM_result = NO_TEST;
    result = TRUE;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
             Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, 
             Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, 
             Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
             Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
             TM_FUNCTIONAL, "TIXTRTest", __FILE__, __LINE__, Test_result_arg, &TM_result);

//############## Execute the loop through each column...
EV_TMPCheckIter PIter(ColIter);
    for (Globals.Column = PIter.Start(); !PIter.Done(); Globals.Column = PIter.Next()) {
ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
//----- Check additional errors, if enabled:
        if (Test_enable_arg[Globals.Column][Site_loop.Start()] != FLOW_ONLY
//----- Entry objects:
        && (EVt_No_PatSeq(Micro_flow_sequence_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
//----- Check pattern indexes:
        || EVt_invalid_pattern_index(Micro_flow_sequence_arg[Globals.Column] == NULL, Globals.Column, __FILE__, __LINE__)
//----- Check for Valid characterization dependent axis:
        || EVt_invalid_char_pairs(Characterization_enable_arg[Globals.Column], Acquisition_method_arg[Globals.Column], 
                                  Micro_flow_control_arg[Globals.Column], (EVO_Axis*)Dependent_axis_arg[Globals.Column], 
                                  Characterization_enable_1_arg[Globals.Column], Acquisition_method_1_arg[Globals.Column], 
                                  Micro_flow_control_1_arg[Globals.Column], (EVO_Axis*)Dependent_axis_1_arg[Globals.Column], 
                                  Characterization_enable_2_arg[Globals.Column], Acquisition_method_2_arg[Globals.Column], 
                                  Micro_flow_control_2_arg[Globals.Column], (EVO_Axis*)Dependent_axis_2_arg[Globals.Column], 
                                  Characterization_enable_3_arg[Globals.Column], Acquisition_method_3_arg[Globals.Column], 
                                  Micro_flow_control_3_arg[Globals.Column], (EVO_Axis*)Dependent_axis_3_arg[Globals.Column], 
                                  Characterization_enable_4_arg[Globals.Column], Acquisition_method_4_arg[Globals.Column], 
                                  Micro_flow_control_4_arg[Globals.Column], (EVO_Axis*)Dependent_axis_4_arg[Globals.Column], 
                                  Globals.Column, __FILE__, __LINE__))) {
            PIter.SetResult(PARAM_FAIL); // Global result is set here as well.
            result = FALSE;
        } // End of if (Test_enable_arg...
        else
            PIter.SetResult(NO_TEST);
    }
    TM_result = PIter.GetFinalResult(); // UnLoadColumns executes here as well.
    return(TM_result);
} // End of TIXTRTest::RTParamCheck

//############################################################## ParamCheck
//#  Parameter check function, to check integrity of user inputs.         #
//#########################################################################
boolean TIXTRTest::ParamCheck() {
TIXTRTest_ARGUMENT_ARRAYS;
ev_TM_LocalContext Globals;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg,
                  Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, 
                  Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, 
                  Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
                  Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
                  TM_FUNCTIONAL, "TIXTRTest", __FILE__, __LINE__, Test_result_arg, NULL);

    for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
//----- Entry objects:
        if (EVt_No_PatSeq(Globals.Column, __FILE__, __LINE__)
//----- Check for correct pin types:
        || EVt_incorrect_pin_type(Test_pins_arg[Globals.Column], EVt_DUT_PINS, "Test_pins", Globals.Column, __FILE__, __LINE__)
        || EVt_incorrect_pin_type(Pattern_update_pin_arg[Globals.Column], EVt_DUT_PINS, "Pattern_update_pin", Globals.Column, __FILE__, __LINE__)
        || EVt_incorrect_pin_type(DC_IO_pin_arg[Globals.Column], EVt_DUT_PINS, "DC_IO_pin", Globals.Column, __FILE__, __LINE__)
//----- Verify Levels_input is of type Levels:
        || EVt_invalid_levels_object((Levels*)Levels_setup_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
//----- Check pattern indexes:
        || EVt_invalid_pattern_index(FALSE, Globals.Column, __FILE__, __LINE__)
//----Verify integer input are specified:
        || EVt_float_argument_missing(Forced_voltage_arg[Globals.Column], "Forced_voltage", Globals.Column, __FILE__, __LINE__)
        || EVt_float_argument_missing(Max_expected_current_arg[Globals.Column], "Max_expected_current", Globals.Column, __FILE__, __LINE__)
        || EVt_both_limits_missing(Low_limit_arg[Globals.Column], High_limit_arg[Globals.Column], Globals.Column,__FILE__,__LINE__)
//----- Check Device Analysis arguments:
        || EVt_invalid_analysis_arguments(EVt_DUT_PINS, Globals.Column, __FILE__, __LINE__, DUT_SETUP_FAIL, SEARCH_FAIL, TIME_OUT_FAIL, REPAIRABLE)
//----- Check Characterization arguments:
        || EVt_invalid_char_arguments(Characterization_enable_arg[Globals.Column], Characterization_enable_1_arg[Globals.Column], 
                                      Characterization_enable_2_arg[Globals.Column], Characterization_enable_3_arg[Globals.Column], 
                                      Characterization_enable_4_arg[Globals.Column], EVt_DUT_OR_POWER, Globals.Column, 
                                      __FILE__, __LINE__, FALSE))
            return(FALSE);
    } // ColIter loop

//----- Check Analysis argument across columns:
    if (EVt_invalid_device_tool_selection(__FILE__, __LINE__))
        return(FALSE);
    return(TRUE);
} // End of TIXTRTest::ParamCheck

//############################################################### MakeReady
//#  This function is executed at load time.                              #
//#########################################################################
void TIXTRTest::MakeReady(EVt_MethodStages stage) {
TIXTRTest_ARGUMENT_ARRAYS;

EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_pins_arg, Pattern_index_arg, Analysis_pins_arg, Log_enable_arg, 
                  Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, 
                  Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, 
                  Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg, TM_FUNCTIONAL, "TIXTRTest", 
                  __FILE__, __LINE__, Test_result_arg, NULL);
//############## Run common initialization routine:
    EVt_MakeReady_init(this, stage, Test_pins_arg, Levels_setup_arg, &ColIter);
} // End of TIXTRTest::MakeReady

//############################################################### CompileDate
//#  The compile time stamp routine.  This function SHOULD NOT be modified. #
//###########################################################################
const char* TIXTRTest::CompileDate() {
    return(__DATE__ " " __TIME__);
}
