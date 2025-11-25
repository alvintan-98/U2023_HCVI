/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the prism dsp driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.
// HUT requires a tester with at least 1 PRISM board. HUT does not require a physical loadboard.

//#ifndef RUNTIMEDATA_HXX
//#include "RunTimeData.hxx"
//#endif
#include <iomanip>
#include "config/phx_prism/PRISMGlobals.h"
#include "cosmos/cap/area/CapArea.h" // to debug with cap area access
#include "support_lib/prism/prismUnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

// to debug with cap area access
//  Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
// or
//  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
//  cap->setS("Hw.PRISM.AWG.execCmd", "setup");

#define TEST_SYS
#define TEST_DEFAULTS
#define TEST_INITIALIZE
#define TEST_NOOP
#define TEST_INVALID_PROPERTIES
#define TEST_INVALID_PARAMETERS
#define TEST_CONSTRAINTS
#define TEST_CONNECT_NEGATIVE
#define TEST_CONNECT
#define TEST_DISCONNECT
#define TEST_CONNECT_LOOPBACK_SIMPLE
#define TEST_CONNECT_LOOPBACK_COMPLEX
#define TEST_SAMPLING_CLOCKS
#define TEST_RANGE_SIMPLE
#define TEST_RANGE_COMPLEX
#define TEST_RANGE_SEQUENCES
#define TEST_OFFSET_MODE
#define TEST_COMMON_MODE_OFFSET
#define TEST_TRIGGERS
#define TEST_IMPEDANCE
#define TEST_WAVEFORM
#define TEST_WAVEFORM_NEGATIVE
#define TEST_AWG_SEQUENCING
#define TEST_AWG_SEQUENCING_NEGATIVE
#define TEST_EXECUTION
#define TEST_DATA_SEQUENCER
#define TEST_MISC
#define TEST_AMPLITUDE_CORRECTION

using namespace LTXC::PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

namespace {

    int isDebug() {
        static int debug(0);
        static bool first(true);
        if (first) {
            first = false;
            char *tmp(getenv("PRISM_DEBUG"));
            if (tmp)
                debug = ('\0' == *tmp) ? 1 : strtol(tmp, 0, 10);
        }
        if (debug == 0) {
            return verboseLevel();
        }
        return debug;
    }
  
    void processEvent(UTL_DRIVER_EVENT event) {
        static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        drvMgr->GetDriver("awgprism")->ProcessEvent(event);
        drvMgr->GetDriver("digprism")->ProcessEvent(event);
    }
  
    int poly2(double x, double a0, double a1) {
        return (int) round(a0 + x / a1);
    }
  
    FloatM1D ComputePerPinPerSiteValue(const PinML Pins, const double pinWeight, const double siteWeight, const double minLimit, const double maxLimit)
    {
        // Compute the return PerPin, PerSite FloatM1D variant within minLimit and maxlimit with pinWeight and siteWeight
        FloatM1D Value(Pins.GetNumPins(), 0.0);
  
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        utl_IRWFloatM1DIter valueIter(Value, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            SITE siteNo  = ipItr->GetSite();
            int pinIndex = ipItr->GetPinIndex();
            double value = fmod((pinIndex * pinWeight) + (+siteNo * siteWeight), (maxLimit - minLimit));
            *valueIter = (minLimit + value);
        }
        if (isDebug()) std::cout << "ComputePerPinPerSiteValue()" << std::endl << "    Pins : " << Pins      << std::endl << "    Value: " << Value << std::endl;
        return Value;
    }
  
    FloatM1D ComputeExpectedVcmOffset(const PinML Pins, const FloatM1D PinsVcmOffset)
    {
        FloatM1D ExpectedVcmOffset(Pins.GetNumPins(), 0.0);
  
        std::map<int, double> lastChVcm;
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        utl_IRFloatM1DIter valueIter(PinsVcmOffset, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            int hwType       = ipItr->GetHardwareType();
            int boardSlot    = ipItr->GetBoardSlot();
            int boardChannel = ipItr->GetBoardChannel();
            int key = (((hwType & 0xFFFF) << 16) | ((boardSlot & 0xFF) << 8) | ((boardChannel & 0xFF) << 8));
            lastChVcm[key] = *valueIter;
        }
        // Compute the return ExpectedVcmOffset
        utl_IRWFloatM1DIter expValueIter(ExpectedVcmOffset, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            int hwType       = ipItr->GetHardwareType();
            int boardSlot    = ipItr->GetBoardSlot();
            int boardChannel = ipItr->GetBoardChannel();
            int key = (((hwType & 0xFFFF) << 16) | ((boardSlot & 0xFF) << 8) | ((boardChannel & 0xFF) << 8));
            *expValueIter = lastChVcm[key];
        }
        if (isDebug()) std::cout << "ComputeExpectedVcmOffset()" << std::endl << "    Pins             : " << Pins              << std::endl << "    PinsVcmOffset    : " << PinsVcmOffset     << std::endl << "    ExpectedVcmOffset: " << ExpectedVcmOffset << std::endl;
        return ExpectedVcmOffset;
    }
  
    UnsignedM1D ComputeExpectedSrcVcmDacRef1Values(const PinML Pins, const FloatM1D PinsVcmOffset, const FloatM1D PinsDutImp)
    {
        UnsignedM1D ExpectedSrcVcmDacRef1Values(Pins.GetNumPins(), 0);
  
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        utl_IRFloatM1DIter vcmOffsetItr(PinsVcmOffset, ipItr);
        utl_IRFloatM1DIter dutImpItr   (PinsDutImp,    ipItr);
        // Compute the return ExpectedVcmOffset
        utl_IRWUnsignedM1DIter expValueIter(ExpectedSrcVcmDacRef1Values, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            double vcmOffsetValue(*vcmOffsetItr);
            double dutImpValue(*dutImpItr);
            double expVcmOffsetValue = vcmOffsetValue;
            if (dutImpValue < 10.0e6) {
                expVcmOffsetValue *= (1 + 50.0 / dutImpValue);
            }
            unsigned int expVcmOffsetDacValue = poly2(expVcmOffsetValue, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL;
            *expValueIter = expVcmOffsetDacValue;
        }
        if (isDebug()) std::cout << "ComputeExpectedSrcVcmDacRef1Values()" << std::endl << "    Pins                : " << Pins                 << std::endl << "    PinsVcmOffset       : " << PinsVcmOffset        << std::endl << "    PinsDutImp          : " << PinsDutImp           << std::endl << "    ExpectedSrcVcmDacRef1Values: " << ExpectedSrcVcmDacRef1Values << std::endl;
        return ExpectedSrcVcmDacRef1Values;
    }
  
    UnsignedM1D ComputeExpectedSrcVosDacRefValues(const PinML Pins, const FloatM1D PinsVdcOffset, const FloatM1D PinsDutImp)
    {
        UnsignedM1D ExpectedSrcVosDacRefValues(Pins.GetNumPins(), 0);
  
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        utl_IRFloatM1DIter vdcOffsetItr(PinsVdcOffset, ipItr);
        utl_IRFloatM1DIter dutImpItr   (PinsDutImp,    ipItr);
        // Compute the return ExpectedVosOffset
        utl_IRWUnsignedM1DIter expValueIter(ExpectedSrcVosDacRefValues, ipItr);
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            double vdcOffsetValue(*vdcOffsetItr);
            double dutImpValue(*dutImpItr);
            double expVosOffsetValue = vdcOffsetValue;
            if (dutImpValue < 10.0e6) {
                expVosOffsetValue *= (1 + 50.0 / dutImpValue);
            }
            unsigned int expVosOffsetDacValue = poly2(expVosOffsetValue, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL;
            *expValueIter = expVosOffsetDacValue;
        }
        if (isDebug()) std::cout << "ComputeExpectedSrcVosDacRefValues()" << std::endl << "    Pins                : " << Pins                 << std::endl << "    PinsVdcOffset       : " << PinsVdcOffset        << std::endl << "    PinsDutImp          : " << PinsDutImp           << std::endl << "    ExpectedSrcVosDacRefValues: " << ExpectedSrcVosDacRefValues << std::endl;
        return ExpectedSrcVosDacRefValues;
    }
  
    double coefficientMapReal[8][4][4] = {
        //                      0.1V range                                          0.5V range                                          1V range                         disconnect
        { {-4.6191e-03, 8.6930e-03, -1.9815e-05, 5.3790e-08}, {-4.2240e-03, 8.9444e-03, -2.5062e-05, 7.4441e-08}, {-1.5288e-02, 9.8643e-03, -4.6571e-05, 1.7810e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 1
        { {-4.2651e-03, 8.7681e-03, -2.1062e-05, 5.5391e-08}, {-5.0911e-03, 9.0046e-03, -2.6038e-05, 7.5873e-08}, {-1.3608e-02, 1.0128e-02, -5.0262e-05, 1.8759e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 2
        { {-4.1227e-03, 8.9203e-03, -2.2021e-05, 5.7822e-08}, {-5.6752e-03, 9.0476e-03, -2.6203e-05, 7.7057e-08}, {-1.5533e-02, 9.9635e-03, -4.9170e-05, 1.8833e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 3
        { {-3.5478e-03, 8.9236e-03, -1.9670e-05, 4.9215e-08}, {-5.4163e-03, 9.2228e-03, -2.5608e-05, 7.2798e-08}, {-1.3128e-02, 1.0232e-02, -4.9650e-05, 1.8855e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 4
        { {-3.1754e-03, 9.0360e-03, -2.0445e-05, 5.3109e-08}, {-5.2648e-03, 9.1833e-03, -2.5101e-05, 7.3076e-08}, {-1.3312e-02, 1.0399e-02, -5.2798e-05, 2.0305e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 5
        { {-3.0300e-03, 9.1290e-03, -2.0976e-05, 5.5564e-08}, {-5.2930e-03, 9.3351e-03, -2.5906e-05, 7.7377e-08}, {-1.3807e-02, 1.0346e-02, -5.1372e-05, 2.0222e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 6
        { {-1.8079e-03, 9.0586e-03, -1.9422e-05, 4.8915e-08}, {-4.0778e-03, 9.5356e-03, -2.6721e-05, 7.5890e-08}, {-1.4008e-02, 1.0297e-02, -5.0434e-05, 1.9859e-07}, {0.0, 0.0, 0.0, 0.0} }, // channel 7
        { {-9.3259e-04, 9.1265e-03, -1.5047e-05, 3.3790e-08}, {-1.6383e-03, 9.5076e-03, -2.2330e-05, 6.3632e-08}, {-1.1276e-02, 1.0279e-02, -4.6608e-05, 1.8828e-07}, {0.0, 0.0, 0.0, 0.0} }  // channel 8
    };

    double coefficientMapArb[8][4][4] = {
        //      0.1V range                                      0.5V range                                           1V range                                           disconnect
        { {0.000010, -0.000020, 0.000030, -0.000040}, {0.000020, -0.000040, 0.000060, -0.000080}, {0.000030, -0.000060, 0.000090, -0.000120}, {0.000040, -0.000080, 0.000120, -0.000160} }, // channel 1
        { {0.000020, -0.000040, 0.000060, -0.000080}, {0.000040, -0.000080, 0.000120, -0.000160}, {0.000060, -0.000120, 0.000180, -0.000240}, {0.000080, -0.000160, 0.000240, -0.000320} }, // channel 2
        { {0.000030, -0.000060, 0.000090, -0.000120}, {0.000060, -0.000120, 0.000180, -0.000240}, {0.000090, -0.000180, 0.000270, -0.000360}, {0.000120, -0.000240, 0.000360, -0.000480} }, // channel 3
        { {0.000040, -0.000080, 0.000120, -0.000160}, {0.000080, -0.000160, 0.000240, -0.000320}, {0.000120, -0.000240, 0.000360, -0.000480}, {0.000160, -0.000320, 0.000480, -0.000640} }, // channel 4
        { {0.000050, -0.000100, 0.000150, -0.000200}, {0.000100, -0.000200, 0.000300, -0.000400}, {0.000150, -0.000300, 0.000450, -0.000600}, {0.000200, -0.000400, 0.000600, -0.000800} }, // channel 5
        { {0.000060, -0.000120, 0.000180, -0.000240}, {0.000120, -0.000240, 0.000360, -0.000480}, {0.000180, -0.000360, 0.000540, -0.000720}, {0.000240, -0.000480, 0.000720, -0.000960} }, // channel 6
        { {0.000070, -0.000140, 0.000210, -0.000280}, {0.000140, -0.000280, 0.000420, -0.000560}, {0.000210, -0.000420, 0.000630, -0.000840}, {0.000280, -0.000560, 0.000840, -0.001120} }, // channel 7
        { {0.000080, -0.000160, 0.000240, -0.000320}, {0.000160, -0.000320, 0.000480, -0.000640}, {0.000240, -0.000480, 0.000720, -0.000960}, {0.000320, -0.000640, 0.000960, -0.001280} }  // channel 8
    };

    double getHwAmpl(const PinML &Pins, const double ampl, const double freq, const unsigned range, const bool realCoeffs) {
        utl_IPinML iPins = UTL_GetInternalPinML(Pins);
        utl_IPinMLIter ipItr;
        for (ipItr = iPins.Begin(); !ipItr.End(); ++ipItr) {
            const int channel = ipItr->GetBoardChannel();
            if ((channel < 0) || (channel >= 8) || (range < 0) || (range >= 4) || (freq < 0))
                return ampl;
            const double c0(realCoeffs ? coefficientMapReal[channel][range][0] : coefficientMapArb[channel][range][0]);
            const double c1(realCoeffs ? coefficientMapReal[channel][range][1] : coefficientMapArb[channel][range][1]);
            const double c2(realCoeffs ? coefficientMapReal[channel][range][2] : coefficientMapArb[channel][range][2]);
            const double c3(realCoeffs ? coefficientMapReal[channel][range][3] : coefficientMapArb[channel][range][3]);

            double const freqMHz(freq/1e6);
            double const dbmCor = (freq <= 10e3) ? c0 : (c0 + (c1 * freqMHz) + (c2 * pow(freqMHz, 2)) + (c3 * pow(freqMHz, 3)));
            //std::cout << "Original amplitude: " << ampl << ", Corrected amplitude: " << (ampl * pow(10, (dbmCor / 20.0))) << std::endl;
            return (ampl * pow(10, (dbmCor / 20.0)));
        }
        return ampl; // if no pins
    }

    const double delta (1e-6);
    const int intVoidValue (UTL_VOID_VALUE);
    StringS stringVoidValue ("");
  
    // Pin definitions used in multiple tests
    PinM awgPin_1_AP("awg1ap"), awgPin_1_AN("awg1an"), awgPin_1_BP("awg1bp"), awgPin_1_BN("awg1bn");
    PinM awgPin_2_AP("awg2ap"), awgPin_2_AN("awg2an"), awgPin_2_BP("awg2bp"), awgPin_2_BN("awg2bn");
    PinM awgPin_3_AP("awg3ap"), awgPin_3_AN("awg3an"), awgPin_3_BP("awg3bp"), awgPin_3_BN("awg3bn");
    PinM awgPin_4_AP("awg4ap"), awgPin_4_AN("awg4an"), awgPin_4_BP("awg4bp"), awgPin_4_BN("awg4bn");
    PinM awgPin_5_AP("awg5ap"), awgPin_5_AN("awg5an"), awgPin_5_BP("awg5bp"), awgPin_5_BN("awg5bn");
    PinM awgPin_6_AP("awg6ap"), awgPin_6_AN("awg6an"), awgPin_6_BP("awg6bp"), awgPin_6_BN("awg6bn");
    PinM awgPin_7_AP("awg7ap"), awgPin_7_AN("awg7an"), awgPin_7_BP("awg7bp"), awgPin_7_BN("awg7bn");
    PinM awgPin_8_AP("awg8ap"), awgPin_8_AN("awg8an"), awgPin_8_BP("awg8bp"), awgPin_8_BN("awg8bn");
    PinM digPin_1_AP("dig1ap"), digPin_1_AN("dig1an"), digPin_1_BP("dig1bp"), digPin_1_BN("dig1bn");
    PinM digPin_2_AP("dig2ap"), digPin_2_AN("dig2an"), digPin_2_BP("dig2bp"), digPin_2_BN("dig2bn");
    PinM digPin_3_AP("dig3ap"), digPin_3_AN("dig3an"), digPin_3_BP("dig3bp"), digPin_3_BN("dig3bn");
    PinM digPin_4_AP("dig4ap"), digPin_4_AN("dig4an"), digPin_4_BP("dig4bp"), digPin_4_BN("dig4bn");
    PinM digPin_5_AP("dig5ap"), digPin_5_AN("dig5an"), digPin_5_BP("dig5bp"), digPin_5_BN("dig5bn");
    PinM digPin_6_AP("dig6ap"), digPin_6_AN("dig6an"), digPin_6_BP("dig6bp"), digPin_6_BN("dig6bn");
    PinM digPin_7_AP("dig7ap"), digPin_7_AN("dig7an"), digPin_7_BP("dig7bp"), digPin_7_BN("dig7bn");
    PinM digPin_8_AP("dig8ap"), digPin_8_AN("dig8an"), digPin_8_BP("dig8bp"), digPin_8_BN("dig8bn");
    PinM awgPin_1_ALTP("awg1altp"), awgPin_1_ALTN("awg1altn"), awgPin_1_VCM1("awg1vcm1"), awgPin_1_VCM2("awg1vcm2"), awgPin_1_VCMALT("awg1vcm_alt");
    PinM awgPin_2_ALTP("awg2altp"), awgPin_2_ALTN("awg2altn"), awgPin_2_VCM1("awg2vcm1"), awgPin_2_VCM2("awg2vcm2"), awgPin_2_VCMALT("awg2vcm_alt");
    PinM digPin_1_ALTP("dig1altp"), digPin_1_ALTN("dig1altn"), digPin_1_VCM1("dig1vcm1"), digPin_1_VCM2("dig1vcm2"), digPin_1_VCMALT("dig1vcm_alt");
  
    PinML awgPin_1(awgPin_1_AP+awgPin_1_AN+awgPin_1_BP+awgPin_1_BN);
    PinML awgPin_2(awgPin_2_AP+awgPin_2_AN+awgPin_2_BP+awgPin_2_BN);
    PinML awgPin_3(awgPin_3_AP+awgPin_3_AN+awgPin_3_BP+awgPin_3_BN);
    PinML awgPin_4(awgPin_4_AP+awgPin_4_AN+awgPin_4_BP+awgPin_4_BN);
    PinML awgPin_5(awgPin_5_AP+awgPin_5_AN+awgPin_5_BP+awgPin_5_BN);
    PinML awgPin_6(awgPin_6_AP+awgPin_6_AN+awgPin_6_BP+awgPin_6_BN);
    PinML awgPin_7(awgPin_7_AP+awgPin_7_AN+awgPin_7_BP+awgPin_7_BN);
    PinML awgPin_8(awgPin_8_AP+awgPin_8_AN+awgPin_8_BP+awgPin_8_BN);
    PinML awgPin_12(awgPin_1+awgPin_2);
    PinML awgPin_1_A(awgPin_1_AP+awgPin_1_AN);
    PinML digPin_1_A(digPin_1_AP+digPin_1_AN);
    PinML awgPin_12_AP(awgPin_1_AP+awgPin_2_AP);
    PinML awgPin_12_VCM1(awgPin_1_VCM1+awgPin_2_VCM1);
    PinML awgPin_12_VCM2(awgPin_1_VCM2+awgPin_2_VCM2);
    PinML awgPin_12_VCMALT(awgPin_1_VCMALT+awgPin_2_VCMALT);
    PinML allChannelsAwg(awgPin_1_AP+awgPin_2_AN+awgPin_3_BP+awgPin_4_BN+awgPin_5_AP+awgPin_6_AN+awgPin_7_BP+awgPin_8_BN);
    PinML allChannelsAwgDiff(awgPin_1_AP+awgPin_1_AN+awgPin_2_AP+awgPin_2_AN+awgPin_3_BP+awgPin_3_BN+awgPin_4_BP+awgPin_4_BN+awgPin_5_AP+awgPin_5_AN+awgPin_6_AP+awgPin_6_AN+awgPin_7_BP+awgPin_7_BN+awgPin_8_BP+awgPin_8_BN);
    PinML allChannelsDig(digPin_1_AP+digPin_2_AN+digPin_3_BP+digPin_4_BN+digPin_5_AP+digPin_6_AN+digPin_7_BP+digPin_8_BN);
    PinML awgPin_AP(awgPin_1_AP+awgPin_2_AP+awgPin_3_AP+awgPin_4_AP+awgPin_5_AP+awgPin_6_AP+awgPin_7_AP+awgPin_8_AP);
    PinML apPins_noConstraints(awgPin_AP-awgPin_7_AP-awgPin_8_AP);
}

#ifdef TEST_SYS
// Test the SYS API's that return information specific to this instrument
namespace {
    struct Test_SysInfo {
        int slot;
        int prefix;
        int partNumber;
        int variation;
    };  
}

TEST(SYS)
{
    PrintTestName();

    // Test_SysInfo[] needs to match the unison_config PHX_PRISM content
    std::vector<Test_SysInfo> const values {
        { 6, 979, 1777, 1},
        { 7, 979, 1777, 1},
        {34, 979, 1777, 1}
    };
    subTestHeader("SYS.GetHardwareType");
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
        Test_SysInfo const &tsi(*itr);
        BoolS slotValid(false);
        StringS1D info(SYS.GetHardwareType(tsi.slot, slotValid));
        CHECK_EQUAL(true, slotValid);
        if (slotValid) {
            bool found_AWGPRISM(false);
            bool found_DIGPRISM(false);
            bool found_AWGPRISM_VCM(false);
            bool found_DIGPRISM_VCM(false);
            bool found_AWGPRISM_ALT(false);
            bool found_DIGPRISM_ALT(false);
            bool found_AWGPRISM_VCM_ALT(false);
            bool found_DIGPRISM_VCM_ALT(false);
            for (RStringS1DIter hwType(info.Begin()); ! hwType.End(); ++hwType) {
                if (isDebug())
                    std::cout << "Slot: " << std::setw(2) << tsi.slot << ", Instrument: " << *hwType << std::endl;
                if (*hwType == "AWGPRISM")
                    found_AWGPRISM = true;
                if (*hwType == "DIGPRISM")
                    found_DIGPRISM = true;
                if (*hwType == "AWGPRISM_VCM")
                    found_AWGPRISM_VCM = true;
                if (*hwType == "DIGPRISM_VCM")
                    found_DIGPRISM_VCM = true;
                if (*hwType == "AWGPRISM_ALT")
                    found_AWGPRISM_ALT = true;
                if (*hwType == "DIGPRISM_ALT")
                    found_DIGPRISM_ALT = true;
                if (*hwType == "AWGPRISM_VCM_ALT")
                    found_AWGPRISM_VCM_ALT = true;
                if (*hwType == "DIGPRISM_VCM_ALT")
                    found_DIGPRISM_VCM_ALT = true;
            }
            CHECK_EQUAL(true, found_AWGPRISM);
            CHECK_EQUAL(true, found_DIGPRISM);
            CHECK_EQUAL(true, found_AWGPRISM_VCM);
            CHECK_EQUAL(true, found_DIGPRISM_VCM);
            CHECK_EQUAL(true, found_AWGPRISM_ALT);
            CHECK_EQUAL(true, found_DIGPRISM_ALT);
            CHECK_EQUAL(true, found_AWGPRISM_VCM_ALT);
            CHECK_EQUAL(true, found_DIGPRISM_VCM_ALT);
        }
    }

    subTestHeader("SYS.TesterBoardInfo");
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
        Test_SysInfo const &tsi(*itr);
        BoolS slotValid(false);
        BoardInfoStruct info(SYS.TesterBoardInfo(TESTHEAD_CRATE, tsi.slot, slotValid));
        CHECK_EQUAL(true, slotValid);
        if (slotValid) {
            if (isDebug())
                std::cout << "Slot: " << std::setw(2) << std::setfill(' ') << tsi.slot << ", Instrument: " << info.PartName
                          << " " << std::setw(3) << info.Prefix << "-" << std::setw(4) << info.PartNumber << "-" << std::setw(2) << std::setfill('0') << info.Variation << " Rev(" << info.Revision
                          << "), Serial# : " << std::setw(8) << info.SerialNumber << ", EEPROM Last Updated : \'" << info.Date << "\'" << std::setfill(' ')
                          << std::endl;
            CHECK_EQUAL("PHX_PRISM", info.PartName);
            CHECK_EQUAL(tsi.prefix, info.Prefix);
            CHECK_EQUAL(tsi.partNumber, info.PartNumber);
            CHECK_EQUAL(tsi.variation, info.Variation);
            // Skip checking of info.Revision, it isn't available in simulation mode
            CHECK_EQUAL("0", info.SerialNumber );
            // Skip checking of info.Date, it isn't available in simulation mode
        }
    }

    // IMPORTANT: Set awgDebugFlags to 0x1 so that source calibration is NOT applied for this EUT
    // This allows us to verify that amplitude gets programmed correctly without correction
    Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x1"));
} // TEST(SYS)
#endif

// Test the default property values
#ifdef TEST_DEFAULTS
TEST(Defaults)
{
    PrintTestName();

    processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD); // gcov

    PinML allPins("allDspPins");
    for (int cnt(0); cnt < 3; ++cnt) {
        switch (cnt) {
        case 0: processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); break;
        case 1: processEvent(UTL_DRIVER_EVENT_PROGRAM_START); break;
        case 2: processEvent(UTL_DRIVER_EVENT_END_OF_TEST); break;
        default: break;
        }
        // Connect
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetConnectState(allPins, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetConnectState(allPins, DSP_LOOPBACK)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_MODE_SE, DSP.GetConnectMode(allPins, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_MODE_SE, DSP.GetConnectMode(allPins, DSP_LOOPBACK)));

        // Offset
        VERBOSE_CHECK (checkEqual(allPins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(allPins)));
        VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetCommonModeOffset(allPins), delta));

        // Trigger
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource(allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_NEXT)));

        // Miscellaneous
        VERBOSE_CHECK (checkClose(allPins, DBL_MAX, DSP.GetDUTImpedance(allPins), delta));
        VERBOSE_CHECK (checkClose(1.0, DSP.GetTimeout(), delta));

        // Waveform
        // no defaults for GetSampleRate, GetRange, GetBandRejectFilter, FilterFrequency
        // because UTL_VOID is returned if waveform is not prepared,
        // They will be checked at first prepared waveform in TEST(Waveform)
        // no defaults for GetPoints, Getfilter
        // because it only returns value from generic Waveform object, no properties involved
    }
    // perform all tests in sot state
    processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
} // TEST(Defaults)
#endif

#ifdef TEST_INITIALIZE
TEST(InitializeSimple)
{
    PrintTestName();
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    StringS mySyncRef("mySyncRef1");

    // Set properties to values other than defaults
    VERBOSE(DSP.DefineSineWaveform("MyInitializedWaveform", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
    VERBOSE(DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE(DSP.SetCommonModeOffset(awgPin_1_AP, -0.5));
    VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, mySyncRef));
    VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, mySyncRef));
    VERBOSE(DSP.SetTriggerDelay(awgPin_1_AP, 10e-6));
    VERBOSE(DSP.SetRange("MyInitializedWaveform", 0.1));
    VERBOSE(DSP.Select("MyInitializedWaveform", awgPin_1_AP));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.SetTimeout(0.4));

    // ----------------------------------------------------------------
    // Check that the properties were updated correctly
    // Connections
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    // DUT Impedance
    VERBOSE_CHECK(checkClose(awgPin_1_AP, DBL_MAX, DSP.GetDUTImpedance(awgPin_1_AP), delta));

    // offset
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(awgPin_1_AP)));
    VERBOSE_CHECK(checkClose(awgPin_1_AP, -0.5, DSP.GetCommonModeOffset(awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, 0xF060);

    // trigger connections
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, mySyncRef, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, mySyncRef, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 1);
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 1);

    // trigger delay
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 10e-6, DSP.GetTriggerDelay(awgPin_1_AP), delta));
    VERBOSE (regWrite(awgPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch1
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next

    // range
    VERBOSE_CHECK(checkClose(awgPin_1_AP, 0.1, DSP.GetRange("MyInitializedWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);

    VERBOSE_CHECK(checkClose(0.4, DSP.GetTimeout(), delta));

    // ----------------------------------------------------------------
    // Initialize the pins
    VERBOSE(DSP.Initialize(awgPin_1_AP));

    // ----------------------------------------------------------------
    // Check that the properties were initialized correctly
    // Connections
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // DUT Impedance
    VERBOSE_CHECK(checkClose(awgPin_1_AP, 50.0, DSP.GetDUTImpedance(awgPin_1_AP), delta));

    // offset
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1_AP)));
    VERBOSE_CHECK(checkClose(awgPin_1_AP, 0.0, DSP.GetCommonModeOffset(awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, SRC_VCM_DAC_REF1_VAL_RESET);

    // trigger connections
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, SRC_CSR_BP_START_EN_RESET);
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, SRC_CSR_BP_NEXT_EN_RESET);

    // trigger delay
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetTriggerDelay(awgPin_1_AP), delta));
    VERBOSE (regWrite(awgPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch1
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start 
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next

    // range
    VERBOSE_CHECK(checkClose(awgPin_1_AP, 0.5, DSP.GetRange("MyInitializedWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    // timeout
    VERBOSE_CHECK(checkClose(1.0, DSP.GetTimeout(), delta));

    VERBOSE(DSP.DeleteWaveform("MyInitializedWaveform"));
}

TEST(InitializeComplex)
{
    PrintTestName();
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    PinML dspPins("allDspPins");
    PinML allPins(dspPins-awgPin_7-awgPin_8);
    PinML apPins(awgPin_1_AP+awgPin_2_AP+awgPin_3_AP+awgPin_4_AP+awgPin_5_AP+awgPin_6_AP+awgPin_7_AP+awgPin_8_AP);
    PinML nonInitPins(allPins-awgPin_1);
    StringS mySyncRef("mySyncRef1");

    // Set properties to values other than defaults
    VERBOSE(DSP.DefineSineWaveform("MyInitializedWaveform", allPins, 0.1, 0, 100e6, 10, 1000));
    VERBOSE(DSP.Connect(apPins, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.SetDUTImpedance(allPins, DBL_MAX));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_INTERNAL));
    VERBOSE(DSP.SetCommonModeOffset(allPins, -0.5));
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, "mySyncRef1"));
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, "mySyncRef1"));
    VERBOSE(DSP.SetTriggerDelay(allPins, 10e-6));
    VERBOSE(DSP.SetRange("MyInitializedWaveform", 0.1));
    VERBOSE(DSP.Select("MyInitializedWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.SetTimeout(0.4));

    // ----------------------------------------------------------------
    // Check that the properties were updated correctly
    // Connections
    VERBOSE_CHECK(checkEqual(apPins, CONNECT_ON, DSP.GetConnectState(apPins, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(apPins, DSP_MODE_DIFF, DSP.GetConnectMode(apPins, DSP_TO_DUT)));
    CHECK_REGISTER(apPins, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    // DUT Impedance
    VERBOSE_CHECK(checkClose(allPins, DBL_MAX, DSP.GetDUTImpedance(allPins), delta));

    // offset
    VERBOSE_CHECK(checkEqual(allPins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(allPins)));
    VERBOSE_CHECK(checkClose(allPins, -0.5, DSP.GetCommonModeOffset(allPins), delta));
    CHECK_REGISTER(allPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
    CHECK_REGISTER(allPins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, 0xF060);

    // trigger connections
    VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(allPins, mySyncRef, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(allPins, mySyncRef, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 1);
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 1);

    // trigger delay
    VERBOSE_CHECK (checkClose(allPins, 10e-6, DSP.GetTriggerDelay(allPins), delta));
    VERBOSE (regWrite(awgPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch1/2
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    VERBOSE (regWrite(awgPin_3_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch3/4
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    VERBOSE (regWrite(awgPin_5_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch5/6
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next

    // range
    VERBOSE_CHECK(checkClose(allPins, 0.1, DSP.GetRange("MyInitializedWaveform", allPins), delta));
    CHECK_REGISTER(allPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);

    VERBOSE_CHECK(checkClose(0.4, DSP.GetTimeout(), delta));

    // ----------------------------------------------------------------
    // Initialize a subset of the pins
    VERBOSE(DSP.Initialize(awgPin_1_BP));

    // ----------------------------------------------------------------
    // Check that the properties were initialized correctly for the whole channel
    // Connections
    VERBOSE_CHECK(checkEqual(apPins-awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(apPins-awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(apPins-awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(apPins-awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(apPins-awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE_CHECK(checkEqual(awgPin_1, CONNECT_OFF, DSP.GetConnectState(awgPin_1, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(awgPin_1, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // DUT Impedance
    VERBOSE_CHECK(checkClose(nonInitPins, DBL_MAX, DSP.GetDUTImpedance(nonInitPins), delta));
    VERBOSE_CHECK(checkClose(awgPin_1, 50.0, DSP.GetDUTImpedance(awgPin_1), delta));

    // offset
    VERBOSE_CHECK(checkEqual(nonInitPins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(nonInitPins)));
    VERBOSE_CHECK(checkClose(nonInitPins, -0.5, DSP.GetCommonModeOffset(nonInitPins), delta));
    CHECK_REGISTER(nonInitPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
    CHECK_REGISTER(nonInitPins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, 0xF060);

    VERBOSE_CHECK(checkEqual(awgPin_1, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1)));
    VERBOSE_CHECK(checkClose(awgPin_1, 0.0, DSP.GetCommonModeOffset(awgPin_1), delta));
    CHECK_REGISTER(awgPin_1, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    CHECK_REGISTER(awgPin_1, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, SRC_VCM_DAC_REF1_VAL_RESET);

    // trigger connections
    VERBOSE_CHECK(checkEqual(nonInitPins, CONNECT_ON, DSP.GetTriggerConnectState(nonInitPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(nonInitPins, CONNECT_ON, DSP.GetTriggerConnectState(nonInitPins, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(nonInitPins, mySyncRef, DSP.GetTriggerSyncRef(nonInitPins, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(nonInitPins, mySyncRef, DSP.GetTriggerSyncRef(nonInitPins, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(nonInitPins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 1);
    CHECK_REGISTER(nonInitPins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 1);

    VERBOSE_CHECK(checkEqual(awgPin_1, CONNECT_OFF, DSP.GetTriggerConnectState(awgPin_1, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(awgPin_1, CONNECT_OFF, DSP.GetTriggerConnectState(awgPin_1, DSP_TRIGGER_NEXT)));
    VERBOSE_CHECK(checkEqual(awgPin_1, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1, DSP_TRIGGER_START)));
    VERBOSE_CHECK(checkEqual(awgPin_1, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1, DSP_TRIGGER_NEXT)));
    CHECK_REGISTER(awgPin_1, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, SRC_CSR_BP_START_EN_RESET);
    CHECK_REGISTER(awgPin_1, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, SRC_CSR_BP_NEXT_EN_RESET);

    // trigger delay
    VERBOSE_CHECK (checkClose(nonInitPins, 10e-6, DSP.GetTriggerDelay(nonInitPins), delta));
    VERBOSE_CHECK (checkClose(awgPin_1, 0.0, DSP.GetTriggerDelay(awgPin_1), delta));
    VERBOSE (regWrite(awgPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch1
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start (initialized)
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next (initialized)
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    VERBOSE (regWrite(awgPin_3_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch3/4
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    VERBOSE (regWrite(awgPin_5_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch5/6
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start 
    CHECK_REGISTER(awgPin_5_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next

    // range
    VERBOSE_CHECK(checkClose(nonInitPins, 0.1, DSP.GetRange("MyInitializedWaveform", nonInitPins), delta));
    CHECK_REGISTER(nonInitPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);

    VERBOSE_CHECK(checkClose(awgPin_1, 0.5, DSP.GetRange("MyInitializedWaveform", awgPin_1), delta));
    CHECK_REGISTER(awgPin_1, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    // timeout (global)
    VERBOSE_CHECK(checkClose(1.0, DSP.GetTimeout(), delta));

    VERBOSE(DSP.Initialize(allPins));
    VERBOSE(DSP.DeleteWaveform("MyInitializedWaveform"));
}
#endif

#ifdef TEST_NOOP
TEST(NOOP)
{
    PrintTestName();
    PinML allPins("allAwg");

    // ---- Connection ----
    subTestHeader("Connections");
    // PinM
    VERBOSE (DSP.SetResolution(awgPin_1_AP, DSP_RESOLUTION_HR));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_RESOLUTION_HS, DSP.GetResolution(awgPin_1_AP)));
    VERBOSE (DSP.SetResolution(awgPin_1_AP, DSP_RESOLUTION_HS));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_RESOLUTION_HS, DSP.GetResolution(awgPin_1_AP)));
    // PinML
    VERBOSE (DSP.SetResolution(allPins, DSP_RESOLUTION_HR));
    VERBOSE_CHECK (checkEqual(allPins, DSP_RESOLUTION_HS, DSP.GetResolution(allPins)));
    VERBOSE (DSP.SetResolution(allPins, DSP_RESOLUTION_HS));
    VERBOSE_CHECK (checkEqual(allPins, DSP_RESOLUTION_HS, DSP.GetResolution(allPins)));

    // ---- Sampling clocks ----
    subTestHeader("Sampling clocks");
    // Sampling Mode
    // PinM
    VERBOSE (DSP.EnableLowSamplingMode(awgPin_1_AP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, false, DSP.GetLowSamplingMode(awgPin_1_AP)));
    VERBOSE (DSP.DisableLowSamplingMode(awgPin_1_AP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, false, DSP.GetLowSamplingMode(awgPin_1_AP)));
    // PinML
    VERBOSE (DSP.EnableLowSamplingMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, false, DSP.GetLowSamplingMode(allPins)));
    VERBOSE (DSP.DisableLowSamplingMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, false, DSP.GetLowSamplingMode(allPins)));
    // Sample Rate
    // PinM
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetSampleRate("MySinglePinWaveform", 300000));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetSampleRate("MySinglePinWaveform", awgPin_1_AP), delta));
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform"));
    // PinML
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetSampleRate("MyWaveform", 300000));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetSampleRate("MyWaveform", allPins), delta));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));

    // ---- Waveform Measure ----
    VERBOSE (DSP.DefineSineWaveform("MySineWaveform", allPins, 1.0, 0, 100e6, 10, 1000));
    VERBOSE(DSP.LoadWaveform("MySineWaveform")); // NoOp
    VERBOSE (DSP.DeleteWaveform("MySineWaveform"));

    // ---- Filter ----
    subTestHeader("Filter");
    // PinM
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000));
    // before Prepare(), return UTL_VOID
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_LOW_PASS, 12e6));
    CHECK_EQUAL (UTL_VOID, DSP.GetFilter("MyWaveform", awgPin_1_AP));  
    // low pass
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_LOW_PASS, 12e6));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_FILTER_BYPASS, DSP.GetFilter("MySinglePinWaveform", awgPin_1_AP)));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 400e6, DSP.GetFilterFrequency("MySinglePinWaveform", awgPin_1_AP), delta));
    // bandpass
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_BANDPASS, 12e6));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_FILTER_BYPASS, DSP.GetFilter("MySinglePinWaveform", awgPin_1_AP)));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 400e6, DSP.GetFilterFrequency("MySinglePinWaveform", awgPin_1_AP), delta));
    // noise
    VERBOSE (DSP.SetFilter("MySinglePinWaveform", DSP_FILTER_NOISE, 12e6));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_FILTER_BYPASS, DSP.GetFilter("MySinglePinWaveform", awgPin_1_AP)));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 400e6, DSP.GetFilterFrequency("MySinglePinWaveform", awgPin_1_AP), delta));
    // band reject
    VERBOSE (DSP.SetBandRejectFilter("MySinglePinWaveform", DSP_FILTER_BAND_REJECT));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_FILTER_BYPASS, DSP.GetBandRejectFilter("MySinglePinWaveform", awgPin_1_AP)));
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform"));

    // PinML
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    // before Prepare(), return UTL_VOID
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_LOW_PASS, 12e6));
    CHECK_EQUAL (UTL_VOID, DSP.GetFilter("MyWaveform", allPins));  
    // low pass
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_LOW_PASS, 12e6));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetFilter("MyWaveform", allPins)));
    VERBOSE_CHECK (checkClose(allPins, 400e6, DSP.GetFilterFrequency("MyWaveform", allPins), delta));
    // bandpass
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_BANDPASS, 12e6));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetFilter("MyWaveform", allPins)));
    VERBOSE_CHECK (checkClose(allPins, 400e6, DSP.GetFilterFrequency("MyWaveform", allPins), delta));
    // noise
    VERBOSE (DSP.SetFilter("MyWaveform", DSP_FILTER_NOISE, 12e6));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetFilter("MyWaveform", allPins)));
    VERBOSE_CHECK (checkClose(allPins, 400e6, DSP.GetFilterFrequency("MyWaveform", allPins), delta));
    // band reject
    VERBOSE (DSP.SetBandRejectFilter("MyWaveform", DSP_FILTER_BAND_REJECT));
    VERBOSE (DSP.Select("MyWaveform", allPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkEqual(allPins, DSP_FILTER_BYPASS, DSP.GetBandRejectFilter("MyWaveform", allPins)));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
} // TEST(NOOP)
#endif // TEST_NOOP


// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// To see all output errors:
//   setenv LTX_UT_ERROR_HANDLER Learn

#ifdef TEST_INVALID_PROPERTIES
TEST(InvalidProperties)
{
    PrintTestName();
    PinML allPins ("allDspPins");
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    // ---- Connect ----
    subTestHeader("Connections");
    // PinM
    NEGATIVE (DSP.ConnectDZ(awgPin_1_AP, DSP_DZ_LOCAL));
    NEGATIVE (DSP.ConnectDZ(awgPin_1_AP, DSP_DZ_REMOTE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectDZMode(awgPin_1_AP)));
    // PinML
    NEGATIVE (DSP.ConnectDZ(allPins, DSP_DZ_LOCAL));
    NEGATIVE (DSP.ConnectDZ(allPins, DSP_DZ_REMOTE));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConnectDZMode(allPins)));

    // ---- Sampling clocks ----
    subTestHeader("Sampling clocks");
    // PinM
    NEGATIVE (DSP.SetClockSourceSyncRef(awgPin_1_AP, "mySyncRef1"));
    VERBOSE_CHECK (stringVoidValue == DSP.GetClockSourceSyncRef(awgPin_1_AP));
    // PinML
    NEGATIVE (DSP.SetClockSourceSyncRef(allPins, "mySyncRef1"));
    VERBOSE_CHECK (stringVoidValue == DSP.GetClockSourceSyncRef(allPins));

    // PinM
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDecimationRatio("MyWaveform", 2)); // no error
    VERBOSE (DSP.Select("MyWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for SetDecimationRatio
    VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, DSP.GetDecimationRatio(allPins)));
    VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, DSP.GetPointClockDivider(allPins)));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    // PinML
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDecimationRatio("MySinglePinWaveform", 2)); // no error
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare()); // error for SetDecimationRatio
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetDecimationRatio(awgPin_1_AP)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetPointClockDivider(awgPin_1_AP)));
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform"));

    // ---- Gain ----
    subTestHeader("Gain");
    // PinM
    NEGATIVE (DSP.SetGain(awgPin_1_AP, 0.5));
    NEGATIVE (DSP.SetGain(awgPin_1_AP, 0.5, DSP_ANALOG_GAIN));
    NEGATIVE (DSP.SetGain(awgPin_1_AP, 0.5, DSP_DIGITAL_GAIN));
    NEGATIVE (DSP.SetGain(awgPin_1_AP, 0.5, DSP_AUTO_GAIN));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetGain(awgPin_1_AP, DSP_ANALOG_GAIN), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetGain(awgPin_1_AP, DSP_DIGITAL_GAIN), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetGain(awgPin_1_AP, DSP_AUTO_GAIN), delta));
    // PinML
    NEGATIVE (DSP.SetGain(allPins, 0.5));
    NEGATIVE (DSP.SetGain(allPins, 0.5, DSP_ANALOG_GAIN));
    NEGATIVE (DSP.SetGain(allPins, 0.5, DSP_DIGITAL_GAIN));
    NEGATIVE (DSP.SetGain(allPins, 0.5, DSP_AUTO_GAIN));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetGain(allPins, DSP_ANALOG_GAIN), delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetGain(allPins, DSP_DIGITAL_GAIN), delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetGain(allPins, DSP_AUTO_GAIN), delta));

    // ---- Sampling Data precision ----
    subTestHeader("Sampling data precision");
    // PinM
    NEGATIVE (DSP.EnableLowPrecisionMode(awgPin_1_AP));
    NEGATIVE (DSP.DisableLowPrecisionMode(awgPin_1_AP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetLowPrecisionMode(awgPin_1_AP)));
    // PinML
    NEGATIVE (DSP.EnableLowPrecisionMode(allPins));
    NEGATIVE (DSP.DisableLowPrecisionMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetLowPrecisionMode(allPins)));

    // ---- Digital Upconversion ----
    subTestHeader("Upconversion");
    // PinM
    NEGATIVE (DSP.EnableUpconversionMode(awgPin_1_AP, 100, DSP_Q_NORMAL));
    NEGATIVE (DSP.EnableUpconversionMode(awgPin_1_AP, 100, DSP_Q_INVERTED));
    NEGATIVE (DSP.EnableUpconversionMode(awgPin_1_AP, 100, DSP_POS_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(awgPin_1_AP, 100, DSP_POS_LOWER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(awgPin_1_AP, 100, DSP_NEG_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(awgPin_1_AP, 100, DSP_NEG_LOWER_SIDEBAND));
    NEGATIVE (DSP.DisableUpconversionMode(awgPin_1_AP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetQInversion(awgPin_1_AP)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetUpconversionMode(awgPin_1_AP)));
    // PinML
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_Q_NORMAL));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_Q_INVERTED));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_POS_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_POS_LOWER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_NEG_UPPER_SIDEBAND));
    NEGATIVE (DSP.EnableUpconversionMode(allPins, 100, DSP_NEG_LOWER_SIDEBAND));
    NEGATIVE (DSP.DisableUpconversionMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetQInversion(allPins)));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetUpconversionMode(allPins)));

    // ---- Interpolation ----
    subTestHeader("Interpolation");
    // PinM
    NEGATIVE (DSP.EnableInterpolationMode(awgPin_1_AP));
    NEGATIVE (DSP.DisableInterpolationMode(awgPin_1_AP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetInterpolationMode(awgPin_1_AP)));
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetInterpolationRatio("MySinglePinWaveform", 2)); // no error
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare()); // error for SetInterpolationRatio
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetInterpolationRatio(awgPin_1_AP)));
    // PinML
    NEGATIVE (DSP.EnableInterpolationMode(allPins));
    NEGATIVE (DSP.DisableInterpolationMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetInterpolationMode(allPins)));
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetInterpolationRatio(StringS("MyWaveform"), 2)); // no error
    VERBOSE (DSP.Select("MyWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for SetInterpolationRatio
    VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, DSP.GetInterpolationRatio(allPins)));

    // ---- Digital downconversion ----
    subTestHeader("Downconversion");
    // PinM
    NEGATIVE (DSP.EnableDownconversionMode(awgPin_1_AP, 100.0, 13e6));
    NEGATIVE (DSP.DisableDownconversionMode(awgPin_1_AP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetDownconversionMode(awgPin_1_AP)));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetCarrier(awgPin_1_AP), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetIF(awgPin_1_AP), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetLOFrequency(awgPin_1_AP), delta));
    // PinML
    NEGATIVE (DSP.EnableDownconversionMode(allPins, 100.0, 13e6));
    NEGATIVE (DSP.DisableDownconversionMode(allPins));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetDownconversionMode(allPins)));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetCarrier(allPins), delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, DSP.GetIF(allPins), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetLOFrequency(allPins), delta));

    // ---- Triggers ----
    subTestHeader("Triggers");
    // PinM
    UnsignedM1D singleSkewData;
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_START, DSP_TRIGGER_ANY_EDGE));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_STEP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_STOP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_LOOP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_AWG_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(awgPin_1_AP, DSP_TRIGGER_NONE, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_STEP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_STOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_1, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_2, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_LOOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START_TOGETHER, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_AWG_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NONE, 1024, 1e-6));
    NEGATIVE (DSP.GenerateInternalTriggers(awgPin_1_AP));
    NEGATIVE (DSP.ReadDigitizerTriggerSkew(awgPin_1_AP, singleSkewData, UTL_VOID));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_HIGH, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_LOW, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_RISING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_FALLING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_HIGH, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_LOW, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_RISING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_FALLING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(awgPin_1_AP, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, false));
    NEGATIVE (DSP.SetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_START, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_START_TOGETHER, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_AWG_START, 5e-6));
    // Property not implemented - GetTriggerDelay returns 0.0 (not UTL_VOID_VALUE)
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_START), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_START_TOGETHER), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetTriggerDelay(awgPin_1_AP, DSP_TRIGGER_AWG_START), delta));

    // PinML
    UnsignedM1D SkewData;
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_LOW));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_RISING));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_FALLING));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START, DSP_TRIGGER_ANY_EDGE));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_STEP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_STOP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_NEXT,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_LOOP,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR,  DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_AWG_START, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectDUTTrigger(allPins, DSP_TRIGGER_NONE, DSP_TRIGGER_HIGH));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STEP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_1, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_2, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_LOOP, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START_TOGETHER, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_AWG_START, 1024, 1e-6));
    NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NONE, 1024, 1e-6));
    NEGATIVE (DSP.GenerateInternalTriggers(allPins));
    NEGATIVE (DSP.ReadDigitizerTriggerSkew(allPins, SkewData, UTL_VOID));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_HIGH, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_LOW, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_RISING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_FALLING, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, true));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_HIGH, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_LOW, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_RISING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_FALLING, false));
    NEGATIVE (DSP.SetEnvelopeTriggerLevel(allPins, 1e-3, 100, DSP_TRIGGER_ANY_EDGE, false));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_START, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_START_TOGETHER, 5e-6));
    NEGATIVE (DSP.SetTriggerDelay(allPins, DSP_TRIGGER_AWG_START, 5e-6));
    // Property not implemented - GetTriggerDelay returns 0.0 (not UTL_VOID_VALUE)
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_START), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_START_TOGETHER), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetTriggerDelay(allPins, DSP_TRIGGER_AWG_START), delta));

    // ---- AWG Sequencing ----
    subTestHeader("AWG Sequencing");
    // PinM
    BoolM1D singleValue (1, true);
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_1, singleValue));
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_2, singleValue));
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_3, singleValue));
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_4, singleValue));
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_5, singleValue));
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_6, singleValue));
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_7, singleValue));
    NEGATIVE (DSP.SetSequencerFlag      (awgPin_1_AP, DSP_SEQUENCER_FLAG_8, singleValue));
    NEGATIVE (DSP.SetSequencerJump      (awgPin_1_AP, StringM1D(1, "JumpFlag")));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_1)));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_2)));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_3)));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_4)));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_5)));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_6)));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_7)));
    NEGATIVE (DSP.ReadSequencerFlag     (awgPin_1_AP, DSPSequencerFlagM(DSP_SEQUENCER_FLAG_8)));
    NEGATIVE (DSP.ReadAllSequencerFlags (awgPin_1_AP));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_1, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_2, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_3, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_4, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_5, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_6, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_7, singleValue));
    NEGATIVE (DSP.WaitForSequencerFlag  (awgPin_1_AP, DSP_SEQUENCER_FLAG_8, singleValue));

    // PinML
    BoolM1D value (allPins.GetNumPins(), true);
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_1, value));
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_2, value));
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_3, value));
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_4, value));
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_5, value));
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_6, value));
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_7, value));
    NEGATIVE (DSP.SetSequencerFlag      (allPins, DSP_SEQUENCER_FLAG_8, value));
    NEGATIVE (DSP.SetSequencerJump      (allPins, StringM1D(allPins.GetNumPins(), "JumpFlag")));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_1)));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_2)));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_3)));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_4)));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_5)));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_6)));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_7)));
    NEGATIVE (DSP.ReadSequencerFlag     (allPins, DSPSequencerFlagM1D(DSP_SEQUENCER_FLAG_8)));
    NEGATIVE (DSP.ReadAllSequencerFlags (allPins));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_1, value));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_2, value));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_3, value));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_4, value));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_5, value));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_6, value));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_7, value));
    NEGATIVE (DSP.WaitForSequencerFlag  (allPins, DSP_SEQUENCER_FLAG_8, value));

    // ---- Waveform Measure ----
    subTestHeader("Waveform Measure");
    FloatM2D myData(allPins.GetNumPins(), 1000), simData(allPins.GetNumPins(), 1000);
    FloatM1D clockPhase(allPins.GetNumPins()), simClockPhase(allPins.GetNumPins());
    NEGATIVE (DSP.SetInvalidMeasureValue(allPins, 0));
    NEGATIVE (DSP.SetInvalidMeasureValue(awgPin_1_AP, 0));
    VERBOSE_CHECK (checkClose(allPins,  UTL_VOID_VALUE, DSP.GetInvalidMeasureValue(allPins),  delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, DSP.GetInvalidMeasureValue(awgPin_1_AP), delta));
    VERBOSE_CHECK (checkEqual(allPins,  intVoidValue, DSP.GetMeasureInvertFlag(allPins)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetMeasureInvertFlag(awgPin_1_AP)));

    // SamplesPerPoint
    VERBOSE (DSP.DefineSineWaveform("MySamplesPerPointWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetSamplesPerPoint("MySamplesPerPointWaveform", 10, DSP_MEASURE_SAMPLES));
    VERBOSE (DSP.Select("MySamplesPerPointWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for setSamplesPerPoint
    VERBOSE_CHECK (DSP_MEASURE_SAMPLES == DSP.GetMeasureMode("MySamplesPerPointWaveform"));
    VERBOSE_CHECK (checkEqual(allPins, 10, DSP.GetSamplesPerPoint("MySamplesPerPointWaveform")));
    VERBOSE (DSP.DeleteWaveform("MySamplesPerPointWaveform"));

    VERBOSE (DSP.DefineSineWaveform("MySamplesPerPointAverageWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetSamplesPerPoint("MySamplesPerPointAverageWaveform", 29, DSP_MEASURE_AVERAGE));
    VERBOSE (DSP.Select("MySamplesPerPointAverageWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for setSamplesPerPoint
    VERBOSE_CHECK (DSP_MEASURE_AVERAGE == DSP.GetMeasureMode("MySamplesPerPointAverageWaveform"));
    VERBOSE_CHECK (checkEqual(allPins, 29, DSP.GetSamplesPerPoint("MySamplesPerPointAverageWaveform")));
    VERBOSE (DSP.DeleteWaveform("MySamplesPerPointAverageWaveform"));

    // UTP Averages
    VERBOSE (DSP.DefineSineWaveform("MyUTPAverageWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetUTPAveraging("MyUTPAverageWaveform", 5));
    VERBOSE (DSP.Select("MyUTPAverageWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for SetUTPAveraging
    VERBOSE_CHECK (checkEqual(allPins, 5, DSP.GetUTPAveraging("MyUTPAverageWaveform")));
    VERBOSE (DSP.DeleteWaveform("MyUTPAverageWaveform"));

    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    UnsignedM1D offset (100), count (10);
    NEGATIVE (DSP.ReadWaveform("MyWaveform", allPins, myData, simData));
    NEGATIVE (DSP.ReadWaveform("MyWaveform", allPins, myData, simData, clockPhase, simClockPhase));
    NEGATIVE (DSP.ReadWaveform("MyWaveform", awgPin_1_AP, offset, count, myData, simData));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));

    // ---- Execution ----
    subTestHeader("Execution");
    VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetSelectedPatternNames(allPins)));

    // ---- Constraints ----
    subTestHeader("Constraints");
    FloatS1D maxConstraint_Float, minConstraint_Float;
    UnsignedS1D maxConstraint_Unsigned, minConstraint_Unsigned;

    // PinM
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_ANALOG_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_DIGITAL_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_INTERPOLATION_RATIO, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_CARRIER, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_IF, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_POINTS, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_FILTER_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_UTP_AVERAGES, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Unsigned));
    //VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_LOOP_COUNT, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_AUTO_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_SAMPLE_RATE, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, UTL_VOID_VALUE, maxConstraint_Float, delta));

    // PinML
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_ANALOG_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_DIGITAL_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_INTERPOLATION_RATIO, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_CARRIER, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_IF, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_POINTS, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_FILTER_FREQUENCY, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    //VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_UTP_AVERAGES, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, minConstraint_Unsigned));
    //VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_LOOP_COUNT, maxConstraint_Unsigned, minConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, maxConstraint_Unsigned));
    //VERBOSE_CHECK (checkEqual(allPins, UTL_VOID_VALUE, minConstraint_Unsigned));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_AUTO_GAIN, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_SAMPLE_RATE, maxConstraint_Float, minConstraint_Float));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, minConstraint_Float, delta));
    VERBOSE_CHECK (checkClose(allPins, UTL_VOID_VALUE, maxConstraint_Float, delta));


    // ---- Markers ----
    subTestHeader("Markers");
    // PinM
    UnsignedM1D MyPinMData (1024);
    UnsignedM1D MyPinMData2(1024), SimPinMData2(1024);
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, MyPinMData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_1, MyPinMData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_2, MyPinMData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_ALL, MyPinMData));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_1, MyPinMData, true));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_2, MyPinMData, true));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_ALL, MyPinMData, true));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_1, MyPinMData, false));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_2, MyPinMData, false));
    NEGATIVE (DSP.LoadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_ALL, MyPinMData, false));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", awgPin_1_AP, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_1, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_2, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ReadMarkers("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_ALL, MyPinMData2, SimPinMData2));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", awgPin_1_AP));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_2));
    NEGATIVE (DSP.ClearMarker("MySinglePinWaveform", awgPin_1_AP, DSP_MARKER_ALL));
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform"));
    NEGATIVE (DSP.EnableMarker(awgPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.EnableMarker(awgPin_1_AP, DSP_MARKER_2));
    NEGATIVE (DSP.EnableMarker(awgPin_1_AP, DSP_MARKER_ALL));
    NEGATIVE (DSP.DisableMarker(awgPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.DisableMarker(awgPin_1_AP, DSP_MARKER_2));
    NEGATIVE (DSP.DisableMarker(awgPin_1_AP, DSP_MARKER_ALL));
    NEGATIVE (DSP.GetMarkerState(awgPin_1_AP, DSP_MARKER_1));
    NEGATIVE (DSP.GetMarkerState(awgPin_1_AP, DSP_MARKER_2));

    // PinML
    UnsignedM2D MyPinMLData (100, 0);
    UnsignedM2D MyPinMLData2(allPins.GetNumPins(), 1), SimPinMLData2(allPins.GetNumPins(), 1);
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, MyPinMLData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyPinMLData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyPinMLData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyPinMLData));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyPinMLData, true));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyPinMLData, true));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyPinMLData, true));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyPinMLData, false));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyPinMLData, false));
    NEGATIVE (DSP.LoadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyPinMLData, false));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, MyPinMLData2, SimPinMLData2));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, DSP_MARKER_1, MyPinMLData2, SimPinMLData2));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, DSP_MARKER_2, MyPinMLData2, SimPinMLData2));
    NEGATIVE (DSP.ReadMarkers("MyWaveform", allPins, DSP_MARKER_ALL, MyPinMLData2, SimPinMLData2));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins, DSP_MARKER_1));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins, DSP_MARKER_2));
    NEGATIVE (DSP.ClearMarker("MyWaveform", allPins, DSP_MARKER_ALL));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    NEGATIVE (DSP.EnableMarker(allPins, DSP_MARKER_1));
    NEGATIVE (DSP.EnableMarker(allPins, DSP_MARKER_2));
    NEGATIVE (DSP.EnableMarker(allPins, DSP_MARKER_ALL));
    NEGATIVE (DSP.DisableMarker(allPins, DSP_MARKER_1));
    NEGATIVE (DSP.DisableMarker(allPins, DSP_MARKER_2));
    NEGATIVE (DSP.DisableMarker(allPins, DSP_MARKER_ALL));
    NEGATIVE (DSP.GetMarkerState(allPins, DSP_MARKER_1));
    NEGATIVE (DSP.GetMarkerState(allPins, DSP_MARKER_2));

    // ---- Waveforms ----
    subTestHeader("Waveforms");
    FloatM1D normalizedData(100, 0.0), samples(100, 0.0);

    // LoadWaveform
    VERBOSE (DSP.DefineSineWaveform("MySineWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    NEGATIVE (DSP.LoadWaveform("MySineWaveform", true));
    NEGATIVE (DSP.LoadWaveform("MySineWaveform", samples));
    NEGATIVE (DSP.LoadWaveform("MySineWaveform", samples, true));
    NEGATIVE (DSP.LoadWaveform("MySineWaveform", allPins, samples));
    NEGATIVE (DSP.LoadWaveform("MySineWaveform", allPins, samples, true));
    VERBOSE  (DSP.DeleteWaveform("MySineWaveform"));
    VERBOSE (DSP.DefineSineWaveform("MySineWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000));
    NEGATIVE (DSP.LoadWaveform("MySineWaveform", awgPin_1_AP, samples));
    NEGATIVE (DSP.LoadWaveform("MySineWaveform", awgPin_1_AP, samples, true));
    VERBOSE  (DSP.DeleteWaveform("MySineWaveform"));

    VERBOSE  (DSP.DefineWaveform        ("MyNormalizedWaveform", allPins));
    NEGATIVE (DSP.LoadNormalizedWaveform("MyNormalizedWaveform", normalizedData));
    NEGATIVE (DSP.LoadNormalizedWaveform("MyNormalizedWaveform", normalizedData, true));
    NEGATIVE (DSP.LoadNormalizedWaveform("MyNormalizedWaveform", allPins, normalizedData));
    NEGATIVE (DSP.LoadNormalizedWaveform("MyNormalizedWaveform", allPins, normalizedData, true));
    VERBOSE  (DSP.DeleteWaveform("MyNormalizedWaveform"));
    VERBOSE  (DSP.DefineWaveform        ("MyNormalizedWaveform", awgPin_1_AP));
    NEGATIVE (DSP.LoadNormalizedWaveform("MyNormalizedWaveform", awgPin_1_AP, normalizedData));
    NEGATIVE (DSP.LoadNormalizedWaveform("MyNormalizedWaveform", awgPin_1_AP, normalizedData, false));
    VERBOSE  (DSP.DeleteWaveform("MyNormalizedWaveform"));

    // PinM DefineWaveform
    VERBOSE  (DSP.DefineWaveform ("MyWaveform", awgPin_1_AP));
    VERBOSE  (DSP.Select         ("MyWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare()); // error for DefineWaveform()
    VERBOSE  (DSP.DeleteWaveform("MyWaveform"));
    // PinML DefineWaveform
    VERBOSE  (DSP.DefineWaveform ("MyWaveform", allPins));
    VERBOSE  (DSP.Select         ("MyWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for DefineWaveform()
    VERBOSE  (DSP.DeleteWaveform("MyWaveform"));

    // PinM DefineComplexWaveform
    VERBOSE  (DSP.DefineComplexWaveform("MyComplexWaveform", awgPin_1_AP));
    VERBOSE  (DSP.Select               ("MyComplexWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare()); // error for DefineComplexWaveform
    VERBOSE  (DSP.DeleteWaveform("MyComplexWaveform"));
    // PinML DefineComplexWaveform
    VERBOSE  (DSP.DefineComplexWaveform("MyComplexWaveform", allPins));
    VERBOSE  (DSP.Select               ("MyComplexWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for DefineComplexWaveform
    VERBOSE  (DSP.DeleteWaveform("MyComplexWaveform"));

    // PinM DefineNullWaveform
    VERBOSE  (DSP.DefineNullWaveform("MyNullWaveform", awgPin_1_AP, 100e6));
    VERBOSE  (DSP.Select            ("MyNullWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare()); // error for DefineNullWaveform()
    VERBOSE  (DSP.DeleteWaveform("MyNullWaveform"));
    // PinML DefineNullWaveform
    VERBOSE  (DSP.DefineNullWaveform("MyNullWaveform", allPins, 100e6));
    VERBOSE  (DSP.Select            ("MyNullWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for DefineNullWaveform()
    VERBOSE  (DSP.DeleteWaveform("MyNullWaveform"));

    // PinM DefineRampWaveform
    VERBOSE  (DSP.DefineRampWaveform("MyRampWaveform", awgPin_1_AP, 0.01, 5.0, 1024));
    VERBOSE  (DSP.Select            ("MyRampWaveform", awgPin_1_AP)); // no error
    NEGATIVE (DSP.Prepare()); // error for DefineRampWaveform()
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.01, DSP.GetRampStartLevel("MyRampWaveform"), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 5.0, DSP.GetRampStopLevel ("MyRampWaveform"), delta));
    VERBOSE  (DSP.DeleteWaveform("MyRampWaveform"));
    // PinML DefineRampWaveform
    VERBOSE  (DSP.DefineRampWaveform("MyRampWaveform", allPins, 0.01, 5.0, 1024));
    VERBOSE  (DSP.Select            ("MyRampWaveform", allPins)); // no error
    NEGATIVE (DSP.Prepare()); // error for DefineRampWaveform()
    VERBOSE_CHECK (checkClose(allPins, 0.01, DSP.GetRampStartLevel("MyRampWaveform"), delta));
    VERBOSE_CHECK (checkClose(allPins, 5.0, DSP.GetRampStopLevel ("MyRampWaveform"), delta));
    VERBOSE  (DSP.DeleteWaveform("MyRampWaveform"));

    // PinM DefineTriangleWaveform
    VERBOSE  (DSP.DefineTriangleWaveform("MyTriangleWaveform", awgPin_1_AP, 0.01, 5.0, 256));
    VERBOSE  (DSP.Select                ("MyTriangleWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare()); // error for DefineTriangleWaveform()
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 5.0, DSP.GetTrianglePeakLevel ("MyTriangleWaveform"), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.01, DSP.GetTriangleStartLevel("MyTriangleWaveform"), delta));
    VERBOSE  (DSP.DeleteWaveform("MyTriangleWaveform"));
    // PinML DefineTriangleWaveform
    VERBOSE  (DSP.DefineTriangleWaveform("MyTriangleWaveform", allPins, 0.01, 5.0, 256));
    VERBOSE  (DSP.Select                ("MyTriangleWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for DefineTriangleWaveform()
    VERBOSE_CHECK (checkClose(allPins, 5.0, DSP.GetTrianglePeakLevel ("MyTriangleWaveform"), delta));
    VERBOSE_CHECK (checkClose(allPins, 0.01, DSP.GetTriangleStartLevel("MyTriangleWaveform"), delta));
    VERBOSE  (DSP.DeleteWaveform("MyTriangleWaveform"));

    // SetPoints and SetLoopCount
    VERBOSE  (DSP.DefineSineWaveform("MyWaveform", allPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE  (DSP.SetPoints("MyWaveform", 1000));
    VERBOSE  (DSP.SetLoopCount("MyWaveform", 23));
    VERBOSE  (DSP.Select("MyWaveform", allPins));
    NEGATIVE (DSP.Prepare()); // error for SetPoints() and SetLoopCount()
    VERBOSE_CHECK (checkEqual(allPins, 1000, DSP.GetPoints("MyWaveform")));
    VERBOSE_CHECK (checkEqual(allPins, 23, DSP.GetLoopCount("MyWaveform")));
    VERBOSE (DSP.DeleteWaveform("MyWaveform"));

    // SetStaticDCOutputOnStop
    NEGATIVE (DSP.SetStaticDCOutputOnStop(allPins, 0.5));
    NEGATIVE (DSP.SetStaticDCOutputOnStop(awgPin_1_AP, 0.5));

    // ---- DCTM ----
    subTestHeader("DCTM");
    // PinM
    NEGATIVE (DSP.SetConfiguration(awgPin_1_AP, DSP_CONFIG_DIRECT));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetConfiguration(awgPin_1_AP)));
    NEGATIVE (DSP.SetConfiguration(awgPin_1_AP, DSP_CONFIG_NULL));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetConfiguration(awgPin_1_AP)));
    NEGATIVE (DSP.SetFunction(awgPin_1_AP, DSP_FUNCTION_AC));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetFunction(awgPin_1_AP)));
    NEGATIVE (DSP.SetFunction(awgPin_1_AP, DSP_FUNCTION_DC));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, DSP.GetFunction(awgPin_1_AP)));
    // PinML
    NEGATIVE (DSP.SetConfiguration(allPins, DSP_CONFIG_DIRECT));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConfiguration(allPins)));
    NEGATIVE (DSP.SetConfiguration(allPins, DSP_CONFIG_NULL));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetConfiguration(allPins)));
    NEGATIVE (DSP.SetFunction(allPins, DSP_FUNCTION_AC));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetFunction(allPins)));
    NEGATIVE (DSP.SetFunction(allPins, DSP_FUNCTION_DC));
    VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetFunction(allPins)));

    // ExecuteDCSrcCal does not reach physical driver on sim, see SPR174357
    BoolM1D result;
    NEGATIVE (DSP.ExecuteDCSrcCal(allPins, result)); 
    NEGATIVE (DSP.ExecuteDCSrcCal(awgPin_1_AP, result));
} // TEST(InvalidProperties)
#endif

#ifdef TEST_INVALID_PARAMETERS
TEST(InvalidParameters)
{
  PrintTestName();
  PinML allPins ("allDspPins");
  UnitTestSetupObjects setupObjects("SyncTable1");
  CHECK(setupObjects.Valid());

  // ---- Connect ----
  subTestHeader("Connections");
  // PinM - Invalid Path
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_COAX1, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_COAX1, DSP_MODE_DIFF));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_COAX2, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_COAX2, DSP_MODE_DIFF));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_COAX3, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_COAX3, DSP_MODE_DIFF));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_IF, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_IF, DSP_MODE_DIFF));
  // PinML - Invalid Path
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_COAX1, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_COAX1, DSP_MODE_DIFF));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_COAX2, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_COAX2, DSP_MODE_DIFF));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_COAX3, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_COAX3, DSP_MODE_DIFF));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_IF, DSP_MODE_SE));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_IF, DSP_MODE_DIFF));

  // PinM - Invalid Mode
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE_REMOTE));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE_SHORTED));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF_SHORTED));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF_AC));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF));
  // PinML - Invalid Mode
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_SE_REMOTE));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_SE_SHORTED));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_DIFF_REMOTE));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_DIFF_SHORTED));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_DIFF_AC));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_PSEUDO_DIFF));

  // PinM - Invalid Method
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE, CONNECT_ADD));
  NEGATIVE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF, CONNECT_ADD));
  // PinML - Invalid Method
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_SE, CONNECT_ADD));
  NEGATIVE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_DIFF, CONNECT_ADD));

  // PinM
  NEGATIVE (DSP.Disconnect(awgPin_1_AP, DSP_TO_COAX1));
  NEGATIVE (DSP.Disconnect(awgPin_1_AP, DSP_TO_COAX2));
  NEGATIVE (DSP.Disconnect(awgPin_1_AP, DSP_TO_COAX3));
  NEGATIVE (DSP.Disconnect(awgPin_1_AP, DSP_TO_IF));
  // PinML
  NEGATIVE (DSP.Disconnect(awgPin_12_AP, DSP_TO_COAX1));
  NEGATIVE (DSP.Disconnect(awgPin_12_AP, DSP_TO_COAX2));
  NEGATIVE (DSP.Disconnect(awgPin_12_AP, DSP_TO_COAX3));
  NEGATIVE (DSP.Disconnect(awgPin_12_AP, DSP_TO_IF));

  // PinM
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(awgPin_1_AP, DSP_TO_ABUS)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(awgPin_1_AP, DSP_TO_COAX1)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(awgPin_1_AP, DSP_TO_COAX2)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(awgPin_1_AP, DSP_TO_COAX3)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectMode(awgPin_1_AP, DSP_ABUS_TO_DUT)));
  // PinML
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectMode(awgPin_12_AP, DSP_TO_ABUS)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectMode(awgPin_12_AP, DSP_TO_COAX1)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectMode(awgPin_12_AP, DSP_TO_COAX2)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectMode(awgPin_12_AP, DSP_TO_COAX3)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectMode(awgPin_12_AP, DSP_ABUS_TO_DUT)));

  // PinM
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(awgPin_1_AP, DSP_TO_ABUS)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(awgPin_1_AP, DSP_TO_COAX1)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(awgPin_1_AP, DSP_TO_COAX2)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(awgPin_1_AP, DSP_TO_COAX3)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetConnectState(awgPin_1_AP, DSP_ABUS_TO_DUT)));
  // PinML
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectState(awgPin_12_AP, DSP_TO_ABUS)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectState(awgPin_12_AP, DSP_TO_COAX1)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectState(awgPin_12_AP, DSP_TO_COAX2)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectState(awgPin_12_AP, DSP_TO_COAX3)));
  VERBOSE_CHECK (checkEqual(awgPin_12_AP, intVoidValue, DSP.GetConnectState(awgPin_12_AP, DSP_ABUS_TO_DUT)));

  // ---- Sampling Clocks ----
  subTestHeader("Sampling clocks");
  // PinM
  NEGATIVE (DSP.SetClockReference(awgPin_1_AP, DSP_CLOCK_REF_DDS1));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(awgPin_1_AP)));
  NEGATIVE (DSP.SetClockReference(awgPin_1_AP, DSP_CLOCK_REF_DDS2));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(awgPin_1_AP)));
  NEGATIVE (DSP.SetClockSource(awgPin_1_AP, DSP_CLOCK_DUT));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(awgPin_1_AP)));
  NEGATIVE (DSP.SetClockSource(awgPin_1_AP, DSP_CLOCK_EXTERNAL));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(awgPin_1_AP)));
  NEGATIVE (DSP.SetClockSource(awgPin_1_AP, DSP_CLOCK_SYNCBUS));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(awgPin_1_AP)));
  NEGATIVE (DSP.SetClockSource(awgPin_1_AP, DSP_CLOCK_AWG));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(awgPin_1_AP)));
  // PinML
  NEGATIVE (DSP.SetClockReference(awgPin_12_AP, DSP_CLOCK_REF_DDS1));
  VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(allPins)));
  NEGATIVE (DSP.SetClockReference(allPins, DSP_CLOCK_REF_DDS2));
  VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(allPins)));
  NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_DUT));
  VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));
  NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_EXTERNAL));
  VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));
  NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_SYNCBUS));
  VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));
  NEGATIVE (DSP.SetClockSource(allPins, DSP_CLOCK_AWG));
  VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));

  // ---- Common Mode Offset ----
  subTestHeader("Common Mode Offset");
  NEGATIVE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_DUT_REF));
  NEGATIVE (DSP.SetOffsetMode(allPins, DSP_OFFSET_DUT_REF));

  // ---- Triggers ----
  subTestHeader("Triggers");
  // PinM - Unsupported event
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_HIGH));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_LOW));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_FALLING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_HIGH));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_LOW));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_FALLING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
  // PinM - Unsupported type
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_STEP,     "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_STOP,     "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_1, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_2, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_LOOP,     "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START_TOGETHER,    "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_AWG_START, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NONE,      "mySyncRef1", DSP_TRIGGER_RISING));
  // PinM - Undefined syncref
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START,  "noneSyncRef", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT,   "noneSyncRef", DSP_TRIGGER_RISING));

  // PinML - Unsupported event
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_HIGH));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_LOW));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_FALLING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,    "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_HIGH));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_LOW));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_FALLING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,     "mySyncRef1", DSP_TRIGGER_ANY_EDGE));
  // PinML - Unsupported type
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STEP,     "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_STOP,     "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_1, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_MARKER_2, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_LOOP,     "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START_TOGETHER,    "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_AWG_START, "mySyncRef1", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NONE,      "mySyncRef1", DSP_TRIGGER_RISING));
  // PinML - Undefined syncref
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_START,  "noneSyncRef", DSP_TRIGGER_RISING));
  NEGATIVE (DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT,   "noneSyncRef", DSP_TRIGGER_RISING));

  // PinM
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_STEP));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_STOP));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_1));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_MARKER_2));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_LOOP));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_ENVELOPE_DETECTOR));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_START_TOGETHER));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_AWG_START));
  NEGATIVE (DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_NONE));
  // PinML
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_STEP));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_STOP));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_MARKER_1));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_MARKER_2));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_LOOP));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_ENVELOPE_DETECTOR));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_START_TOGETHER));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_AWG_START));
  NEGATIVE (DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NONE));

  // PinM
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerConnectState(awgPin_1_AP, DSP_TRIGGER_LOOP)));
  // PinML
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerConnectState(allPins, DSP_TRIGGER_LOOP)));

  // PinM
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(awgPin_1_AP, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(awgPin_1_AP, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(awgPin_1_AP, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(awgPin_1_AP, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerEvent(awgPin_1_AP, DSP_TRIGGER_LOOP)));
  // PinML
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerEvent(allPins, DSP_TRIGGER_LOOP)));

  // PinM
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(awgPin_1_AP, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(awgPin_1_AP, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(awgPin_1_AP, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(awgPin_1_AP, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK (checkEqual(awgPin_1_AP, intVoidValue, (IntM)DSP.GetTriggerSource(awgPin_1_AP, DSP_TRIGGER_LOOP)));
  // PinML
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK (checkEqual(allPins, intVoidValue, DSP.GetTriggerSource(allPins, DSP_TRIGGER_LOOP)));

  // PinM
  VERBOSE_CHECK(checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK(checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK(checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK(checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK(checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef(awgPin_1_AP, DSP_TRIGGER_LOOP)));
  // PinML
  VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_STEP)));
  VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_STOP)));
  VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_MARKER_1)));
  VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_MARKER_2)));
  VERBOSE_CHECK(checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef(allPins, DSP_TRIGGER_LOOP)));
} // TEST(InvalidParameters)
#endif

