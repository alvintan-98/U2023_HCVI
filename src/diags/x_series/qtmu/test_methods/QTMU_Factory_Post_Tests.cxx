//******************************************************************************
//
//  Module : QTMU_Factory_Post_Tests.cxx
//  Purpose: Source file for QTMU_Factory_Post_Tests
//
// History
//   12 May 2011 vkurkchi            SPR 135014
//                                   test_method to testscape conversion.
//   11 Apr 2011 Armen Khachatryan   SPR 133560
//                                   Converted from DiagCriteria to tester->DLog().
//*****************************************************************************


// IMPORT LIBRARIES ************************************************************

#include "QtmuCk.h"
#include "DcvPmu.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "PhxXAdapterUtils.h"

using namespace LTXC;

#ifndef  _QTMUDUTIOTEST_H_
#include "QtmuDutIOTest.h"
#endif

// This struct associates test functions (actually, pointers to test
// functions) with the TestTool enable flags used for those tests.
struct testFunc {
   CCV_STATE (*testFuncPtr)(unsigned int);
   bool testEnableFlag;
};

static bool Enable_Bus_Freq_Test = false;
static bool Enable_Bus_Period_Test = false;
static bool Enable_Bus_Duty_Cycle_Test = false;
static bool Enable_Bus_Rise_Time_Test = false;
static bool Enable_Coarse_Trigger_Test = false;
static bool Enable_Delay_Arm_Test = false;
static bool Enable_Level_Shift_Test = false;
static bool Enable_Comparator_Test = false;
static bool Enable_Trigger_Comparator_Test = false;
static bool Enable_25V_Compensation_Test = false;
static bool Enable_100V_Compensation_Test = false;

void loadQtmuFactoryPostTestsParams()
{
	if (!g_sysPhx) // these tests disabled for Osprey QTMPx board
	{
		if(tester->GParmExists("Enable_Bus_Freq_Test"))
			Enable_Bus_Freq_Test = tester->GetGParmBool("Enable_Bus_Freq_Test");

		if(tester->GParmExists("Enable_Bus_Period_Test"))
			Enable_Bus_Period_Test = tester->GetGParmBool("Enable_Bus_Period_Test");

		if(tester->GParmExists("Enable_Bus_Duty_Cycle_Test"))
			Enable_Bus_Duty_Cycle_Test = tester->GetGParmBool("Enable_Bus_Duty_Cycle_Test");

		if(tester->GParmExists("Enable_Bus_Rise_Time_Test"))
			Enable_Bus_Rise_Time_Test = tester->GetGParmBool("Enable_Bus_Rise_Time_Test");
	}

    if(tester->GParmExists("Enable_Coarse_Trigger_Test"))
       Enable_Coarse_Trigger_Test = tester->GetGParmBool("Enable_Coarse_Trigger_Test");

    if(tester->GParmExists("Enable_Delay_Arm_Test"))
       Enable_Delay_Arm_Test = tester->GetGParmBool("Enable_Delay_Arm_Test");

    if(tester->GParmExists("Enable_Level_Shift_Test"))
       Enable_Level_Shift_Test = tester->GetGParmBool("Enable_Level_Shift_Test");

    if(tester->GParmExists("Enable_Comparator_Test"))
       Enable_Comparator_Test = tester->GetGParmBool("Enable_Comparator_Test");

    if(tester->GParmExists("Enable_Trigger_Comparator_Test"))
       Enable_Trigger_Comparator_Test = tester->GetGParmBool("Enable_Trigger_Comparator_Test");

    // Disable Qtmu25VACCompensationTest and Qtmu100VACCompensationTest for Osprey tester
    //
    if (g_sysPhx)
    {
    	Enable_25V_Compensation_Test = false;
    	Enable_100V_Compensation_Test = false;
    }
    else
    {
    	if(tester->GParmExists("Enable_25V_Compensation_Test"))
    		Enable_25V_Compensation_Test = tester->GetGParmBool("Enable_25V_Compensation_Test");

    	if(tester->GParmExists("Enable_100V_Compensation_Test"))
    		Enable_100V_Compensation_Test = tester->GetGParmBool("Enable_100V_Compensation_Test");
    }
}

//------------------------------------------------------------------------------
CCV_STATE QtmuFactoryPostTests( UINT Slot )
{
   loadQtmuFactoryPostTestsParams();
   struct testFunc factoryPostTests[] = {
      { QtmuBusFreqTest,                           Enable_Bus_Freq_Test},
      { QtmuBusPeriodTest,                         Enable_Bus_Period_Test},
      { QtmuBusDutyCycleTest,                      Enable_Bus_Duty_Cycle_Test},
      { QtmuBusRiseTimeTest,                       Enable_Bus_Rise_Time_Test},
      { QtmuFrequencyCoarseTriggerDelayInFPGATest, Enable_Coarse_Trigger_Test},
      { QtmuDelayArmTest,                          Enable_Delay_Arm_Test},
      { QtmuLevelShiftingTest,                     Enable_Level_Shift_Test},
      { QtmuComparatorTest,                        Enable_Comparator_Test},
      { QtmuTriggerComparatorTest,                 Enable_Trigger_Comparator_Test},
      { Qtmu25VACCompensationTest,                 Enable_25V_Compensation_Test},
      { Qtmu100VACCompensationTest,                Enable_100V_Compensation_Test}
   };
   const unsigned int numTestFunc = sizeof(factoryPostTests) / sizeof(factoryPostTests[0]);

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

  for (unsigned int i = 0; i < numTestFunc; i++)
  {
    if ((! RESET_PUSHED) && (factoryPostTests[i].testEnableFlag)) {
      overall_result &= factoryPostTests[i].testFuncPtr(Slot);
    }
  } // for i

  if (RESET_PUSHED) {
    return CCV_NOT_RUN;
  }
  return overall_result ? CCV_PASSED : CCV_FAILED;

} // QTMU_Factory_Post_Tests::Execute */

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

static void BusSelfTestWaveformSelect(unsigned int slot, unsigned int channel)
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

}

static void SkipEventWaveForm(unsigned int slot, unsigned int numWavPer,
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
}


// QTMU register addresses.  See QTMU_FPGA_spec_rev22.doc for details.
// const unsigned int QTMU_SELF_SEL  = 0x045;  // defined in QtmuRegisters.h
const unsigned int QTMU_SELF_SEL1 = 0x046;
const unsigned int QTMU_SELF_SEL2 = 0x047;

// NumberOfPulses == 0 means free-running waveform
static void StartBusSelfTestWaveform(unsigned int slot, double Period, double PulseWidth, unsigned int NumberOfPulses = 0)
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
}

static void StartBusSelfTestWaveform(unsigned int slot, double Period)
{
  StartBusSelfTestWaveform(slot, Period, Period/2.0);
}

static void StartSelfTestWaveformHighVolt(unsigned int slot, double Period,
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
}

static void StartSelfTestWaveformHighVolt(unsigned int slot, double Period)
{
   StartSelfTestWaveformHighVolt(slot, Period, Period / 2.0);
}



const unsigned int BUS_FREQ_TEST_EVENTS_PER_SAMPLE    = 100000;
const unsigned int BUS_PERIOD_TEST_EVENTS_PER_SAMPLE  = 100000;
const double FACTORY_TEST_VOL                     =  500.0E-3;
const double FACTORY_TEST_VOH                     = 1500.0E-3;
const double FACTORY_TEST_VOH_HYST                = 100.0E-3;
const double FACTORY_TEST_VOL_HYST                = 100.0E-3;
const double BUS_FREQ_FAST_SELF_TEST_PERIOD   = 60.0E-9;
const double BUS_FREQ_FAST_SELF_TEST_FREQ     = (1.0 / 60.0E-9);
const char * BUS_FREQUENCY_TEST_NAME  = "qtmu_ck: Bus Freq Test";
const char * BUS_PERIOD_TEST_NAME     = "qtmu_ck: Bus Period Test";
const char * BUS_DUTY_CYCLE_TEST_NAME = "qtmu_ck: Bus Duty Cycle Test";
const char * BUS_RISE_TIME_TEST_NAME  = "qtmu_ck: Bus Rise Time Test";

CCV_STATE QtmuBusFreqTest(unsigned int slot)
{
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned int wait_time;
   double frequency;
   double *measured_value;
   unsigned int *event_count = NULL;
   char msg[512];
   const char *meas_msg[] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   const unsigned int num_measurement_modes =
       sizeof(meas_msg) / sizeof(meas_msg[0]);
   QtmuFrequencyParameters FrequencyParameters[num_measurement_modes];
   bool done;
   bool all_pass = true;
   bool tmubustest = true;
   if (!g_sysPhx)
   {
	   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
	   if (tmubustest) {
	      // 2009-04-30:  Hoai says do not run this test on a qtmu (974-1045):
	      // there's a board layout problem that may cause a failure.  I have seen
	      // it pass on at least one qtmu board, though (SN 11374588).
	      tmubustest = (!strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING)) ;
	   }
   }
   else
   {
		  const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		  const Core::InstrumentId &instrId(instr->getId());
	      tmubustest = (!strcmp(instrId.partNum().c_str(), QTMPX_PART_NUMBER_STRING)) ;
   }
   if (! EVt_CONNECTED_TO_TESTER) {
      tmubustest = true;
   }

   if (tmubustest) {

      tester->DLogTestTitle(BUS_FREQUENCY_TEST_NAME);
      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      FrequencyParameters[0].StartEdge = RisingEdge;
      FrequencyParameters[0].StartThreshold = Voh;
      FrequencyParameters[0].MuxMode = false;
      FrequencyParameters[0].EventsPerSample = BUS_FREQ_TEST_EVENTS_PER_SAMPLE;
      FrequencyParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      FrequencyParameters[1].StartEdge = RisingEdge;
      FrequencyParameters[1].StartThreshold = Vol;
      FrequencyParameters[1].MuxMode = false;
      FrequencyParameters[1].EventsPerSample = BUS_FREQ_TEST_EVENTS_PER_SAMPLE;
      FrequencyParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      FrequencyParameters[2].StartEdge = FallingEdge;
      FrequencyParameters[2].StartThreshold = Voh;
      FrequencyParameters[2].MuxMode = false;
      FrequencyParameters[2].EventsPerSample = BUS_FREQ_TEST_EVENTS_PER_SAMPLE;
      FrequencyParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      FrequencyParameters[3].StartEdge = FallingEdge;
      FrequencyParameters[3].StartThreshold = Vol;
      FrequencyParameters[3].MuxMode = false;
      FrequencyParameters[3].EventsPerSample = BUS_FREQ_TEST_EVENTS_PER_SAMPLE;
      FrequencyParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmNotSelected;
      // ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      //QtmuForceAllTests();
      ForceAll = 1;
      //// Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         if (RESET_PUSHED) {
            break;
         }

         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);

            qtmu->SetVol(slot, channel, FACTORY_TEST_VOL);
            qtmu->SetVolHyst(slot, channel, FACTORY_TEST_VOL_HYST);
            qtmu->SetVoh(slot, channel, FACTORY_TEST_VOH);
            qtmu->SetVohHyst(slot, channel, FACTORY_TEST_VOH_HYST);

            qtmu->SetArmMode(slot, channel, &ArmParameters);
            for (MeasurementMode = 0;
                 MeasurementMode < num_measurement_modes;
                 MeasurementMode++) {
               if (RESET_PUSHED) {
                  break;
               }

               bool pass = true;
               snprintf(msg, sizeof(msg), " %s %s",
                    qtmu_channel_names[channel], meas_msg[MeasurementMode]);

               // Set the measurement mode
               qtmu->SetFrequencyMode(slot, channel,
                                      &FrequencyParameters
                                      [MeasurementMode]);
               //    if(MeasurementMode < 3)

               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
				qtmu->WaitWithSlotWrite(1000 * 20, slot);
               // and now start the self-test waveform
               StartBusSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               wait_time =
                   int ((BUS_FREQ_FAST_SELF_TEST_PERIOD * 1.0E6 *
                         FrequencyParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaitWithSlotWrite(wait_time, slot);
               } else {
					qtmu->WaitWithSlotWrite(1000 * wait_time / 1000, slot);
               }

               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               frequency = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  event_count = 0;
                  measured_value = 0;
                  qtmu->ReadMeasurements(slot, channel,
                                         &num_measurements,
                                         &event_count, &measured_value);
                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (EVt_CONNECTED_TO_TESTER) {
                        if (num_measurements == 1) {
                           frequency = *measured_value;
                        }
                     }
                     else {
                        frequency = BUS_FREQ_FAST_SELF_TEST_FREQ;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                     }
                  } 
                  if (event_count) {
                     delete[]event_count;
                  }
               }  // if done
 
               int testID = 0 +  (MeasurementMode * 10000);
               // Datalog channel / 2, because the start and stop signal
               // inputs both belong to a single QTMU channel.  There are 8
               // signal inputs, but only 4 QTMU channels.
               pass = tester->DLog(testID, msg, frequency,
                                   0.95 * BUS_FREQ_FAST_SELF_TEST_FREQ,
                                   1.05 * BUS_FREQ_FAST_SELF_TEST_FREQ,
                                   U_Hz, "", static_cast<int>(slot), channel);

               all_pass &= pass;

