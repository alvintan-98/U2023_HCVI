//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestRF32LibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-30 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "testerbus/manager/TesterBusIf.h"
#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions
#include "rf/rf32/rf32_data.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace 
{
	StringS1D S1D (const char* v1)                              { StringS1D v(1);   v[0] = v1;                                                                              return v; }
	StringS1D S1D (const char* v1, const char* v2)              { StringS1D v(2);   v[0] = v1;            v[1] = v2;                                                        return v; }
	BoolM     BM   (bool v1)                           					{ BoolM     v;      v[SITE_1] = v1;       v[SITE_2] = v1;                                                   return v; }
	BoolM     BM   (bool v1, bool v2)                           { BoolM     v;      v[SITE_1] = v1;       v[SITE_2] = v2;                                                   return v; }
	UnsignedM UM   (unsigned int v1)           									{ UnsignedM v;      v[SITE_1] = v1;       v[SITE_2] = v1;                                                   return v; }
	FloatM    FM   (double v1)                       						{ FloatM    v;      v[SITE_1] = v1;       v[SITE_2] = v1;                                                   return v; }
	FloatM1D  FM1D (double v1, double v2)                       { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_1][1] = v2;    v[SITE_2][0] = v1;    v[SITE_2][1] = v2;    return v; }
	FloatM1D  FM1D (double v1, double v2, double v3, double v4) { FloatM1D  v(2);   v[SITE_1][0] = v1;    v[SITE_2][0] = v2;    v[SITE_1][1] = v3;    v[SITE_2][1] = v4;    return v; }
	template <typename E> EnumM<E>    EM    (E v1)              { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v1;                                             						return v; }
	template <typename E> EnumM<E>    EM    (E v1, E v2)        { EnumM<E>    v;    v[SITE_1] = v1; v[SITE_2] = v2;                                             						return v; }

	bool PrepSyncTable(const char *Name)												
	{ 
    BaseSymbol *symb = TR_FindSymbol(Name);
		return (symb ? ((EVO_SyncReference*)symb)->Execute() : false);
  }
  
  //used to test the new HB Licensing, as per SPR167463
  class LicenseRestriction
    {
    public:
        LicenseRestriction(int countHBF400, int countHBC4, int countSWEPTS, int countQorvoDSA)
        {
            IMPORT_UT_CONTEXT();

            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
		fprintf(fp, "  <feature name=\"HBF400\" count=\"%d\"/>\n", countHBF400);
                fprintf(fp, "  <feature name=\"HBC4\" count=\"%d\"/>\n", countHBC4);
                fprintf(fp, "  <feature name=\"SWEPTS\" count=\"%d\"/>\n", countSWEPTS);
                fprintf(fp, "  <feature name=\"QorvoDSA\" count=\"%d\"/>\n", countQorvoDSA);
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
            system("/bin/rm -f license_restrictions.xml");
        }
    };

	std::string tester_type;
	bool RF32IsHB = false;
	PinM p12;
	PinM p34;
	PinM p56;
	PinM p78;	
	PinML p1234;
	PinML p5678;
	int	setupNum = -1;
}

namespace UTL {
    namespace RFAPPS {
        void SetMeasureRxDSA (const PinML& Pin, const FloatM& DSA);
        void SetMeasureRxDSA (const PinML& Pins, const FloatM1D& DSA);
    }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TESTER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Tester)
{
	// display test
	printf("##### Tester ######################################################\n");

	// check tester
	LTXC::Core::TesterBusIf testerBusIf;
	tester_type = testerBusIf.getSystemConfiguratorName();
	CHECK(!tester_type.compare("PHX") || !tester_type.compare("Xseries"));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  // display test
  printf("##### Pins ########################################################\n");

  // create pins
  p12 = "pinsrc12";
  CHECK(p12.Valid());
  p34 = "pinsrc34";
  CHECK(p34.Valid());
  p56 = "pinmsr56";
  CHECK(p56.Valid());
	p78 = "pinmsr78";
	CHECK(p78.Valid());
  p1234 += p12;
  p1234 += p34;
  CHECK(p1234.Valid());
	p5678 += p56;
	p5678 += p78;
	CHECK(p5678.Valid());

	PinML  myPins( p1234 + p5678 );
	CHECK( myPins.Valid() );
	int idx = 1;
	for ( PinMLIter  iter = myPins.Begin(); ! iter.End(); ++iter )		//	SPR 160075
	{
		IntM	resource = (*iter).GetResourceInstance();
		CHECK_EQUAL( idx++, resource[ SITE_1 ] );
		CHECK_EQUAL( idx++, resource[ SITE_2 ] );
	}

	UTL_DRIVER_MANAGER	*pUDM 		= UTL_DRIVER_MANAGER::GetDriverManager();
	UTL_DRIVER 			*pDSPDrvr 	= pUDM->GetDriver( "dighsb" );

	RF32IsHB = (pDSPDrvr == NULL) ? true : false;
}

#if 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Defaults)
{
	printf("##### Defaults ####################################################\n");

	printf("----- Source Defaults ---------------------------------------------\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	setupNum++;
	RF.ResolveSetup("setup");
	CHECK(RF.GetAWGCarrier(p12, RF_MODULATION_I) == FM(0.0));
	CHECK(RF.GetAWGCommonModeOffset(p12, RF_MODULATION_I) == FM(0.0));
	CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetAWGGain(p12, DSP_ANALOG_GAIN, RF_MODULATION_I) == FM(1.0));
	CHECK(RF.GetAWGGain(p12, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FM(1.0));
	CHECK(RF.GetAWGInterpolationRatio(p12, RF_MODULATION_I) == UM(1));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_1, RF_MODULATION_I) == BM(false));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_2, RF_MODULATION_I) == BM(false));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_ALL, RF_MODULATION_I) == BM(false));
	CHECK(RF.GetAWGQInversion(p12, RF_MODULATION_I) == EM<DSP_Q_INVERSION>(DSP_Q_NORMAL));
	CHECK(RF.GetAWGSamplingMode(p12, RF_MODULATION_I) == EM<RF_SAMPLING_MODE>(RF_SAMPLING_AUTO));
	CHECK(RF.GetAWGUpconversionMode(p12, RF_MODULATION_I) == BM(false));
	CHECK(RF.GetModulationState(p12) == BM(false));
	CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceConnectState(p12) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceFrequency(p12) == FM(0.0));
	CHECK(RF.GetSourceLevel(p12) == FM(0.0));
	CHECK(RF.GetSourceLevelOffset(p12) == FM(0.0));
	CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceNoiseFrequency(p12) == FM(0.0));
    CHECK(RF.GetSourceLevelRange(p12, RF_LEVEL_RANGE_LOWER) == RF32_SOURCE_MIN_LEVEL);
    CHECK(RF.GetSourceLevelRange(p12, RF_LEVEL_RANGE_UPPER) == RF32_SOURCE_MAX_LEVEL);

	RF.DeleteSetup("setup");

	printf("----- Measure Defaults --------------------------------------------\n");
	RF.DefineSetup("setup", p56, RF_MEASURE);
	setupNum++;
	RF.ResolveSetup("setup");
	CHECK(RF.GetDigitizerCarrier(p56) == FM(0.0));
	CHECK_EQUAL( RF.GetDigitizerConverterRate(p56), RF32IsHB ?  FM(200.0e6) : FM(0.0) );
	CHECK(RF.GetDigitizerDecimationRatio(p56) == UM(1));
	CHECK(RF.GetDigitizerFilterFrequency(p56) == FM(0.0));
	CHECK(RF.GetDigitizerIFFrequency(p56) == FM(0.0));
	CHECK(RF.GetDigitizerLOFrequency(p56) == FM(0.0));
	CHECK(RF.GetDigitizerLoops(p56) == UM(1));
	CHECK(RF.GetDigitizerPrecision(p56) == EM<RF_PRECISION>(RF_LOW_PRECISION));
	CHECK(RF.GetIFOutputConnectState(p56) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetInvalidMeasureValue(p56) == FM(UTL_FAIL_VALUE));
	// NOT IMPLEMENTED (???) CHECK(RF.GetLogAmpConnectState(p56) == EM<CONNECT_STATE>(CONNECT_OFF, CONNECT_OFF));
	CHECK(RF.GetMeasureAverageMode(p56) == EM<RF_AVERAGE_MODE>(RF_AVERAGE_UTP));
	CHECK(RF.GetMeasureAverages(p56) == UM(1));
	CHECK(RF.GetMeasureBin(p56) == UM(1));
	CHECK(RF.GetMeasureDiplexerFrequency(p56) == FM(0.0));
	CHECK(RF.GetMeasureFilterFrequency(p56) == FM(0.0));
	CHECK(RF.GetMeasureFilterType(p56) == EM<RF_FILTER_TYPE>(RF_FILTER_BAND_PASS));
	CHECK(RF.GetMeasureFrequency(p56) == FM(0.0));
	CHECK(RF.GetMeasureHarmonic(p56) == UM(1));
	CHECK(RF.GetMeasureIFFrequency(p56) == FM(0.0));
	CHECK(RF.GetMeasureIFGain(p56) == FM(0.0));
	CHECK(RF.GetMeasureLOFrequency(p56) == FM(0.0));
	CHECK(RF.GetMeasureLOOffset(p56) == FM(0.0));
	CHECK(RF.GetMeasureLevel(p56) == FM(0.0));
	CHECK(RF.GetMeasureLevelOffset(p56) == FM(0.0));
	CHECK(RF.GetMeasureMode(p56) == EM<RF_MEASURE_MODE>(RF_SCALAR));
	CHECK(RF.GetMeasureNoiseDUTGain(p56) == FM(0.0));
	CHECK(RF.GetMeasureNoiseSourceFrequency(p56) == FM(0.0));
	CHECK(RF.GetMeasureOccupiedBandwidth(p56) == FM(0.0));
	CHECK(RF.GetMeasureRFGain(p56) == FM(0.0));
	CHECK(RF.GetMeasureResolutionBandwidth(p56) == FM(0.0));
	CHECK(RF.GetMeasureSampleRate(p56) == FM(0.0));
	CHECK(RF.GetMeasureSamples(p56) == UM(1));
	CHECK(RF.GetMeasureSequenceMode(p56) == EM<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL));
	CHECK(RF.GetMeasureVectorWait(p56) == FM(0.0));
	CHECK(RF.GetPathMode(p56) == EM<RF_PATH_MODE>(RF_PATH_NORMAL));
	CHECK(RF.GetTriggerDelay(p56) == FM(0.0));
	CHECK(RF.GetMeasureRxDSA(p56) == FM(31.75));
	RF.DeleteSetup("setup");

	printf("----- Other Defaults ----------------------------------------------\n");
	CHECK(RF.GetAutoCalLoadBoardConnectionMode(p12) == EM<RF_AUTOCAL_CONNECT_MODE>(RF_AUTOCAL_DISCONNECTED));
	CHECK(RF.GetAutoCalLoadBoardConnectionMode(p12, p56) == EM<RF_AUTOCAL_CONNECT_MODE>(RF_AUTOCAL_DISCONNECTED));
	// INVALID DATA?VALUE TYPE CHECK(RF.GetAutoCalLoadBoardExternalSource() == RF_EXTERNAL_SOURCE_ON);
	// NOT IMPLEMENTED RF.GetAutoCalLoadBoardRelayTransitionCount().Print();
	CHECK(RF.GetAutoCalLoadBoardSerial() == "");
	CHECK(RF.GetAutoCalLoadBoardType() == RF_AUTOCAL_32);
	CHECK(RF.GetQuietMode() == false);
	CHECK(RF.GetTimeout() == 1.0);
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// HB/HSB
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//TEST(HBorHSB)
//{
//	RF.DefineSetup("msr", p56, RF_MEASURE);
//	setupNum++;
//	RF.ResolveSetup("msr");
//	RF.SetMeasure(p56, RF_SCALAR, 0.0, 1e9, 30e3);
//	RF.Prepare();
//	RF32IsHB = RF.GetDigitizerConverterRate(p56) == 245.76e6;
//	RF.DeleteSetup("msr");
//}

#if 0
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNTAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Syntax)
{
	// display test
	printf("##### Syntax ######################################################\n");

	// variables
	BoolS bs;
	BoolM bm;
	BoolM1D bm1;
	FloatM fm;
	FloatM1D fm1;
	StringS ss;
	StringM sm;
	StringM1D sm1;
	UnsignedS us;
	UnsignedM um;
	UnsignedM1D um1;

	// quiet mode
	printf("----- Quite Mode  -------------------------------------------------\n");
	RF.SetQuietMode(BoolS(true));
	CHECK_EQUAL(BoolS(true), RF.GetQuietMode());
	RF.SetQuietMode(BoolS(false));
	CHECK_EQUAL(BoolS(false), RF.GetQuietMode());

	// setups
	printf("----- DefineSetup -------------------------------------------------\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_CW); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD, RF_GEN_SPLIT); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p12, p34, RF_MEASURE); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p12, p34, RF_SOURCE_2TONE, RF_GEN_RESERVED); RF.DeleteSetup("setup");
	setupNum++;
	RF.DefineSetup("setup", p12, RF_SOURCE_CW);
	setupNum++;
	printf("----- ResolveSetup ------------------------------------------------\n");
	//RF.ResolveSetup("setup", "map");
	RF.ResolveSetup("setup");
	printf("----- GetSetupMode ------------------------------------------------\n");
	RFSetupModeS gsms = RF.GetSetupMode(p12);
	printf("----- GetResourceMode ---------------------------------------------\n");
	RFResourceModeS grms = RF.GetResourceMode(p12);
	printf("----- SelectSetup -------------------------------------------------\n");
	RF.SelectSetup("setup");
	printf("----- GetCurrentSetup ---------------------------------------------\n");
	ss = RF.GetCurrentSetup(RF_SETUP_SRC);
	printf("----- GetCurrentSetupID -------------------------------------------\n");
	IntS id = RF.GetCurrentSetupID(RF_SETUP_SRC);
	printf("----- GetSetups ---------------------------------------------------\n");
	StringS1D ss1(10, "junk");
	ss1 = RF.GetSetups();
	printf("----- DeleteSetup -------------------------------------------------\n");
	RF.DeleteSetup("setup");

	// source (setups needed)
	printf("----- SetSource ---------------------------------------------------\n");
	RF.DefineSetup("setup", p1234, RF_SOURCE_CW, RF_GEN_SPLIT);
	setupNum++;
	RF.ResolveSetup("setup");
	RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9));
	RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9), RF_PERFORMANCE_HIGH_LINEARITY);
	RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9));
	RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), RF_PERFORMANCE_HIGH_SNR);
	RF.DeleteSetup("setup");
	RF.DefineSetup("setup", p1234, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
	setupNum++;
	RF.ResolveSetup("setup");
	RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9), FM(-30.0, -40.0), FM(3e9, 4e9));
	RF.SetSource(p1234, FM(-10.0, -20.0), FM(1e9, 2e9), FM(-30.0, -40.0), FM(3e9, 4e9), RF_PERFORMANCE_HIGH_LINEARITY);
	RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), FM1D(-30.0, -40.0, -30.0, -40.0), FM1D(3e9, 4e9, 3e9, 4e9));
	RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), FM1D(-30.0, -40.0, -30.0, -40.0), FM1D(3e9, 4e9, 3e9, 4e9), RF_PERFORMANCE_HIGH_SNR);
	printf("----- GetSourceLevel ----------------------------------------------\n");
	fm = RF.GetSourceLevel(p1234[1]);
	fm1 = RF.GetSourceLevel(p1234);
	fm = RF.GetSourceLevel(p1234[1], RFToneS(RF_TONE_1));
	fm1 = RF.GetSourceLevel(p1234, RFToneS(RF_TONE_2));
	printf("----- GetSourceFrequency ------------------------------------------\n");
	fm = RF.GetSourceFrequency(p1234[1]);
	fm1 = RF.GetSourceFrequency(p1234);
	fm = RF.GetSourceFrequency(p1234[1], RF_TONE_1);
	fm1 = RF.GetSourceFrequency(p1234, RF_TONE_2);
	printf("----- GetSourceConnectState ---------------------------------------\n");
	ConnectStateM csm = RF.GetSourceConnectState(p1234[1]);
	ConnectStateM1D csm1 = RF.GetSourceConnectState(p1234);
	printf("----- EnableModulation --------------------------------------------\n");
	RF.EnableModulation(p1234);
	printf("----- DisableModulation -------------------------------------------\n");
	RF.DisableModulation(p1234);
	printf("----- GetModulationState ------------------------------------------\n");
	bm = RF.GetModulationState(p1234[1]);
	bm1 = RF.GetModulationState(p1234);
	printf("----- SetSourceLevelOffset ----------------------------------------\n");
	RF.SetSourceLevelOffset(p1234, FM(1.0, 2.0));
	RF.SetSourceLevelOffset(p1234, FM1D(1.0, 2.0, 3.0, 4.0));
	printf("----- GetSourceLevelOffset ----------------------------------------\n");
	fm = RF.GetSourceLevelOffset(p1234[0]);
	fm1 = RF.GetSourceLevelOffset(p1234);

#if 0 		//	only for NightHawk but check syntax response
	printf("----- SetSource (DSA) ---------------------------------------------\n");
	RF.SetSource(p1234, FM(1e9, 2e9), RF_GAIN_THRU, FM(-10.0, -20.0), FM(-12.0, -24.0),  FM(-16.0, -28.0)); 
	fm = RF.GetSourceDSA1(p1234[1]);
	fm = RF.GetSourceDSA2(p1234[1]);
	fm = RF.GetSourceDSA3(p1234[1]);
	fm = RF.GetMeasureRxDSA(p1234[1]);
	fm = RF.GetMeasureIfDSA(p1234[1]);
	RF.SetSource(p1234, FM1D(1e9, 2e9, 1.2e9, 1.7e9), RF_GAIN_GAIN, FM1D(-10.0, -20.0, -12.0, -14.0), FM1D(-17.0, -24.0, -4.0, -8.0),  FM1D(-16.0, -28.0, -15.0, -18.0)); 
	fm1 = RF.GetSourceDSA1(p1234);
	fm1 = RF.GetSourceDSA2(p1234);
	fm1 = RF.GetSourceDSA3(p1234);
	fm1 = RF.GetMeasureRxDSA(p1234);
	fm1 = RF.GetMeasureIfDSA(p1234);
