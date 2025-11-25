
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DcvPmu.h"
#include "AwgHsbChecker.h"
#include "genericDlog.h" // for DCV::GenericDlog
#include <UTLDriverManager.h>

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const UINT WAVESIZE = 1000;

#define AWGHSB_NUM_FILTERS	4

  struct filter_info
  {
    AWGHSB_FILTER filter_type;
    UINT out_pos;
    const char *out_pos_ch_relay[2];
    UINT in_pos;
    const char *in_pos_ch_relay[2];
    UINT out_neg;
    const char *out_neg_ch_relay[2];
    UINT in_neg;
    const char *in_neg_ch_relay[2];
  };

UINT sbaSlot;

// Utility/ Subtest Function Prototypes

UINT Test_Abus_Relays(UINT slot, BOOL factoryTestMode, BOOL verbosemode, int testID);
UINT Test_Cbus_Relays(UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode, int testID);
static void SsbaAbus1Abus2(UINT slot, BOOL connect); // SSBA relays K0, K8, K9
static void SsbaAbus3Abus4(UINT slot, BOOL connect); // SSBA relays K1, K12, K13
static void SsbaAbus1Abus4(UINT slot, BOOL connect); // SSBA relays K1, K10, K13
//static void SsbaAbus2Abus3(UINT slot, BOOL connect); // SSBA relays K1, K11, K12
static void SsbaCalForceHiSenseHi(UINT slot, BOOL connect); // SSBA relays K4, K8, K10, K14
static void SsbaCalForceLoSenseLo(UINT slot, BOOL connect); // SSBA relays K3, K14
static void SsbaAbus2GND(UINT slot, BOOL connect);

static double zSys;
void ChkGenSys(UINT slot, UINT pin, double *load_impedance); // SPR 169084 - make file global to check load impedance at beginning

UINT filter_relay_test(UINT slot, UINT pin, int testID);
UINT InputAttenuatorTest(UINT slot, UINT pin, int testID);
UINT OutputAttenuatorTest(UINT slot, UINT pin, int testID);
UINT SystemCoaxAttenRelayTest(UINT slot, UINT pin, int testID);
UINT UserCoaxAttenRelayTest(UINT slot, UINT pin, int testID);
void ChkGenUser(UINT slot, UINT pin, double *load_impedance);
void connectAna(UINT slot, bool Chan1Con);

extern "C" TESTAPP_API CCV_STATE AWGHSB_RelayTest() 
{
  // Test all relays and associated paths.

  UINT slot;
  bool testPassed = true;
  BOOL factoryTestMode, verbosemode;
  if (g_initialized == 0)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("awghsb: Relay Test.");

  factoryTestMode = tester -> GetGParmBool("FactoryTestMode");
  verbosemode = tester -> GetGParmBool("VerboseMode");
  slot = g_slot;
  sbaSlot = g_sbaSlot;

  bool isRFGenIQLimit1V = awghsb->GetBoard(slot)->IsRFGenIQLimit1V();
  
  // Turn Modulation ON for SGU generators only to get 50 Ohm load
  UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON);

  // connect PMU channel 1 to ABUS 1 and PMU channel 2 to ABUS 3
  if (g_testChan1 == true)
  {
    if ( !isRFGenIQLimit1V )  // SPR 169084 - these tests trip the input protection circuit of the SGU
	{
		ChkGenSys(slot, AWGHSB_CHAN_1, &zSys);
	}
    testPassed &= filter_relay_test(slot, AWGHSB_CHAN_1, 10000);
    testPassed &= InputAttenuatorTest(slot, AWGHSB_CHAN_1, 250000);
    testPassed &= OutputAttenuatorTest(slot, AWGHSB_CHAN_1, 430000);
	if ( !isRFGenIQLimit1V )  // SPR 169084 - these tests trip the input protection circuit of the SGU
	{
		testPassed &= SystemCoaxAttenRelayTest(slot, AWGHSB_CHAN_1, 610000);
	}
    testPassed &= UserCoaxAttenRelayTest(slot, AWGHSB_CHAN_1, 730000);
  }
  
  if (g_testChan2 == true)
  {
    if ( !isRFGenIQLimit1V )  // SPR 169084 - these tests trip the input protection circuit of the SGU
	{
		ChkGenSys(slot, AWGHSB_CHAN_2, &zSys);
	}
	testPassed &= filter_relay_test(slot, AWGHSB_CHAN_2, 830000);
	testPassed &= InputAttenuatorTest(slot, AWGHSB_CHAN_2, 1070000);
	testPassed &= OutputAttenuatorTest(slot, AWGHSB_CHAN_2, 1250000);
	if ( !isRFGenIQLimit1V )  // SPR 169084 - these tests trip the input protection circuit of the SGU
	{
		testPassed &= SystemCoaxAttenRelayTest(slot, AWGHSB_CHAN_2, 1430000);
	}
    testPassed &= UserCoaxAttenRelayTest(slot, AWGHSB_CHAN_2, 1550000);
  }

  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  
  // note that ABUS and CBUS tests do both channels together
  testPassed &= Test_Abus_Relays(slot, factoryTestMode, verbosemode, 1650000);
  testPassed &= Test_Cbus_Relays(slot, AWGHSB_CHAN_DUAL, factoryTestMode, verbosemode, 1890000);

  // Turn Modulation OFF for SGU generators only 
  UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}

UINT filter_relay_test(UINT slot, UINT pin, int testID)
{
  double pmu_volt_meas, pmu_volt_exp;
  bool testPassed = true;
  UINT filter;
  char buff[128];
  UINT pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;

  struct filter_info filter_data[AWGHSB_NUM_FILTERS] =
  {
    { AWGHSB_FILTER_50MHZ,
      AWGHSB_FILTER_RLY_50MHZ_OUT_POS, { "K71", "K152" },
      AWGHSB_FILTER_RLY_50MHZ_IN_POS,  { "K70", "K153" },
      AWGHSB_FILTER_RLY_50MHZ_OUT_NEG, { "K69", "K154" },
      AWGHSB_FILTER_RLY_50MHZ_IN_NEG,  { "K68", "K155" }
	},
    { AWGHSB_FILTER_70MHZ,
      AWGHSB_FILTER_RLY_70MHZ_OUT_POS, { "K73", "K160" },
      AWGHSB_FILTER_RLY_70MHZ_IN_POS,  { "K72", "K161" },
      AWGHSB_FILTER_RLY_70MHZ_OUT_NEG, { "K75", "K162" },
      AWGHSB_FILTER_RLY_70MHZ_IN_NEG,  { "K74", "K163" }
	},
    { AWGHSB_FILTER_100MHZ,
      AWGHSB_FILTER_RLY_100MHZ_OUT_POS, { "K79", "K158" },
      AWGHSB_FILTER_RLY_100MHZ_IN_POS,  { "K78", "K159" },
      AWGHSB_FILTER_RLY_100MHZ_OUT_NEG, { "K77", "K156" },
      AWGHSB_FILTER_RLY_100MHZ_IN_NEG,  { "K76", "K157" }
	},
    { AWGHSB_FILTER_BYPASS,
      AWGHSB_FILTER_RLY_BYPASS_OUT_POS, { "K81", "K166" },
      AWGHSB_FILTER_RLY_BYPASS_IN_POS,  { "K80", "K167" },
      AWGHSB_FILTER_RLY_BYPASS_OUT_NEG, { "K83", "K164" },
      AWGHSB_FILTER_RLY_BYPASS_IN_NEG,  { "K82", "K165" }
	}
  };

  // 2/18/08 Chuck Brooks SPR 118851 Set the filter enum conditionally
  if(AwgHsbIsSwgHsb(slot))
  {
	  filter_data[1].filter_type = AWGHSB_FILTER_10MHZ;
  }

  awghsb -> Connect(slot, pin, AWGHSB_CONN_ABUS_DIFF, 5.0, AWGHSB_FILTER_BYPASS, 0);
  awghsb -> SetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan1, 10.0);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
  //g_pmu->gate_on(g_slot, g_pmuChan1);
  //g_pmu->gate_on(g_slot, g_pmuChan2);
  filter = 0;
  bool firstTime=true;
  do
  {
    // select filter to test, set the
    // channel force DAC with a code of 0x7fff,
    // measure and compare for +5 volt +/- 20%
    // at ABUS 1 and report result

	connectAna(slot, true);
    awghsb -> SetFilter(slot, pin, filter_data[filter].filter_type);
    WaitWithSlotWrite(20000, slot);
    AwgHsbSetForceDacBits(slot, pin, 0x7fff);
    WaitWithSlotWrite(20000, slot);
    g_pmu->measure(g_slot, g_pmuChan1, &pmu_volt_meas);
    pmu_volt_exp = 5.0;
    sprintf(buff, "Filter Relay Test");
    testPassed &= tester -> DLog((firstTime)? testID : AWGHSBCK_AUTONUM , buff, pmu_volt_meas, (pmu_volt_exp * 0.80),
                                 (pmu_volt_exp * 1.20), U_V, "", slot, pin);
    firstTime=false;
    AwgHsbSetForceDacBits(slot, pin, 0x8000);
    WaitWithSlotWrite(20000, slot);
    // open output positive filter relay,
    // measure and compare for -5 volts +/- 20%
    // at ABUS 1 and report result

    awghsb -> OpenRelay(slot, pin, AWGHSB_FILTER_RLY, filter_data[filter].out_pos);
    WaitWithSlotWrite(20000, slot);
    AwgHsbSetForceDacBits(slot, pin, 0x7fff);
    WaitWithSlotWrite(20000, slot);
    g_pmu->measure(g_slot, g_pmuChan1, &pmu_volt_meas);
    pmu_volt_exp = -5.0;
    sprintf(buff, "%s Short Test", filter_data[filter].out_pos_ch_relay[(pin - 1)]);
    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, pmu_volt_meas, (pmu_volt_exp * 1.40),
                                 (pmu_volt_exp * 0.60), U_V, "", slot, pin);
    AwgHsbSetForceDacBits(slot, pin, 0x8000);
    WaitWithSlotWrite(20000, slot);
 
    // close output positive filter relay,
    // open input positive filter relay,
    // measure and compare for -5 volts
    // +/- 20% at ABUS 1 and report result

    awghsb -> CloseRelay(slot, pin, AWGHSB_FILTER_RLY, filter_data[filter].out_pos);
    awghsb -> OpenRelay(slot, pin, AWGHSB_FILTER_RLY, filter_data[filter].in_pos);
    WaitWithSlotWrite(20000, slot);
    AwgHsbSetForceDacBits(slot, pin, 0x7fff);
    WaitWithSlotWrite(20000, slot);
    g_pmu->measure(g_slot, g_pmuChan1, &pmu_volt_meas);
    pmu_volt_exp = -5.0;
    sprintf(buff, "%s Short Test", filter_data[filter].in_pos_ch_relay[(pin - 1)]);
    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, pmu_volt_meas, (pmu_volt_exp * 1.40),
                                 (pmu_volt_exp * 0.60), U_V, "", slot, pin);
    AwgHsbSetForceDacBits(slot, pin, 0x8000);
    WaitWithSlotWrite(20000, slot);

    // Set the channel force DAC with code of 0x8000,
    // measure and compare for +5 volt +/- 20%
    // at ABUS 3 and report result
	connectAna(slot, false);

    AwgHsbSetForceDacBits(slot, pin, 0x8000);
    WaitWithSlotWrite(20000, slot);
    g_pmu->measure(g_slot, g_pmuChan2, &pmu_volt_meas);
    pmu_volt_exp = 5.0;
    sprintf(buff, "Filter Relay Test");
    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, pmu_volt_meas, (pmu_volt_exp * 0.80),
                                 (pmu_volt_exp * 1.20), U_V, "", slot, pin);
    AwgHsbSetForceDacBits(slot, pin, 0x7fff);
    WaitWithSlotWrite(20000, slot);

    // open output negative filter relay
    // measure and compare for -5 volts
    // +/- 20% at ABUS 3 and report result

    awghsb -> OpenRelay(slot, pin, AWGHSB_FILTER_RLY, filter_data[filter].out_neg);
    WaitWithSlotWrite(20000, slot);
    AwgHsbSetForceDacBits(slot, pin, 0x8000);
    WaitWithSlotWrite(20000, slot);
    g_pmu->measure(g_slot, g_pmuChan2, &pmu_volt_meas);
    pmu_volt_exp = -5.0;
    sprintf(buff, "%s Short Test", filter_data[filter].out_neg_ch_relay[(pin - 1)]);
    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, pmu_volt_meas, (pmu_volt_exp * 1.40),
                                 (pmu_volt_exp * 0.60), U_V, "", slot, pin);
    AwgHsbSetForceDacBits(slot, pin, 0x7fff);
    WaitWithSlotWrite(20000, slot);

    // close output negative filter relay,
    // open input negative filter relay,
    // measure and compare for -5 volts +/- 20%
    // at ABUS 3 and report error

    awghsb -> CloseRelay(slot, pin, AWGHSB_FILTER_RLY, filter_data[filter].out_neg);
    awghsb -> OpenRelay(slot, pin, AWGHSB_FILTER_RLY, filter_data[filter].in_neg);
    WaitWithSlotWrite(20000, slot);
    AwgHsbSetForceDacBits(slot, pin, 0x8000);
    WaitWithSlotWrite(20000, slot);
    g_pmu->measure(g_slot, g_pmuChan2, &pmu_volt_meas);
    pmu_volt_exp = -5.0;
    sprintf(buff, "%s Short Test", filter_data[filter].in_neg_ch_relay[(pin - 1)]);
    testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, pmu_volt_meas, (pmu_volt_exp * 1.40),
                                 (pmu_volt_exp * 0.60), U_V, "", slot, pin);
    AwgHsbSetForceDacBits(slot, pin, 0x7fff);
    WaitWithSlotWrite(20000, slot);
    filter++; 
  } while (filter != AWGHSB_NUM_FILTERS);

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  awghsb -> Disconnect(slot, pin);

  g_pmu->open_relay_analog_bus_hi(g_slot, pmuPin, 1 ); 
  g_pmu->open_relay_analog_bus_hi(g_slot, pmuPin, 3 ); 
 
  g_testPassed &= testPassed;
  return testPassed;
}

