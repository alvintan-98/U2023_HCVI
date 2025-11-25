//******************************************************************************
//
//  Module : QTMU_Factory_Pre_Tests.cxx
//  Purpose: Source file for QTMU_Factory_Pre_Tests
//
// History
//   12 May 2011 vkurkchi            SPR 135014
//                                   test_method to testscape conversion.
//   12 Apr 2011 Armen Khachatryan   SPR 133560
//                                   Converted from DiagCriteria to tester->DLog().
//*****************************************************************************


// IMPORT LIBRARIES ************************************************************

#include "QtmuCk.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

#ifndef  _QTMUDUTIOTEST_H_
#include "QtmuDutIOTest.h"
#endif

// These enum constants apply only to the subtests of the Self-test circuit
// test.  Generally, the test ID numbers for the QTMU factory tests are
// specified in the registry (QTMU_Init.cxx).
enum Factory_Tests_testID {
   TEST_ID_SELFTEST_LEAK_LOWV           =     0,
   TEST_ID_SELFTEST_LEAK_HIGHV          = 10000,
   TEST_ID_SELFTEST_LEAK_HIGHI          = 20000,
   TEST_ID_SELFTEST_CKT_HIGHV_A         = 30000,
   TEST_ID_SELFTEST_CKT_HIGHV_B         = 40000,
   TEST_ID_SELFTEST_CKT_HIGHI           = 50000
};


// This struct associates test functions (actually, pointers to test
// functions) with the TestTool enable flags used for those tests.
struct testFunc {
   CCV_STATE (*testFuncPtr)(unsigned int);
   bool testEnableFlag;
};

// File-global flag to make TestTool parameters available to non-member
// functions.
static bool Enable_LED_Test = false;
static bool Enable_High_Volt_Leak_Test = false;
static bool Enable_High_Current_Leak_Test = false;
static bool Enable_High_Current_Circuit_Test = false;
static bool Enable_High_Volt_Circuit_Test = false;
static bool Enable_PLL_Test = false;

void loadQtmuFactoryPreTestsParams(){
    if(tester->GParmExists("Enable_LED_Test"))
       Enable_LED_Test = tester->GetGParmBool("Enable_LED_Test");

    if(tester->GParmExists("Enable_High_Volt_Leak_Test"))
       Enable_High_Volt_Leak_Test = tester->GetGParmBool("Enable_High_Volt_Leak_Test");

    if(tester->GParmExists("Enable_High_Current_Leak_Test"))
       Enable_High_Current_Leak_Test = tester->GetGParmBool("Enable_High_Current_Leak_Test");

    if(tester->GParmExists("Enable_High_Current_Circuit_Test"))
       Enable_High_Current_Circuit_Test = tester->GetGParmBool("Enable_High_Current_Circuit_Test");

    if(tester->GParmExists("Enable_High_Volt_Circuit_Test"))
       Enable_High_Volt_Circuit_Test = tester->GetGParmBool("Enable_High_Volt_Circuit_Test");

    if(tester->GParmExists("Enable_PLL_Test"))
       Enable_PLL_Test = tester->GetGParmBool("Enable_PLL_Test");
}
//------------------------------------------------------------------------------
CCV_STATE QtmuFactoryPreTests( UINT Slot )
{
   loadQtmuFactoryPreTestsParams();
   struct testFunc factoryPreTests[] = {
      // BEGIN  (after the DC tests)
	  // the QtmuLEDTest does not check any functionality of the board
	  // just to watch the LED turn ON and OFF. We can save 2 second time if disabled

//      { QtmuLEDTest,                               Enable_LED_Test },
      { QtmuSelfTestHighVoltLeakageCircuitTest,    Enable_High_Volt_Leak_Test},
      { QtmuSelfTestHighCurrentLeakageCircuitTest, Enable_High_Current_Leak_Test},
      { QtmuSelfTestHighCurrentCircuitTest,        Enable_High_Current_Circuit_Test},
      { QtmuSelfTestHighVoltCircuitTest,           Enable_High_Volt_Circuit_Test},
      { QtmuPLLTest,                               Enable_PLL_Test}
   };
   const unsigned int numTestFunc = sizeof(factoryPreTests) / sizeof(factoryPreTests[0]);

  bool overall_result = true;

  char msg[512];

  TESTHEAD_SLOT_TYPE this_type = StiIDriver::GetBoardType(Slot);
  if (this_type != TH_SLOT_QTMU)
  {
    snprintf(msg, sizeof(msg), "Slot %d is not a Qtmu", Slot);
    tester->DLog(0, msg, this_type, TH_SLOT_QTMU, TH_SLOT_QTMU, U_INT, "", Slot, TR_NO_INT);
    //This Dlog will fail allways, but it is more informative then DLogFailMessage. It
    //prints this_type and TH_SLOT_QTMU values also.
//    return CCV_ABORTED;
  }

  PhxXAdapterUtils::controlXAdapterCalRelays(Slot, true);
  for (unsigned int i = 0; i < numTestFunc; i++)
  {
    if ((! RESET_PUSHED) && (factoryPreTests[i].testEnableFlag)) {
      overall_result &= factoryPreTests[i].testFuncPtr(Slot);
    }
  }  // for i
  PhxXAdapterUtils::controlXAdapterCalRelays(Slot, false);

  if (RESET_PUSHED) {
    return CCV_NOT_RUN;
  }
  return overall_result ? CCV_PASSED : CCV_FAILED;

} // QTMU_Factory_Pre_Tests::Execute */

