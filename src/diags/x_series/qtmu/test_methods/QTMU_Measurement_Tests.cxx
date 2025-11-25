//******************************************************************************
//
//  Module : QTMU_Measurement_Tests.cxx
//  Purpose: Source file for QTMU_Measurement_Tests
//
//*****************************************************************************

//******************************************************************************
// Originated as the second half of:
//    /vobs/cx_test_programs/Maintenance/QtmuChecker/QtmuCk.cpp
// version
//    /main/Integration.3183/R14.3.0_integration/1
// History
//   12 May 2011 vkurkchi            SPR 135014
//                                   test_method to testscape conversion.
//   11 Apr 2011 Armen Khachatryan   SPR 133560
//                                   Converted from DiagCriteria to tester->DLog().
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "QtmuCk.h"
#include "QtmuDutIOTest.h"
#include "myassert.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

// Test variables that contain values from xml file.
static bool Enable_Filter_Performance_Test = true;
static bool Enable_Trigger_Func_test = true;
static bool Enable_Fall_Time_Test = true;
static bool Enable_Hysteresis_Test = true;
static bool Enable_Pulse_Width_Test = true;
static bool Enable_Delay_Test = true;
static bool Enable_Frequency_Test = true;
static bool Enable_Period_Test = true;
static bool Enable_Duty_Cycle_Test = true;
static bool Enable_Start_ECL_Delay_Test = true;
static bool Enable_Stop_ECL_Delay_Test = true;
static bool Enable_Period_Muxed_Mode_Test = false;
static bool Enable_Duty_Cycle_Muxed_Mode_Test = false;
static bool Enable_Streaming_TED_Muxed_Mode_Test = false;

// Test variables initialization
void loadQtmuMeasurementTestsParams(){
    if(tester->GParmExists("Enable_Filter_Performance_Test"))
       Enable_Filter_Performance_Test = tester->GetGParmBool("Enable_Filter_Performance_Test");

    if(tester->GParmExists("Enable_Trigger_Func_test"))
       Enable_Trigger_Func_test = tester->GetGParmBool("Enable_Trigger_Func_test");

    if(tester->GParmExists("Enable_Fall_Time_Test"))
       Enable_Fall_Time_Test = tester->GetGParmBool("Enable_Fall_Time_Test");

    if(tester->GParmExists("Enable_Hysteresis_Test"))
       Enable_Hysteresis_Test = tester->GetGParmBool("Enable_Hysteresis_Test");

    if(tester->GParmExists("Enable_Pulse_Width_Test"))
       Enable_Pulse_Width_Test = tester->GetGParmBool("Enable_Pulse_Width_Test");

    if(tester->GParmExists("Enable_Delay_Test"))
       Enable_Delay_Test = tester->GetGParmBool("Enable_Delay_Test");

    if(tester->GParmExists("Enable_Frequency_Test"))
       Enable_Frequency_Test = tester->GetGParmBool("Enable_Frequency_Test");

    if(tester->GParmExists("Enable_Period_Test"))
       Enable_Period_Test = tester->GetGParmBool("Enable_Period_Test");

    if(tester->GParmExists("Enable_Duty_Cycle_Test"))
       Enable_Duty_Cycle_Test = tester->GetGParmBool("Enable_Duty_Cycle_Test");

    if(tester->GParmExists("Enable_Start_ECL_Delay_Test"))
       Enable_Start_ECL_Delay_Test = tester->GetGParmBool("Enable_Start_ECL_Delay_Test");

    if(tester->GParmExists("Enable_Stop_ECL_Delay_Test"))
       Enable_Stop_ECL_Delay_Test = tester->GetGParmBool("Enable_Stop_ECL_Delay_Test");

    if(tester->GParmExists("Enable_Period_Muxed_Mode_Test"))
       Enable_Period_Muxed_Mode_Test = tester->GetGParmBool("Enable_Period_Muxed_Mode_Test");

    if(tester->GParmExists("Enable_Duty_Cycle_Muxed_Mode_Test"))
       Enable_Duty_Cycle_Muxed_Mode_Test = tester->GetGParmBool("Enable_Duty_Cycle_Muxed_Mode_Test");

    if(tester->GParmExists("Enable_Streaming_TED_Muxed_Mode_Test"))
       Enable_Streaming_TED_Muxed_Mode_Test = tester->GetGParmBool("Enable_Streaming_TED_Muxed_Mode_Test");
}


