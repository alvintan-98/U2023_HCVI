#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include <UTLErrorHandlerSA.hxx>
#include <vector>
#include <map>
#include "testerbus/manager/TesterBusIf.h"

#define TEST_PINS
#define TEST_DEFAULTS
#define  TEST_SOURCE_CW_DEFAULTS		
#define  TEST_SOURCE_MOD_DEFAULTS
#define  TEST_MEASURE_DEFAULTS		
//#define  TEST_OTHER_DEFAULTS
#define TEST_BasicSetup
#define TEST_OverlayAndBasePinMLSetup // SPR 177656
#define TEST_HmmMeasurePinMLSetup
#define TEST_OverlayMixedMeasPinMLSetup
#define TEST_SetMeasureUser
#define TEST_Constraints
#define TEST_SetDigitizer
#define TEST_SetMeasureHarmonic
#define TEST_SetMeasure
#define TEST_ReadTimeDomain
#define TEST_ReadFrequencyDomain
#define TEST_ReadPower
#define TEST_ReadPowerUser
#define TEST_StartMeasure
#define TEST_SetUserCal
#define TEST_EnvelopePower
#define TEST_SetMeasureLOFrequency
#define TEST_WaveformNotFound
#define TEST_Misc
#define TEST_Properties
//#define TEST_SETUPS
//#define TEST_SOURCE
//#define TEST_MEASURE
//#define TEST_ERRORS
//#define TEST_UP_CONVERSION
//#define TEST_DOWN_CONVERSION
//#define TEST_SAMPLING_MODE
//#define TEST_RF_USER_CAL

namespace {
        int hmmDebug() {
            static char * debugStr(::getenv("HMM_EUT_DEBUG"));
            int debug(0);
            if (debugStr != NULL)
                debug = std::atoi(debugStr);
            return debug;
        }
        void subTestHeader(std::string const &str, int level = 2) {
            if (hmmDebug() >= level) {
                static char const padding[] = "----";
                std::string pad(padding);
                for (int idx(2); idx < level; ++idx)
                    pad += padding;
                std::ostringstream stm;
                stm << "  " << pad << " " << str << " " << pad;
                std::cout << stm.str() << std::endl;
            }
        }

        bool isSim() {
            return LTXC::Core::TesterBusIf().isSimMode();
        }        

	PinML p1, p3, p5, p7;
	StringS1D S1D (const char* v1) { StringS1D v(1); v[0] = v1; return v; }
	StringS1D S1D (const char* v1, const char* v2) { StringS1D v(2); v[0] = v1; v[1] = v2; return v; }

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
                if (hmmDebug() <= 0)
                    return;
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

        static const unsigned short SETUP_MODE_SOURCE(0x9);
        static const unsigned short SETUP_MODE_MEASURE(0x82);
        static const unsigned short SETUP_MODE_MEAS_EXTENDED(0x282);
        int setupNum(-1);

        bool isWDSP(false); //So we can distinguish between RF32/DigHB and RedDragon/WDSP
}

