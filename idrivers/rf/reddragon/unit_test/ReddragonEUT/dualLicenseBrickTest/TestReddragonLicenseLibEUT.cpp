/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestReddragonLicenseLibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions
#include "support_lib/rf/rfUnitTestDebug.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace 
{
  UTL_PROPERTY_MANAGER *dspPrMgr(0);

  PinM pinTest1("reddragon1");
  PinM pinTest2("reddragon2");

  PinML rfPins1("rfPins1"), rfPins2("rfPins2"), rfPins3("rfPins3"), rfPins4("rfPins4");
  PinM  rfPin1(rfPins1[0]), rfPin2(rfPins2[0]), rfPin3(rfPins3[0]), rfPin4(rfPins4[0]);
  PinML rfPins12("rfPins12"), rfPins13("rfPins13"), rfPins24("rfPins24"), rfPins34("rfPins34");
  PinML rfPins1234("rfPins1234");
  PinML rfPins12345678;
  PinML sysIn1("sysTrigIn1"), sysIn2("sysTrigIn2"), sysIn3("sysTrigIn3");
  PinML sysOut1("sysTrigOut1"), sysOut3("sysTrigOut3");

  bool isXSeries(true); // initialize in TEST(Pins)

  bool isWDSP(false);

  enum ConfigType { INVALID, ODD, EVEN, DUAL } uconfig = INVALID;

  // Used to test new licensing, as per SPR167463 SPR178204
  class LicenseRestriction
  {
  public:
    LicenseRestriction(int countHBC4, int countHBF400, int countSWEPTS, int countRDSRC8P5G, 
                       int countRDMEAS8P5G, int countWDSP1P25G, int countWDSP2P5G, int countRDSRCSPLIT) {
      IMPORT_UT_CONTEXT();

      FILE *fp = fopen("license_restrictions.xml", "w");
      if (fp != NULL) {
        fprintf(fp, "<?xml version=\"1.0\"?>\n");      
        fprintf(fp, "<root>\n");
        fprintf(fp, "  <feature name=\"HBC4\" count=\"%d\"/>\n", countHBC4);
        fprintf(fp, "  <feature name=\"HBF400\" count=\"%d\"/>\n", countHBF400);
        fprintf(fp, "  <feature name=\"SWEPTS\" count=\"%d\"/>\n", countSWEPTS);
        fprintf(fp, "  <feature name=\"RDSRC8P5G\" count=\"%d\"/>\n", countRDSRC8P5G);
        fprintf(fp, "  <feature name=\"RDMEAS8P5G\" count=\"%d\"/>\n", countRDMEAS8P5G);
        fprintf(fp, "  <feature name=\"WDSP1P25G\" count=\"%d\"/>\n", countWDSP1P25G);
        fprintf(fp, "  <feature name=\"WDSP2P5G\" count=\"%d\"/>\n", countWDSP2P5G);
        fprintf(fp, "  <feature name=\"RDSRCSPLIT\" count=\"%d\"/>\n", countRDSRCSPLIT);
        fprintf(fp, "</root>\n");
        fclose(fp);

        // Load the new FNE license restriction file:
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

} // namespace

#define TEST_PINS
#define TEST_LICENSING // must be first test because license check is done only once per program load

#ifdef TEST_PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  PrintTestName();
  isXSeries = !LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries");

  bool const isPinTest1Valid(-1 < pinTest1.GetSlotNumber());
  bool const isPinTest2Valid(-1 < pinTest2.GetSlotNumber());
  if (isPinTest1Valid && isPinTest2Valid)
    uconfig = DUAL;
  else if (isPinTest1Valid && !isPinTest2Valid)
    uconfig = ODD;
  else if (!isPinTest1Valid && isPinTest2Valid)
    uconfig = EVEN;
  if (verboseLevel() >= 2) {
    static char const *const configTypeName[] { "INVALID", "ODD", "EVEN", "DUAL" };
    std::cout << "Brick configuration: " << configTypeName[uconfig] << std::endl;
  }

  VERBOSE_CHECK(checkEqual(rfPins1, true, rfPins1.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins2, true, rfPins2.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins3, true, rfPins3.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins4, true, rfPins4.Valid()));
  VERBOSE_CHECK(checkEqual(rfPin1, true, rfPin1.Valid()));
  VERBOSE_CHECK(checkEqual(rfPin2, true, rfPin2.Valid()));
  VERBOSE_CHECK(checkEqual(rfPin3, true, rfPin3.Valid()));
  VERBOSE_CHECK(checkEqual(rfPin4, true, rfPin4.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins12, true, rfPins12.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins13, true, rfPins13.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins24, true, rfPins24.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins34, true, rfPins34.Valid()));
  VERBOSE_CHECK(checkEqual(rfPins1234, true, rfPins1234.Valid()));
  if (uconfig == DUAL) {
    rfPins12345678 = "rfPins12345678";
    VERBOSE_CHECK(checkEqual(rfPins12345678, true, rfPins12345678.Valid()));
  }
  
  
  //Check if configuration has WDSP or DigHB
  static int dig_slots[] = { 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                           77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };

  BoolS slot_valid;
  BoardInfoStruct bd; 
  for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++)
  {
  
      bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);

      if (slot_valid == true && (bd.PartName == "WDSP" || bd.PartName == "WDSPDIG"))
      { 
          isWDSP = true;
          break;
      }
       
  }
  
  dspPrMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");
}
#endif // TEST_PINS

