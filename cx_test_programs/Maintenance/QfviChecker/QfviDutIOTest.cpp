//******************************************************************************
//
//  Module : QfviDutIOTest.cpp
//  Purpose: Source file for Qfvi DutIoTest, used in both qfvi_tm and connect_ck
//
//  Notes:
//    1) Created in R15.2.X from /vobs/src/diags/x_series/qfvi/test_methods/DutIoTest.cxx
//    2) Version .../lmullen_R15.2.X_120922/1 is the first edition,
//       Copied intact from DutIoTest.cxx@@/main/Integration.3183/R15.2.X_integration/1
//    3) vkurkchi, SPR:136087 - ovi->g_pmu and meterMan->g_dcv_meter conversion
//
//******************************************************************************
//QFVIx SmartMatrix support
#include "XDB/Phoenix/derived/registers/QFVI.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qfvi/QFVI_MatrixDefines.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

using namespace LTXC;


#include "QfviDutIOTest.h"
#include "DcvPmu.h"
#include "UDSDiagSupport.h"

const char *sm_port_names[] = { "A",
		                        "B",
		                        "C",
		                        "D",
		                        "AltA",
		                        "AltB" };

/////////////////////////////////////////////////////////////////
// Don't know equvalents for these in Cadence (for Connect_ck)
// ... defined using ">" to avoid compiler "always true" messages 

#ifndef     RESET_PUSHED
#define     RESET_PUSHED()  (g_StartChannel > g_EndChannel)
#endif /* ! RESET_PUSHED */

#undef      EVt_CONNECTED_TO_TESTER
#define     EVt_CONNECTED_TO_TESTER  (!tester->IsEmulating())

#ifndef     QFVI_AMP_METER_COMP_OFF
#define     QFVI_AMP_METER_COMP_OFF  (false)
#endif /* ! QFVI_AMP_METER_COMP_OFF */

/////////////////////////////////////////////////////////////////
// The "pmu" and "qfvi" globals are in
//   TestExecApi.cpp (for connect_ck), or
//   DutIoTest.cxx (for qfvi_ck).

/////////////////////////////////////////////////////////////////
// Debug variables
/////////////////////////////////////////////////////////////////

// These can be modified in testtool (qfvi_ck) or debugger (connect_ck)
static int g_StartChannel = 1;
static int g_EndChannel   = 4;

/////////////////////////////////////////////////////////////////
// Guardband
/////////////////////////////////////////////////////////////////

// In qfvi_ck,
// Guardband is set by a combination of OpVar FactoryTestMode,
// FactoryCalNominal, and code in DutIoTest.cpp
// In connect_ck, it can only be set in the debugger.
//
// The same guardband is applied to all tests.

double g_QfviDutIO_guardband = 1.0;

/////////////////////////////////////////////////////////////////
// Tolerances (moved here from QfviCk.h)
/////////////////////////////////////////////////////////////////

double Calc_Tolerance(
  double forceVal,
  double rangeMax,
  double valuePercent, // e.g. 0.01 = 1%
  double rangePercent,
  double noisePercent,
  double noiseFloor
)
{
    forceVal = fabs(forceVal);
    rangeMax = fabs(rangeMax);
    double GuardBand = g_QfviDutIO_guardband;

    // Variables separated for easy viewing in the debugger
    double value_factor    = GuardBand * valuePercent;
    double range_factor    = GuardBand * rangePercent;
    double noise_factor    = GuardBand * noisePercent;

    double value_tolerance = forceVal * value_factor;
    double range_tolerance = rangeMax * range_factor;
    double noise_tolerance = rangeMax * noise_factor;

    double tolerance = value_tolerance + range_tolerance + noise_tolerance + noiseFloor;
    return(tolerance);
}

//
// DUT I/O Force/Measure Accuracy
//
#define PERCENT_DUT_VVALUE      (0.012)  // uncal'ed gain  , 1.2% of fv     spec is 0.1% cal'ed
#define PERCENT_DUT_VRANGE      (0.012)  // uncal'ed offset, 1.2% of Vrange spec is 0.1% cal'ed
#define PERCENT_DUT_VRMS_NOISE  (0.0001) // rms noise      , 0.01% of range
#define DUT_VNOISE (300.0E-6)            // Noise is set to 300uV

double Calc_DutTolerance(double forceV, double vrange)
{
    return Calc_Tolerance(forceV, vrange,
        /* valuePercent */ PERCENT_DUT_VVALUE,
        /* rangePercent */ PERCENT_DUT_VRANGE,
        /* noisePercent */ PERCENT_DUT_VRMS_NOISE,
        /* noiseFloor   */ DUT_VNOISE);
}

//
// Current Force/Measure Accuracy
// (copied letter-for-letter from QfviCk.h to avoid compiler redefine messages)
//

#define PERCENT_IVALUE_500UA_5UA  (0.024) // gain, % of fv, is set to 2.4% uncal'ed spec is 0.3% cal'ed
#define PERCENT_IVALUE_50MA_5MA  (0.024)  // gain, % of fv, is set to 2.4% uncal'ed spec is 0.1% cal'ed
#define PERCENT_IVALUE_5A_500MA  (0.024)  // gain, % of fv, is set to 2.4% uncal'ed spec is 0.15% cal'ed
#define PERCENT_IRANGE  (0.024)           // offset, % of Vrange, is set to 2.4% uncal'ed spec is 0.1% cal'ed
#define PERCENT_IRMS_NOISE  (0.0001)      // rms noise per range, % of rms noise, is set to 0.01%
#define INOISE (300.0E-12)                 // Noise is set to 300pA


double Calc_FimiTolerance(double forceI, double irange)
{
    double valuePercent;
    if (irange > 50.0e-3) {
        valuePercent = PERCENT_IVALUE_5A_500MA;
    } else if (irange > 500.0e-6) {
        valuePercent = PERCENT_IVALUE_50MA_5MA;
    } else {
        valuePercent = PERCENT_IVALUE_500UA_5UA;
    } 

    return Calc_Tolerance(forceI, irange,
        /* valuePercent */ valuePercent,
        /* rangePercent */ PERCENT_IRANGE,
        /* noisePercent */ PERCENT_IRMS_NOISE,
        /* noiseFloor   */ INOISE);
}

//
// Voltage Force/Measure Accuracy
// (copied letter-for-letter from QfviCk.h to avoid compiler redefine messages)
//

#define PERCENT_VVALUE  (0.024)         // gain, % of fv, is set to 2.4% uncal'ed spec is 0.1% cal'ed
#define PERCENT_VRANGE  (0.024)         // offset, % of Vrange, is set to 2.4% uncal'ed spec is 0.1% cal'ed
#define PERCENT_VRMS_NOISE  (0.0001)    // rms noise per range, % of rms noise, is set to 0.01%
#define VNOISE (300.0E-6)               // Noise is set to 300uV

