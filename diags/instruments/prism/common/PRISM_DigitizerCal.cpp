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
// Module: PRISM_DigitizerCal.cpp
//
// Purpose:
// Digitizer DC calibration.  For algorithm, See PRISM PPS
// http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/mockingbird_pps.docx
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_DigitizerCal.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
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
#include "support_lib/prism/config/prismConfigSupport.h"        // for getPairChannelRsrcItem()
#include <math.h>
#include "config/rack_hp34401/DMMGlobals.h"
#include "dmm/diag/DMMDiag.h"

//#define USE_DMM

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
    // The formula here allows up to 10 unique test points, up to 10 values for
    // everything else.
    int getTestId(int test, int vrange, int connection, int term, int tp, int misc)
    {
        int testid = (tp * 100) + (term * 1000) +
            (connection * 10000) + (vrange * 100000) + (misc * 10);
        testid = testid + (test * 1000000);
        return testid;
    }

    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    // Given a PRISM instrument slot, return the corresponding THCTL (central
    // PMU) slot.
    int getThcSlot(int slot)
    {
        int thcSlot(30);
        if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP"){
            if (slot > 31)
                thcSlot = 63;
            else
                thcSlot = 31;
        }
        else if (slot < 32)
            thcSlot = 30;    // DMDx crate 0
        else
            thcSlot = 62;    // DMDx crate 1
        return thcSlot;
    }


}

// Measure resistance of the cal path from THCTL current source to the PRISM
// cal bus relays.  The per-channel cal bus relays (CAL_REL register) must be
// open before calling this function.
// Args:
//   iPins - pin list to be measured.  Measure once per slot.
// Return:
//   a container, with one element for each slot measured.  Key is slot
//   number, second is resistance.
typedef std::map<int, double> resMapType;
static resMapType measureCalPathResistance(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
    using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO
    using namespace LTXC::PHX_PRISM;
    resMapType res;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        int slot = sItr.getSlotId();
        int thcSlot = getThcSlot(slot);
        g_pmu->init(thcSlot);
        g_pmu->set_measure_mode_voltage(thcSlot, 1, 10.0 /*vrange*/);

        // Close HF and LF only.
        unsigned state = 
            (CALBUS_HF_WE | CALBUS_HF) |
            (CALBUS_HS_WE | 0)         |
            (CALBUS_LF_WE | CALBUS_LF) |
            (CALBUS_LS_WE | 0)         ;
        PRISMDcvUtil::connectCalBusToBackplane((*sItr), CALBUS, state);

        // Short HF to LF at the PRISM card edge, force current and measure
        // voltage on THCTL.  This will determine the resistance of the THCTL
        // and backplane path.
        state = PRISMDcvUtil::GPIO_DISCONNECT;
        //                     GPIO1                           GPIO4
        state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT ;
        PRISMDcvUtil::connectCalBusToBackplane((*sItr), GPIO, state);

        double iForce = 0.016;
        double vplus = 0.0, vminus = 0.0;
        g_pmu->gate_off(slot, 1);
        g_pmu->open_relay_cal_bus(slot, 1);
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", true);
        hwc.usDelay().wait(reg.getTag(1000).get());
        g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/,  1.0*iForce, 100.0e-3, DcvPmu::ForceCurrent);
        g_pmu->close_relay_cal_bus(slot, 1);
        g_pmu->gate_on(slot, 1);
        g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/, -1.0*iForce, 100.0e-3, DcvPmu::ForceCurrent);
        g_pmu->close_relay_cal_bus(slot, 1);
        // 2019-10-16:  Leave the Vmeter disconnected.  It's not needed
        // for ADC HiZ chk/cal/vrf, and it contributes leakage current.
        PRISMDcvUtil::thctlConnectVmeter(thcSlot, /*viaHfLf=*/true, /*connect=*/false);
        g_pmu->gate_on(slot, 1);
        hwc.usDelay().wait(reg.getTag(1000).get());
        g_pmu->measure(slot, 1, &vplus);

        // Force positive current last -- there seems to be a bug in
        // Thctl_DcvPmu or in system_phx driver that messes up subsequent
        // FI operations in the main body of ADC LoZ cal.
        g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/,  1.0*iForce, 100.0e-3, DcvPmu::ForceCurrent);
        g_pmu->gate_on(slot, 1);
        hwc.usDelay().wait(reg.getTag(1000).get());
        g_pmu->measure(slot, 1, &vminus);

        double Rthctl = fabs((vplus - vminus) / (2.0*iForce));

        if (showDebug) {
            cout << " vplus = " << vplus ;
            cout << " vminus = " << vminus ;
            cout << " Rthctl = " << Rthctl ;
            cout << endl;
        }
        res[slot] = Rthctl;

        double expect=0.0, lolim=0.0, hilim=0.0;
        string limitName = "thc_path_resistance";
        DiagSupportLib::GetTaskLimits(limitName.c_str(), expect, lolim, hilim, 0.0, 0.0, 0.0);
        DCV::GenericDlog::DLog(
                         /* testID    */ getTestId(test1, 0, 0, 0, 0, 4),
                         /* slot,chan */ slot, 0,
                         /* actual    */ Rthctl,
                         /* expected  */ expect,
                         /* loLim     */ lolim,
                         /* hiLim     */ hilim,
                         /* scaling   */ DCV::DLOG_SCALE_AUTO,
                         /* units     */ DCV::DLOG_UNIT_OHM,
                         /* comment   */ "Thc/Vtref Path Resistance");

        // Force 0V and remove the short on the cal bus.
        // But first set current near zero.
        g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/,  0.02*iForce, 100.0e-3, DcvPmu::ForceCurrent);
        g_pmu->gate_on(slot, 1);
        hwc.usDelay().wait(reg.getTag(1000).get());
        g_pmu->gate_off(slot, 1);
        g_pmu->open_relay_cal_bus(slot, 1);
        g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/, 0.0, 100.0e-3, DcvPmu::ForceVoltage);
        g_pmu->close_relay_cal_bus(slot, 1);
        g_pmu->gate_on(slot, 1);
        PRISMDcvUtil::connectCalBusToBackplane((*sItr), GPIO, PRISMDcvUtil::GPIO_DISCONNECT);
        PRISMDcvUtil::connectCalBusToBackplane((*sItr), CALBUS, PRISMDcvUtil::CAL_BUS_DISCONNECT);
        systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);
        hwc.usDelay().wait(reg.getTag(1000).get());

        if (1) {
            g_pmu->force(slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            g_pmu->open_relay_cal_bus(slot, 1);
            g_pmu->gate_on(slot, 1);
            if (1  /*kelvinOnPrism*/) {
                PRISMDcvUtil::thctlVforceMode(slot, true); // Restore Vforce with local sense
            }
        }
    }  // for SlotRsrcIter
    return res;
}

#ifdef USE_DMM
// Connect DMM to measure voltage via the backplane sense lines
static void connectDMM(int slot, bool connect)
{
    //UTL_SYSTEMDIAG::SetRelay(slot, "R_BHG_DHG",   connect);
    UTL_SYSTEMDIAG::SetRelay(slot, "R_BHF_DHF",   false);
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHF_N", connect);
    UTL_SYSTEMDIAG::SetRelay(slot, "R_BLF_DLF",   false);
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLF_N", connect);
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BHS_DHS_N", connect);
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BLS_DLS_N", connect);
}
#endif

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_DigitizerCal::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    int nSamples = 256;  // ENOB = 4
    double sampleRate = 400e+6;  // Max rate for PRISM
    // 1 usec should make the digitizer start bug evident.  15 usec should mask
    // it.
    int dig_start_delay = 1;   // digitizer start delay in usec
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));


    PinM dmmPin;
    // Find the installed system DMM and assign value to "dmmPin."
    Core::Resource systemDmm(SYSTEM_METER_NAME);
#ifdef USE_DMM
    if (systemDmm.empty())
        COSMOS_THROW(Cosmos::RuntimeError, "No System meter detected",
        "Please properly connect the System meter (data bus and calbus connectors)");
    // Define the Unison PinM object for the system meter.  This pin object
    // is needed for all calls to the Unison DMM driver.
    utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
    dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
    DMMDIAG.Initialize(dmmPin);
    DMMDIAG.SetVoltageConfig(dmmPin, 10.0, 1.0e-5);
    DMMDIAG.SetInputImpedance(dmmPin, 10.0e+9);
    DMMDIAG.setTimeout(dmmPin, 5.0);
    DMMDIAG.setNPLC(dmmPin, DMM_MODE_MEASURE_V, 100.0);
    cout << "using DMM for reference measurement" << endl;
