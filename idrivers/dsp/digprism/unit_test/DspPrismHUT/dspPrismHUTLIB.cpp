/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This unit tests all the functionality of the dps1 vi driver.
// Each TEST() should leave the instrument in its default state to avoid interaction between tests.
// HUT requires a tester with at least 1 PRISM board. HUT does not require a physical loadboard.

#include <iomanip>
#include <sys/utsname.h>
#include "config/phx_prism/PRISMGlobals.h"
#include "cosmos/cap/area/CapArea.h" // to debug with cap area access
#include "cosmos/cosmlib/numeric/EngValue.h" // for SecondsValue,FrequencyValue,VoltageValue,RealValue
#include "support_lib/prism/prismUnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

// to debug with cap area access [operator variable ShowChannelSetup]
//  Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
// or
//  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
//  cap->setS("Hw.PRISM.DIG.execCmd", "setup");

using namespace LTXC::PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

namespace {
    PinM awg1ap("awg1ap");
    PinM awg2ap("awg2ap"), awg2an("awg2an"), awg2bp("awg2bp"), awg2bn("awg2bn");
    PinM dig1ap("dig1ap"), dig2an("dig2an");
    PinML awg1("awg1"), awg2("awg2");
    PinML dig1("dig1"), dig2("dig2");
    PinML allAwgPins("allAwgPins"), allDigPins("allDigPins");
    PinML dsp1ap("dsp1ap");
    PinML dsp2an(awg2an+dig2an);
    PinML awg1ap2an("awg1ap2an");
    PinML dig1ap2an("dig1ap2an");
    PinML dsp1ap2an("dsp1ap2an");
    PinML pinsAll("allPins");
  
    StringS Idle("IDLE"), Armed("ARMED"), Running("RUNNING"), ResetValue("N/A");
    FloatM minSnrM(45.0);
    IntS numHarms(5);
    double toleranceHarms(1e-2); // TODO 1e-3); // RMS/1000
    double tolerancePercent(0.01); // 1% = 10mV full-scale
    double delta(150e-3); // There are some inherent offsets at DC
  
    unsigned convertDouble2Int(double fval, double lsb) {
        return static_cast<unsigned>((fval / lsb) + ((fval < 0.0)? -0.5 : 0.5));
    }
  
    // Tolerance must be unsigned value (tolerance % + offset V)
    FloatM getTolerance(FloatM expectedM /* make copy here */, FloatM offsetM) {
        for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
            FloatSRef tolerance(expectedM[*str]);
            if (tolerance < 0.0)
                tolerance = -tolerance;
            tolerance *= tolerancePercent;
        }
        return expectedM + offsetM;
    }
    double getTolerance(double expected /* make copy here */, double offset) {
        if (expected < 0.0)
            expected = -expected;
        expected *= tolerancePercent;
        return expected + offset;
    }

    void saveToFiles(std::string const &name, int const &numPins, FloatM1D dataM1D, FloatM speriod) {
        if (!boolVar("SaveToAwav", false))
            return;
        std::string const wavePath(stringVar("AwavDirectory", "/tmp"));
        if (!wavePath.empty())
            IO.SetWavePath(wavePath.c_str());
        IO.WriteWave(name.c_str(), WAVE_RRECT, dataM1D, speriod);
    }
  
    void saveToFiles(std::string const &name, int const &numPins, FloatM2D dataM2D, FloatM speriod) {
        if (!boolVar("SaveToAwav", false))
            return;
        std::string const wavePath(stringVar("AwavDirectory", "/tmp"));
        if (!wavePath.empty())
            IO.SetWavePath(wavePath.c_str());
        for (int idx = 0; idx < numPins; ++idx) {
            std::ostringstream stm;
            stm << name << "P"<<idx;
            IO.WriteWave(stm.str().c_str(), WAVE_RRECT, dataM2D[idx], speriod);
        }
    }
  
    void dumpFftResults(StringS const &capture, PinM pin, FloatM1DRef resultfft, FloatM snr, FloatM minSnrM, IntS numHarms) {
        if ( boolVar("ShowFFTResults", false) || (verboseLevel() > 1 && snr < minSnrM)) {
            std::cout << "fft results: capture " << capture << ", pin " << pin
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr
                      << "\n  MinSNR (dB) = " << minSnrM;
            for (int idx = numHarms; idx >= 2; --idx)
                cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            cout << std::endl;
        }
    }
  
    void processEvent(UTL_DRIVER_EVENT event) {
        static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        dvrMgr->GetDriver("awgprism")->ProcessEvent(event);
        dvrMgr->GetDriver("digprism")->ProcessEvent(event);
    }
  
    struct ConnectionTestStruct {
        StringS pin1;
        StringS pin2;
        StringS pin3;
        StringS pin4;
        StringS awgPin;
        bool multipin;
        DSPConnectPathS path;
        bool isAwg;
    };

    struct AltConnectionTestStruct {
        StringS pin1;
        StringS pin2;
        StringS pin3;
        StringS pin4;
        bool multipin;
    };

    struct DisconnectionTestStruct {
        StringS pin1;
        StringS pin2;
        StringS pin3;
        StringS awgPin;
        bool multipin;
    };

    struct ComplexConnectionTestStruct {
        StringS pin1;
        StringS pin2;
        StringS pin3;
        StringS pin4;
        StringS awgPin;
        StringS awgPin2;
        StringS awgOtherPin;
        bool multipin;
    };
  
    struct BusSequenceTestStruct {
        StringS connectPins;
        StringS otherPins;
        bool multipin;
    };
  
    struct StartStopWaitStruct {
        StringS allPins;
        StringS testPins;
    };
  
    void FillExpectStatus(StringM1D &statusList, const PinML allPins, const StringS &defaultState, const PinML subsetPins, const StringS &subsetPinState) {
        statusList.Resize(allPins.GetNumPins(), defaultState, SV_CONTENT_LOSE);
        if (defaultState != subsetPinState) {
            int pinIndex(0);
            for (PinMLIter allPinsIter(allPins.Begin()); !allPinsIter.End(); ++allPinsIter) {
                if (subsetPins.HasIntersection(*allPinsIter)) {
                    statusList.SetValue(pinIndex, subsetPinState);
                }
                ++pinIndex;
            }
        }
    }

    // Copy of PrismSupport::isPpin for usage in this HUT
    bool isPpin(int instance) {
        return ((instance & 0x1) == 0x0);
    }

    UTL_DRIVER_MANAGER *const dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    UTL_PROPERTY_MANAGER *const propMgrAwg(dvrMgr->GetDriver("awgprism")->GetPropertyManager());
    UTL_PROPERTY_MANAGER *const propMgrDig(dvrMgr->GetDriver("digprism")->GetPropertyManager());
}

// This must be the first test
TEST(LoadBoardCheck)
{
    static int loopNo = 1;
    std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
    delta = floatVar("Tolerance", 0.150);
    std::cout << "Testing with a tolerance offset of " << Cosmos::VoltageValue(delta) << std::endl;
  
    if (loopNo++ == 1) {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);
  
        std::cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName << std::endl;
  
        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        std::cout << "\nAdapter Board = \"" << adapterBoardName << "\"" << std::endl;
        displayPins(adapterBoardPins);
  
        char const *falseTrue[] = { "false", "true" };
        std::cout <<   "Verbose Level = " << (int) verboseLevel()
                  << "\nSimulator     = " << falseTrue[isSim()] << std::endl;
    }
  
    if (boolVar("InternalLoopback"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no loadboard
    else
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // needed loadboard prism proto 979-1783 does not have an id chip
}

// Test the default property values
TEST(Test_Defaults)
{
    // run on tester to exercise init/sot/eot code accessing hw
    PrintTestName();
    if (isSim()) {
        std::cout << "Skipping TEST(Test_Defaults)... This test should only be run on hardware." << std::endl;
        return;
    }
    else {
        for (int cnt(0); cnt < 3; ++cnt) {
            switch (cnt) {
                case 0: 
                    subTestHeader("UTL_DRIVER_EVENT_PROGRAM_POST_LOAD", 2);
                    processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD); 
                    break;
                case 1: 
                    subTestHeader("UTL_DRIVER_EVENT_PROGRAM_START", 2);
                    processEvent(UTL_DRIVER_EVENT_PROGRAM_START); 
                    break;
                case 2: 
                    subTestHeader("UTL_DRIVER_EVENT_END_OF_TEST", 2);
                    processEvent(UTL_DRIVER_EVENT_END_OF_TEST); 
                    break;
                default: break;
            }
            CHECK_REGISTER(allAwgPins, DBG_SRC_DDS_CFR1, 0xFFFFFFFF, 0x0, 0x00012000);
            CHECK_REGISTER(allAwgPins, DBG_SRC_DDS_CFR2, 0xFFFFFFFF, 0x0, 0x01400820);
            CHECK_REGISTER(allAwgPins, DBG_SRC_DDS_CFR3, 0xFFFFFFFF, 0x0, 0x1738C000);

            CHECK_REGISTER(pinsAll, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
            CHECK_REGISTER(pinsAll, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);

            CHECK_SEGMENT1_REGISTER(awg1ap, SEG1::CPIN::GPIO, SEG1::CPIN::GPIO_GPIO1_RX, SEG1::CPIN::GPIO_GPIO1_RX_OFFSET, 0x0);
            CHECK_SEGMENT1_REGISTER(awg1ap, SEG1::CPIN::GPIO, SEG1::CPIN::GPIO_GPIO2_RX, SEG1::CPIN::GPIO_GPIO2_RX_OFFSET, 0x0);
            CHECK_SEGMENT1_REGISTER(awg1ap, SEG1::CPIN::GPIO, SEG1::CPIN::GPIO_GPIO3_RX, SEG1::CPIN::GPIO_GPIO3_RX_OFFSET, 0x1);
            CHECK_SEGMENT1_REGISTER(awg1ap, SEG1::CPIN::GPIO, SEG1::CPIN::GPIO_GPIO4_RX, SEG1::CPIN::GPIO_GPIO4_RX_OFFSET, 0x1);
            CHECK_SEGMENT1_REGISTER(awg1ap, SEG1::CPIN::GPIO, SEG1::CPIN::GPIO_GPIO5_RX, SEG1::CPIN::GPIO_GPIO5_RX_OFFSET, 0x1);

            CHECK_SEGMENT0_REGISTER(awg1ap, SEG0::CPIN::CALBUS, SEG0::CPIN::CALBUS_LS, SEG0::CPIN::CALBUS_LS_OFFSET, 0x0);
            CHECK_SEGMENT0_REGISTER(awg1ap, SEG0::CPIN::CALBUS, SEG0::CPIN::CALBUS_HS, SEG0::CPIN::CALBUS_LS_OFFSET, 0x0);
            CHECK_SEGMENT0_REGISTER(awg1ap, SEG0::CPIN::CALBUS, SEG0::CPIN::CALBUS_LF, SEG0::CPIN::CALBUS_LS_OFFSET, 0x0);
            CHECK_SEGMENT0_REGISTER(awg1ap, SEG0::CPIN::CALBUS, SEG0::CPIN::CALBUS_HF, SEG0::CPIN::CALBUS_LS_OFFSET, 0x0);
        }
      
        // perform all tests in sot state 
        processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    }
}

// Sanity check of all AWGPRISM, DIGPRISM and MTXPRISM connections
TEST(Test_DspConnections)
{
    PrintTestName();
  
    vector<ConnectionTestStruct> tests = {
    //              Pin1            Pin2              Pin3            Pin4           awgPin     pinML?  connect path  isAwg   Subtest
        {       "awg1ap",        "awg1an",        "awg1bp",        "awg1bn",        "awg1ap",   false,   DSP_TO_DUT,  true } ,  // 1
        {       "awg1an",        "awg1ap",        "awg1bn",        "awg1bp",        "awg1an",   false,   DSP_TO_DUT,  true } ,  // 2 
        {       "awg1bp",        "awg1bn",        "awg1ap",        "awg1an",        "awg1bp",   false,   DSP_TO_DUT,  true } ,  // 3
        {       "awg1bn",        "awg1bp",        "awg1an",        "awg1ap",        "awg1bn",   false,   DSP_TO_DUT,  true } ,  // 4
        {"awg1ap+awg2ap", "awg1an+awg2an", "awg1bp+awg2bp", "awg1bn+awg2bn", "awg1ap+awg2ap",    true,   DSP_TO_DUT,  true } ,  // 5
        {"awg1an+awg2an", "awg1ap+awg2ap", "awg1bn+awg2bn", "awg1bp+awg2bp", "awg1an+awg2an",    true,   DSP_TO_DUT,  true } ,  // 6
        {"awg1bp+awg2bp", "awg1bn+awg2bn", "awg1ap+awg2ap", "awg1an+awg2an", "awg1bp+awg2bp",    true,   DSP_TO_DUT,  true } ,  // 7
        {"awg1bn+awg2bn", "awg1bp+awg2bp", "awg1an+awg2an", "awg1ap+awg2ap", "awg1bn+awg2bn",    true,   DSP_TO_DUT,  true } ,  // 8
        {       "dig1ap",        "dig1an",        "dig1bp",        "dig1bn",        "awg1ap",   false,   DSP_TO_DUT, false } ,  // 9
        {       "dig1an",        "dig1ap",        "dig1bn",        "dig1bp",        "awg1an",   false,   DSP_TO_DUT, false } ,  // 10
        {       "dig1bp",        "dig1bn",        "dig1ap",        "dig1an",        "awg1bp",   false,   DSP_TO_DUT, false } ,  // 11
        {       "dig1bn",        "dig1bp",        "dig1an",        "dig1ap",        "awg1bn",   false,   DSP_TO_DUT, false } ,  // 12
        {"dig1ap+dig2ap", "dig1an+dig2an", "dig1bp+dig2bp", "dig1bn+dig2bn", "awg1ap+awg2ap",    true,   DSP_TO_DUT, false } ,  // 13
        {"dig1an+dig2an", "dig1ap+dig2ap", "dig1bn+dig2bn", "dig1bp+dig2bp", "awg1an+awg2an",    true,   DSP_TO_DUT, false } ,  // 14
        {"dig1bp+dig2bp", "dig1bn+dig2bn", "dig1ap+dig2ap", "dig1an+dig2an", "awg1bp+awg2bp",    true,   DSP_TO_DUT, false } ,  // 15
        {"dig1bn+dig2bn", "dig1bp+dig2bp", "dig1an+dig2an", "dig1ap+dig2ap", "awg1bn+awg2bn",    true,   DSP_TO_DUT, false } ,  // 16
        {"awg1ap+dig1bn", "awg1an+dig1bp", "awg1bp+dig1an", "awg1bn+dig1ap",        "awg1ap",    true,   DSP_TO_DUT, false } ,  // 17
        {       "awg1ap",        "awg1an",        "awg1bp",        "awg1bn",        "awg1ap",   false, DSP_LOOPBACK,  true } ,  // 18
        {       "awg1an",        "awg1ap",        "awg1bn",        "awg1bp",        "awg1an",   false, DSP_LOOPBACK,  true } ,  // 19
        {       "awg1bp",        "awg1bn",        "awg1ap",        "awg1an",        "awg1bp",   false, DSP_LOOPBACK,  true } ,  // 20
        {       "awg1bn",        "awg1bp",        "awg1an",        "awg1ap",        "awg1bn",   false, DSP_LOOPBACK,  true } ,  // 21
        {"awg1ap+awg2ap", "awg1an+awg2an", "awg1bp+awg2bp", "awg1bn+awg2bn", "awg1ap+awg2ap",    true, DSP_LOOPBACK,  true } ,  // 22
        {"awg1an+awg2an", "awg1ap+awg2ap", "awg1bn+awg2bn", "awg1bp+awg2bp", "awg1an+awg2an",    true, DSP_LOOPBACK,  true } ,  // 23
        {"awg1bp+awg2bp", "awg1bn+awg2bn", "awg1ap+awg2ap", "awg1an+awg2an", "awg1bp+awg2bp",    true, DSP_LOOPBACK,  true } ,  // 24
        {"awg1bn+awg2bn", "awg1bp+awg2bp", "awg1an+awg2an", "awg1ap+awg2ap", "awg1bn+awg2bn",    true, DSP_LOOPBACK,  true } ,  // 25
        {       "dig1ap",        "dig1an",        "dig1bp",        "dig1bn",        "awg1ap",   false, DSP_LOOPBACK, false } ,  // 26
        {       "dig1an",        "dig1ap",        "dig1bn",        "dig1bp",        "awg1an",   false, DSP_LOOPBACK, false } ,  // 27
        {       "dig1bp",        "dig1bn",        "dig1ap",        "dig1an",        "awg1bp",   false, DSP_LOOPBACK, false } ,  // 28
        {       "dig1bn",        "dig1bp",        "dig1an",        "dig1ap",        "awg1bn",   false, DSP_LOOPBACK, false } ,  // 29
        {"dig1ap+dig2ap", "dig1an+dig2an", "dig1bp+dig2bp", "dig1bn+dig2bn", "awg1ap+awg2ap",    true, DSP_LOOPBACK, false } ,  // 30
        {"dig1an+dig2an", "dig1ap+dig2ap", "dig1bn+dig2bn", "dig1bp+dig2bp", "awg1an+awg2an",    true, DSP_LOOPBACK, false } ,  // 31
        {"dig1bp+dig2bp", "dig1bn+dig2bn", "dig1ap+dig2ap", "dig1an+dig2an", "awg1bp+awg2bp",    true, DSP_LOOPBACK, false } ,  // 32
        {"dig1bn+dig2bn", "dig1bp+dig2bp", "dig1an+dig2an", "dig1ap+dig2ap", "awg1bn+awg2bn",    true, DSP_LOOPBACK, false } ,  // 33
        //{"awg1ap+dig1bn", "awg1an+dig1bp", "awg1bp+dig1an", "awg1bn+dig1ap",        "awg1ap",    true, DSP_LOOPBACK }    // 34
    };
  
    // -----------------------------
    // protect against hot switching
    DSP.Stop(dsp1ap2an);
    DSP.SetDUTImpedance(dig1ap2an, 50.0);
    DSP.SetCommonModeOffset(dsp1ap2an, 0.0);
    DSP.SetStaticDCOutput(awg1ap2an, 0.0);
    TIME.WaitForAllDelays();
    DSP.Initialize(dig1ap2an);
    TIME.WaitForAllDelays();
    DSP.Initialize(awg1ap2an);
    TIME.WaitForAllDelays();

    for (int ii(0); ii < tests.size(); ++ii) {
        PinML pin1(tests[ii].pin1);
        PinML pin2(tests[ii].pin2);
        PinML pin3(tests[ii].pin3);
        PinML pin4(tests[ii].pin4);
        PinML awgPin(tests[ii].awgPin);
        DSPConnectPathS connectPath(tests[ii].path);
        utl_IPinML iPins(UTL_GetInternalPinML(pin1));
        bool isPsided(isPpin(iPins.Begin()->GetInstance()));
        unsigned CAL_REL_HI_LO_FIRST(isPsided ? CAL_REL_CAL_HI : CAL_REL_CAL_LO);
        unsigned CAL_REL_HI_LO_SECOND(isPsided ? CAL_REL_CAL_LO : CAL_REL_CAL_HI);
        unsigned CAL_REL_HI_LO_FIRST_OFFSET(isPsided ? CAL_REL_CAL_HI_OFFSET : CAL_REL_CAL_LO_OFFSET);
        unsigned CAL_REL_HI_LO_SECOND_OFFSET(isPsided ? CAL_REL_CAL_LO_OFFSET : CAL_REL_CAL_HI_OFFSET);
        std::ostringstream stm;
        stm << "Subtest " << (ii+1) << " of " << tests.size() << ":  " << connectPath << "  " << (tests[ii].multipin ? "PinML" : "PinM") << ", Pins=" << tests[ii].pin1;
        subTestHeader(stm.str().c_str(), 2);
        unsigned int seVal   = ((connectPath == DSP_TO_DUT) ? 0x9 : 0xB);
        unsigned int diffVal = ((connectPath == DSP_TO_DUT) ? 0xD : 0xF);
        bool const testCalRelays(boolVar("EnableCalRelayTestings") && (connectPath == DSP_LOOPBACK));
  
        // Validate the number of pins in test
        if (tests[ii].multipin == true) {
            if (pin1.GetNumPins() <= 1) {
                if (verboseLevel() >= 1) std::cout << "----- WARNING: Skipping this subtest. MultiPin is set to true but there is only one (or 0) pins in " << tests[ii].pin1 << ". -----\n";
                continue;
            }
            if (pin1.GetNumPins() > 2)
                if (verboseLevel() >= 1) std::cout << "----- WARNING: " << tests[ii].pin1 << " has " << pin1.GetNumPins() << " but the test is written to only test two pins. -----\n";
        }
  
        subTestHeader("Simple SE Connect/Disconnect", 3);
        // Simple test
        if (connectPath == DSP_LOOPBACK)
            VERBOSE(DSP.Connect(awgPin, connectPath, DSP_MODE_SE)); // Loopback mode: need to connect AWG before DIG
        VERBOSE(DSP.Connect(pin1, connectPath, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, DSP_MODE_SE, DSP.GetConnectMode(pin1, connectPath)));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, connectPath)));
        VERBOSE_CHECK(checkEqual(pin2, CONNECT_OFF, DSP.GetConnectState(pin2, connectPath)));
        VERBOSE_CHECK(checkEqual(pin3, CONNECT_OFF, DSP.GetConnectState(pin3, connectPath)));
        VERBOSE_CHECK(checkEqual(pin4, CONNECT_OFF, DSP.GetConnectState(pin4, connectPath)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, seVal);
        CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_REGISTER(pin3, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_REGISTER(pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }

        std::ostringstream stmBrk1;
        stmBrk1 << "Connected " << tests[ii].pin1 << ((connectPath == DSP_LOOPBACK) ? " LOOPBACK" : " DSP_TO_DUT") << " Single-ended";
        BREAKPOINT("AfterTest", stmBrk1.str().c_str(), 1);
        if (tests[ii].multipin == true) { // disconnect one, see that the other is still connected
            VERBOSE(DSP.Disconnect(pin1[0], connectPath, true));
            VERBOSE_CHECK(checkEqual(pin1[0], CONNECT_OFF, DSP.GetConnectState(pin1[0], connectPath)));
            VERBOSE_CHECK(checkEqual(pin1[1],  CONNECT_ON, DSP.GetConnectState(pin1[1], connectPath)));
            CHECK_REGISTER(pin1[0], DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin1[1], DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, seVal);
        }
        VERBOSE(DSP.Disconnect(pin1, connectPath, true));
        if (connectPath == DSP_LOOPBACK)
            VERBOSE(DSP.Disconnect(awgPin, connectPath, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, connectPath)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        // Connect one diff mode, verify both P+N are connected
        subTestHeader("DIFF Connect one/Disconnect both", 3);
        if (connectPath == DSP_LOOPBACK)
            VERBOSE(DSP.Connect(awgPin, connectPath, DSP_MODE_DIFF)); // Loopback mode: need to connect AWG before DIG
        VERBOSE(DSP.Connect(pin1, connectPath, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, connectPath)));
        VERBOSE_CHECK(checkEqual(pin3+pin4, CONNECT_OFF, DSP.GetConnectState(pin3+pin4, connectPath)));
        VERBOSE_CHECK(checkEqual(pin1+pin2, DSP_MODE_DIFF, DSP.GetConnectMode(pin1+pin2, connectPath)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, diffVal);
        CHECK_REGISTER(pin3+pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
        }

        std::ostringstream stmBrk2;
        stmBrk2 << "Connected " << tests[ii].pin1 << ((connectPath == DSP_LOOPBACK) ? " LOOPBACK" : " DSP_TO_DUT") << " Differential";
        BREAKPOINT("AfterTest", stmBrk2.str().c_str(), 1);
        if (tests[ii].multipin == true) { // disconnect one, see that the other is still connected
            VERBOSE(DSP.Disconnect(pin1[0]+pin2[0], connectPath, true));
            VERBOSE_CHECK(checkEqual(pin1[0]+pin2[0], CONNECT_OFF, DSP.GetConnectState(pin1[0]+pin2[0], connectPath)));
            VERBOSE_CHECK(checkEqual(pin1[1]+pin2[1],  CONNECT_ON, DSP.GetConnectState(pin1[1]+pin2[1], connectPath)));
            CHECK_REGISTER(pin1[0]+pin2[0], DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin1[1]+pin2[1], DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, diffVal);
        }
        VERBOSE(DSP.Disconnect(pin1+pin2, connectPath, true)); // disconnect both
        if (connectPath == DSP_LOOPBACK)
            VERBOSE(DSP.Disconnect(awgPin, connectPath, true));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, connectPath)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);
        }
  
        // Connect P+N diff mode, disconnect one
        subTestHeader("DIFF Connect both/Disconnect one", 3);
        if (connectPath == DSP_LOOPBACK)
            VERBOSE(DSP.Connect(awgPin, connectPath, DSP_MODE_DIFF)); // Loopback mode: need to connect AWG before DIG
        VERBOSE(DSP.Connect(pin1+pin2, connectPath, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON, DSP.GetConnectState(pin1+pin2, connectPath)));
        VERBOSE_CHECK(checkEqual(pin1+pin2, DSP_MODE_DIFF, DSP.GetConnectMode(pin1+pin2, connectPath)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, diffVal);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
        }

        VERBOSE(DSP.Disconnect(pin1, connectPath, true));
        if (connectPath == DSP_LOOPBACK)
            VERBOSE(DSP.Disconnect(awgPin, connectPath, true));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, connectPath)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);
        }
  
        if (!(!tests[ii].isAwg && (connectPath == DSP_LOOPBACK))) { // DIG loopback cannot change paths without disconnecting
            // Verify that last one wins in SE mode
            subTestHeader("SE Connect/Disconnect last one wins", 3);
            VERBOSE(DSP.Connect(pin1, connectPath, DSP_MODE_SE));
            VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, connectPath)));
            VERBOSE_CHECK(checkEqual(pin2, CONNECT_OFF, DSP.GetConnectState(pin2, connectPath)));
            VERBOSE_CHECK(checkEqual(pin3, CONNECT_OFF, DSP.GetConnectState(pin3, connectPath)));
            VERBOSE_CHECK(checkEqual(pin4, CONNECT_OFF, DSP.GetConnectState(pin4, connectPath)));
            VERBOSE_CHECK(checkEqual(pin1, DSP_MODE_SE, DSP.GetConnectMode(pin1, connectPath)));
            CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, seVal);
            CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin3, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are opened due to the LB connection
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x0);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
            }
      
            VERBOSE(DSP.Connect(pin2, connectPath, DSP_MODE_SE));
            VERBOSE_CHECK(checkEqual(pin2, CONNECT_ON,  DSP.GetConnectState(pin2, connectPath)));
            VERBOSE_CHECK(checkEqual(pin2, DSP_MODE_SE, DSP.GetConnectMode(pin2, connectPath)));
            VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, connectPath)));
            VERBOSE_CHECK(checkEqual(pin3, CONNECT_OFF, DSP.GetConnectState(pin3, connectPath)));
            VERBOSE_CHECK(checkEqual(pin4, CONNECT_OFF, DSP.GetConnectState(pin4, connectPath)));
            CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, seVal);
            CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin3, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are opened due to the LB connection
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x0);
            }
      
            VERBOSE(DSP.Connect(pin3, connectPath, DSP_MODE_SE));
            VERBOSE_CHECK(checkEqual(pin3, CONNECT_ON,  DSP.GetConnectState(pin3, connectPath)));
            VERBOSE_CHECK(checkEqual(pin3, DSP_MODE_SE, DSP.GetConnectMode(pin3, connectPath)));
            VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, connectPath)));
            VERBOSE_CHECK(checkEqual(pin2, CONNECT_OFF, DSP.GetConnectState(pin2, connectPath)));
            VERBOSE_CHECK(checkEqual(pin4, CONNECT_OFF, DSP.GetConnectState(pin4, connectPath)));
            CHECK_REGISTER(pin3, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, seVal);
            CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are opened due to the LB connection
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x0);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
            }
      
            VERBOSE(DSP.Connect(pin4, connectPath, DSP_MODE_SE));
            VERBOSE_CHECK(checkEqual(pin4, CONNECT_ON,  DSP.GetConnectState(pin4, connectPath)));
            VERBOSE_CHECK(checkEqual(pin4, DSP_MODE_SE, DSP.GetConnectMode(pin4, connectPath)));
            VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, connectPath)));
            VERBOSE_CHECK(checkEqual(pin2, CONNECT_OFF, DSP.GetConnectState(pin2, connectPath)));
            VERBOSE_CHECK(checkEqual(pin3, CONNECT_OFF, DSP.GetConnectState(pin3, connectPath)));
            CHECK_REGISTER(pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, seVal);
            CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin3, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are opened due to the LB connection
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x0);
            }
      
            VERBOSE(DSP.Disconnect(pin4, connectPath, true));
            VERBOSE_CHECK(checkEqual(pin1+pin2+pin3+pin4, CONNECT_OFF, DSP.GetConnectState(pin1+pin2+pin3+pin4, connectPath)));
            CHECK_REGISTER(pin1+pin2+pin3+pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are closed after LB disconnect
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
            }
      
            // Verify that last one wins in DIFF mode
            subTestHeader("DIFF Connect/Disconnect last one wins", 3);
            VERBOSE(DSP.Connect(pin1+pin2, connectPath, DSP_MODE_DIFF));
            VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, connectPath)));
            VERBOSE_CHECK(checkEqual(pin3+pin4, CONNECT_OFF, DSP.GetConnectState(pin3+pin4, connectPath)));
            VERBOSE_CHECK(checkEqual(pin1+pin2, DSP_MODE_DIFF, DSP.GetConnectMode(pin1+pin2, connectPath)));
            CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, diffVal);
            CHECK_REGISTER(pin3+pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are opened due to the LB connection
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
            }
      
            VERBOSE(DSP.Connect(pin3+pin4, connectPath, DSP_MODE_DIFF));
            VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, connectPath)));
            VERBOSE_CHECK(checkEqual(pin3+pin4, CONNECT_ON,  DSP.GetConnectState(pin3+pin4, connectPath)));
            VERBOSE_CHECK(checkEqual(pin3+pin4, DSP_MODE_DIFF, DSP.GetConnectMode(pin3+pin4, connectPath)));
            CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_REGISTER(pin3+pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, diffVal);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are opened due to the LB connection
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
            }
      
            VERBOSE(DSP.Disconnect(pin3+pin4, connectPath, true));
            VERBOSE_CHECK(checkEqual(pin1+pin2+pin3+pin4, CONNECT_OFF, DSP.GetConnectState(pin1+pin2+pin3+pin4, connectPath)));
            CHECK_REGISTER(pin1+pin2+pin3+pin4, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            if (testCalRelays) {
                TIME.WaitForAllDelays();
                // verify that cal relays are closed after LB disconnect
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
                CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);
            }
        }
    }
}

