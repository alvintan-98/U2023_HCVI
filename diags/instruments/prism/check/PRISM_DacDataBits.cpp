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
// Module: PRISM_DacDataBits.cpp
//
// Purpose:
//
// History:
//          09/28/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_DacDataBits.h"
#include "config/phx_prism/PRISMGlobals.h"                          // for MAX_CHANNELS_PER_SEGMENT
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"              // PRISM registers
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "libdiags/thc_DcvPmu/thc_DcvPmu.h"                     // for get_thc_for_slot()
#include "PRISM_Check_TestID_Registry.h"                          // for PRISM_ck_Registry
#include "UnisonDiag.h"
#include "../common/PRISM_DiagUtil.h"
#include <iomanip>

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

// ---------------------------------------------------------------------------

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }
    const int SrcVcmDac = 0;
    const int SrcOffDac = 1;
    const int DigVcmDac = 2;
    const int maxDataBits = 16;
}

// ---------------------------------------------------------------------------

const double LSB = SRC_VCM_DAC_REF1_VAL_LSB;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_DacDataBits::Execute(const utl_IPinML& iPins)
{
    using namespace std;
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML srciPins = UTL_GetInternalPinML(srcPins);
    utl_IPinML digiPins = UTL_GetInternalPinML(digPins);
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    //Select only SRC Resources or only DIG Resources
    const Core::Resource gSrcRsrc(srciPins.GetFilteredTesterBusResource());
    const Core::Resource gDigRsrc(digiPins.GetFilteredTesterBusResource());
    Core::Resource groupRsrc;

    int nSamples = 4096;
    double sampleRate = 400e6;
    bool testPassed = true;
    int testID = 0;
    int verbose = 0;
    FloatM3D simData(17, digPins.GetNumPins(), nSamples, 0);
    int LsbsToSkip = 0;
    int testDac = 0;
    double LSB = 0;
    int minPrismSlot(999);
    int maxPrismSlot(-1);
    bool prismCage0Present(false);
    bool prismCage1Present(false);
    Core::Resource thc0("IMA0_THC");
    Core::Resource thc1("IMA1_THC");
    int thc0Slot(-1);
    int thc1Slot(-1);

    // Here are the DAC codes (bits) to be tested.  For the final value in the
    // array, note that 1) since the MSB is set, it represents a negative
    // voltage, and 2) 0xC000 does not represent a single bit.
    // Because 0x8000 represents -4.096 volts for some of the SRC and DIG VCM
    // DACS, which is outside the linear range of the downstream amplifiers,
    // the DAC MSB is tested using a combination of bits that results in a
    // lower voltage.
    const unsigned int dacCode[] =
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
        0x2000,
        0x4000,
        0xC000
    };

    DiagSupportLib::GetCharParameter("nSamples", nSamples);
    DiagSupportLib::GetCharParameter("sampleRate", sampleRate);
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("LSBsToSkip", LsbsToSkip);
    DiagSupportLib::GetCharParameter("TestDac", testDac);

    GenericDlog::useRegistry(PRISM_ck_Registry);
    if (testDac == SrcVcmDac)
    {
        GenericDlog::DLogTestTitle("Src Vcm Dac Data Bits Chk");
        LSB = SRC_VCM_DAC_REF1_VAL_LSB;
    }
    else if (testDac == SrcOffDac)
    {
        GenericDlog::DLogTestTitle("Src Offset Dac Data Bits Chk");
        LSB = SRC_VOS_DAC_REF_VAL_LSB;
    }
    else
    {
        GenericDlog::DLogTestTitle("Dig Vcm Dac Data Bits Chk");
        LSB = DIG_VCM_DAC_REF1_VAL_LSB;
    }

    double expectedResult[17] = {0};
    double limitLo[17];
    double limitHi[17];

    expectedResult[1] = LSB;
    for (int i = 2; i <= maxDataBits; i++)
    {
        expectedResult[i] = static_cast<short>(dacCode[i]) * LSB;
    }

    for (int j = 0; j <= maxDataBits; j++)
    {
        limitLo[j] = expectedResult[j] * .8; 
        limitHi[j] = expectedResult[j] * 1.3;
    }
    limitLo[0] = -75e-6; //80% of 0 is still 0, so need to state explicitly
    limitHi[0] = 125e-6; //120% of 0 is still 0, so need to state explicitly
    double temp = limitLo[maxDataBits]; //Negative limits need to be inverted
    limitLo[maxDataBits] = limitHi[maxDataBits];
    limitHi[maxDataBits] = temp;

    if(isSim()){
        for (int dacBits = 0; dacBits <= maxDataBits; ++dacBits){
            for(int pins = 0; pins < digPins.GetNumPins(); ++pins){
                for (int sample =0; sample < nSamples; ++sample){
                    simData[SITE_1][dacBits][pins][sample] = (expectedResult[dacBits] * .98);
                }
            }
        }
    }

    // Get pin resource
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher slotPush(hwc, rsrc);
    PRISMDcvUtil::forceZero(iPins);
    DSP.SetOffsetMode(digPins, DSP_OFFSET_INTERNAL);
    if (testDac == DigVcmDac) // Test Dig Dac
    {
        // Determine first and last PRISM slot, first and second cage presence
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

        // initialize THCTL
        if (! thc0.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
            thc0Slot = thc0.getFirstResourceItem().getSlotId();
            g_pmu->init(thc0Slot);
        }
        if (! thc1.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
            thc1Slot = thc1.getFirstResourceItem().getSlotId();
            g_pmu->init(thc1Slot);
        }
        DSP.SetCommonModeOffset(digPins, 0.0);
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
        PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);

        PRISMDcvUtil::setDigGain(iPins,PRISMDcvUtil::gain1);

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
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay

        PRISMDcvUtil::shortHfToLf(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
        PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF_WE |
                LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF |
                LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS_WE |
                LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS);
        PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO,
            PRISMDcvUtil::GPIO1_CONNECT | PRISMDcvUtil::GPIO_DISCONNECT);
        for (Core::SegmentRsrcIter itr(gDigRsrc); !itr.atEnd(); ++itr)
        {
            reg.setResource(*itr);
            reg.write(CAL_REL, CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI);
            hwc.usDelay().wait(reg.getTag(settleTime).get());
            reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P |
                    DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P);
        }
        // Do NOT openHfToLf here, it will break the GPIO connection
        // established above.`
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termMinus);
    }
    else // Test SRC Dacs
    {
        PRISMDcvUtil::shortHfToLf(iPins);
        PRISMDcvUtil::closeCalRel(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
        for (Core::SegmentRsrcIter awgItr(gSrcRsrc); !awgItr.atEnd(); ++awgItr) {
            reg.setResource(*awgItr);
            reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_VCM_DAC_WE | DBG_DUT_CONNECT_1_VCM_DAC |
                                         DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P |
                                         DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P);
            PRISMDcvUtil::setDdsRange(iPins, PRISMDcvUtil::ddsBypass);
            PRISMDcvUtil::setDdsTone(gSrcRsrc, 0, 0, 0);
            DSP.SetOffsetMode(srcPins, DSP_OFFSET_INTERNAL);
            if (testDac == SrcVcmDac)
                // Offset Dac held at 0 for Vcm Data Bits test (Vcm Dac is varied)
                PRISMDcvUtil::setDacVal(*awgItr, SRC_VOS_DAC_REF, 0);
            else
                // Vcm Dac held at 0 for Offset Data Bits test (Offset Dac is varied)
                PRISMDcvUtil::setDacVal(*awgItr, SRC_VCM_DAC_REF1, 0);
        }
        PRISMDcvUtil::connectDigVcm(iPins, PRISMDcvUtil::digVcmConnect);
        for (Core::SegmentRsrcIter digItr(gDigRsrc); !digItr.atEnd(); ++digItr) {
            reg.setResource(*digItr);
            reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_LOOP_P_WE | DBG_DUT_CONNECT_1_LOOP_P |
                                         DBG_DUT_CONNECT_1_MB_P_WE | DBG_DUT_CONNECT_1_MB_P);
            PRISMDcvUtil::setDacVal(*digItr, DIG_VCM_DAC_REF1, 0);
        }
        PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::termMinus);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
        PRISMDcvUtil::openCalRel(iPins);
        PRISMDcvUtil::openHfToLf(iPins);
        hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
    }
    hwc.usDelay().wait(); // Wait for all queued tag delays.

    testID = 0;
    unsigned regAddr = 0;
    switch (testDac) {
        case SrcVcmDac:
            regAddr = SRC_VCM_DAC_REF1;
            groupRsrc = gSrcRsrc;
            break;
        case SrcOffDac:
            regAddr = SRC_VOS_DAC_REF;
            groupRsrc = gSrcRsrc;
            break;
        case DigVcmDac:
            regAddr = DIG_VCM_DAC_REF1;
            groupRsrc = gDigRsrc;
            break;
    }

    //Setup DIG Capture..
    StringS name = "DIGCapture";
    DSP.DefineWaveform(name, digPins);
    DSP.SetSampleRate(name, sampleRate);
    DSP.SetPoints(name, nSamples);
    DSP.Select(name, digPins);   // associate waveform with pins
    DSP.Prepare();

    //Step through the 16-bit dac
    for (int n = LsbsToSkip; n <= maxDataBits; ++n)
    {
        // must poll the DAC busy bit(s) after writing to DAC and
        // before triggering a DIG capture.
        //PRISMDcvUtil::checkAllBusy(digiPins);

        PRISMDcvUtil::setDacVal(groupRsrc, regAddr, dacCode[n]);

        DSP.Start(digPins);
        DSP.Wait(digPins);
        DSP.Stop(digPins);
        FloatM2D digData(digPins.GetNumPins(), nSamples);
        DSP.ReadWaveform(name, digPins, digData, simData[SITE_1][n]);

        //Avg measured results
        FloatS1D digAvg(digPins.GetNumPins());
        for (int chan = 0; chan < digPins.GetNumPins(); ++chan) {
            digAvg[chan] = (PRISMDcvUtil::average(digData[SITE_1][chan], nSamples));
            if ((!isSim()) && (testDac == DigVcmDac))
                digAvg[chan] *= (-1.0);
        }
        std::ostringstream message;
        if (testDac == SrcVcmDac) message << "SRC VCM DAC Value 0x" <<  std::hex << std::setfill('0') << std::setw(4) << dacCode[n];
        else if (testDac == SrcOffDac) message << "SRC Offset DAC Value 0x" << std::hex << std::setfill('0') << std::setw(4) << dacCode[n];
        else message << "DIG VCM DAC Value 0x" << std::hex << std::setfill('0') << std::setw(4) << dacCode[n];

        testID = n;
        testPassed &= PRISMDcvUtil::DLog(
                /* testID    */ testID,
                /* utl_IPinML*/ digiPins,
                /* FloatS1D  */ digAvg,
                /* expected  */ expectedResult[n],
                /* loLim     */ limitLo[n],
                /* hiLim     */ limitHi[n],
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ message.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR
                );
    }
    PRISMDcvUtil::setDacVal(groupRsrc, regAddr, 0.0);    
    hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);    
    hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay

    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(reg.getTag(settleTime).get()); // voltage settling delay
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end PRISM_DacDataBits::Execute

