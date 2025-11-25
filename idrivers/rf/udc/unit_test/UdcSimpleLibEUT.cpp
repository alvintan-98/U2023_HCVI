#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include <UTLErrorHandlerSA.hxx>

#define TEST_PINS
#define TEST_DEFAULTS
#define  TEST_SOURCE_CW_DEFAULTS		
#define  TEST_MEASURE_DEFAULTS		
#define TEST_BasicSetup
#define TEST_OverlayAndBasePinMLSetup // SPR 177656
//#define TEST_SETUPS
//#define TEST_SOURCE
//#define TEST_MEASURE
//#define TEST_CONSTRAINTS
//#define TEST_ERRORS
//#define TEST_UP_CONVERSION
//#define TEST_DOWN_CONVERSION
//#define TEST_SAMPLING_MODE
//#define TEST_RF_USER_CAL

namespace {
	PinML p1, p3, p5, p7;

	void dispGens(const char *name, UTL_RF_SETUP_PIN *pin) {
		if (!pin) return;
		const char *sep=name;
		for (RF_PORT port = RF_PORT_1; port <= RF_PORT_32; ++port)
			for (RF_TONE tone = RF_TONE_1; tone <= RF_TONE_2; ++tone)
				if (pin->GetGenerator(port,tone) != RF_GENERATOR_NONE) {
					std::cout<<sep<<" ["<<port<<"."<<tone
							 <<"]="<<pin->GetGenerator(port,tone);
					sep = ",";
				}
		if (sep != name) std::cout<<std::endl; 
	}
	void dispPins(const char *name, const PinML &pins) {
		if (pins == UTL_VOID) return;
		if (pins.GetNumPins() <= 0) return;
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		std::cout<<name; 
		const char *sep=" ";
		for(utl_IPinMLIter i_pin(ipins.Begin()); !i_pin.End(); ++i_pin, sep=", ") 
			std::cout<<sep<<i_pin->GetResource()
					 <<"."<<i_pin->GetSite()
					 <<"."<<i_pin->GetBoardSlot()
					 <<"."<<i_pin->GetBoardChannel()
					 <<"="<<i_pin->GetTesterBusResourceItem().getRsrcNum()
					 <<":"<<i_pin->GetTesterBusResourceItem().getName();
		std::cout<<std::endl; 
	}
	void dispBoolM1D(const char *name, const PinML &pins, const BoolM1D &vals) {
		if (pins == UTL_VOID) return;
		if (pins.GetNumPins() <= 0) return;
		if (vals == UTL_VOID) return;
		utl_IPinML ipins(UTL_GetInternalPinML(pins));
		utl_IPinMLIter i_pin(ipins.Begin());
		utl_IRBoolM1DIter i_val(vals, i_pin);
		std::cout<<name; 
		const char *sep=" ";
		for(; !i_pin.End(); ++i_pin, sep=", ") 
			std::cout<<sep<<*i_val;
		std::cout<<std::endl; 
	}

	void displayCurrSetup() {
		UTL_RF_SETUP_MANAGER *sMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());

		std::cout<<" CurrentSetup: Id="<< sMgr->GetSetupID()
				 <<" TCnt=0x"<<std::hex<<sMgr->GetTransactionCounter()<<std::dec
				 <<" Src="<<sMgr->GetSetupName(RF_SETUP_SOURCE)
				 <<" Meas="<<sMgr->GetSetupName(RF_SETUP_MEASURE)
			// get HWAttr value.  <<" Meas="<<sMgr->GetSetupName(RF_SETUP_MEASURE)
				 <<std::endl;
		for(UTL_RF_SETUP_PIN *pin(sMgr->FirstPin()); pin != 0; pin = sMgr->NextPin()) {
			std::cout<<"  RFPin: Setup/RsrcMode="<<pin->GetSetupMode()
					 <<"/"<<pin->GetResourceMode()
					 <<" Src/MeasOpt="<<pin->GetResourceOption((RF_SETUP_MODE)RF_SETUP_SOURCE)
					 <<"/"<<pin->GetResourceOption((RF_SETUP_MODE)RF_SETUP_MEASURE)
					 <<" numPins="<<pin->GetNumPins()
					 <<" numGens="<<pin->GetGeneratorsNeeded()
					 <<" numAwgs="<<pin->GetAWGsNeeded()
					 <<" Resolved="<<pin->GetResolved()
					 <<std::endl;
			dispPins("   BasePins:",pin->GetPins());
			dispPins("   OvlyPins:",pin->GetOverlayPins());
			dispGens("   Gens:",pin);
			dispPins("   Awg[I][0]:",pin->GetAWGPins(RF_MODULATION_I,RF_TONE_1));
			dispPins("   Awg[Q][0]:",pin->GetAWGPins(RF_MODULATION_Q,RF_TONE_1));
			dispPins("   Awg[I][1]:",pin->GetAWGPins(RF_MODULATION_I,RF_TONE_2));
			dispPins("   Awg[Q][1]:",pin->GetAWGPins(RF_MODULATION_Q,RF_TONE_2));
			dispPins("   DIGs:",pin->GetDIGPins());
			dispBoolM1D("   Coax:",pin->GetDIGPins(),pin->GetDIGSystemCoax());
		}
	}
}

