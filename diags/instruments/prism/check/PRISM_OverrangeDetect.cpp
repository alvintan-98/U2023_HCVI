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
// Module: PRISM_OverrangeDetect.cpp
//
// Purpose:
// For algorithm, See PRISM PPS
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_OverrangeDetect.h"
#include "config/phx_prism/PRISMGlobals.h"                      // for MAX_CHANNELS_PER_SEGMENT
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"            // PRISM registers
#include "PRISM_Check_TestID_Registry.h"
#include "../common/PRISM_DiagUtil.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"                     // for get_thc_for_slot()
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismBoardCalData.h"
#include <iomanip>
#include <math.h>
#include <cfloat>                                               // DBL_MAX

//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace PHX_PRISM;
using namespace SEG1::PRISM;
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
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_OverrangeDetect::Execute(const utl_IPinML& iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    // unsigned const numDigPins = digPins.GetNumPins();  // assume numSites == 1
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource awgPinsRsrc("AWGPRISM");
    awgPinsRsrc &= allPinsRsrc;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));

    bool testPassed = true;
    int testID = 0;
    int verbose = 0;
    int nSamples = 256; // ENOB = 4
    double sampleRate = 400e6;
    using namespace LTXC::PHX_PRISM::SEG0::CPIN;  // for CALBUS
    using namespace LTXC::PHX_PRISM::SEG1::CPIN;  // for GPIO

    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DCV::GenericDlog::useRegistry(PRISM_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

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
    }
    // Must enable Cal for overrange detect test to work
    for (Core::SlotRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        PRISMBoardCalData &calData(PRISMBoardCalData::reference(*(sItr.currInstrInfo())));
        calData.writeDataToHw(hwc); //cal data written to HW, calstruct not modified.
    }

    for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
    {
        reg.setResource(*digItr);
        // Connect Term Bal, Term(Lo-Z), Gain=1x, differential
        // This writes a 1 to VCM_BAL, which opens the relay.  Refer to
        // the PRISM functional spec to confirm.
        reg.write(DIG_REL, DIG_REL_VCM_BAL_WE | DIG_REL_VCM_BAL |
                  DIG_REL_GAIN_CTL_WE | 0x2);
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

    }
    if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
        thc1Slot = thc1.getFirstResourceItem().getSlotId();
        if (!g_pmu->init(thc1Slot))
        {
            DCV::GenericDlog::DLogFailMessage(thc1Slot, TR_NO_INT, 0,"Failure to Initialize PMU","");
        }
    }

    // Set Connection Path
    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF_WE |
                                           LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF    |
                                           LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LF_WE |
                                           LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LF    |
                                           LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LS_WE |
                                           LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LS    |
                                           LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS_WE |
                                           LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS);
    // Close KHF_PHF and KLF_PLF
    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO,
                                           PRISMDcvUtil::GPIO_DISCONNECT |
                                           PRISMDcvUtil::GPIO1_CONNECT |
                                           PRISMDcvUtil::GPIO3_CONNECT);