TEST(Test_AltConnections)
{
    PrintTestName();
    vector<AltConnectionTestStruct> tests = { 
    //      pin1                  pin2        disconnected pins               alt pins   PinML?   Subtest
        { "awg1ap",               "awg1bp", "awg1an+awg1bp+awg1bn",          "awg1altp", false } , // 1
        { "awg1an",               "awg1bn", "awg1ap+awg1bp+awg1bn",          "awg1altn", false } , // 2
        { "awg1bp",               "awg1ap", "awg1ap+awg1an+awg1bn",          "awg1altp", false } , // 3
        { "awg1bn",               "awg1an", "awg1ap+awg1an+awg1bp",          "awg1altn", false } , // 4
        { "awg1ap+awg1an", "awg1bp+awg1bn", "awg1bp+awg1bn",        "awg1altp+awg1altn",  true } , // 5
        { "awg1ap+awg1bn", "awg1bp+awg1an", "awg1an+awg1bp",        "awg1altp+awg1altn",  true } , // 6
        { "awg1bp+awg1an", "awg1ap+awg1bn", "awg1ap+awg1bn",        "awg1altp+awg1altn",  true } , // 7
        { "awg1bp+awg1bn", "awg1ap+awg1an", "awg1ap+awg1an",        "awg1altp+awg1altn",  true } , // 8
        { "dig1ap",               "dig1bp", "dig1an+dig1bp+dig1bn",          "dig1altp", false } , // 9
        { "dig1an",               "dig1bn", "dig1ap+dig1bp+dig1bn",          "dig1altn", false } , // 10
        { "dig1bp",               "dig1ap", "dig1ap+dig1an+dig1bn",          "dig1altp", false } , // 11
        { "dig1bn",               "dig1an", "dig1ap+dig1an+dig1bp",          "dig1altn", false } , // 12
        { "dig1ap+dig1an", "dig1bp+dig1bn", "dig1bp+dig1bn",        "dig1altp+dig1altn",  true } , // 13
        { "dig1ap+dig1bn", "dig1bp+dig1an", "dig1an+dig1bp",        "dig1altp+dig1altn",  true } , // 14
        { "dig1bp+dig1an", "dig1ap+dig1bn", "dig1ap+dig1bn",        "dig1altp+dig1altn",  true } , // 15
        { "dig1bp+dig1bn", "dig1ap+dig1an", "dig1ap+dig1an",        "dig1altp+dig1altn",  true } , // 16
        { "awg1ap+dig1ap", "awg1bp+dig1bp", "awg1an+awg1bp+awg1bn+dig1an+dig1bp+dig1bn", "awg1altp+dig1altp", true } // 17
    };
  
    // -----------------------------
    // protect against hot switching
    DSP.Stop(dsp1ap2an);
    DSP.SetDUTImpedance(dig1ap2an, 50.0);
    DSP.SetCommonModeOffset(dsp1ap2an, 0.0);
    DSP.SetStaticDCOutput(awg1ap2an, 0.0);
    TIME.WaitForAllDelays();
    DSP.Initialize(dig1ap2an);
    TIME.WaitForAllDelays();
    DSP.Initialize(awg1ap2an);
    TIME.WaitForAllDelays();
  
    for (int ii(0); ii < tests.size(); ++ii) {
        PinML pin1(tests[ii].pin1);
        PinML pin2(tests[ii].pin2);
        PinML otherPins(tests[ii].pin3);
        PinML pinAlt(tests[ii].pin4);
        std::ostringstream stm;
        stm << "Subtest " << (ii+1) << " of " << tests.size() << ":  Connect " << tests[ii].pin1 << " to " << tests[ii].pin4;
        subTestHeader(stm.str().c_str(), 2);
  
        // Validate the number of pins in test
        if (tests[ii].multipin == true) {
            if (pin1.GetNumPins() <= 1) {
                if (verboseLevel() >= 1) std::cout << "----- WARNING: Skipping this subtest. MultiPin is set to true but there is only one (or 0) pins in " << tests[ii].pin1 << ". -----\n";
                continue;
            }
            if (pin1.GetNumPins() > 2)
                if (verboseLevel() >= 1) std::cout << "----- WARNING: " << tests[ii].pin1 << " has " << pin1.GetNumPins() << " but the test is written to only test two pins. -----\n";
        }
  
        // Simple connect / disconnect
        subTestHeader("Simple connect / disconnect", 3);
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1)));
        VERBOSE_CHECK (checkEqual(pinAlt, CONNECT_ON, MATRIX.GetConnectState(pinAlt)));
        VERBOSE_CHECK (checkEqual(otherPins, CONNECT_OFF, MATRIX.GetConnectState(otherPins)));
        CHECK_REGISTER(pin1,   DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_REGISTER(otherPins, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        BREAKPOINT("AfterTest", stm.str().c_str(), 1);
  
        if (tests[ii].multipin == true) {
            VERBOSE (MATRIX.Disconnect(pinAlt[0]));
            VERBOSE_CHECK (checkEqual(pin1[0], CONNECT_OFF, MATRIX.GetConnectState(pin1[0], pinAlt[0])));
            CHECK_REGISTER(pin1[0], DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            CHECK_ALT_REGISTER(pinAlt[0], DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
            VERBOSE_CHECK (checkEqual(pin1[1], CONNECT_ON, MATRIX.GetConnectState(pin1[1], pinAlt[1])));
            CHECK_REGISTER(pin1[1], DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
            CHECK_ALT_REGISTER(pinAlt[1], DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        }
        VERBOSE (MATRIX.Disconnect(pinAlt));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK (checkEqual(otherPins, CONNECT_OFF, MATRIX.GetConnectState(otherPins)));
        CHECK_REGISTER(pin1+otherPins, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Verify last one wins ALT mode
        subTestHeader("Verify last one wins", 3);
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK (checkEqual(otherPins, CONNECT_OFF, MATRIX.GetConnectState(otherPins)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_REGISTER(otherPins, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
  
        VERBOSE (MATRIX.Connect(pin2, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1)));
        VERBOSE_CHECK (checkEqual(pin2, CONNECT_ON, MATRIX.GetConnectState(pin2, pinAlt)));
        VERBOSE_CHECK (checkEqual(pinAlt, CONNECT_ON, MATRIX.GetConnectState(pinAlt)));
        VERBOSE_CHECK (checkEqual(pin2, CONNECT_ON, MATRIX.GetConnectState(pin2)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
  
        VERBOSE (MATRIX.Disconnect(pinAlt));
        VERBOSE_CHECK (checkEqual(pin1+pin2, CONNECT_OFF, MATRIX.GetConnectState(pin1+pin2)));
        VERBOSE_CHECK (checkEqual(pinAlt, CONNECT_OFF, MATRIX.GetConnectState(pinAlt)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    }
}

TEST(Test_DisconnectNoOp)
{
    PrintTestName();
    vector<DisconnectionTestStruct> tests = { 
        // Pin1                     Pin2             ALT Pin            awgPin   PinML?   Subtest
        {"awg1ap",               "awg1bn",          "awg1altp",        "awg1ap", false } , // 1
        {"awg1an",               "awg1bp",          "awg1altn",        "awg1an", false } , // 2
        {"awg1bp",               "awg1an",          "awg1altp",        "awg1bp", false } , // 3
        {"awg1bn",               "awg1ap",          "awg1altn",        "awg1bn", false } , // 4
        {"awg1ap+awg2ap", "awg1bn+awg2bn", "awg1altp+awg2altp", "awg1ap+awg2ap",  true } , // 5
        {"dig1ap",               "dig1bn",          "dig1altp",        "awg1ap", false } , // 6
        {"dig1an",               "dig1bp",          "dig1altn",        "awg1an", false } , // 7
        {"dig1bp",               "dig1an",          "dig1altp",        "awg1bp", false } , // 8
        {"dig1bn",               "dig1ap",          "dig1altn",        "awg1bn", false } , // 9
        {"dig1ap+dig2ap", "dig1bn+dig2bn", "dig1altp+dig2altp", "awg1ap+awg2ap",  true } , // 10
        //{"awg1ap+dig1ap", "awg1bn+dig1bn", "awg1altp+dig1altp",        "awg1ap",  true }   // 11
    };
  
    // -----------------------------
    // protect against hot switching
    DSP.Stop(dsp1ap2an);
    DSP.SetDUTImpedance(dig1ap2an, 50.0);
    DSP.SetCommonModeOffset(dsp1ap2an, 0.0);
    DSP.SetStaticDCOutput(awg1ap2an, 0.0);
    TIME.WaitForAllDelays();
  
    VERBOSE(DSP.Initialize(allDigPins));
    TIME.WaitForAllDelays();
    VERBOSE(DSP.Initialize(allAwgPins));
    TIME.WaitForAllDelays();
    VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, DSP.GetConnectState(pinsAll, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, DSP.GetConnectState(pinsAll, DSP_LOOPBACK)));
  
    for (int ii(0); ii < tests.size(); ++ii) {
        PinML pin1(tests[ii].pin1);
        PinML pin2(tests[ii].pin2);
        PinML pinAlt(tests[ii].pin3);
        PinML awgPin(tests[ii].awgPin);
        std::ostringstream stm;
        stm << "Subtest " << (ii+1) << " of " << tests.size() << (tests[ii].multipin ? ": PinML" : ": PinM") << ", " << tests[ii].pin1;
        subTestHeader(stm.str().c_str(), 2);
  
        // Disconnect pins that are not connected (No-op)
        subTestHeader("Disconnect pins that are not connected", 3);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Connect DSP_TO_DUT, then disconnect DSP_LOOPBACK, should be No Op
        subTestHeader("Connect DSP, disconnect LB", 3);
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, true)); // No Op
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT))); // still connected
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Connect DSP_LOOPBACK, then disconnect DSP_TO_DUT, should be No Op
        subTestHeader("Connect LB, disconnect DSP", 3);
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, true)); // No Op
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPin, DSP_LOOPBACK, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Connect DSP_TO_DUT, then disconnect ALT, should be No Op
        subTestHeader("Connect DSP, disconnect ALT", 3);
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(MATRIX.Disconnect(pinAlt)); // No Op
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT))); // still connected
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Connect ALT, then disconnect DSP_TO_DUT, should be No Op
        subTestHeader("Connect ALT, disconnect DSP", 3);
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, true)); // No Op
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt))); // still connected
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(MATRIX.Disconnect(pinAlt));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Connect DSP_LOOPBACK, then disconnect ALT, should be No Op
        subTestHeader("Connect LB, disconnect ALT", 3);
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE(MATRIX.Disconnect(pinAlt)); // No Op
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPin, DSP_LOOPBACK, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Connect ALT, then disconnect LB, should be No Op
        subTestHeader("Connect ALT, disconnect LB", 3);
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, true)); // No Op
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt))); // still connected
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(MATRIX.Disconnect(pinAlt));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        subTestHeader("Disconnect InstrToMatrix=False", 3); // Disconnect the entire channel regardless of previous connection [IGNORED]
        // Connect DSP, then disconnect DSP
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        // Connect DSP, then disconnect LB [no-op]
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        // Connect LB, then disconnect LB
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, false));
        VERBOSE(DSP.Disconnect(awgPin, DSP_LOOPBACK, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        // Connect LB, then disconnect DSP [no-op]
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        // Connect ALT, then disconnect DSP [no-op]
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        // Connect ALT, then disconnect LB [no-op]
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        // Disconnect different pin on the channel [no-op]
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(DSP.Disconnect(pin2, DSP_TO_DUT, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
  
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
    }
    // Clean up
    VERBOSE(DSP.Disconnect(pinsAll, DSP_TO_DUT, true));
    VERBOSE(DSP.Disconnect(pinsAll, DSP_LOOPBACK, true));
    VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, DSP.GetConnectState(pinsAll, DSP_TO_DUT)));
    VERBOSE_CHECK(checkEqual(pinsAll, CONNECT_OFF, DSP.GetConnectState(pinsAll, DSP_LOOPBACK)));
}

