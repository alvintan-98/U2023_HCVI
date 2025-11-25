
//******************************************************************************
//
//  Module : QTMU_DC_Tests.cxx
//  Purpose: Source file for QTMU_DC_Tests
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
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

static unsigned char QTMU_DC_25V_Trim_Points[] = {
   0, QTMU_BUFFERED_PATH_25V_NOM_TRIM,  255 };
static unsigned char QTMU_DC_100V_Trim_Points[] = {
   0, QTMU_BUFFERED_PATH_100V_NOM_TRIM, 255 };
static const char *QTMU_Trim_Names[] = {
   "Min", "Nom", "Max" };

static double QTMU_DC_25V_Target_Impedance[] = {
   QTMU_CHECKER_TGT_BUFFERED_25V_IMPEDANCE_AT_MIN_TRIM,
   QTMU_CHECKER_TGT_BUFFERED_25V_IMPEDANCE_AT_NOM_TRIM,
   QTMU_CHECKER_TGT_BUFFERED_25V_IMPEDANCE_AT_MAX_TRIM  };
static double QTMU_DC_100V_Target_Impedance[] = {
   QTMU_CHECKER_TGT_BUFFERED_100V_IMPEDANCE_AT_MIN_TRIM,
   QTMU_CHECKER_TGT_BUFFERED_100V_IMPEDANCE_AT_NOM_TRIM,
   QTMU_CHECKER_TGT_BUFFERED_100V_IMPEDANCE_AT_MAX_TRIM  };

static const unsigned int NUM_25V_TRIM_POINTS  =
      sizeof(QTMU_DC_25V_Trim_Points)  / sizeof(QTMU_DC_25V_Trim_Points[0]);
static const unsigned int NUM_100V_TRIM_POINTS =
      sizeof(QTMU_DC_100V_Trim_Points) / sizeof(QTMU_DC_100V_Trim_Points[0]);

// File-global flag to make TestTool parameters available to non-member
// functions.
static bool Enable_Direct_Path_Impedance_Test = true;
static bool Enable_Indirect_Path_Impedance_Test = true;
static bool Enable_Buffered_Path_25V_Impedance_Test = true;
static bool Enable_Buffered_Path_100V_Impedance_Test = true;
static bool Enable_Direct_Path_Open_Circuit_Test = true;
static bool Enable_Indirect_Path_Open_Circuit_Test = true;
static bool Enable_Buffered_Path_25V_Open_Circuit_Test = true;
static bool Enable_Buffered_Path_100V_Open_Circuit_Test = true;
static bool Enable_Direct_Path_Protection_Clamp_Test = true;
static bool Enable_Indirect_Path_Protection_Clamp_Test = true;
static bool Enable_detailed_dlog = true;

static bool g_enable_detailed_dlog = true;

void loadQtmuDCTestsParams(){
    if(tester->GParmExists("Enable_Direct_Path_Impedance_Test"))
        Enable_Direct_Path_Impedance_Test = tester->GetGParmBool("Enable_Direct_Path_Impedance_Test");

    if(tester->GParmExists("Enable_Indirect_Path_Impedance_Test"))
        Enable_Indirect_Path_Impedance_Test = tester->GetGParmBool("Enable_Indirect_Path_Impedance_Test");

    if(tester->GParmExists("Enable_Buffered_Path_25V_Impedance_Test"))
        Enable_Buffered_Path_25V_Impedance_Test = tester->GetGParmBool("Enable_Buffered_Path_25V_Impedance_Test");

    if(tester->GParmExists("Enable_Buffered_Path_100V_Impedance_Test"))
        Enable_Buffered_Path_100V_Impedance_Test = tester->GetGParmBool("Enable_Buffered_Path_100V_Impedance_Test");

    if(tester->GParmExists("Enable_Direct_Path_Open_Circuit_Test"))
        Enable_Direct_Path_Open_Circuit_Test = tester->GetGParmBool("Enable_Direct_Path_Open_Circuit_Test");

    if(tester->GParmExists("Enable_Indirect_Path_Open_Circuit_Test"))
        Enable_Indirect_Path_Open_Circuit_Test = tester->GetGParmBool("Enable_Indirect_Path_Open_Circuit_Test");

    if(tester->GParmExists("Enable_Buffered_Path_25V_Open_Circuit_Test"))
        Enable_Buffered_Path_25V_Open_Circuit_Test = tester->GetGParmBool("Enable_Buffered_Path_25V_Open_Circuit_Test");

    if(tester->GParmExists("Enable_Buffered_Path_100V_Open_Circuit_Test"))
        Enable_Buffered_Path_100V_Open_Circuit_Test = tester->GetGParmBool("Enable_Buffered_Path_100V_Open_Circuit_Test");

    if(tester->GParmExists("Enable_Direct_Path_Protection_Clamp_Test"))
        Enable_Direct_Path_Protection_Clamp_Test = tester->GetGParmBool("Enable_Direct_Path_Protection_Clamp_Test");

    if(tester->GParmExists("Enable_Indirect_Path_Protection_Clamp_Test"))
        Enable_Indirect_Path_Protection_Clamp_Test = tester->GetGParmBool("Enable_Indirect_Path_Protection_Clamp_Test");

    if(tester->GParmExists("Enable_detailed_dlog"))
        Enable_detailed_dlog = tester->GetGParmBool("Enable_detailed_dlog");
}


//---------------------------------------------------------------------
// CCV_STATE QtmuDCTests( UINT slot )
//---------------------------------------------------------------------