// NumberOfPulses == 0 means free-running waveform
static void StartSelfTestWaveform(unsigned int slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0)
{
   QtmuSelfTestWaveformParameters Waveform;

   Waveform.Source         = SelfTestPulse;
   Waveform.DC_Mode        = SelfTestHighCurrent;
   Waveform.Period         = Period;
   Waveform.PulseWidth     = PulseWidth;
   Waveform.NumberOfPulses = NumberOfPulses;

   qtmu->StartSelfTestWaveform(slot, &Waveform);
   // qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x4c0);
}

static void StartSelfTestWaveform(unsigned int slot, double Period)
{
   StartSelfTestWaveform(slot, Period, Period/2.0);
}

static void StopSelfTestWaveform(unsigned int slot)
{
  qtmu->StopSelfTestWaveform(slot);
}

/*static void BusSelfTestWaveformSelect(unsigned int slot, unsigned int channel)
{
   if (channel <= 2)   // one-based channel #
   {
      // TMU chan 0 trigger Select = TMU trigger, Stop Input Select = TMU
      // stop, start input select = TMU start.  See
      // tmu_fpga_reg_spec_rev_1_16.pdf for further details.
      QtmuSetRegister(slot, TMUA_TUCH0CTRL, (unsigned short int) 0x890);

      // tmu_trig[0,1] are selected for TMU channels 0 and 1 trigger (0-based)
      // fpga_sync_trig selected for tmu channels 2 and 3.  See
      // QTMU_FPGA_spec_rev22.doc for futher details.
      qtmu->SetRegister(slot, QTMU_BUS_TRG_SEL, (unsigned short int) 0xaf);
   }                            //trigger included
   else if (channel <= 4) {
      // TMU chan 0 trigger Select = DUT trigger, Stop Input Select = DUT A
      // stop, start input select = DUT A start.
      QtmuSetRegister(slot, TMUA_TUCH0CTRL, (unsigned short int) 0x9b4);
      // TMU chan 1 trigger Select = TMU trigger, Stop Input Select = TMU
      // stop, start input select = TMU start.
      QtmuSetRegister(slot, TMUA_TUCH1CTRL, (unsigned short int) 0x890);
      // tmu_trig[0,1] are selected for TMU channels 0 and 1 trigger
      // fpga_sync_trig selected for tmu channels 2 and 3
      qtmu->SetRegister(slot, QTMU_BUS_TRG_SEL, (unsigned short int) 0xaf);
   } else if (channel <= 6) {
      // Do same setups as above for channels on the second rider card.
      // TODO:  BUG!!  is: TMUA_TUCH1CTRL, should be: TMUB_TUCH1CTRL !!
      QtmuSetRegister(slot, TMUA_TUCH1CTRL, (unsigned short int) 0x9b4);
      QtmuSetRegister(slot, TMUB_TUCH0CTRL, (unsigned short int) 0x890);
      qtmu->SetRegister(slot, QTMU_BUS_TRG_SEL, (unsigned short int) 0xfa);
   } else if (channel <= 8) {
      QtmuSetRegister(slot, TMUB_TUCH0CTRL, (unsigned short int) 0x9b4);
      QtmuSetRegister(slot, TMUB_TUCH1CTRL, (unsigned short int) 0x890);
      qtmu->SetRegister(slot, QTMU_BUS_TRG_SEL, (unsigned short int) 0xfa);
   }                            //trigger included

}*/