TEST(Test_ConnectAllPathsComplex)
{
    PrintTestName();
    subTestHeader("*** Go from Previous state to New state without disconnecting and verify last one wins ***", 2);
    vector<ComplexConnectionTestStruct> tests = { 
        //  Pin1                   Pin2             Pin3              ALT Pin            awgPin         awgPin2      awgOtherPin    PinML?  Subtest
        {"awg1ap",               "awg1an",        "awg1bn",          "awg1altp",        "awg1ap",        "awg1an",        "awg1bn", false } , // 1
        {"awg1an",               "awg1ap",        "awg1bp",          "awg1altn",        "awg1an",        "awg1ap",        "awg1bp", false } , // 2
        {"awg1bp",               "awg1bn",        "awg1an",          "awg1altp",        "awg1bp",        "awg1bn",        "awg1an", false } , // 3
        {"awg1bn",               "awg1bp",        "awg1ap",          "awg1altn",        "awg1bn",        "awg1bp",        "awg1ap", false } , // 4
        {"awg1ap+awg2ap", "awg1an+awg2an", "awg1bn+awg2bn", "awg1altp+awg2altp", "awg1ap+awg2ap", "awg1an+awg2an", "awg1bn+awg2bn",  true } , // 5
        {"dig1ap",               "dig1an",        "dig1bn",          "dig1altp",        "awg1ap",        "awg1an",        "awg1bn", false } , // 6
        {"dig1an",               "dig1ap",        "dig1bp",          "dig1altn",        "awg1an",        "awg1ap",        "awg1bp", false } , // 7
        {"dig1bp",               "dig1bn",        "dig1an",          "dig1altp",        "awg1bp",        "awg1bn",        "awg1an", false } , // 8
        {"dig1bn",               "dig1bp",        "dig1ap",          "dig1altn",        "awg1bn",        "awg1bp",        "awg1ap", false } , // 9
        {"dig1ap+dig2ap", "dig1an+dig2an", "dig1bn+dig2bn", "dig1altp+dig2altp", "awg1ap+awg2ap", "awg1an+awg2an", "awg1bn+awg2bn",  true }   // 10
    };
  
    // -----------------------------
    // protect against hot switching
    DSP.Stop(dsp1ap2an);
    DSP.SetDUTImpedance(dig1ap2an, 50.0);
    DSP.SetCommonModeOffset(dsp1ap2an, 0.0);
    DSP.SetStaticDCOutput(awg1ap2an, 0.0);
    TIME.WaitForAllDelays();

    bool const testCalRelays(boolVar("EnableCalRelayTestings"));
  
    for (int ii(0); ii < tests.size(); ++ii) {
        PinML pin1(tests[ii].pin1);
        PinML pin2(tests[ii].pin2);
        PinML pinOther(tests[ii].pin3);
        PinML pinAlt(tests[ii].pin4);
        PinML awgPin(tests[ii].awgPin);
        PinML awgPin2(tests[ii].awgPin2);
        PinML awgPinOther(tests[ii].awgOtherPin);
        utl_IPinML iPins(UTL_GetInternalPinML(pin1));
        bool isPsided(isPpin(iPins.Begin()->GetInstance()));
        unsigned CAL_REL_HI_LO_FIRST(isPsided ? CAL_REL_CAL_HI : CAL_REL_CAL_LO);
        unsigned CAL_REL_HI_LO_SECOND(isPsided ? CAL_REL_CAL_LO : CAL_REL_CAL_HI);
        unsigned CAL_REL_HI_LO_FIRST_OFFSET(isPsided ? CAL_REL_CAL_HI_OFFSET : CAL_REL_CAL_LO_OFFSET);
        unsigned CAL_REL_HI_LO_SECOND_OFFSET(isPsided ? CAL_REL_CAL_LO_OFFSET : CAL_REL_CAL_HI_OFFSET);
        std::ostringstream stm;
        stm << "Subtest " << (ii+1) << " of " << tests.size() << (tests[ii].multipin ? ": PinML" : ": PinM") << ", " << tests[ii].pin1;
        subTestHeader(stm.str().c_str(), 2);
  
        // Go from LB SE to DSP_TO_DUT SE, verify last one wins
        subTestHeader("Previous state: LB SE, New state: DSP SE", 3);
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE(DSP.Connect(awgPin, DSP_TO_DUT, DSP_MODE_SE));
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Go from DSP_TO_DUT SE to LB SE, verify last one wins
        subTestHeader("Previous state: DSP SE, New state: LB SE", 3);
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
  
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPin, DSP_LOOPBACK, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        // Go from DSP_TO_DUT SE to LB DIFF
        subTestHeader("Previous state: DSP SE, New state: LB DIFF", 3);
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
  
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
        }
  
        VERBOSE(DSP.Disconnect(pin1+pin2, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPin, DSP_LOOPBACK, true));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);
        }
  
        // Go from DSP_TO_DUT DIFF to LB DIFF
        subTestHeader("Previous state: DSP DIFF, New state: LB DIFF", 3);
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
  
        VERBOSE(DSP.Connect(awgPin2, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE(DSP.Connect(pin2, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
        }
  
        VERBOSE(DSP.Disconnect(pin1+pin2, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPin2, DSP_LOOPBACK, true));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);
        }
  
        // Go from DSP_TO_DUT DIFF to LB SE
        subTestHeader("Previous state: DSP DIFF, New state: LB SE", 3);
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
  
        VERBOSE(DSP.Connect(awgPin2, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin2, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin2, CONNECT_ON,  DSP.GetConnectState(pin2, DSP_LOOPBACK)));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x0);
        }
  
        VERBOSE(DSP.Disconnect(pin2, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPin2, DSP_LOOPBACK, true));
        VERBOSE_CHECK(checkEqual(pin2, CONNECT_OFF, DSP.GetConnectState(pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        // Go from LB SE to DSP diff
        subTestHeader("Previous state: LB SE, New state: DSP DIFF", 3);
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        VERBOSE(DSP.Connect(pin1+pin2, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE(DSP.Connect(awgPin+awgPin2, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        VERBOSE(DSP.Disconnect(pin1+pin2, DSP_TO_DUT, true));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Go from LB diff to DSP SE
        subTestHeader("Previous state: LB DIFF, New state: DSP SE", 3);
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
        }
  
        VERBOSE(DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE(DSP.Connect(awgPin, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pin2, CONNECT_OFF, DSP.GetConnectState(pin2, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);
        }
  
        VERBOSE(DSP.Disconnect(pin1, DSP_TO_DUT, true));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Go from LB diff to DSP diff
        subTestHeader("Previous state: LB DIFF, New state: DSP DIFF", 3);
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xF);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x0);
        }
  
        VERBOSE(DSP.Connect(pin2, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE(DSP.Connect(awgPin2, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_ON,  DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        VERBOSE(DSP.Disconnect(awgPin, DSP_LOOPBACK, true));
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_HI, CAL_REL_CAL_HI_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_CAL_LO, CAL_REL_CAL_LO_OFFSET, 0x1);
        }
        
        VERBOSE(DSP.Disconnect(pin1+pin2, DSP_TO_DUT, true));
        VERBOSE_CHECK(checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        // Go from DSP SE to ALT
        subTestHeader("Previous state: DSP SE, New state: ALT", 3);
        VERBOSE (DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
  
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE (MATRIX.Disconnect(pinAlt));
  
        // Go from DSP DIFF to ALT
        subTestHeader("Previous state: DSP DIFF, New state: ALT", 3);
        VERBOSE (DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE_CHECK (checkEqual(pin1+pin2, CONNECT_ON, DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
  
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK (checkEqual(pin1+pin2, CONNECT_OFF, DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE (MATRIX.Disconnect(pinAlt));
  
        // Go from ALT to DSP SE, same pin
        subTestHeader("Previous state: ALT, New state: DSP SE (same pin)", 3);
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
  
        VERBOSE (DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, DSP.GetConnectState(pin1, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE (DSP.Disconnect(pin1, DSP_TO_DUT, true));
  
        // Go from ALT to DSP DIFF, same pin
        subTestHeader("Previous state: ALT, New state: DSP DIFF (same pin)", 3);
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_REGISTER(pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        VERBOSE (DSP.Connect(pin1, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE_CHECK (checkEqual(pin1+pin2, CONNECT_ON, DSP.GetConnectState(pin1+pin2, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1+pin2, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        VERBOSE (DSP.Disconnect(pin1, DSP_TO_DUT, true));
  
        // Go from ALT to DSP SE, different pin
        subTestHeader("Previous state: ALT, New state: DSP SE (different pin)", 3);
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
  
        VERBOSE (DSP.Connect(pinOther, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE_CHECK (checkEqual(pinOther, CONNECT_ON, DSP.GetConnectState(pinOther, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE (DSP.Disconnect(pinOther, DSP_TO_DUT, true));
  
        // Go from ALT to DSP DIFF, different pin
        subTestHeader("Previous state: ALT, New state: DSP DIFF (different pin)", 3);
        VERBOSE (MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
  
        VERBOSE (DSP.Connect(pinOther, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE_CHECK (checkEqual(pinOther, CONNECT_ON, DSP.GetConnectState(pinOther, DSP_TO_DUT)));
        VERBOSE_CHECK (checkEqual(pin1, CONNECT_OFF, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        VERBOSE (DSP.Disconnect(pinOther, DSP_TO_DUT, true));
  
        // Go from LB mode to MATRIX connection, verify last one wins
        subTestHeader("Previous state: LB SE, New state: ALT (same pin)", 3);
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x0);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
  
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_OFF, DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
        VERBOSE(MATRIX.Disconnect(pinAlt));
  
        // Go from LB mode to MATRIX connection, different pin
        subTestHeader("Previous state: LB SE, New state: ALT (different pin)", 3);
        VERBOSE(DSP.Connect(awgPinOther, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pinOther, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pinOther, CONNECT_ON,  DSP.GetConnectState(pinOther, DSP_LOOPBACK)));
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are opened due to the LB connection
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x0);
        }
  
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        VERBOSE_CHECK(checkEqual(pin1+pinOther, CONNECT_OFF, DSP.GetConnectState(pin1+pinOther, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        if (testCalRelays) {
            TIME.WaitForAllDelays();
            // verify that cal relays are closed after LB disconnect
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_FIRST, CAL_REL_HI_LO_FIRST_OFFSET, 0x1);
            CHECK_REGISTER(pin1, CAL_REL, CAL_REL_HI_LO_SECOND, CAL_REL_HI_LO_SECOND_OFFSET, 0x1);
        }
        VERBOSE(MATRIX.Disconnect(pinAlt));
  
        // Go from MATRIX connection to LB mode
        subTestHeader("Previous state: ALT, New state: LB SE (same pin)", 3);
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
  
        VERBOSE(DSP.Connect(awgPin, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pin1, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON,  DSP.GetConnectState(pin1, DSP_LOOPBACK)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE(DSP.Disconnect(pin1, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPin, DSP_LOOPBACK, true));
  
        // Go from MATRIX connection to LB mode, different pin
        subTestHeader("Previous state: ALT, New state: LB SE (different pin)", 3);
        VERBOSE(MATRIX.Connect(pin1, pinAlt, false));
        VERBOSE_CHECK(checkEqual(pin1, CONNECT_ON, MATRIX.GetConnectState(pin1, pinAlt)));
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_ALT_REGISTER(pinAlt, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
  
        VERBOSE(DSP.Connect(awgPinOther, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Connect(pinOther, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE_CHECK(checkEqual(pinOther, CONNECT_ON,  DSP.GetConnectState(pinOther, DSP_LOOPBACK)));
        CHECK_REGISTER(pinOther, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        CHECK_REGISTER(pin1, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE(DSP.Disconnect(pinOther, DSP_LOOPBACK, true));
        VERBOSE(DSP.Disconnect(awgPinOther, DSP_LOOPBACK, true));
    }
}

// Test static offsets and DUT Impedance
TEST(Test_StaticOffsets)
{
    PrintTestName();
    std::string title("StaticOffsets");
    bool const isEnableDig(boolVar("EnableDigTestings"));
    // Test 1ap and 2an to see effect on p and n for the same test
    // Warning capture on 2an are sign inverted
    // force 0V ac & dc to avoid hot-switching at connect
    // 1. AWG force 0V AC and DC
    VERBOSE(DSP.Stop(pinsAll));
    VERBOSE(DSP.SetOffsetMode(pinsAll, DSP_OFFSET_GROUND));
    //VERBOSE(DSP.SetCommonModeOffset(pinsAll, 0.0));
    VERBOSE(DSP.SetStaticDCOutput(allAwgPins, 0.0));
    VERBOSE(TIME.WaitForAllDelays());
  
    // 2. DIG AC setup
    bool const isLoopback(boolVar("InternalLoopback"));
    int const points(4);
    StringS const capture("captureStaticOffset");
    VERBOSE(DSP.DefineWaveform(capture, dig1ap2an));
    VERBOSE(DSP.SetSampleRate(capture, 1e6));
    VERBOSE(DSP.SetPoints(capture, points));
    VERBOSE(DSP.SetRange(capture, 2.0 V));
    VERBOSE(DSP.Select(capture, dig1ap2an));
    VERBOSE(DSP.Prepare());
    VERBOSE(TIME.WaitForAllDelays());
  
    // 3. disconnect
    subTestHeader("capture DIGP SE 0.0V (P tied to GND on LB, N tied to vcm via 50 Ohm)", 2);
    //regWrite(dig1ap2an, DIG_VCM_DAC_REF2, 0, DIG_VCM_DAC_REF2_VAL, DIG_VCM_DAC_REF2_VAL_OFFSET, DIG_VCM_DAC_REF2_VAL_RESET);
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0)); // ok with LB or without LB
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Disconnect(dig1ap2an, DSP_LOOPBACK));
    VERBOSE(DSP.Disconnect(dig1ap2an, DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Disconnect(awg1ap2an, DSP_LOOPBACK));
    VERBOSE(DSP.Disconnect(awg1ap2an, DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());
    // 4. DIG DC setup with impedance
  
    // 3. connect
    PinML dig1an2ap("dig1an");
    dig1an2ap += "dig2ap";
    VERBOSE(DSP.Connect(dig1an2ap, DSP_TO_DUT, DSP_MODE_SE));
    // 5. AWG AC and DC setup
    // 6. start
    VERBOSE(DSP.Start(dig1an2ap));
    VERBOSE_CHECK(checkEqual(dig1an2ap, false, DSP.Wait(dig1ap2an)));
    VERBOSE(DSP.Stop(dig1an2ap));
    FloatM2D dataM2D, dataSimM2D(dig1an2ap.GetNumPins(), points, 0.0);
    VERBOSE(DSP.ReadWaveform(capture, dig1an2ap, dataM2D, dataSimM2D));
    if (isEnableDig)
        VERBOSE_CHECK(checkClose(dig1an2ap, 0.0, dataM2D, getTolerance(0.0, delta)));
    BREAKPOINT("AfterTest", "capture disconnected 1an2ap SE 0.0V", 1);
    VERBOSE(DSP.Disconnect(dig1an2ap, DSP_TO_DUT));
  
    VERBOSE(DSP.Connect(dig1ap2an, DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(DSP.Start(dig1ap2an));
    VERBOSE_CHECK(checkEqual(dig1ap2an, false, DSP.Wait(dig1ap2an)));
    VERBOSE(DSP.Stop(dig1ap2an));
    FloatM2D digDataAt0; // hack to work-around dc offset at DIG 0.0V
    VERBOSE(DSP.ReadWaveform(capture, dig1ap2an, digDataAt0, dataSimM2D));
    if (isEnableDig)
        VERBOSE_CHECK(checkClose(dig1ap2an, 0.0, digDataAt0, getTolerance(0.0, delta)));
    BREAKPOINT("AfterTest", "capture disconnected 1ap2an SE 0.0V", 1);
  
    subTestHeader("capture DIG DIFF 0.0V (PN tied to GND on LB, vcm out of equation)", 2);
    VERBOSE(DSP.Connect(dig1ap2an, DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(DSP.Start(dig1ap2an));
    VERBOSE_CHECK(checkEqual(dig1ap2an, false, DSP.Wait(dig1ap2an)));
    VERBOSE(DSP.Stop(dig1ap2an));
    VERBOSE(DSP.ReadWaveform(capture, dig1ap2an, dataM2D, dataSimM2D));
    if (isEnableDig)
        VERBOSE_CHECK(checkClose(dig1ap2an, 0.0, dataM2D, getTolerance(0.0, delta)));
    BREAKPOINT("AfterTest", "capture disconnected DIFF 0.0V", 1);
  
    int const numPins(dig1ap2an.GetNumPins());
  
    struct StaticOffsetTest{
        std::string id;
        DSP_CONNECT_MODE dspConnectMode;
        double awgDutImpedance;
        double awgVcm;
        double awgVos;
        double digDutImpedance;
        double digVcm;
    };
    typedef std::list<StaticOffsetTest> StaticOffsetTestList;
    StaticOffsetTestList tests {
    //    id   connect       aDutImp  aVcm  avos  dDutImp dVcm
        {"A1", DSP_MODE_SE  , DBL_MAX, 0.0, 0.0, DBL_MAX, 0.0}, // AWG SE Hi-Z
        {"A2", DSP_MODE_SE  , DBL_MAX, 0.5, 0.0, DBL_MAX, 0.0},
        {"A3", DSP_MODE_SE  , DBL_MAX, 0.5, 0.1, DBL_MAX, 0.0},
        {"A4", DSP_MODE_SE  , DBL_MAX, 0.5, 0.1,    50.0, 0.0},
        {"A5", DSP_MODE_SE  , DBL_MAX, 0.5, 0.1, DBL_MAX, 0.5},
        {"B1", DSP_MODE_SE  ,    50.0, 0.0, 0.0, DBL_MAX, 0.0}, // AWG SE 50 Ohm
        {"B2", DSP_MODE_SE  ,    50.0, 0.5, 0.0, DBL_MAX, 0.0},
        {"B3", DSP_MODE_SE  ,    50.0, 0.5, 0.1, DBL_MAX, 0.0},
        {"B4", DSP_MODE_SE  ,    50.0, 0.5, 0.1,    50.0, 0.0},
        {"B5", DSP_MODE_SE  ,    50.0, 0.5, 0.1,    50.0, 0.5},
        {"C1", DSP_MODE_DIFF, DBL_MAX, 0.0, 0.0, DBL_MAX, 0.0}, // AWG DIFF Hi-Z
        {"C2", DSP_MODE_DIFF, DBL_MAX, 0.5, 0.0, DBL_MAX, 0.0},
        {"C3", DSP_MODE_DIFF, DBL_MAX, 0.5, 0.1, DBL_MAX, 0.0},
        {"C4", DSP_MODE_DIFF, DBL_MAX, 0.5, 0.1,    50.0, 0.0},
        {"C5", DSP_MODE_DIFF, DBL_MAX, 0.5, 0.1, DBL_MAX, 0.5},
        {"D1", DSP_MODE_DIFF,    50.0, 0.0, 0.0, DBL_MAX, 0.0}, // AWG DIFF 50 Ohm
        {"D2", DSP_MODE_DIFF,    50.0, 0.5, 0.0, DBL_MAX, 0.0},
        {"D3", DSP_MODE_DIFF,    50.0, 0.5, 0.1, DBL_MAX, 0.0},
        {"D4", DSP_MODE_DIFF,    50.0, 0.5, 0.1,    50.0, 0.0},
        {"D5", DSP_MODE_DIFF,    50.0, 0.5, 0.1,    50.0, 0.5},
        {"E1", DSP_MODE_DIFF, DBL_MAX, 0.0, 0.0,   100.0, 0.0}, // AWG DIFF HiZ    DIG DIFF 100 Ohm (balanced)
        {"E2", DSP_MODE_DIFF, DBL_MAX, 0.5, 0.0,   100.0, 0.0},
        {"E3", DSP_MODE_DIFF, DBL_MAX, 0.5, 0.1,   100.0, 0.0},
        {"F1", DSP_MODE_DIFF,    50.0, 0.0, 0.0,   100.0, 0.0}, // AWG DIFF 50 Ohm DIG DIFF 100 Ohm (balanced)
        {"F2", DSP_MODE_DIFF,    50.0, 0.5, 0.0,   100.0, 0.0},
        {"F3", DSP_MODE_DIFF,    50.0, 0.5, 0.1,   100.0, 0.0},
    };
  
    subTestHeader("    ID, Connection, , awgDUTImpedance, awgVcm, awgVos, , digDutImpedance, digVcm, , dig1ap, dig2an, , scope1ap, scope2an", 2);
    for (auto const &test : tests) {
        double const scope1ap((100.0 == test.digDutImpedance)
                              ? (test.awgVcm + test.awgVos / 2.0) * (1.0 + 50.0/test.awgDutImpedance)
                              : ((test.awgVcm + test.awgVos) * (1.0 + 50.0/test.awgDutImpedance) + test.digVcm * 50.0 / test.digDutImpedance) / (1.0 + 50.0/test.digDutImpedance));
        double const scope2an((100.0 == test.digDutImpedance)
                              ? (test.awgVcm - test.awgVos / 2.0) * (1.0 + 50.0/test.awgDutImpedance)
                              : ((test.awgVcm - test.awgVos) * (1.0 + 50.0/test.awgDutImpedance) + test.digVcm * 50.0 / test.digDutImpedance) / (1.0 + 50.0/test.digDutImpedance));
        double const dig1apExpected((test.dspConnectMode == DSP_MODE_DIFF) ? (scope1ap - scope2an) : (scope1ap - test.digVcm));
        double const dig2anExpected((test.dspConnectMode == DSP_MODE_DIFF) ? (scope1ap - scope2an) : (test.digVcm  -scope2an));
  
        std::ostringstream stm;
        stm << "    " << test.id
            << ((test.dspConnectMode == DSP_MODE_DIFF) ? ", DIFF, , " : ",   SE, , ");
        if (test.awgDutImpedance == DBL_MAX)
            stm << " Hi-Z ";
        else
            stm << std::setw(3) << test.awgDutImpedance << "Ohm";
        if (!test.awgVcm)
            stm << ", GROUND";
        else
            stm << ", " << std::setw(6) << std::setprecision(1) << Cosmos::VoltageValue(test.awgVcm);
        stm << ", " << std::setw(6) << std::setprecision(1) << Cosmos::VoltageValue(test.awgVos);
        if (test.digDutImpedance == DBL_MAX)
            stm << ", ,  Hi-Z ";
        else
            stm << ", , "<< std::setw(3) << test.digDutImpedance << "Ohm";
        if (!test.digVcm)
            stm << ", GROUND";
        else
            stm << ", " << std::setw(6) << std::setprecision(1) << Cosmos::VoltageValue(test.digVcm);
        stm << ", , "<< std::setw(6) << std::setprecision(1) << Cosmos::VoltageValue(dig1apExpected) << ", " << std::setw(6) << std::setprecision(1) << Cosmos::VoltageValue(dig2anExpected)
            << ", , "<< std::setw(6) << std::setprecision(1) << Cosmos::VoltageValue(scope1ap) << ", " << std::setw(6) << std::setprecision(1) << Cosmos::VoltageValue(scope2an);
        if (verboseLevel() > 3)
            std::cout << "    ID, Connection, , awgDUTImpedance, awgVcm, awgVos, , digDutImpedance, digVcm, , dig1ap, dig2an, , scope1ap, scope2an" << std::endl;
        subTestHeader(stm.str().c_str(), 2);
  
        // force 0V dc to avoid hot-switching at connect (not running ac in this loop, ac at 0V before entering loop)
        // 1. AWG force 0V DC
        // 2. DIG AC setup
        VERBOSE(DSP.SetCommonModeOffset(dsp1ap2an, 0.0));
        VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
        // 3. connect
        VERBOSE(DSP.Connect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, test.dspConnectMode));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Connect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, test.dspConnectMode));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 4. DIG DC setup with impedance
        // 5. AWG AC and DC setup
        VERBOSE(DSP.SetDUTImpedance(awg1ap2an, test.awgDutImpedance));
        VERBOSE(DSP.SetDUTImpedance(dig1ap2an, test.digDutImpedance));
        VERBOSE(TIME.WaitForAllDelays());
        if (!test.awgVcm)
            VERBOSE(DSP.SetOffsetMode(awg1ap2an, DSP_OFFSET_GROUND));
        else {
            VERBOSE(DSP.SetCommonModeOffset(awg1ap2an, test.awgVcm));
            VERBOSE(DSP.SetOffsetMode(awg1ap2an, DSP_OFFSET_INTERNAL));
        }
        VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, test.awgVos));
  
        if (!test.digVcm)
            VERBOSE(DSP.SetOffsetMode(dig1ap2an, DSP_OFFSET_GROUND));
        else {
            VERBOSE(DSP.SetCommonModeOffset(dig1ap2an, test.digVcm));
            VERBOSE(DSP.SetOffsetMode(dig1ap2an, DSP_OFFSET_INTERNAL));
        }
  
        // 6. start
        VERBOSE(DSP.Start(dig1ap2an));
        VERBOSE_CHECK(checkEqual(dig1ap2an, false, DSP.Wait(dig1ap2an)));
        VERBOSE(DSP.Stop(dig1ap2an));
  
        FloatM2D dataM2D, dataSimM2D(dig1ap2an.GetNumPins(), points, dig1apExpected);
        dataSimM2D.SetValue(1, FloatM1D(points, dig2anExpected));
        VERBOSE(DSP.ReadWaveform(capture, dig1ap2an, dataM2D, dataSimM2D));
        saveToFiles(title + test.id, numPins, dataM2D, 1e-6);
        if (isEnableDig)
            VERBOSE_CHECK(checkClose(dig1ap2an, dataSimM2D, dataM2D, getTolerance(dig1apExpected, delta)));
        BREAKPOINT("AfterTest", stm.str().c_str(), 1);

        // force 0V ac & dc to avoid hot-switching at disconnect
        // 1. AWG force 0V AC, DIG stop
        // 2. AWG & DIG 0V DC
        VERBOSE(DSP.SetOffsetMode(dsp1ap2an, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
        VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
        // 3. disconnect
        VERBOSE(DSP.Disconnect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Disconnect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
    }
    VERBOSE(DSP.DeleteWaveform(capture));
}

// Test Start, Stop and Wait APIs
TEST(Test_StartStopWaitAwg)
{
    PrintTestName();
    VERBOSE(DSP.SetDUTImpedance(pinsAll, DBL_MAX));
  
    //                                         AllPins             TestPins (must be a subset of AllPins)
    vector<StartStopWaitStruct> tests = { { "awg1ap+awg2an",        "awg1ap" },
                                          { "awg1ap+awg2an",        "awg2an" },
                                          { "awg1ap+awg2an", "awg1ap+awg2an" } };
  
    for (int testNum(0); testNum < tests.size(); ++testNum) {
        PinML allAwg(tests[testNum].allPins);
        PinML testPins(tests[testNum].testPins);
        std::ostringstream stm;
        stm << "Subtest " << (testNum + 1) << " of " << tests.size() << ": " << tests[testNum].testPins;
        subTestHeader(stm.str().c_str(), 2);
  
        // -------------------------------------------------------
        // Waveform CPU Start
        subTestHeader("AWGPRISM Waveform status CPU Start", 3);
        StringS const awgWaveform("MyAwgWaveform");
        VERBOSE(DSP.DefineSineWaveform(awgWaveform, allAwg, 0.1, 0, 100e6, 10, 1000));
        VERBOSE(DSP.SetRange(awgWaveform, 1.0));
        VERBOSE(DSP.Select(awgWaveform, testPins));
        StringM1D statusAwgM1D(allAwg.GetNumPins(), ResetValue), statusAwgexpectedM1D(allAwg.GetNumPins(), Idle);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, Idle, statusAwgM1D));
        VERBOSE(DSP.Prepare());
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","AwgWaveformTest[1] After DSP.Prepare, check Status=Idle", 1);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Running);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","AwgWaveformTest[2] After DSP.Start, check Status=Running", 1);
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Idle);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
  
        UnitTestSetupObjects setupObjects("SyncTableShared");
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        PinM pinTrigStart("trOutAwgStartShared");
        PinM pinTrigNext ("trOutAwgNextShared");
  
        // -------------------------------------------------------
        // Waveform Trigger Start
        subTestHeader("AWGPRISM Waveform status Trigger Start", 3);
        VERBOSE(SYS.ConnectSyncRef(pinTrigStart, "SyncRefAwgStartShared"));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Armed);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","AwgWaveformTriggerTest[1] After DSP.Start, check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigStart));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Running);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","AwgWaveformTriggerTest[2] After generate start trigger, check Status=Running", 1);
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Idle);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_START));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigStart));
  
        // -------------------------------------------------------
        // Sequence CPU Start
        subTestHeader("AWGPRISM Sequence status CPU Start", 3);
        StringS const awgSequence("MyAwgSequence");
        VERBOSE(DSP.DefineSequence(awgSequence, allAwg));
        VERBOSE(DSP.SetRange(awgSequence, 0.8));
        VERBOSE(DSP.AddWavelet(awgSequence, DSPSequenceSetupStruct("myWavelet1", awgWaveform)));
        VERBOSE(DSP.AddWavelet(awgSequence, DSPSequenceSetupStruct("myWavelet2", awgWaveform)));
        VERBOSE(DSP.AddWavelet(awgSequence, DSPSequenceSetupStruct("myWavelet3", awgWaveform)));
        VERBOSE(DSP.Select(awgSequence, testPins));
        VERBOSE(DSP.Prepare());
        VERBOSE(SYS.ConnectSyncRef(pinTrigNext , "SyncRefAwgNextShared"));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_NEXT, "SyncRefAwgNextShared", DSP_TRIGGER_RISING));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Idle);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[1] After Prepare (before DSP.Start), check Status=Idle", 1);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Running);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[2] After DSP.Start (wavelet1), check Status=Running", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[3] After generate next trigger (wavelet2), check Status=Running", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[4] After generate next trigger (wavelet3), check Status=Running", 1);
        VERBOSE_CHECK(checkEqual(testPins, false, DSP.Wait(testPins)));
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Idle);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[5] After DSP.Stop, check Status=Idle", 1);
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigNext));
  
        // -------------------------------------------------------
        // Sequence Trigger Start
        VERBOSE(SYS.ConnectSyncRef(pinTrigStart, "SyncRefAwgStartShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigNext , "SyncRefAwgNextShared"));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_NEXT, "SyncRefAwgNextShared", DSP_TRIGGER_RISING));
        subTestHeader("AWGPRISM Sequence status Trigger Start", 3);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Armed);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[1] After DSP.Start, check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigStart));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Running);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[2] After generate start trigger (wavelet1), check Status=Running", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[3] After generate next trigger (wavelet2), check Status=Running", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[4] After generate next trigger (wavelet3), check Status=Running", 1);
        VERBOSE_CHECK(checkEqual(testPins, false, DSP.Wait(testPins)));
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Idle);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","SequenceTest[5] After DSP.Stop, check Status=Idle", 1);
  
        // -------------------------------------------------------
        // ComplexTest: While sequence is running, call Start and see status go back to Armed
        subTestHeader("AWGPRISM Sequence status Running->Armed", 3);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Armed);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","ComplexTest[1] After DSP.Start, check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigStart));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Running);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","ComplexTest[2] After generate start trigger (wavelet1), check Status=Running", 1);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Armed);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
        BREAKPOINT("AfterTest","ComplexTest[3] After DSP.Start, check Status=Armed", 1);
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusAwgM1D, allAwg, ResetValue, allAwg, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, allAwg, Idle, testPins, Idle);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwg, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(allAwg, statusAwgexpectedM1D, statusAwgM1D));
  
        // cleanup
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_START));
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigStart));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigNext));
        VERBOSE(DSP.DeleteSequence(awgSequence));
        VERBOSE(DSP.DeleteWaveform(awgWaveform));
    }
}

TEST(Test_StartStopWaitDig)
{
    PrintTestName();
    int const points(1024);
    double const sampleRate(1e6);
    double const waitTime((points / sampleRate) * 1.20); // time to wait for a capture to be finished in order to read a stable state
    VERBOSE(DSP.SetDUTImpedance(pinsAll, DBL_MAX));
  
    //                                         AllPins             TestPins (must be a subset of AllPins)
    vector<StartStopWaitStruct> tests = { { "dig1ap+dig2an",        "dig1ap" },
                                          { "dig1ap+dig2an",        "dig2an" },
                                          { "dig1ap+dig2an", "dig1ap+dig2an" } };
  
    for (int testNum(0); testNum < tests.size(); ++testNum) {
        PinML allDig(tests[testNum].allPins);
        PinML testPins(tests[testNum].testPins);
        std::ostringstream stm;
        stm << "Subtest " << (testNum + 1) << " of " << tests.size() << ": " << tests[testNum].testPins;
        subTestHeader(stm.str().c_str(), 2);
  
        // -------------------------------------------------------
        // Waveform CPU Start
        subTestHeader("DIGPRISM Waveform status CPU Start", 3);
        StringS const digWaveform("MyDigWaveform");
        VERBOSE(DSP.DefineWaveform(digWaveform, allDig));
        VERBOSE(DSP.SetSampleRate(digWaveform, sampleRate));
        VERBOSE(DSP.SetPoints(digWaveform, points));
        VERBOSE(DSP.SetRange(digWaveform, 2.0 V));
        VERBOSE(DSP.Select(digWaveform, testPins));
        StringM1D statusDigM1D(allDig.GetNumPins(), ResetValue), statusDigexpectedM1D(allDig.GetNumPins(), Idle);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, Idle, statusDigM1D));
        VERBOSE(DSP.Prepare());
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigWaveformTest[1] After DSP.Prepare, check Status=Idle", 1);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        TIME.Wait(waitTime); // allow time for state to get from Running to Idle
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigWaveformTest[2] After DSP.Start, check Status=Idle", 1);
        VERBOSE_CHECK(checkEqual(testPins, false, DSP.Wait(testPins)));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
  
        UnitTestSetupObjects setupObjects("SyncTableShared");
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        PinM pinTrigStart("trOutDigStartShared");
        PinM pinTrigNext("trOutDigNextShared");
  
        // -------------------------------------------------------
        // Waveform Trigger Start
        subTestHeader("DIGPRISM Waveform status Trigger Start", 3);
        VERBOSE(SYS.ConnectSyncRef(pinTrigStart, "SyncRefDigStartShared"));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Armed);
        TIME.Wait(waitTime); // allow time for state to get from Idle to Armed
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigWaveformTriggerTest[1] After DSP.Start, check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigStart));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Idle);
        TIME.Wait(waitTime); // allow time for status to go from Running to Idle
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigWaveformTriggerTest[2] After generate start trigger, check Status=Idle", 1);
        VERBOSE_CHECK(checkEqual(testPins, false, DSP.Wait(testPins)));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDig, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_START));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigStart));
  
        // -------------------------------------------------------
        // Sequence CPU Start
        subTestHeader("DIGPRISM Sequence status CPU Start", 3);
        VERBOSE(SYS.ConnectSyncRef(pinTrigNext, "SyncRefDigNextShared"));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_NEXT, "SyncRefDigNextShared", DSP_TRIGGER_RISING));
        StringS const digSequence("MyDigSequence");
        VERBOSE(DSP.DefineSequence(digSequence, dig1ap2an));
        VERBOSE(DSP.SetRange(digSequence, 1.6));
        VERBOSE(DSP.SetSampleRate(digSequence, sampleRate));
        VERBOSE(DSP.DefineWaveform("waveform1", dig1ap2an));
        VERBOSE(DSP.DefineWaveform("waveform2", dig1ap2an));
        VERBOSE(DSP.DefineWaveform("waveform3", dig1ap2an));
        VERBOSE(DSP.SetPoints("waveform1", points));
        VERBOSE(DSP.SetPoints("waveform2", points));
        VERBOSE(DSP.SetPoints("waveform3", points));
        VERBOSE(DSP.AddWavelet(digSequence, DSPSequenceSetupStruct("myWavelet1", "waveform1")));
        VERBOSE(DSP.AddWavelet(digSequence, DSPSequenceSetupStruct("myWavelet2", "waveform2")));
        VERBOSE(DSP.AddWavelet(digSequence, DSPSequenceSetupStruct("myWavelet3", "waveform3")));
        VERBOSE(DSP.Select(digSequence, testPins));
        VERBOSE(DSP.Prepare());
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Idle);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceCPUStartTest[1] After Prepare (before DSP.Start), check Status=Idle", 1);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Armed);
        TIME.Wait(waitTime); // allow time for status to go from Running back to Armed
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceCPUStartTest[2] After DSP.Start (wavelet1), check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        TIME.Wait(waitTime); // allow time for status to go from Running back to Armed
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceCPUStartTest[3] After generate next trigger (wavelet2), check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Idle);
        TIME.Wait(waitTime); // allow time for status to go from Running back to Idle
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceCPUStartTest[4] After generate next trigger (wavelet3), check Status=Idle", 1);
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigNext));
  
        // -------------------------------------------------------
        // Sequence Trigger Start
        subTestHeader("DIGPRISM Sequence status Trigger Start", 3);
        VERBOSE(SYS.ConnectSyncRef(pinTrigStart, "SyncRefDigStartShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigNext, "SyncRefDigNextShared"));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(testPins, DSP_TRIGGER_NEXT, "SyncRefDigNextShared", DSP_TRIGGER_RISING));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Idle);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceTriggerStartTest[1] After Prepare (before DSP.Start), check Status=Idle", 1);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Armed);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceTriggerStartTest[2] After DSP.Start, check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigStart));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        TIME.Wait(waitTime); // allow time for status to go from Running back to Armed
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceTriggerStartTest[3] After generate start trigger (wavelet1), check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        TIME.Wait(waitTime); // allow time for status to go from Running back to Armed
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceTriggerStartTest[4] After generate next trigger (wavelet2), check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigNext));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Idle);
        TIME.Wait(waitTime); // allow time for status to go from Running back to Idle
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigSequenceTriggerStartTest[5] After generate next trigger (wavelet3), check Status=Idle", 1);
  
        // -------------------------------------------------------
        // ComplexTest: While sequence is running, call Start and see status is still Armed
        subTestHeader("DIGPRISM Sequence status Running->Armed", 3);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Armed);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigComplexTest[1] After DSP.Start, check Status=Armed", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigStart));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        TIME.Wait(waitTime); // allow time for status to go from Running back to Armed
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigComplexTest[2] After generate start trigger (wavelet1), check Status=Armed", 1);
        VERBOSE(DSP.Start(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
        BREAKPOINT("AfterTest","DigComplexTest[3] After DSP.Start, check Status=Armed", 1);
        VERBOSE(DSP.Stop(testPins));
        FillExpectStatus(statusDigM1D, allDig, ResetValue, allDig, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, allDig, Idle, testPins, Idle);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, dig1ap2an, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(allDig, statusDigexpectedM1D, statusDigM1D));
  
        // cleanup
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_START));
        VERBOSE(DSP.DisconnectTrigger(testPins, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigStart));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigNext));
        VERBOSE(DSP.DeleteSequence(digSequence));
        VERBOSE(DSP.DeleteWaveform(digWaveform));
    }
}

