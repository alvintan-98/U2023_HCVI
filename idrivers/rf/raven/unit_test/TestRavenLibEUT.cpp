//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRavenLibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-15 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace 
{
	StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
	StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
	template <typename E> EnumM<E>    EM    (E v1)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v1;                                             			return v; }
	template <typename E> EnumM<E>    EM    (E v1, E v2)        { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             			return v; }

	PinM pinTest1;
	PinM pinTest2;

	PinM p1;
	PinM p2;	
	PinM p3;	
	PinM p4;
	
	PinM p5;
	PinM p6;	
	PinM p7;	
	PinM p8;
	
	PinML p12;
	
	enum configType
	{
		INVALID,
		ODD,
		EVEN,
		BOTH
	} uconfig = INVALID;
	

	
	//Used to test new HB licensing, as per SPR 167463
   class LicenseRestriction
    {
    public:
        LicenseRestriction(int countHBF400)
        {
            IMPORT_UT_CONTEXT();

            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
		fprintf(fp, "  <feature name=\"HBF400\" count=\"%d\"/>\n", countHBF400);
                fprintf(fp, "</root>\n");
                fclose(fp);

                // Load the new FNE license restriction file:
                try
                {
			//printf("Loaded License with value %d \n", count);
                    stgcore::Licensing::LoadLicenseRestrictions("./");
                }
                catch(std::exception &e)
                {
		printf("Error loading license: %s \n", e.what());
                    //std::cout << "Exception for LTXC::Licensing::LoadLicenseRestrictions() " << e.what() << std::endl;
                    CHECK(false);
                }
            }
        }

        ~LicenseRestriction()
        {
		//printf("Deleting license restriction:");
		//system("cat license_restrictions.xml");
            system("/bin/rm -f license_restrictions.xml");
        }
    };	

    void DumpRFSetup(const char *testName, const PinML &parPins) {
        return;
        static UTL_RF_SETUP_MANAGER *rfSetupM(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
        std::cout<<" DumpRFSetup: "<<testName
                 <<" parPins: "<<parPins.GetName()
                 <<std::endl;
        if (rfSetupM)
            rfSetupM->Dump();
    }
}

#define TEST_PINS

#define TEST_DEFAULTS
#define TEST_SOURCE_CW_DEFAULTS
#define TEST_SOURCE_MOD_DEFAULTS
#define TEST_MEASURE_DEFAULTS
#define TEST_OTHER_DEFAULTS
#define TEST_INITIALIZE_DEFAULTS

#define TEST_SETUPS
#define TEST_SOURCE
#define TEST_MEASURE
#define TEST_CONSTRAINTS
#define TEST_ERRORS
#define TEST_UP_CONVERSION
#define TEST_SAMPLING_MODE

#define TEST_SWG_HSB_SEQUENCE
#define TEST_ADD_CAL_FREQ
#define TEST_RF_USER_CAL
#define TEST_HB_LICENSING
#define TEST_RF_EXTERNAL_MUX

#ifdef TEST_PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  // display test
  printf("##### Pins ########################################################\n");

  pinTest1 = "raven1";
  pinTest2 = "raven2";
  
  if (pinTest1.Valid() && pinTest2.Valid())
  uconfig = BOTH;
  else if (pinTest1.Valid() && !pinTest2.Valid())
  uconfig = ODD;
  else if (!pinTest1.Valid() && pinTest2.Valid())
  uconfig = EVEN;

  if (uconfig == ODD)
  {
  // create pins
  p1 = "raven1";
  CHECK(p1.Valid());
  p2 = "raven3";
  CHECK(p2.Valid());
  p3 = "raven5";
  CHECK(p3.Valid());
  p4 = "raven7";
  CHECK(p4.Valid());
  }
  else if (uconfig == BOTH)
  {
  // create pins
  p1 = "raven1";
  CHECK(p1.Valid());
  p2 = "raven2";
  CHECK(p2.Valid());
  p3 = "raven3";
  CHECK(p3.Valid());
  p4 = "raven4";
  CHECK(p4.Valid());
  }
  else
  {
  p1 = "raven2";
  CHECK(p1.Valid());
  p2 = "raven4";
  CHECK(p2.Valid());
  p3 = "raven6";
  CHECK(p3.Valid());
  p4 = "raven8";
  CHECK(p4.Valid());
  
  }
  
  
  
  
  p12 += p1;
  p12 += p2;
  CHECK(p12.Valid());
  
  
}
#endif