double Calc_FvmvTolerance(double forceV, double vrange)
{
    return Calc_Tolerance(forceV, vrange,
        /* valuePercent */ PERCENT_VVALUE,
        /* rangePercent */ PERCENT_VRANGE,
        /* noisePercent */ PERCENT_VRMS_NOISE,
        /* noiseFloor   */ VNOISE);
}

/////////////////////////////////////////
//
// DutIO routines
// 
/////////////////////////////////////////
//
bool QfviTestForceVMeasVTestForSanity(int InstSlot, int channel)
{   // Test Program Start
    // sanity tests before enabling dut site relays

    // Assign OVI and PPVI Parameters
    double measured1;
    double vmax;
    double imax;
    char msg[256];
    double forceV;

    double tolerance;

    int setup_time = 15;
    int rail_time = 30;  

    qfvi = (StiQfvi *) GetIDriverPointer(TH_SLOT_QFVI);

    // Initilize Boards
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);    
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Set Compensation  <---- Need to be corrected later
    qfvi-> SetCompensationParams(InstSlot, channel, 0.0,0.0, 0.0);
    qfvi-> SetCompensation(InstSlot, channel, 0.0);

    //Set Clamps
    vmax = qfvi->RangeMaximum(QFVI_RANGE_10V);
    imax = qfvi->RangeMaximum(QFVI_RANGE_500UA);
    qfvi-> SetIClamps(InstSlot, channel, 100.0e-6, -100.0e-6, imax);
    qfvi-> SetVClamps(InstSlot, channel, 10.0, -10.0, vmax);

    //Set Rail
    qfvi-> SetPowerRails(InstSlot, channel, -10.0, 10.0);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Setup QFVI to Force +10V
    forceV = 10.0;
    qfvi-> SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, static_cast<float>(vmax));
    qfvi-> SetVoltage(InstSlot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    qfvi->GateOn(InstSlot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    if (EVt_CONNECTED_TO_TESTER)
        {
            qfvi->Measure(InstSlot, channel, &measured1, 1, 10e-6);
        }
    else
        {
           measured1 = forceV;
        }

    snprintf(msg, sizeof(msg), "FV MV %3.1f VRange", vmax);
    double tgt = forceV;
    tolerance = Calc_FvmvTolerance(forceV, vmax);
    int testID = 0;

    bool testPassed = StiTesterApi::DLog(testID, "Sanity test",
      measured1, tgt - tolerance, tgt + tolerance, U_V, 
      msg, InstSlot, channel);

    qfvi->GateOff(InstSlot, channel);

    // Setup QFVI to Force -10V
    forceV = -10.0;
    qfvi-> SetVoltage(InstSlot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    qfvi->GateOn(InstSlot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    if (EVt_CONNECTED_TO_TESTER)
        {
            qfvi->Measure(InstSlot, channel, &measured1, 1, 10e-6);
        }
    else
        {
           measured1 = forceV;
        }

    snprintf(msg, sizeof(msg), "FV MV %3.1f VRange", vmax);
    tgt = forceV;
    tolerance = Calc_FvmvTolerance(forceV, vmax);
    testID = QFVI_AUTONUM;
    testPassed &= StiTesterApi::DLog(testID, "Sanity test",
      measured1, tgt - tolerance, tgt + tolerance, U_V, 
      msg, InstSlot, channel);

    qfvi->GateOff(InstSlot, channel);

    return testPassed;

} // end QfviTestForceVMeasVTestForSanity()



bool QfviNForceChannel(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel)
{   // Test Program Start
    // This test will set up the QFVI to Force 10V on QFVI_CH(1 -4)
    // It will also set up the OVI to Measure Voltage on OVI_CH(1 or 2)

    // Assign OVI and PPVI Parameters
	int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
    int qfvi_chan = channel;
    double measured1;
    char msg[256];
    double forceV;
    double expected_forceV;
    double vmax;
    double imax;

    double tolerance;

    int m_time = 5;  
    int setup_time = 15;
    int rail_time = 30;  

    const char *whichRes = "";
    switch (qfvi_chan)
    {
    case 1:
    case 2:
        thisChicklet.WritePort(IO_BIT_1, OFF);   
        whichRes = "R26";
        break;
    case 3:
    case 4:
        thisChicklet.WritePort(IO_BIT_2, OFF);
        whichRes = "R27";
        break;
    }

    // Initilize Boards
	g_pmu->init(InstSlot);
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);

	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Set Compensation  <---- Need to be corrected later
    qfvi-> SetCompensationParams(InstSlot, channel, 0.0,0.0, 0.0);
    qfvi-> SetCompensation(InstSlot, channel, 0.0);

    //Set Clamps
    vmax = qfvi->RangeMaximum(QFVI_RANGE_2P5V);
    imax = qfvi->RangeMaximum(QFVI_RANGE_500UA);
    qfvi-> SetVClamps(InstSlot, qfvi_chan, 16.0, -16.0, vmax);
    qfvi-> SetIClamps(InstSlot, qfvi_chan, 100.0e-6, -100.0e-6, imax);

    //Set Rails
    qfvi-> SetPowerRails(InstSlot, qfvi_chan, -15.0, 15.0);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Setup QFVI to Force 10V on CH1
    forceV = 10.0;
    qfvi-> SetVoltage(InstSlot, qfvi_chan, forceV, 25.0, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    /* Connect the channel to the GND reference */
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1

	// Setup OVI to measure the scaled QFVI Output at the loadboard divider
	// This section uses OVI Force Line and Local Relay to make the measurement.
	g_pmu->force(InstSlot, pmu_chan, 16.0, 16.0, 0.0, 0.0005, DcvPmu::ForceCurrent);
	g_pmu->set_measure_mode_voltage(InstSlot, pmu_chan, 16.0);
	g_pmu->close_local_ground_sense(InstSlot);
	g_pmu->connect_force(InstSlot, pmu_chan);
	g_pmu->gate_on(InstSlot, pmu_chan);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

	// QFVI to OVI hardware scaler
	expected_forceV = (10.0/(10.0 +(475.0/3.0))) * forceV;   
	tolerance = Calc_DutTolerance(expected_forceV, 16.0);
	bool testPassed = true;

	// Test twice, once with the DUT IO relay open (to detect stuck closed),
	// then with the relay closed (to detect stuck open).
	QFVI_RELAY_COMMAND relayPosition;
	for (int relayLoop = 0; relayLoop <= 1; relayLoop++)
	{
		relayPosition = relayLoop ? QFVI_RELAY_CLOSE : QFVI_RELAY_OPEN;

		qfvi->SetRelays(InstSlot, qfvi_chan, relayPosition, QFVI_RELAY_FORCE_H);//K14, K18, K22, K26
		qfvi->WaitWithSlotWrite(1000 * m_time, InstSlot);

		qfvi->GateOn(InstSlot, qfvi_chan);
		qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

		double tgt = expected_forceV * relayLoop;
		if (EVt_CONNECTED_TO_TESTER) {
			//	g_pmu->measure(InstSlot, pmu_chan, &measured1);
			g_pmu->measure_average(InstSlot, pmu_chan, 100, SAMPLE_PERIOD_MINIMUM, &measured1);
		} else {
			measured1 = tgt;
		}
		snprintf(msg, sizeof(msg),
			"Force_H %-6s: QFVI FV=10V Pmu MV at %s divider",
			(relayPosition == QFVI_RELAY_CLOSE) ? "closed" : "open",
			whichRes);

		int testID = 20000 + (1000 * qfvi_chan) + (1 - relayLoop);
		testPassed &= StiTesterApi::DLog(testID, msg,
			measured1, tgt - tolerance, tgt + tolerance, U_V,
			"", InstSlot, qfvi_chan);

		qfvi->GateOff(InstSlot, qfvi_chan);
		qfvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
	}

    // Gate Off both instruments
	g_pmu->gate_off(InstSlot, pmu_chan);

	/* Disconnect both channels from DutIO and GND reference */
	qfvi->WaitWithSlotWrite(1000 * 15, InstSlot);
	g_pmu->disconnect_channel(InstSlot, pmu_chan);
	g_pmu->open_local_ground_sense(InstSlot);

    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_H);//K14, K18, K22, K26
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

    switch (qfvi_chan)
    {
    case 1:
    case 2:
        thisChicklet.WritePort(IO_BIT_1, ON);   
        break;
    case 3:
    case 4:
        thisChicklet.WritePort(IO_BIT_2, ON);
        break;
    }

    return testPassed;

} // end QfviNForceChannel()


bool QfviNForceRtnA(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel)
{   // Test Program Start 
    // This test will set up the OVI to Force 10V on OVI_CH3
    // This will force current to flow through the first set of 6
    // PPVI return lines.and the OVI will measure the the current.

    // Assign OVI and PPVI Parameters
	int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
    int qfvi_chan = channel;
    double measured1;
    char msg[256];
    double forceV;
    double expected_I;

    double tolerance;

	int m_time = 5;
    int setup_time = 15;
    int rail_time = 30;  

    const char *whichRes = "";
    switch (qfvi_chan)
    {
    case 1:
    case 2:
        thisChicklet.WritePort(IO_BIT_3, OFF);   
        whichRes = "R30";
        break;
    case 3:
    case 4:
        thisChicklet.WritePort(IO_BIT_4, OFF);
        whichRes = "R31";
        break;
    }

    // Initilize Boards
	g_pmu->init(InstSlot);
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    /* Connect the QFVI channel LF to the DutIO and GND reference */
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1

    // Set OVI to FV 10V and connect it to DUT board resistors to GND via QFVI FORCE_L. 
    // Measure Current via OVI to ensure FORCE_L relay is closed.
    forceV = 10.0;
	g_pmu->force(InstSlot, pmu_chan, forceV, forceV * 1.01, 0.0004, 0.0004 * 1.01, DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(InstSlot, pmu_chan, 0.0004 * 1.01);
	g_pmu->close_local_ground_sense(InstSlot);
	g_pmu->connect_force(InstSlot, pmu_chan);

	expected_I = forceV / (( 475000.0/3.0)+ 100.0);
	double imax = qfvi->RangeMaximum(QFVI_RANGE_500UA);
	tolerance = Calc_FimiTolerance(expected_I, imax);
	bool testPassed = true;

	// Test twice, once with the DUT IO relay open (to detect stuck closed),
	// then with the relay closed (to detect stuck open).
	QFVI_RELAY_COMMAND relayPosition;
	for (int relayLoop = 0; relayLoop <= 1; relayLoop++)
	{
		relayPosition = relayLoop ? QFVI_RELAY_CLOSE : QFVI_RELAY_OPEN;

		qfvi->SetRelays(InstSlot, qfvi_chan, relayPosition, QFVI_RELAY_FORCE_L);//K16, K20, K24, K28
		qfvi->WaitWithSlotWrite(1000 * m_time, InstSlot);

		g_pmu->gate_on(InstSlot, pmu_chan);    
		qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

		double tgt = expected_I * relayLoop;
		if (EVt_CONNECTED_TO_TESTER) {
			g_pmu->measure_average(InstSlot, pmu_chan, 100, SAMPLE_PERIOD_MINIMUM, &measured1);
		} else {
			measured1 = tgt;
		}
		snprintf(msg, sizeof(msg),
			"Force_L %-6s: PMU FV=10V MI at %s",
			(relayPosition == QFVI_RELAY_CLOSE) ? "closed" : "open",
			whichRes);

		int testID = 30000 + (1000 * qfvi_chan) + (1 - relayLoop);
		testPassed &= StiTesterApi::DLog(testID, msg,
			measured1, tgt - tolerance, tgt + tolerance, U_A, 
			"", InstSlot, qfvi_chan);

		g_pmu->gate_off(InstSlot, pmu_chan);
		qfvi->WaitWithSlotWrite(1000 * m_time, InstSlot);
	}

    /* Disconnect both channels from DutIO and GND reference */
	qfvi->WaitWithSlotWrite(1000 * 15, InstSlot);
	g_pmu->disconnect_channel(InstSlot, pmu_chan);
	g_pmu->open_local_ground_sense(InstSlot);

    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_L);//K16, K20, K24, K28
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

    switch (qfvi_chan)
    {
    case 1:
    case 2:
        thisChicklet.WritePort(IO_BIT_3, ON);   
        break;
    case 3:
    case 4:
        thisChicklet.WritePort(IO_BIT_4, ON);
        break;
    }

    return testPassed;

} // end QfviNForceRtnA()


bool QfviNSenseChannel(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel)
{   // Test Program Start
    // This test will set up the QFVI to Force 10V on QFVI_CH(1 -4)
    // It will also set up the OVI to Measure Voltage on OVI_CH(1 or 2)

    // Assign OVI and PPVI Parameters
	int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
    int qfvi_chan = channel;
    double measured1;
    char msg[256];
    double forceV;
    double vmax;
    double imax;

    double tolerance;

    int m_time = 5;  
    int setup_time = 15;
    int rail_time = 30;  

    double series_resistor = 1.0 / (1.0/100000.0 + 4.0/80600.0);
    const char *whichRes = "";
	UINT senseH_testID = 40000;
    switch (qfvi_chan)
    {
    case 1:
        thisChicklet.WritePort(IO_BIT_5, OFF);   
        whichRes = "R37";
        series_resistor += 475000.0;
        break;
    case 2:
        thisChicklet.WritePort(IO_BIT_7, OFF);   
        whichRes = "R42";
        series_resistor += 475000.0;
        break;
    case 3:
        thisChicklet.WritePort(IO_BIT_6, OFF);
        whichRes = "R32";
        series_resistor += 475000.0;
        break;
    case 4:
        thisChicklet.WritePort(IO_BIT_6, OFF);
        whichRes = "R34";
        series_resistor +=  49900.0;
		senseH_testID = 60000; // Different value and limits.
        break;
    }

    // Initilize Boards
	g_pmu->init(InstSlot);
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Set Compensation  <---- Need to be corrected later
    qfvi-> SetCompensationParams(InstSlot, channel, 0.0,0.0, 0.0);
    qfvi-> SetCompensation(InstSlot, channel, 0.0);

    //Set Clamps
    vmax = qfvi->RangeMaximum(QFVI_RANGE_25V);
    imax = qfvi->RangeMaximum(QFVI_RANGE_500UA);
    qfvi-> SetVClamps(InstSlot, qfvi_chan, 16.0, -16.0, vmax);
    qfvi-> SetIClamps(InstSlot, qfvi_chan, 250.0e-6, -250.0e-6, imax);

    //Set Rails
    qfvi-> SetPowerRails(InstSlot, qfvi_chan, -15.0, 15.0);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Setup QFVI to Force 10V on CH1
    forceV = 10.0;
    qfvi-> SetVoltage(InstSlot, qfvi_chan, forceV, 25.0, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    /* Connect the channel to the DutIO and GND reference */
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1

	// Setup OVI to Force 0V, to pull negative current through the chicklet resistor
	// This section uses OVI Force Line and Local Relay to make the measurement.
	g_pmu->force(InstSlot, pmu_chan, 0.0, 1.0, 0.0004, 0.0004 * 1.01, DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(InstSlot, pmu_chan, 0.0004 * 1.01);
	g_pmu->close_local_ground_sense(InstSlot);
	g_pmu->connect_force(InstSlot, pmu_chan);
	g_pmu->gate_on(InstSlot, pmu_chan);    
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

	qfvi->GateOn(InstSlot, qfvi_chan);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

	// QFVI is connected to OVI via 475K (or 49.9k) resistor
	double expected_I = -forceV / series_resistor;
	tolerance = Calc_FimiTolerance(expected_I, fabs(5*expected_I));
	bool testPassed = true;

	// Test twice, once with the DUT IO relay open (to detect stuck closed),
	// then with the relay closed (to detect stuck open).
	QFVI_RELAY_COMMAND relayPosition;
	for (int relayLoop = 0; relayLoop <= 1; relayLoop++)
	{
		relayPosition = relayLoop ? QFVI_RELAY_CLOSE : QFVI_RELAY_OPEN;

		// No need for qfvi->gateOff(), the "relay" is a FET switch
		qfvi->SetRelays(InstSlot, qfvi_chan, relayPosition, QFVI_RELAY_HS);
		qfvi->WaitWithSlotWrite(1000 * m_time, InstSlot);

		// QFVI is connected to OVI via 475K (or 49.9k) resistor
		double tgt = expected_I * relayLoop;
		if (EVt_CONNECTED_TO_TESTER) {
			g_pmu->measure_average(InstSlot, pmu_chan, 100, SAMPLE_PERIOD_MINIMUM, &measured1);
		} else {
			measured1 = tgt;
		}
		snprintf(msg, sizeof(msg), "Sense_H %-6s: QFVI FV=10V Pmu MI at %s",
			(relayPosition == QFVI_RELAY_CLOSE) ? "closed" : "open", 
			whichRes);

		int testID = senseH_testID + (1000 * qfvi_chan) + (1 - relayLoop);
		testPassed &= StiTesterApi::DLog(testID, msg,
			measured1, tgt - tolerance, tgt + tolerance, U_A, 
			"", InstSlot, qfvi_chan);
	}

    // Gate Off both instruments
	g_pmu->gate_off(InstSlot, pmu_chan);
    qfvi->GateOff(InstSlot, qfvi_chan);

    /* Disconnect both channels from DutIO and GND reference */
	qfvi->WaitWithSlotWrite(1000 * 15, InstSlot);
	g_pmu->disconnect_channel(InstSlot, pmu_chan);
	g_pmu->open_local_ground_sense(InstSlot);

    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_HS);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

    switch (qfvi_chan)
    {
    case 1:
        thisChicklet.WritePort(IO_BIT_5, ON);   
        break;
    case 2:
        thisChicklet.WritePort(IO_BIT_7, ON);   
        break;
    case 3:
        thisChicklet.WritePort(IO_BIT_6, ON);
        break;
    case 4:
        thisChicklet.WritePort(IO_BIT_6, ON);
        break;
    }

    return testPassed;

} // end QfviNSenseChannel()


bool QfviNSenseRtnA(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel)
{   // Test Program Start 
    // This test will set up the OVI to Force 10V on OVI_CH3
    // This will force current to flow through the first set of 6
    // PPVI return lines.and the OVI will measure the the current.

    // Assign OVI and PPVI Parameters
	int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
    int qfvi_chan = channel;
    double measured1;
    char msg[256];
    double forceV;
    double expected_I;

    double tolerance;

	int m_time = 5;
    int setup_time = 15;
    int rail_time = 30;  

    double series_resistor = 1.0 / (1.0/100000.0 + 4.0/80600.0);
    series_resistor += 475000.0;
    const char *whichRes = "";
    switch (qfvi_chan)
    {
    case 1:
        thisChicklet.WritePort(IO_BIT_7, OFF);   
        whichRes = "R40";
        break;
    case 2:
        thisChicklet.WritePort(IO_BIT_5, OFF);   
        whichRes = "R36";
        break;
    case 3:
        thisChicklet.WritePort(IO_BIT_7, OFF);
        whichRes = "R41";
        break;
    case 4:
        thisChicklet.WritePort(IO_BIT_6, OFF);
        whichRes = "R33";
        break;
    }

    // Initilize Boards
	g_pmu->init(InstSlot);
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);

	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    /* Connect the QFVI channel LF to the DutIO and GND reference */
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_L);//K16, K20, K24, K28
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND); //K1

    // Set OVI to FV 10V and connect it  to DUT board resistors to GND via QFVI FORCE_L. 
    // Measure Current via OVI to ensure FORCE_L relay is closed.
    forceV = 10.0;
	g_pmu->force(InstSlot, pmu_chan, forceV, forceV * 1.01, 0.0004, 0.0004 * 1.01, DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(InstSlot, pmu_chan, 0.0004 * 1.01);
	g_pmu->close_local_ground_sense(InstSlot);
	g_pmu->connect_force(InstSlot, pmu_chan);
	g_pmu->gate_on(InstSlot, pmu_chan);    
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

	expected_I = forceV / series_resistor;
	tolerance = Calc_FimiTolerance(expected_I, 0.0004);
	bool testPassed = true;

	// Test twice, once with the DUT IO relay open (to detect stuck closed),
	// then with the relay closed (to detect stuck open).
	QFVI_RELAY_COMMAND relayPosition;
	for (int relayLoop = 0; relayLoop <= 1; relayLoop++)
	{
		relayPosition = relayLoop ? QFVI_RELAY_CLOSE : QFVI_RELAY_OPEN;

		qfvi->SetRelays(InstSlot, qfvi_chan, relayPosition, QFVI_RELAY_LS);
		qfvi->WaitWithSlotWrite(1000 * m_time, InstSlot);

		double tgt = expected_I * relayLoop;
		if (EVt_CONNECTED_TO_TESTER) {
			g_pmu->measure_average(InstSlot, pmu_chan, 100, SAMPLE_PERIOD_MINIMUM, &measured1);
		} else {
			measured1 = tgt;
		}
		snprintf(msg, sizeof(msg), "Sense_L %-6s: Pmu FV=10V MI at %s",
			(relayPosition == QFVI_RELAY_CLOSE) ? "closed" : "open", 
			whichRes);

		int testID = 50000 + (1000 * qfvi_chan) + (1 - relayLoop);
		testPassed &= StiTesterApi::DLog(testID, msg,
			measured1, tgt - tolerance, tgt + tolerance, U_A, 
			"", InstSlot, qfvi_chan);
	}

    // Gate Off both instruments
	g_pmu->gate_off(InstSlot, pmu_chan);

    /* Disconnect both channels from DutIO and GND reference */
	qfvi->WaitWithSlotWrite(1000 * 15, InstSlot);
	g_pmu->disconnect_channel(InstSlot, pmu_chan);
	g_pmu->open_local_ground_sense(InstSlot);

    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_L);//K16, K20, K24, K28
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_LS);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND); //K1

    switch (qfvi_chan)
    {
    case 1:
        thisChicklet.WritePort(IO_BIT_7, ON);   
        break;
    case 2:
        thisChicklet.WritePort(IO_BIT_5, ON);   
        break;
    case 3:
        thisChicklet.WritePort(IO_BIT_7, ON);
        break;
    case 4:
        thisChicklet.WritePort(IO_BIT_6, ON);
        break;
    }

    return testPassed;

} // end QfviNSenseRtnA()


 
// QfviRippleTest()
// returns 1 for pass, 0 for fail
//
bool QfviRippleTest(Chicklet &thisChicklet, int InstSlot, int ILBTMSlot, int channel)
{
    // Qfvi will ForceV
    // Qfvi will Measure its own V output
    // Chicklet has a resistive divider:
    //    Input from the Pmu through a 50k series resistor
    //    Ripple input impedance = 380k + 20.1k to CH1_OUT 
    //    OVI voltage will be calculated to compensate for the divider.

    // Constants used in the Ripple test(s):
    const QFVI_RANGES rippleRange      =  QFVI_RANGE_10V;
    const double expectedOutputGain    = -0.99;
    const double expectedInputOffset   =  0.0;
    const double inputImpedance        = 380000.0 + 20100.0; // Inside U1064
    const double chickletR34           = 49900.0; // Ripple series resistor on the chicklet

    // Ripple test points (must be at least 2 to compute gain)
    const double ripplePoints[] = { 1.0, 0.0, -1.00 };
    const int numRipplePoints = sizeof(ripplePoints) / sizeof(ripplePoints[0]);
    double rippleIn [numRipplePoints];
    double rippleOut[numRipplePoints];

    const double qfviForcePoints[] = { 5.0, 0.0, -5.0 };
    const int numForcePoints = sizeof(qfviForcePoints) / sizeof(qfviForcePoints[0]);

    char msg[256];
	int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
    int qfvi_chan = channel;
    double vmax;                 // full-scale Qfvi range
    double imax;

    double tgt;
    double tolerance;

    int relay_time = 5;  
    int setup_time = 15;
    int rail_time = 30;  

	bool     testPassed = true;

    // Initilize Boards
	g_pmu->init(InstSlot);
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Set Compensation  <---- Need to be corrected later
    qfvi->SetCompensationParams(InstSlot, channel, 0.0,0.0, 0.0);
    qfvi->SetCompensation(InstSlot, channel, 0.0);

    //Set Clamps
    vmax = qfvi->RangeMaximum(rippleRange);
    imax = qfvi->RangeMaximum(QFVI_RANGE_500UA);
    qfvi->SetVClamps(InstSlot, qfvi_chan, 0.66*vmax, -0.66*vmax, vmax);
    qfvi->SetIClamps(InstSlot, qfvi_chan, 100.0e-6, -100.0e-6, imax);

    //Set Rails
    qfvi->SetPowerRails(InstSlot, qfvi_chan, -vmax, vmax);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    // Setup QFVI to Force V
    qfvi->SetVoltage(InstSlot, qfvi_chan, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
    qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, static_cast<float>(vmax));
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    // Connect the channel to the GND reference
    // Do not connect HS or LS (conflicts with the ripple input on the chicklet)
    // LOW_GND = K1A (schematic page 44)
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOW_GND    );
    // FORCE_CAL_L = K17, K21, K25, or K29 (schematic page 44)
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_HS);
	qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    // Setup OVI to force the rippleInputV into R38
    // (still not connected on the chicklet)
    // VI_LOCAL = force line only, sense relay is open
	g_pmu->force(InstSlot, pmu_chan, 0.0, 1.0, 0.0004, 0.0004 * 1.01, DcvPmu::ForceVoltage);
	g_pmu->set_measure_mode_current(InstSlot, pmu_chan, 0.0004 * 1.01);
	g_pmu->close_local_ground_sense(InstSlot);
	g_pmu->connect_force(InstSlot, pmu_chan);
	g_pmu->gate_on(InstSlot, pmu_chan);    
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    for (int qfviPoint = 0; qfviPoint < numForcePoints; qfviPoint++)
    {
      if (RESET_PUSHED()) break;

      double qfviForceV = qfviForcePoints[qfviPoint];

      // Setup QFVI to Force V
      qfvi->SetVoltage(InstSlot, qfvi_chan, qfviForceV, vmax, QFVI_AMP_METER_COMP_OFF);
      qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, static_cast<float>(vmax));
	  qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

      qfvi->GateOn(InstSlot, qfvi_chan);
	  qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

		g_pmu->force(InstSlot, pmu_chan, 0.0, 1.0, 0.0004, 0.0004 * 1.01, DcvPmu::ForceVoltage);
		g_pmu->set_measure_mode_current(InstSlot, pmu_chan, 0.0004 * 1.01);

	  qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

      double expectedV = qfviForceV;
      double measuredV = expectedV;

