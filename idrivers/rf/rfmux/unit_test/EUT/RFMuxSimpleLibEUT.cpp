#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include <UTLErrorHandlerSA.hxx>
#include "support_lib/rf/rfUnitTestDebug.h"

#include <UTL_ModDemod.h>

#define TEST_PINS
#define TEST_DEFAULTS
#define TEST_SOURCE_CW_DEFAULTS
#define TEST_MEASURE_DEFAULTS
#define TEST_BasicSetup
#define TEST_OverlayAndBasePinMLSetup // SPR 177656
// #define TEST_SETUPS
// #define TEST_SOURCE
// #define TEST_MEASURE
// #define TEST_CONSTRAINTS
// #define TEST_ERRORS
// #define TEST_UP_CONVERSION
// #define TEST_DOWN_CONVERSION
// #define TEST_SAMPLING_MODE
// #define TEST_RF_USER_CAL

using namespace std;

namespace
{
    //RFMUX pins 33-64
	PinML   p33, p34, p35, p36, p37, p38, p39, p40, p41, p42, p43, p44, p45, p46, p47, p48,  
            p49, p50, p51, p52, p53, p54, p55, p56, p57, p58, p59, p60, p61, p62, p63, p64;
	
	
	//Base Pins but Slot230 overlayed pins
	PinML p3, p4, p5, p6, p7, p8, p25, p26, p27, p28;
	
	//Slot 228 RD Pins
	PinML p1_RD, p3_RD, p4_RD;

    double const tolerance(1e-10);

	// void dispGens(const char *name, UTL_RF_SETUP_PIN *pin)
	// {
	// 	if (!pin)
	// 		return;
	// 	const char *sep = name;
	// 	for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
	// 		for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
	// 			if (pin->GetGenerator(port, tone) != RF_GENERATOR_NONE)
	// 			{
	// 				std::cout << sep << " [" << port << "." << tone
	// 						  << "]=" << pin->GetGenerator(port, tone);
	// 				sep = ",";
	// 			}
	// 	if (sep != name)
	// 		std::cout << std::endl;
	// }
	// void dispPins(const char *name, const PinML &pins)
	// {
	// 	if (pins == UTL_VOID)
	// 		return;
	// 	if (pins.GetNumPins() <= 0)
	// 		return;
	// 	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	// 	std::cout << name;
	// 	const char *sep = " ";
	// 	for (utl_IPinMLIter i_pin(ipins.Begin()); !i_pin.End(); ++i_pin, sep = ", ")
	// 		std::cout << sep << i_pin->GetResource()
	// 				  << "." << i_pin->GetSite()
	// 				  << "." << i_pin->GetBoardSlot()
	// 				  << "." << i_pin->GetBoardChannel()
	// 				  << "=" << i_pin->GetTesterBusResourceItem().getRsrcNum()
	// 				  << ":" << i_pin->GetTesterBusResourceItem().getName();
	// 	std::cout << std::endl;
	// }
	// void dispBoolM1D(const char *name, const PinML &pins, const BoolM1D &vals)
	// {
	// 	if (pins == UTL_VOID)
	// 		return;
	// 	if (pins.GetNumPins() <= 0)
	// 		return;
	// 	if (vals == UTL_VOID)
	// 		return;
	// 	utl_IPinML ipins(UTL_GetInternalPinML(pins));
	// 	utl_IPinMLIter i_pin(ipins.Begin());
	// 	utl_IRBoolM1DIter i_val(vals, i_pin);
	// 	std::cout << name;
	// 	const char *sep = " ";
	// 	for (; !i_pin.End(); ++i_pin, sep = ", ")
	// 		std::cout << sep << *i_val;
	// 	std::cout << std::endl;
	// }

	// void displayCurrSetup()
	// {
	// 	UTL_RF_SETUP_MANAGER *sMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());

	// 	std::cout << " CurrentSetup: Id=" << sMgr->GetSetupID()
	// 			  << " TCnt=0x" << std::hex << sMgr->GetTransactionCounter() << std::dec
	// 			  << " Src=" << sMgr->GetSetupName(RF_SETUP_SOURCE)
	// 			  << " Meas=" << sMgr->GetSetupName(RF_SETUP_MEASURE)
	// 			  // get HWAttr value.  <<" Meas="<<sMgr->GetSetupName(RF_SETUP_MEASURE)
	// 			  << std::endl;
	// 	for (UTL_RF_SETUP_PIN *pin(sMgr->FirstPin()); pin != 0; pin = sMgr->NextPin())
	// 	{
	// 		std::cout << "  RFPin: Setup/RsrcMode=" << pin->GetSetupMode()
	// 				  << "/" << pin->GetResourceMode()
	// 				  << " Src/MeasOpt=" << pin->GetResourceOption((RF_SETUP_MODE)RF_SETUP_SOURCE)
	// 				  << "/" << pin->GetResourceOption((RF_SETUP_MODE)RF_SETUP_MEASURE)
	// 				  << " numPins=" << pin->GetNumPins()
	// 				  << " numGens=" << pin->GetGeneratorsNeeded()
	// 				  << " numAwgs=" << pin->GetAWGsNeeded()
	// 				  << " Resolved=" << pin->GetResolved()
	// 				  << std::endl;
	// 		dispPins("   BasePins:", pin->GetPins());
	// 		dispPins("   OvlyPins:", pin->GetOverlayPins());
	// 		dispGens("   Gens:", pin);
	// 		dispPins("   Awg[I][0]:", pin->GetAWGPins(RF_MODULATION_I, RF_TONE_1));
	// 		dispPins("   Awg[Q][0]:", pin->GetAWGPins(RF_MODULATION_Q, RF_TONE_1));
	// 		dispPins("   Awg[I][1]:", pin->GetAWGPins(RF_MODULATION_I, RF_TONE_2));
	// 		dispPins("   Awg[Q][1]:", pin->GetAWGPins(RF_MODULATION_Q, RF_TONE_2));
	// 		dispPins("   DIGs:", pin->GetDIGPins());
	// 		dispBoolM1D("   Coax:", pin->GetDIGPins(), pin->GetDIGSystemCoax());
	// 	}
	// }
}

#ifdef TEST_PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
	// display test
    printf("##### Pins ########################################################\n");

    // PinML for each pin offered by POREXP for convenience. Check that they're valid.
    p33 = "RF33";
    CHECK(p33.Valid());
    p34 = "RF34";
    CHECK(p34.Valid());
    p35 = "RF35";
	CHECK(p35.Valid());
    p36 = "RF36";
    CHECK(p36.Valid());
    p37 = "RF37";
    CHECK(p37.Valid());
    p38 = "RF38";
    CHECK(p38.Valid());
    p39 = "RF39";
    CHECK(p39.Valid());
    p40 = "RF40";
	CHECK(p40.Valid());
    p41 = "RF41";
    CHECK(p41.Valid());
    p42 = "RF42";
    CHECK(p42.Valid());
    p43 = "RF43";
    CHECK(p43.Valid());
    p44 = "RF44";
    CHECK(p44.Valid());
    p45 = "RF45";
    CHECK(p45.Valid());
    p46 = "RF46";
    CHECK(p46.Valid());
    p47 = "RF47";
    CHECK(p47.Valid());
    p48 = "RF48";
    CHECK(p48.Valid());
    p49 = "RF49";
    CHECK(p49.Valid());
    p50 = "RF50";
    CHECK(p50.Valid());
    p51 = "RF51";
	CHECK(p51.Valid());
    p52 = "RF52";
    CHECK(p52.Valid());
    p53 = "RF53";
    CHECK(p53.Valid());
    p54 = "RF54";
    CHECK(p54.Valid());
    p55 = "RF55";
    CHECK(p55.Valid());
    p56 = "RF56";
	CHECK(p56.Valid());
    p57 = "RF57";
    CHECK(p57.Valid());
    p58 = "RF58";
    CHECK(p58.Valid());
    p59 = "RF59";
    CHECK(p59.Valid());
    p60 = "RF60";
    CHECK(p60.Valid());
    p61 = "RF61";
    CHECK(p61.Valid());
    p62 = "RF62";
    CHECK(p62.Valid());
    p63 = "RF63";
    CHECK(p63.Valid());
    p64 = "RF64";
    CHECK(p64.Valid());
    
    //base pins but Slot230
    p3 = "RF3";
    CHECK(p3.Valid());
    p4 = "RF4";
    CHECK(p4.Valid());
    p5 = "RF5";
    CHECK(p5.Valid());
    p6 = "RF6";
    CHECK(p6.Valid());
    p7 = "RF7";
    CHECK(p7.Valid());
    p8 = "RF8";
    CHECK(p8.Valid());
    p25 = "RF25";
    CHECK(p25.Valid());
    p26 = "RF26";
    CHECK(p26.Valid());
    p27 = "RF27";
    CHECK(p27.Valid());
    p28 = "RF28";
    CHECK(p28.Valid());
    
    //Slot 228 RD Pins (for error check)
    p1_RD = "RD1";
    CHECK(p1_RD.Valid());
    p3_RD = "RD3";
    CHECK(p3_RD.Valid());
    p4_RD = "RD4";
    CHECK(p4_RD.Valid());
    
}
#endif

