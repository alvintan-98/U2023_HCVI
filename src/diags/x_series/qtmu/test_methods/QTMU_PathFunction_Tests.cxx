//******************************************************************************
//
//  Module : QTMU_PathFunction_Tests.cxx
//  Purpose: Source file for QTMU_PathFunction_Tests
//
// History
//   13 May 2011 vkurkchi           SPR 135014
//                                  test_method to testscape conversion.
//   8 Apr 2011 Armen Khachatryan   SPR 133560
//                                  Converted from DiagCriteria to tester->DLog().
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "QtmuCk.h"
#include "QtmuDutIOTest.h"
#include "myassert.h"
#include "genericDlog.h"
#include "DcvPmu.h"
#include "DcvSync.h"
#include "PhxXAdapterUtils.h"

enum QtmuPathFunction_testID {
   TEST_ID_SYNCSTATUS_VALID  = 40000,
   TEST_ID_SYNCSTATUS_NOSYNC = 50000,
   TEST_ID_SYNCVALUE_VALID   = 60000,
   TEST_ID_SYNCVALUE_NOSYNC  = 70000,
   TEST_ID_SYNCTRIG_FAIL     = 80000
};

// File-global variables that contain values from xml file.
static bool   Enable_Direct_Path_Function_Test = true;
static bool   Enable_Indirect_Path_Function_Test = true;
static bool   Enable_Buffered_Path_25V_Function_Test = true;
static bool   Enable_Buffered_Path_100V_Function_Test = true;
static bool   Enable_Direct_Path_Trigger_Function_Test = true;
static bool   Enable_Indirect_Path_Trigger_Function_Test = true;
static bool   Enable_Buffered_Path_25V_Trigger_Function_Test = true;
static bool   Enable_Buffered_Path_100V_Trigger_Function_Test = true;
static bool   Enable_Syncbus_Test = true;
static bool   Enable_LowV_Selftest_Circuit_Test = false;
static bool   Enable_HighV_Selftest_Circuit_Test = false;
static bool   Enable_HighI_Selftest_Circuit_Test = false;
static int    PathFunc_Num_OVI_Samples = 10;
static bool   PathFunc_Debug_OVI_Samples = false;

