//******************************************************************************
//
//  Module : CreditCheck.cxx
//  Purpose: Source file for CreditCheck
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110614 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//   Now the load channel contributes to the testID to avoid
//   'comment change' Error is STDF file. Removed redundant comments.
//    Each Subtest's testID is computing now.
//   20110504 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  DebugVoltageSelect = 0;
static int  DebugCurrentSelect = 0;
static double  DebugVoltage = 0.0;
static double  DebugCurrent = 0.0;
// FPVI and FPVIx use the same diags code. But different while data sequencer(DSQ) is recording.
// For FPVI, write the segBus register directly when DSQ is recording.
static bool    isFPVI = false;
using namespace LTXC::PHX_FPVI::SEG1;
namespace CREDITCHK{
    unsigned int seg1 = 1;
    // For a single resource, add a shift value to include resource information to register's address
    unsigned int RsrcShft = 13;

    void GateOn(UINT slot, UINT pin) {
        // Set FPVI::MEAS_GATE. MEAS_GATE::GATE_ON_MODE 0x - CPU register gate on
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::MEAS_GATE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::MEAS_GATE_GATE_ON_MODE_WE);
        // Set FPVI::GATE_ON
        addr = ((pin-1) << RsrcShft) | FPVI::GATE_ON;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::GATE_ON_GATE_ON_WE | FPVI::GATE_ON_GATE_ON);
    }

    void GateOff(UINT slot, UINT pin, QFVI_GATEOFF_MODE mode) {
        // Set FPVI::CH_GDAC
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_GDAC;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_GDAC_G_DATA & 0x8000));
        // Set FPVI::CH_GATE_OFF
        addr = ((pin-1) << RsrcShft) | FPVI::CH_GATE_OFF;
        if (mode != QFVI_GATEOFF_DEFAULT) {
            // FPVI::CH_GATE_OFF_G_OFF_MODE 0x-low Z gate off ; 1x-high X gate off
            if (mode == QFVI_GATEOFF_LOW_Z) {
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::CH_GATE_OFF_G_OFF_MODE_WE);
            }
            else {
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, 
                    FPVI::CH_GATE_OFF_G_OFF_MODE_WE | (FPVI::CH_GATE_OFF_G_OFF_MODE & 0x4000));
            }
        }
        // Set FPVI::GATE_ON. GATE_ON_GATE_ON 0-gate off
        addr = ((pin-1) << RsrcShft) | FPVI::GATE_ON;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::GATE_ON_GATE_ON_WE);
    }
};

void loadCreditCheckParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if (!g_sysPhx)
	{
		if(tester->GParmExists("EndChannel"))
			EndChannel = tester->GetGParmInt("EndChannel");
	}
	else
	{
		if(tester->GParmExists("EndChannel_QFVIx"))
			EndChannel = tester->GetGParmInt("EndChannel_QFVIx");
		else
			EndChannel = EndChannel_QFVIx;
	}
	if(tester->GParmExists("DebugVoltageSelect")){
		DebugVoltageSelect = tester->GetGParmInt("DebugVoltageSelect");
	}
	if(tester->GParmExists("DebugCurrentSelect")){
		DebugCurrentSelect = tester->GetGParmInt("DebugCurrentSelect");
	}
	if(tester->GParmExists("DebugVoltage")){
		DebugVoltage = tester->GetGParmFloat("DebugVoltage");
	}
	if(tester->GParmExists("DebugCurrent")){
		DebugCurrent = tester->GetGParmFloat("DebugCurrent");
	}
	if(tester->GParmExists("IsFPVI")){
		isFPVI = tester->GetGParmBool("IsFPVI");
	}
}

#define SUBTESTID(voltage_loop, current_loop) \
	(500000*(voltage_loop - 2) + 100000*(current_loop - 1))