#ifdef TEST_LICENSING
// warning: must be first test (after default tests) because license checkout is done only once per program load
// warning: write test so that license count can only increase to avoid loading license error
// warning: will fail if eut is rerun without unload
// This will test WDSP2P5G license being used for range 250MHz thru 2.5GHz.
// This also expects the ReddragonEUT_dual_license_unison_config.xs_wdsp to have just 1 generator in it.
// to test RDSRCSPLIT license with 1 generator. Because of that RDSRC8P5G, RDMEAS8P5G pins have changed to use 1 brick.
TEST(Licensing)
{
  PrintTestName();

  subTestHeader("HBC4");
  { subTestHeader("HBC4 No License", 3);
    LicenseRestriction licenseRestriction(0, 0, 0, 0, 0, 0, 0, 0); // licenses unavailable

    VERBOSE(RF.DefineSetup("setup_2pins", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_2pins"));
    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("setup_4pins")); // Not enough digitizer channels available and/or licensed
  }
  { subTestHeader("HBC4 1 License", 3);
    LicenseRestriction licenseRestriction1HBC4(1, 0, 0, 0, 0, 0, 0, 0);

    VERBOSE(RF.DefineSetup("setup_2pins", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_2pins"));
    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    if (uconfig == DUAL) {
      VERBOSE(RF.DefineSetup("setup_8pins", rfPins12345678, RF_MEASURE));
      NEGATIVE(RF.ResolveSetup("setup_8pins")); // Not enough digitizer channels available and/or licensed
    }
  }
  { subTestHeader("HBC4 2 Licenses", 3);
    LicenseRestriction licenseRestriction2HBC4(2, 0, 0, 0, 0, 0, 0, 0);

    VERBOSE(RF.DefineSetup("setup_2pins", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_2pins"));
    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    if (uconfig == DUAL) {
      VERBOSE(RF.DefineSetup("setup_8pins", rfPins12345678, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_8pins"));
    }
  }
  VERBOSE(RF.DeleteSetup("setup_2pins"));
  VERBOSE(RF.DeleteSetup("setup_4pins"));
  if (uconfig == DUAL)
    VERBOSE(RF.DeleteSetup("setup_8pins"));


  // WDSP2P5G test only for WDSP.  HB doesn't have a WDSP2P5G license.
  // The license errors will be for WDSP and not HB.
  subTestHeader("WDSP1P25G");
  { subTestHeader("WDSP1P25G No License at 250Msps");
    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    VERBOSE(RF.SelectSetup("setup_4pins"));
    VERBOSE(RF.SetDigitizer(rfPins1234, 250e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false)); // No license found for 400MHz ADC
    VERBOSE(RF.DeleteSetup("setup_4pins"));
  }
  { subTestHeader("WDSP1P25G No License over 250Msps");
    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    VERBOSE(RF.SelectSetup("setup_4pins"));
    NEGATIVE(RF.SetDigitizer(rfPins1234, 250.01e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false)); // No license found for 400MHz ADC
    VERBOSE(RF.DeleteSetup("setup_4pins"));
  }
  { subTestHeader("WDSP1P25G 1 License over 250Msps");
    LicenseRestriction licenseRestriction1P25G(2, 2, 0, 0, 0, 0, 1, 0); // license is available

    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    VERBOSE(RF.SelectSetup("setup_4pins"));
    VERBOSE(RF.SetDigitizer(rfPins1234, 250.01e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.DeleteSetup("setup_4pins"));
  }
  { subTestHeader("WDSP1P25G 1 License at 1.25Gsps");
    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    VERBOSE(RF.SelectSetup("setup_4pins"));
    VERBOSE(RF.SetDigitizer(rfPins1234, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.DeleteSetup("setup_4pins"));

    if (uconfig == DUAL) {
      subTestHeader("WDSP1P25G 1 License at 1.25Gsps but request 2 licenses");
      VERBOSE(RF.DefineSetup("setup_8pins", rfPins12345678, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_8pins"));
      VERBOSE(RF.SelectSetup("setup_8pins"));
      NEGATIVE(RF.SetDigitizer(rfPins12345678, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.DeleteSetup("setup_8pins"));
    }
  }
  { subTestHeader("WDSP1P25G 2 Licenses at 1.25Gsps");
    LicenseRestriction licenseRestriction1P25G(2, 2, 0, 0, 0, 0, 2, 0); // license is available

    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    VERBOSE(RF.SelectSetup("setup_4pins"));
    VERBOSE(RF.SetDigitizer(rfPins1234, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.DeleteSetup("setup_4pins"));

    if (uconfig == DUAL) {
      subTestHeader("WDSP2P5G 2 Licenses at 1.25Gsps and request 2 licenses");
      VERBOSE(RF.DefineSetup("setup_8pins", rfPins12345678, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_8pins"));
      VERBOSE(RF.SelectSetup("setup_8pins"));
      VERBOSE(RF.SetDigitizer(rfPins12345678, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_8pins"));
    }
  }
  { subTestHeader("WDSP2P5G 2 Licenses at 2.5Gsps");

    VERBOSE(RF.DefineSetup("setup_4pins", rfPins1234, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    VERBOSE(RF.SelectSetup("setup_4pins"));
    VERBOSE(RF.SetDigitizer(rfPins1234, 2.5e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.DeleteSetup("setup_4pins"));

    if (uconfig == DUAL) {
      subTestHeader("WDSP2P5G 2 Licenses at 2.5Gsps and request 2 licenses");
      VERBOSE(RF.DefineSetup("setup_8pins", rfPins12345678, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_8pins"));
      VERBOSE(RF.SelectSetup("setup_8pins"));
      VERBOSE(RF.SetDigitizer(rfPins12345678, 2.5e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_8pins"));
    }
  }

  subTestHeader("SWEPTS");
  { subTestHeader("SWEPTS No License", 3);
    LicenseRestriction licenseRestrictionOff(2, 2, 0, 0, 0, 0, 2, 0); // License is unavailable

    VERBOSE(RF.DefineSetup("msr", rfPin3, RF_MEASURE_SWEPT));
    NEGATIVE(RF.ResolveSetup("msr")); // No license found for Swept-S Measurements
  }
  { subTestHeader("SWEPTS 1 License", 3);
    LicenseRestriction licenseRestrictionOn (2, 2, 1, 0, 0, 0, 2, 0); // License is available

    VERBOSE(RF.DefineSetup("msr", rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup("msr"));
  }
  VERBOSE(RF.DeleteSetup("msr"));

  subTestHeader("RDSRC8P5G");
  { subTestHeader("RDSRC8P5G No Licenses", 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 0, 0, 0, 2, 0); // license unavailable

    VERBOSE(RF.DefineSetup("setup_Source6GHz", rfPin1, RF_SOURCE_CW));
    VERBOSE(RF.ResolveSetup("setup_Source6GHz"));

    VERBOSE(RF.SetSourceNoise(rfPin1, 8.5e9)); // no license limitation

    VERBOSE(RF.SetSource(rfPin1, -1.2, 6e9));
    NEGATIVE(RF.SetSource(rfPin1, -1.2, 6e9+1e-6)); // No license found for Tone 1 Sourcing 6GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Source6GHz"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure1PortVector(rfPin3, -2.0, 6e9, 10e3, 4));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin3, -2.0, 6e9+1e-6, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    FloatS1D freqs(3, 6e9);
    VERBOSE(RF.SetMeasure1PortVector(rfPin3, -2.0, freqs, 10e3, 4));
    freqs[1] = 6e9+1e-6;
    NEGATIVE(RF.SetMeasure1PortVector(rfPin3, -2.0, freqs, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, rfPin1, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, 6e9, 10e3, 4));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, 6e9+1e-6, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    freqs = 6e9;
    VERBOSE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, freqs, 10e3, 4));
    freqs[1] = 6e9+1e-6;
    NEGATIVE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, freqs, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 5e9, 6e9, 1e9, 4));
    NEGATIVE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 5e9+1e-6, 6e9+1e-6, 100e6, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    NEGATIVE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 6e9+1e-6, 6.2e9+1e-6, 100e6, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, rfPin1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 5e9, 6e9, 1e9, 4));
    NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 5e9+1e-6, 6e9+1e-6, 100e6, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 6e9+1e-6, 6.2e9+1e-6, 100e6, 4)); // No license  found for Sourcing 6GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));
  }
  { subTestHeader("RDSRC8P5G 1 License", 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 1, 0, 0, 2, 0); // License is available
 
    VERBOSE(RF.DefineSetup("setup_Source10GHz", rfPin1, RF_SOURCE_CW));
    VERBOSE(RF.ResolveSetup("setup_Source10GHz"));
    VERBOSE(RF.SelectSetup("setup_Source10GHz"));
    VERBOSE(RF.SetSource(rfPin1, -1.2, 10e9));
    VERBOSE(RF.DeleteSetup("setup_Source10GHz"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 5e9+1e-6, 6e9+1e-6, 100e6, 4));
    VERBOSE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 6e9+1e-6, 6.2e9+1e-6, 100e6, 4));
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, rfPin1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 5e9+1e-6, 6e9+1e-6, 100e6, 4));
    VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 6e9+1e-6, 6.2e9+1e-6, 100e6, 4));
    VERBOSE(RF.DisableModulation(rfPin1+rfPin3)); // measure Swept enables modulation
    VERBOSE(RF.DeleteSetup("setup_Measure"));
  }

  subTestHeader("RDMEAS8P5G");
  { subTestHeader("RDMEAS8P5G No Licenses", 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 1, 0, 0, 2, 0); // license unavailable

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin3, -2.0, 8.5e9, 2, 100, 8)); // No license found for Measuring 8GHz to 8.5GHz
    NEGATIVE(RF.SetMeasure1PortVector(rfPin3, -2.0, FloatS1D(2, 8.5e9), 2, 100, 8)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, rfPin1, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, 8.5e9, 10e3, 4)); // 2x No license found for Measuring 8GHz to 8.5GHz
    NEGATIVE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, FloatS1D(2, 8.5e9), 10e3, 4)); // 2x No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    NEGATIVE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 5e9+1e-6, 8e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
    NEGATIVE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 8e9+1e-6, 8.2e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, rfPin1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 5e9, 8e9, 1e9, 4));
    NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 5e9+1e-6, 8e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
    NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 8e9+1e-6, 8.2e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure8Ghz", rfPin3, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_Measure8Ghz"));
    VERBOSE(RF.SelectSetup("setup_Measure8Ghz"));

    VERBOSE(RF.SetDigitizer(rfPins3, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, 4e9, RF_LO_FREQUENCY, 1e6, false)); // no license limitation
    VERBOSE(RF.SetMeasureLOFrequency(rfPin3, 10e9, 0.0)); // no license limitation

    VERBOSE(RF.SetMeasure(rfPin3, RF_REFLECTED, -10.0, 8e9, 30.0e3));
    NEGATIVE(RF.SetMeasure(rfPin3, RF_REFLECTED, -10.0, 8e9+1e-6, 30.0e3)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.SetMeasureUser(rfPin3, RF_INCIDENT, -14.0, 8e9, -20e6, RF_FILTER_LOW_PASS, 1e9));
    NEGATIVE(RF.SetMeasureUser(rfPin3, RF_INCIDENT, -14.0, 8e9+1e-6, -20e6, RF_FILTER_LOW_PASS, 1e9)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.SetMeasureHarmonic(rfPin3, -2.0, 4e9, 2, 100, 8));
    NEGATIVE(RF.SetMeasureHarmonic(rfPin3, -2.0, 4e9+1e-6, 2, 100, 8)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.SetMeasureNoiseYFactor(rfPin3, 8e9, 8e9, rfPin1, 4));
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPin3, 8e9+1e-6, 8e9, rfPin1, 4)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.SetMeasureNoiseTermination(rfPin3, 8e9, rfPin1, 0.5, 4));
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPin3, 8e9+1e-6, rfPin1, 0.5, 4)); // No license found for Measuring 8GHz to 8.5GHz
    VERBOSE(RF.DeleteSetup("setup_Measure8Ghz"));
  }
  { subTestHeader("RDMEAS8P5G 1 License", 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 1, 1, 0, 2, 0); // License is available

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure1PortVector(rfPin3, -2.0, 8.5e9, 2, 100, 8)); 
    VERBOSE(RF.SetMeasure1PortVector(rfPin3, -2.0, FloatS1D(2, 8.5e9), 2, 100, 8));
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, rfPin1, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, 8.5e9, 10e3, 4));
    VERBOSE(RF.SetMeasure2PortVector(rfPin3, rfPin1, -2.0, FloatS1D(2, 8.5e9), 10e3, 4));
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 5e9+1e-6, 8e9+1e-6, 100e6, 4)); 
    VERBOSE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 8e9+1e-6, 8.2e9+1e-6, 100e6, 4)); 
    VERBOSE(RF.DeleteSetup("setup_Measure"));

    VERBOSE(RF.DefineSetup("setup_Measure", rfPin3, rfPin1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("setup_Measure"));
    VERBOSE(RF.SelectSetup("setup_Measure"));
    VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 5e9+1e-6, 8e9+1e-6, 100e6, 4));
    VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin1, -2.0, 8e9+1e-6, 8.2e9+1e-6, 100e6, 4)); 
    VERBOSE(RF.DisableModulation(rfPin1+rfPin3)); // measure Swept enables modulation
    VERBOSE(RF.DeleteSetup("setup_Measure"));
 
    VERBOSE(RF.DefineSetup("setup_Measure10Ghz", rfPin3, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("setup_Measure10Ghz"));
    VERBOSE(RF.SelectSetup("setup_Measure10Ghz"));
    VERBOSE(RF.SetMeasure(rfPin3, RF_REFLECTED, -10.0, 10e9, 30.0e3));
    VERBOSE(RF.SetMeasureUser(rfPin3, RF_INCIDENT, -14.0, 10e9, -20e6, RF_FILTER_LOW_PASS, 1e9));
    VERBOSE(RF.SetMeasureHarmonic(rfPin3, -2.0, 5e9, 2, 100, 8));
    VERBOSE(RF.SetMeasureNoiseYFactor(rfPin3, 10e9, 8e9, rfPin1, 4));
    VERBOSE(RF.SetMeasureNoiseTermination(rfPin3, 10e9, rfPin1, 0.5, 4));
    VERBOSE(RF.DeleteSetup("setup_Measure10Ghz"));
  }

  // RDSRCSPLIT license check needs to be done after the other license checkes because this depends on those licenses as well.
  {
    subTestHeader("RDSRCSPLIT");

    struct ResourceModeStruct
    {
      RFResourceModeS ResourceMode;
      bool            NeedLicense;

      ResourceModeStruct(RFResourceModeS ResourceMode, bool NeedLicense) :
        ResourceMode(ResourceMode), NeedLicense(NeedLicense) {}
    };
    
    std::vector<ResourceModeStruct> resourceModeStruct = {
      // ResourceMode           LicenseRequired
      // ------------           ---------------
      { RF_GEN_SPLIT,           true  },
      { RF_GEN_RESERVED,        false },
      { RF_GEN_SPLIT_RESERVED,  true  }, 
      { RF_DIG_SAME_BOARD,      false }, 
      { RF_DIG_DISTINCT_BOARD,  false },
      { RF_EXTERNAL,            false },
      { RF_GEN_SPLIT_EXTERNAL,  true  }, 
      { RF_GEN_SPLIT_VECTOR,    true  },
      { RF_DEFAULT_MODE,        false },
    };

    RFSetupModeS setupMode(RF_SOURCE_CW);
      
    // Test no split license available will cause error if split license is needed.
    for (auto test : resourceModeStruct) {
      RFResourceModeS resourceMode(test.ResourceMode);
      bool needLicense(test.NeedLicense);

      std::stringstream ss;
      ss << "RDSRCSPLIT No License " << resourceMode << " License Required: " << (needLicense ? "true" : "false");
      subTestHeader(ss.str());

      VERBOSE(RF.DefineSetup("Test", rfPin1, setupMode, resourceMode));
      VERBOSE(RF.ResolveSetup("Test"));
      VERBOSE(RF.SelectSetup("Test"));
      if (needLicense) {
        NEGATIVE(RF.SetSource(rfPin1, -1.2, 1.25e9)); // No Split Mode License found give error
      }
      else {
        VERBOSE(RF.SetSource(rfPin1, -1.2, 1.25e9));
      }             
      VERBOSE(RF.DeleteSetup("Test"));
    }

    {
      LicenseRestriction licenseRestriction(2, 2, 1, 1, 1, 2, 2, 1); // Split License is available
      
      // Test split license available and no error if split license is needed.
      for (auto test : resourceModeStruct) {
        RFResourceModeS resourceMode(test.ResourceMode);
        bool needLicense(test.NeedLicense);

        std::stringstream ss;
        ss << "RDSRCSPLIT Have License " << resourceMode << " License Required: " << (needLicense ? "true" : "false");
        subTestHeader(ss.str());

        VERBOSE(RF.DefineSetup("Test", rfPin1, setupMode, resourceMode));
        VERBOSE(RF.ResolveSetup("Test"));
        VERBOSE(RF.SelectSetup("Test"));
        VERBOSE(RF.SetSource(rfPin1, -1.2, 1.25e9)); // Split License available 
        VERBOSE(RF.DeleteSetup("Test"));
      }
    }
  }
}
#endif // TEST_LICENSING