//THIS SECTION IS FOR TROUBLE SHOOTING
            BEGIN_DEBUG_LOOP(pass) // macro invocation
            {
               // actual measurement code to be repeated
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
				qtmu->WaitWithSlotWrite(1000 * 20, slot);
               //  Make a period measurement to verify connectivity
               StartBusSelfTestWaveform(slot,
                                     QTMU_CHECKER_MUXED_MODE_PERIOD);
            }
            END_DEBUG_LOOP; // macro to close the while and if stmts

            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }
      }

#if 0
      // log result
      if (RESET_PUSHED) {
         snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
               slot, BUS_FREQUENCY_TEST_NAME);
         tester->DLogTestMessage(0, msg);
      }
      else {
         if (!all_pass) {
            snprintf(msg, sizeof(msg),
                    "Slot %d - %s TMU Bus Using Self Trigger (TED->Stop ACAM)    FAILED",
                    slot, BUS_FREQUENCY_TEST_NAME);
            tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
         } else {
            snprintf(msg, sizeof(msg),
                    "Slot %d - %s TMU Bus Using Self Trigger (TED->Stop ACAM)    PASSED",
                    slot, BUS_FREQUENCY_TEST_NAME);
            tester->DLogTestMessage(0, msg);
         }
      }  // else (!RESET_PUSHED)
#endif

   }  // if tmubustest
   else {
   }

   return all_pass ? CCV_PASSED : CCV_FAILED;

}

const double BUS_PERIOD_FAST_SELF_TEST_PERIOD = 60.0E-9;

CCV_STATE QtmuBusPeriodTest(unsigned int slot)
{
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned int wait_time;
   double period;
   double *measured_value;
   unsigned int *event_count = NULL;
   const char *meas_msg[] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   const unsigned int PERIOD_MEASUREMENT_MODES = sizeof(meas_msg) / sizeof(meas_msg[0]);
   QtmuPeriodParameters
       PeriodParameters[PERIOD_MEASUREMENT_MODES];
   char test_description[128];
   bool done;
   bool all_pass = true;
   bool tmubustest = true;
   if (!g_sysPhx)
   {
	   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
	   if (tmubustest) {
	      // 2009-04-30:  Hoai says do not run this test on a qtmu (974-1045):
	      // there's a board layout problem that may cause a failure.  I have seen
	      // it pass on at least one qtmu board, though (SN 11374588).
	      tmubustest = (!strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING)) ;
	   }
   }
   else
   {
		  const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		  const Core::InstrumentId &instrId(instr->getId());
	      tmubustest = (!strcmp(instrId.partNum().c_str(), QTMPX_PART_NUMBER_STRING)) ;
   }
   if (! EVt_CONNECTED_TO_TESTER) {
      tmubustest = true;
   }

   if (tmubustest) {
      tester->DLogTestTitle(BUS_PERIOD_TEST_NAME);

      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      PeriodParameters[0].StartEdge = RisingEdge;
      PeriodParameters[0].StartThreshold = Voh;
      PeriodParameters[0].MuxMode = false;
      PeriodParameters[0].EventsPerSample =
          BUS_PERIOD_TEST_EVENTS_PER_SAMPLE;
      PeriodParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      PeriodParameters[1].StartEdge = RisingEdge;
      PeriodParameters[1].StartThreshold = Vol;
      PeriodParameters[1].MuxMode = false;
      PeriodParameters[1].EventsPerSample =
          BUS_PERIOD_TEST_EVENTS_PER_SAMPLE;
      PeriodParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      PeriodParameters[2].StartEdge = FallingEdge;
      PeriodParameters[2].StartThreshold = Voh;
      PeriodParameters[2].MuxMode = false;
      PeriodParameters[2].EventsPerSample =
          BUS_PERIOD_TEST_EVENTS_PER_SAMPLE;
      PeriodParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      PeriodParameters[3].StartEdge = FallingEdge;
      PeriodParameters[3].StartThreshold = Vol;
      PeriodParameters[3].MuxMode = false;
      PeriodParameters[3].EventsPerSample =
          BUS_PERIOD_TEST_EVENTS_PER_SAMPLE;
      PeriodParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmNotSelected;
      // ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      ForceAll = 1;
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         if (RESET_PUSHED) {
            break;
         }

         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Set signal levels -- same levels used throughout the bus freq,
            // per, duty cycle, and rise time tests.
            qtmu->SetVol    (slot, channel, FACTORY_TEST_VOL);
            qtmu->SetVolHyst(slot, channel, FACTORY_TEST_VOL_HYST);
            qtmu->SetVoh    (slot, channel, FACTORY_TEST_VOH);
            qtmu->SetVohHyst(slot, channel, FACTORY_TEST_VOH_HYST);
            qtmu->SetArmMode(slot, channel, &ArmParameters);

            for (MeasurementMode = 0;
                 MeasurementMode < PERIOD_MEASUREMENT_MODES;
                 MeasurementMode++) {
               if (RESET_PUSHED) {
                  break;
               }

               bool pass = true;
               // Set the measurement mode
               qtmu->SetPeriodMode(slot, channel,
                                   &PeriodParameters[MeasurementMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
				qtmu->WaitWithSlotWrite(1000 * 20, slot);
               // and now start the self-test waveform
               StartBusSelfTestWaveform(slot,
                                        BUS_PERIOD_FAST_SELF_TEST_PERIOD );
               // Wait a while to make sure the measurement has completed
               wait_time =
                   int ((BUS_FREQ_FAST_SELF_TEST_PERIOD * 1.0E6 *
                         PeriodParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaitWithSlotWrite(wait_time, slot);
               } else {
					qtmu->WaitWithSlotWrite(1000 * wait_time / 1000, slot);
               }

               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               period = 0.0;

               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (EVt_CONNECTED_TO_TESTER) {
                        if (num_measurements == 1) {
                           period = *measured_value;
                        }
                     }
                     else {
                        period = BUS_PERIOD_FAST_SELF_TEST_PERIOD ;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                     }
                  }
                  if (event_count) {
                     delete[]event_count;
                  }
               }
               snprintf(test_description, sizeof(test_description), "%s %s",
                       qtmu_channel_names[channel], meas_msg[MeasurementMode]);
               {

               int testID = 0 +  (MeasurementMode * 10000);
               pass = tester->DLog(testID, test_description, period,
                                   0.95 * BUS_PERIOD_FAST_SELF_TEST_PERIOD,
                                   1.05 * BUS_PERIOD_FAST_SELF_TEST_PERIOD,
                                   U_s, "", static_cast<int>(slot), channel);
               }


               all_pass &= pass;

            BEGIN_DEBUG_LOOP(pass) // macro invocation
            {
               qtmu->SetPeriodMode(slot, channel,
                                   &PeriodParameters
                                   [MeasurementMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
				qtmu->WaitWithSlotWrite(20 * 1000, slot);
               StartBusSelfTestWaveform(slot,
                                        BUS_PERIOD_FAST_SELF_TEST_PERIOD );
            }
            END_DEBUG_LOOP; // macro to close the while and if stmts

            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(1000 * QTMU_RELAY_DELAY, slot);
         }
      }

#if 0
      // log result
      const char *msg2 = " TMU Bus Using Self Trigger (TED->Stop ACAM)";
      if (RESET_PUSHED) {
         snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
               slot, BUS_PERIOD_TEST_NAME);
         tester->DLogTestMessage(0, msg);
      }
      else {
         if (all_pass) {
            snprintf(msg, sizeof(msg), "Slot %d - %s %s PASSED", slot,
               BUS_PERIOD_TEST_NAME, msg2);
            tester->DLogTestMessage(0, msg);
         } else {
            snprintf(msg, sizeof(msg), "Slot %d - %s %s FAILED", slot,
               BUS_PERIOD_TEST_NAME, msg2);
            tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
         }
      }  // else (!RESET_PUSHED)
#endif


   }   // if (tmubustest)

   return all_pass ? CCV_PASSED : CCV_FAILED;
}

const unsigned int BUS_DUTY_CYCLE_EVENTS_PER_SAMPLE = 900;
const double       BUS_DUTY_CYCLE_SELF_TEST_PERIOD  = 180.0E-9;

CCV_STATE QtmuBusDutyCycleTest(unsigned int slot)
{
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned int wait_time;
   double duty_cycle;
   double duty_cycle_min;
   double duty_cycle_max;
   double *measured_value;
   unsigned int *event_count = NULL;
   char msg[512];
   const char *meas_msg[] =
       { "Rising  VOH", "Rising  VOL", "Falling VOH", "Falling VOL" };
   const unsigned int DUTY_CYC_MEASUREMENT_MODES = sizeof(meas_msg) / sizeof(meas_msg[0]);
   QtmuDutyCycleParameters
       DutyCycleParameters[DUTY_CYC_MEASUREMENT_MODES];
   char test_description[128];
   bool done;
   bool all_pass = true;
   bool tmubustest = true;
   if (!g_sysPhx)
   {
	   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
	   if (tmubustest) {
	      // 2009-04-30:  Hoai says do not run this test on a qtmu (974-1045):
	      // there's a board layout problem that may cause a failure.  I have seen
	      // it pass on at least one qtmu board, though (SN 11374588).
	      tmubustest = (!strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING)) ;
	   }
   }
   else
   {
		  const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		  const Core::InstrumentId &instrId(instr->getId());
	      tmubustest = (!strcmp(instrId.partNum().c_str(), QTMPX_PART_NUMBER_STRING)) ;
   }
   if (! EVt_CONNECTED_TO_TESTER) {
      tmubustest = true;
   }

   if (tmubustest) {
      tester->DLogTestTitle(BUS_DUTY_CYCLE_TEST_NAME);

      // Rising edge, VOH, large number of periods per sample
      DutyCycleParameters[0].StartEdge = RisingEdge;
      DutyCycleParameters[0].StartThreshold = Voh;
      DutyCycleParameters[0].MuxMode = false;
      DutyCycleParameters[0].EventsPerSample =
          BUS_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      DutyCycleParameters[1].StartEdge = RisingEdge;
      DutyCycleParameters[1].StartThreshold = Vol;
      DutyCycleParameters[1].MuxMode = false;
      DutyCycleParameters[1].EventsPerSample =
          BUS_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      DutyCycleParameters[2].StartEdge = FallingEdge;
      DutyCycleParameters[2].StartThreshold = Voh;
      DutyCycleParameters[2].MuxMode = false;
      DutyCycleParameters[2].EventsPerSample =
          BUS_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      DutyCycleParameters[3].StartEdge = FallingEdge;
      DutyCycleParameters[3].StartThreshold = Vol;
      DutyCycleParameters[3].MuxMode = false;
      DutyCycleParameters[3].EventsPerSample =
          BUS_DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmNotSelected;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;

      ForceAll = 1;

      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {
            snprintf(msg, sizeof(msg), "%s ", qtmu_channel_names[channel]);

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Set signal levels -- same levels used throughout the bus freq,
            // per, duty cycle, and rise time tests.
            qtmu->SetVol    (slot, channel, FACTORY_TEST_VOL);
            qtmu->SetVolHyst(slot, channel, FACTORY_TEST_VOL_HYST);
            qtmu->SetVoh    (slot, channel, FACTORY_TEST_VOH);
            qtmu->SetVohHyst(slot, channel, FACTORY_TEST_VOH_HYST);
            qtmu->SetArmMode(slot, channel, &ArmParameters);

            for (MeasurementMode = 0;
                 MeasurementMode <
                 DUTY_CYC_MEASUREMENT_MODES;
                 MeasurementMode++) {
               bool pass = true;
               // Set the measurement mode
               qtmu->SetDutyCycleMode(slot, channel,
                                      &DutyCycleParameters[MeasurementMode]);

               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
				qtmu->WaitWithSlotWrite(1000 * 20, slot);
               // and now start the self-test waveform
               // Changed to use an assymetric waveform for better test
               // coverage.       BJW, SPR 125406
               StartBusSelfTestWaveform(slot,
                         BUS_DUTY_CYCLE_SELF_TEST_PERIOD,
                         (BUS_DUTY_CYCLE_SELF_TEST_PERIOD / 3.0));

               // Wait a while to make sure the measurement has completed
               wait_time =
                   int ((BUS_DUTY_CYCLE_SELF_TEST_PERIOD * 1.0E6 *
                         DutyCycleParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaitWithSlotWrite(wait_time, slot);
               } else {
					qtmu->WaitWithSlotWrite(1000 * wait_time / 1000, slot);
               }
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               duty_cycle = 0.0;

               double target = 0.0;
               if (DutyCycleParameters[MeasurementMode].StartEdge ==
                   RisingEdge) {
                  target = 100 * (1.0 / 3.0);
               } else {
                  target = 100 * (2.0 / 3.0);
               }
               duty_cycle_min = target - 7.0;
               duty_cycle_max = target + 7.0;

               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (EVt_CONNECTED_TO_TESTER) {
                        if (num_measurements == 1) {
                           duty_cycle = *measured_value;
                        }
                     }
                     else {
                        duty_cycle = target;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                     }
                  }
                  if (event_count) {
                     delete[]event_count;
                  }

               }

               snprintf(test_description, sizeof(test_description),
                     "Duty %s %s", meas_msg[MeasurementMode], msg);
               {

               int testID = 0 +  (MeasurementMode * 10000);
               pass = tester->DLog(testID, test_description, duty_cycle,
                                   duty_cycle_min,
                                   duty_cycle_max,
                                   U_PERCENT, "", static_cast<int>(slot), channel);
               }

               all_pass &= pass;
            BEGIN_DEBUG_LOOP(pass) // macro invocation
            {
               qtmu->SetDutyCycleMode(slot, channel,
                                &DutyCycleParameters[MeasurementMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
				qtmu->WaitWithSlotWrite(1000 * 20, slot);
               //  Make a period measurement to verify connectivity
               StartBusSelfTestWaveform(slot,
                         BUS_DUTY_CYCLE_SELF_TEST_PERIOD,
                         (BUS_DUTY_CYCLE_SELF_TEST_PERIOD / 3.0));
            }
            END_DEBUG_LOOP; // macro to close the while and if stmts

            }
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }
      }

      // log result
#if 0
      const char *msg2 = " TMU Bus Using Self Trigger (TED->Stop ACAM)";
      if (RESET_PUSHED) {
         snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
               slot, BUS_DUTY_CYCLE_TEST_NAME);
         tester->DLogTestMessage(0, msg);
      }
      else {
         if (all_pass) {
            snprintf(msg, sizeof(msg), "Slot %d - %s %s PASSED", slot,
               BUS_DUTY_CYCLE_TEST_NAME, msg2);
            tester->DLogTestMessage(0, msg);
         } else {
            snprintf(msg, sizeof(msg), "Slot %d - %s %s FAILED", slot,
               BUS_DUTY_CYCLE_TEST_NAME, msg2);
            tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
         }
      }  // else (!RESET_PUSHED)