#ifdef TEST_CONSTRAINTS
TEST(Constraints)
{
    PrintTestName();
    PinML allPins("allDspPins");
    PinML awg78("awg7+awg8");
    PinML awg14("awg1+awg4");
    PinML awg23("awg2+awg3");

    // Set DUT impedance to HiZ ohm
    VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));

    // DUT Impedance
    double expectedMinImpedance(+1.0), expectedMaxImpedance(DBL_MAX);
    FloatS1D minImpedance, maxImpedance;
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_DUT_IMPEDANCE, maxImpedance, minImpedance));
    VERBOSE_CHECK (checkClose(allPins, expectedMinImpedance, minImpedance, delta));
    VERBOSE_CHECK (checkClose(allPins, expectedMaxImpedance, maxImpedance, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_DUT_IMPEDANCE, maxImpedance, minImpedance));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMinImpedance, minImpedance, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMaxImpedance, maxImpedance, delta));

    // Static DC Output
    double expectedMinDcOutput(-0.650), expectedMaxDcOutput(+0.650);
    FloatS1D minDcOutput, maxDcOutput; // does not return PT constraints because HW constraints are tighter
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_STATIC_DC_OUTPUT, maxDcOutput, minDcOutput));
    VERBOSE_CHECK (checkClose(allPins, expectedMinDcOutput, minDcOutput, delta));
    VERBOSE_CHECK (checkClose(allPins, expectedMaxDcOutput, maxDcOutput, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_STATIC_DC_OUTPUT, maxDcOutput, minDcOutput));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMinDcOutput, minDcOutput, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMaxDcOutput, maxDcOutput, delta));

    // Range
    double expectedMinRange(-1.0), expectedMaxRange(1.0);
    FloatS1D minRange, maxRange;
    VERBOSE (DSP.GetConstraints(allPins, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(allPins, expectedMinRange, minRange, delta));
    VERBOSE_CHECK (checkClose(allPins, expectedMaxRange, maxRange, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMinRange, minRange, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMaxRange, maxRange, delta));

    // Offset
    double expectedMinOffset    (-1.2),   expectedMaxOffset     (3.3);
    double expectedPTMinOffset  (-1.0),   expectedPTMaxOffset   (3.0);
    FloatS1D minOffset, maxOffset;
    VERBOSE (DSP.GetConstraints(allPins - awg78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(allPins - awg78, expectedMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(allPins - awg78, expectedMaxOffset, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(awg78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(awg78, expectedPTMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(awg78, expectedPTMaxOffset, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(awgPin_1_AP, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AP, expectedMaxOffset, maxOffset, delta));

    // Change the DUT Impedance to 50 ohms
    double imp50factor = 50.0 / (50.0 + 50.0);
    VERBOSE (DSP.SetDUTImpedance(awg14, 50.0)); // Set DUT impedance to 50 ohm
    // Validate effect of DUT Impedance on DSP_CONSTR_OFFSET
    VERBOSE (DSP.GetConstraints(awg14, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(awg14, expectedMinOffset*imp50factor, minOffset, delta));
    VERBOSE_CHECK (checkClose(awg14, expectedMaxOffset*imp50factor, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(allPins - awg14 - awg78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg78, expectedMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg78, expectedMaxOffset, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(awg78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(awg78, expectedPTMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(awg78, expectedPTMaxOffset, maxOffset, delta));
    // Validate effect of DUT Impedance on DSP_CONSTR_STATIC_DC_OUTPUT
    VERBOSE (DSP.GetConstraints(awg14, DSP_CONSTR_STATIC_DC_OUTPUT, maxDcOutput, minDcOutput));
    VERBOSE_CHECK (checkClose(awg14, expectedMinDcOutput*imp50factor, minDcOutput, delta));
    VERBOSE_CHECK (checkClose(awg14, expectedMaxDcOutput*imp50factor, maxDcOutput, delta));
    VERBOSE (DSP.GetConstraints(allPins - awg14, DSP_CONSTR_STATIC_DC_OUTPUT, maxDcOutput, minDcOutput));
    VERBOSE_CHECK (checkClose(allPins - awg14, expectedMinDcOutput, minDcOutput, delta));
    VERBOSE_CHECK (checkClose(allPins - awg14, expectedMaxDcOutput, maxDcOutput, delta));
    // Validate effect of DUT Impedance on DSP_CONSTR_RANGE
    VERBOSE (DSP.GetConstraints(awg14, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(awg14, expectedMinRange*imp50factor, minRange, delta));
    VERBOSE_CHECK (checkClose(awg14, expectedMaxRange*imp50factor, maxRange, delta));
    VERBOSE (DSP.GetConstraints(allPins - awg14, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(allPins - awg14, expectedMinRange, minRange, delta));
    VERBOSE_CHECK (checkClose(allPins - awg14, expectedMaxRange, maxRange, delta));

    // Change the DUT Impedance to 100 ohms
    double imp100factor = 100.0 / (100.0 + 50.0);
    VERBOSE (DSP.SetDUTImpedance(awg23, 100.0)); // Set DUT impedance to 100 ohm
    // Validate effect of DUT Impedance on DSP_CONSTR_OFFSET
    VERBOSE (DSP.GetConstraints(awg23, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(awg23, expectedMinOffset*imp100factor, minOffset, delta));
    VERBOSE_CHECK (checkClose(awg23, expectedMaxOffset*imp100factor, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(awg14, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(awg14, expectedMinOffset*imp50factor, minOffset, delta));
    VERBOSE_CHECK (checkClose(awg14, expectedMaxOffset*imp50factor, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(allPins - awg14 - awg23 - awg78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg23 - awg78, expectedMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg23 - awg78, expectedMaxOffset, maxOffset, delta));
    VERBOSE (DSP.GetConstraints(awg78, DSP_CONSTR_OFFSET, maxOffset, minOffset));
    VERBOSE_CHECK (checkClose(awg78, expectedPTMinOffset, minOffset, delta));
    VERBOSE_CHECK (checkClose(awg78, expectedPTMaxOffset, maxOffset, delta));
    // Validate effect of DUT Impedance on DSP_CONSTR_STATIC_DC_OUTPUT
    VERBOSE (DSP.GetConstraints(awg23, DSP_CONSTR_STATIC_DC_OUTPUT, maxDcOutput, minDcOutput));
    VERBOSE_CHECK (checkClose(awg23, expectedMinDcOutput*imp100factor, minDcOutput, delta));
    VERBOSE_CHECK (checkClose(awg23, expectedMaxDcOutput*imp100factor, maxDcOutput, delta));
    VERBOSE (DSP.GetConstraints(awg14, DSP_CONSTR_STATIC_DC_OUTPUT, maxDcOutput, minDcOutput));
    VERBOSE_CHECK (checkClose(awg14, expectedMinDcOutput*imp50factor, minDcOutput, delta));
    VERBOSE_CHECK (checkClose(awg14, expectedMaxDcOutput*imp50factor, maxDcOutput, delta));
    VERBOSE (DSP.GetConstraints(allPins - awg14 - awg23, DSP_CONSTR_STATIC_DC_OUTPUT, maxDcOutput, minDcOutput));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg23, expectedMinDcOutput, minDcOutput, delta));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg23, expectedMaxDcOutput, maxDcOutput, delta));
    // Validate effect of DUT Impedance on DSP_CONSTR_RANGE
    VERBOSE (DSP.GetConstraints(awg23, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(awg23, expectedMinRange*imp100factor, minRange, delta));
    VERBOSE_CHECK (checkClose(awg23, expectedMaxRange*imp100factor, maxRange, delta));
    VERBOSE (DSP.GetConstraints(awg14, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(awg14, expectedMinRange*imp50factor, minRange, delta));
    VERBOSE_CHECK (checkClose(awg14, expectedMaxRange*imp50factor, maxRange, delta));
    VERBOSE (DSP.GetConstraints(allPins - awg14 - awg23, DSP_CONSTR_RANGE, maxRange, minRange));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg23, expectedMinRange, minRange, delta));
    VERBOSE_CHECK (checkClose(allPins - awg14 - awg23, expectedMaxRange, maxRange, delta));

    // Reset DUT impedance to HiZ ohm
    VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
} // TEST(Constraints)
#endif


#ifdef TEST_CONNECT_NEGATIVE
TEST(ConnectInvalidParams)
{
    PrintTestName();

    // incorrect pin types - DUT mode
    NEGATIVE (DSP.Connect(awgPin_1_ALTP, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_ALTN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCM2, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCMALT, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1+awgPin_1_VCMALT, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_ALTP, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_BN+awgPin_1_ALTN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_ALTP, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_ALTN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCM2, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCMALT, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1+awgPin_1_VCMALT, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_ALTP, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_BN+awgPin_1_ALTN, DSP_TO_DUT, DSP_MODE_DIFF));
    // incorrect pin types - Loopback mode
    NEGATIVE (DSP.Connect(awgPin_1_ALTP, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_ALTN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCM2, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCMALT, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1+awgPin_1_VCMALT, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_ALTP, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_BN+awgPin_1_ALTN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_ALTP, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_ALTN, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCM2, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCMALT, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_VCM1+awgPin_1_VCMALT, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_ALTP, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_BN+awgPin_1_ALTN, DSP_LOOPBACK, DSP_MODE_DIFF));

    // invalid pin pairs - SE, to DUT
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_AN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_BP+awgPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BP, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AN+awgPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AN+awgPin_1_BP, DSP_TO_DUT, DSP_MODE_SE));

    // invalid pin pairs - SE, Loopback
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_AN+digPin_1_AP+digPin_1_AN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_BP+awgPin_1_BN+digPin_1_BP+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BP+digPin_1_AP+digPin_1_BP, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AN+awgPin_1_BN+digPin_1_AN+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BN+digPin_1_AP+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE (DSP.Connect(awgPin_1_AN+awgPin_1_BP+digPin_1_AN+digPin_1_BP, DSP_LOOPBACK, DSP_MODE_SE));

    // invalid pin pairs - DIFF, to DUT
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_AN+awgPin_1_BP+awgPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BP, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AN+awgPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_BP+awgPin_1_AN, DSP_TO_DUT, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));

    // invalid pin pairs - DIFF, Loopback
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_AN+awgPin_1_BP+awgPin_1_BN+digPin_1_AP+digPin_1_AN+digPin_1_BP+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BP+digPin_1_AP+digPin_1_BP, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AN+awgPin_1_BN+digPin_1_AN+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_BP+awgPin_1_AN+digPin_1_BP+digPin_1_AN, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE (DSP.Connect(awgPin_1_AP+awgPin_1_BN+digPin_1_AP+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
} // TEST(ConnectInvalidParams)

TEST(ConnectLoopback_InvalidOrder)
{
    PrintTestName();

    subTestHeader("Connect DIG LB while AWG is not connected in LB mode");

    // AWG is disconnected
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    NEGATIVE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));   // single-ended
    NEGATIVE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF)); // differential
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // AWG is in DSP_TO_DUT
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    NEGATIVE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // AWG is DSP_LOOPBACK but wrong pin
    VERBOSE(DSP.Connect(awgPin_1_AN, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // AWG is DSP_LOOPBACK but wrong mode (diff)
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // AWG is DSP_LOOPBACK but wrong mode (single-ended)
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // AWG is DSP_LOOPBACK but wrong pin and mode
    VERBOSE(DSP.Connect(awgPin_1_AN, DSP_LOOPBACK, DSP_MODE_DIFF));
    NEGATIVE(DSP.Connect(digPin_1_BP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    subTestHeader("Disconnect AWG LB while DIG is connected LB");

    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Disconnect AWG LB while DIG is still connected
    NEGATIVE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Connect AWG DSP_TO_DUT while DIG is in LB
    NEGATIVE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Connect AWG LB DIFF while DIG is in LB SE
    NEGATIVE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Connect AWG LB while DIG is in LB with a different pin
    NEGATIVE(DSP.Connect(awgPin_1_BN, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Connect AWG to ALT while DIG is in LB
    NEGATIVE(MATRIX.Connect(awgPin_1_AP, awgPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Connect AWG to ALT while DIG is in LB (reverse pin order)
    NEGATIVE(MATRIX.Connect(awgPin_1_ALTP, awgPin_1_AP, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Initialize AWG while DIG is in LB
    NEGATIVE(DSP.Initialize(awgPin_1_AP));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE(DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Connect AWG in LB SE while DIG is in LB DIFF
    NEGATIVE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK)));

    // Connect AWG LB while DIG is in LB with a different pin
    NEGATIVE(DSP.Connect(awgPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Connect both awg/dig 1/2, then attempt to connect awg2 to DUT without dig2
    VERBOSE(DSP.Connect(awgPin_1_AP+digPin_1_AP+awgPin_2_AP+digPin_2_AP, DSP_LOOPBACK, DSP_MODE_SE));
    NEGATIVE(DSP.Connect(digPin_1_AP+awgPin_1_AP+awgPin_2_AP, DSP_TO_DUT, DSP_MODE_SE)); // error for awg2 without dig2
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));

    // Switch from SE to DIFF together but different channel
    NEGATIVE(DSP.Connect(awgPin_1_AP+awgPin_2_AP+digPin_2_AP, DSP_LOOPBACK, DSP_MODE_DIFF)); // error for switching awg1 leaving dig1
    VERBOSE(DSP.Disconnect(awgPin_1_AP+awgPin_2_AP+digPin_1_AP+digPin_2_AP, DSP_LOOPBACK, true)); // disconnect both together
    VERBOSE_CHECK(checkEqual(awgPin_1_AP+awgPin_2_AP+digPin_1_AP+digPin_2_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP+awgPin_2_AP+digPin_1_AP+digPin_2_AP, DSP_LOOPBACK)));

    NEGATIVE(DSP.Connect(awgPin_1_AP+digPin_2_AP, DSP_LOOPBACK, DSP_MODE_DIFF)); // error for dig2 without awg2
    NEGATIVE(DSP.Connect(awgPin_1_AP+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF)); // error for dig1bn without awg1bn

    VERBOSE(DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
}
#endif


#ifdef TEST_CONNECT
TEST(Connect)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // Simple PinM test
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect one diff mode, verify both P+N are connected
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, CONNECT_ON, DSP.GetConnectState(awgPin_1_A, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_A, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(awgPin_1_A, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, CONNECT_OFF, DSP.GetConnectState(awgPin_1_A, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect P+N diff mode, disconnect one
    VERBOSE (DSP.Connect(awgPin_1_A, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, CONNECT_ON, DSP.GetConnectState(awgPin_1_A, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_A, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Verify that last one wins in SE mode
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(awgPin_1_AN, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(awgPin_1_BP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_BP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(awgPin_1_BN, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);

    VERBOSE (DSP.Disconnect(awgPin_1_BN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Verify that last one wins in DIFF mode
    VERBOSE (DSP.Connect(awgPin_1_AP+awgPin_1_AN, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    VERBOSE (DSP.Connect(awgPin_1_BP+awgPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Disconnect(awgPin_1_BP+awgPin_1_BN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect two pins SE, disconnect one at a time
    VERBOSE (DSP.Connect(awgPin_12_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_12_AP, CONNECT_ON, DSP.GetConnectState(awgPin_12_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_12_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_12_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(awgPin_2_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_2_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_2_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_2_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_2_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(awgPin_2_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_2_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_2_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_2_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect pins on all 8 channels (2 sites) and verify connection
    VERBOSE (DSP.Connect(allChannelsAwg, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(allChannelsAwg, CONNECT_ON, DSP.GetConnectState(allChannelsAwg, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(allChannelsAwg, DSP_MODE_SE, DSP.GetConnectMode(allChannelsAwg, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsAwg, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);

    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_2_AN, CONNECT_ON, DSP.GetConnectState(awgPin_2_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_3_BP, CONNECT_ON, DSP.GetConnectState(awgPin_3_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_4_BN, CONNECT_ON, DSP.GetConnectState(awgPin_4_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_5_AP, CONNECT_ON, DSP.GetConnectState(awgPin_5_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_6_AN, CONNECT_ON, DSP.GetConnectState(awgPin_6_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_7_BP, CONNECT_ON, DSP.GetConnectState(awgPin_7_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_8_BN, CONNECT_ON, DSP.GetConnectState(awgPin_8_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(allChannelsAwg, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(allChannelsAwg, CONNECT_OFF, DSP.GetConnectState(allChannelsAwg, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsAwg,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect pins on all 8 channels differentially
    VERBOSE (DSP.Connect(allChannelsAwg, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(allChannelsAwgDiff, CONNECT_ON, DSP.GetConnectState(allChannelsAwgDiff, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(allChannelsAwgDiff, DSP_MODE_DIFF, DSP.GetConnectMode(allChannelsAwgDiff, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsAwgDiff,  DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_2_AN, CONNECT_ON, DSP.GetConnectState(awgPin_2_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_3_BP, CONNECT_ON, DSP.GetConnectState(awgPin_3_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_4_BN, CONNECT_ON, DSP.GetConnectState(awgPin_4_BN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_5_AP, CONNECT_ON, DSP.GetConnectState(awgPin_5_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_6_AN, CONNECT_ON, DSP.GetConnectState(awgPin_6_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_7_BP, CONNECT_ON, DSP.GetConnectState(awgPin_7_BP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_8_BN, CONNECT_ON, DSP.GetConnectState(awgPin_8_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(allChannelsAwg, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(allChannelsAwgDiff, CONNECT_OFF, DSP.GetConnectState(allChannelsAwgDiff, DSP_TO_DUT)));
    CHECK_REGISTER(allChannelsAwgDiff,  DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
}
#endif


#ifdef TEST_DISCONNECT
TEST(Disconnect)
{
    PrintTestName();
    VERBOSE (DSP.Disconnect(awgPin_1, DSP_TO_DUT));
    VERBOSE_CHECK (checkEqual(awgPin_1, CONNECT_OFF, DSP.GetConnectState(awgPin_1, DSP_TO_DUT)));

    subTestHeader("Disconnect No-Op");
    // Disconnect pins that are not connected (No-op)
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(awgPin_1_AN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(awgPin_1_BP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(awgPin_1_BN, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP_TO_DUT, then disconnect DSP_LOOPBACK, should be No Op
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true)); // No Op
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT))); // still connected
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP_LOOPBACK, then disconnect DSP_TO_DUT, should be No Op
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true)); // No Op
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP_TO_DUT, then disconnect ALT, should be No Op
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(MATRIX.Disconnect(awgPin_1_ALTP)); // No Op
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT))); // still connected
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then disconnect DSP_TO_DUT, should be No Op
    VERBOSE(MATRIX.Connect(awgPin_1_AP, awgPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, true)); // No Op
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP))); // still connected
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(MATRIX.Disconnect(awgPin_1_ALTP));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect DSP_LOOPBACK, then disconnect ALT, should be No Op
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(MATRIX.Disconnect(awgPin_1_ALTP)); // No Op
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Connect ALT, then disconnect LB, should be No Op
    VERBOSE(MATRIX.Connect(awgPin_1_AP, awgPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true)); // No Op
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP))); // still connected
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(MATRIX.Disconnect(awgPin_1_ALTP));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    subTestHeader("Disconnect InstrToMatrix=False"); // Disconnect the entire channel regardless of previous connection [IGNORED]
    // Connect DSP, then disconnect DSP
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // Connect DSP, then disconnect LB [no-op]
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    // Connect LB, then disconnect LB
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // Connect LB, then disconnect DSP [no-op]
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    // Connect ALT, then disconnect DSP [no-op]
    VERBOSE(MATRIX.Connect(awgPin_1_AP, awgPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    // Connect ALT, then disconnect LB [no-op]
    VERBOSE(MATRIX.Connect(awgPin_1_AP, awgPin_1_ALTP, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    // Connect DSP, then disconnect channel using different pin [no-op]
    VERBOSE(DSP.Connect(awgPin_1_BN, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(awgPin_1_BN, CONNECT_ON, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_BN, CONNECT_ON, DSP.GetConnectState(awgPin_1_BN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    // Connect LB, then disconnect channel using different pin [no-op]
    VERBOSE(DSP.Connect(awgPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK(checkEqual(awgPin_1_BN, CONNECT_ON, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_BN, CONNECT_ON, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    // Connect ALT, then disconnect channel using different pin [no-op]
    VERBOSE(MATRIX.Connect(awgPin_1_BN, awgPin_1_ALTN, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_BN, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_BN, awgPin_1_ALTN)));
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT, false));
    VERBOSE_CHECK(checkEqual(awgPin_1_BN, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_BN, awgPin_1_ALTN)));
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE(DSP.Disconnect(awgPin_1_BN, DSP_LOOPBACK, false));
    VERBOSE(MATRIX.Disconnect(awgPin_1_ALTN));

} // TEST(Disconnect)
#endif

#ifdef TEST_CONNECT_LOOPBACK_SIMPLE
TEST(ConnectLoopbackSimple)
{
    PrintTestName();

    // Loopback Mode SE
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Loopback Mode DIFF
    VERBOSE (DSP.Connect(awgPin_1_A, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_A, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, CONNECT_ON, DSP.GetConnectState(awgPin_1_A, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_A, CONNECT_ON, DSP.GetConnectState(digPin_1_A, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_A, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_A, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_A, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_A, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_A, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, CONNECT_OFF, DSP.GetConnectState(awgPin_1_A, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_A, CONNECT_OFF, DSP.GetConnectState(digPin_1_A, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // connect one pin diff, check both
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_A, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_A, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_A+digPin_1_A, CONNECT_OFF, DSP.GetConnectState(awgPin_1_A+digPin_1_A, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // connect both diff, disconnect one
    VERBOSE (DSP.Connect(awgPin_1_A, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_A, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Verify that last one wins in SE mode
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal hi relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK));
    VERBOSE (DSP.Connect(awgPin_1_AN, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AN, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal lo relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_AN, DSP_LOOPBACK));
    VERBOSE (DSP.Connect(awgPin_1_BP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_BP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_ON,  DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_BP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal hi relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (DSP.Disconnect(digPin_1_BP, DSP_LOOPBACK));
    VERBOSE (DSP.Connect(awgPin_1_BN, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_BN, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_ON,  DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, DSP_MODE_SE, DSP.GetConnectMode(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, DSP_MODE_SE, DSP.GetConnectMode(digPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    // verify that cal lo relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_BN, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_BN, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Verify that last one wins in DIFF mode
    VERBOSE (DSP.Connect(awgPin_1_AP+awgPin_1_AN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_AP+digPin_1_AN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_AP+digPin_1_AN, DSP_LOOPBACK));
    VERBOSE (DSP.Connect(awgPin_1_BP+awgPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_BP+digPin_1_BN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_ON,  DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_ON,  DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, DSP_MODE_DIFF, DSP.GetConnectMode(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, DSP_MODE_DIFF, DSP.GetConnectMode(digPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_BP+digPin_1_BN, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_BP+awgPin_1_BN, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_BN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_BN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BP, CONNECT_OFF, DSP.GetConnectState(digPin_1_BP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_BN, CONNECT_OFF, DSP.GetConnectState(digPin_1_BN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_BN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Connect all 8 channels LB mode and verify connection
    VERBOSE (DSP.Connect(allChannelsAwg, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(allChannelsDig, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(allChannelsAwg, CONNECT_ON,  DSP.GetConnectState(allChannelsAwg, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(allChannelsDig, CONNECT_ON,  DSP.GetConnectState(allChannelsDig, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(allChannelsAwg, DSP_MODE_SE, DSP.GetConnectMode(allChannelsAwg, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(allChannelsDig, DSP_MODE_SE, DSP.GetConnectMode(allChannelsDig, DSP_LOOPBACK)));
    CHECK_REGISTER(allChannelsAwg, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(allChannelsDig, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);

    VERBOSE (DSP.Disconnect(allChannelsDig, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(allChannelsAwg, CONNECT_ON,  DSP.GetConnectState(allChannelsAwg, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(allChannelsDig, CONNECT_OFF, DSP.GetConnectState(allChannelsDig, DSP_LOOPBACK)));
    CHECK_REGISTER(allChannelsAwg, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(allChannelsDig, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    VERBOSE (DSP.Disconnect(allChannelsAwg, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(allChannelsAwg, CONNECT_OFF, DSP.GetConnectState(allChannelsAwg, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(allChannelsDig, CONNECT_OFF, DSP.GetConnectState(allChannelsDig, DSP_LOOPBACK)));
    CHECK_REGISTER(allChannelsAwg, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(allChannelsDig, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectLoopbackSimple)
#endif

#ifdef TEST_CONNECT_LOOPBACK_COMPLEX
TEST(ConnectLoopbackComplex)
{
    PrintTestName();

    // Go from LB SE to DSP_TO_DUT SE, verify last one wins
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);

    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_TO_DUT, true));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Go from DSP_TO_DUT SE to LB SE, verify last one wins
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);

    // Go from DSP_TO_DUT SE to LB DIFF
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Go from DSP_TO_DUT DIFF to LB DIFF
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Go from DSP_TO_DUT DIFF to LB SE
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal hi relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Go from LB SE to DSP diff
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    // verify that cal hi relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Go from LB diff to DSP SE
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Go from LB diff to DSP diff
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    // verify that cal relays are opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);

    VERBOSE (DSP.Connect(digPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    // Go from LB mode to MATRIX connection, verify last one wins
    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    // verify that cal hi relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (MATRIX.Connect(digPin_1_AP, digPin_1_ALTP, false));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);

    VERBOSE (MATRIX.Connect(awgPin_1_AP, awgPin_1_ALTP, false));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
    // verify that cal relays are closed after LB disconnect
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (MATRIX.Disconnect(awgPin_1_ALTP+digPin_1_ALTP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Go from MATRIX connection to LB mode
    VERBOSE (MATRIX.Connect(awgPin_1_AP, awgPin_1_ALTP, false));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE (DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE (DSP.Connect(digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    // verify that cal hi relay is opened due to the LB connection
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

    VERBOSE (DSP.Disconnect(digPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE (DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK, true));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
} // TEST(ConnectLoopbackComplex)

TEST(ConnectLoopbackAwgAndDig)
{
    PrintTestName();

    // Valid loopback connections with awg+dig together
    VERBOSE(DSP.Connect(digPin_1_AP+awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);

    // change to loopback DIFF mode together
    VERBOSE(DSP.Connect(awgPin_1_AP+digPin_1_AN, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);

    // change to DSP_TO_DUT together
    VERBOSE(DSP.Connect(awgPin_1_AP+digPin_1_AN, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_ON,  DSP.GetConnectState(digPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AN, DSP_TO_DUT)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(awgPin_1_AN, CONNECT_OFF,  DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(digPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
    CHECK_REGISTER(awgPin_1_AN, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);

    // back to loopback
    VERBOSE(DSP.Connect(digPin_1_AP+awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);

    VERBOSE(DSP.Disconnect(awgPin_1_AP+digPin_1_AP, DSP_LOOPBACK, true)); // disconnect both together
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(awgPin_1_AN, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AN, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AN, CONNECT_OFF, DSP.GetConnectState(digPin_1_AN, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Valid initialize awg+dig together after a loopback connection
    VERBOSE(DSP.Connect(digPin_1_AP+awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);

    VERBOSE(DSP.Initialize(awgPin_1_AP+digPin_1_AP)); // Initialize both together
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK(checkEqual(digPin_1_AP, CONNECT_OFF, DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    CHECK_REGISTER(digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);

    // Valid switch both from loopback to ALT path
    VERBOSE(DSP.Connect(digPin_1_AP+awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(MATRIX.Connect(digPin_1_AP+awgPin_1_AP, digPin_1_ALTP+awgPin_1_ALTP, false)); // switch both to ALT path
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    // different order (alt first)
    VERBOSE(DSP.Connect(digPin_1_AP+awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(MATRIX.Connect(digPin_1_ALTP+awgPin_1_ALTP, digPin_1_AP+awgPin_1_AP, false)); // switch both to ALT path
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    // different order (awg first)
    VERBOSE(DSP.Connect(awgPin_1_AP+digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(MATRIX.Connect(awgPin_1_AP+digPin_1_AP, awgPin_1_ALTP+digPin_1_ALTP, false)); // switch both to ALT path
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    // different order (awg alt first)
    VERBOSE(DSP.Connect(awgPin_1_AP+digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(MATRIX.Connect(awgPin_1_ALTP+digPin_1_ALTP, awgPin_1_AP+digPin_1_AP, false)); // switch both to ALT path
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    // different order (awg alt & dig alt different order)
    VERBOSE(DSP.Connect(awgPin_1_AP+digPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE)); // connect awg/dig together
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON,  DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON,  DSP.GetConnectState(digPin_1_AP, DSP_LOOPBACK)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
    VERBOSE(MATRIX.Connect(awgPin_1_ALTP+digPin_1_AP, awgPin_1_AP+digPin_1_ALTP, false)); // switch both to ALT path
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_ON, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);

    VERBOSE(MATRIX.Disconnect(awgPin_1_ALTP+digPin_1_ALTP));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(awgPin_1_AP, awgPin_1_ALTP)));
    VERBOSE_CHECK (checkEqual(digPin_1_AP, CONNECT_OFF, MATRIX.GetConnectState(digPin_1_AP, digPin_1_ALTP)));
    CHECK_REGISTER(awgPin_1_AP+digPin_1_AP, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
}
#endif

#ifdef TEST_SAMPLING_CLOCKS
TEST(SamplingClocks)
{
    PrintTestName();
    PinML allPins("allAwg");
  
    // Clock source & clock reference
    // PinM
    VERBOSE (DSP.SetClockSource(awgPin_1_AP, DSP_CLOCK_INTERNAL));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_INTERNAL, DSP.GetClockSource(awgPin_1_AP)));
    VERBOSE (DSP.SetClockReference(awgPin_1_AP, DSP_CLOCK_REF_AUTO));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(awgPin_1_AP)));
    // PinML
    VERBOSE (DSP.SetClockSource(allPins, DSP_CLOCK_INTERNAL));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_INTERNAL, DSP.GetClockSource(allPins)));
    VERBOSE (DSP.SetClockReference(allPins, DSP_CLOCK_REF_AUTO));
    VERBOSE_CHECK (checkEqual(allPins, DSP_CLOCK_REF_AUTO, DSP.GetClockReference(allPins)));
} // TEST(SamplingClocks)

#endif // TEST_SAMPLING_CLOCKS


#ifdef TEST_RANGE_SIMPLE
TEST(RangeSimple)
{
    PrintTestName();
    PinML allAwgPins("allAwg");
    const double scale50  (50.0 / (50.0 + 50.0));   //  50 ohm DUT Impedance -> user range = hw range * 1/2
    const double scale100 (100.0 / (50.0 + 100.0)); // 100 ohm DUT Impedance -> user range = hw range * 2/3

    // ------------------------------------------------------------------------------------------
    // Verify default Range values will always be best fit (closest to 1.0V)
    // based on waveform amplitude and DUT impedance.

    // PinM
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 1.0, 0, 100e6, 10, 1000)); // Set amplitude to 1.0V
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX)); // Set DUT impedance to HiZ
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000)); // Set amplitude to 0.5V
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX)); // Set DUT impedance to HiZ
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.5, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0)); // Set DUT impedance to 50 ohm
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0 * scale50, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta)); // user value = 0.5 but hw = 1.0
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 100.0)); // Set DUT impedance to 100 ohm
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0 * scale100, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    // Restore DUT impedance back to Hi-Z
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.5, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000)); // Set amplitude to 0.1V
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX)); // Set DUT impedance to HiZ
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.1, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0)); // Set DUT impedance to 50 ohm
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.5 * scale50, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 100.0)); // Set DUT impedance to 100 ohm
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.5 * scale100, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.05, 0, 100e6, 10, 1000)); // Set amplitude to 0.1V
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0)); // Set DUT impedance to 50 ohm
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.1 * scale50, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 100.0)); // Set DUT impedance to 100 ohm
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.1 * scale100, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    // PinML
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allAwgPins, 1.0, 0, 100e6, 0, 1000)); // Set amplitude to 1.0V
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 1.0, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allAwgPins, 0.5, 0, 100e6, 10, 1000)); // Set amplitude to 0.5V
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.SetDUTImpedance(awgPin_1, 50.0)); // set some pins to 50 ohm impedance
    VERBOSE (DSP.SetDUTImpedance(allAwgPins-awgPin_1, DBL_MAX)); // set some pins to Hi-Z impedance
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1, 1.0 * scale50, DSP.GetRange("MyWaveform", allAwgPins), delta));
    VERBOSE_CHECK (checkClose(allAwgPins-awgPin_1, 0.5, DSP.GetRange("MyWaveform", allAwgPins-awgPin_1), delta));
    CHECK_REGISTER(awgPin_1, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
    CHECK_REGISTER(allAwgPins-awgPin_1, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.SetDUTImpedance(allAwgPins, 100.0)); // Set DUT impedance to 100 ohm
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 1.0 * scale100, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    // Restore DUT Impedance back to Hi-Z
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allAwgPins, 0.1, 0, 100e6, 10, 1000)); // Set amplitude to 0.1V
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.1, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path

    VERBOSE (DSP.SetDUTImpedance(allAwgPins, 50.0)); // Set DUT impedance to 50 ohm
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.5 * scale50, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.SetDUTImpedance(allAwgPins, 100.0)); // Set DUT impedance to 100 ohm
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.5 * scale100, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allAwgPins, 0.05, 0, 100e6, 10, 1000)); // Set amplitude to 0.1V
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, 50.0)); // Set DUT impedance to 50 ohm
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.1 * scale50, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path

    VERBOSE (DSP.SetDUTImpedance(allAwgPins, 100.0)); // Set DUT impedance to 100 ohm
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.1 * scale100, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

    // ------------------------------------------------------------------------------------------
    // Non-deterministic range values

    // PinM
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.05, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 1.8));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.9));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.3));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());  
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.5, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.05));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());  
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.1, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    // PinML
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allAwgPins, 0.05, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX));

    VERBOSE (DSP.SetRange("MyWaveform", 1.8));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.SetRange("MyWaveform", 0.9));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 1.0, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    VERBOSE (DSP.SetRange("MyWaveform", 0.3));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());  
    VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.SetRange("MyWaveform", 0.05));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());  
    VERBOSE_CHECK (checkClose(allAwgPins, 0.1, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

    // ----------------------------------------------------------------------------
    // Verify that without Prepare(), GetRange returns UTL_VOID

    // PinM
    VERBOSE (DSP.DefineSineWaveform("MyNotPreparedPinMWaveform", awgPin_1_AP, 1.0, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetRange("MyNotPreparedPinMWaveform", 1.0));
    CHECK_EQUAL (UTL_VOID, DSP.GetRange("MyNotPreparedPinMWaveform", awgPin_1_AP));
    VERBOSE (DSP.DeleteWaveform("MyNotPreparedPinMWaveform")); // Clean up for next test

    // PinML
    VERBOSE (DSP.DefineSineWaveform("MyNotPreparedPinMLWaveform", allAwgPins, 1.0, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetRange("MyNotPreparedPinMLWaveform", 1.0));
    CHECK_EQUAL (UTL_VOID, DSP.GetRange("MyNotPreparedPinMLWaveform", allAwgPins));
    VERBOSE (DSP.DeleteWaveform("MyNotPreparedPinMLWaveform")); // Clean up for next test
    
    // ----------------------------------------------------------------------------
    // Multiple channels, multiple waveforms
    std::vector<StringS> channelWaves = {"MyChannel1Waveform", "MyChannel2Waveform", "MyChannel3Waveform", "MyChannel4Waveform", "MyChannel5Waveform", "MyChannel6Waveform", "MyChannel7Waveform", "MyChannel8Waveform"};
    std::vector<PinML> channelPins = {awgPin_1, awgPin_2, awgPin_3, awgPin_4, awgPin_5, awgPin_6, awgPin_7, awgPin_8};
    for (int ii(0); ii < 8; ++ii) {
        VERBOSE (DSP.DefineSineWaveform(channelWaves[ii], channelPins[ii], 0.05, 0, 100e6, 10, 1000));
        VERBOSE (DSP.SetDUTImpedance(channelPins[ii], DBL_MAX));
        VERBOSE (DSP.SetRange(channelWaves[ii], 0.5));
        VERBOSE (DSP.Select(channelWaves[ii], channelPins[ii]));
    }
    VERBOSE (DSP.Prepare());
    for (int ii(0); ii < 8; ++ii)
        VERBOSE_CHECK (checkClose(channelPins[ii], 0.5, DSP.GetRange(channelWaves[ii], channelPins[ii]), delta));
    VERBOSE (DSP.SetRange("MyChannel1Waveform", 0.1));
    for (int ii(0); ii < 8; ++ii)
        VERBOSE (DSP.Select(channelWaves[ii], channelPins[ii]));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1, 0.1, DSP.GetRange("MyChannel1Waveform", awgPin_1), delta));
    for (int ii(1); ii < 8; ++ii)
        VERBOSE_CHECK (checkClose(channelPins[ii], 0.5, DSP.GetRange(channelWaves[ii], channelPins[ii]), delta));
    for (int ii(0); ii < 8; ++ii)
        VERBOSE (DSP.DeleteWaveform(channelWaves[ii])); // Clean up for next test

    // ----------------------------------------------------------------------------
    // Within one channel, last one wins
    VERBOSE (DSP.DefineSineWaveform("MyAPWaveform", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
    VERBOSE (DSP.SetRange("MyAPWaveform", 0.1));
    VERBOSE (DSP.Select("MyAPWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.1, DSP.GetRange("MyAPWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path

    VERBOSE (DSP.DefineSineWaveform("MyANWaveform", awgPin_1_AN, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AN, DBL_MAX));
    VERBOSE (DSP.SetRange("MyANWaveform", 0.5));
    VERBOSE (DSP.Select("MyANWaveform", awgPin_1_AN));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AN, 0.5, DSP.GetRange("MyANWaveform", awgPin_1_AN), delta));
    CHECK_REGISTER(awgPin_1_AN, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path

    VERBOSE (DSP.DefineSineWaveform("MyBPWaveform", awgPin_1_BP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_BP, DBL_MAX));
    VERBOSE (DSP.SetRange("MyBPWaveform", 1.0));
    VERBOSE (DSP.Select("MyBPWaveform", awgPin_1_BP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_BP, 1.0, DSP.GetRange("MyBPWaveform", awgPin_1_BP), delta));
    CHECK_REGISTER(awgPin_1_BP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    VERBOSE (DSP.DefineSineWaveform("MyBNWaveform", awgPin_1_BN, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_BN, DBL_MAX));
    VERBOSE (DSP.SetRange("MyBNWaveform", 0.1));
    VERBOSE (DSP.Select("MyBNWaveform", awgPin_1_BN));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_BN, 0.1, DSP.GetRange("MyBNWaveform", awgPin_1_BN), delta));
    CHECK_REGISTER(awgPin_1_BN, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path

    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyAPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyANWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBNWaveform"));

    // ----------------------------------------------------------------------------
    // Only one range per channel
    VERBOSE (DSP.DefineSineWaveform("MyAPWaveform", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyANWaveform", awgPin_1_AN, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyBPWaveform", awgPin_1_BP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyBNWaveform", awgPin_1_BN, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AN, DBL_MAX));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_BP, DBL_MAX));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_BN, DBL_MAX));
    VERBOSE (DSP.SetRange("MyAPWaveform", 0.5));
    VERBOSE (DSP.SetRange("MyANWaveform", 0.1));
    VERBOSE (DSP.SetRange("MyBPWaveform", 0.5));
    VERBOSE (DSP.SetRange("MyBNWaveform", 0.1));
    VERBOSE (DSP.Select("MyAPWaveform", awgPin_1_AP));
    VERBOSE (DSP.Select("MyANWaveform", awgPin_1_AN));
    VERBOSE (DSP.Select("MyBPWaveform", awgPin_1_BP));
    VERBOSE (DSP.Select("MyBNWaveform", awgPin_1_BN));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.1, DSP.GetRange("MyAPWaveform", awgPin_1_AP), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_AN, 0.1, DSP.GetRange("MyANWaveform", awgPin_1_AN), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_BP, 0.1, DSP.GetRange("MyBPWaveform", awgPin_1_BP), delta));
    VERBOSE_CHECK (checkClose(awgPin_1_BN, 0.1, DSP.GetRange("MyBNWaveform", awgPin_1_BN), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
    CHECK_REGISTER(awgPin_1_AN, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
    CHECK_REGISTER(awgPin_1_BP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
    CHECK_REGISTER(awgPin_1_BN, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path

    // Clean up for next test
    VERBOSE (DSP.DeleteWaveform("MyAPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyANWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBNWaveform"));

} //TEST(RangeSimple)

#endif // TEST_RANGE_SIMPLE

#ifdef TEST_RANGE_COMPLEX
TEST(RangeComplex)
{
    PrintTestName();
    PinML allAwgPins("allAwg");
    const double scale50  (50.0 / (50.0 + 50.0));   //  50 ohm DUT Impedance -> user range = hw range * 1/2

    // ------------------------------------------------------------------------------------------
    // Define a waveform with 0.5V amplitude, and DUT impedance of Hi-Z

    // PinM
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 1.0));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
    unsigned int ampVal = round(0.5 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
    VERBOSE (regWrite(awgPin_1_AP, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
    CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
    CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.5));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.5, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
    ampVal = round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
    VERBOSE (regWrite(awgPin_1_AP, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
    CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
    CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.49)); // Invalid range value based on amplitude & impedance
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    // PinML
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allAwgPins, 0.5, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX));

    VERBOSE (DSP.SetRange("MyWaveform", 0.51));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 1.0, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
    ampVal = round(0.5 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
    VERBOSE (regWrite(allAwgPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
    CHECK_REGISTER(awgPin_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
    CHECK_REGISTER(awgPin_AP, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);

    VERBOSE (DSP.SetRange("MyWaveform", 0.5));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
    ampVal = round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
    VERBOSE (regWrite(allAwgPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
    CHECK_REGISTER(awgPin_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
    CHECK_REGISTER(awgPin_AP, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);

    VERBOSE (DSP.SetRange("MyWaveform", 0.49)); // Invalid range value based on amplitude & impedance
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    NEGATIVE (DSP.Prepare());
    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

    // ------------------------------------------------------------------------------------------
    // Define a waveform with 0.3V amplitude, and DUT impedance of 50 ohm

    // PinM
    VERBOSE (DSP.DefineSineWaveform("MySinglePinWaveform", awgPin_1_AP, 0.3, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0));

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.31));
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0 * scale50, DSP.GetRange("MySinglePinWaveform", awgPin_1_AP), delta));
    CHECK_REGISTER(awgPin_1_AP, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.29)); // Invalid range value based on amplitude & impedance
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.SetRange("MySinglePinWaveform", 0.51)); // Invalid range value based on amplitude & impedance
    VERBOSE (DSP.Select("MySinglePinWaveform", awgPin_1_AP));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.DeleteWaveform("MySinglePinWaveform")); // Clean up for next test

    // PinML
    VERBOSE (DSP.DefineSineWaveform("MyWaveform", allAwgPins, 0.3, 0, 100e6, 10, 1000));
    VERBOSE (DSP.SetDUTImpedance(allAwgPins, 50.0));

    VERBOSE (DSP.SetRange("MyWaveform", 0.31));
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    VERBOSE (DSP.Prepare());
    VERBOSE_CHECK (checkClose(allAwgPins, 1.0 * scale50, DSP.GetRange("MyWaveform", allAwgPins), delta));
    CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation

    VERBOSE (DSP.SetRange("MyWaveform", 0.29)); // Invalid range value based on amplitude & impedance
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.SetRange("MyWaveform", 0.51)); // Invalid range value based on amplitude & impedance
    VERBOSE (DSP.Select("MyWaveform", allAwgPins));
    NEGATIVE (DSP.Prepare());

    VERBOSE (DSP.DeleteWaveform("MyWaveform")); // Clean up for next test

} //TEST(RangeComplex)

#endif // TEST_RANGE_COMPLEX

#ifdef TEST_RANGE_SEQUENCES
TEST(RangeSequences)
{
    PrintTestName();
    PinML allAwg("allAwg");
    PinML allAwgPins(allAwg - awgPin_7 - awgPin_8);
    const double scale50  (50.0 / (50.0 + 50.0));   //  50 ohm DUT Impedance -> user range = hw range * 1/2
    const double scale100 (100.0 / (50.0 + 100.0)); // 100 ohm DUT Impedance -> user range = hw range * 2/3

    // ------------------------------------------------------------------------------------------
    // Verify default Range values will always be best fit if not user defined
    {
        // Amplitude 1.0V and DUT Impedance Hi-Z -> Range = 1.0
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 1.0, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 1.0, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 1.0, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 1.0, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        // Amplitude 0.5V and DUT Impedance Hi-Z -> Range = 0.5
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.5, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.5, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.5, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
        // Amplitude 0.5V and DUT Impedance 50 ohm -> Range = 0.5(user)/1.0(HW)
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, 50.0)); // Set DUT impedance to 50 ohm
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 1.0 * scale50, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
        // Amplitude 0.5V and DUT Impedance 100 ohm -> Range = 0.67(user)/1.0(HW)
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, 100.0)); // Set DUT impedance to 100 ohm
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 1.0 * scale100, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        // Amplitude 0.1V and DUT Impedance Hi-Z -> Range = 0.1
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.1, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.1, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.1, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.1, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
        // Amplitude 0.1V and DUT Impedance 50 ohm -> Range = 0.25(user)/0.5(HW)
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, 50.0)); // Set DUT impedance to 50 ohm
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.5 * scale50, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
        // Amplitude 0.1V and DUT Impedance 100 ohm -> Range = 0.33(user)/0.5(HW)
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, 100.0)); // Set DUT impedance to 100 ohm
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.5 * scale100, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        // best fit default range across all wavelets = 0.1
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.05, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.01, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.08, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.1, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0); // 0x0 = 20dB pad path
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        // best fit default range across all wavelets = 0.5
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.05, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.25, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.45, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        // best fit default range across all wavelets = 1.0
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.05, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.25, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.65, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 1.0, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    // ------------------------------------------------------------------------------------------
    // Verify valid/invalid range settings based on amplitude/impedance
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.05, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.25, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.49, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to HiZ
        // 0.5 Range is valid
        VERBOSE (DSP.SetRange("TestingRangeSequence", 0.5));
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
        // 0.48 Range is invalid
        VERBOSE (DSP.SetRange("TestingRangeSequence", 0.48));
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.05, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.25, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.29, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, 50.0)); // Set DUT impedance to 50 ohm
        // 0.3 Range is valid
        VERBOSE (DSP.SetRange("TestingRangeSequence", 0.3));
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 1.0 * scale50, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
        // 0.28 Range is invalid
        VERBOSE (DSP.SetRange("TestingRangeSequence", 0.28));
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        NEGATIVE (DSP.Prepare());
        // 0.51 Range is invalid
        VERBOSE (DSP.SetRange("TestingRangeSequence", 0.51));
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 1.0, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 1.0, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 1.0, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to Hi-Z
        VERBOSE (DSP.SetRange("TestingRangeSequence", 1.8));
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.5, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.5, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.5, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(awgPin_1, 50.0)); // Set DUT impedance to 50 ohm for one pin
        VERBOSE (DSP.SetDUTImpedance(allAwgPins-awgPin_1, DBL_MAX)); // Set DUT impedance to Hi-Z for rest of pins
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(awgPin_1, 1.0 * scale50, DSP.GetRange("TestingRangeSequence", awgPin_1), delta));
        VERBOSE_CHECK (checkClose(allAwgPins-awgPin_1, 0.5, DSP.GetRange("TestingRangeSequence", allAwgPins-awgPin_1), delta));
        CHECK_REGISTER(awgPin_1, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
        CHECK_REGISTER(allAwgPins-awgPin_1, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
    }
    // ------------------------------------------------------------------------------------------
    // Verify setting the range on a waveform has no effect on the range of the whole sequence
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave1", allAwgPins, 0.5, 0.1, 100.0, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", allAwgPins, 0.5, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", allAwgPins, 0.5, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("TestingRangeSequence", allAwgPins));
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings1));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings2));
        VERBOSE (DSP.AddWavelet("TestingRangeSequence", settings3));
        VERBOSE (DSP.SetDUTImpedance(allAwgPins, DBL_MAX)); // Set DUT impedance to Hi-Z
        VERBOSE (DSP.SetRange("SineWave1", 1.0));
        VERBOSE (DSP.SetRange("SineWave2", 1.0));
        VERBOSE (DSP.SetRange("SineWave3", 1.0));
        VERBOSE (DSP.Select("TestingRangeSequence", allAwgPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allAwgPins, 0.5, DSP.GetRange("TestingRangeSequence", allAwgPins), delta));
        CHECK_REGISTER(allAwgPins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1); // 0x1 = 0b01 = 6dB pad path
        VERBOSE (DSP.DeleteSequence("TestingRangeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("SineWave1"));
        VERBOSE (DSP.DeleteWaveform("SineWave2"));
        VERBOSE (DSP.DeleteWaveform("SineWave3"));
    }
}
#endif // TEST_RANGE_SEQUENCES

#ifdef TEST_OFFSET_MODE

TEST(OffsetMode_Basic)
{
    PrintTestName();

    // PinM
    // Test Vcm mode for GND
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1_AP)));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(awgPin_1_AP, DSP_OFFSET_GROUND)", 1);

    // Test Vcm mode for INTERNAL
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(awgPin_1_AP)));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 1);
    BREAKPOINT("SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL)", 1);

    // Test Vcm mode for DUT
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_DUT));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_OFFSET_DUT, DSP.GetOffsetMode(awgPin_1_AP)));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 2);
    BREAKPOINT("SetOffsetMode(awgPin_1_AP, DSP_OFFSET_DUT)", 1);

    // Reset the Vcm mode to GND
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1_AP)));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(awgPin_1_AP, DSP_OFFSET_GROUND) - 2", 1);

    // PinML
    // Test Vcm mode for GND
    VERBOSE (DSP.SetOffsetMode(awgPin_1_A, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1_A)));
    CHECK_REGISTER(awgPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(awgPin_1_A, DSP_OFFSET_GROUND)", 1);

    // Test Vcm mode for INTERNAL
    VERBOSE (DSP.SetOffsetMode(awgPin_1_A, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(awgPin_1_A)));
    CHECK_REGISTER(awgPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 1);
    BREAKPOINT("SetOffsetMode(awgPin_1_A, DSP_OFFSET_INTERNAL)", 1);

    // Test Vcm mode for DUT
    VERBOSE (DSP.SetOffsetMode(awgPin_1_A, DSP_OFFSET_DUT));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, DSP_OFFSET_DUT, DSP.GetOffsetMode(awgPin_1_A)));
    CHECK_REGISTER(awgPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 2);
    BREAKPOINT("SetOffsetMode(awgPin_1_A, DSP_OFFSET_DUT)", 1);

    // Reset the Vcm mode to GND
    VERBOSE (DSP.SetOffsetMode(awgPin_1_A, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_1_A, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1_A)));
    CHECK_REGISTER(awgPin_1_A, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
    BREAKPOINT("SetOffsetMode(awgPin_1_A, DSP_OFFSET_GROUND) - 2", 1);

} // TEST(OffsetMode_Basic)

TEST(OffsetMode)
{
    PrintTestName();
    PinML allPins("allDspPins");

    struct Test_OffsetMode_Pins {
        int TestNumber;                   // Arbitrary unique number for test datalog
        const char* TestDescription;      // Description of test
        const char* TestPinNames;         // AdapterBoard pin names for the test setup
        const char* ValidateTestPinNames; // AdapterBoard pin names for the test setup validation
        const char* ValidateNCPinNames;   // AdapterBoard pin names for no-change in the test setup validation
    };
    std::vector<Test_OffsetMode_Pins> const test_values {
        {  1, "Single Channel, Single Resource (AP)",               "awg1ap",                       "awg1",                "allAwg-awg1"                },
        {  2, "Single Channel, Single Resource (AN)",               "awg1an",                       "awg1",                "allAwg-awg1"                },
        {  3, "Single Channel, Single Resource (BP)",               "awg1bp",                       "awg1",                "allAwg-awg1"                },
        {  4, "Single Channel, Single Resource (BN)",               "awg1bn",                       "awg1",                "allAwg-awg1"                },
        {  5, "Single Channel, Multiple Resource (AP+AN)",          "awg1ap+awg1an",                "awg1",                "allAwg-awg1"                },
        {  6, "Single Channel, Multiple Resource (BP+BN)",          "awg1bp+awg1bn",                "awg1",                "allAwg-awg1"                },
        {  7, "Single Channel, Multiple Resource (AP+BP)",          "awg1ap+awg1bp",                "awg1",                "allAwg-awg1"                },
        {  8, "Single Channel, Multiple Resource (AP+AN+BP+BN)",    "awg1ap+awg1an+awg1bp+awg1bn",  "awg1",                "allAwg-awg1"                },
        { 10, "Multiple Channel (1,2), Single Resource (AP+AN)",    "awg1ap+awg2ap",                "awg1+awg2",           "allAwg-awg1-awg2"           },
        { 11, "Multiple Channel (1,2), Single Resource (BP+BN)",    "awg1bp+awg2bn",                "awg2+awg1",           "allAwg-awg1-awg2"           },
        { 12, "Multiple Channel (1,2), Multiple Resource (BP+BN)",  "awg1ap+awg1an+awg2ap+awg2an",  "awg1+awg2",           "allAwg-awg1-awg2"           },
        { 13, "Multiple Segment Channels (1,3,5,7)",                "awg1ap+awg3ap+awg5ap+awg7ap",  "awg1+awg3+awg5+awg7", "allAwg-awg1-awg3-awg5-awg7" },
        { 14, "Multiple Segment Channels (2,4,6,8)",                "awg2bn+awg4bn+awg6bn+awg8bn",  "awg2+awg4+awg6+awg8", "allAwg-awg2-awg4-awg6-awg8" }
    };

    struct Test_OffsetModes {
        DSP_OFFSET_MODE preSetupMode;
        DSP_OFFSET_MODE testSetupMode;
    };
    std::vector<Test_OffsetModes> const test_mode_values {
        { DSP_OFFSET_GROUND,   DSP_OFFSET_DUT      },
        { DSP_OFFSET_GROUND,   DSP_OFFSET_INTERNAL },
        { DSP_OFFSET_INTERNAL, DSP_OFFSET_GROUND   },
        { DSP_OFFSET_INTERNAL, DSP_OFFSET_DUT      },
        { DSP_OFFSET_DUT,      DSP_OFFSET_GROUND   },
        { DSP_OFFSET_DUT,      DSP_OFFSET_INTERNAL }
    };

    for (auto itr1(test_values.begin()), itr1End(test_values.end()); itr1 != itr1End; ++itr1) {
        Test_OffsetMode_Pins const &tompItem(*itr1);
        PinML TestPins(tompItem.TestPinNames);
        PinML ValidateTestPins(tompItem.ValidateTestPinNames);
        PinML ValidateNCPins(tompItem.ValidateNCPinNames);

        if (isDebug()) std::cout << "    Test #" << tompItem.TestNumber << " - Description: " << tompItem.TestDescription << ", TestPins: " << TestPins << ", ValidateTestPins: " << ValidateTestPins << ", ValidateNCPins: " << ValidateNCPins << std::endl;

        for (auto itr2(test_mode_values.begin()), itr2End(test_mode_values.end()); itr2 != itr2End; ++itr2) {
            Test_OffsetModes const &tomItem(*itr2);
            const DSPOffsetModeS preSetupMode(tomItem.preSetupMode);
            const DSPOffsetModeS testSetupMode(tomItem.testSetupMode);
            uint32_t expectedPreSetup = (preSetupMode  == DSP_OFFSET_GROUND) ? 0 : ((preSetupMode  == DSP_OFFSET_INTERNAL) ? 1 : ((preSetupMode  == DSP_OFFSET_DUT) ? 2 : 0xF));
            uint32_t expectedTestPins = (testSetupMode == DSP_OFFSET_GROUND) ? 0 : ((testSetupMode == DSP_OFFSET_INTERNAL) ? 1 : ((testSetupMode == DSP_OFFSET_DUT) ? 2 : 0xF));

            if (isDebug()) std::cout << "        SubTest - TestSetupMode: " << testSetupMode << ", PreSetupMode: " << preSetupMode << std::endl;

            VERBOSE (DSP.SetOffsetMode(allPins, preSetupMode));
            VERBOSE_CHECK (checkEqual(allPins, preSetupMode, DSP.GetOffsetMode(allPins)));
            CHECK_REGISTER(allPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, expectedPreSetup);
            BREAKPOINT("SetOffsetMode(allPins, preSetupMode)", 1);

            VERBOSE (DSP.SetOffsetMode(TestPins, testSetupMode));
            VERBOSE_CHECK (checkEqual(ValidateTestPins, testSetupMode, DSP.GetOffsetMode(ValidateTestPins)));
            VERBOSE_CHECK (checkEqual(ValidateNCPins,   preSetupMode,  DSP.GetOffsetMode(ValidateNCPins)));
            CHECK_REGISTER(ValidateTestPins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, expectedTestPins);
            CHECK_REGISTER(ValidateNCPins,   VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, expectedPreSetup);
            BREAKPOINT("SetOffsetMode(TestPins, testSetupMode)", 1);
        } // for (itr2)
    } // for (itr1)

} // TEST(OffsetMode)

TEST(OffsetMode_Misc)
{
    PrintTestName();

    // PinM
    // Special case #1: Use MATRIX API to have VCM_ALT connected to VCM1/2,
    //                  followed by calling DSP.SetOffsetMode() which disconnects the VCM_ALT path
    //                  Validate switch to Vcm DSP mode from the Vcm ALT mode by disconnecting VCM_ALT path
    VERBOSE (MATRIX.Connect(awgPin_1_VCMALT, awgPin_1_VCM1, false));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1_AP)));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

    VERBOSE (MATRIX.Connect(awgPin_1_VCMALT, awgPin_1_VCM2, false));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(awgPin_1_AP)));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x21);

    // Special case #2: Use MATRIX API to have VCM_ALT connected to VCM2,
    //                  followed by switching the VCM_ALT path from VCM2 to VCM1,
    //                  followed by calling DSP.SetOffsetMode() which disconnects the VCM_ALT path
    //                  Test to ensure it's still leaves VCM1 as last active VCM path
    VERBOSE (MATRIX.Connect(awgPin_1_VCMALT, awgPin_1_VCM2, false));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    VERBOSE (MATRIX.Connect(awgPin_1_VCM1));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_1_AP)));
    CHECK_REGISTER(awgPin_1_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

    // PinML
    VERBOSE (MATRIX.Connect(awgPin_12_VCMALT, awgPin_12_VCM1, false));
    CHECK_REGISTER(awgPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(awgPin_12_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_12_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_12_AP)));
    CHECK_REGISTER(awgPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

    VERBOSE (MATRIX.Connect(awgPin_12_VCMALT, awgPin_12_VCM2, false));
    CHECK_REGISTER(awgPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    VERBOSE (DSP.SetOffsetMode(awgPin_12_AP, DSP_OFFSET_INTERNAL));
    VERBOSE_CHECK (checkEqual(awgPin_12_AP, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(awgPin_12_AP)));
    CHECK_REGISTER(awgPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x21);

    // Special case #2: Use MATRIX API to have VCM_ALT connected to VCM2,
    //                  followed by switching the VCM_ALT path from VCM2 to VCM1,
    //                  followed by calling DSP.SetOffsetMode() which disconnects the VCM_ALT path
    //                  Test to ensure it's still leaves VCM1 as last active VCM path
    VERBOSE (MATRIX.Connect(awgPin_12_VCMALT, awgPin_12_VCM2, false));
    CHECK_REGISTER(awgPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x28);
    VERBOSE (MATRIX.Connect(awgPin_12_VCM1));
    CHECK_REGISTER(awgPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT), VCM_CONNECT_VCM_CON_OFFSET, 0x08);
    VERBOSE (DSP.SetOffsetMode(awgPin_12_AP, DSP_OFFSET_GROUND));
    VERBOSE_CHECK (checkEqual(awgPin_12_AP, DSP_OFFSET_GROUND, DSP.GetOffsetMode(awgPin_12_AP)));
    CHECK_REGISTER(awgPin_12_AP, VCM_CONNECT, (VCM_CONNECT_VCM_MUX | VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x00);

} // TEST(OffsetMode_Misc)
#endif // TEST_OFFSET_MODE

#ifdef TEST_COMMON_MODE_OFFSET
TEST(CommonModeOffset_Negative)
{
    PrintTestName();
    PinML awgPin1A2B("awg1ap+awg1an+awg2bp+awg2bn");
    PinML awg78p("awg7ap+awg7bp+awg8ap+awg8bp");
    PinML awg78n("awg7an+awg7bn+awg8an+awg8bn");

    // PinM
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));   // Any value > 1M Ohm
    NEGATIVE (DSP.SetCommonModeOffset(awgPin_1_AP, -1.3));     // Test Vcm<Min limit (-1.2 V), RDUT=HiZ
    NEGATIVE (DSP.SetCommonModeOffset(awgPin_1_AP, +3.4));     // Test Vcm>Max limit (+3.3 V), RDUT=HiZ
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0));      // Setting DUT impedance to double user Vcm offset user value due to 50 Ohm driver impedance
    NEGATIVE (DSP.SetCommonModeOffset(awgPin_1_AP, -0.7));     // Test Vcm<Min limit (-0.7 V), RDUT=50 Ohm
    NEGATIVE (DSP.SetCommonModeOffset(awgPin_1_AP, +1.7));     // Test Vcm<Max limit (+1.7 V), RDUT=50 Ohm

    // PinML
    VERBOSE (DSP.SetOffsetMode(awgPin1A2B, DSP_OFFSET_INTERNAL));
    VERBOSE (DSP.SetDUTImpedance(awgPin1A2B, DBL_MAX));    // Any value > 1M Ohm
    NEGATIVE (DSP.SetCommonModeOffset(awgPin1A2B, -1.5));      // Test Vcm=Min limit (-1.2 V), RDUT=HiZ
    NEGATIVE (DSP.SetCommonModeOffset(awgPin1A2B, +4.0));      // Test Vcm=Max limit (+3.3 V), RDUT=HiZ
    VERBOSE (DSP.SetDUTImpedance(awgPin1A2B, 50.0));       // Setting DUT impedance to double user Vcm offset user value due to 50 Ohm driver impedance
    NEGATIVE (DSP.SetCommonModeOffset(awgPin1A2B, -1.00));     // Test Vcm=Min limit (-1.00 V), RDUT=50 Ohm
    NEGATIVE (DSP.SetCommonModeOffset(awgPin1A2B, +3.00));     // Test Vcm=Max limit (+3.00 V), RDUT=50 Ohm

    // ------------------------------------------------------------------------------------------

    // PinM
    // PinType Constraints - P pin
    VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_INTERNAL));
    VERBOSE (DSP.SetDUTImpedance(awgPin_7_AP, DBL_MAX));   // Any value > 1M Ohm
    // error for Static DC, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, -1.0));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_AP, -0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=HiZ
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, +3.0));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_AP, +0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=HiZ
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, 0.0));   // reset

    // error for CM offset, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, -1.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, +3.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, 0.0));     // reset

    // error for Static DC, DUT Imp = 50
    VERBOSE (DSP.SetDUTImpedance(awgPin_7_AP, 50.0));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, -0.5));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_AP, -0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=50
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, +1.5));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_AP, +0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=50
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, 0.0));   // reset

    // error for CM offset, DUT Imp = 50
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, -0.5));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, +1.5));  // CM offset does not take DC into account

    // PinType Constraints - N pin
    VERBOSE (DSP.SetOffsetMode(awgPin_7_BN, DSP_OFFSET_INTERNAL));
    VERBOSE (DSP.SetDUTImpedance(awgPin_7_BN, DBL_MAX));
    // error for Static DC, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, -1.0));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_BN, +0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=HiZ
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, +3.0));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_BN, -0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=HiZ
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, 0.0));   // reset

    // error for CM offset, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, -1.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, +3.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, 0.0));     // reset

    // error for Static DC, DUT Imp = 50
    VERBOSE (DSP.SetDUTImpedance(awgPin_7_BN, 50.0));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, -0.5));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_BN, +0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=50
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, +1.5));
    NEGATIVE (DSP.SetStaticDCOutput(awgPin_7_BN, -0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=50
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, 0.0));   // reset

    // error for CM offset, DUT Imp = 50
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, -0.5));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awgPin_7_BN, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awgPin_7_BN, +1.5));  // CM offset does not take DC into account

    // PinML
    // PinType Constraints - P pin
    VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
    VERBOSE (DSP.SetDUTImpedance(awg78p, DBL_MAX));   // Any value > 1M Ohm
    // error for Static DC, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awg78p, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awg78p, -1.0));
    NEGATIVE (DSP.SetStaticDCOutput(awg78p, -0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=HiZ
    VERBOSE (DSP.SetStaticDCOutput(awg78p, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awg78p, +3.0));
    NEGATIVE (DSP.SetStaticDCOutput(awg78p, +0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=HiZ
    VERBOSE (DSP.SetCommonModeOffset(awg78p, 0.0));   // reset

    // error for CM offset, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awg78p, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78p, -1.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awg78p, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awg78p, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78p, +3.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetStaticDCOutput(awg78p, 0.0));     // reset

    // error for Static DC, DUT Imp = 50
    VERBOSE (DSP.SetDUTImpedance(awg78p, 50.0));
    VERBOSE (DSP.SetCommonModeOffset(awg78p, -0.5));
    NEGATIVE (DSP.SetStaticDCOutput(awg78p, -0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=50
    VERBOSE (DSP.SetStaticDCOutput(awg78p, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awg78p, +1.5));
    NEGATIVE (DSP.SetStaticDCOutput(awg78p, +0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=50
    VERBOSE (DSP.SetCommonModeOffset(awg78p, 0.0));   // reset

    // error for CM offset, DUT Imp = 50
    VERBOSE (DSP.SetStaticDCOutput(awg78p, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78p, -0.5));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awg78p, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awg78p, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78p, +1.5));  // CM offset does not take DC into account

    // PinType Constraints - N pin
    VERBOSE (DSP.SetOffsetMode(awg78n, DSP_OFFSET_INTERNAL));
    VERBOSE (DSP.SetDUTImpedance(awg78n, DBL_MAX));
    // error for Static DC, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awg78n, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awg78n, -1.0));
    NEGATIVE (DSP.SetStaticDCOutput(awg78n, +0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=HiZ
    VERBOSE (DSP.SetStaticDCOutput(awg78n, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awg78n, +3.0));
    NEGATIVE (DSP.SetStaticDCOutput(awg78n, -0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=HiZ
    VERBOSE (DSP.SetCommonModeOffset(awg78n, 0.0));   // reset

    // error for CM offset, DUT Imp = HiZ
    VERBOSE (DSP.SetStaticDCOutput(awg78n, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78n, -1.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awg78n, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awg78n, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78n, +3.0));  // CM offset does not take DC into account
    VERBOSE (DSP.SetStaticDCOutput(awg78n, 0.0));     // reset

    // error for Static DC, DUT Imp = 50
    VERBOSE (DSP.SetDUTImpedance(awg78n, 50.0));
    VERBOSE (DSP.SetCommonModeOffset(awg78n, -0.5));
    NEGATIVE (DSP.SetStaticDCOutput(awg78n, +0.1));   // Test (Vcm+Vdc)<PinType Min limit (-1.0 V), RDUT=50
    VERBOSE (DSP.SetStaticDCOutput(awg78n, 0.0));     // reset
    VERBOSE (DSP.SetCommonModeOffset(awg78n, +1.5));
    NEGATIVE (DSP.SetStaticDCOutput(awg78n, -0.1));   // Test (Vcm+Vdc)>PinType Max limit (+3.0 V), RDUT=50
    VERBOSE (DSP.SetCommonModeOffset(awg78n, 0.0));   // reset

    // error for CM offset, DUT Imp = 50
    VERBOSE (DSP.SetStaticDCOutput(awg78n, +0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78n, -0.5));  // CM offset does not take DC into account
    VERBOSE (DSP.SetCommonModeOffset(awg78n, 0.0));   // reset
    VERBOSE (DSP.SetStaticDCOutput(awg78n, -0.1));
    VERBOSE (DSP.SetCommonModeOffset(awg78n, +1.5));  // CM offset does not take DC into account

} // TEST(CommonModeOffset_Negative)

TEST(CommonModeOffset_Basic)
{
    PrintTestName();
    PinML awgPin1A2B("awg1ap+awg1an+awg2bp+awg2bn");

    // PinM
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX)); // Setting DUT impedance to HiZ Ohm driver impedance
    VERBOSE (DSP.SetStaticDCOutput(awgPin_1_AP, 0.0));
    {
        double VcmMultiplier = 1.0;                        // For RDUT=HiZ Ohm, VcmMultiplier = 1 + (50.0 / DBL_MAX) = 1.0
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, 0.0));    // Test Vcm=Nominal (0.0 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, 0.0), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin_1_AP, -1.2, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, -1.2), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin_1_AP, +3.3, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, +3.3), RDUT=HiZ", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0)); // Setting DUT impedance to 50 Ohm driver impedance
    {
        double VcmMultiplier = 2.0;                     // For RDUT=50 Ohm, VcmMultiplier = 1 + (50.0 / 50.0) = 2.0
        CHECK_CLOSE(2.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, 0.0));    // Test Vcm=Nominal (0.0 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, 0.0), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, -0.5));    // Test Vcm=Min limit (-0.5 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(awgPin_1_AP, -0.5, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-0.500*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, -0.5), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, +1.0));    // Test Vcm=Max limit (+1.0 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(awgPin_1_AP, +1.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, +1.0), RDUT=50 Ohm", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 100.0)); // Setting DUT impedance to 100 Ohm driver impedance
    {
        double VcmMultiplier = 1.5;                      // For RDUT=100 Ohm, VcmMultiplier = 1 + (50.0 / 100.0) = 1.5
        CHECK_CLOSE(1.5, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, 0.0));    // Test Vcm=Nominal (0.0 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, 0.0), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, -0.5));    // Test Vcm=Min limit (-0.5 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(awgPin_1_AP, -0.5, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-0.500*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, -0.5), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, +1.0));    // Test Vcm=Max limit (+1.0 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(awgPin_1_AP, +1.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin_1_AP, +1.0), RDUT=100 Ohm", 1);
    }

    // PinML
    VERBOSE (DSP.SetOffsetMode(awgPin1A2B, DSP_OFFSET_DUT)); // Selection of OffsetMode has no impact to SetCommonModeOffset value
    VERBOSE (DSP.SetStaticDCOutput(awgPin1A2B, 0.0));

    VERBOSE (DSP.SetDUTImpedance(awgPin1A2B, DBL_MAX)); // Setting DUT impedance to HiZ Ohm driver impedance
    {
        double VcmMultiplier = 1.0;                        // For RDUT=HiZ Ohm, VcmMultiplier = 1 + (50.0 / DBL_MAX) = 1.0
        CHECK_CLOSE(1.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, 0.0));     // Test Vcm=Nominal (0.0 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin1A2B, 0.0, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, 0.0), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, -1.2));    // Test Vcm=Min limit (-1.2 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin1A2B, -1.2, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.200*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, -1.2), RDUT=HiZ", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, +3.3));    // Test Vcm=Max limit (+3.3 V), RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin1A2B, +3.3, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.300*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, +3.3), RDUT=HiZ", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(awgPin1A2B, 50.0)); // Setting DUT impedance to double user Vcm offset user value due to 50 Ohm driver impedance
    {
        double VcmMultiplier = 2.0;                     // For RDUT=50 Ohm, VcmMultiplier = 1 + (50.0 / 50.0) = 2.0
        CHECK_CLOSE(2.0, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, 0.0));     // Test Vcm=Nominal (0.0 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(awgPin1A2B, 0.0, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, 0.0), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, -0.25));   // Test Vcm=Min limit (-0.25 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(awgPin1A2B, -0.25, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-0.250*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, -0.25), RDUT=50 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, +0.75));   // Test Vcm=Max limit (+0.75 V), RDUT=50 Ohm
        VERBOSE_CHECK (checkClose(awgPin1A2B, +0.75, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+0.750*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, +0.75), RDUT=50 Ohm", 1);
    }

    VERBOSE (DSP.SetDUTImpedance(awgPin1A2B, 100.0)); // Setting DUT impedance to double user Vcm offset user value due to 100 Ohm driver impedance
    {
        double VcmMultiplier = 1.5;                       // For RDUT=100 Ohm, VcmMultiplier = 1 + (50.0 / 100.0) = 1.5
        CHECK_CLOSE(1.5, VcmMultiplier, 150e-6);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, 0.0));     // Test Vcm=Nominal (0.0 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(awgPin1A2B, 0.0, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(0.000*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, 0.0), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, -0.25));   // Test Vcm=Min limit (-0.25 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(awgPin1A2B, -0.25, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-0.250*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, -0.25), RDUT=100 Ohm", 1);

        VERBOSE (DSP.SetCommonModeOffset(awgPin1A2B, +0.75));   // Test Vcm=Max limit (+0.75 V), RDUT=100 Ohm
        VERBOSE_CHECK (checkClose(awgPin1A2B, +0.75, DSP.GetCommonModeOffset(awgPin1A2B), 150e-6));
        CHECK_REGISTER(awgPin1A2B, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+0.750*VcmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        BREAKPOINT("SetCommonModeOffset(awgPin1A2B, +0.75), RDUT=100 Ohm", 1);
    }

} // TEST(CommonModeOffset_Basic)

TEST(CommonModeOffset)
{
    PrintTestName();
    PinML awgPin_1_APN2BPN("awg1ap+awg1an+awg2bp+awg2bn");
    PinML awgPinMixed("awg1an+awg2bp+awg2bn+awg1ap");

    {
        PinML Pins = awgPin_1_APN2BPN;
        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(Pins, DBL_MAX)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D PinsVcmOffset = ComputePerPinPerSiteValue(Pins, SRC_VCM_DAC_REF1_VAL_LSB*20, SRC_VCM_DAC_REF1_VAL_LSB*2, 0.0, 3.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, PinsVcmOffset));
        FloatM1D ExpectedVcmOffset = ComputeExpectedVcmOffset(Pins, PinsVcmOffset);
        VERBOSE_CHECK (checkClose(Pins, ExpectedVcmOffset, DSP.GetCommonModeOffset(Pins), 150e-6));
    }

    {
        PinML Pins = awgPinMixed;
        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(Pins, DBL_MAX)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D PinsVcmOffset = ComputePerPinPerSiteValue(Pins, SRC_VCM_DAC_REF1_VAL_LSB*8, SRC_VCM_DAC_REF1_VAL_LSB*10, 1.0, 2.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, PinsVcmOffset));
        FloatM1D ExpectedVcmOffset = ComputeExpectedVcmOffset(Pins, PinsVcmOffset);
        VERBOSE_CHECK (checkClose(Pins, ExpectedVcmOffset, DSP.GetCommonModeOffset(Pins), 150e-6));
    }
} // TEST(CommonModeOffset)

TEST(OffsetImpedanceInteraction)
{
    PrintTestName();

    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));
    VERBOSE (DSP.DefineSineWaveform("MySineWaveform", awgPin_1_AP, 0.1, -0.1, 100e6, 0.6, 1000));
    double ImpMultiplier = 1.0; // For RDUT=HiZ Ohm, ImpMultiplier = 1 + (50.0 / DBL_MAX) = 1.0
    double Imp50ohmMultiplier = 2.0; // For RDUT=50 Ohm, ImpMultiplier = 1 + (50.0 / 50.0) = 2.0
    double Imp100ohmMultiplier = 1.5; // For RDUT=100 Ohm, ImpMultiplier = 1 + (50.0 / 100.0) = 1.5
    CHECK_CLOSE(1.0, ImpMultiplier, 150e-6);
    CHECK_CLOSE(2.0, Imp50ohmMultiplier, 150e-6);
    CHECK_CLOSE(1.5, Imp100ohmMultiplier, 150e-6);

    // Verify impedance does not take effect until setting offset or preparing
    {
        VERBOSE (DSP.SetStaticDCOutput(awgPin_1_AP, -0.1));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, 1.0));
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
        VERBOSE_CHECK (checkClose(awgPin_1_AP, DBL_MAX, DSP.GetDUTImpedance(awgPin_1_AP), 150e-6));
        VERBOSE (DSP.Select("MySineWaveform", awgPin_1_AP));
        VERBOSE (DSP.Prepare());
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*ImpMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.100*ImpMultiplier, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);

        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0)); // does not take effect
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 50.0, DSP.GetDUTImpedance(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*ImpMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.100*ImpMultiplier, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
        VERBOSE (DSP.Select("MySineWaveform", awgPin_1_AP));
        VERBOSE (DSP.Prepare()); // now impedance takes effect
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*Imp50ohmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.100*Imp50ohmMultiplier, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);

        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 100.0)); // does not take effect
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 100.0, DSP.GetDUTImpedance(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*Imp50ohmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.100*Imp50ohmMultiplier, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
        VERBOSE (DSP.SetStaticDCOutput(awgPin_1_AP, -0.1)); // now impedance takes effect
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*Imp100ohmMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.100*Imp100ohmMultiplier, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);

        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX)); // reset impedance back to HiZ
    }
    // Verify common mode offset takes into effect immediately (does not require prepare)
    {
        VERBOSE (DSP.SetStaticDCOutput(awgPin_1_AP, -0.1));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, 1.0));
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 1.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
        VERBOSE_CHECK (checkClose(awgPin_1_AP, DBL_MAX, DSP.GetDUTImpedance(awgPin_1_AP), 150e-6));
        VERBOSE (DSP.Select("MySineWaveform", awgPin_1_AP));
        VERBOSE (DSP.Prepare());
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000*ImpMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.100, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);

        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, 3.0)); // change CM offset after prepare
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.000*ImpMultiplier, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.100, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
    }

    // Extended validation warnings
    // If Offset Mode is DSP_OFFSET_GROUND, no constraint validation for CM/DC offset. Instead, flag in DSP.Start()
    // smaller than minimum - SetStaticDCOutput
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave", awgPin_7_AP, 0.1, 0.0, 100e6, 0.6, 1000));
        VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, 0.0)); // reset
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_GROUND));
        VERBOSE (DSP.SetDUTImpedance(awgPin_7_AP, DBL_MAX));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, -1.0));
        VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, -0.1)); // No error because mode is ground
        VERBOSE (DSP.Select("SineWave", awgPin_7_AP));
        VERBOSE (DSP.Prepare());
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_INTERNAL));
        VERBOSE (setExtendedValidation(true));
        VERBOSE (DSP.Start(awgPin_7_AP)); // Extended validation warning
        VERBOSE (setExtendedValidation(false));
        VERBOSE (DSP.DeleteWaveform("SineWave"));
    }
    // greater than maximum - SetStaticDCOutput
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave", awgPin_7_AP, 0.1, 0.0, 100e6, 0.6, 1000));
        VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, 0.0)); // reset
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_GROUND));
        VERBOSE (DSP.SetDUTImpedance(awgPin_7_AP, DBL_MAX));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, +3.0));
        VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, +0.1)); // No error because mode is ground
        VERBOSE (DSP.Select("SineWave", awgPin_7_AP));
        VERBOSE (DSP.Prepare());
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_INTERNAL));
        VERBOSE (setExtendedValidation(true));
        VERBOSE (DSP.Start(awgPin_7_AP)); // Extended validation warning
        VERBOSE (setExtendedValidation(false));
        VERBOSE (DSP.DeleteWaveform("SineWave"));
    }
    // smaller than minimum - SetCommonModeOffset
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave", awgPin_7_AP, 0.1, 0.0, 100e6, 0.6, 1000));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, 0.0)); // reset
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_GROUND));
        VERBOSE (DSP.SetDUTImpedance(awgPin_7_AP, DBL_MAX));
        VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, -0.1));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, -1.0)); // No error because mode is ground
        VERBOSE (DSP.Select("SineWave", awgPin_7_AP));
        VERBOSE (DSP.Prepare());
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_INTERNAL));
        VERBOSE (setExtendedValidation(true));
        VERBOSE (DSP.Start(awgPin_7_AP)); // Extended validation warning
        VERBOSE (setExtendedValidation(false));
        VERBOSE (DSP.DeleteWaveform("SineWave"));
    }
    // greater than maximum - SetCommonModeOffset
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave", awgPin_7_AP, 0.1, 0.0, 100e6, 0.6, 1000));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, 0.0)); // reset
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_GROUND));
        VERBOSE (DSP.SetDUTImpedance(awgPin_7_AP, DBL_MAX));
        VERBOSE (DSP.SetStaticDCOutput(awgPin_7_AP, +0.1));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_7_AP, +3.0)); // No error because mode is ground
        VERBOSE (DSP.Select("SineWave", awgPin_7_AP));
        VERBOSE (DSP.Prepare());
        VERBOSE (DSP.SetOffsetMode(awgPin_7_AP, DSP_OFFSET_INTERNAL));
        VERBOSE (setExtendedValidation(true));
        VERBOSE (DSP.Start(awgPin_7_AP)); // Extended validation warning
        VERBOSE (setExtendedValidation(false));
        VERBOSE (DSP.DeleteWaveform("SineWave"));
    }
} // TEST(OffsetImpedanceInteraction)

