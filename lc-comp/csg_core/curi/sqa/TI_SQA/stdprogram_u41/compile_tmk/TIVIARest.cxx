
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIVIARest.cxx                
        VERSION NO.     : 1.6
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 09/04/08 11:32:56
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIVIARest.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIVIARest.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/13/00    First releae of TIVIARest            ***/
/***        1.2	    11/21/02    Disabled lower and higher resistance ***/
/***                            error                                ***/
/***  dvo   1.4     05/15/06    Update for linux                     ***/
/***  hho   1.5     03/11/08    Add Testware send capability         ***/
/***  dvo   1.6     09/04/08    Changes for R15.2.0 compatibility    ***/
/***********************************************************************/

 


//################################################################################ TEST METHOD MODULE CREATED FOR COMPUTING RESISTANCE OF VIA STRUCTURES###### 06/17/2002, TI Houston


#include "TIVIARest.hxx"
#include "TIVIARest.mid"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

//## Method specific standard parameters###
//#The following force currents and clamp voltages  are favorable for C035 device
//# For a different device you might change your limits here
#define FORCE_CURRENT_VALUE1   0.001   //Amps
#define FORCE_CURRENT_VALUE2   0.0005  //Amps
#define MEAS_VOLTAGE_RANGE     1.9    // Volts
#define CLAMP_VOLTAGE_LOWER    -0.5  //Volts
#define CLAMP_VOLTAGE_HIGHER   2.0 //Volts  
//######## Globals:

class ev_VM_Context : public ev_TM_LocalContext {
public:
    boolean         Restore_connections, Make_before_break, using_PMU;
    int             Averages;
    tr_float_t      meas_delay, meas_range;
    ev_multi_float  force_I,force_I1, force_I2;
    evc_Pgid  Force_Pin;
    ev_VM_Context();
    ~ev_VM_Context();
};
inline ev_VM_Context::ev_VM_Context():ev_TM_LocalContext(), force_I(0.0),force_I2(0.0),force_I1(0.0), meas_delay(0.0), meas_range(0.0), Restore_connections(FALSE), Make_before_break(FALSE), using_PMU(FALSE), Averages(5) { };
inline ev_VM_Context::~ev_VM_Context() { };
//Globals
 ev_VM_Context Globals;
static const float EV_PE_R5V_L = -1.25,
    EV_PE_R5V_H =  3.75;