#endif

   }   // if (tmubustest)

   return all_pass ? CCV_PASSED : CCV_FAILED;
}

const unsigned int NUM_RISE_TIME_SAMPLES = 1;
const double MIN_RISE_TIME_DIRECT_BUS = 1.0E-9;
const double TGT_RISE_TIME_DIRECT_BUS = 5.0E-9;
const double MAX_RISE_TIME_DIRECT_BUS = 8.0E-9;

CCV_STATE QtmuBusRiseTimeTest(unsigned int slot)
{
   QtmuRiseParameters RiseParameters;
   StiFlashHeader eeprom;
   QtmuArmParameters ArmParameters[QTMU_CHECKER_RISE_TIME_ARMING_MODES];
//char *arm_msg[QTMU_CHECKER_RISE_TIME_ARMING_MODES] = { "CPU Arm", "VOH Arm", "VOL Arm" };
   // QtmuArmParameters ArmParameters;
   int channel;
   unsigned int num_measurements;
   unsigned int ArmingMode;
   unsigned int i;
   double *measured_value;
   unsigned int *event_count = NULL;
   //double *rise_time;
   char msg[512];
   bool done;
   bool all_pass = true;
   bool tmubustest = true;
   if (!g_sysPhx)
   {
	   tmubustest = (qtmu->ReadEEPromHeader(slot, eeprom) == STISTATUS_OK);
	   if (tmubustest) {
	      // 2009-04-30:  Hoai says do not run this test on a qtmu (974-1045):
	      // there's a board layout problem that may cause a failure.  I have seen
	      // it pass on at least one qtmu board, though (SN 11374588).
	      tmubustest = (!strcmp(eeprom.GetPartNumber(), QTMP_PART_NUMBER_STRING)) ;
	   }
   }
   else
   {
		  const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		  const Core::InstrumentId &instrId(instr->getId());
	      tmubustest = (!strcmp(instrId.partNum().c_str(), QTMPX_PART_NUMBER_STRING)) ;
   }
   if (! EVt_CONNECTED_TO_TESTER) {
      tmubustest = true;
   }

   if (tmubustest) {
      // initial dlog
      tester->DLogTestTitle(BUS_RISE_TIME_TEST_NAME);
      // Set measurement parameters
      RiseParameters.Samples = NUM_RISE_TIME_SAMPLES;
      // rise_time = new double[NUM_RISE_TIME_SAMPLES];
      double rise_time[NUM_RISE_TIME_SAMPLES];
      // CPU trigger
      // ArmNotSelected doesn't work!  Using CPU arming.        BJW, SPR 125406 
      ArmParameters[0].ArmingMode = ArmImmediate;
      ArmParameters[0].TimeDelay = 0.0;
      ArmParameters[0].EventDelay = 0;

      ForceAll = 1;

      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Set signal levels -- same levels used throughout the bus freq,
            // per, duty cycle, and rise time tests.
            qtmu->SetVol    (slot, channel, FACTORY_TEST_VOL);
            qtmu->SetVolHyst(slot, channel, FACTORY_TEST_VOL_HYST);
            qtmu->SetVoh    (slot, channel, FACTORY_TEST_VOH);
            qtmu->SetVohHyst(slot, channel, FACTORY_TEST_VOH_HYST);
            // Set the measurement mode
            qtmu->SetRiseMode(slot, channel, &RiseParameters);
            // Test every arming mode we want
            for (ArmingMode = 0; ArmingMode < 1; ArmingMode++) {
               if (RESET_PUSHED) {
                  break;
               }

               bool pass = true;
               for (i = 0; i < NUM_RISE_TIME_SAMPLES; i++) {
                  rise_time[i] = 0.0;
               }
               qtmu->SetArmMode(slot, channel, &ArmParameters[ArmingMode]);
               // Start the measurement
               qtmu->Start(slot, channel);
               BusSelfTestWaveformSelect(slot, channel);
               //BusSelfTestWaveformSwitchSelect( slot, channel);
               qtmu->SetStopECLDelay(slot, channel, 4);
				qtmu->WaitWithSlotWrite(1000 * 20, slot);
               // and now start the self-test waveform
               StartBusSelfTestWaveform(slot,
                                        QTMU_CHECKER_MUXED_MODE_PERIOD);
               // Wait a while to make sure the measurement has completed
               qtmu->WaitWithSlotWrite(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              25, slot);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               pass = (done ? true : false);

               num_measurements = 0;
               event_count = 0;
               measured_value = 0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);


                  if (num_measurements == NUM_RISE_TIME_SAMPLES) {
                        for (unsigned int i = 0; i < num_measurements; i++) {
                           if (EVt_CONNECTED_TO_TESTER) {
                              rise_time[i] = measured_value[i];
                           }  // if connected_to_tester
                           else {
                              rise_time[i] = MIN_RISE_TIME_DIRECT_BUS;
                           }
                        }   // for i
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count) {
                     delete[]event_count;
                  }
               }   // if done
               else {
                  for (unsigned int i = 0; i < num_measurements; i++) {
                     rise_time[i] = TR_NO_FLOAT;
                  }   // for i
               }   // ! done

               for (i = 0; i < NUM_RISE_TIME_SAMPLES; i++) {
                  // Test the results if we got the expeceted number of measurements
                  snprintf(msg, sizeof(msg), "%s TRise (CPU Arm)",
                        qtmu_channel_names[channel]);
                  {

                  int testID = 0 +  (ArmingMode * 10000);
                  pass &= tester->DLog(testID, msg, rise_time[i],
                                       MIN_RISE_TIME_DIRECT_BUS,
                                       MAX_RISE_TIME_DIRECT_BUS,
                                       U_s, "", static_cast<int>(slot), channel);
                  }

                  all_pass &= pass;

               BEGIN_DEBUG_LOOP(pass) // macro invocation
               {
                  qtmu->SetArmMode(slot, channel,
                                   &ArmParameters[ArmingMode]);
                  qtmu->Start(slot, channel);
                  BusSelfTestWaveformSelect(slot, channel);
					qtmu->WaitWithSlotWrite(1000 * 20, slot);
                  StartBusSelfTestWaveform(slot,
                                     QTMU_CHECKER_MUXED_MODE_PERIOD);
               }
               END_DEBUG_LOOP; // macro to close the while and if stmts

               }

            }
            qtmu->SetStopECLDelay(slot, channel, 0);
            // Disconnect the path from the calbus
            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
         }
      }

      //delete[]rise_time;

      // log result
#if 0
      const char *msg2 = " TMU BUS (TED->Stop & Start ACAMs)";
      if (RESET_PUSHED) {
         snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
               slot, BUS_RISE_TIME_TEST_NAME);
         tester->DLogTestMessage(0, msg);;
      }
      else {
         if (all_pass) {
            snprintf(msg, sizeof(msg), "Slot %d - %s %s PASSED", slot,
               BUS_RISE_TIME_TEST_NAME, msg2);
            tester->DLogTestMessage(0, msg);
         } else {
            snprintf(msg, sizeof(msg), "Slot %d - %s %s FAILED", slot,
               BUS_RISE_TIME_TEST_NAME, msg2);
            tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
         }
      }  // else (!RESET_PUSHED)
#endif


   }   // if (tmubustest)

   return all_pass ? CCV_PASSED : CCV_FAILED;
}



