/*************************************************************************\
* (c) Copyright 2019-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestReddragonLibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "cap/area/CapArea.h" //to test NamedBuffer CAP Interface
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "data_buffer/DataBuffer.h"
#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "support_lib/rf/rfUnitTestDebug.h"
#include "support_lib/rf/rf_math.h"
#include "UTL_ModelSupport.h"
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

  bool is6GHzGen(false);

  int siteInfo = 11;

  double const tolerance(1e-10);

  enum ConfigType { INVALID, ODD, EVEN, DUAL } uconfig = INVALID;

  RF_SETUP_MODE const setupModes[] {RF_AWG_RESERVED, RF_DIG_RESERVED, RF_SOURCE_CW, RF_SOURCE_MOD, RF_SOURCE_2TONE, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD, RF_SOURCE_NOISE, RF_MEASURE, RF_MEASURE_LOG_AMP, RF_MEASURE_VECTOR, RF_MEASURE_SWEPT, RF_MEASURE_EXTENDED};
  RF_TONE const tones[] {RF_TONE_1, RF_TONE_2, RF_TONE_BOTH};
  RF_MODULATION_MODE const modulations[] {RF_MODULATION_I, RF_MODULATION_Q, RF_MODULATION_I_Q};
  RF_AVERAGE_MODE const averageModes[] {RF_AVERAGE_UTP, RF_AVERAGE_POWER};
  RF_DATA_MODE const dataModes[] {RF_DATA_CALIBRATED, RF_DATA_RAW};
  char const *const averageModeStrs[] {"RF_AVERAGE_UTP", "RF_AVERAGE_POWER"};
  char const *const dataModeStrs[] {"RF_DATA_CALIBRATED", "RF_DATA_RAW"};

  bool isSourceModulation(RF_SETUP_MODE setupMode) { return (setupMode & RF_SOURCE_CW) && (setupMode & RF_SETUP_AWG); }
  bool isSource2Tones(RF_SETUP_MODE setupMode) { return (setupMode & RF_SOURCE_CW) && (setupMode & RF_SETUP_2ND_GEN); }
  RF_MODULATION_MODE getModulationOther(RF_MODULATION_MODE modulation) { return (RF_MODULATION_I == modulation) ? RF_MODULATION_Q : RF_MODULATION_I; } // default to I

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

  std::string const &rfSetupModeName(RF_SETUP_MODE mode) {
    static std::string const names[] = {"RF_AWG_RESERVED", "RF_DIG_RESERVED", "RF_SOURCE_CW", "RF_SOURCE_MOD",
                                        "RF_SOURCE_2TONE", "RF_SOURCE_2TONE_MOD", "RF_SOURCE_2TONE_CW_MOD", "RF_SOURCE_NOISE",
                                        "RF_MEASURE", "RF_MEASURE_LOG_AMP", "RF_MEASURE_VECTOR", "RF_MEASURE_SWEPT",
                                        "UNKNOWN"};
    return names[(RF_AWG_RESERVED)        ?  0 :
                 (RF_DIG_RESERVED)        ?  1 :
                 (RF_SOURCE_CW)           ?  2 :
                 (RF_SOURCE_MOD)          ?  3 :
                 (RF_SOURCE_2TONE)        ?  4 :
                 (RF_SOURCE_2TONE_MOD)    ?  5 :
                 (RF_SOURCE_2TONE_CW_MOD) ?  6 :
                 (RF_SOURCE_NOISE)        ?  7 :
                 (RF_MEASURE)             ?  8 :
                 (RF_MEASURE_LOG_AMP)     ?  9 :
                 (RF_MEASURE_VECTOR)      ? 10 :
                 (RF_MEASURE_SWEPT)       ? 11 :
                                            12];
  }

} // namespace

//space for dig and measure setting data
namespace
{
    // current measure info
    struct REDDRAGON_MEASURE_DATA
    {
        double sample_rate;
        unsigned long samples;
        unsigned int  bin;
        double if_frequency;
        double diplexer_frequency;
        UTL::RF_FILTER_TYPE pm_filter_type; // port module filter
        double pm_filter_frequency; // port module filter
        // Dig specific parameters
        bool   Dig_DDC;
        int    Dig_DecRatio;
        UTL::DSP_FILTER_TYPE Dig_FilterType;
        double Dig_FilterFrequency;
        double Dig_ConverterRate;
    };
    
    //DigHB SetMeasure Data
    const REDDRAGON::FCDigSettings dataDIGHB[2][8] = 
    {
            { // [0] = Filter Combo #1, CW, 1.5MHz, All Scaler, IF Center freq 1.101MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?  //     Resolution BW
            //    -----------,  -------,   --------, ----------------, ----------, --------,       --------------
            {       1,          1.125e6,       16,        384.0e6,        128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       1,          1.125e6,    30000,        384.0e6,        128,       true    },  //    100Hz (10ms)
            {       1,          1.125e6,    10000,        384.0e6,        128,       true    },  //    300Hz
            {       1,          1.125e6,     3000,        384.0e6,        128,       true    },  //    1kHz
            {       1,          1.125e6,     1000,        384.0e6,        128,       true    },  //    3kHz
            {       1,          1.125e6,      600,        384.0e6,         64,       true    },  //    10kHz
            {       1,          1.125e6,      200,        384.0e6,         64,       true    },  //    30kHz
            {       1,          1.125e6,      120,        384.0e6,         32,       true    }   //    100kHz
        },
        { // [1] = Filter Combo #8, CW, 160MHz, AC 160, IF Center Freq 300MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?   //    Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------, -------        --------------
            {       8,          288.0e6,       16,        384.0e6,        128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       8,          288.0e6,    30000,        384.0e6,        128,       true    },  //    100Hz (10ms)
            {       8,          288.0e6,    10000,        384.0e6,        128,       true    },  //    300Hz
            {       8,          288.0e6,     3000,        384.0e6,        128,       true    },  //    1kHz
            {       8,          288.0e6,     1000,        384.0e6,        128,       true    },  //    3kHzx
            {       8,          288.0e6,      600,        384.0e6,         64,       true    },  //    10kHz
            {       8,          288.0e6,      200,        384.0e6,         64,       true    },  //    30kHz
            {       8,          288.0e6,      120,        384.0e6,         32,       true    }   //    100kHz
        }
    };

    //WDSP SetMeasure Data
    const REDDRAGON::FCDigSettings dataWDSP[3][8] = 
    {
        { // [0] = Filter Combo #1, CW, 1.5MHz, All Scaler, IF Center freq 1.101MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio    ddc on?      //  Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------,  --------,       -------------
            {       1,          900.0e3,      128,        1.8432e9,         64,       true    },  //   0Hz (really 187.5kHz, or 5.333usec)
            {       1,          900.0e3,    36000,        1.8432e9,        512,       true    },  //   100Hz (10ms)
            {       1,          900.0e3,    12000,        1.8432e9,        512,       true    },  //   300Hz
            {       1,          900.0e3,     3600,        1.8432e9,        512,       true    },  //   1kHz
            {       1,          900.0e3,     1200,        1.8432e9,        512,       true    },  //   3kHz
            {       1,          900.0e3,      720,        1.8432e9,        256,       true    },  //   10kHz
            {       1,          900.0e3,      240,        1.8432e9,        256,       true    },  //   30kHz
            {       1,          900.0e3,      144,        1.8432e9,        128,       true    }   //   100kHz
        },
        
        { // [1] = Filter Combo #8, CW, 160MHz, AC 160, IF Center Freq 300MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio    ddc on?      //  Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------,  --------,       --------------
            {       9,          288.0e6,      128,        2.304e9,          96,       true    },  //   0Hz (really 187.5kHz, or 5.333usec)
            {       9,          288.0e6,    60000,        2.304e9,         384,       true    },  //   100Hz (10ms)
            {       9,          288.0e6,    20000,        2.304e9,         384,       true    },  //   300Hz
            {       9,          288.0e6,    12000,        2.304e9,         192,       true    },  //   1kHz
            {       9,          288.0e6,     4000,        2.304e9,         192,       true    },  //   3kHzx
            {       9,          288.0e6,     2400,        2.304e9,          96,       true    },  //   10kHz
            {       9,          288.0e6,      800,        2.304e9,          96,       true    },  //   30kHz
            {       9,          288.0e6,      480,        2.304e9,          48,       true    },  //   100kHz
        },
        
          // [0] = Filter Combo #17 aka "2A" - Replacement for Filter Combo #1 for Freqs < 600MHz
          // 
        {                                                                                       
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?  //     Resolution BW
            //    -----------,  -------,   --------, ----------------, ----------, --------,       --------------
            {       17,           4.8e6,       12,       2.4576e9,       1024,       true    },  //    0Hz (really 200kHz, or 5usec)
            {       17,           4.8e6,     3008,       2.4576e9,       8192,       true    },  //    100Hz (10ms)
            {       17,           4.8e6,     1008,       2.4576e9,       8192,       true    },  //    300Hz
            {       17,           4.8e6,      304,       2.4576e9,       8192,       true    },  //    1kHz
            {       17,           4.8e6,      208,       2.4576e9,       4096,       true    },  //    3kHz
            {       17,           4.8e6,      240,       2.4576e9,       1024,       true    },  //    10kHz
            {       17,           4.8e6,       80,       2.4576e9,       1024,       true    },  //    30kHz
            {       17,           4.8e6,       24,       2.4576e9,       1024,       true    }   //    100kHz
        }
        
    };
    
    const REDDRAGON::FCDigSettings vectorCommonSettingDigHB[2][8] = 
    {
        {
            // [0] = Filter Combo #1, CW, 1.5MHz, All Scaler, IF Center freq 1.101MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio    ddc on?      //   Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------,  -------,         -------------
            {       1,          1.125e6,       16,        384.0e6,         128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       1,          1.125e6,    30000,        384.0e6,         128,       true    },  //    100Hz (10ms)
            {       1,          1.125e6,    10000,        384.0e6,         128,       true    },  //    300Hz
            {       1,          1.125e6,     3000,        384.0e6,         128,       true    },  //    1kHz
            {       1,          1.125e6,     1000,        384.0e6,         128,       true    },  //    3kHz
            {       1,          1.125e6,      600,        384.0e6,          64,       true    },  //    10kHz
            {       1,          1.125e6,      200,        384.0e6,          64,       true    },  //    30kHz
            {       1,          1.125e6,      120,        384.0e6,          32,       true    },  //    100kHz
        },
        { // [1] = Filter Combo #8, CW, 160MHz, AC 160, IF Center Freq 300MHz
            //                                                                                        
            //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?   //    Resolution BW
            //    -----------,  -------,   --------, ----------------, -----------, -------        --------------
            {       8,          288.0e6,       16,        384.0e6,        128,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
            {       8,          288.0e6,    30000,        384.0e6,        128,       true    },  //    100Hz (10ms)
            {       8,          288.0e6,    10000,        384.0e6,        128,       true    },  //    300Hz
            {       8,          288.0e6,     3000,        384.0e6,        128,       true    },  //    1kHz
            {       8,          288.0e6,     1000,        384.0e6,        128,       true    },  //    3kHzx
            {       8,          288.0e6,      600,        384.0e6,         64,       true    },  //    10kHz
            {       8,          288.0e6,      200,        384.0e6,         64,       true    },  //    30kHz
            {       8,          288.0e6,      120,        384.0e6,         32,       true    }   //    100kHz
        }
        
    };
     
    const REDDRAGON::FCDigSettings vectorCommonSettingWDSP[2][8] = 
    {
        
        {
                // [0] = Filter Combo #9, CW, 160MHz, AC 160, IF Center Freq 300MHz
                //                                                                                        
                //  FilterCombo     LO Offset   Samples    ConverterRate    Dec Ratio    ddc on?      //     Resolution BW
                //  -----------,   --------,   --------, ----------------, -----------,  ------- ,         ---------------
                {       9,       204.806250e6,    128,        2.4576e9,         96,       true    },  //    0Hz (really 187.5kHz, or 5.333usec)
                {       9,       204.806250e6,  96000,        2.4576e9,        256,       true    },  //    100Hz (10ms)
                {       9,       204.806250e6,  32000,        2.4576e9,        256,       true    },  //    300Hz
                {       9,       204.806250e6,   9600,        2.4576e9,        256,       true    },  //    1kHz
                {       9,       204.806250e6,   3200,        2.4576e9,        256,       true    },  //    3kHz
                {       9,       204.806250e6,    960,        2.4576e9,        256,       true    },  //    10kHz
                {       9,       204.806250e6,    320,        2.4576e9,        256,       true    },  //    30kHz
                {       9,       204.806250e6,    192,        2.4576e9,        128,       true    },  //    100kHz
        },
        
        {                                                                                       
                //    FilterCombo   LO Offset   Samples    ConverterRate    Dec Ratio   ddc on?  //     Resolution BW
                //    -----------,  -------,   --------, ----------------, ----------, --------,       --------------
                {       17,           4.8e6,       12,       2.4576e9,       1024,       true    },  //    0Hz (really 200kHz, or 5usec)
                {       17,           4.8e6,     3008,       2.4576e9,       8192,       true    },  //    100Hz (10ms)
                {       17,           4.8e6,     1008,       2.4576e9,       8192,       true    },  //    300Hz
                {       17,           4.8e6,      304,       2.4576e9,       8192,       true    },  //    1kHz
                {       17,           4.8e6,      208,       2.4576e9,       4096,       true    },  //    3kHz
                {       17,           4.8e6,      240,       2.4576e9,       1024,       true    },  //    10kHz
                {       17,           4.8e6,       80,       2.4576e9,       1024,       true    },  //    30kHz
                {       17,           4.8e6,       24,       2.4576e9,       1024,       true    }   //    100kHz
        }
        
    };
    
    REDDRAGON_MEASURE_DATA GetMeasureData(int fcNum, bool isWDSP, double band = 0, bool isVector = false)
    {
        
        // look for bandwidth index and save it
        static double bands[8] = { 0.0, 100.0, 300.0, 1000.0, 3000.0, 10000.0, 30000.0, 100000.0 };
        unsigned short index;
        for (index = 0 ; index < 8 ; ++index)
            if (band <= bands[index])
                break;
        if (index == 8)
            --index; 
            
        int res_bw_index = ((index >= 0) && (index < 8)) ? index : (8 - 1);      
    
        // digitizer data per filter combination and resolution bandwidth
        int filt_index = 1;
        switch (fcNum) {
            case 1:  filt_index = 0; break;
            case 8:  filt_index = 1; break;
            case 9:  filt_index = isVector ? 0 : 1; break;
            case 17: filt_index = isVector ? 1 : 2; break;
            default: filt_index = 1; break;
        }    
        
        REDDRAGON_MEASURE_DATA data;
        
        REDDRAGON::FCDigSettings digSettings = isWDSP? (isVector? vectorCommonSettingWDSP[filt_index][res_bw_index] : dataWDSP[filt_index][res_bw_index])
                : (isVector? vectorCommonSettingDigHB[filt_index][res_bw_index] : dataDIGHB[filt_index][res_bw_index]);
        
        REDDRAGON::IFFilterCombo selectedCombo = REDDRAGON::filterCombos[fcNum - 1];

        //get IF params to be used with SetMeasureUser and SetDigitzer APIs
        REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(fcNum, data.pm_filter_frequency, data.pm_filter_type, data.diplexer_frequency);
        
        /////////////////////
        //populate DSP filter info
        data.Dig_FilterType = selectedCombo.dspFilterType;
        data.Dig_FilterFrequency = selectedCombo.dspFilterFrequency;
        
         //populate all Dig Params from table
        data.Dig_ConverterRate = digSettings.ConverterRate;
        data.Dig_DecRatio = digSettings.DecimationRatio;
        data.sample_rate = digSettings.ConverterRate / digSettings.DecimationRatio;
        data.if_frequency = digSettings.LOOffset;
        data.samples = digSettings.Samples;
        data.Dig_DDC = digSettings.ddcOn;
        
        return data;
    }
     
}

#define TEST_PINS
#define TEST_DEFAULTS
// Disabled Licensing test due to intermittent EUT errors when loading the licensing file
// Issue only happens in the runtest phase of a build, cannot reproduce in 10k runs running the EUT manually
//#define TEST_LICENSING // must be first test because license check is done only once per program load
//#define TEST_DEFAULTS_MEASURE //also disable this with licensing since it depends on cached values post Licensing Test
#define TEST_SETUPS
#define TEST_RF_CONFIG
#define TEST_TRIGGERS
#define TEST_SOURCE
#define TEST_MEASURE
#define TEST_VECTOR_1PORT
#define TEST_VECTOR_2PORT   // dual brick 4/2 sites disabled
#define TEST_MEASURE_SWEPT
#define TEST_MEASURE_8GHZ
#define TEST_NOISE_MEASURE
#define TEST_NOISE_SOURCE
#define TEST_CONSTRAINTS
#define TEST_ERRORS
#define TEST_UP_CONVERSION
#define TEST_SAMPLING_MODE
#define TEST_SWG_HSB_SEQUENCE
#define TEST_UTP_AVG_CONSTRAINTS
#define TEST_INITIALIZE
#define TEST_ADD_CAL_FREQ
#define TEST_RF_USER_CAL
#define TEST_RF_DATABUFF_USAGE1
#define TEST_RF_DATABUFF_USAGE2
#define TEST_RF_DATABUFF_CAP_AREA //must go after DATABUFF_USAGE2 because it uses NamedBuffers created in that test
#define TEST_RF_DATABUFF_CAP_AREA_GUI_USAGE
#define TEST_READ_TEMPERATURE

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

  Loadboard* lb = (Loadboard *)TR_FindSymbol("my_lb", EV_LOADBOARD);
  CHECK(lb != NULL);
  if (lb != NULL) {
      EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
  }
  siteInfo =  ((uconfig == DUAL)?2:1)*10 + LoadedSites.GetLargestSite();
  cout << "siteInfo = " << siteInfo << endl;

  //Check if configuration has WDSP or DigHB
  static int dig_slots[] = { 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                           77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };

  BoolS slot_valid;
  BoardInfoStruct bd;
  //std::cout << __LINE__ << " isWDSP = " << isWDSP << std::endl;

  for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++)
  {
      bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);

      if (slot_valid == true && (bd.PartName == "WDSP" || bd.PartName == "WDSPDIG" || bd.PartName == "PHX_WDSP"))
      {
          isWDSP = true;
          //std::cout << __LINE__ << " isWDSP = " << isWDSP << std::endl;
          setExtendedValidation(true); // Turn on ExtendedValidation so wdsp driver will run thru valdiate.
          break;
      }
  }
  //std::cout << __LINE__ << " isWDSP = " << isWDSP << std::endl;
  //std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;
  static int gen_slots[] = { 192, 193, 194, 195, 196 };
  for (int ii = 0; ii < sizeof(gen_slots)/sizeof(gen_slots[0]) && !is6GHzGen; ii++)
  {
      bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, gen_slots[ii], slot_valid);

      if (slot_valid && bd.PartName == "RFE_GEN_SGMA_6G")
          is6GHzGen = true;
      //std::cout << "slot_valid = " << slot_valid << " genType = " << bd.PartName << std::endl;
  }
  //std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;
  dspPrMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");
}
#endif // TEST_PINS

#ifdef TEST_DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DefaultsSourceCW)
{
  PrintTestName();

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  //VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetAWGCarrier(rfPin1, RF_MODULATION_I), 0.0));
  //VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetAWGCommonModeOffset(rfPin1, RF_MODULATION_I), 0.0));
  //VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetAWGConnectState(rfPin1, RF_MODULATION_I)));
  //VERBOSE_CHECK(checkClose(rfPin1, 1.0, RF.GetAWGGain(rfPin1, DSP_ANALOG_GAIN, RF_MODULATION_I), 0.0));
  //VERBOSE_CHECK(checkClose(rfPin1, 1.0, RF.GetAWGGain(rfPin1, DSP_DIGITAL_GAIN, RF_MODULATION_I), 0.0));
  //VERBOSE_CHECK(checkEqual(rfPin1, 1, RF.GetAWGInterpolationRatio(rfPin1, RF_MODULATION_I)));
  //VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGMarkerState(rfPin1, DSP_MARKER_1, RF_MODULATION_I)));
  //VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGMarkerState(rfPin1, DSP_MARKER_2, RF_MODULATION_I)));
  //VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGMarkerState(rfPin1, DSP_MARKER_ALL, RF_MODULATION_I)));
  //VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_NORMAL, RF.GetAWGQInversion(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_SAMPLING_AUTO, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_I)));
  //VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGUpconversionMode(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetModulationState(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_NOISE_OFF, RF.GetNoiseSource(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceConnectState(rfPin1)));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceFrequency(rfPin1), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceLevel(rfPin1), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceLevelOffset(rfPin1), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceNoiseConnectState(rfPin1)));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceNoiseFrequency(rfPin1), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, -174.0, RF.GetSourceLevelRange(rfPin1, RF_LEVEL_RANGE_LOWER), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, 19.0, RF.GetSourceLevelRange(rfPin1, RF_LEVEL_RANGE_UPPER), 0.0));

  VERBOSE(RF.DeleteSetup("setup"));

  VERBOSE_CHECK(UTLRuntimeSupport::GetCompatibilityLevel() > 1);
}

TEST(DefaultsSourceMod)
{
  PrintTestName();

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetAWGCarrier(rfPin1, RF_MODULATION_I), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetAWGCommonModeOffset(rfPin1, RF_MODULATION_I), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetAWGConnectState(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkClose(rfPin1, 1.0, RF.GetAWGGain(rfPin1, DSP_ANALOG_GAIN, RF_MODULATION_I), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, 1.0, RF.GetAWGGain(rfPin1, DSP_DIGITAL_GAIN, RF_MODULATION_I), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin1, 1, RF.GetAWGInterpolationRatio(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGMarkerState(rfPin1, DSP_MARKER_1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGMarkerState(rfPin1, DSP_MARKER_2, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGMarkerState(rfPin1, DSP_MARKER_ALL, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_NORMAL, RF.GetAWGQInversion(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_SAMPLING_AUTO, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGUpconversionMode(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetModulationState(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_NOISE_OFF, RF.GetNoiseSource(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceConnectState(rfPin1)));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceFrequency(rfPin1), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceLevel(rfPin1), 0.0));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceLevelOffset(rfPin1), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceNoiseConnectState(rfPin1)));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetSourceNoiseFrequency(rfPin1), 0.0));

  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(DefaultsMeasure)
{
  if ( siteInfo == 24 ) { 
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled for dualBrick4SitesTest and moved after Licensing test." << std::endl;
    return;
  }
  PrintTestName();

  double digConverterRate = isWDSP? 1.9e9 : 2e8;

  VERBOSE(RF.DefineSetup("setup", rfPin2, RF_MEASURE));
  // LicenseRestriction: Error loading license: There are existing checked out features that
  // exceed the restriction counts: HBC4
  // Moved after licensing test - dualBrick4Sitestest
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetDigitizerCarrier(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, digConverterRate, RF.GetDigitizerConverterRate(rfPin2), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin2, 1, RF.GetDigitizerDecimationRatio(rfPin2)));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetDigitizerFilterFrequency(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetDigitizerIFFrequency(rfPin2), 0.0));;
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetDigitizerLOFrequency(rfPin2), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin2, 1, RF.GetDigitizerLoops(rfPin2)));
  VERBOSE_CHECK(checkEqual(rfPin2, RF_LOW_PRECISION, RF.GetDigitizerPrecision(rfPin2)));
  VERBOSE_CHECK(checkEqual(rfPin2, CONNECT_OFF, RF.GetIFOutputConnectState(rfPin2)));
  VERBOSE_CHECK(checkClose(rfPin2, UTL_FAIL_VALUE, RF.GetInvalidMeasureValue(rfPin2), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin2, RF_AVERAGE_UTP, RF.GetMeasureAverageMode(rfPin2)));
  VERBOSE_CHECK(checkEqual(rfPin2, 1, RF.GetMeasureAverages(rfPin2)));
  VERBOSE_CHECK(checkEqual(rfPin2, 1, RF.GetMeasureBin(rfPin2)));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureFilterFrequency(rfPin2), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin2, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPin2)));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureFrequency(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureIFFrequency(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureIFGain(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureLOFrequency(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureLOOffset(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureLevel(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureLevelOffset(rfPin2), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin2, RF_SCALAR, RF.GetMeasureMode(rfPin2)));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureNoiseDUTGain(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureNoiseSourceFrequency(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureOccupiedBandwidth(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureRFGain(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureResolutionBandwidth(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureSampleRate(rfPin2), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin2, 1, RF.GetMeasureSamples(rfPin2)));
  VERBOSE_CHECK(checkEqual(rfPin2, RF_SEQUENCE_INTERNAL, RF.GetMeasureSequenceMode(rfPin2)));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetMeasureVectorWait(rfPin2), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin2, RF_PATH_NORMAL, RF.GetPathMode(rfPin2)));
  VERBOSE_CHECK(checkClose(rfPin2, 0.0, RF.GetTriggerDelay(rfPin2), 0.0));
  VERBOSE_CHECK(checkClose(0.0, RF.GetSweptMeasureFrequencies(), 0.0));
  UnsignedM dataM;
  VERBOSE(RF.ReadDigitizerTriggerSkew(rfPin2, dataM, UTL_VOID));
  VERBOSE_CHECK(checkClose(rfPin2, 4294967278/*TODO what is this value (0xFFFFFFEE)? why not 0.0*/, dataM, 0.0));

  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(DefaultsOther)
{
  PrintTestName();

  //VERBOSE_CHECK(checkEqual(rfPin2, RF_AUTOCAL_DISCONNECTED, RF.GetAutoCalLoadBoardConnectionMode(rfPin1)));
  //VERBOSE_CHECK(checkEqual(rfPins12, RF_AUTOCAL_DISCONNECTED, RF.GetAutoCalLoadBoardConnectionMode(rfPin1, rfPin2)));
  VERBOSE_CHECK(checkEqual("", RF.GetAutoCalLoadBoardSerial()));
  VERBOSE_CHECK(checkEqual(RF_AUTOCAL_32, RF.GetAutoCalLoadBoardType()));
  VERBOSE_CHECK_FALSE(RF.GetQuietMode());
  VERBOSE_CHECK(checkClose(1.0, RF.GetTimeout(), 0.0));
}

#endif // TEST_DEFAULTS

#ifdef TEST_LICENSING
// warning: must be first test (after default tests) because license checkout is done only once per program load
// warning: write test so that license count can only increase to avoid loading license error
// warning: will fail if eut is rerun without unload
TEST(Licensing)
{
  PrintTestName();

  subTestHeader("HBC4");
  { subTestHeader("HBC4 No License", 3);
    LicenseRestriction licenseRestriction(0, 0, 0, 0, 0, 0, 0, 0); // licenses unavailable

    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
    }
    else {  // dual 2/4 sites
        VERBOSE(RF.DefineSetup("setup_2pins", (siteInfo==24)?rfPins1:rfPins12, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_2pins"));
        VERBOSE(RF.DefineSetup("setup_4pins", (siteInfo==24)?rfPins12:rfPins1234, RF_MEASURE));
    }
    NEGATIVE(RF.ResolveSetup("setup_4pins")); // Not enough digitizer channels available and/or licensed
  }
  { subTestHeader("HBC4 1 License", 3);
    LicenseRestriction licenseRestriction1HBC4(1, 0, 0, 0, 0, 0, 0, 0);

    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
    }
    else {
        VERBOSE(RF.DefineSetup("setup_2pins", (siteInfo==24)?rfPins1:rfPins12, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_2pins"));
        VERBOSE(RF.DefineSetup("setup_4pins", (siteInfo==24)?rfPins12:rfPins1234, RF_MEASURE));
    }
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    if (uconfig == DUAL) {
      VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
      NEGATIVE(RF.ResolveSetup("setup_8pins")); // Not enough digitizer channels available and/or licensed
    }
  }
  { subTestHeader("HBC4 2 Licenses", 3);
    LicenseRestriction licenseRestriction2HBC4(2, 0, 0, 0, 0, 0, 0, 0);

    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
    }
    else {
        VERBOSE(RF.DefineSetup("setup_2pins", (siteInfo==24)?rfPins1:rfPins12, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_2pins"));
        VERBOSE(RF.DefineSetup("setup_4pins", (siteInfo==24)?rfPins12:rfPins1234, RF_MEASURE));
    }
    VERBOSE(RF.ResolveSetup("setup_4pins"));
    if (uconfig == DUAL) {
      VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_8pins"));
    }
  }
  if ( siteInfo != 12 )
      VERBOSE(RF.DeleteSetup("setup_2pins"));
  VERBOSE(RF.DeleteSetup("setup_4pins"));
  if (uconfig == DUAL)
    VERBOSE(RF.DeleteSetup("setup_8pins"));

  // HBF400 tests are only for HB.  WDSP doesn't have a HBF400 license.
  // The license errors will be for HB and not WDSP.
  if (!isWDSP) {
    subTestHeader("HBF400");
    { subTestHeader("HBF400 No License", 3);
        LicenseRestriction licenseRestriction(2, 0, 0, 0, 0, 0, 0, 0); // licenses unavailable

      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      // TODO (ref. SPR181347): Enable next line after RD driver is fixed to allow up to 250Msps without an HBF400 license when DIGHB is being used
      //VERBOSE(RF.SetDigitizer(rfPins1234, 250e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      NEGATIVE(RF.SetDigitizer(rfPins12, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false)); // No license found for 400MHz ADC
      VERBOSE(RF.DeleteSetup("setup_4pins"));
    }
    { subTestHeader("HBF400 1 License", 3);
        LicenseRestriction licenseRestriction1HBC4(2, 1, 0, 0, 0, 0, 0, 0);

      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 250e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.SetDigitizer(rfPins12, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));

      if (uconfig == DUAL) {
        VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_8pins"));
        VERBOSE(RF.SelectSetup("setup_8pins"));
        VERBOSE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 250e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
        NEGATIVE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false)); // Two 400Mhz ADC license instances are required to use 400Mhz in more than four channels
        VERBOSE(RF.DeleteSetup("setup_8pins"));
      }
    }
    { subTestHeader("HBF400 2 Licenses", 3);
        LicenseRestriction licenseRestriction1HBC4(2, 2, 0, 0, 0, 0, 0, 0);

      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 250e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.SetDigitizer(rfPins12, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));

      if (uconfig == DUAL) {
        VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_8pins"));
        VERBOSE(RF.SelectSetup("setup_8pins"));
        VERBOSE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 250e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
        VERBOSE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.DeleteSetup("setup_8pins"));
      }
    }
  }
  else { // WDSP
    // WDSP1P25G tests are only for WDSP.  HB doesn't have a WDSP1P25G license.
    // The license errors will be for WDSP and not HB.
    subTestHeader("WDSP1P25G");
    { subTestHeader("WDSP1P25G No License at 250Msps");
      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 250e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false)); // No license needed for 250Msps and under
      VERBOSE(RF.DeleteSetup("setup_4pins"));
    }
    { subTestHeader("WDSP1P25G No License over 250Msps");
      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      NEGATIVE(RF.SetDigitizer(rfPins12, 250.01e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false)); // No license found for greater than 250Msps
      VERBOSE(RF.DeleteSetup("setup_4pins"));
    }
    { subTestHeader("WDSP1P25G 1 License over 250Msps");
      LicenseRestriction licenseRestriction1P25G(2, 2, 0, 0, 0, 1, 0, 0); // license is available

      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 250.01e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));
    }
    { subTestHeader("WDSP1P25G 1 License at 1.25Gsps");
      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));

      if (uconfig == DUAL) {
        subTestHeader("WDSP1P25G 1 License at 1.25Gsps but request 2 licenses");
        VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_8pins"));
        VERBOSE(RF.SelectSetup("setup_8pins"));
        NEGATIVE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
        VERBOSE(RF.DeleteSetup("setup_8pins"));
      }
    }
    { subTestHeader("WDSP1P25G 2 Licenses at 1.25Gsps");
      LicenseRestriction licenseRestriction1P25G(2, 2, 0, 0, 0, 2, 0, 0); // license is available

      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));

      if (uconfig == DUAL) {
        subTestHeader("WDSP1P25G 2 Licenses at 1.25Gsps and request 2 licenses");
        VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_8pins"));
        VERBOSE(RF.SelectSetup("setup_8pins"));
        VERBOSE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 1.25e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.DeleteSetup("setup_8pins"));
      }
    }

    // WDSP2P5G tests are only for WDSP.  HB doesn't have a WDSP2P5G license.
    // The license errors will be for WDSP and not HB.
    subTestHeader("WDSP2P5G");
    { subTestHeader("WDSP2P5G No License above 1.25Gsps");
      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      NEGATIVE(RF.SetDigitizer(rfPins12, 1.8e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false)); // No license found for greater than 1.25Gsps
      VERBOSE(RF.DeleteSetup("setup_4pins"));
    }
    { subTestHeader("WDSP2P5G 1 License above 1.25Gsps");
      LicenseRestriction licenseRestriction2P5G(2, 2, 0, 0, 0, 2, 1, 0); // license is available

      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 1.8e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));
    }
    { subTestHeader("WDSP2P5G 1 License at 2.5Gsps");
      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 2.5e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      //RF.Prepare()
      //Extended Validation Warning:
      //Process: /vobs/idrivers/rf/reddragon/unit_test/ReddragonEUT/evenBrick2SitesTest/x86_64_linux_3.10.0_64/ReddragonEUT_even2Sites.ut
      //WDSP: Warning slot /*13*/ request for converter rate 2.5e+09 and decimation 1 caused link re-training.
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));

      if (uconfig == DUAL) {
        subTestHeader("WDSP2P5G 1 License at 2.5Gsps but request 2 licenses");
        VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_8pins"));
        VERBOSE(RF.SelectSetup("setup_8pins"));
        NEGATIVE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 2.5e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
        VERBOSE(RF.DeleteSetup("setup_8pins"));
      }
    }
    { subTestHeader("WDSP2P5G 2 Licenses at 2.5Gsps");
      LicenseRestriction licenseRestriction2P5G(2, 2, 0, 0, 0, 2, 2, 0); // license is available

      VERBOSE(RF.DefineSetup("setup_4pins", rfPins12, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("setup_4pins"));
      VERBOSE(RF.SelectSetup("setup_4pins"));
      VERBOSE(RF.SetDigitizer(rfPins12, 2.5e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
      //RF.Prepare()
      //Extended Validation Warning:
      //Process: /vobs/idrivers/rf/reddragon/unit_test/ReddragonEUT/evenBrick2SitesTest/x86_64_linux_3.10.0_64/ReddragonEUT_even2Sites.ut
      //WDSP: Warning slot /*13*/ request for converter rate 2.5e+09 and decimation 1 caused link re-training.
      VERBOSE(RF.Prepare());
      VERBOSE(RF.DeleteSetup("setup_4pins"));

      if (uconfig == DUAL) {
        subTestHeader("WDSP2P5G 2 Licenses at 2.5Gsps and request 2 licenses");
        VERBOSE(RF.DefineSetup("setup_8pins", (siteInfo==24)?rfPins34:rfPins1234, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("setup_8pins"));
        VERBOSE(RF.SelectSetup("setup_8pins"));
        VERBOSE(RF.SetDigitizer((siteInfo==24)?rfPins34:rfPins1234, 2.5e9, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.DeleteSetup("setup_8pins"));
      }
    }
  }

  subTestHeader("SWEPTS");
  { subTestHeader("SWEPTS No License", 3);
    LicenseRestriction licenseRestrictionOff(2, 2, 0, 0, 0, 2, 2, 0); // License is unavailable

    if ( siteInfo == 24 ) { // dual brick 4 sites
        VERBOSE(RF.DefineSetup("msr", rfPin3, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
    }
    else 
	VERBOSE(RF.DefineSetup("msr", rfPin3, RF_MEASURE_SWEPT));
    NEGATIVE(RF.ResolveSetup("msr")); // No license found for Swept-S Measurements
  }
  { subTestHeader("SWEPTS 1 License", 3);
    LicenseRestriction licenseRestrictionOn (2, 2, 1, 0, 0, 2, 2, 0); // License is available

    if ( siteInfo == 24 ) { // dual brick 4 sites
        VERBOSE(RF.DefineSetup("msr", rfPin3, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
    }
    else 
        VERBOSE(RF.DefineSetup("msr", rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup("msr"));
  }
  VERBOSE(RF.DeleteSetup("msr"));

  std::string subTestSrcStr("RDSRC8P5G");
  std::string subTestSrcNoLicStr("RDSRC8P5G No Licenses");
  std::string subTestSrc1LicStr("RDSRC8P5G 1 License");
  std::string subTestMeasStr("RDMEAS8P5G");
  std::string subTestMeasNoLicStr("RDMEAS8P5G No Licenses");
  std::string subTestMeas1LicStr("RDMEAS8P5G 1 Licenses");

  StringS setupSrcName("setup_Source10GHz");
  StringS setupMeasName("setup_Measure");
  StringS setupMeasLicNameStr("setup_Measure10Ghz");
  StringS setupMeasNoLicNameStr("setup_Measure8Ghz");
  FloatS sourceNoiseNoLic = 8.5e9;
  FloatS startFreq  = 7e9;
  FloatS stopFreq = 10e9;
  FloatS stopFreqSwept = 8.5e9;
  FloatS srcFreq = 8e9;
  if (is6GHzGen)
  {
      subTestSrcStr = "RDSRC6G";
      subTestSrcNoLicStr = "RDSRC6G No Licenses";
      subTestSrc1LicStr = "RDSRC6G 1 License";
      subTestMeasStr = "RDMEAS6G";
      subTestMeasNoLicStr = "RDMEAS6G No Licenses";
      subTestMeas1LicStr = "RDMEAS6G 1 License";
      setupSrcName = "setup_Source6GHz";
      setupMeasLicNameStr = "setup_Measure6Ghz";
      setupMeasNoLicNameStr = "setup_Measure5P5Ghz";

      sourceNoiseNoLic = 5.5e9;
      startFreq  = 4e9;
      stopFreq = 6e9;
      stopFreqSwept = 6e9;
      srcFreq = 4e9;
  }

  subTestHeader(subTestSrcStr);
  { subTestHeader(subTestSrcNoLicStr, 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 0, 0, 2, 2, 0); // license unavailable
    if ( siteInfo != 24 ) {    // Disabled dual brick 4 sites
    if ( siteInfo == 12 ) {    // Disabling Dual 2 sites
        VERBOSE(RF.DefineSetup(setupSrcName, rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupSrcName));

        VERBOSE(RF.SetSourceNoise(rfPin1, sourceNoiseNoLic)); // no license limitation

        VERBOSE(RF.SetSource(rfPin1, -1.2, 6e9, -1.2, 6e9));
        if (!is6GHzGen) {
            NEGATIVE(RF.SetSource(rfPin1, -1.2, 6e9+1e-6, -1.2, 6e9)); // No license found for Tone 1 Sourcing 6GHz to 8.5GHz
            NEGATIVE(RF.SetSource(rfPin1, -1.2, 6e9, -1.2, 6e9+1e-6)); // No license found for Tone 2 Sourcing 6GHz to 8.5GHz
        }
        VERBOSE(RF.DeleteSetup(setupSrcName));
    }

    if ( siteInfo == 12 )  // single brick 2 sites
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT));
    else 
	VERBOSE(RF.DefineSetup(setupMeasName, rfPin2, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup(setupMeasName));
    VERBOSE(RF.SelectSetup(setupMeasName));
    VERBOSE(RF.SetMeasure1PortVector(rfPin2, -2.0, 6e9, 10e3, 4));
    FloatS1D freqs(3, 6e9);
    VERBOSE(RF.SetMeasure1PortVector(rfPin2, -2.0, freqs, 10e3, 4));

    if (!is6GHzGen)
    {
        NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -2.0, 6e9+1e-6, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
        freqs[1] = 6e9+1e-6;
        NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -2.0, freqs, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    }
    VERBOSE(RF.DeleteSetup(setupMeasName));

    if ( siteInfo == 12 ) {  // single brick 2 sites
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin2, rfPin1, RF_MEASURE_VECTOR, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        VERBOSE(RF.SetMeasure2PortVector(rfPin2, rfPin1, -2.0, 6e9, 10e3, 4));
        freqs = 6e9;
        VERBOSE(RF.SetMeasure2PortVector(rfPin2, rfPin1, -2.0, freqs, 10e3, 4));

        if (!is6GHzGen)
        {
            NEGATIVE(RF.SetMeasure2PortVector(rfPin2, rfPin1, -2.0, 6e9+1e-6, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
            freqs[1] = 6e9+1e-6;
            NEGATIVE(RF.SetMeasure2PortVector(rfPin2, rfPin1, -2.0, freqs, 10e3, 4)); // No license found for Sourcing 6GHz to 8.5GHz
        }
        VERBOSE(RF.DeleteSetup(setupMeasName));
    }
    VERBOSE(RF.DefineSetup(setupMeasName, rfPin2, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup(setupMeasName));
    VERBOSE(RF.SelectSetup(setupMeasName));
    VERBOSE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 5e9, 6e9, 1e9, 4));
    if (!is6GHzGen)
    {
        NEGATIVE(RF.SetMeasure1PortSwept(rfPin2, -2.0, 5e9+1e-6, 6e9+1e-6, 100e6, 4)); // No license found for Sourcing 6GHz to 8.5GHz
        NEGATIVE(RF.SetMeasure1PortSwept(rfPin2, -2.0, 6e9+1e-6, 6.2e9+1e-6, 100e6, 4)); // No license found for Sourcing 6GHz to 8.5GHz
    }
    VERBOSE(RF.DeleteSetup(setupMeasName));
  
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin1, rfPin2, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        VERBOSE(RF.SetMeasure2PortSwept(rfPin1, rfPin2, -2.0, 5e9, 6e9, 1e9, 4));
        if (!is6GHzGen)
        {
            NEGATIVE(RF.SetMeasure2PortSwept(rfPin1, rfPin2, -2.0, 5e9+1e-6, 6e9+1e-6, 100e6, 4)); // No license found for Sourcing 6GHz to 8.5GHz
            NEGATIVE(RF.SetMeasure2PortSwept(rfPin1, rfPin2, -2.0, 6e9+1e-6, 6.2e9+1e-6, 100e6, 4)); // No license  found for Sourcing 6GHz to 8.5GHz
        }
        VERBOSE(RF.DeleteSetup(setupMeasName));
    }
    } // disabled dual brick 4 sites
  }
  { subTestHeader(subTestSrc1LicStr, 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 1, 0, 2, 2, 0); // License is available

    if ( siteInfo != 24 ) { // disabled dual brick 4 sites
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupSrcName, rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupSrcName));
        VERBOSE(RF.SelectSetup(setupSrcName));
        VERBOSE(RF.SetSource(rfPin1, -1.2, stopFreq, -1.2, stopFreq));
        VERBOSE(RF.DeleteSetup(setupSrcName));

        VERBOSE(RF.DefineSetup(setupMeasName, rfPin2, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        if (is6GHzGen)
            VERBOSE(RF.SetMeasure1PortSwept(rfPin2, -2.0, startFreq, stopFreqSwept, 1e9, 8));
        else
            NEGATIVE(RF.SetMeasure1PortSwept(rfPin2, -2.0, startFreq, stopFreqSwept, 1e9, 8)); // No license found for Measuring 8GHz to 8.5GHz
        VERBOSE(RF.DeleteSetup(setupMeasName));

        VERBOSE(RF.DefineSetup(setupMeasName, rfPin1, rfPin2, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        if (is6GHzGen)
            VERBOSE(RF.SetMeasure2PortSwept(rfPin1, rfPin2, -2.0, startFreq, stopFreqSwept, 1e9, 4));
        else
            NEGATIVE(RF.SetMeasure2PortSwept(rfPin1, rfPin2, -2.0, startFreq, stopFreqSwept, 1e9, 4)); // No license found for Measuring 8GHz to 8.5GHz
        VERBOSE(RF.DisableModulation(rfPin1+rfPin2)); // measure Swept enables modulation
        VERBOSE(RF.DeleteSetup(setupMeasName));
    }
    }  // disabled dual brick 4 sites
  }

  subTestHeader(subTestMeasStr);
  { subTestHeader(subTestMeasNoLicStr, 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 1, 0, 2, 2, 0); // license unavailable

    if ( siteInfo != 24 ) {  // except dual brick 4 sites
    VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, RF_MEASURE_VECTOR));
    VERBOSE(RF.ResolveSetup(setupMeasName));
    VERBOSE(RF.SelectSetup(setupMeasName));
    if (!is6GHzGen)
    {
        NEGATIVE(RF.SetMeasure1PortVector(rfPin3, -2.0, stopFreqSwept, 2, 100, 8)); // No license found for Measuring 8GHz to 8.5GHz
        NEGATIVE(RF.SetMeasure1PortVector(rfPin3, -2.0, FloatS1D(2, stopFreqSwept), 2, 100, 8)); // No license found for Measuring 8GHz to 8.5GHz
    }
    VERBOSE(RF.DeleteSetup(setupMeasName));

    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, rfPin4, RF_MEASURE_VECTOR, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        if (!is6GHzGen)
        {
            NEGATIVE(RF.SetMeasure2PortVector(rfPin3, rfPin4, -2.0, stopFreqSwept, 10e3, 4)); // 2x No license found for Measuring 8GHz to 8.5GHz
            NEGATIVE(RF.SetMeasure2PortVector(rfPin3, rfPin4, -2.0, FloatS1D(2, stopFreqSwept), 10e3, 4)); // 2x No license found for Measuring 8GHz to 8.5GHz
        }
        VERBOSE(RF.DeleteSetup(setupMeasName));
    }

    VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup(setupMeasName));
    VERBOSE(RF.SelectSetup(setupMeasName));
    if (!is6GHzGen)
    {
        NEGATIVE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 5e9+1e-6, 8e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
        NEGATIVE(RF.SetMeasure1PortSwept(rfPin3, -2.0, 8e9+1e-6, 8.2e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
    }
    VERBOSE(RF.DeleteSetup(setupMeasName));

    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, rfPin4, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        if (is6GHzGen)
        {
            VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin4, -2.0, startFreq, stopFreqSwept, 1e9, 4));
            NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin4, -2.0, 5e9+1e-6, stopFreqSwept+1e-6, 1e9, 4)); // Stop freq value is out of range
            NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin4, -2.0, stopFreqSwept+1e-6, 8.5e9, 1e9, 4)); // Start freq value is out of range
        } else {
            VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin4, -2.0, 5e9, 8e9, 1e9, 4));
            NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin4, -2.0, 5e9+1e-6, 8e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
            NEGATIVE(RF.SetMeasure2PortSwept(rfPin3, rfPin4, -2.0, 8e9+1e-6, 8.2e9+1e-6, 100e6, 4)); // No license found for Measuring 8GHz to 8.5GHz
        }
        VERBOSE(RF.DeleteSetup(setupMeasName));
    }  // except dual brick 4 sites
    }  // disabled dual brick 4 sites

    VERBOSE(RF.DefineSetup(setupMeasNoLicNameStr, rfPin3, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(setupMeasNoLicNameStr));
    VERBOSE(RF.SelectSetup(setupMeasNoLicNameStr));

    VERBOSE(RF.SetDigitizer(rfPins3, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, 4e9, RF_LO_FREQUENCY, 1e6, false)); // no license limitation
    VERBOSE(RF.SetMeasureLOFrequency(rfPin3, stopFreq, 0.0)); // no license limitation

    VERBOSE(RF.SetMeasure(rfPin3, RF_REFLECTED, -10.0, startFreq, 30.0e3));
    VERBOSE(RF.SetMeasureUser(rfPin3, RF_INCIDENT, -14.0, startFreq, -20e6, RF_FILTER_LOW_PASS, 1e9));
    VERBOSE(RF.SetMeasureHarmonic(rfPin3, -2.0, 4e9, 2, 100, 8));
    VERBOSE(RF.SetMeasureNoiseYFactor(rfPin3, startFreq, startFreq, rfPin1, 4));
    VERBOSE(RF.SetMeasureNoiseTermination(rfPin3, startFreq, rfPin1, 0.5, 4));
    if (!is6GHzGen)
    {
        NEGATIVE(RF.SetMeasure(rfPin3, RF_REFLECTED, -10.0, 8e9+1e-6, 30.0e3)); // No license found for Measuring 8GHz to 8.5GHz
        NEGATIVE(RF.SetMeasureUser(rfPin3, RF_INCIDENT, -14.0, 8e9+1e-6, -20e6, RF_FILTER_LOW_PASS, 1e9)); // No license found for Measuring 8GHz to 8.5GHz
        NEGATIVE(RF.SetMeasureHarmonic(rfPin3, -2.0, 4e9+1e-6, 2, 100, 8)); // No license found for Measuring 8GHz to 8.5GHz
        NEGATIVE(RF.SetMeasureNoiseYFactor(rfPin3, 8e9+1e-6, 8e9, rfPin1, 4)); // No license found for Measuring 8GHz to 8.5GHz
        NEGATIVE(RF.SetMeasureNoiseTermination(rfPin3, 8e9+1e-6, rfPin1, 0.5, 4)); // No license found for Measuring 8GHz to 8.5GHz
    }

    VERBOSE(RF.DeleteSetup(setupMeasNoLicNameStr));
  }
  { subTestHeader(subTestMeas1LicStr, 3);
    LicenseRestriction licenseRestriction(2, 2, 1, 1, 1, 2, 2, 0); // License is available
    if ( siteInfo != 24 ) {  // except dual brick 4 sites
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, RF_MEASURE_VECTOR, RF_GEN_SPLIT));
    }
    else
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, RF_MEASURE_VECTOR));

    VERBOSE(RF.ResolveSetup(setupMeasName));
    VERBOSE(RF.SelectSetup(setupMeasName));
    VERBOSE(RF.SetMeasure1PortVector(rfPin3, -2.0, stopFreqSwept, 2, 100, 8));
    VERBOSE(RF.SetMeasure1PortVector(rfPin3, -2.0, FloatS1D(2, stopFreqSwept), 2, 100, 8));
    VERBOSE(RF.DeleteSetup(setupMeasName));
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, rfPin4, RF_MEASURE_VECTOR, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        VERBOSE(RF.SetMeasure2PortVector(rfPin3, rfPin4, -2.0, stopFreqSwept, 10e3, 4));
        VERBOSE(RF.SetMeasure2PortVector(rfPin3, rfPin4, -2.0, FloatS1D(2, stopFreqSwept), 10e3, 4));
        VERBOSE(RF.DeleteSetup(setupMeasName));
    }
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
    }
    else
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, RF_MEASURE_SWEPT));
    VERBOSE(RF.ResolveSetup(setupMeasName));
    VERBOSE(RF.SelectSetup(setupMeasName));
    VERBOSE(RF.SetMeasure1PortSwept(rfPin3, -2.0, startFreq, stopFreqSwept, 1e9, 4));
    VERBOSE(RF.DeleteSetup(setupMeasName));
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup(setupMeasName, rfPin3, rfPin4, RF_MEASURE_SWEPT, RF_GEN_SPLIT));
        VERBOSE(RF.ResolveSetup(setupMeasName));
        VERBOSE(RF.SelectSetup(setupMeasName));
        VERBOSE(RF.SetMeasure2PortSwept(rfPin3, rfPin4, -2.0, startFreq, stopFreqSwept, 1e9, 4));
        VERBOSE(RF.DisableModulation(rfPin4+rfPin3)); // measure Swept enables modulation
        VERBOSE(RF.DeleteSetup(setupMeasName));
    } 
    } // except dual nrick 4 sites
    VERBOSE(RF.DefineSetup(setupMeasLicNameStr, rfPin3, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(setupMeasLicNameStr));
    VERBOSE(RF.SelectSetup(setupMeasLicNameStr));
    VERBOSE(RF.SetMeasure(rfPin3, RF_REFLECTED, -10.0, stopFreq, 30.0e3));
    VERBOSE(RF.SetMeasureUser(rfPin3, RF_INCIDENT, -14.0, stopFreq, -20e6, RF_FILTER_LOW_PASS, 1e9));
    VERBOSE(RF.SetMeasureHarmonic(rfPin3, -2.0, 5e9, 2, 100, 8));
    VERBOSE(RF.SetMeasureNoiseYFactor(rfPin3, stopFreq, srcFreq, rfPin4, 4));
    VERBOSE(RF.SetMeasureNoiseTermination(rfPin3, stopFreq, rfPin4, 0.5, 4));
    VERBOSE(RF.DeleteSetup(setupMeasLicNameStr));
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

    std::vector<ResourceModeStruct> resourceModeStruct24 = {
      // ResourceMode           LicenseRequired
      // ------------           ---------------
      { RF_GEN_SPLIT,           true  },
      { RF_GEN_SPLIT_RESERVED,  true  },
      { RF_GEN_SPLIT_EXTERNAL,  true  },
      { RF_GEN_SPLIT_VECTOR,    true  },
    };

    RFSetupModeS setupMode(RF_SOURCE_CW);

    // Test no split license available will cause error if split license is needed.
    for (auto test : (siteInfo == 24 )?resourceModeStruct24:resourceModeStruct) {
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
      for (auto test : (siteInfo == 24 )?resourceModeStruct24:resourceModeStruct) {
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

#ifdef TEST_DEFAULTS_MEASURE
TEST(DefaultsMeasureAfter)
{
  if ( siteInfo != 24 ) { 
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled. Available only for dualBrick4SitesTest." << std::endl;
    return;
  }
  PrintTestName();

  double digConverterRate = isWDSP? 2.5e9 : 4e8;
  double measureRBW = isWDSP ? 9.765625e+06 : 1.5625e+06;
  double measureSampleRate = isWDSP ? 2.5e+09 : 4e+8;

  VERBOSE(RF.DefineSetup("setup", rfPin4, RF_MEASURE));
  // LicenseRestriction: Error loading license: There are existing checked out features that
  // exceed the restriction counts: HBC4
  // Moved after Licensing test for siteInfo == 24.
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetDigitizerCarrier(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, digConverterRate, RF.GetDigitizerConverterRate(rfPin4), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin4, 1, RF.GetDigitizerDecimationRatio(rfPin4)));
  VERBOSE_CHECK(checkClose(rfPin4, 1.9e+07, RF.GetDigitizerFilterFrequency(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetDigitizerIFFrequency(rfPin4), 0.0));;
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetDigitizerLOFrequency(rfPin4), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin4, 1, RF.GetDigitizerLoops(rfPin4)));
  VERBOSE_CHECK(checkEqual(rfPin4, RF_HIGH_PRECISION, RF.GetDigitizerPrecision(rfPin4)));
  VERBOSE_CHECK(checkEqual(rfPin4, CONNECT_OFF, RF.GetIFOutputConnectState(rfPin4)));
  VERBOSE_CHECK(checkClose(rfPin4, UTL_FAIL_VALUE, RF.GetInvalidMeasureValue(rfPin4), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin4, RF_AVERAGE_UTP, RF.GetMeasureAverageMode(rfPin4)));
  VERBOSE_CHECK(checkEqual(rfPin4, 1, RF.GetMeasureAverages(rfPin4)));
  VERBOSE_CHECK(checkEqual(rfPin4, 0, RF.GetMeasureBin(rfPin4)));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureFilterFrequency(rfPin4), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin4, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPin4)));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureFrequency(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureIFFrequency(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureIFGain(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureLOFrequency(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureLOOffset(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureLevel(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureLevelOffset(rfPin4), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin4, RF_SCALAR, RF.GetMeasureMode(rfPin4)));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureNoiseDUTGain(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureOccupiedBandwidth(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureRFGain(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, measureRBW, RF.GetMeasureResolutionBandwidth(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(rfPin4, measureSampleRate, RF.GetMeasureSampleRate(rfPin4), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin4, 256, RF.GetMeasureSamples(rfPin4)));
  VERBOSE_CHECK(checkEqual(rfPin4, RF_SEQUENCE_INTERNAL, RF.GetMeasureSequenceMode(rfPin4)));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetMeasureVectorWait(rfPin4), 0.0));
  VERBOSE_CHECK(checkEqual(rfPin4, RF_PATH_NORMAL, RF.GetPathMode(rfPin4)));
  VERBOSE_CHECK(checkClose(rfPin4, 0.0, RF.GetTriggerDelay(rfPin4), 0.0));
  VERBOSE_CHECK(checkClose(0.0, RF.GetSweptMeasureFrequencies(), 0.0));
  UnsignedM dataM;
  VERBOSE(RF.ReadDigitizerTriggerSkew(rfPin4, dataM, UTL_VOID));
  VERBOSE_CHECK(checkClose(rfPin4, 4294967278/*TODO what is this value (0xFFFFFFEE)? why not 0.0*/, dataM, 0.0));

  VERBOSE(RF.DeleteSetup("setup"));
}
#endif // TEST_DEFAULTS_MEASURE

#ifdef TEST_SETUPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SETUPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Setups)
{
  PrintTestName();

  // defaults
  subTestHeader("Defaults");
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_MSR));
  CHECK_EQUAL(UTL_VOID, RF.GetSetups());

  IntS setupNum(-1);

  // add source setup
  subTestHeader("Add Source");
  if ( siteInfo == 24 )    //  dual brick 4 sites
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_CW));
  ++setupNum;
  VERBOSE(RF.ResolveSetup("src"));
  VERBOSE(RF.SelectSetup("src"));
  VERBOSE(setupNum = RF.GetCurrentSetupID(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL("src", RF.GetCurrentSetup(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_MSR));
  VERBOSE_CHECK_EQUAL(std::set<std::string> {"src"}, RF.GetSetups());
  VERBOSE_CHECK_EQUAL(RF_SOURCE_CW, RF.GetSetupMode(rfPin1));
  VERBOSE_CHECK_EQUAL((siteInfo==24)?RF_GEN_SPLIT:RF_DEFAULT_MODE, RF.GetResourceMode(rfPin1));

  // add measure setup
  subTestHeader("Add Measure");
  VERBOSE(RF.DefineSetup("msr", rfPin2, RF_MEASURE));
  ++setupNum;
  VERBOSE(RF.ResolveSetup("msr"));
  VERBOSE(RF.SelectSetup("msr"));
  VERBOSE_CHECK_EQUAL("src", RF.GetCurrentSetup(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL("msr", RF.GetCurrentSetup(RF_SETUP_MSR));
  VERBOSE_CHECK_EQUAL(setupNum - 1, RF.GetCurrentSetupID(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL(setupNum,     RF.GetCurrentSetupID(RF_SETUP_MSR));

  VERBOSE_CHECK_EQUAL(std::set<std::string> {"src", "msr"}, RF.GetSetups());
  VERBOSE_CHECK_EQUAL(RF_SOURCE_CW, RF.GetSetupMode(rfPin1));
  VERBOSE_CHECK_EQUAL(RF_MEASURE  , RF.GetSetupMode(rfPin2));

  // remove setups
  subTestHeader("Remove Setups");
  VERBOSE(RF.DeleteSetup("msr"));
  VERBOSE_CHECK_EQUAL(std::set<std::string> {"src"}, RF.GetSetups());
  VERBOSE_CHECK_EQUAL("src", RF.GetCurrentSetup(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_MSR));
  subTestHeader("Remove Source");
  VERBOSE(RF.DeleteSetup("src"));
  CHECK_EQUAL(UTL_VOID, RF.GetSetups());
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_MSR));

  // add source/measure setup
  subTestHeader("Source/Measure Setup");
  if ( siteInfo == 24 ) { // dual brick 4 sites
      VERBOSE(RF.DefineSetup("srcmsr", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
      VERBOSE(RF.DefineSetup("srcmsr", rfPin2, RF_MEASURE, RF_GEN_SPLIT));
  }
  else {
      VERBOSE(RF.DefineSetup("srcmsr", rfPin1, RF_SOURCE_CW));
      VERBOSE(RF.DefineSetup("srcmsr", rfPin2, RF_MEASURE));
  }
  ++setupNum;
  VERBOSE(RF.ResolveSetup("srcmsr"));
  VERBOSE(RF.SelectSetup("srcmsr"));
  VERBOSE_CHECK_EQUAL(setupNum, RF.GetCurrentSetupID(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL(setupNum, RF.GetCurrentSetupID(RF_SETUP_MSR));
  VERBOSE_CHECK_EQUAL("srcmsr", RF.GetCurrentSetup(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL("srcmsr", RF.GetCurrentSetup(RF_SETUP_MSR));
  VERBOSE_CHECK_EQUAL(std::set<std::string> {"srcmsr"}, RF.GetSetups());
  VERBOSE_CHECK_EQUAL(RF_SOURCE_CW, RF.GetSetupMode(rfPin1));
  VERBOSE_CHECK_EQUAL((siteInfo==24)?RF_GEN_SPLIT:RF_DEFAULT_MODE, RF.GetResourceMode(rfPin1));
  VERBOSE_CHECK_EQUAL(RF_MEASURE  , RF.GetSetupMode(rfPin2));
  VERBOSE_CHECK_EQUAL((siteInfo==24)?RF_GEN_SPLIT:RF_DEFAULT_MODE, RF.GetResourceMode(rfPin2));

  // remove source/measure setup
  subTestHeader("Remove Source/Measure");
  VERBOSE(RF.DeleteSetup("srcmsr"));
  CHECK_EQUAL(UTL_VOID, RF.GetSetups());
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_SRC));
  VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_MSR));

  if (1)
  {
    vector<RFSetupModeS> setupModes =
    {
        RF_SOURCE_CW, RF_SOURCE_2TONE, RF_SOURCE_MOD, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD, RF_SOURCE_NOISE, RF_AWG_RESERVED,
        RF_MEASURE, RF_MEASURE_EXTENDED, RF_MEASURE_VECTOR, RF_MEASURE_LOG_AMP, RF_DIG_RESERVED, RF_MEASURE_SWEPT
    };

    vector<RFResourceModeS> resourceModes =
    {
        RF_GEN_SPLIT, RF_GEN_RESERVED, RF_GEN_SPLIT_RESERVED, RF_DIG_SAME_BOARD, RF_DIG_DISTINCT_BOARD,
        RF_EXTERNAL, RF_GEN_SPLIT_EXTERNAL, RF_DEFAULT_MODE
    };
    vector<RFSetupModeS> setupModes1 =
    {
        RF_SOURCE_CW, /*RF_SOURCE_2TONE,*/ /*RF_SOURCE_MOD,*/ /*RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD,*/ RF_SOURCE_NOISE, RF_AWG_RESERVED,
        RF_MEASURE, RF_MEASURE_EXTENDED, RF_MEASURE_VECTOR, RF_MEASURE_LOG_AMP, RF_DIG_RESERVED/*, RF_MEASURE_SWEPT*/
    };

    vector<RFResourceModeS> resourceModes1 =
    {
        RF_GEN_SPLIT, RF_GEN_RESERVED, RF_GEN_SPLIT_RESERVED, RF_DIG_SAME_BOARD, RF_DIG_DISTINCT_BOARD,
        RF_EXTERNAL, RF_GEN_SPLIT_EXTERNAL, RF_DEFAULT_MODE
    };
    vector<RFSetupModeS> setupModes2 =
    {
        /*RF_SOURCE_CW,*/ /*RF_SOURCE_2TONE,*/ RF_SOURCE_MOD, /*RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD,*/ RF_SOURCE_NOISE, RF_AWG_RESERVED,
        RF_MEASURE, RF_MEASURE_EXTENDED, RF_MEASURE_VECTOR, RF_MEASURE_LOG_AMP, RF_DIG_RESERVED/*, RF_MEASURE_SWEPT */
    };

    vector<RFResourceModeS> resourceModes2 =
    {
        RF_GEN_SPLIT, RF_GEN_RESERVED, /*RF_GEN_SPLIT_RESERVED,*/ /*RF_DIG_SAME_BOARD,*/ /*RF_DIG_DISTINCT_BOARD,*/
        /*RF_EXTERNAL, RF_GEN_SPLIT_EXTERNAL,*/ RF_DEFAULT_MODE
    };
    vector<RFSetupModeS> setupModes3 =
    {
        /*RF_SOURCE_CW,*/ /*RF_SOURCE_2TONE, RF_SOURCE_MOD, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD,*/ RF_SOURCE_NOISE, RF_AWG_RESERVED,
        RF_MEASURE, RF_MEASURE_EXTENDED, RF_MEASURE_VECTOR, RF_MEASURE_LOG_AMP, RF_DIG_RESERVED, RF_MEASURE_SWEPT
    };

    vector<RFResourceModeS> resourceModes3 =
    {
        RF_GEN_SPLIT, RF_GEN_RESERVED, RF_GEN_SPLIT_RESERVED, RF_DIG_SAME_BOARD, RF_DIG_DISTINCT_BOARD,
        /*RF_EXTERNAL, RF_GEN_SPLIT_EXTERNAL,*/ RF_DEFAULT_MODE
    };

    int setupModesIdx(0);

    for( unsigned int j=0; j < 1; j++) {
    for (auto const &setupMode : /*setupModes*/ ( j==0 )?setupModes:((j==1)?setupModes2:setupModes3) )
    {
      int resourceModesIdx(0);
      for (auto const &resourceMode : /*resourceModes*/  ( j==0 )?resourceModes:((j==1)?resourceModes2:resourceModes3) )
      {
        std::stringstream ss;
        ss << "Test_setupModesIdx_" << setupModesIdx << "_resourceModesIdx_" << resourceModesIdx;
        StringS setupName(ss.str().c_str()); 

        RF.DefineSetup(setupName, rfPin1, setupMode, resourceMode);
        RF.ResolveSetup(setupName);
        RF.SelectSetup(setupName);
        if (setupMode == RF_AWG_RESERVED or setupMode == RF_DIG_RESERVED)
        {
          VERBOSE_CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup());
        }
        else
        {
          VERBOSE_CHECK_EQUAL(setupName, RF.GetCurrentSetup());
          VERBOSE_CHECK_EQUAL(resourceMode, RF.GetResourceMode(rfPin1));
          VERBOSE_CHECK_EQUAL(setupMode, RF.GetSetupMode(rfPin1));
        }
        RF.DeleteSetup(setupName);
        ++resourceModesIdx;
      }
      ++setupModesIdx;
    }
    }
  }

  NEGATIVE(RF.SelectSetup("That's fine. Setup that doesn't exist."));
  NEGATIVE(RF.SelectSetup(""));
}
#endif // TEST_SETUPS

#ifdef TEST_RF_CONFIG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF Configuration
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(RFConfigAPIs)
{
  PrintTestName();

  //VERBOSE(RF.DefineSetup("src", rfPin1+rfPin2, RF_SOURCE_CW));
  // 2 sites
  if ( siteInfo == 24 ) // dual brick 4 sites
      VERBOSE(RF.DefineSetup("src", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("src", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("src"));
  VERBOSE(RF.SelectSetup("src"));

  VERBOSE(RF.SetSource(rfPins1, 10, 2e9));

  VERBOSE(RF.ConnectIFOutput(rfPin1, RF_IF_TO_ANALOG_MONITOR));
  ConnectStateM connected;

  VERBOSE(connected = RF.GetIFOutputConnectState(rfPin1));
  VERBOSE_CHECK_EQUAL(connected, CONNECT_ON);

  VERBOSE(RF.DisconnectIFOutput(rfPin1));

  VERBOSE(RF.SetQuietMode(true));
  VERBOSE_CHECK_TRUE(RF.GetQuietMode());

  VERBOSE(RF.SetQuietMode(false));
  VERBOSE_CHECK_FALSE(RF.GetQuietMode());

  VERBOSE(RF.Terminate(rfPins1));
  VERBOSE(RF.Terminate(rfPin1 + rfPin2));

  RF.DeleteSetup("src");
}

TEST(NegativeRFConfigAPIs)
{
  PrintTestName();

  VERBOSE(RF.DefineSetup("src", rfPin1 + rfPin2, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("src"));
  VERBOSE(RF.SelectSetup("src"));

  //Can only connect One Port Error
  NEGATIVE(RF.ConnectIFOutput(rfPin1+rfPin2, RF_IF_TO_ANALOG_MONITOR));

  //Invalid connection type
  NEGATIVE(RF.ConnectIFOutput(rfPin1, RF_IF_TO_DIGITIZER));

  //these calls do nothing when UTL_VOID is passed, since the pin loop is skipped
  RF.DisconnectIFOutput(UTL_VOID);

  RF.Terminate(UTL_VOID);

  RF.DeleteSetup("src");
}
#endif  // TEST_RF_CONFIG

#ifdef TEST_TRIGGERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TRIGGERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(NegativeTriggersWithoutRFSetup)
{
  PrintTestName();

  subTestHeader("ConnectDUTTrigger");
  NEGATIVE(RF.ConnectDUTTrigger(rfPin1, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.ConnectDUTTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected

  subTestHeader("ConnectTrigger DisconnectTrigger");
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, DSPTriggerEventS(UTL_VOID), UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, RFModulationModeS(UTL_VOID), UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.DisconnectTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.DisconnectTrigger(rfPin1, UTL_VOID)); // No setup currently selected

  subTestHeader("SetEnvelopeTriggerLevel");
  NEGATIVE(RF.SetEnvelopeTriggerLevel(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected

  subTestHeader("SetTriggerDelay GetTriggerDelay");
  NEGATIVE(RF.SetTriggerDelay(rfPin1, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.SetTriggerDelay(rfPin1, UTL_VOID, FloatM(UTL_VOID))); // No setup currently selected
  NEGATIVE(RF.SetTriggerDelay(rfPin1, UTL_VOID, FloatM1D(UTL_VOID))); // No setup currently selected
  NEGATIVE(RF.GetTriggerDelay(rfPin1)); // No setup currently selected & attempt to index into UTL_VOID
  NEGATIVE(RF.GetTriggerDelay(rfPin1, UTL_VOID)); // No setup currently selected & attempt to index into UTL_VOID
}

TEST(NegativeTriggersWithRFSetup)
{
  PrintTestName();

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD));
  VERBOSE(RF.DefineSetup("setup", rfPin1, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  subTestHeader("ConnectDUTTrigger");
  NEGATIVE(RF.ConnectDUTTrigger(rfPin1, UTL_VOID, UTL_VOID)); // Invalid Task
  NEGATIVE(RF.ConnectDUTTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Invalid Task
  //NEGATIVE(RF.ConnectDUTTrigger(rfPin1, cDSPTriggerTypeS& TriggerType, cDSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING));
  //NEGATIVE(RF.ConnectDUTTrigger(rfPin1, cDSPTriggerTypeS& TriggerType,  cDSPTriggerEventS& TriggerEvent, cRFModulationModeS& mode, cRFToneS& tone));
  // TODO fails if not mod source?

  subTestHeader("ConnectTrigger DisconnectTrigger");
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, DSPTriggerEventS(UTL_VOID), UTL_VOID)); // Failed to find valid sync reference line
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, RFModulationModeS(UTL_VOID), UTL_VOID)); // Failed to find valid sync reference line
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Failed to find valid sync reference line
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID)); // Failed to find valid sync reference line
  NEGATIVE(RF.ConnectTrigger(rfPin1, UTL_VOID)); // Invalid internal trigger type
  //NEGATIVE(RF.DisconnectTrigger(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID)); // TODO no error
  NEGATIVE(RF.DisconnectTrigger(rfPin1, UTL_VOID)); // Invalid disconnect trigger type

  { // source apis
    DSP_TRIGGER_TYPE const triggerTypes[] {DSP_TRIGGER_LOOP, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_AWG_START, DSP_TRIGGER_NONE};
    DSP_TRIGGER_EVENT const triggerEvents[] {DSP_TRIGGER_HIGH, DSP_TRIGGER_LOW, /*DSP_TRIGGER_RISING, */DSP_TRIGGER_FALLING, DSP_TRIGGER_ANY_EDGE};
    for (auto const &triggerType : triggerTypes)
      for (auto const &triggerEvent : triggerEvents) {
      }
    // TODO fails need prepare
  }
  { // measure apis
    DSP_TRIGGER_TYPE const triggerTypes[] {DSP_TRIGGER_STEP, DSP_TRIGGER_STOP, DSP_TRIGGER_NEXT, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_LOOP, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_AWG_START, DSP_TRIGGER_NONE};
    DSP_TRIGGER_EVENT const triggerEvents[] {DSP_TRIGGER_HIGH, DSP_TRIGGER_LOW, /*DSP_TRIGGER_RISING, */DSP_TRIGGER_FALLING, DSP_TRIGGER_ANY_EDGE};
  }

//   NEGATIVE(RF.ConnectTrigger(rfPin1, cDSPTriggerTypeS& TriggerType, cStringS& SyncRef, cDSPTriggerEventS& TriggerEvent, cRFToneS& Tone));
//   NEGATIVE(RF.ConnectTrigger(rfPin1, cDSPTriggerTypeS& TriggerType, cStringS& SyncRef, cRFModulationModeS& ModulationMode, cRFToneS& Tone));
//   NEGATIVE(RF.ConnectTrigger(rfPin1, cDSPTriggerTypeS& TriggerType, cStringS& SyncRef, cDSPTriggerEventS& TriggerEvent, cRFModulationModeS& ModulationMode, cRFToneS& Tone));
//   NEGATIVE(RF.ConnectTrigger(rfPin1, cDSPTriggerTypeS& TriggerType, cStringS& SyncRef, cDSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING));
//   NEGATIVE(RF.ConnectTrigger(rfPin1, cDSPTriggerTypeS& TriggerType, cDSPTriggerEventS& TriggerEvent = DSP_TRIGGER_RISING));
//   NEGATIVE(RF.DisconnectTrigger(rfPin1, cDSPTriggerTypeS& TriggerType, cRFModulationModeS& ModulationMode, cRFToneS& Tone = RF_TONE_1));
//   NEGATIVE(RF.DisconnectTrigger(rfPin1, cDSPTriggerTypeS& TriggerType));

  subTestHeader("SetEnvelopeTriggerLevel");
  NEGATIVE(RF.SetEnvelopeTriggerLevel(rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Attempt to index into UTL_VOID
  //NEGATIVE(RF.SetEnvelopeTriggerLevel(rfPin1, cFloatM& ThresholdLevelInDbm, cFloatS& EnvelopeFilterParam, cDSPTriggerEventS& Event, cBoolS& FilterTypeFrequency));

  subTestHeader("SetTriggerDelay GetTriggerDelay");
  NEGATIVE(RF.SetTriggerDelay(rfPin1, UTL_VOID)); // Inconsistent pin and data sizes
  NEGATIVE(RF.SetTriggerDelay(rfPin1, UTL_VOID, FloatM(UTL_VOID))); // Property not found
  NEGATIVE(RF.SetTriggerDelay(rfPin1, UTL_VOID, FloatM1D(UTL_VOID))); // Property not found
  NEGATIVE(RF.GetTriggerDelay(rfPin1, UTL_VOID)); // Property not found

//   NEGATIVE(RF.SetTriggerDelay(rfPin1, cFloatS& delay));
//   NEGATIVE(RF.SetTriggerDelay(rfPin1, cDSPTriggerTypeS& TriggerType, cFloatM& delay));
//   NEGATIVE(RF.SetTriggerDelay(rfPin1, cDSPTriggerTypeS& TriggerType, cFloatM1D& delay));
//   NEGATIVE(RF.GetTriggerDelay(rfPin1));
//   NEGATIVE(RF.GetTriggerDelay(rfPin1, cDSPTriggerTypeS& TriggerType));
}

TEST(Triggers)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();

  RF_SETUP_MODE const setupMode(RF_SOURCE_MOD);
  VERBOSE(RF.DefineSetup("setup", rfPins12, setupMode, RF_GEN_SPLIT));
  VERBOSE(RF.DefineSetup("setup", rfPin2, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  UnitTestSetupObjects setupObjects("SyncTable4_1");
  VERBOSE_CHECK(checkEqual(rfPins12, true, setupObjects.Valid()));

  subTestHeader("ConnectTrigger DisconnectTrigger");
  StringS syncRef("Sync_RF_to_RF");
  { // source destination apis
    DSP_TRIGGER_TYPE const triggerTypes[] {DSP_TRIGGER_START, DSP_TRIGGER_STEP, DSP_TRIGGER_STOP, DSP_TRIGGER_NEXT};
    //DSP_TRIGGER_EVENT const triggerEvents[] {DSP_TRIGGER_RISING};
    for (auto const &tone : tones)
      for (auto modulation : modulations)
        for (auto const &triggerType : triggerTypes) {
          if (verboseLevel() >= 3)
            std::cout << "    modulation," << modulation << ", tone," << tone << ", triggerType," << triggerType << std::endl;
          VERBOSE(RF.ConnectTrigger(rfPin2, triggerType, syncRef, DSP_TRIGGER_RISING, tone));
          VERBOSE(RF.ConnectTrigger(rfPin2, triggerType, syncRef, modulation, tone));
          VERBOSE(RF.ConnectTrigger(rfPin2, triggerType, syncRef, DSP_TRIGGER_RISING, modulation, tone));
          // connect after prepare tested later
          if (RF_TONE_2 != tone) // RF_TONE_1 || RF_TONE_BOTH
            VERBOSE(RF.DisconnectTrigger(rfPin2, triggerType, modulation));
          if (isSource2Tones(setupMode) && RF_TONE_1 != tone) // RF_TONE_2 || RF_TONE_BOTH
            VERBOSE(RF.DisconnectTrigger(rfPin2, triggerType, modulation, tone));
        }
  }
  { // source source apis
    DSP_TRIGGER_TYPE const triggerTypes[] {DSP_TRIGGER_MARKER_1, DSP_TRIGGER_MARKER_2};
    for (auto const &tone : tones)
      for (auto modulation : modulations)
        for (auto const &triggerType : triggerTypes) {
          if (verboseLevel() >= 3)
            std::cout << "    modulation," << modulation << ", tone," << tone << ", triggerType," << triggerType << std::endl;
          if (RF_TONE_2 != tone) { // RF_TONE_1 || RF_TONE_BOTH
            VERBOSE(RF.ConnectTrigger(rfPin1, triggerType, syncRef, DSP_TRIGGER_RISING, tone));
            VERBOSE(RF.ConnectTrigger(rfPin1, triggerType, syncRef, modulation, tone));
            VERBOSE(RF.ConnectTrigger(rfPin1, triggerType, syncRef, DSP_TRIGGER_RISING, modulation, tone));
            // connect after prepare tested later
            VERBOSE(RF.DisconnectTrigger(rfPin1, triggerType, modulation));
          }
          if (isSource2Tones(setupMode) && RF_TONE_1 != tone) // RF_TONE_2 || RF_TONE_BOTH
            VERBOSE(RF.DisconnectTrigger(rfPin1, triggerType, modulation, tone));
        }
  }

  { // measure apis
    DSP_TRIGGER_TYPE const triggerTypes[] {DSP_TRIGGER_START};
    //DSP_TRIGGER_EVENT const triggerEvents[] {DSP_TRIGGER_RISING};
    for (auto const &triggerType : triggerTypes) {
      if (verboseLevel() >= 3)
        std::cout << "  triggerType," << triggerType << std::endl;
      VERBOSE(RF.ConnectTrigger(rfPin2, triggerType, syncRef)); // default event=RISING
      VERBOSE(RF.ConnectTrigger(rfPin2, triggerType)); // default event=RISING
      // connect after prepare tested later
      VERBOSE(RF.DisconnectTrigger(rfPin2, triggerType));
    }
  }

  subTestHeader("SetEnvelopeTriggerLevel");
  { // DIGHB UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK: no validate
    double dval(3.0); // 2 events * 2 bools
    VERBOSE(RF.SetEnvelopeTriggerLevel(rfPin1, dval, dval, DSP_TRIGGER_RISING, true)); // noop for source pin
    DSP_TRIGGER_EVENT const triggerEvents[] {DSP_TRIGGER_RISING, DSP_TRIGGER_FALLING};
    for (auto const &triggerEvent : triggerEvents) {
      if (verboseLevel() >= 3)
        std::cout << "  triggerEvent," << triggerEvent << std::endl;
      VERBOSE(RF.SetEnvelopeTriggerLevel(rfPin2, dval, dval, triggerEvent, true));
      dval -= 1.0;
      VERBOSE(RF.SetEnvelopeTriggerLevel(rfPin2, dval, dval, triggerEvent, false));
      dval -= 1.0;
    }
  }

  subTestHeader("SetTriggerDelay GetTriggerDelay");
  // DIGHB UTL_DSP_PR_TRIGGER_DELAY: no validate no cache
  double delays_DigHB[] {-2.5, 2.5,  0.0};
  double delays_WDSP[]  {-0.000001, 0.01, 0.0 };
  //TODO: why are we checking -2.5 vs 0 and it passes? why isnt SetTriggerDelay working in DigHB?

  VERBOSE(RF.SetTriggerDelay(rfPin1, 0.0)); // noop for source pin
  for (auto const &delay : (isWDSP? delays_WDSP : delays_DigHB)) {
    VERBOSE(RF.SetTriggerDelay(rfPin2, delay));
    VERBOSE_CHECK(checkClose(rfPin2, isWDSP? delay : 0.0, RF.GetTriggerDelay(rfPin2), tolerance)); // noop: default
    // TODO any readback to check? use direct dspProp Get/Read? now noop, why?
  }
}

TEST(SyncReference1Pos1Connections)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);
  PinM  rfmsr(rfPin3);

  UnitTestSetupObjects setupObjects("SyncTable1");
  VERBOSE_CHECK(checkEqual(rfPins3, true, setupObjects.Valid()));

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE_VECTOR, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE_VECTOR));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  // trigger connection management
  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RFSYS"));

  // Other setup
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());
  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFSYS"));
  VERBOSE(SYS.ConnectSyncRef(sysIn1, "Sync_SYS_to_RFSYS"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  VERBOSE(SYS.DisconnectSyncRef(sysIn1));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference1Pos2NoConnections)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinM  rfmsr(rfPin3);

  UnitTestSetupObjects setupObjects("SyncTable1");
  VERBOSE_CHECK(checkEqual(rfPins3, true, setupObjects.Valid()));

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE_VECTOR, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE_VECTOR));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  // No connections

  // Other setup
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());

  // cleanup
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference2)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut3);
  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTable2");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF"));

  // Other setup
  //setupRfAwg1Tone(rfsrc);
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());
  VERBOSE(SYS.ConnectSyncRef(sysIn1, "Sync_RF_to_SYS"));
  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RF"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  VERBOSE(SYS.DisconnectSyncRef(sysIn1));
  VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}
#if 0
TEST(SyncReference3) // TODO requires dsp, update or remove
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML rfsrc(rfPins1);
  PinML digmsr("digHsb12");

  UnitTestSetupObjects setupObjects("SyncTable3");
  VERBOSE_CHECK(checkEqual(rfPins1, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_DIG", RF_MODULATION_I_Q, RF_TONE_1));

  // Other setup
  //setupRfAwg1Tone(rfsrc);
  //setupDig(digmsr);

  VERBOSE(RF.Prepare());
  VERBOSE(DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_RF_to_DIG"));

  // cleanup
  VERBOSE(DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DeleteSetup("setup"));
}
#endif
TEST(SyncReference4)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTable4");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RF", RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RF"));

  // Other setup
  //setupRfAwg1Tone(rfsrc);
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());

  // cleanup
  VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference4_RF_GEN_SPLIT)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTable4");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RF", RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RF"));

  // Other setup
  //setupRfAwg1Tone(rfsrc);
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());

  // cleanup
  VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference5)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTable5");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFSYS", RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFSYS"));

  // Other setup
  //setupRfAwg1Tone(rfsrc);
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());
  VERBOSE(SYS.ConnectSyncRef(sysIn1, "Sync_RF_to_RFSYS"));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysIn1));
  VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}
#if 0
TEST(SyncReference6) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML awgsrc("awgHsb12"); // S1= @AWGHSB1AP S2= @AWGHSB2AP
  PinML rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTable6");
  VERBOSE_CHECK(checkEqual(rfPins3, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_AWG_to_RF"));

  // Other setup
  //setupAwg(awgsrc);
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());
  VERBOSE(DSP.ConnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1, "Sync_AWG_to_RF"));

  // cleanup
  VERBOSE(DSP.DisconnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference7) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // prepare sync table
  PrepSyncTable("SyncTable7");

  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins3);
  PinML digmsr("digHsb12"); // S1= @DIGHSB1AP S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  RF.SelectSetup ("setup");

  printf("----- Connect Src  RF ----- (Sync_RF_to_RFDIG) --------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFDIG", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFDIG) --------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIG");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  VERBOSE(RF.Prepare());

  // Exception mismatch in test "SyncReference7", suite "DefaultSuite", source file "TestRF32LibEUT.cpp", line 1844.
  // Exception mismatch in test "SyncReference7", suite "DefaultSuite", source file "TestRF32LibEUT.cpp", line 1844.
  // Warning: Sample rate cannot be different for two channels on the same DIGHSB board
  // Hardware type: DIGHSB
  // Site: 1
  // Waveform Name: __RF32_p1_DIG
  // Sample Rate: S1D[1] = 3.072e+06, S1D[1] = 3.072e+06
  // Slot#: 3

  printf("----- Connect Dest DIG ---- (Sync_RF_to_RFDIG) --------------------\n");
  DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIG");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DeleteSetup("setup");
}

TEST(SyncReference8) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // prepare sync table
  PrepSyncTable("SyncTable8");

  PinML awgsrc("awgHsb12"); // S1= @AWGHSB1AP S2= @AWGHSB2AP
  PinML rfmsr(rfPins3);
  PinML digmsr("digHsb12"); // S1= @DIGHSB1AP S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  RF.SelectSetup ("setup");

  printf("----- Connect Dest RF ----- (Sync_AWG_to_RFDIG) -------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_AWG_to_RFDIG");

  // Other setup
  setupAwg(awgsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  VERBOSE(RF.Prepare());

  printf("----- Connect Src  AWG ---- (Sync_AWG_to_RFDIG) -------------------\n");
  DSP.ConnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1, "Sync_AWG_to_RFDIG");

  printf("----- Connect Dest DIG ---- (Sync_AWG_to_RFDIG) -------------------\n");
  DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_AWG_to_RFDIG");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  DSP.DisconnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1);
  DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference8RevDest) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // prepare sync table
  CHECK(PrepSyncTable("SyncTable8RevDest"));

  PinML awgsrc("awgHsb12"); // S1= @AWGHSB1AP S2= @AWGHSB2AP
  PinML rfmsr(rfPins3);
  PinML digmsr("digHsb12"); // S1= @DIGHSB1AP S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  RF.SelectSetup ("setup");

  printf("----- Connect Dest RF ----- (Sync_AWG_to_DIGRF) -------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_AWG_to_DIGRF");

  // Other setup
  setupAwg(awgsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  VERBOSE(RF.Prepare());

  printf("----- Connect Src  AWG ---- (Sync_AWG_to_DIGRF) -------------------\n");
  DSP.ConnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1, "Sync_AWG_to_DIGRF");

  printf("----- Connect Dest DIG ---- (Sync_AWG_to_RFDIG) -------------------\n");
  DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_AWG_to_DIGRF");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  DSP.DisconnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1);
  DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference9) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // prepare sync table
  PrepSyncTable("SyncTable9");

  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins3);
  PinML digmsr("digHsb12");   // S1= @DIGHSB1AP  S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  RF.SelectSetup ("setup");

  printf("----- Connect Src  RF ----- (Sync_RF_to_RFDIGSYS) -----------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFDIGSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFDIGSYS) -----------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  VERBOSE(RF.Prepare());

  printf("----- Connect Dest DIG ---- (Sync_RF_to_RFDIGSYS) -----------------\n");
  DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  printf("----- Connect Dest SYS ---- (Sync_RF_to_RFDIGSYS) -----------------\n");
  SYS.ConnectSyncRef(sysIn1, "Sync_RF_to_RFDIGSYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysIn1);
  DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DeleteSetup("setup");
}

TEST(SyncReference10) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // prepare sync table
  PrepSyncTable("SyncTable10");

  PinML sysOut(sysOut1);
  PinML digmsr("digHsb12");     // S1= @DIGHSB1AP   S2= @DIGHSB2AP

  printf("----- No RF -------------------------------------------------------\n");

  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_DIGSYS"));
  VERBOSE(DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_SYS_to_DIGSYS"));
  VERBOSE(SYS.ConnectSyncRef(sysIn1, "Sync_SYS_to_DIGSYS"));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  VERBOSE(SYS.DisconnectSyncRef(sysIn1));
  VERBOSE(DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START));
}
#endif
TEST(SyncReference11Pos1)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);

  UnitTestSetupObjects setupObjects("SyncTable11_1");
  VERBOSE_CHECK(checkEqual(rfPins12, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfPins12, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfPins12, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm"));

  // Other setup
  //setupRfDig(rfPins12);

  VERBOSE(RF.Prepare());
  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFm"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  VERBOSE(RF.DisconnectTrigger(rfPins12, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference11Pos2)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);
  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTable11");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm", RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm"));

  // Other setup
  //setupRfAwg1Tone(rfsrc);
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());
  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFm"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference11Pos3)
{
  if ( (!isXSeries) || (siteInfo == 24) ) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);
  PinML rfsrc(rfPins1);
  PinML rfmsr(rfPins2);

  UnitTestSetupObjects setupObjects("SyncTable11_1");
  VERBOSE_CHECK(checkEqual(rfPins12, true, setupObjects.Valid()));

  if ( siteInfo == 12 ) // single brick 2 sites
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT));
  else  // dual 2 sites 
      VERBOSE(RF.DefineSetup("setup", rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.DefineSetup("setup", rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm", RF_MODULATION_I_Q, RF_TONE_BOTH));
  VERBOSE(RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm"));

 // Other setup
  //setupRfAwg2Tone(rfsrc);
  //setupRfDig(rfmsr);

  VERBOSE(RF.Prepare());
  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFm"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  if ( siteInfo == 12 )  // single brick 2 sites
      VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH));
  else   // dual brick 2 sites
      VERBOSE(RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1/*RF_TONE_BOTH*/));
  VERBOSE(RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference12)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);

  UnitTestSetupObjects setupObjects("SyncTable12");
  VERBOSE_CHECK(checkEqual(rfPins12, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfPins12, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfPins12, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFs"));

  // Other setup
  //setupRfDig(rfPins12);

  VERBOSE(RF.Prepare());
  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFs"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  //VERBOSE(RF.DisconnectTrigger(rfPins12, DSP_TRIGGER_START)); // SPR176997
  VERBOSE(RF.DisconnectTrigger(rfPins1, DSP_TRIGGER_START));
  VERBOSE(RF.DisconnectTrigger(rfPins2, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference13)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);

  UnitTestSetupObjects setupObjects("SyncTable13");
  VERBOSE_CHECK(checkEqual(rfPins34, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfPins34, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfPins34, DSP_TRIGGER_START, "Sync_SYS_to_RFmRFm"));

  // Other setup
  //setupRfDig(rfPins34);

  VERBOSE(RF.Prepare());

  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFmRFm"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  //VERBOSE(RF.DisconnectTrigger(rfPins34, DSP_TRIGGER_START)); // SPR176997
  VERBOSE(RF.DisconnectTrigger(rfPins3, DSP_TRIGGER_START));
  VERBOSE(RF.DisconnectTrigger(rfPins4, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SyncReference14)
{
  if ( (!isXSeries) || ((siteInfo >= 12) && (siteInfo <=24) )  ) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);

  if ( siteInfo == 12 ) {  // single brick 2 sites only
  // Same as TEST(SyncReference11Pos1)
  // Invalid setup: More than one port used for measure in the same module.  1 port per module
  UnitTestSetupObjects setupObjects("SyncTable14");
  VERBOSE_CHECK(checkEqual(rfPins34, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfPins34, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfPins34, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFsRFmRFm"));

  // Other setup
  //setupRfDig(rfPins1234);

  VERBOSE(RF.Prepare());

  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFsRFmRFm"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  //VERBOSE(RF.DisconnectTrigger(rfPins1234, DSP_TRIGGER_START)); // SPR176997
  VERBOSE(RF.DisconnectTrigger(rfPins34, DSP_TRIGGER_START)); // SPR176997
  // Replaced by above
  //VERBOSE(RF.DisconnectTrigger(rfPins1, DSP_TRIGGER_START));
  //VERBOSE(RF.DisconnectTrigger(rfPins2, DSP_TRIGGER_START));
  //VERBOSE(RF.DisconnectTrigger(rfPins3, DSP_TRIGGER_START));
  //VERBOSE(RF.DisconnectTrigger(rfPins4, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
  }
}
#if 0 // TODO requires dsp, update or remove
TEST(SyncReference15)
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);
  PinML rfsrc12 (rfPins1);
  PinML awgmsr12("awgHsb12");   // S1= @AWGHSB1AP   S2= @AWGHSB2AP
  PinML rfmsr56 (rfPins3);
  PinML digmsr12("digHsb12");   // S1= @DIGHSB1AP   S2= @DIGHSB2AP

  UnitTestSetupObjects setupObjects("SyncTable15");
  VERBOSE_CHECK(checkEqual(rfPins1234, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfsrc12, RF_MEASURE));
  VERBOSE(RF.DefineSetup("setup", rfmsr56, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.ConnectTrigger(rfsrc12, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig"));
  VERBOSE(RF.ConnectTrigger(rfmsr56, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig"));

  // Other setup
  setupRfDig(rfsrc12);
  setupRfDig(rfmsr56);
  setupAwg(awgmsr12);
  setupDig(digmsr12);

  VERBOSE(RF.Prepare());

  VERBOSE(SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsAwgRFmDig"));
  VERBOSE(DSP.ConnectTrigger(awgmsr12, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig"));
  VERBOSE(DSP.ConnectTrigger(digmsr12, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig"));
  VERBOSE(SYS.GenerateTrigger(sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(sysOut));
  VERBOSE(RF.DisconnectTrigger(rfsrc12,  DSP_TRIGGER_START));
  VERBOSE(RF.DisconnectTrigger(rfmsr56,  DSP_TRIGGER_START));
  VERBOSE(DSP.DisconnectTrigger(awgmsr12, DSP_TRIGGER_START));
  VERBOSE(DSP.DisconnectTrigger(digmsr12, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup"));
}
#endif
TEST(SyncReferenceMultiSetup1Pos1)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML su1_sysIn(sysIn1);
  PinML su1_rfsrc(rfPins1);
  PinML su2_sysOut(sysOut3);
  PinML su2_rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTableMultiSetup1");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup1"));
  VERBOSE(RF.SelectSetup("setup1"));

  VERBOSE(RF.ConnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1));

  // Other setup
  //setupRfAwg1Tone(su1_rfsrc);

  VERBOSE(RF.Prepare());

  VERBOSE(SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS"));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(su1_sysIn));
  VERBOSE(RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DeleteSetup("setup1"));

  VERBOSE(RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup2"));
  VERBOSE(RF.SelectSetup("setup2"));

  VERBOSE(RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF"));

  // Other setup
  //setupRfDig(su2_rfmsr);

  VERBOSE(RF.Prepare());

  VERBOSE(SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF"));
  VERBOSE(SYS.GenerateTrigger(su2_sysOut));

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(su2_sysOut));
  VERBOSE(RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup2"));
}

//
// This test is attempting to ensure that RF will only allocate sync lines for
// triggers that have been connected since the last prepare. We need to make
// sure that this is the case even if there are substitute pins defined.
// So we are going to define two setups and Prepare each one to copy both setups
// to the RFPinManager in the driver. Then we are going to Prepare each setup again
// and make sure that only the correct setup has allocated sync lines.
TEST(SyncReferenceMultiSetup1Pos1NoDelete)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML su1_sysIn(sysIn1);
  PinML su1_rfsrc(rfPins1);
  PinML su2_sysOut(sysOut3);
  PinML su2_rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTableMultiSetup1");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup1"));
  VERBOSE(RF.SelectSetup("setup1"));

  StringS syncRefA("Sync_RF_to_SYS"), syncRefB("Sync_SYS_to_RF");

  VERBOSE(RF.ConnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, syncRefA, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  VERBOSE(RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));

  VERBOSE(RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup2"));
  VERBOSE(RF.SelectSetup("setup2"));

  VERBOSE(RF.ConnectTrigger(su2_rfmsr, DSP_TRIGGER_START, syncRefB));

  if (verboseLevel() >= 5)
    UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
  PinM subsPinA(UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetAWGPins(RF_MODULATION_I_Q, RF_TONE_1)[0]);
  PinM subsPinB(UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetDIGPins()[0]);
  IntM1D line(1);

  // Before the Prepare on SetupB, we still have an allocation for SetupA
  VERBOSE_CHECK(checkEqual(subsPinA, true, UTL_GetSyncRefSourceLine(syncRefA, subsPinA, line)));

  VERBOSE(RF.Prepare());
  // After the Prepare on SetupB, we have an allocation for SetupB, but not SetupA
  VERBOSE_CHECK(checkEqual(subsPinA, false, UTL_GetSyncRefSourceLine(syncRefA, subsPinA, line)));
  VERBOSE_CHECK(checkEqual(subsPinB, true , UTL_GetSyncRefDestinationLine(syncRefB, subsPinB, line)));

  VERBOSE(RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.ConnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, syncRefA, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  // After the Prepare on SetupA, we still have an allocation for SetupA, but not SetupB
  VERBOSE_CHECK(checkEqual(subsPinA, true , UTL_GetSyncRefSourceLine(syncRefA, subsPinA, line)));
  VERBOSE_CHECK(checkEqual(subsPinB, false, UTL_GetSyncRefDestinationLine(syncRefB, subsPinB, line)));

  VERBOSE(RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));

  // cleanup
  VERBOSE(RF.DeleteSetup("setup1"));
  VERBOSE(RF.DeleteSetup("setup2"));
}

TEST(NegativeSyncReferenceMultiSetup1Neg1)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML su1_sysIn(sysIn1);
  PinML su1_rfsrc(rfPins1);
  PinML su2_sysOut(sysOut3);
  PinML su2_rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTableMultiSetup1");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup1"));
  VERBOSE(RF.SelectSetup("setup1"));

  VERBOSE(RF.ConnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1));

  VERBOSE(RF.DefineSetup("setup2", su2_rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup2"));
  VERBOSE(RF.SelectSetup("setup2"));

  // Connect setup2 before RF.Prepare for setup1
  VERBOSE(RF.ConnectTrigger(su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF"));
  NEGATIVE(SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF")); // Failed to find valid sync reference line
  // Connect setup1 before RF.Prepare for setup1
  NEGATIVE(SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS")); // Failed to find valid sync reference line

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(su1_sysIn));
  VERBOSE(SYS.DisconnectSyncRef(su2_sysOut));
  VERBOSE(RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup1"));
  VERBOSE(RF.DeleteSetup("setup2"));
}

TEST(SyncReferenceMultiSetup1Pos2)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML su1_sysIn(sysIn1);
  PinML su1_rfsrc(rfPins1);
  PinML su2_sysOut(sysOut3);
  PinML su2_rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTableMultiSetup1");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup1"));
  VERBOSE(RF.SelectSetup("setup1"));

  VERBOSE(RF.ConnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1));

  // Other setup
  //setupRfAwg1Tone(su1_rfsrc);

  VERBOSE(RF.Prepare());

  VERBOSE(RF.DefineSetup("setup2", su2_rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup2"));
  VERBOSE(RF.SelectSetup("setup2"));

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RF) ------------- setup2 -\n");
  VERBOSE(RF.ConnectTrigger(su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF"));

  // Other setup
  //setupRfDig(su2_rfmsr);

  VERBOSE(RF.Prepare());

  printf("----- Connect Dest SYS ---- (Sync_RF_to_SYS) ------- OK -- setup1 -\n");
  VERBOSE(SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS"));
  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RF) ------- OK -- setup2 -\n");
  VERBOSE(SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF"));
  VERBOSE(SYS.GenerateTrigger(su2_sysOut));

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  VERBOSE(SYS.DisconnectSyncRef(su1_sysIn));
  VERBOSE(SYS.DisconnectSyncRef(su2_sysOut));
  VERBOSE(RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup1"));
  VERBOSE(RF.DeleteSetup("setup2"));
}

TEST(NegativeSyncReferenceMultiSetup1Neg3)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML su1_sysIn(sysIn1);
  PinML su1_rfsrc(rfPins1);
  PinML su2_sysOut(sysOut3);
  PinML su2_rfmsr(rfPins3);

  UnitTestSetupObjects setupObjects("SyncTableMultiSetup1");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup1", su1_rfsrc, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup1"));
  VERBOSE(RF.SelectSetup("setup1"));

  VERBOSE(RF.ConnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1));

  VERBOSE(RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup2"));
  VERBOSE(RF.SelectSetup("setup2"));

  // Connect before RF.Prepare
  VERBOSE(RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF"));

  NEGATIVE(SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS")); // Failed to find valid sync reference line
  NEGATIVE(SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF")); // Failed to find valid sync reference line

  // Skip RF.Prepare() and insure that next test passes

  // cleanup
  VERBOSE(SYS.DisconnectSyncRef(su1_sysIn));
  VERBOSE(SYS.DisconnectSyncRef(su2_sysOut));
  VERBOSE(RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START));
  VERBOSE(RF.DeleteSetup("setup1"));
  VERBOSE(RF.DeleteSetup("setup2"));
}
#if 0
TEST(SyncReferenceMultiSetup2) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup2");

  PinML su1_rfsrc(rfPins1);
  PinML su1_rfmsr(rfPins3);
  PinML su1_digmsr("digHsb12");    // S1= @DIGHSB1AP   S2= @DIGHSB2AP
  PinML su1_sysIn(sysIn1);

  PinML su2_rfsrc(rfPins2);
  PinML su2_rfmsr(rfPins4);
  PinML su2_sysIn(sysIn2);

  PinML norf_awgsrc("awgHsb12");   // S1= @AWGHSB1AP   S2= @AWGHSB2AP
  PinML norf_sysIn(sysIn3);

  printf("---------------------------------------------------------- setup1 -\n");
  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup1", su1_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup1");
  RF.SelectSetup ("setup1");

  printf("----- Connect Src  RF ----- (Sync_RF_to_RFDIGSYS) -----------------\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFDIGSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFDIGSYS) -----------------\n");
  RF.ConnectTrigger (su1_rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  printf("----- Connect Src  AWG ---- (Sync_AWG_to_SYS) ------------- no rf -\n");
  DSP.ConnectTrigger(norf_awgsrc, DSP_TRIGGER_MARKER_1, "Sync_AWG_to_SYS");

  // Other setup
  setupRfAwg1Tone(su1_rfsrc);
  setupRfDig(su1_rfmsr);
  setupDig  (su1_digmsr);

  VERBOSE(RF.Prepare());

  printf("----- Connect Dest SYS ---- (Sync_RF_to_RFDIGSYS) -----------------\n");
  SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_RFDIGSYS");

  printf("----- Connect Dest DIG ---- (Sync_RF_to_RFDIGSYS) -----------------\n");
  DSP.ConnectTrigger(su1_digmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  RF.DisconnectTrigger (su1_rfsrc,  DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger (su1_rfmsr,  DSP_TRIGGER_START);
  DSP.DisconnectTrigger(su1_digmsr, DSP_TRIGGER_START);
  SYS.DisconnectSyncRef(su1_sysIn);
  RF.DeleteSetup("setup1");

  printf("---------------------------------------------------------- setup2 -\n");
  RF.DefineSetup ("setup2", su2_rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup2");
  RF.SelectSetup ("setup2");

  printf("----- Connect Src  RF ----- (Sync_RF_to_RFSYS) --------------------\n");
  RF.ConnectTrigger (su2_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFSYS) --------------------\n");
  RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFSYS");

  // Other setup
  setupRfDig(su2_rfsrc);
  setupRfDig(su2_rfmsr);

  VERBOSE(RF.Prepare());

  printf("----- Connect Dest SYS ---- (Sync_AWG_to_SYS) ------------- no rf -\n");
  SYS.ConnectSyncRef(norf_sysIn, "Sync_AWG_to_SYS");

  printf("----- Connect Dest SYS ---- (Sync_RF_to_RFSYS) --------------------\n");
  SYS.ConnectSyncRef(su2_sysIn, "Sync_RF_to_RFSYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");

  // verify OK even if an RF setup is selected
  DSP.DisconnectTrigger(norf_awgsrc, DSP_TRIGGER_MARKER_1);

  RF.DisconnectTrigger(su2_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START);
  SYS.DisconnectSyncRef(su2_sysIn);
  RF.DeleteSetup("setup2");

  // verify OK even if all RF setups are deleted
  SYS.DisconnectSyncRef(norf_sysIn);
}

TEST(NegativeSyncReferenceMultiSetup2Neg) // TODO requires dsp, update or remove
{
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup2");

  PinML su1_rfsrc(rfPins1);
  PinML su1_rfmsr(rfPins3);
  PinML su1_digmsr("digHsb12");    // S1= @DIGHSB1AP   S2= @DIGHSB2AP
  PinML su1_sysIn(sysIn1);

  PinML su2_rfsrc(rfPins2);
  PinML su2_rfmsr(rfPins4);
  PinML su2_sysIn(sysIn2);

  PinML norf_awgsrc("awgHsb12");   // S1= @AWGHSB1AP   S2= @AWGHSB2AP
  PinML norf_sysIn(sysIn3);

  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup1", su1_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup1");
  RF.SelectSetup ("setup1");

  printf("----- Connect Src  RF ----- (Sync_RF_to_RFDIGSYS) -------- setup1 -\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFDIGSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFDIGSYS) -------- setup1 -\n");
  RF.ConnectTrigger (su1_rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  // verify OK even if an RF setup is selected and before RF.Prepare
  printf("----- Connect Src  AWG ---- (Sync_AWG_to_SYS) ------------- no rf -\n");
  DSP.ConnectTrigger(norf_awgsrc, DSP_TRIGGER_MARKER_1, "Sync_AWG_to_SYS");

  RF.DefineSetup ("setup2", su2_rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup2");
  RF.SelectSetup ("setup2");

  printf("----- Connect before RF.Prepare -----------------------------------\n");
  printf("----- Connect Src  RF ----- (Sync_RF_to_RFSYS) ----------- setup2 -\n");
  RF.ConnectTrigger (su2_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFSYS) ----------- setup2 -\n");
  RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFSYS");

  printf("----- Connect Dest SYS ---- (Sync_RF_to_RFDIGSYS) -- ERROR setup1 -\n");
  SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_RFDIGSYS");

  printf("----- Connect Dest SYS ---- (Sync_AWG_to_SYS) ------ OK --- no rf -\n");
  SYS.ConnectSyncRef(norf_sysIn, "Sync_AWG_to_SYS");

  printf("----- Connect Dest SYS ---- (Sync_RF_to_RFSYS) ----- ERROR setup2 -\n");
  SYS.ConnectSyncRef(su2_sysIn, "Sync_RF_to_RFSYS");

  printf("----- Connect Dest DIG ---- (Sync_RF_to_RFDIGSYS) -- ERROR setup1 -\n");
  DSP.ConnectTrigger(su1_digmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");

  RF.SelectSetup ("setup1");
  RF.DisconnectTrigger (su1_rfsrc,  DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger (su1_rfmsr,  DSP_TRIGGER_START);
  DSP.DisconnectTrigger(su1_digmsr, DSP_TRIGGER_START);
  SYS.DisconnectSyncRef(su1_sysIn);

  // verify OK even if an RF setup is selected
  DSP.DisconnectTrigger(norf_awgsrc, DSP_TRIGGER_MARKER_1);

  RF.SelectSetup ("setup2");
  RF.DisconnectTrigger(su2_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START);
  SYS.DisconnectSyncRef(su2_sysIn);

  RF.DeleteSetup("setup1");
  RF.DeleteSetup("setup2");

  // verify OK even if all RF setups are deleted
  SYS.DisconnectSyncRef(norf_sysIn);
}

TEST(SyncReferencePosNoPrepare1) // TODO synctable requires dsp, update or remove
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  UnitTestSetupObjects setupObjects("SyncTablePosNoPrepare1");
  VERBOSE_CHECK(checkEqual(sysIn3, true, setupObjects.Valid()));

  NEGATIVE(SYS.ConnectSyncRef(sysIn3, "Sync_AWG_to_SYS"));
}

TEST(SyncReferencePosNoPrepare2) // TODO synctable requires dsp, update or remove
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  PinML sysOut(sysOut1);

  UnitTestSetupObjects setupObjects("SyncTablePosNoPrepare2");
  VERBOSE_CHECK(checkEqual(sysOut, true, setupObjects.Valid()));

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_DIGSYS) --- OK --- no rf -\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_DIGSYS");
}
#endif
TEST(NegativeSyncReferenceNegNoPrepare)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  UnitTestSetupObjects setupObjects("SyncTableNegNoPrepare");
  VERBOSE_CHECK(checkEqual(sysIn1, true, setupObjects.Valid()));

  NEGATIVE(SYS.ConnectSyncRef(sysIn1, "Sync_RF_to_SYS")); // A sync line was not allocated
  NEGATIVE(SYS.ConnectSyncRef(sysOut3, "Sync_SYS_to_RF")); // A sync line was not allocated
}

TEST(NegativeSyncReferenceRfConnectTriggerNeg1)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  UnitTestSetupObjects setupObjects("SyncTable2");
  VERBOSE_CHECK(checkEqual(rfPins12, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfPins12, RF_SOURCE_MOD, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  NEGATIVE(RF.ConnectTrigger(rfPins2, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1)); // Failed to find valid sync reference
  NEGATIVE(RF.ConnectTrigger(rfPins12, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1)); // Failed to find valid sync reference
}

TEST(NegativeSyncReferenceRfConnectTriggerNeg2)
{
  if (!isXSeries) { // skip in PrintTestName() if not xseries
    //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
    std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
    return;
  }
  PrintTestName();
//  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  UnitTestSetupObjects setupObjects("SyncTable13");
  VERBOSE_CHECK(checkEqual(rfPins13, true, setupObjects.Valid()));

  VERBOSE(RF.DefineSetup("setup", rfPins12, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  NEGATIVE(RF.ConnectTrigger(rfPins1, DSP_TRIGGER_START, "Sync_SYS_to_RFmRFm")); // Failed to find valid sync reference
  NEGATIVE(RF.ConnectTrigger(rfPins12, DSP_TRIGGER_START, "Sync_SYS_to_RFmRFm")); // Failed to find valid sync reference
}
#endif // TEST_TRIGGERS

#ifdef TEST_SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SourceScalar)
{
  PrintTestName();

  // CW setup
  subTestHeader("CW Source");
  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPin1)));
  VERBOSE_CHECK(checkEqual((siteInfo==24)?RF_GEN_SPLIT:RF_DEFAULT_MODE, RF.GetResourceMode(rfPin1)));

  VERBOSE(RF.SetSource(rfPin1, -1.2, 1.25e9));
  VERBOSE_CHECK(checkClose(rfPin1, -1.2, RF.GetSourceLevel(rfPin1), tolerance));
  VERBOSE_CHECK(checkClose(rfPin1, 1.25e9, RF.GetSourceFrequency(rfPin1), tolerance));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_ON, RF.GetSourceConnectState(rfPin1)));
  VERBOSE_CHECK(checkEqual(RF_PATH_NORMAL, RF.GetPathMode(rfPin1)));
  VERBOSE(RF.SetSourceLevelOffset(rfPin1, 1.2));
  VERBOSE_CHECK(checkClose(rfPin1, 1.2, RF.GetSourceLevelOffset(rfPin1), tolerance));
  VERBOSE(RF.SetPathMode(rfPin1, RF_PATH_LOCKED));
  VERBOSE_CHECK(checkEqual(RF_PATH_LOCKED, RF.GetPathMode(rfPin1)));
  VERBOSE(RF.SetPathMode(rfPin1, RF_PATH_NORMAL));
  VERBOSE_CHECK(checkEqual(RF_PATH_NORMAL, RF.GetPathMode(rfPin1)));

  VERBOSE(RF.SetSourceLevelOffset(rfPin1, 0.0)); // put offset back
  VERBOSE(RF.DeleteSetup("setup"));

  // Two Tone Setup
  if ( siteInfo == 24 ) { // skip in PrintTestName() if not xseries
    std::cout << "  ---- CW Source Two-Tone ---- " << __LINE__ << " skipping... The test is disabled." << std::endl;
  }
  if ( siteInfo != 24 ) {  // Not available dual brick 4 sites
  subTestHeader("CW Source Two-Tone");

  if ( siteInfo == 12 )   // single brick 2 sites
      VERBOSE(RF.DefineSetup("setup2tone", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
  else {  // dual brick 2 sites
      VERBOSE(RF.DefineSetup("setup2tone", rfPin1, RF_SOURCE_MOD,RF_GEN_SPLIT));
  }
  VERBOSE(RF.ResolveSetup("setup2tone"));
  VERBOSE(RF.SelectSetup("setup2tone"));
  VERBOSE(RF.SetSource(rfPin1, 5, 1.25e9, 3, 1.25e9 + 1e6));

  VERBOSE_CHECK(checkClose(rfPin1, 5, RF.GetSourceLevel(rfPin1, RF_TONE_1), tolerance));
  if ( siteInfo == 12 ) 
      VERBOSE_CHECK(checkClose(rfPin1, 3, RF.GetSourceLevel(rfPin1, RF_TONE_2), tolerance));
  VERBOSE_CHECK(checkClose(rfPin1, 1.25e9, RF.GetSourceFrequency(rfPin1, RF_TONE_1), tolerance));
  if ( siteInfo == 12 ) 
      VERBOSE_CHECK(checkClose(rfPin1, 1.25e9 + 1e6, RF.GetSourceFrequency(rfPin1, RF_TONE_2), tolerance));

  VERBOSE(RF.DeleteSetup("setup2tone"));
  } // Not available dual brick 4 sites

  //Two Pin Source Setup
  subTestHeader("CW Source Two Pins");

  FloatM1D levels(2);
  levels[SITE_1][0] = 5;
  levels[SITE_2][0] = 2;
  if ( siteInfo == 24 ) {
      levels[SITE_3][0] = 4;
      levels[SITE_4][0] = 6;
  }


  FloatM1D freqs(2);
  freqs[SITE_1][0] = 1.25e9;
  freqs[SITE_2][0] = 5.56e9;
  if ( siteInfo == 24 ) {
      freqs[SITE_3][0] = 5.5e9;   
      freqs[SITE_4][0] = 1.255e9;  
  }

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup2pins", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else 
      VERBOSE(RF.DefineSetup("setup2pins", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setup2pins"));
  VERBOSE(RF.SelectSetup("setup2pins"));
  VERBOSE(RF.SetSource(rfPins1, levels, freqs));

  //VERBOSE_CHECK(checkClose(rfPins13[0], 5,      RF.GetSourceLevel(rfPins13[0]), tolerance));
  //VERBOSE_CHECK(checkClose(rfPins13[0], 1.25e9, RF.GetSourceFrequency(rfPins13[0]), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1[0], levels[0],      RF.GetSourceLevel(rfPins1[0]), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1[0], freqs[0], RF.GetSourceFrequency(rfPins1[0]), tolerance));
  //VERBOSE_CHECK(checkClose(rfPins13[1], 3,      RF.GetSourceLevel(rfPins13[1]), tolerance));
  //VERBOSE_CHECK(checkClose(rfPins13[1], 5.5e9,  RF.GetSourceFrequency(rfPins13[1]), tolerance));

  VERBOSE(RF.DeleteSetup("setup2pins"));

   //Two Pin High SNR Source Setup
  subTestHeader("CW Source Two Pins High SNR");

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup2pinsSNR", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup2pinsSNR", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setup2pinsSNR"));
  VERBOSE(RF.SelectSetup("setup2pinsSNR"));
  VERBOSE(RF.SetSource(rfPins1, levels, freqs, RF_PERFORMANCE_HIGH_SNR));

  VERBOSE_CHECK(checkClose(rfPins1[0], levels[0],      RF.GetSourceLevel(rfPins1[0]), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1[0], freqs[0], RF.GetSourceFrequency(rfPins1[0]), tolerance));
  //VERBOSE_CHECK(checkClose(rfPins13[1], 3,      RF.GetSourceLevel(rfPins13[1]), tolerance));
  //VERBOSE_CHECK(checkClose(rfPins13[1], 5.5e9,  RF.GetSourceFrequency(rfPins13[1]), tolerance));

  VERBOSE(RF.DeleteSetup("setup2pinsSNR"));

  subTestHeader ("Generator Commands");
  //these tests without hardware are just to be sure no issues
  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup2pins", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup2pins", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setup2pins"));
  VERBOSE(RF.SelectSetup("setup2pins"));
  VERBOSE(RF.SetSource(rfPins1, levels, freqs));

  VERBOSE(RF.SendGeneratorCommand(rfPins1, ":PFAST?"));
  char str[100];
  StringM response;
  VERBOSE(response = RF.ReadGeneratorResponse(rfPins1[0]));
  sprintf(str, ":PFAST %f", atof((const char*)(response[SITE_1])));
  sprintf(str, ":PFAST %f", atof((const char*)(response[SITE_2])));
  if ( siteInfo == 24 ) {
      sprintf(str, ":PFAST %f", atof((const char*)(response[SITE_3])));
      sprintf(str, ":PFAST %f", atof((const char*)(response[SITE_4])));
  }

  subTestHeader ("GetSourceDSA APIs");
  //here we make sure these RFNH APIs return nothing
  FloatM1D dataForDSA1(1,0);
  FloatM1D dataForDSA2(1,0);
  FloatM1D dataForDSA3(1,0);
  dataForDSA1 = RF.GetSourceDSA1(rfPins13[0], RF_TONE_1);
  dataForDSA2 = RF.GetSourceDSA2(rfPins13[0], RF_TONE_1);
  dataForDSA3 = RF.GetSourceDSA3(rfPins13[0], RF_TONE_1);
  VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA1[0][SITE_1] , 0));
  VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA2[0][SITE_1] , 0));
  VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA3[0][SITE_1] , 0));
  VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA1[0][SITE_2] , 0));
  VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA2[0][SITE_2] , 0));
  VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA3[0][SITE_2] , 0));
  if ( siteInfo == 24 ) {
      VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA1[0][SITE_3] , 0));
      VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA2[0][SITE_3] , 0));
      VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA3[0][SITE_3] , 0));
      VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA1[0][SITE_4] , 0));
      VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA2[0][SITE_4] , 0));
      VERBOSE_CHECK(checkClose(rfPins13[0], 0, dataForDSA3[0][SITE_4] , 0));
  }

  VERBOSE(RF.DeleteSetup("setup2pins"));
}

TEST(SourceSplit)
{
  PrintTestName();

  // DefineSetup
  subTestHeader("DefineSetup");
  VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual("setup", RF.GetCurrentSetup(RF_SETUP_SRC)));
  VERBOSE_CHECK(checkEqual(RF_SOURCE_MOD, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));
  VERBOSE(RF.DeleteSetup("setup"));

  // CW setup
  subTestHeader("CW Split");

  // Existing UT only has 1 site  updated 2 and 4 site
  FloatM levelsM;
  levelsM[SITE_1] = -10.0;
  levelsM[SITE_2] = -20.0;
  if ( siteInfo == 24 ) {
      levelsM[SITE_3] = -30.0;
      levelsM[SITE_4] = -40.0;
  }

  FloatM freqsM;
  freqsM[SITE_1] = 1e9;
  freqsM[SITE_2] = 2e9;
  if ( siteInfo == 24 ) {
      freqsM[SITE_3] = 3e9;
      freqsM[SITE_4] = 4e9;
  }

  FloatM1D levelsM1D(2);
  levelsM1D[SITE_1][0] = -10;
  levelsM1D[SITE_2][0] = -20;
  levelsM1D[SITE_1][1] = -10.0;
  levelsM1D[SITE_2][1] = -20.0;
  if ( siteInfo == 24 ) {
      levelsM1D[SITE_3][0] = -30;
      levelsM1D[SITE_4][0] = -40;
      levelsM1D[SITE_3][1] = -30.0;
      levelsM1D[SITE_4][1] = -40.0;
  }

  FloatM1D freqsM1D(2);
  freqsM1D[SITE_1][0] = 1e9;
  freqsM1D[SITE_2][0] = 2e9;
  freqsM1D[SITE_1][1] = 1e9;
  freqsM1D[SITE_2][1] = 2e9;
  if ( siteInfo == 24 ) {
      freqsM1D[SITE_3][0] = 3e9;
      freqsM1D[SITE_4][0] = 4e9;
      freqsM1D[SITE_3][1] = 3e9;
      freqsM1D[SITE_4][1] = 4e9;
  }
  
  FloatM1D minLevelM1D(2, -174.0);
  FloatM1D maxLevelM1D(2, 19.0);

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setupp"));
  VERBOSE(RF.SelectSetup("setupp"));
  VERBOSE(RF.SetSource(rfPins1, levelsM, freqsM));

  VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));

  //VERBOSE(RF.SetSource(rfPin1, levelsM, freqsM));
  VERBOSE_CHECK(checkClose(rfPins1, levelsM1D, RF.GetSourceLevel(rfPins1), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, freqsM1D, RF.GetSourceFrequency(rfPins1), tolerance));
  // no readback for performance??

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setupp"));
  VERBOSE(RF.SelectSetup("setupp"));
  VERBOSE(RF.SetSource(rfPins1, levelsM, freqsM, RF_PERFORMANCE_HIGH_LINEARITY));

  VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));

  VERBOSE_CHECK(checkClose(rfPins1, levelsM1D, RF.GetSourceLevel(rfPins1), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, freqsM1D, RF.GetSourceFrequency(rfPins1), tolerance));

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setupp"));
  VERBOSE(RF.SelectSetup("setupp"));
  VERBOSE(RF.SetSource(rfPins1, levelsM1D, freqsM1D));

  VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));

  VERBOSE_CHECK(checkClose(rfPins1, levelsM1D, RF.GetSourceLevel(rfPins1), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, freqsM1D, RF.GetSourceFrequency(rfPins1), tolerance));

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setupp", rfPins1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setupp"));
  VERBOSE(RF.SelectSetup("setupp"));
  VERBOSE(RF.SetSource(rfPins1, levelsM1D, freqsM1D, RF_PERFORMANCE_HIGH_SNR));

  VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));

  VERBOSE_CHECK(checkClose(rfPins1, levelsM1D, RF.GetSourceLevel(rfPins1), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, freqsM1D, RF.GetSourceFrequency(rfPins1), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, minLevelM1D, RF.GetSourceLevelRange(rfPins1, RF_LEVEL_RANGE_LOWER), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, maxLevelM1D, RF.GetSourceLevelRange(rfPins1, RF_LEVEL_RANGE_UPPER), tolerance));

  VERBOSE(RF.DeleteSetup("setupp"));
  VERBOSE(RF.DeleteSetup("setup"));

  subTestHeader("2Tone Split");

  FloatM levels2M;
  levels2M[SITE_1] = -30.0;
  levels2M[SITE_2] = -40.0;
  if ( siteInfo == 24 ) {
      levels2M[SITE_3] = -10.0;
      levels2M[SITE_4] = -20.0;
  }

  FloatM freqs2M;
  freqs2M[SITE_1] = 3e9;
  freqs2M[SITE_2] = 4e9;
  if ( siteInfo == 24 ) {
      freqs2M[SITE_3] = 1e9;
      freqs2M[SITE_4] = 2e9;
  }

  FloatM1D levels2M1D(2);
  levels2M1D[SITE_1][0] = -30.0;
  levels2M1D[SITE_2][0] = -40.0;
  levels2M1D[SITE_1][1] = -30.0;
  levels2M1D[SITE_2][1] = -40.0;
  if ( siteInfo == 24 ) {
      levels2M1D[SITE_3][0] = -10.0;
      levels2M1D[SITE_4][0] = -20.0;
      levels2M1D[SITE_3][1] = -10.0;
      levels2M1D[SITE_4][1] = -20.0;
  }

  FloatM1D freqs2M1D(2);
  freqs2M1D[SITE_1][0] = 3e9;
  freqs2M1D[SITE_2][0] = 4e9;
  freqs2M1D[SITE_1][1] = 3e9;
  freqs2M1D[SITE_2][1] = 4e9;
  if ( siteInfo == 24 ) {
      freqs2M1D[SITE_3][0] = 1e9;
      freqs2M1D[SITE_4][0] = 2e9;
      freqs2M1D[SITE_3][1] = 1e9;
      freqs2M1D[SITE_4][1] = 2e9;
  }

  if ( siteInfo == 12 )
      VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  if ( siteInfo == 12 ) 
      VERBOSE_CHECK(checkEqual(RF_SOURCE_2TONE_MOD, RF.GetSetupMode(rfPins1)));
  else
      VERBOSE_CHECK(checkEqual(RF_SOURCE_MOD, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));

  if ( siteInfo == 24 ) {
      VERBOSE(RF.SetSource(rfPins1, levels2M, freqs2M, -40, 4e9));
      VERBOSE_CHECK(checkClose(rfPins1, levels2M1D, RF.GetSourceLevel(rfPins1, RF_TONE_1), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqs2M1D, RF.GetSourceFrequency(rfPins1, RF_TONE_1), tolerance));
  }
  VERBOSE(RF.SetSource(rfPins1, -10, 1e9, -40, 4e9));
  VERBOSE_CHECK(checkClose(rfPins1, levelsM1D[SITE_1][0], RF.GetSourceLevel(rfPins1, RF_TONE_1), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, freqsM1D[SITE_1][0], RF.GetSourceFrequency(rfPins1, RF_TONE_1), tolerance));
  if ( siteInfo == 12 ) {  // sinlge brick 2 sites
      VERBOSE_CHECK(checkClose(rfPins1, levels2M1D[SITE_2][0], RF.GetSourceLevel(rfPins1, RF_TONE_2), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqs2M1D[SITE_2][0], RF.GetSourceFrequency(rfPins1, RF_TONE_2), tolerance));
  }

  VERBOSE(RF.SetSource(rfPins1, -20, 2e9, -30, 3e9, RF_PERFORMANCE_HIGH_LINEARITY));
  VERBOSE_CHECK(checkClose(rfPins1, levelsM1D[SITE_2][0], RF.GetSourceLevel(rfPins1, RF_TONE_1), tolerance));
  VERBOSE_CHECK(checkClose(rfPins1, freqsM1D[SITE_2][0], RF.GetSourceFrequency(rfPins1, RF_TONE_1), tolerance));
  if ( siteInfo == 12 ) {
      VERBOSE_CHECK(checkClose(rfPins1, levels2M1D[SITE_1][0], RF.GetSourceLevel(rfPins1, RF_TONE_2), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqs2M1D[SITE_1][0], RF.GetSourceFrequency(rfPins1, RF_TONE_2), tolerance));
  }

  if ( siteInfo == 24 ) {
      VERBOSE(RF.SetSource(rfPins1, -30, 3e9, -30, 3e9));
      VERBOSE_CHECK(checkClose(rfPins1, levelsM1D[SITE_3][0], RF.GetSourceLevel(rfPins1, RF_TONE_1), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqsM1D[SITE_3][0], RF.GetSourceFrequency(rfPins1, RF_TONE_1), tolerance));
  }
  else {
      VERBOSE(RF.SetSource(rfPins1, -20, 2e9, -30, 3e9));
      VERBOSE_CHECK(checkClose(rfPins1, levelsM1D[SITE_2][0], RF.GetSourceLevel(rfPins1, RF_TONE_1), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqsM1D[SITE_2][0], RF.GetSourceFrequency(rfPins1, RF_TONE_1), tolerance));
  }
  if ( siteInfo == 12 ) {
      VERBOSE_CHECK(checkClose(rfPins1, levels2M1D[SITE_1][0], RF.GetSourceLevel(rfPins1, RF_TONE_2), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqs2M1D[SITE_1][0], RF.GetSourceFrequency(rfPins1, RF_TONE_2), tolerance));
  }

  if ( siteInfo == 24 ) {
      VERBOSE(RF.SetSource(rfPins1, -40, 4e9, -40, 4e9, RF_PERFORMANCE_HIGH_SNR));
      VERBOSE_CHECK(checkClose(rfPins1, levelsM1D[SITE_4][0], RF.GetSourceLevel(rfPins1, RF_TONE_1), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqsM1D[SITE_4][0], RF.GetSourceFrequency(rfPins1, RF_TONE_1), tolerance));
  }
  else {
      VERBOSE(RF.SetSource(rfPins1, -10, 1e9, -40, 4e9, RF_PERFORMANCE_HIGH_SNR));
      VERBOSE_CHECK(checkClose(rfPins1, levelsM1D[SITE_1][0], RF.GetSourceLevel(rfPins1, RF_TONE_1), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqsM1D[SITE_1][0], RF.GetSourceFrequency(rfPins1, RF_TONE_1), tolerance));
  }
  if ( siteInfo == 12 ) {
      VERBOSE_CHECK(checkClose(rfPins1, levels2M1D[SITE_2][0], RF.GetSourceLevel(rfPins1, RF_TONE_2), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freqs2M1D[SITE_2][0], RF.GetSourceFrequency(rfPins1, RF_TONE_2), tolerance));
  }

  VERBOSE(RF.DeleteSetup("setup"));

  subTestHeader("Source Split + Measure");

  // Test source and measure in same setup, all this does is test the setup
// for all the pins
  VERBOSE(RF.DefineSetup("srcmsr", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.DefineSetup("srcmsr", rfPins3, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("srcmsr"));
  VERBOSE(RF.SelectSetup("srcmsr"));

  //  VERBOSE_CHECK(checkEqual(setupNum, RF.GetCurrentSetupID(RF_SETUP_SRC)));
  //  VERBOSE_CHECK(checkEqual(setupNum, RF.GetCurrentSetupID(RF_SETUP_MSR)));
  VERBOSE_CHECK(checkEqual("srcmsr", RF.GetCurrentSetup(RF_SETUP_SRC)));
  VERBOSE_CHECK(checkEqual("srcmsr", RF.GetCurrentSetup(RF_SETUP_MSR)));
  // VERBOSE_CHECK(checkEqual(StringS1D("srcmsr"), RF.GetSetups()));  // string compare not supported
  VERBOSE_CHECK(checkEqual(std::set<std::string> {"srcmsr"}, RF.GetSetups()));  // not sure why this works

  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_MEASURE, RF.GetSetupMode(rfPins3)));
  VERBOSE_CHECK(checkEqual(RF_DEFAULT_MODE, RF.GetResourceMode(rfPins3)));

  VERBOSE(RF.DeleteSetup("srcmsr"));

  // Make sure we hit all paths.
  subTestHeader("Paths");

  VERBOSE(RF.DefineSetup("setup", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPins1)));
  VERBOSE_CHECK(checkEqual(RF_GEN_SPLIT, RF.GetResourceMode(rfPins1)));

  // See path table in REDDRAGON_DATA::GetSourcePath(), reddragon_data.cpp.  At 8GHz
  // we can hit all the paths for both performance modes
  // For high linearity: 7db = path1, -20dB = path2, path3 not used, -50dB path4
  // For high snr: 7db = path1, path2 not used, -20dB = path3, -50dB path4
  double levels[] = { 7, -20, -50 };
  int numLevels = sizeof(levels)/sizeof(double);
  double freq = 8.0e9;
  if (is6GHzGen)
      freq = 5.0e9;

  for (int i = 0; i < numLevels; i++) {
      VERBOSE(RF.SetSource(rfPins1, levels[i], freq));  // defaults to high snr
      VERBOSE_CHECK(checkClose(rfPins1, levels[i], RF.GetSourceLevel(rfPins1), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freq, RF.GetSourceFrequency(rfPins1), tolerance));

      VERBOSE(RF.SetSource(rfPins1, levels[i], freq, RF_PERFORMANCE_HIGH_LINEARITY));
      VERBOSE_CHECK(checkClose(rfPins1, levels[i], RF.GetSourceLevel(rfPins1), tolerance));
      VERBOSE_CHECK(checkClose(rfPins1, freq, RF.GetSourceFrequency(rfPins1), tolerance));
  }
  VERBOSE(RF.DeleteSetup("setup"));
}

TEST (SourceNegative)
{
  PrintTestName();

  subTestHeader("Single Tone Errors");
  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE_CHECK(checkEqual(RF_SOURCE_CW, RF.GetSetupMode(rfPin1)));
  VERBOSE_CHECK(checkEqual((siteInfo==24)?RF_GEN_SPLIT:RF_DEFAULT_MODE, RF.GetResourceMode(rfPin1)));

  //invalid level1
  NEGATIVE(RF.SetSource(rfPin1, 30, 1.25e9));
  NEGATIVE(RF.SetSource(rfPin1, -180, 1.25e9));

  //invalid freq1
  NEGATIVE(RF.SetSource(rfPin1, 5, 20e9));
  NEGATIVE(RF.SetSource(rfPin1, 5, -1e9));

  //invalid task
  //try RFNH's SetSource DSA API and generate error
  NEGATIVE(RF.SetSource(rfPins1, 2e9, RF_THRU_THRU, FloatM(0), FloatM(0), FloatM(0)));

  //using unsupported performance
  NEGATIVE(RF.SetSource (rfPins1, 5, 5e9, RF_PERFORMANCE_ENHANCED_SNR));
  
  //getting invalid level range
  NEGATIVE(RF.GetSourceLevelRange(rfPins1, (RFSourceLevelRangeType)3));

  VERBOSE(RF.DeleteSetup("setup"));

  // Two Tone Setup
  if ( siteInfo != 12 ) { // skip in PrintTestName() if not xseries
    std::cout << "  ---- Two Tone Errors ---- " << __LINE__ << " skipping... The test is disabled." << std::endl;
  }
  if ( siteInfo == 12 )  { // single brick 2 sites
      subTestHeader("Two Tone Errors");

      VERBOSE(RF.DefineSetup("setup2tone", rfPins1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
      VERBOSE(RF.ResolveSetup("setup2tone"));
      VERBOSE(RF.SelectSetup("setup2tone"));

      NEGATIVE(RF.SetSourceLevelOffset(rfPins1, ((siteInfo==12)?-6.1:-12.1)));  // +/-12 (One), +/-6 ( SPLIT )
      NEGATIVE(RF.SetSourceLevelOffset(rfPins1, ((siteInfo==12)?6.1:12.1)));

      //using single tone API
      NEGATIVE(RF.SetSource (rfPins1, 5, 5e9));

      //bad two tone parameters
      NEGATIVE(RF.SetSource (rfPins1, 5, 5e9, 1, 11e9));
      NEGATIVE(RF.SetSource (rfPins1, 5, 5e9, 1, -1e9));

      NEGATIVE(RF.SetSource (rfPins1, 5, 5e9, -180, 5e9));

      VERBOSE(RF.DeleteSetup("setup2tone"));
  }

  subTestHeader ("Generator Commands");
  //test bad parameters
  VERBOSE(RF.DefineSetup("setup", rfPins12, RF_SOURCE_MOD, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  NEGATIVE(RF.SendGeneratorCommand(rfPins1, ":PFAST?", RF_TONE_BOTH, RF_SOURCE_EXTERNAL));
  NEGATIVE(RF.ReadGeneratorResponse(rfPins1, RF_TONE_BOTH, RF_SOURCE_INTERNAL));

  VERBOSE(RF.DeleteSetup("setup"));

  subTestHeader ("MaxLevel constraints");

  if ( siteInfo == 12 ) {
      VERBOSE(RF.DefineSetup("setupMaxLevel", rfPins1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
  }
  else if ( siteInfo == 24 ) {
      VERBOSE(RF.DefineSetup("setupMaxLevel", rfPins1, RF_SOURCE_CW, RF_GEN_SPLIT));
  }
  else {
      VERBOSE(RF.DefineSetup("setupMaxLevel", rfPins1, RF_SOURCE_CW));
  }
  VERBOSE(RF.ResolveSetup("setupMaxLevel"));
  VERBOSE(RF.SelectSetup("setupMaxLevel"));

  //test MaxLevel validation, error if any level is greater than MaxLevel, or if MaxLevel is beyond RD source level constraints
  FloatS maxLevel = -1;
  double badLevel = 0;
  double goodLevel = -1;
  //tone 1 error
  NEGATIVE(RF.SetSource(rfPins1, FloatM1D(1, badLevel), FloatM1D(1, 1e9), FloatM1D(1, goodLevel), FloatM1D(1, 1e9), RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));
  //tone 2 error
  NEGATIVE(RF.SetSource(rfPins1, FloatM1D(1, goodLevel), FloatM1D(1, 1e9), FloatM1D(1, badLevel), FloatM1D(1, 1e9), RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));
  //MaxLevel out of bounds
  NEGATIVE(RF.SetSource(rfPins1, FloatM1D(1, goodLevel), FloatM1D(1, 1e9), FloatM1D(1, goodLevel), FloatM1D(1, 1e9), RF_PERFORMANCE_HIGH_LINEARITY, 30));
  NEGATIVE(RF.SetSource(rfPins1, FloatM1D(1, goodLevel), FloatM1D(1, 1e9), FloatM1D(1, goodLevel), FloatM1D(1, 1e9), RF_PERFORMANCE_HIGH_LINEARITY, -130));

  VERBOSE(RF.DeleteSetup("setupMaxLevel"));

  VERBOSE(RF.DefineSetup("SetupNoiseSource", rfPins12, RF_SOURCE_NOISE));
  VERBOSE(RF.ResolveSetup("SetupNoiseSource"));
  VERBOSE(RF.SelectSetup("SetupNoiseSource"));
  NEGATIVE(RF.SetSource(rfPin1, -1.2, 6e9, -1.2, 6e9));  // No generators are part of the setup
  NEGATIVE(RF.SetSource(rfPins12, -1.2, 6e9, -1.2, 6e9));  // No generators are part of the setup
  VERBOSE(RF.DeleteSetup("SetupNoiseSource"));
}

TEST(SourceNoise)
{
  PrintTestName();

  // noise setup
  subTestHeader("Source Noise");
  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("src"));
  VERBOSE(RF.SelectSetup("src"));
  VERBOSE(RF.SetSource(rfPin1, -10.0, 1.25e9));
  VERBOSE_CHECK(checkEqual(RF_NOISE_OFF, RF.GetNoiseSource(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceNoiseConnectState(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_ON, RF.GetSourceConnectState(rfPin1)));
  VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_NOISE));
  VERBOSE(RF.ResolveSetup("src"));
  VERBOSE(RF.SelectSetup("src"));
  VERBOSE(RF.SetSourceNoise(rfPin1, 125e6));
  //TODO VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPin1)));
  VERBOSE_CHECK(checkEqual(RF_NOISE_OFF, RF.GetNoiseSource(rfPin1)));
  //TODO VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceConnectState(rfPin1)));
  VERBOSE(RF.SetNoiseSource(rfPin1, RF_NOISE_ON));
  VERBOSE_CHECK(checkEqual(RF_NOISE_ON, RF.GetNoiseSource(rfPin1)));
  //TODO VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPin1)));
  VERBOSE(RF.SetNoiseSource(rfPin1, RF_NOISE_OFF));
  VERBOSE_CHECK(checkEqual(RF_NOISE_OFF, RF.GetNoiseSource(rfPin1)));
  //TODO VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPin1)));
  VERBOSE(RF.SetNoiseSource(rfPin1, RF_NOISE_ON));
  VERBOSE_CHECK(checkEqual(RF_NOISE_ON, RF.GetNoiseSource(rfPin1)));
  //TODO VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPin1)));
  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_CW));
  VERBOSE(RF.ResolveSetup("src"));
  VERBOSE(RF.SelectSetup("src"));
  VERBOSE(RF.SetSource(rfPin1, -10.0, 1.25e9));
  VERBOSE_CHECK(checkEqual(RF_NOISE_OFF, RF.GetNoiseSource(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceNoiseConnectState(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_ON, RF.GetSourceConnectState(rfPin1)));

  VERBOSE(RF.DeleteSetup("src"));
}

TEST(NegativeSourceModulationWithoutSourceSetup)
{
  PrintTestName();

  VERBOSE(RF.DefineSetup("setup", rfPins1, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  subTestHeader("EnableModulation, DisableModulation");
  NEGATIVE(RF.EnableModulation(rfPins1)); // No setup currently selected
  NEGATIVE(RF.DisableModulation(rfPins1)); // No setup currently selected
  //RF.GetModulationState() never returns error

  subTestHeader("ConnectAWG, DisconnectAWG, GetAWGConnectState");
  NEGATIVE(RF.ConnectAWG(rfPin1, RF_MODULATION_I)); // only depends on pins: No setup currently selected
  NEGATIVE(RF.DisconnectAWG(rfPin1)); // only depends on pins: No setup currently selected
  NEGATIVE(RF.GetAWGConnectState(rfPin1, RF_MODULATION_I)); // only depends on pins: No setup currently selected & attempt to index into UTL_VOID

  subTestHeader("DefineWaveform");
  NEGATIVE(RF.DefineWaveform("NoSetup", rfPin1, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: No setup currently selected
  NEGATIVE(RF.DefineWaveform("NoSetup", rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: No setup currently selected

  subTestHeader("DefineComplexWaveform");
  NEGATIVE(RF.DefineComplexWaveform("NoSetup", rfPin1, FloatM(UTL_VOID), UTL_VOID, UTL_VOID)); // only depends on pins: No setup currently selected

  subTestHeader("DefineSineWaveform");
  NEGATIVE(RF.DefineSineWaveform("NoSetup", rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: No setup currently selected
  NEGATIVE(RF.DefineSineWaveform("NoSetup", rfPin1, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: No setup currently selected

  subTestHeader("DeleteWaveform");
  NEGATIVE(RF.DeleteWaveform(UTL_VOID)); // 2 tones: 2 No setup currently selected

  subTestHeader("SelectWaveform");
  NEGATIVE(RF.SelectWaveform("NoSetup", rfPin1, UTL_VOID)); // only depends on pins: No setup currently selected
  NEGATIVE(RF.SelectWaveform("NoSetup", rfPin1, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: No setup currently selected

  subTestHeader("SetSourceAlcMode GetSourceAlcMode");
  NEGATIVE(RF.SetSourceAlcMode(rfPin1, UTL_VOID)); // Valid source pin not found
  NEGATIVE(RF.GetSourceAlcMode(rfPin1)); // Valid source pin not found & attempt to index into UTL_VOID

  VERBOSE(RF.DeleteSetup("setup"));

  subTestHeader("SetWaveformFilterFrequency GetWaveformFilterFrequency");
  NEGATIVE(RF.SetWaveformFilterFrequency(UTL_VOID, UTL_VOID, UTL_VOID)); // 2 tones: 2 No setup currently selected
  NEGATIVE(RF.GetWaveformFilterFrequency(UTL_VOID, UTL_VOID)); // Waveform not found

  subTestHeader("SetWaveformSampleRate GetWaveformSampleRate");
  NEGATIVE(RF.SetWaveformSampleRate(UTL_VOID, UTL_VOID, UTL_VOID)); // 2 tones: 2 No setup currently selected
  NEGATIVE(RF.GetWaveformSampleRate(UTL_VOID, UTL_VOID)); // Waveform not found

  subTestHeader("StartAWG StopAWG");
  NEGATIVE(RF.StartAWG(rfPin1, UTL_VOID)); // only depends on pins: No setup currently selected
  NEGATIVE(RF.StopAWG(rfPin1, UTL_VOID)); // only depends on pins: No setup currently selected
}

TEST(NegativeSourceModulationWithSourceSetup)
{
  PrintTestName();

  RF_SETUP_MODE const setupModes1[] {RF_AWG_RESERVED, RF_DIG_RESERVED, RF_SOURCE_CW, /*RF_SOURCE_MOD, RF_SOURCE_2TONE, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD,*/ RF_SOURCE_NOISE, RF_MEASURE, RF_MEASURE_LOG_AMP, RF_MEASURE_VECTOR, RF_MEASURE_SWEPT, RF_MEASURE_EXTENDED};

  RF_SETUP_MODE const setupModes2[] {RF_AWG_RESERVED, RF_DIG_RESERVED, /*RF_SOURCE_CW, RF_SOURCE_MOD, RF_SOURCE_2TONE, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD,*/ RF_SOURCE_NOISE, RF_MEASURE, RF_MEASURE_LOG_AMP, /*RF_MEASURE_VECTOR, RF_MEASURE_SWEPT,*/ RF_MEASURE_EXTENDED};

  subTestHeader("EnableModulation, DisableModulation");
  //for (auto const &setupMode : setupModes)
  if ( siteInfo == 24 ) {
      for (auto const &setupMode : setupModes2)
        if (!isSourceModulation(setupMode)) {
          if (verboseLevel() >= 3)
            std::cout << "    setupMode," << rfSetupModeName(setupMode) << std::endl;
          VERBOSE(RF.DefineSetup("setup", rfPin2, setupMode));
          VERBOSE(RF.ResolveSetup("setup"));
          VERBOSE(RF.SelectSetup("setup"));
          NEGATIVE(RF.EnableModulation(rfPin2)); // no source: No setup currently selected; with source: Pin not set for modulation
          NEGATIVE(RF.DisableModulation(rfPin2)); // no source: No setup currently selected; with source: Pin not set for modulation
          VERBOSE(RF.DeleteSetup("setup"));
        }
      for (auto const &setupMode : setupModes2)
        if (isSourceModulation(setupMode)) {
          if (verboseLevel() >= 3)
            std::cout << "    setupMode," << rfSetupModeName(setupMode) << std::endl;
          VERBOSE(RF.DefineSetup("setup", rfPin1, setupMode));
          VERBOSE(RF.ResolveSetup("setup"));
          VERBOSE(RF.SelectSetup("setup"));
          NEGATIVE(RF.EnableModulation(rfPin3)); // Pins not found in current setup
          NEGATIVE(RF.DisableModulation(rfPin3)); // Pins not found in current setup
          VERBOSE(RF.DeleteSetup("setup"));
        }
  }
  else {
      for (auto const &setupMode : setupModes1)
        if (!isSourceModulation(setupMode)) {
          if (verboseLevel() >= 3)
            std::cout << "    setupMode," << rfSetupModeName(setupMode) << std::endl;
          VERBOSE(RF.DefineSetup("setup", rfPin2, setupMode));
          VERBOSE(RF.ResolveSetup("setup"));
          VERBOSE(RF.SelectSetup("setup"));
          NEGATIVE(RF.EnableModulation(rfPin2)); // no source: No setup currently selected; with source: Pin not set for modulation
          NEGATIVE(RF.DisableModulation(rfPin2)); // no source: No setup currently selected; with source: Pin not set for modulation
          VERBOSE(RF.DeleteSetup("setup"));
        }
      for (auto const &setupMode : setupModes1)
        if (isSourceModulation(setupMode)) {
          if (verboseLevel() >= 3)
            std::cout << "    setupMode," << rfSetupModeName(setupMode) << std::endl;
          VERBOSE(RF.DefineSetup("setup", rfPin1, setupMode));
          VERBOSE(RF.ResolveSetup("setup"));
          VERBOSE(RF.SelectSetup("setup"));
          NEGATIVE(RF.EnableModulation(rfPin3)); // Pins not found in current setup
          NEGATIVE(RF.DisableModulation(rfPin3)); // Pins not found in current setup
          VERBOSE(RF.DeleteSetup("setup"));
        }
  }

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  subTestHeader("ConnectAWG, DisconnectAWG, GetAWGConnectState");
  NEGATIVE(RF.ConnectAWG(rfPin3, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.DisconnectAWG(rfPin3, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.GetAWGConnectState(rfPin3, UTL_VOID)); // only depends on pins: Pins not found in current setup & attempt to index into UTL_VOID

  subTestHeader("DefineWaveform");
  NEGATIVE(RF.DefineWaveform("PinsNotSetup", rfPin3, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.DefineWaveform("PinsNotSetup", rfPin3, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup
  //NEGATIVE(RF.DefineWaveform(const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone));
  //NEGATIVE(RF.DefineWaveform(const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFSamplingModeS& SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone));
  // TODO test UTL_VOID of each param

  subTestHeader("DefineComplexWaveform");
  NEGATIVE(RF.DefineComplexWaveform("PinsNotSetup", rfPin3, FloatM(UTL_VOID), UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup
  //NEGATIVE(DefineComplexWaveform(const StringS& Wave, const PinML& Pins, const FloatM& SampleRate, const FloatM& FilterFrequency, const RFModulationModeS& ModulationMode, const RFToneS& Tone));
  // TODO test UTL_VOID of each param

  subTestHeader("DefineSineWaveform");
  NEGATIVE(RF.DefineSineWaveform("PinsNotSetup", rfPin3, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.DefineSineWaveform("PinsNotSetup", rfPin3, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup
  //NEGATIVE(RF.DefineSineWaveform(const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFModulationModeS& ModulationMode, const RFToneS& Tone));
  //NEGATIVE(RF.DefineSineWaveform(const StringS& Wave, const PinML& Pins, const FloatM& FilterFrequency, const FloatM& Frequency, const FloatM& Phase, const RFSamplingModeS SamplingMode, const RFModulationModeS& ModulationMode, const RFToneS& Tone));

  //RF.GetWaveforms(UTL_VOID)); // no errors

  subTestHeader("LoadWaveform");
  //NEGATIVE(RF.LoadWaveform(const StringS& Wave, const RFToneS& Tone));
  //NEGATIVE(RF.LoadWaveform(const StringS& Wave, const BoolS& Scaling, const RFToneS& Tone));
  // Pins not found in current setup
  // DefineWaveform, DefineComplexWaveform
  // LoadWaveform(no Data) // No data passed for an arbitrary waveform
  // DefineSineWaveform
  // LoadWaveform(Data) // Passing data for an arbitrary waveform
  // Waveform for I modulation not found
  // Waveform for Q modulation not found

  subTestHeader("SelectWaveform");
  NEGATIVE(RF.SelectWaveform("PinsNotSetup", rfPin3, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.SelectWaveform("PinsNotSetup", rfPin3, UTL_VOID, UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup
  //TODO exception not seen NEGATIVE(RF.SelectWaveform("WaveNotDefined", rfPin1, RF_MODULATION_I)); // depends on name, mod, tone: Waveform not found
  //TODO exception not seen NEGATIVE(RF.SelectWaveform("WaveNotDefined", rfPin1, UTL_VOID, UTL_VOID, RF_MODULATION_I)); // depends on name, mod, tone: Waveform not found

  subTestHeader("SetAWGCommonModeOffset GetAWGCommonModeOffset");
  NEGATIVE(RF.SetAWGCommonModeOffset(rfPin3, FloatM(UTL_VOID), UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.GetAWGCommonModeOffset(rfPin3, UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup & attempt to index into UTL_VOID
  NEGATIVE(RF.SetAWGCommonModeOffset(rfPin1, FloatM(UTL_VOID), UTL_VOID)); // offset=UTL_VOID: Inconsistent pin and data sizes
  NEGATIVE(RF.GetAWGCommonModeOffset(rfPin1, UTL_VOID, UTL_VOID)); // TODO no error, why?
  NEGATIVE(RF.SetAWGCommonModeOffset(rfPin1, -2.5-1e-10, RF_MODULATION_I)); // Value out of range
  NEGATIVE(RF.SetAWGCommonModeOffset(rfPin1,  2.5+1e-10, RF_MODULATION_I)); // Value out of range
  // TODO negative no awg pins

  subTestHeader("SetAWGGain GetAWGGain");
  NEGATIVE(RF.SetAWGGain(rfPin3, FloatM(UTL_VOID), DSP_ANALOG_GAIN, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.SetAWGGain(rfPin1, FloatM(UTL_VOID), DSP_ANALOG_GAIN, UTL_VOID)); // offset=UTL_VOID: Inconsistent pin and data sizes
  NEGATIVE(RF.GetAWGGain(rfPin1, DSP_ANALOG_GAIN, UTL_VOID)); // TODO no error, why? Inconsistent pin and data sizes
  NEGATIVE(RF.SetAWGGain(rfPin1, FloatM(UTL_VOID), DSP_AUTO_GAIN, RF_MODULATION_I)); // Invalid DSP Gain Type
  NEGATIVE(RF.SetAWGGain(rfPin1, 0.15625-1e-10, DSP_ANALOG_GAIN, RF_MODULATION_I)); // Value out of range
  NEGATIVE(RF.SetAWGGain(rfPin1, 1.0    +1e-10, DSP_ANALOG_GAIN, RF_MODULATION_I)); // Value out of range
  VERBOSE(RF.GetAWGGain(rfPin1, DSP_AUTO_GAIN, RF_MODULATION_I)); // noop

  subTestHeader("SetAWGStaticDCOnStop");
  // TODO negative no awg pins
  NEGATIVE(RF.SetAWGStaticDCOnStop(rfPin3, UTL_VOID, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.SetAWGStaticDCOnStop(rfPin1, UTL_VOID, RF_MODULATION_I)); // dcValue=UTL_VOID: Inconsistent pin and data sizes
  NEGATIVE(RF.SetAWGStaticDCOnStop(rfPin1, -1.0-1e-10, RF_MODULATION_I)); // Value out of range
  NEGATIVE(RF.SetAWGStaticDCOnStop(rfPin1,  1.0+1e-10, RF_MODULATION_I)); // Value out of range

  subTestHeader("SetWaveformFilterFrequency GetWaveformFilterFrequency");
  NEGATIVE(RF.SetWaveformFilterFrequency("NoWave", UTL_VOID, RF_MODULATION_I)); // FilterFrequency cannot be set - Waveform/Sequence not found
  NEGATIVE(RF.GetWaveformFilterFrequency("NoWave", UTL_VOID)); // Waveform not found
  NEGATIVE(RF.GetWaveformFilterFrequency("NoWave", UTL_VOID, RF_TONE_BOTH)); // RF_TONE_BOTH is invalid - only RF_TONE_1 or RF_TONE_2 is supported
  NEGATIVE(RF.GetWaveformFilterFrequency("NoWave", RF_MODULATION_I_Q)); // RF_MODULATION_I_Q is invalid - only RF_MODULATION_I or RF_MODULATION_Q is supported
  VERBOSE(RF.DefineWaveform("waveIQ", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  NEGATIVE(RF.GetWaveformFilterFrequency("waveIQ", RF_MODULATION_I, RF_TONE_2)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveIQ"));
  VERBOSE(RF.DefineWaveform("waveI", rfPin1, 100e6, 20e6, RF_MODULATION_I));
  NEGATIVE(RF.GetWaveformFilterFrequency("waveI", RF_MODULATION_Q)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveI"));
  VERBOSE(RF.DefineWaveform("waveQ", rfPin1, 100e6, 20e6, RF_MODULATION_Q));
  NEGATIVE(RF.GetWaveformFilterFrequency("waveQ", RF_MODULATION_I)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveQ"));
  // TODO negative out of range with validation at prepare

  subTestHeader("SetWaveformLoopCount GetWaveformLoopCount");
  // TODO no exception thrown on all these calls, why?
  NEGATIVE(RF.GetWaveformLoopCount("NoWave", UTL_VOID)); // Waveform not found
  NEGATIVE(RF.GetWaveformLoopCount("NoWave", UTL_VOID, RF_TONE_BOTH)); // RF_TONE_BOTH is invalid - only RF_TONE_1 or RF_TONE_2 is supported
  NEGATIVE(RF.GetWaveformLoopCount("NoWave", RF_MODULATION_I_Q)); // RF_MODULATION_I_Q is invalid - only RF_MODULATION_I or RF_MODULATION_Q is supported
  VERBOSE(RF.DefineWaveform("waveIQ", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  NEGATIVE(RF.GetWaveformLoopCount("waveIQ", RF_MODULATION_I, RF_TONE_2)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveIQ"));
  VERBOSE(RF.DefineWaveform("waveI", rfPin1, 100e6, 20e6, RF_MODULATION_I));
  NEGATIVE(RF.GetWaveformLoopCount("waveI", RF_MODULATION_Q)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveI"));
  VERBOSE(RF.DefineWaveform("waveQ", rfPin1, 100e6, 20e6, RF_MODULATION_Q));
  NEGATIVE(RF.GetWaveformLoopCount("waveQ", RF_MODULATION_I)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveQ"));
  // TODO negative out of range with validation at prepare

  subTestHeader("SetWaveformSampleRate GetWaveformSampleRate");
  NEGATIVE(RF.SetWaveformSampleRate("NoWave", UTL_VOID, RF_MODULATION_I)); // SampleRate cannot be set - Waveform/Sequence not found
  NEGATIVE(RF.GetWaveformSampleRate("NoWave", UTL_VOID)); // Waveform not found
  NEGATIVE(RF.GetWaveformSampleRate("NoWave", UTL_VOID, RF_TONE_BOTH)); // RF_TONE_BOTH is invalid - only RF_TONE_1 or RF_TONE_2 is supported
  NEGATIVE(RF.GetWaveformSampleRate("NoWave", RF_MODULATION_I_Q)); // RF_MODULATION_I_Q is invalid - only RF_MODULATION_I or RF_MODULATION_Q is supported
  VERBOSE(RF.DefineWaveform("waveIQ", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  NEGATIVE(RF.SetWaveformSampleRate("waveIQ", 1144.41-1e-10, RF_MODULATION_I_Q)); // 2 Value out of range
  NEGATIVE(RF.SetWaveformSampleRate("waveIQ", 250.0e6+1e-7 , RF_MODULATION_I_Q)); // 2 Value out of range
  NEGATIVE(RF.GetWaveformSampleRate("waveIQ", RF_MODULATION_I, RF_TONE_2)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveIQ"));
  VERBOSE(RF.DefineWaveform("waveI", rfPin1, 100e6, 20e6, RF_MODULATION_I));
  NEGATIVE(RF.GetWaveformSampleRate("waveI", RF_MODULATION_Q)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveI"));
  VERBOSE(RF.DefineWaveform("waveQ", rfPin1, 100e6, 20e6, RF_MODULATION_Q));
  NEGATIVE(RF.GetWaveformSampleRate("waveQ", RF_MODULATION_I)); // Waveform not found
  VERBOSE(RF.DeleteWaveform("waveQ"));

  subTestHeader("SetWaveformPAPR GetWaveformPAPR");
  NEGATIVE(RF.SetWaveformPAPR("NoWave", UTL_VOID)); // Waveform or Sequence not defined
  NEGATIVE(RF.GetWaveformPAPR("NoWave")); // Waveform or Sequence not defined
  VERBOSE(RF.DefineSineWaveform("waveIQ", rfPin1, 20e6, 100e6, 0.0, RF_MODULATION_I_Q));
  NEGATIVE(RF.SetWaveformPAPR("waveIQ", UTL_VOID)); // Value out of range
  NEGATIVE(RF.SetWaveformPAPR("waveIQ",     -1e-10)); // Value out of range
  NEGATIVE(RF.SetWaveformPAPR("waveIQ", 30.0+1e-10)); // Value out of range
  VERBOSE(RF.DeleteWaveform("waveIQ"));
  VERBOSE(RF.DefineSequence("sequenceIQ", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  NEGATIVE(RF.SetWaveformPAPR("sequenceIQ", UTL_VOID)); // Value out of range
  NEGATIVE(RF.SetWaveformPAPR("sequenceIQ",     -1e-10)); // Value out of range
  NEGATIVE(RF.SetWaveformPAPR("sequenceIQ", 30.0+1e-10)); // Value out of range
  VERBOSE(RF.DeleteSequence("sequenceIQ"));

  subTestHeader("SetSourceAlcMode GetSourceAlcMode");
  NEGATIVE(RF.SetSourceAlcMode(rfPin1, UTL_VOID)); // Inconsistent pin and data sizes
  NEGATIVE(RF.SetSourceAlcMode(rfPin1, static_cast<RF_ALC_MODE>(-1))); // out of range
  NEGATIVE(RF.GetSourceAlcMode(rfPin1, RF_TONE_BOTH)); // Tone is invalid - only RF_TONE_1 or RF_TONE_2 is supported & attempt to index into UTL_VOID

  subTestHeader("StartAWG StopAWG");
  NEGATIVE(RF.StartAWG(rfPin3, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.StopAWG(rfPin3, UTL_VOID)); // only depends on pins: Pins not found in current setup
  NEGATIVE(RF.StartAWG(rfPin1, UTL_VOID)); // Waveform(s) not Prepared
  // TODO more test when prepared
  //NEGATIVE(RF.StartAWG(rfPin1, UTL_VOID)); // Inconsistent pin and data sizes
  //NEGATIVE(RF.StopAWG(rfPin1, UTL_VOID)); // Inconsistent pin and data sizes

  VERBOSE(RF.DeleteSetup("setup"));
}

TEST(SourceModulation)
{
  PrintTestName();

  RF_SETUP_MODE const setupModes1[] {RF_AWG_RESERVED, RF_DIG_RESERVED, RF_SOURCE_CW, RF_SOURCE_MOD, /*RF_SOURCE_2TONE, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD,*/ RF_SOURCE_NOISE, RF_MEASURE, RF_MEASURE_LOG_AMP, RF_MEASURE_VECTOR, RF_MEASURE_SWEPT, RF_MEASURE_EXTENDED};

  RF_SETUP_MODE const setupModes2[] {RF_AWG_RESERVED, RF_DIG_RESERVED, RF_SOURCE_CW, /*RF_SOURCE_MOD, RF_SOURCE_2TONE, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD,*/ RF_SOURCE_NOISE, RF_MEASURE, RF_MEASURE_LOG_AMP, RF_MEASURE_VECTOR, /*RF_MEASURE_SWEPT,*/ RF_MEASURE_EXTENDED};
  subTestHeader("EnableModulation, DisableModulation, GetModulationState");

  if ( siteInfo == 24 ) {
      for (auto const &setupMode : setupModes2)
        if (isSourceModulation(setupMode)) {
          if (verboseLevel() >= 3)
            std::cout << "    setupMode," << rfSetupModeName(setupMode) << std::endl;
          VERBOSE(RF.DefineSetup("setup", rfPin1, setupMode));
          VERBOSE(RF.ResolveSetup("setup"));
          VERBOSE(RF.SelectSetup("setup"));
          VERBOSE(RF.EnableModulation(rfPin1));
          VERBOSE_CHECK(checkEqual(rfPin1, true, RF.GetModulationState(rfPin1)));
          VERBOSE_CHECK(checkEqual(rfPins1234-rfPin1-rfPin3, false, RF.GetModulationState(rfPins1234-rfPin1-rfPin3)));
          VERBOSE(RF.DisableModulation(rfPin1));

          VERBOSE(RF.DeleteSetup("setup"));
        }
  }
  else {  // 12, 22
      for (auto const &setupMode : setupModes1)
        if (isSourceModulation(setupMode)) {
          if (verboseLevel() >= 3)
            std::cout << "    setupMode," << rfSetupModeName(setupMode) << std::endl;
          VERBOSE(RF.DefineSetup("setup", rfPin1, setupMode));
          VERBOSE(RF.ResolveSetup("setup"));
          VERBOSE(RF.SelectSetup("setup"));

          VERBOSE(RF.EnableModulation(rfPin1));
          VERBOSE_CHECK(checkEqual(rfPin1, true, RF.GetModulationState(rfPin1)));
          if ( siteInfo == 12 ) 
              VERBOSE_CHECK(checkEqual(rfPins1234-rfPin1, false, RF.GetModulationState(rfPins1234-rfPin1)));
          else
              VERBOSE_CHECK(checkEqual(rfPins1234-rfPin1-rfPin3, false, RF.GetModulationState(rfPins1234-rfPin1-rfPin3)));
          VERBOSE(RF.DisableModulation(rfPin1));

          VERBOSE(RF.DeleteSetup("setup"));
        }
  }


  // modulation setup
  RF_SETUP_MODE const setupMode(RF_SOURCE_MOD);
  VERBOSE(RF.DefineSetup("setup", rfPins12, setupMode, RF_GEN_SPLIT));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  if (verboseLevel() >= 5)
    UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
  VERBOSE_CHECK(checkEqual(setupMode, RF.GetSetupMode(rfPins12)));
  VERBOSE(RF.SetSource(rfPins12, -1.2, 1.25e9));


  subTestHeader("ConnectAWG, DisconnectAWG, GetAWGConnectState");
  struct ConnectAWGParams {
    PinML pins;
    RFModulationModeS modulation;
    RFToneS tone;
    PinML pinsOther;
  };
  std::list<ConnectAWGParams> const connectAWGParams = {
    { rfPin1, RF_MODULATION_I  , RF_TONE_1   , rfPin2},
    { rfPin1, RF_MODULATION_I  , RF_TONE_2   , rfPin2},
    { rfPin1, RF_MODULATION_I  , RF_TONE_BOTH, rfPin2},
    { rfPin1, RF_MODULATION_Q  , RF_TONE_1   , rfPin2},
    { rfPin1, RF_MODULATION_Q  , RF_TONE_2   , rfPin2},
    { rfPin1, RF_MODULATION_Q  , RF_TONE_BOTH, rfPin2},
    { rfPin1, RF_MODULATION_I_Q, RF_TONE_1   , rfPin2},
    { rfPin1, RF_MODULATION_I_Q, RF_TONE_2   , rfPin2},
    { rfPin1, RF_MODULATION_I_Q, RF_TONE_BOTH, rfPin2},
    { rfPin1, RF_MODULATION_I  , UTL_VOID    , rfPin2},
    { rfPin1, RF_MODULATION_Q  , UTL_VOID    , rfPin2},
    { rfPin1, RF_MODULATION_I_Q, UTL_VOID    , rfPin2},
    { rfPin1, UTL_VOID         , RF_TONE_1   , rfPin2},
    { rfPin1, UTL_VOID         , RF_TONE_2   , rfPin2},
    { rfPin1, UTL_VOID         , RF_TONE_BOTH, rfPin2},
    { rfPin1, UTL_VOID         , UTL_VOID    , rfPin2},
  };
  for (auto const &params : connectAWGParams) {
    if (verboseLevel() >= 3)
      std::cout << "    pins," << params.pins << ", modulation," << params.modulation << ", tone," << params.tone << ", pinsOther," << params.pinsOther << std::endl;
    if (RF_TONE_BOTH == params.tone)
      VERBOSE(RF.ConnectAWG(params.pins, params.modulation));
    else
      VERBOSE(RF.ConnectAWG(params.pins, params.modulation, params.tone));

    bool isTest(true);
    RFModulationModeS modulation(params.modulation);
    do {
      if (RF_MODULATION_I_Q == modulation)
        modulation = RF_MODULATION_I;
      else
        isTest = false;

      RFModulationModeS const modulationOther(getModulationOther(modulation));

      if (RF_TONE_2 != params.tone) { // RF_TONE_1 || RF_TONE_BOTH
        VERBOSE_CHECK(checkEqual(params.pins, CONNECT_ON , RF.GetAWGConnectState(params.pins, modulation)));
        VERBOSE_CHECK(checkEqual(params.pins, (RF_MODULATION_I_Q == params.modulation) ? CONNECT_ON : CONNECT_OFF, RF.GetAWGConnectState(params.pins, modulationOther)));
        if (isSource2Tones(setupMode))
          VERBOSE_CHECK(checkEqual(params.pins, (RF_TONE_BOTH == params.tone) ? CONNECT_ON : CONNECT_OFF, RF.GetAWGConnectState(params.pins, modulation, RF_TONE_2)));
      }
      if (isSource2Tones(setupMode) && RF_TONE_1 != params.tone) { // RF_TONE_2 || RF_TONE_BOTH
        VERBOSE_CHECK(checkEqual(params.pins, CONNECT_ON , RF.GetAWGConnectState(params.pins, modulation, RF_TONE_2)));
        VERBOSE_CHECK(checkEqual(params.pins, (RF_MODULATION_I_Q == params.modulation) ? CONNECT_ON : CONNECT_OFF, RF.GetAWGConnectState(params.pins, modulationOther, RF_TONE_2)));
        VERBOSE_CHECK(checkEqual(params.pins, (RF_TONE_BOTH == params.tone) ? CONNECT_ON : CONNECT_OFF, RF.GetAWGConnectState(params.pins, modulation, RF_TONE_1)));
      }
      if ( params.tone == RF_TONE_2 ) {
          VERBOSE_CHECK(checkEqual(params.pinsOther, CONNECT_OFF, RF.GetAWGConnectState(params.pinsOther, modulation)));
          VERBOSE_CHECK(checkEqual(params.pinsOther, CONNECT_OFF, RF.GetAWGConnectState(params.pinsOther, modulationOther)));
      }

      if (isTest)
        modulation = RF_MODULATION_Q;
    } while (isTest);

    if (RF_TONE_BOTH == params.tone)
      if (RF_MODULATION_I_Q == params.modulation)
        VERBOSE(RF.DisconnectAWG(params.pins));
      else
        VERBOSE(RF.DisconnectAWG(params.pins, params.modulation));
    else
      VERBOSE(RF.DisconnectAWG(params.pins, params.modulation, params.tone));
    PinML pinsAll(params.pins + params.pinsOther);
    VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, RF.GetAWGConnectState(pinsAll, RF_MODULATION_I)));
    VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, RF.GetAWGConnectState(pinsAll, RF_MODULATION_Q)));
    if (isSource2Tones(setupMode)) {
      VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, RF.GetAWGConnectState(pinsAll, RF_MODULATION_I, RF_TONE_2)));
      VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, RF.GetAWGConnectState(pinsAll, RF_MODULATION_Q, RF_TONE_2)));
    }
  }

  subTestHeader("DefineWaveform LoadWaveform");
  FloatM1D data(8);
  double  srate(1144.41),  srateStep(250.0e6/26.0); // step = diff / (3samp * 3tones * 3mod - 1) to test at limits
  double filter(   0.0 ), filterStep(DBL_MAX/26.0); // step = diff / (3samp * 3tones * 3mod - 1) to test at limits
  RF_SAMPLING_MODE const samplings[] {RF_SAMPLING_AUTO, RF_MINIMUM_INTERPOLATION, RF_ZERO_ORDER_HOLD};
  for (auto const &tone : tones)
    for (auto modulation : modulations)
      for (auto const &sampling : samplings) {
        std::ostringstream stm;
        stm << "wave_T" << tone << "_M" << modulation << "_S" << sampling << "_R" << srate << "_F" << filter;
        StringS const wave(stm.str().c_str());
        if (verboseLevel() >= 3)
          std::cout << "\n    wave," << wave << std::endl;
        if (RF_TONE_BOTH == tone) {
          if (RF_SAMPLING_AUTO == sampling)
            VERBOSE(RF.DefineWaveform(wave, rfPin1, srate, filter, modulation));
          else
            VERBOSE(RF.DefineWaveform(wave, rfPin1, srate, filter, sampling, modulation));
        }
        else {
          if (RF_SAMPLING_AUTO == sampling)
            VERBOSE(RF.DefineWaveform(wave, rfPin1, srate, filter, modulation, tone));
          else
            VERBOSE(RF.DefineWaveform(wave, rfPin1, srate, filter, sampling, modulation, tone));
        }
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, tone)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, tone, true)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, tone, false)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, true, tone)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, true, tone, true)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, true, tone, false)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, false, tone)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, false, tone, true)); // updates points cache
        VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, false, tone, false)); // updates points cache
        VERBOSE(RF.SelectWaveform(wave, rfPin1, modulation, tone));
        VERBOSE(RF.Prepare()); // updates sampling mode cache

        if (!isSource2Tones(setupMode) && RF_TONE_2 == tone)
          CHECK_EQUAL(UTL_VOID, RF.GetWaveforms(rfPin1));
        else
          VERBOSE_CHECK(checkEqual(std::set<std::string> {stm.str().c_str()}, RF.GetWaveforms(rfPin1)));

        for (RStringS1DIter wtr(RF.GetWaveforms(rfPin1).Begin()); !wtr.End(); ++wtr) {
          StringS const &wave(*wtr);
          if (RF_TONE_2 != tone) // RF_TONE_1 || RF_TONE_BOTH
            VERBOSE_CHECK(checkEqual(modulation, RF.GetWaveformModulationMode(wave)));
          if (isSource2Tones(setupMode) && RF_TONE_1 != tone) // RF_TONE_2 || RF_TONE_BOTH
            VERBOSE_CHECK(checkEqual(modulation, RF.GetWaveformModulationMode(wave, RF_TONE_2)));

          bool isTest(true);
          do {
            if (RF_MODULATION_I_Q == modulation)
              modulation = RF_MODULATION_I;
            else
              isTest = false;

            if (RF_TONE_2 != tone) { // RF_TONE_1 || RF_TONE_BOTH
              VERBOSE_CHECK(checkClose(srate, RF.GetWaveformSampleRate(wave, modulation), tolerance));
              VERBOSE_CHECK(checkClose(filter, RF.GetWaveformFilterFrequency(wave, modulation), 1e-6));
              VERBOSE_CHECK(checkClose(1.0, RF.GetWaveformMaxVoltage(wave, modulation), tolerance));
              VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount(wave, modulation)));
              VERBOSE_CHECK(checkEqual(rfPin1, sampling, RF.GetAWGSamplingMode(rfPin1, modulation)));
            }
            if (isSource2Tones(setupMode) && RF_TONE_1 != tone) { // RF_TONE_2 || RF_TONE_BOTH
              VERBOSE_CHECK(checkClose(srate, RF.GetWaveformSampleRate(wave, modulation, RF_TONE_2), tolerance));
              VERBOSE_CHECK(checkClose(filter, RF.GetWaveformFilterFrequency(wave, modulation, RF_TONE_2), 1e-6));
              VERBOSE_CHECK(checkClose(1.0, RF.GetWaveformMaxVoltage(wave, modulation, RF_TONE_2), tolerance));
              VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount(wave, modulation, RF_TONE_2)));
              VERBOSE_CHECK(checkEqual(rfPin1, sampling, RF.GetAWGSamplingMode(rfPin1, modulation, RF_TONE_2)));
            }

            if (isTest)
              modulation = RF_MODULATION_Q;
          } while (isTest);
          // TODO more test when prepared
          VERBOSE(RF.DeleteWaveform(wave));
        }
        srate += srateStep;
        if (srate > 250e6)
          srate = 250e6;
        filter += filterStep;
      }

  subTestHeader("DefineComplexWaveform LoadWaveform");
  srate  = 1144.41;  srateStep = 125.0e6/8.0; // step = diff / (3tones * 3mod - 1) to test at limits
  filter =    0.0 ; filterStep = DBL_MAX/8.0; // step = diff / (3tones * 3mod - 1) to test at limits
  for (auto const &tone : tones)
    for (auto modulation : modulations) {
      std::ostringstream stm;
      stm << "waveComplex_T" << tone << "_M" << modulation << "_R" << srate << "_F" << filter;
      StringS const wave(stm.str().c_str());
      if (verboseLevel() >= 3)
        std::cout << "\n    wave," << wave << std::endl;
      if (RF_TONE_BOTH == tone)
        VERBOSE(RF.DefineComplexWaveform(wave, rfPin1, srate, filter, modulation));
      else
        VERBOSE(RF.DefineComplexWaveform(wave, rfPin1, srate, filter, modulation, tone));

      VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, tone)); // updates points cache
      VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, true, tone)); // updates points cache
      VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, true, tone, true)); // updates points cache
      VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, true, tone, false)); // updates points cache
      VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, false, tone)); // updates points cache
      VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, false, tone, true)); // updates points cache
      VERBOSE(RF.LoadWaveform(wave, (RF_MODULATION_Q == modulation) ? UTL_VOID : data, (RF_MODULATION_I == modulation) ? UTL_VOID : data, false, tone, false)); // updates points cache

      VERBOSE(RF.SelectWaveform(wave, rfPin1, modulation, tone));
      VERBOSE(RF.Prepare()); // updates sampling mode cache

      if (!isSource2Tones(setupMode) && RF_TONE_2 == tone)
        CHECK_EQUAL(UTL_VOID, RF.GetWaveforms(rfPin1));
      else
        VERBOSE_CHECK(checkEqual(std::set<std::string> {stm.str().c_str()}, RF.GetWaveforms(rfPin1)));

      for (RStringS1DIter wtr(RF.GetWaveforms(rfPin1).Begin()); !wtr.End(); ++wtr) {
        StringS const &wave(*wtr);
        if (RF_TONE_2 != tone) // RF_TONE_1 || RF_TONE_BOTH
          VERBOSE_CHECK(checkEqual(modulation, RF.GetWaveformModulationMode(wave)));
        if (isSource2Tones(setupMode) && RF_TONE_1 != tone) // RF_TONE_2 || RF_TONE_BOTH
          VERBOSE_CHECK(checkEqual(modulation, RF.GetWaveformModulationMode(wave, RF_TONE_2)));

        bool isTest(true);
        do {
          if (RF_MODULATION_I_Q == modulation)
            modulation = RF_MODULATION_I;
          else
            isTest = false;

          if (RF_TONE_2 != tone) { // RF_TONE_1 || RF_TONE_BOTH
            VERBOSE_CHECK(checkClose(srate, RF.GetWaveformSampleRate(wave, modulation), tolerance));
            VERBOSE_CHECK(checkClose(filter, RF.GetWaveformFilterFrequency(wave, modulation), 1e-6));
            VERBOSE_CHECK(checkClose(1.0, RF.GetWaveformMaxVoltage(wave, modulation), tolerance));
            VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount(wave, modulation)));
            VERBOSE_CHECK(checkEqual(rfPin1, RF_SAMPLING_AUTO, RF.GetAWGSamplingMode(rfPin1, modulation)));
          }
          if (isSource2Tones(setupMode) && RF_TONE_1 != tone) { // RF_TONE_2 || RF_TONE_BOTH
            VERBOSE_CHECK(checkClose(srate, RF.GetWaveformSampleRate(wave, modulation, RF_TONE_2), tolerance));
            VERBOSE_CHECK(checkClose(filter, RF.GetWaveformFilterFrequency(wave, modulation, RF_TONE_2), 1e-6));
            VERBOSE_CHECK(checkClose(1.0, RF.GetWaveformMaxVoltage(wave, modulation, RF_TONE_2), tolerance));
            VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount(wave, modulation, RF_TONE_2)));
            VERBOSE_CHECK(checkEqual(rfPin1, RF_SAMPLING_AUTO, RF.GetAWGSamplingMode(rfPin1, modulation, RF_TONE_2)));
          }

          if (isTest)
            modulation = RF_MODULATION_Q;
        } while (isTest);
        // TODO more test when prepared
        VERBOSE(RF.DeleteWaveform(wave));
      }
      srate += srateStep;
      if (srate > 125e6)
        srate = 125e6;
      filter += filterStep;
    }

  subTestHeader("DefineSineWaveform LoadWaveform");
  double freq(1144.41),   freqStep(125.0e6/26.0); // step = diff / (3samp * 3tones * 3mod - 1) to test at limits
  filter =      0.0 ; filterStep = DBL_MAX/26.0 ; // step = diff / (3samp * 3tones * 3mod - 1) to test at limits
  double phase( 0.0),  phaseStep(  DBL_MAX/26.0); // step = diff / (3samp * 3tones * 3mod - 1) to test at limits
  for (auto const &tone : tones)
    for (auto modulation : modulations)
      for (auto const &sampling : samplings) {
        std::ostringstream stm;
        stm << "sine_T" << tone << "_M" << modulation << "_S" << sampling << "_t" << freq << "_F" << filter;
        StringS const wave(stm.str().c_str());
        if (verboseLevel() >= 3)
          std::cout << "\n    wave," << wave << std::endl;
        if (RF_TONE_BOTH == tone) {
          if (RF_SAMPLING_AUTO == sampling)
            VERBOSE(RF.DefineSineWaveform(wave, rfPin1, filter, freq, phase, modulation));
          else
            VERBOSE(RF.DefineSineWaveform(wave, rfPin1, filter, freq, phase, sampling, modulation));
        }
        else {
          if (RF_SAMPLING_AUTO == sampling)
            VERBOSE(RF.DefineSineWaveform(wave, rfPin1, filter, freq, phase, modulation, tone));
          else
            VERBOSE(RF.DefineSineWaveform(wave, rfPin1, filter, freq, phase, sampling, modulation, tone));
        }

        VERBOSE(RF.LoadWaveform(wave, tone));
        VERBOSE(RF.LoadWaveform(wave, true, tone));
        VERBOSE(RF.LoadWaveform(wave, false, tone));

        VERBOSE(RF.SelectWaveform(wave, rfPin1, modulation, tone));
        VERBOSE(RF.Prepare()); // updates sampling mode cache

        if (!isSource2Tones(setupMode) && RF_TONE_2 == tone)
          CHECK_EQUAL(UTL_VOID, RF.GetWaveforms(rfPin1));
        else
          VERBOSE_CHECK(checkEqual(std::set<std::string> {stm.str().c_str()}, RF.GetWaveforms(rfPin1)));

        for (RStringS1DIter wtr(RF.GetWaveforms(rfPin1).Begin()); !wtr.End(); ++wtr) {
          StringS const &wave(*wtr);
          if (RF_TONE_2 != tone) // RF_TONE_1 || RF_TONE_BOTH
            VERBOSE_CHECK(checkEqual(modulation, RF.GetWaveformModulationMode(wave)));
          if (isSource2Tones(setupMode) && RF_TONE_1 != tone) // RF_TONE_2 || RF_TONE_BOTH
            VERBOSE_CHECK(checkEqual(modulation, RF.GetWaveformModulationMode(wave, RF_TONE_2)));

          bool isTest(true);
          do {
            if (RF_MODULATION_I_Q == modulation)
              modulation = RF_MODULATION_I;
            else
              isTest = false;

            if (RF_TONE_2 != tone) { // RF_TONE_1 || RF_TONE_BOTH
              // TODO need to check srate? VERBOSE_CHECK(checkClose(srate, RF.GetWaveformSampleRate(wave, modulation), tolerance));
              VERBOSE_CHECK(checkClose(freq, RF.GetWaveformFrequency(wave, modulation), tolerance));
              VERBOSE_CHECK(checkClose(filter, RF.GetWaveformFilterFrequency(wave, modulation), 1e-6));
              VERBOSE_CHECK(checkClose(1.0, RF.GetWaveformMaxVoltage(wave, modulation), tolerance));
              VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount(wave, modulation)));
              VERBOSE_CHECK(checkEqual(rfPin1, sampling, RF.GetAWGSamplingMode(rfPin1, modulation)));
              VERBOSE_CHECK(checkClose(phase, RF.GetWaveformPhase(wave, modulation), tolerance));
            }
            if (isSource2Tones(setupMode) && RF_TONE_1 != tone) { // RF_TONE_2 || RF_TONE_BOTH
              VERBOSE_CHECK(checkClose(freq, RF.GetWaveformFrequency(wave, modulation, RF_TONE_2), tolerance));
              VERBOSE_CHECK(checkClose(filter, RF.GetWaveformFilterFrequency(wave, modulation, RF_TONE_2), 1e-6));
              VERBOSE_CHECK(checkClose(1.0, RF.GetWaveformMaxVoltage(wave, modulation, RF_TONE_2), tolerance));
              VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount(wave, modulation, RF_TONE_2)));
              VERBOSE_CHECK(checkEqual(rfPin1, sampling, RF.GetAWGSamplingMode(rfPin1, modulation, RF_TONE_2)));
              VERBOSE_CHECK(checkClose(phase, RF.GetWaveformPhase(wave, modulation, RF_TONE_2), tolerance));
            }

            if (isTest)
              modulation = RF_MODULATION_Q;
          } while (isTest);
          // TODO more test when prepared
          VERBOSE(RF.DeleteWaveform(wave));
        }
        freq += freqStep;
        if (freq > 125e6)
          freq = 125e6;
        filter += filterStep;
        phase += phaseStep;
      }

  subTestHeader("DeleteWaveform GetWaveforms");
  CHECK_EQUAL(UTL_VOID, RF.GetWaveforms(rfPins1234)); // UTL_VOID
  VERBOSE(RF.DeleteWaveform(UTL_VOID)); // TODO noop?  DeleteWaveform no error with no wv found
  VERBOSE(RF.DeleteWaveform("NoWave")); // TODO noop?  DeleteWaveform no error with no wv found
  VERBOSE(RF.DefineWaveform("wave1", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  VERBOSE_CHECK(checkEqual(std::set<std::string> {"wave1"}, RF.GetWaveforms(rfPins1234)));  // wave1
  VERBOSE(RF.DeleteWaveform("wave1"));
  VERBOSE(RF.DefineWaveform("wave2", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));  
  VERBOSE(RF.DeleteWaveform("wave1")); // TODO noop?
  //CHECK_EQUAL(UTL_VOID, RF.GetWaveforms(rfPin1)); TODO rf.cpp if (1 || ...) fix or pins useless?
  VERBOSE_CHECK(checkEqual(std::set<std::string> {"wave2"}, RF.GetWaveforms(rfPin3))); // TODO replace with above?
  VERBOSE_CHECK(checkEqual(std::set<std::string> {"wave2"}, RF.GetWaveforms(rfPin1)));
  VERBOSE(RF.DeleteWaveform("wave2"));
  CHECK_EQUAL(UTL_VOID, RF.GetWaveforms(rfPins1234));

  //subTestHeader("LoadWaveform");
  // LoadWaveform(Data) tested in subTestHeader("DefineWaveform") and subTestHeader("DefineComplexWaveform")
  // LoadWaveform(no data) tested in subTestHeader("DefineSineWaveform")
  // TODO test wf points, range, loadedwf

  subTestHeader("SelectWaveform");
  // TODO why SelectWaveform no error with no defineWF called?
  // TODO move?  noop if Tone or ModulationMode are UTL_VOID
  VERBOSE(RF.SelectWaveform(UTL_VOID, rfPin1, UTL_VOID)); // TODO
  VERBOSE(RF.SelectWaveform("wave", rfPin1, RF_MODULATION_I_Q, UTL_VOID)); // Tone=UTL_VOID
  VERBOSE(RF.SelectWaveform("wave", rfPin1, 0, 0, RF_MODULATION_I_Q, UTL_VOID)); // Tone=UTL_VOID
  VERBOSE(RF.SelectWaveform("wave", rfPin1, UTL_VOID)); // ModulationMode=UTL_VOID
  VERBOSE(RF.SelectWaveform("wave", rfPin1, 0, 0, UTL_VOID)); // ModulationMode=UTL_VOID
  // TODO noop if GetAWGPins(mode, tone) returns no pins, anything to test?
  // TODO if Offset and or Samples =UTL_VOID, noop in SelectWaveform but detected later (ie. prepare?)

  unsigned offset(0), samples(0);
  for (auto const &tone : tones)
    for (auto const &modulation : modulations) {
      if (RF_TONE_BOTH == tone) {
        VERBOSE(RF.SelectWaveform("wave", rfPin1, modulation));
        VERBOSE(RF.SelectWaveform("wave", rfPin1, offset, samples, modulation));
      }
      else {
        VERBOSE(RF.SelectWaveform("wave", rfPin1, modulation, tone));
        VERBOSE(RF.SelectWaveform("wave", rfPin1, offset, samples, modulation, tone));
      }
      // TODO any readback to check? use direct dspProp Get/Read?
      ++offset;
      ++samples;
    }
  // TODO test dsp selected pattern name?
  // TODO test at limits

  subTestHeader("SetAWGCommonModeOffset GetAWGCommonModeOffset");
  double offsets[] {-2.5, 2.5, 0.0};
  for (auto const &offset : offsets) {
    FloatM1D offsetM1D(rfPins1.GetNumPins(), offset);
    for (auto const &tone : tones)
      for (auto modulation : modulations) {
        //std::cout << "    modulation," << modulation << ", tone," << tone << ", offset," << offset << std::endl;
        bool isTest(true);
        do {
          if (RF_TONE_BOTH == tone) {
            VERBOSE(RF.SetAWGCommonModeOffset(rfPin1, offset, modulation));
            VERBOSE(RF.SetAWGCommonModeOffset(rfPins1, offsetM1D, modulation));
          }
          else {
            VERBOSE(RF.SetAWGCommonModeOffset(rfPin1, offset, modulation, tone));
            VERBOSE(RF.SetAWGCommonModeOffset(rfPins1, offsetM1D, modulation, tone));
          }

          if (RF_MODULATION_I_Q == modulation)
            modulation = RF_MODULATION_I;
          else
            isTest = false;

          if (RF_TONE_2 != tone) { // RF_TONE_1 || RF_TONE_BOTH
            VERBOSE_CHECK(checkClose(rfPin1, offset, RF.GetAWGCommonModeOffset(rfPin1 , modulation), tolerance));
            VERBOSE_CHECK(checkClose(rfPins1, offset, RF.GetAWGCommonModeOffset(rfPins1, modulation), tolerance));
          }
          if (isSource2Tones(setupMode) && RF_TONE_1 != tone) { // RF_TONE_2 || RF_TONE_BOTH
            VERBOSE_CHECK(checkClose(rfPin1, offset, RF.GetAWGCommonModeOffset(rfPin1 , modulation, RF_TONE_2), tolerance));
            VERBOSE_CHECK(checkClose(rfPins1, offset, RF.GetAWGCommonModeOffset(rfPins1, modulation, RF_TONE_2), tolerance));
          }

          if (isTest)
            modulation = RF_MODULATION_Q;
        } while (isTest);
      }
  }
  // TODO test 2 tones, other modulation, other tone, other pins

  subTestHeader("SetAWGGain GetAWGGain");
  DSP_GAIN_TYPE gainTypes[] {DSP_ANALOG_GAIN, DSP_DIGITAL_GAIN};
  double gains[] {0.15625, 0.5, 1.0};
  for (auto const &gain : gains) {
    FloatM1D gainM1D(rfPins1.GetNumPins(), gain);
    for (auto const &gainType : gainTypes)
      for (auto const &tone : tones)
        for (auto modulation : modulations) {
          //std::cout << "    gainType," << gainType << ", modulation," << modulation << ", tone," << tone << ", gain," << gain << std::endl;
          bool isTest(true);
          do {
            if (RF_TONE_BOTH == tone) {
              VERBOSE(RF.SetAWGGain(rfPin1, gain, gainType, modulation));
              VERBOSE(RF.SetAWGGain(rfPins1, gainM1D, gainType, modulation));
            }
            else {
              VERBOSE(RF.SetAWGGain(rfPin1, gain, gainType, modulation, tone));
              VERBOSE(RF.SetAWGGain(rfPins1, gainM1D, gainType, modulation, tone));
            }

            if (RF_MODULATION_I_Q == modulation)
              modulation = RF_MODULATION_I;
            else
              isTest = false;

            if (RF_TONE_2 != tone) { // RF_TONE_1 || RF_TONE_BOTH
              VERBOSE_CHECK(checkClose(rfPin1, gain, RF.GetAWGGain(rfPin1 , gainType, modulation), tolerance));
              VERBOSE_CHECK(checkClose(rfPins1, gain, RF.GetAWGGain(rfPins1, gainType, modulation), tolerance));
            }
            if (isSource2Tones(setupMode) && RF_TONE_1 != tone) { // RF_TONE_2 || RF_TONE_BOTH
              VERBOSE_CHECK(checkClose(rfPin1, gain, RF.GetAWGGain(rfPin1 , gainType, modulation, RF_TONE_2), tolerance));
              VERBOSE_CHECK(checkClose(rfPins1, gain, RF.GetAWGGain(rfPins1, gainType, modulation, RF_TONE_2), tolerance));
            }

            if (isTest)
              modulation = RF_MODULATION_Q;
          } while (isTest);
        }
  }
  // TODO test 2 tones, other gain type, other modulation, other tone, other pins

  subTestHeader("SetAWGStaticDCOnStop");
  double dcForce(-1.0), dcForceStep(2.0/8.0); // step = (1 - (-1)) / (3 tones * 3 mod - 1) to test at limits
  for (auto const &tone : tones)
    for (auto const &modulation : modulations) {
      if (verboseLevel() >= 3)
        std::cout << "    modulation," << modulation << ", tone," << tone << ", dcForce," << dcForce << std::endl;
      if (RF_TONE_BOTH == tone)
        VERBOSE(RF.SetAWGStaticDCOnStop(rfPin1, dcForce, modulation));
      else
        VERBOSE(RF.SetAWGStaticDCOnStop(rfPin1, dcForce, modulation, tone));
      // UTL_DSP_PR_STOP_LEVEL is not required to support getProp
      PinML awgPins(UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetAWGPins(modulation, tone));
      FloatM1D valM1D(awgPins.GetNumPins());
      VERBOSE(dspPrMgr->GetProperty(UTL_DSP_PR_STOP_LEVEL, awgPins, valM1D));
      // TODO wr to UTL_DSP_PR_STOP_LEVEL is working (pr without read), why get (cache) always return 0?: note dsp never getProp UTL_DSP_PR_STOP_LEVEL
      VERBOSE_CHECK(checkClose(awgPins, 0.0/*dcForce*/, valM1D, tolerance));
      dcForce += dcForceStep;
    }
#if 0
      PinML awgPins(UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetAWGPins(modulation, tone));
      FloatM1D valM1D(awgPins.GetNumPins());
      VERBOSE(dspPrMgr->GetProperty(UTL_DSP_PR_OFFSET, awgPins, valM1D));
      VERBOSE_CHECK(checkClose(awgPins, offset, valM1D, tolerance));

    PinML digPins(UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetDIGPins());
    FloatM1D valM1D(digPins.GetNumPins());
    VERBOSE(dspPrMgr->GetProperty(UTL_DSP_PR_TRIGGER_DELAY, digPins, valM1D));
    VERBOSE_CHECK(checkClose(digPins, delay, valM1D, tolerance));

  PinML digPins(UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetDIGPins());
  FloatM1D valM1D(digPins.GetNumPins());
  VERBOSE(dspPrMgr->GetProperty(UTL_DSP_PR_CONVERTER_RATE, digPins, valM1D));
  VERBOSE_CHECK(checkClose(digPins, setMeasureTestData[ii].digConverterRate, valM1D, tolerance));

  PinML digPins(UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetDIGPins());
  UnsignedM1D valM1D(digPins.GetNumPins());
  VERBOSE(dspPrMgr->GetProperty(UTL_DSP_PR_DECIMATION_RATIO, digPins, valM1D));
  VERBOSE_CHECK_EQUAL(digPins, 256, valM1D);
#endif
  // TODO GetWaveformMaxVoltage() depends on wf range, should SetAWGStaticDCOnStop at limit test depends on range?
  // TODO test other pins not modified

  subTestHeader("SetWaveformFilterFrequency GetWaveformFilterFrequency");
  VERBOSE(RF.DefineWaveform("wave", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  VERBOSE_CHECK(checkClose(20e6, RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6));
  VERBOSE_CHECK(checkClose(20e6, RF.GetWaveformFilterFrequency("wave", RF_MODULATION_Q), 1e-6));
  VERBOSE(RF.SetWaveformFilterFrequency("wave", 25e6, RF_MODULATION_I));
  VERBOSE_CHECK(checkClose(25e6, RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6));
  VERBOSE_CHECK(checkClose(20e6, RF.GetWaveformFilterFrequency("wave", RF_MODULATION_Q), 1e-6));
  VERBOSE(RF.SetWaveformFilterFrequency("wave", 22e6, RF_MODULATION_Q));
  VERBOSE_CHECK(checkClose(25e6, RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6));
  VERBOSE_CHECK(checkClose(22e6, RF.GetWaveformFilterFrequency("wave", RF_MODULATION_Q), 1e-6));
  // TODO test at limits with validation in prepare?
  // TODO vary tone when dual tone
  // TODO test other pins not modified
  VERBOSE(RF.DeleteWaveform("wave"));

  subTestHeader("SetWaveformLoopCount GetWaveformLoopCount");
  VERBOSE(RF.SetWaveformLoopCount("NoWave", UTL_VOID, UTL_VOID)); //TODO noop
  VERBOSE(RF.DefineWaveform("wave", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount("wave", RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount("wave", RF_MODULATION_Q)));
  VERBOSE(RF.SetWaveformLoopCount("wave", 5, RF_MODULATION_I));
  VERBOSE_CHECK(checkEqual(5, RF.GetWaveformLoopCount("wave", RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(0, RF.GetWaveformLoopCount("wave", RF_MODULATION_Q)));
  VERBOSE(RF.SetWaveformLoopCount("wave", 3, RF_MODULATION_Q));
  VERBOSE_CHECK(checkEqual(5, RF.GetWaveformLoopCount("wave", RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(3, RF.GetWaveformLoopCount("wave", RF_MODULATION_Q)));
  // TODO test at limits with validation in prepare?
  // TODO vary tone when dual tone
  // TODO test other pins not modified
  VERBOSE(RF.DeleteWaveform("wave"));

  subTestHeader("SetWaveformSampleRate GetWaveformSampleRate");
  VERBOSE(RF.DefineWaveform("wave", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  VERBOSE_CHECK(checkClose(100e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(100e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_Q), tolerance));
  VERBOSE(RF.SetWaveformSampleRate("wave", 80e6, RF_MODULATION_I));
  VERBOSE_CHECK(checkClose( 80e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(100e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_Q), tolerance));
  VERBOSE(RF.SetWaveformSampleRate("wave", 90e6, RF_MODULATION_Q));
  VERBOSE_CHECK(checkClose( 80e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose( 90e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_Q), tolerance));
  // test at limits
  VERBOSE(RF.SetWaveformSampleRate("wave", 1144.41, RF_MODULATION_I_Q));
  VERBOSE_CHECK(checkClose(1144.41, RF.GetWaveformSampleRate("wave", RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(1144.41, RF.GetWaveformSampleRate("wave", RF_MODULATION_Q), tolerance));
  VERBOSE(RF.SetWaveformSampleRate("wave", 250.0e6, RF_MODULATION_I_Q));
  VERBOSE_CHECK(checkClose(250.0e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(250.0e6, RF.GetWaveformSampleRate("wave", RF_MODULATION_Q), tolerance));
  // TODO vary tone when dual tone
  // TODO test other pins not modified
  VERBOSE(RF.DeleteWaveform("wave"));

  subTestHeader("SetWaveformPAPR GetWaveformPAPR");
  double paprs[] {30.0, 0.1, 0.0};
  VERBOSE(RF.DefineSineWaveform("wave1", rfPin1, 20e6, 100e6, 0.0, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE_CHECK(checkClose(0.0, RF.GetWaveformPAPR("wave1"), 0.0)); // default
  for (auto const &papr : paprs) {
    VERBOSE(RF.SetWaveformPAPR("wave1", papr));
    VERBOSE_CHECK(checkClose(papr, RF.GetWaveformPAPR("wave1"), 0.0));
  }
  VERBOSE(RF.SelectWaveform("wave1", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  if (isSource2Tones(setupMode)) {
    VERBOSE(RF.DefineSineWaveform("wave2", rfPin1, 20e6, 120e6, 0.0, RF_MODULATION_I_Q, RF_TONE_2));
    VERBOSE_CHECK(checkClose(0.0, RF.GetWaveformPAPR("wave2"), 0.0)); // default
    for (auto const &papr : paprs) {
      VERBOSE(RF.SetWaveformPAPR("wave2", papr));
      VERBOSE_CHECK(checkClose(papr, RF.GetWaveformPAPR("wave2"), 0.0));
    }
    VERBOSE(RF.SelectWaveform("wave2", rfPin1, RF_MODULATION_I_Q, RF_TONE_2));
  }
  VERBOSE(RF.Prepare());
  VERBOSE(RF.EnableModulation(rfPin1));
  if (!isSource2Tones(setupMode))
    VERBOSE(RF.SetSource(rfPin1, -1.1, 1.25e9));
  else
    VERBOSE(RF.SetSource(rfPin1, -1.1, 1.25e9, -1.2, 1.75e9));
  VERBOSE_CHECK(checkClose(rfPin1, -1.1, RF.GetSourceLevel(rfPin1, RF_TONE_1), tolerance)); // levels without papr correction
  if (isSource2Tones(setupMode))
    VERBOSE_CHECK(checkClose(rfPin1, -1.2, RF.GetSourceLevel(rfPin1, RF_TONE_2), tolerance)); // levels without papr correction
  // papr correction can be tested in HUT only. also test that no correction if modulation disabled
  VERBOSE(RF.DisableModulation(rfPin1));
  VERBOSE(RF.DeleteWaveform("wave1"));
  if (isSource2Tones(setupMode))
    VERBOSE(RF.DeleteWaveform("wave2"));

  subTestHeader("SetSourceAlcMode GetSourceAlcMode");
  VERBOSE(RF.SetSourceAlcMode(rfPin1, RF_ALC_AUTO));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_ALC_AUTO, RF.GetSourceAlcMode(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, (isSource2Tones(setupMode)) ? RF_ALC_AUTO : RF_ALC_AUTO, RF.GetSourceAlcMode(rfPin1, RF_TONE_2)));
  // TODO fix VERBOSE_CHECK(checkEqual(rfPin3, RF_ALC_TABLE_ON, RF.GetSourceAlcMode(rfPin3)));
  if (isSource2Tones(setupMode))
    VERBOSE_CHECK(checkEqual(rfPin3, RF_ALC_TABLE_ON, RF.GetSourceAlcMode(rfPin3, RF_TONE_2)));
  VERBOSE(RF.EnableModulation(rfPin1));
  VERBOSE(RF.DisableModulation(rfPin1));

  RF_ALC_MODE const alcs[] {RF_ALC_ON, RF_ALC_OFF, RF_ALC_TABLE_ON};
  for (auto const &alc : alcs) {
    VERBOSE(RF.SetSourceAlcMode(rfPin1, alc));
    VERBOSE_CHECK(checkEqual(rfPin1, alc, RF.GetSourceAlcMode(rfPin1)));
    VERBOSE_CHECK(checkEqual(rfPin1, RF_ALC_AUTO, RF.GetSourceAlcMode(rfPin1, RF_TONE_2)));
    // TODO fix VERBOSE_CHECK(checkEqual(rfPin3, RF_ALC_TABLE_ON, RF.GetSourceAlcMode(rfPin3)));
    VERBOSE(RF.SetSourceAlcMode(rfPin1, RF_ALC_TABLE_ON));
    if (isSource2Tones(setupMode)) {
      VERBOSE(RF.SetSourceAlcMode(rfPin1, alc, RF_TONE_2));
      VERBOSE_CHECK(checkEqual(rfPin1, alc, RF.GetSourceAlcMode(rfPin1, RF_TONE_2)));
      VERBOSE_CHECK(checkEqual(rfPin1, RF_ALC_TABLE_ON, RF.GetSourceAlcMode(rfPin1)));
      VERBOSE_CHECK(checkEqual(rfPin3, RF_ALC_TABLE_ON, RF.GetSourceAlcMode(rfPin3, RF_TONE_2)));
      VERBOSE(RF.SetSourceAlcMode(rfPin1, RF_ALC_TABLE_ON, RF_TONE_2));
    }
  }
  // HUT test behavior with other apis

  subTestHeader("StartAWG StopAWG");
  for (auto const &tone : tones)
    for (auto const &modulation : modulations) {
      //std::cout << "    modulation," << modulation << ", tone," << tone << std::endl;
      if (RF_TONE_BOTH == tone) {
        VERBOSE(RF.StopAWG(rfPin1, modulation));
        VERBOSE(RF.StopAWG(rfPin1, false, modulation));
        VERBOSE(RF.StopAWG(rfPin1, true, modulation));
      }
      else {
        VERBOSE(RF.StopAWG(rfPin1, modulation, tone));
        VERBOSE(RF.StopAWG(rfPin1, false, modulation, tone));
        VERBOSE(RF.StopAWG(rfPin1, true, modulation, tone));
      }
    }
  VERBOSE(RF.DefineWaveform("wave", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  RF.Prepare();
  // TODO why do I get Waveform(s) not Prepared?
  for (auto const &tone : tones)
    for (auto const &modulation : modulations) {
      //std::cout << "    modulation," << modulation << ", tone," << tone << std::endl;
      if (RF_TONE_BOTH == tone) {
//        VERBOSE(RF.StartAWG(rfPin1, modulation));
      }
      else {
//        VERBOSE(RF.StartAWG(rfPin1, modulation, tone));
      }
    }
  // TODO test functional start/stop, any status to read back?
  // warning: UTL_xx_PR_START::Write() is noop this nothing to test further
  // TODO need to test UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, UTL_DSP_PR_START UTL_DSP_PR_STOP?
  VERBOSE(RF.DeleteWaveform("wave"));

  VERBOSE(RF.DeleteSetup("setup"));
}
#if 0
TEST(SourceModulationSequences)
{
  PrintTestName();

}
#endif
TEST(SourceMarkers)
{
  PrintTestName();

  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE(RF.SetSource(rfPin1, -1.2, 1.25e9));

  subTestHeader("Markers");
  VERBOSE(RF.DefineWaveform("wave", rfPin1, 100e6, 20e6, RF_MODULATION_I));
  FloatM1D data(16);
  VERBOSE(RF.LoadWaveform("wave", data, UTL_VOID, RF_TONE_1));
  UnsignedS2D  markerData(2, 2, 0);
  markerData[ 0 ][ 0 ] = 4;
  VERBOSE(RF.LoadAWGMarkers("wave", rfPin1, markerData, true, RF_MODULATION_I, RF_TONE_1));
  VERBOSE(RF.EnableAWGMarker(rfPin1, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1));
  VERBOSE(RF.DisableAWGMarker(rfPin1, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1));
  VERBOSE(RF.ClearAWGMarker("wave", rfPin1, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1));
  VERBOSE(RF.DeleteWaveform("wave"));

  VERBOSE(RF.DeleteSetup("setup"));
}
#endif // TEST_SOURCE

#ifdef TEST_VECTOR_1PORT
TEST(Vector_1Port_Single)
{
    PrintTestName();

    unsigned utpAverages = isWDSP ? 2184 : 1024; // max value without getting Prepare error.
  
    for(int f = 0; f < 2; ++f)
    {
        int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);
        double msrFreq = f ? 6e9 : 400e6;    
        REDDRAGON_MEASURE_DATA data = GetMeasureData(fcNum, isWDSP, 30e3, true);
        
        //check digitizer and measure data
        if ( siteInfo == 24 )
            RF.DefineSetup("msr", rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        else
            RF.DefineSetup("msr", rfPin2, RF_MEASURE_VECTOR);
        RF.ResolveSetup("msr");
        RF.SelectSetup("msr");
        VERBOSE(RF.SetMeasure1PortVector(rfPin2, -12, msrFreq, 30e3, 128, 1));
        RF.Prepare();
        CHECK_EQUAL(data.if_frequency, RF.GetDigitizerCarrier(rfPin2));
        CHECK_EQUAL(data.Dig_ConverterRate, RF.GetDigitizerConverterRate(rfPin2));
        CHECK_EQUAL(data.Dig_DecRatio, RF.GetDigitizerDecimationRatio(rfPin2)); 
        CHECK_EQUAL(data.Dig_FilterFrequency, RF.GetDigitizerFilterFrequency(rfPin2)); 
        CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(rfPin2));
        CHECK_EQUAL(data.if_frequency, RF.GetDigitizerLOFrequency(rfPin2));
        CHECK_EQUAL(2, RF.GetDigitizerLoops(rfPin2));
        CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(rfPin2));
        CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(rfPin2));
        CHECK_EQUAL(128, RF.GetMeasureAverages(rfPin2)); 
        CHECK_EQUAL(0, RF.GetMeasureBin(rfPin2));
        CHECK_EQUAL(data.pm_filter_frequency, RF.GetMeasureFilterFrequency(rfPin2));
        CHECK_EQUAL(data.pm_filter_type, RF.GetMeasureFilterType(rfPin2));
        CHECK_EQUAL(msrFreq, RF.GetMeasureFrequency(rfPin2));
        CHECK_EQUAL(data.if_frequency, RF.GetMeasureIFFrequency(rfPin2));
        CHECK_EQUAL(0.0, RF.GetMeasureIFGain(rfPin2));
        CHECK_EQUAL(msrFreq+data.if_frequency, RF.GetMeasureLOFrequency(rfPin2));
        CHECK_EQUAL(data.if_frequency, RF.GetMeasureLOOffset(rfPin2));
        CHECK_EQUAL(-12.0, RF.GetMeasureLevel(rfPin2));
        CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(rfPin2));
        CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(rfPin2));
        CHECK_EQUAL(0.0, RF.GetMeasureRFGain(rfPin2));
        CHECK_EQUAL(data.sample_rate/data.samples, RF.GetMeasureResolutionBandwidth(rfPin2));
        CHECK_EQUAL(data.sample_rate, RF.GetMeasureSampleRate(rfPin2));
        CHECK_EQUAL(data.samples, RF.GetMeasureSamples(rfPin2));
        CHECK_EQUAL(1, RF.GetRatioAverages(rfPin2));
        VERBOSE(RF.StartMeasure(rfPin2));
        
        //check param upper limits
        if(f)
        {
            FloatS measFreq = 8.5e9;
            if (is6GHzGen)
                measFreq = 6e9;
            VERBOSE(RF.SetMeasure1PortVector(rfPin2, 18, measFreq, 100e3, utpAverages, 512));
            RF.Prepare();
            CHECK_EQUAL(18, RF.GetMeasureLevel(rfPin2));
            CHECK_EQUAL(measFreq, RF.GetMeasureFrequency(rfPin2));
            CHECK_EQUAL(100e3, RF.GetMeasureResolutionBandwidth(rfPin2));
            CHECK_EQUAL(utpAverages, RF.GetMeasureAverages(rfPin2)); 
            CHECK_EQUAL(512, RF.GetRatioAverages(rfPin2)); 
        }
        //check param lower limits
        else
        {
            VERBOSE(RF.SetMeasure1PortVector(rfPin2, -120, 300e6, 100, 1, 1));
            RF.Prepare();
            CHECK_EQUAL(-120, RF.GetMeasureLevel(rfPin2));
            CHECK_EQUAL(300e6, RF.GetMeasureFrequency(rfPin2));
            CHECK_EQUAL(1, RF.GetMeasureAverages(rfPin2)); 
            CHECK_EQUAL(1, RF.GetRatioAverages(rfPin2));
        }
        
        //check multiple frequencies
        FloatS1D freqs;
        if(f)
            freqs = (double[]){1e9, 2e9, 3e9, 4e9}; 
        else
            freqs = (double[]){300e6, 400e6, 500e6, 599e6}; 
        
        VERBOSE(RF.SetMeasure1PortVector(rfPin2, -10, freqs, 0, 512));
        CHECK_EQUAL(freqs[0], RF.GetMeasureFrequency(rfPin2));
        RF.Prepare();
        VERBOSE(RF.StartMeasure(rfPin2));
        CHECK_EQUAL(freqs[freqs.GetSize()-1], RF.GetMeasureFrequency(rfPin2));
        
        RF.DeleteSetup("msr");
        
    }
}

TEST(Vector_1Port_Multiple)
{
    PrintTestName();

    typedef struct measure_data
    {
        double res_band;
        double level;
        FloatS freq;
        int numutps;
        int ratio_avgs;
    } measure_data;
    
    for(int f = 0; f < 2; ++f)
    {
        const measure_data data[8] = 
        {   // Filter Combo #1
            // 
            //Resolution BW  Level  Measure freq  Num UTPs  Ratio Avgs
            //-------------, -----, ------------, --------, ----------
            {     0.0,        -25,  f ? 2e9 : 300e6,   2,          2 }, // 0Hz (uses down conversion) 
            {   100.0,        -20,  f ? 3e9 : 350e6,   4,          4 }, // 100Hz
            {   300.0,        -15,  f ? 4e9 : 400e6,   8,          8 }, // 300Hz
            {  1000.0,        -10,  f ? 5e9 : 450e6,  32,         32 }, // 1kHz
            {  3000.0,         -5,  f ? 6e9 : 500e6,  64,         64 }, // 3kHz
            { 10000.0,          0,  f ? 7e9 : 550e6, 128,        128 }, // 10kHz
            { 30000.0,          5,  f ? 8e9 : 575e6, 256,        256 }, // 30kHz
            {100000.0,         10,  f ? 8.5e9 : 599e6, 512,      512 }  // 100kHz
        };
           
        if ( siteInfo == 24 )
            RF.DefineSetup("msr_multiple", rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        else
            RF.DefineSetup("msr_multiple", rfPin2, RF_MEASURE_VECTOR);
        RF.ResolveSetup("msr_multiple");
        RF.SelectSetup ("msr_multiple");
    
        //Resband test
        int maxLoop = 8;
        if (f && is6GHzGen)
            maxLoop = 5;
            
        for(int i = 0; i < maxLoop; ++i)
        {
            int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);  
            REDDRAGON_MEASURE_DATA msrData = GetMeasureData(fcNum, isWDSP, data[i].res_band, true);
            
            std::cout << "testing measure_data[" << i << "]" << std::endl;
            VERBOSE(RF.SetMeasure1PortVector(rfPin2, data[i].level, data[i].freq, data[i].res_band, data[i].numutps, data[i].ratio_avgs));        
            RF.Prepare();
            CHECK_EQUAL(msrData.if_frequency, RF.GetDigitizerCarrier(rfPin2));
            CHECK_EQUAL(msrData.Dig_ConverterRate, RF.GetDigitizerConverterRate(rfPin2));
            CHECK_EQUAL(msrData.Dig_DecRatio, RF.GetDigitizerDecimationRatio(rfPin2)); 
            CHECK_EQUAL(msrData.Dig_FilterFrequency, RF.GetDigitizerFilterFrequency(rfPin2));
            CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(rfPin2));
            CHECK_EQUAL(msrData.if_frequency, RF.GetDigitizerLOFrequency(rfPin2));
            CHECK_EQUAL(2*data[i].ratio_avgs, RF.GetDigitizerLoops(rfPin2));
            CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(rfPin2));
            CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(rfPin2));
            CHECK_EQUAL(data[i].numutps, RF.GetMeasureAverages(rfPin2)); 
            CHECK_EQUAL(0, RF.GetMeasureBin(rfPin2));
            CHECK_EQUAL(msrData.pm_filter_frequency, RF.GetMeasureFilterFrequency(rfPin2));
            CHECK_EQUAL(msrData.pm_filter_type, RF.GetMeasureFilterType(rfPin2));
            CHECK_EQUAL(data[i].freq, RF.GetMeasureFrequency(rfPin2));
            CHECK_EQUAL(msrData.if_frequency, RF.GetMeasureIFFrequency(rfPin2));
            CHECK_EQUAL(0.0, RF.GetMeasureIFGain(rfPin2));
            CHECK_EQUAL(data[i].freq+msrData.if_frequency, RF.GetMeasureLOFrequency(rfPin2));
            CHECK_EQUAL(msrData.if_frequency, RF.GetMeasureLOOffset(rfPin2));
            CHECK_EQUAL(data[i].level, RF.GetMeasureLevel(rfPin2));
            CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(rfPin2));
            CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(rfPin2));
            CHECK_EQUAL(0.0, RF.GetMeasureRFGain(rfPin2));
            CHECK_EQUAL(msrData.sample_rate/msrData.samples, RF.GetMeasureResolutionBandwidth(rfPin2));
            CHECK_EQUAL(msrData.sample_rate, RF.GetMeasureSampleRate(rfPin2));
            CHECK_EQUAL(msrData.samples, RF.GetMeasureSamples(rfPin2));
            CHECK_EQUAL(data[i].ratio_avgs, RF.GetRatioAverages(rfPin2));
        }
        
        RF.DeleteSetup("msr_multiple");
    }
}

TEST(Negative_Vector_1Port)
{
    PrintTestName();

    if ( siteInfo == 24 ) {
        RF.DefineSetup("msr_neg", rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
    }
    else {
        RF.DefineSetup("msr_neg", rfPin2, RF_MEASURE_VECTOR);
    }
    RF.ResolveSetup("msr_neg");
    RF.SelectSetup("msr_neg");

    //bad levels
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2,   23.0 + 0.1, 1e9, 0, 512));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -120.0 - 0.1, 1e9, 0, 512));

    //bad freqs
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 300e6 - 1e3, 0, 512));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 8.5e9 + 1e3, 0, 512));
    
    //bad freq lists
    FloatS1D freqs1 = (double[]){300e6 - 1e3, 1e9, 2e9, 3e9};
    FloatS1D freqs2 = (double[]){1e9, 2e9, 3e9, 8.5e9 + 1e3};
    FloatS1D freqs3 = (double[]){599e6, 600e6};
    FloatS1D freqs4 = (double[]){600e6, 599e6};
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, freqs1, 0, 512));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, freqs2, 0, 512));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, freqs3, 0, 512));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, freqs4, 0, 512));

    //bad resbands
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 1e9, 100e3 + 0.1e3, 512));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 1e9, 0.0 - 1.0, 512));

    //bad utp averages
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 1e9, 0, 65536 + 1));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 1e9, 0, 1 - 1));

    //bad ratio avg values
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 1e9, 0, 512, 512 + 1));
    NEGATIVE(RF.SetMeasure1PortVector(rfPin2, -10, 1e9, 0, 512, 1 - 1));

    // Call DefineSetup to deselect previously selected waveforms
    if ( siteInfo == 24 ) 
        RF.DefineSetup("msr_neg", rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
    else 
        RF.DefineSetup("msr_neg", rfPin2, RF_MEASURE_VECTOR);
    RF.ResolveSetup("msr_neg");
    RF.SelectSetup("msr_neg");

    //read1portvector errors in simulator
    VERBOSE(RF.SetMeasure1PortVector(rfPin2, -10, 1e9, 0, 512));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(rfPin2));
    FloatM1D result;
    NEGATIVE(RF.Read1PortVector(rfPin2, RF_VECTOR_CARTESIAN, result, UTL_VOID)); // TODO no error, Ask Jeff why?

    RF.DeleteSetup("msr_neg");
}
#endif // TEST_VECTOR_1PORT

#ifdef TEST_VECTOR_2PORT
TEST(Vector_2Port_Single)
{
    if (siteInfo != 12 ) { // skip in PrintTestName() if not xseries
        //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
        std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
        return;
    }

    PrintTestName();

    PinML pins = rfPin1 + rfPin2;
    
    for(int f = 0; f < 2; ++f)
    {
        int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);
        double msrFreq = f ? 6e9 : 400e6;    
        REDDRAGON_MEASURE_DATA data = GetMeasureData(fcNum, isWDSP, 30e3, true);
    
        //check digitizer and measure data
        RF.DefineSetup("msr", rfPin1, rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        RF.ResolveSetup("msr");
        RF.SelectSetup("msr");
        VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -12, msrFreq, 30e3, 128));
        RF.Prepare();

        unsigned utpAverages = isWDSP ? 1092 : 1024; // max value without getting Prepare error.
        
        CHECK_EQUAL(data.if_frequency, RF.GetDigitizerCarrier(pins));
        CHECK_EQUAL(data.Dig_ConverterRate, RF.GetDigitizerConverterRate(pins));
        CHECK_EQUAL(data.Dig_DecRatio, RF.GetDigitizerDecimationRatio(pins)); 
        CHECK_EQUAL(data.Dig_FilterFrequency, RF.GetDigitizerFilterFrequency(pins)); 
        CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(pins));
        CHECK_EQUAL(data.if_frequency, RF.GetDigitizerLOFrequency(pins));
        CHECK_EQUAL(4, RF.GetDigitizerLoops(pins));
        CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(pins));
        CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(pins));
        CHECK_EQUAL(128, RF.GetMeasureAverages(pins)); 
        CHECK_EQUAL(0, RF.GetMeasureBin(pins));
        CHECK_EQUAL(data.pm_filter_frequency, RF.GetMeasureFilterFrequency(pins));
        CHECK_EQUAL(data.pm_filter_type, RF.GetMeasureFilterType(pins));
        CHECK_EQUAL(msrFreq, RF.GetMeasureFrequency(pins));
        CHECK_EQUAL(data.if_frequency, RF.GetMeasureIFFrequency(pins));
        CHECK_EQUAL(0.0, RF.GetMeasureIFGain(pins));
        CHECK_EQUAL(msrFreq+data.if_frequency, RF.GetMeasureLOFrequency(pins));
        CHECK_EQUAL(data.if_frequency, RF.GetMeasureLOOffset(pins));
        CHECK_EQUAL(-12.0, RF.GetMeasureLevel(pins));
        CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(rfPin1));
        CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(rfPin2));
        CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(pins));
        CHECK_EQUAL(0.0, RF.GetMeasureRFGain(pins));
        CHECK_EQUAL(data.sample_rate/data.samples, RF.GetMeasureResolutionBandwidth(pins));
        CHECK_EQUAL(data.sample_rate, RF.GetMeasureSampleRate(pins));
        CHECK_EQUAL(data.samples, RF.GetMeasureSamples(pins));
        CHECK_EQUAL(1, RF.GetRatioAverages(pins));
        VERBOSE(RF.StartMeasure(rfPin1));
        
        //ports will switch measure paths after direction is switched in start measure
        CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(rfPin2));
        CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(rfPin1));
        
        //check param upper limits
        if(f)
        {
            FloatS measFreq = 8.5e9;
            if (is6GHzGen)
                measFreq = 6e9;
                
            VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, 18, 0, measFreq, 100e3, utpAverages, 1, 512));
            RF.Prepare();
            CHECK_EQUAL(18, RF.GetMeasureLevel(pins));
            CHECK_EQUAL(measFreq, RF.GetMeasureFrequency(pins));
            CHECK_EQUAL(100e3, RF.GetMeasureResolutionBandwidth(rfPin2));
            CHECK_EQUAL(utpAverages, RF.GetMeasureAverages(pins)); 
            CHECK_EQUAL(512, RF.GetRatioAverages(pins));
            CHECK_EQUAL(1, RF.GetMeasureVectorWait(pins));
            
            //check DUT gain
            VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, 0, 23, 1e9, 0, 1, 0, 1));
            CHECK_EQUAL(0, RF.GetMeasureLevel(rfPin1));
            CHECK_EQUAL(0 + 23, RF.GetMeasureLevel(rfPin2));
            RF.Prepare();
            RF.StartMeasure(rfPin1);
            CHECK_EQUAL(0, RF.GetMeasureLevel(rfPin1));
            CHECK_EQUAL(0 + 23, RF.GetMeasureLevel(rfPin2));
            
            VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, 0, -120, 1e9, 0, 1, 0, 1));
            CHECK_EQUAL(0, RF.GetMeasureLevel(rfPin1));
            CHECK_EQUAL(0 - 120, RF.GetMeasureLevel(rfPin2));
            RF.Prepare();
            RF.StartMeasure(rfPin1);
            CHECK_EQUAL(0, RF.GetMeasureLevel(rfPin1));
            CHECK_EQUAL(0, RF.GetMeasureLevel(rfPin2)); 
        }
        //check param lower limits
        else
        {
            VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -120, 0, 300e6, 100, 1, 0, 1));
            RF.Prepare();
            CHECK_EQUAL(-120, RF.GetMeasureLevel(pins));
            CHECK_EQUAL(300e6, RF.GetMeasureFrequency(pins));
            CHECK_EQUAL(1, RF.GetMeasureAverages(pins)); 
            CHECK_EQUAL(1, RF.GetRatioAverages(pins));
            CHECK_EQUAL(0, RF.GetMeasureVectorWait(pins));
        }
        
        //check multiple frequencies
        FloatS1D freqs;
        if(f)
            freqs = (double[]){1e9, 2e9, 3e9, 4e9}; 
        else
            freqs = (double[]){300e6, 400e6, 500e6, 599e6}; 
             
        VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, freqs, 0, 512));
        CHECK_EQUAL(freqs[0], RF.GetMeasureFrequency(pins));
        RF.Prepare();
        VERBOSE(RF.StartMeasure(rfPin1));
        CHECK_EQUAL(freqs[freqs.GetSize()-1], RF.GetMeasureFrequency(pins));
        
        RF.DeleteSetup("msr");
    
    }
    
}

TEST(Vector_2Port_Multiple)
{
    if (siteInfo != 12 ) { // skip in PrintTestName() if not xseries
        //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
        std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
        return;
    }

    PrintTestName();

//    if ( siteInfo == 12 ) {
//    PinML pins = rfPin1 + rfPin2;  // 1+3 More than one port used for measure in the same module

//    typedef struct measure_data
//    {
//        double sample_rate;
//        unsigned long samples;
//        unsigned int  bin;
//        double if_frequency;
//        RF_FILTER_TYPE pm_filter_type;
//        double pm_filter_freq;
//        // Dig specific parameters
//        bool   Dig_DDC;
//        int    Dig_DecRatio;
//        double digFilterFreq;
//        double Dig_ConverterRate;
//        double res_band;
//        double level;
//        double gain;
//        double wait;
//        FloatS freq;
//        int numutps;
//        int ratio_avgs;
//    } measure_data;

//    const measure_data data_DigHB[8] =
//    {       // Filter Combo #1
//            //                                               <--------- DIG ---------->
//            // sample_rate, samples, bin(N/A), if_frequency,      pm_filter_type, pm_filter_freq,   DDC, DecRatio, digFilterFreq,  ConvRate, Resolution BW, Level, gain, wait, Measure freq, Num UTPs, Ratio Avgs
//            // -----------, -------, --------, ------------, -------------------, --------------, -----, --------, -------------, ---------, -------------, -----, ----, ----, ------------, --------, ----------
//            {    3.00000e6,      16,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,      128,     0.0,       384000000,      0.0,        -25,  0.0,  0.0,      2e9,            2,          2 }, // 0Hz (uses down conversion) 
//            {    3.00000e6,   30000,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,      128,     0.0,       384000000,    100.0,        -20,  0.5,  0.1,      3e9,            4,          4 }, // 100Hz
//            {    3.00000e6,   10000,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,      128,     0.0,       384000000,    300.0,        -15,  1.0,  0.2,      4e9,            8,          8 }, // 300Hz
//            {    3.00000e6,    3000,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,      128,     0.0,       384000000,   1000.0,        -10,  1.5,  0.3,      5e9,           32,         32 }, // 1kHz
//            {    3.00000e6,    1000,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,      128,     0.0,       384000000,   3000.0,         -5,  2.0,  0.4,      6e9,           64,         64 }, // 3kHz
//            {    6.00000e6,     600,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,       64,     0.0,       384000000,  10000.0,          0,  2.5,  0.6,      7e9,          128,        128 }, // 10kHz
//            {    6.00000e6,     200,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,       64,     0.0,       384000000,  30000.0,          5,  3.0,  0.8,      8e9,          256,        256 }, // 30kHz
//            {   12.00000e6,     120,        0,   1.125e6,    RF_FILTER_BAND_PASS,   1.0e6,         true,       32,     0.0,       384000000, 100000.0,         10,  3.5,  1.0,    8.5e9,          512,        512 }  // 100kHz
//     };

//    const measure_data data_WDSP[8] =
//    {       // Filter Combo #1
//            //                                                <--------- DIG ---------->
//            // sample_rate, samples, bin(N/A),  if_frequency,      pm_filter_type,  pm_filter_freq,   DDC, DecRatio, digFilterFreq, ConvRate, Resolution BW, Level, gain, wait, Measure freq, Num UTPs, Ratio Avgs
//            // -----------, -------, --------, -------------, -------------------,  --------------, -----, --------, -------------, --------, -------------, -----, ----, ----, ------------, --------, ----------
//            {   25.60000e6,     128,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9,           true,       96,     900e6,     2.4576e9,        0.0,      -25,  0.0,  0.0,      2e9,            2,          2 }, // 0Hz (uses down conversion) 
//            {    9.60000e6,   96000,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9        ,   true,      256,     900e6,     2.4576e9,      100.0,      -20,  0.5,  0.1,      3e9,            4,          4 }, // 100Hz
//            {    9.60000e6,   32000,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9,           true,      256,     900e6,     2.4576e9,      300.0,      -15,  1.0,  0.2,      4e9,            8,          8 }, // 300Hz
//            {    9.60000e6,    9600,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9,           true,      256,     900e6,     2.4576e9,     1000.0,      -10,  1.5,  0.3,      5e9,           32,         32 }, // 1kHz
//            {    9.60000e6,    3200,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9,           true,      256,     900e6,     2.4576e9,     3000.0,       -5,  2.0,  0.4,      6e9,           64,         64 }, // 3kHz
//            {    9.60000e6,     960,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9,           true,      256,     900e6,     2.4576e9,    10000.0,        0,  2.5,  0.6,      7e9,          128,        128 }, // 10kHz
//            {    9.60000e6,     320,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9,           true,      256,     900e6,     2.4576e9,    30000.0,        5,  3.0,  0.8,      8e9,          256,        256 }, // 30kHz
//            {   19.20000e6,     192,        0,  204.806250e6, RF_FILTER_LOW_PASS,  1.0e9,           true,      128,     900e6,     2.4576e9,   100000.0,       10,  3.5,  1.0,    8.5e9,          512,        512 }  // 100kHz
//    };

//    const measure_data* data = isWDSP ? data_WDSP : data_DigHB;

//    RF.DefineSetup("msr_multiple", rfPin1, rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
//    RF.ResolveSetup("msr_multiple");
//    RF.SelectSetup("msr_multiple");

//    //Resband test
//    int maxLoop = 8;
//    if (is6GHzGen)
//        maxLoop = 5;
//    for(int i = 0; i < maxLoop; ++i)
//    {
//			std::cout << "testing measure_data[" << i << "]" << std::endl;
//        VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, data[i].level, data[i].gain, data[i].freq, data[i].res_band, data[i].numutps, data[i].wait, data[i].ratio_avgs));
//        RF.Prepare();
//        CHECK_EQUAL(data[i].if_frequency, RF.GetDigitizerCarrier(pins));
//        CHECK_EQUAL(data[i].Dig_ConverterRate, RF.GetDigitizerConverterRate(pins));
//        CHECK_EQUAL(data[i].Dig_DecRatio, RF.GetDigitizerDecimationRatio(pins));
//        CHECK_EQUAL(data[i].digFilterFreq, RF.GetDigitizerFilterFrequency(pins));
//        CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(pins));
//        CHECK_EQUAL(data[i].if_frequency, RF.GetDigitizerLOFrequency(pins));
//        CHECK_EQUAL(4*data[i].ratio_avgs, RF.GetDigitizerLoops(pins));
//        CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(pins));
//        CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(pins));
//        CHECK_EQUAL(data[i].numutps, RF.GetMeasureAverages(pins));
//        CHECK_EQUAL(data[i].bin, RF.GetMeasureBin(pins));
//        CHECK_EQUAL(data[i].pm_filter_freq, RF.GetMeasureFilterFrequency(pins));
//        CHECK_EQUAL(data[i].pm_filter_type, RF.GetMeasureFilterType(pins));
//        CHECK_EQUAL(data[i].freq, RF.GetMeasureFrequency(pins));
//        CHECK_EQUAL(data[i].if_frequency, RF.GetMeasureIFFrequency(pins));
//        CHECK_EQUAL(0.0, RF.GetMeasureIFGain(pins));
//        CHECK_EQUAL(data[i].freq+data[i].if_frequency, RF.GetMeasureLOFrequency(pins));
//        CHECK_EQUAL(data[i].if_frequency, RF.GetMeasureLOOffset(pins));
//        CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(rfPin1));
//        CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(rfPin2));
//        CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(pins));
//        CHECK_EQUAL(0.0, RF.GetMeasureRFGain(pins));
//        CHECK_EQUAL(data[i].sample_rate/data[i].samples, RF.GetMeasureResolutionBandwidth(pins));
//        CHECK_EQUAL(data[i].sample_rate, RF.GetMeasureSampleRate(pins));
//        CHECK_EQUAL(data[i].samples, RF.GetMeasureSamples(pins));
//        CHECK_EQUAL(data[i].ratio_avgs, RF.GetRatioAverages(pins));
//        CHECK_EQUAL(data[i].wait, RF.GetMeasureVectorWait(pins));
//        CHECK_EQUAL(data[i].level, RF.GetMeasureLevel(rfPin1));
//        CHECK_EQUAL(data[i].level + data[i].gain, RF.GetMeasureLevel(rfPin2));
//    }

//    RF.DeleteSetup("msr_multiple");
//    }  // Single brink 2 sites only
    
    PinML pins = rfPin1 + rfPin2;
    
    typedef struct measure_data
    {
        double res_band;
        double level;
        double gain;
        double wait;
        FloatS freq;
        int numutps;
        int ratio_avgs;
    } measure_data;
    
    for(int f = 0; f < 2; ++f)
    {
        const measure_data data[8] = 
        {   // Filter Combo #1
            // 
            //Resolution BW  Level  DUTGain, wait   Measure freq  Num UTPs  Ratio Avgs
            //-------------, -----, ------, ------, ------------, --------, ----------
            {     0.0,        -25,    0.0,   0.0,   f ? 2e9 : 300e6,   2,          2 }, // 0Hz (uses down conversion) 
            {   100.0,        -20,    0.5,   0.1,   f ? 3e9 : 350e6,   4,          4 }, // 100Hz
            {   300.0,        -15,    1.0,   0.2,   f ? 4e9 : 400e6,   8,          8 }, // 300Hz
            {  1000.0,        -10,    1.5,   0.3,   f ? 5e9 : 450e6,  32,         32 }, // 1kHz
            {  3000.0,         -5,    2.0,   0.4,   f ? 6e9 : 500e6,  64,         64 }, // 3kHz
            { 10000.0,          0,    2.5,   0.6,   f ? 7e9 : 550e6, 128,        128 }, // 10kHz
            { 30000.0,          5,    3.0,   0.8,   f ? 8e9 : 575e6, 256,        256 }, // 30kHz
            {100000.0,         10,    3.5,   1.0,   f ? 8.5e9 : 599e6, 512,      512 }  // 100kHz
        };
           
        RF.DefineSetup("msr_multiple", rfPin1, rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        RF.ResolveSetup("msr_multiple");
        RF.SelectSetup ("msr_multiple");
    
        //Resband test
        int maxLoop = 8;
        if (f && is6GHzGen)
            maxLoop = 5;
            
        for(int i = 0; i < maxLoop; ++i)
        {
            int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);  
            REDDRAGON_MEASURE_DATA msrData = GetMeasureData(fcNum, isWDSP, data[i].res_band, true);
            
            std::cout << "testing measure_data[" << i << "]" << std::endl;
            VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, data[i].level, data[i].gain, data[i].freq, data[i].res_band, data[i].numutps, data[i].wait, data[i].ratio_avgs));  
            RF.Prepare();
            CHECK_EQUAL(msrData.if_frequency, RF.GetDigitizerCarrier(pins));
            CHECK_EQUAL(msrData.Dig_ConverterRate, RF.GetDigitizerConverterRate(pins));
            CHECK_EQUAL(msrData.Dig_DecRatio, RF.GetDigitizerDecimationRatio(pins)); 
            CHECK_EQUAL(msrData.Dig_FilterFrequency, RF.GetDigitizerFilterFrequency(pins));
            CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(pins));
            CHECK_EQUAL(msrData.if_frequency, RF.GetDigitizerLOFrequency(pins));
            CHECK_EQUAL(4*data[i].ratio_avgs, RF.GetDigitizerLoops(pins));
            CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(pins));
            CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(pins));
            CHECK_EQUAL(data[i].numutps, RF.GetMeasureAverages(pins)); 
            CHECK_EQUAL(0, RF.GetMeasureBin(pins));
            CHECK_EQUAL(msrData.pm_filter_frequency, RF.GetMeasureFilterFrequency(pins));
            CHECK_EQUAL(msrData.pm_filter_type, RF.GetMeasureFilterType(pins));
            CHECK_EQUAL(data[i].freq, RF.GetMeasureFrequency(pins));
            CHECK_EQUAL(msrData.if_frequency, RF.GetMeasureIFFrequency(pins));
            CHECK_EQUAL(0.0, RF.GetMeasureIFGain(pins));
            CHECK_EQUAL(data[i].freq+msrData.if_frequency, RF.GetMeasureLOFrequency(pins));
            CHECK_EQUAL(msrData.if_frequency, RF.GetMeasureLOOffset(pins));
            CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(rfPin1));
            CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(rfPin2));
            CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(pins));
            CHECK_EQUAL(0.0, RF.GetMeasureRFGain(pins));
            CHECK_EQUAL(msrData.sample_rate/msrData.samples, RF.GetMeasureResolutionBandwidth(pins));
            CHECK_EQUAL(msrData.sample_rate, RF.GetMeasureSampleRate(pins));
            CHECK_EQUAL(msrData.samples, RF.GetMeasureSamples(pins));
            CHECK_EQUAL(data[i].ratio_avgs, RF.GetRatioAverages(pins));
            CHECK_EQUAL(data[i].wait, RF.GetMeasureVectorWait(pins));        
            CHECK_EQUAL(data[i].level, RF.GetMeasureLevel(rfPin1));
            CHECK_EQUAL(data[i].level + data[i].gain, RF.GetMeasureLevel(rfPin2));
        }
        
        RF.DeleteSetup("msr_multiple");
    }
}

TEST(Negative_Vector_2Port)
{
    if (siteInfo == 24 ) { // skip in PrintTestName() if not xseries
        //OpVar(__CLASS_NAME__.c_str()).SetContent(StringS("FALSE"));
        std::cout << "TEST(" << __CLASS_NAME__ << "):" << __LINE__ << " skipping... The test is disabled." << std::endl;
        return;
    }

    PrintTestName();

    if ( siteInfo != 24 ) {
    if ( siteInfo == 12 ) {
        RF.DefineSetup("msr_neg", rfPin1, rfPin2, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
    }
    else {
	// Warning: Invalid setup: Cannot resolve generators/awgs. Setup "msr_neg".
	// Just check parameters with Warnings
        RF.DefineSetup("msr_neg", rfPin1, rfPin2, RF_MEASURE_VECTOR);
    }
    RF.ResolveSetup("msr_neg");
    RF.SelectSetup("msr_neg");

    //bad levels
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, 23.0 + 0.1, 1e9, 0, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -174.0 - 0.1, 1e9, 0, 512));

    //bad dut gains
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, 0, 23.0 + 0.1, 1e9, 0, 512, 0));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, 0, -174.0 - 0.1, 1e9, 0, 512, 0));

    //bad freqs
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 300e6 - 1e3, 0, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 8.5 + 1e3, 0, 512));

    //bad freq lists
    FloatS1D freqs1 = (double[]){300e6 - 1e3, 1e9, 2e9, 3e9};
    FloatS1D freqs2 = (double[]){1e9, 2e9, 3e9, 8.5e9 + 1e3};
    FloatS1D freqs3 = (double[]){599e6, 600e6};
    FloatS1D freqs4 = (double[]){600e6, 599e6};
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, freqs1, 0, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, freqs2, 0, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, freqs3, 0, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, freqs4, 0, 512));

    //bad resbands
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 1e9, 100e3 + 0.1e3, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 1e9, 0.0 - 1.0, 512));

    //bad utp averages
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 1e9, 0, 65536 + 1));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 1e9, 0, 1 - 1));

    //bad ratio avg values
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 0, 1e9, 0, 512, 0, 512 + 1));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 0, 1e9, 0, 512, 0, 1 - 1));

    //bad wait times
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 0, 1e9, 0, 512, 1 + 0.1, 1));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 0, 1e9, 0, 512, 0 - 0.1, 1));

    //invalid pin uses
    PinML pins = rfPin1 + rfPin2;
    NEGATIVE(RF.SetMeasure2PortVector(rfPin1, rfPin1, -10, 1e9, 0, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin2, rfPin2, -10, 1e9, 0, 512));
    NEGATIVE(RF.SetMeasure2PortVector(rfPin2, rfPin1, -10, 1e9, 0, 512));

    VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 1e9, 0, 512));
    VERBOSE(RF.Prepare());
    NEGATIVE(RF.StartMeasure(rfPin2));
    VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 1e9, 0, 512));
    VERBOSE(RF.Prepare());
    NEGATIVE(RF.StartMeasure(rfPins12));
    VERBOSE(RF.SetMeasure2PortVector(rfPin1, rfPin2, -10, 1e9, 0, 512));
    VERBOSE(RF.Prepare());
    NEGATIVE(RF.StartMeasure(rfPin2 + rfPin1));

    RF.DeleteSetup("msr_neg");
    } // disable dual brick 4 sites
}
#endif  // TEST_VECTOR_2PORT

#ifdef TEST_MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure (Single)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasure_Single)
{
    PrintTestName();

    BoolM1D bm1d;
    FloatM1D fm1d;
    VERBOSE(RF.DefineSetup("SetupSetMeasure_Single", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupSetMeasure_Single"));
    VERBOSE(RF.SelectSetup("SetupSetMeasure_Single"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    for(int f = 0; f < 2; ++f)
    {
        for(int m = RF_SCALAR; m <= RF_REFLECTED; ++m)
        {
            std::string filterRange = f ? " - High Freq Filter Range" : " - Low Freq Filter Range";
            double msrFreq = f ? 1.21e9 : 400e6;
            RFMeasureModeS mode(m);        
            RFAverageModeS avgMode(mode == RF_INCIDENT ? RF_AVERAGE_POWER : RF_AVERAGE_UTP);
            RFPrecisionS precMode(mode == RF_INCIDENT ? RF_LOW_PRECISION : RF_HIGH_PRECISION);
            
            std::string modeStr = "";
            if(mode == RF_INCIDENT)
                modeStr = " INCIDENT";
            else if(mode == RF_REFLECTED)
                modeStr = " REFLECTED";    
            
            subTestHeader("SetMeasure - Simple" + modeStr + filterRange);
            
            if(mode == RF_REFLECTED)
                VERBOSE(RF.SetMeasure(/*Pins=*/ rfPins12, /*Mode=*/ mode, /*MaxLevel=*/ -20.0, /*Frequency=*/ msrFreq, /*ResBand=*/ 100, /*Averages=*/ 8));
            else
                VERBOSE(RF.SetMeasure(/*Pins=*/ rfPins12, /*Mode=*/ mode, /*MaxLevel=*/ -20.0, /*Frequency=*/ msrFreq, /*ResBand=*/ 100, /*Averages=*/ 8, /*AverageMode=*/ avgMode));
            
            VERBOSE(RF.Prepare());
            
            if(mode == RF_SCALAR)
            {
                VERBOSE(RF.ReadPowerUser(rfPins12, 294.912e+06,         fm1d, UTL_VOID));
                VERBOSE(RF.ReadPowerUser(rfPins12, 294.912e+06 + 500e3, fm1d, UTL_VOID));
                VERBOSE(RF.ReadPowerUser(rfPins12, 294.912e+06 - 500e3, fm1d, UTL_VOID));
                VERBOSE(RF.ReadPowerUser(rfPins12, 294.912e+06 + 1e6,   fm1d, UTL_VOID));
                VERBOSE(RF.ReadPowerUser(rfPins12, 294.912e+06 - 1e6,   fm1d, UTL_VOID));
            }
            
            //wdsp low = 17, high = 9, dighb low = 1, high = 8
            int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);
            
            REDDRAGON_MEASURE_DATA data = GetMeasureData(fcNum, isWDSP, 100);
            
            VERBOSE_CHECK_CLOSE(rfPins12,  data.if_frequency, RF.GetDigitizerCarrier(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, data.Dig_ConverterRate, RF.GetDigitizerConverterRate(rfPins12), 1);
            VERBOSE_CHECK_EQUAL(rfPins12, data.Dig_DecRatio,    RF.GetDigitizerDecimationRatio(rfPins12));
            VERBOSE_CHECK_CLOSE(rfPins12, data.Dig_FilterFrequency, RF.GetDigitizerFilterFrequency(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetDigitizerIFFrequency(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12,  data.if_frequency, RF.GetDigitizerLOFrequency(rfPins12), 1);
            VERBOSE_CHECK_EQUAL(rfPins12, 1,           RF.GetDigitizerLoops(rfPins12));
            VERBOSE_CHECK_EQUAL(rfPins12, precMode, RF.GetDigitizerPrecision(rfPins12));
            VERBOSE_CHECK_EQUAL(rfPins12, avgMode,    RF.GetMeasureAverageMode(rfPins12));
            VERBOSE_CHECK_EQUAL(rfPins12, 8,           RF.GetMeasureAverages(rfPins12));
            VERBOSE_CHECK_EQUAL(rfPins12, 0,           RF.GetMeasureBin(rfPins12));
            VERBOSE_CHECK_CLOSE(rfPins12, data.diplexer_frequency,       RF.GetMeasureDiplexerFrequency(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, data.pm_filter_frequency,         RF.GetMeasureFilterFrequency(rfPins12), 1);
            VERBOSE_CHECK_EQUAL(rfPins12, data.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
            VERBOSE_CHECK_CLOSE(rfPins12, msrFreq,      RF.GetMeasureFrequency(rfPins12), 1);
            VERBOSE_CHECK_EQUAL(rfPins12, 1,           RF.GetMeasureHarmonic(rfPins12));
            VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency,  RF.GetMeasureIFFrequency(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureIFGain(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, msrFreq*1 + data.if_frequency, RF.GetMeasureLOFrequency(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, (RF.GetMeasureFrequency(rfPins12) * RF.GetMeasureHarmonic(rfPins12)) + RF.GetMeasureIFFrequency(rfPins12), RF.GetMeasureLOFrequency(rfPins12), 1); // MeasureLOFrequency = (MeasureFrequency * MeasureHarmonic) + MeasureIFFrequency
            VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency,  RF.GetMeasureLOOffset(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, -20.0,       RF.GetMeasureLevel(rfPins12), 1);
            VERBOSE_CHECK_EQUAL(rfPins12, mode,   RF.GetMeasureMode(rfPins12));
            VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureOccupiedBandwidth(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureRFGain(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, 100,         RF.GetMeasureResolutionBandwidth(rfPins12), 1);
            VERBOSE_CHECK_CLOSE(rfPins12, data.sample_rate,  RF.GetMeasureSampleRate(rfPins12), 1);
            VERBOSE_CHECK_EQUAL(rfPins12, data.samples,  RF.GetMeasureSamples(rfPins12));
            VERBOSE(RF.StartMeasure(rfPins12));
            VERBOSE(RF.Wait(rfPins12));
            VERBOSE(RF.ReadDigitizerOverrangeFlag(rfPins12, bm1d, UTL_VOID)); 
            VERBOSE_CHECK_EQUAL(rfPins12, false, bm1d);
            VERBOSE(RF.ReadPower(rfPins12, fm1d, UTL_VOID));
            VERBOSE(RF.ReadPowerUser(rfPins12, 1.11e6, fm1d, UTL_VOID));
        }
    }
    
    VERBOSE(RF.DeleteSetup("SetupSetMeasure_Single"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure (Multiple)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasure_Multiple)
{
    PrintTestName();

    BoolM1D bm1d;
    FloatM1D fm1d;
    VERBOSE(RF.DefineSetup("SetupSetMeasure_Multiple", rfPins34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupSetMeasure_Multiple"));
    VERBOSE(RF.SelectSetup("SetupSetMeasure_Multiple"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    struct SetMeasureTestStruct {
        // Input parameters
        std::string     subTestHeader;
        RF_MEASURE_MODE measMode;
        double          maxLevel;
        double          resolutionBW;
        int             numAverages;
    };
    
    for(int f = 0; f < 2; ++f)
    {    
        std::string filterRange = f ? "-HighFreqFilter" : "-LowFreqFilter";
        double msrFreq = f ? 1.21e9 : 400e6;
        int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);
        
        SetMeasureTestStruct setMeasureTestData[] = {
            // ------------------------------- Input parameters -----------------------------
            // subTestHeader,      measMode,   maxLevel,  resolutionBW, numAverages
            { "SetMeasure-0Hz",    RF_SCALAR,       -1.0,      0.0,           4},
            { "SetMeasure-100Hz",  RF_SCALAR,       -2.0,      100,           8},
            { "SetMeasure-300Hz",  RF_INCIDENT,     -3.0,      300,          16},
            { "SetMeasure-1kHz",   RF_REFLECTED,    -4.0,     1000,          64},
            { "SetMeasure-3kHz",   RF_SCALAR,       -5.0,     3000,         128},
            { "SetMeasure-10kHz",  RF_INCIDENT,     -6.0,    10000,          64},
            { "SetMeasure-30kHz",  RF_REFLECTED,    -7.0,    30000,          32},
            { "SetMeasure-100kHz", RF_SCALAR,       -8.0,   100000,          16}
        };
        
        int numSetMeasureTestData = sizeof(setMeasureTestData)/sizeof(setMeasureTestData[0]);//isWDSP? (sizeof(setMeasureTestData_WDSP) / sizeof(setMeasureTestData_WDSP[0])) : (sizeof(setMeasureTestData_DigHB) / sizeof(setMeasureTestData_DigHB[0]));
          
        for (int ii = 0; ii < numSetMeasureTestData; ++ii)
        {
            REDDRAGON_MEASURE_DATA data = GetMeasureData(fcNum, isWDSP, setMeasureTestData[ii].resolutionBW);
            
            double actualResband = setMeasureTestData[ii].resolutionBW == 0 ? data.Dig_ConverterRate/(data.Dig_DecRatio * data.samples) : setMeasureTestData[ii].resolutionBW;
            
            subTestHeader(setMeasureTestData[ii].subTestHeader + filterRange);
            VERBOSE(RF.SetMeasure(/*Pins=*/ rfPins34, /*Mode=*/ setMeasureTestData[ii].measMode, /*MaxLevel=*/ setMeasureTestData[ii].maxLevel, /*Frequency=*/ msrFreq, /*ResBand=*/ setMeasureTestData[ii].resolutionBW, /*Averages=*/ setMeasureTestData[ii].numAverages));
            VERBOSE(RF.Prepare());
            double rbwTolerance  = setMeasureTestData[ii].resolutionBW == 0 ? 1 : setMeasureTestData[ii].resolutionBW * 0.15;
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,       RF.GetDigitizerCarrier(rfPins34), 1);          // Should be same as column B, IF Freq
            VERBOSE_CHECK_CLOSE(rfPins34, data.Dig_ConverterRate, RF.GetDigitizerConverterRate(rfPins34), 1);    // column G
            VERBOSE_CHECK_EQUAL(rfPins34, data.Dig_DecRatio,         RF.GetDigitizerDecimationRatio(rfPins34));     // column H
            VERBOSE_CHECK_CLOSE(rfPins34, data.Dig_FilterFrequency,                                   RF.GetDigitizerFilterFrequency(rfPins34), 1);  // should be 300MHz in the DIGHB for selecting 200MHz BPF Fc 300
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                     RF.GetDigitizerIFFrequency(rfPins34), 1);      // 0
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,       RF.GetDigitizerLOFrequency(rfPins34), 1);      // column B
            VERBOSE_CHECK_EQUAL(rfPins34, 1,                                       RF.GetDigitizerLoops(rfPins34));               // 1
            VERBOSE_CHECK_EQUAL(rfPins34, RF_HIGH_PRECISION,                       RF.GetDigitizerPrecision(rfPins34));
            VERBOSE_CHECK_EQUAL(rfPins34, RF_AVERAGE_UTP,                          RF.GetMeasureAverageMode(rfPins34));
            VERBOSE_CHECK_EQUAL(rfPins34, setMeasureTestData[ii].numAverages,      RF.GetMeasureAverages(rfPins34));
            VERBOSE_CHECK_EQUAL(rfPins34, 0,          RF.GetMeasureBin(rfPins34));                   // 0
            VERBOSE_CHECK_CLOSE(rfPins34, data.diplexer_frequency,                                   RF.GetMeasureDiplexerFrequency(rfPins34), 1);  // defaults to 400MHz diplexer
            VERBOSE_CHECK_CLOSE(rfPins34, data.pm_filter_frequency,                                     RF.GetMeasureFilterFrequency(rfPins34), 1);    // 1GHz
            VERBOSE_CHECK_EQUAL(rfPins34, data.pm_filter_type,                      RF.GetMeasureFilterType(rfPins34));            // LOW_PASS
            VERBOSE_CHECK_CLOSE(rfPins34, msrFreq,        RF.GetMeasureFrequency(rfPins34), 1);          // same as input, setMeasureTestData[ii].frequency = 1.21e9
            VERBOSE_CHECK_EQUAL(rfPins34, 1,                                       RF.GetMeasureHarmonic(rfPins34));              // 1
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,       RF.GetMeasureIFFrequency(rfPins34), 1);        // column B
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                     RF.GetMeasureIFGain(rfPins34), 1);             // This is cal based, without it 0
            VERBOSE_CHECK_CLOSE(rfPins34, ((msrFreq * 1) +
                                             data.if_frequency),     RF.GetMeasureLOFrequency(rfPins34), 1);        // frequency ( = 1.21e9) * harmonic=1 + column B
            VERBOSE_CHECK_CLOSE(rfPins34, ((RF.GetMeasureFrequency(rfPins34) * RF.GetMeasureHarmonic(rfPins34)) + 
                                             RF.GetMeasureIFFrequency(rfPins34)),  RF.GetMeasureLOFrequency(rfPins34), 1);        // MeasureLOFrequency = (MeasureFrequency * MeasureHarmonic) + MeasureIFFrequency
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,     RF.GetMeasureLOOffset(rfPins34), 1);           // column B
            VERBOSE_CHECK_CLOSE(rfPins34, setMeasureTestData[ii].maxLevel,         RF.GetMeasureLevel(rfPins34), 1);              // same as input, setMeasureTestData[ii].maxLevel
            VERBOSE_CHECK_EQUAL(rfPins34, setMeasureTestData[ii].measMode,         RF.GetMeasureMode(rfPins34));                  // For SetMeasure its SCALAR
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                     RF.GetMeasureOccupiedBandwidth(rfPins34), 1);  // 0 (for now, will have to revisit)
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                     RF.GetMeasureRFGain(rfPins34), 1);             // This is cal based, without it 0
            VERBOSE_CHECK_CLOSE(rfPins34, actualResband,     RF.GetMeasureResolutionBandwidth(rfPins34), rbwTolerance);// same as input, setMeasureTestData[ii].resolutionBW
            VERBOSE_CHECK_CLOSE(rfPins34, data.sample_rate,   RF.GetMeasureSampleRate(rfPins34), 1);         // same as input, column C
            VERBOSE_CHECK_EQUAL(rfPins34, data.samples,      RF.GetMeasureSamples(rfPins34));               // same as inout, column D
            VERBOSE(RF.StartMeasure(rfPins34));
            VERBOSE(RF.Wait(rfPins34));
            VERBOSE(RF.ReadDigitizerOverrangeFlag(rfPins34, bm1d, UTL_VOID)); 
            VERBOSE_CHECK_EQUAL(rfPins34, false, bm1d);
            VERBOSE(RF.ReadPower(rfPins34, fm1d, UTL_VOID));
            VERBOSE(RF.ReadPowerUser(rfPins34, 1.11e6, fm1d, UTL_VOID));
        }
    }
    VERBOSE(RF.DeleteSetup("SetupSetMeasure_Multiple"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureHarmonic (Single)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureHarmonic_Single)
{
    PrintTestName();

    BoolM1D bm1d;
    FloatM1D fm1d;
    VERBOSE(RF.DefineSetup("SetupSetMeasureHarmonic_Single", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupSetMeasureHarmonic_Single"));
    VERBOSE(RF.SelectSetup("SetupSetMeasureHarmonic_Single"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
    
    for(int f = 0; f < 2; ++f)
    {
        std::string filterRange = f ? " - High Freq Filter Range" : " - Low Freq Filter Range";
        double msrFreq = f ? 700e6 : 100e6;  
    
        subTestHeader("SetMeasureHarmonic - Simple" + filterRange);
        VERBOSE(RF.SetMeasureHarmonic(/*Pins=*/ rfPins12, /*HarmonicLevel=*/ -2.0, /*Frequency=*/ msrFreq, /*Harmonic=*/ 2, /*ResBand=*/ 100, /*Averages=*/ 8));
        VERBOSE(RF.Prepare());
        
        //wdsp low = 17, high = 9, dighb low = 1, high = 8
        int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);
        
        REDDRAGON_MEASURE_DATA data = GetMeasureData(fcNum, isWDSP, 100);
        
        VERBOSE_CHECK_CLOSE(rfPins12,  data.if_frequency, RF.GetDigitizerCarrier(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, data.Dig_ConverterRate, RF.GetDigitizerConverterRate(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, data.Dig_DecRatio,    RF.GetDigitizerDecimationRatio(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, data.Dig_FilterFrequency, RF.GetDigitizerFilterFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetDigitizerIFFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12,  data.if_frequency, RF.GetDigitizerLOFrequency(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, 1,           RF.GetDigitizerLoops(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, RF_HIGH_PRECISION, RF.GetDigitizerPrecision(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, RF_AVERAGE_UTP,    RF.GetMeasureAverageMode(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, 8,           RF.GetMeasureAverages(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, 0,           RF.GetMeasureBin(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, data.diplexer_frequency,       RF.GetMeasureDiplexerFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, data.pm_filter_frequency,         RF.GetMeasureFilterFrequency(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, data.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, msrFreq,      RF.GetMeasureFrequency(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, 2,           RF.GetMeasureHarmonic(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency,  RF.GetMeasureIFFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureIFGain(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, msrFreq*2 + data.if_frequency, RF.GetMeasureLOFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, (RF.GetMeasureFrequency(rfPins12) * RF.GetMeasureHarmonic(rfPins12)) + RF.GetMeasureIFFrequency(rfPins12), RF.GetMeasureLOFrequency(rfPins12), 1); // MeasureLOFrequency = (MeasureFrequency * MeasureHarmonic) + MeasureIFFrequency
        VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency,  RF.GetMeasureLOOffset(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, -2.0,       RF.GetMeasureLevel(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, RF_REFLECTED,   RF.GetMeasureMode(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureOccupiedBandwidth(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureRFGain(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 100,         RF.GetMeasureResolutionBandwidth(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, data.sample_rate,  RF.GetMeasureSampleRate(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, data.samples,  RF.GetMeasureSamples(rfPins12));
        
        VERBOSE(RF.StartMeasure(rfPins12));
        VERBOSE(RF.Wait(rfPins12));
        VERBOSE(RF.ReadDigitizerOverrangeFlag(rfPins12, bm1d, UTL_VOID)); 
        VERBOSE_CHECK_EQUAL(rfPins12, false, bm1d);
        VERBOSE(RF.ReadPower(rfPins12, fm1d, UTL_VOID));
        VERBOSE(RF.ReadPowerUser(rfPins12, 1.11e6, fm1d, UTL_VOID));
    }
    
    VERBOSE(RF.DeleteSetup("SetupSetMeasureHarmonic_Single"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureHarmonic (Multiple)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureHarmonic_Multiple)
{
    PrintTestName();

    BoolM1D bm1d;
    FloatM1D fm1d;
    VERBOSE(RF.DefineSetup("SetupSetMeasureHarmonic_Multiple", rfPins34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupSetMeasureHarmonic_Multiple"));
    VERBOSE(RF.SelectSetup("SetupSetMeasureHarmonic_Multiple"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    struct SetMeasureHarmonicTestStruct {
        // Input parameters
        std::string     subTestHeader;
        double          harmonicLevel;
        int             harmonic;
        double          resolutionBW;
        int             numAverages;
    };
    
       SetMeasureHarmonicTestStruct setMeasHarmonicTestData[] = {
        // When using Filter Combo 9
        // --------------------------------- Input parameters ---------------------------------
        //         subTestHeader, harmonicLevel,    harmonic, resolutionBW, numAverages  
        { "SetMeasureHarmonic-0Hz",          -2.0,          1,            0,           8},        
        { "SetMeasureHarmonic-100Hz",        -2.0,          1,          100,           8},
        { "SetMeasureHarmonic-300Hz",        -3.0,          3,          300,          16},
        { "SetMeasureHarmonic-1kHz",         -4.0,          2,         1000,          64},
        { "SetMeasureHarmonic-3kHz",         -5.0,          1,         3000,         128},
        { "SetMeasureHarmonic-10kHz",        -6.0,          5,        10000,          64},
        { "SetMeasureHarmonic-30kHz",        -7.0,          4,        30000,          32},
        { "SetMeasureHarmonic-100kHz",       -8.0,          1,       100000,          16}
    };
    
    int numSetMeasHarmonicTestData = (sizeof(setMeasHarmonicTestData) / sizeof(setMeasHarmonicTestData[0]));
    
    for(int f = 0; f < 2; ++f)
    {    
        std::string filterRange = f ? "-HighFreqFilter" : "-LowFreqFilter";
        double msrFreq = f ? 700e6 : 100e6;  
        int fcNum = f ? (isWDSP ? 9 : 8) : (isWDSP ? 17 : 1);
        
        for (int ii = 0; ii < numSetMeasHarmonicTestData; ++ii)
        {
        
            REDDRAGON_MEASURE_DATA data = GetMeasureData(fcNum, isWDSP, setMeasHarmonicTestData[ii].resolutionBW);
                
            double actualResband = setMeasHarmonicTestData[ii].resolutionBW == 0 ? data.Dig_ConverterRate/(data.Dig_DecRatio * data.samples) : setMeasHarmonicTestData[ii].resolutionBW;
                        
            subTestHeader(setMeasHarmonicTestData[ii].subTestHeader + filterRange);
            VERBOSE(RF.SetMeasureHarmonic(/*Pins=*/ rfPins34, /*HarmonicLevel=*/ setMeasHarmonicTestData[ii].harmonicLevel, /*Frequency=*/ msrFreq, /*Harmonic=*/ setMeasHarmonicTestData[ii].harmonic, /*ResBand=*/ setMeasHarmonicTestData[ii].resolutionBW, /*Averages=*/ setMeasHarmonicTestData[ii].numAverages, RF_REFLECTED));
            VERBOSE(RF.Prepare());
            double rbwTolerance  = setMeasHarmonicTestData[ii].resolutionBW == 0 ? 1 : setMeasHarmonicTestData[ii].resolutionBW * 0.15;
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,       RF.GetDigitizerCarrier(rfPins34), 1);          // Should be same as column B, IF Freq
            VERBOSE_CHECK_CLOSE(rfPins34, data.Dig_ConverterRate, RF.GetDigitizerConverterRate(rfPins34), 1);    // column G
            VERBOSE_CHECK_EQUAL(rfPins34, data.Dig_DecRatio,         RF.GetDigitizerDecimationRatio(rfPins34));     // column H
            VERBOSE_CHECK_CLOSE(rfPins34, data.Dig_FilterFrequency,                                        RF.GetDigitizerFilterFrequency(rfPins34), 1);  // should be 300MHz in the DIGHB for selecting 200MHz BPF Fc 300
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                          RF.GetDigitizerIFFrequency(rfPins34), 1);      // 0
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,       RF.GetDigitizerLOFrequency(rfPins34), 1);      // column B
            VERBOSE_CHECK_EQUAL(rfPins34, 1,                                            RF.GetDigitizerLoops(rfPins34));               // 1
            VERBOSE_CHECK_EQUAL(rfPins34, RF_HIGH_PRECISION,                            RF.GetDigitizerPrecision(rfPins34));
            VERBOSE_CHECK_EQUAL(rfPins34, RF_AVERAGE_UTP,                               RF.GetMeasureAverageMode(rfPins34));
            VERBOSE_CHECK_EQUAL(rfPins34, setMeasHarmonicTestData[ii].numAverages,      RF.GetMeasureAverages(rfPins34));
            VERBOSE_CHECK_EQUAL(rfPins34, 0,          RF.GetMeasureBin(rfPins34));                   // 0
            VERBOSE_CHECK_CLOSE(rfPins34, data.diplexer_frequency,                                        RF.GetMeasureDiplexerFrequency(rfPins34), 1);  // defaults to 400MHz diplexer
            VERBOSE_CHECK_CLOSE(rfPins34, data.pm_filter_frequency,                                          RF.GetMeasureFilterFrequency(rfPins34), 1);    // 1GHz
            VERBOSE_CHECK_EQUAL(rfPins34, data.pm_filter_type,                           RF.GetMeasureFilterType(rfPins34));            // LOW_PASS
            VERBOSE_CHECK_CLOSE(rfPins34, msrFreq,        RF.GetMeasureFrequency(rfPins34), 1);          // same as input, setMeasHarmonicTestData[ii].frequency = 1.21e9
            VERBOSE_CHECK_EQUAL(rfPins34, setMeasHarmonicTestData[ii].harmonic,         RF.GetMeasureHarmonic(rfPins34));              // same as input, setMeasHarmonicTestData[ii].harmonic = 1
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,       RF.GetMeasureIFFrequency(rfPins34), 1);        // column B
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                          RF.GetMeasureIFGain(rfPins34), 1);             // This is cal based, without it 0
            VERBOSE_CHECK_CLOSE(rfPins34, ((msrFreq * setMeasHarmonicTestData[ii].harmonic) + 
                                             data.if_frequency),     RF.GetMeasureLOFrequency(rfPins34), 1);        // frequency ( = 1.21e9) * harmonic + column B
            VERBOSE_CHECK_CLOSE(rfPins34, ((RF.GetMeasureFrequency(rfPins34) * RF.GetMeasureHarmonic(rfPins34)) + 
                                             RF.GetMeasureIFFrequency(rfPins34)),       RF.GetMeasureLOFrequency(rfPins34), 1);        // MeasureLOFrequency = (MeasureFrequency * MeasureHarmonic) + MeasureIFFrequency
            VERBOSE_CHECK_CLOSE(rfPins34, data.if_frequency,     RF.GetMeasureLOOffset(rfPins34), 1);           // column B
            VERBOSE_CHECK_CLOSE(rfPins34, setMeasHarmonicTestData[ii].harmonicLevel,    RF.GetMeasureLevel(rfPins34), 1);              // same as input, setMeasHarmonicTestData[ii].harmonicLevel
            VERBOSE_CHECK_EQUAL(rfPins34, RF_REFLECTED /*setMeasHarmonicTestData[ii].measMode*/,         RF.GetMeasureMode(rfPins34));                  // For Harmonics its REFLECTED, for RedDragon its ???. For SetMeasure its SCALAR
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                          RF.GetMeasureOccupiedBandwidth(rfPins34), 1);  // 0 (for now, will have to revisit)
            VERBOSE_CHECK_CLOSE(rfPins34, 0.0,                                          RF.GetMeasureRFGain(rfPins34), 1);             // This is cal based, without it 0
            VERBOSE_CHECK_CLOSE(rfPins34, actualResband,     RF.GetMeasureResolutionBandwidth(rfPins34), rbwTolerance);// same as input, setMeasHarmonicTestData[ii].resolutionBW
            VERBOSE_CHECK_CLOSE(rfPins34, data.sample_rate,   RF.GetMeasureSampleRate(rfPins34), 1);         // same as input, column C
            VERBOSE_CHECK_EQUAL(rfPins34, data.samples,      RF.GetMeasureSamples(rfPins34));               // same as inout, column D
            VERBOSE(RF.StartMeasure(rfPins34));
            VERBOSE(RF.Wait(rfPins34));
            VERBOSE(RF.ReadDigitizerOverrangeFlag(rfPins34, bm1d, UTL_VOID)); 
            VERBOSE_CHECK_EQUAL(rfPins34, false, bm1d);
            VERBOSE(RF.ReadPower(rfPins34, fm1d, UTL_VOID));
            VERBOSE(RF.ReadPowerUser(rfPins34, 1.11e6, fm1d, UTL_VOID));
        }
    }
    
    VERBOSE(RF.DeleteSetup("SetupSetMeasureHarmonic_Multiple"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser, SetDigitizer (Single)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureUser_SetDigitizer_Single)
{
    PrintTestName();

    BoolM1D bm1d;
    FloatM1D fm1d;
    VERBOSE(RF.DefineSetup("SetMeasureUser_SetDigitizer_Single", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetMeasureUser_SetDigitizer_Single"));
    VERBOSE(RF.SelectSetup("SetMeasureUser_SetDigitizer_Single"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    double digConverterRate = isWDSP? 2.304e9 : 384e6;
    double decRatio = isWDSP? 768 : 128;
    double digFilterFreq = isWDSP? 900e6 : 3e8;
	DSPFilterTypeS digFilterType = isWDSP? DSP_FILTER_LOW_PASS : DSP_FILTER_BANDPASS;

    subTestHeader("SetMeasureUser/SetDigitizer - Simple");
    VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 1.21e9, /*LOOffset=*/ 288.000e6, /*FilterType=*/ RF_FILTER_LOW_PASS, /*IF_FilterFrequency=*/ 1000e6, /*DiplexerFrequency=*/ 400e6));

    VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ digConverterRate, /*DecimationRatio=*/ decRatio, /*Samples=*/ 30000, /*FilterType=*/ digFilterType, /*FilterFrequency=*/ digFilterFreq, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ 288.0000e6, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
    VERBOSE(RF.Prepare());

    // When using Filter Combo 8 (DigHB) or 9 (WDSP)
    VERBOSE_CHECK_CLOSE(rfPins12,  288.0000e6, RF.GetDigitizerCarrier(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, digConverterRate, RF.GetDigitizerConverterRate(rfPins12), 1);
    VERBOSE_CHECK_EQUAL(rfPins12, decRatio,         RF.GetDigitizerDecimationRatio(rfPins12));
    VERBOSE_CHECK_CLOSE(rfPins12, digFilterFreq,       RF.GetDigitizerFilterFrequency(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetDigitizerIFFrequency(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12,  288.0000e6, RF.GetDigitizerLOFrequency(rfPins12), 1);
    VERBOSE_CHECK_EQUAL(rfPins12, 1,           RF.GetDigitizerLoops(rfPins12));
    VERBOSE_CHECK_EQUAL(rfPins12, RF_HIGH_PRECISION, RF.GetDigitizerPrecision(rfPins12));
    VERBOSE_CHECK_EQUAL(rfPins12, RF_AVERAGE_UTP,    RF.GetMeasureAverageMode(rfPins12));
    VERBOSE_CHECK_EQUAL(rfPins12, 8,           RF.GetMeasureAverages(rfPins12));
    VERBOSE_CHECK_EQUAL(rfPins12, 0,           RF.GetMeasureBin(rfPins12));
    VERBOSE_CHECK_CLOSE(rfPins12, 400e6,       RF.GetMeasureDiplexerFrequency(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, 1e9,         RF.GetMeasureFilterFrequency(rfPins12), 1);
    VERBOSE_CHECK_EQUAL(rfPins12, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins12));
    VERBOSE_CHECK_CLOSE(rfPins12, 1.21e9,      RF.GetMeasureFrequency(rfPins12), 1);
    VERBOSE_CHECK_EQUAL(rfPins12, 1,           RF.GetMeasureHarmonic(rfPins12));
    VERBOSE_CHECK_CLOSE(rfPins12, 288.0000e6,  RF.GetMeasureIFFrequency(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureIFGain(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, 1.21e9*1 + 288.0000e6, RF.GetMeasureLOFrequency(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, (RF.GetMeasureFrequency(rfPins12) * RF.GetMeasureHarmonic(rfPins12)) + RF.GetMeasureIFFrequency(rfPins12), RF.GetMeasureLOFrequency(rfPins12), 1); // MeasureLOFrequency = (MeasureFrequency * MeasureHarmonic) + MeasureIFFrequency
    VERBOSE_CHECK_CLOSE(rfPins12, 288.0000e6,  RF.GetMeasureLOOffset(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, -20.0,       RF.GetMeasureLevel(rfPins12), 1);
    VERBOSE_CHECK_EQUAL(rfPins12, RF_SCALAR,   RF.GetMeasureMode(rfPins12));
    VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureOccupiedBandwidth(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, 0.0,         RF.GetMeasureRFGain(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, 100,         RF.GetMeasureResolutionBandwidth(rfPins12), 1);
    VERBOSE_CHECK_CLOSE(rfPins12, 3.0000e+06,  RF.GetMeasureSampleRate(rfPins12), 1);
    VERBOSE_CHECK_EQUAL(rfPins12, 30000,       RF.GetMeasureSamples(rfPins12));
    VERBOSE(RF.StartMeasure(rfPins12));
    VERBOSE(RF.Wait(rfPins12));
    VERBOSE(RF.ReadDigitizerOverrangeFlag(rfPins12, bm1d, UTL_VOID));
    VERBOSE_CHECK_EQUAL(rfPins12, false, bm1d);
    VERBOSE(RF.ReadPower(rfPins12, fm1d, UTL_VOID));
    VERBOSE(RF.ReadPowerUser(rfPins12, 1.11e6, fm1d, UTL_VOID));
    
    //test filter combo 1
    subTestHeader("SetMeasureUser/SetDigitizer - Simple Filter combo 1");
    
    double resbands[] = {0, 100, 300, 1000, 3000, 10000, 30000, 100000};
    
    for(int i = 0; i < 8; ++i)
    {
        REDDRAGON_MEASURE_DATA data = GetMeasureData(1, isWDSP, resbands[i]);
        
        double actualResband = resbands[i] == 0 ? data.Dig_ConverterRate/(data.Dig_DecRatio * data.samples) : resbands[i];
        
        VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 400e6, /*LOOffset=*/ data.if_frequency, /*FilterType=*/ data.pm_filter_type, /*IF_FilterFrequency=*/ data.pm_filter_frequency, /*DiplexerFrequency=*/ data.diplexer_frequency));
    
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ data.Dig_ConverterRate, /*DecimationRatio=*/ data.Dig_DecRatio, /*Samples=*/ data.samples, /*FilterType=*/ data.Dig_FilterType, /*FilterFrequency=*/ data.Dig_FilterFrequency, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ data.if_frequency, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
        VERBOSE(RF.Prepare());
        double rbwTolerance  = resbands[i] == 0 ? 1 : resbands[i] * 0.15;
        
        // When using Filter Combo 1
        VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency, RF.GetDigitizerCarrier(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, data.Dig_ConverterRate, RF.GetDigitizerConverterRate(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, data.Dig_DecRatio, RF.GetDigitizerDecimationRatio(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, data.Dig_FilterFrequency, RF.GetDigitizerFilterFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0, RF.GetDigitizerIFFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency, RF.GetDigitizerLOFrequency(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, 1, RF.GetDigitizerLoops(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, RF_HIGH_PRECISION, RF.GetDigitizerPrecision(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, RF_AVERAGE_UTP, RF.GetMeasureAverageMode(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, 8, RF.GetMeasureAverages(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, 0, RF.GetMeasureBin(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, data.diplexer_frequency, RF.GetMeasureDiplexerFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, data.pm_filter_frequency, RF.GetMeasureFilterFrequency(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, data.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, 400e6, RF.GetMeasureFrequency(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, 1, RF.GetMeasureHarmonic(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency, RF.GetMeasureIFFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0, RF.GetMeasureIFGain(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 400e6 + data.if_frequency, RF.GetMeasureLOFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, (RF.GetMeasureFrequency(rfPins12) * RF.GetMeasureHarmonic(rfPins12)) + RF.GetMeasureIFFrequency(rfPins12), RF.GetMeasureLOFrequency(rfPins12), 1); // MeasureLOFrequency = (MeasureFrequency * MeasureHarmonic) + MeasureIFFrequency
        VERBOSE_CHECK_CLOSE(rfPins12, data.if_frequency, RF.GetMeasureLOOffset(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, -20.0, RF.GetMeasureLevel(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, RF_SCALAR, RF.GetMeasureMode(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0, RF.GetMeasureOccupiedBandwidth(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0, RF.GetMeasureRFGain(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, actualResband, RF.GetMeasureResolutionBandwidth(rfPins12), rbwTolerance);
        VERBOSE_CHECK_CLOSE(rfPins12, data.sample_rate, RF.GetMeasureSampleRate(rfPins12), 1);
        VERBOSE_CHECK_EQUAL(rfPins12, data.samples, RF.GetMeasureSamples(rfPins12));
        VERBOSE(RF.StartMeasure(rfPins12));
        VERBOSE(RF.Wait(rfPins12));
        VERBOSE(RF.ReadDigitizerOverrangeFlag(rfPins12, bm1d, UTL_VOID)); 
        VERBOSE_CHECK_EQUAL(rfPins12, false, bm1d);
        VERBOSE(RF.ReadPower(rfPins12, fm1d, UTL_VOID));
        VERBOSE(RF.ReadPowerUser(rfPins12, 1.11e6, fm1d, UTL_VOID));
    }

    if(isWDSP)
    {
    
        REDDRAGON_MEASURE_DATA dataFC1 = GetMeasureData(1, isWDSP, 0);
        REDDRAGON_MEASURE_DATA dataFC17 = GetMeasureData(17, isWDSP, 0);
        REDDRAGON_MEASURE_DATA dataFC9 = GetMeasureData(9, isWDSP, 0);
        
        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC1");
        VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC1.if_frequency, /*OccupiedBandwidth=*/ 0.125e6));
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ dataFC1.Dig_ConverterRate, /*DecimationRatio=*/ dataFC1.Dig_DecRatio, /*Samples=*/ dataFC1.sample_rate, /*FilterType=*/ dataFC1.Dig_FilterType, /*FilterFrequency=*/ dataFC1.Dig_FilterFrequency, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ dataFC1.if_frequency, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK_CLOSE(rfPins12, 0.125e6,   RF.GetMeasureOccupiedBandwidth(rfPins12), 0);
        VERBOSE_CHECK_EQUAL(rfPins12, dataFC1.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC1.diplexer_frequency,              RF.GetMeasureDiplexerFrequency(rfPins12), 0);
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC1.pm_filter_frequency,                RF.GetMeasureFilterFrequency(rfPins12), 0);
        
        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC17");
        VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC17.if_frequency, /*OccupiedBandwidth=*/ 10e6));
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ dataFC17.Dig_ConverterRate, /*DecimationRatio=*/ dataFC17.Dig_DecRatio, /*Samples=*/ dataFC17.sample_rate, /*FilterType=*/ dataFC17.Dig_FilterType, /*FilterFrequency=*/ dataFC17.Dig_FilterFrequency, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ dataFC17.if_frequency, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK_CLOSE(rfPins12, 10e6,   RF.GetMeasureOccupiedBandwidth(rfPins12), 0);
        VERBOSE_CHECK_EQUAL(rfPins12, dataFC17.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC17.diplexer_frequency,              RF.GetMeasureDiplexerFrequency(rfPins12), 0);
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC17.pm_filter_frequency,                RF.GetMeasureFilterFrequency(rfPins12), 0);
        
        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC9");
        VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 1300e6, /*LOOffset=*/ dataFC9.if_frequency, /*OccupiedBandwidth=*/ 1e9));
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ dataFC9.Dig_ConverterRate, /*DecimationRatio=*/ dataFC9.Dig_DecRatio, /*Samples=*/ dataFC9.sample_rate, /*FilterType=*/ dataFC9.Dig_FilterType, /*FilterFrequency=*/ dataFC9.Dig_FilterFrequency, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ dataFC9.if_frequency, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK_CLOSE(rfPins12, 1e9,   RF.GetMeasureOccupiedBandwidth(rfPins12), 0);
        VERBOSE_CHECK_EQUAL(rfPins12, dataFC9.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC9.diplexer_frequency,              RF.GetMeasureDiplexerFrequency(rfPins12), 0);
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC9.pm_filter_frequency,                RF.GetMeasureFilterFrequency(rfPins12), 0);
    }
    else
    {
        REDDRAGON_MEASURE_DATA dataFC1 = GetMeasureData(1, isWDSP, 0);
        REDDRAGON_MEASURE_DATA dataFC8 = GetMeasureData(8, isWDSP, 0);
        
        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC1");
        VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC1.if_frequency, /*OccupiedBandwidth=*/ 0.125e6));
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ dataFC1.Dig_ConverterRate, /*DecimationRatio=*/ dataFC1.Dig_DecRatio, /*Samples=*/ dataFC1.sample_rate, /*FilterType=*/ dataFC1.Dig_FilterType, /*FilterFrequency=*/ dataFC1.Dig_FilterFrequency, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ dataFC1.if_frequency, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK_CLOSE(rfPins12, 0.125e6,   RF.GetMeasureOccupiedBandwidth(rfPins12), 0);
        VERBOSE_CHECK_EQUAL(rfPins12, dataFC1.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC1.diplexer_frequency,              RF.GetMeasureDiplexerFrequency(rfPins12), 0);
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC1.pm_filter_frequency,                RF.GetMeasureFilterFrequency(rfPins12), 0);
        
        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC8");
        VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 1300e6, /*LOOffset=*/ dataFC8.if_frequency, /*OccupiedBandwidth=*/ 1e9));
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ dataFC8.Dig_ConverterRate, /*DecimationRatio=*/ dataFC8.Dig_DecRatio, /*Samples=*/ dataFC8.sample_rate, /*FilterType=*/ dataFC8.Dig_FilterType, /*FilterFrequency=*/ dataFC8.Dig_FilterFrequency, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ dataFC8.if_frequency, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK_CLOSE(rfPins12, 1e9,   RF.GetMeasureOccupiedBandwidth(rfPins12), 0);
        VERBOSE_CHECK_EQUAL(rfPins12, dataFC8.pm_filter_type, RF.GetMeasureFilterType(rfPins12));
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC8.diplexer_frequency,              RF.GetMeasureDiplexerFrequency(rfPins12), 0);
        VERBOSE_CHECK_CLOSE(rfPins12, dataFC8.pm_filter_frequency,                RF.GetMeasureFilterFrequency(rfPins12), 0);
    }

    subTestHeader("SetMeasureUser/SetDigitizer - Digitizer Filter Frequencies");

    // Loop through a bunch of DSP filter settings.
    double freqsWDSP[] = { 100e6, 150e6, 300e6, 800e6, 900e6, 1000e6, 1200e6, 1800e6, 1900e6, 2000e6, 2300e6, 2400e6, 3000e6 };
    double freqsDIGHB[] = { 150e6, 300e6 };  // other frequencies error
    double *freqs = isWDSP ? freqsWDSP : freqsDIGHB;
    int numFreqs = (isWDSP ? sizeof(freqsWDSP) : sizeof(freqsDIGHB))/sizeof(double);

    VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 1.21e9, /*LOOffset=*/ 288.000e6, /*FilterType=*/ RF_FILTER_LOW_PASS, /*IF_FilterFrequency=*/ 1000e6, /*DiplexerFrequency=*/ 400e6));

    DSP_FILTER_TYPE ft = isWDSP ? DSP_FILTER_LOW_PASS : DSP_FILTER_BANDPASS;
    for (int i = 0; i < numFreqs; i++) {
        double ff = freqs[i];;
        // cout << "Freq = " << ff << endl;
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ digConverterRate, /*DecimationRatio=*/ decRatio, /*Samples=*/ 30000, /*FilterType=*/ ft, /*FilterFrequency=*/ ff, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 1, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ 288.0e6, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));

        VERBOSE(RF.Prepare());

        VERBOSE_CHECK_CLOSE(rfPins12, ff, RF.GetDigitizerFilterFrequency(rfPins12), 0.1);
    }

    VERBOSE(RF.DeleteSetup("SetMeasureUser_SetDigitizer_Single"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser_SetDigitizer (Multiple)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureUser_SetDigitizer_Multiple)
{
    PrintTestName();

    BoolM1D bm1d;
    FloatM1D fm1d;
    VERBOSE(RF.DefineSetup("SetMeasureUser_SetDigitizer_Multiple", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetMeasureUser_SetDigitizer_Multiple"));
    VERBOSE(RF.SelectSetup("SetMeasureUser_SetDigitizer_Multiple"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    struct SetMeasureUserSetDigitizerTestStruct {
        // Input parameters
        std::string     subTestHeader;
        RF_MEASURE_MODE measMode;
        double          maxLevel;
        double          frequency;
        int             harmonic;
        double          resolutionBW;
        int             numAverages;
        RF_AVERAGE_MODE averageMode;
        int             numLoops;
        RF_FILTER_TYPE  filtType;
        double          filtFreq;
        double          diplexFreq;
        // Output parameters
        double          digCarrier;
        double          digConverterRate;
        int             decRatio;
        int             measBin;
        double          measIFFreq;
        double          measLOOffset;
        double          measSampleRate;
        int             measSamples;
        double          hwFiltFreq;
        double          hwDiplexFreq;
    };

    SetMeasureUserSetDigitizerTestStruct setMeasureUserTestData_DigHB[] = {
        // When using Filter Combo 8
        // ------------------------------------------------ Input parameters --------------------------------------------------------------------------------------------------------, ---------------------------------- Output parameters --------------------------------------------------------------------------------
        //         subTestHeader,      measMode,      maxLevel, frequency, harmonic, resolutionBW, numAverages,      averageMode, numLoops,            filtType, filtFreq, diplexFreq,      digCarrier, digConverterRate, decRatio, measBin, measIFFreq, measLOOffset, measSampleRate, measSamples, hwFiltFreq, hwDiplexFreq
        {     "SetMeasureUser-1",     RF_SCALAR,          -2.0,     500e6,        1,          100,           8,   RF_AVERAGE_UTP,        1,  RF_FILTER_BAND_PASS,   1e6,       7e6,          1.125e6,       384.0000e6,      128,       0,    1.125e6,      1.125e6,     3.0000e+06,       30000,        1e6,          7e6 },
        {     "SetMeasureUser-2",   RF_INCIDENT,          -3.0,     500e6,        3,          300,          16, RF_AVERAGE_POWER,        1,  RF_FILTER_BAND_PASS,   1e6,       7e6,          1.125e6,       384.0000e6,      128,       0,    1.125e6,      1.125e6,     3.0000e+06,       10000,        1e6,          7e6 },
        {     "SetMeasureUser-3",  RF_REFLECTED,          -4.0,     500e6,        2,         1000,          64, RF_AVERAGE_POWER,        1,  RF_FILTER_BAND_PASS,   1e6,       7e6,          1.125e6,       384.0000e6,      128,       0,    1.125e6,      1.125e6,     3.0000e+06,        3000,        1e6,          7e6 },
        {     "SetMeasureUser-4",     RF_SCALAR,          -5.0,     500e6,        1,         3000,         128, RF_AVERAGE_POWER,        1,  RF_FILTER_BAND_PASS,   1e6,       7e6,          1.125e6,       384.0000e6,      128,       0,    1.125e6,      1.125e6,     3.0000e+06,        1000,        1e6,          7e6 },
        {     "SetMeasureUser-5",   RF_INCIDENT,          -6.0,     500e6,        5,        10000,          64,   RF_AVERAGE_UTP,        2,  RF_FILTER_BAND_PASS,   1e6,       7e6,          1.125e6,       384.0000e6,       64,       0,    1.125e6,      1.125e6,     6.0000e+06,         600,        1e6,          7e6 },
        {     "SetMeasureUser-6",  RF_REFLECTED,          -7.0,     500e6,        4,        30000,          32,   RF_AVERAGE_UTP,        2,  RF_FILTER_BAND_PASS,   1e6,       7e6,          1.125e6,       384.0000e6,       64,       0,    1.125e6,      1.125e6,     6.0000e+06,         200,        1e6,          7e6 },
        {     "SetMeasureUser-7",     RF_SCALAR,          -8.0,     500e6,        1,       100000,          16,   RF_AVERAGE_UTP,        1,  RF_FILTER_BAND_PASS,   1e6,       7e6,          1.125e6,       384.0000e6,       32,       0,    1.125e6,      1.125e6,     12.000e+06,         120,        1e6,          7e6 },
        {     "SetMeasureUser-8",   RF_INCIDENT,          -3.0,    1.21e9,        3,          300,          16, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       384.0000e6,      128,       0, 288.0000e6,   288.0000e6,     3.0000e+06,       10000,        1e9,        400e6 },
        {     "SetMeasureUser-9",  RF_REFLECTED,          -4.0,    1.21e9,        2,         1000,          64, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       384.0000e6,      128,       0, 288.0000e6,   288.0000e6,     3.0000e+06,        3000,        1e9,        400e6 },
        {     "SetMeasureUser-10",    RF_SCALAR,          -5.0,    1.21e9,        1,         3000,         128, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       384.0000e6,      128,       0, 288.0000e6,   288.0000e6,     3.0000e+06,        1000,        1e9,        400e6 },
        {     "SetMeasureUser-11",  RF_INCIDENT,          -6.0,    1.21e9,        5,        10000,          64,   RF_AVERAGE_UTP,        2,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       384.0000e6,       64,       0, 288.0000e6,   288.0000e6,     6.0000e+06,         600,        1e9,        400e6 },
        {     "SetMeasureUser-12", RF_REFLECTED,          -7.0,    1.21e9,        4,        30000,          32,   RF_AVERAGE_UTP,        2,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       384.0000e6,       64,       0, 288.0000e6,   288.0000e6,     6.0000e+06,         200,        1e9,        400e6 },
        {     "SetMeasureUser-13",    RF_SCALAR,          -8.0,    1.21e9,        1,       100000,          16,   RF_AVERAGE_UTP,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       384.0000e6,       32,       0, 288.0000e6,   288.0000e6,     12.000e+06,         120,        1e9,        400e6 },
        {     "SetMeasureUser-14",    RF_SCALAR,          -2.0,    1.21e9,        1,          100,           8,   RF_AVERAGE_UTP,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       384.0000e6,      128,       0, 288.0000e6,   288.0000e6,     3.0000e+06,       30000,        1e9,        400e6 },
    };

    SetMeasureUserSetDigitizerTestStruct setMeasureUserTestData_WDSP[] = {
        // When using Filter Combo 9
        // ------------------------------------------------ Input parameters --------------------------------------------------------------------------------------------------------, ---------------------------------- Output parameters --------------------------------------------------------------------------------
        //         subTestHeader,      measMode,      maxLevel, frequency, harmonic, resolutionBW, numAverages,      averageMode, numLoops,            filtType, filtFreq, diplexFreq,      digCarrier, digConverterRate, decRatio, measBin, measIFFreq, measLOOffset, measSampleRate, measSamples, hwFiltFreq, hwDiplexFreq
        {     "SetMeasureUser-1",     RF_SCALAR,          -2.0,     500e6,        1,          100,           8,   RF_AVERAGE_UTP,        1,  RF_FILTER_LOW_PASS,   50e6,       7e6,            4.8e6,      2.4576e9,      256,       0,      4.8e6,        4.8e6,          9.6e6,       96000,        50e6,          7e6 },
        {     "SetMeasureUser-2",   RF_INCIDENT,          -3.0,     500e6,        3,          300,          16, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,   50e6,       7e6,            4.8e6,      2.4576e9,      256,       0,      4.8e6,        4.8e6,          9.6e6,       32000,        50e6,          7e6 },
        {     "SetMeasureUser-3",  RF_REFLECTED,          -4.0,     500e6,        2,         1000,          64, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,   50e6,       7e6,            4.8e6,      2.4576e9,      256,       0,      4.8e6,        4.8e6,          9.6e6,        9600,        50e6,          7e6 },
        {     "SetMeasureUser-4",     RF_SCALAR,          -5.0,     500e6,        1,         3000,         128, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,   50e6,       7e6,            4.8e6,      2.4576e9,      256,       0,      4.8e6,        4.8e6,          9.6e6,        3200,        50e6,          7e6 },
        {     "SetMeasureUser-5",   RF_INCIDENT,          -6.0,     500e6,        5,        10000,          64,   RF_AVERAGE_UTP,        2,  RF_FILTER_LOW_PASS,   50e6,       7e6,            4.8e6,      2.4576e9,      256,       0,      4.8e6,        4.8e6,          9.6e6,         960,        50e6,          7e6 },
        {     "SetMeasureUser-6",  RF_REFLECTED,          -7.0,     500e6,        4,        30000,          32,   RF_AVERAGE_UTP,        2,  RF_FILTER_LOW_PASS,   50e6,       7e6,            4.8e6,      2.4576e9,      256,       0,      4.8e6,        4.8e6,          9.6e6,         320,        50e6,          7e6 },
        {     "SetMeasureUser-7",     RF_SCALAR,          -8.0,     500e6,        1,       100000,          16,   RF_AVERAGE_UTP,        1,  RF_FILTER_LOW_PASS,   50e6,       7e6,            4.8e6,      2.4576e9,      128,       0,      4.8e6,        4.8e6,         1.92e7,         192,        50e6,          7e6 },
        {     "SetMeasureUser-8",     RF_SCALAR,          -2.0,     500e6,        1,            0,           8,   RF_AVERAGE_UTP,        1, RF_FILTER_BAND_PASS,    1e6,       7e6,            900e3,      1.8432e9,      256,       0,      900e3,        900e3,          7.2e6,      184320,         1e6,          7e6 },
        {     "SetMeasureUser-9",     RF_SCALAR,          -2.0,    1.21e9,        1,          100,           8,   RF_AVERAGE_UTP,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       2.304e9,      384,       0, 288.0000e6,   288.0000e6,     6.0000e+06,       60000,        1e9,        400e6 },       
        {     "SetMeasureUser-10",  RF_INCIDENT,          -3.0,    1.21e9,        3,          300,          16, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       2.304e9,      384,       0, 288.0000e6,   288.0000e6,     6.0000e+06,       20000,        1e9,        400e6 },
        {     "SetMeasureUser-11", RF_REFLECTED,          -4.0,    1.21e9,        2,         1000,          64, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       2.304e9,      192,       0, 288.0000e6,   288.0000e6,    12.0000e+06,       12000,        1e9,        400e6 },
        {     "SetMeasureUser-12",    RF_SCALAR,          -5.0,    1.21e9,        1,         3000,         128, RF_AVERAGE_POWER,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       2.304e9,      192,       0, 288.0000e6,   288.0000e6,    12.0000e+06,        4000,        1e9,        400e6 },
        {     "SetMeasureUser-13",  RF_INCIDENT,          -6.0,    1.21e9,        5,        10000,          64,   RF_AVERAGE_UTP,        2,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       2.304e9,       96,       0, 288.0000e6,   288.0000e6,    24.0000e+06,        2400,        1e9,        400e6 },
        {     "SetMeasureUser-14", RF_REFLECTED,          -7.0,    1.21e9,        4,        30000,          32,   RF_AVERAGE_UTP,        2,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       2.304e9,       96,       0, 288.0000e6,   288.0000e6,    24.0000e+06,         800,        1e9,        400e6 },
        {     "SetMeasureUser-15",    RF_SCALAR,          -8.0,    1.21e9,        1,       100000,          16,   RF_AVERAGE_UTP,        1,  RF_FILTER_LOW_PASS,    1e9,      400e6,      288.0000e6,       2.304e9,       48,       0, 288.0000e6,   288.0000e6,    48.0000e+06,         480,        1e9,        400e6 },
    };
    int numSetMeasUserTestData = isWDSP? (sizeof(setMeasureUserTestData_WDSP) / (sizeof(setMeasureUserTestData_WDSP[0]))) :  (sizeof(setMeasureUserTestData_DigHB) / sizeof(setMeasureUserTestData_DigHB[0]));

    SetMeasureUserSetDigitizerTestStruct *setMeasureUserTestData = isWDSP? setMeasureUserTestData_WDSP : setMeasureUserTestData_DigHB;
    double digFilterFreq = isWDSP? 900e6 : 3e8;
	DSPFilterTypeS digFilterType = isWDSP? DSP_FILTER_LOW_PASS : DSP_FILTER_BANDPASS;

    for (int ii = 0; ii < numSetMeasUserTestData; ++ii)
    {
        double actualResband = setMeasureUserTestData[ii].resolutionBW == 0 ? setMeasureUserTestData[ii].digConverterRate/(setMeasureUserTestData[ii].decRatio * setMeasureUserTestData[ii].measSamples) : setMeasureUserTestData[ii].resolutionBW;
        
        subTestHeader(setMeasureUserTestData[ii].subTestHeader);
        RF_MEASURE_MODE msr_mode_per_harmonic = (setMeasureUserTestData[ii].harmonic == 1) ? setMeasureUserTestData[ii].measMode : RF_REFLECTED;
        VERBOSE(RF.SetMeasureUser(/*Pins=*/ rfPins12, /*Mode=*/ msr_mode_per_harmonic, /*MaxLevel=*/ setMeasureUserTestData[ii].maxLevel, /*Frequency=*/ setMeasureUserTestData[ii].frequency, /*LOOffset=*/ setMeasureUserTestData[ii].digCarrier, /*FilterType=*/ setMeasureUserTestData[ii].filtType, /*IF_FilterFrequency=*/ setMeasureUserTestData[ii].filtFreq, /*DiplexerFrequency=*/ setMeasureUserTestData[ii].diplexFreq, /*Performance=*/ RF_PERFORMANCE_HIGH_LINEARITY, /*SyncMode=*/ RF_SYNC_MODE_SYNCHRONOUS, /*Harmonic=*/ setMeasureUserTestData[ii].harmonic));
        VERBOSE(RF.SetDigitizer(/*Pins=*/ rfPins12, /*ConverterRate=*/ setMeasureUserTestData[ii].digConverterRate, /*DecimationRatio=*/ setMeasureUserTestData[ii].decRatio, /*Samples=*/ setMeasureUserTestData[ii].measSamples, /*FilterType=*/ digFilterType, /*FilterFrequency=*/ digFilterFreq, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ setMeasureUserTestData[ii].numAverages, /*AverageMode=*/ setMeasureUserTestData[ii].averageMode, /*Loops=*/ setMeasureUserTestData[ii].numLoops, /*Carrier=*/ setMeasureUserTestData[ii].digCarrier, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].digCarrier,        RF.GetDigitizerCarrier(rfPins12), 1);          // Should be same as column B, IF Freq
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].digConverterRate,  RF.GetDigitizerConverterRate(rfPins12), 1);    // column G
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].decRatio,          RF.GetDigitizerDecimationRatio(rfPins12));     // column H
        VERBOSE_CHECK_CLOSE(rfPins12, digFilterFreq,                                        RF.GetDigitizerFilterFrequency(rfPins12), 1);  // should be 300MHz in the DIGHB for selecting 200MHz BPF Fc 300
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,                                          RF.GetDigitizerIFFrequency(rfPins12), 1);      // 0
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].digCarrier,        RF.GetDigitizerLOFrequency(rfPins12), 1);      // column B
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].numLoops,          RF.GetDigitizerLoops(rfPins12));               // 1
        VERBOSE_CHECK_EQUAL(rfPins12, RF_HIGH_PRECISION,                            RF.GetDigitizerPrecision(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].averageMode,       RF.GetMeasureAverageMode(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].numAverages,       RF.GetMeasureAverages(rfPins12));
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].measBin,           RF.GetMeasureBin(rfPins12));                   // 0
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].hwDiplexFreq,      RF.GetMeasureDiplexerFrequency(rfPins12), 1);
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].hwFiltFreq,        RF.GetMeasureFilterFrequency(rfPins12), 1);    // 0 to DBL_MAX (Typical: 1GHz)
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].filtType,          RF.GetMeasureFilterType(rfPins12));            // LOW_PASS, HIGH_PASS, BAND_PASS, NONE
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].frequency,         RF.GetMeasureFrequency(rfPins12), 1);          // same as input, setMeasureUserTestData[ii].frequency = 1.21e9
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].harmonic,          RF.GetMeasureHarmonic(rfPins12));              // same as input, setMeasureUserTestData[ii].harmonic = 1
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].measIFFreq,        RF.GetMeasureIFFrequency(rfPins12), 1);        // column B
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,                                          RF.GetMeasureIFGain(rfPins12), 1);             // This is cal based, without it 0
        VERBOSE_CHECK_CLOSE(rfPins12, ((setMeasureUserTestData[ii].frequency *
                                          setMeasureUserTestData[ii].harmonic) +
                                         setMeasureUserTestData[ii].measIFFreq),      RF.GetMeasureLOFrequency(rfPins12), 1);        // frequency ( = 1.21e9) * harmonic + column B
        VERBOSE_CHECK_CLOSE(rfPins12, ((RF.GetMeasureFrequency(rfPins12) * RF.GetMeasureHarmonic(rfPins12)) +
                                         RF.GetMeasureIFFrequency(rfPins12)),       RF.GetMeasureLOFrequency(rfPins12), 1);        // MeasureLOFrequency = (MeasureFrequency * MeasureHarmonic) + MeasureIFFrequency
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].measLOOffset,      RF.GetMeasureLOOffset(rfPins12), 1);           // column B
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].maxLevel,          RF.GetMeasureLevel(rfPins12), 1);              // same as input, setMeasureUserTestData[ii].maxLevel
        VERBOSE_CHECK_EQUAL(rfPins12, msr_mode_per_harmonic,                        RF.GetMeasureMode(rfPins12));                  // For Harmonics its REFLECTED, for RedDragon its ???. For SetMeasure its SCALAR
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,                                          RF.GetMeasureOccupiedBandwidth(rfPins12), 1);  // 0 (for now, will have to revisit)
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,                                          RF.GetMeasureRFGain(rfPins12), 1);             // This is cal based, without it 0
        VERBOSE_CHECK_CLOSE(rfPins12, actualResband,      RF.GetMeasureResolutionBandwidth(rfPins12), 1);// same as input, setMeasureUserTestData[ii].resolutionBW
        VERBOSE_CHECK_CLOSE(rfPins12, setMeasureUserTestData[ii].measSampleRate,    RF.GetMeasureSampleRate(rfPins12), 1);         // same as input, column C
        VERBOSE_CHECK_EQUAL(rfPins12, setMeasureUserTestData[ii].measSamples,       RF.GetMeasureSamples(rfPins12));               // same as inout, column D
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,                                          RF.GetMeasureIfDSA(rfPins12), 0.1);            //  0.0 (for simulator)
        VERBOSE_CHECK_CLOSE(rfPins12, 0.0,                                          RF.GetMeasureRxDSA(rfPins12), 0.1);            //  0.0 (for simulator)
        VERBOSE(RF.StartMeasure(rfPins12));
        VERBOSE(RF.Wait(rfPins12));
        VERBOSE(RF.ReadDigitizerOverrangeFlag(rfPins12, bm1d, UTL_VOID));
        VERBOSE_CHECK_EQUAL(rfPins12, false, bm1d);
        VERBOSE(RF.ReadPower(rfPins12, fm1d, UTL_VOID));
        VERBOSE(RF.ReadPowerUser(rfPins12, 1.11e6, fm1d, UTL_VOID));
    }

    VERBOSE(RF.DeleteSetup("SetMeasureUser_SetDigitizer_Multiple"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Measure miscellaneous testing
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(MeasureMiscellaneous)
{
    PrintTestName();

    VERBOSE(RF.DefineSetup("SetupMeasureMiscellaneous", rfPins12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureMiscellaneous"));
    VERBOSE(RF.SelectSetup("SetupMeasureMiscellaneous"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    subTestHeader("RF.Set/GetInvalidMeasureValue()");
    VERBOSE(RF.SetInvalidMeasureValue(rfPins12, -1111.11));
    VERBOSE_CHECK_CLOSE(rfPins12, -1111.11, RF.GetInvalidMeasureValue(rfPins12), 1e-9);
    VERBOSE(RF.SetInvalidMeasureValue(rfPins1,   -9999.99));
    VERBOSE_CHECK_CLOSE(rfPins1, -9999.99, RF.GetInvalidMeasureValue(rfPins1), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins2, -1111.11, RF.GetInvalidMeasureValue(rfPins2), 1e-9);
    VERBOSE(RF.SetInvalidMeasureValue(rfPins12, UTL_FAIL_VALUE)); // restore
    VERBOSE_CHECK_CLOSE(rfPins12, UTL_FAIL_VALUE, RF.GetInvalidMeasureValue(rfPins12), 1e-9);

    subTestHeader("RF.Set/GetTimeout()");
    VERBOSE(RF.SetTimeout(2.5));
    VERBOSE_CHECK_EQUAL(2.5, RF.GetTimeout());
    VERBOSE(RF.SetTimeout(1.25));
    VERBOSE_CHECK_EQUAL(1.25, RF.GetTimeout());
    VERBOSE(RF.SetTimeout(1.0)); // restore
    VERBOSE_CHECK_EQUAL(1.0, RF.GetTimeout());

    subTestHeader("RF.SetMeasureEnvelopePower()");

    VERBOSE(RF.SetMeasure(rfPins12, RF_SCALAR, -10.0, 6e9, 1e3));
    UnsignedS windowS(512), holdOffS(10);
    // PinM, UnsignedS --> pinML, UnsignedS version
    VERBOSE(RF.SetMeasureEnvelopePower(rfPin1, windowS, holdOffS, 1));
    VERBOSE(RF.Prepare()); 
 
    VERBOSE(RF.SetMeasure(rfPins12, RF_SCALAR, -10.0, 6e9, 1e3));
    // PInM, int -> UnsignedS version
    VERBOSE(RF.SetMeasureEnvelopePower(rfPin1, 512, 0, 1));    
    // PinML, int -> UnsignedS version
    VERBOSE(RF.SetMeasureEnvelopePower(rfPins12, 512, 0, 1));
    VERBOSE(RF.Prepare());

    subTestHeader("RF.SetMeasureEnvelopePowerM()");     
    VERBOSE(RF.SetMeasure(rfPins12, RF_SCALAR, -10.0, 6e9, 1e3));
    int numPins(rfPins12.GetNumPins());
    UnsignedM window(512), holdOff(1);
    UnsignedS ratio(1);
    holdOff[SITE_1] = 20;
    // PinML, UnsignedM
    VERBOSE(RF.SetMeasureEnvelopePowerM(rfPins12, window, holdOff, ratio));    
    // PinML, UnsignedM1D
    UnsignedM1D windowM1D(numPins, 512), holdOffM1D(numPins, 1);    
    VERBOSE(RF.SetMeasureEnvelopePowerM(rfPins12, windowM1D, holdOffM1D, ratio));
    VERBOSE(RF.Prepare());

    
    subTestHeader("RF.Set/GetMeasureLevelOffset()");
    VERBOSE(RF.SetMeasureLevelOffset(rfPins12, -1.234));
    VERBOSE_CHECK_CLOSE(rfPins12, -1.234, RF.GetMeasureLevelOffset(rfPins12), 1e-9);
    VERBOSE(RF.SetMeasureLevelOffset(rfPins1,   -2.345));
    VERBOSE_CHECK_CLOSE(rfPins1, -2.345, RF.GetMeasureLevelOffset(rfPins1), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins2, -1.234, RF.GetMeasureLevelOffset(rfPins2), 1e-9);
    VERBOSE(RF.SetMeasureLevelOffset(rfPins12, 0.0));
    VERBOSE_CHECK_CLOSE(rfPins12, 0.0, RF.GetMeasureLevelOffset(rfPins12), 1e-9);

    subTestHeader("RF.Set/GetMeasureLOFrequency() RF.GetMeasureIFFrequency RF.GetMeasureLOOffset()");
    FloatM1D loOffsetOriM1d, loFreqOriM1d;
    VERBOSE(loOffsetOriM1d = RF.GetMeasureLOOffset(rfPins1234)); // save
    VERBOSE(loFreqOriM1d = RF.GetMeasureLOFrequency(rfPins1234)); // save
    VERBOSE(RF.SetMeasureLOFrequency(rfPins1234, 5.6789e9, -1.234e9));
    VERBOSE_CHECK_CLOSE(rfPins1234, 1.234e9, RF.GetMeasureIFFrequency(rfPins1234), 1e-9); // abs(loOffset)
    VERBOSE_CHECK_CLOSE(rfPins1234, 5.6789e9 + -1.234e9, RF.GetMeasureLOFrequency(rfPins1234), 1e-9); // loFreq + loOffset
    VERBOSE_CHECK_CLOSE(rfPins1234, -1.234e9, RF.GetMeasureLOOffset(rfPins1234), 1e-9); // loOffset
    FloatM1D freqM1d(rfPins12.GetNumPins(), 0.5e6);
    FloatM1D loOffsetM1d(rfPins12.GetNumPins(), 0.5e6); // min lofreq = 1e6 = 0.5e6 + 0.5e6
    freqM1d.SetValue(0, 13e9);
    loOffsetM1d.SetValue(0, -250e6); // max lofreq = 12.75e9 = 13e9 + -0.25e9
    VERBOSE(RF.SetMeasureLOFrequency(rfPins12, freqM1d, loOffsetM1d));
    VERBOSE_CHECK_CLOSE(rfPins12, MATH.Abs(loOffsetM1d), RF.GetMeasureIFFrequency(rfPins12), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins12, freqM1d + loOffsetM1d, RF.GetMeasureLOFrequency(rfPins12), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins12, loOffsetM1d, RF.GetMeasureLOOffset(rfPins12), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins34, 5.6789e9 + -1.234e9, RF.GetMeasureLOFrequency(rfPins34), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins34, -1.234e9, RF.GetMeasureLOOffset(rfPins34), 1e-9);
    VERBOSE(RF.SetMeasureLOFrequency(rfPins1234, loFreqOriM1d - loOffsetOriM1d, loOffsetOriM1d)); // restore
    VERBOSE_CHECK_CLOSE(rfPins1234, MATH.Abs(loOffsetOriM1d), RF.GetMeasureIFFrequency(rfPins1234), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins1234, loFreqOriM1d, RF.GetMeasureLOFrequency(rfPins1234), 1e-9);
    VERBOSE_CHECK_CLOSE(rfPins1234, loOffsetOriM1d, RF.GetMeasureLOOffset(rfPins1234), 1e-9);

    subTestHeader("RF.ReadCalFactorsRF()");
    for (PinMLIter pinIter = rfPins12.Begin(); !pinIter.End(); ++pinIter) {
        FloatM fm;
        VERBOSE(RF.ReadCalFactorsRF(*pinIter, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
    }

    subTestHeader("RF.ReadCalFactorsIF()");
    for (PinMLIter pinIter = rfPins12.Begin(); !pinIter.End(); ++pinIter) {
        // retrieve all calibration factors
        FloatM1D fm1d(402);
        VERBOSE(RF.ReadCalFactorsIF(*pinIter, fm1d));
        VERBOSE_CHECK_EQUAL(402, fm1d.GetSize());
        // retrieve single frequency calibration factor
        FloatM fm;
        VERBOSE(RF.ReadCalFactorsIF(*pinIter, 1e9, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
        // retrieve multiple frequencies calibration factors
        FloatM1D freqArray(10, 1e9), ifCalFactorsArray;
        VERBOSE(RF.ReadCalFactorsIF(*pinIter, freqArray, ifCalFactorsArray));
        VERBOSE_CHECK_EQUAL(10, ifCalFactorsArray.GetSize());
        // retrieve single frequency+bandwidth calibration factor
        VERBOSE(RF.ReadCalFactorsIF(*pinIter, 1e9, 1e6, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
        // retrieve multiple frequencies+bandwidths calibration factors
        FloatM1D freqBWArray(10, 1e6);
        VERBOSE(RF.ReadCalFactorsIF(*pinIter, freqArray, freqBWArray, ifCalFactorsArray));
        VERBOSE_CHECK_EQUAL(10, ifCalFactorsArray.GetSize());
    }

    subTestHeader("RF.ReadCalFactorsNoise()");
    for (PinMLIter pinIter = rfPins1234.Begin(); !pinIter.End(); ++pinIter) {
        FloatM fm;
        VERBOSE(RF.ReadCalFactorsNoise(*pinIter, RF_CALFACTOR_NOISE_ENR, 1e9, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
        VERBOSE(RF.ReadCalFactorsNoise(*pinIter, RF_CALFACTOR_NOISE_PORT_DSA, 1e9, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
        VERBOSE(RF.ReadCalFactorsNoise(*pinIter, RF_CALFACTOR_NOISE_PCOLD, 1e9, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
        VERBOSE(RF.ReadCalFactorsNoise(*pinIter, RF_CALFACTOR_NOISE_GAIN_BANDWIDTH, 1e9, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
        VERBOSE(RF.ReadCalFactorsNoise(*pinIter, RF_CALFACTOR_NOISE_NFSYS, 1e9, fm));
        VERBOSE_CHECK_CLOSE(*pinIter, 0.0, fm, 1e-9);
    }

    double const dummyDval(1234567890e25), invalidDval(987654321e28);
    unsigned const samples(512), loopMax(3);
    subTestHeader("ReadTimeDomain");
    VERBOSE(RF.SetInvalidMeasureValue(rfPins12, invalidDval));
    for (auto const &averageMode : averageModes)
      for (auto const &dataMode : dataModes)
        for (unsigned loop(1); loop < loopMax; ++loop) {
          if (verboseLevel() >= 3)
            std::cout << "    averageMode," << averageModeStrs[averageMode] << ", dataMode," << dataModeStrs[dataMode] << ", loop," << loop << std::endl;

          VERBOSE(RF.SetMeasureUser(rfPins1, RF_SCALAR, -10.0, 400e6, 0.0, 1e3));
          VERBOSE(RF.SetMeasureUser(rfPins2, RF_SCALAR, -10.0, 400e6, 0.0, 1e3, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS));
          VERBOSE(RF.SetDigitizer(rfPins12, 1.5360e+06, samples, 300e6, RF_HIGH_PRECISION, 2, averageMode, loop, false));
          VERBOSE(RF.Prepare());

          // data empty
          FloatM1D dataM1D, cataM1D;
          FloatM2D dataM2D, cataM2D;
          VERBOSE(RF.ReadTimeDomain(rfPin2    , dataMode, dataM1D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPins12, dataMode, dataM2D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPin2    , loop - 1, samples, dataMode, cataM1D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPins12, loop - 1, samples, dataMode, cataM2D, UTL_VOID));

          // data same size (previous test returns the captured data size)
          dataM1D = dummyDval; cataM1D = dummyDval;
          dataM2D = dummyDval; cataM2D = dummyDval;
          VERBOSE(RF.ReadTimeDomain(rfPin2    , dataMode, dataM1D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPins12, dataMode, dataM2D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPin2    , loop - 1, samples, dataMode, cataM1D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPins12, loop - 1, samples, dataMode, cataM2D, UTL_VOID));
          VERBOSE_CHECK(checkEqual(rfPin2    , true, dataM1D.AllNotEqual(dummyDval)));
          VERBOSE_CHECK(checkEqual(rfPins12, true, dataM2D.AllNotEqual(dummyDval)));
          VERBOSE_CHECK(checkEqual(rfPin2    , true, cataM1D.AllNotEqual(dummyDval)));
          VERBOSE_CHECK(checkEqual(rfPins12, true, cataM2D.AllNotEqual(dummyDval)));

          // data bigger (SPR179864: non captured data entries are untouched)
          unsigned const dCaptureM1DSize1(dataM1D.GetSize(1)), cCaptureM1DSize1(cataM1D.GetSize(1));
          unsigned const dCaptureM2DSize1(dataM2D.GetSize(1)), cCaptureM2DSize1(cataM2D.GetSize(1));
          dataM1D.Resize(                         dCaptureM1DSize1 << 1, dummyDval);
          cataM1D.Resize(                         cCaptureM1DSize1 << 1, dummyDval);
          dataM2D.Resize(rfPins12.GetNumPins(), dCaptureM2DSize1 << 1, dummyDval);
          cataM2D.Resize(rfPins12.GetNumPins(), cCaptureM2DSize1 << 1, dummyDval);
          VERBOSE(RF.ReadTimeDomain(rfPin2    , dataMode, dataM1D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPins12, dataMode, dataM2D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPin2    , loop - 1, samples, dataMode, cataM1D, UTL_VOID));
          VERBOSE(RF.ReadTimeDomain(rfPins12, loop - 1, samples, dataMode, cataM2D, UTL_VOID));
          VERBOSE_CHECK(checkEqual(rfPin2, true, dataM1D.Slice(0, dCaptureM1DSize1 - 1).AllNotEqual(dummyDval)));
          VERBOSE_CHECK(checkClose(rfPin2, dummyDval, dataM1D.Slice(dCaptureM1DSize1, dataM1D.GetSize(1) - 1), tolerance));
          VERBOSE_CHECK(checkEqual(rfPin2, true, cataM1D.Slice(0, cCaptureM1DSize1 - 1).AllNotEqual(dummyDval)));
          VERBOSE_CHECK(checkClose(rfPin2, dummyDval, cataM1D.Slice(cCaptureM1DSize1, cataM1D.GetSize(1) - 1), tolerance));
          unsigned const dataM2DSize1(dataM2D.GetSize(1)), cataM2DSize1(cataM2D.GetSize(1));
          for (int pdx(0); pdx < dataM2D.GetSize(2); ++pdx) {
            VERBOSE_CHECK(checkEqual(rfPins12[pdx], true, dataM2D[pdx].Slice(0, dCaptureM2DSize1 - 1).AllNotEqual(dummyDval)));
            VERBOSE_CHECK(checkClose(rfPins12[pdx], dummyDval, dataM2D[pdx].Slice(dCaptureM2DSize1, dataM2DSize1 - 1), tolerance));
          }
          for (int pdx(0); pdx < cataM2D.GetSize(2); ++pdx) {
            VERBOSE_CHECK(checkEqual(rfPins12[pdx], true, cataM2D[pdx].Slice(0, cCaptureM2DSize1 - 1).AllNotEqual(dummyDval)));
            VERBOSE_CHECK(checkClose(rfPins12[pdx], dummyDval, cataM2D[pdx].Slice(cCaptureM2DSize1, cataM2DSize1 - 1), tolerance));
          }
        }
#if 0
    subTestHeader("ReadFrequencyDomain");
    double const dummyDvaldBc(UTL_MATH::Log(dummyDval * 10.0 + 1e-21) * 10.0);
    VERBOSE(RF.SetInvalidMeasureValue(rfPins12, 0.0));
    RF_FREQUENCY_DOMAIN_MODE const frequencyDomains[] {RF_FFT, RF_POWER_FFT, RF_LOG_DBC, RF_LOG_DBM};
    char const *const frequencyDomainStrs[] {"RF_FFT", "RF_POWER_FFT", "RF_LOG_DBC", "RF_LOG_DBM"};
    for (auto const &averageMode : averageModes)
      for (auto const &frequencyDomain : frequencyDomains)
        for (auto const &dataMode : dataModes)
          for (unsigned loop(1); loop < 3; ++loop) {
            if (verboseLevel() >= 3)
              std::cout << "    averageMode," << averageModeStrs[averageMode] << ", frequencyDomain," << frequencyDomainStrs[frequencyDomain] << ", dataMode," << dataModeStrs[dataMode] << ", loop," << loop << std::endl;

            VERBOSE(RF.SetMeasureUser(rfPins1, RF_SCALAR, -10.0, 6e9, 0.0, 1e3));
            VERBOSE(RF.SetMeasureUser(rfPins2, RF_SCALAR, -10.0, 6e9, 0.0, 1e3, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS));
            VERBOSE(RF.SetDigitizer(rfPins12, 1.5360e+06, 512, 300e6, RF_HIGH_PRECISION, 2, averageMode, loop, false));
            VERBOSE(RF.Prepare());
            if (RF_AVERAGE_POWER == averageMode) {
              FloatM1D powerM1D;
              VERBOSE(RF.ReadPowerUser(rfPins12, 6e9, powerM1D, UTL_VOID)); // update power capture data cache
            }

            // data empty
            FloatM1D dataM1D;
            FloatM2D dataM2D;
            VERBOSE(RF.ReadFrequencyDomain(rfPin2    , frequencyDomain, dataMode, dataM1D, UTL_VOID));
            VERBOSE(RF.ReadFrequencyDomain(rfPins12, frequencyDomain, dataMode, dataM2D, UTL_VOID));

            // data same size (previous test returns the captured data size)
            dataM1D = dummyDval;
            dataM2D = dummyDval;
            VERBOSE(RF.ReadFrequencyDomain(rfPin2    , frequencyDomain, dataMode, dataM1D, UTL_VOID));
            VERBOSE(RF.ReadFrequencyDomain(rfPins12, frequencyDomain, dataMode, dataM2D, UTL_VOID));
            VERBOSE_CHECK(checkEqual(rfPin2    , true, dataM1D.AllNotEqual(dummyDval)));
            // SPR180577: ReadFrequencyDomain(RF_AVERAGE_POWER) only returns loop 1 data
            //VERBOSE_CHECK(checkEqual(rfPins12, true, dataM2D.AllNotEqual(dummyDval)));
            for (int pdx(0), len(dataM2D.GetSize(1)/loop - 1); pdx < dataM2D.GetSize(2); ++pdx)
              VERBOSE_CHECK(checkEqual(rfPins12[pdx], true, dataM2D[pdx].Slice(0, len).AllNotEqual(dummyDval)));

            // data bigger (SPR179864: non captured data entries are untouched)
            unsigned const captureM1DSize1(dataM1D.GetSize(1)), captureM2DSize1(dataM2D.GetSize(1));
            dataM1D.Resize(                         captureM1DSize1 << 1, dummyDval);
            dataM2D.Resize(rfPins12.GetNumPins(), captureM2DSize1 << 1, dummyDval);
            VERBOSE(RF.ReadFrequencyDomain(rfPin2    , frequencyDomain, dataMode, dataM1D, UTL_VOID));
            VERBOSE(RF.ReadFrequencyDomain(rfPins12, frequencyDomain, dataMode, dataM2D, UTL_VOID));
            VERBOSE_CHECK(checkEqual(rfPin2, true, dataM1D.Slice(0, captureM1DSize1 - 1).AllNotEqual(dummyDval)));
            // SPR180577: -210.0 because of log conversion on all dataM2D, including invalid and untouched values
            VERBOSE_CHECK_CLOSE(rfPin2, (RF_LOG_DBM == frequencyDomain) ? -210.0 : 0.0, dataM1D.Slice(captureM1DSize1, dataM1D.GetSize(1) - 1), tolerance);
            for (int pdx(0); pdx < dataM2D.GetSize(2); ++pdx) {
              // SPR180577: ReadFrequencyDomain(RF_AVERAGE_POWER) only returns loop 1 data
              //VERBOSE_CHECK(checkEqual(rfPins12[pdx], true, dataM2D[pdx].Slice(0, captureM2DSize1 - 1).AllNotEqual(dummyDval)));
              VERBOSE_CHECK(checkEqual(rfPins12[pdx], true, dataM2D[pdx].Slice(0, captureM2DSize1/loop - 1).AllNotEqual(dummyDval)));
              VERBOSE_CHECK_CLOSE(rfPins12[pdx], (RF_LOG_DBM == frequencyDomain) ? dummyDvaldBc : (RF_LOG_DBC == frequencyDomain) ? 0.0 : dummyDval, dataM2D[pdx].Slice(captureM2DSize1, dataM2D.GetSize(1) - 1), tolerance);
            }
          }
    VERBOSE(RF.SetInvalidMeasureValue(rfPins12, UTL_FAIL_VALUE));
#endif
    subTestHeader("RF.SetMeasureLevelOffset() ReadPower() ReadEnvelopePower()");
    // effect of level offset on no power reads ReadFrequencyDomain(), ReadNoise(), ReadTimeDomain() and ReadPowerUser() can only be tested in HUT
    // the following requires a call to prepare which occured in previous subtest
    FloatM1D fm1d, fom1d;
    VERBOSE(RF.ReadPower(rfPins12, fm1d, UTL_VOID));
    FloatM1D levelOffetdBM1D(rfPins12.GetNumPins(), 5.6789);
    levelOffetdBM1D.SetValue(1, -12.34);
    VERBOSE(RF.SetMeasureLevelOffset(rfPins12, levelOffetdBM1D));
    VERBOSE(RF.ReadPower(rfPins12, fom1d, UTL_VOID));
    VERBOSE_CHECK(checkClose(rfPins12, fm1d - levelOffetdBM1D, fom1d, tolerance));
    VERBOSE(RF.ReadEnvelopePower(rfPins12, fom1d, UTL_VOID));
    VERBOSE(RF.SetMeasureLevelOffset(rfPins12, 0.0));
    VERBOSE(RF.ReadEnvelopePower(rfPins12, fm1d, UTL_VOID));
    VERBOSE_CHECK(checkClose(rfPins12, fm1d - levelOffetdBM1D, fom1d, tolerance));

    VERBOSE(RF.DeleteSetup("SetupMeasureMiscellaneous"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Measure Negative testing
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(MeasureNegative)
{
    PrintTestName();

    FloatM1D dataM1D;
    FloatM2D dataM2D;
    subTestHeader("ReadTimeDomain no rf setup");
    NEGATIVE(RF.ReadTimeDomain(rfPin2 , UTL_VOID, dataM1D, UTL_VOID)); // No setup currently selected not tested, Attempt to index into array of size 0
    NEGATIVE(RF.ReadTimeDomain(rfPins2, UTL_VOID, dataM2D, UTL_VOID)); // No setup currently selected not tested
    NEGATIVE(RF.ReadTimeDomain(rfPin2 , 0, 4, UTL_VOID, dataM1D, UTL_VOID)); // No setup currently selected not tested, Attempt to index into array of size 0
    NEGATIVE(RF.ReadTimeDomain(rfPins2, 0, 4, UTL_VOID, dataM2D, UTL_VOID)); // No setup currently selected not tested

    subTestHeader("ReadFrequencyDomain no rf setup");
    NEGATIVE(RF.ReadFrequencyDomain(rfPin2 , UTL_VOID, UTL_VOID, dataM1D, UTL_VOID)); // No setup currently selected not tested, Attempt to index into array of size 0
    NEGATIVE(RF.ReadFrequencyDomain(rfPins2, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // No setup currently selected not tested

    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, (siteInfo==24)?RF_GEN_SPLIT:RF_DEFAULT_MODE));
    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    subTestHeader("ReadTimeDomain no measure setup");
    NEGATIVE(RF.ReadTimeDomain(rfPin2 , UTL_VOID, dataM1D, UTL_VOID)); // Waveform not found, Attempt to index into array of size 0
    NEGATIVE(RF.ReadTimeDomain(rfPins2, UTL_VOID, dataM2D, UTL_VOID)); // Waveform not found
    NEGATIVE(RF.ReadTimeDomain(rfPin2 , 0, 4, UTL_VOID, dataM1D, UTL_VOID)); // Waveform not found, Attempt to index into array of size 0
    NEGATIVE(RF.ReadTimeDomain(rfPins2, 0, 4, UTL_VOID, dataM2D, UTL_VOID)); // Waveform not found

    subTestHeader("ReadFrequencyDomain no measure setup");
    NEGATIVE(RF.ReadFrequencyDomain(rfPin2 , UTL_VOID, UTL_VOID, dataM1D, UTL_VOID)); // Waveform not found, Attempt to index into array of size 0
    NEGATIVE(RF.ReadFrequencyDomain(rfPins2, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // Waveform not found

    double freq = 10e9;
    if (is6GHzGen)
        freq = 6e9;

    subTestHeader("RF.SetMeasure() - Measure Mode");
    NEGATIVE(RF.SetMeasure(rfPin2, (RF_MEASURE_MODE)100, -20.0, freq, 30.0e3));

    subTestHeader("RF.SetMeasure() - Level");
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -200.0, freq, 30.0e3));
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR,   40.0, freq, 30.0e3));

    subTestHeader("RF.SetMeasure() - Frequency");
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -20.0,  1e6, 30.0e3));
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -20.0, 11e9, 30.0e3));

    subTestHeader("RF.SetMeasure() - Resolution Bandwidth");
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -20.0, freq,     0-1));
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -20.0, freq, 100e3+1));

    FloatM1D bandM1D(rfPins24.GetNumPins(), 0);
    bandM1D.SetValue(0, 1e3);
    NEGATIVE(RF.SetMeasure(rfPins2, RF_SCALAR, FloatM1D(rfPins2.GetNumPins(), -20.0), FloatM1D(rfPins2.GetNumPins(), freq), bandM1D));

    subTestHeader("RF.SetMeasure() - Averages");
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -20.0, freq, 30.0e3,     0, RF_AVERAGE_POWER));
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -20.0, freq, 30.0e3, 65537, RF_AVERAGE_POWER));
    subTestHeader("RF.SetMeasure() - Average Mode");
    NEGATIVE(RF.SetMeasure(rfPin2, RF_SCALAR, -20.0, freq, 30.0e3, 4, (RF_AVERAGE_MODE)100));

    subTestHeader("RF.SetMeasureUser() - Measure Mode");
    NEGATIVE(RF.SetMeasureUser(rfPin2, (RF_MEASURE_MODE)100, -10, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));

    subTestHeader("RF.SetMeasureUser() - Level");
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -175.0, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR,   24.0, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));

    subTestHeader("RF.SetMeasureUser() - NH version API");
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, freq, 1.0e3, RF_FILTER_LOW_PASS, 1e9, RF_THRU_GAIN, 5, 5));

    subTestHeader("RF.SetMeasureUser() - Frequency");
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  1e6, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10, 11e9, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));

    subTestHeader("RF.SetMeasureUser() - LO Offset");
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -5e9, RF_FILTER_LOW_PASS, 1e9, 400e6));
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq,  5e9, RF_FILTER_LOW_PASS, 1e9, 400e6));

    subTestHeader("RF.SetMeasureUser() - Filter Type");
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, (RF_FILTER_TYPE)100, 1e9, 400e6));

    subTestHeader("RF.SetMeasureUser() - Filter Frequency");
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, RF_FILTER_LOW_PASS, -1, 400e6));
    
    if(isWDSP)
    {
        REDDRAGON_MEASURE_DATA dataFC1 = GetMeasureData(1, isWDSP, 0);
        REDDRAGON_MEASURE_DATA dataFC17 = GetMeasureData(17, isWDSP, 0);
        REDDRAGON_MEASURE_DATA dataFC9 = GetMeasureData(9, isWDSP, 0);
        
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, dataFC17.pm_filter_type, dataFC1.pm_filter_frequency));
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, dataFC1.pm_filter_type, dataFC1.pm_filter_frequency, dataFC9.diplexer_frequency));
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, dataFC17.pm_filter_type, dataFC17.pm_filter_frequency, dataFC9.diplexer_frequency));
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, dataFC9.pm_filter_type, dataFC9.pm_filter_frequency, dataFC1.diplexer_frequency));
    
        subTestHeader("RF.SetMeasureUser() - Frequency not supported by filter combo");
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  500e6, -1.1e6, dataFC9.pm_filter_type, dataFC9.pm_filter_frequency, dataFC9.diplexer_frequency));     
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  1500e6, -1.1e6, dataFC17.pm_filter_type, dataFC17.pm_filter_frequency, dataFC17.diplexer_frequency));
 
        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 1200e6, /*LOOffset=*/ dataFC17.if_frequency, /*OccupiedBandwidth=*/ dataFC17.if_frequency * 2));
        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC9.if_frequency, /*OccupiedBandwidth=*/ dataFC9.if_frequency * 2));

        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC1 to FC17");
        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC1.if_frequency, /*OccupiedBandwidth=*/ 1.25e6*2 - dataFC1.if_frequency));
        
        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC1 to FC9");
        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC1.if_frequency, /*OccupiedBandwidth=*/ (20e6 + 1e3)*2 - dataFC1.if_frequency));
        
        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC17 to FC9");
        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC17.if_frequency, /*OccupiedBandwidth=*/ (20e6 + 1e3)*2 - dataFC17.if_frequency));
    }
    else
    {
        REDDRAGON_MEASURE_DATA dataFC1 = GetMeasureData(1, isWDSP, 0);
        REDDRAGON_MEASURE_DATA dataFC8 = GetMeasureData(8, isWDSP, 0);
        
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, dataFC8.pm_filter_type, dataFC1.pm_filter_frequency));
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, dataFC8.pm_filter_type, dataFC8.pm_filter_frequency, dataFC1.diplexer_frequency));
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, dataFC1.pm_filter_type, dataFC1.pm_filter_frequency, dataFC8.diplexer_frequency));
    
        subTestHeader("RF.SetMeasureUser() - Frequency not supported by filter combo");
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  500e6, -1.1e6, dataFC8.pm_filter_type, dataFC8.pm_filter_frequency, dataFC8.diplexer_frequency));
        NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  1500e6, -1.1e6, dataFC1.pm_filter_type, dataFC1.pm_filter_frequency, dataFC1.diplexer_frequency));

        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 1200e6, /*LOOffset=*/ dataFC1.if_frequency, /*OccupiedBandwidth=*/ dataFC1.if_frequency * 2));
        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC8.if_frequency, /*OccupiedBandwidth=*/ dataFC8.if_frequency * 2));

        subTestHeader("SetMeasureUser/SetDigitizer - OccupiedBandwidth FC1 to FC8");
        NEGATIVE(RF.SetMeasureUser(/*Pins=*/ rfPin2, /*Mode=*/ RF_SCALAR, /*MaxLevel=*/ -20.0, /*Frequency=*/ 300e6, /*LOOffset=*/ dataFC1.if_frequency, /*OccupiedBandwidth=*/ 1.25e6*2 - dataFC1.if_frequency));
    }
    
    subTestHeader("RF.SetMeasureUser() - Occupied Bandwidth");
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, -1));
    NEGATIVE(RF.SetMeasureUser(rfPin2, RF_SCALAR, -10,  freq, -1.1e6, 2e9));

    subTestHeader("RF.SetDigitizer() - Sample Rate");
    NEGATIVE(RF.SetDigitizer(rfPin2,  100.0, 8192));
    NEGATIVE(RF.SetDigitizer(rfPin2,  5.0e9, 8192));

    double tooLowSampleRate = isWDSP? 1.3e4 : 488281.0;
    NEGATIVE(RF.SetDigitizer(rfPin2, tooLowSampleRate, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
    NEGATIVE(RF.SetDigitizer(rfPin2,  4.4e9+1, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));

    NEGATIVE(RF.SetDigitizer(rfPin2, 125e6-1, 1, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
    NEGATIVE(RF.SetDigitizer(rfPin2, 400e6+1, 1, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));

    subTestHeader("RF.SetDigitizer() - Samples");
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6,              0, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));
    
    //max samples = 2G for WDSP, 64M for DigHB
    unsigned int maxSamples = isWDSP? 0x80000000 : 0x4000000;
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6, maxSamples + 1, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));

    subTestHeader("RF.SetDigitizer() - Filter Type");
    double digConverterRate = isWDSP? 2.304e9 : 384e6;
    double decRatio = isWDSP? 768 : 128;
    double digFilterFreq = isWDSP? 900e6 : 3e8;
    DSPFilterTypeS badDigFilterType = isWDSP? DSP_FILTER_BANDPASS : DSP_FILTER_BAND_REJECT;
    NEGATIVE(RF.SetDigitizer(/*Pins=*/ rfPins2, /*ConverterRate=*/ digConverterRate, /*DecimationRatio=*/ decRatio, /*Samples=*/ 30000, /*FilterType=*/ badDigFilterType, /*FilterFrequency=*/ digFilterFreq, /*Precision=*/ RF_HIGH_PRECISION, /*Averages=*/ 8, /*AverageMode=*/ RF_AVERAGE_UTP, /*Loops=*/ 1, /*Carrier=*/ 288.0000e6, /*FrequencyType=*/ RF_IF_FREQUENCY, /*Frequency=*/ 0.0, /*SyncDDC=*/ false, /*UTPSync=*/ false));

    subTestHeader("RF.SetDigitizer() - Filter Frequency");
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6, 8192, -1, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false));

    subTestHeader("RF.SetDigitizer() - Precision");
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6, 8192, 300e6, (RF_PRECISION)100, 1, RF_AVERAGE_UTP, 1, false));

    subTestHeader("RF.SetDigitizer() - Averages");
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6, 8192, 300e6, RF_HIGH_PRECISION,     0, RF_AVERAGE_UTP, 1, false));
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6, 8192, 300e6, RF_HIGH_PRECISION, 65537, RF_AVERAGE_UTP, 1, false));

    subTestHeader("RF.SetDigitizer() - Loops");
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP,                0, false));
    NEGATIVE(RF.SetDigitizer(rfPin2, 50e6, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 16*1024*1024 + 1, false));

    subTestHeader("RF.SetReadbackParameters()");
    if (isWDSP) { // SetReadbackParameters not supported for WDSP
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1,  2, RF_IF_FREQUENCY, 3, 4, 5)); // parameter values don't matter
    }
    else { // DIGHB
      //DIG IF
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1.101000e6,  300e6, RF_IF_FREQUENCY, -4.01e9, 1, 1));
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1.101000e6,  300e6, RF_IF_FREQUENCY,  4.01e9, 1, 1));

      //DIG LO
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1.101000e6,  300e6, RF_LO_FREQUENCY, -4.01e9, 1, 1));
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1.101000e6,  300e6, RF_LO_FREQUENCY,  4.01e9, 1, 1));

      //Carrier
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1.101000e6,  4.01e9, RF_LO_FREQUENCY,  300e6, 1, 1));
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1.101000e6, -4.01e9, RF_LO_FREQUENCY,  300e6, 1, 1));

      //FrequencyType
      NEGATIVE(RF.SetReadbackParameters(rfPin2, 1.101000e6, 300e6, (RFFrequencyTypeS)3,  50e6, 1, 1));
    }

    subTestHeader("RF.SetMeasureEnvelopePower() - Window");

    // Call defineSetup to deselect previously selected waveforms
    // For Negative Testing this is the way to remove waveforms from the dsp.
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    }
    else if ( siteInfo == 24 ) { 
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW));
    }

    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2/*4*/, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));

    VERBOSE(RF.SetMeasure(rfPin2, RF_SCALAR, -10.0, 6e9, 1e3));
    VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, isWDSP? 12001 : 4097, 0, 1));
    NEGATIVE(RF.Prepare()); // Window: Value out of range

    subTestHeader("RF.SetMeasureEnvelopePower() - Hold");

    // Call defineSetup to deselect previously selected waveforms
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    }
    else if ( siteInfo == 24 ) { 
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else {  
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW));
    }
    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2/*4*/, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));

    VERBOSE(RF.SetMeasure(rfPin2, RF_SCALAR, -10.0, 6e9, 1e3));
    if (isWDSP)
        VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, 8, 12001, 1));
    else
        VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, 1, 4096, 1));  // UnsignedS
    NEGATIVE(RF.Prepare()); // Hold: Value out of range

    subTestHeader("RF.SetMeasureEnvelopePower() - Ratio");

    // Call defineSetup to deselect previously selected waveforms
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    }
    else if ( siteInfo == 24 ) { 
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else { 
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW));
    }
    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2/*4*/, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));

    VERBOSE(RF.SetMeasure(rfPin2, RF_SCALAR, -10.0, 6e9, 1e3));
    if (isWDSP)
        VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, 8, 8, 5));
    else
        VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, 1, 1, 5));
    NEGATIVE(RF.Prepare()); // Invalid envelope power ratio (only 1, 2 or 4 allowed). Resetting envelope_power_ratio to 1.

    // Call defineSetup to deselect previously selected waveforms
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    }
    else if ( siteInfo == 24 ) { 
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else { 
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW));
    }
    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2/*4*/, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));

    VERBOSE(RF.SetMeasure(rfPin2, RF_SCALAR, -10.0, 6e9, 1e3));
    VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, 1, 1, 4));
    NEGATIVE(RF.Prepare()); // Value (envelope_power_ratio * decimation_ratio) out of range. Resetting envelope_power_ratio to 1.

    // set right value ReadFrequencyDomain last 3 NEGATIVE() - 1
    VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, 1, 1, 1));
    //at least 8 Envelope Power Window needed for WDSP
    if (isWDSP) VERBOSE(RF.SetMeasureEnvelopePower(rfPin2, 8, 8, 4));

    subTestHeader("ReadTimeDomain IntMxD");
    // No setup currently selected not tested
    IntM1D dataiM1D;
    IntM2D dataiM2D;
    NEGATIVE(RF.ReadTimeDomain(rfPin2 , dataiM1D, UTL_VOID)); // Property not found
    NEGATIVE(RF.ReadTimeDomain(rfPins2, dataiM2D, UTL_VOID)); // Property not found
    NEGATIVE(RF.ReadTimeDomain(rfPin2 , 0, 4, dataiM1D, UTL_VOID)); // Property not found
    NEGATIVE(RF.ReadTimeDomain(rfPins2, 0, 4, dataiM2D, UTL_VOID)); // Property not found

    subTestHeader("ReadTimeDomain FloatMxD");
    dataM1D = UTL_VOID;
    dataM2D = UTL_VOID;
    NEGATIVE(RF.ReadTimeDomain(rfPin3 , UTL_VOID, dataM1D, UTL_VOID)); // Pins not found in current setup, Attempt to index into array of size 0
    NEGATIVE(RF.ReadTimeDomain(rfPins3, UTL_VOID, dataM2D, UTL_VOID)); // Pins not found in current setup
    NEGATIVE(RF.ReadTimeDomain(rfPin3 , 0, 4, UTL_VOID, dataM1D, UTL_VOID)); // Pins not found in current setup, Attempt to index into array of size 0
    NEGATIVE(RF.ReadTimeDomain(rfPins3, 0, 4, UTL_VOID, dataM2D, UTL_VOID)); // Pins not found in current setup
    dataM2D.Resize(rfPins2.GetNumPins(), 1);
    NEGATIVE(RF.ReadTimeDomain(rfPins2 , UTL_VOID, dataM2D, UTL_VOID)); // Data container not large enough to hold FFT
    NEGATIVE(RF.ReadTimeDomain(rfPins2, 0, 4, UTL_VOID, dataM2D, UTL_VOID)); // Data container not large enough to hold FFT
    // cannot test timeout in eut: Capture not started or not done yet

    subTestHeader("ReadFrequencyDomain");
    dataM1D = UTL_VOID;
    dataM2D = UTL_VOID;
    NEGATIVE(RF.ReadFrequencyDomain(rfPin3 , UTL_VOID, UTL_VOID, dataM1D, UTL_VOID)); // Pins not found in current setup, Attempt to index into array of size 0
    NEGATIVE(RF.ReadFrequencyDomain(rfPins3, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // Pins not found in current setup
    // cannot test timeout in eut: Capture not started or not done yet
    dataM2D.Resize(rfPins2.GetNumPins(), 1);

    // Call defineSetup to deselect previously selected waveforms
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    }
    else if ( siteInfo == 24 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else { 
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW));
    }
    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2/*4*/, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));

    VERBOSE(RF.SetMeasure(rfPin2, RF_SCALAR, -10.0, 6e9, 1e3));
    VERBOSE(RF.Prepare());
    VERBOSE_CHECK(checkEqual(rfPin2, RF_AVERAGE_UTP, RF.GetMeasureAverageMode(rfPin2)));
    NEGATIVE(RF.ReadFrequencyDomain(rfPins2, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // utp, loop 1: Data container not large enough to hold FFT
 
    // Call defineSetup to deselect previously selected waveforms
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    }
    else if ( siteInfo == 24 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW));
    }
    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2/*4*/, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));

    VERBOSE(RF.SetMeasureUser(rfPins2, RF_SCALAR, -10.0, 400e6, 0.0, 1e3));
    VERBOSE(RF.SetDigitizer(rfPins2, 1.5360e+06, isWDSP? 512 : 2, 300e6, RF_HIGH_PRECISION, 2, RF_AVERAGE_UTP, 4, false));
    VERBOSE(RF.Prepare());
    NEGATIVE(RF.ReadFrequencyDomain(rfPins2, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // utp, loop 4: Data container not large enough to hold FFT

    // Call defineSetup to deselect previously selected waveforms
    if ( siteInfo == 12 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    }
    else if ( siteInfo == 24 ) {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else {
        VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPin1, RF_SOURCE_CW));
    }
    VERBOSE(RF.DefineSetup("SetupMeasureNegative", rfPins2/*4*/, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupMeasureNegative"));

    VERBOSE(RF.SetMeasure(rfPin2, RF_SCALAR, -10.0, 6e9, 1e3, 1, RF_AVERAGE_POWER));
    VERBOSE(RF.Prepare());
    VERBOSE_CHECK(checkEqual(rfPin2, RF_AVERAGE_POWER, RF.GetMeasureAverageMode(rfPin2)));
    NEGATIVE(RF.ReadFrequencyDomain(rfPins2, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // power: Data container not large enough to hold FFT

    VERBOSE(RF.DeleteSetup("SetupMeasureNegative"));

    subTestHeader("SetMeasureGain");
    NEGATIVE(RF.SetMeasureGain(rfPins2, FloatM(UTL_VOID), UTL_VOID)); // Property not found
    dataM1D = UTL_VOID;
    NEGATIVE(RF.SetMeasureGain(rfPins2, dataM1D, dataM1D)); // Property not found

    subTestHeader("SetMeasureLOFrequency");
    NEGATIVE(RF.SetMeasureLOFrequency(rfPins2, 0.5e6 - 1e-9, 0.5e6)); // below min: Invalid SGMA generator frequency
    NEGATIVE(RF.SetMeasureLOFrequency(rfPins2, 12.75e9 + 1.0, 0.0)); // above max: Invalid SGMA generator frequency
}
#endif //TEST_MEASURE

#ifdef TEST_MEASURE_SWEPT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE SWEPT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(MeasureSweptNegative)
{
  //Swept-S not supported with cross brick pins + quad site
  if (siteInfo == 24)
    return;

  PrintTestName();

	subTestHeader("SetMeasure1PortSwept - No Setup");
  NEGATIVE(RF.SetMeasure1PortSwept(rfPins12, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected

  FloatM1D dataM1D;
  FloatM2D dataM2D;
	subTestHeader("Read1PortSwept - Inconsistent");
  NEGATIVE(RF.Read1PortSwept(rfPin1 , UTL_VOID, dataM1D, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read1PortSwept(rfPins1, UTL_VOID, dataM2D, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read1PortSwept(rfPin1 , UTL_VOID, UTL_VOID, dataM1D, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read1PortSwept(rfPins1, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // Read API inconsistent with last measure
  // rf measure setup check after RFMeasureType check never fails in Read1PortSwept because RFMeasureType is set by SetMeasure1PortSwept if measure setup is selected

	subTestHeader("SetMeasure2PortSwept - No Setup");
  NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, -10.0, 6.0, 2.0e9, 2.6e9, 2e8, 4, 1e-6)); // No setup currently selected

	subTestHeader("Read2PortSwept - Inconsistent");
  NEGATIVE(RF.Read2PortSwept(rfPin1 , rfPin1 , UTL_VOID, dataM1D, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read2PortSwept(rfPins1, rfPins1, UTL_VOID, dataM2D, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read2PortSwept(rfPin1 , rfPin1 , UTL_VOID, UTL_VOID, dataM1D, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read2PortSwept(rfPins1, rfPins1, UTL_VOID, UTL_VOID, dataM2D, UTL_VOID)); // Read API inconsistent with last measure
  // rf measure setup check after RFMeasureType check never fails in Read2PortSwept because RFMeasureType is set by SetMeasure2PortSwept if measure setup is selected

  VERBOSE(RF.DefineSetup("SetupSweptReadCal", rfPins1, rfPins2, RF_MEASURE_SWEPT));
  VERBOSE(RF.ResolveSetup("SetupSweptReadCal"));
  VERBOSE(RF.SelectSetup("SetupSweptReadCal"));
  
  dataM1D.Resize(1);
  subTestHeader("ReadCalFactors1PortSwept - Bad Size");
  NEGATIVE(RF.ReadCalFactors1PortSwept(rfPin1,         8.5e9, dataM1D)); // The size of the result data needs to be 6., No setup currently selected
  
  //need setup for some errors error
  VERBOSE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 1, 0.0, 2.4e9, 2.8e9, 100e6, 1));
  
  dataM1D.Resize(6);
  subTestHeader("ReadCalFactors1PortSwept - No Freq Found");
  NEGATIVE(RF.ReadCalFactors1PortSwept(rfPin1,         8.5e9, dataM1D)); //frequency not found in measure plan
  
  subTestHeader("ReadCalFactors2PortSwept - Bad Size");
  dataM1D.Resize(1);
  NEGATIVE(RF.ReadCalFactors2PortSwept(rfPin1, rfPin2, 8.5e9, dataM1D)); // The size of the result data needs to be 24., No setup currently selected
  
  dataM1D.Resize(24);
  subTestHeader("ReadCalFactors2PortSwept - No Freq Found");
  NEGATIVE(RF.ReadCalFactors1PortSwept(rfPin1,         8.5e9, dataM1D)); //frequency not found in measure plan
  
  VERBOSE(RF.DeleteSetup("SetupSweptReadCal"));

	subTestHeader("SetMeasure1PortSwept - Pins not in setup");
	VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, RF_MEASURE_SWEPT));
	VERBOSE(RF.ResolveSetup("SetupSwept"));
	VERBOSE(RF.SelectSetup("SetupSwept"));
  NEGATIVE(RF.SetMeasure1PortSwept(rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
	VERBOSE(RF.DeleteSetup("SetupSwept"));

	subTestHeader("SetMeasure2PortSwept - Pins not in setup");
  VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, rfPins1, RF_MEASURE_SWEPT));
  VERBOSE(RF.ResolveSetup("SetupSwept"));
  VERBOSE(RF.SelectSetup("SetupSwept"));
  NEGATIVE(RF.SetMeasure2PortSwept(rfPins2, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
  NEGATIVE(RF.SetMeasure2PortSwept(rfPins2, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
  NEGATIVE(RF.SetMeasure2PortSwept(rfPins2, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
	VERBOSE(RF.DeleteSetup("SetupSwept"));

	// Test parameters out of range for 1port- do these all with one setup
	VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, RF_MEASURE_SWEPT));
	VERBOSE(RF.ResolveSetup("SetupSwept"));
	VERBOSE(RF.SelectSetup("SetupSwept"));

	subTestHeader("SetMeasure1PortSwept - Validate Level");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, -174.1, 1.0e9, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 19.1, 1.0e9, 2.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure1PortSwept - Validate StartFreq");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 600.0e6-0.1, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));

	subTestHeader("SetMeasure1PortSwept - Validate StopFreq");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 2.0e9, 600e6-0.1, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 2.0e9, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));
    
	subTestHeader("SetMeasure1PortSwept - Validate StepFreq");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 1.0e9, 2.0e9, 10e3-0.1, 16));
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 1.0e9, 2.0e9, is6GHzGen? 5.5e9+0.1 : 8.5e9+0.1, 16));  // not multiple of 250KHz
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 1.0e9, 2.0e9, is6GHzGen? 6.0e9+250e3 : 10.6e9+250e3, 16));

	subTestHeader("SetMeasure1PortSwept - Validate Averages");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 1.0e9, 2.0e9, 1.0e8, 0));
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 1.0e9, 2.0e9, 1.0e8, 65537));

	subTestHeader("SetMeasure1PortSwept - StartFreq > StopFreq");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 2.0e9, 1.0e9, 1.0e8, 16));
	
	subTestHeader("SetMeasure1PortSwept - StartFreq = StopFreq");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 2.0e9, 2.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure1PortSwept - Span Not Evenly Divisible by Step");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 2.0e9, 3.0e9, 3.0e8, 16));
	
	subTestHeader("SetMeasure1PortSwept - Sweep loops greater than max digitizer loops");
	NEGATIVE(RF.SetMeasure1PortSwept(rfPins1, 0.0, 2.0e9, 3.5e9, 10e3, 16));

	VERBOSE(RF.DeleteSetup("SetupSwept"));

	// Test parameters out of range for 2port- do these all with one setup
	VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, rfPins2, RF_MEASURE_SWEPT));
	VERBOSE(RF.ResolveSetup("SetupSwept"));
	VERBOSE(RF.SelectSetup("SetupSwept"));

	subTestHeader("SetMeasure2PortSwept - Validate Level");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, -174.1, 1.0e9, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 19.1, 1.0e9, 2.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSwept - Validate StartFreq");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 600.0e6-0.1, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSwept - Validate StopFreq");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 2.0e9, 600e6-0.1, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 2.0e9, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSwept - Validate StepFreq");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, 10e3-0.1, 16));
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, is6GHzGen? 5.5e9+0.1 : 8.5e9+0.1, 16));  // not multiple of 250KHz
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, is6GHzGen? 6.0e9+250e3 : 10.6e9+250e3, 16));

	subTestHeader("SetMeasure2PortSwept - Validate Averages");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, 1.0e8, 0));
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, 1.0e8, 65537));

	subTestHeader("SetMeasure2PortSwept - StartFreq > StopFreq");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 2.0e9, 1.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSwept - Span Not Evenly Divisible by Step");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 2.0e9, 3.0e9, 3.0e8, 16));
	
    subTestHeader("SetMeasure2PortSwept - Sweep loops greater than max digitizer loops");
	NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, 2.0e9, 3.2e9, 10e3, 16));

	VERBOSE(RF.DeleteSetup("SetupSwept"));
	
	
	//User negative checks
	subTestHeader("SetMeasure1PortSweptUser - No Setup");
  NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins12, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected

  FloatM1D dataM1DUser;
  FloatM2D dataM2DUser;
	subTestHeader("Read1PortSwept - Inconsistent");
  NEGATIVE(RF.Read1PortSwept(rfPin1 , UTL_VOID, dataM1DUser, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read1PortSwept(rfPins1, UTL_VOID, dataM2DUser, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read1PortSwept(rfPin1 , UTL_VOID, UTL_VOID, dataM1DUser, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read1PortSwept(rfPins1, UTL_VOID, UTL_VOID, dataM2DUser, UTL_VOID)); // Read API inconsistent with last measure
  // rf measure setup check after RFMeasureType check never fails in Read1PortSwept because RFMeasureType is set by SetMeasure1PortSweptUser if measure setup is selected

	subTestHeader("SetMeasure2PortSweptUser - No Setup");
  NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
  NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // No setup currently selected
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, -10.0, 6.0, 2.0e9, 2.6e9, 2e8, 4, 1e-6)); // No setup currently selected

	subTestHeader("Read2PortSwept - Inconsistent");
  NEGATIVE(RF.Read2PortSwept(rfPin1 , rfPin1 , UTL_VOID, dataM1DUser, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read2PortSwept(rfPins1, rfPins1, UTL_VOID, dataM2DUser, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read2PortSwept(rfPin1 , rfPin1 , UTL_VOID, UTL_VOID, dataM1DUser, UTL_VOID)); // Read API inconsistent with last measure
  NEGATIVE(RF.Read2PortSwept(rfPins1, rfPins1, UTL_VOID, UTL_VOID, dataM2DUser, UTL_VOID)); // Read API inconsistent with last measure
  // rf measure setup check after RFMeasureType check never fails in Read2PortSwept because RFMeasureType is set by SetMeasure2PortSweptUser if measure setup is selected

  dataM1DUser.Resize(1);

	subTestHeader("SetMeasure1PortSweptUser - Pins not in setup");
	VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, RF_MEASURE_SWEPT));
	VERBOSE(RF.ResolveSetup("SetupSwept"));
	VERBOSE(RF.SelectSetup("SetupSwept"));
  NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
	VERBOSE(RF.DeleteSetup("SetupSwept"));

	subTestHeader("SetMeasure2PortSweptUser - Pins not in setup");
  VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, rfPins1, RF_MEASURE_SWEPT));
  VERBOSE(RF.ResolveSetup("SetupSwept"));
  VERBOSE(RF.SelectSetup("SetupSwept"));
  NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins2, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
  NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins2, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
  NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins2, rfPins2, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)); // Pins not found in current setup
	VERBOSE(RF.DeleteSetup("SetupSwept"));

	// Test parameters out of range for 1port- do these all with one setup
	VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, RF_MEASURE_SWEPT));
	VERBOSE(RF.ResolveSetup("SetupSwept"));
	VERBOSE(RF.SelectSetup("SetupSwept"));

	subTestHeader("SetMeasure1PortSweptUser - Validate Level");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, -174.1, 1.0e9, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 19.1, 1.0e9, 2.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure1PortSweptUser - Validate StartFreq");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 600.0e6-0.1, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));

	subTestHeader("SetMeasure1PortSweptUser - Validate StopFreq");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 2.0e9, 600e6-0.1, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 2.0e9, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));
    
	subTestHeader("SetMeasure1PortSweptUser - Validate StepFreq");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 1.0e9, 2.0e9, 10e3-0.1, 16));
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 1.0e9, 2.0e9, is6GHzGen? 5.5e9+0.1 : 8.5e9+0.1, 16));  // not multiple of 250KHz
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 1.0e9, 2.0e9, is6GHzGen? 6.0e9+250e3 : 10.6e9+250e3, 16));

	subTestHeader("SetMeasure1PortSweptUser - Validate Averages");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 1.0e9, 2.0e9, 1.0e8, 0));
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 1.0e9, 2.0e9, 1.0e8, 65537));

	subTestHeader("SetMeasure1PortSweptUser - StartFreq > StopFreq");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 2.0e9, 1.0e9, 1.0e8, 16));
	
	subTestHeader("SetMeasure1PortSweptUser - StartFreq = StopFreq");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 2.0e9, 2.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure1PortSweptUser - Span Not Evenly Divisible by Step");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 2.0e9, 3.0e9, 3.0e8, 16));
	
	subTestHeader("SetMeasure1PortSweptUser - Sweep loops greater than max digitizer loops");
	NEGATIVE(RF.SetMeasure1PortSweptUser(rfPins1, 0.0, 2.0e9, 3.5e9, 10e3, 16));

	VERBOSE(RF.DeleteSetup("SetupSwept"));

	// Test parameters out of range for 2port- do these all with one setup
	VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, rfPins2, RF_MEASURE_SWEPT));
	VERBOSE(RF.ResolveSetup("SetupSwept"));
	VERBOSE(RF.SelectSetup("SetupSwept"));

	subTestHeader("SetMeasure2PortSweptUser - Validate Level");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, -174.1, 1.0e9, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 19.1, 1.0e9, 2.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSweptUser - Validate StartFreq");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 600.0e6-0.1, 2.0e9, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSweptUser - Validate StopFreq");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 2.0e9, 600e6-0.1, 1.0e8, 16));
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 2.0e9, is6GHzGen? 6.0e9+0.1 : 10.6e9+0.1, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSweptUser - Validate StepFreq");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, 10e3-0.1, 16));
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, is6GHzGen? 5.5e9+0.1 : 8.5e9+0.1, 16));  // not multiple of 250KHz
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, is6GHzGen? 6.0e9+250e3 : 10.6e9+250e3, 16));

	subTestHeader("SetMeasure2PortSweptUser - Validate Averages");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, 1.0e8, 0));
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 1.0e9, 2.0e9, 1.0e8, 65537));

	subTestHeader("SetMeasure2PortSweptUser - StartFreq > StopFreq");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 2.0e9, 1.0e9, 1.0e8, 16));

	subTestHeader("SetMeasure2PortSweptUser - Span Not Evenly Divisible by Step");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 2.0e9, 3.0e9, 3.0e8, 16));
	
    subTestHeader("SetMeasure2PortSweptUser - Sweep loops greater than max digitizer loops");
	NEGATIVE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, 0.0, 2.0e9, 3.2e9, 10e3, 16));
	    
    subTestHeader("SetMeasure2PortSwept - Sweep result array size greater than maximum Unison FloatM1D size");
    NEGATIVE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, 0.0, .6e9, 8.5e9, 10e3, 16));
        
    VERBOSE(RF.DeleteSetup("SetupSwept"));
}

TEST(MeasureSwept)
{
  //Swept-S not supported with cross brick pins + quad site
  if (siteInfo == 24)
    return;

  PrintTestName();

  // Structure and table definition for SweptS tests.  This is shared between 1port and 2port.
  struct SweptTest {
		// Input parameters
		std::string     subTestHeader;
		double          level;
		double          startFrequency;
		double          stopFrequency;
		double          stepFrequency;
		int             averages;
		double          DUTGain;  // 2-port only
		double          wait;  // 2-port only
		// Output parameters
		int             numSweeps;
		int             numDefaultFreqs;
		double          firstSweepFrequency;
		
		SweptTest(std::string subTestHeader, double level, double startFrequency, double stopFrequency, double stepFrequency, int averages, double DUTGain, double wait, int numSweeps, int numDefaultFreqs, double firstSweepFrequency) :
			subTestHeader(subTestHeader), level(level), startFrequency(startFrequency), stopFrequency(stopFrequency), stepFrequency(stepFrequency), averages(averages), DUTGain(DUTGain), wait(wait), numSweeps(numSweeps), numDefaultFreqs(numDefaultFreqs), firstSweepFrequency(firstSweepFrequency) {}
  };
	
	typedef std::list<SweptTest *> SweptTestList;
	
	double maxFreq = is6GHzGen? 6e9 : 8.5e9;

	// TODO Review this list for completeness, add more tests and corner cases as necessary.
	SweptTestList sweptTestData = {
		//            ---------------------------------- Input parameters -------------------------------------------, --- Output parameters ---
        //
        //      subTestHeader,           level,  startFreq, stopFreq,       stepFreq, averages, DUTGain, wait,  sweeps,   defaultFreqs,    firstFreq
		new SweptTest( "Simple Test",             -2.0,   3.0e9,     3.250e9,        250e6,       16,    0.0,     0.0,       2,  2,    3.0e9  ),
		new SweptTest( "190MHz Span",             -2.0,   3.0e9,     3.190e9,         19e6,       12,    1.0,     1.0,      11,  19,    3.0e9  ),
		new SweptTest( ">190MHz Span",            -2.0,   4.0e9,     4.500e9,        250e6,       12,    2.0,     2.0,       3, 3,    4.0e9  ),
        new SweptTest( "Step Size >250KHz",        0.0,   3.0e9,     3.005e9,        500e3,       25,    5.0,     0.1,      11,  2,    3.0e9  ),
		new SweptTest( "Step Size =250KHz",        0.0,   3.0e9,     3.001e9,        250e3,       25,    5.0,     0.1,       5,  2,    3.0e9  ),
		new SweptTest( "Step Size <250KHz",       -2.0,   3.0e9,     3.001e9,         50e3,       16,   -1.0,   0.001,      21,  2,    3.0e9  ),
		new SweptTest( "Min Start Freq",          -2.0, 600.0e6,     3.0e9,          100e6,       16,   -5.0,     0.0,      25, 25,    600.0e6  ),
		new SweptTest( "Max Start Freq",           5.0, maxFreq-100e6, maxFreq,      100e6,       16,    0.0,     0.0,       2,  is6GHzGen? 2 : 2, maxFreq-100e6  ),
		new SweptTest( "Min Stop Freq",           -2.0, 600.0e6,   600.010e6,         10e3,       16,    0.0,     0.0,       2,  2,    600.0e6  ),
		new SweptTest( "Max Stop Freq",           -2.0, maxFreq-500e6, maxFreq,      100e6,       16,    0.0,     0.0,       6, is6GHzGen? 6 : 6,    maxFreq-500e6  ),		
		new SweptTest( "Full Freq Range",         -2.0, 600.0e6,     maxFreq,        100e6,       16,    0.0,     0.0, is6GHzGen? 55 : 80, is6GHzGen? 55 : 80, 600.0e6  ),
		new SweptTest( "Min Step Freq",           -2.0,   2.0e9,     2.1e9,           10e3,       16,    0.0,     0.0,   10001,  21,   2.0e9  ),
		new SweptTest( "Max Step Freq",           -2.0, 600.0e6,     maxFreq, maxFreq-600e6,      16,    0.0,     0.0,       2,  is6GHzGen? 2 : 2,   600.0e6  ), // can't test 10e9
		new SweptTest( "Min Averages",            -2.0,   3.0e9,     3.250e9,        250e6,        1,    0.0,     0.0,       2,  2,   3.0e9  ),
		new SweptTest( "Max Averages",            -2.0,   3.0e9,     3.250e9,        250e6,  isWDSP?52428:1024, 0.0,  0.0,   2,  2,    3.0e9  ),
		new SweptTest( "Min Level",             -120.0,   3.0e9,     3.250e9,        250e6,       16,    0.0,     0.0,       2,  2,    3.0e9  ), // limited by generator
		new SweptTest( "Max Level",               18.0,   3.0e9,     3.250e9,        250e6,       16,    0.0,     0.0,       2,  2,    3.0e9  )  // limited by generator
    
    };

    for(int user = 0; user < 2; ++user)
    {
        string header = user ? "(User)" : "(Default)";
   
        // SetMeasure1PortSwept tests
        VERBOSE(RF.DefineSetup("SetupSwept", rfPins12, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
        VERBOSE(RF.ResolveSetup("SetupSwept"));
        VERBOSE(RF.SelectSetup("SetupSwept"));
        if (verboseLevel() >= 5)
            UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
    
    
    // Test the Set API, number of sweeps calculated, and sweep frequency list
    
        
        
        for (auto const &sweptTest : sweptTestData)
        {   
            subTestHeader("SetMeasure1PortSwept " + header + " - " + sweptTest->subTestHeader);
            if(user)
                VERBOSE(RF.SetMeasure1PortSweptUser(/*Pins=*/ rfPins12, /*Level=*/ sweptTest->level, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages));
            else
                VERBOSE(RF.SetMeasure1PortSwept(/*Pins=*/ rfPins12, /*Level=*/ sweptTest->level, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages));
            VERBOSE(RF.Prepare());
    
            FloatS1D expFreqsS1D(sweptTest->numSweeps);
            for (int i = 0; i < sweptTest->numSweeps; i++)
                expFreqsS1D[i] = sweptTest->firstSweepFrequency + (i * sweptTest->stepFrequency);
            
            FloatS1D measFreqsS1D(RF.GetSweptMeasureFrequencies());
            
            VERBOSE_CHECK(checkEqual( user ? sweptTest->numSweeps : sweptTest->numDefaultFreqs, measFreqsS1D.GetSize()));
            
            if(user)
                VERBOSE_CHECK(checkClose(expFreqsS1D, measFreqsS1D, FloatS1D(expFreqsS1D.GetSize(), tolerance)));
        }
    

        VERBOSE(RF.DeleteSetup("SetupSwept"));
    
        
        // Test the Read and Wait APIs
        subTestHeader("Read1PortSwept " + header + "+Wait");
        VERBOSE(RF.DefineSetup("SetupSwept", rfPins12, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
        VERBOSE(RF.ResolveSetup("SetupSwept"));
        VERBOSE(RF.SelectSetup("SetupSwept"));
        if (verboseLevel() >= 5)
            UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
        if(user)
            VERBOSE(RF.SetMeasure1PortSweptUser(rfPins12, -10.0, 2.4e9, 2.8e9, 1e8, 4)); // 5 sweeps
        else
            VERBOSE(RF.SetMeasure1PortSwept(rfPins12, -10.0, 2.4e9, 2.8e9, 1e8, 4)); // 118 freqs
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartMeasure(rfPins12));
        VERBOSE(RF.Wait(rfPin1));
        VERBOSE(RF.Wait(rfPin2));
        VERBOSE(RF.Wait(rfPins12));
        
        RF_VECTOR_RESULT_TYPE const resultTypes1Port[] {RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR, RF_VECTOR_POLAR, RF_VECTOR_VSWR, RF_VECTOR_RETURN_LOSS};
        for (auto const &resultType : resultTypes1Port) {
    
            double size = 5 * (((resultType == RF_VECTOR_VSWR) || (resultType == RF_VECTOR_RETURN_LOSS)) ? 1 : 2);
            
            std::string resultTypeStr;
            if (resultType == RF_VECTOR_CARTESIAN) resultTypeStr = "RF_VECTOR_CARTESIAN";
            else if (resultType == RF_VECTOR_LOG_POLAR) resultTypeStr = "RF_VECTOR_LOG_POLAR";
            else if (resultType == RF_VECTOR_POLAR) resultTypeStr = "RF_VECTOR_POLAR";
            else if (resultType == RF_VECTOR_VSWR) resultTypeStr = "RF_VECTOR_VSWR";
            else if (resultType == RF_VECTOR_RETURN_LOSS) resultTypeStr = "RF_VECTOR_RETURN_LOSS";
            
            if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 1port sizeM1D ----" << std::endl;
            FloatM1D dataM1D;
            VERBOSE(RF.Read1PortSwept(rfPin1, resultType, dataM1D, UTL_VOID));
            VERBOSE_CHECK_EQUAL(size, dataM1D.GetSize());
            
            if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 1port sizeM2D ----" << std::endl;
            FloatM2D dataM2D;
            VERBOSE(RF.Read1PortSwept(rfPins12, resultType, dataM2D, UTL_VOID));
            VERBOSE_CHECK_EQUAL(size*2, dataM2D.GetSize());
            
            for (auto const &dataMode : dataModes) 
            {
                
                if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 1port dataMode sizeM1D ----" << std::endl;
                FloatM1D dataM1D;
                VERBOSE(RF.Read1PortSwept(rfPin1, resultType, dataMode, dataM1D, UTL_VOID));
                VERBOSE_CHECK_EQUAL(size, dataM1D.GetSize());
            
                if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 1port dataMode sizeM2D ----" << std::endl;
                FloatM2D dataM2D;
                VERBOSE(RF.Read1PortSwept(rfPins12, resultType, dataMode, dataM2D, UTL_VOID));
                VERBOSE_CHECK_EQUAL(size*2, dataM2D.GetSize());
            }
        }
	

        VERBOSE(RF.DeleteSetup("SetupSwept"));
    
    
    
        // SetMeasure2PortSwept tests
        VERBOSE(RF.DefineSetup("SetupSwept", rfPins12, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
        VERBOSE(RF.ResolveSetup("SetupSwept"));
        VERBOSE(RF.SelectSetup("SetupSwept"));
        if (verboseLevel() >= 5)
        UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
    
        // Test the Set APIs, number of sweeps calculated, and sweep frequency list
        for (auto const &sweptTest : sweptTestData)
        {
            
            subTestHeader("SetMeasure2PortSwept " + header + " - " + sweptTest->subTestHeader);
    
            FloatS1D expFreqsS1D(sweptTest->numSweeps);
            for (int i = 0; i < sweptTest->numSweeps; i++)
                expFreqsS1D[i] = sweptTest->firstSweepFrequency + (i * sweptTest->stepFrequency);
    
            // No DUTGain or Wait
            if(user)
                VERBOSE(RF.SetMeasure2PortSweptUser(/*Pins=*/ rfPins1, rfPins2, /*Level=*/ sweptTest->level, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages));
            else
                VERBOSE(RF.SetMeasure2PortSwept(/*Pins=*/ rfPins1, rfPins2, /*Level=*/ sweptTest->level, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages));
            
            VERBOSE(RF.Prepare());
    
            FloatS1D measFreqsS1D(RF.GetSweptMeasureFrequencies());
            VERBOSE_CHECK(checkEqual( user ? sweptTest->numSweeps : sweptTest->numDefaultFreqs, measFreqsS1D.GetSize()));
            
            if(user)
                VERBOSE_CHECK(checkClose(expFreqsS1D, RF.GetSweptMeasureFrequencies(), FloatS1D(expFreqsS1D.GetSize(), tolerance)));
    
            // DUTGain
            if(user)
                VERBOSE(RF.SetMeasure2PortSweptUser(/*Pins=*/ rfPins1, rfPins2, /*Level=*/ sweptTest->level, /*DUTGain=*/ sweptTest->DUTGain, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages));
            else
                VERBOSE(RF.SetMeasure2PortSwept(/*Pins=*/ rfPins1, rfPins2, /*Level=*/ sweptTest->level, /*DUTGain=*/ sweptTest->DUTGain, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages));
            
            VERBOSE(RF.Prepare());
    
            measFreqsS1D = RF.GetSweptMeasureFrequencies();
            VERBOSE_CHECK(checkEqual( user ? sweptTest->numSweeps : sweptTest->numDefaultFreqs, measFreqsS1D.GetSize()));
            
            if(user)
                VERBOSE_CHECK(checkClose(expFreqsS1D, RF.GetSweptMeasureFrequencies(), FloatS1D(expFreqsS1D.GetSize(), tolerance)));
    
            // DUTGain and Wait
            if(user)
                VERBOSE(RF.SetMeasure2PortSweptUser(/*Pins=*/ rfPins1, rfPins2, /*Level=*/ sweptTest->level, /*DUTGain=*/ sweptTest->DUTGain, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages, /*Wait =*/sweptTest->wait));
            else
                VERBOSE(RF.SetMeasure2PortSwept(/*Pins=*/ rfPins1, rfPins2, /*Level=*/ sweptTest->level, /*DUTGain=*/ sweptTest->DUTGain, /*StartFrequency=*/ sweptTest->startFrequency, /*StopFrequency=*/ sweptTest->stopFrequency, /*StepFrequency=*/ sweptTest->stepFrequency, /*Averages=*/ sweptTest->averages, /*Wait =*/sweptTest->wait));
            
            VERBOSE(RF.Prepare());
    
            VERBOSE_CHECK_CLOSE(rfPin1, sweptTest->wait, RF.GetMeasureVectorWait(rfPin1), tolerance);
            VERBOSE_CHECK_CLOSE(rfPin2, sweptTest->wait, RF.GetMeasureVectorWait(rfPin2), tolerance);
            VERBOSE_CHECK_CLOSE(rfPins1, sweptTest->wait, RF.GetMeasureVectorWait(rfPins1), tolerance);
            VERBOSE_CHECK_CLOSE(rfPins2, sweptTest->wait, RF.GetMeasureVectorWait(rfPins2), tolerance);
    
            measFreqsS1D = RF.GetSweptMeasureFrequencies(); 
            VERBOSE_CHECK(checkEqual( user ? sweptTest->numSweeps : sweptTest->numDefaultFreqs, measFreqsS1D.GetSize()));
            
            if(user)
                VERBOSE_CHECK(checkClose(expFreqsS1D, measFreqsS1D, FloatS1D(expFreqsS1D.GetSize(), tolerance)));
        }
    
    
      //  VERBOSE(RF.DeleteSetup("SetupSwept"));
    
        // Test Read and Wait APIs
        subTestHeader("Read2PortSwept " + header + "+Wait");
        VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, rfPins2, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
        VERBOSE(RF.ResolveSetup("SetupSwept"));
        VERBOSE(RF.SelectSetup("SetupSwept"));
        if (verboseLevel() >= 5)
            UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
        
        if(user)
            VERBOSE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, -10.0, 6.0, 2.4e9, 2.8e9, 1e8, 4, 1e-6));  // 5 sweeps
        else
            VERBOSE(RF.SetMeasure2PortSwept(rfPins1, rfPins2, -10.0, 6.0, 2.4e9, 2.8e9, 1e8, 4, 1e-6));  // 5 sweeps
        
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartMeasure(rfPins1));
        VERBOSE(RF.Wait(rfPin1));
        VERBOSE(RF.Wait(rfPin2));
        VERBOSE(RF.Wait(rfPins12));
        
        RF_VECTOR_RESULT_TYPE const resultTypes2Port[] {RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR, RF_VECTOR_POLAR};
        double size = 5 * 8;

        for (auto const &resultType : resultTypes2Port) 
        {

            std::string resultTypeStr;
            if (resultType == RF_VECTOR_CARTESIAN) resultTypeStr = "RF_VECTOR_CARTESIAN";
            else if (resultType == RF_VECTOR_LOG_POLAR) resultTypeStr = "RF_VECTOR_LOG_POLAR";
            else if (resultType == RF_VECTOR_POLAR) resultTypeStr = "RF_VECTOR_POLAR";
            
            if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 2port sizeM1D ----" << std::endl;
            FloatM1D dataM1D;
            VERBOSE(RF.Read2PortSwept(rfPin1, rfPin2, resultType, dataM1D, UTL_VOID));
            VERBOSE_CHECK_EQUAL(size, dataM1D.GetSize());

            if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 2port sizeM2D ----" << std::endl;
            FloatM2D dataM2D;
             VERBOSE(RF.Read2PortSwept(rfPins1, rfPins2, resultType, dataM2D, UTL_VOID));
            VERBOSE_CHECK_EQUAL(size, dataM2D.GetSize());

            for (auto const &dataMode : dataModes) 
            {

                if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 2port dataMode sizeM1D ----" << std::endl;
                FloatM1D dataM1D;
                VERBOSE(RF.Read2PortSwept(rfPin1 , rfPin2 , resultType, dataMode, dataM1D, UTL_VOID));
                VERBOSE_CHECK_EQUAL(size, dataM1D.GetSize());
                
                if(verboseLevel() >= 3) std::cout << "            ---- " << resultTypeStr << " 2port dataMode sizeM2D ----" << std::endl;
                FloatM2D dataM2D;
                VERBOSE(RF.Read2PortSwept(rfPins1, rfPins2, resultType, dataMode, dataM2D, UTL_VOID));
                VERBOSE_CHECK_EQUAL(size, dataM2D.GetSize());

            }
        }
        
        VERBOSE(RF.DeleteSetup("SetupSwept"));

    }
    
    // Test reading cal factors.  On simulator can only check size of returned array.
	subTestHeader("ReadCalFactors1PortSwept");
	
    VERBOSE(RF.DefineSetup("SetupSwept", rfPins12, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("SetupSwept"));
    VERBOSE(RF.SelectSetup("SetupSwept"));
    VERBOSE(RF.SetMeasure1PortSweptUser(rfPins12, -10.0, 2.4e9, 2.8e9, 1e8, 4));
	
	// data empty
	FloatM1D dataM1D = UTL_VOID;
    VERBOSE(RF.ReadCalFactors1PortSwept(rfPin1, 2.4e9, dataM1D));
    VERBOSE_CHECK(checkEqual(6, dataM1D.GetSize()));
    
    //no frequency version returns array of [freq1, calfactor1, ..., calfactor6, freq2, calfactor1, ..., calfactor6, last freq, calfactor1,...,calfactor6]
    FloatM1D dataM1D2 = UTL_VOID;
    VERBOSE(RF.ReadCalFactors1PortSwept(rfPin1, dataM1D2));
    VERBOSE_CHECK(checkEqual(7 * 5, dataM1D2.GetSize()));

    //see that result array has lined up frequency / calfactor pairs
    VERBOSE_CHECK(checkEqual(FloatM(2.4e9), dataM1D2[0]));
    VERBOSE_CHECK(checkEqual(FloatM(2.5e9), dataM1D2[7]));
    
    VERBOSE(RF.DeleteSetup("SetupSwept"));

	// Test reading cal factors.  On simulator can only check size of returned array.
	subTestHeader("ReadCalFactors2PortSwept");
	
	VERBOSE(RF.DefineSetup("SetupSwept", rfPins1, rfPins2, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR));
    VERBOSE(RF.ResolveSetup("SetupSwept"));
    VERBOSE(RF.SelectSetup("SetupSwept"));
	VERBOSE(RF.SetMeasure2PortSweptUser(rfPins1, rfPins2, -10.0, 6.0, 2.4e9, 2.8e9, 1e8, 4, 1e-6)); 
	// data empty
	FloatM1D dataM1D3 = UTL_VOID;
	VERBOSE(RF.ReadCalFactors2PortSwept(rfPin1, rfPin2, 2.4e9, dataM1D3));
	VERBOSE_CHECK(checkEqual(24, dataM1D3.GetSize()));
	    
    	//no frequency version returns array of [freq1, calfactor1, ..., calfactor24, freq2, calfactor1, ..., calfactor24, last freq, calfactor1,...,calfactor24]
	FloatM1D dataM1D4 = UTL_VOID;
    VERBOSE(RF.ReadCalFactors2PortSwept(rfPin1, rfPin2, dataM1D4));
	VERBOSE_CHECK(checkEqual(25 * 5 , dataM1D4.GetSize()));
	
	//see that result array has lined up frequency / calfactor pairs
	VERBOSE_CHECK(checkEqual(FloatM(2.4e9), dataM1D4[0]));
	VERBOSE_CHECK(checkEqual(FloatM(2.5e9), dataM1D4[25]));

    VERBOSE(RF.DeleteSetup("SetupSwept"));

	// deconstruct the sewptTestData list
	for (list<SweptTest*>::const_iterator it=sweptTestData.begin(); it != sweptTestData.end(); ++it)
	{
	    delete *it;
	}
	sweptTestData.clear();
    
}
#endif // #ifdef TEST_MEASURE_SWEPT

#ifdef TEST_MEASURE_8GHZ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Measure 8GHZ with 6GHZ generator
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Measure8GHz)
{
    PrintTestName();
    if (is6GHzGen) {

      BoolM1D bm1d;
      FloatM1D fm1d;
      VERBOSE(RF.DefineSetup("SetupMeasure_8GHZ", rfPins1234, RF_MEASURE));
      VERBOSE(RF.ResolveSetup("SetupMeasure_8GHZ"));
      VERBOSE(RF.SelectSetup("SetupMeasure_8GHZ"));
      if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

      double freq = 8e9;
        
      subTestHeader("RF.SetMeasure() - Measure Mode");
      NEGATIVE(RF.SetMeasure(rfPins1234, (RF_MEASURE_MODE)100, -20.0, freq, 30.0e3));

      subTestHeader("RF.SetMeasure() - Level");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -200.0, freq, 30.0e3));
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR,   40.0, freq, 30.0e3));

      subTestHeader("RF.SetMeasure() - Resolution Bandwidth");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq,     0-1));
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 100e3+1));
    
      FloatM1D bandM1D(rfPins1234.GetNumPins(), 0);
      bandM1D.SetValue(0, 1e3);
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, FloatM1D(rfPins1234.GetNumPins(), -20.0), FloatM1D(rfPins1234.GetNumPins(), freq), bandM1D));

      subTestHeader("RF.SetMeasure() - Averages");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 30.0e3,     0, RF_AVERAGE_POWER));
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 30.0e3, 65537, RF_AVERAGE_POWER));
      subTestHeader("RF.SetMeasure() - Average Mode");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 30.0e3, 4, (RF_AVERAGE_MODE)100));

      subTestHeader("RF.SetMeasureUser() - Measure Mode");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, (RF_MEASURE_MODE)100, -10, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - Level");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -175.0, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR,   24.0, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - NH version API");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, freq, 1.0e3, RF_FILTER_LOW_PASS, 1e9, RF_THRU_GAIN, 5, 5));

      subTestHeader("RF.SetMeasureUser() - LO Offset");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -5e9, RF_FILTER_LOW_PASS, 1e9, 400e6));
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq,  5e9, RF_FILTER_LOW_PASS, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - Filter Type");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, (RF_FILTER_TYPE)100, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - Filter Frequency");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, RF_FILTER_LOW_PASS, -1, 400e6));

      subTestHeader("RF.SetMeasureUser() - Occupied Bandwidth");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, -1));
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, 2e9));
    
      //Test failure cases with overrange frequency
      freq = 8.1e9;
    
      subTestHeader("RF.SetMeasure() - Measure Mode");
      NEGATIVE(RF.SetMeasure(rfPins1234, (RF_MEASURE_MODE)100, -20.0, freq, 30.0e3));

      subTestHeader("RF.SetMeasure() - Level");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -200.0, freq, 30.0e3));
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR,   40.0, freq, 30.0e3));

      subTestHeader("RF.SetMeasure() - Resolution Bandwidth");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq,     0-1));
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 100e3+1));
    
      bandM1D.SetValue(0, 1e3);
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, FloatM1D(rfPins1234.GetNumPins(), -20.0), FloatM1D(rfPins1234.GetNumPins(), freq), bandM1D));

      subTestHeader("RF.SetMeasure() - Averages");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 30.0e3,     0, RF_AVERAGE_POWER));
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 30.0e3, 65537, RF_AVERAGE_POWER));
      subTestHeader("RF.SetMeasure() - Average Mode");
      NEGATIVE(RF.SetMeasure(rfPins1234, RF_SCALAR, -20.0, freq, 30.0e3, 4, (RF_AVERAGE_MODE)100));

      subTestHeader("RF.SetMeasureUser() - Measure Mode");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, (RF_MEASURE_MODE)100, -10, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - Level");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -175.0, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR,   24.0, freq, -1.1e6, RF_FILTER_LOW_PASS, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - NH version API");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, freq, 1.0e3, RF_FILTER_LOW_PASS, 1e9, RF_THRU_GAIN, 5, 5));

      subTestHeader("RF.SetMeasureUser() - LO Offset");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -5e9, RF_FILTER_LOW_PASS, 1e9, 400e6));
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq,  5e9, RF_FILTER_LOW_PASS, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - Filter Type");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, (RF_FILTER_TYPE)100, 1e9, 400e6));

      subTestHeader("RF.SetMeasureUser() - Filter Frequency");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, RF_FILTER_LOW_PASS, -1, 400e6));

      subTestHeader("RF.SetMeasureUser() - Occupied Bandwidth");
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, -1));
      NEGATIVE(RF.SetMeasureUser(rfPins1234, RF_SCALAR, -10,  freq, -1.1e6, 2e9));

      NEGATIVE(RF.DeleteSetup("SetupMeasure_8GHZ"));
    }
}
#endif 

#ifdef TEST_NOISE_MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Noise Measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(NoiseMeasure)
{
    PrintTestName();
    FloatS srcNoise = 8e9;
    if (is6GHzGen)
        srcNoise = 5e9;

    VERBOSE(RF.DefineSetup("SetupNoiseMeasure", rfPins12, RF_SOURCE_NOISE));
    VERBOSE(RF.DefineSetup("SetupNoiseMeasure", rfPins34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupNoiseMeasure"));
    VERBOSE(RF.SelectSetup("SetupNoiseMeasure"));
    if (verboseLevel() >= 5)
			UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    {
        subTestHeader("SetMeasureNoiseTermination - Test1");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, srcNoise, rfPins12, 0.5, 1));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK(checkClose(rfPins34, 0.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34, srcNoise, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,             3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);

        //TODO Not sure how to handle this
        //VERBOSE_CHECK_EQUAL(rfPins34,              25600, RF.GetMeasureSamples(rfPins34));
        //VERBOSE_CHECK_EQUAL(rfPins34,                  1, RF.GetMeasureAverages(rfPins34));

        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));
        FloatM2D MsrNoise(rfPins34.GetNumPins(), 3), MsrSimData(rfPins34.GetNumPins(), 3);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }

    {
        subTestHeader("SetMeasureNoiseTermination - Test2");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, 6e9, rfPins12, 1.5, 5));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK(checkClose(rfPins34, 1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34, 6e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,            3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);

        //TODO Not sure how to handle this
        //VERBOSE_CHECK_EQUAL(rfPins34,              25600, RF.GetMeasureSamples(rfPins34));
        //VERBOSE_CHECK_EQUAL(rfPins34,                  5, RF.GetMeasureAverages(rfPins34));
        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));
        FloatM2D MsrNoise(rfPins34.GetNumPins(), 3), MsrSimData(rfPins34.GetNumPins(), 3);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }
    
    {
        subTestHeader("SetMeasureNoiseTermination - LOMode");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, 6e9, rfPins12, 1.5, 5, RF_HIGH_SIDE_LO));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK(checkClose(rfPins34,           1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,           6e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,              3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        
        //check Measure LO Offset
        VERBOSE_CHECK_CLOSE(rfPins34,              5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        
        
        //switch to Low Side LO, LO Offset should be opposite       
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, 6e9, rfPins12, 1.5, 5, RF_LOW_SIDE_LO));
        VERBOSE(RF.Prepare());

        VERBOSE_CHECK_CLOSE(rfPins34,            -5.0e6,  RF.GetMeasureLOOffset(rfPins34), 1);

  
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }
    
    {
        subTestHeader("SetMeasureNoiseTermination - NoiseMode");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        
        //Noise Mode 1 - Default for Noise
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, 6e9, rfPins12, 1.5, 5, RF_HIGH_SIDE_LO, RF_NOISE_BW_1));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                 1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,                 6e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                     50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,       RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,     isWDSP ? 25e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,   isWDSP ? 3.2e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,   isWDSP ? 5.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,  (isWDSP ? 640 : 640)* 5, RF.GetMeasureSamples(rfPins34));

         //Noise Mode 2
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, 6e9, rfPins12, 1.5, 5, RF_HIGH_SIDE_LO, RF_NOISE_BW_2));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                  1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,                  6e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                      50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,        RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,      isWDSP ? 50e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,    isWDSP ? 6.4e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,   isWDSP ? 30.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,  (isWDSP ? 1280 : 640)* 5, RF.GetMeasureSamples(rfPins34));
        
        //Noise Mode 3
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, 6e9, rfPins12, 1.5, 5, RF_HIGH_SIDE_LO, RF_NOISE_BW_3));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                  1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,                  6e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                      50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,        RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,      isWDSP ? 50e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,   isWDSP ? 12.8e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,   isWDSP ? 30.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,  (isWDSP ? 2560 : 640)* 5, RF.GetMeasureSamples(rfPins34));
        
        //Noise Mode 4
        VERBOSE(RF.SetMeasureNoiseTermination(rfPins34, 6e9, rfPins12, 1.5, 5, RF_HIGH_SIDE_LO, RF_NOISE_BW_4));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                 1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,                 6e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                     50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,       RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,     isWDSP ? 50e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,  isWDSP ? 25.6e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,  isWDSP ? 30.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, (isWDSP ? 5120 : 640)* 5, RF.GetMeasureSamples(rfPins34));
 
    }
    
    {
        subTestHeader("SetMeasureNoiseYFactor - Test1");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Freqyency */ 2.4e9, /* SrcPins */ rfPins12, /* Averages */ 1));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,             3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);

        VERBOSE_CHECK_EQUAL(rfPins34,              640, RF.GetMeasureSamples(rfPins34));
        VERBOSE_CHECK_EQUAL(rfPins34,                  1, RF.GetMeasureAverages(rfPins34));
        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));
        FloatM2D MsrNoise(rfPins34.GetNumPins(), 3), MsrSimData(rfPins34.GetNumPins(), 3);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }

    {
        subTestHeader("SetMeasureNoiseYFactor - Test2");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Freqyency */ 2.4e9, /* SrcFreqyency */ 1.2e9, /* SrcPins */ rfPins12, /* Averages */ 2));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,             3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);

        VERBOSE_CHECK_EQUAL(rfPins34,             640 * 2, RF.GetMeasureSamples(rfPins34));  //Noise Samples = Samples * NumAverages
        VERBOSE_CHECK_EQUAL(rfPins34,                  1, RF.GetMeasureAverages(rfPins34));
        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));
        FloatM2D MsrNoise(rfPins34.GetNumPins(), 3), MsrSimData(rfPins34.GetNumPins(), 3);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }

    {
        subTestHeader("SetMeasureNoiseYFactor - Test3");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Freqyency */ 2.4e9, /* SrcPins */ rfPins12, /* DUTGain */ 1.0, /* Averages */ 3));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,             3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);

        VERBOSE_CHECK_EQUAL(rfPins34,              640*3, RF.GetMeasureSamples(rfPins34));  //Noise Samples = samples * Num Averages
        VERBOSE_CHECK_EQUAL(rfPins34,                  1, RF.GetMeasureAverages(rfPins34));

        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));
        FloatM2D MsrNoise(rfPins34.GetNumPins(), 3), MsrSimData(rfPins34.GetNumPins(), 3);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }

    {
        subTestHeader("SetMeasureNoiseYFactor - Test4");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Freqyency */ 2.4e9, /* SrcFreqyency */ 1.2e9, /* SrcPins */ rfPins12, /* DUTGain */ 1.0, /* Averages */ 8));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,             3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);

        VERBOSE_CHECK_EQUAL(rfPins34,              640 * 8, RF.GetMeasureSamples(rfPins34));//Noise Samples = Samples * NumAverages
        VERBOSE_CHECK_EQUAL(rfPins34,                  1, RF.GetMeasureAverages(rfPins34));

        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));
        FloatM2D MsrNoise(rfPins34.GetNumPins(), 3), MsrSimData(rfPins34.GetNumPins(), 3);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }
    
    {
        subTestHeader("SetMeasureNoiseYFactor - LOMode");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Frequency */ 2.4e9, /* SrcFrequency */ 1.2e9, /* SrcPins */ rfPins12, 
                                           /* DUTGain */ 1.5, /* Averages */ 8, /* LOMode */ RF_HIGH_SIDE_LO));
        VERBOSE(RF.Prepare());
        VERBOSE_CHECK(checkClose(rfPins34,           1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,         1.2e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,               50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,               25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,              3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        
        //check Measure LO Offset
        VERBOSE_CHECK_CLOSE(rfPins34,             5.0e6,  RF.GetMeasureLOOffset(rfPins34), 1);
        
        
        //switch to Low Side LO, LO Offset should be inverse       
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Frequency */ 2.4e9, /* SrcFrequency */ 1.2e9, /* SrcPins */ rfPins12, 
                                           /* DUTGain */ 1.5, /* Averages */ 8, /* LOMode */RF_LOW_SIDE_LO));
        VERBOSE(RF.Prepare());

        VERBOSE_CHECK_CLOSE(rfPins34,            -5.0e6,  RF.GetMeasureLOOffset(rfPins34), 1);

  
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    }
    
    {
        subTestHeader("SetMeasureNoiseYFactor - NoiseMode");
        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        
        //Noise Mode 1 - Default for Noise
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Frequency */ 2.4e9, /* SrcFrequency */ 1.2e9, /* SrcPins */ rfPins12, 
                                           /* DUTGain */ 1.5, /* Averages */ 8, /* LOMode */RF_HIGH_SIDE_LO, /* NoiseMode */ RF_NOISE_BW_1));
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,              1.2e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                    50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,      RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,    isWDSP ? 25e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,  isWDSP ? 3.2e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,  isWDSP ? 5.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, (isWDSP ? 640 : 640)* 8, RF.GetMeasureSamples(rfPins34)); //total samples = requested samples * num averages

         //Noise Mode 2
         VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Frequency */ 2.4e9, /* SrcFrequency */ 1.2e9, /* SrcPins */ rfPins12, 
                                           /* DUTGain */ 1.5, /* Averages */ 4, /* LOMode */RF_HIGH_SIDE_LO, /* NoiseMode */ RF_NOISE_BW_2));
  
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                 1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,               1.2e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                     50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,       RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,     isWDSP ? 50e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,   isWDSP ? 6.4e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,  isWDSP ? 30.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, (isWDSP ? 1280 : 640)* 4, RF.GetMeasureSamples(rfPins34)); //total samples = requested samples * num averages
        
        //Noise Mode 3
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Frequency */ 2.4e9, /* SrcFrequency */ 1.2e9, /* SrcPins */ rfPins12, 
                                           /* DUTGain */ 1.5, /* Averages */ 1, /* LOMode */RF_HIGH_SIDE_LO, /* NoiseMode */ RF_NOISE_BW_3));
  
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,              1.2e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                    50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,      RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,    isWDSP ? 50e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34, isWDSP ? 12.8e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34, isWDSP ? 30.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, (isWDSP ? 2560 : 640)*1, RF.GetMeasureSamples(rfPins34));
        
        //Noise Mode 4
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Frequency */ 2.4e9, /* SrcFrequency */ 1.2e9, /* SrcPins */ rfPins12, 
                                           /* DUTGain */ 1.5, /* Averages */ 8, /* LOMode */RF_HIGH_SIDE_LO, /* NoiseMode */ RF_NOISE_BW_4));
  
        VERBOSE(RF.Prepare());
        
        VERBOSE_CHECK(checkClose(rfPins34,                 1.5, RF.GetMeasureNoiseDUTGain(rfPins34), 1e-15));
        VERBOSE_CHECK(checkClose(rfPins34,               1.2e9, RF.GetMeasureNoiseSourceFrequency(rfPins34), 1e-15));
        VERBOSE_CHECK_CLOSE(rfPins34,                     50e6, RF.GetMeasureDiplexerFrequency(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34,       RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPins34));
        VERBOSE_CHECK_CLOSE(rfPins34,     isWDSP ? 50e6 : 25e6, RF.GetMeasureFilterFrequency(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,  isWDSP ? 25.6e6 : 3.2e6, RF.GetMeasureSampleRate(rfPins34), 1);
        VERBOSE_CHECK_CLOSE(rfPins34,  isWDSP ? 30.0e6 : 5.0e6, RF.GetMeasureLOOffset(rfPins34), 1);
        VERBOSE_CHECK_EQUAL(rfPins34, (isWDSP ? 5120 : 640)* 8, RF.GetMeasureSamples(rfPins34)); //total samples = requested samples * num averages
    }
    
    VERBOSE(RF.DeleteSetup("SetupNoiseMeasure"));

    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
    {
        subTestHeader("RF.SetMeasureNoiseYFactor - ReadNoise(PinM)");
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T5", rfPin1, RF_SOURCE_NOISE));
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T5", rfPin2, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("SetupNoiseMeasure_T5"));
        VERBOSE(RF.SelectSetup("SetupNoiseMeasure_T5"));

        //Single pin
        VERBOSE(RF.SetSourceNoise (rfPin1, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPin1, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPin2, /* Freqyency */ 2.4e9, /* SrcFreqyency */ 1.2e9, /* SrcPins */ rfPin1, /* DUTGain */ 1.0, /* Averages */ 8));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartMeasure(rfPin2));
        VERBOSE(RF.Wait(rfPin2));

        FloatM1D MsrNoise1D, MsrSimData1D;
        VERBOSE(RF.ReadNoise(rfPin2, MsrNoise1D, UTL_VOID));
        VERBOSE_CHECK(checkEqual(3,MsrNoise1D.GetSize()));

        MsrNoise1D.Resize(3);
        MsrSimData1D.Resize(3);
        VERBOSE(RF.ReadNoise(rfPin2, MsrNoise1D, UTL_VOID));
        VERBOSE_CHECK(checkEqual(3,MsrNoise1D.GetSize()));

        MsrNoise1D.Resize( 5);
        MsrSimData1D.Resize( 5);
        VERBOSE(RF.ReadNoise(rfPin2, MsrNoise1D, UTL_VOID));
        VERBOSE_CHECK(checkEqual(5,MsrNoise1D.GetSize()));

        MsrNoise1D.Resize( 6);
        MsrSimData1D.Resize(6);
        VERBOSE(RF.ReadNoise(rfPin2, MsrNoise1D, MsrSimData1D));
        VERBOSE_CHECK(checkEqual(6,MsrNoise1D.GetSize()));

        VERBOSE(RF.SetNoiseSource (rfPin1, RF_NOISE_OFF));
        VERBOSE(RF.DeleteSetup("SetupNoiseMeasure_T5"));

        subTestHeader("RF.SetMeasureNoiseYFactor - ReadNoise(PinML)");
        //Multi pin
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T6", rfPins12, RF_SOURCE_NOISE));
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T6", rfPins34, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("SetupNoiseMeasure_T6"));
        VERBOSE(RF.SelectSetup("SetupNoiseMeasure_T6"));

        VERBOSE(RF.SetSourceNoise (rfPins12, srcNoise));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Freqyency */ 2.4e9, /* SrcFreqyency */ 1.2e9, /* SrcPins */ rfPins12, /* DUTGain */ 1.0, /* Averages */ 8));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));

        FloatM2D MsrNoise, MsrSimData;
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, UTL_VOID /* MsrSimData */));
        VERBOSE_CHECK(checkEqual(3,MsrNoise.GetSize()/rfPins34.GetNumPins()));

        MsrNoise.Resize(rfPins34.GetNumPins(), 3);
        MsrSimData.Resize(rfPins34.GetNumPins(), 3);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE_CHECK(checkEqual(3,MsrNoise.GetSize()/rfPins34.GetNumPins()));

        MsrNoise.Resize(rfPins34.GetNumPins(), 5);
        MsrSimData.Resize(rfPins34.GetNumPins(), 5);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE_CHECK(checkEqual(5,MsrNoise.GetSize()/rfPins34.GetNumPins()));

        MsrNoise.Resize(rfPins34.GetNumPins(), 6);
        MsrSimData.Resize(rfPins34.GetNumPins(), 6);
        VERBOSE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));
        VERBOSE_CHECK(checkEqual(6,MsrNoise.GetSize()/rfPins34.GetNumPins()));

        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
        VERBOSE(RF.DeleteSetup("SetupNoiseMeasure_T6"));
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Noise Measure Negative testing
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(NoiseMeasureNegative)
{
    PrintTestName();
    double freq = 8e9;
    if (is6GHzGen)
        freq = 5e9;

    VERBOSE(RF.DefineSetup("SetupNoiseMeasureNegative", rfPins12, RF_SOURCE_NOISE));
    VERBOSE(RF.DefineSetup("SetupNoiseMeasureNegative", rfPins34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupNoiseMeasureNegative"));
    VERBOSE(RF.SelectSetup("SetupNoiseMeasureNegative"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    subTestHeader("RF.SetMeasureNoiseTermination() - Frequency(< Min)");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, 8e6, rfPins34, 0.5, 1));

    subTestHeader("RF.SetMeasureNoiseTermination() - Frequency(> Max)");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, 12e9, rfPins34, 0.5, 1));

    subTestHeader("RF.SetMeasureNoiseTermination() - DUTGain(+ve)");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, freq, rfPins34, 7e9, 1));

    subTestHeader("RF.SetMeasureNoiseTermination() - DUTGain(-ve)");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, freq, rfPins34, -7e9, 1));

    subTestHeader("RF.SetMeasureNoiseTermination() - Averages(< 1)");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, freq, rfPins34, 0.5, 0));

    subTestHeader("RF.SetMeasureNoiseTermination() - Averages(> 65536)");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, freq, rfPins34, 0.5, 65537));
     
    subTestHeader("RF.SetMeasureNoiseTermination() - Invalid LO Mode");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, freq, rfPins34, 0.5, 1, (RFLOModeS)3));
    
    subTestHeader("RF.SetMeasureNoiseTermination() - Invalid Noise Mode");
    NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, freq, rfPins34, 0.5, 1, RF_LOW_SIDE_LO, (RFNOISEModeS)6));
    
    subTestHeader("RF.SetMeasureNoiseTermination() - DUTSparameters");
    {
        FloatM1D Frequency(rfPins12.GetNumPins(), freq);
        FloatM1D DUTGain(rfPins12.GetNumPins(), 0.5);
        FloatM2D DUTSparameters(rfPins12.GetNumPins(), 4, 0.0);
        NEGATIVE(RF.SetMeasureNoiseTermination(rfPins12, Frequency, rfPins34, DUTGain, DUTSparameters, 1));
    }

    subTestHeader("RF.SetMeasureNoiseYFactor() - Frequency(< Min)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 8e6, rfPins34, 1));

    subTestHeader("RF.SetMeasureNoiseYFactor() - Frequency(> Max)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 12e9, rfPins34, 1));

    subTestHeader("RF.SetMeasureNoiseYFactor() - SrcFrequency(< Min)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 8e6, rfPins34, 1));

    subTestHeader("RF.SetMeasureNoiseYFactor() - SrcFrequency(> Max)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 12e9, rfPins34, 1));

    subTestHeader("RF.SetMeasureNoiseYFactor() - DUTGain(+ve)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 2.4e9, rfPins34, 7e9, 1));

    subTestHeader("RF.SetMeasureNoiseYFactor() - DUTGain(-ve)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 2.4e9, rfPins34, -7e9, 1));

    subTestHeader("RF.SetMeasureNoiseYFactor() - Averages(< 1)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 2.4e9, rfPins34, 1.0, 0));

    subTestHeader("RF.SetMeasureNoiseYFactor() - Averages(> 65536)");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 2.4e9, rfPins34, 1.0, 65537));
   
    subTestHeader("RF.SetMeasureNoiseYFactor() - Invalid LO Mode");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 2.4e9, rfPins34, 1.0, 1, (RFLOModeS)3));
    
    subTestHeader("RF.SetMeasureNoiseYFactor() - Invalid Noise Mode");
    NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, 1.2e9, 2.4e9, rfPins34, 1.0, 1, RF_HIGH_SIDE_LO, (RFNOISEModeS)5));
    
    subTestHeader("RF.SetMeasureNoiseYFactor() - DUTSparameters");
    {
        FloatM1D Frequency(rfPins12.GetNumPins(), freq);
        FloatM1D DUTGain(rfPins12.GetNumPins(), 0.5);
        FloatM2D DUTSparameters(rfPins12.GetNumPins(), 4, 0.0);
        NEGATIVE(RF.SetMeasureNoiseYFactor(rfPins12, Frequency, Frequency, rfPins34, DUTGain, DUTSparameters, 1));
    }

    VERBOSE(RF.DeleteSetup("SetupNoiseMeasureNegative"));

    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
    {
        subTestHeader("RF.SetMeasureNoiseYFactor - ReadNoise(PinM)");
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T5", rfPin1, RF_SOURCE_NOISE));
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T5", rfPin2, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("SetupNoiseMeasure_T5"));
        VERBOSE(RF.SelectSetup("SetupNoiseMeasure_T5"));

        //Single pin
        VERBOSE(RF.SetSourceNoise (rfPin1, freq));
        VERBOSE(RF.SetNoiseSource (rfPin1, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPin2, /* Freqyency */ 2.4e9, /* SrcFreqyency */ 1.2e9, /* SrcPins */ rfPin1, /* DUTGain */ 1.0, /* Averages */ 8));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartMeasure(rfPin2));
        VERBOSE(RF.Wait(rfPin2));

        FloatM1D MsrNoise1D, MsrSimData1D;

        MsrNoise1D.Resize(1);
        MsrSimData1D.Resize(1);
        NEGATIVE(RF.ReadNoise(rfPin2, MsrNoise1D, UTL_VOID));

        MsrNoise1D.Resize( 2);
        MsrSimData1D.Resize( 2);
        NEGATIVE(RF.ReadNoise(rfPin2, MsrNoise1D, UTL_VOID));

        MsrNoise1D.Resize(4);
        MsrSimData1D.Resize(4);
        NEGATIVE(RF.ReadNoise(rfPin2, MsrNoise1D, MsrSimData1D));

        VERBOSE(RF.SetNoiseSource (rfPin1, RF_NOISE_OFF));
        VERBOSE(RF.DeleteSetup("SetupNoiseMeasure_T5"));

        subTestHeader("RF.SetMeasureNoiseYFactor - ReadNoise(PinML)");
        //Multi pin
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T6", rfPins12, RF_SOURCE_NOISE));
        VERBOSE(RF.DefineSetup("SetupNoiseMeasure_T6", rfPins34, RF_MEASURE));
        VERBOSE(RF.ResolveSetup("SetupNoiseMeasure_T6"));
        VERBOSE(RF.SelectSetup("SetupNoiseMeasure_T6"));

        VERBOSE(RF.SetSourceNoise (rfPins12, freq));
        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
        VERBOSE(RF.SetMeasureNoiseYFactor (/* Pins */ rfPins34, /* Freqyency */ 2.4e9, /* SrcFreqyency */ 1.2e9, /* SrcPins */ rfPins12, /* DUTGain */ 1.0, /* Averages */ 8));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartMeasure(rfPins34));
        VERBOSE(RF.Wait(rfPins34));

        FloatM2D MsrNoise, MsrSimData;
        MsrNoise.Resize(rfPins34.GetNumPins(), 1);
        MsrSimData.Resize(rfPins34.GetNumPins(), 1);
        NEGATIVE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));

        MsrNoise.Resize(rfPins34.GetNumPins(), 2);
        MsrSimData.Resize(rfPins34.GetNumPins(), 2);
        NEGATIVE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));

        MsrNoise.Resize(rfPins34.GetNumPins(), 4);
        MsrSimData.Resize(rfPins34.GetNumPins(), 4);
        NEGATIVE(RF.ReadNoise(rfPins34, MsrNoise, MsrSimData));

        VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
        VERBOSE(RF.DeleteSetup("SetupNoiseMeasure_T6"));
    }
}
#endif // TEST_NOISE_MEASURE

#ifdef TEST_NOISE_SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Noise Source testing
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(NoiseSource)
{
    PrintTestName();

    VERBOSE(RF.DefineSetup("SetupNoiseSource", rfPins12, RF_SOURCE_NOISE));
    VERBOSE(RF.ResolveSetup("SetupNoiseSource"));
    VERBOSE(RF.SelectSetup("SetupNoiseSource"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    subTestHeader("NoiseSource - PinM");
    VERBOSE(RF.SetSourceNoise (rfPins1, 1e9));
    VERBOSE(RF.SetNoiseSource (rfPins1, RF_NOISE_ON));
    VERBOSE_CHECK_CLOSE(rfPins1, 1e9, RF.GetSourceNoiseFrequency(rfPins1), 1);
    VERBOSE_CHECK_EQUAL(rfPins1, RF_NOISE_ON, RF.GetNoiseSource(rfPins1));
    VERBOSE_CHECK_EQUAL(rfPins1, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPins1));
    VERBOSE(RF.SetNoiseSource (rfPins1, RF_NOISE_OFF));
    VERBOSE_CHECK_EQUAL(rfPins1, RF_NOISE_OFF, RF.GetNoiseSource(rfPins1));
    VERBOSE_CHECK_EQUAL(rfPins1, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPins1));

    subTestHeader("NoiseSource - PinML");
    VERBOSE(RF.SetSourceNoise (rfPins12, 1.1e9));
    VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_ON));
    VERBOSE_CHECK_CLOSE(rfPins12, 1.1e9, RF.GetSourceNoiseFrequency(rfPins12), 1);
    VERBOSE_CHECK_EQUAL(rfPins12, RF_NOISE_ON, RF.GetNoiseSource(rfPins12));
    VERBOSE_CHECK_EQUAL(rfPins12, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPins12));
    VERBOSE(RF.SetNoiseSource (rfPins12, RF_NOISE_OFF));
    VERBOSE_CHECK_EQUAL(rfPins12, RF_NOISE_OFF, RF.GetNoiseSource(rfPins12));
    VERBOSE_CHECK_EQUAL(rfPins12, CONNECT_ON, RF.GetSourceNoiseConnectState(rfPins12));

    VERBOSE(RF.DeleteSetup("SetupNoiseSource"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Noise Source Negative testing
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(NoiseSourceNegative)
{
    PrintTestName();

    VERBOSE(RF.DefineSetup("SetupNoiseSourceNegative", rfPins12, RF_SOURCE_NOISE));
    VERBOSE(RF.DefineSetup("SetupNoiseSourceNegative", rfPins34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupNoiseSourceNegative"));
    VERBOSE(RF.SelectSetup("SetupNoiseSourceNegative"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    subTestHeader("RF.ConnectDutClk() - no error due to internal property not defined");
    VERBOSE(RF.ConnectDutClk(rfPins1234));

    subTestHeader("RF.DisconnectDutClk() - no error due to internal property not defined");
    VERBOSE(RF.DisconnectDutClk(rfPins1234));

    subTestHeader("RF.SetSourceDutClk() - no error due to internal property not defined");
    VERBOSE(RF.SetSourceDutClk(rfPins1, 1.0, 50e6));
    VERBOSE(RF.SetSourceDutClk(rfPins1234, FloatM1D(rfPins1234.GetNumPins(), 2.0), FloatM1D(rfPins1234.GetNumPins(), 51e6)));

    subTestHeader("RF.SetSourceNoise(Frequency > Max)");
    NEGATIVE(RF.SetSourceNoise (rfPins12, 11e9));
    subTestHeader("RF.SetSourceNoise(Frequency < Min)");
    NEGATIVE(RF.SetSourceNoise (rfPins12, 9e6));

    VERBOSE(RF.DeleteSetup("SetupNoiseSourceNegative"));
}
#endif // TEST_NOISE_SOURCE

#ifdef TEST_READ_TEMPERATURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read Temperature testing
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ReadTemperature)
{
    PrintTestName();

    VERBOSE(RF.DefineSetup("ReadTemp", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.ResolveSetup("ReadTemp"));
    VERBOSE(RF.SelectSetup("ReadTemp"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    subTestHeader("RF.ReadTemperature()");
    FloatM temp;
    for (int loc = 0; loc <= 9; loc++)
    {
        VERBOSE(RF.ReadTemperature(rfPin1, loc, temp, UTL_VOID));   
        VERBOSE_CHECK_EQUAL(rfPin1, ABSOLUTE_ZERO_TEMPERATURE, temp);
        VERBOSE(RF.ReadTemperature(rfPin1, loc, temp, 0));  
        VERBOSE_CHECK_EQUAL(rfPin1, 0, temp);
    }

    VERBOSE(RF.DeleteSetup("ReadTemp"));
}
#endif // TEST_READ_TEMPERATURE


#ifdef TEST_CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
    PrintTestName();

    // Note: most constraints are tested in the appropriate section, e.g. SourceNegative and MeasureNegative
    double freq = 8e9;
    if (is6GHzGen)
        freq = 5e9;

    // Warning: Invalid setup: Cannot resolve generators/awgs. Setup "SetupConstraints".
    //VERBOSE(RF.DefineSetup("SetupConstraints", rfPin1, RF_SOURCE_2TONE));
    if ( siteInfo == 12 ) 
        VERBOSE(RF.DefineSetup("SetupConstraints", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
    else if ( siteInfo == 24 ) { 
        VERBOSE(RF.DefineSetup("SetupConstraints", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
    }
    else { 
        VERBOSE(RF.DefineSetup("SetupConstraints", rfPin1, RF_SOURCE_CW));
    }
    VERBOSE(RF.DefineSetup("SetupConstraints", rfPin2, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("SetupConstraints"));
    VERBOSE(RF.SelectSetup("SetupConstraints"));
    if (verboseLevel() >= 5) UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();

    subTestHeader("RF.SetSource() - Level Tone 1");
    NEGATIVE(RF.SetSource(rfPin1, -200, freq, -20, 9e9));
    NEGATIVE(RF.SetSource(rfPin1,   40, freq, -20, 9e9));

    subTestHeader("RF.SetSource() - Frequency Tone 1");
    NEGATIVE(RF.SetSource(rfPin1, -10,  1e6, -20, 9e9));
    NEGATIVE(RF.SetSource(rfPin1, -10, 11e9, -20, 9e9));

    subTestHeader("RF.SetSource() - Level Tone 2");
    // NEGATIVE(RF.SetSource(rfPin1, -10, freq, -200, 9e9)); // TODO, Niraj: Understand why this gives "Invalid SGMA generator level", instead of level "Value out of range" error
    NEGATIVE(RF.SetSource(rfPin1, -10, freq,   40, 9e9));

    subTestHeader("RF.SetSource() - Frequency Tone 2");
    NEGATIVE(RF.SetSource(rfPin1, -10, freq, -20,  1e6));
    NEGATIVE(RF.SetSource(rfPin1, -10, freq, -20, 11e9));

    // subTestHeader("Envelope Trigger");

    VERBOSE(RF.DeleteSetup("SetupConstraints"));
}
#endif  // TEST_CONSTRAINTS

#ifdef TEST_ERRORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Errors
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Errors)
{
  PrintTestName();

  // TODO The contents of this test could be distributed elsewhere
  // Warning: Invalid setup: Cannot resolve generators/awgs. Setup "Setup".
  //VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_2TONE));
  if ( siteInfo == 12 ) 
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_2TONE, RF_GEN_SPLIT));
  else if ( siteInfo == 24 ) {
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
  }
  else {
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_CW));
  }
  VERBOSE(RF.DefineSetup("setup", rfPins34, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  subTestHeader("Frequency");
  NEGATIVE(RF.SetMeasure(rfPins34, RF_SCALAR, -20.0, 11e9, 30.0e3));

  subTestHeader("Resolution Bandwidth");
  NEGATIVE(RF.SetMeasure(rfPins34, RF_SCALAR, -20.0, 6e9, 30.0e6));

  subTestHeader("Invalid Setup name");

  // Delete all existing setups
  StringS1D preExistingSetups = RF.GetSetups();
  while (preExistingSetups != UTL_VOID) {
      VERBOSE(RF.DeleteSetup(preExistingSetups[0]));
      preExistingSetups = RF.GetSetups();
  }

  // Setup with illegal name
  StringS noname;
  NEGATIVE(RF.DefineSetup(noname, rfPin1, RF_SOURCE_CW));
  StringS1D Setups = RF.GetSetups();
  CHECK_EQUAL(UTL_VOID, Setups);
}
#endif  // TEST_ERRORS

#ifdef TEST_UP_CONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UP CONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Upconversion)
{
  PrintTestName();

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("src", rfPin1, RF_SOURCE_MOD));
  //VERBOSE(RF.DefineSetup("src", rfPin3, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("src"));
  VERBOSE(RF.SelectSetup("src"));
  if (verboseLevel() >= 5)
    UTL_RF_SETUP_MANAGER::GetRFSetupManager()->Dump();
  VERBOSE(RF.SetSource(rfPin1, -1.2, 12.5e8));
  FloatM1D IData(4096);
  FloatM1D QData(4096);

  VERBOSE(RF.EnableModulation(rfPin1));
  VERBOSE(RF.DefineWaveform("wave", rfPin1, 100e6, 20e6, RF_MODULATION_I_Q));
  VERBOSE(RF.LoadWaveform("wave", IData, QData, RFToneS(RF_TONE_1)));
  VERBOSE(RF.DefineComplexWaveform("complexWave", rfPin1, 75e6, 20e6, RF_MODULATION_I_Q));
  VERBOSE(RF.LoadWaveform("complexWave", IData, QData, RFToneS(RF_TONE_1)));
  VERBOSE(RF.ConnectAWG(rfPin1, RF_MODULATION_I));

  VERBOSE(RF.SelectWaveform("wave", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  subTestHeader("SetAWGUpconversion GetAWGUpconversionMode GetAWGCarrier GetAWGQInversion");
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGUpconversionMode(rfPin1, RF_MODULATION_I_Q, RF_TONE_1)));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetAWGCarrier(rfPin1, RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(rfPin1, 0.0, RF.GetAWGCarrier(rfPin1, RF_MODULATION_Q), tolerance));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_NORMAL, RF.GetAWGQInversion(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_NORMAL, RF.GetAWGQInversion(rfPin1, RF_MODULATION_Q)));

  VERBOSE(RF.SelectWaveform("complexWave", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.SetAWGUpconversion(rfPin1, 7e9, DSP_Q_INVERTED, RF_MODULATION_I_Q));
  VERBOSE(RF.Prepare());
  VERBOSE_CHECK(checkEqual(rfPin1, true, RF.GetAWGUpconversionMode(rfPin1, RF_MODULATION_I_Q, RF_TONE_1)));
  VERBOSE_CHECK(checkClose(rfPin1, 7e9, RF.GetAWGCarrier(rfPin1, RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(rfPin1, 7e9, RF.GetAWGCarrier(rfPin1, RF_MODULATION_Q), tolerance));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_INVERTED, RF.GetAWGQInversion(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_INVERTED, RF.GetAWGQInversion(rfPin1, RF_MODULATION_Q)));

  VERBOSE(RF.SelectWaveform("wave", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetAWGUpconversionMode(rfPin1, RF_MODULATION_I_Q, RF_TONE_1)));
  VERBOSE_CHECK(checkClose(rfPin1, 7e9, RF.GetAWGCarrier(rfPin1, RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(rfPin1, 7e9, RF.GetAWGCarrier(rfPin1, RF_MODULATION_Q), tolerance));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_INVERTED, RF.GetAWGQInversion(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_INVERTED, RF.GetAWGQInversion(rfPin1, RF_MODULATION_Q)));

  VERBOSE(RF.SelectWaveform("complexWave", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.SetAWGUpconversion(rfPin1, 5e9, DSP_Q_NORMAL, RF_MODULATION_I_Q));
  VERBOSE(RF.Prepare());
  VERBOSE_CHECK(checkEqual(rfPin1, true, RF.GetAWGUpconversionMode(rfPin1, RF_MODULATION_I_Q, RF_TONE_1)));
  VERBOSE_CHECK(checkClose(rfPin1, 5e9, RF.GetAWGCarrier(rfPin1, RF_MODULATION_I), tolerance));
  VERBOSE_CHECK(checkClose(rfPin1, 5e9, RF.GetAWGCarrier(rfPin1, RF_MODULATION_Q), tolerance));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_NORMAL, RF.GetAWGQInversion(rfPin1, RF_MODULATION_I)));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_NORMAL, RF.GetAWGQInversion(rfPin1, RF_MODULATION_Q)));

  VERBOSE(RF.DisableModulation(rfPin1));
  VERBOSE(RF.DeleteSetup("src"));
}
#endif // TEST_UP_CONVERSION

#ifdef TEST_SAMPLING_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SAMPLING MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SamplingMode)
{
  PrintTestName();

  // TODO test dual tone, modulation
  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  VERBOSE(RF.SetSource(rfPin1, -1.2, 12.5e8));

  FloatM1D IData(4096);
  FloatM1D QData(4096);

  VERBOSE(RF.EnableModulation(rfPin1));

  VERBOSE(RF.DefineWaveform("wave_AUTO", rfPin1, 100e6, 10e6, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.LoadWaveform("wave_AUTO", IData, QData, RF_TONE_1));

  VERBOSE(RF.DefineWaveform("wave_ZOH", rfPin1, 100e6, 10e6, RF_ZERO_ORDER_HOLD, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.LoadWaveform("wave_ZOH", IData, QData, RF_TONE_1));

  VERBOSE(RF.DefineWaveform("wave_INTP", rfPin1, 100e6, 10e6, RF_MINIMUM_INTERPOLATION, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.LoadWaveform("wave_INTP", IData, QData, RF_TONE_1));

  VERBOSE(RF.SelectWaveform("wave_AUTO", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  VERBOSE_CHECK(checkEqual(rfPin1, RF_SAMPLING_AUTO, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_I, RF_TONE_1)));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_SAMPLING_AUTO, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_Q, RF_TONE_1)));

  VERBOSE(RF.SelectWaveform("wave_ZOH", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  VERBOSE_CHECK(checkEqual(rfPin1, RF_ZERO_ORDER_HOLD, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_I, RF_TONE_1)));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_ZERO_ORDER_HOLD, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_Q, RF_TONE_1)));

  VERBOSE(RF.SelectWaveform("wave_INTP", rfPin1, RF_MODULATION_I_Q, RF_TONE_1));
  VERBOSE(RF.Prepare());
  VERBOSE_CHECK(checkEqual(rfPin1, RF_MINIMUM_INTERPOLATION, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_I, RF_TONE_1)));
  VERBOSE_CHECK(checkEqual(rfPin1, RF_MINIMUM_INTERPOLATION, RF.GetAWGSamplingMode(rfPin1, RF_MODULATION_Q, RF_TONE_1)));

  VERBOSE(RF.DisableModulation(rfPin1));
  VERBOSE(RF.DeleteSetup("setup"));
}
#endif  // TEST_SAMPLING_MODE

#ifdef TEST_SWG_HSB_SEQUENCE
TEST(SwgHsbSequence)
{
  PrintTestName();

  // variables
  BoolM bm;
  BoolM1D bm1;
  FloatM fm;
  FloatM1D fm1;
  StringS ss;
  StringS1D ss1;
  StringM sm;
  StringM1D sm1;
  UnsignedS us;
  UnsignedM um;
  UnsignedM1D um1;

  subTestHeader("DeleteSequence");
  VERBOSE(RF.DeleteSequence("sequence"));
  subTestHeader("DeleteWaveform");
  NEGATIVE(RF.DeleteWaveform("wave"));  // 2x No setup currently selected

  // setups
  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("seqSetup", rfPin1, RFSetupModeS(RF_SOURCE_MOD), RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("seqSetup", rfPin1, RFSetupModeS(RF_SOURCE_MOD)));
  VERBOSE(RF.ResolveSetup("seqSetup"));
  VERBOSE(RF.SelectSetup("seqSetup"));

  VERBOSE(RF.SetSource(rfPin1, -10.0, 6e9, -30.0, 3e9));

  subTestHeader("DefineWaveform");
  VERBOSE(RF.DefineWaveform("wave", rfPin1, 1e6, 10e6, RFSamplingModeS(RF_SAMPLING_AUTO), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH)));

  subTestHeader("LoadWaveform");
  FloatM1D  iData(1, 1.0);
  FloatM1D  qData(1, 0.5);
  VERBOSE(RF.LoadWaveform("wave", iData, qData, true, RFToneS(RF_TONE_1)));

  subTestHeader("DefineSequence");
  VERBOSE(RF.DefineSequence("sequence", rfPin1, 100e6, 20e6, RFModulationModeS(RF_MODULATION_I_Q)));

  subTestHeader("AddSequenceWavelet");
  VERBOSE(us = RF.GetSequenceWaveletCount("sequence"));
  CHECK_EQUAL( UnsignedS(0), us );
  DSPSequenceSetupStruct dsss;
  dsss.WaveformName = StringS("wave");
  dsss.WaveletName  = StringS("label_wave");
  VERBOSE(RF.AddSequenceWavelet("sequence", dsss, RFModulationModeS(RF_MODULATION_I_Q)));

  subTestHeader("GetSequenceWaveletCount");
  VERBOSE_CHECK(checkEqual(1, RF.GetSequenceWaveletCount("sequence")));
  VERBOSE_CHECK(checkEqual(1, RF.GetSequenceWaveletCount("sequence", RFModulationModeS(RF_MODULATION_I))));
  VERBOSE_CHECK(checkEqual(1, RF.GetSequenceWaveletCount("sequence", RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1))));

  subTestHeader("GetSequenceWaveletSettings");
  VERBOSE(dsss = RF.GetSequenceWaveletSettings("sequence", UnsignedS(0), RF_MODULATION_I, RF_TONE_1));
  CHECK_EQUAL( StringS("wave__I"),    dsss.WaveformName );
  CHECK_EQUAL( StringS("label_wave"), dsss.WaveletName  );

  NEGATIVE(dsss = RF.GetSequenceWaveletSettings("sequence", UnsignedS(1), RF_MODULATION_I, RF_TONE_1));  // causes fault

  subTestHeader("GetSequences");
  CHECK_EQUAL( StringS("sequence"), RF.GetSequences(rfPin1) );

  subTestHeader("DeleteSequence");
  VERBOSE(RF.DeleteSequence("sequence"));
  subTestHeader("DeleteWaveform");
  VERBOSE(RF.DeleteWaveform("wave"));

  VERBOSE(RF.DeleteSetup("seqSetup"));
}
#endif // TEST_SWG_HSB_SEQUENCE

#ifdef TEST_UTP_AVG_CONSTRAINTS
TEST(UTPAverageConstraints)
{
  PrintTestName();

// dighb: max UTPAverage is  512 for non-DDC mode, 1024 for DDC mode
// wdsp:  max UTPAverage is 65535

  if ( siteInfo == 24 ) 
      VERBOSE(RF.DefineSetup      ("setup_utpavg", rfPin1, RF_SOURCE_CW, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup      ("setup_utpavg", rfPin1, RF_SOURCE_CW));
  VERBOSE(RF.DefineSetup      ("setup_utpavg", rfPins34, RF_MEASURE));
  VERBOSE(RF.ResolveSetup     ("setup_utpavg"));
  VERBOSE(RF.SelectSetup      ("setup_utpavg"));
  VERBOSE(RF.SetSource        (rfPin1,  -10, 6e9));
  VERBOSE(RF.SetMeasureUser   (rfPins34, RF_SCALAR, -70, 6e9, 288e6, RF_FILTER_LOW_PASS, 1e9));

  VERBOSE(RF.SetDigitizer     (rfPins34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, isWDSP ? 65535 : 512, RF_AVERAGE_UTP, 1, false));
  VERBOSE(RF.Prepare());

  VERBOSE(RF.SetDigitizer     (rfPins34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, isWDSP ? 65536 : 1024, RF_AVERAGE_UTP, 1, false));
  NEGATIVE(RF.Prepare());    // should cause a fault; utpavg of 1024 with non-DDC mode

  VERBOSE(RF.DefineSetup      ("setup_utpavg", rfPins34, RF_MEASURE));
  VERBOSE(RF.ResolveSetup     ("setup_utpavg"));
  VERBOSE(RF.SelectSetup      ("setup_utpavg"));

  VERBOSE(RF.SetDigitizer     (rfPins34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, isWDSP ? 65535 : 1024, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0) ));
  VERBOSE(RF.Prepare());

  VERBOSE(RF.SetDigitizer     (rfPins34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, isWDSP ? 65536 : 2048, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0 ) ));
  NEGATIVE(RF.Prepare());    // should cause a fault; utpavg of 2048 with DDC mode

  VERBOSE(RF.DeleteSetup("setup_utpavg"));
}
#endif  // TEST_UTP_AVG_CONSTRAINTS

#ifdef TEST_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Initialize)
{
  PrintTestName();

  // initialize hardware
  VERBOSE(RF.Initialize());

  // check source defaults (have to create a setup)
  subTestHeader("Source Defaults");
  CHECK(RF.GetSourceLevel(rfPin1)  == 0.0);
  CHECK(RF.GetSourceFrequency(rfPin1)  == 0.0);
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceConnectState(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, false, RF.GetModulationState(rfPin1)));
  CHECK(RF.GetSourceLevelOffset(rfPin1) == 0.0);
  CHECK(RF.GetSourceNoiseFrequency(rfPin1) == 0.0);
  VERBOSE_CHECK(checkEqual(RF_NOISE_OFF, RF.GetNoiseSource(rfPin1)));
  VERBOSE_CHECK(checkEqual(rfPin1, CONNECT_OFF, RF.GetSourceNoiseConnectState(rfPin1)));

  // check source modulation defaults (need a setup)
  subTestHeader("Modulation Defaults");
  if ( siteInfo == 24 )
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD, RF_GEN_SPLIT));
  else
      VERBOSE(RF.DefineSetup("setup", rfPin1, RF_SOURCE_MOD));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));
  VERBOSE(RF.EnableModulation(rfPin1));
  VERBOSE_CHECK(checkEqual(rfPin1, DSP_Q_NORMAL, RF.GetAWGQInversion(rfPin1, RF_MODULATION_I)));
  //CHECK(RF.GetAWGGain(rfPin1, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FloatS(0.5));  //producing 1, expected 0.5
  CHECK(RF.GetAWGMarkerState(rfPin1, DSP_MARKER_1, RF_MODULATION_I)    == BoolS(false));
  CHECK(RF.GetAWGMarkerState(rfPin1, DSP_MARKER_2, RF_MODULATION_I)     == BoolS(false));
  CHECK(RF.GetAWGMarkerState(rfPin1, DSP_MARKER_ALL, RF_MODULATION_I)  == BoolS(false));
  CHECK(RF.GetAWGUpconversionMode(rfPin1, RF_MODULATION_I)             == BoolS(false));
  VERBOSE(RF.DisableModulation(rfPin1));
  VERBOSE(RF.DeleteSetup("setup"));

  // check measure defaults
  subTestHeader("Measure Defaults");
  VERBOSE_CHECK(RF.GetMeasureMode(rfPins34) == EnumS<RF_MEASURE_MODE>(RF_SCALAR));
  VERBOSE_CHECK(RF.GetMeasureLevel(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureFrequency(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureResolutionBandwidth(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureAverages(rfPins34) == UnsignedS(1));
  VERBOSE_CHECK(RF.GetMeasureAverageMode(rfPins34) == EnumS<RF_AVERAGE_MODE>(RF_AVERAGE_UTP));
  VERBOSE_CHECK(RF.GetMeasureLOOffset(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureFilterFrequency(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(rfPin2));
  VERBOSE_CHECK(RF.GetMeasureOccupiedBandwidth(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureSampleRate(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureSamples(rfPins34) == UnsignedS(1));
  VERBOSE_CHECK(RF.GetDigitizerPrecision(rfPins34) == EnumS<RF_PRECISION>(RF_LOW_PRECISION));
  VERBOSE_CHECK(RF.GetDigitizerCarrier(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetDigitizerLOFrequency(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetDigitizerIFFrequency(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetDigitizerLoops(rfPins34) == UnsignedS(1));
  VERBOSE_CHECK(RF.GetMeasureNoiseSourceFrequency(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureNoiseDUTGain(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureSequenceMode(rfPins34) == EnumS<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL));
  VERBOSE_CHECK(RF.GetMeasureVectorWait(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureIFFrequency(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureBin(rfPins34) == UnsignedS(1));
  VERBOSE_CHECK(RF.GetMeasureLOFrequency(rfPins34)           == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureLevelOffset(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureRFGain(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetMeasureIFGain(rfPins34) == FloatS(0.0));
  VERBOSE_CHECK(RF.GetInvalidMeasureValue(rfPins34) == FloatS(UTL_FAIL_VALUE));
  VERBOSE_CHECK_FALSE(RF.GetQuietMode());
  VERBOSE_CHECK(checkEqual(rfPins34, RF_PATH_NORMAL, RF.GetPathMode(rfPins34)));
  VERBOSE_CHECK(checkEqual(rfPins34, CONNECT_OFF, RF.GetIFOutputConnectState(rfPins34)));
}
#endif // TEST_INITIALIZE

#ifdef TEST_ADD_CAL_FREQ
TEST(AddCalFreq)
{
  PrintTestName();

  int ii = 0;
  StringS csvFile("/tmp/REDDRAGONAddCalFreqTest.csv");

  // RF_CAL_SETUP_MODE_SOURCE
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_SOURCE, 0, UTL_VOID, 100e6));
  for (ii=1; ii <=32; ii++) {
      VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_SOURCE, ii, ii*100e6));
  }

  // RF_CAL_SETUP_MODE_MEASURE
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, 0, ii*100e6));
  for (ii=1; ii <= 32; ii++) {
      VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, ii, ii*100e6));
  }

  // RF_CAL_SETUP_MODE_NOISE
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_NOISE, 0, ii*100e6));
  for (ii=1; ii <= 32; ii++) {
      VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_NOISE, ii, ii*100e6));
  }

  // RF_CAL_SETUP_MODE_VECTOR w/ 1port
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, 0, (ii*100e6)+0.123456789012345));
  for (ii=1; ii <= 32; ii++) {
      VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, (ii*100e6)+0.246802468024680));
  }

  // RF_CAL_SETUP_MODE_VECTOR w/ 2 ports
  for (ii=1; ii <= 31; ii+=2) {
      VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, ii+1, (ii*100e6)+0.123456789012345));
  }

  // RF_CAL_SETUP_MODE_VECTOR w/ 2 ports and Level
  for (ii=1; ii <= 31; ii+=2) {
      VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, ii+1, ii*100e6, ii+0.123456789012345));
  }

  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 9.90123456789012345e9));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_1  , 8.89012345678901234e9));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_2  , 4.45678901234567890e9));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_3  , 2.23456789012345678e9));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_4  , 1.12345678901234567e9));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_5  , 100.111111111111111e6));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_10 , 10.2222222222222222e6));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_15 , 1.33333333333333333e6));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_20 , 100.444444444444444e3));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_25 , 10.5555555555555555e3));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_30 , 1.66666666666666666e3));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_32 , 100.777777777777777e0));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 10.8888888888888888e0));
  VERBOSE(RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 1.99999999999999999e0));
}
#endif  // TEST_ADD_CAL_FREQ

#ifdef TEST_RF_USER_CAL
TEST(RFUserCal)
{
  PrintTestName();

  // What we want to test here is that REDDRAGON can successfully use the object.

  system("cp RFCalSample.s2p RF_2.s2p");
  system("cp RFCalSample.s2p RF_4.s2p");
  system("cp RFCalSample.s2p RF_6.s2p");
  system("cp RFCalSample.s2p RF_8.s2p");
  system("chmod 666 RF_*.s2p");

  PinML su1_rfsrc = rfPins1234;

  RFUserCal cal(su1_rfsrc);
  VERBOSE(cal.Load("."));
  VERBOSE(RF.SetUserCal(cal));

  VERBOSE(cal.turnOff());
  bool on = cal.isOn();
  VERBOSE_CHECK(on == FALSE);

  VERBOSE(cal.turnOn());
  on = cal.isOn();
  VERBOSE_CHECK(on == TRUE);

  VERBOSE(RF.ClearUserCal());
}
#endif  // TEST_RF_USER_CAL
#ifdef TEST_RF_DATABUFF_USAGE1
TEST(RFDataBuffUsage1)
{
    if (!isWDSP) {
        std::cout<<" TEST_RF_DATABUFF_USAGE1:  No WDSP, test skipped"<<std::endl;
        return;
    }
  PrintTestName();

  // What we want to test here is that REDDRAGON can successfully use the DataBuffer object.

  PinML rfsrc = rfPins12;
  PinML rfmsr = rfPins34;
  RF.DefineSetup("dataBuffSetup", rfsrc, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.DefineSetup("dataBuffSetup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("dataBuffSetup");
  RF.SelectSetup("dataBuffSetup");
  
  RF.SetSource(rfsrc, -10.0, 5e9);
  RF.SetMeasure(rfmsr, RF_SCALAR, -5.0, 5e9, 300);
  RF.Prepare();
  RF.StartMeasure(rfmsr);

  const StringS buffName("rfDataCapt1");
  DATABUFF.ReleaseStorage(buffName); // Assure buffer starts with no data for this test.
  VERBOSE_CHECK_EQUAL(rfmsr, 0, DATABUFF.WaitForData(buffName, rfmsr, 0));
  Cosmos::CpuTickTime stag;
  RF.ReadDataBuffTimeDomain(rfmsr, RF_DATA_RAW, buffName, UTL_VOID);
  Cosmos::CpuTickTime dtag;
  UnsignedM1D availSize(DATABUFF.WaitForData(buffName, rfmsr, 0));
  Cosmos::CpuTickTime etag;
  VERBOSE_CHECK_EQUAL(rfmsr, 40000, availSize); // 300Hz resolution = 20000 samples *2 for I/Q
  DATABUFF.ReleaseStorage(buffName); // Assure buffer starts with no data for this test.
  VERBOSE_CHECK_EQUAL(rfmsr, 0, DATABUFF.WaitForData(buffName, rfmsr, 0));

  std::cout<<" RF_DatabuffUsage1: TotalTime="<<Cosmos::SecondsValue(etag.time(stag))
           <<" AvailSize="<<availSize
           <<" RdTime="<<Cosmos::SecondsValue(dtag.time(stag))
           <<" OverHang="<<Cosmos::SecondsValue(etag.time(dtag))
           <<std::endl;

  RF.DeleteSetup("dataBuffSetup");
}
#endif  // TEST_RF_DATABUFF_USAGE1

#ifdef TEST_RF_DATABUFF_USAGE2
namespace {
    const char *rdRsltBuff("RfTestRslt");
    class RedDCaptProcess1 : public DataBuffer::BufferExec {
    public:
        Cosmos::CpuTickTime insTime;
        Cosmos::AtomicCounter runCount;
        Cosmos::Mutex _mu;
        struct TagTimes {
            DataBuffer::PinId   pinId;
            Cosmos::CpuTickTime launchTag;
            Cosmos::CpuTickTime setupTag;
            Cosmos::CpuTickTime waitTag;
            Cosmos::CpuTickTime procTag;
            Cosmos::CpuTickTime exitTag;
            Cosmos::ulong64 threadId;
            Cosmos::AtomicCounter runCount;
            double vavg;
            double vmin;
            double vmax;
            unsigned dsize;
            unsigned nchunks;
            TagTimes(): pinId(DataBuffer::PinId::getNullId()), launchTag(0), setupTag(0), waitTag(0), procTag(0), exitTag(0), threadId(0), vavg(0), dsize(0), nchunks(0) {}
        };
        std::map<unsigned, TagTimes> _tagMap;
        TagTimes &getTags(unsigned idx) {
            Cosmos::Mutex::Lock lock(_mu);
            return _tagMap[idx];
        }

        RedDCaptProcess1(): BufferExec("RfTest1Exer") {}
        ~RedDCaptProcess1() {}

        void userCode(DataBuffer::BufferHandle &buff) {
            TagTimes &mytags(getTags(buff.getPinId().getUniqueId()));
            mytags.launchTag.tag();
            mytags.pinId = buff.getPinId();
            mytags.threadId = pthread_self();
            mytags.runCount.inc();
            runCount.inc();
            DataBuffer::BufferHandle rsltBuf(DataBuffer::get().getDataBuffer(rdRsltBuff, buff.getPinId(), true, DataBuffer::DblData));
            rsltBuf.setArraySize(4,1);
            double *rsltDat(rsltBuf.getDblArray());
            double pow(0), avg(0), minv(100e32), maxv(-100e32);
            unsigned currSize(0);
            double const *dptr(buff.getConstDblArray()); // We are triggered after buffer gets some data, so pointer is guaranteed to be valid.
            mytags.nchunks = 0;
            mytags.setupTag.tag();
            while(true) {
                unsigned dSize(buff.waitForAvailable(currSize+4096, 100e-3)); // Get data in chunks of atleast 4k doubles.
                if (!mytags.waitTag.count()) mytags.waitTag.tag(); // Only tag first wait.
                if (dSize <= currSize) break;              // Data complete or time-out, exit loop
                for( ; currSize < dSize; ++currSize) {
                    double val(*dptr++);
                    pow += val*val;
                    avg += val;
                    if (val > maxv) maxv = val;
                    if (val < minv) minv = val;
                }
                mytags.nchunks++;
            }
            if (!currSize) currSize = 1; // assure no div Zero.
            rsltDat[0] = (avg / currSize);
            rsltDat[1] = sqrt(pow) / currSize;
            rsltDat[2] = minv;
            rsltDat[3] = maxv;
            mytags.vavg = rsltDat[0];
            mytags.vmin = minv;
            mytags.vmax = maxv;
            mytags.dsize = currSize;
            mytags.procTag.tag();
            rsltBuf.setDataComplete(true);
            mytags.exitTag.tag();
        }
    };
}

TEST(RFDataBuffUsage2)
{
    if (!isWDSP) {
        std::cout<<" TEST_RF_DATABUFF_USAGE2:  No WDSP, test skipped"<<std::endl;
        return;
    }
  PrintTestName();

  // What we want to test here is that REDDRAGON can successfully use the DataBuffer object.

  PinML rfsrc = rfPins12;
  PinML rfmsr = rfPins34;
  RF.DefineSetup("dataBuffSetup", rfsrc, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.DefineSetup("dataBuffSetup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("dataBuffSetup");
  RF.SelectSetup("dataBuffSetup");
  
  RF.SetSource(rfsrc, -10.0, 5e9);
  RF.SetMeasure(rfmsr, RF_SCALAR, -5.0, 5e9, 300);
  RF.Prepare();
  RF.StartMeasure(rfmsr);

  int numMPins(rfmsr.GetNumPins());
  FloatM1D avgExp(numMPins,0);
  FloatM2D simM2D(numMPins,32768,0);
  FloatS baseVal(1.0); // BUG:: API supports per-site simValues only.  All indexes in site will get index0 value.
  for(SiteIter sdx(ActiveSites.Begin()); !sdx.End(); ++sdx, baseVal+= 0.5) {
      for (int pdx(0); pdx < numMPins; ++pdx)
          avgExp[*sdx][pdx] = baseVal;
      for (int idx(0); idx < simM2D.GetSize(1); ++idx)
          simM2D[*sdx][0][idx] = baseVal + (((idx&8)?-1.0:1.0)*((idx&7)*0.1));
  }

  RedDCaptProcess1 *bExec(new RedDCaptProcess1); // Self registers on creation.
  const StringS rdCaptBuff("RfDataCapt2");
  DATABUFF.ReleaseStorage(rdCaptBuff); // Assure buffer exist and are empty to start.
  DATABUFF.ReleaseStorage(rdRsltBuff);
  DATABUFF.AssignExecObject(rdCaptBuff, bExec->getName().c_str(), DATABUFF_PER_PIN);

  Cosmos::CpuTickTime stag;
  RF.ReadDataBuffTimeDomain(rfmsr, RF_DATA_RAW, rdCaptBuff, simM2D);
  Cosmos::CpuTickTime dtag;
  UnsignedM1D rsltSize(DATABUFF.WaitForData(rdRsltBuff, rfmsr, 200e-3));
  Cosmos::CpuTickTime etag;
  VERBOSE_CHECK_EQUAL(rfmsr, 4, rsltSize);
  UnsignedM1D captSize(DATABUFF.WaitForData(rdCaptBuff, rfmsr, 0));
  VERBOSE_CHECK_EQUAL(rfmsr, 32768, captSize);
  FloatM2D rslts(numMPins, 4, 0);
  DATABUFF.Read(rdRsltBuff, rfmsr, rslts);
  FloatM1D avgMsr(numMPins, 0);
  for(SiteIter sdx(ActiveSites.Begin()); !sdx.End(); ++sdx)
      for (int pdx(0); pdx < numMPins; ++pdx) 
          avgMsr[*sdx][pdx] = rslts[*sdx][pdx][0];

  VERBOSE_CHECK_CLOSE(rfmsr, avgExp, avgMsr, 1e-9);
  std::cout<<"ExpAvg  = "<<avgExp<<std::endl;
  std::cout<<"MeasAvg = "<<avgMsr<<std::endl;
  std::cout<<"Rslts   = "<<rslts<<std::endl;

  std::cout<<" RF_DatabuffUsage2: TotalTime="<<Cosmos::SecondsValue(etag.time(stag))
           <<" #elems="<<bExec->_tagMap.size()         
           <<" execCounts="<<bExec->runCount.get()
           <<" RdTime="<<Cosmos::SecondsValue(dtag.time(stag))
           <<" OverHang="<<Cosmos::SecondsValue(etag.time(dtag))
           <<std::endl;
  int i(0);
  for(auto x(bExec->_tagMap.begin()); x != bExec->_tagMap.end(); ++x, ++i) {
      std::cout<<" Tag"<<i+1<<"="<<x->second.pinId
               <<" runC="<<x->second.runCount.get()
               <<" val="<<x->second.vavg<<" "<<x->second.vmin<<" "<<x->second.vmax
               <<" numChunks="<<x->second.nchunks<<" dsize="<<x->second.dsize
               <<" launch="<<Cosmos::SecondsValue(x->second.launchTag.time(stag))
               <<" tTotal="<<Cosmos::SecondsValue(x->second.exitTag.time(x->second.launchTag))
               <<" return="<<Cosmos::SecondsValue(etag.time(x->second.exitTag))
               <<" ["<<std::hex<<x->second.threadId<<std::dec
               <<"] (setup="<<Cosmos::SecondsValue(x->second.setupTag.time(x->second.launchTag))
               <<" wait="<<Cosmos::SecondsValue(x->second.waitTag.time(x->second.setupTag))
               <<" proc="<<Cosmos::SecondsValue(x->second.procTag.time(x->second.waitTag))
               <<" exit="<<Cosmos::SecondsValue(x->second.exitTag.time(x->second.procTag))
               <<")"<<std::endl;
  }

  RF.DeleteSetup("dataBuffSetup");
}
#endif // TEST_RF_DATABUFF_USAGE2

#ifdef TEST_RF_DATABUFF_CAP_AREA
//needed for negative tests using COSMOS_USER_THROW
#define CHECK_NEGATIVE(text, msg) {                                     \
    if (verboseLevel() >= 4)                                            \
      dprintf("%s:%d: info: %s msg: %s\n", __FILE__, __LINE__, #text, #msg); \
    try {                                                               \
      text;                                                             \
      std::cerr << "  expected exception\n\"" << msg << "\"" << std::endl; \
      CHECK(false);                                                     \
    }                                                                   \
    catch(std::exception const &exc) {                                  \
      bool result(!std::string(msg).empty() && std::string::npos != std::string(exc.what()).find(msg)); \
      if (!result || verboseLevel() >= 5)                               \
        std::cerr << "  expected\n\"" << msg << "\"\n  actual\n\"" << exc.what() << "\"" << std::endl; \
      CHECK(result);                                                    \
    }                                                                   \
  }

namespace {
    struct NamedBufferCAPTest {
        std::string dataType;
        DatabuffDataTypeS dtype;
        std::string title;
        std::string bufName;
        int pinUid; //this uniquely identifies the pinName and site
        ArrayOfDouble dblData;
        ArrayOfInt intData;
        ArrayOfOctet octetData;
        ArrayOfLongLong llData;
    };

   std::vector<DatabuffDataTypeS> allDataTypes = {DATABUFF_NON_DATA, DATABUFF_DOUBLE_DATA, DATABUFF_INT_64_DATA, DATABUFF_INT_32_DATA, DATABUFF_INT_16_DATA, DATABUFF_INT_8_DATA, DATABUFF_UNSIGNED_64_DATA, DATABUFF_UNSIGNED_32_DATA, DATABUFF_UNSIGNED_16_DATA, DATABUFF_UNSIGNED_8_DATA};
    std::vector<std::string> allDataTypeStrings = {"NON_DATA", "DOUBLE_DATA", "INT_64_DATA", "INT_32_DATA", "INT_16_DATA", "INT_8_DATA", "UNSIGNED_64_DATA", "UNSIGNED_32_DATA", "UNSIGNED_16_DATA", "UNSIGNED_8_DATA"};

    DatabuffDataTypeS primitiveType(DatabuffDataTypeS dataType) {
    switch (dataType) {
    case DATABUFF_INT_64_DATA:
    case DATABUFF_INT_16_DATA:
    case DATABUFF_INT_8_DATA:
        dataType = DATABUFF_INT_32_DATA;
        break;
    case DATABUFF_UNSIGNED_64_DATA:
    case DATABUFF_UNSIGNED_16_DATA:
    case DATABUFF_UNSIGNED_8_DATA:
        dataType = DATABUFF_UNSIGNED_32_DATA;
        break;
    default: break;
    }
    return dataType;
    }

//These new checkEqual* are needed for the NamedBuffer testing
bool checkEqual(int expected, int actual)
{
    bool pass = (expected == actual);

    if (!pass || verboseLevel() >= 5)
    {
        dprintf("   %14s%14s%6s\n", "actual", "expected", "P/F");
        dprintf("   %14s%14s%6s\n", "------", "--------", "---");

        bool result = (actual == expected);

        dprintf("   %14d%14d%6s\n", actual, expected, passFail[result]);
        dprintf("\n");
    }
    return pass;
}

bool checkEqual(char const *const expected, char const *const actual) {
  bool const pass(!std::strcmp(expected, actual));
  if (!pass || verboseLevel() >= 4)
    dprintf("Expected \"%s\" but was \"%s\"\n", expected, actual);
  return pass;
}

bool checkEqual(const std::string &expected, const std::string &actual) {
    bool pass = (expected == actual);

    if (!pass || verboseLevel() >= 5)
    {
        dprintf("Expected \"%s\" but was \"%s\"\n", expected.c_str(), actual.c_str());
    }
    return pass;
}
}
TEST(RFDataBuffCapArea)
{
    if (!isWDSP) {
        std::cout<<" TEST_RF_DATABUFF_CAP_AREA:  No WDSP, test skipped"<<std::endl;
        return;
    }
    PrintTestName();
    Cosmos::CapArea::Pointer dataBuffCap(Cosmos::CapArea::rootArea("")); //use the root area to make sure we stay local to our process
    dataBuffCap->setAreaName("UTL.Databuff"); //Databuff area for testing
    if (verboseLevel() >= 5)
        VERBOSE(dataBuffCap->setS("Display", ""));

    VERBOSE(std::cout << dataBuffCap->help("*"));

    subTestHeader("CAP Area PinIdCmds");
    int site;
    VERBOSE(dataBuffCap->getI("PinId.SiteId", site)); //get site before doing anything. defaults to 0
    VERBOSE_CHECK_EQUAL(0, site);
    std::string name;
    VERBOSE(dataBuffCap->getS("PinId.Name", name));
    VERBOSE_CHECK_EQUAL("", name);
    bool isDefaultValid;
    dataBuffCap->getB("PinId.Valid", isDefaultValid);
    VERBOSE_CHECK_EQUAL(true, isDefaultValid);

    utl_IPinML ipins(UTL_GetInternalPinML(rfPins34));
    utl_IPinMLIter pinItr(ipins.Begin());

    Cosmos::BitMask uidsBitMask;
    Cosmos::ArrayOfInt allUidKeys;    
    VERBOSE(dataBuffCap->getIarray("PinId.Uid", allUidKeys, 0, 0));
    VERBOSE_CHECK_EQUAL(ipins.GetNumPins()*ipins.GetNumSites()+1, allUidKeys.size());  //+1 for 1st nullpinsrec
    for (int udx(0), len(allUidKeys.size()); udx < len; ++udx) {
        uidsBitMask += allUidKeys[udx];
        VERBOSE(dataBuffCap->setI("PinId.Uid", allUidKeys[udx]));
        int uid;
        VERBOSE(dataBuffCap->getI("PinId.Uid", uid));
        VERBOSE_CHECK_EQUAL(allUidKeys[udx], uid);
        bool isValid;
        VERBOSE(dataBuffCap->getB("PinId.Valid", isValid));
        VERBOSE_CHECK_EQUAL(true, isValid);
        utl_PinSRec const &psrec((!udx) ? utl_PinSRec::NullPinSRec() : *pinItr);
        std::string pinName;
        VERBOSE(dataBuffCap->getS("PinId.Name", pinName));
        VERBOSE_CHECK_EQUAL(psrec.GetPinName(), StringS(pinName.c_str()));
        int utlId;
        VERBOSE(dataBuffCap->getI("PinId.UtlId", utlId));
        VERBOSE_CHECK_EQUAL(psrec.GetResource(), utlId);
        int siteId;
        VERBOSE(dataBuffCap->getI("PinId.SiteId", siteId));
        VERBOSE_CHECK_EQUAL(psrec.GetSite(), siteId);
        if (udx)
            ++pinItr;
    }
    if (verboseLevel() >= 5)
        VERBOSE(dataBuffCap->setS("Display", ""));

    if (verboseLevel() >= 5)
        VERBOSE(dataBuffCap->setS("PinId.Display", "*"));

    if (verboseLevel() >= 5)
        VERBOSE(dataBuffCap->setS("PinId.Display", ""));

    pinItr = ipins.Begin(); //reset pin iterator to beginning
    Cosmos::BitMask uidsFromNameAndSite;
    Cosmos::ArrayOfString pinNames;
    VERBOSE(dataBuffCap->getSarray("PinId.Name", pinNames, 0, 0));
    for (int pdx(0), len(pinNames.size()); pdx < len; ++pdx) {
        utl_PinSRec const &psrec((!pdx) ? utl_PinSRec::NullPinSRec() : *pinItr);
        VERBOSE(dataBuffCap->setS("PinId.Name", pinNames[pdx]));
        std::string pinName;
        VERBOSE(dataBuffCap->getS("PinId.Name", pinName));
        VERBOSE_CHECK_EQUAL(psrec.GetPinName(), StringS(pinName.c_str()));
        Cosmos::ArrayOfInt sites;
        VERBOSE(dataBuffCap->getIarray("PinId.SiteId", sites, 0, 0));
        if (sites.size() > 1) { //sites.size() is 1 for global buffer case. otherwise we need to increment pinItr by number of sites
            for (int sdx(0), len(sites.size()); sdx < len; ++sdx)
                ++pinItr;
        }
        for (int sdx(0), len(sites.size()); sdx < len; ++sdx) {
            VERBOSE(dataBuffCap->setI("PinId.SiteId", sites[sdx]));
            int site;
            VERBOSE(dataBuffCap->getI("PinId.SiteId", site));
            VERBOSE_CHECK_EQUAL(sites[sdx], site);
            bool isValid;
            VERBOSE(dataBuffCap->getB("PinId.Valid", isValid));
            VERBOSE_CHECK_EQUAL(true, isValid);
            int uid;
            VERBOSE(dataBuffCap->getI("PinId.Uid", uid));
            uidsFromNameAndSite += uid;
        }
    }
    VERBOSE_CHECK_TRUE(uidsBitMask == uidsFromNameAndSite);

    subTestHeader("CAP Area Simple Test Case: Get UidKeys and Create New Buffer Type Double");
    //all buffs before creating TestBuffDbl
    std::string allBuffsBeforeArr[] = {"RfDataCapt2", "RfTestRslt", "rfDataCapt1"};
    Cosmos::ArrayOfString bufNamesAllBeforeExp(allBuffsBeforeArr, sizeof(allBuffsBeforeArr)/sizeof(allBuffsBeforeArr[0]), false);
    Cosmos::ArrayOfString bufNamesAllBeforeActual;
    dataBuffCap->getSarray("AllBuffers", bufNamesAllBeforeActual, 0, 0);
    VERBOSE_CHECK_EQUAL(bufNamesAllBeforeExp.size(), bufNamesAllBeforeActual.size());
    for (int bdx(0), len(bufNamesAllBeforeActual.size()); bdx < len; ++bdx) {
        VERBOSE_CHECK_EQUAL(bufNamesAllBeforeExp[bdx].c_str(), std::string(bufNamesAllBeforeActual[bdx]).c_str());
    }

    dataBuffCap->setS("NamedBuffer.DataType", "DOUBLE_DATA");
    Cosmos::ArrayOfInt uidKeys;
    dataBuffCap->getIarray("PinId.Uid", uidKeys, 0, 0);
    dataBuffCap->setI("PinId.Uid", uidKeys[1]);
    dataBuffCap->setS("NamedBuffer.Create", "TestBuffDbl");

    std::string allBuffsArr[] = {"RfDataCapt2", "RfTestRslt", "TestBuffDbl", "rfDataCapt1"};
    Cosmos::ArrayOfString bufNamesAllExp(allBuffsArr, sizeof(allBuffsArr)/sizeof(allBuffsArr[0]), false);
    Cosmos::ArrayOfString bufNamesAll;
    dataBuffCap->getSarray("AllBuffers", bufNamesAll, 0, 0);
    VERBOSE_CHECK_EQUAL(bufNamesAllExp.size(), bufNamesAll.size());
    for (int bdx(0), len(bufNamesAllExp.size()); bdx < len; ++bdx) {
        VERBOSE_CHECK_EQUAL(bufNamesAllExp[bdx].c_str(), std::string(bufNamesAll[bdx]).c_str());
    }

    std::string activeBuffsArr[] = {"RfDataCapt2", "RfTestRslt"};
    Cosmos::ArrayOfString bufNamesActiveExp(activeBuffsArr, sizeof(activeBuffsArr)/sizeof(activeBuffsArr[0]), false);
    Cosmos::ArrayOfString bufNamesActive;
    dataBuffCap->getSarray("ActiveBuffers", bufNamesActive, 0, 0);
    VERBOSE_CHECK_EQUAL(bufNamesActiveExp.size(), bufNamesActive.size());
    for (int bdx(0), len(bufNamesActive.size()); bdx < len; ++bdx) {
        VERBOSE_CHECK_EQUAL(bufNamesActiveExp[bdx].c_str(), std::string(bufNamesActive[bdx]).c_str());
    }

    Cosmos::CapArea::Pointer dataLinkCap(dataBuffCap->getArea("NamedBuffer.DataLink"));
    double arrDbl[] = {1.1, 2.2, 3.3};
    Cosmos::ArrayOfDouble arrDblExp(arrDbl, sizeof(arrDbl)/sizeof(arrDbl[0]), false);
    dataLinkCap->setDarray("Data", 0, arrDblExp);
    Cosmos::ArrayOfDouble arrDblResult;
    dataLinkCap->getDarray("Data", arrDblResult, 0, 0);
    VERBOSE_CHECK_EQUAL(arrDblExp.size(), arrDblResult.size());
    for (int idx(0), len(arrDblExp.size()); idx < len; ++idx) {
    VERBOSE_CHECK(checkClose(rfPins34[0], arrDblExp[idx], arrDblResult[idx], 0.0));
    }

    std::string activeBuffsArrAll[] = {"RfDataCapt2", "RfTestRslt","TestBuffDbl"};
    Cosmos::ArrayOfString bufNamesActiveAllExp(activeBuffsArrAll, sizeof(activeBuffsArrAll)/sizeof(activeBuffsArrAll[0]), false);
    Cosmos::ArrayOfString bufNamesActiveAll;
    dataBuffCap->getSarray("ActiveBuffers", bufNamesActiveAll, 0, 0);
    VERBOSE_CHECK_EQUAL(bufNamesActiveAllExp.size(), bufNamesActiveAll.size());
    for (int bdx(0), len(bufNamesActiveAll.size()); bdx < len; ++bdx) {
    VERBOSE_CHECK_EQUAL(bufNamesActiveAllExp[bdx].c_str(), std::string(bufNamesActiveAll[bdx]).c_str());
    }

    //data for CAP tests with all data types
    int arrInt32[] = {1, -2, 3, -4};
    Cosmos::ArrayOfInt arrInt32Exp(arrInt32, sizeof(arrInt32)/sizeof(arrInt32[0]), false);

    short arrInt16[] = {0x4321, 0x4567, 0x0892, 0x0923, 0x1234};
    Cosmos::ArrayOfInt arrInt16Exp(3); //two I16 packed in each int32. odd number rounds up
    std::memcpy(arrInt16Exp.getBuffer(), arrInt16, sizeof(arrInt16));

    char arrInt8[] = {0x43, 0x45, 0x38, 0x09, 0x48};
    Cosmos::ArrayOfOctet arrInt8Exp(5);
    std::memcpy(arrInt8Exp.getBuffer(), arrInt8, sizeof(arrInt8)/sizeof(arrInt8[0]));

    long long arrInt64[] = {0x3210012322222222, 0x3333333300044455};
    Cosmos::ArrayOfLongLong arrInt64Exp(arrInt64, sizeof(arrInt64)/sizeof(arrInt64[0]), false);

    unsigned int arrU32[] = {0, 2, 4, 6, 8};
    Cosmos::ArrayOfInt arrU32Exp(sizeof(arrU32)/sizeof(arrU32[0]));
    std::memcpy(arrU32Exp.getBuffer(), arrU32, sizeof(arrU32));

    unsigned short arrU16[] = {0x1234, 0x4321, 0x2222, 0x3333, 0x2323};
    Cosmos::ArrayOfInt arrU16Exp(3);
    std::memcpy(arrU16Exp.getBuffer(), arrU16, sizeof(arrU16));

    unsigned char arrU8[] = {0x11, 0x22, 0x33, 0x09, 0x48};
    Cosmos::ArrayOfOctet arrU8Exp(5);
    std::memcpy(arrU8Exp.getBuffer(), arrU8, sizeof(arrU8)/sizeof(arrU8[0]));

    unsigned long long arrU64[] = {0x9210012322222222, 0x8833333300044455, 0x7737333300044999};
    Cosmos::ArrayOfLongLong arrU64Exp(3);
    std::memcpy(arrU64Exp.getBuffer(), arrU64, sizeof(arrU64));

    subTestHeader("CAP Area Create Buffers of All Data Types (with pinName or "" for global)");
    //Verified above that using pinUids or (pinName and site) result in same pinUids so we can do testing with just the pinUids
    //pinUid mapping to pinName and site
    //pinUid, pinName,     site,
    //0     , ""     , NO_SITES,
    //1     , rfPins3,   SITE_1,
    //2     , rfPins3,   SITE_2,
    //3     , rfPins4,   SITE_1,
    //4     , rfPins4,   SITE_2,
    std::vector<NamedBufferCAPTest> tests = {
    //     dataType (string),           dataType (enum),                                        title,             bufName, pinUid, data
        {      "DOUBLE_DATA",      DATABUFF_DOUBLE_DATA,      "NamedBuffer type DOUBLE_DATA with pin",       "TestBuffDbl",      1, arrDblExp},
        {      "DOUBLE_DATA",      DATABUFF_DOUBLE_DATA,        "NamedBuffer type DOUBLE_DATA global", "TestBuffDblGlobal",      0, arrDblExp},
        {      "INT_32_DATA",      DATABUFF_INT_32_DATA,      "NamedBuffer type INT_32_DATA with pin",       "TestBuffI32",      2, Cosmos::ArrayOfDouble(), arrInt32Exp},
        {      "INT_32_DATA",      DATABUFF_INT_32_DATA,        "NamedBuffer type INT_32_DATA global", "TestBuffI32Global",      0, Cosmos::ArrayOfDouble(), arrInt32Exp},
        {      "INT_16_DATA",      DATABUFF_INT_16_DATA,      "NamedBuffer type INT_16_DATA with pin",       "TestBuffI16",      3, Cosmos::ArrayOfDouble(), arrInt16Exp},
        {      "INT_16_DATA",      DATABUFF_INT_16_DATA,        "NamedBuffer type INT_16_DATA global", "TestBuffI16Global",      0, Cosmos::ArrayOfDouble(), arrInt16Exp},
        {       "INT_8_DATA",       DATABUFF_INT_8_DATA,       "NamedBuffer type INT_8_DATA with pin",        "TestBuffI8",      1, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrInt8Exp},
        {       "INT_8_DATA",       DATABUFF_INT_8_DATA,         "NamedBuffer type INT_8_DATA global",  "TestBuffI8Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrInt8Exp},
        {      "INT_64_DATA",      DATABUFF_INT_64_DATA,      "NamedBuffer type INT_64_DATA with pin",       "TestBuffI64",      2, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrInt64Exp},
        {      "INT_64_DATA",      DATABUFF_INT_64_DATA,        "NamedBuffer type INT_64_DATA global", "TestBuffI64Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrInt64Exp},
        { "UNSIGNED_32_DATA", DATABUFF_UNSIGNED_32_DATA,          "NamedBuffer type UNSIGNED_32_DATA",       "TestBuffU32",      4, Cosmos::ArrayOfDouble(), arrU32Exp},
        { "UNSIGNED_32_DATA", DATABUFF_UNSIGNED_32_DATA,   "NamedBuffer type UNSIGNED_32_DATA global", "TestBuffU32Global",      0, Cosmos::ArrayOfDouble(), arrU32Exp},
        { "UNSIGNED_16_DATA", DATABUFF_UNSIGNED_16_DATA, "NamedBuffer type UNSIGNED_16_DATA with pin",       "TestBuffU16",      1, Cosmos::ArrayOfDouble(), arrU16Exp},
        { "UNSIGNED_16_DATA", DATABUFF_UNSIGNED_16_DATA,   "NamedBuffer type UNSIGNED_16_DATA global", "TestBuffU16Global",      0, Cosmos::ArrayOfDouble(), arrU16Exp},
        {  "UNSIGNED_8_DATA",  DATABUFF_UNSIGNED_8_DATA,  "NamedBuffer type UNSIGNED_8_DATA with pin",        "TestBuffU8",      3, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrU8Exp},
        {  "UNSIGNED_8_DATA",  DATABUFF_UNSIGNED_8_DATA,    "NamedBuffer type UNSIGNED_8_DATA global",  "TestBuffU8Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrU8Exp},
        { "UNSIGNED_64_DATA", DATABUFF_UNSIGNED_64_DATA, "NamedBuffer type UNSIGNED_64_DATA with pin",       "TestBuffU64",      2, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrU64Exp},
        { "UNSIGNED_64_DATA", DATABUFF_UNSIGNED_64_DATA,   "NamedBuffer type UNSIGNED_64_DATA global", "TestBuffU64Global",      0, Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrU64Exp},
    };

    int idx(0), len(tests.size());
    for (auto const &test : tests) {
        if (verboseLevel() >= 3)
          std::cout << "Subtest " << (++idx) << " of " << len << ":  " << test.title << std::endl;
      
        dataBuffCap->setS("NamedBuffer.DataType", test.dataType);
        dataBuffCap->setI("PinId.Uid", test.pinUid);
        dataBuffCap->setS("NamedBuffer.Create", test.bufName);

        for (int ddx(0), len(allDataTypes.size()); ddx < len; ++ddx) {
            DatabuffDataTypeS dataType(allDataTypes[ddx]);
            dataBuffCap->setS("NamedBuffer.DataType", allDataTypeStrings[ddx]);
            dataBuffCap->setI("PinId.Uid", test.pinUid);
            if (dataType == DATABUFF_NON_DATA) {
                dataBuffCap->setS("NamedBuffer.Create", test.bufName); //should do nothing
            }
            else if (primitiveType(dataType) != primitiveType(test.dtype)) {
                CHECK_NEGATIVE(dataBuffCap->setS("NamedBuffer.Create", test.bufName), "ERROR (ValueSyntax): setDataType(): NamedBuffer DataType already set.\nCannot set DataType "+ allDataTypeStrings[ddx] +" for Namedbuffer \""+test.bufName+"\" because it was already set to "+test.dataType);
            }
        }
        dataLinkCap = dataBuffCap->getArea("NamedBuffer.DataLink");
        switch (test.dtype) {
        default: break; 
        case DATABUFF_UNSIGNED_32_DATA:
        case DATABUFF_UNSIGNED_16_DATA:
        case DATABUFF_INT_16_DATA:
        case DATABUFF_INT_32_DATA: {
            dataLinkCap->setIarray("Data", 0, test.intData);
            Cosmos::ArrayOfInt arrIntResult;
            dataLinkCap->getIarray("Data", arrIntResult, 0, 0);
            VERBOSE_CHECK_EQUAL(test.intData.size(), arrIntResult.size());
            for (int idx(0), len(arrIntResult.size()); idx < len; ++idx) {
                VERBOSE_CHECK_EQUAL(test.intData[idx], arrIntResult[idx]);
            }
            break;
        }
        case DATABUFF_UNSIGNED_8_DATA:
        case DATABUFF_INT_8_DATA: {
            dataLinkCap->setOarray("Data", 0, test.octetData);
            Cosmos::ArrayOfOctet arrOctetResult;
            dataLinkCap->getOarray("Data", arrOctetResult, 0, 0);
            VERBOSE_CHECK_EQUAL(test.octetData.size(), arrOctetResult.size());
            for (int idx(0), len(arrOctetResult.size()); idx < len; ++idx) {
                VERBOSE_CHECK_EQUAL(test.octetData[idx], arrOctetResult[idx]);
            }
            break;
        }
        case DATABUFF_UNSIGNED_64_DATA:
        case DATABUFF_INT_64_DATA: {
            dataLinkCap->setLLarray("Data", 0, test.llData);
            Cosmos::ArrayOfLongLong arrLLResult;
            dataLinkCap->getLLarray("Data", arrLLResult, 0, 0);
            VERBOSE_CHECK_EQUAL(test.llData.size(), arrLLResult.size());
            for (int idx(0), len(arrLLResult.size()); idx < len; ++idx) {
                VERBOSE_CHECK_EQUAL(test.llData[idx], arrLLResult[idx]);
            }
            break;
        }
        case DATABUFF_DOUBLE_DATA: {
            dataLinkCap->setDarray("Data", 0, test.dblData);
            Cosmos::ArrayOfDouble arrDblResult;
            dataLinkCap->getDarray("Data", arrDblResult, 0, 0);
            VERBOSE_CHECK_EQUAL(test.dblData.size(), arrDblResult.size());
            for (int idx(0), len(arrDblResult.size()); idx < len; ++idx) {
                VERBOSE_CHECK(checkClose(UTL::FloatM(test.dblData[idx]), UTL::FloatM(arrDblResult[idx]), UTL::FloatM(0.0)));
            }
            break;
        }
      }
    } //end loop capdatatest
    if (verboseLevel() >= 5)
        VERBOSE(dataBuffCap->setS("Display", ""));
}
#endif // TEST_RF_DATABUFF_CAP_AREA

#ifdef TEST_RF_DATABUFF_CAP_AREA_GUI_USAGE
TEST(RFDataBuffCapAreaGUIUsage)
{
    if (!isWDSP) {
        std::cout<<" TEST_RF_DATABUFF_CAP_AREA:  No WDSP, test skipped"<<std::endl;
        return;
    }
    PrintTestName();
    Cosmos::CapArea::Pointer dataBuffCap(Cosmos::CapArea::rootArea("")); //use the root area to make sure we stay local to our process
    dataBuffCap->setAreaName("UTL.Databuff");

    //Method 1: Get pinUidKeys and set pin uid which uniquely represents pinName and site
    Cosmos::ArrayOfInt pinUidKeys;
    dataBuffCap->getIarray("PinId.Uid", pinUidKeys, 0, 0);
    std::cout << "PinId: Cache pinUid";
    for (int udx(0), len(pinUidKeys.size()); udx < len; ++udx) {
      dataBuffCap->cacheI("PinId.Uid", pinUidKeys[udx]);
      int uidReqId (dataBuffCap->requestI("PinId.Uid"));
      int isValidReqId(dataBuffCap->requestB("PinId.Valid"));
      int pinIdNameReqId (dataBuffCap->requestS("PinId.Name"));
      int pinIdSiteReqId (dataBuffCap->requestI("PinId.SiteId"));
      int pinIdUtlReqId (dataBuffCap->requestI("PinId.UtlId"));
      std::string pinName;
      int uid, usageId, siteId, utlId, numSlices;
      bool isValid;
      dataBuffCap->retrieveS(pinIdNameReqId, pinName);
      dataBuffCap->retrieveI(uidReqId, uid);
      dataBuffCap->retrieveB(isValidReqId, isValid);
      dataBuffCap->retrieveI(pinIdSiteReqId, siteId);
      dataBuffCap->retrieveI(pinIdUtlReqId, utlId);
      std::cout << "\n  pinName," << pinName << ", uid," << uid << ", siteId," << siteId << ", utlId," << utlId << ", isValid," << isValid;
    }

    //Method 2: Get pinNames, set name, and get sites for that name
    std::cout << "\nPinId: cache name, then site";
    Cosmos::ArrayOfString pinNames;
    dataBuffCap->getSarray("PinId.Name", pinNames, 0, 0);
    for (int pdx(0), len(pinNames.size()); pdx < len; ++pdx) {
        dataBuffCap->cacheS("PinId.Name", pinNames[pdx]);
        int pinIdNameReqId (dataBuffCap->requestS("PinId.Name"));
        std::string pinName;
        dataBuffCap->retrieveS(pinIdNameReqId, pinName);
        dataBuffCap->getS("PinId.Name", pinName);
        Cosmos::ArrayOfInt sites;
        dataBuffCap->getIarray("PinId.SiteId", sites, 0, 0);
        for (int sdx(0), len(sites.size()); sdx < len; ++sdx) {
            dataBuffCap->cacheI("PinId.SiteId", sites[sdx]);
            int pinIdSiteReqId (dataBuffCap->requestI("PinId.SiteId"));
            int isValidReqId(dataBuffCap->requestB("PinId.Valid"));
            int uidReqId (dataBuffCap->requestI("PinId.Uid"));
            int pinIdUtlReqId (dataBuffCap->requestI("PinId.UtlId"));
            int uid, siteId, utlId;
            bool isValid;
            dataBuffCap->retrieveI(pinIdSiteReqId, siteId);
            dataBuffCap->retrieveB(isValidReqId, isValid);
            dataBuffCap->retrieveI(uidReqId, uid);
            dataBuffCap->retrieveI(pinIdUtlReqId, utlId);
            std::cout << "\n  pinName," << pinName << ", uid," << uid << ", siteId," << siteId << ", utlId," << utlId << ", isValid," << isValid;
        }
    }

    //How to create a new buffer
    Cosmos::ArrayOfString allBuffers;
    dataBuffCap->getSarray("AllBuffers", allBuffers, 0, 0);  //all known buffers
    std::cout << "\n\nAllBuffers (start of test):" << std::endl << "  ";
    for (int bdx(0), len(allBuffers.size()); bdx < len; ++bdx) {
        if (bdx) {
            std::cout << ", ";
        }
        std::cout << allBuffers[bdx];
    }
    std::cout << std::endl;
    //Method 1: Use PinUid
    dataBuffCap->cacheS("NamedBuffer.DataType", "DOUBLE_DATA"); //cache type
    Cosmos::ArrayOfInt pinUids; //get available pinUids.  Each pinUid uniquely represents a pinName and site
    std::cout << "PinUids:" << std::endl << "  ";
    dataBuffCap->getIarray("PinId.Uid", pinUids, 0, 0);
    for (int pdx(0), len(pinUids.size()); pdx < len; ++pdx) {
        if (pdx) {
            std::cout << ", ";
        }
        std::cout << pinUids[pdx];
    }
    std::cout << std::endl;
    dataBuffCap->cacheI("PinId.Uid", pinUids[1]); //cache chosen pinUid
    dataBuffCap->cacheS("NamedBuffer.Create", "MyNewBufDouble");
    Cosmos::CapArea::Pointer dataLinkCap(dataBuffCap->getArea("NamedBuffer.DataLink")); //do not create new CapArea::Pointers except for original dataBuffCap and this one

    int dlinkUidReqId(dataBuffCap->requestLL("NamedBuffer.DataLink.Uid"));
    int namedBufferNameReqId(dataBuffCap->requestS("NamedBuffer.Name"));
    int dataTypeReqId (dataBuffCap->requestS("NamedBuffer.DataType"));
    int namedBuffUidReqId (dataBuffCap->requestI("NamedBuffer.Uid"));
    int namedBuffUsageReqId (dataBuffCap->requestI("NamedBuffer.UsageId"));
    //The first retrieve will trigger all prior cache and request operations in one transaction with the server
    std::string bufName;
    std::string dataType;
    int namedBuffUid;
    int namedBuffUsageId;    
    dataBuffCap->retrieveS(namedBufferNameReqId, bufName);
    dataBuffCap->retrieveS(dataTypeReqId, dataType); //This is where we retrieve the dataType name
    dataBuffCap->retrieveI(namedBuffUidReqId, namedBuffUid); //This is where we retrieve the uid value
    dataBuffCap->retrieveI(namedBuffUsageReqId, namedBuffUsageId); //This is where we retrieve the usageId value
    std::cout << "Created BufName:" << bufName << std::endl;
    std::cout << " uid," << namedBuffUid << ", usageId," << namedBuffUsageId << ", dataType," << dataType << std::endl;
    int testGroupReqId(dataLinkCap->requestLL("TestGroup"));
    int availSizeReqId(dataLinkCap->requestLL("AvailableSize"));
    int arraySizeReqId(dataLinkCap->requestLL("ArraySize"));
    int numSlicesReqId(dataLinkCap->requestI("NumSlices"));
    int sliceSizeReqId(dataLinkCap->requestLL("SliceSize"));
    int dataCompleteReqId(dataLinkCap->requestB("DataComplete"));
    int uidReqId (dataLinkCap->requestI("Uid"));
    int usageIdReqId (dataLinkCap->requestI("UsageId"));    
    int pinIdNameReqId (dataBuffCap->requestS("PinId.Name"));
    int pinIdSiteReqId (dataBuffCap->requestI("PinId.SiteId"));
    int pinIdUtlReqId (dataBuffCap->requestI("PinId.UtlId"));
    std::string pinName;
    long long testGroup, availSize, arraySize, sliceSize; 
    int uid, usageId, siteId, utlId, numSlices;
    bool isDataComplete;
    dataBuffCap->retrieveS(pinIdNameReqId, pinName);
    dataLinkCap->retrieveLL(testGroupReqId, testGroup);
    dataLinkCap->retrieveLL(availSizeReqId, availSize);
    dataLinkCap->retrieveLL(arraySizeReqId, arraySize);
    dataLinkCap->retrieveLL(sliceSizeReqId, sliceSize);
    dataLinkCap->retrieveI(numSlicesReqId, numSlices);
    dataLinkCap->retrieveB(dataCompleteReqId, isDataComplete);
    dataLinkCap->retrieveI(uidReqId, uid);
    dataLinkCap->retrieveI(usageIdReqId, usageId);
    dataBuffCap->retrieveI(pinIdSiteReqId, siteId);
    dataBuffCap->retrieveI(pinIdUtlReqId, utlId);
    std::cout << "    pin," << pinName << ", site," << siteId << ", utlId," << utlId
              << ", buffer:uid," << uid << ", usageId," << usageId << ", arraySize," << arraySize
              << ", availSize," << availSize << ", numSlices," << numSlices << ", sliceSize," << sliceSize
              << ", isDataComplete," << isDataComplete << ", testGroup," << testGroup << std::endl;
    

    dataBuffCap->getSarray("AllBuffers", allBuffers, 0, 0);  //all buffers known shows new buffer
    std::cout << "AllBuffers (shows newly created buffer):" << std::endl << "  ";
    for (int bdx(0), len(allBuffers.size()); bdx < len; ++bdx) {
        if (bdx) {
            std::cout << ", ";
        }
        std::cout << allBuffers[bdx];
    }
    std::cout << std::endl;

    Cosmos::ArrayOfString activeBuffers;
    dataBuffCap->getSarray("ActiveBuffers", activeBuffers, 0, 0);  //active buffers does not have our new buffer yet
    std::cout << "ActiveBuffers (does not have new buffer yet):" << std::endl << "  ";
    for (int bdx(0), len(activeBuffers.size()); bdx < len; ++bdx) {
        if (bdx) {
            std::cout << ", ";
        }
        std::cout << activeBuffers[bdx];
    }
    std::cout << std::endl;

    //Cosmos::CapArea::Pointer dataCap(namedBuffCap->getArea("DataLink")); // ok because uidKey was set by setS(Create)
    double arrDbl[] = {1.1, -2.2, 3.3, -4.4, 5.5};
    Cosmos::ArrayOfDouble arrDblExp(arrDbl, 5, false);
    dataLinkCap->setDarray("Data", 0, arrDblExp);
    Cosmos::ArrayOfDouble arrDblResult;
    dataLinkCap->getDarray("Data", arrDblResult, 0, 0);
    std::cout << "Double Data Written: " << std::endl << "  ";
    for (int idx(0), len(arrDblResult.size()); idx < len; ++idx) {
        if (idx) {
            std::cout << ", ";
        }
        std::cout << std::setprecision(9) <<  arrDblResult[idx];
    }
    std::cout << std::endl;

    dataBuffCap->getSarray("ActiveBuffers", activeBuffers, 0, 0);  //active buffers now has new buffer
    std::cout << "ActiveBuffers (has new buffer):" << std::endl << "  ";
    for (int bdx(0), len(activeBuffers.size()); bdx < len; ++bdx) {
        if (bdx) {
            std::cout << ", ";
        }
        std::cout << activeBuffers[bdx];
    }
    std::cout << std::endl;

    if (getenv("REDDRAGON_EUT_CAPSERVER") != 0) {
        std::cout<<"Pausing for CapServer usage.  Enter anything and <CR> to terminate:";
        std::cout.flush();
        std::string dummyIn;
        std::cin>>dummyIn;
        std::cout<<"Server mode done."<<std::endl;
    }
}
#endif // TEST_RF_DATABUFF_CAP_AREA_GUI_USAGE