#define   DEBUG_RIPPLE_TEST 0
#if       (DEBUG_RIPPLE_TEST - 0) != 0
      if (EVt_CONNECTED_TO_TESTER)
        qfvi->Measure(InstSlot, qfvi_chan, &measuredV, 1, 10e-6);
      else
        measuredV = expectedV;

      snprintf(msg, sizeof(msg), "Qfvi=%gV", qfviForceV);

      tolerance = Calc_FvmvTolerance(expectedV, vmax);
      int testID = 60000 + 100000 * qfviPoint;
      testPassed &= StiTesterApi::DLog(testID, "Ripple relay open",
        measuredV, expectedV - tolerance, expectedV + tolerance, U_V, 
        msg, InstSlot, qfvi_chan);
#endif /* DEBUG_RIPPLE_TEST */

      qfvi->ConnectModulation(InstSlot, qfvi_chan);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

      thisChicklet.WritePort(IO_BIT_5, OFF); // Chicklet connect

      /////////////////////////////////////////////////////////////
      /////////////////////////////////////////////////////////////

      for (int ripplePoint = 0; ripplePoint < numRipplePoints; ripplePoint++)
      {
        if (RESET_PUSHED()) break;

        double effectiveRipple = ripplePoints[ripplePoint];
        expectedV = qfviForceV; // with ripple at 0
        expectedV += effectiveRipple * expectedOutputGain;
        double rippleInputV = effectiveRipple + expectedInputOffset;

        // Compensate the OVI voltage for the divider.
        double rippleInputI = (rippleInputV - expectedV) / inputImpedance;
		double pmuForceV = rippleInputV + (rippleInputI * chickletR34);
		g_pmu->force(InstSlot, pmu_chan, pmuForceV, 16.0, 0.0004, 0.0004 * 1.01, DcvPmu::ForceVoltage);
		g_pmu->set_measure_mode_current(InstSlot, pmu_chan, 0.0004 * 1.01);
		qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

        qfvi->Measure(InstSlot, qfvi_chan, &measuredV, 1, 10e-6);
        if (!EVt_CONNECTED_TO_TESTER)
            measuredV = expectedV;

        // Save the values for the gain calculation
        rippleIn [ripplePoint] = rippleInputV;
        // modulation percentage
        rippleOut[ripplePoint] = measuredV - qfviForceV;

        snprintf(msg, sizeof(msg), "Input=%5.2fV, Qfvi=%gV",
		  rippleInputV, qfviForceV);
        double tgt = expectedV;
        tolerance = Calc_FvmvTolerance(expectedV, vmax);
        int testID = (70000 + 100000 * qfviPoint + 1000 * ripplePoint);
        testPassed &= StiTesterApi::DLog(testID, "Ripple",
          measuredV, tgt - tolerance, tgt + tolerance, U_V, 
          msg, InstSlot, qfvi_chan);

#if       (DEBUG_RIPPLE_TEST - 0) != 0
        {
          // This code datalogs the OVI voltage and current,
			// for debugging the pmuForceV calculation, above.
			snprintf(msg, sizeof(msg), "Pmu Current @ %5.2fV", pmuForceV);
			double pmuCurrent = 0.0;
			g_pmu->measure(InstSlot, pmu_chan, pmuCurrent);

          tgt = rippleInputI;
          tolerance = 0.000020;
          int testID = (90000 + 100000 * qfviPoint + 1000 * ripplePoint);
          testPassed &= StiTesterApi::DLog(testID, "Ripple debug",
			pmuCurrent, tgt - tolerance, tgt + tolerance, U_A, 
            msg, InstSlot, qfvi_chan);

			snprintf(msg, sizeof(msg), "Pmu Voltage @ %5.2fV", pmuForceV);
			g_pmu->set_measure_mode_voltage(InstSlot, pmu_chan, 16.0);
			g_pmu->measure(InstSlot, pmu_chan, measuredV);

			tgt = pmuForceV;
          tolerance = 0.01;
		  barf;
          testID = (90000 + 100000 * qfviPoint + 1000 * ripplePoint);
          testPassed &= StiTesterApi::DLog(testID, "Ripple debug",
            measuredV, tgt - tolerance, tgt + tolerance, U_V, 
            msg, InstSlot, qfvi_chan);

        } // end if (debug)
#endif /* DEBUG_RIPPLE_TEST */

      } // end for (ripplePoint)

      // Set everything to zero, to Discharge capacitance
		g_pmu->force(InstSlot, pmu_chan, 0.0, 1.0, 0.0004, 0.0004 * 1.01, DcvPmu::ForceVoltage);
      qfvi->SetVoltage(InstSlot, qfvi_chan, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
  	  qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

      thisChicklet.WritePort(IO_BIT_5, ON); // Chicklet disconnect 
      qfvi->DisconnectModulation(InstSlot, qfvi_chan);

      // Datalog the gain, as in (output = gain * input)
      double gain = 0.0;
      double offset = 99.9;
      ComputeLinearRegression(rippleIn, rippleOut, numRipplePoints, &gain, &offset);

      // Datalog gain as if it were positive

      tgt = -expectedOutputGain;
      tolerance = 0.11; // Fake limit for datalogging
      int testID = QFVI_AUTONUM;
      testPassed &= StiTesterApi::DLog(testID, "Ripple gain",
        -gain, tgt - tolerance, tgt + tolerance, U_NULL, 
        "",
        InstSlot, qfvi_chan);

    } // end for (qfviPoint)

    // Gate Off both instruments
	g_pmu->gate_off(InstSlot, pmu_chan);
    qfvi->GateOff(InstSlot, qfvi_chan);
	qfvi->WaitWithSlotWrite(1000 * 15, InstSlot);

	g_pmu->disconnect_channel(InstSlot, pmu_chan);
	g_pmu->open_local_ground_sense(InstSlot);

    qfvi->SetPowerRails(InstSlot, channel, -10.0, 10.0);

    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_HS);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_LS);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
    qfvi->SetRelays(InstSlot, qfvi_chan, QFVI_RELAY_OPEN, QFVI_RELAY_LOW_GND );

    return testPassed;

} // end QfviRippleTest()