CCV_STATE QtmuFrequencyCoarseTriggerDelayInFPGATest(unsigned int slot)
{
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   bool board_detectA = true;
   bool board_detectB = true;
   bool board_detect_first = true;
   bool board_detect_second = true;
   bool board_detect = true;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned int wait_time;
   double frequency;
   double *measured_value;
   unsigned int *event_count = NULL;
   const char *meas_msg[] =
       { "Rise VOH", "Rise VOL", "Fall VOH", "Fall VOL" };
   const unsigned int FREQUENCY_MEASUREMENT_MODES = sizeof(meas_msg) / sizeof(meas_msg[0]);
   QtmuFrequencyParameters
       FrequencyParameters[FREQUENCY_MEASUREMENT_MODES];
   char test_description[128];
   bool done;
   bool all_pass = true;
   const char *TEST_TITLE = "qtmu_ck: Freq Test Using Coarse Trigger Delay";
   const unsigned int FREQUENCY_EVENTS_PER_SAMPLE = 100000;
   const double COARSE_TRIGGER_SELF_TEST_PERIOD = 90.0E-9;
   board_detectA =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUA_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectA =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_first &= board_detectA;
   board_detectA = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_first &= board_detectA;
   if (board_detect_first) {
     tester->DLogTestMessage(0, "TMU A part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detectB =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUB_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectB =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_second &= board_detectB;
   board_detectB = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_second &= board_detectB;
   if (board_detect_second) {
     tester->DLogTestMessage(0, "TMU B part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detect = board_detect_first || board_detect_second;
   if (board_detect) {
     tester->DLogTestMessage(0,
          "TMUA OR TMUB Board Version < 01: Skipping FrequencyCoarseTriggerDelay Test ");
   }


   if (!board_detect) {
      tester->DLogTestTitle(TEST_TITLE);

      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      FrequencyParameters[0].StartEdge = RisingEdge;
      FrequencyParameters[0].StartThreshold = Voh;
      FrequencyParameters[0].MuxMode = false;
      FrequencyParameters[0].EventsPerSample = FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      FrequencyParameters[1].StartEdge = RisingEdge;
      FrequencyParameters[1].StartThreshold = Vol;
      FrequencyParameters[1].MuxMode = false;
      FrequencyParameters[1].EventsPerSample = FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      FrequencyParameters[2].StartEdge = FallingEdge;
      FrequencyParameters[2].StartThreshold = Voh;
      FrequencyParameters[2].MuxMode = false;
      FrequencyParameters[2].EventsPerSample = FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      FrequencyParameters[3].StartEdge = FallingEdge;
      FrequencyParameters[3].StartThreshold = Vol;
      FrequencyParameters[3].MuxMode = false;
      FrequencyParameters[3].EventsPerSample = FREQUENCY_EVENTS_PER_SAMPLE;
      FrequencyParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmImmediate;
      ArmParameters.TimeDelay = 0.0005; //.5mS
      ArmParameters.EventDelay = 10;    //Skip 10 event

      ForceAll = 1;
      tester->DLogTestMessage(0, "Direct Path, CPU Arm");

      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (DirectPathConnectivity[channel] || ForceAll) {

            if (RESET_PUSHED) {
               break;
            }

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Set signal levels -- same levels are used throughout most of
            // the QTMU factory mode tests.
            qtmu->SetVol    (slot, channel, FACTORY_TEST_VOL);
            qtmu->SetVolHyst(slot, channel, FACTORY_TEST_VOL_HYST);
            qtmu->SetVoh    (slot, channel, FACTORY_TEST_VOH);
            qtmu->SetVohHyst(slot, channel, FACTORY_TEST_VOH_HYST);

            qtmu->SetArmMode(slot, channel, &ArmParameters);

            for (MeasurementMode = 0;
                 MeasurementMode <
                 FREQUENCY_MEASUREMENT_MODES;
                 MeasurementMode++) {

               if (RESET_PUSHED) {
                  break;
               }
               bool pass = true;
               // Set the measurement mode
               qtmu->SetFrequencyMode(slot, channel,
                                      &FrequencyParameters
                                      [MeasurementMode]);

               // Start the measurement
               qtmu->Start(slot, channel);
               // and now start the self-test waveform
               // Changed period to accommodate correct minimum pulse width
               // (30 nsec) from self-test generator.   BJW, SPR 125406
               StartSelfTestWaveform(slot,
                                     COARSE_TRIGGER_SELF_TEST_PERIOD,
                                     COARSE_TRIGGER_SELF_TEST_PERIOD /
                                     3.0);
               // Wait a while to make sure the measurement has completed
               wait_time =
                   int ((COARSE_TRIGGER_SELF_TEST_PERIOD * 1.0E6 *
                         FrequencyParameters[MeasurementMode].
                         EventsPerSample) * 25);
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaitWithSlotWrite(wait_time, slot);
               } else {
					qtmu->WaitWithSlotWrite(1000 * wait_time / 1000, slot);
               }

               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);

               frequency = 0.0;

               if (done) {

                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (EVt_CONNECTED_TO_TESTER) {
                        if (num_measurements == 1) {
                           frequency = *measured_value;
                        }
                     }
                     else {
                        frequency = 1.0 / COARSE_TRIGGER_SELF_TEST_PERIOD;
                     }
                     if (measured_value) {
                        delete[]measured_value;
                        measured_value = NULL;
                     }
                  }
                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }

               }   // if done
               snprintf(test_description, sizeof(test_description),
                     "Freq %s %s",
                     meas_msg[MeasurementMode], qtmu_channel_names[channel] );
               {
                  int testID = 0 +  (MeasurementMode * 10000);
                  pass = tester->DLog(testID, test_description, frequency,
                                      0.95 * (1.0 / COARSE_TRIGGER_SELF_TEST_PERIOD),
                                      1.05 * (1.0 / COARSE_TRIGGER_SELF_TEST_PERIOD),
                                      U_Hz, "", static_cast<int>(slot), channel);
               }

               all_pass &= pass;
            BEGIN_DEBUG_LOOP(pass) // macro invocation
            {
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);
               //  Make a period measurement to verify connectivity
               StartSelfTestWaveform(slot,
                               COARSE_TRIGGER_SELF_TEST_PERIOD,
                               COARSE_TRIGGER_SELF_TEST_PERIOD / 3.0);
				qtmu->WaitWithSlotWrite(1000 * 10, slot);
            }
            END_DEBUG_LOOP; // macro to close the while and if stmts

            }   // for MeasurementMode
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }
      }   // for channel

#if 0
      // log result
      char msg[512];
      const char *subTitle = TEST_TITLE;
      if (RESET_PUSHED) {
         snprintf(msg, sizeof(msg), "Slot %d - %s      HALTED",
               slot, subTitle);
         tester->DLogTestMessage(0, msg);
      }
      else {
         if (all_pass) {
            snprintf(msg, sizeof(msg), "Slot %d - %s (TED->Stop ACAM) PASSED", slot, subTitle);
            tester->DLogTestMessage(0, msg);
         } else {
            snprintf(msg, sizeof(msg), "Slot %d - %s (TED->Stop ACAM) FAILED", slot, subTitle);
            tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
         }
      }  // else (!RESET_PUSHED)
#endif


   }
   return all_pass ? CCV_PASSED : CCV_FAILED;
}


