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
// Module: PRISM_AdcDataBits.cpp
//
// Purpose:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_AdcDataBits.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"                     // for get_thc_for_slot()
#include "PRISM_Check_TestID_Registry.h"                        // for PRISM_ck_Registry
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "../common/PRISM_DiagUtil.h"
#include <iomanip>
#include <math.h>
#include "DCVDatalog/genericDlog.h"

//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }
    // 14-bit ADC and 10-bit uncalibrated accuracy
    // samples = (2^(14-10))^2 = 2^8 = 256
    const int maxDataBits = 14;
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_AdcDataBits::Execute(const utl_IPinML& iPins)
{
    using namespace std;
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource digPinsRsrc("DIGPRISM");
    digPinsRsrc &= allPinsRsrc;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    bool testPassed = true;
    int testID = 0;
    unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
    StringS wvfmName = "DIGCapture";
    // The real MEMDAT LSB is something like 1.19e-6 volts, but DSP.ReadWaveform shifts the raw
    // data left 7 bits, which is equivalent to multiplying by 128.
    const double memdatLsb = (LTXC::PHX_PRISM::SEG1::PRISM::MEMDAT_DAT_LSB * 128);
    const int adcCodes[] =
    {
        0x0000,
        0x0001,
        0x0002,
        0x0004,
        0x0008,
        0x0010,
        0x0020,
        0x0040,
        0x0080,
        0x0100,
        0x0200,
        0x0400,
        0x0800,
        0x1000,
        0x2000
    };

    int LsbsToSkip = 0;
    int verbose = 0;
    int nSamples = 256;
    double sampleRate = 400e6;
    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("LSBsToSkip", LsbsToSkip);
    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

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
        g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->close_relay_cal_bus(thc0Slot, 1);
        g_pmu->gate_on(thc0Slot, 1);
    }
    if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc1Slot = thc1.getFirstResourceItem().getSlotId();
        if (!g_pmu->init(thc1Slot))
        {
            DCV::GenericDlog::DLogFailMessage(thc1Slot, TR_NO_INT, 0,"Failure to Initialize PMU","");
        }
        g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->close_relay_cal_bus(thc1Slot, 1);
        g_pmu->gate_on(thc1Slot, 1);
    }

    // Set Connection Path
    // best practice to also connect the sense lines.
    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF_WE |
                                                                                       LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF |
                                                                                       LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS_WE |
                                                                                       LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS |
                                                                                       LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LF_WE |
                                                                                       LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LF |
                                                                                       LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LS_WE |
                                                                                       LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LS);
    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO, PRISMDcvUtil::GPIO1_CONNECT |
                                                                                     PRISMDcvUtil::GPIO3_CONNECT );
    PRISMDcvUtil::setDigGain(iPins, PRISMDcvUtil::gain1);
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::shortHfToLf(iPins);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(digPins, 0.0);
    unsigned int data = DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P |
        DBG_DUT_CONNECT_1_MB_P_WE   | DBG_DUT_CONNECT_1_MB_P |
        DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N |
        DBG_DUT_CONNECT_1_MB_N_WE   | DBG_DUT_CONNECT_1_MB_N;

    for (Core::SegmentRsrcIter sItr(digPinsRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        // Close all eight channel Cal_Hi_Bus Relays
        reg.write(CAL_REL, CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI |
                           CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO);
        hwc.usDelay() |= reg.getTag(settleTime).get();
        reg.write(DBG_DUT_CONNECT_1, data);
        hwc.usDelay() |= reg.getTag(settleTime).get();
    }

    // Do not call OpenHfToLf here, because this diag uses a non-standard cal bus
    // connection, and the restore in OpenHfToLf will destroy that connection.
    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO,
        PRISMDcvUtil::GPIO1_CONNECT |
        PRISMDcvUtil::GPIO3_CONNECT |
        PRISMDcvUtil::GPIO_DISCONNECT );
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::HiZ);
    hwc.usDelay().wait();
    PRISMDcvUtil::checkAllBusy(digiPins);

    // Previous connections will not change for the duration of this test
    double vexpect = 0.0;
    double loLim  = 0.0;
    double hiLim  = 0.0;

    // Setup Dig
    DSP.DefineWaveform(wvfmName, digPins);
    DSP.SetRange(wvfmName, 2); // 2V Range
    DSP.SetSampleRate(wvfmName, sampleRate); // Max rate for PRISM
    DSP.SetPoints(wvfmName, nSamples);
    // Measure
    DSP.Select(wvfmName, digPins);   // associate waveform with pins
    DSP.Prepare();

    for (int bit = LsbsToSkip; bit <= 14; ++bit)
    {
        bool codeDetected[numDigPins];
        for (unsigned int j =0; j < numDigPins; ++j)
            codeDetected[j] = 0;
        FloatS1D digAvg(numDigPins);
        std::stringstream limitName;
        limitName << "0x"<< std::hex << std::setfill('0') << std::setw(4) << adcCodes[bit] << std::dec << " Transition";
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), vexpect, loLim, hiLim, 0.0, 0.0, 0.0);
        double forceVal[2];
        // The INL of the ADC is +/- 3 LSB. So first step will be -3(LSB) of
        // the bit weight and the second step will be +3(LSB).
        forceVal[0] = (adcCodes[bit] * memdatLsb) - ((adcCodes[bit]* memdatLsb)/5.0);
        forceVal[1] = (adcCodes[bit] * memdatLsb) + ((adcCodes[bit]* memdatLsb)/5.0);
        for (int step = 0; step < 2; ++step)
        {
            if(verbose == 1)
                std::cout << "ForceV =" << forceVal[step] <<std::endl;
            if (prismCage0Present) {
                g_pmu->force(thc0Slot, 1, forceVal[step], 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                g_pmu->close_relay_cal_bus(thc0Slot, 1);
                g_pmu->gate_on(thc0Slot, 1);
            }
            if (prismCage1Present) {
                g_pmu->force(thc1Slot, 1, (forceVal[step]), 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
                g_pmu->close_relay_cal_bus(thc1Slot, 1);
                g_pmu->gate_on(thc1Slot, 1);
            }
            hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay

            DSP.Start(digPins);
            DSP.Wait(digPins);
            DSP.Stop(digPins);
            FloatM2D digData(digPins.GetNumPins(), nSamples);
            FloatM2D simData(digPins.GetNumPins(), nSamples);
            DSP.ReadWaveform(wvfmName, digPins, digData, simData);
            IntS1D measAdcCode(digPins.GetNumPins(), 1);

            int chan = 0;
            for (utl_IPinMLIter  pinItr = digiPins.Begin(); !pinItr.End(); ++pinItr, ++chan) {
                // After first iteration, if expected ADC code is detected per
                // channel, then skip that channel as to not overwrite already
                // good data.
                if (codeDetected[chan])
                    continue;
                reg.setResource((*pinItr).GetTesterBusResourceItem());
                if (verbose == 2)
                {
                    std::cout << "ReadWaveform  = ";
                    for (int sample = 0; sample < nSamples; ++sample)
                    {
                        std::cout << std::hex << digData[SITE_1][chan][sample] << ",";
                    }
                    std::cout << std::endl;
                }
                if (!isSim()) {
                    digAvg[chan] = (PRISMDcvUtil::average(digData[SITE_1][chan], nSamples));
                    measAdcCode[chan] = digAvg[chan]/ (memdatLsb);
                    if (verbose == 1)
                    {
                        cout << "digAvg = " << digAvg[chan] << endl;
                        std::cout << "measAdcCode = " <<  std::hex << measAdcCode[chan] << std::dec << std::endl;
                    }
                }
                else { // Simulation Data
                    digAvg[chan] = forceVal[1];
                    measAdcCode[chan] = digAvg[chan] / (memdatLsb);
                }
            } //  for (utl_IPinMLIter  pinItr

            for (unsigned int i = 0; i < numDigPins; ++i) {
                if (!codeDetected[i])
                    codeDetected[i] = measAdcCode[i] & adcCodes[bit];

                if (!codeDetected[i]  && (step == 1)) // ADC bit not detected after final step
                    std::cout << "No bit transition found at " << "0x"<< std::hex << std::setfill('0') << std::setw(4)
                              << adcCodes[bit] << std::dec << " for CH " << i+1 << std::endl;
            }
        } // for step loop
        std::stringstream comment;
        comment << "ADC bit 0x" << std::hex << std::setfill('0') << std::setw(4) << adcCodes[bit] << std::dec << " transition";
        testID = bit;
        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ digAvg,
                /* expected  */ forceVal[1],
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ comment.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );
    } // for bit loop

    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect);
    hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
    PRISMDcvUtil::checkAllBusy(digiPins);
    // Force 0V with the THCTL to avoid hot switching
    if (prismCage0Present) {
        g_pmu->force(thc0Slot, 1, 0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->gate_on(thc0Slot, 1);
        g_pmu->gate_off(thc0Slot, 1);
    }
    if (prismCage1Present) {
        g_pmu->force(thc1Slot, 1, 0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->gate_on(thc1Slot, 1);
        g_pmu->gate_off(thc1Slot, 1);
    }
    hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
} // end PRISM_AdcDataBits::Execute

// ---------------------------------------------------------------------------

void PRISM_AdcDataBits::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        std::cout << __PRETTY_FUNCTION__ << std::endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
}

// ---------------------------------------------------------------------------
