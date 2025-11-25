//******************************************************************************
//
//  Module : FullLoadTest.cxx
//  Purpose: Source file for FullLoadTest
//
// Revision History:
//   20110706 SPR 135749 vkurkchi
//            test_method to testscape refactor
//   20110602 SPR 135176 Armen Khachatryan - TestID conflicts in Qfvi checker
//   Now the load channel contributes to the testID to avoid
//   'comment change' Error is STDF file. Removed redundant comments.
//   20110426 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "../testscape/Source/IDrivers/Sequencer.h"
extern bool g_sysPhx;

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  EndChannel_QFVIx = 8;
static int  NumberPoints = 1;
static bool EnableStatusData = false;
// FPVI and FPVIx use the same diags code. But different while data sequencer(DSQ) is recording.
// For FPVI, write the segBus register directly when DSQ is recording.
static bool isFPVI = false;
using namespace LTXC::PHX_FPVI::SEG1;
namespace FULLLOAD{
    unsigned int seg1 = 1;
    // For a single resource, add a shift value to include resource information to register's address
    unsigned int RsrcShft = 13;
    enum FIValEnum{
        FI0A,
        FINeg1p67A,
        FIPos1p67A,
        FIHalfNeg1p67A,
        FIHalfPos1p67A
        };

    void SetCurrentIRng5A(UINT slot, UINT pin, FIValEnum fiValEnum) {
        // Set FPVI::CH_FDAC
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_FDAC;
        switch (fiValEnum) {
            case FI0A:
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_FDAC_F_DATA & 0x8000));
                break;
            case FINeg1p67A:
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_FDAC_F_DATA & 0x5a74));
                break;
            case FIPos1p67A:
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_FDAC_F_DATA & 0xa58c));
                break;
            case FIHalfNeg1p67A:
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_FDAC_F_DATA & 0x6d3a));
                break;
            case FIHalfPos1p67A:
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_FDAC_F_DATA & 0x92c6));
                break;
        }
        // Set FPVI::CH_FMODE, CH_FMODE_I_RANGE-5A, CH_FMODE_F_RANGE-FI mode
        addr = ((pin-1) << RsrcShft) | FPVI::CH_FMODE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1,
            (FPVI::CH_FMODE_LD | FPVI::CH_FMODE_AC_WE | FPVI::CH_FMODE_I_RANGE_WE |
            (FPVI::CH_FMODE_I_RANGE & 0x600) | FPVI::CH_FMODE_F_RANGE_WE | (FPVI::CH_FMODE_F_RANGE & 0x6)));
    }

    void MeasureSetup(UINT slot, UINT pin, UINT samples) {
        // Set FPVI::CH_CSR1. CH_CSR1_SAMPLE_ST-1 pulse clear, CH_CSR1_MEAS_ERR 1-pulse clear measure error
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_CSR1;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_CSR1_SAMPLE_ST | (FPVI::CH_CSR1_MEAS_ERR & 0x1000)));
        // Set FPVI::CH_CSR. CH_CSR_FIFO_RST-1
        addr = ((pin-1) << RsrcShft) | FPVI::CH_CSR;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::CH_CSR_FIFO_RST);
        
        // Set FPVI::CH_MMODE CH_MMODE_MEAS_MODE-0x CPU trigger
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MMODE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::CH_MMODE_MEAS_MODE_WE);
        
        // Set FPVI::CH_MDLY
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MDLY;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_MDLY_INTERVAL & 0x38));

        // Set FPVI::CH_MSMPL
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MSMPL;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_MSMPL_VAL & samples));

        // For QFVI_CH_CSR_x. Set FPVI::MSMPL_REQ
        unsigned int segBusRegValue(0);
        addr = ((pin-1) << RsrcShft) | FPVI::MSMPL_REQ;
        segBusRegValue |= FPVI::MSMPL_REQ_ARM_WE | FPVI::MSMPL_REQ_ARM;
        segBusRegValue |= FPVI::MSMPL_REQ_TRG;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, segBusRegValue); 
    }

    void SetVoltage0V(UINT slot, UINT pin) {
        // Set FPVI::CH_FDAC
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_FDAC;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_FDAC_F_DATA & 0x8000));
        // Set FPVI::CH_FMODE. CH_FMODE_F_RANGE-101 force voltage, range 60V.
        addr = ((pin-1) << RsrcShft) | FPVI::CH_FMODE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1,
            (FPVI::CH_FMODE_LD | FPVI::CH_FMODE_AC_WE | FPVI::CH_FMODE_F_RANGE_WE | (FPVI::CH_FMODE_F_RANGE & 0x5)));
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