UINT InputAttenuatorTest(UINT slot, UINT pin, int testID)
{
  double PmuVoltMeas, PmuVoltExp;
  double vop0, von0, ratio;
  double vop9, von9;
  bool testPassed = true;
  char buff[128];
  const char *pRelayNumber;

  // NOTE: the second relay is channel 2
  // Example: channel 1 - K51, channel 2 - K140

  // AWGHSB_ATTEN_IN_RLY_3DB_POS_IN,
  // "K51", "K140",
  // AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT,
  // "K60", "K133",
  // AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS,
  // "K53", "K132",
  // AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN,
  // "K61", "K139",
  // AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT,
  // "K49", "K137",
  // AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS,
  // "K57", "K141",
  // AWGHSB_ATTEN_IN_RLY_6DB_POS_IN,
  // "K50", "K131",
  // AWGHSB_ATTEN_IN_RLY_6DB_POS_OUT,
  // "K58", "K146",
  // AWGHSB_ATTEN_IN_RLY_6DB_POS_BYPASS,
  // "K54", "K147",
  // AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN,
  // "K47", "K134",
  // AWGHSB_ATTEN_IN_RLY_6DB_NEG_OUT,
  // "K62", "K144",
  // AWGHSB_ATTEN_IN_RLY_6DB_NEG_BYPASS,
  // "K65", "K128",

  // Setup the AwgHsb to connect the channel under test
  // to the ABUS in differential mode with a range of 5.0
  // volts, filter bypass and no external offset.

  awghsb -> Connect(slot, pin, AWGHSB_CONN_ABUS_DIFF, 5.0, AWGHSB_FILTER_BYPASS, 0);
  awghsb -> SetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan1, 10.0);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
  connectAna(slot, true);
  //g_pmu->gate_on(g_slot, g_pmuChan1);
  //g_pmu->gate_on(g_slot, g_pmuChan2);

  // set the force DAC to 0x7fff and measure the voltage
  // at CH+. Set the force DAC to 0x8000 and compare the
  // measured voltage for +5.0 volts +/- 20%

  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = 5.0;
  sprintf(buff, "Input Attenuator Bypass Relay Test");
  testPassed &= tester -> DLog(testID, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);

  // open the positive channel attenuator bypass relay for each attenuator,
  // only one at a time, set the force DAC to 0x7fff and measure the
  // voltage at CH+. Set the force DAC to 0x8000 and compare 
  // the measured voltage for -5.0 +/- 20%

  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K53";
  else
    pRelayNumber = "K132";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);

  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_POS_BYPASS);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_POS_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K54";
  else
    pRelayNumber = "K147";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);

  // set the force DAC to 0x8000 and measure the voltage
  // at CH-. Set the force DAC to 0x7fff and compare the
  // measured voltage for +5.0 volts +/- 20%
  connectAna(slot, false);
 
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 5.0;
  sprintf(buff, "Input Attenuator Bypass Relay Test");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);

  // open the negative channel attenuator bypass relay for each attenuator,
  // only one at a time, set the force DAC to 0x8000 and measure the
  // voltage at CH-. Set the force DAC to 0x7fff and compare 
  // the measured voltage for -5.0 +/- 20%

  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K57";
  else
    pRelayNumber = "K141";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_NEG_BYPASS);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_NEG_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K65";
  else
    pRelayNumber = "K128";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);

  // test for 3 dB of input attenuation
  connectAna(slot, true);
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_0DB);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &vop0);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &von0);
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_3DB);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &vop9);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &von9);
  ratio = (vop9 - von9) / (vop0 - von0);
  sprintf(buff, "Ch%d+ Input Attenuator Relay Test", pin);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, ratio, (0.708 * 0.90),
                               (0.708 * 1.10), U_NULL, "", slot, pin);

  // test for 6 dB of input attenuation

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_0DB);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &vop0);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &von0);
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_6DB);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &vop9);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &von9);
  ratio = (vop9 - von9) / (vop0 - von0);
  sprintf(buff, "Ch%d+ Input Attenuator Relay Test", pin);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, ratio, (0.501 * 0.90),
                               (0.501 * 1.10), U_NULL, "", slot, pin);

  // open the positive channel attenuator relay for each attenuator,
  // only one at a time, set the force DAC to 0x7fff and measure the
  // voltage at CH+. Set the force DAC to 0x8000 and compare 
  // the measured voltage for -5.0 +/- 20%

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB);
  WaitWithSlotWrite(20000, slot);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_POS_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K51";
  else
    pRelayNumber = "K140";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_POS_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K60";
  else
    pRelayNumber = "K133";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_POS_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_POS_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K50";
  else
    pRelayNumber = "K131";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_POS_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_POS_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K58";
  else
    pRelayNumber = "K146";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);

  // test for 3 dB of attenuation

  connectAna(slot, false);

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_0DB);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &vop0);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &von0);
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_3DB);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &vop9);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &von9);
  ratio = (vop9 - von9) / (vop0 - von0);
  sprintf(buff, "Ch%d- Input Attenuator Relay Test", pin);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, ratio, (0.708 * 0.90),
                               (0.708 * 1.10), U_NULL, "", slot, pin);

  // test for 6 dB of attenuation

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_0DB);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &vop0);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &von0);
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_6DB);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &vop9);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &von9);
  ratio = (vop9 - von9) / (vop0 - von0);
  sprintf(buff, "Ch%d- Input Attenuator Relay Test", pin);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, ratio, (0.501 * 0.90),
                               (0.501 * 1.10), U_NULL, "", slot, pin);

  // open the negative channel attenuator bypass relay for each attenuator,
  // only one at a time, set the force DAC to 0x8000 and measure the
  // voltage at CH-. Set the force DAC to 0x7fff and compare 
  // the measured voltage for -5.0 +/- 20%

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB);
  WaitWithSlotWrite(20000, slot);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K61";
  else
    pRelayNumber = "K139";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_NEG_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K49";
  else
    pRelayNumber = "K137";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_3DB_NEG_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K47";
  else
    pRelayNumber = "K134";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_NEG_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_1_RLY, AWGHSB_ATTEN_IN_RLY_6DB_NEG_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = -5.0;

  if ( pin == 1 )
    pRelayNumber = "K62";
  else
    pRelayNumber = "K144";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 1.40),
                               (PmuVoltExp * 0.60), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  awghsb -> Disconnect(slot, pin);
  g_testPassed &= testPassed;
  return testPassed;
}