#ifdef TEST_DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Defaults)
{
    printf("##### Defaults ####################################################\n");

#ifdef TEST_SOURCE_CW_DEFAULTS
	try
	{
		printf("----- Source CW Defaults ------------------------------------------\n");
		RF.DefineSetup("srcMsr", p33, RF_SOURCE_CW);
		RF.DefineSetup("srcMsr", p35, RF_MEASURE);

		RF.ResolveSetup("srcMsr");

		RF.SelectSetup("srcMsr");

		RF.SetSource(p33, 0, 5e9);

		// CHECK(RF.GetAWGCarrier(p1, RF_MODULATION_I) == FloatS(0.0));
		// CHECK(RF.GetAWGCommonModeOffset(p1, RF_MODULATION_I) == FloatS(0.0));
		// CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_I) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		// CHECK(RF.GetAWGGain(p1, DSP_ANALOG_GAIN, RF_MODULATION_I) == FloatS(1.0));
		// CHECK(RF.GetAWGGain(p1, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FloatS(1.0));
		// CHECK(RF.GetAWGInterpolationRatio(p1, RF_MODULATION_I) == UnsignedS(1));
		// CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_1, RF_MODULATION_I) == BoolS(false));
		// CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_2, RF_MODULATION_I) == BoolS(false));
		// CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_ALL, RF_MODULATION_I) == BoolS(false));
		// CHECK(RF.GetAWGQInversion(p1, RF_MODULATION_I) == EnumS<DSP_Q_INVERSION>(DSP_Q_NORMAL));
		// CHECK(RF.GetAWGSamplingMode(p1, RF_MODULATION_I) == EnumS<RF_SAMPLING_MODE>(RF_SAMPLING_AUTO));
		// CHECK(RF.GetAWGUpconversionMode(p1, RF_MODULATION_I) == BoolS(false));
		// CHECK(RF.GetModulationState(p1) == BoolS(false));
		// CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
		// CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		// CHECK(RF.GetSourceFrequency(p1) == FloatS(0.0));
		// CHECK(RF.GetSourceLevel(p1) == FloatS(0.0));
		// CHECK(RF.GetSourceLevelOffset(p1) == FloatS(0.0));
		// CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		// CHECK(RF.GetSourceNoiseFrequency(p1) == FloatS(0.0));

		RF.DeleteSetup("srcMsr");
		// RF.DisableModulation(p1);*/
	}
	catch (...)
	{
		std::cout << "exception" << std::endl;
	}
#endif

#ifdef TEST_SOURCE_MOD_DEFAULTS
	printf("----- Source Mod Defaults -------------------------------\n");

	// failing, not resolving AWG channels
	/*
	RF.DefineSetup("setup", p1, RF_SOURCE_MOD);
	RF.ResolveSetup("setup");

	//CHECK(RF.GetAWGCarrier(p1, RF_MODULATION_I) == FM(0.0));
	//CHECK(RF.GetAWGCommonModeOffset(p1, RF_MODULATION_I) == FM(0.0));
	//CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_I) == EM<CONNECT_STATE>(CONNECT_OFF));
	//CHECK(RF.GetAWGGain(p1, DSP_ANALOG_GAIN, RF_MODULATION_I) == FM(1.0));
	//CHECK(RF.GetAWGGain(p1, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FM(1.0));
	//CHECK(RF.GetAWGInterpolationRatio(p1, RF_MODULATION_I) == UM(1));
	CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_1, RF_MODULATION_I) == BoolS(false));
	CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_2, RF_MODULATION_I) == BoolS(false));
	CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_ALL, RF_MODULATION_I) == BoolS(false));
	//CHECK(RF.GetAWGQInversion(p1, RF_MODULATION_I) == EM<DSP_Q_INVERSION>(DSP_Q_NORMAL));
	CHECK(RF.GetAWGSamplingMode(p1, RF_MODULATION_I) == EnumS<RF_SAMPLING_MODE>(RF_SAMPLING_AUTO));
	//CHECK(RF.GetAWGUpconversionMode(p1, RF_MODULATION_I) == BM(false));
	CHECK(RF.GetModulationState(p1) == BoolS(false));
	CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
	CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceFrequency(p1) == FloatS(0.0));
	CHECK(RF.GetSourceLevel(p1) == FloatS(0.0));
	CHECK(RF.GetSourceLevelOffset(p1) == FloatS(0.0));
	CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
	CHECK(RF.GetSourceNoiseFrequency(p1) == FloatS(0.0));

	RF.DeleteSetup("setup");*/
#endif

	/*#ifdef TEST_MEASURE_DEFAULTS
	printf("----- Measure Defaults --------------------------------------------\n");
		RF.DefineSetup("setup", p3, RF_MEASURE);
		RF.ResolveSetup("setup");

		//CHECK(RF.GetDigitizerCarrier(p3) == FloatS(0.0));
		//CHECK_EQUAL( RF.GetDigitizerConverterRate(p3), FloatS(200.0e6));
		//CHECK(RF.GetDigitizerDecimationRatio(p3) == UnsignedS(1));
		//CHECK(RF.GetDigitizerFilterFrequency(p3) == FloatS(0.0));
		//CHECK(RF.GetDigitizerIFFrequency(p3) == FloatS(0.0));
		//CHECK(RF.GetDigitizerLOFrequency(p3) == FloatS(0.0));
		CHECK(RF.GetDigitizerLoops(p3) == UnsignedS(1));
		CHECK(RF.GetDigitizerPrecision(p3) == EnumS<RF_PRECISION>(RF_LOW_PRECISION));
		CHECK(RF.GetIFOutputConnectState(p3) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetInvalidMeasureValue(p3) == FloatS(UTL_FAIL_VALUE));
		CHECK(RF.GetMeasureAverageMode(p3) == EnumS<RF_AVERAGE_MODE>(RF_AVERAGE_UTP));
		CHECK(RF.GetMeasureAverages(p3) == UnsignedS(1));
		CHECK(RF.GetMeasureBin(p3) == UnsignedS(1));
		CHECK(RF.GetMeasureFilterFrequency(p3) == FloatS(0.0));
		CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p3));
		CHECK(RF.GetMeasureFrequency(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureIFFrequency(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureIFGain(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureLOFrequency(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureLOOffset(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureLevel(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureLevelOffset(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureMode(p3) == EnumS<RF_MEASURE_MODE>(RF_SCALAR));
		CHECK(RF.GetMeasureNoiseDUTGain(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureNoiseSourceFrequency(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureOccupiedBandwidth(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureRFGain(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureResolutionBandwidth(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureSampleRate(p3) == FloatS(0.0));
		CHECK(RF.GetMeasureSamples(p3) == UnsignedS(1));
		CHECK(RF.GetMeasureSequenceMode(p3) == EnumS<RF_SEQUENCE_MODE>(RF_SEQUENCE_INTERNAL));
		CHECK(RF.GetMeasureVectorWait(p3) == FloatS(0.0));
		CHECK(RF.GetPathMode(p3) == EnumS<RF_PATH_MODE>(RF_PATH_NORMAL));
		//CHECK(RF.GetTriggerDelay(p3) == FloatS(0.0));

		RF.DeleteSetup("setup");
	#endif

	#ifdef TEST_OTHER_DEFAULTS
		printf("----- Other Defaults ----------------------------------------------\n");
		CHECK(RF.GetAutoCalLoadBoardConnectionMode(p1) == EnumS<RF_AUTOCAL_CONNECT_MODE>(RF_AUTOCAL_DISCONNECTED));
		CHECK(RF.GetAutoCalLoadBoardConnectionMode(p1, p3) == EnumS<RF_AUTOCAL_CONNECT_MODE>(RF_AUTOCAL_DISCONNECTED));
		CHECK(RF.GetAutoCalLoadBoardSerial() == "");
		CHECK(RF.GetAutoCalLoadBoardType() == RF_AUTOCAL_32);
		CHECK(RF.GetQuietMode() == false);
		CHECK(RF.GetTimeout() == 1.0);
	#endif*/
}
#endif
#ifdef TEST_BasicSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(BasicSetup)
{
    printf("##### BasicSetup Test Start #######################################\n");

	printf("----- Defaults ----------------------------------------------------\n");
	CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_SRC));
	CHECK_EQUAL(UTL_VOID, RF.GetCurrentSetup(RF_SETUP_MSR));
	CHECK_EQUAL(UTL_VOID, RF.GetSetups());

	printf("----- Source Setup  -----------------------------------------------\n");
	RF.DefineSetup("src33", p33, RF_SOURCE_CW);
	RF.ResolveSetup("src33");
	RF.SelectSetup("src33");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src33");

	RF.DefineSetup("src34", p34, RF_SOURCE_CW);
	RF.ResolveSetup("src34");
	RF.SelectSetup("src34");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src34");

	RF.DefineSetup("src35", p35, RF_SOURCE_CW);
	RF.ResolveSetup("src35");
	RF.SelectSetup("src35");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src35");

    RF.DefineSetup("src36", p36, RF_SOURCE_CW);
	RF.ResolveSetup("src36");
	RF.SelectSetup("src36");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src36");

	RF.DefineSetup("src33_35", p33 + p35, RF_SOURCE_CW);
	RF.ResolveSetup("src33_35");
	RF.SelectSetup("src33_35");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src33_35");
	
	RF.DefineSetup("src34_36", p33 + p35, RF_SOURCE_CW);
	RF.ResolveSetup("src34_36");
	RF.SelectSetup("src34_36");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src34_36");

	RF.DefineSetup("src33_41", p33 + p41, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
	RF.ResolveSetup("src33_41");
	RF.SelectSetup("src33_41");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src33_41");

    RF.DefineSetup("src42_50", p42 + p50, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
	RF.ResolveSetup("src42_50");
	RF.SelectSetup("src42_50");
	CHECK_EQUAL(RF.GetCurrentSetup(RF_SETUP_SRC), "src42_50");

    RF.DeleteSetup("src33");
    RF.DeleteSetup("src34");
    RF.DeleteSetup("src35");
    RF.DeleteSetup("src36");
    RF.DeleteSetup("src33_35");
    RF.DeleteSetup("src34_36");
    RF.DeleteSetup("src33_41");
    RF.DeleteSetup("src42_50");
}
#endif

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Resolving Setups
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ResolvingSetupsPORTEXPOnly)
{
    printf("##### Resolve Setup PORTEXP Only ##################################\n");
    // Source Only ///////////////
    // Same mod + section, using RF_PORTEXP_SPLIT
    RF.DefineSetup("srcSameSection", p33 + p41 + p49 + p57, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcSameSection");
    RF.SelectSetup("srcSameSection");

    RF.DefineSetup("srcSameSectionEven", p34 + p42 + p50 + p58, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcSameSectionEven");
    RF.SelectSetup("srcSameSectionEven");
    
    RF.DefineSetup("srcSameSectionDual", p33 + p41 + p49 + p57 + p34 + p42 + p50 + p58, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcSameSectionDual");
    RF.SelectSetup("srcSameSectionDual");

    // Same mod, different sections source mux
    RF.DefineSetup("muxSrcBothSections", p33 + p37, RF_SOURCE_CW);
    RF.ResolveSetup("muxSrcBothSections");
    RF.SelectSetup("muxSrcBothSections");
    
    RF.DefineSetup("muxSrcBothSectionsEven", p36 + p40, RF_SOURCE_CW);
    RF.ResolveSetup("muxSrcBothSectionsEven");
    RF.SelectSetup("muxSrcBothSectionsEven");
    
    RF.DefineSetup("muxSrcBothSectionsDual", p33 + p37 + p36 + p40, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("muxSrcBothSectionsDual");
    RF.SelectSetup("muxSrcBothSectionsDual");

    // Different Mod and sections
    RF.DefineSetup("srcMux2Mods4Sections", p33 + p35 + p37 + p39, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("srcMux2Mods4Sections");
    RF.SelectSetup("srcMux2Mods4Sections");

    RF.DefineSetup("srcMux2Mods4SectionsEven", p34 + p36 + p38 + p40, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("srcMux2Mods4SectionsEven");
    RF.SelectSetup("srcMux2Mods4SectionsEven");

    RF.DefineSetup("srcMux2Mods4SectionsDual", p33 + p35 + p37 + p39 + p34 + p36 + p38 + p40, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("srcMux2Mods4SectionsDual");
    RF.SelectSetup("srcMux2Mods4SectionsDual");

    // 2 Modules all 4 sections split
    RF.DefineSetup("srcMux2Mods4Sections",  p33 + p41 + p35 + p43 + p37 + p45 + p39 + p47, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcMux2Mods4Sections");
    RF.SelectSetup("srcMux2Mods4Sections");

    RF.DefineSetup("srcMux2Mods4SectionsEven",  p34 + p42 + p36 + p44 + p38 + p46 + p40 + p48, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcMux2Mods4SectionsEven");
    RF.SelectSetup("srcMux2Mods4SectionsEven");
    
    RF.DefineSetup("srcMux2Mods4SectionsDual",  p33 + p41 + p35 + p43 + p37 + p45 + p39 + p47 + 
                                                p34 + p42 + p36 + p44 + p38 + p46 + p40 + p48, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcMux2Mods4SectionsDual");
    RF.SelectSetup("srcMux2Mods4SectionsDual");

    //Measure only ///////////////
    // Same mod different sections
    RF.DefineSetup("msrDifferentSections", p41 + p45, RF_MEASURE);
    RF.ResolveSetup("msrDifferentSections");
    RF.SelectSetup("msrDifferentSections");
    
    RF.DefineSetup("msrDifferentSectionsEven", p42 + p46, RF_MEASURE);
    RF.ResolveSetup("msrDifferentSectionsEven");
    RF.SelectSetup("msrDifferentSectionsEven");

    // Different Mod and sections
    RF.DefineSetup("msr2Mods4Sections", p33 + p43 + p37 + p39, RF_MEASURE);
    RF.ResolveSetup("msr2Mods4Sections");
    RF.SelectSetup("msr2Mods4Sections");
    
    RF.DefineSetup("msr2Mods4SectionsEven", p34 + p44 + p38 + p40, RF_MEASURE);
    RF.ResolveSetup("msr2Mods4SectionsEven");
    RF.SelectSetup("msr2Mods4SectionsEven");

    RF.DefineSetup("msr2Mods4SectionsDual", p33 + p43 + p37 + p39 + p34 + p44 + p38 + p40, RF_MEASURE);
    RF.ResolveSetup("msr2Mods4SectionsDual");
    RF.SelectSetup("msr2Mods4SectionsDual");

    //Source and Measure
    
    //1 Module, Mux Source 1 section, Measure other
    RF.DefineSetup("1src1MsrSameMod", p49, RF_SOURCE_CW);
    RF.DefineSetup("1src1MsrSameMod", p45, RF_MEASURE);
    RF.ResolveSetup("1src1MsrSameMod");
    
    RF.DefineSetup("1src1MsrSameModEven", p50, RF_SOURCE_CW);
    RF.DefineSetup("1src1MsrSameModEven", p46, RF_MEASURE);
    RF.ResolveSetup("1src1MsrSameModEven");
    
    RF.DefineSetup("1src1MsrSameModDual", p49 + p50, RF_SOURCE_CW);
    RF.DefineSetup("1src1MsrSameModDual", p45 + p46, RF_MEASURE);
    RF.ResolveSetup("1src1MsrSameModDual");
    
    //1 Module, Source Split 4 ports 1 section, Measure with the other 
    RF.DefineSetup("srcSectionMsrSection", p33 + p41 + p49 + p57, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("srcSectionMsrSection", p37, RF_MEASURE);
    RF.ResolveSetup("srcSectionMsrSection");
    
    RF.DefineSetup("srcSectionMsrSectionEven", p34 + p42 + p50 + p58, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("srcSectionMsrSectionEven", p38, RF_MEASURE);
    RF.ResolveSetup("srcSectionMsrSectionEven");
    
    RF.DefineSetup("srcSectionMsrSectionDual", p33 + p41 + p49 + p57 + p34 + p42 + p50 + p58, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("srcSectionMsrSectionDual", p37 + p38, RF_MEASURE);
    RF.ResolveSetup("srcSectionMsrSectionDual");
    
    //2 Module, Source Split 4 ports 2 sections, measure with the other 2
    RF.DefineSetup("src2SectionsMsr2Sections", p33 + p41 + p49 + p57 + p35 + p43 + p51 + p59, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("src2SectionsMsr2Sections", p45 + p47, RF_MEASURE);
    RF.ResolveSetup("src2SectionsMsr2Sections");
    
    RF.DefineSetup("src2SectionsMsr2SectionsEven", p34 + p42 + p50 + p58 + p36 + p44 + p52 + p60, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("src2SectionsMsr2SectionsEven", p46 + p48, RF_MEASURE);
    RF.ResolveSetup("src2SectionsMsr2SectionsEven");
    
    RF.DefineSetup("src2SectionsMsr2SectionsDual", p33 + p41 + p49 + p57 + p35 + p43 + p51 + p59 + 
                                                   p34 + p42 + p50 + p58 + p36 + p44 + p52 + p60, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("src2SectionsMsr2SectionsDual", p45 + p46 + p47 + p48, RF_MEASURE);
    RF.ResolveSetup("src2SectionsMsr2SectionsDual");

    //2 Module, Split 3 sections, Measure 1 section
    RF.DefineSetup("src3SectionsMsr1Section", p33 + p37 + p41 + p45 + p49 + p53 + p57 + p35 + p43 + p51 + p59 + p61, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("src3SectionsMsr1Section", p47, RF_MEASURE);
    RF.ResolveSetup("src3SectionsMsr1Section");

    RF.DefineSetup("src3SectionsMsr1SectionEven", p34 + p38 + p42 + p46 + p50 + p54 + p58 + p36 + p44 + p52 + p60 + p62, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("src3SectionsMsr1SectionEven", p48, RF_MEASURE);
    RF.ResolveSetup("src3SectionsMsr1SectionEven");

    RF.DefineSetup("src3SectionsMsr1SectionDual", p33 + p37 + p41 + p45 + p49 + p53 + p57 + p35 + p43 + p51 + p59 + p61,
                                                  p34 + p38 + p42 + p46 + p50 + p54 + p58 + p36 + p44 + p52 + p60 + p62, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("src3SectionsMsr1SectionDual", p47 + p48, RF_MEASURE);
    RF.ResolveSetup("src3SectionsMsr1SectionDual");

    //2 Module, Split 1 section, Measure 3 sections
    RF.DefineSetup("src1SectionMsr3Sections", p37 + p45 + p53 + p61, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("src1SectionMsr3Sections", p41 + p35 + p39, RF_MEASURE);
    RF.ResolveSetup("src1SectionMsr3Sections");

    RF.DefineSetup("src1SectionMsr3SectionsEven", p38 + p46 + p54 + p62, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("src1SectionMsr3SectionsEven", p42 + p36 + p40, RF_MEASURE);
    RF.ResolveSetup("src1SectionMsr3SectionsEven");

    RF.DefineSetup("src1SectionMsr3SectionsDual", p37 + p45 + p53 + p61 + p38 + p46 + p54 + p62, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("src1SectionMsr3SectionsDual", p41 + p35 + p39 + p42 + p36 + p40, RF_MEASURE);
    RF.ResolveSetup("src1SectionMsr3SectionsDual");

    //2 Module, Split All 4 Sections + all ports
    RF.DefineSetup("src4Sections", p33 + p35 + p37 + p39 + p41 + p43 + p45 + p47 + p49 + p51 + p53 + p55 + p57 + p59 + p61 + p63,
                                   RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("src4Sections");

    RF.DefineSetup("src4SectionsEven", p34 + p36 + p38 + p40 + p42 + p44 + p46 + p48 + p50 + p52 + p54 + p56 + p58 + p60 + p62 + p64,
                                   RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("src4SectionsEven");

    // source all 32 PORTEXP pins at once
    RF.DefineSetup("src4SectionsDual", p33 + p34 + p35 + p36 + p37 + p38 + p39 + p40 + p41 + p42 + p43 + p44 + p45 + p46 + p47 + p48 +
                                       p49 + p50 + p51 + p52 + p53 + p54 + p55 + p56 + p57 + p58 + p59 + p60 + p61 + p62 + p63 + p64,
                                   RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("src4SectionsDual");

    //2 Module, All 4 sections, Mux Source and Measure Same Pins (Incident Measure)
    RF.DefineSetup("2src2MsrSamePin", p33 + p35 + p37 + p39, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("2src2MsrSamePin", p33 + p35 + p37 + p39, RF_MEASURE);
    RF.ResolveSetup("2src2MsrSamePin");   

    RF.DefineSetup("2src2MsrSamePinEven", p34 + p36 + p38 + p40, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("2src2MsrSamePinEven", p34 + p36 + p38 + p40, RF_MEASURE);
    RF.ResolveSetup("2src2MsrSamePinEven");

    RF.DefineSetup("2src2MsrSamePinDual", p33 + p34 + p35 + p36 + p37 + p38 + p39 + p40, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("2src2MsrSamePinDual", p33 + p34 + p35 + p36 + p37 + p38 + p39 + p40, RF_MEASURE);
    RF.ResolveSetup("2src2MsrSamePinDual");  

    //Delete Setups  
    RF.DeleteSetup("srcSameSection");
    RF.DeleteSetup("srcSameSectionEven");
    RF.DeleteSetup("srcSameSectionDual");
    RF.DeleteSetup("muxSrcBothSections");
    RF.DeleteSetup("muxSrcBothSectionsEven");
    RF.DeleteSetup("muxSrcBothSectionsDual");
    RF.DeleteSetup("srcMux2Mods4Sections");
    RF.DeleteSetup("srcMux2Mods4SectionsEven");
    RF.DeleteSetup("srcMux2Mods4SectionsDual");
    RF.DeleteSetup("msrDifferentSections");
    RF.DeleteSetup("msrDifferentSectionsEven");
    RF.DeleteSetup("msrDifferentSectionsDual");
    RF.DeleteSetup("msr2Mods4Sections");
    RF.DeleteSetup("msr2Mods4SectionsEven");
    RF.DeleteSetup("msr2Mods4SectionsDual");
    RF.DeleteSetup("msr4Sections");
    RF.DeleteSetup("msr4SectionsEven");
    RF.DeleteSetup("msr4SectionsDual");
    
    RF.DeleteSetup("1src1MsrSameMod");
    RF.DeleteSetup("1src1MsrSameModEven");
    RF.DeleteSetup("1src1MsrSameModDual");
    RF.DeleteSetup("1src1MsrSamePin");
    RF.DeleteSetup("1src1MsrSamePinEven");
    RF.DeleteSetup("1src1MsrSamePinDual");
    RF.DeleteSetup("srcSectionMsrSection");
    RF.DeleteSetup("srcSectionMsrSectionEven");
    RF.DeleteSetup("srcSectionMsrSectionDual");
    RF.DeleteSetup("src2SectionsMsr2Sections");
    RF.DeleteSetup("src2SectionsMsr2SectionsEven");
    RF.DeleteSetup("src2SectionsMsr2SectionsDual");
    RF.DeleteSetup("src3SectionsMsr1Section");
    RF.DeleteSetup("src3SectionsMsr1SectionEven");
    RF.DeleteSetup("src3SectionsMsr1SectionDual");
    RF.DeleteSetup("src1SectionMsr3Sections");
    RF.DeleteSetup("src1SectionMsr3SectionsEven");
    RF.DeleteSetup("src1SectionMsr3SectionsDual");
    RF.DeleteSetup("src4Sections");
    RF.DeleteSetup("src4SectionsEven");
    RF.DeleteSetup("src4SectionsDual");
    RF.DeleteSetup("2src2MsrSamePin");
    RF.DeleteSetup("2src2MsrSamePinEven");
    RF.DeleteSetup("2src2MsrSamePinDual");
}

TEST(ResolvingSetupsPORTEXPpinsWithBasePins)
{
    printf("##### Resolve Setup PORTEXP and Base RF Pins ######################\n");  
 
    //Source GPP with 1 PME Pin and 1 RD8 pin, Mux Path
    RF.DefineSetup("srcGenPerPortPMEandRD8MuxPath", p33 + p3, RF_SOURCE_CW);
    RF.ResolveSetup("srcGenPerPortPMEandRD8MuxPath");
    
    RF.DefineSetup("srcGenPerPortPMEandRD8MuxPathEven", p34 + p4, RF_SOURCE_CW);
    RF.ResolveSetup("srcGenPerPortPMEandRD8MuxPathEven");
    
    RF.DefineSetup("srcGenPerPortPMEandRD8MuxPathDual", p33 + p34 + p3 + p4, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("srcGenPerPortPMEandRD8MuxPathDual");

    //Source GPP with 2 mux PME pins in same section and 1 RD8 pins
    RF.DefineSetup("srcGenPerPortPMEandRD8SplitPath", p33 + p41 + p5, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcGenPerPortPMEandRD8SplitPath");

    RF.DefineSetup("srcGenPerPortPMEandRD8SplitPathEven", p34 + p42 + p6, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcGenPerPortPMEandRD8SplitPathEven");

    RF.DefineSetup("srcGenPerPortPMEandRD8SplitPathDual", p33 + p41 + p5 + p34 + p42 + p6, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcGenPerPortPMEandRD8SplitPathDual");

    //Source with 2 Section PME split pins and RD8 pins
    RF.DefineSetup("srcSplitPMEandRD8", p33 + p41 + p49 + p57 + p35 + p43 + p51 + p5 + p7, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEandRD8");
    
    RF.DefineSetup("srcSplitPMEandRD8Even", p34 + p42 + p50 + p58 + p36 + p44 + p52 + p6 + p8, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEandRD8Even");
    
    RF.DefineSetup("srcSplitPMEandRD8Dual", p33 + p41 + p49 + p57 + p35 + p43 + p51 + p5 + p7 +
                                            p34 + p42 + p50 + p58 + p36 + p44 + p52 + p6 + p8, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEandRD8Dual");

    //Measure with 2 PME pins and 2 RD8 pins
    RF.DefineSetup("msrPMEandRD8", p41 + p43 + p5 + p7, RF_MEASURE);
    RF.ResolveSetup("msrPMEandRD8");
    
    RF.DefineSetup("msrPMEandRD8Even", p42 + p44 + p6 + p8, RF_MEASURE);
    RF.ResolveSetup("msrPMEandRD8Even");
    
    RF.DefineSetup("msrPMEandRD8Dual", p41 + p43 + p5 + p7 + p42 + p44 + p6 + p8, RF_MEASURE);
    RF.ResolveSetup("msrPMEandRD8Dual");

    //source with PME, Measure with RD8
    RF.DefineSetup("srcPME_msrRD8", p37 + p45 + p53 + p61, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("srcPME_msrRD8", p3, RF_MEASURE);
    RF.ResolveSetup("srcPME_msrRD8");
    
    RF.DefineSetup("srcPME_msrRD8Even", p38 + p46 + p54 + p62, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("srcPME_msrRD8Even", p4, RF_MEASURE);
    RF.ResolveSetup("srcPME_msrRD8Even");
    
    RF.DefineSetup("srcPME_msrRD8Dual", p37 + p45 + p53 + p61 + p38 + p46 + p54 + p62, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.DefineSetup("srcPME_msrRD8Dual", p3+p4, RF_MEASURE);
    RF.ResolveSetup("srcPME_msrRD8Dual");

    //source with RD8, measure with PME
    RF.DefineSetup("srcRD8_msrPME",  p5 + p7, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("srcRD8_msrPME", p33 + p35, RF_MEASURE);
    RF.ResolveSetup("srcRD8_msrPME");
    
    RF.DefineSetup("srcRD8_msrPMEEven",  p6 + p8, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("srcRD8_msrPMEEven", p34 + p36, RF_MEASURE);
    RF.ResolveSetup("srcRD8_msrPMEEven");
    
    RF.DefineSetup("srcRD8_msrPMEDual",  p5 + p6 + p7 + p8, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("srcRD8_msrPMEDual", p33 + p34 + p35 + p36, RF_MEASURE);
    RF.ResolveSetup("srcRD8_msrPMEDual");

    //Source PME+RD8, Measure PME
    RF.DefineSetup("srcPMEandRD8_msrPME",  p33 + p41 + p49 + p57 + p3, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPMEandRD8_msrPME",  p37 + p39, RF_MEASURE);
    RF.ResolveSetup("srcPMEandRD8_msrPME");
    
    RF.DefineSetup("srcPMEandRD8_msrPMEEven",  p34 + p42 + p50 + p58 + p4, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPMEandRD8_msrPMEEven",  p38 + p40, RF_MEASURE);
    RF.ResolveSetup("srcPMEandRD8_msrPMEEven");
    
    RF.DefineSetup("srcPMEandRD8_msrPMEDual",  p33 + p41 + p49 + p57 + p3 + 
                                               p34 + p42 + p50 + p58 + p4, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPMEandRD8_msrPMEDual",  p37 + p38 + p39 + p40, RF_MEASURE);
    RF.ResolveSetup("srcPMEandRD8_msrPMEDual");

    //Source PME+RD8, Measure PME+RD8
    RF.DefineSetup("srcAndMsrPMEandRD8",  p33 + p41 + p49 + p57 + p3, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcAndMsrPMEandRD8",  p35 + p7, RF_MEASURE);
    RF.ResolveSetup("srcAndMsrPMEandRD8");

    RF.DefineSetup("srcAndMsrPMEandRD8Even",  p34 + p42 + p50 + p58 + p4, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcAndMsrPMEandRD8Even",  p36 + p8, RF_MEASURE);
    RF.ResolveSetup("srcAndMsrPMEandRD8Even");

    RF.DefineSetup("srcAndMsrPMEandRD8Dual",  p33 + p41 + p49 + p57 + p3 + 
                                              p34 + p42 + p50 + p58 + p4, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcAndMsrPMEandRD8Dual",  p35 + p36 + p7 + p8, RF_MEASURE);
    RF.ResolveSetup("srcAndMsrPMEandRD8Dual");

    //Source PME+RD8, Measure RD8
    RF.DefineSetup("srcPMEandRD8_msrRD8",  p33 + p41 + p49 + p57 + p3, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPMEandRD8_msrRD8",  p5 + p7, RF_MEASURE);
    RF.ResolveSetup("srcPMEandRD8_msrRD8");
    
    RF.DefineSetup("srcPMEandRD8_msrRD8Even",  p34 + p42 + p50 + p58 + p4, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPMEandRD8_msrRD8Even",  p6 + p8, RF_MEASURE);
    RF.ResolveSetup("srcPMEandRD8_msrRD8Even");
    
    RF.DefineSetup("srcPMEandRD8_msrRD8Dual",  p33 + p41 + p49 + p57 + p3 +
                                               p34 + p42 + p50 + p58 + p4, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPMEandRD8_msrRD8Dual",  p5 + p6 + p7 + p8, RF_MEASURE);
    RF.ResolveSetup("srcPMEandRD8_msrRD8Dual");

    //Source PME, Measure PME+RD8
    RF.DefineSetup("srcPME_MsrPMEandRD8",  p33 + p41 + p49 + p57 + p35 + p41, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPME_MsrPMEandRD8",  p5 + p39, RF_MEASURE);
    RF.ResolveSetup("srcPME_MsrPMEandRD8");
    
    RF.DefineSetup("srcPME_MsrPMEandRD8Even",  p34 + p42 + p50 + p58 + p36 + p42, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPME_MsrPMEandRD8Even",  p6 + p40, RF_MEASURE);
    RF.ResolveSetup("srcPME_MsrPMEandRD8Even");
    
    RF.DefineSetup("srcPME_MsrPMEandRD8Dual",  p33 + p41 + p49 + p57 + p35 + p41 +
                                               p34 + p42 + p50 + p58 + p36 + p42, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("srcPME_MsrPMEandRD8Dual",  p5 + p6 + p39 + p40, RF_MEASURE);
    RF.ResolveSetup("srcPME_MsrPMEandRD8Dual");

    //Source and Measure with Overlayed RD8
    RF.DefineSetup("srcAndMsrRD8",  p3 + p5, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("srcAndMsrRD8",  p7, RF_MEASURE);
    RF.ResolveSetup("srcAndMsrRD8");

    RF.DefineSetup("srcAndMsrRD8Even",  p4 + p6, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("srcAndMsrRD8Even",  p8, RF_MEASURE);
    RF.ResolveSetup("srcAndMsrRD8Even");

    RF.DefineSetup("srcAndMsrRD8Dual",  p3 + p4 + p5 + p6, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("srcAndMsrRD8Dual",  p7 + p8, RF_MEASURE);
    RF.ResolveSetup("srcAndMsrRD8Dual");

    //Delete Setups  
    RF.DeleteSetup("srcGenPerPortPMEandRD8MuxPath");
    RF.DeleteSetup("srcGenPerPortPMEandRD8MuxPathEven");
    RF.DeleteSetup("srcGenPerPortPMEandRD8MuxPathDual");
    RF.DeleteSetup("srcGenPerPortPMEandRD8SplitPath");
    RF.DeleteSetup("srcGenPerPortPMEandRD8SplitPathEven");
    RF.DeleteSetup("srcGenPerPortPMEandRD8SplitPathDual");
    RF.DeleteSetup("srcSplitPMEandRD8");
    RF.DeleteSetup("srcSplitPMEandRD8Even");
    RF.DeleteSetup("srcSplitPMEandRD8Dual");
    RF.DeleteSetup("msrPMEandRD8");
    RF.DeleteSetup("msrPMEandRD8Even");
    RF.DeleteSetup("msrPMEandRD8Dual");
    RF.DeleteSetup("srcPME_msrRD8");
    RF.DeleteSetup("srcPME_msrRD8Even");
    RF.DeleteSetup("srcPME_msrRD8Dual");
    RF.DeleteSetup("srcRD8_msrPME");
    RF.DeleteSetup("srcRD8_msrPMEEven");
    RF.DeleteSetup("srcRD8_msrPMEDual");
    RF.DeleteSetup("srcPMEandRD8_msrPME");
    RF.DeleteSetup("srcPMEandRD8_msrPMEEven");
    RF.DeleteSetup("srcPMEandRD8_msrPMEDual");
    RF.DeleteSetup("srcAndMsrPMEandRD8");
    RF.DeleteSetup("srcAndMsrPMEandRD8Even");
    RF.DeleteSetup("srcAndMsrPMEandRD8Dual");
    RF.DeleteSetup("srcPMEandRD8_msrRD8");
    RF.DeleteSetup("srcPMEandRD8_msrRD8Even");
    RF.DeleteSetup("srcPMEandRD8_msrRD8Dual");
    RF.DeleteSetup("srcPME_MsrPMEandRD8");
    RF.DeleteSetup("srcPME_MsrPMEandRD8Even");
    RF.DeleteSetup("srcPME_MsrPMEandRD8Dual");
    RF.DeleteSetup("srcAndMsrRD8");
    RF.DeleteSetup("srcAndMsrRD8Even");
    RF.DeleteSetup("srcAndMsrRD8Dual");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Resolving Setups Negative
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ResolvingSetupsNegative)
{
    printf("##### Resolve Setups Negative #####################################\n");

	//printf("----- PORTMUX only -------------------------------------------------\n");

    //asking for source of pins in same mod section in mux mode (missing RF_PORTEXP_SPLIT)
    VERBOSE(RF.DefineSetup("srcSameSection", p33 + p41, RF_SOURCE_CW));
    NEGATIVE(RF.ResolveSetup("srcSameSection"));
    
    VERBOSE(RF.DefineSetup("srcSameSectionEven", p34 + p42, RF_SOURCE_CW));
    NEGATIVE(RF.ResolveSetup("srcSameSectionEven"));
    
    VERBOSE(RF.DefineSetup("srcSameSectionDual", p33 + p34 + p41 + p42, RF_SOURCE_CW));
    NEGATIVE(RF.ResolveSetup("srcSameSectionDual"));

    //asking for 4 different sections source in Gen Per Port mode (error from RD resolve, not enough generators)
    // 2 Modules 4 sections split
    PinML srcMux2Mods4Sections = p33 + p41 + p35 + p43 + p37 + p45 + p39 + p47;
    VERBOSE(RF.DefineSetup("srcMux2Mods4SectionsGPP", srcMux2Mods4Sections, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    NEGATIVE(RF.ResolveSetup("srcMux2Mods4SectionsGPP"));
    
    PinML srcMux2Mods4SectionsEven = p34 + p42 + p36 + p44 + p38 + p46 + p40 + p48;
    VERBOSE(RF.DefineSetup("srcMux2Mods4SectionsGPPEven", srcMux2Mods4SectionsEven, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    NEGATIVE(RF.ResolveSetup("srcMux2Mods4SectionsGPPEven"));
    
    PinML srcMux2Mods4SectionsDual = p33 + p34 + p35 + p42 + p43 + p36 + p44;
    VERBOSE(RF.DefineSetup("srcMux2Mods4SectionsGPPDual", srcMux2Mods4SectionsDual, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    NEGATIVE(RF.ResolveSetup("srcMux2Mods4SectionsGPPDual"));

    //asking for measure pins in same mod section
    VERBOSE(RF.DefineSetup("msrSameSection", p33 + p41, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("msrSameSection"));
    
    VERBOSE(RF.DefineSetup("msrSameSectionEven", p34 + p42, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("msrSameSectionEven"));
    
    VERBOSE(RF.DefineSetup("msrSameSectionDual", p33 + p41 + p34 + p42, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("msrSameSectionDual"));

    //asking for a source and measure pin in same section
    VERBOSE(RF.DefineSetup("srcMsrPinsSameSection", p35, RF_SOURCE_CW));
    VERBOSE(RF.DefineSetup("srcMsrPinsSameSection", p51, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("srcMsrPinsSameSection"));
    
    VERBOSE(RF.DefineSetup("srcMsrPinsSameSectionEven", p36, RF_SOURCE_CW));
    VERBOSE(RF.DefineSetup("srcMsrPinsSameSectionEven", p52, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("srcMsrPinsSameSectionEven"));
    
    VERBOSE(RF.DefineSetup("srcMsrPinsSameSectionDual", p35+p36, RF_SOURCE_CW));
    VERBOSE(RF.DefineSetup("srcMsrPinsSameSectionDual", p51+p52, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("srcMsrPinsSameSectionDual"));

    //asking for a measure pin in same mod section as split
    VERBOSE(RF.DefineSetup("srcSplitPlusMeasureSameSection", p33 + p41 + p49, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    VERBOSE(RF.DefineSetup("srcSplitPlusMeasureSameSection", p57, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("srcSplitPlusMeasureSameSection"));
    
    VERBOSE(RF.DefineSetup("srcSplitPlusMeasureSameSectionEven", p34 + p42 + p50, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    VERBOSE(RF.DefineSetup("srcSplitPlusMeasureSameSectionEven", p58, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("srcSplitPlusMeasureSameSectionEven"));
    
    VERBOSE(RF.DefineSetup("srcSplitPlusMeasureSameSectionDual", p33 + p34 + p41 + p42 + p49 + p50, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    VERBOSE(RF.DefineSetup("srcSplitPlusMeasureSameSectionDual", p57 + p58, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("srcSplitPlusMeasureSameSectionDual"));
    
    //asking for source and measure of same pins but using split path (can't incident measure split path)
    RF.DefineSetup("splitPathMeasureSamePins", p33 + p35 + p37 + p39, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("splitPathMeasureSamePins", p33 + p35 + p37 + p39, RF_MEASURE);
    RF.ResolveSetup("splitPathMeasureSamePins");
    
    RF.DefineSetup("splitPathMeasureSamePinsEven", p34 + p36 + p38 + p40, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("splitPathMeasureSamePinsEven", p34 + p36 + p38 + p40, RF_MEASURE);
    RF.ResolveSetup("splitPathMeasureSamePinsEven");
    
    RF.DefineSetup("splitPathMeasureSamePinsDual", p33 + p35 + p37 + p39 + p34 + p36 + p38 + p40, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.DefineSetup("splitPathMeasureSamePinsDual", p33 + p35 + p37 + p39 + p34 + p36 + p38 + p40, RF_MEASURE);
    RF.ResolveSetup("splitPathMeasureSamePinsDual");
    
    //asking for source and measure of same pins except one (errors because trying to source p39 and measure p47 at same time)
    RF.DefineSetup("samePinsSrcMsrExcept1", p33 + p35 + p37 + p39, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("samePinsSrcMsrExcept1", p33 + p35 + p37 + p47, RF_MEASURE);
    RF.ResolveSetup("samePinsSrcMsrExcept1");
    
    RF.DefineSetup("samePinsSrcMsrExcept1Even", p34 + p36 + p38 + p40, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("samePinsSrcMsrExcept1Even", p34 + p36 + p38 + p48, RF_MEASURE);
    RF.ResolveSetup("samePinsSrcMsrExcept1Even");
    
    RF.DefineSetup("samePinsSrcMsrExcept1Dual", p33 + p35 + p37 + p39 + p34 + p36 + p38 + p40, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup("samePinsSrcMsrExcept1Dual", p33 + p35 + p37 + p47 + p34 + p36 + p38 + p48, RF_MEASURE);
    RF.ResolveSetup("samePinsSrcMsrExcept1Dual");
    
    
    //printf("----- PORTMUX and Base Pins -------------------------------------------------\n");

    //asking for mixed 228 and 230 pins in same DefineSetup
    VERBOSE(RF.DefineSetup("pmePinRDPinSameDefine", p33 + p3_RD, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    NEGATIVE(RF.ResolveSetup("pmePinRDPinSameDefine"));
    
    VERBOSE(RF.DefineSetup("pmePinRDPinSameDefineEven", p34 + p4_RD, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    NEGATIVE(RF.ResolveSetup("pmePinRDPinSameDefineEven"));
    
    //asking for mixed 228 and 230 pins in different DefineSetups
    VERBOSE(RF.DefineSetup("pmePinRDPinDiffDefine", p33 + p41, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    VERBOSE(RF.DefineSetup("pmePinRDPinDiffDefine", p3_RD, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("pmePinRDPinDiffDefine"));
    
    VERBOSE(RF.DefineSetup("pmePinRDPinDiffDefineEven", p34 + p42, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    VERBOSE(RF.DefineSetup("pmePinRDPinDiffDefineEven", p4_RD, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("pmePinRDPinDiffDefineEven"));
    
    //asking for base pin that uses same module as PORTMUX Ref Pin (error from Base System)
    VERBOSE(RF.DefineSetup("sameBaseQPMSrc", p35 + p3, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT));
    NEGATIVE(RF.ResolveSetup("sameBaseQPMSrc"));
    
    VERBOSE(RF.DefineSetup("sameBaseQPMSrcEven", p36 + p4, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT));
    NEGATIVE(RF.ResolveSetup("sameBaseQPMSrcEven"));
    
    VERBOSE(RF.DefineSetup("sameBaseQPMMsr", p5 + p45, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("sameBaseQPMMsr"));
    
    VERBOSE(RF.DefineSetup("sameBaseQPMMsrEven", p6 + p46, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("sameBaseQPMMsrEven"));
    
    //asking for base pin + RFMUX pin of same section Source
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePin", p33 + p25, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    NEGATIVE(RF.ResolveSetup("pmePinAndOwnRefBasePin"));
    
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePinEven", p34 + p26, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    NEGATIVE(RF.ResolveSetup("pmePinAndOwnRefBasePinEven"));
    
    //asking for base pin + RFMUX pin of same section Measure
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePin2", p35 + p27, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("pmePinAndOwnRefBasePin2"));
    
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePin2Even", p36 + p28, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("pmePinAndOwnRefBasePin2Even"));
    
    //asking for base + RFMUX pin of same section in different DefineSetup
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePin3", p33, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePin3", p25, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("pmePinAndOwnRefBasePin3"));
    
    //asking for base + RFMUX pin of same section in different DefineSetup
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePin3Even", p34, RF_SOURCE_CW, RF_PORTEXP_SPLIT));
    VERBOSE(RF.DefineSetup("pmePinAndOwnRefBasePin3Even", p26, RF_MEASURE));
    NEGATIVE(RF.ResolveSetup("pmePinAndOwnRefBasePin3Even"));

    //Delete Setups  
    RF.DeleteSetup("srcSameSection");
    RF.DeleteSetup("srcSameSectionEven");
    RF.DeleteSetup("srcSameSectionDual");
    RF.DeleteSetup("srcMux2Mods4SectionsGPP");
    RF.DeleteSetup("srcMux2Mods4SectionsGPPEven");
    RF.DeleteSetup("srcMux2Mods4SectionsGPPDual");
    RF.DeleteSetup("msrSameSection");
    RF.DeleteSetup("msrSameSectionEven");
    RF.DeleteSetup("msrSameSectionDual");
    RF.DeleteSetup("srcMsrPinsSameSection");
    RF.DeleteSetup("srcMsrPinsSameSectionEven");
    RF.DeleteSetup("srcMsrPinsSameSectionDual");
    RF.DeleteSetup("srcSplitPlusMeasureSameSection");
    RF.DeleteSetup("srcSplitPlusMeasureSameSectionEven");
    RF.DeleteSetup("srcSplitPlusMeasureSameSectionDual");
    RF.DeleteSetup("splitPathMeasureSamePins");
    RF.DeleteSetup("splitPathMeasureSamePinsEven");
    RF.DeleteSetup("splitPathMeasureSamePinsDual");
    RF.DeleteSetup("samePinsSrcMsrExcept1");
    RF.DeleteSetup("samePinsSrcMsrExcept1Even");
    RF.DeleteSetup("samePinsSrcMsrExcept1Dual");

    RF.DeleteSetup("pmePinRDPinSameDefine");
    RF.DeleteSetup("pmePinRDPinSameDefineEven");
    RF.DeleteSetup("pmePinRDPinDiffDefine");
    RF.DeleteSetup("pmePinRDPinDiffDefineEven");
    RF.DeleteSetup("sameBaseQPMSrc");
    RF.DeleteSetup("sameBaseQPMSrcEven");
    RF.DeleteSetup("sameBaseQPMMsr");
    RF.DeleteSetup("sameBaseQPMMsrEven");
    RF.DeleteSetup("pmePinAndOwnRefBasePin");
    RF.DeleteSetup("pmePinAndOwnRefBasePinEven");
    RF.DeleteSetup("pmePinAndOwnRefBasePin2");
    RF.DeleteSetup("pmePinAndOwnRefBasePin2Even");
    RF.DeleteSetup("pmePinAndOwnRefBasePin3");
    RF.DeleteSetup("pmePinAndOwnRefBasePin3Even");
}



TEST(SetSource)
{
   //setups that need to be tested"
   //   - thru path
   
   //   - setAttenUser error - level too low
   
   //   - mux path - no user attenuation, no max level
   //   - mux path - no user attenuation, max level
   //   - mux path - user attenuation, no max level
   //   - mux path - user attenuation, max level
   
   //   - mux path error - red dragon level too low  
   
   //   - split path - no user atten, same power level, no max level
   //   - split path - no user atten, same power level, max level
   //   - split path - no user atten, diff power level, no max level
   //   - split path - no user atten, diff power level, max level
   
   //   - split path - user atten, same power level, no max level
   //   - split path - user atten, same power level, max level
   //   - split path - user atten, diff power level, no max level
   //   - split path - user atten, diff power level, max level

	printf("##### SetSource ###################################################\n");

	FloatS maxLevel = 4.0;
	FloatS1D levels4(4, -4);
	levels4[1] = -3;
	levels4[2] = -2;
	levels4[3] = -1;
	
	FloatS1D levels8(8, -4);
	levels8[1] = -3;
	levels8[2] = -2;
	levels8[3] = -1;
    levels8[4] =  0;
	levels8[5] =  1;
	levels8[6] =  2;
    levels8[7] =  3;
    
	FloatS1D freqsDiff4(4, 1e9);
	freqsDiff4[2] = 2e9;
	freqsDiff4[3] = 2e9;

	FloatS1D freqsSame4(4,1e9);
	
    FloatS1D freqsDiff8(8, 1e9);
	freqsDiff8[4] = 2e9;
	freqsDiff8[5] = 2e9;
    freqsDiff8[6] = 2e9;
	freqsDiff8[7] = 2e9;

	FloatS1D freqsSame8(8,1e9);

    /////////////////////////////////////////////////
    // simple SetSource with single PME pin
    RF.DefineSetup("srcMux", p33, RF_SOURCE_CW);
	RF.ResolveSetup("srcMux");
	RF.SelectSetup("srcMux");

	VERBOSE(RF.SetSource(p33, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));   
    VERBOSE(RF.SetSource(p33, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

	VERBOSE(RF.SetSource(p33, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR));   
    VERBOSE(RF.SetSource(p33, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    RF.DefineSetup("srcMuxEven", p34, RF_SOURCE_CW);
	RF.ResolveSetup("srcMuxEven");
	RF.SelectSetup("srcMuxEven");

	VERBOSE(RF.SetSource(p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));   
    VERBOSE(RF.SetSource(p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

	VERBOSE(RF.SetSource(p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR));   
    VERBOSE(RF.SetSource(p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcMuxDual", p33+p34, RF_SOURCE_CW);
	RF.ResolveSetup("srcMuxDual");
	RF.SelectSetup("srcMuxDual");

	VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));   
    VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

	VERBOSE(RF.SetSource(p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR));   
    VERBOSE(RF.SetSource(p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    /////////////////////////////////////////////////
    //using gen per port and 2 mux mode ports, so that each gen sources 1 PME port
    RF.DefineSetup("srcMuxGPP", p33 + p35, RF_SOURCE_CW);
	RF.ResolveSetup("srcMuxGPP");
	RF.SelectSetup("srcMuxGPP");

    VERBOSE(RF.SetSource(p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));
    VERBOSE(RF.SetSource(p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));
    VERBOSE(RF.SetSource(p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    RF.DefineSetup("srcMuxGPPEven", p34 + p36, RF_SOURCE_CW);
	RF.ResolveSetup("srcMuxGPPEven");
	RF.SelectSetup("srcMuxGPPEven");

    VERBOSE(RF.SetSource(p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));
    VERBOSE(RF.SetSource(p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));
    VERBOSE(RF.SetSource(p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcMuxGPPDual", p33 + p34, RF_SOURCE_CW);
	RF.ResolveSetup("srcMuxGPPDual");
	RF.SelectSetup("srcMuxGPPDual");

    VERBOSE(RF.SetSource(p33 + p34, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));
    VERBOSE(RF.SetSource(p33 + p34, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p34, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));
    VERBOSE(RF.SetSource(p33 + p34, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    /////////////////////////////////////////////////
    //using gen per port and 2 mux mode ports, so that both PME ports are sourced with same gen
    RF.DefineSetup("srcMuxGenSplit", p33 + p35, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("srcMuxGenSplit");
	RF.SelectSetup("srcMuxGenSplit");

	VERBOSE(RF.SetSource(p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));
    VERBOSE(RF.SetSource(p33 + p35, -1.2, 1.25e9,  RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));
    VERBOSE(RF.SetSource(p33 + p35, -1.2, 1.25e9,  RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    RF.DefineSetup("srcMuxGenSplitEven", p34 + p36, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("srcMuxGenSplitEven");
	RF.SelectSetup("srcMuxGenSplitEven");

	VERBOSE(RF.SetSource(p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));
    VERBOSE(RF.SetSource(p34 + p36, -1.2, 1.25e9,  RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));
    VERBOSE(RF.SetSource(p34 + p36, -1.2, 1.25e9,  RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcMuxGenSplitDual", p33 + p34 + p35 + p36, RF_SOURCE_CW, RF_GEN_SPLIT);
	RF.ResolveSetup("srcMuxGenSplitDual");
	RF.SelectSetup("srcMuxGenSplitDual");

	VERBOSE(RF.SetSource(p33 + p34 + p35 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));
    VERBOSE(RF.SetSource(p33 + p34 + p35 + p36, -1.2, 1.25e9,  RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p34 + p35 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));
    VERBOSE(RF.SetSource(p33 + p34 + p35 + p36, -1.2, 1.25e9,  RF_PERFORMANCE_HIGH_SNR, maxLevel));

    /////////////////////////////////////////////////
    //using Split Mode Ports, 2 pins sourced by each src gen, diff freqs
    RF.DefineSetup("srcSplitPME_GPPbase", p33 + p41 + p35 + p43, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcSplitPME_GPPbase");
	RF.SelectSetup("srcSplitPME_GPPbase");

    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    RF.DefineSetup("srcSplitPME_GPPbaseEven", p34 + p42 + p36 + p44, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcSplitPME_GPPbaseEven");
	RF.SelectSetup("srcSplitPME_GPPbaseEven");

    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcSplitPME_GPPbaseDual", p33 + p41 + p34 + p42, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    RF.ResolveSetup("srcSplitPME_GPPbaseDual");
	RF.SelectSetup("srcSplitPME_GPPbaseDual");

    VERBOSE(RF.SetSource(p33 + p41 + p34 + p42, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p33 + p41 + p34 + p42, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p41 + p34 + p42, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p33 + p41 + p34 + p42, levels4, freqsDiff4, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    /////////////////////////////////////////////////
    //using Split Mode Ports, 2 ports each module section, same gen
    RF.DefineSetup("srcSplitPME_SplitBase", p33 + p41 + p35 + p43, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPME_SplitBase");
	RF.SelectSetup("srcSplitPME_SplitBase");

    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsSame4, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsSame4, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsSame4, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p33 + p41 + p35 + p43, levels4, freqsSame4, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    RF.DefineSetup("srcSplitPME_SplitBaseEven", p34 + p42 + p36 + p44, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPME_SplitBaseEven");
	RF.SelectSetup("srcSplitPME_SplitBaseEven");

    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsSame4, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsSame4, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsSame4, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p34 + p42 + p36 + p44, levels4, freqsSame4, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcSplitPME_SplitBaseDual",p33 + p34 + p41 + p42 + p35 + p36 + p43 + p44, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPME_SplitBaseDual");
	RF.SelectSetup("srcSplitPME_SplitBaseDual");

    VERBOSE(RF.SetSource(p33 + p34 + p41 + p42 + p35 + p36 + p43 + p44, levels8, freqsSame8, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p33 + p34 + p41 + p42 + p35 + p36 + p43 + p44, levels8, freqsSame8, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p33 + p34 + p41 + p42 + p35 + p36 + p43 + p44, levels8, freqsSame8, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p33 + p34 + p41 + p42 + p35 + p36 + p43 + p44, levels8, freqsSame8, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    /////////////////////////////////////////////////
    // Max Ports Setup (all 4 sections of odd sourcing all its pins, 
    // aka 16 pins from 4 base RF pins in single brick, or 32 pins from 8 base RF pins in dual brick
    PinML allOddPorts = p33 + p35 + p37 + p39 + p41 + p43 + p45 + p47 + p49 + p51 + p53 + p55 + p57 + p59 + p61 + p63;
    RF.DefineSetup("secSplitAllOddPorts", allOddPorts, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("secSplitAllOddPorts");
	RF.SelectSetup("secSplitAllOddPorts");

    VERBOSE(RF.SetSource(allOddPorts, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(allOddPorts, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(allOddPorts, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(allOddPorts, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    PinML allEvenPorts = p34 + p36 + p38 + p40 + p42 + p44 + p46 + p48 + p50 + p52 + p54 + p56 + p58 + p60 + p62 + p64;
    RF.DefineSetup("secSplitAllEvenPorts", allEvenPorts, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("secSplitAllEvenPorts");
	RF.SelectSetup("secSplitAllEvenPorts");

    VERBOSE(RF.SetSource(allEvenPorts, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(allEvenPorts, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(allEvenPorts, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(allEvenPorts, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    PinML allPorts = allOddPorts + allEvenPorts;
    RF.DefineSetup("secSplitAllPorts", allPorts, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("secSplitAllPorts");
	RF.SelectSetup("secSplitAllPorts");

    VERBOSE(RF.SetSource(allPorts, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(allPorts, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(allPorts, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(allPorts, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));


    // Using Base Pins

    /////////////////////////////////////////////////
    //calling base driver pin with Slot 230 version
	RF.DefineSetup("srcBasePin", p3 + p5, RF_SOURCE_CW);
	RF.ResolveSetup("srcBasePin");
	RF.SelectSetup("srcBasePin");

    VERBOSE(RF.SetSource(p3 + p5, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p3 + p5, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p3 + p5, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p3 + p5, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    RF.DefineSetup("srcBasePinEven", p4 + p6, RF_SOURCE_CW);
	RF.ResolveSetup("srcBasePinEven");
	RF.SelectSetup("srcBasePinEven");

    VERBOSE(RF.SetSource(p4 + p6, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p4 + p6, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p4 + p6, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p4 + p6, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcBasePin", p3 + p4, RF_SOURCE_CW);
	RF.ResolveSetup("srcBasePin");
	RF.SelectSetup("srcBasePin");

    VERBOSE(RF.SetSource(p3 + p4, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p3 + p4, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p3 + p4, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p3 + p4, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    /////////////////////////////////////////////////
    // Using Base Pins and PME pins mux mode at same time
    RF.DefineSetup("srcSplitPMEandBase", p5 + p7 + p33 + p35, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEandBase");
	RF.SelectSetup("srcSplitPMEandBase");

    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    // even
    RF.DefineSetup("srcSplitPMEandBaseEven", p6 + p8 + p34 + p36, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEandBaseEven");
	RF.SelectSetup("srcSplitPMEandBaseEven");

    VERBOSE(RF.SetSource(p6 + p8 + p34 + p36, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p6 + p8 + p34 + p36, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p6 + p8 + p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p6 + p8 + p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcSplitPMEandBase", p5 + p7 + p33 + p35 + p6 + p8 + p34 + p36, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEandBase");
	RF.SelectSetup("srcSplitPMEandBase");

    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35 + p6 + p8 + p34 + p36, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35 + p6 + p8 + p34 + p36, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35 + p6 + p8 + p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p5 + p7 + p33 + p35 + p6 + p8 + p34 + p36, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    /////////////////////////////////////////////////
    // Using Base Pins and PME pins split mode at same time
    RF.DefineSetup("srcSplitPMEAndBase2", p5 + p33 + p41 + p35 + p43 + p39 + p47, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEAndBase2");
	RF.SelectSetup("srcSplitPMEAndBase2");

    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // even
    RF.DefineSetup("srcSplitPMEAndBase2Even", p6 + p34 + p42 + p36 + p44 + p40 + p48, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEAndBase2Even");
	RF.SelectSetup("srcSplitPMEAndBase2Even");

    VERBOSE(RF.SetSource(p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));
    
    // dual
    RF.DefineSetup("srcSplitPMEAndBase2Dual", p5 + p33 + p41 + p35 + p43 + p39 + p47 +
                                              p6 + p34 + p42 + p36 + p44 + p40 + p48, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup("srcSplitPMEAndBase2Dual");
	RF.SelectSetup("srcSplitPMEAndBase2Dual");

    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47 +
                         p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));    
    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47 +
                         p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47 +
                         p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR));    
    VERBOSE(RF.SetSource(p5 + p33 + p41 + p35 + p43 + p39 + p47 +
                         p6 + p34 + p42 + p36 + p44 + p40 + p48, -1.2,  1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    // RF.Terminate()
    VERBOSE(RF.Terminate(p5));
    VERBOSE(RF.Terminate(p6));
    VERBOSE(RF.Terminate(p33+p41));
    VERBOSE(RF.Terminate(p34+p42));
    VERBOSE(RF.Terminate(p47));
    VERBOSE(RF.Terminate(p48));
    VERBOSE(RF.Terminate(p33+p34));

    //Delete Setups 
    RF.DeleteSetup("srcMux");
    RF.DeleteSetup("srcMuxEven");
    RF.DeleteSetup("srcMuxDual");
    RF.DeleteSetup("srcMuxGPP");
    RF.DeleteSetup("srcMuxGPPEven");
    RF.DeleteSetup("srcMuxGPPDual");
    RF.DeleteSetup("srcMuxGenSplit");
    RF.DeleteSetup("srcMuxGenSplitEven");
    RF.DeleteSetup("srcMuxGenSplitDual");
    RF.DeleteSetup("srcSplitPME_GPPbase");
    RF.DeleteSetup("srcSplitPME_GPPbaseEven");
    RF.DeleteSetup("srcSplitPME_GPPbaseDual");
    RF.DeleteSetup("srcSplitPME_SplitBase");
    RF.DeleteSetup("srcSplitPME_SplitBaseEven");
    RF.DeleteSetup("srcSplitPME_SplitBaseDual");
    RF.DeleteSetup("secSplitAllOddPorts");
    RF.DeleteSetup("secSplitAllEvenPorts");
    RF.DeleteSetup("secSplitAllPorts");
    RF.DeleteSetup("srcBasePin");
    RF.DeleteSetup("srcBasePinEven");
    RF.DeleteSetup("srcBasePinDual");
    RF.DeleteSetup("srcSplitPMEandBase");
    RF.DeleteSetup("srcSplitPMEandBaseEven");
    RF.DeleteSetup("srcSplitPMEandBaseDual");
    RF.DeleteSetup("srcSplitPMEAndBase2");
    RF.DeleteSetup("srcSplitPMEAndBase2Even");
    RF.DeleteSetup("srcSplitPMEAndBase2Dual");
}

TEST (SetSourceNegative)
{
	printf("##### SetSource Negative ##########################################\n");
    PinML myPins = p33 + p34 + p5 + p6;
    VERBOSE(RF.DefineSetup("srcSetup", myPins, RF_SOURCE_CW, RF_GEN_SPLIT));
	VERBOSE(RF.ResolveSetup("srcSetup"));
	VERBOSE(RF.SelectSetup("srcSetup"));

	//Invalid Levels
    NEGATIVE(RF.SetSource(myPins, 26, 1e9));
	NEGATIVE(RF.SetSource(myPins, -201, 1e9));

	// Invalid Freqs
	NEGATIVE(RF.SetSource(myPins, 0.0, 1e3));
	NEGATIVE(RF.SetSource(myPins, 0.0, 14e9));

	// Max Level Limits
	NEGATIVE(RF.SetSource(myPins, 0.0, 1e9, RF_PERFORMANCE_HIGH_LINEARITY, (FloatS)19.1));
	NEGATIVE(RF.SetSource(myPins, -121.0, 1e9, RF_PERFORMANCE_HIGH_LINEARITY, (FloatS)-121));

    //MaxLevel lower than user level
    FloatM1D levels(4, -1.0);
    levels[SITE_1][3] = 0;
    NEGATIVE(RF.SetSource(myPins, levels, 1e9, RF_PERFORMANCE_HIGH_LINEARITY, (FloatS)-1.0));

	//Invalid Performance Mode
	NEGATIVE(RF.SetSource(myPins, 1.0, 1e9, RF_PERFORMANCE_ENHANCED_SNR));
}

TEST (SetMeasure)
{
    printf("##### SetMeasure ##################################################\n");
    
    FloatM1D readPower, simPower;
    FloatM2D domainPower, simDomainPower;
    
    /////////////////////////////////////////////////
    //basic 1 pin measure
    VERBOSE(RF.DefineSetup("basicMsr", p33, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsr"));
	VERBOSE(RF.SelectSetup("basicMsr"));

	VERBOSE(RF.SetMeasure(p33, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33));
	VERBOSE(RF.ReadPower(p33, readPower, simPower));
	
	// even
	VERBOSE(RF.DefineSetup("basicMsrEven", p34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrEven"));
	VERBOSE(RF.SelectSetup("basicMsrEven"));

	VERBOSE(RF.SetMeasure(p34, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p34));
	VERBOSE(RF.ReadPower(p34, readPower, simPower));
	
	// dual
	VERBOSE(RF.DefineSetup("basicMsrDual", p33+p34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrDual"));
	VERBOSE(RF.SelectSetup("basicMsrDual"));

	VERBOSE(RF.SetMeasure(p33+p34, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p34));
	VERBOSE(RF.ReadPower(p33+p34, readPower, simPower));

    /////////////////////////////////////////////////
    // 1 pin measure per module section
    VERBOSE(RF.DefineSetup("basicMsrAllSections", p33+p43+p45+p55, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrAllSections"));
	VERBOSE(RF.SelectSetup("basicMsrAllSections"));

    VERBOSE(RF.SetMeasure(p33+p43+p45+p55, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(p33+p43+p45+p55));
    VERBOSE(RF.ReadTimeDomain(p33+p43+p45+p55, RF_DATA_RAW, domainPower, simDomainPower));
    
    // even
    VERBOSE(RF.DefineSetup("basicMsrAllSectionsEven", p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrAllSectionsEven"));
	VERBOSE(RF.SelectSetup("basicMsrAllSectionsEven"));

    VERBOSE(RF.SetMeasure(p34+p44+p46+p56, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(p34+p44+p46+p56));
    VERBOSE(RF.ReadTimeDomain(p34+p44+p46+p56, RF_DATA_RAW, domainPower, simDomainPower));
    
    // dual
    VERBOSE(RF.DefineSetup("basicMsrAllSectionsDual", p33+p43+p45+p55+p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrAllSectionsDual"));
	VERBOSE(RF.SelectSetup("basicMsrAllSectionsDual"));

    VERBOSE(RF.SetMeasure(p33+p43+p45+p55+p34+p44+p46+p56, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(p33+p43+p45+p55+p34+p44+p46+p56));
    VERBOSE(RF.ReadTimeDomain(p33+p43+p45+p55+p34+p44+p46+p56, RF_DATA_RAW, domainPower, simDomainPower));

    /////////////////////////////////////////////////
	//same pin source and measure all 4 sections (mux mode source and incident measure)
    VERBOSE(RF.DefineSetup("srcMsrSamePins", p33+p43+p45+p55, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup("srcMsrSamePins", p33+p43+p45+p55, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcMsrSamePins"));
    VERBOSE(RF.SelectSetup("srcMsrSamePins"));

    VERBOSE(RF.SetSource(p33+p43+p45+p55, 0.0, 2.4e9));
	VERBOSE(RF.SetMeasure(p33+p43+p45+p55, RF_INCIDENT, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p43+p45+p55));
	VERBOSE(RF.ReadPower(p33+p43+p45+p55, readPower, simPower));
	
	// even
	VERBOSE(RF.DefineSetup("srcMsrSamePinsEven", p34+p44+p46+p56, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup("srcMsrSamePinsEven", p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcMsrSamePinsEven"));
    VERBOSE(RF.SelectSetup("srcMsrSamePinsEven"));

    VERBOSE(RF.SetSource(p34+p44+p46+p56, 0.0, 2.4e9));
	VERBOSE(RF.SetMeasure(p34+p44+p46+p56, RF_INCIDENT, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p34+p44+p46+p56));
	VERBOSE(RF.ReadPower(p34+p44+p46+p56, readPower, simPower));
	
	// dual
	VERBOSE(RF.DefineSetup("srcMsrSamePinsDual", p33+p43+p45+p55+p34+p44+p46+p56, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup("srcMsrSamePinsDual", p33+p43+p45+p55+p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcMsrSamePinsDual"));
    VERBOSE(RF.SelectSetup("srcMsrSamePinsDual"));

    VERBOSE(RF.SetSource(p33+p43+p45+p55+p34+p44+p46+p56, 0.0, 2.4e9));
	VERBOSE(RF.SetMeasure(p33+p43+p45+p55+p34+p44+p46+p56, RF_INCIDENT, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p43+p45+p55+p34+p44+p46+p56));
	VERBOSE(RF.ReadPower(p33+p43+p45+p55+p34+p44+p46+p56, readPower, simPower));
    
    /////////////////////////////////////////////////
	// base pins only (via slot 230)
	VERBOSE(RF.DefineSetup("basicMsrBasePins", p3+p5, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrBasePins"));
	VERBOSE(RF.SelectSetup("basicMsrBasePins"));

	VERBOSE(RF.SetMeasure(p3+p5, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p3+p5));
	VERBOSE(RF.ReadFrequencyDomain(p3+p5, RF_FFT, RF_DATA_RAW, domainPower, simDomainPower));
	
	// even
    VERBOSE(RF.DefineSetup("basicMsrBasePins", p4+p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrBasePins"));
	VERBOSE(RF.SelectSetup("basicMsrBasePins"));

	VERBOSE(RF.SetMeasure(p4+p6, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p4+p6));
	VERBOSE(RF.ReadFrequencyDomain(p4+p6, RF_FFT, RF_DATA_RAW, domainPower, simDomainPower));
	
	// dual
	VERBOSE(RF.DefineSetup("basicMsrBasePins", p3 + p4 + p5 + p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrBasePins"));
	VERBOSE(RF.SelectSetup("basicMsrBasePins"));

	VERBOSE(RF.SetMeasure(p3 + p4 + p5 + p6, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p3 + p4 + p5 + p6));
	VERBOSE(RF.ReadFrequencyDomain(p3 + p4 + p5 + p6, RF_FFT, RF_DATA_RAW, domainPower, simDomainPower));

    /////////////////////////////////////////////////
    // base pins and PORTMUX pins at same time
	VERBOSE(RF.DefineSetup("basicMsrMixedPins", p33+p39+p3+p5, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrMixedPins"));
	VERBOSE(RF.SelectSetup("basicMsrMixedPins"));

	VERBOSE(RF.SetMeasure(p33+p39+p3+p5, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p39+p3+p5));
    VERBOSE(RF.ReadFrequencyDomain(p33+p39+p3+p5, RF_FFT, RF_DATA_RAW, domainPower, simDomainPower));
    
    // even
    VERBOSE(RF.DefineSetup("basicMsrMixedPinsEven", p34+p40+p4+p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrMixedPinsEven"));
	VERBOSE(RF.SelectSetup("basicMsrMixedPinsEven"));

	VERBOSE(RF.SetMeasure(p34+p40+p4+p6, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p34+p40+p4+p6));
    VERBOSE(RF.ReadFrequencyDomain(p34+p40+p4+p6, RF_FFT, RF_DATA_RAW, domainPower, simDomainPower));
    
    // dual
    VERBOSE(RF.DefineSetup("basicMsrMixedPinsDual", p33+p34+p39+p40+p3+p4+p5+p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsrMixedPinsDual"));
	VERBOSE(RF.SelectSetup("basicMsrMixedPinsDual"));

	VERBOSE(RF.SetMeasure(p33+p34+p39+p40+p3+p4+p5+p6, RF_SCALAR, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p34+p39+p40+p3+p4+p5+p6));
    VERBOSE(RF.ReadFrequencyDomain(p33+p34+p39+p40+p3+p4+p5+p6, RF_FFT, RF_DATA_RAW, domainPower, simDomainPower));

	//Delete Setups 
    RF.DeleteSetup("basicMsr");
    RF.DeleteSetup("basicMsrEven");
    RF.DeleteSetup("basicMsrDual");
    RF.DeleteSetup("basicMsrAllSections");
    RF.DeleteSetup("basicMsrAllSectionsEven");
    RF.DeleteSetup("basicMsrAllSectionsDual");
    RF.DeleteSetup("srcMsrSamePins");
    RF.DeleteSetup("srcMsrSamePinsEven");
    RF.DeleteSetup("srcMsrSamePinsDual");
    RF.DeleteSetup("basicMsrBasePins");
    RF.DeleteSetup("basicMsrBasePinsEven");
    RF.DeleteSetup("basicMsrBasePinsDual");
    RF.DeleteSetup("basicMsrMixedPins");
    RF.DeleteSetup("basicMsrMixedPinsEven");
    RF.DeleteSetup("basicMsrMixedPinsDual");
}


TEST (SetMeasure_Negative)
{
    printf("##### SetMeasure Negative #########################################\n");
    
    // just a few basic calls to make sure the base driver is still catching errors- 
    // only base system validate is being used, no need to revalidate entire base system here
    
    VERBOSE(RF.DefineSetup("basicMsr", p33+p44+p45+p8, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsr"));
	VERBOSE(RF.SelectSetup("basicMsr"));

    // invalid levels    
	NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR,   25.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));
    NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR, -200.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));

    // invalid freqs
	NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR, 0.0, 22.4e9, 10e3, 3, RF_AVERAGE_POWER));
    NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR, 0.0,    5e3, 10e3, 3, RF_AVERAGE_POWER));
    
    // invalid num averages
    NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR, 0.0, 1e9, 10e3,     0, RF_AVERAGE_POWER));
    NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR, 0.0, 1e9, 10e3, 100e3, RF_AVERAGE_POWER));
    
    // invalid res band
    NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR, 0.0, 1e9,    -1, 3, RF_AVERAGE_POWER));
    NEGATIVE(RF.SetMeasure(p33+p44+p45+p8, RF_SCALAR, 0.0, 1e9, 500e3, 3, RF_AVERAGE_POWER));
    
    //RF.DeleteSetup("basicMsr");
}

TEST (SetMeasureUser)
{
    printf("##### SetMeasureUser ##############################################\n");

    FloatM1D readPower1, simPower1;
    FloatM2D domainPower1, simDomainPower1;
    
    FloatM1D readPower2, simPower2;
    FloatM2D domainPower2, simDomainPower2;
    
    FloatM1D readPower4, simPower4;
    FloatM2D domainPower4, simDomainPower4;
    
    FloatM1D readPower8, simPower8;
    FloatM2D domainPower8, simDomainPower8;

    /////////////////////////////////////////////////
    //basic 1 pin measure
    VERBOSE(RF.DefineSetup("basicUMsr", p33, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUMsr"));
	VERBOSE(RF.SelectSetup("basicUMsr"));

	VERBOSE(RF.SetMeasureUser(p33, RF_SCALAR, 0.0, 2.4e9, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	VERBOSE(RF.SetDigitizer(p33, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));

	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33));
	VERBOSE(RF.ReadPower(p33, readPower1, simPower1));
	
	// even
	VERBOSE(RF.DefineSetup("basicUMsrEven", p34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUMsrEven"));
	VERBOSE(RF.SelectSetup("basicUMsrEven"));

	VERBOSE(RF.SetMeasureUser(p34, RF_SCALAR, 0.0, 2.4e9, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	VERBOSE(RF.SetDigitizer(p34, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));

	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p34));
	VERBOSE(RF.ReadPower(p34, readPower1, simPower1));	
	
	// dual
	VERBOSE(RF.DefineSetup("basicUMsrDual", p33+p34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUMsrDual"));
	VERBOSE(RF.SelectSetup("basicUMsrDual"));

	VERBOSE(RF.SetMeasureUser(p33+p34, RF_SCALAR, 0.0, 2.4e9, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	VERBOSE(RF.SetDigitizer(p33+p34, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));

	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p34));
	VERBOSE(RF.ReadPower(p33+p34, readPower2, simPower2));	

    /////////////////////////////////////////////////
    // 1 pin measure per module section
    VERBOSE(RF.DefineSetup("basicUserMsrAllSections", p33+p43+p45+p55, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrAllSections"));
	VERBOSE(RF.SelectSetup("basicUserMsrAllSections"));

	VERBOSE(RF.SetMeasureUser(p33+p43+p45+p55, RF_SCALAR, 0.0, 1500e6, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	VERBOSE(RF.SetDigitizer(p33+p43+p45+p55, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(p33+p43+p45+p55));
    VERBOSE(RF.ReadTimeDomain(p33+p43+p45+p55, RF_DATA_RAW, domainPower4, simDomainPower4));
    
    // even
    VERBOSE(RF.DefineSetup("basicUserMsrAllSectionsEven", p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrAllSectionsEven"));
	VERBOSE(RF.SelectSetup("basicUserMsrAllSectionsEven"));

	VERBOSE(RF.SetMeasureUser(p34+p44+p46+p56, RF_SCALAR, 0.0, 1500e6, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	VERBOSE(RF.SetDigitizer(p34+p44+p46+p56, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(p34+p44+p46+p56));
    VERBOSE(RF.ReadTimeDomain(p34+p44+p46+p56, RF_DATA_RAW, domainPower4, simDomainPower4));
    
    // dual
    VERBOSE(RF.DefineSetup("basicUserMsrAllSectionsDual", p33+p43+p45+p55+p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrAllSectionsDual"));
	VERBOSE(RF.SelectSetup("basicUserMsrAllSectionsDual"));

	VERBOSE(RF.SetMeasureUser(p33+p43+p45+p55+p34+p44+p46+p56, RF_SCALAR, 0.0, 1500e6, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	VERBOSE(RF.SetDigitizer(p33+p43+p45+p55+p34+p44+p46+p56, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
    VERBOSE(RF.Prepare());
    VERBOSE(RF.StartMeasure(p33+p43+p45+p55+p34+p44+p46+p56));
    VERBOSE(RF.ReadTimeDomain(p33+p43+p45+p55+p34+p44+p46+p56, RF_DATA_RAW, domainPower4, simDomainPower4));

    /////////////////////////////////////////////////
	//same pin source and measure all 4 sections (mux mode source and incident measure)
    VERBOSE(RF.DefineSetup("srcUserMsrSamePins", p33+p43+p45+p55, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup("srcUserMsrSamePins", p33+p43+p45+p55, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcUserMsrSamePins"));
    VERBOSE(RF.SelectSetup("srcUserMsrSamePins"));

    VERBOSE(RF.SetSource(p33+p43+p45+p55, 0.0, 2.4e9));
	VERBOSE(RF.SetMeasureUser(p33+p43+p45+p55, RF_INCIDENT, 0.0, 2.4e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6));
	VERBOSE(RF.SetDigitizer(p33+p43+p45+p55, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p43+p45+p55));
	VERBOSE(RF.ReadFrequencyDomain(p33+p43+p45+p55, RF_FFT, RF_DATA_RAW, domainPower4, simDomainPower4));
	
	// even
	VERBOSE(RF.DefineSetup("srcUserMsrSamePinsEven", p34+p44+p46+p56, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup("srcUserMsrSamePinsEven", p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcUserMsrSamePinsEven"));
    VERBOSE(RF.SelectSetup("srcUserMsrSamePinsEven"));

    VERBOSE(RF.SetSource(p34+p44+p46+p56, 0.0, 2.4e9));
	VERBOSE(RF.SetMeasureUser(p34+p44+p46+p56, RF_INCIDENT, 0.0, 2.4e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6));
	VERBOSE(RF.SetDigitizer(p34+p44+p46+p56, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p34+p44+p46+p56));
	VERBOSE(RF.ReadFrequencyDomain(p34+p44+p46+p56, RF_FFT, RF_DATA_RAW, domainPower4, simDomainPower4));
	
	// dual
	VERBOSE(RF.DefineSetup("srcUserMsrSamePinsDual", p33+p43+p45+p55+p34+p44+p46+p56, RF_SOURCE_CW, RF_GEN_SPLIT));
    VERBOSE(RF.DefineSetup("srcUserMsrSamePinsDual", p33+p43+p45+p55+p34+p44+p46+p56, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcUserMsrSamePinsDual"));
    VERBOSE(RF.SelectSetup("srcUserMsrSamePinsDual"));

    VERBOSE(RF.SetSource(p33+p43+p45+p55+p34+p44+p46+p56, 0.0, 2.4e9));
	VERBOSE(RF.SetMeasureUser(p33+p43+p45+p55+p34+p44+p46+p56, RF_INCIDENT, 0.0, 2.4e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6));
	VERBOSE(RF.SetDigitizer(p33+p43+p45+p55+p34+p44+p46+p56, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p43+p45+p55+p34+p44+p46+p56));
	VERBOSE(RF.ReadFrequencyDomain(p33+p43+p45+p55+p34+p44+p46+p56, RF_FFT, RF_DATA_RAW, domainPower8, simDomainPower8));

    /////////////////////////////////////////////////
	// base pins only (via slot 230)
	VERBOSE(RF.DefineSetup("basicUserMsrBasePins", p3+p5, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrBasePins"));
	VERBOSE(RF.SelectSetup("basicUserMsrBasePins"));

	VERBOSE(RF.SetMeasureUser(p3+p5, RF_SCALAR, 0.0, 5e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6, RF_PERFORMANCE_HIGH_LINEARITY));
	VERBOSE(RF.SetDigitizer(p3+p5, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p3+p5));
    VERBOSE(RF.ReadPower(p3+p5, readPower2, simPower2));
    
    // even
    VERBOSE(RF.DefineSetup("basicUserMsrBasePinsEven", p4+p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrBasePinsEven"));
	VERBOSE(RF.SelectSetup("basicUserMsrBasePinsEven"));

	VERBOSE(RF.SetMeasureUser(p4+p6, RF_SCALAR, 0.0, 5e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6, RF_PERFORMANCE_HIGH_LINEARITY));
	VERBOSE(RF.SetDigitizer(p4+p6, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p4+p6));
    VERBOSE(RF.ReadPower(p4+p6, readPower2, simPower2));
    
    // dual
    VERBOSE(RF.DefineSetup("basicUserMsrBasePinsDual", p3+p4+p5+p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrBasePinsDual"));
	VERBOSE(RF.SelectSetup("basicUserMsrBasePinsDual"));

	VERBOSE(RF.SetMeasureUser(p3+p4+p5+p6, RF_SCALAR, 0.0, 5e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6, RF_PERFORMANCE_HIGH_LINEARITY));
	VERBOSE(RF.SetDigitizer(p3+p4+p5+p6, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p3+p4+p5+p6));
    VERBOSE(RF.ReadPower(p3+p4+p5+p6, readPower4, simPower4)); 

    /////////////////////////////////////////////////
    // base pins and PORTMUX pins at same time
	VERBOSE(RF.DefineSetup("basicUserMsrMixedPins", p33+p39+p3+p5, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrMixedPins"));
	VERBOSE(RF.SelectSetup("basicUserMsrMixedPins"));

	VERBOSE(RF.SetMeasureUser(p33+p39+p3+p5, RF_SCALAR, 0.0, 2e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6, RF_PERFORMANCE_HIGH_SNR));
	VERBOSE(RF.SetDigitizer(p33+p39+p3+p5, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 8, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p39+p3+p5));
    VERBOSE(RF.ReadTimeDomain(p33+p39+p3+p5, RF_DATA_RAW, domainPower4, simDomainPower4));
    
    // even
    VERBOSE(RF.DefineSetup("basicUserMsrMixedPinsEven", p34+p40+p4+p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrMixedPinsEven"));
	VERBOSE(RF.SelectSetup("basicUserMsrMixedPinsEven"));

	VERBOSE(RF.SetMeasureUser(p34+p40+p4+p6, RF_SCALAR, 0.0, 2e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6, RF_PERFORMANCE_HIGH_SNR));
	VERBOSE(RF.SetDigitizer(p34+p40+p4+p6, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 8, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p34+p40+p4+p6));
    VERBOSE(RF.ReadTimeDomain(p34+p40+p4+p6, RF_DATA_RAW, domainPower4, simDomainPower4));
    
    // dual
    VERBOSE(RF.DefineSetup("basicUserMsrMixedPinsDual", p33+p39+p3+p5+p34+p40+p4+p6, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicUserMsrMixedPinsDual"));
	VERBOSE(RF.SelectSetup("basicUserMsrMixedPinsDual"));

	VERBOSE(RF.SetMeasureUser(p33+p39+p3+p5+p34+p40+p4+p6, RF_SCALAR, 0.0, 2e9, 1e3, RF_FILTER_LOW_PASS, 1000e6, 400e6, RF_PERFORMANCE_HIGH_SNR));
	VERBOSE(RF.SetDigitizer(p33+p39+p3+p5+p34+p40+p4+p6, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 8, false));
	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p39+p3+p5+p34+p40+p4+p6));
    VERBOSE(RF.ReadTimeDomain(p33+p39+p3+p5+p34+p40+p4+p6, RF_DATA_RAW, domainPower8, simDomainPower8));

	//Delete Setups 
    RF.DeleteSetup("basicUserMsr");
    RF.DeleteSetup("basicUserMsrEven");
    RF.DeleteSetup("basicUserMsrDual");
    RF.DeleteSetup("basicUserMsrAllSections");
    RF.DeleteSetup("basicUserMsrAllSectionsEven");
    RF.DeleteSetup("basicUserMsrAllSectionsDual");
    RF.DeleteSetup("srcUserMsrSamePins");
    RF.DeleteSetup("srcUserMsrSamePinsEven");
    RF.DeleteSetup("srcUserMsrSamePinsDual");
    RF.DeleteSetup("basicUserMsrBasePins");
    RF.DeleteSetup("basicUserMsrBasePinsEven");
    RF.DeleteSetup("basicUserMsrBasePinsDual");
    RF.DeleteSetup("basicUserMsrMixedPins");
    RF.DeleteSetup("basicUserMsrMixedPinsEven");
    RF.DeleteSetup("basicUserMsrMixedPinsDual");
}


TEST (SetMeasureUser_Negative)
{
    printf("##### SetMeasureUser Negative #####################################\n");

    // just a few basic calls to make sure the base driver is still catching errors- 
    // only base system validate is being used, no need to revalidate entire base system here

    PinML myPins = p33+p44+p45+p8;
	VERBOSE(RF.DefineSetup("basicMsr", myPins, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("basicMsr"));
	VERBOSE(RF.SelectSetup("basicMsr"));
	
	///// SetMeasureUser ////

	//invalid Mode
	NEGATIVE(RF.SetMeasureUser(myPins, RF_LOOPBACK, 0.0, 3e9, 1e3, RF_FILTER_LOW_PASS, 1000e6));

	//invalid frequency
	NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 1e3, 1e3,  RF_FILTER_LOW_PASS, 1000e6));
	NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 30e9, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	
	//invalid level
    NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, -200.0, 1e9, 1e3,  RF_FILTER_LOW_PASS, 1000e6));
    NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 30.0, 30e9, 1e3, RF_FILTER_LOW_PASS, 1000e6));
	
	//invalid LO offset
	NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 3e9, -4.1e9,  RF_FILTER_LOW_PASS, 1000e6));
    NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 3e9, 4.1e9, RF_FILTER_LOW_PASS, 1000e6));
	
	//invalid Filter Freq
	NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 3e9, 1e3,  RF_FILTER_NONE, -1000e6));
	
	//incomplete filter frequency/filter type pair
    NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 1e9, 1e3,(RFFilterTypeS)UTL_VOID, 1000e6));
	
	//invalid filter frequency/filter type combination
    NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 1e9, 1e3,  RF_FILTER_HIGH_PASS, 100e6));
	
	//invalid diplexer frequency
	NEGATIVE(RF.SetMeasureUser(myPins, RF_SCALAR, 0.0, 1e9, 1e3,  RF_FILTER_LOW_PASS, 1000e6, -1e3));
	
    ///// SetDigitizer ////

    //invalid sample rate
    NEGATIVE(RF.SetDigitizer(myPins, 1e3, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
    NEGATIVE(RF.SetDigitizer(myPins, 4.5e9, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));

	//invalid converter rate + decRatio
	NEGATIVE(RF.SetDigitizer(myPins, 4.4e9, 1e9, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	NEGATIVE(RF.SetDigitizer(myPins, 1e3, 64, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));

    //invalid samples
	NEGATIVE(RF.SetDigitizer(myPins, 20e6, -128,  10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	NEGATIVE(RF.SetDigitizer(myPins, 20e6,    0,  10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));
	NEGATIVE(RF.SetDigitizer(myPins, 20e6, 2.2e9, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 1, false));

    //invalid averages
    NEGATIVE(RF.SetDigitizer(myPins, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 0, RF_AVERAGE_POWER, 1, false));
    NEGATIVE(RF.SetDigitizer(myPins, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 70000, RF_AVERAGE_POWER, 1, false));

	//invalid loops
	NEGATIVE(RF.SetDigitizer(myPins, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 0, false));
    NEGATIVE(RF.SetDigitizer(myPins, 20e6, 8192, 10e3, RF_HIGH_PRECISION, 3, RF_AVERAGE_POWER, 17e6, false));

    RF.DeleteSetup("basicMsr");
}

TEST (SetAttenUser)
{
    printf("##### SetAttenUser  ###############################################\n");

    ////////////////////////////////////////////
    // Source
    FloatS maxLevel = 0.0;
    RF.DefineSetup("srcUserAtten1", p33 + p34, RF_SOURCE_CW);
	RF.ResolveSetup("srcUserAtten1");

	RF.DefineSetup("srcUserAtten2", p33 + p34, RF_SOURCE_CW);
	RF.ResolveSetup("srcUserAtten2");

	// 2 setups, select first
	RF.SelectSetup("srcUserAtten1");

    RF.SetAttenUser(p33, 1.5);
    RF.SetAttenUser(p34, 3.5);

	VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));   
    VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel));

	VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR));   
    VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_SNR, maxLevel));

    // Check that values are correctly cached (using PinM)
    VERBOSE_CHECK(checkEqual(p33[0], 1.5, RF.GetAttenUser(p33[0])));
    VERBOSE_CHECK(checkEqual(p34[0], 3.5, RF.GetAttenUser(p34[0])));

    // Now switch to other Setup, call SetSource and confirm cache has been wiped
    RF.SelectSetup("srcUserAtten2");
    VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY)); 

    VERBOSE_CHECK(checkEqual(p33[0], 0.0, RF.GetAttenUser(p33[0])));
    VERBOSE_CHECK(checkEqual(p34[0], 0.0, RF.GetAttenUser(p34[0])));

    RF.DeleteSetup("srcUserAtten1");
    RF.DeleteSetup("srcUserAtten2");

    ////////////////////////////////////////////
    //Measure + Source same Setup
    FloatM1D readPower, simPower;
    VERBOSE(RF.DefineSetup("srcMsrUserAtten1", p33 + p34, RF_SOURCE_CW));
    VERBOSE(RF.DefineSetup("srcMsrUserAtten1", p33 + p34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcMsrUserAtten1"));

    VERBOSE(RF.DefineSetup("srcMsrUserAtten2", p33 + p34, RF_SOURCE_CW));
    VERBOSE(RF.DefineSetup("srcMsrUserAtten2", p33 + p34, RF_MEASURE));
    VERBOSE(RF.ResolveSetup("srcMsrUserAtten2"));

	VERBOSE(RF.SelectSetup("srcMsrUserAtten1"));

    RF.SetAttenUser(p33, 5.0);
    RF.SetAttenUser(p34, 2.5);

    VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));   
	VERBOSE(RF.SetMeasure(p33 + p34, RF_INCIDENT, 0.0, 2.4e9, 10e3, 3, RF_AVERAGE_POWER));

	// Check that values are correctly cached (using PinM)
    VERBOSE_CHECK(checkEqual(p33[0], 5.0, RF.GetAttenUser(p33[0])));
    VERBOSE_CHECK(checkEqual(p34[0], 2.5, RF.GetAttenUser(p34[0])));

	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p34));
	VERBOSE(RF.ReadPower(p33, readPower, simPower));

	// Now switch to other Setup, call SetMeasure and confirm cache has been wiped
	RF.SelectSetup("srcMsrUserAtten2");

	VERBOSE(RF.SetSource(p33 + p34, -1.2, 1.25e9, RF_PERFORMANCE_HIGH_LINEARITY));   
    VERBOSE(RF.SetMeasure(p33 + p34, RF_INCIDENT, 0.0, 2e9, 10e3, 3, RF_AVERAGE_POWER));

    // Check that values are correctly cached (using PinM)
    VERBOSE_CHECK(checkEqual(p33[0], 0.0, RF.GetAttenUser(p33[0])));
    VERBOSE_CHECK(checkEqual(p34[0], 0.0, RF.GetAttenUser(p34[0])));

	VERBOSE(RF.Prepare());
	VERBOSE(RF.StartMeasure(p33+p34));
	VERBOSE(RF.ReadPower(p33, readPower, simPower));

	RF.DeleteSetup("srcMsrUserAtten1");
    RF.DeleteSetup("srcMsrUserAtten2");
}

TEST (SetAttenUser_Negative)
{
    printf("##### SetAttenUser Negative #######################################\n");

    RF.DefineSetup("srcUserAttenError", p33 + p4, RF_SOURCE_CW);
	RF.ResolveSetup("srcUserAttenError");
	RF.SelectSetup("srcUserAttenError");

	//boundary check errors
	RF.SetAttenUser(p33, -.001);
	RF.SetAttenUser(p34, 31.51);

    //trying to use SetAttenUser on overlayed base pin (Slot230.RF_3)
	RF.SetAttenUser(p4, 1.0);

	RF.DefineSetup("srcBaseRFUserAtten", p1_RD, RF_SOURCE_CW);
	RF.ResolveSetup("srcBaseRFUserAtten");
	RF.SelectSetup("srcBaseRFUserAtten");

	//trying to use SetAttenUser on a base Slot 228 pin
	RF.SetAttenUser(p1_RD, 1.0);

    RF.DeleteSetup("srcUserAttenError");
    RF.DeleteSetup("srcBaseRFUserAtten");
}

TEST (ModDemod_Usage)
{
    printf("##### ModDemod Usage ##############################################\n");

    // set to 4site adapterboard for these tests
    Adapterboard adapterBoard("my_lb_4site");
    if (adapterBoard.Valid()) {
        BaseSymbol *adapterBoardSymbol = TR_FindSymbol("my_lb_4site");
        if (adapterBoardSymbol != NULL) {
            EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
        }
    }
    
    PinM pinSameModSec = "portExpSameModSec";
    PinM pinDiffModSec = "portExpDiffModSec";
    
    ModDemodHw myHW1;
    ModDemodHw myHW2;
    
    ////////////////////////////////////////////////////////////
    ///    PortExp Split Mode     //////////////////////////////
 
    BoolS currentSplitHW1 = myHW1.GetSourceSplitMode();
    BoolS currentPORTEXPSplitHW1 = myHW1.GetSourcePortExpSplitMode();
    BoolS currentSplitHW2 = myHW2.GetSourceSplitMode();
    BoolS currentPORTEXPSplitHW2 = myHW2.GetSourcePortExpSplitMode();
    
    // default
    CHECK (currentSplitHW1 == false);
    CHECK (currentPORTEXPSplitHW1 == false);
    CHECK (currentSplitHW2 == false);
    CHECK (currentPORTEXPSplitHW2 == false);
    
    myHW1.SetSourceSplitMode(true, true);
    currentSplitHW1 = myHW1.GetSourceSplitMode();
    currentPORTEXPSplitHW1 = myHW1.GetSourcePortExpSplitMode();
    
    CHECK (currentSplitHW1 == true);
    CHECK (currentPORTEXPSplitHW1 == true);
    
    // check that value is independent from other modDemodHw obj
    currentSplitHW2 = myHW2.GetSourceSplitMode();
    currentPORTEXPSplitHW2 = myHW2.GetSourcePortExpSplitMode();
    CHECK (currentSplitHW2 == false);
    CHECK (currentPORTEXPSplitHW2 == false);
    
    //  Regular split only
    myHW1.SetSourceSplitMode(true, false);
    currentSplitHW1 = myHW1.GetSourceSplitMode();
    currentPORTEXPSplitHW1 = myHW1.GetSourcePortExpSplitMode();

    CHECK (currentSplitHW1 == true);
    CHECK (currentPORTEXPSplitHW1 == false);
    
    //  PORTEXP split only
    myHW2.SetSourceSplitMode(false, true);
    currentSplitHW2 = myHW2.GetSourceSplitMode();
    currentPORTEXPSplitHW2 = myHW2.GetSourcePortExpSplitMode();

    CHECK (currentSplitHW2 == false);
    CHECK (currentPORTEXPSplitHW2 == true);
    
    // check that with myHW2, same mod section ports (RF33, 41, 49, 57) can be sourced in same setup
    // (would error if PortExp split wasn't enabled)
    myHW2.SourceCw(pinSameModSec, 0.0, 3e9);
    
    
    myHW2.SetSourceSplitMode(true, false); // turn Gen Split back on for section below
    
    ////////////////////////////////////////////////////////////
    ///    PortExp User DSA     ////////////////////////////////
    

    FloatM attenHW1read = myHW1.GetAttenUser(pinSameModSec);
    FloatM attenHW2read = myHW2.GetAttenUser(pinSameModSec);
    
    // check default (that all 4 sites = 0.0
    CHECK (attenHW1read == 0.0);
    CHECK (attenHW2read == 0.0);
    
    // set values and check that they are independent for each modDemodHw obj
    // (driver will round values set to the nearest dB step)
    
    FloatM attenHW1write;
    attenHW1write[SITE_1] = 1.33;
    attenHW1write[SITE_2] = 1.35;
    attenHW1write[SITE_3] = 1.37;
    attenHW1write[SITE_4] = 1.39;
    
    FloatM attenHW2write;
    attenHW2write[SITE_1] = 2.33;
    attenHW2write[SITE_2] = 2.35;
    attenHW2write[SITE_3] = 2.37;
    attenHW2write[SITE_4] = 2.39;
    
    myHW1.SetAttenUser(pinDiffModSec, attenHW1write);
    myHW2.SetAttenUser(pinDiffModSec, attenHW2write);
    
    attenHW1read = myHW1.GetAttenUser(pinDiffModSec);
    attenHW2read = myHW2.GetAttenUser(pinDiffModSec);
    
    CHECK (attenHW1read[SITE_1] == 1.33);
    CHECK (attenHW1read[SITE_2] == 1.35);
    CHECK (attenHW1read[SITE_3] == 1.37);
    CHECK (attenHW1read[SITE_4] == 1.39);
    
    CHECK (attenHW2read[SITE_1] == 2.33);
    CHECK (attenHW2read[SITE_2] == 2.35);
    CHECK (attenHW2read[SITE_3] == 2.37);
    CHECK (attenHW2read[SITE_4] == 2.39);
    
    FloatM unisonUserAtten = RF.GetAttenUser(pinDiffModSec);
    
    // no source or measure called yet, so unison cache value should still be 0
    CHECK (unisonUserAtten == 0.0);
    
    
    // source CW and check that Unison User Atten got updated
    myHW1.SourceCw(pinDiffModSec,-10, 1e9);

    unisonUserAtten = RF.GetAttenUser(pinDiffModSec);
    CHECK (unisonUserAtten[SITE_1] == 1.33);
    CHECK (unisonUserAtten[SITE_2] == 1.35);
    CHECK (unisonUserAtten[SITE_3] == 1.37);
    CHECK (unisonUserAtten[SITE_4] == 1.39);
    
    //check that value got wiped out after SourceCw call
    attenHW1read = myHW1.GetAttenUser(pinDiffModSec);
    CHECK (attenHW1read == 0.0);
    
    myHW2.SourceCw(pinDiffModSec, 0, 1e9);
    
    unisonUserAtten = RF.GetAttenUser(pinDiffModSec);
    CHECK (unisonUserAtten[SITE_1] == 2.33);
    CHECK (unisonUserAtten[SITE_2] == 2.35);
    CHECK (unisonUserAtten[SITE_3] == 2.37);
    CHECK (unisonUserAtten[SITE_4] == 2.39);
    
    //check that value got wiped out after SourceCw call
    attenHW2read = myHW2.GetAttenUser(pinDiffModSec);
    CHECK (attenHW2read == 0.0);

    // Measure
    myHW1.SetAttenUser(pinDiffModSec, 1.0);
    myHW2.SetAttenUser(pinDiffModSec, 2.0);

    myHW1.MeasureSetup(pinDiffModSec, 0.0 , 1e9, -280e6, 147.93e6, (147.93e6 * 1e-3), 1, 900_MHz, 1_GHz, 280e6);
    unisonUserAtten = RF.GetAttenUser(pinDiffModSec);
    CHECK (unisonUserAtten == 1.0);
    
    myHW2.MeasureSetup(pinDiffModSec, 0.0 , 1e9, -280e6, 147.93e6, (147.93e6 * 1e-3), 1, 900_MHz, 1_GHz, 280e6);
    unisonUserAtten = RF.GetAttenUser(pinDiffModSec);
    CHECK (unisonUserAtten == 2.0);
    
    // check that brand new ModDemod has default values, and that myHW1 and 2 have been reset to 0 after use above
    ModDemodHw myHW3;
    FloatM attenHW3read = myHW3.GetAttenUser(pinDiffModSec);
    CHECK (attenHW3read == 0.0);
    
    attenHW1read = myHW1.GetAttenUser(pinDiffModSec);
    CHECK (attenHW1read == 0.0);

    attenHW2read = myHW2.GetAttenUser(pinDiffModSec);
    CHECK (attenHW2read == 0.0);


    //set back to default single site adapterboard
    Adapterboard adapterBoard2("my_lb");
    if (adapterBoard2.Valid()) {
        BaseSymbol *adapterBoardSymbol = TR_FindSymbol("my_lb");
        if (adapterBoardSymbol != NULL) {
            EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
        }
    }
}

/*#ifdef TEST_OverlayAndBasePinMLSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(OverlayAndBasePinMLSetup)
{
	printf("##### OverlayAndBasePinMLSetup ####################################################\n");

	PinML rfBase1("rfBase1");
	PinML rfBase3("rfBase5"); // FIXME Should be rfBase3.

	RF.DefineSetup("bsetup2", p1,      RF_SOURCE_CW);
	RF.DefineSetup("bsetup2", rfBase1, RF_SOURCE_CW); // rfBase1 should match (findPin == true) with p1 pin.
	RF.DefineSetup("bsetup2", p3,      RF_MEASURE);
	RF.DefineSetup("bsetup2", rfBase3, RF_MEASURE); // rfBase3 should match (findPin == true) with p3 pin.
	RF.ResolveSetup("bsetup2");
	RF.SelectSetup("bsetup2");

	displayCurrSetup();
}
#endif*/