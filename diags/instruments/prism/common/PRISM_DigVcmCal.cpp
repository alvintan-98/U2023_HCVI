/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_DigVcmCal.cpp
//
// Purpose:
// Digitizer VCM calibration. Dig DC cal is a pre-requisite.
// For algorithm, See PRISM PPS
// http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/mockingbird_pps.docx
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_DigVcmCal.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "PRISM_Cal_Vrf_TestID_Registry.h"                        // for PRISM_ck_Registry
#include "../check/PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_DiagUtil.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"                     // for get_thc_for_slot()
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include "support_lib/prism/config/prismConfigSupport.h"        // for getDspRelChannelId()
#include <iomanip>
#include <math.h>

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

    enum testNums { test1, test2, test3, test4, test5, test6, test7, test8, test9, test10 };

    // Calculate a unique test ID based on voltage range, termination, test
    // point, etc.  Test ID will be the same for all channels, under the same
    // test conditions.
    // The formula here allows up to 100 unique test points, up to 10 values for
    // everything else.
    int getTestId(int test, int vrange, int connection, int term, int tp)
    {
        int testid = (tp * 100) + (term * 1000) +
            (connection * 10000) + (vrange * 100000);
        testid = testid + (test * 1000000);
        return testid;
    }

    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_DigVcmCal::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    int nSamples = 256;  // ENOB = 4
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int verbose = 0;
    int dcvMode = 0;
    double sampleRate = 400e+6; // Max rate for PRISM
    bool forceCalSave = false;
    bool calLoZ = false;
    bool enable0p2V = false;
    using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
    using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("forceCalSave", forceCalSave);
    DiagSupportLib::GetCharParameter("calLoZ", calLoZ);          // enable cal for 50 ohm term
    DiagSupportLib::GetCharParameter("enable0p2V", enable0p2V);  // enable cal for the 0.2V range
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // These are the Digitizer voltage ranges.  0.4V is not used.
    double vRanges[] = {2.0, 1.0, 0.4, 0.2};
    unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);

    int minPrismSlot(999);
    int maxPrismSlot(-1);
    bool prismCage0Present(false);
    bool prismCage1Present(false);
    // Determine first and last PRISM slot, first and second cage presence, and
    // initialize all cal values to default.
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        using namespace LTXC::PHX_PRISM;
        int const slot = sItr.getSlotId();
        if (slot < minPrismSlot)
            minPrismSlot = slot;
        if (slot > maxPrismSlot)
            maxPrismSlot = slot;
        if (minPrismSlot < 30)
            prismCage0Present = true;
        if (maxPrismSlot > 30)
            prismCage1Present = true;

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            PRISMBoardCalData &calData(PRISMBoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
            if (dcvMode == DCV::calibrate) {
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.digitizer.dc.vcm.writeDefaultsToHw(hwc);
            }
        }
    }

    Core::Resource thc0("IMA0_THC");
    Core::Resource thc1("IMA1_THC");
    int thc0Slot(-1);
    int thc1Slot(-1);
    if (! thc0.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc0Slot = thc0.getFirstResourceItem().getSlotId();
        g_pmu->init(thc0Slot);
    }
    if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc1Slot = thc1.getFirstResourceItem().getSlotId();
        g_pmu->init(thc1Slot);
    }

    // Loop through SE+ and SE- only; differential is not required.
    for (int _conn=PRISMDcvUtil::sePlus; _conn <= PRISMDcvUtil::seMinus; ++_conn) {
        PRISMDcvUtil::connectType conn = static_cast<PRISMDcvUtil::connectType>(_conn);

        // The algorithms for SE+, SE- and differential differ slightly.  The
        // differences are handled by 'if' statements within the for loop
        // structure.

        // The LoZ algorithm requires calibrating one slot at a time, because of
        // THCtl loading limitations.
        for (int term= PRISMDcvUtil::HiZ; term <= PRISMDcvUtil::LoZ; ++term) {
            // Copy the pin list(s), because they will be reduced to a single pin
            // for Low-Z term.  For Hi-Z term, digPins is 8 user channels per board;
            // for LoZ, digPins is a single pin.  Same goes for digiPins, etc.
            if ((term == PRISMDcvUtil::LoZ) && (!calLoZ))
                continue;
            Core::Resource testChansRsrc("DIGPRISM");
            testChansRsrc &= allPinsRsrc;
            PinML digPNPins;
            PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
            PRISMDcvUtil::getSrcDigPins(iPins, conn, PRISMDcvUtil::aPins, srcPins, digPNPins);
            utl_IPinML digiPins   = UTL_GetInternalPinML(digPins);
            utl_IPinML srciPins   = UTL_GetInternalPinML(srcPins);
            utl_IPinML digiPNPins = UTL_GetInternalPinML(digPNPins);
            for (PHX_PRISM::DigChannelGroupIter dItr(allPinsRsrc); !dItr.atEnd(); ++dItr) {
                if (term == PRISMDcvUtil::LoZ) {
                    testChansRsrc = (*dItr);
                    int pgid = (utl_PinSRec::Lookup(testChansRsrc.getFirstResourceItem())).GetPgid();
                    digPins = UTL_GetPinMLFromPgid(pgid);
                    digiPins = UTL_GetInternalPinML(digPins);
                    srciPins = UTL_GetInternalPinML(srcPins);
                    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPNPins);
                    digiPNPins  = UTL_GetInternalPinML(digPNPins);
                }

                unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
                FloatM2D digData = UTL_VOID;
                FloatM2D simData(numDigPins, nSamples, 0);

                // The test points represent the VCM voltage. VCM voltage is
                // not reduced (scaled) for lower DIG ranges; the THCTL Vforce
                // is used to buck (cancel) the VCM.  Subscripts are voltage
                // range (major) and test point (minor).
                double const calPoints[4][2] = {
                    {  -0.75,  2.85  },
                    {  -0.75,  2.85  },
                    {  -0.000, 0.000 },  // 5x gain range not used.
                    {  -0.75,  2.85  },
                };

                double const chkPoints[4][4] = {
                    { -1.20, -1.00, 0.0, 3.00 },
                    { -1.20, -1.00, 0.0, 3.00 },
                    { -0.00, -0.00, 0.0, 0.00 },  // not used
                    { -1.20, -1.00, 0.0, 3.00 },
                };
                // 1.05V is on the list because it should balance out the THCtl Vforce
                // and yield an ADC measurement of 0.0V.
                double const vrfPoints[4][7] = {
                    { -1.20, -1.10, -0.750, 0.0, 1.050, 2.50, 3.30 },
                    { -1.20, -1.10, -0.750, 0.0, 1.050, 2.50, 3.30 },
                    { -0.00,  0.00, -0.000, 0.0, 0.000, 0.00, 0.00 },  // not used
                    { -1.20, -1.10, -0.750, 0.0, 1.050, 2.50, 3.30 },
                };

                // This corresponds to "THCTL(V) @ Pos Terminal" in the Handy Cal
                // Spreadsheet.
                FloatS2D testPoints;
                switch (dcvMode) {
                    case DCV::checker:
                        testPoints = chkPoints;
                        break;
                    case DCV::calibrate:
                        testPoints = calPoints;
                        break;
                    case DCV::verify:
                        testPoints = vrfPoints;
                        break;
                }
                unsigned const numTestPointsPerRange = testPoints[0].GetSize();
                // These are the cal bus configurations to use (per test point).  See
                // explanation in the PPS.
                // Define voltage scaling used per voltage range (Vforce and Vexpect will
                // be less).

                for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
                    if (vrng == 2)
                        continue;  // The 5x gain range (0.4V) is not used.
                    if ((vrng == PRISMDcvUtil::gain10) && (!enable0p2V))
                        continue;  // skip the 0.2V range unless it is enabled.
                    double vrange = vRanges[vrng];
                    // Vforce points are all zero, because the THCTL is
                    // programmed to buck the VCM DAC exactly.
                    double const thcVforcePoints[4] = {0.0, 0.0, 0.0, 0.0};
                    double thcVforce = 0.0;
                    // y1Data corresponds to "Y1diff(V)" in the Handy Cal Spreadsheet.
                    FloatS1D y1Data(numDigPins);
                    FloatS1D y2Data(numDigPins);
                    FloatS1D gainData(numDigPins);
                    FloatS1D offsetRTO(numDigPins);   // referred to output
                    FloatS1D offsetRTI(numDigPins);   // referred to input
                    for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {

                        // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
                        // the Input Termination Relays to keep input close to zero). Set THCtl
                        // Vforce to 0V.
                        DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
                        DSP.SetCommonModeOffset(digPins, 0.0);
                        PRISMDcvUtil::disconnectAll(iPins);
                        hwc.usDelay().wait(); // Wait for all queued tag delays.
                        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                        if (prismCage0Present) {
                            g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc0Slot, 1);
                            PRISMDcvUtil::thctlVforceMode(thc0Slot, /*localSense=*/false);
                            PRISMDcvUtil::thctlConnectVmeter(thc0Slot, /*viaHfLf=*/true, /*connect=*/false);
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present) {
                            g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc1Slot, 1);
                            PRISMDcvUtil::thctlVforceMode(thc1Slot, /*localSense=*/false);
                            PRISMDcvUtil::thctlConnectVmeter(thc1Slot, /*viaHfLf=*/true, /*connect=*/false);
                            g_pmu->gate_on(thc1Slot, 1);
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

                        // Set Internal VCM_DAC (Digitizer) to 0V
                        // Close Relay to internal VCM_DAC
                        PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect);
                        // Note:  PRISM FPGA controls the on-board relay delays (via busy
                        // bit), but not for THCTL relays or backplane CALBUS.
                        DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
                        DSP.SetCommonModeOffset(digPins, 0.0);

                        // Close all eight channel Cal_Hi_Bus, Cal_Lo_Bus Relays
                        // For LoZ termination, close relays only for the channel under
                        // test, to avoid overloading the THCtl voltage source.
                        PRISMDcvUtil::shortHfToLf(iPins);
                        unsigned state=0;
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                state = (CAL_REL_CAL_LO_WE | 0) |
                                        (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                                break;
                            case PRISMDcvUtil::seMinus:
                                state = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                                        (CAL_REL_CAL_HI_WE | 0);
                                break;
                            case PRISMDcvUtil::differential:
                                // This case doesn't apply for DIG VCM cal.
                                break;
                        }
                        for (Core::SegmentRsrcIter sItr(testChansRsrc); !sItr.atEnd(); ++sItr) {
                            reg.setResource(*sItr);
                            reg.write(CAL_REL, state);
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get());

                        Core::HWContext::ResourcePusher push(hwc, testChansRsrc);

                        // Close MB_DIG_Loop_P, MB_DIG_P & MB_DIG_Loop_N, MB_DIG_N Switches
                        // as appropriate for the selected connection mode.
                        // Program all channels Input Impedance to Hi-Z (Open the Input Termination Relays)
                        // Call DSP.Connect and DSP.SetDUTImpedance to force selection of
                        // the proper cal values.
                        // The reason that a disconnect is called immediately after connect is
                        // because the PRISM driver requires that an AWG pin be connected before a
                        // DIG pin in loopback mode.  THCTL serves that purpose here.
                        PRISMDcvUtil::forceZero(srciPins);
                        PRISMDcvUtil::forceZero(digiPins);
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                DSP.Connect(srcPins,   DSP_LOOPBACK, DSP_MODE_SE);
                                DSP.Connect(digPNPins, DSP_LOOPBACK, DSP_MODE_SE);
                                PRISMDcvUtil::connectLoopback(digiPins, true /*connect*/,
                                                              PRISMDcvUtil::sePlus, PRISMDcvUtil::digLoop);
                                // Notice that SE- term relay is closed for SE+ cal.
                                // DSP.Connect will automatically close the term- relay
                                // when the connect mode is SE+.  So, next line is probably
                                // unnecessary.
                                // Update: Term Switch connection moved down
                                // after connecting THCTL to eliminate glitch completely
                                PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                                                              PRISMDcvUtil::sePlus, PRISMDcvUtil::awgLoop);
                                break;
                            case PRISMDcvUtil::seMinus:
                                DSP.Connect(srcPins,   DSP_LOOPBACK, DSP_MODE_SE);
                                DSP.Connect(digPNPins, DSP_LOOPBACK, DSP_MODE_SE);
                                PRISMDcvUtil::connectLoopback(digiPins, true /*connect*/,
                                                              PRISMDcvUtil::seMinus, PRISMDcvUtil::digLoop);
                                // Notice that SE- term relay is closed for SE- cal.
                                // Update: Term Switch connection moved down
                                // after connecting THCTL to eliminate glitch completely
                                PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                                                              PRISMDcvUtil::seMinus, PRISMDcvUtil::awgLoop);
                                break;
                            case PRISMDcvUtil::differential:
                                // This case doesn't apply for DIG VCM cal.
                                break;
                        }

                        // Close cal bus relays again, because DSP.Connect closes them for "safe
                        // state."
                        PRISMDcvUtil::shortHfToLf(iPins);
                        state=0;
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                state = (CAL_REL_CAL_LO_WE | 0) |
                                        (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                                break;
                            case PRISMDcvUtil::seMinus:
                                state = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                                        (CAL_REL_CAL_HI_WE | 0);
                                break;
                            case PRISMDcvUtil::differential:
                                // This case doesn't apply for DIG VCM cal.
                                break;
                        }
                        for (Core::SegmentRsrcIter sItr(testChansRsrc); !sItr.atEnd(); ++sItr) {
                            reg.setResource(*sItr);
                            reg.write(CAL_REL, state);
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get());

                        // For Lo-Z term, ignore the above, and terminate both + and -
                        // inputs with 50 ohms.  One input is being driven by THCtl, the
                        // other is held at virtual ground by DIG VCM.
                        if (term == PRISMDcvUtil::LoZ) {
                            PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                        }

                        // Close the per-board cal bus relays (BHF_KHF, KHF_PHF, BLF_KLF,
                        // KLF_PLF, etc.) to connect the THCtl
                        PRISMDcvUtil::connectCalBusToBackplane(digiPins, CALBUS, PRISMDcvUtil::CAL_BUS_CONNECT);
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                        // Omit openHfToLf() to avoid a glitch.  The call to
                        // connectCalBusToBackplane(GPIO) will open the short.
                        state = PRISMDcvUtil::GPIO_DISCONNECT;
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_GND_CONNECT;
                                break;
                            case PRISMDcvUtil::seMinus:
                                state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_GND_CONNECT;
                                break;
                            case PRISMDcvUtil::differential:
                                // This case doesn't apply for DIG VCM cal.
                                break;
                        }
                        PRISMDcvUtil::connectCalBusToBackplane(digiPins, GPIO, state);
                        PRISMDcvUtil::checkAllBusy(digiPins);

                        if (prismCage0Present)
                            g_pmu->gate_off(thc0Slot, 1 /*thc  chan*/);
                        if (prismCage1Present)
                            g_pmu->gate_off(thc1Slot, 1 /*thc  chan*/);
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

                        // Vforce should be divided by 2 in single-ended mode.  Vforce
                        // should always be positive in differential mode, because cal bus
                        // relay swaps are used to create the negative voltage.
                        double vforce = testPoints[vrng][tp];
                        switch (conn) {
                            case PRISMDcvUtil::sePlus: 
                                PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::termMinus);
                                vforce /= 2.0;
                                break;
                            case PRISMDcvUtil::seMinus:
                                PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::termPlus);
                                vforce /= 2.0;
                                break;
                            case PRISMDcvUtil::differential:
                                vforce = fabs(vforce);
                                break;
                        }
                        DSP.SetDUTImpedance(digPNPins, (term==PRISMDcvUtil::HiZ) ? DBL_MAX : 50.0);                                
                        // Place the THCTL voltage 0.5V away from the VCM
                        // (either + or -), when on the 2V range.  Scale that
                        // down when on the 1V or 0.2V ranges.
                        // Choose the THCTL voltage to cancel
                        // the VCM voltage, and avoid saturating the
                        // ADC input.
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                thcVforce = 2.0*vforce - thcVforcePoints[vrng];
                                break;
                            case PRISMDcvUtil::seMinus:
                                thcVforce = 2.0*vforce + thcVforcePoints[vrng];
                                break;
                            case PRISMDcvUtil::differential:
                                // no change
                                break;
                        }
                        //cout << "THCTL force = " << thcVforce << "V" << endl;
                        if (prismCage0Present) {
                            g_pmu->force(thc0Slot, 1, thcVforce, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc0Slot, 1);
                            PRISMDcvUtil::thctlVforceMode(thc0Slot, /*localSense=*/false);
                            PRISMDcvUtil::thctlConnectVmeter(thc0Slot, /*viaHfLf=*/true, /*connect=*/false);
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present) {
                            g_pmu->force(thc1Slot, 1, thcVforce, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc1Slot, 1);
                            PRISMDcvUtil::thctlVforceMode(thc1Slot, /*localSense=*/false);
                            PRISMDcvUtil::thctlConnectVmeter(thc1Slot, /*viaHfLf=*/true, /*connect=*/false);
                            g_pmu->gate_on(thc1Slot, 1);
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                        // Wait for voltage to settle
                        DSP.SetCommonModeOffset(digPins, testPoints[vrng][tp]);
                        hwc.usDelay().wait(reg.getTag(1000).get());

                        // Meas. from ADC, Y1(-0.75V). Recommend Average 256 (4 additional Bits)
                        // Setup.
                        StringS wvfmName = "DIGCapture";
                        DSP.DefineWaveform(wvfmName, digPins);
                        DSP.SetRange(wvfmName, vRanges[vrng]);
                        DSP.SetSampleRate(wvfmName, sampleRate);
                        DSP.SetPoints(wvfmName, nSamples);

                        // Measure.
                        DSP.Select(wvfmName, digPins);   // associate waveform with pins
                        DSP.Prepare();  // Prepare may not be needed for 2nd and subsequent captures.
                        DSP.Start(digPins);
                        DSP.Wait(digPins);
                        DSP.Stop(digPins);
                        FloatM2D digData = UTL_VOID;

                        double vexpect = 0.0;
                        double loLim  = 0.0;
                        double hiLim  = 0.0;
                        double pctLoLim = 1.0;
                        double pctHiLim = 1.0;
                        double offsetLoLim = 0.0;
                        double offsetHiLim = 0.0;
                        stringstream limitName;
                        limitName.str("");
                        limitName << "dig_vcm_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                        limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] << "_abs_of_range";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);
                        limitName.str("");
                        limitName << "dig_vcm_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                        limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] << "_pct";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, pctLoLim, pctHiLim, 0.0, 0.0, 0.0);

                        if (isSim() && (dcvMode == DCV::calibrate)) {
                            // Simulated array values come from the "handy dc cal
                            // spreadsheet." Subscripts are [termination][connection].
                            // Values are are for the 1.0V range; lower range values are
                            // obtained by simple division.
                            double y1SimVal[2][3] = {
                                //  SE+      SE-      diff
                                {  1.79956, -1.79956,  0.0 },  // HiZ
                                {  1.79956, -1.79956,  0.0 },  // term
                            };
                            double y2SimVal[2][3] = {
                                { -1.79844,  1.79844, -0.0 },  // HiZ
                                { -1.79844,  1.79844, -0.0 },  // term
                            };
                            if (tp == 0)
                                vexpect = y1SimVal[term][conn];
                            else
                                vexpect = y2SimVal[term][conn];
                        }
                        {
                            // Digitizer accuracy spec is +/- 0.5dB, which works out to +/-
                            // 5.6% in linear terms.  Equations:
                            //      dB = 20*log(1+0.224)
                            //      Percent = 1 - power(10,(-0.5/20))
                            // double percent_of_reading = vexpect;
                            vexpect = (thcVforce - testPoints[vrng][tp]);
                            if (conn == PRISMDcvUtil::seMinus) {
                                vexpect = -1.0 * (vexpect);
                            }
                            if (showDebug) {
                                cout << "thcVforce = " << thcVforce << " testPoints[vrng][tp] = " << testPoints[vrng][tp];
                                cout << " vexpect = " << vexpect << endl;
                            }
                            // Adjust vexpect to the programmed VCM level.
                            if (conn == PRISMDcvUtil::sePlus)
                                vexpect = (-1.0 * vexpect) + thcVforce;
                            else  // SE-
                                vexpect = vexpect + thcVforce;
                            if (vexpect < 0.0) {
                                hiLim = (vexpect * pctLoLim) + offsetLoLim;
                                loLim = (vexpect * pctHiLim) - offsetHiLim;
                            }
                            else {
                                loLim = (vexpect * pctLoLim) - offsetLoLim;
                                hiLim = (vexpect * pctHiLim) + offsetHiLim;
                            }
                        }

                        // From analog simulation for 1st cal point: Y1(-0.75V) = 897.7mV on 2V range
                        FloatS2D simData(numDigPins, nSamples, vexpect);
                        DSP.ReadWaveform(wvfmName, digPins, digData, simData);

                        // Avg measured results
                        FloatS1D digAvg(numDigPins);
                        for (unsigned int i=0; i < numDigPins; ++i) {
                            digAvg[i] = PRISMDcvUtil::average(digData[SITE_1][i], nSamples);
                            if (showDebug) {
                                cout << "unadjusted digAvg[i] = " << digAvg[i] <<endl;
                            }
                            // Adjust measured value to the programmed VCM level.
                            if (conn == PRISMDcvUtil::sePlus) 
                                digAvg[i] = -1.0 * (digAvg[i] - thcVforce);
                            else // seMinus
                                digAvg[i] = digAvg[i] + thcVforce;
                        }
                        // Save first 2 measurements for calculating cal values.
                        if (dcvMode == DCV::calibrate) {
                            if (tp == 0)
                                y1Data = digAvg;
                            else if (tp == 1)
                                y2Data = digAvg;
                        }

                        stringstream comment;
                        comment << "thcVforce = " << thcVforce << "V, Vcm = " << testPoints[vrng][tp]
                            << ", Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                        comment << ", " << PRISMDcvUtil::connectNames[conn];
                        // Note in the dlog if processing each channel sequentially
                        // (default behavior is parallel).
                        if (term == PRISMDcvUtil::LoZ)
                            comment << " (serial)";
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ getTestId(test1, vrng, conn, term, tp),
                                                         /* utl_IPinML*/ digiPins,
                                                         /* FloatS1D  */ digAvg,
                                                         /* expected  */ vexpect,
                                                         /* loLim     */ loLim,
                                                         /* hiLim     */ hiLim,
                                                         /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                         /* units     */ DCV::DLOG_UNIT_VOLT,
                                                         /* comment   */ comment.str().c_str());

                        // Set THCtl voltage to 0V & VCM_DAC (Digitizer) to 0V (no hot switching)
                        if (prismCage0Present) {
                            g_pmu->force(thc0Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present) {
                            g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(thc1Slot, 1);
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                    }  // for tp

                    if (dcvMode == DCV::calibrate) {
                        // Calculate Gain and Offset per the equations in the PPS
                        utl_IPinMLIter pinItr;
                        utl_IRFloatS1DIter y1Itr(y1Data, pinItr);
                        utl_IRFloatS1DIter y2Itr(y2Data, pinItr);
                        int inst(0);
                        int prevSlot = -1;
                        PHX_PRISM::PRISMBoardCalData *calData(0);
                        for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr) {
                            double const y1(*y1Itr);
                            double const y2(*y2Itr);
                            int slot = (*pinItr).GetBoardSlot();
                            if (slot != prevSlot) {
                                // Get pointer to the cal data struct for the current slot.
                                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                                prevSlot = slot;
                                if (instr) {
                                    Core::InstrCal *p = Core::InstrCal::findCalTable(slot);
                                    calData = dynamic_cast<PHX_PRISM::PRISMBoardCalData *>(p);
                                    if (calData == 0) {
                                        std::ostringstream msg;
                                        msg << "Could not find cal table for PRISM slot " << slot ;
                                        COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
                                    }
                                }
                            }

                            Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
                            // There should be only 1 ResourceItem in rsrc
                            Core::ResourceItem const &ritem(rsrc.getFirstResourceItem());
                            int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                            Cosmos::ArrayOfDouble coeffs;
                            // Get the gain and offset from DIG DC cal (ADC cal).
                            switch (conn) {
                                case PRISMDcvUtil::sePlus:
                                    if (term == PRISMDcvUtil::HiZ) {
                                        coeffs = calData->digitizer.dc.adc.hizsep.getElement()[vrng][chan].getDArray();
                                    }
                                    else if (term == PRISMDcvUtil::LoZ) {
                                        coeffs = calData->digitizer.dc.adc.termsep.getElement()[vrng][chan].getDArray();
                                    }
                                    break;
                                case PRISMDcvUtil::seMinus:
                                    if (term == PRISMDcvUtil::HiZ) {
                                        coeffs = calData->digitizer.dc.adc.hizsen.getElement()[vrng][chan].getDArray();
                                    }
                                    else if (term == PRISMDcvUtil::LoZ) {
                                        coeffs = calData->digitizer.dc.adc.termsen.getElement()[vrng][chan].getDArray();
                                    }
                                    break;
                                case PRISMDcvUtil::differential:
                                    break;
                            }
                            // Digitizer offset RTI is stored in the cal data object, but
                            // dig offset RTO is not.  Calculate it here.

                            // RTO:  referred to output, RTI:  referred to input.  RTO is the
                            // observed offset, RTI is the value applied in hardware, I think.
                            double const Vvcm1  = testPoints[vrng][0];
                            double const Vvcm2  = testPoints[vrng][1];
                            if (conn == PRISMDcvUtil::seMinus) {
                                // cal bus hi/lo has been swapped, so a negative Vforce means a
                                // postive influence on Vexpect and vice-versa.
                                thcVforce = -1.0 * fabs(thcVforce);
                            }
                            if (showDebug) {
                                cout << "y1             = " << y1 << endl;
                                cout << "y2             = " << y2 << endl;
                                cout << "Vvcm1          = " << Vvcm1 << endl;
                                cout << "Vvcm2          = " << Vvcm2 << endl;
                                cout << "thcVforce      = " << thcVforce << endl;
                            }
                            gainData[inst] = (y1 - y2) / (Vvcm1- Vvcm2);
                            offsetRTO[inst] = ((y1) - (gainData[inst]*Vvcm1));
                            gainData[inst] = (1.0/gainData[inst]);
                            offsetRTI[inst] = -1.0 * offsetRTO[inst];

                            ++inst;
                        }  // for pinItr

                        // Datalog the gain and offset.
                        stringstream comment, limitName;
                        double vexpect = 0.0;
                        double loLim  = 0.0;
                        double hiLim  = 0.0;
                        limitName << "dig_vcm_cal_" << PRISMDcvUtil::connectNames[conn] << "_gain_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] ;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                        comment << "gain Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                        comment << ", " << PRISMDcvUtil::connectNames[conn];
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ getTestId(test2, vrng, conn, term, 0),
                                                         /* utl_IPinML*/ digiPins,
                                                         /* FloatS1D  */ gainData,
                                                         /* expected  */ vexpect,
                                                         /* loLim     */ loLim,
                                                         /* hiLim     */ hiLim,
                                                         /* scaling   */ DCV::DLOG_SCALE_NONE,
                                                         /* units     */ DCV::DLOG_UNIT_NONE,
                                                         /* comment   */ comment.str().c_str());

                        // Datalog offset RTO, then offset RTI, both with the same limits.
                        // Offset RTI is the one that will be saved in the cal file.
                        comment.str("");
                        limitName.str("");
                        limitName << "dig_vcm_cal_" << PRISMDcvUtil::connectNames[conn] << "_offsetRTO_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] ;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                        comment << "offset RTO Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                        comment << ", " << PRISMDcvUtil::connectNames[conn];
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ getTestId(test3, vrng, conn, term, 0),
                                                         /* utl_IPinML*/ digiPins,
                                                         /* FloatS1D  */ offsetRTO,
                                                         /* expected  */ vexpect,
                                                         /* loLim     */ loLim,
                                                         /* hiLim     */ hiLim,
                                                         /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                         /* units     */ DCV::DLOG_UNIT_VOLT,
                                                         /* comment   */ comment.str().c_str());

                        comment.str("");
                        limitName.str("");
                        limitName << "dig_vcm_cal_" << PRISMDcvUtil::connectNames[conn] << "_offsetRTI_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] ;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                        comment << "offset RTI Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                        comment << ", " << PRISMDcvUtil::connectNames[conn];
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ getTestId(test4, vrng, conn, term, 0),
                                                         /* utl_IPinML*/ digiPins,
                                                         /* FloatS1D  */ offsetRTI,
                                                         /* expected  */ vexpect,
                                                         /* loLim     */ loLim,
                                                         /* hiLim     */ hiLim,
                                                         /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                         /* units     */ DCV::DLOG_UNIT_VOLT,
                                                         /* comment   */ comment.str().c_str());

                        if (testPassed || forceCalSave) {
                            // If cal values are valid or forceCalSave is set, save cal data here

                            int prevSlot = -1;
                            PHX_PRISM::PRISMBoardCalData *calData(0);
                            utl_IPinMLIter pinItr;
                            utl_IRFloatS1DIter gainItr(gainData, pinItr);
                            utl_IRFloatS1DIter offsetItr(offsetRTI, pinItr);
                            int inst = 0;
                            for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr) {
                                int slot = (*pinItr).GetBoardSlot();
                                if (slot != prevSlot) {
                                    // Get pointer to the cal data struct for the current slot.
                                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                                    prevSlot = slot;
                                    if (instr) {
                                        Core::InstrCal *p = Core::InstrCal::findCalTable(slot);
                                        calData = dynamic_cast<PHX_PRISM::PRISMBoardCalData *>(p);
                                        if (calData == 0) {
                                            std::ostringstream msg;
                                            msg << "Could not find cal table for PRISM slot " << slot ;
                                            COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
                                        }
                                    }
                                }
                                Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
                                // There should be only 1 ResourceItem in rsrc
                                Core::ResourceItem const &ritem(rsrc.getFirstResourceItem());

                                double coeffs1D[2] = {offsetRTI[inst], gainData[inst]};
                                Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
                                Core::HWContext::ResourcePusher push(hwc, rsrc);
                                // The double array is the coefficients C0, C1, etc. (offset, gain).
                                // Subscripts are [range][channel].  The calfile uses sequential
                                // indices for channel (0..7), not the raw testerbus resource
                                // numbers.
                                int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                                switch (conn) {
                                    case PRISMDcvUtil::sePlus:
                                        // TODO: Hi-Z cal factors saved for Lo-Z term
                                        // temporarily for Dave and Rich to evaluate if Lo-Z cal
                                        // is needed. If it is determined Lo-Z is not required,
                                        // the firmware should to be updated to remove Lo-Z from
                                        // cal hydrants.
                                        if (term == PRISMDcvUtil::HiZ) {
                                            calData->digitizer.dc.vcm.hizsep.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.vcm.termsep.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        else if (term == PRISMDcvUtil::LoZ) {
                                            calData->digitizer.dc.vcm.termsep.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        break;
                                    case PRISMDcvUtil::seMinus:
                                        if (term == PRISMDcvUtil::HiZ) {
                                            calData->digitizer.dc.vcm.hizsen.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.vcm.termsen.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        else if (term == PRISMDcvUtil::LoZ) {
                                            calData->digitizer.dc.vcm.termsen.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        break;
                                    case PRISMDcvUtil::differential:
                                        break;
                                }
                                ++inst;

                            }  // for pinItr
                        }  // if testPassed
                    }  // if (dcvMode == calibrate)
                    if (prismCage0Present) {
                        g_pmu->force(thc0Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->open_relay_cal_bus(thc0Slot, 1);
                        g_pmu->gate_on(thc0Slot, 1);
                    }
                    if (prismCage1Present) {
                        g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->open_relay_cal_bus(thc1Slot, 1);
                        g_pmu->gate_on(thc1Slot, 1);
                    }
                    DSP.SetCommonModeOffset(digPins, 0.0);  // de-glitch
                    PRISMDcvUtil::shortHfToLf(iPins);
                    DSP.SetDUTImpedance(digPNPins, 50.0);
                    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
                    DSP.Disconnect(digPNPins, DSP_LOOPBACK);
                    DSP.Disconnect(srcPins,  DSP_LOOPBACK);
                    PRISMDcvUtil::openHfToLf(iPins);
                }  // for vrng

                if (term == PRISMDcvUtil::HiZ)
                    // All channels are calibrated in parallel for HiZ term, so do not
                    // continue looping.
                    break;
            }  // for dItr
        }  // for term
    }  // for conn

    if ((dcvMode == DCV::calibrate) && (testPassed || forceCalSave)) {
        int prevSlot = -1;
        PHX_PRISM::PRISMBoardCalData *calData(0);
        utl_IPinMLIter pinItr;
        // int inst = 0;
        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            if (slot != prevSlot) {
                // Get pointer to the cal data struct for the current slot.
                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                prevSlot = slot;
                if (instr) {
                    Core::InstrCal *p = Core::InstrCal::findCalTable(slot);
                    calData = dynamic_cast<PHX_PRISM::PRISMBoardCalData *>(p);
                    if (calData == 0) {
                        std::ostringstream msg;
                        msg << "Could not find cal table for PRISM slot " << slot ;
                        COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
                    }
                }

                // Make another pass through the cal data, and calculate the averages.  Per the
                // revised PPS, the cal values to be saved are the average of SE+ and SE-
                // first-pass cal values.  The same average value will be saved for SE+, SE-, and
                // diff, and LoZ cal values are the same as HiZ.
                {
                    int prevSlot = -1;
                    PHX_PRISM::PRISMBoardCalData *calData(0);
                    PinML srcPins, digPins;
                    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
                    utl_IPinML digiPins   = UTL_GetInternalPinML(digPins);
                    utl_IPinMLIter pinItr;
                    for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr) {
                        int slot = (*pinItr).GetBoardSlot();
                        if (slot != prevSlot) {
                            // Get pointer to the cal data struct for the current slot.
                            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                            prevSlot = slot;
                            if (instr) {
                                Core::InstrCal *p = Core::InstrCal::findCalTable(slot);
                                calData = dynamic_cast<PHX_PRISM::PRISMBoardCalData *>(p);
                                if (calData == 0) {
                                    std::ostringstream msg;
                                    msg << "Could not find cal table for PRISM slot " << slot ;
                                    COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
                                }
                            }
                        }
                        for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
                            if (vrng == 2)
                                continue;  // The 5x gain range (0.4V) is not used.
                            Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
                            // There should be only 1 ResourceItem in rsrc
                            Core::ResourceItem const &ritem(rsrc.getFirstResourceItem());

                            double coeffsSePlus[2]  = {0.0, 1.0};
                            double coeffsSeMinus[2] = {0.0, 1.0};
                            double coeffsDiff[2]    = {0.0, 1.0};
                            Cosmos::ArrayOfDouble sePlusAoD (&coeffsSePlus[0],  2 /*size*/, false /*rflg*/);
                            Cosmos::ArrayOfDouble seMinusAoD(&coeffsSeMinus[0], 2 /*size*/, false /*rflg*/);
                            Cosmos::ArrayOfDouble diffAoD   (&coeffsDiff[0],    2 /*size*/, false /*rflg*/);
                            Core::HWContext::ResourcePusher push(hwc, rsrc);
                            int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                            // The double array is the coefficients C0, C1. (offset, gain).
                            // Subscripts are [range][channel].  The calfile uses zero-based sequential
                            // indices for channel (0..7).  Get the first-pass cal values from the cal
                            // data struct.
                            sePlusAoD  = calData->digitizer.dc.vcm.hizsep. accessElement()[vrng][chan].getDArray();
                            seMinusAoD = calData->digitizer.dc.vcm.hizsen. accessElement()[vrng][chan].getDArray();
                            diffAoD    = calData->digitizer.dc.vcm.hizdiff.accessElement()[vrng][chan].getDArray();
                            if (showDebug) {
                                cout << "chan " << chan << " Vrange " << vRanges[vrng];
                                cout << " hiz se+ offset, gain = " << sePlusAoD[0]  << ", " << sePlusAoD[1]  << endl;
                                cout << "chan " << chan << " Vrange " << vRanges[vrng];
                                cout << " hiz se- offset, gain = " << seMinusAoD[0] << ", " << seMinusAoD[1] << endl;
                            }
                            // Both offset and gain must be averaged.
                            sePlusAoD[0] = (sePlusAoD[0] + seMinusAoD[0]) / 2.0;
                            sePlusAoD[1] = (sePlusAoD[1] + seMinusAoD[1]) / 2.0;
                            diffAoD[0]   = seMinusAoD[0] = sePlusAoD[0];
                            diffAoD[1]   = seMinusAoD[1] = sePlusAoD[1];
                            if (showDebug) {
                                cout << "chan " << chan << " Vrange " << vRanges[vrng];
                                cout << " hiz/loz average offset, gain = " << diffAoD[0]  << ", " << diffAoD[1]  << endl;
                            }
                            // Now save the averaged cal values in all applicable locations in the cal
                            // data struct.
                            calData->digitizer.dc.vcm.hizsep  .accessElement()[vrng][chan].setDArray(sePlusAoD);
                            calData->digitizer.dc.vcm.termsep .accessElement()[vrng][chan].setDArray(sePlusAoD);
                            calData->digitizer.dc.vcm.hizsen  .accessElement()[vrng][chan].setDArray(seMinusAoD);
                            calData->digitizer.dc.vcm.termsen .accessElement()[vrng][chan].setDArray(seMinusAoD);
                            calData->digitizer.dc.vcm.hizdiff .accessElement()[vrng][chan].setDArray(diffAoD);
                            calData->digitizer.dc.vcm.termdiff.accessElement()[vrng][chan].setDArray(diffAoD);
                        }  // for vrng
                    }  // for pinItr
                }

                calData->digitizer.dc.vcm.writeDataToHw(hwc);
            }
        }
    }


    // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
    // the Input Termination Relays to keep input close to zero). Set THCtl
    // Vforce to 0V.
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    DSP.SetCommonModeOffset(digPins, 0.0);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::checkAllBusy(iPins);

    if (prismCage0Present) {
        g_pmu->force(thc0Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->open_relay_cal_bus(thc0Slot, 1);
        g_pmu->gate_on(thc0Slot, 1);
    }
    if (prismCage1Present) {
        g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->open_relay_cal_bus(thc1Slot, 1);
        g_pmu->gate_on(thc1Slot, 1);
    }
    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_DigVcmCal::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
}

// ---------------------------------------------------------------------------