#endif // of #ifdef TEST_COMMON_MODE_OFFSET

#ifdef TEST_TRIGGERS
TEST(Triggers)
{
    PrintTestName();
    PinML allPins("allDspPins");
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    StringS const mySyncRef1("mySyncRef1");
    StringS const mySyncRef2("mySyncRef2");

    using namespace LTXC::PHX_PRISM::SEG1::CPIN; // for EVMAP register

    // ------------------------------------------------------------------------------------------
    // Simple START Trigger - PinM
    {
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_START)));
        IntM1D mySyncLine(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, awgPin_1_AP, mySyncLine));
        VERBOSE (regWrite(awgPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x0)); // specify ch1 start
        CHECK_REGISTER(awgPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine);
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_START)));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);

        VERBOSE(DSP.ConnectTrigger(awgPin_2_AP, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, CONNECT_ON, DSP.GetTriggerConnectState (awgPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_2_AP, DSP_TRIGGER_START)));
        IntM1D mySyncLine2(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, awgPin_2_AP, mySyncLine2));
        VERBOSE (regWrite(awgPin_2_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x2)); // specify ch2 start
        CHECK_REGISTER(awgPin_2_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(awgPin_2_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(awgPin_2_AP, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_2_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, stringVoidValue, DSP.GetTriggerSyncRef (awgPin_2_AP, DSP_TRIGGER_START)));
        CHECK_REGISTER(awgPin_2_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
    }
    // Simple NEXT Trigger - PinM
    {
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, awgPin_1_AP, mySyncLine));
        VERBOSE (regWrite(awgPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x1)); // specify ch1 next
        CHECK_REGISTER(awgPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine);
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);

        VERBOSE(DSP.ConnectTrigger(awgPin_2_AP, DSP_TRIGGER_NEXT, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, CONNECT_ON, DSP.GetTriggerConnectState (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine2(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, awgPin_2_AP, mySyncLine2));
        VERBOSE (regWrite(awgPin_2_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x3)); // specify ch2 next
        CHECK_REGISTER(awgPin_2_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(awgPin_2_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(awgPin_2_AP, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, stringVoidValue, DSP.GetTriggerSyncRef (awgPin_2_AP, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(awgPin_2_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
    }

    // ------------------------------------------------------------------------------------------
    // Simple START Trigger - PinML
    {
        PinML ch1Pins("awg1ap+awg3an+awg5bp+awg7bn");
        PinML ch2Pins("awg2ap+awg4an+awg6bp+awg8bn");

        // channel 1 pins
        VERBOSE(DSP.ConnectTrigger(ch1Pins, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_START)));
        IntM1D mySyncLine1(ch1Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, ch1Pins, mySyncLine1));
        VERBOSE (regWrite(ch1Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x0)); // specify ch1 start
        CHECK_REGISTER(ch1Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
        CHECK_REGISTER(ch1Pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(ch1Pins, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_OFF, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch1Pins, stringVoidValue, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(ch1Pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);

        // channel 2 pins
        VERBOSE(DSP.ConnectTrigger(ch2Pins, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch2Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch2Pins, DSP_TRIGGER_START)));
        IntM1D mySyncLine2(ch2Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, ch2Pins, mySyncLine2));
        VERBOSE (regWrite(ch2Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x2)); // specify ch2 start
        CHECK_REGISTER(ch2Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(ch2Pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(ch2Pins, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(ch2Pins, CONNECT_OFF, DSP.GetTriggerConnectState (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch2Pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(ch2Pins, stringVoidValue, DSP.GetTriggerSyncRef (ch2Pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(ch2Pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
    }
    // Simple NEXT Trigger - PinML
    {
        PinML ch1Pins("awg1ap+awg3an+awg5bp+awg7bn");
        PinML ch2Pins("awg2ap+awg4an+awg6bp+awg8bn");

        // channel 1 pins
        VERBOSE(DSP.ConnectTrigger(ch1Pins, DSP_TRIGGER_NEXT, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine1(ch1Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, ch1Pins, mySyncLine1));
        VERBOSE (regWrite(ch1Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x1)); // specify ch1 next
        CHECK_REGISTER(ch1Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);
        CHECK_REGISTER(ch1Pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(ch1Pins, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(ch1Pins, CONNECT_OFF, DSP.GetTriggerConnectState (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch1Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch1Pins, stringVoidValue, DSP.GetTriggerSyncRef (ch1Pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(ch1Pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);

        // channel 2 pins
        VERBOSE(DSP.ConnectTrigger(ch2Pins, DSP_TRIGGER_NEXT, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(ch2Pins, CONNECT_ON, DSP.GetTriggerConnectState (ch2Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (ch2Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch2Pins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (ch2Pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(ch2Pins, mySyncRef1, DSP.GetTriggerSyncRef (ch2Pins, DSP_TRIGGER_NEXT)));
        IntM1D mySyncLine2(ch2Pins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, ch2Pins, mySyncLine2));
        VERBOSE (regWrite(ch2Pins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x3)); // specify ch2 next
        CHECK_REGISTER(ch2Pins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);
        CHECK_REGISTER(ch2Pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
    }

    // ------------------------------------------------------------------------------------------
    // Connect both START and NEXT - PinM
    {
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, mySyncRef2, DSP_TRIGGER_RISING));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_ON, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef2, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_NEXT)));

        // EVMAP: last one wins on sim, but acts as hydrant on HW (tested in HUT)
        IntM1D mySyncLine2(1, -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef2, awgPin_1_AP, mySyncLine2));
        VERBOSE (regWrite(awgPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x1)); // specify ch1 next
        CHECK_REGISTER(awgPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2); // syncline for next

        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_START));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);

        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, stringVoidValue, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_NEXT)));

        // Verify other order (disconnect NEXT, then START) still works as expected
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, mySyncRef2, DSP_TRIGGER_RISING));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);

        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_START));
        CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_NEXT)));
    }

    // ------------------------------------------------------------------------------------------
    // Connect both START and NEXT - PinML
    {
        VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
        VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, mySyncRef2, DSP_TRIGGER_RISING));
        CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, mySyncRef1, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_ON, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, mySyncRef2, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_NEXT)));

        // EVMAP: last one wins on sim, but acts as hydrant on HW (tested in HUT)
        IntM1D mySyncLine2(allPins.GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef2, allPins, mySyncLine2));
        VERBOSE (regWrite(allPins, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x3)); // ch2 next
        CHECK_REGISTER(allPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2); // syncline for next

        VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_START));
        CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
        CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(allPins, CONNECT_OFF, DSP.GetTriggerConnectState (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_SYNCBUS, DSP.GetTriggerSource (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, DSP_TRIGGER_RISING, DSP.GetTriggerEvent (allPins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkEqual(allPins, stringVoidValue, DSP.GetTriggerSyncRef (allPins, DSP_TRIGGER_NEXT)));
    }

    // ------------------------------------------------------------------------------------------
    // Connect multiple pins, disconnect one at a time
    {
        VERBOSE(DSP.ConnectTrigger(awgPin_1+awgPin_2+awgPin_3, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        CHECK_REGISTER(awgPin_1+awgPin_2+awgPin_3, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        VERBOSE_CHECK (checkEqual(awgPin_1+awgPin_2+awgPin_3, CONNECT_ON, DSP.GetTriggerConnectState (awgPin_1+awgPin_2+awgPin_3, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_1+awgPin_2+awgPin_3, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_1+awgPin_2+awgPin_3, DSP_TRIGGER_START)));

        // EVMAP: last one wins on sim, but acts as hydrant on HW (tested in HUT)
        IntM1D mySyncLine1((awgPin_1+awgPin_2+awgPin_3).GetNumPins(), -1);
        VERBOSE (UTL_GetSyncRefDestinationLine(mySyncRef1, awgPin_1+awgPin_2+awgPin_3, mySyncLine1));
        VERBOSE (regWrite(awgPin_1+awgPin_2+awgPin_3, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x0)); // specify ch1 start
        CHECK_REGISTER(awgPin_1+awgPin_2+awgPin_3, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);

        // Disconnect channel 1
        VERBOSE(DSP.DisconnectTrigger(awgPin_1, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(awgPin_1, CONNECT_OFF, DSP.GetTriggerConnectState(awgPin_1, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_2+awgPin_3, CONNECT_ON, DSP.GetTriggerConnectState(awgPin_2+awgPin_3, DSP_TRIGGER_START)));
        CHECK_REGISTER(awgPin_1, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0); // BP Start events disabled
        CHECK_REGISTER(awgPin_2+awgPin_3, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1); // BP Start events still enabled
        VERBOSE (regWrite(awgPin_1+awgPin_2+awgPin_3, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x0));
        CHECK_REGISTER(awgPin_1+awgPin_2+awgPin_3, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);

        // Disconnect channel 2
        VERBOSE(DSP.DisconnectTrigger(awgPin_2, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(awgPin_1+awgPin_2, CONNECT_OFF, DSP.GetTriggerConnectState(awgPin_1+awgPin_2, DSP_TRIGGER_START)));
        VERBOSE_CHECK (checkEqual(awgPin_3, CONNECT_ON, DSP.GetTriggerConnectState(awgPin_3, DSP_TRIGGER_START)));
        CHECK_REGISTER(awgPin_1+awgPin_2, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0); // BP Start events disabled
        CHECK_REGISTER(awgPin_3, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1); // BP Start events still enabled
        VERBOSE (regWrite(awgPin_1+awgPin_2+awgPin_3, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x0));
        CHECK_REGISTER(awgPin_1+awgPin_2+awgPin_3, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);

        // Disconnect channel 3
        VERBOSE(DSP.DisconnectTrigger(awgPin_3, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(awgPin_1+awgPin_2+awgPin_3, CONNECT_OFF, DSP.GetTriggerConnectState(awgPin_1+awgPin_2+awgPin_3, DSP_TRIGGER_START)));
        CHECK_REGISTER(awgPin_1+awgPin_2+awgPin_3, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0); // BP Start events disabled
    }

    // ------------------------------------------------------------------------------------------
    // Ensure syncline is unique, based on syncref (not TriggerType)
    {
        IntM1D mySyncLine1(1, -1);
        IntM1D mySyncLine2(1, -1);
        UTL_GetSyncRefDestinationLine(mySyncRef1, awgPin_1_AP, mySyncLine1);
        UTL_GetSyncRefDestinationLine(mySyncRef2, awgPin_1_AP, mySyncLine2);

        VERBOSE_CHECK (mySyncLine1 != mySyncLine2);

        // connect start trigger to syncref1
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE (regWrite(awgPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x0)); // specify ch1 start
        CHECK_REGISTER(awgPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);

        // connect start trigger to syncref2
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, mySyncRef2, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef2, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_START)));
        VERBOSE (regWrite(awgPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x0)); // specify ch1 start
        CHECK_REGISTER(awgPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);

        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_START));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_START)));

        // connect next trigger to syncref2
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, mySyncRef2, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef2, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE (regWrite(awgPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x1)); // specify ch1 next
        CHECK_REGISTER(awgPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine2);

        // connect next trigger to syncref1
        VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, mySyncRef1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, mySyncRef1, DSP.GetTriggerSyncRef (awgPin_1_AP, DSP_TRIGGER_NEXT)));
        VERBOSE (regWrite(awgPin_1_AP, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, 0x1)); // specify ch1 next
        CHECK_REGISTER(awgPin_1_AP, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine1);

        VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, CONNECT_OFF, DSP.GetTriggerConnectState (awgPin_1_AP, DSP_TRIGGER_NEXT)));
    }
} // TEST(Triggers)