/*static void SkipEventWaveForm(unsigned int slot, unsigned int numWavPer,
                              unsigned int numwavPWD, unsigned int PwdNum)
{
   qtmu->WriteRegister(slot, QTMU_MISC_RLYS, 0x4C0);    //high current
   qtmu->WriteRegister(slot, QTMU_WAV_PER, numWavPer);
   qtmu->WriteRegister(slot, QTMU_WAV_PWD, numwavPWD);
   qtmu->WriteRegister(slot, QTMU_PUL_NUM, PwdNum);
   qtmu->WriteRegister(slot, QTMU_SELF_SEL, 0x1);       //self generate
	qtmu->WaitWithSlotWrite(1000 * 150, slot);
   qtmu->WriteRegister(slot, QTMU_WAV_MOD, 0x0);        //limited pulse
   qtmu->WriteRegister(slot, QTMU_WAV_MOD, 0x1);        //limited pulse 
}*/


// QTMU register addresses.  See QTMU_FPGA_spec_rev22.doc for details.
// const unsigned int QTMU_SELF_SEL  = 0x045;  // defined in QtmuRegisters.h
const unsigned int QTMU_SELF_SEL1 = 0x046;
const unsigned int QTMU_SELF_SEL2 = 0x047;

// NumberOfPulses == 0 means free-running waveform
/*static void StartBusSelfTestWaveform(unsigned int slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0)
{
  QtmuSelfTestWaveformParameters Waveform;

  Waveform.Source         = SelfTestPulse;
  Waveform.DC_Mode        = SelfTestHighCurrent;
  Waveform.Period         = Period;
  Waveform.PulseWidth     = PulseWidth;
  Waveform.NumberOfPulses = NumberOfPulses;

  qtmu->StartSelfTestWaveform(slot, &Waveform);
  //C1_STRIGGER ON
  // Sel_4_trig = self-generated waveform
  qtmu->SetRegister(slot, QTMU_SELF_SEL2, (unsigned short int) 0x39);
  //C1_START&STOP ON
  // Sel_4_stop = self-gen waveform, Sel_4_start = self-gen waveform.
  qtmu->SetRegister(slot, QTMU_SELF_SEL1, (unsigned short int) 0xe79);
}*/

/*static void StartBusSelfTestWaveform(unsigned int slot, double Period)
{
  StartBusSelfTestWaveform(slot, Period, Period/2.0);
}*/

/*static void StartSelfTestWaveformHighVolt(unsigned int slot, double Period,
                                   double PulseWidth,
                                   unsigned int NumberOfPulses = 0)
{
   QtmuSelfTestWaveformParameters Waveform;

   Waveform.Source = SelfTestPulse;
   Waveform.DC_Mode = SelfTestHighVoltage;
   Waveform.Period = Period;
   Waveform.PulseWidth = PulseWidth;
   Waveform.NumberOfPulses = NumberOfPulses;

   qtmu->StartSelfTestWaveform(slot, &Waveform);
   // qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x4c0);
}*/