// Test variables initialization
void loadPathFunctionalTestsParams()
{
    if(tester->GParmExists("Enable_Direct_Path_Function_Test"))
        Enable_Direct_Path_Function_Test = tester->GetGParmBool("Enable_Direct_Path_Function_Test");

    if(tester->GParmExists("Enable_Indirect_Path_Function_Test"))
        Enable_Indirect_Path_Function_Test = tester->GetGParmBool("Enable_Indirect_Path_Function_Test");

    if(tester->GParmExists("Enable_Buffered_Path_25V_Function_Test"))
        Enable_Buffered_Path_25V_Function_Test = tester->GetGParmBool("Enable_Buffered_Path_25V_Function_Test");

    if(tester->GParmExists("Enable_Buffered_Path_100V_Function_Test"))
        Enable_Buffered_Path_100V_Function_Test = tester->GetGParmBool("Enable_Buffered_Path_100V_Function_Test");

    if(tester->GParmExists("Enable_Direct_Path_Trigger_Function_Test"))
        Enable_Direct_Path_Trigger_Function_Test = tester->GetGParmBool("Enable_Direct_Path_Trigger_Function_Test");

    if(tester->GParmExists("Enable_Indirect_Path_Trigger_Function_Test"))
        Enable_Indirect_Path_Trigger_Function_Test = tester->GetGParmBool("Enable_Indirect_Path_Trigger_Function_Test");

    if(tester->GParmExists("Enable_Buffered_Path_25V_Trigger_Function_Test"))
        Enable_Buffered_Path_25V_Trigger_Function_Test = tester->GetGParmBool("Enable_Buffered_Path_25V_Trigger_Function_Test");

    if(tester->GParmExists("Enable_Buffered_Path_100V_Trigger_Function_Test"))
        Enable_Buffered_Path_100V_Trigger_Function_Test = tester->GetGParmBool("Enable_Buffered_Path_100V_Trigger_Function_Test");

    if(tester->GParmExists("Enable_Syncbus_Test"))
        Enable_Syncbus_Test = tester->GetGParmBool("Enable_Syncbus_Test");

    if(tester->GParmExists("Enable_LowV_Selftest_Circuit_Test"))
         Enable_LowV_Selftest_Circuit_Test= tester->GetGParmBool("Enable_LowV_Selftest_Circuit_Test");

    if(tester->GParmExists("Enable_HighV_Selftest_Circuit_Test"))
        Enable_HighV_Selftest_Circuit_Test = tester->GetGParmBool("Enable_HighV_Selftest_Circuit_Test");

    if(tester->GParmExists("Enable_HighI_Selftest_Circuit_Test"))
        Enable_HighI_Selftest_Circuit_Test = tester->GetGParmBool("Enable_HighI_Selftest_Circuit_Test");

    if(tester->GParmExists("PathFunc_Num_OVI_Samples"))
        PathFunc_Num_OVI_Samples = tester->GetGParmInt("PathFunc_Num_OVI_Samples");

    if(tester->GParmExists("PathFunc_Debug_OVI_Samples"))
        PathFunc_Debug_OVI_Samples = tester->GetGParmBool("PathFunc_Debug_OVI_Samples");
}
//------------------------------------------------------------------------------
CCV_STATE QtmuPathFunctionalTests(UINT Slot)
{
  bool overall_result = true;
  tester->DLogTestTitle("qtmu_ck: PathFunction_Tests");
  char msg[512];
  loadPathFunctionalTestsParams();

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

    QtmuDcv_Num_OVI_Samples   = PathFunc_Num_OVI_Samples;

    PhxXAdapterUtils::controlXAdapterCalRelays(Slot, true);
    if (!g_sysPhx)
    {
    	if (Enable_LowV_Selftest_Circuit_Test && (!RESET_PUSHED))
    		overall_result &= Qtmuck_LowV_SelfTest_Circuit(Slot);

    	if (Enable_HighV_Selftest_Circuit_Test && (!RESET_PUSHED))
    		overall_result &= Qtmuck_HighV_SelfTest_Circuit(Slot);

    	if (Enable_HighI_Selftest_Circuit_Test && (!RESET_PUSHED))
    		overall_result &= Qtmuck_HighI_SelfTest_Circuit(Slot);
    }
#if 0
    else // disabled for the Osprey QTMPX board
    {
    	if (Enable_LowV_Selftest_Circuit_Test && (!RESET_PUSHED))
    		overall_result &= QTMPXck_LowV_SelfTest_Circuit(Slot);

    	if (Enable_HighV_Selftest_Circuit_Test && (!RESET_PUSHED))
    		overall_result &= QTMPXck_HighV_SelfTest_Circuit(Slot);

    	if (Enable_HighI_Selftest_Circuit_Test && (!RESET_PUSHED))
    		overall_result &= QTMPXck_HighI_SelfTest_Circuit(Slot);
    }
#endif


    if (Enable_Direct_Path_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_DirectPathFunctionTest(Slot);

    if (Enable_Indirect_Path_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_IndirectPathFunctionTest(Slot);

    if (Enable_Buffered_Path_25V_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_BufferedPath25VFunctionTest(Slot);

    if (Enable_Buffered_Path_100V_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_BufferedPath100VFunctionTest(Slot);

    if (Enable_Direct_Path_Trigger_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_DirectTriggerFunctionTest(Slot);

    if (Enable_Indirect_Path_Trigger_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_IndirectTriggerFunctionTest(Slot);

    if (Enable_Buffered_Path_25V_Trigger_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_Buffered25VTriggerFunctionTest(Slot);

    if (Enable_Buffered_Path_100V_Trigger_Function_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_Buffered100VTriggerFunctionTest(Slot);

    if (Enable_Syncbus_Test && (!RESET_PUSHED)) {
      overall_result &= Qtmuck_SyncbusTest(Slot);
    }

    PhxXAdapterUtils::controlXAdapterCalRelays(Slot, false);
  } // end Slot is QTMU

  if(RESET_PUSHED) {
    return CCV_NOT_RUN;
  }
  else {
    return overall_result ? CCV_PASSED : CCV_FAILED;
  }
}

bool Qtmuck_ForceAllTests()
{
  ForceAll = true;
  return true;
}


//------------------------------------------------------------------------------
// Qtmuck_SelfTestGoNoGo()
// Start the selftest, start the Qtmu, and wait for it.
// Return true if the signal was detected, else false (== timeout).
// Optionally returns "measurement done" (expected: 1),
// and the number of measurements (expected: 1)
// and the measured period value (expected: setPeriod).
//------------------------------------------------------------------------------
bool Qtmuck_SelfTestGoNoGo(
  UINT                         slot,
  UINT                         channel,
  UINT                         trigger,
  eQtmuSelfTestWaveformDCMode  DCMode,
  double                       setPeriod,
  bool                        *p_done,
  UINT                        *p_num_measurements,
  double                      *p_measured_period)
{
  UINT num_measurements = 0;
  QtmuArmParameters ArmParameters;
  QtmuPeriodParameters PeriodParameters;
  double minPeriod = setPeriod*(1.0-QTMU_CHECKER_TEST_PERIOD_TOLERANCE);
  double maxPeriod = setPeriod*(1.0+QTMU_CHECKER_TEST_PERIOD_TOLERANCE);
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  // Set up arming mode for this test measurement
  if (trigger) {
    ArmParameters.ArmingMode = ArmTriggerPath;
    ArmParameters.ArmingParameters.ArmTriggerParameters.TriggerChannel = trigger;
    ArmParameters.ArmingParameters.ArmTriggerParameters.ArmingEdge     = RisingEdge;
    //ArmParameters.ArmingParameters.ArmTriggerParameters.ArmWindowMode  = ArmWindowNotSelected;
  }
  else {
    ArmParameters.ArmingMode = ArmImmediate;
  }

  QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);

  ArmParameters.TimeDelay  = 0.0;
  ArmParameters.EventDelay = 0;

  // Set up measurement parameters
  PeriodParameters.StartEdge       = RisingEdge;
  PeriodParameters.StartThreshold  = Voh;
  PeriodParameters.MuxMode         = false;
  PeriodParameters.EventsPerSample = 1;
  PeriodParameters.Samples         = 1;

  // Stop any previous self-test waveform
  QtmuDcv_StopSelfTestWaveform(slot);

  // Set up the measurement
  qtmu->SetArmMode   (slot, channel, &ArmParameters);
  qtmu->SetPeriodMode(slot, channel, &PeriodParameters);

  // Wait for all of that to settle
	qtmu->WaitWithSlotWrite(1000 * 5, slot);

  QtmuDcv_StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD, QTMU_CHECKER_SELF_TEST_PERIOD/2.0, 0, DCMode);

  QtmuDcv_StartQtmu(slot, channel);

  double wait_time = QTMU_CHECKER_SELF_TEST_PERIOD*1000;
  //EVt_delay(wait_time,"QTMU Start",__FILE__,__LINE__);
#if 0
  tester->Wait(wait_time);
#endif

  // Check if the measurement has finished
  bool done = QtmuDcv_MeasurementStatus(slot, channel);
  struct timeval tStart;
  struct timeval tNow;
  gettimeofday( &tStart, NULL );
  while ( done == false )
  {
	done = QtmuDcv_MeasurementStatus(slot, channel);
	gettimeofday( &tNow, NULL );
	double lapseTime = (tNow.tv_sec - tStart.tv_sec) + ((tNow.tv_usec - tStart.tv_usec) * 1.0e-6);
	if ( lapseTime > wait_time )
	{
		break;
	}
  }

  bool pass = done;
  double measured_period = 0.0;
  if (pass)
  {
    // Read the measured value and the number of measurements obtained
    unsigned int *event_count = NULL;
    double *p_meas = NULL;

    QtmuDcv_ReadMeasurements(slot, channel, &num_measurements,  &event_count, &p_meas);

    delete[] event_count;
    if (num_measurements != 1) {
      pass = false;
    }
    if (p_meas == NULL) {
      pass = false;
    }
    else {
      measured_period = p_meas[0];
      if ((measured_period > maxPeriod) ||
          (measured_period < minPeriod))
      {
        pass = false;
      }
      delete[] p_meas;
    }
  }

  if (!EVt_CONNECTED_TO_TESTER)
  {
    done = true;
    num_measurements = 1;
    measured_period = setPeriod;
  }

  if (p_done)
    *p_done = done;
  if (p_num_measurements)
    *p_num_measurements = num_measurements;
  if (p_measured_period)
    *p_measured_period = measured_period;

  return pass;

} // end Qtmuck_SelfTestGoNoGo();


//------------------------------------------------------------------------------
// SelfTestPeriodMeasurement()
//------------------------------------------------------------------------------
void SelfTestPeriodMeasurement(
  UINT                        slot,
  UINT                        channel,
  eQtmuPath                   path,
  double                      set_period,
  bool                       *p_done,
  unsigned int               *p_num_measurements,
  double                     *p_measured_period,
  unsigned int                trigger)
{
  //QtmuArmParameters ArmParameters;
  //QtmuPeriodParameters PeriodParameters;
  //unsigned int *event_count;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  // Stop any previous self-test waveform
  QtmuDcv_StopSelfTestWaveform(slot);

  eQtmuSelfTestWaveformDCMode DCMode;
  double vohVal;
  double vtrig;
  double hystVal;

  switch (path) {
    case DirectPath:
    default:
      DCMode  = SelfTestLowVoltage;
      vohVal  = QTMU_CHECKER_SELFTEST_LOWVOLT_MID;
      vtrig   = QTMU_CHECKER_SELFTEST_LOWVOLT_MID;
      hystVal = QTMU_CHECKER_DIRECT_HYST;
      break;
    case IndirectPath:
      DCMode  = SelfTestLowVoltage;
      vohVal  = QTMU_CHECKER_SELFTEST_LOWVOLT_MID;
      vtrig   = QTMU_CHECKER_SELFTEST_LOWVOLT_MID;
      hystVal = QTMU_CHECKER_INDIRECT_HYST;
      break;
    case BufferedPath_25V:
      DCMode  = SelfTestHighVoltage;
      vohVal  = QTMU_CHECKER_SELFTEST_15VOLT_MID;
      vtrig   = QTMU_CHECKER_SELFTEST_15VOLT_MID;
      hystVal = QTMU_CHECKER_BUFFERED_25V_HYST;
      break;
    case BufferedPath_100V:
      DCMode  = SelfTestHighVoltage;
      vohVal  = QTMU_CHECKER_SELFTEST_15VOLT_MID;
      vtrig   = QTMU_CHECKER_SELFTEST_15VOLT_MID;
      hystVal = QTMU_CHECKER_BUFFERED_100V_HYST;
      break;
  }

  //int prevpass; // 1 = pass, 0 = fail, 2 = None of the above
  //int thispass;

  if (trigger) {
    qtmu->SetVtrig   (slot, trigger, vtrig);
    qtmu->SetTrigHyst(slot, trigger, hystVal);
  }

  qtmu->SetVoh(slot, channel, vohVal);
  qtmu->SetVohHyst(slot, channel, hystVal);

  Qtmuck_SelfTestGoNoGo(slot, channel, trigger, DCMode, 
    QTMU_CHECKER_SELF_TEST_PERIOD,
    p_done, p_num_measurements, p_measured_period);

} // end SelfTestPeriodMeasurement()


// SPR 118739:  Clear the self-test generator by running a single pulse, and
// leaving the output in a known (low) state.  This prevents gliches and false
// counts from affecting period test, event skip test, etc.
// The default value for DCMode should be the same value used in
// QtmuDcv_StartSelfTestWaveform -- see the header file to be sure they match.
void QtmuDcv_ClearSelfTestWaveform(UINT slot,
	double Period,
	double PulseWidth,
	eQtmuSelfTestWaveformDCMode DCMode)
{
	QtmuDcv_StartSelfTestWaveform(slot, Period, PulseWidth, 1 /* # pulses */, DCMode);
	qtmu->WaitWithSlotWrite(1000 * 2, slot);
}

void QtmuDcv_StartSelfTestWaveform(UINT slot, double Period, double PulseWidth, unsigned int NumberOfPulses, eQtmuSelfTestWaveformDCMode DCMode)
{
  QtmuSelfTestWaveformParameters Waveform;

  Waveform.Source         = SelfTestPulse;
  Waveform.DC_Mode        = DCMode;
  Waveform.Period         = Period;
  Waveform.PulseWidth     = PulseWidth;
  Waveform.NumberOfPulses = NumberOfPulses;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->StartSelfTestWaveform(slot, &Waveform);
  QtmuDcv_CheckDriverReturnValue("qtmu->StartSelfTestWaveform", qtmuRet, slot);

} // end QtmuDcv_StartSelfTestWaveform()


bool FindSignalInputForTrigger(
  unsigned int  trigger,
  eQtmuPath     path,
  eQtmuFilter   filter,
  unsigned int *signal)
{
  // Find the first signal input associated with the desired trigger
  unsigned int firstChan = (trigger - QTMU_SIGNAL_INPUTS_PER_BOARD)*2-1;
  unsigned int lastChan  = firstChan + 1;
  unsigned int channel;

  // Search both signal inputs associated with this trigger
  switch (path) {
  case DirectPath:
    for (channel = firstChan; channel <= lastChan; channel++)
    {
      // Check if the direct input connection is ok
      if (DirectPathConnectivity[channel]) {
        *signal = channel;
        return true;
      }
    }
    return false;
    break;
  case IndirectPath:
  case BufferedPath_25V:
  case BufferedPath_100V:
     for (channel = firstChan; channel <= lastChan; channel++)
     {
       if (FilteredPathConnectivity[channel][path][filter]) {
         *signal = channel;
         return true;
       }
     }
     return false;
     break;
  default:
    return false;
  }
} // end FindSignalInputForTrigger()


//---------------------------------------------------------------------
// Qtmuck_DirectPathFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_DirectPathFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;
  int channel;
  //unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Signal input Direct path function test");

  Qtmuck_ForceAllTests();

  for (channel = QTMU_SIGNAL1_A;
       (!RESET_PUSHED) &&
       channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
       channel++)
  {
      int testID = 0;

      sprintf(testChan, "%s",
        qtmu_channel_names[channel]);

      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll)
      {
        QtmuDcv_ConnectFilterPath(slot, channel, filter, path);

        /////////////////////////////////////////////////////////////
        // Try to make a period measurement before connecting to the calbus...
        // We should get a timeout

        done = false;
        num_measurements = 0;
        measured_period = 0.0;

        if (EVt_CONNECTED_TO_TESTER)
        {
          SelfTestPeriodMeasurement(slot, channel, path,
            QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
            &done, &num_measurements, &measured_period,
            /* trigger? */ 0);
        }

        // We expect the measurement *not* to be completed, or noise
        bool disconnect_pass = !done || (measured_period > 1.0);
        overall_pass &= disconnect_pass;

        {
          sprintf(msg, "%s - %s", testChan,
            "Path disconnect");
          tester->DLog(testID, msg, measured_period,
                       0.0, 0.0, U_s, "", slot, channel);
        }
        QtmuDcv_StopSelfTestWaveform(slot);

        /////////////////////////////////////////////////////////////////
        // Connect to the calbus and verify we can make a measurement
        /////////////////////////////////////////////////////////////////

        QtmuDcv_ConnectCalBusRelay(slot, channel);

        // Make a period measurement to verify connectivity
        if (EVt_CONNECTED_TO_TESTER)
        {
          SelfTestPeriodMeasurement(slot, channel, path,
            QTMU_CHECKER_SELF_TEST_PERIOD,
            &done, &num_measurements, &measured_period, /* trigger? */ 0);
        }
        else {
          done = true;
          num_measurements = 1;
          measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
        }

        sprintf(msg, "%s - %s", testChan,
          "Measured Period");

        bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                      QTMU_CHECKER_MIN_TEST_PERIOD,
                                      QTMU_CHECKER_MAX_TEST_PERIOD,
                                      U_s, "", slot, channel);

        // Expect exactly 1 measurement, and for it to be done by now
        test_pass &= (done && (num_measurements == 1));
        if (!test_pass)
        {
          sprintf(msg, "%s - %s", testChan,
            "Measurement done");
          test_pass &= tester->DLog(AUTONUM, msg, done,
                                    TRUE, TRUE, U_INT, "", slot, channel);
        } // end (!done)

        overall_pass &= test_pass;
        DirectPathConnectivity[channel] &= test_pass;

        // Loop the measurement on fail (or pass), if requested via Opvar.
        BEGIN_DEBUG_LOOP(overall_pass)
        {
          SelfTestPeriodMeasurement(slot, channel, path,
            QTMU_CHECKER_SELF_TEST_PERIOD,
            &done, &num_measurements, &measured_period, /* trigger? */ 0);
        }
        END_DEBUG_LOOP;

        QtmuDcv_DisconnectPath(slot, channel);

      } // end if (Connectivity[])
  } // end for (channel)

  return (overall_pass);

} // end Qtmuck_DirectPathFunctionTest()


//---------------------------------------------------------------------
// Qtmuck_IndirectPathFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_IndirectPathFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = IndirectPath;
  int channel;
  //unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Signal input Indirect path function test");

  Qtmuck_ForceAllTests();

  for (channel = QTMU_SIGNAL1_A;
       (!RESET_PUSHED) &&
       channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
       channel++)
  {

     // Filter loop
     for (filter = Filter100KHz;
          (!RESET_PUSHED) &&
          filter <= Filter10MHz;
          filter++)
     {
        int testID = 0 + 10000*filter;

        sprintf(testChan, "%s - %s",
          qtmu_channel_names[channel],
          qtmu_filter_names[filter]);

        // Only perform this test on channels that (so far) have connectivity
        if (FilteredPathConnectivity[channel][path][filter] || ForceAll)
        {
          QtmuDcv_ConnectFilterPath(slot, channel, filter, path);

          /////////////////////////////////////////////////////////////
          // Try to make a period measurement before connecting to the calbus...
          // We should get a timeout

          done = false;
          num_measurements = 0;
          measured_period = 0.0;

          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }

          // We expect the measurement *not* to be completed, or noise
          bool disconnect_pass = !done || (measured_period > 1.0);
          overall_pass &= disconnect_pass;

          {
            sprintf(msg, "%s - %s", testChan,
              "Path disconnect");

            tester->DLog(testID, msg, measured_period, 0.0, 0.0, U_s, "", slot, channel);
          }
          QtmuDcv_StopSelfTestWaveform(slot);

          /////////////////////////////////////////////////////////////////
          // Connect to the calbus and verify we can make a measurement
          /////////////////////////////////////////////////////////////////

          QtmuDcv_ConnectCalBusRelay(slot, channel);

          // Make a period measurement to verify connectivity
          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }
          else {
            done = true;
            num_measurements = 1;
            measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
          }

          sprintf(msg, "%s - %s", testChan,
            "Measured Period");
          bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                        QTMU_CHECKER_MIN_TEST_PERIOD,
                                        QTMU_CHECKER_MAX_TEST_PERIOD,
                                        U_s, "", slot, channel);

          // Expect exactly 1 measurement, and for it to be done by now
          test_pass &= (done && (num_measurements == 1));
          if (!test_pass)
          {
            sprintf(msg, "%s - %s", testChan,
              "Measurement done");
            test_pass &= tester->DLog(AUTONUM, msg, done,
                                      TRUE, TRUE, U_INT, "", slot, channel);
          } // end (!done)

          overall_pass &= test_pass;
          FilteredPathConnectivity[channel][path][filter] &= test_pass;

          BEGIN_FILTER_DEBUG_LOOP(overall_pass, filter)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }
          END_FILTER_DEBUG_LOOP;

          QtmuDcv_DisconnectPath(slot, channel);

        } // end if (Connectivity[])
     } // end for (filter)
  } // end for (channel)

  return (overall_pass);

} // end Qtmuck_IndirectPathFunctionTest()