// Trigger delay Test (DLY_LSB = 20e-9)
TEST(TriggerDelay)
{
    PrintTestName();
    PinML allPins("allDspPins");
    const int delay10us (0x01F4); // 0x01F4 = 10e-6/DLY_LSB
    const int delay300ns(0x000F); // 0x000F = 30e-8/DLY_LSB
    const int delay250ns(0x000D); // 0x000D = 25e-8/DLY_LSB 
    const int delay340ns(0x0011); // 0x0011 = 34e-8/DLY_LSB
    const int delay220ns(0x000B); // 0x000B = 22e-8/DLY_LSB
    const int delay170ns(0x0009); // 0x0009 = 17e-8/DLY_LSB
    const int delay440ns(0x0016); // 0x0016 = 44e-8/DLY_LSB

    // ------------------------------------------------------------------------------------------
    // Simple
    VERBOSE(DSP.SetTriggerDelay(awgPin_3_AP, 10e-6));
    VERBOSE_CHECK (checkClose(awgPin_3_AP, 10e-6, DSP.GetTriggerDelay(awgPin_3_AP), delta));
    VERBOSE (regWrite(awgPin_3_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch1
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay10us); // start 
    CHECK_REGISTER(awgPin_3_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay10us); // next

    VERBOSE(DSP.SetTriggerDelay(awgPin_6_AP, 30e-8));
    VERBOSE_CHECK (checkClose(awgPin_6_AP, 30e-8, DSP.GetTriggerDelay(awgPin_6_AP), delta));
    VERBOSE (regWrite(awgPin_6_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x2)); // specify ch2
    CHECK_REGISTER(awgPin_6_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay300ns); // start
    CHECK_REGISTER(awgPin_6_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay300ns); // next

    // 2 channels, different delay values
    VERBOSE(DSP.SetTriggerDelay(awgPin_1, 25e-8));
    VERBOSE(DSP.SetTriggerDelay(awgPin_2, 34e-8));
    VERBOSE_CHECK (checkClose(awgPin_1, 25e-8, DSP.GetTriggerDelay(awgPin_1), delta));
    VERBOSE_CHECK (checkClose(awgPin_2, 34e-8, DSP.GetTriggerDelay(awgPin_2), delta));
    for (PinMLIter piter = (awgPin_1+awgPin_2).Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(awgPin_1+awgPin_2, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay250ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay250ns); // ch1 next
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay340ns); // ch2 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay340ns); // ch2 next
    }

    // 2 channels, same delay values
    VERBOSE(DSP.SetTriggerDelay(awgPin_1+awgPin_2, 22e-8));
    VERBOSE_CHECK (checkClose(awgPin_1+awgPin_2, 22e-8, DSP.GetTriggerDelay(awgPin_1+awgPin_2), delta));
    for (PinMLIter piter = (awgPin_1+awgPin_2).Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(awgPin_1+awgPin_2, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch1 next
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch2 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay220ns); // ch2 next
    }

    // 8 channels, same delay values
    VERBOSE(DSP.SetTriggerDelay(allPins, 17e-8));
    VERBOSE_CHECK (checkClose(allPins, 17e-8, DSP.GetTriggerDelay(allPins), delta));
    for (PinMLIter piter = allPins.Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(allPins, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay170ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay170ns); // ch1 next
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay170ns); // ch2 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay170ns); // ch2 next
    }

    // Within 1 channel, last one wins
    VERBOSE(DSP.SetTriggerDelay(awgPin_1_AP, 40e-8));
    VERBOSE(DSP.SetTriggerDelay(awgPin_1_AN, 41e-8));
    VERBOSE(DSP.SetTriggerDelay(awgPin_1_BP, 42e-8));
    VERBOSE(DSP.SetTriggerDelay(awgPin_1_BN, 44e-8));
    VERBOSE_CHECK (checkClose(awgPin_1, 44e-8, DSP.GetTriggerDelay(awgPin_1), delta));
    for (PinMLIter piter = awgPin_1.Begin(); !piter.End(); ++piter) {
        VERBOSE (regWrite(awgPin_1, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0));
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay440ns); // ch1 start
        CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, delay440ns); // ch1 next
    }

    // Test at limits
    VERBOSE(DSP.SetTriggerDelay(awgPin_1_AP, 0.0)); // minimum allowed
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0, DSP.GetTriggerDelay(awgPin_1_AP), delta));
    VERBOSE (regWrite(awgPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch1
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0);
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0);

    VERBOSE(DSP.SetTriggerDelay(awgPin_1_AP, (0xFFFFF * 20e-9))); // maximum allowed
    VERBOSE_CHECK (checkClose(awgPin_1_AP, 0.0209715, DSP.GetTriggerDelay(awgPin_1_AP), delta));
    VERBOSE (regWrite(awgPin_1_AP, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0)); // specify ch1
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0xFFFFF);
    CHECK_REGISTER(awgPin_1_AP, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0xFFFFF);

} // TEST(TriggerDelay)

TEST(NegativeTriggerDelay)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // Invalid trigger delays - PinM
    NEGATIVE(DSP.SetTriggerDelay(awgPin_1_AP, -10e-9));             // smaller than minimum allowed
    NEGATIVE(DSP.SetTriggerDelay(awgPin_1_AP, (0x100000 * 20e-9))); // larger than maximum allowed

    // Invalid trigger delays - PinML
    NEGATIVE(DSP.SetTriggerDelay(allPins, -10e-9));             // smaller than minimum allowed
    NEGATIVE(DSP.SetTriggerDelay(allPins, (0x100000 * 20e-9))); // larger than maximum allowed

} // TEST(NegativeTriggerDelay)
#endif

#ifdef TEST_IMPEDANCE

TEST(Impedance_Basic)
{
    PrintTestName();

    // PinM
    VERBOSE (DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));

    // DUT impedance = HiZ Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
        VERBOSE_CHECK (checkClose(awgPin_1_AP, DBL_MAX, DSP.GetDUTImpedance(awgPin_1_AP), 150e-6));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, +1.0));    // Vcm=+1.0  V, RDUT=HiZ
        VERBOSE (DSP.SetStaticDCOutput(awgPin_1_AP,   +0.1));    // Vdc=+100 mV, RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin_1_AP, +1.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(+0.100, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
        BREAKPOINT("SetDUTImpedance(awgPin_1_AP, HiZ)", 1);
    }

    // DUT impedance = 50 Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 50.0));
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 50.0, DSP.GetDUTImpedance(awgPin_1_AP), 150e-6));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, +1.0));    // Vcm=+1.0 V, RDUT=HiZ
        VERBOSE (DSP.SetStaticDCOutput(awgPin_1_AP,   +0.1));    // Vdc=+100 mV, RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin_1_AP, +1.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+2.000, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(+0.200, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
        BREAKPOINT("SetDUTImpedance(awgPin_1_AP, 50)", 1);
    }

    // DUT impedance = 100 Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, 100.0));
        VERBOSE_CHECK (checkClose(awgPin_1_AP, 100.0, DSP.GetDUTImpedance(awgPin_1_AP), 150e-6));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_1_AP, +1.0));    // Vcm=+1.0 V, RDUT=HiZ
        VERBOSE (DSP.SetStaticDCOutput(awgPin_1_AP,   +0.1));    // Vdc=+100 mV, RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin_1_AP, +1.0, DSP.GetCommonModeOffset(awgPin_1_AP), 150e-6));
        CHECK_REGISTER(awgPin_1_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+1.000 * (1 + (50.0 / 100.0)), 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_1_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(+0.100 * (1 + (50.0 / 100.0)), 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
        BREAKPOINT("SetDUTImpedance(awgPin_1_AP, 100)", 1);
    }
    VERBOSE (DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX)); // restore the DUT Impedance to HiZ

    // PinML
    VERBOSE (DSP.SetOffsetMode(awgPin_12_AP, DSP_OFFSET_INTERNAL));

    // DUT impedance = HiZ Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(awgPin_12_AP, DBL_MAX));
        VERBOSE_CHECK (checkClose(awgPin_12_AP, DBL_MAX, DSP.GetDUTImpedance(awgPin_12_AP), 150e-6));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_12_AP, -1.0));    // Vcm=-1.0 V, RDUT=HiZ
        VERBOSE (DSP.SetStaticDCOutput(awgPin_12_AP,   +0.1));    // Vdc=+100 mV, RDUT=HiZ
        VERBOSE_CHECK (checkClose(awgPin_12_AP, -1.0, DSP.GetCommonModeOffset(awgPin_12_AP), 150e-6));
        CHECK_REGISTER(awgPin_12_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.000, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_12_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(+0.100, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
        BREAKPOINT("SetDUTImpedance(awgPin_12_AP, HiZ)", 1);
    }

    // DUT impedance = 50 Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(awgPin_12_AP, 50.0));
        VERBOSE_CHECK (checkClose(awgPin_12_AP, 50.0, DSP.GetDUTImpedance(awgPin_12_AP), 150e-6));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_12_AP, -0.5));    // Vcm=-0.5 V, RDUT=50
        VERBOSE (DSP.SetStaticDCOutput(awgPin_12_AP,   +0.1));    // Vdc=+100 mV, RDUT=50
        VERBOSE_CHECK (checkClose(awgPin_12_AP, -0.5, DSP.GetCommonModeOffset(awgPin_12_AP), 150e-6));
        CHECK_REGISTER(awgPin_12_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(-1.000, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL);
        CHECK_REGISTER(awgPin_12_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(+0.200, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);
        BREAKPOINT("SetDUTImpedance(awgPin_12_AP, 50)", 1);
    }

    // DUT impedance = 100 Ohm
    {
        VERBOSE (DSP.SetDUTImpedance(awgPin_12_AP, 100.0));
        VERBOSE_CHECK (checkClose(awgPin_12_AP, 100.0, DSP.GetDUTImpedance(awgPin_12_AP), 150e-6));
        VERBOSE (DSP.SetCommonModeOffset(awgPin_12_AP, +2.0));    // Vcm=+2.0 V, RDUT=100
        VERBOSE (DSP.SetStaticDCOutput(awgPin_12_AP,   -0.2));    // Vdc=-200 mV, RDUT=100
        VERBOSE_CHECK (checkClose(awgPin_12_AP, +2.0, DSP.GetCommonModeOffset(awgPin_12_AP), 150e-6));
        CHECK_REGISTER(awgPin_12_AP, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, poly2(+3.000, 0, SRC_VCM_DAC_REF1_VAL_LSB) & SRC_VCM_DAC_REF1_VAL); // Clamp at the Vcm MAX (+3.3V)
        CHECK_REGISTER(awgPin_12_AP, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  poly2(-0.300, 0, SRC_VOS_DAC_REF_VAL_LSB) & SRC_VOS_DAC_REF_VAL);   // Clamp at the Vdc MIN (-325mV)
        BREAKPOINT("SetDUTImpedance(awgPin_12_AP, 100)", 1);
    }
    VERBOSE (DSP.SetDUTImpedance(awgPin_12_AP, DBL_MAX)); // restore the DUT Impedance to HiZ
} // TEST(Impedance_Basic)

