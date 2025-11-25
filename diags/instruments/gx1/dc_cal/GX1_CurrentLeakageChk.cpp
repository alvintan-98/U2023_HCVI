
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_CurrentLeakageChk.cpp
//
// Purpose: Do leakage check.
//
// History:
//          01/11/2016   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_CurrentLeakageChk.h"
#include "dev/PinGroupFilter.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "UnisonDlog.h"
#include "../check/GX1_Check_TestID_Registry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace UTL;
using namespace PHX_GX1;                                        // for MAX_CHANNELS_PER_BOARD
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

static bool setLowLeakMode(const utl_IPinML &iPins, bool mode)
{
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        reg.setResource(hwc.getResource());

        if (mode == true)
        {
            reg.write(ANA_MISC, ANA_MISC_LOW_LEAK_DRIVER_WE | ANA_MISC_LOW_LEAK_DRIVER);
        }
        else
        {
            reg.write(ANA_MISC, ANA_MISC_LOW_LEAK_DRIVER_WE);
        }
    }

    return true;
}

void
GX1_CurrentLeakageChk::InitParams(const utl_IPinML& /*iPins*/)
{
}

void
GX1_CurrentLeakageChk::GetParams()
{
}


//****************************************************************************************
//* 1. Connect corresponding cal resistor R.
//* 2. Using VI driver to force current.
//* 3. Using ADC to measure voltage V.
//* 4. Calculate the real force current using V/R.
//****************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_CurrentLeakageChk::Execute(const utl_IPinML& iPins)
{
    bool        status          = true;
    int         test_id         = 0;
    int         numSamples;

    GX1DcvUtil *dcv_util        = GX1DcvUtil::getInstance();


    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

    GenericDlog::useRegistry(GX1_ck_Registry);

    GetParams();

    numSamples = 30;

    GenericDlog::DLogTestTitle("Current Leakage Chk");

    bool sim_mode = TesterBusIf::isSimMode();

    PinML    allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

    // Pick one channel per board for each loop
    PinGroupFilter    filtGrp(iPins, MAX_CHANNELS_PER_BOARD);
    SlotIPinMLMap    slotPinGrpMap(filtGrp.SlotPinMLGroupMap());

    SlotIPinMLMap::iterator slotItr;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    double ld_resistor = 499.0e3;

    DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);

    UTL_SYSTEM::DisconnectAll();    // CWLEE

    GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

    GX1DcvUtil::setMvMi(iPins, 0);        // MV

    {
        const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

        // Define HWContext and register once, before writing to registers.
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        // Loop through all selected PPMU's.
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            // Push resource into the hardware context for access.
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            reg.setResource(hwc.getResource());

            reg.write(DUT_CONNECT, 0x2A);
        }
    }

    for (int chIdx(0); chIdx < MAX_CHANNELS_PER_BOARD; ++chIdx)
    {
        // loop through each channel to create pin group of same channels across all slots
        // to be tested in parallel
        PinGroupFilter filtGrpTestCh(iPins, MAX_CHANNELS_PER_BOARD, chIdx);
        utl_IPinML chGrpAcrossSlots(filtGrpTestCh.PinMLGroup());

        FloatM1D current_range(chGrpAcrossSlots.GetNumPins(), 200.0e-6);

        // Connect CAL_MH, CAL_ML & CAL_FH between board cal bus and Spear local bus.
        dcv_util->connectSpearToCalBusSense(chGrpAcrossSlots, true);    // Switch D

        // Connect Board sense lines to cal resistors.
        dcv_util->connectCalBusSenseToCalResistor(chGrpAcrossSlots, true);

        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_500K_OHM,
            ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);

        // Connect Spear MH & ML to ADC
        dcv_util->connectPeCalBusSenseToAdc(chGrpAcrossSlots, true);        // Switch C

        GX1DcvUtil::setPpmuComp(chGrpAcrossSlots, true, false);

        GX1DcvUtil::selectAdcMeasTarget(chGrpAcrossSlots, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, NO_CONNECTION);

        FloatS1D  voltage_meas(chGrpAcrossSlots.GetNumPins(), 0.0);

        // dummy measure to get ADCBUS_SEL to correct pin.
        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, 1, voltage_meas, 0.0, false);
        hwc.usDelay().wait(reg.getTag(10000).get());

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 10,
            chGrpAcrossSlots,
            voltage_meas / 500000.0,
            0.0,
            -25e-9,
            25e-9,
            DCV::DLOG_SCALE_NANO,
            DCV::DLOG_UNIT_AMP,
            "DUT - GND");

        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_500K_OHM,
            ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
        hwc.usDelay().wait(reg.getTag(10000).get());

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 20,
            chGrpAcrossSlots,
            voltage_meas / 500000.0,
            0.0,
            -25e-9,
            25e-9,
            DCV::DLOG_SCALE_NANO,
            DCV::DLOG_UNIT_AMP,
            "DUT - VREF");

        setLowLeakMode(chGrpAcrossSlots, false);

        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_500K_OHM,
            ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
        hwc.usDelay().wait(reg.getTag(10000).get());

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 30,
            chGrpAcrossSlots,
            voltage_meas / 500000.0,
            0.0,
            -500e-9,
            500e-9,
            DCV::DLOG_SCALE_NANO,
            DCV::DLOG_UNIT_AMP,
            "NO LOW_LEAK - GND");

        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_500K_OHM,
            ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
        hwc.usDelay().wait(reg.getTag(10000).get());

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 40,
            chGrpAcrossSlots,
            voltage_meas / 500000.0,
            0.0,
            -500e-9,
            500e-9,
            DCV::DLOG_SCALE_NANO,
            DCV::DLOG_UNIT_AMP,
            "NO LOW_LEAK - VREF");

        setLowLeakMode(chGrpAcrossSlots, true);

        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_500K_OHM,
            ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
        hwc.usDelay().wait(reg.getTag(10000).get());

        GX1DcvUtil::selectAdcMeasTarget(chGrpAcrossSlots, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
        hwc.usDelay().wait(reg.getTag(10000).get());

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 50,
            chGrpAcrossSlots,
            voltage_meas / 500000.0,
            0.0,
            -500e-9,
            500e-9,
            DCV::DLOG_SCALE_NANO,
            DCV::DLOG_UNIT_AMP,
            "NULL - GND");

        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_500K_OHM,
            ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
        hwc.usDelay().wait(reg.getTag(10000).get());

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 60,
            chGrpAcrossSlots,
            voltage_meas / 500000.0,
            0.0,
            -500e-9,
            500e-9,
            DCV::DLOG_SCALE_NANO,
            DCV::DLOG_UNIT_AMP,
            "NULL - VREF");
            
        // Disconnect sense lines from Cal resistor
        dcv_util->connectCalBusSenseToCalResistor(chGrpAcrossSlots, false);

        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_SENSE_OPEN,
            ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);

        GX1DcvUtil::selectAdcMeasTarget(chGrpAcrossSlots, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_GND_REF);
        hwc.usDelay().wait(reg.getTag(10000).get());

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 70,
            chGrpAcrossSlots,
            voltage_meas,
            0.0,
            -3.0,
            8.0,
            DCV::DLOG_SCALE_NONE,
            DCV::DLOG_UNIT_VOLT,
            "NO LOAD DUT - GND");

        setLowLeakMode(chGrpAcrossSlots, false);

        dcv_util->readADCVoltageMeasure(chGrpAcrossSlots, numSamples, voltage_meas, 0.0, false);

        DCV::UnisonDlog::DLog(
            test_id + 80,
            chGrpAcrossSlots,
            voltage_meas,
            0.0,
            -3.0,
            8.0,
            DCV::DLOG_SCALE_NONE,
            DCV::DLOG_UNIT_VOLT,
            "NO LOW_LEAK NO LOAD DUT - GND");

        setLowLeakMode(chGrpAcrossSlots, true);

        GX1DcvUtil::selectAdcMeasTarget(chGrpAcrossSlots, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
        dcv_util->connectResistorToCalBus(chGrpAcrossSlots, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
            ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);
        dcv_util->connectPeCalBusSenseToAdc(chGrpAcrossSlots, false);    // Switch C
        dcv_util->connectSpearToCalBusSense(chGrpAcrossSlots, false);    // Switch D
    }    // for (chan

    dcv_util->connectResistorToCalBus(iPins, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
        ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
