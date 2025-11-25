/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module : PD3x_CalfileTask.cpp
// Description:
//             Common Cal routines
//
///////////////////////////////////////////////////////////////////////////

#include "PD3x_CalfileTask.h"  //class definition.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include <iostream>
#include <string>
#include "dev/UTLDriverManager.h"
#include "dev/UTLDriver.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/PinSupport.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"
#include "../check/PD3x_Chk_TestID_Registry.h"
#include "../cal/PD3x_Cal_TestID_Registry.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "PD3x_DiagUtil.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/cal_dumper/PD3xCalDumperMrg.h"

using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace std;

// Load Default Calibration. This is called at the beginning of the Checker flow
LTXC::DCVAPI::DiagStatus PD3x_LoadDefaultCal::Execute(const utl_IPinML& iPins)
{
    int verbose(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    DCV::GenericDlog::useRegistry(PD3x_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        PD3xCalData &calData(PD3xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL));
        calData.writeDefaultsToHw(hwc);  //defaults written to HW, calstruct not modified.
        DCV::GenericDlog::DLogPassMessage((*slotItr).getSlotId(), 0, 0, "", "");  // for SMC+ status
    }

    //TODO: remove the chanDacFv0 cal when Mt. Evans unable to go below -1V is solved by hw/fw or alternative sw changes
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
        PD3xCalData &calData(PD3xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL));

        double const C2DacFv0CalCoeffDefaultl[2] = {chanDacFv0DftlMtEvansC0, chanDacFv0DftlMtEvansC1};
        Cosmos::ConstArrayOfDouble const C2DacFv0CalCoeffDefault(C2DacFv0CalCoeffDefaultl, 2, false);
        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) {
            int const chan(rItr.getInstrRelativeId());

            calData.dac.chanDacFv0.accessElement()[VRANGE_12p5V][chan].setDArray(C2DacFv0CalCoeffDefault);
            calData.dac.chanDacFv0.accessElement()[VRANGE_25V][chan].setDArray(C2DacFv0CalCoeffDefault);
        }

        {
            Core::Resource const & rsrc(calData.dac.chanDacFv0.getManagedRsrcs());
            Core::HWContext::ResourcePusher pusher(hwc, rsrc);
            calData.dac.chanDacFv0.writeDataToHw(hwc);
        }
    }

    if (verbose & RAIL_0_INFO){
        PD3xCalDumperMrg::getInstance()->dump(PHX_PD3x::rail_0);
    }
    if (verbose & RAIL_1_INFO){
        PD3xCalDumperMrg::getInstance()->dump(PHX_PD3x::rail_1);
    }
    if(verbose & (RAIL_0_INFO | RAIL_1_INFO)){
        PD3xCalDumperMrg::getInstance()->dumpChannelDac(-1);
    }

    return  DCVAPI::DIAGSTATUS_PASS ;
}