// Test Single Tone Waveform
TEST(Test_SingleToneWaveform)
{
    PrintTestName();
  
    bool const isLoopback(boolVar("InternalLoopback"));
    bool const isEnableDig(boolVar("EnableDigTestings"));
  
    UnitTestSetupObjects setupObjects("SyncTableShared");
    PinM pinTrigAwgStart("trOutAwgStartShared"), pinTrigDigStart("trOutDigStartShared");
    VERBOSE(SYS.ConnectSyncRef(pinTrigAwgStart, "SyncRefAwgStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigDigStart, "SyncRefDigStartShared"));
    if (boolVar("ShowEventDisplay", false)) {
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }
  
    // fixed params: DutImpedance=Hi-Z, Vcm=GROUND
    struct ToneTest{
        std::string id;
        DSP_CONNECT_MODE dspConnectMode;
        bool isTriggerStart;
        StringS awgpins;
        double amplitude;
        double tone;
        double phase;
        double awgVos;
        //double awgVcm;
        StringS digpins;
        double digRange, digSrate;
        unsigned digPoints, digUtp;
        //double digVcm;
        bool isPinSubset;
    };
    typedef std::list<ToneTest> ToneTestList;
    ToneTestList tests {
    //    id                         connection    mod    awgpins      ampl  tone     phase  vos  digpins     drng   dsrate   pts utp subset
        {"SingleToneR0p1CpuS" ,     DSP_MODE_SE  , false, "awg1ap2an", 0.1 ,  1e6,      0.0, 0.0, "dig1ap2an", 0.2, 102.4e6, 1024, 32, false}, // use UTP to get better SNR at 0.1V range
        {"SingleToneR0p1TrigS",     DSP_MODE_SE  , true , "awg1ap2an", 0.09,  2e6,      0.0, 0.0, "dig1ap2an", 0.2, 102.4e6, 1024, 32, false},
        {"SingleToneR0p5CpuS" ,     DSP_MODE_SE  , false, "awg1ap2an", 0.3 ,  3e6,      0.0, 0.0, "dig1ap2an", 0.6, 102.4e6, 1024,  8, false},
        {"SingleToneR0p5TrigS",     DSP_MODE_SE  , true , "awg1ap2an", 0.2 ,  4e6,      0.0, 0.0, "dig1ap2an", 1.0, 102.4e6, 1024, 16, false},
        {"SingleToneR1CpuS",        DSP_MODE_SE  , false, "awg1ap2an", 0.8 ,  5e6,      0.0, 0.0, "dig1ap2an", 1.6, 102.4e6, 1024,  1, true },
        {"SingleToneR1TrigS",       DSP_MODE_SE  , true , "awg1ap2an", 0.7 ,  6e6,      0.0, 0.0, "dig1ap2an", 1.6, 102.4e6, 1024,  1, false},
        {"SingleToneR1CpuD",        DSP_MODE_DIFF, false, "awg1ap2an", 1.0 ,  7e6,      0.0, 0.0, "dig1ap2an", 2.0, 102.4e6,  512,  3, true },
        {"SingleToneR1TrigD",       DSP_MODE_DIFF, true , "awg1ap2an", 0.9 ,  8e6,      0.0, 0.0, "dig1ap2an", 2.0,  51.2e6, 1024,  3, true },
        {"SingleTone0Freq90phase",  DSP_MODE_SE  , false, "awg1ap2an", 0.9 ,  0.0,   M_PI/2, 0.0, "dig1ap2an", 1.8, 102.4e6, 1024,  1, false},
        {"SingleTone0Freq225phase", DSP_MODE_SE  , false, "awg1ap2an", 0.9 ,  0.0, M_PI*5/4, 0.0, "dig1ap2an", 1.8, 102.4e6, 1024,  1, false},
    };
  
    StringS const capture("captureWaveform");
    for (auto const &test : tests) {
        PinML awgPins(test.awgpins);
        PinML digPins(test.digpins);
        PinML dspPins(awgPins + digPins);
        bool isDiff(test.dspConnectMode == DSP_MODE_DIFF);
  
        std::ostringstream stm;
        stm << test.id << ((isDiff) ? ", DIFF, " : ",   SE, ") << ((test.isTriggerStart) ? "Trig, " :  "Cpu, ")
            << std::setprecision(1) << Cosmos::VoltageValue(test.amplitude) << ", "
            << std::setprecision(1) << Cosmos::VoltageValue(test.awgVos) << ", "
            << std::setprecision(1) << Cosmos::FrequencyValue(test.tone);
        StringS const sine(stm.str().c_str());
        subTestHeader((char const *)sine, 2);
  
        if (test.isTriggerStart) {
            VERBOSE(DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
            VERBOSE(DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        }
  
        VERBOSE(DSP.DefineSineWaveform(sine, awgPins, test.amplitude, test.awgVos, test.tone, test.phase, UTL_VOID));
        VERBOSE(DSP.DefineWaveform(capture, digPins));
        VERBOSE(DSP.SetSampleRate(capture, test.digSrate));
        VERBOSE(DSP.SetPoints(capture, test.digPoints));
        VERBOSE(DSP.SetRange(capture, test.digRange));
        VERBOSE(DSP.SetUTPAveraging(capture, test.digUtp));
  
        // force 0V ac & dc to avoid hot-switching at connect
        // 1. AWG force 0V AC and DC
        VERBOSE(DSP.Stop(dspPins));
        VERBOSE(DSP.SetDUTImpedance(awgPins, DBL_MAX));
        VERBOSE(DSP.SetDUTImpedance(digPins, 50.0));
        VERBOSE(DSP.SetOffsetMode(dspPins, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetStaticDCOutput(awgPins, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 2. DIG AC setup
        VERBOSE(DSP.Select(capture, digPins));
        VERBOSE(DSP.Prepare());
        VERBOSE(TIME.WaitForAllDelays());
  
        // 3. connect
        VERBOSE(DSP.Connect(awgPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, test.dspConnectMode));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Connect(digPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, test.dspConnectMode));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 4. DIG DC setup with impedance
        VERBOSE(DSP.SetDUTImpedance(digPins, DBL_MAX));
        // 5. AWG AC and DC setup
        VERBOSE(DSP.Select(sine, awgPins));
        VERBOSE(DSP.Prepare());

        // 6. start
        double duration(test.digPoints * test.digUtp / test.digSrate * 5.0); // points*utp/srate + 500% margin
        DSP.SetTimeout(duration);
        int const numPins(digPins.GetNumPins());
        VERBOSE(DSP.Start(awgPins));
        TIME.Wait(1.0e-6);
        VERBOSE(DSP.Start(digPins));
        if (test.isTriggerStart) {
            TIME.Wait(1.0e-6);
  
            // capture at timeout no start
            VERBOSE_CHECK(checkEqual(awgPins, false, DSP.Wait(awgPins)));
            VERBOSE_CHECK(checkEqual(digPins, !isSim(), DSP.Wait(digPins)));
            FloatM2D dataM2D;
            VERBOSE(DSP.ReadWaveform(capture, digPins, dataM2D, FloatM2D(numPins, test.digPoints, UTL_FAIL_VALUE)));
            VERBOSE_CHECK(checkClose(digPins, UTL_FAIL_VALUE, dataM2D, 0.0));
  
            SYS.GenerateTrigger(pinTrigAwgStart);
            TIME.Wait(1.0e-6);
            SYS.GenerateTrigger(pinTrigDigStart);
            BREAKPOINT("AfterStart", sine, 1);
        }
  
        VERBOSE_CHECK(checkEqual(digPins, false, DSP.Wait(digPins)));
        FloatM1D dataSimM1D(test.digPoints, 0.0);
        double ampl(test.amplitude), vdc(test.awgVos);
        if (isDiff) {
            ampl *= 2.0;
            vdc *= 2.0;
        }
        dataSimM1D = MATH.SineFrequency(FloatS(test.digSrate), test.digPoints, ampl, test.tone, test.phase);
        dataSimM1D += vdc;
        //DumpCaptureM1D(__LINE__, dataSimM1D);
        FloatM2D dataM2D, dataSimM2D(numPins, test.digPoints, 0.0);
        for (int idx = 0; idx < numPins; ++idx)
            dataSimM2D.SetValue(idx, dataSimM1D);
        VERBOSE(DSP.ReadWaveform(capture, digPins, dataM2D, dataSimM2D));
        if (isEnableDig) {
            saveToFiles(test.id, numPins, dataM2D, 1.0/test.digSrate);
            if (test.tone == 0.0) // zero frequency test
                VERBOSE_CHECK(checkClose(digPins, dataSimM2D, dataM2D, getTolerance(ampl, delta)));
            else {
                // fft processing
                for (int pdx = 0; pdx < numPins; ++pdx) {
                    FloatM1D resultfft = MATH.DFTHarmonics(dataM2D[pdx], test.tone, test.digSrate, numHarms);
                    FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                    dumpFftResults(capture, digPins[pdx], resultfft, snr, minSnrM, numHarms);
                    VERBOSE_CHECK(checkClose(digPins[pdx], vdc, resultfft[2], getTolerance(vdc, delta)));
                    FloatM rmsExp(ampl);
                    VERBOSE_CHECK(checkClose(digPins[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                    VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                    for (int idx = numHarms; idx >= 2; --idx)
                        VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
                }
            }
        }
  
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        BREAKPOINT("AfterTest", sine, 1);
        VERBOSE(DSP.Stop(digPins));
  
        if (test.isPinSubset) {
            VERBOSE(DSP.SetDUTImpedance(digPins, 50.0)); // to capture different data
            ampl /= 2.0;
            vdc /= 2.0;
            for (int pdx = 0; pdx < numPins; ++pdx) {
                std::ostringstream stm;
                stm << test.id << "SubsetPin[" << pdx << "]";
                subTestHeader(stm.str(), 2);
  
                VERBOSE(DSP.Start(digPins[pdx]));
                if (test.isTriggerStart) {
                    TIME.Wait(1.0e-6);
                    SYS.GenerateTrigger(pinTrigDigStart);
                    BREAKPOINT("AfterStart", stm.str().c_str(), 1);
                }
  
                VERBOSE_CHECK(checkEqual(digPins[pdx], false, DSP.Wait(digPins[pdx])));
                dataSimM2D = dataM2D;
                dataSimM2D.SetValue(pdx, dataSimM1D / 2.0);
                dataM2D = UTL_VOID;
                VERBOSE(DSP.ReadWaveform(capture, digPins, dataM2D, dataSimM2D));
                if (isEnableDig) {
                    saveToFiles(stm.str(), numPins, dataM2D, 1.0/test.digSrate);
                    for (int idx = 0; idx < numPins; ++idx)
                        if (idx != pdx)
                            VERBOSE_CHECK(checkClosePinM(digPins[idx], dataSimM2D[idx], dataM2D[idx], 0.0)); // other pins did not start
                    // fft processing
                    FloatM1D resultfft = MATH.DFTHarmonics(dataM2D[pdx], test.tone, test.digSrate, numHarms);
                    FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                    dumpFftResults(capture, digPins[pdx], resultfft, snr, minSnrM, numHarms);
                    VERBOSE_CHECK(checkClose(digPins[pdx], vdc, resultfft[2], getTolerance(vdc, delta)));
                    FloatM rmsExp(ampl);
                    VERBOSE_CHECK(checkClose(digPins[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                    VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                    for (int idx = numHarms; idx >= 2; --idx)
                        VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
  
                    if (boolVar("ShowEventDisplay", false)) {
                        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
                        LTXC::Core::TesterBusIf().displayEvents(std::cout);
                    }
                    BREAKPOINT("AfterTest", stm.str().c_str(), 1);
                    VERBOSE(DSP.Stop(digPins[pdx]));
                }
            }
            VERBOSE(DSP.SetDUTImpedance(dspPins, DBL_MAX));
        }

        // force 0V ac & dc to avoid hot-switching at disconnect
        // 1. AWG force 0V AC, DIG stop
        VERBOSE(DSP.Stop(dspPins));
        // 2. AWG & DIG 0V DC
        VERBOSE(DSP.SetDUTImpedance(digPins, 50.0));
        VERBOSE(DSP.SetOffsetMode(dspPins, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetStaticDCOutput(awgPins, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
        // 3. disconnect
        VERBOSE(DSP.Disconnect(digPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Disconnect(awgPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
  
        VERBOSE(DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START));
        VERBOSE(DSP.DeleteWaveform(sine));
        VERBOSE(DSP.DeleteWaveform(capture));
    }
    VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigDigStart));
}

// Test MultiTone Sequence
TEST(Test_MultiToneSequence)
{
    PrintTestName();
  
    bool const isLoopback(boolVar("InternalLoopback"));
    bool const isEnableDig(boolVar("EnableDigTestings"));
  
    UnitTestSetupObjects setupObjects("SyncTableShared");
    PinM pinTrigAwgStart("trOutAwgStartShared"), pinTrigDigStart("trOutDigStartShared");
    PinM pinTrigAwgNext ("trOutAwgNextShared") , pinTrigDigNext ("trOutDigNextShared");
    VERBOSE(SYS.ConnectSyncRef(pinTrigAwgStart, "SyncRefAwgStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigAwgNext , "SyncRefAwgNextShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigDigStart, "SyncRefDigStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigDigNext , "SyncRefDigNextShared"));
    if (boolVar("ShowEventDisplay", false)) {
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }
  
    // fixed params: DutImpedance=Hi-Z, Vcm=GROUND
    struct ToneTest{
        std::string id;
        DSP_CONNECT_MODE dspConnectMode;
        unsigned numWavelets;
        StringS awgpins;
        double amplitudeStart, amplitudeStop;
        double toneStart, toneStop;
        double awgVos;
        //double awgVcm;
        StringS digpins;
        double digRange, digSrate;
        unsigned digPoints, digUtp;
        //double digVcm;
        bool isPinSubset;
    };
    typedef std::list<ToneTest> ToneTestList;
    ToneTestList tests {
    //    id                   connection   num  awgpins       asa  aso  tsa  tso  vos  digpins     drng   dsrate   pts utp subset
        {"MultiToneAmplR0p1S", DSP_MODE_SE  , 3, "awg1ap2an", 0.09, 0.1, 1e6, 1e6, 0.0, "dig1ap2an", 0.2, 102.4e6, 1024, 32, false}, // use UTP to get better SNR at 0.1V range
        {"MultiToneAmplR0p5S", DSP_MODE_SE  , 4, "awg1ap2an", 0.2 , 0.5, 1e6, 1e6, 0.0, "dig1ap2an", 1.0, 102.4e6, 1024,  8, false},
        {"MultiToneAmplR1S",   DSP_MODE_SE  , 5, "awg1ap2an", 1.0 , 0.6, 1e6, 1e6, 0.0, "dig1ap2an", 2.0, 102.4e6, 1024,  1, false},
        {"MultiToneAmplD",     DSP_MODE_DIFF, 5, "awg1ap2an", 1.0 , 0.6, 1e6, 1e6, 0.0, "dig1ap2an", 2.0, 102.4e6, 1024,  3, false},
        {"MultiToneToneS",     DSP_MODE_SE  , 5, "awg1ap2an", 1.0 , 1.0, 1e6, 5e6, 0.0, "dig1ap2an", 2.0,  51.2e6, 1024,  1, false},
        {"MultiToneToneD",     DSP_MODE_DIFF, 5, "awg1ap2an", 1.0 , 1.0, 1e6, 5e6, 0.0, "dig1ap2an", 2.0, 102.4e6,  512,  5, false},
        {"MultiToneAmplToneS", DSP_MODE_SE  , 5, "awg1ap2an", 1.0 , 0.8, 1e6, 5e6, 0.0, "dig1ap2an", 2.0, 102.4e6, 1024,  1, true },
        {"MultiToneAmplToneD", DSP_MODE_DIFF, 5, "awg1ap2an", 1.0 , 0.6, 2e6,10e6, 0.0, "dig1ap2an", 2.0, 102.4e6, 1024, 10, true },
    };
  
    StringS const sineSequence("sineSequence"), capture("captureSequence");
    typedef std::list<StringS> StringSList;
    for (auto const &test : tests) {
        PinML awgPins(test.awgpins);
        PinML digPins(test.digpins);
        PinML dspPins(awgPins + digPins);
        StringSList wfs;
        StringSList strs; // internal usage
        bool isDiff(test.dspConnectMode == DSP_MODE_DIFF);
        subTestHeader(test.id, 2);
  
        VERBOSE(DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(awgPins, DSP_TRIGGER_NEXT , "SyncRefAwgNextShared" , DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(digPins, DSP_TRIGGER_NEXT , "SyncRefDigNextShared" , DSP_TRIGGER_RISING));
  
        VERBOSE(DSP.DefineSequence(sineSequence, awgPins));
        VERBOSE(DSP.DefineSequence(capture, digPins));
        VERBOSE(DSP.SetRange(capture, test.digRange));
        VERBOSE(DSP.SetSampleRate(capture, test.digSrate));
        double amplStep((test.amplitudeStop - test.amplitudeStart) / (test.numWavelets-1));
        double toneStep((test.toneStop - test.toneStart) / (test.numWavelets-1));
        double ampl(test.amplitudeStart), tone(test.toneStart);
        for (unsigned idx(0); idx < test.numWavelets; ++idx, ampl += amplStep, tone += toneStep) {
            std::ostringstream stm;
            stm << test.id << ((isDiff) ? ", DIFF, " : ",   SE, ") << (idx + 1) << "/" << test.numWavelets << ", " << std::setprecision(1) << Cosmos::VoltageValue(ampl) << ", " << std::setprecision(1) << Cosmos::VoltageValue(test.awgVos) << ", " << std::setprecision(1) << Cosmos::FrequencyValue(tone);
            strs.push_back(stm.str().c_str());
            subTestHeader(stm.str().c_str(), 3);
            StringS sine("sine");
            sine += stm.str().c_str();
            VERBOSE(DSP.DefineSineWaveform(sine, awgPins, ampl, test.awgVos, tone, 0.0, UTL_VOID));
            VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct(sine, sine)));
            wfs.push_back(sine);
  
            StringS meas("capture");
            meas += stm.str().c_str();
            VERBOSE(DSP.DefineWaveform(meas, digPins));
            VERBOSE(DSP.SetPoints(meas, test.digPoints));
            VERBOSE(DSP.SetUTPAveraging(meas, test.digUtp));
            VERBOSE(DSP.AddWavelet(capture, DSPSequenceSetupStruct(meas, meas)));
            wfs.push_back(meas);
        }
  
        // force 0V ac & dc to avoid hot-switching at connect
        // 1. AWG force 0V AC and DC
        VERBOSE(DSP.Stop(dspPins));
        VERBOSE(DSP.SetDUTImpedance(awgPins, DBL_MAX));
        VERBOSE(DSP.SetDUTImpedance(digPins, 50.0));
        VERBOSE(DSP.SetOffsetMode(dspPins, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetStaticDCOutput(awgPins, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 2. DIG AC setup
        VERBOSE(DSP.Select(capture, digPins));
        VERBOSE(DSP.Prepare());
        VERBOSE(TIME.WaitForAllDelays());
  
        // 3. connect
        VERBOSE(DSP.Connect(awgPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, test.dspConnectMode));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Connect(digPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, test.dspConnectMode));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 4. DIG DC setup with impedance
        VERBOSE(DSP.SetDUTImpedance(digPins, DBL_MAX));
        // 5. AWG AC and DC setup
        VERBOSE(DSP.Select(sineSequence, awgPins));
        VERBOSE(DSP.Prepare());
  
        // 6. start
        double duration(test.digPoints * test.digUtp / test.digSrate * 5.0); // points*utp/srate + 500% margin
        VERBOSE(DSP.Start(dspPins));
        TIME.Wait(1.0e-6);
        bool isFirst(true);
        for (auto const &str : strs) {
            SYS.GenerateTrigger((isFirst) ? pinTrigAwgStart : pinTrigAwgNext);
            TIME.Wait(1.0e-6);
            SYS.GenerateTrigger((isFirst) ? pinTrigDigStart : pinTrigDigNext);
            TIME.Wait(duration);
  
            // incomplete capture tested in eut, no need to test in HUT
            BREAKPOINT((isFirst) ? "AfterStart" : "AfterNext", str, 1);
            isFirst = false;
        }
        VERBOSE_CHECK(checkEqual(digPins, false, DSP.Wait(digPins)));
  
        unsigned pointsCaptured(test.digPoints * test.numWavelets);
        FloatM1D dataSimM1D(pointsCaptured, 0.0);
        double amplDig(test.amplitudeStart), vdc(test.awgVos);
        if (isDiff) {
            amplDig *= 2.0;
            amplStep *= 2.0;
            vdc *= 2.0;
        }
        ampl = amplDig;
        tone = test.toneStart;
        for (unsigned wdx(1); wdx <= test.numWavelets; ++wdx, ampl += amplStep, tone += toneStep) {
            dataSimM1D.Slice((wdx-1)*test.digPoints, wdx*test.digPoints - 1) = MATH.SineFrequency(FloatM(test.digSrate), test.digPoints, ampl, tone);
            dataSimM1D += vdc;
        }
        //DumpCaptureM1D(__LINE__, dataSimM1D);
        int const numPins(digPins.GetNumPins());
        FloatM2D dataM2D, dataSimM2D(numPins, pointsCaptured, 0.0);
        for (int idx = 0; idx < numPins; ++idx)
            dataSimM2D.SetValue(idx, dataSimM1D);
        VERBOSE(DSP.ReadWaveform(capture, digPins, dataM2D, dataSimM2D));
        if (isEnableDig) {
            saveToFiles(test.id, numPins, dataM2D, 1.0/test.digSrate);
            // fft processing
            for (int pdx = 0; pdx < numPins; ++pdx) {
                ampl = amplDig;
                tone = test.toneStart;
                for (unsigned wdx(1); wdx <= test.numWavelets; ++wdx, ampl += amplStep, tone += toneStep) {
                    FloatM1D resultfft = MATH.DFTHarmonics(dataM2D[pdx].Slice((wdx-1)*test.digPoints, wdx*test.digPoints - 1), tone, test.digSrate, numHarms);
                    FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                    dumpFftResults(capture, digPins[pdx], resultfft, snr, minSnrM, numHarms);
                    VERBOSE_CHECK(checkClose(digPins[pdx], vdc, resultfft[2], getTolerance(vdc, delta)));
                    FloatM rmsExp(ampl);
                    VERBOSE_CHECK(checkClose(digPins[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                    VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                    for (int idx = numHarms; idx >= 2; --idx)
                        VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
                }
            }
        }
  
        if (boolVar("ShowChannelSetup", false)) {
            Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
            Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
        }
        BREAKPOINT("AfterTest", test.id.c_str(), 1);
        VERBOSE(DSP.Stop(dspPins));
  
        if (test.isPinSubset) {
            VERBOSE(DSP.SetDUTImpedance(digPins, 50.0)); // to capture different data
            vdc /= 2.0;
            for (int pdx = 0; pdx < numPins; ++pdx) {
                std::ostringstream stm;
                stm << test.id << "SubsetPin[" << pdx << "]";
                subTestHeader(stm.str(), 2);
  
                VERBOSE(DSP.Start(awgPins[pdx]));
                TIME.Wait(1.0e-6);
                VERBOSE(DSP.Start(digPins[pdx]));
                TIME.Wait(1.0e-6);
                bool isFirst(true);
                for (auto const &str : strs) {
                    SYS.GenerateTrigger((isFirst) ? pinTrigAwgStart : pinTrigAwgNext);
                    TIME.Wait(1.0e-6);
                    SYS.GenerateTrigger((isFirst) ? pinTrigDigStart : pinTrigDigNext);
                    TIME.Wait(duration);
                    BREAKPOINT((isFirst) ? "AfterStart" : "AfterNext", str, 1);
                    isFirst = false;
                }
  
                VERBOSE_CHECK(checkEqual(digPins[pdx], false, DSP.Wait(digPins[pdx])));
                dataSimM2D = dataM2D;
                dataSimM2D.SetValue(pdx, dataSimM1D / 2.0);
                dataM2D = UTL_VOID;
                VERBOSE(DSP.ReadWaveform(capture, digPins, dataM2D, dataSimM2D));
                if (isEnableDig) {
                    saveToFiles(stm.str(), numPins, dataM2D, 1.0/test.digSrate);
                    for (int idx = 0; idx < numPins; ++idx)
                        if (idx != pdx)
                            VERBOSE_CHECK(checkClosePinM(digPins[idx], dataSimM2D[idx], dataM2D[idx], 0.0)); // other pins did not start
                    // fft processing
                    ampl = amplDig / 2.0;
                    double amplStepSubset(amplStep / 2.0);
                    tone = test.toneStart;
                    for (unsigned wdx(1); wdx <= test.numWavelets; ++wdx, ampl += amplStepSubset, tone += toneStep) {
                        FloatM1D resultfft = MATH.DFTHarmonics(dataM2D[pdx].Slice((wdx-1)*test.digPoints, wdx*test.digPoints - 1), tone, test.digSrate, numHarms);
                        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                        dumpFftResults(capture, digPins[pdx], resultfft, snr, minSnrM, numHarms);
                        VERBOSE_CHECK(checkClose(digPins[pdx], vdc, resultfft[2], getTolerance(vdc, delta)));
                        FloatM rmsExp(ampl);
                        VERBOSE_CHECK(checkClose(digPins[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                        //VERBOSE_CHECK_CLOSE(digPins[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta));
                        VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                        for (int idx = numHarms; idx >= 2; --idx)
                            VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
                    }
                }
  
                if (boolVar("ShowChannelSetup", false)) {
                    Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
                    Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
                }
                BREAKPOINT("AfterTest", stm.str().c_str(), 1);
                VERBOSE(DSP.Stop(awgPins[pdx]));
                VERBOSE(DSP.Stop(digPins[pdx]));
            }
            VERBOSE(DSP.SetDUTImpedance(dspPins, DBL_MAX));
        }
  
        // force 0V ac & dc to avoid hot-switching at disconnect
        // 1. AWG force 0V AC, DIG stop
        VERBOSE(DSP.Stop(dspPins));
        // 2. AWG & DIG 0V DC
        VERBOSE(DSP.SetDUTImpedance(digPins, 50.0));
        VERBOSE(DSP.SetOffsetMode(dspPins, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetStaticDCOutput(awgPins, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
        // 3. disconnect
        VERBOSE(DSP.Disconnect(digPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Disconnect(awgPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
  
        VERBOSE(DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START));
        VERBOSE(DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_NEXT));
        VERBOSE(DSP.DeleteSequence(sineSequence));
        VERBOSE(DSP.DeleteSequence(capture));
        for (auto const &wf : wfs)
            VERBOSE(DSP.DeleteWaveform(wf));
    }
    VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgNext));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigDigStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigDigNext));
}

// Test Timeout
TEST(Test_Timeout)
{
    PrintTestName();
  
    bool const isLoopback(boolVar("InternalLoopback"));
    bool const isEnableDig(boolVar("EnableDigTestings"));
    UnitTestSetupObjects setupObjects("SyncTableShared");
    if (boolVar("ShowEventDisplay", false)) {
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }
    PinM pinTrigAwgStart("trOutAwgStartShared"), pinTrigDigStart("trOutDigStartShared");
    PinM pinTrigAwgNext ("trOutAwgNextShared") , pinTrigDigNext ("trOutDigNextShared");
    VERBOSE(SYS.ConnectSyncRef(pinTrigAwgStart, "SyncRefAwgStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigAwgNext , "SyncRefAwgNextShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigDigStart, "SyncRefDigStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigDigNext , "SyncRefDigNextShared"));
    VERBOSE(DSP.ConnectTrigger(awg2an, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(awg2an, DSP_TRIGGER_NEXT , "SyncRefAwgNextShared" , DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(dig2an, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(dig2an, DSP_TRIGGER_NEXT , "SyncRefDigNextShared" , DSP_TRIGGER_RISING));
  
    StringS const sine("mysine"), sineSequence("sineSequence");
    double amplitude(0.9), tone(100e3); // awg settings
    FloatM range(1.8), srate(102.4e6); // dig setting
    int const numWavelets(4), pointsSeqWf(1024);
    int const points(pointsSeqWf * numWavelets);
  
    VERBOSE(DSP.DefineSineWaveform(sine, awg1ap, amplitude, 0.0, tone, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine100khz@0.9V", awg2an, 0.9, 0.0, 100e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine200khz@0.8V", awg2an, 0.8, 0.0, 200e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine300khz@0.7V", awg2an, 0.7, 0.0, 300e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine400khz@0.6V", awg2an, 0.6, 0.0, 400e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSequence(sineSequence, awg2an));
    VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet1", "Sine100khz@0.9V")));
    VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet2", "Sine200khz@0.8V")));
    VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet3", "Sine300khz@0.7V")));
    VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet4", "Sine400khz@0.6V")));
  
    StringS const capturewf("captureWaveform"), capturesq("captureSequence");
    VERBOSE(DSP.DefineWaveform(capturewf, dig1ap));
    VERBOSE(DSP.SetSampleRate(capturewf, srate));
    VERBOSE(DSP.SetPoints(capturewf, points));
    VERBOSE(DSP.SetRange(capturewf, range));
  
    VERBOSE(DSP.DefineWaveform("sequenceWF1", dig2an));
    VERBOSE(DSP.DefineWaveform("sequenceWF2", dig2an));
    VERBOSE(DSP.DefineWaveform("sequenceWF3", dig2an));
    VERBOSE(DSP.DefineWaveform("sequenceWF4", dig2an));
    VERBOSE(DSP.SetPoints("sequenceWF1", pointsSeqWf));
    VERBOSE(DSP.SetPoints("sequenceWF2", pointsSeqWf));
    VERBOSE(DSP.SetPoints("sequenceWF3", pointsSeqWf));
    VERBOSE(DSP.SetPoints("sequenceWF4", pointsSeqWf));
    VERBOSE(DSP.DefineSequence(capturesq, dig2an));
    VERBOSE(DSP.SetRange(capturesq, range));
    VERBOSE(DSP.SetSampleRate(capturesq, srate));
    VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet1", "sequenceWF1")));
    VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet2", "sequenceWF2")));
    VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet3", "sequenceWF3")));
    VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet4", "sequenceWF4")));
  
    // force 0V ac & dc to avoid hot-switching at connect
    // 1. AWG force 0V AC and DC
    VERBOSE(DSP.Stop(dsp1ap2an));
    VERBOSE(DSP.SetDUTImpedance(awg1ap2an, DBL_MAX));
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
    VERBOSE(DSP.SetOffsetMode(dsp1ap2an, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
    VERBOSE(TIME.WaitForAllDelays());
  
    // 2. DIG AC setup
    VERBOSE(DSP.Select(capturewf, dig1ap));
    VERBOSE(DSP.Select(capturesq, dig2an));
    VERBOSE(DSP.Prepare());
    VERBOSE(TIME.WaitForAllDelays());
  
    // 3. connect
    VERBOSE(DSP.Connect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Connect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(TIME.WaitForAllDelays());
  
    // 4. DIG DC setup with impedance
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, DBL_MAX));
    // 5. AWG AC and DC setup
    VERBOSE(DSP.Select(sine, awg1ap));
    VERBOSE(DSP.Select(sineSequence, awg2an));
    VERBOSE(DSP.Prepare());
    if (boolVar("ShowChannelSetup", false)) {
        Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
        Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
    }
  
    // Channel 1 = single tone waveform with no trigger connected
    // Channel 2 = sequence with 4 wavelets, start/next triggers connected
    // On ch1, right after DSP.Start, DSP.Wait = false (no timeout)
    // On ch2, DSP.Wait = true (timeout) after DSP.Start, trigger 1, trigger 2, and trigger 3 (while waiting for triggers)
    //         After last trigger, DSP.Wait = false (no timeout) because sequence has completed
    VERBOSE(DSP.SetTimeout(10e-3)); // set timeout to 10 ms
    // 6. start
    VERBOSE(DSP.Start(dsp1ap2an));
    subTestHeader("DSP.Start both channels: ch1 waveform timeout=false, ch2 sequence timeout=true", 2);
    VERBOSE_CHECK(checkEqual(dig1ap, false, DSP.Wait(dig1ap)));
    VERBOSE_CHECK(checkEqual(dig2an, !isSim(), DSP.Wait(dig2an)));
    FloatM1D dataM1D, dataSimSeqM1D(points, DSP.GetInvalidMeasureValue(dig2an));
    VERBOSE(DSP.ReadWaveform(capturesq, dig2an, dataM1D, dataSimSeqM1D));
    if (isEnableDig) VERBOSE_CHECK(checkClosePinM(dig2an, dataSimSeqM1D, dataM1D, delta));
  
    VERBOSE(SYS.GenerateTrigger(pinTrigAwgStart));
    VERBOSE(SYS.GenerateTrigger(pinTrigDigStart));
    BREAKPOINT("AfterStart", "[0] AWG scope: Sinewave, Amplitude 0.9V, Vdc 0V, Tone 100kHz", 1);
    TIME.Wait(1.0e-3); // points/max(srate)= ~10us + margin
    subTestHeader("Send Start trigger: ch2 sequence timeout=true, not enough next triggers", 2);
    VERBOSE_CHECK(checkEqual(dig2an, !isSim(), DSP.Wait(dig2an)));
    dataSimSeqM1D.Slice(0, pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, amplitude, 100e3);
    VERBOSE(DSP.ReadWaveform(capturesq, dig2an, dataM1D, dataSimSeqM1D));
    if (isEnableDig) {
        VERBOSE_CHECK(checkClosePinM(dig2an, UTL_FAIL_VALUE, dataM1D.Slice(pointsSeqWf, points - 1), delta));
        {
            FloatM1D resultfft = MATH.DFTHarmonics(dataM1D.Slice(0, pointsSeqWf - 1),  100e3, srate, numHarms);
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            dumpFftResults(capturesq, dig2an, resultfft, snr, minSnrM, numHarms);
            VERBOSE_CHECK(checkClose(dig2an, 0.0, resultfft[2], getTolerance(0.0, delta)));
            FloatM rmsExp(amplitude);
            VERBOSE_CHECK(checkClose(dig2an, rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
            VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
            for (int idx = numHarms; idx >= 2; --idx)
                VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
        }
    }
  
    SYS.GenerateTrigger(pinTrigAwgNext);
    SYS.GenerateTrigger(pinTrigDigNext);
    BREAKPOINT("AfterNext", "[1] AWG scope: Sinewave, Amplitude 0.8V, Vdc 0V, Tone 200kHz", 1);
    dataSimSeqM1D.Slice(pointsSeqWf, pointsSeqWf*2 - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.8, 200e3);
    VERBOSE(DSP.ReadWaveform(capturesq, dig2an, dataM1D, dataSimSeqM1D));
    if (isEnableDig) {
        VERBOSE_CHECK(checkClosePinM(dig2an, UTL_FAIL_VALUE, dataM1D.Slice(pointsSeqWf*2, points - 1), delta));
        {
            FloatM1D resultfft = MATH.DFTHarmonics(dataM1D.Slice(pointsSeqWf, pointsSeqWf*2 - 1),  200e3, srate, numHarms);
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            dumpFftResults(capturesq, dig2an, resultfft, snr, minSnrM, numHarms);
            VERBOSE_CHECK(checkClose(dig2an, 0.0, resultfft[2], getTolerance(0.0, delta)));
            FloatM rmsExp(0.8);
            VERBOSE_CHECK(checkClose(dig2an, rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
            VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
            for (int idx = numHarms; idx >= 2; --idx)
                VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
        }
    }
    TIME.Wait(1.0e-3); // points/max(srate)= ~10us + margin
    SYS.GenerateTrigger(pinTrigAwgNext);
    SYS.GenerateTrigger(pinTrigDigNext);
    BREAKPOINT("AfterNext", "[2] AWG scope: Sinewave, Amplitude 0.7V, Vdc 0V, Tone 300kHz", 1);
    TIME.Wait(1.0e-3); // points/max(srate)= ~10us + margin
    SYS.GenerateTrigger(pinTrigAwgNext);
    SYS.GenerateTrigger(pinTrigDigNext);
    BREAKPOINT("AfterNext", "[3] AWG scope: Sinewave, Amplitude 0.6V, Vdc 0V, Tone 400kHz", 1);
  
    subTestHeader("All triggers sent: ch1 and ch2 timeout=false, capture has completed", 2);
    VERBOSE_CHECK(checkEqual(dsp1ap2an, false, DSP.Wait(dsp1ap2an)));
    VERBOSE(DSP.Stop(dig1ap2an));
    FloatM1D dataSimWavM1D(MATH.SineFrequency(srate, points, amplitude, tone));
    VERBOSE(DSP.ReadWaveform(capturewf, dig1ap, dataM1D, dataSimWavM1D));
    double ampl(amplitude);
    if (isEnableDig) {
        saveToFiles("TimeoutSingleTone", 1, dataM1D, 1.0/srate);
        // fft processing
        {
            FloatM1D resultfft = MATH.DFTHarmonics(dataM1D, tone, srate, numHarms);
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            dumpFftResults(capturewf, dig1ap, resultfft, snr, minSnrM, numHarms);
            VERBOSE_CHECK(checkClose(dig1ap, 0.0, resultfft[2], getTolerance(0.0, delta)));
            FloatM rmsExp(amplitude);
            VERBOSE_CHECK(checkClose(dig1ap, amplitude, resultfft[0], getTolerance(rmsExp, delta)));
            VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
            for (int idx = numHarms; idx >= 2; --idx)
                VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
        }
  
        for (int wdx(1); wdx <= numWavelets; ++wdx, ampl -= 0.1)
            dataSimSeqM1D.Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, ampl, wdx * 100e3);
        VERBOSE(DSP.ReadWaveform(capturesq, dig2an, dataM1D, dataSimSeqM1D));
        saveToFiles("TimeoutMultiTone", 1, dataM1D, 1.0/srate);
        ampl = amplitude;
        for (int wdx(1); wdx < numWavelets; ++wdx, ampl -= 0.1) {
            FloatM1D resultfft = MATH.DFTHarmonics(dataM1D.Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1),  wdx * 100e3, srate, numHarms);
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            dumpFftResults(capturesq, dig2an, resultfft, snr, minSnrM, numHarms);
            VERBOSE_CHECK(checkClose(dig2an, 0.0, resultfft[2], getTolerance(0.0, delta)));
            FloatM rmsExp(ampl);
            VERBOSE_CHECK(checkClose(dig2an, rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
            VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
            for (int idx = numHarms; idx >= 2; --idx)
                VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
        }
    }
    VERBOSE(DSP.Stop(dsp1ap2an));
  
    subTestHeader("Testing timeout=0 with impedance=50", 2);
    VERBOSE(DSP.SetTimeout(0.0));
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
    VERBOSE(DSP.Start(dsp1ap2an));
    VERBOSE(SYS.GenerateTrigger(pinTrigAwgStart));
    VERBOSE(SYS.GenerateTrigger(pinTrigDigStart));
    BREAKPOINT("AfterStart", "[4] AWG scope: Sinewave, Amplitude 0.9V, Vdc 0V, Tone 100kHz", 1);
    TIME.Wait(1.0e-3); // points/max(srate)= ~10us + margin
    SYS.GenerateTrigger(pinTrigAwgNext);
    SYS.GenerateTrigger(pinTrigDigNext);
    BREAKPOINT("AfterNext", "[5] AWG scope: Sinewave, Amplitude 0.8V, Vdc 0V, Tone 200kHz", 1);
    TIME.Wait(1.0e-3); // points/max(srate)= ~10us + margin
    SYS.GenerateTrigger(pinTrigAwgNext);
    SYS.GenerateTrigger(pinTrigDigNext);
    BREAKPOINT("AfterNext", "[6] AWG scope: Sinewave, Amplitude 0.7V, Vdc 0V, Tone 300kHz", 1);
    TIME.Wait(1.0e-3); // points/max(srate)= ~10us + margin
    SYS.GenerateTrigger(pinTrigAwgNext);
    SYS.GenerateTrigger(pinTrigDigNext);
    BREAKPOINT("AfterNext", "[7] AWG scope: Sinewave, Amplitude 0.6V, Vdc 0V, Tone 400kHz", 1);
  
    VERBOSE_CHECK(checkEqual(dsp1ap2an, false, DSP.Wait(dsp1ap2an)));
    FloatM1D dataSimWavM1DHalf(dataSimWavM1D / 2.0);
    dataM1D = UTL_VOID;
    VERBOSE(DSP.ReadWaveform(capturewf, dig1ap, dataM1D, dataSimWavM1DHalf));
    if (isEnableDig) {
        saveToFiles("TimeoutSingleTone", 1, dataM1D, 1.0/srate);
        // fft processing
        ampl = amplitude / 2.0;
        {
            FloatM1D resultfft = MATH.DFTHarmonics(dataM1D, tone, srate, numHarms);
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            dumpFftResults(capturewf, dig1ap, resultfft, snr, minSnrM, numHarms);
            VERBOSE_CHECK(checkClose(dig1ap, 0.0, resultfft[2], getTolerance(0.0, delta)));
            FloatM rmsExp(ampl);
            VERBOSE_CHECK(checkClose(dig1ap, ampl, resultfft[0], getTolerance(rmsExp, delta)));
            VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
            for (int idx = numHarms; idx >= 2; --idx)
                VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
        }
  
        for (int wdx(1); wdx <= numWavelets; ++wdx, ampl -= 0.05)
            dataSimSeqM1D.Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, ampl, wdx * 100e3);
        VERBOSE(DSP.ReadWaveform(capturesq, dig2an, dataM1D, dataSimSeqM1D));
        saveToFiles("TimeoutMultiTone", 1, dataM1D, 1.0/srate);
        ampl = amplitude / 2.0;
        for (int wdx(1); wdx < numWavelets; ++wdx, ampl -= 0.05) {
            FloatM1D resultfft = MATH.DFTHarmonics(dataM1D.Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1),  wdx * 100e3, srate, numHarms);
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            dumpFftResults(capturesq, dig2an, resultfft, snr, minSnrM, numHarms);
            VERBOSE_CHECK(checkClose(dig2an, 0.0, resultfft[2], getTolerance(0.0, delta)));
            FloatM rmsExp(ampl);
            VERBOSE_CHECK(checkClose(dig2an, rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
            VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
            for (int idx = numHarms; idx >= 2; --idx)
                VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
        }
    }
    BREAKPOINT("AfterTest", "[8] AWG scope: Sinewave, Amplitude 0.6V, Vdc 0V, Tone 400kHz", 1);
  
    // force 0V ac & dc to avoid hot-switching at disconnect
    // 1. AWG force 0V AC, DIG stop
    VERBOSE(DSP.Stop(dsp1ap2an));
    // 2. AWG & DIG 0V DC
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
    VERBOSE(DSP.SetOffsetMode(dsp1ap2an, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
    VERBOSE(TIME.WaitForAllDelays());
    // 3. disconnect
    VERBOSE(DSP.Disconnect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Disconnect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());
  
    VERBOSE(DSP.DisconnectTrigger(dsp2an, DSP_TRIGGER_START));
    VERBOSE(DSP.DisconnectTrigger(dsp2an, DSP_TRIGGER_NEXT));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgNext));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigDigStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigDigNext));
    VERBOSE(DSP.DeleteSequence(sineSequence));
    VERBOSE(DSP.DeleteWaveform(sine));
    VERBOSE(DSP.DeleteWaveform("Sine100khz@0.9V"));
    VERBOSE(DSP.DeleteWaveform("Sine200khz@0.8V"));
    VERBOSE(DSP.DeleteWaveform("Sine300khz@0.7V"));
    VERBOSE(DSP.DeleteWaveform("Sine400khz@0.6V"));
    VERBOSE(DSP.DeleteSequence(capturesq));
    VERBOSE(DSP.DeleteWaveform(capturewf));
    VERBOSE(DSP.DeleteWaveform("sequenceWF1"));
    VERBOSE(DSP.DeleteWaveform("sequenceWF2"));
    VERBOSE(DSP.DeleteWaveform("sequenceWF3"));
    VERBOSE(DSP.DeleteWaveform("sequenceWF4"));
}

// Test Triggers
TEST(Test_Triggers)
{
    PrintTestName();
  
    using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for EVMAP register
    enum { EVMAP_PTR_AWG1_START, EVMAP_PTR_AWG1_NEXT, EVMAP_PTR_AWG2_START, EVMAP_PTR_AWG2_NEXT,
           EVMAP_PTR_DIG1_START, EVMAP_PTR_DIG1_NEXT, EVMAP_PTR_DIG2_START, EVMAP_PTR_DIG2_NEXT };
    bool const isLoopback(boolVar("InternalLoopback"));
    bool const isEnableDig(boolVar("EnableDigTestings"));
  
    subTestHeader("start trigger shared all pins", 2);
    // SyncTableSharedAllPins trigger lines:
    //  SYSTRIGOUT_1 >--bckpln--> awg[1-8] START
    //               >--bckpln--> dig[1-8] START
    {
        UnitTestSetupObjects setupObjectsSharedAllPins("SyncTableSharedAllPins");
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        PinM pinTrigStart("trOutAwgStartShared");
        IntM1D mySyncLine(pinsAll.GetNumPins(), -1);
        UTL_GetSyncRefDestinationLine("SyncRefAwgStartShared", pinsAll, mySyncLine);
        VERBOSE(SYS.ConnectSyncRef(pinTrigStart, "SyncRefAwgStartShared"));
        // only awg2
        VERBOSE(DSP.ConnectTrigger(awg2an, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        CHECK_REGISTER(pinsAll, EVMAP, EVMAP_OUT, EVMAP_OUT_OFFSET, 0x0);
        regWrite(awg2bp, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG2_START);
        CHECK_REGISTER(awg2bp, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, (unsigned)mySyncLine[0][ActiveSites.Begin().GetValue()]);
        // all pins
        VERBOSE(DSP.ConnectTrigger(pinsAll, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        CHECK_REGISTER(pinsAll, EVMAP, EVMAP_OUT, EVMAP_OUT_OFFSET, 0x0);
        for (int idx(EVMAP_PTR_AWG1_START); idx <= EVMAP_PTR_DIG2_NEXT; idx+=2) { // only start triggers
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, idx);
            CHECK_REGISTER(pinsAll, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLine);
        }
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_START));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigStart));
    }
    subTestHeader("next trigger shared all pins", 2);
    // SyncTableSharedAllPins trigger lines:
    //  SYSTRIGOUT_1 >--bckpln--> awg[1-8] NEXT
    //               >--bckpln--> dig[1-8] NEXT
    {
        UnitTestSetupObjects setupObjectsSharedAllPins("SyncTableSharedAllPins");
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        PinM pinTrigNext("trOutAwgNextShared");
        IntM1D mySyncLineNext(pinsAll.GetNumPins(), -1);
        UTL_GetSyncRefDestinationLine("SyncRefAwgNextShared", pinsAll, mySyncLineNext);
        VERBOSE(SYS.ConnectSyncRef(pinTrigNext, "SyncRefAwgNextShared"));
        // only awg1
        VERBOSE(DSP.ConnectTrigger(awg1ap, DSP_TRIGGER_NEXT, "SyncRefAwgNextShared", DSP_TRIGGER_RISING));
        CHECK_REGISTER(pinsAll, EVMAP, EVMAP_OUT, EVMAP_OUT_OFFSET, 0x0);
        regWrite(awg1ap, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG1_NEXT);
        CHECK_REGISTER(awg1ap, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, (unsigned)mySyncLineNext[0][ActiveSites.Begin().GetValue()]);
        // all pins
        VERBOSE(DSP.ConnectTrigger(pinsAll, DSP_TRIGGER_NEXT, "SyncRefAwgNextShared", DSP_TRIGGER_RISING));
        CHECK_REGISTER(pinsAll, EVMAP, EVMAP_OUT, EVMAP_OUT_OFFSET, 0x0);
        for (int idx(EVMAP_PTR_AWG1_NEXT); idx <= EVMAP_PTR_DIG2_NEXT; idx+=2) {
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, idx);
            CHECK_REGISTER(pinsAll, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, mySyncLineNext);
        }
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigNext));
    }
    subTestHeader("triggers shared", 2);
    // SyncTableSharedAllPins trigger lines:
    //  SYSTRIGOUT_1 >--bckpln--> awg[1-8] START
    //  SYSTRIGOUT_2 >--bckpln--> awg[1-8] NEXT
    //  SYSTRIGOUT_3 >--bckpln--> dig[1-8] START
    //  SYSTRIGOUT_4 >--bckpln--> dig[1-8] NEXT
    {
        UnitTestSetupObjects setupObjectsShared("SyncTableShared");
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        PinM pinTrigAwgStart("trOutAwgStartShared"), pinTrigDigStart("trOutDigStartShared");
        PinM pinTrigAwgNext ("trOutAwgNextShared") , pinTrigDigNext ("trOutDigNextShared");
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwgStart, "SyncRefAwgStartShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwgNext , "SyncRefAwgNextShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDigStart, "SyncRefDigStartShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDigNext , "SyncRefDigNextShared"));
        VERBOSE(DSP.ConnectTrigger(allAwgPins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(allAwgPins, DSP_TRIGGER_NEXT , "SyncRefAwgNextShared" , DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(allDigPins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(allDigPins, DSP_TRIGGER_NEXT , "SyncRefDigNextShared" , DSP_TRIGGER_RISING));
        // all pins
        IntM1D syncLineAwgStart(allAwgPins.GetNumPins(), -1), syncLineAwgNext(allAwgPins.GetNumPins(), -1);
        IntM1D syncLineDigStart(allDigPins.GetNumPins(), -1), syncLineDigNext(allDigPins.GetNumPins(), -1);
        UTL_GetSyncRefDestinationLine("SyncRefAwgStartShared", allAwgPins, syncLineAwgStart);
        UTL_GetSyncRefDestinationLine("SyncRefAwgNextShared" , allAwgPins, syncLineAwgNext);
        UTL_GetSyncRefDestinationLine("SyncRefDigStartShared", allDigPins, syncLineDigStart);
        UTL_GetSyncRefDestinationLine("SyncRefDigNextShared" , allDigPins, syncLineDigNext);
        CHECK_REGISTER(pinsAll, EVMAP, EVMAP_OUT, EVMAP_OUT_OFFSET, 0x0);
        if (!isSim()) { // warning: no EVMAP register sim emulating hydrant, thus sim will store last seg write only, skip all others
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG1_START);
            CHECK_REGISTER(allAwgPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwgStart);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG1_NEXT);
            CHECK_REGISTER(allAwgPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwgNext);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG2_START);
            CHECK_REGISTER(allAwgPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwgStart);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG2_NEXT);
            CHECK_REGISTER(allAwgPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwgNext);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG1_START);
            CHECK_REGISTER(allDigPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDigStart);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG1_NEXT);
            CHECK_REGISTER(allDigPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDigNext);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG2_START);
            CHECK_REGISTER(allDigPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDigStart);
        }
        regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG2_NEXT);
        CHECK_REGISTER(allDigPins, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDigNext);
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_START));
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgStart));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgNext));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDigStart));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDigNext));
    }
  
    subTestHeader("triggers per pin", 2);
    // SyncTablePerPin trigger lines:
    //  SYSTRIGOUT_5  >--bckpln--> awg[1,3,5,7] START
    //  SYSTRIGOUT_6  >--bckpln--> awg[1,3,5,7] NEXT
    //  SYSTRIGOUT_7  >--bckpln--> awg[2,4,6,8] START
    //  SYSTRIGOUT_8  >--bckpln--> awg[2,4,6,8] NEXT
    //  SYSTRIGOUT_9  >--bckpln--> dig[1,3,5,7] START
    //  SYSTRIGOUT_10 >--bckpln--> dig[1,3,5,7] NEXT
    //  SYSTRIGOUT_11 >--bckpln--> dig[2,4,6,8] START
    //  SYSTRIGOUT_12 >--bckpln--> dig[2,4,6,8] NEXT
    {
        UnitTestSetupObjects setupObjectsPerPin("SyncTablePerPin");
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        PinM pinTrigAwg1Start("trOutAwg1Start"), pinTrigDig1Start("trOutDig1Start");
        PinM pinTrigAwg1Next ("trOutAwg1Next") , pinTrigDig1Next ("trOutDig1Next");
        PinM pinTrigAwg2Start("trOutAwg2Start"), pinTrigDig2Start("trOutDig2Start");
        PinM pinTrigAwg2Next ("trOutAwg2Next") , pinTrigDig2Next ("trOutDig2Next");
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwg1Start, "SyncRefAwg1StartPerPin"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwg1Next , "SyncRefAwg1NextPerPin"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwg2Start, "SyncRefAwg2StartPerPin"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwg2Next , "SyncRefAwg2NextPerPin"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDig1Start, "SyncRefDig1StartPerPin"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDig1Next , "SyncRefDig1NextPerPin"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDig2Start, "SyncRefDig2StartPerPin"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDig2Next , "SyncRefDig2NextPerPin"));
        VERBOSE(DSP.ConnectTrigger(awg1, DSP_TRIGGER_START, "SyncRefAwg1StartPerPin", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(awg1, DSP_TRIGGER_NEXT , "SyncRefAwg1NextPerPin" , DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(awg2, DSP_TRIGGER_START, "SyncRefAwg2StartPerPin", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(awg2, DSP_TRIGGER_NEXT , "SyncRefAwg2NextPerPin" , DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(dig1, DSP_TRIGGER_START, "SyncRefDig1StartPerPin", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(dig1, DSP_TRIGGER_NEXT , "SyncRefDig1NextPerPin" , DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(dig2, DSP_TRIGGER_START, "SyncRefDig2StartPerPin", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(dig2, DSP_TRIGGER_NEXT , "SyncRefDig2NextPerPin" , DSP_TRIGGER_RISING));
        // all pins
        IntM1D syncLineAwg1Start(awg1.GetNumPins(), -1), syncLineAwg1Next(awg1.GetNumPins(), -1);
        IntM1D syncLineAwg2Start(awg2.GetNumPins(), -1), syncLineAwg2Next(awg2.GetNumPins(), -1);
        IntM1D syncLineDig1Start(dig1.GetNumPins(), -1), syncLineDig1Next(dig1.GetNumPins(), -1);
        IntM1D syncLineDig2Start(dig2.GetNumPins(), -1), syncLineDig2Next(dig2.GetNumPins(), -1);
        UTL_GetSyncRefDestinationLine("SyncRefAwg1StartPerPin", awg1, syncLineAwg1Start);
        UTL_GetSyncRefDestinationLine("SyncRefAwg1NextPerPin" , awg1, syncLineAwg1Next);
        UTL_GetSyncRefDestinationLine("SyncRefAwg2StartPerPin", awg2, syncLineAwg2Start);
        UTL_GetSyncRefDestinationLine("SyncRefAwg2NextPerPin" , awg2, syncLineAwg2Next);
        UTL_GetSyncRefDestinationLine("SyncRefDig1StartPerPin", dig1, syncLineDig1Start);
        UTL_GetSyncRefDestinationLine("SyncRefDig1NextPerPin" , dig1, syncLineDig1Next);
        UTL_GetSyncRefDestinationLine("SyncRefDig2StartPerPin", dig2, syncLineDig2Start);
        UTL_GetSyncRefDestinationLine("SyncRefDig2NextPerPin" , dig2, syncLineDig2Next);
        CHECK_REGISTER(pinsAll, EVMAP, EVMAP_OUT, EVMAP_OUT_OFFSET, 0x0);
        if (!isSim()) { // warning: no EVMAP register sim emulating hydrant, thus sim will store last seg write only, skip all others
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG1_START);
            CHECK_REGISTER(awg1, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwg1Start);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG1_NEXT);
            CHECK_REGISTER(awg1, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwg1Next);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG2_START);
            CHECK_REGISTER(awg2, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwg2Start);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_AWG2_NEXT);
            CHECK_REGISTER(awg2, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineAwg2Next);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG1_START);
            CHECK_REGISTER(dig1, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDig1Start);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG1_NEXT);
            CHECK_REGISTER(dig1, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDig1Next);
            regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG2_START);
            CHECK_REGISTER(dig2, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDig2Start);
        }
        regWrite(pinsAll, EVMAP, EVMAP_PTR_WE, EVMAP_PTR, EVMAP_PTR_OFFSET, EVMAP_PTR_DIG2_NEXT);
        CHECK_REGISTER(dig2, EVMAP, EVMAP_EV, EVMAP_EV_OFFSET, syncLineDig2Next);
  
        StringS const sine("Sine100khz@0.4V"), sineSequence("sineSequence");
        double amplitude(0.9), tone(100e3); // awg settings
        FloatM range(1.8), srate(102.4e6); // dig setting
        int const numWavelets(4), pointsSeqWf(1024);
        int const points(pointsSeqWf * numWavelets);
        VERBOSE(DSP.DefineSineWaveform(sine, allAwgPins, amplitude, 0.0, tone, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSineWaveform("Sine200khz@0.3V", allAwgPins, 0.8, 0.0, 200e3, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSineWaveform("Sine300khz@0.2V", allAwgPins, 0.7, 0.0, 300e3, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSineWaveform("Sine400khz@0.1V", allAwgPins, 0.6, 0.0, 400e3, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSequence(sineSequence, allAwgPins));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet1", sine)));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet2", "Sine200khz@0.3V")));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet3", "Sine300khz@0.2V")));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet4", "Sine400khz@0.1V")));
  
        StringS const capturesq("captureSequence");
        VERBOSE(DSP.DefineWaveform("sequenceWF", allDigPins));
        VERBOSE(DSP.SetPoints("sequenceWF", pointsSeqWf));
        VERBOSE(DSP.DefineSequence(capturesq, allDigPins));
        VERBOSE(DSP.SetRange(capturesq, range));
        VERBOSE(DSP.SetSampleRate(capturesq, srate));
        VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet1", "sequenceWF")));
        VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet2", "sequenceWF")));
        VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet3", "sequenceWF")));
        VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet4", "sequenceWF")));
  
        // force 0V ac & dc to avoid hot-switching at connect
        // 1. AWG force 0V AC and DC
        VERBOSE(DSP.Stop(pinsAll));
        VERBOSE(DSP.SetDUTImpedance(awg1ap2an, DBL_MAX));
        VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
        VERBOSE(DSP.SetOffsetMode(pinsAll, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetStaticDCOutput(allAwgPins, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 2. DIG AC setup
        VERBOSE(DSP.Select(capturesq, allDigPins));
        VERBOSE(DSP.Prepare());
        VERBOSE(TIME.WaitForAllDelays());
  
        // 3. connect
        VERBOSE(DSP.Connect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Connect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 4. DIG DC setup with impedance
        VERBOSE(DSP.SetDUTImpedance(dig1ap2an, DBL_MAX));
        // 5. AWG AC and DC setup
        VERBOSE(DSP.Select(sineSequence, allAwgPins));
        VERBOSE(DSP.Prepare());
        if (boolVar("ShowChannelSetup", false)) {
            Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
            Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
        }
  
        // 6. start
        VERBOSE(DSP.Start(pinsAll));
        VERBOSE(DSP.SetTimeout(2e-3));
        VERBOSE_CHECK(checkEqual(allDigPins, !isSim(), DSP.Wait(allDigPins)));
        BREAKPOINT("BeforeStart", "AWG scope: no signal Vdc 0V", 1);
  
        VERBOSE(SYS.GenerateTrigger(pinTrigAwg1Start));
        BREAKPOINT("AfterStart", "AWG1 scope: Sinewave, Amplitude 0.9V, Vdc 0V, Tone 100kHz\nDIG no trigger", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigDig1Start));
        VERBOSE(SYS.GenerateTrigger(pinTrigAwg2Start));
        BREAKPOINT("AfterStart", "AWG2 scope: Sinewave, Amplitude 0.9V, Vdc 0V, Tone 100kHz\nDIG1 Start", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigDig2Start));
        TIME.Wait(1.0e-3);
  
        SYS.GenerateTrigger(pinTrigAwg2Next);
        BREAKPOINT("AfterNext", "AWG2 scope: Sinewave, Amplitude 0.8V, Vdc 0V, Tone 200kHz\n DIG2 Start", 1);
        SYS.GenerateTrigger(pinTrigDig2Next);
        SYS.GenerateTrigger(pinTrigAwg1Next);
        BREAKPOINT("AfterNext", "AWG1 scope: Sinewave, Amplitude 0.8V, Vdc 0V, Tone 200kHz\n DIG2 Next 1/3", 1);
        SYS.GenerateTrigger(pinTrigDig1Next);
        TIME.Wait(1.0e-3);
        PinML pinTrigAwgNext(pinTrigAwg1Next + pinTrigAwg2Next);
        PinML pinTrigDigNext(pinTrigDig1Next + pinTrigDig2Next);
        SYS.GenerateTrigger(pinTrigAwgNext);
        BREAKPOINT("AfterNext", "AWG scope: Sinewave, Amplitude 0.7V, Vdc 0V, Tone 300kHz\n DIG1 Next 1/3", 1);
        SYS.GenerateTrigger(pinTrigDigNext);
        TIME.Wait(1.0e-3);
        VERBOSE_CHECK(checkEqual(allDigPins, !isSim(), DSP.Wait(allDigPins)));
        SYS.GenerateTrigger(pinTrigAwgNext);
        BREAKPOINT("AfterNext", "AWG scope: Sinewave, Amplitude 0.6V, Vdc 0V, Tone 400kHz\n DIG1&2 Next 2/3", 1);
        SYS.GenerateTrigger(pinTrigDig1Next);
        VERBOSE_CHECK(checkEqual(dig1, false   , DSP.Wait(dig1)));
        VERBOSE_CHECK(checkEqual(dig2, !isSim(), DSP.Wait(dig2)));
        BREAKPOINT("AfterNext", "AWG scope: Sinewave, Amplitude 0.6V, Vdc 0V, Tone 400kHz\n DIG1 Next 3/3", 1);
        SYS.GenerateTrigger(pinTrigDig2Next);
  
        VERBOSE_CHECK(checkEqual(allDigPins, false, DSP.Wait(allDigPins)));
        FloatM1D dataSimM1D(points, 0.0);
        double ampl(amplitude);
        for (int wdx(1); wdx <= numWavelets; ++wdx, ampl -= 0.1)
            dataSimM1D.Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, ampl, wdx * 100e3);
        int const numPins(allDigPins.GetNumPins());
        FloatM2D dataM2D, dataSimM2D(numPins, points, 0.0);
        for (int idx = 0; idx < numPins; ++idx)
            dataSimM2D.SetValue(idx, dataSimM1D);
        VERBOSE(DSP.ReadWaveform(capturesq, allDigPins, dataM2D, dataSimM2D));
        if (isEnableDig) {
            saveToFiles("TriggerMultiTone", numPins, dataM2D, 1.0/srate);
            // fft processing
            for (int pdx = 0; pdx < numPins; ++pdx) {
                ampl = amplitude;
                for (int wdx(1); wdx < numWavelets; ++wdx, ampl -= 0.1) {
                    FloatM1D resultfft = MATH.DFTHarmonics(dataM2D[pdx].Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1),  wdx * 100e3, srate, numHarms);
                    FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                    dumpFftResults(capturesq, allDigPins[pdx], resultfft, snr, minSnrM, numHarms);
                    VERBOSE_CHECK(checkClose(allDigPins[pdx], 0.0, resultfft[2], getTolerance(0.0, delta)));
                    FloatM rmsExp(ampl);
                    VERBOSE_CHECK(checkClose(allDigPins[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                    VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                    for (int idx = numHarms; idx >= 2; --idx)
                        VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
                }
            }
        }
        BREAKPOINT("AfterTest", "AWG scope: Sinewave, Amplitude 0.6V, Vdc 0V, Tone 400kHz\n DIG2 Next 3/3", 1);
  
        // force 0V ac & dc to avoid hot-switching at disconnect
        // 1. AWG force 0V AC, DIG stop
        VERBOSE(DSP.Stop(pinsAll));
        // 2. AWG & DIG 0V DC
        VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
        VERBOSE(DSP.SetOffsetMode(pinsAll, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
        VERBOSE(TIME.WaitForAllDelays());
        // 3. disconnect
        VERBOSE(DSP.Disconnect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Disconnect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
        VERBOSE(TIME.WaitForAllDelays());
  
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_START));
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwg1Start));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwg1Next));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwg2Start));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwg2Next));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDig1Start));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDig1Next));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDig2Start));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDig2Next));
        VERBOSE(DSP.DeleteAllSequences());
        VERBOSE(DSP.DeleteAllWaveforms());
    }
}