TEST(Impedance)
{
    PrintTestName();

    // First 4 AWG channels
    {
        PinML Pins("awg1ap+awg2ap+awg3ap+awg4ap"); // Single pin per DSP channel

        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        FloatM1D DutImpedanceHiZ(Pins.GetNumPins(), DBL_MAX);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceHiZ)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D VcmOffsets(Pins.GetNumPins(), +1.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, VcmOffsets));    // Vcm=+1.0 V, RDUT=HiZ
        FloatM1D VdcOffsets(Pins.GetNumPins(), +0.1);
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));      // Vdc=+0.1 V, RDUT=HiZ
        VERBOSE_CHECK (checkClose(Pins,  DutImpedanceHiZ, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1ValuesHiZ = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedanceHiZ);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1ValuesHiZ);
        UnsignedM1D expectedSrcVosDacRefValuesHiZ = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedanceHiZ);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValuesHiZ);

        FloatM1D DutImpedance50(Pins.GetNumPins(), 50);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance50)); // Setting DUT impedance to 50 Ohm driver impedance
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));   // This is where impedance takes into effect
        VERBOSE_CHECK (checkClose(Pins,   DutImpedance50, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1Values50 = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedance50);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1Values50);
        UnsignedM1D expectedSrcVosDacRefValues50 = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedance50);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValues50);

        FloatM1D DutImpedance200(Pins.GetNumPins(), 200);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance200)); // Setting DUT impedance to 200 Ohm driver impedance
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));    // This is where impedance takes into effect
        VERBOSE_CHECK (checkClose(Pins,  DutImpedance200, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1Values200 = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedance200);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1Values200);
        UnsignedM1D expectedSrcVosDacRefValues200 = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedance200);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValues200);

        FloatM1D DutImpedanceVar1 = ComputePerPinPerSiteValue(Pins, 100, 30, 50, 1000);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceVar1)); // Setting different DUT impedance per pin / per site (Pin weight = 100, Site weight = 30, Min/Max limits (50/1000)
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));     // This is where impedance takes into effect
        VERBOSE_CHECK (checkClose(Pins, DutImpedanceVar1, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1ValuesVar1 = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedanceVar1);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1ValuesVar1);
        UnsignedM1D expectedSrcVosDacRefValuesVar1 = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedanceVar1);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValuesVar1);

        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceHiZ)); // Restore the DUT impedance to HiZ Ohm driver impedance
    }

    // Mixed combination of AWG pins, all 8 channels
    {
        PinML Pins("awg1ap+awg5bp+awg3an+awg8bn+awg2ap+awg7bn+awg6ap+awg4an"); // Single pin per DSP channel

        VERBOSE (DSP.SetOffsetMode(Pins, DSP_OFFSET_INTERNAL));
        FloatM1D DutImpedanceHiZ(Pins.GetNumPins(), DBL_MAX);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceHiZ)); // Setting DUT impedance to HiZ Ohm driver impedance
        FloatM1D VcmOffsets(Pins.GetNumPins(), +1.0);
        VERBOSE (DSP.SetCommonModeOffset(Pins, VcmOffsets));    // Vcm=+1.0 V, RDUT=HiZ
        FloatM1D VdcOffsets(Pins.GetNumPins(), +0.1);
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));      // Vdc=+0.1 V, RDUT=HiZ
        VERBOSE_CHECK (checkClose(Pins,  DutImpedanceHiZ, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1ValuesHiZ = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedanceHiZ);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1ValuesHiZ);
        UnsignedM1D expectedSrcVosDacRefValuesHiZ = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedanceHiZ);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValuesHiZ);

        FloatM1D DutImpedance50(Pins.GetNumPins(), 50);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance50)); // Setting DUT impedance to 50 Ohm driver impedance
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));   // This is where impedance takes into effect
        VERBOSE_CHECK (checkClose(Pins,   DutImpedance50, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1Values50 = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedance50);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1Values50);
        UnsignedM1D expectedSrcVosDacRefValues50 = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedance50);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValues50);

        FloatM1D DutImpedance200(Pins.GetNumPins(), 200);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedance200)); // Setting DUT impedance to 200 Ohm driver impedance
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));   // This is where impedance takes into effect
        VERBOSE_CHECK (checkClose(Pins,  DutImpedance200, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1Values200 = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedance200);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1Values200);
        UnsignedM1D expectedSrcVosDacRefValues200 = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedance200);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValues200);

        FloatM1D DutImpedanceVar1 = ComputePerPinPerSiteValue(Pins, 100, 30, 50, 1000);
        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceVar1)); // Setting different DUT impedance per pin / per site (Pin weight = 100, Site weight = 30, Min/Max limits (50/1000)
        VERBOSE (DSP.SetStaticDCOutput(Pins, VdcOffsets));   // This is where impedance takes into effect
        VERBOSE_CHECK (checkClose(Pins, DutImpedanceVar1, DSP.GetDUTImpedance(Pins),     150e-6));
        VERBOSE_CHECK (checkClose(Pins,       VcmOffsets, DSP.GetCommonModeOffset(Pins), 150e-6));
        UnsignedM1D expectedSrcVcmDacRef1ValuesVar1 = ComputeExpectedSrcVcmDacRef1Values(Pins, VcmOffsets, DutImpedanceVar1);
        CHECK_REGISTER(Pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, expectedSrcVcmDacRef1ValuesVar1);
        UnsignedM1D expectedSrcVosDacRefValuesVar1 = ComputeExpectedSrcVosDacRefValues(Pins, VdcOffsets, DutImpedanceVar1);
        CHECK_REGISTER(Pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  expectedSrcVosDacRefValuesVar1);

        VERBOSE (DSP.SetDUTImpedance(Pins, DutImpedanceHiZ)); // Restore the DUT impedance to HiZ Ohm driver impedance
    }
} // TEST(Impedance)

#endif