//---------------------------------------------------------------------
// Qtmuck_LowV_SelfTest_Circuit
//---------------------------------------------------------------------
bool Qtmuck_LowV_SelfTest_Circuit(UINT slot)
{
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: SelfTest LowV Buffer test");

  /////////////////////////////////////////////////////////////////////
  // Connect Qtmu and OVI channel to backplane

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_ConnectCalbusToBackplane(slot);

  /////////////////////////////////////////////////////////////////////
  // Selftest (calbus) Leakage

  // Set the OVI to 0 before switching the selftest connections
  g_pmu->force(g_slot, g_pmuChan2,
               0.0,16.0, 
               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Open the selftest fets and relays, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LEAKAGE_VOLTAGE,16.0, 
               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);

  {
    char msg[512];
    sprintf(msg, "Selftest Buffer Leakage @%gV",
      QTMU_SELFTEST_LEAKAGE_VOLTAGE);
    double measI = QtmuDcv_OviMeasureCurrent();
    if (!EVt_CONNECTED_TO_TESTER)
      measI = QTMU_SELFTEST_BUFFER_LEAKAGE_TGT;
    overall_pass &= tester->DLog(0, msg, measI,
                                 QTMU_SELFTEST_BUFFER_LEAKAGE_MIN,
                                 QTMU_SELFTEST_BUFFER_LEAKAGE_MAX,
                                 U_A, "", slot, TR_NO_INT);
  }

  /////////////////////////////////////////////////////////////////////
  // LowV Selftest - VOL

  // Set the OVI to 0 before switching the selftest connections
  
  g_pmu->force(g_slot, g_pmuChan2,
               0.0,16.0, 
               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Close the LowV output fet, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestLowVoltage, 0);

  double iVal = QTMU_SELFTEST_LOWV_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0, 
               iVal,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "LowV Selftest Buffer VOL @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_LOWV_BUFFER_VOL_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOL_MIN,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOL_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0, 
               0.0,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////
  // LowV Selftest - VOH

  // LowV output fet is already closed; drive high
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestLowVoltage, 3);

  iVal = -QTMU_SELFTEST_LOWV_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0, 
               iVal,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "LowV Selftest Buffer VOH @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_LOWV_BUFFER_VOH_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOH_MIN,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOH_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0, 
               0.0,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////

  // Drive low and disconnect Selftest
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  // Disconnect the OVI
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return (overall_pass);

} // end Qtmuck_LowV_SelfTest_Circuit()

#if 0
//---------------------------------------------------------------------
// QTMPXck_LowV_SelfTest_Circuit - Osprey version
//---------------------------------------------------------------------
bool QTMPXck_LowV_SelfTest_Circuit(UINT slot)
{
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: SelfTest LowV Buffer test");

  /////////////////////////////////////////////////////////////////////
  // Connect Qtmu and OVI channel to backplane

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  g_pmu->gate_off(g_slot, g_pmuChan2);

  // Set the OVI to 0 before switching the selftest connections
  g_pmu->force(g_slot, g_pmuChan2,
               0.0,16.0,
               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
               DcvPmu::ForceVoltage);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_ConnectCalbusToBackplane(slot);

  /////////////////////////////////////////////////////////////////////
  // Selftest (calbus) Leakage

//  // Set the OVI to 0 before switching the selftest connections
//  g_pmu->force(g_slot, g_pmuChan2,
//               0.0,16.0,
//               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
//               DcvPmu::ForceVoltage);
//  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);
  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Open the selftest fets and relays, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

//  g_pmu->force(g_slot, g_pmuChan2,
//               QTMU_SELFTEST_LEAKAGE_VOLTAGE,16.0,
//               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
//               DcvPmu::ForceVoltage);
//  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
  g_pmu->force(g_slot, g_pmuChan2,
               5.0,16.0,
               1e-6,10e-6,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  {
    char msg[512];
    sprintf(msg, "Selftest Buffer Leakage @%gV",
      QTMU_SELFTEST_LEAKAGE_VOLTAGE);
//    double measI = QtmuDcv_OviMeasureCurrent();
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = 5.0;
    overall_pass &= tester->DLog(0, msg, measV,
                                 4.5,
                                 7.0,
                                 U_A, "", slot, TR_NO_INT);
  }

  /////////////////////////////////////////////////////////////////////
  // LowV Selftest - VOL

  // Set the OVI to 0 before switching the selftest connections

//  g_pmu->force(g_slot, g_pmuChan2,
//               0.0,16.0,
//               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
//               DcvPmu::ForceVoltage);
//  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);
  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Close the LowV output fet, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestLowVoltage, 0);

  double iVal = QTMU_SELFTEST_LOWV_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               iVal,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "LowV Selftest Buffer VOL @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_LOWV_BUFFER_VOL_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOL_MIN,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOL_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               0.01e-6,100e-6,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////
  // LowV Selftest - VOH

  // LowV output fet is already closed; drive high
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestLowVoltage, 3);

  iVal = -QTMU_SELFTEST_LOWV_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               iVal,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "LowV Selftest Buffer VOH @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_LOWV_BUFFER_VOH_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOH_MIN,
                                 QTMU_SELFTEST_LOWV_BUFFER_VOH_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               0.01e-6,100e-6,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////

  // Drive low and disconnect Selftest
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  // Disconnect the OVI
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return (overall_pass);

} // end QTMPXck_LowV_SelfTest_Circuit()
#endif