// Test Trigger Delay
TEST(Test_TriggerDelay)
{
    PrintTestName();

    bool const isLoopback(boolVar("InternalLoopback"));
    bool const isEnableDig(boolVar("EnableDigTestings"));
    double const triggerDuration(2.0e-3); // 2 ms between sending triggers

    UnitTestSetupObjects setupObjects("SyncTableSharedAllPins");
    PinM pinTrigStart("trOutAwgStartShared"), pinTrigNext ("trOutAwgNextShared");
    VERBOSE(SYS.ConnectSyncRef(pinTrigStart, "SyncRefAwgStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigNext , "SyncRefAwgNextShared"));
    VERBOSE(DSP.ConnectTrigger(awg1ap2an, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(awg1ap2an, DSP_TRIGGER_NEXT , "SyncRefAwgNextShared" , DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(dig1ap2an, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(dig1ap2an, DSP_TRIGGER_NEXT , "SyncRefAwgNextShared" , DSP_TRIGGER_RISING));
    if (boolVar("ShowEventDisplay", false)) {
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    StringS const awgSequence("awgSequence"), digSequence("digSequence");
    VERBOSE(DSP.DefineSequence(awgSequence, awg1ap2an));
    VERBOSE(DSP.DefineSineWaveform("Sine100khz@0.9V", awg1ap2an, 0.9, 0.0, 100e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine200khz@0.8V", awg1ap2an, 0.8, 0.0, 200e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine300khz@0.7V", awg1ap2an, 0.7, 0.0, 300e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine400khz@0.6V", awg1ap2an, 0.6, 0.0, 400e3, 0.0, UTL_VOID));
    VERBOSE(DSP.AddWavelet(awgSequence, DSPSequenceSetupStruct("awgWavelet1", "Sine100khz@0.9V")));
    VERBOSE(DSP.AddWavelet(awgSequence, DSPSequenceSetupStruct("awgWavelet2", "Sine200khz@0.8V")));
    VERBOSE(DSP.AddWavelet(awgSequence, DSPSequenceSetupStruct("awgWavelet3", "Sine300khz@0.7V")));
    VERBOSE(DSP.AddWavelet(awgSequence, DSPSequenceSetupStruct("awgWavelet4", "Sine400khz@0.6V")));

    int const numPins = dig1ap2an.GetNumPins();
    FloatM const range(1.8), srate(102.4e6); // dig capture is 10us (1024/102.4e6)
    int const numWavelets(4), pointsSeqWf(1024);
    int const points(pointsSeqWf * numWavelets);
    VERBOSE(DSP.DefineSequence(digSequence, dig1ap2an));
    VERBOSE(DSP.DefineWaveform("digWaveform1", dig1ap2an));
    VERBOSE(DSP.DefineWaveform("digWaveform2", dig1ap2an));
    VERBOSE(DSP.DefineWaveform("digWaveform3", dig1ap2an));
    VERBOSE(DSP.DefineWaveform("digWaveform4", dig1ap2an));
    VERBOSE(DSP.SetPoints("digWaveform1", pointsSeqWf));
    VERBOSE(DSP.SetPoints("digWaveform2", pointsSeqWf));
    VERBOSE(DSP.SetPoints("digWaveform3", pointsSeqWf));
    VERBOSE(DSP.SetPoints("digWaveform4", pointsSeqWf));
    VERBOSE(DSP.AddWavelet(digSequence, DSPSequenceSetupStruct("digWavelet1", "digWaveform1")));
    VERBOSE(DSP.AddWavelet(digSequence, DSPSequenceSetupStruct("digWavelet2", "digWaveform2")));
    VERBOSE(DSP.AddWavelet(digSequence, DSPSequenceSetupStruct("digWavelet3", "digWaveform3")));
    VERBOSE(DSP.AddWavelet(digSequence, DSPSequenceSetupStruct("digWavelet4", "digWaveform4")));
    VERBOSE(DSP.SetSampleRate(digSequence, srate));
    VERBOSE(DSP.SetRange(digSequence, range));

    int const numWaveletsDigDelay(2);
    StringS const awgSequenceDigDelay("awgSequenceDigDelay"), digSequenceDigDelay("digSequenceDigDelay");
    VERBOSE(DSP.DefineSequence(awgSequenceDigDelay, awg1ap2an));
    VERBOSE(DSP.AddWavelet(awgSequenceDigDelay, DSPSequenceSetupStruct("awgWavelet1", "Sine100khz@0.9V")));
    VERBOSE(DSP.AddWavelet(awgSequenceDigDelay, DSPSequenceSetupStruct("awgWavelet2", "Sine200khz@0.8V")));
    VERBOSE(DSP.DefineSequence(digSequenceDigDelay, dig1ap2an));
    VERBOSE(DSP.AddWavelet(digSequenceDigDelay, DSPSequenceSetupStruct("digWavelet1", "digWaveform1")));
    VERBOSE(DSP.AddWavelet(digSequenceDigDelay, DSPSequenceSetupStruct("digWavelet2", "digWaveform2")));
    VERBOSE(DSP.SetSampleRate(digSequenceDigDelay, srate));
    VERBOSE(DSP.SetRange(digSequenceDigDelay, range));

    // force 0V ac & dc to avoid hot-switching at connect
    // 1. AWG force 0V AC and DC
    VERBOSE(DSP.Stop(dsp1ap2an));
    VERBOSE(DSP.SetDUTImpedance(awg1ap2an, DBL_MAX));
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
    VERBOSE(DSP.SetOffsetMode(dsp1ap2an, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
    VERBOSE(TIME.WaitForAllDelays());

    // 2. DIG AC setup
    VERBOSE(DSP.Select(digSequence, dig1ap2an));
    VERBOSE(DSP.Prepare());
    VERBOSE(TIME.WaitForAllDelays());

    // 3. connect
    VERBOSE(DSP.Connect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Connect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_SE));
    VERBOSE(TIME.WaitForAllDelays());

    // 4. DIG DC setup with impedance
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, DBL_MAX));
    // 5. AWG AC and DC setup
    VERBOSE(DSP.Select(awgSequence, awg1ap2an));
    VERBOSE(DSP.Prepare());
    if (boolVar("ShowChannelSetup", false)) {
      Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
      Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
    }

    // 6. start
    // -------------------------------------------
    VERBOSE(SEQ.BeginRecording("GenerateTriggers"));
    regWrite(dsp1ap2an, LTXC::PHX_PRISM::SEG0::CPIN::FPGA_REV, 0, 0, 0, 0); // dummy register write to associate a data sequencer to a segment on DMDx system
    VERBOSE(SYS.GenerateTrigger(pinTrigStart));  // trigger #1
    SEQ.Wait(triggerDuration);
    VERBOSE(SYS.GenerateTrigger(pinTrigNext));   // trigger #2
    SEQ.Wait(triggerDuration);
    VERBOSE(SYS.GenerateTrigger(pinTrigNext));   // trigger #3
    SEQ.Wait(triggerDuration);
    VERBOSE(SYS.GenerateTrigger(pinTrigNext));   // trigger #4
    VERBOSE(SEQ.EndRecording());
    // -------------------------------------------
    VERBOSE(SEQ.BeginRecording("GenerateTriggersDigDelay"));
    regWrite(dsp1ap2an, LTXC::PHX_PRISM::SEG0::CPIN::FPGA_REV, 0, 0, 0, 0); // dummy register write to associate a data sequencer to a segment on DMDx system
    VERBOSE(SYS.GenerateTrigger(pinTrigStart));  // trigger #1
    SEQ.Wait(triggerDuration);
    VERBOSE(SYS.GenerateTrigger(pinTrigNext));   // trigger #2
    VERBOSE(SEQ.EndRecording());
    // -------------------------------------------

    FloatM1D dataSimSeqM1D(points, DSP.GetInvalidMeasureValue(dig1ap));
    FloatM2D dataM2D, dataSimSeqM2D(numPins, points, DSP.GetInvalidMeasureValue(dig1ap));
    bool isTimedOut(false);
    VERBOSE(SEQ.SetTimeout(1.0));
    VERBOSE(DSP.SetTimeout(1.0));

    // -----------------------------------------------------------------
    // Case #1: AWG and DIG are not delayed substantially
    //            AWG     DIG
    // wavelet #   1       1
    // wavelet #   2       2
    // wavelet #   3       3
    // wavelet #   4       4
    subTestHeader("AWG delay = 0.0ms, DIG delay = 1.0ms", 2);
    VERBOSE(DSP.SetTriggerDelay(awg1ap2an, 0.0));                 // Delay value must be less than the trigger duration
    VERBOSE(DSP.SetTriggerDelay(dig1ap2an, triggerDuration/2.0)); // Delay value must be less than the trigger duration
    VERBOSE(DSP.Start(awg1ap2an+dig1ap2an));
    VERBOSE(TIME.Wait(1e-3));
    VERBOSE(SEQ.Start("GenerateTriggers"));
    isTimedOut = SEQ.Wait();
    CHECK_EQUAL(false, isTimedOut);
    if (isTimedOut) SEQ.Stop();
    if (boolVar("ShowEventDisplay", false))
        LTXC::Core::TesterBusIf().displayEvents(std::cout);

    dataSimSeqM1D.Slice(0*pointsSeqWf, 1*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.9, 100e3);
    dataSimSeqM1D.Slice(1*pointsSeqWf, 2*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.8, 200e3);
    dataSimSeqM1D.Slice(2*pointsSeqWf, 3*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.7, 300e3);
    dataSimSeqM1D.Slice(3*pointsSeqWf, 4*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.6, 400e3);
    for (int idx(0); idx < numPins; ++idx)
        dataSimSeqM2D.SetValue(idx, dataSimSeqM1D);
    VERBOSE_CHECK(checkEqual(dig1ap2an, false, DSP.Wait(dig1ap2an)));
    VERBOSE(DSP.ReadWaveform(digSequence, dig1ap2an, dataM2D, dataSimSeqM2D));
    if (isEnableDig) {
        for (int pdx(0); pdx < numPins; ++pdx) {
            double amplitude(0.9);
            for (int wdx(1); wdx <= numWavelets; ++wdx, amplitude-=0.1) {
                FloatM1D resultfft = MATH.DFTHarmonics(dataM2D[pdx].Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1), wdx*100e3, srate, numHarms);
                FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                dumpFftResults(digSequence, dig1ap2an[pdx], resultfft, snr, minSnrM, numHarms);
                VERBOSE_CHECK(checkClose(dig1ap2an[pdx], 0.0, resultfft[2], getTolerance(0.0, delta)));
                FloatM rmsExp(amplitude);
                VERBOSE_CHECK(checkClose(dig1ap2an[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                for (int idx = numHarms; idx >= 2; --idx)
                    VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
            }
        }
    }
    BREAKPOINT("AfterTest","[1] AfterTest AWG delay = 0, DIG delay = 1ms", 1);
    VERBOSE(DSP.Stop(dsp1ap2an));

    // -----------------------------------------------------------------
    // Case #2: AWG is delayed substantially, DIG is not
    //            AWG     DIG
    // wavelet #           1
    // wavelet #   1       2
    // wavelet #   2       3
    // wavelet #   3       4
    subTestHeader("AWG delay = 1.0ms, DIG delay = 0.5ms", 2);
    VERBOSE(DSP.SetTriggerDelay(awg1ap2an, triggerDuration/2.0)); // Delay value must be less than the trigger duration
    VERBOSE(DSP.SetTriggerDelay(dig1ap2an, triggerDuration/4.0)); // Delay value must be less than the trigger duration
    VERBOSE(DSP.Start(awg1ap2an+dig1ap2an));
    VERBOSE(TIME.Wait(1e-3));
    VERBOSE(SEQ.Start("GenerateTriggers"));
    isTimedOut = SEQ.Wait();
    CHECK_EQUAL(false, isTimedOut);
    if (isTimedOut) SEQ.Stop();
    if (boolVar("ShowEventDisplay", false))
        LTXC::Core::TesterBusIf().displayEvents(std::cout);

    dataM2D = UTL_VOID;
    dataSimSeqM1D = 0.0;
    dataSimSeqM1D.Slice(1*pointsSeqWf, 2*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.9, 100e3);
    dataSimSeqM1D.Slice(2*pointsSeqWf, 3*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.8, 200e3);
    dataSimSeqM1D.Slice(3*pointsSeqWf, 4*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.7, 300e3);
    for (int idx(0); idx < numPins; ++idx)
        dataSimSeqM2D.SetValue(idx, dataSimSeqM1D);
    VERBOSE_CHECK(checkEqual(dig1ap2an, false, DSP.Wait(dig1ap2an)));
    VERBOSE(DSP.ReadWaveform(digSequence, dig1ap2an, dataM2D, dataSimSeqM2D));
    if (isEnableDig) {
        for (int pdx(0); pdx < numPins; ++pdx) {
            double amplitude(0.9);
            VERBOSE_CHECK(checkClosePinM(dig1ap, 0.0, dataM2D[pdx].Slice(0, pointsSeqWf - 1), delta));
            for (int wdx(2); wdx <= numWavelets; ++wdx, amplitude-=0.1) {
                FloatM1D resultfft = MATH.DFTHarmonics(dataM2D[pdx].Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1),  (wdx-1)*100e3, srate, numHarms);
                FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                dumpFftResults(digSequence, dig1ap2an[pdx], resultfft, snr, minSnrM, numHarms);
                VERBOSE_CHECK(checkClose(dig1ap2an[pdx], 0.0, resultfft[2], getTolerance(0.0, delta)));
                FloatM rmsExp(amplitude);
                VERBOSE_CHECK(checkClose(dig1ap2an[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                for (int idx = numHarms; idx >= 2; --idx)
                    VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
            }
        }
    }
    BREAKPOINT("AfterTest","[2] AfterTest AWG delay = 1.0ms, DIG delay = 0.5ms", 1);
    VERBOSE(DSP.Stop(dsp1ap2an));

    // -----------------------------------------------------------------
    // Case #3: DIG is delayed substantially, AWG is not
    //            AWG     DIG
    // wavelet #   1       
    // wavelet #   2       1
    // wavelet #   2       2

    // force 0V ac & dc to avoid hot-switching at connect
    // 1. AWG force 0V AC and DC
    VERBOSE(DSP.Stop(dsp1ap2an));
    VERBOSE(DSP.SetDUTImpedance(dsp1ap2an, DBL_MAX));
    VERBOSE(DSP.SetOffsetMode(dsp1ap2an, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
    VERBOSE(TIME.WaitForAllDelays());

    // 2. DIG AC setup
    VERBOSE(DSP.Select(digSequenceDigDelay, dig1ap2an));
    VERBOSE(DSP.Prepare());
    VERBOSE(TIME.WaitForAllDelays());

    // 3. connect
    // 4. DIG DC setup with impedance
    // 5. AWG AC and DC setup
    VERBOSE(DSP.Select(awgSequenceDigDelay, awg1ap2an));
    VERBOSE(DSP.Prepare());
    if (boolVar("ShowChannelSetup", false)) {
      Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
      Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.DIG.execCmd", "setup");
    }

    subTestHeader("AWG delay = 0.0ms, DIG delay = 2.5ms", 2);
    VERBOSE(DSP.SetTriggerDelay(awg1ap2an, 0.0));
    VERBOSE(DSP.SetTriggerDelay(dig1ap2an, triggerDuration*1.25)); // Trigger delay is greater than trigger duration because only single trigger is generated for start/next each
    VERBOSE(DSP.Start(awg1ap2an+dig1ap2an));
    VERBOSE(TIME.Wait(1e-3));
    VERBOSE(SEQ.Start("GenerateTriggersDigDelay"));
    isTimedOut = SEQ.Wait();
    CHECK_EQUAL(false, isTimedOut);
    if (isTimedOut) SEQ.Stop();
    if (boolVar("ShowEventDisplay", false))
        LTXC::Core::TesterBusIf().displayEvents(std::cout);

    FloatM1D dataSimSeqDigDelayM1D(pointsSeqWf*2, DSP.GetInvalidMeasureValue(dig1ap));
    FloatM2D dataDigDelayM2D, dataSimSeqDigDelayM2D(numPins, pointsSeqWf*2, DSP.GetInvalidMeasureValue(dig1ap));
    dataSimSeqDigDelayM1D.Slice(0*pointsSeqWf, 1*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.8, 200e3);
    dataSimSeqDigDelayM1D.Slice(1*pointsSeqWf, 2*pointsSeqWf - 1) = MATH.SineFrequency(srate, pointsSeqWf, 0.8, 200e3);
    for (int idx(0); idx < numPins; ++idx)
        dataSimSeqDigDelayM2D.SetValue(idx, dataSimSeqDigDelayM1D);
    VERBOSE_CHECK(checkEqual(awg1ap2an, false, DSP.Wait(awg1ap2an)));
    VERBOSE_CHECK(checkEqual(dig1ap2an, false, DSP.Wait(dig1ap2an)));
    VERBOSE(DSP.ReadWaveform(digSequence, dig1ap2an, dataDigDelayM2D, dataSimSeqDigDelayM2D));
    if (isEnableDig) {
        for (int pdx(0); pdx < numPins; ++pdx) {
            for (int wdx(1); wdx <= numWaveletsDigDelay; ++wdx) {
                FloatM1D resultfft = MATH.DFTHarmonics(dataDigDelayM2D[pdx].Slice((wdx-1)*pointsSeqWf, wdx*pointsSeqWf - 1), 200e3, srate, numHarms);
                FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
                dumpFftResults(digSequence, dig1ap2an[pdx], resultfft, snr, minSnrM, numHarms);
                VERBOSE_CHECK(checkClose(dig1ap2an[pdx], 0.0, resultfft[2], getTolerance(0.0, delta)));
                FloatM rmsExp(0.8);
                VERBOSE_CHECK(checkClose(dig1ap2an[pdx], rmsExp, resultfft[0], getTolerance(rmsExp, delta)));
                VERBOSE_CHECK(checkGreaterOrEqual(snr, minSnrM));
                for (int idx = numHarms; idx >= 2; --idx)
                    VERBOSE_CHECK(checkLessOrEqual(resultfft[idx * 3], rmsExp * toleranceHarms));
            }
        }
    }
    BREAKPOINT("AfterTest","[3] AfterTest AWG delay = 0, DIG delay = 2.5ms", 1);

    // force 0V ac & dc to avoid hot-switching at disconnect
    // 1. AWG force 0V AC, DIG stop
    VERBOSE(DSP.Stop(dsp1ap2an));
    // 2. AWG & DIG 0V DC
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
    VERBOSE(DSP.SetOffsetMode(dsp1ap2an, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetStaticDCOutput(awg1ap2an, 0.0));
    VERBOSE(TIME.WaitForAllDelays());
    // 3. disconnect
    VERBOSE(DSP.Disconnect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Disconnect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());

    VERBOSE(DSP.DisconnectTrigger(dsp1ap2an, DSP_TRIGGER_START));
    VERBOSE(DSP.DisconnectTrigger(dsp1ap2an, DSP_TRIGGER_NEXT));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigNext));
    VERBOSE(DSP.DeleteSequence(awgSequence));
    VERBOSE(DSP.DeleteSequence(awgSequenceDigDelay));
    VERBOSE(DSP.DeleteWaveform("Sine100khz@0.9V"));
    VERBOSE(DSP.DeleteWaveform("Sine200khz@0.8V"));
    VERBOSE(DSP.DeleteWaveform("Sine300khz@0.7V"));
    VERBOSE(DSP.DeleteWaveform("Sine400khz@0.6V"));
    VERBOSE(DSP.DeleteSequence(digSequence));
    VERBOSE(DSP.DeleteSequence(digSequenceDigDelay));
    VERBOSE(DSP.DeleteWaveform("digWaveform1"));
    VERBOSE(DSP.DeleteWaveform("digWaveform2"));
    VERBOSE(DSP.DeleteWaveform("digWaveform3"));
    VERBOSE(DSP.DeleteWaveform("digWaveform4"));
    VERBOSE(SEQ.DeleteAll());
}

// Test Alarms
TEST(Test_Alarms)
{
    PrintTestName();
    bool const isLoopback(boolVar("InternalLoopback"));
  
    // DSP.ReadOverangeFlag() alarms
    {
        subTestHeader("Alarms AWG Frequency Overrange", 2);
        // force 0V ac & dc to avoid hot-switching at connect
        // 1. AWG force 0V AC and DC
        // 2. DIG AC setup
        VERBOSE(DSP.SetDUTImpedance(allDigPins, 50.0));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Initialize(allDigPins));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Initialize(allAwgPins));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.SetDUTImpedance(allAwgPins, DBL_MAX));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 3. connect
        VERBOSE(DSP.Connect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE(TIME.WaitForAllDelays());
        VERBOSE(DSP.Connect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE(TIME.WaitForAllDelays());
  
        // 4. DIG DC setup with impedance
        VERBOSE(DSP.SetDUTImpedance(allDigPins, DBL_MAX));
        // 5. AWG AC and DC setup
        StringS const sinewf("Sine100khz@0.4V");
        FloatM amplitude(0.9), tone(100e3); // awg settings
        VERBOSE(DSP.DefineSineWaveform(sinewf, allAwgPins, amplitude, 0.0, tone, 0.0, UTL_VOID));
        VERBOSE(DSP.Select(sinewf, allAwgPins));
        VERBOSE(DSP.Prepare());
        if (boolVar("ShowChannelSetup", false)) {
            Cosmos::CapArea::rootArea("")->setS("Hw.PRISM.AWG.execCmd", "setup");
        }
        // overwrite hw setup to force SRC_CSR_DDS_FREQ_OVR
        regWrite(awg1ap, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, SRC_TONE_SEQ_P_ADDR_OFFSET, SRC_TONE_SEQ_P_ADDR_RESET);
        UnsignedM1D ftwOriginal(regRead(awg1ap, SRC_TONE_SEQ, 0xFFFFFFFF, SRC_TONE_SEQ_DATA_OFFSET)); // FTW
        regWrite(awg1ap, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, SRC_TONE_SEQ_P_ADDR_OFFSET, SRC_TONE_SEQ_P_ADDR_RESET);
        regWrite(awg1ap, SRC_TONE_SEQ, 0xFFFFFFFF, SRC_TONE_SEQ_DATA_OFFSET, 0xFFFFFFFF); // FTW overrange
  
        // clear all overrange bits to ensure DSP.Start() sets the flag
        regWrite(allAwgPins, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, 0x1);
        regWrite(allAwgPins, SRC_CSR, SRC_CSR_DDS_ASF_CAL_UNF_OVF, SRC_CSR_DDS_ASF_CAL_UNF_OVF_OFFSET, 0x1);
        regWrite(allAwgPins, CAL_CSR, CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF, CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF_OFFSET, 0x1);
        regWrite(allAwgPins, CAL_CSR, CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF, CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF_OFFSET, 0x1);
        VERBOSE_CHECK(checkEqual(allAwgPins, false, DSP.ReadOverrangeFlag(allAwgPins)));
        CHECK_REGISTER(awg1ap, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, 0x0); // not set yet
        CHECK_REGISTER(awg2ap, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, 0x0);
  
        // 6. start
        VERBOSE(DSP.Start(allAwgPins));
        CHECK_REGISTER(awg1ap, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(awg2ap, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, 0x0);
        BREAKPOINT("AfterTest","[1] Check SRC_CSR.DDS_FREQ_OVR bit is set", 1);
        VERBOSE_CHECK(checkEqual(awg1ap, !isSim(), DSP.ReadOverrangeFlag(awg1ap)));
        VERBOSE_CHECK(checkEqual(allAwgPins-awg1, false, DSP.ReadOverrangeFlag(allAwgPins-awg1)));
        // restore
        regWrite(awg1ap, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, SRC_TONE_SEQ_P_ADDR_OFFSET, SRC_TONE_SEQ_P_ADDR_RESET);
        regWrite(awg1ap, SRC_TONE_SEQ, 0xFFFFFFFF, SRC_TONE_SEQ_DATA_OFFSET, ftwOriginal); // FTW
        VERBOSE(DSP.Start(allAwgPins)); // clears the alarms
        VERBOSE_CHECK(checkEqual(allAwgPins, false, DSP.ReadOverrangeFlag(allAwgPins)));
  
        subTestHeader("Alarms DIG Range Overrange", 2);
        StringS const capturewf1("captureWaveformCh1"), capturewf2("captureWaveformCh2");
        FloatM range(amplitude*2), srate(102.4e6); // dig setting
        int const points(1024);
        // define channel 1 waveform
        VERBOSE(DSP.DefineWaveform(capturewf1, dig1ap));
        VERBOSE(DSP.SetPoints(capturewf1, points));
        VERBOSE(DSP.SetRange(capturewf1, range / 10.0)); // force DSP_CSR_OVR flag for dig1
        VERBOSE(DSP.SetSampleRate(capturewf1, srate));
        // define channel 2 waveform
        VERBOSE(DSP.DefineWaveform(capturewf2, dig2an));
        VERBOSE(DSP.SetPoints(capturewf2, points));
        VERBOSE(DSP.SetRange(capturewf2, range)); // valid range for dig2
        VERBOSE(DSP.SetSampleRate(capturewf2, srate));
        // select both and prepare
        VERBOSE(DSP.Select(capturewf1, dig1ap));
        VERBOSE(DSP.Select(capturewf2, dig2an));
        VERBOSE(DSP.Prepare());
        // clear all overrange bits to verify that DSP.Start() sets the flag
        regWrite(allDigPins, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x1);
        regWrite(allDigPins, CAL_CSR, CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF, CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF_OFFSET, 0x1);
        regWrite(allDigPins, CAL_CSR, CAL_CSR_DIG_ADC_COR_UNF_OVF, CAL_CSR_DIG_ADC_COR_UNF_OVF_OFFSET, 0x1);
        CHECK_REGISTER(dig1ap, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x0); // not set until after capture
        CHECK_REGISTER(dig2an, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsAll, false, DSP.ReadOverrangeFlag(pinsAll)));
        VERBOSE(DSP.Start(dig1ap2an));
        CHECK_REGISTER(dig1ap, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(dig2an, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x0);
        BREAKPOINT("AfterTest","[2] Check DSP_CSR.OVR bit is set for channel 1 only", 1);
        VERBOSE_CHECK(checkEqual(dig1ap, !isSim(), DSP.ReadOverrangeFlag(dig1ap)));
        VERBOSE_CHECK(checkEqual(pinsAll-dig1, false, DSP.ReadOverrangeFlag(pinsAll-dig1)));
        VERBOSE(DSP.Stop(dig1ap2an));
  
        regWrite(dig1ap, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x1); // reset
        regWrite(dig1ap, CAL_CSR, CAL_CSR_DIG_ADC_COR_UNF_OVF, CAL_CSR_DIG_ADC_COR_UNF_OVF_OFFSET, 0x1); // reset
        CHECK_REGISTER(dig1ap, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x0);
        CHECK_REGISTER(dig1ap, CAL_CSR, CAL_CSR_DIG_ADC_COR_UNF_OVF, CAL_CSR_DIG_ADC_COR_UNF_OVF_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsAll, false, DSP.ReadOverrangeFlag(pinsAll)));
        BREAKPOINT("AfterTest","[3] Check DSP_CSR.OVR bit is cleared", 1);
        VERBOSE(DSP.Start(dig1ap2an)); // start again, see flag is set again
        CHECK_REGISTER(dig1ap, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(dig2an, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(dig1ap, !isSim(), DSP.ReadOverrangeFlag(dig1ap)));
        VERBOSE_CHECK(checkEqual(pinsAll-dig1, false, DSP.ReadOverrangeFlag(pinsAll-dig1)));
        BREAKPOINT("AfterTest","[4] Check DSP_CSR.OVR bit is set again for channel 1 only", 1);
        VERBOSE(DSP.Stop(pinsAll));
        regWrite(dig1ap, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x1); // reset
        regWrite(dig1ap, CAL_CSR, CAL_CSR_DIG_ADC_COR_UNF_OVF, CAL_CSR_DIG_ADC_COR_UNF_OVF_OFFSET, 0x1); // reset
  
        // Other bits checked as a part of DSP.ReadOverrangeFlag:
        //    AWG: SRC_CSR_DDS_ASF_CAL_UNF_OVF, CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF, CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF
        //    DIG: CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF
        //    These cannot be tested in HUT as they require cal changes. Will be tested by DCV instead.
  
        VERBOSE(DSP.DeleteWaveform(capturewf1));
        VERBOSE(DSP.DeleteWaveform(capturewf2));
        VERBOSE(DSP.DeleteWaveform(sinewf));
    }
  
    // Trigger Alarm bits
    {
        UnitTestSetupObjects setupObjectsShared("SyncTableShared");
        if (boolVar("ShowEventDisplay", false)) {
            LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
        }
        PinM pinTrigAwgStart("trOutAwgStartShared"), pinTrigDigStart("trOutDigStartShared");
        PinM pinTrigAwgNext ("trOutAwgNextShared") , pinTrigDigNext ("trOutDigNextShared");
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwgStart, "SyncRefAwgStartShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigAwgNext , "SyncRefAwgNextShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDigStart, "SyncRefDigStartShared"));
        VERBOSE(SYS.ConnectSyncRef(pinTrigDigNext , "SyncRefDigNextShared"));
        VERBOSE(DSP.ConnectTrigger(allAwgPins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(allAwgPins, DSP_TRIGGER_NEXT , "SyncRefAwgNextShared" , DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(allDigPins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectTrigger(allDigPins, DSP_TRIGGER_NEXT , "SyncRefDigNextShared" , DSP_TRIGGER_RISING));
        // all pins
        IntM1D syncLineAwgStart(allAwgPins.GetNumPins(), -1), syncLineAwgNext(allAwgPins.GetNumPins(), -1);
        IntM1D syncLineDigStart(allDigPins.GetNumPins(), -1), syncLineDigNext(allDigPins.GetNumPins(), -1);
        UTL_GetSyncRefDestinationLine("SyncRefAwgStartShared", allAwgPins, syncLineAwgStart);
        UTL_GetSyncRefDestinationLine("SyncRefAwgNextShared" , allAwgPins, syncLineAwgNext);
        UTL_GetSyncRefDestinationLine("SyncRefDigStartShared", allDigPins, syncLineDigStart);
        UTL_GetSyncRefDestinationLine("SyncRefDigNextShared" , allDigPins, syncLineDigNext);
  
        // Set up AWG
        StringS const sineSequence("sineSequence");
        VERBOSE(DSP.DefineSineWaveform("Sine100khz@0.4V", allAwgPins, 0.9, 0.0, 100e3, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSineWaveform("Sine200khz@0.3V", allAwgPins, 0.8, 0.0, 200e3, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSineWaveform("Sine300khz@0.2V", allAwgPins, 0.7, 0.0, 300e3, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSineWaveform("Sine400khz@0.1V", allAwgPins, 0.6, 0.0, 400e3, 0.0, UTL_VOID));
        VERBOSE(DSP.DefineSequence(sineSequence, allAwgPins));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet1", "Sine100khz@0.4V")));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet2", "Sine200khz@0.3V")));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet3", "Sine300khz@0.2V")));
        VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet4", "Sine400khz@0.1V")));
  
        // Set up DIG
        StringS const captureSequence("captureSequence");
        FloatM range(1.8), srate(102.4e6); // dig setting
        int const pointsSeqWf(1024);
        VERBOSE(DSP.DefineWaveform("sequenceWF1", allDigPins));
        VERBOSE(DSP.DefineWaveform("sequenceWF2", allDigPins));
        VERBOSE(DSP.DefineWaveform("sequenceWF3", allDigPins));
        VERBOSE(DSP.DefineWaveform("sequenceWF4", allDigPins));
        VERBOSE(DSP.SetPoints("sequenceWF1", pointsSeqWf));
        VERBOSE(DSP.SetPoints("sequenceWF2", pointsSeqWf));
        VERBOSE(DSP.SetPoints("sequenceWF3", pointsSeqWf));
        VERBOSE(DSP.SetPoints("sequenceWF4", pointsSeqWf));
        VERBOSE(DSP.DefineSequence(captureSequence, allDigPins));
        VERBOSE(DSP.SetRange(captureSequence, range));
        VERBOSE(DSP.SetSampleRate(captureSequence, srate));
        VERBOSE(DSP.AddWavelet(captureSequence, DSPSequenceSetupStruct("myWavelet1", "sequenceWF1")));
        VERBOSE(DSP.AddWavelet(captureSequence, DSPSequenceSetupStruct("myWavelet2", "sequenceWF2")));
        VERBOSE(DSP.AddWavelet(captureSequence, DSPSequenceSetupStruct("myWavelet3", "sequenceWF3")));
        VERBOSE(DSP.AddWavelet(captureSequence, DSPSequenceSetupStruct("myWavelet4", "sequenceWF4")));
  
        // Select both and prepare
        VERBOSE(DSP.Select(sineSequence, allAwgPins));
        VERBOSE(DSP.Select(captureSequence, allDigPins));
        VERBOSE(DSP.Prepare());
        VERBOSE_CHECK(checkEqual(pinsAll, false, DSP.ReadOverrangeFlag(pinsAll)));
  
        subTestHeader("Alarms Trigger Not Armed error", 2); // triggers before arm
        regWrite(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, 0x1);
        regWrite(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, 0x1);
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, 0x0); // not set yet
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, 0x0); // not set yet
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgStart));
        VERBOSE(SYS.GenerateTrigger(pinTrigDigStart));
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, (isSim() ? 0x0 : 0x1));
        BREAKPOINT("AfterTest","[5] Check SRC_CSR.TRIG_NOT_ARMED & DSP_CSR.TRIG_NOARM_ERR bits are set", 1);
        // clear the flags for next test
        regWrite(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, 0x1);
        regWrite(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, 0x1);
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, 0x0);
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, 0x0);
        BREAKPOINT("AfterTest","[6] Check SRC_CSR.TRIG_NOT_ARMED & DSP_CSR.TRIG_NOARM_ERR bits are cleared", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgNext));
        VERBOSE(SYS.GenerateTrigger(pinTrigDigNext));
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, (isSim() ? 0x0 : 0x1));
        BREAKPOINT("AfterTest","[7] Check SRC_CSR.TRIG_NOT_ARMED & DSP_CSR.TRIG_NOARM_ERR bits are set", 1);
  
        subTestHeader("Alarms Start Trigger error (next before start)", 2); // next before start
        VERBOSE(DSP.Start(pinsAll));
        // verify DSP.Start() cleared the alarms
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, 0x0);
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, 0x0);
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_NXT_TRIG_ERR, SRC_CSR_NXT_TRIG_ERR_OFFSET, 0x0);
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_NEXT_TRIG_ERR, DSP_CSR_NEXT_TRIG_ERR_OFFSET, 0x0);
  
        VERBOSE_CHECK(checkEqual(pinsAll, false, DSP.ReadOverrangeFlag(pinsAll)));
        BREAKPOINT("AfterTest","[8] Check SRC_CSR.TRIG_NOT_ARMED/NXT_TRIG_ERR & DSP_CSR.TRIG_NOARM_ERR/NEXT_TRIG_ERR bits are cleared", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgNext));
        VERBOSE(SYS.GenerateTrigger(pinTrigDigNext));
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_NXT_TRIG_ERR, SRC_CSR_NXT_TRIG_ERR_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_NEXT_TRIG_ERR, DSP_CSR_NEXT_TRIG_ERR_OFFSET, (isSim() ? 0x0 : 0x1));
        BREAKPOINT("AfterTest","[9] Check SRC_CSR.NXT_TRIG_ERR & DSP_CSR.NEXT_TRIG_ERR bits are set", 1);
        VERBOSE(DSP.Start(pinsAll)); // restart to clear status
        // Next trigger before start trigger alarms
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_NXT_TRIG_ERR, SRC_CSR_NXT_TRIG_ERR_OFFSET, 0x0);
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_NEXT_TRIG_ERR, DSP_CSR_NEXT_TRIG_ERR_OFFSET, 0x0);
        // Start trigger before next trigger alarms
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_STRT_TRIG_ERR, SRC_CSR_STRT_TRIG_ERR_OFFSET, 0x0);
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_STRT_TRIG_ERR, DSP_CSR_STRT_TRIG_ERR_OFFSET, 0x0);
  
        subTestHeader("Alarms Next Trigger error (multiple start)", 2); // multiple start
        BREAKPOINT("AfterTest","[10] Check SRC_CSR.NXT_TRIG_ERR/STRT_TRIG_ERR & DSP_CSR.NEXT_TRIG_ERR/STRT_TRIG_ERR bits are cleared", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgStart));
        VERBOSE(SYS.GenerateTrigger(pinTrigDigStart));
        TIME.Wait(10e-6); // > 3.5us profile propagation delay
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgStart));
        VERBOSE(SYS.GenerateTrigger(pinTrigDigStart));
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_STRT_TRIG_ERR, SRC_CSR_STRT_TRIG_ERR_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_STRT_TRIG_ERR, DSP_CSR_STRT_TRIG_ERR_OFFSET, (isSim() ? 0x0 : 0x1));
        BREAKPOINT("AfterTest","[11] Check SRC_CSR.STRT_TRIG_ERR & DSP_CSR.STRT_TRIG_ERR bits are set", 1);
  
        subTestHeader("Alarms Too Many Next Triggers error", 2);
        VERBOSE(DSP.Start(pinsAll)); // restart to clear status
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_STRT_TRIG_ERR, SRC_CSR_STRT_TRIG_ERR_OFFSET, 0x0);
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_STRT_TRIG_ERR, DSP_CSR_STRT_TRIG_ERR_OFFSET, 0x0);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgStart)); // #1
        VERBOSE(SYS.GenerateTrigger(pinTrigDigStart));
        TIME.Wait(1.0e-3);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgNext));  // #2
        VERBOSE(SYS.GenerateTrigger(pinTrigDigNext));
        TIME.Wait(1.0e-3);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgNext));  // #3
        VERBOSE(SYS.GenerateTrigger(pinTrigDigNext));
        TIME.Wait(1.0e-3);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgNext));  // #4
        VERBOSE(SYS.GenerateTrigger(pinTrigDigNext));
        TIME.Wait(1.0e-3);
        // verify no flags yet
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, 0x0);
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, 0x0);
        BREAKPOINT("AfterTest","[12] Check SRC_CSR.TRIG_NOT_ARMED/STRT_TRIG_ERR & DSP_CSR.TRIG_NOARM_ERR/STRT_TRIG_ERR bits are cleared", 1);
        VERBOSE(SYS.GenerateTrigger(pinTrigAwgNext));  // #5 = one too many
        VERBOSE(SYS.GenerateTrigger(pinTrigDigNext));
        CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_TRIG_NOT_ARMED, SRC_CSR_TRIG_NOT_ARMED_OFFSET, (isSim() ? 0x0 : 0x1));
        CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_TRIG_NOARM_ERR, DSP_CSR_TRIG_NOARM_ERR_OFFSET, (isSim() ? 0x0 : 0x1));
        BREAKPOINT("AfterTest","[13] Check SRC_CSR.TRIG_NOT_ARMED & DSP_CSR.TRIG_NOARM_ERR bits are set", 1);
        VERBOSE(DSP.Start(pinsAll)); // reset all alarms
        VERBOSE(DSP.Stop(pinsAll));
  
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_START));
        VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_NEXT));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgStart));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgNext));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDigStart));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigDigNext));
  
        VERBOSE(DSP.DeleteSequence(sineSequence));
        VERBOSE(DSP.DeleteWaveform("Sine100khz@0.4V"));
        VERBOSE(DSP.DeleteWaveform("Sine200khz@0.3V"));
        VERBOSE(DSP.DeleteWaveform("Sine300khz@0.2V"));
        VERBOSE(DSP.DeleteWaveform("Sine400khz@0.1V"));
        VERBOSE(DSP.DeleteSequence(captureSequence));
        VERBOSE(DSP.DeleteWaveform("sequenceWF1"));
        VERBOSE(DSP.DeleteWaveform("sequenceWF2"));
        VERBOSE(DSP.DeleteWaveform("sequenceWF3"));
        VERBOSE(DSP.DeleteWaveform("sequenceWF4"));
    }
  
    // force 0V ac & dc to avoid hot-switching at disconnect
    // 1. AWG force 0V AC, DIG stop
    VERBOSE(DSP.Stop(pinsAll));
    // 2. AWG & DIG 0V DC
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
    VERBOSE(DSP.SetOffsetMode(pinsAll, DSP_OFFSET_GROUND));
    VERBOSE(DSP.SetStaticDCOutput(allAwgPins, 0.0));
    VERBOSE(TIME.WaitForAllDelays());
    // 3. disconnect
    VERBOSE(DSP.Disconnect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Disconnect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT));
    VERBOSE(TIME.WaitForAllDelays());
}

