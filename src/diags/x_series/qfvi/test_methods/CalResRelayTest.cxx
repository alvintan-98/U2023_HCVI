//******************************************************************************
//
//  Module : CalResRelayTest.cxx
//  Purpose: Source file for CalResRelayTest
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110706 SPR 135749 vkurkchi
//      test_method to testscape refactor
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCkGlobal.h"
#include "QfviCk.h"

#include "DcvPmu.h"
#include "DcvMeter.h"

// File global variables
static int  StartChannel = 1;
static int  EndChannel = 4;
static int  NumberPoints = 1;
static int  GuardBand = 0;
static bool Enable_CalResistorRelay_Test = true;

void loadCalResRelayTestParams()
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
	if(tester->GParmExists("Enable_CalResistorRelay_Test")){
		Enable_CalResistorRelay_Test = tester->GetGParmBool("Enable_CalResistorRelay_Test");
	}
}

bool QfviCalResRelayTest(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand);

//------------------------------------------------------------------------------
CCV_STATE CalResRelayTest( UINT Slot)
{
  loadCalResRelayTestParams();
  if (!Enable_CalResistorRelay_Test)
      return CCV_NOT_RUN;

  tester->DLogTestTitle("qfvi_ck: Cal_Resistor_Relay_Test");

  bool overall_result = QfviCalResRelayTest(Slot, StartChannel, EndChannel, NumberPoints, GuardBand);

  return overall_result ? CCV_PASSED : CCV_FAILED;
 
} // CalResRelayTest(UINT Slot)*/

//---------------------------------------------------------------------
// QfviCalResRelayTest
//---------------------------------------------------------------------

