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
// Module: PRISM_AwgVcmCal.cpp
//
// Purpose:
// DDS Source differential offset calibration. Dig cal is a pre-requisite.
// For algorithm, See PRISM PPS
// http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/mockingbird_pps.docx
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_AwgVcmCal.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "PRISM_Cal_Vrf_TestID_Registry.h"                        // for PRISM_ck_Registry
#include "../check/PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include "support_lib/prism/config/prismConfigSupport.h"        // for getDspRelChannelId()
#include <cfloat>                                               // DBL_MAX
#include "DcvPmu.h"

//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;
using namespace UTL;
using namespace std;

// ---------------------------------------------------------------------------

namespace {

    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_AwgVcmCal::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    // Although this is an AWG (source) cal, it uses the DIG to measure, so the
    // user must select all of the corresponding DIG pins in SMC+.  For example,
    // if you want to calibrate AWG channel 1, you must also select DIG channel
    // 1.
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource srcPinsRsrc(iPins.GetFilteredTesterBusResource());
    int nSamples = 256;  // ENOB = 4
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed = true;
    int testID = 0;
    double sampleRate = 400e+6; // Max rate for PRISM
    int dcvMode = 0;
    bool forceCalSave = false;
    bool enablen20dB = false;
    FloatM2D digData = UTL_VOID;
    FloatM2D simData(numDigPins, nSamples, 0);

    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("forceCalSave", forceCalSave);
    DiagSupportLib::GetCharParameter("enablen20dB", enablen20dB);
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
    if (dcvMode == DCV::checker)
        DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    else
        DCV::GenericDlog::useRegistry(PRISM_cal_vrf_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Determine first and last PRISM slot, first and second cage presence, and
    // initialize all cal values to default.
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        using namespace LTXC::PHX_PRISM;
        int const slot = sItr.getSlotId();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (instr) {
            PRISMBoardCalData &calData(PRISMBoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
            if (dcvMode == DCV::calibrate) {
                Core::HWContext::ResourcePusher push(hwc, (*sItr));
                calData.source.dc.vcm.writeDefaultsToHw(hwc);
            }
        }
    }

    int minPrismSlot(999);
    int maxPrismSlot(-1);
    bool prismCage0Present(false);
    bool prismCage1Present(false);
    // Determine first and last PRISM slot, first and second cage presence, and
    // initialize the THCTL(s)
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
    }
    Core::Resource thc0("IMA0_THC");
    Core::Resource thc1("IMA1_THC");
    int thc0Slot(-1);
    int thc1Slot(-1);
    if (! thc0.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc0Slot = thc0.getFirstResourceItem().getSlotId();
        if (!g_pmu->init(thc0Slot))
        {
            DCV::GenericDlog::DLogFailMessage(thc0Slot, TR_NO_INT, 0,"Failure to Initialize PMU","");
        }
        g_pmu->gate_off(thc0Slot, 1);
        g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        g_pmu->close_relay_cal_bus(thc0Slot, 1);
    }
    if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc1Slot = thc1.getFirstResourceItem().getSlotId();
        if (!g_pmu->init(thc1Slot))
        {
            DCV::GenericDlog::DLogFailMessage(thc1Slot, TR_NO_INT, 0,"Failure to Initialize PMU","");
        }
        g_pmu->gate_off(thc1Slot, 1);
        g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        g_pmu->close_relay_cal_bus(thc1Slot, 1);
    }

    // These are the Source and Digitizer voltage ranges
    double vRanges[] = {2.0, 1.0, 0.2};
    unsigned const numVranges = sizeof(vRanges) / sizeof(vRanges[0]);
    for (unsigned int vrng = 0; vrng < numVranges; ++vrng) {
        if ((!enablen20dB) && (vrng == 2))
          continue;
        // double vrange = vRanges[vrng];
        unsigned const numConnections = 3;   // SE+, SE-, diff
        // The names Y3 and Y4 are used here to aid in comparing with the
        // algorithm in the PRISM PPS.  There are only 2 cal points.
        FloatS2D y3Data(numConnections, numDigPins);
        FloatS2D y4Data(numConnections, numDigPins);
        // y5 is the measured offset (zero cal point)
        FloatS2D y5Data(numConnections, numDigPins);
        FloatS1D gainData(numDigPins);
        FloatS1D offset(numDigPins);

        // The test points represent the source VCM voltage.
        // Note, test points are given here for 3 ranges for historical
        // reasons, but the customer use model is that the VCM voltage
        // may range from -1.2 to +3.3 regardless of source attenuator
        // selection, so we calibrate (and verify) that way, too.  The
        // subscript for voltage range selection is always [0].
        double const calPoints[3][3] = {
            { -1.0240, 2.2000, 0.00 },
            { -0.5120, 1.1000, 0.00},
            { -0.1024, 0.2200, 0.00},
        };
        double const chkPoints[3][6] = {
            { -1.200, -0.5, 0.0,  1.000, 2.200, 3.300  },
            { -0.600, -0.25, 0.0, 0.500, 1.100, 1.650  },
            { -0.120, -0.05, 0.0, 0.100, 0.220, 0.330  },
        };
        double const vrfPoints[3][6] = {
            { -1.200, -1.0240,  0.0, 1.200, 2.200, 3.300  },
            { -0.600, -0.5120,  0.0, 0.600, 1.100, 1.650  },
            { -0.120, -0.1024,  0.0, 0.120, 0.220, 0.330  },
        };
        FloatS2D testPoints;
        //hwc.usDelay().wait(reg.getTag(1000).get());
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
            default: break;
        }

        if (dcvMode == DCV::calibrate)
            testPoints = calPoints;
        unsigned const numTestPointsPerRange = testPoints[0].GetSize();

        // Per the algorithm in the PPS, calibrate / characterize all 3
        // connections, but store cal values only once.
        for (int _conn=PRISMDcvUtil::sePlus; _conn <= PRISMDcvUtil::differential; ++_conn) {
            PRISMDcvUtil::connectType conn = static_cast<PRISMDcvUtil::connectType>(_conn);
            // For DSP.Connect and a couple other places, we must specify whether we
            // want the SE+, SE-, or diff (both) pins.  Everywhere else, we want a
            // single pin per user channel.
            PinML digPNPins;
            PinML srcPNPins;
            PRISMDcvUtil::getSrcDigPins(iPins, conn, PRISMDcvUtil::aPins, srcPNPins, digPNPins);
            utl_IPinML srciPNPins = UTL_GetInternalPinML(srcPNPins);

            // Open all Relays & Set all channels' Input Impedance to HiZ.
            PRISMDcvUtil::disconnectAll(iPins);
            hwc.usDelay().wait(); // Wait for all queued tag delays.

            // Set DDS to zero amplitude, and Source common mode = 0V.
            StringS waveformName = "0Vdc";
            DSP.DefineSineWaveform(waveformName, srcPins, 0 /*Amplitude*/, 0, 0/*frequency*/, 0, UTL_VOID);
            DSP.SetDUTImpedance(digPNPins, 50.0);
            hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
            DSP.SetRange(waveformName, vRanges[vrng]/2.0);
            DSP.Select(waveformName, srcPins);

            // Close AWG, DIG, P, N Switches as appropriate for the selected
            // connection mode.  In addition, for the SE+ and SE- paths, the DIG
            // VCM must be connected through the 50 ohm resistor to hold the
            // opposite DIG input at ground potential.
            // Call DSP.Connect and DSP.SetDUTImpedance to select the right cal
            // values in the FPGA.
            PRISMDcvUtil::forceZero(iPins);
            DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
            DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
            // Use LoZ term to keep DIG inputs close to 0V.
            DSP.SetDUTImpedance(digPNPins, 50.0);
            hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
            switch (conn) {
                case PRISMDcvUtil::sePlus:
                    // glitch prevention - next 2 lines
                    PRISMDcvUtil::shortHfToLf(iPins);
                    PRISMDcvUtil::closeCalRel(iPins);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    DSP.Connect(srcPNPins, DSP_LOOPBACK, DSP_MODE_SE);
                    DSP.Connect(digPNPins, DSP_LOOPBACK, DSP_MODE_SE);
                    PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                            PRISMDcvUtil::sePlus, PRISMDcvUtil::fullLoop);
                    PRISMDcvUtil::openCalRel(iPins);
                    PRISMDcvUtil::openHfToLf(iPins);
                    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termMinus);
                    DSP.SetCommonModeOffset(digPins, 0.0);
                    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                    break;
                case PRISMDcvUtil::seMinus:
                    // glitch prevention - next 2 lines
                    PRISMDcvUtil::shortHfToLf(iPins);
                    PRISMDcvUtil::closeCalRel(iPins);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    DSP.Connect(srcPNPins, DSP_LOOPBACK, DSP_MODE_SE);
                    DSP.Connect(digPNPins, DSP_LOOPBACK, DSP_MODE_SE);
                    PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                            PRISMDcvUtil::seMinus, PRISMDcvUtil::fullLoop);
                    PRISMDcvUtil::openCalRel(iPins);
                    PRISMDcvUtil::openHfToLf(iPins);
                    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termPlus);
                    DSP.SetCommonModeOffset(digPins, 0.0);
                    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                    break;
                case PRISMDcvUtil::differential:
                    PRISMDcvUtil::shortHfToLf(iPins);
                    PRISMDcvUtil::closeCalRel(iPins);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    DSP.Connect(srcPNPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    DSP.Connect(digPNPins, DSP_LOOPBACK, DSP_MODE_DIFF);
                    PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                            PRISMDcvUtil::differential, PRISMDcvUtil::fullLoop);
                    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
                    PRISMDcvUtil::openCalRel(iPins);
                    PRISMDcvUtil::openHfToLf(iPins);
                    DSP.SetCommonModeOffset(digPins, 0.0);
                    PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
                    break;
                default: break;
            }

            // While the DDS attenuators precede the offset DAC in the signal
            // path, there may be some effect on the output level, so we plan to
            // calibrate for all ranges.
            PRISMDcvUtil::ddsRangeType srcRng = PRISMDcvUtil::ddsBypass;
            switch (vrng) {
                case 0:  srcRng = PRISMDcvUtil::ddsBypass; break;
                case 1:  srcRng = PRISMDcvUtil::n6db; break;
                case 2:  srcRng = PRISMDcvUtil::n20db; break;
                default: break;
            }
            DSP.SetDUTImpedance(digPNPins, 50.0);
            hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
            PRISMDcvUtil::setDdsRange(srciPins, srcRng);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            DSP.SetDUTImpedance(digPNPins, DBL_MAX);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            DSP.SetStaticDCOutput(srcPins, 0.0);

            PRISMDcvUtil::checkAllBusy(srciPins);

            for (unsigned int tp = 0; tp < numTestPointsPerRange; ++tp) {
                // Meas. from ADC.
                // Setup.
                StringS wvfmName = "DIGCapture";
                DSP.DefineWaveform(wvfmName, digPins);
                // Always use gain 1x range for dig, regardless of source atten.
                DSP.SetRange(wvfmName, vRanges[0]);
                DSP.SetSampleRate(wvfmName, sampleRate);
                DSP.SetPoints(wvfmName, nSamples);

                // Measure.
                DSP.Select(wvfmName, digPins);   // associate waveform with pins
                DSP.Prepare();
                // Set the VCM offset DAC to the selected cal point / test point.
                DSP.SetCommonModeOffset(srcPins, 0.0);
                if ((testPoints[0][tp] > 2.2) && (conn != PRISMDcvUtil::differential)) {
                    // Connect the cal bus so THCTL can force voltage.  Use cal bus normal path for
                    // SE-, swap the cal bus for SE+.  That's because THCTL must force on Vdig-
                    // when SRC VCM forces on Vdig+, and vice-versa.  Don't connect at all for
                    // differential, because the VCM voltage is not visible to the digitizer in
                    // diff mode.
                    PRISMDcvUtil::shortHfToLf(iPins);
                    PRISMDcvUtil::closeCalRel(iPins);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
                    PRISMDcvUtil::connectLoopback(iPins, true /*connect*/,
                            PRISMDcvUtil::differential, PRISMDcvUtil::digLoop);
                    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);

                    if (conn == PRISMDcvUtil::sePlus) {
                        PRISMDcvUtil::closeCalRel(iPins);
                        PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS,
                            PRISMDcvUtil::CAL_BUS_CONNECT);
                        // This is in lieu of calling openHfToLf
                        PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO,
                            PRISMDcvUtil::GPIO2_CONNECT |
                            PRISMDcvUtil::GPIO4_CONNECT |
                            PRISMDcvUtil::GPIO_DISCONNECT );
                        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                            reg.setResource(*sItr);
                            // Close Cal bus low relay
                            reg.write(CAL_REL, CAL_REL_CAL_HI_WE | 0             |
                                               CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO);
                            hwc.usDelay() |= reg.getTag(settleTime).get();
                        }
                    }
                    else if (conn == PRISMDcvUtil::seMinus) {
                        PRISMDcvUtil::closeCalRel(iPins);
                        PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS,
                            PRISMDcvUtil::CAL_BUS_CONNECT);
                        // This is in lieu of calling openHfToLf
                        PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO,
                            PRISMDcvUtil::GPIO1_CONNECT |
                            PRISMDcvUtil::GPIO3_CONNECT |
                            PRISMDcvUtil::GPIO_DISCONNECT );
                        for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
                            reg.setResource(*sItr);
                            // Close Cal bus high relay
                            reg.write(CAL_REL, CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI |
                                               CAL_REL_CAL_LO_WE | 0);
                            hwc.usDelay() |= reg.getTag(settleTime).get();
                        }
                    }

                    // If VCM dc level > 2.2V, buck that voltage with THCTL to
                    // keep the level within range of the digitizer.  Don't do
                    // this for differential, because the VCM voltage is not
                    // visible to the digitizer.
                    if (prismCage0Present) {
                        g_pmu->force(thc0Slot, 1, testPoints[0][tp], 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc0Slot, 1);
                        hwc.usDelay().wait(reg.getTag(settleTime).get());
                        g_pmu->gate_on(thc0Slot, 1);
                    }
                    if (prismCage1Present) {
                        g_pmu->force(thc1Slot, 1, testPoints[0][tp], 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                        g_pmu->close_relay_cal_bus(thc1Slot, 1);
                        hwc.usDelay().wait(reg.getTag(settleTime).get());
                        g_pmu->gate_on(thc1Slot, 1);
                    }
                }
                DSP.SetCommonModeOffset(srcPins, testPoints[0][tp]);

                // Allow signal to settle before starting DIG.
                hwc.usDelay().wait(reg.getTag(settleTime).get());

                DSP.Start(srcPins);
                hwc.usDelay().wait(reg.getTag(settleTime).get());
                hwc.usDelay().wait();
                DSP.Start(digPins);
                DSP.Wait(digPins);
                DSP.Stop(digPins);
                // Src is stopped after dlog breakpoint
                FloatM2D digData = UTL_VOID;

                double vexpect = 0.0;
                double loLim  = 0.0;
                double hiLim  = 0.0;
                double offsetLoLim  = 0.0;
                double offsetHiLim  = 0.0;
                // double offsetLoLim = 0.0;
                // double offsetHiLim = 0.0;
                stringstream limitName;
                limitName << "awg_vcm_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                limitName << PRISMDcvUtil::connectNames[conn] << "_"
                    << PRISMDcvUtil::ddsRangeNames[vrng] << "_abs_of_range";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, offsetLoLim, offsetHiLim, 0.0, 0.0, 0.0);

                double pctLoLim  = 0.0;
                double pctHiLim  = 0.0;
                limitName.str("");
                limitName << "awg_vcm_" << PRISMDcvUtil::getTestNamePrefix(dcvMode) << "_";
                limitName << PRISMDcvUtil::connectNames[conn] << "_"
                    << PRISMDcvUtil::ddsRangeNames[vrng] << "_pct";
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, pctLoLim, pctHiLim, 0.0, 0.0, 0.0);

                if (isSim() && (dcvMode == DCV::calibrate)) {
                    // Simulated array values come from the "How to Store Cal"
                    // spreadsheet. Subscript(s) are [connection].
                    // Values are are for the 2.0V range; lower range values are
                    // obtained by simple division.
                    double y1SimVal[3] = {
                        //   SE+       SE-     diff
                        -1.01248, -1.01248,  0.0 };
                    double y2SimVal[3] = {
                        //   SE+       SE-     diff
                        2.60652,  2.60652,  0.0 };
                    switch (tp) {
                        case 0:
                            // fudge factors are to account for Rich's simulation values
                            // (above) vs. actual measured hardware values.
                            vexpect = 0.938 * y1SimVal[conn]; break;
                        case 1:
                            vexpect = 0.836 * y2SimVal[conn]; break;
                        case 2:
                            // cal point 3 is 0V.
                            vexpect = 0.0; break;
                        default:
                            vexpect = 0.0; break;
                    }
                    switch (vrng) {
                        case 0:  // 2.0V
                            break;
                        case 1:  // 1.0V
                            vexpect /= 2.0;
                            break;
                        case 2:  // 0.2V
                            vexpect /= 10.0;
                            break;
                        default:
                            cout << "Unexpected vrng value " << __FILE__ << " " << __LINE__ << endl;
                            break;
                    }
                    if (isSim() && (conn == PRISMDcvUtil::seMinus))
                        vexpect *= -1.0;
                }

                {
                    // AWG VCM DAC accuracy spec is +/- 45mV.
                    if (conn == PRISMDcvUtil::differential)
                    {
                        vexpect = 0.0;
                    }
                    else if(conn == PRISMDcvUtil::sePlus)
                    {
                        vexpect = testPoints[0][tp];
                    }
                    else // SE-
                    {
                        vexpect = -1.0 * testPoints[0][tp];
                    }

                    if (vexpect < 0.0) {
                        loLim = (vexpect*pctHiLim) - offsetLoLim;
                        hiLim = (vexpect*pctLoLim) + offsetHiLim;
                    }
                    else {
                        loLim = (vexpect*pctLoLim) - offsetLoLim;
                        hiLim = (vexpect*pctHiLim) + offsetHiLim;
                    }
                }

                // Read measurement samples.
                FloatS2D simData(numDigPins, nSamples, vexpect);
                DSP.ReadWaveform(wvfmName, digPins, digData, simData);
                // Avg measured results
                FloatS1D digAvg(numDigPins);
                for (unsigned int i=0; i < numDigPins; ++i) {
                    digAvg[i] = PRISMDcvUtil::average(digData[SITE_1][i], nSamples);
                    if (testPoints[0][tp] > 2.2) {
                        // Add the THCTL voltage to the averaged digitizer reading.
                        switch (conn) {
                            case PRISMDcvUtil::sePlus:
                                digAvg[i] += testPoints[0][tp]; break;
                            case PRISMDcvUtil::seMinus:
                                digAvg[i] -= testPoints[0][tp]; break;
                            case PRISMDcvUtil::differential:
                                break;
                        }
                    }
                }
                // Save first 2 measurements for calculating cal values.
                if (dcvMode == DCV::calibrate) {
                    if (tp == 0)
                        y3Data[conn] = digAvg;
                    else if (tp == 1)
                        y4Data[conn] = digAvg;
                    else if (tp == 2)
                        y5Data[conn] = digAvg;
                }

                stringstream comment;
                comment << "TP = " << testPoints[0][tp] << "V, Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng];
                comment << ", " << PRISMDcvUtil::connectNames[conn];
                testPassed &= PRISMDcvUtil::DLog(
                        /* testID    */ ++testID,
                        /* utl_IPinML*/ digiPins,
                        /* FloatS1D  */ digAvg,
                        /* expected  */ vexpect,
                        /* loLim     */ loLim,
                        /* hiLim     */ hiLim,
                        /* scaling   */ DCV::DLOG_SCALE_AUTO,
                        /* units     */ DCV::DLOG_UNIT_VOLT,
                        /* comment   */ comment.str().c_str());

                DSP.Stop(srcPins);
                DSP.SetCommonModeOffset(srcPins, 0.0);
                // Return THCTL Vforce to 0V.
                if (prismCage0Present) {
                    g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                    hwc.usDelay().wait(reg.getTag(settleTime).get());
                    g_pmu->close_relay_cal_bus(thc0Slot, 1);
                    g_pmu->gate_off(thc0Slot, 1);
                }
                if (prismCage1Present) {
                    g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                    hwc.usDelay().wait(reg.getTag(settleTime).get());
                    g_pmu->close_relay_cal_bus(thc1Slot, 1);
                    g_pmu->gate_off(thc1Slot, 1);
                }

                if ((testPoints[0][tp] > 2.2) && (conn != PRISMDcvUtil::differential)) {
                  PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);            
                    // Open cal bus connections when finished with THCTL.
                    PRISMDcvUtil::openCalRel(iPins);
                    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS,
                        PRISMDcvUtil::CAL_BUS_DISCONNECT);
                    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO,
                        PRISMDcvUtil::GPIO_DISCONNECT );
                }

            }  // for tp
            PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);            
            PRISMDcvUtil::shortHfToLf(iPins);
            PRISMDcvUtil::closeCalRel(iPins);
            DSP.SetCommonModeOffset(srcPins, 0.0);
            DSP.SetDUTImpedance(digPNPins, 50.0);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            DSP.Disconnect(digPNPins, DSP_LOOPBACK);
            DSP.Disconnect(srcPNPins, DSP_LOOPBACK);
            PRISMDcvUtil::openCalRel(iPins);
            PRISMDcvUtil::openHfToLf(iPins);
        }  // for conn

        // Calculation of cal values requires measurements from both the SE+ and SE-
        // paths, and possibly the diff path, too.
        if (dcvMode == DCV::calibrate) {
            // Calculate Gain and Offset per the equations in the PPS
            utl_IPinMLIter pinItr;
            int inst(0);
            int prevSlot = -1;
            PHX_PRISM::PRISMBoardCalData *calData(0);
            for (pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr, ++inst) {
                double y3plus  = y3Data[PRISMDcvUtil::sePlus][inst];
                double y4plus  = y4Data[PRISMDcvUtil::sePlus][inst];
                double y5plus  = y5Data[PRISMDcvUtil::sePlus][inst];
                double y3minus = y3Data[PRISMDcvUtil::seMinus][inst];
                double y4minus = y4Data[PRISMDcvUtil::seMinus][inst];
                double y5minus = y5Data[PRISMDcvUtil::seMinus][inst];
                // double y3diff  = y3Data[PRISMDcvUtil::differential][inst];
                // double y4diff  = y4Data[PRISMDcvUtil::differential][inst];
                // double y5diff  = y5Data[PRISMDcvUtil::differential][inst];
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
                // Core::ResourceItem const &ritem(rsrc.getFirstResourceItem());
                // int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                Cosmos::ArrayOfDouble coeffs;

                double y3avg = (y3plus - y3minus) / 2;
                double y4avg = (y4plus - y4minus) / 2;
                double y5avg = (y5plus - y5minus) / 2;
                // Gain & offset for VCM DAC
                gainData[inst] = (testPoints[0][1] - testPoints[0][0]) / (y4avg - y3avg);
                offset[inst]   = testPoints[0][0] - (gainData[inst] * y3avg);
                if (showDebug) {
                    std::cout << "y3Avg = " << y3avg << " y3plus = " << y3plus << " y3minus = " << y3minus << std::endl;
                    std::cout << "y4Avg = " << y4avg << " y4plus = " << y4plus << " y4minus = " << y4minus << std::endl;
                    std::cout << "y5Avg = " << y5avg << " y5plus = " << y5plus << " y5minus = " << y5minus << std::endl;
                    std::cout << "Calculated Offset = " << offset[inst] <<std::endl;
                    std::cout << "Measured Offset = " << -y5avg /*offset[inst]*/ <<std::endl;
                }
            }  // for pinItr

            // Datalog the gain and offset.
            stringstream comment, limitName;
            double vexpect = 0.0;
            double loLim   = 0.0;
            double hiLim   = 0.0;
            limitName << "awg_vcm_cal_gain_"
                      << PRISMDcvUtil::ddsRangeNames[vrng];
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
            comment << "gain Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng] ;
            testPassed &= PRISMDcvUtil::DLog(
                                             /* testID    */ ++testID,
                                             /* utl_IPinML*/ digiPins,
                                             /* FloatS1D  */ gainData,
                                             /* expected  */ vexpect,
                                             /* loLim     */ loLim,
                                             /* hiLim     */ hiLim,
                                             /* scaling   */ DCV::DLOG_SCALE_NONE,
                                             /* units     */ DCV::DLOG_UNIT_NONE,
                                             /* comment   */ comment.str().c_str());

            // Gain and Offset are stored in the cal file (if there are no
            // failures).  Gain error and offset error are logged only, not saved.
            // They may be used in the future to calculate a run-time correction for
            // the diff offset DAC, as explained in the PPS.
            comment.str("");
            limitName.str("");
            limitName << "awg_vcm_cal_offset_"
                      << PRISMDcvUtil::ddsRangeNames[vrng];
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
            comment << "offset Vrange = " << PRISMDcvUtil::ddsRangeNames[vrng] ;
            testPassed &= PRISMDcvUtil::DLog(
                                             /* testID    */ ++testID,
                                             /* utl_IPinML*/ digiPins,
                                             /* FloatS1D  */ offset,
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
                utl_IRFloatS1DIter offsetItr(offset, pinItr);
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

                    double coeffs1D[2] = {offset[inst], gainData[inst]};
                    Cosmos::ArrayOfDouble coeffs(&coeffs1D[0], 2 /*size*/, false /*rflg*/);
                    Core::HWContext::ResourcePusher push(hwc, rsrc);
                    // The double array is the coefficients C0, C1, etc. (offset, gain).
                    // Subscripts are [range][channel].  The calfile uses sequential
                    // indices for channel (0..7), not the raw testerbus resource
                    // numbers.
                    // While the cal measurements are made on a per-path basis (SE+,
                    // SE-, diff), the computed cal values are not; they are just
                    // per-channel and per voltage range.
                    int chan = PHX_PRISM::PrismConfigSupport::getDspRelChannelId(ritem);
                    calData->source.dc.vcm.data.accessElement()[vrng][chan].setDArray(coeffs);
                    calData->source.dc.vcm.data.writeDataToHw(hwc);

                    ++inst;
                }  // for pinItr
            }  // if testPassed
        }  // if (dcvMode == calibrate)

    }  // for vrng

    // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
    // the Input Termination Relays to keep input close to zero).
    DSP.SetCommonModeOffset(digPins, 0.0);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::checkAllBusy(srciPins);
    PRISMDcvUtil::checkAllBusy(digiPins);

    hwc.usDelay().wait(reg.getTag(1000).get()); // relay settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_AwgVcmCal::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource srcPinsRsrc(srciPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::setDdsTone(srcPinsRsrc, 0.0 /*freq*/, 0.0 /*amplitude*/, 0.0 /*phase*/);

}

// ---------------------------------------------------------------------------