//---------------------------------------------------------------------
// Qtmuck_HighV_SelfTest_Circuit
//---------------------------------------------------------------------
bool Qtmuck_HighV_SelfTest_Circuit(UINT slot)
{
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: SelfTest HighV Buffer test");

  /////////////////////////////////////////////////////////////////////
  // Connect Qtmu and OVI channel to backplane

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_ConnectCalbusToBackplane(slot);

  /////////////////////////////////////////////////////////////////////
  // HighV Selftest - VOL

  // Set the OVI to 0 before switching the selftest connections
  g_pmu->force(g_slot, g_pmuChan2,
               0.0,16.0, 
               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);

  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Close the HighV output fet, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighVoltage, 0);

  double iVal = QTMU_SELFTEST_HIGHV_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_HI,16.0, 
               iVal,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "HighV Selftest Buffer VOL @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHV_BUFFER_VOL_TGT;
    overall_pass &= tester->DLog(0, msg, measV,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOL_MIN,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOL_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_HI,16.0, 
               0.0,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////
  // HighV Selftest - VOH

  // HighV output fet is already closed; drive high
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighVoltage, 3);

  iVal = -QTMU_SELFTEST_HIGHV_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_HI,16.0, 
               iVal,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "HighV Selftest Buffer VOH @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHV_BUFFER_VOH_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOH_MIN,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOH_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_HI,16.0, 
               0.0,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////

  // Drive low and disconnect Selftest
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  // Disconnect the OVI
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return (overall_pass);

} // end Qtmuck_HighV_SelfTest_Circuit()

#if 0
//---------------------------------------------------------------------
// QTMPXck_HighV_SelfTest_Circuit - Osprey version
//---------------------------------------------------------------------
bool QTMPXck_HighV_SelfTest_Circuit(UINT slot)
{
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: SelfTest HighV Buffer test");

  /////////////////////////////////////////////////////////////////////
  // Connect Qtmu and OVI channel to backplane

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  g_pmu->gate_off(g_slot, g_pmuChan2);
  // Set the OVI to 0 before switching the selftest connections
  g_pmu->force(g_slot, g_pmuChan2,
               0.0,16.0,
               QTMU_SELFTEST_LEAKAGE_ICLAMP,0.1,
               DcvPmu::ForceVoltage);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_ConnectCalbusToBackplane(slot);

  /////////////////////////////////////////////////////////////////////
  // HighV Selftest - VOL

//  // Set the OVI to 0 before switching the selftest connections
//  g_pmu->force(g_slot, g_pmuChan2,
//               0.0,16.0,
//               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
//               DcvPmu::ForceVoltage);
//  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);

  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Close the HighV output fet, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighVoltage, 0);

  double iVal = QTMU_SELFTEST_HIGHV_BUFFER_CURRENT;

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_HI,16.0,
               iVal,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "HighV Selftest Buffer VOL @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHV_BUFFER_VOL_TGT;
    overall_pass &= tester->DLog(0, msg, measV,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOL_MIN,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOL_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               0.01e-6,100e-6,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////
  // HighV Selftest - VOH

  // HighV output fet is already closed; drive high
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighVoltage, 3);

  iVal = -QTMU_SELFTEST_HIGHV_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHV_BUFFER_VCLAMP_HI,16.0,
               iVal,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  {
    char msg[512];
    sprintf(msg, "HighV Selftest Buffer VOH @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHV_BUFFER_VOH_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOH_MIN,
                                 QTMU_SELFTEST_HIGHV_BUFFER_VOH_MAX,
                                 U_V, "", slot, TR_NO_INT);

  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               0.01e-6,100e-6,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  /////////////////////////////////////////////////////////////////////

  // Drive low and disconnect Selftest
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  // Disconnect the OVI
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return (overall_pass);

} // end QTMPXck_HighV_SelfTest_Circuit()
#endif

//---------------------------------------------------------------------
// Qtmuck_HighI_SelfTest_Circuit
//---------------------------------------------------------------------
bool Qtmuck_HighI_SelfTest_Circuit(UINT slot)
{
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: SelfTest HighI Relay test");

  /////////////////////////////////////////////////////////////////////
  // Connect Qtmu and OVI channel to backplane

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_ConnectCalbusToBackplane(slot);

  /////////////////////////////////////////////////////////////////////
  // HighI Selftest - VOL

  // Set the OVI to 0 before switching the selftest connections
  g_pmu->force(g_slot, g_pmuChan2,
               0.0,16.0, 
               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
               DcvPmu::ForceVoltage);
  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);

  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Close the HighI output relay, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighCurrent, 0);

  double iVal = QTMU_SELFTEST_HIGHI_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHI_BUFFER_VCLAMP_HI,16.0, 
               iVal,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  // Do not BreakOnFail here -- DC current is too high.
  //DiagCriteria::bp_disableBreakPts();
  DCV::GenericDlog::bp_disableBreakPts();
  {
    char msg[512];
    sprintf(msg, "HighI Selftest Buffer VOL @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHI_BUFFER_VOL_TGT;
    overall_pass &= tester->DLog(0, msg, measV,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOL_MIN,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOL_MAX,
                                 U_V, "", slot, TR_NO_INT);
  }


  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHI_BUFFER_VCLAMP_HI,16.0, 
               0.0,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  //DiagCriteria::bp_enableBreakPts();
  DCV::GenericDlog::bp_enableBreakPts();

  /////////////////////////////////////////////////////////////////////
  // HighI Selftest - VOH

  // HighI output relay is already closed; drive high
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighCurrent, 3);

  iVal = -QTMU_SELFTEST_HIGHI_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHI_BUFFER_VCLAMP_HI,16.0, 
               iVal,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  // Do not BreakOnFail here -- DC current is too high.
  //DiagCriteria::bp_disableBreakPts();
  DCV::GenericDlog::bp_disableBreakPts();
  {
    char msg[512];
    sprintf(msg, "HighI Selftest Buffer VOH @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHI_BUFFER_VOH_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOH_MIN,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOH_MAX,
                                 U_V, "", slot, TR_NO_INT);
  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0, 
               0.0,1.0,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  //DiagCriteria::bp_enableBreakPts();
  DCV::GenericDlog::bp_enableBreakPts();

  /////////////////////////////////////////////////////////////////////

  // Drive low and disconnect Selftest
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  // Disconnect the OVI
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return (overall_pass);

} // end Qtmuck_HighI_SelfTest_Circuit()

#if 0
//---------------------------------------------------------------------
// QTMPXck_HighI_SelfTest_Circuit - Osprey version
//---------------------------------------------------------------------
bool QTMPXck_HighI_SelfTest_Circuit(UINT slot)
{
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: SelfTest HighI Relay test");

  /////////////////////////////////////////////////////////////////////
  // Connect Qtmu and OVI channel to backplane

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  g_pmu->gate_off(g_slot, g_pmuChan2);
  // Set the OVI to 0 before switching the selftest connections
  g_pmu->force(g_slot, g_pmuChan2,
               0.0,16.0,
               QTMU_SELFTEST_LEAKAGE_ICLAMP,0.1,
               DcvPmu::ForceVoltage);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_ConnectCalbusToBackplane(slot);

  /////////////////////////////////////////////////////////////////////
  // HighI Selftest - VOL

  // Set the OVI to 0 before switching the selftest connections
//  g_pmu->force(g_slot, g_pmuChan2,
//               0.0,16.0,
//               QTMU_SELFTEST_LEAKAGE_ICLAMP,1.0,
//               DcvPmu::ForceVoltage);
//  g_pmu->set_measure_mode_current(g_slot,g_pmuChan2,1.0);

  g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Close the HighI output relay, drive low
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighCurrent, 0);

  double iVal = QTMU_SELFTEST_HIGHI_BUFFER_CURRENT;

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHI_BUFFER_VCLAMP_HI,16.0,
               iVal,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->gate_on(g_slot, g_pmuChan2);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  // Do not BreakOnFail here -- DC current is too high.
  //DiagCriteria::bp_disableBreakPts();
  DCV::GenericDlog::bp_disableBreakPts();
  {
    char msg[512];
    sprintf(msg, "HighI Selftest Buffer VOL @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHI_BUFFER_VOL_TGT;
    overall_pass &= tester->DLog(0, msg, measV,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOL_MIN,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOL_MAX,
                                 U_V, "", slot, TR_NO_INT);
  }


  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               0.01e-6,100e-6,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  //DiagCriteria::bp_enableBreakPts();
  DCV::GenericDlog::bp_enableBreakPts();

  /////////////////////////////////////////////////////////////////////
  // HighI Selftest - VOH

  // HighI output relay is already closed; drive high
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestHighCurrent, 3);

  iVal = -QTMU_SELFTEST_HIGHI_BUFFER_CURRENT;

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_HIGHI_BUFFER_VCLAMP_HI,16.0,
               iVal,0.1,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  // Do not BreakOnFail here -- DC current is too high.
  //DiagCriteria::bp_disableBreakPts();
  DCV::GenericDlog::bp_disableBreakPts();
  {
    char msg[512];
    sprintf(msg, "HighI Selftest Buffer VOH @%gmA",
      1000.0 * iVal);
    double measV = QtmuDcv_OviMeasureVoltage();
    if (!EVt_CONNECTED_TO_TESTER)
      measV = QTMU_SELFTEST_HIGHI_BUFFER_VOH_TGT;
    overall_pass &= tester->DLog(AUTONUM, msg, measV,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOH_MIN,
                                 QTMU_SELFTEST_HIGHI_BUFFER_VOH_MAX,
                                 U_V, "", slot, TR_NO_INT);
  }

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_SELFTEST_LOWV_BUFFER_VCLAMP_HI,16.0,
               0.01e-6,100e-6,
               DcvPmu::ForceCurrent);
  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

  //DiagCriteria::bp_enableBreakPts();
  DCV::GenericDlog::bp_enableBreakPts();

  /////////////////////////////////////////////////////////////////////

  // Drive low and disconnect Selftest
  QtmuDcv_SelfTestControl(slot, QtmuDcv_SelfTestDisconnect, 0);

  // Disconnect the OVI
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return (overall_pass);

} // end QTMPXck_HighI_SelfTest_Circuit()
#endif