// ---------------------------------------------------------------------------

void PRISM_DacDataBits::TaskCleanup(const utl_IPinML& iPins)
{
#if 0
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        Core::RegisterBus &regBus(segItr.getRegisterBus());
        reg.setRegisterBus(regBus);
        Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
        reg.setResource(hwc.getResource());
        reg.write(DBG_DUT_CONNECT_1, DBG_DUT_CONNECT_1_VCM_DAC_WE | (DBG_DUT_CONNECT_1_VCM_DAC_RESET << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET) |
                                     DBG_DUT_CONNECT_1_LOOP_P_WE | (DBG_DUT_CONNECT_1_LOOP_P_RESET << DBG_DUT_CONNECT_1_LOOP_P_OFFSET) |
                                     DBG_DUT_CONNECT_1_MB_P_WE | (DBG_DUT_CONNECT_1_MB_P_RESET << DBG_DUT_CONNECT_1_MB_P_OFFSET));
        reg.write(DBG_DIG_CONNECT, DBG_DIG_CONNECT_DIG_TERM_N_WE |(DBG_DIG_CONNECT_DIG_TERM_N_RESET << DBG_DIG_CONNECT_DIG_TERM_N_OFFSET) |
                                   DBG_DIG_CONNECT_DIG_TERM_BAL_WE |(DBG_DIG_CONNECT_DIG_TERM_BAL_RESET << DBG_DIG_CONNECT_DIG_TERM_BAL_OFFSET));
        reg.write(DIG_REL, DIG_REL_GAIN_CTL_WE | (DIG_REL_GAIN_CTL_RESET << DIG_REL_GAIN_CTL_OFFSET));
        reg.write(CAL_REL, CAL_REL_CAL_HI_WE | (CAL_REL_CAL_HI_RESET << CAL_REL_CAL_HI_OFFSET) );
        reg.write(SRC_VOS_DAC_REF, SRC_VOS_DAC_REF_VAL_RESET);
        reg.write(SRC_VCM_DAC_REF1,SRC_VCM_DAC_REF1_VAL_RESET);
        reg.write(DIG_VCM_DAC_REF1, DIG_VCM_DAC_REF1_VAL_RESET);
#if 0
        std::cout << "DBG_DUT_CONNECT_1 = " << std::hex << reg.read(DBG_DUT_CONNECT_1) << std::dec << std::endl;
        std::cout << "DBG_DIG_CONNECT = " << std::hex << reg.read(DBG_DIG_CONNECT) << std::dec << std::endl;
        std::cout << "CAL_REL = " << std::hex << reg.read(CAL_REL) << std::dec << std::endl;
        std::cout << "SRC_VOS_DAC_REF = " << std::hex << reg.read(SRC_VOS_DAC_REF) << std::dec << std::endl;
        std::cout << "SRC_VCM_DAC_REF1 = " << std::hex << reg.read(SRC_VCM_DAC_REF1) << std::dec << std::endl;
        std::cout << "DIG_VCM_DAC_REF1 = " << std::hex << reg.read(DIG_VCM_DAC_REF1) << std::dec << std::endl;
        std::cout << "GPIO = " << std::hex << reg.read(LTXC::PHX_PRISM::SEG1::CPIN::GPIO) << std::dec << std::endl;
#endif
    }
    PRISMDcvUtil::forceZero(iPins);
    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG0::CPIN::CALBUS, PRISMDcvUtil::CAL_BUS_DISCONNECT);
    PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO, PRISMDcvUtil::GPIO_DISCONNECT);
#endif
#if 1
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher push(hwc, (allPinsRsrc));
    PRISMDcvUtil::disconnectAll(iPins);
    hwc.usDelay().wait(); // Wait for all queued tag delays.
#endif
}

// ---------------------------------------------------------------------------
