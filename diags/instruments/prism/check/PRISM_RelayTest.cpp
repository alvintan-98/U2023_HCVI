/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_RelayTest.cpp
//
// Purpose:
// Tests for open/close 'stuck at' faults in all of the
// relays in the internal loop path, as well as the cal bus connect
// relays.  Most tests run on all channels in parallel.  A detailed test
// strategy with block diagrams is in the PRISM DCV design document, and
// there is a spreadsheet showing which relays are involved in each
// subtest (relay_fault_isolation.xlsx).
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_RelayTest.h"
#include "config/phx_prism/PRISMGlobals.h"                      // for MAX_CHANNELS_PER_SEGMENT
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "PRISM_Check_TestID_Registry.h"                        // for PRISM_ck_Registry
#include "../common/PRISM_DiagUtil.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"                     // for get_thc_for_slot()
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismConfigSupport.h"
#include <iomanip>
#include <cmath>

#define USE_SRC_VOS_OFFSET 1
//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;
using namespace std;

// ---------------------------------------------------------------------------

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    double vos_char_param = 0.0;     // char param for source DC offset
    double asf_char_param = 0.0;     // char param for DDS amplitude scale factor, 0 <= ASF < 1.0
    double pow_char_param = 0.0;     // char param for DDS phase offset word, in radians
}

// ---------------------------------------------------------------------------

// Some tests (e.g. calRelays) depend on having two pins (a pair) available
// for testing.  This routine checks to make sure each slot has an even number
// of pins selected (per bus segment), and logs a fail if not.  Both source
// and digitizer must have an even number of pins.
//
// Return:  true if even pins, false if not.
bool PRISM_RelayTest::checkValidPins(const utl_IPinML& iPins)
{
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    bool testPassed = true;

    for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        int slot = segItr.getSlotId();
        int chan = 0;

        int awgChannels = 0;
        for (LTXC::PHX_PRISM::AwgChannelGroupIter aItr(*segItr); !aItr.atEnd(); ++aItr) {
            ++awgChannels;
            chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId((*aItr).getFirstResourceItem()) + 1;
        }
        if ((awgChannels % 2) != 0) {
            DCV::GenericDlog::DLogFailMessage(slot, chan, 0,
                "Even # AWG channels required per segment (N and N+1), odd # channels not allowed", "");
            testPassed = false;
        }

        int digChannels = 0;
        for (LTXC::PHX_PRISM::DigChannelGroupIter dItr(*segItr); !dItr.atEnd(); ++dItr) {
            ++digChannels;
            chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId((*dItr).getFirstResourceItem()) + 1;
        }
        if ((digChannels % 2) != 0) {
            DCV::GenericDlog::DLogFailMessage(slot, chan, 0,
                "Even # DIG channels required per segment (N and N+1), odd # channels not allowed", "");
            testPassed = false;
        }

        if (awgChannels != digChannels) {
            DCV::GenericDlog::DLogFailMessage(slot, chan, 0,
                "# AWG channels must equal # DIG channels per segment", "");
            testPassed = false;
        }
    } // for segItr

    return testPassed;
}

bool PRISM_RelayTest::ThcforceAndMeasure(int slot,
                                         int chan,
                                         int testID,
                                         bool measureOnSenseLines,
                                         char const *limitName,
                                         char const *comment,
                                         bool mlf_to_gnd)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    // Force 10mA from THCTL.  With a closed relay path, Vmeas should == 0,
    // because it's a short circuit.  With any relay open, Vmeas should ==
    // approx 4V, which is the THCTL Iforce rail.
    g_pmu->gate_off(slot, 1 /*thc  chan*/);
    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
    g_pmu->set_measure_mode_voltage(slot, 1, 10.0 /*vrange*/);
    int thcSlot = PRISMDcvUtil::getThctlSlot(slot);
    if (measureOnSenseLines) {
        systemThctl::SetRelay(thcSlot, "R_BHS_BHF", true);   // close K22
        systemThctl::SetRelay(thcSlot, "R_BLS_GND", true);   // close K28
    }
    g_pmu->open_relay_cal_bus(slot, 1);
    g_pmu->gate_off(slot, 1 /*thc  chan*/);
    // Workaround for bug described in SPR176184.
    g_pmu->force(slot, 1, 5.0, 5.0, -0.010 /*iforce*/, 10.0e-3 /*irange*/, DcvPmu::ForceCurrent);
    g_pmu->force(slot, 1, 5.0, 5.0, 0.010 /*iforce*/, 10.0e-3 /*irange*/, DcvPmu::ForceCurrent);
    g_pmu->close_relay_cal_bus(slot, 1);
    g_pmu->gate_on(slot, 1);
    // Wait for voltage to settle
    hwc.usDelay().wait(reg.getTag(1000).get());

    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;
    DiagSupportLib::GetTaskLimits(limitName, vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
    double vmeas = 0.0;

    if (mlf_to_gnd) {
        // Establish alternate path for the low wire of the THCtl voltmeter
        systemThctl::SetRelay(thcSlot, "O_MLF_GND_N", true);    // close K8
        systemThctl::SetRelay(thcSlot, "O_MLF_BLF_N", false);   // open K47
    }
    g_pmu->measure(slot, 1, &vmeas);
    if (isSim())
        vmeas = vexpect;

    // Dlog results
    bool testPassed = DCV::GenericDlog::DLog(
                                             testID,
                                             slot, chan,
                                             vmeas,
                                             vexpect,
                                             loLim,
                                             hiLim,
                                             DCV::DLOG_SCALE_AUTO,
                                             DCV::DLOG_UNIT_VOLT,
                                             comment);

    g_pmu->open_relay_cal_bus(slot, 1);
    g_pmu->gate_off(slot, 1 /*thc  chan*/);
    g_pmu->force(slot, 1, 0.0 /*vforce*/, 5.0, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
    g_pmu->close_relay_cal_bus(slot, 1);
    g_pmu->gate_on(slot, 1 /*thc  chan*/);
    if (mlf_to_gnd) {
        // And, restore the normal path so as not to screw up any other tests.
        systemThctl::SetRelay(thcSlot, "O_MLF_GND_N", false);   // open K8
        systemThctl::SetRelay(thcSlot, "O_MLF_BLF_N", true);    // close K47
    }
    if (measureOnSenseLines) {
        systemThctl::SetRelay(thcSlot, "R_BHS_BHF", false);    // open K22
        systemThctl::SetRelay(thcSlot, "R_BLS_GND", false);    // open K28
    }

    return testPassed;
}

// ---------------------------------------------------------------------------

bool PRISM_RelayTest::thcLoopback(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    bool testPassed = true;

    // Test backplane cal bus relays one slot at a time.  For the test
    // description, see tab "THC loopback" in relay_fault_isolation.xlsx.
    PRISMDcvUtil::forceZero(iPins);
    for (Core::SlotRsrcIter sItr(iPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        int slot = sItr.getSlotId();
        int thcSlot = PRISMDcvUtil::getThctlSlot(slot);
        using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
        using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO
        unsigned int state = 0;
        g_pmu->init(slot);

        // Open cal bus relays for all THC loopback tests.
        for (Core::SegmentRsrcIter segItr(*sItr); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(CAL_REL,  // channel N
                    (CAL_REL_CAL_LO_WE | 0) |
                    (CAL_REL_CAL_HI_WE | 0));
        }

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT;
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", true);  //
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 60,
                                                          false, "THC_Loopback_60", "THCTL HF TO LF loop closed, Vmeas on HF,LF (serial)");

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) |  // open BLF_KLF
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 61,
                                                          false, "THC_Loopback_61", "THCTL loop closed, BLF_KLF open (serial)");
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", true);  //

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT;

        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 62,
                                                          false, "THC_Loopback_62", "THCTL loop closed, BHF_KHF open (serial)");

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PLF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 63,
                                                          false, "THC_Loopback_63", "THCTL loop closed, KLF_PLF open (serial)");

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KLF_PLF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 64,
                                                          false, "THC_Loopback_64", "THCTL loop closed, KHF_PLF open (serial)");

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE) | (CALBUS_LS);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        systemThctl::SetRelay(thcSlot, "R_BLS_GND", true);    // close K28
        systemThctl::SetRelay(thcSlot, "R_BHF_BLF", true);    // close K23
        systemThctl::SetRelay(thcSlot, "O_MLF_GND_N", true);  // close K8
        systemThctl::SetRelay(thcSlot, "O_MHF_GND", true);    // close K5
        systemThctl::SetRelay(thcSlot, "O_MLF_BLF_N", false); // open K47
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);   // open K27
        systemThctl::SetRelay(thcSlot, "O_MHF_GND_N", false); // open K6
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        // Vexpect for this test is 1.0V, because of 100 ohm series resistor in
        // the sense lines.  10mA * 100ohm = 1V
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 65,
                                                          false /*measure on Sense Lines*/,
                                                          "THC_Loopback_65", "Loop BLF_KLF through BLS_KLS closed",
                                                          true /* use alternate Vmeas path */);

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 66,
                                                          false, "THC_Loopback_66", "Loop BLF_KLF through BLS_KLS open",
                                                          true /* use alternate Vmeas path */);
        systemThctl::SetRelay(thcSlot, "O_MLF_BLF_N", true);  // close K47
        systemThctl::SetRelay(thcSlot, "O_MLF_GND_N", false); // open K8
        systemThctl::SetRelay(thcSlot, "R_BHF_BLF", false);   // open K23
        systemThctl::SetRelay(thcSlot, "R_BLS_GND", false);   // open K28
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) | (CALBUS_HS) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE) ;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        systemThctl::SetRelay(thcSlot, "R_BHS_BHF", true);    // close K22
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", true);    // close K27
        // Vexpect for this test is 1.0V, because of 100ohm series resistor in the
        // sense lines.  10mA * 100ohm = 1V
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 67,
                                                          false, "THC_Loopback_67", "Loop BHF_KLF through BHS_KLS closed");

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE) ;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 71,
                                                          false, "THC_Loopback_71", "Loop BHF_KLF through BHS_KLS open");
        systemThctl::SetRelay(thcSlot, "R_BHS_BHF", false);    // open K22
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);    // open K27
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE) ;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KLF_GND_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        systemThctl::SetRelay(thcSlot, "O_MLF_GND_N", true);  // close K8
        systemThctl::SetRelay(thcSlot, "R_BHF_BLF", true);    // close K23
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 72,
                                                          false, "THC_Loopback_72", "KLF_GND closed", true);

        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 73,
                                                          false, "THC_Loopback_73", "KLF_GND open", true);

        systemThctl::SetRelay(thcSlot, "R_BHS_BHF", false);    // open K22
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);    // open K27
        systemThctl::SetRelay(thcSlot, "O_MLF_GND_N", false);  // open K8
        systemThctl::SetRelay(thcSlot, "R_BHF_BLF", false);    // open K23
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT | PRISMDcvUtil::KLF_GND_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);   // open K27
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 68,
                                                          false, "THC_Loopback_68", "THCTL HF TO LF loop closed via KHF_PHF, Vmeas on HF,LF (serial)");

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KLF_PHF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", true);  // close K27
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 69,
                                                          false, "THC_Loopback_69", "THCTL HF TO LF loop closed via KHF_PHF, Vmeas on HF,LF, KHF_PHF open (serial)");

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PHF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);
        testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, 0, 70,
                                                          false, "THC_Loopback_70", "THCTL HF TO LF loop closed via KHF_PHF, Vmeas on HF,LF, KLF_PHF open (serial)");
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);    // open K27

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(*sItr, GPIO, state);

        // Put cal bus relays back to safe state.
        for (Core::SegmentRsrcIter segItr(*sItr); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(CAL_REL,  // channel N
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
        }

    } // for sItr

    return testPassed;
}