/*static void StartSelfTestWaveformHighVolt(unsigned int slot, double Period)
{
   StartSelfTestWaveformHighVolt(slot, Period, Period / 2.0);
}*/



const double PLL_TEST_VOH_HYST = 100.0E-3;
const double PLL_TEST_VOL_HYST = 100.0E-3;
const double PLL_TEST_VOL =  500.0E-3;
const double PLL_TEST_VOH = 1500.0E-3;

CCV_STATE QtmuPLLTest(unsigned int slot)
{
   QtmuFallParameters FallParameters;
   QtmuArmParameters  ArmParameters;
   int channel;
   char msg[512];
   bool done;
   bool all_pass = true;
   unsigned short Read_en, read_value, compare_read;
   unsigned short expected_1 = 0x000;
   const char *PLL_TEST_NAME = "qtmu_ck: PLL Test";
   const unsigned int pll_reg_addr[] = {
         0x0A3,   // ACAM 0, rider card 0
         0x0B3,   // ACAM 1, rider card 0
         0x0C3,   // ACAM 2, rider card 0
         0x0D3,   // ACAM 3, rider card 0
         0x1A3,   // ACAM 0, rider card 1
         0x1B3,   // ACAM 1, rider card 1
         0x1C3,   // ACAM 2, rider card 1
         0x1D3    // ACAM 3, rider card 1
   };
   const unsigned int num_pll_reg = sizeof(pll_reg_addr) /
      sizeof(pll_reg_addr[0]);
   const char *refDesignator[num_pll_reg] = {
      "TMUA K0 = U22", "TMUA K1 = U35", "TMUA K2 = U59", "TMUA K3 = U71",
      "TMUB K4 = U22", "TMUA K5 = U35", "TMUB K6 = U59", "TMUB K7 = U71"
   };

   // Set measurement parameters
   FallParameters.Samples = 1;

   // Set the arming mode parameters that we want to test
   // CPU trigger
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay  = 0.0;
   ArmParameters.EventDelay = 0;

   tester->DLogTestTitle(PLL_TEST_NAME);
   ForceAll = 1;

   // Loop for all signal inputs
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++)
   {
      if (RESET_PUSHED) {
         break;
      }

      // Test only those that passed the connectivity test
      if (DirectPathConnectivity[channel] || ForceAll)
      {
         snprintf(msg, sizeof(msg), " slot %d - %s (Direct path)", slot, qtmu_channel_names[channel]);
         // Connect path to calbus
         qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified, QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_MAX_DIRECT_PATH_VOLTAGE);
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaitWithSlotWrite(2*QTMU_RELAY_DELAY, slot);

         qtmu->SetVol     (slot, channel, PLL_TEST_VOL);
         qtmu->SetVolHyst (slot, channel, PLL_TEST_VOL_HYST);
         qtmu->SetVoh     (slot, channel, PLL_TEST_VOH);
         qtmu->SetVohHyst (slot, channel, PLL_TEST_VOH_HYST);
       
         // Set the measurement mode
         qtmu->SetFallMode(slot, channel, &FallParameters);
         // Test every arming mode we want
         qtmu->SetArmMode (slot, channel, &ArmParameters);
         // Start the measurement
         qtmu->Start      (slot, channel);
         // and now start the self-test waveform
         StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
         //// Wait a while to make sure the measurement has completed
         qtmu->WaitWithSlotWrite(int(QTMU_CHECKER_SELF_TEST_PERIOD*1.0E6)*25, slot);
          
         // TODO:  Why do we read the measurement status, but don't do
         // anything with the value?
         qtmu->MeasurementStatus    (slot, channel, &done);

         StiIDriver::Wait(1); //wait 1 second for PLL to lock
         StopSelfTestWaveform(slot);
         // Disconnect the path from the calbus
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
      }   // if DirectPathConnectivity
   }  // for channel
   StiIDriver::Wait(1); //wait 1 second for PLL to lock

   for (unsigned int k=0; k<num_pll_reg; k++)  
   {
      if (RESET_PUSHED) {
         all_pass = false;
         break;
      }

      Read_en = pll_reg_addr[k];

      qtmu->ReadRegister(slot, Read_en, &read_value);

      // bit D10 is the "not locked bit," see the tmu register spec.
      compare_read = 0x400 & read_value;
      {
         all_pass = false;
         snprintf(msg, sizeof(msg), "TMU PLL Lock rider %d, TDC %d  %s",
            (k/4), (k%4), refDesignator[k]);

         int testID = 0 + (k*10000);
         all_pass = tester->DLog(testID, msg, compare_read,  // TODO all_pass doesn't accumulate  results, Why ?
                                 expected_1,
                                 expected_1,
                                 U_INT, "", static_cast<int>(slot), TR_NO_INT/*channel*/);
      }

   }   // for k


   // log result
   if (RESET_PUSHED) {
      snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
            slot, PLL_TEST_NAME);
      tester->DLogTestMessage(0, msg);
   }
   else {
      if (!all_pass) {
         snprintf(msg, sizeof(msg), "TMUA K0 = U22 TMUA; K1 = U35; K2 = U59; K3 = U71" );
         tester->DLogTestMessage(0, msg);
         snprintf(msg, sizeof(msg), "TMUB K4 = U22 TMUA; K5 = U35; K6 = U59; K7 = U71" );
         tester->DLogTestMessage(0, msg);
         snprintf(msg, sizeof(msg), "Slot %d - %s (TED->Stop & Start ACAMs)     FAILED", slot, PLL_TEST_NAME);
         tester->DLogTestMessage(0, msg);
      }
      else {
         snprintf(msg, sizeof(msg), "Slot %d - %s (TED->Stop & Start ACAMs)     PASSED",
               slot, PLL_TEST_NAME);
         tester->DLogTestMessage(0, msg);
      }
   }  // else (!RESET_PUSHED)

   return all_pass ? CCV_PASSED : CCV_FAILED;
}