#endif

	printf("----- SetSourceNoise ----------------------------------------------\n");
	RF.SetSourceNoise(p1234, FM(1e9, 2e9));
	RF.SetSourceNoise(p1234, FM1D(1e9, 2e9, 3e9, 4e9));
	printf("----- GetSourceNoiseFrequency -------------------------------------\n");
	fm = RF.GetSourceNoiseFrequency(p1234[1]);
	fm1 = RF.GetSourceNoiseFrequency(p1234);
	printf("----- SetNoiseSource ----------------------------------------------\n");
	RF.SetNoiseSource(p1234, RFNoiseSourceS(RF_NOISE_OFF));
	RF.SetNoiseSource(p1234, RFNoiseSourceS(RF_NOISE_ON));
	printf("----- GetNoiseSource ----------------------------------------------\n");
	RFNoiseSourceM nsm = RF.GetNoiseSource(p1234[1]);
	RFNoiseSourceM1D nsm1 = RF.GetNoiseSource(p1234);
	printf("----- GetSourceNoiseConnectState ----------------------------------\n");
	csm = RF.GetSourceNoiseConnectState(p1234[1]);
	csm1 = RF.GetSourceNoiseConnectState(p1234);
	printf("----- ConnectDutClk -----------------------------------------------\n");
	RF.ConnectDutClk(p1234 );
	RF.ConnectDutClk(p1234 );
	printf("----- SetSourceDutClk ---------------------------------------------\n");
	RF.SetSourceDutClk(p1234, FM(-10.0, -15.0), FM(1e9, 2e9));
	RF.SetSourceDutClk(p1234, FM1D(-10.0, -20.0, -15.0, -5.0), FM1D(1e9, 2e9, 3e9, 4e9));
	printf("----- DisconnectDutClk --------------------------------------------\n");
	RF.DisconnectDutClk(p1234 );
	RF.DisconnectDutClk(p1234 );
	printf("----- SendGeneratorCommand ----------------------------------------\n");
	RF.SendGeneratorCommand(p1234, "A");
	RF.SendGeneratorCommand(p1234, "External", RF_SOURCE_EXTERNAL);
	RF.SendGeneratorCommand(p1234, "Internal", RF_SOURCE_INTERNAL);
	RF.SendGeneratorCommand(p1234, "A", RFToneS(RF_TONE_2));
	RF.SendGeneratorCommand(p1234, "E", RFToneS(RF_TONE_2), RF_SOURCE_EXTERNAL);
	RF.SendGeneratorCommand(p1234, "A", RFToneS(RF_TONE_2), RF_SOURCE_INTERNAL);
	printf("----- ReadGeneratorResponse ---------------------------------------\n");
	sm = RF.ReadGeneratorResponse(p1234[1]);
	sm = RF.ReadGeneratorResponse(p1234[1], RF_SOURCE_EXTERNAL);
	sm1 = RF.ReadGeneratorResponse(p1234);
	sm1 = RF.ReadGeneratorResponse(p1234, RF_SOURCE_EXTERNAL);
	sm = RF.ReadGeneratorResponse(p1234[1], RFToneS(RF_TONE_1), RF_SOURCE_EXTERNAL);
	sm = RF.ReadGeneratorResponse(p1234[1], RFToneS(RF_TONE_1));
	sm1 = RF.ReadGeneratorResponse(p1234, RFToneS(RF_TONE_2), RF_SOURCE_EXTERNAL);
	sm1 = RF.ReadGeneratorResponse(p1234, RFToneS(RF_TONE_2));

	// awg
	printf("----- DefineWaveform ----------------------------------------------\n");
	RF.DefineWaveform("wave1", p1234, FM(1e6), FM(10e6), RF_MODULATION_I_Q, RF_TONE_1);
	RF.DefineWaveform("wave2", p1234, FM(1e6), FM(10e6), RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
	printf("----- GetWaveformSampleRate ---------------------------------------\n");
	fm = RF.GetWaveformSampleRate("wave1", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformFilterFrequency ----------------------------------\n");
	RF.GetWaveformFilterFrequency("wave1", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformMaxVoltage ---------------------------------------\n");
	fm = RF.GetWaveformMaxVoltage("wave1", RF_MODULATION_I, RF_TONE_1);
#if 0
	printf("----- GetAWGSamplingMode ------------------------------------------\n");
	RFSamplingModeM smm = RF.GetAWGSamplingMode(p1234[0], RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
	RFSamplingModeM1D smm1 = RF.GetAWGSamplingMode(p1234, RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
#endif
	printf("----- GetWaveformModulationMode -----------------------------------\n");
	RF.GetWaveformModulationMode("wave1", RF_TONE_1);
	printf("----- DefineComplexWaveform ---------------------------------------\n");
	RF.DefineComplexWaveform("wave", p1234, FM(1e6), FM(10e6), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH));
	printf("----- SetAWGUpconversion ------------------------------------------\n");
	RF.SetAWGUpconversion(p1234, FM(1.0), DSPQInversionS(DSP_Q_NORMAL), RF_MODULATION_I_Q);
	printf("----- GetAWGCarrier -----------------------------------------------\n");
	fm = RF.GetAWGCarrier(p1234[0], RF_MODULATION_I, RF_TONE_1);
	fm1 = RF.GetAWGCarrier(p1234, RF_MODULATION_Q, RF_TONE_2);
	printf("----- GetAWGQInversion --------------------------------------------\n");
	DSPQInversionM qim = RF.GetAWGQInversion(p1234[0], RF_MODULATION_Q, RF_TONE_1);
	DSPQInversionM1D qim1 = RF.GetAWGQInversion(p1234, RF_MODULATION_I, RF_TONE_2);
	printf("----- DefineSineWaveform ------------------------------------------\n");
	RF.DefineSineWaveform("wave4", p1234, FM(20e6), FM(1e3), FM(0.1), RF_MODULATION_I_Q, RF_TONE_1);
	RF.DefineSineWaveform("wave5", p1234, FM(20e6), FM(1e3), FM(0.1), RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
	printf("----- GetWaveformFrequency ----------------------------------------\n");
	RF.GetWaveformFrequency("wave4", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformPhase --------------------------------------------\n");
	fm = RF.GetWaveformPhase("wave4", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveforms ------------------------------------------------\n");
	ss1 = RF.GetWaveforms(p1234);
	printf("----- LoadWaveform ------------------------------------------------\n");
	RF.LoadWaveform("wave4", RF_TONE_1);
	RF.LoadWaveform("wave5", true, RF_TONE_1);
	RF.LoadWaveform("wave1", FM1D(0.1, 0.2, 0.3, 0.4), FM1D(0.1, 0.2, 0.3, 0.4), RF_TONE_1);
	RF.LoadWaveform("wave1", FM1D(0.1, 0.2, 0.3, 0.4), FM1D(0.1, 0.2, 0.3, 0.4), true, RF_TONE_1);
	printf("----- DeleteWaveform ----------------------------------------------\n");
	RF.DeleteWaveform("wave5");
	printf("----- DefineSequence ----------------------------------------------\n");
	RF.DefineSequence("sequence1", p12, FM(1e6), FM(10e6), RF_MODULATION_I, RF_TONE_1);
	RF.DefineSequence("sequence2", p12, FM(1e6), FM(10e6), RF_SAMPLING_AUTO, RF_MODULATION_I, RF_TONE_1);
	printf("----- AddSequenceWavelet ------------------------------------------\n");
	DSPSequenceSetupStruct dsss;
	dsss.WaveformName = "wave1";
	dsss.WaveletName = "label1";
	RF.AddSequenceWavelet("sequence1", dsss, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetSequenceWaveletSettings ----------------------------------\n");
	dsss = RF.GetSequenceWaveletSettings("sequence1", 0, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetSequenceWaveletCount -------------------------------------\n");
	us = RF.GetSequenceWaveletCount("sequence1", RF_MODULATION_I, RF_TONE_1);
	printf("----- GetSequences ------------------------------------------------\n");
	ss1 = RF.GetSequences(p1234);
	printf("----- DeleteSequence ----------------------------------------------\n");
	RF.DeleteSequence("sequence2");
	printf("----- ConnectAWG --------------------------------------------------\n");
	RF.ConnectAWG(p12, RF_MODULATION_I, RF_TONE_1);
	printf("----- DisconnectAWG -----------------------------------------------\n");
	RF.DisconnectAWG(p12);
	printf("----- GetAWGConnectState ------------------------------------------\n");
	csm = RF.GetAWGConnectState(p12, RF_MODULATION_I, RF_TONE_1);
	csm1 = RF.GetAWGConnectState(PinML(p12), RF_MODULATION_I, RF_TONE_1);
	printf("----- SelectWaveform ----------------------------------------------\n");
	RF.SelectWaveform("wave1", p12, RF_MODULATION_I, RF_TONE_1);
	RF.SelectWaveform("wave1", p12, 0, 1, RF_MODULATION_I, RF_TONE_1);
	//printf("----- Prepare -----------------------------------------------------\n");
	//RF.Prepare();
	printf("----- SetAWGStaticDCOnStop ----------------------------------------\n");
	RF.SetAWGStaticDCOnStop(p12, FloatM(0.5), RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
	printf("----- StartAWG ----------------------------------------------------\n");
	RF.StartAWG(p12, RF_MODULATION_I, RF_TONE_1);
	printf("----- StopAWG -----------------------------------------------------\n");
	RF.StopAWG(p12, RF_MODULATION_I, RF_TONE_1);
	RF.StopAWG(p12, BoolM(true), RFModulationModeS(RF_MODULATION_I), RFToneS(RF_TONE_1));
	printf("----- SetWaveformSampleRate ---------------------------------------\n");
	RF.SetWaveformSampleRate("wave1", FM(10e6, 20e6), RF_MODULATION_I, RF_TONE_1);
	printf("----- SetWaveformFilterFrequency ----------------------------------\n");
	RF.SetWaveformFilterFrequency("wave1", FM(20e6, 40e6), RF_MODULATION_I, RF_TONE_1);
	printf("----- SetAWGCommonModeOffset --------------------------------------\n");
	RF.SetAWGCommonModeOffset(p12, FM(1.0), RF_MODULATION_I, RF_TONE_1);
	RF.SetAWGCommonModeOffset(p12, FM1D(0.1, 0.2, 0.3, 0.4), RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGCommonModeOffset --------------------------------------\n");
	fm = RF.GetAWGCommonModeOffset(p12, RF_MODULATION_I, RF_TONE_1);
	fm1 = RF.GetAWGCommonModeOffset(p1234, RF_MODULATION_I, RF_TONE_1);
	printf("----- SetAWGGain --------------------------------------------------\n");
	RF.SetAWGGain(p1234, FM(1.0), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	RF.SetAWGGain(p1234, FM1D(1.0, 1.0, 2.0, 2.0), DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGGain --------------------------------------------------\n");
	fm = RF.GetAWGGain(p1234[0], DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	fm1 = RF.GetAWGGain(p1234, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
	printf("----- SetWaveformLoopCount ----------------------------------------\n");
	RF.SetWaveformLoopCount("wave1", UM(1), RF_MODULATION_I, RF_TONE_1);
	printf("----- GetWaveformLoopCount ----------------------------------------\n");
	um1 = RF.GetWaveformLoopCount("wave1", RF_MODULATION_I, RF_TONE_1);
	printf("----- EnableAWGMarker ---------------------------------------------\n");
	RF.EnableAWGMarker(p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- DisableAWGMarker --------------------------------------------\n");
	RF.DisableAWGMarker(p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGMarkerState -------------------------------------------\n");
	bm1 = RF.GetAWGMarkerState(p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- LoadAWGMarkers ----------------------------------------------\n");
	RF.LoadAWGMarkers("wave1", p1234, UnsignedM2D(4, 1), RF_MODULATION_I, RF_TONE_1);
	printf("----- ClearAWGMarker ----------------------------------------------\n");
	RF.ClearAWGMarker("wave1", p1234, RF_MODULATION_I, RF_TONE_1);
	RF.ClearAWGMarker("wave1", p1234, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGInterpolationRatio ------------------------------------\n");
	um = RF.GetAWGInterpolationRatio(p1234[0], RF_MODULATION_I, RF_TONE_1);
	um1 = RF.GetAWGInterpolationRatio(p1234, RF_MODULATION_I, RF_TONE_1);
	printf("----- GetAWGUpconversionMode --------------------------------------\n");
	RF.DeleteSequence("sequence1");
	bm = RF.GetAWGUpconversionMode(p1234[0], RF_MODULATION_I, RF_TONE_1);
	bm1 = RF.GetAWGUpconversionMode(p1234, RF_MODULATION_I, RF_TONE_1);
	RF.DeleteWaveform("wave1");
	RF.DeleteWaveform("wave2");
	RF.DeleteWaveform("wave3");
	RF.DeleteWaveform("wave4");
	RF.DeleteSetup("setup");

	// measure
	RF.DefineSetup("setup", p1234, RF_MEASURE);
	setupNum++;
	RF.ResolveSetup("setup");
	printf("----- SetMeasure --------------------------------------------------\n");
	RF.SetMeasure(p1234, RF_SCALAR, FM(-1.0, -2.0), FloatM(1e9), FloatM(100e3), 1, RF_AVERAGE_UTP, RF_SYNC_MODE_ASYNCHRONOUS);
	RF.SetMeasure(p1234, RF_INCIDENT, FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 100e3), 1, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS);
	printf("----- GetMeasureMode ----------------------------------------------\n");
	RFMeasureModeM mmm = RF.GetMeasureMode(p1234[0]);
	RFMeasureModeM1D mmm1 = RF.GetMeasureMode(p1234);
	printf("----- GetMeasureLevel ---------------------------------------------\n");
	fm = RF.GetMeasureLevel(p1234[0]);
	fm1 = RF.GetMeasureLevel(p1234);
	printf("----- GetMeasureFrequency -----------------------------------------\n");
	fm = RF.GetMeasureFrequency(p1234[0]);
	fm1 = RF.GetMeasureFrequency(p1234);
	printf("----- GetMeasureResolutionBandwidth -------------------------------\n");
	fm = RF.GetMeasureResolutionBandwidth(p1234[0]);
	fm1 = RF.GetMeasureResolutionBandwidth(p1234);
	printf("----- GetMeasureAverages ------------------------------------------\n");
	um = RF.GetMeasureAverages(p1234[0]);
	um1 = RF.GetMeasureAverages(p1234);
	printf("----- GetMeasureAverageMode ---------------------------------------\n");
	RFAverageModeM mamm = RF.GetMeasureAverageMode(p1234[0]);
	RFAverageModeM1D mamm1 = RF.GetMeasureAverageMode(p1234);
	printf("----- ReadPower ---------------------------------------------------\n");
	RF.Prepare();
	RF.StartMeasure(p1234);
	FloatM rp1;
	RF.ReadPower(p1234[0], rp1, UTL_VOID);
	RF.ReadPower(p1234[0], rp1, FloatM(0.0));
	FloatM1D rp2;
	RF.ReadPower(p1234, rp2, UTL_VOID);
	RF.ReadPower(p1234, rp2, UTL_VOID);
	RF.ReadPower(p1234, rp2, FloatM1D(2, 0.0));
	FloatM1D rp3;
	RF.ReadPower(p1234, rp3, FloatM1D(2, 0.0));
	printf("----- SetMeasureUser ----------------------------------------------\n");
	RF.SetMeasureUser(p1234, RF_REFLECTED, FM(-1.0, -2.0), FloatM(1e9), FloatM(1e3), RFFilterTypeS(RF_FILTER_BAND_PASS), FM(1e3), FM(1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
	RF.SetMeasureUser(p1234, RF_SCALAR, FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 1e3), RFFilterTypeS(RF_FILTER_BAND_PASS), FM1D(1e3, 1e3, 1e3, 1e3), FM1D(1e3, 1e3, 1e3, 1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
	RF.SetMeasureUser(p1234, RFMeasureModeS(RF_SCALAR), FM(-1.0, -2.0), FloatM(1e9), FloatM(1e3), FM(1e3), RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
	RF.SetMeasureUser(p1234, RFMeasureModeS(RF_SCALAR), FM1D(-1.0, -2.0, -1.0, -2.0), FloatM1D(2, 1e9), FloatM1D(2, 1e3), FM1D(1e3, 1e3, 1e3, 1e3), RF_PERFORMANCE_HIGH_SNR, RF_SYNC_MODE_SYNCHRONOUS);
	printf("----- GetMeasureLOOffset ------------------------------------------\n");
	fm = RF.GetMeasureLOOffset(p1234[0]);
	fm1 = RF.GetMeasureLOOffset(p1234);
	printf("----- GetMeasureFilterType ----------------------------------------\n");
	RFFilterTypeM ftm = RF.GetMeasureFilterType(p1234[0]);
	RFFilterTypeM1D ftm1 = RF.GetMeasureFilterType(p1234);
	printf("----- GetMeasureFilterFrequency -----------------------------------\n");
	fm = RF.GetMeasureFilterFrequency(p1234[0]);
	fm1 = RF.GetMeasureFilterFrequency(p1234);
	printf("----- GetMeasureDiplexerFrequency ---------------------------------\n");
	fm = RF.GetMeasureDiplexerFrequency(p1234[0]);
	fm1 = RF.GetMeasureDiplexerFrequency(p1234);
	printf("----- GetMeasureOccupiedBandwidth ---------------------------------\n");
	fm = RF.GetMeasureOccupiedBandwidth(p1234[0]);
	fm1 = RF.GetMeasureOccupiedBandwidth(p1234);
	printf("----- SetDigitizer ------------------------------------------------\n");
	RF.SetDigitizer(p1234, FloatS(1.2e6), UnsignedS(128), FloatS(40e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 2, false);
	RF.Prepare();
	//RF.SetDigitizer(p1234, FloatS(100e6), UnsignedS(2), UnsignedS(256), FloatS(40e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 2, false);
	RF.SetDigitizer(p12, FloatS(1.3e6), UnsignedS(256), FloatS(41e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 4, FloatS(1e6), RF_IF_FREQUENCY, FloatS(1e3));
	RF.Prepare();
	//RF.SetDigitizer(p12,   FloatS(1.3e6), UnsignedS(1), UnsignedS(128), FloatS(41e6), RF_HIGH_PRECISION, 128, RF_AVERAGE_UTP, 4, FloatS(2e6), RF_IF_FREQUENCY, FloatS(2e3));
	printf("----- GetMeasureSampleRate ----------------------------------------\n");
	fm = RF.GetMeasureSampleRate(p1234[0]);
	fm1 = RF.GetMeasureSampleRate(p1234);
	printf("----- GetMeasureSamples -------------------------------------------\n");
	um = RF.GetMeasureSamples(p1234[0]);
	um1 = RF.GetMeasureSamples(p1234);
	printf("----- GetDigitizerFilterFrequency ---------------------------------\n");
	fm = RF.GetDigitizerFilterFrequency(p1234[0]);
	fm1 = RF.GetDigitizerFilterFrequency(p1234);
	printf("----- GetDigitizerPrecision ---------------------------------------\n");
	RFPrecisionM dpm = RF.GetDigitizerPrecision(p1234[0]);
	RFPrecisionM1D dpm1 = RF.GetDigitizerPrecision(p1234);
	printf("----- GetDigitizerCarrier -----------------------------------------\n");
	fm = RF.GetDigitizerCarrier(p1234[0]);
	fm1 = RF.GetDigitizerCarrier(p1234);
	printf("----- GetDigitizerLOFrequency -------------------------------------\n");
	fm = RF.GetDigitizerLOFrequency(p1234[0]);
	fm1 = RF.GetDigitizerLOFrequency(p1234);
	printf("----- GetDigitizerIFFrequency -------------------------------------\n");
	fm = RF.GetDigitizerIFFrequency(p1234[0]);
	fm1 = RF.GetDigitizerIFFrequency(p1234);
	printf("----- GetDigitizerConverterRate -----------------------------------\n");
	fm = RF.GetDigitizerConverterRate(p1234[0]);
	fm1 = RF.GetDigitizerConverterRate(p1234);
	printf("----- GetDigitizerDecimationRatio ---------------------------------\n");
	um = RF.GetDigitizerDecimationRatio(p1234[1]);
	um1 = RF.GetDigitizerDecimationRatio(p1234);
	printf("----- GetDigitizerLoops -------------------------------------------\n");
	um = RF.GetDigitizerLoops(p1234[1]);
	um1 = RF.GetDigitizerLoops(p1234);
#if 0		//	add to HUT
	//printf("----- ReadPowerUser -----------------------------------------------\n");
	//printf("----- SetMeasureNoiseYFactor --------------------------------------\n");
	//printf("----- GetMeasureNoiseSourceFrequency ------------------------------\n");
	//printf("----- GetMeasureNoiseDUTGain --------------------------------------\n");
	//printf("----- SetMeasureNoiseTermination ----------------------------------\n");
	//printf("----- ReadNoise ---------------------------------------------------\n");
	//printf("----- SetMeasure1PortVector ---------------------------------------\n");
	//printf("----- GetMeasureSequenceMode --------------------------------------\n");
	//printf("----- Read1PortVector ---------------------------------------------\n");
	//printf("----- SetMeasure2PortVector ---------------------------------------\n");
	//printf("----- GetMeasureVectorWait ----------------------------------------\n");
	//printf("----- Read2PortVector ---------------------------------------------\n");
	//printf("----- SetMeasureHarmonic ------------------------------------------\n");
	//printf("----- GetMeasureHarmonic ------------------------------------------\n");
	//printf("----- ReadTimeDomain ----------------------------------------------\n");
	//printf("----- ReadFrequencyDomain -----------------------------------------\n");
	//printf("----- StartMeasure ------------------------------------------------\n");
	//printf("----- Wait --------------------------------------------------------\n");
	//printf("----- GetMeasureIFFrequency ---------------------------------------\n");
	//printf("----- GetMeasureBin -----------------------------------------------\n");
#endif
	printf("----- SetMeasureLOFrequency ---------------------------------------\n");
	RF.SetMeasureLOFrequency(p12, FloatS(1.3e9), FloatS(1.012e6));
	printf("----- GetMeasureIFFrequency ---------------------------------------\n");
	CHECK_EQUAL(FM(1.012e6), RF.GetMeasureIFFrequency(p12));
	printf("----- GetMeasureLOFrequency ---------------------------------------\n");
	CHECK_EQUAL(FM(1.3e9 + 1.012e6), RF.GetMeasureLOFrequency(p12));
	printf("----- GetMeasureLevelOffset ---------------------------------------\n");
	CHECK_EQUAL(FM(1.012e6), RF.GetMeasureLOOffset(p12));
	//printf("----- SetMeasureLevelOffset ---------------------------------------\n");
	//printf("----- GetMeasureLevelOffset ---------------------------------------\n");
	//printf("----- SetMeasureGain ----------------------------------------------\n");
	//printf("----- GetMeasureRFGain --------------------------------------------\n");
	//printf("----- GetMeasureIFGain --------------------------------------------\n");
	printf("----- SetInvalidMeasureValue --------------------------------------\n");
	printf("----- GetInvalidMeasureValue --------------------------------------\n");
	RF.SetInvalidMeasureValue(p12, -1111.11);
	CHECK_EQUAL(-1111.11, RF.GetInvalidMeasureValue(p12));
	RF.SetInvalidMeasureValue(p12, -9999.99);
	CHECK_EQUAL(-9999.99, RF.GetInvalidMeasureValue(p12));
	printf("----- SetTimeout --------------------------------------------------\n");
	RF.SetTimeout(2.5);
	printf("----- GetTimeout --------------------------------------------------\n");
	CHECK_EQUAL(2.5, RF.GetTimeout());
	RF.SetTimeout(1.25);
	CHECK_EQUAL(1.25, RF.GetTimeout());
	//printf("\t ----- Invalid Value -----------------------------------------------------\n");
	printf("----- ReadDigitizerOverrangeFlag ----------------------------------\n");
	RF.ReadDigitizerOverrangeFlag(p1234[0], bm, UTL_VOID);
	RF.ReadDigitizerOverrangeFlag(p1234[0], bm, BM(true, true));
	RF.ReadDigitizerOverrangeFlag(p1234, bm1, UTL_VOID);
	RF.ReadDigitizerOverrangeFlag(p1234, bm1, BM1D(true, true, true, true));

	// miscellaneous
	printf("----- SetPathMode -------------------------------------------------\n");
	//RF.SetPathMode(p1234, RF_PATH_LOCKED);
	//RF.SetPathMode(p1234, RF_PATH_NORMAL);
	printf("----- Initialize --------------------------------------------------\n");
	RF.Initialize();
	printf("----- Terminate ---------------------------------------------------\n");
	RF.Terminate(p1234);
	printf("----- SetQuietMode ------------------------------------------------\n");
	RF.SetQuietMode(false);
	printf("----- GetQuietMode ------------------------------------------------\n");
	bs = RF.GetQuietMode();
	RF.SetMeasure(p1234, RF_SCALAR, 0.0, 1e9, 100e3, 1, RF_AVERAGE_UTP, RF_SYNC_MODE_ASYNCHRONOUS);
	printf("----- GetPathMode -------------------------------------------------\n");
	RFPathModeM pmm = RF.GetPathMode(p1234[0]);
	RFPathModeM1D pmm1 = RF.GetPathMode(p1234);
	printf("----- ConnectIFOutput ---------------------------------------------\n");
	RF.ConnectIFOutput(p1234[0], RF_IF_TO_ANALOG_MONITOR);
	printf("----- DisconnectIFOutput ------------------------------------------\n");
	RF.DisconnectIFOutput(p1234[0]);
	printf("----- GetIFOutputConnectState -------------------------------------\n");
	csm = RF.GetIFOutputConnectState(p1234[0]);
	csm1 = RF.GetIFOutputConnectState(p1234);

	// AutoLoadBoard
	printf("----- AutoLoadBoard -----------------------------------------------\n");
	RFAutoCalStatusS status1 = RF.OpenAutoCalLoadBoard();
	RFAutoCalStatusS status2 = RF.OpenAutoCalLoadBoard(BoolS(true));
	RFAutoCalStatusS status3 = RF.OpenAutoCalLoadBoard(BoolS(false));
	RFAutoCalTypeS type = RF.GetAutoCalLoadBoardType();
	status1 = RF.CloseAutoCalLoadBoard();


	// OverrangeFlag
	printf("----- ReadDigitizerOverrangeFlag ----------------------------------\n");
	BoolM1D overRangeFlagM1D(p1234.GetNumPins(), false);
	BoolM1D simDataM1D(p1234.GetNumPins(), true);
	BoolM overRangeFlagM(false);
	BoolM simDataM(true);


	RF.ReadDigitizerOverrangeFlag(p1234, overRangeFlagM1D, simDataM1D);
	CHECK_EQUAL(simDataM1D, overRangeFlagM1D);
	RF.ReadDigitizerOverrangeFlag(p1234, overRangeFlagM1D);
	CHECK_EQUAL(BoolM1D(p1234.GetNumPins(), false), overRangeFlagM1D);


	RF.ReadDigitizerOverrangeFlag(p1234[0], overRangeFlagM, simDataM);
	CHECK_EQUAL(simDataM, overRangeFlagM);
	RF.ReadDigitizerOverrangeFlag(p1234[0], overRangeFlagM);
	CHECK_EQUAL(BoolM(false), overRangeFlagM);


	RF.ReadDigitizerOverrangeFlag(p1234[1], overRangeFlagM, simDataM);
	CHECK_EQUAL(simDataM, overRangeFlagM);
	RF.ReadDigitizerOverrangeFlag(p1234[1], overRangeFlagM);
	CHECK_EQUAL(BoolM(false), overRangeFlagM);

	RF.DeleteSetup("setup");
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//the following tests are for Hummingbird Licensing
TEST(HBLicensingHBC4)
{
	if (!RF32IsHB) return;

	printf("##### HB Licensing ################################################\n");


  	PinML  p1to8( p1234 + p5678 );
  	CHECK( p1to8.Valid() );


	///////////////////////////////////////////////////
	printf("----- HBC4 No Licenses --------------------------------------------\n");

	LicenseRestriction licenseRestrictionOff (0,0,0,0); //license unavailable for the following tests
	
	//try to measure two pins
	RF.DefineSetup("setup_2pins", p12, RF_MEASURE);
	RF.ResolveSetup("setup_2pins");

	//try to measure four pins
	RF.DefineSetup("setup_4pins", p1234, RF_MEASURE);
	RF.ResolveSetup("setup_4pins");

	//try to measure eight pins
	RF.DefineSetup("setup_8pins", p1to8, RF_MEASURE);
	RF.ResolveSetup("setup_8pins");

	///////////////////////////////////////////
	printf("----- HBC4 1 License ----------------------------------------------\n");

	LicenseRestriction licenseRestriction1HBC4 (0, 1,0,0);

	//try to measure two pins
	RF.DefineSetup("setup_2pins", p12, RF_MEASURE);
	RF.ResolveSetup("setup_2pins");

	//try to measure four pins
	RF.DefineSetup("setup_4pins", p1234, RF_MEASURE);
	RF.ResolveSetup("setup_4pins");

	//try to measure eight pins
	RF.DefineSetup("setup_8pins", p1to8, RF_MEASURE);
	RF.ResolveSetup("setup_8pins");

	/////////////////////////////////////////////

	printf("----- HBC4 2 Licenses ---------------------------------------------\n");

	LicenseRestriction licenseRestriction2HBC4 (0, 2,0,0);

	//try to measure two pins
	RF.DefineSetup("setup_2pins", p12, RF_MEASURE);
	RF.ResolveSetup("setup_2pins");

	//try to measure four pins
	RF.DefineSetup("setup_4pins", p1234, RF_MEASURE);
	RF.ResolveSetup("setup_4pins");

	//try to measure eight pins
	RF.DefineSetup("setup_8pins", p1to8, RF_MEASURE);
	RF.ResolveSetup("setup_8pins");

	RF.DeleteSetup("setup_2pins");
	RF.DeleteSetup("setup_4pins");
	RF.DeleteSetup("setup_8pins");
	//we used 3 different setups here, add to setupNum to pass test in Setup UTs
	setupNum += 3;

}

TEST (HBLicensingSWEPTS)
{

	if (!RF32IsHB) return;

	printf("----- SWEPTS No License -------------------------------------------\n");

	LicenseRestriction licenseRestrictionOff (0, 2, 0, 0); //License is unavailable

	RF.DefineSetup("msr", p56, RF_MEASURE_SWEPT);
	RF.ResolveSetup("msr");

	/////////////////////////////////////////////
	printf("----- SWEPTS 1 License --------------------------------------------\n");

	LicenseRestriction licenseRestrictionOn (0, 2, 1, 0); //License is available

	RF.DefineSetup("msr", p56, RF_MEASURE_SWEPT);
	RF.ResolveSetup("msr");

	RF.DeleteSetup("msr");
	setupNum += 1;
}

TEST (HBLicensingHBF400)
{

	if (!RF32IsHB) return;
   
	PinML  p1to8( p1234 + p5678 );
	CHECK( p1to8.Valid() );
  
	////////////////////////////////////////////////////
	printf("----- HBF400 No Licenses ------------------------------------------\n");
	LicenseRestriction licenseRestriction (0, 2, 1, 0); //no license for HBF400

	RF.DefineSetup("setup_2pins400Mhz", p56, RF_MEASURE);
	RF.ResolveSetup("setup_2pins400Mhz");
	RF.SetDigitizer(p56, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare(); 
  
	/////////////////////////////////
  
	printf("----- HBF400 1 License --------------------------------------------\n");
	LicenseRestriction licenseRestriction1 (1, 2, 1, 0); // 1 License is available
 
	//4 pins
	RF.DefineSetup("setup_4pins400Mhz", p5678, RF_MEASURE);
	RF.ResolveSetup("setup_4pins400Mhz");
	RF.SetDigitizer(p5678, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare(); 


	//8 pins, should error 
	RF.DefineSetup("setup_8pins400Mhz", p1to8, RF_MEASURE);
	RF.ResolveSetup("setup_8pins400Mhz");
	RF.SetDigitizer(p1to8, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare(); 
 
 
	/////////////////////////////////
 
	printf("----- HBF400 2 Licenses -------------------------------------------\n");
	LicenseRestriction licenseRestriction2 (2, 2, 1, 0); //2 Licenses available
 
	//4 pins
	RF.DefineSetup("setup_4pins400Mhz", p5678, RF_MEASURE);
	RF.ResolveSetup("setup_4pins400Mhz");
	RF.SetDigitizer(p5678, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare(); 

	//8 pins
	RF.DefineSetup("setup_8pins400Mhz", p1to8, RF_MEASURE);
	RF.ResolveSetup("setup_8pins400Mhz");
	RF.SetDigitizer(p1to8, 400e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare(); 
	
	RF.DeleteSetup("setup_2pins400Mhz");
	RF.DeleteSetup("setup_4pins400Mhz");
	RF.DeleteSetup("setup_8pins400Mhz");
	setupNum += 3;
	

} 
/////////////////////////////////end of HB licensing tests
#endif

#if 1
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

  // add source setup
  printf("----- Add Source --------------------------------------------------\n");
  RF.DefineSetup("src", p12, RF_SOURCE_CW);
	setupNum++;
  RF.ResolveSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
  CHECK(RF.GetSetups() == S1D("src"));
  CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p12) == RF_DEFAULT_MODE);
  RF.SelectSetup("src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);

  // add measure setup
  printf("----- Add Measure -------------------------------------------------\n");
  RF.DefineSetup("msr", p56, RF_MEASURE);
	setupNum++;
  RF.ResolveSetup("msr");
	CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
  CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "msr");
  CHECK_EQUAL( setupNum - 1, RF.GetCurrentSetupID( RF_SETUP_SRC ) );
  CHECK_EQUAL( setupNum, 	 RF.GetCurrentSetupID( RF_SETUP_MSR ) );

  CHECK(RF.GetSetups() == S1D("src", "msr"));
	CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
  CHECK(RF.GetSetupMode(p56) == RF_MEASURE);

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

  // add source/measure setup
  printf("----- Source/Measure Setup ----------------------------------------\n");
  RF.DefineSetup("srcmsr", p1234, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.DefineSetup("srcmsr", p5678, RF_MEASURE);
	setupNum++;
  RF.ResolveSetup("srcmsr");
  CHECK_EQUAL( setupNum, RF.GetCurrentSetupID( RF_SETUP_SRC ) );
  CHECK_EQUAL( setupNum, RF.GetCurrentSetupID( RF_SETUP_MSR ) );
  CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "srcmsr");
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "srcmsr");
  CHECK(RF.GetSetups() == S1D("srcmsr"));
  CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p12) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p34) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p34) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p1234) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p1234) == RF_GEN_SPLIT);
  CHECK(RF.GetSetupMode(p56) == RF_MEASURE);
  CHECK(RF.GetResourceMode(p56) == RF_DEFAULT_MODE);
	CHECK(RF.GetSetupMode(p78) == RF_MEASURE);
	CHECK(RF.GetResourceMode(p78) == RF_DEFAULT_MODE);
	CHECK(RF.GetSetupMode(p5678) == RF_MEASURE);
	CHECK(RF.GetResourceMode(p5678) == RF_DEFAULT_MODE);

  // remove source/measure setup
  printf("----- Remove Source/Measure ---------------------------------------\n");
  RF.DeleteSetup("srcmsr");
  CHECK(RF.GetSetups() == UTL_VOID);
	CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
	CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
}
#endif

#if 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SOURCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Source)
{
  // display test
  printf("##### Source Setup ################################################\n");

  // modulation setup
  printf("----- Source ------------------------------------------------------\n");
  RF.DefineSetup("setup", p12, RF_SOURCE_CW);
	setupNum++;
  RF.ResolveSetup("setup");
  CHECK(RF.GetSetupMode(p12) == RF_SOURCE_CW);
  CHECK(RF.GetResourceMode(p12) == RF_DEFAULT_MODE);
  RF.SetSource(p12, -1.2, 1.25e9);
  CHECK(RF.GetSourceLevel(p12) == FM(-1.2));
  CHECK(RF.GetSourceFrequency(p12) == FM(1.25e9));
  CHECK(RF.GetSourceConnectState(p12) == EM<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetPathMode(p12) == EM<RF_PATH_MODE>(RF_PATH_NORMAL));
  RF.SetSourceLevelOffset(p12, 1.2);
  CHECK(RF.GetSourceLevelOffset(p12) == FM(1.2));
	RF.SetPathMode(p12, RF_PATH_LOCKED);
	CHECK(RF.GetPathMode(p12) == EM<RF_PATH_MODE>(RF_PATH_LOCKED));
  RF.DeleteSetup("setup");

  // noise setup
  printf("----- Source Noise ------------------------------------------------\n");
	RF.DefineSetup("src", p12, RF_SOURCE_CW);
	RF.ResolveSetup("src");
	RF.SetSource(p12, -10.0, 1e9);
	CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceConnectState(p12) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.DefineSetup("src", p12, RF_SOURCE_NOISE);
	RF.ResolveSetup("src");
	RF.SetSourceNoise(p12, 1e9);
	CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceConnectState(p12) == EM<CONNECT_STATE>(CONNECT_OFF));
	RF.SetNoiseSource(p12, RF_NOISE_ON);
	CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_ON));
	CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.SetNoiseSource(p12, RF_NOISE_OFF);
	CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.SetNoiseSource(p12, RF_NOISE_ON);
	CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_ON));
	CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.DefineSetup("src", p12, RF_SOURCE_CW);
	RF.ResolveSetup("src");
	RF.SetSource(p12, -10.0, 1e9);
	CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceConnectState(p12) == EM<CONNECT_STATE>(CONNECT_ON));
	RF.DeleteSetup("src");

	// modulation setup
	printf("----- Modulation --------------------------------------------------\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
	CHECK(RF.GetSetupMode(p12) == RF_SOURCE_MOD);
	RF.SetSource(p12, -1.2, 1.25e9);
	RF.EnableModulation(p12);
	CHECK(RF.GetModulationState(p12) == BM(true, true));
	RF.DisableModulation(p12);
	CHECK(RF.GetModulationState(p12) == BM(false));
	RF.ConnectAWG(p12, RF_MODULATION_I);
	CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_ON));
	CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_Q) == EM<CONNECT_STATE>(CONNECT_OFF));
	RF.DisconnectAWG(p12);
	CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_Q) == EM<CONNECT_STATE>(CONNECT_OFF));
	//CHECK(RF.GetAWGCarrier(p12, RF_MODULATION_I) == FM(5e9));
	//CHECK(RF.GetAWGQInversion(p12, RF_MODULATION_I) == EM<DSP_Q_INVERSION>(DSP_Q_NORMAL));

	printf("----- Waveforms ---------------------------------------------------\n");
  RF.DefineWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I_Q);
  CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FM(100e6));
  CHECK_CLOSE( FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6 );
	RF.SetWaveformSampleRate("wave", 80e6, RF_MODULATION_I);
	CHECK(RF.GetWaveformSampleRate("wave", RF_MODULATION_I) == FM(80e6));
	RF.SetWaveformFilterFrequency("wave", 25e6, RF_MODULATION_I);
	CHECK_CLOSE(FloatM(25e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_I), 1e-6);
	CHECK_CLOSE(FloatM(20e6), RF.GetWaveformFilterFrequency("wave", RF_MODULATION_Q), 1e-6);
  CHECK(RF.GetWaveformMaxVoltage("wave", RF_MODULATION_I) == FM(1.0));
  CHECK(RF.GetWaveformModulationMode("wave") == RFModulationModeM(RF_MODULATION_I_Q));
  RF.DeleteWaveform("wave");
  RF.DefineComplexWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I_Q);
  RF.DeleteWaveform("wave");
  RF.DefineSineWaveform("wave", p12, 20e6, 1e3, 0.1, RF_MODULATION_I_Q);
  CHECK_CLOSE(FloatM(1e3), RF.GetWaveformFrequency("wave", RF_MODULATION_I), 1e-6);
  CHECK_CLOSE(FloatM(0.1), RF.GetWaveformPhase    ("wave", RF_MODULATION_I), 1e-6);
	RF.DeleteWaveform("wave");

  	printf("----- SetWaveformPAPR GetWaveformPAPR ---------------------------------------------------\n");
  double paprs[] {30.0, 0.1, 0.0};
  RF.DefineSineWaveform("wave1", p12, 20e6, 100e6, 0.0, RF_MODULATION_I_Q, RF_TONE_1);
  CHECK_CLOSE(0.0, RF.GetWaveformPAPR("wave1"), 0.0); // default
  for (auto const &papr : paprs) {
    RF.SetWaveformPAPR("wave1", papr);
    CHECK_CLOSE(papr, RF.GetWaveformPAPR("wave1"), 0.0);
  }
  RF.SelectWaveform("wave1", p12, RF_MODULATION_I_Q, RF_TONE_1);
  if (true) //(isSource2Tones(setupMode)) 
  {
    RF.DefineSineWaveform("wave2", p12, 20e6, 120e6, 0.0, RF_MODULATION_I_Q, RF_TONE_2);
    CHECK_CLOSE(0.0, RF.GetWaveformPAPR("wave2"), 0.0); // default
    for (auto const &papr : paprs) {
      RF.SetWaveformPAPR("wave2", papr);
      CHECK_CLOSE(papr, RF.GetWaveformPAPR("wave2"), 0.0);
    }
    RF.SelectWaveform("wave2", p12, RF_MODULATION_I_Q, RF_TONE_2);
  }
  RF.Prepare();
  RF.EnableModulation(p12);
  if (false) //(!isSource2Tones(setupMode))
    RF.SetSource(p12, -1.1, 1.25e9);
  else
    RF.SetSource(p12, -1.1, 1.25e9, -1.2, 1.75e9);
  CHECK_CLOSE(-1.1, RF.GetSourceLevel(p12, RF_TONE_1), 0.0); // levels without papr correction
//  if (isSource2Tones(setupMode)) //get source level bug for tone 2?
//    CHECK_CLOSE(-1.2, RF.GetSourceLevel(p12, RF_TONE_2), tolerance); // levels without papr correction
  // papr correction can be tested in HUT only. also test that no correction if modulation disabled
  RF.DisableModulation(p12);
  RF.DeleteWaveform("wave1");
  if (true) //(isSource2Tones(setupMode))
    RF.DeleteWaveform("wave2");
    
  printf("----- Markers -----------------------------------------------------\n");
	RF.DefineWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I);
	FloatM1D data(16);
	RF.LoadWaveform("wave", data, UTL_VOID, RF_TONE_1);
  UnsignedM2D	markerData(2, 2, 0);
  markerData[ SITE_1 ][ 0 ][ 0 ] = 4;
  markerData[ SITE_2 ][ 0 ][ 0 ] = 2;
  RF.LoadAWGMarkers( "wave", p12, markerData, true, RF_MODULATION_I, RF_TONE_1 );  
  RF.ClearAWGMarker( "wave", p12, DSP_MARKER_1, RF_MODULATION_I, RF_TONE_1 );  
  RF.DeleteWaveform("wave");
  RF.DeleteSetup("setup");
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Measure)
{
  printf("##### Measure #####################################################\n");

	BoolM bm;   
	FloatM fm;   
	FloatM1D ft, ff, ftd, ffd, fth, ffh, ftu, ffu, ftny, ffny, ftnt, ffnt, ft1, ff1, ft2, ff2;
	FloatM1D f1, f2, fny, fnt;

	printf("----- SetMeasure --------------------------------------------------\n");
	RF.DefineSetup("msr", p56, RF_MEASURE);
	RF.ResolveSetup("msr");
	RF.SetMeasure(p56, RF_REFLECTED, -10.0, 1.2e9, 30.0e3, 4, RF_AVERAGE_UTP);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 245.76e6 : 61.44e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 64 : 16, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(4, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(37, RF.GetMeasureBin(p56));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(1e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1.2e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(1.20111e9, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-10.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(30e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(3.84e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(128, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p56);
	RF.Wait(p56);
	//RF.ReadCalFactorsIF(p56, fm1d);
	//RF.ReadCalFactorsIF(p56, 1.11e6, fm);
	//RF.ReadCalFactorsIF(p56, 1.11e6, 1e3, fm);
	RF.ReadCalFactorsRF(p56, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p56, bm, UTL_VOID); 
	CHECK_EQUAL(false, fm);
	RF.ReadPower(p56, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadPowerUser(p56, 1.11e6, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID); 
	CHECK_EQUAL(-210.0, fm);
	RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, ft, UTL_VOID);
	RF.ReadTimeDomain(p56, 2, 5, RF_DATA_CALIBRATED, ft, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_FFT, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_POWER_FFT, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ff, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_LOG_DBC, RF_DATA_CALIBRATED, ff, UTL_VOID);

	printf("----- SetMeasure (DDC) --------------------------------------------\n");
	RF.SetMeasure(p56, RF_SCALAR, -20.0, 1e9, 0.0, 256, RF_AVERAGE_POWER);
	RF.Prepare();
	CHECK_EQUAL(1.101e6, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 225.4848e6 : 56.3712e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 64 : 16, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(1.101e6, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(256, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(0, RF.GetMeasureBin(p56));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(1e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(1.101e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(1.001101e9, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(1.101e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-20.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_SCALAR, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(220.2e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(3.5232e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(16, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p56);
	//RF.ReadCalFactorsIF(p56, fm1d);
	//RF.ReadCalFactorsIF(p56, 1.11e6, fm);
	//RF.ReadCalFactorsIF(p56, 1.11e6, 1e3, fm);
	//RF.ReadCalFactorsRF(p56, fm); 
	//CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p56, bm, UTL_VOID); 
	RF.ReadPower(p56, fm, UTL_VOID); 
	RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, ftd, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ffd, UTL_VOID);

	printf("----- SetMeasureHarmonics -----------------------------------------\n");
	RF.SetMeasureHarmonic(p56, -7.0, 1.21e9, 4, 10e3, 64);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 32 : 16, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(64, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(111, RF.GetMeasureBin(p56));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(1e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1.21e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(4, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(4.84111e9, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(5.12e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(512, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p56);
	//RF.ReadCalFactorsIF(p56, fm1d);
	//RF.ReadCalFactorsIF(p56, 1.11e6, fm);
	//RF.ReadCalFactorsIF(p56, 1.11e6, 1e3, fm);
	RF.ReadCalFactorsRF(p56, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p56, bm, UTL_VOID); 
	RF.ReadPower(p56, fm, UTL_VOID); 
	RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, fth, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ffh, UTL_VOID);

	printf("----- SetMeasureUser / SetDigitizer -------------------------------\n");
	RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, -20e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
	RF.SetDigitizer(p56, 81.92e6, 8192, 19e6, RF_LOW_PRECISION, 2, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 163.84e6 : 81.92e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 2 : 1, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(RF32IsHB ? 19e6 : 22e6, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(1, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(2, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(2000, RF.GetMeasureBin(p56));
	CHECK_EQUAL(19e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(44e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1.33e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(20e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(1.33e9-20e6, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(-20e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-14.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(81.92e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(8192, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p56);
	//RF.ReadCalFactorsIF(p56, fm1d);
	//RF.ReadCalFactorsIF(p56, 1.11e6, fm);
	//RF.ReadCalFactorsIF(p56, 1.11e6, 1e3, fm);
	RF.ReadCalFactorsRF(p56, fm); CHECK_EQUAL(0.0, fm);
	RF.ReadDigitizerOverrangeFlag(p56, bm, UTL_VOID); 
	RF.ReadPower(p56, fm, UTL_VOID); 
	RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, ftu, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ffu, UTL_VOID);

	printf("----- SetMeasureNoiseYFactor --------------------------------------\n");
	RF.SetMeasureNoiseYFactor(p56, 1.42e9, 1.21e9, p12, 0.25, 4);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 196.608e6 : 98.304e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 8 : 1, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(RF32IsHB ? 21e6 : 22e6, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(8, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(4, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(833, RF.GetMeasureBin(p56));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(25e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1.42e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(4.998e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(1.424998e9, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(4.998e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-200.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_SCALAR, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.25, RF.GetMeasureNoiseDUTGain(p56));
	CHECK_EQUAL(1.21e9, RF.GetMeasureNoiseSourceFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(6e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(24.576e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(4096, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p56);
	RF.ReadPower(p56, fm, UTL_VOID); 
	RF.ReadPowerUser(p56, 1.11e6, fm, UTL_VOID);
	RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, ftny, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ffny, UTL_VOID);
	// FIX RF.ReadNoise(p56, fny, UTL_VOID);

	printf("----- SetMeasureNoiseTermination ----------------------------------\n");
	RF.SetMeasureNoiseTermination(p56, 1.39e9, p12, 0.5, 16);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 196.608e6 : 98.304e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 8 : 1, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(RF32IsHB ? 21e6 : 22e6, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(16, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_LOW_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(16, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(833, RF.GetMeasureBin(p56));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(25e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1.39e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(4.998e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(1.394998e9, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(4.998e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-200.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_SCALAR, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.5, RF.GetMeasureNoiseDUTGain(p56));
	CHECK_EQUAL(1.39e9, RF.GetMeasureNoiseSourceFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(6e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(24.576e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(4096, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p56);
	RF.ReadPower(p56, fm, UTL_VOID); 
	RF.ReadPowerUser(p56, 1.11e6, fm, UTL_VOID);
	RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID);
	RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, ftnt, UTL_VOID);
	RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ffnt, UTL_VOID);
	// FIX RF.ReadNoise(p56, fnt, UTL_VOID);

	printf("----- 1 Port Vector Measure ---------------------------------------\n");
	RF.DefineSetup("msr", p56, RF_MEASURE_VECTOR);
	RF.ResolveSetup("msr");
	RF.SetMeasure1PortVector(p56, -12, 1.55e9, 30e3, 128);
	RF.Prepare();
	CHECK_EQUAL(0.0, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 245.76e6 : 61.44e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 64 : 16, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(2, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(128, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(37, RF.GetMeasureBin(p56));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(1e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1.55e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(1.54889e9, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(-1.11e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-12.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(30e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(3.84e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(128, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p56);
	if ( ! RF32IsHB )
	{
		//RF.ReadCalFactorsIF(p56, fm1d);
		//RF.ReadCalFactorsIF(p56, 1.11e6, fm);
		//RF.ReadCalFactorsIF(p56, 1.11e6, 1e3, fm);
		RF.ReadCalFactorsRF(p56, fm); CHECK_EQUAL(0.0, fm);
		RF.ReadPower(p56, fm, UTL_VOID); 
		RF.ReadPowerUser(p56, 1.11e6, fm, UTL_VOID); 
		RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID); 
		RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, ft1, UTL_VOID);
		RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ff1, UTL_VOID);
		//RF.Read1PortVector(p56, RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, fr2, UTL_VOID);
	}

	printf("----- 2 Port Vector Measure ---------------------------------------\n");
	RF.DefineSetup("msr", p34, p56, RF_MEASURE_VECTOR);
	RF.ResolveSetup("msr");
	RF.SetMeasure2PortVector(p34, p56, -15, 1.33e9, 0.0, 8);
	RF.Prepare();
	CHECK_EQUAL(1.101e6, RF.GetDigitizerCarrier(p56));
	CHECK_EQUAL(RF32IsHB ? 225.4848e6 : 56.3712e6, RF.GetDigitizerConverterRate(p56));
	CHECK_EQUAL(RF32IsHB ? 64 : 16, RF.GetDigitizerDecimationRatio(p56));
	CHECK_EQUAL(1e9, RF.GetDigitizerFilterFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
	CHECK_EQUAL(1.101e6, RF.GetDigitizerLOFrequency(p56));
	CHECK_EQUAL(4, RF.GetDigitizerLoops(p56));
	CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p56));
	CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p56));
	CHECK_EQUAL(8, RF.GetMeasureAverages(p56));
	CHECK_EQUAL(0, RF.GetMeasureBin(p56));
	CHECK_EQUAL(7e6, RF.GetMeasureDiplexerFrequency(p56));
	CHECK_EQUAL(1e6, RF.GetMeasureFilterFrequency(p56));
	CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p56));
	CHECK_EQUAL(1.33e9, RF.GetMeasureFrequency(p56));
	CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
	CHECK_EQUAL(1.101e6, RF.GetMeasureIFFrequency(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
	CHECK_EQUAL(1.328899e9, RF.GetMeasureLOFrequency(p56));
	CHECK_EQUAL(-1.101e6, RF.GetMeasureLOOffset(p56));
	CHECK_EQUAL(-15.0, RF.GetMeasureLevel(p56));
	CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
	CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
	CHECK_EQUAL(220.2e3, RF.GetMeasureResolutionBandwidth(p56));
	CHECK_EQUAL(3.5232e6, RF.GetMeasureSampleRate(p56));
	CHECK_EQUAL(16, RF.GetMeasureSamples(p56));
	RF.StartMeasure(p34);
	if ( ! RF32IsHB )
	{
		//RF.ReadCalFactorsIF(p56, fm1d);
		//RF.ReadCalFactorsIF(p56, 1.11e6, fm);
		//RF.ReadCalFactorsIF(p56, 1.11e6, 1e3, fm);
		RF.ReadCalFactorsRF(p56, fm); CHECK_EQUAL(0.0, fm);
		RF.ReadPower(p56, fm, UTL_VOID); 
		RF.ReadPowerUser(p56, 1.11e6, fm, UTL_VOID); 
		RF.ReadPowerUser(p56, 1.11e6, 1e3, fm, UTL_VOID); 
		RF.ReadTimeDomain(p56, RF_DATA_CALIBRATED, ft2, UTL_VOID);
		RF.ReadFrequencyDomain(p56, RF_LOG_DBM, RF_DATA_CALIBRATED, ff2, UTL_VOID);
		//RF.Read2PortVector(p34, p56, RF_VECTOR_POLAR, RF_DATA_CALIBRATED, fr2, UTL_VOID);
	}

	if (RF32IsHB) //Swept Measure is only possbile with HB
	{
		printf("----- 1 Port Swept Measure ---------------------------------------\n");
		RF.DefineSetup("msr", p56, RF_MEASURE_SWEPT);
		RF.ResolveSetup("msr");
		RF.SetMeasure1PortSwept(p56, -12, 1.55e9, 1.6e9, 500e3);
		RF.Prepare();
		CHECK_EQUAL(300000, RF.GetDigitizerCarrier(p56));
		CHECK_EQUAL(204.8e6, RF.GetDigitizerConverterRate(p56));
		CHECK_EQUAL(64, RF.GetDigitizerDecimationRatio(p56));
		CHECK_EQUAL(1e8, RF.GetDigitizerFilterFrequency(p56));
		CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
		CHECK_EQUAL(300000, RF.GetDigitizerLOFrequency(p56));
		CHECK_EQUAL(202, RF.GetDigitizerLoops(p56));
		CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p56));
		CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p56));
		CHECK_EQUAL(16, RF.GetMeasureAverages(p56));
		CHECK_EQUAL(0, RF.GetMeasureBin(p56));
		CHECK_EQUAL(200e6, RF.GetMeasureDiplexerFrequency(p56));
		CHECK_EQUAL(100e6, RF.GetMeasureFilterFrequency(p56));
		CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p56));
		CHECK_EQUAL(1.55e9, RF.GetMeasureFrequency(p56));
		CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
		CHECK_EQUAL(300000, RF.GetMeasureIFFrequency(p56));
		CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
		CHECK_EQUAL(-300000, RF.GetMeasureLOOffset(p56));
		CHECK_EQUAL(-12.0, RF.GetMeasureLevel(p56));
		CHECK_EQUAL(RF_INCIDENT, RF.GetMeasureMode(p56));
		CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
		CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
		CHECK_EQUAL(100000, RF.GetMeasureResolutionBandwidth(p56));
		CHECK_EQUAL(3.2e6, RF.GetMeasureSampleRate(p56));
		CHECK_EQUAL(32, RF.GetMeasureSamples(p56));
		FloatS1D frequencies =  RF.GetSweptMeasureFrequencies();
		CHECK_EQUAL(101, frequencies.GetSize());
		RF.StartMeasure(p56);
		FloatM1D fr2a;
		FloatM1D fr2b;
		RF.Read1PortSwept(p56, RF_VECTOR_LOG_POLAR, RF_DATA_RAW, fr2a, UTL_VOID);

		printf("----- 2 Port Swept Measure ---------------------------------------\n");
		RF.DefineSetup("msr", p34, p56, RF_MEASURE_SWEPT);
		RF.ResolveSetup("msr");

		RF.SetMeasure2PortSwept(p34, p56, -15.0, 1.33e9, 1.4e9, 500.0e3);
		RF.Prepare();
		CHECK_EQUAL(300000, RF.GetDigitizerCarrier(p56));
		CHECK_EQUAL(204.8e6, RF.GetDigitizerConverterRate(p56));
		CHECK_EQUAL(64, RF.GetDigitizerDecimationRatio(p56));
		CHECK_EQUAL(1e8, RF.GetDigitizerFilterFrequency(p56));
		CHECK_EQUAL(0.0, RF.GetDigitizerIFFrequency(p56));
		CHECK_EQUAL(300000, RF.GetDigitizerLOFrequency(p56));
		CHECK_EQUAL(564, RF.GetDigitizerLoops(p56));
		CHECK_EQUAL(RF_HIGH_PRECISION, RF.GetDigitizerPrecision(p56));
		CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p56));
		CHECK_EQUAL(16, RF.GetMeasureAverages(p56));
		CHECK_EQUAL(0, RF.GetMeasureBin(p56));
		CHECK_EQUAL(200e6, RF.GetMeasureDiplexerFrequency(p56));
		CHECK_EQUAL(100e6, RF.GetMeasureFilterFrequency(p56));
		CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p56));
		CHECK_EQUAL(1.33e9, RF.GetMeasureFrequency(p56));
		CHECK_EQUAL(1, RF.GetMeasureHarmonic(p56));
		CHECK_EQUAL(300000, RF.GetMeasureIFFrequency(p56));
		CHECK_EQUAL(0.0, RF.GetMeasureIFGain(p56));
		CHECK_EQUAL(-300000, RF.GetMeasureLOOffset(p56));
		CHECK_EQUAL(-15.0, RF.GetMeasureLevel(p56));
		CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p56));
		CHECK_EQUAL(0.0, RF.GetMeasureOccupiedBandwidth(p56));
		CHECK_EQUAL(0.0, RF.GetMeasureRFGain(p56));
		CHECK_EQUAL(100000, RF.GetMeasureResolutionBandwidth(p56));
		CHECK_EQUAL(3.2e6, RF.GetMeasureSampleRate(p56));
		CHECK_EQUAL(32, RF.GetMeasureSamples(p56));
		frequencies =  RF.GetSweptMeasureFrequencies();
		CHECK_EQUAL(141, frequencies.GetSize());
		RF.StartMeasure(p34);
		FloatM1D fr3a;
		RF.Read2PortSwept(p34, p56, RF_VECTOR_POLAR, RF_DATA_RAW, fr3a, UTL_VOID);

		//with DUTGain, without wait
		RF.SetMeasure2PortSwept(p34, p56, -15.0, -10.0, 1.33e9, 1.4e9, 500e3, 32);
		RF.Prepare();
		CHECK_EQUAL(32, RF.GetMeasureAverages(p56));

	    // with all params
		RF.SetMeasure2PortSwept(p34, p56, -15.0, -10.0, 1.33e9, 1.4e9, 500e3, 32, 0.05);
		RF.Prepare();
		CHECK_EQUAL(32, RF.GetMeasureAverages(p56));

	}

	RF.DeleteSetup("msr");
}

#if 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTRAINTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Constraints)
{
  // display test
  printf("##### Invalid Constraints #########################################\n");

  RF.Initialize();

  RF.DefineSetup("setup", p12, RF_SOURCE_2TONE);
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Level Tone 1 ------------------------------------------------\n");
  RF.SetSource(p12, -200, 1e9, -20, 2e9);
  RF.SetSource(p12, 40, 1e9, -20, 2e9);
  printf("----- Frequency Tone 1 --------------------------------------------\n");
  RF.SetSource(p12, -20, 1e5, -20, 1e9);
  RF.SetSource(p12, -20, 9e9, -20, 1e9);
  printf("----- Level Tone 2 ------------------------------------------------\n");
  RF.SetSource(p12, -10, 2e9, -100.0, 3e9);
  RF.SetSource(p12, -10, 2e9, 50, 3e9);
  printf("----- Frequency Tone 2 --------------------------------------------\n");
  RF.SetSource(p12, -10, 2e9, -20, 1e3);
  RF.SetSource(p12, -10, 2e9, -20, 9e9);
  printf("----- SetSourceLevelOffset ----------------------------------------\n");
  RF.SetSourceLevelOffset(p12, -200.1);
  RF.SetSourceLevelOffset(p12, 200.1);
  printf("----- Measure Mode ------------------------------------------------\n");
  RF.SetMeasure(p56, (RF_MEASURE_MODE)100, -20.0, 1.2e9, 30.0e3);
  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 9e6, 30.0e3);
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 8.1e9, 30.0e3);
  printf("----- Resolution Bandwidth ----------------------------------------\n");
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 1.2e9, -1);
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 1.2e9, 101.0e3);
  printf("----- Averages ----------------------------------------------------\n");
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 1.2e9, 30.0e3, 0, RF_AVERAGE_POWER);
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 1.2e9, 30.0e3, 65537, RF_AVERAGE_POWER);
  printf("----- Average Mode ------------------------------------------------\n");
  RF.SetMeasure(p56, RF_REFLECTED, -20.0, 1.2e9, 30.0e3, 4, (RF_AVERAGE_MODE)100);
  printf("----- Measure Mode ------------------------------------------------\n");
  RF.SetMeasureUser(p56, (RF_MEASURE_MODE)100, -14, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Level -------------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_INCIDENT, -175.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p56, RF_INCIDENT, 24.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 9e6, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 8.1e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- LO Offset ---------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, -301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, 301e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
  printf("----- Filter Type -------------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, (RF_FILTER_TYPE)100, 44e6, 19e6);
  printf("----- Filter Frequency --------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, -1, 19e6);
  printf("----- Diplexer Frequency ------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, -1);
  printf("----- Occupied Bandwidth ------------------------------------------\n");
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, -1);
  RF.SetMeasureUser(p56, RF_INCIDENT, -14.0, 1.33e9, -1.2e6, 201e6);
  printf("----- Sample Rate -------------------------------------------------\n");
  RF.SetDigitizer(p56, (RF32IsHB ? 488281.0 : 762.0), 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p56, (RF32IsHB ? 4.4e9+1.0 : 736e6), 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.SetDigitizer(p56, 53e6, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, 1.101e6, RF_IF_FREQUENCY, 0.0, false, false);
  printf("----- Samples -----------------------------------------------------\n");
  RF.SetDigitizer(p56, 50e6, 0, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.SetDigitizer(p56, 50e6, (RF32IsHB ? 64 : 16)*1024*1024+1, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("----- Filter Frequency --------------------------------------------\n");
  RF.SetDigitizer(p56, 50e6, 8192, -1, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  printf("----- Precision ---------------------------------------------------\n");
  RF.SetDigitizer(p56, 50e6, 8192, 19e6, (RF_PRECISION)100, 1, RF_AVERAGE_UTP, 1, false);
	if (RF32IsHB)
	{
		printf("----- Envelope Power ----------------------------------------------\n");
		RF.SetMeasure(p56, RF_SCALAR, -10.0, 1e9, 1e3);
		RF.SetMeasureEnvelopePower(p56, 0, 0, 1);
		RF.Prepare();
		RF.SetMeasure(p56, RF_SCALAR, -10.0, 1e9, 1e3);
		RF.SetMeasureEnvelopePower(p56, 4097, 0, 1);
		RF.Prepare();
		RF.SetMeasure(p56, RF_SCALAR, -10.0, 1e9, 1e3);
		RF.SetMeasureEnvelopePower(p56, 1, 4096, 1);
		RF.Prepare();
		printf("----- Envelope Trigger --------------------------------------------\n");
	}
  printf("----- SetSourceLevelOffset ----------------------------------------\n");
  RF.DefineSetup("setup", p12, RF_SOURCE_CW, RF_GEN_SPLIT);
  RF.ResolveSetup("setup");
  RF.SetSourceLevelOffset(p12, -12.1);
  RF.SetSourceLevelOffset(p12, 12.1);
	RF.DeleteSetup("setup");
}
#endif

#if 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Error Messages
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ErrorMessages)
{
  // display test
  printf("##### Error Messages ##############################################\n");
  RF.DefineSetup("setup", p12, RF_SOURCE_2TONE);
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");
  printf("----- Frequency ---------------------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, FM1D(-20.0, -30.0), FM1D(1e9, 2e9), FM1D(30.0e3, 30.0e3));
  printf("----- Resolution Bandwidth ----------------------------------------\n");
  RF.SetMeasure(p56, RF_SCALAR, FM1D(-20.0, -30.0), FM1D(1e9, 1e9), FM1D(30.0e3, 100.0e3));
	// HB only
	if (RF32IsHB)
	{
		printf("----- Envelope Power ----------------------------------------------\n");
		RF.SetMeasure(p56, RF_SCALAR, -10.0, 1e9, 1e3);
		RF.SetMeasureEnvelopePower(p56, 2048, 2049, 1);
		RF.Prepare();
		RF.SetMeasure(p56, RF_SCALAR, -10.0, 1e9, 1e3);
		RF.SetMeasureEnvelopePower(p56, 1, 0, 0);
		RF.Prepare();
		RF.SetMeasureEnvelopePower(p56, 1, 0, 1);
		RF.Prepare();
		printf("----- Envelope Trigger --------------------------------------------\n");
	}
	// SPR 137759
	printf("----- Invalid Setup name ------------------------------------------\n");
  StringS1D preExistingSetups = RF.GetSetups();
	while (preExistingSetups != UTL_VOID)
	{
		RF.DeleteSetup(preExistingSetups[0]);
		preExistingSetups = RF.GetSetups();
	}
	StringS noname;
	RF.DefineSetup(noname, "pinsrc12", RF_SOURCE_CW);
	StringS1D Setups = RF.GetSetups();
	CHECK_EQUAL(UTL_VOID, Setups); 
}
#endif

#if 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UP CONVERSION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Upconversion)
{
  // display test
  printf("##### Up Conversion ###############################################\n");
  RF.DefineSetup("src", p12, RF_SOURCE_MOD);
	RF.DefineSetup("src", p34, RF_MEASURE);
  RF.ResolveSetup("src");
  RF.SetSource(p12, -1.2, 1.25e9);
  FloatM1D IData(4096);
  FloatM1D QData(4096);
  RF.DefineWaveform("wave", p12, 100e6, 20e6, RF_MODULATION_I_Q);
  RF.LoadWaveform("wave", IData, QData, RFToneS(RF_TONE_1));
  RF.DefineComplexWaveform("complexWave", p12, 75e6, 20e6, RF_MODULATION_I_Q);
  RF.LoadWaveform("complexWave", IData, QData, RFToneS(RF_TONE_1));
  RF.ConnectAWG(p12, RF_MODULATION_I);

  RF.SelectWaveform("wave", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();
  CHECK_EQUAL(BM(false), RF.GetAWGUpconversionMode( p12,  RF_MODULATION_I_Q, RF_TONE_1 ) );

  RF.SelectWaveform("complexWave", p12, RF_MODULATION_I_Q, RF_TONE_1);
	RF.SetAWGUpconversion(p12, 5e9, DSP_Q_NORMAL, RF_MODULATION_I_Q);
  RF.Prepare();
  CHECK_EQUAL(BM(true), RF.GetAWGUpconversionMode( p12,  RF_MODULATION_I_Q, RF_TONE_1 ) );

  RF.SelectWaveform("wave", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();
  CHECK_EQUAL(BM(false), RF.GetAWGUpconversionMode( p12,  RF_MODULATION_I_Q, RF_TONE_1 ) );

  RF.SelectWaveform("complexWave", p12, RF_MODULATION_I_Q, RF_TONE_1);
	RF.SetAWGUpconversion(p12, 5e9, DSP_Q_NORMAL, RF_MODULATION_I_Q);
  RF.Prepare();
  CHECK_EQUAL(BM(true), RF.GetAWGUpconversionMode( p12,  RF_MODULATION_I_Q, RF_TONE_1 ) );
}
#endif

#if 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VCO Divider settling delays
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(VcoDivider)
{
  // display test
  printf("##### VcoDivider ##################################################\n");

  /////////////////////////////////////////////////////////////////////
  // Verify that whenever VcoDivider is changed, settling time of 20ms is applied (else 1 ms)
  /////////////////////////////////////////////////////////////////////

  UTL_DELAY_MANAGER* delayManager = UTL_DELAY_MANAGER::GetDelayManager();

  RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");

  RF.SetSource(p12, -1.2, 1.25e9);

  FloatM1D IData(16);
  FloatM1D QData(16);

  //                        awghsb
  // SampleRate            vcoDivider
  //   100MHz                  4
  //    40MHz                  5
  //     1MHz                  6
  //   500KHz                  6
  //   250KHz                  6
  //   100KHz                  8

  printf("----- VCO Divider delay (awghsb) ----------------------------------\n");

  RF.DefineWaveform("wave_100MHz", p12, 100e6, 20e6, RF_MODULATION_I_Q);
  RF.LoadWaveform("wave_100MHz", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_40MHz", p12, 40e6, 20e6, RF_MODULATION_I_Q);
  CHECK_CLOSE(8 msec, delayManager->GetLastQueuedDelay(), 1 usec);
  RF.LoadWaveform("wave_40MHz", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_1MHz", p12, 1e6, 20e6, RF_MODULATION_I_Q);
  CHECK_CLOSE(4 msec, delayManager->GetLastQueuedDelay(), 1 usec);
  RF.LoadWaveform("wave_1MHz", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_500KHz", p12, 500e3, 20e6, RF_MODULATION_I_Q);
  CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);
  RF.LoadWaveform("wave_500KHz", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_250KHz", p12, 250e3, 20e6, RF_MODULATION_I_Q);
  CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);
  RF.LoadWaveform("wave_250KHz", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_100KHz", p12, 100e3, 20e6, RF_MODULATION_I_Q);
  CHECK_CLOSE(4 msec, delayManager->GetLastQueuedDelay(), 1 usec);
  RF.LoadWaveform("wave_100KHz", IData, QData, RFToneS(RF_TONE_1));

  RF.SelectWaveform("wave_100MHz", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  
  CHECK_CLOSE(20 msec, delayManager->GetLastQueuedDelay(), 1 usec);

  RF.SelectWaveform("wave_40MHz", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  
  CHECK_CLOSE(20 msec, delayManager->GetLastQueuedDelay(), 1 usec);

  RF.SelectWaveform("wave_1MHz", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  
  CHECK_CLOSE(20 msec, delayManager->GetLastQueuedDelay(), 1 usec);

  RF.SelectWaveform("wave_500KHz", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  
  CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);

  RF.SelectWaveform("wave_250KHz", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  
  CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);

  RF.SelectWaveform("wave_100KHz", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  
  CHECK_CLOSE(20 msec, delayManager->GetLastQueuedDelay(), 1 usec);

	if (!RF32IsHB)
	{
		printf("----- VCO Divider delay (dighsb) ----------------------------------\n");

		// for SetDigitizer() sets the sample rate, so by time Prepare is called sample rate is 
		// already set and 20ms delay is not posted by Prepare() stmt
		RF.SetDigitizer(p56, 100e6, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);

		RF.SetDigitizer(p56, 40e6, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);

		RF.SetDigitizer(p56, 1e6, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);

		RF.SetDigitizer(p56, 500e3, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);

		RF.SetDigitizer(p56, 250e3, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);

		RF.SetDigitizer(p56, 100e3, 8192, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE(1 msec, delayManager->GetLastQueuedDelay(), 1 usec);
	}
}
#endif


#if 1
TEST(ConverterRate)
{
  // display test
  printf("##### Converter Rate ##############################################\n");
  // DecimationRatio * SampleRate ====>   50MHz ~ 105MHz
  //
  //                       effective    
  //                       Decimation      Decimation     
  // SampleRate              ratio           ratio           divider
  //   10MHz                   8               8               1                        80MHz 
  //     1MHz                 64              16               4                         64MHz
  //   500KHz                128              16               8                         64MHz
  //   250KHz                256              16              16                         64MHz
  //   100KHz                512              16              32                        51.2MHz
	RF.DefineSetup("setup", p56, RF_MEASURE);
	RF.ResolveSetup("setup");
  RF.SetDigitizer(p56, 10e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();  
  CHECK_CLOSE (RF32IsHB? 160e6 : 80e6, RF.GetDigitizerConverterRate(p56), 1); 
  RF.SetDigitizer(p56, 1e6, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();  
  CHECK_CLOSE (RF32IsHB? 128e6 : 64e6, RF.GetDigitizerConverterRate(p56), 1 ); 
  RF.SetDigitizer(p56, 500e3, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();  
	if (!RF32IsHB)
	{
		CHECK_CLOSE (64e6, RF.GetDigitizerConverterRate(p56), 1 ); 
		RF.SetDigitizer(p56, 250e3, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE (64e6, RF.GetDigitizerConverterRate(p56), 1 ); 
		RF.SetDigitizer(p56, 100e3, 256, 19e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
		RF.Prepare();  
		CHECK_CLOSE (51.2e6, RF.GetDigitizerConverterRate(p56), 1 ); 
	}
	RF.DeleteSetup("setup");
}

#endif

#if 1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SAMPLING MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SamplingMode)
{
  // display test
  printf("##### SamplingMode ################################################\n");

  RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
  RF.DefineSetup("setup", p56, RF_MEASURE);
  RF.ResolveSetup("setup");

  RF.SetSource(p12, -1.2, 1.25e9);

  FloatM1D IData(4096);
  FloatM1D QData(4096);

  RF.DefineWaveform("wave_AUTO", p12, 100e6, 10e6, RFSamplingModeS(RF_SAMPLING_AUTO), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_AUTO", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_ZOH", p12, 100e6, 10e6, RFSamplingModeS(RF_ZERO_ORDER_HOLD), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_ZOH", IData, QData, RFToneS(RF_TONE_1));

  RF.DefineWaveform("wave_INTP", p12, 100e6, 10e6, RFSamplingModeS(RF_MINIMUM_INTERPOLATION), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_1));
  RF.LoadWaveform  ("wave_INTP", IData, QData, RFToneS(RF_TONE_1));

  RFSamplingModeM samplingMode;
  
  RF.SelectWaveform("wave_AUTO", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_SAMPLING_AUTO), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_SAMPLING_AUTO), samplingMode);

  RF.SelectWaveform("wave_ZOH", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_ZERO_ORDER_HOLD), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_ZERO_ORDER_HOLD), samplingMode);

  RF.SelectWaveform("wave_INTP", p12, RF_MODULATION_I_Q, RF_TONE_1);
  RF.Prepare();  

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_I, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_MINIMUM_INTERPOLATION), samplingMode);

  samplingMode = RF.GetAWGSamplingMode(p12, RF_MODULATION_Q, RF_TONE_1);
  CHECK_EQUAL(RFSamplingModeM(RF_MINIMUM_INTERPOLATION), samplingMode);
}
#endif

#if 1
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
  RF.DefineSetup("seqSetup", p1234, RFSetupModeS(RF_SOURCE_MOD));
  RF.ResolveSetup("seqSetup");

  RF.SetSource(p1234, FM1D(-10.0, -20.0, -10.0, -20.0), FM1D(1e9, 2e9, 1e9, 2e9), FM1D(-30.0, -40.0, -30.0, -40.0), FM1D(3e9, 4e9, 3e9, 4e9));

  printf("----- DefineWaveform ----------------------------------------------\n");
  RF.DefineWaveform("wave", p1234, FM(1e6), FM(10e6), RFSamplingModeS(RF_SAMPLING_AUTO), RFModulationModeS(RF_MODULATION_I_Q), RFToneS(RF_TONE_BOTH));

  printf("----- LoadWaveform ------------------------------------------------\n");
  FloatM1D  iData(p1234.GetNumPins(), 1.0);
  FloatM1D  qData(p1234.GetNumPins(), 0.5);
  RF.LoadWaveform("wave", iData, qData, true, RFToneS(RF_TONE_1));

  printf("----- DefineSequence ----------------------------------------------\n");
  RF.DefineSequence("sequence", p1234, 100e6, 20e6, RFModulationModeS(RF_MODULATION_I_Q));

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

  dsss = RF.GetSequenceWaveletSettings("sequence", UnsignedS(1), RF_MODULATION_I, RF_TONE_1);  // causes fault

#if 0
  printf("----- SetAWGSequencerJump -----------------------------------------\n");
  RF.SelectWaveform("sequence", p1234, RF_MODULATION_I_Q);
  RF.Prepare();
  RF.SetAWGSequencerJump(p1234, StringM("NonExistingLabel"), RF_MODULATION_I, RF_TONE_1);          // causes fault
  RF.SetAWGSequencerJump(p1234, StringM("label_wave"), RF_MODULATION_I, RF_TONE_1);
#endif
  printf("----- GetSequences ------------------------------------------------\n");
  CHECK_EQUAL( StringS("sequence"), RF.GetSequences(p1234) );

  printf("----- DeleteSequence ----------------------------------------------\n");
  RF.DeleteSequence("sequence");
  printf("----- DeleteWaveform ----------------------------------------------\n");
  RF.DeleteWaveform("wave");
  
  RF.DeleteSetup("seqSetup");
}
#endif

// max UTPAverage is  512 for non-DDC mode
// max UTPAverage is 1024 for DDC mode
#if 1
TEST(UTPAverageConstraints)
{
  // display test
  printf("##### UTPAverageConstraints #######################################\n");

  RF.DefineSetup      ("setup_utpavg", p12, RF_SOURCE_CW);
  RF.DefineSetup      ("setup_utpavg", p56, RF_MEASURE);
  RF.ResolveSetup     ("setup_utpavg");
  RF.SetSource        (p12,  -76, 2e9);
  RF.SetMeasureUser   (p56, RF_SCALAR, -70, 2e9, 1.101e6, RF_FILTER_BAND_PASS, 1.1e6);

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 512, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 1024, RF_AVERAGE_UTP, 1, false);
  RF.Prepare();    // should cause a fault; utpavg of 1024 with non-DDC mode

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 1024, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0) );    
  RF.Prepare();    

  RF.SetDigitizer     (p56, 8.192e6, 8192, 2e6, RF_HIGH_PRECISION, 2048, RF_AVERAGE_UTP, 1, 1.101e6 , RF_IF_FREQUENCY, FloatS(0.0 ) );    
  RF.Prepare();    // should cause a fault; utpavg of 2048 with DDC mode
  
  RF.DeleteSetup("setup_utpavg");
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Initialize)
{
  // display test
  printf("##### Initialize ##################################################\n");

	// initialize hardware
	RF.Initialize();

	// check source defaults (have to create a setup)
  printf("----- Source Defaults ---------------------------------------------\n");
  CHECK(RF.GetSourceLevel(p12)							== FM(0.0));
  CHECK(RF.GetSourceFrequency(p12)					== FM(0.0));
  CHECK(RF.GetSourceConnectState(p12)				== EM<CONNECT_STATE>(CONNECT_OFF));
  CHECK(RF.GetModulationState(p12) == BM(false));
  CHECK(RF.GetSourceLevelOffset(p12) == FM(0.0));
	CHECK(RF.GetSourceNoiseFrequency(p12)			== FM(0.0));
  CHECK(RF.GetNoiseSource(p12) == EM<RF_NOISE_SOURCE>(RF_NOISE_OFF));
  CHECK(RF.GetSourceNoiseConnectState(p12) == EM<CONNECT_STATE>(CONNECT_OFF));

	// check source modulation defaults (need a setup)
	printf("----- Modulation Defaults -----------------------------------------\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
	// FIX CHECK(RF.GetAWGCarrier(p12, RF_MODULATION_I) 											== FM(0.0));
	CHECK(RF.GetAWGQInversion(p12, RF_MODULATION_I) 									== EM<DSP_Q_INVERSION>(DSP_Q_NORMAL));
  // FIX CHECK(RF.GetAWGConnectState(p12, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF));
  // FIX CHECK(RF.GetAWGCommonModeOffset(p12, RF_MODULATION_I) == FM(0.0));
  // FIX CHECK(RF.GetAWGGain(p12, DSP_ANALOG_GAIN, RF_MODULATION_I) == FM(1.0));
  CHECK(RF.GetAWGGain(p12, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FM(1.0));
  // FIX CHECK(RF.GetAWGInterpolationRatio(p12, RF_MODULATION_I) == UM(1));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_1, RF_MODULATION_I)		== BM(false));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_2, RF_MODULATION_I) 		== BM(false));
	CHECK(RF.GetAWGMarkerState(p12, DSP_MARKER_ALL, RF_MODULATION_I)	== BM(false));
  // FIX CHECK(RF.GetAWGInterpolationRatio(p12, RF_MODULATION_I) 					== UM(1));
	CHECK(RF.GetAWGUpconversionMode(p12, RF_MODULATION_I) 						== BM(false));
  RF.DeleteSetup("setup");

  // check measure defaults
  printf("----- Measure Defaults --------------------------------------------\n");
  CHECK(RF.GetMeasureMode(p56) == EM<RF_MEASURE_MODE>(RF_SCALAR));
  CHECK(RF.GetMeasureLevel(p56) == FM(0.0));
  CHECK(RF.GetMeasureFrequency(p56) == FM(0.0));
  CHECK(RF.GetMeasureResolutionBandwidth(p56) == FM(0.0));
  CHECK(RF.GetMeasureAverages(p56) == UM(1));
  CHECK(RF.GetMeasureAverageMode(p56) == EM<RF_AVERAGE_MODE>(RF_AVERAGE_UTP));
  CHECK(RF.GetMeasureLOOffset(p56) == FM(0.0));
  CHECK(RF.GetMeasureFilterType(p56) == EM<RF_FILTER_TYPE>(RF_FILTER_BAND_PASS));
  CHECK(RF.GetMeasureFilterFrequency(p56) == FM(0.0));
  CHECK(RF.GetMeasureDiplexerFrequency(p56) == FM(0.0));
  CHECK(RF.GetMeasureOccupiedBandwidth(p56) == FM(0.0));
  CHECK(RF.GetMeasureSampleRate(p56) == FM(0.0));
  CHECK(RF.GetMeasureSamples(p56) == UM(1));
  CHECK(RF.GetDigitizerPrecision(p56) == EM<RF_PRECISION>(RF_LOW_PRECISION));
  CHECK(RF.GetDigitizerCarrier(p56) == FM(0.0));
  CHECK(RF.GetDigitizerLOFrequency(p56) == FM(0.0));
  CHECK(RF.GetDigitizerIFFrequency(p56) == FM(0.0));
  CHECK(RF.GetDigitizerLoops(p56) == UM(1));
  CHECK(RF.GetMeasureNoiseSourceFrequency(p56) == FM(0.0));
  CHECK(RF.GetMeasureNoiseDUTGain(p56) == FM(0.0));
  CHECK(RF.GetMeasureSequenceMode(p56) == EM<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL));
  CHECK(RF.GetMeasureVectorWait(p56) == FM(0.0));
  CHECK(RF.GetMeasureHarmonic(p56) == UM(1));
  CHECK(RF.GetMeasureIFFrequency(p56) == FM(0.0));
  CHECK(RF.GetMeasureBin(p56) == UM(1));
  CHECK(RF.GetMeasureLOFrequency(p56) 					== FM(0.0));
  CHECK(RF.GetMeasureLevelOffset(p56) == FM(0.0));
  CHECK(RF.GetMeasureRFGain(p56) == FM(0.0));
  CHECK(RF.GetMeasureIFGain(p56) == FM(0.0));
  CHECK(RF.GetInvalidMeasureValue(p56) == FM(UTL_FAIL_VALUE));
  CHECK(RF.GetQuietMode() == false);
  CHECK(RF.GetPathMode(p56) == EM<RF_PATH_MODE>(RF_PATH_NORMAL));
  CHECK(RF.GetIFOutputConnectState(p56) == EM<CONNECT_STATE>(CONNECT_OFF));

	// check measure digitizer defaults (need setup)
	printf("----- Digitizer Defaults ------------------------------------------\n");
	RF.DefineSetup("setup", p56, RF_MEASURE);
	RF.ResolveSetup("setup");
	// FIX CHECK(RF.GetDigitizerConverterRate(p56) == FM(0.0));
	// FIX CHECK(RF.GetDigitizerDecimationRatio(p56) == UM(0, 0));
	// FIX CHECK(RF.GetDigitizerFilterFrequency(p56) == FM(0.0));
  RF.DeleteSetup("setup");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNC REFERENCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void setupRfDig(const PinML &rfPins)
{
  // Setup RF pin as dighsb
  RF.SetMeasure(rfPins, RF_SCALAR, -10.0, 3.5e9, 3e3, 1, RF_AVERAGE_UTP);   //uses 3.072MHz sample rate
}

void setupRfAwg1Tone(const PinML &rfPins)
{
  // Setup RF pin as awghsb
  RF.DefineSineWaveform        ("sineWave",   rfPins, 50e6, 0.16e6, 90.0, RF_MODULATION_I);
  RF.DefineSineWaveform        ("sineWave",   rfPins, 50e6, 0.16e6,  0.0, RF_MODULATION_Q);
  RF.LoadWaveform              ("sineWave",   RF_TONE_1);
  RF.ConnectAWG                (rfPins,       RF_MODULATION_I_Q);
  RF.SetWaveformSampleRate     ("sineWave",   65.536e6, RF_MODULATION_I_Q);
  RF.SetWaveformFilterFrequency("sineWave",   50.0e6, RF_MODULATION_I_Q);
  RF.SelectWaveform            ("sineWave",   rfPins, RF_MODULATION_I_Q);
  RF.SetAWGCommonModeOffset    (rfPins,       0.0, RF_MODULATION_I_Q);
  RF.SetAWGGain                (rfPins,       0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q);
	RF.SetAWGGain                (rfPins,       1.0, DSP_DIGITAL_GAIN, RF_MODULATION_I_Q);
  RF.SetSource                 (rfPins,       -10.0, 2.4e9);
  RF.EnableModulation          (rfPins);
}

void setupRfAwg2Tone(const PinML &rfPins)
{
  // Setup RF pin as awghsb
  RF.DefineSineWaveform        ("sineWave",   rfPins, 50e6, 0.16e6, 90.0, RF_MODULATION_I, RF_TONE_BOTH);
  RF.DefineSineWaveform        ("sineWave",   rfPins, 50e6, 0.16e6,  0.0, RF_MODULATION_Q, RF_TONE_BOTH);
  RF.LoadWaveform              ("sineWave",   RF_TONE_BOTH);
  RF.ConnectAWG                (rfPins,       RF_MODULATION_I_Q, RF_TONE_BOTH);
  RF.SetWaveformSampleRate     ("sineWave",   65.536e6, RF_MODULATION_I_Q, RF_TONE_BOTH);
  RF.SetWaveformFilterFrequency("sineWave",   50.0e6, RF_MODULATION_I_Q, RF_TONE_BOTH);
  RF.SelectWaveform            ("sineWave",   rfPins, RF_MODULATION_I_Q, RF_TONE_BOTH);
  RF.SetAWGCommonModeOffset    (rfPins,       0.0, RF_MODULATION_I_Q, RF_TONE_BOTH);
  RF.SetAWGGain                (rfPins,       0.5, DSP_ANALOG_GAIN, RF_MODULATION_I_Q, RF_TONE_BOTH);
	RF.SetAWGGain                (rfPins,       1.0, DSP_DIGITAL_GAIN, RF_MODULATION_I_Q);
  RF.SetSource                 (rfPins,       -10.0, 2.4e9, -10.0, 2.4e9);
  RF.EnableModulation          (rfPins);
}

void setupAwg(const PinML &awgHsbPins)
{
  DSP.Initialize               (awgHsbPins);
  DSP.DefineSineWaveform       ("SourceWave",  awgHsbPins, 1.0, 0.0, 1e6, 0.0, 48);
  DSP.SetLoopCount             ("SourceWave",  0);
  DSP.SetRange                 ("SourceWave",  0.25);
  DSP.SetFilter                ("SourceWave",  DSP_FILTER_BYPASS, 50.0e6);
  DSP.LoadWaveform             ("SourceWave");
  DSP.SetOffsetMode            (awgHsbPins,    DSP_OFFSET_GROUND);
  DSP.Connect                  (awgHsbPins,    DSP_TO_DUT, DSP_MODE_SE);
  DSP.SetGain                  (awgHsbPins,    1.0, DSP_DIGITAL_GAIN);
  DSP.SetGain                  (awgHsbPins,    1.0, DSP_ANALOG_GAIN);
  DSP.Select                   ("SourceWave",  awgHsbPins);
}

void setupDig(const PinML& digHsbPins)
{
  DSP.Initialize               (digHsbPins);
  DSP.DisableLowSamplingMode   (digHsbPins);
  DSP.DefineWaveform           ("MeasureWave", digHsbPins);
  DSP.SetSampleRate            ("MeasureWave", 6.144e6);
  DSP.SetPoints                ("MeasureWave", 10000);
  DSP.SetFilter                ("MeasureWave", DSP_FILTER_LOW_PASS, 50.0e6);
  DSP.SetRange                 ("MeasureWave", 1.0);
  //DSP.SetOffsetMode            (digHsbPins,    DSP_OFFSET_GROUND);
  //DSP.SetCommonModeOffset      (digHsbPins,    0.0); 
  //DSP.Connect                  (digHsbPins,    DSP_TO_DUT, DSP_MODE_SE);
  DSP.Select                   ("MeasureWave", digHsbPins);
}

TEST(SyncReference1Pos1)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference1Pos1 ##########################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable1");
  
  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML sysIn ("sysTrigIn12");  // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinM  rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", rfmsr, RF_MEASURE_VECTOR);
  RF.ResolveSetup("setup");
  
  // trigger connection management
  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFSYS) -------------------\n");
  RF.ConnectTrigger(rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RFSYS");

  // Other setup
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFSYS) -------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFSYS");

  printf("----- Connect Dest SYS ---- (Sync_SYS_to_RFSYS) -------------------\n");
  SYS.ConnectSyncRef(sysIn, "Sync_SYS_to_RFSYS");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  SYS.DisconnectSyncRef(sysIn);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference1Pos2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference1Pos2 ##########################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable1");
  
  PinM  rfmsr("pinmsr56");    // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", rfmsr, RF_MEASURE_VECTOR);
  RF.ResolveSetup("setup");
  
  printf("----- No connections ----------------------------------------------\n");

  // Other setup
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  RF.DeleteSetup("setup");
}

TEST(SyncReference2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference2 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable2");
  
  PinML sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
  PinML sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_SYS) ----------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RF) ----------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Dest SYS ---- (Sync_RF_to_SYS) ----------------------\n");
  SYS.ConnectSyncRef(sysIn, "Sync_RF_to_SYS");

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RF) ----------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RF");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  SYS.DisconnectSyncRef(sysIn);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference3)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference3 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable3");

  PinML rfsrc("pinsrc12");  // S1= @RF32_1    S2= @RF32_2
  PinML digmsr("digHsb12"); // S1= @DIGHSB1AP S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_DIG) ----------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_DIG", RF_MODULATION_I_Q, RF_TONE_1);

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupDig(digmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Dest DIG ---- (Sync_RF_to_DIG) ----------------------\n");
  DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_RF_to_DIG");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DeleteSetup("setup");
}

TEST(SyncReference4)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference4 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable4");

  PinML rfsrc("pinsrc12");  // S1= @RF32_1 S2= @RF32_2
  PinML rfmsr("pinmsr56");  // S1= @RF32_5 S2= @RF32_6

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_RF) -----------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RF", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RF) -----------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RF");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference4_RF_GEN_SPLIT)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference4_RF_GEN_SPLIT #################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable4");

  PinML rfsrc("pinsrc12");  // S1= @RF32_1 S2= @RF32_2
  PinML rfmsr("pinmsr56");  // S1= @RF32_5 S2= @RF32_6

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD, RF_GEN_SPLIT);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_RF) -----------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RF", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RF) -----------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RF");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference5)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference5 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable5");

  PinML rfsrc("pinsrc12");    // S1= @RF32_1     S2= @RF32_2
  PinML rfmsr("pinmsr56");    // S1= @RF32_5     S2= @RF32_6
  PinML sysIn("sysTrigIn12"); // S1= @SYSTRIGIN1 S2= @SYSTRIGIN2

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_RFSYS) --------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFSYS) --------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFSYS");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Dest SYS ---- (Sync_RF_to_RFSYS) --------------------\n");
  SYS.ConnectSyncRef(sysIn, "Sync_RF_to_RFSYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysIn);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference6)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference6 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable6");

  PinML awgsrc("awgHsb12"); // S1= @AWGHSB1AP S2= @AWGHSB2AP
  PinML rfmsr("pinmsr56");  // S1= @RF32_5    S2= @RF32_6

  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Dest RF ----- (Sync_AWG_to_RF) ----------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_AWG_to_RF");

  // Other setup
  setupAwg(awgsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  AWG ---- (Sync_AWG_to_RF) ----------------------\n");
  DSP.ConnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1, "Sync_AWG_to_RF");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  DSP.DisconnectTrigger(awgsrc, DSP_TRIGGER_MARKER_1);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference7)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference7 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable7");

  PinML rfsrc("pinsrc12");  // S1= @RF32_1    S2= @RF32_2
  PinML rfmsr("pinmsr56");  // S1= @RF32_5    S2= @RF32_6
  PinML digmsr("digHsb12"); // S1= @DIGHSB1AP S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_RFDIG) --------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFDIG", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFDIG) --------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIG");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  // Exception mismatch in test "SyncReference7", suite "DefaultSuite", source file "TestRF32LibEUT.cpp", line 1844.
  // Exception mismatch in test "SyncReference7", suite "DefaultSuite", source file "TestRF32LibEUT.cpp", line 1844.
  // Warning: Sample rate cannot be different for two channels on the same DIGHSB board
  // Hardware type: DIGHSB
  // Site: 1
  // Waveform Name: __RF32_pinmsr56_DIG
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

TEST(SyncReference8)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference8 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable8");

  PinML awgsrc("awgHsb12"); // S1= @AWGHSB1AP S2= @AWGHSB2AP
  PinML rfmsr("pinmsr56");  // S1= @RF32_5    S2= @RF32_6
  PinML digmsr("digHsb12"); // S1= @DIGHSB1AP S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Dest RF ----- (Sync_AWG_to_RFDIG) -------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_AWG_to_RFDIG");

  // Other setup
  setupAwg(awgsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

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

TEST(SyncReference8RevDest)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference8RevDest #######################################\n");

  // prepare sync table
  CHECK(PrepSyncTable("SyncTable8RevDest"));

  PinML awgsrc("awgHsb12"); // S1= @AWGHSB1AP S2= @AWGHSB2AP
  PinML rfmsr("pinmsr56");  // S1= @RF32_5    S2= @RF32_6
  PinML digmsr("digHsb12"); // S1= @DIGHSB1AP S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Dest RF ----- (Sync_AWG_to_DIGRF) -------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_AWG_to_DIGRF");

  // Other setup
  setupAwg(awgsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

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

TEST(SyncReference9)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference9 ##############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable9");

  PinML rfsrc("pinsrc12");    // S1= @RF32_1     S2= @RF32_2
  PinML rfmsr("pinmsr56");    // S1= @RF32_5     S2= @RF32_6
  PinML digmsr("digHsb12");   // S1= @DIGHSB1AP  S2= @DIGHSB2AP
  PinML sysIn("sysTrigIn12"); // S1= @SYSTRIGIN1 S2= @SYSTRIGIN2

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_RFDIGSYS) -----------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFDIGSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFDIGSYS) -----------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);
  setupDig(digmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Dest DIG ---- (Sync_RF_to_RFDIGSYS) -----------------\n");
  DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_RF_to_RFDIGSYS");

  printf("----- Connect Dest SYS ---- (Sync_RF_to_RFDIGSYS) -----------------\n");
  SYS.ConnectSyncRef(sysIn, "Sync_RF_to_RFDIGSYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysIn);
  DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DeleteSetup("setup");
}

TEST(SyncReference10)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference10 #############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable10");
  
  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML sysIn ("sysTrigIn12");  // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML digmsr("digHsb12");     // S1= @DIGHSB1AP   S2= @DIGHSB2AP

  printf("----- No RF -------------------------------------------------------\n");

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_DIGSYS) ------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_DIGSYS");

  printf("----- Connect Dest DIG ---- (Sync_SYS_to_DIGSYS) ------------------\n");
  DSP.ConnectTrigger(digmsr, DSP_TRIGGER_START, "Sync_SYS_to_DIGSYS");

  printf("----- Connect Dest SYS ---- (Sync_SYS_to_DIGSYS) ------------------\n");
  SYS.ConnectSyncRef(sysIn, "Sync_SYS_to_DIGSYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  SYS.DisconnectSyncRef(sysIn);
  DSP.DisconnectTrigger(digmsr, DSP_TRIGGER_START);
}

TEST(SyncReference11Pos1)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference11Pos1 #########################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable11");
  
  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", rfsrc, RF_MEASURE);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFm) ------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFm) ------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm");

  printf("----- Setup rfsrc as DIG ------------------------------------------\n");
  // Other setup
  setupRfDig(rfsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFsRFm) ------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFm");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference11Pos2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference11Pos2 #########################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable11");
  
  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFm) ------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFm) ------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm");

  printf("----- Setup rfsrc as AWG 1 TONE -----------------------------------\n");
  // Other setup
  setupRfAwg1Tone(rfsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFsRFm) ------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFm");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference11Pos3)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference11Pos3 #########################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable11");
  
  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", rfsrc, RF_SOURCE_2TONE_MOD);
  RF.DefineSetup ("setup", rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFm) ------------------\n");
  RF.ConnectTrigger (rfsrc, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm", RF_MODULATION_I_Q, RF_TONE_BOTH);

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFm) ------------------\n");
  RF.ConnectTrigger (rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFm");

  printf("----- Setup rfsrc as AWG 2 TONE -----------------------------------\n");
  // Other setup
  setupRfAwg2Tone(rfsrc);
  setupRfDig(rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFsRFm) ------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFm");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  RF.DisconnectTrigger(rfsrc, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DisconnectTrigger(rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference12)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference12 #############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable12");
  
  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML rfsrc12("pinsrc12");    // S1= @RF32_1      S2= @RF32_2
  PinML rfsrc34("pinsrc34");    // S1= @RF32_3      S2= @RF32_4

  RF.DefineSetup ("setup", rfsrc12, RF_MEASURE);
  RF.DefineSetup ("setup", rfsrc34, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFs) ------------------\n");
  RF.ConnectTrigger (rfsrc12, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFs");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFs) ------------------\n");
  RF.ConnectTrigger (rfsrc34, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFs");

  // Other setup
  setupRfDig(rfsrc12);
  setupRfDig(rfsrc34);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFsRFs) ------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFs");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  RF.DisconnectTrigger(rfsrc12, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfsrc34, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference13)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReference13 #############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable13");
  
  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML rfmsr56("pinmsr56");    // S1= @RF32_5      S2= @RF32_6
  PinML rfmsr78("pinmsr78");    // S1= @RF32_7      S2= @RF32_8

  RF.DefineSetup ("setup", rfmsr56, RF_MEASURE);
  RF.DefineSetup ("setup", rfmsr78, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFmRFm) ------------------\n");
  RF.ConnectTrigger (rfmsr56, DSP_TRIGGER_START, "Sync_SYS_to_RFmRFm");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFmRFm) ------------------\n");
  RF.ConnectTrigger (rfmsr78, DSP_TRIGGER_START, "Sync_SYS_to_RFmRFm");

  // Other setup
  setupRfDig(rfmsr56);
  setupRfDig(rfmsr78);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFmRFm) ------------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFmRFm");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  RF.DisconnectTrigger(rfmsr56, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr78, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference14)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  
  // display test
  printf("##### SyncReference14 #############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable14");

  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML rfsrc12("pinsrc12");    // S1= @RF32_1      S2= @RF32_2
  PinML rfsrc34("pinsrc34");    // S1= @RF32_3      S2= @RF32_4
  PinML rfmsr56("pinmsr56");    // S1= @RF32_5      S2= @RF32_6
  PinML rfmsr78("pinmsr78");    // S1= @RF32_7      S2= @RF32_8

  RF.DefineSetup ("setup", rfsrc12, RF_MEASURE);
  RF.DefineSetup ("setup", rfsrc34, RF_MEASURE);
  RF.DefineSetup ("setup", rfmsr56, RF_MEASURE);
  RF.DefineSetup ("setup", rfmsr78, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFsRFmRFm) ------------\n");
  RF.ConnectTrigger (rfsrc12, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFsRFmRFm");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFsRFmRFm) ------------\n");
  RF.ConnectTrigger (rfsrc34, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFsRFmRFm");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFsRFmRFm) ------------\n");
  RF.ConnectTrigger (rfmsr56, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFsRFmRFm");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsRFsRFmRFm) ------------\n");
  RF.ConnectTrigger (rfmsr78, DSP_TRIGGER_START, "Sync_SYS_to_RFsRFsRFmRFm");

  // Other setup
  setupRfDig(rfsrc12);
  setupRfDig(rfsrc34);
  setupRfDig(rfmsr56);
  setupRfDig(rfmsr56);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFsRFsRFmRFm) ------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsRFsRFmRFm");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  RF.DisconnectTrigger(rfsrc12, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfsrc34, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr56, DSP_TRIGGER_START);
  RF.DisconnectTrigger(rfmsr78, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReference15)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  
  // display test
  printf("##### SyncReference15 #############################################\n");

  // prepare sync table
  PrepSyncTable("SyncTable15");

  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2
  PinML rfsrc12 ("pinsrc12");   // S1= @RF32_1      S2= @RF32_2
  PinML awgmsr12("awgHsb12");   // S1= @AWGHSB1AP   S2= @AWGHSB2AP
  PinML rfmsr56 ("pinmsr56");   // S1= @RF32_5      S2= @RF32_6
  PinML digmsr12("digHsb12");   // S1= @DIGHSB1AP   S2= @DIGHSB2AP

  RF.DefineSetup ("setup", rfsrc12, RF_MEASURE);
  RF.DefineSetup ("setup", rfmsr56, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsAwgRFmDig) ------------\n");
  RF.ConnectTrigger (rfsrc12, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig");

  printf("----- Connect Dest RF ----- (Sync_SYS_to_RFsAwgRFmDig) ------------\n");
  RF.ConnectTrigger (rfmsr56, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig");

  // Other setup
  setupRfDig(rfsrc12);
  setupRfDig(rfmsr56);
  setupAwg(awgmsr12);
  setupDig(digmsr12);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RFsAwgRFmDig) ------------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RFsAwgRFmDig");

  printf("----- Connect Dest AWG ---- (Sync_SYS_to_RFsAwgRFmDig) ------------\n");
  DSP.ConnectTrigger(awgmsr12, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig");

  printf("----- Connect Dest DIG ---- (Sync_SYS_to_RFsAwgRFmDig) ------------\n");
  DSP.ConnectTrigger(digmsr12, DSP_TRIGGER_START, "Sync_SYS_to_RFsAwgRFmDig");

  SYS.GenerateTrigger(sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(sysOut);
  RF.DisconnectTrigger (rfsrc12,  DSP_TRIGGER_START);
  RF.DisconnectTrigger (rfmsr56,  DSP_TRIGGER_START);
  DSP.DisconnectTrigger(awgmsr12, DSP_TRIGGER_START);
  DSP.DisconnectTrigger(digmsr12, DSP_TRIGGER_START);
  RF.DeleteSetup("setup");
}

TEST(SyncReferenceMultiSetup1Pos1)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceMultiSetup1Pos1 ####################################\n");
  
  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup1");

  PinML su1_sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML su1_rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML su2_sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
  PinML su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  printf("---------------------------------------------------------- setup1 -\n");
  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.ResolveSetup("setup1");

  printf("----- Connect Src  RF ----- (Sync_RF_to_SYS) ----------------------\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  // Other setup
  setupRfAwg1Tone(su1_rfsrc);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Dest SYS ---- (Sync_RF_to_SYS) ----------------------\n");
  SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(su1_sysIn);
  RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);
  RF.DeleteSetup("setup1");

  printf("---------------------------------------------------------- setup2 -\n");
  RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup2");
  
  printf("----- Connect Dest RF ----- (Sync_SYS_to_RF) ----------------------\n");
  RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF");

  // Other setup
  setupRfDig(su2_rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RF) ----------------------\n");
  SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF");

  SYS.GenerateTrigger(su2_sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(su2_sysOut);
  RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup2");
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
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
  
  // display test
  printf("##### SyncReferenceMultiSetup1Pos1NoDelete ############################\n");

  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup1");

  PinML su1_sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML su1_rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML su2_sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
  PinML su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  printf("---------------------------------------------------------- setup1 -\n");
  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.ResolveSetup("setup1");

  printf("----- Connect Src  RF ----- (Sync_RF_to_SYS) ----------------------\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);

  printf("---------------------------------------------------------- setup2 -\n");
  RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup2");
  
  printf("----- Connect Dest RF ----- (Sync_SYS_to_RF) ----------------------\n");
  RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF");

  printf("----- Befor RF.Prepare on 2 --------------------------------------------------\n");
  StringS syncRefA("Sync_RF_to_SYS"), syncRefB("Sync_SYS_to_RF");
  PinM subsPinA("pinsrc12_AWG_I_1_0"), subsPinB("pinmsr56_DIG");
  IntM1D line(1);
  bool haveLine = false;

  // Before the Prepare on SetupB, we still have an allocation for SetupA - Trigger source.
  CHECK_EQUAL(TRUE,  UTL_GetSyncRefSourceLine(syncRefA, subsPinA, line));
  CHECK_EQUAL(FALSE, UTL_GetSyncRefDestinationLine(syncRefA, subsPinA, line)); // Assure Trigger Source does not respond to destination check.

  RF.Prepare ();

  // After the Prepare on SetupB, we have an allocation for SetupB - Trigger Destination, but not SetupA - Trigger Source.
  CHECK_EQUAL(FALSE, UTL_GetSyncRefSourceLine(syncRefA, subsPinA, line));
  CHECK_EQUAL(FALSE, UTL_GetSyncRefDestinationLine(syncRefA, subsPinA, line)); // Assure Trigger Source does not respond to destination check.
  CHECK_EQUAL(FALSE, UTL_GetSyncRefSourceLine(syncRefB, subsPinB, line));  // Assure Trigger Destination does not respond to source check.
  CHECK_EQUAL(TRUE, UTL_GetSyncRefDestinationLine(syncRefB, subsPinB, line));

  RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START);

  printf("----- Connect Src  RF ----- (Sync_RF_to_SYS) ----------------------\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  // After the Prepare on SetupA, we still have an allocation for SetupA Trigger Source, but not SetupB Trigger Destination.
  CHECK_EQUAL(TRUE, UTL_GetSyncRefSourceLine(syncRefA, subsPinA, line));
  CHECK_EQUAL(FALSE, UTL_GetSyncRefDestinationLine(syncRefA, subsPinA, line)); // Again assure no Source/Destination crossover.
  CHECK_EQUAL(FALSE, UTL_GetSyncRefDestinationLine(syncRefB, subsPinB, line));
  CHECK_EQUAL(FALSE, UTL_GetSyncRefSourceLine(syncRefB, subsPinB, line)); // Again assure no Source/Destination crossover.

  RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  RF.DeleteSetup("setup1");
  RF.DeleteSetup("setup2");
}

TEST(SyncReferenceMultiSetup1Neg1)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceMultiSetup1Neg1 ################################\n");

  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup1");

  PinML su1_sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML su1_rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML su2_sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
  PinML su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.ResolveSetup("setup1");

  printf("----- Connect Src  RF ----- (Sync_RF_to_SYS) ------- OK--- setup1 -\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup2");
  
  printf("----- Connect setup2 before RF.Prepare for setup1 -----------------\n");
  printf("----- Connect Dest RF ----- (Sync_SYS_to_RF) --------OK----setup2 -\n");
  RF.ConnectTrigger(su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF");

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RF) ------- ERROR setup2 -\n");
  SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF");

  printf("----- Connect setup1 before RF.Prepare for setup1 -----------------\n");
  printf("----- Connect Dest SYS ---- (Sync_RF_to_SYS) ------- ERROR setup1 -\n");
  SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(su1_sysIn);
  SYS.DisconnectSyncRef(su2_sysOut);

  RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);

  RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START);

  RF.DeleteSetup("setup1");
  RF.DeleteSetup("setup2");
}

TEST(SyncReferenceMultiSetup1Pos2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceMultiSetup1Pos2 ################################\n");
  
  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup1");

  PinML su1_sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML su1_rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML su2_sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
  PinML su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.ResolveSetup("setup1");

  printf("----- Connect Src  RF ----- (Sync_RF_to_SYS) ------------- setup1 -\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  // Other setup
  setupRfAwg1Tone(su1_rfsrc);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup2");
  
  printf("----- Connect Dest RF ----- (Sync_SYS_to_RF) ------------- setup2 -\n");
  RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF");

  // Other setup
  setupRfDig(su2_rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

  printf("----- Connect Dest SYS ---- (Sync_RF_to_SYS) ------- OK -- setup1 -\n");
  SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS");

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RF) ------- OK -- setup2 -\n");
  SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF");

  SYS.GenerateTrigger(su2_sysOut);

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(su1_sysIn);
  SYS.DisconnectSyncRef(su2_sysOut);

  RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);

  RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START);

  RF.DeleteSetup("setup1");
  RF.DeleteSetup("setup2");
}

TEST(SyncReferenceMultiSetup1Neg3)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceMultiSetup1Neg3 ################################\n");

  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup1");

  PinML su1_sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML su1_rfsrc("pinsrc12");      // S1= @RF32_1      S2= @RF32_2
  PinML su2_sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
  PinML su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.ResolveSetup("setup1");

  printf("----- Connect Src  RF ----- (Sync_RF_to_SYS) ------------- setup1 -\n");
  RF.ConnectTrigger (su1_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  RF.DefineSetup ("setup2", su2_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup2");
  
  printf("----- Connect before RF.Prepare -----------------------------------\n");
  printf("----- Connect Dest RF ----- (Sync_SYS_to_RF) ------------- setup2 -\n");
  RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_SYS_to_RF");

  printf("----- Connect Dest SYS ---- (Sync_RF_to_SYS) ------- ERROR setup1 -\n");
  SYS.ConnectSyncRef(su1_sysIn, "Sync_RF_to_SYS");

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RF) ------- ERROR setup2 -\n");
  SYS.ConnectSyncRef(su2_sysOut, "Sync_SYS_to_RF");

  printf("----- Skip RF.Prepare() and insure that next test passes ----------\n");

  // cleanup
  printf("----- Disconnect and Delete ---------------------------------------\n");
  SYS.DisconnectSyncRef(su1_sysIn);
  SYS.DisconnectSyncRef(su2_sysOut);

  RF.DisconnectTrigger(su1_rfsrc, DSP_TRIGGER_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1);

  RF.DisconnectTrigger(su2_rfmsr, DSP_TRIGGER_START);
  RF.DeleteSetup("setup1");
  RF.DeleteSetup("setup2");
}

TEST(SyncReferenceMultiSetup2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceMultiSetup2 ####################################\n");

  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup2");

  PinML su1_rfsrc("pinsrc12");     // S1= @RF32_1      S2= @RF32_2
  PinML su1_rfmsr("pinmsr56");     // S1= @RF32_5      S2= @RF32_6
  PinML su1_digmsr("digHsb12");    // S1= @DIGHSB1AP   S2= @DIGHSB2AP
  PinML su1_sysIn("sysTrigIn12");  // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2

  PinML su2_rfsrc("pinsrc34");     // S1= @RF32_3      S2= @RF32_4
  PinML su2_rfmsr("pinmsr78");     // S1= @RF32_7      S2= @RF32_8
  PinML su2_sysIn("sysTrigIn34");  // S1= @SYSTRIGIN3  S2= @SYSTRIGIN4

  PinML norf_awgsrc("awgHsb12");   // S1= @AWGHSB1AP   S2= @AWGHSB2AP
  PinML norf_sysIn("sysTrigIn56"); // S1= @SYSTRIGIN5  S2= @SYSTRIGIN6

  printf("---------------------------------------------------------- setup1 -\n");
  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup1", su1_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup1");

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

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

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
  
  printf("----- Connect Src  RF ----- (Sync_RF_to_RFSYS) --------------------\n");
  RF.ConnectTrigger (su2_rfsrc, DSP_TRIGGER_MARKER_1, "Sync_RF_to_RFSYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect Dest RF ----- (Sync_RF_to_RFSYS) --------------------\n");
  RF.ConnectTrigger (su2_rfmsr, DSP_TRIGGER_START, "Sync_RF_to_RFSYS");

  // Other setup
  setupRfDig(su2_rfsrc);
  setupRfDig(su2_rfmsr);

  printf("----- RF.Prepare --------------------------------------------------\n");
  RF.Prepare ();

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

TEST(SyncReferenceMultiSetup2Neg)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceMultiSetup2Neg #################################\n");

  // prepare sync table
  PrepSyncTable("SyncTableMultiSetup2");

  PinML su1_rfsrc("pinsrc12");     // S1= @RF32_1      S2= @RF32_2
  PinML su1_rfmsr("pinmsr56");     // S1= @RF32_5      S2= @RF32_6
  PinML su1_digmsr("digHsb12");    // S1= @DIGHSB1AP   S2= @DIGHSB2AP
  PinML su1_sysIn("sysTrigIn12");  // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2

  PinML su2_rfsrc("pinsrc34");     // S1= @RF32_3      S2= @RF32_4
  PinML su2_rfmsr("pinmsr78");     // S1= @RF32_7      S2= @RF32_8
  PinML su2_sysIn("sysTrigIn34");  // S1= @SYSTRIGIN3  S2= @SYSTRIGIN4

  PinML norf_awgsrc("awgHsb12");   // S1= @AWGHSB1AP   S2= @AWGHSB2AP
  PinML norf_sysIn("sysTrigIn56"); // S1= @SYSTRIGIN5  S2= @SYSTRIGIN6

  RF.DefineSetup ("setup1", su1_rfsrc, RF_SOURCE_MOD);
  RF.DefineSetup ("setup1", su1_rfmsr, RF_MEASURE);
  RF.ResolveSetup("setup1");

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

TEST(SyncReferencePosNoPrepare1)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferencePosNoPrepare1 ##################################\n");

  // prepare sync table
  PrepSyncTable("SyncTablePosNoPrepare1");

  PinML sysIn("sysTrigIn56"); // S1= @SYSTRIGIN5  S2= @SYSTRIGIN6

  printf("----- Connect Dest SYS ---- (Sync_AWG_to_SYS) ------ OK --- no rf -\n");
  SYS.ConnectSyncRef(sysIn, "Sync_AWG_to_SYS");
}

TEST(SyncReferencePosNoPrepare2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferencePosNoPrepare2 ##################################\n");

  // prepare sync table
  PrepSyncTable("SyncTablePosNoPrepare2");

  PinML sysOut("sysTrigOut12"); // S1= @SYSTRIGOUT1 S2= @SYSTRIGOUT2

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_DIGSYS) --- OK --- no rf -\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_DIGSYS");
}

TEST(SyncReferenceNegNoPrepare1)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceNegNoPrepare1 ##################################\n");

  // prepare sync table
  PrepSyncTable("SyncTableNegNoPrepare1");

  PinML sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2

  printf("----- Connect Dest SYS ---- (Sync_RF_to_SYS) ------- ERROR --------\n");
  SYS.ConnectSyncRef(sysIn, "Sync_RF_to_SYS");
}

TEST(SyncReferenceNegNoPrepare2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

  // display test
  printf("##### SyncReferenceNegNoPrepare2 ##################################\n");

  // prepare sync table
  PrepSyncTable("SyncTableNegNoPrepare2");

  PinML sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6

  printf("----- Connect Src  SYS ---- (Sync_SYS_to_RF) ------- ERROR --------\n");
  SYS.ConnectSyncRef(sysOut, "Sync_SYS_to_RF");
}

TEST(SyncReferenceRfConnectTriggerNeg1)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
  
  // display test
  printf("##### SyncReferenceRfConnectTriggerNeg1 ###########################\n");

  // prepare sync table
  PrepSyncTable("SyncTable2");
  
  PinML sysOut("sysTrigOut56"); // S1= @SYSTRIGOUT5 S2= @SYSTRIGOUT6
  PinML sysIn("sysTrigIn12");   // S1= @SYSTRIGIN1  S2= @SYSTRIGIN2
  PinML p122("pinsrc12");    // S1= @RF32_1      S2= @RF32_2
  PinML rfpin34("pinsrc34");    // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", p122, RF_SOURCE_MOD);
  RF.DefineSetup ("setup", rfpin34, RF_SOURCE_MOD);
  RF.ResolveSetup("setup");
  
  printf("----- Connect bad  RF ----- (Sync_RF_to_SYS) ------- ERROR --------\n");
  RF.ConnectTrigger (rfpin34, DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);

  printf("----- Connect bad  RF ----- (Sync_RF_to_SYS) ------- ERROR --------\n");
  RF.ConnectTrigger (PinML(p122+rfpin34), DSP_TRIGGER_MARKER_1, "Sync_RF_to_SYS", RF_MODULATION_I_Q, RF_TONE_1);
}

TEST(SyncReferenceRfConnectTriggerNeg2)
{
  UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
  
  // display test
  printf("##### SyncReferenceRfConnectTriggerNeg2 ###########################\n");

  // prepare sync table
  PrepSyncTable("SyncTable13");
  
  PinML p122("pinsrc12");    // S1= @RF32_1      S2= @RF32_2
  PinML rfpin56("pinmsr56");    // S1= @RF32_5      S2= @RF32_6

  RF.DefineSetup ("setup", p122, RF_MEASURE);
  RF.DefineSetup ("setup", rfpin56, RF_MEASURE);
  RF.ResolveSetup("setup");

  printf("----- Connect bad  RF ----- (Sync_SYS_to_RFmRFm) ------------------\n");
  RF.ConnectTrigger (p122, DSP_TRIGGER_START, "Sync_SYS_to_RFmRFm");

  printf("----- Connect bad  RF ----- (Sync_SYS_to_RFmRFm) ------------------\n");
  RF.ConnectTrigger (p122+rfpin56, DSP_TRIGGER_START, "Sync_SYS_to_RFmRFm");
}

TEST(AddCalFreq)
{
    printf("##### AddCalFreq ##################################################\n");
    int ii = 0;

    StringS csvFile("/tmp/RF32AddCalFreqTest.csv");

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

TEST(RFUserCal)
{
   printf("##### RFUserCal ###################################################\n");


   // This test has moved to /vobs/idrivers/common/unit_test/TestRFUserCal.cpp.
   // What we want to test here is that RF32 can successfully use the object.

  system("cp RFCalSample.s2p RF_1.s2p");
  system("cp RFCalSample.s2p RF_2.s2p");
  system("cp RFCalSample.s2p RF_5.s2p");
  system("cp RFCalSample.s2p RF_6.s2p");
  system("chmod 666 RF_*.s2p");

  PinML su1_rfsrc = "pinsrc12";      // S1= @RF32_1      S2= @RF32_2
  PinM su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6

    for (int i = 0; i < su1_rfsrc.GetNumPins(); i++)
        {
            for (SiteIter s = ActiveSites.Begin(); ! s.End(); ++s) 
                {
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

                    RFUserCal cal2(su2_rfmsr);
                    cal2.Load(".");
                    RF.SetUserCal(cal2);
                    RF.ClearUserCal();
                }
        }
}



  
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPRs
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SPR146153)
{
	printf("##### SPR 146153 ##################################################\n");
	RF.Initialize();
	RF.DefineSetup("setup", p12, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.StartMeasure(p12);
	RF.StartMeasure(p12);
	RF.Prepare();
	RF.Prepare();
	RF.SetMeasure(p12, RF_SCALAR, -10.0, 1e9, 1e3, 1, RF_AVERAGE_UTP);
	RF.StartMeasure(p12);
	RF.Prepare();
	RF.StartMeasure(p12);
}

TEST(SPR147882)
{
	printf("##### SPR 147882 ##################################################\n");
	RF.DefineSetup("setup", p12, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SetDigitizer(p12, 1.2e6, 128);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_LOW_PRECISION, RF_LOW_PRECISION));
	RF.SetDigitizer(p12, 1.2e6, 128, 40e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_HIGH_PRECISION, RF_HIGH_PRECISION));
	RF.SetDigitizer(p12, 1.2e6, 128, 40e6, RF_LOW_PRECISION, 128, RF_AVERAGE_UTP, 1, false);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_LOW_PRECISION, RF_LOW_PRECISION));
	RF.SetDigitizer(p12, 1.2e6, 128, 40e6, RF_LOW_PRECISION, 128, RF_AVERAGE_POWER, 1, false);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_LOW_PRECISION, RF_LOW_PRECISION));
	RF.SetMeasure(p12, RF_REFLECTED, -10.0, 1.2e9, 30.0e3, 4, RF_AVERAGE_UTP);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_HIGH_PRECISION, RF_HIGH_PRECISION));
	RF.SetMeasure(p12, RF_REFLECTED, -10.0, 1.2e9, 30.0e3);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_LOW_PRECISION, RF_LOW_PRECISION));
	RF.SetMeasureNoiseYFactor(p12, 1.42e9, 1.21e9, p12, 0.25, 1);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_LOW_PRECISION, RF_LOW_PRECISION));
	RF.SetMeasureNoiseYFactor(p12, 1.42e9, 1.21e9, p12, 0.25, 128);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_LOW_PRECISION, RF_LOW_PRECISION));
	RF.DefineSetup("setup", p12, RF_MEASURE_VECTOR);
	RF.ResolveSetup("setup");
	RF.SetMeasure1PortVector(p12, -12, 1.55e9, 30e3, 1);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_LOW_PRECISION, RF_LOW_PRECISION));
	RF.SetMeasure1PortVector(p12, -12, 1.55e9, 30e3, 64);
	RF.Prepare();
	CHECK(RF.GetDigitizerPrecision(p12) == EM<RF_PRECISION>(RF_HIGH_PRECISION, RF_HIGH_PRECISION));
}