////---------------------------------------------------------------------------------------------------------------------
//// QtmuDelayArmTest
//// 1 pulse = 303nS period  FPGA generates 1000 pulses = 303uS 
//// Event per Sample is 900
//// So 1000 pulses - 900 captures = 100 pulses to play with
//// DelayArm Test is set in two modes:  
//// TimeDelay = 29.0uS; and TimeDelay = 30.0uS
//// TimeDelay = 29.0uS should read back 50% dutycycle of a waveform
//// TimeDelay = 96 pulse x 303nS = 29uS
//// TimeDelay = 100 pulse x 303nS per pulse = 30uS
//// TimeDelay = 30.0us should read back 0 or time out because the ArmTrigger arrive after
//// 100 pulses has been issued.  Not enough pulse (should be 901 pulses) for data read back correctly
////
////---------------------------------------------------------------------------------------------------------------------
CCV_STATE QtmuDelayArmTest(unsigned int slot)
{
   QtmuArmParameters ArmParameters;
   StiFlashHeader eeprom;
   bool board_detectA = true;
   bool board_detectB = true;
   bool board_detect_first = true;
   bool board_detect_second = true;
   bool board_detect = true;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
   unsigned int wait_time;
   double duty_cycle;
   double duty_cycle_min;
   double duty_cycle_max;
   double *measured_value;
   unsigned int *event_count = NULL;
   char msg[512];
   const char *meas_msg[] =
       { "Rise VOH", "Rise VOL", "Fall VOH", "Fall VOL" };
   const unsigned int DUTY_CYCLE_MEASUREMENT_MODES = sizeof(meas_msg) / sizeof(meas_msg[0]);
   QtmuDutyCycleParameters
       DutyCycleParameters[DUTY_CYCLE_MEASUREMENT_MODES];
   char test_description[128];
   bool done;
   bool all_pass = true;
   // period = 300 nsec, pulse width = 150 nsec
   // period = 270 nsec, narrow pulse width = 90 nsec, wide pulse = 180
   // Change from 1000 to 2000 pulses to allow sufficient pulses after arming
   // delay.    BJW, SPR 125406
   //const unsigned int Period = 9, pulseWidth = 4, NumPulse = 2000;
   const unsigned int Period = 8, pulseWidth = 2, /*narrowPulse = 2, widePulse = 5,*/ NumPulse = 2000;
   const char *TEST_TITLE = "qtmu_ck: Delay Arm Test";
   const unsigned int DUTY_CYCLE_EVENTS_PER_SAMPLE  = 900;
   board_detectA =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUA_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectA =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_first &= board_detectA;
   board_detectA = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_first &= board_detectA;
   if (board_detect_first) {
     tester->DLogTestMessage(0, "TMU A part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detectB =
       (qtmu->ReadEEPromHeader(slot, eeprom, TMUB_TUBDEEPRM) ==
        STISTATUS_OK);
   board_detectB =
       (!strcmp(eeprom.GetPartNumber(), TMU_PART_NUMBER_STRING));
   board_detect_second &= board_detectB;
   board_detectB = (!strcmp(eeprom.GetBoardVersion(), "00"));
   board_detect_second &= board_detectB;
   if (board_detect_second) {
     tester->DLogTestMessage(0, "TMU B part number  %s - %s ",
                              eeprom.GetPartNumber(),
                              eeprom.GetBoardVersion());
   }

   board_detect = board_detect_first || board_detect_second;
   if (board_detect) {
     tester->DLogTestMessage(0,
          "TMUA OR TMUB Board Version <01: Skip FrequencyCoarseTriggerDelay Test ");
   }


   if ((QtmuGoodForBurst(slot) || (EVt_CONNECTED_TO_TESTER == false)) && !board_detect)
   {
      tester->DLogTestTitle(TEST_TITLE);

      // Set measurement parameters
      // Rising edge, VOH, large number of periods per sample
      DutyCycleParameters[0].StartEdge = RisingEdge;
      DutyCycleParameters[0].StartThreshold = Voh;
      DutyCycleParameters[0].MuxMode = false;
      DutyCycleParameters[0].EventsPerSample = DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[0].Samples = 1;
      // Rising edge, VOL, large number of periods per sample
      DutyCycleParameters[1].StartEdge = RisingEdge;
      DutyCycleParameters[1].StartThreshold = Vol;
      DutyCycleParameters[1].MuxMode = false;
      DutyCycleParameters[1].EventsPerSample = DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[1].Samples = 1;
      // Falling edge, VOH, large number of periods per sample
      DutyCycleParameters[2].StartEdge = FallingEdge;
      DutyCycleParameters[2].StartThreshold = Voh;
      DutyCycleParameters[2].MuxMode = false;
      DutyCycleParameters[2].EventsPerSample = DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[2].Samples = 1;
      // Falling edge, VOL, large number of periods per sample
      DutyCycleParameters[3].StartEdge = FallingEdge;
      DutyCycleParameters[3].StartThreshold = Vol;
      DutyCycleParameters[3].MuxMode = false;
      DutyCycleParameters[3].EventsPerSample = DUTY_CYCLE_EVENTS_PER_SAMPLE;
      DutyCycleParameters[3].Samples = 1;

      // Set the arming mode parameters that we want to test
      // CPU Trigger
      ArmParameters.ArmingMode = ArmSelf;
      ArmParameters.TimeDelay = 0.0;
      ArmParameters.EventDelay = 0;
      ArmParameters.ArmingParameters.ArmSelfParameters.ArmingEdge = RisingEdge;

      ForceAll = 1;
      tester->DLogTestMessage(0, "Direct path, Self Arm");

      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A;
           channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test

         if (RESET_PUSHED) {
            break;
         }

         if (DirectPathConnectivity[channel] || ForceAll) {

            // Connect path to calbus
            qtmu->ConnectDirectPath(slot, channel, FilterNotSpecified,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Set signal levels -- same levels are used throughout most of
            // the QTMU factory mode tests.
            qtmu->SetVol    (slot, channel, FACTORY_TEST_VOL);
            qtmu->SetVolHyst(slot, channel, FACTORY_TEST_VOL_HYST);
            qtmu->SetVoh    (slot, channel, FACTORY_TEST_VOH);
            qtmu->SetVohHyst(slot, channel, FACTORY_TEST_VOH_HYST);

            for (MeasurementMode = 0;
                 MeasurementMode < DUTY_CYCLE_MEASUREMENT_MODES;
                 MeasurementMode++)
            {
               if (RESET_PUSHED) {
                  break;
               }

               bool pass_mode = true;

               double target = 0.0;
               bool wideNarrow = false;
               if ((MeasurementMode / 2)) {
                  target = (2.0 / 3.0);
                  wideNarrow = false;
               }
               else {
                  target = (1.0 / 3.0);
                  wideNarrow = true;
               }
               if ((MeasurementMode % 2)) {
                  ArmParameters.TimeDelay = 35.0E-6;
               }
               else {
                  ArmParameters.TimeDelay = 29.0E-6;
               }

               snprintf(msg, sizeof(msg), "%s Arm delay = %g Arm on %s",
                    qtmu_channel_names[channel], ArmParameters.TimeDelay,
                    (DutyCycleParameters[MeasurementMode].StartEdge == RisingEdge) ?
                    "Fall" : "Rise" );

#if 0
               if (DutyCycleParameters[MeasurementMode].StartEdge == RisingEdge) {
                  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingEdge =
                     FallingEdge;
                  strcat(msg, "Arm on Fall ");
               }
               else {
                  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingEdge =
                     RisingEdge;
                  strcat(msg, "Arm on Rise ");
               }
#endif

               StopSelfTestWaveform(slot);
               qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
               // Set the measurement mode
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->SetDutyCycleMode(slot, channel,
                                      &DutyCycleParameters[MeasurementMode]);

               // Start the measurement
               qtmu->Start(slot, channel);
#if 1
               SkipEventWaveForm(slot, Period, pulseWidth, NumPulse);
#else
               StartBusSelfTestWaveform(slot,
                         (Period+1) * 30e-9,
                         (pulseWidth+1) * 30e-9);
#endif
               wait_time =
                   int ((QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6 *
                         DutyCycleParameters[MeasurementMode].
                         EventsPerSample) );
               wait_time += wait_time / 10;
               if (wait_time < (1 << 16) - 1) {
                  qtmu->WaitWithSlotWrite(wait_time, slot);
               } else {
					qtmu->WaitWithSlotWrite(1000 * wait_time / 1000, slot);
               }
               qtmu->MeasurementStatus(slot, channel, &done);
               duty_cycle = 0.0;

               {
                  snprintf(test_description, sizeof(test_description),
                          "Measurement status  %s ",
                          meas_msg[MeasurementMode]);
                  {
   
                     int testID = 0 + (MeasurementMode * 10000);
                     pass_mode = tester->DLog(testID, test_description, static_cast<float>(done),
                                              1.0, 1.0, U_NULL, "", slot, channel);
                  }

               }

               {
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (EVt_CONNECTED_TO_TESTER) {
                     if (num_measurements == 1) {
                        duty_cycle = *measured_value;
                     }
                  }
                  else {
                     duty_cycle = 100.0 * target;
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }
                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }

				  if ( 0 && board_detectA )
				  {
					  duty_cycle_min = target - 0.03;
					  duty_cycle_max = target + 0.03;
				  }
				  else
				  {
					  //	need to break limits into 4 areas due to
					  //	sloppy edges arising from parasistic board capacitance
					  //
					  switch ( MeasurementMode )
					  {
						  case 0:
							  duty_cycle_min = 0.31 - 0.04;
							  duty_cycle_max = 0.31 + 0.05;
							  break;
						  case 1:
							  duty_cycle_min = 0.35 - 0.05;
							  duty_cycle_max = 0.35 + 0.06;
							  break;
						  case 2:
							  duty_cycle_min = 0.68 - 0.05;
							  duty_cycle_max = 0.68 + 0.05;
							  break;
						  case 3:
							  duty_cycle_min = 0.64 - 0.04;
							  duty_cycle_max = 0.64 + 0.05;
							  break;
					  }
				  }

                  snprintf(test_description, sizeof(test_description), "%s %s",
                          meas_msg[MeasurementMode], msg );
                  {
                     int testID = 100000 +  (MeasurementMode * 10000) +
                        (wideNarrow * 200000);
                     pass_mode &= tester->DLog(testID, test_description, duty_cycle,
                                               100 * (duty_cycle_min),
                                               100 * (duty_cycle_max),
                                               U_PERCENT, "", static_cast<int>(slot), channel);
                  }
               }


               if (!pass_mode) {
                  all_pass = false;
               }


               BEGIN_DEBUG_LOOP(all_pass) // macro invocation
               {
                  qtmu->SetDutyCycleMode(slot, channel,
                                         &DutyCycleParameters
                                         [MeasurementMode]);
                  qtmu->Start(slot, channel);
                  SkipEventWaveForm(slot, Period, pulseWidth, NumPulse);
					qtmu->WaitWithSlotWrite(1000 * 2, slot);

                  {
                     if (wait_time < (1 << 16) - 1) {
                        qtmu->WaitWithSlotWrite(wait_time, slot);
                     } else {
						qtmu->WaitWithSlotWrite(1000 * wait_time / 1000, slot);
                     }
                     qtmu->MeasurementStatus(slot, channel, &done);

                  }
               }
               END_DEBUG_LOOP; // macro to close the while and if stmts

               StopSelfTestWaveform(slot);
            }   // for MeasurementMode

            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

         }   // if DirectPathConnectivity[channel]
      }  // for channel

#if 0
      // log result
      const char *testName =
          QTMU_CHECKER_DELAYARM_TEST_NAME " (TED->Stop ACAM)";
      if (!all_pass) {
         tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
      } else {
         tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
      }
#endif

   }   // if QtmuGoodForBurst()

   return all_pass ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE QtmuLevelShiftingTest(unsigned int slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   int channel;
   unsigned int num_measurements;
   double filtered_rise_time;
   unsigned int *event_count = NULL;
   double *measured_value;
   char msg[512];
   bool done;
   bool all_pass = CCV_PASSED;
   const char *TEST_TITLE = "qtmu_ck: Level Shifting Test";
   const unsigned int TEST_HYST_VOL =      0;
   const unsigned int TEST_HYST_VOH = 100000;
   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   ForceAll = 1;
   tester->DLogTestTitle(TEST_TITLE);
   tester->DLogTestMessage(0, "Slew rate, Indirect Path, CPU Arm");

   // Use "indirect" path signal inputs for all channels
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Set the measurement mode
      qtmu->SetRiseMode(slot, channel, &RiseParameters);
      qtmu->SetArmMode(slot, channel, &ArmParameters);

      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            snprintf(msg, sizeof(msg), "%s - %s VOL",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            bool pass = true;
            // Connect the channel's indirect path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the channel to the calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            //    StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
            double voltset = 0.1;
            double voltsetb = 0.1;
            double a = 0.5;
            const int arrr = 8;
            double filterarry[arrr];
            int i = 0;
            while (a < 1.25) {
               StopSelfTestWaveform(slot);
				qtmu->WaitWithSlotWrite(1000 * 10, slot);
               qtmu->SetVol(slot, channel, a);
               qtmu->SetVolHyst(slot, channel, voltsetb);
               qtmu->SetVoh(slot, channel, 1.25);
               qtmu->SetVohHyst(slot, channel, voltset);

               qtmu->Start(slot, channel);
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
               qtmu->WaitWithSlotWrite(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20, slot);
               qtmu->MeasurementStatus(slot, channel, &done);
               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (EVt_CONNECTED_TO_TESTER) {
                     if (num_measurements == 1) {
                        filtered_rise_time = *measured_value;
                     }
                  }
                  else {
                     // Simulated rise time = 5 microsec minus 100 nsec for
                     // each increment of VOL.  Target value is 800mV for VOL
                     // hyst.
                     filtered_rise_time = 5.00E-6 - (i*140E-9);
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }   // if done

               filterarry[i] = filtered_rise_time;
               i++;
               a += 0.1;
            }  // while a

            double minimum = filterarry[0];
            double maximum = filterarry[0];

            // Scan the filtered rise times, and find the min/max values.
            for (int c = 0; c < arrr; ++c) {
               if (filterarry[c] < minimum)
                  minimum = filterarry[c];
            }

            for (int d = 0; d < arrr; ++d) {
               if (filterarry[d] > maximum)
                  maximum = filterarry[d];
            }
            // The next 3 lines don't do anything.   -- BJW, SPR 125406
            // abs(float) changed to fabs because the old abs(float) function cannot be found, instead of that code was trying to call cmath's abs(int)
            //fabs(hysteresis);

            double slew1 = 0.0, check1 = 0.0;
            double pointfirst = 0.0;
            double pointlast = 0.0;
            pointfirst = filterarry[0];
            pointlast = filterarry[i-1];
            if ((pointlast - pointfirst) == 0.0) {
               // Avoid division by zero.  This could occur in simulation, for
               // example, or if hysteresis is broken, and all test points
               // measure exactly the same rise time.
               slew1 = TR_NO_FLOAT;
            }
            else {
               slew1 = (a - 0.5) / (pointlast - pointfirst);     //due to negative slope
            }
            // abs(float) changed to fabs because the old abs(float) function cannot be found, instead of that code was trying to call cmath's abs(int)
            check1 = fabs(slew1 * 1E-6);

            // If the hysteresis does not work, the gap from first run to last
            // run does not change much..  So if it does not change much the
            // check1 should be some where 50 or higher..
            char test_description[256];
            snprintf(test_description, sizeof(test_description),
                    "%s", msg );
            {
               int testID = TEST_HYST_VOL +  (filter * 10000);
               pass &= tester->DLog(testID,test_description, check1,
                                    0.09, 3.50, U_NULL, "", static_cast<int>(slot), channel);
            }

            double aa = 1.25;
            const int arrrr = 14;
            double filterarryy[arrrr];
            int ii = 0;
            // SPR 125406, reduced upper limit to 2.25V, because some
            // channels were reading zero on the final measurement.   BJW
            while (aa < 1.8) {
               StopSelfTestWaveform(slot);
				qtmu->WaitWithSlotWrite(1000 * 10, slot);
               qtmu->SetVol(slot, channel, 1.20);
               qtmu->SetVolHyst(slot, channel, voltsetb);
               qtmu->SetVoh(slot, channel, aa);
               qtmu->SetVohHyst(slot, channel, voltset);

               snprintf(msg, sizeof(msg), "%s - %s VOH",
                       qtmu_channel_names[channel],
                       qtmu_filter_names[filter]);
               qtmu->Start(slot, channel);
               StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);
               qtmu->WaitWithSlotWrite(int (QTMU_CHECKER_SELF_TEST_PERIOD * 1.0E6) *
                              20, slot);
               qtmu->MeasurementStatus(slot, channel, &done);
               filtered_rise_time = 0.0;
               if (done) {
                  // Read the measured value and the number of measurements obtained
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  if (EVt_CONNECTED_TO_TESTER) {
                     if (num_measurements == 1) {
                        filtered_rise_time = *measured_value;
                     }
                  }
                  else {
                     // Simulated rise time = 5 microsec minus 100 nsec for
                     // each increment of VOL.  Target value is 400mV for VOH
                     // hyst.
                     filtered_rise_time = 4.00E-6 + (ii*200E-9);
                  }
                  if (num_measurements) {
                     delete[]measured_value;
                  }
                  if (event_count)
                     delete[]event_count;
               }
               filterarryy[ii] = filtered_rise_time;
               ii++;
               aa += 0.1;
            }   // while aa

            double minimumm = filterarryy[0];
            double maximumm = filterarryy[0];

            // Scan the array elements, find the min and max values.
            for (int c = 0; c < arrrr; ++c) {
               if (filterarryy[c] < minimumm)
                  minimumm = filterarryy[c];
            }

            for (int d = 0; d < arrrr; ++d) {
               if (filterarryy[d] > maximumm)
                  maximumm = filterarryy[d];
            }
            // The next 3 lines do nothing.  -- BJW, SPR 125406
            // abs(float) changed to fabs because the old abs(float) function cannot be found, instead of that code was trying to call cmath's abs(int)
            //fabs(hysteresiss);

            double slew2 = 0.0, check2 = 0.0;
            double pointfirst1 = 0.0;
            double pointlast1 = 0.0;
            pointfirst1 = filterarryy[0];
            pointlast1 = filterarryy[ii-1];
            if ((pointlast1 - pointfirst1) == 0.0) {
               // Avoid division by zero.  This could occur in simulation, for
               // example, or if hysteresis is broken, and all test points
               // measure exactly the same rise time.
               slew2 = TR_NO_FLOAT;
            }
            else {
               slew2 = (aa - 1.25) / (pointlast1 - pointfirst1);   //due to positive slope
            }
            // abs(float) changed to fabs because the old abs(float) function cannot be found, instead of that code was trying to call cmath's abs(int)
            check2 = fabs(slew2 * 1E-6);

            snprintf(test_description, sizeof(test_description),
                    "%s", msg );
            {
               int testID = TEST_HYST_VOH +  (filter * 10000);
               pass &= tester->DLog(testID,test_description, check2,
                                    0.09, 3.50, U_NULL, "", static_cast<int>(slot), channel);
            }

            if (!pass) {
               all_pass = CCV_FAILED;
            }

            bool opvar_vol_option = false;
            if(tester->ParmExists("VOL_Hysteresis")){
                opvar_vol_option = tester->GetGParmBool("VOL_Hysteresis");
            }
            bool opvar_voh_option = false;
            if(tester->ParmExists("VOH_Hysteresis")){
                opvar_voh_option = tester->GetGParmBool("VOH_Hysteresis");
            }
            double opvar_volt_set = 0;
            if(tester->ParmExists("Hysteresis")){
                opvar_volt_set = tester->GetGParmFloat("Hysteresis");
            }

            BEGIN_FILTER_DEBUG_LOOP(pass, filter) // macro invocation
            {
               if (opvar_voh_option) {
                  qtmu->SetVol(slot, channel, 0.5);
                  qtmu->SetVolHyst(slot, channel, voltsetb);
                  qtmu->SetVoh(slot, channel, opvar_volt_set);
                  qtmu->SetVohHyst(slot, channel, voltsetb);
                  qtmu->Start(slot, channel);
					qtmu->WaitWithSlotWrite(1000 * 100, slot);
               }
               if (opvar_vol_option) {
                  qtmu->SetVol(slot, channel, opvar_volt_set);
                  qtmu->SetVolHyst(slot, channel, voltsetb);
                  qtmu->SetVoh(slot, channel, 1.5);
                  qtmu->SetVohHyst(slot, channel, voltsetb);
                  qtmu->Start(slot, channel);
					qtmu->WaitWithSlotWrite(1000 * 100, slot);
               }
            }
            END_FILTER_DEBUG_LOOP; // macro to close the while and if stmts

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }   // if connectivity
      }   // for filter
   }   // for channel