#ifdef TEST_PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
	// display test
	printf("##### Pins ########################################################\n");

        // Check if configuration has WDSP or DigHB
        static int dig_slots[] = { 10, 11, 12, 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                                   77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };
        BoolS slot_valid;
        BoardInfoStruct bd; 
        for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
                bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);

                if (slot_valid == true && (bd.PartName == "WDSP" || bd.PartName == "WDSPDIG"))
                { 
                    isWDSP = true;
                    break;
                }
        }

        // create pins
        p1 = "hmm1";
        CHECK(p1.Valid());
        p3 = "hmm3";
        CHECK(p3.Valid());
        p5 = "hmm5";
        CHECK(p5.Valid());
        p7 = "hmm7";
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
                setupNum++;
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
        displayCurrSetup();

		RF.DeleteSetup("setup");
		//RF.DisableModulation(p1);*/
	#endif


	#ifdef TEST_SOURCE_MOD_DEFAULTS
		printf("----- Source Mod Defaults -----------------------------------------\n");
		
		//failing, not resolving AWG channels
		/*
		RF.DefineSetup("setup", p1, RF_SOURCE_MOD);
                setupNum++;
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
                setupNum++;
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
                if (isWDSP) {
		    CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p3));
                }
                else {
		    CHECK_EQUAL(RF_FILTER_BAND_PASS, RF.GetMeasureFilterType(p3));
                }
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
        displayCurrSetup();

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

    // full initialize 
    printf("----- RF Initialize Full -----------------------------------------\n");
    RF.Initialize(RF_INITIALIZE_FULL);

    PinML rfport9("rfport9");
    PinML rfport11("rfport11");
    utl_IPinML ipinsRF9(UTL_GetInternalPinML(rfport9));
    utl_IPinML ipinsRF11(UTL_GetInternalPinML(rfport11));
    utl_IPinMLIter i_pinRF9(ipinsRF9.Begin());
    utl_IPinMLIter i_pinRF11(ipinsRF11.Begin());

    // defaults
    printf("----- Defaults ----------------------------------------------------\n");
    CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == UTL_VOID);
    CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == UTL_VOID);
    CHECK(RF.GetSetups() == UTL_VOID);

    // add source setup
    printf("----- Add Source --------------------------------------------------\n");
    RF.DefineSetup("src", p1, RF_SOURCE_CW);
    setupNum++;
    RF.ResolveSetup("src");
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
    RF.DefineSetup("msr", p3, RF_MEASURE);
    setupNum++;
    RF.ResolveSetup("msr");
    CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "src");
    CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "msr");
    CHECK_EQUAL(setupNum - 1, RF.GetCurrentSetupID(RF_SETUP_SRC));
    CHECK_EQUAL(setupNum, RF.GetCurrentSetupID(RF_SETUP_MSR));

    CHECK(RF.GetSetups() == S1D("src", "msr"));
    CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
    CHECK(RF.GetSetupMode(p3) == RF_MEASURE);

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

    // DefineSetup without measure extended
    printf("----- Source CW - Measure  ------------------------------------------\n");
    RF.DefineSetup("bsetup", p1, RF_SOURCE_CW);
    RF.DefineSetup("bsetup", p3, RF_MEASURE);
    setupNum++;
    RF.ResolveSetup("bsetup");
    CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "bsetup");
    CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "bsetup");
    CHECK(RF.GetSetups() == S1D("bsetup"));
    CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
    CHECK(RF.GetSetupMode(p3) == RF_MEASURE);
    CHECK(RF.GetResourceMode(p1) == RF_DEFAULT_MODE);
    CHECK(RF.GetResourceMode(p3) == RF_DEFAULT_MODE);

    RF.SelectSetup("bsetup");
    CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "bsetup");
    CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "bsetup");

    displayCurrSetup();

    UTL_RF_SETUP_MANAGER *sMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
    for(UTL_RF_SETUP_PIN *pin(sMgr->FirstPin()); pin != 0; pin = sMgr->NextPin()) {
        utl_IPinML ipins(UTL_GetInternalPinML(pin->GetPins()));
        utl_IPinMLIter i_pin(ipins.Begin());
        utl_IPinML ipinsDig(UTL_GetInternalPinML(pin->GetDIGPins()));
        utl_IPinMLIter i_pinDig(ipinsDig.Begin());
        utl_IPinML ipinsHmm(UTL_GetInternalPinML(pin->GetOverlayPins()));
        utl_IPinMLIter i_pinHmm(ipinsHmm.Begin());

        if (pin->GetSetupMode() == SETUP_MODE_SOURCE) {
            CHECK_EQUAL(i_pinRF9->GetResource(), i_pin->GetResource()); // check base RF pin
            CHECK_EQUAL(p1, pin->GetOverlayPins()); // check overlay HMM pin
        }
        else if (pin->GetSetupMode() == SETUP_MODE_MEASURE) {
            CHECK_EQUAL(i_pinRF11->GetResource(), i_pin->GetResource()); // check base RF pin
            CHECK_EQUAL(p3, pin->GetOverlayPins()); // check overlay HMM pin for both RF32 and RedDragon
            CHECK_EQUAL(isWDSP ? 1162 : 1088, i_pinDig->GetResource()); // check WDSP or DIGHB pin (hard-coded from unison_config)
        }
    }
    RF.DeleteSetup("bsetup");
}
#endif

#ifdef TEST_HmmMeasurePinMLSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(HmmMeasurePinMLSetup)
{
    printf("##### HmmMeasurePinMLSetup ####################################################\n");
    // DefineSetup with measure extended

    PinML rfport11("rfport11");
    utl_IPinML ipinsRF(UTL_GetInternalPinML(rfport11));
    utl_IPinMLIter i_pinRF(ipinsRF.Begin());
    static std::map<int, int> hmmToDigHB = { {1124, 1090}, {1125, 1088}, {1126, 1089}, {1127, 1091} }; // may change if test config changes
    static std::map<int, int> hmmToWDSP = { {1170, 1163} }; // may change if test config changes

    RF.DefineSetup("bsetup3", p1, RF_SOURCE_CW);
    RF.DefineSetup("bsetup3", p3, RF_MEASURE_EXTENDED);
    setupNum++;
    RF.ResolveSetup("bsetup3");
    CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "bsetup3");
    CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "bsetup3");
    CHECK(RF.GetSetups() == S1D("bsetup3"));
    CHECK(RF.GetSetupMode(p1) == RF_SOURCE_CW);
    CHECK(RF.GetSetupMode(p3) == RF_MEASURE_EXTENDED);
    CHECK(RF.GetResourceMode(p1) == RF_DEFAULT_MODE);
    CHECK(RF.GetResourceMode(p3) == RF_DEFAULT_MODE);

    RF.SelectSetup("bsetup3");
    CHECK(RF.GetCurrentSetup(RF_SETUP_SRC) == "bsetup3");
    CHECK(RF.GetCurrentSetup(RF_SETUP_MSR) == "bsetup3");

    displayCurrSetup();

    RF.SetSource(p1, -10.0, 5.4e9);

    UTL_RF_SETUP_MANAGER *sMgr(UTL_RF_SETUP_MANAGER::GetRFSetupManager());
    for(UTL_RF_SETUP_PIN *pin(sMgr->FirstPin()); pin != 0; pin = sMgr->NextPin()) {
        utl_IPinML ipins(UTL_GetInternalPinML(pin->GetPins()));
        utl_IPinMLIter i_pin(ipins.Begin());
        utl_IPinML ipinsDig(UTL_GetInternalPinML(pin->GetDIGPins()));
        utl_IPinMLIter i_pinDig(ipinsDig.Begin());
        utl_IPinML ipinsHmm(UTL_GetInternalPinML(pin->GetOverlayPins()));
        utl_IPinMLIter i_pinHmm(ipinsHmm.Begin());

        if (pin->GetSetupMode() == SETUP_MODE_MEAS_EXTENDED) {
            CHECK_EQUAL(i_pinRF->GetResource(), i_pin->GetResource()); // check base RF pin
            CHECK_EQUAL(p3, pin->GetOverlayPins()); // check overlay HMM pin
            CHECK_EQUAL(isWDSP ? hmmToWDSP[i_pinHmm->GetResource()] : hmmToDigHB[i_pinHmm->GetResource()], i_pinDig->GetResource()); // check DIGHB pin or WDSP pin
        }
    }
    RF.DeleteSetup("bsetup3");
}
TEST(NegativeSetup)
{
    //Negative test for multiple HMMs using the same dig channel
    printf("##### NegativeSetup ####################################################\n");

    RF.DefineSetup("negativeSetup1", p3, RF_MEASURE_EXTENDED);
    RF.DefineSetup("negativeSetup1", p7, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("negativeSetup1");
    RF.DeleteSetup("negativeSetup1");

    RF.DefineSetup("negativeSetup2", p1, RF_MEASURE_EXTENDED);
    RF.DefineSetup("negativeSetup2", p5, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("negativeSetup2");
    RF.DeleteSetup("negativeSetup2");
}
#endif

#ifdef TEST_OverlayAndBasePinMLSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(OverlayAndBasePinMLSetup)
{
	printf("##### OverlayAndBasePinMLSetup ####################################################\n");

	PinML rfport9("rfport9");
	PinML rfport11("rfport13");

	RF.DefineSetup("bsetup2", p1,       RF_SOURCE_CW);
	RF.DefineSetup("bsetup2", rfport9,  RF_SOURCE_CW); // rfport9 should match (findPin == true) with p1 pin.
	RF.DefineSetup("bsetup2", p3,       RF_MEASURE);
	RF.DefineSetup("bsetup2", rfport11, RF_MEASURE); // rfport11 should match (findPin == true) with p3 pin.
        setupNum++;
	RF.ResolveSetup("bsetup2");
	RF.SelectSetup("bsetup2");

	displayCurrSetup();
        RF.DeleteSetup("bsetup2");
}
#endif
#ifdef TEST_OverlayMixedMeasPinMLSetup
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(OverlayMixedMeasPinMLSetup)
{
	printf("##### OverlayMixedMeasPinMLSetup ####################################################\n");

    PinML src2(p1+p5);
    PinML meas2(p3+p7);
    RF.DefineSetup("bsetup4", src2,     RF_SOURCE_CW);
    RF.DefineSetup("bsetup4", p3,       RF_MEASURE_EXTENDED); // Use HMM measure for this pin
    RF.DefineSetup("bsetup4", p7,       RF_MEASURE); // Use RFport measure for this pin
    setupNum++;
    RF.ResolveSetup("bsetup4"); // Error for mixed measure setup
    RF.SelectSetup("bsetup4");

    displayCurrSetup();

    RF.DeleteSetup("bsetup4");
}
#endif

#ifdef TEST_SetMeasureUser
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureUser
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureUser)
{
    printf("##### SetMeasureUser ####################################################\n");

    RF.DefineSetup("hmmSetup", p3, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("hmmSetup");
    RF.SelectSetup("hmmSetup");
    RF.SetMeasureUser(p3, RF_REFLECTED, -7.0, 6e9, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2);

    
    CHECK_EQUAL(50e6, RF.GetMeasureFilterFrequency(p3));
    CHECK_EQUAL(RF_FILTER_LOW_PASS, RF.GetMeasureFilterType(p3));
    CHECK_EQUAL(6e9, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(2, RF.GetMeasureHarmonic(p3));
    CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p3));
    CHECK_CLOSE((12.00111e9), RF.GetMeasureLOFrequency(p3), 1e3);
    CHECK_EQUAL(1.11e6, RF.GetMeasureLOOffset(p3));
    CHECK_EQUAL(-7.0, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p3));
    CHECK_EQUAL(0.25e6, RF.GetMeasureOccupiedBandwidth(p3));
    //CHECK_EQUAL(10e3, RF.GetMeasureResolutionBandwidth(p3));

    RF.DefineSetup("nonHmmSetup", p3, RF_MEASURE);
    RF.ResolveSetup("nonHmmSetup");
    RF.SelectSetup("nonHmmSetup");
    RF.SetMeasureUser(p3, RF_REFLECTED, -17.0, 500e6, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 3);

    CHECK_EQUAL(500e6, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(3, RF.GetMeasureHarmonic(p3));
    CHECK_EQUAL(1.11e6, RF.GetMeasureIFFrequency(p3));
    CHECK_EQUAL(-17.0, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p3));

    RF.SelectSetup("hmmSetup");
    CHECK_EQUAL(6e9, RF.GetMeasureFrequency(p3));
    RF.SelectSetup("nonHmmSetup");
    CHECK_EQUAL(500e6, RF.GetMeasureFrequency(p3));

    RF.DeleteSetup("hmmSetup");
    RF.DeleteSetup("nonHmmSetup");
}
#endif

#ifdef TEST_Constraints
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Constraints
// Negative test to make sure values outside of property constraints show error
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    typedef enum {NORMAL_MEASURE, MEAS_EXTENDED} MEASURE_TYPE;
}

struct ConstraintsStruct {
    double minFreq;
    double maxFreq;
    double nonScalarFreq;
    double minLOFreq;
    double maxLOFreq;
    double minLevelTone1; //UTL_PR_LEVEL_TONE_1
    double maxLevelTone1;
    double minFreqTone1; //UTL_PR_FREQUENCY_TONE_1
    double maxFreqTone1;
    double minFreqTone2; //UTL_PR_FREQUENCY_TONE_2
    double maxFreqTone2; 
    double minSrcLvlOffsetNonSplit; //UTL_PR_SOURCE_LEVEL_OFFSET nonSplit 
    double maxSrcLvlOffsetNonSplit;  
    double minSrcLvlOffsetSplit; //UTL_PR_SOURCE_LEVEL_OFFSET Split
    double maxSrcLvlOffsetSplit;
    double minMeasLvl;
    double maxMeasLvl;
    double minLOOffset; //UTL_PR_LO_OFFSET
    double maxLOOffset;
    double minOccupiedBandwidth; // UTL_PR_OCCUPIED_BANDWIDTH
    double maxOccupiedBandwidth;
    double minCarrier; //UTL_PR_CARRIER
    double maxCarrier;
    double loOffsetIncrement;
    double occupiedBandwidthInc;
    double carrierInc;
    double minLOOffForSetMeasLO;
    double maxLOOffForSetMeasLO; //UTL_PR_LO_OFFSET ranges for calling RF.SetMeasureLOFrequency;
    double loOffIncForSetMeasLO;
};

TEST(Constraints)
{
    std::map<MEASURE_TYPE, ConstraintsStruct> constraintsMapRF32; //Lookup table for RF32
    std::map<MEASURE_TYPE, ConstraintsStruct> constraintsMapRedDragon; //Lookup table for RedDragon

                                                //minFreq                    maxFreq                  nonScalarFreq                   minLOFreq                 maxLOFreq   
                                                //minLevelTone1              maxLevelTone1            minFreqTone1                    maxFreqTone1              minFreqTone2
                                                //maxFreqTone2               minSrcLvlOffsetNonSplit  maxSrcLvlOffsetNonSplit         minSrcLvlOffsetSplit      maxSrcLvlOffsetSplit     
                                                //minMeasLvl                 maxMeasLvl               minLOOffset                     maxLOOffset               minOccupiedBandwidth
                                                //maxOccupiedBandwidth       minCarrier               maxCarrier                      loOffsetIncrement         occupiedBandwidthInc
                                                //carrierInc                 minLOOffForSetMeasLO     maxLOOffForSetMeasLO            loOffIncForSetMeasLO
    constraintsMapRF32[NORMAL_MEASURE] =        { 10.0e6,                    8.0e9,                   7.0e9,                           10.0e6,                   8.0e9,      
                                                  -174.0,                     19.0,                   1.0e5,                            6.0e9,                   1.0e5,
                                                   6.0e9,                   -200.0,                   200.0,                            -12.0,                    12.0,             
                                                  -174.0,                     23.0,                -220.0e6,                          220.0e6,                     0.0,
                                                 200.0e6,                      0.0,                  2.20e8,                            1.0e6,                   1.0e6, 
                                                   1.0e7,                 -220.0e9,                 220.0e9,                            1.0e9,       
                                                };

    constraintsMapRF32[MEAS_EXTENDED] =         { 10.0e6,                   18.0e9,                   9.0e9,                          500.0e6,                  18.0e9,        
                                                  -174.0,                     19.0,                   1.0e5,                            6.0e9,                   1.0e5,
                                                   6.0e9,                   -200.0,                   200.0,                            -12.0,                    12.0,                
                                                  -174.0,                     23.0,                -220.0e6,                          220.0e6,                     0.0,
                                                 200.0e6,                      0.0,                  2.20e8,                            1.0e6,                   1.0e6,
                                                   1.0e7,                 -220.0e9,                 220.0e9,                            1.0e9
                                                };

                                                //minFreq                    maxFreq                  nonScalarFreq                   minLOFreq                maxLOFreq   
                                                //minLevelTone1              maxLevelTone1            minFreqTone1                    maxFreqTone1             minFreqTone2
                                                //maxFreqTone2               minSrcLvlOffsetNonSplit  maxSrcLvlOffsetNonSplit         minSrcLvlOffsetSplit     maxSrcLvlOffsetSplit     
                                                //minMeasLvl                 maxMeasLvl               minLOOffset                     maxLOOffset              minOccupiedBandwidth
                                                //maxOccupiedBandwidth       minCarrier               maxCarrier                      loOffsetIncrement        occupiedBandwidthInc
                                                //carrierInc                 minLOOffForSetMeasLO     maxLOOffForSetMeasLO            loOffIncForSetMeasLO
    constraintsMapRedDragon[NORMAL_MEASURE] =   { 10.0e6,                    10.6e9,                  7.0e9,                            4.0e8,                1.275e10,       
                                                  -174.0,                      19.0,                 10.0e6,                           10.6e9,                  10.0e6,       
                                                  10.6e9,                     -12.0,                   12.0,                             -6.0,                     6.0,               
                                                  -174.0,                      23.0,                 -4.0e9,                            4.0e9,                     0.0,
                                                   1.0e9,                    -4.0e9,                  4.0e9,                            1.0e9,                   1.0e9, 
                                                   1.0e9,                    -4.0e9,                  4.0e9,                            1.0e9,    
                                                };

    constraintsMapRedDragon[MEAS_EXTENDED] =    { 10.0e6,                    18.0e9,                  9.0e9,                          500.0e6,                  18.0e9,     
                                                  -174.0,                      19.0,                 10.0e6,                           10.6e9,                  10.0e6,
                                                  10.6e9,                     -12.0,                   12.0,                             -6.0,                     6.0,                  
                                                  -174.0,                      23.0,                 -4.0e9,                            4.0e9,                     0.0,
                                                   1.0e9,                    -4.0e9,                  4.0e9,                            1.0e9,                   1.0e9, 
                                                   1.0e9,                    -4.0e9,                  4.0e9,                            1.0e9,    
                                                };

    std::map<MEASURE_TYPE, ConstraintsStruct> currConstraintsMap;
    if (isWDSP) {
        currConstraintsMap = constraintsMapRedDragon;
    }
    else {
        currConstraintsMap = constraintsMapRF32;
    }
    
    const MEASURE_TYPE MEASURE_TYPES[] = {NORMAL_MEASURE, MEAS_EXTENDED};
    for (const auto &currMeasType : MEASURE_TYPES) {
        StringS setupName(currMeasType == MEAS_EXTENDED ? "setupConstraints_hmm" : "setupConstraints_nonHmm");
        StringS setupNameSourceSplit(currMeasType == MEAS_EXTENDED ? "setupSourceSplit_hmm" : "setupSourceSplit_nonHmm");

        if (currMeasType == MEAS_EXTENDED)
            printf("##### Outside of Constraints - HMM ####################################################\n");
        else
            // Use HMM pin but not measure extended - go to HMM driver but pass through Xfer property to RF32 or RedDragon
            printf("##### Outside of Constraints - non HMM ####################################################\n");
        RF.DefineSetup(setupName, p1, RF_SOURCE_2TONE);
        RF.DefineSetup(setupName, p3+p5, (currMeasType == MEAS_EXTENDED ? RF_MEASURE_EXTENDED : RF_MEASURE));
        RF.ResolveSetup(setupName);

        // Source validation checks
        printf("----- SetSource ----------------------------------------\n");

        // UTL_PR_LEVEL_TONE_1
        RF.SetSource(p1, currConstraintsMap[currMeasType].minLevelTone1-1, 1e9, -20, 2e9);
        RF.SetSource(p1, currConstraintsMap[currMeasType].maxLevelTone1+1, 1e9, -20, 2e9);
        // UTL_PR_FREQUENCY_TONE_1 
        RF.SetSource(p1, -20,  currConstraintsMap[currMeasType].minFreqTone1-1, -20, 1e9);
        RF.SetSource(p1, -20,  currConstraintsMap[currMeasType].maxFreqTone1+1, -20, 1e9);
        // UTL_PR_FREQUENCY_TONE_2 
        RF.SetSource(p1, -10, 2e9, -20, currConstraintsMap[currMeasType].minFreqTone2-1);
        RF.SetSource(p1, -10, 2e9, -20, currConstraintsMap[currMeasType].maxFreqTone2+1);
        // UTL_PR_SOURCE_LEVEL_OFFSET nonSplit 
        RF.SetSourceLevelOffset(p1, currConstraintsMap[currMeasType].minSrcLvlOffsetNonSplit-0.1);
        RF.SetSourceLevelOffset(p1, currConstraintsMap[currMeasType].maxSrcLvlOffsetNonSplit+.1);
        // UTL_PR_SOURCE_LEVEL_OFFSET Split 
        RF.DefineSetup(setupNameSourceSplit, p1, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup(setupNameSourceSplit);
        RF.SetSourceLevelOffset(p1, currConstraintsMap[currMeasType].minSrcLvlOffsetSplit-0.1);
        RF.SetSourceLevelOffset(p1, currConstraintsMap[currMeasType].maxSrcLvlOffsetSplit+0.1);

        // SetMeasureUser validation checks
        printf("----- SetMeasureUser ----------------------------------------\n");

        // Measure Mode 
        RF.SetMeasureUser(p3, (RF_MEASURE_MODE)100, -14, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6); //this check is the same for RF32/RedDragon
        // UTL_PR_MEASURE_LEVEL 
        RF.SetMeasureUser(p3, RF_SCALAR, currConstraintsMap[currMeasType].minMeasLvl-1, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
        RF.SetMeasureUser(p3, RF_SCALAR, currConstraintsMap[currMeasType].maxMeasLvl+1, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
        // UTL_PR_MEASURE_FREQUENCY 
        RF.SetMeasureUser(p3, RF_SCALAR, -14.0, currConstraintsMap[currMeasType].minFreq-1, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
        RF.SetMeasureUser(p3, RF_SCALAR, -14.0, currConstraintsMap[currMeasType].maxFreq+1, -1.2e6, RF_FILTER_LOW_PASS, 44e6, 19e6);
        // UTL_PR_MEASURE_FREQUENCY NonScalar 
        int const numPins((p3+p5).GetNumPins());
        FloatM1D levelScalar(numPins, -14.0), freqNonScalar(numPins, 8e9), offs(numPins, -1.2e6), freq2(numPins, 44e6), freq3(numPins, 19e6);
        freqNonScalar.SetValue(0, currConstraintsMap[currMeasType].nonScalarFreq);
        RF.SetMeasureUser(p3+p5, RF_SCALAR, levelScalar, freqNonScalar, offs, RF_FILTER_LOW_PASS, freq2, freq3);
        // UTL_PR_LO_OFFSET 
        RF.SetMeasureUser(p3, RF_SCALAR, -14.0, 1.33e9,  currConstraintsMap[currMeasType].minLOOffset-currConstraintsMap[currMeasType].loOffsetIncrement, RF_FILTER_LOW_PASS, 44e6, 19e6);
        RF.SetMeasureUser(p3, RF_SCALAR, -14.0, 1.33e9,  currConstraintsMap[currMeasType].maxLOOffset+currConstraintsMap[currMeasType].loOffsetIncrement, RF_FILTER_LOW_PASS, 44e6, 19e6);
        // Filter Type 
        RF.SetMeasureUser(p3, RF_SCALAR, -14.0, 1.33e9, -1.2e6, (RF_FILTER_TYPE)100, 44e6, 19e6);
        // UTL_PR_FILTER_FREQUENCY 
        RF.SetMeasureUser(p3, RF_SCALAR, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, -1, 19e6);
        // UTL_PR_DIPLEXER_FREQUENCY 
        RF.SetMeasureUser(p3, RF_SCALAR, -14.0, 1.33e9, -1.2e6, RF_FILTER_LOW_PASS, 44e6, -1);
        // UTL_PR_OCCUPIED_BANDWIDTH 
        RF.SetMeasureUser(p3, RF_SCALAR, -7.0, 8e9, 1.11e6, currConstraintsMap[currMeasType].minOccupiedBandwidth-1, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 1);
        RF.SetMeasureUser(p3, RF_SCALAR, -7.0, 8e9, 1.11e6, currConstraintsMap[currMeasType].maxOccupiedBandwidth+currConstraintsMap[currMeasType].occupiedBandwidthInc, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 1);

        // SetDigitizer validation checks
        printf("----- SetDigitizer ----------------------------------------\n");        
        unsigned int maxSamples;
        //RedDragon validates Sample Rate and Converter Rate/Decimation Ratio together rather than individual min/max ranges
        //These tests were taken from the RedDragon EUT
        if (isWDSP) {
            RF.SetDigitizer(p3,  100.0, 8192);
            RF.SetDigitizer(p3,  5.0e9, 8192);

            RF.SetDigitizer(p3, 1.3e4, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
            RF.SetDigitizer(p3,  4.4e9+1, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);

            RF.SetDigitizer(p3, 125e6-1, 1, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
            RF.SetDigitizer(p3, 400e6+1, 1, 8192, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
            
            maxSamples = 0x80000000; //WDSP max samples = 2G
        }
        else {
            // UTL_PR_SAMPLE_RATE
            RF.SetDigitizer(p3, 488281.24, 4096, 16);
            RF.SetDigitizer(p3, 4.5e9, 4096, 16);
            //UTL_PR_CONVERTER_RATE 
            RF.SetDigitizer(p3, 1.24e8, 128, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
            RF.SetDigitizer(p3, 4.01e8, 128, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
            // UTL_PR_DECIMATION_RATIO 
            RF.SetDigitizer(p3, 2e8, 0, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
            RF.SetDigitizer(p3, 2e8, 512, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);

            maxSamples = 0x4000000; //DigHB max samples = 64M
        }
        // UTL_PR_SAMPLES 
        RF.SetDigitizer(p3, 2e8, 16, 0, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
        RF.SetDigitizer(p3, 2e8, 16, maxSamples+1, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
        // UTL_PR_FILTER_TYPE 
        RF.SetDigitizer(p3, 2e8, 16, 4096, DSP_FILTER_BANDPASS, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
        // UTL_PR_FILTER_FREQUENCY 
        RF.SetDigitizer(p3, 2e8, 16, 4096, -1, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
        // UTL_PR_AVERAGES 
        RF.SetDigitizer(p3, 2e9, 4096, 0);
        RF.SetDigitizer(p3, 2e9, 4096, 65537);
        // UTL_PR_PRECISION 
        RF.SetDigitizer(p3, 2e8, 16, 4096, 100e6, (RFPrecisionS)100, 1, RF_AVERAGE_UTP, 1, false);
        // UTL_PR_LOOPS 
        RF.SetDigitizer(p3, 2e8, 16, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 0, false);
        RF.SetDigitizer(p3, 2e8, 16, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, (16*1024*1024)+1, false);
        // UTL_PR_CARRIER 
        RF.SetDigitizer(p3, 2e8, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, currConstraintsMap[currMeasType].minCarrier-(isWDSP ? currConstraintsMap[currMeasType].carrierInc : 1), RF_LO_FREQUENCY, 100e6, false);
        RF.SetDigitizer(p3, 2e8, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, currConstraintsMap[currMeasType].maxCarrier+currConstraintsMap[currMeasType].carrierInc, RF_LO_FREQUENCY, 100e6, false);
        // UTL_PR_FREQUENCY_TYPE 
        RF.SetDigitizer(p3, 2e8, 4096, 100e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, 100e6, RFFrequencyTypeS(100), 100e6, false);

        // SetMeasureHarmonic validation checks (SetMeasure goes to same property)
        printf("----- SetMeasureHarmonic ----------------------------------------\n");

        // UTL_PR_MEASURE_LEVEL 
        RF.SetMeasureHarmonic(p3, -175.0, 6.0e9, 3, 2000.0, 200, RF_REFLECTED);
        RF.SetMeasureHarmonic(p3,   24.0, 6.0e9, 3, 2000.0, 200, RF_REFLECTED);
        // UTL_PR_MEASURE_FREQUENCY 
        RF.SetMeasureHarmonic(p3, -120.0, currConstraintsMap[currMeasType].minFreq-1, 1, 2000.0, 200, RF_REFLECTED);
        RF.SetMeasureHarmonic(p3, -120.0, currConstraintsMap[currMeasType].maxFreq+1, 1, 2000.0, 200, RF_REFLECTED);
        if (currMeasType == MEAS_EXTENDED) {
            RF.SetMeasureHarmonic(p3, -120.0, 6.1e9, 3, 2000.0, 200, RF_REFLECTED);
            RF.SetMeasureHarmonic(p3, -120.0, 6.0e9, 0, 2000.0, 200, RF_REFLECTED);
        }
        // UTL_PR_RESOLUTION_BANDWIDTH 
        RF.SetMeasureHarmonic(p3, -120.0, 6.0e9, 3, -1.0, 200, RF_REFLECTED);
        RF.SetMeasureHarmonic(p3, -120.0, 6.0e9, 3, 100001, 200, RF_REFLECTED);
        // UTL_PR_AVERAGES 
        RF.SetMeasureHarmonic(p3, -120.0, 6.0e9, 3, 2000.0, 0, RF_REFLECTED);
        RF.SetMeasureHarmonic(p3, -120.0, 6.0e9, 3, 2000.0, 65537, RF_REFLECTED);
        // MEASURE_MODE 
        RF.SetMeasureHarmonic(p3, -120.0, 6.0e9, 3, 2000.0, 200, RF_SCALAR);

        printf("----- SetMeasureLOFrequency ----------------------------------------\n");
        // UTL_RF_PR_LO_FREQUENCY
        RF.SetMeasureLOFrequency(p3, currConstraintsMap[currMeasType].minLOFreq-1, 1.012e6);
        RF.SetMeasureLOFrequency(p3, currConstraintsMap[currMeasType].maxLOFreq+1, 1.012e6);
        // UTL_RF_PR_LO_OFFSET
        RF.SetMeasureLOFrequency(p3, 6.0e9, currConstraintsMap[currMeasType].minLOOffForSetMeasLO-currConstraintsMap[currMeasType].loOffIncForSetMeasLO);
        RF.SetMeasureLOFrequency(p3, 6.0e9,  currConstraintsMap[currMeasType].maxLOOffForSetMeasLO+currConstraintsMap[currMeasType].loOffIncForSetMeasLO);
        if (currMeasType == MEAS_EXTENDED) { // HMM checks for nonScalar values in SetMeasureLOFrequency
            // UTL_RF_PR_LO_FREQUENCY NonScalar
            FloatM1D LOfreqNonScalar(numPins, 8e9), offsetScalar(numPins, 1.012e6);
            LOfreqNonScalar.SetValue(0, currConstraintsMap[currMeasType].nonScalarFreq);
            RF.SetMeasureLOFrequency(p3+p5, LOfreqNonScalar, offsetScalar);
            // UTL_RF_PR_LO_OFFSET NonScalar
            FloatM1D offsetNonScalar(numPins, 2.024e6), freqScalar(numPins, 8e9);
            offsetNonScalar.SetValue(0, 3.6e9);
            RF.SetMeasureLOFrequency(p3+p5, freqScalar, offsetNonScalar);
        }

        RF.DeleteSetup(setupName);
        RF.DeleteSetup(setupNameSourceSplit);
    }
}
#endif

#ifdef TEST_SetDigitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetDigitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct SetDigitizerStruct {
    double sampleRate;
    int samples;
    double filterFreq;
    RFPrecisionS precision;
    int averages;
    RFAverageModeS averageMode;
    int loops;
    double carrier;
    RFFrequencyTypeS freqType;
    double frequency;
    double converterRate;
    int decimation;
};

TEST(SetDigitizer)
{
    printf("##### SetDigitizer ####################################################\n");

    std::vector<SetDigitizerStruct> tests = {
        // sampleRate  samples  filterFreq  precision          averages  averageMode       loops  carrier  freqType         freq   converter                  decimation
        {  4.096e6,    4096,    123e6,      RF_HIGH_PRECISION, 1,        RF_AVERAGE_UTP,   1,     200e6,   RF_IF_FREQUENCY, 145e6                                   },
        {  4.096e6,    4096,    123e6,      RF_HIGH_PRECISION, 1,        RF_AVERAGE_UTP,   1,     200e6,   RF_LO_FREQUENCY, 145e6                                   },
        {  4.096e6,    4096,    123e6,      RF_HIGH_PRECISION, 1,        RF_AVERAGE_POWER, 1,     200e6,   RF_IF_FREQUENCY, 145e6                                   },
        {  4.096e6,    4096,    123e6,      RF_LOW_PRECISION,  1,        RF_AVERAGE_UTP,   1,     200e6,   RF_IF_FREQUENCY, 145e6                                   },
        {  4.096e6,    4096,    123e6,      RF_HIGH_PRECISION, 1,        RF_AVERAGE_UTP,   80000, 200e6,   RF_IF_FREQUENCY, 145e6                                   },
        {  4.096e6,    4096,    123e6,      RF_HIGH_PRECISION, 1,        RF_AVERAGE_UTP,   80000, 200e6,   RF_IF_FREQUENCY, 145e6, (isWDSP ? 2097.15e6 : 2.34e8),  (isWDSP ? 512 : 1)  },
        {  4.096e6,    4096,    123e6,      RF_HIGH_PRECISION, 1,        RF_AVERAGE_UTP,   80000, 200e6,   RF_IF_FREQUENCY, 145e6, (isWDSP ? 1920e6 :   2.34e8),   (isWDSP ? 256 :16)  },
        {  4.096e6,    4096,    123e6,      RF_HIGH_PRECISION, 1,        RF_AVERAGE_UTP,   80000, 200e6,   RF_IF_FREQUENCY, 145e6, (isWDSP ? 2240e6 : 2.34e8),     (isWDSP ? 64 :256)  },
    };

    for (int ii(0); ii < tests.size(); ++ii) {
        std::ostringstream dbgPrint;
        dbgPrint << "Test " << ii;
        subTestHeader(dbgPrint.str(), 3);
        SetDigitizerStruct curTest(tests[ii]);
        RF.DefineSetup("setDigitizerSetup", p3, RF_MEASURE_EXTENDED);
        RF.ResolveSetup("setDigitizerSetup");
        RF.SelectSetup("setDigitizerSetup");
        if ((curTest.converterRate) && (curTest.decimation))
            RF.SetDigitizer(p3, curTest.converterRate, curTest.decimation, curTest.samples, curTest.filterFreq, curTest.precision, curTest.averages, curTest.averageMode, curTest.loops, false);
        else {
            //calling SetDigitizer twice to verify RedundantButAverages
            RF.SetDigitizer(p3, curTest.sampleRate, curTest.samples, curTest.filterFreq, curTest.precision, 2, curTest.averageMode, curTest.loops, curTest.carrier, curTest.freqType, curTest.frequency, false);
            RF.SetDigitizer(p3, curTest.sampleRate, curTest.samples, curTest.filterFreq, curTest.precision, curTest.averages, curTest.averageMode, curTest.loops, curTest.carrier, curTest.freqType, curTest.frequency, false);
        }
        CHECK_EQUAL(curTest.samples, RF.GetMeasureSamples(p3));
        //CHECK_EQUAL(curTest.filterFreq, RF.GetDigitizerFilterFrequency(p3)); // TODO: from DSP driver?
        CHECK_EQUAL(curTest.precision, RF.GetDigitizerPrecision(p3));
        CHECK_EQUAL(curTest.averages, RF.GetMeasureAverages(p3));
        CHECK_EQUAL(curTest.averageMode, RF.GetMeasureAverageMode(p3));
        CHECK_EQUAL(curTest.loops, RF.GetDigitizerLoops(p3));
        if ((curTest.converterRate && curTest.decimation)) {
            //CHECK_EQUAL(curTest.converterRate, RF.GetDigitizerConverterRate(p3));
            //CHECK_EQUAL(curTest.decimation, RF.GetDigitizerDecimationRatio(p3));
        }
        else {
            CHECK_EQUAL(curTest.sampleRate, RF.GetMeasureSampleRate(p3));
            CHECK_EQUAL(curTest.carrier, RF.GetDigitizerCarrier(p3));
            const double ifFreq((curTest.freqType == RF_IF_FREQUENCY) ? curTest.frequency : (curTest.carrier - curTest.frequency));
            const double loFreq((curTest.freqType == RF_LO_FREQUENCY) ? curTest.frequency : (curTest.carrier - curTest.frequency));
            CHECK_EQUAL(ifFreq, RF.GetDigitizerIFFrequency(p3));
            CHECK_EQUAL(loFreq, RF.GetDigitizerLOFrequency(p3));
        }

        RF.DefineSetup("setDigitizerSetup_nonHmm", p3, RF_MEASURE);
        RF.ResolveSetup("setDigitizerSetup_nonHmm");
        RF.SelectSetup("setDigitizerSetup_nonHmm");
        const int newSamples(curTest.samples-99);
        const int newLoops(curTest.loops+99);
        if ((curTest.converterRate) && (curTest.decimation))
            RF.SetDigitizer(p3, curTest.converterRate, curTest.decimation, newSamples, curTest.filterFreq, curTest.precision, curTest.averages, curTest.averageMode, newLoops, false);
        else
            RF.SetDigitizer(p3, curTest.sampleRate, newSamples, curTest.filterFreq, curTest.precision, curTest.averages, curTest.averageMode, newLoops, curTest.carrier, curTest.freqType, curTest.frequency, false);

        CHECK_EQUAL(newSamples, RF.GetMeasureSamples(p3));
        CHECK_EQUAL(newLoops, RF.GetDigitizerLoops(p3));

        RF.SelectSetup("setDigitizerSetup");
        CHECK_EQUAL(curTest.samples, RF.GetMeasureSamples(p3));
        CHECK_EQUAL(curTest.loops, RF.GetDigitizerLoops(p3));

        RF.SelectSetup("setDigitizerSetup_nonHmm");
        CHECK_EQUAL(newSamples, RF.GetMeasureSamples(p3));
        CHECK_EQUAL(newLoops, RF.GetDigitizerLoops(p3));

        RF.DeleteSetup("setDigitizerSetup");
        RF.DeleteSetup("setDigitizerSetup_nonHmm");
    }
}
#endif

#ifdef TEST_SetMeasureHarmonic
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureHarmonic
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureHarmonic)
{
    printf("##### SetMeasureHarmonic ####################################################\n");
    const double harmonicLevel(-174.0), frequency(6.0e9), resBand(2999.0), expResBand(6.144e6/2048);
    const unsigned harmonic(3), averages(65535);

    RF.DefineSetup("setMeasureHarmonicSetup", p3, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("setMeasureHarmonicSetup");
    RF.SelectSetup("setMeasureHarmonicSetup");
    RF.SetMeasureHarmonic(p3, harmonicLevel, frequency, harmonic, resBand, averages, RF_REFLECTED);

    CHECK_EQUAL(harmonicLevel, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(frequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(averages, RF.GetMeasureAverages(p3));
    CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p3));

    RF.DefineSetup("setMeasureHarmonicSetup_nonHmm", p3, RF_MEASURE);
    RF.ResolveSetup("setMeasureHarmonicSetup_nonHmm");
    RF.SelectSetup("setMeasureHarmonicSetup_nonHmm");
    const double newHarmonicLevel(-123.0), newFrequency(7.0e9), newResBand(99.0e3), expNewResBand(3.2e6/32);
    const unsigned newHarmonic(1), newAverages(2);
    RF.SetMeasureHarmonic(p3, newHarmonicLevel, newFrequency, newHarmonic, newResBand, newAverages, RF_REFLECTED);

    CHECK_EQUAL(newHarmonicLevel, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(newFrequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expNewResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(newAverages, RF.GetMeasureAverages(p3));
    CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p3));

    RF.SelectSetup("setMeasureHarmonicSetup");
    CHECK_EQUAL(harmonicLevel, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(frequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(averages, RF.GetMeasureAverages(p3));

    RF.SelectSetup("setMeasureHarmonicSetup_nonHmm");
    CHECK_EQUAL(newHarmonicLevel, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(newFrequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expNewResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(newAverages, RF.GetMeasureAverages(p3));

    RF.DeleteSetup("setMeasureHarmonicSetup");
    RF.DeleteSetup("setMeasureHarmonicSetup_nonHmm");
}
#endif

#ifdef TEST_SetMeasure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasure)
{
    printf("##### SetMeasure ####################################################\n");
    const double level(-174.0), frequency(10.0e9), resBand(2999.0), expResBand(6.144e6/2048);
    const unsigned averages(65535);

    RF.DefineSetup("setMeasureSetup", p3, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("setMeasureSetup");
    RF.SelectSetup("setMeasureSetup");
    RF.SetMeasure(p3, RF_REFLECTED, level, frequency, resBand, averages, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false, false);

    CHECK_EQUAL(level, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(frequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(averages, RF.GetMeasureAverages(p3));
    CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p3));
    CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p3));

    RF.DefineSetup("setMeasureSetup_nonHmm", p3, RF_MEASURE);
    RF.ResolveSetup("setMeasureSetup_nonHmm");
    RF.SelectSetup("setMeasureSetup_nonHmm");
    const double newLevel(-123.0), newFrequency(7.0e9), newResBand(99.0e3), expNewResBand(3.2e6/32);
    const unsigned newAverages(2);
    RF.SetMeasure(p3, RF_REFLECTED, newLevel, newFrequency, newResBand, newAverages, RF_AVERAGE_POWER, RF_SYNC_MODE_SYNCHRONOUS, false, false);

    CHECK_EQUAL(newLevel, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(newFrequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expNewResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(newAverages, RF.GetMeasureAverages(p3));
    CHECK_EQUAL(RF_REFLECTED, RF.GetMeasureMode(p3));
    CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p3));

    RF.SelectSetup("setMeasureSetup");
    CHECK_EQUAL(level, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(frequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(averages, RF.GetMeasureAverages(p3));
    CHECK_EQUAL(RF_AVERAGE_UTP, RF.GetMeasureAverageMode(p3));

    RF.SelectSetup("setMeasureSetup_nonHmm");
    CHECK_EQUAL(newLevel, RF.GetMeasureLevel(p3));
    CHECK_EQUAL(newFrequency, RF.GetMeasureFrequency(p3));
    CHECK_EQUAL(expNewResBand, RF.GetMeasureResolutionBandwidth(p3));
    CHECK_EQUAL(newAverages, RF.GetMeasureAverages(p3));
    CHECK_EQUAL(RF_AVERAGE_POWER, RF.GetMeasureAverageMode(p3));

    RF.DeleteSetup("setMeasureSetup");
    RF.DeleteSetup("setMeasureSetup_nonHmm");
}
#endif

#ifdef TEST_ReadTimeDomain
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadTimeDomain
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(ReadTimeDomain)
{
    printf("##### ReadTimeDomain ####################################################\n");
    PinML twoPins(p3+p5);
    int const dataSize(4096);
    RF.DefineSetup("readTDSetup", twoPins, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("readTDSetup");
    RF.SelectSetup("readTDSetup");
    RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, 6e9, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2);
    RF.SetDigitizer(twoPins, 4.096e6, dataSize, 16);
    RF.Prepare();
    displayCurrSetup();

    // single pin - still need to use PinML since PinM data gets cleared in generic driver
    FloatM2D dataM1D(1, dataSize, 1.234);
    RF.ReadTimeDomain(p3, RF_DATA_RAW, dataM1D, UTL_VOID);
    CHECK_EQUAL(1.234, dataM1D); // dighb driver simply passes the data back in simulation mode
    RF.ReadTimeDomain(p3, 2, 5, RF_DATA_RAW, dataM1D, UTL_VOID);
    CHECK_EQUAL(1.234, dataM1D);
    RF.ReadTimeDomain(p3, RF_DATA_CALIBRATED, dataM1D, UTL_VOID);
    CHECK_EQUAL(1.234, dataM1D);

    // Multi-pin
    FloatM2D dataM2D(twoPins.GetNumPins(), dataSize, 5.678);
    RF.ReadTimeDomain(twoPins, RF_DATA_RAW, dataM2D, UTL_VOID);
    CHECK_EQUAL(5.678, dataM2D);
    FloatM2D dataM2D_offsetCount(twoPins.GetNumPins(), 5, 3.45);
    RF.ReadTimeDomain(twoPins, 2, 5, RF_DATA_RAW, dataM2D_offsetCount, UTL_VOID);
    CHECK_EQUAL(3.45, dataM2D_offsetCount);

    // Define normal measure (not measure extended) setup and make sure ReadTimeDomain still works and goes to RF driver
    RF.DefineSetup("readTDSetup_nonHmm", twoPins, RF_MEASURE);
    RF.ResolveSetup("readTDSetup_nonHmm");
    RF.SelectSetup("readTDSetup_nonHmm");
    RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, 6e8, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2); //6e8 works for both RF32 and RedDragon
    RF.SetDigitizer(twoPins, 4.096e6, dataSize, 16);
    RF.Prepare();
    displayCurrSetup();

    FloatM2D dataM2D_nonHmm(twoPins.GetNumPins(), dataSize, 1.678);
    RF.ReadTimeDomain(twoPins, RF_DATA_RAW, dataM2D_nonHmm, UTL_VOID);
    CHECK_EQUAL(0, dataM2D_nonHmm);
    FloatM2D dataM2D_offsetCount_nonHmm(twoPins.GetNumPins(), 5, 1.45);
    RF.ReadTimeDomain(twoPins, 2, 5, RF_DATA_RAW, dataM2D_offsetCount_nonHmm, UTL_VOID);
    CHECK_EQUAL(0, dataM2D_offsetCount_nonHmm);

    RF.DeleteSetup("readTDSetup");
    RF.DeleteSetup("readTDSetup_nonHmm");
}
#endif

#ifdef TEST_ReadFrequencyDomain
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadFrequencyDomain
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct FrequencyDomainStruct {
    RFSyncModeS syncMode;
    int loops;
    RFAverageModeS averageMode;
    int averages;
};
TEST(ReadFrequencyDomain)
{
    printf("##### ReadFrequencyDomain ####################################################\n");
    PinML twoPins(p3+p5);
    PinM onePin(twoPins[0]);
    int const dataSize(4096);
    double const exp(0.0);

    subTestHeader("Measure Extended mode", 2);
    RF.DefineSetup("readFDSetup", twoPins, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("readFDSetup");
    RF.SelectSetup("readFDSetup");

    std::vector<FrequencyDomainStruct> tests = {{RF_SYNC_MODE_SYNCHRONOUS, 1, RF_AVERAGE_UTP, 1}, 
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 1, RF_AVERAGE_UTP, 1},
                                                {RF_SYNC_MODE_SYNCHRONOUS, 1, RF_AVERAGE_POWER, 1},
                                                {RF_SYNC_MODE_SYNCHRONOUS, 2, RF_AVERAGE_UTP, 1},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_UTP, 1},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_POWER, 1},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_POWER, 2},
                                               };
    for (auto test : tests) {
        RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, 6e9, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, test.syncMode, 2);
        if (isWDSP) {
            RF.SetDigitizer(twoPins, 1920e6, 256, dataSize, 123e6, RF_HIGH_PRECISION, test.averages, test.averageMode, test.loops, false);
        }
        else {
            RF.SetDigitizer(twoPins, 2.34e8, 1, dataSize, 123e6, RF_HIGH_PRECISION, test.averages, test.averageMode, test.loops, false);
        }
        RF.Prepare();
        displayCurrSetup();
        RF.StartMeasure(twoPins);

        // single pin
        subTestHeader("Single pin", 3);
        std::vector<RFFrequencyDomainModeS> domainModes = {RF_FFT, RF_POWER_FFT, RF_LOG_DBC, RF_LOG_DBM};
        std::vector<RFDataModeS> dataModes = {RF_DATA_RAW, RF_DATA_CALIBRATED};
        for (int ii(0); ii < domainModes.size(); ++ii) {
            for (int jj(0); jj < dataModes.size(); ++jj) {
                std::ostringstream dbgPrint;
                dbgPrint << "RFFrequencyDomainModeS = " << domainModes[ii] << ", RFDataModeS = " << dataModes[jj];
                subTestHeader(dbgPrint.str(), 4);
                FloatM1D dataM1D;
                RF.ReadFrequencyDomain(onePin, domainModes[ii], dataModes[jj], dataM1D, UTL_VOID);
                if (domainModes[ii] == RF_LOG_DBM)
                    CHECK_EQUAL(MATH.Log(exp * 10.0 + 1e-21) * 10.0, dataM1D);
                else
                    CHECK_EQUAL(exp, dataM1D);
                //TODO Test dataSize > fd_size
                //FloatM1D dataM1Dwithsize((dataSize/2)+1, 0.0);
                //RF.ReadFrequencyDomain(onePin, domainModes[ii], dataModes[jj], dataM1Dwithsize, UTL_VOID);
            }
        }

        // Multi-pin
        subTestHeader("Multi pin", 3);
        for (int ii(0); ii < domainModes.size(); ++ii) {
            for (int jj(0); jj < dataModes.size(); ++jj) {
                std::ostringstream dbgPrint;
                dbgPrint << "RFFrequencyDomainModeS = " << domainModes[ii] << ", RFDataModeS = " << dataModes[jj];
                subTestHeader(dbgPrint.str(), 4);
                FloatM2D dataM2D;
                RF.ReadFrequencyDomain(twoPins, domainModes[ii], dataModes[jj], dataM2D, UTL_VOID);
                if (domainModes[ii] == RF_LOG_DBM)
                    CHECK_EQUAL(MATH.Log(exp * 10.0 + 1e-21) * 10.0, dataM2D);
                else
                    CHECK_EQUAL(exp, dataM2D);
            }
        }
    }
    // Define normal measure (not measure extended) setup and make sure ReadFrequencyDomain still works and goes to RF driver
    subTestHeader("Normal Measure mode", 2);
    RF.DefineSetup("readFDSetup_nonHmm", twoPins, RF_MEASURE);
    RF.ResolveSetup("readFDSetup_nonHmm");
    RF.SelectSetup("readFDSetup_nonHmm");
    RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, 6e8, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2); //6e8 works with both RF32 and RedDragon
    RF.SetDigitizer(twoPins, 4.096e6, dataSize, 16);
    RF.Prepare();
    displayCurrSetup();

    FloatM2D dataM2D_nonHmm;
    RF.ReadFrequencyDomain(twoPins, RF_FFT, RF_DATA_RAW, dataM2D_nonHmm, UTL_VOID);
    CHECK_EQUAL(exp, dataM2D_nonHmm);

    RF.DeleteSetup("readFDSetup");
    RF.DeleteSetup("readFDSetup_nonHmm");
}
#endif

#ifdef TEST_ReadPower
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadPower
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ReadPowerStruct {
    RFSyncModeS syncMode;
    int loops;
    RFAverageModeS averageMode;
};
TEST(ReadPower)
{
    printf("##### ReadPower ####################################################\n");
    PinML twoPins(p3+p5);
    PinM onePin(p3[0]);
    int const dataSize(4096);
    RF.DefineSetup("readPowerSetup", twoPins, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("readPowerSetup");
    RF.SelectSetup("readPowerSetup");

    std::vector<ReadPowerStruct> tests = {{RF_SYNC_MODE_SYNCHRONOUS, 1, RF_AVERAGE_UTP}, 
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 1, RF_AVERAGE_UTP},
                                                {RF_SYNC_MODE_SYNCHRONOUS, 1, RF_AVERAGE_POWER},
                                                {RF_SYNC_MODE_SYNCHRONOUS, 2, RF_AVERAGE_UTP},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_UTP},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_POWER},
                                               };

    for (auto test:tests) {
        RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, 6e9, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, test.syncMode, 2);
        RF.SetDigitizer(twoPins, (isWDSP ? 2097.15e6 : 2e8),  (isWDSP ? 512 : 1), dataSize, 123e6, RF_HIGH_PRECISION, 1, test.averageMode, test.loops, 2e6, RF_LO_FREQUENCY, 100e6, false);
        RF.Prepare();
        displayCurrSetup();

        // Single pin
        FloatM data;
        RF.ReadPower(onePin, data, UTL_VOID);

        // Multi-pin
        FloatM1D dataM1D(twoPins.GetNumPins(), 5.678);
        RF.ReadPower(twoPins, dataM1D, UTL_VOID);
    }
    // Define normal measure (not measure extended) setup and make sure ReadPower still works and goes to RF driver
    RF.DefineSetup("readPowerSetup_nonHmm", twoPins, RF_MEASURE);
    RF.ResolveSetup("readPowerSetup_nonHmm");
    RF.SelectSetup("readPowerSetup_nonHmm");
    RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, (isWDSP ? 6e8 : 6e7), 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2);
    RF.SetDigitizer(twoPins, 4.096e6, dataSize, 16);
    RF.Prepare();
    displayCurrSetup();

    // Single pin
    FloatM data_nonHmm;
    RF.ReadPower(onePin, data_nonHmm, UTL_VOID);

    // Multi-pin
    FloatM1D dataM1D_nonHmm(twoPins.GetNumPins(), 5.678);
    RF.ReadPower(twoPins, dataM1D_nonHmm, UTL_VOID);

    RF.DeleteSetup("readPowerSetup");
    RF.DeleteSetup("readPowerSetup_nonHmm");
}
#endif

#ifdef TEST_ReadPowerUser
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ReadPowerUser
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ReadPowerUserStruct {
    RFSyncModeS syncMode;
    int loops;
    RFAverageModeS averageMode;
    int averages;
};
TEST(ReadPowerUser)
{
    printf("##### ReadPowerUser ####################################################\n");
    PinML twoPins(p3+p5);
    PinM onePin(p3[0]);
    int const dataSize(4096);
    RF.DefineSetup("readPowerUserSetup", twoPins, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("readPowerUserSetup");
    RF.SelectSetup("readPowerUserSetup");

    std::vector<ReadPowerUserStruct> tests = {{RF_SYNC_MODE_SYNCHRONOUS, 1, RF_AVERAGE_UTP, 1}, 
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 1, RF_AVERAGE_UTP, 1},
                                                {RF_SYNC_MODE_SYNCHRONOUS, 1, RF_AVERAGE_POWER, 1},
                                                {RF_SYNC_MODE_SYNCHRONOUS, 2, RF_AVERAGE_UTP, 1},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_UTP, 1},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_POWER, 1},
                                                {RF_SYNC_MODE_ASYNCHRONOUS, 2, RF_AVERAGE_UTP, 2}
                                               };

    for (auto test:tests) {
        RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, 6e9, 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, test.syncMode, 2);
        //RF.SetDigitizer(twoPins, 4.096e6, dataSize, 16);
        RF.SetDigitizer(twoPins, (isWDSP ? 2097.15e6 : 2e8), (isWDSP ? 512 : 1), dataSize, 123e6, RF_HIGH_PRECISION, test.averages, test.averageMode, test.loops, 2e6, RF_LO_FREQUENCY, 1.11e6, false);
        RF.Prepare();
        displayCurrSetup();

        // Single pin
        FloatM data;
        RF.ReadPowerUser(onePin, 1.11e6, 1e3, data, UTL_VOID);

        // Multi-pin
        FloatM1D dataM1D(twoPins.GetNumPins(), 5.678);
        RF.ReadPowerUser(twoPins, 1.11e6, 1e3, dataM1D, UTL_VOID);
    }

    // Define normal measure (not measure extended) setup and make sure ReadPowerUser still works and goes to RF driver
    RF.DefineSetup("readPowerUserSetup_nonHmm", twoPins, RF_MEASURE);
    RF.ResolveSetup("readPowerUserSetup_nonHmm");
    RF.SelectSetup("readPowerUserSetup_nonHmm");
    RF.SetMeasureUser(twoPins, RF_REFLECTED, -7.0, (isWDSP ? 6e8 : 6e7), 1.11e6, 0.25e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2);
    RF.SetDigitizer(twoPins, 4.096e6, dataSize, 16);
    RF.Prepare();
    displayCurrSetup();

    // Single pin
    FloatM data_nonHmm;
    RF.ReadPowerUser(onePin, 1.11e6, 1e3, data_nonHmm, UTL_VOID);

    // Multi-pin
    FloatM1D dataM1D_nonHmm(twoPins.GetNumPins(), 5.678);
    RF.ReadPowerUser(twoPins, 1.11e6, 1e3, dataM1D_nonHmm, UTL_VOID);

    RF.DeleteSetup("readPowerUserSetup");
    RF.DeleteSetup("readPowerUserSetup_nonHmm");
}
#endif

#ifdef TEST_StartMeasure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RealMeasure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(RealMeasure)
{
    printf("##### RealMeasure ####################################################\n");

    PinM srcPin(p1[0]);
    PinM msrPin(p3[0]);
    PinM msrPin5(p5[0]);
    PinML msrPins(msrPin+msrPin5);
    RF.DefineSetup("realMeasureSetup", srcPin, RF_SOURCE_CW);
    RF.DefineSetup("realMeasureSetup", msrPins, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("realMeasureSetup");
    RF.SelectSetup("realMeasureSetup");

    const double level(-10.0), freq(5.1e9), offset(1.101e6), filtFreq(50e6), diplFreq(8e9);
    const int harm(2);
    if ((RF.OpenAutoCalLoadBoard() == RF_AUTOCAL_OK) && !isSim()) {
        RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_EXTERNAL_SOURCE);
        RF.SetAutoCalLoadBoardExternalSourceOn();
        RF.SetAutoCalLoadBoardExternalSource(level, freq*harm);
        StringS serialNum(RF.GetAutoCalLoadBoardSerial());
        if (hmmDebug() > 0)
            std::cout << "Loadboard Serial Number: " << serialNum << std::endl;
    }

    // get loadboard calfactor
    FloatM1D calFacts;
    RF.ReadAutoCalLoadBoardFactors(msrPin, RF_AUTOCAL_EXTERNAL_SOURCE, FloatM(freq*harm), calFacts, UTL_VOID);
    const double target_td = level + (MATH.Log(FloatS(calFacts[SITE_1][2]*calFacts[SITE_1][2] + calFacts[SITE_1][3]*calFacts[SITE_1][3] + 1e-21)) * 10.0);

    std::vector<RFSyncModeS> syncModes = {RF_SYNC_MODE_SYNCHRONOUS, RF_SYNC_MODE_ASYNCHRONOUS};
    for (auto syncMode : syncModes) {
        RF.SetMeasureUser(msrPins, RF_REFLECTED, level, freq, offset, RF_FILTER_LOW_PASS, filtFreq, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, syncMode, harm);
        RF.SetDigitizer(msrPin, 4.096e8, 4096, 16, RF_AVERAGE_POWER);
        RF.SetDigitizer(msrPin5, 4.096e8, 4096, 16, RF_AVERAGE_UTP);
        RF.Prepare();
        RF.StartMeasure(msrPins);   
   
        BoolM timeout = RF.Wait(msrPin);
        CHECK_EQUAL(BoolM(false), timeout);
        if (!(timeout.AnyEqual(true))) {
            // check overrange
            BoolM overrange;
            RF.ReadDigitizerOverrangeFlag(msrPin, overrange, UTL_VOID);
            CHECK_EQUAL(BoolM(false), overrange);
            if (!overrange.AnyEqual(true)) {
                const double error(2.5);

                // read power
                FloatM powerData;
                RF.ReadPower(msrPin, powerData, UTL_VOID);
                if (hmmDebug() > 0)
                    std::cout << "Data from ReadPower: " << powerData << std::endl;

                // read time domain
                FloatM1D dataRaw, dataCal;
                FloatM1D simDataRaw(4096, 100.2), simDataCal(4096, 1.0);
                RF.ReadTimeDomain(msrPin, RF_DATA_RAW, dataRaw, simDataRaw);
                RF.ReadTimeDomain(msrPin, RF_DATA_CALIBRATED, dataCal, simDataCal);
                if (hmmDebug() > 0) {
                    std::cout << "Data from ReadTimeDomain (Raw): " << dataRaw << std::endl;
                    std::cout << "Data from ReadTimeDomain (Cal): " << dataCal << std::endl;
                }

                // get bin #
                const int bin(RF.GetMeasureBin(msrPin)[SITE_1]);

                // get calfactors
                FloatM readCalFacts; 
                RF.ReadCalFactorsRF(msrPin, readCalFacts);
                double rfCal = readCalFacts[SITE_1];
                double rfGain = RF.GetMeasureRFGain(msrPin)[SITE_1];
                double ifGain = RF.GetMeasureIFGain(msrPin)[SITE_1];
                CHECK_CLOSE(rfCal, -(rfGain + ifGain), 1e-3);
                if (hmmDebug() > 0)
                    std::cout << "rfCal = " << rfCal << ", rfGain = " << rfGain << ", ifGain = " << ifGain << std::endl;

                if (!isSim()) {
                    CHECK_CLOSE(target_td, powerData[SITE_1], error);

                    FloatS fftDataRaw = MATH.PowerFFT(dataRaw[SITE_1])[bin];
                    if (hmmDebug() > 0)
                        std::cout << "fftDataRaw: " << fftDataRaw << std::endl;
                    CHECK_CLOSE(target_td, MATH.Log(10.0 * fftDataRaw + 1e-21) * 10.0 - rfGain - ifGain, error);

                    FloatS fftDataCal = MATH.PowerFFT(dataCal[SITE_1])[bin];
                    CHECK_CLOSE(target_td, MATH.Log(10.0 * fftDataCal + 1e-21) * 10.0, error);
                }
            }
        }
    }
    RF.CloseAutoCalLoadBoard();
    RF.DeleteSetup("realMeasureSetup");

    //Call StartMeasure with RF_MEASURE
    RF.DefineSetup("RFMeasureSetup", msrPins, RF_MEASURE);
    RF.ResolveSetup("RFMeasureSetup");
    RF.SelectSetup("RFMeasureSetup");
    RF.StartMeasure(msrPins);
    RF.DeleteSetup("RFMeasureSetup");
}
#endif

#ifdef TEST_SetUserCal
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetUserCal
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetUserCal)
{
    printf("##### SetUserCal ###################################################\n");

    // This test has moved to /vobs/idrivers/common/unit_test/TestRFUserCal.cpp.
    // What we want to test here is that HMM can successfully use the object.

    system("cp RFCalSample.s2p RF_1.s2p");
    system("cp RFCalSample.s2p RF_3.s2p");
    system("cp RFCalSample.s2p RF_5.s2p");
    system("cp RFCalSample.s2p RF_7.s2p");
    system("chmod 666 RF_*.s2p");

    PinML su1_rfsrc(p1+p3);
    PinML su2_rfmsr(p5+p7);

    for (int i = 0; i < su1_rfsrc.GetNumPins(); i++) {
        RFUserCal cal(su1_rfsrc);
        cal.Load(".");
        RF.SetUserCal(cal);

        cal.turnOff();
        bool on = cal.isOn();
        CHECK(!on);

        cal.turnOn();
        on = cal.isOn();
        CHECK(on);

        RF.ClearUserCal();

        RFUserCal cal2(su2_rfmsr);
        cal2.Load(".");
        RF.SetUserCal(cal2);

        // Make simple measurement with user cal, ensure no errors
        RF.DefineSetup("userCalSetup", su2_rfmsr, RF_MEASURE_EXTENDED);
        RF.ResolveSetup("userCalSetup");
        RF.SelectSetup("userCalSetup");
        RF.SetMeasureUser(su2_rfmsr, RF_REFLECTED, -7.0, 6e9, 1.11e6, 100e6, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 2);
        RF.SetDigitizer(su2_rfmsr, 4.096e6, 1024, 16);
        RF.Prepare();
        FloatM1D dataM1D;
        RF.ReadPower(su2_rfmsr, dataM1D, UTL_VOID);
        RF.ReadPowerUser(su2_rfmsr, 1.11e6, 1e3, dataM1D, UTL_VOID);

        RF.ClearUserCal();
        RF.DeleteSetup("userCalSetup");
    }
}
#endif

#ifdef TEST_EnvelopePower
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EnvelopePower
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(EnvelopePower)
{
    printf("##### EnvelopePower ####################################################\n");
    const unsigned window(100), hold(0), ratio(1);
    PinML twoPins(p3+p5);
    PinM onePin(twoPins[0]);

    subTestHeader("Measure extended mode", 2);
    RF.DefineSetup("envelopePowerSetup", twoPins, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("envelopePowerSetup");
    RF.SelectSetup("envelopePowerSetup");
    RF.SetMeasureEnvelopePower(twoPins, window, hold, ratio);
    RF.Prepare();

    // PinM
    subTestHeader("Single pin", 3);
    FloatM data;
    RF.ReadEnvelopePower(onePin, data, UTL_VOID);
    CHECK_EQUAL(10.0 * MATH.Log(0.0 * 20.0 + 1e-21), data);

    // PinML
    subTestHeader("Multi pin", 3);
    FloatM1D dataM1D;
    RF.ReadEnvelopePower(twoPins, dataM1D, UTL_VOID);
    CHECK_EQUAL(10.0 * MATH.Log(0.0 * 20.0 + 1e-21), dataM1D);

    subTestHeader("Normal measure mode", 2);
    RF.DefineSetup("envelopePowerSetup_nonHmm", twoPins, RF_MEASURE);
    RF.ResolveSetup("envelopePowerSetup_nonHmm");
    RF.SelectSetup("envelopePowerSetup_nonHmm");
    RF.SetMeasureEnvelopePower(twoPins, window, hold, ratio);
    RF.Prepare();

    // PinM
    subTestHeader("Single pin", 3);
    FloatM dataNonHmm;
    RF.ReadEnvelopePower(onePin, dataNonHmm, UTL_VOID);
    CHECK_EQUAL(10.0 * MATH.Log(0.0 * 20.0 + 1e-21), dataNonHmm);

    // PinML
    subTestHeader("Multi pin", 3);
    FloatM1D dataM1DnonHmm;
    RF.ReadEnvelopePower(twoPins, dataM1DnonHmm, UTL_VOID);
    CHECK_EQUAL(10.0 * MATH.Log(0.0 * 20.0 + 1e-21), dataM1DnonHmm);

    RF.DeleteSetup("envelopePowerSetup");
    RF.DeleteSetup("envelopePowerSetup_nonHmm");
}
#endif

#ifdef TEST_SetMeasureLOFrequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SetMeasureLOFrequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(SetMeasureLOFrequency)
{
    printf("##### SetMeasureLOFrequency ####################################################\n");

    subTestHeader("Measure extended mode", 2);
    FloatS frequency(10.3e9), offset(1.012e6);
    RF.DefineSetup("measureLOFreqSetup", p3, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("measureLOFreqSetup");
    RF.SelectSetup("measureLOFreqSetup");
    RF.SetMeasureLOFrequency(p3, frequency, offset);
    CHECK_EQUAL(offset, RF.GetMeasureIFFrequency(p3));
    CHECK_EQUAL(offset, RF.GetMeasureLOOffset(p3));
    CHECK_EQUAL(frequency + offset, RF.GetMeasureLOFrequency(p3));

    subTestHeader("Normal Measure mode", 2);
    FloatS frequencyNew(7.4e9), offsetNew(3.012e6);
    RF.DefineSetup("measureLOFreqNonHmmSetup", p3, RF_MEASURE);
    RF.ResolveSetup("measureLOFreqNonHmmSetup");
    RF.SelectSetup("measureLOFreqNonHmmSetup");
    RF.SetMeasureLOFrequency(p3, frequencyNew, offsetNew);
    CHECK_EQUAL(offsetNew, RF.GetMeasureIFFrequency(p3));
    CHECK_EQUAL(offsetNew, RF.GetMeasureLOOffset(p3));
    CHECK_EQUAL(frequencyNew + offsetNew, RF.GetMeasureLOFrequency(p3));

    RF.SelectSetup("measureLOFreqSetup");
    CHECK_EQUAL(offset, RF.GetMeasureIFFrequency(p3));
    CHECK_EQUAL(offset, RF.GetMeasureLOOffset(p3));
    CHECK_EQUAL(frequency + offset, RF.GetMeasureLOFrequency(p3));

    RF.SelectSetup("measureLOFreqNonHmmSetup");
    CHECK_EQUAL(offsetNew, RF.GetMeasureIFFrequency(p3));
    CHECK_EQUAL(offsetNew, RF.GetMeasureLOOffset(p3));
    CHECK_EQUAL(frequencyNew + offsetNew, RF.GetMeasureLOFrequency(p3));

    RF.DeleteSetup("measureLOFreqSetup");
    RF.DeleteSetup("measureLOFreqNonHmmSetup");
}
#endif

#ifdef TEST_WaveformNotFound
TEST(WaveformNotFound)
{
    printf("##### WaveformNotFound ####################################################\n");
    PinM msrPin(p3[0]);
    RF.DefineSetup("negativeWaveformSetup", msrPin, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("negativeWaveformSetup");
    RF.SelectSetup("negativeWaveformSetup");

    const double level(-10.0), freq(5.1e9), offset(1.101e6), filtFreq(50e6);
    const int harm(2);

    RF.SetMeasureUser(msrPin, RF_REFLECTED, level, freq, offset, RF_FILTER_LOW_PASS, filtFreq, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);
    RF.Prepare();
    RF.StartMeasure(msrPin);   

    // read power
    FloatM powerData;
    RF.ReadPower(msrPin, powerData, UTL_VOID);
    if (hmmDebug() > 0)
        std::cout << "Data from ReadPower: " << powerData << std::endl;

    // read time domain
    FloatM1D dataRaw, dataFFT;
    RF.ReadTimeDomain(msrPin, RF_DATA_RAW, dataRaw, UTL_VOID);
    //read frequency domain
    RF.ReadFrequencyDomain(msrPin, RF_FFT, RF_DATA_RAW, dataFFT, UTL_VOID);

    RF.DeleteSetup("negativeWaveformSetup");

}
#endif

#ifdef TEST_Misc
TEST(Misc)
{
    printf("##### Misc ####################################################\n");
    PinM msrPin(p3[0]);
    RF.DefineSetup("miscSetup", msrPin, RF_MEASURE_EXTENDED);
    RF.ResolveSetup("miscSetup");
    RF.SelectSetup("miscSetup");

    const double level(-10.0), freq(5.1e9), offset(1.101e6), filtFreq(50e6);
    const int harm(2);
    FloatM result;

    RF.SetDigitizer(msrPin, 4.096e8, 4096, 16, RF_AVERAGE_POWER);
    RF.SetMeasureUser(msrPin, RF_REFLECTED, level, freq, offset, RF_FILTER_LOW_PASS, filtFreq, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);
    RF.Prepare();
    RF.StartMeasure(msrPin);
    RF.ReadCalFactorsIF(msrPin, freq, result);
    RF.Terminate(msrPin);

    RF.DefineSetup("miscSetupRF", msrPin, RF_MEASURE);
    RF.ResolveSetup("miscSetupRF");
    RF.SelectSetup("miscSetupRF"); 
    RF.Terminate(msrPin);

    RF.DeleteSetup("miscSetup");
    RF.DeleteSetup("miscSetupRF");
}
#endif

#ifdef TEST_Properties
TEST(Properties)
{
    UTL_DRIVER *base_driverRd = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("reddragon");
    if (base_driverRd){
        
        printf("##### Properties ####################################################\n");
    
        const StringS wave("dummy");
        const StringS wave2("dummy2");
        const StringS syncRef("Sync_SYS_to_RF");
        const StringS sequence("MySequence");
        const StringM label("MyLabels");
        const DSPMarkerS marker = DSP_MARKER_1;
        const RFModulationModeS mod = RF_MODULATION_I;
        const RFSamplingModeS sample = RF_SAMPLING_AUTO;
        const RFToneS tone = RF_TONE_1;
        const DSPTriggerTypeS trigger = DSP_TRIGGER_START;
        const DSPGainTypeS gain = DSP_DIGITAL_GAIN;
        const DSPTriggerEventS event = DSP_TRIGGER_RISING;
        const DSPQInversionS inversion = DSP_Q_NORMAL;
        const RFAlcModeM alc_mode = RF_ALC_AUTO;
        const FloatM decibels = 2;
        const FloatM rate = 1.50e6;
        const FloatM frequency = 1e3;
        const FloatM frequency2 = 2.4e7;
        const FloatM filter = 100e3;
        const FloatM phase = 0.0;
        const FloatM offset = -7;
        const FloatM gain_value = 0.85;
        const FloatM value = 7;
        const FloatM carrier = 2e5;
        const FloatM level_Threshold = -10;
        const FloatS filter_Param = 100e6;
        const FloatM level = -10;
        const FloatS start_Frequency = 100e7;
        const FloatS stop_Frequency = 150e7;
        const FloatS frequency_Step = 100e6;
        const FloatS res_Band = 10e3;
        const FloatS timeout = 0.5;
        const FloatS delay = 0.25;
        const UnsignedS averages = 3;
        const UnsignedS index = 7;
        const UnsignedM loops = 7;
        UnsignedM2D data;
        const RFVectorResultTypeS resultType = RF_VECTOR_CARTESIAN;
        FloatM1D data_awg(16);
        FloatM1D result;
        FloatM2D result2;
        FloatM2D noise(p1.GetNumPins(), 3);
        FloatM2D MsrSimData(p1.GetNumPins(), 3);
        const BoolS filter_Type = true;
        const UnsignedS ratio = 1;
        DSPSequenceSetupStruct sequenceSetting;
        sequenceSetting.WaveformName = wave;
        sequenceSetting.LoopCount = 2;
        UnsignedS2D  markerData(2, 2, 0);
        markerData[ 0 ][ 0 ] = 4;
        
        RF.DefineSetup("MySetup", p1, RF_SOURCE_MOD);
        RF.DefineSetup("MySetup", p3, RF_SOURCE_MOD);
        RF.DefineSetup("MySetup", p5, RF_MEASURE);
        RF.DefineSetup("MySetup", p7, RF_MEASURE);
        RF.ResolveSetup("MySetup");
        RF.SelectSetup("MySetup");
        
        RF.DefineWaveform(wave, p1, rate, filter, mod, tone);
        RF.DefineComplexWaveform(wave, p1, rate, frequency, mod, tone);
        RF.DefineSequence(sequence, p1, rate, frequency, mod, tone);
        RF.DefineSineWaveform(wave, p1, filter, frequency, phase, mod, tone);
        
        RF.SetSourceAlcMode(p1, alc_mode, tone);
        RF.SetSourceNoise(p1, frequency2);
        RF.SetSource(p1, level, 7e8);
        
        RF.SelectWaveform(wave, p1, mod, tone);
        RF.LoadWaveform(wave, data_awg, UTL_VOID, tone);
        
        RF.ConnectAWG(p1, mod, tone);
//        RF.ConnectTrigger(p1, trigger, syncRef); //invalid syncref name
        RF.Prepare();
        RF.StartAWG(p1, RF_MODULATION_I_Q, RF_TONE_BOTH);
        
        RF.LoadAWGMarkers(wave, p1, markerData, true, mod, tone);
        RF.EnableAWGMarker(p1, marker, mod, tone);

        RF.SetNoiseSource(p1, RF_NOISE_ON);
        RF.SetMeasureNoiseYFactor(p5, 2.4e9, p1, averages);
        RF.ReadNoise(p5, noise, MsrSimData);
    
        RF.AddSequenceWavelet(sequence, sequenceSetting, RF_MODULATION_I, RF_TONE_1);
        RF.EnableModulation(p1);
        RF.GetAWGCarrier(p1, mod, tone);
        RF.GetAWGCommonModeOffset(p1, mod, tone);
        RF.GetAWGConnectState(p1, mod, tone);
        RF.GetAWGConverterRate(p1, mod, tone);
        RF.GetAWGGain(p1, gain, mod, tone);
        RF.GetAWGInterpolationRatio(p1, mod, tone);
        RF.GetAWGMarkerState(p1, marker, mod, tone);
        RF.GetAWGQInversion(p1, mod, tone);
        RF.GetAWGUpconversionMode(p1, mod, tone);
        RF.GetDigitizerConverterRate(p5);
        RF.GetDigitizerDecimationRatio(p5);
        RF.GetDigitizerFilterFrequency(p5);
        RF.GetMeasureDiplexerFrequency(p1);
        RF.GetModulationState(p1);
        RF.GetNoiseSource(p1);
        RF.GetSequences(p1);
        RF.GetSequenceWaveletCount(sequence, mod, tone);
        RF.GetSequenceWaveletSettings(sequence, UnsignedS(0), mod, tone);
        RF.GetSourceAlcMode(p1, tone);
        RF.GetSourceLevel(p1);
        RF.GetSourceNoiseConnectState(p1);
        RF.GetSourceNoiseFrequency(p1);
        RF.GetSweptMeasureFrequencies();
        RF.GetTriggerDelay(p1);
        RF.GetWaveformFilterFrequency(wave, mod, tone);
        RF.GetWaveformFrequency(wave, mod, tone);
        RF.GetWaveformLoopCount(wave, mod, tone);
        RF.GetWaveformMaxVoltage(wave, mod, tone);
        RF.GetWaveformModulationMode(wave, tone);
        RF.GetWaveformPAPR(wave);
        RF.GetWaveformPhase(wave, mod, tone);
        RF.GetWaveforms(p1);
        RF.GetWaveformSampleRate(wave, mod, tone);
        RF.SetAWGCommonModeOffset(p1, 0, mod, tone);
        RF.SetAWGGain(p1, gain_value, gain, mod, tone);
        
//        RF.SetAWGSequencerJump(p1, "JumpToHere", RF_MODULATION_I_Q, RF_TONE_BOTH); //prepare sequence (not in rd)
        RF.SetAWGStaticDCOnStop(p1, 0, mod, tone);
        RF.SetAWGUpconversion(p1, carrier, inversion, mod, tone);
        RF.SetEnvelopeTriggerLevel(p1, level_Threshold, filter_Param, event, filter_Type);
        RF.SetInvalidMeasureValue(p1, value);
        RF.SetMeasureLevelOffset(p1, level);
        RF.SetMeasureNoiseTermination(p5, 2.4e9, p1, gain_value, averages);
        RF.SetTimeout(timeout);
        RF.SetTriggerDelay(p1, delay);
        RF.SetWaveformFilterFrequency(wave, frequency, mod, tone);
        RF.SetWaveformLoopCount(wave, loops, mod, tone);
        RF.SetWaveformPAPR(wave, decibels);
        RF.SetWaveformSampleRate(wave, rate, mod, tone);
        RF.StopAWG(p1, mod, tone);
        
        RF.DisableAWGMarker(p1, marker, mod, tone);
        RF.ClearAWGMarker(wave, p1, marker, mod, tone);
        RF.DisableModulation(p1);
        
        RF.DeleteSequence(sequence);
        RF.DeleteWaveform(wave);
        RF.DisconnectAWG(p1, mod, tone);
        RF.DisconnectTrigger(p1, trigger, mod, tone);
    
        RF.DeleteSetup("MySetup");
        {
        FloatS Level(-10);
        RF.DefineSetup("OnePortSwept", p1, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR);
        RF.ResolveSetup("OnePortSwept");
        RF.SelectSetup("OnePortSwept");
        IntS Averages(1);
                
        RF.SetMeasure1PortSwept(p1, level, start_Frequency, stop_Frequency, frequency_Step); //setup
        
        RF.Prepare();
        RF.StartMeasure(p1);
        RF.Wait(p1);
        
        FloatM1D portData;
        RF.Read1PortSwept(p1[0], RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, portData, UTL_VOID); //setup
        RF.DeleteSetup("OnePortSwept");
        }
        {
        FloatS Level2(-20);
        RF.DefineSetup("TwoPortSwept", p1, p3, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR);
        RF.ResolveSetup("TwoPortSwept");
        RF.SelectSetup("TwoPortSwept");
        
//        RF.SetMeasure2PortSwept(p1, p3, level, start_Frequency, stop_Frequency, frequency_Step); //setup

        RF.Prepare();
        RF.StartMeasure(p1);
        RF.Wait(p1+p3);
        
        FloatM1D portData;
//        RF.Read2PortSwept(p1[0], p3[0], RF_VECTOR_LOG_POLAR, RF_DATA_CALIBRATED, portData, UTL_VOID); //setup
        
        RF.DeleteSetup("TwoPortSwept");
        }
        {
        RF.DefineSetup("OnePortVector", p1, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR);
        RF.ResolveSetup("OnePortVector");
        RF.SelectSetup("OnePortVector");
        
        RF.SetMeasure1PortVector(p1, -10, 2.4e9, 10e3, 3);

        RF.Prepare();
        RF.StartMeasure(p1);
        RF.Wait(p1);
        
        RF.Read1PortVector(p1, RF_VECTOR_POLAR, result2, UTL_VOID);
    
        RF.DeleteSetup("OnePortVector");
        }
        {
        RF.DefineSetup("TwoPortVector", p1, p3, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR);
        RF.ResolveSetup("TwoPortVector");
        RF.SelectSetup("TwoPortVector");
        
//        RF.SetMeasure2PortVector(p1, p3, -10, 2.4e9, 10e3, 3); //setup
        
        RF.Prepare();
        RF.StartMeasure(p1);
        RF.Wait(p1+p3);
        
//        RF.Read2PortVector(p1, p3, RF_VECTOR_POLAR, result2, UTL_VOID); //setup
    
        RF.DeleteSetup("TwoPortVector");
        }
    }
}
#endif