UINT OutputAttenuatorTest(UINT slot, UINT pin, int testID)
{
  double PmuVoltMeas, PmuVoltExp;
  bool testPassed = true;
  char buff[128];
  const char *pRelayNumber;
  UINT pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;

  // NOTE: the second relay is channel 2
  // Example: channel 1 - K29, channel 2 - K88

  // AWGHSB_ATTEN_OUT_RLY_3DB_POS_IN,
  // "K29", "K88",
  // AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT,
  // "K20", "K118",
  // AWGHSB_ATTEN_OUT_RLY_3DB_POS_BYPASS,
  // "K33", "K87",
  // AWGHSB_ATTEN_OUT_RLY_3DB_NEG_IN,
  // "K12", "K67",
  // AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT,
  // "K10", "K110",
  // AWGHSB_ATTEN_OUT_RLY_3DB_NEG_BYPASS,
  // "K11", "K116",
  // AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN,
  // "K34", "K95",
  // AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT,
  // "K1", "K121",
  // AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS,
  // "K7", "K96",
  // AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN,
  // "K16", "K90",
  // AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT,
  // "K19", "K98",
  // AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS,
  // "K30", "K93",

  // Setup the AwgHsb to connect the channel under test
  // to the ABUS in differential mode with a range of 5.0
  // volts, filter bypass and no external offset.

  awghsb -> Connect(slot, pin, AWGHSB_CONN_ABUS_DIFF, 5.0, AWGHSB_FILTER_BYPASS, 0);
  awghsb -> SetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan1, 10.0);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 10.0);
  //g_pmu->gate_on(g_slot, g_pmuChan1);
  //g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(20000, slot);

  // Set the force DAC to 0x7fff, measure the voltage
  // at CH+ and set the force DAC to 0. Compare the
  // measured voltage for +5.0 volts +/- 20%

  connectAna(slot, true);
 
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = 5.0;
  sprintf(buff, "Output Attenuator Bypass Relay Test");
  testPassed &= tester -> DLog(testID, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Switch in the positive channel 50 ohm termination
  // resistor, set the force DAC to 0x7fff, measure the
  // voltage at CH+, set the force DAC to 0 and switch
  // out the positve channel 50 ohm termination resistor.
  // Compare measured voltage for +2.5 volts +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_COMP_SEL_RLY, AWGHSB_COMP_RLY_50_OHM_POS);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);

  PmuVoltExp = 2.5;

  if ( pin == 1 )
    pRelayNumber = "K40";
  else
    pRelayNumber = "K104";

  sprintf(buff, "50 Ohm Terminating Resistor and %s Opens Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);
  awghsb -> OpenRelay(slot, pin, AWGHSB_COMP_SEL_RLY, AWGHSB_COMP_RLY_50_OHM_POS);
  WaitWithSlotWrite(20000, slot);

  // Set the force DAC to 0x8000, measure the voltage
  // at CH- and set the force DAC to 0. Compare the
  // measured voltage for +5.0 volts +/- 20%
  connectAna(slot, false);

  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 5.0;
  sprintf(buff, "Output Attenuator Bypass Relay Test");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Switch in the negative channel 50 ohm termination
  // resistor, set the force DAC to 0x8000, measure the
  // voltage at CH-, set the force DAC to 0 and switch
  // out the negative channel 50 ohm termination resistor.
  // Compare measured voltage for +2.5 volts +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_COMP_SEL_RLY, AWGHSB_COMP_RLY_50_OHM_NEG);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 2.5;

  if ( pin == 1 )
    pRelayNumber = "K28";
  else
    pRelayNumber = "K117";

  sprintf(buff, "50 Ohm Termination Resistor and %s Opens Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);
  awghsb -> OpenRelay(slot, pin, AWGHSB_COMP_SEL_RLY, AWGHSB_COMP_RLY_50_OHM_NEG);
  WaitWithSlotWrite(20000, slot);

  // switch in 9 db of output attenuation, set
  // the force DAC to 0x7fff, measure the voltage
  // at CH+ and compare the measured voltage for
  // +1.77 volts +/- 20%
  connectAna(slot, true);
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, AWGHSB_ATTEN_9DB);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = 1.77;
  sprintf(buff, "Output Attenuator Relay Test");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "force DAC to 0x7fff", slot, pin);

  // set the force DAC to 0x8000, measure the voltage
  // at CH- and compare the measured voltage for +1.77
  // volts +/- 20%
  connectAna(slot, false);

  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 1.77;
  sprintf(buff, "Output Attenuator Relay Test");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "force DAC to 0x8000", slot, pin);

  // Set the force DAC to 0, set the output attenuators to 0 dB
  // and close the positive and negative output attenuator 3 dB
  // output relays. Open the 6 dB positive output attenuator bypass
  // relay. Set the force DAC to 0x7fff and measure the voltage at
  // CH+. Set the force DAC to 0 and compare the measured voltage
  // for 0.0 +/- 20%
  connectAna(slot, true);

  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, AWGHSB_ATTEN_0DB);
  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT);
  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K7";
  else
    pRelayNumber = "K96";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB positive output attenuator bypass relay.
  // Open the 3 dB positive output attenuator bypass relay.
  // Set the force DAC to 0x7fff and measure the voltage at
  // CH+. Set the force DAC to 0 and compare the measured
  // voltage for 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_POS_BYPASS);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_POS_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K33";
  else
    pRelayNumber = "K87";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);

  // Open the 6 dB negative output attenuator bypass relay. Set
  // the force DAC to 0x8000 and measure the voltage at CH-.
  // Set the force DAC to 0 and compare the measured voltage
  // for 0.0 +/- 20%
  connectAna(slot, false);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K30";
  else
    pRelayNumber = "K93";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB negative output attenuator bypass relay.
  // Open the 3 dB negative output attenuator bypass relay.
  // Set the force DAC to 0x8000 and measure the voltage at
  // CH-. Set the force DAC to 0 and compare the measured
  // voltage for 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_NEG_BYPASS);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_NEG_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K11";
  else
    pRelayNumber = "K116";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Switch in 9 dB of output attenuation, open the 6 dB
  // positive output attenuator input relay. Set the force
  // DAC to 0x7fff and measure the voltage at CH+. Set the
  // force DAC to 0 and compare the measured voltage
  // for 0.0 +/- 20%
  connectAna(slot, true);

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, AWGHSB_ATTEN_9DB);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K34";
  else
    pRelayNumber = "K95";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB positive output attenuator input relay.
  // Open the 6 dB positive output attenuator output relay.
  // Set the force DAC to 0x7fff and measure the voltage at
  // CH+. Set the force DAC to 0 and compare the measured
  // voltage for 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_POS_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K1";
  else
    pRelayNumber = "K121";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB positive output attenuator output relay.
  // Open the 3 dB positive output attenuator input relay.
  // Set the force DAC to 0x7fff and measure the voltage at
  // CH+. Set the force DAC to 0 and compare the measured
  // voltage for 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_POS_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_POS_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x7fff);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K29";
  else
    pRelayNumber = "K88";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Open the 6 dB negative output attenuator input relay. Set
  // the force DAC to 0x8000 and measure the voltage at CH-.
  // Set the force DAC to 0 and compare the measured voltage
  // for 0.0 +/- 20%
  connectAna(slot, false);

  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K16";
  else
    pRelayNumber = "K90";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB negative output attenuator input relay.
  // Open the 6 dB negative output attenuator output relay.
  // Set the force DAC to 0x8000 and measure the voltage at
  // CH-. Set the force DAC to 0 and compare the measured
  // voltage for 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_NEG_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K19";
  else
    pRelayNumber = "K98";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB negative output attenuator output relay.
  // Open the 3 dB negative output attenuator input relay.
  // Set the force DAC to 0x8000 and measure the voltage at
  // CH-. Set the force DAC to 0 and compare the measured
  // voltage for 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_6DB_NEG_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_NEG_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 0x8000);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K12";
  else
    pRelayNumber = "K67";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  g_pmu->disconnect_channel(g_slot, g_pmuChan1);

  // Open all the relays of the output attenuators.
  // Set PMU channel 1 to source 10 ma. Measure the
  // voltage at CH+. If the positive output attenuator
  // 3 dB output relay is not shorted the current source
  // will go into voltage compliance and clamp at 5.8 (phx clamp is fixed at 5.8)
  // volts +/- 20%

  double vClamp = 5.8; // phx clamp is fixed at 5.8
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, AWGHSB_ATTEN_OPEN);
  WaitWithSlotWrite(20000, slot);
  g_pmu->force(g_slot, g_pmuChan1, vClamp, vClamp, 0.010, 50.0e-3, DcvPmu::ForceCurrent);
  connectAna(slot, true);
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &PmuVoltMeas);

   PmuVoltExp =vClamp;

  if ( pin == 1 )
    pRelayNumber = "K20";
  else
    pRelayNumber = "K118";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);

  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  g_pmu->force(g_slot, g_pmuChan1, vClamp, vClamp, 0.0, 50.0e-3, DcvPmu::ForceCurrent);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Set PMU channel 2 to source 10 ma. Measure the
  // voltage at CH-. If the negative output attenuator
  // 3 dB output relay is not shorted the current source
  // will go into voltage compliance and clamp at 5.80 (phx clamp is fixed at 5.8)
  // volts +/- 20%

  g_pmu->force(g_slot, g_pmuChan2, vClamp, vClamp, 0.010, 50.0e-3, DcvPmu::ForceCurrent);
  connectAna(slot, false);
  g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &PmuVoltMeas);
  PmuVoltExp = vClamp;

  if ( pin == 1 )
    pRelayNumber = "K10";
  else
    pRelayNumber = "K110";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  g_pmu->force(g_slot, g_pmuChan2, vClamp, vClamp, 0.0, 50.0e-3, DcvPmu::ForceCurrent);
  g_pmu->gate_off(g_slot, g_pmuChan2);

   awghsb -> Disconnect(slot, pin);
  g_pmu->open_relay_analog_bus_hi(g_slot, pmuPin, 1 ); 
  g_pmu->open_relay_analog_bus_hi(g_slot, pmuPin, 3 ); 
  g_testPassed &= testPassed;
  return testPassed;
}