const double MIN_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE  = -20.0E-3;
const double MAX_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE  =  20.0E-3;
const char *HighVLeakTitle    = "qtmu_ck: SelfTest High Voltage Leakage Test";
const char *HighILeakTitle    = "qtmu_ck: SelfTest High Current Leakage Test";
const char *HighVCircuitTitle = "qtmu_ck: SelfTest High Voltage Test";
const char *HighICircuitTitle = "qtmu_ck: SelfTest High Current Test";
//const unsigned int g_pmuChan2 = 1; // OVI channel to be used in all tests
//const unsigned int QTMU_CHECKER_OVI_RELAY_DELAY =  5;   // in msec

// QTMU_MISC_RLY register control bits
const unsigned int MISC_RLY_W0 = 0x0004;
const unsigned int MISC_RLY_W1 = 0x0020;
const unsigned int MISC_RLY_W2 = 0x0080;
const unsigned int MISC_RLY_W3 = 0x0400;
const unsigned int MISC_RLY_W4 = 0x2000;
const unsigned int MISC_RLY_W5 = 0x8000;
const unsigned int DUT_TEST_CON_CONNECT    = 0x10;
const unsigned int DUT_TEST_CON_DISCONNECT = 0x00;


/*Measure offset voltage for all channels at Direct Path.  
Ovi forcing 0V then measuring all offset voltages.*/
CCV_STATE QtmuSelfTestHighVoltLeakageCircuitTest(unsigned int slot)
{
   int channel;
   double termination_voltage = 0.0;
   char msg[512];
   bool pass = true;

   // initial log
   tester->DLogTestTitle(HighVLeakTitle);

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

   //qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

   ForceAll = 1;
   // The self-test ckt is a one-per-board resource, so there's no need to
   // loop over all channels.
   //for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TOTAL_INPUTS_PER_BOARD; channel++) 
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      if (RESET_PUSHED) {
         break;
      }

      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         snprintf(msg, sizeof(msg), " %s", qtmu_channel_names[channel]);

         //turn off Wave form

         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);
         //close high selftest voltage relay
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x0780);
         qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         g_pmu->force(g_slot, g_pmuChan2,
                      500.0e-3,16.0, 
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
                      DcvPmu::ForceCurrent);
         g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

         // Gate OVI on
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

         // Measure the termination voltage
         termination_voltage = 0.0;

         g_pmu->measure(g_slot,g_pmuChan2,&termination_voltage);

         pass &=
             tester->DLog(TEST_ID_SELFTEST_LEAK_HIGHV, msg, termination_voltage,
                          MIN_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE,
                          MAX_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE,
                          U_V, "", slot, channel);



         // Gate OVI off
         g_pmu->gate_off(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
      }                         // if DirectPathConnectivity[]

   }                            // for channel

   // Disconnect OVI from backplane
   g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->open_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
   StopSelfTestWaveform(slot);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