//------------------------------------------------------------------------------
CCV_STATE CreditCheck( UINT slot )
{
	loadCreditCheckParams();
  int test_channel;//load_channel; - unused
  int load_channelA = 0, load_channelB = 0, load_channelC = 0;
  //int irange; - unused
  //int points; - unused
  double imax = IrngeMax[QFVI_IRNGE_5A];
  double vmax = VrngeMax[QFVI_VRNGE_10V];
  double forceV;
  double forceI;
  //double Iclamp; - unused

  double GuardBand;
  double GuardBandChecker = 0.95; //95%
  double GuardBandCal = 0.04166667;
  double tolerance;

  double measured_tt_ch[10][10];
  double measured_ld_chA[10][10];
  double measured_ld_chB[10][10];
  double measured_ld_chC[10][10];

  // SPR150213 - Increase Voltages [2] and [3] to fix intermittency
  double current_region[6] = { 0.0, 0.125, 0.5, 1.125, 2.25, 4.0 };
  double voltage_region[6] = { 0.0, 7.6, 14.5, 21.0, 28.0, 56.0 };

  double time_region[6][6] = {  {00.0,     00.0,     00.0,     00.0,     00.0,    00.0}, // [current_region, voltage_region] time in uS
                                {00.0,  40000.0,  50000.0,  40000.0,  97800.0, 40000.0},
                                {00.0,  40000.0,  50000.0, 160000.0,  40000.0, 20000.0},
                                {00.0,  40000.0,  50000.0,  80000.0,  26600.0, 14000.0},
                                {00.0,  40000.0, 160000.0,  40000.0,  14000.0,  8800.0},
                                {00.0,  40000.0,  34200.0,   7000.0,   3400.0,   500.0}
                              };

  /*double cool_down_time_region[6][6] = {{00.0,  00.0,  00.0,  00.0,  00.0,  00.0}, // [current_region, voltage_region] time in mS
                                        {00.0,  80.0,  80.0,  80.0,  80.0,  80.0},
                                        {00.0,  80.0,  80.0,  80.0,  80.0,  80.0},
                                        {00.0,  80.0,  80.0,  80.0,  80.0,  80.0},
                                        {00.0,  80.0,  80.0,  80.0,  80.0,  80.0},
                                        {00.0,  80.0,  80.0,  40.0,  40.0,  10.0}
                                       }; - unused */ 

  int voltage_loop, current_loop;
  int ontime, waittime;
  int smp_index, max_samples;
  //int cool_down_time; - unused

  double duty_cycle_sample[10][10];
  int Clamp_Alarm_state[10][10];
  int Gate_Alarm_state[10][10];

  //int meas_time = 200; - unused
  
  signed int seconds, useconds;
  struct timeval tmrTest[2];
  double TimeAdjust, actualTime[2];
  int testTime;

  char msg[256];
  char display_msg[256];

  double rail_overhead_bipolar = 15.0; //set a default
  double rail_overhead_unipolar = 17.0; //set a default

  double vrail_pos;
  double vrail_neg= 0.0;
  double vrailmeas;
  double vrail = 0;
  double vrailP,vrailN;
  double vrail_err;
  double vrail_mod;
  int vrailMode;
  int rail_adj_attempts = 0;

	bool overall_result = true;

  //STEPREG rdata, rdata1, rdata2; - unused

  /* Get the OP variables */
  Get_OptoolModVars(); 

  if (FactoryTestMode && FactoryBenchTest)
      {
    
          // =========================================================================
          // This test will do the following:
          //     Check the Credit Check table. It will verify the hardware Vmonitor & Imonitor
          //     works togehter with the firmware to provide the correct timing and thermo
          //     shutdown per the credit table. The test channel will be in FV = 0V and the 3
          //     remaining channels on the board will be load channels forcing the desired current
          //     equally to provide the desired current the test channel needs to test the credit
          //     check table. The rail voltage on the test channel will also be changed to create
          //     the desired voltage difference (RailV - FV = Vmonitor trip voltage) to satisfy
          //     the credit table conditions.
          // 
          //   The table below is the Credit Check table as of 12/3/08
          // 
          //                                        Current region
          //    Voltage region      5A - 3A     3A - 1.5A       1.5A - 0.75A    0.75A - 0.25A   0.25A - 0A
          //
          //    33.5V - 77V         5%          8%              15%             30%             100%
          //                        500uS ON    3.47mS ON       7.06mS ON       34.3mS ON       DC
          //                        10mS  OFF   40mS   OFF      40mS   OFF      80mS   OFF      DC
          // 
          //    22.5V - 33.5V       10%         15%             33%             66%             100%
          //                        8.89mS ON   14.12mS ON      39.4mS ON       155.3mS ON      DC
          //                        80mS  OFF   80mS   OFF      80mS   OFF      80mS   OFF      DC
          // 
          //    16.8V - 22.5V       15%         25%             50%             100%            100%
          //                        14.12mS ON  26.7mS ON       80mS   ON       DC              DC
          //                        80mS  OFF   80mS   OFF      80mS   OFF      DC              DC
          // 
          //    10.2V - 16.8V       20%         33%             66%             100%            100%
          //                        20mS  ON    39.4mS ON       155.3mS ON      DC              DC
          //                        80mS  OFF   80mS   OFF      80mS   OFF      DC              DC
          // 
          //    5.0V - 10.2V        33%         55%             100%            100%            100%
          //                        39.4mS ON   97.8mS ON       DC              DC              DC
          //                        80mS  OFF   80mS   OFF      DC              DC              DC
          //
          //   The table below are the rail and and currents used to test the above table
          // 
          //                                        Current region
          //    Voltage region      5A - 3A     3A - 1.5A       1.5A - 0.75A    0.75A - 0.25A   0.25A - 0A
          //
          //    33.5V - 77V         56V, 4.4A   56V, 2.2A       56V, 1.1A       56V, 0.5A       56V, 0.1A
          // 
          //    22.5V - 33.5V       28V, 4.4A   28V, 2.2A       28V, 1.1A       28V, 0.5A       28V, 0.1A
          // 
          //    16.8V - 22.5V       19.6V, 4.4A 19.6V, 2.2A     19.6V, 1.1A     19.6V, 0.5A     19.6V, 0.1A
          // 
          //    10.2V - 16.8V       16V, 4.4A   16V, 2.2A       16V, 1.1A       16V, 0.5A       16V, 0.1A
          //
          //    5.0V - 10.2V       This range can not be tested because the rails will not go below 15V 
          // 
          //    This test will sample the output at 7 locations to ensure proper function of the instrument's 
          //    Credit check and alarms.
          //                    _______________________________ 
          //                   |                               |
          //        ___________|                               |_______________________
          // 
          //            ^            ^        ^       ^        ^       ^       ^
          //            |            |        |       |        |       |       |
          //         Sample1      Sample2  Sample3 Sample4  Sample5 Sample6 Sample 7
          //        Gated OFF       75%      50%     25%       0%   Gated   Gated OFF &
          //                                                         OFF    Alarms Cleared
          //                                                        Due to
          //                                                        DUTY CYCLE
          //                                                        ALARM
          //
          // ========================================================================= 
        
          // **** Alarms Definitions *************
          // Clamp_Alarm_state = qfvi->ClampAlarms( slot, channel);
          //  Clamp_Alarm_state = 0, No Alarms
          //  Clamp_Alarm_state = 1, POSITIVE Alarm
          //  Clamp_Alarm_state = 2, NEGATIVE Alarm
          //  Clamp_Alarm_state = 3, POSITIVE and NEGATIVE Alarm
          //  Clamp_Alarm_state = 4, No change in Clamp Alarm state
          // Gate_Alarm_state = qfvi->GateAlarms( slot, channel);
          //  Gate_Alarm_state = 0, No Alarms
          //  Gate_Alarm_state = 1, Gate Alarm
          //  Gate_Alarm_state = 2, Duty Alarm
          //  Gate_Alarm_state = 3, Gate and Duty Alarm
          //  Gate_Alarm_state = 4, No change in Gate Alarm state
        
			tester->DLogTestTitle("qfvi_ck: CreditCheck_Test");

          /* Guardband initialization/definition */
          GuardBand = Get_GuardBandValue(GuardBandChecker, GuardBandCal);
        
          StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);
        
          // Initialize board
          qfvi-> BoardInit(slot);
            qfvi-> UseCalibrationBus(slot);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

          //***************************************************
          //*  Determine Rail Overhead in Bi-polar mode
          //***************************************************
          vrail_pos = 10.0;
          vrail_neg = -10.0;

          qfvi-> SetPowerRails(slot, 1, vrail_neg, vrail_pos);
          qfvi -> WaitForRailsReady(slot, 1);

          /* Read the RAIL Voltage */
          vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_POS);
          vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_NEG);
          vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, 1);
          rail_overhead_bipolar = vrailP - vrail_pos;
          //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);
          //printf(" Bi-Polar Rail overhead = %f  \n", rail_overhead_bipolar);

          //***************************************************
          //*  Determine Rail Overhead in Uni-polar mode
          //***************************************************
          vrail_pos = 30.0;
          vrail_neg = 0.0;

          qfvi-> SetPowerRails(slot, 1, vrail_neg, vrail_pos);
          qfvi -> WaitForRailsReady(slot, 1);

          /* Read the RAIL Voltage */
          vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_POS);
          vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, 1, QFVI_RAIL_NEG);
          vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, 1);
          rail_overhead_unipolar = (vrailP + vrailN) - vrail_pos;
          //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);
          //printf(" Uni-Polar Rail overhead = %f  \n", rail_overhead_unipolar);

          // Set rails to bipolar mode
          vrail_pos = 10.0;
          vrail_neg = -10.0;
          qfvi-> SetPowerRails(slot, 1, vrail_neg, vrail_pos);
          qfvi -> WaitForRailsReady(slot, 1);

          if(!g_sysPhx)
          {
        	  // Connect LF to GND
        	  qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
				qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
          }
        
          for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
          {
              if (RESET_PUSHED())
                break;
        
              if (test_channel == 1)
                  {
                    load_channelA = 2;
                    load_channelB = 3;
                    load_channelC = 4;
                  }
              else if (test_channel == 2) 
                  {
                    load_channelA = 3;
                    load_channelB = 4;
                    load_channelC = 1;
                  }
              else if (test_channel == 3) 
                  {
                    load_channelA = 4;
                    load_channelB = 1;
                    load_channelC = 2;
                  }
              else if (test_channel == 4) 
                  {
                    load_channelA = 1;
                    load_channelB = 2;
                    load_channelC = 3;
                  }
              else if (test_channel == 5)
                  {
                    load_channelA = 6;
                    load_channelB = 7;
                    load_channelC = 8;
                  }
              else if (test_channel == 6)
                  {
                    load_channelA = 7;
                    load_channelB = 8;
                    load_channelC = 5;
                  }
              else if (test_channel == 7)
                  {
                    load_channelA = 8;
                    load_channelB = 5;
                    load_channelC = 6;
                  }
              else if (test_channel == 8)
                  {
                    load_channelA = 5;
                    load_channelB = 6;
                    load_channelC = 7;
                  }
        
              qfvi-> SetBandWidth(slot, test_channel, 40000.0, 0.0); // Set BW to 40K, CC to 0
              qfvi-> SetBandWidth(slot, load_channelA, 40000.0, 0.0); // Set BW to 40K, CC to 0
              qfvi-> SetBandWidth(slot, load_channelB, 40000.0, 0.0); // Set BW to 40K, CC to 0
              qfvi-> SetBandWidth(slot, load_channelC, 40000.0, 0.0); // Set BW to 40K, CC to 0
        
              // Set VClamps and Iclamps
              qfvi-> SetVClamps(slot, test_channel, 6.0, -6.0, vmax);
              qfvi-> SetVClamps(slot, load_channelA, 6.0, -6.0, vmax);
              qfvi-> SetVClamps(slot, load_channelB, 6.0, -6.0, vmax);
              qfvi-> SetVClamps(slot, load_channelC, 6.0, -6.0, vmax);
        
              qfvi-> SetIClamps(slot, test_channel, imax, -imax, imax);
              qfvi-> SetIClamps(slot, load_channelA, imax, -imax, imax);
              qfvi-> SetIClamps(slot, load_channelB, imax, -imax, imax);
              qfvi-> SetIClamps(slot, load_channelC, imax, -imax, imax);
        
              // Initail setup of channels
              qfvi-> SetVoltage(slot, test_channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
              qfvi-> SetCurrent(slot, load_channelA, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
              qfvi-> SetCurrent(slot, load_channelB, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
              qfvi-> SetCurrent(slot, load_channelC, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
        
              qfvi-> GateOn(slot, test_channel);
              qfvi-> GateOn(slot, load_channelA);
              qfvi-> GateOn(slot, load_channelB);
              qfvi-> GateOn(slot, load_channelC);
				qfvi->WaitWithSlotWrite(1000 * 10, slot);
        
              qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
              qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
              qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
              qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
              
              /* Connect the Test channel and the load channels together */
              qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, test_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
              qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
              qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
              qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
				qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
        
              // Set Power supply to Un-Polar mode (+70V/-10V)
              qfvi-> SetPowerRails(slot, test_channel, 0.0, 40.0);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        
              //Loop for voltage in credit check table
              int start_voltage_loop = 2;
              int end_voltage_loop = 5;
              if ((DebugVoltageSelect >= 2) && (DebugVoltageSelect <= 5)) {
                  start_voltage_loop = end_voltage_loop = DebugVoltageSelect;
              }
              for ( voltage_loop = start_voltage_loop; voltage_loop <= end_voltage_loop ; voltage_loop++)
              {
        
                  if (RESET_PUSHED())
                    break;

                  double voltage_value = voltage_region[voltage_loop];
                  if ((DebugVoltageSelect >= 2) && (DebugVoltageSelect <= 5) && (DebugVoltage != 0.0)) {
                    voltage_value = DebugVoltage;
                  }

                  if (voltage_loop < 3)
                  {
                      vrail_pos = voltage_value- rail_overhead_bipolar;
                      if (vrail_pos < 0.0) 
                          {
                            vrail_pos = 0.0;
                           }
                      vrail_neg = 0.0;
                  }
                  else
                  {
                      vrail_pos = voltage_value- rail_overhead_unipolar;
                      vrail_neg = 0.0;
                  }
        
                  //qfvi-> SetPowerRails(slot, load_channelA, vrail_neg, vrail_pos);
                  //qfvi-> SetPowerRails(slot, load_channelB, vrail_neg, vrail_pos);
                  //qfvi-> SetPowerRails(slot, load_channelC, vrail_neg, vrail_pos);
        
                  qfvi-> SetPowerRails(slot, test_channel, vrail_neg, vrail_pos);
					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
            
                  /* Read the RAIL Voltage */
                  vrailP = qfvi->GetPowerSupplyProgrammedVoltage (slot, test_channel, QFVI_RAIL_POS);
                  vrailN = qfvi->GetPowerSupplyProgrammedVoltage (slot, test_channel, QFVI_RAIL_NEG);
                  vrailMode = qfvi->GetPowerSupplyProgrammedMode (slot, test_channel);
                  //printf(" Inital Rail check: Read VrailP %f Read VrailN %f Read Rail Mode %d Vrail Pos prog %f Vrail Neg prog %f  \n", vrailP, vrailN, vrailMode, vrail_pos, vrail_neg);
            
                  if (vrailMode == 0) // Balance Mode +/- 35V
                      {
                          vrail = vrailP;
                      }
                  else if (vrailMode == 2) // +70V/-10V Mode
                      {
                          vrail = vrailP + vrailN;
                      }
                  //printf("**********ForceV  %f  VRAIL %f   POS rail %f  NEG rail %f -----------------\n",forceV, vrail, vrailP, vrailN);
                  qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_POS_RAIL, vmax);
                              vrailmeas = qfvi->MeasureAverage(slot, test_channel, 100, 10e-6);
            
                  /* Adjust the Rail to be closer to the Rail programmed value*/
                  vrail_err = voltage_value - vrailmeas;
                  rail_adj_attempts = 0;
            
                  vrail_mod = vrail_pos;
                  while ((vrail_mod > 0.0) && (rail_adj_attempts < 30) && ((vrail_err > 0.1) || (vrail_err < -0.1))) 
                          {
                              if (vrail_err > 0.1) 
                                  vrail_mod = vrail_mod + 0.1;
            
                              if (vrail_err < -0.1) 
                                  vrail_mod = vrail_mod -0.1;
            
                              qfvi-> SetPowerRails(slot, test_channel, vrail_neg, vrail_mod);
								qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
                              vrailmeas = qfvi->MeasureAverage(slot, test_channel, 100, 10e-6);
                              vrail_err = vrail - vrailmeas;
                              rail_adj_attempts++;
                              //printf(" Adjust Rail: Verr %f Vmeas %f Vrail_Mod %f attemps %d\n", vrail_err, vrailmeas, vrail_mod, rail_adj_attempts);
                          }
        
                  //Loop for current in credit check table
                  int start_current_loop = 1;
                  int end_current_loop = 5;
                  if ((DebugCurrentSelect >= 1) && (DebugCurrentSelect <= 5)) {
                      start_current_loop = end_current_loop = DebugCurrentSelect;
                  }
                  for ( current_loop = start_current_loop; current_loop <= end_current_loop ; current_loop++)
                  {
        
                      if (RESET_PUSHED())
                        break;

                      double current_value = current_region[current_loop];
                      if ((DebugCurrentSelect >= 2) && (DebugCurrentSelect <= 5) && (DebugCurrent != 0.0)) {
                        current_value = DebugCurrent;
                      }

                      ontime = ( int(time_region [voltage_loop][current_loop]/ 4));
                      //printf("*** Voltage loop = %d, Current loop %d, Time region = %f, Ontime = %d Voltage = %f Current = %f \n", voltage_loop, current_loop, (time_region [voltage_loop][current_loop]/1000.0), ontime, voltage_value, current_value);
                
                      snprintf(msg, sizeof(msg), "Voltage[%d] %.1fV, Current[%d] %.1fA, %.1fmS",
					    voltage_loop, voltage_value, current_loop, current_value, (time_region [voltage_loop][current_loop]/1000.0));
                
						tester->DLogTestSubtitle(msg);
                      // Each subtest will start with it's own range
                      int subTestStartID = SUBTESTID(voltage_loop, current_loop);
                
                      forceV = 0.0;
                      forceI = -(current_value/3.0); // 3 * -0.375A = -1.125A, stay in middle of Imonitor range 0.75 -
                
                      //**** Set channels to measure current
                      qfvi-> SetMeasure(slot, load_channelA, QFVI_MODE_CURRENT, imax);
                      qfvi-> SetMeasure(slot, load_channelB, QFVI_MODE_CURRENT, imax);
                      qfvi-> SetMeasure(slot, load_channelC, QFVI_MODE_CURRENT, imax);
                      qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, imax);
                
                      qfvi-> SetVoltage(slot, test_channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
                      qfvi-> SetCurrent(slot, load_channelA, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                      qfvi-> SetCurrent(slot, load_channelB, forceI, imax, QFVI_AMP_METER_COMP_OFF);
                      qfvi-> SetCurrent(slot, load_channelC, forceI, imax, QFVI_AMP_METER_COMP_OFF);
        
                      qfvi->WaitForPulseReady(slot, test_channel);
                      qfvi->WaitForPulseReady(slot, load_channelA);
                      qfvi->WaitForPulseReady(slot, load_channelB);
                      qfvi->WaitForPulseReady(slot, load_channelC);
						qfvi->WaitWithSlotWrite(1000 * 80, slot);
        
                      /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
                      qfvi->ClearClampAlarms( slot, test_channel);
                      qfvi->ClearGateAlarms( slot, test_channel);
                      qfvi->ClearClampAlarms( slot, load_channelA);
                      qfvi->ClearGateAlarms( slot, load_channelA);
                      qfvi->ClearClampAlarms( slot, load_channelB);
                      qfvi->ClearGateAlarms( slot, load_channelB);
                      qfvi->ClearClampAlarms( slot, load_channelC);
                      qfvi->ClearGateAlarms( slot, load_channelC);
        
                      // SAMPLE 1 Credit Check (duty cycle) before gate on
                      duty_cycle_sample[1][test_channel] = qfvi-> ReadDutyCycleCredit(slot, test_channel);

					  Clamp_Alarm_state[1][test_channel] = qfvi->ClampAlarms( slot, test_channel);
					  Gate_Alarm_state[1][test_channel] = qfvi->GateAlarms( slot, test_channel);
            
              testTime = ontime * 4; // Tested time interval in uS
              gettimeofday(&tmrTest[0], NULL);
              StiIDriver::WaitWithSlotWrite(testTime, slot);
              gettimeofday(&tmrTest[1], NULL);
            
              seconds  = tmrTest[1].tv_sec  - tmrTest[0].tv_sec;
              useconds = tmrTest[1].tv_usec - tmrTest[0].tv_usec;
              actualTime[0] = seconds*1000000 + useconds;
              
              qfvi->WaitWithSlotWrite(1000, slot);
              
              gettimeofday(&tmrTest[0], NULL);
              StiIDriver::WaitWithSlotWrite(testTime, slot);
              gettimeofday(&tmrTest[1], NULL);
            
              seconds  = tmrTest[1].tv_sec  - tmrTest[0].tv_sec;
              useconds = tmrTest[1].tv_usec - tmrTest[0].tv_usec;
              actualTime[1] = seconds*1000000 + useconds;
              
              TimeAdjust = 2*testTime / (actualTime[0] + actualTime[1]);
              //TimeAdjust = ((int)(10 * TimeAdjust)) / 10.0;
              max_samples = 6;

              // Testing without using sequencer disabled in SPR193834 due to PC variability causing intermittent failures
              //if ((voltage_loop == 5) && (current_loop == 5)) {
              //  max_samples = 7;
              //}
                
					  // SAMPLE 2 through SAMPLE 6 Credit Check (duty cycle) after gate on
					  for (int sample = 2; sample <= max_samples; sample++)
					  {
              smp_index = sample;
              if (TimeAdjust < 1) {
                waittime = ontime*(smp_index-1)*TimeAdjust;
              } else {
                waittime = ontime*(smp_index-1);
              }

                        if ((voltage_loop == 5) && (current_loop == 5)) {

                            waittime = ontime*(smp_index-1);

                            tester->ClearSequencer();                                   // clear sequencer memory
                            tester->StartSequenceRecording("CreditPulse");
                            if (isFPVI) {
                                CREDITCHK::GateOn(slot, test_channel);
                                CREDITCHK::GateOn(slot, load_channelA);
                                CREDITCHK::GateOn(slot, load_channelB);
                                CREDITCHK::GateOn(slot, load_channelC);
                                tester->SequenceWait(waittime* 1.0e-6);
                                CREDITCHK::GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
                                CREDITCHK::GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
                                CREDITCHK::GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
                                CREDITCHK::GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
                            }
                            else {
                                qfvi-> GateOn(slot, test_channel);
                                qfvi-> GateOn(slot, load_channelA);
                                qfvi-> GateOn(slot, load_channelB);
                                qfvi-> GateOn(slot, load_channelC);
                                
                                // SAMPLE 2 = 75%, SAMPLE 3 = 50%, SAMPLE 4 = 25%, SAMPLE 5 = 0%, SAMPLE 6 = -25% of credit
                                tester->SequenceWait(waittime* 1.0e-6);
                                
                                qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
                                qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
                                qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
                                qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
                            }
                            tester->EndSequenceRecording(); 
                            
                            tester->StartSequence("CreditPulse");
                            tester->WaitForSequencer(1.0);
                            
                        } else {
                            qfvi-> GateOn(slot, test_channel);
                            qfvi-> GateOn(slot, load_channelA);
                            qfvi-> GateOn(slot, load_channelB);
                            qfvi-> GateOn(slot, load_channelC);
                            
                            StiIDriver::WaitWithSlotWrite (waittime, slot);
                        }

                        // SAMPLE 2 = 75%, SAMPLE 3 = 50%, SAMPLE 4 = 25%, SAMPLE 5 = 0%, SAMPLE 6 = -25% of credit
                        duty_cycle_sample[smp_index][test_channel] = qfvi-> ReadDutyCycleCredit(slot, test_channel);

						  if ((sample == 3) || (sample == 6)) // Testing without using sequencer disabled in SPR193834 due to PC variability causing intermittent failures
						  {
							  if (EVt_CONNECTED_TO_TESTER)
								  {
									  qfvi->Measure(slot, load_channelA, &measured_ld_chA[smp_index][load_channelA], 1, 10e-6);
									  qfvi->Measure(slot, load_channelB, &measured_ld_chB[smp_index][load_channelB], 1, 10e-6);
									  qfvi->Measure(slot, load_channelC, &measured_ld_chC[smp_index][load_channelC], 1, 10e-6);
									  qfvi->Measure(slot, test_channel, &measured_tt_ch[smp_index][test_channel], 1, 10e-6);
								  }
							  else
								  {
									  measured_ld_chA [smp_index][load_channelA]= forceI;
									  measured_ld_chB[smp_index][load_channelB] = forceI;
									  measured_ld_chC[smp_index][load_channelC] = forceI;
									  measured_tt_ch[smp_index][test_channel] = (-forceI * 3.0);
									  Clamp_Alarm_state[smp_index][test_channel] = 0;
									  Gate_Alarm_state[smp_index][test_channel] = 0;
								  }
						  }

						  /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
						  qfvi->ClearClampAlarms( slot, test_channel);
						  if (sample != 6)
						  {
							  qfvi->ClearGateAlarms( slot, test_channel);
							  qfvi->ClearClampAlarms( slot, load_channelA);
							  qfvi->ClearGateAlarms( slot, load_channelA);
							  qfvi->ClearClampAlarms( slot, load_channelB);
							  qfvi->ClearGateAlarms( slot, load_channelB);
							  qfvi->ClearClampAlarms( slot, load_channelC);
							  qfvi->ClearGateAlarms( slot, load_channelC);
						  }

						  Clamp_Alarm_state[smp_index][test_channel] = qfvi->ClampAlarms( slot, test_channel);
						  Gate_Alarm_state[smp_index][test_channel] = qfvi->GateAlarms( slot, test_channel);

						  qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
						  qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
						  qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
						  qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);

						  // Wait for cool down
						  qfvi->WaitForPulseReady(slot, test_channel);
						  qfvi->WaitForPulseReady(slot, load_channelA);
						  qfvi->WaitForPulseReady(slot, load_channelB);
						  qfvi->WaitForPulseReady(slot, load_channelC);
							qfvi->WaitWithSlotWrite(1000 * 100, slot);
					  }
        
                      /* SAMPLE 7 Credit Check (duty cycle) after gate off and alarms are cleared */
                      duty_cycle_sample[7][test_channel] = qfvi-> ReadDutyCycleCredit(slot, test_channel);
        
                      /* Put ClearClampAlarms before reading ClampAlarms Per the QFVI user manual and per Jim McGinley */
                      qfvi->ClearClampAlarms( slot, test_channel);
                      qfvi->ClearGateAlarms( slot, test_channel);
                      qfvi->ClearClampAlarms( slot, load_channelA);
                      qfvi->ClearGateAlarms( slot, load_channelA);
                      qfvi->ClearClampAlarms( slot, load_channelB);
                      qfvi->ClearGateAlarms( slot, load_channelB);
                      qfvi->ClearClampAlarms( slot, load_channelC);
                      qfvi->ClearGateAlarms( slot, load_channelC);

                      Clamp_Alarm_state[7][test_channel] = qfvi->ClampAlarms( slot, test_channel);
                      Gate_Alarm_state[7][test_channel] = qfvi->GateAlarms( slot, test_channel);
        
                      /**************************************************************************/
                      /* Data Log data after test is completed  for all 7 samples of duty cycle */
                      /**************************************************************************/
                
                      /* DLOG SAMPLE 1 Credit Check (duty cycle) before gate on*/
        
                      sprintf(display_msg, "before Gate On");
        
                      snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
					  overall_result &= tester->DLog(subTestStartID, msg, duty_cycle_sample[1][test_channel]*100.0,
													 100.0, 100.0, U_PERCENT, "", slot, test_channel);
        
                      snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 1000, msg, Gate_Alarm_state[1][test_channel],
									Gate_Alarm_state[1][test_channel],
									Gate_Alarm_state[1][test_channel],
									U_INT, "", slot, test_channel);
					  
					  snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 2000, msg, Clamp_Alarm_state[1][test_channel],
									Clamp_Alarm_state[1][test_channel],
									Clamp_Alarm_state[1][test_channel],
									U_INT, "", slot, test_channel);
        
                      /* DLOG SAMPLE 2 Credit Check (duty cycle) after gate on at 75% of credit*/
        
                      sprintf(display_msg, "at 75 percent after Gate On");
        
                      if (current_value < 0.25) //if current less than 250mA credit check is always at 100%
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						overall_result &= tester->DLog(subTestStartID + 3000, msg, duty_cycle_sample[2][test_channel]*100.0,
								100.0, 100.0, U_PERCENT, "", slot, test_channel);
                      }
                      else 
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						overall_result &= tester->DLog(subTestStartID + 3500, msg, duty_cycle_sample[2][test_channel]*100.0,
								50.0, 100.0, U_PERCENT, "", slot, test_channel);
                      }
					  
					  snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 4000, msg, Gate_Alarm_state[2][test_channel],
									Gate_Alarm_state[2][test_channel],
									Gate_Alarm_state[2][test_channel],
									U_INT, "", slot, test_channel);
					  
					  snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 5000, msg, Clamp_Alarm_state[2][test_channel],
									Clamp_Alarm_state[2][test_channel],
									Clamp_Alarm_state[2][test_channel],
									U_INT, "", slot, test_channel);
        
                      /* DLOG SAMPLE 3 Credit Check (duty cycle) after gate on at 50% of credit*/
        
                      sprintf(display_msg, "at 50 percent after Gate On");
        
                      if (current_value < 0.25) //if current less than 250mA credit check is always at 100%
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						overall_result &= tester->DLog(subTestStartID + 6000, msg, duty_cycle_sample[3][test_channel]*100.0,
								100.0, 100.0, U_PERCENT, "", slot, test_channel);
                      }
                      else 
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						overall_result &= tester->DLog(subTestStartID + 6500, msg, duty_cycle_sample[3][test_channel]*100.0,
								25.0, 75.0, U_PERCENT, "", slot, test_channel);
                      }
        
                      snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
					  overall_result &= tester->DLog(subTestStartID + 7000, msg, Gate_Alarm_state[3][test_channel],
													 0, 0, U_INT, "", slot, test_channel);
        
                      snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
					  overall_result &= tester->DLog(subTestStartID + 8000, msg, Clamp_Alarm_state[3][test_channel],
													 0, 0, U_INT, "", slot, test_channel);
        
                      if(!((voltage_loop == 5) && (current_loop == 5))) { // Can't do a MI Capture inside a sequence
                      snprintf(msg, sizeof(msg), "Load Chan %d Credit Check %s FI %f, Measure I %6.3f IRange  %5.2f mS", load_channelA, display_msg, forceI, imax, (time_region [voltage_loop][current_loop]/1000.0));
                      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
					  overall_result &= tester->DLog(subTestStartID + 9000 + load_channelA, msg, measured_ld_chA[3][load_channelA],
													 forceI - tolerance,
													 forceI + tolerance,
													 U_A, "", slot, test_channel);
                
                      snprintf(msg, sizeof(msg), "Load Chan %d Credit Check %s FI %f, Measure I %6.3f IRange  %5.2f mS", load_channelB, display_msg, forceI, imax, (time_region [voltage_loop][current_loop]/1000.0));
                      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
					  overall_result &= tester->DLog(subTestStartID + 9000 + load_channelB, msg, measured_ld_chB[3][load_channelB],
													 forceI - tolerance,
													 forceI + tolerance,
													 U_A, "", slot, test_channel);
                
                      snprintf(msg, sizeof(msg), "Load Chan %d Credit Check %s FI %f, Measure I %6.3f IRange  %5.2f mS", load_channelC, display_msg, forceI, imax, (time_region [voltage_loop][current_loop]/1000.0));
                      tolerance = Get_FimiTolerance(forceI, imax, GuardBand);
					  overall_result &= tester->DLog(subTestStartID + 9000 + load_channelC, msg, measured_ld_chC[3][load_channelC],
													 forceI - tolerance,
													 forceI + tolerance,
													 U_A, "", slot, test_channel);
                
                      snprintf(msg, sizeof(msg), "Credit Check %s FV %f, Measure I %6.3f IRange  %5.2f mS", display_msg, forceV, imax, (time_region [voltage_loop][current_loop]/1000.0));
                      tolerance = Get_FimiTolerance((-forceI * 3.0), imax, GuardBand);
					  overall_result &= tester->DLog(subTestStartID + 10000, msg, measured_tt_ch[3][test_channel],
													 (-forceI * 3.0) - tolerance,
													 (-forceI * 3.0) + tolerance,
													 U_A, "", slot, test_channel);
                      }
        
                      /* DLOG SAMPLE 4 Credit Check (duty cycle) after gate on at 25% of credit*/
        
                      sprintf(display_msg, "at 25 percent after Gate On");
        
                      if (current_value < 0.25) //if current less than 250mA credit check is always at 100%
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 11000, msg, duty_cycle_sample[4][test_channel]*100.0,
														 100.0, 100.0, U_PERCENT, "", slot, test_channel);
                      }
                      else 
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 11600, msg, duty_cycle_sample[4][test_channel]*100.0,
															 0.0, 50.0, U_PERCENT, "", slot, test_channel);
                      }
        
					  snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 12000, msg, Gate_Alarm_state[4][test_channel],
									Gate_Alarm_state[4][test_channel],
									Gate_Alarm_state[4][test_channel],
									U_INT, "", slot, test_channel);
					  
					  snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 13000, msg, Clamp_Alarm_state[4][test_channel],
									Clamp_Alarm_state[4][test_channel],
									Clamp_Alarm_state[4][test_channel],
									U_INT, "", slot, test_channel);
        
                      /* DLOG SAMPLE 5 Credit Check (duty cycle) after gate on at 0% of credit*/
        
                      sprintf(display_msg, "at 0 percent after Gate On");
        
                      if (current_value < 0.25) //if current less than 250mA credit check is always at 100%
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 14000, msg, duty_cycle_sample[5][test_channel]*100.0,
														 100.0, 100.0, U_PERCENT, "", slot, test_channel);
                      }
                      else 
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 14500, msg, duty_cycle_sample[5][test_channel]*100.0,
														 -25.0, 25.0, U_PERCENT, "", slot, test_channel);
                      }
					  
					  snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 15000, msg, Gate_Alarm_state[5][test_channel],
									Gate_Alarm_state[5][test_channel],
									Gate_Alarm_state[5][test_channel],
									U_INT, "", slot, test_channel);
					  
					  snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
					  tester->DLog(subTestStartID + 16000, msg, Clamp_Alarm_state[5][test_channel],
									Clamp_Alarm_state[5][test_channel],
									Clamp_Alarm_state[5][test_channel],
									U_INT, "", slot, test_channel);
        
                      /* DLOG SAMPLE 6 Credit Check (duty cycle) after gate off due to duty cycle alarm, -25% of credit */
        
                      if ((current_value < 0.25) || ((current_value < 0.75)&& (voltage_value < 22.5))) //if current less than 250mA credit check is always at 100%
                          sprintf(display_msg, "GATED ON DC");
                      else
                          sprintf(display_msg, "GATED OFF duty cycle alarm");
        
                      if ((current_value < 0.25) || ((current_value < 0.75)&& (voltage_value < 22.5))) //if current less than 250mA credit check is always at 100%
                      {
                          if (current_value < 0.25) //if current less than 250mA credit check is always at 100%
                          {
                              snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
							  overall_result &= tester->DLog(subTestStartID + 17000, msg, duty_cycle_sample[6][test_channel]*100.0,
															 100.0, 100.0, U_PERCENT, "", slot, test_channel);
                          }
                          else
                          {
                              snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
							  overall_result &= tester->DLog(subTestStartID + 17300, msg, duty_cycle_sample[6][test_channel]*100.0,
															 -5.0, 5.0, U_PERCENT, "", slot, test_channel);
                          }
        
                          snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 18000, msg, Gate_Alarm_state[6][test_channel],
														 0, 0, U_INT, "", slot, test_channel);
        
                          snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 19000, msg, Clamp_Alarm_state[6][test_channel],
														 0, 0, U_INT, "", slot, test_channel);
        
                          snprintf(msg, sizeof(msg), "Credit Check %s FV %f, Measure I %6.3f IRange", display_msg, forceV, imax);
                          tolerance = Get_FimiTolerance((-forceI * 3.0), imax, GuardBand);
						  overall_result &= tester->DLog(subTestStartID + 20000, msg, measured_tt_ch[6][test_channel],
														 ((-forceI * 3.0) - tolerance),
														 ((-forceI * 3.0) + tolerance),
														 U_A, "", slot, test_channel);
                      }
                      else
                      {
                          snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 17600, msg, duty_cycle_sample[6][test_channel]*100.0,
														 -25.0, 25.0, U_PERCENT, "", slot, test_channel);
        
                          snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 18500, msg, Gate_Alarm_state[6][test_channel],
														 3, 3, U_INT, "", slot, test_channel);
        
                          snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
						  overall_result &= tester->DLog(subTestStartID + 19500, msg, Clamp_Alarm_state[6][test_channel],
														 1, 1, U_INT, "", slot, test_channel);
        
                          snprintf(msg, sizeof(msg), "Credit Check %s FV %f, Measure I %6.3f IRange", display_msg, forceV, imax);
                          tolerance = Get_FimiTolerance((0.0), imax, GuardBand);
						  overall_result &= tester->DLog(subTestStartID + 20500, msg, measured_tt_ch[6][test_channel],
														 -tolerance, tolerance, U_A, "", slot, test_channel);
        
                      }
        
        
                      /* DLOG SAMPLE 7 Credit Check (duty cycle) after gate off and alarms are cleared */
        
                      sprintf(display_msg, "after gate off and clear alarms");
        
                      snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
					  overall_result &= tester->DLog(subTestStartID + 21000, msg, duty_cycle_sample[7][test_channel]*100.0,
													 100.0, 100.0, U_PERCENT, "", slot, test_channel);
        
                      snprintf(msg, sizeof(msg), "Gate Alarm %s", display_msg);
					  overall_result &= tester->DLog(subTestStartID + 22000, msg, Gate_Alarm_state[7][test_channel],
													 0, 0, U_INT, "", slot, test_channel);
        
                      snprintf(msg, sizeof(msg), "Clamp Alarm %s", display_msg);
					  overall_result &= tester->DLog(subTestStartID + 23000, msg, Clamp_Alarm_state[7][test_channel],
													 0, 0, U_INT, "", slot, test_channel);
        
						qfvi->WaitWithSlotWrite(1000 * 200, slot);
                
                  }     //current_loop
        
				qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
        
              }         //voltage_loop
        
        
              //------- End of test, set hardware to a good state ------------//
              qfvi-> SetVoltage(slot, test_channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
              qfvi-> SetCurrent(slot, load_channelA, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
              qfvi-> SetCurrent(slot, load_channelB, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
              qfvi-> SetCurrent(slot, load_channelC, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
        
              qfvi-> GateOn(slot, test_channel);
              qfvi-> GateOn(slot, load_channelA);
              qfvi-> GateOn(slot, load_channelB);
              qfvi-> GateOn(slot, load_channelC);
        
              qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
              qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
              qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
              qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
        
              // Set Power supply to Bi-Polar mode (+35V/-35V)
              qfvi-> SetPowerRails(slot, test_channel, 0.0, 0.0);
				qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        
				qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
        
              /* disconnect the channel from the CAL bus and let it float. */
              qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, test_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
              qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
              qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
              qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
              qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
				qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
        
          }//channel
        
          for ( test_channel = StartChannel ; test_channel <= EndChannel ; test_channel++)
          {
              qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
          }
        
          if(!g_sysPhx)
          {
        	  // Disconnect LF to GND
        	  qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
				qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
          }
        
          // Initialize board
          qfvi-> BoardInit(slot);
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);  // Let Power supply rails settle
    
    
		return overall_result ? CCV_PASSED : CCV_FAILED;

      } // FactoryTestMode && FactoryBenchTest

	return CCV_NOT_RUN;
 
} // CreditCheck(UINT Slot)*/