CCV_STATE QtmuDCTests(UINT Slot){
  tester->DLogTestTitle("qtmu_ck: DC_Tests");
  loadQtmuDCTestsParams();
  bool overall_result = true;
  char msg[512];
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

    // Transfer test method member data to file global variable.
    g_enable_detailed_dlog = Enable_detailed_dlog;

    QtmuDcv_Num_OVI_Samples = QTMUCK_OVISAMPLES;

    PhxXAdapterUtils::controlXAdapterCalRelays(Slot, true);
    if (Enable_Direct_Path_Impedance_Test && (!RESET_PUSHED))
      overall_result &= g_sysPhx ? Qtmuck_PhxDirectPathInputImpedanceTest(Slot) : Qtmuck_DirectPathInputImpedanceTest(Slot);

    if (Enable_Indirect_Path_Impedance_Test && (!RESET_PUSHED))
      overall_result &= g_sysPhx ? Qtmuck_PhxIndirectPathInputImpedanceTest(Slot) : Qtmuck_IndirectPathInputImpedanceTest(Slot);

    if (Enable_Buffered_Path_25V_Impedance_Test && (!RESET_PUSHED))
      overall_result &= g_sysPhx ? Qtmuck_PhxBufferedPath25VInputImpedanceTest(Slot) : Qtmuck_BufferedPath25VInputImpedanceTest(Slot);

    if (Enable_Buffered_Path_100V_Impedance_Test && (!RESET_PUSHED))
      overall_result &= g_sysPhx ? Qtmuck_PhxBufferedPath100VInputImpedanceTest(Slot) : Qtmuck_BufferedPath100VInputImpedanceTest(Slot);

    if (Enable_Direct_Path_Open_Circuit_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_DirectPathOpenCircuitTest(Slot);

    if (Enable_Indirect_Path_Open_Circuit_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_IndirectPathOpenCircuitTest(Slot);

    if (Enable_Buffered_Path_25V_Open_Circuit_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_BufferedPath25VOpenCircuitTest(Slot);

    if (Enable_Buffered_Path_100V_Open_Circuit_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_BufferedPath100VOpenCircuitTest(Slot);

    if (Enable_Direct_Path_Protection_Clamp_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_DirectPathProtectionClampTest(Slot);

    if (Enable_Indirect_Path_Protection_Clamp_Test && (!RESET_PUSHED))
      overall_result &= Qtmuck_IndirectPathProtectionClampTest(Slot);

    PhxXAdapterUtils::controlXAdapterCalRelays(Slot, false);
  } // end Slot is QTMU


  if (RESET_PUSHED) {
     return CCV_NOT_RUN;
  }
  else {
    return overall_result ? CCV_PASSED : CCV_FAILED;
  }
}


//---------------------------------------------------------------------
// Qtmuck_DirectPathInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_DirectPathInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;
  int channel;
  double ipos;
  double ineg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  tester->DLogTestSubtitle("qtmu_ck: Direct path input impedance test");
  //Logger.setTestIDIncrement(1000);

  dlog_tgt =     (QTMU_CHECKER_TGT_DIRECT_IMPEDANCE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus (g_slot,g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
	  // SPR 123727:  Odd channels have slightly different characteristics
	  // than even channels, probably due to differences in offset voltage or
	  // extra capacitance.  Give them different test ID's, so the
	  // distributions will look decent during Cpk analysis.  Here we are
	  // concerned about actual channels (of which there are 4 on a QTMU), as
	  // opposed to signal inputs, of which there are 12.
	  int oddChannel = (((channel-1)/2) % 2);
      int testID = 10000*oddChannel;

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      // Force a positive test voltage over the selected direct path
      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE,16.0, 
                   QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,1.0);
      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the current
      ipos = QtmuDcv_OviMeasureCurrent();

      // Force a negative test voltage over the selected direct path
      g_pmu->force(g_slot, g_pmuChan2,
                   -QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE,16.0, 
                   QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,1.0);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the current
      ineg = QtmuDcv_OviMeasureCurrent();

      // Calculate the impedance
      if (EVt_CONNECTED_TO_TESTER)
        impedance = 2*QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE/(ipos-ineg);
      else
        impedance = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Direct Input Impedance");
      // After
      bool pass_test = tester->DLog(testID, msg, impedance,
        QTMU_CHECKER_MIN_DIRECT_IMPEDANCE,
        QTMU_CHECKER_MAX_DIRECT_IMPEDANCE,
        U_Ohms, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus (g_slot,g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_DirectPathInputImpedanceTest()


//---------------------------------------------------------------------
// Qtmuck_PhxDirectPathInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_PhxDirectPathInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;
  int channel;
  double vpos;
  double vneg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  tester->DLogTestSubtitle("qtmu_ck: Direct path input impedance test");
  //Logger.setTestIDIncrement(1000);

  dlog_tgt =     (QTMU_CHECKER_TGT_DIRECT_IMPEDANCE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->force(g_slot, g_pmuChan2,
		       QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
               0.01e-6, 5e-6,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus (g_slot,g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
	  // SPR 123727:  Odd channels have slightly different characteristics
	  // than even channels, probably due to differences in offset voltage or
	  // extra capacitance.  Give them different test ID's, so the
	  // distributions will look decent during Cpk analysis.  Here we are
	  // concerned about actual channels (of which there are 4 on a QTMU), as
	  // opposed to signal inputs, of which there are 12.
	  int oddChannel = (((channel-1)/2) % 2);
      int testID = 10000*oddChannel;

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      // Force a positive test voltage over the selected direct path
//      g_pmu->force(g_slot, g_pmuChan2,
//                   QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE,16.0,
//                   QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
//                   DcvPmu::ForceVoltage);
      // Force a positive test current over the selected direct path
      g_pmu->force(g_slot, g_pmuChan2,
    		  4.25,16.0,
    		  0.04,0.1,
    		  DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,10.0);
      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the voltage
      vpos = QtmuDcv_OviMeasureVoltage();

      // Force a negative test voltage over the selected direct path
//      g_pmu->force(g_slot, g_pmuChan2,
//                   -QTMU_CHECKER_DIRECT_IMPEDANCE_TEST_VOLTAGE,16.0,
//                   QTMU_CHECKER_DIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
//                   DcvPmu::ForceVoltage);
      // Force a negative test current over the selected direct path
      g_pmu->force(g_slot, g_pmuChan2,
    		  4.25,16.0,
    		  -0.04,0.1,
    		  DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,10.0);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the voltage
      vneg = QtmuDcv_OviMeasureVoltage();

      // Calculate the impedance
      if (EVt_CONNECTED_TO_TESTER)
        impedance = (vpos-vneg)/(2*0.04);
      else
        impedance = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Direct Input Impedance");
      // After
      bool pass_test = tester->DLog(testID, msg, impedance,
        QTMU_CHECKER_MIN_DIRECT_IMPEDANCE,
        QTMU_CHECKER_MAX_DIRECT_IMPEDANCE,
        U_Ohms,
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus (g_slot,g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_PhxDirectPathInputImpedanceTest()

//---------------------------------------------------------------------
// Qtmuck_IndirectPathInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_IndirectPathInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = IndirectPath;
  int channel;
  double ipos;
  double ineg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: Indirect path input impedance test");

  dlog_tgt =     (QTMU_CHECKER_TGT_INDIRECT_IMPEDANCE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      // Force a positive test voltage over the selected indirect path
      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,16.0, 
                   QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,1.0);
      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the current
      ipos = QtmuDcv_OviMeasureCurrent();

      // Force a negative test voltage over the selected indirect path
      g_pmu->force(g_slot, g_pmuChan2,
                   -QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,16.0, 
                   QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
                   DcvPmu::ForceVoltage);
      g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,1.0);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the current
      ineg = QtmuDcv_OviMeasureCurrent();

      // Calculate the impedance
      if (EVt_CONNECTED_TO_TESTER)
        impedance = 2*QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE/(ipos-ineg);
      else
        impedance = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Indirect Input Impedance");
      //bool pass_test = Logger.between(slot, channel, impedance, msg);
      bool pass_test = tester->DLog(0,msg, impedance,
        QTMU_CHECKER_MIN_INDIRECT_IMPEDANCE,
        QTMU_CHECKER_MAX_INDIRECT_IMPEDANCE,
        U_Ohms, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_IndirectPathInputImpedanceTest()


//---------------------------------------------------------------------
// Qtmuck_PhxIndirectPathInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_PhxIndirectPathInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = IndirectPath;
  int channel;
  double vpos;
  double vneg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: Indirect path input impedance test");

  dlog_tgt =     (QTMU_CHECKER_TGT_INDIRECT_IMPEDANCE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->force(g_slot, g_pmuChan2,
		       QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
               0.01e-6, 10e-6,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      // Force a positive test voltage over the selected indirect path
//      g_pmu->force(g_slot, g_pmuChan2,
//                   QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,16.0,
//                   QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
//                   DcvPmu::ForceVoltage);
      // Force a positive test current over the selected direct path
      g_pmu->force(g_slot, g_pmuChan2,
    		  4.25,16.0,
    		  0.04,0.1,
    		  DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the voltage
      vpos = QtmuDcv_OviMeasureCurrent();

      // Force a negative test voltage over the selected indirect path
//      g_pmu->force(g_slot, g_pmuChan2,
//                   -QTMU_CHECKER_INDIRECT_IMPEDANCE_TEST_VOLTAGE,16.0,
//                   QTMU_CHECKER_INDIRECT_IMPEDANCE_CURRENT_CLAMP,1.0,
//                   DcvPmu::ForceVoltage);
      // Force a positive test current over the selected direct path
      g_pmu->force(g_slot, g_pmuChan2,
    		  4.25,16.0,
    		  -0.04,0.1,
    		  DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the voltage
      vneg = QtmuDcv_OviMeasureVoltage();

      // Calculate the impedance
      if (EVt_CONNECTED_TO_TESTER)
          impedance = (vpos-vneg)/(2*0.04);
      else
        impedance = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Indirect Input Impedance");
      //bool pass_test = Logger.between(slot, channel, impedance, msg);
      bool pass_test = tester->DLog(0,msg, impedance,
        QTMU_CHECKER_MIN_INDIRECT_IMPEDANCE,
        QTMU_CHECKER_MAX_INDIRECT_IMPEDANCE,
        U_Ohms,
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_PhxIndirectPathInputImpedanceTest()

//---------------------------------------------------------------------
// Qtmuck_BufferedPath25VInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_BufferedPath25VInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = BufferedPath_25V;
  int channel;
  unsigned int trim;
  double ipos;
  double ineg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;
  STISTATUS qtmuRet;
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: 25V path input impedance test");


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
     for (trim = 0; trim < NUM_25V_TRIM_POINTS; trim++)
     {
         // Test the AC compensation trim pot by running the impedance test at
         // three different trim pot settings.
         qtmuRet = qtmu->SetCalpot(slot, channel, wiperA,
               QTMU_DC_25V_Trim_Points[trim]);
         QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
         //EVt_delay(0.010, "qtmu->SetCalpot(25V)", __FILE__, __LINE__);
         tester->Wait(0.010);

         // The measured impedance will vary, depending on the trim pot
         // setting.
         dlog_tgt =     (QTMU_DC_25V_Target_Impedance[trim]);

         //int dlog_channel = QtmuDcv_SlotChannel_to_Pin(slot, channel);

         QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
         QtmuDcv_ConnectCalBusRelay(slot, channel);

         // Force a positive test voltage over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
                      QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE,16.0, 
                      QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,50e-6,
                      DcvPmu::ForceVoltage);
         g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,50e-6);
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);			//	need to overcome parasitic capacitance

         // Measure the current
         ipos = QtmuDcv_OviMeasureCurrent();

         // Force a negative test voltage over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
                      -QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE,16.0, 
                      QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,50e-6,
                      DcvPmu::ForceVoltage);
         g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,50e-6);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);		//	need to overcome parasitic capacitance

         // Measure the current
         ineg = QtmuDcv_OviMeasureCurrent();

         // Calculate the impedance
         if (EVt_CONNECTED_TO_TESTER)
           impedance = 2*QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE/(ipos-ineg);
         else
           impedance = dlog_tgt;

         sprintf(msg, "%s - %s - %s%s",
           qtmu_channel_names[channel],
           "25V Input Impedance",
           "Trimpot=", QTMU_Trim_Names[trim]);
         int testID = 1000*trim;
         //bool pass_test = Logger.between(slot, channel, impedance, msg);
         bool pass_test = tester->DLog(testID, msg, impedance,
           (dlog_tgt - QTMU_CHECKER_25V_IMPEDANCE_TOLERANCE),
           (dlog_tgt + QTMU_CHECKER_25V_IMPEDANCE_TOLERANCE),
           U_Ohms, 
           "", slot, static_cast<int>(channel));
         pass_overall &= pass_test;

         // Gate OVI off
         g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

         QtmuDcv_DisconnectPath(slot, channel);

     } // end for (trimpot)

     // Be sure to restore the trim pot setting to nominal, since the checker
     // does this only when it starts up.
     qtmuRet = qtmu->SetCalpot(slot, channel, wiperA,
           QTMU_BUFFERED_PATH_25V_NOM_TRIM);
     QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
     //EVt_delay(0.010, "qtmu->SetCalpot(25V)", __FILE__, __LINE__);
     tester->Wait(0.010);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_BufferedPath25VInputImpedanceTest()


//---------------------------------------------------------------------
// Qtmuck_PhxBufferedPath25VInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_PhxBufferedPath25VInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = BufferedPath_25V;
  int channel;
  unsigned int trim;
  double vpos;
  double vneg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;
  STISTATUS qtmuRet;
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: 25V path input impedance test");


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->force(g_slot, g_pmuChan2,
		       QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
               0.01e-6, 10e-6,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
     for (trim = 0; trim < NUM_25V_TRIM_POINTS; trim++)
     {
         // Test the AC compensation trim pot by running the impedance test at
         // three different trim pot settings.
         qtmuRet = qtmu->SetCalpot(slot, channel, wiperA,
               QTMU_DC_25V_Trim_Points[trim]);
         QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
         //EVt_delay(0.010, "qtmu->SetCalpot(25V)", __FILE__, __LINE__);
         tester->Wait(0.010);

         // The measured impedance will vary, depending on the trim pot
         // setting.
         dlog_tgt =     (QTMU_DC_25V_Target_Impedance[trim]);

         //int dlog_channel = QtmuDcv_SlotChannel_to_Pin(slot, channel);

         QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
         QtmuDcv_ConnectCalBusRelay(slot, channel);

         // Force a positive test voltage over the selected buffered path
//         g_pmu->force(g_slot, g_pmuChan2,
//                      QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE,16.0,
//                      QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,50e-6,
//                      DcvPmu::ForceVoltage);
         // Force a positive test current over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
        		 QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
        		 2e-6, 10e-6,
        		 DcvPmu::ForceCurrent);
         g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);

         // Measure the voltage
         vpos = QtmuDcv_OviMeasureVoltage();

         // Force a negative test voltage over the selected buffered path
//         g_pmu->force(g_slot, g_pmuChan2,
//                      -QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_TEST_VOLTAGE,16.0,
//                      QTMU_CHECKER_BUFFERED_25V_IMPEDANCE_CURRENT_CLAMP,50e-6,
//                      DcvPmu::ForceVoltage);
         // Force a negative test current over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
        		 QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
        		 -2e-6, 10e-6,
        		 DcvPmu::ForceCurrent);
         g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);

         // Measure the voltage
         vneg = QtmuDcv_OviMeasureVoltage();

         // Calculate the impedance
         if (EVt_CONNECTED_TO_TESTER)
             impedance = (vpos-vneg)/(2*2e-6);
         else
           impedance = dlog_tgt;

         sprintf(msg, "%s - %s - %s%s",
           qtmu_channel_names[channel],
           "25V Input Impedance",
           "Trimpot=", QTMU_Trim_Names[trim]);
         int testID = 1000*trim;
         //bool pass_test = Logger.between(slot, channel, impedance, msg);
         bool pass_test = tester->DLog(testID, msg, impedance,
           (dlog_tgt - QTMU_CHECKER_25V_IMPEDANCE_TOLERANCE),
           (dlog_tgt + QTMU_CHECKER_25V_IMPEDANCE_TOLERANCE),
           U_Ohms,
           "", slot, static_cast<int>(channel));
         pass_overall &= pass_test;

         // Gate OVI off
         g_pmu->gate_off(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

         QtmuDcv_DisconnectPath(slot, channel);

     } // end for (trimpot)

     // Be sure to restore the trim pot setting to nominal, since the checker
     // does this only when it starts up.
     qtmuRet = qtmu->SetCalpot(slot, channel, wiperA,
           QTMU_BUFFERED_PATH_25V_NOM_TRIM);
     QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
     //EVt_delay(0.010, "qtmu->SetCalpot(25V)", __FILE__, __LINE__);
     tester->Wait(0.010);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_PhxBufferedPath25VInputImpedanceTest()

//---------------------------------------------------------------------
// Qtmuck_BufferedPath100VInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_BufferedPath100VInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = BufferedPath_100V;
  int channel;
  unsigned int trim;
  double ipos;
  double ineg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;
  STISTATUS qtmuRet;
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: 100V path input impedance test");


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
     for (trim = 0; trim < NUM_100V_TRIM_POINTS; trim++)
     {

         // Test the AC compensation trim pot by running the impedance test at
         // three different trim pot settings.
         qtmuRet = qtmu->SetCalpot(slot, channel, wiperB,
               QTMU_DC_100V_Trim_Points[trim]);
         QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
         //EVt_delay(0.010, "qtmu->SetCalpot(100V)", __FILE__, __LINE__);
         tester->Wait(0.010);

         // The measured impedance will vary, depending on the trim pot
         // setting.
         dlog_tgt =     (QTMU_DC_100V_Target_Impedance[trim]);

         //int dlog_channel = QtmuDcv_SlotChannel_to_Pin(slot, channel);

         QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
         QtmuDcv_ConnectCalBusRelay(slot, channel);

         // Force a positive test voltage over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
                      QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE,16.0, 
                      QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,50e-6,
                      DcvPmu::ForceVoltage);
         g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,50e-6);
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);		//	need to overcome parasitic capacitance

         // Measure the current
         ipos = QtmuDcv_OviMeasureCurrent();

         // Force a negative test voltage over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
                      -QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE,16.0, 
                      QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,50e-6,
                      DcvPmu::ForceVoltage);
         g_pmu->set_measure_mode_current(g_slot, g_pmuChan2,50e-6);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);		//	need to overcome parasitic capacitance

         // Measure the current
         ineg = QtmuDcv_OviMeasureCurrent();

         // Calculate the impedance
         if (EVt_CONNECTED_TO_TESTER)
           impedance = 2*QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE/(ipos-ineg);
         else
           impedance = dlog_tgt;

         sprintf(msg, "%s - %s - %s%s",
           qtmu_channel_names[channel],
           "100V Input Impedance",
           "Trimpot=", QTMU_Trim_Names[trim]);
         int testID = 1000*trim;
         //bool pass_test = Logger.between(slot, channel, impedance, msg);
         bool pass_test = tester->DLog(testID, msg, impedance,
           (dlog_tgt - QTMU_CHECKER_100V_IMPEDANCE_TOLERANCE),
           (dlog_tgt + QTMU_CHECKER_100V_IMPEDANCE_TOLERANCE),
           U_Ohms, 
           "", slot, static_cast<int>(channel));
         pass_overall &= pass_test;

         // Gate OVI off
         g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

         QtmuDcv_DisconnectPath(slot, channel);

     } // end for (trimpot)

     // Be sure to restore the trim pot setting to nominal, since the checker
     // does this only when it starts up.
     qtmuRet = qtmu->SetCalpot(slot, channel, wiperB,
           QTMU_BUFFERED_PATH_100V_NOM_TRIM);
     QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
     //EVt_delay(0.010, "qtmu->SetCalpot(100V)", __FILE__, __LINE__);
     tester->Wait(0.010);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_BufferedPath100VInputImpedanceTest()


//---------------------------------------------------------------------
// Qtmuck_PhxBufferedPath100VInputImpedanceTest
//---------------------------------------------------------------------
bool Qtmuck_PhxBufferedPath100VInputImpedanceTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = BufferedPath_100V;
  int channel;
  unsigned int trim;
  double vpos;
  double vneg;
  double impedance;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;
  STISTATUS qtmuRet;
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: 100V path input impedance test");


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->force(g_slot, g_pmuChan2,
		       QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
               0.01e-6, 10e-6,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
     for (trim = 0; trim < NUM_100V_TRIM_POINTS; trim++)
     {

         // Test the AC compensation trim pot by running the impedance test at
         // three different trim pot settings.
         qtmuRet = qtmu->SetCalpot(slot, channel, wiperB,
               QTMU_DC_100V_Trim_Points[trim]);
         QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
         //EVt_delay(0.010, "qtmu->SetCalpot(100V)", __FILE__, __LINE__);
         tester->Wait(0.010);

         // The measured impedance will vary, depending on the trim pot
         // setting.
         dlog_tgt =     (QTMU_DC_100V_Target_Impedance[trim]);

         //int dlog_channel = QtmuDcv_SlotChannel_to_Pin(slot, channel);

         QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
         QtmuDcv_ConnectCalBusRelay(slot, channel);

         // Force a positive test voltage over the selected buffered path
//         g_pmu->force(g_slot, g_pmuChan2,
//                      QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE,16.0,
//                      QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,50e-6,
//                      DcvPmu::ForceVoltage);
         // Force a positive test current over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
        		 QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
        		 2e-6, 10e-6,
        		 DcvPmu::ForceCurrent);
         g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);

         // Measure the voltage
         vpos = QtmuDcv_OviMeasureVoltage();

         // Force a negative test voltage over the selected buffered path
//         g_pmu->force(g_slot, g_pmuChan2,
//                      -QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_TEST_VOLTAGE,16.0,
//                      QTMU_CHECKER_BUFFERED_100V_IMPEDANCE_CURRENT_CLAMP,50e-6,
//                      DcvPmu::ForceVoltage);
         // Force a negative test current over the selected buffered path
         g_pmu->force(g_slot, g_pmuChan2,
        		 QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
        		 -2e-6, 10e-6,
        		 DcvPmu::ForceCurrent);
         g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY * 30, slot);

         // Measure the voltage
         vneg = QtmuDcv_OviMeasureVoltage();

         // Calculate the impedance
         if (EVt_CONNECTED_TO_TESTER)
             impedance = (vpos-vneg)/(2*2e-6);
         else
           impedance = dlog_tgt;

         sprintf(msg, "%s - %s - %s%s",
           qtmu_channel_names[channel],
           "100V Input Impedance",
           "Trimpot=", QTMU_Trim_Names[trim]);
         int testID = 1000*trim;
         //bool pass_test = Logger.between(slot, channel, impedance, msg);
         bool pass_test = tester->DLog(testID, msg, impedance,
           (dlog_tgt - QTMU_CHECKER_100V_IMPEDANCE_TOLERANCE),
           (dlog_tgt + QTMU_CHECKER_100V_IMPEDANCE_TOLERANCE),
           U_Ohms,
           "", slot, static_cast<int>(channel));
         pass_overall &= pass_test;

         // Gate OVI off
         g_pmu->gate_off(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

         QtmuDcv_DisconnectPath(slot, channel);

     } // end for (trimpot)

     // Be sure to restore the trim pot setting to nominal, since the checker
     // does this only when it starts up.
     qtmuRet = qtmu->SetCalpot(slot, channel, wiperB,
           QTMU_BUFFERED_PATH_100V_NOM_TRIM);
     QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, slot, channel);
     //EVt_delay(0.010, "qtmu->SetCalpot(100V)", __FILE__, __LINE__);
     tester->Wait(0.010);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_PhxBufferedPath100VInputImpedanceTest()

//---------------------------------------------------------------------
// Qtmuck_DirectPathOpenCircuitTest
//---------------------------------------------------------------------
bool Qtmuck_DirectPathOpenCircuitTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;
  int channel;
  double termination_voltage;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  tester->DLogTestSubtitle("qtmu_ck: Direct path open circuit termination test");

  dlog_tgt =     (QTMU_CHECKER_TGT_DIRECT_OPEN_CIRCUIT_VOLTAGE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
  qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      if (!g_sysPhx)
      {
         g_pmu->force(g_slot, g_pmuChan2,
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0,
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
                      DcvPmu::ForceCurrent);
      }
      else
      {
     	 // THCTL does not support force 0 current
         // Current program levels are not guaranteed for values less than 0.1% of ±range
         // Minimum current range for THCTL is 10e-6A
         g_pmu->force(g_slot, g_pmuChan2,
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0,
                      0.01e-6,10e-6,
                      DcvPmu::ForceCurrent);
      }
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);
      g_pmu->gate_on(g_slot, g_pmuChan2);
      qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the termination voltage
      if (EVt_CONNECTED_TO_TESTER)
        termination_voltage =
          QtmuDcv_OviMeasureVoltage();
      else
        termination_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Direct Termination Voltage");
      int testID = 0;
      bool pass_test = tester->DLog(testID, msg, termination_voltage,
        QTMU_CHECKER_MIN_DIRECT_OPEN_CIRCUIT_VOLTAGE,
        QTMU_CHECKER_MAX_DIRECT_OPEN_CIRCUIT_VOLTAGE,
        U_V, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

#if 0
      // Measure current again, with channel cal bus relay open.
      QtmuDcv_DisconnectPath(slot, channel);
      if (EVt_CONNECTED_TO_TESTER)
        termination_voltage =
          QtmuDcv_OviMeasureVoltage();
      else
        termination_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Direct Term Voltage - channel path OPEN");
      Logger.setTestID(1000);
      pass_test = Logger.between(slot, channel, termination_voltage, msg);
      pass_overall &= pass_test;
      QtmuDcv_ConnectCalBusRelay(slot, channel);
      // Restore state:  close channel relay.
      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);

#endif
#if 0
      // Measure current again, with backplane cal bus relay open.
      QtmuDcv_DisconnectCalbusFromBackplane(slot);
      if (EVt_CONNECTED_TO_TESTER)
        termination_voltage =
          QtmuDcv_OviMeasureVoltage();
      else
        termination_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Direct Term Voltage - bkpln relay OPEN");
      Logger.setTestID(2000);
      pass_test = Logger.between(slot, channel, termination_voltage, msg);
      pass_overall &= pass_test;
      // Restore state:  close bkpln cal bus relay.
      QtmuDcv_ConnectCalBusRelay(slot, channel);

#endif

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
      qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_DirectPathOpenCircuitTest()


//---------------------------------------------------------------------
// Qtmuck_IndirectPathOpenCircuitTest
//---------------------------------------------------------------------
bool Qtmuck_IndirectPathOpenCircuitTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = IndirectPath;
  int channel;
  double termination_voltage;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: Indirect path open circuit termination test");

  dlog_tgt =     (QTMU_CHECKER_TGT_INDIRECT_OPEN_CIRCUIT_VOLTAGE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
  qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
      int testID = 0;

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      if (!g_sysPhx)
      {
         g_pmu->force(g_slot, g_pmuChan2,
                      QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0,
                      QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
                      DcvPmu::ForceCurrent);
      }
      else
      {
     	 // THCTL does not support force 0 current
         // Current program levels are not guaranteed for values less than 0.1% of ±range
         // Minimum current range for THCTL is 10e-6A
         g_pmu->force(g_slot, g_pmuChan2,
                      QTMU_CHECKER_INDIRECT_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0,
                      0.01e-6,10e-6,
                      DcvPmu::ForceCurrent);
      }

      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

      g_pmu->gate_on(g_slot, g_pmuChan2);
      qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the termination voltage
      if (EVt_CONNECTED_TO_TESTER)
        termination_voltage =
          QtmuDcv_OviMeasureVoltage();
      else
        termination_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Indirect Termination Voltage");
      bool pass_test = tester->DLog(testID, msg, termination_voltage,
        QTMU_CHECKER_MIN_INDIRECT_OPEN_CIRCUIT_VOLTAGE,
        QTMU_CHECKER_MAX_INDIRECT_OPEN_CIRCUIT_VOLTAGE,
        U_V, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
      qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_IndirectPathOpenCircuitTest()


//---------------------------------------------------------------------
// Qtmuck_BufferedPath25VOpenCircuitTest
//---------------------------------------------------------------------
bool Qtmuck_BufferedPath25VOpenCircuitTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = BufferedPath_25V;
  int channel;
  double termination_voltage;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  tester->DLogTestSubtitle("qtmu_ck: 25V path open circuit termination test");

  dlog_tgt =     (QTMU_CHECKER_TGT_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
      int testID = 0;

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0, 
                   QTMU_CHECKER_BUFFERED_25V_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
                   DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * 10 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the termination voltage
      if (EVt_CONNECTED_TO_TESTER)
        termination_voltage =
          QtmuDcv_OviMeasureVoltage();
      else
        termination_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "25V Termination Voltage");
      bool pass_test = tester->DLog(testID, msg, termination_voltage,
        QTMU_CHECKER_MIN_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE,
        QTMU_CHECKER_MAX_BUFFERED_25V_OPEN_CIRCUIT_VOLTAGE,
        U_V, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_BufferedPath25VOpenCircuitTest()


//---------------------------------------------------------------------
// Qtmuck_BufferedPath100VOpenCircuitTest
//---------------------------------------------------------------------
bool Qtmuck_BufferedPath100VOpenCircuitTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = BufferedPath_100V;
  int channel;
  double termination_voltage;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  tester->DLogTestSubtitle("qtmu_ck: 100V path open circuit termination test");

  dlog_tgt =     (QTMU_CHECKER_TGT_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE);


  QtmuDcv_ConnectCalbusToBackplane(slot);

  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
      int testID = 0;

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0, 
                   QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
                   DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * 10 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Measure the termination voltage
      if (EVt_CONNECTED_TO_TESTER)
        termination_voltage =
          QtmuDcv_OviMeasureVoltage();
      else
        termination_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "100V Termination Voltage");
      bool pass_test = tester->DLog(testID, msg, termination_voltage,
        QTMU_CHECKER_MIN_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE,
        QTMU_CHECKER_MAX_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE,
        U_V, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_BufferedPath100VOpenCircuitTest()


//---------------------------------------------------------------------
// Qtmuck_DirectPathProtectionClampTest
//---------------------------------------------------------------------
bool Qtmuck_DirectPathProtectionClampTest(unsigned int slot)
{
  eQtmuFilter filter = FilterNotSpecified;
  eQtmuPath path = DirectPath;
  int channel;
  double protection_voltage;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: Direct path input protection clamp test");
  int testIDIncrement = 1000;


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
      int testID = 0;

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0, 
                   QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT,0.1,
                   DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      dlog_tgt =     (QTMU_CHECKER_TGT_DIRECT_PROTECTION_CLAMP_VOLTAGE);

      // Measure voltage
      if (EVt_CONNECTED_TO_TESTER)
        protection_voltage = QtmuDcv_OviMeasureVoltage();
      else
        protection_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Direct Clamp voltage (ipos)");
      bool pass_test = tester->DLog(testID, msg, protection_voltage,
        QTMU_CHECKER_MIN_DIRECT_PROTECTION_CLAMP_VOLTAGE,
        QTMU_CHECKER_MAX_DIRECT_PROTECTION_CLAMP_VOLTAGE,
        U_V, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0, 
                   -QTMU_CHECKER_DIRECT_PROTECTION_CLAMP_TEST_CURRENT,0.1,
                   DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      dlog_tgt =     (-QTMU_CHECKER_TGT_DIRECT_PROTECTION_CLAMP_VOLTAGE);

      // Measure voltage
      if (EVt_CONNECTED_TO_TESTER)
        protection_voltage =
          QtmuDcv_OviMeasureVoltage();
      else
        protection_voltage = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Direct Clamp voltage (ineg)");
      pass_test = tester->DLog(testID + testIDIncrement,
         msg, protection_voltage,
        -QTMU_CHECKER_MAX_DIRECT_PROTECTION_CLAMP_VOLTAGE,
        -QTMU_CHECKER_MIN_DIRECT_PROTECTION_CLAMP_VOLTAGE,
        U_V, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

      // Gate OVI off
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (channel)

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0,
               QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
               DcvPmu::ForceCurrent);
  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_DirectPathProtectionClampTest()


//---------------------------------------------------------------------
// Qtmuck_IndirectPathProtectionClampTest
//---------------------------------------------------------------------
// Vclamp circuit:
//
//   Dut  >---+- R100 -+------------+-----> Buffer
//            |        |+           |-
//            |     schotky      schotky
//            |        |-           |+
//           R50       |            |
//            |        |+3V         |-3V
//            |      Zener        Zener
//            |        |-           |+
//            +--------+------------+
//                    Gnd
//
// Dut V  -- Good circuit --          Dut V  -- Open diode --
//  ^                                  ^
//  |                                  |               +   <-- C
//  |                                  |
//  |               +   <-- C          |            +
//  |            +                     |
//  |         +   <-- knee             |         +   <-- no knee
//  |                                  |
//  |      +  <-- B                    |      +  <-- B
//  |                                  |
//  |   +                              |   +
//  |                                  |
//  |+   <-- A                         |+   <-- A
//  +-------------- Current ------>    +---------------- Current ---->

bool Qtmuck_IndirectPathProtectionClampTest(unsigned int slot)
{
  eQtmuFilter filter = Filter100KHz;
  eQtmuPath path = IndirectPath;
  int channel;
  double dlog_tgt;
  char msg[512];
  bool pass_overall = true;
  int testID = 0;

  // The displaySubTitle(name) must match diagRegistry.hxx
  tester->DLogTestSubtitle("qtmu_ck: Indirect path input protection clamp test");


  QtmuDcv_ConnectCalbusToBackplane(slot);

  // Connect OVI channel to backplane
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  g_pmu->force(g_slot, g_pmuChan2,
		       QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
               0.01e-6, 5e-6,
               DcvPmu::ForceCurrent);
  g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  for (channel = QTMU_SIGNAL1_A;
       channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++)
  {
  // Run the test for both the positive and negative clamp diode.
  for (int whichDiode = -1; whichDiode <= 1; whichDiode += 2)
  {

      QtmuDcv_ConnectFilterPath(slot, channel, filter, path);
      QtmuDcv_ConnectCalBusRelay(slot, channel);

      double iPointA = 0.0;
      double iPointB = QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_R50_CURRENT;
      double iPointC = QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_TEST_CURRENT;

	  // Reverse current polarity for the negative diode measurement(s).
	  if (whichDiode == -1) {
		 // iPointA:  0 * -1 is still 0
	     iPointB *= -1.0;
	     iPointC *= -1.0;
		  testID = 1000;
	  }

	  if (!g_sysPhx)
	  {
		  g_pmu->force(g_slot, g_pmuChan2,
				  QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
				  iPointA,0.1,
				  DcvPmu::ForceCurrent);
	  }
	  else
	  {
		  g_pmu->force(g_slot, g_pmuChan2,
				  QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
				  0.01e-6, 5e-6,
				  DcvPmu::ForceCurrent);
	  }
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      // Point A should be about 0V
	  // Non-zero measurements indicate ground offset between OVI and QTMU, or
	  // OVI measurement error.
      double vPointA = QtmuDcv_OviMeasureVoltage();
      // g_pmu->gate_off(g_slot, g_pmuChan2);

      if (g_enable_detailed_dlog) {
        if (whichDiode ==  1) {
          testID = 10;
          sprintf(msg, "vPointA - Vmeas when Iforce == 0.0 A (ipos)");
        } else {
          testID = 110;
          sprintf(msg, "vPointA - Vmeas when Iforce == 0.0 A (ineg)");
        }
        tester->DLog(testID,
          msg, vPointA,
          -0.050, 0.050,
          U_V, 
          "", slot, static_cast<int>(channel));
      }

      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0, 
                   iPointB,0.1,
                   DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

      // g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // Point B should be about 2.00V  (40 mA * 50 ohms)
      double vPointB = QtmuDcv_OviMeasureVoltage();
      // g_pmu->gate_off(g_slot, g_pmuChan2);

      double hilimit = 0.0;
      double lolimit = 0.0;
      if (g_enable_detailed_dlog) {
        //Logger.setUnit('V');
        if (whichDiode == 1) {
          testID = 20;
          hilimit = 2.300;
          lolimit = 1.700;
        }
        else {
          testID = 120;
          lolimit = -2.300;
          hilimit = -1.700;
        }
        tester->DLog(testID,
          "vPointB - Vmeas when Iforce == 40mA", vPointB,
          lolimit, hilimit,
          U_V, 
          "", slot, static_cast<int>(channel));
      }

      double deltaV = (vPointB - vPointA); // About 2V
      double deltaI = (iPointB - iPointA);
	   // Compute actual value of 50 ohm termination.
      double Res50 = deltaV / deltaI;

      // SPR 127219:  it's not necessary to change polarity, since deltaV and
      // deltaI both have correct polarity.  Calling fabs() will protect
      // against future changes to the formula above, and it shouldn't hurt
      // anything.
		Res50 = fabs(Res50);
      if (Res50 == 0.0)
      {
        Res50 = QTMU_CHECKER_TGT_INDIRECT_IMPEDANCE;
      }

      if (g_enable_detailed_dlog) {
        if (whichDiode ==  1) {
          testID = 30;
          hilimit = 2.300;
          lolimit = 1.700;
        }
        else {
          testID = 130;
          lolimit = -2.300;
          hilimit = -1.700;
        }
        tester->DLog(testID,
          "deltaV - vPointB - vPointA", deltaV,
          lolimit, hilimit,
          U_V, 
          "", slot, static_cast<int>(channel));
      }

      // No need to dlog deltaI; its value never changes.

      if (g_enable_detailed_dlog) {
        if (whichDiode ==  1) {
          testID = 50;
          sprintf(msg, "Res50 - 50 ohm resistor (ipos)");
        } else {
          testID = 150;
          sprintf(msg, "Res50 - 50 ohm resistor (ineg)");
        }
        hilimit = 63.0;
        lolimit = 43.0;
        tester->DLog(testID,
          msg, Res50,
          lolimit, hilimit,
          U_Ohms, 
          "", slot, static_cast<int>(channel));
      }

	  // TODO:  Force Voltage, not current, and it should be <= 4.7V, so that
	  // input current into the opamp will be <= 10 mA, even if the clamp
	  // diode is missing / broken.
      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0, 
                   iPointC,0.1,
                   DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

      // g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      double vPointC = QtmuDcv_OviMeasureVoltage();
      // g_pmu->gate_off(g_slot, g_pmuChan2);

      if (g_enable_detailed_dlog) {
        if (whichDiode ==  1) {
          testID = 60;;
          hilimit = 4.4;
          lolimit = 3.9;
        } else {
          testID = 160;;
          lolimit = -4.4;
          hilimit = -3.9;
        }
        tester->DLog(testID,
          "vPointC - voltage when forcing 85mA", vPointC,
          lolimit, hilimit,
          U_V, 
          "", slot, static_cast<int>(channel));
      }

	  // Compute the current flowing through the 100 ohm series resistor, by
	  // subtracting current in the termination resistor from the total OVI
	  // force current.
      double iRes_50  = vPointC / Res50;   // About 75ma
      double iRes_100 = iPointC - iRes_50; // About 5ma
	  if (whichDiode == -1) {
		if (iRes_100 > 0.0)
		  iRes_100 = 0.0;
	  }
	  else {   // positive clamp diode
      if (iRes_100 < 0.0)
        iRes_100 = 0.0;
	  }

      if (g_enable_detailed_dlog) {
        if (whichDiode ==  1) {
          testID = 70;
          hilimit = 0.085;
          lolimit = 0.075;
        } else {
          testID = 170;
          lolimit = -0.085;
          hilimit = -0.075;
        }
        tester->DLog(testID,
          "iRes_50  - calculated I thru 50 ohm R.", iRes_50,
          lolimit, hilimit,
          U_A,
          "", slot, static_cast<int>(channel));

        //Logger.setUnit('A');
        if (whichDiode ==  1) {
          testID = 80;
          hilimit = 0.008;
          lolimit = 0.003;
        } else {
          testID = 180;
          lolimit = -0.008;
          hilimit = -0.003;
        }
        tester->DLog(testID,
          "iRes_100 - calculated I thru 100 ohm R.", iRes_100,
          lolimit, hilimit,
          U_A,
          "", slot, static_cast<int>(channel));
      }

      double vRes_100 = iRes_100 * 100;    // Voltage across  100 Ohm

      if (g_enable_detailed_dlog) {
        if (whichDiode ==  1) {
          testID = 90;
          hilimit = 0.800;
          lolimit = 0.300;
        } else {
          testID = 190;
          lolimit = -0.800;
          hilimit = -0.300;
        }
        tester->DLog(testID,
          "vRes_100 - calculated V across 100 ohm R.", vRes_100,
          lolimit, hilimit,
          U_V,
          "", slot, static_cast<int>(channel));
      }

      // printf("iRes_100 = %fma\n", iRes_100 * 1000.0);
      // printf("vRes_100 = %fV\n", vRes_100);

      // Compute the voltage present at the anode (and also at the op-amp V+
      // input), as the difference between OVI Vforce and the voltage dropped
      // across the 100 ohm series resistor.
      double vDiode = vPointC - vRes_100;  // Clamp Voltage (at buffer in)


	  if (whichDiode == -1) {
		testID = 1000;
		hilimit  = (-QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
		lolimit  = (-QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
		dlog_tgt = (-QTMU_CHECKER_TGT_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
	  }
	  else {   // positive clamp diode
		testID = 0;
      lolimit  = (QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
      hilimit  = (QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
      dlog_tgt = (QTMU_CHECKER_TGT_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
	  }
      //Logger.setTarget(dlog_tgt);

      if (!EVt_CONNECTED_TO_TESTER)
        vDiode = dlog_tgt;

	  if (whichDiode == -1) {
		sprintf(msg, "%s - %s",
		  qtmu_channel_names[channel],
		  "Indirect Clamp voltage (ineg)");
	  }
	  else {   // positive clamp diode
      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Indirect Clamp voltage (ipos)");
	  }

      bool pass_test = tester->DLog(testID,
        msg, vDiode,
        lolimit, hilimit,
        U_V, 
        "", slot, static_cast<int>(channel));
      pass_overall &= pass_test;

#if 0
      // Repeat point C on the negative side
	  // TODO:  Maybe need to repeat point A and B on negative side, due to
	  // OVI inaccuracy.

      Logger.setLower(-QTMU_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
      Logger.setUpper(-QTMU_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
      dlog_tgt =     (-QTMU_CHECKER_TGT_INDIRECT_PROTECTION_CLAMP_VOLTAGE);
      Logger.setTarget(dlog_tgt);

      g_pmu->force(g_slot, g_pmuChan2,
                   QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0, 
                   -(iPointC),1.0,
                   DcvPmu::ForceCurrent);
      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);

	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      // g_pmu->gate_on(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

      vPointC = QtmuDcv_OviMeasureVoltage();
      g_pmu->gate_off(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

      iRes_50  = vPointC / Res50;      // About -75ma
      iRes_100 = (-iPointC) - iRes_50; // About  -5ma
      if (iRes_100 > 0.0)
        iRes_100 = 0.0;
      vRes_100 = iRes_100 * 100;    // Voltage across  100 Ohm
      vDiode = vPointC - vRes_100;  // Clamp Voltage (at buffer in)

      if (!EVt_CONNECTED_TO_TESTER)
        vDiode = dlog_tgt;

      sprintf(msg, "%s - %s",
        qtmu_channel_names[channel],
        "Indirect Clamp voltage (ineg)");
      pass_test = Logger.between(slot, channel, vDiode, msg);
      pass_overall &= pass_test;
#endif

      QtmuDcv_DisconnectPath(slot, channel);

  } // end for (whichDiode)
  } // end for (channel)

  g_pmu->force(g_slot, g_pmuChan2,
               QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_VOLTAGE_CLAMP,16.0,
               QTMU_CHECKER_BUFFERED_100V_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
               DcvPmu::ForceCurrent);
  // Disconnect OVI from backplane
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

  QtmuDcv_DisconnectCalbusFromBackplane(slot);

  return pass_overall;

} // end Qtmuck_IndirectPathProtectionClampTest()