boolean TWPDLVIAData( char* name, EV_Float value, const char* units, ev_SiteNumber site ) {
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


//############################################################## TIVIARest_meas
//#  Acquire actual measurement.                                          #
//#########################################################################

//The arguement in this func. needs to be changed  Ramana 06/12
//Also check on PMU ans ppmu nest
static const float TIVIARest_meas(evc_Pgid&  Test_Voltage_Pin) {
    //##############enhancement 06/21 Ramana
ev_multi_float      Voltage_meas[2], Force_Voltage_meas[2];
//	evc_Pgid Current_pin = EVt_next_pin (Force_Current_Pin_arg[Globals.Column],0);
//		evc_Pgid Voltage_pin = EVt_next_pin (Test_Voltage_Pin_arg[Globals.Column],0);
 ev_multi_float resistance_arg = (ev_multi_float)TR_NO_FLOAT;
 //############## Perform actual test...
 ev_multi_boolean column_result, site_status;
 ev_SiteIterator     EVs_ActiveIter(&EV_CURTP->GetActiveSites());
 ev_SiteNumber    active_site = EVs_ActiveIter.Start();
 site_status = TRUE;
  //Force current on Force_Current_pin using cpmu(or pmu)
 for (int index= 0; index < 2;index++){
     Globals.force_I = index? Globals.force_I2: Globals.force_I1;
     //----- Set the PMU to Globals.force_I1:
     disconnect_pins (Globals.Force_Pin, DCL, 0.0, __FILE__, __LINE__);
     disconnect_pins (Test_Voltage_Pin, DCL, 0.0, __FILE__, __LINE__);
     current_pmu(Globals.Force_Pin, Globals.force_I, Globals.force_I,Globals.meas_range, CLAMP_VOLTAGE_LOWER, CLAMP_VOLTAGE_HIGHER,APPLY, 500e-6, "TIVIARest_setup", __FILE__, __LINE__);
     Voltage_meas[index] = measure_voltage_ppmu(Test_Voltage_Pin, Globals.meas_range, Globals.Averages, Globals.meas_delay,"TIVIARest_setup", __FILE__, __LINE__);
    
     column_result = test_voltage_pmu(Globals.Force_Pin, 0.0,0.0, Globals.meas_range, Globals.Averages,Globals.meas_delay, Globals.Restore_connections ? (Globals.Make_before_break ? RSEQ_SWAP : RSEQ_SWAP_FROM) : RSEQ,  EV_DONT_CARE, Globals.Column * 10000 + 1, __FILE__, __LINE__);
     EVe_BaseEtic::ResultFloat(Globals.Force_Pin,Force_Voltage_meas[index]);
     
     current_pmu(Globals.Force_Pin, (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0e-6, "TIVIARest_setup", __FILE__, __LINE__);
 }//End of voltage measurement with one force current value for one site...
 if ( (Voltage_meas[0][active_site] > 1.6 ||Voltage_meas[1][active_site] > 1.6) && EVt_CONNECTED_TO_TESTER ){// indicates a open circuit or Resistance  beyond the measuring range...higher limit
     resistance_arg[active_site] = 1500.0;
     site_status = FALSE;
 }// break the loop since the resistance is not within the range// check if there is an open circui
 else if ((Voltage_meas[0].operator <= (0.0) || Voltage_meas[1][active_site] <= 0.0)  && EVt_CONNECTED_TO_TESTER) {
     resistance_arg[active_site] = 0.0;
     site_status = FALSE;
   } 
 //Begin  Resistance evaluation
 if (EVt_CONNECTED_TO_TESTER && site_status) { 
     resistance_arg [active_site] = (EVt_ABS(Voltage_meas[0][active_site]) - EVt_ABS(Voltage_meas[1][active_site]))/(EVt_ABS(Globals.force_I1[active_site]) -  EVt_ABS(Globals.force_I2[active_site]));
 }
 else if (!EVt_CONNECTED_TO_TESTER)
     resistance_arg [active_site] = 1500.0 ;
 return (resistance_arg);
}


//################################################################# Execute
//#  This is the actual main TestMethod function, where execution starts  #
//#########################################################################
ev_multi_int32 TIVIARest::Execute() {
    Region_Timer rt("TIVIARest::Execute", __FILE__, __LINE__, 0);
    TIVIARest_ARGUMENT_ARRAYS;
   
    ev_multi_int32 TM_result = (ev_multi_int32)PASS;
    boolean log_object_initialized = FALSE;
    EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_Voltage_Pin_arg, Preset_pattern_index_arg,
		      Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg, TM_VOLTAGE, "TIVIARest", __FILE__, __LINE__, Test_result_arg, &TM_result, EV_TestAndDut);
    //############## Run common initialization routines:
    //----- Clear outputs:
      EVt_initialize_output_args(number_of_columns, Test_result_arg,Measured_Resistance_arg);
      //############## Execute the loop through each column...
      for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
	  Region_Timer rt1("TIVIARest::Execute -- Column Loop", __FILE__, __LINE__, 0);
	  if (!Force_Current_Pin_arg[Globals.Column].Valid ()){
	      EVt_column_error("Force current pin is not specified.\nThis is required", Globals.Column, __FILE__, __LINE__);     
	      Test_result_arg[Globals.Column] = PARAM_FAIL;
	      return(PASS);
	  }
	  if (EVt_next_pin (Force_Current_Pin_arg[Globals.Column],0) == EVt_next_pin (Test_Voltage_Pin_arg[Globals.Column],0))
	  {
	      EVt_column_error("Force Current pin and Test Voltage pin must represent different tester channels", Globals.Column, __FILE__, __LINE__);
	      Test_result_arg[Globals.Column] = PARAM_FAIL;
	      return(PASS);
	  } // End Pintype validation
	  if (tr_sp->reset_flag != EVs_RUN_MODE) {
	      TM_pre_return(&TM_result, NO_TEST);
	      continue;
	  }
	  ev_SiteIterator Site_loop(&EV_CURTP->GetActiveSites());
	  ev_SiteNumber active_site = Site_loop.Start();
	  if (Test_enable_arg[Globals.Column][active_site] != FLOW_ONLY) {
	      if (Param_check_on() && EVt_invalid_char_arguments(Characterization_enable_arg[Globals.Column], Characterization_enable_1_arg[Globals.Column], Characterization_enable_2_arg[Globals.Column], Characterization_enable_3_arg[Globals.Column], Characterization_enable_4_arg[Globals.Column], EVt_DUT_PINS, Globals.Column, __FILE__, __LINE__)) {
		  TM_pre_return(&TM_result, PARAM_FAIL);
		  continue;
	      }
	      set_pins(Test_Voltage_Pin_arg[Globals.Column], LS_OFF, "Loads_setup", __FILE__, __LINE__);
              set_pins(Force_Current_Pin_arg[Globals.Column], LS_OFF, "Loads_setup", __FILE__, __LINE__);
 // if (Param_check_on()...
	      //----- Change return result, if in simulator:
	      
	      /*	    if (Max_allowed_voltage_arg[Globals.Column] != TR_NO_FLOAT)
			    Globals.meas_range = Max_allowed_voltage_arg[Globals.Column] < CLAMP_VOLTAGE? CLAMP_VOLTAGE: Max_allowed_voltage_arg[Globals.Column];
	      */
	      Globals.meas_range = MEAS_VOLTAGE_RANGE;
	    if (Measurement_delay_arg[Globals.Column]!= TR_NO_FLOAT){
		Globals.meas_delay = Measurement_delay_arg[Globals.Column];
	    }
	    
	    else
		Globals.meas_delay = 5e-3;
	    //Max_allowed_voltage_arg[Globals.Column] = EVt_max_positive_value (Globals.meas_range,Max_allowed_voltage_arg[Globals.Column]);
	    EVt_simulated_user_result = Simulator_measurement_arg[Globals.Column] == TR_NO_FLOAT ? 0.0 : Simulator_measurement_arg[Globals.Column];
	    // }
	    //----- Setup levels, if requested:
	    if (Levels_setup_arg[Globals.Column] != NULL)
		ev_RunTime.ExecuteColumnSetup(Globals.Column, Levels_setup_arg[Globals.Column]);
	  } // End of if (Test_enable_arg...
	  TM_result = (ev_multi_int32)PASS;  // Initialize variable
	  ev_SiteInfo present_sites = EV_CURTP->GetActiveSites();
	  for (active_site = Site_loop.Start(); !Site_loop.Done(); active_site = Site_loop.Next()) {
	      if (Execute_sites_serially_arg[Globals.Column])
		  set_active_sites(active_site, __FILE__, __LINE__, "Execute_sites_serially");
	      //---- Run Microflow, if selected:
	      if (Test_enable_arg[Globals.Column][active_site] == DEFAULT_EXECUTION
		  || Test_enable_arg[Globals.Column][active_site] == ON_FAIL_ONLY_EXECUTION
		  || Test_enable_arg[Globals.Column][active_site] == UNCONDITIONAL_EXECUTION
		  || Test_enable_arg[Globals.Column][active_site] == FLOW_ONLY)
		  EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
	      if (Test_enable_arg[Globals.Column][active_site] != FLOW_ONLY) {
		  //----- Run pattern and/or set pin states, if selected:
		  Update_TM_result(&TM_result, Set_pin_states_if_selected(Preset_pattern_index_arg[Globals.Column], Override_pattern_fails_arg[Globals.Column], Preset_pins_high_arg[Globals.Column], Preset_pins_low_arg[Globals.Column], "TIVIARest_setup", Globals.Column, __FILE__, __LINE__));
		  //---- Run MicroFlow, if selected:
		  if (Test_enable_arg[Globals.Column][active_site] == FLOW_AFTER_PRESET
		      || Test_enable_arg[Globals.Column][active_site] == FLOW_AFTER_SETUP)
		      EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
		  //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& START ACTUAL TEST:
		  //----- Load global variables for TIVIARest_meas function call:
		  Globals.force_I1              = FORCE_CURRENT_VALUE1;  
		  Globals.force_I2              = FORCE_CURRENT_VALUE2;
		  Globals.Make_before_break     = Make_before_break_relays_arg[Globals.Column];
		  Globals.Restore_connections   = Restore_pin_connections_arg[Globals.Column];
		  Globals.Force_Pin =  Force_Current_Pin_arg[Globals.Column];
		  //Globals.meas_delay     = Measurement_delay_arg[Globals.Column];
		  Globals.Averages = Measurement_averages_arg[Globals.Column];
		  ev_multi_float      Voltage_meas[2], Force_Voltage_meas[2];
		  //tr_float_t  Voltage_meas[2], Force_Voltage_meas[2];
		  evc_Pgid Current_pin = EVt_next_pin (Force_Current_Pin_arg[Globals.Column],0);
		  evc_Pgid Voltage_pin = EVt_next_pin (Test_Voltage_Pin_arg[Globals.Column],0);
		  ev_multi_float resistance_arg = (ev_multi_float)TR_NO_FLOAT;//  0.0;//(ev_multi_float)TR_NO_FLOAT;
		  //############## Perform actual test...
		  ev_multi_boolean column_result, site_status;
		  ev_SiteIterator     EVs_ActiveIter(&EV_CURTP->GetActiveSites());
		  ev_SiteInfo         current_sites = EV_CURTP->GetActiveSites();
		  //Force current on Force_Current_pin using cpmu(or pmu)
		  for (ev_SiteNumber EVs_site = EVs_ActiveIter.Start(); !EVs_ActiveIter.Done(); EVs_site = EVs_ActiveIter.Next()) {
		      site_status = TRUE;
		      for (int index= 0; index < 2;index++){
			  Globals.force_I = index? Globals.force_I2: Globals.force_I1;
			  set_active_sites(EVs_site, __FILE__, __LINE__, "TIVIARest_setup");
			  //----- Set the PMU to Globals.force_I1:
			  disconnect_pins ( Force_Current_Pin_arg[Globals.Column], DCL, 0.0, __FILE__, __LINE__);
			  disconnect_pins ( Test_Voltage_Pin_arg[Globals.Column], DCL, 0.0, __FILE__, __LINE__);
			  current_pmu(Force_Current_Pin_arg[Globals.Column], Globals.force_I, Globals.force_I[EVs_site],Globals.meas_range, CLAMP_VOLTAGE_LOWER, CLAMP_VOLTAGE_HIGHER,APPLY, 500e-6, "TIVIARest_setup", __FILE__, __LINE__);
			  Voltage_meas[index] = measure_voltage_ppmu(Test_Voltage_Pin_arg[Globals.Column], Globals.meas_range, Globals.Averages, Globals.meas_delay,"TIVIARest_setup", __FILE__, __LINE__);
			  
			  column_result = test_voltage_pmu(Force_Current_Pin_arg[Globals.Column], 0.0,0.0, Globals.meas_range, Globals.Averages,Globals.meas_delay, Globals.Restore_connections ? (Globals.Make_before_break ? RSEQ_SWAP : RSEQ_SWAP_FROM) : RSEQ,  EV_DONT_CARE, Globals.Column * 10000 + 1, __FILE__, __LINE__);
			  EVe_BaseEtic::ResultFloat(Force_Current_Pin_arg[Globals.Column],Force_Voltage_meas[index]);
			  EVt_per_pin_data(Per_pin_measurements_arg, Globals.Column);
			  current_pmu(Force_Current_Pin_arg[Globals.Column], (ev_multi_float)0.0, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, REMOVE, 0e-6, "TIVIARest_setup", __FILE__, __LINE__);
		      }//End of voltage measurement with one force current value for one site...
		      if ( (Voltage_meas[0][EVs_site] > 1.6 ||Voltage_meas[1][EVs_site] > 1.6) && EVt_CONNECTED_TO_TESTER ){// indicates a open circuit or Resistance  beyond the measuring range...higher limit
			//  EVt_column_error("Resistance value  is  beyond the higher limit of this test method. Check if an open circuit exists", Globals.Column, __FILE__, __LINE__);
			  resistance_arg[EVs_site] = 1500.0;
			  site_status = FALSE;
			  Measured_Resistance_arg[Globals.Column] =  resistance_arg;
			  continue;
		      }// break the loop since the resistance is not within the range// check if there is an open circui
		      else if ((Voltage_meas[0][EVs_site] <= 0.0 || Voltage_meas[1][EVs_site] <= 0.0)  && EVt_CONNECTED_TO_TESTER) {
			//  EVt_column_error("Either the Resistance value is below the lower Resistance limit of this test method or test voltage pin is shorted ", Globals.Column, __FILE__, __LINE__);
			  resistance_arg[EVs_site] = 0.0;
			  site_status = FALSE;
			  Measured_Resistance_arg[Globals.Column] =  resistance_arg;
			  continue;
		      } 
		      //Begin  Resistance evaluation
		      if (EVt_CONNECTED_TO_TESTER && site_status) { 
			  resistance_arg[EVs_site] = (EVt_ABS(Voltage_meas[0][EVs_site]) - EVt_ABS(Voltage_meas[1][EVs_site]))/(EVt_ABS(Globals.force_I1[EVs_site]) -  EVt_ABS(Globals.force_I2[EVs_site]));
		      }
		      else if (!EVt_CONNECTED_TO_TESTER)
			  resistance_arg[EVs_site] = 1500.0 ;
		      Measured_Resistance_arg[Globals.Column] = resistance_arg;
		      //Now direct the values to the datavaiwer
		      if( evc_RunTime::GetDatalogState() == EVC_DATALOG_ON) {
			  fflush(stdout);
			  fprintf(stdout,"\n\tSite\tForce_I Pin\tForce I1\tForce I2\tTest_V Pin\tMeasure V1\tMeasure V2\tComputed Res\n");
			  fflush(stdout);
			  fprintf(stdout,"-----------------------------------------------------------------------------------------------------------------------------------------\n");
			  fflush(stdout);
			  fprintf(stdout,"\t%d\t%8s\t%fA\t%fA\t%8s\t%fV\t%fV\t%fOhms\n",EVs_site,((EV_Pgid)Current_pin).GetExprString(), Globals.force_I1[EVs_site], Globals.force_I2[EVs_site] ,((EV_Pgid)Voltage_pin).GetExprString(),Voltage_meas[0][EVs_site],Voltage_meas[1][EVs_site],Measured_Resistance_arg[Globals.Column][EVs_site]);
			  fflush(stdout);
			  fprintf(stdout,"-----------------------------------------------------------------------------------------------------------------------------------------\n");
		      }

		      // Send data to testware
		      TWPDLVIAData( (char*)TW_variable_arg[Globals.Column].getSafeString(), Measured_Resistance_arg[Globals.Column][EVs_site], "Ohm", EVs_site );

		  } // End of for (EVs_site...

		  
		  // if (!Globals.using_PMU) { // Use PPMU
		  //---- Re-activate sites:
		  set_active_sites(current_sites, __FILE__, __LINE__, "TIVIARest_reset");
		  //                } // End of PMU measurement
		  //----- Breakpoint if used:
		  EVt_breakpoint(BIT_2, "after pin test", Globals.Column);
		  if (tr_sp->reset_flag != EVs_RUN_MODE) {
		      TM_pre_return(&TM_result, NO_TEST);
		      continue;
		  }
		  //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&& END ACTUAL TEST.
		  
		  //---- Run MicroFlow, if selected:
		  if (Test_enable_arg[Globals.Column][active_site] == FLOW_AFTER_MEASUREMENT)
		      EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
		  //############## Log results, if selected...
		  if ((Execute_sites_serially_arg[Globals.Column] && active_site == EV_CURTP->GetDisplayableSite() || !Execute_sites_serially_arg[Globals.Column]) && EVt_log_this_column(Globals.Column, __FILE__, __LINE__)) {
		      /*                    if (!log_object_initialized) {
					    for (int column = 0; column < number_of_columns; column++) {
					    limit_low[column] = Low_limit_arg[column][active_site];
					    limit_high[column] = High_limit_arg[column][active_site];
					  }
					  if (!EVt_initialize_log_object(limit_low, limit_high, 1, "Measured Pin Voltages", __FILE__, __LINE__, "", "V")) {
					  delete[] limit_low;
					  delete[] limit_high;
					  TM_pre_return(&TM_result, PARAM_FAIL);
					  continue;
					  }
					  log_object_initialized = TRUE;
					  }
					  if (!EVt_log_data(Globals.Column, TIVIARest_meas, __FILE__, __LINE__)) {
					  Update_TM_result(&TM_result, PARAM_FAIL);
					  continue;
					  }*/
		}
		  //############## Perform characterization, if selected...
		  if ((Characterization_enable_arg[Globals.Column] || Characterization_enable_1_arg[Globals.Column]
		       || Characterization_enable_2_arg[Globals.Column] || Characterization_enable_3_arg[Globals.Column]
		       || Characterization_enable_4_arg[Globals.Column]) && !EVt_characterization(
												  Characterization_enable_arg[Globals.Column], BINARY, Micro_flow_control_arg[Globals.Column], NULL,
												  Characterization_enable_1_arg[Globals.Column], BINARY, Micro_flow_control_1_arg[Globals.Column], NULL,
												  Characterization_enable_2_arg[Globals.Column], BINARY, Micro_flow_control_2_arg[Globals.Column], NULL,
												  Characterization_enable_3_arg[Globals.Column], BINARY, Micro_flow_control_3_arg[Globals.Column], NULL,
												  Characterization_enable_4_arg[Globals.Column], BINARY, Micro_flow_control_4_arg[Globals.Column], NULL,
												  EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY, EVt_CHAR_PER_PIN_ONLY,
												  Globals.Column, TIVIARest_meas, "Resistance Measurement", "Ohm", __FILE__, __LINE__)) {
		      Update_TM_result(&TM_result, PARAM_FAIL);
		      continue;
		  }
		  //----- Reset the PPMU://Test Voltage Pin
		  voltage_ppmu(Test_Voltage_Pin_arg[Globals.Column], _NC_, TR_NO_FLOAT,REMOVE, 0.1e-3, "TIVIARest_reset", __FILE__, __LINE__);
		  //---- Run MicroFlow, if selected:
		  if (Test_enable_arg[Globals.Column][active_site] == FLOW_AT_END)
		      EV_execute_micro_flow(&TM_result, Micro_flow_sequence_arg[Globals.Column], Globals.Column, "tm_rslt:", __FILE__, __LINE__);
	      } // End of if (Test_enable_arg...
	      if (!Execute_sites_serially_arg[Globals.Column])
		  break;
	  } // Site loop
	  if (Execute_sites_serially_arg[Globals.Column])
	      set_active_sites(present_sites, __FILE__, __LINE__, "Reset sites");
      } // ColIter loop
      EVt_TM_conclusion();
      return(EVs_global_result);
} // End of TIVIARest::Execute