// Test Initialize
TEST(Test_Initialize)
{
    PrintTestName();
  
    bool const isLoopback(boolVar("InternalLoopback"));
  
    // force 0V ac & dc to avoid hot-switching at connect
    // 1. AWG force 0V AC and DC
    DSP.Stop(dsp1ap2an);
    DSP.SetCommonModeOffset(dsp1ap2an, 0.0);
    DSP.SetStaticDCOutput(awg1ap2an, 0.0);
    TIME.WaitForAllDelays();
  
    // 2. DIG AC setup
    StringS const capturewf("captureWaveform"), capturesq("captureSequence");
    FloatM range(1.8), srate(102.4e6); // dig setting
    int const pointsSeqWf(1024);
    VERBOSE(DSP.DefineWaveform("sequenceWF1", allDigPins));
    VERBOSE(DSP.DefineWaveform("sequenceWF2", allDigPins));
    VERBOSE(DSP.DefineWaveform("sequenceWF3", allDigPins));
    VERBOSE(DSP.SetPoints("sequenceWF1", pointsSeqWf));
    VERBOSE(DSP.SetPoints("sequenceWF2", pointsSeqWf));
    VERBOSE(DSP.SetPoints("sequenceWF3", pointsSeqWf));
    VERBOSE(DSP.DefineSequence(capturesq, allDigPins));
    VERBOSE(DSP.SetRange(capturesq, range / 10.0));
    VERBOSE(DSP.SetSampleRate(capturesq, srate));
    VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet1", "sequenceWF1")));
    VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet2", "sequenceWF2")));
    VERBOSE(DSP.AddWavelet(capturesq, DSPSequenceSetupStruct("myWavelet3", "sequenceWF3")));
    VERBOSE(DSP.Select(capturesq, allDigPins));
    VERBOSE(DSP.Prepare());
  
    // 3. connect
    VERBOSE(DSP.Connect(awg1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(TIME.WaitForAllDelays());
    VERBOSE(DSP.Connect(dig1ap2an, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF));
    VERBOSE(TIME.WaitForAllDelays());
  
    // 4. DIG DC setup with impedance
    VERBOSE(DSP.SetDUTImpedance(allDigPins, DBL_MAX));
    // 5. AWG AC and DC setup
    StringS const sineSequence("sineSequence");
    VERBOSE(DSP.SetDUTImpedance(allAwgPins, DBL_MAX));
    VERBOSE(DSP.DefineSineWaveform("Sine100khz@0.4V", allAwgPins, 0.9, 0.0, 100e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine200khz@0.3V", allAwgPins, 0.8, 0.0, 200e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSineWaveform("Sine300khz@0.2V", allAwgPins, 0.7, 0.0, 300e3, 0.0, UTL_VOID));
    VERBOSE(DSP.DefineSequence(sineSequence, allAwgPins));
    VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet1", "Sine100khz@0.4V")));
    VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet2", "Sine200khz@0.3V")));
    VERBOSE(DSP.AddWavelet(sineSequence, DSPSequenceSetupStruct("myWavelet3", "Sine300khz@0.2V")));
    VERBOSE(DSP.Select(sineSequence, allAwgPins));
    VERBOSE(DSP.Prepare());
  
    UnitTestSetupObjects setupObjectsShared("SyncTableShared");
    if (boolVar("ShowEventDisplay", false)) {
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }
    PinM pinTrigAwgStart("trOutAwgStartShared"), pinTrigDigStart("trOutDigStartShared");
    PinM pinTrigAwgNext ("trOutAwgNextShared") , pinTrigDigNext ("trOutDigNextShared");
    VERBOSE(SYS.ConnectSyncRef(pinTrigAwgStart, "SyncRefAwgStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigAwgNext , "SyncRefAwgNextShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigDigStart, "SyncRefDigStartShared"));
    VERBOSE(SYS.ConnectSyncRef(pinTrigDigNext , "SyncRefDigNextShared"));
    VERBOSE(DSP.ConnectTrigger(allAwgPins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(allAwgPins, DSP_TRIGGER_NEXT , "SyncRefAwgNextShared" , DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(allDigPins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
    VERBOSE(DSP.ConnectTrigger(allDigPins, DSP_TRIGGER_NEXT , "SyncRefDigNextShared" , DSP_TRIGGER_RISING));
    // all pins
    IntM1D syncLineAwgStart(allAwgPins.GetNumPins(), -1), syncLineAwgNext(allAwgPins.GetNumPins(), -1);
    IntM1D syncLineDigStart(allDigPins.GetNumPins(), -1), syncLineDigNext(allDigPins.GetNumPins(), -1);
    UTL_GetSyncRefDestinationLine("SyncRefAwgStartShared", allAwgPins, syncLineAwgStart);
    UTL_GetSyncRefDestinationLine("SyncRefAwgNextShared" , allAwgPins, syncLineAwgNext);
    UTL_GetSyncRefDestinationLine("SyncRefDigStartShared", allDigPins, syncLineDigStart);
    UTL_GetSyncRefDestinationLine("SyncRefDigNextShared" , allDigPins, syncLineDigNext);
  
    // overwrite hw setup to force SRC_CSR_DDS_FREQ_OVR
    regWrite(awg1ap+awg2an, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, SRC_TONE_SEQ_P_ADDR_OFFSET, SRC_TONE_SEQ_P_ADDR_RESET);
    regWrite(awg1ap+awg2an, SRC_TONE_SEQ, 0xFFFFFFFF, SRC_TONE_SEQ_DATA_OFFSET, 0xFFFFFFFF); // FTW overrange
  
    // 6. Start
    VERBOSE(DSP.Start(pinsAll));
    VERBOSE(SYS.GenerateTrigger(pinTrigAwgStart)); // #1
    VERBOSE(SYS.GenerateTrigger(pinTrigDigStart));
    TIME.Wait(1.0e-3);
    VERBOSE(SYS.GenerateTrigger(pinTrigAwgNext)); // #2
    VERBOSE(SYS.GenerateTrigger(pinTrigDigNext));
    StringM1D statusDigM1D(allDigPins.GetNumPins(), ResetValue), statusDigexpectedM1D(allDigPins.GetNumPins(), Armed);
    StringM1D statusAwgM1D(allAwgPins.GetNumPins(), ResetValue), statusAwgexpectedM1D(allAwgPins.GetNumPins(), Running);
    VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDigPins, statusDigM1D, statusDigexpectedM1D));
    VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwgPins, statusAwgM1D, statusAwgexpectedM1D));
    VERBOSE_CHECK(checkEqual(allDigPins, statusDigexpectedM1D, statusDigM1D)); // Middle of sequence - DIG is ARMED
    VERBOSE_CHECK(checkEqual(allAwgPins, statusAwgexpectedM1D, statusAwgM1D)); // Middle of sequence - AWG is RUNNING
  
    CHECK_REGISTER(awg1ap+awg2an, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, (isSim() ? 0x0 : 0x1));
    CHECK_REGISTER(dig1ap+dig2an, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, (isSim() ? 0x0 : 0x1));
    VERBOSE_CHECK(checkEqual(awg1+awg2, !isSim(), DSP.ReadOverrangeFlag(awg1+awg2)));
    VERBOSE_CHECK(checkEqual(dig1+dig2, !isSim(), DSP.ReadOverrangeFlag(dig1+dig2)));
    BREAKPOINT("AfterTest","[1] After sending 2 triggers, sitting at 2nd wavelet (out of 3), check AwgStatus=Running, DigStatus=Armed\n SRC_CSR.DDS_FREQ_OVR and DSP_CSR.OVR bits should be set", 1);
  
    VERBOSE(DSP.SetDUTImpedance(allDigPins, 50.0));
  
    VERBOSE(DSP.Initialize(dig1ap));
    // check dig1 is stopped and all status bits are cleared
    FillExpectStatus(statusDigM1D, allDigPins, ResetValue, allDigPins, ResetValue);
    FillExpectStatus(statusDigexpectedM1D, allDigPins, Armed, dig1, Idle);
    VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDigPins, statusDigM1D, statusDigexpectedM1D));
    VERBOSE_CHECK(checkEqual(allDigPins, statusDigexpectedM1D, statusDigM1D));
    CHECK_REGISTER(dig1ap, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x0);
    CHECK_REGISTER(dig2an, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, (isSim() ? 0x0 : 0x1));
    VERBOSE_CHECK(checkEqual(dig1ap,    false, DSP.ReadOverrangeFlag(dig1ap)));
    VERBOSE_CHECK(checkEqual(dig2an, !isSim(), DSP.ReadOverrangeFlag(dig2an)));
    BREAKPOINT("AfterTest","[3] After Initialize(dig1ap), check DigStatus(ch1)=Idle,(ch2)=Armed\nDSP_CSR.OVR bit should be cleared for ch1, still set for ch2", 1);

    VERBOSE(DSP.Initialize(awg1ap));
    // check awg1 is stopped and all status bits are cleared
    FillExpectStatus(statusAwgM1D, allAwgPins, ResetValue, allAwgPins, ResetValue);
    FillExpectStatus(statusAwgexpectedM1D, allAwgPins, Running, awg1, Idle);
    VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, allAwgPins, statusAwgM1D, statusAwgexpectedM1D));
    VERBOSE_CHECK(checkEqual(allAwgPins, statusAwgexpectedM1D, statusAwgM1D));
    BREAKPOINT("AfterTest","[2] After Initialize(awg1ap), check AwgStatus(ch1)=Idle,(ch2)=Running\nSRC_CSR.DDS_FREQ_OVR bit should be cleared for ch1, still set for ch2", 1);
    CHECK_REGISTER(awg1ap, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, 0x0);
    CHECK_REGISTER(awg2an, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, (isSim() ? 0x0 : 0x1));
    VERBOSE_CHECK(checkEqual(awg1ap,    false, DSP.ReadOverrangeFlag(awg1ap)));
    VERBOSE_CHECK(checkEqual(awg2an, !isSim(), DSP.ReadOverrangeFlag(awg2an)));
  
    VERBOSE(DSP.Initialize(allDigPins));
    VERBOSE(DSP.Initialize(allAwgPins));
    // check all are stopped and all status bits are cleared
    FillExpectStatus(statusAwgM1D, allAwgPins, ResetValue, allAwgPins, ResetValue);
    FillExpectStatus(statusDigM1D, allDigPins, ResetValue, allDigPins, ResetValue);
    FillExpectStatus(statusAwgexpectedM1D, allAwgPins, Idle, allAwgPins, Idle);
    FillExpectStatus(statusDigexpectedM1D, allDigPins, Idle, allDigPins, Idle);
    VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allAwgPins, statusAwgM1D, statusAwgexpectedM1D));
    VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, allDigPins, statusDigM1D, statusDigexpectedM1D));
    VERBOSE_CHECK(checkEqual(allAwgPins, statusAwgexpectedM1D, statusAwgM1D));
    VERBOSE_CHECK(checkEqual(allDigPins, statusDigexpectedM1D, statusDigM1D));
    CHECK_REGISTER(allAwgPins, SRC_CSR, SRC_CSR_DDS_FREQ_OVR, SRC_CSR_DDS_FREQ_OVR_OFFSET, 0x0);
    CHECK_REGISTER(allDigPins, DSP_CSR, DSP_CSR_OVR, DSP_CSR_OVR_OFFSET, 0x0);
    VERBOSE_CHECK(checkEqual(pinsAll, false, DSP.ReadOverrangeFlag(pinsAll)));
    BREAKPOINT("AfterTest","[4] After Initialize(allPins), check AwgStatus=Idle,DigStatus=Idle", 1);
  
    VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_START));
    VERBOSE(DSP.DisconnectTrigger(pinsAll, DSP_TRIGGER_NEXT));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigAwgNext));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigDigStart));
    VERBOSE(SYS.DisconnectSyncRef(pinTrigDigNext));
    VERBOSE(DSP.DeleteAllSequences());
    VERBOSE(DSP.DeleteAllWaveforms());
}