// Load Calibration. This is called at the beginning of the Calibration and
// the verify flow as a mandatory task
LTXC::DCVAPI::DiagStatus PD3x_LoadCal::Execute(const utl_IPinML& iPins)
{
    int verbose(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    Core::Resource const rsrc(iPins.GetFilteredTesterBusResource());

    std::string const taskName(DCVAPI::DiagSupportAPI::GetExternalName());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    DCV::GenericDlog::useRegistry(PD3x_cal_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int calMode(0);
    bool writeCal(false);
    if (taskName.compare("Load Calfile") == 0) {
        calMode = Core::InstrCal::FIELD_CAL;
        writeCal = true;
    }
    else if (taskName.compare("Load Calfile V") == 0) {
        calMode = Core::InstrCal::READONLY_CAL;
        writeCal = true;
    }

    if (writeCal) {
        for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
            Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
            PD3xCalData &calData(PD3xCalData::reference(*(slotItr.currInstrInfo()), calMode));

            //Need for Mt. Evans to go below -1V in 25V range.
            double const C2DacFv0CalCoeffDefaultl[2] = {chanDacFv0DftlMtEvansC0, chanDacFv0DftlMtEvansC1};
            Cosmos::ConstArrayOfDouble const C2DacFv0CalCoeffDefault(C2DacFv0CalCoeffDefaultl, 2, false);
            for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd() && taskName.compare("Load Calfile") == 0; ++rItr) {
                int const chan(rItr.getInstrRelativeId());

                calData.dac.chanDacFv0.accessElement()[VRANGE_12p5V][chan].setDArray(C2DacFv0CalCoeffDefault);
                calData.dac.chanDacFv0.accessElement()[VRANGE_25V][chan].setDArray(C2DacFv0CalCoeffDefault);

            }
            calData.writeDataToHw(hwc); //cal data written to HW, calstruct not modified.
            DCV::GenericDlog::DLogPassMessage(slotItr.getSlotId(), 0, 0, "", "");  // for SMC+ status
        }
    }

    if (verbose & RAIL_0_INFO){
        PD3xCalDumperMrg::getInstance()->dump(PHX_PD3x::rail_0);
    }
    if (verbose & RAIL_1_INFO){
        PD3xCalDumperMrg::getInstance()->dump(PHX_PD3x::rail_1);
    }
    if(verbose & (RAIL_0_INFO | RAIL_1_INFO)){
        PD3xCalDumperMrg::getInstance()->dumpChannelDac(-1);
    }

    return  DCVAPI::DIAGSTATUS_PASS ;
}

// Save Calibration. This is called at the end of the calibration flow as a mandatory task.
LTXC::DCVAPI::DiagStatus PD3x_SaveCal::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    int verbose(0);
    DiagSupportLib::GetCharParameter("Verbose", verbose);

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    DCV::GenericDlog::useRegistry(PD3x_cal_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);  //Populate hwc with slotItr contents

        bool ret = true;
        PD3xCalData &calData(PD3xCalData::reference(*(slotItr.currInstrInfo()), Core::InstrCal::FIELD_CAL));

        try {

            //These fields in the calfile are unused and marked as inactive to avoid errors
            //on the cal expiration checker.
            calData.pathRes.accessElement().markForUpdate(Core::CalData::Element::Inactive);

            // calData.dac.chanDacFv0.accessElement().markForUpdate(Core::CalData::Element::Inactive);
            calData.dac.chanDacFv1.accessElement().markForUpdate(Core::CalData::Element::Inactive);
            // calData.dac.chanDacIol.accessElement().markForUpdate(Core::CalData::Element::Inactive);
            // calData.dac.chanDacIoh.accessElement().markForUpdate(Core::CalData::Element::Inactive);
            calData.dac.chanDacVol.accessElement().markForUpdate(Core::CalData::Element::Inactive);
            calData.dac.chanDacVoh.accessElement().markForUpdate(Core::CalData::Element::Inactive);
            calData.dac.calDac.accessElement().markForUpdate(Core::CalData::Element::Inactive);

            calData.save();
        }
        catch (std::exception &e) {
            std::cout << e.what() << std::endl;
            ret = false;
        }
        status &= DCV::GenericDlog::DLog(
                1000,                    //const int testID
                slotItr.getSlotId(),     //const int slot
                0,                       //const int channel
                ret,                     //const double value
                true,                    //const double expected
                true,                    //const double loLimit
                true,                    //const double hiLimit
                DCV::DLOG_SCALE_NONE,    //const DCV::DLOG_SCALE_ENUM  displayScaling
                DCV::DLOG_UNIT_INT,      //const DCV::DLOG_UNIT_ENUM   baseUnit
                "Cal File Save Status",  //const char *comment
                0                        //const int numDigits=6,
                );
    }

    if (verbose & RAIL_0_INFO){
        PD3xCalDumperMrg::getInstance()->dump(PHX_PD3x::rail_0);
    }
    if (verbose & RAIL_1_INFO){
        PD3xCalDumperMrg::getInstance()->dump(PHX_PD3x::rail_1);
    }
    if(verbose & (RAIL_0_INFO | RAIL_1_INFO)){
        PD3xCalDumperMrg::getInstance()->dumpChannelDac(-1);
    }

    return (status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL);
}