UINT SystemCoaxAttenRelayTest(UINT slot, UINT pin, int testID)
{
  double PmuVoltMeas, PmuVoltExp;
  bool testPassed = true;
  char buff[128];
  const char *pRelayNumber;
//  double zSys, scale;
  double scale;
  UINT pmuPin;

  // NOTE: the second relay is channel 2
  // Example: channel 1 - K2, channel 2 - K127

  // AWGHSB_ATTEN_SYS_OUT_RLY_6DB_IN,
  // "K2", "K127",
  // AWGHSB_ATTEN_SYS_OUT_RLY_6DB_OUT,
  // "K38", "K84",
  // AWGHSB_ATTEN_SYS_OUT_RLY_6DB_BYPASS,
  // "K5", "K111",
  // AWGHSB_ATTEN_SYS_OUT_RLY_3DB_IN,
  // "K46", "K122",
  // AWGHSB_ATTEN_SYS_OUT_RLY_3DB_OUT,
  // "K31", "K99",
  // AWGHSB_ATTEN_SYS_OUT_RLY_3DB_BYPASS,
  // "K39", "K94",

  // check to see if the system coaxial connector
  // is connected to a generator
  
  if ( (zSys < 25) || (zSys > 75) )
    scale = 1;

  else 
    scale = (50.0 + zSys)/zSys;

  pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;
  connectAna( slot, (pin == AWGHSB_CHAN_1) ? true :  false);

  // Setup the AwgHsb to connect the channel system coax
  // output signal to the ABUS with a range of 2.5 volts,
  // filter bypass and no external offset. Close the
  // AWGHSB_COAX_SEL_RLY_SYS_ABUS relay.

  awghsb -> Connect(slot, pin, AWGHSB_CONN_COAX_SYS, 2.5, AWGHSB_FILTER_BYPASS, 0);
  awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_ABUS);
  awghsb -> SetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
  WaitWithSlotWrite(20000, slot);
  g_pmu->set_measure_mode_voltage(g_slot, pmuPin, 10.0);
 
  //g_pmu->gate_on(g_slot, pmuPin);
  //WaitWithSlotWrite(20000, slot);

  // set the force DAC to 13107. Measure the voltage
  // at the system coax output then set the force DAC
  // to 0. System scaled coax output should be about
  // 2.0 volts +/- 20%

  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltMeas *= scale;
  PmuVoltExp = 2.0;
  sprintf(buff, "System Coax Output Bypass Relay Test");
  testPassed &= tester -> DLog(testID, buff, PmuVoltMeas, (PmuVoltExp * 0.75),
                               (PmuVoltExp * 1.25), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // switch in 9 dB of attenuation and set the force
  // DAC to 13107. Measure the voltage at the system
  // coax output then set the force DAC to 0. System
  // scaled coax output should be about 0.71 volts
  // +/- 20%

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltMeas *= scale;
  PmuVoltExp = 0.71;
  sprintf(buff, "System Coax Output Attenuator Relay Test");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.75),
                               (PmuVoltExp * 1.25), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Switch in 0 dB of attenuation. Close the 3 dB attenuator output relay.
  // Open the 6 dB attenuator bypass relay and set the force DAC to 13107.
  // Measure the voltage at the system coax output and set to force DAC to 0.
  // The voltage at the system coax output should be 0.0 volts +/- 20%

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_0DB);
  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_3DB_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_6DB_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K5";
  else
    pRelayNumber = "K111";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB attenuator bypass relay. Open the 3 dB
  // attenuator bypass relay. Set the force DAC to 13107
  // and measure the voltage at the system coax output. Set
  // the force DAC to 0. The voltage at the system
  // coax output should be 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_6DB_BYPASS);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_3DB_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K39";
  else
    pRelayNumber = "K94";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Switch in 9 dB of attenuation. Open the 6 dB attenuator input relay.
  // Set the force DAC to 13107. Measure the voltage at the system coax
  // output and set to force DAC to 0. The voltage at the system
  // coax output should be 0.0 volts +/- 20%

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_6DB_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K2";
  else
    pRelayNumber = "K127";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB attenuator input relay. Open the 6 dB
  // attenuator output relay. Set the force DAC to 13107
  // and measure the voltage at system coax output. Set
  // the force DAC to 0. The voltage at the system
  // coax output should be 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_6DB_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_6DB_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K38";
  else
    pRelayNumber = "K84";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB attenuator output relay. Open the 3 dB
  // attenuator input relay. Set the force DAC to 13107
  // and measure the voltage at the system coax output. Set
  // the force DAC to 0. The voltage at the system
  // coax outoput should be 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_6DB_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_3DB_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K46";
  else
    pRelayNumber = "K122";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Open all the relays of the system coax output attenuators.
  // Set the appropriate PMU channel to source 10 ma. Measure the
  // voltage at the system coax output. If the system coax output
  // attenuator 3 dB output relay is not shorted the current source
  // will go into voltage compliance and clamp at 5.80 (phx clamp is fixed at 5.8) volts +/- 20%
  // with no load or (zSys * 10ma) if a generator is connected. Then
  // close the system coax output attenuator 3 dB output relay
  // and open the AWGHSB_COAX_SEL_RLY_SYS_OUT relay and perform the
  // same short circuit test as above. Finally, close the
  // AWGHSB_COAX_SEL_RLY_SYS_OUT relay and open the AWGHSB_COAX_SEL_RLY_SYS_ABUS
  // relay and perform the compliance short circuit test as above.

  double vClamp = 5.8; // phx clamp is fixed at 5.8

	if ( !awghsb->GetBoard(slot)->IsRFGenIQLimit1V() )  // SPR 169084 - these tests trip the input protection circuit of the SGU
	{
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
		WaitWithSlotWrite(20000, slot);
		g_pmu->disconnect_channel(g_slot, pmuPin);
		g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.010, 50.0e-3, DcvPmu::ForceCurrent);
		connectAna(slot, ( pin== AWGHSB_CHAN_1) ? true : false);
		g_pmu->gate_on(g_slot, pmuPin);
		 WaitWithSlotWrite(20000, slot);
		g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);

		double loLimit,upLimit;
		int testInc=0; // using this to have a unique test ID.
		int CurrentTestID=DCV::GenericDlog::getTestID(); // save the current testID
		testID=CurrentTestID;
		if ( scale == 1)
		{	
			PmuVoltExp = vClamp;
		loLimit = PmuVoltExp*0.8;
		upLimit = PmuVoltExp*1.2;
		testInc=0;
		} 
		else
		{	  
			PmuVoltExp = (zSys * 0.010);
		loLimit = 0.4;
		upLimit = 0.7;
		testInc= -10; // increment by 10
		}
		if ( pin == 1 )
			pRelayNumber = "K31";
		else
			pRelayNumber = "K99";

		sprintf(buff, "%s Short Test", pRelayNumber);
		testPassed &= tester -> DLog((AWGHSBCK_AUTONUM + testInc), buff, PmuVoltMeas, loLimit,
																 upLimit, U_V, "Raw Pmu Meas", slot, pin);
		testPassed &= tester -> DLog(AWGHSBCK_AUTONUM  , buff, PmuVoltMeas/PmuVoltExp, 0.8,
																 1.20, U_NULL, "Ratio from expected", slot, pin);
		testID+= (2*(-AWGHSBCK_AUTONUM));
		g_pmu->disconnect_channel(g_slot, pmuPin);
		g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.0, 50.0e-3, DcvPmu::ForceCurrent);
		WaitWithSlotWrite(20000, slot);
		g_pmu->gate_off(g_slot, pmuPin);
		WaitWithSlotWrite(20000, slot);


		awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_4_RLY, AWGHSB_ATTEN_SYS_OUT_RLY_3DB_OUT);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		WaitWithSlotWrite(20000, slot);
		WaitWithSlotWrite(20000, slot);
		g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.010, 50.0e-3, DcvPmu::ForceCurrent);
		connectAna(slot, ( pin== AWGHSB_CHAN_1) ? true : false);
		g_pmu->gate_on(g_slot, pmuPin);
		WaitWithSlotWrite(20000, slot);
		g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);

		if ( pin == 1 )
			pRelayNumber = "K22";
		else
			pRelayNumber = "K97";

		sprintf(buff, "%s Short Test", pRelayNumber);
		testPassed &= tester -> DLog( AWGHSBCK_AUTONUM , buff, PmuVoltMeas, loLimit,
																 upLimit, U_V, "Raw Pmu Meas", slot, pin);
		testPassed &= tester -> DLog( AWGHSBCK_AUTONUM , buff, PmuVoltMeas/PmuVoltExp, 0.8,
																 1.20, U_NULL, "Ratio from expected", slot, pin);
	} // if ( !IsSGU )

  testID+= (2*(-AWGHSBCK_AUTONUM));
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.0, 50.0e-3, DcvPmu::ForceCurrent);
  WaitWithSlotWrite(20000, slot);
  g_pmu->gate_off(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);

  awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_ABUS);
  WaitWithSlotWrite(20000, slot);
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.010, 50.0e-3, DcvPmu::ForceCurrent);
  connectAna(slot, ( pin== AWGHSB_CHAN_1) ? true : false);
  WaitWithSlotWrite(20000, slot);
  g_pmu->gate_on(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = vClamp; //5.80;

  if ( pin == 1 )
    pRelayNumber = "K15";
  else
    pRelayNumber = "K124";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog( AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  testID+= (2 * (-AWGHSBCK_AUTONUM)); // at this point the testID has been incremented.
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.0, 50.0e-3, DcvPmu::ForceCurrent);
  WaitWithSlotWrite(20000, slot);
  g_pmu->gate_off(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);

  awghsb -> Disconnect(slot, pin);
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, 1 );  
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, 3 );  

  g_testPassed &= testPassed;
  return testPassed;
}

