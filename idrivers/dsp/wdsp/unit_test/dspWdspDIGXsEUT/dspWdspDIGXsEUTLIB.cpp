/*************************************************************************\
* (c) Copyright 2019-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "../dspWdspDIGXsUT.h" // code shared by EUT and HUT
#include "cosmos/cap/area/CapArea.h" //to test NamedBuffer CAP Interface
#include "data_buffer/DataBuffer.h" // vobs/objects
#include "support_lib/data_buffer/namedBufferSupport.h" // vobs/objects
#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions

using namespace LTXC;
using namespace LTXC::WDSP_DIG;           // For all WDSP_DIG registers
using namespace WDSP_DIG::SEG1::SAIL;     // For all registers that have the same value for SEG1 and SEG2
using namespace WDSP_DIG::SEG1::CPIN;     // For all CPin registers
using namespace WDSP_DIG::SPIBUS::KAYAK;  // For all kayak registers
using namespace WDSP_UT;                  // For EUT/HUT shared helpers
using namespace WDSP_DIG::DFABUS::DFA;    // For all DFA registers

namespace
{
  //----------------------------------------------------------------------------
  // File constants
  //----------------------------------------------------------------------------

  //----------------------------------------------------------------------------
  // Pins
  const UTL::PinM  Dig_OddA ("Dig_OddA"),  Dig_OddB ("Dig_OddB");
  const UTL::PinM  Dig_EvenA("Dig_EvenA"), Dig_EvenB("Dig_EvenB");
  const UTL::PinML Dig_Odd ("Dig_Odd"),    Dig_Even ("Dig_Even"), Dig_A("Dig_A"), Dig_B("Dig_B");
  const UTL::PinML allDigPins("Dig");

  //----------------------------------------------------------------------------
  // NO_SUPPORT Properties Default Values
  const UTL::DSP_CLOCK_REF      WDSP_DSP_PR_SAMPLE_CLOCK_REFERENCE_DEF(UTL::DSP_CLOCK_REF_AUTO);
  const UTL::DSP_CLOCK_SOURCE   WDSP_DSP_PR_SAMPLE_CLOCK_SOURCE_DEF(UTL::DSP_CLOCK_INTERNAL);
  const UTL::DSP_FILTER_TYPE    WDSP_DSP_PR_BAND_REJECT_FILTER_DEF(UTL::DSP_FILTER_BYPASS);
  const UTL::DSP_CONFIG         WDSP_DSP_PR_CONFIGURATION_DEF(UTL::DSP_CONFIG_DIRECT);
  const UTL::DSP_CONNECT_MODE   WDSP_DSP_PR_CONNECT_MODE_COAX_DEF(UTL::DSP_MODE_SE);
  const UTL::DSP_FUNCTION       WDSP_DSP_PR_FUNCTION_DEF(UTL::DSP_FUNCTION_AC);
  const UTL::DSP_RESOLUTION     WDSP_DSP_PR_RESOLUTION_DEF(UTL::DSP_RESOLUTION_HS);
  const UTL::DSP_TRIGGER_EVENT  WDSP_DSP_PR_TRIGGER_EVENT_DEF(UTL::DSP_TRIGGER_RISING);
  const unsigned                WDSP_DSP_PR_SAMPLES_PER_POINT_DEF(1);
  const unsigned                WDSP_DIG_DECIMATION_RATIO_READ_DEF(1);
  const double                  WDSP_DSP_PR_CARRIER_READ_DEF(0.0);
  const double                  WDSP_DSP_PR_FILTER_FREQUENCY_DEF(0.0);
  const double                  WDSP_DSP_PR_IF_READ_DEF(0.0);
  const double                  WDSP_DSP_PR_DUT_IMPEDANCE_DEF(0.0);
  const double                  WDSP_DIG_INVALID_MEASURE_VALUE_DEF(UTL_FAIL_VALUE);
  const bool                    WDSP_DSP_PR_LOW_PRECISION_MODE_DEF(false);
  const bool                    WDSP_DSP_PR_LOW_SAMPLING_MODE_DEF(false);

  //----------------------------------------------------------------------------
  // Test values
  const int      WDSP_DIG_TRIGGER_SYNCLINE_START_TEST(2);
  const double   WDSP_DIG_INVALID_MEASURE_VALUE_TEST(2.4e38);
  const double   WDSP_DIG_SAMPLE_RATE_TEST(WDSP_DIG_SAMPLE_RATE_MAX);
  const double   WDSP_DIG_CONVERTER_RATE_TEST(2.5e9);
  const double   WDSP_DIG_CARRIER_TEST(1.234);
  const double   WDSP_DIG_IF_TEST(3.456);
  const double   WDSP_DIG_TRIGGER_DELAY_TEST(100.0e-6);
  const unsigned WDSP_DIG_DECIMATION_RATIO_TEST(2);
  const unsigned WDSP_DIG_POINTS_TEST(555);
  const double   WDSP_DIG_FILTER_FREQUENCY_TEST(900.0e6);
  const unsigned WDSP_DIG_UTP_AVERAGES_TEST(333);
  const unsigned WDSP_DIG_LOOP_COUNT_TEST(111);
  const bool     WDSP_DIG_DOWNCONVERSION_STATUS_TEST(true);
  const bool     WDSP_DIG_FIR_FILTER_TEST(true);
  const bool     WDSP_DIG_SYNCHRONIZE_DDC_TEST(true);
  const bool     WDSP_DIG_ENABLE_UTP_SYNC_TEST(true);
  const double   WDSP_DIG_TIMEOUT_TEST(4.567);
  const char *   WDSP_DIG_TRIGGER_SYNCREF_START_TEST("syncTest");
  const int      WDSP_DIG_FIR_FILTER_SAMPLES_TEST(97);

  const CONNECT_STATE WDSP_DIG_TRIGGER_STATUS_START_TEST(CONNECT_ON);
  const CONNECT_STATE WDSP_DIG_CONNECT_STATE_COAX1_TEST(CONNECT_ON);
  const CONNECT_STATE WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST(CONNECT_ON);

  const DSP_TRIGGER_SOURCE WDSP_DIG_TRIGGER_SOURCE_START_TEST(DSP_TRIGGER_SYNCBUS);
  const DSP_TRIGGER_EVENT  WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST(DSP_TRIGGER_RISING);
  const double   WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST(0.5);
  const double   WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST(0.5);
  const unsigned WDSP_DIG_ENVELOPE_POWER_HOLD_TEST(1);
  const unsigned WDSP_DIG_ENVELOPE_POWER_RATIO_TEST(2);
  const unsigned WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST(2);
  const bool     WDSP_DIG_ENVELOPE_POWER_SET_TEST(true);

  // Global Constants
  unsigned const MIN_SAMPLES(128);
  unsigned const COMPLEX_SAMPLES_MODULUS(16);
  unsigned const REAL_SAMPLES_MODULUS(32);
  unsigned const maxWindowSize(DIG_PWR_TRG_CTL_WINDOW1 + 1);
  double const littleBiggerThanZero(1e-21);
  double const maxVoltage(SEG1::SAIL::DIG_MEMDAT_VAL_LSB * 0x7FFF);
  double const convert2milliWatt(0.001);
  double const minThresholdDbm(10 * log10(littleBiggerThanZero));
  double const maxThresholdDbm(10 * log10(maxVoltage * maxVoltage * maxWindowSize / convert2milliWatt));

  //----------------------------------------------------------------------------
  // Helper functions and classes
  //----------------------------------------------------------------------------

  //----------------------------------------------------------------------------
  template<typename T>
  T GetPropVal(const UTL::PinML &pins, int property_id)
  {
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    T valueT(iPins.GetNumPins());
    UTL_PROPERTY_MANAGER::StuffContext stuffer(dspPM, drvWdspDig, &pins);
    dspPM->GetProperty(property_id, iPins, valueT);
    return valueT;
  }

  //----------------------------------------------------------------------------
  template<typename T>
  T GetPropVal(int property_id)
  {
    T valueT;
    dspPM->GetProperty(property_id, valueT);
    return valueT;
  }

  //----------------------------------------------------------------------------
  struct SysInfo {
    int slot;
    int prefix;
    int partNumber;
    int variation;
    StringS revision;
    StringS serialNumber;
  };

  // Used to test new licensing, as per SPR167463 SPR178204
  class LicenseRestriction
  {
  public:
    LicenseRestriction(int countWDSPFAST) {
      IMPORT_UT_CONTEXT();

      FILE *fp = fopen("license_restrictions.xml", "w");
      if (fp != NULL) {
        fprintf(fp, "<?xml version=\"1.0\"?>\n");
        fprintf(fp, "<root>\n");
        fprintf(fp, "  <feature name=\"WDSPFAST\" count=\"%d\"/>\n", countWDSPFAST);
        fprintf(fp, "</root>\n");
        fclose(fp);

        // Load the new license restriction file:
        try {
          VERBOSE(stgcore::Licensing::LoadLicenseRestrictions("./"));
        }
        catch(std::exception &exc) {
          std::cout << "LicenseRestriction: Error loading license: " << exc.what() << std::endl;
          CHECK(false);
        }
      }
    }

    ~LicenseRestriction() {
      //system("cat license_restrictions.xml");
      system("/bin/rm -f license_restrictions.xml");
    }
  };
}

//------------------------------------------------------------------------------
// Check Adapterboard
//------------------------------------------------------------------------------
TEST(Adapterboard)
{
  PrintTestName();

  // Set ExtendedValidation so the driver will run Validate
  setExtendedValidation(true);

  InitInstanceMap(); // Do not by-pass this call (calls UTL_DRIVER_EVENT_PROGRAM_PINMAP)

  CHECK_EQUAL(4, allDigPins.GetNumPins());
  for ( PinMLIter pin = allDigPins.Begin(); !pin.End(); ++pin ) {
    CHECK_EQUAL(true, (*pin).ValidPin());
  }

  CHECK_EQUAL(true, allDigPins.VerifyBasicTypes(PINTYPE_DSP_PIN));
}

//------------------------------------------------------------------------------
// Test the SYS API's that return information specific to this instrument
//------------------------------------------------------------------------------
TEST(SYS)
{
  PrintTestName();

  // SysInfo[] needs to match the unison_config WDSP_DIG content
  std::vector<SysInfo> const SysInfoVectorXs = {
    {  13, 979, 1817, 0, "AA", "12345678" },
    {  14, 979, 1817, 0, (WDSPSupport::reference().isMod2(14) ? "IB" : "AA"), "98765432" }
  };
  std::vector<SysInfo> const SysInfoVectorDmdx = {
    {  13, 979, 1847, 0, "AA", "11223344" },
    {  14, 979, 1847, 0, "AB", "99887766" }
  };

  std::vector<SysInfo> const &SysInfoVector(isDMDx() ? SysInfoVectorDmdx : SysInfoVectorXs);

  subTestHeader("SYS.GetHardwareType");
  for (auto tsi : SysInfoVector) {
    BoolS slotValid(false);
    StringS1D Info = SYS.GetHardwareType(tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      bool found_WDSPDIG(false);
      CHECK_EQUAL(1, Info.GetSize());
      for ( RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr ) {
        if ( isDebug() ) {
          std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", InstrumentHwType: " << *instr << std::endl;
        }
        if ( *instr == UTL_HWTYPE_WDSP_DIG )
          found_WDSPDIG = true;
      }
      CHECK_EQUAL(true, found_WDSPDIG);
    }
  }

  subTestHeader("SYS.TesterBoardInfo");
  for (auto tsi : SysInfoVector) {
    BoolS slotValid(false);
    BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid);
    CHECK_EQUAL(true, slotValid);
    if ( slotValid ) {
      if ( isDebug() ) {
        std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << brdInfo.PartName
                  << " " << std::setw(3) << brdInfo.Prefix << "-" << std::setw(4) << brdInfo.PartNumber
                  << "-" << std::setw(2) << std::setfill('0') << brdInfo.Variation << " Rev(" << brdInfo.Revision
                  << "), Serial# : " << std::setw(8) << brdInfo.SerialNumber << ", EEPROM Last Updated : \'" << brdInfo.Date << "\'"
                  << std::endl;
      }
      CHECK_EQUAL((isDMDx() ? UTL_BOARD_NAME_PHX_WDSP : UTL_BOARD_NAME_WDSP), brdInfo.PartName);
      CHECK_EQUAL(tsi.prefix, brdInfo.Prefix);
      CHECK_EQUAL(tsi.partNumber, brdInfo.PartNumber);
      CHECK_EQUAL(tsi.variation, brdInfo.Variation);
      CHECK_EQUAL(tsi.revision, brdInfo.Revision);
      CHECK_EQUAL(tsi.serialNumber, brdInfo.SerialNumber);
      // Skip checking of Info.Date, it isn't available in simulation mode
    }
  }

  // Check that the following API's behave compatibly with other instruments that don't have DUT pins
  // - SYS.GetConnectState() should report that the pins are not connected
  // - SYS.Disconnect()      should not report an error when nothing is connected (for WDSP) but an extended validation warning reported by SYSTEM generic layer.
  // - SYS.DisconnectAll()   should not report an error when WDSP pins/resources exist

  ConnectStateM1D state;
  PinML wdspDspPinSource(Dig_Odd);
  PinML wdspDspPinDest  (Dig_Even);

  subTestHeader("SYS.GetConnectState");
  state = SYS.GetConnectState(wdspDspPinSource);
  CHECK_EQUAL(CONNECT_OFF, state);
  state = SYS.GetConnectState(wdspDspPinDest);
  CHECK_EQUAL(CONNECT_OFF, state);

  subTestHeader("SYS.Disconnect");
  SYS.Disconnect(wdspDspPinSource, wdspDspPinDest);

  subTestHeader("SYS.DisconnectAll");
  SYS.DisconnectAll(); // This call to SYS.DisconnectAll() should behave like a NO-OP
}

//------------------------------------------------------------------------------
// Check initial state of the property values
//------------------------------------------------------------------------------
TEST(InitialState)
{
  PrintTestName();

  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_SAMPLE_RATE_DEF,            GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CONVERTER_RATE_DEF,         GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, UTL_FAIL_VALUE,                      GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CARRIER_DEF,                GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_IF_DEF,                     GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TRIGGER_DELAY_DEF,          GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_DEF,       GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_POINTS_DEF,                 GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_FILTER_FREQUENCY_DEF,       GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_UTP_AVERAGES_DEF,           GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_LOOP_COUNT_DEF,             GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DOWNCONVERSION_STATUS_DEF,  GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_DEF,             GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_SYNCHRONIZE_DDC_DEF,        GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENABLE_UTP_SYNC_DEF,        GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_START_DEF,   GetPropVal<ConnectStateM1D>      (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SOURCE_START_DEF,   GetPropVal<DSPTriggerSourceM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,  GetPropVal<StringM1D>            (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF, GetPropVal<IntM1D>               (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_CONNECT_STATE_COAX1_DEF,    GetPropVal<ConnectStateM1D>      (allDigPins, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkClose(            WDSP_DIG_TIMEOUT_DEF,                GetPropVal<FloatS>               (            UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_HOLD_DEF,    GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_RATIO_DEF,   GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF,  GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_SET_DEF,     GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF,GetPropVal<ConnectStateM1D>      (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF,GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF,  GetPropVal<DSPTriggerEventM1D>   (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF, GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_SAMPLES,         GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_FIR_FILTER_SAMPLES)));
}

//------------------------------------------------------------------------------
// Test properties that have constraints
//------------------------------------------------------------------------------
TEST(Constraints)
{
  PrintTestName();

  int numPins(allDigPins.GetNumPins());

  //----------------------------------------------------------------------------
  subTestHeader("Timeout");

  std::vector<FloatS> Timeouts = { 0.0, 1e-6, 120.0-1e-6, 120.0};
  for (auto timeout : Timeouts) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, timeout)); // test is does not produce an error
  }

 //----------------------------------------------------------------------------
  subTestHeader("Trigger Delay");
  std::vector<double> Delays = { MIN_TRIGGER_DELAY, MIN_TRIGGER_DELAY+1.0e-9,  MAX_TRIGGER_DELAY-1.0e-9, MAX_TRIGGER_DELAY };
  for (auto delay : Delays) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, allDigPins, FloatM1D(numPins, delay))); // test is does not produce an error
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Real Points");
    const unsigned MIN_POINTS(1);
    std::vector<unsigned> Points = { MIN_POINTS, MIN_POINTS+1, MAX_CAPT_SAMPLES_REAL_HW-1, MAX_CAPT_SAMPLES_REAL_HW };
    for (auto point : Points) {
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS, allDigPins, UnsignedM1D(numPins, point))); // test is does not produce an error
    }
  }
  {
    subTestHeader("Complex Points");
    const unsigned MIN_POINTS(1);

    // Downconversion
    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, allDigPins, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    std::vector<unsigned> Points = { MIN_POINTS, MIN_POINTS+1, MAX_CAPT_SAMPLES_COMPLEX_HW-1, MAX_CAPT_SAMPLES_COMPLEX_HW };
    for (auto point : Points) {
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS, allDigPins, UnsignedM1D(numPins, point))); // test is does not produce an error
    }
    dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, allDigPins,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, carrierM1D, iFreqM1D));
  }

//----------------------------------------------------------------------------
  subTestHeader("Loop Count");
  std::vector<unsigned> Counts = { MIN_LOOP_COUNTS, MIN_LOOP_COUNTS+1, MAX_LOOP_COUNTS-1, MAX_LOOP_COUNTS };
  for (auto count : Counts) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT, allDigPins, UnsignedM1D(numPins, count))); // test is does not produce an error
  }

 //----------------------------------------------------------------------------
  subTestHeader("UTP Averages");
  std::vector<unsigned> Averages = { MIN_UTP_AVERAGES, MIN_UTP_AVERAGES+1,  MAX_UTP_AVERAGES-1, MAX_UTP_AVERAGES };
  for (auto average : Averages) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES, allDigPins, UnsignedM1D(numPins, average))); // test is does not produce an error
  }

 //----------------------------------------------------------------------------
  subTestHeader("Source Start");
  std::vector <DSP_TRIGGER_SOURCE> Sources = { DSP_TRIGGER_SYNCBUS };
  for (auto source : Sources) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SOURCE_START, allDigPins, DSPTriggerSourceM1D(numPins, source)));  // test is does not produce an error
  }

 //----------------------------------------------------------------------------
  subTestHeader("Envelope Trigger Edge");
  std::vector <DSP_TRIGGER_EVENT> Events = { DSP_TRIGGER_RISING, DSP_TRIGGER_FALLING };
  for (auto event : Events) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE, allDigPins, DSPTriggerEventM1D(numPins, event)));  // test is does not produce an error
  }

 //----------------------------------------------------------------------------
  subTestHeader("Converter Selection");
  std::vector <DSP_CONVERTER_SELECTION> Converters = { DSP_CONVERTER_AUTO };
  for (auto converter : Converters) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_SELECTION, allDigPins, DSPConverterSelectionM1D(numPins, converter)));  // test is does not produce an error
  }

 //----------------------------------------------------------------------------
  subTestHeader("Filter Type");
  std::vector <DSP_FILTER_TYPE> Filters = { DSP_FILTER_BYPASS, DSP_FILTER_LOW_PASS };
  for (auto filter : Filters) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FILTER, allDigPins, DSPFilterTypeM1D(numPins, filter)));  // test is does not produce an error
  }
  // Verify only DSP_FILTER_BYPASS can be returned.
  VERBOSE_CHECK(checkEqual(allDigPins, DSP_FILTER_BYPASS, GetPropVal<DSPFilterTypeM1D>(allDigPins, UTL_DSP_PR_FILTER)));
}

//------------------------------------------------------------------------------
// Write non-default property values.
// Check that ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD)
// restores properties to default
//------------------------------------------------------------------------------
TEST(InitPropertyCache)
{
  PrintTestName();

  int num_pins(allDigPins.GetNumPins());

  //----------------------------------------------------------------------------
  subTestHeader("Write properties to non-default value");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE,             allDigPins, FloatM1D         (num_pins, WDSP_DIG_SAMPLE_RATE_DEF+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE,          allDigPins, FloatM1D         (num_pins, WDSP_DIG_CONVERTER_RATE_DEF+2)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE,   allDigPins, FloatM1D         (num_pins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CARRIER,                 allDigPins, FloatM1D         (num_pins, WDSP_DIG_CARRIER_DEF+2.3)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_IF,                      allDigPins, FloatM1D         (num_pins, WDSP_DIG_IF_DEF+6.7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO,        allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_DECIMATION_RATIO_DEF+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY,           allDigPins, FloatM1D         (num_pins, WDSP_DIG_TRIGGER_DELAY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS,                  allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_POINTS_DEF+256)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FILTER_FREQUENCY,        allDigPins, FloatM1D         (num_pins, WDSP_DIG_FILTER_FREQUENCY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES,            allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_UTP_AVERAGES_DEF+64)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT,              allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_LOOP_COUNT_DEF+7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS,   allDigPins, BoolM1D          (num_pins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER,              allDigPins, BoolM1D          (num_pins, WDSP_DIG_FIR_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC,         allDigPins, BoolM1D          (num_pins, WDSP_DIG_SYNCHRONIZE_DDC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC,         allDigPins, BoolM1D          (num_pins, WDSP_DIG_ENABLE_UTP_SYNC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_START,    allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_TRIGGER_STATUS_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START,   allDigPins, StringM1D        (num_pins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_START,  allDigPins, IntM1D           (num_pins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,                             FloatS           (          WDSP_DIG_TIMEOUT_DEF+77)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_STATE_COAX1,     allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_CONNECT_STATE_COAX1_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD,     allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO,    allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW,   allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET,      allDigPins, BoolM1D          (num_pins, WDSP_DIG_ENVELOPE_POWER_SET_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE, allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER, allDigPins, FloatM1D         (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD, allDigPins, FloatM1D      (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,   allDigPins, DSPTriggerEventM1D(num_pins,WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST)));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values are now set to the non-default values");

  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_SAMPLE_RATE_DEF+1,           GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CONVERTER_RATE_DEF+2,        GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST,  GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CARRIER_DEF+2.3,             GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_IF_DEF+6.7,                  GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TRIGGER_DELAY_TEST,          GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_DEF+1,      GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_POINTS_DEF+256,              GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_FILTER_FREQUENCY_TEST,       GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_UTP_AVERAGES_DEF+64,         GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_LOOP_COUNT_DEF+7,            GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST,  GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_TEST,             GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_SYNCHRONIZE_DDC_TEST,        GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENABLE_UTP_SYNC_TEST,        GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_START_TEST,   GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST,  GetPropVal<StringM1D>        (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST, GetPropVal<IntM1D>           (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TIMEOUT_DEF+77,              GetPropVal<FloatS>           (            UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_CONNECT_STATE_COAX1_TEST,    GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST,    GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST,   GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST,  GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_SET_TEST,     GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST,GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST,GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST,  GetPropVal<DSPTriggerEventM1D>(allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST, GetPropVal<FloatM1D>     (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values changed to the default values after InitPropertyCache()");

  VERBOSE(InitPropertyCache());

  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_SAMPLE_RATE_DEF,             GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CONVERTER_RATE_DEF,          GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, UTL_FAIL_VALUE,                       GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CARRIER_DEF,                 GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_IF_DEF,                      GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TRIGGER_DELAY_DEF,           GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_DEF,        GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_POINTS_DEF,                  GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_FILTER_FREQUENCY_DEF,        GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_UTP_AVERAGES_DEF,            GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_LOOP_COUNT_DEF,              GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DOWNCONVERSION_STATUS_DEF,   GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_DEF,              GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_SYNCHRONIZE_DDC_DEF,         GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENABLE_UTP_SYNC_DEF,         GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_START_DEF,    GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,   GetPropVal<StringM1D>        (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF,  GetPropVal<IntM1D>           (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkClose(            WDSP_DIG_TIMEOUT_DEF,                 GetPropVal<FloatS>           (            UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_CONNECT_STATE_COAX1_DEF,     GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_HOLD_DEF,    GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_RATIO_DEF,   GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF,  GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_SET_DEF,     GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF,GetPropVal<ConnectStateM1D>      (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF,GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF,  GetPropVal<DSPTriggerEventM1D>   (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF, GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));
}

//------------------------------------------------------------------------------
// Write non-default property values.
// Check that ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST)
// restores properties to default
//------------------------------------------------------------------------------
TEST(ResetTest)
{
  PrintTestName();

  int num_pins(allDigPins.GetNumPins());

  //----------------------------------------------------------------------------
  subTestHeader("Write properties to non-default value");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE,             allDigPins, FloatM1D         (num_pins, WDSP_DIG_SAMPLE_RATE_DEF+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE,          allDigPins, FloatM1D         (num_pins, WDSP_DIG_CONVERTER_RATE_DEF+2)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE,   allDigPins, FloatM1D         (num_pins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CARRIER,                 allDigPins, FloatM1D         (num_pins, WDSP_DIG_CARRIER_DEF+2.3)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_IF,                      allDigPins, FloatM1D         (num_pins, WDSP_DIG_IF_DEF+6.7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO,        allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_DECIMATION_RATIO_DEF+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY,           allDigPins, FloatM1D         (num_pins, WDSP_DIG_TRIGGER_DELAY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS,                  allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_POINTS_DEF+256)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FILTER_FREQUENCY,        allDigPins, FloatM1D         (num_pins, WDSP_DIG_FILTER_FREQUENCY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES,            allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_UTP_AVERAGES_DEF+64)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT,              allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_LOOP_COUNT_DEF+7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS,   allDigPins, BoolM1D          (num_pins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER,              allDigPins, BoolM1D          (num_pins, WDSP_DIG_FIR_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC,         allDigPins, BoolM1D          (num_pins, WDSP_DIG_SYNCHRONIZE_DDC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC,         allDigPins, BoolM1D          (num_pins, WDSP_DIG_ENABLE_UTP_SYNC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_START,    allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_TRIGGER_STATUS_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START,   allDigPins, StringM1D        (num_pins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_START,  allDigPins, IntM1D           (num_pins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,                             FloatS           (          WDSP_DIG_TIMEOUT_DEF+77)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_STATE_COAX1,     allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_CONNECT_STATE_COAX1_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD,     allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO,    allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW,   allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET,      allDigPins, BoolM1D          (num_pins, WDSP_DIG_ENVELOPE_POWER_SET_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE, allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER, allDigPins, FloatM1D         (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD, allDigPins, FloatM1D      (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,   allDigPins, DSPTriggerEventM1D(num_pins,WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST)));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values are now set to the non-default values");

  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_SAMPLE_RATE_DEF+1,           GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CONVERTER_RATE_DEF+2,        GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST,  GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CARRIER_DEF+2.3,             GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_IF_DEF+6.7,                  GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TRIGGER_DELAY_TEST,          GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_DEF+1,      GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_POINTS_DEF+256,              GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_FILTER_FREQUENCY_TEST,       GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_UTP_AVERAGES_DEF+64,         GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_LOOP_COUNT_DEF+7,            GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST,  GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_TEST,             GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_SYNCHRONIZE_DDC_TEST,        GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENABLE_UTP_SYNC_TEST,        GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_START_TEST,   GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST,  GetPropVal<StringM1D>        (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST, GetPropVal<IntM1D>           (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TIMEOUT_DEF+77,              GetPropVal<FloatS>           (            UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_CONNECT_STATE_COAX1_TEST,    GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST,    GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST,   GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST,  GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_SET_TEST,     GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST,GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST,GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST,  GetPropVal<DSPTriggerEventM1D>(allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST, GetPropVal<FloatM1D>     (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values changed to the default values after UTL_DRIVER_EVENT_RESET_TEST");

  VERBOSE(processEvent(UTL_DRIVER_EVENT_RESET_TEST));

  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_SAMPLE_RATE_DEF,             GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CONVERTER_RATE_DEF,          GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, UTL_FAIL_VALUE,                       GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CARRIER_DEF,                 GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_IF_DEF,                      GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TRIGGER_DELAY_DEF,           GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_DEF,        GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_POINTS_DEF,                  GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_FILTER_FREQUENCY_DEF,        GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_UTP_AVERAGES_DEF,            GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_LOOP_COUNT_DEF,              GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DOWNCONVERSION_STATUS_DEF,   GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_DEF,              GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_SYNCHRONIZE_DDC_DEF,         GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENABLE_UTP_SYNC_DEF,         GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_START_DEF,    GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,   GetPropVal<StringM1D>        (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF,  GetPropVal<IntM1D>           (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkClose(            WDSP_DIG_TIMEOUT_DEF,                 GetPropVal<FloatS>           (            UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_CONNECT_STATE_COAX1_DEF,     GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_HOLD_DEF,    GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_RATIO_DEF,   GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF,  GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_SET_DEF,     GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF,GetPropVal<ConnectStateM1D>      (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF,GetPropVal<FloatM1D>             (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF,  GetPropVal<DSPTriggerEventM1D>   (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF, GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));
}

//------------------------------------------------------------------------------
// Write non-default property values.
// Check that property UTL_DSP_PR_INITIALIZE
// restores properties to default
//------------------------------------------------------------------------------
TEST(Initialize)
{
  PrintTestName();

  int num_pins(allDigPins.GetNumPins());

  //----------------------------------------------------------------------------
  subTestHeader("Write properties to non-default values");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE,             allDigPins, FloatM1D          (num_pins, WDSP_DIG_SAMPLE_RATE_DEF+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE,          allDigPins, FloatM1D          (num_pins, WDSP_DIG_CONVERTER_RATE_DEF+2)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE,   allDigPins, FloatM1D          (num_pins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CARRIER,                 allDigPins, FloatM1D          (num_pins, WDSP_DIG_CARRIER_DEF+2.3)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_IF,                      allDigPins, FloatM1D          (num_pins, WDSP_DIG_IF_DEF+6.7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO,        allDigPins, UnsignedM1D       (num_pins, WDSP_DIG_DECIMATION_RATIO_DEF+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY,           allDigPins, FloatM1D          (num_pins, WDSP_DIG_TRIGGER_DELAY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS,                  allDigPins, UnsignedM1D       (num_pins, WDSP_DIG_POINTS_DEF+256)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FILTER_FREQUENCY,        allDigPins, FloatM1D          (num_pins, WDSP_DIG_FILTER_FREQUENCY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES,            allDigPins, UnsignedM1D       (num_pins, WDSP_DIG_UTP_AVERAGES_DEF+64)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT,              allDigPins, UnsignedM1D       (num_pins, WDSP_DIG_LOOP_COUNT_DEF+7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS,   allDigPins, BoolM1D           (num_pins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER,              allDigPins, BoolM1D           (num_pins, WDSP_DIG_FIR_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC,         allDigPins, BoolM1D           (num_pins, WDSP_DIG_SYNCHRONIZE_DDC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC,         allDigPins, BoolM1D           (num_pins, WDSP_DIG_ENABLE_UTP_SYNC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_START,    allDigPins, ConnectStateM1D   (num_pins, WDSP_DIG_TRIGGER_STATUS_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START,   allDigPins, StringM1D         (num_pins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_START,  allDigPins, IntM1D            (num_pins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,                             FloatS            (          WDSP_DIG_TIMEOUT_DEF+77)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_STATE_COAX1,     allDigPins, ConnectStateM1D   (num_pins, WDSP_DIG_CONNECT_STATE_COAX1_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD,     allDigPins, UnsignedM1D       (num_pins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO,    allDigPins, UnsignedM1D       (num_pins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW,   allDigPins, UnsignedM1D       (num_pins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET,      allDigPins, BoolM1D           (num_pins, WDSP_DIG_ENVELOPE_POWER_SET_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE, allDigPins, ConnectStateM1D   (num_pins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER, allDigPins, FloatM1D          (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD, allDigPins, FloatM1D       (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,   allDigPins, DSPTriggerEventM1D(num_pins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST)));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values changed to default values after UTL_DSP_PR_INITIALIZE Property");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1)); // value 1 is ignored

  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_SAMPLE_RATE_DEF,             GetPropVal<FloatM1D>            (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CONVERTER_RATE_DEF,          GetPropVal<FloatM1D>            (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, UTL_FAIL_VALUE,                       GetPropVal<FloatM1D>            (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CARRIER_DEF,                 GetPropVal<FloatM1D>            (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_IF_DEF,                      GetPropVal<FloatM1D>            (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TRIGGER_DELAY_DEF,           GetPropVal<FloatM1D>            (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_DEF,        GetPropVal<UnsignedM1D>         (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_POINTS_DEF,                  GetPropVal<UnsignedM1D>         (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_FILTER_FREQUENCY_DEF,        GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_UTP_AVERAGES_DEF,            GetPropVal<UnsignedM1D>         (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_LOOP_COUNT_DEF,              GetPropVal<UnsignedM1D>         (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DOWNCONVERSION_STATUS_DEF,   GetPropVal<BoolM1D>             (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_DEF,              GetPropVal<BoolM1D>             (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_SYNCHRONIZE_DDC_DEF,         GetPropVal<BoolM1D>             (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENABLE_UTP_SYNC_DEF,         GetPropVal<BoolM1D>             (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_START_DEF,    GetPropVal<ConnectStateM1D>     (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,   GetPropVal<StringM1D>           (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF,  GetPropVal<IntM1D>              (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkClose(            WDSP_DIG_TIMEOUT_DEF,                 GetPropVal<FloatS>              (            UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_CONNECT_STATE_COAX1_DEF,     GetPropVal<ConnectStateM1D>     (allDigPins, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_HOLD_DEF,     GetPropVal<UnsignedM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_RATIO_DEF,    GetPropVal<UnsignedM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF,   GetPropVal<UnsignedM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_SET_DEF,      GetPropVal<BoolM1D>             (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF, GetPropVal<ConnectStateM1D>     (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF, GetPropVal<FloatM1D>            (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF,   GetPropVal<DSPTriggerEventM1D>  (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF, GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));

  // UTL_DSP_PR_INITIALIZE no longer clears all cache (only for passed in pins)
  // force init of all cache.
  VERBOSE(InitPropertyCache());
}

//------------------------------------------------------------------------------
// Write non-default property values.
// Check that property UTL_DSP_PR_INITIALIZE pins
// restores properties to default for all pins.
//------------------------------------------------------------------------------
TEST(InitializeSomePins)
{
  PrintTestName();

  int num_pins(allDigPins.GetNumPins());

  // Create default values
  FloatM1D        def_sampleRateM1D         (num_pins, WDSP_DIG_SAMPLE_RATE_DEF);
  FloatM1D        def_converterRateM1D      (num_pins, WDSP_DIG_CONVERTER_RATE_DEF);
  FloatM1D        def_inValidMeasureM1D     (num_pins, WDSP_DIG_INVALID_MEASURE_VALUE_DEF);
  FloatM1D        def_carrierM1D            (num_pins, WDSP_DIG_CARRIER_DEF);
  FloatM1D        def_ifM1D                 (num_pins, WDSP_DIG_IF_DEF);
  FloatM1D        def_trigDelayM1D          (num_pins, WDSP_DIG_TRIGGER_DELAY_DEF);
  UnsignedM1D     def_decRatioM1D           (num_pins, WDSP_DIG_DECIMATION_RATIO_DEF);
  UnsignedM1D     def_pointsM1D             (num_pins, WDSP_DIG_POINTS_DEF);
  FloatM1D        def_filterFrequencyM1D    (num_pins, WDSP_DIG_FILTER_FREQUENCY_DEF);
  UnsignedM1D     def_utpAveM1D             (num_pins, WDSP_DIG_UTP_AVERAGES_DEF);
  UnsignedM1D     def_loopCntM1D            (num_pins, WDSP_DIG_LOOP_COUNT_DEF);
  BoolM1D         def_downConvStatusM1D     (num_pins, WDSP_DIG_DOWNCONVERSION_STATUS_DEF);
  BoolM1D         def_firFilterM1D          (num_pins, WDSP_DIG_FIR_FILTER_DEF);
  BoolM1D         def_syncDdcM1D            (num_pins, WDSP_DIG_SYNCHRONIZE_DDC_DEF);
  BoolM1D         def_enableUtpSyncM1D      (num_pins, WDSP_DIG_ENABLE_UTP_SYNC_DEF);
  ConnectStateM1D def_trigStatusStartM1D    (num_pins, WDSP_DIG_TRIGGER_STATUS_START_DEF);
  StringM1D       def_trigSyncrefStartM1D   (num_pins, WDSP_DIG_TRIGGER_SYNCREF_START_DEF);
  IntM1D          def_trigSynclineStartM1D  (num_pins, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF);
  FloatS          def_timeoutS              (          WDSP_DIG_TIMEOUT_DEF); // Not pin based

  // Create non default values
  FloatM1D        ndef_sampleRateM1D         (num_pins, WDSP_DIG_SAMPLE_RATE_TEST);
  FloatM1D        ndef_converterRateM1D      (num_pins, WDSP_DIG_CONVERTER_RATE_TEST);
  FloatM1D        ndef_inValidMeasureM1D     (num_pins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST);
  FloatM1D        ndef_carrierM1D            (num_pins, WDSP_DIG_CARRIER_TEST);
  FloatM1D        ndef_ifM1D                 (num_pins, WDSP_DIG_IF_TEST);
  FloatM1D        ndef_trigDelayM1D          (num_pins, WDSP_DIG_TRIGGER_DELAY_TEST);
  UnsignedM1D     ndef_decRatioM1D           (num_pins, WDSP_DIG_DECIMATION_RATIO_TEST);
  UnsignedM1D     ndef_pointsM1D             (num_pins, WDSP_DIG_POINTS_TEST);
  FloatM1D        ndef_filterFrequencyM1D    (num_pins, WDSP_DIG_FILTER_FREQUENCY_TEST);
  UnsignedM1D     ndef_utpAveM1D             (num_pins, WDSP_DIG_UTP_AVERAGES_TEST);
  UnsignedM1D     ndef_loopCntM1D            (num_pins, WDSP_DIG_LOOP_COUNT_TEST);
  BoolM1D         ndef_downConvStatusM1D     (num_pins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST);
  BoolM1D         ndef_firFilterM1D          (num_pins, WDSP_DIG_FIR_FILTER_TEST);
  BoolM1D         ndef_syncDdcM1D            (num_pins, WDSP_DIG_SYNCHRONIZE_DDC_TEST);
  BoolM1D         ndef_enableUtpSyncM1D      (num_pins, WDSP_DIG_ENABLE_UTP_SYNC_TEST);
  ConnectStateM1D ndef_trigStatusStartM1D    (num_pins, WDSP_DIG_TRIGGER_STATUS_START_TEST);
  StringM1D       ndef_trigSyncrefStartM1D   (num_pins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST);
  IntM1D          ndef_trigSynclineStartM1D  (num_pins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST);
  FloatS          ndef_timeoutS              (          WDSP_DIG_TIMEOUT_TEST); // Not pin based
  ConnectStateM1D ndef_connectStateCoax1M1D  (num_pins, WDSP_DIG_CONNECT_STATE_COAX1_TEST);

  ConnectStateM1D ndef_trigStatusEnvM1D      (num_pins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST);
  DSPTriggerEventM1D ndef_envTrigEdge        (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST);
  FloatM1D        ndef_envTrigThreshold      (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST);
  FloatM1D        ndef_endTrigFilter         (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST);
  UnsignedM1D     ndef_envPowerHold          (num_pins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST);
  UnsignedM1D     ndef_envPowerRatio         (num_pins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST);
  UnsignedM1D     ndef_envPowerWindow        (num_pins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST);
  BoolM1D         ndef_envPowerSet           (num_pins, WDSP_DIG_ENVELOPE_POWER_SET_TEST);

  //----------------------------------------------------------------------------
  subTestHeader("Write properties to non-default values");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE,             allDigPins, ndef_sampleRateM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE,          allDigPins, ndef_converterRateM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE,   allDigPins, ndef_inValidMeasureM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CARRIER,                 allDigPins, ndef_carrierM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_IF,                      allDigPins, ndef_ifM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO,        allDigPins, ndef_decRatioM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY,           allDigPins, ndef_trigDelayM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS,                  allDigPins, ndef_pointsM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FILTER_FREQUENCY,        allDigPins, ndef_filterFrequencyM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES,            allDigPins, ndef_utpAveM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT,              allDigPins, ndef_loopCntM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS,   allDigPins, ndef_downConvStatusM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER,              allDigPins, ndef_firFilterM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC,         allDigPins, ndef_syncDdcM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC,         allDigPins, ndef_enableUtpSyncM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_START,    allDigPins, ndef_trigStatusStartM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START,   allDigPins, ndef_trigSyncrefStartM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_START,  allDigPins, ndef_trigSynclineStartM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,                             ndef_timeoutS));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_STATE_COAX1,     allDigPins, ndef_connectStateCoax1M1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD,     allDigPins, ndef_envPowerHold));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO,    allDigPins, ndef_envPowerRatio));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW,   allDigPins, ndef_envPowerWindow));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET,      allDigPins, ndef_envPowerSet));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE, allDigPins, ndef_trigStatusEnvM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER, allDigPins, ndef_endTrigFilter));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD, allDigPins, ndef_envTrigThreshold));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,   allDigPins, ndef_envTrigEdge));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values changed to default values after UTL_DSP_PR_INITIALIZE Property for Odd Pins");

  // Initialize acts on all slots for the given pins.
  // Dig_Even and Dig_Odd both share the same slots so both will be initialized.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, Dig_Odd, 1));

  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_SAMPLE_RATE_DEF,             GetPropVal<FloatM1D>         (Dig_Odd, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_CONVERTER_RATE_DEF,          GetPropVal<FloatM1D>         (Dig_Odd, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_INVALID_MEASURE_VALUE_DEF,   GetPropVal<FloatM1D>         (Dig_Odd, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_CARRIER_DEF,                 GetPropVal<FloatM1D>         (Dig_Odd, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_IF_DEF,                      GetPropVal<FloatM1D>         (Dig_Odd, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_TRIGGER_DELAY_DEF,           GetPropVal<FloatM1D>         (Dig_Odd, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_DECIMATION_RATIO_DEF,        GetPropVal<UnsignedM1D>      (Dig_Odd, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_POINTS_DEF,                  GetPropVal<UnsignedM1D>      (Dig_Odd, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_FILTER_FREQUENCY_DEF,        GetPropVal<FloatM1D>         (Dig_Odd, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_UTP_AVERAGES_DEF,            GetPropVal<UnsignedM1D>      (Dig_Odd, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_LOOP_COUNT_DEF,              GetPropVal<UnsignedM1D>      (Dig_Odd, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_DOWNCONVERSION_STATUS_DEF,   GetPropVal<BoolM1D>          (Dig_Odd, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_FIR_FILTER_DEF,              GetPropVal<BoolM1D>          (Dig_Odd, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_SYNCHRONIZE_DDC_DEF,         GetPropVal<BoolM1D>          (Dig_Odd, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_ENABLE_UTP_SYNC_DEF,         GetPropVal<BoolM1D>          (Dig_Odd, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_TRIGGER_STATUS_START_DEF,    GetPropVal<ConnectStateM1D>  (Dig_Odd, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,   GetPropVal<StringM1D>        (Dig_Odd, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,   GetPropVal<StringM1D>        (Dig_Odd, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF,  GetPropVal<IntM1D>           (Dig_Odd, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkClose(         WDSP_DIG_TIMEOUT_DEF,                 GetPropVal<FloatS>           (         UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_CONNECT_STATE_COAX1_DEF,     GetPropVal<ConnectStateM1D>  (Dig_Odd, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_ENVELOPE_POWER_HOLD_DEF,    GetPropVal<UnsignedM1D>       (Dig_Odd, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_ENVELOPE_POWER_RATIO_DEF,   GetPropVal<UnsignedM1D>       (Dig_Odd, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF,  GetPropVal<UnsignedM1D>       (Dig_Odd, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_ENVELOPE_POWER_SET_DEF,     GetPropVal<BoolM1D>           (Dig_Odd, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF,GetPropVal<ConnectStateM1D>   (Dig_Odd, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF,GetPropVal<FloatM1D>          (Dig_Odd, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(Dig_Odd, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF,  GetPropVal<DSPTriggerEventM1D>(Dig_Odd, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(Dig_Odd, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF, GetPropVal<FloatM1D>      (Dig_Odd, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values do NOT remain the non-default values for Even Pins");

  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_SAMPLE_RATE_DEF,            GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_CONVERTER_RATE_DEF,         GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_INVALID_MEASURE_VALUE_DEF,  GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_CARRIER_DEF,                GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_IF_DEF,                     GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_TRIGGER_DELAY_DEF,          GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_DECIMATION_RATIO_DEF,       GetPropVal<UnsignedM1D>      (Dig_Even, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_POINTS_DEF,                 GetPropVal<UnsignedM1D>      (Dig_Even, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_FILTER_FREQUENCY_DEF,       GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_UTP_AVERAGES_DEF,           GetPropVal<UnsignedM1D>      (Dig_Even, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_LOOP_COUNT_DEF,             GetPropVal<UnsignedM1D>      (Dig_Even, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_DOWNCONVERSION_STATUS_DEF,  GetPropVal<BoolM1D>          (Dig_Even, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_FIR_FILTER_DEF,             GetPropVal<BoolM1D>          (Dig_Even, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_SYNCHRONIZE_DDC_DEF,        GetPropVal<BoolM1D>          (Dig_Even, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_ENABLE_UTP_SYNC_DEF,        GetPropVal<BoolM1D>          (Dig_Even, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_TRIGGER_STATUS_START_DEF,   GetPropVal<ConnectStateM1D>  (Dig_Even, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,  GetPropVal<StringM1D>        (Dig_Even, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF, GetPropVal<IntM1D>           (Dig_Even, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_CONNECT_STATE_COAX1_DEF,    GetPropVal<ConnectStateM1D>  (Dig_Even, UTL_DSP_PR_CONNECT_STATE_COAX1)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_ENVELOPE_POWER_HOLD_DEF,    GetPropVal<UnsignedM1D>      (Dig_Even, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_ENVELOPE_POWER_RATIO_DEF,   GetPropVal<UnsignedM1D>      (Dig_Even, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF,  GetPropVal<UnsignedM1D>      (Dig_Even, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_ENVELOPE_POWER_SET_DEF,     GetPropVal<BoolM1D>          (Dig_Even, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF,GetPropVal<ConnectStateM1D>  (Dig_Even, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF,GetPropVal<FloatM1D>         (Dig_Even, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(Dig_Even, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF,  GetPropVal<DSPTriggerEventM1D>(Dig_Even, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(Dig_Even, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF, GetPropVal<FloatM1D>     (Dig_Even, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));

  //----------------------------------------------------------------------------
  subTestHeader("Write properties back to non-default values");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE,            allDigPins, ndef_sampleRateM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE,         allDigPins, ndef_converterRateM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE,  allDigPins, ndef_inValidMeasureM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CARRIER,                allDigPins, ndef_carrierM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_IF,                     allDigPins, ndef_ifM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO,       allDigPins, ndef_decRatioM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY,          allDigPins, ndef_trigDelayM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS,                 allDigPins, ndef_pointsM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FILTER_FREQUENCY,       allDigPins, ndef_filterFrequencyM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES,           allDigPins, ndef_utpAveM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT,             allDigPins, ndef_loopCntM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS,  allDigPins, ndef_downConvStatusM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER,             allDigPins, ndef_firFilterM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC,        allDigPins, ndef_syncDdcM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC,        allDigPins, ndef_enableUtpSyncM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_START,   allDigPins, ndef_trigStatusStartM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START,  allDigPins, ndef_trigSyncrefStartM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_START, allDigPins, ndef_trigSynclineStartM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD,    allDigPins, ndef_envPowerHold));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO,   allDigPins, ndef_envPowerRatio));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW,  allDigPins, ndef_envPowerWindow));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET,     allDigPins, ndef_envPowerSet));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE,allDigPins, ndef_trigStatusEnvM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER,allDigPins, ndef_endTrigFilter));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD, allDigPins, ndef_envTrigThreshold));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,  allDigPins, ndef_envTrigEdge));

  //----------------------------------------------------------------------------
  subTestHeader("Verify that property values change only for all sites for active slots even if only one of those sites is active");

  // This will change all sites that use the same slot as SITE_2, i.e. SITE_1
  // but will not change sites that use a different slot, i.e. SITE_3 and SITE_4
  {
    SiteSetRestore siteSetRestore(SITE_2); // Destructor restores ActiveSites
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  }

  // Create mixed values
  FloatM1D         mixed_sampleRateM1D         (num_pins, WDSP_DIG_SAMPLE_RATE_DEF);
  FloatM1D         mixed_converterRateM1D      (num_pins, WDSP_DIG_CONVERTER_RATE_DEF);
  FloatM1D         mixed_inValidMeasureM1D     (num_pins, WDSP_DIG_INVALID_MEASURE_VALUE_DEF);
  FloatM1D         mixed_carrierM1D            (num_pins, WDSP_DIG_CARRIER_DEF);
  FloatM1D         mixed_ifM1D                 (num_pins, WDSP_DIG_IF_DEF);
  FloatM1D         mixed_trigDelayM1D          (num_pins, WDSP_DIG_TRIGGER_DELAY_DEF);
  UnsignedM1D      mixed_decRatioM1D           (num_pins, WDSP_DIG_DECIMATION_RATIO_DEF);
  UnsignedM1D      mixed_pointsM1D             (num_pins, WDSP_DIG_POINTS_DEF);
  FloatM1D         mixed_filterFrequencyM1D    (num_pins, WDSP_DIG_FILTER_FREQUENCY_DEF);
  UnsignedM1D      mixed_utpAveM1D             (num_pins, WDSP_DIG_UTP_AVERAGES_DEF);
  UnsignedM1D      mixed_loopCntM1D            (num_pins, WDSP_DIG_LOOP_COUNT_DEF);
  BoolM1D          mixed_downConvStatusM1D     (num_pins, WDSP_DIG_DOWNCONVERSION_STATUS_DEF);
  BoolM1D          mixed_firFilterM1D          (num_pins, WDSP_DIG_FIR_FILTER_DEF);
  BoolM1D          mixed_syncDdcM1D            (num_pins, WDSP_DIG_SYNCHRONIZE_DDC_DEF);
  BoolM1D          mixed_enableUtpSyncM1D      (num_pins, WDSP_DIG_ENABLE_UTP_SYNC_DEF);
  ConnectStateM1D  mixed_trigStatusStartM1D    (num_pins, WDSP_DIG_TRIGGER_STATUS_START_DEF);
  StringM1D        mixed_trigSyncrefStartM1D   (num_pins, WDSP_DIG_TRIGGER_SYNCREF_START_DEF);
  IntM1D           mixed_trigSynclineStartM1D  (num_pins, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF);
  ConnectStateM1D  mixed_trigStatusEnvM1D      (num_pins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF);
  DSPTriggerEventM1D mixed_envTrigEdge         (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF);
  FloatM1D         mixed_envTrigThreshold      (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF);
  FloatM1D         mixed_endTrigFilter         (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF);
  UnsignedM1D      mixed_envPowerHold          (num_pins, WDSP_DIG_ENVELOPE_POWER_HOLD_DEF);
  UnsignedM1D      mixed_envPowerRatio         (num_pins, WDSP_DIG_ENVELOPE_POWER_RATIO_DEF);
  UnsignedM1D      mixed_envPowerWindow        (num_pins, WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF);
  BoolM1D          mixed_envPowerSet           (num_pins, WDSP_DIG_ENVELOPE_POWER_SET_DEF);

  mixed_sampleRateM1D        [SITE_3] = WDSP_DIG_SAMPLE_RATE_TEST;
  mixed_converterRateM1D     [SITE_3] = WDSP_DIG_CONVERTER_RATE_TEST;
  mixed_inValidMeasureM1D    [SITE_3] = WDSP_DIG_INVALID_MEASURE_VALUE_TEST;
  mixed_carrierM1D           [SITE_3] = WDSP_DIG_CARRIER_TEST;
  mixed_ifM1D                [SITE_3] = WDSP_DIG_IF_TEST;
  mixed_trigDelayM1D         [SITE_3] = WDSP_DIG_TRIGGER_DELAY_TEST;
  mixed_decRatioM1D          [SITE_3] = WDSP_DIG_DECIMATION_RATIO_TEST;
  mixed_pointsM1D            [SITE_3] = WDSP_DIG_POINTS_TEST;
  mixed_filterFrequencyM1D   [SITE_3] = WDSP_DIG_FILTER_FREQUENCY_TEST;
  mixed_utpAveM1D            [SITE_3] = WDSP_DIG_UTP_AVERAGES_TEST;
  mixed_loopCntM1D           [SITE_3] = WDSP_DIG_LOOP_COUNT_TEST;
  mixed_downConvStatusM1D    [SITE_3] = WDSP_DIG_DOWNCONVERSION_STATUS_TEST;
  mixed_firFilterM1D         [SITE_3] = WDSP_DIG_FIR_FILTER_TEST;
  mixed_syncDdcM1D           [SITE_3] = WDSP_DIG_SYNCHRONIZE_DDC_TEST;
  mixed_enableUtpSyncM1D     [SITE_3] = WDSP_DIG_ENABLE_UTP_SYNC_TEST;
  mixed_trigStatusStartM1D   [SITE_3] = WDSP_DIG_TRIGGER_STATUS_START_TEST;
  mixed_trigSyncrefStartM1D  [SITE_3] = WDSP_DIG_TRIGGER_SYNCREF_START_TEST;
  mixed_trigSynclineStartM1D [SITE_3] = WDSP_DIG_TRIGGER_SYNCLINE_START_TEST;
  mixed_trigStatusEnvM1D     [SITE_3] = WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST;
  mixed_envTrigEdge          [SITE_3] = WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST;
  mixed_envTrigThreshold     [SITE_3] = WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST;
  mixed_endTrigFilter        [SITE_3] = WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST;
  mixed_envPowerHold         [SITE_3] = WDSP_DIG_ENVELOPE_POWER_HOLD_TEST;
  mixed_envPowerRatio        [SITE_3] = WDSP_DIG_ENVELOPE_POWER_RATIO_TEST;
  mixed_envPowerWindow       [SITE_3] = WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST;
  mixed_envPowerSet          [SITE_3] = WDSP_DIG_ENVELOPE_POWER_SET_TEST;

  mixed_sampleRateM1D        [SITE_4] = WDSP_DIG_SAMPLE_RATE_TEST;
  mixed_converterRateM1D     [SITE_4] = WDSP_DIG_CONVERTER_RATE_TEST;
  mixed_inValidMeasureM1D    [SITE_4] = WDSP_DIG_INVALID_MEASURE_VALUE_TEST;
  mixed_carrierM1D           [SITE_4] = WDSP_DIG_CARRIER_TEST;
  mixed_ifM1D                [SITE_4] = WDSP_DIG_IF_TEST;
  mixed_trigDelayM1D         [SITE_4] = WDSP_DIG_TRIGGER_DELAY_TEST;
  mixed_decRatioM1D          [SITE_4] = WDSP_DIG_DECIMATION_RATIO_TEST;
  mixed_pointsM1D            [SITE_4] = WDSP_DIG_POINTS_TEST;
  mixed_filterFrequencyM1D   [SITE_4] = WDSP_DIG_FILTER_FREQUENCY_TEST;
  mixed_utpAveM1D            [SITE_4] = WDSP_DIG_UTP_AVERAGES_TEST;
  mixed_loopCntM1D           [SITE_4] = WDSP_DIG_LOOP_COUNT_TEST;
  mixed_downConvStatusM1D    [SITE_4] = WDSP_DIG_DOWNCONVERSION_STATUS_TEST;
  mixed_firFilterM1D         [SITE_4] = WDSP_DIG_FIR_FILTER_TEST;
  mixed_syncDdcM1D           [SITE_4] = WDSP_DIG_SYNCHRONIZE_DDC_TEST;
  mixed_enableUtpSyncM1D     [SITE_4] = WDSP_DIG_ENABLE_UTP_SYNC_TEST;
  mixed_trigStatusStartM1D   [SITE_4] = WDSP_DIG_TRIGGER_STATUS_START_TEST;
  mixed_trigSyncrefStartM1D  [SITE_4] = WDSP_DIG_TRIGGER_SYNCREF_START_TEST;
  mixed_trigSynclineStartM1D [SITE_4] = WDSP_DIG_TRIGGER_SYNCLINE_START_TEST;
  mixed_trigStatusEnvM1D     [SITE_4] = WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST;
  mixed_envTrigEdge          [SITE_4] = WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST;
  mixed_envTrigThreshold     [SITE_4] = WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST;
  mixed_endTrigFilter        [SITE_4] = WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST;
  mixed_envPowerHold         [SITE_4] = WDSP_DIG_ENVELOPE_POWER_HOLD_TEST;
  mixed_envPowerRatio        [SITE_4] = WDSP_DIG_ENVELOPE_POWER_RATIO_TEST;
  mixed_envPowerWindow       [SITE_4] = WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST;
  mixed_envPowerSet          [SITE_4] = WDSP_DIG_ENVELOPE_POWER_SET_TEST;

  VERBOSE_CHECK(checkClose(allDigPins, mixed_sampleRateM1D,         GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_converterRateM1D,      GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_inValidMeasureM1D,     GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_carrierM1D,            GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_ifM1D,                 GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_trigDelayM1D,          GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_decRatioM1D,           GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_pointsM1D,             GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_filterFrequencyM1D,    GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_utpAveM1D,             GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_loopCntM1D,            GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_downConvStatusM1D,     GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_firFilterM1D,          GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_syncDdcM1D,            GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_enableUtpSyncM1D,      GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_trigStatusStartM1D,    GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_trigSyncrefStartM1D,   GetPropVal<StringM1D>        (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_trigSynclineStartM1D,  GetPropVal<IntM1D>           (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_trigStatusEnvM1D,      GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_envTrigEdge,           GetPropVal<DSPTriggerEventM1D>(allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_envTrigThreshold,      GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, mixed_endTrigFilter,         GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_envPowerHold,          GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_envPowerRatio,         GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_envPowerWindow,        GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, mixed_envPowerSet,           GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));

  // Cleanup
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));

  // UTL_DSP_PR_INITIALIZE no longer clears all cache (only for passed in pins)
  // force init of all cache.
  VERBOSE(InitPropertyCache());
}

//------------------------------------------------------------------------------
// Set properties to non default values
// Do NOT call ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD)
//------------------------------------------------------------------------------
TEST(PropertiesWithoutInitPropertyCache)
{
  PrintTestName();

  int num_pins(allDigPins.GetNumPins());

  //------------------------------------------------------------------------------
  subTestHeader("Set properties to non default values");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE,            allDigPins, FloatM1D         (num_pins, WDSP_DIG_SAMPLE_RATE_MIN+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE,         allDigPins, FloatM1D         (num_pins, WDSP_DIG_CONVERTER_RATE_MIN+2)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE,  allDigPins, FloatM1D         (num_pins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CARRIER,                allDigPins, FloatM1D         (num_pins, WDSP_DIG_CARRIER_DEF+2.3)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_IF,                     allDigPins, FloatM1D         (num_pins, WDSP_DIG_IF_DEF+6.7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO,       allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_DECIMATION_RATIO_DEF+1)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY,          allDigPins, FloatM1D         (num_pins, WDSP_DIG_TRIGGER_DELAY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_POINTS,                 allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_POINTS_DEF+256)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FILTER_FREQUENCY,       allDigPins, FloatM1D         (num_pins, WDSP_DIG_FILTER_FREQUENCY_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES,           allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_UTP_AVERAGES_DEF+64)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT,             allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_LOOP_COUNT_DEF+7)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS,  allDigPins, BoolM1D          (num_pins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER,             allDigPins, BoolM1D          (num_pins, WDSP_DIG_FIR_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC,        allDigPins, BoolM1D          (num_pins, WDSP_DIG_SYNCHRONIZE_DDC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC,        allDigPins, BoolM1D          (num_pins, WDSP_DIG_ENABLE_UTP_SYNC_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_START,   allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_TRIGGER_STATUS_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START,  allDigPins, StringM1D        (num_pins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_START, allDigPins, IntM1D           (num_pins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,                            FloatS           (          WDSP_DIG_TIMEOUT_DEF+77)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD,    allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO,   allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW,  allDigPins, UnsignedM1D      (num_pins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET,     allDigPins, BoolM1D          (num_pins, WDSP_DIG_ENVELOPE_POWER_SET_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE,allDigPins, ConnectStateM1D  (num_pins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER,allDigPins, FloatM1D         (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD, allDigPins, FloatM1D     (num_pins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,  allDigPins, DSPTriggerEventM1D(num_pins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST)));

  //------------------------------------------------------------------------------
  subTestHeader("Verify that property values did not change after EOT");

  // Do not call InitPropertyCache() but do call EOT
  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_SAMPLE_RATE_MIN+1,           GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_SAMPLE_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CONVERTER_RATE_MIN+2,        GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CONVERTER_RATE), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_INVALID_MEASURE_VALUE_TEST,  GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_CARRIER_DEF+2.3,             GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_CARRIER), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_IF_DEF+6.7,                  GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_IF), 0.0));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TRIGGER_DELAY_TEST,          GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_DEF+1,      GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_DECIMATION_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_POINTS_DEF+256,              GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_FILTER_FREQUENCY_TEST,       GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_FILTER_FREQUENCY), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_UTP_AVERAGES_DEF+64,         GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_UTP_AVERAGES)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_LOOP_COUNT_DEF+7,            GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_LOOP_COUNT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DOWNCONVERSION_STATUS_TEST,  GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_DOWNCONVERSION_STATUS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_TEST,             GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_FIR_FILTER)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_SYNCHRONIZE_DDC_TEST,        GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_SYNCHRONIZE_DDC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENABLE_UTP_SYNC_TEST,        GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENABLE_UTP_SYNC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_START_TEST,   GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCREF_START_TEST,  GetPropVal<StringM1D>        (allDigPins, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_SYNCLINE_START_TEST, GetPropVal<IntM1D>           (allDigPins, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_TIMEOUT_DEF+77,              GetPropVal<FloatS>           (            UTL_DSP_PR_TIMEOUT), 1e-9));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_HOLD_TEST,    GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_RATIO_TEST,   GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_WINDOW_TEST,  GetPropVal<UnsignedM1D>      (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_POWER_SET_TEST,     GetPropVal<BoolM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_TRIGGER_STATUS_ENVELOPE_TEST,GetPropVal<ConnectStateM1D>  (allDigPins, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_FILTER_TEST,GetPropVal<FloatM1D>         (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_EDGE_TEST,  GetPropVal<DSPTriggerEventM1D>(allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_TEST, GetPropVal<FloatM1D>     (allDigPins, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));

  VERBOSE(InitAtEndOfTestBlock()); // From this test forward call InitAtEndOfTestBlock() at end of each TEST() block
}

//------------------------------------------------------------------------------
// Verify property extended validation
//------------------------------------------------------------------------------
TEST(PropertiesExtendedValidation)
{
  PrintTestName();

  RestoreExtendedValidation restoreExtendedValidation;
  setExtendedValidation(true);

  int numPins(allDigPins.GetNumPins());
  StringS wave("__RF32_" + allDigPins.GetName());

  // DefineWaveform
  DefineWaveform waveform(wave, allDigPins, 1024, WDSP_DIG_SAMPLE_RATE_DEF);

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, allDigPins, StringM1D(numPins, wave)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allDigPins, 2));

  // Start
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, allDigPins, 1));

  // Call processEvent(UTL_DRIVER_EVENT_END_OF_TEST) to reach ExtendedValidation CheckAndClearStatus()
  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify NO_SUPPORT Properties return default values
//------------------------------------------------------------------------------
TEST(PropertiesNotSupported)
{
  PrintTestName();
  int num_pins(allDigPins.GetNumPins());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, allDigPins, DSPClockRefM1D(num_pins, UTL::DSP_CLOCK_REF_DDS1)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_SAMPLE_CLOCK_REFERENCE_DEF, GetPropVal<DSPClockRefM1D>(allDigPins, UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, allDigPins, DSPClockSourceM1D(num_pins, UTL::DSP_CLOCK_DUT)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_SAMPLE_CLOCK_SOURCE_DEF, GetPropVal<DSPClockSourceM1D>(allDigPins, UTL_DSP_PR_SAMPLE_CLOCK_SOURCE)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_BAND_REJECT_FILTER, allDigPins, DSPFilterTypeM1D(num_pins, UTL::DSP_FILTER_BANDPASS)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_BAND_REJECT_FILTER_DEF, GetPropVal<DSPFilterTypeM1D>(allDigPins, UTL_DSP_PR_BAND_REJECT_FILTER)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONFIGURATION, allDigPins, DSPConfigM1D(num_pins, UTL::DSP_CONFIG_NULL)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_CONFIGURATION_DEF, GetPropVal<DSPConfigM1D>(allDigPins, UTL_DSP_PR_CONFIGURATION)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_MODE_COAX1, allDigPins, DSPConnectModeM1D(num_pins, UTL::DSP_MODE_SE_SHORTED)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_CONNECT_MODE_COAX_DEF, GetPropVal<DSPConnectModeM1D>(allDigPins, UTL_DSP_PR_CONNECT_MODE_COAX1)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_MODE_COAX2, allDigPins, DSPConnectModeM1D(num_pins, UTL::DSP_MODE_SE_SHORTED)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_CONNECT_MODE_COAX_DEF, GetPropVal<DSPConnectModeM1D>(allDigPins, UTL_DSP_PR_CONNECT_MODE_COAX2)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_MODE_COAX3, allDigPins, DSPConnectModeM1D(num_pins, UTL::DSP_MODE_SE_SHORTED)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_CONNECT_MODE_COAX_DEF, GetPropVal<DSPConnectModeM1D>(allDigPins, UTL_DSP_PR_CONNECT_MODE_COAX3)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT_MODE_COAX4, allDigPins, DSPConnectModeM1D(num_pins, UTL::DSP_MODE_SE_SHORTED)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_CONNECT_MODE_COAX_DEF, GetPropVal<DSPConnectModeM1D>(allDigPins, UTL_DSP_PR_CONNECT_MODE_COAX4)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FUNCTION, allDigPins, DSPFunctionM1D(num_pins, UTL::DSP_FUNCTION_DC)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_FUNCTION_DEF, GetPropVal<DSPFunctionM1D>(allDigPins, UTL_DSP_PR_FUNCTION)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_RESOLUTION, allDigPins, DSPResolutionM1D(num_pins, UTL::DSP_RESOLUTION_HR)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_RESOLUTION_DEF, GetPropVal<DSPResolutionM1D>(allDigPins, UTL_DSP_PR_RESOLUTION)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_EVENT_START, allDigPins, DSPTriggerEventM1D(num_pins, UTL::DSP_TRIGGER_HIGH)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_TRIGGER_EVENT_DEF, GetPropVal<DSPTriggerEventM1D>(allDigPins, UTL_DSP_PR_TRIGGER_EVENT_START)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SAMPLES_PER_POINT, allDigPins, UnsignedM1D(num_pins, WDSP_DSP_PR_SAMPLES_PER_POINT_DEF+2)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_SAMPLES_PER_POINT_DEF, GetPropVal<UnsignedM1D>(allDigPins, UTL_DSP_PR_SAMPLES_PER_POINT)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DECIMATION_RATIO_READ, allDigPins, UnsignedM1D(num_pins, WDSP_DIG_DECIMATION_RATIO_READ_DEF+2)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_DECIMATION_RATIO_READ_DEF, GetPropVal<UnsignedM1D>(allDigPins, UTL_DSP_PR_DECIMATION_RATIO_READ)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DUT_IMPEDANCE, allDigPins, FloatM1D(num_pins, WDSP_DSP_PR_DUT_IMPEDANCE_DEF+2.3)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DSP_PR_DUT_IMPEDANCE_DEF, GetPropVal<FloatM1D>(allDigPins, UTL_DSP_PR_DUT_IMPEDANCE), 0.0));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_IF_READ, allDigPins, FloatM1D(num_pins, WDSP_DSP_PR_IF_READ_DEF+21.3)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DSP_PR_IF_READ_DEF, GetPropVal<FloatM1D>(allDigPins, UTL_DSP_PR_IF_READ), 0.0));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CARRIER_READ, allDigPins, FloatM1D(num_pins, WDSP_DSP_PR_CARRIER_READ_DEF+2.3)));
  VERBOSE_CHECK(checkClose(allDigPins, WDSP_DSP_PR_CARRIER_READ_DEF, GetPropVal<FloatM1D>(allDigPins, UTL_DSP_PR_CARRIER_READ), 0.0));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, allDigPins, BoolM1D(num_pins, true)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_LOW_PRECISION_MODE_DEF, GetPropVal<BoolM1D>(allDigPins, UTL_DSP_PR_LOW_PRECISION_MODE)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, allDigPins, BoolM1D(num_pins, true)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DSP_PR_LOW_SAMPLING_MODE_DEF, GetPropVal<BoolM1D>(allDigPins, UTL_DSP_PR_LOW_SAMPLING_MODE)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_SAMPLES, allDigPins, UnsignedM1D(num_pins, WDSP_DIG_FIR_FILTER_SAMPLES_TEST)));
  VERBOSE_CHECK(checkEqual(allDigPins, WDSP_DIG_FIR_FILTER_SAMPLES, GetPropVal<UnsignedM1D>(allDigPins, UTL_DSP_PR_FIR_FILTER_SAMPLES)));

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify lastSelection are cleared when PREPARE occurs and a
// cleared lastSelection cannot be PREPARED again.
//------------------------------------------------------------------------------
TEST(LastSelection)
{
  PrintTestName();

  PinML evenPinML(Dig_EvenB);
  PinML oddPinML(Dig_OddB);
  int evenNumPins(evenPinML.GetNumPins());
  int oddNumPins(oddPinML.GetNumPins());
  StringS waveNameEvenS("__RF32_Dig_EvenB");
  StringS waveNameOddS("__RF32_Dig_OddB");

  unsigned samples(1024);
  unsigned samples2(samples*4);

  {
    subTestHeader("Verify LastSelection is cleared and not prepared again if not selected");

    DefineWaveform defineWaveformOdd(waveNameOddS, oddPinML, samples, WDSP_DIG_SAMPLE_RATE_DEF);
    DefineWaveform defineWaveformEven(waveNameEvenS, evenPinML, samples, WDSP_DIG_SAMPLE_RATE_DEF);

    // Select both waveforms
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, oddPinML, StringM1D(oddNumPins, waveNameOddS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, evenPinML, StringM1D(evenNumPins, waveNameEvenS)));

    // Prepare performs the validation and should not error
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, oddPinML, 2));

    // Verify num samples is correct from prepare setting it.
    VERBOSE_CHECK(checkEqual(evenPinML, samples, GetPropVal<UnsignedM1D>(evenPinML, UTL_DSP_PR_POINTS)));
    VERBOSE_CHECK(checkEqual(oddPinML, samples, GetPropVal<UnsignedM1D>(oddPinML, UTL_DSP_PR_POINTS)));

    // Update the waveforms with new points
    FloatM converterRateM(WDSP_DIG_CONVERTER_RATE_MIN - 1.0e6); // program invalid rate
    defineWaveformOdd.SetPoints(samples2);
    defineWaveformEven.SetPoints(samples2);
    defineWaveformEven.SetSampleRateAndDecimationRatio(converterRateM, UTL_VOID);

    // select only the odd waveform
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, oddPinML, StringM1D(oddNumPins, waveNameOddS)));

    // Prepare performs the validation and should not error
    // If even waveform is validated it should fail due to converterRate.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, evenPinML, 2));

    // Verify num samples is correct from prepare setting it only Odd should have updated points.
    VERBOSE_CHECK(checkEqual(evenPinML, samples, GetPropVal<UnsignedM1D>(evenPinML, UTL_DSP_PR_POINTS)));
    VERBOSE_CHECK(checkEqual(oddPinML, samples2, GetPropVal<UnsignedM1D>(oddPinML, UTL_DSP_PR_POINTS)));
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify PR_WAVEFORM deletes waveforms
//------------------------------------------------------------------------------
TEST(DeleteWaveforms)
{
  PrintTestName();

  PinML evenPinML(Dig_EvenB);
  PinML oddPinML(Dig_OddB);
  int evenNumPins(evenPinML.GetNumPins());
  int oddNumPins(oddPinML.GetNumPins());
  StringS waveNameEvenS("__RF32_Dig_EvenB");
  StringS waveNameOddS("__RF32_Dig_OddB");

  unsigned samples(1024);

  {
    subTestHeader("Verify multiple SELECT_PATTERN_NAME gives error");
    DefineWaveform defineWaveform(waveNameEvenS, evenPinML, samples, WDSP_DIG_SAMPLE_RATE_DEF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, evenPinML, StringM1D(evenNumPins, waveNameEvenS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, evenPinML, StringM1D(evenNumPins, waveNameEvenS)));

    // Prepare performs the validation and should error
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, evenPinML, 2));

    subTestHeader("Verify deleting waveform clears reference count");

    // Delete waveform to clear the LastSelection cache of that waveform
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameEvenS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DELETE_TASK, waveform)));

    // Select waveform
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, evenPinML, StringM1D(evenNumPins, waveNameEvenS)));

    // Prepare performs the validation and should not error
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, evenPinML, 2));

    // Verify num samples is correct from prepare setting it.
    VERBOSE_CHECK(checkEqual(evenPinML, samples, GetPropVal<UnsignedM1D>(evenPinML, UTL_DSP_PR_POINTS)));

    // Delete waveform to clear the cache of that waveform
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DELETE_TASK, waveform)));
  }

  {
    subTestHeader("Verify all waveforms are cleared");
    unsigned samples2(samples*3);
    DefineWaveform defineWaveformOdd(waveNameOddS, oddPinML, samples2, WDSP_DIG_SAMPLE_RATE_DEF);
    DefineWaveform defineWaveformEven(waveNameEvenS, evenPinML, samples2, WDSP_DIG_SAMPLE_RATE_DEF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, oddPinML, StringM1D(oddNumPins, waveNameOddS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, evenPinML, StringM1D(evenNumPins, waveNameEvenS)));

    // Delete all waveforms from LastSelections cache
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DELETE_ALL_TASK, NULL)));

    // Select waveform
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, oddPinML, StringM1D(oddNumPins, waveNameOddS)));

    // Prepare performs the validation and should not error
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, oddPinML, 2));

    // Verify num samples is correct from prepare setting it.
    VERBOSE_CHECK(checkEqual(evenPinML, samples, GetPropVal<UnsignedM1D>(evenPinML, UTL_DSP_PR_POINTS)));
    VERBOSE_CHECK(checkEqual(oddPinML, samples2, GetPropVal<UnsignedM1D>(oddPinML, UTL_DSP_PR_POINTS)));
  }

  {
    subTestHeader("WDSP_PR_WAVEFORM Negative Test");

    // Unsupported Task
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DEFINE_TASK, NULL)));
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify property min and max values
//------------------------------------------------------------------------------
TEST(PropertiesNeg1)
{
  PrintTestName();

  // Make PinML with just B pins to avoid extended validate errors about A/B pins can only have 1 waveform.
  PinML pinML(Dig_EvenB + Dig_OddB);
  int numPinMLPins(pinML.GetNumPins());
  int numPins(allDigPins.GetNumPins());

  // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
  StringS waveNameS("__RF32_" + allDigPins.GetName());

  //----------------------------------------------------------------------------
  subTestHeader("Out of Range Trigger Delay; Expect Fail");
  std::vector<double> Delays = { MIN_TRIGGER_DELAY-1.0e-6,  MAX_TRIGGER_DELAY+1.0e-6 };
  for (auto delay : Delays) {
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, allDigPins, FloatM1D(numPins, delay)));
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Out of Range Real Points Expect Fail");
    const unsigned MIN_POINTS(1);
    std::vector<unsigned> Points = { MIN_POINTS-1, MAX_CAPT_SAMPLES_REAL_HW+1 };
    for (auto point : Points) {
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_POINTS, allDigPins, UnsignedM1D(numPins, point)));
    }
  }
  {
    subTestHeader("Out of Range Complex Points Expect Fail");
    const unsigned MIN_POINTS(1);

    // Downconversion
    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, allDigPins, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    std::vector<unsigned> Points = { MIN_POINTS-1, MAX_CAPT_SAMPLES_COMPLEX_HW+1 };
    for (auto point : Points) {
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_POINTS, allDigPins, UnsignedM1D(numPins, point)));
    }
    dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, allDigPins,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, carrierM1D, iFreqM1D));
  }

  //----------------------------------------------------------------------------
  subTestHeader("Out of Range Loop Count; Expect Fail");
  std::vector<unsigned> Counts = { MIN_LOOP_COUNTS-1, MAX_LOOP_COUNTS+1 };
  for (auto count : Counts) {
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_LOOP_COUNT, allDigPins, UnsignedM1D(numPins, count)));
  }

  //----------------------------------------------------------------------------
  subTestHeader("Out of Range UTP Averages; Expect Fail");
  std::vector<unsigned> Averages = { MIN_UTP_AVERAGES-1,  MAX_UTP_AVERAGES+1 };
  for (auto average : Averages) {
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_UTP_AVERAGES, allDigPins, UnsignedM1D(numPins, average)));
  }

  //----------------------------------------------------------------------------
  subTestHeader("Out of Range Trigger Source Start; Expect Fail");
  std::vector <DSP_TRIGGER_SOURCE> Sources = { DSP_TRIGGER_INTERNAL, DSP_TRIGGER_DUT };
  for (auto source : Sources) {
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_SOURCE_START, allDigPins, DSPTriggerSourceM1D(numPins, source)));
  }

  //----------------------------------------------------------------------------
  subTestHeader("Out of Range Converter Selection; Expect Fail");
  std::vector <DSP_CONVERTER_SELECTION> Converters = { DSP_CONVERTER_LOW_SPEED, DSP_CONVERTER_HIGH_SPEED };
  for (auto converter : Converters) {
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_SELECTION, allDigPins, DSPConverterSelectionM1D(numPins, converter)));  // test is does produce an error
  }

  //----------------------------------------------------------------------------
  subTestHeader("Out of Range Filter Type; Expect Fail");
  std::vector <DSP_FILTER_TYPE> Filters = { DSP_FILTER_BANDPASS, DSP_FILTER_NOISE, DSP_FILTER_BAND_REJECT };
  for (auto filter : Filters) {
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_FILTER, allDigPins, DSPFilterTypeM1D(numPins, filter)));  // test is does produce an error
  }

  //----------------------------------------------------------------------------
  subTestHeader("UTL_DSP_PR_READ_SETUP not supported; Expect Fail");
  // Struct values do not matter since this property is not supported
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_READ_SETUP, pinML, UTL_DSP_READ_SETUP_STRUCT(UTL_DSP_READ_SETUP_TASK, 1,2,3,4,5)));

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Sample Rates");

    std::vector<double>  InvalidSampleRates = { WDSP_DIG_SAMPLE_RATE_MIN-1, WDSP_DIG_SAMPLE_RATE_MAX+1};
    for (auto invalidSampleRate : InvalidSampleRates) {
      DefineWaveform defineWaveform(waveNameS, pinML, 1024, WDSP_DIG_SAMPLE_RATE_DEF);
      defineWaveform.SetSampleRateAndDecimationRatio(invalidSampleRate, UTL_VOID);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

      // Prepare performs the validation
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      VERBOSE(InitAtEndOfTestBlock()); // inside for loop to clear lastSelections
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Decimation Ratios");

    std::vector<unsigned>InvalidDecimationRatios = { WDSP_DIG_DECIMATION_RATIO_MIN-1, WDSP_DIG_DECIMATION_RATIO_MAX+1};
    for (auto invalidDecimationRatio : InvalidDecimationRatios) {
      DefineWaveform defineWaveform(waveNameS, pinML, 1024, WDSP_DIG_SAMPLE_RATE_DEF);
      defineWaveform.SetSampleRateAndDecimationRatio(WDSP_DIG_SAMPLE_RATE_DEF, invalidDecimationRatio);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

      // Prepare performs the validation
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      VERBOSE(InitAtEndOfTestBlock()); // inside for loop to clear lastSelections
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Different Decimation Ratios on a slot");

    // pin               SITE_1          SITE_2          SITE_3          SITE_4   Decimation Ratio
    // ---------- --------------  --------------  --------------  --------------- ----------------
    // Dig_OddB;  Slot13.DIG_1_B; Slot13.DIG_3_B; Slot14.DIG_1_B; Slot14.DIG_3_B;      1
    // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;      2

    StringS waveName1S("__RF32_Dig_OddB");
    StringS waveName2S("__RF32_Dig_EvenA");

    DefineWaveform defineWaveform1(waveName1S, Dig_OddB,  1024, WDSP_DIG_SAMPLE_RATE_DEF);
    DefineWaveform defineWaveform2(waveName2S, Dig_EvenA, 1024, WDSP_DIG_SAMPLE_RATE_DEF);

    defineWaveform1.SetSampleRateAndDecimationRatio(WDSP_DIG_SAMPLE_RATE_DEF, 1);
    defineWaveform2.SetSampleRateAndDecimationRatio(WDSP_DIG_SAMPLE_RATE_DEF, 2);

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Dig_OddB,  StringM1D(1, waveName1S)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Dig_EvenA, StringM1D(1, waveName2S)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allDigPins, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Different UTL_COMPLEX_OR_REAL on a slot");

    // pin               SITE_1          SITE_2          SITE_3          SITE_4   mode
    // ---------- --------------  --------------  --------------  --------------- -------
    // Dig_OddB;  Slot13.DIG_1_B; Slot13.DIG_3_B; Slot14.DIG_1_B; Slot14.DIG_3_B; real
    // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A; complex

    StringS waveName1S("__RF32_Dig_OddB");
    StringS waveName2S("__RF32_Dig_EvenA");

    DefineWaveform defineWaveform1(waveName1S, Dig_OddB,  1024, WDSP_DIG_SAMPLE_RATE_DEF, 2, 1, 1, UTL_REAL);
    DefineWaveform defineWaveform2(waveName2S, Dig_EvenA, 1024, WDSP_DIG_SAMPLE_RATE_DEF, 2, 1, 1, UTL_COMPLEX);

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Dig_OddB,  StringM1D(1, waveName1S)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Dig_EvenA, StringM1D(1, waveName2S)));

    // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
    FloatM1D carrierM1D(1, 123.0), iFreqM1D(1, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, Dig_OddB,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, carrierM1D, iFreqM1D)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, Dig_EvenA, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK,  carrierM1D, iFreqM1D)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allDigPins, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Points");

    std::vector<unsigned>InvalidPoints = { 0, MAX_CAPT_SAMPLES_REAL_HW+1};
    for (auto invalidPoints : InvalidPoints) {
      DefineWaveform defineWaveform(waveNameS, pinML, invalidPoints, WDSP_DIG_SAMPLE_RATE_DEF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

      // Prepare performs the validation
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      VERBOSE(InitAtEndOfTestBlock()); // inside for loop to clear lastSelections
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid LoopCount");

    // MAX_CAPT_SAMPLES_REAL_HW = 2 Giga 16-bit Samples per digitizer channel
    // MAX_LOOP_COUNTS = 65535
    //
    // bool ddc = pr.DownconversionStatus->GetCache(lastSelection.instance);
    // unsigned short ddc_factor = (ddc ? 2 : 1);
    // unsigned loops = waveform->GetLoopCount()[lastSelection.site];
    // unsigned int max_loops = MAX_CAPT_SAMPLES_REAL_HW / (samples * ddc_factor);
    // max_loops = (max_loops > MAX_LOOP_COUNTS ? MAX_LOOP_COUNTS : max_loops);
    //
    // samples          32768   65536 131072 262144  16384  32768  65536 131072
    // ddc_factor           1       1      1      1      2      2      2      2
    // max_loops        65536   32768  16384   8192  65536  32768  16384   8192
    // real max         65535   32768  16384   8192  65535  32768  16384   8192
    // invalid loops    65536   32769  16385   8193  65536  32769  16385   8193 // real_max + 1

    struct LoopCountStruct
    {
      unsigned samples;
      unsigned ddc_factor;
      unsigned invalid_loop_count;

      LoopCountStruct(unsigned samples, unsigned ddc_factor, unsigned invalid_loop_count) :
        samples(samples), ddc_factor(ddc_factor), invalid_loop_count(invalid_loop_count) {}
    };

    std::vector<LoopCountStruct>InvalidLoopCountStructs = {
      LoopCountStruct( 32768, 1, 65536),
      LoopCountStruct( 65536, 1, 32769),
      LoopCountStruct(131072, 1, 16385),
      LoopCountStruct(262144, 1,  8193),
      LoopCountStruct( 16384, 2, 65536),
      LoopCountStruct( 32768, 2, 32769),
      LoopCountStruct( 65536, 2, 16385),
      LoopCountStruct(131072, 2,  8193)
    };

    for (auto itr : InvalidLoopCountStructs) {
      unsigned samples           (itr.samples);
      unsigned ddc_factor        (itr.ddc_factor);
      unsigned invalid_loop_count(itr.invalid_loop_count);

      UnsignedM decimationRatioM(1);
      UnsignedM utpAveragesM(1);
      UnsignedM loopCountM(1);
      UTL_COMPLEX_OR_REAL complexOrReal(ddc_factor == 1 ? UTL_REAL : UTL_COMPLEX);

      bool downConversionStatus((ddc_factor == 1) ? false : true);
      dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS, pinML, BoolM1D (numPinMLPins, downConversionStatus));

      DefineWaveform defineWaveform(waveNameS, pinML, samples, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      defineWaveform.SetLoopCount(invalid_loop_count);
      defineWaveform.SetSampleRateAndDecimationRatio((ddc_factor == 1) ? WDSP_DIG_SAMPLE_RATE_DEF : MAX_SAMPLE_RATE_DDC, decimationRatioM);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

      // Prepare performs the validation
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      VERBOSE(InitAtEndOfTestBlock()); // inside for loop to clear lastSelections
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid UTPAverages");

    struct UTPAveragesStruct
    {
      unsigned ddc_factor;
      unsigned invalid_utp_averages;

      UTPAveragesStruct(unsigned ddc_factor, unsigned invalid_utp_averages) :
        ddc_factor(ddc_factor), invalid_utp_averages(invalid_utp_averages) {}
    };

    std::vector<UTPAveragesStruct>InvalidUTPAveragesStructs = {
      UTPAveragesStruct(1, 0),
      UTPAveragesStruct(1, 1+MAX_UTP_AVERAGES),
      UTPAveragesStruct(2, 1+MAX_UTP_AVERAGES)
    };

    for (auto itr : InvalidUTPAveragesStructs) {
      unsigned ddc_factor          (itr.ddc_factor);
      unsigned invalid_utp_averages(itr.invalid_utp_averages);

      bool downConversionStatus((ddc_factor == 1) ? false : true);
      dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS, pinML, BoolM1D (numPinMLPins, downConversionStatus));

      UnsignedM decimationRatioM(1);
      UnsignedM loopCountM(1);
      UTL_COMPLEX_OR_REAL complexOrReal(ddc_factor == 1 ? UTL_REAL : UTL_COMPLEX);

      DefineWaveform defineWaveform(waveNameS, pinML, 1024, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, invalid_utp_averages, loopCountM, complexOrReal);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

      // Prepare performs the validation
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      VERBOSE(InitAtEndOfTestBlock()); // inside for loop to clear lastSelections
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("ddc && waveform->IsReal()");

    UnsignedM samplesM(1024);
    UnsignedM decimationRatioM(1);
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);

    dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS, pinML, BoolM1D (numPinMLPins, true)); // ddc = true
    DefineWaveform defineWaveform(waveNameS, pinML, samplesM, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, utpAveragesM, loopCountM, UTL_REAL); // real = true
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("!ddc && !waveform->IsReal()");

    UnsignedM samplesM(1024);
    UnsignedM decimationRatioM(1);
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);

    dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS, pinML, BoolM1D (numPinMLPins, false)); // ddc = false
    DefineWaveform defineWaveform(waveNameS, pinML, samplesM, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, utpAveragesM, loopCountM, UTL_COMPLEX); // real = false
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Timeouts");

    std::vector<FloatS> InvalidTimeouts = { -1e-9, 120+1e-9 };
    for (auto timeout : InvalidTimeouts) {
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, timeout));
    }

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Envelope Power Window");

    unsigned int InvalidPowerWindow = 1000+1;  // exceeds number of samples
    DefineWaveform defineWaveform(waveNameS, pinML, 1000, WDSP_DIG_SAMPLE_RATE_DEF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML, BoolM1D(numPinMLPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, pinML, UnsignedM1D(numPinMLPins, InvalidPowerWindow)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // After PREPARE clear lastSelections before SELECTED_PATTERN_NAME
    // or will get Extended Validation Error.
    VERBOSE(InitAtEndOfTestBlock());

    // Modulo restriction validation
    InvalidPowerWindow = isMod2 ? 997 : 998;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML, BoolM1D(numPinMLPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, pinML, UnsignedM1D(numPinMLPins, InvalidPowerWindow)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Envelope Power Hold");

    unsigned int InvalidPowerHold = 1000;  // must be less than number of samples
    DefineWaveform defineWaveform(waveNameS, pinML, 1000, WDSP_DIG_SAMPLE_RATE_DEF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML, BoolM1D(numPinMLPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, pinML, UnsignedM1D(numPinMLPins, 1000))); // Power window must be set to Mod 8 value
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, pinML, UnsignedM1D(numPinMLPins, InvalidPowerHold)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // After PREPARE clear lastSelections before SELECTED_PATTERN_NAME
    // or will get Extended Validation Error.
    VERBOSE(InitAtEndOfTestBlock());

    // Modulo restriction validation
    InvalidPowerHold = 1;
    InvalidPowerHold = isMod2 ? 5 : 6;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML, BoolM1D(numPinMLPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, pinML, UnsignedM1D(numPinMLPins, 8))); // Power window must be set to Mod 8 value
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, pinML, UnsignedM1D(numPinMLPins, InvalidPowerHold)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Combination of Envelope Power Hold and Envelope Power Window");

    // combination can not exceed number of samples
    unsigned int PowerHold = 96;
    unsigned int PowerWindow = 904;
    DefineWaveform defineWaveform(waveNameS, pinML, 999, WDSP_DIG_SAMPLE_RATE_DEF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML, BoolM1D(numPinMLPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, pinML, UnsignedM1D(numPinMLPins, PowerHold)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, pinML, UnsignedM1D(numPinMLPins, PowerWindow)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Envelope Power Ratio");

    unsigned int InvalidPowerRatio = 3;
    DefineWaveform defineWaveform(waveNameS, pinML, 1000, WDSP_DIG_SAMPLE_RATE_DEF);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML, BoolM1D(numPinMLPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, pinML, UnsignedM1D(numPinMLPins, InvalidPowerRatio)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Different Envelope Power Ratio on a slot");

    // pin               SITE_1          SITE_2          SITE_3          SITE_4   Envelope Power Ratio
    // ---------- --------------  --------------  --------------  --------------- ----------------
    // Dig_OddB;  Slot13.DIG_1_B; Slot13.DIG_3_B; Slot14.DIG_1_B; Slot14.DIG_3_B;      1
    // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;      2

    StringS waveName1S("__RF32_Dig_OddB");
    StringS waveName2S("__RF32_Dig_EvenA");

    DefineWaveform defineWaveform1(waveName1S, Dig_OddB,  1024, WDSP_DIG_SAMPLE_RATE_DEF);
    DefineWaveform defineWaveform2(waveName2S, Dig_EvenA, 1024, WDSP_DIG_SAMPLE_RATE_DEF);

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Dig_OddB,  StringM1D(1, waveName1S)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Dig_EvenA, StringM1D(1, waveName2S)));

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, allDigPins, BoolM1D(numPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, Dig_OddB, UnsignedM1D(1, 1)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, Dig_EvenA, UnsignedM1D(1, 2)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allDigPins, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid Combination of Decimation Ratio and Envelope Power Ratio");

    unsigned int DecimationRatio = WDSP_DIG_DECIMATION_RATIO_MAX;
    unsigned int EnvelopePowerRatio = 2;
    DefineWaveform defineWaveform(waveNameS, pinML, 1024, WDSP_DIG_SAMPLE_RATE_DEF);
    defineWaveform.SetSampleRateAndDecimationRatio(WDSP_DIG_SAMPLE_RATE_DEF, DecimationRatio);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML, BoolM1D(numPinMLPins, true)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, pinML, UnsignedM1D(numPinMLPins, EnvelopePowerRatio)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Requested capture size out of range");

    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    unsigned const decimationRatio(1);

    {
      UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

      // This combination will push paddedCaptureSize just over maxCapture
      // although captureSize is well under that amount.
      unsigned const utpAverages(4096);
      unsigned const loopCount(3278);
      unsigned samples(130);

      UnsignedM decimationRatioM(decimationRatio);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loopCount);
      unsigned  captureSize(ComputeCaptureSize((complexOrReal == UTL_COMPLEX), samples));
      UnsignedM pointsM(captureSize);

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, carrierM1D, iFreqM1D)));
      DefineWaveform defineWaveform(waveNameS, pinML, pointsM, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // After PREPARE clear lastSelections before SELECTED_PATTERN_NAME
      // or will get Extended Validation Error.
      VERBOSE(InitAtEndOfTestBlock());
    }

    {
      UTL_COMPLEX_OR_REAL complexOrReal(UTL_COMPLEX);

      // This combination will push paddedCaptureSize just over maxCapture
      // although captureSize is well under that amount.
      unsigned const utpAverages(4096);
      unsigned const loopCount(3278);
      unsigned samples(129);

      UnsignedM decimationRatioM(decimationRatio);
      UnsignedM utpAveragesM(utpAverages);
      UnsignedM loopCountM(loopCount);
      unsigned  captureSize(ComputeCaptureSize((complexOrReal == UTL_COMPLEX), samples));
      UnsignedM pointsM(captureSize);

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK,  carrierM1D, iFreqM1D)));
      DefineWaveform defineWaveform(waveNameS, pinML, pointsM, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));
    }

    VERBOSE(InitAtEndOfTestBlock()); // inside for loop to clear lastSelections
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid UTP Sync Average Requested Sample Count");

    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    BoolM1D  utpSyncM1D(numPins, true);

    {
      std::vector<unsigned>InvalidPoints = { MIN_SAMPLES-REAL_SAMPLES_MODULUS, MIN_SAMPLES+REAL_SAMPLES_MODULUS+1 };
      UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
      UnsignedM decimationRatioM(1);
      UnsignedM utpAveragesM(2);
      UnsignedM loopCountM(1);

      for (auto invalidPoints : InvalidPoints) {
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, carrierM1D, iFreqM1D)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

        DefineWaveform defineWaveform(waveNameS, pinML, invalidPoints, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));
        NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // After PREPARE clear lastSelections before SELECTED_PATTERN_NAME
        // or will get Extended Validation Error.
        VERBOSE(InitAtEndOfTestBlock());
      }
    }

    {
      std::vector<unsigned>InvalidPoints = { MIN_SAMPLES-COMPLEX_SAMPLES_MODULUS, MIN_SAMPLES+COMPLEX_SAMPLES_MODULUS+1 };
      UTL_COMPLEX_OR_REAL complexOrReal(UTL_COMPLEX);
      UnsignedM decimationRatioM(2);
      UnsignedM utpAveragesM(2);
      UnsignedM loopCountM(1);

      for (auto invalidPoints : InvalidPoints) {
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK,  carrierM1D, iFreqM1D)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

        DefineWaveform defineWaveform(waveNameS, pinML, invalidPoints, WDSP_DIG_SAMPLE_RATE_DEF, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPinMLPins, waveNameS)));

        // The PREPARE below will not give error for mod1/2 fw
        // for invalidPoints = MIN_SAMPLES+COMPLEX_SAMPLES_MODULUS+1 (145)
        // Allows mod1 capture size for complex captures.
        // Does give error for mod16/32 fw.

        NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));// Will not give error for mod2 fw.  Mod1 is for complex captures.

        // After PREPARE clear lastSelections before SELECTED_PATTERN_NAME
        // or will get Extended Validation Error.
        VERBOSE(InitAtEndOfTestBlock()); // inside for loop to clear lastSelections
      }
    }
  }
}

//------------------------------------------------------------------------------
// Different converter rates on a board
//------------------------------------------------------------------------------
TEST(PropertiesNeg2)
{
  PrintTestName();

  int numPins(allDigPins.GetNumPins());

  //----------------------------------------------------------------------------
  {
    subTestHeader("Different converter rates are not on last selected pattern name; Expect pass");

    // This test needs more pins so allow the ExtendedValidation error to occur.

    // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
    int invalidPinIndex(2); // Dig_EvenA
    StringS waveValid  ("__RF32_" + allDigPins.GetName());
    StringS waveInvalid("__RF32_" + allDigPins[invalidPinIndex].GetName());
    DefineWaveform waveformValid(waveValid, allDigPins - allDigPins[invalidPinIndex], 1024, WDSP_DIG_SAMPLE_RATE_MIN);
    DefineWaveform waveformInvalid(waveInvalid, allDigPins[invalidPinIndex], 1024, WDSP_DIG_SAMPLE_RATE_MAX);
    StringM1D waveM1D(numPins, waveValid);
    waveM1D[SITE_1][invalidPinIndex] = waveInvalid;
    waveM1D[SITE_2][invalidPinIndex] = waveInvalid;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, allDigPins, waveM1D));

    // Prepare performs the validation
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allDigPins, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("Different converter rates are on last selected pattern name; Expect fail");

    // This test needs more pins so allow the ExtendedValidation error to occur.

    // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
    int invalidPinIndex(3); // Dig_EvenB
    StringS waveValid  ("__RF32_" + allDigPins.GetName());
    StringS waveInvalid("__RF32_" + allDigPins[invalidPinIndex].GetName());
    DefineWaveform waveformValid(waveValid, allDigPins - allDigPins[invalidPinIndex], 1024, WDSP_DIG_SAMPLE_RATE_MIN);
    DefineWaveform waveformInvalid(waveInvalid, allDigPins[invalidPinIndex], 1024, 2.5e9); // WDSP_DIG_SAMPLE_RATE_MAX);
    StringM1D waveM1D(numPins, waveValid);
    waveM1D[SITE_1][invalidPinIndex] = waveInvalid;
    waveM1D[SITE_2][invalidPinIndex] = waveInvalid;

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, allDigPins, waveM1D));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allDigPins, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Converter Rate out of range
//------------------------------------------------------------------------------
TEST(PropertiesNeg3)
{
  PrintTestName();

  PinML pinML(Dig_EvenB + Dig_OddB);
  int numPins(pinML.GetNumPins());

  {
    subTestHeader("Converter Rate out of range");

    // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
    StringS wave("__RF32_" + pinML.GetName());
    DefineWaveform waveform(wave, pinML, 1024, WDSP_DIG_SAMPLE_RATE_MIN, WDSP_DIG_DECIMATION_RATIO_MIN+1);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2)); // Converter Rate out of range

    VERBOSE(InitAtEndOfTestBlock());
  }

#if 0 // TODO - TBD, Move this to a positive test
  {
    subTestHeader("DDC frequency is not valid");

    // Write a valid NCO for a higher converter rate and decimation of 2
    double highConverterRate(2.5e9);
    double CarrierFreq  (1.2e9);
    double IFFreq       (0.0);
    FloatM1D CarrierM1D (numPins, CarrierFreq);
    FloatM1D IFM1D      (numPins, IFFreq);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE, pinML, FloatM1D(numPins, highConverterRate)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, CarrierM1D, IFM1D)));

    // Define waveform with a lower converter rate to make NCO invalid.
    StringS waveNameS("invalidNcoFreq");
    double converterRate(1.9e9);
    unsigned decimationRatio(2);
    unsigned points(1024);
    unsigned utpAverages(1);
    unsigned loopCount(1);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_COMPLEX);

    DefineWaveform defineWaveform(waveNameS, pinML,  points, converterRate,decimationRatio, utpAverages, loopCount, complexOrReal);

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));

    // Prepare performs the validation
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }
#endif
}

//------------------------------------------------------------------------------
// Define Waveform, call SELECTED_PATTERN_NAME, then INITIALIZE on Odd Pins.
// Call PREPARE and verify both Odd and Even values.
//------------------------------------------------------------------------------
TEST(PrepareAfterInitialize)
{
  PrintTestName();

  PinML pinML(Dig_EvenB + Dig_OddB);
  int numPins(pinML.GetNumPins());

  // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
  StringS wave("__RF32_" + pinML.GetName());
  unsigned numPoints(1024);
  DefineWaveform waveform(wave, pinML, numPoints, WDSP_DIG_SAMPLE_RATE_MIN+6000);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));

  // Odd pins should go to default values, Even pins should stay programmed.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, Dig_Odd, 1)); // value 1 is ignored

  // Prepare pinML but only Even pins should have something to prepare.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2)); // value is 2 when called by RF. Required by WDSP

  // Both Dig_Odd and Dig_Even pins should have the same Waveform sample rate because prepare occurs on both channels of the given pins
  VERBOSE_CHECK(checkClose(Dig_Even, (WDSP_DIG_SAMPLE_RATE_MIN+6000), GetPropVal<FloatM1D>   (Dig_Even, UTL_DSP_PR_SAMPLE_RATE), 1e-12));
  VERBOSE_CHECK(checkClose(Dig_Odd,  (WDSP_DIG_SAMPLE_RATE_MIN+6000), GetPropVal<FloatM1D>   (Dig_Odd,  UTL_DSP_PR_SAMPLE_RATE), 1e-12));

  // Initialized Dig_Odd should have default number of points but not-initialized Dig_Even should have the Waveform numPoints.
  VERBOSE_CHECK(checkEqual(Dig_Even, numPoints,                       GetPropVal<UnsignedM1D>(Dig_Even, UTL_DSP_PR_POINTS)));
  VERBOSE_CHECK(checkEqual(Dig_Odd,  WDSP_DIG_POINTS_DEF,             GetPropVal<UnsignedM1D>(Dig_Odd,  UTL_DSP_PR_POINTS)));

  // Converter rate is per board so should be the programmed rate.
  VERBOSE_CHECK(checkClose(pinML, (WDSP_DIG_CONVERTER_RATE_MIN+6000), GetPropVal<FloatM1D>(pinML, UTL_DSP_PR_CONVERTER_RATE), 1e-12));

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Call prepare with default values
//------------------------------------------------------------------------------
TEST(Prepare1)
{
  PrintTestName();

  PinML pinML(Dig_EvenB + Dig_OddB);
  int numPins(pinML.GetNumPins());

  // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
  StringS wave("__RF32_" + pinML.GetName());
  DefineWaveform waveform(wave, pinML, 1024, WDSP_DIG_SAMPLE_RATE_DEF);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2)); // value is 2 when called by RF. Required by WDSP_DIG
  VERBOSE_CHECK(checkClose(pinML, WDSP_DIG_SAMPLE_RATE_DEF*WDSP_DIG_DECIMATION_RATIO_DEF, GetPropVal<FloatM1D>(pinML, UTL_DSP_PR_CONVERTER_RATE), 1e-12));

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Call prepare with non-default values
//------------------------------------------------------------------------------
TEST(Prepare2)
{
  PrintTestName();

  PinML pinML(Dig_EvenB + Dig_OddB);
  int numPins(pinML.GetNumPins());

  // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
  StringS wave("__RF32_" + pinML.GetName());
  DefineWaveform waveform(wave, pinML, 1024, WDSP_DIG_SAMPLE_RATE_MIN+3); // Set Sample Rate to non-default value
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Get Converter Rate
  VERBOSE_CHECK(checkClose(pinML, WDSP_DIG_CONVERTER_RATE_MIN+3, GetPropVal<FloatM1D>(allDigPins, UTL_DSP_PR_CONVERTER_RATE), 1e-12));

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Prepare with disabled sites
//------------------------------------------------------------------------------
TEST(PrepareWithDisabledSites)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  subTestHeader("Prepare One Pin with One Active Site");

  // constants
  const unsigned testPoints(17184); // real UTP average capture requires mod 32
  const unsigned testUtpAverages(3);
  const unsigned testLoopCount(2);
  const double   testConverterRate(WDSP_DIG_CONVERTER_RATE_2000M);
  const unsigned testDecimationRatio(4);
  const double   testSampleRate(testConverterRate / testDecimationRatio);

  const bool isComplex(false);
  const UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  // SITE_1 and SITE_2 are on the same WDSPD (different slices)
  const SITE testSite(SITE_2);
  const SITE otherSite(SITE_1);
  const PinML pinML(allDigPins);
  const int numPins(pinML.GetNumPins());
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1)); // value 1 is ignored

  // Reduce number of sites
  {
    SiteSetRestore siteSetRestore(testSite);

    PinML evenAML(Dig_EvenA);
    int numEvenAPins(evenAML.GetNumPins());
    StringS wave("PrepareWithDisabledSites");
    UnsignedM pointsM(testPoints);
    FloatM sampleRateM(testConverterRate);
    UnsignedM decimationRatioM(testDecimationRatio);
    UnsignedM utpAveragesM(testUtpAverages);
    UnsignedM loopCountM(testLoopCount);

    DefineWaveform defineWaveform (wave, evenAML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, evenAML, StringM1D(numEvenAPins, wave));
    dspPM->WriteProperty(UTL_DSP_PR_PREPARE, evenAML, 2);
  }
  // Restore to active sites

  // Get property values from cache for all pins for active sites
  FloatM1D    actConverterRateM1D   (GetPropVal<FloatM1D>    (pinML, UTL_DSP_PR_CONVERTER_RATE));
  FloatM1D    actSampleRateM1D      (GetPropVal<FloatM1D>    (pinML, UTL_DSP_PR_SAMPLE_RATE));
  UnsignedM1D actDecimationRatioM1D (GetPropVal<UnsignedM1D> (pinML, UTL_DSP_PR_DECIMATION_RATIO));
  UnsignedM1D actPointsM1D          (GetPropVal<UnsignedM1D> (pinML, UTL_DSP_PR_POINTS));
  UnsignedM1D actLoopCountM1D       (GetPropVal<UnsignedM1D> (pinML, UTL_DSP_PR_LOOP_COUNT));
  UnsignedM1D actUtpAveragesM1D     (GetPropVal<UnsignedM1D> (pinML, UTL_DSP_PR_UTP_AVERAGES));

  // Read registers
  IntM1D actCaptureSizeM1D (ReadRegister(DIG_CAPTURE_SZ, reg, pinML));

  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    for (int idx(0); idx < numPins; ++idx) {
      VERBOSE_TEXT(std::cout << "site:" << site << " pinIndex:" << idx << std::endl);
      double   expConverterRate(WDSP_DIG_CONVERTER_RATE_DEF);
      double   expSampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
      unsigned expDecimationRatio(WDSP_DIG_DECIMATION_RATIO_DEF);
      unsigned expPoints(WDSP_DIG_POINTS_DEF);
      unsigned expLoopCount(WDSP_DIG_LOOP_COUNT_DEF);
      unsigned expUtpAverages(WDSP_DIG_UTP_AVERAGES_DEF);
      unsigned expCaptureSize(0);

      // Adjust expected values for the prepared site and pin
      if ((site == testSite) || (site == otherSite)) { // These sites are on the same board
        // These are the same for all channel instances on the board.
        expConverterRate = testConverterRate ;
        if (site == testSite) { // This is the site that was prepared
          // These are the same for all channel instances on the same slice
          expSampleRate      = testSampleRate;
          expDecimationRatio = testDecimationRatio;
          if (idx >= 2) { // EvenA was prepared but EvenA (idx=2) and EvenB (idx=3) share the same resources
            // These are per channel instance
            expPoints          = testPoints;
            expLoopCount       = testLoopCount;
            expUtpAverages     = testUtpAverages;
            expCaptureSize     = ComputeCaptureSize(complexOrReal == UTL_COMPLEX, testPoints);
          }
        }
      }

#if KEEP
      std::cout << "expSampleRate: "      << expSampleRate      << " actSampleRate: "      << actSampleRateM1D[site][idx]      << std::endl;
      std::cout << "expConverterRate: "   << expConverterRate   << " actConverterRate: "   << actConverterRateM1D[site][idx]   << std::endl;
      std::cout << "expDecimationRatio: " << expDecimationRatio << " actDecimationRatio: " << actDecimationRatioM1D[site][idx] << std::endl;
      std::cout << "expPoints: "          << expPoints          << " actPoints: "          << actPointsM1D[site][idx]          << std::endl;
      std::cout << "expLoopCount: "       << expLoopCount       << " actLoopCount: "       << actLoopCountM1D[site][idx]       << std::endl;
      std::cout << "expUtpAverages: "     << expUtpAverages     << " actUtpAverages: "     << actUtpAveragesM1D[site][idx]     << std::endl;
      std::cout << "expCaptureSize: "     << expCaptureSize     << " actCaptureSize: "     << actCaptureSizeM1D[site][idx]     << std::endl;
#endif

      CHECK_EQUAL(expSampleRate, actSampleRateM1D[site][idx]);
      CHECK_EQUAL(expConverterRate, actConverterRateM1D[site][idx]);
      CHECK_EQUAL(expDecimationRatio, actDecimationRatioM1D[site][idx]);
      CHECK_EQUAL(expPoints, actPointsM1D[site][idx]);
      CHECK_EQUAL(expLoopCount, actLoopCountM1D[site][idx]);
      CHECK_EQUAL(expUtpAverages, actUtpAveragesM1D[site][idx]);
      CHECK_EQUAL(expCaptureSize, actCaptureSizeM1D[site][idx]);
    }
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Setup to capture a waveform and program to non-initialized state.
// Call UTL_DSP_PR_INITIALIZE property and verify hardware is programmed to initialized state.
//------------------------------------------------------------------------------
TEST(HardwareInitializeAfterPrepare)
{
  PrintTestName();

  struct HardwareTestStruct
  {
    unsigned samples;
    unsigned utpAverages;
    unsigned loopCount;

    HardwareTestStruct(unsigned samples, unsigned utpAverages, unsigned loopCount) :
      samples(samples), utpAverages(utpAverages), loopCount(loopCount) {}
  };

  std::vector<HardwareTestStruct> hardwareTestStruct = {
    // samples  utpAverages  loopCount
    {     2048,           1,         1},
    {     2048,           5,         3}

  };

  for (auto test : hardwareTestStruct) {

    std::stringstream ss;
    ss << "samples " << test.samples
       << " utpAverages " << test.utpAverages
       << " loopCount " << test.loopCount;
    subTestHeader(ss.str());

    const UnsignedM captureSize(test.samples);
    StringS waveNameS("HardwareInitializeAfterPrepare");
    UnsignedM utpAveragesM(test.utpAverages);
    UnsignedM loopCountM(test.loopCount);

    bool      real(true);
    UnsignedS userDecimationS(UTL_VOID);
    FloatS    userRateS(WDSP_DIG_CONVERTER_RATE_MIN+12000);
    UnsignedM userDecimationM(userDecimationS);
    FloatM    userRateM(userRateS);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(1e-6));

    PinML pinML(Dig_EvenB + Dig_OddB);
    int numPins(pinML.GetNumPins());

    const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
    Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());

    // Verify clock parameters
    VERBOSE_CHECK(VerifyRateAndDecimation(real, userDecimationS, userRateS) == true);

    // Init Clock Subsystem
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));

    Core::HWContext::ResourcePusher push(hwc, pinRsrc);

    // DefineWaveform
    UTL_COMPLEX_OR_REAL complexOrReal(real ? UTL_REAL : UTL_COMPLEX);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, userRateM, userDecimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    VERBOSE_CHECK(waveform != NULL);

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // send START to start capturing. Don't care what the data is being captured.
    // Just going to test the capture has stopped and the DIG_CAPTURE_SZ = 0.

    dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1);

    WDSPSupport::IncorrectClockHwStates incorrectClockHwStates;
    VERBOSE(WDSPSupport::reference().GetIncorrectInitialHwRegStates(hwc, incorrectClockHwStates));
    VERBOSE_CHECK(!incorrectClockHwStates.empty());  // expect fails because not at initialized state.

    // Verify registers are not at default values
    VERBOSE_CHECK(!VerifyDigCaptureSzZero(hwc, false));
    if (test.utpAverages != 1)
      VERBOSE_CHECK(!VerifyUtpAveragesDefault(hwc, false));
    if (test.loopCount != 1)
      VERBOSE_CHECK(!VerifyLoopCountDefault(hwc, false));

    // Only Initialize some pins, the whole board should be initialized.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, Dig_EvenA, 1)); // value 1 is ignored

    // Check h/w in initialized state
    VERBOSE_CHECK(VerifyDigCaptureSzZero(hwc, true));
    VERBOSE_CHECK(VerifyUtpAveragesDefault(hwc, true));
    VERBOSE_CHECK(VerifyLoopCountDefault(hwc, true));
    VERBOSE_CHECK(VerifyAdcInvertDefault(hwc, true));

    incorrectClockHwStates.clear();
    VERBOSE(WDSPSupport::reference().GetIncorrectInitialHwRegStates(hwc, incorrectClockHwStates));
    VERBOSE_CHECK(incorrectClockHwStates.empty());

    // print h/w registers that are not intialized
    if (!incorrectClockHwStates.empty()) {
      for(auto failReg : incorrectClockHwStates) {
        std::cout << std::setw(4)  << std::setfill(' ') << std::get<0>(failReg) << ": Slot:"
                  << std::setw(2)  << std::setfill(' ') << std::get<1>(failReg) << " RegBus:"
                  << std::setw(10) << std::setfill(' ') << std::get<2>(failReg) << " Addr:0x"
                  << std::setw(4)  << std::setfill('0') << std::hex  << std::get<3>(failReg) << " Act:0x"
                  << std::setw(4)  << std::setfill('0') << std::hex  << std::get<4>(failReg) << " Exp:0x"
                  << std::setw(4)  << std::setfill('0') << std::hex  << std::get<5>(failReg) << std::dec << std::endl;
      }
    }
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// The Licensing test needs to come before ReadRaw is used.
// This test will test the WDSPFAST license.
//------------------------------------------------------------------------------
TEST(Licensing)
{
  PrintTestName();

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());

  // test licensing
  unsigned DfaHBSpeedVal(0x1F0);
  unsigned DfaHighSpeedVal(0x0);

  bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  // Define Waveform
  StringS waveNameS("Licensing");
  unsigned captureSize(1024);
  double converterRate(1.9e9);
  unsigned decimationRatio(1);
  unsigned utpAverages(1);
  unsigned loopCount(1);
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, decimationRatio, utpAverages, loopCount, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

  // Prepare just once for all subtests.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  {
    subTestHeader("WDSPFAST license unavailable");

    LicenseRestriction licenseRestriction(0); // license unavailable

    // ReadRaw is what causes the WDSPFAST license to be obtained.
    // If the license is not obtained then the DFA_CSR is set to slow down the transfer rate.
    unsigned loadedSize(captureSize);
    unsigned offset(0);
    UnsignedM offsetM(offset);
    int pin_index(0);  // only need to read 1 pin
    FloatM2D dataM2DAct(numPins, loadedSize, -999.0);
    VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, loadedSize, dataM2DAct, pin_index));

    // Verify DFA REX value is set for HB Speed
    for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
      reg.setResource(*i_seg);
      unsigned expDfaVal(DfaHBSpeedVal);
      unsigned actDfaVal(reg.read(DFA_CSR) & DFA_CSR_REX);
      VERBOSE_CHECK(expDfaVal == actDfaVal);
      if (expDfaVal != actDfaVal) {
        std::cout << (*i_seg) << std::hex << " actDfaVal:0x" << actDfaVal
                  << " expDfaVal:0x" << expDfaVal << std::dec << std::endl;
      }
    }
  }

  {
    subTestHeader("WDSPFAST license available");

    LicenseRestriction licenseRestriction(1); // license available

    // ReadRaw is what causes the WDSPFAST license to be obtained.
    // If the license is not obtained then the DFA_CSR is set to slow down the transfer rate.
    unsigned loadedSize(captureSize);
    unsigned offset(0);
    UnsignedM offsetM(offset);
    int pin_index(0);  // only need to read 1 pin
    FloatM2D dataM2DAct(numPins, loadedSize, -999.0);
    VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, loadedSize, dataM2DAct, pin_index));

    // Verify DFA REX value is correct
    for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
      reg.setResource(*i_seg);
      unsigned expDfaVal(DfaHighSpeedVal);
      unsigned actDfaVal(reg.read(DFA_CSR) & DFA_CSR_REX);
      VERBOSE_CHECK(expDfaVal == actDfaVal);
      if (expDfaVal != actDfaVal) {
        std::cout << (*i_seg) << std::hex << " actDfaVal:0x" << actDfaVal
                  << " expDfaVal:0x" << expDfaVal << std::dec << std::endl;
      }
    }
  }

  // cleanup at end of test.  Need INITIALIZE again for DownConversion.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Simulated OverRange flag
//------------------------------------------------------------------------------
TEST(SimOverRange)
{
  PrintTestName();

  const double validMin((short)0x8000*SEG1::SAIL::DIG_MEMDAT_VAL_LSB); // -1.0190848
  const double validMax((short)0x7FFF*SEG1::SAIL::DIG_MEMDAT_VAL_LSB); //  1.0190537

  StringS waveNameS("SimOverRange");
  PinML pinML(Dig_EvenB + Dig_OddB);
  int numPins(pinML.GetNumPins());
  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
  UnsignedM decimationRatioM(1);
  UnsignedM utpAveragesM(1);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

  unsigned offset(0);
  unsigned size(16);
  UnsignedM offsetM(offset);

  //------------------------------------------------------------------------------
  {
    subTestHeader("Start clears per site per pin");

    // Create sim data for a single pin
    FloatM2D dataM2DSim(1, size, 0.0);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for(int dataIdx(0); dataIdx < size; ++dataIdx) {
        dataM2DSim[site][0][dataIdx] = ((dataIdx % 2) ? validMin-1e-12 : validMax+1e-12); // toggle between invalid min and invalid max
      }
    }

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, size, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Do not call Start

    // ReadRaw all pins with the sim data
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
      // use -1 as the pin index so that dataM2DSim reaches the driver
      VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, size, dataM2DSim, -1));
    }

    // Get the Overrange for all pins
    BoolM1D overrangeData;
    overrangeData.Resize(numPins);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = true for all pins
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        CHECK_EQUAL(true, isOverrange);
      }
    }

    // Start one pin to clear OverRange flags for that pin
    dspPM->WriteProperty(UTL_DSP_PR_START, pinML[1], 1); // Will clear Dig_OddB

    // Get the Overrange for all pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = false for Dig_EvenA and Dig_EvenB but true for all others
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        if(idx == 1)
          CHECK_EQUAL(false, isOverrange);
        else
          CHECK_EQUAL(true, isOverrange);
      }
    }

    // Start all pins to clear OverRange flags for all pins
    dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1);

    // Get the Overrange for all pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = false for Dig_EvenA but true for all others
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        CHECK_EQUAL(false, isOverrange);
      }
    }
  }

  //------------------------------------------------------------------------------
  {
    subTestHeader("Initialize clears all segments for the given pin(s)");

    // Create sim data for a single pin
    FloatM2D dataM2DSim(1, size, 0.0);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for(int dataIdx(0); dataIdx < size; ++dataIdx) {
        dataM2DSim[site][0][dataIdx] = ((dataIdx % 2) ? validMin-1e-12 : validMax+1e-12); // toggle between invalid min and invalid max
      }
    }

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, size, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture
    BoolM1D actWaitValM1D(numPins);
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1)); // Will initialize SimOverRange for these pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));

    // ReadRaw all pins with the sim data
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
      // use -1 as the pin index so that dataM2DSim reaches the driver
      VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, size, dataM2DSim, -1));
    }

    // Get the Overrange for all pins
    BoolM1D overrangeData;
    overrangeData.Resize(numPins);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = true for all pins
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        CHECK_EQUAL(true, isOverrange);
      }
    }

    // Clear OverRange for one pin for the first slot only
    {
      SiteSetRestore siteSetRestore(SITE_1); // Will clear Slot13 SITE_1 and SITE_2 but not Slot14 SITE_3 and SITE_4
      dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, Dig_EvenB, 1);
    }

    // Get the Overrange for all pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = false for Slot13 pins but true for Slot14 pins
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        if((site == SITE_1) || (site == SITE_2))
          CHECK_EQUAL(false, isOverrange);
        else
          CHECK_EQUAL(true, isOverrange);
      }
    }

    // Clear OverRange for one pin for all slots
    dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, Dig_EvenB, 1);

    // Get the Overrange for all pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = false for all pins
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        CHECK_EQUAL(false, isOverrange);
      }
    }
  }

  //------------------------------------------------------------------------------
  {
    subTestHeader("No values out of range");

    // Create sim data for a single pin
    FloatM2D dataM2DSim(1, size, 0.0);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for(int dataIdx(0); dataIdx < size; ++dataIdx) {
        dataM2DSim[site][0][dataIdx] = ((dataIdx % 2) ? validMin : validMax); // toggle between valid min and valid max
      }
    }

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, size, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture
    BoolM1D actWaitValM1D(numPins);
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1)); // Will initialize SimOverRange for these pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));

    // ReadRaw all pins with the sim data
    for (int pin_index(0); pin_index < numPins; ++pin_index) {
      // use -1 as the pin index so that dataM2DSim reaches the driver
      VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, size, dataM2DSim, -1));
    }

    // Get the Overrange for all pins
    BoolM1D overrangeData;
    overrangeData.Resize(numPins);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = false for all pins
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        CHECK_EQUAL(false, isOverrange);
      }
    }
  }

  //------------------------------------------------------------------------------
  {
    subTestHeader("One site One pin One value is low");

    // Create sim data for a single pin
    FloatM2D dataM2DSim(1, size, 0.0);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for(int dataIdx(0); dataIdx < size; ++dataIdx) {
        dataM2DSim[site][0][dataIdx] = ((dataIdx % 2) ? validMin : validMax); // toggle between valid min and valid max
      }
    }
    dataM2DSim[SITE_3][0][13] = validMin-1e-12; // One site One pin One value is low

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, size, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture
    BoolM1D actWaitValM1D(numPins);
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1)); // Will initialize SimOverRange for these pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));

    // ReadRaw just pinML[0] (Dig_OddA) with the sim overrange value
    // Use -1 as the pin index so that dataM2DSim reaches the driver
    VERBOSE(ReadRaw(pinML[0], waveform, offsetM, size, dataM2DSim, -1));

    // Get the Overrange for all pins
    BoolM1D overrangeData;
    overrangeData.Resize(numPins);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = true only for SITE_3 pin index 0 (Dig_EvenB share the same channel)
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        if((site == SITE_3) && (idx == 0))
          CHECK_EQUAL(true, isOverrange);
        else
          CHECK_EQUAL(false, isOverrange);
      }
    }

    // Clear OverRange for all pins for this subtest
    dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1);
  }

  //------------------------------------------------------------------------------
  {
    subTestHeader("One site One pin One value is high");

    // Create sim data for a single pin
    FloatM2D dataM2DSim(1, size, 0.0);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for(int dataIdx(0); dataIdx < size; ++dataIdx) {
        dataM2DSim[site][0][dataIdx] = ((dataIdx % 2) ? validMin : validMax); // toggle between valid min and valid max
      }
    }
    dataM2DSim[SITE_2][0][9] = validMax+1e-12; // One site One pin One value is high

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, size, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture
    BoolM1D actWaitValM1D(numPins);
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1)); // Will initialize SimOverRange for these pins
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));

    // ReadRaw just pinML[1] (Dig_OddB) with the sim overrange value
    // Use -1 as the pin index so that dataM2DSim reaches the driver
    VERBOSE(ReadRaw(pinML[1], waveform, offsetM, size, dataM2DSim, -1));

    // Get the Overrange for all pins
    BoolM1D overrangeData;
    overrangeData.Resize(numPins);
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_OVERRANGE_FLAG, pinML, overrangeData));

    // Check OverRange = true only for SITE_2 pin index 1 (Dig_OddB)
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      for (int idx(0); idx < numPins; ++idx) {
        bool isOverrange(overrangeData[site][idx]);
        if((site == SITE_2) && (idx == 1))
          CHECK_EQUAL(true, isOverrange);
        else
          CHECK_EQUAL(false, isOverrange);
      }
    }

    // Clear OverRange for all pins for this subtest
    dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1);
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// ReadRaw - Test UTL_DSP_PR_WAVEFORM_READ and UTL_DSP_PR_WAVEFORM_DATA
//------------------------------------------------------------------------------
TEST(ReadRawPos)
{
  PrintTestName();

  PinML pinML(allDigPins);
  int numPins(pinML.GetNumPins());

  // Need A pins only to eliminate ExtendedValidation errors.
  PinML digAPinsML(Dig_EvenA +Dig_OddA);
  int numDigAPins(digAPinsML.GetNumPins());

  LoadCaptureMemory loadCaptureMemory; // hardcoded to use allDigPins
  unsigned loadedSize    (loadCaptureMemory.loadedSize); // Just use default size
  FloatM2D dataM2DLoaded (loadCaptureMemory.dataM2DLoaded); // Loaded real float values

  // DefineWaveform just once for all sub tests
  StringS waveNameS("ReadRaw");
  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
  UnsignedM decimationRatioM(1);
  UnsignedM utpAveragesM(1);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

  DefineWaveform defineWaveform (waveNameS, pinML, loadedSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  VERBOSE_CHECK(waveform != NULL);

  // Prepare just once for all sub tests
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPinsML, StringM1D(numDigAPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPinsML, 2));

  //------------------------------------------------------------------------------
  {
    subTestHeader("ReadRaw Mod 16 offset (0) and count (64) for one pin");

    RestoreForceHwRead restoreForceHwRead;
    PinM pinM(pinML[0]);
    unsigned offset(0);
    unsigned size(64);
    UnsignedM offsetM(offset);
    FloatM1D dataM1DExp(dataM2DLoaded[0].Slice(offset, offset + size - 1));
    FloatM2D dataM2DExp(dataM1DExp);
    dataM2DExp.Resize(1, size);
    short pin_index(-1); // -1 means 1 pin

    for(int isForceHwRead(0); isForceHwRead <= 1; ++isForceHwRead) {
      WDSP_DIG::WDSPConfigSupport::IsForceHwRead = (bool)isForceHwRead;
      FloatM2D dataM2DAct(dataM2DExp); // Will be returned in sim. Will be over-written if IsForceHwRead
      VERBOSE(ReadRaw(pinM, waveform, offsetM, size, dataM2DAct, pin_index));
      VERBOSE_CHECK(checkClose(pinM, dataM2DExp, dataM2DAct, 1e-9));

      #ifdef DEBUG_READ_RAW_POS
      dataM2DExp.SetPrecision(10);
      dataM2DAct.SetPrecision(10);
      std::ostringstream filename;
      filename << "/tmp/ReadRaw_offset_0_count_64_numpins_1.csv";
      DumpCapture(dataM2DAct, dataM2DExp, filename.str().c_str());
      #endif
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("ReadRaw non Mod 16 offset (13) and count (5) for one pin");

    RestoreForceHwRead restoreForceHwRead;

    PinM pinM(pinML[0]);
    unsigned offset(13);
    unsigned size(5);
    UnsignedM offsetM(offset);
    FloatM1D dataM1DExp(dataM2DLoaded[0].Slice(offset, offset + size - 1));
    FloatM2D dataM2DExp(dataM1DExp);
    dataM2DExp.Resize(1, size);
    short pin_index(-1); // -1 means 1 pin

    for(int isForceHwRead(0); isForceHwRead <= 1; ++isForceHwRead) {
      WDSP_DIG::WDSPConfigSupport::IsForceHwRead = (bool)isForceHwRead;
      FloatM2D dataM2DAct(dataM2DExp); // Will be returned in sim. Will be over-written if IsForceHwRead
      VERBOSE(ReadRaw(pinM, waveform, offsetM, size, dataM2DAct, pin_index));
      VERBOSE_CHECK(checkClose(pinM, dataM2DExp, dataM2DAct, 1e-9));

      #ifdef DEBUG_READ_RAW_POS
      dataM2DExp.SetPrecision(10);
      dataM2DAct.SetPrecision(10);
      std::ostringstream filename;
      filename << "/tmp/ReadRaw_isForceHwRead_" << isForceHwRead << "_offset_" << offset << "_count_" << size << "_numpins_1.csv";
      DumpCapture(dataM2DAct, dataM2DExp, filename.str().c_str());
      #endif
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("ReadRaw OffsetM not scalar");

    RestoreForceHwRead restoreForceHwRead;

    PinM pinM(pinML[0]);
    unsigned offset(13);
    unsigned size(5);
    UnsignedM offsetM(offset);
    offsetM[ActiveSites.Begin().GetValue()] = 7;
    FloatM1D dataM1DExp(dataM2DLoaded[0].Slice(offsetM, offsetM + size - 1));
    FloatM2D dataM2DExp(dataM1DExp);
    dataM2DExp.Resize(1, size);
    short pin_index(-1); // -1 means 1 pin

    for(int isForceHwRead(0); isForceHwRead <= 1; ++isForceHwRead) {
      WDSP_DIG::WDSPConfigSupport::IsForceHwRead = (bool)isForceHwRead;
      FloatM2D dataM2DAct(dataM2DExp); // Will be returned in sim. Will be over-written if IsForceHwRead
      VERBOSE(ReadRaw(pinM, waveform, offsetM, size, dataM2DAct, pin_index));
      VERBOSE_CHECK(checkClose(pinM, dataM2DExp, dataM2DAct, 1e-9));

      #ifdef DEBUG_READ_RAW_POS
      dataM2DExp.SetPrecision(10);
      dataM2DAct.SetPrecision(10);
      std::ostringstream filename;
      filename << "/tmp/ReadRaw_OffsetM_not_scalar.csv";
      DumpCapture(dataM2DAct, dataM2DExp, filename.str().c_str());
      #endif
    }
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("ReadRaw Invalid Measure Value");

    RestoreForceHwRead restoreForceHwRead;

    // Conduct test at least once with one site and one pin to reach serialPinLoopHwMode
    std::vector<Sites> sites  = { SITE_1, ActiveSites };
    std::vector<PinML> pinMLs = { Dig_OddA, pinML };

    for(auto site : sites) {
      SiteSetRestore siteSetRestore(site);

      for(auto testPinML : pinMLs) {

        PinM pinM(testPinML[0]);
        unsigned offset(0);
        unsigned size(12);
        UnsignedM offsetM(offset);
        FloatM1D dataM1DExp(dataM2DLoaded[0].Slice(offsetM, offsetM + size - 1));
        FloatM2D dataM2DExp(dataM1DExp);
        dataM2DExp.Resize(1, size+3);

        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          for(int idx(size); idx < size+3; ++idx) {
            dataM2DExp[site][0][idx] = UTL_FAIL_VALUE;
          }
        }

        short pin_index(-1); // -1 means 1 pin

        for(int isForceHwRead(0); isForceHwRead <= 1; ++isForceHwRead) {
          WDSP_DIG::WDSPConfigSupport::IsForceHwRead = (bool)isForceHwRead;
          FloatM2D dataM2DAct(dataM2DExp); // Will be returned in sim. Will be over-written if IsForceHwRead
          VERBOSE(ReadRaw(pinM, waveform, offsetM, size, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClose(pinM, dataM2DExp, dataM2DAct, 1e-9));

          #ifdef DEBUG_READ_RAW_POS
          dataM2DExp.SetPrecision(10);
          dataM2DAct.SetPrecision(10);
          std::ostringstream filename;
          filename << "/tmp/ReadRaw_Invalid_Measure_Value.csv";
          DumpCapture(dataM2DAct, dataM2DExp, filename.str().c_str());
          #endif
        }
      }
    }
  }

  //------------------------------------------------------------------------------
  {
    subTestHeader("ReadRaw for 4 pins");

    RestoreForceHwRead restoreForceHwRead;
    WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

    // pin               SITE_1          SITE_2          SITE_3          SITE_4
    // ---------- --------------  --------------  --------------  --------------
    // Dig_OddA;  Slot13.DIG_1_A; Slot13.DIG_3_A; Slot14.DIG_1_A; Slot14.DIG_3_A;
    // Dig_OddB;  Slot13.DIG_1_B; Slot13.DIG_3_B; Slot14.DIG_1_B; Slot14.DIG_3_B;
    // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;
    // Dig_EvenB; Slot13.DIG_2_B; Slot13.DIG_4_B; Slot14.DIG_2_B; Slot14.DIG_4_B;

    unsigned offset(0);
    unsigned size(loadCaptureMemory.loadedSize);
    UnsignedM offsetM(offset);

    for (int pin_index(0); pin_index < numPins; ++pin_index) {

      FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, offset+size - 1));
      FloatM2D dataM2DAct(numPins, size, -999.0);
      VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, size, dataM2DAct, pin_index));
      VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], 1e-9));

      #ifdef DEBUG_READ_RAW_POS
      dataM2DAct.SetPrecision(10);
      dataM1DExp.SetPrecision(10);
      std::ostringstream filename;
      filename << "/tmp/ReadRaw_4_pins_idx_" << pin_index << ".csv";
      DumpCapture(dataM2DAct[pin_index], dataM1DExp, filename.str().c_str());
      #endif
    }
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test ReadRaw Execution TIme
//------------------------------------------------------------------------------
TEST(ReadRawExecutionTime)
{
  PrintTestName();

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  int captureSize(MEMDAT_DEPTH_SIM); // 65536 mem locations (max for simulation).
  LoadCaptureMemory loadCaptureMemory(captureSize);
  FloatM2D dataM2DLoaded (loadCaptureMemory.dataM2DLoaded);
  unsigned offset(0);
  UnsignedM offsetM(offset);

  int numSubTestCaptures(20);

  std::vector<Sites> sites  = { SITE_1, (SITE_1 + SITE_3), (SITE_1 + SITE_2 + SITE_3 + SITE_4) };
  std::vector<PinML> pinMLs = { Dig_OddA, Dig_A };

  for(auto site : sites) {
    SiteSetRestore siteSetRestore(site);

    for(auto pinML : pinMLs) {

      std::stringstream ss;
      ss << "ReadRaw captureSize " << captureSize << " site(s) " << site << " pin(s) " << pinML;
      subTestHeader(ss.str());

      // DefineWaveform
      StringS waveNameS("ReadRawExecutionTime");
      FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
      UnsignedM decimationRatioM(1);
      UnsignedM utpAveragesM(1);
      UnsignedM loopCountM(1);
      UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

      DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
      VERBOSE_CHECK(waveform != NULL);

      // Prepare
      int numPins(pinML.GetNumPins());
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      FloatM2D dataM2DAct(numPins, captureSize, -999.0);

      TestTimeHelper testTimeHelper(ss.str());

      for(int i(0); i < numSubTestCaptures; ++i) {
        testTimeHelper.StartTimer();
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          ReadRaw(pinML[pin_index], waveform, offsetM, captureSize, dataM2DAct, pin_index);
        }
        testTimeHelper.StopTimer();
      }

      testTimeHelper.Display();
    }
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test ReadRaw At End Of Capture Memory
//------------------------------------------------------------------------------
TEST(ReadRawAtEndOfCaptureMemory)
{
  PrintTestName();

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  PinML pinML(allDigPins);
  int numPins(pinML.GetNumPins());

  // Need A pins only to eliminate ExtendedValidation errors.
  PinML digAPinsML(Dig_A);
  int numDigAPins(digAPinsML.GetNumPins());

  int captureSize(32);
  unsigned memorySize(0x10000);
  unsigned offset(memorySize-captureSize); // offset/2 must be mod 16
  LoadCaptureMemory loadCaptureMemory(captureSize, offset); // Just load a section of memory for performance reasons
  FloatM2D dataM2DLoaded (loadCaptureMemory.dataM2DLoaded);
  UnsignedM offsetM(offset);

  // DefineWaveform just once
  StringS waveNameS("ReadRawAtEndOfCaptureMemory");
  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
  UnsignedM decimationRatioM(1);
  UnsignedM utpAveragesM(1);
  UnsignedM loopCountM(1);
  UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
  DefineWaveform defineWaveform (waveNameS, pinML, memorySize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
  VERBOSE_CHECK(waveform != NULL);

  // Prepare just once
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPinsML, StringM1D(numDigAPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPinsML, 2));

  FloatM2D dataM2DAct(numPins, captureSize, -999.0);

  for (int pin_index(0); pin_index < numPins; ++pin_index) {
    FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(0, captureSize - 1));
    FloatM2D dataM2DAct(numPins, captureSize, -999.0);
    VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, captureSize, dataM2DAct, pin_index));
    VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], 1e-9));
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// ReadRaw Square Wave - Load and read real square wave data
//------------------------------------------------------------------------------
TEST(ReadRawSquareWave)
{
  PrintTestName();

  std::vector<unsigned> decimations = {1,2,3,4,6,8,16};
  for(auto decimation : decimations) {

    UnsignedM decimationM(decimation);

    // Load Capture Memory with complex values
    unsigned numPins(4); // LoadCaptureMemorySquare is hardcoded to use allDigPins 4 pins
    unsigned loadedSize(3000);
    double converterRate(1/500.25e-12); // 1,999,000,499.750124938 Hz
    FloatM converterRateM(converterRate);

    FloatM1D freqM1D (numPins, 100e6);
    FloatM1D scaleM1D(numPins, 1);

    LoadCaptureMemorySquare loadCaptureMemorySquare(loadedSize, decimation, converterRate, freqM1D, scaleM1D);
    FloatM2D dataM2DLoaded (loadCaptureMemorySquare.dataM2DLoaded);
    PinML pinML            (loadCaptureMemorySquare.loadedPinML);

    // Need A pins only to eliminate ExtendedValidation errors.
    PinML digAPinsML(Dig_A);
    int numDigAPins(digAPinsML.GetNumPins());

    // DefineWaveform
    StringS waveNameS("ReadRawSquare");
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
    DefineWaveform defineWaveform (waveNameS, pinML, loadedSize, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPinsML, StringM1D(numDigAPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPinsML, 2));

    //------------------------------------------------------------------------------
    {
      std::stringstream ss;
      ss << "ReadRaw Square Wave for 4 pins decimation " << decimation;
      subTestHeader(ss.str());

      RestoreForceHwRead restoreForceHwRead;
      WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

      // pin               SITE_1          SITE_2          SITE_3          SITE_4
      // ---------- --------------  --------------  --------------  --------------
      // Dig_OddA;  Slot13.DIG_1_A; Slot13.DIG_3_A; Slot14.DIG_1_A; Slot14.DIG_3_A;
      // Dig_OddB;  Slot13.DIG_1_B; Slot13.DIG_3_B; Slot14.DIG_1_B; Slot14.DIG_3_B;
      // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;
      // Dig_EvenB; Slot13.DIG_2_B; Slot13.DIG_4_B; Slot14.DIG_2_B; Slot14.DIG_4_B;

      unsigned offset(0);
      UnsignedM offsetM(offset);

      for (int pin_index(0); pin_index < numPins; ++pin_index) {

        FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, offset+loadedSize - 1));
        FloatM2D dataM2DAct(numPins, loadedSize, -999.0);
        VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, loadedSize, dataM2DAct, pin_index));
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], 1e-9));

        #ifdef DEBUG_READ_RAW_POS
        dataM2DAct.SetPrecision(10);
        dataM1DExp.SetPrecision(10);
        std::ostringstream filename;
        filename << "/tmp/ReadRawSquare_4_pins_idx_" << pin_index << "_decimation_" << decimation << ".csv";
        DumpCapture(dataM2DAct[pin_index], dataM1DExp, filename.str().c_str());
        #endif
      }
    }
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// ReadRaw Complex - Load and read complex data
//------------------------------------------------------------------------------
TEST(ReadRawComplex)
{
  PrintTestName();

  {
    std::vector<unsigned> decimations = {2,3,4,6,8,10,12,16};
    for(auto decimation : decimations) {

      UnsignedM decimationM(decimation);

      // Load Capture Memory with complex values
      unsigned numPins(4); // LoadCaptureMemoryComplex is hardcoded to use allDigPins 4 pins
      unsigned loadedSize(3000); // number of "points" from user's point of view
      double converterRate(1/500.25e-12); // 1,999,000,499.750124938 Hz
      FloatM converterRateM(converterRate);

      FloatM1D freqM1D (numPins, 10e3);
      FloatM1D scaleM1D(numPins, 1);

      LoadCaptureMemoryComplex loadCaptureMemoryComplex(loadedSize, decimation, converterRate, freqM1D, scaleM1D);
      FloatM2D dataM2DLoaded (loadCaptureMemoryComplex.dataM2DLoaded); // Loaded complex float values
      PinML pinML            (loadCaptureMemoryComplex.loadedPinML);

      // Need A pins only to eliminate ExtendedValidation errors.
      PinML digAPinsML(Dig_A);
      int numDigAPins(digAPinsML.GetNumPins());

      // DefineWaveform
      StringS waveNameS("ReadRawComplex");
      UnsignedM utpAveragesM(1);
      UnsignedM loopCountM(1);
      UTL_COMPLEX_OR_REAL complexOrReal(UTL_COMPLEX);
      DefineWaveform defineWaveform (waveNameS, pinML, loadedSize, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

      // Setup down conversion
      FloatM1D CarrierM1D      (numPins, 654.321);
      FloatM1D IFM1D           (numPins, 123.456);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, CarrierM1D, IFM1D)));

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPinsML, StringM1D(numDigAPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPinsML, 2));

      //------------------------------------------------------------------------------
      {
        std::stringstream ss;
        ss << "ReadRaw Complex for 4 pins decimation " << decimation;
        subTestHeader(ss.str());

        RestoreForceHwRead restoreForceHwRead;
        WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

        // pin               SITE_1          SITE_2          SITE_3          SITE_4
        // ---------- --------------  --------------  --------------  --------------
        // Dig_OddA;  Slot13.DIG_1_A; Slot13.DIG_3_A; Slot14.DIG_1_A; Slot14.DIG_3_A;
        // Dig_OddB;  Slot13.DIG_1_B; Slot13.DIG_3_B; Slot14.DIG_1_B; Slot14.DIG_3_B;
        // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;
        // Dig_EvenB; Slot13.DIG_2_B; Slot13.DIG_4_B; Slot14.DIG_2_B; Slot14.DIG_4_B;

        unsigned offset(0);
        unsigned readSize = loadedSize; // real all of the loaded samples

        for (int pin_index(0); pin_index < numPins; ++pin_index) {

          FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice((offset*2), ((offset + readSize)*2 - 1))); // Slice for complex is by 2
          FloatM2D dataM2DAct(numPins, (readSize*2), -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, (offset*2), (readSize*2), dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], 1e-9));

          #ifdef DEBUG_READ_RAW_POS
          dataM2DAct.SetPrecision(10);
          dataM1DExp.SetPrecision(10);
          std::ostringstream filename;
          filename << "/tmp/ReadRawComplex_4_pins_idx_" << pin_index << "_decimation_" << decimation << ".csv";
          DumpCapture(dataM2DAct[pin_index], dataM1DExp, filename.str().c_str());
          #endif
        }
      }
    }
    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("ReadRaw Complex non Mod 16 offset (7) and count (5) for one pin");

    RestoreForceHwRead restoreForceHwRead;

    unsigned  decimation(16);
    UnsignedM decimationM(decimation); // just test one decimation value

    // Load Capture Memory with complex values
    unsigned numPins(4); // LoadCaptureMemoryComplex is hardcoded to use allDigPins 4 pins
    unsigned loadedSize(32);
    double converterRate(1/500.25e-12); // 1,999,000,499.750124938 Hz
    FloatM converterRateM(converterRate);

    FloatM1D freqM1D (numPins, 10e3);
    FloatM1D scaleM1D(numPins, 1);

    LoadCaptureMemoryComplex loadCaptureMemoryComplex(loadedSize, decimation, converterRate, freqM1D, scaleM1D);
    FloatM2D dataM2DLoaded (loadCaptureMemoryComplex.dataM2DLoaded);
    PinML pinML            (loadCaptureMemoryComplex.loadedPinML);

    // Need A pins only to eliminate ExtendedValidation errors.
    PinML digAPinsML(Dig_A);
    int numDigAPins(digAPinsML.GetNumPins());

    // DefineWaveform
    StringS waveNameS("ReadRawComplexWithOffset");
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_COMPLEX);
    DefineWaveform defineWaveform (waveNameS, pinML, loadedSize, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Setup down conversion
    FloatM1D CarrierM1D (numPins, 654.321);
    FloatM1D IFM1D      (numPins, 123.456);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, CarrierM1D, IFM1D)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, digAPinsML, StringM1D(numDigAPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, digAPinsML, 2));

    PinM pinM(pinML[0]);
    unsigned offset(7);   // read with non-zero offset
    unsigned readSize(5); // read a subset of the loaded samples

    FloatM1D dataM1DExp(dataM2DLoaded[0].Slice((offset*2), ((offset + readSize)*2 - 1)));

    FloatM2D dataM2DExp(dataM1DExp);
    dataM2DExp.Resize(1, (readSize*2));
    short pin_index(-1); // -1 means 1 pin

    for(int isForceHwRead(0); isForceHwRead <= 1; ++isForceHwRead) {
      WDSP_DIG::WDSPConfigSupport::IsForceHwRead = (bool)isForceHwRead;
      FloatM2D dataM2DAct(dataM2DExp); // Will be returned in sim. Will be over-written if IsForceHwRead
      VERBOSE(ReadRaw(pinM, waveform, (offset*2), (readSize*2), dataM2DAct, pin_index));
      VERBOSE_CHECK(checkClose(pinM, dataM2DExp, dataM2DAct, 1e-9));

      #ifdef DEBUG_READ_RAW_POS
      dataM2DExp.SetPrecision(10);
      dataM2DAct.SetPrecision(10);
      std::ostringstream filename;
      filename << "/tmp/ReadRawComplex_isForceHwRead_" << isForceHwRead << "_offset_" << offset << "_count_" << readSize << "_numpins_1.csv";
      DumpCapture(dataM2DAct, dataM2DExp, filename.str().c_str());
      #endif
    }

    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// ReadRaw Negative tests
//------------------------------------------------------------------------------
TEST(ReadRawNeg)
{
  PrintTestName();

  //----------------------------------------------------------------------------
  {
    subTestHeader("array_size < read_size");

    // DefineWaveform
    StringS waveNameS("ReadRawNeg");
    PinML pinML(Dig_A);
    UnsignedM pointsM(16);
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
    UnsignedM decimationRatioM(1);
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

    DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    VERBOSE_CHECK(waveform != NULL);

    // Prepare
    int numPins(pinML.GetNumPins());
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // ReadRaw
    PinM pinM(pinML[0]);
    UnsignedM offsetM(0);
    unsigned size(16);
    short pin_index(-1); // -1 means 1 pin
    FloatM2D dataM2D;
    dataM2D.Resize(1, 15); // array_size < read_size

    RestoreForceHwRead restoreForceHwRead;
    WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

    VERBOSE(ReadRaw(pinM, waveform, offsetM, size, dataM2D, pin_index));

    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Test Capture User Continuous Test Pattern
//------------------------------------------------------------------------------
TEST(CaptureUserContinuousTestPattern)
{
  PrintTestName();

  // Test constants
  const UnsignedM captureSize(DIG_CAP_DATA_MEMORY_DEPTH); // 1024
  StringS waveNameS("CaptureUserContinuousTestPattern");
  UnsignedM utpAveragesM(1);
  UnsignedM loopCountM(1);

  std::vector<Sites> sites  = { SITE_1, (SITE_1 + SITE_3), (SITE_1 + SITE_2 + SITE_3 + SITE_4) };

  std::vector<PinML> pinMLs = { Dig_OddA, Dig_A };

  std::vector<ClockParams> clockParams = {

    // real   dec       rate
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_MIN          },
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_2500M - 1e6  },
    {  true, UTL_VOID, 2345234523.45                        },
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_MIN + 1e6    },
    {  true, UTL_VOID, WDSP_DIG_CONVERTER_RATE_2500M        },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_MIN          },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_2500M - 1e6  },
    {  true,        1, 2345234523.45                        },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_MIN + 1e6    },
    {  true,        1, WDSP_DIG_CONVERTER_RATE_2500M        } // rates intentionally not in order
  };

  // Test variables
  bool linkStatus(false);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Test one time initialization
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(1e-6));

  // Init Clock Subsystem
  dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1);

  // Test execution
  for(auto site : sites) {
    SiteSetRestore siteSetRestore(site);
    int numActiveSites;
    UTL_SiteInfo::GetActiveSites(numActiveSites);

    for(auto pinML : pinMLs) {
      int numPins(pinML.GetNumPins());
      const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
      Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());

      for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
        Core::HWContext::ResourcePusher push(hwc, *i_seg);
        Core::Resource segRsrc(*i_seg);
        reg.setResource(segRsrc);
        unsigned segUid(segRsrc.getRegisterBus().getUid());

        for(auto clockParam : clockParams) {

          bool real                (clockParam.real);
          UnsignedM userDecimationM(clockParam.dec);
          FloatM    userRateM      (clockParam.rate);

          // Verify clock parameters
          bool isSampleRate(userDecimationM == UTL_VOID);
          VERBOSE_CHECK(VerifyRateAndDecimation(real, clockParam.dec, clockParam.rate) == true);

          // Init Clock Subsystem
          dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1);

          linkStatus = GetFpgaJesdLinkStatus(hwc);
          VERBOSE_CHECK(linkStatus != false);
          if(linkStatus == false)
            continue;

          // DefineWaveform
          UTL_COMPLEX_OR_REAL complexOrReal(real ? UTL_REAL : UTL_COMPLEX);
          DefineWaveform defineWaveform (waveNameS, pinML, captureSize, userRateM, userDecimationM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
          CHECK(waveform != NULL);

          dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));

          {
            std::ostringstream ss;
            ss << "CaptureUserContinuousTestPattern"
               << "_NumActiveSites_" << numActiveSites
               << "_NumPins_" << numPins
               << "_SegUid_" << segUid
               << "_IsSampleRate_" << isSampleRate
               << "_Real_" << real
               << "_FwDec_" << clockParam.dec
               << "_fwRate_" << clockParam.rate;

            // Prepare
            ExecutionTime executionTime(ss.str());
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));
          }

          linkStatus = GetFpgaJesdLinkStatus(hwc);
          VERBOSE_CHECK(linkStatus != false);

          if(linkStatus == true) {
            // If link state is good, Run/Capture User Continuous Test Pattern
            // Check Captured Pattern matches expected
            CaptureUserContinuousTestPattern(hwc, pinML);
          }
        }
      }
    }
  }

  // Init Clock Subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test that a capture:
// - Starts with unique number of points per channel (UTL_DSP_PR_START)
// - Does not time out because EUT runs in sim mode (UTL_DSP_PR_WAIT)
// - Stops if still running (UTL_DSP_PR_STOP)
//------------------------------------------------------------------------------
TEST(CaptureStartWaitStop)
{
  PrintTestName();

  // Test constants
  PinML oddPinML  (Dig_OddA); // no need to test B pins
  PinML evenPinML (Dig_EvenA);
  PinML pinML(oddPinML + evenPinML);
  int numPins(pinML.GetNumPins()); // 2 pins

  StringS oddPinWaveNameS ("CaptureStartWaitStopOddPin");
  StringS evenPinWaveNameS("CaptureStartWaitStopEvenPin");

  FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_MIN);

  std::vector<WaitParams> waitParams = {
    // OddPinPoints, EvenPinPoints, OddPinWaitVal, EvenPinWaitVal
    {             1,             2,         false,          false }, // No pins should timeout in sim mode
    {      10000003,      10000004,         false,          false }, // No pins should timeout in sim mode
    {             5,      10000006,         false,          false }  // No pins should timeout in sim mode
  };

  // Test execution
  dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(500e-6)); // 10M at 1.8Gsps ~ 5.5ms, greater than 500us

  for (auto waitParam : waitParams) {

    // DefineWaveform
    UnsignedM oddPinPointsM (waitParam.OddPinPoints);
    UnsignedM evenPinPointsM(waitParam.EvenPinPoints);

    DefineWaveform oddPinWaveform  (oddPinWaveNameS,  oddPinML,  oddPinPointsM,  sampleRateM);
    DefineWaveform evenPinWaveform (evenPinWaveNameS, evenPinML, evenPinPointsM, sampleRateM);

    StringM1D waveNameM1D(numPins);
    BoolM1D expWaitValM1D(numPins);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      waveNameM1D[site][0] = oddPinWaveNameS;
      waveNameM1D[site][1] = evenPinWaveNameS;
      expWaitValM1D[site][0] = waitParam.OddPinWaitVal;
      expWaitValM1D[site][1] = waitParam.EvenPinWaitVal;
    }

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, waveNameM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture
    BoolM1D actWaitValM1D(numPins);
    delayMgr->WaitForSystem();

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));
  }

  // Init Clock Subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test DIG_CAPTURE_SZ must be mod 32(real) or mod 16 (complex) with a minimum of 128
//------------------------------------------------------------------------------
TEST(CaptureSize)
{
  PrintTestName();

  // Test constants
  StringS waveNameS("CaptureSize");
  PinML pinML(Dig_OddB + Dig_EvenB); // no need to test A pins
  int numPins(pinML.GetNumPins());

  FloatM sampleRateM(WDSP_DIG_CONVERTER_RATE_MIN);
  UnsignedM decimationRatio(2);
  UnsignedM utpAverages(1);
  UnsignedM loopCount(1);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Test real and complex values
  std::vector<UTL_COMPLEX_OR_REAL> vectorComplexOrReal = { UTL_REAL, UTL_COMPLEX };

  for(auto complexOrReal : vectorComplexOrReal) {

    std::stringstream title;
    title << "Testing ";
    if (complexOrReal == UTL_REAL)
      title <<  "UTL_REAL";
    else
      title << "UTL_COMPLEX";
    subTestHeader(title.str().c_str());

    const unsigned modVal(complexOrReal == UTL_REAL ? 32 : 16);
    const unsigned maxSamples(complexOrReal == UTL_REAL ? MAX_CAPT_SAMPLES_REAL_HW : MAX_CAPT_SAMPLES_COMPLEX_HW);

    // Test mod 32 boundary conditions
    std::vector<unsigned> vectorOfPoints = {
      1,  // verify min is 128
      127,                        128,                129,
      (100*modVal)-1,             (100*modVal),       (100*modVal)+1,
      (10000*modVal)-1,           (10000*modVal),     (10000*modVal)+1,
      (10000000*modVal)-1,        (10000000*modVal),  (10000000*modVal)+1,
      maxSamples-((2*modVal)+1),  maxSamples-modVal,  maxSamples-(modVal-1),
      maxSamples-(modVal+1),      maxSamples-1,       maxSamples
    };

    for(auto points : vectorOfPoints) {

    std::stringstream title2;
    title2 << "Testing " << points;
    subTestHeader(title2.str().c_str());

      UnsignedM pointsM;
      pointsM[SITE_1] = points;
      pointsM[SITE_2] = points+1 <= maxSamples ? points+1 : 1; // avoid points = 0
      pointsM[SITE_3] = points+2 <= maxSamples ? points+2 : 2;
      pointsM[SITE_4] = points+3 <= maxSamples ? points+3 : 3;

      // DefineWaveform with different number of points per site
      DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatio, utpAverages, loopCount, complexOrReal);

      // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
      if (complexOrReal == UTL_COMPLEX) {
        FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
        dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D));
      }

      // Prepare allows different number of points per site and writes DIG_CAPTURE_SZ with an appropriate mod 16 or 32 value
      dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
      dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

      // Verify that DIG_CAPTURE_SZ register has the expected mod 16 or 32 value
      const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
      Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        SiteSetRestore siteSetRestore(site);
        unsigned exp_dig_capture_sz = ComputeCaptureSize(complexOrReal == UTL_COMPLEX, pointsM[site]); // computes the mod 16 or 32 value
        if ((site == SITE_1) && isDebug()) {
          std::cout << "expected capture size: " << exp_dig_capture_sz << std::endl;
        }
        for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
          Core::HWContext::ResourcePusher push(hwc, *i_seg);
          Core::Resource segRsrc(*i_seg);
          reg.setResource(segRsrc);
          unsigned act_dig_capture_sz = reg.read(DIG_CAPTURE_SZ);
          CHECK_EQUAL(exp_dig_capture_sz, act_dig_capture_sz);
        }
      }

      // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
      if (complexOrReal == UTL_COMPLEX) {
        FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
        dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, carrierM1D, iFreqM1D));
      }
    }
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test DIG_CAPTURE_SZ for Mod2 FW must be mod 2(real) or mod 1 (complex) with a minimum of 128
//------------------------------------------------------------------------------
TEST(CaptureSizeMod2)
{
  PrintTestName();

  if (false == isMod2) {
    std::cout << "Firmware is not mod 2. Skipping test." << std::endl;
    return;
  }

  // Test constants
  StringS waveNameS("CaptureSize");
  PinML pinML(Dig_OddB + Dig_EvenB); // no need to test A pins
  int numPins(pinML.GetNumPins());

  FloatM sampleRateM(WDSP_DIG_CONVERTER_RATE_MIN);
  UnsignedM decimationRatio(2);
  UnsignedM utpAverages(1);
  UnsignedM loopCount(1);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Test real and complex values
  std::vector<UTL_COMPLEX_OR_REAL> vectorComplexOrReal = { UTL_REAL, UTL_COMPLEX };

  for(auto complexOrReal : vectorComplexOrReal) {

    std::stringstream title;
    title << "Testing ";
    if (complexOrReal == UTL_REAL)
      title <<  "UTL_REAL";
    else
      title << "UTL_COMPLEX";
    subTestHeader(title.str().c_str());

    const unsigned modVal(complexOrReal == UTL_REAL ? 2 : 1);
    const unsigned maxSamples(complexOrReal == UTL_REAL ? MAX_CAPT_SAMPLES_REAL_HW : MAX_CAPT_SAMPLES_COMPLEX_HW);

    // Test mod 2 boundary conditions
    std::vector<unsigned> vectorOfPoints = {
      1,  // verify min is 128
      127,                        128,                129,
      (100*modVal)-1,             (100*modVal),       (100*modVal)+1,
      (10000*modVal)-1,           (10000*modVal),     (10000*modVal)+1,
      (10000000*modVal)-1,        (10000000*modVal),  (10000000*modVal)+1,
      maxSamples-((2*modVal)+1),  maxSamples-modVal,  maxSamples-(modVal-1),
      maxSamples-(modVal+1),      maxSamples-1,       maxSamples
    };

    for(auto points : vectorOfPoints) {

    std::stringstream title2;
    title2 << "Testing " << points;
    subTestHeader(title2.str().c_str());

      UnsignedM pointsM;
      pointsM[SITE_1] = points;
      pointsM[SITE_2] = points+1 <= maxSamples ? points+1 : 1; // avoid points = 0
      pointsM[SITE_3] = points+2 <= maxSamples ? points+2 : 2;
      pointsM[SITE_4] = points+3 <= maxSamples ? points+3 : 3;

      // DefineWaveform with different number of points per site
      DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatio, utpAverages, loopCount, complexOrReal);

      // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
      if (complexOrReal == UTL_COMPLEX) {
        FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
        dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D));
      }

      // Prepare allows different number of points per site and writes DIG_CAPTURE_SZ with an appropriate mod 1 or 2 value
      dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS));
      dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2);

      // Verify that DIG_CAPTURE_SZ register has the expected mod 1 or 2 value
      const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
      Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        SiteSetRestore siteSetRestore(site);
        unsigned exp_dig_capture_sz = ComputeCaptureSize(complexOrReal == UTL_COMPLEX, pointsM[site]); // computes the mod 1 or 2 value
        if ((site == SITE_1) && isDebug()) {
          std::cout << "expected capture size: " << exp_dig_capture_sz << std::endl;
        }
        for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
          Core::HWContext::ResourcePusher push(hwc, *i_seg);
          Core::Resource segRsrc(*i_seg);
          reg.setResource(segRsrc);
          unsigned act_dig_capture_sz = reg.read(DIG_CAPTURE_SZ);
          CHECK_EQUAL(exp_dig_capture_sz, act_dig_capture_sz);
        }
      }

      // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
      if (complexOrReal == UTL_COMPLEX) {
        FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
        dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, carrierM1D, iFreqM1D));
      }
    }
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// WDSP_DIG_PR_WAVEFORM_READ Negative tests
//------------------------------------------------------------------------------
TEST(WaveformReadNeg)
{
  PrintTestName();

  //----------------------------------------------------------------------------
  {
    subTestHeader("Invalid tasks");

    // DefineWaveform not called
    StringS waveNameS("WAVEFORM_READ_Neg");
    PinML pinML(allDigPins);
    UTL_DSP_WAVEFORM waveform(waveNameS, pinML, UTL_WAVEFORM_TYPE_ARBITRARY, VI_FORCE_V);

    // Write WAVEFORM_READ
    PinM pinM(pinML[0]);
    UnsignedM1D offsetM1D(1, 0);
    UnsignedM1D countM1D (1, 16);
    FloatM2D dataM2D;
    dataM2D.Resize(1, 16);

    std::vector<enum UTL_DSP_WAVEFORM_READ_TASK_ENUM> invalidTasks = {
      UTL_DSP_WAVEFORM_READ_HIGH_TASK,
      UTL_DSP_WAVEFORM_READ_LOW_TASK,
      UTL_DSP_WAVEFORM_READ_SOURCE_TASK,
      UTL_DSP_WAVEFORM_READ_FLOAT_TASK,
      UTL_DSP_WAVEFORM_READ_DOUBLE_TASK,
      UTL_DSP_WAVEFORM_READ_INTEGER_TASK,
      UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK
    };

    for(auto invalidTask : invalidTasks) {
      UTL_DSP_WAVEFORM_READ_STRUCT st(invalidTask, &waveform, offsetM1D, countM1D, dataM2D, DSP_DATA_TYPE_ALL);
      NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pinM, st));
    }

    // Cleanup
    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("wfMgr->Add(waveform) was not called");

    // DefineWaveform not called
    StringS waveNameS("WAVEFORM_READ_Neg");
    PinML pinML(allDigPins);
    UTL_DSP_WAVEFORM waveform(waveNameS, pinML, UTL_WAVEFORM_TYPE_ARBITRARY, VI_FORCE_V);

    // wfMgr->Add(waveform) skipped

    // Write WAVEFORM_READ
    PinM pinM(pinML[0]);
    UnsignedM1D offsetM1D(1, 0);
    UnsignedM1D countM1D (1, 16);
    FloatM2D dataM2D;
    dataM2D.Resize(1, 16);

    UTL_DSP_WAVEFORM_READ_STRUCT st1(UTL_DSP_WAVEFORM_READ_TASK, &waveform, offsetM1D, countM1D, dataM2D, DSP_DATA_TYPE_ALL);
    NEGATIVE (dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pinM, st1));

    // Cleanup
    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("offset > points");

    // DefineWaveform
    StringS waveNameS("WAVEFORM_READ_Neg");
    PinML pinML(Dig_A);
    UnsignedM pointsM(16);
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
    UnsignedM decimationRatioM(1);
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

    DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    VERBOSE_CHECK(waveform != NULL);

    // Prepare
    int numPins(pinML.GetNumPins());
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Write WAVEFORM_READ
    PinM pinM(pinML[0]);
    UnsignedM1D offsetM1D(1, 17); // offset > points
    UnsignedM1D countM1D (1, 16);
    FloatM2D dataM2D;
    dataM2D.Resize(1, pointsM[SITE_1]);

    UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offsetM1D, countM1D, dataM2D, DSP_DATA_TYPE_ALL);
    NEGATIVE (dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pinM, st));

    // Cleanup
    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("count > points");

    // DefineWaveform
    StringS waveNameS("WAVEFORM_READ_Neg");
    PinML pinML(Dig_A);
    UnsignedM pointsM(16);
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
    UnsignedM decimationRatioM(1);
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

    DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    VERBOSE_CHECK(waveform != NULL);

    // Prepare
    int numPins(pinML.GetNumPins());
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Write WAVEFORM_READ
    PinM pinM(pinML[0]);
    UnsignedM1D offsetM1D(1, 0);
    UnsignedM1D countM1D (1, 17); // count > points
    FloatM2D dataM2D;
    dataM2D.Resize(1, pointsM[SITE_1]);

    UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offsetM1D, countM1D, dataM2D, DSP_DATA_TYPE_ALL);
    NEGATIVE (dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pinM, st));

    // Cleanup
    VERBOSE(InitAtEndOfTestBlock());
  }

  //----------------------------------------------------------------------------
  {
    subTestHeader("(offset + count) > points");

    // DefineWaveform
    StringS waveNameS("WAVEFORM_READ_Neg");
    PinML pinML(Dig_A);
    UnsignedM pointsM(16);
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);
    UnsignedM decimationRatioM(1);
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

    DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
    VERBOSE_CHECK(waveform != NULL);

    // Prepare
    int numPins(pinML.GetNumPins());
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Write WAVEFORM_READ
    PinM pinM(pinML[0]);
    UnsignedM1D offsetM1D(1, 4);
    UnsignedM1D countM1D (1, 13); // (offset + count) > points
    FloatM2D dataM2D;
    dataM2D.Resize(1, pointsM[SITE_1]);

    UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offsetM1D, countM1D, dataM2D, DSP_DATA_TYPE_ALL);
    NEGATIVE (dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pinM, st));

    // Cleanup
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// WDSP_DIG_PR_WAVEFORM_DATA Negative tests
//------------------------------------------------------------------------------
TEST(WaveformDataNeg)
{
  PrintTestName();

  //----------------------------------------------------------------------------
  {
    subTestHeader("UTL_DSP_PR_WAVEFORM_READ was not called");

    PinM pinM(allDigPins[0]);
    FloatM2D data;
    data.Resize(1, 16);

    // Read WAVEFORM_DATA
    NEGATIVE(dspPM->ReadProperty (UTL_DSP_PR_WAVEFORM_DATA, pinM, data, UTL_VOID));

    // Cleanup
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Test DownConversion property
//------------------------------------------------------------------------------
TEST(DownConversionProperty)
{
  PrintTestName();

  const WDSPADCSupport &adcSuppRef(WDSPADCSupport::reference());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  double ConverterRate(WDSP_DIG_CONVERTER_RATE_MAX);
  FloatM1D ConverterRateM1D(numPins, ConverterRate);
  FloatM1D CarrierM1D      (numPins);
  FloatM1D IFM1D           (numPins);

  // Walk the NCO freq for 8 channels (2 pins 4 sites) from lowerlimit (minNco) to upper limit (maxNco) (ftw = 0x00007FFFFFFFFFFF)
  static constexpr double ftwMultiplier(1LL << 48);
  double lsb(ConverterRate / ftwMultiplier);  // This is the value of the lsb in Hz
  double maxNco(ConverterRate+lsb);
  double minNco(-ConverterRate-lsb);
  double ncoStep((maxNco - minNco)/7.0);
  double carrier(minNco+123.5), iF(123.45); // Start at some value so that (Carrier - IF) = minNco for first channel
  double ifFactor(4.567); // Increment IF by an odd-ball amount at each step
  double desiredNco = minNco;
  double nyquist(ConverterRate/2);
  if ( isDebug() )
    std::cout << "ConverterRate " << std::setprecision(16) << std::scientific << ConverterRate  << std::fixed
              << " minNco "       << std::setprecision(16) << std::scientific << minNco  << std::fixed
              << " maxNco "       << std::setprecision(16) << std::scientific << maxNco  << std::fixed
              << " ncoStep "      << std::setprecision(16) << std::scientific << ncoStep << std::fixed
              << std::endl << std::endl;

  int channelCount(0);
  for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
    SITE site(sItr.GetValue());
    for (int pinIdx(0); pinIdx < numPins; ++pinIdx) {
      CarrierM1D[site][pinIdx] = carrier;
      IFM1D     [site][pinIdx] = iF;

      if ( isDebug() )
        std::cout << "pin " << std::setfill(' ') << std::left << std::setw(10) << pinML[pinIdx]
                  << std::right
                  << " CarrierM1D[site " << site << "][pinIdx " << pinIdx << "] = " << std::setprecision(16) << std::scientific << std::setw(20) << CarrierM1D[site][pinIdx]
                  << " IFM1D[site " << site << "][pinIdx " << pinIdx << "] = " << std::setprecision(16) << std::scientific << std::setw(20) << IFM1D[site][pinIdx]
                  << " (Carrier-IF)[site " << site << "][pinIdx " << pinIdx << "] = " << std::setprecision(16) << std::scientific << std::setw(20)<< (CarrierM1D[site][pinIdx] - IFM1D[site][pinIdx])
                  << std::endl;

      // Update for next channel
      channelCount++;
      desiredNco += ncoStep;
      iF *= ifFactor;
      carrier = desiredNco + iF;
    }
    if ( isDebug() )
      std::cout << std::endl;
  }

  std::vector<UTL_DSP_DOWNCONVERSION_TASK_ENUM> tasks = { UTL_DSP_DOWNCONVERSION_ENABLE_TASK,
                                                          UTL_DSP_DOWNCONVERSION_DISABLE_TASK };

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONVERTER_RATE, pinML, ConverterRateM1D));

  for(auto task : tasks) {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(task, CarrierM1D, IFM1D)));

    SiteIter site_iter = ActiveSites.Begin();
    unsigned idx(0);
    // Check that it was set
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for(Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      Core::HWContext::ResourcePusher push(hwc, *rItr);

      uint64_t beforeFtw;
      adcSuppRef.GetNcoFtw(hwc, beforeFtw);

      double ncoFreq;
      bool convFtwToNCOFreq = adcSuppRef.ConvFtwToNcoFreq(beforeFtw, ConverterRate, ncoFreq);
      CHECK_EQUAL(true, convFtwToNCOFreq);

      uint64_t afterFtw;
      bool convNCOFreqToFtw = adcSuppRef.ConvNcoFreqToFtw(ncoFreq, ConverterRate, afterFtw );
      CHECK_EQUAL(true, convNCOFreqToFtw);

      double expFreq(CarrierM1D[*site_iter][idx] - IFM1D[*site_iter][idx]);
      if (expFreq < -nyquist)
          expFreq += ConverterRate;
      else
          if (expFreq >= nyquist)
              expFreq -= ConverterRate;

      double errFreq(ncoFreq - expFreq); // error = measured minus desired
      CHECK(std::abs(errFreq) < lsb);

      ++idx;
      if(idx == 2) {
        idx=0;
        ++site_iter;
      }

      if ( isDebug() )
        std::cout << " task " << task
                  << std::setfill(' ')
                  << " pin " << std::left << std::setw(16) << rItr->getName()
                  << std::right
                  << std::hex << setfill('0')
                  << " beforeFtw  0x" << std::fixed << std::setw(16) << beforeFtw
                  << std::dec << std::setfill(' ')
                  << " ncoFreq  " << std::setprecision(16) << std::scientific<< std::setw(20) << ncoFreq
                  << " expFreq  " << std::setprecision(16) << std::scientific<< std::setw(20) << expFreq
                  << " errFreq  " << std::setprecision(16) << std::scientific<< std::setw(20) << std::showpos << errFreq << std::noshowpos
                  << std::hex
                  << std::setfill('0')
                  << " afterFtw 0x" << std::fixed << std::setw(16) << afterFtw
                  << std::setfill(' ')
                  << std::dec
                  << std::endl;
    }
    if ( isDebug() )
      std::cout << std::endl;
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test that mixed decimation ratios cause an error
//------------------------------------------------------------------------------
TEST(MixedDecimationRatiosNeg)
{
  PrintTestName();

  // Total Decimations and Sample rates from http://pdeng.ltx.com/projects/swordfish/phase3-design/SW/Sprint_8_CookedCapture rates tab
  //
  StringS waveNameS("MixedDecimationRatiosNeg");
  PinML pinML("Dig_OddA+Dig_EvenA");
  int numPins(pinML.GetNumPins());
  UnsignedM pointsM(1024);
  UnsignedM utpAveragesM(1);
  UnsignedM loopCountM(1);

  // Mix the sampleRateM and decimationRatioM per site
  FloatM sampleRateM;
  UnsignedM decimationRatioM;

  //------------------------------------------------------------------------------
  {
    subTestHeader("UTL_COMPLEX_OR_REAL = UTL_REAL");

    UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);

    // Different decimation ratios on each segment of a slot is not supported
    // where each channel pair of a segment had the same decimation ratio
    //
    // pin               SITE_1          SITE_2          SITE_3          SITE_4
    // ---------- --------------  --------------  --------------  ---------------
    // Dig_OddA;  Slot13.DIG_1_A; Slot13.DIG_3_A; Slot14.DIG_1_A; Slot14.DIG_3_A;
    // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;
    // Segment                 1               2               1               2
    // Decimation              1               2               3               4
    // Converter rate      2.0e9           2.0e9           2.1e9           2.1e9

    decimationRatioM[SITE_1] = 1;
    decimationRatioM[SITE_2] = 2;
    decimationRatioM[SITE_3] = 3;
    decimationRatioM[SITE_4] = 4;

    sampleRateM[SITE_1] = 2.0e9; // must be one converter rate on a slot
    sampleRateM[SITE_2] = 2.0e9;
    sampleRateM[SITE_3] = 2.1e9; // must be one converter rate on a slot
    sampleRateM[SITE_4] = 2.1e9;

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

    // Prepare performs the validation
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }

  //------------------------------------------------------------------------------
  {
    subTestHeader("UTL_COMPLEX_OR_REAL = UTL_COMPLEX");

    UTL_COMPLEX_OR_REAL complexOrReal(UTL_COMPLEX);

    // Different decimation ratios on each segment of a slot is not supported
    // where each channel pair of a segment had the same decimation ratio
    //
    // pin               SITE_1          SITE_2          SITE_3          SITE_4
    // ---------- --------------  --------------  --------------  ---------------
    // Dig_OddA;  Slot13.DIG_1_A; Slot13.DIG_3_A; Slot14.DIG_1_A; Slot14.DIG_3_A;
    // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;
    // Segment                 1               2               1               2
    // Decimation              2               3               4               6
    // Converter rate      2.2e9           2.2e9           2.6e9           2.6e9

    decimationRatioM[SITE_1] = 2;
    decimationRatioM[SITE_2] = 3;
    decimationRatioM[SITE_3] = 4;
    decimationRatioM[SITE_4] = 6;

    sampleRateM[SITE_1] = 2.2e9; // must be one converter rate on a slot
    sampleRateM[SITE_2] = 2.2e9;
    sampleRateM[SITE_3] = 2.6e9; // must be one converter rate on a slot
    sampleRateM[SITE_4] = 2.6e9;

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

    // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,  UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    // Prepare performs the validation
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Test FIR_FILTER_LOAD and FIR_FILTER property
//------------------------------------------------------------------------------
TEST(FirFilterLoad)
{
  PrintTestName();

  // create fir filter coeffiecents to tell site/pin/data
  PinML pins("Dig_EvenA + Dig_OddA"); // A and B pins share same coeffs register.
  const unsigned arrSize(48); // 48 coefficients per pin.
  FloatM2D dataM2D;
  dataM2D.Resize(pins.GetNumPins(), arrSize);
  dataM2D.SetPrecision(6);
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  for(utl_IPinMLIter pItr = ipins.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    for(unsigned idx=0; idx < arrSize; ++idx) {
      dataM2D[site][pinIndex][idx] = ((((pinIndex % 2 == 0) ? -1.0 : 1.0) * ((site*1000) + (pinIndex * 100) + idx)) / 10000.0);
      // std::cout << "firFilterLoad: dataM2D: site:" << site << " pinIndex:" << pinIndex << " idx:" << idx << "  " << dataM2D[site][pinIndex][idx] << std::endl;
    }
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  const utl_IPinML ipinml = UTL_GetInternalPinML(pins);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, pinRsrc);

  // Write fir coefficients to default values
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  WDSPSupport::IncorrectClockHwStates incorrectClockHwStates;
  VERBOSE(WDSPSupport::reference().GetIncorrectInitialHwRegStates(hwc, incorrectClockHwStates));
  VERBOSE_CHECK(incorrectClockHwStates.empty());  // expect no fails because at initialized state.
  if (!incorrectClockHwStates.empty()) {
    for(auto failReg : incorrectClockHwStates) {
      std::cout << std::setw(4)  << std::setfill(' ') << std::get<0>(failReg) << ": Slot:"
                << std::setw(2)  << std::setfill(' ') << std::get<1>(failReg) << " RegBus:"
                << std::setw(10) << std::setfill(' ') << std::get<2>(failReg) << " Addr:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<3>(failReg) << " Act:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<4>(failReg) << " Exp:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<5>(failReg) << std::dec << std::endl;
    }
  }

  // Write fir coefficients to non-default values
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pins, dataM2D));
  BoolM1D firFilterEnableM1D(allDigPins.GetNumPins(), true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, allDigPins, firFilterEnableM1D));

  // Read back fir filters per instance.
  subTestHeader("Compare expected and actual Fir Filter Coefficients");
  double close_tolerance(0.00009); // for rounding
  for(utl_IPinMLIter pItr = ipins.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    Core::Resource rsrc((*pItr).GetResourceName());
    Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    std::vector<double> actVals = WDSPADCSupport::reference().GetFirFilterCoefficients(hwc);
    for(unsigned idx=0; idx < arrSize; ++idx) {
      CHECK(std::abs(dataM2D[site][pinIndex][idx] - actVals[idx]) < close_tolerance);
      if (!(std::abs(dataM2D[site][pinIndex][idx] - actVals[idx]) < close_tolerance))
      {
        std::cout << "firFilterLoad: " << rsrc << " site:" << site << " pinIndex:" << pinIndex << " idx:" << idx << " dataM2D:" << dataM2D[site][pinIndex][idx];
        std::cout << " actVals[" << idx << "]:" << actVals[idx] << " diff:" << (dataM2D[site][pinIndex][idx] - actVals[idx]) << std::endl;
      }
    }
  }

  // Write the INITIALIZE proptery.
  // This will cause FIR_FILTER_LOAD to load defaults for all pins.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  incorrectClockHwStates.clear();
  VERBOSE(WDSPSupport::reference().GetIncorrectInitialHwRegStates(hwc, incorrectClockHwStates));
  VERBOSE_CHECK(incorrectClockHwStates.empty());  // expect no fails because at initialized state.
  if (!incorrectClockHwStates.empty()) {
    for(auto failReg : incorrectClockHwStates) {
      std::cout << std::setw(4)  << std::setfill(' ') << std::get<0>(failReg) << ": Slot:"
                << std::setw(2)  << std::setfill(' ') << std::get<1>(failReg) << " RegBus:"
                << std::setw(10) << std::setfill(' ') << std::get<2>(failReg) << " Addr:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<3>(failReg) << " Act:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<4>(failReg) << " Exp:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<5>(failReg) << std::dec << std::endl;
    }
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Negative Test FIR_FILTER_LOAD property
//------------------------------------------------------------------------------
TEST(FirFilterLoadNegative)
{
  PrintTestName();

  // create fir filter coeffiecents to tell site/pin/data
  PinML pins("Dig_EvenA + Dig_OddA"); // A and B pins share same coeffs register.
  const unsigned arrSize(48); // 48 coefficients per pin.
  FloatM2D dataM2D;
  dataM2D.Resize(pins.GetNumPins(), arrSize);
  dataM2D.SetPrecision(6);
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  for(utl_IPinMLIter pItr = ipins.Begin(); !pItr.End(); ++pItr) {
    SITE site((*pItr).GetSite());
    int pinIndex((*pItr).GetPinIndex());
    for(unsigned idx=0; idx < arrSize; ++idx) {
      dataM2D[site][pinIndex][idx] = ((((pinIndex % 2 == 0) ? -1.0 : 1.0) * ((site*1000) + (pinIndex * 100) + idx)) / 10000.0);
      // make 1 coefficient of one instance greater than 1.0 for error messgage to come out.
      if ((site == SITE_1) && (pinIndex == 1) && (idx == 4))
        dataM2D[site][pinIndex][idx] *= 10;
      // std::cout << "firFilterLoad: dataM2D: site:" << site << " pinIndex:" << pinIndex << " idx:" << idx << "  " << dataM2D[site][pinIndex][idx] << std::endl;
    }
  }

  // Write fir coefficients to non-default values
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pins, dataM2D));

  // Don't bother reading back fir coeficients.
  // The test above did that.  We just want to verify the error.
  // Now change the fir to give a negative number and load again.
  dataM2D[SITE_1][1][4] *= (-1);

  // Write fir coefficients to non-default values
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pins, dataM2D));
  BoolM1D firFilterEnableM1D(allDigPins.GetNumPins(), true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, allDigPins, firFilterEnableM1D));

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  const utl_IPinML ipinml = UTL_GetInternalPinML(pins);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, pinRsrc);

  // Write the INITIALIZE proptery.
  // This will cause FIR_FILTER_LOAD to load defaults for all pins.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  WDSPSupport::IncorrectClockHwStates incorrectClockHwStates;
  VERBOSE(WDSPSupport::reference().GetIncorrectInitialHwRegStates(hwc, incorrectClockHwStates));
  VERBOSE_CHECK(incorrectClockHwStates.empty());  // expect no fails because at initialized state.
  if (!incorrectClockHwStates.empty()) {
    for(auto failReg : incorrectClockHwStates) {
      std::cout << std::setw(4)  << std::setfill(' ') << std::get<0>(failReg) << ": Slot:"
                << std::setw(2)  << std::setfill(' ') << std::get<1>(failReg) << " RegBus:"
                << std::setw(10) << std::setfill(' ') << std::get<2>(failReg) << " Addr:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<3>(failReg) << " Act:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<4>(failReg) << " Exp:0x"
                << std::setw(4)  << std::setfill('0') << std::hex  << std::get<5>(failReg) << std::dec << std::endl;
    }
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Program Tuning Word
//------------------------------------------------------------------------------
TEST(TuningWord)
{
  PrintTestName();

  struct TuningWordTestStruct {
    PinML WritePins;
    PinML EnablePins;
    PinML ReadPins;
    PinML DisablePins;
    bool FirCheck;
    std::string Comment;

    // constructor
    TuningWordTestStruct(PinML WritePins,
                         PinML EnablePins,
                         PinML ReadPins,
                         PinML DisablePins,
                         bool FirCheck,
                         std::string Comment) :
      WritePins(WritePins),
      EnablePins(EnablePins),
      ReadPins(ReadPins),
      DisablePins(DisablePins),
      FirCheck(FirCheck),
      Comment(Comment)
    {}
  };

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  bool isComplex(true);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  // Define Waveform with values that  are not for Swept-S
  StringS waveNameS("TuningWord");
  unsigned captureSize(1024);
  double sampleRate(1.9e9);
  unsigned decimationRatio(2);
  unsigned utpAverages(1);
  unsigned loopCount(1);
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRate, decimationRatio, utpAverages, loopCount, complexOrReal);

  {
    subTestHeader("UTL_DSP_TUNING_WORD_GET_FTW_TASK");

    std::vector<double> DDCFreqs = { 0.0, 400e3, 35.0e6, 50.4e6, 95.0e6, 190.0e6, -400e3, -190e6, -95.0e6, -35e6, };

    for (auto ddcFreq : DDCFreqs) {
      unsigned64 ftw(0);
      unsigned dummyAvgs;
      std::vector<double> dummyFirFilters;
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_GET_FTW_TASK, ftw, ddcFreq, dummyAvgs, dummyFirFilters)));

      // Verify ftw by using same method as driver (validate they are the same).
      static const unsigned64 accumulatorSize(static_cast<unsigned64>(1) << 48); // 0x1000000000000
      static const double ifFreq(204.9e6);
      static const double loFreqOffset(5.0e6);
      static const double sampleRate(sweptConverterRate / (sweptFpgaDownsample * sweptAdcDecimation)); // 204.8e6;

      // the passed in frequency is the DDS freq
      double signalFreq (ifFreq - ddcFreq);
      double Nyquist(sampleRate/2.0);
      int NyquistBand((int)(fabs(signalFreq)/Nyquist));

      double loFreq;
      if((NyquistBand % 2) == 0)
        loFreq = fabs(signalFreq)-(((double)NyquistBand)*Nyquist);
      else
        loFreq = (((double)NyquistBand +1)*Nyquist)-fabs(signalFreq);

      loFreq += loFreqOffset;

      double R = fmod(fabs(loFreq),sampleRate);
      unsigned64 expTuningWord = (unsigned64)((R/sampleRate) * accumulatorSize);
      if(loFreq < 0.0)
        expTuningWord = accumulatorSize - expTuningWord;

      VERBOSE_CHECK(expTuningWord == ftw);
      if (expTuningWord != ftw) {
        std::cout << std::hex << std::setw(12) << std::setfill('0')
                  << "expTuningWord:0x" << expTuningWord << " ftw:0x" << ftw
                  << std::dec <<std::endl;
      }
    }
  }

  {
    subTestHeader("UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK");

    std::vector<TuningWordTestStruct> tuningWordTestStructs {
      // WritePins            EnablePins           ReadPins             DisablePins                 FirCheck  Comment
      // ------------------   ------------------   ------------------   ------------------   ---------------  ---------------
      {  Dig_EvenA+Dig_OddA,           Dig_EvenA,           Dig_EvenA,            Dig_OddA,             true, "Dig_OddA + Dig_EvenA" },
      {            Dig_OddA,  Dig_EvenA+Dig_OddA,            Dig_OddA,           Dig_EvenA,            false, "Dig_EvenA"            }
    };

    for (auto test : tuningWordTestStructs) {
      PinML writePins(test.WritePins);
      PinML enablePins(test.EnablePins);
      PinML readPins(test.ReadPins);
      PinML disablePins(test.DisablePins);
      int numWritePins(writePins.GetNumPins());
      // int numEnablePins(enablePins.GetNumPins());
      int numReadPins(readPins.GetNumPins());
      int numDisablePins(disablePins.GetNumPins());
      bool firCheck(test.FirCheck);

      subTestHeader(test.Comment);

      unsigned64 dummyTW(0);
      unsigned maxUtpAvgs(0);
      unsigned dummyAvgs(0);
      std::vector<double> dummyFirFilters;

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, writePins,
                                   UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, captureSize, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients)));

      VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
      if (utpAverages != maxUtpAvgs) {
        std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
      }

      // Downconversion
      FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, writePins, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

      // UTP sync mode
      BoolM1D utpSyncM1D(numPins, true);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, writePins, utpSyncM1D));

      // DDC sync mode
      BoolM1D syncDdcM1D(numPins, true);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, writePins, syncDdcM1D)); // not used by WDSP

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, writePins, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Write TuningWord
      unsigned64 expFtw(0xABCD5678EF34);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, writePins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, expFtw, dummyAvgs, dummyFirFilters)));

      // Verify TuningWord
      {
        IntM1D expTuneL(numWritePins, 0x5678EF34);
        IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, writePins);
        VERBOSE_CHECK(checkEqual(writePins, expTuneL, actTuneL));

        IntM1D expTuneH(numWritePins, 0xABCD);
        IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, writePins);
        VERBOSE_CHECK(checkEqual(writePins, expTuneH, actTuneH));
      }

      // Verify FIR_FILTER enabled
      {
        unsigned expFirFiltCtrl(INIT_FIR_FILT_CTRL);
        utl_IPinML iPins = UTL_GetInternalPinML (writePins);
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
          int slot = itemItr.getSlotId();
          std::string adcRsrcName, adcRegbusName;
          WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
          Core::Resource adcRsrc(adcRsrcName);
          reg.setResource(adcRsrc);
          unsigned actFirFiltCtrl(reg.read(FIR_FILT_CTRL) & INIT_FIR_FILT_CTRL);
          VERBOSE_CHECK_EQUAL(expFirFiltCtrl, actFirFiltCtrl);
          if (expFirFiltCtrl != actFirFiltCtrl)
            std::cout << std::hex << "expFirFiltCtrl 0x" << expFirFiltCtrl << " actFirFiltCtrl 0x" << actFirFiltCtrl << std::dec << std::endl;
        }
        VERBOSE_CHECK(checkEqual(writePins, true, GetPropVal<BoolM1D>(writePins, UTL_DSP_PR_FIR_FILTER)));
      }

      // Verify FirFilter Coefficients
      {
        utl_IPinML iPins = UTL_GetInternalPinML (writePins);
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
          Core::HWContext::ResourcePusher push(hwc, (*itemItr));
          std::vector<double> actCoeffs = WDSPADCSupport::reference().GetFirFilterCoefficients(hwc);
          unsigned expSize(sweptSFirFilterCoefficients.size());
          unsigned actSize(actCoeffs.size());
          VERBOSE_CHECK_EQUAL(expSize, actSize);
          if (expSize != actSize) {
            std::cout << "rsrc:" << (*itemItr) << " expSize:" << expSize << " actSize:" << actSize << std::endl;
          }
          else {
            for (unsigned ii(0); ii<actSize; ++ii) {
              CHECK_CLOSE(sweptSFirFilterCoefficients[ii], actCoeffs[ii], 1.0e-4);
              if (std::abs(sweptSFirFilterCoefficients[ii] - actCoeffs[ii]) > 1.0e-4) {
                std::cout << "rsrc:" << (*itemItr) << " ii:" << ii 
                          << " sweptSFirFilterCoefficients:" << sweptSFirFilterCoefficients[ii]
                          << " actCoeffs:" << actCoeffs[ii] << std::endl;
              }
            }
          }
        }
      }

      // Enable Some pins
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, enablePins,
                                   UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, captureSize, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients)));

      VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
      if (utpAverages != maxUtpAvgs) {
        std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
      }

      // Verify TuningWord
      {
        IntM1D expTuneL(numReadPins, 0x5678EF34);
        IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, readPins);
        VERBOSE_CHECK(checkEqual(readPins, expTuneL, actTuneL));

        IntM1D expTuneH(numReadPins, 0xABCD);
        IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, readPins);
        VERBOSE_CHECK(checkEqual(readPins, expTuneH, actTuneH));
      }

      {
        IntM1D expTuneL(numDisablePins, 0x0);
        IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, disablePins);
        VERBOSE_CHECK(checkEqual(disablePins, expTuneL, actTuneL));

        IntM1D expTuneH(numDisablePins, 0x0);
        IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, disablePins);
        VERBOSE_CHECK(checkEqual(disablePins, expTuneH, actTuneH));
      }

      //Verify FIR_FILTER enabled
      {
        unsigned expFirFiltCtrl(INIT_FIR_FILT_CTRL);
        utl_IPinML iPins = UTL_GetInternalPinML (enablePins);
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
          int slot = itemItr.getSlotId();
          std::string adcRsrcName, adcRegbusName;
          WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
          Core::Resource adcRsrc(adcRsrcName);
          reg.setResource(adcRsrc);
          unsigned actFirFiltCtrl(reg.read(FIR_FILT_CTRL) & INIT_FIR_FILT_CTRL);
          VERBOSE_CHECK_EQUAL(expFirFiltCtrl, actFirFiltCtrl);
          if (expFirFiltCtrl != actFirFiltCtrl)
            std::cout << std::hex << "expFirFiltCtrl 0x" << expFirFiltCtrl << " actFirFiltCtrl 0x" << actFirFiltCtrl << std::dec << std::endl;
        }
        VERBOSE_CHECK(checkEqual(readPins, true, GetPropVal<BoolM1D>(readPins, UTL_DSP_PR_FIR_FILTER)));
      }

      //Verify FIR_FILTER disabled
      {
        // FirCheck is set to false if all tested pins are set to ENABLE_SWEPTS_TASK
        if (firCheck) {
          unsigned expFirFiltCtrl(FIR_FILT_CTRL_BYPASS);
          utl_IPinML iPins = UTL_GetInternalPinML (disablePins);
          Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
          for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
            int slot = itemItr.getSlotId();
            std::string adcRsrcName, adcRegbusName;
            WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
            Core::Resource adcRsrc(adcRsrcName);
            reg.setResource(adcRsrc);
            unsigned actFirFiltCtrl(reg.read(FIR_FILT_CTRL) & INIT_FIR_FILT_CTRL);
            VERBOSE_CHECK_EQUAL(expFirFiltCtrl, actFirFiltCtrl);
            if (expFirFiltCtrl != actFirFiltCtrl)
              std::cout << std::hex << "expFirFiltCtrl 0x" << expFirFiltCtrl << " actFirFiltCtrl 0x" << actFirFiltCtrl << std::dec << std::endl;
          }
          VERBOSE_CHECK(checkEqual(disablePins, false, GetPropVal<BoolM1D>(disablePins, UTL_DSP_PR_FIR_FILTER)));
        }
      }

      // disable same pins (all should go disabled)
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, enablePins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters)));

      // Verify TuningWord is set to 0
      {
        IntM1D expTuneL(numPins, 0x0);
        IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, pinML);
        VERBOSE_CHECK(checkEqual(pinML, expTuneL, actTuneL));

        IntM1D expTuneH(numPins, 0x0);
        IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, pinML);
        VERBOSE_CHECK(checkEqual(pinML, expTuneH, actTuneH));
      }

      //Verify FIR_FILTER disabled
      {
        unsigned expFirFiltCtrl(FIR_FILT_CTRL_BYPASS);
        utl_IPinML iPins = UTL_GetInternalPinML (pinML);
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        for (Core::RsrcItemIter itemItr(rsrc); !itemItr.atEnd(); ++itemItr) {
          int slot = itemItr.getSlotId();
          std::string adcRsrcName, adcRegbusName;
          WDSPConfigSupport::getAdcRsrcStrFromRelId(itemItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
          Core::Resource adcRsrc(adcRsrcName);
          reg.setResource(adcRsrc);
          unsigned actFirFiltCtrl(reg.read(FIR_FILT_CTRL) & FIR_FILT_CTRL_BYPASS);
          CHECK_EQUAL(expFirFiltCtrl, actFirFiltCtrl);
          if (expFirFiltCtrl != actFirFiltCtrl)
            std::cout << std::hex << "expFirFiltCtrl 0x" << expFirFiltCtrl << " actFirFiltCtrl 0x" << actFirFiltCtrl << std::dec << std::endl;
        }
        VERBOSE_CHECK(checkEqual(pinML, false, GetPropVal<BoolM1D>(pinML, UTL_DSP_PR_FIR_FILTER)));
      }
    }
  }

  {
    subTestHeader("UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK and UTL_DSP_TUNING_WORD_WRITE_TASK");

    unsigned64 dummyTW(0);
    unsigned maxUtpAvgs(0);
    unsigned dummyAvgs(0);
    std::vector<double> dummyFirFilters;

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                                 UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, captureSize, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients)));

    VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
    if (utpAverages != maxUtpAvgs) {
      std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
    }

    // The TUNING_WORD property doesn't check if the internal cache is set.
    // But can check if DIG_CONTROL is set correctly for DDC_EN.

    // Downconversion
    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    // UTP sync mode
    BoolM1D utpSyncM1D(numPins, true);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

    // DDC sync mode
    BoolM1D syncDdcM1D(numPins, true);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, pinML, syncDdcM1D)); // not used by WDSP

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Write TuningWord
    unsigned64 expFtw(0xABCD5678EF34);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, expFtw, dummyAvgs, dummyFirFilters)));

    // Verify TuningWord
    IntM1D expTuneL(numPins, 0x5678EF34);
    IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneL, actTuneL));

    IntM1D expTuneH(numPins, 0xABCD);
    IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneH, actTuneH));

    // Verify DIG_CONTROL_DDC_EN is set (validates TW cache is set).
    IntM1D actDigControl = ReadRegister(DIG_CONTROL, reg, pinML);
    IntM1D expDigControl(numPins, DIG_CONTROL_DDC_EN);
    VERBOSE_CHECK(checkEqual(pinML, expDigControl, (actDigControl & DIG_CONTROL_DDC_EN)));

    // Verify DIG_XSEG_CTL_DDC_EN is set
    IntM1D actDigXSeg = ReadRegister(DIG_XSEG_CTL, reg, pinML);
    IntM1D expDigXSeg(numPins, DIG_XSEG_CTL_DDC_EN);
    VERBOSE_CHECK(checkEqual(pinML, expDigXSeg, (actDigXSeg & DIG_XSEG_CTL_DDC_EN)));
  }

  {
    subTestHeader("UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK");

    unsigned64 dummyTW(0);
    unsigned dummyAvgs(0);
    std::vector<double> dummyFirFilters;
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters)));

    // The TUNING_WORD property doesn't check if the internal cache is set.
    // But can check if DIG_CONTROL is set correctly for DDC_EN.

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Verify TuningWord is set to 0
    IntM1D expTuneL(numPins, 0x0);
    IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneL, actTuneL));

    IntM1D expTuneH(numPins, 0x0);
    IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneH, actTuneH));

    // Verify DIG_CONTROL_DDC_EN is set (validates TW cache is set).
    IntM1D actDigControl = ReadRegister(DIG_CONTROL, reg, pinML);
    IntM1D expDigControl(numPins, 0);
    VERBOSE_CHECK(checkEqual(pinML, expDigControl, (actDigControl & DIG_CONTROL_DDC_EN)));

    // Verify DIG_XSEG_CTL_DDC_EN is set
    IntM1D actDigXSeg = ReadRegister(DIG_XSEG_CTL, reg, pinML);
    IntM1D expDigXSeg(numPins, 0);
    VERBOSE_CHECK(checkEqual(pinML, expDigXSeg, (actDigXSeg & DIG_XSEG_CTL_DDC_EN)));
  }

  {
    subTestHeader("UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK for total captures that don't fit in capture memory");
    unsigned64 dummyTW(0);
    unsigned points(0x8000); // 32k
    unsigned utpAvgs(10000);
    unsigned loops(20);
    unsigned expUtpAvgs(1638);  // 1G (0x40000000) / (loops * points)
    unsigned maxUtpAvgs(0);

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                                 UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, sweptSFirFilterCoefficients)));

    VERBOSE_CHECK_EQUAL(expUtpAvgs, maxUtpAvgs);
    if (expUtpAvgs != maxUtpAvgs) {
      std::cout << "expUtpAvgs:" << expUtpAvgs << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
    }
  }

  {
    subTestHeader("UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK Negative Test");

    unsigned64 dummyTW(0);
    unsigned points(0x40000001); // 1G + 1  should give error
    unsigned utpAvgs(10);
    unsigned loops(20);
    unsigned maxUtpAvgs(0);
    std::vector<double> dummyFirFilters;

    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                                  UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, sweptSFirFilterCoefficients)));

    points = 0x40000000;
    utpAvgs = 0xFFFF + 1; // 64K + 1 should error
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                                  UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, sweptSFirFilterCoefficients)));

    points = 0x40000000;
    utpAvgs = 0xFFFF;
    loops = 0xFFFF + 1; // 64K + 1 should error
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                                  UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, sweptSFirFilterCoefficients)));
    points = 0x40000000;
    utpAvgs = 0xFFFF;
    loops = 0xFFFF;
    std::vector<double> smallFirCoeffs;
    smallFirCoeffs.resize(WDSP_DIG_FIR_FILTER_SAMPLES - 1, 0.1);  // less fir filters coeffs than required
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, 
                                  UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, smallFirCoeffs)));
    points = 0x40000000;
    utpAvgs = 0xFFFF;
    loops = 0xFFFF;
    std::vector<double> bigFirCoeffs;
    bigFirCoeffs.resize(WDSP_DIG_FIR_FILTER_SAMPLES + 1, 0.1);  // more fir filters coeffs than required
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, 
                                  UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, bigFirCoeffs)));
    points = 0x40000000;
    utpAvgs = 0xFFFF;
    loops = 0xFFFF;
    std::vector<double> badFirCoeffs;
    badFirCoeffs.resize(WDSP_DIG_FIR_FILTER_SAMPLES, 1.0);  // fir filter coeffs out of range
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, 
                                  UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUtpAvgs, badFirCoeffs)));
    points = 0x40000000;
    utpAvgs = 0xFFFF;
    loops = 0xFFFF;
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, // invalid task should error
                                  UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_TASK_ENUM(-1), dummyTW, points, utpAvgs, loops, maxUtpAvgs, sweptSFirFilterCoefficients)));
  }

  {
    subTestHeader("UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK and UTL_DSP_TUNING_WORD_WRITE_TASK for INITIALIZE");

    unsigned64 dummyTW(0);
    unsigned maxUtpAvgs(0);
    unsigned dummyAvgs(0);
    std::vector<double> dummyFirFilters;

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML,
                                 UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, captureSize, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients)));

    VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
    if (utpAverages != maxUtpAvgs) {
      std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
    }

    // The TUNING_WORD property doesn't check if the internal cache is set.
    // But can check if DIG_CONTROL is set correctly for DDC_EN.

    // Downconversion
    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    // UTP sync mode
    BoolM1D utpSyncM1D(numPins, true);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

    // DDC sync mode
    BoolM1D syncDdcM1D(numPins, true);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, pinML, syncDdcM1D)); // not used by WDSP

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Write TuningWord
    unsigned64 expFtw(0x1234ABCD5678);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, expFtw, dummyAvgs, dummyFirFilters)));

    // Verify TuningWord
    IntM1D expTuneL(numPins, 0xABCD5678);
    IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneL, actTuneL));

    IntM1D expTuneH(numPins, 0x1234);
    IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneH, actTuneH));

    // Verify DIG_CONTROL_DDC_EN is set (validates TW cache is set).
    IntM1D actDigControl = ReadRegister(DIG_CONTROL, reg, pinML);
    IntM1D expDigControl(numPins, DIG_CONTROL_DDC_EN);
    VERBOSE_CHECK(checkEqual(pinML, expDigControl, (actDigControl & DIG_CONTROL_DDC_EN)));

    // Verify DIG_XSEG_CTL_DDC_EN is set
    IntM1D actDigXSeg = ReadRegister(DIG_XSEG_CTL, reg, pinML);
    IntM1D expDigXSeg(numPins, DIG_XSEG_CTL_DDC_EN);
    VERBOSE_CHECK(checkEqual(pinML, expDigXSeg, (actDigXSeg & DIG_XSEG_CTL_DDC_EN)));
  }

  {
    subTestHeader("INITIALIZE Clears TUNING_WORD Cache");

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));

    // The TUNING_WORD property doesn't check if the internal cache is set.
    // But can check if DIG_CONTROL is set correctly for DDC_EN.

    // Downconversion
    FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Verify TuningWord is set to 0
    IntM1D expTuneL(numPins, 0x0);
    IntM1D actTuneL = ReadRegister(DIG_TUNE_L, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneL, actTuneL));

    IntM1D expTuneH(numPins, 0x0);
    IntM1D actTuneH = ReadRegister(DIG_TUNE_H, reg, pinML);
    VERBOSE_CHECK(checkEqual(pinML, expTuneH, actTuneH));

    // Verify DIG_CONTROL_DDC_EN is set (validates TW cache is set).
    IntM1D actDigControl = ReadRegister(DIG_CONTROL, reg, pinML);
    IntM1D expDigControl(numPins, 0);
    VERBOSE_CHECK(checkEqual(pinML, expDigControl, (actDigControl & DIG_CONTROL_DDC_EN)));

    // Verify DIG_XSEG_CTL_DDC_EN is set
    IntM1D actDigXSeg = ReadRegister(DIG_XSEG_CTL, reg, pinML);
    IntM1D expDigXSeg(numPins, 0);
    VERBOSE_CHECK(checkEqual(pinML, expDigXSeg, (actDigXSeg & DIG_XSEG_CTL_DDC_EN)));
  }

  // cleanup at end of test.  Need INITIALIZE again for DownConversion.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Program TRIGGER_CONNECT
//------------------------------------------------------------------------------
typedef std::map<int, uint16_t> KayakValMap; // <slot, syncline value in kayak>
typedef std::map<int, uint16_t> KayakTrgStartMap; // <slot, syncline/chan>
typedef std::map<int, std::map<int, uint32_t>> EvMapValMap;  // <segment, map<segment, EVMAP val>>

//------------------------------------------------------------------------------
void validateTriggerConnect(PinML const &pinML, Core::Register &reg, IntM1D const &syncLineM1D, KayakValMap &kayakValMap, KayakTrgStartMap &kayakTrgStartMap, EvMapValMap &evMapValMap)
{
  IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

  VERBOSE_CHECK(checkEqual(pinML, WDSP_DIG_TRIGGER_STATUS_START_TEST,  GetPropVal<ConnectStateM1D>  (pinML, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(pinML, WDSP_DIG_TRIGGER_SYNCREF_START_TEST, GetPropVal<StringM1D>        (pinML, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(pinML, syncLineM1D,                         GetPropVal<IntM1D>           (pinML, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));

  utl_IPinML iPins = UTL_GetInternalPinML (pinML);

  // For DMDx cannot check if EVMAP is written correctly in simulation.
  // EVMAP is a hydrant that isn't supported in sim.
  // Can only verify the last channel per segment was written correctly for DMDx and EVMAP.
  
  if (isDMDx()) {
    // Check Cpin Register
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      const utl_PinSRec& pin = *piter;
      int slot(pin.GetBoardSlot());
      unsigned short chan(pin.GetBoardChannel());
      int segment((chan > 2) ? 2 : 1);
      reg.setResource(pin.GetTesterBusResourceItem());
      reg.write(EVMAP, evMapValMap[slot][segment] & (EVMAP_PTR_WE | EVMAP_OUT | EVMAP_PTR));
      unsigned actEvmap(reg.read(EVMAP) & EVMAP_EV);
      unsigned expEvmap((evMapValMap[slot][segment]) & EVMAP_EV);
      CHECK_EQUAL(expEvmap, actEvmap);
      if (expEvmap != actEvmap) {
        std::cout << std::hex << "expEvmap 0x" << expEvmap << " actEvmap 0x" << actEvmap  << std::dec
                  << " slot " << slot << " segment " << segment << std::endl;
      }
    }
  }
  else {  // PAx
    // CHECK kayak registers for correct value
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter i_slot(rsrc); !i_slot.atEnd(); ++i_slot) {
      // Core::HWContext::ResourcePusher push(hwc, *i_slot);
      Core::Resource brdRsrc(*i_slot);
      int slot(brdRsrc.getSlotId());
      Core::Instrument &instr(brdRsrc.getInstrument());
      reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

      unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
      CHECK_EQUAL(kayakValMap[slot], actExtKayakVal);
      if (kayakValMap[slot] != actExtKayakVal) {
        std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
      }
      unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
      CHECK_EQUAL(kayakValMap[slot], actIntKayakVal);
      if (kayakValMap[slot] != actIntKayakVal) {
        std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
      }
      unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
      CHECK_EQUAL(kayakTrgStartMap[slot], actTrgStartSel);
      if (kayakTrgStartMap[slot] != actTrgStartSel) {
        std::cout << std::hex << "kayakTrgStart 0x" << kayakTrgStartMap[slot] << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
      }
    }
  } // end PAx

  // Check SAIL Register
  for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
    reg.setResource((*piter).GetTesterBusResourceItem());
    unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS));
    unsigned expDigSyncBus(0x4);
    CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
    if (expDigSyncBus != actDigSyncBus) {
      std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
    }
  }
}

//------------------------------------------------------------------------------
void validateTriggerDisconnect(PinML const &pinML, Core::Register &reg)
{
  IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

  VERBOSE_CHECK(checkEqual(pinML, WDSP_DIG_TRIGGER_STATUS_START_DEF,   GetPropVal<ConnectStateM1D>  (pinML, UTL_DSP_PR_TRIGGER_STATUS_START)));
  VERBOSE_CHECK(checkEqual(pinML, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,  GetPropVal<StringM1D>        (pinML, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
  VERBOSE_CHECK(checkEqual(pinML, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF, GetPropVal<IntM1D>           (pinML, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));

  utl_IPinML iPins = UTL_GetInternalPinML (pinML);

  // For DMDx EVMAP is not written to clear the syncbus.
  // Only check PAx kayak registers

  if (false == isDMDx()) { // PAx
    // CHECK kayak registers for correct value    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter i_slot(rsrc); !i_slot.atEnd(); ++i_slot) {
      // Core::HWContext::ResourcePusher push(hwc, *i_slot);
      Core::Resource brdRsrc(*i_slot);
      Core::Instrument &instr(brdRsrc.getInstrument());
      reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

      unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
      unsigned expExtKayakVal(0);
      CHECK_EQUAL(expExtKayakVal, actExtKayakVal);
      if (expExtKayakVal != actExtKayakVal) {
        std::cout << std::hex << "expExtKayakVal 0x" << expExtKayakVal << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
      }
      unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
      unsigned expIntKayakVal(0);
      CHECK_EQUAL(expIntKayakVal, actIntKayakVal);
      if (expIntKayakVal != actIntKayakVal) {
        std::cout << std::hex << "expIntKayakVal 0x" <<expIntKayakVal << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
      }
      unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
      unsigned expTrgStartSel(0);
      CHECK_EQUAL(expTrgStartSel, actTrgStartSel);
      if (expTrgStartSel != actTrgStartSel) {
        std::cout << std::hex << "expTrgStartSel 0x" << expTrgStartSel << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
      }
    }
  } // end PAx

  // Check SAIL Register
  for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
    reg.setResource((*piter).GetTesterBusResourceItem());
    unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS));
    unsigned expDigSyncBus(0x0);
    CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
    if (expDigSyncBus != actDigSyncBus) {
      std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
    }
  }
}

//------------------------------------------------------------------------------
TEST(TriggerConnect)
{
  PrintTestName();

  StringS syncRef(WDSP_DIG_TRIGGER_SYNCREF_START_TEST);
  unsigned short MAX_SYNCLINE(8);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  subTestHeader("Trigger Connect different sync lines");
  {
    // For DMDx cannot check if EVMAP is written correctly in simulation.
    // EVMAP is a hydrant that isn't supported in sim.
    // Can only verify the last channel was written correctly for DMDx and EVMAP.

    std::map<int, uint16_t> kayakValMap; // <slot, syncline value in kayak>
    std::map<int, uint16_t> kayakTrgStartMap; // <slot, syncline/chan>
    std::map <int, std::map<int, uint32_t>> evmapValMap; // <slot, map<segment, EVMAP val>>
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int segment((chan > 2) ? 2 : 1);
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][segment] = evmapVal;          
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // Verify connecting with the same synclines again does nothing.
    // Step in with debugger to validate.
    // If this did work then disconnect would give an error since usage count would be wrong.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    // disconnect a syncline by setting only 1 site active
    {
      subTestHeader("Trigger disconnect 1 sync line");
      SiteSetRestore siteSetRestore(SITE_2);
      PinML oddML(Dig_OddA);
      int numOddPins = oddML.GetNumPins();
      IntM1D oddSyncLineM1D(numOddPins, 1);
      utl_IPinML iOddPins = UTL_GetInternalPinML (oddML);
      cnt = 1;
      for (utl_IPinMLIter odditer = iOddPins.Begin(); !odditer.End(); ++odditer) {
        int slot((*odditer).GetBoardSlot());
        int chan((*odditer).GetBoardChannel());
        uint16_t syncline(cnt % MAX_SYNCLINE);
        oddSyncLineM1D[(*odditer).GetSite()][(*odditer).GetPinIndex()] = syncline;
        kayakValMap[slot] &= (~((1 << syncline) & TRG_EXT_RCV_Kayak_SEL));

        // calculate syncline value for TRG_START_REG.
        uint16_t chanVal(0x7 << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        kayakTrgStartMap[slot] &=  ~chanVal;
        ++cnt;
      }

      // disconnect 1 site
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, oddML,
                                   UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, oddSyncLineM1D, UTL_VOID, UTL_VOID)));

      // cannot call validateTriggerConnect or validateTriggerDisconnect because pins are mixed.
      VERBOSE_CHECK(checkEqual(oddML, WDSP_DIG_TRIGGER_STATUS_START_DEF,   GetPropVal<ConnectStateM1D>  (oddML, UTL_DSP_PR_TRIGGER_STATUS_START)));
      VERBOSE_CHECK(checkEqual(oddML, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,  GetPropVal<StringM1D>        (oddML, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
      VERBOSE_CHECK(checkEqual(oddML, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF, GetPropVal<IntM1D>           (oddML, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));

      // For DMDx EVMAP is not written to clear the syncbus.
      // Only check PAx kayak registers

      if (false == isDMDx()) { // PAx
        // CHECK kayak registers for correct value
        Core::Resource oddrsrc(iOddPins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter i_slot(oddrsrc); !i_slot.atEnd(); ++i_slot) {
          // Core::HWContext::ResourcePusher push(hwc, *i_slot);
          Core::Resource brdRsrc(*i_slot);
          int slot(brdRsrc.getSlotId());
          Core::Instrument &instr(brdRsrc.getInstrument());
          reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

          unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
          CHECK_EQUAL(kayakValMap[slot], actExtKayakVal);
          if (kayakValMap[slot] != actExtKayakVal) {
            std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
          }
          unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
          CHECK_EQUAL(kayakValMap[slot], actIntKayakVal);
          if (kayakValMap[slot] != actIntKayakVal) {
            std::cout << std::hex << "kayakVal 0x" << kayakValMap[slot] << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
          }
          unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
          CHECK_EQUAL(kayakTrgStartMap[slot], actTrgStartSel);
          if (kayakTrgStartMap[slot] != actTrgStartSel) {
            std::cout << std::hex << "kayakTrgStart 0x" << kayakTrgStartMap[slot] << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
          }
        }
      }

      // Check SAIL Register
      for (utl_IPinMLIter odditer = iOddPins.Begin(); !odditer.End(); ++odditer) {
        reg.setResource((*odditer).GetTesterBusResourceItem());
        unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS));
        unsigned expDigSyncBus(0x0);
        CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
        if (expDigSyncBus != actDigSyncBus) {
          std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
        }
      }
    }

    // disconnect all pins now passing UTL_VOID for unused parameters
    subTestHeader("Disconnect all pins");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerDisconnect(pinML, reg));

    // Verify disconnect again does nothing.
    // Step in with debugger to validate.
    subTestHeader("Disconnect all pins 2nd time no effect");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));
  }

  subTestHeader("Trigger Connect then Connect Internal");
  {
    // For DMDx cannot check if EVMAP is written correctly in simulation.
    // EVMAP is a hydrant that isn't supported in sim.
    // Can only verify the last channel was written correctly for DMDx and EVMAP.

    std::map<int, uint16_t> kayakValMap; // <slot, syncline value in kayak>
    std::map<int, uint16_t> kayakTrgStartMap; // <slot, syncline/chan>
    std::map <int, std::map<int, uint32_t>> evmapValMap; // <slot, map<segment, EVMAP val>>
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int segment((chan > 2) ? 2 : 1);
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][segment] = evmapVal;          
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      } // end PAx
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // Connect Internal
    subTestHeader("Connect Internal Task");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    // Check cache Properties
    VERBOSE_CHECK(checkEqual(pinML, CONNECT_ON,                           GetPropVal<ConnectStateM1D>  (pinML, UTL_DSP_PR_TRIGGER_STATUS_START)));
    VERBOSE_CHECK(checkEqual(pinML, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF,  GetPropVal<IntM1D>           (pinML, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));
    StringM1D syncRefM1D(GetPropVal<StringM1D> (pinML, UTL_DSP_PR_TRIGGER_SYNCREF_START));
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      CHECK(syncRefM1D[(*piter).GetSite()][(*piter).GetPinIndex()] == UTL_VOID);
      if (syncRefM1D[(*piter).GetSite()][(*piter).GetPinIndex()] != UTL_VOID) {
        std::cout << "SyncRef[" << (*piter).GetSite() << "][" << (*piter).GetPinIndex() << "]: "
                  << syncRefM1D[(*piter).GetSite()][(*piter).GetPinIndex()] << std::endl;
      }
    }

    // For DMDx EVMAP is not written to clear the syncbus.
    // Only check PAx kayak registers

    if (false == isDMDx()) { // PAx
      // CHECK kayak registers for correct value
      // CONNECT_INTERNAL removes the resource from kayak.
      Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter i_slot(rsrc); !i_slot.atEnd(); ++i_slot) {
        Core::Resource brdRsrc(*i_slot);
        Core::Instrument &instr(brdRsrc.getInstrument());
        reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

        unsigned actExtKayakVal(reg.read(TRG_EXT_RCV_Kayak) & TRG_EXT_RCV_Kayak_SEL);
        unsigned expExtKayakVal(0);
        CHECK_EQUAL(expExtKayakVal, actExtKayakVal);
        if (expExtKayakVal != actExtKayakVal) {
          std::cout << std::hex << "expExtKayakVal 0x" << expExtKayakVal << " actExtKayakVal 0x" << actExtKayakVal << std::dec << std::endl;
        }
        unsigned actIntKayakVal(reg.read(TRG_INT_RCV_Kayak) & TRG_INT_RCV_Kayak_SEL);
        unsigned expIntKayakVal(0);
        CHECK_EQUAL(expIntKayakVal, actIntKayakVal);
        if (expIntKayakVal != actIntKayakVal) {
          std::cout << std::hex << "expIntKayakVal 0x" <<expIntKayakVal << " actIntKayakVal 0x" << actIntKayakVal << std::dec << std::endl;
        }
        unsigned actTrgStartSel(reg.read(TRG_START_SEL_Kayak));
        unsigned expTrgStartSel(0);
        CHECK_EQUAL(expTrgStartSel, actTrgStartSel);
        if (expTrgStartSel != actTrgStartSel) {
          std::cout << std::hex << "expTrgStartSel 0x" << expTrgStartSel << " actTrgStartSel 0x" << actTrgStartSel << std::dec << std::endl;
        }
      }
    } // end PAx

    // Check SAIL Register
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      reg.setResource((*piter).GetTesterBusResourceItem());
      unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS));
      unsigned expDigSyncBus(0x4);
      CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
      if (expDigSyncBus != actDigSyncBus) {
        std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
      }
    }

    // disconnect all pins now passing UTL_VOID for unused parameters
    subTestHeader("Disconnect all pins");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerDisconnect(pinML, reg));
  }

  subTestHeader("Trigger Connect Even pins");
  {
    // For DMDx cannot check if EVMAP is written correctly in simulation.
    // EVMAP is a hydrant that isn't supported in sim.
    // Can only verify the last channel was written correctly for DMDx and EVMAP.

    std::map<int, uint16_t> kayakValMap; // <slot, syncline value in kayak>
    std::map<int, uint16_t> kayakTrgStartMap; // <slot, syncline/chan>
    std::map <int, std::map<int, uint32_t>> evmapValMap; // <slot, map<segment, EVMAP val>>
    PinML pinML(Dig_EvenA);
    PinML oddML(Dig_OddA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;


      if (isDMDx()) {
        int segment((chan > 2) ? 2 : 1);
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][segment] = evmapVal;          
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // verify Dig_OddA is still at default
    // cannot call validateTriggerConnect or validateTriggerDisconnect because pins are mixed.
    VERBOSE_CHECK(checkEqual(oddML, WDSP_DIG_TRIGGER_STATUS_START_DEF,   GetPropVal<ConnectStateM1D>  (oddML, UTL_DSP_PR_TRIGGER_STATUS_START)));
    VERBOSE_CHECK(checkEqual(oddML, WDSP_DIG_TRIGGER_SYNCREF_START_DEF,  GetPropVal<StringM1D>        (oddML, UTL_DSP_PR_TRIGGER_SYNCREF_START)));
    VERBOSE_CHECK(checkEqual(oddML, WDSP_DIG_TRIGGER_SYNCLINE_START_DEF, GetPropVal<IntM1D>           (oddML, UTL_DSP_PR_TRIGGER_SYNCLINE_START)));

    // Check SAIL Register at default for odd pins
    utl_IPinML ioddPins = UTL_GetInternalPinML (oddML);
    for (utl_IPinMLIter piter = ioddPins.Begin(); !piter.End(); ++piter) {
      reg.setResource((*piter).GetTesterBusResourceItem());
      unsigned actDigSyncBus(reg.read(DIG_SYNC_BUS));
      unsigned expDigSyncBus(0x0);
      CHECK_EQUAL(expDigSyncBus, actDigSyncBus);
      if (expDigSyncBus != actDigSyncBus) {
        std::cout << std::hex << "expDigSyncBus 0x" << expDigSyncBus << " actDigSyncBus 0x" << actDigSyncBus << std::dec << std::endl;
      }
    }

    // disconnect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    validateTriggerDisconnect(pinML, reg);
  }

  subTestHeader("Trigger Connect called again different syncRef and syncLine without Disconnect");
  {
    // For DMDx cannot check if EVMAP is written correctly in simulation.
    // EVMAP is a hydrant that isn't supported in sim.
    // Can only verify the last channel was written correctly for DMDx and EVMAP.

    KayakValMap kayakValMap; // <slot, syncline value in kayak>
    KayakTrgStartMap kayakTrgStartMap; // <slot, syncline/chan>
    EvMapValMap evmapValMap;   // <segment, map<segment, EVMAP val>>
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLineM1D(numPins, 1);
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    unsigned cnt(0);

    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int segment((chan > 2) ? 2 : 1);
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][segment] = evmapVal;          
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));

    // Now create diferent sync lines
    cnt = 2;
    kayakValMap.clear();
    kayakTrgStartMap.clear();
    evmapValMap.clear();
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      int slot((*piter).GetBoardSlot());
      int chan((*piter).GetBoardChannel());
      uint16_t syncline(cnt % MAX_SYNCLINE);
      syncLineM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = syncline;

      if (isDMDx()) {
        int segment((chan > 2) ? 2 : 1);
        int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
        uint32_t evmapVal (EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |            // input event from segment
                              ((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR) | // event number (start)
                             ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV));       // syncline
        evmapValMap[slot][segment] = evmapVal;          
      }
      else { // PAX
        if (kayakValMap.find(slot) == kayakValMap.end()) {
          kayakValMap[slot] = ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }
        else {
          kayakValMap[slot] |=  ((1 << syncline) & TRG_EXT_RCV_Kayak_SEL);
        }

        // calculate syncline value for TRG_START_REG.
        uint16_t val((syncline & TRG_START_SEL_Kayak_CH1));
        uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
        if (kayakTrgStartMap.find(slot) == kayakTrgStartMap.end()) {
          kayakTrgStartMap[slot] = chanVal;
        }
        else {
          kayakTrgStartMap[slot] |=  chanVal;
        }
      }
      ++cnt;
    }

    // connect
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    VERBOSE(validateTriggerConnect(pinML, reg, syncLineM1D, kayakValMap, kayakTrgStartMap, evmapValMap));
  }

  subTestHeader("Trigger Connect then Initialize");
  {
    // TRIGGER_CONNECT already programmed so call INITIALIZE
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
    validateTriggerDisconnect(allDigPins, reg);
  }

  subTestHeader("Trigger Connect Slave Ch2 for Start Immediate CPU Trig");
  {
    // Note this test will fail if Cross Segment Sync is enabled
    PinML pinML(Dig_OddA + Dig_EvenA);

    if ( isDebug() )
      std::cout << "     Verify SAIL_CONTROL_CH2_START_TRG is not set" << std::endl;

    // Send START to Dig_OddA only
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, Dig_OddA, 1));

    {
      utl_IPinML iPins = UTL_GetInternalPinML (pinML);
      for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
        reg.setResource((*piter).GetTesterBusResourceItem());
        unsigned actSailControl(reg.read(SAIL_CONTROL) & SAIL_CONTROL_CH2_START_TRG);
        unsigned expSailControl(0);
        CHECK_EQUAL(expSailControl, actSailControl);
        if (expSailControl != actSailControl) {
          std::cout << std::hex << "expSailControl 0x" << expSailControl << " actSailControl 0x" << actSailControl << std::dec << std::endl;
        }
      }
    }

    if ( isDebug() )
      std::cout << "     Verify SAIL_CONTROL_CH2_START_TRG is set" << std::endl;

    // Send START to slave the channels
    // When CSA is active the slave bit is not set because CSA will trigger
    // the other channel on the segment.

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

    {
      utl_IPinML iPins = UTL_GetInternalPinML (pinML);
      for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
        reg.setResource((*piter).GetTesterBusResourceItem());
        unsigned actSailControl(reg.read(SAIL_CONTROL) & SAIL_CONTROL_CH2_START_TRG);
        unsigned expSailControl(0);
        CHECK_EQUAL(expSailControl, actSailControl);
        if (expSailControl != actSailControl) {
          std::cout << std::hex << "expSailControl 0x" << expSailControl << " actSailControl 0x" << actSailControl << std::dec << std::endl;
        }
      }
    }
  }

  subTestHeader("Trigger Connect Slave Ch2 for GENERATE_TRIGGER CPU Trig");
  {
    PinML pinML(Dig_OddA + Dig_EvenA);

    if ( isDebug() )
      std::cout << "     Verify SAIL_CONTROL_CH2_START_TRG is not set" << std::endl;

    // Connect trigger to Dig_OddA only
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Dig_OddA,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    // Send START to both pins
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

    {
      utl_IPinML iPins = UTL_GetInternalPinML (pinML);
      for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
        reg.setResource((*piter).GetTesterBusResourceItem());
        unsigned actSailControl(reg.read(SAIL_CONTROL) & SAIL_CONTROL_CH2_START_TRG);
        unsigned expSailControl(0);
        CHECK_EQUAL(expSailControl, actSailControl);
        if (expSailControl != actSailControl) {
          std::cout << std::hex << "expSailControl 0x" << expSailControl << " actSailControl 0x" << actSailControl << std::dec << std::endl;
        }
      }
    }

    if ( isDebug() )
      std::cout << "     Verify SAIL_CONTROL_CH2_START_TRG is set" << std::endl;

    // Connect triggers
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

    // Send START to slave the channels
    // When CSA is active the slave bit is not set because CSA will trigger
    // the other channel on the segment.

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

    {
      utl_IPinML iPins = UTL_GetInternalPinML (pinML);
      for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
        reg.setResource((*piter).GetTesterBusResourceItem());
        unsigned actSailControl(reg.read(SAIL_CONTROL) & SAIL_CONTROL_CH2_START_TRG);
        unsigned expSailControl(0);
        CHECK_EQUAL(expSailControl, actSailControl);
        if (expSailControl != actSailControl) {
          std::cout << std::hex << "expSailControl 0x" << expSailControl << " actSailControl 0x" << actSailControl << std::dec << std::endl;
        }
      }
    }

    // Disconnect triggers
    DisconnectTrigger(pinML, DSP_TRIGGER_START);
  }

  subTestHeader("Trigger Connect Slave Ch2 for GenerateTriggers SYNC Trig");
  {
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins(pinML.GetNumPins());

    IntM1D syncLineM1D(numPins, 1);
    IntM1D syncLineOddOnlyM1D(2);

    if ( isDebug() )
      std::cout << "     Verify SAIL_CONTROL_CH2_START_TRG is not set" << std::endl;

    // Connect trigger to Dig_OddA only
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Dig_OddA,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineOddOnlyM1D, UTL_VOID, UTL_VOID)));

    // Send START to both pins
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

    {
      utl_IPinML iPins = UTL_GetInternalPinML (pinML);
      for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
        reg.setResource((*piter).GetTesterBusResourceItem());
        unsigned actSailControl(reg.read(SAIL_CONTROL) & SAIL_CONTROL_CH2_START_TRG);
        unsigned expSailControl(0);
        CHECK_EQUAL(expSailControl, actSailControl);
        if (expSailControl != actSailControl) {
          std::cout << std::hex << "expSailControl 0x" << expSailControl << " actSailControl 0x" << actSailControl << std::dec << std::endl;
        }
      }
    }

    if ( isDebug() )
      std::cout << "     Verify SAIL_CONTROL_CH2_START_TRG is set" << std::endl;

    // Connect triggers
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLineM1D, UTL_VOID, UTL_VOID)));

    // Send START to slave the channels
    // When CSA is active the slave bit is not set because CSA will trigger
    // the other channel on the segment.

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

    {
      utl_IPinML iPins = UTL_GetInternalPinML (pinML);
      for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
        reg.setResource((*piter).GetTesterBusResourceItem());
        unsigned actSailControl(reg.read(SAIL_CONTROL) & SAIL_CONTROL_CH2_START_TRG);
        unsigned expSailControl(0);
        CHECK_EQUAL(expSailControl, actSailControl);
        if (expSailControl != actSailControl) {
          std::cout << std::hex << "expSailControl 0x" << expSailControl << " actSailControl 0x" << actSailControl << std::dec << std::endl;
        }
      }
    }

    // Disconnect triggers
    DisconnectTrigger(pinML, DSP_TRIGGER_START);
  }

  subTestHeader("Trigger Connect Negative Tests should cause errors");
  {
    PinML pinML(Dig_OddA + Dig_EvenA);
    int numPins = pinML.GetNumPins();
    IntM1D syncLine(numPins, 1);
    // Wrong trigger task
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_DUT_TASK, DSP_TRIGGER_START, DSP_TRIGGER_RISING, syncRef, syncLine, UTL_VOID, UTL_VOID)));
    // Wrong trigger type
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_STOP, DSP_TRIGGER_RISING, syncRef, syncLine, UTL_VOID, UTL_VOID)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, DSP_TRIGGER_STOP, DSP_TRIGGER_RISING, syncRef, syncLine, UTL_VOID, UTL_VOID)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_STEP, DSP_TRIGGER_RISING, syncRef, syncLine, UTL_VOID, UTL_VOID)));
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// This test make sure the Property calls do not regress.
//------------------------------------------------------------------------------
TEST(DigGenerateTrigger)
{
  PrintTestName();

  std::vector<TriggerConnectTestStruct> triggerConnectTestStruct = {
    // connectPins    nonconnectPins    comment
    {   "Dig_OddA",      "Dig_EvenA",   "Test Generate Trigger Pins are OddA, Non-Generate Trigger Pins are EvenA" },
    {  "Dig_EvenA",       "Dig_OddA",   "Test Generate Trigger Pins are EvenA, Non-Generate Trigger Pins are OddA" }
  };

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  PinML allPins("Dig_OddA + Dig_EvenA");
  int numAllPins(allPins.GetNumPins());

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned trigCpuCnt(1);

  unsigned utpAverages(1);
  unsigned loopCount(1);
  unsigned points(ComputeCaptureSize(isComplex, 2048));
  unsigned decimationRatio(1);
  double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  double expectedCaptureTimePerTrigger((points / sampleRate) * utpAverages);
  double expectedTimeout(1.25 * expectedCaptureTimePerTrigger);
  StringS waveNameS("GenerateTrigger");
  UnsignedM pointsM(points);
  UnsignedM decimationRatioM(decimationRatio);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(loopCount);
  FloatM sampleRateM(sampleRate);

  //--------------------------------------------------------------------------
  // Test execution

  //--------------------------------------------------------------------------
  // Walk through the tests
  bool isSimMode(true);
  unsigned testNum(0);
  for (auto test : triggerConnectTestStruct) {

    subTestHeader(test.comment);

    PinML connectPins(test.connectPins);
    PinML nonconnectPins(test.nonconnectPins);
    testNum++;

    // set expected default values for trigger pins
    BoolM1D expTrigWaitValM1D(numAllPins, isSimMode ? false : true);
    IntM1D  expTrigCapCount(numAllPins, 0);
    IntM1D  expTrigPinCpuCount(numAllPins, 0);

    // Set expected values for nontrigger pins
    utl_IPinML iallPins = UTL_GetInternalPinML(allPins);
    for(utl_IPinMLIter pItr = iallPins.Begin(); !pItr.End(); ++pItr) {
      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());
      int chan((*pItr).GetBoardChannel());
      // std::cout << "site: " << site << " pinIndex: " << pinIndex << " chan: " << chan << " testNum: " << testNum << std::endl;
      if ((chan +(testNum % 2)) % 2) {
        // std::cout << "Changing chan " << chan << std::endl;
        expTrigWaitValM1D[site][pinIndex] = false;
        expTrigCapCount[site][pinIndex] = (isSimMode ? 0 : points);
        expTrigPinCpuCount[site][pinIndex] = (isSimMode ? 0 : trigCpuCnt);
      }
    }

    //--------------------------------------------------------------------------
    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, allPins, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

    // Set Timeout.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(expectedTimeout)));

    {
      subTestHeader("Send Start, Connect INTERNAL write GENERATE_TRIGGER");

      // The GENERATE_TRIGGERS property needs the pin to be ARMED before the CPU START will occur.
      // We could call ConnectTriggers but that's not what the RF does.
      // The RF calls the TRIGGER_CONNECT Property with UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK.
      // This test will do the same. Then when the START Property is called it knows
      // this pin has a syncref and will do an ARM but not a CPU START.

      //--------------------------------------------------------------------------
      // Connect triggers
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, connectPins,
                                   UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

      // Prepare performs the validation
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, allPins, StringM1D(numAllPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, allPins, 2));

      //--------------------------------------------------------------------------
      // Send Start and trigger pins should timeout
      BoolM1D	actWaitValM1D(numAllPins);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, allPins, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, allPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(allPins, expTrigWaitValM1D, actWaitValM1D));

      // Verify DIG_CAPTURE_CNT
      IntM1D actStartCapCnt;
      VERBOSE(actStartCapCnt = (ReadRegister(DIG_CAPTURE_CNT, reg, allPins)));
      IntM1D expStartCapCnt(numAllPins, points);
      VERBOSE_CHECK(checkEqual(allPins, expTrigCapCount, actStartCapCnt));

      // Verify DIG_TRG_CPU_CNT
      IntM1D actTrgCpuCnt;
      VERBOSE(actTrgCpuCnt = (ReadRegister(DIG_TRG_CPU_CNT, reg, allPins)));
      IntM1D expTrgCpuCnt(numAllPins, 1);
      VERBOSE_CHECK(checkEqual(allPins, expTrigPinCpuCount, actTrgCpuCnt));

      // Verify DIG_TRG_SYNC_CNT
      IntM1D actTrgSyncCnt(ReadRegister(DIG_TRG_SYNC_CNT, reg, allPins));
      IntM1D expTrgSyncCnt(numAllPins, 0);
      VERBOSE_CHECK(checkEqual(allPins, expTrgSyncCnt, actTrgSyncCnt));

      // Send GENERATE_TRIGGER a start on the connect line should occur.
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, connectPins, 1));

      // Verify DIG_CAPTURE_CNT is the same for all pins
      IntM1D actStartCapCnt1;
      VERBOSE(actStartCapCnt1 = (ReadRegister(DIG_CAPTURE_CNT, reg, allPins)));
      IntM1D expStartCapCnt1(numAllPins, isSimMode ? 0 : points);
      VERBOSE_CHECK(checkEqual(allPins, expStartCapCnt1, actStartCapCnt1));

      // Verify DIG_TRG_CPU_CNT is the same for all pins
      IntM1D actTrgCpuCnt1;
      VERBOSE(actTrgCpuCnt1 = (ReadRegister(DIG_TRG_CPU_CNT, reg, allPins)));
      IntM1D expTrgCpuCnt1(numAllPins, isSimMode ? 0 : 1);
      VERBOSE_CHECK(checkEqual(allPins, expTrgCpuCnt1, actTrgCpuCnt1));

      // Verify DIG_TRG_SYNC_CNT
      IntM1D actTrgSyncCnt1;
      VERBOSE(actTrgSyncCnt1 = (ReadRegister(DIG_TRG_SYNC_CNT, reg, allPins)));
      IntM1D expTrgSyncCnt1(numAllPins, 0);
      VERBOSE_CHECK(checkEqual(allPins, expTrgSyncCnt1, actTrgSyncCnt1));

      // Disconnect Trigger and Syncref
      VERBOSE(DisconnectTrigger(connectPins, DSP_TRIGGER_START));
    }
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
TEST(RegisterAccess)
{
  PrintTestName();

  PinML pinML(Dig_EvenA);
  int numPins(pinML.GetNumPins());

  unsigned DIGHB_INVALID_ADDR(0x101);
  {
    subTestHeader("RegisterAccess Read test");
    const bool isComplex(false);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    unsigned utpAverages(21);
    unsigned loopCount(7);
    unsigned points(ComputeCaptureSize(isComplex, 1024));
    StringS waveNameS("RegisterAccess");
    UnsignedM pointsM(points);
    UnsignedM decimationRatioM(1);
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(loopCount);
    FloatM sampleRateM(WDSP_DIG_SAMPLE_RATE_DEF);

    // DefineWaveform
    DefineWaveform defineWaveform (waveNameS, pinML, pointsM, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

    // Prepare performs the validation
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Capture
    BoolM1D actWaitValM1D(numPins);
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));

    // Verify the property can be called without error.
    UTL_DSP_REGISTER_STRUCT st1(UTL_DSP_REGISTER_READ_TASK, DIGHB_DSP_DBG_LOOP_CNT, 3); // set value to some value other than 0.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pinML, st1));

    // DIG_NUM_LOOPS_ACT is read only.  In sim the value will be 0;
    VERBOSE_CHECK(0 == st1.Value);

    // Verify the property can be called without error.
    UTL_DSP_REGISTER_STRUCT st2(UTL_DSP_REGISTER_READ_TASK, DIGHB_STAT, 3); // set value to some value other than 0.
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pinML, st2));

    // DIG_STATUS is read only.  In sim the value will be 0;
    VERBOSE_CHECK(0 == st2.Value);
  }

  {
    subTestHeader("RegisterAccess Negative Tests should cause errors");
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pinML, UTL_DSP_REGISTER_STRUCT(UTL_DSP_REGISTER_WRITE_TASK, DIGHB_STAT, 3)));  // invalid task
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_REGISTER, pinML, UTL_DSP_REGISTER_STRUCT(UTL_DSP_REGISTER_READ_TASK, DIGHB_INVALID_ADDR, 3)));  // invalid address
  }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
TEST(TriggerDelay)
{
  PrintTestName();

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins = pinML.GetNumPins();

  subTestHeader("TriggerDelay different delay per pin");

  // Create a waveform to set converterRate and Decimation thru PREPARE Property.
  StringS wave("TriggerDelay" + pinML.GetName());
  double converterRate(2.0e9);
  unsigned points(1024);
  unsigned fpgaDiv(8);

  // DefineWaveform
  DefineWaveform waveform(wave, pinML, points, converterRate);

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  FloatM1D expDelayM1D(numPins, 1);
  UnsignedM1D expTrigPosValM1D(numPins, 1);
  UnsignedM1D expTrigNegValM1D(numPins, 1);

  utl_IPinML iPins = UTL_GetInternalPinML (pinML);
  utl_IPinMLIter piter;
  unsigned cnt(0);
  for (piter = iPins.Begin(); !piter.End(); ++piter) {
    if (cnt < 4) {
      double delay(MIN_TRIGGER_DELAY + (cnt * 2.0e-6));
      expDelayM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = delay;
      expTrigPosValM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = 0;
      expTrigNegValM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = (-1.0 * delay * (converterRate / fpgaDiv));

    }
    else {
      double delay(MAX_TRIGGER_DELAY - ((cnt-4) * 100.0e-6));
      expDelayM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = delay;
      expTrigNegValM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = 0;
      expTrigPosValM1D[(*piter).GetSite()][(*piter).GetPinIndex()] = (delay * (converterRate / fpgaDiv));
    }
    ++cnt;
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, expDelayM1D));

  // Validate cache and register reads.
  VERBOSE_CHECK(checkClose(pinML, expDelayM1D, GetPropVal<FloatM1D>(pinML, UTL_DSP_PR_TRIGGER_DELAY), 0.0));

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  utl_IRUnsignedM1DIter i_posVal(expTrigPosValM1D, piter);
  utl_IRUnsignedM1DIter i_negVal(expTrigNegValM1D, piter);
  for (piter = iPins.Begin(); !piter.End(); ++piter) {
    const utl_PinSRec& pin = *piter;
    reg.setResource(pin.GetTesterBusResourceItem());

    unsigned actPosVal(reg.read(DIG_TRG_POS_DEL));
    unsigned expPosVal(*i_posVal);
    VERBOSE_CHECK(expPosVal == actPosVal);
    if (expPosVal != actPosVal) {
      std::cout << pin.GetPinName() << " expPosVal:" << expPosVal << " actPosVal:" << actPosVal << std::endl;
    }

    unsigned actNegVal(reg.read(DIG_TRG_NEG_DEL));
    unsigned expNegVal(*i_negVal);
    VERBOSE_CHECK(expNegVal == actNegVal);
    if (expNegVal != actNegVal) {
      std::cout << pin.GetPinName() << " expNegVal:" << expNegVal << " actNegVal:" << actNegVal << std::endl;
    }
  }

  subTestHeader("TriggerDelay Check after INITIALIZE");

  // INITIALIZE for all pins like at the end of the test.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE_CHECK(checkClose(pinML, WDSP_DIG_TRIGGER_DELAY_DEF, GetPropVal<FloatM1D>(pinML, UTL_DSP_PR_TRIGGER_DELAY), 0.0));
  for (piter = iPins.Begin(); !piter.End(); ++piter) {
    const utl_PinSRec& pin = *piter;
    reg.setResource(pin.GetTesterBusResourceItem());

    unsigned actPosVal(reg.read(DIG_TRG_POS_DEL));
    unsigned expPosVal(0);
    VERBOSE_CHECK(expPosVal == actPosVal);
    if (expPosVal != actPosVal) {
      std::cout << pin.GetPinName() << " expPosVal:" << expPosVal << " actPosVal:" << actPosVal << std::endl;
    }

    unsigned actNegVal(reg.read(DIG_TRG_NEG_DEL));
    unsigned expNegVal(0);
    VERBOSE_CHECK(expNegVal == actNegVal);
    if (expNegVal != actNegVal) {
      std::cout << pin.GetPinName() << " expNegVal:" << expNegVal << " actNegVal:" << actNegVal << std::endl;
    }
  }

  subTestHeader("TriggerDelay Prepare after Delay");

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, expDelayM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));
  for (piter = iPins.Begin(); !piter.End(); ++piter) {
    const utl_PinSRec& pin = *piter;
    reg.setResource(pin.GetTesterBusResourceItem());

    unsigned actPosVal(reg.read(DIG_TRG_POS_DEL));
    unsigned expPosVal(*i_posVal);
    VERBOSE_CHECK(expPosVal == actPosVal);
    if (expPosVal != actPosVal) {
      std::cout << pin.GetPinName() << " expPosVal:" << expPosVal << " actPosVal:" << actPosVal << std::endl;
    }

    unsigned actNegVal(reg.read(DIG_TRG_NEG_DEL));
    unsigned expNegVal(*i_negVal);
    VERBOSE_CHECK(expNegVal == actNegVal);
    if (expNegVal != actNegVal) {
      std::cout << pin.GetPinName() << " expNegVal:" << expNegVal << " actNegVal:" << actNegVal << std::endl;
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
TEST(PatgenMemory)
{
  PrintTestName();

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins = pinML.GetNumPins();

  subTestHeader("PatGen Real Ramp Load");
  {
    std::vector<double> ramp = { -1.0, -0.9, -0.7, -0.6, -0.5, -0.4, -0.3, -0.2, -0.1, 0.0,
                                 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0 };
    unsigned rampSize(ramp.size());

    std::vector<unsigned> decimations = { 1, 2, 6, 10 };
    unsigned numDecimations(decimations.size());

    FloatM2D rampDataM2D(numPins, rampSize);
    UnsignedM1D decimationM1D(numPins, 1);
    bool isComplex(false);

    const utl_IPinML ipinML = UTL_GetInternalPinML(pinML);
    utl_IPinMLIter pItr;
    unsigned cnt(0);
    for (pItr = ipinML.Begin(); !pItr.End(); ++pItr) {
      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());

      // fill different decimation per pin.
      decimationM1D[site][pinIndex] = decimations[cnt % numDecimations];

      // Fill in the M2D with ramp data, different ramp start per pin.
      for (int idx(0); idx < rampSize; ++idx) {
        rampDataM2D[site][pinIndex][idx] = ramp[((idx + cnt) % rampSize)];
      }
      cnt++;
    }

    // Load the patgen memory.
    LoadPatgenMemory loadPatgenMemory(pinML, rampDataM2D, decimationM1D, isComplex);

    // Read the patgen memory per pin
    // pItr = ipinML.Begin();
    utl_IRUnsignedM1DIter decItr(decimationM1D, pItr);
    for(pItr = ipinML.Begin(); !pItr.End(); ++pItr) {
      const utl_PinSRec& pinSrec = *pItr;
      ReadPatgenMemory readPatgenMemory(pinSrec, rampSize, *decItr, isComplex);

      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());
      FloatS1D &resultS1D(readPatgenMemory.GetDataS1D());
      unsigned totalSamples(readPatgenMemory.GetTotalSamples());
      double tolerance(DIG_MEMDAT_VAL_LSB);
      for (unsigned ii(0), rampIdx(0); ii < totalSamples; ++ii, ++rampIdx) {

        // wrap waveform for comparison
        if (ii % (rampSize) == 0) {
          rampIdx = 0;
        }
        double expData(rampDataM2D[site][pinIndex][rampIdx]);
        double actData (resultS1D[ii]);
        CHECK(std::abs(expData - actData) <= tolerance);
        if (std::abs(expData - actData) > tolerance) {
          std::cout <<pinSrec.GetTesterBusResourceItem()
                    << " decimation:" << *decItr
                    << " totalSamples:" << totalSamples
                    << " waveform Samples:" <<  rampSize
                    << " ii:" << ii
                    << " rampIdx:" << rampIdx
                    << " expData:" << expData
                    << " actData:" << actData
                    << " tolerance:" << tolerance
                    << std::endl;
        }
      }
    }
  }

  subTestHeader("PatGen Complex Ramp Load");
  {
    std::vector<double> ramp = { -1.0, -1.0, -0.9, -0.9, -0.8, -0.8, -0.7, -0.7, -0.6, -0.6, -0.5, -0.5,
                                 -0.4, -0.4, -0.3, -0.3, -0.2, -0.2, -0.1, -0.1,  0.0,  0.0,
                                  0.1,  0.1,  0.2,  0.2,  0.3,  0.3,  0.4,  0.4,  0.5,  0.5,
                                  0.6,  0.6,  0.7,  0.7,  0.8,  0.8,  0.9,  0.9,  1.0,  1.0 };
    unsigned rampSize(ramp.size());

    std::vector<unsigned> decimations = { 2, 6, 10 };
    unsigned numDecimations(decimations.size());

    FloatM2D rampDataM2D(numPins, rampSize);
    UnsignedM1D decimationM1D(numPins, 1);
    bool isComplex(true);

    const utl_IPinML ipinML = UTL_GetInternalPinML(pinML);
    utl_IPinMLIter pItr;
    unsigned cnt(0);
    for (pItr = ipinML.Begin(); !pItr.End(); ++pItr) {
      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());

      // fill different decimation per pin.
      decimationM1D[site][pinIndex] = decimations[cnt % numDecimations];

      // Fill in the M2D with ramp data, different ramp start per pin.
      for (int idx(0); idx < rampSize; ++idx) {
        rampDataM2D[site][pinIndex][idx] = ramp[(idx + cnt) % rampSize];
      }
      cnt++;
    }

    // Load the patgen memory.
    LoadPatgenMemory loadPatgenMemory(pinML, rampDataM2D, decimationM1D, isComplex);

    // Read the patgen memory per pin
    // pItr = ipinML.Begin();
    utl_IRUnsignedM1DIter decItr(decimationM1D, pItr);
    for(pItr = ipinML.Begin(); !pItr.End(); ++pItr) {
      const utl_PinSRec& pinSrec = *pItr;
      ReadPatgenMemory readPatgenMemory(pinSrec, rampSize, *decItr, isComplex);

      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());
      FloatS1D &resultS1D(readPatgenMemory.GetDataS1D());
      unsigned totalSamples(readPatgenMemory.GetTotalSamples());
      double tolerance(DIG_MEMDAT_VAL_LSB);
      for (unsigned ii(0), rampIdx(0); ii < totalSamples; ++ii, ++rampIdx) {

        // wrap waveform for comparison
        if (ii % (rampSize) == 0) {
          rampIdx = 0;
        }
        double expData(rampDataM2D[site][pinIndex][rampIdx]);
        double actData (resultS1D[ii]);
        CHECK(std::abs(expData - actData) <= tolerance);
        if (std::abs(expData - actData) > tolerance) {
          std::cout <<pinSrec.GetTesterBusResourceItem()
                    << " decimation:" << *decItr
                    << " totalSamples:" << totalSamples
                    << " waveform Samples:" <<  rampSize
                    << " ii:" << ii
                    << " rampIdx:" << rampIdx
                    << " expData:" << expData
                    << " actData:" << actData
                    << " tolerance:" << tolerance
                    << std::endl;
        }
      }
    }
  }

  subTestHeader("PatGen Max Memory Load");
  {
    unsigned rampSize(SEG1::SAIL::SAIL_PATGEN_P_ADR + 1);  // 8192 samples
    double rampLSB(2.0 / rampSize);

    FloatM2D rampDataM2D(numPins, rampSize);
    UnsignedM1D decimationM1D(numPins, 1);
    bool isComplex(false);

    const utl_IPinML ipinML = UTL_GetInternalPinML(pinML);
    utl_IPinMLIter pItr;
    unsigned cnt(0);
    for (pItr = ipinML.Begin(); !pItr.End(); ++pItr) {
      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());

      // Fill in the M2D with ramp data -1.0 to 1.0 in 8192 steps..
      for (int idx(0); idx < rampSize; ++idx) {
        // double rampVal((static_cast<double>(idx) - (rampSize / 2)) / (rampSize / 2));
        double rampVal((static_cast<double>(idx) - (rampSize / 2)) * rampLSB);
        rampDataM2D[site][pinIndex][idx] = rampVal;
      }
      cnt++;
    }

    // Load the patgen memory.
    LoadPatgenMemory loadPatgenMemory(pinML, rampDataM2D, decimationM1D, isComplex);

    // Read the patgen memory per pin
    // pItr = ipinML.Begin();
    utl_IRUnsignedM1DIter decItr(decimationM1D, pItr);
    for(pItr = ipinML.Begin(); !pItr.End(); ++pItr) {
      const utl_PinSRec& pinSrec = *pItr;
      ReadPatgenMemory readPatgenMemory(pinSrec, rampSize, *decItr, isComplex);

      SITE site((*pItr).GetSite());
      int pinIndex((*pItr).GetPinIndex());
      FloatS1D &resultS1D(readPatgenMemory.GetDataS1D());
      unsigned totalSamples(readPatgenMemory.GetTotalSamples());
      double tolerance(DIG_MEMDAT_VAL_LSB);
      for (unsigned ii(0), rampIdx(0); ii < totalSamples; ++ii, ++rampIdx) {

        // wrap waveform for comparison
        if (ii % (rampSize) == 0) {
          rampIdx = 0;
        }
        double expData(rampDataM2D[site][pinIndex][rampIdx]);
        double actData (resultS1D[ii]);
        CHECK(std::abs(expData - actData) <= tolerance);
        if (std::abs(expData - actData) > tolerance) {
          std::cout <<pinSrec.GetTesterBusResourceItem()
                    << " decimation:" << *decItr
                    << " totalSamples:" << totalSamples
                    << " waveform Samples:" <<  rampSize
                    << " ii:" << ii
                    << " rampIdx:" << rampIdx
                    << " expData:" << expData
                    << " actData:" << actData
                    << " tolerance:" << tolerance
                    << std::endl;
        }
      }
    }
  }
}

//------------------------------------------------------------------------------
// Power Measurements started by CPU-Immediate and Syncbus Triggers
// The purpose of this test is to verify no errors or exceptions are thrown in
// the normal flow of setting up and executinging Power Measurements using
// Syncbus triggers or CPU starts.
//------------------------------------------------------------------------------
TEST(PowerMeasurements)
{
  PrintTestName();

  std::vector<PowerMeasurementStruct> powerMeasurementStruct = {
    // AdcDecimation   FpgaDecimation  PowerDecimation
    // -------------   --------------  ---------------
    {             1,                0,               0 },
    {            10,                0,               0 },
    {            10,                1,               0 },
    {            10,                7,               0 },
    {            10,                8,               0 },
    {            10,                9,               0 },
  };

  //--------------------------------------------------------------------------
  // Test constants and variables

  StringS syncTableName("SyncTableNotShared");
  StringS syncRefName  ("SyncRowNotSharedAPins");

  PinML sourcePin       = "SysTrigOutNotShared";
  PinML destinationPins = "Dig_OddA + Dig_EvenA";
  int numDestPins(destinationPins.GetNumPins()); // 2 pins

  const BoolM1D timedOutFalse(numDestPins, false);
  BoolM1D actWaitValM1D(numDestPins, false);

  utl_IPinML iPins = UTL_GetInternalPinML(destinationPins);
  Core::Resource wdspRsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, wdspRsrc);
  Core::Register &reg(hwc.getRegister());

  const unsigned loopCount(1);
  const unsigned utpAverages(1);
  const unsigned offset(0);
  UnsignedM offsetM(offset);

  //--------------------------------------------------------------------------
  // Test Initialization
  UnitTestSetupObjects syncTableNotShared(syncTableName);
  VERBOSE_CHECK(syncTableNotShared.Valid());

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  {
    subTestHeader("Power Measurement Triggered by Syncbus");
    //--------------------------------------------------------------------------
    // Connect syncbus triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin,syncRefName,SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger(destinationPins, syncRefName));

    //--------------------------------------------------------------------------
    // Subtest constants
    const bool isComplex(false);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

    const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 0x10000)); // 64k Samples
    const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

    // DefineWaveform
    StringS waveNameS("PowerMeasurementSyncbusTriggerStartTest");
    double converterRate(1.9e9);
    FloatM converterRateM(converterRate); // will be changed per test iteration
    UnsignedM utpAveragesM(utpAverages);
    UnsignedM loopCountM(loopCount);

    // Execute the tests
    for(auto test : powerMeasurementStruct) {

      if ( isDebug() ) {
        std::cout << std::endl;
        std::cout << "Adc Dec: " << test.AdcDecimation
                  << " Fpga Dec: " << test.FpgaDecimation
                  << " Pwr Dec: " << test.PowerDecimation
                  << std::endl;
      }

      unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
      UnsignedM decimationRatioM(decimation);

      DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

      // Load Patgen memory
      unsigned numOfSamplesPerPeriod(128);
      unsigned numOfPeriods(1);
      double minAmplitude(-1);
      double maxAmplitude(1);
      double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
      UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
      FloatM2D inputDataM2D(numDestPins, periodSize);

      //--------------------------------------------------------------------------
      // Generate the ramp waveform data and load to the Patgen
      GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
      LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

      //--------------------------------------------------------------------------
      // Enable Patgen or Fpga Ramp for larger decimations
      if (test.FpgaDecimation < 2)
        VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
      else {
        // Cannot use SailboatRampGenerator class the way it is
        // currently implemented in this scenario. Since the class is called in a
        // conditional statement, it will go out of scope at the end of the
        // else statement and will call the dtor to disable the Ramp almost
        // immediately
        for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);

          // SAMPLES_PER_CLK
          // Number of consecutive-in-time ramp samples each period of the datapath clock
          // This field is ignored and will always generate 8 samples per clock
          unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
          SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

          // INCREMENT
          // Increment value for successive samples of the test ramp.
          // This is an unsigned, positive value in the range 0 (flatline) to 15
          unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
          INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

          reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

          // TEST_RAMP
          // When this bit is written, the ramp generator will start at its maximum negative value
          // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
          reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
        }
      }

      //--------------------------------------------------------------------------
      // Program Power Decimation, Power Window, and Holdoff
      UnsignedS powerWindow(128);
      UnsignedS holdoff(0);
      UnsignedS powerDecimation(1 << test.PowerDecimation);
      VERBOSE(SetMeasureEnvelopePower(destinationPins, powerWindow, holdoff, powerDecimation));

      //--------------------------------------------------------------------------
      // Program and connect NCO if in Complex Mode. Since the Patgen is used
      // as the stimulus, the NCO has no affect
      FloatM1D Carrier(numDestPins, 100e6);
      FloatM1D IF     (numDestPins, 0.0);
      // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
            UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF)));

      double sampleRate(converterRate/decimation);
      const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize/loopCount, sampleRate/powerDecimation));

      // Set timeout
      double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      //------------------------------------------------------------------------
      // Select and Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2));

      //--------------------------------------------------------------------------
      // Start to arm the capture
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));

      //------------------------------------------------------------------------
      // Send loopCount triggers and wait expected time for each capture.
      for (int i(0); i < loopCount; ++i) {
        VERBOSE(SYS.GenerateTrigger(sourcePin));
        VERBOSE(TIME.Wait(1.25*expectedCaptureTime));
      }

      BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, destinationPins, UTL_GENERIC_STRUCT()));

      //--------------------------------------------------------------------------
      // Verify that DIG_TRG_SYNC_CNT indicates loop count triggers to both channels
      // Verify that DIG_NUM_LOOPS_ACT indicates loop count triggers to both channels
      // Verify that DIG_TRG_CPU_CNT  indicates 0 triggers to both channels
      // Verify that DIG_CAPTURE_CNT is at the expected count
      IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
      IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
      IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
      IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

      FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
      FloatM1D powerM1D(numDestPins, -1);

      for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
        ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          int pin_index(pinIndex);

          double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct, pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
          if ( isDebug() ) {
            std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower << std::endl;
          }
          VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
        }
      }

      // Turn Patgen off
      if (test.FpgaDecimation < 2)
        VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
      else {
        for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);
          // Stop the ramp generator
          reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
        }
      }
    }

    // Disconnect
    VERBOSE(DisconnectTrigger (destinationPins, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef(sourcePin));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
    VERBOSE(InitAtEndOfTestBlock());
  }

  {
    subTestHeader("Power Measurement Triggered by CPU Start");
    unsigned offset(0);
    UnsignedM offsetM(offset);
    using namespace LTXC::WDSP_DIG::SEG1::SAIL;

    bool isComplex(false);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    const unsigned samplesToCapture(ComputeCaptureSize(isComplex, 0x10000)); // 64k Samples
    const unsigned captureSize(samplesToCapture*utpAverages*loopCount);

    // DefineWaveform
    StringS waveNameS("PowerMeasurementCPUStartTest");
    double converterRate(1.9e9);
    FloatM converterRateM(converterRate); // will be changed per test iteration
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);

    // Execute the tests
    for(auto test : powerMeasurementStruct) {

      if ( isDebug() ) {
        std::cout << std::endl;
        std::cout << "Adc Dec: " << test.AdcDecimation
                  << " Fpga Dec: " << test.FpgaDecimation
                  << " Pwr Dec: " << test.PowerDecimation
                  << std::endl;
      }

      unsigned decimation(test.AdcDecimation * (1 << test.FpgaDecimation));
      UnsignedM decimationRatioM(decimation);

      DefineWaveform defineWaveform (waveNameS, destinationPins, captureSize, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal); // If decimation is not UTL_VOID, sampleRate is really Converter Rate
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

      // Load Patgen memory
      unsigned numOfSamplesPerPeriod(128);
      unsigned numOfPeriods(1);
      double minAmplitude(-1);
      double maxAmplitude(1);
      double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
      UnsignedM1D adcDec(numDestPins, test.AdcDecimation);
      FloatM2D inputDataM2D(numDestPins, periodSize);

      //--------------------------------------------------------------------------
      // Generate the ramp waveform data and load to the Patgen
      GenerateRampData(destinationPins, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
      LoadPatgenMemory loadPatgenMemory(destinationPins, inputDataM2D, adcDec, isComplex);

      //--------------------------------------------------------------------------
      // Enable Patgen or Fpga Ramp for larger decimations
      if (test.FpgaDecimation < 2)
        VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 1));
      else {
        // Cannot use SailboatRampGenerator class the way it is
        // currently implemented in this scenario. Since the class is called in a
        // conditional statement, it will go out of scope at the end of the
        // else statement and will call the dtor to disable the Ramp almost
        // immediately
        for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);

          // SAMPLES_PER_CLK
          // Number of consecutive-in-time ramp samples each period of the datapath clock
          // This field is ignored and will always generate 8 samples per clock
          unsigned SAMPLES_PER_CLK(0x8 << DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET); // 8 -> the largest possible period
          SAMPLES_PER_CLK |= DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_WE;

          // INCREMENT
          // Increment value for successive samples of the test ramp.
          // This is an unsigned, positive value in the range 0 (flatline) to 15
          unsigned INCREMENT(1 << DIG_TEST_RAMP_GEN_INCREMENT_OFFSET); // 1 -> smallest possible slope -> the largest possible period
          INCREMENT |= DIG_TEST_RAMP_GEN_INCREMENT_WE;

          reg.write(DIG_TEST_RAMP_GEN, SAMPLES_PER_CLK | INCREMENT);

          // TEST_RAMP
          // When this bit is written, the ramp generator will start at its maximum negative value
          // and count until it reaches it's maximum positive value, and then repeat that ramp indefinitely.
          reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_TEST_RAMP_EN);
        }
      }

      //--------------------------------------------------------------------------
      // Program Power Decimation, Power Window, and Holdoff
      UnsignedS powerWindow(128);
      UnsignedS holdoff(0);
      UnsignedS powerDecimation(1 << test.PowerDecimation);
      VERBOSE(SetMeasureEnvelopePower(destinationPins, powerWindow, holdoff, powerDecimation));

      //--------------------------------------------------------------------------
      // Program and connect NCO if in Complex Mode. Since the Patgen is used
      // as the stimulus, the NCO has no affect
      FloatM1D Carrier(numDestPins, 100e6);
      FloatM1D IF     (numDestPins, 0.0);
      // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, destinationPins,
            UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF )));

      double sampleRate(converterRate/decimation);
      const double expectedCaptureTime(GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate));

      // Set timeout
      double timeOutSec = 1.25*(expectedCaptureTime); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Prepare
      dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, destinationPins, StringM1D(numDestPins, waveNameS));
      dspPM->WriteProperty(UTL_DSP_PR_PREPARE, destinationPins, 2);

      // Start, Wait, and Stop
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numDestPins), expWaitValM1D(numDestPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, destinationPins, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, destinationPins, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(destinationPins, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  destinationPins, UTL_GENERIC_STRUCT()));

      //--------------------------------------------------------------------------
      // Verify that DIG_TRG_SYNC_CNT indicates 0 triggers to both channels
      // Verify that DIG_NUM_LOOPS_ACT indicates 1 loop for both channels
      // Verify that DIG_TRG_CPU_CNT  indicates 1 triggers to both channels
      // Verify that DIG_CAPTURE_CNT is at the expected count
      IntM1D trgSyncCnt    (ReadRegister(DIG_TRG_SYNC_CNT, reg, destinationPins));
      IntM1D numOfLoopsAct (ReadRegister(DIG_NUM_LOOPS_ACT,reg, destinationPins));
      IntM1D trgCpuCnt     (ReadRegister(DIG_TRG_CPU_CNT,  reg, destinationPins));
      IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT,  reg, destinationPins));

      FloatM2D dataM2DAct(numDestPins, captureSize, -999.0);
      FloatM1D powerM1D(numDestPins, -1);

      for (int pinIndex(0); pinIndex < numDestPins; ++pinIndex) {
        ReadRaw(destinationPins[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

        for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          int pin_index(pinIndex);

          double expectedPower = GetExpectedMeasuredPower(destinationPins[pin_index], dataM2DAct,  pin_index, site, complexOrReal, powerWindow, holdoff, powerDecimation);
          if ( isDebug() ) {
            std::cout << destinationPins[pin_index] << " Site " << site << " Expected Power: " << expectedPower << std::endl;
          }
          VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, destinationPins, powerM1D, UTL_VOID));
        }
      }

      // Turn Patgen off
      if (test.FpgaDecimation < 2)
        VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
      else {
        for (Core::SegmentRsrcIter segItr(wdspRsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(*segItr);
          // Stop the ramp generator
          reg.write(DIG_CONTROL, DIG_CONTROL_TEST_RAMP_EN_WE);
        }
      }
    }

    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, destinationPins, 1));
    VERBOSE(InitAtEndOfTestBlock());
  }
}

//------------------------------------------------------------------------------
// Set Envelope Trigger parameters by calling TRIGGER_CONNECT
// and validate registers are set correctly.
//------------------------------------------------------------------------------
TEST(EnvelopeTrigger)
{
  PrintTestName();

  struct EnvelopeTriggerTestStruct {
    DSP_TRIGGER_EVENT event;
    unsigned samples;
    double   thresholdDBm;
    unsigned decimation;
    unsigned powerRatio;
    double   converterRate;
    double   rfCalFactor;
    bool     filterTypeFreq;
    std::string comment;

    // Calculated values
    double   filterParam;
    unsigned powerLevel;

    EnvelopeTriggerTestStruct( DSP_TRIGGER_EVENT event, unsigned samples, double thresholdDBm,
                               unsigned decimation, unsigned powerRatio, double converterRate, double rfCalFactor,
                               bool filterTypeFreq, std::string comment) :
      event(event),samples(samples), thresholdDBm(thresholdDBm), decimation(decimation),
      powerRatio(powerRatio), converterRate(converterRate), rfCalFactor(rfCalFactor), filterTypeFreq(filterTypeFreq), comment(comment)
    {
      double sampleRate = converterRate / decimation;
      double tempFilterParam = ConvertEnvelopeTriggerSamplesToSecs(samples, sampleRate, powerRatio);
      filterParam = (filterTypeFreq ? (1 / tempFilterParam) : tempFilterParam);
      powerLevel = ConvertdBmToFwVal(thresholdDBm) ;
    }
  };

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  // The following parameters are not validated in this test
  unsigned points(1024);
  unsigned powerWindow(96);
  unsigned powerHold(16);

  {
    // Firmware imposes modulo 8 requirement for samples value.
    // If not mod8 the driver will determine the closest modulo 8 value
    std::vector<EnvelopeTriggerTestStruct> envelopeTriggerTestStruct = {
      //              event    samples      thresholdDBm     decimation  pwrRatio  converterRate    rfCalFactors    filterTypeFreq    comment
      {  DSP_TRIGGER_RISING,      0x08,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge min samples min thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_RISING,      0x08,  maxThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge min samples max thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_RISING,     0xFF8,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge max samples min thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_RISING,     0xFF8,  maxThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge max samples max thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_RISING,      0x08,  minThresholdDbm,           128,        2,         2.7e9,            0.0,            false,   "rising edge min samples min thresholdDBm pwrRatio 2" },
      {  DSP_TRIGGER_RISING,      0x08,  maxThresholdDbm,           128,        2,         2.7e9,            0.0,            false,   "rising edge min samples max thresholdDBm pwrRatio 2" },
      {  DSP_TRIGGER_RISING,     0xFF8,  minThresholdDbm,           128,        4,         2.7e9,            0.0,            false,   "rising edge max samples min thresholdDBm pwrRatio 4" },
      {  DSP_TRIGGER_RISING,     0xFF8,  maxThresholdDbm,           128,        4,         2.7e9,            0.0,            false,   "rising edge max samples max thresholdDBm pwrRatio 4" },
      {  DSP_TRIGGER_FALLING,     0x08,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "falling edge min samples min thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_FALLING,     0x08,  minThresholdDbm,           128,        1,         2.7e9,            0.0,             true,   "falling edge min samples min thresholdDBm pwrRatio 1 FilterTypeFreq" },
      {  DSP_TRIGGER_FALLING,     0x08,  maxThresholdDbm,           128,        1,         2.7e9,         1.0e-6,            false,   "falling edge min samples max thresholdDBm pwrRatio 1 calfactor" },
      {  DSP_TRIGGER_RISING,      0x01,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge 1 sample min thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_RISING,      0x07,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge 7 samples min thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_RISING,     0xFFF,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge 4095 samples min thresholdDBm pwrRatio 1" },
      {  DSP_TRIGGER_RISING,    0x1000,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "rising edge 4096 samples min thresholdDBm pwrRatio 1" },
    };

    for (auto test : envelopeTriggerTestStruct) {
      subTestHeader(test.comment);
#if KEEP
      std::cout << std::hex << std::setw(4)  << std::setfill('0') << "test.samples:0x" << test.samples << std::dec << "(" << test.samples << ")" << std::endl;
      std::cout << std::hex << std::setw(8)  << std::setfill('0') << " test.powerLevel:0x" << test.powerLevel << std::dec << std::endl;
      std::cout << " test.converterRate:" << test.converterRate << std::endl;
      std::cout << " test.thresholdDBm:" << test.thresholdDBm << std::endl;
      std::cout << " test.filterParam:" << test.filterParam << std::endl;
      std::cout << " test.filterTypeFreq:" << test.filterTypeFreq << std::endl;
      std::cout << " test.rfCalFactor:" << test.rfCalFactor << std::endl;
#endif

      DSPTriggerEventS eventS(test.event);
      FloatM converterRateM(test.converterRate);
      FloatM rfCalfactorM(test.rfCalFactor);
      BoolS  filterTypeFreqS(test.filterTypeFreq);
      FloatS triggerFilterS(test.filterParam);
      UnsignedM decimationM(test.decimation);

      FloatM thresholdLevelInDbmM(test.thresholdDBm);

      FloatM1D           rfCalfactorM1D(numPins, test.rfCalFactor);
      SetEnvelopeTriggerLevel(pinML, thresholdLevelInDbmM, triggerFilterS, eventS, rfCalfactorM, filterTypeFreqS);

      ConnectEnvelopeTrigger(pinML);

      BoolM1D actWaitValM1D(numPins);
      BoolM1D expWaitValM1D(numPins, false);
      StringS wave("EnvelopeTrigger" + pinML.GetName());
      DefineWaveform waveform(wave, pinML, points, converterRateM, decimationM);

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
      SetMeasureEnvelopePower(pinML, powerWindow, powerHold, test.powerRatio);
      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Get programmed registers
      IntM1D actTrgCtrlM1D(ReadRegister(DIG_PWR_TRG_CTL, reg, pinML));
      IntM1D actTrgLvl1M1D(ReadRegister(DIG_PWR_TRG_LVL1, reg, pinML));
      IntM1D actTrgLvl2M1D(ReadRegister(DIG_PWR_TRG_LVL2, reg, pinML));
      IntM1D actSailControlM1D(ReadRegister(SAIL_CONTROL, reg, pinML, SAIL_CONTROL_CH2_START_TRG | SAIL_CONTROL_CH1_START_TRG));
      IntM1D actDigDpathDelM1D(ReadRegister(DIG_DPATH_DEL, reg, pinML));

      // calculate expected register values
      unsigned expSamples(test.samples);
      { // Round the number of envelope trigger filter samples to the closest multiple of 8
        unsigned int envelopeTriggerFilterModulus(expSamples % 8);
        if ( (0 < envelopeTriggerFilterModulus) && (envelopeTriggerFilterModulus <= 3) ) {
          expSamples -= envelopeTriggerFilterModulus;
          if ( 0 == expSamples )
            expSamples = 8;
        } else if ( (4 <= envelopeTriggerFilterModulus) && (envelopeTriggerFilterModulus <= 7) ) {
          expSamples += (8 - envelopeTriggerFilterModulus);
        }
        if ( 4096 == expSamples )
          expSamples = 0;  // Firmware uses value of 0 to represent 4096 samples
      }
      int expTrgCtrl(test.event == DSP_TRIGGER_RISING ? DIG_PWR_TRG_CTL_RISE_OR_FALL : 0);
      expTrgCtrl |= ((expSamples << DIG_PWR_TRG_CTL_WINDOW2_OFFSET) & DIG_PWR_TRG_CTL_WINDOW2);
      expTrgCtrl |= ((expSamples << DIG_PWR_TRG_CTL_WINDOW1_OFFSET) & DIG_PWR_TRG_CTL_WINDOW1);
      double expTrgLvl = test.thresholdDBm - test.rfCalFactor;
      IntM1D expTrgCtrlM1D(numPins, expTrgCtrl);
      IntM1D expTrgLvlM1D(numPins, ConvertdBmToFwVal(expTrgLvl));
      IntM1D expSailControlM1D(numPins, 0);
      IntM1D expDigDpathDelM1D(numPins, 0);

      // Check
      VERBOSE_CHECK(checkEqual(pinML, expTrgCtrlM1D, actTrgCtrlM1D));
      VERBOSE_CHECK(checkEqual(pinML, expTrgLvlM1D, actTrgLvl1M1D));
      VERBOSE_CHECK(checkEqual(pinML, expTrgLvlM1D, actTrgLvl2M1D));
      VERBOSE_CHECK(checkEqual(pinML, expSailControlM1D, actSailControlM1D));
      VERBOSE_CHECK(checkEqual(pinML, expDigDpathDelM1D, actDigDpathDelM1D));

      // Verify cache properties
      VERBOSE_CHECK(checkEqual(pinML, test.event,        GetPropVal<DSPTriggerEventM1D> (pinML, UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE)));
      VERBOSE_CHECK(checkEqual(pinML, CONNECT_ON,        GetPropVal<ConnectStateM1D>    (pinML, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));

      VERBOSE_CHECK(checkClose(pinML, (test.filterTypeFreq ? (1 / test.filterParam) : (test.filterParam)),  GetPropVal<FloatM1D>           (pinML, UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER), 0.0));
      VERBOSE_CHECK(checkClose(pinML, (test.thresholdDBm - test.rfCalFactor),                               GetPropVal<FloatM1D>           (pinML, UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD), 0.0));
    }
  }

  {
    // Get values outside of min/max and verify errors occur.
    std::vector<EnvelopeTriggerTestStruct> envelopeTriggerTestStruct = {
      //              event       samples       thresholdDBm     decimation  pwrRatio  converterRate    rfCalFactors    filterTypeFreq    comment
      {  DSP_TRIGGER_RISING,         4097,   minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "samples above max" }, // 4096 endcodes to 0.
      {  DSP_TRIGGER_RISING,            0,   minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "samples below min" }, // exceptioned below
      {  DSP_TRIGGER_RISING,           16,   maxThresholdDbm + 1e-12,   128,        1,         2.7e9,            0.0,            false,   "thresholdDBm above max" },
      {  DSP_TRIGGER_RISING,           16,   minThresholdDbm - 1e-12,   128,        1,         2.7e9,            0.0,            false,   "thresholdDBm below min" },
      {  DSP_TRIGGER_RISING,           16,   minThresholdDbm,           128,        6,         2.7e9,            0.0,            false,   "invalid power ratio of 6" },
      {  DSP_TRIGGER_RISING,           16,   minThresholdDbm,          2560,        4,         2.7e9,            0.0,            false,   "invalid decimation of 2560 power ratio of 4" },
      {  DSP_TRIGGER_RISING,           16,   minThresholdDbm,          6144,        2,         2.7e9,            0.0,            false,   "invalid decimation of 6144 power ratio of 2" },
      {  DSP_TRIGGER_RISING,           16,   minThresholdDbm,          6144,        4,         2.7e9,            0.0,            false,   "invalid decimation of 6144 power ratio of 4" }
    };

    for (auto test : envelopeTriggerTestStruct) {
      subTestHeader(test.comment);

      DSPTriggerEventS eventS(test.event);
      FloatM converterRateM(test.converterRate);
      FloatM rfCalfactorM(test.rfCalFactor);
      BoolS  filterTypeFreqS(test.filterTypeFreq);
      FloatS triggerFilterS(test.samples == 1 ? test.filterParam - 19.9e-14 : test.filterParam);  // min minus a little more.
      UnsignedM decimationM(test.decimation);
      FloatM thresholdLevelInDbmM(test.thresholdDBm);
      FloatM1D rfCalfactorM1D(numPins, test.rfCalFactor);

      SetEnvelopeTriggerLevel(pinML, thresholdLevelInDbmM, triggerFilterS, eventS, rfCalfactorM, filterTypeFreqS);
      ConnectEnvelopeTrigger(pinML);

      BoolM1D actWaitValM1D(numPins);
      BoolM1D expWaitValM1D(numPins, false);
      StringS wave("EnvelopeTrigger" + pinML.GetName());
      DefineWaveform waveform(wave, pinML, points, converterRateM, decimationM);

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
      SetMeasureEnvelopePower(pinML, powerWindow, powerHold, test.powerRatio);

      // Prepare should cause an error to occur
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      VERBOSE(InitAtEndOfTestBlock());
    }
  }

  {
    subTestHeader("Different pwrRatio per channel on same segment is not supported");
    std::vector<EnvelopeTriggerTestStruct> envelopeTriggerTestStruct = {
      //              event       samples      thresholdDBm     decimation  pwrRatio  converterRate    rfCalFactors    filterTypeFreq    comment
      {  DSP_TRIGGER_RISING,       0x1000,  minThresholdDbm,           128,        1,         2.7e9,            0.0,            false,   "comment not use" }
    };

    for (auto test : envelopeTriggerTestStruct) {

      // InitAtEndOfTestBlock at beginning of loop so the
      // last PREPARE keeps it's contents for the next subtest
      VERBOSE(InitAtEndOfTestBlock());

      DSPTriggerEventS eventS(test.event);
      FloatM thresholdLevelInDbmM(test.thresholdDBm);
      FloatM converterRateM(test.converterRate);
      FloatM rfCalfactorM(test.rfCalFactor);
      BoolS  filterTypeFreqS(test.filterTypeFreq);
      FloatS triggerFilterS(test.filterParam);
      UnsignedM decimationM(test.decimation);
      UnsignedM1D powerRatioM1D(numPins, test.powerRatio);
      powerRatioM1D[SITE_1][1] = 2;  // change a ratio for a channel.
      FloatM1D           rfCalfactorM1D(numPins, test.rfCalFactor);

      SetEnvelopeTriggerLevel(pinML, thresholdLevelInDbmM, triggerFilterS, eventS, rfCalfactorM, filterTypeFreqS);
      ConnectEnvelopeTrigger(pinML);

      BoolM1D actWaitValM1D(numPins);
      BoolM1D expWaitValM1D(numPins, false);
      StringS wave("EnvelopeTrigger" + pinML.GetName());
      DefineWaveform waveform(wave, pinML, points, converterRateM, decimationM);

      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));

      // Use the special SetMeasureEnvelopePower for negative testing of different powerRatios
      SetMeasureEnvelopePower(pinML, powerWindow, powerHold, powerRatioM1D);

      // Prepare should cause an error to occur
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));
    }
  }

  // Validate Disconnect resets TRIGGER_CONNECT
  {
    subTestHeader("Disconnect clears envelope triggers");
    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
    VERBOSE_CHECK(checkEqual(pinML, DIG_CONTROL_START_MODE, actDigCtlM1D));
    VERBOSE_CHECK(checkEqual(pinML, CONNECT_ON,       GetPropVal<ConnectStateM1D>    (pinML, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  }

  {
    VERBOSE(DisconnectTrigger(pinML, DSP_TRIGGER_ENVELOPE_DETECTOR));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, pinML,  BoolM1D(numPins, false)));

    // do Init before SELECTED_PATTERN_NAME
    VERBOSE(InitAtEndOfTestBlock());

    double sampleRate(2.0e9);
    FloatM converterRateM(sampleRate); // with decimation=1 sampleRate=converterRate
    UnsignedM decimationM(1);
    StringS wave("EnvelopeTrigger" + pinML.GetName());
    DefineWaveform waveform(wave, pinML, points, converterRateM, decimationM);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
    VERBOSE_CHECK(checkEqual(pinML, 0, actDigCtlM1D));
    VERBOSE_CHECK(checkEqual(pinML, CONNECT_OFF,  GetPropVal<ConnectStateM1D>(pinML, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));

    // Verify DPATH_DELAY is set correctly
    bool isComplex (false);
    wdspCaptureType captureType(isComplex ? wdsp_complex : wdsp_real);
    Clk_Subsystem_Info csi;
    GetClkSubsystemInfo(captureType,sampleRate, csi);

    IntM1D actDigDpathDelM1D(ReadRegister(DIG_DPATH_DEL, reg, pinML));
    IntM1D expDigDpathDelM1D(numPins, csi.sail.Datapath_Delay);
    VERBOSE_CHECK(checkEqual(pinML, expDigDpathDelM1D, actDigDpathDelM1D));
  }

  // Validate INITIALIZE resets TRIGGER_CONNECT
  // DIG_DPATH_DEL is initialized in support layer and is verified
  // back to default state in the HardwareInitializeAfterPrepare test.
  {
    subTestHeader("INITIALIZE clears envelope triggers");
    ConnectEnvelopeTrigger(pinML);
    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
    VERBOSE_CHECK(checkEqual(pinML, DIG_CONTROL_START_MODE, actDigCtlM1D));
    VERBOSE_CHECK(checkEqual(pinML, CONNECT_ON,       GetPropVal<ConnectStateM1D>    (pinML, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  }

  {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
    VERBOSE_CHECK(checkEqual(pinML, 0, actDigCtlM1D));
    VERBOSE_CHECK(checkEqual(pinML, CONNECT_OFF,  GetPropVal<ConnectStateM1D>(pinML, UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE)));
  }
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Envelope Power
//------------------------------------------------------------------------------
TEST(EnvelopePower)
{
  PrintTestName();

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins = pinML.GetNumPins();
  unsigned int PowerWindow = 104;
  unsigned int PowerHold = 8;
  unsigned int PowerRatio = 1;
  unsigned int samples = 1024;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  BoolM1D actWaitValM1D(numPins);
  BoolM1D expWaitValM1D(numPins, false);
  StringS wave("__RF32_" + pinML.GetName());
  DefineWaveform waveform(wave, pinML, samples, WDSP_DIG_SAMPLE_RATE_MIN+3); // Set Sample Rate to non-default value

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
  SetMeasureEnvelopePower(pinML, PowerWindow, PowerHold, PowerRatio);

  // UTL_DSP_PR_ENVELOPE_POWER_SET is set true by SetMeasureEnvelopePower
 VERBOSE_CHECK(checkEqual(allDigPins, true,        GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  VERBOSE_CHECK(checkClose(pinML, WDSP_DIG_CONVERTER_RATE_MIN+3, GetPropVal<FloatM1D>(allDigPins, UTL_DSP_PR_CONVERTER_RATE), 1e-12));
  VERBOSE_CHECK(checkEqual(allDigPins, PowerHold,   GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, PowerRatio,  GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, PowerWindow, GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));

  // UTL_DSP_PR_ENVELOPE_POWER_SET is set false after Prepare.
  VERBOSE_CHECK(checkEqual(allDigPins, false,        GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));

  // Confirm DIG_CONTROL.PWR_DEL_COMP_EN is not active SPR181489
  {
    subTestHeader("PREPARE disables Power Delay Compensation SPR181489");
    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_PWR_DEL_COMP_EN));
    VERBOSE_CHECK(checkEqual(pinML, 0, actDigCtlM1D));
  }

  delayMgr->WaitForSystem();
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Init Clock Subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));

  // Confirm DIG_CONTROL.PWR_DEL_COMP_EN is inactive
  {
    subTestHeader("INITIALIZE disables Power Delay Compensation");
    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_PWR_DEL_COMP_EN));
    VERBOSE_CHECK(checkEqual(pinML, 0, actDigCtlM1D));
  }

  // Select and Prepare without envelope power.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Confirm envelope power window size is num samples
  VERBOSE_CHECK(checkEqual(allDigPins, samples, GetPropVal<UnsignedM1D>(allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Envelope Power for Mod2 FW
//------------------------------------------------------------------------------
TEST(EnvelopePowerMod2)
{
  PrintTestName();

  if (false == isMod2) {
    std::cout << "Firmware is not mod 2. Skipping test." << std::endl;
    return;
  }

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins = pinML.GetNumPins();
  unsigned int PowerWindow = 104;
  unsigned int PowerHold = 8;
  unsigned int PowerRatio = 1;
  unsigned int samples = 1026; // is mod 2 and not mod 16

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  BoolM1D actWaitValM1D(numPins);
  BoolM1D expWaitValM1D(numPins, false);
  StringS wave("__RF32_" + pinML.GetName());
  DefineWaveform waveform(wave, pinML, samples, WDSP_DIG_SAMPLE_RATE_MIN+3); // Set Sample Rate to non-default value

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
  SetMeasureEnvelopePower(pinML, PowerWindow, PowerHold, PowerRatio);

  // UTL_DSP_PR_ENVELOPE_POWER_SET is set true by SetMeasureEnvelopePower
 VERBOSE_CHECK(checkEqual(allDigPins, true,        GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  VERBOSE_CHECK(checkClose(pinML, WDSP_DIG_CONVERTER_RATE_MIN+3, GetPropVal<FloatM1D>(allDigPins, UTL_DSP_PR_CONVERTER_RATE), 1e-12));
  VERBOSE_CHECK(checkEqual(allDigPins, PowerHold,   GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_HOLD)));
  VERBOSE_CHECK(checkEqual(allDigPins, PowerRatio,  GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_RATIO)));
  VERBOSE_CHECK(checkEqual(allDigPins, PowerWindow, GetPropVal<UnsignedM1D>          (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));

  // UTL_DSP_PR_ENVELOPE_POWER_SET is set false after Prepare.
  VERBOSE_CHECK(checkEqual(allDigPins, false,        GetPropVal<BoolM1D>              (allDigPins, UTL_DSP_PR_ENVELOPE_POWER_SET)));

  // Confirm DIG_CONTROL.PWR_DEL_COMP_EN is not active SPR181489
  {
    subTestHeader("PREPARE disables Power Delay Compensation SPR181489");
    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_PWR_DEL_COMP_EN));
    VERBOSE_CHECK(checkEqual(pinML, 0, actDigCtlM1D));
  }

  delayMgr->WaitForSystem();
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT,  pinML, actWaitValM1D));
  VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

  // Init Clock Subsystem
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));

  // Confirm DIG_CONTROL.PWR_DEL_COMP_EN is inactive
  {
    subTestHeader("INITIALIZE disables Power Delay Compensation");
    IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_PWR_DEL_COMP_EN));
    VERBOSE_CHECK(checkEqual(pinML, 0, actDigCtlM1D));
  }

  // Select and Prepare without envelope power.
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, wave)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Confirm envelope power window size is num samples
  VERBOSE_CHECK(checkEqual(allDigPins, samples, GetPropVal<UnsignedM1D>(allDigPins, UTL_DSP_PR_ENVELOPE_POWER_WINDOW)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Envelope Triggering and Power Measurement
// The purpose of this test to verify no errors or exceptions are thrown in
// the normal flow of setting up and executing Envelope Triggering.
//------------------------------------------------------------------------------
TEST(EnvelopeTriggering)
{
  PrintTestName();

  using namespace LTXC::WDSP_DIG::SEG1::SAIL;
  double convRate(1.9e9);
  const double MaxSample = (0x7fff * DIG_MEMDAT_VAL_LSB);
  const unsigned MaxFilterWin = 4096;
  const double MaxThreshold = (MaxSample * MaxSample) * MaxFilterWin - .0000006;
  const double MinThreshold = 0.0;
  // Can't test max Holdoff and PowerWindow in sim (requires 2^31 - 8 samples)
  // In sim, the sum of MaxHoldoff + MaxPowerWin must fit in the simulated capture memory depth (64K)
  const unsigned MaxHoldoff = (16 * 1024) - 8;
  const unsigned MaxPowerWin =(32 * 1024) - 8;
  const double timeToCaptureOneSample = 1.0 / convRate;
  double posDelaySec = 32 * timeToCaptureOneSample; // Add Trigger Delay to start capture 32 samples later
  double negDelaySec = -32 * timeToCaptureOneSample; // Add Trigger Delay to start capture 32 samples earlier

  std::vector<EnvelopeTriggerTestStruct> envelopeTriggerTestStructs = {
    // ADC Dec  Fpga Dec Stages  Power Dec Stages  Real/Complex     RISE/FALL                   Window    Threshold(W)  DIG_PWR_WINDOW      Holdoff    Expected Sample    Trigger Delay
    // -------  ---------------  ----------------  ------------     ------------------          ------     -----------  --------------      -------    ---------------    -------------
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.56690843,               0}, // Check RISE
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,            7.0,             8,           0,          0.06297599,               0}, // Check FALL
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           8,          0.56690843,               0}, // Check Holdoff
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,            7.0,            16,           0,          0.06297599,               0}, // Check DIG_PWR_WINDOW
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,   MaxPowerWin,  MaxHoldoff,          0.56690843,               0}, // Check Max DIG_PWR_WINDOW and Max Holdoff
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,   MinThreshold,             8,           0,                 0.0,               0}, // Check Min Threshold Rise
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,   MinThreshold,             8,           0,                 0.0,               0}, // Check Min Threshold Fall
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,  MaxFilterWin,   MaxThreshold,             8,           0,           MaxSample,               0}, // Check Max Threshold Rise
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING, MaxFilterWin,   MaxThreshold,             8,           0,           MaxSample,               0}, // Check Max Threshold Fall
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            8.3,             8,           0,          0.47242888,               0}, // Check Complex RISE
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_FALLING,            8,            6.5,             8,           0,          0.53540487,               0}, // Check Complex FALL
    // Check different Power Decimation Combinations
    {        1,               0,                1,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.85,           128,           0,          0.69289154,               0},
    {        1,               0,                2,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,           128,           0,          0.69289154,               0},
    {       10,               1,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.85,           128,           0,          0.60456050,               0},
    {       10,               1,                1,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.85,           128,           0,          0.61435100,               0},
    {       10,               1,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,           9.25,           128,           0,          0.47358100,               0},
    {       10,               1,                1,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,           9.25,           128,           0,          0.48237500,               0},
    // Check envelope triggering with pos and neg trigger delays
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.81887465,     posDelaySec}, // Pos Trigger Delay (32 samples)
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.31494221,     negDelaySec}, // Neg Trigger Delay (32 samples)
  };

  unsigned offset(0);
  UnsignedM offsetM(offset);

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  utl_IPinML iPins = UTL_GetInternalPinML(pinML);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(iPins.GetInternalTesterBusResourceId());
  Core::Register &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher push(hwc, wdspRsrc);

  // DefineWaveform
  StringS waveNameS("EnvelopeTriggeringTest");
  FloatM convRateM(convRate);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);

  // Execute the tests
  for(auto test : envelopeTriggerTestStructs) {

    if ( isDebug() ) {
      std::cout << std::endl;
      std::stringstream title;
      title << "AdcDec=" << test.AdcDec
        << " FpgaDecStages=" << test.FpgaDecStages
        << " PowerDecStages=" << test.PowerDecStages
        << " ComplexOrReal=" << test.ComplexOrReal
        << " RiseOrFall=" << test.RiseOrFall
        << " Window=" << test.Window
        << " Threshold=" << test.Threshold
        << " PowerWindow=" << test.PowerWindow
        << " Holdoff=" << test.Holdoff
        << " TriggerDelay=" << Cosmos::SecondsValue(test.TriggerDelay)
        << std::endl;
      std::cout << title.str();
    }

    // Load Patgen memory
    unsigned numOfSamplesPerPeriod(128);
    if (test.FpgaDecStages > 0)
      numOfSamplesPerPeriod = 1024;
    unsigned numOfPeriods(1);
    double minAmplitude(0);
    double maxAmplitude(1);
    //double Vpp = maxAmplitude - minAmplitude;
    bool isComplex(((test.ComplexOrReal) == UTL_COMPLEX) ? true : false);
    double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
    UnsignedM1D adcDec(numPins, test.AdcDec);
    const double defaultVal((test.Threshold == MinThreshold) ? MinThreshold : MaxSample);
    FloatM2D inputDataM2D(numPins, periodSize, defaultVal);

    //--------------------------------------------------------------------------
    // Generate the ramp waveform data and load to the Patgen
    if ((test.Threshold != MaxThreshold) && (test.Threshold != MinThreshold))
      GenerateRampData(pinML, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
    LoadPatgenMemory loadPatgenMemory(pinML, inputDataM2D, adcDec, isComplex);

    //--------------------------------------------------------------------------
    // Connect EnvelopeTrigger
    VERBOSE(ConnectEnvelopeTrigger(pinML));

    //--------------------------------------------------------------------------
    // Program Power Decimation, Power Window, and Holdoff
    UnsignedS powerDecimation(1 << test.PowerDecStages);
    VERBOSE(SetMeasureEnvelopePower(pinML, test.PowerWindow, test.Holdoff, powerDecimation));

    //--------------------------------------------------------------------------
    // Set Envelope Trigger
    unsigned decimation(test.AdcDec * pow(2, (test.FpgaDecStages)));
    double sampleRate(convRate / decimation);
    FloatS windowSizeSecs = ConvertEnvelopeTriggerSamplesToSecs(test.Window, sampleRate, powerDecimation);
    // std::cout << "Trigger Window Size: " << test.Window << " In Secs: " << windowSizeSecs << std::endl;
    FloatM thresholdBm = ConvertAccumatedPowerTodBm(test.Threshold);
    #if 0
    std::cout << "Trigger Threshold Power: " << test.Threshold
    << " In dBm: " << thresholdBm
    << " Expected Reg Val: 0x" << std::hex << ConvertdBmToFwVal(thresholdBm[SITE_1])
    << std::dec << std::endl;
    #endif
    BoolS filterParamHz(false); // If false, window size is programmed as secs as opposed to Hz
    VERBOSE(SetEnvelopeTriggerLevel(pinML, thresholdBm, windowSizeSecs, test.RiseOrFall, 0.0, filterParamHz));

    //--------------------------------------------------------------------------
    // Program and connect NCO if in Complex Mode. Since the Patgen is used
    // as the stimulus, the NCO has no affect
    FloatM1D Carrier(numPins, 100e6);
    FloatM1D IF     (numPins, 0.0);
    // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,
          UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF)));

    //--------------------------------------------------------------------------
    // Set timeout, the power measurement may take longer than the data capture to complete
    // Capture at least 3 full periods plus the Power window and holdoff.
    unsigned samplesToCapture = ((test.PowerWindow + test.Holdoff) + (numOfSamplesPerPeriod * 3));
    unsigned captureSize(ComputeCaptureSize(isComplex, samplesToCapture));
    unsigned maxSamples(isComplex ? (0x10000/2) : (0x10000));
    if (captureSize > maxSamples)
      captureSize = maxSamples;
    // Added numOfSamplesPerPeriod to capture size for timeout
    // calculation since the start is waiting
    // on a power trigger and will not start immediately.
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize+numOfSamplesPerPeriod, sampleRate/powerDecimation);
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

    //--------------------------------------------------------------------------
    // Define waveform
    UnsignedM decimationRatioM(decimation);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, convRateM, decimationRatioM, utpAveragesM, loopCountM, test.ComplexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    //--------------------------------------------------------------------------
    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    //--------------------------------------------------------------------------
    // Confirm DIG_CONTROL.PWR_DEL_COMP_EN is active SPR181489
    {
      subTestHeader("PREPARE enables Power Delay Compensation SPR181489");
      IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_PWR_DEL_COMP_EN));
      VERBOSE_CHECK(checkEqual(pinML, DIG_CONTROL_PWR_DEL_COMP_EN, actDigCtlM1D));
    }

    //------------------------------------------------------------------------
    // Set the trigger delay
    FloatM1D triggerDelayM1D(numPins, test.TriggerDelay);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, triggerDelayM1D));

    //--------------------------------------------------------------------------
    // Arm, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);

    // Enable Patgen and Arm capture at the same time
    for (Core::SegmentRsrcIter i_seg(wdspRsrc); !i_seg.atEnd(); ++i_seg) {
      reg.setResource(*i_seg);
      reg.write(DIG_CONTROL, DIG_CONTROL_PATGEN_EN_WE | DIG_CONTROL_PATGEN_EN | DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM);
    }

    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

    // Verify that DIG_CAPTURE_CNT is at the expected count
    IntM1D trgPwrCnt     (ReadRegister(DIG_TRG_PWR_CNT, reg, pinML));
    IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT, reg, pinML));

    //--------------------------------------------------------------------------
    // Process data
    FloatM2D dataM2DAct(numPins, captureSize, -999.0);
    FloatM1D powerM1D(numPins, -1);

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      ReadRaw(pinML[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        int pin_index(pinIndex);

        // TODO : the scenario of MaxHoldoff + MaxPowerWin is resulting in expectedPower of 0. This is suspicious and needs to be investigated.
        double expectedPower = GetExpectedMeasuredPower(pinML[pin_index], dataM2DAct, pin_index, site, test.ComplexOrReal, test.PowerWindow, test.Holdoff, powerDecimation);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, pinML, powerM1D, UTL_VOID));
        if ((test.PowerDecStages == 0) && isDebug())
          std::cout << pinML[pin_index] << " Site " << site << " Expected Power: " << expectedPower << std::endl;
      }
    }

    //--------------------------------------------------------------------------
    // Disconnect Trigger and Turn Patgen Off
    VERBOSE(DisconnectTrigger(pinML, DSP_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
  }

  // Verify Initialize() Property is correctly putting the
  // DIG_CONTROL_START_MODE back to its init state
  // Connect EnvelopeTrigger since DisconnectTrigger() will unset the bit
  VERBOSE(ConnectEnvelopeTrigger(pinML));
  IntM1D startModeBeforeInitialize(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
  VERBOSE_CHECK(checkEqual(pinML, DIG_CONTROL_START_MODE, startModeBeforeInitialize));
  // Put back to initial state
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  IntM1D startModeAfterInitialize(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
  VERBOSE_CHECK(checkEqual(pinML, 0, startModeAfterInitialize));

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Envelope Triggering and Power Measurement for Mod2 FW
// The purpose of this test to verify no errors or exceptions are thrown in
// the normal flow of setting up and executing Envelope Triggering.
//------------------------------------------------------------------------------
TEST(EnvelopeTriggeringMod2)
{
  PrintTestName();

  if (false == isMod2) {
    std::cout << "Firmware is not mod 2. Skipping test." << std::endl;
    return;
  }

  using namespace LTXC::WDSP_DIG::SEG1::SAIL;
  double convRate(1.9e9);
  const double MaxSample = (0x7fff * DIG_MEMDAT_VAL_LSB);
  const unsigned MaxFilterWin = 4096;
  const double MaxThreshold = (MaxSample * MaxSample) * MaxFilterWin - .0000006;
  const double MinThreshold = 0.0;
  // Can't test max Holdoff and PowerWindow in sim (requires 2^31 - 8 samples)
  // In sim, the sum of MaxHoldoff + MaxPowerWin must fit in the simulated capture memory depth (64K)
  const unsigned MaxHoldoff = (16 * 1024) - 8;
  const unsigned MaxPowerWin =(32 * 1024) - 8;
  const double timeToCaptureOneSample = 1.0 / convRate;
  double posDelaySec = 32 * timeToCaptureOneSample; // Add Trigger Delay to start capture 32 samples later
  double negDelaySec = -32 * timeToCaptureOneSample; // Add Trigger Delay to start capture 32 samples earlier

  std::vector<EnvelopeTriggerTestStruct> envelopeTriggerTestStructs = {
    // ADC Dec  Fpga Dec Stages  Power Dec Stages  Real/Complex     RISE/FALL                   Window    Threshold(W)  DIG_PWR_WINDOW      Holdoff    Expected Sample    Trigger Delay
    // -------  ---------------  ----------------  ------------     ------------------          ------     -----------  --------------      -------    ---------------    -------------
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.56690843,               0}, // Check RISE
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,            7.0,             8,           0,          0.06297599,               0}, // Check FALL
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           8,          0.56690843,               0}, // Check Holdoff
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,            7.0,            16,           0,          0.06297599,               0}, // Check DIG_PWR_WINDOW
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,   MaxPowerWin,  MaxHoldoff,          0.56690843,               0}, // Check Max DIG_PWR_WINDOW and Max Holdoff
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,   MinThreshold,             8,           0,                 0.0,               0}, // Check Min Threshold Rise
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING,            8,   MinThreshold,             8,           0,                 0.0,               0}, // Check Min Threshold Fall
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,  MaxFilterWin,   MaxThreshold,             8,           0,           MaxSample,               0}, // Check Max Threshold Rise
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_FALLING, MaxFilterWin,   MaxThreshold,             8,           0,           MaxSample,               0}, // Check Max Threshold Fall
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            8.3,             8,           0,          0.47242888,               0}, // Check Complex RISE
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_FALLING,            8,            6.5,             8,           0,          0.53540487,               0}, // Check Complex FALL
    // Check different Power Decimation Combinations
    {        1,               0,                1,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.85,           128,           0,          0.69289154,               0},
    {        1,               0,                2,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,           128,           0,          0.69289154,               0},
    {       10,               1,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.85,           128,           0,          0.60456050,               0},
    {       10,               1,                1,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.85,           128,           0,          0.61435100,               0},
    {       10,               1,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,           9.25,           128,           0,          0.47358100,               0},
    {       10,               1,                1,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,           9.25,           128,           0,          0.48237500,               0},
    // Check envelope triggering with pos and neg trigger delays
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.81887465,     posDelaySec}, // Pos Trigger Delay (32 samples)
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,             8,           0,          0.31494221,     negDelaySec}, // Neg Trigger Delay (32 samples)
    // Check envelope triggering with Mod2 values
    {        1,               0,                0,     UTL_REAL,    DSP_TRIGGER_RISING,             8,           2.25,            10,           2,          0.56690843,               0}, // Check Holdoff Mod 2 Real
    {        2,               0,                0,  UTL_COMPLEX,    DSP_TRIGGER_RISING,             8,            8.3,             1,           9,          0.47242888,               0}, // Check Holdoff Mod 1 Complex
  };

  unsigned offset(0);
  UnsignedM offsetM(offset);

  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  utl_IPinML iPins = UTL_GetInternalPinML(pinML);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource wdspRsrc(iPins.GetInternalTesterBusResourceId());
  Core::Register &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher push(hwc, wdspRsrc);

  // DefineWaveform
  StringS waveNameS("EnvelopeTriggeringTest");
  FloatM convRateM(convRate);
  unsigned utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  UnsignedM loopCountM(1);

  // Execute the tests
  for(auto test : envelopeTriggerTestStructs) {

    if ( isDebug() ) {
      std::cout << std::endl;
      std::stringstream title;
      title << "AdcDec=" << test.AdcDec
        << " FpgaDecStages=" << test.FpgaDecStages
        << " PowerDecStages=" << test.PowerDecStages
        << " ComplexOrReal=" << test.ComplexOrReal
        << " RiseOrFall=" << test.RiseOrFall
        << " Window=" << test.Window
        << " Threshold=" << test.Threshold
        << " PowerWindow=" << test.PowerWindow
        << " Holdoff=" << test.Holdoff
        << " TriggerDelay=" << Cosmos::SecondsValue(test.TriggerDelay)
        << std::endl;
      std::cout << title.str();
    }

    // Load Patgen memory
    unsigned numOfSamplesPerPeriod(130); // is mod 2 and not mod 16
    if (test.FpgaDecStages > 0)
      numOfSamplesPerPeriod = 1016; // is mod 8 and not mod 16 to fit in patgen memory (8192).
    unsigned numOfPeriods(1);
    double minAmplitude(0);
    double maxAmplitude(1);
    //double Vpp = maxAmplitude - minAmplitude;
    bool isComplex(((test.ComplexOrReal) == UTL_COMPLEX) ? true : false);
    double periodSize(numOfSamplesPerPeriod*(isComplex ? 2.0 : 1.0));
    UnsignedM1D adcDec(numPins, test.AdcDec);
    const double defaultVal((test.Threshold == MinThreshold) ? MinThreshold : MaxSample);
    FloatM2D inputDataM2D(numPins, periodSize, defaultVal);

    //--------------------------------------------------------------------------
    // Generate the ramp waveform data and load to the Patgen
    if ((test.Threshold != MaxThreshold) && (test.Threshold != MinThreshold))
      GenerateRampData(pinML, numOfSamplesPerPeriod, numOfPeriods, minAmplitude, maxAmplitude, isComplex, inputDataM2D);
    LoadPatgenMemory loadPatgenMemory(pinML, inputDataM2D, adcDec, isComplex);

    //--------------------------------------------------------------------------
    // Connect EnvelopeTrigger
    VERBOSE(ConnectEnvelopeTrigger(pinML));

    //--------------------------------------------------------------------------
    // Program Power Decimation, Power Window, and Holdoff
    UnsignedS powerDecimation(1 << test.PowerDecStages);
    VERBOSE(SetMeasureEnvelopePower(pinML, test.PowerWindow, test.Holdoff, powerDecimation));

    //--------------------------------------------------------------------------
    // Set Envelope Trigger
    unsigned decimation(test.AdcDec * pow(2, (test.FpgaDecStages)));
    double sampleRate(convRate / decimation);
    FloatS windowSizeSecs = ConvertEnvelopeTriggerSamplesToSecs(test.Window, sampleRate, powerDecimation);
    // std::cout << "Trigger Window Size: " << test.Window << " In Secs: " << windowSizeSecs << std::endl;
    FloatM thresholdBm = ConvertAccumatedPowerTodBm(test.Threshold);
    #if 0
    std::cout << "Trigger Threshold Power: " << test.Threshold
    << " In dBm: " << thresholdBm
    << " Expected Reg Val: 0x" << std::hex << ConvertdBmToFwVal(thresholdBm[SITE_1])
    << std::dec << std::endl;
    #endif
    BoolS filterParamHz(false); // If false, window size is programmed as secs as opposed to Hz
    VERBOSE(SetEnvelopeTriggerLevel(pinML, thresholdBm, windowSizeSecs, test.RiseOrFall, 0.0, filterParamHz));

    //--------------------------------------------------------------------------
    // Program and connect NCO if in Complex Mode. Since the Patgen is used
    // as the stimulus, the NCO has no affect
    FloatM1D Carrier(numPins, 100e6);
    FloatM1D IF     (numPins, 0.0);
    // Waveform complexOrReal and UTL_DSP_PR_DOWNCONVERSION true or false must be in agreement
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML,
          UTL_DSP_DOWNCONVERSION_STRUCT(isComplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF)));

    //--------------------------------------------------------------------------
    // Set timeout, the power measurement may take longer than the data capture to complete
    // Capture at least 3 full periods plus the Power window and holdoff.
    unsigned samplesToCapture = ((test.PowerWindow + test.Holdoff) + (numOfSamplesPerPeriod * 3));
    unsigned captureSize(ComputeCaptureSize(isComplex, samplesToCapture));
    unsigned maxSamples(isComplex ? (0x10000/2) : (0x10000));
    if (captureSize > maxSamples)
      captureSize = maxSamples;
    // Added numOfSamplesPerPeriod to capture size for timeout
    // calculation since the start is waiting
    // on a power trigger and will not start immediately.
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize+numOfSamplesPerPeriod, sampleRate/powerDecimation);
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

    //--------------------------------------------------------------------------
    // Define waveform
    UnsignedM decimationRatioM(decimation);
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, convRateM, decimationRatioM, utpAveragesM, loopCountM, test.ComplexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    //--------------------------------------------------------------------------
    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    //--------------------------------------------------------------------------
    // Confirm DIG_CONTROL.PWR_DEL_COMP_EN is active SPR181489
    {
      subTestHeader("PREPARE enables Power Delay Compensation SPR181489");
      IntM1D actDigCtlM1D(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_PWR_DEL_COMP_EN));
      VERBOSE_CHECK(checkEqual(pinML, DIG_CONTROL_PWR_DEL_COMP_EN, actDigCtlM1D));
    }

    //------------------------------------------------------------------------
    // Set the trigger delay
    FloatM1D triggerDelayM1D(numPins, test.TriggerDelay);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, triggerDelayM1D));

    //--------------------------------------------------------------------------
    // Arm, Wait, and Stop
    delayMgr->WaitForSystem();
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);

    // Enable Patgen and Arm capture at the same time
    for (Core::SegmentRsrcIter i_seg(wdspRsrc); !i_seg.atEnd(); ++i_seg) {
      reg.setResource(*i_seg);
      reg.write(DIG_CONTROL, DIG_CONTROL_PATGEN_EN_WE | DIG_CONTROL_PATGEN_EN | DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM);
    }

    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

    // Verify that DIG_CAPTURE_CNT is at the expected count
    IntM1D trgPwrCnt     (ReadRegister(DIG_TRG_PWR_CNT, reg, pinML));
    IntM1D actCaptCnt    (ReadRegister(DIG_CAPTURE_CNT, reg, pinML));

    //--------------------------------------------------------------------------
    // Process data
    FloatM2D dataM2DAct(numPins, captureSize, -999.0);
    FloatM1D powerM1D(numPins, -1);

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      ReadRaw(pinML[pinIndex], waveform, offsetM, captureSize, dataM2DAct, pinIndex);

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        int pin_index(pinIndex);

        // TODO : the scenario of MaxHoldoff + MaxPowerWin is resulting in expectedPower of 0. This is suspicious and needs to be investigated.
        double expectedPower = GetExpectedMeasuredPower(pinML[pin_index], dataM2DAct, pin_index, site, test.ComplexOrReal, test.PowerWindow, test.Holdoff, powerDecimation);
        VERBOSE(dspPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, pinML, powerM1D, UTL_VOID));
        if ((test.PowerDecStages == 0) && isDebug())
          std::cout << pinML[pin_index] << " Site " << site << " Expected Power: " << expectedPower << std::endl;
      }
    }

    //--------------------------------------------------------------------------
    // Disconnect Trigger and Turn Patgen Off
    VERBOSE(DisconnectTrigger(pinML, DSP_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(true, EnablePatternGenerator(hwc, 0));
  }

  // Verify Initialize() Property is correctly putting the
  // DIG_CONTROL_START_MODE back to its init state
  // Connect EnvelopeTrigger since DisconnectTrigger() will unset the bit
  VERBOSE(ConnectEnvelopeTrigger(pinML));
  IntM1D startModeBeforeInitialize(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
  VERBOSE_CHECK(checkEqual(pinML, DIG_CONTROL_START_MODE, startModeBeforeInitialize));
  // Put back to initial state
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  IntM1D startModeAfterInitialize(ReadRegister(DIG_CONTROL, reg, pinML, DIG_CONTROL_START_MODE));
  VERBOSE_CHECK(checkEqual(pinML, 0, startModeAfterInitialize));

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify INITIALIZE can stop UTP_AVERAGING
// (copied from dspWdspDIGXsHUTLIB.cpp)
//------------------------------------------------------------------------------
TEST(InitializeDuringUTPAveraging)
{
  PrintTestName();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  // Test constants
  PinML pinML(Dig_EvenA); // Pick 1: Dig_OddA or Dig_EvenA
  int numPins(pinML.GetNumPins());
  const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(ipinml.GetFilteredTesterBusResource());

  // Confirm UTP Averaging readback errors can be cleared by INITIALIZE
  subTestHeader("Recover from UTP_READ_WHILE_IDLE error");
  for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
    int chan(WDSPConfigSupport::getDspRelChannelId(i_seg->getFirstResourceItem()));
    int read_chan(chan & 1 ? 0 : 1);
    if ( isDebug() )
      std::cout << "Chan: " << chan << ", ReadChan: " << read_chan << ", Resource: " << *i_seg << std::endl;
    reg.setResource(*i_seg);
    VERBOSE(reg.write(DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_PORT_WE | DIG_UTP_CSR_UTP_READ_PORT | DIG_UTP_CSR_UTP_READ_CH_WE | read_chan));
    uint32_t regData(reg.read(DIG_UTP_CSR));
    VERBOSE_CHECK_EQUAL(0, regData & DIG_UTP_CSR_UTP_READ_WHILE_IDLE); // confirm error indicator is not set
    regData = reg.read(DIG_UTP_DATA);  // This read should cause the error indicator to be set
    if ( (1 == chan) || (2 == chan) )
      VERBOSE_CHECK(regData != 0xdeadbad1);
    else
      VERBOSE_CHECK(regData != 0xdeadbad2);
    regData = reg.read(DIG_UTP_CSR);
    if ( isSimMode ) {
      regData |= DIG_UTP_CSR_UTP_READ_WHILE_IDLE;
    }
    VERBOSE_CHECK_EQUAL(DIG_UTP_CSR_UTP_READ_WHILE_IDLE, regData & DIG_UTP_CSR_UTP_READ_WHILE_IDLE); // confirm error indicator is set
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));  // This should cause the error indicator to be cleared
    reg.setResource(*i_seg);  // restore resource mask to be used for reg.read()
    regData = reg.read(DIG_UTP_CSR);
    VERBOSE_CHECK_EQUAL(0, regData & DIG_UTP_CSR_UTP_READ_WHILE_IDLE); // confirm error indicator is not set
  }

  // non-default values used to determine that INITIALIZE restored the associated registers to their default values
  unsigned expUtpCsr(DIG_UTP_CSR_UTP_READ_PORT);
  unsigned expUtpStartAddr(16);
  unsigned expUtpMultFac0(0x12345678);
  unsigned expUtpMultFac1(0x789ABCD7);
  unsigned expDigCaptureSz(200000000);  // use a large capture to stay busy for all channels.

  subTestHeader("write UTP registers to non-default values and start UTP averaging");
  for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
    int chan(WDSPConfigSupport::getDspRelChannelId(i_seg->getFirstResourceItem()));
    int read_chan(chan & 1 ? 0 : 1);
    reg.setResource(*i_seg);

    VERBOSE(reg.write(DIG_UTP_START_ADR, DIG_UTP_START_ADR_VAL_WE | expUtpStartAddr));
    VERBOSE(reg.write(DIG_UTP_MULT_FAC0, expUtpMultFac0));
    VERBOSE(reg.write(DIG_UTP_MULT_FAC1, expUtpMultFac1));
    VERBOSE(reg.write(DIG_CAPTURE_SZ,    expDigCaptureSz));

    // Cause UTP_Averaging busy by asserting DIG_UTP_CSR_UTP_READ_START.
    // This would be normally be done by the WAVEFORM_DATA property but that would wait for the
    // UTP Averaging to complete before returning and then we couldn't test the various status bits.
    // No readback of the UTP_READ_START bit is available.
    VERBOSE(reg.write(DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_START | DIG_UTP_CSR_UTP_READ_PORT_WE | DIG_UTP_CSR_UTP_READ_CH_WE | expUtpCsr | read_chan));
  }

  if ( !isSimMode ) {
    // Allow the max time specified by the Sailboat FPGA FS for a UTP operation to occur (100ms)
    //hwc.usDelay() |= 100000;
    //hwc.usDelay().wait();
    VERBOSE(TIME.Wait(100e-3));
  }

  // Check UTP registers set to non-default
  subTestHeader("check UTP registers at non-default value");
  for (Core::SegmentRsrcIter i_seg(pinRsrc); !i_seg.atEnd(); ++i_seg) {
    int chan(WDSPConfigSupport::getDspRelChannelId(i_seg->getFirstResourceItem()));
    int read_chan(chan & 1 ? 0 : 1);
    if ( isDebug() )
      std::cout << "Chan: " << chan << ", ReadChan: " << read_chan << ", Resource: " << *i_seg << std::endl;
    reg.setResource(*i_seg);

    unsigned expUtpCsrBusy((isSimMode ? 0 : (DIG_UTP_CSR_UTP_READ_RDY|DIG_UTP_CSR_UTP_READ_BUSY)) | expUtpCsr | read_chan);

    unsigned actDigUtpCsr     (reg.read(DIG_UTP_CSR));
    unsigned actDigUtpStartAdr(reg.read(DIG_UTP_START_ADR));
    unsigned actDigUtpMultFac0(reg.read(DIG_UTP_MULT_FAC0));
    unsigned actDigUtpMultFac1(reg.read(DIG_UTP_MULT_FAC1));
    unsigned actDigCaptureSz  (reg.read(DIG_CAPTURE_SZ));

    VERBOSE_CHECK_EQUAL(expUtpCsrBusy,   actDigUtpCsr);
    VERBOSE_CHECK_EQUAL(expUtpStartAddr, actDigUtpStartAdr);
    VERBOSE_CHECK_EQUAL(expUtpMultFac0,  actDigUtpMultFac0);
    VERBOSE_CHECK_EQUAL(expUtpMultFac1,  actDigUtpMultFac1);
    VERBOSE_CHECK_EQUAL(expDigCaptureSz, actDigCaptureSz);
   }

  // Check SAIL_STATUS indicates UTP busy
  {
    subTestHeader("check SAIL_STATUS for UTP_READ_RDY and UTP_READ_BUSY");
    IntM1D actSailStatus(ReadRegister(SAIL_STATUS, reg, pinML, (SAIL_STATUS_UTP_READ_RDY | SAIL_STATUS_UTP_READ_BUSY)));
    IntM1D expSailStatus(numPins, isSimMode ? 0 : (SAIL_STATUS_UTP_READ_RDY | SAIL_STATUS_UTP_READ_BUSY));
    VERBOSE_CHECK(checkEqual(pinML, expSailStatus, actSailStatus));
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));

  // Check SAIL_STATUS indicates UTP not busy
  {
    subTestHeader("check SAIL_STATUS UTP_READ_RDY and UTP_READ_BUSY are not asserted");
    IntM1D actSailStatus(ReadRegister(SAIL_STATUS, reg, pinML, (SAIL_STATUS_UTP_READ_RDY | SAIL_STATUS_UTP_READ_BUSY)));
    IntM1D expSailStatus(numPins, 0);
    VERBOSE_CHECK(checkEqual(pinML, expSailStatus, actSailStatus));
  }

  // Check UTP registers set to default
  {
    subTestHeader("check UTP registers at default value");
    IntM1D actDigUtpCsr     (ReadRegister(DIG_UTP_CSR,       reg, pinML));
    IntM1D actDigUtpStartAdr(ReadRegister(DIG_UTP_START_ADR, reg, pinML));
    IntM1D actDigUtpMultFac0(ReadRegister(DIG_UTP_MULT_FAC0, reg, pinML));
    IntM1D actDigUtpMultFac1(ReadRegister(DIG_UTP_MULT_FAC1, reg, pinML));
    IntM1D actDigCaptureSz  (ReadRegister(DIG_CAPTURE_SZ,    reg, pinML));

    IntM1D expDigUtpCsr     (numPins, 0);
    IntM1D expDigUtpStartAdr(numPins, 0);
    IntM1D expDigUtpMultFac0(numPins, 0);
    IntM1D expDigUtpMultFac1(numPins, 0);
    IntM1D expDigCaptureSz  (numPins, 0);

    VERBOSE_CHECK(checkEqual(pinML, expDigUtpCsr,      actDigUtpCsr));
    VERBOSE_CHECK(checkEqual(pinML, expDigUtpStartAdr, actDigUtpStartAdr));
    VERBOSE_CHECK(checkEqual(pinML, expDigUtpMultFac0, actDigUtpMultFac0));
    VERBOSE_CHECK(checkEqual(pinML, expDigUtpMultFac1, actDigUtpMultFac1));
    VERBOSE_CHECK(checkEqual(pinML, expDigCaptureSz,   actDigCaptureSz));
   }

  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify LoadCaptureMemoryArbitrary helper class loads capture memory correctly
//------------------------------------------------------------------------------
TEST(LoadCaptureMemoryArbitrary)
{
  PrintTestName();

  // Test constants
  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());

  utl_IPinML iPins = UTL_GetInternalPinML(pinML);

  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //-----------------------------------------------------------------------------
  // Test Odd number of samples
  //-----------------------------------------------------------------------------

  std::vector<LoadCapMemArbData> loadCapMemArbDataRampOddSamples = {
    //  vi      vq    numSamples
    {  0.31,  -0.58,         25 },
    { -0.42,  -0.69,         26 },
    {  0.53,  -0.70,         27 },
    {  0.64,   0.81,         28 },
    {  0.75,  -0.92,         29 },
    {  0.86,  -0.03,         30 },
    {  0.97,   0.14,         31 },
    {  0.08,  -0.25,         32 },
    { -0.19,  -0.36,         33 },
    {  0.20,  -0.47,         34 }
  };

  subTestHeader("Load ramp values real Odd number of samples");
  {
    bool isComplex(false);
    unsigned expNumOddSamples(0);
    for (auto vec : loadCapMemArbDataRampOddSamples) {
      expNumOddSamples += GetModPaddedValue(isComplex, vec.numSamples);
    }

    unsigned expLoadedSize(expNumOddSamples);
    unsigned dataSizeToRead(expLoadedSize * (isComplex ? 2 : 1));

    // DefineWaveform
    StringS waveNameS("LoadCaptureMemoryArbitrary");
    FloatM converterRateM(1.9e9);
    UnsignedM decimationM(1); // just test one decimation value
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    DefineWaveform defineWaveform (waveNameS, pinML, dataSizeToRead, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare just once for all sub tests
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Load Capture Memory
    LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataRampOddSamples, isComplex);
    FloatM2D &dataM2DLoaded (loadCaptureMemoryArbitrary.GetDataM2DLoaded());
    unsigned loadedSize(loadCaptureMemoryArbitrary.GetLoadedSize());

    VERBOSE_CHECK(expLoadedSize == loadedSize);
    if (expLoadedSize != loadedSize) {
      std::cout << "expLoadedSize:" << expLoadedSize << " loadedSize:" << loadedSize << std::endl;
    }

    unsigned offset(0);
    FloatM2D dataM2DAct(numPins, dataSizeToRead, -999.0);

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      VERBOSE(ReadRaw(pinML[pinIndex], waveform, offset, dataSizeToRead, dataM2DAct, pinIndex));

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        int pin_index(pinIndex);

#if KEEP
        SITE site(sItr.GetValue());
        std::cout << "site:" << site << " pin_index:" << pin_index << std::endl;
        for (unsigned ii(0); ii < dataSizeToRead; ++ii) {
          std::cout << "dataM2DLoaded[" << site << "][" << pin_index << "][" << ii << "] " << dataM2DLoaded[site][pin_index][ii] << std::endl;
          std::cout << "dataM2DAct   [" << site << "][" << pin_index << "][" << ii << "] " << dataM2DAct[site][pin_index][ii] << std::endl;
          std::cout << std::endl;
        }
#endif

        FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, dataSizeToRead - 1));
        FloatM1D dataM1DAct(dataM2DAct[pin_index].Slice(offset, dataSizeToRead - 1));
        VERBOSE_CHECK(checkClose(pinML[pin_index], dataM1DExp, dataM1DAct, 1e-9));
      }
    }
  }

  subTestHeader("Load ramp values complex Odd number of samples");
  {
    bool isComplex(true);
    unsigned expNumOddSamples(0);
    for (auto vec : loadCapMemArbDataRampOddSamples) {
      expNumOddSamples += GetModPaddedValue(isComplex, vec.numSamples);
    }

    unsigned expLoadedSize(expNumOddSamples);
    unsigned dataSizeToRead(expLoadedSize * (isComplex ? 2 : 1));

    // DefineWaveform
    StringS waveNameS("LoadCaptureMemoryArbitrary");
    FloatM converterRateM(1.9e9);
    UnsignedM decimationM(2); // just test one decimation value
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    DefineWaveform defineWaveform (waveNameS, pinML, dataSizeToRead, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Setup down conversion
    FloatM1D CarrierM1D (numPins, 654.321);
    FloatM1D IFM1D      (numPins, 123.456);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, CarrierM1D, IFM1D)));

    // Prepare just once for all sub tests
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Load Capture Memory
    LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataRampOddSamples, isComplex);
    FloatM2D &dataM2DLoaded (loadCaptureMemoryArbitrary.GetDataM2DLoaded());
    unsigned loadedSize(loadCaptureMemoryArbitrary.GetLoadedSize());

    VERBOSE_CHECK(expLoadedSize == loadedSize);
    if (expLoadedSize != loadedSize) {
      std::cout << "expLoadedSize:" << expLoadedSize << " loadedSize:" << loadedSize << std::endl;
    }

    // Disable down conversion
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, CarrierM1D, IFM1D)));

    unsigned offset(0);
    FloatM2D dataM2DAct(numPins, dataSizeToRead, -999.0);

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      VERBOSE(ReadRaw(pinML[pinIndex], waveform, offset, dataSizeToRead, dataM2DAct, pinIndex));

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        int pin_index(pinIndex);

#if KEEP
        SITE site(sItr.GetValue());
        std::cout << "site:" << site << " pin_index:" << pin_index << std::endl;
        for (unsigned ii(0); ii < dataSizeToRead; ++ii) {
          std::cout << "dataM2DLoaded[" << site << "][" << pin_index << "][" << ii << "] " << dataM2DLoaded[site][pin_index][ii] << std::endl;
          std::cout << "dataM2DAct   [" << site << "][" << pin_index << "][" << ii << "] " << dataM2DAct[site][pin_index][ii] << std::endl;
          std::cout << std::endl;
        }
#endif

        FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, dataSizeToRead - 1));
        FloatM1D dataM1DAct(dataM2DAct[pin_index].Slice(offset, dataSizeToRead - 1));
        VERBOSE_CHECK(checkClose(pinML[pin_index], dataM1DExp, dataM1DAct, 1e-9));
      }
    }
  }

  //-----------------------------------------------------------------------------
  // Test Even number of samples
  //-----------------------------------------------------------------------------

  std::vector<LoadCapMemArbData> loadCapMemArbDataRampEvenSamples = {
    //  vi      vq    numSamples
    {  0.31,  -0.58,         25 },
    {  0.42,  -0.69,         26 },
    { -0.53,  -0.70,         27 },
    {  0.64,   0.81,         28 },
    {  0.75,  -0.92,         29 },
    {  0.86,  -0.03,         30 },
    {  0.97,   0.14,         31 },
    {  0.08,  -0.25,         32 },
    {  0.19,  -0.36,         34 },
    { -0.20,  -0.47,         36 }
  };

  subTestHeader("Load ramp values real Even number of samples");
  {
    bool isComplex(false);
    unsigned expNumEvenSamples(0);
    for (auto vec : loadCapMemArbDataRampEvenSamples) {
      expNumEvenSamples += GetModPaddedValue(isComplex, vec.numSamples);
    }

    unsigned expLoadedSize(expNumEvenSamples);
    unsigned dataSizeToRead(expLoadedSize * (isComplex ? 2 : 1));

    // DefineWaveform
    StringS waveNameS("LoadCaptureMemoryArbitrary");
    FloatM converterRateM(1.9e9);
    UnsignedM decimationM(1); // just test one decimation value
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    DefineWaveform defineWaveform (waveNameS, pinML, dataSizeToRead, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare just once for all sub tests
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Load Capture Memory
    LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataRampEvenSamples, isComplex);
    FloatM2D &dataM2DLoaded (loadCaptureMemoryArbitrary.GetDataM2DLoaded());
    unsigned loadedSize(loadCaptureMemoryArbitrary.GetLoadedSize());

    VERBOSE_CHECK(expLoadedSize == loadedSize);
    if (expLoadedSize != loadedSize) {
      std::cout << "expLoadedSize:" << expLoadedSize << " loadedSize:" << loadedSize << std::endl;
    }

    unsigned offset(0);
    FloatM2D dataM2DAct(numPins, dataSizeToRead, -999.0);
    WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      VERBOSE(ReadRaw(pinML[pinIndex], waveform, offset, dataSizeToRead, dataM2DAct, pinIndex));

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        int pin_index(pinIndex);

#if KEEP
        SITE site(sItr.GetValue());
        std::cout << "site:" << site << " pin_index:" << pin_index << std::endl;
        for (unsigned ii(0); ii < dataSizeToRead; ++ii) {
          std::cout << "dataM2DLoaded[" << site << "][" << pin_index << "][" << ii << "] " << dataM2DLoaded[site][pin_index][ii] << std::endl;
          std::cout << "dataM2DAct   [" << site << "][" << pin_index << "][" << ii << "] " << dataM2DAct[site][pin_index][ii] << std::endl;
          std::cout << std::endl;
        }
#endif

        FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, dataSizeToRead - 1));
        FloatM1D dataM1DAct(dataM2DAct[pin_index].Slice(offset, dataSizeToRead - 1));
        VERBOSE_CHECK(checkClose(pinML[pin_index], dataM1DExp, dataM1DAct, 1e-9));
      }
    }
  }

  subTestHeader("Load ramp values complex Even number of samples");
  {
    bool isComplex(true);
    unsigned expNumEvenSamples(0);
    for (auto vec : loadCapMemArbDataRampEvenSamples) {
      expNumEvenSamples += GetModPaddedValue(isComplex, vec.numSamples);
    }

    unsigned expLoadedSize(expNumEvenSamples);
    unsigned dataSizeToRead(expLoadedSize * (isComplex ? 2 : 1));

    // DefineWaveform
    StringS waveNameS("LoadCaptureMemoryArbitrary");
    FloatM converterRateM(1.9e9);
    UnsignedM decimationM(2); // just test one decimation value
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    DefineWaveform defineWaveform (waveNameS, pinML, dataSizeToRead, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Setup down conversion
    FloatM1D CarrierM1D (numPins, 654.321);
    FloatM1D IFM1D      (numPins, 123.456);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, CarrierM1D, IFM1D)));

    // Prepare just once for all sub tests
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Load Capture Memory
    LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataRampEvenSamples, isComplex);
    FloatM2D &dataM2DLoaded (loadCaptureMemoryArbitrary.GetDataM2DLoaded());
    unsigned loadedSize(loadCaptureMemoryArbitrary.GetLoadedSize());

    VERBOSE_CHECK(expLoadedSize == loadedSize);
    if (expLoadedSize != loadedSize) {
      std::cout << "expLoadedSize:" << expLoadedSize << " loadedSize:" << loadedSize << std::endl;
    }

    // Disable down conversion
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, CarrierM1D, IFM1D)));

    unsigned offset(0);
    FloatM2D dataM2DAct(numPins, dataSizeToRead, -999.0);

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      VERBOSE(ReadRaw(pinML[pinIndex], waveform, offset, dataSizeToRead, dataM2DAct, pinIndex));

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        int pin_index(pinIndex);

#if KEEP
        SITE site(sItr.GetValue());
        std::cout << "site:" << site << " pin_index:" << pin_index << std::endl;
        for (unsigned ii(0); ii < dataSizeToRead; ++ii) {
          std::cout << "dataM2DLoaded[" << site << "][" << pin_index << "][" << ii << "] " << dataM2DLoaded[site][pin_index][ii] << std::endl;
          std::cout << "dataM2DAct   [" << site << "][" << pin_index << "][" << ii << "] " << dataM2DAct[site][pin_index][ii] << std::endl;
          std::cout << std::endl;
        }
#endif

        FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, dataSizeToRead - 1));
        FloatM1D dataM1DAct(dataM2DAct[pin_index].Slice(offset, dataSizeToRead - 1));
        VERBOSE_CHECK(checkClose(pinML[pin_index], dataM1DExp, dataM1DAct, 1e-9));
      }
    }
  }

  // automated ramp creation test

  double minVal((short)0x8000 * DIG_MEMDAT_VAL_LSB);
  double maxVal((short)0x7FFF * DIG_MEMDAT_VAL_LSB);

  std::vector<LoadCapMemArbData> loadCapMemArbDataGeneratedRamps = {
    //  vi,                                      vq,                                  numSamples,               iStep,                         qStep               holdCount
    {   maxVal - (10.0 * DIG_MEMDAT_VAL_LSB),  minVal + (10.0 * DIG_MEMDAT_VAL_LSB),          20,         1.0 * DIG_MEMDAT_VAL_LSB,     -1.0 * DIG_MEMDAT_VAL_LSB, 1 }, // max wrap, min wrap
    {        0 + (10.0 * DIG_MEMDAT_VAL_LSB),       0 - (10.0 * DIG_MEMDAT_VAL_LSB),          20,        -1.0 * DIG_MEMDAT_VAL_LSB,      1.0 * DIG_MEMDAT_VAL_LSB, 1 }, // crossing zero
    {        0 + (10.0 * DIG_MEMDAT_VAL_LSB),       0 - (10.0 * DIG_MEMDAT_VAL_LSB),          80,  -1.0 / 4.0 * DIG_MEMDAT_VAL_LSB,  1.0 / 4 * DIG_MEMDAT_VAL_LSB, 4 }  // 1/4 LSB each step
  };

  subTestHeader("Automated Ramp Samples Complex");
  {
    bool isComplex(true);
    unsigned expNumSamples(0);
    for (auto vec : loadCapMemArbDataGeneratedRamps) {
      expNumSamples += GetModPaddedValue(isComplex, vec.numSamples);
    }

    unsigned expLoadedSize(expNumSamples);
    unsigned dataSizeToRead(expLoadedSize * (isComplex ? 2 : 1));

    // DefineWaveform
    StringS waveNameS("LoadCaptureMemoryArbitraryAutoRamps");
    FloatM converterRateM(1.9e9);
    UnsignedM decimationM(2); // just test one decimation value
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    DefineWaveform defineWaveform (waveNameS, pinML, dataSizeToRead, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Setup down conversion
    FloatM1D CarrierM1D (numPins, 654.321);
    FloatM1D IFM1D      (numPins, 123.456);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, CarrierM1D, IFM1D)));

    // Prepare just once for all sub tests
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Load Capture Memory
    LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataGeneratedRamps, isComplex);
    FloatM2D &dataM2DLoaded (loadCaptureMemoryArbitrary.GetDataM2DLoaded());
    unsigned loadedSize(loadCaptureMemoryArbitrary.GetLoadedSize());

    VERBOSE_CHECK(expLoadedSize == loadedSize);
    if (expLoadedSize != loadedSize) {
      std::cout << "expLoadedSize:" << expLoadedSize << " loadedSize:" << loadedSize << std::endl;
    }

    // Disable down conversion
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, CarrierM1D, IFM1D)));

    unsigned offset(0);
    FloatM2D dataM2DAct(numPins, dataSizeToRead, -999.0);

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      VERBOSE(ReadRaw(pinML[pinIndex], waveform, offset, dataSizeToRead, dataM2DAct, pinIndex));

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        int pin_index(pinIndex);

#if KEEP
        SITE site(sItr.GetValue());
        std::cout << "site:" << site << " pin_index:" << pin_index << std::endl;
        for (unsigned ii(0); ii < dataSizeToRead; ++ii) {
          std::cout << "dataM2DLoaded[" << site << "][" << pin_index << "][" << ii << "] " << dataM2DLoaded[site][pin_index][ii] << std::endl;
          std::cout << "dataM2DAct   [" << site << "][" << pin_index << "][" << ii << "] " << dataM2DAct[site][pin_index][ii] << std::endl;
          std::cout << std::endl;
        }
#endif

        FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, dataSizeToRead - 1));
        FloatM1D dataM1DAct(dataM2DAct[pin_index].Slice(offset, dataSizeToRead - 1));
        VERBOSE_CHECK(checkClose(pinML[pin_index], dataM1DExp, dataM1DAct, 1e-9));
      }
    }
  }

  subTestHeader("Automated Ramp Samples Real");
  {
    bool isComplex(false);
    unsigned expNumSamples(0);
    for (auto vec : loadCapMemArbDataGeneratedRamps) {
      expNumSamples += GetModPaddedValue(isComplex, vec.numSamples);
    }

    unsigned expLoadedSize(expNumSamples);
    unsigned dataSizeToRead(expLoadedSize * (isComplex ? 2 : 1));

    // DefineWaveform
    StringS waveNameS("LoadCaptureMemoryArbitrary");
    FloatM converterRateM(1.9e9);
    UnsignedM decimationM(1); // just test one decimation value
    UnsignedM utpAveragesM(1);
    UnsignedM loopCountM(1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    DefineWaveform defineWaveform (waveNameS, pinML, dataSizeToRead, converterRateM, decimationM, utpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    // Prepare just once for all sub tests
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Load Capture Memory
    LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataGeneratedRamps, isComplex);
    FloatM2D &dataM2DLoaded (loadCaptureMemoryArbitrary.GetDataM2DLoaded());
    unsigned loadedSize(loadCaptureMemoryArbitrary.GetLoadedSize());

    VERBOSE_CHECK(expLoadedSize == loadedSize);
    if (expLoadedSize != loadedSize) {
      std::cout << "expLoadedSize:" << expLoadedSize << " loadedSize:" << loadedSize << std::endl;
    }

    unsigned offset(0);
    FloatM2D dataM2DAct(numPins, dataSizeToRead, -999.0);
    WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

    for (int pinIndex(0); pinIndex < numPins; ++pinIndex) {
      VERBOSE(ReadRaw(pinML[pinIndex], waveform, offset, dataSizeToRead, dataM2DAct, pinIndex));

      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        int pin_index(pinIndex);

#if KEEP
        SITE site(sItr.GetValue());
        std::cout << "site:" << site << " pin_index:" << pin_index << std::endl;
        for (unsigned ii(0); ii < dataSizeToRead; ++ii) {
          std::cout << "dataM2DLoaded[" << site << "][" << pin_index << "][" << ii << "] " << dataM2DLoaded[site][pin_index][ii] << std::endl;
          std::cout << "dataM2DAct   [" << site << "][" << pin_index << "][" << ii << "] " << dataM2DAct[site][pin_index][ii] << std::endl;
          std::cout << std::endl;
        }
#endif

        FloatM1D dataM1DExp(dataM2DLoaded[pin_index].Slice(offset, dataSizeToRead - 1));
        FloatM1D dataM1DAct(dataM2DAct[pin_index].Slice(offset, dataSizeToRead - 1));
        VERBOSE_CHECK(checkClose(pinML[pin_index], dataM1DExp, dataM1DAct, 1e-9));
      }
    }
  }

  // Negative tests
  subTestHeader("Load Negative Test");
  {
    bool isComplex(false);
    bool isNegativeTest(true);
    int tooManySamples((0x10000 * (isComplex ? 1 : 2)) + 1);
    double valMin(((short)0x8000 * DIG_MEMDAT_VAL_LSB) - 1e-9);
    double valMax(((short)0x7FFF * DIG_MEMDAT_VAL_LSB) + 1e-9);

    {
      std::vector<LoadCapMemArbData> loadCapMemArbDataNegativeTest = {
        //  vi      vq       numSamples
        { 0.31,  -0.58,  tooManySamples }
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataNegativeTest, isComplex, isNegativeTest);
      VERBOSE_CHECK(loadCaptureMemoryArbitrary.IsError());
    }

    {
      isComplex = true;
      int tooManySamples((0x10000 * (isComplex ? 1 : 2)) + 1);
      std::vector<LoadCapMemArbData> loadCapMemArbDataNegativeTest = {
        //  vi      vq       numSamples
        { 0.31,  -0.58,  tooManySamples }
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataNegativeTest, isComplex, isNegativeTest);
      VERBOSE_CHECK(loadCaptureMemoryArbitrary.IsError());
    }

    {
      std::vector<LoadCapMemArbData> loadCapMemArbDataNegativeTest = {
        //  vi      vq       numSamples,  iStep,  qStep,  holdCount
        { 0.31,  -0.58,             128,    0.0,    0.0,          0 } // holdCount error
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataNegativeTest, isComplex, isNegativeTest);
      VERBOSE_CHECK(loadCaptureMemoryArbitrary.IsError());
    }

    {
      std::vector<LoadCapMemArbData> loadCapMemArbDataNegativeTest = {
        //  vi      vq       numSamples
        { 0.31,  -0.58,              -1 } // numSamples error
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataNegativeTest, isComplex, isNegativeTest);
      VERBOSE_CHECK(loadCaptureMemoryArbitrary.IsError());
    }

    {
      std::vector<LoadCapMemArbData> loadCapMemArbDataNegativeTest = {
        //  vi       vq   numSamples
        { 0.31,  valMin,         128 }
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataNegativeTest, isComplex, isNegativeTest);
      VERBOSE_CHECK(loadCaptureMemoryArbitrary.IsError());
    }

    {
      std::vector<LoadCapMemArbData> loadCapMemArbDataNegativeTest = {
        //  vi        vq  numSamples
        { valMax,  -0.58,        128 }
      };
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataNegativeTest, isComplex, isNegativeTest);
      VERBOSE_CHECK(loadCaptureMemoryArbitrary.IsError());
    }
  }

  // INITIALIZE Hardware and properties
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, pinML, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test UTP Average
//------------------------------------------------------------------------------
TEST(UtpAverage)
{
  PrintTestName();

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("UtpAverage");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const int numPins(pinML.GetNumPins());
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const FloatM1D Carrier(numPins, 999.0);
  const FloatM1D IF(numPins, 0.0);
  const double maxVoltage = +1.0;
  const double minVoltage = -1.0;

  //--------------------------------------------------------------------------
  // Test variables

  // Subtest enables
  bool utpAverage_CaptureSize_Enable(true);
  bool utpAverage_Averages_Enable(true);
  bool utpAverage_Loops_Enable(true);
  bool utpAverage_Offset_Enable(true);
  bool utpAverage_Averages_Loops_Offset_Enable(true);

  std::stringstream subTestStr;

  // ---------------------------------------------------------------------------
  // Test Initialization
  // ---------------------------------------------------------------------------

  // Enable UTP Sync for the duration of the test
  const bool utpEnable(true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Capture Size";
  if(!utpAverage_CaptureSize_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const unsigned loopCount(1);
    const UnsignedM loopCountM(loopCount);
    const unsigned utpAverages(1);
    const UnsignedM utpAveragesM(utpAverages);
    const unsigned maxSamplesSize(65536); // 64k
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    std::vector<LoadCapMemArbData> loadCapMemArbDataVec = {
      { +1.0, -1.0, 128 } // Only need 1 voltage for utpAverages = 1, numSamples updated per test
    };

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      std::vector<unsigned> captureSizes = { 128, 1024, 16384, maxSamplesSize/ddcFactor };

      //------------------------------------------------------------------------
      for (auto captureSize : captureSizes) {

        captureSize = ComputeCaptureSize(isComplex, captureSize); // check for min and mod restrictions
        unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset

        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

        std::stringstream testStr;
        testStr << subTestStr.str()
                << " isComplex " << isComplex
                << " loopCount " << loopCount
                << " utpAverages " << utpAverages
                << " captureSize " << captureSize
                << " offset " << offset
                << " readSize " << readSize
                << " timeOutSec " << timeOutSec;
        VERBOSE_TEXT(std::cout << testStr.str() << std::endl);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
        VERBOSE_CHECK(waveform != NULL);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        loadCapMemArbDataVec[0].numSamples = captureSize;
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << testStr.str() << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages";
  if(!utpAverage_Averages_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const unsigned loopCount(1);
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/5; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    unsigned captureSize(ComputeCaptureSize(false, 128)); // adjust for min and mod constraints

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxAverages(65535);
      std::vector<unsigned> numAverages = { 2, 3, 15, 16, 17, unsigned(maxAverages/captureSize/ddcFactor) };

      //------------------------------------------------------------------------
      for (auto utpAverages : numAverages) {
        UnsignedM utpAveragesM(utpAverages);

        // Build up the loadCapMemArbDataVec
        double progVoltage = minVoltage;
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        loadCapMemArbData.holdCount = 4;
        loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
        loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

        for (int j(0); j < utpAverages; ++j) {
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);
          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
        VERBOSE_CHECK(waveform != NULL);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          // VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          CHECK_CLOSE(dataM1DExp, dataM2DAct[pin_index], tolerance);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Loop Count";
  if(!utpAverage_Loops_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    StringS syncTableName("SyncTableNotShared");
    StringS syncRefName  ("SyncRowNotSharedAPins");
    PinML sourcePin      ("SysTrigOutNotShared");

    // Variables
    const int captureSize(ComputeCaptureSize(true, 128)); // Note loops and utpAverages are NOT considered
    const int utpAverages(2);
    const UnsignedM utpAveragesM(utpAverages);
    const double voltageInc = (maxVoltage - minVoltage)/29; // use voltage increment that is unique per subtest
    //--------------------------------------------------------------------------
    // Test Initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger(pinML, syncRefName));

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxLoops(256);
      const std::vector<unsigned> numLoops = { 2, 5, 13, maxLoops };

      //------------------------------------------------------------------------
      for (auto loopCount : numLoops) {

        UnsignedM loopCountM(loopCount);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
        VERBOSE_CHECK(waveform != NULL);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);

        // Start to arm the capture
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

        // Send the triggers
        const double delayBetweenTriggers(timeOutSec);
        for (int j(0); j < loopCount; ++j) {
          SYS.GenerateTrigger(sourcePin);
          TIME.Wait(delayBetweenTriggers);
        }

        // Wait for the capture and check for timeout and Stop
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Build up the loadCapMemArbDataVec
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        double progVoltage = minVoltage;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        for (int j(0); j < utpAverages*loopCount; ++j) { // unique voltages per average and per loop
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);

          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned readSize = loopCount * captureSize * ddcFactor; // read entire capture with 0 offset
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Offsets";
  if(!utpAverage_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned utpAverages(1);
    const UnsignedM utpAveragesM(utpAverages);
    const unsigned loopCount = 1;
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/13; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    const unsigned captureSize(ComputeCaptureSize(true, 1024)); // adjust for min and mod constraints

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      // DefineWaveform
      DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
      VERBOSE_CHECK(waveform != NULL);

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Set timeout
      double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Start, Wait, and Stop to set DIG_CAPTURE_CNT
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

      // Build up the loadCapMemArbDataVec
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      double progVoltage = minVoltage;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 4;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage;
        loadCapMemArbData.vq = -progVoltage;
        loadCapMemArbDataVec.push_back(loadCapMemArbData);

        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      // Fill capture memory with known values
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
      if(loadCaptureMemoryArbitrary.IsError())
        continue;

      // Get the expected averaged values
      FloatM2D averagedDataM2D; // size is doubled for complex
      if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
        continue;

      // Setup the offset/readSize pairs to test
      struct offset_readSize
      {
        unsigned offset, readSize;
      };

      unsigned cs(captureSize); // short name for these structs
      std::vector<offset_readSize> offset_readSizes = {
        {  1, 1 }, {  1, 2 }, {  1, 7 }, {  1, 8 }, {  1, 9 }, {  1, 15 }, {  1, 16 }, {  1, 17 }, {  1, 1+cs/2 }, {  1, cs -2 }, {  1, cs - 1 },
        {  2, 1 }, {  2, 2 }, {  2, 7 }, {  2, 8 }, {  2, 9 }, {  2, 15 }, {  2, 16 }, {  2, 17 }, {  2, 1+cs/2 }, {  2, cs -3 }, {  2, cs - 2 },
        {  3, 1 }, {  3, 2 }, {  3, 7 }, {  3, 8 }, {  3, 9 }, {  3, 15 }, {  3, 16 }, {  3, 17 }, {  3, 1+cs/2 }, {  3, cs -4 }, {  3, cs - 3 },

        {  7, 1 }, {  7, 2 }, {  7, 7 }, {  7, 8 }, {  7, 9 }, {  7, 15 }, {  7, 16 }, {  7, 17 }, {  7, 1+cs/2 }, {  7, cs -8 }, {  7, cs - 7 },
        {  8, 1 }, {  8, 2 }, {  8, 7 }, {  8, 8 }, {  8, 9 }, {  8, 15 }, {  8, 16 }, {  8, 17 }, {  8, 1+cs/2 }, {  8, cs -9 }, {  8, cs - 8 },
        {  9, 1 }, {  9, 2 }, {  9, 7 }, {  9, 8 }, {  9, 9 }, {  9, 15 }, {  9, 16 }, {  9, 17 }, {  9, 1+cs/2 }, {  9, cs-10 }, {  9, cs - 9 },

        { 15, 1 }, { 15, 2 }, { 15, 7 }, { 15, 8 }, { 15, 9 }, { 15, 15 }, { 15, 16 }, { 15, 17 }, { 15, 1+cs/2 }, { 15, cs-16 }, { 15, cs -15 },
        { 16, 1 }, { 16, 2 }, { 16, 7 }, { 16, 8 }, { 16, 9 }, { 16, 15 }, { 16, 16 }, { 16, 17 }, { 16, 1+cs/2 }, { 16, cs-17 }, { 16, cs -16 },
        { 17, 1 }, { 17, 2 }, { 17, 7 }, { 17, 8 }, { 17, 9 }, { 17, 15 }, { 17, 16 }, { 17, 17 }, { 17, 1+cs/2 }, { 17, cs-18 }, { 17, cs -17 },

        { 31, 1 }, { 31, 2 }, { 31, 7 }, { 31, 8 }, { 31, 9 }, { 31, 15 }, { 31, 16 }, { 31, 17 }, { 31, 1+cs/2 }, { 31, cs-32 }, { 31, cs -31 },
        { 32, 1 }, { 32, 2 }, { 32, 7 }, { 32, 8 }, { 32, 9 }, { 32, 15 }, { 32, 16 }, { 32, 17 }, { 32, 1+cs/2 }, { 32, cs-33 }, { 32, cs -32 },
        { 33, 1 }, { 33, 2 }, { 33, 7 }, { 33, 8 }, { 33, 9 }, { 33, 15 }, { 33, 16 }, { 33, 17 }, { 33, 1+cs/2 }, { 33, cs-34 }, { 33, cs -33 },

        { 63, 1 }, { 63, 2 }, { 63, 7 }, { 63, 8 }, { 63, 9 }, { 63, 15 }, { 63, 16 }, { 63, 17 }, { 63, 1+cs/2 }, { 63, cs-64 }, { 63, cs -63 },
        { 64, 1 }, { 64, 2 }, { 64, 7 }, { 64, 8 }, { 64, 9 }, { 64, 15 }, { 64, 16 }, { 64, 17 }, { 64, 1+cs/2 }, { 64, cs-65 }, { 64, cs -64 },
        { 65, 1 }, { 65, 2 }, { 65, 7 }, { 65, 8 }, { 65, 9 }, { 65, 15 }, { 65, 16 }, { 65, 17 }, { 65, 1+cs/2 }, { 65, cs-66 }, { 65, cs -65 },

        {127, 1 }, {127, 2 }, {127, 7 }, {127, 8 }, {127, 9 }, {127, 15 }, {127, 16 }, {127, 17 }, {127, 1+cs/2 }, {127, cs-128}, {127, cs -127},
        {128, 1 }, {128, 2 }, {128, 7 }, {128, 8 }, {128, 9 }, {128, 15 }, {128, 16 }, {128, 17 }, {128, 1+cs/2 }, {128, cs-129}, {128, cs -128},
        {129, 1 }, {129, 2 }, {129, 7 }, {129, 8 }, {129, 9 }, {129, 15 }, {129, 16 }, {129, 17 }, {129, 1+cs/2 }, {129, cs-130}, {129, cs -129},

        { cs-15, 1 }, { cs-15, 2 }, { cs-15, 7 }, { cs-15, 8 }, { cs-15, 9 }, { cs-15, 15-1 }, { cs-15, 15 },
        { cs-16, 1 }, { cs-16, 2 }, { cs-16, 7 }, { cs-16, 8 }, { cs-16, 9 }, { cs-16, 16-1 }, { cs-16, 16 },
        { cs-17, 1 }, { cs-17, 2 }, { cs-17, 7 }, { cs-17, 8 }, { cs-17, 9 }, { cs-17, 17-1 }, { cs-17, 17 },
      };

      for(auto test : offset_readSizes) {

        int sampleOffset  (test.offset);
        int sampleReadSize(test.readSize);

        // ReadRaw values
        unsigned offset(sampleOffset * ddcFactor);
        unsigned readSize(sampleReadSize * ddcFactor);

        //----------------------------------------------------------
        // pins
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());

          FloatM2D dataM2DAct(numPins, readSize, -999.0);

          // Validate parameters
          unsigned numPointsToRead(0);
          if(ComputeNumPointsToRead(waveform, pinML[pin_index], UnsignedM(offset), readSize, dataM2DAct, numPointsToRead) == true)
            continue;

          // Get the offset slice
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1)); // FIXME can this be reference?

          VERBOSE(ReadRaw(pinML[pin_index], waveform, FloatM(offset), readSize, dataM2DAct, pin_index));

          // Check the results
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages, LoopCount, and Offset";
  if(!utpAverage_Averages_Loops_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Conduct test at least once with one site and one pin to reach serialPinLoopHwMode
    std::vector<Sites> sites  = { SITE_1, ActiveSites };
    std::vector<PinML> pinMLs = { Dig_OddA, pinML };

    for(auto site : sites) {
      SiteSetRestore siteSetRestore(site);

      for(auto testPinML : pinMLs) {

        // Constants
        const int numTestPins(testPinML.GetNumPins());
        const unsigned captureSize(128); // meets min and mod restrictions
        const unsigned sampleOffset(19);
        const int sampleReadSize(410); // Read over a loop boundary
        const unsigned loopCount(7);
        const UnsignedM loopCountM(loopCount);
        const unsigned utpAverages(5);
        const UnsignedM utpAveragesM(utpAverages);
        const double voltageInc = (maxVoltage - minVoltage)/19; // use voltage increment that is unique per subtest
        const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

        StringS syncTableName("SyncTableNotShared");
        StringS syncRefName  ("SyncRowNotSharedAPins");
        PinML sourcePin      ("SysTrigOutNotShared");

        //--------------------------------------------------------------------------
        // Test Initialization
        UnitTestSetupObjects syncTableNotShared(syncTableName);
        VERBOSE_CHECK(syncTableNotShared.Valid());

        //--------------------------------------------------------------------------
        // Connect triggers
        VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
        VERBOSE(ConnectTrigger(testPinML, syncRefName));

        //--------------------------------------------------------------------------
        for (int i(0); i < 2; ++i) {
          bool isComplex((i == 0) ? false : true);
          unsigned ddcFactor(isComplex ? 2 : 1);
          UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
          unsigned decimationRatio(isComplex ? 2 : 1);
          UnsignedM decimationRatioM(decimationRatio);

          // Downconversion
          if(isComplex) {
            UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
          }
          else {
            UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
            VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
          }

          // DefineWaveform
          DefineWaveform defineWaveform (waveNameS, testPinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
          UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
          VERBOSE_CHECK(waveform != NULL);

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, testPinML, StringM1D(numTestPins, waveNameS)));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, testPinML, 2));

          // Set timeout
          double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
          dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

          // Start to arm the capture
          delayMgr->WaitForSystem();
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, testPinML, 1));

          // Send out a trigger for each loop
          const double delayBetweenTriggers(timeOutSec);
          for (int j(0); j < loopCount; ++j) {
            SYS.GenerateTrigger(sourcePin);
            TIME.Wait(delayBetweenTriggers);
          }

          // Wait and Stop to set DIG_CAPTURE_CNT
          BoolM1D	actWaitValM1D(numTestPins), expWaitValM1D(numTestPins, false);
          VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, testPinML, actWaitValM1D));
          VERBOSE_CHECK(checkEqual(testPinML, expWaitValM1D, actWaitValM1D)); // should not timeout
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, testPinML, UTL_GENERIC_STRUCT()));

          // Build up the loadCapMemArbDataVec
          double progVoltage = minVoltage;
          std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
          LoadCapMemArbData loadCapMemArbData;
          loadCapMemArbData.numSamples = captureSize;
          loadCapMemArbData.holdCount = 1;
          loadCapMemArbData.iStep = +4*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
          loadCapMemArbData.qStep = -8*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

          for (int j(0); j < utpAverages*loopCount; ++j) {
            loadCapMemArbData.vi = +progVoltage;
            loadCapMemArbData.vq = -progVoltage;
            loadCapMemArbDataVec.push_back(loadCapMemArbData);
            progVoltage += voltageInc;
            if (progVoltage > 1.0)
              progVoltage -= (maxVoltage - minVoltage);
          }

          // Fill capture memory with known values
          LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(testPinML, loadCapMemArbDataVec, isComplex);
          if(loadCaptureMemoryArbitrary.IsError())
            continue;

          // Get the expected averaged values
          FloatM2D averagedDataM2D; // size is doubled for complex
          if(false == AverageArbitraryValues(testPinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
            continue;

          // ReadRaw values
          unsigned offset(sampleOffset * ddcFactor);
          unsigned readSize(sampleReadSize * ddcFactor);

          //----------------------------------------------------------
          // pins
          for (int pin_index(0); pin_index < numTestPins; ++pin_index) {
            std::stringstream breakpointStr;
            breakpointStr << subTestStr.str()
                          << " isComplex " << isComplex
                          << " loopCount " << loopCount
                          << " utpAverages " << utpAverages
                          << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                          << " offset " << offset
                          << " readSize " << readSize
                          << " pin_index " << pin_index;
            subTestHeader(breakpointStr.str());

            FloatM2D dataM2DAct(numPins, readSize, -999.0);

            // Validate parameters
            unsigned numPointsToRead(0);
            if(ComputeNumPointsToRead(waveform, pinML[pin_index], UnsignedM(offset), readSize, dataM2DAct, numPointsToRead) == true)
              continue;
            
            // Get the offset slice
            FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1)); // FIXME can this be reference?

            VERBOSE(ReadRaw(pinML[pin_index], waveform, FloatM(offset), readSize, dataM2DAct, pin_index));

            // Check the results
            VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          }
        }
        // put back to initial state, init clk subsystem
        VERBOSE(InitAtEndOfTestBlock());
      }
    }
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test UTP Average for Mod2 FW
//------------------------------------------------------------------------------
TEST(UtpAverageMod2)
{
  PrintTestName();

  if (false == isMod2) {
    std::cout << "Firmware is not mod 2. Skipping test." << std::endl;
    return;
  }

  // Tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("UtpAverage");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const int numPins(pinML.GetNumPins());
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const FloatM1D Carrier(numPins, 999.0);
  const FloatM1D IF(numPins, 0.0);
  const double maxVoltage = +1.0;
  const double minVoltage = -1.0;

  //--------------------------------------------------------------------------
  // Test variables

  // Subtest enables
  bool utpAverageMod2_CaptureSize_Enable(true);
  bool utpAverageMod2_Averages_Enable(true);
  bool utpAverageMod2_Loops_Enable(true);
  bool utpAverageMod2_Offset_Enable(true);
  bool utpAverageMod2_Averages_Loops_Offset_Enable(true);

  std::stringstream subTestStr;

  // ---------------------------------------------------------------------------
  // Test Initialization
  // ---------------------------------------------------------------------------

  // Enable UTP Sync for the duration of the test
  const bool utpEnable(true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(utpEnable ? 1 : 0);

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Capture Size mod2";
  if(!utpAverageMod2_CaptureSize_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const unsigned loopCount(1);
    const UnsignedM loopCountM(loopCount);
    const unsigned utpAverages(1);
    const UnsignedM utpAveragesM(utpAverages);
    const unsigned maxSamplesSize(65536); // 64k
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    std::vector<LoadCapMemArbData> loadCapMemArbDataVec = {
      { +1.0, -1.0, 128 } // Only need 1 voltage for utpAverages = 1, numSamples updated per test
    };

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned testMaxSamples(maxSamplesSize - (isComplex ? 1 : 2));
      std::vector<unsigned> captureSizes = { 128, 1024, 16384, testMaxSamples/ddcFactor }; // Adjusted below for mod1 mod2

      //------------------------------------------------------------------------
      for (auto captureSize : captureSizes) {

        captureSize = ComputeCaptureSize(isComplex, captureSize); // check for min and mod restrictions
        captureSize += isComplex ? 1 : 2; // Adjust to meet the Mod2 requirement but not mod 16 or mod 32
        unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset

        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time

        std::stringstream testStr;
        testStr << subTestStr.str()
                << " isComplex " << isComplex
                << " loopCount " << loopCount
                << " utpAverages " << utpAverages
                << " captureSize " << captureSize
                << " offset " << offset
                << " readSize " << readSize
                << " timeOutSec " << timeOutSec;
        VERBOSE_TEXT(std::cout << testStr.str() << std::endl);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
        VERBOSE_CHECK(waveform != NULL);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        loadCapMemArbDataVec[0].numSamples = captureSize;
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << testStr.str() << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages mod2";
  if(!utpAverageMod2_Averages_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const unsigned loopCount(1);
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/5; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    unsigned captureSize(ComputeCaptureSize(false, 130)); // is mod 2 and not mod 16

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxAverages(65535);
      std::vector<unsigned> numAverages = { 2, 3, 15, 16, 17, unsigned(maxAverages/captureSize/ddcFactor) };

      //------------------------------------------------------------------------
      for (auto utpAverages : numAverages) {
        UnsignedM utpAveragesM(utpAverages);

        // Build up the loadCapMemArbDataVec
        double progVoltage = minVoltage;
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        loadCapMemArbData.holdCount = 4;
        loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
        loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

        for (int j(0); j < utpAverages; ++j) {
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);
          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
        VERBOSE_CHECK(waveform != NULL);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        // Start, Wait, and Stop to set DIG_CAPTURE_CNT
        delayMgr->WaitForSystem();
        BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          // VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
          CHECK_CLOSE(dataM1DExp, dataM2DAct[pin_index], tolerance);
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Loop Count mod2";
  if(!utpAverageMod2_Loops_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned offset(0);
    const UnsignedM offsetM(offset);
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    StringS syncTableName("SyncTableNotShared");
    StringS syncRefName  ("SyncRowNotSharedAPins");
    PinML sourcePin      ("SysTrigOutNotShared");

    // Variables
    const int captureSize(ComputeCaptureSize(true, 130));  // is mod 2 and not mod 16
    const int utpAverages(2);
    const UnsignedM utpAveragesM(utpAverages);
    const double voltageInc = (maxVoltage - minVoltage)/29; // use voltage increment that is unique per subtest
    //--------------------------------------------------------------------------
    // Test Initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    //--------------------------------------------------------------------------
    // Connect triggers
    VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
    VERBOSE(ConnectTrigger(pinML, syncRefName));

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      const unsigned maxLoops(227); // need to constrain sim to 227 to avoid LoadCaptureMemoryArbitrary error after padding
      const std::vector<unsigned> numLoops = { 2, 5, 13, maxLoops };

      //------------------------------------------------------------------------
      for (auto loopCount : numLoops) {

        UnsignedM loopCountM(loopCount);

        // DefineWaveform
        DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
        UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
        VERBOSE_CHECK(waveform != NULL);

        // Prepare
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

        // Set timeout
        double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
        dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

        BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);

        // Start to arm the capture
        delayMgr->WaitForSystem();
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

        // Send the triggers
        const double delayBetweenTriggers(timeOutSec);
        for (int j(0); j < loopCount; ++j) {
          SYS.GenerateTrigger(sourcePin);
          TIME.Wait(delayBetweenTriggers);
        }

        // Wait for the capture and check for timeout and Stop
        VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
        VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

        // Build up the loadCapMemArbDataVec
        std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
        double progVoltage = minVoltage;
        LoadCapMemArbData loadCapMemArbData;
        loadCapMemArbData.numSamples = captureSize;
        for (int j(0); j < utpAverages*loopCount; ++j) { // unique voltages per average and per loop
          loadCapMemArbData.vi = +progVoltage;
          loadCapMemArbData.vq = -progVoltage;
          loadCapMemArbDataVec.push_back(loadCapMemArbData);

          progVoltage += voltageInc;
          if (progVoltage > 1.0)
            progVoltage -= (maxVoltage - minVoltage);
        }

        // Fill capture memory with known values
        LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
        if(loadCaptureMemoryArbitrary.IsError())
          continue;

        // Get the expected averaged values
        FloatM2D averagedDataM2D; // size is doubled for complex
        if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
          continue;

        // ReadRaw and check close
        unsigned readSize = loopCount * captureSize * ddcFactor; // read entire capture with 0 offset
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Offsets mod2";
  if(!utpAverageMod2_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const unsigned utpAverages(1);
    const UnsignedM utpAveragesM(utpAverages);
    const unsigned loopCount = 1;
    const UnsignedM loopCountM(loopCount);
    const double voltageInc = (maxVoltage - minVoltage)/13; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    // Variables
    const unsigned captureSize(ComputeCaptureSize(true, 1026)); // is mod 2 and not mod 16

    //--------------------------------------------------------------------------
    for (int i(0); i < 2; ++i) {
      bool isComplex((i == 0) ? false : true);
      unsigned ddcFactor(isComplex ? 2 : 1);
      UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
      unsigned decimationRatio(isComplex ? 2 : 1);
      UnsignedM decimationRatioM(decimationRatio);

      // Downconversion
      if(isComplex) {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }
      else {
        UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
        VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
      }

      // DefineWaveform
      DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
      UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
      VERBOSE_CHECK(waveform != NULL);

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Set timeout
      double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Start, Wait, and Stop to set DIG_CAPTURE_CNT
      delayMgr->WaitForSystem();
      BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

      // Build up the loadCapMemArbDataVec
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      double progVoltage = minVoltage;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 4;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB/4.0; // step down

      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage;
        loadCapMemArbData.vq = -progVoltage;
        loadCapMemArbDataVec.push_back(loadCapMemArbData);

        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      // Fill capture memory with known values
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
      if(loadCaptureMemoryArbitrary.IsError())
        continue;

      // Get the expected averaged values
      FloatM2D averagedDataM2D; // size is doubled for complex
      if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
        continue;

      // Setup the offset/readSize pairs to test
      struct offset_readSize
      {
        unsigned offset, readSize;
      };

      unsigned cs(captureSize); // short name for these structs
      std::vector<offset_readSize> offset_readSizes = {
        {  1, 1 }, {  1, 2 }, {  1, 7 }, {  1, 8 }, {  1, 9 }, {  1, 15 }, {  1, 16 }, {  1, 17 }, {  1, 1+cs/2 }, {  1, cs -2 }, {  1, cs - 1 },
        {  2, 1 }, {  2, 2 }, {  2, 7 }, {  2, 8 }, {  2, 9 }, {  2, 15 }, {  2, 16 }, {  2, 17 }, {  2, 1+cs/2 }, {  2, cs -3 }, {  2, cs - 2 },
        {  3, 1 }, {  3, 2 }, {  3, 7 }, {  3, 8 }, {  3, 9 }, {  3, 15 }, {  3, 16 }, {  3, 17 }, {  3, 1+cs/2 }, {  3, cs -4 }, {  3, cs - 3 },

        {  7, 1 }, {  7, 2 }, {  7, 7 }, {  7, 8 }, {  7, 9 }, {  7, 15 }, {  7, 16 }, {  7, 17 }, {  7, 1+cs/2 }, {  7, cs -8 }, {  7, cs - 7 },
        {  8, 1 }, {  8, 2 }, {  8, 7 }, {  8, 8 }, {  8, 9 }, {  8, 15 }, {  8, 16 }, {  8, 17 }, {  8, 1+cs/2 }, {  8, cs -9 }, {  8, cs - 8 },
        {  9, 1 }, {  9, 2 }, {  9, 7 }, {  9, 8 }, {  9, 9 }, {  9, 15 }, {  9, 16 }, {  9, 17 }, {  9, 1+cs/2 }, {  9, cs-10 }, {  9, cs - 9 },

        { 15, 1 }, { 15, 2 }, { 15, 7 }, { 15, 8 }, { 15, 9 }, { 15, 15 }, { 15, 16 }, { 15, 17 }, { 15, 1+cs/2 }, { 15, cs-16 }, { 15, cs -15 },
        { 16, 1 }, { 16, 2 }, { 16, 7 }, { 16, 8 }, { 16, 9 }, { 16, 15 }, { 16, 16 }, { 16, 17 }, { 16, 1+cs/2 }, { 16, cs-17 }, { 16, cs -16 },
        { 17, 1 }, { 17, 2 }, { 17, 7 }, { 17, 8 }, { 17, 9 }, { 17, 15 }, { 17, 16 }, { 17, 17 }, { 17, 1+cs/2 }, { 17, cs-18 }, { 17, cs -17 },

        { 31, 1 }, { 31, 2 }, { 31, 7 }, { 31, 8 }, { 31, 9 }, { 31, 15 }, { 31, 16 }, { 31, 17 }, { 31, 1+cs/2 }, { 31, cs-32 }, { 31, cs -31 },
        { 32, 1 }, { 32, 2 }, { 32, 7 }, { 32, 8 }, { 32, 9 }, { 32, 15 }, { 32, 16 }, { 32, 17 }, { 32, 1+cs/2 }, { 32, cs-33 }, { 32, cs -32 },
        { 33, 1 }, { 33, 2 }, { 33, 7 }, { 33, 8 }, { 33, 9 }, { 33, 15 }, { 33, 16 }, { 33, 17 }, { 33, 1+cs/2 }, { 33, cs-34 }, { 33, cs -33 },

        { 63, 1 }, { 63, 2 }, { 63, 7 }, { 63, 8 }, { 63, 9 }, { 63, 15 }, { 63, 16 }, { 63, 17 }, { 63, 1+cs/2 }, { 63, cs-64 }, { 63, cs -63 },
        { 64, 1 }, { 64, 2 }, { 64, 7 }, { 64, 8 }, { 64, 9 }, { 64, 15 }, { 64, 16 }, { 64, 17 }, { 64, 1+cs/2 }, { 64, cs-65 }, { 64, cs -64 },
        { 65, 1 }, { 65, 2 }, { 65, 7 }, { 65, 8 }, { 65, 9 }, { 65, 15 }, { 65, 16 }, { 65, 17 }, { 65, 1+cs/2 }, { 65, cs-66 }, { 65, cs -65 },

        {127, 1 }, {127, 2 }, {127, 7 }, {127, 8 }, {127, 9 }, {127, 15 }, {127, 16 }, {127, 17 }, {127, 1+cs/2 }, {127, cs-128}, {127, cs -127},
        {128, 1 }, {128, 2 }, {128, 7 }, {128, 8 }, {128, 9 }, {128, 15 }, {128, 16 }, {128, 17 }, {128, 1+cs/2 }, {128, cs-129}, {128, cs -128},
        {129, 1 }, {129, 2 }, {129, 7 }, {129, 8 }, {129, 9 }, {129, 15 }, {129, 16 }, {129, 17 }, {129, 1+cs/2 }, {129, cs-130}, {129, cs -129},

        { cs-15, 1 }, { cs-15, 2 }, { cs-15, 7 }, { cs-15, 8 }, { cs-15, 9 }, { cs-15, 15-1 }, { cs-15, 15 },
        { cs-16, 1 }, { cs-16, 2 }, { cs-16, 7 }, { cs-16, 8 }, { cs-16, 9 }, { cs-16, 16-1 }, { cs-16, 16 },
        { cs-17, 1 }, { cs-17, 2 }, { cs-17, 7 }, { cs-17, 8 }, { cs-17, 9 }, { cs-17, 17-1 }, { cs-17, 17 },
      };

      for(auto test : offset_readSizes) {

        int sampleOffset  (test.offset);
        int sampleReadSize(test.readSize);

        if((sampleOffset+sampleReadSize) > captureSize) {
          std::ostringstream stm;
          stm << "offset+readSize (" << sampleOffset << " + " << sampleReadSize << " = " << (sampleOffset+sampleReadSize) << ")"
              << " must be less than or equal to captureSize " << captureSize;
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, stm.str().c_str());
          continue;
        }

        // ReadRaw and check close
        unsigned offset(sampleOffset * ddcFactor);
        unsigned readSize(sampleReadSize * ddcFactor);
        for (int pin_index(0); pin_index < numPins; ++pin_index) {
          std::stringstream breakpointStr;
          breakpointStr << subTestStr.str()
                        << " isComplex " << isComplex
                        << " loopCount " << loopCount
                        << " utpAverages " << utpAverages
                        << " captureSize*ddcFactor " << (captureSize*ddcFactor)
                        << " offset " << offset
                        << " readSize " << readSize
                        << " pin_index " << pin_index;
          subTestHeader(breakpointStr.str());
          FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1)); // Get the offset slice
          FloatM2D dataM2DAct(numPins, readSize, -999.0);
          VERBOSE(ReadRaw(pinML[pin_index], waveform, FloatM(offset), readSize, dataM2DAct, pin_index));
          VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
        }
      }
    }
    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  subTestStr.str("");
  subTestStr << "Verify Averaging Over Averages, LoopCount, and Offset mod2";
  if(!utpAverageMod2_Averages_Loops_Offset_Enable)
    std::cout << "Skipping subtest " << subTestStr.str() << std::endl;
  else {
    subTestHeader(subTestStr.str());
    ExecutionTime executionTime(subTestStr.str());

    // Constants
    const double voltageInc = (maxVoltage - minVoltage)/19; // use voltage increment that is unique per subtest
    const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

    StringS syncTableName("SyncTableNotShared");
    StringS syncRefName  ("SyncRowNotSharedAPins");

    // Averages and LoopCount
    std::set<u_int32_t> utpAveragesSet = { 1, 2, 9 };
    std::set<u_int32_t> loopsSet = { 1, 2, 7 };

    // Conduct test at least once with one site and one pin to reach serialPinLoopHwMode
    std::vector<Sites> sites  = { SITE_1, ActiveSites };
    std::vector<PinML> pinMLs = { Dig_OddA, pinML };

    //--------------------------------------------------------------------------
    // Test Initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    //--------------------------------------------------------------------------
    // Sites
    for(auto site : sites) 
    {
      SiteSetRestore siteSetRestore(site);

      //------------------------------------------------------------------------
      // PinMLs
      for(auto testPinML : pinMLs) 
      {
        const int numTestPins(testPinML.GetNumPins());
        PinML sourcePin      ("SysTrigOutNotShared");

        // Connect triggers
        VERBOSE(SYS.ConnectSyncRef(sourcePin, syncRefName, SYNC_REF_SOURCE_CPU));
        VERBOSE(ConnectTrigger(testPinML, syncRefName));

        //----------------------------------------------------------------------
        // real/complex
        for(int c(0); c <= 1; ++c) 
        {
          bool isComplex((c == 0) ? false : true);
          u_int32_t mod(isComplex ? 1 : 2);
          unsigned ddcFactor(isComplex ? 2 : 1);
          UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
          unsigned decimationRatio(isComplex ? 2 : 1);
          UnsignedM decimationRatioM(decimationRatio);

          //--------------------------------------------------------------------
          // capture size
          std::set<u_int32_t> captureSizeSet = { 128, 128+mod, 256-mod, 256, 256+mod }; // DIG_CAPTURE_SZ
          for(auto captureSize : captureSizeSet) 
          {
            //------------------------------------------------------------------
            // UTP Averages
            for(auto utpAverages : utpAveragesSet) 
            {
              const UnsignedM utpAveragesM(utpAverages);

              //----------------------------------------------------------------
              // Loops
              for(auto loopCount : loopsSet) 
              {
                const UnsignedM loopCountM(loopCount);
                u_int32_t captureTotal(captureSize*loopCount);

                // Downconversion
                if(isComplex) {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }
                else {
                  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
                  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, testPinML, downConversionStruct));
                }

                // DefineWaveform
                DefineWaveform defineWaveform (waveNameS, testPinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);
                UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));
                VERBOSE_CHECK(waveform != NULL);

                // Prepare
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, testPinML, StringM1D(numTestPins, waveNameS)));
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, testPinML, 2));

                // Set timeout
                double timeOutSec(1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate)); // 25% greater than expected capture time
                dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

                // Start to arm the capture
                delayMgr->WaitForSystem();
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, testPinML, 1));

                // Send out a trigger for each loop
                const double delayBetweenTriggers(timeOutSec);
                for (int j(0); j < loopCount; ++j) {
                  SYS.GenerateTrigger(sourcePin);
                  TIME.Wait(delayBetweenTriggers);
                }

                // Wait and Stop to set DIG_CAPTURE_CNT
                BoolM1D	actWaitValM1D(numTestPins), expWaitValM1D(numTestPins, false);
                VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, testPinML, actWaitValM1D));
                VERBOSE_CHECK(checkEqual(testPinML, expWaitValM1D, actWaitValM1D)); // should not timeout
                VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, testPinML, UTL_GENERIC_STRUCT()));

                // Build up loadCapMemArbDataVec
                double progVoltage = minVoltage;
                std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
                LoadCapMemArbData loadCapMemArbData;
                loadCapMemArbData.holdCount = 1;
                loadCapMemArbData.numSamples = captureSize;
                loadCapMemArbData.iStep = +4*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
                loadCapMemArbData.qStep = -8*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

                for (int j(0); j < utpAverages*loopCount; ++j) {
                  loadCapMemArbData.vi = +progVoltage;
                  loadCapMemArbData.vq = -progVoltage;
                  loadCapMemArbDataVec.push_back(loadCapMemArbData);
                  progVoltage += voltageInc;
                  if (progVoltage > 1.0)
                    progVoltage -= (maxVoltage - minVoltage);
                }

                // Fill capture memory with known values
                LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(testPinML, loadCapMemArbDataVec, isComplex);
                if(loadCaptureMemoryArbitrary.IsError())
                  continue;

                // Get the expected averaged values
                FloatM2D averagedDataM2D; // size is doubled for complex
                if(false == AverageArbitraryValues(testPinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
                  continue;

                //--------------------------------------------------------------
                // Test sampleOffset and sampleReadSize
                struct offset_readSize
                {
                  u_int32_t offset, readSize;
                };

                u_int32_t ct(captureTotal); // short name for these structs
                std::vector<offset_readSize> offset_readSizes = 
                {
                  {  0, 1 }, {  0, 2 }, {  0, 3 }, {  0, 31 }, {  0, 32 }, {  0, 33 },
                  {  1, 1 }, {  1, 2 }, {  1, 3 }, {  1, 31 }, {  1, 32 }, {  1, 33 },

                  { ct-3, 1 }, { ct-3, 2 }, { ct-3, 3 },
                  { ct-2, 1 }, { ct-2, 2 },
                  { ct-1, 1 },
                };

                for(auto test : offset_readSizes) 
                {
                  // User values
                  u_int32_t sampleOffset  (test.offset);
                  u_int32_t sampleReadSize(test.readSize);

                  // ReadRaw values
                  u_int32_t offset(sampleOffset * ddcFactor);
                  u_int32_t readSize(sampleReadSize * ddcFactor);

                  //----------------------------------------------------------
                  // pins
                  for (int pin_index(0); pin_index < numTestPins; ++pin_index) {
                    std::stringstream breakpointStr;
                    breakpointStr << subTestStr.str() 
                                  << ", isComplex, " << isComplex
                                  << ", numTestPins, " << numTestPins
                                  << ", pin_index, " << pin_index
                                  << ", captureSize, " << captureSize
                                  << ", utpAverages, " << utpAverages
                                  << ", loopCount, " << loopCount
                                  << ", sampleOffset, " << sampleOffset
                                  << ", sampleReadSize, " << sampleReadSize
                                  << ", captureTotal, " << captureTotal;

                    subTestHeader(breakpointStr.str());

                    // Call ReadRaw with the offset and readSize
                    FloatM2D dataM2DAct(numTestPins, readSize, -999.0);

                    // Validate test parameters
                    unsigned numPointsToRead(0);
                    if(ComputeNumPointsToRead(waveform, testPinML[pin_index], UnsignedM(offset), readSize, dataM2DAct, numPointsToRead) == true)
                      continue;

                    // Get the offset slice
                    FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(offset, offset + readSize - 1));
                    
                    VERBOSE(ReadRaw(testPinML[pin_index], waveform, UnsignedM(offset), readSize, dataM2DAct, pin_index));
                    
                    // Check the results
                    VERBOSE_CHECK(checkClosePinM(testPinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
                  }
                }
              }
            }
          }
        }
      }
    }

    // put back to initial state, init clk subsystem
    VERBOSE(InitAtEndOfTestBlock());
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Cross Segment Sync
//------------------------------------------------------------------------------
TEST(CrossSegmentSync)
{
  PrintTestName();

  //----------------------------------------------------------------------------
  // Test control parameters
  //
  // UTL_DSP_PR_CROSS_SEGMENT_STATUS    = { true, false } per slot 2 slots
  // UTL_DSP_PR_ENABLE_UTP_SYNC         = { true, false } per chan 4 chans per slot
  // UTL_DSP_PR_TRIGGER_STATUS_START    = { ON, OFF }     per chan 4 chans per slot // ON->sync bus, OFF->CPU
  // UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE = { ON, OFF }     per chan 4 chans per slot // if OFF then Sync bus or CPU
  // SyncLines homogeneous              = { true, false }
  // Trigger type homogeneous           = { true, false }
  // StartPins a subset of PreparedPins = { true, false }

  // Test evaluations
  //
  // DIG_XSEG_CTL_START_MASTER
  //   0 This Sailboat FPGA is not the Master
  //   1 This Sailboat FPGA is the Master
  //
  // DIG_XSEG_CTL_START_MASTER_SRC
  //   0  Channel 1 sync bus       start trigger
  //   1  Channel 1 CPU            start trigger
  //   2  Channel 1 power envelope start trigger
  //   3  Channel 2 sync bus       start trigger
  //   4  Channel 2 CPU            start trigger
  //   5  Channel 2 power envelope start trigger
  //
  // DIG_XSEG_CTL_UTP_SYNC // write only field not tested
  //  0 if UTL_DSP_PR_ENABLE_UTP_SYNC is FALSE
  //  1 if UTL_DSP_PR_ENABLE_UTP_SYNC is TRUE
  //
  // DIG_CONTROL_XSEG_START_EN
  //   0 Do not use the cross-segment start trigger.
  //   1 Use the cross-segment start trigger.

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  // instance slot name      site chan    seg seg_chan
  // -------- ---- --------- ---- ------- --- --------
  //     0     13  Dig_OddA    1  DIG_1_A  1     1
  //     2     13  Dig_EvenA   1  DIG_2_A  1     2
  //     4     13  Dig_OddA    2  DIG_3_A  2     1
  //     6     13  Dig_EvenA   2  DIG_4_A  2     2
  //     8     14  Dig_OddA    3  DIG_1_A  1     1
  //    10     14  Dig_EvenA   3  DIG_2_A  1     2
  //    12     14  Dig_OddA    4  DIG_3_A  2     1
  //    14     14  Dig_EvenA   4  DIG_4_A  2     2

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("CrossSegmentSync");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const int numPins(pinML.GetNumPins());
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const UnsignedM decimationRatioM(1);
  const unsigned loopCount(1);
  const UnsignedM loopCountM(loopCount);
  const unsigned utpAverages(1);
  const UnsignedM utpAveragesM(utpAverages);
  const FloatM1D Carrier(numPins, 999.0);
  const FloatM1D IF(numPins, 0.0);
  const unsigned captureSize(128);
  const unsigned offset(0);
  const UnsignedM offsetM(offset);
  const UTL_COMPLEX_OR_REAL complexOrReal(UTL_REAL);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  //--------------------------------------------------------------------------
  // Test variables
  std::stringstream subTestStr;

  // ---------------------------------------------------------------------------
  // Test Initialization
  // ---------------------------------------------------------------------------
  // Disable DDC for the duration of the test
  UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));

  // Get the set of Slots and Uids (segment IDs)
  typedef std::map<int, std::set<int> > UidsPerSlot;
  UidsPerSlot uidsPerSlot;

  utl_IPinML ipins = UTL_GetInternalPinML(pinML);
  for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
    utl_PinSRec const &pinSRec(*pinItr);
    int slot(pinSRec.GetBoardSlot());
    int uid(pinSRec.GetTesterBusResourceItem().getRegisterBus().getUid());
    uidsPerSlot[slot].insert(uid);
  }

  CHECK_EQUAL(2, uidsPerSlot.size()); // 2 slots
  int firstSlot (uidsPerSlot.begin()->first);

  for(auto itr(uidsPerSlot.begin()), etr(uidsPerSlot.end()); itr != etr; ++itr) {
    CHECK_EQUAL(2, itr->second.size()); // 2 segments per slot
  }

  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

  // ---------------------------------------------------------------------------
  // Test execution
  // ---------------------------------------------------------------------------

  // -------------------------------------------------------------------------
  {
    subTestStr.str("");
    subTestStr << "Verify Xseg over different homogenous trigger connections";
    subTestHeader(subTestStr.str());

    // SubTest Constants
    const StringS syncTableName("SyncTableShared"); // use shared to force use of a single syncLine
    const StringS syncRefName  ("SyncRowSharedAPins");
    const PinML sourcePin      ("SysTrigOutShared");

    enum Trig { CPU, SyncBus, Env };
    std::vector<Trig> TriggerTypes = { CPU, SyncBus, Env };

    // SubTest initialization
    UnitTestSetupObjects syncTableShared(syncTableName);
    VERBOSE_CHECK(syncTableShared.Valid());

    //--------------------------------------------------------------------------
    // SubTest execution

    // Test different combinations of CrossSegmentStatus per slot
    for(unsigned slotEnable(0x0); slotEnable <= 0x3; ++ slotEnable) { // 00, 01, 10, 11
      utl_IPinML ipins = UTL_GetInternalPinML(pinML);
      for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        utl_PinSRec const &pinSRec(*pinItr);
        unsigned slot(pinSRec.GetBoardSlot());
        unsigned instance(pinSRec.GetInstance());
        if((slot == firstSlot) && (slotEnable & 0x1) ||
           (slot != firstSlot) && (slotEnable & 0x2))
          WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance] = true; // FIXME
        else
          WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance] = false; // FIXME
      }

      // Test different homogenous trigger types
      for(auto triggerType : TriggerTypes) {

        switch(triggerType) {
        case CPU:
          // No trigger connection
          break;
        case SyncBus:
          {
            // Just use simple legal trigger start values
            SYS.ConnectSyncRef(sourcePin, syncRefName,SYNC_REF_SOURCE_CPU);
            ConnectTrigger(pinML, syncRefName);
          }
          break;
        case Env:
          {
            // Just use simple legal envelope trigger values
            unsigned powerRatio(1);
            unsigned powerWindow(96);
            unsigned powerHold(16);
            double rfCalfactor(0.0);
            bool filterTypeFreq(false);
            double filterParam = ConvertEnvelopeTriggerSamplesToSecs(captureSize, sampleRate, powerRatio);
            SetEnvelopeTriggerLevel(pinML, FloatM(minThresholdDbm), FloatS(filterParam), DSPTriggerEventS(DSP_TRIGGER_RISING), FloatM(rfCalfactor), BoolS(filterTypeFreq));
            ConnectEnvelopeTrigger(pinML);
            SetMeasureEnvelopePower(pinML, powerWindow, powerHold, powerRatio);
          }
          break;
        default:
          CHECK(false);
          continue;
        };

        // Enable/Disable UTP Sync
        //--------------------------------------------------------------------------
        for (int utpSync = 1; utpSync >= 0; --utpSync) {

          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, bool(utpSync))));

          // Prepare
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

          // Start in order to set Cross Segment Sync registers
          delayMgr->WaitForSystem();
          VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
          // No need to Wait for capture

          // Read registers per-pin
          utl_IPinML iPins = UTL_GetInternalPinML (pinML);
          for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
            reg.setResource((*piter).GetTesterBusResourceItem());

            utl_PinSRec const &pinSRec(*piter);
            int instance = pinSRec.GetInstance();
            int uid = pinSRec.GetTesterBusResourceItem().getRegisterBus().getUid();
            int channel = pinSRec.GetBoardChannel();
            int site = pinSRec.GetSite();
            int slot = pinSRec.GetBoardSlot();

            bool isCrossSegmentStatus = WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance];

            unsigned digXsegCtl(reg.read(DIG_XSEG_CTL));
            unsigned digXsegCtl_startMasterSrc((digXsegCtl & DIG_XSEG_CTL_START_MASTER_SRC) >> DIG_XSEG_CTL_START_MASTER_SRC_OFFSET);
            unsigned digXsegCtl_startMaster   ((digXsegCtl & DIG_XSEG_CTL_START_MASTER)     >> DIG_XSEG_CTL_START_MASTER_OFFSET);
            // Note: DIG_XSEG_CTL_UTP_SYNC is a write-only field so it cannot be validated in an EUT

            unsigned digControl(reg.read(DIG_CONTROL));
            unsigned digControl_xsegStartEn   ((digControl & DIG_CONTROL_XSEG_START_EN)     >> DIG_CONTROL_XSEG_START_EN_OFFSET);

            int firstUid(*(uidsPerSlot.find(slot))->second.begin());
            std::ostringstream ss;
            ss << " triggerType " << ((triggerType == CPU) ? "CPU" : (triggerType == SyncBus) ? "SyncBus" : "Env" )
               << " isCrossSegmentStatus " << isCrossSegmentStatus
               << " utpSync " << utpSync
               << " PinName " << pinSRec.GetPinName()
               << " site " << site
               << " slot " << slot
               << " firstSlot " << firstSlot
               << " uid " << uid
               << " firstUid " << firstUid
               << " channel " << channel
               << " instance " << instance
               << std::endl
               << " reg.read(DIG_XSEG_CTL) 0x" << std::hex << digXsegCtl << std::dec
               << " digXsegCtl_startMaster " << digXsegCtl_startMaster
               << " digXsegCtl_startMasterSrc " << digXsegCtl_startMasterSrc
               << " reg.read(DIG_CONTROL) 0x" << std::hex << digControl << std::dec
               << " digControl_xsegStartEn " << digControl_xsegStartEn;
            VERBOSE_TEXT(std::cout << ss.str() << std::endl);

            switch(triggerType) {
            case CPU:
              if(isCrossSegmentStatus) {
                VERBOSE_CHECK(checkEqual(1, digControl_xsegStartEn));
                if(uid == firstUid)
                  VERBOSE_CHECK(checkEqual(1, digXsegCtl_startMaster));
                else
                  VERBOSE_CHECK(checkEqual(0, digXsegCtl_startMaster));
                if(digXsegCtl_startMaster == 1) {
                  VERBOSE_CHECK(checkEqual(true, (channel == 1) || (channel == 2))); // first segment channels
                  VERBOSE_CHECK(checkEqual(1, digXsegCtl_startMasterSrc)); // 1 = Channel 1 CPU start trigger
                }
              }
              else {
                VERBOSE_CHECK(checkEqual(0, digControl_xsegStartEn));
                VERBOSE_CHECK(checkEqual(0, digXsegCtl_startMaster));
              }
              break;
            case SyncBus:
              if(isCrossSegmentStatus) {
                VERBOSE_CHECK(checkEqual(1, digControl_xsegStartEn));
                if(uid == firstUid)
                  VERBOSE_CHECK(checkEqual(1, digXsegCtl_startMaster));
                else
                  VERBOSE_CHECK(checkEqual(0, digXsegCtl_startMaster));
                if(digXsegCtl_startMaster == 1) {
                  VERBOSE_CHECK(checkEqual(true, (channel == 1) || (channel == 2))); // first segment channels
                  VERBOSE_CHECK(checkEqual(0, digXsegCtl_startMasterSrc)); // 0 = Channel 1 sync bus start trigger
                }
              }
              else {
                VERBOSE_CHECK(checkEqual(0, digControl_xsegStartEn));
                VERBOSE_CHECK(checkEqual(0, digXsegCtl_startMaster));
              }
              break;
            case Env:
              VERBOSE_CHECK(checkEqual(0, digControl_xsegStartEn));
              VERBOSE_CHECK(checkEqual(0, digXsegCtl_startMaster));
              break;
            default:
              CHECK(false);
              continue;
            };
          }
        }

        // Disconnect triggers
        DisconnectTrigger(pinML, DSP_TRIGGER_START);
        DisconnectTrigger(pinML, DSP_TRIGGER_ENVELOPE_DETECTOR);

        // Initialize at end of test block
        VERBOSE(InitAtEndOfTestBlock());
      }
    }
  }

  // -------------------------------------------------------------------------
  {
    subTestStr.str("");
    subTestStr << "Verify Xseg disabled if SyncRef not shared";
    subTestHeader(subTestStr.str());

    // SubTest Constants
    const StringS syncTableName("SyncTableNotShared"); // use not shared to force use of a different syncLines
    const StringS syncRefName  ("SyncRowNotSharedAPins");
    const PinML sourcePin      ("SysTrigOutNotShared");

    // SubTest initialization
    UnitTestSetupObjects syncTableNotShared(syncTableName);
    VERBOSE_CHECK(syncTableNotShared.Valid());

    //--------------------------------------------------------------------------
    // SubTest execution

    // Enable CrossSegmentStatus for all slots
    utl_IPinML ipins = UTL_GetInternalPinML(pinML);
    for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      utl_PinSRec const &pinSRec(*pinItr);
      unsigned instance(pinSRec.GetInstance());
      WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance] = true; // FIXME
    }

    // Just use simple legal trigger start values
    SYS.ConnectSyncRef(sourcePin, syncRefName,SYNC_REF_SOURCE_CPU);
    ConnectTrigger(pinML, syncRefName);

    // Enable UTP Sync
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, bool(true))));

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Start in order to set Cross Segment Sync registers
    delayMgr->WaitForSystem();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    // No need to Wait in simulation

    // Read registers per-pin
    utl_IPinML iPins = UTL_GetInternalPinML (pinML);
    for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
      reg.setResource((*piter).GetTesterBusResourceItem());

      utl_PinSRec const &pinSRec(*piter);
      int instance = pinSRec.GetInstance();
      int uid = pinSRec.GetTesterBusResourceItem().getRegisterBus().getUid();
      int channel = pinSRec.GetBoardChannel();
      int site = pinSRec.GetSite();
      int slot = pinSRec.GetBoardSlot();

      bool isCrossSegmentStatus = WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance];

      unsigned digXsegCtl(reg.read(DIG_XSEG_CTL));
      unsigned digXsegCtl_startMasterSrc((digXsegCtl & DIG_XSEG_CTL_START_MASTER_SRC) >> DIG_XSEG_CTL_START_MASTER_SRC_OFFSET);
      unsigned digXsegCtl_startMaster   ((digXsegCtl & DIG_XSEG_CTL_START_MASTER)     >> DIG_XSEG_CTL_START_MASTER_OFFSET);
      // Note: DIG_XSEG_CTL_UTP_SYNC is a write-only field so it cannot be validated in an EUT

      unsigned digControl(reg.read(DIG_CONTROL));
      unsigned digControl_xsegStartEn   ((digControl & DIG_CONTROL_XSEG_START_EN)     >> DIG_CONTROL_XSEG_START_EN_OFFSET);

      int firstUid(*(uidsPerSlot.find(slot))->second.begin());
      std::ostringstream ss;
      ss << " triggerType SyncBus"
         << " isCrossSegmentStatus " << isCrossSegmentStatus
         << " utpSync " << true
         << " PinName " << pinSRec.GetPinName()
         << " site " << site
         << " slot " << slot
         << " firstSlot " << firstSlot
         << " uid " << uid
         << " firstUid " << firstUid
         << " channel " << channel
         << " instance " << instance
         << std::endl
         << " reg.read(DIG_XSEG_CTL) 0x" << std::hex << digXsegCtl << std::dec
         << " digXsegCtl_startMaster " << digXsegCtl_startMaster
         << " digXsegCtl_startMasterSrc " << digXsegCtl_startMasterSrc
         << " reg.read(DIG_CONTROL) 0x" << std::hex << digControl << std::dec
         << " digControl_xsegStartEn " << digControl_xsegStartEn;
      VERBOSE_TEXT(std::cout << ss.str() << std::endl);

      VERBOSE_CHECK(checkEqual(0, digControl_xsegStartEn));
      VERBOSE_CHECK(checkEqual(0, digXsegCtl_startMaster));
    }

    // Disconnect triggers
    DisconnectTrigger(pinML, DSP_TRIGGER_START);
    DisconnectTrigger(pinML, DSP_TRIGGER_ENVELOPE_DETECTOR);

    // Initialize at end of test block
    VERBOSE(InitAtEndOfTestBlock());
  }

  // -------------------------------------------------------------------------
  {
    subTestStr.str("");
    subTestStr << "Verify Xseg with non-homogeneous subsets of prepared pins";
    subTestHeader(subTestStr.str());

    // SubTest Constants
    const StringS syncTableName("SyncTableShared"); // use shared to force use of a single syncLine
    const StringS syncRefName  ("SyncRowSharedAPins");
    const PinML sourcePin      ("SysTrigOutShared");
    const PinML oddAPinML      ("Dig_OddA");
    const PinML evenAPinML     ("Dig_EvenA");

    struct StartPinInfo
    {
      bool isHomogeneous;
      PinML startPin;
    };

    std::vector<StartPinInfo> startPinInfos = {
      { true,  oddAPinML },
      { true,  evenAPinML },
      { false, oddAPinML+evenAPinML },
      { true,  oddAPinML }
    };

    // SubTest initialization
    UnitTestSetupObjects syncTableShared(syncTableName);
    VERBOSE_CHECK(syncTableShared.Valid());

    //--------------------------------------------------------------------------
    // SubTest execution

    // Enable CrossSegmentStatus for all slots
    utl_IPinML ipins = UTL_GetInternalPinML(pinML);
    for (utl_IPinMLIter pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      utl_PinSRec const &pinSRec(*pinItr);
      unsigned instance(pinSRec.GetInstance());
      WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance] = true; // FIXME
    }

    // Make the two pins have non-homogeous trigger types.
    // - oddAPinML uses SyncRef trigger
    // - evenAPinML uses CPU trigger
    SYS.ConnectSyncRef(sourcePin, syncRefName,SYNC_REF_SOURCE_CPU);
    ConnectTrigger(oddAPinML, syncRefName);

    // Enable UTP_SYNC
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, true)));

    // Prepare both pins
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Iterate over the startPins
    for(auto startPinInfo : startPinInfos) {
      bool isHomogeneous(startPinInfo.isHomogeneous);
      PinML startPin(startPinInfo.startPin);
      ConnectStateM1D connectStateM1D = GetPropVal<ConnectStateM1D>(startPin, UTL_DSP_PR_TRIGGER_STATUS_START);

      // Start in order to set Cross Segment Sync registers
      delayMgr->WaitForSystem();
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, startPin, 1));
      // No need to Wait in simulation

      // Read registers per-pin for startPin
      utl_IPinML iPins = UTL_GetInternalPinML (startPin);
      for (utl_IPinMLIter piter = iPins.Begin(); !piter.End(); ++piter) {
        reg.setResource((*piter).GetTesterBusResourceItem());

        utl_PinSRec const &pinSRec(*piter);
        int instance = pinSRec.GetInstance();
        int uid = pinSRec.GetTesterBusResourceItem().getRegisterBus().getUid();
        int channel = pinSRec.GetBoardChannel();
        const int site = pinSRec.GetSite();
        const unsigned pinIdx = pinSRec.GetPinIndex();
        int slot = pinSRec.GetBoardSlot();
        bool isCrossSegmentStatus = WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance];
        bool isCpu(connectStateM1D[(UTL::SITE)site][pinIdx] == CONNECT_STATE::CONNECT_OFF);

        unsigned digXsegCtl(reg.read(DIG_XSEG_CTL));
        unsigned digXsegCtl_startMasterSrc((digXsegCtl & DIG_XSEG_CTL_START_MASTER_SRC) >> DIG_XSEG_CTL_START_MASTER_SRC_OFFSET);
        unsigned digXsegCtl_startMaster   ((digXsegCtl & DIG_XSEG_CTL_START_MASTER)     >> DIG_XSEG_CTL_START_MASTER_OFFSET);
        // Note: DIG_XSEG_CTL_UTP_SYNC is a write-only field so it cannot be validated in an EUT

        unsigned digControl(reg.read(DIG_CONTROL));
        unsigned digControl_xsegStartEn   ((digControl & DIG_CONTROL_XSEG_START_EN)     >> DIG_CONTROL_XSEG_START_EN_OFFSET);

        int firstUid(*(uidsPerSlot.find(slot))->second.begin());
        std::ostringstream ss;
        ss << " isHomogeneous " << isHomogeneous
           << " triggerType " << (isCpu ? "CPU" : "SyncBus")
           << " isCrossSegmentStatus " << isCrossSegmentStatus
           << " utpSync " << true
           << " PinName " << pinSRec.GetPinName()
           << " site " << site
           << " slot " << slot
           << " firstSlot " << firstSlot
           << " uid " << uid
           << " firstUid " << firstUid
           << " channel " << channel
           << " instance " << instance
           << std::endl
           << " reg.read(DIG_XSEG_CTL) 0x" << std::hex << digXsegCtl << std::dec
           << " digXsegCtl_startMaster " << digXsegCtl_startMaster
           << " digXsegCtl_startMasterSrc " << digXsegCtl_startMasterSrc
           << " reg.read(DIG_CONTROL) 0x" << std::hex << digControl << std::dec
           << " digControl_xsegStartEn " << digControl_xsegStartEn;
        VERBOSE_TEXT(std::cout << ss.str() << std::endl);

        if(isHomogeneous) {
          VERBOSE_CHECK(checkEqual(1, digControl_xsegStartEn));
        }
        else {
          VERBOSE_CHECK(checkEqual(0, digControl_xsegStartEn));
        }
      }
    }

    // Disconnect triggers
    DisconnectTrigger(pinML, DSP_TRIGGER_START);

    // Initialize at end of test block
    VERBOSE(InitAtEndOfTestBlock());
  }

  // Initialize at end of TEST
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

#if 0  // This is an Engineering characterization test. It only needs to be enabled for internal engineering investigation; not part of nightly build.
//------------------------------------------------------------------------------
// Test DIGHB Compatible Max Capture Buffer Allocation
//   Confirm that the user can allocate a structured variable large enough to contain the results of a DIGHB max capture scenario.
//   The EUT unison config and adapterboard defintion are designed to represent the intended max configuration for WDSP.
//   This test will automatically resize to changes in the number of boards, pins, and sites.
//------------------------------------------------------------------------------
TEST(DigHBMaxCaptureBufferAllocation)
{
  PrintTestName();

  PinML pinML(Dig_A);
  size_t   captureSize(64*1024*1024);
  uint32_t numPins(pinML.GetNumPins());
  uint32_t numSites(LoadedSites.GetNumSites());
  double   initDval(-666.0);

  uint32_t numTestTimeCaptures(10);

  {
    // This portion of the test (at 2 boards each supporting 4 channels that can each capture 64 Msamples)
    // executes in ~1.5-2.5 seconds per loop. Median time is 2.4 seconds.

    std::stringstream ss;
    ss << "Capture Size " << captureSize << ", Num Sites " << numSites << ", Num Pins " << numPins;
    subTestHeader(ss.str());

    TestTimeHelper testTimeHelper("DigHBMaxCaptureBufferAllocation via Constructor");

    for(uint32_t i(0); i < numTestTimeCaptures; ++i) {
      bool allocFailed(false);

      testTimeHelper.StartTimer();
      //LTXC::Cosmos::CpuTickTime StartTime;

      try {
        FloatM2D dataM2D(numPins, captureSize, initDval);

        size_t dim1 = dataM2D.GetSize(2);
        CHECK_EQUAL(numPins, dim1);
        size_t dim2 = dataM2D.GetSize(1);
        CHECK_EQUAL(captureSize, dim2);
        CHECK_EQUAL(initDval, dataM2D[SITE_1][1][captureSize-1]);
      }
      catch (...) {
        allocFailed = true;
      }

      CHECK_EQUAL(false, allocFailed);

      //std::cout << "-- Constructor & check elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime) << std::endl;
      testTimeHelper.StopTimer();
    }

    testTimeHelper.Display();
  }

  {
    // This portion of the test (at 2 boards each supporting 4 channels that can each capture 64 Msamples)
    // executes in ~3.5-4.5 seconds per loop. Median time is 3.9 seconds.

    std::stringstream ss;
    ss << "Capture Size " << captureSize << ", Num Sites " << numSites << ", Num Pins " << numPins;
    subTestHeader(ss.str());

    TestTimeHelper testTimeHelper("DigHBMaxCaptureBufferAllocation via Resize");

    for(uint32_t i(0); i < numTestTimeCaptures; ++i) {
      bool allocFailed(false);
      FloatM2D dataM2D;

      testTimeHelper.StartTimer();
      //LTXC::Cosmos::CpuTickTime StartTime;
      try {
        dataM2D.Resize(numPins, captureSize, initDval);
      }
      catch (...) {
        allocFailed = true;
      }

      CHECK_EQUAL(false, allocFailed);
      //if ( false == allocFailed ) {
        size_t dim1 = dataM2D.GetSize(2);
        CHECK_EQUAL(numPins, dim1);
        size_t dim2 = dataM2D.GetSize(1);
        CHECK_EQUAL(captureSize, dim2);
        CHECK_EQUAL(initDval, dataM2D[SITE_1][1][captureSize-1]);
      //}

      //std::cout << "-- Resize elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime) << std::endl;
      testTimeHelper.StopTimer();
    }

    testTimeHelper.Display();
  }
}
#endif


TEST(Connect)
{
  PrintTestName();

  PinML DigA(Dig_A);
  PinML DigB(Dig_B);
  PinML DigAB(DigA + DigB);

  // Connect DigA
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigA,
	  UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(DigA.GetNumPins(), DSP_TO_COAX1), DSP_MODE_SE, CONNECT_REPLACE)));

  // Disconnect DigA, and connect DigB
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigB,
	  UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(DigB.GetNumPins(), DSP_TO_COAX1), DSP_MODE_SE, CONNECT_REPLACE)));

  // Invalid connect Mode
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigA,
	  UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(DigA.GetNumPins(), DSP_TO_COAX1), DSP_MODE_DIFF, CONNECT_REPLACE)));

  // Invalid connect path
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigA,
	  UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(DigA.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE)));

  // Invalid connect Method
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigA,
	  UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(DigA.GetNumPins(), DSP_TO_COAX1), DSP_MODE_SE, CONNECT_ADD)));

  // Do not allow to connect A&B at the same call
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigAB,
	  UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(DigAB.GetNumPins(), DSP_TO_COAX1), DSP_MODE_SE, CONNECT_REPLACE)));

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigA,
				      UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(DigA.GetNumPins(), DSP_TO_COAX1), UTL_VOID, UTL_VOID)));

  // Invalid disconnect path
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigA,
				      UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(DigA.GetNumPins(), DSP_TO_COAX2), UTL_VOID, UTL_VOID)));

  // Invalid task
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CONNECT, DigA,
				      UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_ALT_TASK, DSPConnectPathM1D(DigA.GetNumPins(), DSP_TO_COAX2), UTL_VOID, UTL_VOID)));

}

//------------------------------------------------------------------------------
// Call Prepare with RedundantButAverages
// Duplicate the behavior in UTL_RF32_PR_DIG_MEASURE_SETUP::Write redundancy check
//------------------------------------------------------------------------------
TEST(PrepareRedundantButAverages)
{
  PrintTestName();

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  //--------------------------------------------------------------------------
  // Test constants
  const StringS waveNameS("PrepareRedundantButAverages");
  const PinML pinML("Dig_OddA+Dig_EvenA");
  const int numPins(pinML.GetNumPins());
  const double sampleRate(WDSP_DIG_SAMPLE_RATE_DEF);
  const FloatM sampleRateM(sampleRate);
  const FloatM1D Carrier(numPins, 999.0);
  const FloatM1D IF(numPins, 0.0);
  const unsigned offset(0);
  const UnsignedM offsetM(offset);
  const unsigned loopCount(1);
  const UnsignedM loopCountM(loopCount);
  const unsigned maxSamplesSize(1024);
  const double tolerance(SEG1::SAIL::DIG_MEMDAT_VAL_LSB);

  // LoadCapMemArbData constants
  const double maxVoltage = +1.0;
  const double minVoltage = -1.0;

  // Conduct a capture with utpAverages = 2
  // Change nothing except  utpAverages = 9 and call waveform->SetRedundantButAverages(true);
  // Conduct another capture
  const unsigned utpAverages_2(2);
  const unsigned utpAverages_9(9);

  // If UTP is enabled need to account for 1 more utp sync in the timeout time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const bool utpEnable(true);
  const unsigned utpOverhead(1);

  //----------------------------------------------------------------------------
  // Test variables

  //----------------------------------------------------------------------------
  // Test Initialization
  //----------------------------------------------------------------------------

  // Enable UTP Sync for the duration of the test
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, BoolM1D(numPins, utpEnable)));

  // Force the driver to call ThreadableReader in sim
  RestoreForceHwRead restoreForceHwRead;
  WDSP_DIG::WDSPConfigSupport::IsForceHwRead = true;

  //----------------------------------------------------------------------------
  // Test execution
  //----------------------------------------------------------------------------

  //----------------------------------------------------------------------------
  for (int i(0); i < 2; ++i) {
    bool isComplex((i == 0) ? false : true);
    unsigned ddcFactor(isComplex ? 2 : 1);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

    if(isComplex) {
      UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
    }
    else {
      UTL_DSP_DOWNCONVERSION_STRUCT downConversionStruct(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, downConversionStruct));
    }

    unsigned decimationRatio(isComplex ? 2 : 1);
    UnsignedM decimationRatioM(decimationRatio);

    const unsigned captureSize(maxSamplesSize/ddcFactor);
    const unsigned readSize = captureSize * ddcFactor; // read entire capture with 0 offset

    // DefineWaveform once for both captures
    unsigned tempUtpAveragesM(1); // will be changed per test block
    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, sampleRateM, decimationRatioM, tempUtpAveragesM, loopCountM, complexOrReal);
    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(wfMgr->FindWaveform(waveNameS)));

    {
      //------------------------------------------------------------------------
      // Conduct a capture with utpAverages = 2
      //------------------------------------------------------------------------
      unsigned  utpAverages = utpAverages_2;
      UnsignedM utpAveragesM = utpAverages;

      std::stringstream ss;
      ss << "Conduct a " << (isComplex ? "Complex" : "Real") << " capture with utpAverages = " << utpAverages << " and RedundantButAverages = false";
      subTestHeader(ss.str());

      // Update the variables that depend on utpAverages
      waveform->SetUTPAverages(utpAverages);
      double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate); // 25% greater than expected capture time

      // Build up the loadCapMemArbDataVec
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      double progVoltage = minVoltage;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 1;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

      const double voltageInc = (maxVoltage - minVoltage)/11; // use voltage increment that is unique per subtest
      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage; // start high
        loadCapMemArbData.vq = -progVoltage; // start low
        loadCapMemArbDataVec.push_back(loadCapMemArbData);
        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      // Prepare
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Set timeout
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Start, Wait, and Stop to set DIG_CAPTURE_CNT
      delayMgr->WaitForSystem();
      BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

      // Fill capture memory with known values
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
      if(loadCaptureMemoryArbitrary.IsError())
        continue;

      // Get the expected averaged values
      FloatM2D averagedDataM2D; // size is doubled for complex
      if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
        continue;

      // ReadRaw and check close
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
        FloatM2D dataM2DAct(numPins, readSize, -999.0);
        VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
      }
    }

    {
      //----------------------------------------------------------------------------
      // Change nothing except utpAverages
      //----------------------------------------------------------------------------
      unsigned  utpAverages = utpAverages_9;
      UnsignedM utpAveragesM = utpAverages;

      std::stringstream ss;
      ss << "Conduct a " << (isComplex ? "Complex" : "Real") << " capture with utpAverages = " << utpAverages << " and RedundantButAverages = true";
      subTestHeader(ss.str());

      //----------------------------------------------------------------------------
      // Call waveform->SetRedundantButAverages(true);
      //----------------------------------------------------------------------------
      VERBOSE(waveform->SetRedundantButAverages(true));
      VERBOSE(CHECK(waveform->GetRedundantButAverages() == true));

      //----------------------------------------------------------------------------
      // Conduct a capture with the new utpAverages
      //----------------------------------------------------------------------------

      // Update the variables that depend on utpAverages
      waveform->SetUTPAverages(utpAverages);
      double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages+utpOverhead, captureSize, sampleRate); // 25% greater than expected capture time

      // Build up the loadCapMemArbDataVec
      std::vector<LoadCapMemArbData> loadCapMemArbDataVec;
      double progVoltage = minVoltage;
      LoadCapMemArbData loadCapMemArbData;
      loadCapMemArbData.numSamples = captureSize;
      loadCapMemArbData.holdCount = 1;
      loadCapMemArbData.iStep = +1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step up
      loadCapMemArbData.qStep = -1*SEG1::SAIL::DIG_MEMDAT_VAL_LSB; // step down

      const double voltageInc = (maxVoltage - minVoltage)/7; // use voltage increment that is unique per subtest
      for (int j(0); j < utpAverages; ++j) {
        loadCapMemArbData.vi = +progVoltage; // start high
        loadCapMemArbData.vq = -progVoltage; // start low
        loadCapMemArbDataVec.push_back(loadCapMemArbData);
        progVoltage += voltageInc;
        if (progVoltage > 1.0)
          progVoltage -= (maxVoltage - minVoltage);
      }

      // WDSP_DIG_PR_PREPARE::Write will bypass the following register writes
      //   DIG_CAPTURE_ADR
      //   DIG_CAPTURE_SZ
      //   DIG_CONTROL
      //   DIG_DSP // DIG_DSP_GAIN_2X, DIG_DSP_FPGA_PWR_DECIM
      //   DIG_NUM_LOOPS_REQ
      //   DIG_PWR_HOLDOFF
      //   DIG_PWR_TRG_CTL
      //   DIG_PWR_TRG_LVL1
      //   DIG_PWR_TRG_LVL2
      //   DIG_PWR_WINDOW
      //   DIG_XSEG_CTL
      //
      // WDSP_DIG_PR_PREPARE::Write will bypass the following SupportLib calls
      //   ProgramClockSubsystem
      //   ProgramUtpPeriod
      //   SetNcoFreq
      //
      // WDSP_DIG_PR_PREPARE::Write will bypass the following error checks
      //   Same converter rate on all channels in a board
      //   KAYAK_STATUS:CLK_JESD_BUSY is set
      //
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

      // Prepare clears RedundantButAverages
      VERBOSE(CHECK(waveform->GetRedundantButAverages() == false));

      // Set timeout
      dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(timeOutSec));

      // Start, Wait, and Stop to set DIG_CAPTURE_CNT
      delayMgr->WaitForSystem();
      BoolM1D	actWaitValM1D(numPins), expWaitValM1D(numPins, false);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
      VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
      VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP, pinML, UTL_GENERIC_STRUCT()));

      // Fill capture memory with known values
      LoadCaptureMemoryArbitrary loadCaptureMemoryArbitrary(pinML, loadCapMemArbDataVec, isComplex);
      if(loadCaptureMemoryArbitrary.IsError())
        continue;

      // Get the expected averaged values
      FloatM2D averagedDataM2D; // size is doubled for complex
      if(false == AverageArbitraryValues(pinML, isComplex, loopCount, utpAverages, loadCapMemArbDataVec, averagedDataM2D))
        continue;

      // ReadRaw and check close
      for (int pin_index(0); pin_index < numPins; ++pin_index) {
        FloatM1D dataM1DExp(averagedDataM2D[pin_index].Slice(0, readSize - 1));
        FloatM2D dataM2DAct(numPins, readSize, -999.0);
        VERBOSE(ReadRaw(pinML[pin_index], waveform, offsetM, readSize, dataM2DAct, pin_index));
        VERBOSE_CHECK(checkClosePinM(pinML[pin_index], dataM1DExp, dataM2DAct[pin_index], tolerance));
      }
    }
  }
  // Initialize at end of TEST
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Test Capture Status
// Test is based on UTL_RF32_PR_MEASURE_START::StartSwept1Port
//------------------------------------------------------------------------------
TEST(CaptureStatus)
{
  PrintTestName();

  // All tests will use Pins Dig_OddA and Dig_EvenA
  //
  // Pin        SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA   @Slot0.DIG_1_A  @Slot0.DIG_3_A  @Slot1.DIG_1_A  @Slot1.DIG_3_A
  // Dig_EvenA  @Slot0.DIG_2_A  @Slot0.DIG_4_A  @Slot1.DIG_2_A  @Slot1.DIG_4_A

  //--------------------------------------------------------------------------
  // Test constants
  StringS waveNameS("CaptureStatus");

  PinML pinML("Dig_OddA+Dig_EvenA");
  int numPins(pinML.GetNumPins());

  const bool isComplex(false);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned  utpAverages(1);
  UnsignedM utpAveragesM(utpAverages);
  unsigned  loopCount(5);
  UnsignedM loopCountM(loopCount);
  unsigned  captureSize(ComputeCaptureSize(isComplex, 100000000)); // A large capture that takes some time to complete
  UnsignedM captureSizeM(captureSize);
  unsigned  decimationRatio(1);
  UnsignedM decimationRatioM(decimationRatio);
  double    converterRate(WDSP_DIG_CONVERTER_RATE_DEF);
  FloatM    converterRateM(converterRate);
  double    effectiveSampleRate(converterRate/decimationRatio);
  bool      isUtpSync(false);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  //--------------------------------------------------------------------------
  // Test execution
  // Connect internal triggers
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, pinML,
                               UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START,
                                                              UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));

  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

  // No need to set timeout since the caller of the CaptureStatus property manages the timeout

  // Get the capture time
  double captureTimePerTrigger(GetMaxCaptureTimePerTrigger(pinML, isComplex, isUtpSync, captureSize, utpAverages, effectiveSampleRate));

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Start to arm pinML
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

  // Verify that pins are only armed and capture has not started
  IntM1D numLoopsAct(numPins);
  VERBOSE(numLoopsAct= ReadRegister(DIG_NUM_LOOPS_ACT, reg, pinML));
  VERBOSE_CHECK(checkEqual(pinML, 0, numLoopsAct));

  unsigned numTriggersExp(loopCount);
  unsigned numTriggersSent(0);
  UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, numTriggersExp, captureTimePerTrigger);
  captureStatus.Status.Resize(numPins, true);

  while(numTriggersSent < numTriggersExp)
  {
    // Send trigger
    dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, pinML, 1);
    ++numTriggersSent;

    // Check that all pins have triggered
    captureStatus.NumTriggersSent = numTriggersSent;
    dspPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, pinML, captureStatus);
    CHECK(captureStatus.Status == true); // Will always pass in sim.
  }
}

//------------------------------------------------------------------------------
TEST(ClockParams)
{
  PrintTestName();

  {
    //--------------------------------------------------------------------------
    subTestHeader("Invalid Clock Params #1");

    FloatS    sampleRate (WDSP_DIG_SAMPLE_RATE_MIN-1); // invalid
    UnsignedS decimationRatio(1);
    UnsignedS samples(1); // ignored by WDSP
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, allDigPins, st));

    CHECK_EQUAL(0, st.ComputedSampleRate);
    CHECK_EQUAL(0, st.ComputedConverterRate);
    CHECK_EQUAL(1, st.ComputedDecimationRatio);
    CHECK_EQUAL(1, st.ComputedModulo);
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Invalid Clock Params #2");

    FloatS    sampleRate (2700000001); // invalid
    UnsignedS decimationRatio(UTL_VOID);
    UnsignedS samples(2); // ignored by WDSP
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, allDigPins, st));

    CHECK_EQUAL(0, st.ComputedSampleRate);
    CHECK_EQUAL(0, st.ComputedConverterRate);
    CHECK_EQUAL(1, st.ComputedDecimationRatio);
    CHECK_EQUAL(1, st.ComputedModulo);
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Invalid Clock Params #3");

    FloatS    sampleRate (UTL_VOID); // invalid
    UnsignedS decimationRatio(1);
    UnsignedS samples(3); // ignored by WDSP
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, allDigPins, st));

    CHECK_EQUAL(0, st.ComputedSampleRate);
    CHECK_EQUAL(0, st.ComputedConverterRate);
    CHECK_EQUAL(1, st.ComputedDecimationRatio);
    CHECK_EQUAL(1, st.ComputedModulo);
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Valid Clock Params real");

    FloatS    sampleRate (400e6);
    UnsignedS decimationRatio(UTL_VOID);
    UnsignedS samples(UTL_VOID); // ignored by WDSP
    bool      isDdc(false);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(sampleRate, decimationRatio, samples, isDdc);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, allDigPins, st));

    FloatM converterRate(sampleRate*st.ComputedDecimationRatio);

    CHECK_EQUAL(sampleRate,    st.ComputedSampleRate);
    CHECK_EQUAL(converterRate, st.ComputedConverterRate);
    CHECK_EQUAL(6,             st.ComputedDecimationRatio);
    CHECK_EQUAL(1,             st.ComputedModulo);
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("Valid Clock Params complex");

    FloatS    converterRate (2.5e9);
    UnsignedS decimationRatio(2);
    UnsignedS samples(1234567890); // ignored by WDSP
    bool      isDdc(true);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(converterRate, decimationRatio, samples, isDdc);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, allDigPins, st));

    FloatM sampleRate(converterRate/st.ComputedDecimationRatio);

    CHECK_EQUAL(sampleRate,      st.ComputedSampleRate);
    CHECK_EQUAL(converterRate,   st.ComputedConverterRate);
    CHECK_EQUAL(decimationRatio, st.ComputedDecimationRatio);
    CHECK_EQUAL(1,               st.ComputedModulo);
  }

  {
    //--------------------------------------------------------------------------
    subTestHeader("SweptS Clock Params");

    FloatS    converterRate (12.34); // ignored for SweptS
    UnsignedS decimationRatio(5678); // ignored for SweptS
    UnsignedS samples(1234567890); // ignored by WDSP
    bool      isDdc(false); // ignored for SweptS hardcoded to true
    bool      isSweptS(true);

    UTL_DSP_CLOCK_PARAMS_STRUCT st(converterRate, decimationRatio, samples, isDdc, isSweptS);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, allDigPins, st));

    CHECK_EQUAL(sweptEffectiveSampleRate, st.ComputedSampleRate);
    CHECK_EQUAL(sweptConverterRate,       st.ComputedConverterRate);
    CHECK_EQUAL(sweptEffectiveDecimation, st.ComputedDecimationRatio);
    CHECK_EQUAL(1,                        st.ComputedModulo);
  }

  // Initialize at end of TEST
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

//------------------------------------------------------------------------------
// Verify ADC and FPGA Gains are programmed corectly
//------------------------------------------------------------------------------
TEST(AdcAndFpgaGainControl)
{
  PrintTestName();

  struct AdcAndFpg2xGainsStruct
  {
    unsigned Decimation;
    bool NcoOn;
    bool AdcGainOn;
    bool FpgaGainOn;
    std::string Comment;

    // constructor
    AdcAndFpg2xGainsStruct (unsigned Decimation,
                            bool NcoOn,
                            bool AdcGainOn,
                            bool FpgaGainOn,
                            std::string Comment) :
      Decimation(Decimation),
      NcoOn(NcoOn),
      AdcGainOn(AdcGainOn),
      FpgaGainOn(FpgaGainOn),
      Comment(Comment)
    {}
  };

  // See table from SPR 179767 FpgaoverrangeHUT.docx

  std::vector<AdcAndFpg2xGainsStruct> adcAndFpg2xGainsStructs = {
    // Decimation  NcoOn AdcGainOn FpgaGainOn Comment
    // ----------  ----- --------- ---------- -------
    {          3,  true,    false,      true, "Decimation 3, NcoOn NoADCGain FpgaGain" },
    {          3, false,    false,     false, "Decimation 3, NcoOff NoADCGain NoFpgaGain" },
    {         10,  true,     true,     false, "Decimation 10, NcoOn ADCGain NoFpgaGain" },
    {         20,  true,    false,      true, "Decimation 20, NcoOn NoADCGain FpgaGain" },
    {         10, false,    false,     false, "Decimation 10, NcoOff NoADCGain NoFpgaGain" },
    {         20, false,    false,     false, "Decimation 20, NcoOff NoADCGain NoFpgaGain" },

  };

  // Constants and variables for all sub tests
  PinML pinML(Dig_OddA + Dig_EvenA);
  int numPins(pinML.GetNumPins());
  unsigned offset(0);
  UnsignedM offsetM(offset);
  unsigned captureSize(10000);
  unsigned loopCount(1);
  unsigned utpAverages(1);
  double converterRate(2.7e9);
  double NcoFreq(8.0e6);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register& reg(hwc.getRegister());

  const utl_IPinML iPinML = UTL_GetInternalPinML(pinML);
  Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());

  for (auto test : adcAndFpg2xGainsStructs) {
    subTestHeader(test.Comment);

    unsigned decimationRatio(test.Decimation);
    bool isComplex(test.NcoOn);
    bool adcGainOn(test.AdcGainOn);
    bool fpgaGainOn(test.FpgaGainOn);
    UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);
    StringS waveNameS("AdcAndFpgaOverrange");

    DefineWaveform defineWaveform (waveNameS, pinML, captureSize, converterRate, decimationRatio, utpAverages, loopCount, complexOrReal);

    // Set timeout
    double sampleRate(converterRate/decimationRatio);
    double timeOutSec = 1.25*GetCaptureTime(isComplex, utpAverages, captureSize, sampleRate); // 25% greater than expected capture time
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT,FloatS(timeOutSec));

    // Program and connect NCO
    if (isComplex) {
      FloatM1D Carrier(numPins, NcoFreq);
      FloatM1D IF     (numPins, 0.0);
      UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));
    }

    // Prepare
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

    // Verify ADC Gain is programmed
    unsigned int ddcCtrlAddr(0);
    for (Core::RsrcItemIter rsrcItr(pinRsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);
      //reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
      if (chan & 1) { // Chan 1 or 3
        ddcCtrlAddr =  DDC_0_CTRL;
      } else { // Chan 2 or 4
        ddcCtrlAddr =  DDC_1_CTRL;
      }
      unsigned expAdcGainBit(adcGainOn ? DDC_6DB_GAIN_SELECT : 0);
      unsigned actAdcGainBit(reg.read(ddcCtrlAddr) & DDC_6DB_GAIN_SELECT);
      VERBOSE_CHECK_EQUAL(expAdcGainBit, actAdcGainBit);
    }

    // Verify FPGA Gain is programmed
    for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); ++pinItr) {
      reg.setResource((*pinItr).GetTesterBusResourceItem());
      unsigned expFpgaGain(fpgaGainOn ? DIG_DSP_GAIN_2X : 0);
      unsigned actFpgaGain(reg.read(DIG_DSP) & DIG_DSP_GAIN_2X);
      VERBOSE_CHECK_EQUAL(expFpgaGain, actFpgaGain);
    }

    // Start, Wait, and Stop to allow waveform to be cleaned up.
    BoolM1D actWaitValM1D(numPins), expWaitValM1D(numPins, false);
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));
    VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, actWaitValM1D));
    VERBOSE_CHECK(checkEqual(pinML, expWaitValM1D, actWaitValM1D)); // should not timeout
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_STOP,  pinML, UTL_GENERIC_STRUCT()));

    // Disable Nco
    if (isComplex) {
      FloatM1D Carrier(numPins, NcoFreq);
      FloatM1D IF     (numPins, 0.0);
      UTL_DSP_DOWNCONVERSION_STRUCT st(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, Carrier, IF);
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, st));
    }

    // cleanup waveforms
    VERBOSE(InitAtEndOfTestBlock());
  }

  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
}

//------------------------------------------------------------------------------
TEST(CalcCaptureTime)
{
  PrintTestName();

  PinML pinML("Dig_OddA+Dig_EvenA");

  struct CalcCaptureTimeStruct
  {
    bool IsDdc, IsUtpSync, IsSweptS;
    unsigned long Samples;
    unsigned Averages, Decimation;
    double ConverterRate, CaptureTime;

    void Display()
    {
      std::cout << "CalcCaptureTimeStruct"
                << " IsDdc " << IsDdc
                << " IsUtpSync " << IsUtpSync
                << " IsSweptS " << IsSweptS
                << " Samples " << Samples
                << " Averages " << Averages
                << " Decimation " << Decimation
                << " ConverterRate " << ConverterRate
                << " CaptureTime " << CaptureTime
                << std::endl;
    }
  };

  // From WDSP_PR_CALC_CAPTURE_TIME::Write()
  // unsigned long modVal(st.IsDdc ? 16 : 32), minVal(128);
  // unsigned long samples(st.Samples);
  // samples = modVal*(1+(samples-1)/modVal);
  // samples = std::max(samples, minVal);
  // const unsigned utpOverhead(st.IsUtpSync ? 1 : 0);
  // double captureTime((samples / st.EffectiveSampleRate) * (st.Averages + utpOverhead));

  std::vector<CalcCaptureTimeStruct> CalcCaptureTimeStructs = {

    // Check min and mod constraints
    // IsDdc, IsUtpSync, IsSweptS, Samples, Averages, Decimation, ConverterRate, CaptureTime
    {  false,     false,    false,       1,        1,          1,           1e9,      128e-9 }, // (128/(1e9/1))*(1+0) min 128 mod 32
    {  false,     false,    false,     127,        1,          1,           1e9,      128e-9 }, // (128/(1e9/1))*(1+0)
    {  false,     false,    false,     128,        1,          1,           1e9,      128e-9 }, // (128/(1e9/1))*(1+0)
    {  false,     false,    false,     129,        1,          1,           1e9,      160e-9 }, // (160/(1e9/1))*(1+0)
    {  false,     false,    false,     159,        1,          1,           1e9,      160e-9 }, // (160/(1e9/1))*(1+0)
    {  false,     false,    false,     160,        1,          1,           1e9,      160e-9 }, // (160/(1e9/1))*(1+0)
    {  false,     false,    false,     161,        1,          1,           1e9,      192e-9 }, // (192/(1e9/1))*(1+0)

    {   true,     false,    false,       1,        1,          1,           1e9,      128e-9 }, // (128/(1e9/1))*(1+0) min 128 mod 16
    {   true,     false,    false,     127,        1,          1,           1e9,      128e-9 }, // (128/(1e9/1))*(1+0)
    {   true,     false,    false,     128,        1,          1,           1e9,      128e-9 }, // (128/(1e9/1))*(1+0)
    {   true,     false,    false,     129,        1,          1,           1e9,      144e-9 }, // (144/(1e9/1))*(1+0)
    {   true,     false,    false,     143,        1,          1,           1e9,      144e-9 }, // (144/(1e9/1))*(1+0)
    {   true,     false,    false,     144,        1,          1,           1e9,      144e-9 }, // (144/(1e9/1))*(1+0)
    {   true,     false,    false,     145,        1,          1,           1e9,      160e-9 }, // (160/(1e9/1))*(1+0)

    // Check largest capture times
    // IsDdc, IsUtpSync, IsSweptS,                     Samples,         Averages, Decimation, ConverterRate,        CaptureTime
    {  false,      true,    false,    MAX_CAPT_SAMPLES_REAL_HW, MAX_UTP_AVERAGES,          1,           1e9, 1.40737488355328e5 }, // (2147483648/(1e9/1))*(65535+1)
    {   true,      true,    false, MAX_CAPT_SAMPLES_COMPLEX_HW, MAX_UTP_AVERAGES,          2,           1e9, 1.40737488355328e5 }, // (1073741824/(1e9/2))*(65535+1)

    // Check IsDdc and IsUtpSync
    // IsDdc, IsUtpSync, IsSweptS, Samples, Averages, Decimation, ConverterRate,   CaptureTime
    {  false,     false,    false,   32768,        1,          1,           1e9,    3.27680e-5 }, // (32768/(1e9/1))*(1+0)
    {  false,      true,    false,   32768,        1,          1,           1e9,    6.55360e-5 }, // (32768/(1e9/1))*(1+1)
    {   true,     false,    false,   32768,        1,          2,           1e9,    6.55360e-5 }, // (32768/(1e9/2))*(1+0)
    {   true,      true,    false,   32768,        1,          2,           1e9,    1.31072e-4 }, // (32768/(1e9/2))*(1+1)

    // Check IsSweptS (IsDdc and IsUtpSync is always true for SweptS)
    // IsDdc, IsUtpSync, IsSweptS, Samples,         Averages,               Decimation,      ConverterRate, CaptureTime
    {   true,      true,     true, sweptNumSamples,        4, sweptEffectiveDecimation, sweptConverterRate,        5e-5} // (128/(2.4576e9/192))*(4+1)
 };

  for(auto cs : CalcCaptureTimeStructs) {
    double effectiveSampleRate(cs.ConverterRate/cs.Decimation);
    double captureTimePerTrigger(GetMaxCaptureTimePerTrigger(pinML, cs.IsDdc, cs.IsUtpSync, cs.Samples, cs.Averages, effectiveSampleRate));
    CHECK_EQUAL(cs.CaptureTime, captureTimePerTrigger);
    if(cs.CaptureTime != captureTimePerTrigger) cs.Display();
  }

}

//------------------------------------------------------------------------------
TEST(MeasureSwept)
{
  PrintTestName();

  //--------------------------------------------------------------------------
  // Test constants
  StringS waveNameS("MeasureSwept");

  PinML pinML("Dig_OddA+Dig_EvenA");
  int numPins(pinML.GetNumPins());

  // Within a slot, each enabled site should capture the same exact thing, since everything is synchronized.
  //
  // pin               SITE_1          SITE_2          SITE_3          SITE_4
  // ---------- --------------  --------------  --------------  --------------
  // Dig_OddA;  Slot13.DIG_1_A; Slot13.DIG_3_A; Slot14.DIG_1_A; Slot14.DIG_3_A;
  // Dig_EvenA; Slot13.DIG_2_A; Slot13.DIG_4_A; Slot14.DIG_2_A; Slot14.DIG_4_A;

  const bool isComplex(true);
  UTL_COMPLEX_OR_REAL complexOrReal(isComplex ? UTL_COMPLEX : UTL_REAL);

  unsigned  utpAverages(4); // arbitrary value for testing
  UnsignedM utpAveragesM(utpAverages);
  unsigned  captureSize(ComputeCaptureSize(isComplex, sweptNumSamples));
  UnsignedM captureSizeM(captureSize);
  bool      isUtpSync(true);
  bool      isSweptS(true);

  // arbitrary values for testing
  unsigned  measureFreqSetSize(3); // arbitrary value for testing
  unsigned  numCouplerTests(2);
  unsigned  loopCount(numCouplerTests * measureFreqSetSize);
  UnsignedM loopCountM(loopCount);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  //--------------------------------------------------------------------------
  // Test execution

  unsigned64 digTW(0xFFFFFFFFFFFF); // arbitrary value for testing (largest 48 bit number)
  unsigned maxUtpAvgs(0);
  unsigned dummyAvgs(0);
  std::vector<double> dummyFirFilters;

  //--------------------------------------------------------------------------
  // Simulate DSP parts of RF.SetMeasure1PortSwept(rfPins, Level, StartFrequency, StopFrequency, FrequencyStep, Averages)
  //--------------------------------------------------------------------------

  // Calculate actual sample rate
  FloatS    sampleRate         (sweptConverterRate);
  UnsignedS decimationRatio    (sweptEffectiveDecimation);
  UnsignedS samples(UTL_VOID); // ignored by WDSP

  UTL_DSP_CLOCK_PARAMS_STRUCT st_clock_params(sampleRate, decimationRatio, samples, isComplex, isSweptS);
  VERBOSE(dspPM ->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, pinML, st_clock_params));
  UnsignedM decimationRatioM(st_clock_params.ComputedDecimationRatio);
  FloatM    converterRateM  (st_clock_params.ComputedConverterRate);
  double    effectiveSampleRate(sweptEffectiveSampleRate);

  // DefineWaveform
  DefineWaveform defineWaveform (waveNameS, pinML, captureSizeM, converterRateM, decimationRatioM, utpAveragesM, loopCountM, complexOrReal);

  // Downconversion Note: for SweptS the ADC NCO will be turned off and the FPGA NCO will be used
  FloatM1D carrierM1D(numPins, 123.0), iFreqM1D(numPins, 0.0); // arbitrary valid values
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, pinML, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, carrierM1D, iFreqM1D)));

  // UTP sync mode
  BoolM1D utpSyncM1D(numPins, true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, pinML, utpSyncM1D));

  // DDC sync mode
  BoolM1D syncDdcM1D(numPins, true);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, pinML, syncDdcM1D)); // not used by WDSP

  // Connect internal triggers
  ConnectTriggerInternal(pinML);

  //--------------------------------------------------------------------------
  // Simulate DSP parts of RF.Prepare
  //--------------------------------------------------------------------------

  // Enable SweptS
  UTL_DSP_TUNING_WORD_STRUCT enableTwStruct(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, digTW, sweptNumSamples, utpAverages, loopCount, maxUtpAvgs, sweptSFirFilterCoefficients);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, enableTwStruct));

  VERBOSE_CHECK_EQUAL(utpAverages, maxUtpAvgs);
  if (utpAverages != maxUtpAvgs) {
    std::cout << "utpAverages:" << utpAverages << " maxUtpAvgs:" << maxUtpAvgs << std::endl;
  }

  // Prepare
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, pinML, StringM1D(numPins, waveNameS)));
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pinML, 2));

  // Verify DIG_DSP_GAIN_2X is set
  IntM1D actDigDsp = ReadRegister(DIG_DSP, reg, pinML);
  IntM1D expDigDsp(numPins, DIG_DSP_GAIN_2X);
  VERBOSE_CHECK(checkEqual(pinML, expDigDsp, (actDigDsp & DIG_DSP_GAIN_2X)));

  // Verify DIG_CONTROL_DDC_EN is set
  IntM1D actDigControl = ReadRegister(DIG_CONTROL, reg, pinML);
  IntM1D expDigControl(numPins, DIG_CONTROL_DDC_EN);
  VERBOSE_CHECK(checkEqual(pinML, expDigControl, (actDigControl & DIG_CONTROL_DDC_EN)));

  // Verify DIG_XSEG_CTL_DDC_EN is set
  IntM1D actDigXsegCtl = ReadRegister(DIG_XSEG_CTL, reg, pinML);
  IntM1D expDigXsegCtl(numPins, DIG_XSEG_CTL_DDC_EN);
  VERBOSE_CHECK(checkEqual(pinML, expDigXsegCtl, (actDigXsegCtl & DIG_XSEG_CTL_DDC_EN)));

  // Verify that Nco is off
  VERBOSE_CHECK(checkEqual(false, IsNcoOn(pinML)));

  // Verify DIG_DPATH_DEL
  Clk_Subsystem_Info csi;
  GetSweptSClkSubsystemInfo(csi);
  IntM1D actDigDpathDel = ReadRegister(DIG_DPATH_DEL, reg, pinML);
  IntM1D expDigDpathDel(numPins, csi.sail.Datapath_Delay);
  VERBOSE_CHECK(checkEqual(pinML, expDigDpathDel, actDigDpathDel));

  //--------------------------------------------------------------------------
  // Simulate DSP parts of RF.StartMeasure
  //--------------------------------------------------------------------------

  UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();

  // Program dig for positive trigger delay
  double const TRIG_DELAY(25e-6);
  const FloatM1D trigDelay(numPins, TRIG_DELAY);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, trigDelay));

  // Arm digitizer
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_START, pinML, 1));

  // No need to set timeout since the caller of the CaptureStatus property manages the timeout

  // Get the capture time
  double captureTimePerTrigger(GetMaxCaptureTimePerTrigger(pinML, isComplex, isUtpSync, captureSize, utpAverages, effectiveSampleRate));

  // Setup for capture
  unsigned numTriggersSent(0);
  UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, loopCount, captureTimePerTrigger);
  captureStatus.Status.Resize(numPins, true);

  // Perform the capture
  for(int freq(0); freq < measureFreqSetSize; ++freq) {

    // Write the TW
    dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, digTW, dummyAvgs, dummyFirFilters));

    for(int coupler(0); coupler < numCouplerTests; ++coupler) {

      // Start the capture
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, pinML, 1));
      ++numTriggersSent;

      // Wait for capture to complete or timeout
      captureStatus.NumTriggersSent = numTriggersSent;
      VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, pinML, captureStatus));
      CHECK_EQUAL(false, captureStatus.Status.AnyEqual(false));
    }
  }

  // Set the dig POS Trigger delay to 0
  const FloatM1D trigNoDelay(numPins, 0.0);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, pinML, trigNoDelay));

  // Disconnect trigger
  DisconnectTrigger(pinML, DSP_TRIGGER_START);

  // Disable SweptS
  // Note: RF Instrument measure setup enables/disables upon entry and RF Instrument Swept Start disables on exit;
  //       but for this HUT, we need to expicitly disable it
  UTL_DSP_TUNING_WORD_STRUCT disableTwStruct(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, digTW, dummyAvgs, dummyFirFilters);
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, pinML, disableTwStruct));

  //--------------------------------------------------------------------------
  // Simulate DSP parts of RF.Read1PortSwept
  //--------------------------------------------------------------------------

  // Wait for capture completion or timeout across all used pins
  BoolM1D timeout(numPins);
  VERBOSE(dspPM->GetProperty(UTL_DSP_PR_WAIT, pinML, timeout));
  CHECK_EQUAL(false, timeout.AnyEqual(true));

  // Skip read back since real captures did not occur
  // REDDRAGONTimeDomainRead->ReadRaw();

  // Test for invalid UTL_DSP_PR_CAPTURE_STATUS Task
  captureStatus.Task = static_cast<UTL_DSP_CAPTURE_STATUS_TASK_ENUM>(-1);
  NEGATIVE(dspPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, pinML, captureStatus));

  // Initialize at end of TEST
  VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, allDigPins, 1));
  VERBOSE(InitAtEndOfTestBlock());
}

// All DataBuffer tests moved to wdspDataBuffEUT so they only run with 1 tester config.
// 
//TEST(NamedBufferPerPinWriteRead)
//{
//  CODE MOVED:
//}
//
//TEST(NamedBufferPerPinCommand)
//{
//{
//  CODE MOVED:
//}
//
//TEST(NamedBufferPerPinCAPArea)
//{
//  CODE MOVED:
//}
//
//TEST(ReadRawBufferExecutionTime)
//{
//  CODE MOVED:
//}

//------------------------------------------------------------------------------
// Need code coverage for ProcessEvent events that are not handled in the
// other EUT Tests.
//------------------------------------------------------------------------------
TEST(ProcessEventCodeCoverage)
{
  PrintTestName();

  {
    subTestHeader("ProcessEvent UTL_DRIVER_EVENT_PROGRAM_START");

    // To eanble wdsp debug statements need WDSP_DEBUG
    // and a debug filter such as WDSP_DEBUG_TRACE present in /tmp
    const std::string debugOn("/tmp/WDSP_DEBUG");
    const std::string debugTrace("/tmp/WDSP_DEBUG_TRACE");
    FILE* fOn = fopen(debugOn.c_str(), "w");
    FILE* fTrace = fopen(debugTrace.c_str(), "w");

    VERBOSE_CHECK_EQUAL(0, access(debugOn.c_str(), F_OK));
    VERBOSE_CHECK_EQUAL(0, access(debugTrace.c_str(), F_OK));
    processEvent(UTL_DRIVER_EVENT_PROGRAM_START);  // this event calls DisplayDebugLocationIfEnabled

    // cleanup by removing the files from /tmp
    fclose(fOn);
    fclose(fTrace);
    unlink(debugOn.c_str());
    unlink(debugTrace.c_str());
  }

  {
    subTestHeader("ProcessEvent UTL_DRIVER_EVENT_POWER_CYCLED");
    processEvent(UTL_DRIVER_EVENT_POWER_CYCLED);  // this event calls InitializeEntirePropertyCache
  }

  {
    subTestHeader("ProcessEvent UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD");
    processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
  }

  {
    subTestHeader("ProcessEvent UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD");
    processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD);
  }

  {
    subTestHeader("ProcessEvent UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD");
    processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD);
  }
}

TEST(GCOV)
{
  if(isGcov() || isValgrind())
  {
    PrintTestName();
    selfTest(Dig_OddA);
  }
}