#ifdef TEST_INITIALIZE_DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Initialize)
{
	// display test
	printf("##### Initialize Defaults##########################################\n");

	PinML p34 = p3+p4;

	// initialize hardware
	RF.Initialize();

	// check source defaults (have to create a setup)
	printf("----- Source  -----------------------------------------------------\n");
	CHECK(RF.GetSourceLevel(p1)	== 0.0);
	CHECK(RF.GetSourceFrequency(p1)	== 0.0);
	CHECK(RF.GetSourceConnectState(p1)	== EnumS<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetModulationState(p1) == BoolS(false));
	CHECK(RF.GetSourceLevelOffset(p1) == 0.0);
	CHECK(RF.GetSourceNoiseFrequency(p1) == 0.0);
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));

	// check source modulation defaults (need a setup)
	printf("----- Modulation  -------------------------------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
	RF.EnableModulation(p1);
	CHECK(RF.GetAWGQInversion(p1, RF_MODULATION_I) 									== EnumS<DSP_Q_INVERSION>(DSP_Q_NORMAL));
 	CHECK(RF.GetAWGGain(p1, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FloatS(1));
	CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_1, RF_MODULATION_I)		== BoolS(false));
	CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_2, RF_MODULATION_I) 		== BoolS(false));
	CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_ALL, RF_MODULATION_I)	== BoolS(false));
	CHECK(RF.GetAWGUpconversionMode(p1, RF_MODULATION_I) 						== BoolS(false));
	RF.DisableModulation(p1);
	RF.DeleteSetup("setup");
	
	
	// check measure defaults
	printf("----- Measure  ----------------------------------------------------\n");
	CHECK(RF.GetMeasureMode(p34) == EnumS<RF_MEASURE_MODE>(RF_SCALAR));
	CHECK(RF.GetMeasureLevel(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureFrequency(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureResolutionBandwidth(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureAverages(p34) == UnsignedS(1));
	CHECK(RF.GetMeasureAverageMode(p34) == EnumS<RF_AVERAGE_MODE>(RF_AVERAGE_UTP));
	CHECK(RF.GetMeasureLOOffset(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureFilterFrequency(p34) == FloatS(0.0));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
	CHECK(RF.GetMeasureOccupiedBandwidth(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureSampleRate(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureSamples(p34) == UnsignedS(1));
	CHECK(RF.GetDigitizerPrecision(p34) == EnumS<RF_PRECISION>(RF_LOW_PRECISION));
	CHECK(RF.GetDigitizerCarrier(p34) == FloatS(0.0));
	CHECK(RF.GetDigitizerLOFrequency(p34) == FloatS(0.0));
	CHECK(RF.GetDigitizerIFFrequency(p34) == FloatS(0.0));
	CHECK(RF.GetDigitizerLoops(p34) == UnsignedS(1));
	CHECK(RF.GetMeasureNoiseSourceFrequency(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureNoiseDUTGain(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureSequenceMode(p34) == EnumS<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL));
	CHECK(RF.GetMeasureVectorWait(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureIFFrequency(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureBin(p34) == UnsignedS(1));
	CHECK(RF.GetMeasureLOFrequency(p34) 					== FloatS(0.0));
	CHECK(RF.GetMeasureLevelOffset(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureRFGain(p34) == FloatS(0.0));
	CHECK(RF.GetMeasureIFGain(p34) == FloatS(0.0));
	CHECK(RF.GetInvalidMeasureValue(p34) == FloatS(UTL_FAIL_VALUE));
	CHECK(RF.GetQuietMode() == false);
	CHECK(RF.GetPathMode(p34) == EnumS<RF_PATH_MODE>(RF_PATH_NORMAL));
	CHECK(RF.GetIFOutputConnectState(p34) == EnumS<CONNECT_STATE>(CONNECT_OFF));
}
#endif


#ifdef TEST_DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Defaults)
{
	printf("##### Post-Setup Defaults #############################################\n");

	#ifdef TEST_SOURCE_CW_DEFAULTS
		printf("----- Source CW  --------------------------------------------------\n");
		RF.DefineSetup("setup", p1, RF_SOURCE_CW);
		RF.ResolveSetup("setup");	
		
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_1, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_2, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_ALL, RF_MODULATION_I) == BoolS(false));		
		CHECK(RF.GetAWGSamplingMode(p1, RF_MODULATION_I) == EnumS<RF_SAMPLING_MODE>(RF_SAMPLING_AUTO));
		CHECK(RF.GetModulationState(p1) == BoolS(false));
		
        DumpRFSetup("RF-setup sourceCW", p1);
		CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
		CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetSourceFrequency(p1) == FloatS(0.0));
		CHECK(RF.GetSourceLevel(p1) == FloatS(0.0));
		CHECK(RF.GetSourceLevelOffset(p1) == FloatS(0.0));
		CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetSourceNoiseFrequency(p1) == FloatS(0.0));

		RF.DeleteSetup("setup");
	#endif


	#ifdef TEST_SOURCE_MOD_DEFAULTS
		printf("----- Source Mod  ------------------------------------------------\n");
		RF.DefineSetup("setup", p1, RF_SOURCE_MOD);
		RF.ResolveSetup("setup");
        DumpRFSetup("RF-setup sourceMod", p1);
		
		CHECK(RF.GetAWGCarrier(p1, RF_MODULATION_I) == FloatS(0.0));
		CHECK(RF.GetAWGCommonModeOffset(p1, RF_MODULATION_I) == FloatS(0.0));		
		CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_I) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetAWGGain(p1, DSP_ANALOG_GAIN, RF_MODULATION_I) == FloatS(1.0));
		CHECK(RF.GetAWGGain(p1, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FloatS(1.0));
		CHECK(RF.GetAWGInterpolationRatio(p1, RF_MODULATION_I) == UnsignedS(1));
		
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_1, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_2, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_ALL, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetAWGQInversion(p1, RF_MODULATION_I) == EnumS<DSP_Q_INVERSION>(DSP_Q_NORMAL));
		CHECK(RF.GetAWGSamplingMode(p1, RF_MODULATION_I) == EnumS<RF_SAMPLING_MODE>(RF_SAMPLING_AUTO));
		CHECK(RF.GetAWGUpconversionMode(p1, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetModulationState(p1) == BoolS(false));
		CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
		CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetSourceFrequency(p1) == FloatS(0.0));
		CHECK(RF.GetSourceLevel(p1) == FloatS(0.0));
		CHECK(RF.GetSourceLevelOffset(p1) == FloatS(0.0));
		CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetSourceNoiseFrequency(p1) == FloatS(0.0));

		RF.DeleteSetup("setup");
	#endif

	#ifdef TEST_MEASURE_DEFAULTS
	printf("----- Measure  -----------------------------------------------------\n");
		RF.DefineSetup("setup", p2, RF_MEASURE);
		RF.ResolveSetup("setup");
        DumpRFSetup("RF-setup measure", p1);

		CHECK(RF.GetDigitizerCarrier(p2) == FloatS(0.0));
		CHECK_EQUAL( RF.GetDigitizerConverterRate(p2), FloatS(200.0e6));
		CHECK(RF.GetDigitizerDecimationRatio(p2) == UnsignedS(1));
		CHECK(RF.GetDigitizerFilterFrequency(p2) == FloatS(0.0));
		CHECK(RF.GetDigitizerIFFrequency(p2) == FloatS(0.0));
		CHECK(RF.GetDigitizerLOFrequency(p2) == FloatS(0.0));
		CHECK(RF.GetDigitizerLoops(p2) == UnsignedS(1));
		CHECK(RF.GetDigitizerPrecision(p2) == EnumS<RF_PRECISION>(RF_LOW_PRECISION));
		CHECK(RF.GetIFOutputConnectState(p2) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetInvalidMeasureValue(p2) == FloatS(UTL_FAIL_VALUE));
		CHECK(RF.GetMeasureAverageMode(p2) == EnumS<RF_AVERAGE_MODE>(RF_AVERAGE_UTP));
		CHECK(RF.GetMeasureAverages(p2) == UnsignedS(1));
		CHECK(RF.GetMeasureBin(p2) == UnsignedS(1));
		CHECK(RF.GetMeasureFilterFrequency(p2) == FloatS(0.0));
		CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
		CHECK(RF.GetMeasureFrequency(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureIFFrequency(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureIFGain(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureLOFrequency(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureLOOffset(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureLevel(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureLevelOffset(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureMode(p2) == EnumS<RF_MEASURE_MODE>(RF_SCALAR));
		CHECK(RF.GetMeasureNoiseDUTGain(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureNoiseSourceFrequency(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureOccupiedBandwidth(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureRFGain(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureResolutionBandwidth(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureSampleRate(p2) == FloatS(0.0));
		CHECK(RF.GetMeasureSamples(p2) == UnsignedS(1));
		CHECK(RF.GetMeasureSequenceMode(p2) == EnumS<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL));
		CHECK(RF.GetMeasureVectorWait(p2) == FloatS(0.0));
		CHECK(RF.GetPathMode(p2) == EnumS<RF_PATH_MODE>(RF_PATH_NORMAL));
		CHECK(RF.GetTriggerDelay(p2) == FloatS(0.0));

		RF.DeleteSetup("setup");
	#endif

	#ifdef TEST_OTHER_DEFAULTS
		printf("----- Other  ---------------------------------------------------\n");
		CHECK(RF.GetAutoCalLoadBoardConnectionMode(p1) == EnumS<RF_AUTOCAL_CONNECT_MODE>(RF_AUTOCAL_DISCONNECTED));
		CHECK(RF.GetAutoCalLoadBoardConnectionMode(p1, p2) == EnumS<RF_AUTOCAL_CONNECT_MODE>(RF_AUTOCAL_DISCONNECTED));
		CHECK(RF.GetAutoCalLoadBoardSerial() == "");
		CHECK(RF.GetAutoCalLoadBoardType() == RF_AUTOCAL_32);
		CHECK(RF.GetQuietMode() == false);
		CHECK(RF.GetTimeout() == 1.0);
	#endif
}
#endif


#ifdef TEST_SETUPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SETUPS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Setups)
{
  // display test
  printf("##### Setups ######################################################\n");

  // defaults
  printf("----- Defaults ----------------------------------------------------\n");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  CHECK(RF.GetSetups() == UTL_VOID);

  IntS setupNum = 0;

  // add source setup
  printf("----- Add Source --------------------------------------------------\n");
  RF.DefineSetup("src", p1, RF_SOURCE_CW);
  RF.ResolveSetup("src");
  DumpRFSetup("src sourceCW", p1);

  setupNum = RF.GetCurrentSetupID( RF_SETUP_SRC );
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  CHECK(RF.GetSetups() == S1D("src"));
  CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p1) == RF_DEFAULT_MODE);
  RF.SelectSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);

  // add measure setup
  printf("----- Add Measure -------------------------------------------------\n");
  RF.DefineSetup("msr", p2, RF_MEASURE);
  ++setupNum;
  RF.ResolveSetup("msr");
  DumpRFSetup("msr measure", p2);

  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "msr");
  CHECK_EQUAL( setupNum - 1, RF.GetCurrentSetupID( RF_SETUP_SRC ) );
  CHECK_EQUAL( setupNum, 	 RF.GetCurrentSetupID( RF_SETUP_MSR ) );

  CHECK(RF.GetSetups() == S1D("src", "msr"));
  CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
  CHECK(RF.GetSetupMode(p2) == RF_MEASURE);

  // remove setups
  printf("----- Remove Setups -----------------------------------------------\n");
  RF.DeleteSetup("msr");
  CHECK(RF.GetSetups() == S1D("src"));
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  printf("----- Remove Source -----------------------------------------------\n");
  RF.DeleteSetup("src");
  CHECK(RF.GetSetups() == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  
  
  //add split source setup
  printf("----- Add Split Source --------------------------------------------\n");
  RF.DefineSetup("srcsplit", p1, RF_SOURCE_CW, RF_GEN_SPLIT);
  ++setupNum;
  RF.ResolveSetup("srcsplit");
  RF.SelectSetup("srcsplit");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "srcsplit");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p1) == RF_GEN_SPLIT);
  
  printf("----- Remove Split Source -----------------------------------------\n");
  RF.DeleteSetup("srcsplit");
  CHECK(RF.GetSetups() == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);

  // add source/measure setup
  printf("----- Source/Measure Setup ----------------------------------------\n");
  RF.DefineSetup("srcmsr", p1, RF_SOURCE_CW);
  RF.DefineSetup("srcmsr", p2, RF_MEASURE);
  ++setupNum;
  RF.ResolveSetup("srcmsr");
  DumpRFSetup("srcmsr sourceCW&measure", p1+p2);

  CHECK_EQUAL( setupNum, RF.GetCurrentSetupID( RF_SETUP_SRC ) );
  CHECK_EQUAL( setupNum, RF.GetCurrentSetupID( RF_SETUP_MSR ) );
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "srcmsr");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "srcmsr");
  CHECK(RF.GetSetups() == S1D("srcmsr"));
  CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p1) == RF_DEFAULT_MODE);
  CHECK(RF.GetSetupMode(p2) == RF_MEASURE);
  CHECK(RF.GetResourceMode(p2) == RF_DEFAULT_MODE);

  // remove source/measure setup
  printf("----- Remove Source/Measure ---------------------------------------\n");
  RF.DeleteSetup("srcmsr");
  CHECK(RF.GetSetups() == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
}
#endif

#ifdef TEST_SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
	// display test
	printf("##### Source  #####################################################\n");

	// CW setup
	printf("----- CW Source ---------------------------------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");
    DumpRFSetup("setup sourceCW", p1);

	CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
	CHECK(RF.GetResourceMode(p1) == RF_DEFAULT_MODE);

	RF.SetSource(p1, -1.2, 1.25e10);
	CHECK(RF.GetSourceLevel(p1) == FloatS(-1.2));
	CHECK(RF.GetSourceFrequency(p1) == FloatS(1.25e10));
	CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetPathMode(p1) == EnumS<RF_PATH_MODE>(RF_PATH_NORMAL));
	RF.SetSourceLevelOffset(p1, 1.2);
	CHECK(RF.GetSourceLevelOffset(p1) == FloatS(1.2));
	RF.SetPathMode(p1, RF_PATH_LOCKED);
	CHECK(RF.GetPathMode(p1) == EnumS<RF_PATH_MODE>(RF_PATH_LOCKED));
	RF.SetPathMode(p1, RF_PATH_NORMAL);
	CHECK(RF.GetPathMode(p1) == EnumS<RF_PATH_MODE>(RF_PATH_NORMAL));

	RF.DeleteSetup("setup");
	
	
    // CW setup
	printf("----- Split Source ------------------------------------------------\n");
    RF.DefineSetup("splitsrc", p12, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("splitsrc");
	
    CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
	CHECK(RF.GetResourceMode(p12) == RF_GEN_SPLIT);
	
	RF.SetSource(p12, -1.2, 1.25e10);
    CHECK(RF.GetSourceFrequency(p12) == FloatS(1.25e10));
	CHECK(RF.GetSourceConnectState(p12) == EnumS<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetPathMode(p12) == EnumS<RF_PATH_MODE>(RF_PATH_NORMAL));
	
	RF.DeleteSetup("splitsrc");

	// noise setup
	printf("----- Source Noise ------------------------------------------------\n");
	RF.DefineSetup("src", p1, RF_SOURCE_CW);
	RF.ResolveSetup("src");
    DumpRFSetup("src sourceCW", p1);

	RF.SetSource(p1, -10.0, 1.25e10);
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_ON));
	RF.DefineSetup("src", p1, RF_SOURCE_NOISE);
	RF.ResolveSetup("src");
    DumpRFSetup("src sourceNoise", p1);

	RF.SetSourceNoise(p1, 1.25e10);
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	RF.SetNoiseSource(p1, RF_NOISE_ON);
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_ON));
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_ON));
	RF.SetNoiseSource(p1, RF_NOISE_OFF);
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_ON));
	RF.SetNoiseSource(p1, RF_NOISE_ON);
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_ON));
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_ON));
	RF.DefineSetup("src", p1, RF_SOURCE_CW);
	RF.ResolveSetup("src");
    DumpRFSetup("src sourceCW", p1);

	RF.SetSource(p1, -10.0, 1.25e10);
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_ON));
	RF.DeleteSetup("src");

	// modulation setup
	printf("----- Modulation --------------------------------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
    DumpRFSetup("setup sourceMod", p1);

	CHECK(RF.GetSetupMode(p1) == RF_SOURCE_MOD);
	RF.SetSource(p1, -1.2, 1.25e10);
	RF.EnableModulation(p1);
	CHECK(RF.GetModulationState(p1) == BoolS(true));
	RF.DisableModulation(p1);
	CHECK(RF.GetModulationState(p1) == BoolS(false));
	RF.ConnectAWG(p1, RF_MODULATION_I);
	CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_I) == EnumS<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_Q) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	RF.DisconnectAWG(p1);
	CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_I) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_Q) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	//CHECK(RF.GetAWGCarrier(p1, RF_MODULATION_I) == FloatS(5e9)); Always 0- also commented out in RF32
	//added 0 version below for now
	CHECK(RF.GetAWGCarrier(p1, RF_MODULATION_I) == FloatS(0));
	CHECK(RF.GetAWGQInversion(p1, RF_MODULATION_I) == EnumS<DSP_Q_INVERSION>(DSP_Q_NORMAL));

	printf("----- Waveforms ---------------------------------------------------\n");
	RF.DefineWaveform("wave", p1, 100e6, 20e6, RF_MODULATION_I_Q);
	CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FloatS(100e6));
	CHECK_CLOSE( FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6 );
	RF.SetWaveformSampleRate("wave", 80e6, RF_MODULATION_I);
	CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FloatS(80e6));
	RF.SetWaveformFilterFrequency("wave", 25e6, RF_MODULATION_I);
	CHECK_CLOSE(FloatM(25e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6);
	CHECK_CLOSE(FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_Q), 1e-6);
	CHECK(RF.GetWaveformMaxVoltage("wave", RF_MODULATION_I) == FloatS(1.0));
	CHECK(RF.GetWaveformModulationMode("wave") == RFModulationModeM(RF_MODULATION_I_Q));
	RF.DeleteWaveform("wave");
	RF.DefineComplexWaveform("wave", p1, 100e6, 20e6, RF_MODULATION_I_Q);
	RF.DeleteWaveform("wave");
	RF.DefineSineWaveform("wave", p1, 20e6, 1e3, 0.1, RF_MODULATION_I_Q);
	CHECK_CLOSE(FloatM(1e3), RF.GetWaveformFrequency("wave", RF_MODULATION_I), 1e-6);
	CHECK_CLOSE(FloatM(0.1), RF.GetWaveformPhase    ("wave", RF_MODULATION_I), 1e-6);
	RF.DeleteWaveform("wave");

	printf("----- Markers -----------------------------------------------------\n");
	RF.DefineWaveform("wave", p1, 100e6, 20e6, RF_MODULATION_I);
	FloatM1D data(16);
	RF.LoadWaveform("wave", data, UTL_VOID, RF_TONE_1);
	UnsignedS2D	markerData(2, 2, 0);
	markerData[ 0 ][ 0 ] = 4;
	RF.LoadAWGMarkers( "wave", p1, markerData, true, RF_MODULATION_I, RF_TONE_1 );  
	RF.ClearAWGMarker( "wave", p1, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1 );  
	RF.DeleteWaveform("wave");
	RF.DeleteSetup("setup");
	
	printf("----- Constant VSWR Performance (SPR177609)------------------------\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_CW);
	RF.ResolveSetup("setup");

	CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
	CHECK(RF.GetResourceMode(p1) == RF_DEFAULT_MODE);
    
    	//constant VSWR with fixed port DSA
	RF.SetSource(p1, -1.2, 1.25e10, RF_PERFORMANCE_CONSTANT_VSWR);
	
	CHECK(RF.GetSourceLevel(p1) == FloatS(-1.2));
	CHECK(RF.GetSourceFrequency(p1) == FloatS(1.25e10));
	
	//constant VSWR with fixed port DSA + HIGH SNR
	RF.SetSource(p1, -1.2, 1.25e10, (RF_PERFORMANCE)(RF_PERFORMANCE_CONSTANT_VSWR | RF_PERFORMANCE_HIGH_SNR));
	
	CHECK(RF.GetSourceLevel(p1) == FloatS(-1.2));
	CHECK(RF.GetSourceFrequency(p1) == FloatS(1.25e10));
		
	RF.DeleteSetup("setup");
		
}
#endif