#if 0
   // log result
   const char *testName =
       QTMU_CHECKER_LEVEL_SHIFTING_TEST_NAME " (TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }
#endif

   return all_pass ? CCV_PASSED : CCV_FAILED;
}



// This function is different (in interface and behavior) than the version
// found in QTMU_PathFunction_Tests.cxx, so I did not try to harmonize them.
// I renamed this one, and left it as a separate function for use in the qtmu
// factory tests.     BJW, SPR 125406
static bool FactoryFindSignalInputForTrigger(unsigned int trigger,
      unsigned int *signal,
      eQtmuPath * path,
      eQtmuFilter * filter)
{
   eQtmuPath Path;
   eQtmuFilter Filter;
   // Find the first signal input associated with the desired trigger
   *signal = (trigger - QTMU_SIGNAL_INPUTS_PER_BOARD) * 2 - 1;

   // Search all signal inputs associated with this trigger
   for (; *signal <= (trigger - QTMU_SIGNAL_INPUTS_PER_BOARD) * 2; (*signal)++) {
      // Check if the direct input connection is ok
      if (DirectPathConnectivity[*signal]) {
         *path = DirectPath;
         *filter = FilterNotSpecified;
         return true;
      } else {
         // No direct connection availble...
         // Search for a filtered connection
         for (Path = IndirectPath; Path <= BufferedPath_100V; Path++) {
            for (Filter = Filter100KHz; Filter <= Filter10MHz; Filter++) {
               if (FilteredPathConnectivity[*signal][Path][Filter]) {
                  *path = Path;
                  *filter = Filter;
                  return true;
               }
            }   // for Filter
         }   // for Path
      }   // else
   }   // for signal

   // No luck. All connections associated with this trigger have no
   // connectivity.
   return false;
}

// Constants used by the following two comparator tests.
const double       COMPARATOR_TEST_IMPEDANCE_TEST_VOLTAGE  = (2.0);
const double       COMPARATOR_TEST_IMPEDANCE_CURRENT_CLAMP = (200.0E-3);
const unsigned int COMPARATOR_TEST_OVI_SET_VOLTAGE_DELAY   = 5;    // in msec
const unsigned int status_register_addr[] =
   { TMUA_TUCH0STAT,
     TMUA_TUCH1STAT,
     TMUB_TUCH0STAT,
     TMUB_TUCH1STAT };
const unsigned int NUM_STATUS_REG =
      sizeof(status_register_addr) / sizeof(status_register_addr[0]);


CCV_STATE QtmuComparatorTest(unsigned int slot)
{
   QtmuRiseParameters RiseParameters;
   QtmuArmParameters ArmParameters;
   eQtmuFilter filter;
   int channel;
   char msg[512];
   bool all_pass = true;
   unsigned short read_A, exp_statA;
   const char *TEST_TITLE = "qtmu_ck: Level Comparator Test";
   const unsigned int TEST_SHIFT_LOW  =      0;
   const unsigned int TEST_SHIFT_HIGH = 100000;

   ArmParameters.ArmingMode = ArmImmediate;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;
   ForceAll = 1;

   PhxXAdapterUtils::controlXAdapterCalRelays(slot, true);
   //qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   g_pmu->force(g_slot, g_pmuChan2,
 		       QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
                0.01e-6, 5e-6,
                DcvPmu::ForceCurrent);
   // Connect OVI channel to backplane
   g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

   tester->DLogTestTitle(TEST_TITLE);
   tester->DLogTestMessage(0, "Indirect Path, VOH & VOL");


   // Use "indirect" path signal inputs for all channels
   for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD;
        channel++) {
      // Set the measurement mode
      qtmu->SetRiseMode(slot, channel, &RiseParameters);
      qtmu->SetArmMode(slot, channel, &ArmParameters);

      for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
         // Only perform this test on channels that (so far) have connectivity
         if (FilteredPathConnectivity[channel][IndirectPath][filter]
             || ForceAll) {
            snprintf(msg, sizeof(msg), "%s - %s ",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            bool pass = true;
            // Connect the channel's indirect path 
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            // Connect the channel to the calbus
            qtmu->ConnectCalBusPath(slot, channel);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            //  StartSelfTestWaveform(slot, QTMU_CHECKER_SELF_TEST_PERIOD);

            // Force a positive test voltage (2V) over the selected indirect path
//            g_pmu->force(g_slot, g_pmuChan2,
//                         COMPARATOR_TEST_IMPEDANCE_TEST_VOLTAGE,16.0,
//                         COMPARATOR_TEST_IMPEDANCE_CURRENT_CLAMP,1.0,
//                         DcvPmu::ForceVoltage);
  		  g_pmu->force(g_slot, g_pmuChan2,
  				  4.25,16.0,
  				  0.04,0.1,
  				  DcvPmu::ForceCurrent);
  	      g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2,16.0);
            g_pmu->gate_on(g_slot, g_pmuChan2);
			qtmu->WaitWithSlotWrite(1000 * COMPARATOR_TEST_OVI_SET_VOLTAGE_DELAY, slot);

            unsigned int write_reg;
            switch (channel) {
            case QTMU_SIGNAL1_A:
            case QTMU_SIGNAL1_B:
               write_reg = status_register_addr[0];
               break;
            case QTMU_SIGNAL2_A:
            case QTMU_SIGNAL2_B:
               write_reg = status_register_addr[1];
               break;
            case QTMU_SIGNAL3_A:
            case QTMU_SIGNAL3_B:
               write_reg = status_register_addr[2];
               break;
            case QTMU_SIGNAL4_A:
            case QTMU_SIGNAL4_B:
               write_reg = status_register_addr[3];
               break;
            }


            double voltset = 0.1;
            double voltsetb = 0.1;
            int i = 0;
            double aa = 1.0;
            const int arrrr = 8;
            unsigned short filterarryy[arrrr];
            // This loop samples the register (approx) 8 times, but the code
            // that follows only looks at the first and last samples.
            //     BJW, SPR 125406.
            while (aa < 2.50) {
               qtmu->SetVol(slot, channel, aa);
               qtmu->SetVolHyst(slot, channel, voltset);
               qtmu->SetVoh(slot, channel, aa);
               qtmu->SetVohHyst(slot, channel, voltset);
               qtmu->Start(slot, channel);
				qtmu->WaitWithSlotWrite(1000 * 10, slot);

               qtmu->ReadRegister(slot, write_reg, &read_A);
               if (! EVt_CONNECTED_TO_TESTER) {
                   if (i < (arrrr / 2)) {
                      read_A = 0x060;
                   }
                   else {
                      read_A = 0x000;
                   }
               }
               exp_statA = (0x070 & read_A);
               // printf("0x%04x\n", exp_statA);
               filterarryy[i] = exp_statA;
               i++;
               aa += 0.2;
            }  // while aa

            snprintf(msg, sizeof(msg), "%s - %s ",
                    qtmu_channel_names[channel],
                    qtmu_filter_names[filter]);

            unsigned short pointfirst1, pointlast1;
            pointfirst1 = (unsigned short) filterarryy[0];
            pointlast1 = (unsigned short) filterarryy[i-1];

            char test_description[256];
            snprintf(test_description, sizeof(test_description),
                    "Comp Shift Hi %s", msg );
            {
               int testID = TEST_SHIFT_HIGH +  (filter * 10000);
               pass &= tester->DLog(testID, test_description, (pointfirst1 & 0x60),
                                    0x60, 0x60, U_HEX32, "", static_cast<int>(slot), channel);
            }
            snprintf(test_description, sizeof(test_description),
                    "Comp Shift Lo %s", msg );
            {
               int testID = TEST_SHIFT_LOW +  (filter * 10000);
               pass &= tester->DLog(testID, test_description, (pointlast1 & 0x60),
                                    0x0, 0x0, U_HEX32, "", static_cast<int>(slot), channel);
            }

            if (!pass) {
               all_pass = false;
            }

//*********************************************
//THIS SECTION IS FOR TROUBLE SHOOTING

            double opvar_volt_set = 0;
            if(tester->ParmExists("Hysteresis")){
                opvar_volt_set = tester->GetGParmFloat("Hysteresis");
            }
            BEGIN_FILTER_DEBUG_LOOP(pass, filter) // macro invocation
            {
               qtmu->SetVol(slot, channel, opvar_volt_set);
               qtmu->SetVolHyst(slot, channel, voltsetb);
               qtmu->SetVoh(slot, channel, opvar_volt_set);
               qtmu->SetVohHyst(slot, channel, voltsetb);
               qtmu->Start(slot, channel);
				qtmu->WaitWithSlotWrite(1000 * 100, slot);
            }
            END_FILTER_DEBUG_LOOP; // macro to close the while and if stmts
//*********************************************

            // Gate OVI off
            g_pmu->gate_off(g_slot, g_pmuChan2);
			qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

            StopSelfTestWaveform(slot);
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }   // if FilteredPathConnectivity
      }   // for filter
   }   // for channel
   g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->open_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

