//******************************************************************************
//
//  Module : CalRelayDVMTest.cxx
//  Purpose: Source file for CalRelayDVMTest
//
// Revision History:
//   20110707   SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//      test_method to testscape refactor
//   20110628 SPR 134812 Armen Khachatryan 
//      Qfvi convert from DiagCriteria to tester->DLog
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCkGlobal.h"
#include "QfviCk.h"
#include "DcvMeter.h"
#include "DcvPmu.h"

extern bool g_sysPhx;
// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  NumberPoints = 1;
static int  GuardBand = 0;
static bool Enable_CalRelayDVM_Test = true;

void loadCalRelayDVMTestParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if(tester->GParmExists("EndChannel")){
		EndChannel = tester->GetGParmInt("EndChannel");
	}
	if(tester->GParmExists("NumberPoints")){
		NumberPoints = tester->GetGParmInt("NumberPoints");
	}
	if(tester->GParmExists("GuardBand")){
		GuardBand = tester->GetGParmInt("GuardBand");
	}
	if(tester->GParmExists("Enable_CalRelayDVM_Test")){
		Enable_CalRelayDVM_Test = tester->GetGParmBool("Enable_CalRelayDVM_Test");
	}
}

bool QfviCalRelayDVMTest(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand);

//------------------------------------------------------------------------------
CCV_STATE CalRelayDVMTest( UINT Slot )
{
  loadCalRelayDVMTestParams();

  tester->DLogTestTitle("qfvi_ck: Cal_Relay_DVM_Test");

  if (!Enable_CalRelayDVM_Test) {
    return CCV_NOT_RUN;
  }
  // SPR 136303 - Test is not complete, and contains "Trick" code which needs to be fixed before releasing
  bool overall_result = false;

  tester->DlogFailMessage(-1/*no slot*/, -1/*no channel*/, 0, "Cal Relay DVM Test", "Not Implemented");
#if 0 
      overall_result = QfviCalRelayDVMTest(Slot, StartChannel, EndChannel, NumberPoints, GuardBand);
#endif /* 0 */

  return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // CalRelayDVMTest(UINT Slot)*/

//---------------------------------------------------------------------
// QfviCalRelayDVMTest
//---------------------------------------------------------------------

bool QfviCalRelayDVMTest(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand)
{
//  int channel = slot * QTMU_TOTAL_INPUTS_PER_BOARD + 1;
  int channel = 1;
  double vmax;
  double forceV;
  double vrail_pos;
  double vrail_neg;
  double GuardBandMax = (100.0 + (double)GuardBand) / 100.0;
  double GuardBandMin = (100.0 - (double)GuardBand) / 100.0;

  int g_meterInitialized = 0;
  DcvMeter::Measure_Range dvm_range;
  double dvm_resolution;

  int m_time = 150; 
  
  double DVMmeasureV = 0.0;
  double measureV = 0.0;
  char msg[256];

  bool overall_result = true;

  UINT sbaSlot = SbaSlotForCageSlot(slot);

  StiSba *sba = NULL;
  if (!g_sysPhx)
  {
	  sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
	  // Initialize SBA board
	  sba->BoardInit(sbaSlot);
  }
  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);  
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    // Initialize DVM  ---This code will later be mover to QFVI_INT
  if (g_dcv_meter->meter_reset() == true)
  { 
      g_meterInitialized =(g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
  }
  else
      g_meterInitialized = 0;



	//connect cal bus to DVM on SBA/Thctl board
	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
	g_dcv_meter->ConnectDVMVoltage(slot, false); // using opto Connect of force Hi and Low
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

  // Set DVM Range and resolution
  dvm_range = DcvMeter::DCVM_10_V;
  dvm_resolution = 0.0001;

  /* connect the SBA HF to LF and LF to GND via the CAL bus. */
  if (g_sysPhx)
  {
	  g_pmu->close_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
  }
  else
  {
	  sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
	  sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K3
	  sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14
  }


  /********************************************************/
  /* NOTE: Hanging a scope on LF will make tests fail. I beleive it's due to creating a ground loop. Need to look into test*/
  /********************************************************/

  for (channel = StartChannel ; channel <= EndChannel ; channel++)
    {

        // Set Compensation  <---- Need to be corrected later
        qfvi-> SetCompensationParams(slot, channel, 0.0,0.0, 0.0);
        qfvi-> SetCompensation(slot, channel, 0.0);

        // Set Clamps
        qfvi-> SetIClamps(slot, channel, 100.0e-6, -100.0e-6, (IrngeMax[QFVI_IRNGE_500UA]));
        qfvi-> SetVClamps(slot, channel, 25.0, -25.0, (VrngeMax[QFVI_VRNGE_60V]));


                 forceV = 2.0;
                 vmax = 2.5;

                //Set The Rail Supples
                if (forceV > 25.0) 
                    {
                        vrail_pos = forceV;
                        vrail_neg = -9.0;
                }
                else{
                        //vrail_pos = forceV;
                        //vrail_neg = -forceV;
                        vrail_pos = 25.0;
                        vrail_neg = -25.0;
                }

                qfvi-> SetPowerRails(slot, channel, vrail_neg, vrail_pos);

                forceV = 2.0;

                //**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
                qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
                qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);

                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        qfvi->Measure(slot, channel, &measureV, 1, 10e-6);
                }
                else
                        measureV = forceV;

                snprintf(msg, sizeof(msg), "Force V Measure V via QFVI");

                overall_result &= tester->DLog(0, msg, measureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);

                forceV = 0.0;

                if (EVt_CONNECTED_TO_TESTER)
                {
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, dvm_range, DcvMeter::DCVM_FAST_RATE, dvm_resolution);
						qfvi->WaitWithSlotWrite(1000 * 10, slot);
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                }
                else
                        DVMmeasureV = forceV;

                snprintf(msg, sizeof(msg), "Force V on QFVI & MeasureV on DVM via CAL Bus Relays OPEN");

                overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);


                qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                /* Test CAL_HIGH and CAL_LOW Relays K6 & K7 */
                if ((channel == 1)) 
                    {

                    /* Test QFVI CAL HI and CAL_LO relay with QFVI GND referenced on the SBA by measuring via the DVM */
                    qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_GND_COMM);//  GND to COMM
                    qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
                    qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
                    qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7

                    qfvi-> GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    forceV = 2.0;

                    if (EVt_CONNECTED_TO_TESTER)
                    {
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                    }
                    else
                            DVMmeasureV = forceV;

                    snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HIGH & LOW Relays CLOSED");

                    overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                                   GuardBandMin * (forceV - 0.5),
                                                   GuardBandMax * (forceV + 0.5),
                                                   U_V, "", slot, channel);

                    qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);


                    /* Test QFVI CAL HIGH and CAL_LOW opened relays with QFVI GND referenced on the SBA by measuring via the DVM */
                    qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7

                    qfvi-> GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    forceV = 0.0;

                    if (EVt_CONNECTED_TO_TESTER)
                    {
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                    }
                    else
                            DVMmeasureV = forceV;

                    snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HIGH & CAL LOW Relays OPEN");

                    overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                                   GuardBandMin * (forceV - 0.5),
                                                   GuardBandMax * (forceV + 0.5),
                                                   U_V, "", slot, channel);

                    qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);
					//	qfvi->WaitWithSlotWrite(1000 * int(forceV)*70, slot);

                    /* Test QFVI CAL HIGH and CAL_LOW Closed relays with QFVI GND referenced on the SBA by measuring via the DVM */
                    qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7

                    qfvi-> GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    forceV = 2.0;

                    if (EVt_CONNECTED_TO_TESTER)
                    {
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                    }
                    else
                            DVMmeasureV = forceV;

                    snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HIGH & LOW Relays CLOSED");

                    overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                                   GuardBandMin * (forceV - 0.5),
                                                   GuardBandMax * (forceV + 0.5),
                                                   U_V, "", slot, channel);

                    qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                   /* Test QFVI CAL HIGH and CAL_LOW Closed relays with QFVI LOW to GND Relay closed, SBA CAL_LO OPEN and GND referenced on the SBA by measuring via the DVM */
                    if (g_sysPhx)
                    {
                    	// TODO: needs find a method to disconnect CAL_LOW from the channel force_LOW for THCTL
                    }
                    else
                    	sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K3
                    qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 & K7
                    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
                    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0300);

                    qfvi-> GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    forceV = 2.0;

                    if (EVt_CONNECTED_TO_TESTER)
                    {
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                    }
                    else
                            DVMmeasureV = forceV;

                    snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HIGH & LOW Relays CLOSED & CAL_LOW_GND CLOSED");

                    overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                                   GuardBandMin * (forceV - 0.5),
                                                   GuardBandMax * (forceV + 0.5),
                                                   U_V, "", slot, channel);

                    qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    /* Test QFVI CAL HIGH and CAL_LOW Closed relays with QFVI LOW to GND Relay open, SBA CAL_LO OPEN and GND referenced on the SBA by measuring via the DVM */
                    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
                    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0200);

                    qfvi-> GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    forceV = 0.0;

                    if (EVt_CONNECTED_TO_TESTER)
                        {
                            /* Trick the meter*/
                            g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1000_V, DcvMeter::DCVM_FAST_RATE, 0.001);
							qfvi->WaitWithSlotWrite(1000 * 10, slot);
                            g_dcv_meter->make_meter_measurement(DVMmeasureV);
							qfvi->WaitWithSlotWrite(1000 * 500, slot);
                            g_dcv_meter->make_meter_measurement(DVMmeasureV);
							qfvi->WaitWithSlotWrite(1000 * 10, slot);
                            g_dcv_meter->make_meter_measurement(DVMmeasureV);
                            /*g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, dvm_range, DcvMeter::DCVM_FAST_RATE, dvm_resolution);
							qfvi->WaitWithSlotWrite(1000 * 10, slot);
                            g_dcv_meter->make_meter_measurement(DVMmeasureV);*/
                         }
                    else
                            DVMmeasureV = forceV;

                    snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HIGH & LOW Relays CLOSED & CAL_LOW_GND OPEN");

                    overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                                   GuardBandMin * (forceV - 0.5),
                                                   GuardBandMax * (forceV + 0.5),
                                                   U_V, "", slot, channel);

                    qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    /* Test QFVI CAL HIGH and CAL_LOW Closed relays with QFVI LOW to GND Relay closed, SBA CAL_LO OPEN and GND referenced on the SBA by measuring via the DVM */
                    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1
                    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0300);

                    qfvi-> GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    forceV = 2.0;

                    if (EVt_CONNECTED_TO_TESTER)
                    {
                        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, dvm_range, DcvMeter::DCVM_FAST_RATE, dvm_resolution);
					qfvi->WaitWithSlotWrite(1000 * 10, slot);
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                    }
                    else
                            DVMmeasureV = forceV;

                    snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HIGH & LOW Relays CLOSED & CAL_LOW_GND CLOSED");

                    overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                                   GuardBandMin * (forceV - 0.5),
                                                   GuardBandMax * (forceV + 0.5),
                                                   U_V, "", slot, channel);

                    qfvi-> GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                    if (!g_sysPhx)
                    	sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K3
                    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1
                    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0200);


                } // end if ((channel == 1)) 

                /* Test QFVI CAL HI and CAL_LO relay with QFVI GND referenced on the SBA by measuring via the DVM */
                qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_GND_COMM);// Disconnect LF to GND
                qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
                qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                forceV = 2.0;

                if (EVt_CONNECTED_TO_TESTER)
                {
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                }
                else
                        DVMmeasureV = forceV;

                snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HI & LO Relays CLOSED");

                overall_result &= tester->DLog(10000, msg, DVMmeasureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);


                /* Test QFVI CAL HI open and CAL_LO  closed relays with QFVI GND referenced on the SBA by measuring via the DVM */
                qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27

                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                forceV = 0.0;

                if (EVt_CONNECTED_TO_TESTER)
                {
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                }
                else
                        DVMmeasureV = forceV;

                snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HI OPEN & CAL LO Relay CLOSED");

                overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                /* Test QFVI CAL HI and CAL_LO relay with QFVI GND referenced on the SBA by measuring via the DVM */
                qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27

                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                forceV = 2.0;

                if (EVt_CONNECTED_TO_TESTER)
                    {
                        g_dcv_meter->make_meter_measurement(DVMmeasureV);
                }
                else
                        DVMmeasureV = forceV;

                snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HI & LO Relays CLOSED");

                overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                /* Test QFVI CAL HI closed and CAL_LO  opened relays with QFVI GND referenced on the SBA by measuring via the DVM */
                qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                forceV = 0.0;

                if (EVt_CONNECTED_TO_TESTER)
                {
                    /* Trick the meter*/
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_1000_V, DcvMeter::DCVM_FAST_RATE, 0.001);
					qfvi->WaitWithSlotWrite(1000 * 10, slot);
                    g_dcv_meter->make_meter_measurement(DVMmeasureV);
					qfvi->WaitWithSlotWrite(1000 * 500, slot);
                    g_dcv_meter->make_meter_measurement(DVMmeasureV);
					qfvi->WaitWithSlotWrite(1000 * 10, slot);
                    g_dcv_meter->make_meter_measurement(DVMmeasureV);
                }
                else
                        DVMmeasureV = forceV;

                snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HI CLOSED & CAL LO Relay OPEN");

                overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                /* Test QFVI CAL HI and CAL_LO relay with QFVI GND referenced on the SBA by measuring via the DVM */
                qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                forceV = 2.0;

                if (EVt_CONNECTED_TO_TESTER)
                {
                    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, dvm_range, DcvMeter::DCVM_FAST_RATE, dvm_resolution);
					qfvi->WaitWithSlotWrite(1000 * 10, slot);
                    g_dcv_meter->make_meter_measurement(DVMmeasureV);
                }
                else
                        DVMmeasureV = forceV;

                snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HI & LO Relays CLOSED");

                overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);


                /* Test QFVI CAL HI and CAL_LO opened relays with QFVI GND referenced on the SBA by measuring via the DVM */
                qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
                qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29

                qfvi-> GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                forceV = 0.0;

                if (EVt_CONNECTED_TO_TESTER)
                {
                    g_dcv_meter->make_meter_measurement(DVMmeasureV);
                }
                else
                        DVMmeasureV = forceV;

                snprintf(msg, sizeof(msg), "FV on QFVI & MV on DVM via CAL HI & CAL LO Relays OPEN");

                overall_result &= tester->DLog(AUTONUM, msg, DVMmeasureV,
                                               GuardBandMin * (forceV - 0.5),
                                               GuardBandMax * (forceV + 0.5),
                                               U_V, "", slot, channel);

                qfvi-> GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * m_time, slot);

                qfvi-> SetPowerRails(slot, channel, -10.0, 10.0); //Set rails to low voltage

  }//channel

  /* Disconnect the qfvi to the CAL bus. */
  qfvi->SetRelays(slot, (channel-1), QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 & K7

  /* disconnect the DVM. */
	g_dcv_meter->DisconnectDVM(slot);

  /* Disconnect the SBA HF to LF and LF to GND via the CAL bus. */
	  if (g_sysPhx)
	  {
		  g_pmu->open_relay_analog_bus_lo(slot,g_pmuChan1, 0x20000 );  // BLF_GND  K27
	  }
	  else
	  {
		  sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
		  sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K3
		  sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14
	  }



  // Initialize board
  qfvi-> BoardInit(slot);
  sba->BoardInit(sbaSlot);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

  return overall_result;
} // end QfviCalRelayDVMTest()