//     unsigned int data = DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P
//         | DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P
//         | DBG_DUT_CONNECT_1_LOOP_N_WE | DBG_DUT_CONNECT_1_LOOP_N
//         | DBG_DUT_CONNECT_1_MB_N_WE | DBG_DUT_CONNECT_1_MB_N;

    for (Core::SegmentRsrcIter sItr(digiPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        // Close all eight channel Cal_Hi_Bus, Cal_Lo_Bus Relays
        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO | CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
        //reg.write(DBG_DUT_CONNECT_1, data);
        hwc.usDelay() |= reg.getTag(settleTime).get();
    }
    PRISMDcvUtil::forceZero(iPins);
    DSP.SetDUTImpedance(digPins, 50);  // Hi-z impedance
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    // The reason for having connect followed immediately by disconnect is
    // because the PRISM driver requires that AWG be connected before DIG to
    // avoid glitching / hot switches.  Here, the THCTL substitues for the AWG
    // as the known force voltage.
    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF);
    DSP.Connect(digPins/*+srcPins*/, DSP_LOOPBACK, DSP_MODE_DIFF); // Need to Connect so appropriate cal factors are applied
    PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::awgLoop);
    // Close cal relays again, because DSP.Connect opens them for "safe state."
    for (Core::SegmentRsrcIter sItr(digiPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        // Close all eight channel Cal_Hi_Bus, Cal_Lo_Bus Relays
        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO | CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
        //reg.write(DBG_DUT_CONNECT_1, data);
        hwc.usDelay() |= reg.getTag(settleTime).get();
    }

    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    if (prismCage0Present) {
      g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
      g_pmu->close_relay_cal_bus(thc0Slot, 1);
      g_pmu->gate_off(thc0Slot, 1);
    }
    if (prismCage1Present) {
      g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
      g_pmu->close_relay_cal_bus(thc1Slot, 1);
      g_pmu->gate_off(thc1Slot, 1);
    }

    DSP.SetDUTImpedance(digPins, DBL_MAX);  // Hi-z impedance
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    hwc.usDelay().wait(); // Wait for all queued tag delays.

    // Test 0: In range Voltage (0.0V)
    // Test 1: Overrange Voltage (3.0V)
    for (int test = 0; test < 3; ++test)
    {
        double forceVoltage = 0;
        string dspComment;
        string calComment;
        int expectVal;
        switch (test) {
            case 0:
                // Force 0.5V
                forceVoltage = 0.0;
                dspComment = "DSP_CSR.OVR, FV=0V";
                calComment = "CAL_CSR.DIG_ADC_COR_UNF_OVF, FV=0V";
                expectVal = 0; // Overrange bits should NOT be set
                break;
            case 1:
                // Force 3V
                forceVoltage = 2.5;
                dspComment = "DSP_CSR.OVR, FV=3.0V";
                //calComment = "CAL_CSR.DIG_ADC_COR_UNF_OVF, FV=3.0V";
                expectVal = 1; // Overrange bits should be set
                break;
            case 2:
                // Force 3V and Cal Gain to 2
                forceVoltage = 2.5;
                //dspComment = "DSP_CSR.OVR, FV=3.0V";
                calComment = "CAL_CSR.DIG_ADC_COR_UNF_OVF, FV=3.0V";
                expectVal = 1; // Overrange bits should be set
        }

        if (prismCage0Present) {
            g_pmu->force(thc0Slot, 1, forceVoltage, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            g_pmu->close_relay_cal_bus(thc0Slot, 1);
            g_pmu->gate_on(thc0Slot, 1);
        }
        if (prismCage1Present) {
            g_pmu->force(thc1Slot, 1, forceVoltage, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            g_pmu->close_relay_cal_bus(thc1Slot, 1);
            g_pmu->gate_on(thc1Slot, 1);
        }
        // Wait for voltage to settle
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        if (test == 2)
        {
            for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
            {
                reg.setResource(*digItr);
                // Set Gain to 2 for Hi-Z, Diff, 1V range
                reg.write(DIG_ADC_CAL_P, 0x23); // Diff,Term Gain at cal hydrant address 35
                reg.write(DIG_ADC_CAL, 0x2fff); // Set Gain to 2
            }
        }

        StringS wvfmName = "DIGCapture";
        DSP.DefineWaveform(wvfmName, digPins);
        DSP.SetRange(wvfmName, 1.0);
        DSP.SetSampleRate(wvfmName, sampleRate); // Max rate for PRISM
        DSP.SetPoints(wvfmName, nSamples);

        // Measure.
        DSP.Select(wvfmName, digPins);   // associate waveform with pins
        DSP.Prepare();
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        DSP.Start(digPins);
        DSP.Wait(digPins);
        DSP.Stop(digPins);
        // ReadWaveform() is not needed since the overrange bit gets set
        // during the capture, and not the transfer from data mem to CPU
        if (showDebug)
        {
            FloatM2D digData(digPins.GetNumPins(), nSamples);
            FloatM2D simData(digPins.GetNumPins(), nSamples);
            DSP.ReadWaveform(wvfmName, digPins, digData, simData[SITE_1]);
            //Avg measured results
            FloatS1D digAvg(digPins.GetNumPins());
            for (int chan = 0; chan < digPins.GetNumPins(); ++chan) {
                digAvg[chan] = (PRISMDcvUtil::average(digData[SITE_1][chan], nSamples));
                std::cout << "digAvg = " << digAvg[chan] << std::endl;
            }
            for (int chan = 0; chan < digPins.GetNumPins(); ++chan) {
                for (int i = 0; i < nSamples; ++i)
                    std::cout << digData[chan][i] << ",\n";
            }
        }

        int index = 0;
        UnsignedS1D dspCsrFlag(digPins.GetNumPins(),0);
        UnsignedS1D calCsrFlag(digPins.GetNumPins(),0);
        for (DigChannelGroupIter dItr(digiPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr) {
            bool regVal = 0;
            reg.setResource(*dItr);
            // Read DSP_CSR overrange bit
            regVal = reg.read(DSP_CSR) & (DSP_CSR_OVR);
            dspCsrFlag[index] = regVal;
            // Read CAL_CSR overrange bit
            regVal = reg.read(CAL_CSR) & (CAL_CSR_DIG_ADC_COR_UNF_OVF);
            calCsrFlag[index] = regVal;
            ++index;
        }
        if (isSim() && (test!=0))
        {
            dspCsrFlag = 1;
            calCsrFlag = 1;
        }
        if (test != 2)
        {
            testPassed &= PRISMDcvUtil::DLog(
                                             /* testID    */ ++testID,
                                             /* utl_IPinML*/ digiPins,
                                             /* FloatS1D  */ dspCsrFlag,
                                             /* expected  */ expectVal,
                                             /* loLim     */ expectVal,
                                             /* hiLim     */ expectVal,
                                             /* scaling   */ DCV::DLOG_SCALE_NONE,
                                             /* units     */ DCV::DLOG_UNIT_INT,
                                             /* comment   */ dspComment.c_str());
        }
        if (test != 1)
        {
            testPassed &= PRISMDcvUtil::DLog(
                                             /* testID    */ ++testID,    // testID 004 when test == 2
                                             /* utl_IPinML*/ digiPins,
                                             /* FloatS1D  */ calCsrFlag,
                                             /* expected  */ expectVal,
                                             /* loLim     */ expectVal,
                                             /* hiLim     */ expectVal,
                                             /* scaling   */ DCV::DLOG_SCALE_NONE,
                                             /* units     */ DCV::DLOG_UNIT_INT,
                                             /* comment   */ calComment.c_str());
        }

        // Set an in-range voltage before clearing overrange flags
        if (prismCage0Present) {
            g_pmu->force(thc0Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            g_pmu->close_relay_cal_bus(thc0Slot, 1);
            g_pmu->gate_on(thc0Slot, 1);
        }
        if (prismCage1Present) {
            g_pmu->force(thc1Slot, 1, 0.0, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            g_pmu->close_relay_cal_bus(thc1Slot, 1);
            g_pmu->gate_on(thc1Slot, 1);
        }
        // Wait for voltage to settle
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        if (test == 2)
        {
            for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
            {
                reg.setResource(*digItr);
                // Revert  Gain to 1 for Hi-Z, Diff, 1V range
                reg.write(DIG_ADC_CAL_P, 0x23); // Diff,Term Gain at cal hydrant address 35
                reg.write(DIG_ADC_CAL, 0x2000); // Set Gain to 1
            }
        }
        // Clear the overrange bits
        for (Core::SegmentRsrcIter dItr(digiPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr) {
            reg.setResource(*dItr);
            reg.write(DSP_CSR, DSP_CSR_OVR);
            reg.write(CAL_CSR, CAL_CSR_DIG_ADC_COR_UNF_OVF);
            if (showDebug)
            {
                cout << "DSP_CSR[" << *dItr << "] = " << hex << reg.read(DSP_CSR) << dec <<endl;
                cout << "CAL_CSR[" << *dItr << "] = " << hex << reg.read(CAL_CSR) << dec <<endl;
            }
        }
    } // for test

    // Open all Relays & Set all channels' Input Impedance to 50 ohm (i.e. close
    // the Input Termination Relays to keep input close to zero). Set THCtl
    // Vforce to 0V.
    if (prismCage0Present) {
        g_pmu->force(thc0Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->gate_on(thc0Slot, 1);
    }
    if (prismCage1Present) {
        g_pmu->force(thc1Slot, 1, 0.0 /*vforce*/, 16.0/*vrange*/, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
        g_pmu->gate_on(thc1Slot, 1);
    }

    PRISMDcvUtil::shortHfToLf(iPins);
    PRISMDcvUtil::closeCalRel(iPins);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetCommonModeOffset(digPins, 0.0);
    // Wait for voltage to settle
    // Use LoZ term to keep DIG inputs close to 0V.
    DSP.SetDUTImpedance(digPins, 50);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    hwc.usDelay().wait(); // Wait for all queued tag delays.
    //PRISMDcvUtil::checkAllBusy(digiPins);
    //PRISMDcvUtil::checkAllBusy(srciPins);

    //***************************************************************** DIG_VCM_DAC Overrange *****************************************************************************

    PRISMDcvUtil::forceZero(iPins);
    DSP.SetDUTImpedance(digPins, 50.0);  // Lo-z impedance
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    DSP.Connect(srcPins, DSP_LOOPBACK, DSP_MODE_DIFF); // Need to Connect so appropriate cal factors are applied
    DSP.Connect(digPins, DSP_LOOPBACK, DSP_MODE_DIFF); // Need to Connect so appropriate cal factors are applied

    PRISMDcvUtil::connectLoopback(srciPins, false /*disconnect*/,
                                  PRISMDcvUtil::differential, PRISMDcvUtil::awgLoop);

    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    DSP.SetDUTImpedance(digPins, 50.0);  // Lo-z impedance
    for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
    {
        reg.setResource(*digItr);
        reg.write(CAL_CSR, CAL_CSR_DIG_ADC_COR_UNF_OVF);
        // Connect Term Bal, Term(Lo-Z), Gain=1x, differential
        // TODO:  de-scope to digItr instead of digiPins and iPins.
        PRISMDcvUtil::connectDigVcm(digiPins, PRISMDcvUtil::digVcmConnect);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
        reg.setResource(*digItr);
        // Per the functional spec, 0 == unbalanced == TERM_BAL relay CLOSED!!
        reg.write(DIG_REL, DIG_REL_VCM_BAL_WE | (0 << DIG_REL_VCM_BAL_OFFSET) |
                  DIG_REL_GAIN_CTL_WE | 0);
    }
    //PRISMDcvUtil::checkAllBusy(digiPins);
    PRISMDcvUtil::openHfToLf(iPins);
    PRISMDcvUtil::openCalRel(iPins);
    hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay

    // Test 0: In range Voltage (0V)
    // Test 1: Overrange Voltage (3.000V)
    // Test 2: Underrange Voltage (-3.000V)
    for (int test = 0; test < 3; ++test)
    {
        double forceVoltage = 0;
        string dspComment;
        string calComment;
        int expectVal;
        switch (test) {
            case 0:
                // Force 0V
                forceVoltage = 0;
                dspComment = "STAT.STAT_CAL_UNF_OVF, FV=0V";
                calComment = "CAL_CSR.DIG_VCM_COR_UNF_OVF, FV=0V";
                expectVal = 0; // Overrange bits should NOT be set
                break;
            case 1:
                // Force +3.000V
                forceVoltage = 0x7fff;
                dspComment = "STAT.STAT_CAL_UNF_OVF, FV=3.000V";
                calComment = "CAL_CSR.DIG_VCM_COR_UNF_OVF, FV=3.000V";
                expectVal = 1; // Overrange bits should be set
                break;
            case 2:
                // Force -3.0V
                forceVoltage = 0x9BF0;
                dspComment = "STAT.STAT_CAL_UNF_OVF, FV=-3.0V";
                calComment = "CAL_CSR.DIG_VCM_COR_UNF_OVF, FV=-3.0V";
                expectVal = 1; // Overrange bits should be set
                break;
        }
        for (Core::SegmentRsrcIter digItr(digiPins.GetFilteredTesterBusResource()); !digItr.atEnd(); ++digItr)
        {
            reg.setResource(*digItr);
            // Set Gain to 2 for Lo-Z, Diff
            reg.write(DIG_VCM_CAL_P, 0x29); // Diff,Term Gain at cal hydrant address 41
            reg.write(DIG_VCM_CAL, 0xffff); // Set Gain to 2
            PRISMDcvUtil::setDacVal(*digItr, DIG_VCM_DAC_REF1, forceVoltage);
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());

        int index = 0;
        UnsignedS1D dspCsrFlag(digPins.GetNumPins(),0);
        UnsignedS1D calCsrFlag(digPins.GetNumPins(),0);
        hwc.usDelay().wait(); // Wait for all queued tag delays.
        for (DigChannelGroupIter dItr(digiPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr) {
            bool regVal = 0;
            reg.setResource(*dItr);
            // Read STAT overrange bit
            regVal = reg.read(STAT) & (STAT_CAL_UNF_OVF);
            dspCsrFlag[index] = regVal;
            // Read CAL_CSR overrange bit
            regVal = reg.read(CAL_CSR) & (CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF);
            calCsrFlag[index] = regVal;
            ++index;
        }
        if (isSim() && (test!=0))
        {
            dspCsrFlag = 1;
            calCsrFlag = 1;
        }
        testPassed &= PRISMDcvUtil::DLog(
                                         /* testID    */ ++testID,   // testID 005 when test == 0
                                         /* utl_IPinML*/ digiPins,
                                         /* FloatS1D  */ dspCsrFlag,
                                         /* expected  */ expectVal,
                                         /* loLim     */ expectVal,
                                         /* hiLim     */ expectVal,
                                         /* scaling   */ DCV::DLOG_SCALE_NONE,
                                         /* units     */ DCV::DLOG_UNIT_INT,
                                         /* comment   */ dspComment.c_str());
        testPassed &= PRISMDcvUtil::DLog(
                                         /* testID    */ ++testID,
                                         /* utl_IPinML*/ digiPins,
                                         /* FloatS1D  */ calCsrFlag,
                                         /* expected  */ expectVal,
                                         /* loLim     */ expectVal,
                                         /* hiLim     */ expectVal,
                                         /* scaling   */ DCV::DLOG_SCALE_NONE,
                                         /* units     */ DCV::DLOG_UNIT_INT,
                                         /* comment   */ calComment.c_str());

        // Clear the overrange bits
        for (DigChannelGroupIter dItr(digiPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr) {
            reg.setResource(*dItr);
            // Set Gain to 1 for Lo-Z, Diff, and set an in-range
            // voltage i.e 0V before clearing flags
            reg.write(DIG_VCM_CAL_P, 0x29); // Diff,Term Gain at cal hydrant address 41
            reg.write(DIG_VCM_CAL, 0x8000);
            PRISMDcvUtil::setDacVal(*dItr, DIG_VCM_DAC_REF1, 0);
            // Wait for voltage to settle
            hwc.usDelay().wait(reg.getTag(1000).get());
            // Clear the flags
            //reg.write(DSP_CSR, DSP_CSR_OVR);
            reg.setResource(*dItr);
            reg.write(CAL_CSR, CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF); //| CAL_CSR_DIG_ADC_COR_UNF_OVF);
            if (showDebug)
            {
                cout << "CAL_CSR[" << *dItr << "] = " << hex << reg.read(CAL_CSR) << dec <<endl;
            }
        }
    }
    PRISMDcvUtil::forceZero(iPins);
    DSP.SetCommonModeOffset(digPins, 0.0);
    // Use LoZ term to keep DIG inputs close to 0V.
    DSP.SetDUTImpedance(digPins, 50);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    DSP.Disconnect(digPins, DSP_LOOPBACK);
    DSP.Disconnect(srcPins, DSP_LOOPBACK);
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);

    //***************************************************************** SRC_DAC Overrange *****************************************************************************
          DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
    // Set 20dB path range to select appropriate cal factors
    for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
    {
        reg.setResource(*awgItr);
        // Connect Term Bal, Term(Lo-Z), Gain=1x, differential
        reg.write(SRC_REL, SRC_REL_RNG_SEL_WE | SRC_REL_RNG_SEL);
    }
    hwc.usDelay().wait(reg.getTag(settleTime).get());
    // SrcDac 0 = AWG VCM DAC
    // SrcDac 1 = AWG Off Dac
    // SrcDac 2 = DDS Cal Unf/Ovf
    // SrcDac 3 = DDS Frequency Ovr
    for (int srcDac = 0; srcDac < 4; ++srcDac)
    {
        // TODO: Remove following skip after dds_asf_ovf_und flag behavior is
        // understood.
        if (srcDac == 2)
            continue;
        unsigned int regAddr;
        string statName;
        string calName;
        unsigned int calPtr;
        unsigned int calAddr;
        unsigned int flagBit;
        unsigned int csrAddr;

        switch (srcDac) {
            case 0:
                // AWG VCM DAC
                regAddr = SRC_VCM_DAC_REF1;
                calPtr = SRC_VCM_CAL_P;
                calAddr = SRC_VCM_CAL;
                statName = "STAT.STAT_CAL_UNF_OVF, ";
                calName = "CAL_CSR.SRC_VCM_COR_UNF_OVF, ";
                flagBit = CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF;
                csrAddr = CAL_CSR;
                break;
            case 1:
                // AWG Off DAC
                regAddr = SRC_VOS_DAC_REF;
                calPtr = SRC_VOS_CAL_P;
                calAddr = SRC_VOS_CAL;
                statName = "STAT.STAT_CAL_UNF_OVF, ";
                calName = "CAL_CSR.CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF, ";
                flagBit = CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF;
                csrAddr = CAL_CSR;
                break;
            case 2:
                // DDS ASF Cal
                calPtr = SRC_DDS_ASF_CAL_P;
                calAddr = SRC_DDS_ASF_CAL;
                statName = "STAT.STAT_DDS_ASF_UNF_OVF, ";
                calName = "SRC_CSR.SRC_CSR_DDS_ASF_CAL_UNF_OVF, ";
                flagBit = SRC_CSR_DDS_ASF_CAL_UNF_OVF;
                csrAddr = SRC_CSR;
                break;
            case 3:
                // DDS Freq Ovr
                calPtr = SRC_DDS_ASF_CAL_P;
                calAddr = SRC_DDS_ASF_CAL;
                statName = "STAT.STAT_SRC_SEQ_ERR, ";
                calName = "SRC_CSR.SRC_CSR_DDS_FREQ_OVR, ";
                flagBit = SRC_CSR_DDS_FREQ_OVR;
                csrAddr = SRC_CSR;
                break;
        }

        // Test 0: In range Voltage
        // Test 1: Overrange Voltage
        // Test 2: Underrange Voltage (for Dacs only)
        for (int test = 0; test < 3; ++test)
        {
            // Skip check of DDS Underflow and Freq Underrange
            if ((srcDac >= 2) && (test == 2))
                continue;
            double forceVoltage(0);
            double amplitude(0);
            // double awgOffset(0);
            double ftw(0);
            int expectVal;
            ostringstream statComment;
            ostringstream calComment;
            switch (test) {
                case 0:
                    // Force 0V
                    forceVoltage = 0;
                    if (srcDac < 2)
                    {
                        statComment << statName << "FV=0V";
                        calComment << calName << "FV=0V";
                    }
                    else if (srcDac == 2)
                    {
                        statComment << statName << "Amplitude=0V";
                        calComment << calName << "Amplitude=0V";
                    }
                    else if (srcDac == 3)
                    {
                        statComment << statName << "FTW = 0";
                        calComment << calName << "FTW = 0";
                    }
                    expectVal = 0; // Overrange bits should NOT be set
                    amplitude = 0; // For DDS only
                    ftw = 0; // For DDS Freq Ovr only
                    break;
                case 1:
                    // Force +4.096V
                    forceVoltage = 0x7fff;
                    if (srcDac < 2)
                    {
                        statComment << statName << "FV=4.096V";
                        calComment << calName << "FV=4.096V";
                    }
                    else if (srcDac == 2)
                    {
                        statComment << statName << "Amplitude=0.8V,Gain=2";
                        calComment << calName << "Amplitude=0.8V,Gain=2";
                    }
                    else if (srcDac == 3)
                    {
                        statComment << statName << "FTW = 0xffffffff";
                        calComment << calName << "FTW = 0xffffffff";
                    }
                    expectVal = 1; // Overrange bits should be set
                    amplitude = 0.8; // For DDS only
                    ftw = 0xffffffff;
                    break;
                case 2:
                    // Force -3.3V
                    forceVoltage = 0x98E0;
                    statComment << statName << "FV=-3.3V";
                    calComment << calName << "FV=-3.3V";
                    expectVal = 1; // Overrange bits should be set
                    break;
            }

            PRISMDcvUtil::forceZero(iPins);
            for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
            {
                reg.setResource(*awgItr);
                reg.write(SRC_REL, SRC_REL_RNG_SEL_WE | 0x00); // Select 20dB pad path
                // Set Gain to 2 for range = 20dB
                reg.write(calPtr, 0x01); // 20dB pad Gain at address 1
                reg.write(calAddr, 0xffff); // Set Gain to 2
                reg.write(calPtr, 0x05); // Bypass pad Gain at address 5
                reg.write(calAddr, 0xffff); // Set Gain to 2
                hwc.usDelay().wait(reg.getTag(settleTime).get());
                if ((srcDac == 0) || (srcDac == 1))
                    PRISMDcvUtil::setDacVal(*awgItr, regAddr, forceVoltage);
            }
            if (srcDac >= 2)
            {
                StringS const awgWaveform("MyAwgWaveform");
                DSP.SetDUTImpedance(digPins, 50);  // Lo-z impedance
                DSP.DefineSineWaveform(awgWaveform, srcPins, amplitude /*80% Fullscale Amplitude*/, 0.0, 0.0, 0, UTL_VOID);
                DSP.Select(awgWaveform, srcPins);
                DSP.Prepare();
                if (srcDac == 3)
                {
                    for (Core::SegmentRsrcIter awgItr(srciPins.GetFilteredTesterBusResource()); !awgItr.atEnd(); ++awgItr)
                    {
                        reg.setResource(*awgItr);
                        reg.write(SRC_TONE_SEQ_P, 0);
                        reg.write(SRC_TONE_SEQ, ftw);
                    }
                }
                DSP.Start(srcPins);
                DSP.Stop(srcPins);
            }

            hwc.usDelay() |= reg.getTag(settleTime).get(); // 1 msec delay
            hwc.usDelay().wait(); // Wait for all queued tag delays.
            int index = 0;
            FloatS1D dspCsrFlag(digPins.GetNumPins(),0);
            FloatS1D calCsrFlag(digPins.GetNumPins(),0);
            // Read overrange flags per channel
            for (AwgChannelGroupIter aItr(srciPins.GetFilteredTesterBusResource()); !aItr.atEnd(); ++aItr) {
                bool regVal = 0;
                reg.setResource(*aItr);
                // Read STAT overrange bit
                regVal = reg.read(STAT) & (STAT_CAL_UNF_OVF);
                if (srcDac == 2) // DDS_ASF
                    regVal = reg.read(STAT) & (STAT_DDS_ASF_UNF_OVF);
                else if (srcDac == 3)
                    regVal = reg.read(STAT) & (STAT_SRC_SEQ_ERR);

                dspCsrFlag[index] = regVal;
                // Read CAL_CSR overrange bit
                regVal = reg.read(csrAddr) & flagBit;
                calCsrFlag[index] = regVal;
                ++index;
            }

            if (isSim() && (test!=0))
            {
                dspCsrFlag = 1;
                calCsrFlag = 1;
            }
            testPassed &= PRISMDcvUtil::DLog(
                                             /* testID    */ ++testID,
                                             /* utl_IPinML*/ digiPins,
                                             /* FloatS1D  */ dspCsrFlag,
                                             /* expected  */ expectVal,
                                             /* loLim     */ expectVal,
                                             /* hiLim     */ expectVal,
                                             /* scaling   */ DCV::DLOG_SCALE_NONE,
                                             /* units     */ DCV::DLOG_UNIT_INT,
                                             /* comment   */ statComment.str().c_str());
            testPassed &= PRISMDcvUtil::DLog(
                                             /* testID    */ ++testID,
                                             /* utl_IPinML*/ digiPins,
                                             /* FloatS1D  */ calCsrFlag,
                                             /* expected  */ expectVal,
                                             /* loLim     */ expectVal,
                                             /* hiLim     */ expectVal,
                                             /* scaling   */ DCV::DLOG_SCALE_NONE,
                                             /* units     */ DCV::DLOG_UNIT_INT,
                                             /* comment   */ calComment.str().c_str());
            for (AwgChannelGroupIter aItr(srciPins.GetFilteredTesterBusResource()); !aItr.atEnd(); ++aItr) {
                reg.setResource(*aItr);
                reg.write(calPtr, 0x01); // 20dB pad Gain at address 1
                reg.write(calAddr, 0x8000); // Set Gain to 1
                reg.write(calPtr, 0x05); // Bypass pad Gain at address 5
                reg.write(calAddr, 0x8000); // Set Gain to 1
                if (srcDac >= 2)
                    PRISMDcvUtil::setDdsTone(*aItr, 0.0 /*freq*/, 0.0 /*amplitude*/, 0.0/*phase*/);
                PRISMDcvUtil::setDacVal(*aItr, regAddr, 0);
                hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
                // Clear the ovverange bits
                reg.setResource(*aItr);
                reg.write(csrAddr, flagBit);
                if (showDebug)
                {
                    cout << "CAL_CSR/SRC_CSR[" << *aItr << "] = " << hex << reg.read(csrAddr) << dec <<endl;
                }
            }

        } // for test
        // Force 0V to avoid hot-switching
        PRISMDcvUtil::forceZero(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        PRISMDcvUtil::disconnectAll(iPins);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // relay settling delay
    } // for srcDac
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void PRISM_OverrangeDetect::TaskCleanup(const utl_IPinML& iPins)
{
    if (showDebug)
        cout << __PRETTY_FUNCTION__ << endl;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    PRISMDcvUtil::disconnectAll(iPins);
    // Load defaults to disable cal for checker
    for (Core::SlotRsrcIter slotItr(allPinsRsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        PRISMBoardCalData &calData(PRISMBoardCalData::reference(*(slotItr.currInstrInfo())));
        calData.writeDefaultsToHw(hwc);  //defaults written to HW (i.e. cal disabled), calstruct not modified.
    }
}

// ---------------------------------------------------------------------------