#if 0
   // log result
   const char *testName = QTMU_CHECKER_COMPARATOR_TEST_NAME;
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }
#endif

   return all_pass ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE QtmuTriggerComparatorTest(unsigned int slot)
{
   eQtmuPath path;
   eQtmuFilter filter;
   unsigned int channel;
   unsigned int trigger;
   char msg[512];
   bool all_pass = CCV_PASSED;
   unsigned short read_A, exp_statA;
   const char *TEST_TITLE = "qtmu_ck: Trigger Comparator Test";
   const unsigned int TEST_SHIFT_LOW  =      0;
   const unsigned int TEST_SHIFT_HIGH = 100000;

   QtmuRiseParameters RiseParameters;

   QtmuArmParameters ArmParameters;
   ArmParameters.ArmingMode = ArmTriggerPath;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   RiseParameters.Samples = 1;

   //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
   //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
   //StiVi *ovi = (StiVi *) GetIDriverPointer(TH_SLOT_OVI);

   PhxXAdapterUtils::controlXAdapterCalRelays(slot, true);
   //qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
   // LEAVE THIS HERE FOR NOW, BUT TAKEIT OUT LATER!!!!!!!!!!!!!
   qtmu->SetRegister(slot, QTMU_MISC_RLYS, (unsigned short int) 0x0020);
   qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

   // Connect the QTMU calbus to the backplane
   qtmu->ConnectCalbusToBackplane(slot);

   g_pmu->force(g_slot, g_pmuChan2,
 		       QTMU_CHECKER_INDIRECT_PROTECTION_CLAMP_VOLTAGE_CLAMP,16.0,
                0.01e-6, 5e-6,
                DcvPmu::ForceCurrent);
   // Connect OVI channel to backplane
   g_pmu->close_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->close_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

   // initial log
   tester->DLogTestTitle(TEST_TITLE);
   ForceAll = 1;

   for (trigger = QTMU_TRIGGER1; trigger <= QTMU_TRIGGER4; trigger++) {
      bool pass = true;
      if (FactoryFindSignalInputForTrigger(trigger, &channel, &path, &filter)) {

         // Connect the available signal input to the calbus
         switch (path) {
         case DirectPath:
         case IndirectPath:
            qtmu->ConnectDirectPath(slot, channel, filter,
                                    QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                    QTMU_MAX_DIRECT_PATH_VOLTAGE);
            break;
         case BufferedPath_25V:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
            break;
         case BufferedPath_100V:
         default:
            qtmu->ConnectBufferedPath(slot, channel, filter,
                                      QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                      QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
            break;
         }
         qtmu->ConnectCalBusPath(slot, channel);
         qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
         for (filter = Filter100KHz; filter <= Filter100KHz; filter++) {
            // Only perform this test on channels that (so far) have
            // connectivity
            if (FilteredPathConnectivity[trigger][IndirectPath][filter]
                || ForceAll) {
               snprintf(msg, sizeof(msg), "%s - %s",
                     qtmu_channel_names[trigger], qtmu_filter_names[filter]);

               qtmu->ConnectDirectPath(slot, trigger, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
               // Now connect to the calbus and verify we can make a
               // measurement
               qtmu->ConnectCalBusPath(slot, trigger);
               qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);

               ArmParameters.ArmingParameters.ArmTriggerParameters.
                   TriggerChannel = trigger;
               ArmParameters.ArmingParameters.ArmTriggerParameters.
                   ArmingEdge = RisingEdge;
               qtmu->SetRiseMode(slot, channel, &RiseParameters);
               qtmu->SetArmMode(slot, channel, &ArmParameters);
               // Force a positive test voltage (2V) over the selected
               // indirect path
//               g_pmu->force(g_slot, g_pmuChan2,
//                            COMPARATOR_TEST_IMPEDANCE_TEST_VOLTAGE,16.0,
//                            COMPARATOR_TEST_IMPEDANCE_CURRENT_CLAMP,1.0,
//                            DcvPmu::ForceVoltage);
       		  g_pmu->force(g_slot, g_pmuChan2,
       				  4.25,16.0,
       				  0.07,0.1,
       				  DcvPmu::ForceCurrent);
               g_pmu->set_measure_mode_voltage(g_slot,g_pmuChan2,16.0);
               // Gate OVI on
               g_pmu->gate_on(g_slot, g_pmuChan2);
				qtmu->WaitWithSlotWrite(1000 * COMPARATOR_TEST_OVI_SET_VOLTAGE_DELAY, slot);

               unsigned int write_reg;
               switch (trigger) {
               case QTMU_TRIGGER1:
                  write_reg = status_register_addr[0];
                  break;
               case QTMU_TRIGGER2:
                  write_reg = status_register_addr[1];
                  break;
               case QTMU_TRIGGER3:
                  write_reg = status_register_addr[2];
                  break;
               case QTMU_TRIGGER4:
                  write_reg = status_register_addr[3];
                  break;
               }
               double voltset = 0.10;
               double a = 1.0;
               const int arrr = 8;
               unsigned short filterarry[arrr];
               int i = 0;

               // This loop samples the register (approx) 8 times, but the code
               // that follows only looks at the first and last samples.
               //     BJW, SPR 125406.
               while (a < 2.5) {
                  qtmu->SetVtrig(slot, trigger, a);
                  qtmu->SetTrigHyst(slot, trigger, voltset);
                  qtmu->Start(slot, channel);
					qtmu->WaitWithSlotWrite(1000 * 50, slot);

                  qtmu->ReadRegister(slot, write_reg, &read_A);
                  if (! EVt_CONNECTED_TO_TESTER) {
                      if (i < (arrr / 2)) {
                         read_A = 0x010;
                      }
                      else {
                         read_A = 0x000;
                      }
                  }
                  exp_statA = (0x070 & read_A);
                  // printf("0x%04x\n", exp_statA);
                  filterarry[i] = exp_statA;
                  i++;

                  a += 0.2;
               }  // while a

               unsigned short pointfirst1, pointlast1;
               pointfirst1 = (unsigned short) filterarry[0];
               pointlast1 = (unsigned short) filterarry[i-1];

               char test_description[256];
               snprintf(test_description, sizeof(test_description),
                       "Trig Comp Shift Hi %s", msg );
               {
                  int testID = TEST_SHIFT_HIGH +  (filter * 10000);
                  pass &= tester->DLog(testID, test_description, (pointfirst1 & 0x10),
                                       0x10, 0x10, U_HEX32, "", static_cast<int>(slot), static_cast<int>(channel));
               }
               snprintf(test_description, sizeof(test_description),
                       "Trig Comp Shift Lo %s", msg );
               {
                  int testID = TEST_SHIFT_LOW +  (filter * 10000);
                  pass &= tester->DLog(testID, test_description, (pointlast1 & 0x10),
                                       0x00, 0x00, U_HEX32, "", static_cast<int>(slot), static_cast<int>(channel));
               }

               if (!pass) {
                  all_pass = CCV_FAILED;
               }

               double opvar_volt_set = 0;
               if(tester->ParmExists("Hysteresis")){
                   opvar_volt_set = tester->GetGParmFloat("Hysteresis");
               }
               BEGIN_FILTER_DEBUG_LOOP(pass, filter) // macro invocation
               {
                  qtmu->SetVtrig(slot, trigger, 0.05);
                  qtmu->SetTrigHyst(slot, trigger, opvar_volt_set);
                  qtmu->Start(slot, channel);
					qtmu->WaitWithSlotWrite(1000 * 100, slot);
               }
               END_FILTER_DEBUG_LOOP; // macro to close the while and if stmts

               // Gate OVI off
               g_pmu->gate_off(g_slot, g_pmuChan2);
				qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

               // Disconnect the QTMU channel from the calbus
               qtmu->DisconnectPath(slot, channel);
               qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);

               //      StopSelfTestWaveform(slot);
               qtmu->DisconnectPath(slot, trigger);
               qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);


            }  // if FilteredPathConnectivity
         }   // for filter
         qtmu->DisconnectPath(slot, channel);
         qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
      }   // if FactoryFindSignalInputForTrigger
      else {
         // There is no associated start/stop path that passed connectivity
         // We can't test the trigger path, so assume it has no connectivity either
         for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
            FilteredPathConnectivity[trigger][IndirectPath][filter] =
                false;
         }
         all_pass = CCV_FAILED;
      }
   }  // for trigger

// Disconnect OVI from backplane
   g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
   g_pmu->open_local_ground_sense(g_slot);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);


   // Disconnect the QTMU calbus from the backplane
   qtmu->DisconnectCalbusFromBackplane(slot);
   PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qtmu->WaitWithSlotWrite(1000 * QTMU_CHECKER_OVI_RELAY_DELAY, slot);

#if 0
   // log result
   const char *testName =
       QTMU_CHECKER_TRIGGER_COMPARATOR_TEST_NAME " (TED->Stop ACAM)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s PASSED", slot, testName);
   }
#endif

   return all_pass ? CCV_PASSED : CCV_FAILED;
}


//This Test is to check out capacitor for AC compensate test Basic test is to
//check out the lowpass filter responses due to RC circuit at C4 and C5 The
//comparator circuit will swithing the voltage from 23V to 29V At 29V will
//measure 0 pulse width

/*
 * The following simplified circuit diagram is useful in understanding the
 * following two AC compensation tests.

Input Wvfm
      o-------------
         |         |
         |         \
    C1  ___        /  R1
        ___        \
         |         /
         |         |
         |         |
         |---------|-----o  Vout
         |         |
         |         \
    C2  ___        /  R2
        ___        \
         |         /
         |         |
         |         |-----o  Vref
        ___
        \ /
         -

  Note that C2 is actually constructed with two caps in parallel, but for
  troubleshooting purposes, we treat it as one.  There are four possible cases
  to consider:
  case 1:  C1 and C2 are both present
  case 2:  TBD
  case 3:  TBD
  case 4:  TBD

  The compensation tests start by setting the trimpot value (a DAC in parallel
  with R2) to 0, which maximizes the overshoot of the rising edge of the 15V
  input waveform.  Two pulse width measurements are made, one with comparator
  thresholds at 16.0V, and one at 19.0V (for the 25V compensation ckt).  Since
  some overshoot will normally be present, the 16V measurement is expected to
  succeed, but the 19V measurement is not.  The expectations are compared
  against actual results as follows:

  case 1:  16V measurement succeeds, and 19V measurement fails. There is some
  overshoot, due to R2 == 0 ohms, so both caps are present.
  case 2:  
  case 3:  
  case 4: 
*/

CCV_STATE Qtmu25VACCompensationTest(unsigned int slot)
{
   QtmuArmParameters ArmParameters;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
//  unsigned int ArmingMode;
   eQtmuPath path;
   eQtmuFilter filter;
   double pulse_width;
   double pw_min;
   double pw_max;
   double *measured_value;
   unsigned int *event_count = NULL;
   char msg[512];
   const char *meas_msg[] =
       { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH",
      "Neg VOH-VOL", "Neg VOL-VOL" };
   const unsigned int NUM_MEASUREMENT_MODES = sizeof(meas_msg) / sizeof(meas_msg[0]);
   QtmuPulseWidthParameters
       PulseWidthParameters[NUM_MEASUREMENT_MODES];
   char test_description[128];
   bool done;
   bool all_pass = true;
   const char *TEST_TITLE = "qtmu_ck: 25V AC Compensation Test";
   const double selfTestPeriod = 200.0E-06;
   const double MIN_ACCOMPENSATION_VOH = (2.0E-6);
   const double MAX_ACCOMPENSATION_VOH = (9.0E-6);
   tester->DLogTestTitle(TEST_TITLE);

   // Set measurement parameters
   // Rising edge - VOH to VOH
   PulseWidthParameters[0].StartEdge = RisingEdge;
   PulseWidthParameters[0].StartThreshold = Vol;
   PulseWidthParameters[0].StopThreshold = Voh;
   PulseWidthParameters[0].Samples = 1;
   // Rising edge - VOL to VOL
   PulseWidthParameters[1].StartEdge = RisingEdge;
   PulseWidthParameters[1].StartThreshold = Vol;
   PulseWidthParameters[1].StopThreshold = Vol;
   PulseWidthParameters[1].Samples = 1;
   // Rising edge - VOL to VOH
   PulseWidthParameters[2].StartEdge = RisingEdge;
   PulseWidthParameters[2].StartThreshold = Vol;
   PulseWidthParameters[2].StopThreshold = Voh;
   PulseWidthParameters[2].Samples = 1;


   // Set the arming mode parameters that we want to test
   // We don't do CPU trigger because it will give negative time
   // Self arm on VOH
   ArmParameters.ArmingMode = ArmImmediate;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

   ForceAll = 1;

  // For repeatability, tell the driver not to use the cal tables (if any)
  // and run the test with nominal cal factors.  The cal state gets
  // restored when restore_qtmu_cal_state() is called during the reset and/or
  // powerdown flow(s).
  QtmuBoard* qtmuBoard = QtmuGetBoard(slot);
  qtmuBoard->SetCalibrated(CCV_NOT_RUN);

   for (filter = Filter1MHz; filter <= Filter1MHz; filter++) {
      path = BufferedPath_25V;
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (FilteredPathConnectivity[channel][BufferedPath_25V][filter] || ForceAll) {
            snprintf(msg, sizeof(msg), "%s (%s, %s)", qtmu_channel_names[channel],
                    qtmu_path_names[path], qtmu_filter_names[filter]);

            // Connect path to calbus
            switch (path) {
            case IndirectPath:
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               break;
            case BufferedPath_25V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               break;
            case BufferedPath_100V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               break;
            case InvalidPath:
            case DirectPath:
            case TimeBusPath:
            case BufferedPath:
            case PathDisconnected:
               tester->DLogTestMessage(0, "Unexpected QTMU path selection");
               break;
            }   // switch
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Connect path to calbus
            qtmu->ConnectCalBusPath(slot, channel);
            // Trim pot value of 0 should result in an under-compensated
            // waveform, with lots of overshoot on the rising edge.
            qtmu->SetCalpot(slot, channel, wiperA, (unsigned char) 0);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);

            bool pass = true;
            bool checkc1notinstall = false;
            bool checkc1notinstalls = false;
            bool checkc2notinstall = false;
            bool checkc2notinstalls = false;
            bool checkc1_2_install = false;
            bool checkc1_2_installs = false;
            bool c1_c4 = true;
            bool c1 = true;
            bool c4 = true;
            bool c5 = true;
            int count = 0;
            const int p = 2;
            double pulsearray[p];
            double vohset = 16.0;
            double volset = 15.0;
            while (vohset < 20) {
               qtmu->SetVol(slot, channel, volset);
               qtmu->SetVolHyst(slot, channel, 0.2);
               qtmu->SetVoh(slot, channel, vohset);
               qtmu->SetVohHyst(slot, channel, 0.2);

               MeasurementMode = 2;
               qtmu->SetPulseWidthMode(slot, channel,
                                 &PulseWidthParameters[MeasurementMode]);
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = RisingEdge;

               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);

               StartSelfTestWaveformHighVolt(slot, selfTestPeriod);
               // Wait a while to make sure the measurement has completed
               qtmu->WaitWithSlotWrite(int (selfTestPeriod * 1.0E6) * 25, slot);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               if (! EVt_CONNECTED_TO_TESTER) {
                  if (count == 0) {
                     done = true;
                  }
                  else {
                     done = false;
                  }
               }

               pulse_width = 0.0;

               pw_min = MIN_ACCOMPENSATION_VOH;
               pw_max = MAX_ACCOMPENSATION_VOH;
               const double pw_tgt = ((pw_max - pw_min) / 2.0) + pw_min;

               if (done)
               {
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (EVt_CONNECTED_TO_TESTER) {
                        if (num_measurements == 1) {
                           pulse_width = *measured_value;
                        }
                     }
                     else {
                        if (count == 0) {
                           pulse_width = pw_tgt;
                        }
                        else {
                           pulse_width = 0.0;
                        }
                     }
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }

                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }
               }                // if done

               // SPR 125406:  Don't compare two floating-point numbers for
               // equality; rounding errors can cause unexpected results.
               // Compare the difference between the two values instead.   BJW
               //    if  (vohset == 16.0) ...              (BAD)
               //    if ((vohset - 16.0) < 0.1) ...        (BETTER)

               if (!done && ((vohset - 16.0) < 0.1))
                  checkc1notinstall = true;
               if (!done && ((vohset - 19.0) < 0.1))
                  checkc1notinstalls = true;

               if (done && ((vohset - 16.0) < 0.1))
                  checkc2notinstall = true;
               if (done && ((vohset - 19.0) < 0.1))
                  checkc2notinstalls = true;

               if (done && ((vohset - 16.0) < 0.1))
                  checkc1_2_install = true;
               if (!done && ((vohset - 19.0) < 0.1))
                  checkc1_2_installs = true;

               pulsearray[count] = pulse_width;

               snprintf(test_description, sizeof(test_description),
                       "%s VOL=%g VOH=%g %s ",
                       msg, volset, vohset, meas_msg[MeasurementMode]);
               {
                  double loLimit = pw_min;
                  double hiLimit = pw_max ;
                  if (count != 0) {
                    loLimit = 0.0;
                    hiLimit = 1.0E-9;
                  }
                  int testID = (
                                (count   * 1000000) +
                                (filter  *  100000) +
                        (MeasurementMode *   10000));
                  pass &= tester->DLog(testID, test_description, pulsearray[count],
                                       loLimit, hiLimit, U_s, "", static_cast<int>(slot), channel);
               }

               count++;
               vohset += 3.0;
               if ((count) > p) {
                 tester->DLogTestMessage(0, "Warning:  array bounds overrun (pulsearray).");
               }
            }    // while vohset

            c1 = checkc1notinstall ^ checkc1notinstalls;
            c4 = checkc2notinstall ^ checkc2notinstalls;
            c5 = c1 || c4;

            if (!c5) {
              tester->DLogTestMessage(0, " *** Check C4 or C8 installation *** ");
            }

            c1_c4 = checkc1_2_install ^ checkc1_2_installs;
            if (c1_c4) {
              tester->DLogTestMessage(0," *** Check C1 or C4 installation *** ");
            }

            all_pass &= pass;

            //        //meas mode 1
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }   // if (FilteredPathConnectivity)
      }   // for (channel)
   }   // for (filter)