#if 0
   // log result
   if (RESET_PUSHED) {
      snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
            slot, HighVLeakTitle);
      tester->DLogTestMessage(0, msg);
   }
   else {
      if (pass) {
         snprintf(msg, sizeof(msg), "Slot %d - %s PASSED", slot, HighVLeakTitle);
         tester->DLogTestMessage(0, msg);
      } else {
         snprintf(msg, sizeof(msg), "Slot %d - %s FAILED", slot, HighVLeakTitle);
         tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
      }
   }  // else (!RESET_PUSHED)
#endif

   return pass ? CCV_PASSED : CCV_FAILED;

}

CCV_STATE QtmuSelfTestHighCurrentLeakageCircuitTest(unsigned int slot)
{
   int channel;
   double termination_voltage = 0.0;
   char msg[512];
   BOOL pass = TRUE;

   // initial log
   tester->DLogTestTitle(HighILeakTitle);

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

   //qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

   ForceAll = 1;

   // The self-test ckt is a one-per-board resource, so there's no need to
   // loop over all channels.
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      // Only perform this test on channels that (so far) have connectivity
      if (RESET_PUSHED) {
         break;
      }

      if (DirectPathConnectivity[channel] || ForceAll) {
         snprintf(msg, sizeof(msg), " %s", qtmu_channel_names[channel]);

         //turn off Wave form
         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);
         //close high selftest current relay
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x04C0);
         qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         g_pmu->force(g_slot, g_pmuChan2,
                      500.0e-3,16.0, 
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
                      DcvPmu::ForceCurrent);
         g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

         // Gate OVI on
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

         // Measure the termination voltage
         termination_voltage = 0.0;

         g_pmu->measure(g_slot,g_pmuChan2,&termination_voltage);


         pass &=
              tester->DLog(TEST_ID_SELFTEST_LEAK_HIGHV, msg, termination_voltage,
                           MIN_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE,
                           MAX_SELFTEST_LEAKAGE_CIRCUIT_VOLTAGE,
                           U_V, "", slot, channel);



         // Gate OVI off
         g_pmu->gate_off(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
      }

   }

   // Disconnect OVI from backplane
   g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->open_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
   StopSelfTestWaveform(slot);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

   // log result
   if (RESET_PUSHED) {
      snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
            slot, HighILeakTitle);
      tester->DLogTestMessage(0, msg);
   }
   else {
      if (pass) {
         snprintf(msg, sizeof(msg), "Slot %d - %s PASSED", slot, HighILeakTitle);
         tester->DLogTestMessage(0, msg);
      } else {
         snprintf(msg, sizeof(msg), "Slot %d - %s FAILED", slot, HighILeakTitle);
         tester->DLogTestMessage(0, msg);
      }
   }  // else (!RESET_PUSHED)

   return pass ? CCV_PASSED : CCV_FAILED;
}

const double MIN_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE = (2.3);
const double MAX_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE = (2.7);