bool PRISM_RelayTest::mems(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);

    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);

    bool testPassed = true;

    // Test ADGM1004 MEMS switches one slot at a time.  For the test
    // description, see tab "MEMS" in relay_fault_isolation.xlsx.
    PRISMDcvUtil::forceZero(iPins);
    for (Core::SlotRsrcIter sItr(iPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        int const slot = sItr.getSlotId();
        int const thcSlot = PRISMDcvUtil::getThctlSlot(slot);
        using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
        using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO
        unsigned int state = 0;
        g_pmu->init(slot);

        // Filter the src and dig pin lists to a single slot.
        ostringstream buff;
        buff << "Slot" << slot;
        Core::Resource slotRsrc(buff.str().c_str());
        digiPins.FilterToTesterBusRsrc(slotRsrc);
        srciPins.FilterToTesterBusRsrc(slotRsrc);

        // g_pmu->init() leaves THCTL VSRC in +10/-20V range (as shown in
        // TH_DC_S0CSR).  That's a problem when forcing positive current.  The
        // following puts THCTL in +20/-10V range.  See SPR 176184.
        g_pmu->force(slot, 1, 0.0 /*vforce*/, 5.0, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->close_relay_cal_bus(slot, 1);
        g_pmu->gate_on(slot, 1);
        hwc.usDelay().wait(reg.getTag(1000).get());

        // Open per-channel cal bus relays.  They should be closed only for the
        // one channel under test.
        PRISMDcvUtil::shortHfToLf(slot);
        PRISMDcvUtil::openCalRel(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        PRISMDcvUtil::openHfToLf(slot);

        // Must disconnect THCTL from cal bus before switching FV / FI mode.
        g_pmu->gate_off(slot, 1 /*thc  chan*/);
        g_pmu->open_relay_cal_bus(slot, 1);

        state =
            (CALBUS_HF_WE) | (CALBUS_HF) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) | (CALBUS_LF) |
            (CALBUS_LS_WE);
        PRISMDcvUtil::connectCalBusToBackplane(iPins, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(iPins, GPIO, state);
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", true);  //  close K27
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        PRISMDcvUtil::connectLoopback(srciPins, false /*connect*/,
                                      PRISMDcvUtil::differential, PRISMDcvUtil::awgLoop);
        utl_IPinMLIter iPinItr = digiPins.Begin();
        for (; !iPinItr.End(); ++iPinItr) {
            ostringstream comment;
            Core::Resource rsrc((*iPinItr).GetTesterBusResourceItem());
            int chan = (*iPinItr).GetBoardChannel() + 1;
            PRISMDcvUtil::setTermination((*iPinItr), PRISMDcvUtil::LoZ);
            // This is here to avoid presenting a glitch and/or hot switching
            // at the MEMS switch inputs.
            PRISMDcvUtil::shortHfToLf(slot);
            reg.setResource(rsrc);
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                      (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            PRISMDcvUtil::connectLoopback((*iPinItr), true /*connect*/,
                                          PRISMDcvUtil::sePlus, PRISMDcvUtil::digLoop);


            PRISMDcvUtil::openHfToLf(slot);
            comment.str("");
            comment << "THCTL to DIG SE+, U14_" << chan << "D closed";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 400,
                                                              false, "mems_400",
                                                              comment.str().c_str(), true);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            PRISMDcvUtil::connectLoopback((*iPinItr), false /*disconnect*/,
                                          PRISMDcvUtil::sePlus, PRISMDcvUtil::digLoop);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            comment.str("");
            comment << "THCTL to DIG SE+, U14_" << chan << "D open";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 401,
                                                              false, "mems_401",
                                                              comment.str().c_str(), true);

            reg.setResource(rsrc);
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | 0) |
                      (CAL_REL_CAL_HI_WE | 0));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
        }

        state  = PRISMDcvUtil::GPIO_DISCONNECT |
                 PRISMDcvUtil::KLF_PHF_CONNECT |
                 PRISMDcvUtil::KHF_PLF_CONNECT |
                 PRISMDcvUtil::KLF_GND_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(iPins, GPIO, state);
        iPinItr = digiPins.Begin();
        for (; !iPinItr.End(); ++iPinItr) {
            ostringstream comment;
            int chan = (*iPinItr).GetBoardChannel() + 1;
            reg.setResource((*iPinItr).GetTesterBusResourceItem());
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                      (CAL_REL_CAL_HI_WE | 0             ));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            PRISMDcvUtil::setTermination((*iPinItr), PRISMDcvUtil::LoZ);
            PRISMDcvUtil::connectLoopback((*iPinItr), true /*connect*/,
                                          PRISMDcvUtil::seMinus, PRISMDcvUtil::digLoop);
            comment.str("");
            comment << "THCTL to DIG SE-, U21_" << chan << "D closed";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 402,
                                                              false, "mems_402",
                                                              comment.str().c_str(), true);
            PRISMDcvUtil::connectLoopback((*iPinItr), false /*disconnect*/,
                                          PRISMDcvUtil::seMinus, PRISMDcvUtil::digLoop);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            comment.str("");
            comment << "THCTL to DIG SE-, U21_" << chan << "D open";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 403,
                                                              false, "mems_403",
                                                              comment.str().c_str(), true);

            reg.setResource((*iPinItr).GetTesterBusResourceItem());
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | 0) |
                      (CAL_REL_CAL_HI_WE | 0));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
        }

        PRISMDcvUtil::connectLoopback(digiPins, false /*connect*/,
                                      PRISMDcvUtil::differential, PRISMDcvUtil::digLoop);

        // The tests for the SRC side MEMS relies on the fact that the SRC
        // output amplifier has 50 ohm impedance, and is programmed to force
        // (uncalibrated) 0V.
        // 406-407 precede 404-405 in order to minimize switching.
        iPinItr = srciPins.Begin();
        for (; !iPinItr.End(); ++iPinItr) {
            ostringstream comment;
            int chan = (*iPinItr).GetBoardChannel() + 1;
            reg.setResource((*iPinItr).GetTesterBusResourceItem());
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                      (CAL_REL_CAL_HI_WE | 0             ));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            PRISMDcvUtil::setTermination((*iPinItr), PRISMDcvUtil::LoZ);
            PRISMDcvUtil::connectLoopback((*iPinItr), true /*connect*/,
                                          PRISMDcvUtil::seMinus, PRISMDcvUtil::awgLoop);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            comment.str("");
            comment << "THCTL to SRC SE-, U20_" << chan << "S closed";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 406,
                                                              false, "mems_406",
                                                              comment.str().c_str(), true);
            PRISMDcvUtil::connectLoopback((*iPinItr), false /*disconnect*/,
                                          PRISMDcvUtil::seMinus, PRISMDcvUtil::awgLoop);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            comment.str("");
            comment << "THCTL to SRC SE-, U20_" << chan << "S open";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 407,
                                                              false, "mems_407",
                                                              comment.str().c_str(), true);

            reg.setResource((*iPinItr).GetTesterBusResourceItem());
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | 0) |
                      (CAL_REL_CAL_HI_WE | 0));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
        }

        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        state |= PRISMDcvUtil::KLF_PLF_CONNECT | PRISMDcvUtil::KHF_PHF_CONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(iPins, GPIO, state);
        iPinItr = srciPins.Begin();
        for (; !iPinItr.End(); ++iPinItr) {
            ostringstream comment;
            int chan = (*iPinItr).GetBoardChannel() + 1;
            PRISMDcvUtil::setTermination((*iPinItr), PRISMDcvUtil::LoZ);
            // This is here to avoid presenting a glitch and/or hot switching
            // at the MEMS switch inputs.
            PRISMDcvUtil::shortHfToLf(slot);
            reg.setResource((*iPinItr).GetTesterBusResourceItem());
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | 0             ) |
                      (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            PRISMDcvUtil::connectLoopback((*iPinItr), true /*connect*/,
                                          PRISMDcvUtil::sePlus, PRISMDcvUtil::awgLoop);
            PRISMDcvUtil::openHfToLf(slot);
            comment.str("");
            comment << "THCTL to SRC SE+, U19_" << chan << "S closed";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 404,
                                                              false, "mems_404",
                                                              comment.str().c_str(), true);
            PRISMDcvUtil::connectLoopback((*iPinItr), false /*disconnect*/,
                                          PRISMDcvUtil::sePlus, PRISMDcvUtil::awgLoop);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            comment.str("");
            comment << "THCTL to SRC SE+, U19_" << chan << "S open";
            testPassed &= PRISM_RelayTest::ThcforceAndMeasure(slot, chan, 405,
                                                              false, "mems_405",
                                                              comment.str().c_str(), true);

            reg.setResource((*iPinItr).GetTesterBusResourceItem());
            reg.write(CAL_REL,
                      (CAL_REL_CAL_LO_WE | 0) |
                      (CAL_REL_CAL_HI_WE | 0));
            hwc.usDelay().wait(reg.getTag(settleTime).get());
        }

        state =
            (CALBUS_HF_WE) |
            (CALBUS_HS_WE) |
            (CALBUS_LF_WE) |
            (CALBUS_LS_WE) ;
        PRISMDcvUtil::connectCalBusToBackplane(iPins, CALBUS, state);
        state  = PRISMDcvUtil::GPIO_DISCONNECT;
        PRISMDcvUtil::connectCalBusToBackplane(iPins, GPIO, state);
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);  //  open K27
    } // for sItr


    return testPassed;
}