bool QfviCalResRelayTest(unsigned int slot, int StartChannel, int EndChannel,int NumberPoints, int GuardBand)
{
  double forceI;
  double GuardBandMax = (100.0 + (double)GuardBand) / 100.0;
  double GuardBandMin = (100.0 - (double)GuardBand) / 100.0;

  int g_meterInitialized = 0;

  int m_time = 20;
  
  double measureI = 0.0;

  double Vvalue = INVALID_FLOAT;
  double Ivalue = INVALID_FLOAT;
  double Ivalue2 = INVALID_FLOAT;
  double Rvalue = INVALID_FLOAT;
  double Vvalue_sum = 0;
  double Vvalue2_sum = 0;
  double Cal_R = 0.015; //Value of Cal Resistor
  int count = 0;
  int avg_count = 10;
  char msg[256];
  UINT pmuChan1 = g_pmu->get_pmu_info()->first_channel_num;

  bool overall_result = true;

//  UINT sbaSlot = SbaSlotForCageSlot(slot);

//  StiSba *sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
  StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

  // Initialize SBA board
//  sba->BoardInit(sbaSlot);

  // Initialize OVI/DVI board
  g_pmu->init(slot);

  // Initialize board
  qfvi-> BoardInit(slot);
    qfvi-> UseCalibrationBus(slot);  
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

  // Initialize DVM  ---This code will later be mover to QFVI_INT
  if (g_dcv_meter->meter_reset() == true)
  {
      g_meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
  }
  else
      g_meterInitialized = 0;


    /***** Using OVI, test QFVI Cal relays K4 and K5 Test *****/
    /* Connect Analog Bus to OVI and QFVI, force 500mA on Ovi and*/
    //int channel = 1;
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_OVI_CAL_FORCE);//K4 and K5 Connect Analog1 to Analog bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x00c0);

    //connect OVI[1] Force & Sense to Analog 1
    //ovi->ConnectAnalogBus(oviSlot,OVI_CHAN1,OVI_RELAY_CLOSE,OVI_RELAY_FORCE);
    g_pmu->close_relay_analog_bus_lo(slot, pmuChan1, 1);// Connecting to Ovi analog bus 1 - force

    forceI = 0.5;
    //ovi->SetCurrent (oviSlot, OVI_CHAN1, forceI, 1.60, -1.60, VI_RANGE_1A, VI_RANGE_16V, VI_BAND_DEFAULT);
    g_pmu->force(slot, pmuChan1, 1.6, 1.6 , forceI, forceI, DcvPmu::ForceCurrent);
    g_pmu->set_measure_mode_current(slot, pmuChan1, forceI);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Analog Bus Relays K4, K5 closed");
    overall_result &= tester->DLog(0, msg, measureI,
                                   GuardBandMin * (forceI * 0.90),
                                   GuardBandMax * (forceI * 1.1),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect Analog bus*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_OVI_CAL_FORCE);//K4 and K5 Analog bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0080);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    forceI = 0.0;

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Analog Bus Relays K4, K5 open");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI - 0.005),
                                   GuardBandMax * (forceI + 0.005),
                                   U_NULL, "", slot, 0/*channel*/);


    /**************************************************************/
    /***** Using OVI, test QFVI Cal relays K1, K2 and K3 Test *****/
    /**************************************************************/
    /* Connect Cal Bus to OVI and QFVI, force 500mA on Ovi */
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_CAL_SENSE);//K2 and K3 Connect to Cal bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x000c);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND);//K1 Connect to GND
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0300);

    /*Connect OVI to CAL Bus*/
    g_pmu->close_relay_cal_bus(slot, pmuChan1);

    forceI = 0.5;
    g_pmu->force(slot, pmuChan1, 1.6, 1.6, forceI, forceI, DcvPmu::ForceCurrent);
    g_pmu->set_measure_mode_current(slot, pmuChan1, forceI );

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K2 and K3 closed");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI * 0.90),
                                   GuardBandMax * (forceI * 1.1),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect CAL K1*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND);//K1 disconnect from GND
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0200);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    forceI = 0.0;

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relay K1 open");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI - 0.005),
                                   GuardBandMax * (forceI + 0.005),
                                   U_NULL, "", slot, 0/*channel*/);

     /* Connect CAL K1*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND);//K1 Connect to GND
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0300);

    forceI = 0.5;

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K2 and K3 closed");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI * 0.90),
                                   GuardBandMax * (forceI * 1.1),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect CAL K2 and K3*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_CAL_SENSE);//K2 and K3 Connect to Cal bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0008);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    forceI = 0.0;

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K2 and K3 open");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI - 0.005),
                                   GuardBandMax * (forceI + 0.005),
                                   U_NULL, "", slot, 0/*channel*/);

     /* Connect CAL K2 and K3*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_CAL_SENSE);//K2 and K3 Connect to Cal bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x000c);

    forceI = 0.5;

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K2 and K3 closed");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI * 0.90),
                                   GuardBandMax * (forceI * 1.1),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect CAL bus K!, K2, and K3 */
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_CAL_SENSE);//K2 and K3 disonnect from Cal bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0008);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND);//K1 disconnect from GND
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0200);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    forceI = 0.0;

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K2 and K3 open");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI - 0.005),
                                   GuardBandMax * (forceI + 0.005),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect OVI from CAL Bus*/
    g_pmu->open_relay_cal_bus(slot, pmuChan1);


    /**************************************************************/
    /***** Using OVI, test QFVI Cal relays K6, K7 and K8 Test *****/
    /**************************************************************/
    /* Connect Cal Bus to OVI and QFVI, force 500mA on Ovi and*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 and K7 Connect to Cal bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0003);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_CAL_CURRENT);//K8
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0030);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND);//K1 Connect to GND
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0300);

    /*Connect OVI to CAL Bus*/
    g_pmu->close_relay_cal_bus(slot, pmuChan1);

    forceI = 0.5;
    g_pmu->force(slot, pmuChan1, 1.6, 1.6, forceI, forceI , DcvPmu::ForceCurrent);
    g_pmu->set_measure_mode_current(slot, pmuChan1, forceI);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K6, K7, and K8 closed");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI * 0.90),
                                   GuardBandMax * (forceI * 1.1),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect K8*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_CAL_CURRENT);//K8
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0020);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    forceI = 0.0;

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relay K8 open");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI - 0.005),
                                   GuardBandMax * (forceI + 0.005),
                                   U_NULL, "", slot, 0/*channel*/);

     /* Connect CAL K8*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_CAL_CURRENT);//K8
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0030);

    forceI = 0.5;

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K6, K7, and K8 closed");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI * 0.90),
                                   GuardBandMax * (forceI * 1.1),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect CAL K6 and K7*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 and K7 Connect to Cal bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0002);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    forceI = 0.0;

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K6 and K7 open");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI - 0.005),
                                   GuardBandMax * (forceI + 0.005),
                                   U_NULL, "", slot, 0/*channel*/);

     /* Connect CAL K6 and K7*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER);//K6 and K7 Connect to Cal bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0003);

    forceI = 0.5;

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K6, K7, and K8 closed");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI * 0.90),
                                   GuardBandMax * (forceI * 1.1),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect CAL bus K!, K6, K7, and K8 */
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_METER);//K6 and K7
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0002);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_CAL_CURRENT);//K8
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0020);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND);//K1 to GND
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0200);

    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    forceI = 0.0;

    if (EVt_CONNECTED_TO_TESTER)
    {
           g_pmu->measure(slot, pmuChan1, &measureI);
    }
    else
    {
           measureI = forceI;
    }

    g_pmu->gate_off(slot, pmuChan1);

    snprintf(msg, sizeof(msg), "Cal Relays K1, K6, K7, and K8 open");
    overall_result &= tester->DLog(AUTONUM, msg, measureI,
                                   GuardBandMin * (forceI - 0.005),
                                   GuardBandMax * (forceI + 0.005),
                                   U_NULL, "", slot, 0/*channel*/);

    /* Disconnect OVI from CAL Bus*/
    g_pmu->open_relay_cal_bus(slot, pmuChan1);


    /***********************************/
    /***** CAL Resistor Value Test *****/
    /***********************************/
	//connect cal bus to DVM on SBA/Thctl board
	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
	g_dcv_meter->ConnectDVMVoltage(slot, false); // using opto Connect of force Hi and Low

    /* Connect the channel to the CAL bus*/
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_OVI_CAL_FORCE);//K4 and K5 Connect Analog1 to Analog bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x00c0);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_CAL_SENSE);//K2 and K3 Connect CAL to CAL bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x000c);

	//ovi->ConnectAnalogBus(oviSlot,OVI_CHAN1,OVI_RELAY_CLOSE,OVI_RELAY_FORCE);			//connect OVI[1] Force & Sense to Analog 1
    g_pmu->close_relay_analog_bus_lo(slot, pmuChan1, 1);// Connecting to Ovi analog bus 1 - force

    forceI = 1.0;
    g_pmu->force(slot, pmuChan1, 1.6, 1.6, forceI, 1.0, DcvPmu::ForceCurrent);
    g_pmu->set_measure_mode_current(slot, pmuChan1, 1.0);

	// *** CAUTION - DO NOT BREAK START set 1 Amp - maximum on-time 500mS @ 33% duty cycle per OVI Current Output Specification ***
    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_100_MILLI_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
        for (count = 0; count < avg_count; count++)
        {
            g_dcv_meter->make_meter_measurement(Vvalue);
            Vvalue_sum += Vvalue;
        }
        g_pmu->measure_average(slot, pmuChan1, avg_count, SAMPLE_PERIOD_MINIMUM, &Ivalue);
    }
    else
    {
           Ivalue = forceI;
           Vvalue_sum = 0.015 * double(avg_count);
    }

    g_pmu->gate_off(slot, pmuChan1);
	// *** DO NOT BREAK END ***

	// To cancel the affects of thermal emfs generated in the cal path, reverse current direction and combine results.
    forceI = -1.0;
    g_pmu->force(slot, pmuChan1, 1.6, 1.6, forceI, 1.0, DcvPmu::ForceCurrent);
    g_pmu->set_measure_mode_current(slot, pmuChan1, 1.0);

	// *** CAUTION - DO NOT BREAK START set 1 Amp - maximum on-time 500mS @ 33% duty cycle per OVI Current Output Specification ***
    g_pmu->gate_on(slot, pmuChan1);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

    if (EVt_CONNECTED_TO_TESTER)
    {
        for (count = 0; count < avg_count; count++)
        {
            g_dcv_meter->make_meter_measurement(Vvalue);
            Vvalue2_sum += Vvalue;
        }
        g_pmu->measure_average(slot, pmuChan1, avg_count, SAMPLE_PERIOD_MINIMUM, &Ivalue2);
    }
    else
    {
           Ivalue2 = forceI;
           Vvalue2_sum = -0.015 * double(avg_count);
    }

    g_pmu->gate_off(slot, pmuChan1);
	// *** DO NOT BREAK END ***

    g_pmu->force(slot, pmuChan1, 1.6, 1.6, 0.0, 0.0005, DcvPmu::ForceCurrent);
    g_pmu->init(slot);

    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_OVI_CAL_FORCE);//K4 and K5 Connect Analog1 to Analog bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0080);
    //qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_CAL_SENSE);//K2 and K3 Connect CAL to CAL bus
    qfvi->WriteRegister (slot, QFVI_RLY_CAL_I, 0x0008);

	g_dcv_meter->DisconnectDVM(slot);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);

	Vvalue = (Vvalue_sum - Vvalue2_sum)/ avg_count;
	Rvalue = Vvalue / (Ivalue - Ivalue2);      // Calculate the cal resistor value (0.015 ohms)

    snprintf(msg, sizeof(msg), "Cal Resistor Value via K4, K5, K2, K3");
    overall_result &= tester->DLog(AUTONUM, msg, Rvalue,
                                   GuardBandMin * (Cal_R * 0.98),
                                   GuardBandMax * (Cal_R * 1.02),
                                   U_Ohms, "", slot, 0/*channel*/);



  // Initialize board
  qfvi-> BoardInit(slot);
  g_pmu->init(slot);
//  sba->BoardInit(sbaSlot);
	qfvi->WaitWithSlotWrite(1000 * m_time, slot);   // Let Power supply rails settle

  return overall_result;
} // end QfviCalResRelayTest()