//---------------------------------------------------------------------
// Qtmuck_BufferedPath25VFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_BufferedPath25VFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = BufferedPath_25V;
  int channel;
  //unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Signal input 25V path function test");

  Qtmuck_ForceAllTests();

  for (channel = QTMU_SIGNAL1_A;
       (!RESET_PUSHED) &&
       channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
       channel++)
  {

     // Filter loop
     for (filter = Filter100KHz;
          (!RESET_PUSHED) &&
          filter <= Filter10MHz;
          filter++)
     {
        int testID = 0 + 10000*filter;

        sprintf(testChan, "%s - %s",
          qtmu_channel_names[channel],
          qtmu_filter_names[filter]);

        // Only perform this test on channels that (so far) have connectivity
        if (FilteredPathConnectivity[channel][path][filter] || ForceAll)
        {
          QtmuDcv_ConnectFilterPath(slot, channel, filter, path);

          /////////////////////////////////////////////////////////////
          // Try to make a period measurement before connecting to the calbus...
          // We should get a timeout

          done = false;
          num_measurements = 0;
          measured_period = 0.0;

          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }

          // We expect the measurement *not* to be completed, or noise
          bool disconnect_pass = !done || (measured_period > 1.0);
          overall_pass &= disconnect_pass;

          {
            sprintf(msg, "%s - %s", testChan,
              "Path disconnect");

            tester->DLog(testID, msg, measured_period,
                         0.0, 0.0, U_s, "", slot, channel);

          }
          QtmuDcv_StopSelfTestWaveform(slot);

          /////////////////////////////////////////////////////////////////
          // Connect to the calbus and verify we can make a measurement
          /////////////////////////////////////////////////////////////////

          QtmuDcv_ConnectCalBusRelay(slot, channel);

          // Make a period measurement to verify connectivity
          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }
          else {
            done = true;
            num_measurements = 1;
            measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
          }

          sprintf(msg, "%s - %s", testChan,
            "Measured Period");
           bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                         QTMU_CHECKER_MIN_TEST_PERIOD,
                                         QTMU_CHECKER_MAX_TEST_PERIOD,
                                         U_s, "", slot, channel);

          // Expect exactly 1 measurement, and for it to be done by now
          test_pass &= (done && (num_measurements == 1));
          if (!test_pass)
          {
            sprintf(msg, "%s - %s", testChan,
              "Measurement done");
            test_pass &= tester->DLog(AUTONUM, msg, done,
                                      TRUE, TRUE, U_INT, "", slot, channel);
          } // end (!done)

          overall_pass &= test_pass;
          FilteredPathConnectivity[channel][path][filter] &= test_pass;

          BEGIN_FILTER_DEBUG_LOOP(overall_pass, filter)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }
          END_FILTER_DEBUG_LOOP;

          QtmuDcv_DisconnectPath(slot, channel);

        } // end if (Connectivity[])
     } // end for (filter)
  } // end for (channel)

  return (overall_pass);

} // end Qtmuck_BufferedPath25VFunctionTest()


//---------------------------------------------------------------------
// Qtmuck_BufferedPath100VFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_BufferedPath100VFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = BufferedPath_100V;
  int channel;
  //unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Signal input 100V path function test");

  Qtmuck_ForceAllTests();

  for (channel = QTMU_SIGNAL1_A;
       (!RESET_PUSHED) &&
       channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
       channel++)
  {

     // Filter loop
     for (filter = Filter100KHz;
          (!RESET_PUSHED) &&
          filter <= Filter10MHz;
          filter++)
     {
        int testID = 0 + 10000*filter;

        sprintf(testChan, "%s - %s",
          qtmu_channel_names[channel],
          qtmu_filter_names[filter]);

        // Only perform this test on channels that (so far) have connectivity
        if (FilteredPathConnectivity[channel][path][filter] || ForceAll)
        {
          QtmuDcv_ConnectFilterPath(slot, channel, filter, path);

          /////////////////////////////////////////////////////////////
          // Try to make a period measurement before connecting to the calbus...
          // We should get a timeout

          done = false;
          num_measurements = 0;
          measured_period = 0.0;

          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }

          // We expect the measurement *not* to be completed, or noise
          bool disconnect_pass = !done || (measured_period > 1.0);
          overall_pass &= disconnect_pass;

          {
            sprintf(msg, "%s - %s", testChan,
              "Path disconnect");

            tester->DLog(testID, msg, measured_period,
                         0.0, 0.0, U_s, "", slot, channel);

          }
          QtmuDcv_StopSelfTestWaveform(slot);

          /////////////////////////////////////////////////////////////////
          // Connect to the calbus and verify we can make a measurement
          /////////////////////////////////////////////////////////////////

          QtmuDcv_ConnectCalBusRelay(slot, channel);

          // Make a period measurement to verify connectivity
          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }
          else {
            done = true;
            num_measurements = 1;
            measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
          }

          sprintf(msg, "%s - %s", testChan,
            "Measured Period");
          bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                        QTMU_CHECKER_MIN_TEST_PERIOD,
                                        QTMU_CHECKER_MAX_TEST_PERIOD,
                                        U_s, "", slot, channel);

          // Expect exactly 1 measurement, and for it to be done by now
          test_pass &= (done && (num_measurements == 1));
          if (!test_pass)
          {
            sprintf(msg, "%s - %s", testChan,
              "Measurement done");
            test_pass &= tester->DLog(AUTONUM, msg, done,
                                      TRUE, TRUE, U_INT, "", slot, channel);
          } // end (!done)

          overall_pass &= test_pass;
          FilteredPathConnectivity[channel][path][filter] &= test_pass;

          BEGIN_FILTER_DEBUG_LOOP(overall_pass, filter)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ 0);
          }
          END_FILTER_DEBUG_LOOP;

          QtmuDcv_DisconnectPath(slot, channel);

        } // end if (Connectivity[])
     } // end for (filter)
  } // end for (channel)

  return (overall_pass);

} // end Qtmuck_BufferedPath100VFunctionTest()


//---------------------------------------------------------------------
// Qtmuck_DirectTriggerFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_DirectTriggerFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;
  unsigned int channel;
  unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Trigger input Direct path function test");

  Qtmuck_ForceAllTests();

  for (trigger = QTMU_TRIGGER1;
       (!RESET_PUSHED) &&
       trigger <= QTMU_TRIGGER4;
       trigger++)
  {
    int testID = 0;

    // Check if we can find a signal input associated with this trigger path
    // that has passed connectivity so far
    if (FindSignalInputForTrigger(trigger, path, FilterNotSpecified, &channel))
    {
     // Connect the available signal input to the calbus
     QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
     QtmuDcv_ConnectCalBusRelay(slot, channel);

     // Filter loop
     filter = FilterNotSpecified;
     {
        sprintf(testChan, "%s",
          qtmu_channel_names[trigger]);

        // Only perform this test on channels that (so far) have connectivity
        if (DirectPathConnectivity[trigger] || ForceAll)
        {
          QtmuDcv_ConnectFilterPath(slot, trigger, filter, path);

          /////////////////////////////////////////////////////////////
          // Try to make a period measurement before connecting to the calbus...
          // We should get a timeout

          done = false;
          num_measurements = 0;
          measured_period = 0.0;

          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }

          // We expect the measurement *not* to be completed, or noise
          bool disconnect_pass = !done || (measured_period > 1.0);
          overall_pass &= disconnect_pass;

          {
            sprintf(msg, "%s - %s", testChan,
              "Path disconnect");

            tester->DLog(testID, msg, measured_period,
                         0.0, 0.0, U_s, "", slot, static_cast<int>(trigger));

          }
          QtmuDcv_StopSelfTestWaveform(slot);

          /////////////////////////////////////////////////////////////////
          // Connect to the calbus and verify we can make a measurement
          /////////////////////////////////////////////////////////////////

          QtmuDcv_ConnectCalBusRelay(slot, trigger);

          // Make a period measurement to verify connectivity
          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          else {
            done = true;
            num_measurements = 1;
            measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
          }

          sprintf(msg, "%s - %s", testChan,
            "Measured Period");
          bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                        QTMU_CHECKER_MIN_TEST_PERIOD,
                                        QTMU_CHECKER_MAX_TEST_PERIOD,
                                        U_s, "", slot, static_cast<int>(trigger));

          // Expect exactly 1 measurement, and for it to be done by now
          test_pass &= (done && (num_measurements == 1));
          if (!test_pass)
          {
            sprintf(msg, "%s - %s", testChan,
              "Measurement done");
            test_pass &= tester->DLog(AUTONUM, msg, done,
                                      TRUE, TRUE, U_INT, "", slot, static_cast<int>(trigger));

            sprintf(msg, "%s - Using %s", testChan,
              qtmu_channel_names[channel]);
            test_pass &= tester->DLog(AUTONUM, msg, static_cast<int>(channel),
                                      static_cast<int>(trigger),
                                      static_cast<int>(trigger),
                                      U_INT, "", slot, channel);
            // DLog overloaded with int and double params. channel and trigger are unsigned int.
            // To avoid ambiguous function call error static_cast<int> is used.

          } // end (!done)

          overall_pass &= test_pass;
          DirectPathConnectivity[trigger] &= test_pass;

          BEGIN_DEBUG_LOOP(overall_pass)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          END_DEBUG_LOOP;

          QtmuDcv_DisconnectPath(slot, trigger);

        } // end if (Connectivity[])
     } // end for (filter)

     QtmuDcv_DisconnectPath(slot, channel);

    } // end if (FindSignalInputForTrigger)
    else {
      // There is no associated start/stop path that passed connectivity
      // We can't test the trigger path, so assume it has no connectivity either
      sprintf(testChan, "%s",
        qtmu_channel_names[trigger]);
      sprintf(msg, "%s - %s", testChan,
        "Skipped: no passing Start/Stop signal");
      tester->DLog(testID, msg, 0.0,
                   QTMU_CHECKER_MIN_TEST_PERIOD,
                   QTMU_CHECKER_MAX_TEST_PERIOD,
                   U_s, "", slot, static_cast<int>(trigger));
      DirectPathConnectivity[trigger] = false;
      overall_pass = false;

    } // end else (!FindSignalInputForTrigger())

  } // end for (trigger)

  return (overall_pass);

} // end Qtmuck_DirectTriggerFunctionTest()