void loadFullLoadTestParams()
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
	if(tester->GParmExists("NumberPoints")){
		NumberPoints = tester->GetGParmInt("NumberPoints");
	}
	if(tester->GParmExists("EnableStatusData")){
		EnableStatusData = tester->GetGParmBool("EnableStatusData");
	}
	if(tester->GParmExists("IsFPVI")){
		isFPVI = tester->GetGParmBool("IsFPVI");
	}
}

double average(double *, int);
void DisplayStatusData(int startTestID, char *display_msg, int slot, int channel, int load_channel1, int load_channel2, int load_channel3);

//------------------------------------------------------------------------------

CCV_STATE FullLoadTest( UINT slot )
{
	loadFullLoadTestParams();
  int channel;
	int load_channel1 = 0, load_channel2 = 0, load_channel3 = 0;
  char msg[256];
  double measured_voltage, measured_current;
  double current_samples[5];
  double voltage_samples[5];

  char display_msg[256];

	bool overall_result = true;

  StiQfvi *qfvi;

	tester->DLogTestTitle("qfvi_ck: Full_Load_Test");

  qfvi = (StiQfvi *) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board

  qfvi -> BoardInit(slot);
  qfvi -> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);

  qfvi -> GateOff(slot, 2, QFVI_GATEOFF_HIGH_Z);
  qfvi -> GateOff(slot, 3, QFVI_GATEOFF_HIGH_Z);
  qfvi -> GateOff(slot, 4, QFVI_GATEOFF_HIGH_Z);
  qfvi -> GateOff(slot, 1, QFVI_GATEOFF_LOW_Z);
  if (g_sysPhx)
  {
	  qfvi -> GateOff(slot, 6, QFVI_GATEOFF_HIGH_Z);
	  qfvi -> GateOff(slot, 7, QFVI_GATEOFF_HIGH_Z);
	  qfvi -> GateOff(slot, 8, QFVI_GATEOFF_HIGH_Z);
	  qfvi -> GateOff(slot, 5, QFVI_GATEOFF_LOW_Z);
  }
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

  // Connect LF to GND
  if (!g_sysPhx)
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND);  //K1
	qfvi->WaitWithSlotWrite(1000 * 25, slot);

  // Connect the channels to the CAL bus

  if (StartChannel < 5)
  {
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 2, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 2, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 3, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 3, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 4, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 4, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
  }
	qfvi->WaitWithSlotWrite(1000 * 25, slot);

  bool Channels58ConnectedToCalBus = false;
  for (channel = StartChannel; channel <= EndChannel; channel++)
  {
        if (RESET_PUSHED())
            break;

        if (channel > 4 && !Channels58ConnectedToCalBus)
        {
        	// Disconnect channels 1-4
        	qfvi -> SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
        	qfvi -> SetRelays(slot, 2, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 2, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
        	qfvi -> SetRelays(slot, 3, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 3, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
        	qfvi -> SetRelays(slot, 4, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 4, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);

        	// Connect channels 5-8
        	qfvi -> SetRelays(slot, 5, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 5, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
        	qfvi -> SetRelays(slot, 6, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 6, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
        	qfvi -> SetRelays(slot, 7, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 7, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
        	qfvi -> SetRelays(slot, 8, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
        	qfvi -> SetRelays(slot, 8, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);

        	Channels58ConnectedToCalBus = true;
        }
        // calculate the load channels
    
        if (channel == 1)
        {
          load_channel1 = 2;
          load_channel2 = 3;
          load_channel3 = 4;
        }
    
        else if (channel == 2)
        {
          load_channel1 = 3;
          load_channel2 = 4;
          load_channel3 = 1;
        }
    
        else if (channel == 3)
        {
          load_channel1 = 4;
          load_channel2 = 1;
          load_channel3 = 2;
        }
    
        else if (channel == 4)
        {
          load_channel1 = 1;
          load_channel2 = 2;
          load_channel3 = 3;
        }
        else if (channel == 5)
        {
          load_channel1 = 6;
          load_channel2 = 7;
          load_channel3 = 8;
        }
    
        else if (channel == 6)
        {
          load_channel1 = 7;
          load_channel2 = 8;
          load_channel3 = 5;
        }

        else if (channel == 7)
        {
          load_channel1 = 8;
          load_channel2 = 5;
          load_channel3 = 6;
        }

        else if (channel == 8)
        {
          load_channel1 = 5;
          load_channel2 = 6;
          load_channel3 = 7;
        }

        else
          break;
    
        qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
        qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
        qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
        qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
    
		if (EnableStatusData)
          {
                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);

                sprintf(display_msg, "Inital State");
                DisplayStatusData(0, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);
          }

        //************************************/
        //*                                  */
        //*        Test 1 FV +55V at +5.0A     */
        //*                                  */
        //************************************/
        // Test 1 FV +55V at +5.0A
    
        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 5.0, -5.0, 5.0);
        qfvi -> SetVClamps(slot, load_channel1, 56.0, -1.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel2, 56.0, -1.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel3, 56.0, -1.0, 56.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set power rails
    
        qfvi -> SetPowerRails(slot, load_channel1, -1.0, 55.0);
        qfvi -> SetPowerRails(slot, load_channel2, -1.0, 55.0);
        qfvi -> SetPowerRails(slot, load_channel3, -1.0, 55.0);
        qfvi -> SetPowerRails(slot, channel,       -1.0, 55.0);
        qfvi -> WaitForRailsReady(slot, load_channel1);
        qfvi -> WaitForRailsReady(slot, load_channel2);
        qfvi -> WaitForRailsReady(slot, load_channel3);
        qfvi -> WaitForRailsReady(slot, channel);
    
        // set the test channel voltage to 55 volts and the load channel currents to -1.67 A
        // this should draw +5.01A from the test channel
    
        qfvi -> SetCurrent(slot,   load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot,   load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot,   load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot,   channel, 55.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FINeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FINeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FINeg1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20) + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 5);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, -1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, -1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, -1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-3);
          StiIDriver::EndSequenceRecording();
    
          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = 55.0;
          measured_current = 5.0;
        }
    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(0, msg, measured_voltage, 52.36, 57.64, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(1000, msg, measured_current, 4.76, 5.24, U_A, "", slot, channel);

		if (EnableStatusData)
          {
                sprintf(display_msg, "+55V at +5.0A");
                DisplayStatusData(1000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }
    
        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        if (RESET_PUSHED())
            break;


 		//************************************/
        //*                                  */
        //*        Test 2 FV +55V at -5.0A     */
        //*                                  */
        //************************************/
        // Test 2 FV +55V at -5.0A
    
        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 5.0, -5.0, 5.0);
        qfvi -> SetVClamps(slot, load_channel1, 56.0, -1.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel2, 56.0, -1.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel3, 56.0, -1.0, 56.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set the test channel voltage to 55 volts and the load channel currents to +1.67 A
        // this should draw -5.01A from the test channel
    
        qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot, channel, 55.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FIPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FIPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FIPos1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20)       + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 5);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            tester->SequenceWait(80.0e-3);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, 1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(80.0e-3);
            qfvi -> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-6);
          StiIDriver::EndSequenceRecording();

          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = 55.0;
          measured_current = -5.0;
        }

    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(2000, msg, measured_voltage, 52.36, 57.64, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(3000, msg, measured_current, -5.24, -4.76, U_A, "", slot, channel);
    
		if (EnableStatusData)
          {
                sprintf(display_msg, "+55V at -5.0A");
                DisplayStatusData(3000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }

        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    

		if (RESET_PUSHED())
            break;

        //************************************/
        //*                                  */
        //*        Test 3 FV +60V at 2.5A     */
        //*                                  */
        //************************************/
        // Test 3 FV +60V at 2.5A
    
        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 		 2.5, -2.5, 2.5);
        qfvi -> SetVClamps(slot, load_channel1, 60.0, -1.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel2, 60.0, -1.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel3, 60.0, -1.0, 60.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set power rails
    
        qfvi -> SetPowerRails(slot, load_channel1, -1.0, 60.0);
        qfvi -> SetPowerRails(slot, load_channel2, -1.0, 60.0);
        qfvi -> SetPowerRails(slot, load_channel3, -1.0, 60.0);
        qfvi -> SetPowerRails(slot, channel,       -1.0, 60.0);
        qfvi -> WaitForRailsReady(slot, load_channel1);
        qfvi -> WaitForRailsReady(slot, load_channel2);
        qfvi -> WaitForRailsReady(slot, load_channel3);
        qfvi -> WaitForRailsReady(slot, channel);
    
        // set the test channel voltage to 60 volts and the load channel currents to -(1.67 / 2) A
        // this should draw -5.01 / 2 A from the test channel
    
        qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot, channel, 60.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FIHalfNeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FIHalfNeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FIHalfNeg1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20)       + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 5);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, -(1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, -(1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, -(1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-6);
          StiIDriver::EndSequenceRecording();

          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = 60.0;
          measured_current =  2.5;
        }
    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(4000, msg, measured_voltage, 57.12, 62.88, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(5000, msg, measured_current, 2.38, 2.62, U_A, "", slot, channel);
    
		if (EnableStatusData)
          {
                sprintf(display_msg, "+60V at +2.5A");
                DisplayStatusData(5000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }

        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        if (RESET_PUSHED())
            break;

        //************************************/
        //*                                  */
        //*        Test 4 FV +60V at -2.5A     */
        //*                                  */
        //************************************/
        // Test 4 FV +60V at -2.5A

        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 		 2.5, -2.5, 2.5);
        qfvi -> SetVClamps(slot, load_channel1, 60.0, -1.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel2, 60.0, -1.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel3, 60.0, -1.0, 60.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set the test channel voltage to 60 volts and the load channel currents to +(1.67 / 2) A
        // this should draw -(5.01 / 2) A from the test channel
    
        qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot, channel, 60.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FIHalfPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FIHalfPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FIHalfPos1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20)       + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 5);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, (1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, (1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, (1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-6);
          StiIDriver::EndSequenceRecording();

          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = 60.0;
          measured_current = -2.5;
        }
    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(6000, msg, measured_voltage, 57.12, 62.88, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(7000, msg, measured_current, -2.62, -2.38, U_A, "", slot, channel);
    
		if (EnableStatusData)
          {
                sprintf(display_msg, "+60V at -2.5A");
                DisplayStatusData(7000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }

        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        if (RESET_PUSHED())
            break;

        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // shut down power rails
    
        qfvi -> SetPowerRails(slot, load_channel1, -2.5, 2.5);
        qfvi -> SetPowerRails(slot, load_channel2, -2.5, 2.5);
        qfvi -> SetPowerRails(slot, load_channel3, -2.5, 2.5);
        qfvi -> SetPowerRails(slot, channel,       -2.5, 2.5);
        qfvi -> WaitForRailsReady(slot, load_channel1);
        qfvi -> WaitForRailsReady(slot, load_channel2);
        qfvi -> WaitForRailsReady(slot, load_channel3);
        qfvi -> WaitForRailsReady(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        if (RESET_PUSHED())
            break;

        //************************************/
        //*                                  */
        //*        Test 5 FV -60V at +2.5A     */
        //*                                  */
        //************************************/
        // Test 5 FV -60V at +2.5A
    
        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 		 2.5, -2.5, 2.5);
        qfvi -> SetVClamps(slot, load_channel1, 1.0, -60.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel2, 1.0, -60.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel3, 1.0, -60.0, 60.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set power rails
    
        qfvi -> SetPowerRails(slot, load_channel1, -60.0, 1.0);
        qfvi -> SetPowerRails(slot, load_channel2, -60.0, 1.0);
        qfvi -> SetPowerRails(slot, load_channel3, -60.0, 1.0);
        qfvi -> SetPowerRails(slot, channel,       -60.0, 1.0);
        qfvi -> WaitForRailsReady(slot, load_channel1);
        qfvi -> WaitForRailsReady(slot, load_channel2);
        qfvi -> WaitForRailsReady(slot, load_channel3);
        qfvi -> WaitForRailsReady(slot, channel);
    
        // set the test channel voltage to -60 volts and the load channel currents to -(1.67 / 2) A
        // this should draw +2.6A from the test channel
    
        qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot, channel, -60.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FIHalfNeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FIHalfNeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FIHalfNeg1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20)       + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 5);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, -(1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, -(1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, -(1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-6);
          StiIDriver::EndSequenceRecording();

          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = -60.0;
          measured_current = 2.5;
        }
    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(8000, msg, measured_voltage, -62.88, -57.12, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(9000, msg, measured_current,  2.38,  2.62, U_A, "", slot, channel);
    
		if (EnableStatusData)
          {
                sprintf(display_msg, "-60V at +2.5A");
                DisplayStatusData(9000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }

        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        if (RESET_PUSHED())
            break;

        //************************************/
        //*                                  */
        //*        Test 6 FV -60V at -2.5A  */
        //*                                  */
        //************************************/
        // Test 6 FV -60V at -2.5A
    
        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 		 2.5, -2.5, 2.5);
        qfvi -> SetVClamps(slot, load_channel1, 1.0, -60.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel2, 1.0, -60.0, 60.0);
        qfvi -> SetVClamps(slot, load_channel3, 1.0, -60.0, 60.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set the test channel voltage to -60 volts and the load channel currents to (1.67 / 2) A
        // this should draw -2.5A from the test channel
    
        qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot, channel, -60.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FIHalfPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FIHalfPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FIHalfPos1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20)       + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 6);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, (1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, (1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, (1.67 / 2), 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-6);
          StiIDriver::EndSequenceRecording();

          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = -60.0;
          measured_current = -2.5;
        }
    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(10000, msg, measured_voltage, -62.88, -57.12, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(11000, msg, measured_current, -2.62, -2.38, U_A, "", slot, channel);
    
		if (EnableStatusData)
          {
                sprintf(display_msg, "-60V at -2.5A");
                DisplayStatusData(11000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }

        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        if (RESET_PUSHED())
            break;

        //************************************/
        //*                                  */
        //*        Test 7 FV -55V at +5.0A   */
        //*                                  */
        //************************************/
        // Test 7 FV -55V at +5.0A
    
        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 		5.0, -5.0,  5.0);
        qfvi -> SetVClamps(slot, load_channel1, 1.0, -56.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel2, 1.0, -56.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel3, 1.0, -56.0, 56.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set power rails
    
        qfvi -> SetPowerRails(slot, load_channel1, -55.0, 1.0);
        qfvi -> SetPowerRails(slot, load_channel2, -55.0, 1.0);
        qfvi -> SetPowerRails(slot, load_channel3, -55.0, 1.0);
        qfvi -> SetPowerRails(slot, channel,       -55.0, 1.0);
        qfvi -> WaitForRailsReady(slot, load_channel1);
        qfvi -> WaitForRailsReady(slot, load_channel2);
        qfvi -> WaitForRailsReady(slot, load_channel3);
        qfvi -> WaitForRailsReady(slot, channel);
    
        // set the test channel voltage to -55 volts and the load channel currents to -1.67 A
        // this should draw +5.01A from the test channel
    
        qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot, channel, 	  -55.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FINeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FINeg1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FINeg1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20)       + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 5);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            tester->SequenceWait(80.0e-3);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, -1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, -1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, -1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(80.0e-3);
            qfvi -> SetVoltage(slot, channel, 	  0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-6);
          StiIDriver::EndSequenceRecording();

          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = -55.0;
          measured_current =  5.0;
        }
    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(12000, msg, measured_voltage, -57.64, -52.36, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(13000, msg, measured_current,  4.76,  5.24, U_A, "", slot, channel);
    
		if (EnableStatusData)
          {
                sprintf(display_msg, "-55V at +5.0A");
                DisplayStatusData(13000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }

        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        if (RESET_PUSHED())
            break;

        //************************************/
        //*                                  */
        //*        Test 8 FV -55V at -5.0A     */
        //*                                  */
        //************************************/
        // Test 8 FV -55V at -5.0A
    
        // set clamps and measure mode
    
        qfvi -> SetIClamps(slot, channel, 5.0, -5.0, 5.0);
        qfvi -> SetVClamps(slot, load_channel1, 1.0, -56.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel2, 1.0, -56.0, 56.0);
        qfvi -> SetVClamps(slot, load_channel3, 1.0, -56.0, 56.0);
        qfvi -> SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);
        qfvi -> SetMeasure(slot, load_channel1, QFVI_MODE_VOLTAGE, 60.0);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // set the test channel voltage to -55 volts and the load channel currents to +1.67 A
        // this should draw -5.01A from the test channel
    
        qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel1, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel2, 80000.0, 0.0);
        qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, load_channel3, 80000.0, 0.0);
        qfvi -> SetVoltage(slot, channel, -55.0, 60.0, QFVI_AMP_METER_COMP_OFF);
        qfvi -> SetBandWidth(slot, channel, 40000.0, 0.0);
        qfvi -> GateOn(slot, load_channel1);
        qfvi -> GateOn(slot, load_channel2);
        qfvi -> GateOn(slot, load_channel3);
        qfvi -> GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 80, slot);
    
        // set break point before gating on the load channels
    
    
        if (EVt_CONNECTED_TO_TESTER)
        {
          StiIDriver::ClearSequencer();
          StiIDriver::StartSequenceRecording("FullLoadTest");
          if (isFPVI) {
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FIPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FIPos1p67A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FIPos1p67A);
            tester->SequenceWait(300.0e-6);
            FULLLOAD::MeasureSetup(slot, channel, 5);
            SeqMakeMeasureTag (slot, ((channel-1) << 20)       + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 5);
            FULLLOAD::MeasureSetup(slot, load_channel1, 5);
            SeqMakeMeasureTag (slot, ((load_channel1-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_60V << 12) + 5);
            tester->SequenceWait(50.0e-6);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel1, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel2, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetCurrentIRng5A(slot, load_channel3, FULLLOAD::FIValEnum::FI0A);
            FULLLOAD::SetVoltage0V(slot, channel);
            FULLLOAD::GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            FULLLOAD::GateOff(slot, channel,       QFVI_GATEOFF_LOW_Z);
          }
          else {
            qfvi -> SetCurrent(slot, load_channel1, 1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 1.67, 5.0, QFVI_AMP_METER_COMP_OFF);
            tester->SequenceWait(300.0e-6);
            qfvi -> MeasureSetup(slot, channel, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            qfvi -> MeasureSetup(slot, load_channel1, QFVI_INTERNAL, 5, 0.000005, SYNCBUS_LINE_DISABLED, TRUE);
            tester->SequenceWait(50.0e-6);
            qfvi -> SetCurrent(slot, load_channel1, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel2, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetCurrent(slot, load_channel3, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
            qfvi -> GateOff(slot, load_channel1, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel2, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, load_channel3, QFVI_GATEOFF_HIGH_Z);
            qfvi -> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
          }
		  tester->SequenceWait(10.0e-6);
          StiIDriver::EndSequenceRecording();

          StiIDriver::StartSequence("FullLoadTest");
          StiIDriver::WaitForSequencer();
          StiIDriver::AbortSequence();
    
          qfvi -> ReadMeasured(slot, channel, &current_samples[0], 5);
          qfvi -> ReadMeasured(slot, load_channel1, &voltage_samples[0], 5);
          measured_current = average(&current_samples[0], 5);
          measured_voltage = average(&voltage_samples[0], 5);
        }
    
        else
        {
          measured_voltage = -55.0;
          measured_current =  -5.0;
        }
    
        snprintf(msg, sizeof(msg), "Forcing  Voltage");
		overall_result &= tester->DLog(14000, msg, measured_voltage, -57.64, -52.36, U_V, "", slot, channel);

        snprintf(msg, sizeof(msg), "Sourcing Current");
		overall_result &= tester->DLog(15000, msg, measured_current,  -5.24,  -4.76, U_A, "", slot, channel);
    
		if (EnableStatusData)
          {
                sprintf(display_msg, "-55V at -5.0A");
                DisplayStatusData(15000, display_msg, slot, channel, load_channel1, load_channel2, load_channel3);

                qfvi->ClearClampAlarms( slot, channel);
                qfvi->ClearGateAlarms( slot, channel);
                qfvi->ClearClampAlarms( slot, load_channel1);
                qfvi->ClearGateAlarms( slot, load_channel1);
                qfvi->ClearClampAlarms( slot, load_channel2);
                qfvi->ClearGateAlarms( slot, load_channel2);
                qfvi->ClearClampAlarms( slot, load_channel3);
                qfvi->ClearGateAlarms( slot, load_channel3);
          }

        // Wait and ensure hardware cooled down before starting next test
	qfvi->WaitWithSlotWrite(1000 * 100, slot);
    
        qfvi -> WaitForPulseReady(slot, channel);
        qfvi -> WaitForPulseReady(slot, load_channel1);
        qfvi -> WaitForPulseReady(slot, load_channel2);
        qfvi -> WaitForPulseReady(slot, load_channel3);
    
        // shut down power rails
    
        qfvi -> SetPowerRails(slot, load_channel1, -2.5, 2.5);
        qfvi -> WaitForRailsReady(slot, load_channel1);
        qfvi -> SetPowerRails(slot, load_channel2, -2.5, 2.5);
        qfvi -> WaitForRailsReady(slot, load_channel2);
        qfvi -> SetPowerRails(slot, load_channel3, -2.5, 2.5);
        qfvi -> WaitForRailsReady(slot, load_channel3);
        qfvi -> SetPowerRails(slot, channel, -2.5, 2.5);
        qfvi -> WaitForRailsReady(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 100, slot);

  }  // channel

  qfvi -> WaitForPulseReady(slot, --channel);
  qfvi -> WaitForPulseReady(slot, load_channel1);
  qfvi -> WaitForPulseReady(slot, load_channel2);
  qfvi -> WaitForPulseReady(slot, load_channel3);

  // shut down power rails

  qfvi -> SetPowerRails(slot, load_channel1, -2.5, 2.5);
  qfvi -> WaitForRailsReady(slot, load_channel1);
  qfvi -> SetPowerRails(slot, load_channel2, -2.5, 2.5);
  qfvi -> WaitForRailsReady(slot, load_channel2);
  qfvi -> SetPowerRails(slot, load_channel3, -2.5, 2.5);
  qfvi -> WaitForRailsReady(slot, load_channel3);
  qfvi -> SetPowerRails(slot, channel, -2.5, 2.5);
  qfvi -> WaitForRailsReady(slot, channel);

  // disconnect the channels from the CAL bus

  for ( channel = StartChannel ; channel <= EndChannel ; channel++)
  {
		qfvi-> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
  }
	qfvi->WaitWithSlotWrite(1000 * 25, slot);

  if (!Channels58ConnectedToCalBus)
  {
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 2, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 2, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 3, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 3, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 4, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 4, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
  }
  else
  {
	  qfvi -> SetRelays(slot, 5, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 5, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 6, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 6, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 7, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 7, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	  qfvi -> SetRelays(slot, 8, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
	  qfvi -> SetRelays(slot, 8, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
  }
	qfvi->WaitWithSlotWrite(1000 * 25, slot);

  // disconnect LF from GND
  if (!g_sysPhx)
	  qfvi -> SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND);  //K1
	qfvi->WaitWithSlotWrite(1000 * 25, slot);

  // Initialize board

  qfvi -> BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * 20, slot);
	return overall_result ? CCV_PASSED : CCV_FAILED;
}  // FullLoadTest(UINT Slot)*/

double average(double *data, int count)
{
  double average;
  int c1;

  average = 0;
  c1 = 0;

  do
  {
    average += *data++;
    c1++;
  } while (c1 != count);

  average /= count;
  return average;
}

void DisplayStatusData(int startTestID, char *display_msg, int slot, int channel, int load_channel1, int load_channel2, int load_channel3)
{

  double duty_cycle_sample[9];
  int Clamp_Alarm_state[9];
  int Gate_Alarm_state[9];
  char msg[256];

  /* Test Channel */
  Clamp_Alarm_state[channel] = qfvi->ClampAlarms( slot, channel);
  snprintf(msg, sizeof(msg), "Clamp Alarm  %s", display_msg);
	tester->DLog(startTestID + 100, msg, float(Clamp_Alarm_state[channel]),
			float(Clamp_Alarm_state[channel]),
			float(Clamp_Alarm_state[channel]),
			U_INT, "", slot, channel);

  Gate_Alarm_state[channel] = qfvi->GateAlarms( slot, channel);
  snprintf(msg, sizeof(msg), "Gate  Alarm  %s", display_msg);
	tester->DLog(startTestID + 200, msg, float(Gate_Alarm_state[channel]),
			float(Gate_Alarm_state[channel]),
			float(Gate_Alarm_state[channel]),
			U_INT, "", slot, channel);

  duty_cycle_sample[channel] = qfvi-> ReadDutyCycleCredit(slot, channel);
  snprintf(msg, sizeof(msg), "Credit Check %s", display_msg);
	tester->DLog(startTestID + 300, msg, duty_cycle_sample[channel]*100.0,
			-0.5,
			100.0,
			U_INT, " in percent", slot, channel);

  /* Load Channel 1 */
  Clamp_Alarm_state[load_channel1] = qfvi->ClampAlarms( slot, load_channel1);
  snprintf(msg, sizeof(msg), "Load Chan %d Clamp Alarm  %s", load_channel1, display_msg);
	tester->DLog(startTestID + 100 + load_channel1, msg, float(Clamp_Alarm_state[load_channel1]),
			float(Clamp_Alarm_state[load_channel1]),
			float(Clamp_Alarm_state[load_channel1]),
			U_INT, "", slot, channel);

  Gate_Alarm_state[load_channel1] = qfvi->GateAlarms( slot, load_channel1);
  snprintf(msg, sizeof(msg), "Load Chan %d Gate  Alarm  %s", load_channel1, display_msg);
	tester->DLog(startTestID + 200 + load_channel1, msg, float(Gate_Alarm_state[load_channel1]),
			float(Gate_Alarm_state[load_channel1]),
			float(Gate_Alarm_state[load_channel1]),
			U_INT, "", slot, channel);

  duty_cycle_sample[load_channel1] = qfvi-> ReadDutyCycleCredit(slot, load_channel1);
  snprintf(msg, sizeof(msg), "Load Chan %d Credit Check %s", load_channel1, display_msg);
	tester->DLog(startTestID + 300 + load_channel1, msg, duty_cycle_sample[load_channel1]*100.0,
			0.0,
			100.0,
			U_INT, " in percent", slot, channel);


  /* Load Channel 2 */
  Clamp_Alarm_state[load_channel2] = qfvi->ClampAlarms( slot, load_channel2);
  snprintf(msg, sizeof(msg), "Load Chan %d Clamp Alarm  %s", load_channel2, display_msg);
	tester->DLog(startTestID + 100 + load_channel2, msg, float(Clamp_Alarm_state[load_channel2]),
			float(Clamp_Alarm_state[load_channel2]),
			float(Clamp_Alarm_state[load_channel2]),
			U_INT, "", slot, channel);

  Gate_Alarm_state[load_channel2] = qfvi->GateAlarms( slot, load_channel2);
  snprintf(msg, sizeof(msg), "Load Chan %d Gate  Alarm  %s", load_channel2, display_msg);
	tester->DLog(startTestID + 200 + load_channel2, msg, float(Gate_Alarm_state[load_channel2]),
			float(Gate_Alarm_state[load_channel2]),
			float(Gate_Alarm_state[load_channel2]),
			U_INT, "", slot, channel);

  duty_cycle_sample[load_channel2] = qfvi-> ReadDutyCycleCredit(slot, load_channel2);
  snprintf(msg, sizeof(msg), "Load Chan %d Credit Check %s", load_channel2, display_msg);
	tester->DLog(startTestID + 300 + load_channel2, msg, duty_cycle_sample[load_channel2]*100.0,
			0.0,
			100.0,
			U_INT, " in percent", slot, channel);

  /* Load Channel 3 */
  Clamp_Alarm_state[load_channel3] = qfvi->ClampAlarms( slot, load_channel3);
  snprintf(msg, sizeof(msg), "Load Chan %d Clamp Alarm  %s", load_channel3, display_msg);
	tester->DLog(startTestID + 100 + load_channel3, msg, float(Clamp_Alarm_state[load_channel3]),
			float(Clamp_Alarm_state[load_channel3]),
			float(Clamp_Alarm_state[load_channel3]),
			U_INT, "", slot, channel);

  Gate_Alarm_state[load_channel3] = qfvi->GateAlarms( slot, load_channel3);
  snprintf(msg, sizeof(msg), "Load Chan %d Gate  Alarm  %s", load_channel3, display_msg);
	tester->DLog(startTestID + 200 + load_channel3, msg, float(Gate_Alarm_state[load_channel3]),
			float(Gate_Alarm_state[load_channel3]),
			float(Gate_Alarm_state[load_channel3]),
			U_INT, "", slot, channel);

  duty_cycle_sample[load_channel3] = qfvi-> ReadDutyCycleCredit(slot, load_channel3);
  snprintf(msg, sizeof(msg), "Load Chan %d Credit Check %s", load_channel3, display_msg);
	tester->DLog(startTestID + 300 + load_channel3, msg, duty_cycle_sample[load_channel3]*100.0,
			0.0,
			100.0,
			U_INT, " in percent", slot, channel);


}