// ---------------------------------------------------------------------------

// Force a DC level from the DDS, and measure using the DIG.  Datalog the
// result.  Force comes from the even channel (evenChan), and measurement
// occurs on the odd channel (oddChan).
bool PRISM_RelayTest::DspForceAndMeasure(Core::Resource const &evenChan,
                                         Core::Resource const &oddChan,
                                         char const *digWvfm,
                                         char const *limitName,
                                         char const *comment,
                                         int  nSamples,
                                         int  &testID)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int evenPgid = (utl_PinSRec::Lookup(evenChan.getFirstResourceItem())).GetPgid();
    int oddPgid  = (utl_PinSRec::Lookup(oddChan.getFirstResourceItem())).GetPgid();
    const UTL::PinML evenPinML = UTL_GetPinMLFromPgid(evenPgid);
    const UTL::PinML oddPinML  = UTL_GetPinMLFromPgid(oddPgid);
    bool testPassed = true;

    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;
    DiagSupportLib::GetTaskLimits(limitName, vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

    DSP.Select(digWvfm, oddPinML);   // associate waveform with pins
    // Make ADC measurement, expect 0V (regardless of Hi-Z or Low-Z term setting)
    DSP.Prepare();  // Prepare may not be needed for 2nd and subsequent captures.
    {
        DSP.Stop(evenPinML);   // force 0V ASF before opening relays.
        PRISMDcvUtil::setDdsRange(UTL_GetInternalPinML(evenPinML), PRISMDcvUtil::ddsDisconnect);  // override the driver settings

        double const Voffset = vos_char_param;
        PRISMDcvUtil::setVoffset(UTL_GetInternalPinML(evenPinML), -0.25 * Voffset);
        hwc.usDelay().wait(reg.getTag(1000).get());                        // Wait for AWG to settle
    }
    DSP.Start(oddPinML);
    DSP.Wait(oddPinML);
    DSP.Stop(oddPinML);
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(1 /*NumPins*/, nSamples, vexpect);
    DSP.ReadWaveform(digWvfm, oddPinML, digData, simData[SITE_1]);

    // Avg measured results
    FloatM1D digAvg(oddPinML.GetNumPins());
    digAvg[SITE_1][0] = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);

    testPassed &= PRISMDcvUtil::DLog(
                                     /* testID    */ ++testID,
                                     /* utl_IPinML*/ UTL_GetInternalPinML(oddPinML),
                                     /* FloatS1D  */ digAvg[SITE_1],
                                     /* expected  */ vexpect,
                                     /* loLim     */ loLim,
                                     /* hiLim     */ hiLim,
                                     /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                     /* units     */ DCV::DLOG_UNIT_VOLT,
                                     /* comment   */ comment);
    PRISMDcvUtil::stopDdsTone(evenChan);

    return(testPassed);
}

// ---------------------------------------------------------------------------