UINT UserCoaxAttenRelayTest(UINT slot, UINT pin, int testID)
{
  double PmuVoltMeas, PmuVoltExp;
  bool testPassed = true;
  char buff[128];
  const char *pRelayNumber;
  double zUser, scale;

  UINT pmuPin = ( pin== AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;
  
  // NOTE: the second relay is channel 2
  // Example: channel 1 - K27, channel 2 - K103

  // AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN,
  // "K27", "K103",
  // AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT,
  // "K41", "K115",
  // AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS,
  // "K14", "K113",
  // AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN,
  // "K44", "K112",
  // AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT,
  // "K4", "K89",
  // AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS,
  // "K37", "K123",

  // check to see if the user coaxial connector
  // is connected to a generator

  ChkGenUser(slot, pin, &zUser);

  if ( (zUser < 25) || (zUser > 75) )
    scale = 1;

  else 
    scale = (50.0 + zUser)/zUser;

  // Setup the AwgHsb to connect the channel user coax
  // output signal to the ABUS with a range of 2.5 volts,
  // filter bypass and no external offset. Close the
  // AWGHSB_COAX_SEL_RLY_USER_ABUS relay.

  awghsb -> Connect(slot, pin, AWGHSB_CONN_COAX_USER, 2.5, AWGHSB_FILTER_BYPASS, 0);
  awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_USER_ABUS);
  awghsb -> SetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
  WaitWithSlotWrite(20000, slot);
  g_pmu->set_measure_mode_voltage(g_slot,pmuPin , 10.0);
  connectAna(slot, ( pin== AWGHSB_CHAN_1) ? true : false);
  //g_pmu->gate_on(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);

  // set the force DAC to 13107. Measure the voltage
  // at the user coax output then set the force DAC
  // to 0. User scaled coax output should be about 
  // 2.0 volts +/- 20%

  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltMeas *= scale;
  PmuVoltExp = 2.0;
  sprintf(buff, "User Coax Output Bypass Relay Test");
  testPassed &= tester -> DLog(testID , buff, PmuVoltMeas, (PmuVoltExp * 0.75),
                               (PmuVoltExp * 1.25), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Switch in 9 dB of attenuation and set the force
  // DAC to 13107. Measure the voltage at the user
  // coax output then set the force DAC to 0. User
  // scaled coax output should be about 0.71 volts
  // +/- 20%
 
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_9DB);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltMeas *= scale;
  PmuVoltExp = 0.71;
  sprintf(buff, "User Coax Output Attenuator Relay Test");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.75),
                               (PmuVoltExp * 1.25), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);
  
  // Switch in 0 dB of attenuation. Close the 3 dB attenuator output relay.
  // Open the 6 dB attenuator bypass relay and set the force DAC to 13107.
  // Measure the voltage at the user coax output and set to force DAC to 0.
  // The voltage at the user coax output should be 0.0 volts +/- 20%

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_0DB);
  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K14";
  else
    pRelayNumber = "K113";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB attenuator bypass relay. Open the 3 dB
  // attenuator bypass relay. Set the force DAC to 13107
  // and measure the voltage at the user coax output. Set
  // the force DAC to 0. The voltage at the user
  // coax output should be 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_6DB_BYPASS);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_3DB_BYPASS);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K37";
  else
    pRelayNumber = "K123";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Switch in 9 dB of attenuation. Open the 6 dB attenuator input relay.
  // Set the force DAC to 13107. Measure the voltage at the user coax
  // output and set to force DAC to 0. The voltage at the user
  // coax output should be 0.0 volts +/- 20%

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_9DB);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K27";
  else
    pRelayNumber = "K103";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB attenuator input relay. Open the 6 dB
  // attenuator output relay. Set the force DAC to 13107
  // and measure the voltage at user coax output. Set
  // the force DAC to 0. The voltage at the user
  // coax output should be 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_6DB_IN);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K41";
  else
    pRelayNumber = "K115";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  // Close the 6 dB attenuator output relay. Open the 3 dB
  // attenuator input relay. Set the force DAC to 13107
  // and measure the voltage at the user coax output. Set
  // the force DAC to 0. The voltage at the user
  // coax output should be 0.0 +/- 20%

  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_6DB_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_3DB_IN);
  WaitWithSlotWrite(20000, slot);
  AwgHsbSetForceDacBits(slot, pin, 13107);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = 0.0;

  if ( pin == 1 )
    pRelayNumber = "K44";
  else
    pRelayNumber = "K112";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp - 0.20),
                               (PmuVoltExp + 0.20), U_V, "", slot, pin);
  AwgHsbSetForceDacBits(slot, pin, 0);
  WaitWithSlotWrite(20000, slot);

  g_pmu->gate_off(g_slot, pmuPin);
  g_pmu->disconnect_channel(g_slot, pmuPin);

  // Open all the relays of the user coax output attenuators.
  // Set the appropriate PMU channel to source 10 ma. Measure the
  // voltage at the user coax output. If the user coax output
  // attenuator 3 dB output relay is not shorted the current source
  // will go into voltage compliance and clamp at 5.8 (phx clamp is fixed at 5.8) volts +/- 20%
  // with no load or (zUser * 10ma) if a generator is connected. Then
  // close the user coax output attenuator 3 dB output relay
  // and open the AWGHSB_COAX_SEL_RLY_USER_ABUS relay and perform
  // the compliance short circuit test as above.

  double vClamp = 5.8; // phx clamp is fixed at 5.8
  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
  WaitWithSlotWrite(20000, slot);
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.010, 50.0e-3, DcvPmu::ForceCurrent);
  connectAna(slot, ( pin== AWGHSB_CHAN_1) ? true : false);
  g_pmu->gate_on(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);
  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);

  double loLimit,upLimit;
  int testInc=0; // using this to have a unique test ID.
  int CurrentTestID=DCV::GenericDlog::getTestID(); // save the current testID
  testID=CurrentTestID;

  if ( scale == 1)
  {	
    PmuVoltExp = vClamp;
    loLimit = PmuVoltExp*0.8;
    upLimit = PmuVoltExp*1.2;
    testInc=0; 
  } 
  else
  {	  
    PmuVoltExp = (zUser * 0.010);
    loLimit = 0.4;
    upLimit = 0.7;
    testInc=-10;// increment by 10
  }

  if ( pin == 1 )
    pRelayNumber = "K4";
  else
    pRelayNumber = "K89";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog( (AWGHSBCK_AUTONUM + testInc), buff, PmuVoltMeas, loLimit,
                               upLimit, U_V, "Raw Pmu Meas", slot, pin);
  testPassed &= tester -> DLog( AWGHSBCK_AUTONUM , buff, PmuVoltMeas/PmuVoltExp, 0.8,
                               1.20, U_NULL, "Ratio from expected", slot, pin);
  testID+= (2*(-AWGHSBCK_AUTONUM));
  g_pmu->disconnect_channel(g_slot, pmuPin);
  g_pmu->gate_off(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.0, 50.0e-3, DcvPmu::ForceCurrent);
  WaitWithSlotWrite(20000, slot);
  
  awghsb -> CloseRelay(slot, pin, AWGHSB_ATTEN_3_RLY, AWGHSB_ATTEN_USER_OUT_RLY_3DB_OUT);
  awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_USER_ABUS);

  WaitWithSlotWrite(20000, slot);
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.010, 50.0e-3, DcvPmu::ForceCurrent);
  WaitWithSlotWrite(20000, slot);
  connectAna(slot, ( pin== AWGHSB_CHAN_1) ? true : false);
  WaitWithSlotWrite(20000, slot);
  g_pmu->gate_on(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);

  g_pmu->measure(g_slot, pmuPin, &PmuVoltMeas);
  PmuVoltExp = vClamp;

  if ( pin == 1 )
    pRelayNumber = "K3";
  else
    pRelayNumber = "K85";

  sprintf(buff, "%s Short Test", pRelayNumber);
  testPassed &= tester -> DLog( AWGHSBCK_AUTONUM, buff, PmuVoltMeas, (PmuVoltExp * 0.80),
                               (PmuVoltExp * 1.20), U_V, "", slot, pin);
  testID+= (2 * (-AWGHSBCK_AUTONUM));
  g_pmu->disconnect_channel(g_slot, pmuPin);
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, 0.0, 50.0e-3, DcvPmu::ForceCurrent);
  WaitWithSlotWrite(20000, slot);
  g_pmu->gate_off(g_slot, pmuPin);
  WaitWithSlotWrite(20000, slot);

  awghsb -> Disconnect(slot, pin);
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, 1 );  
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, 3 );  

  g_testPassed &= testPassed;
  return testPassed;
}

// SSBA relays K0, K8, K9
// PHX thctl K39,K38,K26
static void SsbaAbus1Abus2(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x10000 );  //LO FORCE To Lo SENSE K26
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
	  else{
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x10000 );  //LO FORCE To Lo SENSE K26
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
  }
  else{
	  int ssbaRelays = SBA_RELAY_LO_FORCE_ANA1;
	  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K8
	  ssbaRelays = SBA_RELAY_LO_SENSE_ANA2;
	  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K9
	  ssbaRelays = SBA_KELVIN_LO;
	  sba->SetKelvinRelay(slot, (SBA_KELVIN_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K0
  }
}

// SSBA relays K1, K12, K13
// PHX thctl K36,K37,K22
static void SsbaAbus3Abus4(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 3 );  //HI_FORCE_ANA2  K36
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 4 );  //HI_FORCE_ANA3  K37
	  }
	  else{
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 3 );  //HI_FORCE_ANA2  K36
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 4 );  //HI_FORCE_ANA3  K37
	  }
  }
  else{
  int ssbaRelays = SBA_RELAY_HI_FORCE_ANA3;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K12
  ssbaRelays = SBA_RELAY_HI_SENSE_ANA4;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K13
  ssbaRelays = SBA_KELVIN_HI;
  sba->SetKelvinRelay(slot, (SBA_KELVIN_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K1
  }
}

// SSBA relays K1, K10, K13
// PHX thctl K34, K37, K22
static void SsbaAbus1Abus4(UINT slot, BOOL connect)
{  
  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 4 );  //HI_FORCE_ANA2  K37
	  }
	  else{
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x10000 );  //Hi FORCE To Hi SENSE K22
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 4 );  //HI_FORCE_ANA2  K37
	  }
  }
  else{
  int ssbaRelays = SBA_RELAY_HI_FORCE_ANA1;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K10
  ssbaRelays = SBA_RELAY_HI_SENSE_ANA4;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K13
  ssbaRelays = SBA_KELVIN_HI;
  sba->SetKelvinRelay(slot, (SBA_KELVIN_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K1
  }
}

// SSBA relays K1, K11, K12
/*static void SsbaAbus2Abus3(UINT slot, BOOL connect)
{  
  int ssbaRelays = SBA_RELAY_HI_SENSE_ANA2;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K11
  ssbaRelays = SBA_RELAY_HI_FORCE_ANA3;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K12
  ssbaRelays = SBA_KELVIN_HI;
  sba->SetKelvinRelay(slot, (SBA_KELVIN_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K1
}
*/

// connect relays K9, K15 (Ana2 to GND)
static void SsbaAbus2GND(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if(connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_FORCE_ANA1  K38
		 
	  }
	  else {
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_FORCE_ANA1  K38
	  }
  }
  else{
	  int  ssbaRelays = SBA_RELAY_LO_SENSE_ANA2;
	  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K9
	  ssbaRelays = SBA_RELAY_LO_SENSE_GND;
	  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K15
	  
  }
}