TEST(SPR142450)
{
	printf("##### SPR 142450 ##################################################\n");
  RF.OpenAutoCalLoadBoard(false);
	FloatM1D data;
	RF.ReadAutoCalLoadBoardFactors(p12, RF_AUTOCAL_THRU, 1e9, data, UTL_VOID);
	RF.ReadAutoCalLoadBoardFactors(p12, RF_AUTOCAL_THRU_10DB, 1e9, data, UTL_VOID);
	RF.CloseAutoCalLoadBoard(false);
}

TEST(SPR158154)
{
  // display test
  printf("##### SPR 158154 ##################################################\n");

	// define setup
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");

	// loop modulation, sampling, complex, scaling
	FloatM1D I(1024, 1.0);
	FloatM1D Q(1024, 1.0);
	const char* sampling_str[] = {"Auto Sampling", "Min Interpolation", "Zero Order Hold"};
	const char* modulation_str[] = {"I", "Q", "I/Q"};
	for (RF_MODULATION_MODE modulation = RF_MODULATION_I ; modulation <= RF_MODULATION_I_Q ; modulation = (RF_MODULATION_MODE)(((int)modulation)+1))
		for (RF_SAMPLING_MODE sampling = RF_SAMPLING_AUTO ; sampling <= RF_ZERO_ORDER_HOLD ; sampling = (RF_SAMPLING_MODE)(((int)sampling)+1))
			for (int comp = 0 ; comp <= 1 ; comp++)
				for (int scaling = 0 ; scaling <= 1 ; scaling++)
				{
					// TO BE FIXED
					if (modulation == RF_MODULATION_Q)
						continue;
					// invalid mode
					if (sampling == RF_ZERO_ORDER_HOLD && scaling)
						continue;
					printf("----- Arbitrary %s %s%s%s\n", modulation_str[modulation], sampling_str[sampling], scaling ? " Scaled" : "", comp ? " Complex" : "");
					for (double sample_rate = (comp == 1 ? 125e6 : 250e6) ; sample_rate >= 2e6 ; sample_rate /= 2.0)
					{
						if (!comp)
							RF.DefineWaveform("wave", p12, sample_rate, 0.0, sampling, modulation, RF_TONE_1);
						else
						{
							RF.DefineComplexWaveform("wave", p12, sample_rate, 0.0, modulation, RF_TONE_1);
							RF.SetAWGUpconversion(p12, 0.0, DSP_Q_NORMAL, modulation, RF_TONE_1);
						}
						RF.LoadWaveform("wave", modulation == RF_MODULATION_Q ? UTL_VOID : I, modulation == RF_MODULATION_I ? UTL_VOID : Q, scaling, RF_TONE_1);
						RF.SelectWaveform("wave", p12, modulation, RF_TONE_1 );
						RF.EnableModulation(p12);
						RF.Prepare();
						RF_MODULATION_MODE mod = modulation == RF_MODULATION_I_Q ? RF_MODULATION_I : modulation;
						FloatM cr = RF.GetAWGConverterRate(p12, mod);
						FloatM sr = RF.GetWaveformSampleRate("wave", mod);
						UnsignedM hw = RF.GetAWGInterpolationRatio(p12, mod, RF_TONE_1, RF_HW_INTERPOLATION);
						UnsignedM sw = RF.GetAWGInterpolationRatio(p12, mod, RF_TONE_1, RF_SW_INTERPOLATION); 
						CHECK_CLOSE(cr, sr*hw*sw, 1e-9);
						UnsignedM overall = RF.GetAWGInterpolationRatio(p12, mod, RF_TONE_1); 
						CHECK_CLOSE(cr, sr*overall, 1e-9);
						RF.DisableModulation(p12);
						RF.DeleteWaveform("wave");
					}
				}
	for (RF_MODULATION_MODE modulation = RF_MODULATION_I ; modulation <= RF_MODULATION_I_Q ; modulation = (RF_MODULATION_MODE)(((int)modulation)+2))
		for (RF_SAMPLING_MODE sampling = RF_SAMPLING_AUTO ; sampling <= RF_ZERO_ORDER_HOLD ; sampling = (RF_SAMPLING_MODE)(((int)sampling)+1))
			for (int scaling = 0 ; scaling <= 1 ; scaling++)
			{
				printf("----- Sinewave %s %s %s\n", modulation_str[modulation], sampling_str[sampling], scaling ? "Scaled" : "");
				for (double tone = 1e3 ; tone <= 100e6 ; tone *= 10.0)
				{
					RF.DefineSineWaveform("wave", p12, 0.0, tone, 0.0, sampling, modulation, RF_TONE_1);
					RF.LoadWaveform("wave", scaling, RF_TONE_1);
					RF.SelectWaveform("wave", p12, modulation, RF_TONE_1);
					RF.EnableModulation(p12);
					RF.Prepare();
					RF_MODULATION_MODE mod = modulation == RF_MODULATION_I_Q ? RF_MODULATION_I : modulation;
					FloatM cr = RF.GetAWGConverterRate(p12, mod);
					FloatM sr = RF.GetWaveformSampleRate("wave", mod);
					UnsignedM hw = RF.GetAWGInterpolationRatio(p12, mod, RF_TONE_1, RF_HW_INTERPOLATION);
					UnsignedM sw = RF.GetAWGInterpolationRatio(p12, mod, RF_TONE_1, RF_SW_INTERPOLATION); 
					CHECK_CLOSE(cr, sr*hw*sw, 1e-9);
					UnsignedM overall = RF.GetAWGInterpolationRatio(p12, mod, RF_TONE_1); 
					CHECK_CLOSE(cr, sr*overall, 1e-9);
					RF.DeleteWaveform("wave");
				}
			}

	// clean up
	RF.DeleteSetup("setup");
}