//------------------------------------------------------------------------------
// CCV_STATE QtmuMeasurementTests(UINT Slot)
//------------------------------------------------------------------------------
CCV_STATE QtmuMeasurementTests(UINT Slot){
  tester->DLogTestTitle("qtmu_ck: Measurement_Tests");
  bool overall_result = true;

  char msg[512];

  loadQtmuMeasurementTestsParams();

  TESTHEAD_SLOT_TYPE this_type = StiIDriver::GetBoardType(Slot);
  if (this_type != TH_SLOT_QTMU)
  {
    sprintf(msg, "Slot %d is not a Qtmu", Slot);
    tester->DLog(0, msg, this_type, TH_SLOT_QTMU, TH_SLOT_QTMU, U_INT, "", Slot, TR_NO_INT);
    //This Dlog will fail allways, but it is more informative then DLogFailMessage. It
    //prints this_type and TH_SLOT_QTMU values also.
//    return CCV_ABORTED;
  }
  else
  { // Slot is QTMU

    if (Enable_Filter_Performance_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_FilterPerformanceTest(Slot);

    if (Enable_Trigger_Func_test && (!RESET_PUSHED))
      overall_result &= Qtmuck_TriggerFuncTest(Slot);

    if (Enable_Fall_Time_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_FallTimeTest(Slot);

    if (Enable_Hysteresis_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_HysteresisTest(Slot);

    if (Enable_Pulse_Width_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_PulseWidthTest(Slot);

    if (Enable_Delay_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_DelayTest(Slot);

    if (Enable_Frequency_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_FrequencyTest(Slot);

    if (Enable_Period_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_PeriodTest(Slot);

    if (Enable_Duty_Cycle_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_DutyCycleTest(Slot);

	// SPR 119846:  Streaming TED test & Freq Mux Mode test have been moved to
	// QTMP_Tests.cxx.

    if (Enable_Period_Muxed_Mode_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_PeriodMuxedModeTest(Slot);

    if (Enable_Duty_Cycle_Muxed_Mode_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_DutyCycleMuxedModeTest(Slot);

    if (Enable_Streaming_TED_Muxed_Mode_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_StreamingTEDMuxedModeTest(Slot);

    if (Enable_Start_ECL_Delay_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_StartECLDelayTest(Slot);

    if (Enable_Stop_ECL_Delay_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_StopECLDelayTest(Slot);

  } // end Slot is QTMU

  if (RESET_PUSHED) {
     return CCV_NOT_RUN;
  }
  else {
    return overall_result ? CCV_PASSED : CCV_FAILED;
  }
}


//------------------------------------------------------------------------------
// bool Qtmuck_DatalogMeasureResults()
//   Datalog all of the results from one Qtmu->Start()
//------------------------------------------------------------------------------
bool Qtmuck_DatalogMeasureResults(
  const char      *testName,
  const char       chanMode[512],
  int              testID,
  int              slot,
  int              channel,
  STI_UNITS        datalog_units,
  bool             done,
  double           p_measured_value[],
  int              expected_measurements,
  int              actual_measurements,
  double           t_min,
  double           t_max,
  double           t_tgt,
  bool             first_measurement_always_zero)
{
  char msg[512];

  if (RESET_PUSHED)
    return false;

  if (p_measured_value == NULL)
    actual_measurements = 0;

  bool mode_pass = true;

  sprintf(msg, "%s - %s", chanMode,
    "Measurement count");
  mode_pass &= tester->DLog(testID, msg, actual_measurements,
                            expected_measurements,
                            expected_measurements,
                            U_INT, "", slot, channel);

  if (actual_measurements > 0)
  { // Got at least one measurement

    // Datalogging in percent?
    if (datalog_units == U_PERCENT)
    {
      t_min *= 100.0;
      t_max *= 100.0;
      t_tgt *= 100.0;
	  // SPR 122011 -- the driver now multiplies duty cycle % measured values
	  // by 100, so we don't need to do it again here.
    }

    int measNum = 0;
    if (expected_measurements > 1)
      sprintf(msg, "%s - %s %d of %d", chanMode,
        testName, measNum+1, expected_measurements);
    else
      sprintf(msg, "%s - %s", chanMode, testName);

    if (first_measurement_always_zero)
    {
      if (!EVt_CONNECTED_TO_TESTER)
        p_measured_value[measNum] = 0.0;

      testID += 1000;
      mode_pass &= tester->DLog(testID, msg, p_measured_value[measNum],
                                t_min - t_tgt,
                                t_max - t_tgt,
                                datalog_units, "", slot, channel);
      measNum++;
    }

    // All the rest of the measurements have the same testID (and the same pass/fail limits)

    testID += 1000;
    for (; measNum < actual_measurements; measNum++)
    {

      if (!EVt_CONNECTED_TO_TESTER)
        p_measured_value[measNum] = t_tgt;

      if (expected_measurements > 1) {
		// SPR 123727:  Don't display the edge num (measurement #) in the
		// comment, unless you also set a new testID for each measurement.
		// The large number of unique comment strings will screw up
		// Examinator.
		sprintf(msg, "%s - %s", chanMode, testName);
	  }
      else {
        sprintf(msg, "%s - %s", chanMode, testName);
	  }

      if (RESET_PUSHED)
        break;

      mode_pass &= tester->DLog(testID, msg, p_measured_value[measNum],
                                t_min, t_max , datalog_units, "", slot, channel);

    } // end for (measNum)

  } // end got at least one measurement


  if (p_measured_value)
    delete [] p_measured_value;

  return mode_pass;

} // end Qtmuck_DatalogMeasureResults()


//------------------------------------------------------------------------------
// Qtmuck_FilterPerformanceTest
//------------------------------------------------------------------------------
bool Qtmuck_FilterPerformanceTest(UINT slot)
{
  eQtmuFilter filter;
  eQtmuPath path = IndirectPath;

  const char *testName = "Rise Time";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_FILTER_PERFORMANCE_VOL;
  double vohVal =
    QTMU_CHECKER_FILTER_PERFORMANCE_VOH;
  double hystVal =
    QTMU_CHECKER_INDIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min_limits[Filter10MHz+1] =
  { QTMU_CHECKER_MIN_FILTER_PERFORMANCE_100KHZ,
    QTMU_CHECKER_MIN_FILTER_PERFORMANCE_1MHZ,
    QTMU_CHECKER_MIN_FILTER_PERFORMANCE_10MHZ
  };

  double t_max_limits[Filter10MHz+1] =
  { QTMU_CHECKER_MAX_FILTER_PERFORMANCE_100KHZ,
    QTMU_CHECKER_MAX_FILTER_PERFORMANCE_1MHZ,
    QTMU_CHECKER_MAX_FILTER_PERFORMANCE_10MHZ
  };

  double t_tgt_limits[Filter10MHz+1] =
  { QTMU_CHECKER_TGT_FILTER_PERFORMANCE_100KHZ,
    QTMU_CHECKER_TGT_FILTER_PERFORMANCE_1MHZ,
    QTMU_CHECKER_TGT_FILTER_PERFORMANCE_10MHZ
  };

  QtmuRiseParameters RiseParameters;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
#if 0
  const int num_Events = 1;
#endif

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  QtmuInitialize(slot);

  // For repeatability, tell the driver not to use the cal tables (if any)
  // and run the checker with nominal cal factors.  The cal state gets
  // restored when restore_qtmu_cal_state() is called during the reset and/or
  // powerdown flow(s).
  QtmuBoard* qtmuBoard = QtmuGetBoard(slot);
  qtmuBoard->SetCalibrated(CCV_NOT_RUN);

  tester->DLogTestSubtitle("qtmu_ck: Filter performance test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  RiseParameters.Samples = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  for (filter = Filter100KHz; filter <= Filter10MHz; filter++)
  {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {
	  // SPR 123727:  Odd channels have slightly different characteristics
	  // than even channels, probably due to differences in offset voltage or
	  // extra capacitance.  Give them different test ID's, so the
	  // distributions will look decent during Cpk analysis.  Here we are
	  // concerned about actual channels (of which there are 4 on a QTMU), as
	  // opposed to signal inputs, of which there are 12.
	  int oddChannel = (((channel-1)/2) % 2);
      int testID = 100000*filter + 10000*oddChannel;

      sprintf(testChan, "%s - %s",
        qtmu_channel_names[channel],
        qtmu_filter_names[filter]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Only one measurement mode
      {
        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetRiseMode(slot, channel, &RiseParameters);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
        //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min_limits[filter],
            /* double           t_max                 */ t_max_limits[filter],
            /* double           t_tgt                 */ t_tgt_limits[filter],
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        // Loop on fail (or pass), if enabled via Opvar.
        BEGIN_FILTER_DEBUG_LOOP(overall_pass, filter)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

          // Wait a while to make sure the measurement has completed
          //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_FILTER_DEBUG_LOOP;

      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

  } // end for (filter)

  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_FilterPerformanceTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_TriggerFuncTest
// SPR 125037:  Qtmuck_TriggerFuncTest Changed to Trigger Functionality Test,
// since the rise time measurements are redundant tests.
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_TriggerFuncTest(UINT slot)
{
  eQtmuFilter filter = Filter10MHz;
  eQtmuPath path = IndirectPath;

  const char *testName = "Trigger";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_RISE_TIME_VOL;
  double vohVal =
    QTMU_CHECKER_RISE_TIME_VOH;
  double hystVal =
    QTMU_CHECKER_INDIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min = QTMU_CHECKER_TRIG_FUNC_MIN_RISE_TIME;

  double t_max = QTMU_CHECKER_TRIG_FUNC_MAX_RISE_TIME;

  double t_tgt = (t_min + t_max)/2.0;

  const int num_MeasurementModes =
    QTMU_CHECKER_RISE_TIME_ARMING_MODES;
#if QTMU_CHECKER_RISE_TIME_ARMING_MODES == 3
  const char *meas_msg[num_MeasurementModes] = {
    " Arm on CPU", " Arm on Stop", " Arm on Start Delayed" };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuRiseParameters RiseParameters;

  QtmuArmParameters ArmParameters[num_MeasurementModes];

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples =
    QTMU_CHECKER_RISE_TIME_SAMPLES;
#if 0
  const int num_Events = 1;
#endif

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Trigger Function test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  RiseParameters.Samples = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters[0].ArmingMode = ArmImmediate;
  ArmParameters[0].TimeDelay  = 0.0;
  ArmParameters[0].EventDelay = 0;
  // Self arm on Stop
  ArmParameters[1].ArmingMode = ArmSelf;
  ArmParameters[1].ArmingParameters.ArmSelfParameters.ArmingEdge = FallingEdge;
  ArmParameters[1].ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStop;
  ArmParameters[1].TimeDelay  = 0.0;
  ArmParameters[1].EventDelay = 0;
  // Self arm on Start w/Delay
  ArmParameters[2].ArmingMode = ArmSelf;
  ArmParameters[2].ArmingParameters.ArmSelfParameters.ArmingEdge = RisingEdge;
  ArmParameters[2].ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStart;
  ArmParameters[2].TimeDelay  = 0.75 * periodVal;
  ArmParameters[2].EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  filter = Filter10MHz; 
  {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      sprintf(testChan, "%s - %s",
        qtmu_channel_names[channel],
        qtmu_filter_names[filter]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID =  10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetRiseMode(slot, channel, &RiseParameters);
        qtmu->SetArmMode(slot, channel, &ArmParameters[MeasurementMode]);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
        //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        // Loop on fail (or pass), if enabled via Opvar.
        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

          //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;

      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

  } // end for (filter)

  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_TriggerFuncTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_FallTimeTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_FallTimeTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Fall Time";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_FALL_TIME_VOL;
  double vohVal =
    QTMU_CHECKER_FALL_TIME_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min = 0.5E-09;

#if 0
  double t_max = QTMU_CHECKER_MAX_FALL_TIME;
#else
  double t_max = 12.0e-9;
#endif

  double t_tgt = (t_min + t_max)/2.0;

  QtmuFallParameters FallParameters;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples =
    QTMU_CHECKER_RISE_TIME_SAMPLES;
#if 0
  const int num_Events = 1;
#endif

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Fall time measurement test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  FallParameters.Samples = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {
      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Only one measurement mode
      {

        sprintf(chanMode, "%s", testChan);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetFallMode(slot, channel, &FallParameters);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
        //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

		// SPR 123727:  Odd channels have slightly different characteristics
		// than even channels, probably due to differences in offset voltage
		// or extra capacitance.  Give them different test ID's, so the
		// distributions will look decent during Cpk analysis.  Here we are
		// concerned about actual channels (of which there are 4 on a QTMU),
		// as opposed to signal inputs, of which there are 12.
		int testID = (((channel-1)/2) % 2) * 10000;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

          // Wait a while to make sure the measurement has completed
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;

      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

  } // end DirectPath, no filters

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_FallTimeTest()



// This test never worked very well.  It is good at measuring comparator
// threshold voltage, but lousy at measuring hysteresis.
#if 0
bool Qtmuck_HysteresisTest2(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int num_measurements;
   double filtered_rise_time;
   unsigned int *event_count;
   double *measured_value;
   char msg[512];
   bool done;
   bool all_pass = true;
   bool debug = true;
   bool option = true;
   bool option_loop = true;
   const bool first_measurement_always_zero = false;
   double h;   // hysteresis iterator
   const double h_min = 0.000;  // 0 is not a legal hyst value ??
   const double h_max = 0.100;
   const double vol_level = 0.50;
   const double voh_level = 1.25;
   const int arrr = 15;
   double filterarry[arrr];
   int i;
   double t_previous;
   const double Vth_resolution   = 0.001726;  // Threshold DAC resolution, volts
   const double Vhyst_resolution = 0.000063;  // Hyst DAC resolution, volts

   tester->DLogTestSubtitle("qtmu_ck: Hysteresis measurement test");

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

   //ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.ArmingMode = ArmTriggerPath;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

   RiseParameters.Samples = 1;
   Qtmuck_ForceAllTests();
   QtmuDcv_StopSelfTestWaveform(slot);
   // TODO:  Also need to test the trigger input hysteresis.  This will
   // probably need to be done by reading the comparator output state directly
   // (e.g. TUCHSTAT0) or indirectly (e.g. reading of TMU measurement complete
   // status), and not via a rise time measurement.
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
   //for (channel = QTMU_TRIGGER1; channel <= QTMU_TRIGGER4;
   //     channel++) { // }
      // Set the measurement mode
      qtmu->SetRiseMode(slot, signalMap[channel], &RiseParameters);
      qtmu->SetArmMode(slot, signalMap[channel], &ArmParameters);

      // Hysteresis test is performed only with the 100KHz filtered input.
      filter = Filter100KHz;
      // Only perform this test on channels that (so far) have connectivity
      if (FilteredPathConnectivity[channel][IndirectPath][filter]
          || ForceAll) {

         bool pass = true;
         // Connect the channel's indirect path
         QtmuDcv_ConnectFilterPath(slot, signalMap[channel], filter, IndirectPath);
         if (isQtmuTriggerInput(channel)) {
            STISTATUS rval = qtmu->ConnectDirectPath(slot,
                  triggerMap[channel], filter, -2.5, +2.5);
         }

         // Connect Qtmu and OVI channel to backplane
         g_pmu->gate_off(g_slot, g_pmuChan2);
         g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
         g_pmu->close_local_ground_sense(g_slot);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
         QtmuDcv_ConnectCalbusToBackplane(slot);

         // Set the OVI to 0 before switching the selftest connections
         g_pmu->force(g_slot, g_pmuChan2,
                      0.0,16.0, 
                      QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
                      DcvPmu::ForceVoltage);
//         g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

         // Connect the qtmu channel to the calbus
         QtmuDcv_ConnectCalBusRelay(slot, channel);
 //EVt_delay((2 * QTMU_RELAY_DELAY * 1.0E-6),
            //"QTMU Relay Dly", __FILE__, __LINE__);
         tester->Wait(2 * QTMU_RELAY_DELAY * 1.0E-6);
         if (isQtmuTriggerInput(channel)) {
            qtmu->SetTriggerECLDelay(slot, channel, 0);
         }
         else {
            QtmuDcv_SetECLDelay(slot, signalMap[channel],
                  TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);
         }

         // This loop tests VOL hysteresis
         // TODO:  this loop is unnecessary ?
         //for (int comparator=COMP_VOL; comparator<=COMP_VOH; comparator++) { // }
         {


            // Hold OVI voltage at 1.0 while sweeping (searching) the
            // comparator(s).
            g_pmu->force(g_slot, g_pmuChan2,
                         1.0,16.0, 
                         0.050,1.0,
                         DcvPmu::ForceVoltage);
//            g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
            // It should be possible to search both comparators in parallel,
            // although it may couple noise from one to the other.  These
            // four variables keep track of the observed comparator switching
            // threshold, and the probabilistic distribution at that
            // threshold.
            double best_volDist = 0.0;
            double best_vohDist = 0.0;
            double best_volVth  = 0.0;
            double best_vohVth  = 0.0;
            //for (double v=0.0; v<0.5; v += .001) { // }
            for (double v= 0.850; v<0.940; v += Vth_resolution * 1) {
               if (isQtmuTriggerInput(channel)) {
                  // Set VOL and VOH out of the way when testing trigger.
                  qtmu->SetVol(slot, signalMap[channel], 0.0);
                  qtmu->SetVoh(slot, signalMap[channel], 0.0);
                  qtmu->SetVtrig(slot, channel, v);
               }
               else {
                  qtmu->SetVol(slot, channel, v);
                  qtmu->SetVoh(slot, channel, v);
               }
               // We want minimum hysteresis while searching for the
               // comparator threshold, so we can observe oscillation on the
               // comparator output.
               // TODO:  0.0 is not necessarily the minimum.  The hyst DAC may
               // have an offset error.
               if (isQtmuTriggerInput(channel)) {
                  qtmu->SetVolHyst(slot, signalMap[channel], 0.0);
                  qtmu->SetVohHyst(slot, signalMap[channel], 0.0);
                  qtmu->SetTrigHyst(slot, channel, 0.0);
               }
               else {
                  qtmu->SetVolHyst(slot, channel, 0.0);
                  qtmu->SetVohHyst(slot, channel, 0.0);
               }

               // Apply the comparator threshold and hysteresis levels
               // associated with the specified channel
               QtmuDcv_StartQtmu(slot, signalMap[channel]);

               // Take 100 samples of the comparator output, and average them.
               // When the average is closest to 0.50, that is the threshold
               // (i.e. where Vth matches the OVI voltage).
               double volDist = 0.0;
               double vohDist = 0.0;
               const unsigned int numSamples = 50;
               for (int j=0; j<numSamples; j++) {
                  int volState, vohState;

                  volState = getComparatorStatus(slot, channel, COMP_VOL);
                  volDist += volState;
                  if (! isQtmuTriggerInput(channel)) {
                     vohState = getComparatorStatus(slot, channel, COMP_VOH);
                     vohDist += vohState;
                  }
                  // Wait between samples.  In addition to this CPU delay,
                  // there's also a ~~ 5 usec (?) delay for each bus read.
 //EVt_delay(200.0E-6, "Sampling delay", __FILE__, __LINE__);
                  tester->Wait(200.0E-6);

                  if (RESET_PUSHED)
                    break;
               }
               volDist = volDist / numSamples;
               vohDist = vohDist / numSamples;
               //printf("volDist=%f at v=%f input %d\n", volDist, v, channel);
               //printf("vohDist=%f at v=%f input %d\n", vohDist, v, channel);
               if (fabs(volDist-0.50) < fabs(best_volDist-0.50)) {
                  best_volDist = volDist;
                  best_volVth  = v;
                  tester->DLogTestMessage(0, "best volDist=%f at v=%f input %d", best_volDist,
                        best_volVth, channel);
               }
               if (! isQtmuTriggerInput(channel)) {
                  if (fabs(vohDist-0.50) < fabs(best_vohDist-0.50)) {
                     best_vohDist = vohDist;
                     best_vohVth  = v;
                     tester->DLogTestMessage(0, "best vohDist=%f at v=%f input %d", best_vohDist,
                           best_vohVth, channel);
                  }
               }

               if (RESET_PUSHED)
                 break;
            }    // for v=0.75 ...


            i = 0;  // i is index for the measurements array
            // hyst DAC resolution is ~~ 63uV / LSB, and hardware range is 0
            // to 258.1mV.  We don't test the LSBs, because the board is too
            // noisy, and the comparator hyst ckts aren't that sensitive.
            const double hyst_step = Vhyst_resolution * 256;   // volts
            for (h=h_min; h <= h_max; h += hyst_step) {
               // Set thresholds to the "trip point" discovered during the
               // previous step.  Then, sweep the hysteresis from 0 to max.
               if (isQtmuTriggerInput(channel)) {
                  qtmu->SetVtrig   (slot, channel, best_volVth);
                  qtmu->SetTrigHyst(slot, channel, h);
               }
               else {
                  qtmu->SetVol(slot, channel, best_volVth);
                  qtmu->SetVoh(slot, channel, best_vohVth);
                  qtmu->SetVolHyst(slot, channel, h);
                  qtmu->SetVohHyst(slot, channel, h);
               }

               // Apply the comparator threshold and hysteresis levels
               // associated with the specified channel
               QtmuDcv_StartQtmu(slot, signalMap[channel]);

               // Take 100 samples of the comparator output, and average them.
               // When the average is closest to 0.50, that is the threshold
               // (i.e. where Vth matches the OVI voltage).
               double volDist = 0.0;
               double vohDist = 0.0;
               const unsigned int numSamples = 20;
               for (int j=0; j<numSamples; j++) {
                  int volState, vohState;
                  volState = getComparatorStatus(slot, channel, COMP_VOL);
                  volDist += volState;
                  if (! isQtmuTriggerInput(channel)) {
                     vohState = getComparatorStatus(slot, channel, COMP_VOH);
                     vohDist += vohState;
                  }
 //EVt_delay(200.0E-6, "Sampling delay", __FILE__, __LINE__);
                  tester->Wait(200.0E-6);

                  if (RESET_PUSHED)
                    break;
               }
               volDist = volDist / numSamples;
               vohDist = vohDist / numSamples;
               //printf("volDist=%f at hyst=%f \n", volDist, h);
               //printf("vohDist=%f at hyst=%f \n", vohDist, h);

               {

                  for (int comparator=COMP_VOL; comparator<=COMP_VOH;
                        comparator++) {
                     double actual;

                     if (isQtmuTriggerInput(channel) && comparator == COMP_VOH) {
                        continue;
                     }

                     if (comparator==COMP_VOL) {
                        actual = volDist;
                     }
                     else {
                        actual = vohDist;
                     }
                     char buff[512];
                     sprintf(buff, " %s Prob dist, %s hyst = %g",
                        qtmu_channel_names[channel],
                        qtmu_comparator_names[comparator], h);
                     int testID = 500000+(comparator*100000)+(i*10000);
                     tester->DLog(testID,buff, actual,
                                  0.0, 1.0, U_NULL, "", slot, channel);
                  }   // for comparator
               }


               if (RESET_PUSHED)
                 break;
            }                   // for h


         }                   // for comparator

         // Disconnect the OVI
         g_pmu->force(g_slot, g_pmuChan2,
                      0.0,16.0, 
                      0.050,1.0,
                      DcvPmu::ForceVoltage);
//         g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
         g_pmu->gate_off(g_slot, g_pmuChan2);
         g_pmu->open_local_ground_sense(g_slot);
         g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
         g_pmu->disconnect_channel(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
         QtmuDcv_DisconnectCalbusFromBackplane(slot);

         QtmuDcv_StopSelfTestWaveform(slot);
         QtmuDcv_DisconnectPath(slot, signalMap[channel]);
         if (isQtmuTriggerInput(channel)) {
            QtmuDcv_DisconnectPath(slot, triggerMap[channel]);
         }
 //EVt_delay((QTMU_RELAY_DELAY * 1.0E-6),
            //"QTMU Relay Dly", __FILE__, __LINE__);
         tester->Wait(QTMU_RELAY_DELAY * 1.0E-6);
      }   // if connectivity
   }   // for channel


   return all_pass;
} // end Qtmuck_HysteresisTest2()
#endif


//-----------------------------------------------------------------------------
// Qtmuck_HysteresisTest
//-----------------------------------------------------------------------------
// Observe comparator outputs directly, instead of making a TMU measurement.
bool Qtmuck_HysteresisTest(UINT slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   int channel;
   //unsigned int num_measurements;
   //double filtered_rise_time;
   //unsigned int *event_count;
   //double *measured_value;
   //char msg[512];
   //bool done;
   bool all_pass = true;
   //bool debug = true;
   //bool option = true;
   //bool option_loop = true;
   //const bool first_measurement_always_zero = false;
   double h;   // hysteresis iterator
   const double h_min = 0.000;  // 0 is not a legal hyst value ??
   const double h_max = 0.100;
   //const double vol_level = 0.50;
   //const double voh_level = 1.25;
   //const int arrr = 15;
   //double filterarry[arrr];
   //int i;
   //double t_previous;
   //const double Vth_resolution   = 0.001726;  // Threshold DAC resolution, volts
   const double Vhyst_resolution = 0.000063;  // Hyst DAC resolution, volts

   tester->DLogTestSubtitle("qtmu_ck: Hysteresis measurement test");

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

   //ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.ArmingMode = ArmTriggerPath;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

   RiseParameters.Samples = 1;
   Qtmuck_ForceAllTests();
   QtmuDcv_StopSelfTestWaveform(slot);

   PhxXAdapterUtils::controlXAdapterCalRelays(slot, true);
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD;
        channel++) {
   //for (channel = QTMU_TRIGGER1; channel <= QTMU_TRIGGER4;
   //     channel++) { // }
      // Set the measurement mode
      qtmu->SetRiseMode(slot, signalMap[channel], &RiseParameters);
      qtmu->SetArmMode(slot, signalMap[channel], &ArmParameters);

      // Hysteresis test is performed only with the 100KHz filtered input.
      filter = Filter100KHz;
      // Only perform this test on channels that (so far) have connectivity
      if (FilteredPathConnectivity[channel][IndirectPath][filter]
          || ForceAll) {

         //bool pass = true;
         // Connect the channel's indirect path
         QtmuDcv_ConnectFilterPath(slot, signalMap[channel], filter, IndirectPath);
         if (isQtmuTriggerInput(channel)) {
            qtmu->ConnectDirectPath(slot,
                  triggerMap[channel], filter, -2.5, +2.5);
         }

         // Connect Qtmu and OVI channel to backplane
         g_pmu->gate_off(g_slot, g_pmuChan2);

         // Set the OVI to 0 before switching the selftest connections
         g_pmu->force(g_slot, g_pmuChan2,
                      0.0,16.0, 
                      QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
                      DcvPmu::ForceVoltage);
//         g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
         g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
         g_pmu->close_local_ground_sense(g_slot);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
         QtmuDcv_ConnectCalbusToBackplane(slot);
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

         // Connect the qtmu channel to the calbus
         QtmuDcv_ConnectCalBusRelay(slot, channel);
         //EVt_delay((2 * QTMU_RELAY_DELAY * 1.0E-6),
            //"QTMU Relay Dly", __FILE__, __LINE__);
         tester->Wait(2 * QTMU_RELAY_DELAY * 1.0E-6);
         if (isQtmuTriggerInput(channel)) {
            qtmu->SetTriggerECLDelay(slot, channel, 0);
         }
         else {
            QtmuDcv_SetECLDelay(slot, signalMap[channel],
                  TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);
         }

         // hyst DAC resolution is ~~ 63uV / LSB, and hardware range is 0
         // to 258.1mV.  We don't test the LSBs, because the board is too
         // noisy, and the comparator hyst ckts aren't that sensitive.
         const double hyst_step = Vhyst_resolution * 256;   // volts
         int i = 0;  // i counts the # of loop iterations
         for (h=h_min; h <= h_max; h += hyst_step, i++) {
               // Set thresholds to the "trip point" discovered during the
               // previous step.  Then, sweep the hysteresis from 0 to max.
               if (isQtmuTriggerInput(channel)) {
                  qtmu->SetTrigHyst(slot, channel, h);
               }
               else {
                  qtmu->SetVolHyst(slot, channel, h);
                  qtmu->SetVohHyst(slot, channel, h);
               }

            for (int comparator=COMP_VOL; comparator<=COMP_VOH; comparator++) {

               // Trigger inputs have only one comparator.
               if (isQtmuTriggerInput(channel) && comparator == COMP_VOL) {
                  continue;  
               }

               const char *seqName = "tmu_hyst_ck";
               const double oviLevel = 1.0;    // volts

               double Vrising, Vfalling;
               bool rval = false;
               int rising = 0;    // 1 == rising, 0 == falling
               setupOVISequence(slot, seqName, RANGE_INDIRECT_2_8V,
                  oviLevel, !rising );
               rval |= level_search(slot, channel, comparator, RANGE_INDIRECT_2_8V,
                  rising, oviLevel, false, oviLevel+0.5, oviLevel-0.5,
                  Vfalling, seqName);
               rising = 1;
               setupOVISequence(slot, seqName, RANGE_INDIRECT_2_8V,
                  oviLevel, !rising );
               rval |= level_search(slot, channel, comparator, RANGE_INDIRECT_2_8V,
                  rising, oviLevel, false, oviLevel+0.5, oviLevel-0.5,
                  Vrising, seqName);

               double hyst;
			   if (EVt_CONNECTED_TO_TESTER) {
				 hyst = Vrising - Vfalling;
			   }
			   else {
				 hyst = h;
			   }

               char buff[512];
               sprintf(buff, " %s %s hysteresis",
                  qtmu_channel_names[channel],
                  qtmu_comparator_names[comparator]);
               int testID = (comparator*10000)+(i*100000);
               tester->DLog(testID, buff, hyst,
                            h - 0.055,
                            h + 0.055,
                            U_V, "", slot, channel);



   #if 0
            // Loop on selected test point

            double Hysvolt = 0.0;
            bool VOH_Select = true;
            bool VOL_Select = true;
            all_pass &= pass;

   //*********************************************
   //THIS SECTION IS FOR TROUBLE SHOOTING
   //option (1) ^ Pass (1) = 0
   //option (0) ^ Pass (0) = 0
   //Debug = by default = False

            DiagOpVar var_dbg    ("DEBUG_LOOP",     EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
            DiagOpVar var_opt    ("TEST_OPTION",    EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
            DiagOpVar var_hyst   ("Hysteresis",     EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
            DiagOpVar var_VOHhyst("VOH_Hysteresis", EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
            DiagOpVar var_VOLhyst("VOL_Hysteresis", EXPR_BOOLEAN,  FALSE, __FILE__, __LINE__);
            debug      = var_dbg.Boolean();
            option     = var_opt.Boolean();
            Hysvolt    = var_hyst.Real();
            VOH_Select = var_VOHhyst.Boolean();
            VOL_Select = var_VOLhyst.Boolean();

            option_loop = option ^ pass;
            if (!option_loop) {
               while (debug) {
                  if (VOH_Select) {
                     qtmu->SetVol(slot, channel, vol_level);
                     qtmu->SetVolHyst(slot, channel, 0.1);
                     qtmu->SetVoh(slot, channel, voh_level);
                     qtmu->SetVohHyst(slot, channel, Hysvolt);
 //EVt_delay(0.1, "Debug VOH", __FILE__, __LINE__);
                     tester->Wait(0.1);
                  }
                  if (VOL_Select) {
                     qtmu->SetVol(slot, channel, vol_level);
                     qtmu->SetVolHyst(slot, channel, Hysvolt);
                     qtmu->SetVoh(slot, channel, voh_level);
                     qtmu->SetVohHyst(slot, channel, 0.1);
 //EVt_delay(0.1, "Debug VOL", __FILE__, __LINE__);
                     tester->Wait(0.1);
                  }
               }
            }
   //*********************************************
   #endif


            }           // for comparator
         }           // for h

         // Disconnect the OVI
         g_pmu->force(g_slot, g_pmuChan2,
                      0.0,16.0, 
                      0.050,1.0,
                      DcvPmu::ForceVoltage);
//         g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
         g_pmu->gate_off(g_slot, g_pmuChan2);
         g_pmu->open_local_ground_sense(g_slot);
         g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
         g_pmu->disconnect_channel(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
         QtmuDcv_DisconnectCalbusFromBackplane(slot);

         QtmuDcv_StopSelfTestWaveform(slot);
         QtmuDcv_DisconnectPath(slot, signalMap[channel]);
         if (isQtmuTriggerInput(channel)) {
            QtmuDcv_DisconnectPath(slot, triggerMap[channel]);
         }
         //EVt_delay((QTMU_RELAY_DELAY * 1.0E-6),
            //"QTMU Relay Dly", __FILE__, __LINE__);
         tester->Wait(QTMU_RELAY_DELAY * 1.0E-6);
      }   // if connectivity
   }   // for channel
   PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);


   return all_pass;
} // end Qtmuck_HysteresisTest()



//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_PulseWidthTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_PulseWidthTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Pulse Width";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_PULSE_WIDTH_VOL;
  double vohVal =
    QTMU_CHECKER_PULSE_WIDTH_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/3.0);

  double t_min_rise =
    QTMU_CHECKER_MIN_POSITIVE_PULSE_WIDTH;

  double t_max_rise =
    QTMU_CHECKER_MAX_POSITIVE_PULSE_WIDTH;

  double t_tgt_rise =
    (t_min_rise + t_max_rise)/2.0;

  double t_min_fall =
    QTMU_CHECKER_MIN_NEGATIVE_PULSE_WIDTH;
  double t_max_fall =
    QTMU_CHECKER_MAX_NEGATIVE_PULSE_WIDTH;
  double t_tgt_fall =
    (t_min_fall + t_max_fall)/2.0;

  const int num_MeasurementModes =
    QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES;
#if QTMU_CHECKER_PULSE_WIDTH_MEASUREMENT_MODES == 6
  QtmuPulseWidthParameters PulseWidthParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Pos VOH-VOH", " Pos VOL-VOL", " Pos VOL-VOH",
    " Neg VOH-VOH", " Neg VOH-VOL", " Neg VOL-VOL" };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters[num_MeasurementModes];

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
#if 0
  const int num_Events = 1;
#endif

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Pulse width measurement test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge - VOH to VOH
  PulseWidthParameters[0].StartEdge      = RisingEdge;
  PulseWidthParameters[0].StartThreshold = Voh;
  PulseWidthParameters[0].StopThreshold  = Voh;
  PulseWidthParameters[0].Samples        = num_Samples;
  // Rising edge - VOL to VOL
  PulseWidthParameters[1].StartEdge      = RisingEdge;
  PulseWidthParameters[1].StartThreshold = Vol;
  PulseWidthParameters[1].StopThreshold  = Vol;
  PulseWidthParameters[1].Samples        = num_Samples;
  // Rising edge - VOL to VOH
  PulseWidthParameters[2].StartEdge      = RisingEdge;
  PulseWidthParameters[2].StartThreshold = Vol;
  PulseWidthParameters[2].StopThreshold  = Voh;
  PulseWidthParameters[2].Samples        = num_Samples;
  // Falling edge - VOH to VOH
  PulseWidthParameters[3].StartEdge      = FallingEdge;
  PulseWidthParameters[3].StartThreshold = Voh;
  PulseWidthParameters[3].StopThreshold  = Voh;
  PulseWidthParameters[3].Samples        = num_Samples;
  // Falling edge - VOH to VOL
  PulseWidthParameters[4].StartEdge      = FallingEdge;
  PulseWidthParameters[4].StartThreshold = Voh;
  PulseWidthParameters[4].StopThreshold  = Vol;
  PulseWidthParameters[4].Samples        = num_Samples;
  // Falling edge - VOL to VOL
  PulseWidthParameters[5].StartEdge      = FallingEdge;
  PulseWidthParameters[5].StartThreshold = Vol;
  PulseWidthParameters[5].StopThreshold  = Vol;
  PulseWidthParameters[5].Samples        = num_Samples;
  // We don't do these below because they give negative time...
  // (difficult to deal in terms of getting limits in place the "right way")
  // Rising edge  - VOH to VOL
  // Falling edge - VOL to VOH

  // Set the arming mode parameters that we want to test

#define OPPOSITE_EDGE(x) (((x) == FallingEdge) ? RisingEdge : FallingEdge)
 
  // We don't do CPU trigger because it will give negative time
  for (int i = 0; i < num_MeasurementModes; i++)
  {
    ArmParameters[i].ArmingMode = ArmSelf;
    ArmParameters[i].ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStop;
    ArmParameters[i].ArmingParameters.ArmSelfParameters.ArmingEdge =
      OPPOSITE_EDGE(PulseWidthParameters[i].StartEdge);
    ArmParameters[i].TimeDelay  = 0.0;
    ArmParameters[i].EventDelay = 0;
  }

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // Test every Measurement mode we want
   for (MeasurementMode = 0;
        MeasurementMode < num_MeasurementModes;
        MeasurementMode++)
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // No internal MeasurementMode loop
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        double t_min = t_min_rise;
        double t_max = t_max_rise;
        double t_tgt = t_tgt_rise;
        if (PulseWidthParameters[MeasurementMode].StartEdge != RisingEdge)
        {
          t_min = t_min_fall;
          t_max = t_max_fall;
          t_tgt = t_tgt_fall;
        }

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetPulseWidthMode(slot, channel, &PulseWidthParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters[MeasurementMode]);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;

      }

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // for (MeasurementMode)

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_PulseWidthTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_DelayTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_DelayTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Delay";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_DELAY_VOL;
  double vohVal =
    QTMU_CHECKER_DELAY_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/3.0);

  double t_min_rise =
    pulsewidthVal * (1.0 - QTMU_CHECKER_DELAY_TOLERANCE);

  double t_max_rise =
    pulsewidthVal * (1.0 + QTMU_CHECKER_DELAY_TOLERANCE);

  double t_tgt_rise =
    pulsewidthVal * (1.0);

  double t_min_fall =
    pulsewidthVal * (2.0 - QTMU_CHECKER_DELAY_TOLERANCE);
  double t_max_fall =
    pulsewidthVal * (2.0 + QTMU_CHECKER_DELAY_TOLERANCE);
  double t_tgt_fall =
    pulsewidthVal * (2.0);

  const int num_MeasurementModes =
    QTMU_CHECKER_DELAY_MEASUREMENT_MODES;
#if QTMU_CHECKER_DELAY_MEASUREMENT_MODES == 8
  QtmuDelayParameters DelayParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rise-Fall VOH-VOH", " Rise-Fall VOH-VOL",
    " Rise-Fall VOL-VOH", " Rise-Fall VOL-VOL",
    " Fall-Rise VOH-VOH", " Fall-Rise VOH-VOL",
    " Fall-Rise VOL-VOH", " Fall-Rise VOL-VOL" };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters[num_MeasurementModes];

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples =
    QTMU_CHECKER_RISE_TIME_SAMPLES;
#if 0
  const int num_Events = 1;
#endif

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  unsigned int ReferenceChannel;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Delay measurement test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge to Rising Edge - VOH to VOH
  DelayParameters[0].StartEdge      = RisingEdge;
  DelayParameters[0].StartThreshold = Voh;
  DelayParameters[0].StopEdge       = FallingEdge;
  DelayParameters[0].StopThreshold  = Voh;
  DelayParameters[0].Samples        = num_Samples;
  // Rising edge to Rising Edge - VOH to VOL
  DelayParameters[1].StartEdge      = RisingEdge;
  DelayParameters[1].StartThreshold = Voh;
  DelayParameters[1].StopEdge       = FallingEdge;
  DelayParameters[1].StopThreshold  = Vol;
  DelayParameters[1].Samples        = num_Samples;
  // Rising edge to Rising Edge - VOL to VOH
  DelayParameters[2].StartEdge      = RisingEdge;
  DelayParameters[2].StartThreshold = Vol;
  DelayParameters[2].StopEdge       = FallingEdge;
  DelayParameters[2].StopThreshold  = Voh;
  DelayParameters[2].Samples        = num_Samples;
  // Rising edge to Rising Edge - VOL to VOL
  DelayParameters[3].StartEdge      = RisingEdge;
  DelayParameters[3].StartThreshold = Vol;
  DelayParameters[3].StopEdge       = FallingEdge;
  DelayParameters[3].StopThreshold  = Vol;
  DelayParameters[3].Samples        = num_Samples;
  // Falling edge to Falling Edge - VOH to VOH
  DelayParameters[4].StartEdge      = FallingEdge;
  DelayParameters[4].StartThreshold = Voh;
  DelayParameters[4].StopEdge       = RisingEdge;
  DelayParameters[4].StopThreshold  = Voh;
  DelayParameters[4].Samples        = num_Samples;
  // Falling edge to Falling Edge - VOH to VOL
  DelayParameters[5].StartEdge      = FallingEdge;
  DelayParameters[5].StartThreshold = Voh;
  DelayParameters[5].StopEdge       = RisingEdge;
  DelayParameters[5].StopThreshold  = Vol;
  DelayParameters[5].Samples        = num_Samples;
  // Falling edge to Falling Edge - VOL to VOH
  DelayParameters[6].StartEdge      = FallingEdge;
  DelayParameters[6].StartThreshold = Vol;
  DelayParameters[6].StopEdge       = RisingEdge;
  DelayParameters[6].StopThreshold  = Voh;
  DelayParameters[6].Samples        = num_Samples;
  // Falling edge to Falling Edge - VOL to VOL
  DelayParameters[7].StartEdge      = FallingEdge;
  DelayParameters[7].StartThreshold = Vol;
  DelayParameters[7].StopEdge       = RisingEdge;
  DelayParameters[7].StopThreshold  = Vol;
  DelayParameters[7].Samples        = num_Samples;

  // Set the arming mode parameters that we want to test

  // We don't do CPU trigger because it will give negative time
  // Self arm on VOL
  for (int i = 0; i < num_MeasurementModes; i++)
  {
    ArmParameters[i].ArmingMode = ArmSelf;
    ArmParameters[i].ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStop;
    ArmParameters[i].ArmingParameters.ArmSelfParameters.ArmingEdge =
      DelayParameters[i].StopEdge;
    // Ensure that trigger is delayed with respect to the stop input.
    ArmParameters[i].TimeDelay  = 5.0E-9;    // trig delay in seconds
    ArmParameters[i].EventDelay = 0;
  }

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // Test every Measurement mode we want
   for (MeasurementMode = 0;
        MeasurementMode < num_MeasurementModes;
        MeasurementMode++)
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      if (channel % 2)
        ReferenceChannel = channel+1;
      else
        ReferenceChannel = channel-1;

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectFilterPath(slot, ReferenceChannel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);
      QtmuDcv_ConnectCalBusRelay(slot, ReferenceChannel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);
      qtmu->SetVol     (slot, ReferenceChannel, volVal);
      qtmu->SetVolHyst (slot, ReferenceChannel, hystVal);
      qtmu->SetVoh     (slot, ReferenceChannel, vohVal);
      qtmu->SetVohHyst (slot, ReferenceChannel, hystVal);

      // No internal MeasurementMode loop
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        double t_min = t_min_rise;
        double t_max = t_max_rise;
        double t_tgt = t_tgt_rise;
        if (DelayParameters[MeasurementMode].StartEdge != RisingEdge)
        {
          t_min = t_min_fall;
          t_max = t_max_fall;
          t_tgt = t_tgt_fall;
        }

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        DelayParameters[MeasurementMode].ReferenceChannel = ReferenceChannel;
        qtmu->SetDelayMode(slot, channel, &DelayParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters[MeasurementMode]);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;
      }

      QtmuDcv_DisconnectPath(slot, channel);
      QtmuDcv_DisconnectPath(slot, ReferenceChannel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // for (MeasurementMode)

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // Qtmuck_DelayTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_FrequencyTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_FrequencyTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Frequency";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_FREQUENCY_VOL;
  double vohVal =
    QTMU_CHECKER_FREQUENCY_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_FAST_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/3.0);

  double t_min =
    QTMU_CHECKER_MIN_FREQUENCY;

  double t_max =
    QTMU_CHECKER_MAX_FREQUENCY;

  double t_tgt = 1.0/periodVal;

  const int num_MeasurementModes =
    QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES;
#if QTMU_CHECKER_FREQUENCY_MEASUREMENT_MODES == 4
  QtmuFrequencyParameters FrequencyParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL",
    " Falling VOH", " Falling VOL" };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
  const int num_Events =
    QTMU_CHECKER_FREQUENCY_EVENTS_PER_SAMPLE;

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Frequency measurement test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH, large number of periods per sample
  FrequencyParameters[0].StartEdge       = RisingEdge;
  FrequencyParameters[0].StartThreshold  = Voh;
  FrequencyParameters[0].MuxMode         = false;
  FrequencyParameters[0].EventsPerSample = num_Events;
  FrequencyParameters[0].Samples         = num_Samples;
  // Rising edge, VOL, large number of periods per sample
  FrequencyParameters[1].StartEdge       = RisingEdge;
  FrequencyParameters[1].StartThreshold  = Vol;
  FrequencyParameters[1].MuxMode         = false;
  FrequencyParameters[1].EventsPerSample = num_Events;
  FrequencyParameters[1].Samples         = num_Samples;
  // Falling edge, VOH, large number of periods per sample
  FrequencyParameters[2].StartEdge       = FallingEdge;
  FrequencyParameters[2].StartThreshold  = Voh;
  FrequencyParameters[2].MuxMode         = false;
  FrequencyParameters[2].EventsPerSample = num_Events;
  FrequencyParameters[2].Samples         = num_Samples;
  // Falling edge, VOL, large number of periods per sample
  FrequencyParameters[3].StartEdge       = FallingEdge;
  FrequencyParameters[3].StartThreshold  = Vol;
  FrequencyParameters[3].MuxMode         = false;
  FrequencyParameters[3].EventsPerSample = num_Events;
  FrequencyParameters[3].Samples         = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // Test every Measurement mode we want
   for (MeasurementMode = 0;
        MeasurementMode < num_MeasurementModes;
        MeasurementMode++)
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // No internal MeasurementMode loop
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetFrequencyMode(slot, channel, &FrequencyParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 10.0e-3;
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_Hz,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;
      }

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // for (MeasurementMode)

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_FrequencyTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_PeriodTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_PeriodTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Period";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_PERIOD_VOL;
  double vohVal =
    QTMU_CHECKER_PERIOD_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_FAST_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/3.0);

  double t_min =
    QTMU_CHECKER_MIN_PERIOD;

  double t_max =
    QTMU_CHECKER_MAX_PERIOD;

  double t_tgt = periodVal;

  const int num_MeasurementModes =
    QTMU_CHECKER_PERIOD_MEASUREMENT_MODES;
#if QTMU_CHECKER_PERIOD_MEASUREMENT_MODES == 4
  QtmuPeriodParameters PeriodParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL",
    " Falling VOH", " Falling VOL" };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
  const int num_Events =
    QTMU_CHECKER_PERIOD_EVENTS_PER_SAMPLE;
  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Period measurement test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH, large number of periods per sample
  PeriodParameters[0].StartEdge       = RisingEdge;
  PeriodParameters[0].StartThreshold  = Voh;
  PeriodParameters[0].MuxMode         = false;
  PeriodParameters[0].EventsPerSample = num_Events;
  PeriodParameters[0].Samples         = num_Samples;
  // Rising edge, VOL, large number of periods per sample
  PeriodParameters[1].StartEdge       = RisingEdge;
  PeriodParameters[1].StartThreshold  = Vol;
  PeriodParameters[1].MuxMode         = false;
  PeriodParameters[1].EventsPerSample = num_Events;
  PeriodParameters[1].Samples         = num_Samples;
  // Falling edge, VOH, large number of periods per sample
  PeriodParameters[2].StartEdge       = FallingEdge;
  PeriodParameters[2].StartThreshold  = Voh;
  PeriodParameters[2].MuxMode         = false;
  PeriodParameters[2].EventsPerSample = num_Events;
  PeriodParameters[2].Samples         = num_Samples;
  // Falling edge, VOL, large number of periods per sample
  PeriodParameters[3].StartEdge       = FallingEdge;
  PeriodParameters[3].StartThreshold  = Vol;
  PeriodParameters[3].MuxMode         = false;
  PeriodParameters[3].EventsPerSample = num_Events;
  PeriodParameters[3].Samples         = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetPeriodMode(slot, channel, &PeriodParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 10.0e-3;
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;
      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_PeriodTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_DutyCycleTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_DutyCycleTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Duty Cycle";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_DUTY_CYCLE_VOL;
  double vohVal =
    QTMU_CHECKER_DUTY_CYCLE_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/3.0);

  double t_min_rise =
    QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE;

  double t_max_rise =
    QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE;

  double t_tgt_rise =
    QTMU_CHECKER_TGT_POSITIVE_DUTY_CYCLE;

  double t_min_fall =
    QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE;

  double t_max_fall =
    QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE;

  double t_tgt_fall =
    QTMU_CHECKER_TGT_NEGATIVE_DUTY_CYCLE;

  const int num_MeasurementModes =
    QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES;
#if QTMU_CHECKER_DUTY_CYCLE_MEASUREMENT_MODES == 4
  QtmuDutyCycleParameters DutyCycleParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL",
    " Falling VOH", " Falling VOL" };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
  const int num_Events =
    QTMU_CHECKER_DUTY_CYCLE_EVENTS_PER_SAMPLE;
  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Duty cycle measurement test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH, large number of periods per sample
  DutyCycleParameters[0].StartEdge       = RisingEdge;
  DutyCycleParameters[0].StartThreshold  = Voh;
  DutyCycleParameters[0].MuxMode         = false;
  DutyCycleParameters[0].EventsPerSample = num_Events;
  DutyCycleParameters[0].Samples         = num_Samples;
  // Rising edge, VOL, large number of periods per sample
  DutyCycleParameters[1].StartEdge       = RisingEdge;
  DutyCycleParameters[1].StartThreshold  = Vol;
  DutyCycleParameters[1].MuxMode         = false;
  DutyCycleParameters[1].EventsPerSample = num_Events;
  DutyCycleParameters[1].Samples         = num_Samples;
  // Falling edge, VOH, large number of periods per sample
  DutyCycleParameters[2].StartEdge       = FallingEdge;
  DutyCycleParameters[2].StartThreshold  = Voh;
  DutyCycleParameters[2].MuxMode         = false;
  DutyCycleParameters[2].EventsPerSample = num_Events;
  DutyCycleParameters[2].Samples         = num_Samples;
  // Falling edge, VOL, large number of periods per sample
  DutyCycleParameters[3].StartEdge       = FallingEdge;
  DutyCycleParameters[3].StartThreshold  = Vol;
  DutyCycleParameters[3].MuxMode         = false;
  DutyCycleParameters[3].EventsPerSample = num_Events;
  DutyCycleParameters[3].Samples         = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        double t_min = t_min_rise;
        double t_max = t_max_rise;
        double t_tgt = t_tgt_rise;
        if (DutyCycleParameters[MeasurementMode].StartEdge != RisingEdge)
        {
          t_min = t_min_fall;
          t_max = t_max_fall;
          t_tgt = t_tgt_fall;
        }

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetDutyCycleMode(slot, channel, &DutyCycleParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 15.0e-3;
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_PERCENT,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;

      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_DutyCycleTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_StreamingTEDTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_StreamingTEDTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Edge time";
  const bool first_measurement_always_zero = true;

  double volVal =
    QTMU_CHECKER_TED_VOL;
  double vohVal =
    QTMU_CHECKER_TED_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min =
    QTMU_CHECKER_MIN_TED_TIME;

  double t_max =
    QTMU_CHECKER_MAX_TED_TIME;

  double t_tgt =
    QTMU_CHECKER_TGT_TED_TIME;

  const int num_MeasurementModes =
    QTMU_CHECKER_TED_MEASUREMENT_MODES;
#if QTMU_CHECKER_TED_MEASUREMENT_MODES == 4
  QtmuTEDParameters TEDParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL",
    " Falling VOH", " Falling VOL" };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
#if 0
  const int num_Samples = 1;
#endif
  const int num_Events = QTMU_CHECKER_TED_EVENTS;
  const int expected_measurements = num_Events;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Streaming TED measurement test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH
  TEDParameters[0].Events          = num_Events;
  TEDParameters[0].TimeFormat      = TimeRelative;
  TEDParameters[0].StartEdge       = RisingEdge;
  TEDParameters[0].Threshold       = Voh;
  TEDParameters[0].MuxMode         = false;
  TEDParameters[0].SynchronousMode = false;
  // Rising edge, VOL
  TEDParameters[1].Events          = num_Events;
  TEDParameters[1].TimeFormat      = TimeRelative;
  TEDParameters[1].StartEdge       = RisingEdge;
  TEDParameters[1].Threshold       = Vol;
  TEDParameters[1].MuxMode         = false;
  TEDParameters[1].SynchronousMode = false;
  // Falling edge, VOH
  TEDParameters[2].Events          = num_Events;
  TEDParameters[2].TimeFormat      = TimeRelative;
  TEDParameters[2].StartEdge       = FallingEdge;
  TEDParameters[2].Threshold       = Voh;
  TEDParameters[2].MuxMode         = false;
  TEDParameters[2].SynchronousMode = false;
  // Falling edge, VOL
  TEDParameters[3].Events          = num_Events;
  TEDParameters[3].TimeFormat      = TimeRelative;
  TEDParameters[3].StartEdge       = FallingEdge;
  TEDParameters[3].Threshold       = Vol;
  TEDParameters[3].MuxMode         = false;
  TEDParameters[3].SynchronousMode = false;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetTEDMode(slot, channel, &TEDParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 10.0e-3;
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        // event_mode, test the measurement count
        if (p_event_count == NULL)
          actual_measurements = 0;
        else if (EVt_CONNECTED_TO_TESTER)
          actual_measurements = p_event_count[0];

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;
      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_StreamingTEDTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_FrequencyMuxedModeTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_FrequencyMuxedModeTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Frequency";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_FREQUENCY_MUXED_MODE_VOL;
  double vohVal =
    QTMU_CHECKER_FREQUENCY_MUXED_MODE_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_MUXED_MODE_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min =
    QTMU_CHECKER_MIN_FREQUENCY_MUXED_MODE;

  double t_max =
    QTMU_CHECKER_MAX_FREQUENCY_MUXED_MODE;

  double t_tgt = 1.0/periodVal;

  const int num_MeasurementModes =
    QTMU_CHECKER_FREQUENCY_MUXED_MODE_MEASUREMENT_MODES;
#if QTMU_CHECKER_FREQUENCY_MUXED_MODE_MEASUREMENT_MODES == 2
  QtmuFrequencyParameters FrequencyParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL"
  };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
#if 0
  const int num_Events = QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE;
#endif
  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Frequency measurement test in muxed mode");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH, large number of periods per sample
  FrequencyParameters[0].StartEdge       = RisingEdge;
  FrequencyParameters[0].StartThreshold  = Voh;
  FrequencyParameters[0].MuxMode         = true;
  FrequencyParameters[0].EventsPerSample = QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE;
  FrequencyParameters[0].Samples         = 1;                            
  // Rising edge, VOL, large number of periods per sample
  FrequencyParameters[1].StartEdge       = RisingEdge;
  FrequencyParameters[1].StartThreshold  = Vol;
  FrequencyParameters[1].MuxMode         = true;
  FrequencyParameters[1].EventsPerSample = QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE;
  FrequencyParameters[1].Samples         = 1;                            
  // Falling edge, VOH, large number of periods per sample
  //FrequencyParameters[2].StartEdge       = FallingEdge;
  //FrequencyParameters[2].StartThreshold  = Voh;
  //FrequencyParameters[2].MuxMode         = true;
  //FrequencyParameters[2].EventsPerSample = QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE;
  //FrequencyParameters[2].Samples         = 1;
  //// Falling edge, VOL, large number of periods per sample
  //FrequencyParameters[3].StartEdge       = FallingEdge;
  //FrequencyParameters[3].StartThreshold  = Vol;
  //FrequencyParameters[3].MuxMode         = true;
  //FrequencyParameters[3].EventsPerSample = QTMU_CHECKER_FREQUENCY_MUXED_MODE_EVENTS_PER_SAMPLE;
  //FrequencyParameters[3].Samples         = 1;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      // skip channels that do not have muxed mode
      switch (channel) {
        case QTMU_SIGNAL1_A: // Has muxmode
        case QTMU_SIGNAL3_A: // Has muxmode
          break;
        case QTMU_SIGNAL1_B: // Has muxmode
        case QTMU_SIGNAL3_B: // Has muxmode
          break;
        default:
          continue; // to next channel
      }

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_StopSelfTestWaveform(slot);
        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739

        qtmu->SetFrequencyMode(slot, channel, &FrequencyParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        // SPR 119846:  Removed explicit setting of Start / Stop ECL Delay, on
		// the advice of K. Graham.  There's no good reason to override the
		// driver settings for this.

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
		// SPR 119846:  increased delay time needed in mux mode.
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.002;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }
		else {
		  tester->DLogTestMessage(0, "Qtmu timeout ");
		}

        if (p_event_count != NULL)
          delete[] p_event_count;
	    // p_measured_value will be deleted inside Qtmuck_DatalogMeasureResults;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_Hz,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_StopSelfTestWaveform(slot);
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;
      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_FrequencyMuxedModeTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_PeriodMuxedModeTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_PeriodMuxedModeTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Period";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_PERIOD_MUXED_MODE_VOL;
  double vohVal =
    QTMU_CHECKER_PERIOD_MUXED_MODE_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_MUXED_MODE_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min =
    QTMU_CHECKER_MIN_PERIOD_MUXED_MODE;

  double t_max =
    QTMU_CHECKER_MAX_PERIOD_MUXED_MODE;

  double t_tgt = periodVal;

  const int num_MeasurementModes =
    QTMU_CHECKER_PERIOD_MUXED_MODE_MEASUREMENT_MODES;
#if QTMU_CHECKER_PERIOD_MUXED_MODE_MEASUREMENT_MODES == 2
  QtmuPeriodParameters PeriodParameters[QTMU_CHECKER_PERIOD_MUXED_MODE_MEASUREMENT_MODES];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL"
  };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
  const int num_Events =
    QTMU_CHECKER_PERIOD_MUXED_MODE_EVENTS_PER_SAMPLE;
  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Period measurement test in muxed mode");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH, large number of periods per sample
  PeriodParameters[0].StartEdge       = RisingEdge;
  PeriodParameters[0].StartThreshold  = Voh;
  PeriodParameters[0].MuxMode         = true;
  PeriodParameters[0].EventsPerSample = num_Events;
  PeriodParameters[0].Samples         = num_Samples;                            ;
  // Rising edge, VOL, large number of periods per sample
  PeriodParameters[1].StartEdge       = RisingEdge;
  PeriodParameters[1].StartThreshold  = Vol;
  PeriodParameters[1].MuxMode         = true;
  PeriodParameters[1].EventsPerSample = num_Events;
  PeriodParameters[1].Samples         = num_Samples;                            ;
  // Falling edge, VOH, large number of periods per sample
  //PeriodParameters[2].StartEdge       = FallingEdge;
  //PeriodParameters[2].StartThreshold  = Voh;
  //PeriodParameters[2].MuxMode         = true;
  //PeriodParameters[2].EventsPerSample = num_Events;
  //PeriodParameters[2].Samples         = num_Samples;
  // Falling edge, VOL, large number of periods per sample
  //PeriodParameters[3].StartEdge       = FallingEdge;
  //PeriodParameters[3].StartThreshold  = Vol;
  //PeriodParameters[3].MuxMode         = true;
  //PeriodParameters[3].EventsPerSample = num_Events;
  //PeriodParameters[3].Samples         = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      // skip channels that do not have muxed mode
      switch (channel) {
        case QTMU_SIGNAL1_A: // Has muxmode
        case QTMU_SIGNAL3_A: // Has muxmode
          break;
        case QTMU_SIGNAL1_B: // Has muxmode
        case QTMU_SIGNAL3_B: // Has muxmode
          break;
        default:
          continue; // to next channel
      }

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetPeriodMode(slot, channel, &PeriodParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 10.0e-3;
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;
      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_PeriodMuxedModeTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_DutyCycleMuxedModeTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_DutyCycleMuxedModeTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Duty Cycle";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_VOL;
  double vohVal =
    QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_MUXED_MODE_PERIOD*9.0;
  double pulsewidthVal = (periodVal/3.0);

  double t_min_rise =
    QTMU_CHECKER_MIN_POSITIVE_DUTY_CYCLE_MUXED_MODE;

  double t_max_rise =
    QTMU_CHECKER_MAX_POSITIVE_DUTY_CYCLE_MUXED_MODE;

  double t_tgt_rise =
    QTMU_CHECKER_TGT_POSITIVE_DUTY_CYCLE_MUXED_MODE;

  double t_min_fall =
    QTMU_CHECKER_MIN_NEGATIVE_DUTY_CYCLE_MUXED_MODE;

  double t_max_fall =
    QTMU_CHECKER_MAX_NEGATIVE_DUTY_CYCLE_MUXED_MODE;

  double t_tgt_fall =
    QTMU_CHECKER_TGT_NEGATIVE_DUTY_CYCLE_MUXED_MODE;


  const int num_MeasurementModes =
    QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_MEASUREMENT_MODES;
#if QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_MEASUREMENT_MODES == 2
  QtmuDutyCycleParameters DutyCycleParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL"
  };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
  const int num_Events =
    QTMU_CHECKER_DUTY_CYCLE_MUXED_MODE_EVENTS_PER_SAMPLE;
  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Duty cycle measurement test in muxed mode");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH, large number of periods per sample
  DutyCycleParameters[0].StartEdge       = RisingEdge;
  DutyCycleParameters[0].StartThreshold  = Voh;
  DutyCycleParameters[0].MuxMode         = true;
  DutyCycleParameters[0].EventsPerSample = num_Events;
  DutyCycleParameters[0].Samples         = num_Samples;
  // Rising edge, VOL, large number of periods per sample
  DutyCycleParameters[1].StartEdge       = RisingEdge;
  DutyCycleParameters[1].StartThreshold  = Vol;
  DutyCycleParameters[1].MuxMode         = true;
  DutyCycleParameters[1].EventsPerSample = num_Events;
  DutyCycleParameters[1].Samples         = num_Samples;
  // Falling edge, VOH, large number of periods per sample
  //DutyCycleParameters[2].StartEdge       = FallingEdge;
  //DutyCycleParameters[2].StartThreshold  = Voh;
  //DutyCycleParameters[2].MuxMode         = true;
  //DutyCycleParameters[2].EventsPerSample = num_Events;
  //DutyCycleParameters[2].Samples         = num_Samples;
  // Falling edge, VOL, large number of periods per sample
  //DutyCycleParameters[3].StartEdge       = FallingEdge;
  //DutyCycleParameters[3].StartThreshold  = Vol;
  //DutyCycleParameters[3].MuxMode         = true;
  //DutyCycleParameters[3].EventsPerSample = num_Events;
  //DutyCycleParameters[3].Samples         = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
    {

      // skip channels that do not have muxed mode
      switch (channel) {
        case QTMU_SIGNAL1_A: // Has muxmode
        case QTMU_SIGNAL3_A: // Has muxmode
          break;
        case QTMU_SIGNAL1_B: // Has muxmode
        case QTMU_SIGNAL3_B: // Has muxmode
          break;
        default:
          continue; // to next channel
      }

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        double t_min = t_min_rise;
        double t_max = t_max_rise;
        double t_tgt = t_tgt_rise;
        if (DutyCycleParameters[MeasurementMode].StartEdge != RisingEdge)
        {
          t_min = t_min_fall;
          t_max = t_max_fall;
          t_tgt = t_tgt_fall;
        }

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetDutyCycleMode(slot, channel, &DutyCycleParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_PERCENT,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

        BEGIN_DEBUG_LOOP(overall_pass)
        {
          QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
          QtmuDcv_StopSelfTestWaveform(slot);

          QtmuDcv_StartQtmu(slot, channel);
          QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
          tester->Wait(wait_time);
        }
        END_DEBUG_LOOP;
      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_DutyCycleMuxedModeTest()


//------------------------------------------------------------------------------
// Qtmuck_StreamingTEDMuxedModeTest
//------------------------------------------------------------------------------
bool Qtmuck_StreamingTEDMuxedModeTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Edge time";
  const bool first_measurement_always_zero = true;

  double volVal =
    QTMU_CHECKER_TED_MUXED_MODE_VOL;
  double vohVal =
    QTMU_CHECKER_TED_MUXED_MODE_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min =
    QTMU_CHECKER_MIN_TED_MUXED_MODE_TIME;

  double t_max =
    QTMU_CHECKER_MAX_TED_MUXED_MODE_TIME;

  double t_tgt =
    QTMU_CHECKER_TGT_TED_MUXED_MODE_TIME;

  const int num_MeasurementModes =
    QTMU_CHECKER_TED_MUXED_MODE_MEASUREMENT_MODES;
#if QTMU_CHECKER_TED_MUXED_MODE_MEASUREMENT_MODES == 2
  QtmuTEDParameters TEDParameters[num_MeasurementModes];
  const char *meas_msg[num_MeasurementModes] = {
    " Rising  VOH", " Rising  VOL"
  };
#endif /* MEASUREMENT_MODES */
  int MeasurementMode = 0;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
#if 0
  const int num_Samples = 1;
#endif
  const int num_Events = QTMU_CHECKER_TED_MUXED_MODE_EVENTS;
  const int expected_measurements = num_Events;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Streaming TED measurement test in muxed mode");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge, VOH
  TEDParameters[0].Events          = num_Events;
  TEDParameters[0].TimeFormat      = TimeRelative;
  TEDParameters[0].StartEdge       = RisingEdge;
  TEDParameters[0].Threshold       = Voh;
  TEDParameters[0].MuxMode         = true;
  TEDParameters[0].SynchronousMode = false;
  // Rising edge, VOL
  TEDParameters[1].Events          = num_Events;
  TEDParameters[1].TimeFormat      = TimeRelative;
  TEDParameters[1].StartEdge       = RisingEdge;
  TEDParameters[1].Threshold       = Vol;
  TEDParameters[1].MuxMode         = true;
  TEDParameters[1].SynchronousMode = false;
  // Falling edge, VOH
  //TEDParameters[2].Events          = num_Events;
  //TEDParameters[2].TimeFormat      = TimeRelative;
  //TEDParameters[2].StartEdge       = FallingEdge;
  //TEDParameters[2].Threshold       = Voh;
  //TEDParameters[2].MuxMode         = true;
  //TEDParameters[2].SynchronousMode = false;
  // Falling edge, VOL
  //TEDParameters[3].Events          = num_Events;
  //TEDParameters[3].TimeFormat      = TimeRelative;
  //TEDParameters[3].StartEdge       = FallingEdge;
  //TEDParameters[3].Threshold       = Vol;
  //TEDParameters[3].MuxMode         = true;
  //TEDParameters[3].SynchronousMode = false;

  // Set the arming mode parameters that we want to test

#if 0
  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;
#endif

#if 1
  ArmParameters.ArmingMode = ArmSelf;
  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStop;
  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingEdge = FallingEdge;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;
#endif

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

#if 0
    qtmu->Initialize(slot);
 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Initialize",__FILE__,__LINE__);
    tester->Wait(QTMU_CHECKER_RELAY_DELAY);
#endif

#if 0
  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
       channel++)
  {
    qtmu->Initialize(slot, channel);
  }
 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Initialize",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);
#endif

#if 0
  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
       channel++)
  {
    // skip channels that do not have muxed mode
    switch (channel) {
      case QTMU_SIGNAL1_A: // Has muxmode
        break;
      case QTMU_SIGNAL3_A: // Has muxmode
        break;
      case QTMU_SIGNAL1_B: // Has muxmode
        break;
      case QTMU_SIGNAL3_B: // Has muxmode
        break;
      default:
        continue; // to next channel
    }
    qtmu->Initialize(slot, channel);
  }
 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Initialize",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);
#endif

#define RUN_THE_LOOP_BACKWARDS 0
#if       RUN_THE_LOOP_BACKWARDS == 0
    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel++)
#else  /* RUN_THE_LOOP_BACKWARDS */
    for (channel = QTMU_SIGNAL_INPUTS_PER_BOARD;
         channel >= QTMU_SIGNAL1_A;
         channel--)
#endif /* RUN_THE_LOOP_BACKWARDS */
    {

      // skip channels that do not have muxed mode
      switch (channel) {
        case QTMU_SIGNAL1_A: // Has muxmode
        case QTMU_SIGNAL3_A: // Has muxmode
          // TEDParameters[0].StartEdge       = FallingEdge;
          //otherChan = channel+2;
          // TEDParameters[1].StartEdge       = FallingEdge;
          break;
        case QTMU_SIGNAL1_B: // Has muxmode
        case QTMU_SIGNAL3_B: // Has muxmode
          // TEDParameters[0].StartEdge       = RisingEdge;
          // TEDParameters[1].StartEdge       = RisingEdge;
          //otherChan = channel;
          break;
        default:
          continue; // to next channel
      }

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

#if 1
#define REPEAT_CHANNEL_N_TIMES 2
#if     REPEAT_CHANNEL_N_TIMES > 1
       for (int channel_repeats = 0;
                channel_repeats < REPEAT_CHANNEL_N_TIMES;
                channel_repeats++)
       {
#endif
#endif
        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_StopSelfTestWaveform(slot);
#if 1
        // Big delay
 //EVt_delay(0.1, "Stop SelfTest",__FILE__,__LINE__);
        tester->Wait(0.1);
#endif

        qtmu->SetTEDMode(slot, channel, &TEDParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

#if 0
        qtmu->SetTEDMode(slot, channel, &TEDParameters[MeasurementMode]);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);
#endif

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
        tester->Wait(QTMU_CHECKER_RELAY_DELAY);
#if 1
        // Big delay
 //EVt_delay(0.1, "Stop SelfTest",__FILE__,__LINE__);
        tester->Wait(0.1);
#endif

#if 1
        // start the self-test waveform first
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
#endif
#if 1
        // Big delay
 //EVt_delay(0.1, "Stop SelfTest",__FILE__,__LINE__);
        tester->Wait(0.1);
#endif

        QtmuDcv_StartQtmu(slot, channel);
#if 0
        QtmuDcv_StartQtmu(slot, channel);
#endif
#if 0
        // and now start the self-test waveform
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
#endif
        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif
#if 0
 //EVt_delay(10*QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
        tester->Wait(10*QTMU_CHECKER_RELAY_DELAY);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        // event_mode, test the measurement cont
        if (p_event_count == NULL)
          actual_measurements = 0;
        else if (EVt_CONNECTED_TO_TESTER)
          actual_measurements = p_event_count[0];

        if (p_event_count != NULL)
          delete[] p_event_count;

        bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

        overall_pass &= mode_pass;

#if     REPEAT_CHANNEL_N_TIMES > 1
       }
#endif
      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_StreamingTEDMuxedModeTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_StartECLDelayTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_StartECLDelayTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Start path ECL Delay";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_START_ECL_DELAY_VOL;
  double vohVal =
    QTMU_CHECKER_START_ECL_DELAY_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min =
    QTMU_CHECKER_MIN_START_ECL_DELAY;

  double t_max =
    QTMU_CHECKER_MAX_START_ECL_DELAY;

  double t_tgt =
    QTMU_CHECKER_TGT_START_ECL_DELAY;

  const int num_MeasurementModes = 2;
  const char *meas_msg[num_MeasurementModes] = {
    "", "" };
  UINT EclDelay[num_MeasurementModes] = {
    QTMU_CHECKER_START_ECL_DELAY_TIME, 0 };
  int MeasurementMode = 0;

  QtmuPulseWidthParameters PulseWidthParameters;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
#if 0
  const int num_Events = 1;
#endif

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  double pw_short = 0;
  double pw_long;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Start path ECL delay test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge - VOH to VOH
  PulseWidthParameters.StartEdge      = RisingEdge;
  PulseWidthParameters.StartThreshold = Voh;
  PulseWidthParameters.StopThreshold  = Voh;
  PulseWidthParameters.Samples        = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    // This test only works on the "A" channels ... don't know why
    // 21 Nov 2006 ... Lew
    for (channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL4_A;
         channel += 2)
    {

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetPulseWidthMode(slot, channel, &PulseWidthParameters);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, EclDelay[MeasurementMode], TMU_START_ECL_DELAY);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_measured_value == NULL)
          actual_measurements = 0;

        // event_mode, test the measurement cont
        if (p_event_count == NULL)
          actual_measurements = 0;
        else if (EVt_CONNECTED_TO_TESTER)
          actual_measurements = p_event_count[0];

        if (p_event_count != NULL)
          delete[] p_event_count;

        // Subtract the results
        if (actual_measurements != 0)
        { // Compute the difference between long and short

          if (MeasurementMode == 0)
          {
            pw_short = p_measured_value[0];
          }
          else
          {
            pw_long = p_measured_value[0];
            p_measured_value[0] = pw_long - pw_short;
          }

        } // end Compute the difference between long and short

        if (MeasurementMode || !done || !actual_measurements)
        {
          bool mode_pass = Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

          overall_pass &= mode_pass;
          BEGIN_DEBUG_LOOP(overall_pass)
          {
            QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
            QtmuDcv_StopSelfTestWaveform(slot);

            QtmuDcv_StartQtmu(slot, channel);
            QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
            tester->Wait(wait_time);
          }
          END_DEBUG_LOOP;

        } // end if (MeasurementMode)

      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);
      QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // end Qtmuck_StartECLDelayTest()


//---------------------------------------------------------------------------------------------------------------------
// Qtmuck_StopECLDelayTest
//---------------------------------------------------------------------------------------------------------------------
bool Qtmuck_StopECLDelayTest(UINT slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;

  const char *testName = "Stop path ECL Delay";
  const bool first_measurement_always_zero = false;

  double volVal =
    QTMU_CHECKER_STOP_ECL_DELAY_VOL;
  double vohVal =
    QTMU_CHECKER_STOP_ECL_DELAY_VOH;
  double hystVal =
    QTMU_CHECKER_DIRECT_HYST;

  double periodVal =
    QTMU_CHECKER_SELF_TEST_PERIOD;
  double pulsewidthVal = (periodVal/2.0);

  double t_min =
    QTMU_CHECKER_MIN_STOP_ECL_DELAY;

  double t_max =
    QTMU_CHECKER_MAX_STOP_ECL_DELAY;

  double t_tgt =
    QTMU_CHECKER_TGT_STOP_ECL_DELAY;

  const int num_MeasurementModes = 2;
  const char *meas_msg[num_MeasurementModes] = {
    "", "" };
  UINT EclDelay[num_MeasurementModes] = {
    0, QTMU_CHECKER_STOP_ECL_DELAY_TIME };
  int MeasurementMode = 0;

  QtmuPulseWidthParameters PulseWidthParameters;

  QtmuArmParameters ArmParameters;

  unsigned int channel = QTMU_SIGNAL1_A;
  unsigned int actual_measurements;
  //unsigned int measNum;
  const int num_Samples = 1;
#if 0
  const int num_Events = 1;
#endif

  const int expected_measurements = num_Samples;

  double wait_time;
  unsigned int *p_event_count; // Points to an allocated array
  double *p_measured_value;     // Points to an allocated array
  //char msg[512];
  char testChan[512];
  char chanMode[512];
  bool done;
  bool overall_pass = true;

  double pw_short = 0;
  double pw_long;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  tester->DLogTestSubtitle("qtmu_ck: Stop path ECL delay test");

  Qtmuck_ForceAllTests();

  // Set measurement parameters

  // Rising edge - VOH to VOH
  PulseWidthParameters.StartEdge      = RisingEdge;
  PulseWidthParameters.StartThreshold = Voh;
  PulseWidthParameters.StopThreshold  = Voh;
  PulseWidthParameters.Samples        = num_Samples;

  // Set the arming mode parameters that we want to test

  // CPU Trigger
  ArmParameters.ArmingMode = ArmImmediate;
  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  /////////////////////////////////////////////////////////////////////

  // DirectPath, no filters
  {

   // No outer Measurement mode loop
   {

    // This test only works on the "B" channels ... don't know why
    // 21 Nov 2006 ... Lew
    for (channel = QTMU_SIGNAL1_B;
         channel <= QTMU_SIGNAL4_B;
         channel += 2)
    {

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);
      strcpy(chanMode, testChan);

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      qtmu->SetVol     (slot, channel, volVal);
      qtmu->SetVolHyst (slot, channel, hystVal);
      qtmu->SetVoh     (slot, channel, vohVal);
      qtmu->SetVohHyst (slot, channel, hystVal);

      bool mode_pass = true;

      // Test every Measurement mode we want
      for (MeasurementMode = 0;
           MeasurementMode < num_MeasurementModes;
           MeasurementMode++)
      {

        int testID = 10000*MeasurementMode;
        sprintf(chanMode, "%s%s", testChan, meas_msg[MeasurementMode]);

        QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);  // SPR 118739
        QtmuDcv_StopSelfTestWaveform(slot);

        qtmu->SetPulseWidthMode(slot, channel, &PulseWidthParameters);
        qtmu->SetArmMode(slot, channel, &ArmParameters);

        QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, EclDelay[MeasurementMode]);

        QtmuDcv_StartQtmu(slot, channel);
        QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);

        // Wait a while to make sure the measurement has completed
#if 0
        wait_time = periodVal * num_Events * 1.5 * num_Samples + 0.0001;
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
        tester->Wait(wait_time);
#endif

		wait_time = 1.0e-3;		//	one millisecond should do it
        done = false;
		struct timeval tStart;
		struct timeval tNow;
		gettimeofday( &tStart, NULL );
		double lapseTime = 0.0;
		while ( done == false )
		{
			done = QtmuDcv_MeasurementStatus(slot, channel);
			gettimeofday( &tNow, NULL );
			lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
			if ( lapseTime > wait_time )
			{
				break;
			}
		}

        p_event_count = NULL;
        p_measured_value = NULL;
        if (done)
        {
          QtmuDcv_ReadMeasurements(slot, channel,
            &actual_measurements,
            &p_event_count, &p_measured_value);
        }

        if (p_measured_value == NULL)
          actual_measurements = 0;

        // event_mode, test the measurement cont
        if (p_event_count == NULL)
          actual_measurements = 0;
        else if (EVt_CONNECTED_TO_TESTER)
          actual_measurements = p_event_count[0];

        if (p_event_count != NULL)
          delete[] p_event_count;

        // Subtract the results
        if (actual_measurements != 0)
        { // Compute the difference between long and short

          if (MeasurementMode == 0)
          {
            pw_short = p_measured_value[0];
          }
          else
          {
            pw_long = p_measured_value[0];
            p_measured_value[0] = pw_long - pw_short;
          }

        } // end Compute the difference between long and short

        if (MeasurementMode || !done || !actual_measurements)
        {
          mode_pass &= Qtmuck_DatalogMeasureResults(
            /* const char      *testName              */ testName,
            /* const char       chanMode[512]         */ chanMode,
            /* int              testID                */ testID,
            /* int              slot                  */ slot,
            /* int              channel               */ channel,
            /* STI_UNITS        datalog_units         */ U_s,
            /* bool             done                  */ done,
            /* double           p_measured_value[]    */ p_measured_value,
            /* int              expected_measurements */ expected_measurements,
            /* int              actual_measurements   */ actual_measurements,
            /* double           t_min                 */ t_min,
            /* double           t_max                 */ t_max,
            /* double           t_tgt                 */ t_tgt,
            /* bool     first_measurement_always_zero */ first_measurement_always_zero);

          overall_pass &= mode_pass;

          BEGIN_DEBUG_LOOP(overall_pass)
          {
            QtmuDcv_ClearSelfTestWaveform(slot, periodVal, pulsewidthVal);
            QtmuDcv_StopSelfTestWaveform(slot);

            QtmuDcv_StartQtmu(slot, channel);
            QtmuDcv_StartSelfTestWaveform(slot, periodVal, pulsewidthVal);
 //EVt_delay(wait_time, "QTMU SelfTest",__FILE__,__LINE__);
            tester->Wait(wait_time);
          }
          END_DEBUG_LOOP;
        } // end if (MeasurementMode)

      } // for (MeasurementMode)

      QtmuDcv_DisconnectPath(slot, channel);
      QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

      if (RESET_PUSHED)
        break;

    } // end for (channel)

   } // outer Measurement mode loop

  } // end for (path)

 //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Stop SelfTest",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  return overall_pass;

} // Qtmuck_StopECLDelayTest()