// Connect SmartMatrix force relays
void QFVIX_SM_Connect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	// In DCV:
	//  Each instrument(slot) runs individually.
	//  Parent (calling) method manages delay for legacy instrument relays.
	//  One SegBus for the SmartMatrix, no need for segment loop.
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                // Program relay data directly from the given adapterboard ChannelID reference.
                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                // Program relay data directly from the given adapterboard ChannelID reference.
                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix force relays
void QFVIX_SM_Disconnect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(mtxRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

// Connect SmartMatrix sense relays
void QFVIX_SM_Connect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + PHX_FPVI::FPVI_MatrixDefines::FSRsrcOffs));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix sense relays
void QFVIX_SM_Disconnect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
        int slot = rItr.getSlotId();
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() == "CPInx") { // CPInx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + PHX_FPVI::FPVI_MatrixDefines::FSRsrcOffs));
                int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
            }
            else { //CPIx
                int insRelId(rItr.getInstrRelativeId());
                int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

                const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
                int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
                reg.setResource(snsRItem);
                rlyData &= 0xff00; //to open the relay
                reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
            }
        }
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

bool QFVIX_SmartMatrix_Test(int InstSlot, int channel)
{
	bool rtnBool = true;
	char comment[256];
    double measured;
    double vmax;
    double imax;

	int relay_time = 7;
    int setup_time = 15;
    int rail_time = 30;

	std::ostringstream sName;
	sName << "Slot" << InstSlot << "." ;
	string slotName = sName.str();

	////Test-1 High Sense and Low Sense Relay Tests////
	tester->DLogTestSubtitle("High Sense and Low Sense Relay Tests");

    // Initialize Board
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    //Set Clamps
    vmax = qfvi->RangeMaximum(QFVI_RANGE_10V);
    imax = qfvi->RangeMaximum(QFVI_RANGE_500UA);
    qfvi->SetIClamps(InstSlot, channel, 100.0e-6, -100.0e-6, imax);
    qfvi->SetVClamps(InstSlot, channel, 10.0, -10.0, vmax);

    //Set Rail
    qfvi->SetPowerRails(InstSlot, channel, -10.0, 10.0);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

	//setup the connections
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_HS);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_HS);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LS);
	qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
	qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
    qfvi->SetCurrent(InstSlot, channel, 50.0e-6, imax, QFVI_AMP_METER_COMP_OFF);
    qfvi->WaitForPulseReady(InstSlot,channel);

	double exp_val;
	double hi_limit;
	double low_limit;

    DiagSupportLib::GetTaskLimits("Limits:HighSense/LowSenseTest", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
	for (int test_num = 0; test_num < 6; ++test_num)
	{
		std::ostringstream sm_hs;
		sm_hs << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;
		std::ostringstream sm_ls;
		sm_ls << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_LF" ;

	    const Core::Resource sm_hs_rsrc(sm_hs.str());
	    Core::Resource rsrc(sm_hs_rsrc);
	    const Core::Resource sm_ls_rsrc(sm_ls.str());
	    rsrc += sm_ls_rsrc;

    	//close SmartMatrix High sense and Low sense relays
    	QFVIX_SM_Connect_Sense(rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
	
	qfvi->GateOn(InstSlot, channel);
		qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    	sprintf(comment," SmartMatrix closed relays: HS_%s and LS_%s channel %d", sm_port_names[test_num], sm_port_names[test_num], channel);
    	qfvi->Measure(InstSlot, channel, &measured, 1, 10e-6);
    	rtnBool &= tester->DLog(QFVI_AUTONUM, "SMUX High Sense - Low Sense Test(forcing 50uA)", measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);
	qfvi->GateOff(InstSlot, channel);

    	//open SmartMatrix High sense and Low sense relays
    	QFVIX_SM_Disconnect_Sense(rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
	}

	qfvi->SetCurrent(InstSlot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitForPulseReady(InstSlot,channel);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-2 High Force and Low Sense Relay Tests////
	tester->DLogTestSubtitle("High Force and Low Sense Relay Tests");

	//setup the connections
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_HS);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_H);
	qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
    qfvi->SetCurrent(InstSlot, channel, 100.0e-6, imax, QFVI_AMP_METER_COMP_OFF);
    qfvi->WaitForPulseReady(InstSlot,channel);

    DiagSupportLib::GetTaskLimits("Limits:HighForce/LowSenseTest", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
	for (int test_num = 0; test_num < 6; ++test_num)
	{
		std::ostringstream sm_ls;
		sm_ls << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_LF" ;
	    const Core::Resource sm_ls_rsrc(sm_ls.str());

    	//close SmartMatrix Low sense relay
    	QFVIX_SM_Connect_Sense(sm_ls_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

		std::ostringstream sm_hf;
		sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;
		const Core::Resource sm_hf_rsrc(sm_hf.str());

    	//close SmartMatrix High force relay
    	QFVIX_SM_Connect(sm_hf_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

	qfvi->GateOn(InstSlot, channel);
		qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    	sprintf(comment," SmartMatrix closed relays: HF_%s and LS_%s channel %d", sm_port_names[test_num], sm_port_names[test_num], channel);
    	qfvi->Measure(InstSlot, channel, &measured, 1, 10e-6);
    	rtnBool &= tester->DLog(QFVI_AUTONUM, "SMUX High Force - Low Sense Test(forcing 100uA)", measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);
	qfvi->GateOff(InstSlot, channel);

    	//open SmartMatrix Low sense relay
    	QFVIX_SM_Disconnect_Sense(sm_ls_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    	//open SmartMatrix High force relay
    	QFVIX_SM_Disconnect(sm_hf_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
	}

	qfvi->SetCurrent(InstSlot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitForPulseReady(InstSlot,channel);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-3 High Sense and Low Force Relay Tests////
	tester->DLogTestSubtitle("High Sense and Low Force Relay Tests");

	//setup the connections
	qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
	qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_H);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_HS);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_L);
	qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
    qfvi->SetCurrent(InstSlot, channel, 100.0e-6, imax, QFVI_AMP_METER_COMP_OFF);
    qfvi->WaitForPulseReady(InstSlot,channel);

    DiagSupportLib::GetTaskLimits("Limits:HighSense/LowForceTest", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
	for (int test_num = 0; test_num < 6; ++test_num)
	{
		std::ostringstream sm_hs;
		sm_hs << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;
		const Core::Resource sm_hs_rsrc(sm_hs.str());

    	//close SmartMatrix High sense relay
    	QFVIX_SM_Connect_Sense(sm_hs_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

		std::ostringstream sm_lf;
		sm_lf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_LF" ;
	    const Core::Resource sm_lf_rsrc(sm_lf.str());

    	//close SmartMatrix Low force relay
    	QFVIX_SM_Connect(sm_lf_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

	qfvi->GateOn(InstSlot, channel);
		qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    	sprintf(comment," SmartMatrix closed relays: HS_%s and LF_%s channel %d", sm_port_names[test_num], sm_port_names[test_num], channel);
    	qfvi->Measure(InstSlot, channel, &measured, 1, 10e-6);
    	rtnBool &= tester->DLog(QFVI_AUTONUM, "SMUX High Sense - Low Force Test(forcing 100uA)", measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);
	qfvi->GateOff(InstSlot, channel);

    	//open SmartMatrix High sense relay
    	QFVIX_SM_Disconnect_Sense(sm_hs_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    	//open SmartMatrix Low force relay
    	QFVIX_SM_Disconnect(sm_lf_rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
	}

	qfvi->SetCurrent(InstSlot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitForPulseReady(InstSlot,channel);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	////Test-4 High Force and Low Force Relay Tests////
	tester->DLogTestSubtitle("High Force and Low Force Relay Tests");

	//setup the connections
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_HS);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_H);
	qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
    qfvi->SetCurrent(InstSlot, channel, 100.0e-6, imax, QFVI_AMP_METER_COMP_OFF);
    qfvi->WaitForPulseReady(InstSlot,channel);

    DiagSupportLib::GetTaskLimits("Limits:HighForce/LowForceTest", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
	for (int test_num = 0; test_num < 6; ++test_num)
	{
		std::ostringstream sm_hf;
		sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;
		std::ostringstream sm_lf;
		sm_lf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_LF" ;

	    const Core::Resource sm_hf_rsrc(sm_hf.str());
	    Core::Resource rsrc(sm_hf_rsrc);
	    const Core::Resource sm_lf_rsrc(sm_lf.str());
	    rsrc += sm_lf_rsrc;

    	//close SmartMatrix High force and Low force relays
    	QFVIX_SM_Connect(rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

	qfvi->GateOn(InstSlot, channel);
		qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    	sprintf(comment," SmartMatrix closed relays: HF_%s and LF_%s channel %d", sm_port_names[test_num], sm_port_names[test_num], channel);
    	qfvi->Measure(InstSlot, channel, &measured, 1, 10e-6);
    	rtnBool &= tester->DLog(QFVI_AUTONUM, "SMUX High Force - Low Force Test(forcing 100uA)", measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);
	qfvi->GateOff(InstSlot, channel);

    	//open SmartMatrix High force and Low force relays
    	QFVIX_SM_Disconnect(rsrc);
		qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);
	}

	qfvi->SetCurrent(InstSlot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
	qfvi->WaitForPulseReady(InstSlot,channel);

	////Test-5 MOD_IN Relay Test////
	tester->DLogTestSubtitle("MOD_IN Relay Test");

    // Initialize Board
    qfvi->BoardInit(InstSlot);
    qfvi->UseCalibrationBus(InstSlot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

    //Set Clamps
    vmax = qfvi->RangeMaximum(QFVI_RANGE_10V);
    imax = qfvi->RangeMaximum(QFVI_RANGE_500UA);
    qfvi->SetIClamps(InstSlot, channel, 100.0e-6, -100.0e-6, imax);
    qfvi->SetVClamps(InstSlot, channel, 10.0, -10.0, vmax);

    //Set Rail
    qfvi->SetPowerRails(InstSlot, channel, -10.0, 10.0);
	qfvi->WaitWithSlotWrite(1000 * rail_time, InstSlot);

	//setup the connections
	qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_HS);
    qfvi->SetRelays(InstSlot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
	qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

    qfvi->SetMeasure(InstSlot, channel, QFVI_MODE_VOLTAGE, vmax);
    qfvi->SetVoltage(InstSlot, channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
    qfvi->WaitForPulseReady(InstSlot,channel);
    qfvi->GateOn(InstSlot, channel);
	qfvi->WaitWithSlotWrite(1000 * setup_time, InstSlot);

    //the channel should be gated on previously to connect MOD_IN relays(U1066 and K1032)
	qfvi->ConnectModulation(InstSlot, channel);
	qfvi->WaitWithSlotWrite(1000 * relay_time, InstSlot);

	DiagSupportLib::GetTaskLimits("Limits:Mod_InTest", exp_val, low_limit, hi_limit, exp_val, low_limit, hi_limit);
    sprintf(comment," Closed relays: RLY_MODIN_CH and RLY_MOD_IN_CH channel %d", channel);
    //modulation input is inverted, so this test expects to measure -1V
    qfvi->Measure(InstSlot, channel, &measured, 1, 10e-6);
    rtnBool &= tester->DLog(QFVI_AUTONUM, "SMUX MOD_IN Test(forcing 0V)", measured, low_limit, hi_limit, U_V, comment, InstSlot, channel);

	qfvi->GateOff(InstSlot, channel);
	qfvi->WaitForPulseReady(InstSlot,channel);
	////////////////////////////////////////////////////////////////////////////////////////////////////////

	qfvi->BoardInit(InstSlot);
	return rtnBool;
}

bool CheckGPIOState(int InsSlot, const char* comment, int limit)
{
	bool rtnBool = true;
	unsigned int data;
	using namespace PHX_QFVI::SEG1::CPIX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &cpiReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &cpiRegBus(instr->getRegisterBusByIndex(1)); //SEG1
	cpiReg.setRegisterBus(cpiRegBus);

	data = cpiReg.read(GPIO);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "GPIO register state", data, limit, limit, U_HEX16, comment, InsSlot, 0);

	return rtnBool;
}

bool DelayValidation(int InsSlot)
{
	tester->DLogTestSubtitle("QFVIx: Verification of Delay trace from SMUX to CPIx");

	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_QFVI::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_DELAY;
	mtxReg.write(WAIT, 0x1fff);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Delay", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Delay", 0x80); //GPIO2

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

bool BusyValidation(int InsSlot)
{
	tester->DLogTestSubtitle("QFVIx: Verification of Busy trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_QFVI::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_BUSY;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.write(RLY, 0x00aa);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Busy", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Busy", 0x8); //GPIO1

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

bool ErrorValidation(int InsSlot)
{
	tester->DLogTestSubtitle("QFVIx: Verification of Error trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_QFVI::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_ERROR;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.read(RLY);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Error", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Error", 0x800); //GPIO3

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}