#endif

    bool testPassed = true;
    // int testID = 0;
    int verbose = 0;
    int dcvMode = 0;
    bool forceCalSave = false;
    bool calLoZ = false;
    bool enable0p2V = false;
    bool kelvinOnPrism = true;
    bool enableDiffCal = true;
    bool enableSEPlusCal = true;
    bool enableSEMinusCal = true;
    bool enableLogRs = true;
    using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
    using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO
    using namespace LTXC::PHX_PRISM;

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("dig_start_delay", dig_start_delay);
    DiagSupportLib::GetCharParameter("forceCalSave", forceCalSave);
    DiagSupportLib::GetCharParameter("calLoZ", calLoZ);  // enable cal for 50 ohm term
    DiagSupportLib::GetCharParameter("enable0p2V", enable0p2V);  // enable cal for the 0.2V range
    DiagSupportLib::GetCharParameter("kelvinOnPrism", kelvinOnPrism);
    DiagSupportLib::GetCharParameter("enableLogRs", enableLogRs);
    //
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    DiagSupportLib::GetTaskParameter("enableDiffCal", enableDiffCal, true /*default*/);
    DiagSupportLib::GetTaskParameter("enableSEPlusCal", enableSEPlusCal, true /*default*/);
    DiagSupportLib::GetTaskParameter("enableSEMinusCal", enableSEMinusCal, true /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int minPrismSlot(999);
    int maxPrismSlot(-1);
    bool prismCage0Present(false);
    bool prismCage1Present(false);
    // Determine first and last PRISM slot, first and second cage presence, and
    // initialize all cal values to default.
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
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
                calData.digitizer.dc.adc.writeDefaultsToHw(hwc);
                if (enableDiffCal) {
                    calData.digitizer.dc.vcm.writeDefaultsToHw(hwc);
                }
            }
        }
    }

    // Measure THCTL and backplane path resistance for each PRISM slot.  Since
    // this also includes resistance of the PRISM cal bus relays, it is
    // measured and saved per slot.
    resMapType calPathResistance = measureCalPathResistance(iPins);

    Core::Resource thc0("IMA0_THC");
    Core::Resource thc1("IMA1_THC");
    int thc0Slot(-1);
    int thc1Slot(-1);
    if (! thc0.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc0Slot = thc0.getFirstResourceItem().getSlotId();
        g_pmu->init(thc0Slot);
        // 2019-10-16:  Leave the Vmeter disconnected.  It's not needed
        // for ADC HiZ chk/cal/vrf, and it contributes leakage current.
        PRISMDcvUtil::thctlConnectVmeter(thc0Slot, /*viaHfLf=*/true, /*connect=*/false);  // disconnect Vmeter
#ifdef USE_DMM
        connectDMM(thc0Slot, true);
#endif
    }
    if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc1Slot = thc1.getFirstResourceItem().getSlotId();
        g_pmu->init(thc1Slot);
        PRISMDcvUtil::thctlConnectVmeter(thc1Slot, /*viaHfLf=*/true, /*connect=*/false);  // disconnect Vmeter
#ifdef USE_DMM
        connectDMM(thc1Slot, true);