#ifdef TEST_MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Measure)
{
  printf("##### Measure #####################################################\n");

	BoolM bs;   
	BoolM1D bm1d;
	FloatM fm;
	FloatM1D fm1d, fm1d1;
	FloatM1D ft, ff, ftd, ffd, fth, ffh, ftu, ffu, ftny, ffny, ftnt, ffnt, ft1, ff1, ft2, ff2;
	FloatM1D f1, f2, fny, fnt;

	printf("----- SetMeasure --------------------------------------------------\n");
	RF.DefineSetup("msr", p2, RF_MEASURE);
	RF.ResolveSetup("msr");
    DumpRFSetup("msr measure", p2);

	RF.SetMeasure(p2, RF_REFLECTED, -10.0, 12.5e9, 30.0e3, 4, RF_AVERAGE_UTP);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(245.76e6, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(64, RF.GetDigitizerDecimationRatio(p2));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p2));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(4, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(37, RF.GetMeasureBin(p2));
	CHECK_EQUAL(45e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(12.5e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(12.5e9+1.11e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-10.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(30e3, RF.GetMeasureResolutionBandwidth(p2));
	CHECK_EQUAL(3.84e6, RF.GetMeasureSampleRate(p2));
	CHECK_EQUAL(128, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p2);
	RF.Wait(p2);
	RF.ReadCalFactorsRF(p2, fm); 
  CHECK_EQUAL(0.0, fm);
  RF.ReadCalFactorsIF(p2, fm1d1);
  CHECK_EQUAL(FloatM1D(258, 0.0), fm1d1);
  RF.ReadCalFactorsIF(p2, 1.11e6, fm);
  CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p2, bs, UTL_VOID); 
	CHECK_EQUAL(false, bs);
	RF.ReadPower(p2, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadPowerUser(p2, 1.11e6, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadPowerUser(p2, 1.11e6, 1e3, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadTimeDomain(p2, RF_DATA_CALIBRATED, ft, UTL_VOID);
	RF.ReadTimeDomain(p2, 2, 5, RF_DATA_CALIBRATED, ft, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_FFT, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_POWER_FFT, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_LOG_DBM, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_LOG_DBC, RF_DATA_CALIBRATED, ff, UTL_VOID);

	printf("----- SetMeasure (DDC) --------------------------------------------\n");
	RF.SetMeasure(p2, RF_SCALAR, -20.0, 12.5e9, 0.0, 256, RF_AVERAGE_POWER);
	RF.Prepare();
	CHECK_EQUAL(1.101e6, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(180387840, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(256, RF.GetDigitizerDecimationRatio(p2));       
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(1.101e6, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p2));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(256, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(0, RF.GetMeasureBin(p2));
	CHECK_EQUAL(45e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(12.5e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(1.101e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(12.5e9+1.101e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(1.101e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-20.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_SCALAR, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(44.040e3, RF.GetMeasureResolutionBandwidth(p2)); 
	CHECK_EQUAL(704.640e3, RF.GetMeasureSampleRate(p2));         
	CHECK_EQUAL(16, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p2);
	RF.ReadCalFactorsRF(p2, fm); 
  CHECK_EQUAL(0.0, fm);
  RF.ReadCalFactorsIF(p2, fm1d1);
  CHECK_EQUAL(FloatM1D(258, 0.0), fm1d1);
  RF.ReadCalFactorsIF(p2, 1.101e6, fm);
  CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p2, bs, UTL_VOID); 
	CHECK_EQUAL(false, bs);
	RF.ReadPower(p2, fm, UTL_VOID); 
	RF.ReadPowerUser(p2, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p2, RF_DATA_CALIBRATED, ftd, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_LOG_DBM, RF_DATA_CALIBRATED, ffd, UTL_VOID);

	printf("----- SetMeasureUser / SetDigitizer RF_FILTER_LOW_PASS ------------\n");
	RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -20e6, RF_FILTER_LOW_PASS, 44e6);
	RF.SetDigitizer(p2, 81.92e6, 8192, 19e6, RF_LOW_PRECISION, 2, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(163.84e6, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(2, RF.GetDigitizerDecimationRatio(p2));
	CHECK_EQUAL(19e6, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p2));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(2, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(2000, RF.GetMeasureBin(p2));
	CHECK_EQUAL(45e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(13.3e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(20e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(13.3e9-20e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(-20e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-14.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p2));
	CHECK_EQUAL(81.92e6, RF.GetMeasureSampleRate(p2));
	CHECK_EQUAL(8192, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p2);
	RF.ReadCalFactorsRF(p2, fm); 
  CHECK_EQUAL(0.0, fm);
  RF.ReadCalFactorsIF(p2, fm1d1);
  CHECK_EQUAL(FloatM1D(258, 0.0), fm1d1);
  RF.ReadCalFactorsIF(p2, 20e6, fm);
  CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p2, bs, UTL_VOID); 
	CHECK_EQUAL(false, bs);
	RF.ReadPower(p2, fm, UTL_VOID); 
	RF.ReadPowerUser(p2, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p2, RF_DATA_CALIBRATED, ftu, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_LOG_DBM, RF_DATA_CALIBRATED, ffu, UTL_VOID);

	printf("----- SetMeasureUser / SetDigitizer RF_FILTER_HIGH_PASS -----------\n");
	RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -20e6, RF_FILTER_HIGH_PASS, 190e6);
	RF.SetDigitizer(p2, 81.92e6, 8192, 19e6, RF_LOW_PRECISION, 2, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(163.84e6, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(2, RF.GetDigitizerDecimationRatio(p2));
	CHECK_EQUAL(19e6, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p2));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(2, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(2000, RF.GetMeasureBin(p2));
	CHECK_EQUAL(180e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_HIGH_PASS, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(13.3e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(20e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(13.3e9-20e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(-20e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-14.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p2));
	CHECK_EQUAL(81.92e6, RF.GetMeasureSampleRate(p2));
	CHECK_EQUAL(8192, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p2);
	RF.ReadCalFactorsRF(p2, fm); 
  CHECK_EQUAL(0.0, fm);
  RF.ReadCalFactorsIF(p2, fm1d1);
  CHECK_EQUAL(FloatM1D(258, 0.0), fm1d1);
  RF.ReadCalFactorsIF(p2, 20e6, fm);
  CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p2, bs, UTL_VOID); 
	CHECK_EQUAL(false, bs);
	RF.ReadPower(p2, fm, UTL_VOID); 
	RF.ReadPowerUser(p2, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p2, RF_DATA_CALIBRATED, ftu, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_LOG_DBM, RF_DATA_CALIBRATED, ffu, UTL_VOID);

	printf("----- SetMeasureUser / SetDigitizer RF_FILTER_NONE ----------------\n");
	RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -20e6, RF_FILTER_NONE, 800e6);
	RF.SetDigitizer(p2, 81.92e6, 8192, 19e6, RF_LOW_PRECISION, 2, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(163.84e6, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(2, RF.GetDigitizerDecimationRatio(p2));
	CHECK_EQUAL(19e6, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p2));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(2, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(2000, RF.GetMeasureBin(p2));
	CHECK_EQUAL(800e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_NONE, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(13.3e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(20e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(13.3e9-20e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(-20e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-14.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p2));
	CHECK_EQUAL(81.92e6, RF.GetMeasureSampleRate(p2));
	CHECK_EQUAL(8192, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p2);
	RF.ReadCalFactorsRF(p2, fm); 
  CHECK_EQUAL(0.0, fm);
  RF.ReadCalFactorsIF(p2, fm1d1);
  CHECK_EQUAL(FloatM1D(258, 0.0), fm1d1);
  RF.ReadCalFactorsIF(p2, 20e6, fm);
  CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p2, bs, UTL_VOID); 
	CHECK_EQUAL(false, bs);
	RF.ReadPower(p2, fm, UTL_VOID); 
	RF.ReadPowerUser(p2, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p2, RF_DATA_CALIBRATED, ftu, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_LOG_DBM, RF_DATA_CALIBRATED, ffu, UTL_VOID);
/*
	printf("----- SetMeasureNoiseYFactor --------------------------------------\n");
	RF.SetMeasureNoiseYFactor(p2, 14.0e9, 12.5e9, p1, 0.25, 4);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(196.608e6, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(8, RF.GetDigitizerDecimationRatio(p2));
	CHECK_EQUAL(21e6, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(8, RF.GetDigitizerLoops(p2));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(4, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(833, RF.GetMeasureBin(p2));
	CHECK_EQUAL(45e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(14.0e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(4.998e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(14.0e9+4.998e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(4.998e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-200.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_SCALAR, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.25, RF.GetMeasureNoiseDUTGain(p2));
	CHECK_EQUAL(1.25e10, RF.GetMeasureNoiseSourceFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(6e3, RF.GetMeasureResolutionBandwidth(p2));
	CHECK_EQUAL(24.576e6, RF.GetMeasureSampleRate(p2));
	CHECK_EQUAL(4096, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p2);
	RF.ReadPower(p2, fm, UTL_VOID); 
	RF.ReadPowerUser(p2, 1.11e6, fm, UTL_VOID);
	RF.ReadPowerUser(p2, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p2, RF_DATA_CALIBRATED, ftny, UTL_VOID);
	RF.ReadFrequencyDomain(p2, RF_LOG_DBM, RF_DATA_CALIBRATED, ffny, UTL_VOID);
 
 */
 
    FloatM1D spar1d(8);
    FloatM2D spar2d(1, 8);
	RF.SetMeasureNoiseYFactor(p2, 14.0e9, 12.5e9, p1, 0.25, spar1d, 4);
	RF.SetMeasureNoiseYFactor(p2, FloatM1D(1, 14.0e9), FloatM1D(1, 12.5e9), p1, FloatM1D(1, 0.5), spar2d, 4);
	// FIX RF.ReadNoise(p2, fny, UTL_VOID);




	printf("----- SetMeasureNoiseTermination ----------------------------------\n");
	RF.SetMeasureNoiseTermination(p2, 13.9e9, p1, 0.5, 16);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(204.8e6, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(2, RF.GetDigitizerDecimationRatio(p2));
	CHECK_EQUAL(45e6, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(16, RF.GetDigitizerLoops(p2));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(16, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(5625, RF.GetMeasureBin(p2));
	CHECK_EQUAL(45e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(13.9e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(22.5e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(13.9225e9, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(22.5e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-200.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_SCALAR, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.5, RF.GetMeasureNoiseDUTGain(p2));
	CHECK_EQUAL(1.39e10, RF.GetMeasureNoiseSourceFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(4e3, RF.GetMeasureResolutionBandwidth(p2));
	CHECK_EQUAL(102.4e6, RF.GetMeasureSampleRate(p2));
	CHECK_EQUAL(25600, RF.GetMeasureSamples(p2));



	printf("----- Noise Term Start Measure ------------------------------------\n");
        RF.StartMeasure(p2);


	printf("----- Noise Term Read Power -------------------------------------\n");
	//RF.ReadPower(p2, fm, UTL_VOID); 


	printf("----- Noise Term Read Power User 1 --------------------------------\n");
	RF.ReadPowerUser(p2, 1.11e6, fm, UTL_VOID);


	printf("----- Noise Term Read Power User 2 --------------------------------\n");
	RF.ReadPowerUser(p2, 1.11e6, 1e3, fm, UTL_VOID);




	printf("----- Noise Read Time Domain --------------------------------------\n");
        RF.ReadTimeDomain(p2, RF_DATA_CALIBRATED, ftnt, UTL_VOID);
    printf("----- Noise Read Freq Domain --------------------------------------\n");
	RF.ReadFrequencyDomain(p2, RF_LOG_DBM, RF_DATA_CALIBRATED, ffnt, UTL_VOID);

    printf("----- Set measure Noise Term FloatM -------------------------------\n");
	RF.SetMeasureNoiseTermination(p2, 13.9e9, p1, 0.5, spar1d, 16);

    printf("----- Set measure Noise Term FloatM1D -----------------------------\n");
	RF.SetMeasureNoiseTermination(p2, FloatM1D(1, 13.9e9), p1, FloatM1D(1, 0.5), spar1d, 16);
	// FIX RF.ReadNoise(p2, fnt, UTL_VOID);

	printf("----- 1 Port Vector Measure ---------------------------------------\n");
	RF.DefineSetup("msr", p2, RF_MEASURE_VECTOR);
	RF.ResolveSetup("msr");
    DumpRFSetup("msr measureVec", p2);

	RF.SetMeasure1PortVector(p2, -12, 13.5e9, 30e3, 128);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p2));
	CHECK_EQUAL(245.76e6, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(64, RF.GetDigitizerDecimationRatio(p2));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(2, RF.GetDigitizerLoops(p2));                       // Expected 2 but was 128
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(128, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(37, RF.GetMeasureBin(p2));
	CHECK_EQUAL(45e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(13.5e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(13.5e9-1.11e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(-1.11e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-12.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(30e3, RF.GetMeasureResolutionBandwidth(p2));
	CHECK_EQUAL(3.84e6, RF.GetMeasureSampleRate(p2));
	CHECK_EQUAL(128, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p2);
	//FloatM2D fr1pv;
	//RF.Read1PortVector(p2, RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, fr1pv, UTL_VOID);
	RF.DeleteSetup("msr");

	printf("----- 2 Port Vector Measure ---------------------------------------\n");
	RF.DefineSetup("msr", p1, p2, RF_MEASURE_VECTOR);
	RF.ResolveSetup("msr");
    DumpRFSetup("msr measureVec", p1+p2);

	RF.SetMeasure2PortVector(p1, p2, -15, 13.3e9, 0.0, 8);
	RF.Prepare();

	CHECK_EQUAL(1.101e6, RF.GetDigitizerCarrier(p2));
    CHECK_EQUAL(180387840, RF.GetDigitizerConverterRate(p2));
	CHECK_EQUAL(256, RF.GetDigitizerDecimationRatio(p2));   
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p2));
	CHECK_EQUAL(1.101e6, RF.GetDigitizerLOFrequency(p2));
	CHECK_EQUAL(4, RF.GetDigitizerLoops(p2));                      
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p2));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p2));
	CHECK_EQUAL(8, RF.GetMeasureAverages(p2));
	CHECK_EQUAL(0, RF.GetMeasureBin(p2));
	CHECK_EQUAL(800e6, RF.GetMeasureFilterFrequency(p2));
	CHECK_EQUAL(RF_FILTER_NONE, RF.GetMeasureFilterType(p2));
	CHECK_EQUAL(13.3e9, RF.GetMeasureFrequency(p2));
	CHECK_EQUAL(1.101e6, RF.GetMeasureIFFrequency(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p2));
	CHECK_EQUAL(13.3e9-1.101e6, RF.GetMeasureLOFrequency(p2));
	CHECK_EQUAL(-1.101e6, RF.GetMeasureLOOffset(p2));
	CHECK_EQUAL(-15.0, RF.GetMeasureLevel(p2));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p2));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p2));
	CHECK_EQUAL(44.040e3, RF.GetMeasureResolutionBandwidth(p2));     
	CHECK_EQUAL(704.640e3, RF.GetMeasureSampleRate(p2));          
	CHECK_EQUAL(16, RF.GetMeasureSamples(p2));
	RF.StartMeasure(p1);
	//FloatM2D fr2pv;
	//RF.Read2PortVector(p1, p2, RF_VECTOR_POLAR, RF_DATA_CALIBRATED, fr2pv, UTL_VOID);
	RF.DeleteSetup("msr");

	printf("----- SetMeasure PinML --------------------------------------------\n");
	PinML msr = p3+p4;
	RF.DefineSetup("msr", msr, RF_MEASURE);
	RF.ResolveSetup("msr");
    DumpRFSetup("msr measure", msr);

	RF.SetMeasure(msr, RF_REFLECTED, -10.0, 12.5e9, 30.0e3, 4, RF_AVERAGE_UTP);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(msr));
	CHECK_EQUAL(245.76e6, RF.GetDigitizerConverterRate(msr));
	CHECK_EQUAL(64, RF.GetDigitizerDecimationRatio(msr));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(msr));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(msr));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(msr));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(msr));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(msr));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(msr));
	CHECK_EQUAL(4, RF.GetMeasureAverages(msr));
	CHECK_EQUAL(37, RF.GetMeasureBin(msr));
	CHECK_EQUAL(45e6, RF.GetMeasureFilterFrequency(msr));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(msr));
	CHECK_EQUAL(12.5e9, RF.GetMeasureFrequency(msr));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(msr));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(msr));
	CHECK_EQUAL(12.5e9+1.11e6, RF.GetMeasureLOFrequency(msr));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(msr));
	CHECK_EQUAL(-10.0, RF.GetMeasureLevel(msr));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(msr));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(msr));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(msr));
	CHECK_EQUAL(30e3, RF.GetMeasureResolutionBandwidth(msr));
	CHECK_EQUAL(3.84e6, RF.GetMeasureSampleRate(msr));
	CHECK_EQUAL(128, RF.GetMeasureSamples(msr));
	RF.StartMeasure(msr);
	RF.Wait(msr);
	RF.ReadCalFactorsRF(msr[0], fm); 
  CHECK_EQUAL(0.0, fm);
	RF.ReadCalFactorsRF(msr[1], fm); 
  CHECK_EQUAL(0.0, fm);
  RF.ReadCalFactorsIF(msr[0], fm1d1);
  CHECK_EQUAL(FloatM1D(258, 0.0), fm1d1);
  RF.ReadCalFactorsIF(msr[1], 1.11e6, fm);
  CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(msr, bm1d, UTL_VOID); 
	CHECK_EQUAL(false, bm1d);
	RF.ReadPower(msr, fm1d, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm1d);
	RF.ReadPowerUser(msr, 1.11e6, fm1d, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm1d);
	RF.ReadPowerUser(msr, 1.11e6, 1e3, fm1d, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm1d);

	FloatM2D ft2d, ft2d2, ft2d3;   
	RF.ReadTimeDomain(msr, RF_DATA_CALIBRATED, ft2d, UTL_VOID);
	RF.ReadTimeDomain(msr, 2, 5, RF_DATA_CALIBRATED, ft2d2, UTL_VOID);
	RF.ReadFrequencyDomain(msr, RF_FFT, RF_DATA_CALIBRATED, ft2d, UTL_VOID);
	RF.ReadFrequencyDomain(msr, RF_POWER_FFT, RF_DATA_CALIBRATED, ft2d, UTL_VOID);
	RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_CALIBRATED, ft2d3, UTL_VOID);
	RF.ReadFrequencyDomain(msr, RF_LOG_DBC, RF_DATA_CALIBRATED, ft2d3, UTL_VOID);
}
#endif

#ifdef TEST_CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  // display test
  printf("##### Invalid Constraints #########################################\n");
  RF.DefineSetup("setup", p1, RF_SOURCE_2TONE);
  RF.DefineSetup("setup", p2, RF_MEASURE);
  RF.ResolveSetup("setup");
  DumpRFSetup("setup source2&meas", p1+p2);

  printf("----- Level Tone 1 ------------------------------------------------\n");
  RF.SetSource(p1, -200, 10e9, -20, 12e9);
  RF.SetSource(p1, 40, 10e9, -20, 12e9);
  printf("----- Frequency Tone 1 --------------------------------------------\n");
  RF.SetSource(p1, -20, 1e5, -20, 10e9);
  RF.SetSource(p1, -20, 19e9, -20, 10e9);
  printf("----- Measure Mode ------------------------------------------------\n");
  RF.SetMeasure(p2, (RF_MEASURE_MODE)100, -20.0, 12e9, 30.0e3);
  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasure(p2, RF_REFLECTED, -20.0, 9.6e9, 30.0e3);
  RF.SetMeasure(p2, RF_REFLECTED, -20.0, 15.1e9, 30.0e3);
  printf("----- Resolution Bandwidth ----------------------------------------\n");
  RF.SetMeasure(p2, RF_REFLECTED, -20.0, 12.0e9, -1);
  RF.SetMeasure(p2, RF_REFLECTED, -20.0, 12.0e9, 101.0e3);
  printf("----- Averages ----------------------------------------------------\n");
  RF.SetMeasure(p2, RF_REFLECTED, -20.0, 12.0e9, 30.0e3, 0, RF_AVERAGE_POWER);
  RF.SetMeasure(p2, RF_REFLECTED, -20.0, 12.0e9, 30.0e3, 65537, RF_AVERAGE_POWER);
  printf("----- Average Mode ------------------------------------------------\n");
  RF.SetMeasure(p2, RF_REFLECTED, -20.0, 12.0e9, 30.0e3, 4, (RF_AVERAGE_MODE)100);
  printf("----- Measure Mode ------------------------------------------------\n");
  RF.SetMeasureUser(p2, (RF_MEASURE_MODE)100, -14, 13.3e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Level -------------------------------------------------------\n");
  RF.SetMeasureUser(p2, RF_INCIDENT, -175.0, 13.3e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p2, RF_INCIDENT, 24.0, 13.3e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 9.6e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 15.1e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- LO Offset ---------------------------------------------------\n");
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, 301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Filter Type -------------------------------------------------\n");
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -1.2e6, RF_FILTER_BAND_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -1.2e6, (RF_FILTER_TYPE)100, 44e6, 19e6);
  printf("----- Filter Frequency --------------------------------------------\n");
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -1.2e6, RF_FILTER_LOW_PASS, -1, 19e6);
  printf("----- Occupied Bandwidth ------------------------------------------\n");
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -1.2e6, -1);
  RF.SetMeasureUser(p2, RF_INCIDENT, -14.0, 13.3e9, -1.2e6, 201e6);
  printf("----- Sample Rate -------------------------------------------------\n");
  RF.SetDigitizer(p2, 488281.0, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p2, 4.4e9+1.0, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.SetDigitizer(p2, 53e6, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, 1.101e6, RF_IF_FREQUENCY, 0.0, false, false);
  printf("----- Samples -----------------------------------------------------\n");
  RF.SetDigitizer(p2, 50e6, 0, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p2, 50e6, 64*1024*1024+1, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("----- Filter Frequency --------------------------------------------\n");
  RF.SetDigitizer(p2, 50e6, 8192, -1, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("----- Precision ---------------------------------------------------\n");
  RF.SetDigitizer(p2, 50e6, 8192, 19e6, (RF_PRECISION)100, 1, RF_AVERAGE_UTP, 1, false);

  printf("----- Envelope Power ----------------------------------------------\n");
	RF.SetMeasure(p2, RF_SCALAR, -10.0, 11e9, 1e3);
	RF.SetMeasureEnvelopePower(p2, 0, 0, 1);
	RF.Prepare();
	RF.SetMeasure(p2, RF_SCALAR, -10.0, 11e9, 1e3);
	RF.SetMeasureEnvelopePower(p2, 4097, 0, 1);
	RF.Prepare();
	RF.SetMeasure(p2, RF_SCALAR, -10.0, 11e9, 1e3);
	RF.SetMeasureEnvelopePower(p2, 1, 4096, 1);
	RF.Prepare();
  //printf("----- Envelope Trigger --------------------------------------------\n");

	RF.DeleteSetup("setup");
	
  #ifdef TEST_UTP_AVG_CONSTRAINTS
  // max UTPAverage is  512 for non-DDC mode
  // max UTPAverage is 1024 for DDC mode
  printf("----- UTPAverage --------------------------------------------------\n");

  PinML p34 = p3+p4;

  RF.DefineSetup      ("setup_utpavg", p1, RF_SOURCE_CW);
  RF.DefineSetup      ("setup_utpavg", p34, RF_MEASURE);
  RF.ResolveSetup     ("setup_utpavg");
  RF.SetSource        (p1,  -10, 12e9);
  RF.SetMeasureUser   (p34, RF_SCALAR, -70, 12e9, 1.101e6, RF_FILTER_NONE, 1.1e6);

  RF.SetDigitizer     (p34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 512, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();

  RF.SetDigitizer     (p34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 1024, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();    // should cause a fault; utpavg of 1024 with non-DDC mode

  RF.SetDigitizer     (p34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 1024, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0) );    
  RF.Prepare();    

  RF.SetDigitizer     (p34, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 2048, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0 ) );    
  RF.Prepare();    // should cause a fault; utpavg of 2048 with DDC mode
  
  RF.DeleteSetup("setup_utpavg");
  #endif
}
#endif

#ifdef TEST_ERRORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Errors
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Errors)
{
	PinML p34 = p3+p4;
	printf("##### Errors ######################################################\n");
	RF.DefineSetup("setup", p1, RF_SOURCE_2TONE);
	RF.DefineSetup("setup", p34, RF_MEASURE);
	RF.ResolveSetup("setup");
    DumpRFSetup("setup source2&meas", p1+p34);

	printf("----- Frequency ---------------------------------------------------\n");
	RF.SetMeasure(p34, RF_SCALAR, -20.0, 17e9, 30.0e3);
	printf("----- Resolution Bandwidth ----------------------------------------\n");
	RF.SetMeasure(p34, RF_SCALAR, -20.0, 11e9, 30.0e6);

	printf("----- Envelope Power ----------------------------------------------\n");
	RF.SetMeasure(p34, RF_SCALAR, -10.0, 11e9, 1e3);
	RF.SetMeasureEnvelopePower(p34, 2048, 2049, 1);
	RF.Prepare();
	RF.SetMeasure(p34, RF_SCALAR, -10.0, 11e9, 1e3);
	RF.SetMeasureEnvelopePower(p34, 1, 0, 0);
	RF.Prepare();
	RF.SetMeasureEnvelopePower(p34, 1, 0, 1);
	RF.Prepare();

	printf("----- Invalid Setup name ------------------------------------------\n");
	StringS1D preExistingSetups = RF.GetSetups();
	while (preExistingSetups != UTL_VOID)
	{
		RF.DeleteSetup(preExistingSetups[0]);
		preExistingSetups = RF.GetSetups();
	}
	StringS noname;
	RF.DefineSetup(noname, "p1", RF_SOURCE_CW);
	StringS1D Setups = RF.GetSetups();
	CHECK_EQUAL(UTL_VOID, Setups); 
	
	
}

#ifdef TEST_UP_CONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UP CONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Upconversion)
{
  // display test
  printf("##### Up Conversion ###############################################\n");
  RF.DefineSetup("src", p1, RF_SOURCE_MOD);
  RF.DefineSetup("src", p3, RF_MEASURE);;
  
  RF.ResolveSetup("src");
  DumpRFSetup("src sourceMod&meas", p1+p3);

  RF.SetSource(p1, -1.2, 12.5e9); 
  FloatM1D IData(4096);
  FloatM1D QData(4096);
  
  RF.EnableModulation(p1);
  RF.DefineWaveform("wave", p1, 100e6, 20e6, RF_MODULATION_I_Q);
  RF.LoadWaveform("wave", IData, QData, RFToneS(RF_TONE_1));
  RF.DefineComplexWaveform("complexWave", p1, 75e6, 20e6, RF_MODULATION_I_Q);
  RF.LoadWaveform("complexWave", IData, QData, RFToneS(RF_TONE_1));
  RF.ConnectAWG(p1, RF_MODULATION_I);


  RF.SelectWaveform("wave", p1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();
  CHECK_EQUAL(BoolS(false), RF.GetAWGUpconversionMode( p1,  RF_MODULATION_I_Q, RF_TONE_1 ) );

  RF.SelectWaveform("complexWave", p1, RF_MODULATION_I_Q, RF_TONE_1);
	RF.SetAWGUpconversion(p1, 5e9, DSP_Q_NORMAL, RF_MODULATION_I_Q);
  RF.Prepare();
  CHECK_EQUAL(BoolS(true), RF.GetAWGUpconversionMode( p1,  RF_MODULATION_I_Q, RF_TONE_1 ) );

  RF.SelectWaveform("wave", p1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();
  CHECK_EQUAL(BoolS(false), RF.GetAWGUpconversionMode( p1,  RF_MODULATION_I_Q, RF_TONE_1 ) );

  RF.SelectWaveform("complexWave", p1, RF_MODULATION_I_Q, RF_TONE_1);
	RF.SetAWGUpconversion(p1, 5e9, DSP_Q_NORMAL, RF_MODULATION_I_Q);
  RF.Prepare();
  CHECK_EQUAL(BoolS(true), RF.GetAWGUpconversionMode( p1,  RF_MODULATION_I_Q, RF_TONE_1 ) );
  
  RF.DisableModulation(p1);
}
#endif


#ifdef TEST_SAMPLING_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SAMPLING MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SamplingMode)
{
  // display test
  printf("##### SamplingMode ################################################\n");

  RF.DefineSetup("setup", p1, RF_SOURCE_MOD);
  RF.DefineSetup("setup", p3, RF_MEASURE);
  RF.ResolveSetup("setup");
  DumpRFSetup("setup sourceMod&meas", p1+p3);

  RF.SetSource(p1, -1.2, 12.5e9);

  FloatM1D IData(4096);
  FloatM1D QData(4096);
  
  RF.EnableModulation(p1);

  RF.DefineWaveform("wave_AUTO", p1, 100e6, 10e6, RFSamplingModeS(RF_SAMPLING_AUTO), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_AUTO", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_ZOH", p1, 100e6, 10e6, RFSamplingModeS(RF_ZERO_ORDER_HOLD), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_ZOH", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_INTP", p1, 100e6, 10e6, RFSamplingModeS(RF_MINIMUM_INTERPOLATION), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_INTP", IData, QData, RFToneS(RF_TONE_1));

  RFSamplingModeM samplingMode;
  
  RF.SelectWaveform("wave_AUTO", p1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p1, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_SAMPLING_AUTO), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p1, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_SAMPLING_AUTO), samplingMode);

  RF.SelectWaveform("wave_ZOH", p1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p1, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_ZERO_ORDER_HOLD), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p1, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_ZERO_ORDER_HOLD), samplingMode);

  RF.SelectWaveform("wave_INTP", p1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p1, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_MINIMUM_INTERPOLATION), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p1, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_MINIMUM_INTERPOLATION), samplingMode);
  
  RF.DisableModulation(p1);
}
#endif

#ifdef TEST_SWG_HSB_SEQUENCE
TEST(SwgHsbSequence)
{
  // display test
  printf("##### SwgHsbSequence ##############################################\n");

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

  printf("----- DeleteSequence ----------------------------------------------\n");
  RF.DeleteSequence("sequence");
  printf("----- DeleteWaveform ----------------------------------------------\n");
  RF.DeleteWaveform("wave");

  // setups
  RF.DefineSetup("seqSetup", p1, RFSetupModeS(RF_SOURCE_MOD));
  RF.ResolveSetup("seqSetup");
  DumpRFSetup("seqSetup sourceMod", p1);

  RF.SetSource(p1, -10.0, 11e9, -30.0, 3e9);

  printf("----- DefineWaveform ----------------------------------------------\n");
  RF.DefineWaveform("wave", p1, 1e6, 10e6, RFSamplingModeS(RF_SAMPLING_AUTO), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH));

  printf("----- LoadWaveform ------------------------------------------------\n");
  FloatM1D  iData(1, 1.0);
  FloatM1D  qData(1, 0.5);
  RF.LoadWaveform("wave", iData, qData, true, RFToneS(RF_TONE_1));

  printf("----- DefineSequence ----------------------------------------------\n");
  RF.DefineSequence("sequence", p1, 100e6, 20e6, RFModulationModeS(RF_MODULATION_I_Q));

  printf("----- AddSequenceWavelet ------------------------------------------\n");
  us = RF.GetSequenceWaveletCount("sequence");
  CHECK_EQUAL( UnsignedS(0), us );
  DSPSequenceSetupStruct dsss;
  dsss.WaveformName = StringS("wave");
  dsss.WaveletName  = StringS("label_wave");
  RF.AddSequenceWavelet("sequence", dsss, RFModulationModeS(RF_MODULATION_I_Q));

  printf("----- GetSequenceWaveletCount -------------------------------------\n");
  us = RF.GetSequenceWaveletCount("sequence");
  CHECK_EQUAL( UnsignedS(1), us );
  us = RF.GetSequenceWaveletCount("sequence", RFModulationModeS(RF_MODULATION_I));
  CHECK_EQUAL( UnsignedS(1), us );
  us = RF.GetSequenceWaveletCount("sequence", RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
  CHECK_EQUAL( UnsignedS(1), us );

  printf("----- GetSequenceWaveletSettings ----------------------------------\n");
  dsss = RF.GetSequenceWaveletSettings("sequence", UnsignedS(0), RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL( StringS("wave__I"),    dsss.WaveformName );
  CHECK_EQUAL( StringS("label_wave"), dsss.WaveletName  );

  //the line below tries to get the 2nd Sequence Wavelet, which does not exist (only one AddSequenceWavelet
  //is called above). Removed this call for now.
  //dsss = RF.GetSequenceWaveletSettings("sequence", UnsignedS(1), RF_MODULATION_I, RF_TONE_1); 

  printf("----- GetSequences ------------------------------------------------\n");
  CHECK_EQUAL( StringS("sequence"), RF.GetSequences(p1) );

  printf("----- DeleteSequence ----------------------------------------------\n");
  RF.DeleteSequence("sequence");
  printf("----- DeleteWaveform ----------------------------------------------\n");
  RF.DeleteWaveform("wave");
  
  RF.DeleteSetup("seqSetup");
}
#endif

#ifdef TEST_ADD_CAL_FREQ
TEST(AddCalFreq)
{
    printf("##### AddCalFreq ##################################################\n");
    int ii = 0;

    StringS csvFile("/tmp/RAVENAddCalFreqTest.csv");

    // RF_CAL_SETUP_MODE_SOURCE
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_SOURCE, 0, UTL_VOID, 100e6);
    for (ii=1; ii <=32; ii++)
    {
		RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_SOURCE, ii, ii*100e6);
    }
    
    // RF_CAL_SETUP_MODE_MEASURE
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, 0, ii*100e6);
    for (ii=1; ii <= 32; ii++)
    {
		RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, ii, ii*100e6);
    }

    // RF_CAL_SETUP_MODE_NOISE
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_NOISE, 0, ii*100e6);
    for (ii=1; ii <= 32; ii++)
    {
		RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_NOISE, ii, ii*100e6);
    }

    // RF_CAL_SETUP_MODE_VECTOR w/ 1port
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, 0, (ii*100e6)+0.123456789012345);
    for (ii=1; ii <= 32; ii++)
    {
		RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, (ii*100e6)+0.246802468024680);
    }

    // RF_CAL_SETUP_MODE_VECTOR w/ 2 ports
    for (ii=1; ii <= 31; ii+=2)
    {
		RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, ii+1, (ii*100e6)+0.123456789012345);
    }

    // RF_CAL_SETUP_MODE_VECTOR w/ 2 ports and Level
    for (ii=1; ii <= 31; ii+=2)
    {
		RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_VECTOR, ii, ii+1, ii*100e6, ii+0.123456789012345);
    }


    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 9.90123456789012345e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_1  , 8.89012345678901234e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_2  , 4.45678901234567890e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_3  , 2.23456789012345678e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_4  , 1.12345678901234567e9);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_5  , 100.111111111111111e6);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_10 , 10.2222222222222222e6);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_15 , 1.33333333333333333e6);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_20 , 100.444444444444444e3);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_25 , 10.5555555555555555e3);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_30 , 1.66666666666666666e3);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_32 , 100.777777777777777e0);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 10.8888888888888888e0);
    RF.AddCalFrequency(csvFile, RF_CAL_SETUP_MODE_MEASURE, RF_PORT_ALL, 1.99999999999999999e0);
}
#endif