// Test Bus Sequence
unsigned long long getTuningWord(double const sampleClk)
{
    double freq(sampleClk / (sampleClk <= 230e6 ? 1.0 : 2.0)); // SDR/DDR
        return (freq * (1 << 18));
}

unsigned long long getMultiplierWord(double const sampleClk)
{
    return (sampleClk <= 230e6 ? 0x0A : (sampleClk <= 300e6 ? 0x29 : 0x19));
}

TEST(Test_BusSequenceDspAwg)
{
    PrintTestName();

    // Set awgDebugFlags to 0x1 so that source calibration is NOT applied for this test
    // This allows us to verify that amplitude gets programmed correctly into SRC_TONE_SEQ without correction
    Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x1"));
  
    const char *stringVoidValue ("");
    bool isTimedOut(false);
    const double epsilon(1e-9);
    VERBOSE(SEQ.SetTimeout(0.5));
    UnitTestSetupObjects setupObjects("SyncTableShared");
    //                                      for connect       everything else  PinML?     Subtest
    vector<BusSequenceTestStruct> tests = { {"awg1ap",              "awg1ap",  false } ,  // 1
                                            {"awg1ap+awg2ap",   "allAwgPins",   true } }; // 2
  
    // -----------------------------
    // protect against hot switching
    DSP.Stop(awg1ap2an);
    DSP.SetCommonModeOffset(awg1ap2an, 0.0);
    DSP.SetStaticDCOutput(awg1ap2an, 0.0);
    TIME.WaitForAllDelays();
  
    for (int ii(0); ii < tests.size(); ++ii) {
        PinML pinsConnect(tests[ii].connectPins);
        PinML pins(tests[ii].otherPins);
        std::ostringstream stm;
        stm << "Subtest " << (ii+1) << " of " << tests.size() << (tests[ii].multipin ? ": PinML" : ": PinM") << ", " << tests[ii].otherPins;
        subTestHeader(stm.str().c_str(), 2);
  
        // Validate the number of pins in test
        if (tests[ii].multipin == true) {
            if ((pinsConnect.GetNumPins() <= 1) && (verboseLevel() >= 1))
                std::cout << "----- WARNING: MultiPin is set to true but there is only one (or 0) pins in " << tests[ii].connectPins << ". -----\n";
            if ((pinsConnect.GetNumPins() > 2) && (verboseLevel() >= 1))
                std::cout << "----- WARNING: " << tests[ii].connectPins << " has " << pinsConnect.GetNumPins() << " but the test is written to only test two pins. -----\n";
        }
  
        VERBOSE(DSP.SetDUTImpedance(allDigPins, 50.0)); // for disconnect

        // -----------------------------------------------------------
        // Connect
        subTestHeader("Connect", 3);
        // Define previous state (connect then disconnect to confirm no connection)
        if (isSim()) VERBOSE(DSP.Connect(pinsConnect, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_TO_DUT, true));
        if (isSim()) VERBOSE(DSP.Connect(pinsConnect, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_LOOPBACK, true));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("ConnectTest"));
        VERBOSE(DSP.Connect(pinsConnect, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE(SEQ.Start("ConnectTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_TO_DUT, true));
  
        // -----------------------------------------------------------
        // Disconnect
        subTestHeader("Disconnect", 3);
        // Define previous state
        VERBOSE(DSP.Connect(pinsConnect, DSP_LOOPBACK, DSP_MODE_SE));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_LOOPBACK)));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DisconnectTest"));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_LOOPBACK, true));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_LOOPBACK)));
        VERBOSE(SEQ.Start("DisconnectTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_LOOPBACK)));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_LOOPBACK, true));
  
        // -----------------------------------------------------------
        // Offset Mode
        subTestHeader("Offset Mode", 3);
        // Define previous state
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND));
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins)));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("OffsetModeTest"));
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins)));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
        VERBOSE(SEQ.Start("OffsetModeTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(pins)));
        if (!isSim()) CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 1);
  
        // -----------------------------------------------------------
        // Common Mode Offset
        subTestHeader("Common Mode Offset", 3);
        // Define previous state
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
        VERBOSE(DSP.SetCommonModeOffset(pins, 0.0));
        VERBOSE_CHECK(checkClose(pins, 0.0, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("CommonModeOffsetTest"));
        VERBOSE(DSP.SetCommonModeOffset(pins, 1.0));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, 0.0, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, 0x0);
        VERBOSE(SEQ.Start("CommonModeOffsetTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkClose(pins, 1.0, DSP.GetCommonModeOffset(pins), epsilon));
        if (!isSim()) CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, (1.0 / SRC_VCM_DAC_REF1_VAL_LSB));
  
        // -----------------------------------------------------------
        // Start Trigger
        subTestHeader("Start Trigger", 3);
        // Define previous state
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("StartTriggerTest"));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
        VERBOSE(SEQ.Start("StartTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        if (!isSim()) CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
  
        // -----------------------------------------------------------
        // Next Trigger
        subTestHeader("Next Trigger", 3);
        // Define previous state
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("NextTriggerTest"));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_NEXT, "SyncRefAwgNextShared", DSP_TRIGGER_RISING));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
        VERBOSE(SEQ.Start("NextTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        if (!isSim()) CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_NEXT));
  
        // -----------------------------------------------------------
        // Start Trigger Disconnect
        subTestHeader("Disconnect Start Trigger", 3);
        // Define previous state
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRefAwgStartShared", DSP_TRIGGER_RISING));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DisconnectStartTriggerTest"));
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x1);
        VERBOSE(SEQ.Start("DisconnectStartTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        if (!isSim()) CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 0x0);
  
        // -----------------------------------------------------------
        // Next Trigger Disconnect
        subTestHeader("Disconnect Next Trigger", 3);
        // Define previous state
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_NEXT, "SyncRefAwgNextShared", DSP_TRIGGER_RISING));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DisconnectNextTriggerTest"));
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_NEXT));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x1);
        VERBOSE(SEQ.Start("DisconnectNextTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        if (!isSim()) CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 0x0);
  
        // -----------------------------------------------------------
        // Trigger Delay
        subTestHeader("Trigger Delay", 3);
        // Define previous state
        VERBOSE(DSP.SetTriggerDelay(pins, 0.0));
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0);
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // next ch2
            }
        }
        // Begin recording
        VERBOSE(SEQ.BeginRecording("TriggerDelayTest"));
        VERBOSE(DSP.SetTriggerDelay(pins, 10e-6));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0);
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0); // next ch2
            }
        }
        VERBOSE(SEQ.Start("TriggerDelayTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) {
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0);
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch1
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch1
                if (tests[ii].multipin == true) {
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
                }
            }
        }
  
        // -----------------------------------------------------------
        // DUT Impedance
        subTestHeader("DUT Impedance", 3);
        // Define previous state
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
        VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DUTImpedanceTest"));
        VERBOSE(DSP.SetDUTImpedance(pins, 50.0));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE(SEQ.Start("DUTImpedanceTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkClose(pins, 50.0, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
  
        // -----------------------------------------------------------
        // AWG Prepare - Waveform
        subTestHeader("AWG Prepare - Waveform", 3);
        // Define previous state
        VERBOSE(DSP.DefineSineWaveform("MyDataSeqWaveform", pins, 0.1, 0.12, 100e6, 0.6, 1000));
        VERBOSE(DSP.SetCommonModeOffset(pins, 1.0));
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
        VERBOSE(DSP.Select("MyDataSeqWaveform", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE_CHECK(checkClose(pins, 0.1, DSP.GetRange("MyDataSeqWaveform", pins), epsilon));
        CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);
        CHECK_REGISTER(pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  convertDouble2Int(0.12 , SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, convertDouble2Int(1.0 , SRC_VCM_DAC_REF1_VAL_LSB));
        unsigned int ampVal = convertDouble2Int((0.1 * 10), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *10 because range is 0.1
        unsigned int phaseVal = convertDouble2Int(0.6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(100e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        // Now change DUT Impedance
        VERBOSE(DSP.SetDUTImpedance(pins, 50.0));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("PrepareWaveformTest"));
        VERBOSE(DSP.Select("MyDataSeqWaveform", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, 0.1, DSP.GetRange("MyDataSeqWaveform", pins), epsilon));
        CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);
        CHECK_REGISTER(pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  convertDouble2Int(0.12, SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, convertDouble2Int(1.0, SRC_VCM_DAC_REF1_VAL_LSB));
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(100e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        VERBOSE(SEQ.Start("PrepareWaveformTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkClose(pins, 0.25, DSP.GetRange("MyDataSeqWaveform", pins), epsilon));
        if (!isSim()) {
            CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1);
            CHECK_REGISTER(pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  convertDouble2Int((0.12 * 2), SRC_VOS_DAC_REF_VAL_LSB));
            CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, convertDouble2Int((1.00 * 2), SRC_VCM_DAC_REF1_VAL_LSB));
            ampVal = convertDouble2Int((0.1 * 2 * 2), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *2 for 0.5 range, *2 for 50ohm impedance
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0);
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(100e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
            }
        }
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform"));
  
        // -----------------------------------------------------------
        // AWG Prepare - Sequence
        subTestHeader("AWG Prepare - Sequence", 3);
        // Define previous state
        VERBOSE(DSP.DefineSequence("MyDataSeqSequence", pins));
        VERBOSE(DSP.DefineSineWaveform("MyDataSeqWaveform1", pins, 0.1, 0.12, 100e6, 0.6, 1000));
        VERBOSE(DSP.DefineSineWaveform("MyDataSeqWaveform2", pins, 0.06, 0.12, 110e6, 0.7, 1000));
        VERBOSE(DSP.DefineSineWaveform("MyDataSeqWaveform3", pins, 0.07, 0.12, 130e6, 0.8, 1000));
        VERBOSE(DSP.AddWavelet("MyDataSeqSequence", DSPSequenceSetupStruct("Wavelet1", "MyDataSeqWaveform1")));
        VERBOSE(DSP.AddWavelet("MyDataSeqSequence", DSPSequenceSetupStruct("Wavelet2", "MyDataSeqWaveform2")));
        VERBOSE(DSP.AddWavelet("MyDataSeqSequence", DSPSequenceSetupStruct("Wavelet3", "MyDataSeqWaveform3")));
        VERBOSE(DSP.SetCommonModeOffset(pins, 1.0));
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
        VERBOSE(DSP.Select("MyDataSeqSequence", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE_CHECK(checkClose(pins, 0.1, DSP.GetRange("MyDataSeqSequence", pins), epsilon));
        CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);
        CHECK_REGISTER(pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  convertDouble2Int(0.12, SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, convertDouble2Int(1.0, SRC_VCM_DAC_REF1_VAL_LSB));
        ampVal = convertDouble2Int((0.1 * 10), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *10 because range is 0.1
        phaseVal = convertDouble2Int(0.6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(100e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        ampVal = convertDouble2Int((0.06 * 10), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *10 because range is 0.1
        phaseVal = convertDouble2Int(0.7, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x2);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(110e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        ampVal = convertDouble2Int((0.07 * 10), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *10 because range is 0.1
        phaseVal = convertDouble2Int(0.8, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x4);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(130e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        // Now change DUT Impedance
        VERBOSE(DSP.SetDUTImpedance(pins, 50.0));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("PrepareSequenceTest"));
        VERBOSE(DSP.Select("MyDataSeqSequence", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, 0.1, DSP.GetRange("MyDataSeqSequence", pins), epsilon));
        CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);
        CHECK_REGISTER(pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  convertDouble2Int(0.12, SRC_VOS_DAC_REF_VAL_LSB));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, convertDouble2Int(1.0, SRC_VCM_DAC_REF1_VAL_LSB));
        ampVal = convertDouble2Int((0.1 * 10), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *10 because range is 0.1
        phaseVal = convertDouble2Int(0.6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(100e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        ampVal = convertDouble2Int((0.06 * 10), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *10 because range is 0.1
        phaseVal = convertDouble2Int(0.7, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x2);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(110e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        ampVal = convertDouble2Int((0.07 * 10), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *10 because range is 0.1
        phaseVal = convertDouble2Int(0.8, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x4);
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(130e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
            CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
        }
        VERBOSE(SEQ.Start("PrepareSequenceTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkClose(pins, 0.25, DSP.GetRange("MyDataSeqSequence", pins), epsilon));
        if (!isSim()) {
            CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x1);
            CHECK_REGISTER(pins, SRC_VOS_DAC_REF,  SRC_VOS_DAC_REF_VAL,  SRC_VOS_DAC_REF_VAL_OFFSET,  convertDouble2Int((0.12 * 2), SRC_VOS_DAC_REF_VAL_LSB));
            CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, convertDouble2Int((1.00 * 2), SRC_VCM_DAC_REF1_VAL_LSB));
            ampVal = convertDouble2Int((0.1 * 2 * 2), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *2 for 0.5 range, *2 for 50ohm impedance
            phaseVal = convertDouble2Int(0.6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x0);
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(100e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
            }
            ampVal = convertDouble2Int((0.06 * 2 * 2), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *2 for 0.5 range, *2 for 50ohm impedance
            phaseVal = convertDouble2Int(0.7, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x2);
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(110e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
            }
            ampVal = convertDouble2Int((0.07 * 2 * 2), SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_ASF]); // *2 for 0.5 range, *2 for 50ohm impedance
            phaseVal = convertDouble2Int(0.8, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_POW]);
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, SRC_TONE_SEQ_P, SRC_TONE_SEQ_P_ADDR, 0x0, 0x4);
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, (unsigned int)(convertDouble2Int(130e6, SRC_TONE_SEQ_DATA_LSB_arr[SRC_TONE_SEQ_DATA_LSB_FTW])));
                CHECK_REGISTER(*piter, SRC_TONE_SEQ, 0xFFFFFFFF, 0x0, ((ampVal << SRC_TONE_SEQ_DATA_ASF_OFFSET) & SRC_TONE_SEQ_DATA_ASF_MASK) | (phaseVal & SRC_TONE_SEQ_DATA_POW_MASK));
            }
        }
        VERBOSE(DSP.DeleteSequence("MyDataSeqSequence"));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform1"));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform2"));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform3"));

        // -----------------------------------------------------------
        // Start
        subTestHeader("AWG Start", 3);
        // Define previous state
        StringM1D statusAwgM1D(pins.GetNumPins(), ResetValue), statusAwgexpectedM1D(pins.GetNumPins(), Idle);
        VERBOSE(DSP.DefineSineWaveform("MyDataSeqStartWaveform", pins, 0.1, 0.0, 100e6, 0.0, 1000));
        VERBOSE(DSP.Select("MyDataSeqStartWaveform", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, pins, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(pins, statusAwgexpectedM1D, statusAwgM1D)); // Idle
        // Begin recording
        VERBOSE(SEQ.BeginRecording("StartTest"));
        VERBOSE(DSP.Start(pins));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        FillExpectStatus(statusAwgM1D, pins, ResetValue, pins, ResetValue);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, pins, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(pins, statusAwgexpectedM1D, statusAwgM1D)); // Idle
        VERBOSE(SEQ.Start("StartTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        FillExpectStatus(statusAwgM1D, pins, ResetValue, pins, ResetValue);
        FillExpectStatus(statusAwgexpectedM1D, pins, Running, pins, Running);
        VERBOSE(propMgrAwg->ReadProperty(UTL_DSP_PR_STATUS, pins, statusAwgM1D, statusAwgexpectedM1D));
        VERBOSE_CHECK(checkEqual(pins, statusAwgexpectedM1D, statusAwgM1D)); // Running
        VERBOSE(DSP.Stop(pins));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqStartWaveform"));
  
        // -----------------------------------------------------------
        // Static DC Output
        subTestHeader("AWG Static DC Output", 3);
        // Define previous state
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
        VERBOSE(DSP.SetStaticDCOutput(pins, 0.0));
        CHECK_REGISTER(pins, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("StaticDCOutputTest"));
        VERBOSE(DSP.SetStaticDCOutput(pins, 0.12));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        CHECK_REGISTER(pins, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, 0x0);
        VERBOSE(SEQ.Start("StaticDCOutputTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) CHECK_REGISTER(pins, SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL, SRC_VOS_DAC_REF_VAL_OFFSET, convertDouble2Int(0.12, SRC_VOS_DAC_REF_VAL_LSB));
  
        // -----------------------------------------------------------
        // Initialize
        subTestHeader("Initialize", 3);
        // Define previous state
        VERBOSE(DSP.DefineSineWaveform("MyInitializedWaveform", pins, 0.1, 0, 100e6, 10, 1000));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRefAwgStartShared"));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_NEXT, "SyncRefAwgNextShared"));
        VERBOSE(DSP.Connect(pinsConnect, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL));
        VERBOSE(DSP.SetCommonModeOffset(pins, -0.5));
        VERBOSE(DSP.SetTriggerDelay(pins, 10e-6));
        VERBOSE(DSP.SetRange("MyInitializedWaveform", 0.1));
        VERBOSE(DSP.Select("MyInitializedWaveform", pins));
        VERBOSE(DSP.Prepare());
  
        // Verify the properties were updated correctly
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pinsConnect, DSP_MODE_DIFF, DSP.GetConnectMode(pinsConnect, DSP_TO_DUT)));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(pins)));
        VERBOSE_CHECK(checkClose(pins, -0.5, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkClose(pins, 10e-6, DSP.GetTriggerDelay(pins), epsilon));
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0); // specify ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
            }
        }
        VERBOSE_CHECK(checkClose(pins, 0.1, DSP.GetRange("MyInitializedWaveform", pins), epsilon));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, 0xF060);
        VERBOSE_CHECK("SyncRefAwgStartShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK("SyncRefAwgNextShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 1);
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 1);
        CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);
  
        // Begin recording
        VERBOSE(SEQ.BeginRecording("InitializeTest"));
        VERBOSE(DSP.Initialize(pins));
        VERBOSE(SEQ.EndRecording());
  
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pinsConnect, DSP_MODE_DIFF, DSP.GetConnectMode(pinsConnect, DSP_TO_DUT)));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(pins)));
        VERBOSE_CHECK(checkClose(pins, -0.5, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkClose(pins, 10e-6, DSP.GetTriggerDelay(pins), epsilon));
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0); // specify ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
            }
        }
        VERBOSE_CHECK(checkClose(pins, 0.1, DSP.GetRange("MyInitializedWaveform", pins), epsilon));
        CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, 0xF060);
        VERBOSE_CHECK("SyncRefAwgStartShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK("SyncRefAwgNextShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, 1);
        CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, 1);
        CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x0);
  
        VERBOSE(SEQ.Start("InitializeTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pinsConnect, DSP_MODE_SE, DSP.GetConnectMode(pinsConnect, DSP_TO_DUT)));
        if (!isSim()) CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkClose(pins, 50.0, DSP.GetDUTImpedance(pins), epsilon));
        if (!isSim()) VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins)));
        VERBOSE_CHECK(checkClose(pins, 0.0, DSP.GetCommonModeOffset(pins), epsilon));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK(stringVoidValue == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK(stringVoidValue == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_NEXT));
        if (!isSim()) {
            VERBOSE_CHECK (checkClose(pins, 0.0, DSP.GetTriggerDelay(pins), epsilon));
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x0); // specify ch1
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch1
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch1
                if (tests[ii].multipin == true) {
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch2
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch2
                }
            }
            VERBOSE_CHECK(checkClose(pins, 0.5, DSP.GetRange("MyInitializedWaveform", pins), epsilon));
            CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
  
            CHECK_REGISTER(pins, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF1_VAL, SRC_VCM_DAC_REF1_VAL_OFFSET, SRC_VCM_DAC_REF1_VAL_RESET);
            CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_START_EN, SRC_CSR_BP_START_EN_OFFSET, SRC_CSR_BP_START_EN_RESET);
            CHECK_REGISTER(pins, SRC_CSR, SRC_CSR_BP_NEXT_EN, SRC_CSR_BP_NEXT_EN_OFFSET, SRC_CSR_BP_NEXT_EN_RESET);
            CHECK_REGISTER(pins, SRC_REL, SRC_REL_RNG_SEL, SRC_REL_RNG_SEL_OFFSET, 0x2); // 0x2 = 0b10 = Bypass/no attenuation
        }
        VERBOSE(DSP.DeleteWaveform("MyInitializedWaveform"));
        VERBOSE(SEQ.DeleteAll());
    }
    // Reset awgDebugFlags to 0 so that calibration is applied for subsequent tests
    VERBOSE (cap->setS("Hw.PRISM.AWG.execCmd", "awgDebugFlags=0x0"));
}