//############################################################## ParamCheck
//#  Parameter check function, to check integrity of user inputs.         #
//#########################################################################
boolean TIVIARest::ParamCheck() {
    TIVIARest_ARGUMENT_ARRAYS;
    EV_TMData ColIter(this, number_of_columns, Test_enable_arg, Test_Voltage_Pin_arg, Preset_pattern_index_arg,
		      Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
		      TM_VOLTAGE, "TIVIARest", __FILE__, __LINE__, Test_result_arg, NULL);
    for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
	// Need to check this, since we are always doing with pmu
	//----- Entry objects:
	if (EVt_No_PatSeq(Globals.Column, __FILE__, __LINE__)
	    //----- Check for correct pin types:
	    || EVt_incorrect_pin_type(Test_Voltage_Pin_arg[Globals.Column], EVt_DUT_PINS, "Test_Voltage_Pin", Globals.Column, __FILE__, __LINE__)
	    || EVt_incorrect_pin_type(Force_Current_Pin_arg[Globals.Column], EVt_DUT_PINS, "Force_Current_Pin", Globals.Column, __FILE__, __LINE__)
	    || EVt_incorrect_pin_type(Preset_pins_high_arg[Globals.Column], EVt_DUT_PINS, "Preset_pins_high", Globals.Column, __FILE__, __LINE__)
	    || EVt_incorrect_pin_type(Preset_pins_low_arg[Globals.Column], EVt_DUT_PINS, "Preset_pins_low", Globals.Column, __FILE__, __LINE__)
	    //----- Check Measurement_delay value:
	    || EVt_negative_meas_delay(Measurement_delay_arg[Globals.Column], Globals.Column, __FILE__, __LINE__)
	    //----- Check pattern indexes:
	    || EVt_invalid_pattern_index(FALSE, Globals.Column, __FILE__, __LINE__)
	    //----- Check Analysis argument:
	    || EVt_invalid_analysis_arguments(EVt_DUT_PINS, Globals.Column, __FILE__, __LINE__, SEARCH_FAIL))
	    //|| EVt_invalid_float_value(Simulator_measurement_arg[Globals.Column], "Simulator_measurement", EVt_pmu_voltage_constraint(Globals.using_PMU), 0, "Ohm", Force_Current_Pin_arg[Globals.Column], Globals.Column, __FILE__, __LINE__))
	    return(FALSE);
	//----- Check Measurement_averages argument:  
	if (Measurement_averages_arg[Globals.Column] < 1) {
	    EVt_column_error("Measurement_averages value must be a non-zero positive integer.", Globals.Column, __FILE__, __LINE__);     
	    Test_result_arg[Globals.Column] = PARAM_FAIL;
	    return(FALSE);
	}

	//Check that user specified single pins and not pingroups
	//----- Check for single pin groups:
	if (EVt_Is_Pin_group(Force_Current_Pin_arg[Globals.Column], -1, __FILE__, __LINE__)){
	    Test_result_arg[Globals.Column] = PARAM_FAIL;
	    return(FALSE);
	}
	if (EVt_Is_Pin_group(Test_Voltage_Pin_arg[Globals.Column], -1, __FILE__, __LINE__)){
	    Test_result_arg[Globals.Column] = PARAM_FAIL;
	    return(FALSE);
	}
	///End check for single pin
	//----- Check for correct pin types:
	// Force current pin and Test voltage pin must represent different test channels
	if (EVt_next_pin (Force_Current_Pin_arg[Globals.Column],0) == EVt_next_pin (Test_Voltage_Pin_arg[Globals.Column],0))
	{
	    EVt_column_error("Force Current pin and Test Voltage pin must represent different tester channels", Globals.Column, __FILE__, __LINE__);
	    Test_result_arg[Globals.Column] = PARAM_FAIL;
	    return(FALSE);
	} // End Pintype validation
    } // ColIter loop
    //----- Check Analysis argument across columns:
    if (EVt_invalid_device_tool_selection(__FILE__, __LINE__))
	return(FALSE);
    return(TRUE);
} // End of TIVIARest::ParamCheck