#ifdef TEST_RF_USER_CAL
TEST(RFUserCal)
{
	printf("##### RFUserCal ###################################################\n");
	
	// What we want to test here is that RAVEN can successfully use the object.

	system("cp RFCalSample.s2p RF_2.s2p");
	system("cp RFCalSample.s2p RF_4.s2p");
	system("cp RFCalSample.s2p RF_6.s2p");
	system("cp RFCalSample.s2p RF_8.s2p");
	system("chmod 666 RF_*.s2p");

	PinML su1_rfsrc = p1+p2+p3+p4;

	RFUserCal cal(su1_rfsrc);
	cal.Load(".");
	RF.SetUserCal(cal);

	cal.turnOff();
	bool on = cal.isOn();
	CHECK(on == FALSE);

	cal.turnOn();
	on = cal.isOn();
	CHECK(on == TRUE);

	RF.ClearUserCal();
}
#endif

#ifdef TEST_HB_LICENSING

TEST (HBLicensingHBF400)
{

printf("##### HB Licensing ################################################\n");

printf("----- HBF400 No Licenses -----------------------------------------\n");
LicenseRestriction licenseRestriction (0); //no license for HBF400

RF.DefineSetup("setup_2pins400Mhz", p12, RF_MEASURE);
RF.ResolveSetup("setup_2pins400Mhz");
DumpRFSetup("setup2pin measure", p12);

RF.SetDigitizer(p12, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
RF.Prepare();  
  
/////////////////////////////////
  
printf("----- HBF400 1 License -------------------------------------------\n");
LicenseRestriction licenseRestriction1 (1); // 1 License is available
 
RF.DefineSetup("setup_2pins400MhzOn", p12, RF_MEASURE);
RF.ResolveSetup("setup_2pins400MhzOn");
DumpRFSetup("setup2pin measure", p12);
RF.SetDigitizer(p12, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
RF.Prepare(); 

}

#endif
#endif

#ifdef TEST_RF_EXTERNAL_MUX

TEST(RFExternalMux)
{
    printf("##### RFExternalMux ##############################################\n");
    PinML pins((uconfig == ODD) ? "raven1" : "raven2");

    for (int i = 0; i <= 2; ++i)
    {
        for (int j = 0; j <= 2; ++j)
        {
            RF.DefineSetup("setup", pins, RF_SOURCE_MOD, UTL::RF_EXTERNAL);
            RF.ResolveSetup("setup");
            RF.SelectSetup("setup");
            RF.ConnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisconnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1);
            RF.DeleteSetup("setup");
        }

        for (int j = 0; j <= 2; ++j)
        {
            RF.DefineSetup("setup", pins, RF_SOURCE_MOD);
            RF.ResolveSetup("setup");
            RF.SelectSetup("setup");
            RF.ConnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1);
            RF.DisconnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1);
            RF.DeleteSetup("setup");
        }
    }
}
#endif