CCV_STATE QtmuSelfTestHighCurrentCircuitTest(unsigned int slot)
{
   int channel;
   double termination_voltage = 0.0;
   char msg[512];
   bool pass = true;

   // initial log
   tester->DLogTestTitle(HighICircuitTitle);

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

   //qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
   ForceAll = 1;

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      if (RESET_PUSHED) {
         break;
      }

      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
         snprintf(msg, sizeof(msg), "%s", qtmu_channel_names[channel]);

         //turn off Wave formQTMU_SELF_SEL
         qtmu->SetRegister(slot, QTMU_MISC_RLYS,
                           (unsigned short int) 0x04C0);
         qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x3);
         qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         g_pmu->force(g_slot, g_pmuChan2,
                      15.0,16.0, 
                      QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,5e-6,
                      DcvPmu::ForceCurrent);
         g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);

         // Gate OVI on
         g_pmu->gate_on(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

         // Measure the termination voltage
         termination_voltage = 0.0;

         g_pmu->measure(g_slot,g_pmuChan2,&termination_voltage);

         double target = (((MAX_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE -
                         MIN_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE) / 2) +
                       MIN_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE);
         if (! EVt_CONNECTED_TO_TESTER) {
            termination_voltage = target;
         }

         pass &=
             tester->DLog(TEST_ID_SELFTEST_CKT_HIGHI, msg, termination_voltage,
                          MIN_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE,
                          MAX_SELFTEST_HIGHCURRENT_CIRCUIT_VOLTAGE,
                          U_V, "", slot, channel);


         // Gate OVI off
         g_pmu->gate_off(g_slot, g_pmuChan2);
		qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
      }

   }

   StopSelfTestWaveform(slot);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
   // Disconnect OVI from backplane
   g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->open_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
   qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);

#if 0
   // log result
   if (RESET_PUSHED) {
      snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
            slot, HighICircuitTitle);
      tester->DLogTestMessage(0, msg);
   }
   else {
      if (pass) {
         snprintf(msg, sizeof(msg), "Slot %d - %s PASSED", slot, HighICircuitTitle);
         tester->DLogTestMessage(0, msg);
      } else {
         snprintf(msg, sizeof(msg), "Slot %d - %s FAILED", slot, HighICircuitTitle);
         tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
      }
   }  // else (!RESET_PUSHED)
#endif

   return pass ? CCV_PASSED : CCV_FAILED;
}

const double MIN_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE = 14.5;
const double MAX_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE = 15.5;
const double MIN_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE = 4.5;
const double MAX_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE = 5.5;