#if 0
   // log result
   const char *testName =
       QTMU_CHECKER_25V_ACCOMPENSATION_TEST_NAME
       "(TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }
#endif

   return all_pass ? CCV_PASSED : CCV_FAILED;
}


//This Test is to check out capacitor for AC compensate test Basic test is to
//check out the lowpass filter responses due to RC circuit at C4 and C5 The
//comparator circuit will swithing the voltage from 23V to 29V At 29V will
//measure 0 pulse width
CCV_STATE Qtmu100VACCompensationTest(unsigned int slot)
{
   QtmuArmParameters ArmParameters;
   int channel;
   unsigned int num_measurements;
   unsigned int MeasurementMode;
//  unsigned int ArmingMode;
   eQtmuPath path;
   eQtmuFilter filter;
   double pulse_width;
   double pw_min;
   double pw_max;
   double *measured_value;
   unsigned int *event_count = NULL;
   char msg[512];
   const char *meas_msg[] =
       { "Pos VOH-VOH", "Pos VOL-VOL", "Pos VOL-VOH", "Neg VOH-VOH",
      "Neg VOH-VOL", "Neg VOL-VOL"
   };
   const unsigned int NUM_MEASUREMENT_MODES = sizeof(meas_msg) / sizeof(meas_msg[0]);
   QtmuPulseWidthParameters
       PulseWidthParameters[NUM_MEASUREMENT_MODES];
   char test_description[128];
   bool done;
   bool all_pass = true;
   const char *TEST_TITLE = "qtmu_ck: 100V AC Compensation Test";
   const double selfTestPeriod = 200.0E-06;
   const double QTMU_CHECKER_MIN_ACCOMPENSATION_100_VOH = (7.0E-6);
   const double QTMU_CHECKER_MAX_ACCOMPENSATION_100_VOH = (40.0E-6);
   QtmuInitialize(slot);
   tester->DLogTestTitle(TEST_TITLE);

   // Set measurement parameters
   // Rising edge - VOH to VOH
   PulseWidthParameters[0].StartEdge = RisingEdge;
   PulseWidthParameters[0].StartThreshold = Voh;
   PulseWidthParameters[0].StopThreshold = Voh;
   PulseWidthParameters[0].Samples = 1;
   // Rising edge - VOL to VOL
   PulseWidthParameters[1].StartEdge = RisingEdge;
   PulseWidthParameters[1].StartThreshold = Vol;
   PulseWidthParameters[1].StopThreshold = Vol;
   PulseWidthParameters[1].Samples = 1;
   // Rising edge - VOL to VOH
   PulseWidthParameters[2].StartEdge = RisingEdge;
   PulseWidthParameters[2].StartThreshold = Vol;
   PulseWidthParameters[2].StopThreshold = Voh;
   PulseWidthParameters[2].Samples = 1;

   // Set the arming mode parameters that we want to test
   // We don't do CPU trigger because it will give negative time
   // Self arm on VOH
   ArmParameters.ArmingMode = ArmImmediate;
//  ArmParameters.ArmingParameters.ArmSelfParameters.ArmingThreshold = Voh;
   ArmParameters.TimeDelay = 0.0;
   ArmParameters.EventDelay = 0;

  // For repeatability, tell the driver not to use the cal tables (if any)
  // and run the test with nominal cal factors.  The cal state gets
  // restored when restore_qtmu_cal_state() is called during the reset and/or
  // powerdown flow(s).
  QtmuBoard* qtmuBoard = QtmuGetBoard(slot);
  qtmuBoard->SetCalibrated(CCV_NOT_RUN);

   ForceAll = 1;

   for (filter = Filter1MHz; filter <= Filter1MHz; filter++) {
      path = BufferedPath_100V;
      // Loop for all signal inputs
      for (channel = QTMU_SIGNAL1_A; channel <= QTMU_SIGNAL_INPUTS_PER_BOARD; channel++) {
         // Test only those that passed the connectivity test
         if (FilteredPathConnectivity[channel][BufferedPath_100V][filter] || ForceAll) {
            snprintf(msg, sizeof(msg), "%s (%s path, %s)", qtmu_channel_names[channel],
                    qtmu_path_names[path], qtmu_filter_names[filter]);

            // Connect path to calbus
            switch (path) {
            case IndirectPath:
               qtmu->ConnectDirectPath(slot, channel, filter,
                                       QTMU_MIN_DIRECT_PATH_VOLTAGE,
                                       QTMU_MAX_DIRECT_PATH_VOLTAGE);
               break;
            case BufferedPath_25V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE);
               break;
            case BufferedPath_100V:
               qtmu->ConnectBufferedPath(slot, channel, filter,
                                         QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE,
                                         QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE);
               break;
            case InvalidPath:
            case DirectPath:
            case TimeBusPath:
            case BufferedPath:
            case PathDisconnected:
               tester->DLogTestMessage(0, "Unexpected QTMU path selection");
               break;
            }   // switch
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);
            // Connect path to calbus
            qtmu->ConnectCalBusPath(slot, channel);
            // Trim pot value of 0 should result in an under-compensated
            // waveform, with lots of overshoot on the rising edge.
            qtmu->SetCalpot(slot, channel, wiperB, (unsigned char) 0);
            qtmu->WaitWithSlotWrite(2 * QTMU_RELAY_DELAY, slot);

            bool pass = true;
            bool checkc1notinstall = false;
            bool checkc1notinstalls = false;
            bool checkc2notinstall = false;
            bool checkc2notinstalls = false;
            bool checkc1_2_install = false;
            bool checkc1_2_installs = false;
            bool c1_c4 = true;
            bool c1 = true;
            bool c4 = true;
            bool c5 = true;
            int count = 0;
            const int p = 2;
            double pulsearray[p];
            double vohset = 23.0;
            double volset = 22.0;
            while (vohset < 30) {
               qtmu->SetVol(slot, channel, volset);
               qtmu->SetVolHyst(slot, channel, 0.2);
               qtmu->SetVoh(slot, channel, vohset);
               qtmu->SetVohHyst(slot, channel, 0.2);

               MeasurementMode = 2;
               qtmu->SetPulseWidthMode(slot, channel,
                              &PulseWidthParameters[MeasurementMode]);
               ArmParameters.ArmingParameters.ArmSelfParameters.
                   ArmingEdge = RisingEdge;

               qtmu->SetArmMode(slot, channel, &ArmParameters);
               qtmu->Start(slot, channel);

               StartSelfTestWaveformHighVolt(slot, selfTestPeriod);
               // Wait a while to make sure the measurement has completed
               qtmu->WaitWithSlotWrite(int (selfTestPeriod * 1.0E6) * 25, slot);
               // Make sure the measurement has completed
               qtmu->MeasurementStatus(slot, channel, &done);
               if (! EVt_CONNECTED_TO_TESTER) {
                  if (count == 0) {
                     done = true;
                  }
                  else {
                     done = false;
                  }
               }

               pulse_width = 0.0;
               pw_min = QTMU_CHECKER_MIN_ACCOMPENSATION_100_VOH;
               pw_max = QTMU_CHECKER_MAX_ACCOMPENSATION_100_VOH;
               const double pw_tgt = ((pw_max - pw_min) / 2.0) + pw_min;

               if (done)
               {
                  qtmu->ReadMeasurements(slot, channel, &num_measurements,
                                         &event_count, &measured_value);

                  // Test the results if we got the expected number of measurements
                  if (num_measurements) {
                     if (EVt_CONNECTED_TO_TESTER) {
                        if (num_measurements == 1) {
                           pulse_width = *measured_value;
                        }
                     }
                     else {
                        if (count == 0) {
                           pulse_width = pw_tgt;
                        }
                        else {
                           pulse_width = 0.0;
                        }
                     }
                  }
                  if (measured_value) {
                     delete[]measured_value;
                     measured_value = NULL;
                  }

                  if (event_count) {
                     delete[]event_count;
                     event_count = NULL;
                  }
               }                //done

               // SPR 125406:  Don't compare two floating-point numbers for
               // equality; rounding errors can cause unexpected results.
               // Compare the difference between the two values instead.   BJW
               //    if  (vohset == 16.0) ...              (BAD)
               //    if ((vohset - 16.0) < 0.1) ...        (BETTER)
               if (!done && ((vohset - 23.0) < 0.1))
                  checkc1notinstall = true;
               if (!done && ((vohset - 29.0) < 0.1))
                  checkc1notinstalls = true;

               if (done && ((vohset - 23.0) < 0.1))
                  checkc2notinstall = true;
               if (done && ((vohset - 29.0) < 0.1))
                  checkc2notinstalls = true;

               if (done && ((vohset - 23.0) < 0.1))
                  checkc1_2_install = true;
               if (!done && ((vohset - 29.0) < 0.1))
                  checkc1_2_installs = true;

               pulsearray[count] = pulse_width;

               snprintf(test_description, sizeof(test_description),
                     "%s VOL=%g VOH=%g %s",
                     msg, volset, vohset, meas_msg[MeasurementMode]);
               {

                  double loLimit = pw_min;
                  double hiLimit = pw_max;
                  if (count != 0) {
                    loLimit = 0.0;
                    hiLimit = 1.0E-9;
                  }
                  int testID = (
                                (count   * 1000000) +
                                (filter  *  100000) +
                        (MeasurementMode *   10000));
                  pass &= tester->DLog(testID, test_description, pulsearray[count],
                                       loLimit, hiLimit, U_s, "", static_cast<int>(slot), channel);
               }

               count++;
               vohset += 6.0;
               if ((count) > p) {
                 tester->DLogTestMessage(0, "Warning:  array bounds overrun (pulsearray).");
               }
            }   // while (vohset < 30)
            c1 = checkc1notinstall ^ checkc1notinstalls;
            c4 = checkc2notinstall ^ checkc2notinstalls;
            c5 = c1 || c4;

            if (!c5) {
              tester->DLogTestMessage(0, " *** Check C4 or C8 installation *** ");
            }

            c1_c4 = checkc1_2_install ^ checkc1_2_installs;
            if (c1_c4) {
               tester->DLogTestMessage(0, " *** Check C1 or C4 installation *** ");
            }

            all_pass &= pass;

            //        //meas mode 1
            StopSelfTestWaveform(slot);
            // Disconnect the path from the calbus
            qtmu->DisconnectPath(slot, channel);
            qtmu->WaitWithSlotWrite(QTMU_RELAY_DELAY, slot);
         }   // if (FilteredPathConnectivity)
      }   // for (channel)
   }   // for (filter)

#if 0
   // log result
   const char *testName =
       QTMU_CHECKER_100V_ACCOMPENSATION_TEST_NAME
       "(TED->Stop & Start ACAMs)";
   if (!all_pass) {
      tester->DLogFailMessage(slot, 0, AUTONUM, testName, "FAILED");
   } else {
      tester->DLogTestMessage(0, "Slot %d - %s", slot, testName);
   }
#endif

   return all_pass ? CCV_PASSED : CCV_FAILED;
}