#ifdef TEST_WAVEFORM
TEST(WaveformStatements)
{
    PrintTestName();
    PinML allDspPins("allDspPins");
    PinML allPins = allDspPins-awgPin_7-awgPin_8;

    // ------------------------------------------------------------------------------------------
    // Basic waveform statements test
    {
        VERBOSE (DSP.DefineSineWaveform("MySineWaveform", allPins, 0.7, 0.1, 100e6, 0.6, 1000));
        VERBOSE (DSP.SetRange("MySineWaveform", 1.0));
        VERBOSE (DSP.Select("MySineWaveform", allPins));
        VERBOSE (DSP.Prepare());

        StringS1D waveNames(1);
        waveNames[0] = "MySineWaveform";
        VERBOSE_CHECK (checkClose(allPins, 1.0, DSP.GetRange("MySineWaveform", allPins), 1e-6));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, waveNames, DSP.GetWaveformNames(awgPin_1_AP)));
        VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == DSP.GetWaveformType("MySineWaveform"));
        VERBOSE_CHECK (checkClose(allPins, 0.7, DSP.GetSineAmplitude("MySineWaveform"), 1e-6));
        VERBOSE_CHECK (checkClose(allPins, 100e6, DSP.GetSineFrequency("MySineWaveform"), 1e-6));
        VERBOSE_CHECK (checkClose(allPins, 0.1, DSP.GetSineOffset("MySineWaveform"), 1e-6));
        VERBOSE_CHECK (checkClose(allPins, 0.6, DSP.GetSinePhase("MySineWaveform"), 1e-6));

        // Check register for DC Offset
        unsigned int vosVal = round(0.1 / SRC_VOS_DAC_REF_VAL_LSB);
        CHECK_REGISTER(allPins, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        // Check register for tone, amplitude, and phase
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        unsigned int ampVal = round(0.7 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
        unsigned int phaseVal = round(0.6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));

        VERBOSE (DSP.DeleteWaveform("MySineWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Test at valid amplitude limits
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighAmplitudeLimitWaveform", allPins, 1.0, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.Select("MyHighAmplitudeLimitWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, 1.0, DSP.GetSineAmplitude("MyHighAmplitudeLimitWaveform"), delta));
        unsigned int ampVal = round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        VERBOSE (DSP.DeleteWaveform("MyHighAmplitudeLimitWaveform")); // Clean up for next test

        VERBOSE (DSP.DefineSineWaveform("MyLowAmplitudeLimitWaveform", allPins, 0.0, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.Select("MyLowAmplitudeLimitWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, 0.0, DSP.GetSineAmplitude("MyLowAmplitudeLimitWaveform"), delta));
        ampVal = round(0.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        VERBOSE (DSP.DeleteWaveform("MyLowAmplitudeLimitWaveform")); // Clean up for next test

        // With 50 ohm DUT Impedance
        VERBOSE (DSP.DefineSineWaveform("MaxLimitAmplitudeImpedanceWaveform", allPins, 0.5, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.SetRange("MaxLimitAmplitudeImpedanceWaveform", 0.5));
        VERBOSE (DSP.Select("MaxLimitAmplitudeImpedanceWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, 0.5, DSP.GetSineAmplitude("MaxLimitAmplitudeImpedanceWaveform"), delta));
        ampVal = round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX)); // Reset back to Hi-Z
        VERBOSE (DSP.DeleteWaveform("MaxLimitAmplitudeImpedanceWaveform")); // Clean up for next test
    }

    // ------------------------------------------------------------------------------------------
    // Test at valid tone frequency limits
    {
        VERBOSE (DSP.DefineSineWaveform("MaxLimitFrequencyWaveform", allPins, 0.1, 0.05, 200e6, 0.0, 1000));
        VERBOSE (DSP.Select("MaxLimitFrequencyWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, 200e6, DSP.GetSineFrequency("MaxLimitFrequencyWaveform"), delta));
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(200e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        VERBOSE (DSP.DeleteWaveform("MaxLimitFrequencyWaveform")); // Clean up for next test

        VERBOSE (DSP.DefineSineWaveform("MinLimitFrequencyWaveform", allPins, 0.1, 0.05, 100.0, 0.0, 1000));
        VERBOSE (DSP.Select("MinLimitFrequencyWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, 100.0, DSP.GetSineFrequency("MinLimitFrequencyWaveform"), delta));
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100.0/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        VERBOSE (DSP.DeleteWaveform("MinLimitFrequencyWaveform")); // Clean up for next test
    }

    // ------------------------------------------------------------------------------------------
    // Test at valid DC offset limits
    {
        VERBOSE (DSP.DefineSineWaveform("MaxLimitOffsetWaveform", allPins, 0.1, 0.650, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.SetRange("MaxLimitOffsetWaveform", 1.0));
        VERBOSE (DSP.Select("MaxLimitOffsetWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, 0.650, DSP.GetSineOffset("MaxLimitOffsetWaveform"), delta));
        unsigned vosVal = static_cast<unsigned>((0.650/SRC_VOS_DAC_REF_VAL_LSB) + 0.5);
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        VERBOSE (DSP.DeleteWaveform("MaxLimitOffsetWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MinLimitOffsetWaveform", allPins, 0.1, -0.650, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetRange("MinLimitOffsetWaveform", 1.0));
        VERBOSE (DSP.Select("MinLimitOffsetWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, -0.650, DSP.GetSineOffset("MinLimitOffsetWaveform"), delta));
        vosVal = static_cast<unsigned>(static_cast<int>((-0.650/SRC_VOS_DAC_REF_VAL_LSB) - 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, (vosVal & 0x0000ffff));
        VERBOSE (DSP.DeleteWaveform("MinLimitOffsetWaveform"));

        // With 50 ohm DUT Impedance
        VERBOSE (DSP.DefineSineWaveform("MaxLimitOffsetImpedanceWaveform", allPins, 0.1, 0.325, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetRange("MaxLimitOffsetImpedanceWaveform", 0.5));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.Select("MaxLimitOffsetImpedanceWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, 0.325, DSP.GetSineOffset("MaxLimitOffsetImpedanceWaveform"), delta));
        vosVal = static_cast<unsigned>(static_cast<int>((0.650/SRC_VOS_DAC_REF_VAL_LSB) + 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        VERBOSE (DSP.DeleteWaveform("MaxLimitOffsetImpedanceWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MinLimitOffsetImpedanceWaveform", allPins, 0.1, -0.325, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetRange("MinLimitOffsetImpedanceWaveform", 0.5));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.Select("MinLimitOffsetImpedanceWaveform", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(allPins, -0.325, DSP.GetSineOffset("MinLimitOffsetImpedanceWaveform"), delta));
        vosVal = static_cast<unsigned>(static_cast<int>((-0.650/SRC_VOS_DAC_REF_VAL_LSB) - 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, (vosVal & 0x0000ffff));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX)); // Reset back to Hi-Z
        VERBOSE (DSP.DeleteWaveform("MinLimitOffsetImpedanceWaveform")); // Clean up for next test
    }

    // ------------------------------------------------------------------------------------------
    // Test at valid DC offset limits - SetStaticDCOutput
    {
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.SetStaticDCOutput(allPins, 0.650));
        unsigned vosVal = static_cast<unsigned>((0.650/SRC_VOS_DAC_REF_VAL_LSB) + 0.5);
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);

        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.SetStaticDCOutput(allPins, -0.650));
        vosVal = static_cast<unsigned>(static_cast<int>((-0.650/SRC_VOS_DAC_REF_VAL_LSB) - 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, (vosVal & 0x0000ffff));

        // With 50 ohm DUT Impedance
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.SetStaticDCOutput(allPins, 0.325));
        vosVal = static_cast<unsigned>(static_cast<int>((0.650/SRC_VOS_DAC_REF_VAL_LSB) + 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);

        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.SetStaticDCOutput(allPins, -0.325));
        vosVal = static_cast<unsigned>(static_cast<int>((-0.650/SRC_VOS_DAC_REF_VAL_LSB) - 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, (vosVal & 0x0000ffff));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX)); // Reset back to Hi-Z
    }

    // ------------------------------------------------------------------------------------------
    // Different waveforms for different channels
    {
        VERBOSE (DSP.DefineSineWaveform("Channel1Waveform", awgPin_1, 0.1, 0.1, 100e6, 0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel2Waveform", awgPin_2, 0.2, 0.1, 110e6, 1.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel3Waveform", awgPin_3, 0.3, 0.1, 120e6, 10.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel4Waveform", awgPin_4, 0.4, 0.1, 130e6, 100.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel5Waveform", awgPin_5, 0.5, 0.1, 140e6, 10e2, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel6Waveform", awgPin_6, 0.6, 0.1, 150e6, 10e3, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.SetRange("Channel1Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel2Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel3Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel4Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel5Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel6Waveform", 1.0));
        VERBOSE (DSP.Select("Channel1Waveform", awgPin_1));
        VERBOSE (DSP.Select("Channel2Waveform", awgPin_2));
        VERBOSE (DSP.Select("Channel3Waveform", awgPin_3));
        VERBOSE (DSP.Select("Channel4Waveform", awgPin_4));
        VERBOSE (DSP.Select("Channel5Waveform", awgPin_5));
        VERBOSE (DSP.Select("Channel6Waveform", awgPin_6));
        VERBOSE (DSP.Prepare());

        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("Channel1Waveform"), DSP.GetWaveformNames(awgPin_1_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, StringS("Channel2Waveform"), DSP.GetWaveformNames(awgPin_2_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_3_AP, StringS("Channel3Waveform"), DSP.GetWaveformNames(awgPin_3_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_4_AP, StringS("Channel4Waveform"), DSP.GetWaveformNames(awgPin_4_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_5_AP, StringS("Channel5Waveform"), DSP.GetWaveformNames(awgPin_5_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_6_AP, StringS("Channel6Waveform"), DSP.GetWaveformNames(awgPin_6_AP)));
        VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == DSP.GetWaveformType("Channel1Waveform"));
        VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == DSP.GetWaveformType("Channel2Waveform"));
        VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == DSP.GetWaveformType("Channel3Waveform"));
        VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == DSP.GetWaveformType("Channel4Waveform"));
        VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == DSP.GetWaveformType("Channel5Waveform"));
        VERBOSE_CHECK (DSP_WAVEFORM_SINEWAVE == DSP.GetWaveformType("Channel6Waveform"));
        VERBOSE_CHECK (checkClose(awgPin_1, 0.1, DSP.GetSineAmplitude("Channel1Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_2, 0.2, DSP.GetSineAmplitude("Channel2Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_3, 0.3, DSP.GetSineAmplitude("Channel3Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_4, 0.4, DSP.GetSineAmplitude("Channel4Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_5, 0.5, DSP.GetSineAmplitude("Channel5Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_6, 0.6, DSP.GetSineAmplitude("Channel6Waveform"), delta));

        VERBOSE_CHECK (checkClose(awgPin_1, 100e6, DSP.GetSineFrequency("Channel1Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_2, 110e6, DSP.GetSineFrequency("Channel2Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_3, 120e6, DSP.GetSineFrequency("Channel3Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_4, 130e6, DSP.GetSineFrequency("Channel4Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_5, 140e6, DSP.GetSineFrequency("Channel5Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_6, 150e6, DSP.GetSineFrequency("Channel6Waveform"), delta));

        VERBOSE_CHECK (checkClose(awgPin_1, 0.1, DSP.GetSineOffset("Channel1Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_2, 0.1, DSP.GetSineOffset("Channel2Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_3, 0.1, DSP.GetSineOffset("Channel3Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_4, 0.1, DSP.GetSineOffset("Channel4Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_5, 0.1, DSP.GetSineOffset("Channel5Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_6, 0.1, DSP.GetSineOffset("Channel6Waveform"), delta));

        VERBOSE_CHECK (checkClose(awgPin_1, 0.1, DSP.GetSinePhase("Channel1Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_2, 1.0, DSP.GetSinePhase("Channel2Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_3, 10.0, DSP.GetSinePhase("Channel3Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_4, 100.0, DSP.GetSinePhase("Channel4Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_5, 10e2, DSP.GetSinePhase("Channel5Waveform"), delta));
        VERBOSE_CHECK (checkClose(awgPin_6, 10e3, DSP.GetSinePhase("Channel6Waveform"), delta));

        // Check register for DC Offset
        unsigned int vosVal = round(0.1 / SRC_VOS_DAC_REF_VAL_LSB);
        CHECK_REGISTER(allPins, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        // Check register for tone, amplitude, and phase
        vector<PinML> myPins = {awgPin_1_AP, awgPin_2_AP, awgPin_3_AP, awgPin_4_AP, awgPin_5_AP, awgPin_6_AP};
        double ampl(0.1), freq(100e6), phase(0.1);
        for (int ii(0); ii < 6; ++ii) {
            VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
            unsigned int ampVal = round(ampl / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            unsigned int phaseVal = round(phase / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
            CHECK_REGISTER(myPins[ii], SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(freq/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
            CHECK_REGISTER(myPins[ii], SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
            ampl += 0.1;
            phase *= 10;
            freq += 10e6;
        }

        VERBOSE (DSP.DeleteWaveform("Channel1Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel2Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel3Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel4Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel5Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel6Waveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Different waveforms and sequences for different channels
    {
        VERBOSE (DSP.DefineSequence("Channel2Sequence", awgPin_2));
        VERBOSE (DSP.DefineSequence("Channel5Sequence", awgPin_5));
        VERBOSE (DSP.DefineSineWaveform("Channel1Waveform",  awgPin_1, 0.5, 0.1, 100e6, 0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel2aWaveform", awgPin_2, 0.45, 0.2, 120e6, 1.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel2bWaveform", awgPin_2, 0.42, 0.2, 125e6, 1.5, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel2cWaveform", awgPin_2, 0.40, 0.2, 130e6, 1.8, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel3Waveform",  awgPin_3, 0.3, 0.3, 140e6, 10.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel4Waveform",  awgPin_4, 0.2, 0.1, 160e6, 100.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel5aWaveform", awgPin_5, 0.19, 0.2, 180e6, 10e2, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel5bWaveform", awgPin_5, 0.11, 0.2, 190e6, 15e2, 1000));
        VERBOSE (DSP.DefineSineWaveform("Channel6Waveform",  awgPin_6, 0.05, 0.3, 200e6, 10e3, 1000));

        DSPSequenceSetupStruct settings1("Channel2aWavelet", "Channel2aWaveform");
        DSPSequenceSetupStruct settings2("Channel2bWavelet", "Channel2bWaveform");
        DSPSequenceSetupStruct settings3("Channel2cWavelet", "Channel2cWaveform");
        DSPSequenceSetupStruct settings4("Channel5aWavelet", "Channel5aWaveform");
        DSPSequenceSetupStruct settings5("Channel5bWavelet", "Channel5bWaveform");
        VERBOSE (DSP.AddWavelet("Channel2Sequence", settings1));
        VERBOSE (DSP.AddWavelet("Channel2Sequence", settings2));
        VERBOSE (DSP.AddWavelet("Channel2Sequence", settings3));
        VERBOSE (DSP.AddWavelet("Channel5Sequence", settings4));
        VERBOSE (DSP.AddWavelet("Channel5Sequence", settings5));

        VERBOSE_CHECK (checkEqual(awgPin_2_AP, StringS("Channel2Sequence"), DSP.GetSequenceNames(awgPin_2_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_5_BN, StringS("Channel5Sequence"), DSP.GetSequenceNames(awgPin_5_BN)));
        VERBOSE_CHECK (checkEqual(3, DSP.GetWaveletCount("Channel2Sequence")));
        VERBOSE_CHECK (checkEqual(2, DSP.GetWaveletCount("Channel5Sequence")));
        DSPSequenceSetupStruct newSettings1 = DSP.GetWaveletSettings("Channel2Sequence", 0);
        DSPSequenceSetupStruct newSettings2 = DSP.GetWaveletSettings("Channel2Sequence", 1);
        DSPSequenceSetupStruct newSettings3 = DSP.GetWaveletSettings("Channel2Sequence", 2);
        DSPSequenceSetupStruct newSettings4 = DSP.GetWaveletSettings("Channel5Sequence", 0);
        DSPSequenceSetupStruct newSettings5 = DSP.GetWaveletSettings("Channel5Sequence", 1);
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, settings1.WaveformName, newSettings1.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, settings2.WaveformName, newSettings2.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, settings3.WaveformName, newSettings3.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_5_BN, settings4.WaveformName, newSettings4.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_5_BN, settings5.WaveformName, newSettings5.WaveformName));

        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.SetRange("Channel1Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel2Sequence", 1.0));
        VERBOSE (DSP.SetRange("Channel3Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel4Waveform", 1.0));
        VERBOSE (DSP.SetRange("Channel5Sequence", 1.0));
        VERBOSE (DSP.SetRange("Channel6Waveform", 1.0));
        VERBOSE (DSP.Select("Channel1Waveform", awgPin_1));
        VERBOSE (DSP.Select("Channel2Sequence", awgPin_2));
        VERBOSE (DSP.Select("Channel3Waveform", awgPin_3));
        VERBOSE (DSP.Select("Channel4Waveform", awgPin_4));
        VERBOSE (DSP.Select("Channel5Sequence", awgPin_5));
        VERBOSE (DSP.Select("Channel6Waveform", awgPin_6));
        VERBOSE (DSP.Prepare());

        // Check register for DC Offset
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, round(0.1 / SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(awgPin_2, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, round(0.2 / SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(awgPin_3, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, round(0.3 / SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(awgPin_4, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, round(0.1 / SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(awgPin_5, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, round(0.2 / SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(awgPin_6, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, round(0.3 / SRC_VOS_DAC_REF_VAL_LSB));
        // Check register for tone, amplitude, and phase
        // channel1waveform
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, 100e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
        CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.5 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(0.1 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel2sequence
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        // channel2aWaveform
        CHECK_REGISTER(awgPin_2_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (120e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]));
        CHECK_REGISTER(awgPin_2_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.45 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel2bWaveform
        CHECK_REGISTER(awgPin_2_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (125e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]));
        CHECK_REGISTER(awgPin_2_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.42 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(1.5 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel2cWaveform
        CHECK_REGISTER(awgPin_2_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (130e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]));
        CHECK_REGISTER(awgPin_2_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.40 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(1.8 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel3waveform
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(awgPin_3_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, 140e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
        CHECK_REGISTER(awgPin_3_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.3 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(10 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel4waveform
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(awgPin_4_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, 160e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
        CHECK_REGISTER(awgPin_4_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.2 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(100 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel5sequence
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        // channel5aWaveform
        CHECK_REGISTER(awgPin_5_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, 180e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
        CHECK_REGISTER(awgPin_5_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.19 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(10e2 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel5aWaveform
        CHECK_REGISTER(awgPin_5_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, 190e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
        CHECK_REGISTER(awgPin_5_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.11 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(15e2 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));
        // channel6waveform
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(awgPin_6_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, 200e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
        CHECK_REGISTER(awgPin_6_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((static_cast<unsigned int>(static_cast<int>(round(0.05 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]))) << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (static_cast<unsigned int>(static_cast<int>(round(10e3 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]))) & SRC_TONE_SEQ_DATA_POW_MASK));

        VERBOSE (DSP.DeleteSequence("Channel2Sequence"));
        VERBOSE (DSP.DeleteSequence("Channel5Sequence"));
        VERBOSE (DSP.DeleteWaveform("Channel1Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel2aWaveform"));
        VERBOSE (DSP.DeleteWaveform("Channel2bWaveform"));
        VERBOSE (DSP.DeleteWaveform("Channel2cWaveform"));
        VERBOSE (DSP.DeleteWaveform("Channel3Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel4Waveform"));
        VERBOSE (DSP.DeleteWaveform("Channel5aWaveform"));
        VERBOSE (DSP.DeleteWaveform("Channel5bWaveform"));
        VERBOSE (DSP.DeleteWaveform("Channel6Waveform"));
    }

} // TEST(WaveformStatements)
#endif


#ifdef TEST_WAVEFORM_NEGATIVE
TEST(WaveformNegative)
{
    PrintTestName();
    PinML allPins("allDspPins");
    PinML awg78p("awg7ap+awg7bp+awg8ap+awg8bp");
    PinML awg78n("awg7an+awg7bn+awg8an+awg8bn");

    // ------------------------------------------------------------------------------------------
    // Invalid waveform amplitude
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighAmpWaveform", allPins, 1.01, 0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.Select("MyHighAmpWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.DeleteWaveform("MyHighAmpWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MyLowAmpWaveform", allPins, -0.01, 0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.Select("MyLowAmpWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.DeleteWaveform("MyLowAmpWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid waveform amplitude due to DUT Impedance
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighAmpWaveform", allPins, 0.51, 0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.Select("MyHighAmpWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.DeleteWaveform("MyHighAmpWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid DC Offset - from DefineSineWaveform
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighOffsetWaveform", allPins, 0.1, 0.651, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.Select("MyHighOffsetWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.DeleteWaveform("MyHighOffsetWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MyLowOffsetWaveform", allPins, 0.1, -0.651, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.Select("MyLowOffsetWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.DeleteWaveform("MyLowOffsetWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid DC Offset - from SetStaticDCOutput
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighOffsetWaveform", allPins, 0.1, 0.0, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.Select("MyHighOffsetWaveform", allPins));
        VERBOSE (DSP.Prepare());
        NEGATIVE(DSP.SetStaticDCOutput(allPins, 0.651));
        VERBOSE (DSP.DeleteWaveform("MyHighOffsetWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MyLowOffsetWaveform", allPins, 0.1, 0.0, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.Select("MyLowOffsetWaveform", allPins));
        VERBOSE (DSP.Prepare());
        NEGATIVE(DSP.SetStaticDCOutput(allPins, -0.651));
        VERBOSE (DSP.DeleteWaveform("MyLowOffsetWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid DC Offset due to DUT Impedance - from DefineSineWaveform
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighOffsetWaveform", allPins, 0.1, 0.326, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.Select("MyHighOffsetWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.DeleteWaveform("MyHighOffsetWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MyLowOffsetWaveform", allPins, 0.1, -0.326, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.Select("MyLowOffsetWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.DeleteWaveform("MyLowOffsetWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid DC Offset due to DUT Impedance - from SetStaticDCOutput
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighOffsetWaveform", allPins, 0.1, 0.0, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.Select("MyHighOffsetWaveform", allPins));
        VERBOSE (DSP.Prepare());
        NEGATIVE(DSP.SetStaticDCOutput(allPins, 0.326));
        VERBOSE (DSP.DeleteWaveform("MyHighOffsetWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MyLowOffsetWaveform", allPins, 0.1, 0.0, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.Select("MyLowOffsetWaveform", allPins));
        VERBOSE (DSP.Prepare());
        NEGATIVE(DSP.SetStaticDCOutput(allPins, -0.326));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.DeleteWaveform("MyLowOffsetWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid Tone frequency
    {
        VERBOSE (DSP.DefineSineWaveform("MyHighToneWaveform", allPins, 0.1, 0.1, ((200e6)+0.25), 0.0, 1000));
        VERBOSE (DSP.Select("MyHighToneWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.DeleteWaveform("MyHighToneWaveform"));

        VERBOSE (DSP.DefineSineWaveform("MyLowToneWaveform", allPins, 0.1, 0.1, 0.0-0.25, 0.0, 1000));
        VERBOSE (DSP.Select("MyLowToneWaveform", allPins));
        NEGATIVE(DSP.Prepare());
        VERBOSE (DSP.DeleteWaveform("MyLowToneWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid amplitude and offset due to pin type constraints (HiZ DUT Impedance)
    {
        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, DBL_MAX));
        VERBOSE (DSP.DefineSineWaveform("MyHighOffsetWaveform", awg78p, 0.5, 0.2, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, 2.5));
        VERBOSE (DSP.Select("MyHighOffsetWaveform", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(0.2) + CM(2.5) + amp(0.5) = 3.2 (PT max = 3.0)
        VERBOSE (DSP.DeleteWaveform("MyHighOffsetWaveform"));

        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, DBL_MAX));
        VERBOSE (DSP.DefineSineWaveform("MyLowOffsetWaveform", awg78p, 0.3, -0.2, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, -0.7));
        VERBOSE (DSP.Select("MyLowOffsetWaveform", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(-0.2) + CM(-0.7) - amp(0.3) = -1.2 (PT min = -1.0)
        VERBOSE (DSP.DeleteWaveform("MyLowOffsetWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Invalid amplitude and offset due to pin type constraints (50 ohm DUT Impedance)
    {
        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, 50.0)); // set DUT Impedance to 50
        VERBOSE (DSP.DefineSineWaveform("MyHighOffsetWaveform", awg78p, 0.2, 0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, 1.3));
        VERBOSE (DSP.Select("MyHighOffsetWaveform", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(0.1) + CM(1.3) + amp(0.2) = 1.6 (PT max = 1.5)
        VERBOSE (DSP.DeleteWaveform("MyHighOffsetWaveform"));

        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, 50.0)); // set DUT Impedance to 50
        VERBOSE (DSP.DefineSineWaveform("MyLowOffsetWaveform", awg78p, 0.3, -0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, -0.3));
        VERBOSE (DSP.Select("MyLowOffsetWaveform", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(-0.1) + CM(-0.3) - amp(0.3) = -0.7 (PT min = -0.5)
        VERBOSE (DSP.DeleteWaveform("MyLowOffsetWaveform"));
    }

    // ------------------------------------------------------------------------------------------
    // Testing DeleteAllWaveforms
    {
        VERBOSE (DSP.DefineSineWaveform("DeletingWave1", allPins, 0.2, 0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("DeletingWave2", allPins, 0.2, 0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("DeletingWave3", allPins, 0.2, 0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.DeleteAllWaveforms());

        NEGATIVE (DSP.Select("DeletingWave1", allPins));
        NEGATIVE (DSP.Select("DeletingWave2", allPins));
        NEGATIVE (DSP.Select("DeletingWave3", allPins));
    }

} // TEST(WaveformNegative)
#endif

#ifdef TEST_AWG_SEQUENCING
TEST(AwgSequencing)
{
    PrintTestName();
    PinML allDspPins("allDspPins");
    PinML allPins = allDspPins-awgPin_7-awgPin_8;

    // ------------------------------------------------------------------------------------------
    // Basic test with DSPSequenceSetupStruct constructor
    {
        VERBOSE (DSP.DefineSequence("Sequence1", awgPin_1));
        std::vector<double> tones = {100.0, 50e6, 100e6, 150e6, 200e6, 150e6, 100e6, 50e6, 100.0};
        std::vector<double> amps = {0.05, 0.1, 0.15, 0.2, 0.35, 0.4, 0.7, 0.8, 0.9};
        std::vector<double> phases = {-0.1, 0.0, 0.5, 1.3, 5.2, 8.1, 9.2, 100.0, 101.1};
        const double dcOffset (0.1);
        VERBOSE (DSP.DefineSineWaveform("SineWave1", awgPin_1, amps[0], dcOffset, tones[0], phases[0], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", awgPin_1, amps[1], dcOffset, tones[1], phases[1], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", awgPin_1, amps[2], dcOffset, tones[2], phases[2], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave4", awgPin_1, amps[3], dcOffset, tones[3], phases[3], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave5", awgPin_1, amps[4], dcOffset, tones[4], phases[4], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave6", awgPin_1, amps[5], dcOffset, tones[5], phases[5], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave7", awgPin_1, amps[6], dcOffset, tones[6], phases[6], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave8", awgPin_1, amps[7], dcOffset, tones[7], phases[7], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave9", awgPin_1, amps[8], dcOffset, tones[8], phases[8], 1000));

        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        DSPSequenceSetupStruct settings4("SineWavelet4", "SineWave4");
        DSPSequenceSetupStruct settings5("SineWavelet5", "SineWave5");
        DSPSequenceSetupStruct settings6("SineWavelet6", "SineWave6");
        DSPSequenceSetupStruct settings7("SineWavelet7", "SineWave7");
        DSPSequenceSetupStruct settings8("SineWavelet8", "SineWave8");
        DSPSequenceSetupStruct settings9("SineWavelet9", "SineWave9");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence1", settings2));
        VERBOSE (DSP.AddWavelet("Sequence1", settings3));
        VERBOSE (DSP.AddWavelet("Sequence1", settings4));
        VERBOSE (DSP.AddWavelet("Sequence1", settings5));
        VERBOSE (DSP.AddWavelet("Sequence1", settings6));
        VERBOSE (DSP.AddWavelet("Sequence1", settings7));
        VERBOSE (DSP.AddWavelet("Sequence1", settings8));
        VERBOSE (DSP.AddWavelet("Sequence1", settings9));

        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("Sequence1"), DSP.GetSequenceNames(awgPin_1_AP)));
        VERBOSE_CHECK (checkEqual(9, DSP.GetWaveletCount("Sequence1")));
        DSPSequenceSetupStruct newSettings1 = DSP.GetWaveletSettings("Sequence1", 0);
        DSPSequenceSetupStruct newSettings2 = DSP.GetWaveletSettings("Sequence1", 1);
        DSPSequenceSetupStruct newSettings3 = DSP.GetWaveletSettings("Sequence1", 2);
        DSPSequenceSetupStruct newSettings4 = DSP.GetWaveletSettings("Sequence1", 3);
        DSPSequenceSetupStruct newSettings5 = DSP.GetWaveletSettings("Sequence1", 4);
        DSPSequenceSetupStruct newSettings6 = DSP.GetWaveletSettings("Sequence1", 5);
        DSPSequenceSetupStruct newSettings7 = DSP.GetWaveletSettings("Sequence1", 6);
        DSPSequenceSetupStruct newSettings8 = DSP.GetWaveletSettings("Sequence1", 7);
        DSPSequenceSetupStruct newSettings9 = DSP.GetWaveletSettings("Sequence1", 8);
        VERBOSE_CHECK (settings1.WaveformName == newSettings1.WaveformName);
        VERBOSE_CHECK (settings2.WaveformName == newSettings2.WaveformName);
        VERBOSE_CHECK (settings3.WaveformName == newSettings3.WaveformName);
        VERBOSE_CHECK (settings4.WaveformName == newSettings4.WaveformName);
        VERBOSE_CHECK (settings5.WaveformName == newSettings5.WaveformName);
        VERBOSE_CHECK (settings6.WaveformName == newSettings6.WaveformName);
        VERBOSE_CHECK (settings7.WaveformName == newSettings7.WaveformName);
        VERBOSE_CHECK (settings8.WaveformName == newSettings8.WaveformName);
        VERBOSE_CHECK (settings9.WaveformName == newSettings9.WaveformName);

        VERBOSE (DSP.Select("Sequence1", awgPin_1));
        VERBOSE (DSP.Prepare());

        // Check register for DC Offset
        unsigned int vosVal = round(dcOffset / SRC_VOS_DAC_REF_VAL_LSB);
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        // Check register for tone, amplitude, and phase
        VERBOSE (regWrite(awgPin_1, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        for (int ii(0); ii < 9; ++ii) {
            if (isDebug()) std::cout << "Checking SRC_TONE_SEQ register, SineWave" << (ii+1) << std::endl;
            unsigned int toneVal = round(tones[ii] / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            unsigned int ampVal = round(amps[ii] / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            unsigned int phaseVal = round(phases[ii] / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
            CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, toneVal);
            CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ_CTRL, SRC_TONE_SEQ_CTRL_NUM_STEPS, SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET, 9);

        VERBOSE (DSP.DeleteSequence("Sequence1")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("SineWave1"));
        VERBOSE (DSP.DeleteWaveform("SineWave2"));
        VERBOSE (DSP.DeleteWaveform("SineWave3"));
        VERBOSE (DSP.DeleteWaveform("SineWave4"));
        VERBOSE (DSP.DeleteWaveform("SineWave5"));
        VERBOSE (DSP.DeleteWaveform("SineWave6"));
        VERBOSE (DSP.DeleteWaveform("SineWave7"));
        VERBOSE (DSP.DeleteWaveform("SineWave8"));
        VERBOSE (DSP.DeleteWaveform("SineWave9"));
    }

    // ------------------------------------------------------------------------------------------
    // Basic test without DSPSequenceSetupStruct constructor
    {
        VERBOSE (DSP.DefineSequence("Sequence1", awgPin_1));
        std::vector<double> tones = {100.0, 50e6, 100e6, 150e6, 200e6, 150e6, 100e6, 50e6, 100.0};
        std::vector<double> amps = {0.05, 0.1, 0.15, 0.2, 0.35, 0.4, 0.7, 0.8, 0.9};
        std::vector<double> phases = {-0.1, 0.0, 0.5, 1.3, 5.2, 8.1, 9.2, 100.0, 101.1};
        const double dcOffset (0.1);
        VERBOSE (DSP.DefineSineWaveform("SineWave1", awgPin_1, amps[0], dcOffset, tones[0], phases[0], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", awgPin_1, amps[1], dcOffset, tones[1], phases[1], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", awgPin_1, amps[2], dcOffset, tones[2], phases[2], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave4", awgPin_1, amps[3], dcOffset, tones[3], phases[3], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave5", awgPin_1, amps[4], dcOffset, tones[4], phases[4], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave6", awgPin_1, amps[5], dcOffset, tones[5], phases[5], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave7", awgPin_1, amps[6], dcOffset, tones[6], phases[6], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave8", awgPin_1, amps[7], dcOffset, tones[7], phases[7], 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave9", awgPin_1, amps[8], dcOffset, tones[8], phases[8], 1000));

        DSPSequenceSetupStruct settings;
        settings.EnableJump = false;
        settings.EnableMarkers = false;
        settings.SingleShotMarkers = false;
        settings.EndTriggerType = DSP_TRIGGER_NONE;
        settings.NotInPhase = true;
        settings.RepeatCount = 0;
        settings.LoopCount = 0;
        settings.ExtraSamples = 0;
        settings.LoopToWavelet = "";
        settings.Flag = DSP_SEQUENCER_FLAG_NONE;
        settings.FlagValue = false;
        settings.AllFlagsValue = 0;
        settings.JumpMode = DSP_JUMP_IMMEDIATE;

        settings.WaveletName = "MyWavelet1";
        settings.WaveformName = "SineWave1";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet2";
        settings.WaveformName = "SineWave2";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet3";
        settings.WaveformName = "SineWave3";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet4";
        settings.WaveformName = "SineWave4";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet5";
        settings.WaveformName = "SineWave5";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet6";
        settings.WaveformName = "SineWave6";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet7";
        settings.WaveformName = "SineWave7";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet8";
        settings.WaveformName = "SineWave8";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));
        settings.WaveletName = "MyWavelet9";
        settings.WaveformName = "SineWave9";
        VERBOSE (DSP.AddWavelet("Sequence1", settings));

        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("Sequence1"), DSP.GetSequenceNames(awgPin_1_AP)));
        VERBOSE_CHECK (checkEqual(9, DSP.GetWaveletCount("Sequence1")));
        DSPSequenceSetupStruct newSettings1 = DSP.GetWaveletSettings("Sequence1", 0);
        DSPSequenceSetupStruct newSettings2 = DSP.GetWaveletSettings("Sequence1", 1);
        DSPSequenceSetupStruct newSettings3 = DSP.GetWaveletSettings("Sequence1", 2);
        DSPSequenceSetupStruct newSettings4 = DSP.GetWaveletSettings("Sequence1", 3);
        DSPSequenceSetupStruct newSettings5 = DSP.GetWaveletSettings("Sequence1", 4);
        DSPSequenceSetupStruct newSettings6 = DSP.GetWaveletSettings("Sequence1", 5);
        DSPSequenceSetupStruct newSettings7 = DSP.GetWaveletSettings("Sequence1", 6);
        DSPSequenceSetupStruct newSettings8 = DSP.GetWaveletSettings("Sequence1", 7);
        DSPSequenceSetupStruct newSettings9 = DSP.GetWaveletSettings("Sequence1", 8);
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave1"), newSettings1.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave2"), newSettings2.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave3"), newSettings3.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave4"), newSettings4.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave5"), newSettings5.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave6"), newSettings6.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave7"), newSettings7.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave8"), newSettings8.WaveformName));
        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("SineWave9"), newSettings9.WaveformName));

        VERBOSE (DSP.Select("Sequence1", awgPin_1));
        VERBOSE (DSP.Prepare());

        // Check register for DC Offset
        unsigned int vosVal = round(dcOffset / SRC_VOS_DAC_REF_VAL_LSB);
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        // Check register for tone, amplitude, and phase
        VERBOSE (regWrite(awgPin_1, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        for (int ii(0); ii < 9; ++ii) {
            if (isDebug()) std::cout << "Checking SRC_TONE_SEQ register, SineWave" << (ii+1) << std::endl;
            unsigned int toneVal = round(tones[ii] / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            unsigned int ampVal = round(amps[ii] / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            unsigned int phaseVal = round(phases[ii] / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
            CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, toneVal);
            CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        CHECK_REGISTER(awgPin_1_AP, SRC_TONE_SEQ_CTRL, SRC_TONE_SEQ_CTRL_NUM_STEPS, SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET, 9);

        VERBOSE (DSP.DeleteSequence("Sequence1")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("SineWave1"));
        VERBOSE (DSP.DeleteWaveform("SineWave2"));
        VERBOSE (DSP.DeleteWaveform("SineWave3"));
        VERBOSE (DSP.DeleteWaveform("SineWave4"));
        VERBOSE (DSP.DeleteWaveform("SineWave5"));
        VERBOSE (DSP.DeleteWaveform("SineWave6"));
        VERBOSE (DSP.DeleteWaveform("SineWave7"));
        VERBOSE (DSP.DeleteWaveform("SineWave8"));
        VERBOSE (DSP.DeleteWaveform("SineWave9"));
    }

    // ------------------------------------------------------------------------------------------
    // Test at valid amplitude limits
    {
        VERBOSE (DSP.DefineSequence("MaxLimitAmplitudeSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 1.0, 0.05, 100e6, 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("MaxLimitAmplitudeSequence", settings1));
        VERBOSE (DSP.Select("MaxLimitAmplitudeSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(1.0, DSP.GetSineAmplitude("MyWavelet1"), delta));
        unsigned int ampVal = round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        VERBOSE (DSP.DeleteSequence("MaxLimitAmplitudeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));

        VERBOSE (DSP.DefineSequence("MinLimitAmplitudeSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.0, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.AddWavelet("MinLimitAmplitudeSequence", settings1));
        VERBOSE (DSP.Select("MinLimitAmplitudeSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(0.0, DSP.GetSineAmplitude("MyWavelet1"), delta));
        ampVal = round(0.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        VERBOSE (DSP.DeleteSequence("MinLimitAmplitudeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));

        // With 50 ohm DUT Impedance
        VERBOSE (DSP.DefineSequence("MaxLimitAmplitudeImpedanceSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.5, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.SetRange("MaxLimitAmplitudeImpedanceSequence", 0.5));
        VERBOSE (DSP.AddWavelet("MaxLimitAmplitudeImpedanceSequence", settings1));
        VERBOSE (DSP.Select("MaxLimitAmplitudeImpedanceSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(0.5, DSP.GetSineAmplitude("MyWavelet1"), delta));
        ampVal = round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX)); // Reset back to Hi-Z
        VERBOSE (DSP.DeleteSequence("MaxLimitAmplitudeImpedanceSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }

    // ------------------------------------------------------------------------------------------
    // Test at valid tone frequency limits
    {
        VERBOSE (DSP.DefineSequence("MaxLimitFrequencySequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.1, 0.05, 200e6, 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("MaxLimitFrequencySequence", settings1));
        VERBOSE (DSP.Select("MaxLimitFrequencySequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(200e6, DSP.GetSineFrequency("MyWavelet1"), delta));
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(200e6/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        VERBOSE (DSP.DeleteSequence("MaxLimitFrequencySequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));

        VERBOSE (DSP.DefineSequence("MinLimitFrequencySequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.1, 0.05, 100.0, 0.0, 1000));
        VERBOSE (DSP.AddWavelet("MinLimitFrequencySequence", settings1));
        VERBOSE (DSP.Select("MinLimitFrequencySequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(100.0, DSP.GetSineFrequency("MyWavelet1"), delta));
        VERBOSE (regWrite(apPins_noConstraints, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, static_cast<unsigned int>(static_cast<int>(round(100.0/SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]))));
        VERBOSE (DSP.DeleteSequence("MinLimitFrequencySequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }

    // ------------------------------------------------------------------------------------------
    // Test at valid DC offset limits
    {
        VERBOSE (DSP.DefineSequence("MaxLimitOffsetSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.1, 0.650, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.SetRange("MaxLimitOffsetSequence", 1.0));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("MaxLimitOffsetSequence", settings1));
        VERBOSE (DSP.Select("MaxLimitOffsetSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(0.650, DSP.GetSineOffset("MyWavelet1"), delta));
        unsigned vosVal = static_cast<unsigned>((0.650/SRC_VOS_DAC_REF_VAL_LSB) + 0.5);
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        VERBOSE (DSP.DeleteSequence("MaxLimitOffsetSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));

        VERBOSE (DSP.DefineSequence("MinLimitOffsetSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.1, -0.650, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetRange("MinLimitOffsetSequence", 1.0));
        VERBOSE (DSP.AddWavelet("MinLimitOffsetSequence", settings1));
        VERBOSE (DSP.Select("MinLimitOffsetSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(-0.650, DSP.GetSineOffset("MyWavelet1"), delta));
        vosVal = static_cast<unsigned>(static_cast<int>((-0.650/SRC_VOS_DAC_REF_VAL_LSB) - 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, (vosVal & 0x0000ffff));
        VERBOSE (DSP.DeleteSequence("MinLimitOffsetSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));

        // With 50 ohm DUT Impedance
        VERBOSE (DSP.DefineSequence("MaxLimitOffsetImpedanceSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.1, 0.325, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetRange("MaxLimitOffsetImpedanceSequence", 0.5));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.AddWavelet("MaxLimitOffsetImpedanceSequence", settings1));
        VERBOSE (DSP.Select("MaxLimitOffsetImpedanceSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(0.325, DSP.GetSineOffset("MyWavelet1"), delta));
        vosVal = static_cast<unsigned>(static_cast<int>((0.650/SRC_VOS_DAC_REF_VAL_LSB) + 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, vosVal);
        VERBOSE (DSP.DeleteSequence("MaxLimitOffsetImpedanceSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));

        VERBOSE (DSP.DefineSequence("MinLimitOffsetImpedanceSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.1, -0.325, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetRange("MinLimitOffsetImpedanceSequence", 0.5));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0));
        VERBOSE (DSP.AddWavelet("MinLimitOffsetImpedanceSequence", settings1));
        VERBOSE (DSP.Select("MinLimitOffsetImpedanceSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK (checkClose(-0.325, DSP.GetSineOffset("MyWavelet1"), delta));
        vosVal = static_cast<unsigned>(static_cast<int>((-0.650/SRC_VOS_DAC_REF_VAL_LSB) - 0.5));
        CHECK_REGISTER(awgPin_1, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, (vosVal & 0x0000ffff));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX)); // Reset back to Hi-Z
        VERBOSE (DSP.DeleteSequence("MinLimitOffsetImpedanceSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }

    // ------------------------------------------------------------------------------------------
    // Test at max limit: 512 wavelets
    {
        VERBOSE (DSP.DefineSequence("512WaveletsSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MySineWave", allPins, 0.1, 0.1, 100e6, 0.1, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        DSPSequenceSetupStruct settings("SineWavelet", "MySineWave");
        for (int ii(0); ii < 512; ++ii)
          VERBOSE (DSP.AddWavelet("512WaveletsSequence", settings));
        VERBOSE (DSP.SetRange("512WaveletsSequence", 1.0));
        VERBOSE (DSP.Select("512WaveletsSequence", allPins));
        VERBOSE (DSP.Prepare());
        VERBOSE_CHECK ("512WaveletsSequence" == DSP.GetSequenceNames(awgPin_1_AP));
        VERBOSE_CHECK (checkEqual(512, DSP.GetWaveletCount("512WaveletsSequence")));
        // Check register for tone, amplitude, and phase
        VERBOSE (regWrite(allPins, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
        for (int ii(0); ii < 512; ++ii) {
          unsigned int toneVal = round(100e6 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
          unsigned int ampVal = round(0.1 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
          unsigned int phaseVal = round(0.1 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
          CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, toneVal);
          CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        CHECK_REGISTER(apPins_noConstraints, SRC_TONE_SEQ_CTRL, SRC_TONE_SEQ_CTRL_NUM_STEPS, SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET, 0);
        VERBOSE (DSP.DeleteSequence("512WaveletsSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MySineWave"));
    }

    // ------------------------------------------------------------------------------------------
    // Different Sequences for different channels
    {
        VERBOSE (DSP.DefineSequence("Sequence1", awgPin_1));
        VERBOSE (DSP.DefineSequence("Sequence2", awgPin_2));
        VERBOSE (DSP.DefineSequence("Sequence3", awgPin_3));
        VERBOSE (DSP.DefineSequence("Sequence4", awgPin_4));
        VERBOSE (DSP.DefineSequence("Sequence5", awgPin_5));
        VERBOSE (DSP.DefineSequence("Sequence6", awgPin_6));
        vector<double> myTones = {200e5, 220e5, 250e5, 270e5, 100e6, 120e6};
        //                                Waveform      Pins    Amp  Offset Freq  Phase Points 
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", awgPin_1, 0.1,  0.1, 200e5, 1.0,   1000));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet2", awgPin_2, 0.2,  0.2, 220e5, 10.0,  1000));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet3", awgPin_3, 0.3,  0.3, 250e5, 100.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet4", awgPin_4, 0.4,  0.2, 270e5, 10e2,  1000));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet5", awgPin_5, 0.5, -0.1, 100e6, 10e3,  1000));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet6", awgPin_6, 0.6, -0.2, 120e6, 10e4,  1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        DSPSequenceSetupStruct settings2("wave2", "MyWavelet2");
        DSPSequenceSetupStruct settings3("wave3", "MyWavelet3");
        DSPSequenceSetupStruct settings4("wave4", "MyWavelet4");
        DSPSequenceSetupStruct settings5("wave5", "MyWavelet5");
        DSPSequenceSetupStruct settings6("wave6", "MyWavelet6");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence2", settings2));
        VERBOSE (DSP.AddWavelet("Sequence3", settings3));
        VERBOSE (DSP.AddWavelet("Sequence4", settings4));
        VERBOSE (DSP.AddWavelet("Sequence5", settings5));
        VERBOSE (DSP.AddWavelet("Sequence6", settings6));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.SetRange("Sequence1", 1.0));
        VERBOSE (DSP.SetRange("Sequence2", 1.0));
        VERBOSE (DSP.SetRange("Sequence3", 1.0));
        VERBOSE (DSP.SetRange("Sequence4", 1.0));
        VERBOSE (DSP.SetRange("Sequence5", 1.0));
        VERBOSE (DSP.SetRange("Sequence6", 1.0));
        VERBOSE (DSP.Select("Sequence1", awgPin_1));
        VERBOSE (DSP.Select("Sequence2", awgPin_2));
        VERBOSE (DSP.Select("Sequence3", awgPin_3));
        VERBOSE (DSP.Select("Sequence4", awgPin_4));
        VERBOSE (DSP.Select("Sequence5", awgPin_5));
        VERBOSE (DSP.Select("Sequence6", awgPin_6));
        VERBOSE (DSP.Prepare());

        VERBOSE_CHECK (checkEqual(awgPin_1_AP, StringS("Sequence1"), DSP.GetSequenceNames(awgPin_1_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_2_AP, StringS("Sequence2"), DSP.GetSequenceNames(awgPin_2_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_3_AP, StringS("Sequence3"), DSP.GetSequenceNames(awgPin_3_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_4_AP, StringS("Sequence4"), DSP.GetSequenceNames(awgPin_4_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_5_AP, StringS("Sequence5"), DSP.GetSequenceNames(awgPin_5_AP)));
        VERBOSE_CHECK (checkEqual(awgPin_6_AP, StringS("Sequence6"), DSP.GetSequenceNames(awgPin_6_AP)));
        VERBOSE_CHECK (checkEqual(1, DSP.GetWaveletCount("Sequence1")));
        VERBOSE_CHECK (checkEqual(1, DSP.GetWaveletCount("Sequence2")));
        VERBOSE_CHECK (checkEqual(1, DSP.GetWaveletCount("Sequence3")));
        VERBOSE_CHECK (checkEqual(1, DSP.GetWaveletCount("Sequence4")));
        VERBOSE_CHECK (checkEqual(1, DSP.GetWaveletCount("Sequence5")));
        VERBOSE_CHECK (checkEqual(1, DSP.GetWaveletCount("Sequence6")));

        // Check register for tone, amplitude, and phase
        vector<PinML> myPins = {awgPin_1, awgPin_2, awgPin_3, awgPin_4, awgPin_5, awgPin_6};
        vector<PinM> myPin = {awgPin_1_AP, awgPin_2_AP, awgPin_3_AP, awgPin_4_AP, awgPin_5_AP, awgPin_6_AP};
        double myAmp (0.1), myPhase (1.0);
        for (int ii(0); ii < myPins.size(); ++ii) {
            VERBOSE (regWrite(myPins[ii], SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
            unsigned int toneVal = round(myTones[ii] / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            unsigned int ampVal = round(myAmp / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            unsigned int phaseVal = round(myPhase / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
            CHECK_REGISTER(myPin[ii], SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, toneVal);
            CHECK_REGISTER(myPin[ii], SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
            CHECK_REGISTER(myPin[ii], SRC_TONE_SEQ_CTRL, SRC_TONE_SEQ_CTRL_NUM_STEPS, SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET, 1);
            myAmp += 0.1;
            myPhase *= 10;
        }

        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("Sequence1"));
        VERBOSE (DSP.DeleteSequence("Sequence2"));
        VERBOSE (DSP.DeleteSequence("Sequence3"));
        VERBOSE (DSP.DeleteSequence("Sequence4"));
        VERBOSE (DSP.DeleteSequence("Sequence5"));
        VERBOSE (DSP.DeleteSequence("Sequence6"));

        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
        VERBOSE (DSP.DeleteWaveform("MyWavelet2"));
        VERBOSE (DSP.DeleteWaveform("MyWavelet3"));
        VERBOSE (DSP.DeleteWaveform("MyWavelet4"));
        VERBOSE (DSP.DeleteWaveform("MyWavelet5"));
        VERBOSE (DSP.DeleteWaveform("MyWavelet6"));
    }
} // TEST(AwgSequencing)
#endif

#ifdef TEST_AWG_SEQUENCING_NEGATIVE
TEST(AwgSequencingNegative)
{
    PrintTestName();
    PinML allPins("allDspPins");
    PinML awg78p("awg7ap+awg7bp+awg8ap+awg8bp");
    PinML awg78n("awg7an+awg7bn+awg8an+awg8bn");
  
    // ------------------------------------------------------------------------------------------
    // Invalid Amplitude Values
    {
        VERBOSE (DSP.DefineSequence("LargeAmplitudeSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 1.01, 0.05, 100e6, 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("LargeAmplitudeSequence", settings1));
        VERBOSE (DSP.Select("LargeAmplitudeSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("LargeAmplitudeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
  
        VERBOSE (DSP.DefineSequence("NegativeAmplitudeSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, -0.01, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.AddWavelet("NegativeAmplitudeSequence", settings1));
        VERBOSE (DSP.Select("NegativeAmplitudeSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("NegativeAmplitudeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Invalid Amplitude Value due to DUT Impedance
    {
        VERBOSE (DSP.DefineSequence("InvalidAmplitudeSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.51, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0)); // set impedance to 50 ohm
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("InvalidAmplitudeSequence", settings1));
        VERBOSE (DSP.Select("InvalidAmplitudeSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX)); // reset impedance back to Hi-Z
        VERBOSE (DSP.DeleteSequence("InvalidAmplitudeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Invalid DC Offset Values
    {
        VERBOSE (DSP.DefineSequence("InvalidPositiveOffsetSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.05, 0.651, 100e6, 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("InvalidPositiveOffsetSequence", settings1));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        VERBOSE (DSP.Select("InvalidPositiveOffsetSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("InvalidPositiveOffsetSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
  
        VERBOSE (DSP.DefineSequence("InvalidNegativeOffsetSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.8, -0.651, 100e6, 0.0, 1000));
        VERBOSE (DSP.AddWavelet("InvalidNegativeOffsetSequence", settings1));
        VERBOSE (DSP.Select("InvalidNegativeOffsetSequence", allPins));
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("InvalidNegativeOffsetSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Invalid DC Offset Values due to DUT Impedance
    {
        VERBOSE (DSP.DefineSequence("InvalidPositiveOffsetImpedanceSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.05, 0.326, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0)); // set impedance to 50 ohm
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("InvalidPositiveOffsetImpedanceSequence", settings1));
        VERBOSE (DSP.Select("InvalidPositiveOffsetImpedanceSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("InvalidPositiveOffsetImpedanceSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
  
        VERBOSE (DSP.DefineSequence("InvalidNegativeOffsetImpedanceSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.05, -0.326, 100e6, 0.0, 1000));
        VERBOSE (DSP.SetDUTImpedance(allPins, 50.0)); // set impedance to 50 ohm
        VERBOSE (DSP.AddWavelet("InvalidNegativeOffsetImpedanceSequence", settings1));
        VERBOSE (DSP.Select("InvalidNegativeOffsetImpedanceSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.SetDUTImpedance(allPins, DBL_MAX)); // reset impedance back to Hi-Z
        VERBOSE (DSP.DeleteSequence("InvalidNegativeOffsetImpedanceSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Invalid SineWave tone frequency values
    {
        VERBOSE (DSP.DefineSequence("LargeFrequencySequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.05, 0.1, ((200e6)+0.25), 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("LargeFrequencySequence", settings1));
        VERBOSE (DSP.Select("LargeFrequencySequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("LargeFrequencySequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
  
        VERBOSE (DSP.DefineSequence("SmallFrequencySequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.05, 0.1, (0.0-0.25), 0.0, 1000));
        VERBOSE (DSP.AddWavelet("SmallFrequencySequence", settings1));
        VERBOSE (DSP.Select("SmallFrequencySequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("SmallFrequencySequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
  
    // ------------------------------------------------------------------------------------------
    // More than 512 wavelets
    {
        VERBOSE (DSP.DefineSequence("Over512WaveletsSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("SineWave", allPins, 0.05, 0.1, 100e6, 0.0, 1000));
        DSPSequenceSetupStruct settings("SineWavelet", "SineWave");
        for (int ii(0); ii < 513; ++ii)
            VERBOSE (DSP.AddWavelet("Over512WaveletsSequence", settings));
        VERBOSE (DSP.Select("Over512WaveletsSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("Over512WaveletsSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("SineWave"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Different DC Offsets
    {
        VERBOSE (DSP.DefineSequence("DCOffsetSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.05, 100e6, 0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet2", allPins, 0.05, 0.1, 100e6, 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        DSPSequenceSetupStruct settings2("wave2", "MyWavelet2");
        VERBOSE (DSP.AddWavelet("DCOffsetSequence", settings1));
        VERBOSE (DSP.AddWavelet("DCOffsetSequence", settings2));
        VERBOSE (DSP.Select("DCOffsetSequence", allPins));
        NEGATIVE (DSP.Prepare());
        VERBOSE (DSP.DeleteSequence("DCOffsetSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
        VERBOSE (DSP.DeleteWaveform("MyWavelet2"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Invalid setup struct settings
    DSPSequenceSetupStruct settings;
    settings.WaveformName = "MyWavelet1";
    settings.WaveletName = "MySineWave1";
    settings.EnableJump = false;
    settings.EnableMarkers = false;
    settings.SingleShotMarkers = false;
    settings.EndTriggerType = DSP_TRIGGER_NONE;
    settings.NotInPhase = true;
    settings.RepeatCount = 0;
    settings.LoopCount = 0;
    settings.ExtraSamples = 0;
    settings.LoopToWavelet = "";
    settings.Flag = DSP_SEQUENCER_FLAG_NONE;
    settings.FlagValue = false;
    settings.AllFlagsValue = 0;
    settings.JumpMode = DSP_JUMP_IMMEDIATE;
    // Invalid All Flags Value
    {
        VERBOSE (DSP.DefineSequence("InvalidAllFlagsValueSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.AllFlagsValue = 29;
        VERBOSE (DSP.AddWavelet("InvalidAllFlagsValueSequence", settings));
        VERBOSE (DSP.Select("InvalidAllFlagsValueSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.AllFlagsValue = 0;
        VERBOSE (DSP.DeleteSequence("InvalidAllFlagsValueSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }  
    // Invalid Enable Jump
    {
        VERBOSE (DSP.DefineSequence("InvalidEnableJumpSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.EnableJump = true;
        VERBOSE (DSP.AddWavelet("InvalidEnableJumpSequence", settings));
        VERBOSE (DSP.Select("InvalidEnableJumpSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.EnableJump = false;
        VERBOSE (DSP.DeleteSequence("InvalidEnableJumpSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Enable Markers
    {
        VERBOSE (DSP.DefineSequence("InvalidEnableMarkersSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.EnableMarkers = true;
        VERBOSE (DSP.AddWavelet("InvalidEnableMarkersSequence", settings));
        VERBOSE (DSP.Select("InvalidEnableMarkersSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.EnableMarkers = false;
        VERBOSE (DSP.DeleteSequence("InvalidEnableMarkersSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid EndTriggerType
    {
        VERBOSE (DSP.DefineSequence("InvalidEndTriggerTypeSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.EndTriggerType = DSP_TRIGGER_START;
        VERBOSE (DSP.AddWavelet("InvalidEndTriggerTypeSequence", settings));
        VERBOSE (DSP.Select("InvalidEndTriggerTypeSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.EndTriggerType = DSP_TRIGGER_NONE;
        VERBOSE (DSP.DeleteSequence("InvalidEndTriggerTypeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Extra Samples
    {
        VERBOSE (DSP.DefineSequence("InvalidExtraSamplesSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.ExtraSamples = 10;
        VERBOSE (DSP.AddWavelet("InvalidExtraSamplesSequence", settings));
        VERBOSE (DSP.Select("InvalidExtraSamplesSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.ExtraSamples = 0;
        VERBOSE (DSP.DeleteSequence("InvalidExtraSamplesSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Flag
    {
        VERBOSE (DSP.DefineSequence("InvalidFlagSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.Flag = DSP_SEQUENCER_FLAG_1;
        VERBOSE (DSP.AddWavelet("InvalidFlagSequence", settings));
        VERBOSE (DSP.Select("InvalidFlagSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.Flag = DSP_SEQUENCER_FLAG_NONE;
        VERBOSE (DSP.DeleteSequence("InvalidFlagSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Flag Value
    {
        VERBOSE (DSP.DefineSequence("InvalidFlagValueSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.FlagValue = true;
        VERBOSE (DSP.AddWavelet("InvalidFlagValueSequence", settings));
        VERBOSE (DSP.Select("InvalidFlagValueSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.FlagValue = false;
        VERBOSE (DSP.DeleteSequence("InvalidFlagValueSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Jump Mode
    {
        VERBOSE (DSP.DefineSequence("InvalidJumpModeSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.JumpMode = DSP_JUMP_SEAMLESS;
        VERBOSE (DSP.AddWavelet("InvalidJumpModeSequence", settings));
        VERBOSE (DSP.Select("InvalidJumpModeSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.JumpMode = DSP_JUMP_IMMEDIATE;
        VERBOSE (DSP.DeleteSequence("InvalidJumpModeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Loop Count
    {
        VERBOSE (DSP.DefineSequence("InvalidLoopCountSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.LoopCount = 100;
        VERBOSE (DSP.AddWavelet("InvalidLoopCountSequence", settings));
        VERBOSE (DSP.Select("InvalidLoopCountSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.LoopCount = 0;
        VERBOSE (DSP.DeleteSequence("InvalidLoopCountSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Loop To Wavelet
    {
        VERBOSE (DSP.DefineSequence("InvalidLoopToWaveletSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.LoopToWavelet = "myWavelet";
        VERBOSE (DSP.AddWavelet("InvalidLoopToWaveletSequence", settings));
        VERBOSE (DSP.Select("InvalidLoopToWaveletSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.LoopToWavelet = "";
        VERBOSE (DSP.DeleteSequence("InvalidLoopToWaveletSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid NotInPhase
    {
        VERBOSE (DSP.DefineSequence("InvalidNotInPhaseSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.NotInPhase = false;
        VERBOSE (DSP.AddWavelet("InvalidNotInPhaseSequence", settings));
        VERBOSE (DSP.Select("InvalidNotInPhaseSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.NotInPhase = true;
        VERBOSE (DSP.DeleteSequence("InvalidNotInPhaseSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid Repeat Count
    {
        VERBOSE (DSP.DefineSequence("InvalidRepeatCountSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.RepeatCount = 10;
        VERBOSE (DSP.AddWavelet("InvalidRepeatCountSequence", settings));
        VERBOSE (DSP.Select("InvalidRepeatCountSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.RepeatCount = 0;
        VERBOSE (DSP.DeleteSequence("InvalidRepeatCountSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid SingleShotMarkers
    {
        VERBOSE (DSP.DefineSequence("InvalidSingleShotSequence", allPins));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", allPins, 0.04, 0.1, 100e6, 0.0, 1000));
        settings.SingleShotMarkers = true;
        VERBOSE (DSP.AddWavelet("InvalidSingleShotSequence", settings));
        VERBOSE (DSP.Select("InvalidSingleShotSequence", allPins));
        NEGATIVE (DSP.Prepare());
        settings.SingleShotMarkers = false;
        VERBOSE (DSP.DeleteSequence("InvalidSingleShotSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Pins on different channels
    {
        VERBOSE (DSP.DefineSineWaveform("SineWave1", awgPin_1, 0.05, 0.1, 100e6, -0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", awgPin_2, 0.25, 0.1, 100e6,  0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", awgPin_3, 0.55, 0.1, 200e6,  0.1, 1000));
        VERBOSE (DSP.DefineSequence("Sequence1", awgPin_1+awgPin_2+awgPin_3));
  
        DSPSequenceSetupStruct settings1("SineWavelet1", "SineWave1");
        DSPSequenceSetupStruct settings2("SineWavelet2", "SineWave2");
        DSPSequenceSetupStruct settings3("SineWavelet3", "SineWave3");
        VERBOSE (DSP.AddWavelet("Sequence1", settings1));
        VERBOSE (DSP.AddWavelet("Sequence1", settings2));
        VERBOSE (DSP.AddWavelet("Sequence1", settings3));
  
        VERBOSE (DSP.Select("Sequence1", awgPin_1+awgPin_2+awgPin_3));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("Sequence1"));
        VERBOSE (DSP.DeleteWaveform("SineWave1"));
        VERBOSE (DSP.DeleteWaveform("SineWave2"));
        VERBOSE (DSP.DeleteWaveform("SineWave3"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Non-sine waveform
    {
        // Complex Waveform
        VERBOSE (DSP.DefineSequence("ComplexSequence", allPins));
        VERBOSE (DSP.DefineComplexWaveform("ComplexWaveform", allPins));
        DSPSequenceSetupStruct settingsComplex("complexWave", "ComplexWaveform");
        VERBOSE (DSP.AddWavelet("ComplexSequence", settingsComplex));
        VERBOSE (DSP.Select("ComplexSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("ComplexSequence"));
        VERBOSE (DSP.DeleteWaveform("ComplexWaveform"));
  
        // Null Waveform
        VERBOSE (DSP.DefineSequence("NullSequence", allPins));
        VERBOSE (DSP.DefineNullWaveform("NullWaveform", allPins, 100e6));
        DSPSequenceSetupStruct settingsNull("nullWave", "NullWaveform");
        VERBOSE (DSP.AddWavelet("NullSequence", settingsNull));
        VERBOSE (DSP.Select("NullSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("NullSequence"));
        VERBOSE (DSP.DeleteWaveform("NullWaveform"));
  
        // Ramp Waveform
        VERBOSE (DSP.DefineSequence("RampSequence", allPins));
        VERBOSE (DSP.DefineRampWaveform("RampWaveform", allPins, 0.1, 1.0, 100));
        DSPSequenceSetupStruct settingsRamp("rampWave", "RampWaveform");
        VERBOSE (DSP.AddWavelet("RampSequence", settingsRamp));
        VERBOSE (DSP.Select("RampSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("RampSequence"));
        VERBOSE (DSP.DeleteWaveform("RampWaveform"));
  
        // Triangle Waveform
        VERBOSE (DSP.DefineSequence("TriangleSequence", allPins));
        VERBOSE (DSP.DefineTriangleWaveform("TriangleWaveform", allPins, 0.1, 1.0, 100));
        DSPSequenceSetupStruct settingsTriangle("triangleWave", "TriangleWaveform");
        VERBOSE (DSP.AddWavelet("TriangleSequence", settingsTriangle));
        VERBOSE (DSP.Select("TriangleSequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("TriangleSequence"));
        VERBOSE (DSP.DeleteWaveform("TriangleWaveform"));
  
        // Arbitrary Waveform
        VERBOSE (DSP.DefineSequence("MySequence", allPins));
        VERBOSE (DSP.DefineWaveform("MyWaveform", allPins));
        DSPSequenceSetupStruct settings("arbitWave", "MyWaveform");
        VERBOSE (DSP.AddWavelet("MySequence", settings));
        VERBOSE (DSP.Select("MySequence", allPins));
        NEGATIVE (DSP.Prepare());
        // Clean up for next test
        VERBOSE (DSP.DeleteSequence("MySequence"));
        VERBOSE (DSP.DeleteWaveform("MyWaveform"));
    }
  
    // ------------------------------------------------------------------------------------------
    // Invalid amplitude and offset due to pin type constraints (HiZ DUT Impedance)
    {
        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, DBL_MAX));
        VERBOSE (DSP.DefineSequence("PinTypeSequence", awg78p));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", awg78p, 0.5, 0.2, 100e6, 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("PinTypeSequence", settings1));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, 2.5));
        VERBOSE (DSP.Select("PinTypeSequence", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(0.2) + CM(2.5) + amp(0.5) = 3.2 (PT max = 3.0)
        VERBOSE (DSP.DeleteSequence("PinTypeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
  
        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, DBL_MAX));
        VERBOSE (DSP.DefineSequence("PinTypeSequence", awg78p));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", awg78p, 0.3, -0.2, 100e6, 0.0, 1000));
        VERBOSE (DSP.AddWavelet("PinTypeSequence", settings1));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, -0.7));
        VERBOSE (DSP.Select("PinTypeSequence", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(-0.2) + CM(-0.7) - amp(0.3) = -1.2 (PT min = -1.0)
        VERBOSE (DSP.DeleteSequence("PinTypeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
    // Invalid amplitude and offset due to pin type constraints (50 ohm DUT Impedance)
    {
        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, 50.0)); // set DUT Impedance to 50
        VERBOSE (DSP.DefineSequence("PinTypeSequence", awg78p));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", awg78p, 0.2, 0.1, 100e6, 0.0, 1000));
        DSPSequenceSetupStruct settings1("wave1", "MyWavelet1");
        VERBOSE (DSP.AddWavelet("PinTypeSequence", settings1));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, 1.3));
        VERBOSE (DSP.Select("PinTypeSequence", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(0.1) + CM(1.3) + amp(0.2) = 1.6 (PT max = 1.5)
        VERBOSE (DSP.DeleteSequence("PinTypeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
  
        VERBOSE (DSP.SetOffsetMode(awg78p, DSP_OFFSET_INTERNAL));
        VERBOSE (DSP.SetDUTImpedance(awg78p, 50.0)); // set DUT Impedance to 50
        VERBOSE (DSP.DefineSequence("PinTypeSequence", awg78p));
        VERBOSE (DSP.DefineSineWaveform("MyWavelet1", awg78p, 0.3, -0.1, 100e6, 0.0, 1000));
        VERBOSE (DSP.AddWavelet("PinTypeSequence", settings1));
        VERBOSE (DSP.SetCommonModeOffset(awg78p, -0.3));
        VERBOSE (DSP.Select("PinTypeSequence", awg78p));
        NEGATIVE(DSP.Prepare()); // DC(-0.1) + CM(-0.3) - amp(0.3) = -0.7 (PT min = -0.5)
        VERBOSE (DSP.DeleteSequence("PinTypeSequence")); // Clean up for next test
        VERBOSE (DSP.DeleteWaveform("MyWavelet1"));
    }
  
} // TEST(AwgSequencingNegative)
#endif

#ifdef TEST_EXECUTION
TEST(Prepare_Negative)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // Multiple waveforms per channel
    VERBOSE (DSP.DefineSineWaveform("MyAPWaveform", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyANWaveform", awgPin_1_AN, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyBPWaveform", awgPin_1_BP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyBNWaveform", awgPin_1_BN, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.Select("MyAPWaveform", awgPin_1_AP));
    VERBOSE (DSP.Select("MyANWaveform", awgPin_1_AN));
    VERBOSE (DSP.Select("MyBPWaveform", awgPin_1_BP));
    VERBOSE (DSP.Select("MyBNWaveform", awgPin_1_BN));
    VERBOSE (setExtendedValidation(true));
    NEGATIVE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));

    VERBOSE (DSP.DeleteWaveform("MyAPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyANWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBPWaveform"));
    VERBOSE (DSP.DeleteWaveform("MyBNWaveform"));

    // Multiple sequences per channel
    VERBOSE (DSP.DefineSequence("MyAPSequence", awgPin_1_AP));
    VERBOSE (DSP.DefineSequence("MyANSequence", awgPin_1_AN));
    VERBOSE (DSP.DefineSequence("MyBPSequence", awgPin_1_BP));
    VERBOSE (DSP.DefineSequence("MyBNSequence", awgPin_1_BN));
    VERBOSE (DSP.DefineSineWaveform("MyAPWaveform", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyANWaveform", awgPin_1_AN, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyBPWaveform", awgPin_1_BP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyBNWaveform", awgPin_1_BN, 0.1, 0, 100e6, 10, 1000));
    DSP.AddWavelet("MyAPSequence", DSPSequenceSetupStruct("SineWavelet1", "MyAPWaveform"));
    DSP.AddWavelet("MyANSequence", DSPSequenceSetupStruct("SineWavelet2", "MyANWaveform"));
    DSP.AddWavelet("MyBPSequence", DSPSequenceSetupStruct("SineWavelet3", "MyBPWaveform"));
    DSP.AddWavelet("MyBNSequence", DSPSequenceSetupStruct("SineWavelet4", "MyBNWaveform"));

    VERBOSE (DSP.Select("MyAPSequence", awgPin_1_AP));
    VERBOSE (DSP.Select("MyANSequence", awgPin_1_AN));
    VERBOSE (DSP.Select("MyBPSequence", awgPin_1_BP));
    VERBOSE (DSP.Select("MyBNSequence", awgPin_1_BN));
    VERBOSE (setExtendedValidation(true));
    NEGATIVE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));

    VERBOSE (DSP.DeleteSequence("MyAPSequence"));
    VERBOSE (DSP.DeleteSequence("MyANSequence"));
    VERBOSE (DSP.DeleteSequence("MyBPSequence"));
    VERBOSE (DSP.DeleteSequence("MyBNSequence"));

    // Sequence & Waveform for a channel - sequence wins
    VERBOSE (DSP.DefineSequence("MySequence", awgPin_1_AP));
    VERBOSE (DSP.DefineSineWaveform("MyNotWaveletWaveform1", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyNotWaveletWaveform2", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyWaveformWavelet1", awgPin_1_AP, 0.2, 0, 100e6, 10, 1000));
    VERBOSE (DSP.DefineSineWaveform("MyWaveformWavelet2", awgPin_1_AP, 0.3, 0, 110e6, 10, 1000));
    VERBOSE (DSP.AddWavelet("MySequence", DSPSequenceSetupStruct("SineWavelet1", "MyWaveformWavelet1")));
    VERBOSE (DSP.AddWavelet("MySequence", DSPSequenceSetupStruct("SineWavelet2", "MyWaveformWavelet2")));
    VERBOSE (DSP.Select("MySequence", awgPin_1_AP));
    VERBOSE (DSP.Select("MyNotWaveletWaveform1", awgPin_1_AP));
    VERBOSE (DSP.Select("MyNotWaveletWaveform2", awgPin_1_AP));
    VERBOSE (setExtendedValidation(true));
    NEGATIVE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));
    VERBOSE (DSP.DeleteSequence("MySequence"));
    VERBOSE (DSP.DeleteWaveform("MyNotWaveletWaveform1"));
    VERBOSE (DSP.DeleteWaveform("MyNotWaveletWaveform2"));
    VERBOSE (DSP.DeleteWaveform("MyWaveformWavelet1"));
    VERBOSE (DSP.DeleteWaveform("MyWaveformWavelet2"));

    // Empty sequence
    VERBOSE (DSP.DefineSequence("MyEmptySequence", awgPin_1_AP));
    VERBOSE (DSP.Select("MyEmptySequence", awgPin_1_AP));
    setExtendedValidation(true);
    NEGATIVE (DSP.Prepare());
    setExtendedValidation(false);
    VERBOSE (DSP.DeleteSequence("MyEmptySequence"));

    // Verify no extended validation warning for sequence with wavelets
    VERBOSE (DSP.DefineSequence("Sequence1", awgPin_1));
    VERBOSE (DSP.DefineSineWaveform("SineWave1", awgPin_1, 0.1, 0.1, 110e6, 0.0, 1000));
    VERBOSE (DSP.DefineSineWaveform("SineWave2", awgPin_1, 0.2, 0.1, 120e6, 0.1, 1000));
    VERBOSE (DSP.DefineSineWaveform("SineWave3", awgPin_1, 0.3, 0.1, 130e6, 0.2, 1000));
    VERBOSE (DSP.AddWavelet("Sequence1", DSPSequenceSetupStruct("SineWavelet1", "SineWave1")));
    VERBOSE (DSP.AddWavelet("Sequence1", DSPSequenceSetupStruct("SineWavelet2", "SineWave2")));
    VERBOSE (DSP.AddWavelet("Sequence1", DSPSequenceSetupStruct("SineWavelet3", "SineWave3")));
    VERBOSE (setExtendedValidation(true));
    VERBOSE (DSP.Select("Sequence1", awgPin_1));
    VERBOSE (DSP.Prepare());
    VERBOSE (setExtendedValidation(false));
    VERBOSE (DSP.DeleteSequence("Sequence1"));
    VERBOSE (DSP.DeleteWaveform("SineWave1"));
    VERBOSE (DSP.DeleteWaveform("SineWave2"));
    VERBOSE (DSP.DeleteWaveform("SineWave3"));
}

TEST(StartStopWait_Negative)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // no prepare
    VERBOSE(DSP.Initialize(awgPin_1_AP)); // to unprepare
    NEGATIVE(DSP.Start(awgPin_1_AP)); // error
    VERBOSE(DSP.SetDUTImpedance(allPins, DBL_MAX));

    // prepare of any other DSP pins
    VERBOSE(DSP.DefineWaveform("Capture", digPin_1_AP));
    VERBOSE(DSP.SetSampleRate("Capture", 300e6));
    VERBOSE(DSP.SetPoints("Capture", 1024));
    VERBOSE(DSP.Select("Capture", digPin_1_AP));
    VERBOSE(DSP.Prepare());
    VERBOSE (setExtendedValidation(true));
    VERBOSE(DSP.Start(awgPin_1_AP));
    VERBOSE (setExtendedValidation(false));
    VERBOSE(DSP.DeleteWaveform("Capture"));

    // basic test
    VERBOSE(DSP.DefineSineWaveform("BasicWave", allPins, 0.5, 0.1, 1.0e3, 0.0, UTL_VOID));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_DUT));
    VERBOSE(DSP.Select("BasicWave", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(setExtendedValidation(true));
    VERBOSE(DSP.SetCommonModeOffset(awgPin_1_AP, 0.1));
    VERBOSE(DSP.SetStaticDCOutput(awgPin_1_AP, 0.11));
    VERBOSE(DSP.SetDUTImpedance(awgPin_1_AP, 10.0));
    VERBOSE(DSP.Start(awgPin_1_AP));
    VERBOSE(setExtendedValidation(false));
    VERBOSE(DSP.DeleteWaveform("BasicWave"));
}

TEST(StartStopWait_Basic)
{
    PrintTestName();
    PinML allPins("allDspPins");
    // check alarms are cleared can only be tested in HUT
    // check status in DSP_CSR can only be tested in HUT
    // start: clear alarms , arm, start if cputrig : SRC_CSR
    // stop: stop : SRC_CSR
    // wait: statuspoll (sim: always not busy), rd SRC_CSR if any timeout (never timeout in sim)
  
    // no prepare
    VERBOSE(DSP.Initialize(allPins)); // to unprepare
    VERBOSE(DSP.SetDUTImpedance(allPins, DBL_MAX));
    VERBOSE(DSP.Stop(awgPin_1_AP)); // noop
  
    // prepare of any other DSP pins
    VERBOSE(DSP.DefineWaveform("Capture", digPin_1_AP));
    VERBOSE(DSP.SetSampleRate("Capture", 300e6));
    VERBOSE(DSP.SetPoints("Capture", 1024));
    VERBOSE(DSP.Select("Capture", digPin_1_AP));
    VERBOSE(DSP.Prepare());
    //Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
    //cap->setS("Hw.PRISM.AWG.execCmd", "setup");
  
    VERBOSE(DSP.Start(awgPin_1_AP)); // noop
  
    VERBOSE(DSP.Stop(awgPin_1_AP)); // noop
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.Wait(allPins)));
  
    // basic test
    VERBOSE(DSP.DefineSineWaveform("BasicWave", allPins, 0.5, 0.1, 1.0e3, 0.0, UTL_VOID));
    VERBOSE(DSP.Select("BasicWave", allPins));
    VERBOSE(DSP.Prepare());
    //cap->setS("Hw.PRISM.AWG.execCmd", "setup");
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 0);
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 0);
  
    // PinM
    VERBOSE(DSP.Start(awgPin_1_AP));
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 1);
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 1);
    // restart
    VERBOSE(DSP.Start(awgPin_1_AP));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, false, DSP.Wait(awgPin_1_AP)));
    VERBOSE(DSP.Stop(awgPin_1_AP));
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 0);
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 0);
  
    // PinML
    VERBOSE(DSP.Start(allPins));
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 1);
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 1);
    // restart
    VERBOSE(DSP.Start(allPins));
    VERBOSE(DSP.Stop(allPins));
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 0);
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 0);
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.Wait(allPins)));
  
    // no-op test - ignored parameters for select()
    VERBOSE(DSP.DefineSineWaveform("NoOpWave", allPins, 0.5, 0.1, 1.0e3, 0.0, UTL_VOID));
    VERBOSE(DSP.Select("NoOpWave", allPins, 15, 100)); // Points and Offset are ignored
    VERBOSE(DSP.Prepare());
    
    // PinM
    VERBOSE(DSP.Start(awgPin_1_AP));
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 1);
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 1);
    // restart
    VERBOSE(DSP.Start(awgPin_1_AP));
    VERBOSE_CHECK(checkEqual(awgPin_1_AP, false, DSP.Wait(awgPin_1_AP)));
    VERBOSE(DSP.Stop(awgPin_1_AP));
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 0);
    CHECK_REGISTER(awgPin_1_AP, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 0);
  
    // PinML
    VERBOSE(DSP.Start(allPins));
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 1);
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 1);
    // restart
    VERBOSE(DSP.Start(allPins));
    VERBOSE(DSP.Stop(allPins));
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_TONE_EN, SRC_CSR_TONE_EN_OFFSET, 0);
    CHECK_REGISTER(allPins, SRC_CSR, SRC_CSR_ARM, SRC_CSR_ARM_OFFSET, 0);
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.Wait(allPins)));
}

TEST(Timeout_Negative)
{
    PrintTestName();

    NEGATIVE(DSP.SetTimeout(-1e-12));
    NEGATIVE(DSP.SetTimeout(120.0+1e-12));
}

TEST(Timeout_Basic)
{
    PrintTestName();

    VERBOSE(DSP.SetTimeout(0.0));
    VERBOSE_CHECK(checkClose(0.0, DSP.GetTimeout(), delta));

    VERBOSE (DSP.SetTimeout(120.0));
    VERBOSE_CHECK (checkClose(120.0, DSP.GetTimeout(), delta));

    VERBOSE (DSP.SetTimeout(1.0));
    VERBOSE_CHECK (checkClose(1.0, DSP.GetTimeout(), delta));
}

TEST(OverrangeFlag)
{
    PrintTestName();
    PinML allPins("allDspPins");

    // basic test to ensure no crash (functionality tested in HUT)
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_HI_POS)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_HI_NEG)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_LO_POS)));
    VERBOSE_CHECK(checkEqual(allPins, false, DSP.ReadOverrangeFlag(allPins, DSP_OVERRANGE_LO_NEG)));

    if (isGcov())
    {
      subTestHeader("propMgrAwg->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG)");
      static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
      UTL_PROPERTY_MANAGER *const propMgrAwg(drvMgr->GetDriver("awgprism")->GetPropertyManager());
      BoolM1D returnValue(allPins.GetNumPins());
      VERBOSE (propMgrAwg->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, allPins, returnValue, UTL_VOID));
      VERBOSE_CHECK(checkEqual(allPins, false, returnValue));
    }
}
#endif

#ifdef TEST_DATA_SEQUENCER
TEST(DataSequencerNegative)
{
    // Negative test: Verify generic data sequencer errors are thrown upon calling these API's
    PrintTestName();
    PinML allPins("allDspPins");
    VERBOSE (SEQ.BeginRecording("NegativeTest"));

    // Connections
    // PinM
    NEGATIVE(DSP.GetConnectState(awgPin_1_AP, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectState(awgPin_1_AP, DSP_LOOPBACK));
    NEGATIVE(DSP.GetConnectMode(awgPin_1_AP, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectMode(awgPin_1_AP, DSP_LOOPBACK));
    // PinML
    NEGATIVE(DSP.GetConnectState(allPins, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectState(allPins, DSP_LOOPBACK));
    NEGATIVE(DSP.GetConnectMode(allPins, DSP_TO_DUT));
    NEGATIVE(DSP.GetConnectMode(allPins, DSP_LOOPBACK));

    // Triggers
    NEGATIVE(DSP.GetTriggerDelay(awgPin_1_AP)); // PinM
    NEGATIVE(DSP.GetTriggerDelay(allPins)); // PinML

    // Execution
    NEGATIVE(DSP.ReadOverrangeFlag(awgPin_1_AP)); // PinM
    NEGATIVE(DSP.ReadOverrangeFlag(allPins)); // PinML
    VERBOSE(DSP.SetTimeout(0.51)); // Error for timeout of >0.5
    NEGATIVE(DSP.Wait(awgPin_1_AP)); // PinM
    NEGATIVE(DSP.Wait(allPins)); // PinML

    VERBOSE (SEQ.EndRecording());
    VERBOSE (SEQ.DeleteAll());
}

TEST(DataSequencerPositive)
{
    // Basic positive test: Call API's that support Data Sequencer and verify that no error is thrown
    PrintTestName();
    PinML allPins("allDspPins");
    PinML apPins(awgPin_1_AP+awgPin_2_AP+awgPin_3_AP+awgPin_4_AP+awgPin_5_AP+awgPin_6_AP+awgPin_7_AP+awgPin_8_AP);
    VERBOSE (SEQ.BeginRecording("PositiveTest"));

    // Initialization - PinM
    VERBOSE(DSP.Initialize(awgPin_1_AP));
    // Initialization - PinML
    VERBOSE(DSP.Initialize(allPins));

    // Connections - PinM
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.Connect(awgPin_1_AP, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_TO_DUT));
    VERBOSE(DSP.Disconnect(awgPin_1_AP, DSP_LOOPBACK));
    // Connections - PinML
    VERBOSE(DSP.Connect(apPins, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(DSP.Connect(apPins, DSP_LOOPBACK, DSP_MODE_SE));
    VERBOSE(DSP.Connect(apPins, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.Connect(apPins, DSP_LOOPBACK, DSP_MODE_DIFF));
    VERBOSE(DSP.Disconnect(apPins, DSP_TO_DUT));
    VERBOSE(DSP.Disconnect(apPins, DSP_LOOPBACK));

    // Offset - PinM
    VERBOSE(DSP.SetCommonModeOffset(awgPin_1_AP, 0.1));
    VERBOSE(DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_DUT));
    VERBOSE(DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));
    // Offset - PinML
    VERBOSE(DSP.SetCommonModeOffset(allPins, 0.1));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_DUT));
    VERBOSE(DSP.SetOffsetMode(allPins, DSP_OFFSET_INTERNAL));

    // Triggers - PinM
    VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_START, "mySyncRef1"));
    VERBOSE(DSP.ConnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT, "mySyncRef1"));
    VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_START));
    VERBOSE(DSP.DisconnectTrigger(awgPin_1_AP, DSP_TRIGGER_NEXT));
    // Triggers - PinML
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_START, "mySyncRef1"));
    VERBOSE(DSP.ConnectTrigger(allPins, DSP_TRIGGER_NEXT, "mySyncRef1"));
    VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_START));
    VERBOSE(DSP.DisconnectTrigger(allPins, DSP_TRIGGER_NEXT));

    // DUT Impedance - PinM
    VERBOSE(DSP.SetDUTImpedance(awgPin_1_AP, DBL_MAX));
    // DUT Impedance - PinML
    VERBOSE(DSP.SetDUTImpedance(allPins, DBL_MAX));

    // Execution
    VERBOSE(DSP.DefineSineWaveform("MyWaveform", allPins, 1.0, 0, 100e6, 10, 1000));
    VERBOSE(DSP.SetTimeout(0.1));
    // PinM
    VERBOSE(DSP.Select("MyWaveform", awgPin_1_AP));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(awgPin_1_AP));
    VERBOSE(DSP.Wait(awgPin_1_AP));
    VERBOSE(DSP.Stop(awgPin_1_AP));
    // PinML
    VERBOSE(DSP.Select("MyWaveform", allPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.Start(allPins));
    VERBOSE(DSP.Wait(allPins));
    VERBOSE(DSP.Stop(allPins));

    // Waveforms - PinM
    VERBOSE(DSP.SetStaticDCOutput(awgPin_1_AP, 0.1));
    // Waveforms - PinML
    VERBOSE(DSP.SetStaticDCOutput(allPins, 0.1));

    VERBOSE(DSP.DeleteWaveform("MyWaveform"));
    VERBOSE (SEQ.EndRecording());
    VERBOSE (SEQ.DeleteAll());
}
#endif

#ifdef TEST_MISC
TEST(Miscellaneous)
{
    PrintTestName();

    if (isGcov())
    {
        subTestHeader("AwgCapDriver::DumpChannelSetup - Start");
        VERBOSE(DSP.DefineSineWaveform("MySimpleWaveform", awgPin_1_AP, 0.1, 0, 100e6, 10, 1000));
        VERBOSE(DSP.SetDUTImpedance(awgPin_1_AP, 50.0));
        VERBOSE(DSP.SetOffsetMode(awgPin_1_AP, DSP_OFFSET_INTERNAL));
        VERBOSE(DSP.SetCommonModeOffset(awgPin_1_AP, 0.5));
        VERBOSE(DSP.SetRange("MySimpleWaveform", 0.2));
        VERBOSE(DSP.Select("MySimpleWaveform", awgPin_1_AP));
        VERBOSE(DSP.Prepare());

        Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "setup"));
        VERBOSE(DSP.DeleteWaveform("MySimpleWaveform"));
        subTestHeader("AwgCapDriver::DumpChannelSetup - End");

        subTestHeader("AwgCapDriver::DebugFlags - Start");
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "help"));              // test help/usage information
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgCoefficients=dump"));

        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x2")); // test debug printouts
        VERBOSE(DSP.DefineSineWaveform("MyDebugWaveform", awgPin_1_AP, 0.1, 0, 100e6, 0, 1000));
        VERBOSE(DSP.Select("MyDebugWaveform", awgPin_1_AP));
        VERBOSE(DSP.Prepare());
        VERBOSE(DSP.DeleteWaveform("MyDebugWaveform"));

        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgCoefficients=9,1,0.1,0.2,0.3,0.4")); // invalid channel
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgCoefficients=1,5,0.1,0.2,0.3,0.4")); // invalid range
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x1"));
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "startTO=100000"));    // use default value for testing
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "tagDelay=0"));        // use default value for testing
        VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "Invalid key"));       // test invalid key handling
        subTestHeader("AwgCapDriver::DebugFlags - End");

        subTestHeader("AwgCapDriver::DumpProperty - Start");
        for (int idx(-3); idx < 40; ++idx) { // start at -3 to get invalid property id message
            std::string propId = "property=" + std::to_string(idx);
            Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
            VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", propId));
        }
        subTestHeader("AwgCapDriver::DumpProperty - End");
    }

    subTestHeader("propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS)");
    static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    UTL_PROPERTY_MANAGER *const propMgrAwg(drvMgr->GetDriver("awgprism")->GetPropertyManager());
    StringM1D statusAwgM1D(allChannelsAwg.GetNumPins(), ""), statusAwgexpectedM1D(allChannelsAwg.GetNumPins(), "IDLE");
    VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allChannelsAwg, statusAwgM1D, StringM1D(UTL_VOID)));
    CHECK_EQUAL(statusAwgexpectedM1D, statusAwgM1D);
}
#endif

#ifdef TEST_AMPLITUDE_CORRECTION
TEST(AmplitudeCorrectionSequence)
{
    PrintTestName();
    PinML awgPins(awgPin_1_AP+awgPin_2_AN+awgPin_3_BP+awgPin_4_BN+awgPin_5_AP+awgPin_6_AN+awgPin_7_BP+awgPin_8_BN);

    // Check that amplitude was calibrated correctly using getHwAmpl (real coefficients defaulted in driver)
    subTestHeader("Enable amplitude correction", 2);
    Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x0")); // enable src cal

    double ampl1(0.8), ampl2(0.08), ampl3(0.25);
    for (double frequency(2e3); frequency < 200e5; frequency *= 10) {
        VERBOSE (DSP.DefineSequence("MyAmplitudeCorrectionSequence", awgPins));
        VERBOSE (DSP.DefineSineWaveform("SineWave1", awgPins, ampl1, 0.1, frequency      , 0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", awgPins, ampl2, 0.1, frequency * 1.1, 0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", awgPins, ampl3, 0.1, frequency * 1.2, 0.2, 1000));
        VERBOSE (DSP.AddWavelet("MyAmplitudeCorrectionSequence", DSPSequenceSetupStruct("SineWavelet1", "SineWave1")));
        VERBOSE (DSP.AddWavelet("MyAmplitudeCorrectionSequence", DSPSequenceSetupStruct("SineWavelet2", "SineWave2")));
        VERBOSE (DSP.AddWavelet("MyAmplitudeCorrectionSequence", DSPSequenceSetupStruct("SineWavelet3", "SineWave3")));
        VERBOSE(DSP.SetRange("MyAmplitudeCorrectionSequence", 1.0));
        VERBOSE(DSP.Select("MyAmplitudeCorrectionSequence", awgPins));
        VERBOSE(DSP.Prepare());

        for (PinMLIter piter = awgPins.Begin(); !piter.End(); ++piter) {
            std::ostringstream stm;
            stm << "Frequency = " << frequency << ", Pin = " << (*piter);
            subTestHeader(stm.str().c_str(), 3);
            VERBOSE(regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
            // wavelet #1
            unsigned int ampVal = round(getHwAmpl(*piter, ampl1, frequency, 2, true) / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            unsigned int freqVal = round(frequency / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
            // wavelet #2
            ampVal = round(getHwAmpl(*piter, ampl2, (frequency * 1.1), 2, true) / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            freqVal = round(frequency * 1.1 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
            // wavelet #3
            ampVal = round(getHwAmpl(*piter, ampl3, (frequency * 1.2), 2, true) / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            freqVal = round(frequency * 1.2 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        }
        VERBOSE(DSP.DeleteSequence("MyAmplitudeCorrectionSequence"));
        VERBOSE(DSP.DeleteWaveform("SineWave1"));
        VERBOSE(DSP.DeleteWaveform("SineWave2"));
        VERBOSE(DSP.DeleteWaveform("SineWave3"));
    }

    // Disable cal and see that no correction is applied to the amplitude
    subTestHeader("Disable amplitude correction", 2);
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x1"));
    for (double frequency(2e3); frequency < 200e5; frequency *= 10) {
        VERBOSE (DSP.DefineSequence("MyCalDisabledSequence", awgPins));
        VERBOSE (DSP.DefineSineWaveform("SineWave1", awgPins, ampl1, 0.1, frequency      , 0.0, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave2", awgPins, ampl2, 0.1, frequency * 1.1, 0.1, 1000));
        VERBOSE (DSP.DefineSineWaveform("SineWave3", awgPins, ampl3, 0.1, frequency * 1.2, 0.2, 1000));
        VERBOSE (DSP.AddWavelet("MyCalDisabledSequence", DSPSequenceSetupStruct("SineWavelet1", "SineWave1")));
        VERBOSE (DSP.AddWavelet("MyCalDisabledSequence", DSPSequenceSetupStruct("SineWavelet2", "SineWave2")));
        VERBOSE (DSP.AddWavelet("MyCalDisabledSequence", DSPSequenceSetupStruct("SineWavelet3", "SineWave3")));
        VERBOSE(DSP.SetRange("MyCalDisabledSequence", 1.0));
        VERBOSE(DSP.Select("MyCalDisabledSequence", awgPins));
        VERBOSE(DSP.Prepare());

        for (PinMLIter piter = awgPins.Begin(); !piter.End(); ++piter) {
            std::ostringstream stm;
            stm << "Frequency = " << frequency << ", Pin = " << (*piter);
            subTestHeader(stm.str().c_str(), 3);
            VERBOSE(regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
            // wavelet #1
            unsigned int ampVal = round(ampl1 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            unsigned int freqVal = round(frequency / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
            // wavelet #2
            ampVal = round(ampl2 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            freqVal = round(frequency * 1.1 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
            // wavelet #3
            ampVal = round(ampl3 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
            freqVal = round(frequency * 1.2 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
        }
        VERBOSE(DSP.DeleteSequence("MyCalDisabledSequence"));
        VERBOSE(DSP.DeleteWaveform("SineWave1"));
        VERBOSE(DSP.DeleteWaveform("SineWave2"));
        VERBOSE(DSP.DeleteWaveform("SineWave3"));
    }
}

// This test manipulates the AC cal coefficients, thus it MUST go AFTER any tests that have AC cal enabled.
TEST(AmplitudeCorrectionWaveform)
{
    PrintTestName();
    PinML awgPins(awgPin_1_AP+awgPin_2_AN+awgPin_3_BP+awgPin_4_BN+awgPin_5_AP+awgPin_6_AN+awgPin_7_BP+awgPin_8_BN);
    double range[3] = {0.1, 0.5, 1.0};
    const bool realCoefficients(true);

    // Check that amplitude was calibrated correctly using getHwAmpl (real coefficients defaulted in driver)
    subTestHeader("Apply amplitude correction using default coefficients", 2);
    Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x0")); // enable src cal

    for (int rangeIdx(0); rangeIdx < 3; ++rangeIdx) {
        double ampl = range[rangeIdx];
        for (double frequency(2e3); frequency < 200e5; frequency *= 10) {
            VERBOSE(DSP.DefineSineWaveform("MyAmplitudeCorrectionWaveform", awgPins, ampl, 0, frequency, 0, 1000));
            VERBOSE(DSP.SetRange("MyAmplitudeCorrectionWaveform", ampl));
            VERBOSE(DSP.Select("MyAmplitudeCorrectionWaveform", awgPins));
            VERBOSE(DSP.Prepare());

            for (PinMLIter piter = awgPins.Begin(); !piter.End(); ++piter) {
                std::ostringstream stm;
                stm << "Range = " << ampl << ", Frequency = " << frequency << ", Pin = " << (*piter);
                subTestHeader(stm.str().c_str(), 3);
                unsigned int ampVal = round(getHwAmpl(*piter, (ampl/ampl) , frequency, rangeIdx, realCoefficients) / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
                unsigned int freqVal = round(frequency / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
                VERBOSE(regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
            }
            VERBOSE(DSP.DeleteWaveform("MyAmplitudeCorrectionWaveform"));
        }
    }

    // Set cal coefficients to new arbitrary set and check it was calibrated correctly using getHwAmpl
    subTestHeader("Apply amplitude correction using arbitrary coefficients", 2);
    for (int ch(1); ch <= 8; ++ch) {
        for (int rng(1); rng <= 4; ++rng) {
            double coeff0 = 0.00001 * ch * rng;
            double coeff1 = -0.00002 * ch * rng;
            double coeff2 = 0.00003 * ch * rng;
            double coeff3 = -0.00004 * ch * rng;
            std::string str = "awgCoefficients=" + to_string(ch) + "," + to_string(rng) + "," + to_string(coeff0) + "," + to_string(coeff1) + "," + to_string(coeff2) + "," + to_string(coeff3);
            VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", str));
        }
    }
    for (int rangeIdx(0); rangeIdx < 3; ++rangeIdx) {
        double ampl = range[rangeIdx];
        for (double frequency(2e3); frequency < 200e5; frequency *= 10) {
            VERBOSE(DSP.DefineSineWaveform("MyArbAmplitudeCorrectionWaveform", awgPins, ampl, 0, frequency, 0, 1000));
            VERBOSE(DSP.SetRange("MyArbAmplitudeCorrectionWaveform", ampl));
            VERBOSE(DSP.Select("MyArbAmplitudeCorrectionWaveform", awgPins));
            VERBOSE(DSP.Prepare());

            for (PinMLIter piter = awgPins.Begin(); !piter.End(); ++piter) {
                std::ostringstream stm;
                stm << "Range = " << ampl << ", Frequency = " << frequency << ", Pin = " << (*piter);
                subTestHeader(stm.str().c_str(), 3);
                unsigned int ampVal = round(getHwAmpl(*piter, (ampl/ampl) , frequency, rangeIdx, !realCoefficients) / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]);
                unsigned int freqVal = round(frequency / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
                VERBOSE(regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
            }
            VERBOSE(DSP.DeleteWaveform("MyArbAmplitudeCorrectionWaveform"));
        }
    }

    // Disable cal and see that no correction is applied to the amplitude
    subTestHeader("Disable amplitude correction", 2);
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x1"));
    for (int rangeIdx(0); rangeIdx < 3; ++rangeIdx) {
        double ampl = range[rangeIdx];
        for (double frequency(2e3); frequency < 200e5; frequency *= 10) {
            VERBOSE(DSP.DefineSineWaveform("MyCalDisabledWaveform", awgPins, ampl, 0, frequency, 0, 1000));
            VERBOSE(DSP.SetRange("MyCalDisabledWaveform", ampl));
            VERBOSE(DSP.Select("MyCalDisabledWaveform", awgPins));
            VERBOSE(DSP.Prepare());

            for (PinMLIter piter = awgPins.Begin(); !piter.End(); ++piter) {
                std::ostringstream stm;
                stm << "Range = " << ampl << ", Frequency = " << frequency << ", Pin = " << (*piter);
                subTestHeader(stm.str().c_str(), 3);
                unsigned int ampVal = round(1.0 / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // no getHwAmpl because cal is disabled
                unsigned int freqVal = round(frequency / SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW]);
                VERBOSE(regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0));
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, freqVal);
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, SRC_TONE_SEQ_DATA_ASF_MASK, SRC_TONE_SEQ_DATA_ASF_OFFSET, ampVal);
            }
            VERBOSE(DSP.DeleteWaveform("MyCalDisabledWaveform"));
        }
    }
}

// This test manipulates the AC cal coefficients, thus it MUST go AFTER any tests that have AC cal enabled.
TEST(AmplitudeCorrectionNegative)
{
    PrintTestName();
    PinML awgPins(awgPin_1_AP+awgPin_2_AN+awgPin_3_BP+awgPin_4_BN+awgPin_5_AP+awgPin_6_AN+awgPin_7_BP+awgPin_8_BN);
    Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x0")); // enable cal
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgCoefficients=1,3,0.5,-0.9,0.2,0.7"));

    VERBOSE(DSP.DefineSineWaveform("MyNegAmplitudeCorrectionWaveform", awgPins, 1.0, 0, 200e5, 0, 1000));
    VERBOSE(DSP.SetRange("MyNegAmplitudeCorrectionWaveform", 1.0));
    VERBOSE(DSP.Select("MyNegAmplitudeCorrectionWaveform", awgPins));
    VERBOSE(DSP.Prepare());
    VERBOSE(DSP.DeleteWaveform("MyNegAmplitudeCorrectionWaveform"));

    VERBOSE (DSP.DefineSequence("NegativeAmplCorrectionSequence", awgPins));
    VERBOSE (DSP.DefineSineWaveform("SineWave1", awgPins, 0.8, 0.1, 110e5, 0.0, 1000));
    VERBOSE (DSP.DefineSineWaveform("SineWave2", awgPins, 0.9, 0.1, 120e5, 0.1, 1000));
    VERBOSE (DSP.DefineSineWaveform("SineWave3", awgPins, 1.0, 0.1, 130e5, 0.2, 1000));
    VERBOSE (DSP.AddWavelet("NegativeAmplCorrectionSequence", DSPSequenceSetupStruct("SineWavelet1", "SineWave1")));
    VERBOSE (DSP.AddWavelet("NegativeAmplCorrectionSequence", DSPSequenceSetupStruct("SineWavelet2", "SineWave2")));
    VERBOSE (DSP.AddWavelet("NegativeAmplCorrectionSequence", DSPSequenceSetupStruct("SineWavelet3", "SineWave3")));
    VERBOSE(DSP.SetRange("NegativeAmplCorrectionSequence", 1.0));
    VERBOSE(DSP.Select("NegativeAmplCorrectionSequence", awgPins));
    VERBOSE(DSP.Prepare());
    VERBOSE (DSP.DeleteSequence("NegativeAmplCorrectionSequence"));
    VERBOSE(DSP.DeleteWaveform("SineWave1"));
    VERBOSE(DSP.DeleteWaveform("SineWave2"));
    VERBOSE(DSP.DeleteWaveform("SineWave3"));

    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x1")); // disable cal
}
#endif