// SSBA relays K4, K10 (Force Hi to ABUS1), K5, K9, K11, K15 (Sense Hi to GND)
// PHX thctl  K35, K38, K28 (Sense Hi to GND)
static void SsbaCalForceHiSenseHi(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if(connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 2 );  //HI_SENSE_ANA2  K35
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_SENSE_ANA2  K38
	  }
	  else{
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 2 );  //HI_SENSE_ANA2  K35
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_SENSE_ANA2  K38
	  }
  }
  else{
  if(connect)
    sba->ConnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_HIGH);          // Connect SSBA relays K4, K10

  else
    sba->DisconnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_HIGH);       // Disconnect SSBA relays K4, K10

  int ssbaRelays = SBA_RELAY_HI_SENSE_CAL;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K5
  ssbaRelays = SBA_RELAY_LO_SENSE_ANA2;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K9
  ssbaRelays = SBA_RELAY_HI_SENSE_ANA2;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K11
  ssbaRelays = SBA_RELAY_LO_SENSE_GND;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K15
  }
}

// SSBA relays K3, K8 (Force Lo to ABUS1), K2, K15 (Sense Lo to GND)
// Phx Thctl relays k34,k39(Force Lo to Abus1), K28(Sense Lo to GND)
static void SsbaCalForceLoSenseLo(UINT slot, BOOL connect)
{
  if (g_sysPhx){ 
	  if (connect){
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  //g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
	  else{
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 0x40000 );  //BLS_GND  K28
		  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
		  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
		  //g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 2 );  //LO_FORCE_ANA2  K38
	  }
  }
  else{
  if(connect)
    sba->ConnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_LOW);           // Connect SSBA relays K3, K8

  else
    sba->DisconnectAnalogToCal(slot, ABUS_LINE_1, CAL_FORCE_LOW);        // Disconnect SSBA relays K3, K8

  int ssbaRelays = SBA_RELAY_LO_SENSE_CAL;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K2
  ssbaRelays = SBA_RELAY_LO_SENSE_GND;
  sba->SetCalBusRelay(slot, (SBA_CAL_RELAY_SET) ssbaRelays, connect ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN); // SSBA relay K15
  }
}

//---------------------------------------------------------------------------------------------
//
//  Test_Abus_Relays - This function tests all Analog bus connect relays
//
//---------------------------------------------------------------------------------------------

UINT Test_Abus_Relays(UINT slot, BOOL factoryTestMode, BOOL verbosemode, int testID) 
{
  bool testPassed = true;
  char buff[128];
  double result;
  double compliance;

  awghsb -> BoardInit(slot, FALSE, FALSE);
  WaitWithSlotWrite(20000, slot);

  ////////// Bus tests //////////

  compliance = 5.8; // this will match Phx (thctl pmu clamp)
  double high_limit = compliance * 1.2;
  double low_limit = compliance * 0.8;

  g_pmu->force(g_slot, g_pmuChan1, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, true);

  g_pmu->gate_on(g_slot, g_pmuChan1);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan1, 2.5);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus Bus test, ABUS1, PMU ch. 1");
  testPassed &= tester -> DLog(testID, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);

  g_pmu->force(g_slot, g_pmuChan2, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, false);

  g_pmu->gate_on(g_slot, g_pmuChan2);
  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan2, 2.5);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &result);
  sprintf(buff, "Abus Bus test, ABUS3, PMU ch. 2");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);

  // Bus tests with Cal force/sense - SSBA relays involved here


  //            close Force
  //VI Ch1F ----/|----------ANA1---+--------------------------------------------+ ANA1
  //                               |
  //  Ch1S-----/ -----------ANA2-- | ---------------------+---------------------+ ANA2
  //          Open Sense           |                      |
  //                               |                      |
  //                               |                      |
  //                     SBA       /close Force Lo(k8)    /close sense Lo(k9)
  //                               |                      |
  //                               +----------/|----------+
  //                                        close kelvinLo (k0)


  g_pmu->force(g_slot, g_pmuChan1, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, true);

  // ABUS2 - SSBA relays K0, K8, K9 (analog bus 1 to analog bus 2)

  SsbaAbus1Abus2(sbaSlot, TRUE);
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus Bus test, ABUS2, PMU ch. 1");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  SsbaAbus1Abus2(sbaSlot, FALSE);
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);

  g_pmu->force(g_slot, g_pmuChan2, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, false);

  // ABUS4 - SSBA relays K1, K12, K13 (analog bus 3 to analog bus 4)

  //            close Force
  //VI Ch2F ----/|----------ANA3---+-------------------------------------------------------------+ ANA3
  //                               |
  //  Ch2S-----/ -----------ANA4-- | ---------------------+---------------------+ ANA4
  //          Open Sense           |                      |
  //                               |                      |
  //                               |                      |
  //                     SBA       /cls FLo(k12)          /cls SLo(k13)
  //                               |                      |
  //                               +----------/|----------+
  //                                        cls kelvinLo (k1)


  SsbaAbus3Abus4(sbaSlot, TRUE);
  g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &result);
  sprintf(buff, "Abus Bus test, ABUS4, PMU ch. 2");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan2);
  SsbaAbus3Abus4(sbaSlot, FALSE);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);

  g_pmu->force(g_slot, g_pmuChan1, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, true);

  // Connect SSBA relays K4, K10 - Cal Force Hi via ABUS1

  //            close Force
  //VI Ch1F ----/|----------ANA1---+--------------------------------------------+ ANA1
  //                               |
  //   Ch1S ----/ ----------ANA2-- | -------------------------------------------+ ANA2
  //          Open Sense           |                       
  //                               |         
  //                               |                    +-----------------------+CAL_FORCE_HI
  //                               |                    |  
  //                               |                    |  
  //                     SBA       /cls F_Hi(k10)       / cls CAL_F_Hi(k4)   
  //                               |                    |  
  //                               |                    |
  //                               +--------------------+                      
 
  if (!g_sysPhx)
  sba -> ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);          // Connect SSBA relays K4, K10
  
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus Bus test, Cal Force Hi via ABUS1");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Connect SSBA relays K3, K8 - Cal Force Lo via ABUS1

 //            close Force
  //VI Ch1F ----/|----------ANA1---+--------------------------------------------+ ANA1
  //                               |
  //   Ch1S ----/ ----------ANA2-- | -------------------------------------------+ ANA2
  //          Open Sense           |                       
  //                               |         
  //                               |                    +-----------------------+CAL_FORCE_LO
  //                               |                    |  
  //                               |                    |  
  //                     SBA       /cls F_Hi(k8)        / cls CAL_F_LO(k3)   
  //                               |                    |  
  //                               |                    |
  //                               +--------------------+                      
 
  if (g_sysPhx){
	  g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 3 );  //Open k36
	  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
	  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
  }
  else{
  sba -> DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);       // Disconnect SSBA relays K4, K10
  sba -> ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);           // Connect SSBA relays K3, K8
  }
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus Bus test, Cal Force Lo via ABUS1");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  if (g_sysPhx){
	  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
	  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
  }
  else  
  sba -> DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);        // Disconnect SSBA relays K3, K8
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);

  ////////// End Bus tests //////////

  ////////// ABUS1 to Channel 1+ - test relays K8, K9 //////////

  g_pmu->force(g_slot, g_pmuChan1, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, true);

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);
  awghsb -> SetOffsetReference(slot, AWGHSB_CHAN_DUAL, AWGHSB_OFFSET_GND, 0);

  // close relays K20, K10, K118 and K110 to provide a 151.2 ohm
  // load. At 4.0 ma, a 605 mv voltage will be produced
  // Close K8, K9

  awghsb->CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT); // Close K20
  awghsb->CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT); // Close K118
  awghsb->CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT); // Close K10
  awghsb->CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT); // Close K110
  awghsb->CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);             // Close K8
  awghsb->CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS1_POS);   // Close K9
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 1+ test, K8, K9 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K8

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);             // Open K8
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 1+ test, K8 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Close K8 again, open K9

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);            // Close K8
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS1_POS);   // Open K9
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 1+ test, K9 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Re-open K8

  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);             // Open K8

  ////////// End ABUS1 to Channel 1+ test //////////

  ////////// ABUS3 to Channel 1- - test relays K35 and K36 //////////

  g_pmu->force(g_slot, g_pmuChan2, compliance, compliance, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, false);

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

  // Close K35, K36

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS3_NEG);  // Close K36
  g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &result);
  sprintf(buff, "Abus to Channel 1- test, K35, K36 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan2);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K35

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);             // Open K35
  g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &result);
  sprintf(buff, "Abus to Channel 1- test, K35 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan2);

  // Close K35 again, open K36

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS3_NEG);   // Open K36
  g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &result);
  sprintf(buff, "Abus to Channel 1- test, K36 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan2);

  // Re-open K35

  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);             // Open K35

  ////////// End ABUS3 to Channel 1- test ////////// 

 //            close Force
  //VI Ch1F ----/|----------ANA1---+-----------------------------------------------------+--------+ ANA1
  //                                                                                     |
  //                                              GND---- K15------K9-------+ ANA2       |
  //                                                                        |            |
  //                                                                        |  <--AWG--> |          AWG
  //                                                                        |            |    <--------------->
  //                                                                        |            |
  //                                                                        +-----k135---+----K91---+--K92---+--151.2Ohm
  //                                                        
  //                                                          




  ////////// ABUS2 to Channel 2+ - test relays K92, K91 and K135 //////////
  // the following is the original way.
 //            close Force
  //VI Ch2F ----/|----------ANA3---+-------------------------------------------------------------+ ANA3
  //                               |
  //                               |      ----------------+-----------------+ ANA2
  //          Open Sense           |                      |                 |           <--------AWG-------->
  //                               |                      |                 |     
  //                               |                      |                 |           ANA1 
  //                     SBA       /cls FLo(k12)          /cls SLo(k11)     |            |
  //                               |                      |                 +-----k135---+----K91---+--K92---+--151.2Ohm
  //                               +----------/|----------+
  //                                        cls kelvinLo (k1)

  g_pmu->force(g_slot, g_pmuChan1, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, true);

  // SsbaAbus2Abus3(sbaSlot, TRUE);                                             // Close SSBA relays K1, K11, K12
  SsbaAbus2GND(sbaSlot, TRUE);                                             // Close SSBA relays K9, K15

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

                      // Close K135, K92, K91
  // Close K92, K91

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);              // Close K92
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS1_POS);    // Close K91
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 2+ test, K92, K91 closed and K135 Open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K92

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);               // Open K92
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 2+ test, K92 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

   // Open K91 Close K92

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);               // Close K92
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS1_POS);     // Open K91
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 2+ test, K91 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Open K91, open K92, close K135
  high_limit = 0.1;
  low_limit = -0.1;

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS1_POS);     // Open K91
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);              //  Open K92
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_ABUS2_ABUS1);   // Close K135
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "GND Test , Open K91,K92 and close K135");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  
  // Re-open K92, K135

  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);               // Open K92
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_ABUS2_ABUS1);   // Open K135
  //  SsbaAbus2Abus3(sbaSlot, FALSE);                                             // Open SSBA relays K1, K11, K12
  SsbaAbus2GND(sbaSlot, FALSE);                                             // Close SSBA relays K1, K11, K12
  high_limit = (compliance + 0.5);
  low_limit = (compliance - 0.5);

  ////////// End ABUS2 to Channel 2+ test - test relays K92, K91 and K135 //////////

  ////////// ABUS4 to Channel 2- - test relays K120, K43 and K106; use SSBA relays K1, K12, K13 //////////


 //            close Force
  //VI Ch1F ----/|----------ANA1---+-------------------------------------------------------------+ ANA1
  //                               |
  //                               |     -----------------+-----------------+ ANA4
  //          Open Sense           |                      |                 | 
  //                               |                      |                 |      <--------AWG-------->
  //                               |                      |                 | 
  //                     SBA       /cls Fhi(k10)          /cls Shi(k13)     | 
  //                               |                      |                 +-----k43---+----K106---+--K120---+--151.2Ohm
  //                               +----------/|----------+
  //                                        cls kelvinHi (k1)


   g_pmu->force(g_slot, g_pmuChan1, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent);
   connectAna(slot, true);

  SsbaAbus1Abus4(sbaSlot, TRUE);                                             // Close SSBA relays K1, K10, K13

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

  // Close K43, K120, K106

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_ABUS4_ABUS3);  // Close K43
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS3_NEG);    // Close K106
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 2- test, K120, K43, K106 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K120

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);               // Open K120
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 2- test, K120 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Close K120 again, open K106

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS3_NEG);     // Open K106
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 2- test, K106 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Close K106 again, open K43

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS3_NEG);    // Close K106
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_ABUS4_ABUS3);   // Open K43
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 2- test, K43 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // All done - re-open K120, K106

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_ABUS3_NEG);     // Open K106
  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);               // Open K120
  SsbaAbus1Abus4(sbaSlot, FALSE);                                             // Open SSBA relays K1, K10, K13
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);

  ////////// End ABUS4 to Channel 2- - test relays K120, K43 and K106 //////////

  ////////// ABUS1 to Channel 1 Offset ref - test K13 //////////

  g_pmu->force(g_slot, g_pmuChan1, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, true);

  high_limit = 0.1;
  low_limit = -0.1;

  // Close K13

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_SRC_OFFSET_RLY, AWGHSB_SRC_OFFSET_RLY_ABUS);   // Close K13
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
 sprintf(buff, "Abus to Channel 1 Offset ref test, K13 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);
 
  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K13

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_SRC_OFFSET_RLY, AWGHSB_SRC_OFFSET_RLY_ABUS);    // Open K13
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Abus to Channel 1 Offset ref test, K13 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  g_pmu->force(g_slot, g_pmuChan1, compliance, compliance, 0.0, 5.0e-3, DcvPmu::ForceCurrent);
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);

  ////////// End ABUS1 to Channel 1 Offset ref - test K13 //////////

  ////////// ABUS3 to Channel 2 Offset ref - test K100 //////////

  g_pmu->force(g_slot, g_pmuChan2, compliance, high_limit, 0.004, 5.0e-3, DcvPmu::ForceCurrent); 
  connectAna(slot, false);

  high_limit = 0.1;
  low_limit = -0.1;

  // Close K100

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_SRC_OFFSET_RLY, AWGHSB_SRC_OFFSET_RLY_ABUS);   // Close K100
  g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &result);
  sprintf(buff, "Abus to Channel 2 Offset ref test, K100 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan2);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K100

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_SRC_OFFSET_RLY, AWGHSB_SRC_OFFSET_RLY_ABUS);    // Open K100
  g_pmu->gate_on(g_slot, g_pmuChan2);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan2, &result);
  sprintf(buff, "Abus to Channel 2 Offset ref test, K100 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->force(g_slot, g_pmuChan2, compliance, compliance, 0.0, 5.0e-3, DcvPmu::ForceCurrent);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);

  ////////// End ABUS1 to Channel 1 Offset ref - test K100 //////////

  // Cleanup - Disconnect PMU Local Ground Sense, gate off, disconnect

  g_pmu->gate_off(g_slot, g_pmuChan1);
  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);

  // Cleanup - disconnect AWGHSB

  awghsb -> Disconnect(slot, AWGHSB_CHAN_DUAL);
  g_testPassed &= testPassed;
  return testPassed;
}