//---------------------------------------------------------------------
// Qtmuck_IndirectTriggerFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_IndirectTriggerFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = IndirectPath;
  unsigned int channel;
  unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Trigger input Indirect path function test");

  Qtmuck_ForceAllTests();

  for (trigger = QTMU_TRIGGER1;
       (!RESET_PUSHED) &&
       trigger <= QTMU_TRIGGER4;
       trigger++)
  {

    // Check if we can find a signal input associated with this trigger path
    // that has passed connectivity so far
    if (FindSignalInputForTrigger(trigger, IndirectPath, Filter10MHz, &channel))
    {
     // Connect the available signal input to the calbus
     QtmuDcv_ConnectFilterPath(slot, channel, Filter10MHz, path);
     QtmuDcv_ConnectCalBusRelay(slot, channel);

     // Filter loop
     for (filter = Filter100KHz;
          filter <= Filter10MHz;
          filter++)
     {
        int testID = 0 + 10000*filter;

        sprintf(testChan, "%s - %s",
          qtmu_channel_names[trigger],
          qtmu_filter_names[filter]);

        // Only perform this test on channels that (so far) have connectivity
        if (FilteredPathConnectivity[trigger][path][filter] || ForceAll)
        {
          QtmuDcv_ConnectFilterPath(slot, trigger, filter, path);

          /////////////////////////////////////////////////////////////
          // Try to make a period measurement before connecting to the calbus...
          // We should get a timeout

          done = false;
          num_measurements = 0;
          measured_period = 0.0;

          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }

          // We expect the measurement *not* to be completed, or noise
          bool disconnect_pass = !done || (measured_period > 1.0);
          overall_pass &= disconnect_pass;

          {
            sprintf(msg, "%s - %s", testChan,
              "Path disconnect");

            tester->DLog(testID, msg, measured_period,
                         0.0, 0.0, U_s, "", slot, static_cast<int>(trigger));

          }
          QtmuDcv_StopSelfTestWaveform(slot);

          /////////////////////////////////////////////////////////////////
          // Connect to the calbus and verify we can make a measurement
          /////////////////////////////////////////////////////////////////

          QtmuDcv_ConnectCalBusRelay(slot, trigger);

          // Make a period measurement to verify connectivity
          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          else {
            done = true;
            num_measurements = 1;
            measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
          }

          sprintf(msg, "%s - %s", testChan,
            "Measured Period");
          bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                        QTMU_CHECKER_MIN_TEST_PERIOD,
                                        QTMU_CHECKER_MAX_TEST_PERIOD,
                                        U_s, "", slot, static_cast<int>(trigger));

          // Expect exactly 1 measurement, and for it to be done by now
          test_pass &= (done && (num_measurements == 1));
          if (!test_pass)
          {
            sprintf(msg, "%s - %s", testChan,
              "Measurement done");
            test_pass &= tester->DLog(AUTONUM, msg, done,
                                      TRUE, TRUE, U_INT, "", slot, static_cast<int>(trigger));

            sprintf(msg, "%s - Using %s", testChan,
              qtmu_channel_names[channel]);
            test_pass &= tester->DLog(AUTONUM, msg, static_cast<int>(channel),
                                      static_cast<int>(trigger),
                                      static_cast<int>(trigger),
                                      U_INT, "", slot, static_cast<int>(trigger));
            // DLog overloaded with int and double params. channel and trigger are unsigned int.
            // To avoid ambiguous function call error static_cast<int> is used.

          } // end (!done)

          overall_pass &= test_pass;
          FilteredPathConnectivity[trigger][path][filter] &= test_pass;

          BEGIN_FILTER_DEBUG_LOOP(overall_pass, filter)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          END_FILTER_DEBUG_LOOP;

          QtmuDcv_DisconnectPath(slot, trigger);

        } // end if (Connectivity[])
     } // end for (filter)

     QtmuDcv_DisconnectPath(slot, channel);

    } // end if (FindSignalInputForTrigger)
    else {
      // There is no associated start/stop path that passed connectivity
      // We can't test the trigger path, so assume it has no connectivity either
      sprintf(testChan, "%s",
        qtmu_channel_names[trigger]);
      sprintf(msg, "%s - %s", testChan,
        "Skipped: no passing Start/Stop signal");
      tester->DLog(0, msg, 0.0,
                   QTMU_CHECKER_MIN_TEST_PERIOD,
                   QTMU_CHECKER_MAX_TEST_PERIOD,
                   U_s, "", slot, static_cast<int>(trigger));
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
        FilteredPathConnectivity[trigger][path][filter] = false;
      }
    } // end else (!FindSignalInputForTrigger())
  } // end for (trigger)

  return (overall_pass);

} // end Qtmuck_IndirectTriggerFunctionTest()


//---------------------------------------------------------------------
// Qtmuck_Buffered25VTriggerFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_Buffered25VTriggerFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = BufferedPath_25V;
  unsigned int channel;
  unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Trigger input 25V path function test");

  Qtmuck_ForceAllTests();

  for (trigger = QTMU_TRIGGER1;
       (!RESET_PUSHED) &&
       trigger <= QTMU_TRIGGER4;
       trigger++)
  {

    // Check if we can find a signal input associated with this trigger path
    // that has passed connectivity so far
    if (FindSignalInputForTrigger(trigger, path, Filter10MHz, &channel))
    {
     QtmuDcv_ConnectFilterPath(slot, channel, Filter10MHz, path);
     QtmuDcv_ConnectCalBusRelay(slot, channel);

     // Filter loop
     for (filter = Filter100KHz;
          filter <= Filter10MHz;
          filter++)
     {
        int testID = 0 + 10000*filter;

        sprintf(testChan, "%s - %s",
          qtmu_channel_names[trigger],
          qtmu_filter_names[filter]);

        // Only perform this test on channels that (so far) have connectivity
        if (FilteredPathConnectivity[trigger][path][filter] || ForceAll)
        {
          QtmuDcv_ConnectFilterPath(slot, trigger, filter, path);

          /////////////////////////////////////////////////////////////
          // Try to make a period measurement before connecting to the calbus...
          // We should get a timeout

          done = false;
          num_measurements = 0;
          measured_period = 0.0;

          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }

          // We expect the measurement *not* to be completed, or noise
          bool disconnect_pass = !done || (measured_period > 1.0);
          overall_pass &= disconnect_pass;

          {
            sprintf(msg, "%s - %s", testChan,
              "Path disconnect");

            tester->DLog(testID, msg, measured_period,
                         0.0, 0.0, U_s, "", slot, static_cast<int>(trigger));

          }
          QtmuDcv_StopSelfTestWaveform(slot);

          /////////////////////////////////////////////////////////////////
          // Connect to the calbus and verify we can make a measurement
          /////////////////////////////////////////////////////////////////

          QtmuDcv_ConnectCalBusRelay(slot, trigger);

          // Make a period measurement to verify connectivity
          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          else {
            done = true;
            num_measurements = 1;
            measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
          }

          sprintf(msg, "%s - %s", testChan,
            "Measured Period");
          bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                        QTMU_CHECKER_MIN_TEST_PERIOD,
                                        QTMU_CHECKER_MAX_TEST_PERIOD,
                                        U_s, "", slot, static_cast<int>(trigger));

          // Expect exactly 1 measurement, and for it to be done by now
          test_pass &= (done && (num_measurements == 1));
          if (!test_pass)
          {
            sprintf(msg, "%s - %s", testChan,
              "Measurement done");
            test_pass &= tester->DLog(AUTONUM, msg, done,
                                      TRUE, TRUE, U_INT, "", slot, static_cast<int>(trigger));

            sprintf(msg, "%s - Using %s", testChan,
              qtmu_channel_names[channel]);
            test_pass &= tester->DLog(AUTONUM, msg, static_cast<int>(channel),
                                      static_cast<int>(trigger),
                                      static_cast<int>(trigger),
                                      U_INT, "", slot, static_cast<int>(trigger));
            // DLog overloaded with int and double params. channel and trigger are unsigned int.
            // To avoid ambiguous function call error static_cast<int> is used.

          } // end (!done)

          overall_pass &= test_pass;
          FilteredPathConnectivity[trigger][path][filter] &= test_pass;

          BEGIN_FILTER_DEBUG_LOOP(overall_pass, filter)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          END_FILTER_DEBUG_LOOP;

          QtmuDcv_DisconnectPath(slot, trigger);

        } // end if (Connectivity[])
     } // end for (filter)

     QtmuDcv_DisconnectPath(slot, channel);

    } // end if (FindSignalInputForTrigger)
    else {
      // There is no associated start/stop path that passed connectivity
      // We can't test the trigger path, so assume it has no connectivity either
      sprintf(testChan, "%s",
        qtmu_channel_names[trigger]);
      sprintf(msg, "%s - %s", testChan,
        "Skipped: no passing Start/Stop signal");
      tester->DLog(0, msg, 0.0,
                   QTMU_CHECKER_MIN_TEST_PERIOD,
                   QTMU_CHECKER_MAX_TEST_PERIOD,
                   U_s, "", slot, static_cast<int>(trigger));
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
        FilteredPathConnectivity[trigger][path][filter] = false;
      }
    } // end else (!FindSignalInputForTrigger())
  } // end for (trigger)

  return (overall_pass);

} // end Qtmuck_Buffered25VTriggerFunctionTest()