// Test the per-channel cal bus relays.
// The approach here is to test these relays by connecting the SRC on channel
// N to the DIG on channel N+1.  Once that connection is established, it's a
// simple matter of forcing a voltage with the DDS SRC, and measuring with the
// DIG.
// Because the cal bus is being used (on the PRISM board, not the backplane),
// only one channel pair can be tested at a time, but multiple PRISM boards
// can be tested in parallel.
bool PRISM_RelayTest::calRelays(const utl_IPinML& iPins)
{
    const int nSamples = 4096;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    Core::Resource srcPinsRsrc(srciPins.GetFilteredTesterBusResource());

    bool status = true;

    // Set AWG VCM to 0V and DIG VCM to 0V.  Call generic driver APIs first, and
    // diag utils second, because diag utils write directly to hdw and may
    // invalidate the driver cache.
    PRISMDcvUtil::forceZero(iPins);
    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);
    DSP.SetStaticDCOutput(srcPins, 0.0);
    PRISMDcvUtil::stopDdsTone(srcPinsRsrc);
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);

    // Connect loopback path (AWG chan N to cal bus to DIG chan N+1 via MEMS
    // relays) for all selected pins.  We will test only 2 channels per board at
    // a time, but it is simplest to connect all loopback paths
    // once.
    PRISMDcvUtil::shortHfToLf(iPins);
    PRISMDcvUtil::closeCalRel(iPins);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    utl_IPinMLIter iPinItr = srciPins.Begin();
    for (; !iPinItr.End(); ++iPinItr) {
        // Connect the AWG side of the loopback only for odd channels (1,3,5,7).
        int chan = (*iPinItr).GetBoardChannel();
        if ((chan % 2) == 0) { // At the PinSRec level, channel numbers are zero-based, so 0,2,4 etc. are // AWG channels in this test setup.
            // int slot = (*iPinItr).GetBoardSlot();
            PRISMDcvUtil::connectLoopback((*iPinItr), true /*connect*/,
                                          PRISMDcvUtil::differential, PRISMDcvUtil::awgLoop);
        }
    }
    iPinItr = digiPins.Begin();
    for (; !iPinItr.End(); ++iPinItr) {
        // Connect the DIG side of the loopback only for even channels (2,4,6,8).
        int chan = (*iPinItr).GetBoardChannel();
        if ((chan % 2) == 1) {
            PRISMDcvUtil::connectLoopback((*iPinItr), true /*connect*/,
                                          PRISMDcvUtil::differential, PRISMDcvUtil::digLoop);
        }
    }
    PRISMDcvUtil::openCalRel(iPins);
    PRISMDcvUtil::openHfToLf(iPins);

    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDacOnly /*connect*/);
    PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsBypass); // 1.0V full scale
    PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsDisconnect);
    PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain1);

    StringS wvfmName = "DIGCapture";
    DSP.DefineWaveform(wvfmName, digPins);
    // Set DIG range = 2V P, gain == 1x
    DSP.SetRange(wvfmName, 2.0);
    // Max rate for PRISM is 400 MHz.  Selected rate applies to all channels per board.
    DSP.SetSampleRate(wvfmName, 400e6); // Max rate for PRISM
    DSP.SetPoints(wvfmName, nSamples);

    // Awg iter and Dig iter increment in parallel.  There is only one for loop.
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    LTXC::PHX_PRISM::DigChannelGroupIter dItr(allPinsRsrc);
    ++dItr;  // AWG starts at chan 1, DIG starts at 2
    for (LTXC::PHX_PRISM::AwgChannelGroupIter aItr(allPinsRsrc); !aItr.atEnd(); ++aItr, ++dItr) {
        // int slot = aItr.getSlotId();
        int testID = 79;
        Core::Resource evenChan((*aItr).getFirstResourceItem());   // chan N (AWG)
        // Get chan N+1 resource.  This may not always be "odd and even" as named,
        // (it could be even and odd), but the point is to connect two adjacent
        // channels via the cal relays.
        //Core::Resource oddChan(PHX_PRISM::PrismConfigSupport::getPairChannelRsrcItem((*aItr).getFirstResourceItem()));   // chan N+1 (DIG)
        Core::Resource oddChan((*dItr).getFirstResourceItem());   // chan N+1 (DIG)
        Core::Resource pairRsrc(evenChan);
        pairRsrc += oddChan;
        //const utl_PinSRec &srec = utl_PinSRec::Lookup(oddChan.getFirstResourceItem());
        int oddPgid = (utl_PinSRec::Lookup(oddChan.getFirstResourceItem())).GetPgid();
        const UTL::PinML oddPinML = UTL_GetPinMLFromPgid(oddPgid);

        // Close cal bus relays for current channel and chan N+1.
        for (Core::SegmentRsrcIter sItr(pairRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,  // channel N
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
        }
        Core::HWContext::ResourcePusher push(hwc, evenChan);  // poll only one channel
        PRISMDcvUtil::checkCalRelBusy(iPins);
#if 0
        reg.setResource(oddChan);
        cout << "read CAL_REL data = 0x" << std::hex << reg.read(CAL_REL) << std::dec << " resource = " << oddChan << endl;
        reg.setResource(evenChan);
        cout << "read CAL_REL data = 0x" << std::hex << reg.read(CAL_REL) << std::dec << " resource = " << evenChan << endl;
#endif

        status &= DspForceAndMeasure(evenChan, oddChan,
                                     wvfmName, "cal_relays_80", "SRC chan N to DIG chan N+1 via cal bus", nSamples, testID);

        // Now open 1 relay at a time and expect +/- 0.25V for the open-ckt
        // measurement.
        for (Core::SegmentRsrcIter sItr(evenChan); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | 0));  // cal HI chan N (K1) open
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        Core::HWContext::ResourcePusher push2(hwc, evenChan);
        PRISMDcvUtil::checkCalRelBusy(iPins);
        status &= DspForceAndMeasure(evenChan, oddChan,
                                     wvfmName, "cal_relays_81", "SRC chan N to DIG chan N+1 via cal bus, K1 open", nSamples, testID);

        for (Core::SegmentRsrcIter sItr(evenChan); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | 0) |  // cal LO chan N (K2) open
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
        }
        Core::HWContext::ResourcePusher push3(hwc, evenChan);
        PRISMDcvUtil::checkCalRelBusy(iPins);
        status &= DspForceAndMeasure(evenChan, oddChan,
                                     wvfmName, "cal_relays_82", "SRC chan N to DIG chan N+1 via cal bus, K2 open", nSamples, testID);
        for (Core::SegmentRsrcIter sItr(evenChan); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO));   // close K2
        }

        for (Core::SegmentRsrcIter sItr(oddChan); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | 0));  // cal HI chan N+1 (K3) open
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        Core::HWContext::ResourcePusher push4(hwc, evenChan);
        PRISMDcvUtil::checkCalRelBusy(iPins);
        status &= DspForceAndMeasure(evenChan, oddChan,
                                     wvfmName, "cal_relays_83", "SRC chan N to DIG chan N+1 via cal bus, K3 open", nSamples, testID);

        for (Core::SegmentRsrcIter sItr(oddChan); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | 0) |  // cal LO chan N+1 (K2) open
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close K3
        }
        Core::HWContext::ResourcePusher push5(hwc, evenChan);
        PRISMDcvUtil::checkCalRelBusy(iPins);
        status &= DspForceAndMeasure(evenChan, oddChan,
                                     wvfmName, "cal_relays_84", "SRC chan N to DIG chan N+1 via cal bus, K4 open", nSamples, testID);

        // Open all cal bus relays for current channel and chan N+1.
        for (Core::SegmentRsrcIter sItr(pairRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | 0) |
                    (CAL_REL_CAL_HI_WE | 0));
        };
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        // The for loop increments once, and this incr's a 2nd time, because we
        // are testing channel pairs.
        ++aItr; ++dItr;
    }  // for aItr


    // cleanup
    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDisconnect /*disconnect*/);
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::connectLoopback(iPins, false /*disconnect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);

    return status;
}

// ---------------------------------------------------------------------------

// Just like the overload below, except this assumes dig gain = 1.
bool PRISM_RelayTest::DspForceAndMeasure(const utl_IPinML& iPins,
                                         char const *wvfmName,
                                         char const *limitName,
                                         char const *comment,
                                         int  nSamples,
                                         int  testID)
{
    return DspForceAndMeasure(iPins, wvfmName, limitName, PRISMDcvUtil::gain1, comment,
                              nSamples, testID);
}

// ---------------------------------------------------------------------------

// Force a DC level from the DDS, and measure using the DIG.  Datalog the
// result.  Force and measure are both on the same channel.
bool PRISM_RelayTest::DspForceAndMeasure(const utl_IPinML& iPins,
                                         char const *wvfmName,
                                         char const *limitName,
                                         PRISMDcvUtil::digRangeType gainSelect,
                                         char const *comment,
                                         int  nSamples,
                                         int  testID)
{
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool testPassed = true;
    Core::Resource awgPinsRsrc("AWGPRISM");
    awgPinsRsrc &= allPinsRsrc;
    Core::Resource digPinsRsrc("DIGPRISM");
    digPinsRsrc &= allPinsRsrc;
    //Returns two separate PinMLs for Src and Dig pins from the input pin
    //list iPins.
    PinML awgPinML, digPinML;
    PRISMDcvUtil::getSrcDigPins(iPins, awgPinML, digPinML);

    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;
    DiagSupportLib::GetTaskLimits(limitName, vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

    //Core::Resource digRsrc(PHX_PRISM::PrismConfigSupport::getPairChannelRsrcItem(awgRsrc.getFirstResourceItem()));

    DSP.Select(wvfmName, digPinML);   // associate waveform with pins
    // Make ADC measurement, expect 0V (regardless of Hi-Z or Low-Z term setting)
    DSP.Prepare();  // Prepare may not be needed for 2nd and subsequent captures.
    // Args are frequency (0 == DC), amplitude scale factor (1.0 == full
    // scale), and phase shift.
    DSP.Stop(awgPinML);   // force 0V ASF before opening relays.
    PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::n20db);
    // Override the driver gain selections (which are applied to hdw during
    // DSP.Prepare).
    PRISMDcvUtil::setDigGain(iPins, gainSelect);
    hwc.usDelay().wait(reg.getTag(1000).get());        // Wait for AWG to settle
    DSP.Start(digPinML);
    DSP.Wait(digPinML);
    DSP.Stop(digPinML);
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(1 /*NumPins*/, nSamples, vexpect);

    for (PinMLIter pinItr(digPinML.Begin()); !pinItr.End(); ++pinItr) {
        DSP.ReadWaveform(wvfmName, (*pinItr), digData, simData[SITE_1]);

        // Avg measured results
        FloatM1D digAvg(digPinML.GetNumPins());
        digAvg[SITE_1][0] = PRISMDcvUtil::average(digData[SITE_1][0], nSamples);

        testPassed &= PRISMDcvUtil::DLog(
                                         /* testID    */ testID,
                                         /* utl_IPinML*/ UTL_GetInternalPinML(*pinItr),
                                         /* FloatS1D  */ digAvg[SITE_1],
                                         /* expected  */ vexpect,
                                         /* loLim     */ loLim,
                                         /* hiLim     */ hiLim,
                                         /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                         /* units     */ DCV::DLOG_UNIT_VOLT,
                                         /* comment   */ comment);
    }

    return(testPassed);
}

// ---------------------------------------------------------------------------

// Force a DC level from the DDS, and measure using the DIG.  Datalog the
// result.  Force and measure are both on the same channel.
bool PRISM_RelayTest::AwgForceDigMeasure(const utl_IPinML& iPins,
                                         char const *awgWvfm,
                                         char const *digWvfm,
                                         char const *limitName,
                                         PRISMDcvUtil::ddsRangeType attenSelect,
                                         char const *comment,
                                         int nSamples,
                                         double freq,
                                         double sampleRate,
                                         int testID)
{
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool testPassed = true;
    Core::Resource awgPinsRsrc("AWGPRISM");
    awgPinsRsrc &= allPinsRsrc;
    Core::Resource digPinsRsrc("DIGPRISM");
    digPinsRsrc &= allPinsRsrc;
    //Returns two separate PinMLs for Src and Dig pins from the input pin
    //list iPins.
    PinML awgPinML, digPinML;
    PRISMDcvUtil::getSrcDigPins(iPins, awgPinML, digPinML);

    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;
    DiagSupportLib::GetTaskLimits(limitName, vexpect, loLim, hiLim, 0.0, 0.0, 0.0);

    //Core::Resource digRsrc(PHX_PRISM::PrismConfigSupport::getPairChannelRsrcItem(awgRsrc.getFirstResourceItem()));

    DSP.Select(awgWvfm, awgPinML);   // associate waveform with pins
    DSP.Select(digWvfm, digPinML);
    // Make ADC measurement.
    DSP.Prepare();  // Prepare may not be needed for 2nd and subsequent captures.
    DSP.Stop(awgPinML);  // force 0V ASF before changing relay state.
    PRISMDcvUtil::setDdsRange(iPins, attenSelect);
    // Override the driver gain selections.
    DSP.Start(awgPinML);
    hwc.usDelay().wait(reg.getTag(10000).get());        // Wait for AWG to settle
    DSP.Start(digPinML);
    DSP.Wait(digPinML);
    DSP.Stop(digPinML);
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(digPinML.GetNumPins() /*NumPins*/, nSamples, vexpect);

    DSP.ReadWaveform(digWvfm, digPinML, digData, simData);
    int chan=0;
    for (PinMLIter pinItr(digPinML.Begin()); !pinItr.End(); ++pinItr, ++chan) {
        // Avg measured results
        FloatM1D digAvg(digPinML.GetNumPins());
        digAvg[SITE_1][0] = PRISMDcvUtil::average(digData[SITE_1][chan], nSamples);
        FloatM1D resultfft = MATH.DFTHarmonics(digData[SITE_1][chan], freq, sampleRate, IntS(6) /*numHarms*/);
        if (isSim())
            resultfft = digAvg;

        testPassed &= PRISMDcvUtil::DLog(
                                         /* testID    */ testID,
                                         /* utl_IPinML*/ UTL_GetInternalPinML(*pinItr),
                                         /* FloatS1D  */ resultfft[SITE_1],
                                         /* expected  */ vexpect,
                                         /* loLim     */ loLim,
                                         /* hiLim     */ hiLim,
                                         /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                         /* units     */ DCV::DLOG_UNIT_VOLT,
                                         /* comment   */ comment);
    }

    // Don't stop the AWG until after the DLog, so breakpoints will be useful.
    DSP.Stop(awgPinML);

    return(testPassed);
}