//---------------------------------------------------------------------------------------------
//
//  Test_Cbus_Relays - This is an update from the test in DIGHS.
//
//---------------------------------------------------------------------------------------------

UINT Test_Cbus_Relays(UINT slot, UINT channel, BOOL factoryTestMode, BOOL verbosemode, int testID) 
{
  // This function tests all Calibration bus connect relays

  bool testPassed = true;
  char buff[128];
  double high_limit, low_limit;
  double	result,	compliance;
  UINT sbaSlot;

  sbaSlot = g_sbaSlot;

  // ********Tests Begin Here ******************

  // close relays K20, K10, K118 and K110 to provide a 151.2 ohm
  // load. At 4.0 ma a 605 mv voltage will be produced

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT); // Close K20
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_POS_OUT); // Close K118
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT); // Close K10
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ATTEN_2_RLY, AWGHSB_ATTEN_OUT_RLY_3DB_NEG_OUT); // Close K110
  awghsb -> SetOffsetReference(slot, AWGHSB_CHAN_DUAL, AWGHSB_OFFSET_GND, 0);

  ////////// Cal force Hi to Channel 1+ - test relay K18 (K8 tested earlier)
  // if it failed as stuck open there, these tests will fail as well) //////////

 //            close Force
  //VI Ch1F ----/|----------ANA1---+--------------------------------------------+ ANA1
  //                               |
  //   Ch1S ----/ ----------ANA2-- | -------------------------------------------+ ANA2
  //          Open Sense           |                       
  //                               |         
  //                               |                    +-----------------------+CAL_FORCE_HI
  //                               |                    |                       |
  //                               |                    |                       | 
  //                     SBA       /cls F_Hi(k10)       / cls CAL_F_Hi(k4)      |
  //                               |                    |                       |
  //                               |                    |                       +---+--K18---+---K8----+ CH1+
  //                               +--------------------+                           |        |
  //                                                                                +--K26---+
  //                                                                                |        |
  //                                                                                +--K101--+
  //                                                                                |        |
  //                                                                                +--K108--+
  //                                                                                


  compliance = 5.8; // this will match Phx (thctl pmu clamp)
  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);
  g_pmu->force(g_slot, g_pmuChan1, compliance, compliance, 0.004, 5.0e-3, DcvPmu::ForceCurrent);
  connectAna(slot, true);

  g_pmu->set_measure_mode_voltage(g_slot, g_pmuChan1, 2.5);	

  // Connect SSBA relays K4, K10 - Cal Force Hi to ABUS1 - for the first four tests
  if (!g_sysPhx) // this connection has been already done in connectAna for Phx.
  sba -> ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);          // Connect SSBA relays K4, K10

  // Close relays
  
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);            // Close K8
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_POS);     // Close K18
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 1+ test, K8, K18 closed");
  testPassed &= tester -> DLog(testID, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K18

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_POS);      // Open K18
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 1+ test, K18 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Re-open K8

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);             // Open K8

  ////////// End Cal Force Hi to Channel 1+ test //////////

  ////////// Cal force Hi to Channel 1- - test relay K26 (K35 already tested) //////////

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

  // Close K35, K26

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_NEG);     // Close K26
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 1- test, K35, K26 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K26

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_NEG);      // Open K26
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 1- test, K26 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Re-open K35

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);             // Open K35

  ////////// End Cal Force Hi to Channel 1- test //////////

  ////////// Cal force Hi to Channel 2+ - test relay K101 (K92 already tested) //////////

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

  // Close K92, K101 - K129 already closed

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);              // Close K92
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_POS);       // Close K101
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 2+ test, K92, K101 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K101

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_POS);        // Open K101
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 2+ test, K101 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Re-open K92; K129 needed for next test

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_POS);               // Open K92

  ////////// End Cal Force Hi to Channel 2+ test //////////

  ////////// Cal force Hi to Channel 2- - test relay K108 (K120, K129 already tested) //////////

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

  // Close K120, K108 - K129 already closed

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_NEG);       // Close K108
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 2- test, K120, K108 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K108

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FH_NEG);        // Open K108
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Channel 2- test, K108 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Re-open all relays

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);               // Open K120

  ////////// End Cal force Hi to Channel 2- test //////////

  // New series of tests - open SBA/SSBA relays K4, K10, close SSBA relays K3, K8

 //            close Force
  //VI Ch1F ----/|----------ANA1---+--------------------------------------------+ ANA1
  //                               |
  //   Ch1S ----/ ----------ANA2-- | -------------------------------------------+ ANA2
  //          Open Sense           |                       
  //                               |         
  //                               |                    +-----------------------+CAL_FORCE_LOW
  //                               |                    |                       |
  //                               |                    |                       | 
  //                     SBA       /cls F_Hi(k8)       / cls CAL_F_Lo(k3)       |
  //                               |                    |                       |
  //                               |                    |                       +---+--K24---+---K8----+ CH1+
  //                               +--------------------+                           |        |
  //                                                                                +--K119---+
  //                                                                                |        |
  //                                                                                +--K138--+



  if (g_sysPhx){//k34,39
	  g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
	  g_pmu->close_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
  }
  else{
  sba -> DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_HIGH);       // Disconnect SSBA relays K4, K10
  sba -> ConnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);           // Connect SSBA relays K3, K8
  }
  ////////// Cal force Lo to Channel 1- - test relay K24 (K35 already tested elsewhere) //////////

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

  // Close all relays

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);            // Close K35
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FL_NEG);     // Close K24
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to Channel 1- test, K35, K24 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K24

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FL_NEG);      // Open K24
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to Channel 1- test, K24 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 1);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Re-open K35

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_1, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);             // Open K35

  ////////// End Cal force Lo to Channel 1- test //////////

  ////////// Cal force Lo to Channel 2- - test relay K119 (K120 tested earlier) //////////

  high_limit = (0.6 + 0.2);
  low_limit = (0.6 - 0.2);

  // Close K119, K120

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);              // Close K120
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FL_NEG);       // Close K119
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to Channel 2- test, K120, K119 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K119

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_ABUS_CAL_RLY, AWGHSB_ABUS_CAL_RLY_FL_NEG);        // Open K119
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to Channel 2- test, K119 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 2);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  // Re-open K120

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_DUT_RLY, AWGHSB_DUT_RLY_ACBUS_NEG);               // Open K120

  ////////// End Cal force Lo to Channel 2- test //////////

  ////////// Cal force Lo to GND - test K138 //////////

  high_limit = 0.1;
  low_limit = -0.1;

  // Close K138

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_CAL_FL_GND);   // Close K138
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to GND test, K138 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);

  // Open K138

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_CAL_FL_GND);    // Open K138
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to GND test, K138 open");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);

  ////////// End Cal force Lo to GND test //////////

 if (g_sysPhx){//k34,39
	  g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 1 );  //HI_FORCE_ANA1  K34
	  g_pmu->open_relay_analog_bus_lo(g_slot, g_pmuChan1, 1 );  //LO_FORCE_ANA1  K39
    //  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
    //  g_pmu->force(g_slot,g_pmuChan1 , 0.0, 2.0, 5.0e-6, 5.0e-6, DcvPmu::ForceNone);
  }
  else{
  sba -> DisconnectAnalogToCal(sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);        // Disconnect SSBA relays K3, K8
  }

  ////////// Cal Force Hi to Cal Sense Hi - test K129 //////////

 //            close Force
  //VI Ch1F ----/|----------ANA1---+-----------+ ANA1
  //                               |
  //                               |                       
  //          Open Sense           |                                    
  //                               |                                               K9       k15
  //                               |               +----+CAL_FORCE_HI   +-----------/|-----/|----+ GND
  //                               |               |                    |   
  //                               |               |                    |                +--------+CAL_SENSE_HI
  //                     SBA       /cls F_Hi(k10)  / cls CAL_F_Hi(k4)   |                |
  //                               |               |                    |                |
  //                               |               |                    /cls ANA2(k11)   / cls CAL_S_Hi(k5)
  //                               |               |                    |                |
  //                               +---------------+                    |                | 
  //                                                                    |                |
  //                                                   CAL_FORCE_HI     +----------------+
  //                                                       +                    
  //                                                       |                                   
  //                           +--------+CAL_SENSE_HI      |                                                    
  //                                    |                  |
  //                                    +-------K129-------+
  //


  SsbaCalForceHiSenseHi(sbaSlot, TRUE);					// Connect SSBA relays K4, K10, K5, K9, K11, K15

  high_limit = 0.1;
  low_limit = -0.1;

  // On Phx there is a load of a 100Ohm (on the adaptor board) on the Cal Sense Low and High from the relay to the back plane (R15, R141).
  //Sinse the force Current is 4mA and the load is 100 Ohm. The expected measurement will be 400mV. 
  int currTestId = DCV::GenericDlog::getTestID(); // save the current testID
  int testId = 0;
  if (g_sysPhx){
     high_limit = 0.400 + 0.2;
     low_limit =  0.400 - 0.2;
     testId = -20;
  }

  // Close K129
 
  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_CAL_SH_FH);    // Close K129
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Cal Sense Hi test, K129 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM + testId, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  currTestId+= (2*(-AWGHSBCK_AUTONUM));
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);
 
  // Open K129

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_CAL_SH_FH);     // Open K129
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Hi to Cal Sense Hi test, K129 open");
  testPassed &= tester -> DLog(currTestId, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  SsbaCalForceHiSenseHi(sbaSlot, FALSE);                                   // Disconnect SSBA relays K4, K8, K10, K14

  ////////// End Cal Force Hi to Cal Sense Hi test //////////

  ////////// Cal Force Lo to Cal Sense Lo - test K52 //////////

 //            close Force
  //VI Ch1F ----/|----------ANA1---+-----------+ ANA1
  //                               |
  //                               |                       
  //          Open Sense           |                                    
  //                               |                                           k2          k15
  //                               |               +----+CAL_FORCE_LO   +------/|---------/|----+ GND
  //                               |               |                    |   
  //                               |               |                    |               
  //                     SBA       /cls F_LO(k8)   / cls CAL_F_LO(k3)   |                
  //                               |               |                    |                
  //                               |               |                    |
  //                               |               |                    |                
  //                               +---------------+                    +--------+CAL_SENSE_LOW                
  //                                                                                         
  //                                                   CAL_FORCE_LO                                           
  //                                                       +                    
  //                                                       |                                   
  //             CAL_SENSE_LO  +--------+                  |                                                    
  //                                    |                  |
  //                                    +-------K52 -------+
  //

  SsbaCalForceLoSenseLo(sbaSlot, TRUE);                                    // Connect SSBA relays K3, K8, k2, k15

  high_limit = 0.1;
  low_limit = -0.1;

 // On Phx there is a load of a 100Ohm (on the adaptor board) on the Cal Sense Low and High from the relay to the back plane (R15, R141).
  //Sinse the force Current is 4mA and the load is 100 Ohm. The expected measurement will be 400mV. 
  
  if (g_sysPhx){
     high_limit = 0.400 + 0.2;
     low_limit =  0.400 - 0.2;
   }

  // Close K52

  awghsb -> CloseRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_CAL_SL_FL);    // Close K52
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to Cal Sense Lo test, K52 closed");
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM + testId, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  currTestId+= (2*(-AWGHSBCK_AUTONUM));
  g_pmu->gate_off(g_slot, g_pmuChan1);

  high_limit = (compliance * 1.2);
  low_limit = (compliance * 0.8);
   // Open K52

  awghsb -> OpenRelay(slot, AWGHSB_CHAN_2, AWGHSB_AC_SENSE_RLY, AWGHSB_AC_SENSE_RLY_CAL_SL_FL);     // Open K52
  g_pmu->gate_on(g_slot, g_pmuChan1);
  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, g_pmuChan1, &result);
  sprintf(buff, "Cal Force Lo to Cal Sense Lo test, K52 open");
  testPassed &= tester -> DLog(currTestId, buff, result, low_limit, high_limit, U_V, "", slot, 0);
  g_pmu->gate_off(g_slot, g_pmuChan1);
  g_pmu->force(g_slot, g_pmuChan1, compliance, compliance, 0.0, 5.0e-3, DcvPmu::ForceCurrent);
  SsbaCalForceLoSenseLo(sbaSlot, FALSE);                                   // Disconnect SSBA relays K3, K14

  ////////// End Cal Force Lo to Cal Sense Lo test //////////

  // Test complete - cleanup

  g_pmu->gate_off(g_slot, g_pmuChan1);
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);

  // Cleanup - disconnect AWGHSB

  awghsb -> Disconnect(slot, AWGHSB_CHAN_DUAL);
  g_testPassed &= testPassed;
  return testPassed;
}

