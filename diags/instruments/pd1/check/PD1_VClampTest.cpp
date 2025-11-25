/*************************************************************************\
* (c) Copyright 2014-2105 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: 
// Module: PD1_VClamp.cpp
// Created: 10/30/2014
// Description:
//  Verify the positive voltage clamp and negative voltage work as expected.
//
// History:
//  10/30/2014  - Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "PD1_BasicTests.h"               // class definition.
#include "PD1_Check_TestID_Registry.h"    // for PD_ck_Registry
#include "PD1_VClampTest.h"
#include "libdiags/DcvUtils/DcvUtils.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "PD1_CheckerSupport.h"
#include "config/phx_pd1/PD1CalData.h"
#include "common/PD1_DiagUtil.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_PD1::SEG1::PDIG;
using namespace UTL;
using namespace DCV;
using namespace Core;
using LTXC::Cosmos::MicroSecDelay;

static const int    SAMPLE_COUNT = 30;
double const PD1_FORCEV_LSB = 10.5 / 32768.0; // 10V range
void waitForSwitchBusy(utl_IPinML iPins)
{
    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    // Program force level for all channels
    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) 
    {
        HWContext::ResourcePusher pushit(hwc,*sItr );
        reg.setResource(hwc.getResource());
        Core::HwStatus::TagPtr tag = reg.getTag(0);
        tag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear),  8000);
        reg.waitForTag(tag);
    }
    MicroSecDelay::wait(1000); // TBD: Status poller on SWITCH_BUSY is not working correctly
}


//*************************************************************************
// InitParams is intended for initializing task data, such as 
// characterization parameters.  It is called once per session.
//*************************************************************************
void PD_VClampDiodesTest::InitParams(const utl_IPinML& iPins) {
  DCVAPI::DiagSupportAPI::GetTaskParameter("Verbose", verbose, 0);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterizationn_expect_value
// parameters from the SMC gui.
//*************************************************************************
void PD_VClampDiodesTest::GetParams() { 
  DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
}

//*************************************************************************
// 
//*************************************************************************
LTXC::DCVAPI::DiagStatus PD_VClampDiodesTest::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(PD_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int    test_id =  0;
    double p_expect_value =  8.5;
    double p_low_limit    =  p_expect_value - 1.2;
    double p_high_limit   =  p_expect_value + 1.4;
    double n_expect_value = -8.5;;
    double n_low_limit    = n_expect_value - 1.4;
    double n_high_limit   = n_expect_value + 1.2;
    double dacVcomPlus(0.0);
    double dacVcomMinus(0.0);

    GetParams();

    bool testPassed(true);
        
    DiagSupportLib::GetTaskLimits("PCLAMP_LIMIT",
        /* outputs  */ p_expect_value, p_low_limit, p_high_limit,
        /* defaults */ p_expect_value, p_low_limit, p_high_limit);

    DiagSupportLib::GetTaskLimits("NCLAMP_LIMIT",
        /* outputs  */ n_expect_value, n_low_limit, n_high_limit,
        /* defaults */ n_expect_value, n_low_limit, n_high_limit);

    DiagSupportLib::GetCharParameter("DacVcomPlus", dacVcomPlus);
    DiagSupportLib::GetCharParameter("DacVcomMinus", dacVcomMinus);

    PinGroupFilter filtOnePinPerSlot(iPins, PDDcvUtil::PD_MAX_PINS_PER_SLOT);
    SlotIPinMLMap slotPinGrpBySlotMap(filtOnePinPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    utl_IPinML onePinPerSlot;
    std::map<int, Cosmos::BitMask> useDefaultsSave;
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        useDefaultsSave[slot] = calData.useDefaults; // save the previous default value
        calData.useDefaults = 
            (1 << PD::PDCalData::PPMU_FV) |
            (1 << PD::PDCalData::PPMU_MV);
    }

    // 4 groups of pins: 0-79, 80-159, 160-239, 240-319
    for (int n = 0; n < 4; n++)
    {
        unsigned reg_value;
        // 25% of 320 and n is order (0 is the first percent group, 1 is the second percent group)
        PinGroupFilter filtGrp(iPins, 320, 0.25, n);
        utl_IPinML sectorPins(filtGrp.PinMLGroup());
        PinML spinML = UTL_GetPinMLFromPgid(sectorPins.GetPgid());

        VI.SetSource(spinML, VI_SOURCE_LOAD_CONTINUITY);

        // m = 0, positive clamp test
        // m = 1, negative clamp test
        for (int m = 0; m < 2; m++)
        {
            // Program DAC A to 0V
            VI.ForceV(spinML, 0.0);

            // Connect DAC A to HS
            reg_value = CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE | CPSW_ST0_VFDAC_OS_BD_CAL_HS;
            DcvUtils::RegWrite(sectorPins, CPSW_ST0, reg_value, verbose, 500);

            // Disconnect VCOM3, VCOM2, VCOM1, and VCOM0
            DcvUtils::RegWrite(sectorPins, CPSW_ST0, 
                CPSW_ST0_VCOM3_BD_CAL_HS_WE |
                CPSW_ST0_VCOM2_BD_CAL_HS_WE |
                CPSW_ST0_VCOM1_BD_CAL_HS_WE |
                CPSW_ST0_VCOM0_BD_CAL_HS_WE,
                verbose, 500);

            // Connect HS to ADC
            reg_value = (CPSW_ST0_VCOM0_BD_CAL_HS_WE | CPSW_ST0_VCOM0_BD_CAL_HS) << (n * 2);
            DcvUtils::RegWrite(sectorPins, CPSW_ST0, reg_value, verbose, 500);

            // Disconnect NCLAMP, PCLAMP, OS_3, OS_2, OS_1, and OS_0
            DcvUtils::RegWrite(sectorPins, CPSW_ST1,
                CPSW_ST1_NCLAMP_U50_TIE_PT_WE |
                CPSW_ST1_PCLAMP_U50_TIE_PT_WE |
                CPSW_ST1_VF_OS_3_TIE_PT_WE    |
                CPSW_ST1_VF_OS_2_TIE_PT_WE    |
                CPSW_ST1_VF_OS_1_TIE_PT_WE    |
                CPSW_ST1_VF_OS_0_TIE_PT_WE,
                verbose, 500);

            // Connect open/short switch to OS_0_TIE_PT
            reg_value = (CPSW_ST1_VF_OS_0_TIE_PT_WE | CPSW_ST1_VF_OS_0_TIE_PT) << (n * 2);
            DcvUtils::RegWrite(sectorPins, CPSW_ST1, reg_value, verbose, 500);

            waitForSwitchBusy(sectorPins);
            DcvUtils::RegWrite(sectorPins, CPSW_CSR, CPSW_CSR_PROG, verbose, 500);
            waitForSwitchBusy(sectorPins);

            if (m == 0)
            {
                // Connect PClamp to U50_TIE_PT
                reg_value = CPSW_ST1_PCLAMP_U50_TIE_PT_WE | CPSW_ST1_PCLAMP_U50_TIE_PT;
                DcvUtils::RegWrite(sectorPins, CPSW_ST1, reg_value, verbose, 500);

                // Program DAC A to 3.0V
                VI.ForceV(spinML, dacVcomPlus);
            }
            else
            {
                // Connect NClamp to U50_TIE_PT
                reg_value = CPSW_ST1_NCLAMP_U50_TIE_PT_WE | CPSW_ST1_NCLAMP_U50_TIE_PT;
                DcvUtils::RegWrite(sectorPins, CPSW_ST1, reg_value, verbose, 500);

                // Program DAC A to -3.0V
                VI.ForceV(spinML, dacVcomMinus);
            }

            DcvUtils::RegWrite(iPins, CHSW_STATE, 
                CHSW_STATE_OSSW_ST_WE | CHSW_STATE_OSSW_ST | CHSW_STATE_LKSW_ST_WE | 0, 
                verbose, 500);
            waitForSwitchBusy(iPins);
            DcvUtils::RegWrite(sectorPins, CHSW_CSR, CHSW_CSR_PROG, verbose, 500);
            waitForSwitchBusy(sectorPins);
 
            // Disconnect CPSW_ST2 OS3, OS2, OS1, and OS0
            DcvUtils::RegWrite(sectorPins, CPSW_ST2,
                CPSW_ST2_VF_BUF_OS3_WE | 
                CPSW_ST2_VF_BUF_OS2_WE |
                CPSW_ST2_VF_BUF_OS1_WE |
                CPSW_ST2_VF_BUF_OS0_WE,
                verbose, 500);
            waitForSwitchBusy(sectorPins);
            DcvUtils::RegWrite(sectorPins, CPSW_CSR, CPSW_CSR_PROG, verbose, 500);
            waitForSwitchBusy(sectorPins);

            int pinCount = sectorPins.GetNumPins();
            FloatM1D meas(pinCount, 0.0);
            FloatM1D psimVal(pinCount, p_expect_value);
            FloatM1D nsimVal(pinCount, n_expect_value);
        
            FloatS timeout(0.1);
            VI.SetTimeout(timeout);
            VI.SetMeasureSamples(spinML, SAMPLE_COUNT);
            if (m == 0)
                VI.MeasureVAverage(spinML, meas, psimVal);
            else
                VI.MeasureVAverage(spinML, meas, nsimVal);

            // Datalog
            int index = 0;
            for (utl_IPinMLIter pinIter(sectorPins.Begin()); !pinIter.End(); ++pinIter, ++index)
            {
                int  slotId = pinIter->GetBoardSlot();
                int  chan = pinIter->GetBoardChannel();

                if (m == 0)    // positive clamp
                {
                    testPassed &= GenericDlog::DLog(test_id + 10, slotId, chan, 
                        meas[SITE_1][index],
                        p_expect_value, p_low_limit, p_high_limit,
                        DCV::DLOG_SCALE_AUTO,
                        DCV::DLOG_UNIT_VOLT, "Positive voltage clamp" );
                }
                else
                {
                    testPassed &= GenericDlog::DLog(test_id + 20, slotId, chan, 
                        meas[SITE_1][index],
                        n_expect_value, n_low_limit, n_high_limit,
                        DCV::DLOG_SCALE_AUTO,
                        DCV::DLOG_UNIT_VOLT, "Negative voltage clamp" );
                }
            }

            // Program DAC A to 0.0V
            VI.ForceV(spinML, 0.0);

            // Disconnect open/short switch from OS_0_TIE_PT
            reg_value = (CPSW_ST1_VF_OS_0_TIE_PT_WE) << (n * 2);
            DcvUtils::RegWrite(sectorPins, CPSW_ST1, reg_value, verbose, 500);

            // Disconnect PClamp from U50_TIE_PT
            reg_value = CPSW_ST1_PCLAMP_U50_TIE_PT_WE | CPSW_ST1_NCLAMP_U50_TIE_PT_WE;
            DcvUtils::RegWrite(sectorPins, CPSW_ST1, reg_value, verbose, 500);

            waitForSwitchBusy(sectorPins);
            DcvUtils::RegWrite(sectorPins, CPSW_CSR, CPSW_CSR_PROG, verbose, 500);
            waitForSwitchBusy(sectorPins);
            
            // Disconnect DAC A from HS
            reg_value = CPSW_ST0_VFDAC_OS_BD_CAL_HS_WE;
            DcvUtils::RegWrite(sectorPins, CPSW_ST0, reg_value, verbose, 500);

            // Disconnect HS from ADC
            reg_value = (CPSW_ST0_VCOM0_BD_CAL_HS_WE) << (n * 2);
            DcvUtils::RegWrite(sectorPins, CPSW_ST0, reg_value, verbose, 500);

            waitForSwitchBusy(sectorPins);
            DcvUtils::RegWrite(sectorPins, CPSW_CSR, CPSW_CSR_PROG, verbose, 500);
            waitForSwitchBusy(sectorPins);
        }
    }
    for (slotItr = slotPinGrpBySlotMap.begin(); slotItr!= slotPinGrpBySlotMap.end(); ++slotItr ) {
        onePinPerSlot =((*slotItr).second); // this contains all the pins for this slot 
        int slot = onePinPerSlot.Begin()->GetBoardSlot();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        PD::PDCalData &calData(PD::PDCalData::reference(instr->getInstrInfo()));
        calData.useDefaults = useDefaultsSave[slot];
    }
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