// ---------------------------------------------------------------------------

// There are two relays in the DIG VCM path, each requires a slightly
// different test strategy. In both cases, the SRC to DIG loopback path is
// used to drive a 1V DC level into the DIG.  50 ohm termination is
// used to establish connectivity with all relays closed, and asymmetric
// termination is used when the DIG VCM path relays are open.
// All channels can be tested in parallel.
bool PRISM_RelayTest::digVcmPath(const utl_IPinML& iPins)
{
    const int nSamples = 4096;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool status = true;
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::Resource awgPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource digPinsRsrc(iPins.GetFilteredTesterBusResource());
    awgPinsRsrc &= Core::Resource("AWGPRISM");
    digPinsRsrc &= Core::Resource("DIGPRISM");


    // Set AWG VCM to 0V and DIG VCM to 0V.  Call generic driver APIs first, and
    // diag utils second, because diag utils write directly to hdw and may
    // invalidate the driver cache.

    // Open all loopback and cal bus switches
    PRISMDcvUtil::forceZero(iPins);
    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);
    DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);

#if 0
        // Close all cal bus relays for current channel.
        Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
        };
        hwc.usDelay().wait(reg.getTag(settleTime).get());
#endif
        // This is here to avoid presenting a glitch and/or hot switching
        // at the MEMS switch inputs.
        PRISMDcvUtil::shortHfToLf(iPins);
        PRISMDcvUtil::closeCalRel(iPins);

    // Connect loopback path (AWG to DIG via MEMS relays) for all selected pins.
    PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);

        PRISMDcvUtil::openCalRel(iPins);
        PRISMDcvUtil::openHfToLf(iPins);
#if 0
        // Close all cal bus relays for current channel.
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | 0) |
                    (CAL_REL_CAL_HI_WE | 0));
        };