TEST(Test_BusSequenceDspDig)
{
    PrintTestName();
  
    const char *stringVoidValue ("");
    UnitTestSetupObjects setupObjects("SyncTableShared");
    VERBOSE(SEQ.SetTimeout(0.5));
    bool isTimedOut(false);
    const double epsilon(1e-9);
  
    //                                       for connect      everything else   PinML?    Subtest
    vector<BusSequenceTestStruct> tests = { {"dig1ap",              "dig1ap",  false } ,  // 1
                                            {"dig1ap+dig2ap",   "allDigPins",   true } }; // 2
  
    // -----------------------------
    // protect against hot switching
    DSP.Stop(dig1ap2an);
    DSP.SetCommonModeOffset(dig1ap2an, 0.0);
    TIME.WaitForAllDelays();
  
    for (int ii(0); ii < tests.size(); ++ii) {
        PinML pinsConnect(tests[ii].connectPins);
        PinML pins(tests[ii].otherPins);
        std::ostringstream stm;
        stm << "Subtest " << (ii+1) << " of " << tests.size() << (tests[ii].multipin ? ": PinML" : ": PinM") << ", " << tests[ii].otherPins;
        subTestHeader(stm.str().c_str(), 2);
  
        // Validate the number of pins in test
        if (tests[ii].multipin == true) {
            if ((pinsConnect.GetNumPins() <= 1) && (verboseLevel() >= 1))
                std::cout << "----- WARNING: MultiPin is set to true but there is only one (or 0) pins in " << tests[ii].connectPins << ". -----\n";
            if ((pinsConnect.GetNumPins() > 2) && (verboseLevel() >= 1))
                std::cout << "----- WARNING: " << tests[ii].connectPins << " has " << pinsConnect.GetNumPins() << " but the test is written to only test two pins. -----\n";
        }

        VERBOSE(DSP.SetDUTImpedance(pins, 50.0)); // protect disconnect
        VERBOSE(DSP.Connect("awg1ap+awg2ap", DSP_LOOPBACK, DSP_MODE_SE));
  
        // -----------------------------------------------------------
        // Connect
        subTestHeader("DIG Connect", 3);
        // Define previous state (connect then disconnect to confirm no connection)
        if (isSim()) VERBOSE(DSP.Connect(pinsConnect, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_TO_DUT, true));
        if (isSim()) VERBOSE(DSP.Connect(pinsConnect, DSP_LOOPBACK, DSP_MODE_SE));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_LOOPBACK, true));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("ConnectTest"));
        VERBOSE(DSP.Connect(pinsConnect, DSP_TO_DUT, DSP_MODE_SE));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE(SEQ.Start("ConnectTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0x9);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_TO_DUT, true));
  
        // -----------------------------------------------------------
        // Disconnect
        subTestHeader("DIG Disconnect", 3);
        // Define previous state
        VERBOSE(DSP.Connect(pinsConnect, DSP_LOOPBACK, DSP_MODE_SE));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_LOOPBACK)));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DisconnectTest"));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_LOOPBACK, true));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xB);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_LOOPBACK)));
        VERBOSE(SEQ.Start("DisconnectTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_LOOPBACK)));
        VERBOSE(DSP.Disconnect(pinsConnect, DSP_LOOPBACK, true));
  
        // -----------------------------------------------------------
        // Offset Mode
        subTestHeader("Offset Mode", 3);
        // Define previous state
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND));
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins)));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
        VERBOSE(DSP.SetCommonModeOffset(pins, 0.0));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("OffsetModeTest"));
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins)));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
        VERBOSE(SEQ.Start("OffsetModeTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(pins)));
        if (!isSim()) CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 1);
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND));
  
        // -----------------------------------------------------------
        // Common Mode Offset
        subTestHeader("Common Mode Offset", 3);
        // Define previous state
        VERBOSE(DSP.SetCommonModeOffset(pins, 0.0));
        VERBOSE_CHECK(checkClose(pins, 0.0, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("CommonModeOffsetTest"));
        VERBOSE(DSP.SetCommonModeOffset(pins, 1.0));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, 0.0, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, 0x0);
        VERBOSE(SEQ.Start("CommonModeOffsetTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkClose(pins, 1.0, DSP.GetCommonModeOffset(pins), epsilon));
        if (!isSim()) CHECK_REGISTER(pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, (1.0 / DIG_VCM_DAC_REF1_VAL_LSB));
        VERBOSE(DSP.SetCommonModeOffset(pins, 0.0));
 
        // -----------------------------------------------------------
        // Start Trigger
        subTestHeader("Start Trigger", 3);
        // Define previous state
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("StartTriggerTest"));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins,   EVENT,      EVENT_START_EN,      EVENT_START_EN_OFFSET, 0x0);
        VERBOSE(SEQ.Start("StartTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        if (!isSim()) CHECK_REGISTER(pins,   EVENT,      EVENT_START_EN,      EVENT_START_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
  
        // -----------------------------------------------------------
        // Next Trigger
        subTestHeader("Next Trigger", 3);
        // Define previous state
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_NEXT));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins,   EVENT,      EVENT_NEXT_EN,      EVENT_NEXT_EN_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("NextTriggerTest"));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_NEXT, "SyncRefDigNextShared", DSP_TRIGGER_RISING));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins,   EVENT,      EVENT_NEXT_EN,      EVENT_NEXT_EN_OFFSET, 0x0);
        VERBOSE(SEQ.Start("NextTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        if (!isSim()) CHECK_REGISTER(pins,   EVENT,      EVENT_NEXT_EN,      EVENT_NEXT_EN_OFFSET, 0x1);
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_NEXT));
  
        // -----------------------------------------------------------
        // Start Trigger Disconnect
        subTestHeader("Disconnect Start Trigger", 3);
        // Define previous state
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins,   EVENT,      EVENT_START_EN,      EVENT_START_EN_OFFSET, 0x1);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DisconnectStartTriggerTest"));
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        CHECK_REGISTER(pins,   EVENT,      EVENT_START_EN,      EVENT_START_EN_OFFSET, 0x1);
        VERBOSE(SEQ.Start("DisconnectStartTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        if (!isSim()) CHECK_REGISTER(pins,   EVENT,      EVENT_START_EN,      EVENT_START_EN_OFFSET, 0x0);
  
        // -----------------------------------------------------------
        // Next Trigger Disconnect
        subTestHeader("Disconnect Next Trigger", 3);
        // Define previous state
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_NEXT, "SyncRefDigNextShared", DSP_TRIGGER_RISING));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins,   EVENT,      EVENT_NEXT_EN,      EVENT_NEXT_EN_OFFSET, 0x1);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DisconnectNextTriggerTest"));
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_NEXT));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        CHECK_REGISTER(pins,   EVENT,      EVENT_NEXT_EN,      EVENT_NEXT_EN_OFFSET, 0x1);
        VERBOSE(SEQ.Start("DisconnectNextTriggerTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        if (!isSim()) CHECK_REGISTER(pins,   EVENT,      EVENT_NEXT_EN,      EVENT_NEXT_EN_OFFSET, 0x0);
  
        // -----------------------------------------------------------
        // Trigger Delay
        subTestHeader("Trigger Delay", 3);
        // Define previous state
        VERBOSE(DSP.SetTriggerDelay(pins, 0.0));
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4);
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch2
            }
        }
        // Begin recording
        VERBOSE(SEQ.BeginRecording("TriggerDelayTest"));
        VERBOSE(DSP.SetTriggerDelay(pins, 10e-6));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4);
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch2
            }
        }
        VERBOSE(SEQ.Start("TriggerDelayTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) {
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4);
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch1
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch1
                if (tests[ii].multipin == true) {
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
                }
            }
        }
        VERBOSE(DSP.SetTriggerDelay(pins, 0.0));
  
        // -----------------------------------------------------------
        // DUT Impedance
        subTestHeader("DUT Impedance", 3);
        // Define previous state
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));
        VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("DUTImpedanceTest"));
        VERBOSE(DSP.SetDUTImpedance(pins, 50.0));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE(SEQ.Start("DUTImpedanceTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkClose(pins, 50.0, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE(DSP.SetDUTImpedance(pins, DBL_MAX));

 #ifdef SPR177633_FIXED 
 /* DSP.Prepare for DIGPRISM is not supported under data sequencer. If SPR177633 is fixed, support Prepare for bus sequence and put this test back in. */
        // -----------------------------------------------------------
        // DIG Prepare - Waveform
        subTestHeader("DIG Prepare - Waveform", 3);
        // Define previous state
        VERBOSE(DSP.DefineWaveform("MyDataSeqWaveform", pins));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform", 1000));
        VERBOSE(DSP.SetSampleRate("MyDataSeqWaveform", 300e6));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform", 1));
        VERBOSE(DSP.SetRange("MyDataSeqWaveform", 0.2));
        VERBOSE(DSP.Select("MyDataSeqWaveform", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE_CHECK(checkClose(pins, 0.2, DSP.GetRange("MyDataSeqWaveform", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 300e6, DSP.GetSampleRate("MyDataSeqWaveform", pins), epsilon));
        CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3);
        CHECK_REGISTER(pins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 1-1);
        CHECK_REGISTER(pins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 1000);
        regWrite(pins, DDSINST, DDSINST_INST_WE, DDSINST_INST | DDSINST_RW, 0x0, (1 << DDSINST_RW_OFFSET) | 0x14);
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, getTuningWord(300e6));
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, ((getTuningWord(300e6)) >> 32));
        CHECK_SEGMENT1_REGISTER(pins, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(300e6));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform", 5000));
        VERBOSE(DSP.SetSampleRate("MyDataSeqWaveform", 10e6));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform", 20));
        VERBOSE(DSP.SetRange("MyDataSeqWaveform", 1.0));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("PrepareWaveformTest"));
        VERBOSE(DSP.Select("MyDataSeqWaveform", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE(SEQ.EndRecording());
  
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, 0.2, DSP.GetRange("MyDataSeqWaveform", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 300e6, DSP.GetSampleRate("MyDataSeqWaveform", pins), epsilon));
        CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3);
        CHECK_REGISTER(pins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 1-1);
        CHECK_REGISTER(pins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 1000);
        regWrite(pins, DDSINST, DDSINST_INST_WE, DDSINST_INST | DDSINST_RW, 0x0, (1 << DDSINST_RW_OFFSET) | 0x14);
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, getTuningWord(300e6));
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, ((getTuningWord(300e6)) >> 32));
        CHECK_SEGMENT1_REGISTER(pins, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(300e6));
  
        VERBOSE(SEQ.Start("PrepareWaveformTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) {
            VERBOSE_CHECK(checkClose(pins, 1.0, DSP.GetRange("MyDataSeqWaveform", pins), epsilon));
            VERBOSE_CHECK(checkClose(pins, 10e6, DSP.GetSampleRate("MyDataSeqWaveform", pins), epsilon));
            CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1);
            CHECK_REGISTER(pins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 20-1);
            CHECK_REGISTER(pins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 5000);
            regWrite(pins, DDSINST, DDSINST_INST_WE, DDSINST_INST | DDSINST_RW, 0x0, (1 << DDSINST_RW_OFFSET) | 0x14);
            CHECK_SEGMENT1_REGISTER(pins, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, getTuningWord(320e6));
            CHECK_SEGMENT1_REGISTER(pins, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, ((getTuningWord(320e6)) >> 32));
            CHECK_SEGMENT1_REGISTER(pins, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(320e6));
        }
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform"));
  
        // -----------------------------------------------------------
        // DIG Prepare - Sequence
        subTestHeader("DIG Prepare - Sequence", 3);
        // Define previous state
        VERBOSE(DSP.DefineSequence("MyDataSeqSequence", pins));
        VERBOSE(DSP.DefineWaveform("MyDataSeqWaveform1", pins));
        VERBOSE(DSP.DefineWaveform("MyDataSeqWaveform2", pins));
        VERBOSE(DSP.DefineWaveform("MyDataSeqWaveform3", pins));
        VERBOSE(DSP.AddWavelet("MyDataSeqSequence", DSPSequenceSetupStruct("Wavelet1", "MyDataSeqWaveform1")));
        VERBOSE(DSP.AddWavelet("MyDataSeqSequence", DSPSequenceSetupStruct("Wavelet2", "MyDataSeqWaveform2")));
        VERBOSE(DSP.AddWavelet("MyDataSeqSequence", DSPSequenceSetupStruct("Wavelet3", "MyDataSeqWaveform3")));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform1", 1000));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform2", 1000));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform3", 1000));
        VERBOSE(DSP.SetSampleRate("MyDataSeqSequence", 300e6));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform1", 1));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform2", 1));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform3", 1));
        VERBOSE(DSP.SetRange("MyDataSeqSequence", 0.2));
        VERBOSE(DSP.Select("MyDataSeqSequence", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE_CHECK(checkClose(pins, 0.2, DSP.GetRange("MyDataSeqSequence", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 300e6, DSP.GetSampleRate("MyDataSeqSequence", pins), epsilon));
        CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3);
        CHECK_REGISTER(pins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 1-1);
        CHECK_REGISTER(pins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 1000);
        regWrite(pins, DDSINST, DDSINST_INST_WE, DDSINST_INST | DDSINST_RW, 0x0, (1 << DDSINST_RW_OFFSET) | 0x14);
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, getTuningWord(300e6));
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, ((getTuningWord(300e6)) >> 32));
        CHECK_SEGMENT1_REGISTER(pins, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(300e6));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform1", 5000));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform2", 5000));
        VERBOSE(DSP.SetPoints("MyDataSeqWaveform3", 5000));
        VERBOSE(DSP.SetSampleRate("MyDataSeqSequence", 10e6));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform1", 20));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform2", 20));
        VERBOSE(DSP.SetUTPAveraging("MyDataSeqWaveform3", 20));
        VERBOSE(DSP.SetRange("MyDataSeqSequence", 1.0));
        // Begin recording
        VERBOSE(SEQ.BeginRecording("PrepareSequenceTest"));
        VERBOSE(DSP.Select("MyDataSeqSequence", pins));
        VERBOSE(DSP.Prepare());
        VERBOSE(SEQ.EndRecording());
  
        // Before start, no change
        VERBOSE_CHECK(checkClose(pins, 0.2, DSP.GetRange("MyDataSeqSequence", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 300e6, DSP.GetSampleRate("MyDataSeqSequence", pins), epsilon));
        CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3);
        CHECK_REGISTER(pins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 1-1);
        CHECK_REGISTER(pins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 1000);
        regWrite(pins, DDSINST, DDSINST_INST_WE, DDSINST_INST | DDSINST_RW, 0x0, (1 << DDSINST_RW_OFFSET) | 0x14);
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, getTuningWord(300e6));
        CHECK_SEGMENT1_REGISTER(pins, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, ((getTuningWord(300e6)) >> 32));
        CHECK_SEGMENT1_REGISTER(pins, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(300e6));
        VERBOSE(SEQ.Start("PrepareSequenceTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) {
            VERBOSE_CHECK(checkClose(pins, 1.0, DSP.GetRange("MyDataSeqSequence", pins), epsilon));
            VERBOSE_CHECK(checkClose(pins, 10e6, DSP.GetSampleRate("MyDataSeqSequence", pins), epsilon));
            CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x1);
            CHECK_REGISTER(pins, NUM_AVG, NUM_AVG_DAT, NUM_AVG_DAT_OFFSET, 20-1);
            CHECK_REGISTER(pins, SMP_LEN, SMP_LEN_LEN, SMP_LEN_LEN_OFFSET, 5000);
            regWrite(pins, DDSINST, DDSINST_INST_WE, DDSINST_INST | DDSINST_RW, 0x0, (1 << DDSINST_RW_OFFSET) | 0x14);
            CHECK_SEGMENT1_REGISTER(pins, DDSDAT0, DDSDAT0_DAT, DDSDAT0_DAT_OFFSET, getTuningWord(320e6));
            CHECK_SEGMENT1_REGISTER(pins, DDSDAT1, DDSDAT1_DAT, DDSDAT1_DAT_OFFSET, ((getTuningWord(320e6)) >> 32));
            CHECK_SEGMENT1_REGISTER(pins, DDSSW, DDSSW_SW, DDSSW_SW_OFFSET, getMultiplierWord(320e6));
        }
        VERBOSE(DSP.DeleteSequence("MyDataSeqSequence"));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform1"));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform2"));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqWaveform3"));
#endif
        // -----------------------------------------------------------
        // Start
        subTestHeader("DIG Start", 3);
        StringM1D statusDigM1D(pins.GetNumPins(), ResetValue), statusDigexpectedM1D(pins.GetNumPins(), Idle);
        PinM pinTrigStart("trOutDigStartShared");
        VERBOSE(SYS.ConnectSyncRef(pinTrigStart, "SyncRefDigStartShared"));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRefDigStartShared", DSP_TRIGGER_RISING));
        VERBOSE(DSP.DefineWaveform("MyDataSeqStartWaveform", pins));
        VERBOSE(DSP.SetPoints("MyDataSeqStartWaveform", 1000));
        VERBOSE(DSP.SetSampleRate("MyDataSeqStartWaveform", 30e6));
        VERBOSE(DSP.Select("MyDataSeqStartWaveform", pins));
        VERBOSE(DSP.Prepare());
        // Define previous state
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, pins, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(pins, statusDigexpectedM1D, statusDigM1D)); // Idle
        // Begin recording
        VERBOSE(SEQ.BeginRecording("StartTest"));
        VERBOSE(DSP.Start(pins));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        FillExpectStatus(statusDigM1D, pins, ResetValue, pins, ResetValue);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, pins, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(pins, statusDigexpectedM1D, statusDigM1D)); // Idle
        VERBOSE(SEQ.Start("StartTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        FillExpectStatus(statusDigM1D, pins, ResetValue, pins, ResetValue);
        FillExpectStatus(statusDigexpectedM1D, pins, Armed, pins, Armed);
        VERBOSE(propMgrDig->ReadProperty(UTL_DSP_PR_STATUS, pins, statusDigM1D, statusDigexpectedM1D));
        VERBOSE_CHECK(checkEqual(pins, statusDigexpectedM1D, statusDigM1D)); // Armed
        VERBOSE(DSP.Stop(pins));
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
        VERBOSE(SYS.DisconnectSyncRef(pinTrigStart));
        VERBOSE(DSP.DeleteWaveform("MyDataSeqStartWaveform"));
  
        // -----------------------------------------------------------
        // Initialize
        subTestHeader("Initialize", 3);
        // Define previous state
        VERBOSE(DSP.DefineWaveform("MyInitializedWaveform", pins));
        VERBOSE(DSP.SetPoints("MyInitializedWaveform", 1000));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRefDigStartShared"));
        VERBOSE(DSP.ConnectTrigger(pins, DSP_TRIGGER_NEXT, "SyncRefDigNextShared"));
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND));
        VERBOSE(DSP.SetDUTImpedance(pins, 50.0)); // Hi-Z DIG with no AWG connection rails at 1V
        VERBOSE(DSP.Connect(pinsConnect, DSP_TO_DUT, DSP_MODE_DIFF));
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL));
        VERBOSE(DSP.SetCommonModeOffset(pins, 1.0));
        VERBOSE(DSP.SetTriggerDelay(pins, 10e-6));
        VERBOSE(DSP.SetRange("MyInitializedWaveform", 0.2));
        VERBOSE(DSP.SetInvalidMeasureValue(pins, 8888.8));
        VERBOSE(DSP.SetSampleRate("MyInitializedWaveform", 30e6));
        VERBOSE(DSP.SetUTPAveraging("MyInitializedWaveform", 33));
        VERBOSE(DSP.Select("MyInitializedWaveform", pins));
        VERBOSE(DSP.Prepare());
  
        // Verify the properties were updated correctly
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pinsConnect, DSP_MODE_DIFF, DSP.GetConnectMode(pinsConnect, DSP_TO_DUT)));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        //VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(pins)));
        VERBOSE_CHECK(checkClose(pins, 1.0, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkClose(pins, 10e-6, DSP.GetTriggerDelay(pins), epsilon));
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4);
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
            }
        }
        VERBOSE_CHECK(checkClose(pins, 0.2, DSP.GetRange("MyInitializedWaveform", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 30e6, DSP.GetSampleRate("MyInitializedWaveform", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 8, DSP.GetDecimationRatio(pins), epsilon));
        CHECK_REGISTER(pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, 0x1F40);
        VERBOSE_CHECK("SyncRefDigStartShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK("SyncRefDigNextShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 1);
        CHECK_REGISTER(pins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 1);
        CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3);
  
        // Begin recording
        VERBOSE(SEQ.BeginRecording("InitializeTest"));
        VERBOSE(DSP.Initialize(pins));
        VERBOSE(SEQ.EndRecording());
  
        // Before start, no change
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_ON, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pinsConnect, DSP_MODE_DIFF, DSP.GetConnectMode(pinsConnect, DSP_TO_DUT)));
        CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xD);
        //VERBOSE_CHECK(checkClose(pins, DBL_MAX, DSP.GetDUTImpedance(pins), epsilon));
        VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_INTERNAL, DSP.GetOffsetMode(pins)));
        VERBOSE_CHECK(checkClose(pins, 1.0, DSP.GetCommonModeOffset(pins), epsilon));
        CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0x1);
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK (checkClose(pins, 10e-6, DSP.GetTriggerDelay(pins), epsilon));
        for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
            regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4);
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch1
            CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch1
            if (tests[ii].multipin == true) {
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // start ch2
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x01F4); // next ch2
            }
        }
        VERBOSE_CHECK(checkClose(pins, 0.2, DSP.GetRange("MyInitializedWaveform", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 30e6, DSP.GetSampleRate("MyInitializedWaveform", pins), epsilon));
        VERBOSE_CHECK(checkClose(pins, 8, DSP.GetDecimationRatio(pins), epsilon));
        CHECK_REGISTER(pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, 0x1F40);
        VERBOSE_CHECK("SyncRefDigStartShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK("SyncRefDigNextShared" == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_NEXT));
        CHECK_REGISTER(pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 1);
        CHECK_REGISTER(pins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 1);
        CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x3);
  
        VERBOSE(SEQ.Start("InitializeTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        VERBOSE_CHECK(checkEqual(pinsConnect, CONNECT_OFF, DSP.GetConnectState(pinsConnect, DSP_TO_DUT)));
        VERBOSE_CHECK(checkEqual(pinsConnect, DSP_MODE_SE, DSP.GetConnectMode(pinsConnect, DSP_TO_DUT)));
        if (!isSim()) CHECK_REGISTER(pinsConnect, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE_CHECK(checkClose(pins, 50.0, DSP.GetDUTImpedance(pins), epsilon));
        if (!isSim()) VERBOSE_CHECK(checkEqual(pins, DSP_OFFSET_GROUND, DSP.GetOffsetMode(pins)));
        VERBOSE_CHECK(checkClose(pins, 0.0, DSP.GetCommonModeOffset(pins), epsilon));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START)));
        VERBOSE_CHECK(checkEqual(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_NEXT)));
        VERBOSE_CHECK(stringVoidValue == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK(stringVoidValue == DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_NEXT));
        if (!isSim()) {
            VERBOSE_CHECK (checkClose(pins, 0.0, DSP.GetTriggerDelay(pins), epsilon));
            for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
                regWrite(*piter, ITRG_CSR_P, ITRG_CSR_P_NUM_WE, ITRG_CSR_P_NUM, 0x0, 0x4);
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch1
                CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch1
                if (tests[ii].multipin == true) {
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // start ch2
                    CHECK_REGISTER(*piter, ITRG_CSR, ITRG_CSR_DLY, ITRG_CSR_DLY_OFFSET, 0x0); // next ch2
                }
            }
            VERBOSE_CHECK(checkClose(pins, 2.0, DSP.GetRange("MyInitializedWaveform", pins), epsilon));
            VERBOSE_CHECK(checkClose(pins, UTL_VOID_VALUE, DSP.GetSampleRate("MyInitializedWaveform", pins), epsilon));
            CHECK_REGISTER(pins, VCM_CONNECT, (VCM_CONNECT_VCM_ALT | VCM_CONNECT_VCM_CON), VCM_CONNECT_VCM_CON_OFFSET, 0);
  
            CHECK_REGISTER(pins, DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL, DIG_VCM_DAC_REF1_VAL_OFFSET, DIG_VCM_DAC_REF1_VAL_RESET);
            CHECK_REGISTER(pins, EVENT, EVENT_START_EN, EVENT_START_EN_OFFSET, 0);
            CHECK_REGISTER(pins, EVENT, EVENT_NEXT_EN, EVENT_NEXT_EN_OFFSET, 0);
            CHECK_REGISTER(pins, DIG_REL, DIG_REL_GAIN_CTL, DIG_REL_GAIN_CTL_OFFSET, 0x0);
        }
        VERBOSE(DSP.DeleteWaveform("MyInitializedWaveform"));
        VERBOSE(SEQ.DeleteAll());
    }
}

TEST(Test_BusSequenceMatrix)
{
    PrintTestName();
    bool isTimedOut(false);
    VERBOSE(SEQ.SetTimeout(0.5));
  
    //                                        AP Pin                    ALTP Pin    PinML?    Subtest
    vector<BusSequenceTestStruct> tests = { {"awg1ap",                 "awg1altp",  false } ,  // 1
                                            {"awg1ap+awg2ap", "awg1altp+awg2altp",   true } ,  // 2
                                            {"dig1ap",                 "dig1altp",  false } ,  // 3
                                            {"dig1ap+dig2ap", "dig1altp+dig2altp",   true } }; // 4
  
    // -----------------------------
    // protect against hot switching
    DSP.Stop(dsp1ap2an);
    VERBOSE(DSP.SetDUTImpedance(dig1ap2an, 50.0));
    DSP.SetCommonModeOffset(dsp1ap2an, 0.0);
    DSP.SetStaticDCOutput(awg1ap2an, 0.0);
    TIME.WaitForAllDelays();
  
    for (int ii(0); ii < tests.size(); ++ii) {
        PinML apPin(tests[ii].connectPins);
        PinML altpPin(tests[ii].otherPins);
        std::ostringstream stm;
        stm << "Subtest " << (ii+1) << " of " << tests.size() << (tests[ii].multipin ? ": PinML" : ": PinM") << ", " << tests[ii].connectPins << " & " << tests[ii].otherPins;
        subTestHeader(stm.str().c_str(), 2);
  
        // -----------------------------------------------------------
        // Connect
        subTestHeader("MATRIX Connect", 3);
        // Define previous state
        VERBOSE(MATRIX.Connect(apPin, altpPin, false));
        VERBOSE(MATRIX.Disconnect(altpPin));
        CHECK_REGISTER(apPin, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("MatrixConnectTest"));
        VERBOSE(MATRIX.Connect(apPin, altpPin, false));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        CHECK_REGISTER(apPin, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE(SEQ.Start("MatrixConnectTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) CHECK_REGISTER(apPin, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(MATRIX.Connect(apPin, altpPin, false));
        VERBOSE(MATRIX.Disconnect(altpPin));
  
        // -----------------------------------------------------------
        // Disconnect
        subTestHeader("MATRIX Disconnect", 3);
        // Define previous state
        VERBOSE(MATRIX.Connect(apPin, altpPin, false));
        CHECK_REGISTER(apPin, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        // Begin recording
        VERBOSE(SEQ.BeginRecording("MatrixDisconnectTest"));
        VERBOSE(MATRIX.Disconnect(altpPin));
        VERBOSE(SEQ.EndRecording());
        // Before start, no change
        CHECK_REGISTER(apPin, DUT_CONNECT, DUT_CONNECT_DUT_CON, DUT_CONNECT_DUT_CON_OFFSET, 0xA);
        VERBOSE(SEQ.Start("MatrixDisconnectTest"));
        isTimedOut = SEQ.Wait();
        CHECK_EQUAL(false, isTimedOut);
        if (isTimedOut) SEQ.Stop();
        // After start, updated value
        if (!isSim()) CHECK_REGISTER(apPin, DUT_CONNECT, DUT_CONNECT_DUT_CON & 0x8, DUT_CONNECT_DUT_CON_OFFSET, 0x0);
        VERBOSE(MATRIX.Connect(apPin, altpPin, false));
        VERBOSE(MATRIX.Disconnect(altpPin));
    }
}