#endif
    }

    for (int _conn=PRISMDcvUtil::sePlus; _conn <= PRISMDcvUtil::differential; ++_conn) {
        PRISMDcvUtil::connectType conn = static_cast<PRISMDcvUtil::connectType>(_conn);

        if ((conn==PRISMDcvUtil::sePlus)        && (!enableSEPlusCal))  continue;
        if ((conn==PRISMDcvUtil::seMinus)       && (!enableSEMinusCal)) continue;
        if ((conn==PRISMDcvUtil::differential)  && (!enableDiffCal))    continue;

        // The algorithms for SE+, SE- and differential differ slightly.  The
        // differences are handled by 'if' statements within the for loop
        // structure.

        // The LoZ algorithm requires calibrating one pin at a time, because of
        // THCtl loading limitations.
        for (int term= PRISMDcvUtil::HiZ; term <= PRISMDcvUtil::LoZ; ++term) {
            // Copy the pin list(s), because they will be reduced to a single pin
            // for Low-Z term.  For Hi-Z term, digPins is 8 user channels; for
            // LoZ, digPins is a single pin.  Same goes for digiPins, etc.
            if ((term == PRISMDcvUtil::LoZ) && (!calLoZ))
                continue;
            Core::Resource testChansRsrc("DIGPRISM");
            testChansRsrc &= allPinsRsrc;
            // For DSP.Connect and a couple other places, we must specify whether we
            // want the SE+, SE-, or diff (both) pins.  Everywhere else, we want a
            // single pin per user channel.
            PinML digPNPins;
            if (conn == PRISMDcvUtil::differential)
                // Do this to avoid iterating through diff pins twice.
                PRISMDcvUtil::getSrcDigPins(iPins, PRISMDcvUtil::sePlus, PRISMDcvUtil::aPins, srcPins, digPNPins);
            else
                PRISMDcvUtil::getSrcDigPins(iPins, conn, PRISMDcvUtil::aPins, srcPins, digPNPins);
            digPins = digPNPins;
            utl_IPinML digiPins   = UTL_GetInternalPinML(digPins);
            utl_IPinML srciPins   = UTL_GetInternalPinML(srcPins);
            utl_IPinML digiPNPins = UTL_GetInternalPinML(digPNPins);
            for (PHX_PRISM::DigChannelGroupIter dItr(allPinsRsrc); !dItr.atEnd(); ++dItr) {
                if (term == PRISMDcvUtil::LoZ) {
                    testChansRsrc = (*dItr);
                    // DigChannelGroupIter yields a resource that includes AP, AN, BP, and BN for
                    // all selected channels.  AP happens to be the first resource in that group.
                    // We need to select the AP resource (sub-channel) for SE+ testing, or the BP
                    // resource for SE- testing, or both for differential.
                    if (conn == PRISMDcvUtil::sePlus) {
                        testChansRsrc &= Core::Resource("PRISM_DIG_P");
                        testChansRsrc &= Core::Resource("PRISM_DIG_A");
                    }
                    else if (conn == PRISMDcvUtil::seMinus) {
                        testChansRsrc &= Core::Resource("PRISM_DIG_N");
                        testChansRsrc &= Core::Resource("PRISM_DIG_A");
                    }
                    int pgid = (utl_PinSRec::Lookup(testChansRsrc.getFirstResourceItem())).GetPgid();
                    digPins = UTL_GetPinMLFromPgid(pgid);
                    digPNPins = digPins;
                    digiPins = UTL_GetInternalPinML(digPins);
                    srciPins = UTL_GetInternalPinML(srcPins);
                    srcPins = UTL_GetPinMLFromPgid(srciPins.GetPgid());
                }  // term == PRISMDcvUtil::LoZ

                unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
                FloatM2D digData = UTL_VOID;
                FloatM2D simData(numDigPins, nSamples, 0);

                // The test points represent the THCTL force voltage; the proper DIG VCM
                // voltage can be calculated from that.  Subscripts are voltage range
                // (major) and test point (minor).
                double const calPoints[4][3] = {
                    {  1.6, -1.6,  0.0 },
                    {  0.8, -0.8,  0.0 },
                    {  0.0,  0.0,  0.0 },  // 5x gain range not used.
                    { 0.16, -0.16, 0.0 },
                };
                // For LoZ cal, always force positive current, and swap cal bus Hi/Lo to get
                // negative current at the dig input.  This is per the LoZ cal strategy document.
                // 2019-08-01:  always positive for LoZ diff only.  SE+/- may
                // force negative current.
                double const calPointsLoZ[4][3] = {
                    {  0.016,   0.004,   0.001  },
                    {  0.008,   0.002,   0.0005 },
                    {  0.0,     0.0,     0.0    },  // 5x gain range not used.
                    {  0.0016,  0.0004,  0.0001 },
                };
                double const chkPoints[4][5] = {
                    {  1.6,  0.4,  0.0, -0.4,  -1.6   },
                    {  0.8,  0.2,  0.0, -0.2,  -0.8   },
                    {  0.0,  0.0,  0.0,  0.0,   0.0   },
                    {  0.16, 0.04, 0.0, -0.04, -0.16  },
                };
                double const chkPointsLoZ[4][6] = {
                    // Note, THCTL cannot force zero current.
                    {  -0.020,   -0.010,   -0.001,   0.001,  0.010,  0.020  },
                    {  -0.010,   -0.005,   -0.0005,  0.0005, 0.005,  0.010  },
                    {   0.0,      0.0,      0.0,     0.0,    0.0,    0.0    },
                    {  -0.0020,  -0.0010,  -0.0002,  0.0002, 0.0010, 0.0020 },
                };
                double const vrfPoints[4][9] = {
                    {  0.4,  0.8,  1.6,  2.0,  0.0, -0.4,  -0.8,  -1.6,  -2.0 },
                    {  0.2,  0.4,  0.8,  1.0,  0.0, -0.2,  -0.4,  -0.8,  -1.0 },
                    {  0.0,  0.0,  0.0,  0.0,  0.0,  0.0,   0.0,   0.0,  -0.0 },
                    {  0.04, 0.08, 0.16, 0.2,  0.0, -0.04, -0.08, -0.16, -0.2 },
                };
#if 1
                double const vrfPointsLoZ[4][8] = {
                    // Note, THCTL cannot force zero current.
                    {   0.020,    0.016,    0.010,    0.002,   0.001,   -0.010,  -0.016,  -0.020  },
                    {   0.010,    0.008,    0.005,    0.0010,  0.0005,  -0.005,  -0.008,  -0.010  },
                    {   0.0,      0.0,      0.0,      0.0,     0.0,      0.0,     0.0,     0.0    },
                    {   0.0020,   0.0016,   0.0010,   0.0002,  0.0001,  -0.0010, -0.0016, -0.0020 },
                };
#else
                double const vrfPointsLoZ[4][6] = {
                    // Note, THCTL cannot force zero current.
                    {   0.020,    0.010,    0.001,   -0.001,  -0.010,  -0.020  },
                    {   0.010,    0.005,    0.0005,  -0.0005, -0.005,  -0.010  },
                    {   0.0,      0.0,      0.0,      0.0,     0.0,     0.0    },
                    {   0.0020,   0.0010,   0.0001,  -0.0001, -0.0010, -0.0020 },
                };
#endif
                FloatS2D testPoints;
                switch (dcvMode) {
                    case DCV::checker:
                        if (term == PRISMDcvUtil::LoZ)
                            testPoints = chkPointsLoZ;
                        else
                            testPoints = chkPoints;
                        break;
                    case DCV::calibrate:
                        if (term == PRISMDcvUtil::LoZ)
                            testPoints = calPointsLoZ;
                        else
                            testPoints = calPoints;
                        break;
                    case DCV::verify:
                        if (term == PRISMDcvUtil::LoZ)
                            testPoints = vrfPointsLoZ;
                        else
                            testPoints = vrfPoints;
                        break;
                }
                unsigned const numTestPointsPerRange = testPoints[0].GetSize();
                // These are the Digitizer voltage ranges
                double vRanges[] = {2.0, 1.0, 0.4, 0.2};
                unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);

                for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
                    if (vrng == 2)
                        continue;  // The 5x gain range (0.4V) is not used.
                    if ((vrng == PRISMDcvUtil::gain10) && (!enable0p2V))
                        continue;  // skip the 0.2V range unless it is enabled.
                    double vrange = vRanges[vrng];
                    FloatS1D y1Data(numDigPins);
                    FloatS1D y2Data(numDigPins);
                    // y3 is the 3rd calpoint (measured offset).
                    FloatS1D y3Data(numDigPins);
                    FloatS1D v1ThcData(numDigPins);
                    FloatS1D v2ThcData(numDigPins);
                    FloatS1D seriesResistance(numDigPins);
                    FloatS1D gainData(numDigPins);
                    FloatS1D offsetRTO(numDigPins);   // referred to output
                    FloatS1D offsetRTI(numDigPins);   // referred to input
                    for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {

                        // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
                        // the Input Termination Relays to keep input close to zero). Set THCtl
                        // Vforce to 0V.
                        hwc.usDelay().wait(); // Wait for all queued tag delays.
                        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                        if (prismCage0Present) {
                            g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc0Slot, 1);
                            // 2019-10-16:  Leave the Vmeter disconnected.  It's not needed
                            // for ADC HiZ chk/cal/vrf, and it contributes leakage current.
                            PRISMDcvUtil::thctlConnectVmeter(thc0Slot, /*viaHfLf=*/true, /*connect=*/false);

                            // false = open, true = closed
                            // Establish Kelvin sense point on PRISM; do not
                            // Kelvin on THCTL.  K9, K11, K48, K14,
                            // closed, K15, K10, K12 open.  Order matters, either
                            // K9 or K10 must be closed at all times.
                            if (kelvinOnPrism) {
                                PRISMDcvUtil::thctlVforceMode(thc0Slot, /*localsense=*/false);
                            }
                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present) {
                            g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc1Slot, 1);
                            PRISMDcvUtil::thctlConnectVmeter(thc1Slot, /*viaHfLf=*/true, /*connect=*/false);

                            if (kelvinOnPrism) {
                                PRISMDcvUtil::thctlVforceMode(thc1Slot, /*localsense=*/false);
                            }
                            g_pmu->gate_on(thc1Slot, 1);
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

                        // Set Internal VCM_DAC (Digitizer) to 0V
                        // Close Relay to internal VCM_DAC
                        DSP.SetCommonModeOffset(digPins, 0.0);
                        PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect);

                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

                        Core::HWContext::ResourcePusher push(hwc, testChansRsrc);

                        // Close MB_DIG_Loop_P, MB_DIG_P & MB_DIG_Loop_N, MB_DIG_N Switches
                        // as appropriate for the selected connection mode.
                        // Program all channels Input Impedance to Hi-Z (Open the Input Termination Relays)
                        // Use DSP.Connect to select the right cal values.
                        // Use PRISMDcvUtil::connectLoopback to get the specialized
                        // connections needed.
                        // DUT_CONNECT_DUT_CON controls cal value selection in the FPGA for
                        // SE+,SE-,diff.  (DSP.Connect)
                        // DIG_REL_TERM controls cal value selection for HiZ/term (DSP.SetDUTTermination).
                        // DIG_REL_GAIN_CTL controls cal value selection for gain 1,2,5,10x.  (DSP.SetRange)
                        // On the SRC side of the instrument, SRC_REL_RNG_SEL controls cal value selection
                        // for SRC_VCM_CAL and SRC_VOS_CAL.
                        // The reason for having connect followed immediately by disconnect is
                        // because the PRISM driver requires that AWG be connected before DIG to
                        // avoid glitching / hot switches.  Here, the THCTL substitues for the AWG
                        // as the known force voltage.

                        DSP.SetDUTImpedance(digPNPins, 50.0);
                        PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                PRISMDcvUtil::shortHfToLf(digiPins);
                                PRISMDcvUtil::closeCalRel(digiPins);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                // DSP_TO_DUT is used here because we need to
                                // have the correct cal values loaded for
                                // Verify, but DSP_LOOPBACK causes glitches at
                                // the MEMS switches.
                                // TODO:  Connect for srcPins may be unnecessary.
                                DSP.Connect(srcPins,   DSP_TO_DUT, DSP_MODE_SE);
                                DSP.Connect(digPNPins, DSP_TO_DUT, DSP_MODE_SE);
                                PRISMDcvUtil::connectLoopback(digiPins, true /*connect*/,
                                                              PRISMDcvUtil::sePlus, PRISMDcvUtil::digLoop);
                                // disconnect DUT_AP and DUT_AN using DBG_DUT_CONNECT1
                                PRISMDcvUtil::connectDutPath(srciPins, false /*A pins*/, false /*disconnect*/,
                                                              PRISMDcvUtil::sePlus, PRISMDcvUtil::fullLoop);
                                PRISMDcvUtil::connectDutPath(digiPins, false /*A pins*/, false /*disconnect*/,
                                                              PRISMDcvUtil::sePlus, PRISMDcvUtil::fullLoop);
                                // Notice that SE- term relay is closed for SE+ cal.
                                hwc.usDelay().wait(reg.getTag(1000).get());
                                // Opening the term+ relay will cause a glitch on the dig input,
                                // because of the input bias current of the amp.  This is okay,
                                // because the MEMS loopback is already established.
                                PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                                                              PRISMDcvUtil::sePlus, PRISMDcvUtil::awgLoop);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                PRISMDcvUtil::openHfToLf(digiPins);
                                PRISMDcvUtil::openCalRel(digiPins);
                                break;
                            case PRISMDcvUtil::seMinus:
                                // Glitch prevention - next 3 lines
                                PRISMDcvUtil::shortHfToLf(digiPins);
                                PRISMDcvUtil::closeCalRel(digiPins);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                // See comment above.
                                DSP.Connect(srcPins,   DSP_TO_DUT, DSP_MODE_SE);
                                DSP.Connect(digPNPins, DSP_TO_DUT, DSP_MODE_SE);
                                PRISMDcvUtil::connectLoopback(digiPins, true /*connect*/,
                                                              PRISMDcvUtil::seMinus, PRISMDcvUtil::digLoop);
                                // disconnect DUT_AP and DUT_AN using DBG_DUT_CONNECT1
                                PRISMDcvUtil::connectDutPath(srciPins, false /*A pins*/, false /*disconnect*/,
                                                              PRISMDcvUtil::seMinus, PRISMDcvUtil::fullLoop);
                                PRISMDcvUtil::connectDutPath(digiPins, false /*A pins*/, false /*disconnect*/,
                                                              PRISMDcvUtil::seMinus, PRISMDcvUtil::fullLoop);
                                // Notice that SE+ term relay is closed for SE- cal.
                                hwc.usDelay().wait(reg.getTag(1000).get());
                                // Opening the term+ relay will cause a glitch on the dig input,
                                // because of the input bias current of the amp.  This is okay,
                                // because the MEMS loopback is already established.
                                // Update: Term switch connection chnaged
                                // moved down to avoid glitch
                                PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                                                              PRISMDcvUtil::seMinus, PRISMDcvUtil::awgLoop);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                PRISMDcvUtil::openHfToLf(digiPins);
                                PRISMDcvUtil::openCalRel(digiPins);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                break;
                            case PRISMDcvUtil::differential:
                                PRISMDcvUtil::shortHfToLf(digiPins);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                //DSP.Connect(srcPins,   DSP_LOOPBACK, DSP_MODE_DIFF);
                                PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                                // See comment above.
                                DSP.Connect(digPNPins, DSP_TO_DUT, DSP_MODE_DIFF);
                                // Glitch seen here when Vforce < 0.  Nothing further to be done,
                                // cal bus is already shorted to gnd.
                                PRISMDcvUtil::connectLoopback(digiPins, true /*connect*/,
                                                              PRISMDcvUtil::differential, PRISMDcvUtil::digLoop);
                                // disconnect DUT_AP and DUT_AN using DBG_DUT_CONNECT1
                                PRISMDcvUtil::connectDutPath(srciPins, false /*A pins*/, false /*disconnect*/,
                                                              PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
                                PRISMDcvUtil::connectDutPath(digiPins, false /*A pins*/, false /*disconnect*/,
                                                              PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                                                              PRISMDcvUtil::differential, PRISMDcvUtil::awgLoop);
                                hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                                PRISMDcvUtil::openHfToLf(digiPins);
                                break;
                        }
                        // For Lo-Z term, ignore the above, and terminate both + and -
                        // inputs with 50 ohms.  One input is being driven by THCtl, the
                        // other is held at virtual ground by DIG VCM.
                        if (term == PRISMDcvUtil::LoZ) {
                            PRISMDcvUtil::setTermination(digiPins, PRISMDcvUtil::LoZ);
                        }

                        // Close all eight channel Cal_Hi_Bus, Cal_Lo_Bus Relays
                        // For LoZ termination, close relays only for the channel under
                        // test, to avoid overloading the THCtl voltage source.
                        // For LoZ, we also want to close both Hi and Lo, so the current can return
                        // to the THCTL.
                        unsigned state=0;
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                state = (CAL_REL_CAL_LO_WE | 0) |
                                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                                if (term == PRISMDcvUtil::LoZ)
                                    state |= (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO);
                                break;
                            case PRISMDcvUtil::seMinus:
                                state = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                                    (CAL_REL_CAL_HI_WE | 0);
                                if (term == PRISMDcvUtil::LoZ)
                                    state |= (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                                break;
                            case PRISMDcvUtil::differential:
                                state = (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
                                break;
                        }
                        for (Core::SegmentRsrcIter sItr(testChansRsrc); !sItr.atEnd(); ++sItr) {
                            // For LoZ, testChansRsrc is already filtered to a
                            // single channel.
                            reg.setResource(*sItr);
                            // Falling edge glitch was seen here, ok because loopback path is
                            // already established.
                            reg.write(CAL_REL, state);
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

                        // Close the per-board cal bus relays (BHF_KHF, KHF_PHF, BLF_KLF,
                        // KLF_PLF, etc.) to connect the THCtl
                        PRISMDcvUtil::shortHfToLf(digiPins);
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                        bool calBusSwapped = false;
                        if (term == PRISMDcvUtil::LoZ) {
                            // Cal bus sense lines should be OPEN for LoZ cal (THCTL forcing current).
                            // 2019-08-13:  close sense lines, per Dave and Rich.
                            unsigned data = 
                                (CALBUS_HF_WE | CALBUS_HF) |
                                (CALBUS_HS_WE | CALBUS_HS) |
                                (CALBUS_LF_WE | CALBUS_LF) |
                                (CALBUS_LS_WE | CALBUS_LS) ;
                            PRISMDcvUtil::connectCalBusToBackplane(digiPins, CALBUS, data);
                        }
                        else
                            PRISMDcvUtil::connectCalBusToBackplane(digiPins, CALBUS, PRISMDcvUtil::CAL_BUS_CONNECT);
                        state = PRISMDcvUtil::GPIO_DISCONNECT;
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                if (term == PRISMDcvUtil::LoZ) {
                                    // Do not connect KLF_GND if forcing current with THCTL.
                                    state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT ;
                                }
                                else if (kelvinOnPrism)
                                    state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT | PRISMDcvUtil::KLF_GND_CONNECT;
                                else
                                    state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT ;
                                break;
                            case PRISMDcvUtil::seMinus:
                                if (term == PRISMDcvUtil::LoZ) {
                                    state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT ;
                                    calBusSwapped = true;
                                }
                                else if (kelvinOnPrism)
                                    state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT | PRISMDcvUtil::KLF_GND_CONNECT;
                                else
                                    state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT ;
                                break;
                            case PRISMDcvUtil::differential:
                                if ((tp+1) > numTestPointsPerRange) {
                                    COSMOS_THROW(Cosmos::RuntimeError, "Array bounds overrun", "");
                                }
                                if ((testPoints[vrng][tp] < 0.0) && (term == PRISMDcvUtil::HiZ)) {
                                    calBusSwapped = true;
                                    if ((term == PRISMDcvUtil::LoZ) && (dcvMode == DCV::calibrate))
                                        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT ;
                                    else if ((term == PRISMDcvUtil::LoZ) && (dcvMode != DCV::calibrate)) {
                                        state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT ;
                                        calBusSwapped = false;
                                    }
                                    else if (kelvinOnPrism)
                                        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT | PRISMDcvUtil::KLF_GND_CONNECT;
                                    else
                                        state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PHF_CONNECT ;
                                }
                                else  {
                                    if (term == PRISMDcvUtil::LoZ)
                                        state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT ;
                                    else if (kelvinOnPrism)
                                        state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT | PRISMDcvUtil::KLF_GND_CONNECT;
                                    else
                                        state |= PRISMDcvUtil::KHF_PHF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT ;
                                    calBusSwapped = false;
                                }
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
                                PRISMDcvUtil::setTermination(digiPins,
                                    static_cast<PRISMDcvUtil::terminationType>(term));
                                vforce = fabs(vforce);
                                break;
                        }
                        DSP.SetDUTImpedance(digPNPins, (term==PRISMDcvUtil::HiZ) ? DBL_MAX : 50.0);                         
                        if (prismCage0Present) {
                            g_pmu->force(thc0Slot, 1, vforce, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc0Slot, 1);
                            PRISMDcvUtil::thctlConnectVmeter(thc0Slot, /*viaHfLf=*/true, /*connect=*/false);
                            if ((kelvinOnPrism) && (term == PRISMDcvUtil::HiZ)) {
                                PRISMDcvUtil::thctlVforceMode(thc0Slot, /*localsense=*/false);
                            }

                            g_pmu->gate_on(thc0Slot, 1);
                        }
                        if (prismCage1Present) {
                            g_pmu->force(thc1Slot, 1, vforce, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->close_relay_cal_bus(thc1Slot, 1);
                            PRISMDcvUtil::thctlConnectVmeter(thc1Slot, /*viaHfLf=*/true, /*connect=*/false);
                            if ((kelvinOnPrism) && (term == PRISMDcvUtil::HiZ)) {
                                PRISMDcvUtil::thctlVforceMode(thc1Slot, /*localsense=*/false);
                            }

                            g_pmu->gate_on(thc1Slot, 1);
                        }

                        double iForce = 0.0;  // Amps
                        double iRange = 0.0;
                        if (term == PRISMDcvUtil::LoZ) {
                            if ((tp > 1) && (dcvMode == DCV::calibrate))
                                // When forcing current, calibrate only at
                                // +iForce and - iForce.
                                break;
                            // For LoZ cal/chk/vrf, force current, not voltage.
                            iForce = testPoints[vrng][tp];
                            if (conn == PRISMDcvUtil::differential)
                                iForce = (iForce);
                            else
                                iForce /= 2.0;
                            int slot = dItr.getSlotId();
                            PRISMDcvUtil::shortHfToLf(digiPins);
                            // Force voltage b4 forcing current to work-around a weird bug in Thctl_DcvPmu
                            if (vrng > 1)
                                iRange = 10.0e-3;
                            else
                                iRange = 100.0e-3;
                            g_pmu->force(slot, 1, 1.6, 16.0/*vrange*/, 0.0, iRange, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(slot, 1);
                            g_pmu->gate_off(slot, 1);
                            g_pmu->open_relay_cal_bus(slot, 1);
                            // Force opposite polarity first, to work around bug in thc_pmu.
                            g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/, -1.0 * iForce, iRange, DcvPmu::ForceCurrent);
                            g_pmu->close_relay_cal_bus(slot, 1);
                            g_pmu->gate_on(slot, 1);
                            g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/, iForce, iRange, DcvPmu::ForceCurrent);
                            g_pmu->close_relay_cal_bus(slot, 1);
                            g_pmu->gate_on(slot, 1);
                            int thcSlot = getThcSlot(slot);
                            // Per discussion with Rich and Dave 2019-08-13, when THC is forcing
                            // current, measure voltage on the sense lines, and open the Vforce
                            // switches to the sense lines.
                            {
                                PRISMDcvUtil::thctlConnectVmeter(thcSlot, /*viaHfLf=*/false, /*connect=*/true);
                            }
                            hwc.usDelay().wait(reg.getTag(1000).get());
                            PRISMDcvUtil::checkAllBusy(digiPins);
                            PRISMDcvUtil::openHfToLf(digiPins);
                            // Per SPR177697, open K27 on THCTL and close KLF_GND (GPIO5) on PRISM.
                            unsigned state = PRISMDcvUtil::KLF_GND_CONNECT;
                            PRISMDcvUtil::connectCalBusToBackplane(digiPins, GPIO, state);
                        }  // if LoZ

                        // Wait for voltage to settle
                        hwc.usDelay().wait(reg.getTag(1000).get());
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                            case PRISMDcvUtil::seMinus:
                                break;
                            case PRISMDcvUtil::differential:
                                // Set Internal VCM_DAC (Digitizer) to 1/2 of the THCtl Vforce
                                DSP.SetCommonModeOffset(digPins, (vforce / 2.0));
                                break;
                        }
                        double digVcm = 0.0;
                        if (term == PRISMDcvUtil::LoZ) {
                            // THCTL is forcing current.  Set Internal VCM_DAC
                            // (Digitizer) to 1/2 of the expected voltage at
                            // the digitizer inputs.
                            switch (conn) {
                                case PRISMDcvUtil::sePlus:
                                case PRISMDcvUtil::seMinus:
                                    digVcm = 0.0;
                                    break;
                                case PRISMDcvUtil::differential:
                                    digVcm = (iForce*100.0) / 2.0;
                                    break;
                            }
                            DSP.SetCommonModeOffset(digPins, digVcm);
                        }

                        // Allow signal to settle before starting DIG.
                        hwc.usDelay().wait(reg.getTag(1000).get());
                        // Meas. from ADC, Y1(1.6V). Recommend Average 256 (4 additional Bits)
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
                        double pctReadingLo = 0.0;
                        double pctReadingHi = 0.0;
                        double offsetLoLim    = 0.0;  // Absolute qty of error per range
                        double offsetHiLim    = 0.0;
                        stringstream limitName;    // % of reading
                        limitName.str("");
                        limitName << "dig_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                        limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                  << "_pct";
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, pctReadingLo, pctReadingHi, 0.0, 0.0, 0.0);

                        limitName.str("");
                        limitName << "dig_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                        limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                  << "_abs_of_range" ;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);

                        if (isSim() && (dcvMode == DCV::calibrate)) {
                            if (term == PRISMDcvUtil::LoZ) {
                                // Array subscript is [connection].
                                // Values are are for the 1.0V range; lower range values are
                                // obtained by simple division.
//                                 double y1SimVal[3] =
//                                     //  SE+     SE-    diff
//                                     {  1.600,  1.600,  1.600, };
//                                 double y2SimVal[3] =
//                                     {  -1.600,  -1.600,  -1.600, };
                                vexpect = iForce * 100.0;
                            }  // LoZ
                            else {
                                // Simulated array values come from the "handy dc cal
                                // spreadsheet." Subscripts are [termination][connection].
                                // Values are are for the 1.0V range; lower range values are
                                // obtained by simple division.
                                double y1SimVal[2][3] = {
                                    //  SE+     SE-    diff
                                    {  0.42399, -0.41891,  0.84501 },  // HiZ
                                    {  0.42087, -0.41454,  0.84165 },  // term
                                };
                                double y2SimVal[2][3] = {
                                    { -0.41850,  0.42358, -0.83993 },  // HiZ
                                    { -0.41569,  0.41953, -0.83657 },  // term
                                };
                                switch (tp) {
                                    case 0:
                                        vexpect = 2.0 * y1SimVal[term][conn]; break;
                                    case 1:
                                        vexpect = 2.0 * y2SimVal[term][conn]; break;
                                    case 2:
                                        vexpect = 0.0; break;  // 3rd calpoint is 0V.
                                    default:
                                        vexpect = 0.0; break;
                                };
                                switch (vrng) {
                                    case 0:  // 2.0V
                                        break;
                                    case 1:  // 1.0V
                                        vexpect /= 2.0;
                                        break;
                                    case 2:  // unused
                                        break;
                                    case 3:  // 0.2V
                                        vexpect /= 10.0;
                                        break;
                                    default: break;
                                }
                            }  // HiZ
                        }

                        // Do not divide vexpect by 2 for LoZ term, because the THCTL
                        // is a low-impedance source.
                        {
                            // Digitizer accuracy spec is +/- 0.5dB, which works out to +/-
                            // 5.6% in linear terms.  Equations:
                            //      dB = 20*log(1+0.224)
                            //      Percent = 1 - power(10,(0.5/20))
                            // double percent_of_reading = vexpect;
                            if (term == PRISMDcvUtil::LoZ)
                                vexpect = (iForce * 50.0) + digVcm;
                            else
                                vexpect = vforce ;
                            if (conn == PRISMDcvUtil::seMinus)
                                vexpect *= -1.0 ;
                            if (calBusSwapped) {
                                // cal bus hi/lo has been swapped, so a negative Vforce means a
                                // postive Vexpect and vice-versa.
                                vexpect *= -1.0;
                            }
#if 0
                            cout << " vexpect = " << vexpect ;
                            cout << " pctReadingLo = " << pctReadingLo ;
                            cout << " pctReadingHi = " << pctReadingHi ;
                            cout << " offsetLoLim = " << offsetLoLim ;
                            cout << " offsetHiLim = " << offsetHiLim ;
                            cout << endl ;
#endif
                            if (vexpect < 0.0) {
                                loLim = (vexpect * pctReadingHi) - offsetLoLim;
                                hiLim = (vexpect * pctReadingLo) + offsetHiLim;
                            }
                            else {
                                loLim = (vexpect * pctReadingLo) - offsetLoLim;
                                hiLim = (vexpect * pctReadingHi) + offsetHiLim;
                            }
                        }

                        // From analog simulation for 1st cal point: Y1(+1.6V) = 802.36mV on 2V range
                        FloatS2D simData(numDigPins, nSamples, vexpect);
                        DSP.ReadWaveform(wvfmName, digPins, digData, simData);

                        // Avg measured results
                        FloatS1D digAvg(numDigPins);
                        for (unsigned int i=0; i < numDigPins; ++i) {
                            digAvg[i] = PRISMDcvUtil::average(digData[SITE_1][i], nSamples);
                            if (term == PRISMDcvUtil::LoZ) {

                                double HiZcoeffs1D[2] = {0.0, 1.0};  // offset,gain
                                Cosmos::ArrayOfDouble HiZcoeffs(&HiZcoeffs1D[0], 2 /*size*/, false /*rflg*/);
                                Cosmos::ArrayOfDouble LoZcoeffs(&HiZcoeffs1D[0], 2 /*size*/, false /*rflg*/);
                                PRISMBoardCalData &calData(PRISMBoardCalData::reference(testChansRsrc.getInstrInfo()));
                                Core::HWContext::ResourcePusher push(hwc, testChansRsrc);
                                Core::ResourceItem const &ritem(testChansRsrc.getFirstResourceItem());
                                int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                                if ((dcvMode == DCV::calibrate)) {
                                    switch (conn) {
                                    case PRISMDcvUtil::sePlus:
                                        HiZcoeffs = calData.digitizer.dc.adc.hizsep.getElement()[vrng][chan].getDArray();
                                        break;
                                    case PRISMDcvUtil::seMinus:
                                        HiZcoeffs = calData.digitizer.dc.adc.hizsen.getElement()[vrng][chan].getDArray();
                                        break;
                                    case PRISMDcvUtil::differential:
                                        HiZcoeffs = calData.digitizer.dc.adc.hizdiff.getElement()[vrng][chan].getDArray();
                                        break;
                                    }
                                }

                                if (dcvMode == DCV::calibrate) {
                                    // Undo the offset / Vrange from calibration.
                                    HiZcoeffs1D[0] = HiZcoeffs[0] * vRanges[vrng];
                                    HiZcoeffs1D[1] = HiZcoeffs[1];
                                    if (showDebug) {
                                        cout << " raw digAvg = " << digAvg[i] ;
                                    }
                                    digAvg[i] = HiZcoeffs1D[0] + (digAvg[i] * HiZcoeffs1D[1]);
                                    if (showDebug) {
                                        cout << " corrected digAvg = " << digAvg[i] << endl;
                                    }
                                }

                                // For LoZ cal, read the measured voltage from
                                // THCTL, and calculate Rs (trace resistance plus
                                // switch resistance) as Rs = (vThc - Vadc) / iForce
                                // THCTL measurements are always calibrated.
                                //
#ifdef USE_DMM
                                double vmeas = DMMDIAG.Measure(dmmPin, vexpect);
#else
                                // Averaging 141 THCTL samples should reduce Std dev of the
                                // samples by 10x (compared to taking just 10 samples).
                                double vmeas = 0.0;
                                unsigned numThcSamples = 20;
                                unsigned const interval = 20;
                                //cout << "Averaging = " << numThcSamples << ", interval = " << interval << " usec" << endl;
                                if (fabs(iForce) < 0.002)
                                    numThcSamples = 320;
                                for (unsigned int i=0; i < numThcSamples; ++i)
                                {
                                    double _vm = 0.0;
                                    g_pmu->measure(dItr.getSlotId(), 1, &_vm);
                                    vmeas += _vm;
                                    hwc.usDelay().wait(reg.getTag(interval).get());
                                    //cout << "vmeas = " << _vm << endl;
                                }
                                vmeas = vmeas / numThcSamples;
#endif
                                if ((conn == PRISMDcvUtil::differential) && (calBusSwapped)) {
                                    vmeas *= -1.0;
                                }
                                if (tp == 0)
                                    v1ThcData[i] = vmeas;
                                else if (tp == 1)
                                    v2ThcData[i] = vmeas;
                                else
                                    // discard THC voltage measurement for
                                    // additional cal points.
                                    ;
                                seriesResistance[i] = ((fabs(vmeas) - fabs(digAvg[i])) / fabs(iForce)) ;
                                ostringstream msg;
                                msg << " vThc";
                                msg << " @ iForce = " << iForce
                                    << ", " << PRISMDcvUtil::connectNames[conn] << " LoZ"
                                    << ", vrange = " << vRanges[vrng];
                                // 50 ohms for Rterm, and 4 ohms for Rs, based on early empircal
                                // data.
                                vexpect = (iForce * (50.0 + 4.0)) + digVcm;
                                if ((conn != PRISMDcvUtil::differential)) {
                                }
                                if (conn == PRISMDcvUtil::seMinus) {
                                    // Invert voltage value due to cal bus swap.
                                    vexpect *= -1.0;
                                    vmeas *= -1.0;
                                }
                                loLim = vexpect * 0.75;
                                hiLim = vexpect * 1.25;
                                if (1) {
                                    double lo=0.0, hi=0.0, dummy=0.0;
                                    stringstream limitName;
                                    limitName << "dig_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                                    limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                              << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                              << "_Vthc_pct";
                                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummy, lo, hi, 0.0, 0.0, 0.0);
                                    if (vexpect < 0.0) {
                                        // swap limits
                                        loLim = vexpect * hi;
                                        hiLim = vexpect * lo;
                                    }
                                    else {
                                        loLim = vexpect * lo;
                                        hiLim = vexpect * hi;
                                    }

                                    limitName.str("");
                                    limitName << "dig_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                                    limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                              << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                              << "_Vthc_abs_of_range";
                                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummy, lo, hi, 0.0, 0.0, 0.0);
                                    loLim -= lo;
                                    hiLim += hi;
                                }

                                LTXC::Core::Resource rsrc(*dItr);
                                chan = PrismConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem()) + 1;
                                testPassed &= DCV::GenericDlog::DLog(
                                                             /* testID    */ getTestId(test1, vrng, conn, term, tp, 1),
                                                             dItr.getSlotId(), chan,
                                                             /* actual    */ vmeas,
                                                             /* expected  */ vexpect,
                                                             /* loLim     */ loLim,
                                                             /* hiLim     */ hiLim,
                                                             /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                             /* units     */ DCV::DLOG_UNIT_VOLT,
                                                             /* comment   */ msg.str().c_str());

                                // TODO:  Add another Dlog to display vDig un-calibrated.  Back out
                                // the calibration mathematically.  This is a request from Hoai to
                                // assist repair technicians.

                                msg.str("");
                                msg << " vDig @ iForce = " << iForce
                                    << ", " << PRISMDcvUtil::connectNames[conn] << " LoZ"
                                    << ", vrange = " << vRanges[vrng];
                                if (calBusSwapped)
                                    msg << ", Cal Lo-Hi";
                                else
                                    msg << ", Cal Hi-Lo";

                                // In a calibrated channel, the ADC voltage reading should equal
                                // the THCTL reference reading.  For Vdig expect value, we account
                                // for the term resistor, but not the approximate IR drop of the
                                // cal path.
                                switch (dcvMode) {
                                case DCV::checker:
                                    // At the digitizer input, Vexpect does NOT include the 3.5 ohm
                                    // series resistance.
                                    vexpect = (iForce) * (50.0) + digVcm;
                                    break;
                                case DCV::calibrate:
                                    vexpect = ((iForce)) * (50.0) + digVcm;
                                    break;
                                case DCV::verify:
                                    vexpect = (iForce) * (50.0) + digVcm;
                                    break;
                                }
                                if (conn == PRISMDcvUtil::seMinus)
                                    vexpect *= -1.0;
                                {
                                    double lo=0.0, hi=0.0, dummy=0.0;
                                    stringstream limitName;
                                    limitName << "dig_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                                    limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                              << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                              << "_Vdig_pct";
                                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummy, lo, hi, 0.0, 0.0, 0.0);
                                    if (vexpect < 0.0) {
                                        // swap limits
                                        loLim = vexpect * hi;
                                        hiLim = vexpect * lo;
                                    }
                                    else {
                                        loLim = vexpect * lo;
                                        hiLim = vexpect * hi;
                                    }
                                    limitName.str("");
                                    limitName << "dig_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                                    limitName << PRISMDcvUtil::connectNames[conn] << "_vrngmV_"
                                              << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                              << "_Vdig_abs_of_range";
                                    DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummy, lo, hi, 0.0, 0.0, 0.0);
                                    loLim -= lo;
                                    hiLim += hi;
                                }
                                testPassed &= DCV::GenericDlog::DLog(
                                                             /* testID    */ getTestId(test1, vrng, conn, term, tp, 2),
                                                             dItr.getSlotId(), chan,
                                                             /* actual    */ (digAvg[i]),
                                                             /* expected  */ vexpect,
                                                             /* loLim     */ loLim,
                                                             /* hiLim     */ hiLim,
                                                             /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                             /* units     */ DCV::DLOG_UNIT_VOLT,
                                                             /* comment   */ msg.str().c_str());

                                double deltaV = (vmeas) - (digAvg[i]);
                                {
                                    // For the deltaV measurement, vexpect always == 0.  The
                                    // equations here look non-standard, but they do produce the
                                    // correct values, as verified by Bixin and Ben on 2019-10-02.
                                    pctReadingLo = 1.0 - pctReadingLo;
                                    pctReadingHi = pctReadingHi - 1.0;
                                    loLim = 0.0 - ((fabs(vexpect) * pctReadingLo) + offsetLoLim);
                                    hiLim = 0.0 + ((fabs(vexpect) * pctReadingHi) + offsetHiLim);
                                }
                                vexpect = 0.0;
                                msg.str("");
                                msg << " deltaV @ iForce = " << iForce
                                    << ", " << PRISMDcvUtil::connectNames[conn] << " LoZ"
                                    << ", vrange = " << vRanges[vrng];
                                testPassed &= DCV::GenericDlog::DLog(
                                                             /* testID    */ getTestId(test1, vrng, conn, term, tp, 3),
                                                             dItr.getSlotId(), chan,
                                                             /* actual    */ deltaV,
                                                             /* expected  */ vexpect,
                                                             /* loLim     */ loLim,
                                                             /* hiLim     */ hiLim,
                                                             /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                             /* units     */ DCV::DLOG_UNIT_VOLT,
                                                             /* comment   */ msg.str().c_str());

                                // Change back to forceVoltage mode.
                                int slot = dItr.getSlotId();
                                int thcSlot = getThcSlot(slot);
                                {
                                // A glitch occurs inside this block, but MEMS switches are in a
                                // closed state, and the cal bus is shorted, so it should be okay.
                                    PRISMDcvUtil::shortHfToLf(digiPins);
                                    g_pmu->gate_off(slot, 1);
                                    g_pmu->open_relay_cal_bus(slot, 1);
                                    g_pmu->force(slot, 1, 0.0, 16.0/*vrange*/, 0.0, 100.0e-3, DcvPmu::ForceVoltage);
                                    systemThctl::SetRelay(thcSlot, "R_BLF_GND", false);   // K27
                                    g_pmu->close_relay_cal_bus(slot, 1);
                                    g_pmu->gate_on(slot, 1);

                                    // Disconnect the alternate MV path.  2019-08-13 
                                    // 2019-10-16:  However, leave the Vmeter disconnected.  It's
                                    // not needed for HiZ chk/cal/vrf, and it contributes leakage
                                    // current.
                                    {
                                        PRISMDcvUtil::thctlConnectVmeter(thcSlot, /*viaHfLf=*/false, /*connect=*/false);
                                        // GPIO5_WE aka KLF_GND_DISCONNECT
                                        unsigned state = LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO5_WE ;
                                        PRISMDcvUtil::connectCalBusToBackplane(digiPins, GPIO, state);
                                    }
                                }

                                hwc.usDelay().wait(reg.getTag(1000).get());
                                PRISMDcvUtil::openHfToLf(digiPins);
                            }  // if LoZ
                        }
                        // Save first 2 measurements for calculating cal values.
                        if (dcvMode == DCV::calibrate) {
                            if (tp == 0)
                                y1Data = digAvg;
                            else if (tp == 1)
                                y2Data = digAvg;
                            else if (tp == 2)
                                y3Data = digAvg;
                        }

                        stringstream comment;
                        if (term == PRISMDcvUtil::LoZ) {
                            comment << "Rs, TP = " << iForce << "A, Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                            comment << ", " << PRISMDcvUtil::connectNames[conn];
                        }
                        else {
                            comment << "TP = " << testPoints[vrng][tp] << "V, Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                            comment << ", " << PRISMDcvUtil::connectNames[conn];
                        }
                        if (term == PRISMDcvUtil::LoZ) {
                            if (dcvMode == DCV::calibrate) {
                            double pctReadingLo = 0.0;
                            double pctReadingHi = 0.0;
                            double offsetLoLim    = 0.0;
                            double offsetHiLim    = 0.0;
                            double rexpect = 5.0;
                            stringstream limitName;
                            limitName << "dig_cal_" << PRISMDcvUtil::connectNames[conn] << "_Rs_vrngmV_"
                                      << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                      << "_pct" ;
                            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), rexpect, pctReadingLo, pctReadingHi, 0.0, 0.0, 0.0);
                            limitName.str("");
                            limitName << "dig_cal_" << PRISMDcvUtil::connectNames[conn] << "_Rs_vrngmV_"
                                      << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term]
                                      << "_abs_of_range" ;
                            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), rexpect, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);
                            double loLim = (rexpect*pctReadingLo) - offsetLoLim;
                            double hiLim = (rexpect*pctReadingHi) + offsetHiLim;
                            if (enableLogRs)
                                testPassed &= PRISMDcvUtil::DLog(
                                                                 /* testID    */ getTestId(test1, vrng, conn, term, tp, 0),
                                                                 /* utl_IPinML*/ digiPins,
                                                                 /* FloatS1D  */ seriesResistance,
                                                                 /* expected  */ rexpect,
                                                                 /* loLim     */ loLim,
                                                                 /* hiLim     */ hiLim,
                                                                 /* scaling   */ DCV::DLOG_SCALE_AUTO,
                                                                 /* units     */ DCV::DLOG_UNIT_OHM,
                                                                 /* comment   */ comment.str().c_str());
                            }
                        }
                        else
                            testPassed &= PRISMDcvUtil::DLog(
                                                             /* testID    */ getTestId(test1, vrng, conn, term, tp, 0),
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
                            if ((kelvinOnPrism) && (term == PRISMDcvUtil::HiZ)) {
                                // Open the kelvin connection that was established above.
                                PRISMDcvUtil::thctlVforceMode(thc0Slot, /*localsense=*/true);  // local sense on THC
                            }
                        }
                        if (prismCage1Present) {
                            g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                            g_pmu->gate_on(thc1Slot, 1);
                            if ((kelvinOnPrism) && (term == PRISMDcvUtil::HiZ)) {
                                // Open the kelvin connection that was established above.
                                PRISMDcvUtil::thctlVforceMode(thc1Slot, /*localsense=*/true);  // local sense on THC
                            }
                        }
                        hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay
                    }  // for tp

                    if (dcvMode == DCV::calibrate) {
                        // Calculate Gain and Offset per the equations in the PPS
                        utl_IPinMLIter pinItr;
                        utl_IRFloatS1DIter y1Itr(y1Data, pinItr);
                        utl_IRFloatS1DIter y2Itr(y2Data, pinItr);
                        utl_IRFloatS1DIter y3Itr(y3Data, pinItr);
                        utl_IRFloatS1DIter rsItr(seriesResistance, pinItr);
                        utl_IRFloatS1DIter v1ThcItr(v1ThcData, pinItr);
                        utl_IRFloatS1DIter v2ThcItr(v2ThcData, pinItr);
                        int inst(0);
                        for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr) {
                            double const y1(*y1Itr);
                            double const y2(*y2Itr);
                            // double const y3(*y3Itr);
                            // double const rs(*rsItr);
                            double v1thc(*v1ThcItr);
                            double v2thc(*v2ThcItr);
                            // RTO:  referred to output, RTI:  referred to input.  RTO is the
                            // observed offset, RTI is the value applied in hardware, I think.
                            // Diff_Gain_1x=(Y1(V)-Y2(V))/(3.2V)
                            double vforce = fabs(testPoints[vrng][0]);
                            switch (conn) {
                                case PRISMDcvUtil::seMinus:
                                    v1thc *= -1.0;
                                    v2thc *= -1.0;
                                    // no break, drop through to next case
                                case PRISMDcvUtil::sePlus:
                                    vforce /= 2.0;
                                    break;
                                case PRISMDcvUtil::differential:
                                    break;
                            }

                            if (term == PRISMDcvUtil::LoZ) {

                                if (showDebug) {
                                    cout << " y1 = " << y1;
                                    cout << " y2 = " << y2;
                                    cout << " v1thc = " << v1thc;
                                    cout << " v2thc = " << v2thc;
                                    cout << endl;
                                }
                                // gainDataLoZ, and offsetLoZ are the first-pass cal values.
                                double gainDataLoZ = ((v1thc) - (v2thc)) / ((y1) - (y2));
                                // RTO, Referred to Output
                                double offsetLoZ = v1thc - (gainDataLoZ * y1);
                                if (showDebug) {
                                    cout << "first-pass gain = " << gainDataLoZ
                                         << " offset = " << offsetLoZ << endl;
                                }

                                double HiZcoeffs1D[2] = {0.0, 1.0};  // offset,gain
                                Cosmos::ArrayOfDouble HiZcoeffs(&HiZcoeffs1D[0], 2 /*size*/, false /*rflg*/);
                                PRISMBoardCalData &calData(PRISMBoardCalData::reference(testChansRsrc.getInstrInfo()));
                                Core::HWContext::ResourcePusher push(hwc, testChansRsrc);
                                Core::ResourceItem const &ritem(testChansRsrc.getFirstResourceItem());
                                int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                                switch (conn) {
                                case PRISMDcvUtil::sePlus:
                                    HiZcoeffs = calData.digitizer.dc.adc.hizsep.getElement()[vrng][chan].getDArray();
                                    break;
                                case PRISMDcvUtil::seMinus:
                                    HiZcoeffs = calData.digitizer.dc.adc.hizsen.getElement()[vrng][chan].getDArray();
                                    break;
                                case PRISMDcvUtil::differential:
                                    HiZcoeffs = calData.digitizer.dc.adc.hizdiff.getElement()[vrng][chan].getDArray();
                                    break;
                                }
                                double gainHiZ = HiZcoeffs[1];
                                double offsetHiZ = HiZcoeffs[0];
                                // back out divide by Vrange from HiZ cal
                                offsetRTO[inst] = offsetLoZ + ((offsetHiZ * vRanges[vrng]) * gainDataLoZ);
                                gainData[inst] = (gainHiZ * gainDataLoZ);

                                // RTI, Referred to Input
                                // The divide by vRange is needed due to a probably incorrect LSB
                                // weight in the func spec for DIG_ADC_CAL offset.
                                offsetRTI[inst] =  (offsetRTO[inst]) / vRanges[vrng];

                                ++inst;
                            }  // LoZ
                            else {
                                gainData[inst] = (y1 - y2) / (2 * vforce);  // 1.6V * 2 == 3.2
                                // RTO, Diff_Offset_1x=Y1(V)-Diff_Gain_1x*1.6V
                                offsetRTO[inst] = y1 - gainData[inst] * (vforce);
                                // RTI, Referred to Input
                                // To Remove the Calculated offset in b
                                // Cal_RTI_Diff_Offset_1x = -[Diff_Offset_1x/(Diff_(Gain_1x))]
                                // The divide by vRange is needed due to a probably incorrect LSB
                                // weight in the func spec for DIG_ADC_CAL offset.
                                offsetRTI[inst] = (-(offsetRTO[inst] / gainData[inst])) / vRanges[vrng];
                                if (conn == PRISMDcvUtil::seMinus)
                                    offsetRTI[inst] *= -1.0;
                                // Spreadsheet modeling confirms 1.0/gain is what we want stored
                                // in the cal file.
                                gainData[inst] = fabs(1.0 / gainData[inst]);
                                ++inst;
                            }  // HiZ
                        }  // for pinItr

                        // Datalog the gain and offset.
                        stringstream comment, limitName;
                        double vexpect = 0.0;
                        double loLim  = 0.0;
                        double hiLim  = 0.0;
                        limitName << "dig_cal_" << PRISMDcvUtil::connectNames[conn] << "_gain_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] ;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                        comment << "gain Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                        comment << ", " << PRISMDcvUtil::connectNames[conn];
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ getTestId(test2, vrng, conn, term, 0, 0),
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
                        limitName << "dig_cal_" << PRISMDcvUtil::connectNames[conn] << "_offsetRTO_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] ;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                        comment << "offset RTO Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                        comment << ", " << PRISMDcvUtil::connectNames[conn];
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ getTestId(test3, vrng, conn, term, 0, 0),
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
                        limitName << "dig_cal_" << PRISMDcvUtil::connectNames[conn] << "_offsetRTI_vrngmV_"
                                  << static_cast<int>(rint(vrange*1000)) << "_" << PRISMDcvUtil::termNames[term] ;
                        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
                        comment << "offset RTI Vrange = " << vrange << "V, term = " << PRISMDcvUtil::termNames[term];
                        comment << ", " << PRISMDcvUtil::connectNames[conn];
                        testPassed &= PRISMDcvUtil::DLog(
                                                         /* testID    */ getTestId(test4, vrng, conn, term, 0, 0),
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
                                        if (term == PRISMDcvUtil::HiZ) {
                                            // HiZ cal values are copied into the LoZ cal locations
                                            // temporarily for use in the first-pass correction of
                                            // LoZ cal.
                                            calData->digitizer.dc.adc.hizsep.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.termsep.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        else if (term == PRISMDcvUtil::LoZ) {
                                            calData->digitizer.dc.adc.termsep.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        break;
                                    case PRISMDcvUtil::seMinus:
                                        if (term == PRISMDcvUtil::HiZ) {
                                            calData->digitizer.dc.adc.hizsen.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.termsen.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        else if (term == PRISMDcvUtil::LoZ) {
                                            calData->digitizer.dc.adc.termsen.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        break;
                                    case PRISMDcvUtil::differential:
                                        if (term == PRISMDcvUtil::HiZ) {
                                            calData->digitizer.dc.adc.hizdiff.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.termdiff.accessElement()[vrng][chan].setDArray(coeffs);
                                            // Copy the ADC diff cal values into the SE+ and SE- locations for use in
                                            // Dig VCM cal.  The correct single-ended cal values will be stored when Dig
                                            // ADC SE cal runs.  2019-04-30
                                            calData->digitizer.dc.adc.hizsep.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.termsep.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.hizsen.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.termsen.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        else if (term == PRISMDcvUtil::LoZ) {
                                            calData->digitizer.dc.adc.termdiff.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.termsep.accessElement()[vrng][chan].setDArray(coeffs);
                                            calData->digitizer.dc.adc.termsen.accessElement()[vrng][chan].setDArray(coeffs);
                                        }
                                        break;
                                }
                                ++inst;

                            }  // for pinItr
                        }  // if testPassed
                    }  // if (dcvMode == calibrate)

                    // Open the switch connections that were established above.
                    DSP.SetCommonModeOffset(digPins, 0.0);
                    PRISMDcvUtil::shortHfToLf(digiPins);
                    DSP.Disconnect(digPNPins, DSP_TO_DUT);
                    DSP.Disconnect(srcPins,   DSP_TO_DUT);
                    DSP.Disconnect(digPNPins, DSP_LOOPBACK);
                    DSP.Disconnect(srcPins,   DSP_LOOPBACK);
                    PRISMDcvUtil::connectLoopback(digiPins, false /*disconnect*/,
                                                  PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
                    PRISMDcvUtil::connectCalBusToBackplane(digiPins, CALBUS, PRISMDcvUtil::CAL_BUS_DISCONNECT);
                    PRISMDcvUtil::connectCalBusToBackplane(digiPins, GPIO, PRISMDcvUtil::GPIO_DISCONNECT);
                    PRISMDcvUtil::openCalRel(digiPins);
                    PRISMDcvUtil::openHfToLf(digiPins);

                    // Repeat Steps 1 thru 12 at Gain2x, Gain 10x @ THCTL DAC = 0.8V & VCM_DAC
                    // = 0.4V, THCtl DAC = 0.16V & VCM_DAC = 0.08V, respectively.  When
                    // Complete, Set the THCtl to 0V and the VCM_DAC (Digitizer) to 0V Return
                    // to Instrument Default State (Instrument Safe Mode, Reset State)

                }  // for vrng

                if (term == PRISMDcvUtil::HiZ)
                    // All channels are calibrated in parallel for HiZ term, so do not
                    // continue looping.
                    break;
            }  // for dItr
            DSP.SetCommonModeOffset(digPins, 0.0);
            PRISMDcvUtil::shortHfToLf(digiPins);
            DSP.Disconnect(digPNPins, DSP_TO_DUT);
            DSP.Disconnect(srcPins,   DSP_TO_DUT);
            DSP.Disconnect(digPNPins, DSP_LOOPBACK);
            DSP.Disconnect(srcPins,   DSP_LOOPBACK);
            PRISMDcvUtil::connectCalBusToBackplane(digiPins, CALBUS, PRISMDcvUtil::CAL_BUS_DISCONNECT);
            PRISMDcvUtil::connectCalBusToBackplane(digiPins, GPIO, PRISMDcvUtil::GPIO_DISCONNECT);
            PRISMDcvUtil::openHfToLf(digiPins);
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
                if (enableSEPlusCal) {
                    calData->digitizer.dc.adc.hizsep.writeDataToHw(hwc);
                    calData->digitizer.dc.adc.termsep.writeDataToHw(hwc);
                }
                if (enableSEMinusCal) {
                    calData->digitizer.dc.adc.hizsen.writeDataToHw(hwc);
                    calData->digitizer.dc.adc.termsen.writeDataToHw(hwc);
                }
                if (enableDiffCal) {
                    calData->digitizer.dc.adc.hizdiff.writeDataToHw(hwc);
                    calData->digitizer.dc.adc.termdiff.writeDataToHw(hwc);
                    // For explanation of why SE+ and SE- are here, see comments above for setDArray
                    calData->digitizer.dc.adc.hizsep.writeDataToHw(hwc);
                    calData->digitizer.dc.adc.termsep.writeDataToHw(hwc);
                    calData->digitizer.dc.adc.hizsen.writeDataToHw(hwc);
                    calData->digitizer.dc.adc.termsen.writeDataToHw(hwc);
                }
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
        // Restore Vforce with local sense
        PRISMDcvUtil::thctlVforceMode(thc0Slot, /*localsense=*/true);  // local sense on THC
#ifdef USE_DMM
        connectDMM(thc0Slot, false);
#endif
    }
    if (prismCage1Present) {
        g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->open_relay_cal_bus(thc1Slot, 1);
        g_pmu->gate_on(thc1Slot, 1);
        // Restore Vforce with local sense
        PRISMDcvUtil::thctlVforceMode(thc1Slot, /*localsense=*/true);  // local sense on THC
#ifdef USE_DMM
        connectDMM(thc1Slot, false);
#endif
    }
    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_DigitizerCal::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
}

// ---------------------------------------------------------------------------