#endif


    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDacOnly  /*connect*/);
    PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsDisconnect);
    PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain1);
    PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
    hwc.usDelay() |= reg.getTag(settleTime).get();
    hwc.usDelay().wait();

    StringS wvfmName = "DIGCapture";
    DSP.DefineWaveform(wvfmName, digPins);
    // Set DIG range = 2V P, gain == 1x
    DSP.SetRange(wvfmName, 2.0);
    // Max rate for PRISM is 400 MHz.  Selected rate applies to all channels per board.
    DSP.SetSampleRate(wvfmName, 400e6);
    DSP.SetPoints(wvfmName, nSamples);

    {
        int testID = 99;

        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_100", "SRC to DIG VCM loopback, all open", nSamples, ++testID);

        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_101", "SRC to DIG VCM loopback, all closed", nSamples, ++testID);

        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termMinus);
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_102", "SRC to DIG VCM loopback, term-", nSamples, ++testID);

        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termPlus);
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_103", "SRC to DIG VCM loopback, term+", nSamples, ++testID);

        DSP.SetCommonModeOffset(digPins, 0.5);
        PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmTermBalOnly);
        // continue with PRISMDcvUtil::termPlus
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_104", "SRC to DIG VCM loopback, K7_nD open", nSamples, ++testID);
        DSP.SetCommonModeOffset(digPins, 0.0);

        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
        PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
        PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain2);
        PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsDisconnect);
        PRISMDcvUtil::setVoffset(iPins, 0.5 * 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_105", PRISMDcvUtil::gain2, "SRC to DIG VCM loopback, gain=2", nSamples, ++testID);

        PRISMDcvUtil::forceZero(iPins);
#if 0
        // TODO:  Re-enable this when we figure out why the test does not behave
        // as designed on some channels / boards.  Dave Leip offered to
        // investigate, once the large DC offsets have been resolved.
        DSP.SetCommonModeOffset(digPins, 0.5);
#else
        DSP.SetCommonModeOffset(digPins, 0.0);
#endif
        PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain5);
        PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsDisconnect);
        PRISMDcvUtil::setVoffset(iPins, 0.2 * 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_106", PRISMDcvUtil::gain5, "SRC to DIG VCM loopback, gain=5", nSamples, ++testID);
        DSP.SetCommonModeOffset(digPins, 0.0);

        // Note:  there is no test for gain=10, because there are no unique relays
        // involved.

        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain1);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termPlus);
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_107", "DIG TERM_BAL, all closed", nSamples, ++testID);

        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmDacOnly);
        DSP.SetCommonModeOffset(digPins, 0.5);
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_108", "DIG TERM_BAL, K2_nD open", nSamples, ++testID);
        DSP.SetCommonModeOffset(digPins, 0.0);

        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        // Open U19_nS, the MB_AWG_Loop_P and MB_AWG_P relays
        for (Core::SegmentRsrcIter sItr(awgPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);

            // The bit fields in DBG_DUT_CONNECT_1 do not specify "AWG" or "DIG" in
            // the name.  The selection of AWG or DIG is controlled by the testerbus
            // resource.  0-7 is AWG and 8-15 is DIG.
            unsigned int data_1 = 0;
            data_1 |= DBG_DUT_CONNECT_1_LOOP_P_WE | (0 << DBG_DUT_CONNECT_1_LOOP_P_OFFSET);
            data_1 |= DBG_DUT_CONNECT_1_MB_P_WE   | (0 << DBG_DUT_CONNECT_1_MB_P_OFFSET);
            if (data_1 != 0) {
                reg.write(DBG_DUT_CONNECT_1, data_1);
                hwc.usDelay() |= reg.getTag(settleTime).get();
                if (showDebug)
                    cout << __func__ << " rsrc = " << (*sItr) << " write DBG_DUT_CONNECT_1 = " << data_1 << endl;
            }
        }  // for sItr
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
        PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        hwc.usDelay().wait(); // Wait for all queued tag delays.
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_109", "SRC to DIG VCM loopback, U19_nS open", nSamples, ++testID);

        // Reconnect U19_nS.  Then, open U20_nS, the MB_AWG_Loop_N and MB_AWG_N
        // relays.
        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                                      PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
        for (Core::SegmentRsrcIter sItr(awgPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);

            unsigned int data_1 = 0;
            data_1 |= DBG_DUT_CONNECT_1_LOOP_N_WE | (0 << DBG_DUT_CONNECT_1_LOOP_N_OFFSET);
            data_1 |= DBG_DUT_CONNECT_1_MB_N_WE   | (0 << DBG_DUT_CONNECT_1_MB_N_OFFSET);
            if (data_1 != 0) {
                reg.write(DBG_DUT_CONNECT_1, data_1);
                hwc.usDelay() |= reg.getTag(settleTime).get();
                if (showDebug)
                    cout << __func__ << " rsrc = " << (*sItr) << " write DBG_DUT_CONNECT_1 = " << data_1 << endl;
            }
        }  // for sItr
        hwc.usDelay().wait(); // Wait for all queued tag delays.
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_110", "SRC to DIG VCM loopback, U20_nS open", nSamples, ++testID);

        // Reconnect U20_nS.  Then, open U14_nD, the MB_DIG_Loop_N and MB_DIG_N
        // relays.
        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                                      PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
        for (Core::SegmentRsrcIter sItr(digPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);

            unsigned int data_1 = 0;
            data_1 |= DBG_DUT_CONNECT_1_LOOP_P_WE | (0 << DBG_DUT_CONNECT_1_LOOP_P_OFFSET);
            data_1 |= DBG_DUT_CONNECT_1_MB_P_WE   | (0 << DBG_DUT_CONNECT_1_MB_P_OFFSET);
            if (data_1 != 0) {
                reg.write(DBG_DUT_CONNECT_1, data_1);
                hwc.usDelay() |= reg.getTag(settleTime).get();
                if (showDebug)
                    cout << __func__ << " rsrc = " << (*sItr) << " write DBG_DUT_CONNECT_1 = " << data_1 << endl;
            }
        }  // for sItr
        hwc.usDelay().wait(); // Wait for all queued tag delays.
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_111", "SRC to DIG VCM loopback, U14_nD open", nSamples, ++testID);

        // Reconnect U14_nD.  Then, open U21_nD, the MB_DIG_Loop_N and MB_DIG_N
        // relays.
        PRISMDcvUtil::forceZero(iPins);
        PRISMDcvUtil::shortHfToLf(iPins);
        PRISMDcvUtil::closeCalRel(iPins);
        hwc.usDelay() |= reg.getTag(settleTime).get();
        PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                                      PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
        for (Core::SegmentRsrcIter sItr(digPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);

            unsigned int data_1 = 0;
            data_1 |= DBG_DUT_CONNECT_1_LOOP_N_WE | (0 << DBG_DUT_CONNECT_1_LOOP_N_OFFSET);
            data_1 |= DBG_DUT_CONNECT_1_MB_N_WE   | (0 << DBG_DUT_CONNECT_1_MB_N_OFFSET);
            if (data_1 != 0) {
                reg.write(DBG_DUT_CONNECT_1, data_1);
                hwc.usDelay() |= reg.getTag(settleTime).get();
                if (showDebug)
                    cout << __func__ << " rsrc = " << (*sItr) << " write DBG_DUT_CONNECT_1 = " << data_1 << endl;
            }
        }  // for sItr
        hwc.usDelay().wait(); // Wait for all queued tag delays.
        PRISMDcvUtil::openCalRel(iPins);
        PRISMDcvUtil::openHfToLf(iPins);
        hwc.usDelay() |= reg.getTag(settleTime).get();
        PRISMDcvUtil::setVoffset(iPins, 0.25 * vos_char_param);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "dig_vcm_112", "SRC to DIG VCM loopback, U21_nD open", nSamples, ++testID);

    }

    // cleanup
    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDisconnect /*disconnect*/);
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::connectLoopback(iPins, false /*disconnect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);

    return status;
}

// ---------------------------------------------------------------------------

// Under ordinary circumstances (i.e. a differential loopback path), any
// common mode voltage from the AWG source will not be seen at the ADC,
// because the digitizer differential inputs will both see the same voltage.
// The solution is to drive the AWG source onto the SE+ loopback path, and
// leave the SE- loopback path open.  The DIG VCM DAC will drive a different
// voltage into the DIG SE- input, and the DIG will measure the difference.
// The DDS source will be programmed to drive 0V DC, and the AWG VCM DAC will
// drive a non-zero voltage, so the DIG measurements can distinguish between
// an open and closed relay.
bool PRISM_RelayTest::srcVcmPath(const utl_IPinML& iPins)
{
    const int nSamples = 4096;
    bool status = true;
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);

    // Set AWG VCM to 0.5V and DIG VCM to 0.5V.  Call generic driver APIs first,
    // and diag utils second, because diag utils write directly to hdw and may
    // invalidate the driver cache.
    PRISMDcvUtil::forceZero(iPins);

#if 0
        // Close all cal bus relays for current channel.
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
        };
        hwc.usDelay().wait(reg.getTag(settleTime).get());
#endif
    // This is here to avoid presenting a glitch and/or hot switching
    // at the MEMS switch inputs.
    PRISMDcvUtil::shortHfToLf(iPins);
    PRISMDcvUtil::closeCalRel(iPins);
    // Connect loopback path (AWG to DIG via MEMS relays) for all selected pins.
    PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
            PRISMDcvUtil::sePlus, PRISMDcvUtil::fullLoop);
    PRISMDcvUtil::openCalRel(iPins);
    PRISMDcvUtil::openHfToLf(iPins);
#if 0
        // Close all cal bus relays for current channel.
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | 0) |
                    (CAL_REL_CAL_HI_WE | 0));
        };
#endif


    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
    DSP.SetCommonModeOffset(srcPins, 0.5);
    DSP.SetCommonModeOffset(digPins, -0.5);

    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termMinus);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDacOnly /*connect*/);
    PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsDisconnect);
    PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain1);

    StringS wvfmName = "DIGCapture";
    DSP.DefineWaveform(wvfmName, digPins);
    // Set DIG range = 2V P, gain == 1x
    DSP.SetRange(wvfmName, 2.0);
    // Max rate for PRISM is 400 MHz.  Selected rate applies to all channels per board.
    DSP.SetSampleRate(wvfmName, 400e6);
    DSP.SetPoints(wvfmName, nSamples);

    {
        int testID = 199;

        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "awg_vcm_200", "SRC VCM DAC to dig via SE+, K5_nS closed", nSamples, ++testID);

        PRISMDcvUtil::forceZero(iPins);
        DSP.SetCommonModeOffset(srcPins, 0.5);
        DSP.SetCommonModeOffset(digPins, -0.5);
        PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDisconnect /*disconnect*/);
        status &= DspForceAndMeasure(iPins,
                                     wvfmName, "awg_vcm_201", "SRC VCM DAC to dig via SE+, K5_nS open", nSamples, ++testID);
    }

    // cleanup
    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDisconnect /*disconnect*/);
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::connectLoopback(iPins, false /*disconnect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);

    return status;
}

// ---------------------------------------------------------------------------

// One area where single-package fault isolation is not possible is in the DDS
// range select relays.  The range select relays (bypass, -6dB, -20dB) must be
// tested in pairs.  The connection path will be internal loopback,
// differential mode.
// The average ADC measurement should be 0.5V for the bypass path, 0.25V for
// the -6dB path, and 0.1V for the -20dB path.  If one of the attenuator
// relays is stuck open, pulldown resistors on the op-amp inputs  will force
// the op-amp output to 0V differential, so an open relay can be distinguished
// from a closed relay in the test.  When this subtest is finished, leave the
// source path in the bypass state.  A failure in these sub-tests isolates the
// hardware failure to 2 relays; bench testing is required to narrow down to 1
// relay.
bool PRISM_RelayTest::srcAttenuator(const utl_IPinML& iPins)
{
    const int nSamples = 4096;
    double freq = 1000000.0;
    double sampleRate = 400e+6;
    bool status = true;
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);

    // Set AWG VCM to 0V and DIG VCM to 0V.  Call generic driver APIs first,
    // and diag utils second, because diag utils write directly to hdw and may
    // invalidate the driver cache.
    PRISMDcvUtil::forceZero(iPins);
    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetStaticDCOutput(srcPins, 0.0);  // set the AWG offset level
    DSP.SetCommonModeOffset(srcPins, 0.0);
    DSP.SetCommonModeOffset(digPins, 0.0);

#if 0
        // Close all cal bus relays for current channel.
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
        };
        hwc.usDelay().wait(reg.getTag(settleTime).get());
#endif
        // This is here to avoid presenting a glitch and/or hot switching
        // at the MEMS switch inputs.
        PRISMDcvUtil::shortHfToLf(iPins);
        PRISMDcvUtil::closeCalRel(iPins);

    // Connect loopback path (AWG to DIG via MEMS relays) for all selected pins.
    PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);

        PRISMDcvUtil::openCalRel(iPins);
        PRISMDcvUtil::openHfToLf(iPins);
#if 0
        // Close all cal bus relays for current channel.
        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | 0) |
                    (CAL_REL_CAL_HI_WE | 0));
        };
#endif


    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    // Rich suggests connecting AWG VCM, so the DIG ADC will see a known
    // voltage (0V) when the attenuator path is open-circuit.
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDacOnly);
    PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsBypass); // 1.0V full scale
    PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain1);
    const char *sinewave   = "SineWave";
    DSP.DefineSineWaveform(sinewave, srcPins, 0.8/*Amplitude*/, 0.0 /*Offset*/,
                           freq , 0.0 /*Phase*/, UTL_VOID);
    DSP.Select(sinewave, srcPins);

    StringS digCapture = "DIGCapture";
    DSP.DefineWaveform(digCapture, digPins);
    // Set DIG range = 2V P, gain == 1x
    DSP.SetRange(digCapture, 2.0);
    // Max rate for PRISM is 400 MHz.  Selected rate applies to all channels per board.
    DSP.SetSampleRate(digCapture, sampleRate);
    DSP.SetPoints(digCapture, nSamples);

    {
        int testID = 299;

        status &= AwgForceDigMeasure(iPins,
                                     sinewave, digCapture, "src_atten_300", PRISMDcvUtil::ddsBypass, "DDS to DIG diff path, bypass", nSamples, freq, sampleRate, ++testID);

        status &= AwgForceDigMeasure(iPins,
                                     sinewave, digCapture, "src_atten_301", PRISMDcvUtil::n6db, "DDS to DIG diff path, -6dB", nSamples, freq, sampleRate, ++testID);

        // It might be necessary to change the DIG gain here in order to get an
        // accurate measurement (Vexpect = 0.1V).
        status &= AwgForceDigMeasure(iPins,
                                     sinewave, digCapture, "src_atten_302", PRISMDcvUtil::n20db, "DDS to DIG diff path, -20dB", nSamples, freq, sampleRate, ++testID);

    }

    // cleanup
    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
    PRISMDcvUtil::connectAwgVcm(iPins, PRISMDcvUtil::awgVcmDisconnect /*disconnect*/);
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::connectLoopback(iPins, false /*disconnect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
    //PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);

    return status;
}

// ---------------------------------------------------------------------------

// Test the PRISM 10MOhm Term switch at each of the "ALT" pin designations, K6_*S, K15_*S & K14_*D, K15_*D, 
// verifies proper operation of "SafeMode" operation for the ADGM1004 MEMs switch at U19_*S, U20_*S & U14_*D, U21_*D 
// of the PRISM channel card, respectively. 
bool PRISM_RelayTest::altPin(const utl_IPinML& iPins){
  PinML srcPins;
  PinML digPins;
  PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
  utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
  utl_IPinML digiPins = UTL_GetInternalPinML(digPins);

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());  
  reg.setResource(allPinsRsrc);

  int nSamples = 4096;
  double sampleRate = 400e6;
  bool testPassed(true);
  int testID = 499;
  int testIDres = 599;

  PRISMDcvUtil::connectAwgVcm(srciPins, PRISMDcvUtil::awgVcmDacOnly); // Close AWG VCM Dac
  PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect); // Close DIG VCM Dac and Term Bal Switches
  PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches

  // Iteration 0: DIG_ALT_P
  // Iteration 1: DIG_ALT_N
  // Iteration 2: SRC_ALT_P
  // Iteration 3: SRC_ALT_N
  FloatS1D open(digPins.GetNumPins());
  FloatS1D openNull(digPins.GetNumPins());
  FloatS1D close(digPins.GetNumPins());
  FloatS1D ratio(digPins.GetNumPins());
  FloatS1D close10Mohm(digPins.GetNumPins());
  FloatS1D ratio10Mohm(digPins.GetNumPins());
  for (int itr = 0; itr < 4; ++itr)
  {
    unsigned int digData(0);
    unsigned int srcData(0);
    unsigned int altDataOpen(0);
    unsigned int altData(0);
    unsigned int res10MohmSwitch1(0);
    unsigned int res10MohmSwitch2(0);
    unsigned int res10MohmSwitchOpen(0);
    std::string commentOpen;
    std::string commentOpenNull;
    std::string commentClose;
    std::string commentRatio;
    std::string commentA_10Mohm;
    std::string commentB_10Mohm;
    double vexpect_open(0), vexpect_openNull(0), vexpect_close(0), expect_ratio(0), vexpect_close10Mohm(0), expect_ratio10Mohm(0);
    double loLim_open(0), loLim_openNull(0), loLim_close(0), loLim_ratio(0), loLim_close10Mohm(0), loLim_ratio10Mohm(0);
    double hiLim_open(0), hiLim_openNull(0), hiLim_close(0), hiLim_ratio(0), hiLim_close10Mohm(0), hiLim_ratio10Mohm(0);
    DiagSupportLib::GetTaskLimits("10Mohm_Close", vexpect_close10Mohm, loLim_close10Mohm, hiLim_close10Mohm, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("10Mohm_Ratio", expect_ratio10Mohm, loLim_ratio10Mohm, hiLim_ratio10Mohm, 0.0, 0.0, 0.0);
    switch (itr) {
      case 0:
        digData = DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                 | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P 
                 | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                 | DBG_DUT_CONNECT_1_DUT_VCM_1_WE
                 | DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P; 
        srcData = DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                 | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N 
                 |  DBG_DUT_CONNECT_1_DUT_VCM_1_WE; 
        altDataOpen = DBG_DUT_CONNECT_2_SAFE_P_WE;
        altData = DBG_DUT_CONNECT_2_SAFE_P_WE | DBG_DUT_CONNECT_2_SAFE_P;
        res10MohmSwitch1 = DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP;
        res10MohmSwitch2 = DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP;
        res10MohmSwitchOpen = DBG_DUT_CONNECT_1_DUT_BP_WE;

        DiagSupportLib::GetTaskLimits("DIG_ALT_P_Open", vexpect_open, loLim_open, hiLim_open, 0.0, 0.0, 0.0);
        loLim_open = TR_NO_FLOAT; // One-sided limits
        DiagSupportLib::GetTaskLimits("DIG_ALT_P_OpenNull", vexpect_openNull, loLim_openNull, hiLim_openNull, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("DIG_ALT_P_Close", vexpect_close, loLim_close, hiLim_close, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("DIG_ALT_P_Ratio", expect_ratio, loLim_ratio, hiLim_ratio, 0.0, 0.0, 0.0);
        commentOpen     = "Dig ALT P Termination Test 1 (Hi-Z) MV_Open";
        commentOpenNull = "Dig ALT P Termination Test 2 (Hi-Z) Null Mode";
        commentClose    = "Dig ALT P Termination Test 3 (Hi-Z, 10Mohm Term, SafeMode Closed)";
        commentRatio    = "Dig ALT P Termination Test Ratio";
        commentA_10Mohm = "Dig AP 10Mohm Resistor Test";
        commentB_10Mohm = "Dig BP 10Mohm Resistor Test";
        break;
      case 1:
        digData = DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P
                 | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P 
                 | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N
                 | DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P;
        srcData = DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P
                 | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P; 
        altDataOpen = DBG_DUT_CONNECT_2_SAFE_N_WE;
        altData = DBG_DUT_CONNECT_2_SAFE_N_WE | DBG_DUT_CONNECT_2_SAFE_N; // TODO
        res10MohmSwitch1 = DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN;
        res10MohmSwitch2 = DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN;
        res10MohmSwitchOpen = DBG_DUT_CONNECT_1_DUT_BN_WE;

        DiagSupportLib::GetTaskLimits("DIG_ALT_N_Open", vexpect_open, loLim_open, hiLim_open, 0.0, 0.0, 0.0);
        hiLim_open = TR_NO_FLOAT; // One-sided limits
        DiagSupportLib::GetTaskLimits("DIG_ALT_N_OpenNull", vexpect_openNull, loLim_openNull, hiLim_openNull, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("DIG_ALT_N_Close", vexpect_close, loLim_close, hiLim_close, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("DIG_ALT_N_Ratio", expect_ratio, loLim_ratio, hiLim_ratio, 0.0, 0.0, 0.0);
        commentOpen     = "Dig ALT N Termination Test 1 (Hi-Z) MV_Open";
        commentOpenNull = "Dig ALT N Termination Test 2 (Hi-Z) Null Mode";
        commentClose    = "Dig ALT N Termination Test 3 (Hi-Z, 10Mohm Term, SafeMode Closed)";
        commentRatio    = "Dig ALT N Termination Test Ratio";
        commentA_10Mohm = "Dig AN 10Mohm Resistor Test";
        commentB_10Mohm = "Dig BN 10Mohm Resistor Test";
        break;
      case 2:
        digData = DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                 | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P
                 | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P 
                 | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N; 
        srcData = DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                 | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P
                 | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N 
                 | DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P;
        altDataOpen = DBG_DUT_CONNECT_2_SAFE_P_WE;
        altData = DBG_DUT_CONNECT_2_SAFE_P_WE | DBG_DUT_CONNECT_2_SAFE_P; // TODO
        res10MohmSwitch1 = DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_AP;
        res10MohmSwitch2 = DBG_DUT_CONNECT_1_DUT_AP_WE | DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_DUT_BP;
        res10MohmSwitchOpen = DBG_DUT_CONNECT_1_DUT_BP_WE;

        DiagSupportLib::GetTaskLimits("SRC_ALT_P_Open", vexpect_open, loLim_open, hiLim_open, 0.0, 0.0, 0.0);
        loLim_open = TR_NO_FLOAT; // One-sided limits
        DiagSupportLib::GetTaskLimits("SRC_ALT_P_OpenNull", vexpect_openNull, loLim_openNull, hiLim_openNull, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("SRC_ALT_P_Close", vexpect_close, loLim_close, hiLim_close, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("SRC_ALT_P_Ratio", expect_ratio, loLim_ratio, hiLim_ratio, 0.0, 0.0, 0.0);
        commentOpen     = "Src ALT P Termination Test 1 (Hi-Z) MV_Open";
        commentOpenNull = "Src ALT P Termination Test 2 (Hi-Z) Null Mode";
        commentClose    = "Src ALT P Termination Test 3 (Hi-Z, 10Mohm Term, SafeMode Closed)";
        commentRatio    = "Src ALT P Termination Test Ratio";
        commentA_10Mohm = "Src AP 10Mohm Resistor Test";
        commentB_10Mohm = "Src BP 10Mohm Resistor Test";
        break;
      case 3:
        digData = DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                 | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P
                 | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P 
                 | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N; 
        srcData = DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
                 | DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P
                 | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P 
                 | DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P;
        altDataOpen = DBG_DUT_CONNECT_2_SAFE_N_WE; 
        altData = DBG_DUT_CONNECT_2_SAFE_N_WE | DBG_DUT_CONNECT_2_SAFE_N;
        res10MohmSwitch1 = DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_AN;
        res10MohmSwitch2 = DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_BN_WE | DBG_DUT_CONNECT_1_DUT_BN;
        res10MohmSwitchOpen = DBG_DUT_CONNECT_1_DUT_BN_WE;

        DiagSupportLib::GetTaskLimits("SRC_ALT_N_Open", vexpect_open, loLim_open, hiLim_open, 0.0, 0.0, 0.0);
        hiLim_open = TR_NO_FLOAT; // One-sided limits
        DiagSupportLib::GetTaskLimits("SRC_ALT_N_OpenNull", vexpect_openNull, loLim_openNull, hiLim_openNull, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("SRC_ALT_N_Close", vexpect_close, loLim_close, hiLim_close, 0.0, 0.0, 0.0);
        DiagSupportLib::GetTaskLimits("SRC_ALT_N_Ratio", expect_ratio, loLim_ratio, hiLim_ratio, 0.0, 0.0, 0.0);
        commentOpen     = "Src ALT N Termination Test 1 (Hi-Z) MV_Open";
        commentOpenNull = "Src ALT N Termination Test 2 (Hi-Z) Null Mode";
        commentClose    = "Src ALT N Termination Test 3 (Hi-Z, 10Mohm Term, SafeMode Closed)";
        commentRatio    = "Src ALT N Termination Test Ratio";
        commentA_10Mohm = "Src AN 10Mohm Resistor Test";
        commentB_10Mohm = "Src BN 10Mohm Resistor Test";
        break;
    }

    // Open "SafeMode"
    Core::Resource rsrc;
    if (itr < 2)
      rsrc = digiPins.GetFilteredTesterBusResource();
    else
      rsrc = srciPins.GetFilteredTesterBusResource();

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      reg.setResource(*segItr);
      reg.write(DBG_DUT_CONNECT_2, altDataOpen);
      Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }

    // Close Dig switches
    for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
    {
      reg.setResource(*digItr);
      reg.write(DBG_DUT_CONNECT_1, digData);
      Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
      reg.write(CAL_REL,(CAL_REL_CAL_LO_WE) | (CAL_REL_CAL_HI_WE) );
      Cosmos::MicroSecDelay::wait(settleTime); // 1ms delay    

    }
    // Set Awg switches
    for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
    {
      reg.setResource(*awgItr);
      reg.write(DBG_DUT_CONNECT_1, srcData);
      Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }
    
    // Connect DIG_VCM_DAC to DSP_OFFSET_GROUND and set AWG_VCM_DAC to 0V
    DSP.SetOffsetMode(digPins, DSP_OFFSET_GROUND);
    DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(srcPins, 0.0);

    // Set Digitizet to Hi-Z Term
    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::HiZ); // N is open, P is open    
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    FloatM2D simDataDigVcm(digPins.GetNumPins(), nSamples, vexpect_open);
    FloatM2D data(digPins.GetNumPins(), nSamples, vexpect_open);;    
    //Starting DIG Capture..
    StringS name = "DIGCapture";    
    DSP.DefineWaveform(name, digPins);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetRange(name, 2.0);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPins);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPins);
    DSP.Wait(digPins);
    DSP.Stop(digPins);
    DSP.ReadWaveform(name, digPins, data, simDataDigVcm[SITE_1]);

    // Avg measured results
    for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
      open[idx] = PRISMDcvUtil::average(data[SITE_1][idx], nSamples);
    }

    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testID,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ open,
        /* expected  */ vexpect_open,
        /* loLim     */ loLim_open,
        /* hiLim     */ hiLim_open,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ commentOpen.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // Force measured V from Open from AWG_VCM_DAC
    if(itr == 1 || itr == 3)
      DSP.SetCommonModeOffset(srcPins, -open);
    else
      DSP.SetCommonModeOffset(srcPins, open);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  

    DSP.SetRange(name, 0.2);    
    
    //Starting DIG Capture..
    DSP.DefineWaveform(name, digPins);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPins);   // associate waveform with pins
    //DSP.SetRange(name, 0.2);
    DSP.Prepare();
    DSP.Start(digPins);
    DSP.Wait(digPins);
    DSP.Stop(digPins);
    DSP.ReadWaveform(name, digPins, data, simDataDigVcm[SITE_1]);

    // Avg measured results
    for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
      openNull[idx] = PRISMDcvUtil::average(data[SITE_1][idx], nSamples);
    }

    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testID,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ openNull,
        /* expected  */ vexpect_openNull,
        /* loLim     */ loLim_openNull,
        /* hiLim     */ hiLim_openNull,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ commentOpenNull.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
   
    // Close "SafeMode: Switch 10Mohm Term, DIG_ALT_P/AWG_ALT_P
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      reg.setResource(*segItr);
      reg.write(DBG_DUT_CONNECT_2, altData);
      Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }

    //Starting DIG Capture..
    DSP.DefineWaveform(name, digPins);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPins);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPins);
    DSP.Wait(digPins);
    DSP.Stop(digPins);
    DSP.ReadWaveform(name, digPins, data, simDataDigVcm[SITE_1]);

    // Avg measured results
    for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
      close[idx] = PRISMDcvUtil::average(data[SITE_1][idx], nSamples);
    }

    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testID,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ close,
        /* expected  */ vexpect_close,
        /* loLim     */ loLim_close,
        /* hiLim     */ hiLim_close,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ commentClose.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    ratio = ((close-openNull)/open)*100;
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testID,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ ratio,
        /* expected  */ expect_ratio,
        /* loLim     */ loLim_ratio,
        /* hiLim     */ hiLim_ratio,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_PERCENT,
        /* comment   */ commentRatio.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // Verify the 10Mohm Bleed Resistors at each pin routed to the Test Head
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      reg.setResource(*segItr);
      // Close DUT_AP/DUT_AN
      reg.write(DBG_DUT_CONNECT_1, res10MohmSwitch1);
      // Open "SafeMode: Switch 10Mohm Term, DIG_ALT_P/AWG_ALT_P
      reg.write(DBG_DUT_CONNECT_2, altDataOpen);
      Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }

    //Starting DIG Capture..
    DSP.DefineWaveform(name, digPins);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPins);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPins);
    DSP.Wait(digPins);
    DSP.Stop(digPins);
    DSP.ReadWaveform(name, digPins, data, simDataDigVcm[SITE_1]);

    // Avg measured results
    for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
      close10Mohm[idx] = PRISMDcvUtil::average(data[SITE_1][idx], nSamples);
    }

    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testIDres,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ close10Mohm,
        /* expected  */ vexpect_close10Mohm,
        /* loLim     */ loLim_close,
        /* hiLim     */ hiLim_close,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ commentA_10Mohm.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
    commentA_10Mohm += " Ratio";
    //ratio = ((close10Mohm-close)/close)*100;
    ratio = ((close10Mohm-openNull)/open)*100;
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testIDres,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ ratio,
        /* expected  */ expect_ratio10Mohm,
        /* loLim     */ loLim_ratio10Mohm,
        /* hiLim     */ hiLim_ratio10Mohm,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_PERCENT,
        /* comment   */ commentA_10Mohm.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

    // Open DUT_AP/DUT_AN, Close DUT_BP/DUT_BN
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      reg.setResource(*segItr);
      reg.write(DBG_DUT_CONNECT_1, res10MohmSwitch2);
      Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }

    //Starting DIG Capture..
    DSP.DefineWaveform(name, digPins);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPins);   // associate waveform with pins
    DSP.Prepare();
    DSP.Start(digPins);
    DSP.Wait(digPins);
    DSP.Stop(digPins);
    DSP.ReadWaveform(name, digPins, data, simDataDigVcm[SITE_1]);

    // Avg measured results
    for (int idx = 0; idx < digPins.GetNumPins(); ++idx) {
      close10Mohm[idx] = PRISMDcvUtil::average(data[SITE_1][idx], nSamples);
    }

    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testIDres,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ close10Mohm,
        /* expected  */ vexpect_close10Mohm,
        /* loLim     */ loLim_close,
        /* hiLim     */ hiLim_close,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ commentB_10Mohm.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
        
    commentB_10Mohm += " Ratio";
    ratio = ((close10Mohm-openNull)/open)*100;
    testPassed &= PRISMDcvUtil::DLog(
        /* testID    */ ++testIDres,
        /* utl_IPinML*/ digiPins,
        /* FloatS1D  */ ratio,
        /* expected  */ expect_ratio10Mohm,
        /* loLim     */ loLim_ratio10Mohm,
        /* hiLim     */ hiLim_ratio10Mohm,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_PERCENT,
        /* comment   */ commentB_10Mohm.c_str(),
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
   
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      reg.setResource(*segItr);
      // Close "SafeMode: Switch 10Mohm Term, DIG_ALT_P/AWG_ALT_P
      reg.write(DBG_DUT_CONNECT_2, altData);
      // Open DUT_AP/DUT_AN/DUT_BP/DUT_BN
      reg.write(DBG_DUT_CONNECT_1, res10MohmSwitchOpen);
      Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    }

    DSP.SetRange(name, 2.0);
    // Force measured 0V from Open from AWG_VCM_DAC to avoid hot-switching
    DSP.SetCommonModeOffset(srcPins, 0.0);
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay 

    PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ); // Close Term switches//bhe
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
    
    // Open all relays except for MB_VCM and VCM_DAC;
    unsigned int openAll = DBG_DUT_CONNECT_1_DUT_AP_WE |
      DBG_DUT_CONNECT_1_DUT_BP_WE | DBG_DUT_CONNECT_1_MB_P_WE |
      DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P_WE |
      DBG_DUT_CONNECT_1_DUT_AN_WE | DBG_DUT_CONNECT_1_DUT_BN_WE |
      DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_LOOP_N_WE |
      DBG_DUT_CONNECT_1_DUT_ALT_N_WE | DBG_DUT_CONNECT_1_DUT_ALT_N |
      DBG_DUT_CONNECT_1_DUT_ALT_P_WE | DBG_DUT_CONNECT_1_DUT_ALT_P |
      DBG_DUT_CONNECT_1_DUT_VCM_1_WE | DBG_DUT_CONNECT_1_DUT_VCM_1 |
      DBG_DUT_CONNECT_1_DUT_VCM_2_WE | DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE;

    // Open all DUT Connect Relays
    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
      reg.setResource(*sItr);
      reg.write(DBG_DUT_CONNECT_1, openAll);
    }
    Cosmos::MicroSecDelay::wait(settleTime);//1ms delay  
  }

  // Open all loopback and cal bus switches
  PRISMDcvUtil::disconnectAll(iPins);
  Cosmos::MicroSecDelay::wait(settleTime);//1ms delay
  return testPassed;
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_RelayTest::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    // Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    // int testID = 0;
    std::stringstream message;
    int verbose = 0;
    bool enablePinCheck = true;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("SRC_VOS_DAC", vos_char_param);
    DiagSupportLib::GetCharParameter("ASF", asf_char_param);
    DiagSupportLib::GetCharParameter("POW", pow_char_param);
    DiagSupportLib::GetCharParameter("enablePinCheck", enablePinCheck);
    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Open all loopback and cal bus switches
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.

    testPassed &= PRISM_RelayTest::thcLoopback(iPins);
    testPassed &= PRISM_RelayTest::mems(iPins);
    // Some tests (e.g. calRelays) depend on having two pins (a pair)
    // available for testing.  Run those sub-tests only if an even number of
    // pins is selected.
    bool pinStatus = PRISM_RelayTest::checkValidPins(iPins);
    if (enablePinCheck && pinStatus) {
        testPassed &= PRISM_RelayTest::calRelays(iPins);
    }
    else
        testPassed = false;
    testPassed &= PRISM_RelayTest::digVcmPath(iPins);
    testPassed &= PRISM_RelayTest::srcVcmPath(iPins);
    testPassed &= PRISM_RelayTest::srcAttenuator(iPins);
    // The following test checks the "SafeMode" ALT connections
    testPassed &= PRISM_RelayTest::altPin(iPins);

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_RelayTest::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;

    //DUT_Connect
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    PRISMDcvUtil::disconnectAll(iPins);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    // Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, rsrc);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
}

// ---------------------------------------------------------------------------