TEST(SPR161271)
{
	printf("##### SPR 161271 ##################################################\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");
	RF.DefineSineWaveform("wave", p12, 0.0, 100e6, 0.0, RF_MODULATION_I, RF_TONE_1);
	RF.LoadWaveform("wave", RF_TONE_1);
	RF.EnableModulation(p12);
	RF.Prepare();
	RF.DeleteSetup("setup");
}

TEST(SPR162605)
{
	printf("##### SPR 162605 ##################################################\n");
	RF.DefineSetup("setup", p12, RF_SOURCE_MOD);
	RF.DefineSetup("setup", p56, RF_MEASURE);
	RF.ResolveSetup("setup");
	RF.SetAWGGain(p12, 0.666, DSP_ANALOG_GAIN, RF_MODULATION_I);
	FloatM g1 = RF.GetAWGGain(p12, DSP_ANALOG_GAIN, RF_MODULATION_I);
	RF.SetMeasure(p56, RF_SCALAR, -20.0, 1e9, 1e3);
	RF.Prepare();
	FloatM g2 = RF.GetAWGGain(p12, DSP_ANALOG_GAIN, RF_MODULATION_I);
	CHECK_EQUAL(g1, g2);
}

TEST(SPR175718)
{
    printf("##### SPR 175718 ##################################################\n");
    // Test for proper channel numbering.  RF channel numbers should be one
    // based, odd channels on the first brick, and even channels on the second
    // brick.  For RF32 (DragonRF), the channel numbers should sequence from 1
    // to 32.

    std::string systemTypeName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    const unsigned oddBrick  = (systemTypeName == "PHX") ? 20 : 228;
    const unsigned evenBrick = oddBrick + 1;
    std::string pinGroupName("pinsrc12+pinsrc34+pinmsr56+pinmsr78");
    pinGroupName += "+pins09_10+pins11_12+pins13_14+pins15_16";
    pinGroupName += "+pins17_18+pins19_20+pins21_22+pins23_24";
    pinGroupName += "+pins25_26+pins27_28+pins29_30+pins31_32";

    PinML allRFpins(pinGroupName.c_str());
    unsigned expectChan = 1;
    for ( PinMLIter  pItr = allRFpins.Begin(); ! pItr.End(); ++pItr ) {
        PinM pin = (*pItr);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            SITE s = (siteItr.GetValue());
            const unsigned expectSlot = ((expectChan%2) == 0) ? evenBrick : oddBrick;

            IntM slot = pin.GetSlotNumber();
            IntM chan = pin.GetSlotChannel();
#if 0
            std::cout << std::left << std::setw(12) << pin << "site " << s << " ; ChannelName = " << std::left << std::setw(12) << pin.GetChannelName(s) <<  " ; Slot = " << slot[s] << " ; SlotChannel = " << chan[s] << std::endl; 
#endif

            //CHECK_EQUAL(actual, expect);
            CHECK_EQUAL(slot[s], expectSlot);
            CHECK_EQUAL(chan[s], expectChan);
            ++expectChan;
        }  // for siteItr
    }  // for PinMLIter
}