#ifdef TEST_PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
	// display test
	printf("##### Pins ########################################################\n");
	
	// create pins
	p1 = "udc1";
	CHECK(p1.Valid());
	p3 = "udc3";
	CHECK(p3.Valid());
	p5 = "udc5";
	CHECK(p5.Valid());
	p7 = "udc7";
	CHECK(p7.Valid());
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
		
		printf("----- Source CW Defaults ------------------------------------------\n");
		RF.DefineSetup("setup", p1, RF_SOURCE_CW);
		RF.ResolveSetup("setup");

		//CHECK(RF.GetAWGCarrier(p1, RF_MODULATION_I) == FloatS(0.0));
		//CHECK(RF.GetAWGCommonModeOffset(p1, RF_MODULATION_I) == FloatS(0.0));
		//CHECK(RF.GetAWGConnectState(p1, RF_MODULATION_I) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		//CHECK(RF.GetAWGGain(p1, DSP_ANALOG_GAIN, RF_MODULATION_I) == FloatS(1.0));
		//CHECK(RF.GetAWGGain(p1, DSP_DIGITAL_GAIN, RF_MODULATION_I) == FloatS(1.0));
		//CHECK(RF.GetAWGInterpolationRatio(p1, RF_MODULATION_I) == UnsignedS(1));
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_1, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_2, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetAWGMarkerState(p1, DSP_MARKER_ALL, RF_MODULATION_I) == BoolS(false));
		//CHECK(RF.GetAWGQInversion(p1, RF_MODULATION_I) == EnumS<DSP_Q_INVERSION>(DSP_Q_NORMAL));
		CHECK(RF.GetAWGSamplingMode(p1, RF_MODULATION_I) == EnumS<RF_SAMPLING_MODE>(RF_SAMPLING_AUTO));
		//CHECK(RF.GetAWGUpconversionMode(p1, RF_MODULATION_I) == BoolS(false));
		CHECK(RF.GetModulationState(p1) == BoolS(false));
		CHECK(RF.GetNoiseSource(p1) == EnumS<RF_NOISE_SOURCE>(RF_NOISE_OFF));
		CHECK(RF.GetSourceConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetSourceFrequency(p1) == FloatS(0.0));
		//CHECK(RF.GetSourceLevel(p1) == FloatS(0.0));
		CHECK(RF.GetSourceLevelOffset(p1) == FloatS(0.0));
		CHECK(RF.GetSourceNoiseConnectState(p1) == EnumS<CONNECT_STATE>(CONNECT_OFF));
		CHECK(RF.GetSourceNoiseFrequency(p1) == FloatS(0.0));

		RF.DeleteSetup("setup");
		//RF.DisableModulation(p1);*/
	#endif


	#ifdef TEST_SOURCE_MOD_DEFAULTS
		printf("----- Source Mod Defaults -----------------------------------------\n");
		
		//failing, not resolving AWG channels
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

	#ifdef TEST_MEASURE_DEFAULTS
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
	#endif
}
#endif
#ifdef TEST_BasicSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(BasicSetup)
{
	printf("##### BasicSetup ####################################################\n");

	PinML rfBase1("rfBase1");
	PinML rfBase3("rfBase5");

	printf("----- Source CW - Measure  ------------------------------------------\n");
	RF.DefineSetup("bsetup", p1,      RF_SOURCE_CW);
	RF.DefineSetup("bsetup", p3,      RF_MEASURE);
	RF.ResolveSetup("bsetup");
	RF.SelectSetup("bsetup");

	displayCurrSetup();
}
#endif
#ifdef TEST_OverlayAndBasePinMLSetup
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
#endif