//---------------------------------------------------------------------
// Qtmuck_Buffered100VTriggerFunctionTest
//---------------------------------------------------------------------
bool Qtmuck_Buffered100VTriggerFunctionTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = BufferedPath_100V;
  unsigned int channel;
  unsigned int trigger;
  unsigned int num_measurements;
  double measured_period = 0.0;
  char msg[512];
  char testChan[512];
  bool done;
  bool overall_pass = true;

  tester->DLogTestSubtitle("qtmu_ck: Trigger input 100V path function test");

  Qtmuck_ForceAllTests();

  for (trigger = QTMU_TRIGGER1;
       (!RESET_PUSHED) &&
       trigger <= QTMU_TRIGGER4;
       trigger++)
  {

    // Check if we can find a signal input associated with this trigger path
    // that has passed connectivity so far
    if (FindSignalInputForTrigger(trigger, path, Filter10MHz, &channel))
    {
     // Connect the available signal input to the calbus
     QtmuDcv_ConnectFilterPath(slot, channel, Filter10MHz, path);
     QtmuDcv_ConnectCalBusRelay(slot, channel);

     // Filter loop
     for (filter = Filter100KHz;
          filter <= Filter10MHz;
          filter++)
     {
        int testID = 0 + 10000*filter;

        sprintf(testChan, "%s - %s",
          qtmu_channel_names[trigger],
          qtmu_filter_names[filter]);

        // Only perform this test on channels that (so far) have connectivity
        if (FilteredPathConnectivity[trigger][path][filter] || ForceAll)
        {
          QtmuDcv_ConnectFilterPath(slot, trigger, filter, path);

          /////////////////////////////////////////////////////////////
          // Try to make a period measurement before connecting to the calbus...
          // We should get a timeout

          done = false;
          num_measurements = 0;
          measured_period = 0.0;

          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD * 1.1,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }

          // We expect the measurement *not* to be completed, or noise
          bool disconnect_pass = !done || (measured_period > 1.0);
          overall_pass &= disconnect_pass;

          {
            sprintf(msg, "%s - %s", testChan,
              "Path disconnect");

            tester->DLog(testID, msg, measured_period,
                         0.0, 0.0, U_s, "", slot, static_cast<int>(trigger));

          }
          QtmuDcv_StopSelfTestWaveform(slot);

          /////////////////////////////////////////////////////////////////
          // Connect to the calbus and verify we can make a measurement
          /////////////////////////////////////////////////////////////////

          QtmuDcv_ConnectCalBusRelay(slot, trigger);

          // Make a period measurement to verify connectivity
          if (EVt_CONNECTED_TO_TESTER)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          else {
            done = true;
            num_measurements = 1;
            measured_period = QTMU_CHECKER_SELF_TEST_PERIOD;
          }

          sprintf(msg, "%s - %s", testChan,
            "Measured Period");
          bool test_pass = tester->DLog(AUTONUM, msg, measured_period,
                                        QTMU_CHECKER_MIN_TEST_PERIOD,
                                        QTMU_CHECKER_MAX_TEST_PERIOD,
                                        U_s, "", slot, static_cast<int>(trigger));

          // Expect exactly 1 measurement, and for it to be done by now
          test_pass &= (done && (num_measurements == 1));
          if (!test_pass)
          {
            sprintf(msg, "%s - %s", testChan,
              "Measurement done");
            test_pass &= tester->DLog(AUTONUM, msg, done,
                                      TRUE, TRUE, U_INT, "", slot, static_cast<int>(trigger));

            sprintf(msg, "%s - Using %s", testChan,
              qtmu_channel_names[channel]);
            test_pass &= tester->DLog(AUTONUM, msg, static_cast<int>(channel),
                                      static_cast<int>(trigger),
                                      static_cast<int>(trigger),
                                      U_INT, "", slot, static_cast<int>(trigger));
            // DLog overloaded with int and double params. channel and trigger are unsigned int.
            // To avoid ambiguous function call error static_cast<int> is used.

          } // end (!done)

          overall_pass &= test_pass;
          FilteredPathConnectivity[trigger][path][filter] &= test_pass;

          BEGIN_FILTER_DEBUG_LOOP(overall_pass, filter)
          {
            SelfTestPeriodMeasurement(slot, channel, path,
              QTMU_CHECKER_SELF_TEST_PERIOD,
              &done, &num_measurements, &measured_period,
              /* trigger? */ trigger);
          }
          END_FILTER_DEBUG_LOOP;

          QtmuDcv_DisconnectPath(slot, trigger);

        } // end if (Connectivity[])
     } // end for (filter)

     QtmuDcv_DisconnectPath(slot, channel);

    } // end if (FindSignalInputForTrigger)
    else {
      // There is no associated start/stop path that passed connectivity
      // We can't test the trigger path, so assume it has no connectivity either
      sprintf(testChan, "%s",
        qtmu_channel_names[trigger]);
      sprintf(msg, "%s - %s", testChan,
        "Skipped: no passing Start/Stop signal");
      tester->DLog(0, msg, 0.0,
                   QTMU_CHECKER_MIN_TEST_PERIOD,
                   QTMU_CHECKER_MAX_TEST_PERIOD,
                   U_s, "", slot, static_cast<int>(trigger));
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
        FilteredPathConnectivity[trigger][path][filter] = false;
      }
    } // end else (!FindSignalInputForTrigger())
  } // end for (trigger)

  return (overall_pass);

} // end Qtmuck_Buffered100VTriggerFunctionTest()


// Utility function used by the QTMU sync bus test.  Generate a Sync bus
// trigger, and see if the QTMU received it.
static bool GenerateTrigger(StiSba *sba, Qtmu *qtmu,
      unsigned int slot, unsigned int channel, unsigned int line,
      unsigned int iPeriod, char *comment, bool logging = true)
{
   bool                  pass = true;
   bool                     done;
   //unsigned short           read_value;
   QtmuArmParameters        ArmParameters;
   // convert integer self-test counter to floating-pnt period, in seconds.
   double                   period = (iPeriod+1) * 30.0E-09;
   double                   pulseWidth = period / 2.0;
   double                   targetFreq = 1.0 / period;
   unsigned int             num_measurements = 0;
   double                   *measured_value = 0;
   unsigned int            *event_count = 0;
   STISTATUS                stistatus;
//   bool 					bStatus;
   char                     msg[512];

   // Set up the TMU channel to do a freq meas.
  QtmuFrequencyParameters FrequencyParameters;

  FrequencyParameters.StartEdge       = RisingEdge;
  FrequencyParameters.StartThreshold  = Voh;
  FrequencyParameters.MuxMode         = false;
  FrequencyParameters.EventsPerSample = 100;
  FrequencyParameters.Samples         = 1;

#if 1
   ArmParameters.ArmingMode  = ArmSyncBus;
   ArmParameters.ArmingParameters.ArmSyncBusParameters.ArmingEdge  =FallingEdge;
   // SyncBusLine is one-based in the driver.
   ArmParameters.ArmingParameters.ArmSyncBusParameters.SyncBusLine = line+1;
#else
   // self-Arm is for debugging purposes.  Doesn't require a working sync bus.
   ArmParameters.ArmingMode  = ArmSelf;
   ArmParameters.ArmingParameters.ArmSelfParameters.ArmingPath = SelfArmStop;
   ArmParameters.ArmingParameters.ArmSelfParameters.ArmingEdge = FallingEdge;
#endif
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   QtmuDcv_ClearSelfTestWaveform(slot, period, pulseWidth);  // SPR 118739
   QtmuDcv_StopSelfTestWaveform(slot);
   qtmu->SetFrequencyMode(slot, channel, &FrequencyParameters);
   qtmu->SetArmMode(slot, channel, &ArmParameters);
   QtmuDcv_SetECLDelay(slot, channel, TMU_START_ECL_DELAY, TMU_STOP_ECL_DELAY);
   // Write all settings out to qtmu hardware.
   stistatus = qtmu->Start(slot, channel);
   myassert(stistatus == STISTATUS_OK);

   // Generate the trigger on the SSBI, then start the self-test waveform.
   //     generate cx sync|1..8| trigger
   QtmuDcv_StartSelfTestWaveform(slot, period, pulseWidth);
   if (line == SYNCBUS_LINE_DISABLED)  {
      // If this is the "no sync" test (i.e. sync bus line disabled), then
      // generate a trigger on each of the seven UN-SELECTED sync lines, and
      // make sure the QTMU does not respond to the wrong trigger.
      for (unsigned int i0 = SYNCBUS_LINE_1; i0 <= SYNCBUS_LINE_8; i0++) {
         if (i0 == line) {
            // Skip this sync line, and go to the next.
            continue;
         }


         if (!g_sysPhx)
         {
        	 stistatus = sba->GenerateSysSyncBusCPUTrigger(
        			 static_cast<SYNCBUS_LINE>(i0));
        	 myassert(stistatus == STISTATUS_OK);
         }
         else
        	 PhxXAdapterUtils::generateEvant(slot,(0x1 << i0));
//    	 bStatus = g_sync->syncBusCPUTrigger(slot, static_cast<SYNCBUS_LINE>(i0));
//    	 myassert(bStatus == true);
		qtmu->WaitWithSlotWrite(1000 * 1, slot);
      }
   }
   else {
	   if (!g_sysPhx)
	   {
		   stistatus = sba->GenerateSysSyncBusCPUTrigger(
				   static_cast<SYNCBUS_LINE>(line));
		   myassert(stistatus == STISTATUS_OK);
	   }
	   else
		   PhxXAdapterUtils::generateEvant(slot,(0x1 << line));
//       bStatus = g_sync->syncBusCPUTrigger(slot, static_cast<SYNCBUS_LINE>(line));
//       myassert(bStatus == true);
		qtmu->WaitWithSlotWrite(1000 * 1, slot);
   }

   // Wait for measurement to complete b4 checking status.  2.0 is a fudge
   // factor.
   StiIDriver::WaitWithSlotWrite(
      static_cast<int>((period * 1.0E6 * FrequencyParameters.EventsPerSample) * 2.0), slot);

   // Read measurement status and datalog it.  Expect status == "complete",
   // unless sync bus line == SYNCBUS_LINE_DISABLED.
   stistatus = qtmu->MeasurementStatus(slot, channel, &done);
   myassert(stistatus == STISTATUS_OK);

   if (1) {
      // Read the measured value and the number of measurements
      // obtained.  The driver allocates these arrays, but the caller is
      // responsible for deleting them.
      // In simulation, num_measurements s/b == 1, event_count[0] == 1, and
      // measured_value[0] == 0.0 .
	  measured_value = 0;   // SPR 123796:  set pointers to zero every time.
      event_count = 0;
      stistatus = qtmu->ReadMeasurements(slot, channel,
                             &num_measurements,
                             &event_count, &measured_value);
      myassert(stistatus == STISTATUS_OK);
      if (EVt_CONNECTED_TO_TESTER == false) {

         // simulation results
         if (line == SYNCBUS_LINE_DISABLED)  {
            done = false;
            measured_value[0] = TR_NO_FLOAT;
         }
         else {
            done = true;
            measured_value[0] = targetFreq;
         }
      }  // if CONNECTED_TO_TESTER
   }  // if done

   if ((done == 0) && (line != SYNCBUS_LINE_DISABLED))  {
      sprintf(msg, "Chan %u sync line %u timed out!",
            channel, line);
      tester->DLogFailMessage(slot, 0, TEST_ID_SYNCTRIG_FAIL, "Qtmu Sync Trigger", msg);

   }
   else {
      sprintf(msg, "Chan %u sync line %u complete",
            channel, line);
   }

   if ((logging) && (num_measurements > 0)) {

      if (line == SYNCBUS_LINE_DISABLED)  {
        pass = tester->DLog(TEST_ID_SYNCVALUE_NOSYNC, comment, TRUE, 
                            TRUE, TRUE, U_INT, "", static_cast<int>(slot), static_cast<int>(channel));
      }
      else {
        pass = tester->DLog(TEST_ID_SYNCVALUE_VALID, comment, static_cast<double>(measured_value[0]), 
                            targetFreq*0.95,
                            targetFreq*1.05,
                            U_Hz, "", static_cast<int>(slot), static_cast<int>(channel));
      }

         if (measured_value != 0) {
            // SPR 123796:  delete mem only if it has been allocated by
            // ReadMeasurements.
            delete [] measured_value;
            measured_value = 0;
         }
   }  // if (Logger && num_measurements)


   if (event_count != 0) {
	  // SPR 123796:  delete mem only if it has been allocated by
	  // ReadMeasurements.
	  delete [] event_count;
      event_count = 0;
   }
   return pass;
}