CCV_STATE QtmuSelfTestHighVoltCircuitTest(unsigned int slot)
{
   int channel;
   double termination_voltage = 0.0;
   char msg[512];
   bool pass = true;
   double target;

   // initial log
   tester->DLogTestTitle(HighVCircuitTitle);

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

   //qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   // Connect OVI channel to backplane
   g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

   ForceAll = 1;

   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL1_A; channel++) {
      if (RESET_PUSHED) {
         break;
      }

      // Only perform this test on channels that (so far) have connectivity
      if (DirectPathConnectivity[channel] || ForceAll) {
    	  if (!g_sysPhx)
    		  // the following code is disabled for Phoenix because THCTL pmu only measure up to 10V.
    		  // this circuit is tested in the checker's PathFunction_Tests
    	  {
    		  // Close U184 (HIV_SELF_TET_CON), and U32 (low/hi voltage
    		  // self-test path).  Open the high-current self-test path.
    		  qtmu->SetRegister(slot, QTMU_MISC_RLYS,
    				  (unsigned short int) 0x0780);
    		  qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
    		  // Set Self-test circuit to drive high (level).
    		  qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x3);
				qtmu->WaitWithSlotWrite(1000 * 10, slot);
    		  // Force zero current, and set Vclamps to a wide tolerance around
    		  // the expected self-test output voltage.      BJW, SPR 125406
    		  g_pmu->force(g_slot, g_pmuChan2,
    				  MAX_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE,16.0,
    				  QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,50e-3,
    				  DcvPmu::ForceCurrent);
    		  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);
    		  // Gate OVI on
    		  g_pmu->gate_on(g_slot, g_pmuChan2);
				qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

    		  // Measure the termination voltage
    		  termination_voltage = 0.0;

    		  g_pmu->measure(g_slot,g_pmuChan2,&termination_voltage);

    		  target = (((MAX_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE -
    				  MIN_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE) / 2) +
    				  MIN_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE);
    		  if (! EVt_CONNECTED_TO_TESTER) {
    			  termination_voltage = target;
    		  }

    		  snprintf(msg, sizeof(msg), "%s U184 closed",
    				  qtmu_channel_names[channel]);
    		  pass &=
    				  tester->DLog(TEST_ID_SELFTEST_CKT_HIGHV_A, msg, termination_voltage,
    						  MIN_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE,
    						  MAX_SELFTEST_HIGHVOLT_CIRCUIT_VOLTAGE,
    						  U_V, "", slot, channel);


    		  qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);
    		  // Gate OVI off
    		  g_pmu->gate_off(g_slot, g_pmuChan2);
				qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
    	  }
    	  // Open U184 (HIV_SELF_TET_CON), and close U32 (low/hi voltage
    	  // self-test path).  Open the high-current self-test path.
    	  qtmu->SetRegister(slot, QTMU_MISC_RLYS,
    			  (unsigned short int) 0x0680);
    	  qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
    	  // Set Self-test circuit to drive high (level).
    	  qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x3);
    	  qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
    	  // Force zero current, and set Vclamps to a wide tolerance around
    	  // the expected self-test output voltage.      BJW, SPR 125406
    	  g_pmu->force(g_slot, g_pmuChan2,
    			  MAX_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE,16.0,
    			  QTMU_CHECKER_DIRECT_OPEN_CIRCUIT_TEST_CURRENT,50e-3,
    			  DcvPmu::ForceCurrent);
    	  g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);
    	  // Gate OVI on
    	  g_pmu->gate_on(g_slot, g_pmuChan2);
			qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY, slot);

    	  termination_voltage = 0.0;

    	  g_pmu->measure(g_slot,g_pmuChan2,&termination_voltage);

    	  target = (((MAX_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE -
    			  MIN_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE) / 2) +
    			  MIN_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE);
    	  if (! EVt_CONNECTED_TO_TESTER) {
    		  termination_voltage = target;
    	  }

    	  snprintf(msg, sizeof(msg), "%s U184 open",
    			  qtmu_channel_names[channel]);
    	  pass &=
    			  tester->DLog(TEST_ID_SELFTEST_CKT_HIGHV_B, msg, termination_voltage,
    					  MIN_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE,
    					  MAX_SELFTEST_LOWVOLT_CIRCUIT_VOLTAGE,
    					  U_V, "", slot, channel);


    	  // Gate OVI off
    	  g_pmu->gate_off(g_slot, g_pmuChan2);
			qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);
      }

   }
   StopSelfTestWaveform(slot);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
   // Disconnect OVI from backplane
   g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->open_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(QTMU_CHECKER_OVI_RELAY_DELAY * 1000, slot);
   qtmu->SetRegister(slot, QTMU_SELF_SEL, (unsigned short int) 0x0);

   // Disconnect the QTMU from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
	qtmu->WaitWithSlotWrite(QTMU_CHECKER_OVI_RELAY_DELAY * 1000, slot);

#if 0
   if (RESET_PUSHED) {
      snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
            slot, HighVCircuitTitle);
      tester->DLogTestMessage(0, msg);
   }
   else {
      if (pass) {
         snprintf(msg, sizeof(msg), "Slot %d - %s PASSED", slot, HighVCircuitTitle);
         tester->DLogTestMessage(0, msg);
      } else {
         snprintf(msg, sizeof(msg), "Slot %d - %s FAILED", slot, HighVCircuitTitle);
         tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
      }
   }  // else (!RESET_PUSHED)
#endif

   return pass ? CCV_PASSED : CCV_FAILED;
}