//############################################################### MakeReady
//#  This function is executed at load time.                              #
//#########################################################################
void TIVIARest::MakeReady(EVt_MethodStages stage) {
    TIVIARest_ARGUMENT_ARRAYS;
    if (stage == evm_BaseTestMethod::EVt_PRE_SETUP){
	EVt_initialize_output_args(number_of_columns, Test_result_arg, Measured_Resistance_arg);
        (void)TIVIARest::ParamCheck();
    }
    else if (stage == evm_BaseTestMethod::EVt_POST_ON_LOAD) {
	EV_TMData ColIter(this, number_of_columns, Test_enable_arg,Test_Voltage_Pin_arg, Preset_pattern_index_arg,
			  Analysis_pins_arg, Log_enable_arg, Simulate_results_arg, Characterization_pins_arg, Independent_axis_arg, Characterization_pins_1_arg, Independent_axis_1_arg, Characterization_pins_2_arg, Independent_axis_2_arg, Characterization_pins_3_arg, Independent_axis_3_arg, Characterization_pins_4_arg, Independent_axis_4_arg,
			  TM_VOLTAGE, "TIVIARest", __FILE__, __LINE__, Test_result_arg, NULL);
        for (Globals.Column = ColIter.Start(); !ColIter.Done(); Globals.Column = ColIter.Next()) {
            if (tr_sp->reset_flag != EVs_RUN_MODE)
                break;
	    evc_RunTime::VerifyPinGroup(Test_Voltage_Pin_arg[Globals.Column]);
	    evc_RunTime::VerifyPinGroup(Force_Current_Pin_arg[Globals.Column]);
            if (Levels_setup_arg[Globals.Column] != NULL)
                ev_RunTime.ExecuteColumnSetup(Globals.Column, Levels_setup_arg[Globals.Column]);
        }
    }
} // End of TIVIARest::MakeReady

//############################################################# CompileDate
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#########################################################################
const char* TIVIARest::CompileDate() {
    return(__DATE__ " " __TIME__);
} // End of TIVIARest::CompileDate