// Syncbus test Overview:
//    For each QTMU
//       For each sync bus line (1..8)
//          Connect SBI/SSBI sync line SL to SBA/SSBA in cage C
//          Connect SSBA sync line SL to QTMU in slot S
//          Issue CPU sync trigger
//          Read sync status from QTMU (expecting trig on line SL only)
//          Issue sync trigger from QTMU (using Sync bus self-test reg)
//          Read sync trigger detect from CPU (expecting trig on line SL only)
//       end for each sync bus line
//    end for each QTMU
CCV_STATE QtmuSyncbusTest(UINT slot)
{
  //BOOL success = TRUE;
  CCV_STATE syncBusTestPassed = CCV_PASSED;
  //unsigned int tmu;
  char comment[64];
  //char msg[512];
  //bool debug = FALSE;
  //bool option = TRUE;
  //bool option_loop = FALSE;
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
//  unsigned int sbaSlot = SbaSlotForCageSlot(slot);
  bool pass = true;
  //unsigned short read_value;
  // Self-test waveform Period = 3000 nsec, PW = 1500 nsec.
  // # of Pulses = 1000, so # of TMU events (edges) = 2000.
  unsigned int Period = 99;//, PulseWidth = 49, NumPulse = 1000;
  // Expected Pulse width
  //double CheckPWD = (PulseWidth + 1) * 30.0E-9;   // 1500 nsec
  STISTATUS  stistatus;
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  QtmuInitialize(slot);

//   sba->SyncBusInit(sbaSlot);   // initialize cx sync
   g_sync->syncBusInit(slot);
	if(g_sysPhx)
	{
		PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x3000000);
		PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0xaaaaaaaa);
	}
    for (unsigned int channel = QTMU_SIGNAL1_A;
         channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
      for (unsigned int line = SYNCBUS_LINE_1;
           line < SYNCBUS_LINE_DISABLED; line++)  {

      if (channel == 9999) {
         qtmu->SetDebugFlag(true);
      }
         // Make the Sync bus connections from SSBI to QTMU
         // For the QTMU, enable sync receive only at this time.
         // Do we also need to sba->ResetSyncBusTriggerDetect() ?
         // connect cx system sync|1..8| to drive [cage|0..3|]
      if (!g_sysPhx)
      {
         stistatus = sba->DriveBPSyncBusLine(slot,
               static_cast<SYNCBUS_LINE>(line));
         myassert(stistatus == STISTATUS_OK);
         stistatus = sba->ReceiveSysSyncBusLine(slot,
               static_cast<SYNCBUS_LINE>(line));
         myassert(stistatus == STISTATUS_OK);
      }
		 qtmu->WaitWithSlotWrite(1000 * 1, slot);

         unsigned short sync_recv_en = (0x100 << line);
         // All 8 receivers are always enabled by QtmuInitialize, but we want
         // to enable only 1 line at a time.
         stistatus = qtmu->SetRegister(slot, QTMU_SYNC_BUS_EN, sync_recv_en);
         myassert(stistatus == STISTATUS_OK);


         // Program the TMU input channel to respond to the sync trigger.
         stistatus = QtmuSelectDutInput(slot, channel);
         myassert(stistatus == STISTATUS_OK);

         // Connect qtmu signal input and trigger input path to on-board
         // calbus.  The direct path trigger inp is used only for debugging.
         QtmuDcv_ConnectFilterPath(slot, channel,
               FilterNotSpecified, DirectPath);
         QtmuDcv_ConnectCalBusRelay(slot, channel);
#if 0
         // Trigger path connections needed for debugging only.
         QtmuDcv_ConnectFilterPath(slot, triggerMap[channel],
               FilterNotSpecified, DirectPath);
         QtmuDcv_ConnectCalBusRelay(slot, triggerMap[channel]);
#endif

         // Set signal levels for start input and trigger input.  The direct
         // path trigger input is only used for debugging; normally, the sync
         // bus trigger is used.
         qtmu->SetVol(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOL);
         qtmu->SetVolHyst(slot, channel, QTMU_CHECKER_DIRECT_HYST);
         qtmu->SetVoh(slot, channel, QTMU_CHECKER_PULSE_WIDTH_VOH);
         qtmu->SetVohHyst(slot, channel, QTMU_CHECKER_DIRECT_HYST);
#if 0
         // Trigger path connections needed for debugging only.
         qtmu->SetVtrig (slot, triggerMap[channel],
            (QTMU_CHECKER_PULSE_WIDTH_VOL+QTMU_CHECKER_PULSE_WIDTH_VOH)/2.0);
         qtmu->SetTrigHyst (slot, triggerMap[channel], QTMU_CHECKER_DIRECT_HYST);
#endif

         if (line == SYNCBUS_LINE_DISABLED)  {
            sprintf(comment, "%s - no sync trig",
               qtmu_channel_names[channel]); //SPR 161389 
         }
         else {
            sprintf(comment, "%s - sync receive %d",
               qtmu_channel_names[channel], line);
         }

         // Generate the trigger on the SSBI, and read status from QTMU.
         pass &= GenerateTrigger(sba, qtmu, slot, channel, line,
               Period, comment);

         BEGIN_DEBUG_LOOP(pass)
         {
              // logger param is set to zero, so we don't generate dlog output
              // inside the debug loop.
              pass &= GenerateTrigger(sba, qtmu, slot, channel, line,
                    Period, comment, 0);
			  qtmu->WaitWithSlotWrite(1000 * 1, slot);
         }
         END_DEBUG_LOOP;
            
         if (!g_sysPhx)
         {
            // Disconnect the sync bus from SSBI to QTMU.
            stistatus = sba->DisableSysSyncBusLine(slot,
                  static_cast<SYNCBUS_LINE>(line));
            myassert(stistatus == STISTATUS_OK);
			qtmu->WaitWithSlotWrite(1000 * 1, slot);    // relay settling delay
         }
//         g_sync->syncBusMasterDisable(slot, line);

            // Disable the currently selected sync bus receiver on the QTMU
            // board.
            qtmu->SetRegister(slot, QTMU_SYNC_BUS_EN,
                  static_cast<unsigned short>(0));

            unsigned short write_en = 0x8888;
            unsigned short sync_trg_sel = (write_en | 0);
            stistatus = qtmu->SetRegister(slot, QTMU_SYNC_TRG_SEL, sync_trg_sel);
            myassert(stistatus == STISTATUS_OK);

            // Disconnect the signal input path from the calbus.
            stistatus = qtmu->DisconnectPath(slot, channel);
            myassert(stistatus == STISTATUS_OK);
            StiIDriver::WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

            if (RESET_PUSHED) {
               syncBusTestPassed = CCV_NOT_RUN;
               break;
            }
      {
         qtmu->SetDebugFlag(false);
      }
        }  // for line

        if (RESET_PUSHED) {
           break;
    }

    }  // for channel
	if(g_sysPhx)
	{
		PhxXAdapterUtils::PhxWriteReg(0x204, slot, 0, 0x2000000);
		PhxXAdapterUtils::PhxWriteReg(0x130, slot, 1, 0x88888888);
	}
#if 0
  else {
      sprintf (msg, "Slot %d - UNTESTED", slot);
      Logger->dlog_printf(msg);
      syncBusTestPassed = CCV_NOT_RUN;
    }
#endif

  return syncBusTestPassed;
}

bool Qtmuck_SyncbusTest(UINT slot)
{

   tester->DLogTestSubtitle("qtmu_ck: Sync Bus Test");
   bool status = QtmuSyncbusTest(slot);

   return status;
}  // Qtmuck_SyncbusTest