void ChkGenSys(UINT slot, UINT pin, double *load_impedance)
{
  double voltage, current;
  UINT   pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;
  bool isRFGenIQLimit1V = awghsb->GetBoard(slot)->IsRFGenIQLimit1V();
  current= isRFGenIQLimit1V ? 1.0e-3 : 5.0e-3;
  voltage = 1.0;
  double vClamp = 5.8; // phx clamp is fixed at 5.8

  if (isRFGenIQLimit1V)
  {
    g_pmu->gate_off(g_slot, pmuPin);
    g_pmu->disconnect_channel(g_slot, pmuPin);
    g_pmu->force(g_slot, pmuPin, 0.0, 2.0, 5.0e-6, 5.0e-6, DcvPmu::ForceVoltage);
  }
  awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
  WaitWithSlotWrite(20000, slot);
  awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_ABUS);
  WaitWithSlotWrite(10000, slot);
  g_pmu->force(g_slot, pmuPin, vClamp, vClamp, current, 50.0e-3, DcvPmu::ForceCurrent);

  connectAna( slot, (pin == AWGHSB_CHAN_1) ? true :  false);
  WaitWithSlotWrite(20000, slot);
  g_pmu->gate_on(g_slot, pmuPin);
  g_pmu->set_measure_mode_voltage(g_slot,pmuPin , 10.0);

  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, pmuPin, &voltage);

  g_pmu->gate_off(g_slot, pmuPin);
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  g_pmu->force(g_slot, pmuPin, 0.0, 2.0, 5.0e-6, 5.0e-6, DcvPmu::ForceVoltage);
  g_pmu->force(g_slot, pmuPin, 0.0, 2.0, 5.0e-6, 5.0e-6, DcvPmu::ForceNone);

  if ( current < voltage/75 )
    *load_impedance = 76;

  else  
    *load_impedance = voltage/current;

  g_pmu->disconnect_channel(g_slot, pmuPin);
  awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_ABUS);
}

void ChkGenUser(UINT slot, UINT pin, double *load_impedance)
{
  double voltage, current;
  UINT   pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;
  current= 5.0e-3;
  voltage = 1.0;

  AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
  awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_USER_ABUS);
  WaitWithSlotWrite(10000, slot);
  g_pmu->disconnect_channel(g_slot, pmuPin);

  g_pmu->force(g_slot, pmuPin, 5.8, 5.8, current, 50.0e-3, DcvPmu::ForceCurrent);

  connectAna(slot, ( pin== AWGHSB_CHAN_1) ? true : false);
  WaitWithSlotWrite(20000, slot);
  g_pmu->gate_on(g_slot, pmuPin);
  g_pmu->set_measure_mode_voltage(g_slot,pmuPin , 10.0);

  WaitWithSlotWrite(10000, slot);
  g_pmu->measure(g_slot, pmuPin, &voltage);

  g_pmu->disconnect_channel(g_slot, pmuPin);

  g_pmu->force(g_slot, pmuPin, 0.0, 2.0, 5.0e-6, 5.0e-6, DcvPmu::ForceVoltage);
  g_pmu->force(g_slot, pmuPin, 0.0, 2.0, 5.0e-6, 5.0e-6, DcvPmu::ForceNone);
  g_pmu->gate_off(g_slot, pmuPin);

  if ( current < voltage/75 )
    *load_impedance = 76;

  else  
    *load_impedance = voltage/current;

  g_pmu->disconnect_channel(g_slot, pmuPin);
  awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_USER_ABUS);
}

void connectAna(UINT slot, bool Chan1Con){
	if (Chan1Con){
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan2, 3 );  //force k36
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1 );  //force k34
	}
	else {
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 1 );  //force k34
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan2, 3 );  //force k36
	}	
	return;
}