#if 1
TEST(RXDSA)
{
	printf("##### RXDSA ######################################################\n");
    

	FloatM fm;
	FloatM1D fm1;

    // Default value is tested in defaults section

    // Negative test: no license
	LicenseRestriction licenseRestrictionOff (2, 2, 1, 0);
    UTL::RFAPPS::SetMeasureRxDSA(p1234, 16.0);

    // Enable license
	LicenseRestriction licenseRestrictionOn (2, 2, 1, 1);

    // Set a value and read back: FloatM
    UTL::RFAPPS::SetMeasureRxDSA(p1234[1], 17.0);
	fm = RF.GetMeasureRxDSA(p1234[1]);
    CHECK_CLOSE( FloatM(17.0), fm, 1e-6 );

    // Set a value and read back: FloatM1D
    UTL::RFAPPS::SetMeasureRxDSA(p1234, 16.0);
	fm1 = RF.GetMeasureRxDSA(p1234);
    CHECK_CLOSE( FloatM(16.0), fm1, 1e-6 );

    // Test that SetMeasure() sets the value
	RF.DefineSetup("msr", p1234, RF_MEASURE);
	RF.ResolveSetup("msr");
    // This sets the dsa to 28 (ran test, observed result)
	RF.SetMeasure(p1234, RF_SCALAR, -1.0, 1e9, 100e3, 1, RF_AVERAGE_UTP, RF_SYNC_MODE_ASYNCHRONOUS);
	fm1 = RF.GetMeasureRxDSA(p1234);
    CHECK_CLOSE( FloatM(28.0), fm1, 1e-6 );

    // Test that SetMeasureUser() sets the value
	RF.SetMeasureUser(p1234, RF_SCALAR, -1.0, 1e9, 1e3, RF_FILTER_BAND_PASS, 1e3, 1e3, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_ASYNCHRONOUS);
	fm1 = RF.GetMeasureRxDSA(p1234);
    CHECK_CLOSE( FloatM(28.0), fm1, 1e-6 );
	RF.DeleteSetup("msr");

    // Negative test: invalid DSA values
    UTL::RFAPPS::SetMeasureRxDSA(p1234, -0.25); // below low limit
    UTL::RFAPPS::SetMeasureRxDSA(p1234, 32.0);  // above high limit
    UTL::RFAPPS::SetMeasureRxDSA(p1234, 417.0); // just a bad value


}
#endif

